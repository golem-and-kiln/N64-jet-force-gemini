/* Racing/sprint match lifecycle, leaderboard insertion, hovercraft collision, and duckshoot initialization. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b15.h"

void racingInGameStart(s32 single_screen) {
    JfgRacePlayerSlot *players = jfgRacePlayers();
    s16 *scores = jfgRaceScores();
    u8 cur_char = (u8)racingCharacter;
    s32 i;

    mainRefreshMultiPlayer();

    for (i = 0; i < JFG_RACE_MAX_PLAYERS; i++) {
        scores[i] = 0;
        players[i].character_type = JFG_RACE_DEFAULT_CHAR_TYPE;
        players[i].char_bits_1B = (u8)((cur_char & JFG_RACE_CHAR_MASK) | (players[i].char_bits_1B & JFG_RACE_CHAR_PRESERVE_MASK));
        cur_char = (u8)((cur_char + 1U) & (JFG_RACE_CHAR_COUNT - 1U));
    }

    raceGameStoredType = raceGameType;
    raceGameStoredLaps = raceGameLaps;
    raceGameStoredPickups = raceGamePickups;
    raceGameStoredStartBoost = raceGameStartBoost;

    raceGameType = 0;
    raceGameLaps = JFG_RACE_DEFAULT_LAPS;
    raceGamePickups = JFG_RACE_DEFAULT_PICKUPS;
    raceGameStartBoost = JFG_RACE_DEFAULT_START_BOOST;
    raceGameSingleScreen = (s8)single_screen;
    currentGameTime = 0;
    multiFinished = 0U;
    numberOfAI = JFG_RACE_DEFAULT_AI_COUNT;
    numberOfPlayers = JFG_RACE_MAX_PLAYERS;
    racingInGame = 1U;
}

void racingInGameEnd(void) {
    raceGameType = raceGameStoredType;
    raceGameLaps = raceGameStoredLaps;
    raceGamePickups = raceGameStoredPickups;
    raceGameStartBoost = raceGameStoredStartBoost;
    numberOfPlayers = 1U;
    racingInGame = 0U;
}

s32 * sprintinit_step_6(u32 time_ms, BytePtr out_rank) {
    u32 *records = jfgRaceTimeTableU32((s32)raceGameIDNumber);
    s32 rank = JFG_RACE_RECORD_COUNT;
    s32 i;
    u32 initials_bits;

    while ((rank > 0) && (time_ms < (records[rank - 1] >> JFG_RACE_TIME_SHIFT))) {
        rank--;
    }

    if (rank == JFG_RACE_RECORD_COUNT) {
        *out_rank = (u8)rank;
        return NULL;
    }

    for (i = JFG_RACE_RECORD_COUNT - 1; i > rank; i--) {
        records[i] = records[i - 1];
    }

    if (((u32)racingCharacter & 3U) != 0U) {
        initials_bits = JFG_RACE_INITIALS_JUNO_BITS;
    } else {
        initials_bits = JFG_RACE_INITIALS_VELA_BITS;
    }

    records[rank] = ((time_ms << JFG_RACE_TIME_SHIFT) & JFG_RACE_TIME_MASK) | initials_bits;
    *out_rank = (u8)rank;
    return jfgRaceTimeTableAsS32Ptr(records);
}

s16 sprintShipCollision(OpaquePtr ship_a_raw, OpaquePtr ship_b_raw) {
    JfgSprintShipObj *ship_a = ship_a_raw;
    JfgSprintShipObj *ship_b = ship_b_raw;
    JfgSprintMesh *mesh_a = ship_a->mesh;
    JfgSprintMesh *mesh_b = ship_b->mesh;
    Wave5ModsSmallJfgSprintShipState *state_a = ship_a->state;
    Wave5ModsSmallJfgSprintShipState *state_b = ship_b->state;
    s16 count_a = mesh_a->sphere_count;
    s16 ret = count_a;
    s32 collided = 0;

    if (count_a != 0) {
        JfgSprintColSphere *sph_a = mesh_a->spheres;
        s16 rem_a = (s16)(count_a - 1);

        for (;;) {
            s16 count_b = mesh_b->sphere_count;

            if (count_b != 0) {
                JfgSprintColSphere *sph_b = mesh_b->spheres;
                s32 rem_b = (s32)count_b - 1;

                for (;;) {
                    f32 dx = (sph_a->offset.x + state_a->pos_x) - (sph_b->offset.x + state_b->pos_x);
                    f32 dy = sph_a->offset.y - sph_b->offset.y;
                    f32 dz = (sph_a->offset.z + state_a->pos_z) - (sph_b->offset.z + state_b->pos_z);
                    f32 sum_rad = sph_a->radius + sph_b->radius;
                    f32 dist_xz = sqrtf((dx * dx) + (dz * dz));

                    sph_b++;
                    if ((-sum_rad < dy) && (dy < sum_rad) && (dist_xz < sum_rad)) {
                        f32 penetration = sum_rad - dist_xz;
                        f32 push_x;
                        f32 push_z;

                        if (dist_xz != 0.0f) {
                            f32 scale = penetration / (2.0f * dist_xz);
                            push_x = dx * scale;
                            push_z = dz * scale;
                        } else {
                            push_x = 0.0f;
                            push_z = dist_xz * -0.5f;
                        }

                        state_a->pos_x += push_x;
                        state_a->pos_z += push_z;
                        state_b->pos_x -= push_x;
                        state_b->pos_z -= push_z;

                        if (penetration > JFG_SPRINT_COLLISION_DIST_THRESH) {
                            collided = 1;
                        }
                    }

                    if (rem_b == 0) {
                        break;
                    }
                    rem_b--;
                }
            }

            ret = rem_a;
            sph_a++;
            if (rem_a == 0) {
                break;
            }
            rem_a--;
        }
    }

    if (collided != 0) {
        if (sprintAIPlayer(state_a->player_idx) == 0) {
            rumbleMax((s32)state_a->player_idx, JFG_SPRINT_SHIP_RUMBLE_STRENGTH, JFG_SPRINT_SHIP_RUMBLE_DUR);
        }
        ret = (s16)sprintAIPlayer(state_b->player_idx);
        if (ret == 0) {
            ret = (s16)rumbleMax((s32)state_a->player_idx, JFG_SPRINT_SHIP_RUMBLE_STRENGTH, JFG_SPRINT_SHIP_RUMBLE_DUR);
        }
    }

    return ret;
}

void duckshootInit(s32 target_count) {
    OpaquePtr *targets = jfgDuckshootTargets();
    s8 idx = 0;

    if (target_count > 0) {
        do {
            JfgDuckshootTargetSetup setup;

            setup.obj_type = JFG_DUCKSHOOT_TARGET_OBJ_TYPE;
            setup.flags_02 = JFG_DUCKSHOOT_TARGET_FLAGS;
            setup.pos_x = 0;
            setup.pos_y = 0;
            setup.pos_z = 0;
            setup.rot_x = 0;
            setup.rot_y = 0;
            setup.rot_z = 0;
            setup.slot_idx = idx;
            setup.reserved_11 = 0;

            targets[(s32)idx] = objSetupObject(jfgDuckshootSetupAsS16(&setup), 1);
            idx++;
        } while ((s32)idx != target_count);
    }

    currentGameTime = multiGameTime;
}
