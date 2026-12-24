/* Lupus (dog) head/aim recoil tracking and swimming state controller. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b30.h"

static f32 dogSampleSwimCurve(const f32 *curve, f32 speed) {
    f32 abs_speed = (speed < 0.0f) ? -speed : speed;
    s32 idx = (s32)abs_speed;
    f32 frac;

    if (idx >= 7) {
        idx = 6;
    }
    frac = abs_speed - (f32)idx;
    return curve[idx] + (frac * (curve[idx + 1] - curve[idx]));
}

void dogcontrol_step_18(OpaquePtr actor_obj_raw, f32 *ctrl_raw, s32 frames) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    s16 target_pitch = (s16)(ctrl->aim_world_pitch - actor_obj->rot_y);
    s16 target_yaw = (s16)(ctrl->aim_world_yaw - actor_obj->rot_x);
    s16 recoil_pitch = 0;
    s16 recoil_yaw = 0;
    s32 step;

    if (target_pitch < JFG_DOG_HEAD_PITCH_MIN) {
        target_pitch = JFG_DOG_HEAD_PITCH_MIN;
    }
    if (target_pitch > JFG_DOG_HEAD_PITCH_MAX) {
        target_pitch = JFG_DOG_HEAD_PITCH_MAX;
    }

    if (target_yaw < -JFG_DOG_HEAD_YAW_LIMIT) {
        target_yaw = -JFG_DOG_HEAD_YAW_LIMIT;
    } else if (target_yaw > JFG_DOG_HEAD_YAW_LIMIT) {
        target_yaw = JFG_DOG_HEAD_YAW_LIMIT;
    }

    for (step = 0; step < frames; step++) {
        ctrl->aim_pitch_cur = (s16)(ctrl->aim_pitch_cur + (((s32)target_pitch - (s32)ctrl->aim_pitch_cur) >> 2));
        ctrl->aim_yaw_cur = (s16)(ctrl->aim_yaw_cur + (((s32)target_yaw - (s32)ctrl->aim_yaw_cur) >> 2));
    }

    if (ctrl->recoil_decay_timer > 0) {
        recoil_pitch = ctrl->aim_delta_pitch;
        recoil_yaw = ctrl->aim_delta_yaw;
        ctrl->recoil_decay_timer = (s8)(ctrl->recoil_decay_timer - frames);
    }

    if ((f32)recoil_pitch < gMod017_dogcontrol_data_70) {
        recoil_pitch = -JFG_DOG_RECOIL_PITCH_LIMIT;
    }
    if (gMod017_dogcontrol_data_71 < (f32)recoil_pitch) {
        recoil_pitch = JFG_DOG_RECOIL_PITCH_LIMIT;
    }
    if ((f32)recoil_yaw < gMod017_dogcontrol_data_72) {
        recoil_yaw = -JFG_DOG_RECOIL_YAW_LIMIT;
    }
    if (gMod017_dogcontrol_data_73 < (f32)recoil_yaw) {
        recoil_yaw = JFG_DOG_RECOIL_YAW_LIMIT;
    }

    for (step = 0; step < frames; step++) {
        ctrl->aim_pitch_lag = (s16)(ctrl->aim_pitch_lag + (((s32)recoil_pitch - (s32)ctrl->aim_pitch_lag) >> 4));
        ctrl->aim_yaw_lag = (s16)(ctrl->aim_yaw_lag + (((s32)recoil_yaw - (s32)ctrl->aim_yaw_lag) >> 4));
    }

    if (ctrl->target_lock_flag != 0) {
        s16 head_pitch = ctrl->aim_pitch_cur;

        if (ctrl->osc_timer != 0) {
            s16 osc_angle = (s16)((u16)(u8)ctrl->osc_timer << 12);
            head_pitch = (s16)(head_pitch + (((s32)ctrl->osc_amp * mathSin((u32)(s32)osc_angle)) >> 8));
        }
        dogcontrol_step_11(ctrl->aim_pitch_lag, ctrl->aim_yaw_lag);
        jfgDogStep10(ctrl, (s16)(-actor_obj->rot_z), head_pitch, ctrl->aim_yaw_cur);
    }
}

void dogcontrol_step_19(
    f32 *actor_obj_raw,
    f32 *ctrl_raw,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt
) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = (void *)actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    const Wave8ModsObjectsJfgDogControlModeKeys *mode_keys = jfgDogGetControlModeKeys();
    f32 min_water_depth;
    f32 thrust_scale;
    f32 move_accel_rate;
    const f32 *turn_yaw_curve;
    const f32 *turn_lag_curve;
    s32 frames;
    s16 prev_yaw;
    s16 yaw_delta;
    f32 turn_rate;
    f32 lag_rate;
    f32 abs_fwd;
    s32 roll_target;
    s16 *bone_cursor;

    if (ctrl->char_slot == JFG_DOG_CHAR_ALT_FORM) {
        min_water_depth = JFG_DOG_SWIM_DEPTH_ALT;
        thrust_scale = gMod017_dogcontrol_data_74;
        move_accel_rate = gMod017_dogcontrol_data_75;
        turn_yaw_curve = jfgDogGetSwimCurve3();
        turn_lag_curve = jfgDogGetSwimCurve4();
        stick_mag *= gMod017_dogcontrol_data_76;
    } else {
        ctrl->aim_flash_flags &= JFG_DOG_AIM_FLASH_CLEAR_MASK;
        min_water_depth = JFG_DOG_SWIM_DEPTH_DEFAULT;
        thrust_scale = gMod017_dogcontrol_data_77;
        move_accel_rate = gMod017_dogcontrol_data_78;
        turn_yaw_curve = jfgDogGetSwimCurve1();
        turn_lag_curve = jfgDogGetSwimCurve2();
    }

    if ((ctrl->in_water == 0U) ||
        ((ctrl->water_depth < min_water_depth) &&
         (((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) ||
          (actor_obj->vel.y > JFG_DOG_SWIM_EXIT_VEL_Y)))) {
        ctrl->jump_charge = 0;
        ctrl->move_state = (u8)JFG_DOG_STATE_AIR;
        ctrl->hover_state = JFG_DOG_HOVER_OFF;
        ctrl->jump_start_y = actor_obj->pos.y;
        ctrl->hover_thrust = 0.0f;
    }

    jfgDogControlWalkingBack(
        actor_obj,
        ctrl,
        &stick_mag,
        stick_yaw,
        JFG_DOG_WALK_BACK_STOP_YAW,
        JFG_DOG_WALK_BACK_START_YAW,
        JFG_DOG_WALK_FWD_MAX_SPEED,
        JFG_DOG_WALK_BACK_MAX_SPEED
    );
    jfgDogStep5(actor_obj, ctrl, dt);

    frames = (s32)dt;
    if ((mode_keys->jump_key & (u32)controlDkeys) != 0U) {
        ctrl->jump_charge = 0;
        ctrl->jump_start_y = actor_obj->pos.y;
        actor_obj->vel.y += JFG_DOG_SWIM_JUMP_VEL_Y;
        if (actor_obj->vel.y > JFG_DOG_SWIM_JUMP_VEL_Y) {
            actor_obj->vel.y = JFG_DOG_SWIM_JUMP_VEL_Y;
        }
        if (ctrl->char_slot == JFG_DOG_CHAR_ALT_FORM) {
            jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_ALT_JUMP, 0.0f);
        } else {
            jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_JUMP, 0.0f);
        }
        charSpeak(actor_obj, 0U);
    } else {
        actor_obj->vel.y *= Powerf(gMod017_dogcontrol_data_79, frames);
    }

    if (ctrl->walking_back == 0U) {
        stick_mag = -stick_mag;
    } else {
        stick_yaw = (s16)(stick_yaw + JFG_DOG_YAW_HALF_TURN);
    }

    if (ctrl->move_state == (u8)JFG_DOG_STATE_SWIM) {
        f32 thrust = ctrl->water_depth * thrust_scale;

        ctrl->swim_active_flag = 1;
        if (thrust > JFG_DOG_SWIM_THRUST_MAX) {
            thrust = JFG_DOG_SWIM_THRUST_MAX;
        }
        ctrl->hover_thrust = thrust;
    }

    prev_yaw = ctrl->facing_yaw;
    turn_rate = dogSampleSwimCurve(turn_yaw_curve, ctrl->forward_vel);
    ctrl->facing_yaw = dAngle(ctrl->facing_yaw, stick_yaw, 1.0f - Powerf(1.0f - turn_rate, frames));

    ctrl->forward_vel += (stick_mag - ctrl->forward_vel) * (1.0f - Powerf(1.0f - move_accel_rate, frames));

    lag_rate = dogSampleSwimCurve(turn_lag_curve, ctrl->forward_vel);
    yaw_delta = (s16)(ctrl->facing_yaw - prev_yaw);
    ctrl->swim_yaw = dAngle(ctrl->swim_yaw, ctrl->facing_yaw, 1.0f - Powerf(1.0f - lag_rate, frames));

    abs_fwd = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    roll_target = (s32)((f32)yaw_delta * JFG_DOG_SWIM_ROLL_SCALE * abs_fwd);
    if (roll_target < -JFG_DOG_SWIM_ROLL_LIMIT) {
        roll_target = -JFG_DOG_SWIM_ROLL_LIMIT;
    }
    if (roll_target > JFG_DOG_SWIM_ROLL_LIMIT) {
        roll_target = JFG_DOG_SWIM_ROLL_LIMIT;
    }

    ctrl->swim_roll = dAngle(ctrl->swim_roll, (s16)roll_target, 1.0f - Powerf(gMod017_dogcontrol_data_80, frames));

    bone_cursor = jfgDogBoneCursorGet();
    bone_cursor[0] = JFG_DOG_BONE_CMD_SWIM_ROLL;
    bone_cursor[1] = ctrl->swim_roll;
    jfgDogBoneCursorSet(&bone_cursor[2]);
}
