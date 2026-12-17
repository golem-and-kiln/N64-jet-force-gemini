/* Player/camera rig orientation, part kinematics, and weapon selection helpers. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b05.h"

s32 level_helper_17(OpaquePtr player_raw) {
    /* game_api.h retains a 1-arg signature; MIPS dispatches on mode ($a1+1) to an overlay jump. */
    JfgCharRigState *player = player_raw;

    switch (player->mode) {
    case 0:
    case 4:
    case 1:
    case 5:
    case 2:
    case 6:
        return TrapDanglingJump(NULL, NULL, 0.0f);
    default:
        return 1;
    }
}

s16 dAngle(s16 cur_angle, s16 target_angle, f32 step_frac) {
    s32 delta = (target_angle - cur_angle) & 0xFFFF;
    s32 neg_delta = (cur_angle - target_angle) & 0xFFFF;

    if (neg_delta < delta) {
        delta = -neg_delta;
    }
    return (s16)(cur_angle + (s32)((f32)delta * step_frac));
}

void level_helper_18(OpaquePtr cam_raw, OpaquePtr player_raw, OpaquePtr target_vec_raw, s32 dt) {
    JfgCamRig *cam = cam_raw;
    JfgCharRigState *player = player_raw;
    const Vec3f *target_vec = target_vec_raw;
    s32 active = 0;
    s16 yaw = 0;
    s16 pitch = 0;

    switch (player->mode) {
    case 0:
    case 4:
    case 1:
    case 5:
        if ((player->state_568 == 2) || (player->state_568 == 0xA)) {
            active = 1;
        }
        break;
    case 2:
    case 6:
    case 3:
    case 7:
        if ((player->rig->active_mask & player->active_part_mask) != 0) {
            active = 1;
        }
        break;
    default:
        break;
    }

    if (active != 0) {
        f32 sin_rx = Sinf((u32)(-(s32)cam->rot_x));
        f32 cos_rx = Cosf(-(s32)cam->rot_x);
        f32 tx = target_vec->x;
        f32 ty = target_vec->y;
        f32 tz = target_vec->z;
        f32 rot_z = (tz * cos_rx) - (tx * sin_rx);
        f32 neg_rot_x = -((tz * sin_rx) + (tx * cos_rx));

        yaw = (s16)Arctanf(neg_rot_x, ty);
        pitch = (s16)Arctanf(rot_z, ty);
    }

    pitch = (s16)(pitch + player->angle_off_11E);
    yaw = (s16)(yaw + player->angle_off_120);
    cam->rot_z = dAngle(cam->rot_z, yaw, 1.0f - Powerf(gEngineDataVar_746, dt));
    cam->rot_y = dAngle(cam->rot_y, pitch, 1.0f - Powerf(gEngineDataVar_747, dt));
}

void level_helper_19(OpaquePtr cam_raw, OpaquePtr player_raw, f32 dt) {
    JfgCamRig *cam = cam_raw;
    JfgCharRigState *player = player_raw;
    s16 rpy[3];
    f32 step_dt;
    s8 timer;
    s32 i;

    rpy[0] = cam->rot_x;
    if ((player->state_568 == 4) && ((player->mode & 3U) != 2U)) {
        rpy[1] = player->aim_rot_y;
        rpy[2] = player->aim_rot_z;
    } else {
        rpy[1] = cam->rot_y;
        rpy[2] = cam->rot_z;
    }

    timer = player->part_timer;
    if (timer > 0) {
        s32 remaining = (s32)timer - (s32)dt;

        if (remaining >= 0) {
            player->part_timer = (s8)remaining;
            step_dt = dt;
        } else {
            player->part_timer = 0;
            step_dt = (f32)timer;
        }
    } else {
        step_dt = 0.0f;
    }

    for (i = 0; i < (s32)player->part_count; i++) {
        Vec3f *base_pos = &player->part_base_pos[i];
        Vec3f *world_pos = &player->part_world_pos[i];
        const Vec3f *vel = &player->part_vel[i];

        if (step_dt > 0.0f) {
            base_pos->x += vel->x * step_dt;
            base_pos->y += vel->y * step_dt;
            base_pos->z += vel->z * step_dt;
        }

        world_pos->x = base_pos->x;
        world_pos->y = base_pos->y;
        world_pos->z = base_pos->z;

        if (player->rig->parts[i]->active_flag != 0) {
            mathOneFloatRPY(rpy, world_pos);
        }

        world_pos->x += cam->pos.x;
        world_pos->y += cam->pos.y;
        world_pos->z += cam->pos.z;
    }
}

void level_helper_20(OpaquePtr cam_raw, OpaquePtr player_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    const JfgCamRig *cam = cam_raw;
    JfgCharRigState *player = player_raw;
    JfgPlayerMtxState *mtx_state = player->render_slot->mtx_state;
    u8 cur_idx = mtx_state->active_mtx_idx;
    Mtx44 *prev_mtx = &mtx_state->matrices[(cur_idx ^ 1U) & 0xFFU];
    Mtx44 *cur_mtx = &mtx_state->matrices[cur_idx];
    Vec3f interp;
    Vec3f offset_pos;
    Vec3f start_xfm;
    Vec3f end_xfm;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scaled_x;
    f32 scaled_y;
    f32 scaled_z;
    s16 angles[3];

    interp.x = player->interp_start.x + (player->interp_t * (player->interp_end.x - player->interp_start.x));
    interp.y = player->interp_start.y + (player->interp_t * (player->interp_end.y - player->interp_start.y));
    interp.z = player->interp_start.z + (player->interp_t * (player->interp_end.z - player->interp_start.z));

    mathMtxXFMF(prev_mtx, interp.x, interp.y, interp.z, &offset_pos.x, &offset_pos.y, &offset_pos.z);
    offset_pos.x -= cam->pos.x;
    offset_pos.y -= cam->pos.y;
    offset_pos.z -= cam->pos.z;

    mathMtxXFMF(
        cur_mtx,
        player->interp_start.x,
        player->interp_start.y,
        player->interp_start.z,
        &start_xfm.x,
        &start_xfm.y,
        &start_xfm.z
    );
    mathMtxXFMF(
        cur_mtx,
        player->interp_end.x,
        player->interp_end.y,
        player->interp_end.z,
        &end_xfm.x,
        &end_xfm.y,
        &end_xfm.z
    );

    dx = end_xfm.x - start_xfm.x;
    dy = end_xfm.y - start_xfm.y;
    dz = end_xfm.z - start_xfm.z;

    player->angle_182 = (s16)((Arctanf(dx, dz) - JFG_ANGLE_90_DEG) & JFG_ANGLE_ALIGN_MASK);
    player->angle_17E = (s16)(Arctanf(dy, sqrtf((dx * dx) + (dz * dz))) & JFG_ANGLE_ALIGN_MASK);

    scaled_x = (player->interp_t * dx) + start_xfm.x;
    scaled_y = (player->interp_t * dy) + start_xfm.y;
    scaled_z = (player->interp_t * dz) + start_xfm.z;
    player->height_178 = scaled_y;

    angles[0] = (s16)(-player->angle_122);
    angles[1] = 0;
    angles[2] = (s16)(-player->angle_126);
    mathOneFloatYPR(angles, &offset_pos);

    angles[0] = player->angle_182;
    angles[1] = 0;
    angles[2] = player->angle_17E;
    mathOneFloatRPY(angles, &offset_pos);

    *out_x = scaled_x - offset_pos.x;
    *out_y = scaled_y - offset_pos.y;
    *out_z = scaled_z - offset_pos.z;
}

void level_helper_21(OpaquePtr cam_raw, f32 dt) {
    JfgCamRig *cam = cam_raw;
    f32 cur = cam->blend_cur;
    f32 target = cam->blend_target;

    if (cur < target) {
        cam->blend_cur = cur + ((((target - cur) * JFG_CAM_BLEND_RATE) + gEngineDataVar_751) * dt);
        if (target <= cam->blend_cur) {
            cam->blend_cur = target;
            cam->blend_target = 1.0f;
        }
    } else {
        cam->blend_cur = cur + ((((target - cur) * JFG_CAM_BLEND_RATE) - gEngineDataVar_752) * dt);
        if (cam->blend_cur <= target) {
            cam->blend_cur = target;
            cam->blend_target = 1.0f;
        }
    }
}

s32 level_helper_22(OpaquePtr char_state_raw, s32 target_weapon) {
    const JfgCharWeaponState *char_state = char_state_raw;
    s32 target_bit = 1 << (target_weapon & 31);
    s32 cur_bit = 1 << char_state->current_weapon;
    s32 fwd_steps = 0;
    s32 bwd_steps = 0;

    if (cur_bit != target_bit) {
        u16 mask = char_state->weapon_mask;
        s32 scan_bit = cur_bit;

        do {
            if ((mask & scan_bit) != 0) {
                fwd_steps++;
            }
            scan_bit <<= 1;
            if (scan_bit == JFG_WEAPON_MASK_WRAP_BIT) {
                scan_bit = 1;
            }
        } while (scan_bit != target_bit);

        scan_bit = cur_bit;
        do {
            if ((mask & scan_bit) != 0) {
                bwd_steps++;
            }
            if (scan_bit == 1) {
                scan_bit = JFG_WEAPON_MASK_WRAP_BIT;
            }
            scan_bit >>= 1;
        } while (scan_bit != target_bit);
    }

    if (bwd_steps < fwd_steps) {
        return 1;
    }
    return 2;
}

s32 level_helper_23(s16 *player_raw, OpaquePtr char_state_raw) {
    const JfgCharWeaponState *char_state = char_state_raw;
    u8 weapon_idx;

    if (gEngineDataVar_334 != 0) {
        return 1;
    }

    weapon_idx = char_state->current_weapon;
    if ((weapon_idx == 0) || (char_state->weapon_ammo[weapon_idx] != 0)) {
        return 1;
    }

    if (weapon_idx == JFG_WEAPON_SLOT_SPECIAL) {
        OpaquePtr player_opaque = player_raw;
        const JfgCharRigState *player = player_opaque;
        const JfgEntityRecord *held_obj = player->held_obj;

        if ((held_obj != NULL) && (held_obj->tag_high == JFG_HELD_ENTITY_TAG_SPECIAL)) {
            return 1;
        }
    }

    return 0;
}
