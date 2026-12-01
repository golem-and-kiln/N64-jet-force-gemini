/* Juno physics integration, head/aim bone interpolation, swimming control, and death state. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b26.h"

static f32 boyEvalCurveTable(const f32 *table, f32 speed) {
    s32 idx = (s32)speed;
    return table[idx] + ((table[idx + 1] - table[idx]) * (speed - (f32)idx));
}

void boycontrol_step_18(f32 obj_bits_f, OpaquePtr ctrl_raw, f32 dt_f) {
    JfgBoyB26ActorObj *obj = jfgB26ObjFromF32Bits(obj_bits_f);
    JfgBoyB26CtrlState *ctrl = ctrl_raw;
    u8 mode = ctrl->move_state;
    s16 move_yaw;
    s16 strafe_yaw;
    f32 sin_move_yaw;
    f32 cos_move_yaw;
    f32 target_vx;
    f32 target_vz;
    f32 inv_dt;
    f32 actual_vx;
    f32 actual_vz;
    s32 ground_hit;
    s16 neg_ypr[3];
    Vec3f local_vel;

    obj->vel.y -= (1.0f - ctrl->jet_fuel_594) * (controlchr_gravity * dt_f);
    ctrl->prev_vel_y = obj->vel.y;

    if ((mode != (u8)JFG_BOY_B26_STATE_RUN) && (mode != (u8)JFG_BOY_B26_STATE_DEAD)) {
        f32 dir_z = ctrl->dir_z;
        f32 slope_drag = 0.0f;

        if (dir_z < 0.0f) {
            f32 slope_term = -dir_z - gMod016_boycontrol_data_84;

            if (slope_term < 0.0f) {
                slope_term = 0.0f;
            }
            if (gMod016_boycontrol_data_85 < slope_term) {
                slope_term = gMod016_boycontrol_data_85;
            }
            slope_drag = slope_term * 35.0f;
        }
        ctrl->forward_vel += controlchr_gravity * (dir_z / (4.0f - slope_drag)) * dt_f;
    }

    ctrl->side_speed_08 = 0.0f;
    obj->rot_x = ctrl->facing_yaw;

    mode = ctrl->move_state;
    if ((mode == (u8)JFG_BOY_B26_STATE_SWIM) ||
        ((mode == (u8)JFG_BOY_B26_STATE_FALL) && (ctrl->jet_active_mask != 0))) {
        move_yaw = ctrl->swim_yaw;
    } else {
        move_yaw = ctrl->facing_yaw;
    }
    if (ctrl->half_turn_active != 0) {
        move_yaw = ctrl->half_turn_yaw;
    }

    sin_move_yaw = Sinf((u32)(s32)move_yaw);
    cos_move_yaw = Cosf((s32)move_yaw);
    if (ctrl->move_state != (u8)JFG_BOY_B26_STATE_LEDGE) {
        obj->vel.x = ctrl->forward_vel * sin_move_yaw;
        obj->vel.z = ctrl->forward_vel * cos_move_yaw;
    }

    strafe_yaw = (ctrl->half_turn_active != 0) ? ctrl->half_turn_yaw : ctrl->facing_yaw;
    obj->vel.x += ctrl->side_vel * Cosf((s32)strafe_yaw);
    target_vx = obj->vel.x;
    obj->vel.z -= ctrl->side_vel * Sinf((u32)(s32)strafe_yaw);
    target_vz = obj->vel.z;

    if (ctrl->push_timer_149 != 0) {
        target_vx += ctrl->push_vel_x;
        target_vz += ctrl->push_vel_z;
    }

    if (disablejoy == 1) {
        f32 damp = gMod016_boycontrol_data_86;
        f32 fwd = ctrl->forward_vel;
        f32 side_spd = ctrl->side_speed_08;

        target_vx *= damp;
        target_vz *= damp;
        if ((fwd < -0.5f) || (fwd > 0.5f)) {
            ctrl->forward_vel = fwd * damp;
        } else {
            ctrl->forward_vel = 0.0f;
        }
        if ((side_spd < -0.5f) || (side_spd > 0.5f)) {
            ctrl->side_speed_08 = side_spd * damp;
        } else {
            ctrl->side_speed_08 = 0.0f;
        }
    }

    if (ctrl->cam_flags_10D != 0U) {
        sidekickpadMovePlayer(obj, ctrl, (s32)dt_f);
    }
    if (ctrl->lock_flag_19F != 0U) {
        transformerMovePlayer(obj, ctrl, (s32)dt_f);
    }

    objMoveXYZ(
        obj,
        (target_vx * dt_f) + ctrl->platform_offset_x,
        obj->vel.y * dt_f,
        (target_vz * dt_f) + ctrl->platform_offset_z
    );

    inv_dt = 1.0f / dt_f;
    actual_vx = (obj->pos.x - ctrl->prev_pos_x) * inv_dt;
    actual_vz = (obj->pos.z - ctrl->prev_pos_z) * inv_dt;
    ground_hit = controlGroundHits(obj, ctrl, dt_f);

    obj->vel.x = (obj->pos.x - ctrl->prev_pos_x) * inv_dt;
    obj->vel.y = (obj->pos.y - ctrl->prev_pos_y) * inv_dt;
    obj->vel.z = (obj->pos.z - ctrl->prev_pos_z) * inv_dt;

    if (((ctrl->ground_clamp_534 != 0U) && (obj->vel.y > 0.0f)) ||
        ((ctrl->platform_obj != NULL) && (ctrl->rig_active_mask != 0U))) {
        obj->vel.y = 0.0f;
    }

    neg_ypr[0] = (s16)(-((ctrl->half_turn_active != 0) ? ctrl->half_turn_yaw : ctrl->facing_yaw));
    neg_ypr[1] = (s16)(-obj->rot_y);
    neg_ypr[2] = (s16)(-obj->rot_z);
    local_vel.x = actual_vx;
    local_vel.y = 0.0f;
    local_vel.z = actual_vz;
    mathOneFloatYPR(neg_ypr, &local_vel);

    if (ctrl->push_timer_149 != 0) {
        ctrl->push_timer_149 = (s8)(ctrl->push_timer_149 - (s32)dt_f);
        if (ctrl->push_timer_149 < 0) {
            ctrl->push_timer_149 = 0;
        }
    } else {
        f32 diff_fwd = ctrl->forward_vel - local_vel.z;
        f32 diff_side = ctrl->side_speed_08 - local_vel.x;

        if (diff_fwd > 0.5f) {
            ctrl->forward_vel -= diff_fwd - 0.5f;
        }
        if (diff_fwd < -0.5f) {
            ctrl->forward_vel -= diff_fwd + 0.5f;
        }
        if (diff_side > 0.5f) {
            ctrl->side_speed_08 -= diff_side - 0.5f;
        }
        if (diff_side < -0.5f) {
            ctrl->side_speed_08 -= diff_side + 0.5f;
        }
    }

    if (ground_hit != 0) {
        if (ctrl->forward_vel < -2.0f) {
            ctrl->forward_vel = -2.0f;
        }
        if (ctrl->forward_vel > 2.0f) {
            ctrl->forward_vel = 2.0f;
        }
        if (ctrl->side_speed_08 < -2.0f) {
            ctrl->side_speed_08 = -2.0f;
        }
        if (ctrl->side_speed_08 > 2.0f) {
            ctrl->side_speed_08 = 2.0f;
        }
        if (ctrl->side_vel < -1.75f) {
            ctrl->side_vel = -1.75f;
        }
        if (ctrl->side_vel > 1.75f) {
            ctrl->side_vel = 1.75f;
        }
        ctrl->ground_hit_flag_199 = 1;
    } else {
        ctrl->ground_hit_flag_199 = 0;
    }
}

void boycontrol_step_19(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    JfgBoyB26ActorObj *obj = obj_raw;
    JfgBoyB26CtrlState *ctrl = ctrl_raw;
    u8 mode = ctrl->move_state;
    s16 target_head_pitch = 0;
    s16 target_head_yaw = 0;
    s16 target_aim_pitch = 0;
    s16 target_aim_yaw = 0;
    s32 step;

    if ((mode != (u8)JFG_BOY_B26_STATE_DEAD) && (mode != (u8)JFG_BOY_B26_STATE_RUN)) {
        target_head_pitch = (s16)(ctrl->aim_world_pitch_1C8 - obj->rot_y);
        if (target_head_pitch < -JFG_BOY_B26_AIM_MAX_PITCH) {
            target_head_pitch = -JFG_BOY_B26_AIM_MAX_PITCH;
        }
        if (target_head_pitch >= (JFG_BOY_B26_AIM_MAX_PITCH + 1)) {
            target_head_pitch = JFG_BOY_B26_AIM_MAX_PITCH;
        }

        target_head_yaw = (s16)(ctrl->aim_world_yaw_1C6 - obj->rot_x);
        if (target_head_yaw < -JFG_BOY_B26_AIM_MAX_YAW) {
            target_head_yaw = -JFG_BOY_B26_AIM_MAX_YAW;
        }
        if (target_head_yaw >= (JFG_BOY_B26_AIM_MAX_YAW + 1)) {
            target_head_yaw = JFG_BOY_B26_AIM_MAX_YAW;
        }
    }

    for (step = 0; step < dt; step++) {
        s16 cur_pitch = ctrl->head_pitch_1D0;
        s16 cur_yaw = ctrl->head_yaw_1CE;

        ctrl->head_pitch_1D0 = (s16)(cur_pitch + (((s32)target_head_pitch - (s32)cur_pitch) >> 2));
        ctrl->head_yaw_1CE = (s16)(cur_yaw + (((s32)target_head_yaw - (s32)cur_yaw) >> 2));
    }

    mode = ctrl->move_state;
    if ((mode != (u8)JFG_BOY_B26_STATE_DEAD) && (ctrl->aim_hold_timer_1F5 > 0)) {
        f32 pitch_f;
        f32 yaw_f;

        target_aim_pitch = ctrl->aim_target_pitch_1DA;
        ctrl->aim_hold_timer_1F5 = (s8)(ctrl->aim_hold_timer_1F5 - dt);
        pitch_f = (f32)target_aim_pitch;
        if (pitch_f < gMod016_boycontrol_data_87) {
            target_aim_pitch = -JFG_BOY_B26_AIM_TARGET_PITCH;
            pitch_f = (f32)(-JFG_BOY_B26_AIM_TARGET_PITCH);
        }
        if (gMod016_boycontrol_data_88 < pitch_f) {
            target_aim_pitch = JFG_BOY_B26_AIM_TARGET_PITCH;
        }

        target_aim_yaw = ctrl->aim_target_yaw_1D8;
        yaw_f = (f32)target_aim_yaw;
        if (yaw_f < gMod016_boycontrol_data_89) {
            target_aim_yaw = -JFG_BOY_B26_AIM_TARGET_YAW;
            yaw_f = (f32)(-JFG_BOY_B26_AIM_TARGET_YAW);
        }
        if (gMod016_boycontrol_data_90 < yaw_f) {
            target_aim_yaw = JFG_BOY_B26_AIM_TARGET_YAW;
        }
    }

    for (step = 0; step < dt; step++) {
        s16 cur_aim_pitch = ctrl->aim_pitch_1DE;
        s16 cur_aim_yaw = ctrl->aim_yaw_1DC;

        ctrl->aim_pitch_1DE = (s16)(cur_aim_pitch + (((s32)target_aim_pitch - (s32)cur_aim_pitch) >> 4));
        ctrl->aim_yaw_1DC = (s16)(cur_aim_yaw + (((s32)target_aim_yaw - (s32)cur_aim_yaw) >> 4));
    }

    if (ctrl->aim_timer_1F4 != 0) {
        s16 head_yaw = ctrl->head_yaw_1CE;
        s16 head_pitch = ctrl->head_pitch_1D0;

        if (ctrl->recoil_timer_1F6 != 0) {
            s16 phase = (s16)((u32)(s32)ctrl->recoil_timer_1F6 << 0xC);
            head_pitch = (s16)(head_pitch + (((s32)ctrl->recoil_amp_1F7 * mathSin((u32)(s32)phase)) >> 8));
        }
        boycontrol_step_8(head_pitch, head_yaw, ctrl->aim_pitch_1DE, ctrl->aim_yaw_1DC);
    }
}

void boycontrol_step_20(s32 *obj_raw, s32 *ctrl_raw, s32 stick_mag_bits, s16 stick_yaw, f32 dt_f) {
    JfgBoyB26ActorObj *obj = jfgB26ObjFromS32Ptr(obj_raw);
    JfgBoyB26CtrlState *ctrl = jfgB26CtrlFromS32Ptr(ctrl_raw);
    const u32 *mode_keys = jfgB26GetControlModeKeys();
    f32 stick_mag = jfgB26S32BitsToF32(stick_mag_bits);
    s32 dt;
    f32 abs_fwd;
    f32 yaw_rate;
    f32 cur_fwd;
    f32 turn_rate;
    s16 prev_facing_yaw;
    s32 target_roll;
    s32 target_pitch;
    s16 *cursor;

    ctrl->aim_flash &= (u8)JFG_BOY_B26_FLASH_MASK;
    if ((ctrl->in_water == 0U) || (ctrl->water_depth < 45.0f)) {
        ctrl->move_state = (u8)JFG_BOY_B26_STATE_FALL;
        ctrl->fall_anim_flag = 0;
        ctrl->fall_start_y = obj->pos.y;
        ctrl->jet_fuel_594 = 0.0f;
    }

    jfgB26ControlWalkingBack(obj, ctrl, &stick_mag, (s32)stick_yaw);

    dt = (s32)dt_f;
    if ((mode_keys[JFG_BOY_B26_KEY_JUMP] & (u32)controlDkeys) != 0U) {
        ctrl->jet_hover_timer_57A = 0;
        ctrl->fall_start_y = obj->pos.y;
        obj->vel.y += 12.0f;
        if (obj->vel.y > 12.0f) {
            obj->vel.y = 12.0f;
        }
        jfgB26BoycontrolStep16(obj, ctrl, JFG_BOY_B26_ANIM_SWIM_UP, 0.0f);
        charSpeak(obj, 0U);
    } else {
        obj->vel.y *= Powerf(gMod016_boycontrol_data_91, dt);
    }

    if (ctrl->facing_dir_569 == 0U) {
        stick_mag = -stick_mag;
    } else {
        stick_yaw = (s16)((s32)stick_yaw + JFG_BOY_B26_YAW_HALF_TURN);
    }

    if (ctrl->move_state == (u8)JFG_BOY_B26_STATE_SWIM) {
        f32 buoy = ctrl->water_depth * gMod016_boycontrol_data_92;

        ctrl->reset_flag_19E = 1;
        if (buoy > 1.5f) {
            buoy = 1.5f;
        }
        ctrl->jet_fuel_594 = buoy;
    }

    abs_fwd = ctrl->forward_vel;
    if (abs_fwd < 0.0f) {
        abs_fwd = -abs_fwd;
    }
    prev_facing_yaw = ctrl->facing_yaw;
    yaw_rate = boyEvalCurveTable(jfgB26GetSwimYawCurve(), abs_fwd);
    ctrl->facing_yaw = dAngle(ctrl->facing_yaw, stick_yaw, 1.0f - Powerf(1.0f - yaw_rate, dt));

    cur_fwd = ctrl->forward_vel;
    ctrl->forward_vel = ((1.0f - Powerf(gMod016_boycontrol_data_93, dt)) * (stick_mag - cur_fwd)) + cur_fwd;
    ctrl->side_vel *= Powerf(gMod016_boycontrol_data_94, dt);
    if ((gMod016_boycontrol_data_95 < ctrl->side_vel) && (ctrl->side_vel < gMod016_boycontrol_data_96)) {
        ctrl->side_vel = 0.0f;
    }

    abs_fwd = ctrl->forward_vel;
    if (abs_fwd < 0.0f) {
        abs_fwd = -abs_fwd;
    }
    turn_rate = boyEvalCurveTable(jfgB26GetSwimTurnCurve(), abs_fwd);
    ctrl->swim_yaw = dAngle(ctrl->swim_yaw, ctrl->facing_yaw, 1.0f - Powerf(1.0f - turn_rate, dt));

    cur_fwd = ctrl->forward_vel;
    abs_fwd = (cur_fwd < 0.0f) ? -cur_fwd : cur_fwd;
    target_roll = (s32)((f32)(s16)(ctrl->facing_yaw - prev_facing_yaw) * 1.5f * abs_fwd);
    if (target_roll < -JFG_BOY_B26_SWIM_ROLL_MAX) {
        target_roll = -JFG_BOY_B26_SWIM_ROLL_MAX;
    }
    if (target_roll >= (JFG_BOY_B26_SWIM_ROLL_MAX + 1)) {
        target_roll = JFG_BOY_B26_SWIM_ROLL_MAX;
    }

    target_pitch = (s32)(cur_fwd * 512.0f);
    if (target_pitch > 0) {
        target_pitch = 0;
    }
    if (target_pitch < JFG_BOY_B26_SWIM_PITCH_MIN) {
        target_pitch = JFG_BOY_B26_SWIM_PITCH_MIN;
    }

    ctrl->swim_roll_12C = dAngle(ctrl->swim_roll_12C, (s16)target_roll, 1.0f - Powerf(gMod016_boycontrol_data_97, dt));
    ctrl->swim_pitch_12A = dAngle(ctrl->swim_pitch_12A, (s16)target_pitch, 1.0f - Powerf(gMod016_boycontrol_data_98, dt));

    cursor = jfgB26GetBoneOverrideCursor();
    cursor[0] = JFG_BOY_B26_BONE_SWIM_TILT;
    cursor[1] = ctrl->swim_roll_12C;
    cursor[2] = 0;
    cursor[3] = ctrl->swim_pitch_12A;
    jfgB26SetBoneOverrideCursor(cursor + 4);
}

void boycontrol_step_21(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 unused_2, s32 unused_3, f32 dt_f) {
    JfgBoyB26ActorObj *obj = obj_raw;
    JfgBoyB26CtrlState *ctrl = ctrl_raw;
    s32 dt = (s32)dt_f;
    f32 vel_damp = Powerf(gMod016_boycontrol_data_99, dt);
    f32 stop_min = gMod016_boycontrol_data_100;

    (void)unused_2;
    (void)unused_3;

    if (numberOfPlayers == 1U) {
        mainPauseDisable(0xA);
    }

    obj->hitbox->hp = 0;

    ctrl->forward_vel *= vel_damp;
    if ((stop_min < ctrl->forward_vel) && (ctrl->forward_vel < gMod016_boycontrol_data_101)) {
        ctrl->forward_vel = 0.0f;
    }

    ctrl->side_vel *= vel_damp;
    if ((stop_min < ctrl->side_vel) && (ctrl->side_vel < gMod016_boycontrol_data_102)) {
        ctrl->side_vel = 0.0f;
    }

    ctrl->aim_flash &= (u8)JFG_BOY_B26_FLASH_MASK;
    if (ctrl->in_water == 0U) {
        ctrl->jet_fuel_594 *= vel_damp;
    } else {
        s8 bubble_timer;

        ctrl->jet_fuel_594 = 0.875f;
        obj->vel.y *= Powerf(gMod016_boycontrol_data_103, dt);
        if ((s32)ctrl->bubble_rate_18A < JFG_BOY_B26_BUBBLE_RATE_MAX) {
            ctrl->bubble_rate_18A = (u8)(ctrl->bubble_rate_18A + 1U);
        }

        bubble_timer = ctrl->bubble_timer_18B;
        if (dt >= (s32)bubble_timer) {
            JfgBoyB26ModelInst *model_inst = obj->model_insts[obj->model_lod_idx];
            s32 vtx_idx = mathRnd(0, (s32)model_inst->model_data->vertex_count - 1);
            const Vec3f *vtx = &model_inst->vertices[vtx_idx];

            if (vtx->y < ctrl->water_level) {
                JfgBoyB26BubbleSetup bubble;
                JfgBoyB26SpawnedObj *spawned;

                bubble.type_id = JFG_BOY_B26_BUBBLE_OBJ_TYPE;
                bubble.param_02 = 0x14;
                bubble.param_03 = 0;
                bubble.pos_x = (s16)(s32)vtx->x;
                bubble.pos_y = (s16)(s32)vtx->y;
                bubble.pos_z = (s16)(s32)vtx->z;
                bubble.yaw = (s16)mathRnd(-0x8000, 0x7FFF);
                bubble.scale_0C = (f32)mathRnd(0, 0x23) * gMod016_boycontrol_data_104;
                bubble.water_level_10 = ctrl->water_level;

                spawned = jfgB26ObjSetupBubble(&bubble);
                if (spawned != NULL) {
                    spawned->state_3C = 0;
                }
            }
            ctrl->bubble_timer_18B = (s8)((s32)ctrl->bubble_rate_18A >> 2);
        } else {
            ctrl->bubble_timer_18B = (s8)((s32)bubble_timer - dt);
        }
    }

    ctrl->dead_flag_19C = 0;
    if (obj->frozen_factor == 1.0f) {
        controlFrozen(obj, jfgB26CtrlAsBytes(ctrl));
    }
}
