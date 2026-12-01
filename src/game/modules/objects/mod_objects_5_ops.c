/* Juno aiming, lean tilting, strafing, and animation/rig transitions (mod_objects_5_ops). */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b27.h"

void boycontrol_step_12(
    s32 *obj_raw,
    s32 *ctrl_raw,
    s32 unused_arg2,
    s32 unused_arg3,
    f32 dt
) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    JfgBoyB27CharState *char_state = jfgBoyB27AsCharState(
        mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot)
    );
    const JfgBoyB27ModeKeyTable *mode_keys = jfgBoyB27GetModeKeys();
    s32 frames = (s32)dt;
    s16 target_yaw = 0;
    s16 target_pitch = 0;
    s16 reticle_yaw = 0;
    f32 aim_blend = 0.0f;

    (void)unused_arg2;
    (void)unused_arg3;

    ctrl->turn_anim_state = 0;
    ctrl->half_turn_active = 0;

    if (((u32)controlKeys & JFG_BOY_B27_KEY_AIM_HOLD) == 0U && gMod016_boycontrol_bss_4 == 0) {
        ctrl->move_state = JFG_BOY_B27_STATE_IDLE;
        ctrl->aim_exit_yaw_104 = (s16)(JFG_BOY_B27_YAW_HALF_TURN - obj->rot_x);
        return;
    }

    if (frontGetTargetControl((s32)ctrl->player_id) != 0U &&
        char_state->current_weapon != JFG_BOY_B27_WEAPON_SNIPER &&
        ((mode_keys->zoom_in_key | mode_keys->zoom_out_key) & (u32)controlKeys) != 0U) {
        if ((mode_keys->zoom_in_key & (u32)controlKeys) != 0U) {
            f32 min_speed = -(JFG_BOY_B27_JOY_MAX_MAG * gMod016_boycontrol_bss_7);

            ctrl->forward_vel -= gMod016_boycontrol_data_54 * dt;
            if (ctrl->forward_vel < min_speed) {
                ctrl->forward_vel = min_speed;
            }
        } else {
            ctrl->forward_vel += gMod016_boycontrol_data_55 * dt;
            if (ctrl->forward_vel > JFG_BOY_B27_AIM_MOVE_MAX) {
                ctrl->forward_vel = JFG_BOY_B27_AIM_MOVE_MAX;
            }
        }
    } else {
        ctrl->forward_vel *= Powerf(gMod016_boycontrol_data_56, frames);
        if (ctrl->forward_vel > gMod016_boycontrol_data_57 &&
            ctrl->forward_vel < gMod016_boycontrol_data_58) {
            ctrl->forward_vel = 0.0f;
        }
    }

    boycontrol_step_14(obj_raw, ctrl_raw, 0, dt);

    if (gMod016_boycontrol_bss_4 == 0) {
        if (jfgBoyB27GetManualAim(
                obj,
                ctrl,
                JFG_BOY_B27_AIM_FOV_STEP,
                JFG_BOY_B27_AIM_FOV_STEP,
                JFG_BOY_B27_AIM_V_MIN,
                JFG_BOY_B27_AIM_V_MAX,
                &target_yaw,
                &target_pitch,
                dt
            ) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->zoom_1EC);
        }
    } else {
        target_yaw = ctrl->aim_yaw_lag_1DC;
        target_pitch = (s16)(ctrl->aim_pitch_lag_1DE - ctrl->aim_pitch_bias_1E2);
    }

    aim_blend = 1.0f - Powerf(gMod016_boycontrol_data_59, frames);
    ctrl->aim_pitch_smoothed_1E0 = dAngle(ctrl->aim_pitch_smoothed_1E0, target_pitch, aim_blend);
    target_pitch = (s16)(target_pitch + ctrl->aim_pitch_bias_1E2);
    ctrl->aim_yaw_lag_1DC = dAngle(ctrl->aim_yaw_lag_1DC, target_yaw, aim_blend);
    ctrl->aim_pitch_lag_1DE = dAngle(ctrl->aim_pitch_lag_1DE, target_pitch, aim_blend);
    ctrl->aim_yaw_cur_1CE = dAngle(ctrl->aim_yaw_cur_1CE, target_yaw, aim_blend);
    ctrl->aim_pitch_cur_1D0 = dAngle(ctrl->aim_pitch_cur_1D0, target_pitch, aim_blend);

    reticle_yaw = ctrl->aim_yaw_cur_1CE;
    ctrl->aim_world_yaw_1C6 = (s16)(reticle_yaw + obj->rot_x);
    ctrl->aim_world_yaw_prev_1CA = ctrl->aim_world_yaw_1C6;
    ctrl->aim_world_pitch_1C8 = (s16)(ctrl->aim_pitch_cur_1D0 + obj->rot_y);
    ctrl->aim_world_pitch_prev_1CC = ctrl->aim_world_pitch_1C8;

    target_yaw = reticle_yaw;
    target_pitch = ctrl->aim_pitch_cur_1D0;
    if (ctrl->recoil_timer_1F6 != 0) {
        s16 osc_angle = (s16)((u16)(u8)ctrl->recoil_timer_1F6 << 12);

        target_pitch = (s16)(target_pitch + (((s32)ctrl->recoil_amp_1F7 * mathSin((u32)(s32)osc_angle)) >> 8));
    }

    boycontrol_step_8(target_pitch, target_yaw, ctrl->aim_pitch_lag_1DE, ctrl->aim_yaw_lag_1DC);
}

void boycontrol_step_13(s32 unused_obj, OpaquePtr ctrl_raw, s32 frames) {
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    f32 strafe = ctrl->side_vel;
    f32 abs_forward = ctrl->forward_vel;
    f32 abs_strafe = strafe;
    s32 target_angle = 0;
    s16 *tilt_cursor;

    (void)unused_obj;

    if (abs_forward < 0.0f) {
        abs_forward = -abs_forward;
    }
    if (abs_strafe < 0.0f) {
        abs_strafe = -abs_strafe;
    }
    if (abs_strafe < abs_forward) {
        target_angle = -Arctanf(strafe, abs_forward);
    }

    if (frames > 0) {
        s32 step;

        for (step = 0; step < frames; step++) {
            ctrl->tilt_angle_580 += mathDiffAngle(ctrl->tilt_angle_580, target_angle) >> 4;
        }
    }

    tilt_cursor = jfgBoyB27GetTiltCursor();
    tilt_cursor[0] = JFG_BOY_B27_TILT_CMD_LEAN;
    tilt_cursor[1] = (s16)ctrl->tilt_angle_580;
    jfgBoyB27SetTiltCursor(tilt_cursor + 2);
}

void boycontrol_step_14(s32 *obj_raw, s32 *ctrl_raw, s32 mode, f32 dt) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    const s32 *curve_table = NULL;
    f32 anim_rate = 0.0f;

    ctrl->strafe_active_56C = 0U;

    if (ctrl->strafe_dir_584 >= JFG_BOY_B27_STRAFE_FAST_LEFT &&
        ctrl->strafe_dir_584 <= JFG_BOY_B27_STRAFE_AIM_RIGHT &&
        obj->anim_frame == JFG_BOY_B27_ANIM_END_PHASE) {
        ctrl->strafe_dir_584 = JFG_BOY_B27_STRAFE_NONE;
        ctrl->side_vel = 0.0f;
    }

    if (ctrl->strafe_dir_584 == JFG_BOY_B27_STRAFE_NONE) {
        const JfgBoyB27ModeKeyTable *mode_keys = jfgBoyB27GetModeKeys();

        if (mode == 2) {
            if ((mode_keys->strafe_left_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = JFG_BOY_B27_STRAFE_AIM_LEFT;
                boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_STRAFE_L_AIM, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            } else if ((mode_keys->strafe_right_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = JFG_BOY_B27_STRAFE_AIM_RIGHT;
                boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_STRAFE_R_AIM, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            }
        } else if (mode == 1) {
            if ((mode_keys->strafe_left_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = JFG_BOY_B27_STRAFE_FAST_LEFT;
                boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_STRAFE_L_FAST, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            } else if ((mode_keys->strafe_right_key & (u32)controlKeys) != 0U) {
                ctrl->strafe_dir_584 = JFG_BOY_B27_STRAFE_FAST_RIGHT;
                boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_STRAFE_R_FAST, 0.0f);
                obj->anim_frame = 0.0f;
                ctrl->strafe_active_56C = 1U;
            }
        } else {
            s32 anim_id = JFG_BOY_B27_ANIM_IDLE;

            if ((mode_keys->strafe_left_key & (u32)controlKeys) != 0U) {
                ctrl->side_vel -= gMod016_boycontrol_data_60 * dt;
                if (ctrl->side_vel < -JFG_BOY_B27_STRAFE_MAX) {
                    ctrl->side_vel = -JFG_BOY_B27_STRAFE_MAX;
                }
                anim_id = JFG_BOY_B27_ANIM_STRAFE_LEFT;
                ctrl->strafe_active_56C = 1U;
            } else if ((mode_keys->strafe_right_key & (u32)controlKeys) != 0U) {
                ctrl->side_vel += gMod016_boycontrol_data_61 * dt;
                if (ctrl->side_vel > JFG_BOY_B27_STRAFE_MAX) {
                    ctrl->side_vel = JFG_BOY_B27_STRAFE_MAX;
                }
                anim_id = JFG_BOY_B27_ANIM_STRAFE_RIGHT;
                ctrl->strafe_active_56C = 1U;
            }

            if (ctrl->strafe_active_56C != 0U) {
                f32 abs_strafe = (ctrl->side_vel < 0.0f) ? -ctrl->side_vel : ctrl->side_vel;
                f32 abs_forward = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;

                if (abs_forward < abs_strafe) {
                    boycontrol_step_16(obj_raw, ctrl_raw, anim_id, obj->anim_frame);
                }
            }
        }
    }

    switch (ctrl->strafe_dir_584) {
    case JFG_BOY_B27_STRAFE_AIM_LEFT:
        if (obj->anim_id == JFG_BOY_B27_ANIM_STRAFE_L_AIM) {
            curve_table = &gMod016_boycontrol_data_6;
            anim_rate = gMod016_boycontrol_data_62;
        }
        break;
    case JFG_BOY_B27_STRAFE_AIM_RIGHT:
        if (obj->anim_id == JFG_BOY_B27_ANIM_STRAFE_R_AIM) {
            curve_table = &gMod016_boycontrol_data_6;
            anim_rate = gMod016_boycontrol_data_63;
        }
        break;
    case JFG_BOY_B27_STRAFE_FAST_LEFT:
        if (obj->anim_id == JFG_BOY_B27_ANIM_STRAFE_L_FAST) {
            curve_table = &gMod016_boycontrol_data_7;
            anim_rate = gMod016_boycontrol_data_64;
        }
        break;
    case JFG_BOY_B27_STRAFE_FAST_RIGHT:
        if (obj->anim_id == JFG_BOY_B27_ANIM_STRAFE_R_FAST) {
            curve_table = &gMod016_boycontrol_data_7;
            anim_rate = gMod016_boycontrol_data_65;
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
        if (t1 > JFG_BOY_B27_ANIM_END_PHASE) {
            t1 = JFG_BOY_B27_ANIM_END_PHASE;
        }

        ctrl->side_vel = jfgBoyB27MakeStrafeVel(t0, t1, curve_table, dt);
        if (ctrl->strafe_dir_584 == JFG_BOY_B27_STRAFE_AIM_LEFT ||
            ctrl->strafe_dir_584 == JFG_BOY_B27_STRAFE_FAST_LEFT) {
            ctrl->side_vel = -ctrl->side_vel;
        }
        ctrl->strafe_active_56C = 1U;
    }

    if (ctrl->strafe_active_56C == 0U) {
        ctrl->strafe_dir_584 = JFG_BOY_B27_STRAFE_NONE;
        ctrl->side_vel *= Powerf(gMod016_boycontrol_data_66, (s32)dt);
        if (ctrl->side_vel > gMod016_boycontrol_data_67 &&
            ctrl->side_vel < gMod016_boycontrol_data_68) {
            ctrl->side_vel = 0.0f;
        }
    }
}

s32 boycontrol_step_15(s32 *ctrl_raw) {
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    f32 abs_forward = ctrl->forward_vel;
    f32 strafe = ctrl->side_vel;
    f32 abs_strafe = strafe;
    f32 max_speed;

    if (abs_forward < 0.0f) {
        abs_forward = -abs_forward;
    }
    if (abs_strafe < 0.0f) {
        abs_strafe = -abs_strafe;
    }
    max_speed = (abs_forward < abs_strafe) ? abs_strafe : abs_forward;

    if (max_speed < gMod016_boycontrol_data_69) {
        if (ctrl->fade_block_1FA != 0U) {
            return JFG_BOY_B27_ANIM_FIDGET_MIN;
        }
        if ((ctrl->fade_block_1F9 != 0U) || (ctrl->aim_timer_1F4 != 0) || (ctrl->lock_flag_198 != 0U)) {
            return JFG_BOY_B27_ANIM_FIDGET_LOCK;
        }
        return mathRnd(JFG_BOY_B27_ANIM_FIDGET_MIN, JFG_BOY_B27_ANIM_FIDGET_MAX);
    }

    if (abs_forward < abs_strafe) {
        return (strafe < 0.0f) ? JFG_BOY_B27_ANIM_STRAFE_LEFT : JFG_BOY_B27_ANIM_STRAFE_RIGHT;
    }

    if (ctrl->walking_back != 0U) {
        return JFG_BOY_B27_ANIM_WALK_BACK;
    }
    if (max_speed > JFG_BOY_B27_RUN_SPEED_THRESH) {
        return JFG_BOY_B27_ANIM_RUN;
    }
    if (max_speed > JFG_BOY_B27_WALK_SPEED_THRESH) {
        return JFG_BOY_B27_ANIM_WALK;
    }
    return JFG_BOY_B27_ANIM_IDLE;
}

void boycontrol_step_16(s32 *obj_raw, s32 *ctrl_raw, s32 anim_state, f32 anim_progress) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    const JfgBoyB27AnimEntry *anim_table = jfgBoyB27GetAnimTable();
    u8 target_anim;
    u8 rig_idx;

    if (ctrl->held_obj != NULL) {
        target_anim = anim_table[anim_state].heavy_anim;
        rig_idx = anim_table[target_anim].default_rig;
    } else if ((ctrl->aim_timer_1F4 != 0) && (controlPlayerGunWeight(ctrl_raw) != 0)) {
        target_anim = anim_table[anim_state].lock_heavy_anim;
        rig_idx = anim_table[target_anim].lock_heavy_rig;
    } else if (controlPlayerGunWeight(ctrl_raw) != 0) {
        target_anim = anim_table[anim_state].heavy_anim;
        rig_idx = anim_table[target_anim].default_rig;
    } else {
        target_anim = anim_table[anim_state].light_anim;
        rig_idx = anim_table[target_anim].default_rig;
    }

    if ((s32)target_anim != (s32)obj->anim_id) {
        objAnimSetMove(obj_raw, (s8)target_anim, anim_progress);
        gMod016_boycontrol_bss_6 += 1;
    }

    jfgBoyB27SetTransition(obj, ctrl, (s32)rig_idx);
}
