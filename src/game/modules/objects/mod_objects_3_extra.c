/* Girl/player airborne, jetpack, and manual-aim step handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b19.h"

void girlcontrol_step_9(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgGirlActorObj *obj = obj_raw;
    JfgGirlCtrlState *ctrl = ctrl_raw;
    const JfgGirlControlModeKeys *mode_keys = jfgGirlGetControlModeKeys();
    s32 dt_int = (s32)dt_frames;

    ctrl->turn_timer_576 = 0;
    if ((mode_keys->jump_mask_0C & (u32)controlKeys) == 0U) {
        ctrl->jump_boost_ready_58E = 1;
    }

    if (((ctrl->track_seg_360->flags_05 & ctrl->track_mask_532) != 0U) && (ctrl->jump_charge_57A == 0)) {
        if (((ctrl->track_flags_520 & JFG_GIRL_TRACK_WATER_FLAG) == 0) || (ctrl->invuln_timer_5C8 != 0)) {
            f32 fall_dist;

            ctrl->hover_active_14A = 0;
            ctrl->hover_locked_14B = 0;
            ctrl->hover_thrust_594 = 0.0f;
            ctrl->weapon_mode_568 = ctrl->prev_weapon_mode_56A;

            fall_dist = ctrl->jump_start_y_57C - obj->pos.y;
            if (ctrl->char_slot == JFG_GIRL_CHAR_JUNO) {
                if (fall_dist > JFG_GIRL_FALL_DIST_HURT_LOW) {
                    ctrl->fall_damage_190 = (s8)-0x80;
                } else if (fall_dist > JFG_GIRL_FALL_DIST_HURT_HIGH) {
                    ctrl->fall_damage_190 = (s8)-0x40;
                }
            } else if (fall_dist > JFG_GIRL_FALL_DIST_HURT_HIGH) {
                ctrl->fall_damage_190 = (s8)-0x80;
            }

            if (fall_dist > JFG_GIRL_FALL_DIST_LAND) {
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_HARD_LAND, 0.0f);
                ctrl->jump_wait_56B = JFG_GIRL_LAND_WAIT_FRAMES;
                ctrl->weapon_mode_568 = JFG_GIRL_MODE_GROUND;
            } else if (ctrl->weapon_mode_568 == JFG_GIRL_MODE_CRAWL) {
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_CROUCH_IDLE, 0.0f);
            } else if (ctrl->weapon_mode_568 == JFG_GIRL_MODE_CROUCH) {
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_CROUCH_STOP, 0.0f);
            } else {
                girlcontrol_step_16(obj_raw, ctrl_raw, (s32)girlcontrol_step_15(ctrl_raw), 0.0f);
                ctrl->weapon_mode_568 = JFG_GIRL_MODE_GROUND;
            }

            charSpeak(obj_raw, 1U);
            if (ctrl->floor_dist_60 < 1.0f) {
                const JfgGirlLevelState *level = jfgGirlGetLevelState();
                obj->runtime_flags |= jfgGirlGetWorldLandingFlag(level->world_id_E2);
            }
        }
    } else if (ctrl->jump_charge_57A > 0) {
        ctrl->jump_charge_57A = (s8)(ctrl->jump_charge_57A - dt_int);
        if ((mode_keys->jump_mask_0C & (u32)controlKeys) != 0U) {
            ctrl->jump_hold_57B = (u8)(ctrl->jump_hold_57B + dt_int);
        } else {
            ctrl->jump_charge_57A = 0;
        }

        if (ctrl->jump_charge_57A <= 0) {
            if (obj->anim_frame_28 < 0.25f) {
                obj->anim_frame_28 = gMod015_girlcontrol_data_37;
            }
            ctrl->jump_charge_57A = 0;
            charSpeak(obj_raw, 0U);
            if (ctrl->backward_569 != 0U) {
                obj->vel_y += JFG_GIRL_JUMP_VEL_HIGH;
            } else {
                u8 hold_ticks = ctrl->jump_hold_57B;
                if (hold_ticks > JFG_GIRL_JUMP_HOLD_MAX_FRAMES) {
                    ctrl->jump_hold_57B = JFG_GIRL_JUMP_HOLD_MAX_FRAMES;
                    hold_ticks = JFG_GIRL_JUMP_HOLD_MAX_FRAMES;
                }
                obj->vel_y += JFG_GIRL_JUMP_VEL_BASE + ((JFG_GIRL_JUMP_VEL_BASE * (f32)hold_ticks) / 24.0f);
            }
        }
        target_speed = 0.0f;
    } else if (ctrl->hover_active_14A != 0) {
        s16 prev_fuel = ctrl->hover_fuel_58C;

        obj->anim_frame_28 = 0.0f;
        ctrl->jump_start_y_57C += (obj->pos.y - ctrl->jump_start_y_57C) *
            (1.0f - Powerf(gMod015_girlcontrol_data_38, dt_int));

        if (((mode_keys->action_mask_10 & (u32)controlKeys) != 0U) && (prev_fuel > 0)) {
            f32 thrust_blend = 1.0f - Powerf(gMod015_girlcontrol_data_39, dt_int);
            f32 target_thrust;

            ctrl->hover_fuel_58C = (s16)(prev_fuel - dt_int);
            ctrl->hover_osc_591 = (s8)(ctrl->hover_osc_591 + (dt_int * 2));
            target_thrust = (Sinf((u32)(s32)ctrl->hover_osc_591 << 8) * JFG_GIRL_JETPACK_OSC_AMP) + 1.0f;
            ctrl->hover_thrust_594 += (target_thrust - ctrl->hover_thrust_594) * thrust_blend;
            obj->vel_y *= Powerf(gMod015_girlcontrol_data_40, dt_int);
            gMod015_girlcontrol_bss_1 |= 1;
            gMod015_girlcontrol_bss_2 |= 1;
        } else if (((mode_keys->jump_mask_0C & (u32)controlKeys) != 0U) && (prev_fuel > 0)) {
            ctrl->hover_fuel_58C = (s16)(prev_fuel - (dt_int * 2));
            ctrl->hover_thrust_594 += (1.0f - ctrl->hover_thrust_594) *
                (1.0f - Powerf(gMod015_girlcontrol_data_41, dt_int));
            obj->vel_y += (JFG_GIRL_JETPACK_ASCEND_VEL - obj->vel_y) *
                (1.0f - Powerf(gMod015_girlcontrol_data_42, dt_int));
            gMod015_girlcontrol_bss_1 |= 2;
            gMod015_girlcontrol_bss_2 |= 1;
        } else {
            ctrl->hover_thrust_594 *= Powerf(gMod015_girlcontrol_data_43, dt_int);
            if (ctrl->hover_thrust_594 < gMod015_girlcontrol_data_44) {
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_FALL, 0.0f);
                ctrl->hover_active_14A = 0;
                ctrl->hover_thrust_594 = 0.0f;
            }
        }

        if (prev_fuel != ctrl->hover_fuel_58C) {
            ctrl->hover_hud_timer_592 = JFG_GIRL_JETPACK_HUD_FRAMES;
        }

        if (ctrl->hover_fuel_58C < JFG_GIRL_JETPACK_SFX_FUEL_LIMIT) {
            s32 fuel_thresh = 0;
            s32 sfx_slot;
            for (sfx_slot = 0; sfx_slot < JFG_GIRL_JETPACK_SFX_SLOTS; sfx_slot++) {
                if ((fuel_thresh >= ctrl->hover_fuel_58C) && (fuel_thresh < prev_fuel)) {
                    amSndPlay((s32)(u16)(sfx_slot + JFG_GIRL_JETPACK_SFX_BASE), NULL);
                    break;
                }
                fuel_thresh += JFG_GIRL_JETPACK_SFX_STEP;
            }
        }

        if ((mode_keys->shoot_mask_00 & (u32)controlKeys) != 0U) {
            ctrl->fire_hold_timer_1F4 = JFG_GIRL_FIRE_HOLD_FRAMES;
        }
    } else if ((ctrl->char_slot == JFG_GIRL_CHAR_JETPACK_VELA) &&
               (ctrl->hover_disabled_189 == 0) &&
               (ctrl->jump_boost_ready_58E != 0) &&
               (ctrl->hover_fuel_58C > 0) &&
               (((mode_keys->jump_mask_0C | mode_keys->action_mask_10) & (u32)controlKeys) != 0U)) {
        girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_JETPACK_START, 0.0f);
        ctrl->hover_locked_14B = 0;
        ctrl->hover_active_14A = 1;
        ctrl->hover_yaw_128 = ctrl->aim_yaw_11C;
    } else if (ctrl->hover_locked_14B == 0) {
        if ((obj->pos.y < (ctrl->jump_start_y_57C - JFG_GIRL_FALL_DIST_LAND)) &&
            (obj->anim_id_3B != JFG_GIRL_OBJ_ANIM_FALL)) {
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_FALL, 0.0f);
        }
    }

    controlWalkingBack(
        jfgGirlObjToWord(obj),
        ctrl_raw,
        &target_speed,
        (s32)target_yaw,
        JFG_GIRL_WALK_BACK_STOP_YAW,
        JFG_GIRL_WALK_BACK_START_YAW,
        JFG_GIRL_WALK_FWD_MAX_SPEED,
        JFG_GIRL_WALK_BACK_MAX_SPEED
    );

    if (ctrl->backward_569 == 0U) {
        target_speed = -target_speed;
    } else {
        target_yaw = (s16)((u16)target_yaw + JFG_GIRL_ANGLE_HALF_TURN);
    }

    {
        f32 speed_damp_base = 1.0f - ((ctrl->hover_thrust_594 * gMod015_girlcontrol_data_45) + gMod015_girlcontrol_data_46);
        f32 yaw_damp_base = 1.0f - ((ctrl->hover_thrust_594 * gMod015_girlcontrol_data_47) + gMod015_girlcontrol_data_48);
        f32 prev_move_speed = ctrl->move_speed_04;

        ctrl->move_speed_04 = ((1.0f - Powerf(speed_damp_base, dt_int)) * (target_speed - prev_move_speed)) + prev_move_speed;
        ctrl->aim_yaw_11C = dAngle(ctrl->aim_yaw_11C, target_yaw, 1.0f - Powerf(yaw_damp_base, dt_int));
    }

    if (ctrl->hover_active_14A != 0) {
        ctrl->hover_yaw_128 = dAngle(
            ctrl->hover_yaw_128,
            ctrl->aim_yaw_11C,
            1.0f - Powerf(gMod015_girlcontrol_data_49, dt_int)
        );
    }
}

void girlcontrol_step_10(s16 pitch_delta, s16 yaw_delta, s16 target_pitch, s16 target_yaw) {
    s16 half_pitch = (s16)(pitch_delta >> 1);

    jfgGirlEmitAimCmd5(
        JFG_GIRL_AIM_CMD_BOB_PITCH,
        half_pitch,
        JFG_GIRL_AIM_CMD_AIM_YAW,
        yaw_delta,
        JFG_GIRL_AIM_CMD_PITCH_OUT,
        half_pitch,
        JFG_GIRL_AIM_CMD_PITCH_LAG,
        (s16)(target_pitch - half_pitch),
        JFG_GIRL_AIM_CMD_YAW_LAG,
        target_yaw
    );
}

void girlcontrol_step_11(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgGirlActorObj *obj = obj_raw;
    JfgGirlCtrlState *ctrl = ctrl_raw;
    const JfgGirlControlModeKeys *mode_keys = jfgGirlGetControlModeKeys();
    s32 dt_int;
    s16 aim_yaw;
    s16 aim_pitch;
    f32 aim_blend;
    s16 cur_yaw;
    s16 cur_pitch;
    s16 bob_pitch;

    (void)target_speed;
    (void)target_yaw;

    (void)mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    ctrl->turn_timer_576 = 0;
    ctrl->apply_platform_yaw_13E = 0U;

    if (((controlKeys & JFG_GIRL_KEY_AIM) == 0) && (gMod015_girlcontrol_bss_4 == 0)) {
        ctrl->weapon_mode_568 = JFG_GIRL_MODE_CROUCH;
        ctrl->aim_exit_yaw_104 = (s16)(JFG_GIRL_AIM_EXIT_YAW_BASE - obj->rot_x);
        return;
    }

    dt_int = (s32)dt_frames;
    ctrl->side_speed_10 *= Powerf(gMod015_girlcontrol_data_50, dt_int);
    if ((gMod015_girlcontrol_data_51 < ctrl->side_speed_10) && (ctrl->side_speed_10 < gMod015_girlcontrol_data_52)) {
        ctrl->side_speed_10 = 0.0f;
    }

    ctrl->move_speed_04 *= Powerf(gMod015_girlcontrol_data_53, dt_int);
    if ((gMod015_girlcontrol_data_54 < ctrl->move_speed_04) && (ctrl->move_speed_04 < gMod015_girlcontrol_data_55)) {
        ctrl->move_speed_04 = 0.0f;
    }

    if (gMod015_girlcontrol_bss_4 == 0) {
        if (controlGetManualAim(
                jfgGirlObjToWord(obj),
                ctrl_raw,
                JFG_GIRL_AIM_FOV_STEP,
                JFG_GIRL_AIM_FOV_STEP,
                JFG_GIRL_AIM_YAW_MIN,
                JFG_GIRL_AIM_YAW_MAX,
                &aim_yaw,
                &aim_pitch,
                dt_frames
            ) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->zoom_1EC);
        }
    } else {
        aim_yaw = ctrl->aim_yaw_lag_1DC;
        aim_pitch = (s16)(ctrl->aim_pitch_lag_1DE - ctrl->aim_pitch_bias_1E2);
    }

    aim_blend = 1.0f - Powerf(gMod015_girlcontrol_data_56, dt_int);
    if (ctrl->aim_pitch_bias_1E2 < JFG_GIRL_AIM_PITCH_BIAS_MIN) {
        ctrl->aim_pitch_bias_1E2 = JFG_GIRL_AIM_PITCH_BIAS_MIN;
    }
    if (ctrl->aim_pitch_bias_1E2 > JFG_GIRL_AIM_PITCH_BIAS_MAX) {
        ctrl->aim_pitch_bias_1E2 = JFG_GIRL_AIM_PITCH_BIAS_MAX;
    }

    ctrl->aim_pitch_smoothed_1E0 = dAngle(ctrl->aim_pitch_smoothed_1E0, aim_pitch, aim_blend);
    aim_pitch = (s16)(aim_pitch + ctrl->aim_pitch_bias_1E2);
    ctrl->aim_yaw_lag_1DC = dAngle(ctrl->aim_yaw_lag_1DC, aim_yaw, aim_blend);
    ctrl->aim_pitch_lag_1DE = dAngle(ctrl->aim_pitch_lag_1DE, aim_pitch, aim_blend);
    ctrl->aim_yaw_cur_1CE = dAngle(ctrl->aim_yaw_cur_1CE, aim_yaw, aim_blend);
    ctrl->aim_pitch_cur_1D0 = dAngle(ctrl->aim_pitch_cur_1D0, aim_pitch, aim_blend);

    cur_yaw = ctrl->aim_yaw_cur_1CE;
    ctrl->aim_world_yaw_1C6 = (s16)(cur_yaw + obj->rot_x);
    ctrl->aim_world_yaw_prev_1CA = ctrl->aim_world_yaw_1C6;
    ctrl->aim_world_pitch_1C8 = (s16)(ctrl->aim_pitch_cur_1D0 + obj->rot_y);
    ctrl->aim_world_pitch_prev_1CC = ctrl->aim_world_pitch_1C8;

    bob_pitch = 0;
    cur_pitch = ctrl->aim_pitch_cur_1D0;
    if (ctrl->bob_phase_1F6 != 0) {
        s32 bob_angle = (s16)(ctrl->bob_phase_1F6 << 12);
        bob_pitch = (s16)((mathSin((u32)bob_angle) * (s32)ctrl->bob_amp_1F7) >> 9);
    }

    jfgGirlEmitAimCmd5(
        JFG_GIRL_AIM_CMD_PITCH_OUT,
        (s16)(cur_pitch + bob_pitch),
        JFG_GIRL_AIM_CMD_YAW_OUT,
        cur_yaw,
        JFG_GIRL_AIM_CMD_BOB_PITCH,
        bob_pitch,
        JFG_GIRL_AIM_CMD_PITCH_LAG,
        (s16)(ctrl->aim_pitch_lag_1DE - cur_pitch),
        JFG_GIRL_AIM_CMD_YAW_LAG,
        (s16)(ctrl->aim_yaw_lag_1DC - cur_yaw)
    );

    if (((frontGetTargetControl((s32)ctrl->player_id) != 0U) &&
         (((mode_keys->target_lock_b_20 | mode_keys->target_lock_a_1C) & (u32)controlKeys) != 0U)) ||
        ((mode_keys->jump_mask_0C & (u32)controlDkeys) != 0U)) {
        ctrl->weapon_mode_568 = JFG_GIRL_MODE_AIM;
        girlcontrol_step_16(obj_raw, ctrl_raw, (s32)girlcontrol_step_15(ctrl_raw), 0.0f);
    }
}
