/* Jet Force Gemini Vela aiming, leaning, strafing, and idle animation helpers (mod_objects_vela_aim). */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b21.h"

void girlcontrol_step_12(
    OpaquePtr obj_raw,
    OpaquePtr ctrl_raw,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt
) {
    JfgGirlCtrlObj *obj = obj_raw;
    Wave8ModsObjectsJfgGirlCtrlState *ctrl = ctrl_raw;
    JfgGirlCtrlCharState *char_state = mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    const JfgGirlCtrlModeKeyTable *mode_keys = jfgGirlCtrlGetModeKeys();
    s32 frames = (s32)dt;
    s16 target_yaw = 0;
    s16 target_pitch = 0;
    s16 reticle_x = 0;
    f32 aim_blend = 0.0f;

    (void)stick_mag;
    (void)stick_yaw;

    ctrl->flags_576 = 0;
    ctrl->apply_platform_yaw_13E = 0U;

    if (((u32)controlKeys & JFG_GIRL_CTRL_KEY_AIM_HOLD) == 0U && gMod015_girlcontrol_bss_4 == 0) {
        ctrl->move_state = JFG_GIRL_CTRL_STATE_GROUND;
        ctrl->aim_exit_yaw_104 = (s16)(JFG_GIRL_CTRL_YAW_HALF_TURN - obj->rot_x);
        return;
    }

    if (frontGetTargetControl((s32)ctrl->player_id) != 0U &&
        char_state->current_weapon != JFG_GIRL_CTRL_WEAPON_SNIPER &&
        ((mode_keys->zoom_in_key | mode_keys->zoom_out_key) & (u32)controlKeys) != 0U) {
        if ((mode_keys->zoom_in_key & (u32)controlKeys) != 0U) {
            f32 min_speed = -(JFG_GIRL_CTRL_JOY_MAX_MAG * gMod015_girlcontrol_bss_7);
            ctrl->move_speed_04 -= gMod015_girlcontrol_data_57 * dt;
            if (ctrl->move_speed_04 < min_speed) {
                ctrl->move_speed_04 = min_speed;
            }
        } else {
            ctrl->move_speed_04 += gMod015_girlcontrol_data_58 * dt;
            if (ctrl->move_speed_04 > JFG_GIRL_CTRL_AIM_MOVE_MAX) {
                ctrl->move_speed_04 = JFG_GIRL_CTRL_AIM_MOVE_MAX;
            }
        }
    } else {
        ctrl->move_speed_04 *= Powerf(gMod015_girlcontrol_data_59, frames);
        if (ctrl->move_speed_04 > gMod015_girlcontrol_data_60 &&
            ctrl->move_speed_04 < gMod015_girlcontrol_data_61) {
            ctrl->move_speed_04 = 0.0f;
        }
    }

    girlcontrol_step_14(obj_raw, ctrl_raw, 0, dt);

    if (gMod015_girlcontrol_bss_4 == 0) {
        if (jfgGirlCtrlGetManualAim(
                obj,
                ctrl,
                JFG_GIRL_CTRL_AIM_H_RANGE,
                JFG_GIRL_CTRL_AIM_H_RANGE,
                JFG_GIRL_CTRL_AIM_V_MIN,
                JFG_GIRL_CTRL_AIM_V_MAX,
                &target_yaw,
                &target_pitch,
                dt
            ) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->zoom_factor);
        }
    } else {
        target_yaw = ctrl->aim_yaw_1DC;
        target_pitch = (s16)(ctrl->aim_pitch_1DE - ctrl->aim_pitch_1E2);
    }

    aim_blend = 1.0f - Powerf(gMod015_girlcontrol_data_62, frames);
    ctrl->aim_reticle_y_1E0 = dAngle(ctrl->aim_reticle_y_1E0, target_pitch, aim_blend);
    target_pitch = (s16)(target_pitch + ctrl->aim_pitch_1E2);
    ctrl->aim_yaw_1DC = dAngle(ctrl->aim_yaw_1DC, target_yaw, aim_blend);
    ctrl->aim_pitch_1DE = dAngle(ctrl->aim_pitch_1DE, target_pitch, aim_blend);
    ctrl->aim_reticle_x_1CE = dAngle(ctrl->aim_reticle_x_1CE, target_yaw, aim_blend);
    ctrl->aim_reticle_1D0 = dAngle(ctrl->aim_reticle_1D0, target_pitch, aim_blend);

    reticle_x = ctrl->aim_reticle_x_1CE;
    ctrl->world_yaw_1C6 = (s16)(reticle_x + obj->rot_x);
    ctrl->world_yaw_1CA = ctrl->world_yaw_1C6;
    ctrl->world_pitch_1C8 = (s16)(ctrl->aim_reticle_1D0 + obj->rot_y);
    ctrl->world_pitch_1CC = ctrl->world_pitch_1C8;

    target_yaw = reticle_x;
    target_pitch = ctrl->aim_reticle_1D0;
    if (ctrl->osc_timer_1F6 != 0) {
        s16 osc_angle = (s16)((u16)(u8)ctrl->osc_timer_1F6 << 12);
        target_pitch = (s16)(target_pitch + (((s32)ctrl->osc_amp_1F7 * mathSin((u32)(s32)osc_angle)) >> 8));
    }

    girlcontrol_step_10(target_pitch, target_yaw, ctrl->aim_pitch_1DE, ctrl->aim_yaw_1DC);
}

void girlcontrol_step_13(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 frames) {
    Wave8ModsObjectsJfgGirlCtrlState *ctrl = ctrl_raw;
    f32 strafe = ctrl->strafe_speed;
    f32 abs_move = ctrl->move_speed_04;
    f32 abs_strafe = strafe;
    s32 target_angle = 0;
    s16 *tilt_cursor = NULL;

    (void)obj_raw;

    if (abs_move < 0.0f) {
        abs_move = -abs_move;
    }
    if (abs_strafe < 0.0f) {
        abs_strafe = -abs_strafe;
    }
    if (abs_strafe < abs_move) {
        target_angle = -Arctanf(strafe, abs_move);
    }

    if (frames > 0) {
        s32 step = 0;
        for (step = 0; step < frames; step++) {
            ctrl->tilt_angle_580 += mathDiffAngle(ctrl->tilt_angle_580, target_angle) >> 4;
        }
    }

    tilt_cursor = jfgGirlCtrlTiltCursorGet();
    tilt_cursor[0] = JFG_GIRL_CTRL_TILT_CMD_LEAN;
    tilt_cursor[1] = (s16)ctrl->tilt_angle_580;
    jfgGirlCtrlTiltCursorSet(tilt_cursor + 2);
}

void girlcontrol_step_14(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 mode, f32 dt) {
    JfgGirlCtrlObj *obj = obj_raw;
    Wave8ModsObjectsJfgGirlCtrlState *ctrl = ctrl_raw;
    const s32 *curve_table = NULL;
    f32 anim_rate = 0.0f;

    ctrl->strafe_active_56C = 0U;

    if (ctrl->strafe_dir_584 >= 1 && ctrl->strafe_dir_584 <= 4 && obj->anim_frame == 1.0f) {
        ctrl->strafe_dir_584 = 0;
        ctrl->strafe_speed = 0.0f;
    }

    if (ctrl->strafe_dir_584 == 0) {
        const JfgGirlCtrlModeKeyTable *mode_keys = jfgGirlCtrlGetModeKeys();

        if (mode == 2) {
            if ((mode_keys->strafe_left_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = 3;
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_CTRL_ACT_STRAFE_L_AIM, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            } else if ((mode_keys->strafe_right_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = 4;
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_CTRL_ACT_STRAFE_R_AIM, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            }
        } else if (mode == 1) {
            if ((mode_keys->strafe_left_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = 1;
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_CTRL_ACT_STRAFE_L_FAST, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            } else if ((mode_keys->strafe_right_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = 2;
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_CTRL_ACT_STRAFE_R_FAST, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            }
        } else {
            s32 anim_id = 0;

            if ((mode_keys->strafe_left_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_speed -= gMod015_girlcontrol_data_63 * dt;
                if (ctrl->strafe_speed < -JFG_GIRL_CTRL_STRAFE_MAX) {
                    ctrl->strafe_speed = -JFG_GIRL_CTRL_STRAFE_MAX;
                }
                anim_id = 9;
                ctrl->strafe_active_56C = 1U;
            } else if ((mode_keys->strafe_right_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_speed += gMod015_girlcontrol_data_64 * dt;
                if (ctrl->strafe_speed > JFG_GIRL_CTRL_STRAFE_MAX) {
                    ctrl->strafe_speed = JFG_GIRL_CTRL_STRAFE_MAX;
                }
                anim_id = 0x0A;
                ctrl->strafe_active_56C = 1U;
            }

            if (ctrl->strafe_active_56C != 0U) {
                f32 abs_strafe = (ctrl->strafe_speed < 0.0f) ? -ctrl->strafe_speed : ctrl->strafe_speed;
                f32 abs_move = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
                if (abs_move < abs_strafe) {
                    girlcontrol_step_16(obj_raw, ctrl_raw, anim_id, obj->anim_frame);
                }
            }
        }
    }

    switch (ctrl->strafe_dir_584) {
    case 3:
        if (obj->cur_anim_id == JFG_GIRL_CTRL_ACT_STRAFE_L_AIM) {
            curve_table = &gMod015_girlcontrol_data_6;
            anim_rate = gMod015_girlcontrol_data_65;
        }
        break;
    case 4:
        if (obj->cur_anim_id == JFG_GIRL_CTRL_ACT_STRAFE_R_AIM) {
            curve_table = &gMod015_girlcontrol_data_6;
            anim_rate = gMod015_girlcontrol_data_66;
        }
        break;
    case 1:
        if (obj->cur_anim_id == JFG_GIRL_CTRL_ACT_STRAFE_L_FAST) {
            curve_table = &gMod015_girlcontrol_data_7;
            anim_rate = gMod015_girlcontrol_data_67;
        }
        break;
    case 2:
        if (obj->cur_anim_id == JFG_GIRL_CTRL_ACT_STRAFE_R_FAST) {
            curve_table = &gMod015_girlcontrol_data_7;
            anim_rate = gMod015_girlcontrol_data_68;
        }
        break;
    default:
        break;
    }

    if (curve_table != NULL) {
        f32 t0 = obj->anim_frame;
        f32 t1 = t0 + (anim_rate * dt);

        if (t1 < 0.0f) {
            t1 = 0.0f;
        }
        if (t1 > 1.0f) {
            t1 = 1.0f;
        }

        ctrl->strafe_speed = controlMakeV(t0, t1, jfgGirlCtrlPtrToWord(curve_table), dt);
        if (ctrl->strafe_dir_584 == 3 || ctrl->strafe_dir_584 == 1) {
            ctrl->strafe_speed = -ctrl->strafe_speed;
        }
        ctrl->strafe_active_56C = 1U;
    }

    if (ctrl->strafe_active_56C == 0U) {
        ctrl->strafe_dir_584 = 0;
        ctrl->strafe_speed *= Powerf(gMod015_girlcontrol_data_69, (s32)dt);
        if (ctrl->strafe_speed > gMod015_girlcontrol_data_70 &&
            ctrl->strafe_speed < gMod015_girlcontrol_data_71) {
            ctrl->strafe_speed = 0.0f;
        }
    }
}

s16 girlcontrol_step_15(OpaquePtr ctrl_raw) {
    Wave8ModsObjectsJfgGirlCtrlState *ctrl = ctrl_raw;
    f32 abs_move = ctrl->move_speed_04;
    f32 strafe = ctrl->strafe_speed;
    f32 abs_strafe = strafe;
    f32 max_speed = 0.0f;

    if (abs_move < 0.0f) {
        abs_move = -abs_move;
    }
    if (abs_strafe < 0.0f) {
        abs_strafe = -abs_strafe;
    }
    max_speed = (abs_move < abs_strafe) ? abs_strafe : abs_move;

    if (max_speed < gMod015_girlcontrol_data_72) {
        if (ctrl->fade_block_1FA != 0U || ctrl->fade_block_1F9 != 0U || ctrl->fade_block_198 != 0U) {
            return 0x10;
        }
        return (s16)mathRnd(0x10, 0x15);
    }

    if (abs_move < abs_strafe) {
        return (strafe < 0.0f) ? 9 : 0x0A;
    }

    if (ctrl->sprint_flag_569 != 0U) {
        return 3;
    }
    if (max_speed > JFG_GIRL_CTRL_RUN_SPEED_THRESH) {
        return 2;
    }
    if (max_speed > JFG_GIRL_CTRL_WALK_SPEED_THRESH) {
        return 1;
    }
    return 0;
}
