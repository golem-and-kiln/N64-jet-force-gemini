/* FlopsyDog companion AI movement, facing orientation, player spotting, food removal, and priority checks. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b15.h"

s32 FlopsyDogMover(OpaquePtr dog_raw) {
    JfgFlopsyObj *dog = dog_raw;
    JfgFlopsyState *state = dog->state;
    JfgFlopsyOwnerState *owner_state = state->owner_obj->state;
    s32 stop_moving = 0;
    s32 obj_start = 0;
    s32 obj_end = 0;
    BytePtr *obj_list;
    JfgFlopsyObj *closest_player;
    f32 player_x;
    f32 player_z;
    f32 min_enemy_dist_sq;
    s32 i;

    squadsGetClosestPlayer();
    obj_list = objGetObjList(&obj_start, &obj_end);
    squadsPrepareToProcessSquaddie(dog_raw);
    closest_player = jfgFlopsyObjFromWord(squadsGetClosestPlayer());
    player_x = closest_player->pos.x;
    player_z = closest_player->pos.z;
    min_enemy_dist_sq = gMod146_flopsydogfoodgone_data_1;

    for (i = obj_start; i < obj_end; i++) {
        JfgFlopsyObj *candidate = jfgFlopsyObjFromBytes(obj_list[i]);

        if (candidate->obj_type == JFG_FLOPSY_ENEMY_OBJ_TYPE) {
            f32 dist_sq = GetRangeSquared2D(candidate->pos.x, candidate->pos.z, player_x, player_z);

            if (dist_sq < min_enemy_dist_sq) {
                min_enemy_dist_sq = dist_sq;
            }
        }
    }

    if (state->carried_flag != 0U) {
        gMod146_flopsydogfoodgone_bss_1 = JFG_FLOPSY_STATE_CARRIED;
    } else {
        s32 out_of_region = 0;

        if (jfgFlopsyPointInRegion(dog->pos.x, dog->pos.z, owner_state->region_idx) == 0) {
            out_of_region = 1;
        } else {
            s32 step;

            for (step = JFG_FLOPSY_PROBE_STEPS; step >= 0; step--) {
                s32 offset_idx = step - JFG_FLOPSY_PROBE_CENTER_STEP;
                s16 probe_angle = (s16)(dog->rot_x + (offset_idx << JFG_FLOPSY_PROBE_ANGLE_SHIFT));
                s32 abs_offset = (offset_idx > 0) ? offset_idx : -offset_idx;
                f32 probe_dist = (3.0f - (f32)abs_offset) * dog->mesh->radius;
                f32 probe_x = dog->pos.x - (jfgFlopsySinf(probe_angle) * probe_dist);
                f32 probe_z = dog->pos.z - (Cosf((s32)probe_angle) * probe_dist);

                if (jfgFlopsyPointInRegion(probe_x, probe_z, owner_state->region_idx) == 0) {
                    out_of_region = 1;
                    break;
                }
            }
        }

        s32 handled_boundary = 0;

        if (out_of_region != 0) {
            s32 prev_state = gMod146_flopsydogfoodgone_bss_1;

            if (NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_RETURN_REGION) != 0) {
                gMod146_flopsydogfoodgone_bss_2 = prev_state;
                handled_boundary = 1;
            }
        }
        if (handled_boundary == 0) {
            JfgFlopsyObj *food_obj = squadsGetClosestFood(
                (s16)dog->pos.x,
                (s16)dog->pos.z,
                JFG_FLOPSY_FOOD_SEARCH_RADIUS,
                owner_state->region_idx
            );

            if ((food_obj != NULL) && (NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_APPROACH_FOOD) != 0)) {
                state->target_food = food_obj;
                objRegisterDependancy(jfgFlopsyObjAsBytePtrPtr(dog_raw), food_obj);
            } else if (min_enemy_dist_sq < gMod146_flopsydogfoodgone_data_2) {
                (void)NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_FLEE_ENEMY);
            }
        }
    }

    switch (gMod146_flopsydogfoodgone_bss_1) {
        case JFG_FLOPSY_STATE_IDLE:
            NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
            break;

        case JFG_FLOPSY_STATE_WANDER: {
            s16 wander_angle = (s16)((dog->rot_x + ((s32)state->wander_angle_step << 5)) - 0x8000);
            f32 dist = (f32)state->wander_dist;

            state->target_x = (jfgFlopsySinf(wander_angle) * dist) + dog->pos.x;
            state->target_z = (Cosf((s32)wander_angle) * dist) + dog->pos.z;
            TryToUpdateAnim(3U, state->anim_speed);
            state->timer_50--;
            if (state->timer_50 == 0U) {
                s32 rnd = mathRnd(0, 0x64);

                if (rnd >= 0x61) {
                    NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_SCRATCH_PREP);
                } else if (rnd >= 0x5D) {
                    NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_LISTEN);
                } else {
                    NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
                }
            }
            break;
        }

        case JFG_FLOPSY_STATE_RETURN_REGION:
            TryToUpdateAnim(3U, state->anim_speed);
            if (GetRangeSquared2D(dog->pos.x, dog->pos.z, state->target_x, state->target_z) < JFG_FLOPSY_RETURN_DIST_SQ) {
                gMod146_flopsydogfoodgone_bss_1 = JFG_FLOPSY_STATE_IDLE;
                NewFlopsyFunction(dog_raw, gMod146_flopsydogfoodgone_bss_2);
                gMod146_flopsydogfoodgone_bss_2 = JFG_FLOPSY_STATE_WANDER;
            }
            break;

        case JFG_FLOPSY_STATE_SCRATCH_PREP:
            stop_moving = 1;
            TryToUpdateAnim(3U, 1.5f);
            state->timer_50--;
            if (state->timer_50 == 0U) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_SCRATCH);
            }
            break;

        case JFG_FLOPSY_STATE_SCRATCH:
            stop_moving = 1;
            TryToUpdateAnim(3U, 1.0f);
            state->timer_50--;
            if (state->timer_50 == 0U) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
            }
            break;

        case JFG_FLOPSY_STATE_SPOT_REACT:
            stop_moving = 1;
            if (TryToUpdateAnim(3U, 1.0f) != 0) {
                state->timer_50--;
                if (state->timer_50 == 0U) {
                    NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_CHASE_PLAYER);
                }
            }
            break;

        case JFG_FLOPSY_STATE_CHASE_PLAYER:
            state->target_x = closest_player->pos.x;
            state->target_z = closest_player->pos.z;
            TryToUpdateAnim(3U, state->anim_speed);
            if (GetRangeSquared2D(dog->pos.x, dog->pos.z, state->target_x, state->target_z) < JFG_FLOPSY_CLOSE_DIST_SQ) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
            }
            break;

        case JFG_FLOPSY_STATE_APPROACH_FOOD: {
            JfgFlopsyObj *food_obj = state->target_food;

            state->target_x = food_obj->pos.x;
            state->target_z = food_obj->pos.z;
            TryToUpdateAnim(3U, state->anim_speed);
            if (GetRangeSquared2D(dog->pos.x, dog->pos.z, state->target_x, state->target_z) < JFG_FLOPSY_CLOSE_DIST_SQ) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_EAT_FOOD);
            }
            break;
        }

        case JFG_FLOPSY_STATE_EAT_FOOD:
            stop_moving = 1;
            if (TryToUpdateAnim(3U, 1.0f) != 0) {
                state->timer_50--;
                if (state->timer_50 == 0U) {
                    NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
                    objFreeObject(state->target_food);
                }
            }
            break;

        case JFG_FLOPSY_STATE_FLEE_ENEMY:
            state->target_x = closest_player->pos.x;
            state->target_z = closest_player->pos.z;
            TryToUpdateAnim(3U, state->anim_speed * gMod146_flopsydogfoodgone_data_3);
            if (gMod146_flopsydogfoodgone_data_4 < min_enemy_dist_sq) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
            }
            break;

        case JFG_FLOPSY_STATE_LISTEN: {
            f32 loudest_vol = 0.0f;

            stop_moving = 1;
            TryToUpdateAnim(3U, state->anim_speed);
            squadsGetLoudestEvent(dog_raw, &loudest_vol);
            if (loudest_vol > 0.0f) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_BARK);
            }
            break;
        }

        case JFG_FLOPSY_STATE_BARK:
            TryToUpdateAnim(3U, 1.0f);
            state->timer_50--;
            if (state->timer_50 == 0U) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
            }
            break;

        case JFG_FLOPSY_STATE_CARRIED:
            if (state->carried_flag == 0U) {
                NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
            }
            break;

        default:
            break;
    }

    if (stop_moving != 0) {
        state->target_x = dog->pos.x;
        state->target_z = dog->pos.z;
        dog->vel_x = 0.0f;
        dog->vel_z = 0.0f;
    }

    return 0;
}

s16 FlopsyDogFacer(OpaquePtr dog_raw, f32 target_x, f32 target_z) {
    JfgFlopsyObj *dog = dog_raw;
    JfgFlopsyState *state = dog->state;

    switch (gMod146_flopsydogfoodgone_bss_1) {
        case JFG_FLOPSY_STATE_SCRATCH_PREP: {
            s16 turn_delta = (state->turn_dir != 0U) ? (s16)JFG_FLOPSY_FACER_TURN_DELTA : (s16)(-JFG_FLOPSY_FACER_TURN_DELTA);

            state->turn_offset = turn_delta;
            state->flags_06 |= 0x40U;
            return (s16)(dog->rot_x + turn_delta);
        }

        case JFG_FLOPSY_STATE_SPOT_REACT: {
            JfgFlopsyObj *food_obj = state->target_food;

            return (s16)Arctanf(dog->pos.x - food_obj->pos.x, dog->pos.z - food_obj->pos.z);
        }

        case JFG_FLOPSY_STATE_EAT_FOOD:
        case JFG_FLOPSY_STATE_LISTEN:
        case JFG_FLOPSY_STATE_BARK:
        case JFG_FLOPSY_STATE_FACER_HOLD:
            return dog->rot_x;

        default:
            return (s16)(Arctanf(target_x - dog->pos.x, target_z - dog->pos.z) - 0x8000);
    }
}

void FlopsyDogSpotPlayer(OpaquePtr dog_raw) {
    JfgFlopsyObj *dog = dog_raw;

    dog->state->flags_00 &= (u8)(~0x20U);
    NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_SPOT_REACT);
}

void FlopsyDogFoodGone(OpaquePtr dog_raw) {
    JfgFlopsyObj *dog = dog_raw;
    JfgFlopsyState *state = dog->state;

    squadsPrepareToProcessSquaddie(NULL);
    if ((gMod146_flopsydogfoodgone_bss_1 == JFG_FLOPSY_STATE_APPROACH_FOOD) ||
        (gMod146_flopsydogfoodgone_bss_1 == JFG_FLOPSY_STATE_EAT_FOOD)) {
        objRemoveDependancy(dog_raw);
        state->target_food = jfgFlopsyObjFromWord(squadsGetClosestPlayer());
        NewFlopsyFunction(dog_raw, JFG_FLOPSY_STATE_WANDER);
    }
}

s32 FlopsyDogCheckPriority(s32 action_id) {
    const u8 *action_priority = jfgFlopsyActionPriorityIdxTable();
    const u32 *priority_masks = jfgFlopsyPriorityMaskTable();
    u8 priority_idx;

    if ((action_id < 0) || (action_id >= JFG_FLOPSY_ACTION_COUNT)) {
        return 0;
    }

    priority_idx = action_priority[action_id];
    if (priority_idx == 0U) {
        return 0;
    }

    return (s32)((1U << (u32)(gMod146_flopsydogfoodgone_bss_1 & 31)) & priority_masks[priority_idx]);
}
