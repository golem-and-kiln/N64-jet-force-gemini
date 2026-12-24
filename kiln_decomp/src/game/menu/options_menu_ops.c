/* Hitbox collision update, damage/kill dispatch, and line-of-sight raycast queries. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b03.h"

static void hitCollectObjects(s32 *out_defender_count, s32 *out_attacker_count) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 defender_count = 0;
    s32 attacker_count = 0;
    JfgHitObject **obj_list;
    s32 i;

    obj_list = jfgHitGetObjList(&start_idx, &end_idx);
    gEngineStateVar_581 = 0;

    for (i = start_idx; i < end_idx; i++) {
        JfgHitObject *obj = obj_list[i];
        s16 obj_type = obj->obj_type;
        Wave3bMenuRenderJfgHitbox *hitbox;

        if (obj_type == JFG_HIT_OBJ_TYPE_ACTOR) {
            Wave3bMenuRenderJfgHitActorState *actor = obj->state_ptr;
            if (actor->health <= 0 || actor->inactive_flag != 0) {
                continue;
            }
        }

        hitbox = obj->hitbox;
        if (hitbox == NULL) {
            continue;
        }

        if (obj_type == JFG_HIT_OBJ_TYPE_BEAM_98) {
            JfgHitBeamState98 *beam98 = obj->state_ptr;
            hitbox->prev_pos = obj->pos;
            hitbox->pos = beam98->hit_pos;
        } else if (obj_type == JFG_HIT_OBJ_TYPE_BEAM_AE) {
            JfgHitBeamStateAE *beamAE = obj->state_ptr;
            hitbox->prev_pos = obj->pos;
            hitbox->pos = beamAE->hit_pos;
        } else {
            hitbox->prev_pos = hitbox->pos;
            if (obj_type == JFG_HIT_OBJ_TYPE_PATH_ANCHOR) {
                Vec3f *anchor_pos = obj->state_ptr;
                hitbox->pos = *anchor_pos;
            } else {
                hitbox->pos = obj->pos;
            }
        }

        if ((hitbox->offset_x | hitbox->offset_y | hitbox->offset_z) != 0) {
            Vec3f offset;
            offset.x = (f32)hitbox->offset_x;
            offset.y = (f32)hitbox->offset_y;
            offset.z = (f32)hitbox->offset_z;
            jfgHitPointListRPY(1, &obj->rot_x, &offset, &offset);
            hitbox->pos.x += offset.x * obj->scale;
            hitbox->pos.y += offset.y * obj->scale;
            hitbox->pos.z += offset.z * obj->scale;
        }

        if ((hitbox->active_flags & JFG_HIT_ACTIVE_RECORD_SHADOW) &&
            (gEngineStateVar_581 < JFG_HIT_MAX_SHADOW_OBJS)) {
            JfgHitShadowState *shadow = obj->shadow;
            if (shadow->active == 0) {
                shadow->pos = obj->pos;
                shadow->rot_x = obj->rot_x;
                shadow->rot_y = obj->rot_y;
                shadow->active = 1;
                shadow->rot_z = obj->rot_z;
            }
            jfgHitSetShadowObj(gEngineStateVar_581, obj);
            gEngineStateVar_581 += 1;
        }

        if (hitbox->state_flags & JFG_HIT_STATE_ENABLED) {
            if ((hitbox->active_flags & JFG_HIT_ACTIVE_ATTACKER) &&
                (attacker_count < JFG_HIT_MAX_QUEUE_OBJS)) {
                jfgHitSetAttackerObj(attacker_count, obj);
                attacker_count += 1;
            }

            if ((hitbox->active_flags & JFG_HIT_ACTIVE_DEFENDER_MASK) &&
                (defender_count < JFG_HIT_MAX_QUEUE_OBJS)) {
                jfgHitSetDefenderObj(defender_count, obj);
                defender_count += 1;
                hitbox->hit_timer = 0;
                hitbox->state_flags = (u16)(hitbox->state_flags & ~JFG_HIT_STATE_CLEAR_MASK);
                jfgHitSetupObjectParts(obj, hitbox);
            }
        }
    }

    *out_defender_count = defender_count;
    *out_attacker_count = attacker_count;
}

static void hitResolveDefenderOverlaps(s32 defender_count) {
    JfgHitObject **defenders = jfgHitGetDefenderList();
    s32 i;
    s32 j;

    for (i = 0; i < defender_count; i++) {
        JfgHitObject *obj_a = defenders[i];
        Wave3bMenuRenderJfgHitbox *hitbox_a = obj_a->hitbox;

        if (!(hitbox_a->active_flags & JFG_HIT_ACTIVE_PUSHABLE)) {
            continue;
        }

        for (j = 0; j < defender_count; j++) {
            JfgHitObject *obj_b;
            Wave3bMenuRenderJfgHitbox *hitbox_b;
            f32 sum_r;
            f32 dx;
            f32 dz;

            if (i == j) {
                continue;
            }

            obj_b = defenders[j];
            if (obj_a->obj_type == JFG_HIT_OBJ_TYPE_ACTOR &&
                obj_b->obj_type == JFG_HIT_OBJ_TYPE_ACTOR) {
                if (jfgTrapActorPairCollision(obj_a, obj_b) == 0) {
                    continue;
                }
            }

            hitbox_b = obj_b->hitbox;
            sum_r = hitbox_a->radius_xz + hitbox_b->radius_xz;
            dx = hitbox_a->pos.x - hitbox_b->pos.x;
            dz = hitbox_a->pos.z - hitbox_b->pos.z;
            if (((dx * dx) + (dz * dz)) >= (sum_r * sum_r)) {
                continue;
            }

            if ((hitbox_a->pos.y - hitbox_a->half_height) >
                (hitbox_b->pos.y + hitbox_b->half_height)) {
                continue;
            }
            if ((hitbox_b->pos.y - hitbox_b->half_height) >
                (hitbox_a->pos.y + hitbox_a->half_height)) {
                continue;
            }

            jfgHitResolveOverlap(obj_a, hitbox_a, obj_b, hitbox_b);
        }
    }
}

static JfgHitObject *hitGetAttackerSource(
    JfgHitObject *atk_obj,
    JfgHitBeamState98 **out_beam98,
    JfgHitBeamStateAE **out_beamAE,
    JfgHitProjStateA2 **out_projA2
) {
    JfgHitProjStateGeneric *generic_state = atk_obj->state_ptr;

    switch (atk_obj->obj_type) {
    case JFG_HIT_OBJ_TYPE_PROJ_2C:
        return generic_state->source_00;
    case JFG_HIT_OBJ_TYPE_PROJ_97:
        return atk_obj;
    case JFG_HIT_OBJ_TYPE_BEAM_98: {
        JfgHitBeamState98 *beam98 = atk_obj->state_ptr;
        *out_beam98 = beam98;
        return beam98->source_obj;
    }
    case JFG_HIT_OBJ_TYPE_PROJ_99:
    case JFG_HIT_OBJ_TYPE_PROJ_AA:
    case JFG_HIT_OBJ_TYPE_PROJ_AC:
    case JFG_HIT_OBJ_TYPE_PROJ_AD:
        return generic_state->source_00;
    case JFG_HIT_OBJ_TYPE_PROJ_9E:
        return generic_state->source_20;
    case JFG_HIT_OBJ_TYPE_PROJ_9F:
    case JFG_HIT_OBJ_TYPE_PROJ_A0:
    case JFG_HIT_OBJ_TYPE_PROJ_AB:
        return generic_state->source_10;
    case JFG_HIT_OBJ_TYPE_PROJ_A2: {
        JfgHitProjStateA2 *projA2 = atk_obj->state_ptr;
        *out_projA2 = projA2;
        return projA2->source_obj;
    }
    case JFG_HIT_OBJ_TYPE_PROJ_A3: {
        JfgHitProjStateA3 *projA3 = atk_obj->state_ptr;
        return projA3->source_obj;
    }
    case JFG_HIT_OBJ_TYPE_PROJ_A4:
    case JFG_HIT_OBJ_TYPE_PROJ_A5:
        return atk_obj->owner_obj;
    case JFG_HIT_OBJ_TYPE_PROJ_A8:
        return generic_state->source_0C;
    case JFG_HIT_OBJ_TYPE_BEAM_AE: {
        JfgHitBeamStateAE *beamAE = atk_obj->state_ptr;
        *out_beamAE = beamAE;
        return beamAE->source_obj;
    }
    default:
        return NULL;
    }
}

static s32 hitGetWeaponStatId(JfgHitObject *atk_obj) {
    JfgHitProjStateGeneric *generic_state = atk_obj->state_ptr;

    switch (atk_obj->obj_type) {
    case JFG_HIT_OBJ_TYPE_BEAM_98:
        return 4;
    case JFG_HIT_OBJ_TYPE_PROJ_9E:
        return (s32)generic_state->weapon_id_39;
    case JFG_HIT_OBJ_TYPE_PROJ_A2: {
        JfgHitProjStateA2 *projA2 = atk_obj->state_ptr;
        return (s32)projA2->weapon_id;
    }
    case JFG_HIT_OBJ_TYPE_PROJ_A3:
        return 3;
    case JFG_HIT_OBJ_TYPE_PROJ_A4:
        return 0xE;
    case JFG_HIT_OBJ_TYPE_PROJ_A8:
        return (s32)generic_state->weapon_id_08;
    default:
        return (s32)JFG_HIT_WEAPON_DEFAULT;
    }
}

static void hitRecordWeaponHit(JfgHitObject *atk_obj, JfgHitObject *source_obj) {
    JfgHitProjStateGeneric *generic_state = atk_obj->state_ptr;

    switch (atk_obj->obj_type) {
    case JFG_HIT_OBJ_TYPE_PROJ_99:
        mainIncreaseWeaponHits(9);
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_9E:
        mainIncreaseWeaponHits((s32)generic_state->weapon_id_39);
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_A2:
        if (source_obj != NULL && source_obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) {
            JfgHitProjStateA2 *projA2 = atk_obj->state_ptr;
            mainIncreaseWeaponHits((s32)projA2->weapon_id);
        }
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_A3:
        mainIncreaseWeaponHits(3);
        break;
    default:
        break;
    }
}

static void hitRecordWeaponKill(JfgHitObject *atk_obj, JfgHitObject *source_obj) {
    JfgHitProjStateGeneric *generic_state = atk_obj->state_ptr;

    switch (atk_obj->obj_type) {
    case JFG_HIT_OBJ_TYPE_BEAM_98:
        mainIncreaseWeaponKills(4);
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_9E:
        mainIncreaseWeaponKills((s32)generic_state->weapon_id_39);
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_A2:
        if (source_obj != NULL && source_obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) {
            JfgHitProjStateA2 *projA2 = atk_obj->state_ptr;
            mainIncreaseWeaponKills((s32)projA2->weapon_id);
        }
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_A3:
        mainIncreaseWeaponKills(3);
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_A4:
        mainIncreaseWeaponKills(0xE);
        break;
    case JFG_HIT_OBJ_TYPE_PROJ_A8:
        mainIncreaseWeaponKills((s32)generic_state->weapon_id_08);
        break;
    default:
        break;
    }
}

static void hitApplyKnockbackAndSpin(
    JfgHitObject *atk_obj,
    JfgHitObject *hit_obj,
    f32 knockback_scale
) {
    if (hit_obj->flags_7C != NULL && atk_obj->obj_type != JFG_HIT_OBJ_TYPE_BEAM_98) {
        hit_obj->vel.x += atk_obj->vel.x * knockback_scale;
        hit_obj->vel.y += atk_obj->vel.y * knockback_scale;
        hit_obj->vel.z += atk_obj->vel.z * knockback_scale;

        if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_CRATE_40) {
            JfgHitObjState40 *crate = hit_obj->state_ptr;
            crate->rot_18[0] = (s16)mathRnd(-0x1388, 0x1388);
            crate->rot_18[1] = (s16)mathRnd(-0x1388, 0x1388);
            crate->rot_18[2] = (s16)mathRnd(-0x1388, 0x1388);
        } else if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_99) {
            JfgHitProjStateGeneric *state99 = hit_obj->state_ptr;
            state99->rot_7A[0] = (s16)mathRnd(-0x1388, 0x1388);
            state99->rot_7A[1] = (s16)mathRnd(-0x1388, 0x1388);
            state99->rot_7A[2] = (s16)mathRnd(-0x1388, 0x1388);
            state99->proj_state_30 = 0;
        }

        *hit_obj->flags_7C = (u8)(*hit_obj->flags_7C & ~0x02U);
    }
}

static s32 hitProcessSingleHit(
    JfgHitObject *atk_obj,
    Wave3bMenuRenderJfgHitbox *atk_hitbox,
    JfgHitObject *source_obj,
    JfgHitBeamState98 *beam98,
    JfgHitBeamStateAE *beamAE,
    JfgHitProjStateA2 *projA2,
    Wave3bMenuRenderJfgHitVectorResult *hit,
    f32 dmg_scale,
    f32 knockback_scale
) {
    JfgHitObject *hit_obj = hit->hit_obj;
    Wave3bMenuRenderJfgHitbox *hit_hitbox = hit->hitbox;
    JfgHitPart *hit_part = hit->part;
    s32 initial_hp = (s32)hit_hitbox->hp;
    Wave3bMenuRenderJfgHitActorState *hit_actor = NULL;
    s32 part_idx;
    s32 angle;
    s16 diff;
    u8 behind_bit;
    s32 weapon_id;
    s16 prev_hp;
    s32 killed;

    if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_ACTOR &&
        atk_obj->obj_type == JFG_HIT_OBJ_TYPE_BEAM_98) {
        jfgTrapNotifyHitBeam98(hit_obj);
    }

    if ((hit_part->flags & JFG_HIT_PART_FLAG_IMMUNE) ||
        (hit_part->armor == 0) ||
        (hit_hitbox->hp < 0)) {
        if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_A2 && hit_hitbox->hp >= 0) {
            projA2->hit_flag = 1;
            projA2->hit_timer = 0;
            atk_obj->pos = hit->hit_pos;
            return 1;
        }
        if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_A3 && hit_hitbox->hp >= 0) {
            JfgHitProjStateA3 *projA3 = atk_obj->state_ptr;
            projA3->hit_flag = 1;
            projA3->hit_timer = 0;
            atk_obj->pos = hit->hit_pos;
            return 1;
        }
        return 0;
    }

    part_idx = (s32)(((BytePtr)hit_part - (BytePtr)hit_hitbox->parts) / (s32)sizeof(JfgHitPart));
    hit_hitbox->hit_flags = (u8)(hit_hitbox->hit_flags & ~JFG_HIT_FLAG_PLAYER_HIT);
    hit_hitbox->last_hit_part = (s8)part_idx;

    hitApplyKnockbackAndSpin(atk_obj, hit_obj, knockback_scale);

    angle = Arctanf(
        atk_obj->pos.x - atk_hitbox->prev_pos.x,
        atk_obj->pos.z - atk_hitbox->prev_pos.z
    );
    diff = (s16)mathDiffAngle((s32)hit_obj->rot_x, angle);
    behind_bit = (diff >= 0x4000 || diff < -0x3FFF) ? JFG_HIT_FLAG_FROM_BEHIND : 0U;
    hit_hitbox->hit_flags = (u8)((hit_hitbox->hit_flags & ~JFG_HIT_FLAG_FROM_BEHIND) | behind_bit);

    weapon_id = hitGetWeaponStatId(atk_obj);
    hit_hitbox->hit_flags = (u8)((hit_hitbox->hit_flags & ~JFG_HIT_FLAG_WEAPON_MASK) |
        ((u32)weapon_id & JFG_HIT_FLAG_WEAPON_MASK));

    if (hit_obj != NULL && hit_obj->obj_type == JFG_HIT_OBJ_TYPE_ACTOR) {
        hit_actor = hit_obj->state_ptr;
        if (source_obj != NULL) {
            if (source_obj->obj_type == JFG_HIT_OBJ_TYPE_ACTOR) {
                Wave3bMenuRenderJfgHitActorState *src_actor = source_obj->state_ptr;
                if (src_actor->target_obj == hit_actor->target_obj) {
                    JfgHitTargetState *target_state = hit_actor->target_obj->state_ptr;
                    if (!(target_state->flags_28 & JFG_HIT_TARGET_FLAG_FRIENDLY)) {
                        return 0;
                    }
                }
            }
            if (mathRnd(1, 0xA) < 4) {
                hit_actor->attacker_obj = source_obj;
            }
            if (source_obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) {
                jfgTrapPlayerHitActor(hit_obj, source_obj);
                hit_hitbox->hit_flags = (u8)(hit_hitbox->hit_flags | JFG_HIT_FLAG_PLAYER_HIT);
            }
        }

        if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_A3 ||
            atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_A2 ||
            atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_99) {
            jfgHitPlaySfxXYZ(JFG_HIT_SFX_PROJECTILE_HIT, hit_obj->pos, 4U);
        }

        if (hit_hitbox->hp > 0 && !(hit_actor->flags & JFG_HIT_ACTOR_FLAG_NO_STATS)) {
            hitRecordWeaponHit(atk_obj, source_obj);
        }
    }

    prev_hp = hit_hitbox->hp;
    if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_9B && prev_hp > 0) {
        JfgHitObjState9B *state9B = hit_obj->state_ptr;
        state9B->obj_state_08 = 0;
    } else if (!jfgHitPartIsRootHitbox(hit_part, hit_hitbox) &&
               (hit_part->flags & JFG_HIT_PART_FLAG_ABSORB)) {
        atk_hitbox->hp = 0;
    } else {
        s16 dmg;
        s16 atk_dmg;
        s16 rem_hp;

        if (hit_part->armor == JFG_HIT_ARMOR_FULL_ATK) {
            dmg = atk_hitbox->hp;
        } else if (hit_part->armor == JFG_HIT_ARMOR_FULL_HP) {
            dmg = prev_hp;
        } else {
            dmg = (s16)(s32)((f32)atk_hitbox->hp * dmg_scale * (f32)hit_part->armor);
        }

        hit_part->damage_accum = (s16)(hit_part->damage_accum + dmg);
        atk_dmg = atk_hitbox->hp;
        rem_hp = hit_hitbox->hp;
        if (rem_hp >= atk_dmg) {
            atk_hitbox->hp = 0;
        } else if (rem_hp > 0) {
            atk_hitbox->hp = (s16)(atk_dmg - rem_hp);
        }
        hit_hitbox->hp = (s16)(hit_hitbox->hp - dmg);
    }

    if (atk_hitbox->hp <= 0) {
        if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_BEAM_98) {
            beam98->hit_pos = hit->hit_pos;
        } else if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_BEAM_AE) {
            beamAE->hit_pos = hit->hit_pos;
        } else {
            atk_obj->pos = hit->hit_pos;
        }
    }

    killed = 0;
    if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) {
        if (prev_hp >= JFG_HIT_PLAYER_KILL_HP_MIN &&
            hit_hitbox->hp < JFG_HIT_PLAYER_KILL_HP_MIN) {
            killed = 1;
        }
    } else if (prev_hp > 0 && hit_hitbox->hp <= 0) {
        killed = 1;
    }

    if (killed != 0) {
        if (multiPlayerGame != 0) {
            if (source_obj != NULL) {
                hitPlayerKilledPlayer(jfgHitObjToOpaque(source_obj), jfgHitObjToOpaque(hit_obj));
            }
        } else if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_ACTOR &&
                   !(hit_actor->flags & JFG_HIT_ACTOR_FLAG_NO_STATS)) {
            hitRecordWeaponKill(atk_obj, source_obj);
        }
    }

    if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER &&
        atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_2C) {
        JfgHitProjState2C *proj2C = source_obj->state_ptr;
        if ((proj2C->flags_13 >> 4) == 0) {
            s16 knock_yaw;
            JfgHitObject *player0;
            JfgHitPlayerState0 *player0_state;

            proj2C->flags_13 = (u8)(proj2C->flags_13 | 0xF0U);
            knock_yaw = (s16)Arctanf(
                atk_hitbox->pos.x - atk_hitbox->prev_pos.x,
                atk_hitbox->pos.z - atk_hitbox->prev_pos.z
            );
            player0 = jfgHitGetPlayerObj(0);
            player0_state = player0->state_ptr;
            player0_state->knockback_timer = 0x28;
            player0_state->knockback_vx = Sinf((u32)(s32)knock_yaw) * 10.0f;
            player0_state->knockback_vz = Cosf((s32)knock_yaw) * 10.0f;
        }
    }

    if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_ACTOR &&
        initial_hp != (s32)hit_hitbox->hp &&
        atk_obj->obj_type != JFG_HIT_OBJ_TYPE_BEAM_98) {
        s32 alpha = 0xFF;
        if (hit_obj->health_ptr != NULL) {
            alpha = (s32)(*hit_obj->health_ptr * 255.0f);
        }
        jfgTrapSpawnHitEffect(hit->hit_pos, alpha, hit_obj->type_info->hit_effect_type);
    }

    if (source_obj != NULL &&
        hit_obj->hitbox != NULL &&
        (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_A2 ||
         atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_9E) &&
        hit_obj->obj_type == JFG_HIT_OBJ_TYPE_ACTOR &&
        source_obj->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) {
        if (hit_obj->sub_id == JFG_HIT_SUB_ID_SPECIAL) {
            controlAlterMood(jfgHitObjToOpaque(source_obj), (killed != 0) ? 0xB : 0xA);
        } else {
            controlAlterMood(jfgHitObjToOpaque(source_obj), (killed != 0) ? 8 : 6);
        }
    }

    if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_PROJ_97) {
        jfgTrapHitObjectCallback(hit_obj, atk_obj, hit);
    }
    if (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_TARGET_6C) {
        jfgTrapHitObjectCallback(hit_obj, atk_obj, hit);
    }

    return 0;
}

void hitUpdate(void) {
    s32 defender_count = 0;
    s32 attacker_count = 0;
    JfgHitObject **attackers;
    f32 dmg_scale;
    f32 knockback_scale;
    s32 atk_idx;

    hitCollectObjects(&defender_count, &attacker_count);
    if (defender_count > 0) {
        hitResolveDefenderOverlaps(defender_count);
    }
    if (attacker_count <= 0) {
        return;
    }

    attackers = jfgHitGetAttackerList();
    dmg_scale = gEngineDataVar_1009;
    knockback_scale = gEngineDataVar_1010;

    for (atk_idx = 0; atk_idx < attacker_count; atk_idx++) {
        JfgHitObject *atk_obj = attackers[atk_idx];
        Wave3bMenuRenderJfgHitbox *atk_hitbox = atk_obj->hitbox;
        JfgHitBeamState98 *beam98 = NULL;
        JfgHitBeamStateAE *beamAE = NULL;
        JfgHitProjStateA2 *projA2 = NULL;
        JfgHitObject *source_obj;
        Wave3bMenuRenderJfgHitVectorResult *hits = NULL;
        s32 hit_count;
        s32 hit_idx;

        source_obj = hitGetAttackerSource(atk_obj, &beam98, &beamAE, &projA2);
        if (atk_obj->obj_type == JFG_HIT_OBJ_TYPE_BEAM_98 && beam98->active == 0) {
            continue;
        }

        hit_count = jfgHitCheckObjectRay(atk_obj, atk_hitbox, defender_count, &hits, source_obj);
        if (hit_count <= 0 || atk_hitbox->hp <= 0) {
            continue;
        }

        for (hit_idx = 0; hit_idx < hit_count && atk_hitbox->hp > 0; hit_idx++) {
            if (hitProcessSingleHit(
                    atk_obj,
                    atk_hitbox,
                    source_obj,
                    beam98,
                    beamAE,
                    projA2,
                    &hits[hit_idx],
                    dmg_scale,
                    knockback_scale
                ) != 0) {
                break;
            }
        }
    }
}

s32 hitsCheckLineOfSight(
    f32 *ignore_obj_a_raw,
    s32 ignore_obj_b_raw,
    f32 start_x,
    f32 start_y,
    f32 start_z,
    f32 end_x,
    f32 end_y,
    f32 end_z
) {
    JfgHitObject *ignore_obj_a = jfgHitFromPlayerArg(ignore_obj_a_raw);
    JfgHitObject *ignore_obj_b = jfgHitFromS32Arg(ignore_obj_b_raw);
    Wave3bMenuRenderJfgHitRayQuery query;
    JfgHitTrackResult track_hit;
    Wave3bMenuRenderJfgHitVectorResult *ray_hit = NULL;
    JfgHitObject **obj_list;
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 candidate_count = 0;
    s32 i;

    query.scale_x = 1.0f;
    query.scale_y = 1.0f;
    query.start.x = start_x;
    query.start.y = start_y;
    query.start.z = start_z;
    query.end.x = end_x;
    query.end.y = end_y;
    query.end.z = end_z;

    if (jfgHitTrackNearestIntersection(
            &query.start,
            &query.end,
            &track_hit,
            JFG_HIT_LOS_TRACK_FLAGS
        ) != 0) {
        return 1;
    }

    obj_list = jfgHitGetObjList(&start_idx, &end_idx);
    for (i = start_idx; i < end_idx; i++) {
        JfgHitObject *obj = obj_list[i];

        if (obj == ignore_obj_a || obj == ignore_obj_b) {
            continue;
        }
        if (obj->hitbox == NULL) {
            continue;
        }
        if (!(obj->type_info->flags_14 & JFG_HIT_TYPE_FLAG_HITTABLE)) {
            continue;
        }

        jfgHitSetAttackerObj(candidate_count, obj);
        candidate_count += 1;
    }

    if (candidate_count > 0) {
        candidate_count = jfgHitCheckLineRay(&query, candidate_count, &ray_hit, ignore_obj_a);
    }

    return candidate_count;
}
