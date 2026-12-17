/* Hovership camera steering, manual aim state, boost/turn handling, and damping helpers. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b20.h"

void hovershipcamera_step_1(s16 *obj_raw, OpaquePtr hover_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgHoverObj *obj = jfgHoverObjFromS16(obj_raw);
    JfgHoverCtrlState *hover = hover_raw;
    u8 is_mp = multiPlayerGame;
    s32 dt_int = (s32)dt_frames;
    f32 speed_damp;
    f32 pitch_delta;
    f32 body_blend;
    s16 yaw_diff;
    s16 pitch_tilt;
    s16 roll_tilt;
    u8 turn_mode;

    hover->hover_height_594 = gMod053_hovershipcamera_data_16;

    if (((is_mp == 0U) || (multiGameType != JFG_HOVER_MULTI_RACE_TYPE)) &&
        (racingInGame == 0U) &&
        ((controlKeys & JFG_HOVER_AIM_KEY_MASK) != 0)) {
        hover->aim_pitch_bias_1E2 = 0;
        hover->aim_pitch_smoothed_1E0 = 0;
        hover->weapon_mode_568 = JFG_HOVER_MANUAL_AIM_MODE;
        hover->aim_yaw_cur_1CE = 0;
        hover->aim_pitch_cur_1D0 = 0;
        hover->aim_aux_1E4 = 0.0f;
        hover->aim_aux_1E8 = 0.0f;
        hover->aim_world_yaw_1C6 = obj->rot_x;
        hover->aim_world_pitch_1C8 = obj->rot_y;
        hover->aim_yaw_lag_1DC = hover->aim_yaw_cur_1CE;
        hover->aim_world_yaw_prev_1CA = hover->aim_world_yaw_1C6;
        hover->aim_world_pitch_prev_1CC = hover->aim_world_pitch_1C8;
        hover->aim_pitch_lag_1DE = hover->aim_pitch_cur_1D0;
        return;
    }

    if ((controlDkeys & JFG_HOVER_BOOST_KEY_MASK) != 0) {
        if (((is_mp != 0U) && (multiGameType == JFG_HOVER_MULTI_RACE_TYPE)) || (racingInGame != 0U)) {
            if (sprintPlayerBoost((s32)hover->player_id) != 0) {
                hover->boost_timer_58C = JFG_HOVER_BOOST_DURATION;
                if (raceGameSingleScreen != 0) {
                    amSndPlay(JFG_HOVER_BOOST_SFX_ID, NULL);
                } else {
                    amSndPlayXYZ(
                        JFG_HOVER_BOOST_SFX_ID,
                        jfgCamF32Bits(obj->pos.x),
                        obj->pos.y,
                        jfgCamF32Bits(obj->pos.z),
                        JFG_HOVER_BOOST_SFX_PRIORITY,
                        NULL
                    );
                }
            }
        } else if (hover->boost_timer_58C == 0) {
            hover->boost_timer_58C = JFG_HOVER_BOOST_DURATION;
            amSndPlay(JFG_HOVER_BOOST_SFX_ID, NULL);
        }
        is_mp = multiPlayerGame;
    }

    if (((is_mp == 0U) || (multiGameType != JFG_HOVER_MULTI_RACE_TYPE)) && (racingInGame == 0U)) {
        if ((*jfgCamKeysPtrFromAddr(controlModeKeys) & controlKeys) != 0) {
            hover->mode_timer_1F4 = JFG_HOVER_MODE_SWITCH_FRAMES;
        }
    }

    turn_mode = hover->turn_mode_13E;
    if (turn_mode >= 2U) {
        target_yaw = hover->turn_target_yaw_13C;
    }
    target_speed = -target_speed;

    if ((turn_mode >= 2U) && (hover->turn_timer_576 != 0)) {
        s16 yaw_step = (s16)(dt_int * JFG_HOVER_TURN_YAW_STEP);
        s32 next_timer;

        yaw_diff = yaw_step;
        if (hover->turn_dir_13F < JFG_HOVER_TURN_DIR_CENTER) {
            hover->aim_yaw_11C = (s16)(hover->aim_yaw_11C - yaw_step);
        } else {
            hover->aim_yaw_11C = (s16)(hover->aim_yaw_11C + yaw_step);
        }

        next_timer = (s32)hover->turn_timer_576 - dt_int;
        hover->turn_timer_576 = (next_timer < 0) ? 0 : (s8)next_timer;
    } else {
        f32 yaw_damp = (turn_mode != 0U)
            ? gMod053_hovershipcamera_data_17
            : JFG_HOVER_YAW_DAMP_DEFAULT;
        f32 yaw_blend = 1.0f - Powerf(yaw_damp, dt_int);

        yaw_diff = (s16)(dAngle(hover->aim_yaw_11C, target_yaw, 1.0f - yaw_damp) - hover->aim_yaw_11C);

        if (hover->turn_mode_13E == 0U) {
            if (yaw_diff < -JFG_HOVER_TURN_DIFF_THRESH) {
                if (hover->turn_dir_13F > 0U) {
                    hover->turn_dir_13F = (u8)(hover->turn_dir_13F - 1U);
                }
            } else if (yaw_diff > JFG_HOVER_TURN_DIFF_THRESH) {
                if (hover->turn_dir_13F < JFG_HOVER_TURN_DIR_MAX) {
                    hover->turn_dir_13F = (u8)(hover->turn_dir_13F + 1U);
                }
            } else {
                hover->turn_dir_13F = JFG_HOVER_TURN_DIR_CENTER;
            }
        }

        hover->aim_yaw_11C = dAngle(hover->aim_yaw_11C, target_yaw, yaw_blend);
    }

    if (target_speed > 0.0f) {
        body_blend = 0.0f;
    } else {
        body_blend = 1.0f - Powerf(
            (target_speed * gMod053_hovershipcamera_data_18) + gMod053_hovershipcamera_data_19,
            dt_int
        );
    }

    hover->body_yaw_128 = dAngle(hover->body_yaw_128, hover->aim_yaw_11C, body_blend);
    target_speed *= Cosf((s32)(s16)(hover->aim_yaw_11C - hover->body_yaw_128));
    if (target_speed > 0.0f) {
        target_speed = 0.0f;
    }

    if ((controlKeys & JFG_HOVER_BRAKE_KEY_MASK) != 0) {
        speed_damp = gMod053_hovershipcamera_data_20;
        target_speed = 0.0f;
    } else if (target_speed < hover->move_speed_04) {
        speed_damp = gMod053_hovershipcamera_data_21;
    } else {
        speed_damp = JFG_HOVER_ACCEL_DECEL_FACTOR;
    }

    pitch_delta = (hover->move_speed_04 - target_speed) * (1.0f - speed_damp);
    hover->move_speed_04 += (target_speed - hover->move_speed_04) * (1.0f - Powerf(speed_damp, dt_int));
    if ((gMod053_hovershipcamera_data_22 < hover->move_speed_04) &&
        (gMod053_hovershipcamera_data_22 < target_speed)) {
        hover->move_speed_04 = 0.0f;
    }

    pitch_tilt = (s16)(s32)(pitch_delta * JFG_HOVER_PITCH_TILT_SCALE);
    if (pitch_tilt < JFG_HOVER_PITCH_TILT_MIN) {
        pitch_tilt = JFG_HOVER_PITCH_TILT_MIN;
    }
    if (pitch_tilt > JFG_HOVER_PITCH_TILT_MAX) {
        pitch_tilt = JFG_HOVER_PITCH_TILT_MAX;
    }
    gMod053_hovershipcamera_bss_2 = pitch_tilt;

    roll_tilt = (s16)(s32)((f32)yaw_diff * JFG_HOVER_ROLL_TILT_SCALE);
    if (roll_tilt < JFG_HOVER_ROLL_TILT_MIN) {
        roll_tilt = JFG_HOVER_ROLL_TILT_MIN;
    }
    if (roll_tilt > JFG_HOVER_ROLL_TILT_MAX) {
        roll_tilt = JFG_HOVER_ROLL_TILT_MAX;
    }
    gMod053_hovershipcamera_bss_3 = roll_tilt;
}

void hovershipcamera_step_2(s16 *obj_raw, OpaquePtr hover_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgHoverObj *obj = jfgHoverObjFromS16(obj_raw);
    JfgHoverCtrlState *hover = hover_raw;
    s32 dt_int = (s32)dt_frames;
    s16 aim_yaw = 0;
    s16 aim_pitch = 0;
    f32 aim_blend;
    s16 *cmd_buf;

    (void)target_speed;
    (void)target_yaw;

    if ((controlKeys & JFG_HOVER_AIM_KEY_MASK) == 0) {
        hover->weapon_mode_568 = 0U;
        hover->cam_yaw_base_104 = (s16)(JFG_HOVER_ANGLE_FLIP - obj->rot_x);
        return;
    }

    hover->move_speed_04 *= Powerf(gMod053_hovershipcamera_data_23, dt_int);
    if ((gMod053_hovershipcamera_data_24 < hover->move_speed_04) &&
        (hover->move_speed_04 < gMod053_hovershipcamera_data_25)) {
        hover->move_speed_04 = 0.0f;
    }

    controlGetManualAim(
        jfgHoverObjToS32(obj),
        hover_raw,
        JFG_HOVER_AIM_FOV_STEP,
        JFG_HOVER_AIM_FOV_STEP,
        JFG_HOVER_AIM_PITCH_MIN,
        JFG_HOVER_AIM_PITCH_MAX,
        &aim_yaw,
        &aim_pitch,
        dt_frames
    );

    aim_blend = 1.0f - Powerf(gMod053_hovershipcamera_data_26, dt_int);
    hover->aim_pitch_smoothed_1E0 = dAngle(hover->aim_pitch_smoothed_1E0, aim_pitch, aim_blend);
    aim_pitch = (s16)(aim_pitch + hover->aim_pitch_bias_1E2);
    hover->aim_yaw_lag_1DC = dAngle(hover->aim_yaw_lag_1DC, aim_yaw, aim_blend);
    hover->aim_pitch_lag_1DE = dAngle(hover->aim_pitch_lag_1DE, aim_pitch, aim_blend);
    hover->aim_yaw_cur_1CE = dAngle(hover->aim_yaw_cur_1CE, aim_yaw, aim_blend);
    hover->aim_pitch_cur_1D0 = dAngle(hover->aim_pitch_cur_1D0, aim_pitch, aim_blend);

    hover->aim_world_yaw_1C6 = (s16)(hover->aim_yaw_cur_1CE + obj->rot_x);
    hover->aim_world_yaw_prev_1CA = hover->aim_world_yaw_1C6;
    hover->aim_world_pitch_1C8 = (s16)(hover->aim_pitch_cur_1D0 + obj->rot_y);
    hover->aim_world_pitch_prev_1CC = hover->aim_world_pitch_1C8;

    aim_yaw = hover->aim_yaw_cur_1CE;
    aim_pitch = hover->aim_pitch_cur_1D0;
    if (hover->bob_phase_1F6 != 0) {
        s32 bob_sin = mathSin((u32)(s32)(s16)((s32)hover->bob_phase_1F6 << 12));
        aim_pitch = (s16)(aim_pitch + (s16)(((s32)hover->bob_amp_1F7 * bob_sin) >> 8));
    }

    cmd_buf = jfgHoverCmdCursorGet(&gMod053_hovershipcamera_bss_1);
    cmd_buf[0] = JFG_HOVER_CMD_PITCH_LAG;
    cmd_buf[1] = hover->aim_pitch_lag_1DE;
    cmd_buf[2] = JFG_HOVER_CMD_YAW_LAG;
    cmd_buf[3] = hover->aim_yaw_lag_1DC;
    cmd_buf[4] = JFG_HOVER_CMD_AIM_PITCH;
    cmd_buf[5] = aim_pitch;
    cmd_buf[6] = JFG_HOVER_CMD_AIM_YAW;
    cmd_buf[7] = aim_yaw;
    cmd_buf[8] = JFG_HOVER_CMD_EYE_PITCH;
    cmd_buf[9] = aim_pitch;
    cmd_buf[10] = JFG_HOVER_CMD_EYE_YAW;
    cmd_buf[11] = aim_yaw;
    gMod053_hovershipcamera_bss_1 = jfgHoverCmdCursorAdvance(cmd_buf + JFG_HOVER_CMD_COUNT);
}

void hovershipcamera_step_3(s16 *obj_raw, s32 hover_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgHoverObj *obj = jfgHoverObjFromS16(obj_raw);
    JfgHoverCtrlState *hover = jfgHoverStateFromS32(hover_raw);
    s32 dt_int = (s32)dt_frames;
    f32 damp;

    (void)target_speed;
    (void)target_yaw;

    obj->hitbox->hp = 0;
    damp = Powerf(gMod053_hovershipcamera_data_27, dt_int);
    hover->move_speed_04 *= damp;
    hover->flags_541 &= 0xF0U;
    hover->side_speed_10 *= damp;

    if (hover->mode_02 == 0U) {
        hover->hover_height_594 *= damp;
    } else {
        f32 clamped_height = hover->thrust_gauge_60 * JFG_HOVER_HEIGHT_GAUGE_SCALE;

        if (clamped_height > JFG_HOVER_HEIGHT_MAX) {
            clamped_height = JFG_HOVER_HEIGHT_MAX;
        }
        hover->hover_height_594 = clamped_height;
        obj->vel_y *= Powerf(gMod053_hovershipcamera_data_28, dt_int);
    }

    if (gMod053_hovershipcamera_data_29 < obj->slope_metric_28) {
        s32 next_sink = (s32)hover->sink_timer_19C + dt_int;

        if (next_sink >= JFG_HOVER_SINK_TIMER_LIMIT) {
            obj->flags_06 |= JFG_HOVER_DEAD_FLAG_BIT;
            hover->sink_flag_193 = 1;
        } else {
            hover->sink_timer_19C = (s8)next_sink;
        }
    }
}

f32 hovershipcamera_step_4(s16 *obj_raw, OpaquePtr hover_raw, f32 target_speed, s16 target_yaw) {
    JfgHoverObj *obj = jfgHoverObjFromS16(obj_raw);
    JfgHoverCtrlState *hover = hover_raw;
    u8 mode = hover->weapon_mode_568;

    if ((mode != 0U) && (mode != 3U)) {
        hover->turn_mode_13E = 0U;
        hover->turn_dir_13F = JFG_HOVER_TURN_DIR_CENTER;
        hover->turn_timer_576 = 0;
        return target_speed;
    }

    if (hover->turn_mode_13E == 0U) {
        s16 yaw_diff = (s16)(obj->rot_x - target_yaw);

        if ((yaw_diff < -JFG_HOVER_TURN_FLIP_THRESH) || (yaw_diff > JFG_HOVER_TURN_FLIP_THRESH)) {
            u8 turn_dir = hover->turn_dir_13F;

            hover->turn_target_yaw_13C = target_yaw;
            if ((turn_dir == 0U) || (turn_dir == JFG_HOVER_TURN_DIR_MAX)) {
                hover->turn_timer_576 = JFG_HOVER_TURN_SPIN_FRAMES;
                hover->turn_mode_13E = 2U;
            } else {
                hover->turn_timer_576 = 0;
                hover->turn_mode_13E = 1U;
            }
        }
        return target_speed;
    }

    if (((multiPlayerGame == 0U) && (racingInGame == 0U)) || (sprintAIPlayer(hover->player_id) == 0)) {
        rumbleMax((s32)hover->player_id, JFG_HOVER_RUMBLE_TIME, JFG_HOVER_RUMBLE_STRENGTH);
    }

    if (hover->turn_timer_576 == 0) {
        if (hover->turn_mode_13E >= 2U) {
            s16 saved_diff = (s16)(hover->turn_target_yaw_13C - obj->rot_x);
            if ((saved_diff >= -JFG_HOVER_TURN_ALIGN_TOL) && (saved_diff <= JFG_HOVER_TURN_ALIGN_TOL)) {
                hover->turn_mode_13E = 0U;
            }
        } else {
            s16 yaw_delta = (s16)(hover->turn_target_yaw_13C - target_yaw);
            s16 cur_diff = (s16)(target_yaw - obj->rot_x);

            if ((yaw_delta >= -0x6FFF) && (yaw_delta < JFG_HOVER_TURN_FLIP_THRESH)) {
                hover->turn_mode_13E = 0U;
            }
            if ((cur_diff >= -JFG_HOVER_TURN_ALIGN_TOL) && (cur_diff <= JFG_HOVER_TURN_ALIGN_TOL)) {
                hover->turn_mode_13E = 0U;
            }
        }
    }

    if (hover->turn_mode_13E == 0U) {
        hover->turn_dir_13F = JFG_HOVER_TURN_DIR_CENTER;
        hover->turn_timer_576 = 0;
        return target_speed;
    }

    return 0.0f;
}
