/* Sprint race AI joypad steering, pickups, hazard firing, countdown, and oil slick hits. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b12.h"

s32 sprintAIJoypad(s32 player_idx, s32 *joy_x, s32 *joy_y, s32 *keys, s32 *dkeys) {
    JfgSprintRacerState *racers = jfgSprintRacers();
    JfgSprintRacerState *racer;
    JfgRaceObject *player;
    JfgRaceObject *next_check;
    const JfgRacecheckState *rc_state;
    f32 target_x;
    f32 target_z;
    f32 steer_gain;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 scale;

    if ((player_idx < 0) || (player_idx >= JFG_SPRINT_MAX_PLAYERS)) {
        return 0;
    }

    racer = &racers[player_idx];
    if (racer->is_ai == 0) {
        return 0;
    }

    if (sprintCountdown() != 0) {
        *joy_x = 0;
        *joy_y = 0;
        *keys = 0;
        *dkeys = 0;
        return 1;
    }

    player = jfgSprintGetPlayerByNo(player_idx);

    if ((racer->stuck_timer >= 0x15) && (raceGameIDNumber == 2)) {
        if ((racer->checkpoint_idx >= 0xF) && (racer->checkpoint_idx < 0x11)) {
            racer->next_check = racecheckFindNext(0x27U);
            racer->prev_check = racecheckFindPrevious(0x28U);
            racer->checkpoint_idx = 0x27;
            racer->wrong_way_lap = 1;
            racer->stuck_timer = 0;
        }
    }

    next_check = racer->next_check;
    rc_state = next_check->state_ptr;

    switch ((s32)racer->ai_lane) {
    case 0:
        target_x = rc_state->lane_targets[0].x;
        target_z = rc_state->lane_targets[0].z;
        steer_gain = 65.0f;
        break;
    case 2:
        target_x = rc_state->lane_targets[1].x;
        target_z = rc_state->lane_targets[1].z;
        steer_gain = 60.0f;
        break;
    case 3:
        target_x = rc_state->lane_targets[3].x;
        target_z = rc_state->lane_targets[3].z;
        steer_gain = 62.5f;
        break;
    default:
        target_x = rc_state->lane_targets[2].x;
        target_z = rc_state->lane_targets[2].z;
        steer_gain = 62.5f;
        break;
    }

    dx = player->pos.x - target_x;
    dz = target_z - player->pos.z;
    dist = sqrtf((dx * dx) + (dz * dz));
    scale = dist;
    if (dist > 0.0f) {
        scale = (rc_state->speed_scale * steer_gain) / dist;
    }

    *joy_x = (s32)(dx * scale);
    *joy_y = (s32)(dz * scale);
    *keys = 0;
    *dkeys = 0;

    switch ((s32)racer->ai_skill) {
    case 0:
        if ((racer->rank != 0) && (racer->boost_cooldown <= 0) && (racer->boost_count > 0)) {
            racer->boost_cooldown = 0x78;
            *dkeys = JFG_SPRINT_BTN_BOOST;
        }
        if ((racer->rank != 3) && (racer->weapon_type != JFG_SPRINT_WEAPON_NONE) && (mathRnd(1, 1000) >= 0x3D0)) {
            *dkeys |= JFG_SPRINT_BTN_FIRE;
        }
        break;
    case 1:
        if ((racer->rank != 0) && (racer->boost_cooldown <= 0) && (racer->boost_count > 0)) {
            if (mathRnd(1, 1000) >= 0x3DF) {
                racer->boost_cooldown = 0x78;
                *dkeys = JFG_SPRINT_BTN_BOOST;
            }
        }
        if ((racer->rank != 3) && (racer->weapon_type != JFG_SPRINT_WEAPON_NONE) && (mathRnd(1, 1000) >= 0x3E4)) {
            *dkeys |= JFG_SPRINT_BTN_FIRE;
        }
        break;
    default:
        break;
    }

    return 1;
}

void sprintPickedUpBoost(s32 player_idx) {
    JfgSprintRacerState *racers = jfgSprintRacers();

    if ((player_idx >= 0) && (player_idx < JFG_SPRINT_MAX_PLAYERS)) {
        if (racers[player_idx].boost_count < JFG_SPRINT_MAX_BOOSTS) {
            racers[player_idx].boost_count += 1;
        }
    }
}

void sprintPickedUpOil(s32 player_idx) {
    JfgSprintRacerState *racers = jfgSprintRacers();

    if ((player_idx >= 0) && (player_idx < JFG_SPRINT_MAX_PLAYERS)) {
        racers[player_idx].weapon_type = JFG_SPRINT_WEAPON_OIL;
    }
}

void sprintPickedUpBomb(s32 player_idx) {
    JfgSprintRacerState *racers = jfgSprintRacers();

    if ((player_idx >= 0) && (player_idx < JFG_SPRINT_MAX_PLAYERS)) {
        racers[player_idx].weapon_type = JFG_SPRINT_WEAPON_BOMB;
    }
}

s32 sprintPlayerBoost(s32 player_idx) {
    JfgSprintRacerState *racers = jfgSprintRacers();

    if ((player_idx >= 0) && (player_idx < JFG_SPRINT_MAX_PLAYERS)) {
        if (racers[player_idx].boost_count > 0) {
            racers[player_idx].boost_count -= 1;
            return 1;
        }
    }

    return 0;
}

s32 sprintPlayerFire(OpaquePtr player_raw, s32 player_idx) {
    JfgSprintRacerState *racers = jfgSprintRacers();
    JfgRaceObject *player = player_raw;
    JfgSprintRacerState *racer;
    JfgSprintHazardSetup setup;
    JfgTrackHeightPoint **height_pts = NULL;
    JfgRaceObject *spawned;
    s32 height_count;
    s32 i;

    if ((player_idx < 0) || (player_idx >= JFG_SPRINT_MAX_PLAYERS)) {
        return 0;
    }

    racer = &racers[player_idx];
    if (racer->weapon_type == JFG_SPRINT_WEAPON_NONE) {
        return 0;
    }

    setup.pos_x = (s16)(s32)player->pos.x;
    setup.pos_y = (s16)(s32)player->pos.y;
    setup.pos_z = (s16)(s32)player->pos.z;

    height_count = jfgSprintTrackGetHeights(player->pos.x, player->pos.z, &height_pts);
    if (height_count != 0) {
        for (i = height_count - 1; i >= 0; i--) {
            f32 floor_y = height_pts[i]->y;
            if (floor_y < player->pos.y) {
                setup.pos_y = (s16)(s32)floor_y;
                break;
            }
        }
    }

    setup.owner_obj = player;

    if (racer->weapon_type == JFG_SPRINT_WEAPON_BOMB) {
        setup.type_id = JFG_SPRINT_OBJ_BOMB;
        setup.scale_param = JFG_SPRINT_HAZARD_SCALE_BOMB;
        if (raceGameSingleScreen != 0) {
            amSndPlay((s32)JFG_SPRINT_SFX_BOMB_DROP, NULL);
        } else {
            jfgSprintAmSndPlayXYZ(JFG_SPRINT_SFX_BOMB_DROP, player->pos, JFG_SPRINT_SFX_PRIORITY, NULL);
        }
    } else {
        if (raceGameSingleScreen == 0) {
            setup.type_id = JFG_SPRINT_OBJ_OIL_MULTI;
            jfgSprintAmSndPlayXYZ(JFG_SPRINT_SFX_OIL_DROP, player->pos, JFG_SPRINT_SFX_PRIORITY, NULL);
        } else {
            setup.type_id = JFG_SPRINT_OBJ_OIL_SINGLE;
            amSndPlay((s32)JFG_SPRINT_SFX_OIL_DROP, NULL);
        }
        setup.scale_param = JFG_SPRINT_HAZARD_SCALE_OIL;
    }

    spawned = jfgSprintSetupObject(&setup);
    if (spawned != NULL) {
        spawned->owner_obj_3C = 0;
    }

    racer->weapon_type = JFG_SPRINT_WEAPON_NONE;
    return 1;
}

s32 sprintCountdown(void) {
    return (gMod031_sprintinit_bss_2 >= JFG_SPRINT_COUNTDOWN_LIMIT) ? 1 : 0;
}

void sprintHitOilSlick(OpaquePtr player_raw) {
    JfgRaceObject *player = player_raw;
    JfgSprintPlayerState *player_state = player->state_ptr;

    if (player_state == NULL) {
        return;
    }

    player_state->oil_timer = 0x1E;
    player_state->spin_state = 2;
    player_state->spin_angle = player_state->base_angle;

    if (raceGameSingleScreen != 0) {
        amSndPlay((s32)JFG_SPRINT_SFX_OIL_HIT, NULL);
    } else {
        u16 voice_sfx;

        if (player_state->sfx_handle_hit != 0) {
            amSndStopXYZ(player_state->sfx_handle_hit);
        }
        if (player_state->sfx_handle_voice != 0) {
            amSndStopXYZ(player_state->sfx_handle_voice);
        }

        jfgSprintAmSndPlayXYZ(
            JFG_SPRINT_SFX_OIL_HIT,
            player->pos,
            JFG_SPRINT_SFX_PRIORITY,
            &player_state->sfx_handle_hit
        );

        if ((player_state->player_id == 0) && (((s32)(u8)numberOfPlayers - (s32)(u8)numberOfAI) == 1)) {
            JfgSprintVoiceRange range = jfgSprintVoiceRangeAt((u8)racingCharacter);
            voice_sfx = (u16)(mathRnd(range.min_sfx, range.max_sfx) & 0xFFFF);
        } else {
            voice_sfx = (u16)(mathRnd(0xA0, 0xA9) & 0xFFFF);
        }

        jfgSprintAmSndPlayXYZ(
            voice_sfx,
            player->pos,
            JFG_SPRINT_SFX_PRIORITY,
            &player_state->sfx_handle_voice
        );
    }

    if (sprintAIPlayer(player_state->player_id) == 0) {
        rumbleMax((s32)player_state->player_id, 0x28, JFG_SPRINT_OIL_RUMBLE_POWER);
    }
}
