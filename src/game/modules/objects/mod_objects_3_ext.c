/* Girl/player ground, crouch, and crawl movement step handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b19.h"

void girlcontrol_step_6(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgGirlActorObj *obj = obj_raw;
    JfgGirlCtrlState *ctrl = ctrl_raw;
    const JfgGirlControlModeKeys *mode_keys = jfgGirlGetControlModeKeys();
    s32 dt_int = (s32)dt_frames;
    s32 turned_half = 0;
    s16 prev_yaw;
    f32 move_speed;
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

    if ((obj->anim_id_3B == JFG_GIRL_OBJ_ANIM_LAND) && (ctrl->jump_wait_56B == 0)) {
        girlcontrol_step_16(obj_raw, ctrl_raw, (s32)girlcontrol_step_15(ctrl_raw), 0.0f);
    }

    if ((controlKeys & JFG_GIRL_KEY_AIM) != 0) {
        s16 yaw_offset = ctrl->aim_yaw_offset_10A;
        ctrl->aim_yaw_offset_10A = 0;
        ctrl->aim_yaw_11C = (s16)(ctrl->aim_yaw_11C - yaw_offset);
        if (lobbycamInuse() == NULL) {
            (void)staticcamInuse();
        }
        ctrl->weapon_mode_568 = JFG_GIRL_MODE_AIM;
        jfgGirlResetAimAngles(obj, ctrl);
        return;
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
    girlcontrol_step_14(obj_raw, ctrl_raw, 0, dt_frames);

    move_speed = ctrl->move_speed_04;
    abs_speed = (move_speed < 0.0f) ? -move_speed : move_speed;

    if (((mode_keys->jump_mask_0C & (u32)controlDkeys) != 0U) && (ctrl->no_jump_534 == 0U)) {
        if (ctrl->backward_569 != 0U) {
            ctrl->jump_charge_57A = JFG_GIRL_BACK_JUMP_CHARGE;
            ctrl->jump_hold_57B = 0U;
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_BACK_JUMP, 0.0f);
        } else if (((abs_speed > JFG_GIRL_RUN_JUMP_SPEED_MIN) && (target_speed != 0.0f)) || (ctrl->in_water_or_air_56C != 0U)) {
            ctrl->jump_charge_57A = 0;
            obj->vel_y += JFG_GIRL_JUMP_VEL_HIGH;
            if (ctrl->platform_obj_510 != NULL) {
                obj->vel_y -= ctrl->platform_obj_510->vel_y;
            }
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_RUN_JUMP, 0.0f);
            charSpeak(obj_raw, 0U);
        } else {
            ctrl->jump_charge_57A = JFG_GIRL_STAND_JUMP_CHARGE;
            ctrl->jump_hold_57B = 0U;
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_STAND_JUMP, 0.0f);
        }
        ctrl->weapon_mode_568 = JFG_GIRL_MODE_AIR;
        ctrl->jump_boost_ready_58E = 0;
        ctrl->jump_start_y_57C = obj->pos.y;
    } else if ((mode_keys->action_mask_10 & (u32)controlDkeys) != 0U) {
        if (abs_speed > JFG_GIRL_ROLL_SPEED_MIN) {
            ctrl->weapon_mode_568 = JFG_GIRL_MODE_CROUCH;
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_TURN_OR_BRAKE, 0.0f);
            ctrl->turn_timer_576 = JFG_GIRL_ROLL_TURN_FRAMES;
        } else if (gMod015_girlcontrol_data_21 < target_speed) {
            ctrl->weapon_mode_568 = JFG_GIRL_MODE_CRAWL;
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_CROUCH_IDLE, 0.0f);
        } else {
            ctrl->weapon_mode_568 = JFG_GIRL_MODE_CROUCH;
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_CROUCH_STOP, 0.0f);
        }
        ctrl->in_water_or_air_56C = 0U;
    }

    if ((mode_keys->shoot_mask_00 & (u32)controlKeys) != 0U) {
        ctrl->fire_hold_timer_1F4 = JFG_GIRL_FIRE_HOLD_FRAMES;
    }
    if ((ctrl->track_seg_360->flags_05 & ctrl->track_mask_532) == 0U) {
        ctrl->fire_hold_timer_1F4 = 0;
    }

    if (ctrl->backward_569 == 0U) {
        target_speed = -target_speed;
    } else {
        target_yaw = (s16)((u16)target_yaw + JFG_GIRL_ANGLE_HALF_TURN);
    }

    controlHalfTurn(
        &obj->rot_x,
        ctrl_raw,
        &target_speed,
        &target_yaw,
        JFG_GIRL_HALF_TURN_START_YAW,
        JFG_GIRL_HALF_TURN_STOP_YAW,
        &turned_half,
        gMod015_girlcontrol_bss_7
    );
    if (turned_half != 0) {
        girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_TURN_OR_BRAKE, 0.0f);
    }

    prev_yaw = ctrl->aim_yaw_11C;
    if ((lobbycamInuse() == NULL) && (staticcamInuse() == NULL)) {
        if (((ctrl->flags_540 & JFG_GIRL_TARGET_FLAG_MASK) != 0U) && (frontGetTargetControl((s32)ctrl->player_id) == 0U)) {
            ctrl->turn_rate_14 += (gMod015_girlcontrol_data_23 - ctrl->turn_rate_14) *
                (1.0f - Powerf(gMod015_girlcontrol_data_22, dt_int));
        } else {
            ctrl->turn_rate_14 += (gMod015_girlcontrol_data_25 - ctrl->turn_rate_14) *
                (1.0f - Powerf(gMod015_girlcontrol_data_24, dt_int));
        }
    }

    abs_speed = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
    yaw_blend_sq = abs_speed * abs_speed;
    if (yaw_blend_sq > 1.0f) {
        yaw_blend_sq = 1.0f;
    }
    if (ctrl->apply_platform_yaw_13E != 0U) {
        yaw_damp_base = gMod015_girlcontrol_data_27;
    } else {
        yaw_damp_base = 1.0f - (((ctrl->turn_rate_14 - gMod015_girlcontrol_data_26) * yaw_blend_sq) + gMod015_girlcontrol_data_26);
    }
    ctrl->aim_yaw_11C = dAngle(ctrl->aim_yaw_11C, target_yaw, 1.0f - Powerf(yaw_damp_base, dt_int));

    prev_move_speed = ctrl->move_speed_04;
    ctrl->move_speed_04 = ((1.0f - Powerf(gMod015_girlcontrol_data_28, dt_int)) * (target_speed - prev_move_speed)) + prev_move_speed;
    yaw_delta = (s16)(ctrl->aim_yaw_11C - prev_yaw);

    if ((ctrl->weapon_mode_568 == JFG_GIRL_MODE_GROUND) && ((prev_move_speed - ctrl->move_speed_04) < JFG_GIRL_BRAKE_ACCEL_THRESH)) {
        if ((obj->anim_id_3B != JFG_GIRL_OBJ_ANIM_ROLL_A) &&
            (obj->anim_id_3B != JFG_GIRL_OBJ_ANIM_ROLL_B) &&
            (obj->anim_id_3B != JFG_GIRL_OBJ_ANIM_LAND)) {
            ctrl->turn_timer_576 = JFG_GIRL_BRAKE_TURN_FRAMES;
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_TURN_OR_BRAKE, 0.0f);
        }
    }

    lean_speed = (ctrl->move_speed_04 < 0.0f) ? -ctrl->move_speed_04 : ctrl->move_speed_04;
    if (lean_speed > JFG_GIRL_LEAN_SPEED_MAX) {
        lean_speed = JFG_GIRL_LEAN_SPEED_MAX;
    }
    ctrl->attitude_pitch_120 = (s16)(s32)((f32)yaw_delta * lean_speed * gMod015_girlcontrol_data_29);
}

void girlcontrol_step_7(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgGirlActorObj *obj = obj_raw;
    JfgGirlCtrlState *ctrl = ctrl_raw;
    const JfgGirlControlModeKeys *mode_keys = jfgGirlGetControlModeKeys();
    s32 dt_int = (s32)dt_frames;

    (void)target_yaw;

    if (((mode_keys->jump_mask_0C & (u32)controlKeys) != 0U) &&
        (ctrl->in_water_or_air_56C == 0U) &&
        (controlCeiling(obj->pos.x, obj->pos.y, obj->pos.z, JFG_GIRL_CEIL_HEIGHT, jfgGirlF32Bits(JFG_GIRL_CEIL_RADIUS)) != 0)) {
        ctrl->weapon_mode_568 = JFG_GIRL_MODE_GROUND;
        girlcontrol_step_16(obj_raw, ctrl_raw, (s32)girlcontrol_step_15(ctrl_raw), 0.0f);
        ctrl->turn_timer_576 = 0;
    } else if (ctrl->turn_timer_576 != 0) {
        ctrl->turn_timer_576 = (s8)(ctrl->turn_timer_576 - dt_int);
        ctrl->side_speed_10 *= Powerf(gMod015_girlcontrol_data_30, dt_int);
        if (ctrl->turn_timer_576 <= 0) {
            ctrl->turn_timer_576 = 0;
            ctrl->move_speed_04 = 0.0f;
            ctrl->side_speed_10 = 0.0f;
            if ((gMod015_girlcontrol_data_31 < target_speed) && ((controlKeys & JFG_GIRL_KEY_AIM) == 0)) {
                ctrl->weapon_mode_568 = JFG_GIRL_MODE_CRAWL;
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_CRAWL_IDLE, 0.0f);
            } else {
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_GET_UP, 0.0f);
            }
        }
    }

    if ((ctrl->weapon_mode_568 == JFG_GIRL_MODE_CROUCH) && (ctrl->turn_timer_576 == 0)) {
        if (((controlKeys & JFG_GIRL_KEY_AIM) != 0) && (girlCanFire(obj_raw, ctrl_raw) != 0)) {
            ctrl->weapon_mode_568 = JFG_GIRL_MODE_AIM_ALT;
            ctrl->aim_yaw_11C = (s16)(ctrl->aim_yaw_11C - ctrl->aim_yaw_offset_10A);
            ctrl->aim_yaw_offset_10A = 0;
            jfgGirlResetAimAngles(obj, ctrl);
            return;
        }

        girlcontrol_step_14(obj_raw, ctrl_raw, 1, dt_frames);
        if ((obj->anim_id_3B != JFG_GIRL_OBJ_ANIM_CROUCH) && (obj->anim_id_3B != JFG_GIRL_OBJ_ANIM_CROUCH_ALT)) {
            if ((mode_keys->shoot_mask_00 & (u32)controlKeys) != 0U) {
                ctrl->fire_hold_timer_1F4 = JFG_GIRL_FIRE_HOLD_FRAMES;
            }
            if ((ctrl->track_seg_360->flags_05 & ctrl->track_mask_532) == 0U) {
                ctrl->fire_hold_timer_1F4 = 0;
            }
            if (gMod015_girlcontrol_data_32 < target_speed) {
                ctrl->weapon_mode_568 = JFG_GIRL_MODE_CRAWL;
                girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_CRAWL_IDLE, 0.0f);
            }
        }
    }

    ctrl->move_speed_04 *= Powerf(gMod015_girlcontrol_data_33, dt_int);
}

void girlcontrol_step_8(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 target_speed, s16 target_yaw, f32 dt_frames) {
    JfgGirlActorObj *obj = obj_raw;
    JfgGirlCtrlState *ctrl = ctrl_raw;
    const JfgGirlControlModeKeys *mode_keys = jfgGirlGetControlModeKeys();
    s32 turned_half = 0;
    s32 dt_int;
    f32 prev_move_speed;

    if (((mode_keys->jump_mask_0C & (u32)controlKeys) != 0U) &&
        (ctrl->in_water_or_air_56C == 0U) &&
        (controlCeiling(obj->pos.x, obj->pos.y, obj->pos.z, JFG_GIRL_CEIL_HEIGHT, jfgGirlF32Bits(JFG_GIRL_CEIL_RADIUS)) != 0)) {
        girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_ANIM_STAND_FROM_CRAWL, 0.0f);
        ctrl->weapon_mode_568 = JFG_GIRL_MODE_GROUND;
        return;
    }

    girlcontrol_step_14(obj_raw, ctrl_raw, 2, dt_frames);
    controlWalkingBack(
        jfgGirlObjToWord(obj),
        ctrl_raw,
        &target_speed,
        (s32)target_yaw,
        JFG_GIRL_WALK_BACK_STOP_YAW,
        JFG_GIRL_WALK_BACK_START_YAW,
        JFG_GIRL_CRAWL_MAX_SPEED,
        JFG_GIRL_CRAWL_MAX_SPEED
    );

    if (ctrl->backward_569 == 0U) {
        target_speed = -target_speed;
    } else {
        target_yaw = (s16)((u16)target_yaw + JFG_GIRL_ANGLE_HALF_TURN);
    }

    controlHalfTurn(
        &obj->rot_x,
        ctrl_raw,
        &target_speed,
        &target_yaw,
        JFG_GIRL_HALF_TURN_START_YAW,
        JFG_GIRL_HALF_TURN_STOP_YAW,
        &turned_half,
        gMod015_girlcontrol_data_34
    );

    dt_int = (s32)dt_frames;
    prev_move_speed = ctrl->move_speed_04;
    ctrl->move_speed_04 = ((1.0f - Powerf(gMod015_girlcontrol_data_35, dt_int)) * (target_speed - prev_move_speed)) + prev_move_speed;
    ctrl->aim_yaw_11C = dAngle(ctrl->aim_yaw_11C, target_yaw, 1.0f - Powerf(gMod015_girlcontrol_data_36, dt_int));
}
