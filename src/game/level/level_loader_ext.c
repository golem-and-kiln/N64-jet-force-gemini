/* Sidekick (Floyd) flight, AI follow, collision response, and audio control. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b07.h"

static void sidekickUpdateJoypad(
    JfgSidekickState *state,
    JfgSidekickPlayerState *player_state
) {
    u8 mode = player_state->sidekick_mode;

    if ((mode == 0U) && (multiPlayerGame == 0U)) {
        if (cooperativeGame == 0U) {
            if ((joyGetPressed(1) & JFG_SIDEKICK_COOP_TOGGLE_BTN) != 0) {
                cooperativeGame = 1U;
                state->flags_94 |= JFG_SIDEKICK_COOP_FLAG_BIT;
            }
        } else {
            if ((joyGetPressed(1) & JFG_SIDEKICK_COOP_TOGGLE_BTN) != 0) {
                cooperativeGame = 0U;
                state->flags_94 &= (u8)~JFG_SIDEKICK_COOP_FLAG_BIT;
            }
        }
    }

    if ((state->flags_94 & JFG_SIDEKICK_COOP_FLAG_BIT) != 0U) {
        controlReadJoypad(1);
    } else if ((player_state->sidekick_mode & JFG_SIDEKICK_MODE_ACTIVE_BIT) != 0U) {
        if (player_state->sidekick_mode != JFG_SIDEKICK_MODE_ACTIVE_BIT) {
            controlDisableJoypad(1);
        }
        controlReadJoypad((s32)player_state->pad_index);
    }

    controlDisableJoypad(0);
}

static void sidekickUpdateFollow(
    s16 *obj_raw,
    JfgSidekickObj *obj,
    JfgSidekickState *state,
    s32 frame_delta
) {
    OpaquePtr state_opaque = state;
    s32 *state_words = state_opaque;
    Vec3f target_pos = {0.0f, 0.0f, 0.0f};
    f32 follow_blend;

    level_helper_11(obj_raw, state_words, frame_delta);
    level_helper_15(obj_raw, &target_pos.x, &target_pos.y, &target_pos.z);

    if (state->blend_alpha == 0) {
        follow_blend = 1.0f;
    } else {
        follow_blend = 1.0f - Powerf(Jfg_BitwiseF32(gEngineDataVar_709), frame_delta);
    }

    state->pos.x += (target_pos.x - state->pos.x) * follow_blend;
    state->pos.y += (target_pos.y - state->pos.y) * follow_blend;
    state->hover_amp_x = JFG_SIDEKICK_HOVER_AMP_X;
    state->hover_amp_y = JFG_SIDEKICK_HOVER_AMP_Y;
    state->pos.z += (target_pos.z - state->pos.z) * follow_blend;

    if (state->blend_alpha != 0) {
        obj->flags_06 &= (s16)~JFG_SIDEKICK_FLAG_ACTIVE_FLIGHT;
    }
}

static void sidekickUpdateSteering(
    JfgSidekickObj *obj,
    JfgSidekickState *state,
    const JfgSidekickPlayerState *player_state,
    s32 frame_delta
) {
    f32 steer_blend = 1.0f - Powerf(gEngineDataVar_710, frame_delta);
    f32 roll_blend;
    s32 joy_x = gEngineStateVar_162;
    s32 joy_y = gEngineStateVar_163;
    s32 target_yaw_rate;
    s32 target_pitch_rate;

    if (joy_x >= 0x0D) {
        if (joy_x >= 0x42) {
            joy_x = 0x41;
        }
        target_yaw_rate = (0x0C - joy_x) * 8;
    } else if (joy_x < -0x0C) {
        if (joy_x < -0x41) {
            joy_x = -0x41;
        }
        target_yaw_rate = -((joy_x + 0x0C) * 8);
    } else {
        target_yaw_rate = 0;
    }

    state->yaw_rate = (s16)(state->yaw_rate + (s32)((f32)(target_yaw_rate - state->yaw_rate) * steer_blend));
    if ((target_yaw_rate == 0) && (state->yaw_rate >= -0x11) && (state->yaw_rate < 0x12)) {
        state->yaw_rate = 0;
    }
    state->rot.x = (s16)(state->rot.x + (state->yaw_rate * frame_delta));

    if (joy_y >= 0x0D) {
        if (joy_y >= 0x42) {
            joy_y = 0x41;
        }
        target_pitch_rate = (joy_y * 6) - 0x48;
    } else if (joy_y < -0x0C) {
        if (joy_y < -0x41) {
            joy_y = -0x41;
        }
        target_pitch_rate = (joy_y * 6) + 0x48;
    } else {
        target_pitch_rate = 0;
    }

    state->pitch_rate = (s16)(state->pitch_rate + (s32)((f32)(target_pitch_rate - state->pitch_rate) * steer_blend));
    if ((target_pitch_rate == 0) && (state->pitch_rate >= -0x11) && (state->pitch_rate < 0x12)) {
        state->pitch_rate = 0;
    }
    state->rot.y = (s16)(state->rot.y + (state->pitch_rate * frame_delta));

    if (state->rot.y >= (JFG_SIDEKICK_PITCH_LIMIT + 1)) {
        state->rot.y = JFG_SIDEKICK_PITCH_LIMIT;
    }
    if (state->rot.y < -JFG_SIDEKICK_PITCH_LIMIT) {
        state->rot.y = -JFG_SIDEKICK_PITCH_LIMIT;
    }
    if (player_state->sidekick_mode == JFG_SIDEKICK_MODE_EXPIRED) {
        state->rot.y = (s16)(state->rot.y - ((state->rot.y * frame_delta) >> 3));
    }

    roll_blend = 1.0f - Powerf(gEngineDataVar_711, frame_delta);
    state->rot.z = dAngle(state->rot.z, (s16)(state->yaw_rate * -20), roll_blend);

    obj->rot_z = state->rot.z;
    obj->rot_y = state->rot.y;
    obj->rot_x = state->rot.x;
}

static void sidekickUpdateFlight(
    JfgSidekickObj *obj,
    JfgSidekickState *state,
    JfgSidekickPlayerState *player_state,
    s32 frame_delta
) {
    f32 frame_f = (f32)frame_delta;
    Vec3f thrust_vec;
    f32 thrust_z;
    f32 hover_decay;

    obj->flags_06 |= JFG_SIDEKICK_FLAG_ACTIVE_FLIGHT;
    sidekickUpdateSteering(obj, state, player_state, frame_delta);

    camUseShake();

    if ((controlKeys & JFG_SIDEKICK_KEY_ACCEL) != 0) {
        state->accel_fwd += frame_f * gEngineDataVar_712;
        if (state->accel_fwd > 1.0f) {
            state->accel_fwd = 1.0f;
        }
    } else {
        state->accel_fwd = 0.0f;
    }

    if ((controlKeys & JFG_SIDEKICK_KEY_BRAKE) != 0) {
        state->accel_back += frame_f * gEngineDataVar_713;
        if (state->accel_back > 1.0f) {
            state->accel_back = 1.0f;
        }
    } else {
        state->accel_back = 0.0f;
    }

    thrust_z = (state->accel_fwd - state->accel_back) * frame_f;
    thrust_vec.x = 0.0f;
    thrust_vec.y = 0.0f;
    thrust_vec.z = thrust_z;
    mathOneFloatPY(&state->rot.x, &thrust_vec);

    if (thrust_z != 0.0f) {
        f32 vel_blend = 1.0f - Powerf(gEngineDataVar_714, frame_delta);
        Vec3f target_dir;
        f32 new_speed;

        state->dir.x *= state->speed;
        state->dir.y *= state->speed;
        state->dir.z *= state->speed;

        target_dir.x = thrust_vec.x + state->dir.x;
        target_dir.y = thrust_vec.y + state->dir.y;
        target_dir.z = thrust_vec.z + state->dir.z;

        state->dir.x += (target_dir.x - state->dir.x) * vel_blend;
        state->dir.y += (target_dir.y - state->dir.y) * vel_blend;
        state->dir.z += (target_dir.z - state->dir.z) * vel_blend;

        new_speed = sqrtf(
            (state->dir.x * state->dir.x) +
            (state->dir.y * state->dir.y) +
            (state->dir.z * state->dir.z)
        );
        state->speed = new_speed;
        if (new_speed > 0.0f) {
            state->dir.x /= new_speed;
            state->dir.y /= new_speed;
            state->dir.z /= new_speed;
            if (state->speed > JFG_SIDEKICK_MAX_SPEED) {
                state->speed = JFG_SIDEKICK_MAX_SPEED;
            }
        }
    } else {
        state->speed *= Powerf(Jfg_BitwiseF32(gEngineDataVar_715), frame_delta);
        if (state->speed < gEngineDataVar_716) {
            state->speed = 0.0f;
        }
    }

    if (state->wall_scrape_timer != 0) {
        if (state->speed > JFG_SIDEKICK_MIN_SCRAPE_SPEED) {
            state->speed -= 0.5f * frame_f;
            if (state->speed < JFG_SIDEKICK_MIN_SCRAPE_SPEED) {
                state->speed = JFG_SIDEKICK_MIN_SCRAPE_SPEED;
            }
        }
    } else if (state->bounce_flag != 0) {
        state->speed *= 0.5f;
    }

    obj->vel.x = state->dir.x * state->speed;
    obj->vel.y = state->dir.y * state->speed;
    obj->vel.z = state->dir.z * state->speed;

    state->pos.x += obj->vel.x * frame_f;
    state->pos.y += obj->vel.y * frame_f;
    state->pos.z += obj->vel.z * frame_f;

    hover_decay = Powerf(gEngineDataVar_717, frame_delta);
    state->hover_amp_x *= hover_decay;
    if (state->speed > 0.0f) {
        state->hover_amp_y *= hover_decay;
    } else {
        state->hover_amp_y += (JFG_SIDEKICK_HOVER_AMP_Y - state->hover_amp_y) * (1.0f - hover_decay);
    }

    if (player_state->sidekick_mode == JFG_SIDEKICK_MODE_ACTIVE_BIT) {
        s16 prev_energy = state->energy;

        if ((prev_energy > 0) && (frame_delta != 0)) {
            s32 ticks = frame_delta;
            do {
                robotTime += 1;
                state->energy_tick -= 1;
                if (state->energy_tick <= 0) {
                    state->energy_tick = 6;
                    state->energy -= 1;
                }
                ticks -= 1;
            } while ((state->energy > 0) && (ticks != 0));
        }

        if (state->energy < 0) {
            state->energy = 0;
        }

        if (state->energy < 101) {
            s32 threshold = 10;
            s32 warn_idx = 1;
            while (warn_idx != 11) {
                if ((state->energy <= threshold) && (threshold < prev_energy)) {
                    amSndPlay((JFG_SIDEKICK_SND_EXPIRED + warn_idx) & 0xFFFF, NULL);
                    break;
                }
                warn_idx += 1;
                threshold += 10;
            }
        }
    }

    if ((player_state->sidekick_mode == JFG_SIDEKICK_MODE_ACTIVE_BIT) && (state->energy == 0)) {
        amSndPlay(JFG_SIDEKICK_SND_EXPIRED, NULL);
        player_state->sidekick_mode = JFG_SIDEKICK_MODE_EXPIRED;
    }
}

static void sidekickHandleCollision(
    s16 *obj_raw,
    JfgSidekickObj *obj,
    JfgSidekickState *state,
    JfgSidekickReticleObj *reticle_obj,
    JfgSidekickCam *cam,
    s32 frame_delta
) {
    f32 col_radius = obj->def_header->col_desc->radius;
    u16 poly_mask = (u16)obj->def_header->col_desc->poly_flags;
    s32 hit_type = 0;
    Vec3f hit_point = {0.0f, 0.0f, 0.0f};
    JfgSidekickIntersectInfo intersect_info;
    Vec3f forward;
    f32 target_fx;
    f32 fx_blend;

    memset(&intersect_info, 0, sizeof(intersect_info));
    state->bounce_flag = 0;

    trackMakePolylist(
        1.0f,
        &state->prev_pos,
        &state->pos,
        &col_radius,
        (s32)JFG_SIDEKICK_POLY_FLAG_MASK,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (trackGetPlayerIntersect(
            (s32)(intptr_t)obj_raw,
            NULL,
            (s32)(intptr_t)&state->prev_pos,
            &state->pos.x,
            &col_radius,
            NULL,
            &poly_mask,
            (s32)(intptr_t)&intersect_info,
            1,
            &hit_type,
            &hit_point
        ) != 0) {
        Vec3f normal = intersect_info.normal;
        Vec3f neg_dir;
        f32 dot;

        neg_dir.x = -state->dir.x;
        neg_dir.y = -state->dir.y;
        neg_dir.z = -state->dir.z;
        dot = (normal.z * neg_dir.z) + (neg_dir.x * normal.x) + (neg_dir.y * normal.y);

        if (hit_type >= 0) {
            f32 horiz = sqrtf((normal.z * normal.z) + (normal.x * normal.x));
            s16 slope_angle = (s16)(Arctanf(normal.y, horiz) - 0x4000);
            f32 slope_sin = Sinf((u32)(s32)slope_angle);
            f32 norm_len = sqrtf((normal.x * normal.x) + (slope_sin * slope_sin) + (normal.z * normal.z));

            state->speed = JFG_SIDEKICK_MAX_SPEED;
            state->dir.x = normal.x / norm_len;
            state->dir.z = normal.z / norm_len;
            state->dir.y = slope_sin / norm_len;
        } else if ((state->wall_scrape_timer == 0) &&
                   (state->speed >= JFG_SIDEKICK_MIN_SCRAPE_SPEED) &&
                   ((dot < gEngineDataVar_718) || (gEngineDataVar_719 < dot))) {
            f32 two_dot = 2.0f * dot;
            f32 bounce_spd = state->speed * 2.5f;

            state->dir.x = (normal.x * two_dot) - neg_dir.x;
            state->dir.y = (normal.y * two_dot) - neg_dir.y;
            state->dir.z = (normal.z * two_dot) - neg_dir.z;
            state->bounce_speed = bounce_spd;

            cam->shake_vel.x = normal.x * bounce_spd;
            cam->shake_vel.y = normal.y * bounce_spd;
            cam->shake_vel.z = normal.z * bounce_spd;
            state->bounce_flag = 1;
        } else {
            Vec3f tangent;
            s16 saved_rot_y = obj->rot_y;
            s16 saved_rot_x = obj->rot_x;

            tangent.x = (normal.y * state->dir.z) - (state->dir.y * normal.z);
            tangent.y = (normal.z * state->dir.x) - (state->dir.z * normal.x);
            tangent.z = (normal.x * state->dir.y) - (state->dir.x * normal.y);

            state->dir.x = (tangent.y * normal.z) - (normal.y * tangent.z);
            state->dir.y = (tangent.z * normal.x) - (normal.z * tangent.x);
            state->dir.z = (tangent.x * normal.y) - (normal.x * tangent.y);

            obj->pos.x = state->pos.x - (normal.x * col_radius);
            obj->pos.y = state->pos.y - (normal.y * col_radius);
            obj->pos.z = state->pos.z - (normal.z * col_radius);

            obj->rot_x = (s16)Arctanf(normal.x, normal.z);
            obj->rot_y = (s16)Arctanf(sqrtf((normal.z * normal.z) + (normal.x * normal.x)), normal.y);
            obj->trigger_flag = 1;
            partUpdateTriggers(obj_raw, frame_delta);

            obj->rot_y = saved_rot_y;
            obj->rot_x = saved_rot_x;
            state->wall_scrape_timer = (s16)(state->wall_scrape_timer + frame_delta);
        }
    } else {
        state->wall_scrape_timer = 0;
        state->bounce_flag = 0;
    }

    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    mathOneFloatPY(&state->rot.x, &forward);

    reticle_obj->pos.x = forward.x + state->pos.x;
    reticle_obj->pos.y = forward.y + state->pos.y;
    reticle_obj->pos.z = forward.z + state->pos.z;

    target_fx = (f32)state->wall_scrape_timer * 4.0f;
    if (target_fx > 200.0f) {
        target_fx = 200.0f;
    }
    fx_blend = 1.0f - Powerf(gEngineDataVar_720, frame_delta);
    state->scrape_fx_level += (target_fx - state->scrape_fx_level) * fx_blend;
    reticle_obj->alpha_3B = (s8)(s32)state->scrape_fx_level;
}

static void sidekickUpdateAudio(
    JfgSidekickState *state,
    const JfgSidekickPlayerState *player_state,
    s32 frame_delta
) {
    if (((state->flags_94 & JFG_SIDEKICK_COOP_FLAG_BIT) == 0U) &&
        ((player_state->sidekick_mode & JFG_SIDEKICK_MODE_ACTIVE_BIT) == 0U)) {
        /* TODO: binary passes voice handle in $a0; game_api.h types amSndStop(void). */
        if (state->sfx_engine_a != 0) {
            amSndStop();
        }
        if (state->sfx_engine_b != 0) {
            amSndStop();
        }
        if (state->sfx_bounce != 0) {
            amSndStop();
        }
        if (state->sfx_scrape != 0) {
            amSndStop();
        }
        return;
    }

    if (state->sfx_engine_a == 0) {
        amSndPlay(JFG_SIDEKICK_SND_ENGINE_A, &state->sfx_engine_a);
    }
    if (state->sfx_engine_b == 0) {
        amSndPlay(JFG_SIDEKICK_SND_ENGINE_B, &state->sfx_engine_b);
    }

    {
        s16 abs_yaw = (state->yaw_rate < 0) ? (s16)-state->yaw_rate : state->yaw_rate;
        s16 abs_pitch = (state->pitch_rate < 0) ? (s16)-state->pitch_rate : state->pitch_rate;
        f32 speed_pitch = (state->speed * 0.125f) * gEngineDataVar_722;
        f32 sin_yaw = Sinf((u32)(s32)(abs_yaw * 45));
        f32 sin_pitch = Sinf((u32)(s32)(abs_pitch * 45));
        f32 target_pitch_b = (sin_pitch * gEngineDataVar_723) +
                             (gEngineDataVar_724 + (sin_yaw * gEngineDataVar_723)) +
                             speed_pitch;
        f32 pitch_a_blend = 1.0f - Powerf(gEngineDataVar_725, frame_delta);
        f32 pitch_b_blend = 1.0f - Powerf(gEngineDataVar_727, frame_delta);

        state->sfx_pitch_a += ((gEngineDataVar_726 + speed_pitch) - state->sfx_pitch_a) * pitch_a_blend;
        amSndSetPitchDirect(state->sfx_engine_a, Jfg_BitwiseS32(state->sfx_pitch_a));

        state->sfx_pitch_b += (target_pitch_b - state->sfx_pitch_b) * pitch_b_blend;
        amSndSetPitchDirect(state->sfx_engine_b, Jfg_BitwiseS32(state->sfx_pitch_b));
    }

    if (state->bounce_flag != 0) {
        u8 bounce_vol;

        if (state->sfx_bounce != 0) {
            /* TODO: binary passes state->sfx_bounce in $a0; game_api.h types amSndStop(void). */
            amSndStop();
        }
        bounce_vol = (u8)(s32)(state->speed * 15.875f);
        amSndPlay(JFG_SIDEKICK_SND_BOUNCE, &state->sfx_bounce);
        amSndSetVol(JFG_SIDEKICK_SND_BOUNCE, state->sfx_bounce, (s32)bounce_vol);
    }

    {
        f32 target_scrape_vol = (f32)state->wall_scrape_timer * gEngineDataVar_728;
        f32 vol_blend = 1.0f - Powerf(gEngineDataVar_729, frame_delta);
        u8 scrape_vol;

        if (target_scrape_vol > 127.0f) {
            target_scrape_vol = 127.0f;
        }
        state->sfx_scrape_vol += (target_scrape_vol - state->sfx_scrape_vol) * vol_blend;
        scrape_vol = (u8)((s32)state->sfx_scrape_vol & 0xFF);

        if (scrape_vol != 0U) {
            if (state->sfx_scrape == 0) {
                amSndPlay(JFG_SIDEKICK_SND_SCRAPE, &state->sfx_scrape);
            }
            amSndSetPitchDirect(
                state->sfx_scrape,
                Jfg_BitwiseS32((state->speed * 0.125f) + 0.75f)
            );
            amSndSetVol(JFG_SIDEKICK_SND_SCRAPE, state->sfx_scrape, (s32)scrape_vol);
        } else if (state->sfx_scrape != 0) {
            /* TODO: binary passes state->sfx_scrape in $a0; game_api.h types amSndStop(void). */
            amSndStop();
        }
    }
}

void sidekickControl(s16 *obj_raw, s32 frame_delta) {
    OpaquePtr obj_opaque = obj_raw;
    JfgSidekickObj *obj = obj_opaque;
    JfgSidekickState *state = obj->state;
    JfgSidekickPlayerObj *owner_player = state->owner_player;
    JfgSidekickPlayerState *player_state;
    JfgSidekickReticleObj *reticle_obj = NULL;
    JfgSidekickCam *cam = NULL;
    s16 *anim_cmd;

    if (owner_player == NULL) {
        return;
    }

    player_state = owner_player->state;
    gEngineStateVar_168 = state->anim_cmds;

    sidekickUpdateJoypad(state, player_state);

    state->hover_phase = (s16)(state->hover_phase + (frame_delta << 8));
    state->anim_phase = (s16)(state->anim_phase + (frame_delta * 0x4800));
    state->prev_pos = state->pos;

    if ((player_state->sidekick_mode & JFG_SIDEKICK_MODE_ACTIVE_BIT) == 0U) {
        sidekickUpdateFollow(obj_raw, obj, state, frame_delta);
    } else {
        OpaquePtr cam_raw;
        reticle_obj = player_state->reticle_obj;
        cam_raw = camGetPtr();
        cam = cam_raw;
        sidekickUpdateFlight(obj, state, player_state, frame_delta);
    }

    if (state->blend_alpha == 0) {
        state->wall_scrape_timer = 0;
        state->bounce_flag = 0;
        state->yaw_rate = 0;
        state->pitch_rate = 0;
        state->speed = 0.0f;
        state->accel_fwd = 0.0f;
        state->accel_back = 0.0f;
        state->dir.x = 0.0f;
        state->dir.y = 0.0f;
        state->dir.z = 0.0f;
        state->prev_pos = state->pos;
        if ((player_state->sidekick_mode & JFG_SIDEKICK_MODE_ACTIVE_BIT) == 0U) {
            obj->flags_06 &= (s16)~JFG_SIDEKICK_FLAG_ACTIVE_FLIGHT;
        }
    } else if ((player_state->sidekick_mode & JFG_SIDEKICK_MODE_ACTIVE_BIT) != 0U) {
        sidekickHandleCollision(obj_raw, obj, state, reticle_obj, cam, frame_delta);
    }

    state->blend_alpha = (s16)(state->blend_alpha + (frame_delta * 4));
    if (state->blend_alpha >= 0x100) {
        state->blend_alpha = 0xFF;
    }

    obj->pos.x = (Sinf((u32)(s32)(state->hover_phase * 2)) * state->hover_amp_x) + state->pos.x;
    obj->pos.y = (Sinf((u32)(s32)state->hover_phase) * state->hover_amp_y) + state->pos.y;
    obj->pos.z = state->pos.z;

    if (((state->flags_94 & JFG_SIDEKICK_COOP_FLAG_BIT) != 0U) ||
        ((player_state->sidekick_mode & JFG_SIDEKICK_MODE_ACTIVE_BIT) != 0U)) {
        OpaquePtr state_opaque = state;
        s32 *state_words = state_opaque;
        level_helper_12(obj_raw, state_words, player_state->sidekick_mode, frame_delta);
    } else {
        JfgSidekickPlayerObj *follow_player = state->owner_player;
        if (follow_player != NULL) {
            s16 target_roll;
            f32 rot_blend;

            if (((player_state->state_flags_01 & 3) == JFG_SIDEKICK_MODE_BOOST) ||
                (player_state->mode_568 == JFG_SIDEKICK_MODE_BOOST)) {
                target_roll = 0;
            } else {
                target_roll = follow_player->rot_z;
            }

            rot_blend = 1.0f - Powerf(gEngineDataVar_721, frame_delta);
            obj->rot_x = dAngle(obj->rot_x, (s16)(follow_player->rot_x + 0x8000), rot_blend);
            obj->rot_y = dAngle(obj->rot_y, (s16)(-follow_player->rot_y), rot_blend);
            obj->rot_z = dAngle(obj->rot_z, target_roll, rot_blend);
        }
        state->rot.x = obj->rot_x;
        state->rot.z = 0;
        state->rot.y = obj->rot_y;
    }

    {
        s32 pos_x_int = (s32)obj->pos.x;
        s32 pos_y_int = (s32)obj->pos.y;
        s32 pos_z_int = (s32)obj->pos.z;
        s16 cur_block = obj->block_id;
        const JfgSidekickBlockBounds *bounds = (const JfgSidekickBlockBounds *)(intptr_t)trackBlockDim((s32)cur_block);

        if ((bounds == NULL) ||
            (pos_x_int < bounds->min_x) || (bounds->max_x < pos_x_int) ||
            (pos_y_int < bounds->min_y) || (bounds->max_y < pos_y_int) ||
            (pos_z_int < bounds->min_z) || (bounds->max_z < pos_z_int)) {
            cur_block = trackGetBlock((f32)pos_x_int, (f32)pos_y_int, (f32)pos_z_int);
        }
        if (cur_block != -1) {
            obj->block_id = cur_block;
        }
    }

    anim_cmd = gEngineStateVar_168;
    anim_cmd[0] = 0x2008;
    anim_cmd[1] = state->anim_phase;
    anim_cmd[2] = 0x1000;
    gEngineStateVar_168 = &anim_cmd[3];

    {
        OpaquePtr state_opaque = state;
        s32 *state_words = state_opaque;
        OpaquePtr player_opaque = player_state;
        BytePtr player_bytes = player_opaque;
        level_helper_13(obj_raw, state_words, player_bytes, frame_delta);
    }

    sidekickUpdateAudio(state, player_state, frame_delta);
}
