/* Bridge triangle/edge collision plane builder and shootable target switch controller. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b04.h"

static Vec4f computePlaneFromTri(
    f32 ax,
    f32 ay,
    f32 az,
    f32 bx,
    f32 by,
    f32 bz,
    f32 cx,
    f32 cy,
    f32 cz
) {
    f32 ab_x = bx - ax;
    f32 ab_y = by - ay;
    f32 ab_z = bz - az;
    f32 bc_x = cx - bx;
    f32 bc_y = cy - by;
    f32 bc_z = cz - bz;
    f32 nx = (ab_y * bc_z) - (ab_z * bc_y);
    f32 ny = (ab_z * bc_x) - (ab_x * bc_z);
    f32 nz = (ab_x * bc_y) - (ab_y * bc_x);
    f32 len = sqrtf((nx * nx) + (ny * ny) + (nz * nz));
    Vec4f plane;

    if (len > 0.0f) {
        nx /= len;
        ny /= len;
        nz /= len;
    }

    plane.x = nx;
    plane.y = ny;
    plane.z = nz;
    plane.w = -((ax * nx) + (ay * ny) + (az * nz));
    return plane;
}

static f32 evalPlanePoint(const Vec4f *plane, f32 px, f32 py, f32 pz) {
    return (px * plane->x) + (py * plane->y) + (pz * plane->z) + plane->w;
}

void hitbridgeinit_step_1(OpaquePtr model_inst_raw, OpaquePtr model_raw, OpaquePtr plane_src_raw) {
    const JfgBridgeModelInst *model_inst = model_inst_raw;
    const JfgBridgeModelDef *model = model_raw;
    JfgBridgePlaneSource *plane_src = plane_src_raw;
    s32 batch_count = (s32)model->batch_count;
    s32 plane_count = 0;
    s32 base_plane_count;
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < batch_count; batch_idx++) {
        const JfgBridgeBatch *batch = &model->batches[batch_idx];
        s32 tri_idx = (s32)batch->tri_start;
        s32 tri_end = (s32)model->batches[batch_idx + 1].tri_start;
        s32 vtx_base = (s32)batch->vtx_start;

        for (; tri_idx < tri_end; tri_idx++) {
            const JfgBridgeTri *tri = &model->tris[tri_idx];
            const JfgBridgeVtx *v0 = &model_inst->verts[vtx_base + (s32)tri->v_idx[0]];
            const JfgBridgeVtx *v1 = &model_inst->verts[vtx_base + (s32)tri->v_idx[1]];
            const JfgBridgeVtx *v2 = &model_inst->verts[vtx_base + (s32)tri->v_idx[2]];
            JfgBridgeTriPlane *tri_plane = &plane_src->tri_planes[tri_idx];

            plane_src->planes[plane_count] = computePlaneFromTri(
                (f32)v0->x,
                (f32)v0->y,
                (f32)v0->z,
                (f32)v1->x,
                (f32)v1->y,
                (f32)v1->z,
                (f32)v2->x,
                (f32)v2->y,
                (f32)v2->z
            );
            plane_count += 1;

            tri_plane->edge_plane_idx[0] = tri_plane->adj_tri[0];
            tri_plane->edge_plane_idx[1] = tri_plane->adj_tri[1];
            tri_plane->edge_plane_idx[2] = tri_plane->adj_tri[2];
            plane_src->tri_flags[tri_idx] &= JFG_BRIDGE_TRI_EDGE_MASK;
        }
    }

    base_plane_count = plane_count;

    for (batch_idx = 0; batch_idx < batch_count; batch_idx++) {
        const JfgBridgeBatch *batch = &model->batches[batch_idx];
        s32 tri_idx = (s32)batch->tri_start;
        s32 tri_end = (s32)model->batches[batch_idx + 1].tri_start;
        s32 vtx_base = (s32)batch->vtx_start;

        if ((batch->flags & JFG_BRIDGE_BATCH_SKIP_MASK) != 0U) {
            continue;
        }

        for (; tri_idx < tri_end; tri_idx++) {
            const JfgBridgeTri *tri = &model->tris[tri_idx];
            JfgBridgeTriPlane *tri_plane = &plane_src->tri_planes[tri_idx];
            u16 face_plane_idx = tri_plane->face_plane_idx;
            const Vec4f *face_plane = &plane_src->planes[face_plane_idx];
            s32 edge_idx;

            for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                s32 next_edge_idx = (edge_idx + 1 < 3) ? (edge_idx + 1) : 0;
                u16 adj_plane_idx = tri_plane->edge_plane_idx[edge_idx];

                if ((s32)adj_plane_idx < base_plane_count) {
                    const Vec4f *adj_plane = &plane_src->planes[adj_plane_idx];
                    const JfgBridgeVtx *va = &model_inst->verts[vtx_base + (s32)tri->v_idx[edge_idx]];
                    const JfgBridgeVtx *vb = &model_inst->verts[vtx_base + (s32)tri->v_idx[next_edge_idx]];
                    f32 ax = (f32)va->x;
                    f32 ay = (f32)va->y;
                    f32 az = (f32)va->z;
                    f32 bx = (f32)vb->x;
                    f32 by = (f32)vb->y;
                    f32 bz = (f32)vb->z;
                    f32 ext_x = ax + ((adj_plane->x + face_plane->x) * JFG_BRIDGE_EXT_SCALE);
                    f32 ext_y = ay + ((adj_plane->y + face_plane->y) * JFG_BRIDGE_EXT_SCALE);
                    f32 ext_z = az + ((adj_plane->z + face_plane->z) * JFG_BRIDGE_EXT_SCALE);
                    Vec4f bevel_plane = computePlaneFromTri(ax, ay, az, bx, by, bz, ext_x, ext_y, ext_z);

                    if (adj_plane_idx != face_plane_idx) {
                        JfgBridgeTriPlane *adj_tri_plane = &plane_src->tri_planes[adj_plane_idx];
                        s32 k;

                        for (k = 0; k < 3; k++) {
                            if (adj_tri_plane->edge_plane_idx[k] == face_plane_idx) {
                                adj_tri_plane->edge_plane_idx[k] = (u16)((u32)plane_count | JFG_BRIDGE_EDGE_SHARED_BIT);
                            }
                        }
                    }

                    tri_plane->edge_plane_idx[edge_idx] = (u16)plane_count;

                    if ((face_plane->x != adj_plane->x) ||
                        (face_plane->y != adj_plane->y) ||
                        (face_plane->z != adj_plane->z)) {
                        f32 face_side = evalPlanePoint(
                            &bevel_plane,
                            ax + (face_plane->x * JFG_BRIDGE_CONCAVE_TEST_SCALE),
                            ay + (face_plane->y * JFG_BRIDGE_CONCAVE_TEST_SCALE),
                            az + (face_plane->z * JFG_BRIDGE_CONCAVE_TEST_SCALE)
                        );
                        f32 adj_side = evalPlanePoint(
                            &bevel_plane,
                            ax + (adj_plane->x * JFG_BRIDGE_CONCAVE_TEST_SCALE),
                            ay + (adj_plane->y * JFG_BRIDGE_CONCAVE_TEST_SCALE),
                            az + (adj_plane->z * JFG_BRIDGE_CONCAVE_TEST_SCALE)
                        );

                        if ((face_side < 0.0f) && (-adj_side < 0.0f)) {
                            plane_src->tri_flags[tri_idx] |= (u8)(1U << edge_idx);
                        }
                    } else if (face_plane_idx == adj_plane_idx) {
                        plane_src->tri_flags[tri_idx] |= (u8)(1U << edge_idx);
                    }

                    plane_src->planes[plane_count] = bevel_plane;
                    plane_count += 1;
                }
            }
        }
    }
}

void targetswitchInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgLevelObject *obj = obj_raw;
    const JfgTargetSwitchSetup *setup = setup_raw;
    JfgTargetSwitchState *state = obj->state_ptr;
    s16 hit_health;
    f32 hit_radius;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->scale = (f32)setup->scale_byte * gMod125_targetswitchinit_data_4;

    state->reset_timer = (s16)objTvTimes((s32)setup->timer_idx);
    state->cur_timer = state->reset_timer;
    hit_health = (s16)((u32)setup->hit_count << 8);
    state->hit_threshold = (u16)hit_health;
    state->activated = 0U;
    state->cutcamera_id = setup->cutcamera_id;
    state->stage = 0U;
    state->door_opener_slot = 0U;
    state->door_id = setup->door_id;
    state->game_flag = setup->game_flag;

    hit_radius = obj->scale * JFG_TARGETSWITCH_HIT_RADIUS_SCALE;
    jfgHitInitObjectHit(
        obj_raw,
        hit_health,
        JFG_TARGETSWITCH_HIT_SHAPE,
        JFG_TARGETSWITCH_HIT_GROUP,
        0,
        JFG_TARGETSWITCH_HIT_RY,
        JFG_TARGETSWITCH_HIT_RZ,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        JFG_HIT_FLAG_SOLID
    );
}

void targetswitchControl(OpaquePtr obj_raw, s32 dt) {
    JfgLevelObject *obj = obj_raw;
    JfgTargetSwitchState *state = obj->state_ptr;
    s32 step_hp;
    s32 cur_hp;
    s32 hits_left;
    s32 stage_idx;
    f32 target_anim;
    JfgTargetModelInst *model_inst;
    const JfgTargetModelData *model_data;
    s32 remaining_lit;
    s32 light_idx;

    if (state->door_opener_slot == 0U) {
        state->door_opener_slot = (u8)doorRegisterOpener((s32)state->door_id, JFG_TARGETSWITCH_OPENER_TYPE);
    }

    if (state->activated == 0U) {
        if ((state->game_flag != 0) && (mainGetGameFlag((s32)state->game_flag) != 0)) {
            obj->anim_frame = 1.0f;
            obj->hitbox->hit_value = 0;
            state->stage = JFG_TARGETSWITCH_STAGE_COUNT;
            state->activated = 1U;
            doorUnlock((s32)state->door_id, 0);
        }
    }

    cur_hp = (s32)obj->hitbox->hit_value;
    step_hp = (s32)state->hit_threshold >> 10;
    if (cur_hp < 0) {
        obj->hitbox->hit_value = 0;
        cur_hp = 0;
    }

    if (cur_hp > 0) {
        if (cur_hp < (s32)state->hit_threshold) {
            if (dt < (s32)state->cur_timer) {
                state->cur_timer = (s16)(state->cur_timer - dt);
            } else {
                state->cur_timer = state->reset_timer;
                obj->hitbox->hit_value = (s16)state->hit_threshold;
                amSndPlay(JFG_TARGETSWITCH_SFX_RESET, NULL);
            }
            cur_hp = (s32)obj->hitbox->hit_value;
        }
    }

    hits_left = cur_hp >> 8;
    stage_idx = JFG_TARGETSWITCH_STAGE_COUNT - (hits_left / step_hp);
    if ((hits_left % step_hp) != 0) {
        stage_idx -= 1;
    }

    if (stage_idx != (s32)state->stage) {
        amSndPlay(JFG_TARGETSWITCH_SFX_HIT, NULL);
        state->stage = (u8)stage_idx;
    }

    model_inst = jfgGetTargetModelInst(obj->models[obj->model_slot]);
    model_data = model_inst->model_data;

    target_anim = jfgGetTargetSwitchAnimTarget(stage_idx);
    if (target_anim < obj->anim_frame) {
        objAnimDframe(obj_raw, -JFG_TARGETSWITCH_ANIM_RATE, (f32)dt);
        if (obj->anim_frame < target_anim) {
            obj->anim_frame = target_anim;
        }
    } else {
        objAnimDframe(obj_raw, JFG_TARGETSWITCH_ANIM_RATE, (f32)dt);
        if (target_anim < obj->anim_frame) {
            obj->anim_frame = target_anim;
        }
    }

    if ((stage_idx == JFG_TARGETSWITCH_STAGE_COUNT) && (state->activated == 0U)) {
        state->activated = 1U;
        if (state->cutcamera_id != 0U) {
            cutcameraActivate((s32)state->cutcamera_id);
        }
        amDittyPlay(JFG_TARGETSWITCH_DITTY_CLEAR);
        doorUnlock((s32)state->door_id, JFG_TARGETSWITCH_UNLOCK_FLAGS);
        if (state->game_flag != 0) {
            mainSetGameFlag((s32)state->game_flag, 1);
        }
    }

    remaining_lit = stage_idx;
    for (light_idx = 0; light_idx < JFG_TARGETSWITCH_STAGE_COUNT; light_idx++) {
        JfgTargetModelTexSlot *tex_slots = model_inst->tex_slots;
        s16 *tex_frames = model_inst->tex_frame_ptrs[(s32)model_inst->active_buf_idx];
        s16 slot_val;
        s32 out_idx = 0;
        s32 slot_i;

        if (remaining_lit >= 1) {
            slot_val = JFG_TARGETSWITCH_TEX_ON;
            remaining_lit -= 1;
        } else {
            slot_val = 0;
        }

        for (slot_i = 0; slot_i < (s32)model_data->anim_tex_count; slot_i++) {
            JfgTargetModelTexSlot *slot = &tex_slots[slot_i];
            u32 tex_idx = (u32)slot->flags_and_tex_idx & 0xFFU;
            const JfgTargetTexObj *tex_obj = model_data->tex_entries[tex_idx].tex;

            if ((JFG_TARGETSWITCH_PART_BASE + (u32)light_idx) == tex_idx) {
                slot->frame_a = slot_val;
            }

            tex_frames[out_idx++] = (s16)((slot->frame_a >> 8) * tex_obj->frame_stride);
            if (slot->frame_b >= 0) {
                tex_frames[out_idx++] = (s16)((slot->frame_b >> 8) * tex_obj->frame_stride);
            }
        }
    }
}
