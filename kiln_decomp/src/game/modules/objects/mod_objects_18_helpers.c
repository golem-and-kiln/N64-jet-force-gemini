/* Reflection test helper, dragonfly patrol/wing-tilt AI, and FatBob boss shockwave init/draw helpers. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b14.h"

static void jfgB14InitShockwaveQuad(
    JfgB14ShockwaveTri *tris,
    s32 base_vtx,
    s16 u_a,
    s16 u_b,
    s16 v_max
) {
    u8 v0 = (u8)(base_vtx % 24);
    u8 v1 = (u8)((base_vtx + 1) % 24);
    u8 v2 = (u8)((base_vtx + 2) % 24);
    u8 v3 = (u8)((base_vtx + 3) % 24);

    tris[0].flags = 0x40U;
    tris[0].v_idx[0] = v0;
    tris[0].v_idx[1] = v3;
    tris[0].v_idx[2] = v1;
    tris[0].u0 = u_a;
    tris[0].v0 = 0;
    tris[0].u1 = u_b;
    tris[0].v1 = v_max;
    tris[0].u2 = u_a;
    tris[0].v2 = v_max;

    tris[1].flags = 0x40U;
    tris[1].v_idx[0] = v0;
    tris[1].v_idx[1] = v2;
    tris[1].v_idx[2] = v3;
    tris[1].u0 = u_a;
    tris[1].v0 = 0;
    tris[1].u1 = u_b;
    tris[1].v1 = 0;
    tris[1].u2 = u_b;
    tris[1].v2 = v_max;
}

s32 realreflectcreatelist_step_1(OpaquePtr obj_raw, s32 cam_word, f32 *out_plane_y) {
    JfgB14ReflectObj *obj = obj_raw;
    f32 y_bias = 0.0f;
    s32 found_reflection = 0;

    if (obj->def->render_kind == JFG_B14_RENDER_KIND_MODEL) {
        Wave8ModsObjectsJfgB14ModelInst *model_inst = obj->model_insts[obj->lod_idx];
        y_bias = (f32)model_inst->height_offset_94 * obj->scale;
    }

    if (((trackPolyHeight(obj->pos.x, obj->pos.z, out_plane_y, JFG_B14_TRACK_REFLECT_MASK) & JFG_B14_TRACK_REFLECT_MASK) != 0) &&
        ((*out_plane_y - JFG_B14_REFLECT_HEIGHT_SLOP) < obj->pos.y)) {
        found_reflection = 1;
    } else {
        const s16 *plane_heights = jfgB14GetReflectPlaneHeights();
        Vec3f ray_start;
        JfgB14RayHit ray_hit;
        s32 plane_idx;

        ray_start.x = obj->pos.x;
        ray_start.z = obj->pos.z;
        for (plane_idx = 0; plane_idx < gMod137_realreflectcreatelist_bss_2; plane_idx++) {
            f32 plane_y = (f32)plane_heights[plane_idx];
            ray_start.y = (plane_y - (obj->pos.y - plane_y)) - y_bias;
            if (trackNearestIntersection(0, jfgB14CamPosFromWord(cam_word), &ray_start, &ray_hit, 0, JFG_B14_TRACK_REFLECT_MASK) != 0) {
                found_reflection = 1;
                *out_plane_y = ray_hit.hit_pos.y;
                break;
            }
        }
    }

    return found_reflection;
}

void BTSBDragonfly(OpaquePtr obj_raw) {
    JfgB14DragonflyObj *obj = obj_raw;
    JfgB14DragonflyState *state = obj->state;

    if (state->mission_id != JFG_B14_DRAGONFLY_MISSION_IDLE) {
        if (DoesSquaddieWantToFire(0.0f, 0.0f, JFG_B14_DRAGONFLY_FIRE_FOV) != 0) {
            if ((state->mission_id != JFG_B14_DRAGONFLY_MISSION_FIRE) && (TryToSetMission(4, 5, 0U, 0U, 0U) != 0)) {
                UpdateOrSetAnim(6, 1.0f, 5);
            }
        }
    }
}

s32 DragonflyMover(OpaquePtr obj_raw) {
    JfgB14DragonflyObj *obj = obj_raw;
    JfgB14DragonflyState *state = obj->state;
    JfgB14DragonflyHomeObj *home_obj = state->home_obj;
    JfgB14DragonflyHomeCfg *home_cfg = home_obj->cfg;
    f32 vertical_range = (f32)(home_cfg->range_y * 16);
    f32 center_y = home_obj->pos.y + (f32)(home_cfg->offset_y * 16);
    f32 max_y = center_y + vertical_range;
    f32 min_y = center_y - vertical_range;
    f32 cur_y = obj->pos.y;

    if (max_y <= cur_y) {
        if ((state->wing_tilt_or_flags & 1) == 0) {
            state->wing_tilt_or_flags = (s16)(state->wing_tilt_or_flags | 1);
            TryToSetAnim(0, JFG_B14_DRAGONFLY_ANIM_DOWN, 0, 0);
        }
    } else if (cur_y <= min_y) {
        if ((state->wing_tilt_or_flags & 1) != 0) {
            s16 yaw_angle;
            s32 radial_limit;
            f32 radial_dist;

            state->wing_tilt_or_flags = (s16)(state->wing_tilt_or_flags & ~1);
            TryToSetAnim(0, JFG_B14_DRAGONFLY_ANIM_UP, 0, 0);
            yaw_angle = (s16)mathRnd(0, 0xFFFF);
            radial_limit = (s32)home_cfg->range_xz * 16;
            radial_dist = (f32)mathRnd(-radial_limit, radial_limit);
            state->target_pos.x = (Cosf((s32)yaw_angle) * radial_dist) + (home_obj->pos.x + (f32)(home_cfg->offset_x * 16));
            state->target_pos.z = (Sinf((u32)(s32)yaw_angle) * radial_dist) + (home_obj->pos.z + (f32)(home_cfg->offset_z * 16));
        }
    }

    if ((state->wing_tilt_or_flags & 1) != 0) {
        state->target_pos.y = min_y - 10.0f;
        obj->anim_mode = 0;
    } else {
        state->target_pos.y = max_y + 10.0f;
        obj->anim_mode = 8;
    }

    return TryToUpdateAnim(0U, 1.0f);
}

void DragonflyTilt(OpaquePtr obj_raw, BytePtr *tilt_cursor) {
    JfgB14DragonflyObj *obj = obj_raw;
    JfgB14DragonflyState *state = obj->state;
    s16 *out_joints = *jfgB14BytePtrPtrToS16PtrPtr(tilt_cursor);
    OpaquePtr next_raw;

    out_joints[0] = JFG_B14_DRAGONFLY_JOINT_L;
    out_joints[2] = JFG_B14_DRAGONFLY_JOINT_R;

    if ((state->flags_00 & JFG_B14_DRAGONFLY_FLAG_WING_OSC) == 0) {
        out_joints[1] = (s16)mathRnd(-JFG_B14_DRAGONFLY_TILT_RAND_MAX, JFG_B14_DRAGONFLY_TILT_RAND_MAX);
        out_joints[3] = (s16)mathRnd(-JFG_B14_DRAGONFLY_TILT_RAND_MAX, JFG_B14_DRAGONFLY_TILT_RAND_MAX);
    } else {
        out_joints[1] = state->wing_tilt_or_flags;
        out_joints[3] = (s16)(-state->wing_tilt_or_flags);
        state->wing_phase = (s16)(state->wing_phase + (iDeltaTime * JFG_B14_DRAGONFLY_WING_SPEED));
        state->wing_tilt_or_flags = (s16)(s32)(Sinf((u32)(s32)state->wing_phase) * gMod141_btsbdragonfly_data_1);
    }

    out_joints += 4;
    next_raw = out_joints;
    *tilt_cursor = next_raw;
}

void fatbobdrawshockwave_step_1(s16 age, f32 *out_x, f32 *out_y, f32 *out_z) {
    const JfgB14BossTrailSample *samples = jfgB14GetFatBobTrailSamples();
    s32 head = gMod143_fatbobdrawshockwave_bss_2;
    s32 idx = head;
    s32 remaining = age;

    while (remaining > 0) {
        idx--;
        if (idx < 0) {
            idx = JFG_B14_FATBOB_TRAIL_LAST_IDX;
        }
        if (idx == head) {
            break;
        }
        remaining -= (s32)samples[idx].age_delta;
    }

    *out_x = samples[idx].pos.x;
    *out_y = samples[idx].pos.y;
    *out_z = samples[idx].pos.z;
}

void fatbobdrawshockwave_step_2(OpaquePtr obj_raw, s16 target_id, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgB14ShockwaveObj *obj = obj_raw;

    switch ((s32)target_id) {
    case -1:
        *out_x = obj->pos.x + 332.0f;
        *out_y = obj->pos.y + 183.0f;
        *out_z = obj->pos.z - 388.0f;
        break;
    case -2:
        *out_x = obj->pos.x - 332.0f;
        *out_y = obj->pos.y + 183.0f;
        *out_z = obj->pos.z - 388.0f;
        break;
    case -3: {
        s32 poly_id;

        do {
            poly_id = mathRnd(9, 0x10);
        } while (poly_id == gMod143_fatbobdrawshockwave_data_3);
        gMod143_fatbobdrawshockwave_data_3 = poly_id;
        squadsGetChildPolyPosition(poly_id, out_x, out_y, out_z);
        break;
    }
    case -4:
        squadsGetChildPolyPosition(mathRnd(0xB, 0xC), out_x, out_y, out_z);
        break;
    case -5:
        squadsGetChildPolyPosition(mathRnd(9, 0xA), out_x, out_y, out_z);
        break;
    case -6:
        squadsGetChildPolyPosition(mathRnd(0xD, 0xE), out_x, out_y, out_z);
        break;
    case -7:
        squadsGetChildPolyPosition(mathRnd(0xF, 0x10), out_x, out_y, out_z);
        break;
    case -8:
        fatbobdrawshockwave_step_1((s16)objTvTimes(0x28), out_x, out_y, out_z);
        break;
    default:
        squadsGetChildPolyPosition((s32)target_id, out_x, out_y, out_z);
        break;
    }
}

void FatBobDrawShockWave(BytePtr *dl_cursor, s32 *mtx_cursor, OpaquePtr obj_raw) {
    JfgB14ShockwaveObj *obj = obj_raw;
    JfgB14ShockwaveState *state = obj->state;
    BytePtr dl = *dl_cursor;
    s32 mtx = *mtx_cursor;
    JfgB14ShockwaveVtx *ring_verts;
    u32 vtx0_seg0;
    u32 vtx1_seg0;
    u32 vtx2_seg0;

    fxCpuTextureRequired(JFG_B14_FATBOB_TEX_SLOT, gMod143_fatbobdrawshockwave_bss_13);
    texDPTextureX(&dl, gMod143_fatbobdrawshockwave_bss_13, JFG_B14_TEX_MODE_DEFAULT, 0);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_SETENVCOLOR, 0xFFFF00FFU);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_SETPRIMCOLOR, 0xE5000000U);
    camPushModelMtx(&dl, &mtx, jfgB14ObjAddrWord(obj_raw), 1.0f, 0.0f);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_RDPPIPESYNC, 0U);

    ring_verts = &state->verts[state->buf_idx * JFG_B14_FATBOB_RING_VTX_STRIDE];
    vtx0_seg0 = jfgB14Seg0Addr(&ring_verts[0]);
    vtx1_seg0 = jfgB14Seg0Addr(&ring_verts[22]);
    vtx2_seg0 = jfgB14Seg0Addr(&ring_verts[44]);

    jfgB14EmitGfxCmd(&dl, ((((vtx0_seg0 & 6U) | 0xC0U) & 0xFFU) << 16) | JFG_B14_GFX_CMD_VTX | 0xF8U, vtx0_seg0);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_TRI_12, jfgB14Seg0Addr(&state->tris[0]));
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_TRI_10, jfgB14Seg0Addr(&state->tris[12]));

    jfgB14EmitGfxCmd(&dl, ((((vtx1_seg0 & 6U) | 0xC0U) & 0xFFU) << 16) | JFG_B14_GFX_CMD_VTX | 0xF8U, vtx1_seg0);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_TRI_12, jfgB14Seg0Addr(&state->tris[22]));
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_TRI_10, jfgB14Seg0Addr(&state->tris[34]));

    jfgB14EmitGfxCmd(&dl, ((((vtx2_seg0 & 6U) | 0x30U) & 0xFFU) << 16) | JFG_B14_GFX_CMD_VTX | 0x44U, vtx2_seg0);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_TRI_4, jfgB14Seg0Addr(&state->tris[44]));

    camPopModelMtx(&dl);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_RDPPIPESYNC, 0U);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_SETPRIMCOLOR, JFG_B14_COLOR_WHITE);
    jfgB14EmitGfxCmd(&dl, JFG_B14_GFX_CMD_SETENVCOLOR, JFG_B14_COLOR_WHITE);

    *dl_cursor = dl;
    *mtx_cursor = mtx;
}

void FatBobShockWaveInit(OpaquePtr obj_raw, s32 setup_arg) {
    JfgB14ShockwaveObj *obj = obj_raw;
    JfgB14ShockwaveState *state = obj->state;
    JfgB14TextureDesc *tex_desc = jfgB14GetFatBobTexDesc();
    s16 tex_u_min = 0;
    s16 tex_u_max;
    s16 tex_v_max;
    s32 i;
    s32 base_vtx = 0;
    s32 tri_idx = 0;

    (void)setup_arg;

    for (i = 0; i < JFG_B14_FATBOB_SHOCKWAVE_VERTS; i++) {
        state->verts[i].x = 0;
        state->verts[i].y = 0;
        state->verts[i].z = 0;
        state->verts[i].r = 0xFFU;
        state->verts[i].g = 0xFFU;
        state->verts[i].b = 0xFFU;
        state->verts[i].a = 0xFFU;
    }

    tex_desc->flags_06 = (s16)(tex_desc->flags_06 & ~0x0100);
    state->hit_player = 0U;
    fxCpuTextureRequired(JFG_B14_FATBOB_TEX_SLOT, gMod143_fatbobdrawshockwave_bss_13);

    tex_desc = jfgB14GetFatBobTexDesc();
    tex_u_max = (s16)((tex_desc->width - 1U) << 5);
    tex_v_max = (s16)((tex_desc->height - 1U) << 5);

    while (tri_idx < JFG_B14_FATBOB_SHOCKWAVE_TRIS) {
        s32 next_vtx = base_vtx + 2;

        jfgB14InitShockwaveQuad(&state->tris[tri_idx], base_vtx, tex_u_min, tex_u_max, tex_v_max);
        if (next_vtx >= 0x15) {
            next_vtx = 0;
        }
        jfgB14InitShockwaveQuad(&state->tris[tri_idx + 2], next_vtx, tex_u_max, tex_u_min, tex_v_max);
        base_vtx = next_vtx + 2;
        if (base_vtx >= 0x15) {
            base_vtx = 0;
        }
        tri_idx += 4;
    }
}
