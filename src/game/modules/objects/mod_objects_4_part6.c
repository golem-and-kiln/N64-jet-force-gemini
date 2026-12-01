/* Juno ground, crouch, and crawl movement step handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b25.h"

static s32 boyB25ShouldStandFromSubmerged(JfgBoyB25CtrlState *ctrl, f32 depth_thresh, s32 dt_int) {
    if (ctrl->water_depth > depth_thresh) {
        ctrl->crouch_timer = (s16)(ctrl->crouch_timer + dt_int);
        if (ctrl->crouch_timer >= JFG_BOY_B25_WATER_TIMER_LIMIT) {
            return 1;
        }
    } else {
        ctrl->crouch_timer = 0;
    }
    return 0;
}

void boycontrol_step_4(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 stick_mag, s16 stick_yaw, f32 dt) {
    JfgB25ActorObj *obj = obj_raw;
    JfgBoyB25CtrlState *ctrl = ctrl_raw;
    const JfgB25ControlModeKeys *mode_keys = jfgB25GetControlModeKeys();
    s32 dt_int = (s32)dt;
    s32 turned_half = 0;
    f32 move_speed;
    f32 abs_speed;
    f32 yaw_blend_sq;
    f32 yaw_damp_base;
    f32 prev_fwd_vel;
    s16 prev_yaw;
    s16 yaw_delta;
    f32 lean_speed;

    if (ctrl->turn_timer != 0) {
        ctrl->turn_timer = (s8)(ctrl->turn_timer - dt_int);
        if (ctrl->turn_timer < 0) {
            ctrl->turn_timer = 0;
        }
    }

    if ((obj->anim_id == JFG_BOY_B25_OBJ_ANIM_LAND) && (ctrl->jump_wait == 0)) {
        jfgBoyB25Step16(obj, ctrl, jfgBoyB25Step15(ctrl), 0.0f);
    }

    if ((controlKeys & JFG_B25_KEY_AIM) != 0) {
        s16 yaw_offset = ctrl->aim_yaw_offset;

        ctrl->aim_yaw_offset = 0;
        ctrl->facing_yaw = (s16)(ctrl->facing_yaw - yaw_offset);
        if (lobbycamInuse() == NULL) {
            (void)staticcamInuse();
        }
        ctrl->move_state = JFG_B25_STATE_AIM_LOCK;
        jfgBoyB25ResetAimAngles(obj, ctrl);
        return;
    }

    jfgBoyB25ControlWalkingBack(
        obj,
        ctrl,
        &stick_mag,
        stick_yaw,
        JFG_BOY_B25_WALK_FWD_MAX,
        JFG_BOY_B25_WALK_BACK_MAX
    );
    jfgBoyB25Step14(obj, ctrl, 0, dt);

    move_speed = ctrl->forward_vel;
    abs_speed = (move_speed < 0.0f) ? -move_speed : move_speed;

    if (((mode_keys->jump_mask & (u32)controlDkeys) != 0U) && (ctrl->no_jump == 0U)) {
        if (ctrl->walking_back != 0U) {
            ctrl->jump_charge = JFG_BOY_B25_BACK_JUMP_CHARGE;
            ctrl->jump_hold = 0U;
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_BACK_JUMP, 0.0f);
        } else if (((abs_speed > JFG_BOY_B25_RUN_JUMP_MIN_VEL) && (stick_mag != 0.0f)) ||
                   (ctrl->in_water_or_air != 0U)) {
            ctrl->jump_charge = 0;
            if ((multiPlayerGame != 0U) && (ctrl->crush_state == 7)) {
                obj->vel.y += JFG_BOY_B25_JUMP_VEL_MP_CRUSH;
            } else {
                obj->vel.y += JFG_BOY_B25_JUMP_VEL_BASE;
            }
            if (ctrl->platform_obj != NULL) {
                obj->vel.y -= ctrl->platform_obj->vel_y;
            }
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_RUN_JUMP, 0.0f);
            charSpeak(obj_raw, 0U);
        } else {
            ctrl->jump_charge = JFG_BOY_B25_STAND_JUMP_CHARGE;
            ctrl->jump_hold = 0U;
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_STAND_JUMP, 0.0f);
        }
        ctrl->move_state = JFG_B25_STATE_AIR;
        ctrl->jump_boost_ready = 0;
        ctrl->fall_start_y = obj->pos.y;
    } else if (((mode_keys->action_mask & (u32)controlDkeys) != 0U) && (ctrl->crush_state < 4)) {
        if (abs_speed > JFG_BOY_B25_ROLL_MIN_VEL) {
            ctrl->move_state = JFG_B25_STATE_WALK;
            ctrl->crouch_timer = 0;
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_TURN_BRAKE, 0.0f);
            ctrl->turn_timer = JFG_BOY_B25_ROLL_TURN_FRAMES;
        } else if (stick_mag > JFG_BOY_B25_ROLL_STICK_MIN) {
            ctrl->move_state = JFG_B25_STATE_CRAWL;
            ctrl->crouch_timer = 0;
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_CROUCH_IDLE, 0.0f);
        } else {
            ctrl->move_state = JFG_B25_STATE_WALK;
            ctrl->crouch_timer = 0;
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_CROUCH_STOP, 0.0f);
        }
        ctrl->in_water_or_air = 0U;
    }

    if ((mode_keys->shoot_mask & (u32)controlKeys) != 0U) {
        ctrl->aim_timer_1F4 = JFG_BOY_B25_FIRE_HOLD_FRAMES;
    }
    if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) == 0U) {
        ctrl->aim_timer_1F4 = 0;
    }

    if (ctrl->walking_back == 0U) {
        stick_mag = -stick_mag;
    } else {
        stick_yaw = (s16)((u16)stick_yaw + JFG_B25_ANGLE_HALF_TURN);
    }

    controlHalfTurn(
        &obj->rot_x,
        ctrl_raw,
        &stick_mag,
        &stick_yaw,
        JFG_B25_HALF_TURN_START_YAW,
        JFG_B25_HALF_TURN_STOP_YAW,
        &turned_half,
        gMod016_boycontrol_bss_7
    );
    if (turned_half != 0) {
        jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_TURN_BRAKE, 0.0f);
    }

    prev_yaw = ctrl->facing_yaw;
    if ((lobbycamInuse() == NULL) && (staticcamInuse() == NULL)) {
        if (((ctrl->flags_540 & JFG_B25_TARGET_FLAG_MASK) != 0U) &&
            (frontGetTargetControl((s32)ctrl->player_id) == 0U)) {
            ctrl->turn_rate += (gMod016_boycontrol_data_21 - ctrl->turn_rate) *
                               (1.0f - Powerf(gMod016_boycontrol_data_20, dt_int));
        } else {
            ctrl->turn_rate += (gMod016_boycontrol_data_23 - ctrl->turn_rate) *
                               (1.0f - Powerf(gMod016_boycontrol_data_22, dt_int));
        }
    }

    abs_speed = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    yaw_blend_sq = abs_speed * abs_speed;
    if (yaw_blend_sq > 1.0f) {
        yaw_blend_sq = 1.0f;
    }
    if (ctrl->half_turn_active != 0U) {
        yaw_damp_base = gMod016_boycontrol_data_25;
    } else {
        yaw_damp_base = 1.0f - (((ctrl->turn_rate - gMod016_boycontrol_data_24) * yaw_blend_sq) +
                                gMod016_boycontrol_data_24);
    }
    ctrl->facing_yaw = dAngle(ctrl->facing_yaw, stick_yaw, 1.0f - Powerf(yaw_damp_base, dt_int));

    prev_fwd_vel = ctrl->forward_vel;
    ctrl->forward_vel = ((1.0f - Powerf(gMod016_boycontrol_data_26, dt_int)) * (stick_mag - prev_fwd_vel)) +
                        prev_fwd_vel;
    yaw_delta = (s16)(ctrl->facing_yaw - prev_yaw);

    if ((ctrl->move_state == JFG_B25_STATE_GROUND) &&
        ((prev_fwd_vel - ctrl->forward_vel) < gMod016_boycontrol_data_27)) {
        if ((obj->anim_id != JFG_BOY_B25_OBJ_ANIM_ROLL_A) &&
            (obj->anim_id != JFG_BOY_B25_OBJ_ANIM_ROLL_B) &&
            (obj->anim_id != JFG_BOY_B25_OBJ_ANIM_LAND)) {
            ctrl->turn_timer = JFG_BOY_B25_BRAKE_TURN_FRAMES;
            jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_TURN_BRAKE, 0.0f);
        }
    }

    lean_speed = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    if (lean_speed > JFG_BOY_B25_LEAN_MAX_VEL) {
        lean_speed = JFG_BOY_B25_LEAN_MAX_VEL;
    }
    ctrl->attitude_pitch = (s16)(s32)((f32)yaw_delta * lean_speed * gMod016_boycontrol_data_28);
}

void boycontrol_step_5(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 stick_mag, s16 stick_yaw, f32 dt) {
    JfgB25ActorObj *obj = obj_raw;
    JfgBoyB25CtrlState *ctrl = ctrl_raw;
    const JfgB25ControlModeKeys *mode_keys = jfgB25GetControlModeKeys();
    s32 dt_int = (s32)dt;
    s32 stand_requested;

    (void)stick_yaw;

    stand_requested = boyB25ShouldStandFromSubmerged(ctrl, JFG_BOY_B25_CROUCH_WATER_DEPTH, dt_int);

    if (((stand_requested != 0) || ((mode_keys->jump_mask & (u32)controlKeys) != 0U)) &&
        (ctrl->in_water_or_air == 0U) &&
        (jfgBoyB25ControlCeiling(obj, JFG_BOY_B25_CEIL_HEIGHT, JFG_BOY_B25_CEIL_RADIUS) != 0)) {
        jfgBoyB25Step16(obj, ctrl, jfgBoyB25Step15(ctrl), 0.0f);
        ctrl->move_state = JFG_B25_STATE_GROUND;
        ctrl->turn_timer = 0;
    } else if (ctrl->turn_timer != 0) {
        ctrl->turn_timer = (s8)(ctrl->turn_timer - dt_int);
        ctrl->side_vel *= Powerf(gMod016_boycontrol_data_29, dt_int);
        if (ctrl->turn_timer <= 0) {
            ctrl->turn_timer = 0;
            ctrl->forward_vel = 0.0f;
            ctrl->side_vel = 0.0f;
            if ((stick_mag > JFG_BOY_B25_ROLL_STICK_MIN) && ((controlKeys & JFG_B25_KEY_AIM) == 0)) {
                ctrl->move_state = JFG_B25_STATE_CRAWL;
                jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_CRAWL_IDLE, 0.0f);
            } else {
                jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_GET_UP, 0.0f);
            }
        }
    }

    if ((ctrl->move_state == JFG_B25_STATE_WALK) && (ctrl->turn_timer == 0)) {
        if ((controlKeys & JFG_B25_KEY_AIM) != 0) {
            if (boyCanFire(obj_raw, ctrl_raw) != 0) {
                ctrl->move_state = JFG_B25_STATE_AIM;
                ctrl->facing_yaw = (s16)(ctrl->facing_yaw - ctrl->aim_yaw_offset);
                ctrl->aim_yaw_offset = 0;
                jfgBoyB25ResetAimAngles(obj, ctrl);
                return;
            }
        }

        jfgBoyB25Step14(obj, ctrl, 1, dt);
        if ((obj->anim_id != JFG_BOY_B25_OBJ_ANIM_CROUCH) &&
            (obj->anim_id != JFG_BOY_B25_OBJ_ANIM_CROUCH_ALT)) {
            if ((mode_keys->shoot_mask & (u32)controlKeys) != 0U) {
                ctrl->aim_timer_1F4 = JFG_BOY_B25_FIRE_HOLD_FRAMES;
            }
            if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) == 0U) {
                ctrl->aim_timer_1F4 = 0;
            }
            if (stick_mag > JFG_BOY_B25_ROLL_STICK_MIN) {
                jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_CRAWL_IDLE, 0.0f);
                ctrl->move_state = JFG_B25_STATE_CRAWL;
            }
        }
    }

    ctrl->forward_vel *= Powerf(gMod016_boycontrol_data_30, dt_int);
}

void boycontrol_step_6(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 stick_mag, s16 stick_yaw, f32 dt) {
    JfgB25ActorObj *obj = obj_raw;
    JfgBoyB25CtrlState *ctrl = ctrl_raw;
    const JfgB25ControlModeKeys *mode_keys = jfgB25GetControlModeKeys();
    s32 dt_int = (s32)dt;
    s32 stand_requested;
    s32 turned_half = 0;
    f32 prev_fwd_vel;

    stand_requested = boyB25ShouldStandFromSubmerged(ctrl, JFG_BOY_B25_CRAWL_WATER_DEPTH, dt_int);

    if (((stand_requested != 0) || ((mode_keys->jump_mask & (u32)controlKeys) != 0U)) &&
        (ctrl->in_water_or_air == 0U) &&
        (jfgBoyB25ControlCeiling(obj, JFG_BOY_B25_CEIL_HEIGHT, JFG_BOY_B25_CEIL_RADIUS) != 0)) {
        jfgBoyB25Step16(obj, ctrl, JFG_BOY_B25_ANIM_STAND_CRAWL, 0.0f);
        ctrl->move_state = JFG_B25_STATE_GROUND;
        return;
    }

    jfgBoyB25Step14(obj, ctrl, 2, dt);
    jfgBoyB25ControlWalkingBack(
        obj,
        ctrl,
        &stick_mag,
        stick_yaw,
        JFG_BOY_B25_CRAWL_MAX,
        JFG_BOY_B25_CRAWL_MAX
    );

    if (ctrl->walking_back == 0U) {
        stick_mag = -stick_mag;
    } else {
        stick_yaw = (s16)((u16)stick_yaw + JFG_B25_ANGLE_HALF_TURN);
    }

    controlHalfTurn(
        &obj->rot_x,
        ctrl_raw,
        &stick_mag,
        &stick_yaw,
        JFG_B25_HALF_TURN_START_YAW,
        JFG_B25_HALF_TURN_STOP_YAW,
        &turned_half,
        gMod016_boycontrol_data_31
    );

    prev_fwd_vel = ctrl->forward_vel;
    ctrl->forward_vel = ((1.0f - Powerf(gMod016_boycontrol_data_32, dt_int)) * (stick_mag - prev_fwd_vel)) +
                        prev_fwd_vel;
    ctrl->facing_yaw = dAngle(ctrl->facing_yaw, stick_yaw, 1.0f - Powerf(gMod016_boycontrol_data_33, dt_int));
}
