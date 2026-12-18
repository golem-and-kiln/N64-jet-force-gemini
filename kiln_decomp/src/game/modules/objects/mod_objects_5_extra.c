/* Juno ledge climb, hang, slide-recover, and pull-up state handlers (mod_objects_5_extra). */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b27.h"

static void boyEnterFloorSlide(s32 *obj_raw, s32 *ctrl_raw, JfgBoyB27Ctrl *ctrl) {
    ctrl->slide_timer = JFG_BOY_B27_SLIDE_TIMER_TICKS;
    ctrl->slide_vel_x = JFG_BOY_B27_SLIDE_IMPULSE_SCALE * Sinf((u32)(s32)ctrl->facing_yaw);
    ctrl->slide_vel_z = JFG_BOY_B27_SLIDE_IMPULSE_SCALE * Cosf((s32)ctrl->facing_yaw);
    boycontrol_step_16(obj_raw, ctrl_raw, boycontrol_step_15(ctrl_raw), 0.0f);
    ctrl->move_state = JFG_BOY_B27_STATE_IDLE;
}

static void boyEnterFallState(
    s32 *obj_raw,
    s32 *ctrl_raw,
    const JfgBoyB27Object *obj,
    JfgBoyB27Ctrl *ctrl
) {
    ctrl->fall_start_y = obj->pos.y;
    boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_FALL, 0.0f);
    ctrl->move_state = JFG_BOY_B27_STATE_FALL;
    ctrl->fall_anim_flag = 0;
}

void boycontrol_step_22(s32 *obj_raw, s32 *ctrl_raw, f32 dt) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    s32 dt_int = (s32)dt;
    s8 turn_steps;

    ctrl->forward_vel = 0.0f;
    ctrl->side_vel = 0.0f;
    ctrl->vel_z_08 = 0.0f;
    obj->vel.x = 0.0f;
    obj->vel.z = 0.0f;

    turn_steps = ctrl->hang_turn_steps_579;
    if (turn_steps > 0) {
        s32 rem_turn = (s32)turn_steps - dt_int;

        if (rem_turn >= 0) {
            ctrl->hang_turn_steps_579 = (s8)rem_turn;
            turn_steps = ctrl->hang_turn_steps_579;
            ctrl->facing_yaw = (s16)(ctrl->facing_yaw - (ctrl->hang_yaw_step_17C * dt_int));
        } else {
            ctrl->facing_yaw = (s16)(ctrl->facing_yaw - (ctrl->hang_yaw_step_17C * turn_steps));
            ctrl->hang_turn_steps_579 = 0;
            turn_steps = 0;
        }

        if (turn_steps == 0) {
            obj->vel.y = 0.0f;
            ctrl->zero_gravity = 1;
            controlMakeGravity(ctrl_raw);
            boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_LEDGE_GRAB, 0.0f);
        }
    } else {
        s8 move_steps = ctrl->hang_move_steps_578;

        if (move_steps > 0) {
            s32 rem_move = (s32)move_steps - dt_int;

            if (turn_steps == 0) {
                if (rem_move >= 0) {
                    ctrl->hang_move_steps_578 = (s8)rem_move;
                    ctrl->forward_vel = ctrl->hang_vel_x_170;
                    ctrl->side_vel = ctrl->hang_vel_z_174;
                } else {
                    f32 rem_f = (f32)move_steps;

                    ctrl->hang_move_steps_578 = 0;
                    ctrl->forward_vel = (ctrl->hang_vel_x_170 * rem_f) / dt;
                    ctrl->side_vel = (ctrl->hang_vel_z_174 * rem_f) / dt;
                }

                if (ctrl->hang_move_steps_578 == 0) {
                    ctrl->zero_gravity = 0;
                    controlMakeGravity(ctrl_raw);
                }
            }
        }
    }

    if (ctrl->can_hang_184 == 0) {
        ctrl->zero_gravity = 0;
        controlMakeGravity(ctrl_raw);
        boyEnterFallState(obj_raw, ctrl_raw, obj, ctrl);
    } else if (ctrl->hang_move_steps_578 == 0) {
        if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) {
            boyEnterFloorSlide(obj_raw, ctrl_raw, ctrl);
            ctrl->fall_anim_flag = 0;
        } else if ((ctrl->rig->wall_mask & ctrl->rig_active_mask) != 0U) {
            ctrl->move_state = JFG_BOY_B27_STATE_SLIDE;
        }
    }
}

void boycontrol_step_23(s32 *obj_raw, s32 *ctrl_raw, f32 stick_mag, s16 stick_yaw, f32 dt) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    const JfgBoyB27ModeKeyTable *mode_keys = jfgBoyB27GetModeKeys();
    f32 cos_stick;
    f32 cos_facing;
    f32 sin_facing;
    f32 sin_stick;
    f32 stick_dot;
    s8 can_climb;
    s32 climb_from_stick;
    s32 drop_from_stick;

    ctrl->forward_vel = 0.0f;
    ctrl->vel_z_08 = 0.0f;
    ctrl->side_vel = 0.0f;
    obj->vel.x = 0.0f;
    obj->vel.z = 0.0f;

    if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) {
        boyEnterFloorSlide(obj_raw, ctrl_raw, ctrl);
        return;
    }

    if (stick_mag == 0.0f) {
        ctrl->hang_move_steps_578 = 1;
    }

    cos_stick = Cosf((s32)stick_yaw);
    cos_facing = Cosf((s32)ctrl->facing_yaw);
    sin_facing = Sinf((u32)(s32)ctrl->facing_yaw);
    sin_stick = Sinf((u32)(s32)stick_yaw);
    stick_dot = (sin_stick * sin_facing) + (cos_facing * cos_stick);

    can_climb = ctrl->hang_move_steps_578;
    climb_from_stick = (can_climb != 0) &&
                       (stick_mag > JFG_BOY_B27_HANG_STICK_MIN) &&
                       (gMod016_boycontrol_data_105 < stick_dot);
    if (climb_from_stick || ((mode_keys->jump_key & (u32)controlDkeys) != 0U)) {
        obj->vel.y = sqrtf(2.0f * controlchr_gravity * (ctrl->hang_top_y_178 - obj->pos.y)) +
                     (1.0f + (0.5f * controlchr_gravity * dt));
        ctrl->forward_vel = -1.0f;
        boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_LEDGE_PULL_UP, 0.0f);
        ctrl->move_state = JFG_BOY_B27_STATE_HANG;
        return;
    }

    drop_from_stick = (can_climb != 0) &&
                      (stick_mag > JFG_BOY_B27_HANG_STICK_MIN) &&
                      (stick_dot < gMod016_boycontrol_data_106);
    if (drop_from_stick ||
        ((mode_keys->action_key & (u32)controlDkeys) != 0U) ||
        ((ctrl->rig->wall_mask & ctrl->rig_active_mask) == 0U)) {
        boyEnterFallState(obj_raw, ctrl_raw, obj, ctrl);
    }
}

void boycontrol_step_24(s32 *obj_raw, s32 *ctrl_raw, s32 unused_dt) {
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);

    (void)unused_dt;

    if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) {
        boycontrol_step_16(obj_raw, ctrl_raw, boycontrol_step_15(ctrl_raw), 0.0f);
        ctrl->move_state = JFG_BOY_B27_STATE_IDLE;
    }
}

void boycontrol_step_25(s32 *obj_raw, s32 *ctrl_raw, s32 unused_arg2, s32 unused_arg3, f32 dt) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    s32 dt_int = (s32)dt;
    s8 steps;

    (void)unused_arg2;
    (void)unused_arg3;

    ctrl->forward_vel = 0.0f;
    ctrl->vel_z_08 = 0.0f;
    ctrl->side_vel = 0.0f;
    obj->vel.x = 0.0f;
    obj->vel.z = 0.0f;

    if (obj->anim_id != JFG_BOY_B27_ANIM_LEDGE_GRAB) {
        boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_LEDGE_GRAB, 0.0f);
    }

    steps = ctrl->hang_move_steps_578;
    if (steps != 0) {
        s32 rem_steps = (s32)steps - dt_int;

        if (rem_steps >= 0) {
            obj->vel.x = ctrl->hang_vel_x_170;
            obj->vel.z = ctrl->hang_vel_z_174;
            ctrl->hang_move_steps_578 = (s8)rem_steps;
            ctrl->facing_yaw = (s16)(ctrl->facing_yaw - (ctrl->hang_yaw_step_17C * dt_int));
        } else if (steps > 0) {
            f32 rem_f = (f32)steps;

            obj->vel.x = (ctrl->hang_vel_x_170 * rem_f) / dt;
            obj->vel.z = (ctrl->hang_vel_z_174 * rem_f) / dt;
            ctrl->facing_yaw = (s16)(ctrl->facing_yaw - (ctrl->hang_yaw_step_17C * ctrl->hang_move_steps_578));
            ctrl->hang_move_steps_578 = 0;
        }
    } else if ((ctrl->rig->wall_mask & ctrl->rig_active_mask) != 0U) {
        boycontrol_step_16(obj_raw, ctrl_raw, JFG_BOY_B27_ANIM_LEDGE_CLIMB, 0.0f);
        ctrl->move_state = JFG_BOY_B27_STATE_SLIDE;
        ctrl->fall_start_y = ctrl->hang_top_y_178;
        obj->vel.y = 0.0f;
        ctrl->jet_active_mask = 0;
        ctrl->jet_locked_14B = 0;
        ctrl->jet_fuel_594 = 0.0f;
    } else if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) {
        ctrl->move_state = JFG_BOY_B27_STATE_IDLE;
        boycontrol_step_16(obj_raw, ctrl_raw, boycontrol_step_15(ctrl_raw), 0.0f);
    } else if ((ctrl->hand_probe_y_4AC < ctrl->hang_top_y_178) || (ctrl->no_grab_533 != 0U)) {
        boyEnterFallState(obj_raw, ctrl_raw, obj, ctrl);
    }
}
