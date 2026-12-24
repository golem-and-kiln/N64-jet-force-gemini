/* Player respawn, fade, movement turn/gravity helpers, jetpack flames, and breathing updates. */

#include "game_api.h"
#include "subsystems/wave4a_player_b01.h"

void controlFrozen(OpaquePtr obj_raw, BytePtr player_info_raw) {
    const void *info_raw = player_info_raw;
    const JfgPlayerInputInfo *info = info_raw;
    u16 pressed;
    u32 restart_keys;

    if (mainGetNumberOfPlayers() == 1U) {
        mainPauseDisable(0x0A);
    }

    pressed = joyGetPressed((s32)info->player_index);
    if (multiPlayerGame != 0U) {
        const void *slots_raw = &gEngineStateVar_399;
        const JfgPlayerActiveSlot *slots = slots_raw;

        if ((slots[info->player_index].active == 0) || (multiFinished != 0U)) {
            pressed = 0U;
        }
    }

    restart_keys = (u32)pressed & JFG_RESTART_INPUT_MASK;
    if (restart_keys != 0U) {
        controlRestartPlayer(obj_raw, player_info_raw);
    }
}

void controlRestartPlayer(OpaquePtr obj_raw, BytePtr player_info_raw) {
    const void *info_raw = player_info_raw;
    const JfgPlayerInputInfo *info = info_raw;
    JfgPlayerObject *player_obj = obj_raw;
    OpaquePtr char_stats_raw = mainGetGameCharacter((s32)info->player_index, (s32)info->character_id);
    Wave4aPlayerJfgGameCharStats *char_stats = char_stats_raw;
    JfgPlayerObject *candidates[16];
    JfgPlayerObject *spawn_obj;
    BytePtr *obj_list;
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 candidate_count = 0;

    char_stats->health = char_stats->max_health;
    player_obj->def->damage_timer = 0;
    char_stats->state_00 = 0;

    if (mainGetNumberOfPlayers() < 2U) {
        mainRestartAfterDeath();
        return;
    }

    obj_list = objGetObjList(&start_idx, &end_idx);
    while (start_idx < end_idx) {
        void *cand_raw = obj_list[start_idx];
        JfgPlayerObject *candidate = cand_raw;

        start_idx += 1;
        if (candidate->obj_type == JFG_PLAYER_RESPAWN_OBJ_TYPE) {
            OpaquePtr hit_player_obj = NULL;
            s32 hit_count = hitPlayer(
                candidate->pos.x,
                candidate->pos.y,
                candidate->pos.z,
                JFG_RESPAWN_CHECK_RADIUS,
                0,
                jfgPtrToS32Word(&hit_player_obj)
            );

            if (((hit_count == 0) || ((hit_count == 1) && (hit_player_obj == obj_raw))) &&
                (candidate_count < (s32)ARRAY_COUNT(candidates))) {
                candidates[candidate_count] = candidate;
                candidate_count += 1;
            }
        }
    }

    if (candidate_count == 0) {
        spawn_obj = player_obj;
    } else if (candidate_count == 1) {
        spawn_obj = candidates[0];
    } else {
        spawn_obj = candidates[mathRnd(0, candidate_count - 1)];
    }

    controlPlayerReInit(
        obj_raw,
        jfgF32ToBits(spawn_obj->pos.x),
        jfgF32ToBits(spawn_obj->pos.y),
        jfgF32ToBits(spawn_obj->pos.z),
        spawn_obj->rot_x,
        spawn_obj->rot_y,
        spawn_obj->rot_z
    );
}

void controlFadePlayer(OpaquePtr player_raw, OpaquePtr weapon_raw, s32 dt) {
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    const JfgFadeWeapon *weapon = weapon_raw;
    u32 fade_active = (u32)player->state_flags_540 & 0x0FU;
    s32 max_alpha = JFG_FADE_ALPHA_DEFAULT_MAX;

    if (frontGetTargetControl((s32)player->char_id) != 0U) {
        fade_active = 0U;
    }
    if ((player->mode & JFG_PLAYER_MODE_MASK) == JFG_PLAYER_MODE_FADE_BLOCKED) {
        fade_active = 0U;
    }

    if ((player->move_state == JFG_MOVE_STATE_JETPACK) || (player->move_state == JFG_MOVE_STATE_SWIM)) {
        fade_active = 1U;
        if ((weapon != NULL) && (weapon->weapon_type == JFG_FADE_WEAPON_TYPE_EXTENDED)) {
            max_alpha = JFG_FADE_ALPHA_WEAPON7_MAX;
        }
    } else if ((player->move_state == JFG_MOVE_STATE_SLIDE) ||
               (player->move_state == JFG_MOVE_STATE_CLIMB) ||
               (player->move_state == JFG_MOVE_STATE_HANG) ||
               (player->move_state == JFG_MOVE_STATE_AIM)) {
        fade_active = 0U;
    } else if (lobbycamInuse() != NULL) {
        fade_active = 0U;
    }

    if ((player->fade_block_19D != 0U) ||
        (player->fade_block_1F9 != 0U) ||
        (player->fade_block_1FA != 0U) ||
        (player->fade_block_198 != 0U)) {
        fade_active = 0U;
    }

    if ((fade_active != 0U) && (staticcamInuse() == NULL)) {
        s32 next_alpha = (s32)player->fade_alpha + dt;

        if (max_alpha < next_alpha) {
            next_alpha = max_alpha;
        }
        player->fade_alpha = (s8)next_alpha;
    } else if (player->fade_alpha != 0) {
        s32 next_alpha = (s32)player->fade_alpha - (dt << 4);

        player->fade_alpha = (next_alpha < 0) ? 0 : (s8)next_alpha;
    }
}

void controlWalkingBack(
    s32 unused,
    OpaquePtr player_raw,
    f32 *speed_ptr,
    s32 aim_yaw,
    s16 stop_threshold,
    s16 start_threshold,
    f32 forward_max_speed,
    f32 backward_max_speed
) {
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    s16 yaw_diff = (s16)(aim_yaw - player->facing_yaw);
    f32 max_speed;

    (void)unused;

    if (player->walking_back != 0U) {
        if ((-stop_threshold < yaw_diff) && (yaw_diff < stop_threshold)) {
            player->walking_back = 0U;
        }
        if ((player->state_flags_540 & 0x0FU) == 0U) {
            gEngineDataVar_155 += 1;
            if (gEngineDataVar_155 >= JFG_WALKBACK_IDLE_FRAMES_MAX) {
                player->walking_back = 0U;
            }
        } else {
            gEngineDataVar_155 = 0;
        }
    } else if ((player->state_flags_540 & 0x0FU) != 0U) {
        if ((frontGetTargetControl((s32)player->char_id) == 0U) &&
            ((yaw_diff < -start_threshold) || (start_threshold < yaw_diff))) {
            player->walking_back = 1U;
        }
    }

    max_speed = (player->walking_back != 0U) ? backward_max_speed : forward_max_speed;
    if (max_speed < *speed_ptr) {
        *speed_ptr = max_speed;
    }
}

s32 controlThrowWeapon(s32 weapon_id) {
    switch (weapon_id) {
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        return 1;
    case 9:
        return 2;
    default:
        return 0;
    }
}

void controlMakeGravity(OpaquePtr player_raw) {
    const Wave4aPlayerJfgPlayerControl *player = player_raw;
    const f32 *mode_grav_table = jfgFloatTableFromWord(objGetTable(1));
    const f32 *char_grav_table = jfgFloatTableFromWord(objGetTable(2));

    controlchr_gravity =
        char_grav_table[player->gravity_table_idx] *
        mode_grav_table[player->mode & JFG_PLAYER_MODE_MASK];

    if (player->zero_gravity == 1U) {
        controlchr_gravity = 0.0f;
    }
}

f32 controlMakeV(f32 t0, f32 t1, s32 table_addr, f32 dt) {
    const f32 *curve = jfgFloatTableFromWord(table_addr);
    f32 scaled_t1 = t1 * 10.0f;
    s32 idx1 = (s32)scaled_t1;
    f32 base1 = curve[idx1];
    f32 val1 = base1 + ((curve[idx1 + 1] - base1) * (scaled_t1 - (f32)idx1));
    f32 scaled_t0 = t0 * 10.0f;
    s32 idx0 = (s32)scaled_t0;
    f32 base0 = curve[idx0];
    f32 val0 = base0 + ((curve[idx0 + 1] - base0) * (scaled_t0 - (f32)idx0));

    return (val1 - val0) / dt;
}

void controlFSUvels(OpaquePtr player_raw, s32 out_obj_addr) {
    const JfgPlayerObject *player_obj = player_raw;
    s16 rpy[3];

    (void)out_obj_addr;

    rpy[0] = player_obj->rot_x;
    rpy[1] = player_obj->rot_y;
    rpy[2] = 0;

    /* TODO: binary passes (3, rpy, &gEngineDataVar_156, out_vecs); game_api.h types pointListRPY(s32, s16 *). */
    pointListRPY(3, rpy);
}

void controlUpdateJetFlames(OpaquePtr obj_raw, OpaquePtr player_raw, s32 burn_flags, s32 ignite_flags, s32 dt) {
    JfgPlayerObject *player_obj = obj_raw;
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    JfgJetLight *light = NULL;
    s32 bit_mask = 1;
    s32 i;

    if (player_obj->light_slot != NULL) {
        light = *player_obj->light_slot;
        if (light != NULL) {
            s32 fade_step = dt * 8;

            if (fade_step < (s32)light->intensity) {
                light->intensity = (u8)((s32)light->intensity - fade_step);
            } else {
                light->intensity = 0U;
            }
        }
    }

    for (i = 0; i < JFG_JET_FLAME_COUNT; i++) {
        OpaquePtr cone_raw = player->jet_cones[i];

        if (cone_raw != NULL) {
            const JfgJetCone *cone = cone_raw;
            s16 cone_len = cone->base_length;
            s32 alpha_val = (s32)player->jet_alphas[i];
            s8 phase = player->jet_phases[i];

            switch (player->jet_states[i]) {
            case JFG_JET_STATE_OFF:
                alpha_val = 0;
                if ((player->jet_active_mask & bit_mask) != 0) {
                    s32 saved_flags = player_obj->runtime_flags;

                    player_obj->runtime_flags = ignite_flags;
                    partUpdateTriggers(obj_raw, 2);
                    player_obj->runtime_flags = saved_flags;
                    player->jet_states[i] = JFG_JET_STATE_IGNITE;
                }
                break;

            case JFG_JET_STATE_IGNITE:
                alpha_val += dt << 5;
                cone_len = (s16)(((s32)cone_len * alpha_val) >> 7);
                if (alpha_val >= 0x100) {
                    alpha_val = 0xFF;
                    if (light != NULL) {
                        light->intensity = 0x80U;
                    }
                    player->jet_states[i] = ((player->jet_active_mask & bit_mask) != 0)
                        ? JFG_JET_STATE_BURN
                        : JFG_JET_STATE_COOLDOWN;
                }
                break;

            case JFG_JET_STATE_BURN: {
                s32 step = dt << 4;
                s32 sin_val;

                alpha_val += step;
                if (alpha_val >= 0x100) {
                    alpha_val = 0xFF;
                }
                phase = (s8)((s32)phase + step);
                sin_val = mathSin((u32)(s32)(s16)((u16)(u8)phase << 8)) + JFG_JET_SIN_OFFSET;
                player_obj->runtime_flags = burn_flags;
                cone_len = (s16)((sin_val * (((s32)cone_len * alpha_val) >> 8)) >> 16);
                if ((player->jet_active_mask & bit_mask) == 0) {
                    player->jet_states[i] = JFG_JET_STATE_COOLDOWN;
                }
                break;
            }

            case JFG_JET_STATE_COOLDOWN:
                alpha_val -= dt << 3;
                if (alpha_val <= 0) {
                    alpha_val = 0;
                    player->jet_states[i] = JFG_JET_STATE_OFF;
                } else {
                    s32 sin_val;

                    phase = (s8)((s32)phase + (dt << 4));
                    sin_val = mathSin((u32)(s32)(s16)((u16)(u8)phase << 8)) + JFG_JET_SIN_OFFSET;
                    cone_len = (s16)((sin_val * (((s32)cone_len * alpha_val) >> 8)) >> 16);
                    if ((player->jet_active_mask & bit_mask) != 0) {
                        player->jet_states[i] = JFG_JET_STATE_BURN;
                    }
                }
                break;

            default:
                break;
            }

            player->jet_alphas[i] = (u8)alpha_val;
            player->jet_phases[i] = phase;
            if (alpha_val != 0) {
                fxMakeConeTextureCoords(cone_raw, (s16)((u16)(u8)phase << 8));
                fxMakeConeLength(cone_raw, cone_len, (s32)player->jet_alphas[i]);
            }
        }

        bit_mask *= 2;
    }
}

void controlHalfTurn(
    s16 *rot_ptr,
    OpaquePtr player_raw,
    f32 *speed_ptr,
    s16 *target_yaw_ptr,
    s16 start_thresh,
    s16 stop_thresh,
    s32 *out_flip_flag,
    f32 speed_scale
) {
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    const u32 *mode_keys = jfgGetControlModeKeys();

    *out_flip_flag = 0;

    if (((mode_keys[3] & (u32)controlDkeys) != 0U) ||
        (player->walking_back != 0U) ||
        ((player->target_lock_flag != 0) && (frontGetTargetControl((s32)player->char_id) == 0U)) ||
        ((player->move_state != JFG_MOVE_STATE_IDLE) && (player->move_state != JFG_MOVE_STATE_WALK))) {
        player->half_turn_active = 0U;
        return;
    }

    if (player->half_turn_active == 0U) {
        s16 cur_yaw = *rot_ptr;
        s16 yaw_diff = (s16)(cur_yaw - *target_yaw_ptr);

        if ((yaw_diff < -start_thresh) || (start_thresh < yaw_diff)) {
            player->half_turn_target_yaw = cur_yaw;
            player->half_turn_active = 1U;
            if (player->forward_vel < JFG_HALF_TURN_MIN_NEG_VEL_Y) {
                player->turn_anim_state = 2;
                player->half_turn_locked = 1U;
                *out_flip_flag = 1;
            } else {
                player->half_turn_locked = 0U;
            }
        }
        return;
    }

    if (player->half_turn_locked != 0U) {
        player->turn_anim_state = 2;
        *speed_ptr = 0.0f;
    } else {
        f32 sin_target = -Sinf((u32)(s32)player->half_turn_target_yaw);
        f32 cos_target = -Cosf((s32)player->half_turn_target_yaw);
        f32 sin_cur = Sinf((u32)(s32)*rot_ptr);
        f32 cos_cur = Cosf((s32)*rot_ptr);
        f32 joy_x = (f32)controlXjoy;
        f32 joy_ny = (f32)(-controlYjoy);
        f32 proj_x = sin_target * ((joy_x * cos_cur) + (joy_ny * sin_cur));
        f32 proj_z = cos_target * ((joy_ny * cos_cur) - (joy_x * sin_cur));

        *speed_ptr = sqrtf((proj_x * proj_x) + (proj_z * proj_z)) * speed_scale;
    }

    {
        s16 target_yaw = *target_yaw_ptr;
        s16 turn_rem = (s16)(player->half_turn_target_yaw - target_yaw);
        s16 cur_diff;

        if ((-start_thresh < turn_rem) && (turn_rem < start_thresh)) {
            player->half_turn_active = 0U;
            target_yaw = *target_yaw_ptr;
        }
        cur_diff = (s16)(target_yaw - *rot_ptr);
        if ((-stop_thresh < cur_diff) && (cur_diff < stop_thresh)) {
            player->half_turn_active = 0U;
        }
    }

    if (player->half_turn_active == 0U) {
        if (*speed_ptr > 0.0f) {
            *speed_ptr = -(*speed_ptr);
        }
        if (player->forward_vel > 0.0f) {
            player->forward_vel = -player->forward_vel;
        }
        player->turn_anim_state = 0;
    }
}

void controlUpdateBreathing(OpaquePtr player_raw, f32 dt) {
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    f32 abs_fwd;
    f32 abs_side;
    f32 max_speed;
    f32 target_intensity;
    f32 rate;
    s32 dt_int;
    f32 blend;
    f32 period;

    if (player->move_state == JFG_MOVE_STATE_FLY) {
        player->breath_timer = 0;
        player->breath_pulse = 0;
    }

    abs_fwd = (player->forward_vel < 0.0f) ? -player->forward_vel : player->forward_vel;
    abs_side = (player->side_vel < 0.0f) ? -player->side_vel : player->side_vel;
    max_speed = (abs_fwd < abs_side) ? abs_side : abs_fwd;

    target_intensity = (max_speed >= JFG_BREATH_SPEED_MAX) ? 1.0f : (max_speed * JFG_BREATH_INV_SPEED_MAX);
    rate = (player->breath_intensity < target_intensity) ? jfgU32BitsToF32(gEngineDataVar_748) : gEngineDataVar_749;

    dt_int = (s32)dt;
    blend = 1.0f - Powerf(1.0f - rate, dt_int);
    player->breath_intensity += (target_intensity - player->breath_intensity) * blend;

    period = JFG_BREATH_BASE_PERIOD + (JFG_BREATH_PERIOD_SCALE * player->breath_intensity);
    player->breath_phase += dt / period;

    if (player->breath_phase >= 1.0f) {
        player->breath_pulse = 1;
        player->breath_timer = (s8)(s32)(period * gEngineDataVar_750);
        player->breath_phase -= 1.0f;
        return;
    }

    player->breath_timer = (s8)((s32)player->breath_timer - dt_int);
    if (player->breath_timer < 0) {
        player->breath_timer = 0;
    }
    player->breath_pulse = 0;
}
