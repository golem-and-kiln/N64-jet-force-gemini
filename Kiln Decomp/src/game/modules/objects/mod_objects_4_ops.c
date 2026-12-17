/* Vela physics integration, aim smoothing, ledge climbing/hanging, and water depth parameter updates. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b25.h"

static f32 girlB25ClampF32(f32 val, f32 min_val, f32 max_val) {
    if (val < min_val) {
        return min_val;
    }
    if (val > max_val) {
        return max_val;
    }
    return val;
}

static s16 girlB25ClampS16(s16 val, s16 min_val, s16 max_val) {
    if (val < min_val) {
        return min_val;
    }
    if (val > max_val) {
        return max_val;
    }
    return val;
}

static void girlB25TriggerGrabRun(OpaquePtr obj_raw, JfgGirlB25CtrlState *ctrl) {
    ctrl->knockback_timer = JFG_GIRL_B25_KNOCKBACK_TICKS;
    ctrl->knockback_vel_x = 2.0f * Sinf((u32)(s32)ctrl->aim_yaw);
    ctrl->knockback_vel_z = 2.0f * Cosf((s32)ctrl->aim_yaw);
    girlcontrol_step_16(obj_raw, ctrl, (s32)girlcontrol_step_15(ctrl), 0.0f);
    ctrl->move_state = JFG_B25_STATE_GROUND;
}

static void girlB25EnterAirFall(OpaquePtr obj_raw, const JfgB25ActorObj *obj, JfgGirlB25CtrlState *ctrl) {
    ctrl->jump_start_y = obj->pos.y;
    girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_B25_ANIM_FALL, 0.0f);
    ctrl->move_state = JFG_B25_STATE_AIR;
    ctrl->jump_boost_ready = 0;
}

void girlcontrol_step_18(f32 obj_raw_bits, OpaquePtr ctrl_raw, f32 dt) {
    JfgB25ActorObj *obj = jfgGirlB25ObjFromF32Bits(obj_raw_bits);
    JfgGirlB25CtrlState *ctrl = ctrl_raw;
    Vec3s inv_angles;
    Vec3f local_vel;
    s16 move_yaw;
    s16 strafe_yaw;
    f32 sin_move;
    f32 cos_move;
    f32 move_vx;
    f32 move_vz;
    f32 inv_dt;
    f32 delta_vx;
    f32 delta_vz;
    s32 ground_hit;

    obj->vel.y -= (1.0f - ctrl->hover_thrust) * (controlchr_gravity * dt);
    ctrl->prev_vel_y = obj->vel.y;

    if ((ctrl->move_state != JFG_B25_STATE_CRAWL) && (ctrl->move_state != JFG_B25_STATE_DEAD)) {
        f32 slope_z = ctrl->slope_z;
        f32 drag_excess = 0.0f;
        f32 slope_denom;

        if (slope_z < 0.0f) {
            drag_excess = -slope_z - gMod015_girlcontrol_data_87;
            if (drag_excess < 0.0f) {
                drag_excess = 0.0f;
            }
            if (gMod015_girlcontrol_data_88 < drag_excess) {
                drag_excess = gMod015_girlcontrol_data_88;
            }
            drag_excess *= JFG_GIRL_B25_SLOPE_DRAG_SCALE;
        }
        slope_denom = JFG_GIRL_B25_SLOPE_BASE_DENOM - drag_excess;
        ctrl->move_speed += controlchr_gravity * (slope_z / slope_denom) * dt;
    }

    ctrl->side_speed_08 = 0.0f;
    obj->rot_x = ctrl->aim_yaw;

    if ((ctrl->move_state == JFG_B25_STATE_SWIM) ||
        ((ctrl->move_state == JFG_B25_STATE_AIR) && (ctrl->hover_active != 0))) {
        move_yaw = ctrl->hover_yaw;
    } else {
        move_yaw = ctrl->aim_yaw;
    }
    if (ctrl->apply_platform_yaw != 0U) {
        move_yaw = ctrl->platform_yaw;
    }

    sin_move = Sinf((u32)(s32)move_yaw);
    cos_move = Cosf((s32)move_yaw);
    if (ctrl->move_state != JFG_B25_STATE_SPECIAL) {
        obj->vel.x = ctrl->move_speed * sin_move;
        obj->vel.z = ctrl->move_speed * cos_move;
    }

    strafe_yaw = (ctrl->apply_platform_yaw != 0U) ? ctrl->platform_yaw : ctrl->aim_yaw;
    obj->vel.x += ctrl->side_speed * Cosf((s32)strafe_yaw);
    obj->vel.z -= ctrl->side_speed * Sinf((u32)(s32)strafe_yaw);

    move_vx = obj->vel.x;
    move_vz = obj->vel.z;
    if (ctrl->knockback_timer != 0) {
        move_vx += ctrl->knockback_vel_x;
        move_vz += ctrl->knockback_vel_z;
    }

    if (disablejoy == 1) {
        f32 damp = gMod015_girlcontrol_data_89;

        move_vx *= damp;
        move_vz *= damp;
        if ((ctrl->move_speed < -JFG_GIRL_B25_VEL_MATCH_STEP) || (ctrl->move_speed > JFG_GIRL_B25_VEL_MATCH_STEP)) {
            ctrl->move_speed *= damp;
        } else {
            ctrl->move_speed = 0.0f;
        }
        if ((ctrl->side_speed_08 < -JFG_GIRL_B25_VEL_MATCH_STEP) || (ctrl->side_speed_08 > JFG_GIRL_B25_VEL_MATCH_STEP)) {
            ctrl->side_speed_08 *= damp;
        } else {
            ctrl->side_speed_08 = 0.0f;
        }
    }

    if (ctrl->robot_active != 0U) {
        sidekickpadMovePlayer(obj, ctrl_raw, (s32)dt);
    }
    if (ctrl->transformer_active != 0U) {
        transformerMovePlayer(obj, ctrl_raw, (s32)dt);
    }

    (void)objMoveXYZ(
        obj,
        (move_vx * dt) + ctrl->platform_delta.x,
        (obj->vel.y * dt) + ctrl->platform_delta.y,
        (move_vz * dt) + ctrl->platform_delta.z
    );

    if ((ctrl->move_state == JFG_B25_STATE_SWIM) && (ctrl->in_water != 0U)) {
        f32 water_y = ctrl->water_level;
        f32 pos_y = obj->pos.y;

        if (((water_y - gMod015_girlcontrol_bss_8) < pos_y) && (obj->vel.y < JFG_GIRL_B25_SWIM_UP_VEL_LIMIT)) {
            (void)objMoveXYZ(obj, 0.0f, (water_y - gMod015_girlcontrol_bss_9) - pos_y, 0.0f);
        }
    }

    inv_dt = 1.0f / dt;
    delta_vx = (obj->pos.x - ctrl->prev_pos.x) * inv_dt;
    delta_vz = (obj->pos.z - ctrl->prev_pos.z) * inv_dt;
    ground_hit = controlGroundHits(obj, ctrl_raw, dt);

    obj->vel.x = (obj->pos.x - ctrl->prev_pos.x) * inv_dt;
    obj->vel.y = (obj->pos.y - ctrl->prev_pos.y) * inv_dt;
    obj->vel.z = (obj->pos.z - ctrl->prev_pos.z) * inv_dt;

    if (((ctrl->no_jump != 0U) && (obj->vel.y > 0.0f)) ||
        ((ctrl->platform_obj != NULL) && (ctrl->track_mask != 0U))) {
        obj->vel.y = 0.0f;
    }

    inv_angles.x = (s16)(-((ctrl->apply_platform_yaw != 0U) ? ctrl->platform_yaw : ctrl->aim_yaw));
    inv_angles.y = (s16)(-obj->rot_y);
    inv_angles.z = (s16)(-obj->rot_z);
    local_vel.x = delta_vx;
    local_vel.y = 0.0f;
    local_vel.z = delta_vz;
    mathOneFloatYPR(&inv_angles.x, &local_vel);

    if (ctrl->knockback_timer != 0) {
        ctrl->knockback_timer = (s8)(ctrl->knockback_timer - (s32)dt);
        if (ctrl->knockback_timer < 0) {
            ctrl->knockback_timer = 0;
        }
    } else {
        f32 diff_fwd = ctrl->move_speed - local_vel.z;
        f32 diff_side;

        if (diff_fwd > JFG_GIRL_B25_VEL_MATCH_STEP) {
            ctrl->move_speed -= (diff_fwd - JFG_GIRL_B25_VEL_MATCH_STEP);
        }
        if (diff_fwd < -JFG_GIRL_B25_VEL_MATCH_STEP) {
            ctrl->move_speed -= (diff_fwd + JFG_GIRL_B25_VEL_MATCH_STEP);
        }

        diff_side = ctrl->side_speed_08 - local_vel.x;
        if (diff_side > JFG_GIRL_B25_VEL_MATCH_STEP) {
            ctrl->side_speed_08 -= (diff_side - JFG_GIRL_B25_VEL_MATCH_STEP);
        }
        if (diff_side < -JFG_GIRL_B25_VEL_MATCH_STEP) {
            ctrl->side_speed_08 -= (diff_side + JFG_GIRL_B25_VEL_MATCH_STEP);
        }
    }

    if (ground_hit != 0) {
        ctrl->move_speed = girlB25ClampF32(ctrl->move_speed, -JFG_GIRL_B25_FWD_CLAMP, JFG_GIRL_B25_FWD_CLAMP);
        ctrl->side_speed_08 = girlB25ClampF32(ctrl->side_speed_08, -JFG_GIRL_B25_FWD_CLAMP, JFG_GIRL_B25_FWD_CLAMP);
        ctrl->side_speed = girlB25ClampF32(ctrl->side_speed, -JFG_GIRL_B25_STRAFE_CLAMP, JFG_GIRL_B25_STRAFE_CLAMP);
        ctrl->ground_hit_flag = 1;
    } else {
        ctrl->ground_hit_flag = 0;
    }
}

void girlcontrol_step_19(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 dt_frames) {
    const JfgB25ActorObj *obj = obj_raw;
    JfgGirlB25CtrlState *ctrl = ctrl_raw;
    s16 target_pitch = 0;
    s16 target_yaw = 0;
    s16 lag_pitch = 0;
    s16 lag_yaw = 0;
    s32 step;

    if ((ctrl->move_state != JFG_B25_STATE_DEAD) && (ctrl->move_state != JFG_B25_STATE_CRAWL)) {
        target_pitch = girlB25ClampS16(
            (s16)(ctrl->aim_world_pitch - obj->rot_y),
            (s16)(-JFG_GIRL_B25_AIM_PITCH_LIMIT),
            (s16)JFG_GIRL_B25_AIM_PITCH_LIMIT
        );
        target_yaw = girlB25ClampS16(
            (s16)(ctrl->aim_world_yaw - obj->rot_x),
            (s16)(-JFG_GIRL_B25_AIM_YAW_LIMIT),
            (s16)JFG_GIRL_B25_AIM_YAW_LIMIT
        );
    }

    for (step = 0; step < dt_frames; step++) {
        ctrl->aim_pitch_cur = (s16)(ctrl->aim_pitch_cur + ((s32)(target_pitch - ctrl->aim_pitch_cur) >> 2));
        ctrl->aim_yaw_cur = (s16)(ctrl->aim_yaw_cur + ((s32)(target_yaw - ctrl->aim_yaw_cur) >> 2));
    }

    if ((ctrl->aim_lag_timer > 0) && (ctrl->move_state != JFG_B25_STATE_DEAD)) {
        f32 pitch_f;
        f32 yaw_f;

        ctrl->aim_lag_timer = (s8)(ctrl->aim_lag_timer - dt_frames);
        lag_pitch = ctrl->aim_pitch_target;
        pitch_f = (f32)lag_pitch;
        if (pitch_f < gMod015_girlcontrol_data_90) {
            lag_pitch = (s16)(-JFG_GIRL_B25_LAG_PITCH_LIMIT);
            pitch_f = (f32)lag_pitch;
        }
        if (gMod015_girlcontrol_data_91 < pitch_f) {
            lag_pitch = (s16)JFG_GIRL_B25_LAG_PITCH_LIMIT;
        }

        lag_yaw = ctrl->aim_yaw_target;
        yaw_f = (f32)lag_yaw;
        if (yaw_f < gMod015_girlcontrol_data_92) {
            lag_yaw = (s16)(-JFG_GIRL_B25_LAG_YAW_LIMIT);
            yaw_f = (f32)lag_yaw;
        }
        if (gMod015_girlcontrol_data_93 < yaw_f) {
            lag_yaw = (s16)JFG_GIRL_B25_LAG_YAW_LIMIT;
        }
    }

    for (step = 0; step < dt_frames; step++) {
        ctrl->aim_pitch_lag = (s16)(ctrl->aim_pitch_lag + ((s32)(lag_pitch - ctrl->aim_pitch_lag) >> 4));
        ctrl->aim_yaw_lag = (s16)(ctrl->aim_yaw_lag + ((s32)(lag_yaw - ctrl->aim_yaw_lag) >> 4));
    }

    if (ctrl->fire_hold_timer != 0) {
        s16 out_pitch = ctrl->aim_pitch_cur;
        s16 out_yaw = ctrl->aim_yaw_cur;

        if (ctrl->bob_phase != 0) {
            u32 sin_angle = (u32)(s32)(s16)((u16)(u8)ctrl->bob_phase << 12);
            s32 bob_offset = (s32)((u32)(s32)ctrl->bob_amp * (u32)mathSin(sin_angle)) >> 8;

            out_pitch = (s16)(out_pitch + bob_offset);
        }
        girlcontrol_step_10(out_pitch, out_yaw, ctrl->aim_pitch_lag, ctrl->aim_yaw_lag);
    }
}

void girlcontrol_step_20(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 dt) {
    JfgB25ActorObj *obj = obj_raw;
    JfgGirlB25CtrlState *ctrl = ctrl_raw;
    s32 dt_int = (s32)dt;
    s8 turn_steps;

    ctrl->move_speed = 0.0f;
    ctrl->side_speed = 0.0f;
    ctrl->side_speed_08 = 0.0f;
    obj->vel.x = 0.0f;
    obj->vel.z = 0.0f;

    turn_steps = ctrl->ledge_turn_steps;
    if (turn_steps > 0) {
        s32 rem_steps = (s32)turn_steps - dt_int;

        if (rem_steps >= 0) {
            ctrl->ledge_turn_steps = (s8)rem_steps;
            turn_steps = ctrl->ledge_turn_steps;
            ctrl->aim_yaw = (s16)(ctrl->aim_yaw - (ctrl->ledge_yaw_step * dt_int));
        } else {
            s32 yaw_delta = (s32)ctrl->ledge_yaw_step * (s32)turn_steps;

            ctrl->ledge_turn_steps = 0;
            turn_steps = 0;
            ctrl->aim_yaw = (s16)(ctrl->aim_yaw - yaw_delta);
        }
        if (turn_steps == 0) {
            obj->vel.y = 0.0f;
            ctrl->zero_gravity = 1;
            controlMakeGravity(ctrl_raw);
            girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_B25_ANIM_LEDGE_START, 0.0f);
        }
    } else {
        s8 move_steps = ctrl->ledge_move_steps;

        if ((move_steps > 0) && (turn_steps == 0)) {
            s32 rem_move = (s32)move_steps - dt_int;

            if (rem_move >= 0) {
                ctrl->ledge_move_steps = (s8)rem_move;
                ctrl->move_speed = ctrl->ledge_fwd_vel;
                ctrl->side_speed = ctrl->ledge_side_vel;
            } else {
                f32 move_steps_f = (f32)move_steps;

                ctrl->ledge_move_steps = 0;
                ctrl->move_speed = (ctrl->ledge_fwd_vel * move_steps_f) / dt;
                ctrl->side_speed = (ctrl->ledge_side_vel * move_steps_f) / dt;
            }
            if (ctrl->ledge_move_steps == 0) {
                ctrl->zero_gravity = 0;
                controlMakeGravity(ctrl_raw);
            }
        }
    }

    if (ctrl->ledge_hold_flag == 0) {
        ctrl->zero_gravity = 0;
        controlMakeGravity(ctrl_raw);
        girlB25EnterAirFall(obj_raw, obj, ctrl);
    } else if (ctrl->ledge_move_steps == 0) {
        if ((ctrl->track_seg->floor_mask & ctrl->track_mask) != 0U) {
            girlB25TriggerGrabRun(obj_raw, ctrl);
            ctrl->jump_boost_ready = 0;
        } else if ((ctrl->track_seg->wall_mask & ctrl->track_mask) != 0U) {
            ctrl->move_state = JFG_B25_STATE_GRAB;
        }
    }
}

void girlcontrol_step_21(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 stick_mag, s16 stick_yaw, f32 dt) {
    JfgB25ActorObj *obj = obj_raw;
    JfgGirlB25CtrlState *ctrl = ctrl_raw;
    const JfgB25ControlModeKeys *mode_keys = jfgB25GetControlModeKeys();
    f32 cos_stick;
    f32 cos_facing;
    f32 sin_facing;
    f32 sin_stick;
    f32 dir_dot;
    s8 ready;

    ctrl->move_speed = 0.0f;
    ctrl->side_speed = 0.0f;
    ctrl->side_speed_08 = 0.0f;
    obj->vel.x = 0.0f;
    obj->vel.z = 0.0f;

    if ((ctrl->track_seg->floor_mask & ctrl->track_mask) != 0U) {
        girlB25TriggerGrabRun(obj_raw, ctrl);
        return;
    }

    if (stick_mag == 0.0f) {
        ctrl->ledge_move_steps = 1;
    }

    cos_stick = Cosf((s32)stick_yaw);
    cos_facing = Cosf((s32)ctrl->aim_yaw);
    sin_facing = Sinf((u32)(s32)ctrl->aim_yaw);
    sin_stick = Sinf((u32)(s32)stick_yaw);
    ready = ctrl->ledge_move_steps;
    dir_dot = (sin_stick * sin_facing) + (cos_facing * cos_stick);

    if (((ready != 0) && (stick_mag > JFG_GIRL_B25_STICK_CLIMB_THRESH) && (gMod015_girlcontrol_data_94 < dir_dot)) ||
        ((mode_keys->jump_mask & (u32)controlDkeys) != 0U)) {
        obj->vel.y = sqrtf(2.0f * controlchr_gravity * (ctrl->ledge_top_y - obj->pos.y)) +
                     (1.0f + (0.5f * controlchr_gravity * dt));
        ctrl->move_speed = -1.0f;
        girlcontrol_step_16(obj_raw, ctrl_raw, JFG_GIRL_B25_ANIM_LEDGE_CLIMB, 0.0f);
        ctrl->move_state = JFG_B25_STATE_LEDGE_UP;
        return;
    }

    if (((ready != 0) && (stick_mag > JFG_GIRL_B25_STICK_CLIMB_THRESH) && (dir_dot < gMod015_girlcontrol_data_95)) ||
        ((mode_keys->action_mask & (u32)controlDkeys) != 0U) ||
        ((ctrl->track_seg->wall_mask & ctrl->track_mask) == 0U)) {
        girlB25EnterAirFall(obj_raw, obj, ctrl);
    }
}

void girlcontrol_step_22(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 dt_frames) {
    JfgGirlB25CtrlState *ctrl = ctrl_raw;

    (void)dt_frames;
    if ((ctrl->track_seg->floor_mask & ctrl->track_mask) != 0U) {
        girlcontrol_step_16(obj_raw, ctrl_raw, (s32)girlcontrol_step_15(ctrl_raw), 0.0f);
        ctrl->move_state = JFG_B25_STATE_GROUND;
    }
}

void girlcontrol_step_23(OpaquePtr ctrl_raw) {
    const JfgGirlB25CtrlState *ctrl = ctrl_raw;
    f32 base_offset = ctrl->scale_factor_138 * -10.0f;

    gMod015_girlcontrol_bss_8 = base_offset + 44.0f;
    gMod015_girlcontrol_bss_9 = base_offset + 44.5f;
    gMod015_girlcontrol_bss_10 = base_offset + 45.0f;
    jfgGirlB25SetBss11F32(base_offset + 50.0f);
}
