/* Jet Force Gemini collision pair response module: handles object-to-object hit resolution, pickups, explosions, and elastic separation. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b05.h"

s32 menu_helper_20(BytePtr obj_a_raw, OpaquePtr hit_a_raw, BytePtr obj_b_raw, f32 hit_b_bits) {
    JfgCollObj *obj_a = jfgBytePtrAsCollObj(obj_a_raw);
    JfgCollHitbox *hit_a = hit_a_raw;
    JfgCollObj *obj_b = jfgBytePtrAsCollObj(obj_b_raw);
    JfgCollHitbox *hit_b = jfgF32BitsAsCollHitbox(hit_b_bits);
    JfgCollObj *primary_obj;
    JfgCollObj *secondary_obj;
    JfgCollHitbox *prim_hitbox;
    JfgCollHitbox *sec_hitbox;
    s16 type_a = obj_a->obj_type;
    s16 primary_type;
    s16 secondary_type;
    f32 mass_a;
    f32 mass_b;
    f32 weight_a;
    f32 weight_b;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 combined_radius;

    if ((type_a == JFG_COLL_OBJ_TYPE_PLAYER) && (obj_b->obj_type == JFG_COLL_OBJ_TYPE_PLAYER)) {
        JfgPlayerCollState *state_a = obj_a->state_ptr;
        JfgPlayerCollState *state_b = obj_b->state_ptr;

        if (((state_a->sub_mode & JFG_COLL_PLAYER_MODE_MASK) == JFG_COLL_PLAYER_MODE_MASK) &&
            ((state_b->sub_mode & JFG_COLL_PLAYER_MODE_MASK) == JFG_COLL_PLAYER_MODE_MASK)) {
            TrapDanglingJump(obj_a, jfgOpaqueAsS32Ptr(obj_b), 0.0f);
        }
        return 0;
    }

    if (type_a < obj_b->obj_type) {
        primary_obj = obj_b;
        secondary_obj = obj_a;
    } else {
        primary_obj = obj_a;
        secondary_obj = obj_b;
    }

    if ((primary_obj->queued_for_removal != 0U) || (secondary_obj->queued_for_removal != 0U)) {
        return 0;
    }

    primary_type = primary_obj->obj_type;
    switch (primary_type) {
    case JFG_COLL_OBJ_TYPE_PICKUP_OR_SHOT: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;

        if ((secondary_obj != prim_state->owner_obj) &&
            ((prim_state->flags_82 & JFG_COLL_PICKUP_FLAG_NO_SOLID) != 0U)) {
            return 0;
        }
        break;
    }
    case JFG_COLL_OBJ_TYPE_ALLY_40:
    case JFG_COLL_OBJ_TYPE_MINE_9A:
    case JFG_COLL_OBJ_TYPE_SHOT_9C:
    case JFG_COLL_OBJ_TYPE_HAZARD_A1: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;

        if (secondary_obj == prim_state->owner_obj) {
            return 0;
        }
        break;
    }
    case JFG_COLL_OBJ_TYPE_CRATE_9B: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;
        JfgCollObj *owner = prim_state->owner_obj;

        if (owner != NULL) {
            if (owner == secondary_obj) {
                return 0;
            }
            if (owner->obj_type == JFG_COLL_OBJ_TYPE_PLAYER) {
                JfgPlayerCollState *owner_state = owner->state_ptr;

                if (secondary_obj == owner_state->vehicle_obj) {
                    return 0;
                }
            }
        }
        break;
    }
    case JFG_COLL_OBJ_TYPE_LINKED_A6:
    case JFG_COLL_OBJ_TYPE_LINKED_A7: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;
        JfgCollObj *linked = prim_state->linked_obj;

        if (linked != NULL) {
            if (linked == secondary_obj) {
                return 0;
            }
            if (linked->obj_type == JFG_COLL_OBJ_TYPE_PLAYER) {
                JfgPlayerCollState *linked_state = linked->state_ptr;

                if (secondary_obj == linked_state->vehicle_obj) {
                    return 0;
                }
            }
        }
        break;
    }
    default:
        break;
    }

    if ((secondary_obj->obj_type == JFG_COLL_OBJ_TYPE_PLAYER) &&
        (primary_type == JFG_COLL_OBJ_TYPE_PICKUP_OR_SHOT)) {
        JfgPlayerCollState *sec_state = secondary_obj->state_ptr;
        JfgGameCharStats *char_stats = mainGetGameCharacter(sec_state->player_idx, sec_state->sub_mode);
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;

        if (secondary_obj == prim_state->owner_obj) {
            if ((prim_state->flags_82 & JFG_COLL_PICKUP_FLAG_OWNER_HIT) != 0U) {
                u16 next_ammo = (u16)(char_stats->ammo_count + 1U);

                char_stats->ammo_count = next_ammo;
                if ((s32)char_stats->max_ammo < (s32)next_ammo) {
                    char_stats->ammo_count = char_stats->max_ammo;
                }
                amDittyPlay(JFG_COLL_DITTY_PICKUP);
                objFreeObject(primary_obj);
            }
            return 0;
        }
        if ((prim_state->flags_82 & JFG_COLL_PICKUP_FLAG_OTHER_HIT) != 0U) {
            u16 next_ammo = (u16)(char_stats->ammo_count + 1U);

            char_stats->ammo_count = next_ammo;
            if ((s32)char_stats->max_ammo < (s32)next_ammo) {
                char_stats->ammo_count = char_stats->max_ammo;
            }
            amDittyPlay(JFG_COLL_DITTY_PICKUP);
            objFreeObject(primary_obj);
            return 0;
        }
    }

    prim_hitbox = primary_obj->hitbox;
    sec_hitbox = secondary_obj->hitbox;
    if ((prim_hitbox->spheres == NULL) && (sec_hitbox->spheres != NULL)) {
        if (menu_helper_19(prim_hitbox, sec_hitbox) == 0) {
            return 0;
        }
    }

    primary_type = primary_obj->obj_type;
    secondary_type = secondary_obj->obj_type;
    if (secondary_type == JFG_COLL_OBJ_TYPE_PLAYER) {
        if (primary_type == JFG_COLL_OBJ_TYPE_CARRYABLE) {
            JfgCarryCollState *carry_state = primary_obj->state_ptr;
            Vec3f orig_offset = carry_state->offset_pos;
            f32 dx_carry;
            f32 dy_carry;
            f32 dz_carry;

            menu_helper_18(
                &carry_state->offset_pos.x,
                &carry_state->offset_pos.y,
                &carry_state->offset_pos.z,
                JFG_COLL_CARRY_RADIUS,
                sec_hitbox
            );
            dx_carry = carry_state->offset_pos.x - orig_offset.x;
            dy_carry = carry_state->offset_pos.y - orig_offset.y;
            dz_carry = carry_state->offset_pos.z - orig_offset.z;
            primary_obj->pos.x += dx_carry;
            primary_obj->pos.y += dy_carry;
            primary_obj->pos.z += dz_carry;
            prim_hitbox->pos.x += dx_carry;
            prim_hitbox->pos.y += dy_carry;
            prim_hitbox->pos.z += dz_carry;
            return 0;
        }
        if (primary_type == JFG_COLL_OBJ_TYPE_SHOT_LOW) {
            JfgHazardCollState *prim_state = primary_obj->state_ptr;

            if ((prim_state->head.flags_word & JFG_COLL_STATE_FLAG_BIT3) != 0U) {
                controlAlterMood(secondary_obj, JFG_COLL_MOOD_ALERT);
                TrapDanglingJump(primary_obj, NULL, 0.0f);
                return 0;
            }
            if (primary_obj->model_id == JFG_COLL_PLAYER_SPECIAL_MODEL) {
                prim_hitbox->flags_06 = -0x400;
                return 0;
            }
            if (prim_hitbox->spheres == NULL) {
                if ((prim_state->head.bytes.flags_02 & JFG_COLL_HAZARD_FLAG_NO_LOCK) == 0U) {
                    JfgPlayerCollState *sec_state = secondary_obj->state_ptr;

                    sec_state->flags_190 |= JFG_COLL_PLAYER_FLAG_190_HIT;
                }
                return 0;
            }
        } else if ((primary_type == JFG_COLL_OBJ_TYPE_SPECIAL_3D) ||
                   (primary_type == JFG_COLL_OBJ_TYPE_IGNORE_86)) {
            return 0;
        }
    }

    if ((secondary_type == JFG_COLL_OBJ_TYPE_SHOT_LOW) &&
        (primary_type == JFG_COLL_OBJ_TYPE_SPECIAL_3D)) {
        return 0;
    }

    switch (primary_type) {
    case JFG_COLL_OBJ_TYPE_IGNORED_97:
        return 0;

    case JFG_COLL_OBJ_TYPE_PICKUP_OR_SHOT: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;
        JfgCollObjTypeInfo *sec_type_info = secondary_obj->type_info;

        if ((sec_type_info->flags_14 & JFG_COLL_TYPE_FLAG_PASSTHROUGH) != 0U) {
            TrapDanglingJump(primary_obj, jfgOpaqueAsS32Ptr(prim_state), 0.0f);
            return 0;
        }
        if (secondary_type == JFG_COLL_OBJ_TYPE_TRIGGER_57) {
            sec_hitbox->flags_06 = 0;
            prim_state->flags_82 |= JFG_COLL_SHOT_FLAG_DETONATED;
            prim_state->latched_obj = prim_state->owner_obj;
            return 0;
        }
        if (secondary_type == JFG_COLL_OBJ_TYPE_SHOT_LOW) {
            JfgHazardCollState *sec_state = secondary_obj->state_ptr;
            JfgTrapHitState *hit_res = jfgS32AsOpaquePtr(TrapDanglingJump(secondary_obj, NULL, 0.0f));

            if ((prim_state->flags_82 & JFG_COLL_SHOT_FLAG_DETONATED) == 0U) {
                jfgSndPlayXYZPos(
                    JFG_COLL_SFX_SHOT_HIT,
                    primary_obj->pos,
                    JFG_COLL_SFX_FLAG_WORLD_POS,
                    NULL
                );
            }
            if ((hit_res != NULL) && ((hit_res->flags_24 & JFG_COLL_STATE_FLAG_BIT3) != 0U)) {
                TrapDanglingJump(secondary_obj, jfgOpaqueAsS32Ptr(primary_obj), 0.0f);
                prim_state->flags_82 |= JFG_COLL_SHOT_FLAG_DETONATED;
                prim_state->latched_obj = prim_state->owner_obj;
                if ((sec_state->head.flags_word & JFG_COLL_STATE_FLAG_BIT3) == 0U) {
                    mainIncreaseWeaponKills(JFG_COLL_WEAPON_INDEX_9);
                    mainIncreaseWeaponHits(JFG_COLL_WEAPON_INDEX_9);
                }
            } else {
                TrapDanglingJump(primary_obj, jfgOpaqueAsS32Ptr(prim_state), 0.0f);
                if ((sec_state->head.flags_word & JFG_COLL_STATE_FLAG_BIT3) == 0U) {
                    mainIncreaseWeaponHits(JFG_COLL_WEAPON_INDEX_9);
                }
            }
            return 0;
        }
        if (secondary_type == JFG_COLL_OBJ_TYPE_PLAYER) {
            jfgSndPlayXYZPos(
                JFG_COLL_SFX_SHOT_HIT,
                primary_obj->pos,
                JFG_COLL_SFX_FLAG_WORLD_POS,
                NULL
            );
            prim_state->flags_82 |= JFG_COLL_SHOT_FLAG_DETONATED;
            prim_state->latched_obj = prim_state->owner_obj;
            sec_hitbox->collided_obj = primary_obj;
            jfgDecapitatePlayerObj(secondary_obj);
            mainIncreaseWeaponKills(JFG_COLL_WEAPON_INDEX_9);
            mainIncreaseWeaponHits(JFG_COLL_WEAPON_INDEX_9);
        }
        return 0;
    }

    case JFG_COLL_OBJ_TYPE_MINE_9A:
        jfgSndPlayXYZPos(
            JFG_COLL_SFX_MINE_POP,
            primary_obj->pos,
            JFG_COLL_SFX_FLAG_WORLD_POS,
            NULL
        );
        explosionStart(
            JFG_COLL_EXPLOSION_MINE,
            (s16)(s32)primary_obj->pos.x,
            (s16)(s32)primary_obj->pos.y,
            (s16)(s32)primary_obj->pos.z,
            JFG_COLL_EXPLOSION_POWER,
            0
        );
        objFreeObject(primary_obj);
        return 0;

    case JFG_COLL_OBJ_TYPE_CRATE_9B: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;

        prim_state->timer_08 = 0;
        return 0;
    }

    case JFG_COLL_OBJ_TYPE_HAZARD_A1: {
        JfgWeaponCollState *prim_state = primary_obj->state_ptr;

        if ((secondary_type == JFG_COLL_OBJ_TYPE_SHOT_LOW) ||
            (secondary_type == JFG_COLL_OBJ_TYPE_PLAYER)) {
            f32 health_alpha = (*primary_obj->health_ptr) * 255.0f;
            u8 flash_param = secondary_obj->type_info->param_2F;

            (void)flash_param;
            /* TODO: overlay stub takes (pos.x, pos.y, pos.z, alpha, param_2F); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
            TrapDanglingJump(NULL, jfgS32AsPtr((s32)health_alpha), primary_obj->pos.x);
        }
        explosionStart(
            JFG_COLL_EXPLOSION_HAZARD,
            (s16)(s32)primary_obj->pos.x,
            (s16)(s32)primary_obj->pos.y,
            (s16)(s32)primary_obj->pos.z,
            JFG_COLL_EXPLOSION_POWER,
            0
        );
        prim_state->timer_08 = 0;
        primary_obj->active_39 = 0;
        return 0;
    }

    case JFG_COLL_OBJ_TYPE_LINKED_A6:
    case JFG_COLL_OBJ_TYPE_LINKED_A7: {
        JfgPlayerCollState *prim_state = primary_obj->state_ptr;

        prim_state->sub_mode = JFG_COLL_STATE_SUBMODE_5;
        return 0;
    }

    default:
        break;
    }

    mass_a = hit_a->inv_mass;
    mass_b = hit_b->inv_mass;
    if (mass_a < 0.0f) {
        if ((type_a == JFG_COLL_OBJ_TYPE_PLAYER) && (mass_b < 0.0f)) {
            weight_a = 1.0f;
            weight_b = 0.0f;
        } else {
            weight_a = 0.0f;
            weight_b = 1.0f;
        }
    } else if (mass_b < 0.0f) {
        if ((obj_b->obj_type == JFG_COLL_OBJ_TYPE_PLAYER) && (mass_a < 0.0f)) {
            weight_a = 0.0f;
            weight_b = 1.0f;
        } else {
            weight_a = 1.0f;
            weight_b = 0.0f;
        }
    } else {
        f32 total_mass = mass_a + mass_b;

        weight_b = mass_b / total_mass;
        weight_a = mass_a / total_mass;
    }

    dx = hit_b->pos.x - hit_a->pos.x;
    dy = hit_b->pos.y - hit_a->pos.y;
    dz = hit_b->pos.z - hit_a->pos.z;
    combined_radius = hit_a->radius + hit_b->radius;

    if ((type_a == JFG_COLL_OBJ_TYPE_PLAYER) && (hit_b->spheres != NULL)) {
        menu_helper_17(obj_a, hit_a, obj_b, hit_b);
    } else if ((obj_b->obj_type == JFG_COLL_OBJ_TYPE_PLAYER) && (hit_a->spheres != NULL)) {
        menu_helper_17(obj_b, hit_b, obj_a, hit_a);
    } else if ((hit_a->mode_30 == JFG_COLL_HITBOX_MODE_2D_XZ) ||
               (hit_b->mode_30 == JFG_COLL_HITBOX_MODE_2D_XZ)) {
        f32 dist_xz = sqrtf((dx * dx) + (dz * dz));

        if (dist_xz != 0.0f) {
            f32 scale = (combined_radius / dist_xz) - 1.0f;

            dx *= scale;
            dz *= scale;
        }
        if (weight_a > 0.0f) {
            menu_helper_21(
                obj_a,
                hit_a,
                hit_a->pos.x,
                hit_a->anchor.y,
                hit_a->pos.z,
                hit_a->pos.x - (dx * weight_a),
                hit_a->pos.y,
                hit_a->pos.z - (dz * weight_a)
            );
        }
        if (weight_b > 0.0f) {
            menu_helper_21(
                obj_b,
                hit_b,
                hit_b->pos.x,
                hit_b->anchor.y,
                hit_b->pos.z,
                hit_b->pos.x + (dx * weight_b),
                hit_b->pos.y,
                hit_b->pos.z + (dz * weight_b)
            );
        }
    } else {
        f32 dist_xyz = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

        if (dist_xyz != 0.0f) {
            f32 scale = (combined_radius / dist_xyz) - 1.0f;

            dx *= scale;
            dy *= scale;
            dz *= scale;
        }
        if (weight_a > 0.0f) {
            menu_helper_21(
                obj_a,
                hit_a,
                hit_a->pos.x,
                hit_a->pos.y,
                hit_a->pos.z,
                hit_a->pos.x - (dx * weight_a),
                hit_a->pos.y - (dy * weight_a),
                hit_a->pos.z - (dz * weight_a)
            );
        }
        if (weight_b > 0.0f) {
            menu_helper_21(
                obj_b,
                hit_b,
                hit_b->pos.x,
                hit_b->pos.y,
                hit_b->pos.z,
                hit_b->pos.x + (dx * weight_b),
                hit_b->pos.y + (dy * weight_b),
                hit_b->pos.z + (dz * weight_b)
            );
        }
    }

    hit_a->flags_0A |= JFG_COLL_HITBOX_FLAG_COLLIDED;
    hit_a->collided_obj = obj_b;
    hit_b->flags_0A |= JFG_COLL_HITBOX_FLAG_COLLIDED;
    hit_b->collided_obj = obj_a;

    return 0;
}
