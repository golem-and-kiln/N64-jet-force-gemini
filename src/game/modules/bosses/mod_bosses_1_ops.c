/* Boy boss (Floyd/Juno-scale) movement, manual aiming, animation, and floor collision helpers. */

#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b01.h"

void boybosscontrol_step_1(s16 *obj_raw, s16 *ctrl_raw, s8 dt_raw) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = jfgBossCtrlFromS16(ctrl_raw);
    JfgBossCharObj *char_obj = mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    f32 dt = jfgBossDtFromS8(dt_raw);
    s32 dt_int = (s32)dt;
    s32 prev_aim_yaw;
    s32 cur_yaw;
    s16 target_aim_yaw = 0;
    s16 target_aim_pitch = 0;
    f32 aim_blend;
    s16 head_yaw;
    s16 head_pitch;

    ctrl->turn_timer_576 = 0;
    ctrl->turn_mode_13E = 0U;

    if ((char_obj->state_70 != JFG_BOSS_CHAR_STATE_JUMP_LOCK) &&
        ((*jfgBossKeysPtr(controlModeKeys) & controlDkeys) != 0)) {
        ctrl->weapon_mode_568 = JFG_BOSS_MODE_AIRBORNE;
        ctrl->jump_start_y_57C = obj->pos.y;
        obj->vel_y += JFG_BOSS_JUMP_VEL_Y;
        boybosscontrol_step_6(obj_raw, ctrl_raw, JFG_BOY_ANIM_GROUP_JUMP_LAUNCH, NULL);
        charSpeak(obj, 0U);
    } else if ((controlKeys & JFG_BOSS_KEY_STRAFE_LEFT) != 0) {
        ctrl->side_speed_10 -= gMod050_boybosscontrol_data_4 * dt;
        if (ctrl->side_speed_10 < -JFG_BOSS_SIDE_SPEED_MAX) {
            ctrl->side_speed_10 = -JFG_BOSS_SIDE_SPEED_MAX;
        }
    } else if ((controlKeys & JFG_BOSS_KEY_STRAFE_RIGHT) != 0) {
        ctrl->side_speed_10 += gMod050_boybosscontrol_data_5 * dt;
        if (ctrl->side_speed_10 > JFG_BOSS_SIDE_SPEED_MAX) {
            ctrl->side_speed_10 = JFG_BOSS_SIDE_SPEED_MAX;
        }
    } else {
        ctrl->side_speed_10 *= Powerf(jfgBoyBossSideDamping(), dt_int);
        if ((gMod050_boybosscontrol_data_6 < ctrl->side_speed_10) &&
            (ctrl->side_speed_10 < gMod050_boybosscontrol_data_7)) {
            ctrl->side_speed_10 = 0.0f;
        }
    }

    prev_aim_yaw = (s32)(u16)ctrl->aim_yaw_11C;
    ctrl->aim_yaw_11C = obj->rot_x;

    if (gMod050_boybosscontrol_bss_2 == 0) {
        if (controlGetManualAim(
                jfgBossObjToS32(obj),
                ctrl_raw,
                JFG_BOSS_AIM_FOV_STEP,
                JFG_BOSS_AIM_FOV_STEP,
                JFG_BOSS_AIM_PITCH_MIN,
                JFG_BOSS_AIM_PITCH_MAX,
                &target_aim_yaw,
                &target_aim_pitch,
                dt
            ) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->zoom_1EC);
        }
    } else {
        target_aim_yaw = ctrl->aim_yaw_lag_1DC;
        target_aim_pitch = (s16)(ctrl->aim_pitch_lag_1DE - ctrl->aim_pitch_bias_1E2);
    }

    cur_yaw = (s32)(u16)ctrl->aim_yaw_11C;
    ctrl->aim_yaw_11C = (s16)prev_aim_yaw;

    if ((cur_yaw < prev_aim_yaw) && ((prev_aim_yaw - cur_yaw) >= JFG_BOSS_YAW_HALF_TURN)) {
        cur_yaw += JFG_BOSS_YAW_FULL_TURN;
    }
    if ((prev_aim_yaw < cur_yaw) && ((cur_yaw - prev_aim_yaw) >= JFG_BOSS_YAW_HALF_TURN)) {
        prev_aim_yaw += JFG_BOSS_YAW_FULL_TURN;
    }
    if (prev_aim_yaw < cur_yaw) {
        if ((cur_yaw - prev_aim_yaw) > JFG_BOSS_YAW_CLAMP_MAX) {
            cur_yaw = prev_aim_yaw + JFG_BOSS_YAW_CLAMP_MAX;
        }
    } else if ((prev_aim_yaw - cur_yaw) > JFG_BOSS_YAW_CLAMP_MAX) {
        cur_yaw = prev_aim_yaw - JFG_BOSS_YAW_CLAMP_MAX;
    }
    obj->rot_x = (s16)cur_yaw;

    aim_blend = 1.0f - Powerf(gMod050_boybosscontrol_data_8, dt_int);
    ctrl->aim_pitch_smoothed_1E0 = dAngle(ctrl->aim_pitch_smoothed_1E0, target_aim_pitch, aim_blend);
    target_aim_pitch = (s16)(target_aim_pitch + ctrl->aim_pitch_bias_1E2);
    ctrl->aim_yaw_lag_1DC = dAngle(ctrl->aim_yaw_lag_1DC, target_aim_yaw, aim_blend);
    ctrl->aim_pitch_lag_1DE = dAngle(ctrl->aim_pitch_lag_1DE, target_aim_pitch, aim_blend);
    ctrl->aim_yaw_cur_1CE = dAngle(ctrl->aim_yaw_cur_1CE, target_aim_yaw, aim_blend);
    ctrl->aim_pitch_cur_1D0 = dAngle(ctrl->aim_pitch_cur_1D0, target_aim_pitch, aim_blend);

    ctrl->aim_world_yaw_1C6 = (s16)(ctrl->aim_yaw_cur_1CE + obj->rot_x);
    ctrl->aim_world_yaw_prev_1CA = ctrl->aim_world_yaw_1C6;
    ctrl->aim_world_pitch_1C8 = (s16)(ctrl->aim_pitch_cur_1D0 + obj->rot_y);
    ctrl->aim_world_pitch_prev_1CC = ctrl->aim_world_pitch_1C8;

    head_yaw = ctrl->aim_yaw_cur_1CE;
    head_pitch = ctrl->aim_pitch_cur_1D0;
    if (ctrl->bob_phase_1F6 != 0) {
        s32 bob_angle = (s32)(s16)((s32)ctrl->bob_phase_1F6 << JFG_BOSS_BOB_PHASE_SHIFT);
        s32 bob_offset = (s32)((u32)(s32)ctrl->bob_amp_1F7 * (u32)mathSin((u32)bob_angle)) >> 8;
        head_pitch = (s16)(head_pitch + bob_offset);
    }

    boybosscontrol_step_4(head_pitch, head_yaw, ctrl->aim_pitch_lag_1DE, ctrl->aim_yaw_lag_1DC);
}

void boybosscontrol_step_2(s16 *obj_raw, s16 *ctrl_raw, f32 dt_frames) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = jfgBossCtrlFromS16(ctrl_raw);

    if ((obj->vel_y < 0.0f) && (obj->pos.y < ctrl->jump_start_y_57C)) {
        ctrl->side_speed_10 *= Powerf(gMod050_boybosscontrol_data_9, (s32)dt_frames);
        if ((gMod050_boybosscontrol_data_10 < ctrl->side_speed_10) &&
            (ctrl->side_speed_10 < gMod050_boybosscontrol_data_11)) {
            ctrl->side_speed_10 = 0.0f;
        }
    }
}

void boybosscontrol_step_3(s16 *obj_raw, s16 *ctrl_raw, f32 dt_frames) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = jfgBossCtrlFromS16(ctrl_raw);

    obj->hitbox->hp = 0;
    mainPauseDisable(JFG_BOSS_PAUSE_DISABLE_TICKS);
    ctrl->side_speed_10 *= Powerf(gMod050_boybosscontrol_data_12, (s32)dt_frames);
    ctrl->sink_timer_19C = 0;
    if (obj->anim_frame_28 == 1.0f) {
        controlFrozen(obj, jfgBossCtrlToBytePtr(ctrl_raw));
    }
}

void boybosscontrol_step_4(s16 aim_pitch, s16 aim_yaw, s16 lag_pitch, s16 lag_yaw) {
    s16 *cmd = jfgBoyBossCmdCursorGet();
    s16 half_pitch = (s16)(aim_pitch >> 1);

    cmd[0] = JFG_BOY_CMD_COUNT;
    cmd[1] = half_pitch;
    cmd[2] = JFG_BOY_CMD_EYE_PITCH;
    cmd[3] = aim_yaw;
    cmd[4] = JFG_BOY_CMD_AIM_YAW;
    cmd[5] = half_pitch;
    cmd[6] = JFG_BOY_CMD_LAG_PITCH;
    cmd[7] = (s16)(lag_pitch - half_pitch);
    cmd[8] = JFG_BOY_CMD_LAG_YAW;
    cmd[9] = lag_yaw;
    jfgBoyBossCmdCursorSet(cmd + JFG_BOY_CMD_SLOTS);
}

s16 *boybosscontrol_step_5(OpaquePtr ctrl_raw) {
    JfgBossCtrlState *ctrl = ctrl_raw;
    f32 side_speed = ctrl->side_speed_10;

    if (side_speed < 0.0f) {
        return jfgBossAnimIdToS16Ptr(JFG_BOY_ANIM_GROUP_STRAFE_L);
    }
    if (side_speed > 0.0f) {
        return jfgBossAnimIdToS16Ptr(JFG_BOY_ANIM_GROUP_STRAFE_R);
    }
    return jfgBossAnimIdToS16Ptr(JFG_BOY_ANIM_GROUP_IDLE);
}

void boybosscontrol_step_6(s16 *obj_raw, s16 *ctrl_raw, s32 anim_group, s16 *blend_raw) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    u8 target_anim;

    if (obj->anim_id_3B == JFG_BOSS_NO_ANIM_CHANGE) {
        return;
    }

    if (controlPlayerGunWeight(ctrl_raw) != 0) {
        target_anim = kBoyBossAnimTable[anim_group].with_gun;
    } else {
        target_anim = kBoyBossAnimTable[anim_group].no_gun;
    }

    if ((s32)target_anim != (s32)obj->anim_id_3B) {
        objAnimSetMove(obj, (s8)target_anim, jfgBossF32FromS16Ptr(blend_raw));
    }
}

void boybosscontrol_step_7(s16 *obj_raw, s16 *ctrl_raw, f32 dt_frames) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = jfgBossCtrlFromS16(ctrl_raw);
    s8 cur_anim = obj->anim_id_3B;
    f32 anim_rate = kBoyBossAnimRates[(s32)cur_anim];
    s32 next_anim_group = (s32)cur_anim;
    f32 start_frame = obj->anim_frame_28;
    f32 blend_frame = start_frame;
    f32 next_frame = (anim_rate * dt_frames) + start_frame;

    switch (cur_anim) {
        case JFG_BOY_ANIM_GROUP_IDLE_A:
        case JFG_BOY_ANIM_GROUP_IDLE:
            next_anim_group = jfgBossStep5AnimGroup(ctrl);
            if (ctrl->side_speed_10 != 0.0f) {
                blend_frame = JFG_BOSS_ANIM_BLEND_STRIDE;
            }
            break;

        case JFG_BOY_ANIM_GROUP_STRAFE_L_A:
        case JFG_BOY_ANIM_GROUP_STRAFE_L:
            anim_rate *= -ctrl->side_speed_10;
            next_anim_group = jfgBossStep5AnimGroup(ctrl);
            if (ctrl->side_speed_10 == 0.0f) {
                blend_frame = 0.0f;
            }
            break;

        case JFG_BOY_ANIM_GROUP_STRAFE_R_A:
        case JFG_BOY_ANIM_GROUP_STRAFE_R:
            anim_rate *= ctrl->side_speed_10;
            next_anim_group = jfgBossStep5AnimGroup(ctrl);
            if (ctrl->side_speed_10 == 0.0f) {
                blend_frame = 0.0f;
            }
            break;

        case JFG_BOY_ANIM_GROUP_ACTION_A:
        case JFG_BOY_ANIM_GROUP_ACTION_B:
            if (next_frame >= 1.0f) {
                next_anim_group = jfgBossStep5AnimGroup(ctrl);
                blend_frame = 0.0f;
            }
            break;

        case JFG_BOY_ANIM_GROUP_FALL:
            if (next_frame > 1.0f) {
                anim_rate = (1.0f - start_frame) / dt_frames;
            }
            break;

        case JFG_BOY_ANIM_GROUP_LAND:
            if (next_frame > 1.0f) {
                anim_rate = (1.0f - start_frame) / dt_frames;
            }
            if (ctrl->jump_wait_56B == 0) {
                next_anim_group = jfgBossStep5AnimGroup(ctrl);
                blend_frame = 0.0f;
            }
            break;

        default:
            break;
    }

    objAnimDframe(obj, anim_rate, dt_frames);
    charAnimSoundTick(obj, start_frame, anim_rate);
    boybosscontrol_step_6(obj_raw, ctrl_raw, next_anim_group, jfgBossF32ToS16Ptr(blend_frame));
}

void boybosscontrol_step_8(s16 *obj_raw, s16 *ctrl_raw, f32 dt_frames) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = jfgBossCtrlFromS16(ctrl_raw);
    f32 height_above_floor = 0.0f;

    if (jfgBossStepPhysicsAndFloor(
            obj,
            ctrl,
            dt_frames,
            gMod050_boybosscontrol_data_13,
            &height_above_floor
        ) == FALSE) {
        return;
    }

    if (height_above_floor <= 0.0f) {
        u8 weapon_mode = ctrl->weapon_mode_568;

        if ((weapon_mode == JFG_BOSS_MODE_AIRBORNE) &&
            (obj->anim_id_3B == JFG_BOY_ANIM_GROUP_FALL)) {
            ctrl->jump_wait_56B = JFG_BOSS_LAND_WAIT_TICKS;
            boybosscontrol_step_6(obj_raw, ctrl_raw, JFG_BOY_ANIM_GROUP_LAND, jfgBossF32ToS16Ptr(0.0f));
        } else if (weapon_mode != JFG_BOSS_MODE_GROUND) {
            boybosscontrol_step_6(obj_raw, ctrl_raw, jfgBossStep5AnimGroup(ctrl), NULL);
        }

        if (ctrl->weapon_mode_568 != JFG_BOSS_MODE_LOCKED) {
            ctrl->weapon_mode_568 = JFG_BOSS_MODE_GROUND;
        }
        obj->vel_y = 0.0f;
        objMoveXYZ(obj, 0.0f, -height_above_floor, 0.0f);
    } else if ((obj->anim_id_3B == JFG_BOY_ANIM_GROUP_JUMP_LAUNCH) &&
               (obj->pos.y < ctrl->jump_start_y_57C)) {
        if (height_above_floor > JFG_BOSS_FALL_MIN_CLEARANCE) {
            boybosscontrol_step_6(obj_raw, ctrl_raw, JFG_BOY_ANIM_GROUP_FALL, jfgBossF32ToS16Ptr(0.0f));
        }
    } else if (height_above_floor > JFG_BOSS_FALL_MIN_CLEARANCE) {
        u8 weapon_mode = ctrl->weapon_mode_568;

        if (weapon_mode != JFG_BOSS_MODE_AIRBORNE) {
            if (weapon_mode != JFG_BOSS_MODE_LOCKED) {
                ctrl->weapon_mode_568 = JFG_BOSS_MODE_AIRBORNE;
            }
            boybosscontrol_step_6(obj_raw, ctrl_raw, JFG_BOY_ANIM_GROUP_FALL, jfgBossF32ToS16Ptr(0.0f));
        }
    }
}
