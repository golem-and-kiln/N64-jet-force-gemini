/* AntShip, BlackAnt, Spider AI behaviors, edible food list management, and spider spit setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b08.h"

static void antShipUpdateOrbitTarget(JfgAiObject *ship, JfgAiObject *closest_player) {
    Wave7ModsAiJfgSquaddieState *ship_state = ship->state;
    JfgAntShipOrbit *orbit = &ship_state->orbit;
    s32 orbit_angle = (s32)ship->rot_x + (s32)orbit->angle_offset;

    ship_state->target_pos.x = (Sinf((u32)orbit_angle) * JFG_ANT_SHIP_ORBIT_RADIUS) + ship->pos.x;
    ship_state->target_pos.y = closest_player->pos.y + JFG_ANT_SHIP_HOVER_ALT_HIGH;
    ship_state->target_pos.z = (Cosf(orbit_angle) * JFG_ANT_SHIP_ORBIT_RADIUS) + ship->pos.z;
    ship->rot_y = 0;
}

s32 AntShipMover(OpaquePtr ship_raw) {
    JfgAiObject *ship = ship_raw;
    Wave7ModsAiJfgSquaddieState *ship_state = ship->state;
    JfgAntShipOrbit *orbit = &ship_state->orbit;
    JfgAiObject *closest_player = jfgAiObjFromWord(squadsGetClosestPlayer());
    f32 dx = ship->pos.x - closest_player->pos.x;
    f32 dz = ship->pos.z - closest_player->pos.z;
    f32 dist_sq_f = (dx * dx) + (dz * dz);
    u32 dist_sq = ((dist_sq_f >= 0.0f) && (dist_sq_f < 4294967296.0f)) ? (u32)dist_sq_f : 0xFFFFFFFFU;

    runlinkSetDestructTimer(gMod138_antshipmover_data_1, 2, 2);

    if (orbit->attack_mode != 0U) {
        ship_state->target_pos.x = closest_player->pos.x;
        ship_state->target_pos.y = closest_player->pos.y + JFG_ANT_SHIP_HOVER_ALT_HIGH;
        ship_state->target_pos.z = closest_player->pos.z;

        if (dist_sq < JFG_ANT_SHIP_ARRIVE_DIST_SQ) {
            orbit->attack_mode = 0U;
            orbit->pass_count = (u16)mathRnd(JFG_ANT_SHIP_PASS_MIN, JFG_ANT_SHIP_PASS_MAX);
        } else {
            if (dist_sq < JFG_ANT_SHIP_FIRE_DIST_SQ) {
                if (iDeltaTime < (s32)ship_state->action_timer) {
                    ship_state->action_timer = (u8)((s32)ship_state->action_timer - iDeltaTime);
                } else {
                    u32 weapon_side = ((u32)ship_state->flags_03 >> 6) & 1U;
                    u32 next_side = weapon_side ^ 1U;

                    squadsFireWeapon((s32)weapon_side, 0U, 0);
                    ship_state->flags_03 = (u8)((ship_state->flags_03 & ~JFG_SQUADDIE_FLAG03_WING_BIT) | (next_side << 6));
                    ship_state->action_timer = (u8)objTvTimes(JFG_ANT_SHIP_FIRE_COOLDOWN);
                }
                ship_state->target_pos.y = closest_player->pos.y + JFG_ANT_SHIP_HOVER_ALT_LOW;
            }
            return 0;
        }
    } else if (iDeltaTime < (s32)orbit->orbit_timer) {
        orbit->orbit_timer = (u16)((s32)orbit->orbit_timer - iDeltaTime);
        antShipUpdateOrbitTarget(ship, closest_player);
        return 0;
    }

    if (orbit->pass_count == 0U) {
        orbit->attack_mode = 1U;
        ship_state->action_timer = 0U;
        return 0;
    }

    orbit->pass_count -= 1U;
    orbit->angle_offset = (s16)(mathRnd(-JFG_ANT_SHIP_ORBIT_JITTER, JFG_ANT_SHIP_ORBIT_JITTER) - JFG_ANT_SHIP_ORBIT_BASE_ANGLE);
    orbit->orbit_timer = (u16)objTvTimes(mathRnd(JFG_ANT_SHIP_ORBIT_TIME_MIN, JFG_ANT_SHIP_ORBIT_TIME_MAX));
    antShipUpdateOrbitTarget(ship, closest_player);
    return 0;
}

void _AutoInit00139(void) {
    squadsMakeFoodList();
    SquadsModuleFlags |= JFG_SQUADS_FLAG_FOOD_LIST_READY;
}

void squadsMakeFoodList(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    JfgAiObject **food_list = jfgAiFoodList();
    s32 idx;

    runlinkSetDestructTimer(gMod139_squadsisfoodavailable_data_1, 2, 2);
    gMod139_squadsisfoodavailable_bss_2 = 0;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgAiObject *obj = jfgAiObjFromBytes(obj_list[idx]);
        s32 is_edible = 0;

        if (obj->queued_for_removal != 0U) {
            continue;
        }

        switch (obj->obj_type) {
        case JFG_AI_OBJ_TYPE_ACTOR: {
            Wave7ModsAiJfgSquaddieState *actor_state = obj->state;

            if (((actor_state->flags_02 & JFG_SQUADDIE_FLAG02_EDIBLE) != 0U) || (actor_state->health <= 0)) {
                is_edible = 1;
            }
            break;
        }
        case JFG_AI_OBJ_TYPE_CRATE: {
            u8 subtype = obj->state->crate_subtype;

            if ((subtype == JFG_AI_CRATE_SUBTYPE_EDIBLE_A) || (subtype == JFG_AI_CRATE_SUBTYPE_EDIBLE_B)) {
                is_edible = 1;
            }
            break;
        }
        case JFG_AI_OBJ_TYPE_FOOD:
            is_edible = 1;
            break;
        default:
            break;
        }

        if (is_edible != 0) {
            food_list[gMod139_squadsisfoodavailable_bss_2] = obj;
            gMod139_squadsisfoodavailable_bss_2 += 1;
            if (gMod139_squadsisfoodavailable_bss_2 >= JFG_FOOD_LIST_MAX_COUNT) {
                break;
            }
        }
    }
}

OpaquePtr squadsGetClosestFood(s16 pos_x, s16 pos_z, s32 max_range, s8 region_idx) {
    s32 max_dist_sq = max_range * max_range;
    s32 best_dist_sq = 0x7FFFFFFF;
    JfgAiObject *closest_food = NULL;
    JfgAiObject **food_list = jfgAiFoodList();
    s32 i;

    for (i = 0; i < gMod139_squadsisfoodavailable_bss_2; i++) {
        JfgAiObject *food = food_list[i];
        s32 dist_sq = (s32)GetRangeSquared2D((f32)pos_x, (f32)pos_z, food->pos.x, food->pos.z);

        if (dist_sq < max_dist_sq) {
            if ((region_idx != 0) &&
                (jfgAiIsPointInRegionIdx(food->pos.x, food->pos.z, (s32)region_idx) == 0)) {
                dist_sq = 0x7FFFFFFF;
            }
            if (dist_sq < best_dist_sq) {
                best_dist_sq = dist_sq;
                closest_food = food;
            }
        }
    }

    return closest_food;
}

s32 squadsIsFoodAvailable(s8 region_idx) {
    JfgAiObject **food_list = jfgAiFoodList();
    s32 i;

    for (i = 0; i < gMod139_squadsisfoodavailable_bss_2; i++) {
        JfgAiObject *food = food_list[i];

        if (jfgAiIsPointInRegionIdx(food->pos.x, food->pos.z, (s32)region_idx) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 squadsIsObjectEdible(OpaquePtr obj_raw) {
    JfgAiObject **food_list = jfgAiFoodList();
    s32 count = gMod139_squadsisfoodavailable_bss_2;
    s32 i;

    for (i = 0; i < count; i++) {
        if ((OpaquePtr)food_list[i] == obj_raw) {
            return 1;
        }
    }
    return 0;
}

void BTSBBlackAnt(OpaquePtr ant_raw) {
    JfgAiObject *ant = ant_raw;
    Wave7ModsAiJfgSquaddieState *ant_state = ant->state;
    Wave7ModsAiJfgSquaddieState *owner_state = ant_state->owner_obj->state;
    f32 best_dist_sq = gMod140_btsbblackant_data_2;
    f32 anchor_x = ant_state->anchor_pos.x;
    f32 anchor_y = ant_state->anchor_pos.y;
    f32 anchor_z = ant_state->anchor_pos.z;
    s32 squadron_count = 0;
    BytePtr *squadron_list = squadsGetSquadronList(&squadron_count);
    JfgAiObject *best_target = NULL;
    f32 player_dist_sq = -1.0f;
    JfgAiObject *closest_player = jfgAiObjFromWord(squadsGetClosestPlayer());
    s32 idx;

    runlinkSetDestructTimer(gMod140_btsbblackant_data_1, 0x0A, 5);

    for (idx = squadron_count - 1; idx >= 0; idx--) {
        JfgAiObject *squad_obj = jfgAiObjFromBytes(squadron_list[idx]);

        if (squadsIsTribal((s32)squad_obj->state->squad_id) != 0) {
            JfgAiObject *tribal = squad_obj->state->member_head;

            while (tribal != NULL) {
                Wave7ModsAiJfgSquaddieState *tribal_state = tribal->state;

                if ((tribal->queued_for_removal == 0U) && (tribal_state->health > 0)) {
                    f32 dist_sq = GetRangeSquared(
                        tribal->pos.x, tribal->pos.y, tribal->pos.z,
                        anchor_x, anchor_y, anchor_z
                    );

                    if ((dist_sq < best_dist_sq) &&
                        ((owner_state->behavior_id != JFG_BLACK_ANT_BEHAVIOR_REGION) ||
                         (jfgAiIsPointInRegionIdx(tribal->pos.x, tribal->pos.z, (s32)owner_state->region_idx) != 0))) {
                        best_dist_sq = dist_sq;
                        best_target = tribal;
                    }
                }
                tribal = tribal_state->next_member;
            }
        }
    }

    if ((ant_state->flags_05 & JFG_SQUADDIE_FLAG05_SPOTTED) == 0U) {
        s16 yaw = (s16)Arctanf(anchor_x - closest_player->pos.x, anchor_z - closest_player->pos.z);
        s16 abs_yaw = (yaw >= 0) ? yaw : (s16)(-yaw);
        u32 sight_range = (u32)owner_state->sight_range;
        f32 max_sight_dist_sq = (f32)((sight_range << JFG_BLACK_ANT_SIGHT_SHIFT) * sight_range);
        s32 max_fov = (s32)owner_state->fov_angle * JFG_BLACK_ANT_FOV_UNIT_SCALE;

        player_dist_sq = GetRangeSquared(
            anchor_x, anchor_y, anchor_z,
            closest_player->pos.x, closest_player->pos.y, closest_player->pos.z
        );

        if ((player_dist_sq < max_sight_dist_sq) && ((s32)abs_yaw < max_fov)) {
            Wave7ModsAiJfgAiHitbox *player_hitbox = closest_player->hitbox;

            if (hitsCheckLineOfSight(
                    jfgAiObjAsF32(ant),
                    jfgAiObjAsS32(closest_player),
                    anchor_x, anchor_y, anchor_z,
                    player_hitbox->pos.x, player_hitbox->pos.y, player_hitbox->pos.z
                ) == 0) {
                ant_state->flags_05 |= JFG_SQUADDIE_FLAG05_SPOTTED;
            }
        }
    }

    if ((ant_state->flags_05 & JFG_SQUADDIE_FLAG05_SPOTTED) != 0U) {
        if (player_dist_sq == -1.0f) {
            player_dist_sq = GetRangeSquared(
                anchor_x, anchor_y, anchor_z,
                closest_player->pos.x, closest_player->pos.y, closest_player->pos.z
            );
        }
        if ((2.0f * player_dist_sq) < best_dist_sq) {
            best_target = closest_player;
        }
    }

    ant_state->target_obj = (best_target != NULL) ? best_target : closest_player;
    BTSBStandardFire(ant_raw);
}

void BTSBSpider(OpaquePtr spider_raw) {
    JfgAiObject *spider = spider_raw;
    Wave7ModsAiJfgSquaddieState *spider_state = spider->state;
    s8 region_idx = spider_state->owner_obj->state->region_idx;
    JfgAiObject *food = squadsGetClosestFood(
        (s16)(s32)spider->pos.x,
        (s16)(s32)spider->pos.z,
        JFG_SPIDER_FOOD_SEARCH_RADIUS,
        region_idx
    );

    runlinkSetDestructTimer(gMod151_spiderspitinit_data_1, 2, 2);

    if ((food != NULL) && (TryToSetMission(JFG_SPIDER_MISSION_GROUP, JFG_SPIDER_MISSION_EAT, 0U, 0U, 0U) != 0)) {
        spider_state->target_pos.x = food->pos.x;
        spider_state->target_obj = food;
        spider_state->target_pos.z = food->pos.z;
        objRegisterDependancy(jfgAiObjAsBytePtrPtr(spider_raw), food);
    }

    if (spider_state->mission_id != JFG_SPIDER_MISSION_EAT) {
        if (DoesSquaddieWantToFire(0.0f, JFG_SPIDER_FIRE_CHECK_DIST, JFG_SPIDER_FIRE_CHECK_ANGLE) != 0) {
            if ((spider_state->mission_id != JFG_SPIDER_MISSION_FIRE) &&
                (TryToSetMission(JFG_SPIDER_MISSION_GROUP, JFG_SPIDER_MISSION_FIRE, 0U, 0U, 0U) != 0)) {
                UpdateOrSetAnim(JFG_SPIDER_FIRE_ANIM_ID, 1.0f, JFG_SPIDER_FIRE_ANIM_PRIORITY);
            }
        }
    }
}

s32 SpiderMover(OpaquePtr spider_raw) {
    JfgAiObject *spider = spider_raw;
    Wave7ModsAiJfgSquaddieState *spider_state = spider->state;
    Wave7ModsAiJfgSquaddieState *owner_state = spider_state->owner_obj->state;
    JfgAiObject *closest_player = jfgAiObjFromWord(squadsGetClosestPlayer());
    s32 need_new_dest = 0;
    s32 step;

    for (step = JFG_SPIDER_PROBE_STEPS; step >= 0; step--) {
        s32 offset = step - JFG_SPIDER_PROBE_CENTER;
        s16 probe_angle = (s16)(spider->rot_x + (offset << JFG_SPIDER_PROBE_ANGLE_SHIFT));
        s32 abs_offset = (offset > 0) ? offset : -offset;
        f32 probe_dist = (5.0f - (f32)abs_offset) * spider->hitbox->radius_xz;
        f32 probe_x = spider->pos.x - (Sinf((u32)(s32)probe_angle) * probe_dist);
        f32 probe_z = spider->pos.z - (Cosf((s32)probe_angle) * probe_dist);

        if ((jfgAiIsPointInRegionIdx(probe_x, probe_z, (s32)owner_state->region_idx) == 0) ||
            (IsPointInSibling(probe_x, probe_z) == 0)) {
            need_new_dest = 1;
            break;
        }
    }

    if (GetRangeSquared2D(spider->pos.x, spider->pos.z, spider_state->target_pos.x, spider_state->target_pos.z) < JFG_SPIDER_STOP_DIST_SQ) {
        need_new_dest = 1;
        spider_state->flags_02 &= (u8)~JFG_SQUADDIE_FLAG02_HAS_DEST;
    }

    if (need_new_dest == 0) {
        spider_state->flags_02 &= (u8)~JFG_SQUADDIE_FLAG02_HAS_DEST;
        return 0;
    }

    if ((spider_state->flags_02 & JFG_SQUADDIE_FLAG02_HAS_DEST) == 0U) {
        s32 attempt;

        for (attempt = JFG_SPIDER_DEST_RETRIES; attempt >= 0; attempt--) {
            s16 dest_angle;
            f32 step_dist;
            f32 cand_x;
            f32 cand_z;

            if ((attempt == JFG_SPIDER_DEST_RETRIES) &&
                (jfgAiIsPointInRegionIdx(closest_player->pos.x, closest_player->pos.z, (s32)owner_state->region_idx) != 0)) {
                s32 to_player = Arctanf(
                    spider->pos.x - closest_player->pos.x,
                    spider->pos.z - closest_player->pos.z
                );

                dest_angle = (s16)(mathRnd(-JFG_SPIDER_CHASE_JITTER, JFG_SPIDER_CHASE_JITTER) + to_player);
            } else {
                dest_angle = (s16)mathRnd(-0x8000, 0x7FFF);
            }

            step_dist = (f32)mathRnd(JFG_SPIDER_RAND_DIST_MIN, JFG_SPIDER_RAND_DIST_MAX);
            cand_x = spider->pos.x - (Sinf((u32)(s32)dest_angle) * step_dist);
            cand_z = spider->pos.z - (Cosf((s32)dest_angle) * step_dist);

            if (jfgAiDoesLineCrossRegionIdx(
                    spider->pos.x, spider->pos.z,
                    cand_x, cand_z,
                    (s32)owner_state->region_idx,
                    0xFFU
                ) == 0) {
                spider_state->target_pos.x = cand_x;
                spider_state->target_pos.z = cand_z;
                spider_state->flags_02 |= JFG_SQUADDIE_FLAG02_HAS_DEST;
                return 0;
            }
        }

        spider_state->target_pos.x = spider->pos.x;
        spider_state->target_pos.z = spider->pos.z;
    }

    return 0;
}

void SpiderEatStuffMover(OpaquePtr spider_raw, f32 *out_target_x, s32 *out_target_y, s32 *out_target_z) {
    JfgAiObject *spider = spider_raw;
    Wave7ModsAiJfgSquaddieState *spider_state = spider->state;
    JfgAiObject *closest_player = jfgAiObjFromWord(squadsGetClosestPlayer());

    *out_target_x = spider_state->target_pos.x;
    *out_target_y = jfgAiF32Bits(spider->pos.y);
    *out_target_z = jfgAiF32Bits(spider_state->target_pos.z);

    if (squadsIsObjectEdible(spider_state->target_obj) == 0) {
        spider_state->eat_state = JFG_SPIDER_EAT_STATE_FINISH;
    }

    switch (spider_state->eat_state) {
    case JFG_SPIDER_EAT_STATE_APPROACH:
        if (GetRangeSquared2D(
                spider->pos.x, spider->pos.z,
                spider_state->target_pos.x, spider_state->target_pos.z
            ) < JFG_SPIDER_STOP_DIST_SQ) {
            TryToSetAnim(JFG_SPIDER_EAT_ANIM_GROUP, JFG_SPIDER_EAT_ANIM_ID, 0, 0);
            spider_state->eat_state = JFG_SPIDER_EAT_STATE_CHEW;
            jfgAiPlaySfxXYZ(JFG_SPIDER_EAT_SFX_ID, spider->pos, JFG_SPIDER_EAT_SFX_PRIORITY, NULL);
        }
        spider_state->action_timer = 1U;
        break;

    case JFG_SPIDER_EAT_STATE_CHEW:
        if ((spider_state->target_obj->obj_type != JFG_AI_OBJ_TYPE_FOOD) && (mathRnd(1, 7) == 1)) {
            s32 blood_color = (spider->blood_color_ptr != NULL) ? (s32)(*spider->blood_color_ptr * 255.0f) : 0xFF;
            s32 vx = mathRnd(-3, 3);
            s32 vy = mathRnd(1, 4);
            s32 vz = mathRnd(-3, 3);

            bloodSpurtAdd(
                spider->pos.x, spider->pos.y, spider->pos.z,
                (f32)vx, (f32)vy, (f32)vz,
                blood_color, 1, 1.0f
            );
        }
        if (TryToUpdateAnim(JFG_SPIDER_EAT_ANIM_GROUP, 1.0f) != 0) {
            spider_state->action_timer = (u8)(spider_state->action_timer - 1U);
            if (spider_state->action_timer == 0U) {
                objFreeObject(spider_state->target_obj);
                spider_state->eat_state = JFG_SPIDER_EAT_STATE_FINISH;
            }
        }
        break;

    case JFG_SPIDER_EAT_STATE_FINISH:
        spider_state->eat_state = JFG_SPIDER_EAT_STATE_CLEANUP;
        spider_state->target_obj = closest_player;
        /* fallthrough */
    case JFG_SPIDER_EAT_STATE_CLEANUP:
        if ((TryToUpdateAnim(JFG_SPIDER_EAT_ANIM_GROUP, 1.0f) != 0) ||
            (spider_state->anim_slot != JFG_SPIDER_EAT_ANIM_GROUP)) {
            spider_state->anim_slot = 0U;
            objRemoveDependancy(spider_raw);
            ClearMissionFields(1, 0);
        }
        break;

    default:
        break;
    }
}

void SpiderSpitInit(OpaquePtr spit_raw, OpaquePtr setup_raw) {
    JfgSpiderSpitObj *spit = spit_raw;
    JfgSpiderSpitSetup *setup = setup_raw;
    JfgSpiderSpitState *spit_state = spit->state;

    spit->vel.x = 0.0f;
    spit->vel.y = 0.0f;
    spit->vel.z = -setup->speed;
    mathOneFloatPY(setup->pitch_yaw, &spit->vel);

    hitInitObjectHit(
        jfgAiSpitAsF32(spit),
        (s16)(((s32)setup->damage_level + 1) << 8),
        1,
        1,
        0,
        0,
        0,
        JFG_SPIDER_SPIT_HIT_RADIUS,
        JFG_SPIDER_SPIT_HIT_HEIGHT,
        JFG_SPIDER_SPIT_HIT_WEIGHT,
        JFG_SPIDER_SPIT_HIT_SCALE,
        JFG_SPIDER_SPIT_HIT_FLAGS
    );

    spit_state->life_timer = (s16)objTvTimes((s32)setup->duration * 6);
    spit_state->damage_level = setup->damage_level;
    spit_state->owner_obj = setup->owner_obj;
    *spit->flags_7C &= (u8)~JFG_SPIT_FLAG7C_COLLIDE_BIT;
}
