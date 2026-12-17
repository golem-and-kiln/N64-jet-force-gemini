/* Per-frame explosion blast hit detection, damage falloff, and knockback tick. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave1_pilot_b04.h"

static void jfgInitBlastTargetParams(JfgExplosionObj *obj, JfgBlastTargetParams *out) {
    JfgHitState *hit_state = obj->hit_state;

    out->shape_mode = JFG_BLAST_SHAPE_SKIP;
    out->knockback_flags = NULL;
    out->shield_state = NULL;
    out->target_pos = NULL;
    out->hit_radius = 0.0f;
    out->hit_height = 0.0f;

    switch (obj->obj_category) {
        case JFG_EXP_CAT_PLAYER:
        case JFG_EXP_CAT_ENEMY:
            if (hit_state != NULL) {
                out->hit_radius = hit_state->radius;
                out->hit_height = hit_state->height;
                out->shape_mode = (s32)hit_state->shape_mode;
                out->target_pos = &hit_state->pos;
            }
            break;

        case JFG_EXP_CAT_SHIELD:
            out->shield_state = obj->state_ptr;
            if (out->shield_state != NULL) {
                out->hit_radius = out->shield_state->radius;
                out->target_pos = &obj->pos;
                out->shape_mode = JFG_BLAST_SHAPE_SPHERE;
            }
            break;

        case JFG_EXP_CAT_SUBPART_A:
        case JFG_EXP_CAT_DAMAGE_ACCUM_A:
        case JFG_EXP_CAT_SUBPART_B:
        case JFG_EXP_CAT_DAMAGE_ACCUM_B:
            out->shape_mode = JFG_BLAST_SHAPE_OBB;
            break;

        case JFG_EXP_CAT_CALLBACK:
            out->hit_radius = hit_state->radius;
            out->hit_height = hit_state->height;
            out->shape_mode = (s32)hit_state->shape_mode;
            out->target_pos = &hit_state->pos;
            break;

        case JFG_EXP_CAT_HITBOX_A:
        case JFG_EXP_CAT_HITBOX_B:
            if (hit_state != NULL) {
                out->hit_radius = hit_state->radius;
                out->target_pos = &obj->pos;
                out->shape_mode = JFG_BLAST_SHAPE_SPHERE;
            }
            break;

        default:
            out->knockback_flags = obj->knockback_flags;
            if (out->knockback_flags != NULL) {
                out->hit_radius = 0.0f;
                out->target_pos = &obj->pos;
                out->shape_mode = JFG_BLAST_SHAPE_SPHERE;
            }
            break;
    }
}

static void jfgApplyBlastImpact(
    JfgExplosionObj *obj,
    JfgBlast *blast,
    JfgBlastTargetParams *target,
    f32 dt_f,
    f32 dist,
    f32 dx,
    f32 dy,
    f32 dz
) {
    JfgHitState *hit_state = obj->hit_state;
    f32 damage = blast->damage * dt_f;
    f32 impulse_x;
    f32 impulse_y;
    f32 impulse_z;

    switch (obj->obj_category) {
        case JFG_EXP_CAT_PLAYER: {
            /* TODO: game_api.h types player_helper_24 return as s16; binary returns f32 in $f0. */
            f32 sub_dist = (f32)player_helper_24(blast, hit_state, dist);

            damage *= Cosf((s32)(blast->inv_radius_angle * sub_dist));
            if (hit_state->health >= JFG_PLAYER_ALIVE_HP) {
                JfgPlayerExtraState *player_state = obj->state_ptr;

                player_state->damage_taken += (s16)player_helper_25(hit_state, (s32)damage);
                if ((hit_state->health < JFG_PLAYER_ALIVE_HP) && (blast->owner != 0)) {
                    hitPlayerKilledPlayer(jfgBlastOwnerToPtr(blast->owner), obj);
                }
            }
            break;
        }

        case JFG_EXP_CAT_SHIELD:
            damage *= Cosf((s32)(blast->inv_radius_angle * dist));
            target->shield_state->health -= (s16)(s32)damage;
            if (target->shield_state->health < 0) {
                target->shield_state->health = 0;
            }
            break;

        case JFG_EXP_CAT_ENEMY: {
            /* TODO: game_api.h types player_helper_24 return as s16; binary returns f32 in $f0. */
            f32 sub_dist = (f32)player_helper_24(blast, hit_state, dist);
            s16 angle_diff;
            s32 hit_from_behind;
            s16 prev_health;

            damage *= Cosf((s32)(blast->inv_radius_angle * sub_dist));
            angle_diff = (s16)mathDiffAngle((s32)obj->rot_x, Arctanf(dx, dz));
            hit_from_behind = (angle_diff >= 0x4000) || (angle_diff < -0x3FFF);
            prev_health = hit_state->health;
            hit_state->flags_08 = (u8)((((u32)hit_from_behind << 5) & JFG_HIT_BEHIND_BIT) |
                                       ((u32)hit_state->flags_08 & ~JFG_HIT_BEHIND_BIT));
            player_helper_25(hit_state, (s32)damage);
            if ((hit_state->health <= 0) &&
                (blast->weapon_type != JFG_WEAPON_TYPE_NO_KILL) &&
                (prev_health > 0)) {
                JfgEnemyFlagsState *enemy_state = obj->state_ptr;

                if ((enemy_state->flags & 8) == 0) {
                    mainIncreaseWeaponKills((s32)blast->weapon_type);
                }
            }
            break;
        }

        case JFG_EXP_CAT_SUBPART_A:
        case JFG_EXP_CAT_SUBPART_B:
            if (obj->subpart_state != NULL) {
                damage *= Cosf((s32)(blast->inv_radius_angle * dist));
                obj->subpart_state->hit_flag = 1;
                obj->subpart_state->damage_accum += (s16)(s32)damage;
            }
            break;

        case JFG_EXP_CAT_DAMAGE_ACCUM_A:
        case JFG_EXP_CAT_DAMAGE_ACCUM_B:
            damage *= Cosf((s32)(blast->inv_radius_angle * dist));
            obj->damage_accum += (s32)damage;
            break;

        case JFG_EXP_CAT_CALLBACK:
            jfgInvokeBlastHitCallback(obj, blast, damage);
            break;

        case JFG_EXP_CAT_HITBOX_A:
        case JFG_EXP_CAT_HITBOX_B:
            damage *= Cosf((s32)(blast->inv_radius_angle * dist));
            hit_state->health -= (s16)(s32)damage;
            break;

        default:
            if (target->knockback_flags != NULL) {
                player_helper_23(blast, dist, dx, dy, dz, &impulse_x, &impulse_y, &impulse_z);
                obj->velocity.x += impulse_x;
                obj->velocity.y += impulse_y;
                obj->velocity.z += impulse_z;
                *target->knockback_flags &= JFG_KNOCKBACK_CLEAR_MASK;
            }
            break;
    }
}

void explosionHitTick(s32 dt) {
    s32 obj_idx = 0;
    s32 obj_end = 0;
    BytePtr *obj_list;
    JfgBlast *blasts = jfgGetBlastTable();
    f32 dt_f = (f32)dt;
    s32 i;

    if (gEngineDataVar_108 <= 0) {
        return;
    }

    obj_list = objGetObjList(&obj_idx, &obj_end);
    gEngineDataVar_245 = 4;
    gEngineDataVar_248 = 1;
    gEngineDataVar_246 = 0U;
    gEngineDataVar_247 = NULL;

    while (obj_idx < obj_end) {
        void *obj_raw = obj_list[obj_idx];
        JfgExplosionObj *obj = obj_raw;
        JfgHitState *hit_state = obj->hit_state;
        JfgBlastTargetParams target;

        obj_idx++;
        if ((obj->def_header->flags_14 & JFG_OBJ_HEADER_HITTABLE) == 0U) {
            continue;
        }

        jfgSetActiveHitTestObj(obj);
        gEngineDataVar_247 = obj->def_header->info_04;
        gEngineDataVar_248 = 1;

        jfgInitBlastTargetParams(obj, &target);
        if (target.shape_mode != JFG_BLAST_SHAPE_SKIP) {
            for (i = 0; i < JFG_MAX_EXPLOSION_BLASTS; i++) {
                JfgBlast *blast = &blasts[i];
                s32 did_hit = 0;
                f32 dist = 0.0f;
                f32 dx = 0.0f;
                f32 dy = 0.0f;
                f32 dz = 0.0f;

                if (blast->timer <= 0) {
                    continue;
                }
                if ((target.knockback_flags != NULL) && ((blast->active_flag & JFG_BLAST_ACTIVE_BIT) == 0U)) {
                    continue;
                }

                if (target.shape_mode == JFG_BLAST_SHAPE_OBB) {
                    target.hit_radius = 0.0f;
                    did_hit = player_helper_26(obj, blast, &dist);
                } else {
                    f32 horiz_limit = blast->radius + target.hit_radius;
                    f32 horiz_sq;

                    dx = target.target_pos->x - blast->pos.x;
                    dy = target.target_pos->y - blast->pos.y;
                    dz = target.target_pos->z - blast->pos.z;
                    horiz_sq = (dx * dx) + (dz * dz);
                    dist = horiz_sq;

                    if (horiz_sq < (horiz_limit * horiz_limit)) {
                        f32 total_sq = horiz_sq + (dy * dy);

                        dist = total_sq;
                        if (target.shape_mode == JFG_BLAST_SHAPE_CYL) {
                            f32 vert_limit = blast->radius + target.hit_height;

                            if ((-vert_limit < dy) && (dy < vert_limit)) {
                                did_hit = 1;
                            }
                        } else if (total_sq < (horiz_limit * horiz_limit)) {
                            did_hit = 1;
                        }
                    }
                }

                if (did_hit != 0) {
                    if (hit_state != NULL) {
                        hit_state->hit_timer = 0;
                    }
                    dist = sqrtf(dist) - target.hit_radius;
                    if (dist < 0.0f) {
                        dist = 0.0f;
                    }
                    jfgApplyBlastImpact(obj, blast, &target, dt_f, dist, dx, dy, dz);
                }
            }
        }

        gEngineDataVar_248 = 4;
    }

    for (i = 0; i < JFG_MAX_EXPLOSION_BLASTS; i++) {
        if (blasts[i].timer != 0) {
            blasts[i].timer = (s16)(blasts[i].timer - dt);
            blasts[i].active_flag &= (u8)~JFG_BLAST_ACTIVE_BIT;
            if (blasts[i].timer <= 0) {
                blasts[i].timer = 0;
                gEngineDataVar_108 -= 1;
            } else {
                blasts[i].damage -= blasts[i].damage_decay * dt_f;
            }
        }
    }
}
