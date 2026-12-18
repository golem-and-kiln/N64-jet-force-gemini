/* Third-person follow camera controller: updates camera yaw, preset blending, collision clamping, and target push-out. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b09.h"

static f32 lvlCamLerpStep(f32 current, f32 target, f32 alpha) {
    return current + ((target - current) * alpha);
}

static f32 lvlCamSmoothFactor(u8 smooth_enabled, f32 decay_base, s32 dt_frames) {
    if (smooth_enabled == 0) {
        return 1.0f;
    }
    return 1.0f - Powerf(decay_base, dt_frames);
}

static void lvlCamLerpPreset(JfgCamPreset *dst, const JfgCamPreset *src, f32 alpha) {
    dst->look_offset_x = lvlCamLerpStep(dst->look_offset_x, src->look_offset_x, alpha);
    dst->look_offset_y = lvlCamLerpStep(dst->look_offset_y, src->look_offset_y, alpha);
    dst->look_offset_z = lvlCamLerpStep(dst->look_offset_z, src->look_offset_z, alpha);
    dst->dist = lvlCamLerpStep(dst->dist, src->dist, alpha);
    dst->height = lvlCamLerpStep(dst->height, src->height, alpha);
    dst->yaw_rate = lvlCamLerpStep(dst->yaw_rate, src->yaw_rate, alpha);
    dst->angle_yaw_rate = lvlCamLerpStep(dst->angle_yaw_rate, src->angle_yaw_rate, alpha);
    dst->angle_pitch_rate = lvlCamLerpStep(dst->angle_pitch_rate, src->angle_pitch_rate, alpha);
    dst->pos_lerp_rate = lvlCamLerpStep(dst->pos_lerp_rate, src->pos_lerp_rate, alpha);
}

static void lvlCamUpdateYawOffset(
    JfgPlayerCamState *player,
    f32 dt_frames,
    s32 dt_int,
    u32 center_held,
    u32 action_masked,
    s16 *out_manual_turn
) {
    f32 speed_thresh = (player->move_mode == 2) ? 0.5f : 0.75f;
    s16 manual_turn = 0;

    if ((player->move_speed < -speed_thresh) || (player->move_speed > speed_thresh)) {
        player->cam_yaw_decaying = 1;
    }

    if ((action_masked != 0U) || (center_held != 0U)) {
        player->cam_yaw_decaying = 1;
    } else if (((u32)controlKeys & JFG_CAM_KEY_ROT_RIGHT) != 0U) {
        player->cam_yaw_offset = (s16)(player->cam_yaw_offset - (dt_int << JFG_CAM_YAW_STEP_SHIFT));
        manual_turn = 1;
        player->cam_yaw_decaying = 0;
    } else if (((u32)controlKeys & JFG_CAM_KEY_ROT_LEFT) != 0U) {
        player->cam_yaw_offset = (s16)(player->cam_yaw_offset + (dt_int << JFG_CAM_YAW_STEP_SHIFT));
        manual_turn = 1;
        player->cam_yaw_decaying = 0;
    }

    (void)dt_frames;

    if (player->cam_yaw_offset > JFG_CAM_YAW_OFFSET_MAX) {
        player->cam_yaw_offset = JFG_CAM_YAW_OFFSET_MAX;
    }
    if (player->cam_yaw_offset < JFG_CAM_YAW_OFFSET_MIN) {
        player->cam_yaw_offset = JFG_CAM_YAW_OFFSET_MIN;
    }

    if (player->cam_yaw_decaying != 0) {
        f32 decay = (center_held != 0U) ? gEngineDataVar_680 : gEngineDataVar_681;
        player->cam_yaw_offset = (s16)(s32)((f32)player->cam_yaw_offset * decay);
        if ((player->cam_yaw_offset >= JFG_CAM_YAW_DEADZONE_MIN) &&
            (player->cam_yaw_offset < JFG_CAM_YAW_DEADZONE_MAX)) {
            player->cam_yaw_offset = 0;
        }
    }

    *out_manual_turn = manual_turn;
}

static void lvlCamUpdateBlends(
    const JfgPlayerCamState *player,
    JfgCamSlot *slot,
    s32 dt_int,
    u32 action_masked
) {
    const JfgCamSurfaceInfo *surface = lvlCamSurfaceInfo(player);
    f32 blend_rate;
    u8 move_mode = player->move_mode;

    if ((surface->material_flags & player->surface_mask) != 0U) {
        slot->ground_follow_blend = 1.0f;
    }

    if ((move_mode == 2U) || (move_mode == 10U)) {
        slot->mode_zoom_blend = lvlCamLerpStep(
            slot->mode_zoom_blend, gEngineDataVar_683, 1.0f - Powerf(gEngineDataVar_682, dt_int)
        );
    } else if ((move_mode == 1U) || ((move_mode == 2U) && (player->char_id != 2))) {
        slot->mode_zoom_blend = lvlCamLerpStep(
            slot->mode_zoom_blend, gEngineDataVar_685, 1.0f - Powerf(gEngineDataVar_684, dt_int)
        );
    } else {
        slot->mode_zoom_blend = lvlCamLerpStep(
            slot->mode_zoom_blend, 1.0f, 1.0f - Powerf(0.875f, dt_int)
        );
    }

    blend_rate = lvlCamSmoothFactor(player->smooth_cam, gEngineDataVar_686, dt_int);
    if ((action_masked == 0U) || (move_mode == 6U) || (move_mode == 7U) || (move_mode == 8U)) {
        slot->preset_blend_1 = lvlCamLerpStep(slot->preset_blend_1, 0.0f, blend_rate);
        if (slot->preset_blend_1 < gEngineDataVar_687) {
            slot->preset_blend_1 = 0.0f;
        }
    } else {
        slot->preset_blend_1 = lvlCamLerpStep(slot->preset_blend_1, 1.0f, blend_rate);
    }

    if (player->crouch_aim_flag == 0) {
        slot->preset_blend_3 = lvlCamLerpStep(slot->preset_blend_3, 0.0f, 1.0f - Powerf(0.875f, dt_int));
        if (slot->preset_blend_3 < gEngineDataVar_688) {
            slot->preset_blend_3 = 0.0f;
        }
    } else {
        slot->preset_blend_3 = lvlCamLerpStep(
            slot->preset_blend_3, 1.0f, 1.0f - Powerf(gEngineDataVar_689, dt_int)
        );
    }

    if (player->preset_4_flag == 0U) {
        slot->preset_blend_4 = lvlCamLerpStep(
            slot->preset_blend_4, 0.0f, 1.0f - Powerf(gEngineDataVar_690, dt_int)
        );
        if (slot->preset_blend_4 < gEngineDataVar_691) {
            slot->preset_blend_4 = 0.0f;
        }
    } else {
        slot->preset_blend_4 = lvlCamLerpStep(
            slot->preset_blend_4, 1.0f, 1.0f - Powerf(gEngineDataVar_692, dt_int)
        );
    }

    if (player->preset_5_flag == 0U) {
        slot->preset_blend_5 = lvlCamLerpStep(
            slot->preset_blend_5, 0.0f, 1.0f - Powerf(gEngineDataVar_693, dt_int)
        );
        if (slot->preset_blend_5 < gEngineDataVar_694) {
            slot->preset_blend_5 = 0.0f;
        }
    } else {
        slot->preset_blend_5 = lvlCamLerpStep(
            slot->preset_blend_5, 1.0f, 1.0f - Powerf(gEngineDataVar_695, dt_int)
        );
    }
}

static f32 lvlCamComputeNearFactor(f32 xz_dist, f32 *out_far_factor) {
    if (xz_dist > 240.0f) {
        *out_far_factor = 1.0f;
        return 1.0f;
    }
    if (xz_dist > 220.0f) {
        *out_far_factor = (xz_dist - 220.0f) / 20.0f;
        return 1.0f;
    }
    if (xz_dist > 200.0f) {
        *out_far_factor = 0.0f;
        return (xz_dist - 200.0f) / 20.0f;
    }
    if (xz_dist > 115.0f) {
        *out_far_factor = 0.0f;
        return 0.0f;
    }
    if (xz_dist > 85.0f) {
        *out_far_factor = 0.0f;
        return (xz_dist - 115.0f) / -30.0f;
    }
    *out_far_factor = 0.0f;
    return 1.0f;
}

static void lvlCamResolveHeight(
    const JfgPlayerCamState *player,
    JfgCamSlot *slot,
    JfgControlCam *cam,
    s16 *target_obj_raw,
    const JfgObject *target_obj,
    Vec3f *cam_target,
    f32 cam_height,
    s32 override_active,
    s32 dt_int
) {
    cam->cam_mode_plus1 = (u8)(levelGetCamera() + 1U);

    if (cam->cam_mode_plus1 == 1U) {
        if (override_active == 0) {
            Vec3f look_target;
            look_target.x = 0.0f;
            look_target.y = JFG_CAM_LOOK_BASE_Y;
            look_target.z = 0.0f;
            /* TODO: binary passes (1, target_obj_raw, &look_target, &look_target); game_api.h types pointListRPY(s32, s16 *). */
            pointListRPY(1, target_obj_raw);
            look_target.x += target_obj->pos.x;
            look_target.y += target_obj->pos.y;
            look_target.z += target_obj->pos.z;
            if ((player->move_mode == 8U) || (player->move_mode == 6U) || (player->move_mode == 7U)) {
                look_target.y += JFG_CAM_LOOK_TALL_BONUS_Y;
            } else if (player->preset_5_flag != 0U) {
                look_target.y = target_obj->pos.y;
            }
            level_helper_5(&look_target.x, &cam_target->x, cam_height);
        }
    } else if ((cam->cam_mode_plus1 == 2U) && (override_active == 0)) {
        s32 hit_ceiling = 0;
        f32 **cyl_hits = NULL;
        s32 num_hits = lvlTrackCamCylinderHeights(
            cam_target->x,
            cam_target->z,
            JFG_CAM_CYL_Y_MIN,
            JFG_CAM_CYL_Y_MAX,
            JFG_CAM_CYL_RADIUS,
            JFG_CAM_CYL_QUERY_MASK,
            0,
            &cyl_hits
        );
        if (num_hits > 0) {
            f32 prev_diff = gEngineDataVar_697;
            s32 last_idx = num_hits - 1;
            s32 hit_idx = 0;
            f32 cand_height;
            f32 alt_height;
            f32 cur_diff;

            if ((last_idx > 0) && (cam_target->y < *cyl_hits[0])) {
                do {
                    hit_idx++;
                } while ((hit_idx < last_idx) && (cam_target->y < *cyl_hits[hit_idx]));
            }

            cand_height = *cyl_hits[hit_idx];
            alt_height = (hit_idx + 1 < num_hits) ? *cyl_hits[hit_idx + 1] : cand_height;
            if (hit_idx > 0) {
                prev_diff = fabsf(cam_target->y - cand_height);
                alt_height = cand_height;
                cand_height = *cyl_hits[hit_idx - 1];
            }

            cur_diff = fabsf(cam_target->y - cand_height);
            if (cur_diff < prev_diff) {
                if (cur_diff > JFG_CAM_CYL_STEP_THRESH) {
                    hit_ceiling = 1;
                }
                cam_target->y = cand_height + cam_height;
            } else {
                if (prev_diff > JFG_CAM_CYL_STEP_THRESH) {
                    hit_ceiling = 1;
                }
                cam_target->y = alt_height + cam_height;
            }
        }

        slot->ceiling_blend = lvlCamLerpStep(
            slot->ceiling_blend,
            (hit_ceiling != 0) ? gEngineDataVar_699 : 1.0f,
            lvlCamSmoothFactor(player->smooth_cam, gEngineDataVar_698, dt_int)
        );
    }
}

static void lvlCamUpdateLookAndAngles(
    JfgPlayerCamState *player,
    JfgCamSlot *slot,
    JfgControlCam *cam,
    s16 *target_obj_raw,
    const JfgObject *target_obj,
    const JfgCamPreset *preset,
    u32 action_masked,
    s32 dt_int
) {
    const JfgCamSurfaceInfo *surface = lvlCamSurfaceInfo(player);
    s16 aim_yaw = player->aim_yaw;
    s16 aim_delta = (s16)(aim_yaw - player->prev_aim_yaw);
    s16 abs_aim_delta = (aim_delta < 0) ? (s16)(-aim_delta) : aim_delta;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 xz_dist;
    f32 lead_scale;
    Vec3f look_target;
    s16 cam_yaw;
    s16 cam_pitch;
    f32 yaw_alpha;
    f32 pitch_alpha;

    if (player->cam_side_locked != 0U) {
        if (abs_aim_delta < JFG_CAM_SIDE_UNLOCK_DELTA) {
            player->cam_side_timer = (u8)(player->cam_side_timer - 1U);
        } else {
            player->cam_side_timer = JFG_CAM_SIDE_TIMER_RESET;
        }
        if (player->cam_side_timer == 0U) {
            player->cam_side_locked = 0U;
        }
    } else {
        if (abs_aim_delta >= JFG_CAM_SIDE_LOCK_DELTA) {
            player->cam_side_timer = (u8)(player->cam_side_timer - 1U);
        } else {
            player->cam_side_timer = JFG_CAM_SIDE_TIMER_RESET;
        }
        if (player->cam_side_timer == 0U) {
            player->cam_side_locked = 1U;
        }
    }
    player->prev_aim_yaw = aim_yaw;

    if ((player->cam_side_locked != 0U) || (action_masked != 0U) || (player->move_mode == 10U)) {
        player->cam_lead_z *= lvlCamSmoothFactor(player->smooth_cam, 0.75f, dt_int);
    } else {
        f32 target_lead = (player->side_bias_dir != 0U) ? JFG_CAM_SIDE_LEAD_OFFSET : -JFG_CAM_SIDE_LEAD_OFFSET;
        player->cam_lead_z = lvlCamLerpStep(
            player->cam_lead_z,
            target_lead,
            lvlCamSmoothFactor(player->smooth_cam, gEngineDataVar_700, dt_int)
        );
    }

    dx = cam->pos.x - target_obj->pos.x;
    dz = cam->pos.z - target_obj->pos.z;
    xz_dist = sqrtf((dx * dx) + (dz * dz));
    if (xz_dist < 90.0f) {
        lead_scale = 0.0f;
    } else if (xz_dist < 140.0f) {
        lead_scale = (xz_dist - 90.0f) / 50.0f;
    } else {
        lead_scale = 1.0f;
    }

    look_target.x = preset->look_offset_x;
    look_target.y = preset->look_offset_y;
    look_target.z = preset->look_offset_z + (player->cam_lead_z * lead_scale);
    /* TODO: binary passes (1, target_obj_raw, &look_target, &look_target); game_api.h types pointListRPY(s32, s16 *). */
    pointListRPY(1, target_obj_raw);

    dx = cam->pos.x - (look_target.x + target_obj->pos.x);
    dy = cam->pos.y - (look_target.y + target_obj->pos.y);
    dz = cam->pos.z - (look_target.z + target_obj->pos.z);

    if (((surface->material_flags & player->surface_mask) == 0U) &&
        (slot->preset_blend_3 == 0.0f) &&
        (slot->preset_blend_1 == 0.0f) &&
        (player->move_mode != 4U) &&
        (player->ground_y < target_obj->pos.y) &&
        ((target_obj->pos.y - player->ground_y) < JFG_CAM_GROUND_MAX_DROP)) {
        slot->ground_follow_blend = lvlCamLerpStep(
            slot->ground_follow_blend, 1.0f, 1.0f - Powerf(gEngineDataVar_701, dt_int)
        );
    } else {
        slot->ground_follow_blend *= Powerf(gEngineDataVar_702, dt_int);
    }

    dy += (target_obj->pos.y - player->ground_y) * slot->ground_follow_blend;
    cam_yaw = (s16)(JFG_CAM_ANGLE_180 - (u32)Arctanf(dx, dz));
    cam_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    yaw_alpha = lvlCamSmoothFactor(player->smooth_cam, 1.0f - preset->angle_yaw_rate, dt_int);
    pitch_alpha = lvlCamSmoothFactor(player->smooth_cam, 1.0f - preset->angle_pitch_rate, dt_int);

    cam->rot_x = dAngle(cam->rot_x, cam_yaw, yaw_alpha);
    cam->rot_y = dAngle(cam->rot_y, cam_pitch, pitch_alpha);
    cam->rot_z = dAngle(cam->rot_z, 0, yaw_alpha);
}

void level_helper_6(s16 *target_obj_raw, OpaquePtr player_raw, f32 dt_frames) {
    JfgPlayerCamState *player = player_raw;
    const JfgObject *target_obj = lvlCamTargetObject(target_obj_raw);
    const JfgCamPreset *presets = lvlCamPresets();
    JfgCamSlot *slot = lvlCamSlot(player->player_index);
    JfgControlCam *cam;
    JfgCamPreset active_preset;
    u32 center_held = (u32)controlKeys & JFG_CAM_KEY_CENTER;
    u32 action_masked = (u32)player->action_state & JFG_CAM_ACTION_MASK;
    s32 dt_int = (s32)dt_frames;
    s16 manual_turn = 0;
    f32 dx;
    f32 dz;
    f32 xz_dist;
    f32 near_factor;
    f32 far_factor = 0.0f;
    f32 cam_dist;
    f32 cam_height;
    s32 override_active = 0;
    s32 allow_yaw_follow = 0;
    Vec3f cam_target;
    s32 use_follow_yaw = 1;
    f32 pos_alpha;
    f32 push_x;
    f32 push_z;
    f32 dist_sq;

    if (frontGetTargetControl(player->player_index) != 0U) {
        action_masked = 0U;
    }

    lvlCamUpdateYawOffset(player, dt_frames, dt_int, center_held, action_masked, &manual_turn);
    lvlCamUpdateBlends(player, slot, dt_int, action_masked);

    level_helper_10(player->char_id, slot->mode_zoom_blend);
    cam = camGetPtr();
    cam->fov = (slot->preset_blend_1 * (1.0f - slot->preset_blend_3) * JFG_CAM_FOV_SCALE) + JFG_CAM_FOV_BASE;

    active_preset = presets[JFG_CAM_PRESET_BASE_IDX];
    if (slot->preset_blend_1 != 0.0f) {
        lvlCamLerpPreset(&active_preset, &presets[JFG_CAM_PRESET_BLEND1_IDX], slot->preset_blend_1);
    }
    if (slot->preset_blend_3 != 0.0f) {
        lvlCamLerpPreset(&active_preset, &presets[JFG_CAM_PRESET_BLEND3_IDX], slot->preset_blend_3);
    }
    if (slot->preset_blend_4 != 0.0f) {
        lvlCamLerpPreset(&active_preset, &presets[JFG_CAM_PRESET_BLEND4_IDX], slot->preset_blend_4);
    }
    if (slot->preset_blend_5 != 0.0f) {
        lvlCamLerpPreset(&active_preset, &presets[JFG_CAM_PRESET_BLEND5_IDX], slot->preset_blend_5);
    }

    dx = cam->pos.x - target_obj->pos.x;
    dz = cam->pos.z - target_obj->pos.z;
    xz_dist = sqrtf((dx * dx) + (dz * dz));
    near_factor = lvlCamComputeNearFactor(xz_dist, &far_factor);

    player->dist_blend_inner = lvlCamLerpStep(
        player->dist_blend_inner, near_factor, 1.0f - Powerf(0.75f, dt_int)
    );
    player->dist_blend_outer = lvlCamLerpStep(
        player->dist_blend_outer, far_factor, 1.0f - Powerf(0.75f, dt_int)
    );

    cam_height = active_preset.height;
    cam_dist = active_preset.dist;
    level_helper_9(
        player->player_index,
        &cam_dist,
        &cam_height,
        &override_active,
        lvlCamVec3fArg(&cam_target),
        &allow_yaw_follow,
        player->smooth_cam,
        dt_int
    );

    if (player->lock_cam_pos_flag != 0) {
        cam_target = cam->pos;
        override_active = 1;
    }

    if ((center_held == 0U) &&
        (action_masked == 0U) &&
        (player->smooth_cam != 0U) &&
        !(gEngineDataVar_696 < player->dist_blend_outer) &&
        (slot->preset_blend_3 == 0.0f)) {
        switch (player->move_mode) {
            case 6:
            case 7:
            case 8:
            case 12:
                break;
            default:
                if (((player->cam_yaw_offset == 0) && (manual_turn == 0)) ||
                    (allow_yaw_follow == 0) ||
                    (player->cam_yaw_decaying != 0U)) {
                    use_follow_yaw = 0;
                }
                break;
        }
    }

    if (use_follow_yaw != 0) {
        f32 yaw_rate = ((center_held != 0U) && (action_masked == 0U)) ? 0.125f : active_preset.yaw_rate;
        f32 yaw_alpha = lvlCamSmoothFactor(player->smooth_cam, 1.0f - yaw_rate, dt_int);
        s16 target_yaw;

        if ((player->char_id & JFG_CAM_CHAR_ID_MASK) == 3) {
            target_yaw = (s16)(JFG_CAM_ANGLE_180 - (u32)player->alt_yaw);
        } else {
            target_yaw = (s16)(JFG_CAM_ANGLE_180 - (u32)target_obj->rot_x);
        }
        if (allow_yaw_follow != 0) {
            target_yaw = (s16)(target_yaw + player->cam_yaw_offset);
        }
        player->cam_yaw = dAngle(player->cam_yaw, target_yaw, yaw_alpha);
    } else {
        player->cam_yaw = (s16)(JFG_CAM_ANGLE_180 - (u32)Arctanf(dx, dz));
    }

    if (override_active == 0) {
        if ((slot->preset_blend_1 != 0.0f) || ((manual_turn != 0) && (allow_yaw_follow != 0))) {
            cam_dist = active_preset.dist;
            cam_height = lvlCamLerpStep(cam_height, active_preset.height, slot->preset_blend_1);
        } else {
            f32 dist_alpha = 1.0f - Powerf(1.0f - player->dist_blend_inner, dt_int);
            cam_dist = slot->ceiling_blend * lvlCamLerpStep(xz_dist, active_preset.dist, dist_alpha);
        }
        cam_target.x = (Sinf(lvlCamAngleU32(player->cam_yaw)) * cam_dist) + target_obj->pos.x;
        cam_target.y = target_obj->pos.y + cam_height;
        cam_target.z = target_obj->pos.z - (Cosf(player->cam_yaw) * cam_dist);
    }

    if ((player->move_mode == 8U) || ((player->move_mode == 3U) && (slot->preset_blend_1 == 0.0f))) {
        if (player->ground_y < target_obj->pos.y) {
            cam_target.y += player->ground_y - target_obj->pos.y;
        }
    }

    lvlCamResolveHeight(
        player, slot, cam, target_obj_raw, target_obj, &cam_target, cam_height, override_active, dt_int
    );

    pos_alpha = lvlCamSmoothFactor(player->smooth_cam, 1.0f - active_preset.pos_lerp_rate, dt_int);
    cam->pos.x = lvlCamLerpStep(cam->pos.x, cam_target.x, pos_alpha);
    cam->pos.y = lvlCamLerpStep(cam->pos.y, cam_target.y, pos_alpha);
    cam->pos.z = lvlCamLerpStep(cam->pos.z, cam_target.z, pos_alpha);
    cam->prev_pos = cam->pos;

    lvlCamUpdateLookAndAngles(player, slot, cam, target_obj_raw, target_obj, &active_preset, action_masked, dt_int);

    push_x = target_obj->pos.x - cam->pos.x;
    push_z = target_obj->pos.z - cam->pos.z;
    dist_sq = (push_x * push_x) + (push_z * push_z);
    if (dist_sq < JFG_CAM_MIN_PUSH_DIST_SQ) {
        if (dist_sq != 0.0f) {
            f32 push_scale = (JFG_CAM_MIN_PUSH_RADIUS / sqrtf(dist_sq)) - 1.0f;
            push_x *= push_scale;
            push_z *= push_scale;
        }
        objMoveXYZ(target_obj_raw, push_x, 0.0f, push_z);
    }
}
