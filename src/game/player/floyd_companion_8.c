/* Player manual aim, gun weight, target clearing, barrel query, mood, setup, and chest interaction. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b04.h"

static f32 computeAimAxisTurnSpeed(s32 *stick_val, s16 reticle_pos, s16 scaled_max_speed, f32 inv_zoom) {
    const f32 *speed_table = jfgB04GetAimSpeedTable();
    f32 turn_speed = 0.0f;
    s32 stick = *stick_val;

    if (stick < -JFG_B04_AIM_DEADZONE_OUTER) {
        if ((stick < -JFG_B04_AIM_TURN_THRESH) &&
            (reticle_pos < (JFG_B04_AIM_RETICLE_BOUND - scaled_max_speed))) {
            s32 idx = -JFG_B04_AIM_TURN_THRESH - stick;
            if (idx >= JFG_B04_AIM_SPEED_TABLE_MAX) {
                idx = JFG_B04_AIM_SPEED_TABLE_MAX - 1;
            }
            turn_speed = -speed_table[idx] * inv_zoom;
        }
        stick = -JFG_B04_AIM_DEADZONE_OUTER;
    }
    if (stick > JFG_B04_AIM_DEADZONE_OUTER) {
        if ((stick > JFG_B04_AIM_TURN_THRESH) &&
            ((scaled_max_speed - JFG_B04_AIM_RETICLE_BOUND) < reticle_pos)) {
            s32 idx = stick - JFG_B04_AIM_TURN_THRESH;
            if (idx >= JFG_B04_AIM_SPEED_TABLE_MAX) {
                idx = JFG_B04_AIM_SPEED_TABLE_MAX - 1;
            }
            turn_speed = speed_table[idx] * inv_zoom;
        }
        stick = JFG_B04_AIM_DEADZONE_OUTER;
    }

    *stick_val = stick;
    return turn_speed;
}

s32 controlGetManualAim(
    s32 unused_arg0,
    OpaquePtr ctrl_raw,
    s16 max_x_speed,
    s16 max_y_speed,
    s32 min_pitch,
    s32 max_pitch,
    s16 *out_dx,
    s16 *out_dy,
    f32 dt
) {
    JfgB04PlayerControl *ctrl = ctrl_raw;
    JfgB04CharState *char_state = mainGetGameCharacter(ctrl->player_id, ctrl->char_slot);
    s32 can_zoom = 0;
    s32 stick_x = -gEngineStateVar_162;
    s32 stick_y = -gEngineStateVar_163;
    s32 dt_ticks = (s32)dt;
    f32 zoom_factor = JFG_B04_ZOOM_MIN;
    f32 inv_zoom = 0.0f;
    f32 reticle_scale = 0.0f;
    s16 scaled_max_x = 0;
    s16 scaled_max_y = 0;
    f32 target_vx = 0.0f;
    f32 target_vy = 0.0f;
    f32 turn_blend = 0.0f;

    (void)unused_arg0;

    if ((char_state != NULL) &&
        (char_state->active_weapon == JFG_B04_WEAPON_SNIPER) &&
        (ctrl->zoom_disabled == 0U)) {
        can_zoom = 1;
    }

    if (can_zoom != 0) {
        const JfgB04ControlModeKeyTable *mode_keys = jfgB04GetControlModeKeys();
        f32 zoom_accel = 0.0f;
        f32 prev_zoom_vel = ctrl->zoom_vel;
        f32 zoom_vel = 0.0f;

        if ((mode_keys->zoom_in_key & (u32)controlKeys) != 0U) {
            zoom_accel = gEngineDataVar_758;
        } else if ((mode_keys->zoom_out_key & (u32)controlKeys) != 0U) {
            zoom_accel = gEngineDataVar_759;
        }

        zoom_vel = ((1.0f - Powerf(JFG_B04_ZOOM_DECAY_BASE, dt_ticks)) * (zoom_accel - prev_zoom_vel)) + prev_zoom_vel;
        zoom_factor = ctrl->zoom_factor + (zoom_vel * dt);
        if (zoom_factor < JFG_B04_ZOOM_MIN) {
            zoom_factor = JFG_B04_ZOOM_MIN;
            if (zoom_vel < 0.0f) {
                zoom_vel = 0.0f;
            }
        }
        if (zoom_factor > JFG_B04_ZOOM_MAX) {
            zoom_factor = JFG_B04_ZOOM_MAX;
            if (zoom_vel > 0.0f) {
                zoom_vel = 0.0f;
            }
        }
        ctrl->zoom_factor = zoom_factor;
        ctrl->zoom_vel = zoom_vel;
    } else {
        ctrl->zoom_vel = 0.0f;
    }

    inv_zoom = 1.0f / zoom_factor;
    reticle_scale = 1.0f / (((zoom_factor - 1.0f) * (zoom_factor * 0.5f)) + 1.0f);
    scaled_max_x = (s16)(s32)((f32)max_x_speed * reticle_scale);
    scaled_max_y = (s16)(s32)((f32)max_y_speed * reticle_scale);

    target_vx = computeAimAxisTurnSpeed(&stick_x, ctrl->aim_reticle_x, scaled_max_x, inv_zoom);
    target_vy = computeAimAxisTurnSpeed(&stick_y, ctrl->aim_reticle_y, scaled_max_y, inv_zoom);

    turn_blend = 1.0f - Powerf(gEngineDataVar_760, dt_ticks);
    ctrl->aim_turn_vx += (target_vx - ctrl->aim_turn_vx) * turn_blend;
    ctrl->aim_turn_vy += (target_vy - ctrl->aim_turn_vy) * turn_blend;

    if ((target_vx == 0.0f) &&
        (ctrl->aim_turn_vx > -JFG_B04_AIM_TURN_STOP_EPS) &&
        (ctrl->aim_turn_vx < JFG_B04_AIM_TURN_STOP_EPS)) {
        ctrl->aim_turn_vx = 0.0f;
    }
    if ((target_vy == 0.0f) &&
        (ctrl->aim_turn_vy > -JFG_B04_AIM_TURN_STOP_EPS) &&
        (ctrl->aim_turn_vy < JFG_B04_AIM_TURN_STOP_EPS)) {
        ctrl->aim_turn_vy = 0.0f;
    }

    *out_dx = (s16)((scaled_max_x * stick_x) / JFG_B04_AIM_DEADZONE_OUTER);
    *out_dy = (s16)((scaled_max_y * stick_y) / JFG_B04_AIM_DEADZONE_OUTER);
    ctrl->facing_yaw = (s16)(ctrl->facing_yaw + (s32)(ctrl->aim_turn_vx * dt));
    ctrl->aim_pitch = (s16)(ctrl->aim_pitch + (s32)(ctrl->aim_turn_vy * dt));

    if (ctrl->aim_pitch < min_pitch) {
        ctrl->aim_pitch = (s16)min_pitch;
    }
    if (max_pitch < ctrl->aim_pitch) {
        ctrl->aim_pitch = (s16)max_pitch;
    }

    return can_zoom;
}

s32 controlPlayerGunWeight(OpaquePtr ctrl_raw) {
    JfgB04PlayerControl *ctrl = ctrl_raw;
    JfgB04CharState *char_state = mainGetGameCharacter(ctrl->player_id, ctrl->char_slot);
    const JfgB04WeaponDef *weapons = jfgB04GetWeaponTable();

    return (weapons[char_state->active_weapon].heavy_char_mask >> (ctrl->char_slot & 31)) & 1;
}

void controlPlayerStopAim(s32 target_id) {
    s32 count = 0;
    JfgB04ActorObj **players = jfgB04GetPlayerList(&count);
    s32 i = 0;

    for (i = 0; i < count; i++) {
        JfgB04PlayerControl *ctrl = players[i]->state_ptr;
        if (ctrl->aim_target_id == target_id) {
            ctrl->aim_target_id = 0;
        }
    }
}

void controlPlayerStopAimAndLook(s32 target_id) {
    s32 count = 0;
    JfgB04ActorObj **players = jfgB04GetPlayerList(&count);
    s32 i = 0;

    for (i = 0; i < count; i++) {
        JfgB04PlayerControl *ctrl = players[i]->state_ptr;
        if (ctrl->aim_target_id == target_id) {
            ctrl->aim_target_id = 0;
        }
        if (ctrl->look_target_id == target_id) {
            ctrl->look_target_id = 0;
        }
    }
}

void controlGetGunBarrelPos(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04PlayerControl *ctrl = ctrl_raw;
    JfgB04ActorObj *weapon_obj = NULL;
    Vec3f *barrel_pos = NULL;

    if ((ctrl->flags_540 & JFG_B04_FLAG540_BARREL_OVERRIDE) != 0U) {
        *out_x = ctrl->barrel_pos.x;
        *out_y = ctrl->barrel_pos.y;
        *out_z = ctrl->barrel_pos.z;
        return;
    }

    weapon_obj = obj->subobj_list[0];
    barrel_pos = weapon_obj->state_ptr;
    if (barrel_pos != NULL) {
        *out_x = barrel_pos->x;
        *out_y = barrel_pos->y;
        *out_z = barrel_pos->z;
        return;
    }

    *out_x = obj->pos.x;
    *out_y = obj->pos.y;
    *out_z = obj->pos.z;
}

s32 controlPlayerTiltList(OpaquePtr obj_raw) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04PlayerControl *ctrl = obj->state_ptr;

    return jfgB04OpaqueToWord(&ctrl->tilt_list_240);
}

s32 controlSidekickTiltList(OpaquePtr obj_raw) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04SidekickControl *sidekick = obj->state_ptr;

    return jfgB04OpaqueToWord(&sidekick->tilt_list_96);
}

f32 controlGravity(void) {
    return controlchr_gravity;
}

OpaquePtr controlGetWeaponDef(s32 weapon_id) {
    return jfgB04GetWeaponDefOpaque(weapon_id);
}

s32 controlAlterMood(OpaquePtr obj_raw, s32 mood_id) {
    JfgB04ActorObj *obj = obj_raw;

    if (obj->obj_type == JFG_B04_OBJ_TYPE_PLAYER) {
        JfgB04PlayerControl *ctrl = obj->state_ptr;
        const JfgB04MoodDelta *mood_table = jfgB04GetMoodTable();
        const JfgB04MoodDelta *delta = NULL;
        s32 mood_idx = mood_id;

        if (mood_id >= JFG_B04_MOOD_TABLE_MAX) {
            mood_idx = 0;
        }
        delta = &mood_table[mood_idx];
        ctrl->mood_0 = (s16)level_helper_36(ctrl->mood_0, delta->val_0);
        ctrl->mood_1 = (s16)level_helper_36(ctrl->mood_1, delta->val_1);
        ctrl->mood_2 = (s16)level_helper_36(ctrl->mood_2, delta->val_2);
    }
    return 0;
}

void controlSetPlayerSetup(s16 setup0, s16 setup1, s16 setup2, s16 setup3) {
    gEngineStateVar_169 = setup0;
    gEngineStateVar_170 = setup1;
    gEngineStateVar_171 = setup2;
    gEngineStateVar_172 = setup3;
    gEngineDataVar_163 = 1U;
}

s32 controlGetPlayerSetup(s16 *setup0, s16 *setup1, s16 *setup2, s16 *setup3) {
    if (gEngineDataVar_163 != 0U) {
        *setup0 = gEngineStateVar_169;
        *setup1 = gEngineStateVar_170;
        *setup2 = gEngineStateVar_171;
        *setup3 = gEngineStateVar_172;
        gEngineDataVar_163 = 0U;
        return 1;
    }
    return 0;
}

void controlClearPlayerSetup(void) {
    gEngineDataVar_163 = 0U;
}

void controlPlayerOpenChest(OpaquePtr ctrl_raw) {
    JfgB04PlayerControl *ctrl = ctrl_raw;

    /* TODO: binary receives player_obj ($a0) and ctrl ($a1); game_api.h types controlPlayerOpenChest(OpaquePtr). */
    switch ((JfgB04PlayerCharacterId)ctrl->char_slot) {
    case JFG_B04_CHAR_JUNO:
    case JFG_B04_CHAR_JUNO_ALT:
        objAnimSetMove(NULL, JFG_B04_CHEST_ANIM_JUNO, 0.0f);
        break;
    case JFG_B04_CHAR_VELA:
    case JFG_B04_CHAR_VELA_ALT:
        objAnimSetMove(NULL, JFG_B04_CHEST_ANIM_VELA, 0.0f);
        break;
    case JFG_B04_CHAR_LUPUS:
    case JFG_B04_CHAR_LUPUS_ALT:
        objAnimSetMove(NULL, JFG_B04_CHEST_ANIM_LUPUS, 0.0f);
        break;
    default:
        break;
    }
}

s32 controlPlayerOpeningChest(OpaquePtr obj_raw, OpaquePtr ctrl_raw) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04PlayerControl *ctrl = ctrl_raw;

    switch ((JfgB04PlayerCharacterId)ctrl->char_slot) {
    case JFG_B04_CHAR_JUNO:
    case JFG_B04_CHAR_JUNO_ALT:
        if (obj->anim_id == JFG_B04_CHEST_ANIM_JUNO) {
            f32 anim_time = obj->anim_time;
            if (anim_time < gEngineDataVar_763) {
                return 2;
            }
            if (anim_time < gEngineDataVar_764) {
                return 1;
            }
        }
        return 0;
    case JFG_B04_CHAR_VELA:
    case JFG_B04_CHAR_VELA_ALT:
        if (obj->anim_id == JFG_B04_CHEST_ANIM_VELA) {
            f32 anim_time = obj->anim_time;
            if (anim_time < gEngineDataVar_765) {
                return 2;
            }
            if (anim_time < gEngineDataVar_766) {
                return 1;
            }
        }
        return 0;
    default:
        return 0;
    }
}

void controlEmptyPlayersHand(OpaquePtr obj_raw) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04PlayerControl *ctrl = obj->state_ptr;
    JfgB04ActorObj *held_obj = ctrl->held_obj;

    if (held_obj != NULL) {
        if (held_obj->obj_type == JFG_B04_OBJ_TYPE_HELD_SPECIAL) {
            JfgB04HeldObjState *held_state = held_obj->state_ptr;

            held_obj->vel.x = 0.0f;
            held_obj->vel.y = 0.0f;
            held_obj->vel.z = 0.0f;
            held_state->active_state = 0;
        }
        ctrl->held_obj = NULL;
    }
}
