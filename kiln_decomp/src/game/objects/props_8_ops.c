/* Jet Force Gemini door controller handling proximity activation, locks, audio, and motion. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b14.h"

static JfgB14Obj *doorFindClosestActor(
    const JfgB14Obj *obj,
    const JfgB14DoorState *door,
    f32 *out_min_dist_sq
) {
    s32 counts[2] = {0, 0};
    JfgB14Obj **lists[2];
    JfgB14Obj *closest_actor = NULL;
    f32 min_dist_sq = -100.0f;
    s32 list_idx;

    lists[0] = jfgGetPlayerObjList(&counts[0]);
    lists[1] = jfgGetAnimPlayerObjList(&counts[1]);

    for (list_idx = 0; list_idx < 2; list_idx++) {
        s32 count = counts[list_idx];
        s32 i;

        for (i = 0; i < count; i++) {
            JfgB14Obj *actor = lists[list_idx][i];
            f32 dx = actor->pos.x - obj->pos.x;
            f32 dy = actor->pos.y - door->base_y_00;
            f32 dz = actor->pos.z - obj->pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if ((dist_sq < min_dist_sq) || (min_dist_sq < 0.0f)) {
                min_dist_sq = dist_sq;
                closest_actor = actor;
            }
        }
    }

    *out_min_dist_sq = min_dist_sq;
    return closest_actor;
}

static void doorRestartOpenCloseSfx(const JfgB14Obj *obj, JfgB14DoorState *door) {
    if (door->open_sfx_38 != 0) {
        if (door->sfx_handle_08 != 0) {
            amSndStopXYZ(door->sfx_handle_08);
        }
        jfgPlaySoundXYZ(
            (u16)door->open_sfx_38,
            &obj->pos,
            JFG_ANIM_SFX_DOOR_FLAG_4,
            &door->sfx_handle_08
        );
    }
}

static s32 doorEvaluateLockAndProximity(
    JfgB14Obj *obj,
    JfgB14DoorState *door,
    JfgB14PlayerState *actor_state,
    s8 char_id,
    f32 min_dist_sq,
    f32 open_dist_sq
) {
    u8 lock_mask = door->char_lock_mask_4B;
    u16 flags;

    if ((lock_mask & (u8)(1U << (u32)char_id)) != 0U) {
        return (s32)char_id + JFG_DOOR_MSG_CHAR_BASE;
    }

    if (((lock_mask & JFG_DOOR_LOCK_FLOYD_BIT) != 0U) && (actor_state->floyd_obj_50C == NULL)) {
        return (s32)char_id + JFG_DOOR_MSG_CHAR_BASE;
    }

    if (((lock_mask & JFG_DOOR_LOCK_GAMEFLAG0_BIT) != 0U) && (mainGetGameFlag(0) == 0)) {
        return JFG_DOOR_MSG_GAMEFLAG0;
    }

    flags = door->flags_3E;
    if ((flags & JFG_DOOR_FLAG_LOCKED) == 0U) {
        if (min_dist_sq < open_dist_sq) {
            if ((flags & JFG_DOOR_FLAG_OPEN) == 0U) {
                if ((flags & JFG_DOOR_FLAG_OPENING) == 0U) {
                    doorRestartOpenCloseSfx(obj, door);
                    if (door->door_mode_42 == JFG_DOOR_MODE_ANIMATED) {
                        f32 move_dir = (door->open_anim_speed_14 < 0.0f) ? 1.0f : 0.0f;

                        objAnimSetMove(obj, (s8)door->open_anim_idx_46, move_dir);
                        door->cur_anim_speed_24 = door->open_anim_speed_14;
                    }
                }
                door->flags_3E = flags | JFG_DOOR_FLAG_MOVE_OPEN_MASK;
            }
        } else if ((flags & JFG_DOOR_FLAG_OPEN) != 0U) {
            if ((open_dist_sq + JFG_DOOR_CLOSE_HYSTERESIS_SQ) < min_dist_sq) {
                if (door->door_mode_42 != JFG_DOOR_MODE_ROTATE_Y_ONEWAY) {
                    u16 cleared = flags & (u16)~JFG_DOOR_FLAG_OPEN;

                    if ((flags & JFG_DOOR_FLAG_MOVING) == 0U) {
                        f32 move_dir = (door->close_anim_speed_18 < 0.0f) ? 1.0f : 0.0f;

                        doorRestartOpenCloseSfx(obj, door);
                        objAnimSetMove(obj, (s8)door->close_anim_idx_47, move_dir);
                        door->cur_anim_speed_24 = door->close_anim_speed_18;
                        cleared = door->flags_3E & (u16)~JFG_DOOR_FLAG_OPEN;
                    }
                    door->flags_3E = cleared;
                    door->flags_3E = cleared | JFG_DOOR_FLAG_MOVING;
                }
            }
        }
        return -1;
    }

    if ((s32)door->key_level_43 >= JFG_DOOR_KEY_LEVEL_MIN) {
        return (s32)jfgGetDoorLockTextId(door->key_level_43);
    }
    if ((flags & JFG_DOOR_FLAG_LOCK_MSG_20) != 0U) {
        return JFG_DOOR_MSG_LOCKED_20;
    }
    if ((flags & JFG_DOOR_FLAG_LOCK_MSG_40) != 0U) {
        return JFG_DOOR_MSG_LOCKED_40;
    }
    return -1;
}

static void doorUpdateLockPrompt(
    JfgB14DoorState *door,
    JfgB14PlayerState *actor_state,
    s32 lock_msg_id,
    f32 min_dist_sq
) {
    u16 flags = door->flags_3E;

    if (min_dist_sq < JFG_DOOR_PROMPT_DIST_SQ) {
        if (((flags & JFG_DOOR_FLAG_PROMPT_SHOWN) == 0U) && (lock_msg_id != -1)) {
            jfgDoorShowLockPrompt(actor_state, lock_msg_id);
            door->flags_3E = flags | JFG_DOOR_FLAG_PROMPT_SHOWN;
        }
    } else if ((gEngineDataVar_648 < min_dist_sq) && ((flags & JFG_DOOR_FLAG_PROMPT_SHOWN) != 0U)) {
        jfgDoorShowLockPrompt(actor_state, lock_msg_id);
        door->flags_3E = flags & (u16)~JFG_DOOR_FLAG_PROMPT_SHOWN;
    }
}

static void doorStepOpening(JfgB14Obj *obj, JfgB14DoorState *door, s32 delta_frames) {
    switch (door->door_mode_42) {
    case JFG_DOOR_MODE_ROTATE_X: {
        s16 rot_speed = door->rot_speed_32;
        s32 next_rot = door->rot_offset_10 + ((s32)rot_speed * delta_frames);

        door->rot_offset_10 = next_rot;
        if (((rot_speed < 0) && (next_rot < (s32)door->rot_limit_2C)) ||
            ((rot_speed > 0) && ((s32)door->rot_limit_2C < next_rot))) {
            next_rot = (s32)door->rot_limit_2C;
            door->rot_offset_10 = next_rot;
            door->flags_3E = (door->flags_3E & (u16)~JFG_DOOR_FLAG_MOVE_OPEN_MASK) | JFG_DOOR_FLAG_OPEN;
        }
        obj->rot_x = (s16)((s32)door->base_rot_x_2E + next_rot);
        break;
    }
    case JFG_DOOR_MODE_SLIDE_Y:
    case JFG_DOOR_MODE_DOUBLE_SLIDE: {
        s16 slide_limit = door->slide_limit_36;

        door->open_offset_34 = (s16)((s32)door->open_offset_34 + ((s32)door->slide_speed_45 * delta_frames));
        if (door->open_offset_34 >= slide_limit) {
            door->open_offset_34 = slide_limit;
            door->flags_3E = (door->flags_3E & (u16)~JFG_DOOR_FLAG_MOVE_OPEN_MASK) | JFG_DOOR_FLAG_OPEN;
        }
        break;
    }
    case JFG_DOOR_MODE_ROTATE_Y_ONEWAY: {
        s16 rot_speed = door->rot_speed_32;
        s32 next_rot = door->rot_offset_10 + ((s32)rot_speed * delta_frames);

        door->rot_offset_10 = next_rot;
        if (((rot_speed < 0) && (next_rot < (s32)door->rot_limit_2C)) ||
            ((rot_speed > 0) && ((s32)door->rot_limit_2C < next_rot))) {
            next_rot = (s32)door->rot_limit_2C;
            door->rot_offset_10 = next_rot;
            door->flags_3E = (door->flags_3E & (u16)~JFG_DOOR_FLAG_MOVE_OPEN_MASK) | JFG_DOOR_FLAG_OPEN;
        }
        obj->rot_y = (s16)((s32)door->base_rot_y_30 + next_rot);
        break;
    }
    case JFG_DOOR_MODE_ANIMATED: {
        f32 open_speed = door->open_anim_speed_14;

        if (((open_speed > 0.0f) && (obj->anim_frame_28 == 1.0f)) ||
            ((open_speed < 0.0f) && (obj->anim_frame_28 == 0.0f))) {
            u8 idle_open_anim = door->idle_open_anim_48;
            u16 base_flags = door->flags_3E & (u16)~JFG_DOOR_FLAG_MOVE_OPEN_MASK;

            door->flags_3E = base_flags;
            door->flags_3E = base_flags | JFG_DOOR_FLAG_OPEN;
            if (idle_open_anim != JFG_DOOR_ANIM_NONE) {
                objAnimSetMove(obj, (s8)idle_open_anim, 0.0f);
                door->cur_anim_speed_24 = door->idle_open_speed_1C;
            }
        }
        break;
    }
    default:
        break;
    }
}

static void doorStepClosing(JfgB14Obj *obj, JfgB14DoorState *door, s32 delta_frames) {
    switch (door->door_mode_42) {
    case JFG_DOOR_MODE_ROTATE_X: {
        s16 rot_speed = door->rot_speed_32;
        s32 next_rot = door->rot_offset_10 - ((s32)rot_speed * delta_frames);

        door->rot_offset_10 = next_rot;
        if (((rot_speed < 0) && (next_rot > 0)) || ((rot_speed > 0) && (next_rot < 0))) {
            next_rot = 0;
            door->rot_offset_10 = 0;
            door->flags_3E &= (u16)~JFG_DOOR_FLAG_ACTIVE_MASK;
        }
        obj->rot_x = (s16)((s32)door->base_rot_x_2E + next_rot);
        break;
    }
    case JFG_DOOR_MODE_SLIDE_Y:
    case JFG_DOOR_MODE_DOUBLE_SLIDE:
        door->open_offset_34 = (s16)((s32)door->open_offset_34 - ((s32)door->slide_speed_45 * delta_frames));
        if (door->open_offset_34 < 0) {
            door->open_offset_34 = 0;
            door->flags_3E &= (u16)~JFG_DOOR_FLAG_ACTIVE_MASK;
        }
        break;
    case JFG_DOOR_MODE_ANIMATED: {
        f32 close_speed = door->close_anim_speed_18;

        if (((close_speed > 0.0f) && (obj->anim_frame_28 == 1.0f)) ||
            ((close_speed < 0.0f) && (obj->anim_frame_28 == 0.0f))) {
            u8 idle_close_anim = door->idle_close_anim_49;

            door->flags_3E &= (u16)~JFG_DOOR_FLAG_ACTIVE_MASK;
            if ((idle_close_anim != JFG_DOOR_ANIM_NONE) && ((s32)idle_close_anim != (s32)obj->anim_move_3B)) {
                objAnimSetMove(obj, (s8)idle_close_anim, 0.0f);
                door->cur_anim_speed_24 = door->idle_close_speed_20;
            }
        }
        break;
    }
    default:
        break;
    }
}

void doorControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB14Obj *obj = obj_raw;
    JfgB14DoorState *door = obj->state_ptr;
    f32 open_dist = (f32)door->open_dist_40;
    f32 open_dist_sq = open_dist * open_dist;
    f32 min_dist_sq = -100.0f;
    JfgB14Obj *closest_actor = doorFindClosestActor(obj, door, &min_dist_sq);
    JfgB14PlayerState *actor_state = NULL;
    s8 char_id;
    s32 lock_msg_id;

    if (closest_actor == NULL) {
        return;
    }

    if (closest_actor->obj_type == JFG_B14_OBJ_TYPE_ANIM_PLAYER) {
        char_id = 0;
    } else {
        actor_state = closest_actor->state_ptr;
        char_id = actor_state->char_id_01;
        if (char_id >= 4) {
            char_id = (s8)((s32)char_id - 4);
        }
    }

    if (closest_actor->obj_type == JFG_B14_OBJ_TYPE_PLAYER) {
        u8 key_level = door->key_level_43;

        if (((s32)key_level >= JFG_DOOR_KEY_LEVEL_MIN) && ((door->flags_3E & JFG_DOOR_FLAG_LOCKED) != 0U)) {
            if (jfgPlayerHasKey((s32)actor_state->player_idx_00, char_id, (s32)key_level - JFG_DOOR_KEY_LEVEL_MIN) != 0) {
                door->flags_3E &= (u16)~JFG_DOOR_FLAG_LOCKED;
            }
        }
    }

    lock_msg_id = doorEvaluateLockAndProximity(obj, door, actor_state, char_id, min_dist_sq, open_dist_sq);
    doorUpdateLockPrompt(door, actor_state, lock_msg_id, min_dist_sq);

    if ((door->flags_3E & JFG_DOOR_FLAG_MOVING) != 0U) {
        if ((door->move_sfx_handle_0C == 0) && (door->move_sfx_3A != 0)) {
            jfgPlaySoundXYZ(
                (u16)door->move_sfx_3A,
                &obj->pos,
                JFG_ANIM_SFX_DOOR_FLAG_1,
                &door->move_sfx_handle_0C
            );
        }

        if ((door->flags_3E & JFG_DOOR_FLAG_OPENING) != 0U) {
            doorStepOpening(obj, door, delta_frames);
        } else {
            doorStepClosing(obj, door, delta_frames);
        }

        if ((door->flags_3E & JFG_DOOR_FLAG_MOVING) == 0U) {
            if (door->stop_sfx_3C != 0) {
                if (door->sfx_handle_08 != 0) {
                    amSndStopXYZ(door->sfx_handle_08);
                }
                jfgPlaySoundXYZ(
                    (u16)door->stop_sfx_3C,
                    &obj->pos,
                    JFG_ANIM_SFX_DOOR_FLAG_4,
                    &door->sfx_handle_08
                );
            }
            if (door->move_sfx_handle_0C != 0) {
                amSndStopXYZ(door->move_sfx_handle_0C);
            }
        }

        obj->rot_x = (s16)((u16)obj->rot_x & 0xFFF0U);
    } else if ((door->door_mode_42 == JFG_DOOR_MODE_ANIMATED) &&
               (door->idle_close_anim_49 != JFG_DOOR_ANIM_NONE) &&
               ((door->flags_3E & JFG_DOOR_FLAG_OPEN) != 0U)) {
        u8 idle_open_anim = door->idle_open_anim_48;

        if ((s32)idle_open_anim != (s32)obj->anim_move_3B) {
            objAnimSetMove(obj_raw, (s8)idle_open_anim, 0.0f);
            door->cur_anim_speed_24 = door->idle_open_speed_1C;
        }
    }

    if (door->door_mode_42 == JFG_DOOR_MODE_ANIMATED) {
        u16 flags_now = door->flags_3E;

        if (((flags_now & JFG_DOOR_FLAG_ACTIVE_MASK) == 0U) && (door->idle_open_anim_48 == JFG_DOOR_ANIM_NONE)) {
            obj->subpart_idx_3A = 0;
        } else {
            obj->subpart_idx_3A = 1;
        }
        objAnimDframe(obj_raw, door->cur_anim_speed_24, (f32)delta_frames);
    }

    if ((door->door_mode_42 == JFG_DOOR_MODE_DOUBLE_SLIDE) || (door->door_mode_42 == JFG_DOOR_MODE_ANIMATED)) {
        if ((door->flags_3E & JFG_DOOR_FLAG_ACTIVE_MASK) != 0U) {
            obj->hit_state_4C->flags_0A &= (u16)~1U;
        } else {
            obj->hit_state_4C->flags_0A |= 1U;
        }
    }

    if (door->door_mode_42 == JFG_DOOR_MODE_SLIDE_Y) {
        obj->pos.y = door->base_y_00 + (f32)door->open_offset_34;
    }
}
