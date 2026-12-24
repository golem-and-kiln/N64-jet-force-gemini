/* Lupus (dog) airborne/hover-jet control, head/aim bone emission, and pitch clamping. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b30.h"

static void dogUpdateHoverFuelSfx(Wave8ModsObjectsJfgDogCtrlState *ctrl, s32 prev_fuel) {
    s32 fuel_thresh = JFG_DOG_HOVER_FUEL_THRESH_INIT;
    s32 sfx_id = JFG_DOG_HOVER_SFX_BASE;

    if (prev_fuel != (s32)ctrl->hover_fuel) {
        ctrl->hover_hud_timer = JFG_DOG_HOVER_HUD_TICKS;
    }

    do {
        if ((fuel_thresh < prev_fuel) && (fuel_thresh >= (s32)ctrl->hover_fuel)) {
            amSndPlay(sfx_id & 0xFFFF, NULL);
            fuel_thresh = 0;
        } else {
            fuel_thresh -= JFG_DOG_HOVER_FUEL_STEP;
            sfx_id -= 1;
        }
    } while (fuel_thresh != 0);

    if (ctrl->hover_fuel <= 0) {
        ctrl->hover_state = JFG_DOG_HOVER_OFF;
    }
}

static void dogEmitJetpackBones(const Wave8ModsObjectsJfgDogActorObjV2 *actor_obj, const Wave8ModsObjectsJfgDogCtrlState *ctrl) {
    s16 *cursor = jfgDogBoneCursorGet();
    s16 roll = actor_obj->rot_z;
    s16 wing_angle = (s16)(roll + (roll >> 1));
    s16 flame_scale = (s16)(s32)(ctrl->forward_vel * JFG_DOG_THRUSTER_SCALE_MULT);

    cursor[0] = JFG_DOG_BONE_CMD_JET_THRUST_L;
    cursor[1] = wing_angle;
    cursor[2] = JFG_DOG_BONE_CMD_JET_WING_L;
    cursor[3] = wing_angle;
    cursor[4] = JFG_DOG_BONE_CMD_JET_WING_L2;
    cursor[5] = wing_angle;
    cursor[6] = JFG_DOG_BONE_CMD_JET_WING_R2;
    cursor[7] = wing_angle;
    cursor[8] = JFG_DOG_BONE_CMD_JET_FLAME_R;
    cursor[9] = flame_scale;
    cursor[10] = JFG_DOG_BONE_CMD_JET_FLAME_L;
    cursor[11] = flame_scale;
    cursor[12] = JFG_DOG_BONE_CMD_JET_FLAME_L2;
    cursor[13] = flame_scale;
    cursor[14] = JFG_DOG_BONE_CMD_JET_FLAME_R2;
    cursor[15] = flame_scale;
    jfgDogBoneCursorSet(&cursor[16]);
}

static void dogCheckHighFallAnim(Wave8ModsObjectsJfgDogActorObjV2 *actor_obj, Wave8ModsObjectsJfgDogCtrlState *ctrl) {
    if ((actor_obj->pos.y < (ctrl->jump_start_y - JFG_DOG_HOVER_FALL_DIST_LAND)) &&
        (actor_obj->anim_id != JFG_DOG_ANIM_FALL)) {
        jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_FALL, 0.0f);
    }
}

static void dogUpdateHoverAltForm(
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj,
    Wave8ModsObjectsJfgDogCtrlState *ctrl,
    const Wave8ModsObjectsJfgDogControlModeKeys *mode_keys,
    s32 frames
) {
    s32 prev_fuel = (s32)ctrl->hover_fuel;

    ctrl->jump_start_y += (actor_obj->pos.y - ctrl->jump_start_y) *
                          (1.0f - Powerf(gMod017_dogcontrol_data_31, frames));

    if (((mode_keys->hover_boost_key & (u32)controlKeys) != 0U) && (prev_fuel > 0)) {
        f32 osc_target;
        f32 osc_blend;

        jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_HOVER, 0.0f);
        ctrl->jet_active_mask = JFG_DOG_HOVER_JET_MASK;
        if (ctrl->hover_fuel > 0) {
            ctrl->hover_fuel = (s16)(ctrl->hover_fuel - frames);
        }
        ctrl->hover_osc_phase = (s8)(ctrl->hover_osc_phase + (frames * 2));
        osc_blend = 1.0f - Powerf(gMod017_dogcontrol_data_32, frames);
        osc_target = (Sinf((u32)((s32)ctrl->hover_osc_phase << 8)) * JFG_DOG_HOVER_OSC_AMP) + 1.0f;
        ctrl->hover_thrust += (osc_target - ctrl->hover_thrust) * osc_blend;
        actor_obj->vel.y *= Powerf(gMod017_dogcontrol_data_33, frames);
        ctrl->hover_locked = 0;
        gMod017_dogcontrol_bss_1 |= 1;
        gMod017_dogcontrol_bss_2 |= 1;
    } else if (((mode_keys->jump_key & (u32)controlKeys) != 0U) && (prev_fuel > 0)) {
        jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_HOVER, 0.0f);
        ctrl->jet_active_mask = JFG_DOG_HOVER_JET_MASK;
        if (ctrl->hover_fuel > 0) {
            ctrl->hover_fuel = (s16)(ctrl->hover_fuel - (frames * 2));
        }
        ctrl->hover_thrust += (1.0f - ctrl->hover_thrust) * (1.0f - Powerf(gMod017_dogcontrol_data_34, frames));
        actor_obj->vel.y += (JFG_DOG_HOVER_ASCEND_VEL - actor_obj->vel.y) *
                            (1.0f - Powerf(gMod017_dogcontrol_data_35, frames));
        ctrl->hover_locked = 0;
        gMod017_dogcontrol_bss_1 |= 2;
        gMod017_dogcontrol_bss_2 |= 1;
    } else if (ctrl->hover_locked == 0) {
        ctrl->hover_thrust *= Powerf(gMod017_dogcontrol_data_36, frames);
        if (ctrl->hover_thrust < gMod017_dogcontrol_data_37) {
            jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_FALL, 0.0f);
            ctrl->hover_thrust = 0.0f;
        }
    }

    dogUpdateHoverFuelSfx(ctrl, prev_fuel);
}

static void dogUpdateHoverDefault(
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj,
    Wave8ModsObjectsJfgDogCtrlState *ctrl,
    const Wave8ModsObjectsJfgDogControlModeKeys *mode_keys,
    s32 frames
) {
    if ((mode_keys->jump_key & (u32)controlKeys) != 0U) {
        ctrl->jump_start_y += (actor_obj->pos.y - ctrl->jump_start_y) *
                              (1.0f - Powerf(gMod017_dogcontrol_data_38, frames));
        if (ctrl->hover_osc_phase < JFG_DOG_HOVER_MAX_OSC_STEPS) {
            ctrl->jet_active_mask = JFG_DOG_HOVER_JET_MASK;
        }
        jfgDogStep15(actor_obj, ctrl, JFG_DOG_ANIM_HOVER, 0.0f);
        ctrl->hover_locked = 0;
    }

    if (ctrl->hover_cooldown_timer != 0) {
        ctrl->hover_thrust *= Powerf(gMod017_dogcontrol_data_39, frames);
        ctrl->hover_cooldown_timer = (s8)(ctrl->hover_cooldown_timer - frames);
        if (ctrl->hover_cooldown_timer <= 0) {
            ctrl->hover_cooldown_timer = 0;
            ctrl->hover_boost_timer = JFG_DOG_HOVER_BOOST_TICKS;
        }
        ctrl->hover_state = JFG_DOG_HOVER_IDLE;
    } else if (((mode_keys->jump_key & (u32)controlKeys) != 0U) &&
               (ctrl->hover_osc_phase < JFG_DOG_HOVER_MAX_OSC_STEPS)) {
        ctrl->jet_active_mask = JFG_DOG_HOVER_JET_MASK;
        ctrl->hover_state = JFG_DOG_HOVER_BOOST;
        ctrl->hover_boost_timer = (s8)(ctrl->hover_boost_timer - frames);
        actor_obj->vel.y *= Powerf(gMod017_dogcontrol_data_40, frames);
        ctrl->hover_thrust += (gMod017_dogcontrol_data_42 - ctrl->hover_thrust) *
                              (1.0f - Powerf(gMod017_dogcontrol_data_41, frames));
        if (ctrl->hover_boost_timer <= 0) {
            ctrl->hover_cooldown_timer = JFG_DOG_HOVER_COOLDOWN_TICKS;
            ctrl->hover_osc_phase = (s8)(ctrl->hover_osc_phase + 1);
        }
        gMod017_dogcontrol_bss_1 |= 1;
        gMod017_dogcontrol_bss_2 |= 1;
    } else {
        if (ctrl->hover_state == JFG_DOG_HOVER_BOOST) {
            ctrl->hover_cooldown_timer = JFG_DOG_HOVER_COOLDOWN_TICKS;
            ctrl->hover_osc_phase = (s8)(ctrl->hover_osc_phase + 1);
        }
        ctrl->hover_state = JFG_DOG_HOVER_IDLE;
        if (ctrl->hover_locked == 0) {
            ctrl->hover_thrust *= Powerf(gMod017_dogcontrol_data_43, frames);
            if (ctrl->hover_thrust < gMod017_dogcontrol_data_44) {
                ctrl->hover_thrust = 0.0f;
            }
            dogCheckHighFallAnim(actor_obj, ctrl);
        }
    }
}

void dogcontrol_step_9(
    f32 *actor_obj_raw,
    f32 *ctrl_raw,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt
) {
    Wave8ModsObjectsJfgDogActorObjV2 *actor_obj = (void *)actor_obj_raw;
    Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    const Wave8ModsObjectsJfgDogControlModeKeys *mode_keys = jfgDogGetControlModeKeys();
    s32 frames = (s32)dt;
    s16 prev_yaw;
    s32 yaw_delta;
    s32 abs_fwd_speed;
    f32 clamped_speed;

    if ((ctrl->hover_state == JFG_DOG_HOVER_OFF) && ((mode_keys->jump_key & (u32)controlKeys) == 0U)) {
        ctrl->hover_state = JFG_DOG_HOVER_IDLE;
        ctrl->hover_boost_timer = JFG_DOG_HOVER_BOOST_TICKS;
        if (ctrl->hover_locked == 0) {
            ctrl->hover_thrust = 0.0f;
        }
        ctrl->hover_cooldown_timer = 0;
        ctrl->hover_osc_phase = 0;
    }

    ctrl->turn_anim_state = 0;

    if (((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) && (ctrl->jump_charge == 0)) {
        if (((ctrl->track_flags & JFG_DOG_TRACK_LAVA_MASK) == 0) || (ctrl->invuln_timer != 0)) {
            f32 fall_dist;
            f32 unused_phase = 0.0f;
            s16 land_anim;

            ctrl->jet_active_mask = 0;
            ctrl->hover_locked = 0;
            ctrl->move_state = ctrl->prev_move_state;
            ctrl->hover_thrust = 0.0f;
            fall_dist = ctrl->jump_start_y - actor_obj->pos.y;

            if (ctrl->char_slot == JFG_DOG_CHAR_JETPACK_LUPUS) {
                if (fall_dist > JFG_DOG_FALL_HURT_DIST_LOW) {
                    ctrl->fall_damage = JFG_DOG_FALL_DAMAGE_LOW;
                } else if (fall_dist > JFG_DOG_FALL_HURT_DIST_HIGH) {
                    ctrl->fall_damage = JFG_DOG_FALL_DAMAGE_HIGH;
                }
            }

            land_anim = jfgDogStep14(ctrl, &unused_phase);
            jfgDogStep15(actor_obj, ctrl, (s32)land_anim, 0.0f);
            ctrl->move_state = (u8)JFG_DOG_STATE_GROUND;
            charSpeak(actor_obj, 1U);

            if ((ctrl->char_slot == JFG_DOG_CHAR_ALT_FORM) && (fall_dist > 0.0f)) {
                s32 vol;
                if (fall_dist >= JFG_DOG_LAND_SFX_DIST_MAX) {
                    vol = JFG_DOG_LAND_SFX_VOL_MAX;
                } else {
                    vol = (s32)(((JFG_DOG_LAND_SFX_VOL_SPAN * fall_dist) / JFG_DOG_LAND_SFX_DIST_MAX) +
                                JFG_DOG_LAND_SFX_VOL_BASE);
                }
                amSndPlay(JFG_DOG_LAND_SFX_ID, &ctrl->land_snd_handle);
                amSndSetVol(JFG_DOG_LAND_SFX_ID, ctrl->land_snd_handle, vol & 0xFF);
            }

            if (ctrl->water_depth < JFG_DOG_LAND_WATER_DEPTH_MAX) {
                const Wave8ModsObjectsJfgDogLevelHeader *level = jfgDogGetLevelHeader();
                actor_obj->runtime_flags |= jfgDogGetWorldLandingFlag(level->world_id);
            }
        }
    } else if (ctrl->jump_charge > 0) {
        ctrl->jump_charge = (s8)(ctrl->jump_charge - frames);
        if ((mode_keys->jump_key & (u32)controlKeys) != 0U) {
            ctrl->jump_hold_frames = (u8)(ctrl->jump_hold_frames + (u8)frames);
        } else {
            ctrl->jump_charge = 0;
        }

        if (ctrl->jump_charge <= 0) {
            if (actor_obj->anim_frame < JFG_DOG_JUMP_CHARGE_FLOOR_MIN) {
                actor_obj->anim_frame = gMod017_dogcontrol_data_30;
            }
            ctrl->jump_charge = 0;
            charSpeak(actor_obj, 0U);
            if (ctrl->walking_back != 0U) {
                actor_obj->vel.y += JFG_DOG_JUMP_VEL_BACK;
            } else {
                u8 hold_frames = ctrl->jump_hold_frames;
                if ((s32)hold_frames > JFG_DOG_JUMP_HOLD_MAX_FRAMES) {
                    hold_frames = JFG_DOG_JUMP_HOLD_MAX_FRAMES;
                    ctrl->jump_hold_frames = JFG_DOG_JUMP_HOLD_MAX_FRAMES;
                }
                actor_obj->vel.y += JFG_DOG_JUMP_VEL_BASE +
                                    ((JFG_DOG_JUMP_VEL_BASE * (f32)hold_frames) / (f32)JFG_DOG_JUMP_HOLD_MAX_FRAMES);
            }
        }
        stick_mag = 0.0f;
    } else if ((ctrl->char_slot == JFG_DOG_CHAR_ALT_FORM) &&
               (ctrl->hover_state != JFG_DOG_HOVER_OFF) &&
               (ctrl->hover_fuel > 0)) {
        dogUpdateHoverAltForm(actor_obj, ctrl, mode_keys, frames);
    } else if (ctrl->hover_state != JFG_DOG_HOVER_OFF) {
        dogUpdateHoverDefault(actor_obj, ctrl, mode_keys, frames);
    } else if (ctrl->hover_locked == 0) {
        if (ctrl->hover_thrust != 0.0f) {
            ctrl->hover_thrust *= Powerf(gMod017_dogcontrol_data_45, frames);
            if (ctrl->hover_thrust < gMod017_dogcontrol_data_46) {
                ctrl->hover_thrust = 0.0f;
            }
        }
        dogCheckHighFallAnim(actor_obj, ctrl);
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

    if (ctrl->walking_back == 0U) {
        stick_mag = -stick_mag;
    } else {
        stick_yaw = (s16)(stick_yaw + JFG_DOG_YAW_HALF_TURN);
    }

    prev_yaw = ctrl->facing_yaw;
    ctrl->forward_vel += (stick_mag - ctrl->forward_vel) * (1.0f - Powerf(gMod017_dogcontrol_data_47, frames));
    abs_fwd_speed = (s32)ctrl->forward_vel;
    ctrl->facing_yaw = dAngle(ctrl->facing_yaw, stick_yaw, 1.0f - Powerf(gMod017_dogcontrol_data_48, frames));

    clamped_speed = (f32)abs_fwd_speed;
    if (clamped_speed < 0.0f) {
        clamped_speed = (f32)(-abs_fwd_speed);
    }
    if (clamped_speed > JFG_DOG_ATTITUDE_PITCH_MAX) {
        clamped_speed = JFG_DOG_ATTITUDE_PITCH_MAX;
    }

    yaw_delta = (s32)ctrl->facing_yaw - (s32)prev_yaw;
    ctrl->attitude_pitch = (s16)(s32)((f32)yaw_delta * clamped_speed * gMod017_dogcontrol_data_49 *
                                      JFG_DOG_ATTITUDE_PITCH_MULT);

    if (ctrl->jet_active_mask != 0) {
        dogEmitJetpackBones(actor_obj, ctrl);
    }
}

void dogcontrol_step_10(f32 *ctrl_raw, s16 unused_roll, s16 head_pitch, s16 head_yaw) {
    const Wave8ModsObjectsJfgDogCtrlState *ctrl = (void *)ctrl_raw;
    s16 *cursor = jfgDogBoneCursorGet();

    (void)unused_roll;

    if (ctrl->char_slot == JFG_DOG_CHAR_ALT_FORM) {
        cursor[0] = JFG_DOG_BONE_CMD_HEAD_PITCH_ALT;
        cursor[1] = head_pitch;
        cursor[2] = JFG_DOG_BONE_CMD_HEAD_YAW_ALT;
        cursor[3] = head_yaw;
    } else {
        cursor[0] = JFG_DOG_BONE_CMD_HEAD_PITCH;
        cursor[1] = head_pitch;
        cursor[2] = JFG_DOG_BONE_CMD_HEAD_YAW;
        cursor[3] = head_yaw;
    }
    jfgDogBoneCursorSet(&cursor[4]);
}

void dogcontrol_step_11(s16 aim_pitch, s16 aim_yaw) {
    s16 *cursor = jfgDogBoneCursorGet();

    if (aim_pitch > JFG_DOG_AIM_V_MAX) {
        aim_pitch = JFG_DOG_AIM_V_MAX;
    } else if (aim_pitch < JFG_DOG_AIM_V_MIN) {
        aim_pitch = JFG_DOG_AIM_V_MIN;
    }

    cursor[0] = JFG_DOG_BONE_CMD_AIM_PITCH;
    cursor[1] = aim_pitch;
    cursor[2] = JFG_DOG_BONE_CMD_AIM_YAW;
    cursor[3] = aim_yaw;
    jfgDogBoneCursorSet(&cursor[4]);
}
