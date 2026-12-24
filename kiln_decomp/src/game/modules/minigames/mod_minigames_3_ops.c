/* Racing minigame pickup/obstacle controllers and Flopsy dog AI state transition handler. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b16.h"

void racepickupControl(OpaquePtr obj_raw, s32 frame_delta) {
    Wave5ModsSmallJfgRacePickupObj *obj = obj_raw;
    OpaquePtr hit_player_raw = NULL;
    s32 alpha = obj->alpha;
    s32 hit_count;

    if (alpha >= JFG_RACE_ALPHA_INIT_CHECK) {
        s32 required_flag = JFG_RACE_PICKUP_FLAG_BOOST;
        if (obj->model_id == JFG_RACE_MODEL_OIL_PICKUP) {
            required_flag = JFG_RACE_PICKUP_FLAG_OIL;
        } else if (obj->model_id == JFG_RACE_MODEL_BOMB_PICKUP) {
            required_flag = JFG_RACE_PICKUP_FLAG_BOMB;
        }
        if ((raceGamePickups & required_flag) == 0) {
            objFreeObject(obj_raw);
            return;
        }
        alpha = JFG_RACE_ALPHA_MAX;
        obj->alpha = JFG_RACE_ALPHA_MAX;
    }

    if (alpha != 0) {
        alpha += frame_delta * JFG_RACE_ALPHA_FADE_STEP;
        if (alpha >= JFG_RACE_ALPHA_INIT_CHECK) {
            alpha = JFG_RACE_ALPHA_MAX;
        }
        obj->alpha = alpha;
    }

    if (raceGameSingleScreen == 0) {
        obj->rot_x = (s16)(obj->rot_x + (frame_delta << JFG_RACE_ROT_SPEED_SHIFT));
    } else {
        obj->rot_y = (s16)(obj->rot_y + (frame_delta << JFG_RACE_ROT_SPEED_SHIFT));
    }

    hit_count = jfgMinigamesHitPlayer(obj->pos, JFG_RACE_HIT_RADIUS, 1, &hit_player_raw);

    if (obj->alpha == 0) {
        obj->timer += frame_delta;
        if ((hit_count == 0) && (obj->timer >= JFG_RACE_RESPAWN_DELAY)) {
            obj->timer = 0;
            obj->alpha = 1;
        }
        return;
    }

    if (hit_count != 0) {
        JfgRacePlayerObj *player_obj = hit_player_raw;
        s32 player_idx = player_obj->state->player_idx;

        switch (obj->model_id) {
            case JFG_RACE_MODEL_OIL_PICKUP:
                sprintPickedUpOil(player_idx);
                break;
            case JFG_RACE_MODEL_BOMB_PICKUP:
                sprintPickedUpBomb(player_idx);
                break;
            default:
                sprintPickedUpBoost(player_idx);
                break;
        }

        if (raceGameSingleScreen != 0) {
            amSndPlay((s32)JFG_RACE_SFX_PICKUP, NULL);
        } else {
            jfgMinigamesPlaySfxXYZ(JFG_RACE_SFX_PICKUP, obj->pos, JFG_RACE_SFX_PRIORITY, NULL);
        }

        if (obj->timer == 0) {
            obj->alpha = 0;
            return;
        }
        objFreeObject(obj_raw);
        return;
    }

    if (obj->timer != 0) {
        s32 remaining = obj->timer - frame_delta;
        obj->timer = remaining;
        if (remaining <= 0) {
            objFreeObject(obj_raw);
            return;
        }
        if (remaining < JFG_RACE_FADE_OUT_THRESHOLD) {
            obj->alpha = remaining * 4;
        }
    }
}

void raceobstacleInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgRaceObstacleObj *obj = obj_raw;
    JfgRaceObstacleSetup *setup = setup_raw;
    JfgRaceObstacleState *state = obj->state;

    state->lifetime = setup->lifetime;
    state->owner_obj = setup->owner_obj;
    obj->alpha = JFG_RACE_ALPHA_MAX;

    if (raceGameSingleScreen == 0) {
        obj->scale *= gMod116_racepickupinit_data_1;
    }
}

void raceobstacleControl(OpaquePtr obj_raw, s32 frame_delta) {
    JfgRaceObstacleObj *obj = obj_raw;
    JfgRaceObstacleState *state = obj->state;
    OpaquePtr hit_players[JFG_RACE_MAX_HIT_PLAYERS];
    s32 hit_count;
    s32 non_owner_hits = 0;
    s32 owner_still_near = 0;
    s32 idx;

    hit_count = jfgMinigamesHitPlayer(obj->pos, JFG_RACE_HIT_RADIUS, 0, hit_players);

    for (idx = hit_count - 1; idx >= 0; idx--) {
        OpaquePtr hit_obj = hit_players[idx];
        if (state->owner_obj == hit_obj) {
            owner_still_near = 1;
        } else {
            non_owner_hits++;
            if (obj->model_id == JFG_RACE_MODEL_OIL_MULTI) {
                sprintHitOilSlick(hit_obj);
            } else {
                sprintHitBomb(hit_obj);
            }
        }
    }

    if (owner_still_near == 0) {
        state->owner_obj = NULL;
    }

    if (non_owner_hits == 0) {
        s32 remaining = state->lifetime - frame_delta;
        state->lifetime = remaining;
        if (remaining <= 0) {
            objFreeObject(obj_raw);
            return;
        }
        if (remaining < JFG_RACE_FADE_OUT_THRESHOLD) {
            obj->alpha = remaining * 4;
        }
        return;
    }

    switch (obj->model_id) {
        case JFG_RACE_MODEL_OIL_SINGLE:
            amSndPlay((s32)JFG_RACE_SFX_OIL_HIT, NULL);
            break;
        case JFG_RACE_MODEL_OIL_MULTI:
            jfgMinigamesPlaySfxXYZ(JFG_RACE_SFX_OIL_HIT, obj->pos, JFG_RACE_SFX_PRIORITY, NULL);
            break;
        case JFG_RACE_MODEL_BOMB_HAZARD:
            obj->runtime_flags = 1;
            partUpdateTriggers(obj_raw, JFG_RACE_BOMB_TRIGGER_IDX);
            if (raceGameSingleScreen != 0) {
                amSndPlay((s32)JFG_RACE_SFX_BOMB_EXPLODE, NULL);
            } else {
                jfgMinigamesPlaySfxXYZ(JFG_RACE_SFX_BOMB_EXPLODE, obj->pos, JFG_RACE_SFX_PRIORITY, NULL);
            }
            break;
        default:
            break;
    }

    objFreeObject(obj_raw);
}

s32 NewFlopsyFunction(OpaquePtr obj_raw, s32 new_state) {
    Wave5ModsSmallJfgFlopsyObj *obj = obj_raw;
    Wave5ModsSmallJfgFlopsyState *state = obj->state;
    JfgFlopsySquadState *squad = state->squad_obj->state;
    u32 allowed_mask = kFlopsyStatePriorityMask[new_state];
    s32 anim_id = 0;

    squadsPrepareToProcessSquaddie(NULL);

    if (((1U << ((u32)gMod146_flopsydogfoodgone_bss_1 & 31U)) & allowed_mask) == 0U) {
        return 0;
    }

    gMod146_flopsydogfoodgone_bss_1 = new_state;
    state->flags_01 &= (u8)~JFG_FLOPSY_FLAG_SNIFFING;

    switch (gMod146_flopsydogfoodgone_bss_1) {
        case JFG_FLOPSY_STATE_ROAM:
            state->timer = (u8)mathRnd(0x0A, 0x32);
            state->move_speed = (u8)mathRnd(0x64, 0xC8);
            state->turn_delta = (s8)mathRnd(-0x32, 0x32);
            anim_id = JFG_FLOPSY_ANIM_WALK;
            break;

        case JFG_FLOPSY_STATE_PICK_DEST: {
            s32 attempts;
            anim_id = JFG_FLOPSY_ANIM_WALK;
            for (attempts = JFG_FLOPSY_DEST_MAX_RETRIES; ; attempts--) {
                s16 angle = (s16)mathRnd(-0x8000, 0x7FFF);
                f32 dist = (f32)mathRnd(0x64, 0xFA);
                f32 cand_x = obj->pos.x - (jfgFlopsySinf(angle) * dist);
                f32 cand_z = obj->pos.z - (jfgFlopsyCosf(angle) * dist);
                s32 valid;

                if (jfgFlopsyIsPointInRegionIdx(obj->pos.x, obj->pos.z, squad->region_idx) != 0) {
                    valid = (jfgFlopsyDoesLineCrossRegionIdx(obj->pos.x, obj->pos.z, cand_x, cand_z, squad->region_idx, 0) == 0);
                } else {
                    valid = jfgFlopsyIsPointInRegionIdx(cand_x, cand_z, squad->region_idx);
                }

                if (valid != 0) {
                    state->target_x = cand_x;
                    state->target_z = cand_z;
                    break;
                }
                if (attempts == 0) {
                    break;
                }
            }
            break;
        }

        case JFG_FLOPSY_STATE_IDLE:
            state->timer = (u8)mathRnd(0xC8, 0xFA);
            state->idle_variant = (u8)mathRnd(0, 1);
            anim_id = JFG_FLOPSY_ANIM_IDLE;
            break;

        case JFG_FLOPSY_STATE_SIT:
            state->timer = (u8)mathRnd(0x32, 0x46);
            anim_id = JFG_FLOPSY_ANIM_SIT;
            break;

        case JFG_FLOPSY_STATE_BARK_SHORT:
            state->timer = (u8)mathRnd(2, 5);
            anim_id = JFG_FLOPSY_ANIM_BARK;
            break;

        case JFG_FLOPSY_STATE_CHASE_A:
        case JFG_FLOPSY_STATE_CHASE_B:
            anim_id = JFG_FLOPSY_ANIM_RUN;
            break;

        case JFG_FLOPSY_STATE_WAIT_SHORT:
            state->timer = (u8)mathRnd(3, 5);
            anim_id = JFG_FLOPSY_ANIM_SIT;
            break;

        case JFG_FLOPSY_STATE_SNIFF_FLAG:
            anim_id = JFG_FLOPSY_ANIM_IDLE;
            state->flags_01 |= JFG_FLOPSY_FLAG_SNIFFING;
            break;

        case JFG_FLOPSY_STATE_ALERT: {
            f32 loudness = 0.0f;
            squadsGetLoudestEvent(obj_raw, &loudness);
            if (loudness > 0.0f) {
                return NewFlopsyFunction(obj_raw, JFG_FLOPSY_STATE_ROAM);
            }
            state->timer = (u8)mathRnd(0x14, 0x28);
            anim_id = JFG_FLOPSY_ANIM_LISTEN;
            break;
        }

        case JFG_FLOPSY_STATE_BARK_WAIT:
            state->timer = 0x28;
            anim_id = JFG_FLOPSY_ANIM_HOWL;
            break;

        case JFG_FLOPSY_STATE_GROWL:
            TryToSetAnim(JFG_FLOPSY_ANIM_GROUP_HEAD, JFG_FLOPSY_ANIM_GROWL, 0, 0);
            state->timer = (u8)mathRnd(0x96, 0xFA);
            return 1;

        default:
            break;
    }

    if (anim_id != 0) {
        TryToSetAnim(JFG_FLOPSY_ANIM_GROUP_BODY, anim_id, 0, 0);
    }

    return 1;
}
