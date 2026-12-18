/* Race checkpoint management, sprint race initialization, and glowing HUD text rendering. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b12.h"

s32 sprintAIPlayer(s8 player_idx) {
    const JfgSprintRacerState *racers = jfgSprintRacers();

    if ((player_idx < 0) || (player_idx >= JFG_SPRINT_MAX_PLAYERS)) {
        return 0;
    }

    return (racers[player_idx].is_ai != 0) ? 1 : 0;
}

void drawGlowingText(
    s32 dl_cursor,
    s32 x,
    s32 y,
    s32 text_ptr,
    s32 align_mode,
    s32 red,
    s32 green,
    s32 blue,
    s32 alpha,
    s32 glow
) {
    s32 glow_weight;
    s32 glow_alpha;

    (void)align_mode;

    if (glow == 0) {
        return;
    }

    if (glow >= 0x100) {
        fontColour((s8)red, (s8)green, (s8)blue, (s8)-1, alpha);
    } else if (glow < 0x80) {
        fontColour((s8)red, (s8)green, (s8)blue, (s8)-1, (alpha * (glow * 2)) >> 8);
    } else {
        glow_weight = (glow < 0xC0) ? ((glow - 0x80) * 4) : ((0x100 - glow) * 4);
        glow_alpha = (alpha * glow_weight) >> 8;

        fontColour((s8)-1, (s8)-1, (s8)-1, (s8)-1, glow_alpha);
        jfgSprintFontPrintXY(dl_cursor, x - 1, y, text_ptr);
        jfgSprintFontPrintXY(dl_cursor, x, y + 1, text_ptr);
        jfgSprintFontPrintXY(dl_cursor, x + 1, y, text_ptr);
        jfgSprintFontPrintXY(dl_cursor, x, y - 1, text_ptr);

        fontColour(
            (s8)((((0xFF - red) * glow_weight) >> 8) + red),
            (s8)((((0xFF - green) * glow_weight) >> 8) + green),
            (s8)((((0xFF - blue) * glow_weight) >> 8) + blue),
            (s8)-1,
            glow_alpha
        );
    }

    jfgSprintFontPrintXY(dl_cursor, x, y, text_ptr);
}

s32 racecheckRefresh(void) {
    JfgRaceObject **racechecks = jfgRacecheckTable();
    JfgRaceObject **pickup_markers = jfgPickupMarkerTable();
    JfgRaceObject **obj_list;
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 count;
    s32 i;

    for (i = JFG_RACECHECK_TABLE_SIZE - 1; i >= 0; i--) {
        racechecks[i] = NULL;
    }

    gMod031_sprintinit_data_15 = 0;
    gMod031_sprintinit_data_16 = 0;
    gMod031_sprintinit_data_17 = -1;
    gMod031_sprintinit_data_18 = 0;

    obj_list = jfgSprintGetObjList(&start_idx, &end_idx);
    count = end_idx - start_idx;
    if (count == 0) {
        return jfgSprintObjListWord(obj_list);
    }

    for (i = 0; i < count; i++) {
        JfgRaceObject *obj = obj_list[start_idx + i];
        if (obj->obj_type == JFG_RACECHECK_OBJ_TYPE) {
            JfgRacecheckState *rc_state = obj->state_ptr;
            racechecks[rc_state->index] = obj;
            gMod031_sprintinit_data_15 += 1;
        } else if (obj->model_id == JFG_RACE_PICKUP_MARKER_MODEL) {
            pickup_markers[gMod031_sprintinit_data_16] = obj;
            gMod031_sprintinit_data_16 += 1;
        }
    }

    return 0;
}

void racecheckInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgRaceObject *obj = obj_raw;
    const JfgRacecheckSetup *setup = setup_raw;
    JfgRacecheckState *rc_state = obj->state_ptr;
    f32 sin_yaw;
    f32 cos_yaw;
    f32 radius;
    s32 i;

    obj->scale = (f32)setup->radius_units * gMod031_sprintinit_data_36;
    obj->rot_y = 0;
    obj->rot_x = (s16)(setup->yaw_units << 10);
    obj->rot_z = 0;

    rc_state->index = setup->index;
    rc_state->checkpoint_idx_01 = setup->checkpoint_idx_12;
    rc_state->allow_lane_switch = setup->allow_lane_switch;
    rc_state->speed_scale = (f32)setup->speed_units * gMod031_sprintinit_data_37;

    radius = (f32)(setup->radius_units * 4);
    rc_state->radius_sq = radius * radius;

    sin_yaw = Sinf((u32)(s32)obj->rot_x);
    cos_yaw = Cosf((s32)obj->rot_x);

    rc_state->plane_normal.x = Sinf((u32)(s32)obj->rot_x);
    rc_state->plane_normal.y = 0.0f;
    rc_state->plane_normal.z = Cosf((s32)obj->rot_x);
    rc_state->plane_d = -(
        (rc_state->plane_normal.x * obj->pos.x) +
        (rc_state->plane_normal.z * obj->pos.z)
    );

    for (i = 0; i < JFG_RACE_LANE_COUNT; i++) {
        f32 lane_offset = (f32)(setup->lane_offsets[i] * 8);
        rc_state->lane_targets[i].x = obj->pos.x + (lane_offset * cos_yaw);
        rc_state->lane_targets[i].z = obj->pos.z - (lane_offset * sin_yaw);
    }
}

OpaquePtr racecheckFindNearest(f32 x, f32 y, f32 z, s32 ignore_y) {
    JfgRaceObject **racechecks = jfgRacecheckTable();
    JfgRaceObject *best_obj = NULL;
    f32 best_dist = gMod031_sprintinit_data_38;
    s32 i;

    for (i = 0; i < JFG_RACECHECK_TABLE_SIZE; i++) {
        JfgRaceObject *obj = racechecks[i];
        if (obj != NULL) {
            f32 dx = obj->pos.x - x;
            f32 dz = obj->pos.z - z;
            f32 dist = (dx * dx) + (dz * dz);

            if (ignore_y == 0) {
                dist += (obj->pos.y - y);
            }

            if ((best_obj == NULL) || (dist < best_dist)) {
                best_obj = obj;
                best_dist = dist;
            }
        }
    }

    return best_obj;
}

OpaquePtr racecheckFindPrevious(u8 start_idx) {
    JfgRaceObject **racechecks = jfgRacecheckTable();
    s32 idx = (s32)start_idx - 1;
    JfgRaceObject *found;

    for (;;) {
        if (idx < 0) {
            idx = JFG_RACECHECK_TABLE_SIZE - 1;
        }
        found = racechecks[idx];
        if ((idx == (s32)start_idx) || (found != NULL)) {
            break;
        }
        idx--;
    }

    return found;
}

OpaquePtr racecheckFindNext(u8 start_idx) {
    JfgRaceObject **racechecks = jfgRacecheckTable();
    s32 idx = (s32)start_idx + 1;
    JfgRaceObject *found;

    for (;;) {
        if (idx >= JFG_RACECHECK_TABLE_SIZE) {
            idx = 0;
        }
        found = racechecks[idx];
        if ((idx == (s32)start_idx) || (found != NULL)) {
            break;
        }
        idx++;
    }

    return found;
}

s32 racecheckStatus(OpaquePtr obj_raw, f32 x, f32 y, f32 z, s32 ignore_y) {
    JfgRaceObject *obj = obj_raw;
    const JfgRacecheckState *rc_state;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;
    f32 plane_dist;

    if (obj == NULL) {
        return 0;
    }

    dx = obj->pos.x - x;
    dz = obj->pos.z - z;
    rc_state = obj->state_ptr;
    dist_sq = (dx * dx) + (dz * dz);

    if (ignore_y == 0) {
        dy = obj->pos.y - y;
        dist_sq = dy * dy;
    }

    if (dist_sq < rc_state->radius_sq) {
        plane_dist = (rc_state->plane_normal.x * x) +
                     (rc_state->plane_normal.y * y) +
                     (rc_state->plane_normal.z * z) +
                     rc_state->plane_d;
        return (plane_dist < 0.0f) ? 1 : -1;
    }

    return 0;
}

f32 racecheckDistance(OpaquePtr obj_raw, f32 x, f32 y, f32 z) {
    JfgRaceObject *obj = obj_raw;
    f32 dist = JFG_SPRINT_DEFAULT_DIST;

    if (obj != NULL) {
        const JfgRacecheckState *rc_state = obj->state_ptr;
        dist = (rc_state->plane_normal.x * x) +
               (rc_state->plane_normal.y * y) +
               (rc_state->plane_normal.z * z) +
               rc_state->plane_d;
    }

    return dist;
}

void sprintInit(void) {
    JfgRaceObject **player_list;
    JfgSprintRacerState *racers = jfgSprintRacers();
    JfgRaceObject *nearest = NULL;
    const JfgRacecheckState *rc_state = NULL;
    s32 player_count = 0;
    s32 i;

    racecheckRefresh();
    player_list = jfgSprintGetPlayerList(&player_count);

    for (i = 0; i < player_count; i++) {
        JfgRaceObject *player = player_list[i];
        JfgSprintRacerState *racer = &racers[i];
        s32 status = 0;

        if (player != NULL) {
            nearest = racecheckFindNearest(player->pos.x, player->pos.y, player->pos.z, 1);
            status = racecheckStatus(nearest, player->pos.x, player->pos.y, player->pos.z, 1);
            if (nearest != NULL) {
                rc_state = nearest->state_ptr;
            }
        }

        if (status == -1) {
            racer->prev_check = racecheckFindPrevious(rc_state->index);
            racer->next_check = nearest;
        } else if (status == 1) {
            racer->prev_check = nearest;
            racer->next_check = racecheckFindNext(rc_state->index);
        } else {
            racer->prev_check = NULL;
            racer->next_check = NULL;
        }

        racer->lap = 0;
        racer->checkpoint_idx = 0;
        racer->next_check_dist = racecheckDistance(
            racer->next_check,
            player->pos.x,
            player->pos.y,
            player->pos.z
        );
        racer->wrong_way_lap = 0;
        racer->is_ai = (u8)(i >= (player_count - (s32)(u8)numberOfAI));
        racer->ai_skill = (s8)(i - 1);
        racer->ai_lane = (u8)(i - 1);
        racer->rank = (u8)i;
        racer->boost_count = (u8)raceGameStartBoost;
        racer->weapon_type = JFG_SPRINT_WEAPON_NONE;
        racer->boost_cooldown = 0;
        racer->rank_timer = 0;
        racer->finished = 0;
        racer->stuck_timer = 0;
    }

    gMod031_sprintinit_bss_2 = JFG_SPRINT_COUNTDOWN_SINGLE;
    if ((racingInGame != 0) && (raceGameSingleScreen == 0)) {
        gMod031_sprintinit_bss_2 = JFG_SPRINT_COUNTDOWN_MULTI;
    }

    gMod031_sprintinit_data_19 = 0;
    gMod031_sprintinit_data_20 = -1;
    gMod031_sprintinit_bss_6 = 0;
    gMod031_sprintinit_bss_7 = 0;
    gMod031_sprintinit_bss_8 = 0;
    gMod031_sprintinit_bss_9 = 0;
    gMod031_sprintinit_data_21 = 0;
    gMod031_sprintinit_data_22 = 0;
}
