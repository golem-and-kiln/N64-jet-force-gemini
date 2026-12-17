/* Projectile and beam collision-resolution step handler for hitUpdate. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b02.h"

static void hitApplyImpactImpulse(
    JfgMenuHitObject *hit_obj,
    const JfgMenuHitObject *proj,
    f32 vel_dt
) {
    if ((hit_obj->flags_7C == NULL) || (proj->obj_type == JFG_MENU_OBJ_TYPE_BEAM_98)) {
        return;
    }

    hit_obj->vel.x += proj->vel.x * vel_dt;
    hit_obj->vel.y += proj->vel.y * vel_dt;
    hit_obj->vel.z += proj->vel.z * vel_dt;

    if (hit_obj->obj_type == JFG_MENU_OBJ_TYPE_CRATE_40) {
        OpaquePtr state_raw = hit_obj->state_ptr;
        JfgMenuHitObjState40 *crate_state = state_raw;

        crate_state->rot_18[0] = (s16)mathRnd(-JFG_MENU_HIT_RAND_RANGE, JFG_MENU_HIT_RAND_RANGE);
        crate_state->rot_18[1] = (s16)mathRnd(-JFG_MENU_HIT_RAND_RANGE, JFG_MENU_HIT_RAND_RANGE);
        crate_state->rot_18[2] = (s16)mathRnd(-JFG_MENU_HIT_RAND_RANGE, JFG_MENU_HIT_RAND_RANGE);
    } else if (hit_obj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_99) {
        OpaquePtr state_raw = hit_obj->state_ptr;
        JfgMenuHitProjStateGeneric *spin_state = state_raw;

        spin_state->rot_7A[0] = (s16)mathRnd(-JFG_MENU_HIT_RAND_RANGE, JFG_MENU_HIT_RAND_RANGE);
        spin_state->rot_7A[1] = (s16)mathRnd(-JFG_MENU_HIT_RAND_RANGE, JFG_MENU_HIT_RAND_RANGE);
        spin_state->rot_7A[2] = (s16)mathRnd(-JFG_MENU_HIT_RAND_RANGE, JFG_MENU_HIT_RAND_RANGE);
        spin_state->spin_state_30 = 0;
    }

    *hit_obj->flags_7C &= (u8)~0x02U;
}

static u8 hitResolveWeaponCode(const JfgMenuHitObject *proj) {
    u8 weapon_code = JFG_MENU_HIT_WEAPON_DEFAULT;
    OpaquePtr state_raw = proj->state_ptr;

    switch (proj->obj_type) {
    case JFG_MENU_OBJ_TYPE_BEAM_98:
        weapon_code = 4U;
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_9E: {
        const JfgMenuHitProjStateGeneric *proj_state = state_raw;
        weapon_code = (u8)proj_state->weapon_id_39;
        break;
    }
    case JFG_MENU_OBJ_TYPE_PROJ_A2: {
        const JfgMenuHitProjStateA2 *proj_state = state_raw;
        weapon_code = (u8)proj_state->weapon_id;
        break;
    }
    case JFG_MENU_OBJ_TYPE_PROJ_A3:
        weapon_code = 3U;
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_A4:
        weapon_code = 0x0EU;
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_A8: {
        const JfgMenuHitProjStateGeneric *proj_state = state_raw;
        weapon_code = (u8)proj_state->weapon_id_08;
        break;
    }
    default:
        break;
    }

    return weapon_code & JFG_MENU_HIT_FLAG_WEAPON_MASK;
}

static s32 hitNotifyActorTarget(
    JfgMenuHitObject *hit_obj,
    JfgMenuHitbox *hit_box,
    JfgMenuHitObject *source_obj,
    JfgMenuHitActorState **out_actor_state
) {
    OpaquePtr state_raw = hit_obj->state_ptr;
    JfgMenuHitActorState *actor_state = state_raw;

    *out_actor_state = actor_state;
    if (source_obj == NULL) {
        return 1;
    }

    if (source_obj->obj_type == JFG_MENU_OBJ_TYPE_ACTOR) {
        OpaquePtr src_state_raw = source_obj->state_ptr;
        const JfgMenuHitActorState *src_actor = src_state_raw;

        if (src_actor->target_obj == actor_state->target_obj) {
            OpaquePtr tgt_state_raw = actor_state->target_obj->state_ptr;
            const JfgMenuHitTargetState *tgt_state = tgt_state_raw;

            if ((tgt_state->flags_28 & JFG_MENU_HIT_TARGET_FRIENDLY) == 0U) {
                return 0;
            }
        }
    }

    if (mathRnd(1, 0x0A) < 4) {
        actor_state->attacker_obj = source_obj;
    }

    if (source_obj->obj_type == JFG_MENU_OBJ_TYPE_PLAYER) {
        jfgMenuTrapPlayerHitActor(hit_obj, source_obj);
        hit_box->hit_flags |= JFG_MENU_HIT_FLAG_PLAYER_HIT;
    }

    return 1;
}

static void hitRecordWeaponStat(
    s32 is_kill,
    const JfgMenuHitObject *proj,
    const JfgMenuHitObject *source_obj
) {
    OpaquePtr state_raw = proj->state_ptr;
    s32 stat_weapon = -1;

    switch (proj->obj_type) {
    case JFG_MENU_OBJ_TYPE_BEAM_98:
        if (is_kill != 0) {
            stat_weapon = 4;
        }
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_99:
        if (is_kill == 0) {
            stat_weapon = 9;
        }
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_9E: {
        const JfgMenuHitProjStateGeneric *proj_state = state_raw;
        stat_weapon = (s32)proj_state->weapon_id_39;
        break;
    }
    case JFG_MENU_OBJ_TYPE_PROJ_A2:
        if ((source_obj != NULL) && (source_obj->obj_type == JFG_MENU_OBJ_TYPE_PLAYER)) {
            const JfgMenuHitProjStateA2 *proj_state = state_raw;
            stat_weapon = (s32)proj_state->weapon_id;
        }
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_A3:
        stat_weapon = 3;
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_A4:
        if (is_kill != 0) {
            stat_weapon = 0x0E;
        }
        break;
    case JFG_MENU_OBJ_TYPE_PROJ_A8:
        if (is_kill != 0) {
            const JfgMenuHitProjStateGeneric *proj_state = state_raw;
            stat_weapon = (s32)proj_state->weapon_id_08;
        }
        break;
    default:
        break;
    }

    if (stat_weapon >= 0) {
        if (is_kill != 0) {
            mainIncreaseWeaponKills(stat_weapon);
        } else {
            mainIncreaseWeaponHits(stat_weapon);
        }
    }
}

static s16 hitComputeScaledDamage(
    const JfgMenuHitbox *proj_box,
    const JfgMenuHitPart *hit_part,
    s16 prev_hit_hp,
    f32 dmg_scale
) {
    u8 armor = hit_part->armor;

    if (armor == JFG_MENU_HIT_ARMOR_FULL_ATK) {
        return proj_box->hp;
    }
    if (armor == JFG_MENU_HIT_ARMOR_FULL_HP) {
        return prev_hit_hp;
    }
    return (s16)(s32)((f32)proj_box->hp * dmg_scale * (f32)armor);
}

static void hitApplyDamageAndPosition(
    JfgHitUpdateState *st,
    JfgMenuHitObject *proj,
    JfgMenuHitbox *proj_box,
    JfgMenuHitObject *hit_obj,
    JfgMenuHitbox *hit_box,
    JfgMenuHitPart *hit_part,
    const JfgMenuHitVectorResult *entry,
    s16 prev_hit_hp
) {
    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_9B) && (prev_hit_hp > 0)) {
        OpaquePtr state_raw = hit_obj->state_ptr;
        JfgMenuHitObjState9B *target_state = state_raw;

        target_state->target_state_08 = 0;
    } else if (!jfgMenuHitPartIsRootBox(hit_box, hit_part) &&
               ((hit_part->flags & JFG_MENU_HIT_PART_PASS_THROUGH) != 0U)) {
        proj_box->hp = 0;
    } else {
        s16 damage = hitComputeScaledDamage(proj_box, hit_part, prev_hit_hp, st->tmp_f26);
        s16 atk_hp = proj_box->hp;
        s16 cur_hp = hit_box->hp;

        hit_part->damage_accum = (s16)(hit_part->damage_accum + damage);
        if (cur_hp >= atk_hp) {
            proj_box->hp = 0;
        } else if (cur_hp > 0) {
            proj_box->hp = (s16)(atk_hp - cur_hp);
        }
        hit_box->hp = (s16)(hit_box->hp - damage);
    }

    if (proj_box->hp <= 0) {
        if (proj->obj_type == JFG_MENU_OBJ_TYPE_BEAM_98) {
            OpaquePtr beam_raw = st->stk_E4;
            JfgMenuHitBeamState98 *beam_state = beam_raw;

            beam_state->hit_pos = entry->hit_pos;
        } else if (proj->obj_type == JFG_MENU_OBJ_TYPE_BEAM_AE) {
            OpaquePtr beam_raw = st->stk_E0;
            JfgMenuHitBeamStateAE *beam_state = beam_raw;

            beam_state->hit_pos = entry->hit_pos;
        } else {
            proj->pos = entry->hit_pos;
        }
    }
}

static void hitApplyPlayerKnockback(
    const JfgMenuHitbox *proj_box,
    JfgMenuHitObject *source_obj
) {
    OpaquePtr src_state_raw;
    JfgMenuHitProjState2C *proj_state;
    u8 flags_13;
    s16 angle;
    JfgMenuHitObject *player_obj;
    JfgMenuHitPlayerState *player_state;
    OpaquePtr player_state_raw;

    if (source_obj == NULL) {
        return;
    }

    src_state_raw = source_obj->state_ptr;
    proj_state = src_state_raw;
    flags_13 = proj_state->flags_13;
    if ((flags_13 >> 4) != 0U) {
        return;
    }

    proj_state->flags_13 = (u8)(flags_13 | 0xF0U);
    angle = (s16)Arctanf(
        proj_box->pos.x - proj_box->prev_pos.x,
        proj_box->pos.z - proj_box->prev_pos.z
    );
    player_obj = jfgMenuHitGetPlayerObj(0);
    player_state_raw = player_obj->state_ptr;
    player_state = player_state_raw;
    player_state->knockback_timer = JFG_MENU_HIT_KNOCKBACK_TIMER;
    player_state->knockback_vx = Sinf((u32)(s32)angle) * JFG_MENU_HIT_KNOCKBACK_SPEED;
    player_state->knockback_vz = Cosf((s32)angle) * JFG_MENU_HIT_KNOCKBACK_SPEED;
}

static void hitUpdateActorMood(
    const JfgMenuHitObject *proj,
    const JfgMenuHitObject *hit_obj,
    JfgMenuHitObject *source_obj,
    s32 killed
) {
    if ((source_obj == NULL) || (hit_obj->hitbox == NULL)) {
        return;
    }
    if ((proj->obj_type != JFG_MENU_OBJ_TYPE_PROJ_A2) &&
        (proj->obj_type != JFG_MENU_OBJ_TYPE_PROJ_9E)) {
        return;
    }
    if ((hit_obj->obj_type != JFG_MENU_OBJ_TYPE_ACTOR) ||
        (source_obj->obj_type != JFG_MENU_OBJ_TYPE_PLAYER)) {
        return;
    }

    if (hit_obj->sub_id == JFG_MENU_HIT_SUB_ID_SPECIAL) {
        controlAlterMood(
            source_obj,
            (killed != 0) ? JFG_MENU_MOOD_KILL_SPECIAL : JFG_MENU_MOOD_HIT_SPECIAL
        );
    } else {
        controlAlterMood(
            source_obj,
            (killed != 0) ? JFG_MENU_MOOD_KILL_NORMAL : JFG_MENU_MOOD_HIT_NORMAL
        );
    }
}

void hitUpdateStepTail(JfgHitUpdateState *st) {
    OpaquePtr proj_raw;
    OpaquePtr proj_box_raw;
    OpaquePtr source_raw;
    OpaquePtr hit_obj_raw;
    OpaquePtr hit_box_raw;
    OpaquePtr hit_part_raw;
    JfgMenuHitObject *proj;
    JfgMenuHitbox *proj_box;
    JfgMenuHitObject *source_obj;
    JfgMenuHitObject *hit_obj;
    JfgMenuHitbox *hit_box;
    JfgMenuHitPart *hit_part;
    JfgMenuHitVectorResult *entry;
    JfgMenuHitActorState *actor_state = NULL;
    s32 angle_diff;
    s32 hit_from_behind;
    u8 weapon_code;
    s16 prev_hit_hp;
    s32 killed = 0;

    if (st == NULL) {
        return;
    }

    proj_raw = st->tmp_s4_3;
    proj_box_raw = st->tmp_s7_3;
    source_raw = st->loc_s5;
    hit_obj_raw = st->loc_s2;
    hit_box_raw = st->loc_s3;
    hit_part_raw = st->loc_s1;

    proj = proj_raw;
    proj_box = proj_box_raw;
    source_obj = source_raw;
    hit_obj = hit_obj_raw;
    hit_box = hit_box_raw;
    hit_part = hit_part_raw;
    entry = jfgMenuHitGetStepEntry(st);

    st->stk_68 = st->stk_138 * JFG_MENU_HIT_ENTRY_STRIDE;

    if ((proj == NULL) || (proj_box == NULL) || (hit_obj == NULL) || (hit_box == NULL) || (hit_part == NULL)) {
        st->loc_fp += JFG_MENU_HIT_ENTRY_STRIDE;
        if ((st->loc_fp >= st->stk_68) || ((proj_box != NULL) && (proj_box->hp <= 0))) {
            st->stk_13C += 1;
            st->stk_7C += 4;
        }
        return;
    }

    hit_box->hit_flags &= (u8)~JFG_MENU_HIT_FLAG_PLAYER_HIT;
    hit_box->last_hit_part = (s8)jfgMenuHitPartIndex(hit_box, hit_part);

    hitApplyImpactImpulse(hit_obj, proj, st->tmp_f20);

    angle_diff = (s16)mathDiffAngle(
        (s32)hit_obj->rot_x,
        Arctanf(proj->pos.x - proj->hitbox->prev_pos.x, proj->pos.z - proj->hitbox->prev_pos.z)
    );
    hit_from_behind = (angle_diff >= JFG_MENU_HIT_ANGLE_QUADRANT) ||
                      (angle_diff < JFG_MENU_HIT_ANGLE_NEG_LIMIT);
    hit_box->hit_flags = (u8)((hit_from_behind ? JFG_MENU_HIT_FLAG_FROM_BEHIND : 0U) |
                              (hit_box->hit_flags & (u8)~JFG_MENU_HIT_FLAG_FROM_BEHIND));

    weapon_code = hitResolveWeaponCode(proj);
    hit_box->hit_flags = (u8)((weapon_code & JFG_MENU_HIT_FLAG_WEAPON_MASK) |
                              (hit_box->hit_flags & (u8)~JFG_MENU_HIT_FLAG_WEAPON_MASK));

    if (hit_obj->obj_type == JFG_MENU_OBJ_TYPE_ACTOR) {
        if (hitNotifyActorTarget(hit_obj, hit_box, source_obj, &actor_state) == 0) {
            st->loc_fp += JFG_MENU_HIT_ENTRY_STRIDE;
            if ((st->loc_fp >= st->stk_68) || (proj_box->hp <= 0)) {
                st->stk_13C += 1;
                st->stk_7C += 4;
            }
            return;
        }
        jfgMenuHitStoreActorState(st, actor_state);
    }

    if ((proj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_A3) ||
        (proj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_A2) ||
        (proj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_99)) {
        jfgMenuHitPlaySfxXYZ(JFG_MENU_HIT_SFX_PROJECTILE_HIT, hit_obj->pos, 4U);
    }

    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_ACTOR) &&
        (hit_box->hp > 0) &&
        (actor_state != NULL) &&
        ((actor_state->flags & JFG_MENU_HIT_ACTOR_NO_STATS) == 0U)) {
        hitRecordWeaponStat(0, proj, source_obj);
    }

    prev_hit_hp = hit_box->hp;
    if (entry != NULL) {
        hitApplyDamageAndPosition(st, proj, proj_box, hit_obj, hit_box, hit_part, entry, prev_hit_hp);
    }

    if (hit_obj->obj_type == JFG_MENU_OBJ_TYPE_PLAYER) {
        if ((prev_hit_hp >= JFG_MENU_HIT_PLAYER_KILL_HP_MIN) &&
            (hit_box->hp < JFG_MENU_HIT_PLAYER_KILL_HP_MIN)) {
            killed = 1;
        }
    } else if ((prev_hit_hp > 0) && (hit_box->hp <= 0)) {
        killed = 1;
    }

    if (killed != 0) {
        if (multiPlayerGame != 0U) {
            if (source_obj != NULL) {
                hitPlayerKilledPlayer(source_obj, hit_obj);
            }
        } else if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_ACTOR) &&
                   (actor_state != NULL) &&
                   ((actor_state->flags & JFG_MENU_HIT_ACTOR_NO_STATS) == 0U)) {
            hitRecordWeaponStat(1, proj, source_obj);
        }
    }

    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_PLAYER) &&
        (proj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_2C)) {
        hitApplyPlayerKnockback(proj_box, source_obj);
    }

    if ((hit_obj->obj_type == JFG_MENU_OBJ_TYPE_ACTOR) &&
        (st->stk_11C != (s32)hit_box->hp) &&
        (proj->obj_type != JFG_MENU_OBJ_TYPE_BEAM_98) &&
        (entry != NULL)) {
        s32 alpha = 0xFF;

        if (hit_obj->health_ptr != NULL) {
            alpha = (s32)(*hit_obj->health_ptr * 255.0f);
        }
        jfgMenuTrapSpawnHitEffect(entry->hit_pos, alpha, hit_obj->type_info->hit_effect_type);
    }

    hitUpdateActorMood(proj, hit_obj, source_obj, killed);

    if (proj->obj_type == JFG_MENU_OBJ_TYPE_PROJ_97) {
        jfgMenuTrapHitObjectCallback(hit_obj, proj, entry);
    }
    if (hit_obj->obj_type == JFG_MENU_OBJ_TYPE_TARGET_6C) {
        jfgMenuTrapHitObjectCallback(hit_obj, proj, entry);
    }

    st->loc_fp += JFG_MENU_HIT_ENTRY_STRIDE;
    if ((st->loc_fp >= st->stk_68) || (proj_box->hp <= 0)) {
        st->stk_13C += 1;
        st->stk_7C += 4;
    }
}
