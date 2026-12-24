/* Animation path decoding/cleanup and object hitbox pool/attachment initialization. */

#include <math.h>
#include <stddef.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b01.h"

void menu_helper_11(s32 path_id) {
    Wave3bMenuRenderJfgAnimPathEntry **paths = jfgGetAnimPathTable();
    s32 idx = path_id & 0xFF;
    Wave3bMenuRenderJfgAnimPathEntry *entry = paths[idx];

    if (entry != NULL) {
        if (entry->obj != NULL) {
            objFreeObject(entry->obj);
        }
        /* TODO: binary passes entry in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    paths[idx] = NULL;
}

void menu_helper_12(
    s32 node_count,
    OpaquePtr nodes_raw,
    OpaquePtr stream_raw,
    BytePtr *out_nodes_end,
    BytePtr *out_stream_end
) {
    Wave3bMenuRenderJfgAnimPathNode *node = nodes_raw;
    BytePtr stream = stream_raw;
    s32 remaining = node_count;

    if (remaining > 0) {
        f32 speed_scale = gEngineDataVar_1000;

        do {
            s32 speed_mode;
            u32 raw_speed;
            u32 raw_duration;

            menu_helper_3(&stream);
            node->param_06 = (s8)menu_helper_4(8);
            speed_mode = menu_helper_4(1);
            node->path_mode_07 = (s8)menu_helper_4(1);
            node->pos.x = (f32)menu_helper_5(0x12) * JFG_ANIM_NODE_POS_SCALE;
            node->pos.y = (f32)menu_helper_5(0x12) * JFG_ANIM_NODE_POS_SCALE;
            node->pos.z = (f32)menu_helper_5(0x12) * JFG_ANIM_NODE_POS_SCALE;
            node->rot_x = (s16)(menu_helper_4(0xC) << 4);
            node->rot_y = (s16)(menu_helper_4(0xC) << 4);
            node->rot_z = (s16)(menu_helper_4(0xC) << 4);
            raw_speed = (u32)menu_helper_4(0xC);
            node->speed = (f32)raw_speed * speed_scale;
            if (speed_mode == 0) {
                node->speed *= JFG_ANIM_NODE_SPEED_DAMP;
            }
            node->ang_vel_x = (s16)(menu_helper_5(0xC) << 2);
            node->ang_vel_y = (s16)(menu_helper_5(0xC) << 2);
            node->ang_vel_z = (s16)(menu_helper_5(0xC) << 2);
            raw_duration = (u32)menu_helper_4(0xC);
            node->link_tag = 0;
            node->duration = (f32)raw_duration * JFG_ANIM_NODE_DUR_SCALE;
            menu_helper_6();
            remaining--;
            node++;
        } while (remaining > 0);
    }

    if (out_nodes_end != NULL) {
        *out_nodes_end = jfgAnimPathNodeAsBytes(node);
    }
    if (out_stream_end != NULL) {
        *out_stream_end = stream;
    }
}

void menu_helper_13(void) {
    s32 *slots = jfgGetAnimSndSlots();
    s32 i;

    for (i = 0; i < JFG_ANIM_SND_SLOT_COUNT; i++) {
        if (slots[i] != 0) {
            /* TODO: binary passes slots[i] in $a0; game_api.h types amSndStop(void). */
            amSndStop();
            slots[i] = 0;
        }
    }
}

void menu_helper_14(void) {
    const u32 *table = jfgGetAnimPathDataTable();
    Wave3bMenuRenderJfgAnimPathEntry **paths = jfgGetAnimPathTable();
    s32 path_count = (s32)((table[0] >> 24) & 0xFFU);
    s32 i;

    menu_helper_10();
    for (i = 0; i < path_count; i++) {
        u32 desc = table[1 + i];
        u32 byte_offset = desc & 0xFFFFFFU;
        u32 path_id = (desc >> 24) & 0xFFU;
        const JfgAnimPathRomHeader *src = jfgGetAnimPathRomHeader(table, byte_offset);
        s32 alloc_bytes = (s32)(((u32)src->node_count * 0x2CU) + 0x34U);
        Wave3bMenuRenderJfgAnimPathEntry *entry = mmAlloc(alloc_bytes, JFG_MM_TAG_ANIMPATH);

        paths[path_id] = entry;
        if (entry != NULL) {
            u8 param_07 = src->param_07;

            entry->nodes = (src->node_count > 0U) ? jfgAnimPathTrailNodes(entry) : NULL;
            entry->obj = NULL;
            entry->param_02 = src->param_02;
            entry->param_00 = src->param_01;
            entry->param_04 = src->param_04;
            entry->param_06 = src->param_06;
            entry->flags_16 = 0;
            entry->param_07 = param_07;
            if ((param_07 & JFG_ANIM_PATH_LOOP_FLAG) != 0U) {
                entry->flags_16 = JFG_ANIM_PATH_LOOP_FLAG;
                entry->param_07 = (u8)(param_07 & JFG_ANIM_PATH_PARAM_MASK);
            }
            entry->node_count = src->node_count;
            animseqResetPath((s32)path_id);
            menu_helper_12(
                (s32)entry->node_count,
                entry->nodes,
                jfgGetAnimPathRomStream(src),
                NULL,
                NULL
            );
            animseqLinkNodes((s32)path_id);
        }
    }
}

void hitInit(void) {
    gEngineStateVar_582 = mmAlloc(JFG_HIT_ALLOC_2D_BYTES, JFG_MM_TAG_HIT_ALLOC);
    gEngineStateVar_583 = mmAlloc(JFG_HIT_ALLOC_LIST_BYTES, JFG_MM_TAG_HIT_ALLOC);
    gEngineStateVar_584 = mmAlloc(JFG_HIT_ALLOC_LIST_BYTES, JFG_MM_TAG_HIT_ALLOC);
}

void hitReset(void) {
    const JfgHitLevelHeader *lvl;

    gEngineStateVar_581 = 0;
    lvl = jfgGetHitLevelHeader();
    gEngineStateVar_589 = mmAlloc((s32)lvl->hit_block_count * 0x30, JFG_MM_TAG_HIT_ALLOC);
    gEngineStateVar_586 = mmAlloc((s32)lvl->hit_entry_count * 4, JFG_MM_TAG_HIT_ALLOC);
    gEngineStateVar_587 = mmAlloc((s32)lvl->hit_entry_count * 2, JFG_MM_TAG_HIT_ALLOC);
    gEngineStateVar_588 = mmAlloc((s32)lvl->hit_entry_count * 2, JFG_MM_TAG_HIT_ALLOC);
}

void hitFree(void) {
    /* TODO: binary passes gEngineStateVar_589, 586, 587, 588 in $a0; game_api.h types mmFree(void). */
    mmFree();
    mmFree();
    mmFree();
    mmFree();
}

void hitInitObjectHit(
    f32 *obj_raw_f32,
    s16 health_06,
    s8 shape_type,
    s8 hit_group,
    s16 off_x,
    s16 off_y,
    s16 off_z,
    f32 scale_xz,
    f32 scale_y,
    f32 mass,
    f32 impulse_scale,
    u16 flags_0A
) {
    OpaquePtr obj_opaque = obj_raw_f32;
    JfgHitActorObj *obj = obj_opaque;
    JfgHitbox *hitbox = obj->hitbox;
    Vec3f offset_vec;
    u8 flags_08;

    if (hitbox == NULL) {
        return;
    }

    hitbox->health_06 = health_06;
    hitbox->shape_flags = (u8)shape_type;
    hitbox->hit_state_31 = 0;
    hitbox->hit_group = hit_group;
    hitbox->off_x = off_x;
    hitbox->off_y = off_y;
    hitbox->off_z = off_z;
    hitbox->prev_pos = obj->pos;

    if ((off_x | off_y | off_z) != 0) {
        offset_vec.x = (f32)off_x;
        offset_vec.y = (f32)off_y;
        offset_vec.z = (f32)off_z;
        mathOneFloatRPY(&obj->rot_x, &offset_vec);
        hitbox->prev_pos.x += offset_vec.x * obj->scale;
        hitbox->prev_pos.y += offset_vec.y * obj->scale;
        hitbox->prev_pos.z += offset_vec.z * obj->scale;
    }

    hitbox->pos = hitbox->prev_pos;
    hitbox->radius_xz = obj->scale * scale_xz;
    hitbox->radius_y = obj->scale * scale_y;
    hitbox->mass = mass;
    hitbox->hit_hp_2E = JFG_HIT_DEFAULT_HEALTH;
    hitbox->max_hp_2F = JFG_HIT_DEFAULT_HEALTH;
    flags_08 = (u8)(hitbox->flags_08 | JFG_HIT_FLAG_08_ACTIVE);
    hitbox->hit_cooldown_2C = 0;
    hitbox->flags_08 = (u8)(flags_08 & JFG_HIT_FLAG_08_MASK);
    hitbox->impulse_scale = impulse_scale;
    hitbox->flags_0A = flags_0A;

    if ((hitbox->sub_count != 0) && (obj->model_id != JFG_HIT_MODEL_SKIP_ID)) {
        JfgHitModelInst *model_inst = obj->model_slots[0];
        JfgHitModelDef *model_def = model_inst->model_def;
        JfgHitAttachEntry *attach = model_def->attach_list;
        JfgHitSubSphere *sub = hitbox->sub_hits;
        Vec3f *world_pts = model_inst->world_pts;
        s16 count = hitbox->sub_count;
        s32 i;

        for (i = 0; i < count; i++) {
            f32 sub_radius;

            if (model_def->anim_count != 0) {
                sub[i].prev_pos = world_pts[i];
            } else {
                JfgHitModelVtx *vtx = &model_inst->vertices[attach[i].vtx_idx];

                offset_vec.x = (f32)vtx->x;
                offset_vec.y = (f32)vtx->y;
                offset_vec.z = (f32)vtx->z;
                mathOneFloatRPY(&obj->rot_x, &offset_vec);
                sub[i].prev_pos.x = offset_vec.x + obj->pos.x;
                sub[i].prev_pos.y = offset_vec.y + obj->pos.y;
                sub[i].prev_pos.z = offset_vec.z + obj->pos.z;
            }
            sub_radius = attach[i].radius * obj->scale;
            sub[i].radius_xz = sub_radius;
            sub[i].radius_y = sub_radius;
        }
    }
}

void menu_helper_15(f32 *obj_raw_f32, OpaquePtr hitbox_raw) {
    OpaquePtr obj_opaque = obj_raw_f32;
    JfgHitActorObj *obj = obj_opaque;
    JfgHitbox *hitbox = hitbox_raw;
    JfgHitSubSphere *sub = hitbox->sub_hits;
    Vec3f *world_pts = obj->model_slots[obj->active_model_slot]->world_pts;
    f32 min_x = world_pts[0].x - sub[0].radius_xz;
    f32 max_x = world_pts[0].x + sub[0].radius_xz;
    f32 min_y = world_pts[0].y - sub[0].radius_y;
    f32 max_y = world_pts[0].y + sub[0].radius_y;
    f32 min_z = world_pts[0].z - sub[0].radius_xz;
    f32 max_z = world_pts[0].z + sub[0].radius_xz;
    s16 sub_count = hitbox->sub_count;
    f32 center_x;
    f32 center_y;
    f32 center_z;
    f32 half_dx;
    f32 half_dz;
    f32 xz_sq;
    s32 i;

    for (i = 1; i < sub_count; i++) {
        f32 px = world_pts[i].x;
        f32 py = world_pts[i].y;
        f32 pz = world_pts[i].z;
        f32 rxz = sub[i].radius_xz;
        f32 ry = sub[i].radius_y;

        if ((px - rxz) < min_x) {
            min_x = px - rxz;
        }
        if ((py - ry) < min_y) {
            min_y = py - ry;
        }
        if ((pz - rxz) < min_z) {
            min_z = pz - rxz;
        }
        if (max_x < (px + rxz)) {
            max_x = px + rxz;
        }
        if (max_y < (py + ry)) {
            max_y = py + ry;
        }
        if (max_z < (pz + rxz)) {
            max_z = pz + rxz;
        }
    }

    center_x = (min_x + max_x) * 0.5f;
    center_y = (min_y + max_y) * 0.5f;
    center_z = (min_z + max_z) * 0.5f;
    half_dx = max_x - center_x;
    half_dz = max_z - center_z;
    xz_sq = (half_dx * half_dx) + (half_dz * half_dz);

    if (hitbox->shape_flags == JFG_HIT_SHAPE_SPHERE) {
        f32 half_dy = max_y - center_y;
        f32 radius = sqrtf((half_dy * half_dy) + xz_sq);

        hitbox->radius_xz = radius;
        hitbox->radius_y = radius;
    } else {
        hitbox->radius_xz = sqrtf(xz_sq);
        hitbox->radius_y = max_y - center_y;
    }

    hitbox->pos.x = center_x;
    hitbox->pos.y = center_y;
    hitbox->pos.z = center_z;
    hitbox->off_x = (s16)(s32)(center_x - obj->pos.x);
    hitbox->off_y = (s16)(s32)(center_y - obj->pos.y);
    hitbox->off_z = (s16)(s32)(center_z - obj->pos.z);
}

s32 menu_helper_16(f32 *obj_raw_f32, OpaquePtr hitbox_raw) {
    OpaquePtr obj_opaque = obj_raw_f32;
    JfgHitActorObj *obj = obj_opaque;
    JfgHitbox *hitbox = hitbox_raw;
    s16 sub_count = hitbox->sub_count;

    if ((sub_count != 0) && (obj->model_id != JFG_HIT_MODEL_SKIP_ID)) {
        JfgHitModelInst *model_inst = obj->model_slots[0];
        JfgHitModelDef *model_def = model_inst->model_def;
        JfgHitAttachEntry *attach = model_def->attach_list;
        JfgHitSubSphere *sub = hitbox->sub_hits;
        Vec3f *world_pts = model_inst->world_pts;
        s32 i;

        for (i = 0; i < sub_count; i++) {
            sub[i].flags_0A &= (u16)~(JFG_HIT_FLAG_0A_HIT | JFG_HIT_FLAG_0A_SUB_HIT);
            sub[i].prev_pos = sub[i].pos;

            if (model_def->anim_count != 0) {
                sub[i].pos = world_pts[i];
            } else {
                JfgHitModelVtx *vtx = &model_inst->vertices[attach[i].vtx_idx];
                Vec3f offset_vec;

                offset_vec.x = (f32)vtx->x;
                offset_vec.y = (f32)vtx->y;
                offset_vec.z = (f32)vtx->z;
                mathOneFloatRPY(&obj->rot_x, &offset_vec);
                sub[i].pos.x = offset_vec.x + obj->pos.x;
                sub[i].pos.y = offset_vec.y + obj->pos.y;
                sub[i].pos.z = offset_vec.z + obj->pos.z;
            }

            if ((sub[i].shape_flags & JFG_HIT_SUB_FLAG_DIRTY) != 0U) {
                f32 sub_radius = obj->scale * attach[i].radius;

                sub[i].radius_xz = sub_radius;
                sub[i].radius_y = sub_radius;
                sub[i].shape_flags &= (u8)~JFG_HIT_SUB_FLAG_DIRTY;
                sub[i].prev_pos = sub[i].pos;
            }
        }

        if (obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) {
            menu_helper_15(obj_raw_f32, hitbox_raw);
        }
    }

    return 0;
}
