/* Implements region stats summary UI, weapon stat cards, colour-cycled progress bars, and tribal screen setup/teardown. */

#include <stdio.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b06.h"

s32 frontdisplayregion_step_10(s32 delta_ticks) {
    JfgMenuGameSave *game = jfgMenuGameSave();
    JfgMenuObjectSlot *objects = jfgMenuCurrentObjects();
    s32 prev_timer = gMod014_frontdisplayregion_data_35;
    s32 cur_timer;
    s32 blink_timer;
    char text_buf[64];

    if (prev_timer < JFG_MENU_REGION_SUMMARY_MAX_T) {
        gMod014_frontdisplayregion_data_35 = prev_timer + delta_ticks;
    }
    cur_timer = gMod014_frontdisplayregion_data_35;

    if ((prev_timer == 0) ||
        ((prev_timer < JFG_MENU_REVEAL_T_TRIBALS) && (cur_timer >= JFG_MENU_REVEAL_T_TRIBALS)) ||
        ((prev_timer < JFG_MENU_REVEAL_T_STAT0) && (cur_timer >= JFG_MENU_REVEAL_T_STAT0) &&
         (gMod014_frontdisplayregion_bss_6 != -1)) ||
        ((prev_timer < JFG_MENU_REVEAL_T_STAT1) && (cur_timer >= JFG_MENU_REVEAL_T_STAT1) &&
         (gMod014_frontdisplayregion_bss_7 != -1)) ||
        ((prev_timer < JFG_MENU_REVEAL_T_STAT2) && (cur_timer >= JFG_MENU_REVEAL_T_STAT2) &&
         (gMod014_frontdisplayregion_bss_8 != -1)) ||
        ((prev_timer < JFG_MENU_REVEAL_T_TIME) && (cur_timer >= JFG_MENU_REVEAL_T_TIME))) {
        amSndPlay(JFG_MENU_SND_REVEAL, NULL);
    }

    jfgMenuDrawRectangles(jfgMenuGlobalGfxSlot(), 1, &gMod014_frontdisplayregion_data_34, 0);
    fontUseFont(JFG_MENU_FONT_DEFAULT);
    fontBackground(0, 0, 0, 0);
    fontColour(JFG_MENU_COLOUR_BYTE_FF, JFG_MENU_COLOUR_BYTE_FF, 0, JFG_MENU_COLOUR_BYTE_FF, JFG_MENU_ALPHA_FULL);
    jfgMenuPrintXY(0xA0, 0x21, jfgMenuFrontTextWord(JFG_MENU_TEXT_REGION_SUMMARY), 0x0C);

    camStandardOrtho(jfgMenuGlobalGfxSlot(), jfgMenuGlobalMtxSlot());
    sprSetTextureFilter(0);

    blink_timer = gMod014_frontdisplayregion_data_36 - delta_ticks;
    if (blink_timer < 0) {
        blink_timer += JFG_MENU_BLINK_PERIOD;
    }
    gMod014_frontdisplayregion_data_36 = blink_timer;

    if ((u32)gMod014_frontdisplayregion_data_35 >= (u32)JFG_MENU_REVEAL_T_TRIBALS) {
        s32 icon_x = 0x2D;
        s32 icon_y = 0x48;

        jfgMenuPrintXY(0x19, 0x32, jfgMenuFrontTextWord(JFG_MENU_TEXT_TRIBAL_STATUS), 0);
        fontColour(
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_ALPHA_FULL
        );
        jfgMenuPrintXY(0x55, 0x46, jfgMenuFrontTextWord(JFG_MENU_TEXT_STAT_SAVED), 0);
        jfgMenuPrintXY(0x55, 0x5A, jfgMenuFrontTextWord(JFG_MENU_TEXT_STAT_DEAD), 0);
        jfgMenuPrintXY(0x55, 0x6E, jfgMenuFrontTextWord(JFG_MENU_TEXT_STAT_REMAIN), 0);

        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_43), (s32)game->cur_tribals_saved);
        jfgMenuPrintXYStr(0x4E, 0x46, text_buf, 1);

        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_44), (s32)game->cur_tribals_dead);
        jfgMenuPrintXYStr(0x4E, 0x5A, text_buf, 1);

        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_45), (s32)game->cur_tribals_remaining);
        jfgMenuPrintXYStr(0x4E, 0x6E, text_buf, 1);

        if ((gMod014_frontdisplayregion_bss_9 != 0) &&
            ((u32)gMod014_frontdisplayregion_data_36 >= JFG_MENU_BLINK_ON_THRESH)) {
            fontColour(
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_COLOUR_BYTE_FF,
                0,
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_ALPHA_FULL
            );
            jfgMenuPrintXY(0x4E, 0x50, jfgMenuFrontTextWord(JFG_MENU_TEXT_NEW_RECORD), 0);
        }

        instScreenToSpriteCoord(&icon_x, &icon_y);
        objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x = (f32)icon_x;
        objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.y = (f32)icon_y;
        objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 1.0f;
        frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

        objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.y -= 20.0f;
        objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 2.0f;
        frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

        objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.y -= 20.0f;
        objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 0.0f;
        frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);
    }

    if (((u32)gMod014_frontdisplayregion_data_35 >= (u32)JFG_MENU_REVEAL_T_STAT0) &&
        (gMod014_frontdisplayregion_bss_6 != -1)) {
        frontdisplayregion_step_11(JFG_REGION_STAT_KILLS, gMod014_frontdisplayregion_bss_6, 0x8C, 0x32);
    }

    if (((u32)gMod014_frontdisplayregion_data_35 >= (u32)JFG_MENU_REVEAL_T_STAT1) &&
        (gMod014_frontdisplayregion_bss_7 != -1)) {
        frontdisplayregion_step_11(JFG_REGION_STAT_ACCURACY, gMod014_frontdisplayregion_bss_7, 0x8C, 0x6E);
    }

    if (((u32)gMod014_frontdisplayregion_data_35 >= (u32)JFG_MENU_REVEAL_T_STAT2) &&
        (gMod014_frontdisplayregion_bss_8 != -1)) {
        frontdisplayregion_step_11(JFG_REGION_STAT_SHOTS, gMod014_frontdisplayregion_bss_8, 0x8C, 0xAA);
    }

    if ((u32)gMod014_frontdisplayregion_data_35 >= (u32)JFG_MENU_REVEAL_T_TIME) {
        f32 total_sec = (f32)game->level_time_ticks / 60.0f;
        s32 hours = (s32)total_sec / 3600;
        f32 rem_after_hours = total_sec - ((f32)hours * 3600.0f);
        s32 mins = (s32)rem_after_hours / 60;
        f32 rem_secs = rem_after_hours - ((f32)mins * 60.0f);
        s32 secs = (s32)rem_secs;
        s32 cs = (s32)((rem_secs - (f32)secs) * 100.0f);

        fontColour(
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            0,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_ALPHA_FULL
        );
        jfgMenuPrintXY(0x19, 0x82, jfgMenuFrontTextWord(JFG_MENU_TEXT_TIME_TAKEN), 0);

        fontColour(
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_COLOUR_BYTE_FF,
            JFG_MENU_ALPHA_FULL
        );
        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_46), hours, mins, secs, cs);
        jfgMenuPrintXYStr(0x19, 0x96, text_buf, 0);

        if ((gMod014_frontdisplayregion_bss_10 != 0) &&
            ((u32)gMod014_frontdisplayregion_data_36 >= JFG_MENU_BLINK_ON_THRESH)) {
            fontColour(
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_COLOUR_BYTE_FF,
                0,
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_ALPHA_FULL
            );
            jfgMenuPrintXY(0x19, 0x8C, jfgMenuFrontTextWord(JFG_MENU_TEXT_NEW_RECORD), 0);
        }
    }

    sprSetTextureFilter(1);
    return 1;
}

void frontdisplayregion_step_11(s32 stat_type, s32 weapon_idx, s32 x, s32 y) {
    JfgMenuGameSave *game = jfgMenuGameSave();
    JfgMenuObjectSlot *objects = jfgMenuCurrentObjects();
    s32 label_x = x + 0x28;
    s32 val_y = y + 0x1E;
    s32 icon_x;
    s32 icon_y;
    f32 saved_x;
    f32 saved_y;
    char text_buf[64];

    fontColour(JFG_MENU_COLOUR_BYTE_FF, JFG_MENU_COLOUR_BYTE_FF, 0, JFG_MENU_COLOUR_BYTE_FF, JFG_MENU_ALPHA_FULL);
    jfgMenuPrintXY(x, y, jfgMenuFrontTextIndexedWord(JFG_MENU_TEXT_STAT_CAT_BASE, stat_type), 0);

    fontColour(
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_ALPHA_FULL
    );

    switch (stat_type) {
    case JFG_REGION_STAT_KILLS:
        jfgMenuPrintXY(label_x, val_y, jfgMenuFrontTextWord(JFG_MENU_TEXT_KILLS), 0);
        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_47), (u32)game->weapon_kills[weapon_idx]);
        jfgMenuPrintXYStr(x + 0x8C, val_y, text_buf, 1);
        break;

    case JFG_REGION_STAT_ACCURACY: {
        u32 shots = game->weapon_shots[weapon_idx];
        f32 accuracy_pct;

        jfgMenuPrintXY(label_x, val_y, jfgMenuFrontTextWord(JFG_MENU_TEXT_TIME_ELAPSED), 0);
        if (shots == 0U) {
            accuracy_pct = 0.0f;
        } else {
            accuracy_pct = ((f32)game->weapon_hits[weapon_idx] / (f32)shots) * 100.0f;
        }
        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_48), &accuracy_pct);
        jfgMenuPrintXYStr(x + 0x8C, val_y, text_buf, 1);
        break;
    }

    case JFG_REGION_STAT_SHOTS:
        jfgMenuPrintXY(label_x, val_y, jfgMenuFrontTextWord(JFG_MENU_TEXT_BEST_TIME_LABEL), 0);
        sprintf(text_buf, jfgMenuStr(&gMod014_frontdisplayregion_data_49), game->weapon_shots[weapon_idx]);
        jfgMenuPrintXYStr(x + 0x8C, val_y, text_buf, 1);
        break;

    default:
        break;
    }

    jfgMenuPrintXY(label_x, y + 0x0D, jfgMenuFrontTextIndexedWord(JFG_MENU_TEXT_WEAPON_BASE, weapon_idx), 0);

    if (jfgMenuIsItemLoaded(weapon_idx + JFG_MENU_DPAD_WEAPON_OFFSET) == 0) {
        loadFrontEndItem(weapon_idx + JFG_MENU_DPAD_WEAPON_OFFSET);
    }

    objects[JFG_MENU_OBJ_WEAPON_SLOT].scale = 1.0f;
    objtrans = JFG_MENU_ALPHA_FULL;
    icon_x = x + 0x12;
    icon_y = y + 0x18;
    saved_x = objects[JFG_MENU_OBJ_WEAPON_SLOT].pos.x;
    saved_y = objects[JFG_MENU_OBJ_WEAPON_SLOT].pos.y;
    instScreenToSpriteCoord(&icon_x, &icon_y);
    objects[JFG_MENU_OBJ_WEAPON_SLOT].pos.x = (f32)icon_x;
    objects[JFG_MENU_OBJ_WEAPON_SLOT].pos.y = (f32)icon_y;
    objects[JFG_MENU_OBJ_WEAPON_SLOT].def_idx = (s16)(weapon_idx + JFG_MENU_DPAD_WEAPON_OFFSET);
    frontDrawObj(JFG_MENU_OBJ_WEAPON_SLOT);
    objects[JFG_MENU_OBJ_WEAPON_SLOT].pos.x = saved_x;
    objects[JFG_MENU_OBJ_WEAPON_SLOT].pos.y = saved_y;
    objtrans = JFG_MENU_ALPHA_FULL;
    sprSetTextureFilter(0);
}

void frontShowRegionStats(void) {
    JfgMenuGameSave *game = jfgMenuGameSave();
    JfgMenuLevelState *level = jfgMenuLevelState();
    const s8 *tribal_table = jfgMenuTribalTable();
    f32 best_accuracy = 0.0f;
    s32 best_kills = 0;
    u32 best_shots = 0U;
    s32 total_kills = 0;
    s32 i;
    JfgMenuRegionSaveStats *rstats;
    s32 saved_any = 0;
    u8 cur_saved;
    u8 prev_saved;

    gMod014_frontdisplayregion_bss_3 = 1;
    gMod014_frontdisplayregion_bss_6 = -1;
    gMod014_frontdisplayregion_bss_7 = -1;
    gMod014_frontdisplayregion_bss_8 = -1;

    for (i = 0; i < JFG_MENU_WEAPON_STAT_COUNT; i += 1) {
        u32 shots = game->weapon_shots[i];
        u32 hits = game->weapon_hits[i];
        u16 kills = game->weapon_kills[i];

        if (best_shots < shots) {
            best_shots = shots;
            gMod014_frontdisplayregion_bss_8 = i;
        }
        if (hits != 0U) {
            f32 acc = (f32)hits / (f32)shots;

            if (best_accuracy < acc) {
                best_accuracy = acc;
                gMod014_frontdisplayregion_bss_7 = i;
            }
        }
        if (best_kills < (s32)kills) {
            best_kills = (s32)kills;
            gMod014_frontdisplayregion_bss_6 = i;
        }
        total_kills += (s32)kills;
    }

    rstats = &game->regions[level->region_id];
    if ((s32)rstats->best_score < total_kills) {
        rstats->best_score = (u16)total_kills;
        saved_any = 1;
    }

    gMod014_frontdisplayregion_bss_9 = 0;
    gMod014_frontdisplayregion_bss_10 = 0;

    cur_saved = game->cur_tribals_saved;
    prev_saved = rstats->tribals_saved;
    if (prev_saved < cur_saved) {
        s32 total_saved_all = 0;
        s32 total_possible_all = 0;

        rstats->tribals_saved = cur_saved;
        saved_any = 1;
        rstats->tribals_dead = game->cur_tribals_dead;
        rstats->best_time = (s32)game->level_time_ticks;
        gMod014_frontdisplayregion_bss_9 = 1;

        for (i = 0; i < JFG_MENU_REGION_SAVE_COUNT; i += 1) {
            total_saved_all += (s32)game->regions[i].tribals_saved;
            total_possible_all += (s32)tribal_table[i];
        }
        if ((total_possible_all == total_saved_all) &&
            (mainGetGameFlag(JFG_MENU_FLAG_ALL_TRIBALS) == 0)) {
            mainSetGameFlag(JFG_MENU_FLAG_ALL_TRIBALS, 1);
        }
    } else {
        u32 cur_time = game->level_time_ticks;

        if ((cur_time < (u32)rstats->best_time) && (cur_saved >= prev_saved)) {
            rstats->best_time = (s32)cur_time;
            gMod014_frontdisplayregion_bss_10 = 1;
            saved_any = 1;
        }
    }

    amTunePlay(JFG_MENU_TUNE_REGION_STATS);
    if (saved_any != 0) {
        mainSaveGame((s32)game->save_slot);
    }
}

void frontDisplayRegion(BytePtr *gfx_ptr, s32 region_id, s32 world_id, s32 tribals_remaining, s32 alpha) {
    s32 region_text_id = jfgMenuFrontTextIndexedWord(JFG_MENU_TEXT_REGION_BASE, region_id);
    s32 box_w = jfgMenuFrontTextWidth(region_text_id, JFG_MENU_FONT_DEFAULT, 1) + 0x28;
    s32 msg_w;
    char msg_buf[32];

    sprintf(
        msg_buf,
        jfgMenuStr(&gMod014_frontdisplayregion_data_50),
        tribals_remaining,
        jfgMenuFrontTextWord(JFG_MENU_TEXT_TRIBALS_LEFT)
    );
    msg_w = jfgMenuStringWidth(msg_buf, JFG_MENU_FONT_DEFAULT, 1) + 0x28;
    if (box_w < msg_w) {
        box_w = msg_w;
    }

    jfgMenuDrawWindow(gfx_ptr, 0, 0xA0 - (box_w >> 1), 0x33, box_w, 0x2E, (alpha * 0xA4) >> 8);
    fontUseFont(JFG_MENU_FONT_DEFAULT);
    fontBackground(0, 0, 0, 0);
    fontColour(0, JFG_MENU_COLOUR_BYTE_C0, JFG_MENU_COLOUR_BYTE_C0, JFG_MENU_COLOUR_BYTE_FF, alpha);
    jfgMenuPrintXYPtr(gfx_ptr, 0x9F, 0x3D, region_text_id, 0x0C);
    jfgMenuPrintXYPtr(gfx_ptr, 0x9F, 0x4A, frontGetWorldName(world_id), 0x0C);
    fontColour(
        JFG_MENU_COLOUR_BYTE_C0,
        JFG_MENU_COLOUR_BYTE_C0,
        JFG_MENU_COLOUR_BYTE_C0,
        JFG_MENU_COLOUR_BYTE_FF,
        alpha
    );
    jfgMenuPrintXYPtrStr(gfx_ptr, 0x9F, 0x57, msg_buf, 0x0C);
}

void frontdisplayregion_step_12(s32 cur_val, s32 max_val, s32 x0, s32 y0, s32 x1, s32 y1, s32 alpha) {
    JfgMenuRect rects[JFG_MENU_BAR_MAX_RECTS];
    JfgMenuColourCycle cycle;
    s32 rect_count = 0;
    s32 width;
    s32 fill_x;
    s32 cur_x;

    if (max_val == 0) {
        return;
    }

    instSpriteToScreenCoord(&x0, &y0);
    instSpriteToScreenCoord(&x1, &y1);
    width = x1 - x0;
    fill_x = ((s32)((u32)width * (u32)((cur_val << 16) / max_val)) >> 16) + x0;

    for (cur_x = x0 + JFG_MENU_BAR_STEP_PX; cur_x < x1; cur_x += JFG_MENU_BAR_STEP_PX) {
        s32 left_x = cur_x - 2;
        s32 bar_alpha = (cur_x < fill_x) ? JFG_MENU_BAR_FILL_ALPHA : JFG_MENU_BAR_BG_ALPHA;
        s32 out_alpha = (bar_alpha * alpha) >> 8;

        initColourCycle(&cycle, JFG_MENU_BAR_COLOUR_CYCLE_ID);
        updateColourCycle(&cycle, (objTvTimes(JFG_MENU_BAR_COLOUR_CYCLE_PERIOD) * (left_x - x0)) / width);

        rects[rect_count].x0 = (s16)left_x;
        rects[rect_count].y0 = (s16)y0;
        rects[rect_count].x1 = (s16)cur_x;
        rects[rect_count].y1 = (s16)y1;
        rects[rect_count].color =
            ((u32)cycle.rgba[0] << 24) |
            ((u32)cycle.rgba[1] << 16) |
            ((u32)cycle.rgba[2] << 8) |
            (u32)out_alpha;
        rect_count += 1;
    }

    jfgMenuDrawRectangles(jfgMenuGlobalGfxSlot(), rect_count, rects, 0);
}

void frontmenupodiumgettiltlist_step_1(void) {
    rcpClearScreen(jfgMenuGlobalGfxSlot(), jfgMenuGlobalMtxWord(), 0);
    texDPInit(jfgMenuGlobalGfxSlot());
    jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_SETFOGCOLOR, 0xFFFFFFFFU);
    jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_FOG_MOVEWORD, JFG_MENU_DL_FOG_DATA);
    jfgMenuEmitGlobalGfxCmd(JFG_GFX_RDPPIPESYNC, 0U);
    camSetNo(0);
    camSetFOV(JFG_MENU_CAM_FOV_TRIBAL, 1);
    camSetView(jfgMenuGlobalGfxSlot(), NULL);
    camStandardPersp(jfgMenuGlobalGfxSlot(), jfgMenuGlobalMtxSlot());
}

void tribalScreenInit(void) {
    JfgMenuPlayerObj *player = jfgMenuPlayerFromWord(objGetPlayerNo(0));
    s32 char_idx = (s32)frontmenupodiumgettiltlist_step_6(player->state);
    JfgMenuGameSave *game;

    loadFrontEndList(jfgMenuS32AsS16(&gMod018_frontmenupodiumgettiltli_data_3));
    setupFrontEndList(jfgMenuS32AsS16(&gMod018_frontmenupodiumgettiltli_data_4));
    frontMapInitWorldIcons();

    game = jfgMenuGameSave();
    gMod018_frontmenupodiumgettiltli_bss_13 = (s32)game->chars[char_idx].current_world;
    gMainExtData_258 = JFG_MENU_TRIBAL_INIT_VAL;
    gMod018_frontmenupodiumgettiltli_bss_15 = 0;
}

void tribalScreenCleanup(void) {
    freeFrontEndList(jfgMenuS32AsS16(&gMod018_frontmenupodiumgettiltli_data_3));
    frontMapCleanupWorldIcons();
}
