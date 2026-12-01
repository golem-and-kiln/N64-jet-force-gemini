/* Jet Force Gemini multiplayer stats screens: kill matrix, survival/race time bars, and hit count matrix. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b10.h"

void frontmultistatsbargettiltlist_step_2(s32 delta, OpaquePtr unused_mode_ptr) {
    JfgMultiStatsSpriteInst sprite;
    JfgMultiStatsPlayer *players = jfgMenuMultiPlayers();
    s16 *title_ids = jfgMod040PageTitleIds();
    char num_buf[16];
    s32 is_transitioning;
    s32 coord_x;
    s32 coord_y;
    s32 row_y;
    s32 row;
    s32 col;
    s32 player_count;

    (void)unused_mode_ptr;

    title_ids[(s32)jfgMod040GetCurrentPage()] = JFG_STATS_TITLE_KILLS;

    sprite.rot_x = 0;
    sprite.rot_y = 0;
    sprite.rot_z = 0;
    sprite.pos.z = 0.0f;
    sprite.scale = 0.75f;

    is_transitioning = jfgMod040UpdateSlideTransition(delta, FALSE);

    jfgMenuTexDPInit();
    jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETPRIMCOLOR, JFG_STATS_DL_PRIM_WHITE);

    player_count = (s32)numberOfPlayers;
    coord_x = (s32)jfgMod040GetPanelX(1) + 0x50;
    coord_y = JFG_STATS_HEADER_Y;
    instScreenToSpriteCoord(&coord_x, &coord_y);
    sprite.pos.y = (f32)coord_y;

    for (row = 0; row < player_count; row += 1) {
        sprite.pos.x = (f32)coord_x;
        sprite.sprite_param = (f32)row;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_CHAR_ICONS));
        coord_x += 0x1E;
    }

    row_y = JFG_STATS_GRID_ROW_START_Y;
    fontUseFont(2);

    for (row = 0; row < player_count; row += 1) {
        JfgMultiStatsPlayer *player = &players[row];
        s32 player_id = (s32)player->player_id;

        coord_x = (s32)jfgMod040GetPanelX(row) - 0x0C;
        coord_y = row_y;
        instScreenToSpriteCoord(&coord_x, &coord_y);

        sprite.pos.x = (f32)coord_x;
        sprite.pos.y = (f32)coord_y;
        sprite.sprite_param = (f32)player->player_id;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_CHAR_ICONS));

        instSpriteToScreenCoord(&coord_x, &coord_y);
        coord_x += 0x1E;
        jfgMenuPrintXYWord(coord_x, row_y, jfgMenuFrontTextWord(JFG_STATS_TEXT_VS_COLON), 0);
        coord_x += 0x3C;

        for (col = 0; col < player_count; col += 1) {
            if (row == col) {
                fontColour((s8)0xFFU, 0x40, 0, (s8)0xFFU, 0xFF);
            } else {
                fontColour((s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
            }

            jfgMenuFormatS32(num_buf, &gMod040_frontmultistatsbargettil_data_8, (s32)player->kills_against[col]);
            jfgMenuPrintXYStr(coord_x, row_y, num_buf, 4);
            coord_x += 0x1E;
        }

        if (is_transitioning == 0) {
            u16 pressed = joyGetPressed(player_id);

            if ((pressed & JFG_STATS_BTN_NEXT) != 0U) {
                jfgMod040SetNextPage(JFG_STATS_PAGE_3);
            }
            if ((joyGetPressed(player_id) & JFG_STATS_BTN_BACK) != 0U) {
                jfgMod040SetNextPage(JFG_STATS_PAGE_1);
            }
        }

        row_y += JFG_STATS_ROW_STEP_Y;
    }
}

void frontmultistatsbargettiltlist_step_3(s32 delta, OpaquePtr unused_mode_ptr) {
    JfgMultiStatsSpriteInst sprite;
    JfgMultiStatsPlayer **ordered = jfgMenuOrderedPlayers();
    s16 *title_ids = jfgMod040PageTitleIds();
    u16 *bar_counts = jfgMod040BarCounts();
    const s8 *bar_targets = jfgMod040BarTargets();
    char min_tens[8];
    char min_ones[4];
    char sec_tens[8];
    char sec_ones[4];
    char cs_tens[8];
    char cs_ones[4];
    char num_buf[16];
    s32 is_transitioning;
    s32 player_count;
    s32 row_y;
    s32 player_idx;
    s32 tick_idx;

    (void)unused_mode_ptr;

    if (gMod040_frontmultistatsbargettil_bss_15 == JFG_STATS_MODE_TIME_LIMIT) {
        title_ids[(s32)jfgMod040GetCurrentPage()] = JFG_STATS_TITLE_TIME;
    } else {
        title_ids[(s32)jfgMod040GetCurrentPage()] = JFG_STATS_TITLE_ALT;
    }

    sprite.rot_x = 0;
    sprite.rot_y = 0;
    sprite.rot_z = 0;
    sprite.pos.z = 0.0f;

    is_transitioning = jfgMod040UpdateSlideTransition(delta, TRUE);

    jfgMenuTexDPInit();
    jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETPRIMCOLOR, JFG_STATS_DL_PRIM_WHITE);

    player_count = (s32)numberOfPlayers;
    row_y = JFG_STATS_ROW_START_Y;

    if (((s32)bar_counts[0] < (s32)bar_targets[0]) &&
        (jfgMod040GetPanelX(0) == JFG_STATS_PANEL_REST_X) &&
        (jfgMod040GetPanelX(1) == JFG_STATS_PANEL_REST_X)) {
        s16 timer = (s16)(jfgMod040GetBarAnimTimer() - delta);

        jfgMod040SetBarAnimTimer(timer);
        if (timer < 0) {
            s32 idx;

            jfgMod040SetBarAnimTimer((s16)(timer + JFG_STATS_BAR_STEP_INTERVAL_SLOW));
            for (idx = 0; idx < player_count; idx += 1) {
                if ((s32)bar_counts[idx] < (s32)bar_targets[idx]) {
                    bar_counts[idx] = (u16)(bar_counts[idx] + 1U);
                }
            }
            amSndPlay(JFG_STATS_SFX_BAR_TICK, NULL);
        }
    }

    fontUseFont(2);

    for (player_idx = 0; player_idx < player_count; player_idx += 1) {
        JfgMultiStatsPlayer *player = ordered[player_idx];
        s32 player_id = (s32)player->player_id;
        s32 coord_x = (s32)jfgMod040GetPanelX(player_idx);
        s32 coord_y = row_y;
        s32 tick_count = (s32)bar_counts[player_idx];

        instScreenToSpriteCoord(&coord_x, &coord_y);
        sprite.pos.x = (f32)coord_x;
        sprite.pos.y = (f32)coord_y;
        sprite.sprite_param = (f32)player_idx;
        sprite.scale = 0.75f;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_RANK_ICONS));

        sprite.pos.x += 40.0f;
        sprite.sprite_param = (f32)player->player_id;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_CHAR_ICONS));

        instSpriteToScreenCoord(&coord_x, &coord_y);
        coord_x += 0x46;

        jfgMenuGetTime(player->time_ticks, min_tens, sec_tens, cs_tens);
        min_ones[0] = min_tens[1];
        min_ones[1] = '\0';
        min_tens[1] = '\0';
        sec_ones[0] = sec_tens[1];
        sec_ones[1] = '\0';
        sec_tens[1] = '\0';
        cs_ones[0] = cs_tens[1];
        cs_ones[1] = '\0';
        cs_tens[1] = '\0';

        jfgMenuPrintXYStr(coord_x, row_y, min_tens, 4);
        coord_x += 8;
        jfgMenuPrintXYStr(coord_x, row_y, min_ones, 4);
        coord_x += 6;
        jfgMenuPrintXYPtr(coord_x, row_y, &gMod040_frontmultistatsbargettil_data_9, 4);
        coord_x += 6;
        jfgMenuPrintXYStr(coord_x, row_y, sec_tens, 4);
        coord_x += 8;
        jfgMenuPrintXYStr(coord_x, row_y, sec_ones, 4);
        coord_x += 6;
        jfgMenuPrintXYPtr(coord_x, row_y, &gMod040_frontmultistatsbargettil_data_10, 4);
        coord_x += 6;
        jfgMenuPrintXYStr(coord_x, row_y, cs_tens, 4);
        coord_x += 8;
        jfgMenuPrintXYStr(coord_x, row_y, cs_ones, 4);

        coord_x += 0x22;
        jfgMenuFormatS32(num_buf, &gMod040_frontmultistatsbargettil_data_11, tick_count);
        jfgMenuPrintXYStr(coord_x, row_y, num_buf, 0);

        coord_x += 0x1C;
        coord_y = row_y + JFG_STATS_BAR_TICK_Y_OFFSET;
        instScreenToSpriteCoord(&coord_x, &coord_y);

        sprite.pos.x = (f32)coord_x;
        sprite.pos.y = (f32)coord_y;
        sprite.sprite_param = 0.0f;
        sprite.scale = 1.0f;

        for (tick_idx = 0; tick_idx < tick_count; tick_idx += 1) {
            if ((tick_idx + 1) == tick_count) {
                sprite.sprite_param = 1.0f;
            }
            jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_BAR_TICK));
            sprite.pos.y += 4.0f;
        }

        if (is_transitioning == 0) {
            if ((joyGetPressed(player_id) & JFG_STATS_BTN_NEXT) != 0U) {
                if (gMod040_frontmultistatsbargettil_bss_15 == JFG_STATS_MODE_TIME_SUB) {
                    jfgMod040SetNextPage(JFG_STATS_PAGE_3);
                } else {
                    jfgMod040SetNextPage(JFG_STATS_PAGE_2);
                }
            }
        }

        row_y += JFG_STATS_ROW_STEP_Y;
    }
}

void frontmultistatsbargettiltlist_step_4(s32 delta, OpaquePtr unused_mode_ptr) {
    JfgMultiStatsSpriteInst sprite;
    JfgMultiStatsPlayer *players = jfgMenuMultiPlayers();
    s16 *title_ids = jfgMod040PageTitleIds();
    char num_buf[16];
    s32 is_transitioning;
    s32 coord_x;
    s32 coord_y;
    s32 row_y;
    s32 row;
    s32 col;
    s32 player_count;

    (void)unused_mode_ptr;

    title_ids[(s32)jfgMod040GetCurrentPage()] = JFG_STATS_TITLE_DEFAULT;

    sprite.rot_x = 0;
    sprite.rot_y = 0;
    sprite.rot_z = 0;
    sprite.pos.z = 0.0f;
    sprite.scale = 0.75f;

    is_transitioning = jfgMod040UpdateSlideTransition(delta, FALSE);

    jfgMenuTexDPInit();
    jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETPRIMCOLOR, JFG_STATS_DL_PRIM_WHITE);

    player_count = (s32)numberOfPlayers;
    coord_x = (s32)jfgMod040GetPanelX(1) + 0x29;
    coord_y = JFG_STATS_HEADER_Y;
    instScreenToSpriteCoord(&coord_x, &coord_y);
    sprite.pos.y = (f32)coord_y;

    for (row = 0; row < player_count; row += 1) {
        sprite.pos.x = (f32)coord_x;
        sprite.sprite_param = (f32)row;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_RANK_ICONS));
        coord_x += 0x28;
    }

    row_y = JFG_STATS_GRID_ROW_START_Y;
    fontUseFont(2);

    for (row = 0; row < player_count; row += 1) {
        JfgMultiStatsPlayer *player = &players[row];
        s32 player_id = (s32)player->player_id;

        coord_x = (s32)jfgMod040GetPanelX(row);
        coord_y = row_y;
        instScreenToSpriteCoord(&coord_x, &coord_y);

        sprite.pos.x = (f32)coord_x;
        sprite.pos.y = (f32)coord_y;
        sprite.sprite_param = (f32)player->player_id;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_CHAR_ICONS));

        instSpriteToScreenCoord(&coord_x, &coord_y);
        coord_x += 0x28;

        for (col = 0; col < player_count; col += 1) {
            jfgMenuFormatS32(num_buf, &gMod040_frontmultistatsbargettil_data_12, (s32)player->hits_against[col]);
            jfgMenuPrintXYStr(coord_x, row_y - 6, num_buf, 4);
            coord_x += 0x28;
        }

        if (is_transitioning == 0) {
            if ((joyGetPressed(player_id) & JFG_STATS_BTN_NEXT) != 0U) {
                jfgMod040SetNextPage(JFG_STATS_PAGE_4);
            }
            if ((joyGetPressed(player_id) & JFG_STATS_BTN_BACK) != 0U) {
                s32 stats_mode = gMod040_frontmultistatsbargettil_bss_15;

                if ((stats_mode == JFG_STATS_MODE_TIME_SUB) || (stats_mode == JFG_STATS_MODE_ALT)) {
                    jfgMod040SetNextPage(JFG_STATS_PAGE_1);
                } else {
                    jfgMod040SetNextPage(JFG_STATS_PAGE_2);
                }
            }
        }

        row_y += JFG_STATS_ROW_STEP_Y;
    }
}
