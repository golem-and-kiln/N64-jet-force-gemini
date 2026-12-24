/* Lupus (dog) aiming, animation state selection, frame advancement, and physics integration. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b30.h"

static void dogUpdateAimOrientation(
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj,
    Wave8ModsObjectsJfgDogCtrlState *ctrl,
    s16 target_yaw,
    s16 target_pitch,
    f32 damp_rate,
    s32 frames
) {
    f32 aim_blend = 1.0f - Powerf(damp_rate, frames);
    s16 cur_yaw;
    s16 head_yaw;
    s16 head_pitch;

    ctrl->aim_pitch_smoothed = dAngle(ctrl->aim_pitch_smoothed, target_pitch, aim_blend);
    target_pitch = (s16)(target_pitch + ctrl->aim_pitch_bias);
    ctrl->aim_yaw_lag = dAngle(ctrl->aim_yaw_lag, target_yaw, aim_blend);
    ctrl->aim_pitch_lag = dAngle(ctrl->aim_pitch_lag, target_pitch, aim_blend);
    ctrl->aim_yaw_cur = dAngle(ctrl->aim_yaw_cur, target_yaw, aim_blend);
    ctrl->aim_pitch_cur = dAngle(ctrl->aim_pitch_cur, target_pitch, aim_blend);

    cur_yaw = ctrl->aim_yaw_cur;
    ctrl->aim_world_yaw = (s16)(cur_yaw + actor_obj->rot_x);
    ctrl->aim_world_pitch = (s16)(ctrl->aim_pitch_cur + actor_obj->rot_y);
    ctrl->aim_world_yaw_prev = ctrl->aim_world_yaw;
    ctrl->aim_world_pitch_prev = ctrl->aim_world_pitch;

    head_yaw = cur_yaw;
    head_pitch = ctrl->aim_pitch_cur;
    if (ctrl->osc_timer != 0) {
        s16 osc_angle = (s16)((u16)(u8)ctrl->osc_timer << 12);
        head_pitch = (s16)(head_pitch + (((s32)ctrl->osc_amp * mathSin((u32)(s32)osc_angle)) >> 8));
    }

    dogcontrol_step_11(ctrl->aim_pitch_lag, ctrl->aim_yaw_lag);
    jfgDogStep10(ctrl, (s16)(-actor_obj->rot_z), head_pitch, head_yaw);
}

static s16 dogSelectIdleFidgetAnim(const Wave8ModsObjectsJfgDogCtrlState *ctrl) {
    if ((ctrl->fade_block_1FA != 0U) || (ctrl->fade_block_1F9 != 0U) || (ctrl->fade_block_198 != 0U)) {
        return JFG_DOG_ANIM_FIDGET_BASE;
    }
    return (s16)mathRnd(JFG_DOG_ANIM_FIDGET_BASE, JFG_DOG_ANIM_FIDGET_MAX);
}

void dogcontrol_step_12(
    f32 *actor_obj_raw,
    f32 *ctrl_raw,
    s32 unused_mag,
    s32 unused_yaw,
    f32 dt
) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = (void *)actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    s32 frames;
    s16 target_yaw = 0;
    s16 target_pitch = 0;

    (void)unused_mag;
    (void)unused_yaw;

    ctrl->turn_anim_state = 0;
    ctrl->apply_platform_yaw = 0U;

    if ((((u32)controlKeys & JFG_DOG_KEY_AIM_HOLD) == 0U) && (gMod017_dogcontrol_bss_5 == 0)) {
        ctrl->move_state = (u8)JFG_DOG_STATE_GROUND;
        ctrl->facing_yaw = (s16)(ctrl->facing_yaw - JFG_DOG_AIM_YAW_OFFSET);
        actor_obj->rot_x = (s16)(actor_obj->rot_x - JFG_DOG_AIM_YAW_OFFSET);
        ctrl->aim_yaw_cur = (s16)(ctrl->aim_yaw_cur + JFG_DOG_AIM_YAW_OFFSET);
        ctrl->aim_exit_yaw = (s16)(JFG_DOG_YAW_HALF_TURN - actor_obj->rot_x);
        return;
    }

    jfgDogStep5(actor_obj, ctrl, dt);

    frames = (s32)dt;
    ctrl->forward_vel *= Powerf(gMod017_dogcontrol_data_50, frames);
    if ((gMod017_dogcontrol_data_51 < ctrl->forward_vel) &&
        (ctrl->forward_vel < gMod017_dogcontrol_data_52)) {
        ctrl->forward_vel = 0.0f;
    }

    if (gMod017_dogcontrol_bss_5 == 0) {
        jfgDogControlGetManualAim(
            actor_obj,
            ctrl,
            JFG_DOG_AIM_H_RANGE,
            JFG_DOG_AIM_H_RANGE,
            JFG_DOG_AIM_V_MIN,
            JFG_DOG_AIM_V_MAX,
            &target_yaw,
            &target_pitch,
            dt
        );
        target_yaw = (s16)(target_yaw - JFG_DOG_AIM_YAW_OFFSET);
    } else {
        target_yaw = ctrl->aim_yaw_lag;
        target_pitch = (s16)(ctrl->aim_pitch_lag - ctrl->aim_pitch_bias);
    }

    dogUpdateAimOrientation(actor_obj, ctrl, target_yaw, target_pitch, gMod017_dogcontrol_data_53, frames);
}

void dogcontrol_step_13(
    f32 *actor_obj_raw,
    f32 *ctrl_raw,
    s32 unused_mag,
    s32 unused_yaw,
    f32 dt
) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = (void *)actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    const Wave8ModsObjectsJfgDogCharState *char_state = jfgDogGetGameCharacter(ctrl->player_id, ctrl->char_slot);
    const Wave8ModsObjectsJfgDogControlModeKeys *mode_keys = jfgDogGetControlModeKeys();
    s32 frames;
    s16 target_yaw = 0;
    s16 target_pitch = 0;

    (void)unused_mag;
    (void)unused_yaw;

    ctrl->turn_anim_state = 0;
    ctrl->apply_platform_yaw = 0U;

    if ((((u32)controlKeys & JFG_DOG_KEY_AIM_HOLD) == 0U) && (gMod017_dogcontrol_bss_5 == 0)) {
        ctrl->move_state = (u8)JFG_DOG_STATE_GROUND;
        ctrl->aim_exit_yaw = (s16)(JFG_DOG_YAW_HALF_TURN - actor_obj->rot_x);
        return;
    }

    jfgDogStep5(actor_obj, ctrl, dt);

    if ((frontGetTargetControl((s32)ctrl->player_id) != 0U) &&
        (char_state->current_weapon != JFG_DOG_WEAPON_SNIPER) &&
        (((mode_keys->zoom_in_key | mode_keys->zoom_out_key) & (u32)controlKeys) != 0U)) {
        f32 speed_step = (ctrl->ground_contact != 0)
            ? (gMod017_dogcontrol_data_54 * dt)
            : (gMod017_dogcontrol_data_55 * dt);

        if ((mode_keys->zoom_in_key & (u32)controlKeys) != 0U) {
            ctrl->forward_vel -= speed_step;
            if (ctrl->forward_vel < JFG_DOG_AIM_BACK_VEL_MIN) {
                ctrl->forward_vel = JFG_DOG_AIM_BACK_VEL_MIN;
            }
        } else {
            ctrl->forward_vel += speed_step;
            if (ctrl->forward_vel > JFG_DOG_AIM_FWD_VEL_MAX) {
                ctrl->forward_vel = JFG_DOG_AIM_FWD_VEL_MAX;
            }
        }
        frames = (s32)dt;
    } else {
        frames = (s32)dt;
        ctrl->forward_vel *= Powerf(gMod017_dogcontrol_data_56, frames);
        if ((gMod017_dogcontrol_data_57 < ctrl->forward_vel) &&
            (ctrl->forward_vel < gMod017_dogcontrol_data_58)) {
            ctrl->forward_vel = 0.0f;
        }
    }

    if (gMod017_dogcontrol_bss_5 == 0) {
        if (jfgDogControlGetManualAim(
                actor_obj,
                ctrl,
                JFG_DOG_AIM_H_RANGE,
                JFG_DOG_AIM_H_RANGE,
                JFG_DOG_AIM_V_MIN,
                JFG_DOG_AIM_V_MAX,
                &target_yaw,
                &target_pitch,
                dt
            ) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->zoom_factor);
        }
    } else {
        target_yaw = ctrl->aim_yaw_lag;
        target_pitch = (s16)(ctrl->aim_pitch_lag - ctrl->aim_pitch_bias);
    }

    dogUpdateAimOrientation(actor_obj, ctrl, target_yaw, target_pitch, gMod017_dogcontrol_data_59, frames);
}

s16 dogcontrol_step_14(f32 *ctrl_raw, f32 *out_anim_phase) {
    const Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    f32 abs_fwd = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    f32 abs_side = (ctrl->side_vel < 0.0f) ? -ctrl->side_vel : ctrl->side_vel;
    f32 max_speed = (abs_fwd < abs_side) ? abs_side : abs_fwd;

    if (max_speed < gMod017_dogcontrol_data_60) {
        *out_anim_phase = 0.0f;
        return dogSelectIdleFidgetAnim(ctrl);
    }

    if (ctrl->walking_back != 0U) {
        return JFG_DOG_ANIM_WALK_BACK;
    }
    if (max_speed > JFG_DOG_RUN_SPEED_THRESH) {
        return JFG_DOG_ANIM_RUN;
    }
    if (max_speed > JFG_DOG_WALK_SPEED_THRESH) {
        return JFG_DOG_ANIM_WALK;
    }
    return JFG_DOG_ANIM_IDLE;
}

void dogcontrol_step_15(OpaquePtr actor_obj_raw, f32 *ctrl_raw, s32 anim_state, s32 anim_phase_bits) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    const JfgDogAnimEntry *anim_map = jfgDogGetAnimMapTable();
    u8 target_anim;

    if (ctrl->target_lock_flag != 0) {
        target_anim = anim_map[anim_state].lock_heavy_anim;
    } else if (controlPlayerGunWeight(ctrl) != 0) {
        target_anim = anim_map[anim_state].heavy_anim;
    } else {
        target_anim = anim_map[anim_state].light_anim;
    }

    if ((s32)target_anim != (s32)actor_obj->anim_id) {
        objAnimSetMove(actor_obj, (s8)target_anim, jfgDogS32BitsToF32(anim_phase_bits));
        gMod017_dogcontrol_bss_3 += 1;
    }
}

void dogcontrol_step_16(OpaquePtr actor_obj_raw, f32 *ctrl_raw, s32 unused_arg, f32 dt) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    f32 abs_fwd = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    f32 abs_side = (ctrl->side_vel < 0.0f) ? -ctrl->side_vel : ctrl->side_vel;
    f32 max_speed = (abs_fwd < abs_side) ? abs_side : abs_fwd;
    s8 cur_anim = actor_obj->anim_id;
    s32 next_anim = (s32)cur_anim;
    f32 cur_frame = actor_obj->anim_frame;
    f32 anim_phase = cur_frame;
    f32 prev_frame = cur_frame;
    s8 char_slot = ctrl->char_slot;
    f32 anim_speed = jfgDogGetAnimSpeed(char_slot, cur_anim);

    (void)unused_arg;

    switch ((s32)cur_anim) {
    case 0:
    case 1:
    case 2:
    case 3:
        anim_speed *= max_speed;
        next_anim = (s32)jfgDogStep14(ctrl, &anim_phase);
        break;

    case 6:
        if ((char_slot == JFG_DOG_CHAR_ALT_FORM) && (prev_frame == 1.0f)) {
            f32 swim_thresh = gMod017_dogcontrol_data_61;
            if ((swim_thresh < max_speed) || (swim_thresh < actor_obj->vel.y)) {
                next_anim = JFG_DOG_ANIM_SWIM_MOVE;
            } else {
                next_anim = JFG_DOG_ANIM_SWIM_IDLE;
            }
        }
        break;

    case 7:
        if (gMod017_dogcontrol_bss_4 != 0) {
            next_anim = (s32)jfgDogStep14(ctrl, &anim_phase);
            anim_phase = 0.0f;
        }
        break;

    case 8:
        if (ctrl->turn_anim_state == 0) {
            next_anim = JFG_DOG_ANIM_IDLE;
            anim_phase = 0.0f;
        }
        break;

    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 18:
        if (gMod017_dogcontrol_data_62 < max_speed) {
            next_anim = (s32)jfgDogStep14(ctrl, &anim_phase);
            anim_phase = JFG_DOG_ANIM_PHASE_QUARTER;
        } else if ((prev_frame + (anim_speed * dt)) > 1.0f) {
            if ((ctrl->fade_block_1FA != 0U) ||
                (ctrl->fade_block_1F9 != 0U) ||
                (ctrl->fade_block_198 != 0U)) {
                actor_obj->anim_id = -1;
                next_anim = JFG_DOG_ANIM_FIDGET_BASE;
            } else {
                next_anim = mathRnd(JFG_DOG_ANIM_FIDGET_BASE, JFG_DOG_ANIM_FIDGET_MAX);
            }
            anim_phase = 0.0f;
        }
        break;

    case 14:
        if (gMod017_dogcontrol_data_63 < prev_frame) {
            next_anim = JFG_DOG_ANIM_IDLE;
            anim_phase = JFG_DOG_ANIM_PHASE_QUARTER;
        }
        break;

    case 20:
        {
            f32 swim_thresh = gMod017_dogcontrol_data_65;
            anim_speed *= max_speed;
            if ((max_speed < swim_thresh) && (actor_obj->vel.y < swim_thresh)) {
                next_anim = JFG_DOG_ANIM_SWIM_IDLE;
            }
        }
        break;

    case 21:
        {
            f32 swim_thresh = gMod017_dogcontrol_data_64;
            if ((swim_thresh < max_speed) || (swim_thresh < actor_obj->vel.y)) {
                next_anim = JFG_DOG_ANIM_SWIM_MOVE;
            }
        }
        break;

    case 22:
        if ((ctrl->transformer_active == 0U) && (ctrl->pad_active == 0U)) {
            next_anim = (s32)jfgDogStep14(ctrl, &anim_phase);
            anim_phase = 0.0f;
        }
        break;

    case 25:
    case 26:
        if ((gMod017_dogcontrol_data_66 < abs_side) && (abs_side < gMod017_dogcontrol_data_67)) {
            next_anim = (s32)jfgDogStep14(ctrl, &anim_phase);
        }
        break;

    case 27:
        if (gMod017_dogcontrol_data_68 < prev_frame) {
            next_anim = JFG_DOG_ANIM_SWIM_IDLE;
            anim_phase = JFG_DOG_ANIM_PHASE_QUARTER;
        }
        break;

    default:
        break;
    }

    objAnimDframe(actor_obj, anim_speed, dt);
    charAnimSoundTick(actor_obj, prev_frame, anim_speed);
    jfgDogStep2(actor_obj, ctrl, prev_frame, anim_speed);
    jfgDogStep15(actor_obj, ctrl, next_anim, anim_phase);
}

static f32 dogClampAndMatchVel(f32 cur_vel, f32 actual_vel) {
    f32 diff = cur_vel - actual_vel;

    if (diff > JFG_DOG_VEL_MATCH_TOL) {
        return cur_vel - (diff - JFG_DOG_VEL_MATCH_TOL);
    }
    if (diff < -JFG_DOG_VEL_MATCH_TOL) {
        return cur_vel - (diff + JFG_DOG_VEL_MATCH_TOL);
    }
    return cur_vel;
}

static f32 dogClampGroundVel(f32 vel) {
    if (vel < -JFG_DOG_GROUND_VEL_CLAMP) {
        return -JFG_DOG_GROUND_VEL_CLAMP;
    }
    if (vel > JFG_DOG_GROUND_VEL_CLAMP) {
        return JFG_DOG_GROUND_VEL_CLAMP;
    }
    return vel;
}

void dogcontrol_step_17(OpaquePtr actor_obj_raw, OpaquePtr ctrl_raw, f32 dt) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = ctrl_raw;
    s16 move_yaw;
    s16 side_yaw;
    f32 move_x;
    f32 move_z;
    f32 inv_dt;
    f32 prev_vel_x;
    f32 prev_vel_z;
    s32 ground_hit;
    s16 ypr_angles[3];
    Vec3f local_vel;

    if (ctrl->move_state == (u8)JFG_DOG_STATE_AIM_LOCK) {
        ctrl->facing_yaw = (s16)(ctrl->facing_yaw - JFG_DOG_AIM_YAW_OFFSET);
    }

    actor_obj->vel.y -= (1.0f - ctrl->hover_thrust) * (controlchr_gravity * dt);
    ctrl->side_speed = 0.0f;
    ctrl->prev_vel_y = actor_obj->vel.y;
    actor_obj->rot_x = ctrl->facing_yaw;

    if (ctrl->move_state == (u8)JFG_DOG_STATE_SWIM) {
        move_yaw = ctrl->swim_yaw;
    } else if (ctrl->apply_platform_yaw != 0U) {
        move_yaw = ctrl->platform_yaw;
    } else {
        move_yaw = ctrl->facing_yaw;
    }

    actor_obj->vel.x = ctrl->forward_vel * Sinf((u32)(s32)move_yaw);
    actor_obj->vel.z = ctrl->forward_vel * Cosf((s32)move_yaw);

    side_yaw = (ctrl->apply_platform_yaw != 0U) ? ctrl->platform_yaw : ctrl->facing_yaw;
    actor_obj->vel.x += ctrl->side_vel * Cosf((s32)side_yaw);
    move_x = actor_obj->vel.x;
    actor_obj->vel.z -= ctrl->side_vel * Sinf((u32)(s32)side_yaw);
    move_z = actor_obj->vel.z;

    if (ctrl->slide_timer != 0) {
        move_x += ctrl->slide_vel_x;
        move_z += ctrl->slide_vel_z;
    }

    if (disablejoy == 1) {
        f32 damp = gMod017_dogcontrol_data_69;
        move_x *= damp;
        move_z *= damp;

        if ((ctrl->forward_vel < -JFG_DOG_JOY_DEADZONE) || (ctrl->forward_vel > JFG_DOG_JOY_DEADZONE)) {
            ctrl->forward_vel *= damp;
        } else {
            ctrl->forward_vel = 0.0f;
        }

        if ((ctrl->side_speed < -JFG_DOG_JOY_DEADZONE) || (ctrl->side_speed > JFG_DOG_JOY_DEADZONE)) {
            ctrl->side_speed *= damp;
        } else {
            ctrl->side_speed = 0.0f;
        }
    }

    if (ctrl->pad_active != 0U) {
        sidekickpadMovePlayer(actor_obj, ctrl, (s32)dt);
    }
    if (ctrl->transformer_active != 0U) {
        transformerMovePlayer(actor_obj, ctrl, (s32)dt);
    }

    objMoveXYZ(
        actor_obj,
        (move_x * dt) + ctrl->move_offset_x,
        actor_obj->vel.y * dt,
        (move_z * dt) + ctrl->move_offset_z
    );

    inv_dt = 1.0f / dt;
    prev_vel_x = (actor_obj->pos.x - ctrl->prev_pos.x) * inv_dt;
    prev_vel_z = (actor_obj->pos.z - ctrl->prev_pos.z) * inv_dt;

    ground_hit = controlGroundHits(actor_obj, ctrl, dt);

    actor_obj->vel.x = (actor_obj->pos.x - ctrl->prev_pos.x) * inv_dt;
    actor_obj->vel.y = (actor_obj->pos.y - ctrl->prev_pos.y) * inv_dt;
    actor_obj->vel.z = (actor_obj->pos.z - ctrl->prev_pos.z) * inv_dt;

    if (((ctrl->no_jump != 0U) && (actor_obj->vel.y > 0.0f)) ||
        ((ctrl->platform_obj != NULL) && (ctrl->rig_active_mask != 0U))) {
        actor_obj->vel.y = 0.0f;
    }

    ypr_angles[0] = (s16)(-((ctrl->apply_platform_yaw != 0U) ? ctrl->platform_yaw : ctrl->facing_yaw));
    ypr_angles[1] = (s16)(-actor_obj->rot_y);
    ypr_angles[2] = (s16)(-actor_obj->rot_z);
    local_vel.x = prev_vel_x;
    local_vel.y = 0.0f;
    local_vel.z = prev_vel_z;
    mathOneFloatYPR(ypr_angles, &local_vel);

    if (ctrl->slide_timer != 0) {
        ctrl->slide_timer = (s8)(ctrl->slide_timer - (s32)dt);
        if (ctrl->slide_timer < 0) {
            ctrl->slide_timer = 0;
        }
    } else {
        ctrl->forward_vel = dogClampAndMatchVel(ctrl->forward_vel, local_vel.z);
        ctrl->side_speed = dogClampAndMatchVel(ctrl->side_speed, local_vel.x);
    }

    if (ground_hit != 0) {
        ctrl->forward_vel = dogClampGroundVel(ctrl->forward_vel);
        ctrl->side_speed = dogClampGroundVel(ctrl->side_speed);
        ctrl->ground_contact = 1;
    } else {
        ctrl->ground_contact = 0;
    }

    if (ctrl->move_state == (u8)JFG_DOG_STATE_AIM_LOCK) {
        ctrl->facing_yaw = (s16)(ctrl->facing_yaw + JFG_DOG_AIM_YAW_OFFSET);
        actor_obj->rot_x = (s16)(actor_obj->rot_x + JFG_DOG_AIM_YAW_OFFSET);
    }
}
