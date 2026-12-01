/* Lupus (dog) ground movement and crouch/roll control step handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b31.h"

void dogcontrol_step_7(f32 *obj_raw, f32 *ctrl_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgDogB31ActorObj *obj = jfgDogB31AsActorObj(obj_raw);
    JfgDogB31CtrlState *ctrl = jfgDogB31AsCtrlState(ctrl_raw);
    const JfgDogB31ControlModeKeys *mode_keys = jfgDogB31GetControlModeKeys();
    s32 dt_int = (s32)dt_frames;
    s32 turned_half = 0;
    s16 prev_yaw;
    f32 abs_speed;
    f32 yaw_blend_sq;
    f32 yaw_damp_base;
    f32 prev_move_speed;
    s16 yaw_delta;
    f32 lean_speed;

    if (ctrl->turn_timer_576 != 0) {
        ctrl->turn_timer_576 = (s8)(ctrl->turn_timer_576 - dt_int);
        if (ctrl->turn_timer_576 < 0) {
            ctrl->turn_timer_576 = 0;
        }
    }

    if ((obj->anim_id_3B == JFG_DOG_OBJ_ANIM_LAND) && (ctrl->jump_wait_56B == 0)) {
        f32 idle_pose = 0.0f;
        s32 next_anim = (s32)dogcontrol_step_14(ctrl_raw, &idle_pose);
        dogcontrol_step_15(obj_raw, ctrl_raw, next_anim, 0);
    }

    if (((u32)controlKeys & JFG_DOG_KEY_AIM) != 0U) {
        s16 yaw_offset = ctrl->aim_yaw_offset_10A;
        ctrl->aim_yaw_offset_10A = 0;
        ctrl->aim_yaw_11C = (s16)(ctrl->aim_yaw_11C - yaw_offset);
        if (lobbycamInuse() == NULL) {
            (void)staticcamInuse();
        }
        ctrl->aim_pitch_bias_1E2 = 0;
        ctrl->aim_pitch_smoothed_1E0 = 0;
        ctrl->move_state_568 = JFG_DOG_STATE_AIM;
        ctrl->aim_yaw_cur_1CE = 0;
        ctrl->aim_pitch_cur_1D0 = 0;
        ctrl->aim_vel_x_1E4 = 0.0f;
        ctrl->aim_vel_y_1E8 = 0.0f;
        ctrl->aim_world_yaw_1C6 = obj->rot_x;
        ctrl->aim_world_pitch_1C8 = obj->rot_y;
        ctrl->aim_yaw_lag_1DC = ctrl->aim_yaw_cur_1CE;
        ctrl->aim_world_yaw_prev_1CA = ctrl->aim_world_yaw_1C6;
        ctrl->aim_world_pitch_prev_1CC = ctrl->aim_world_pitch_1C8;
        ctrl->aim_pitch_lag_1DE = ctrl->aim_pitch_cur_1D0;
        return;
    }

    controlWalkingBack(
        jfgB31PtrToWord(obj),
        ctrl_raw,
        &target_speed,
        (s32)target_yaw,
        JFG_DOG_WALK_BACK_STOP_YAW,
        JFG_DOG_WALK_BACK_START_YAW,
        JFG_DOG_WALK_FWD_MAX_SPEED,
        JFG_DOG_WALK_BACK_MAX_SPEED
    );
    dogcontrol_step_5(obj_raw, ctrl_raw, dt_frames);

    if (((mode_keys->jump_mask_0C & (u32)controlDkeys) != 0U) && (ctrl->no_jump_534 == 0U)) {
        abs_speed = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
        if (ctrl->backward_569 != 0U) {
            ctrl->jump_charge_57A = JFG_DOG_BACK_JUMP_CHARGE;
            ctrl->jump_hold_57B = 0U;
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_RUN_JUMP, 0);
        } else if (((abs_speed > JFG_DOG_RUN_JUMP_SPEED_MIN) && (target_speed != 0.0f)) || (ctrl->in_water_or_air_56C != 0U)) {
            ctrl->jump_charge_57A = 0;
            obj->vel_y += JFG_DOG_JUMP_VEL_HIGH;
            if (ctrl->platform_obj_510 != NULL) {
                obj->vel_y -= ctrl->platform_obj_510->vel_y;
            }
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_RUN_JUMP, 0);
            charSpeak(obj_raw, 0U);
        } else {
            ctrl->jump_charge_57A = JFG_DOG_STAND_JUMP_CHARGE;
            ctrl->jump_hold_57B = 0U;
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_STAND_JUMP, 0);
        }
        ctrl->move_state_568 = JFG_DOG_STATE_AIR;
        ctrl->jump_boost_ready_58E = 0;
        ctrl->jump_start_y_57C = obj->pos.y;
    } else if ((mode_keys->action_mask_10 & (u32)controlDkeys) != 0U) {
        abs_speed = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
        if (abs_speed > JFG_DOG_ROLL_SPEED_MIN) {
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_ROLL_OR_BRAKE, 0);
            ctrl->turn_timer_576 = JFG_DOG_ROLL_TURN_FRAMES;
        } else {
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_CROUCH, 0);
        }
        ctrl->in_water_or_air_56C = 0U;
        ctrl->move_state_568 = JFG_DOG_STATE_CROUCH;
    }

    if ((mode_keys->shoot_mask_00 & (u32)controlKeys) != 0U) {
        ctrl->fire_hold_timer_1F4 = JFG_DOG_FIRE_HOLD_FRAMES;
    }

    if (ctrl->backward_569 == 0U) {
        target_speed = -target_speed;
    } else {
        target_yaw = (s16)((u16)target_yaw + JFG_DOG_ANGLE_HALF_TURN);
    }

    controlHalfTurn(
        &obj->rot_x,
        ctrl_raw,
        &target_speed,
        &target_yaw,
        JFG_DOG_HALF_TURN_START_YAW,
        JFG_DOG_HALF_TURN_STOP_YAW,
        &turned_half,
        JFG_DOG_HALF_TURN_SENSITIVITY
    );
    if (turned_half != 0) {
        dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_ROLL_OR_BRAKE, 0);
    }

    prev_yaw = ctrl->aim_yaw_11C;
    if ((lobbycamInuse() == NULL) && (staticcamInuse() == NULL)) {
        if (((ctrl->status_540.flags_540 & JFG_DOG_TARGET_FLAG_MASK) != 0U) &&
            (frontGetTargetControl((s32)ctrl->player_id) == 0U)) {
            ctrl->turn_rate_14 += (gMod017_dogcontrol_data_21 - ctrl->turn_rate_14) *
                (1.0f - Powerf(gMod017_dogcontrol_data_20, dt_int));
        } else {
            ctrl->turn_rate_14 += (gMod017_dogcontrol_data_23 - ctrl->turn_rate_14) *
                (1.0f - Powerf(gMod017_dogcontrol_data_22, dt_int));
        }
    }

    abs_speed = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
    yaw_blend_sq = abs_speed * abs_speed;
    if (yaw_blend_sq > 1.0f) {
        yaw_blend_sq = 1.0f;
    }
    if (ctrl->apply_platform_yaw_13E != 0U) {
        yaw_damp_base = gMod017_dogcontrol_data_25;
    } else {
        yaw_damp_base = 1.0f - (((ctrl->turn_rate_14 - gMod017_dogcontrol_data_24) * yaw_blend_sq) + gMod017_dogcontrol_data_24);
    }
    ctrl->aim_yaw_11C = dAngle(ctrl->aim_yaw_11C, target_yaw, 1.0f - Powerf(yaw_damp_base, dt_int));

    prev_move_speed = ctrl->move_speed_04;
    ctrl->move_speed_04 = ((1.0f - Powerf(gMod017_dogcontrol_data_26, dt_int)) * (target_speed - prev_move_speed)) + prev_move_speed;
    yaw_delta = (s16)(ctrl->aim_yaw_11C - prev_yaw);

    if ((ctrl->move_state_568 == JFG_DOG_STATE_GROUND) &&
        ((prev_move_speed - ctrl->move_speed_04) < gMod017_dogcontrol_data_27)) {
        if ((obj->anim_id_3B != JFG_DOG_OBJ_ANIM_ROLL_A) &&
            (obj->anim_id_3B != JFG_DOG_OBJ_ANIM_ROLL_B) &&
            (obj->anim_id_3B != JFG_DOG_OBJ_ANIM_LAND)) {
            ctrl->turn_timer_576 = JFG_DOG_BRAKE_TURN_FRAMES;
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_ROLL_OR_BRAKE, 0);
        }
    }

    lean_speed = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
    if (lean_speed > JFG_DOG_LEAN_SPEED_MAX) {
        lean_speed = JFG_DOG_LEAN_SPEED_MAX;
    }
    ctrl->attitude_pitch_120 = (s16)(s32)((f32)yaw_delta * lean_speed * gMod017_dogcontrol_data_28);
}

void dogcontrol_step_8(OpaquePtr obj_raw, f32 *ctrl_raw, s32 unused_2, s32 unused_3, f32 *dt_raw) {
    JfgDogB31ActorObj *obj = jfgDogB31AsActorObj(obj_raw);
    JfgDogB31CtrlState *ctrl = jfgDogB31AsCtrlState(ctrl_raw);
    f32 dt_frames = jfgDogB31DecodeF32Arg(dt_raw);
    s32 dt_int = (s32)dt_frames;

    (void)unused_2;
    (void)unused_3;

    dogcontrol_step_5(obj_raw, ctrl_raw, dt_frames);

    if (ctrl->turn_timer_576 != 0) {
        ctrl->turn_timer_576 = (s8)(ctrl->turn_timer_576 - dt_int);
        if (ctrl->turn_timer_576 <= 0) {
            ctrl->turn_timer_576 = 0;
            ctrl->move_speed_04 = 0.0f;
            dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_CROUCH, 0);
        }
    } else if (obj->anim_frame_28 == 1.0f) {
        dogcontrol_step_15(obj_raw, ctrl_raw, JFG_DOG_CMD_IDLE, 0);
        ctrl->move_state_568 = JFG_DOG_STATE_GROUND;
        ctrl->turn_timer_576 = 0;
    }

    ctrl->move_speed_04 *= Powerf(gMod017_dogcontrol_data_29, dt_int);
}
