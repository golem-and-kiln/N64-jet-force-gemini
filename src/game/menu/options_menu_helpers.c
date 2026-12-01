/* Line-of-sight hit filtering and player weapon aim/lock-on helpers. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b02.h"

static void hitSetLockOnMarks(
    JfgMenuHitObject *hit_obj,
    s8 player_id,
    u8 weapon_id,
    u8 lock_part,
    s32 use_full_switch
) {
    s32 slot = (s32)player_id;

    if (use_full_switch != 0) {
        switch (weapon_id) {
        case 0:
        case 2:
        case 3:
        case 5:
        case 7:
        case 8:
            hit_obj->lock_state[slot] = 2U;
            break;
        case 4:
        case 6:
        case 11:
        case 12:
        case 14:
            hit_obj->lock_state[slot] = 1U;
            break;
        case 1:
            hit_obj->lock_state[slot] = 4U;
            break;
        case 9:
            hit_obj->lock_state[slot] = 3U;
            break;
        case 10:
        case 13:
            hit_obj->lock_state[slot] = 5U;
            break;
        default:
            break;
        }
        hit_obj->lock_part[slot] = JFG_MENU_HIT_ARMOR_FULL_HP;
        hit_obj->lock_flag[slot] = 1U;
    } else {
        hit_obj->lock_state[slot] = (weapon_id == JFG_MENU_HIT_AIM_WEAPON_ALT) ? 3U : 4U;
        hit_obj->lock_flag[slot] = 1U;
        hit_obj->lock_part[slot] = (weapon_id == JFG_MENU_HIT_AIM_WEAPON_ALT)
                                       ? JFG_MENU_HIT_ARMOR_FULL_HP
                                       : lock_part;
    }
}

static void hitApplySingleLockOn(
    JfgMenuHitPlayerState *player_state,
    JfgMenuHitObject *hit_obj,
    u8 weapon_id,
    u8 lock_part
) {
    JfgMenuHitObject *prev_locked = player_state->lock_targets[JFG_MENU_HIT_LOCK_SLOTS - 1];

    if (hit_obj == prev_locked) {
        return;
    }

    if (prev_locked != NULL) {
        prev_locked->lock_state[(s32)player_state->player_id] = 0U;
    }

    if (player_state->lock_snd_handle == 0) {
        amSndPlay(JFG_MENU_HIT_SFX_LOCK_ON, &player_state->lock_snd_handle);
    }

    player_state->lock_targets[JFG_MENU_HIT_LOCK_SLOTS - 1] = hit_obj;
    player_state->lock_part_idx[JFG_MENU_HIT_LOCK_SLOTS - 1] = lock_part;

    hitSetLockOnMarks(hit_obj, player_state->player_id, weapon_id, lock_part, 1);

    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_TARGET_6C) ||
        (hit_obj->obj_type == JFG_MENU_OBJ_TYPE_TARGET_82)) {
        hit_obj->lock_part[(s32)player_state->player_id] = lock_part;
        player_state->lock_part_idx[JFG_MENU_HIT_LOCK_SLOTS - 1] = lock_part;
    }
}

static void hitApplyMultiLockOn(
    JfgMenuHitPlayerState *player_state,
    JfgMenuHitObject *hit_obj,
    u8 weapon_id,
    u8 lock_part
) {
    s32 slot;

    for (slot = JFG_MENU_HIT_LOCK_SLOTS - 1; slot >= 0; slot--) {
        JfgMenuHitObject *existing = player_state->lock_targets[slot];

        if ((existing == NULL) ||
            (((hit_obj->type_info->flags_14 & JFG_MENU_HIT_TYPE_FLAG_MULTIPART) != 0U) &&
             (hit_obj == existing) &&
             (lock_part != player_state->lock_part_idx[slot]))) {
            if (player_state->lock_snd_handle == 0) {
                amSndPlay(JFG_MENU_HIT_SFX_LOCK_ON, &player_state->lock_snd_handle);
            }
            player_state->lock_targets[slot] = hit_obj;
            player_state->lock_part_idx[slot] = lock_part;
            hitSetLockOnMarks(hit_obj, player_state->player_id, weapon_id, lock_part, 0);
            return;
        }

        if (hit_obj == existing) {
            return;
        }
    }
}

s32 hitVectorHitCheck(
    f32 *ignore_obj_raw,
    OpaquePtr start_pos_raw,
    OpaquePtr end_pos_raw,
    f32 *out_dist,
    s32 exclude_type_a,
    s32 exclude_type_b
) {
    OpaquePtr ignore_opaque = ignore_obj_raw;
    JfgMenuHitObject *ignore_obj = ignore_opaque;
    const Vec3f *start_pos = start_pos_raw;
    const Vec3f *end_pos = end_pos_raw;
    JfgMenuHitRayQuery query = {0};
    JfgMenuHitObject **obj_list;
    JfgMenuHitVectorResult *hit_result = NULL;
    s32 obj_idx = 0;
    s32 obj_count = 0;
    s32 candidate_count = 0;
    s32 hit_count = 0;

    query.start = *start_pos;
    query.end = *end_pos;
    query.scale_x = 1.0f;
    query.scale_y = 1.0f;

    obj_list = jfgMenuHitGetObjList(&obj_idx, &obj_count);
    while (obj_idx < obj_count) {
        JfgMenuHitObject *obj = obj_list[obj_idx];
        JfgMenuHitbox *hitbox;

        obj_idx += 1;
        hitbox = obj->hitbox;
        if ((hitbox != NULL) &&
            ((obj->type_info->flags_14 & JFG_MENU_HIT_TYPE_FLAG_HITTABLE) != 0U) &&
            ((hitbox->group_id == JFG_MENU_HIT_GROUP_1) ||
             (hitbox->group_id == JFG_MENU_HIT_GROUP_2))) {
            s16 obj_type = obj->obj_type;

            if ((exclude_type_a != (s32)obj_type) && (exclude_type_b != (s32)obj_type)) {
                jfgMenuHitSetAttackerObj(candidate_count, obj);
                candidate_count += 1;
            }
        }
    }

    if (candidate_count > 0) {
        hit_count = jfgMenuHitCheckLineRay(&query, candidate_count, &hit_result, ignore_obj);
        candidate_count = hit_count;
        if ((hit_count > 0) && (out_dist != NULL)) {
            f32 dx = query.start.x - hit_result->hit_pos.x;
            f32 dy = query.start.y - hit_result->hit_pos.y;
            f32 dz = query.start.z - hit_result->hit_pos.z;

            *out_dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        }
    }

    return candidate_count;
}

s32 hitPlayerAimCheck(f32 *player_obj_raw, f32 aim_range, f32 *out_dist) {
    OpaquePtr player_opaque = player_obj_raw;
    JfgMenuHitObject *player_obj = player_opaque;
    OpaquePtr player_state_raw = player_obj->state_ptr;
    JfgMenuHitPlayerState *player_state = player_state_raw;
    OpaquePtr char_weapon_raw = mainGetGameCharacter((s32)player_state->player_id, (s32)player_state->char_slot);
    const JfgMenuHitCharWeaponState *char_weapon = char_weapon_raw;
    JfgMenuHitRayQuery query = {0};
    Vec3f aim_offset = {0.0f, 0.0f, 0.0f};
    s16 aim_rpy[3];
    JfgMenuHitObject **obj_list;
    JfgMenuHitVectorResult *hit_result = NULL;
    s32 obj_idx = 0;
    s32 obj_count = 0;
    s32 candidate_count = 0;
    s32 has_hit;
    JfgMenuHitObject *hit_obj;
    JfgMenuHitbox *hitbox;
    JfgMenuHitPart *hit_part;
    JfgMenuHitModelInst *model_inst;
    u8 weapon_id;
    u8 lock_part = JFG_MENU_HIT_ARMOR_FULL_HP;
    u8 part_armor;
    u32 no_lock_flag;
    u32 pass_through_flag;

    controlGetGunBarrelPos(player_obj, player_state, &query.start.x, &query.start.y, &query.start.z);

    aim_rpy[0] = player_state->aim_rot_x;
    aim_rpy[1] = player_state->aim_rot_y;
    aim_rpy[2] = 0;
    aim_offset.z = -aim_range;
    mathOneFloatPY(aim_rpy, &aim_offset);

    query.end.x = aim_offset.x + query.start.x;
    query.end.y = aim_offset.y + query.start.y;
    query.end.z = aim_offset.z + query.start.z;
    query.scale_x = 1.0f;
    query.scale_y = 1.0f;

    obj_list = jfgMenuHitGetObjList(&obj_idx, &obj_count);
    while (obj_idx < obj_count) {
        JfgMenuHitObject *obj = obj_list[obj_idx];

        obj_idx += 1;
        if ((obj->hitbox != NULL) &&
            ((obj->type_info->flags_14 & JFG_MENU_HIT_TYPE_FLAG_HITTABLE) != 0U)) {
            jfgMenuHitSetAttackerObj(candidate_count, obj);
            candidate_count += 1;
        }
    }

    if (candidate_count > 0) {
        s32 hit_count = jfgMenuHitCheckLineRay(&query, candidate_count, &hit_result, player_obj);

        candidate_count = hit_count;
        if ((hit_count > 0) && (out_dist != NULL)) {
            f32 dx = query.start.x - hit_result->hit_pos.x;
            f32 dy = query.start.y - hit_result->hit_pos.y;
            f32 dz = query.start.z - hit_result->hit_pos.z;

            *out_dist = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
        }
    }

    has_hit = (candidate_count > 0) ? 1 : 0;
    if (has_hit == 0) {
        return 0;
    }

    weapon_id = char_weapon->weapon_id;
    hit_obj = hit_result->hit_obj;
    if (weapon_id == JFG_MENU_HIT_AIM_WEAPON_ALT) {
        if ((hit_obj->obj_type != JFG_MENU_OBJ_TYPE_PLAYER) &&
            (hit_obj->obj_type != JFG_MENU_OBJ_TYPE_LOCK_5A) &&
            (hit_obj->obj_type != JFG_MENU_OBJ_TYPE_ACTOR)) {
            return 0;
        }
    }

    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_ACTOR) && (hit_obj->model_id == 0xE6)) {
        return 0;
    }

    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_PLAYER) &&
        (hit_obj->hitbox != NULL) &&
        (hit_obj->hitbox->hp < JFG_MENU_HIT_PLAYER_KILL_HP_MIN)) {
        return 0;
    }

    hit_part = hit_result->part;
    hitbox = hit_result->hitbox;
    model_inst = player_obj->model_slots[(s32)player_obj->active_model_slot];

    if (jfgMenuHitPartIsRootBox(hitbox, hit_part) ||
        (model_inst->model_def == NULL) ||
        (model_inst->model_def->part_armor_2F == 0U)) {
        part_armor = hitbox->armor;
        no_lock_flag = ((hitbox->hit_flags & JFG_MENU_HIT_FLAG_NO_LOCK) != 0U) ? 1U : 0U;
        pass_through_flag = 0U;
    } else {
        u32 part_flags = hit_part->flags;

        part_armor = hit_part->armor;
        no_lock_flag = (part_flags & JFG_MENU_HIT_PART_NO_LOCK) != 0U ? 1U : 0U;
        lock_part = (u8)jfgMenuHitPartIndex(hitbox, hit_part);
        pass_through_flag = (part_flags & JFG_MENU_HIT_PART_PASS_THROUGH) != 0U ? 1U : 0U;
    }

    if (pass_through_flag != 0U) {
        return 0;
    }
    if (part_armor == 0U) {
        return has_hit;
    }

    if ((no_lock_flag == 0U) &&
        ((weapon_id == 1U) || (weapon_id == JFG_MENU_HIT_AIM_WEAPON_ALT)) &&
        ((joyGetButtons(0) & JFG_MENU_HIT_LOCK_BTN_MASK) != 0U)) {
        hitApplyMultiLockOn(player_state, hit_obj, weapon_id, lock_part);
    } else {
        hitApplySingleLockOn(player_state, hit_obj, weapon_id, lock_part);
    }

    return has_hit;
}
