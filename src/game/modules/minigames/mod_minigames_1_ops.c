/* Implements sprint race checkpoint tracking, rank calculation, countdown updates, and race finish state transitions. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b13.h"

static void jfgSprintUpdateRacerCheckpoints(JfgSprintRacer *racer, const JfgSprintObj *player_obj, s32 delta_frames) {
    if ((racer->prev_cp != NULL) && (racer->next_cp != NULL)) {
        s32 prev_status = racecheckStatus(
            racer->prev_cp, player_obj->pos.x, player_obj->pos.y, player_obj->pos.z, 1
        );
        s32 next_status = racecheckStatus(
            racer->next_cp, player_obj->pos.x, player_obj->pos.y, player_obj->pos.z, 1
        );
        f32 prev_dist;
        f32 next_dist;
        f32 dist_delta;

        if (next_status == 1) {
            JfgSprintObj *reached_cp = racer->next_cp;
            JfgSprintCheckpointState *cp_state = reached_cp->state;
            s32 next_cp_idx = racer->checkpoint_idx + 1;
            s32 total_cps = gMod031_sprintinit_data_15;

            racer->prev_cp = reached_cp;
            racer->next_cp = racecheckFindNext(cp_state->checkpoint_id);
            racer->checkpoint_idx = next_cp_idx;
            if (next_cp_idx >= total_cps) {
                s32 wrapped_idx = next_cp_idx - total_cps;

                if ((racer->wrong_way_wrap == 0) && (racer->finish_place == 0)) {
                    racer->lap++;
                    wrapped_idx = next_cp_idx - gMod031_sprintinit_data_15;
                }
                racer->checkpoint_idx = wrapped_idx;
                racer->wrong_way_wrap = 0;
            }
        } else if (prev_status == -1) {
            JfgSprintObj *passed_cp = racer->prev_cp;
            JfgSprintCheckpointState *cp_state = passed_cp->state;
            s32 prev_cp_idx = racer->checkpoint_idx - 1;

            racer->next_cp = passed_cp;
            racer->prev_cp = racecheckFindPrevious(cp_state->checkpoint_id);
            racer->checkpoint_idx = prev_cp_idx;
            if (prev_cp_idx < 0) {
                racer->wrong_way_wrap = 1;
                racer->checkpoint_idx = prev_cp_idx + gMod031_sprintinit_data_15;
            }
        }

        prev_dist = racer->next_cp_dist;
        next_dist = racecheckDistance(
            racer->next_cp, player_obj->pos.x, player_obj->pos.y, player_obj->pos.z
        );
        racer->next_cp_dist = next_dist;
        dist_delta = next_dist - prev_dist;
        if ((gMod031_sprintinit_bss_2 <= 0) &&
            (gMod031_sprintinit_data_39 < dist_delta) &&
            (dist_delta < gMod031_sprintinit_data_40)) {
            racer->wrong_way_frames += delta_frames;
        } else {
            racer->wrong_way_frames = 0;
        }
    }

    if (racer->timer_1B > 0) {
        racer->timer_1B = (s8)(racer->timer_1B - delta_frames);
    }
}

static s32 jfgSprintIsRacerBehind(const JfgSprintRacer *racer, const JfgSprintRacer *other) {
    if ((racer->lap < other->lap) || ((s32)racer->finish_place < (s32)other->finish_place)) {
        return 1;
    }
    if (other->lap != racer->lap) {
        return 0;
    }
    if ((racer->wrong_way_wrap != 0) && (other->wrong_way_wrap == 0)) {
        return 1;
    }
    if (other->wrong_way_wrap != racer->wrong_way_wrap) {
        return 0;
    }
    if (racer->checkpoint_idx < other->checkpoint_idx) {
        return 1;
    }
    if ((other->checkpoint_idx == racer->checkpoint_idx) && (other->next_cp_dist < racer->next_cp_dist)) {
        return 1;
    }
    return 0;
}

static void jfgSprintUpdateRanks(JfgSprintRacer *racers, s32 player_count, s32 delta_frames) {
    s32 i;

    for (i = 0; i < player_count; i++) {
        JfgSprintRacer *racer = &racers[i];
        u8 rank = 0;
        s32 j;

        for (j = 0; j < player_count; j++) {
            if ((j != i) && (jfgSprintIsRacerBehind(racer, &racers[j]) != 0)) {
                rank++;
            }
        }

        if (rank == racer->rank) {
            racer->rank_hold_frames = (s16)(racer->rank_hold_frames + delta_frames);
        } else {
            racer->rank_hold_frames = 0;
        }
        racer->rank = rank;

        if ((racer->is_ai != 0) && (racer->ai_index == 0)) {
            JfgSprintObj *prev_cp_obj = racer->prev_cp;
            JfgSprintCheckpointState *cp_state = prev_cp_obj->state;

            if (cp_state->ai_boost_zone != 0) {
                if ((rank == 0) && (racer->rank_hold_frames >= JFG_SPRINT_AI_HOLD_FRAMES)) {
                    racer->ai_mode = 1;
                } else {
                    racer->ai_mode = 0;
                }
            }
        }
    }
}

static void jfgSprintUpdateCountdown(s32 player_count, s32 delta_frames) {
    s32 prev_countdown = gMod031_sprintinit_bss_2;

    if (prev_countdown > 0) {
        s32 next_countdown = prev_countdown - delta_frames;

        gMod031_sprintinit_bss_2 = next_countdown;
        if ((prev_countdown >= JFG_SPRINT_COUNTDOWN_SFX_3) && (next_countdown < JFG_SPRINT_COUNTDOWN_SFX_3)) {
            amSndPlay(JFG_SPRINT_SFX_COUNTDOWN_3, NULL);
        } else if ((prev_countdown >= JFG_SPRINT_COUNTDOWN_SFX_2) && (next_countdown < JFG_SPRINT_COUNTDOWN_SFX_2)) {
            amSndPlay(JFG_SPRINT_SFX_COUNTDOWN_2, NULL);
        } else if ((prev_countdown >= JFG_SPRINT_COUNTDOWN_SFX_1) && (next_countdown < JFG_SPRINT_COUNTDOWN_SFX_1)) {
            amSndPlay(JFG_SPRINT_SFX_COUNTDOWN_1, NULL);
        } else if ((prev_countdown >= JFG_SPRINT_COUNTDOWN_START) && (next_countdown < JFG_SPRINT_COUNTDOWN_START)) {
            amSndPlay(JFG_SPRINT_SFX_COUNTDOWN_GO, NULL);
        }
    }

    if (gMod031_sprintinit_bss_2 < JFG_SPRINT_COUNTDOWN_START) {
        sprintinit_step_2(delta_frames);
        sprintinit_step_1(player_count, delta_frames);
    }

    if ((racingInGame != 0) && (jfgSprintGetRacers()[0].finish_place != 0)) {
        sprintinit_step_3(0, delta_frames);
    }
}

void sprintUpdate(s32 delta_frames) {
    s32 player_count = 0;
    JfgSprintObj **players = jfgSprintGetPlayerList(&player_count);
    JfgSprintRacer *racers = jfgSprintGetRacers();
    s32 i;

    if (player_count <= 0) {
        return;
    }

    for (i = 0; i < player_count; i++) {
        jfgSprintUpdateRacerCheckpoints(&racers[i], players[i], delta_frames);
    }

    jfgSprintUpdateRanks(racers, player_count, delta_frames);
    jfgSprintUpdateCountdown(player_count, delta_frames);
}

static void jfgSprintMarkRacerFinished(JfgSprintRacer *racer) {
    racer->finish_place = (u8)(JFG_SPRINT_MAX_PLAYERS - racer->rank);
    if (racer->is_ai == 0) {
        racer->is_ai = 1;
        racer->ai_mode = (s8)mathRnd(0, 2);
    }
}

static void jfgSprintUpdateActiveRace(s32 player_count, s32 delta_frames) {
    JfgSprintRacer *racers = jfgSprintGetRacers();
    JfgSprintMultiPlayer *multi_players = jfgSprintGetMultiPlayers();
    u32 time_limit = (u32)((s32)raceGameTime * JFG_SPRINT_FRAMES_PER_MIN);
    s32 all_finished = 1;
    s32 i;

    currentGameTime += delta_frames;

    for (i = 0; i < player_count; i++) {
        if (racers[i].finish_place == 0) {
            u32 next_time = multi_players[i].race_time_frames + (u32)delta_frames;

            if ((raceGameType != 0) && (next_time > time_limit)) {
                next_time = time_limit;
            }
            multi_players[i].race_time_frames = next_time;
        }
    }

    gMod031_sprintinit_bss_1 = -1;

    if (raceGameType == 0) {
        for (i = 0; i < player_count; i++) {
            if ((racers[i].lap >= raceGameLaps) && (racers[i].finish_place == 0)) {
                jfgSprintMarkRacerFinished(&racers[i]);
            }
        }
    } else if (currentGameTime >= (s32)time_limit) {
        currentGameTime = (s32)time_limit;
        for (i = 0; i < player_count; i++) {
            jfgSprintMarkRacerFinished(&racers[i]);
        }
    }

    for (i = 0; i < player_count; i++) {
        if ((racers[i].finish_place == 0) && (racers[i].is_ai == 0)) {
            all_finished = 0;
        }
    }

    if (all_finished != 0) {
        for (i = 0; i < player_count; i++) {
            multi_players[i].final_rank_score = (s8)(5 - racers[i].finish_place);
        }
        multiFinished = 1;
        if (raceGameSingleScreen != 0) {
            amDittyPlay(JFG_SPRINT_DITTY_FINISH);
            jfgSprintTuneFadeScaled(gMod031_sprintinit_data_41, 0x20);
        } else if ((racingInGame == 0) || (racers[0].finish_place == JFG_SPRINT_MAX_PLAYERS)) {
            amTunePlay(JFG_SPRINT_TUNE_WIN);
        } else {
            amTunePlay(JFG_SPRINT_TUNE_LOSE);
        }
    }
}

static void jfgSprintHandleRaceFinishedInput(s32 player_count) {
    JfgSprintRacer *racers = jfgSprintGetRacers();
    s32 i;

    for (i = 0; i < player_count; i++) {
        if ((joyGetPressed(i) & JFG_SPRINT_INPUT_ADVANCE_MASK) == 0U) {
            continue;
        }

        if (gMod031_sprintinit_data_21 != 0) {
            mainSaveGlobalFlags();
        }

        if (racingInGame != 0) {
            if (raceGameSingleScreen != 0) {
                mainChangeLevel(racingReturnLevel, racingCharacter, racingReturnSetup, 0x10, 1, 0);
            } else if ((racers[0].finish_place == JFG_SPRINT_MAX_PLAYERS) &&
                       (mainGetGameFlag(JFG_SPRINT_FLAG_STORY_GATE) == 0)) {
                mainChangeLevel(JFG_SPRINT_LEVEL_STORY_UNLOCK, 3, 0, 0x10, 1, 0);
            } else {
                mainChangeLevel(JFG_SPRINT_LEVEL_STORY_DEFAULT, 3, 0, 0x10, 1, 0);
            }
        } else {
            amTuneSetFade(0.5f, 0);
            mainChangeCameras(1);
            mainFrontInit(JFG_SPRINT_FRONT_MENU_MODE, 0, 0);
        }

        multiFinished = 3;
        break;
    }
}

void sprintinit_step_1(s32 player_count, s32 delta_frames) {
    switch (multiFinished) {
        case 0:
            jfgSprintUpdateActiveRace(player_count, delta_frames);
            break;

        case 1: {
            u32 next_fade = ((u32)gameoverFade + (u32)delta_frames) & 0xFFFFU;

            gameoverFade = (s32)next_fade;
            if (next_fade >= (u32)JFG_SPRINT_FADE_MAX) {
                gameoverFade = 0xFF;
                multiFinished = 2;
                if (raceGameSingleScreen != 0) {
                    jfgSprintTuneFadeScaled(2.0f, 0x7F);
                }
            }
            break;
        }

        case 2:
            jfgSprintHandleRaceFinishedInput(player_count);
            break;

        default:
            break;
    }

    if (multiFinished != 0) {
        mainPauseDisable(10);
    }
}
