/* Implements sprint bomb hit reactions, pickup spawning, HUD/instrument rendering, and finish summary overlays. */

#include <stdio.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b13.h"

void sprintHitBomb(OpaquePtr obj_raw) {
    JfgSprintObj *obj = obj_raw;
    JfgSprintShipState *ship = obj->state;

    if (ship == NULL) {
        return;
    }

    ship->bomb_stun_timer = JFG_SPRINT_BOMB_STUN_FRAMES;
    ship->hit_state = 2;
    ship->hit_rot_target = ship->hit_rot_source;

    if (raceGameSingleScreen != 0) {
        amSndPlay(JFG_SPRINT_SFX_BOMB_HIT, NULL);
    } else {
        s32 x_bits = jfgSprintF32AsS32Bits(obj->pos.x);
        s32 z_bits = jfgSprintF32AsS32Bits(obj->pos.z);
        u16 voice_sfx;

        if (ship->sfx_handle_hit != 0) {
            amSndStopXYZ(ship->sfx_handle_hit);
        }
        if (ship->sfx_handle_voice != 0) {
            amSndStopXYZ(ship->sfx_handle_voice);
        }

        amSndPlayXYZ(JFG_SPRINT_SFX_BOMB_HIT, x_bits, obj->pos.y, z_bits, 4U, &ship->sfx_handle_hit);

        if ((ship->player_index == 0) && (((s32)numberOfPlayers - (s32)numberOfAI) == 1)) {
            const JfgSprintSfxRange *ranges = jfgSprintGetCharHitSfxRanges();

            voice_sfx = (u16)mathRnd(ranges[racingCharacter].min_sfx, ranges[racingCharacter].max_sfx);
        } else {
            voice_sfx = (u16)mathRnd(JFG_SPRINT_SFX_VOICE_AI_MIN, JFG_SPRINT_SFX_VOICE_AI_MAX);
        }
        amSndPlayXYZ(voice_sfx, x_bits, obj->pos.y, z_bits, 4U, &ship->sfx_handle_voice);
    }

    if (sprintAIPlayer(ship->player_index) == 0) {
        rumbleMax(ship->player_index, 0x4B, 0.2f);
    }
}

void sprintinit_step_2(s32 delta_frames) {
    s32 spawn_count = gMod031_sprintinit_data_16;
    s32 next_timer;
    s32 spawn_idx;
    const s16 *pickup_ids;
    JfgSprintObj **markers;
    JfgSprintObj *marker;
    JfgSprintPickupSetup setup;
    JfgSprintObj *spawned;

    if ((spawn_count <= 0) || (raceGamePickups == 0)) {
        return;
    }

    next_timer = gMod031_sprintinit_data_18 - delta_frames;
    gMod031_sprintinit_data_18 = next_timer;
    if (next_timer > 0) {
        return;
    }

    if (spawn_count >= 2) {
        do {
            spawn_idx = mathRnd(0, gMod031_sprintinit_data_16 - 1);
        } while (spawn_idx == gMod031_sprintinit_data_17);
    } else {
        spawn_idx = 0;
    }

    pickup_ids = jfgSprintGetPickupIdTable(raceGamePickups);
    markers = jfgSprintGetPickupMarkers();
    marker = markers[spawn_idx];

    setup.type_id = pickup_ids[mathRnd(0, 7)];
    setup.size_flags = 0;
    setup.pos_x = (s16)marker->pos.x;
    setup.pos_y = (s16)marker->pos.y;
    setup.pos_z = (s16)marker->pos.z;
    setup.param_0A = 0xA;

    spawned = jfgSprintSetupObject(&setup, 1);
    if (spawned != NULL) {
        spawned->param_3C = 0;
    }

    gMod031_sprintinit_data_17 = spawn_idx;
    gMod031_sprintinit_data_18 = mathRnd(0, 0xB4) + 0x12C;
}

void sprintInitInstruments(void) {
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_3, 0x266);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_4, 0x269);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_5, 0x267);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_6, 0x268);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_7, 0x26A);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_8, 0x26B);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_9, 0x26C);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_10, 0x26D);
    jfgSprintLoadInstrumentTex(&gMod031_sprintinit_data_11, 0x26E);
}

void sprintinit_step_3(s32 player_idx, s32 delta_frames) {
    if ((player_idx < 0) || (player_idx >= (s32)numberOfPlayers)) {
        return;
    }

    if (gMod031_sprintinit_data_19 == 0) {
        JfgSprintRacer *racer = &jfgSprintGetRacers()[player_idx];
        JfgSprintMultiPlayer *mp = &jfgSprintGetMultiPlayers()[player_idx];
        u32 time_cs = (u32)(((s32)mp->race_time_frames * 100) / JFG_SPRINT_FRAMES_PER_SEC);

        racer->record_ptr = sprintinit_step_6(time_cs, &racer->new_record_flag);
        if (racer->record_ptr != NULL) {
            if (raceGameIDNumber == 0) {
                if ((racer->finish_place == JFG_SPRINT_MAX_PLAYERS) && ((gMainExtData_186 & 1U) == 0U)) {
                    mainSetGameFlag(JFG_SPRINT_FLAG_RACE_0, 1);
                    gMod031_sprintinit_data_22 = 1;
                }
            } else if (raceGameIDNumber == 1) {
                if ((racer->finish_place == JFG_SPRINT_MAX_PLAYERS) && ((gMainExtData_186 & 2U) == 0U)) {
                    mainSetGameFlag(JFG_SPRINT_FLAG_RACE_1, 1);
                    gMod031_sprintinit_data_22 = 1;
                }
            } else if ((raceGameIDNumber == 2) &&
                       (racer->finish_place == JFG_SPRINT_MAX_PLAYERS) &&
                       ((gMainExtData_186 & 4U) == 0U)) {
                mainSetGameFlag(JFG_SPRINT_FLAG_RACE_2, 1);
                gMod031_sprintinit_data_22 = 1;
            }

            if (((gMainExtData_186 & 0x10U) == 0U) &&
                (((u32)gMainExtData_182 >> 18) < 0xBB8U) &&
                (((u32)gMainExtData_183 >> 18) < 0xFA0U)) {
                mainSetGameFlag(JFG_SPRINT_FLAG_RECORD_TIME, 1);
                gMod031_sprintinit_data_22 = 1;
            }

            gMod031_sprintinit_data_21 = 1;
        }
    }

    if (gMod031_sprintinit_data_19 < JFG_SPRINT_FADE_MAX) {
        s32 next_expand = gMod031_sprintinit_data_19 + (delta_frames * 4);

        gMod031_sprintinit_data_19 = next_expand;
        if (next_expand >= JFG_SPRINT_FADE_MAX) {
            gMod031_sprintinit_data_19 = JFG_SPRINT_FADE_MAX;
            gMod031_sprintinit_data_20 = 0;
        }
    } else {
        s32 line_idx = gMod031_sprintinit_data_20;

        if ((line_idx >= 0) && (line_idx < 4)) {
            s32 *line_alphas = jfgSprintGetFinishLineAlphas();
            s32 next_alpha = line_alphas[line_idx] + (delta_frames * 8);

            line_alphas[line_idx] = next_alpha;
            if (next_alpha >= 0x101) {
                gMod031_sprintinit_data_20 = line_idx + 1;
                line_alphas[line_idx] = JFG_SPRINT_FADE_MAX;
            }
        }
    }
}

void sprintinit_step_4(BytePtr *dl, s32 player_idx) {
    s32 center_y;
    s32 half_h;
    s32 text_y;
    s32 expand;
    s32 half_w;
    s32 scaled_h;
    s32 frames;
    s32 mins;
    s32 rem_frames;
    s32 secs;
    s32 cs;
    char time_buf[32];
    s32 *line_alphas;
    s32 cur_y;
    u8 finish_place;

    if ((player_idx < 0) || (player_idx >= (s32)numberOfPlayers)) {
        return;
    }

    if (raceGameSingleScreen != 0) {
        center_y = 0x78;
        if (gMod031_sprintinit_data_22 != 0) {
            text_y = 0x70;
            half_h = 0x1E;
        } else {
            text_y = 0x78;
            half_h = 0x16;
        }
    } else {
        text_y = 0x26;
        if (gMod031_sprintinit_data_22 != 0) {
            center_y = 0x2E;
            half_h = 0x1E;
        } else {
            center_y = 0x26;
            half_h = 0x16;
        }
    }

    expand = gMod031_sprintinit_data_19;
    half_w = (expand << 6) >> 8;
    scaled_h = (half_h * expand) >> 8;
    jfgSprintDrawRect(dl, (s16)(0xA0 - half_w), (s16)(center_y - scaled_h), 0xA0 + half_w, center_y + scaled_h);

    frames = (s32)jfgSprintGetMultiPlayers()[player_idx].race_time_frames;
    mins = frames / JFG_SPRINT_FRAMES_PER_MIN;
    rem_frames = frames % JFG_SPRINT_FRAMES_PER_MIN;
    if (mins >= 100) {
        mins = 99;
    }
    secs = rem_frames / JFG_SPRINT_FRAMES_PER_SEC;
    cs = ((rem_frames % JFG_SPRINT_FRAMES_PER_SEC) * 100) / JFG_SPRINT_FRAMES_PER_SEC;
    sprintf(time_buf, jfgSprintGetStr(&gMod031_sprintinit_data_27), mins, secs, cs);

    fontUseFont(2);
    line_alphas = jfgSprintGetFinishLineAlphas();
    cur_y = text_y - 0x13;
    finish_place = jfgSprintGetRacers()[player_idx].finish_place;
    jfgSprintDrawGlowingText(
        dl, 0xA0, cur_y, jfgSprintGetPlaceNameRev(finish_place), 4, 0, 0x80, 0xFF, 0xFF, line_alphas[0]
    );

    cur_y += 0x0D;
    jfgSprintDrawGlowingText(dl, 0xA0, cur_y, time_buf, 4, 0, 0x80, 0xFF, 0xFF, line_alphas[1]);

    if (gMod031_sprintinit_data_22 != 0) {
        cur_y += 0x0F;
        jfgSprintDrawGlowingText(
            dl, 0xA0, cur_y, jfgSprintGetStr(&gMod031_sprintinit_data_28), 4, 0xFF, 0xFF, 0x40, 0xFF, line_alphas[2]
        );
    }

    jfgSprintDrawGlowingText(
        dl, 0xA0, cur_y + 0x0F, jfgSprintGetStr(&gMod031_sprintinit_data_29), 4, 0xFF, 0x55, 0, 0xFF, line_alphas[3]
    );
}

void sprintinit_step_5(BytePtr *dl, OpaquePtr player_obj_raw) {
    JfgSprintObj *player_obj = player_obj_raw;
    JfgSprintHudRect *rects_fg = jfgSprintGetSpeedBarFg();
    JfgSprintHudRect *rects_bg = jfgSprintGetSpeedBarBg();

    if (player_obj != NULL) {
        JfgSprintShipState *ship = player_obj->state;

        if (ship != NULL) {
            const s32 *weights = jfgSprintGetSpeedBarWeights();
            s32 bar_level = (s32)(ship->speed * gMod031_sprintinit_data_42);
            s32 speed_val;
            s32 over_limit;
            s32 i;

            if (bar_level < 0) {
                bar_level = -bar_level;
            }

            for (i = 0; i < JFG_SPRINT_SPEEDBAR_COUNT; i++) {
                u32 base_rgb = rects_fg[i].color & ~0xFFU;
                s32 alpha = (i < bar_level) ? 0xAA : 0x55;

                rects_fg[i].color = base_rgb | (u32)alpha;
                rects_bg[i].color = base_rgb | (u32)((weights[i] * alpha) >> 8);
            }

            speed_val = (s32)(ship->speed * 25.0f);
            if (speed_val < 0) {
                speed_val = -speed_val;
            }
            over_limit = (speed_val >= 501) ? 1 : 0;
            fxDrawDigitalNumber(0xA8, 0xCC, (s16)speed_val, 3, over_limit);
        }
    }

    jfgSprintDrawRectangles(dl, JFG_SPRINT_SPEEDBAR_COUNT, rects_fg, 0);
    jfgSprintDrawRectangles(dl, JFG_SPRINT_SPEEDBAR_COUNT, rects_bg, 0);
}

static void jfgSprintDraw1PHud(BytePtr *dl) {
    JfgSprintRacer *racers = jfgSprintGetRacers();
    u8 place_idx = (racers[0].finish_place != 0)
        ? (u8)(JFG_SPRINT_MAX_PLAYERS - racers[0].finish_place)
        : racers[0].rank;
    BytePtr *rank_tile = jfgSprintGetRankTile(place_idx);
    char lap_buf[16];
    char ammo_buf[16];

    sprintinit_step_5(dl, jfgSprintGetPlayerObj(0));

    sprintf(lap_buf, jfgSprintGetStr(&gMod031_sprintinit_data_30), racers[0].lap);
    sprintf(ammo_buf, jfgSprintGetStr(&gMod031_sprintinit_data_31), (s32)racers[0].ammo_count);

    fontUseFont(2);
    fontColour(0, 0, 0, (s8)0xFF, 0xFF);
    jfgSprintPrintXY(dl, 0x1F, 0x11, lap_buf, 0);
    jfgSprintPrintXY(dl, 0x117, 0x2B, ammo_buf, 4);
    jfgSprintPrintXY(dl, 0x39, 0xC1, jfgSprintGetPlaceName(place_idx), 0);

    fontColour(0, (s8)0xFF, (s8)0x80, (s8)0xFF, 0xFF);
    jfgSprintPrintXY(dl, 0x1E, 0x10, lap_buf, 0);
    jfgSprintPrintXY(dl, 0x116, 0x2A, ammo_buf, 4);
    jfgSprintPrintXY(dl, 0x38, 0xC0, jfgSprintGetPlaceName(place_idx), 0);

    rcpTileWrite(dl, jfgSprintGetPickupTile(racers[0].pickup_type), 0x26, 0x22, 0xFF, 0xFF, 0xFF, 0xFF);
    rcpTileWrite(dl, jfgSprintGetTileDesc(&gMod031_sprintinit_data_4), 0x116, 0x1C, 0xFF, 0xFF, 0xFF, 0xFF);
    rcpTileWriteX(dl, rank_tile, 43.0f, 209.0f, 1.5f, 1.5f, 0xFE, 1);
    rcpTileWriteX(dl, rank_tile, 42.0f, 208.0f, 1.5f, 1.5f, 0xFF80FE, 1);

    if (racers[0].finish_place != 0) {
        sprintinit_step_4(dl, 0);
    }
}

static void jfgSprintDrawMultiHud(BytePtr *dl, s32 player_count) {
    JfgSprintRacer *racers = jfgSprintGetRacers();
    const JfgSprintMultiHudLayout *layouts = jfgSprintGetMultiHudLayouts();
    const JfgSprintHudColor *colors = jfgSprintGetHudColors();
    char lap_buf[16];
    char ammo_buf[16];
    s32 i;

    for (i = 0; i < player_count; i++) {
        u8 finish_place = racers[i].finish_place;

        if (finish_place == 0) {
            sprintf(lap_buf, jfgSprintGetStr(&gMod031_sprintinit_data_32), racers[i].lap);
            sprintf(ammo_buf, jfgSprintGetStr(&gMod031_sprintinit_data_33), (s32)racers[i].ammo_count);

            fontColour(0, 0, 0, (s8)0xFF, 0xFF);
            fontUseFont(2);
            jfgSprintPrintXY(dl, layouts[i].lap_x + 1, layouts[i].lap_y + 1, lap_buf, 0);
            rcpTileWrite(
                dl, jfgSprintGetTileDesc(&gMod031_sprintinit_data_3),
                layouts[i].icon_x + 1, layouts[i].icon_y + 1, 0, 0, 0, 0xFF
            );
            jfgSprintPrintXY(dl, layouts[i].ammo_x + 1, layouts[i].ammo_y + 1, ammo_buf, 0);

            fontColour((s8)colors[i].r, (s8)colors[i].g, (s8)colors[i].b, (s8)0xFF, 0xFF);
            fontUseFont(2);
            jfgSprintPrintXY(dl, layouts[i].lap_x, layouts[i].lap_y, lap_buf, 0);
            rcpTileWrite(
                dl, jfgSprintGetTileDesc(&gMod031_sprintinit_data_3),
                layouts[i].icon_x, layouts[i].icon_y, 0xFF, 0xFF, 0xFF, 0xFF
            );
            jfgSprintPrintXY(dl, layouts[i].ammo_x, layouts[i].ammo_y, ammo_buf, 0);

            rcpTileWrite(
                dl, jfgSprintGetPickupTile(racers[i].pickup_type),
                layouts[i].pickup_x, layouts[i].pickup_y, 0xFF, 0xFF, 0xFF, 0xFF
            );
            rcpTileWrite(
                dl, jfgSprintGetRankTile(racers[i].rank),
                layouts[i].rank_x + 1, layouts[i].rank_y + 1, 0, 0, 0, 0xFF
            );
            rcpTileWrite(
                dl, jfgSprintGetRankTile(racers[i].rank),
                layouts[i].rank_x, layouts[i].rank_y, colors[i].r, colors[i].g, colors[i].b, 0xFF
            );
        } else {
            s32 align = (i & 1) ? 1 : 0;
            s32 text_x = (i & 1) ? 0x120 : 0x20;

            sprintf(
                lap_buf,
                jfgSprintGetStrOffset(&gMod031_sprintinit_data_33, 8),
                jfgSprintGetFrontTextEntry(0x600),
                jfgSprintGetPlaceNameRev(finish_place)
            );
            fontUseFont(2);
            fontColour(0, 0, 0, (s8)0xFF, 0xFF);
            jfgSprintPrintXY(dl, text_x + 1, layouts[i].lap_y + 1, lap_buf, align);
            fontColour((s8)colors[i].r, (s8)colors[i].g, (s8)colors[i].b, (s8)0xFF, 0xFF);
            jfgSprintPrintXY(dl, text_x, layouts[i].lap_y, lap_buf, align);
        }
    }

    if ((racingInGame != 0) && (racers[0].finish_place != 0)) {
        sprintinit_step_4(dl, 0);
    }
}

static void jfgSprintDrawSplit2PHud(BytePtr *dl, s32 player_count) {
    JfgSprintRacer *racers = jfgSprintGetRacers();
    char lap_buf[16];
    char ammo_buf[16];
    s32 i;

    for (i = 0; i < player_count; i++) {
        const JfgSprintSplitHudLayout *layout = (((viGetVideoMode() & 1) != 0) || (frontGet2PlayerSplit() != 0))
            ? jfgSprintGetSplitHudWide(i)
            : jfgSprintGetSplitHudNormal(i);
        u8 place_idx = (racers[i].finish_place != 0)
            ? (u8)(JFG_SPRINT_MAX_PLAYERS - racers[i].finish_place)
            : racers[i].rank;
        BytePtr *rank_tile = jfgSprintGetRankTile(place_idx);

        sprintf(lap_buf, jfgSprintGetStr(&gMod031_sprintinit_data_34), racers[i].lap);
        sprintf(ammo_buf, jfgSprintGetStr(&gMod031_sprintinit_data_35), (s32)racers[i].ammo_count);

        fontUseFont(2);
        fontColour(0, 0, 0, (s8)0xFF, 0xFF);
        jfgSprintPrintXY(dl, layout->lap_x + 1, layout->lap_y + 1, lap_buf, 0);
        jfgSprintPrintXY(dl, layout->ammo_x + 1, layout->ammo_y + 0xF, ammo_buf, 4);
        jfgSprintPrintXY(dl, layout->rank_x + 0xF, layout->rank_y - 0xF, jfgSprintGetPlaceName(place_idx), 0);

        fontColour(0, (s8)0xFF, (s8)0x80, (s8)0xFF, 0xFF);
        jfgSprintPrintXY(dl, layout->lap_x, layout->lap_y, lap_buf, 0);
        jfgSprintPrintXY(dl, layout->ammo_x, layout->ammo_y + 0xE, ammo_buf, 4);
        jfgSprintPrintXY(dl, layout->rank_x + 0xE, layout->rank_y - 0x10, jfgSprintGetPlaceName(place_idx), 0);

        rcpTileWrite(
            dl, jfgSprintGetTileDesc(&gMod031_sprintinit_data_4),
            layout->ammo_x, layout->ammo_y, 0xFF, 0xFF, 0xFF, 0xFF
        );
        rcpTileWriteX(dl, rank_tile, (f32)(layout->rank_x + 1), (f32)(layout->rank_y + 1), 1.5f, 1.5f, 0xFE, 1);
        rcpTileWriteX(dl, rank_tile, (f32)layout->rank_x, (f32)layout->rank_y, 1.5f, 1.5f, 0xFF80FE, 1);
        rcpTileWrite(
            dl, jfgSprintGetPickupTile(racers[i].pickup_type),
            layout->pickup_x, layout->pickup_y, 0xFF, 0xFF, 0xFF, 0xFF
        );
    }
}

void sprintDrawInstruments(BytePtr *dl, s32 unused_a1, s32 unused_a2, s32 player_count) {
    s32 countdown;

    (void)unused_a1;
    (void)unused_a2;

    if (player_count <= 0) {
        return;
    }

    fontBackground(0, 0, 0, 0);

    if ((multiFinished > 0) && (multiFinished < 10)) {
        s32 screen_w = 0;
        s32 screen_h = 0;
        u32 fade_color;

        fontUseFont(0);
        viGetCurrentSize(&screen_w, &screen_h);
        fade_color = (((u32)(0xFF - gameoverFade)) << 24) | 0xFFFF00U;
        jfgSprintScreenEffect(dl, otherScreen, screen_w, screen_h, fade_color);
    }

    if ((racingInGame != 0) && (raceGameSingleScreen == 0)) {
        jfgSprintDraw1PHud(dl);
    } else if ((raceGameSingleScreen != 0) || (player_count >= 3)) {
        jfgSprintDrawMultiHud(dl, player_count);
    } else {
        jfgSprintDrawSplit2PHud(dl, player_count);
    }

    countdown = gMod031_sprintinit_bss_2;
    if ((countdown > 0) && (countdown < JFG_SPRINT_COUNTDOWN_DRAW_MAX)) {
        BytePtr *cd_tile = jfgSprintGetCountdownTile(countdown / 30);

        if (cd_tile != NULL) {
            rcpTileWrite(dl, cd_tile, 0xA1, 0x79, 0, 0, 0, 0xFF);
            rcpTileWrite(dl, cd_tile, 0x9F, 0x77, 0xFF, 0xFF, 0, 0xFF);
        }
    }
}

void sprintFreeInstruments(void) {
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_6);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_5);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_3);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_4);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_7);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_8);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_9);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_10);
    jfgSprintFreeInstrumentTex(&gMod031_sprintinit_data_11);
}
