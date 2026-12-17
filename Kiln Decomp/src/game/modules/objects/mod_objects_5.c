/* Juno airborne/fall, jetpack, manual-aim camera, and upper-body bone override steps. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b26.h"

static void boyLandFromFall(JfgBoyB26ActorObj *obj, JfgBoyB26CtrlState *ctrl) {
    const JfgBoyB26LevelHeader *level_hdr;
    const s32 *landing_flags;
    f32 fall_dist;

    ctrl->jet_active_mask = 0;
    ctrl->jet_sub_14B = 0;
    ctrl->jet_fuel_594 = 0.0f;
    ctrl->move_state = ctrl->prev_move_state;

    fall_dist = ctrl->fall_start_y - obj->pos.y;
    if (ctrl->char_slot == 1) {
        if (fall_dist > 240.0f) {
            ctrl->squash_timer_190 = (s8)0x80;
        } else if (fall_dist > 400.0f) {
            ctrl->squash_timer_190 = (s8)0xC0;
        }
    } else if (fall_dist > 400.0f) {
        ctrl->squash_timer_190 = (s8)0x80;
    }

    if (fall_dist > 120.0f) {
        jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_LAND_HEAVY, 0.0f);
        ctrl->disable_joy_timer = 0x1E;
        ctrl->move_state = (u8)JFG_BOY_B26_STATE_IDLE;
    } else if (ctrl->move_state == (u8)JFG_BOY_B26_STATE_RUN) {
        jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_RUN, 0.0f);
    } else if (ctrl->move_state == (u8)JFG_BOY_B26_STATE_WALK) {
        jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_WALK, 0.0f);
    } else {
        jfgB26BoycontrolStep16(obj, ctrl, jfgB26BoycontrolStep15(ctrl), 0.0f);
        ctrl->move_state = (u8)JFG_BOY_B26_STATE_IDLE;
    }

    charSpeak(obj, 1U);
    if (ctrl->water_depth < 1.0f) {
        level_hdr = jfgB26GetLevelHeader();
        landing_flags = jfgB26GetLandingRuntimeFlagsTable();
        obj->runtime_flags |= landing_flags[level_hdr->slide_surface_idx];
    }
}

static void boyUpdateJetHover(
    JfgBoyB26ActorObj *obj,
    JfgBoyB26CtrlState *ctrl,
    const u32 *mode_keys,
    f32 *stick_mag,
    s32 dt
) {
    ctrl->jet_hover_timer_57A = (s8)(ctrl->jet_hover_timer_57A - dt);
    if ((mode_keys[JFG_BOY_B26_KEY_JUMP] & (u32)controlKeys) != 0U) {
        ctrl->jet_charge_57B = (u8)(ctrl->jet_charge_57B + (u8)dt);
    } else {
        ctrl->jet_hover_timer_57A = 0;
    }

    if (ctrl->jet_hover_timer_57A <= 0) {
        if (obj->frozen_factor < 0.25f) {
            obj->frozen_factor = gMod016_boycontrol_data_34;
        }
        ctrl->jet_hover_timer_57A = 0;
        charSpeak(obj, 0U);

        if (ctrl->facing_dir_569 != 0U) {
            obj->vel.y += 10.0f;
        } else {
            u8 charge = ctrl->jet_charge_57B;
            f32 max_boost = 12.0f;

            if ((s32)charge >= (JFG_BOY_B26_JET_CHARGE_MAX + 1)) {
                ctrl->jet_charge_57B = (u8)JFG_BOY_B26_JET_CHARGE_MAX;
                charge = (u8)JFG_BOY_B26_JET_CHARGE_MAX;
            }
            if ((multiPlayerGame != 0U) && (ctrl->crush_state == 7)) {
                max_boost = 15.0f;
            }
            obj->vel.y += 6.0f + (((max_boost - 6.0f) * (f32)charge) / 24.0f);
        }
    }
    *stick_mag = 0.0f;
}

static void boyUpdateJetpackFlight(
    JfgBoyB26ActorObj *obj,
    JfgBoyB26CtrlState *ctrl,
    const u32 *mode_keys,
    s32 dt
) {
    f32 fall_y = ctrl->fall_start_y;
    s16 prev_fuel = ctrl->jet_fuel_58C;

    obj->frozen_factor = 0.0f;
    ctrl->fall_start_y = fall_y + ((obj->pos.y - fall_y) * (1.0f - Powerf(gMod016_boycontrol_data_35, dt)));

    if (((mode_keys[JFG_BOY_B26_KEY_JETPACK] & (u32)controlKeys) != 0U) && (prev_fuel > 0)) {
        f32 hover_blend = 1.0f - Powerf(gMod016_boycontrol_data_36, dt);
        f32 cur_fuel_scale = ctrl->jet_fuel_594;
        f32 wobble_sin;

        ctrl->jet_fuel_58C = (s16)(prev_fuel - dt);
        ctrl->jet_wobble_phase_591 = (s8)(ctrl->jet_wobble_phase_591 + (dt * 2));
        wobble_sin = Sinf((u32)((u32)(s32)ctrl->jet_wobble_phase_591 << 8));
        ctrl->jet_fuel_594 = cur_fuel_scale + ((((wobble_sin * 0.125f) + 1.0f) - cur_fuel_scale) * hover_blend);
        obj->vel.y *= Powerf(gMod016_boycontrol_data_37, dt);
        gMod016_boycontrol_bss_1 |= 1;
        gMod016_boycontrol_bss_2 |= 1;
    } else if (((mode_keys[JFG_BOY_B26_KEY_JUMP] & (u32)controlKeys) != 0U) && (prev_fuel > 0)) {
        f32 cur_fuel_scale = ctrl->jet_fuel_594;
        f32 cur_vel_y = obj->vel.y;

        ctrl->jet_fuel_58C = (s16)(prev_fuel - (dt * 2));
        ctrl->jet_fuel_594 = cur_fuel_scale + ((1.0f - cur_fuel_scale) * (1.0f - Powerf(gMod016_boycontrol_data_38, dt)));
        obj->vel.y = cur_vel_y + ((5.0f - cur_vel_y) * (1.0f - Powerf(gMod016_boycontrol_data_39, dt)));
        gMod016_boycontrol_bss_1 |= 2;
        gMod016_boycontrol_bss_2 |= 1;
    } else {
        ctrl->jet_fuel_594 *= Powerf(gMod016_boycontrol_data_40, dt);
        if (ctrl->jet_fuel_594 < gMod016_boycontrol_data_41) {
            jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_FALL, 0.0f);
            ctrl->jet_active_mask = 0;
            ctrl->jet_fuel_594 = 0.0f;
        }
    }

    if (prev_fuel != ctrl->jet_fuel_58C) {
        ctrl->jet_recharge_delay_592 = JFG_BOY_B26_JET_RECHARGE_DELAY;
    }

    if (ctrl->jet_fuel_58C < JFG_BOY_B26_JET_FUEL_SFX_LIMIT) {
        s32 step_idx;
        s32 threshold = 0;

        for (step_idx = 0; step_idx < JFG_BOY_B26_JET_SFX_STEPS; step_idx++) {
            if ((threshold >= (s32)ctrl->jet_fuel_58C) && (threshold < (s32)prev_fuel)) {
                amSndPlay((step_idx + JFG_BOY_B26_JET_SFX_BASE_ID) & 0xFFFF, NULL);
                break;
            }
            threshold += JFG_BOY_B26_JET_SFX_STEP_FUEL;
        }
    }

    if ((mode_keys[JFG_BOY_B26_KEY_FIRE] & (u32)controlKeys) != 0U) {
        ctrl->aim_timer_1F4 = 0x0F;
    }
}

void boycontrol_step_7(s32 *obj_raw, s32 *ctrl_raw, f32 stick_mag, s16 stick_yaw, f32 dt_f) {
    JfgBoyB26ActorObj *obj = jfgB26ObjFromS32Ptr(obj_raw);
    JfgBoyB26CtrlState *ctrl = jfgB26CtrlFromS32Ptr(ctrl_raw);
    const u32 *mode_keys = jfgB26GetControlModeKeys();
    s32 dt = (s32)dt_f;
    f32 cur_fwd;
    f32 fwd_blend;
    f32 turn_blend;

    ctrl->slide_flag_576 = 0;
    if ((mode_keys[JFG_BOY_B26_KEY_JUMP] & (u32)controlKeys) == 0U) {
        ctrl->fall_anim_flag = 1;
    }

    if (((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) && (ctrl->jet_hover_timer_57A == 0)) {
        boyLandFromFall(obj, ctrl);
    } else if (ctrl->jet_hover_timer_57A > 0) {
        boyUpdateJetHover(obj, ctrl, mode_keys, &stick_mag, dt);
    } else if (ctrl->jet_active_mask != 0) {
        boyUpdateJetpackFlight(obj, ctrl, mode_keys, dt);
    } else if ((obj->pos.y < (ctrl->fall_start_y - 120.0f)) && (obj->anim_id != JFG_BOY_B26_ANIM_FALL)) {
        jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_FALL, 0.0f);
    } else if ((ctrl->char_slot == 5) &&
               (ctrl->crush_state == 0) &&
               (ctrl->fall_anim_flag != 0) &&
               (ctrl->jet_fuel_58C > 0) &&
               (((mode_keys[JFG_BOY_B26_KEY_JUMP] | mode_keys[JFG_BOY_B26_KEY_JETPACK]) & (u32)controlKeys) != 0U)) {
        jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_JETPACK, 0.0f);
        ctrl->jet_active_mask = 1;
        ctrl->swim_yaw = ctrl->facing_yaw;
    }

    jfgB26ControlWalkingBack(obj, ctrl, &stick_mag, (s32)stick_yaw);
    if (ctrl->facing_dir_569 == 0U) {
        stick_mag = -stick_mag;
    } else {
        stick_yaw = (s16)((s32)stick_yaw + JFG_BOY_B26_YAW_HALF_TURN);
    }

    cur_fwd = ctrl->forward_vel;
    fwd_blend = 1.0f - Powerf(1.0f - ((ctrl->jet_fuel_594 * gMod016_boycontrol_data_42) + gMod016_boycontrol_data_43), dt);
    ctrl->forward_vel = (fwd_blend * (stick_mag - cur_fwd)) + cur_fwd;

    turn_blend = 1.0f - Powerf(1.0f - ((ctrl->jet_fuel_594 * gMod016_boycontrol_data_44) + gMod016_boycontrol_data_45), dt);
    ctrl->facing_yaw = dAngle(ctrl->facing_yaw, stick_yaw, turn_blend);

    if (ctrl->jet_active_mask != 0) {
        ctrl->swim_yaw = dAngle(ctrl->swim_yaw, ctrl->facing_yaw, 1.0f - Powerf(gMod016_boycontrol_data_46, dt));
    }
}

void boycontrol_step_8(s16 pitch_base, s16 yaw_base, s16 aim_pitch, s16 aim_yaw) {
    s16 *cursor = jfgB26GetBoneOverrideCursor();
    s32 half_pitch;

    if (pitch_base < -JFG_BOY_B26_AIM_MAX_PITCH) {
        pitch_base = -JFG_BOY_B26_AIM_MAX_PITCH;
    }
    if (aim_pitch >= (JFG_BOY_B26_AIM_MAX_PITCH + 1)) {
        aim_pitch = JFG_BOY_B26_AIM_MAX_PITCH;
    }
    if (aim_pitch < -JFG_BOY_B26_AIM_MAX_PITCH) {
        aim_pitch = -JFG_BOY_B26_AIM_MAX_PITCH;
    }

    half_pitch = (s32)((f32)pitch_base * 0.5f);
    cursor[0] = JFG_BOY_B26_BONE_SPINE_PITCH;
    cursor[1] = (s16)half_pitch;
    cursor[2] = JFG_BOY_B26_BONE_SPINE_YAW;
    cursor[3] = yaw_base;
    cursor[4] = JFG_BOY_B26_BONE_CHEST_PITCH;
    cursor[5] = (s16)((s32)pitch_base - half_pitch);
    cursor[6] = JFG_BOY_B26_BONE_HEAD_PITCH;
    cursor[7] = (s16)((s32)aim_pitch - half_pitch);
    cursor[8] = JFG_BOY_B26_BONE_HEAD_YAW;
    cursor[9] = (s16)(aim_yaw - yaw_base);
    jfgB26SetBoneOverrideCursor(cursor + 10);
}

void boycontrol_step_9(void) {
}

void boycontrol_step_10(void) {
}

void boycontrol_step_11(s32 *obj_raw, s32 *ctrl_raw, s32 unused_2, s32 unused_3, f32 dt_f) {
    JfgBoyB26ActorObj *obj = jfgB26ObjFromS32Ptr(obj_raw);
    JfgBoyB26CtrlState *ctrl = jfgB26CtrlFromS32Ptr(ctrl_raw);
    const u32 *mode_keys = jfgB26GetControlModeKeys();
    s32 dt;
    s16 aim_yaw = 0;
    s16 aim_pitch = 0;
    s16 head_yaw;
    s16 head_pitch;
    s16 recoil_pitch = 0;
    f32 aim_blend;
    s16 *cursor;

    (void)unused_2;
    (void)unused_3;

    mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    ctrl->slide_flag_576 = 0;
    ctrl->half_turn_active = 0;

    if ((((u32)controlKeys & JFG_BOY_B26_KEY_MANUAL_AIM) == 0U) && (gMod016_boycontrol_bss_4 == 0)) {
        ctrl->move_state = (u8)JFG_BOY_B26_STATE_WALK;
        ctrl->aim_exit_yaw_104 = (s16)(JFG_BOY_B26_YAW_HALF_TURN - obj->rot_x);
        return;
    }

    dt = (s32)dt_f;
    ctrl->side_vel *= Powerf(gMod016_boycontrol_data_47, dt);
    if ((gMod016_boycontrol_data_48 < ctrl->side_vel) && (ctrl->side_vel < gMod016_boycontrol_data_49)) {
        ctrl->side_vel = 0.0f;
    }

    ctrl->forward_vel *= Powerf(gMod016_boycontrol_data_50, dt);
    if ((gMod016_boycontrol_data_51 < ctrl->forward_vel) && (ctrl->forward_vel < gMod016_boycontrol_data_52)) {
        ctrl->forward_vel = 0.0f;
    }

    if (gMod016_boycontrol_bss_4 == 0) {
        if (jfgB26ControlGetManualAim(obj, ctrl, &aim_yaw, &aim_pitch, dt_f) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->cam_zoom_1EC);
        }
    } else {
        aim_yaw = ctrl->aim_yaw_1DC;
        aim_pitch = (s16)(ctrl->aim_pitch_1DE - ctrl->aim_pitch_offset_1E2);
    }

    aim_blend = 1.0f - Powerf(gMod016_boycontrol_data_53, dt);
    if (ctrl->aim_pitch_offset_1E2 < JFG_BOY_B26_AIM_OFFSET_MIN) {
        ctrl->aim_pitch_offset_1E2 = JFG_BOY_B26_AIM_OFFSET_MIN;
    }
    if (ctrl->aim_pitch_offset_1E2 >= (JFG_BOY_B26_AIM_OFFSET_MAX + 1)) {
        ctrl->aim_pitch_offset_1E2 = JFG_BOY_B26_AIM_OFFSET_MAX;
    }

    ctrl->aim_pitch_smooth_1E0 = dAngle(ctrl->aim_pitch_smooth_1E0, aim_pitch, aim_blend);
    aim_pitch = (s16)(aim_pitch + ctrl->aim_pitch_offset_1E2);
    ctrl->aim_yaw_1DC = dAngle(ctrl->aim_yaw_1DC, aim_yaw, aim_blend);
    ctrl->aim_pitch_1DE = dAngle(ctrl->aim_pitch_1DE, aim_pitch, aim_blend);
    ctrl->head_yaw_1CE = dAngle(ctrl->head_yaw_1CE, aim_yaw, aim_blend);
    ctrl->head_pitch_1D0 = dAngle(ctrl->head_pitch_1D0, aim_pitch, aim_blend);

    head_yaw = ctrl->head_yaw_1CE;
    head_pitch = ctrl->head_pitch_1D0;
    ctrl->aim_world_yaw_1C6 = (s16)(head_yaw + obj->rot_x);
    ctrl->aim_world_yaw_prev_1CA = ctrl->aim_world_yaw_1C6;
    ctrl->aim_world_pitch_1C8 = (s16)(head_pitch + obj->rot_y);
    ctrl->aim_world_pitch_prev_1CC = ctrl->aim_world_pitch_1C8;

    if (ctrl->recoil_timer_1F6 != 0) {
        s16 phase = (s16)((u32)(s32)ctrl->recoil_timer_1F6 << 0xC);
        recoil_pitch = (s16)((mathSin((u32)(s32)phase) * (s32)ctrl->recoil_amp_1F7) >> 9);
    }

    cursor = jfgB26GetBoneOverrideCursor();
    cursor[0] = JFG_BOY_B26_BONE_SPINE_PITCH;
    cursor[1] = (s16)(head_pitch + recoil_pitch);
    cursor[2] = JFG_BOY_B26_BONE_SPINE_YAW;
    cursor[3] = head_yaw;
    cursor[4] = JFG_BOY_B26_BONE_CHEST_PITCH;
    cursor[5] = recoil_pitch;
    cursor[6] = JFG_BOY_B26_BONE_HEAD_PITCH;
    cursor[7] = (s16)(ctrl->aim_pitch_1DE - head_pitch);
    cursor[8] = JFG_BOY_B26_BONE_HEAD_YAW;
    cursor[9] = (s16)(ctrl->aim_yaw_1DC - head_yaw);
    jfgB26SetBoneOverrideCursor(cursor + 10);

    if (ctrl->water_depth > 30.0f) {
        ctrl->aim_water_timer_5CA = (s16)(ctrl->aim_water_timer_5CA + dt);
    } else {
        ctrl->aim_water_timer_5CA = 0;
    }

    if (((frontGetTargetControl((s32)ctrl->player_id) != 0U) &&
         (((mode_keys[JFG_BOY_B26_KEY_ZOOM_OUT] | mode_keys[JFG_BOY_B26_KEY_ZOOM_IN]) & (u32)controlKeys) != 0U)) ||
        ((mode_keys[JFG_BOY_B26_KEY_JUMP] & (u32)controlDkeys) != 0U) ||
        (ctrl->aim_water_timer_5CA >= JFG_BOY_B26_AIM_WATER_TIMEOUT)) {
        ctrl->move_state = (u8)JFG_BOY_B26_STATE_JETPACK;
        jfgB26BoycontrolStep16(obj, ctrl, jfgB26BoycontrolStep15(ctrl), 0.0f);
    }
}
