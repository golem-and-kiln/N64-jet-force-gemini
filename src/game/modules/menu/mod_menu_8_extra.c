/* Implements the title/start screen lifecycle (initialization, state machine & rendering, and cleanup). */

#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b18.h"

void frontInitStartScreen(void) {
    s8 *play_status = jfgStartPlayStatus();
    s32 i;

    rcpSetBorderColour(0, 0, 0);
    joyResetMap();

    for (i = 0; i < 4; i++) {
        play_status[i] = 0;
    }

    gMod063_frontcleanupstartscreen_bss_1 = 2;
    gMod063_frontcleanupstartscreen_data_8 = jfgStartMenuItemsAddrWord();
    gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_FADE_IN;
    gMod063_frontcleanupstartscreen_bss_4 = JFG_START_DRAW_HIDDEN;
    gMod063_frontcleanupstartscreen_bss_2 = 0;
    startscreenOption = 0U;
    gMod063_frontcleanupstartscreen_bss_5 = (s32)JFG_START_PULSE_PHASE_INIT;
    gMod063_frontcleanupstartscreen_bss_7 = 0;
    gMod063_frontcleanupstartscreen_bss_9 = 0;
    gMod063_frontcleanupstartscreen_bss_10 = 4;
    gMod063_frontcleanupstartscreen_bss_8 = JFG_START_LOGO_HOLD_FRAMES;

    jfgStartLoadFrontEndList();

    gMod063_frontcleanupstartscreen_data_4 = jfgStartFrontendPtrWord(JFG_START_FRONT_PTR_TILE_0);
    gMod063_frontcleanupstartscreen_data_5 = jfgStartFrontendPtrWord(JFG_START_FRONT_PTR_TILE_2);
    gMod063_frontcleanupstartscreen_data_6 = jfgStartFrontendPtrWord(JFG_START_FRONT_PTR_TILE_3);
    gMod063_frontcleanupstartscreen_data_7 = jfgStartFrontendPtrWord(JFG_START_FRONT_PTR_TILE_1);

    amTunePlay(JFG_START_TUNE_TITLE);
    amTuneSetVolume(JFG_START_TUNE_VOL_MAX);

    multiPlayerGame = 0U;
    cooperativeGame = 0U;
    numberOfPlayers = 1U;
    mainSetDefaultGame(mainGetGame());
}

s32 frontStartScreen(s32 delta_frames) {
    s32 is_pal;
    s32 logo_y;
    s32 confirm_pressed = 0;
    s32 back_pressed = 0;
    s32 result;
    u32 vtx_addr;
    u32 vtx_cmd;

    mainGetGame();
    is_pal = viGetVideoMode() & 1;
    logo_y = (is_pal != 0) ? 0xB0 : 0xAC;

    if (disable == 0) {
        s32 ctrl_idx;
        for (ctrl_idx = 0; ctrl_idx >= 0; ctrl_idx--) {
            s32 pressed = jfgStartJoyPressed(ctrl_idx);
            confirm_pressed |= pressed & JFG_START_BTN_CONFIRM;
            back_pressed |= pressed & JFG_START_BTN_BACK;
        }
        mainToggleDebug();
    }
    (void)back_pressed;

    switch (gMod063_frontcleanupstartscreen_bss_3) {
    case JFG_START_STATE_FADE_IN:
        if (confirm_pressed != 0) {
            gMod063_frontcleanupstartscreen_bss_2 = 1;
        }
        if (gMod063_frontcleanupstartscreen_bss_2 != 0) {
            s32 timer = gMod063_frontcleanupstartscreen_bss_6 + (delta_frames * 8);
            if (timer >= 0x100) {
                timer = 0xFF;
            }
            gMod063_frontcleanupstartscreen_bss_6 = timer;
            if (timer >= 0xC0) {
                gMod063_frontcleanupstartscreen_bss_7 += delta_frames * 0x10;
                gMod063_frontcleanupstartscreen_bss_4 = JFG_START_DRAW_MENU;
                if (gMod063_frontcleanupstartscreen_bss_7 >= 0xFF) {
                    gMod063_frontcleanupstartscreen_bss_7 = 0xFF;
                    gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_MENU_SELECT;
                }
            }
        } else {
            s32 timer = gMod063_frontcleanupstartscreen_bss_6 + delta_frames;
            if (timer >= 0x100) {
                timer = 0xFF;
            }
            gMod063_frontcleanupstartscreen_bss_6 = timer;
            if (timer >= 0xC0) {
                gMod063_frontcleanupstartscreen_bss_7 += delta_frames * 2;
                gMod063_frontcleanupstartscreen_bss_4 = JFG_START_DRAW_PRESS_START;
                if (gMod063_frontcleanupstartscreen_bss_7 >= 0xFF) {
                    gMod063_frontcleanupstartscreen_bss_7 = 0xFF;
                    gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_WAIT_PRESS;
                }
            }
        }
        break;

    case JFG_START_STATE_WAIT_PRESS:
        gMod063_frontcleanupstartscreen_bss_5 += delta_frames << 10;
        if (gMod063_frontcleanupstartscreen_bss_8 != 0) {
            s32 hold = gMod063_frontcleanupstartscreen_bss_8 - delta_frames;
            gMod063_frontcleanupstartscreen_bss_8 = (hold > 0) ? hold : 0;
        } else {
            s32 alpha = gMod063_frontcleanupstartscreen_bss_9 + (gMod063_frontcleanupstartscreen_bss_10 * delta_frames);
            gMod063_frontcleanupstartscreen_bss_9 = alpha;
            if (alpha >= 0xFF) {
                gMod063_frontcleanupstartscreen_bss_8 = JFG_START_LOGO_HOLD_FRAMES;
                gMod063_frontcleanupstartscreen_bss_9 = 0xFF;
                gMod063_frontcleanupstartscreen_bss_10 = -4;
            } else if (alpha <= 0) {
                gMod063_frontcleanupstartscreen_bss_8 = JFG_START_LOGO_HOLD_FRAMES;
                gMod063_frontcleanupstartscreen_bss_9 = 0;
                gMod063_frontcleanupstartscreen_bss_10 = 4;
            }
        }
        if (confirm_pressed != 0) {
            gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_MENU_SELECT;
            gMod063_frontcleanupstartscreen_bss_4 = JFG_START_DRAW_MENU;
        }
        break;

    case JFG_START_STATE_MENU_SELECT:
        if (confirm_pressed != 0) {
            if (startscreenOption == JFG_START_OPTION_MULTI) {
                s8 *play_status = jfgStartPlayStatus();
                s32 ctrl_idx;
                for (ctrl_idx = 0; ctrl_idx >= 0; ctrl_idx--) {
                    if ((jfgStartJoyPressed(ctrl_idx) & JFG_START_BTN_CONFIRM) != 0) {
                        play_status[ctrl_idx] = 1;
                    }
                }
                gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_MULTI_JOIN;
            } else if (gMod063_frontcleanupstartscreen_bss_1 == (s32)startscreenOption) {
                mainChangeLevel(0, 0, 0, 4, 1, 0);
                amTuneSetFade(1.0f, 0);
                gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_DONE;
            } else {
                multiPlayerGame = 0U;
                numberOfPlayers = 1U;
                numberOfCameras = 1;
                mainFrontInit(JFG_START_FRONT_GAME_SETUP, 0, 0);
                gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_DONE;
            }
            amSndPlay(JFG_START_SFX_CONFIRM, NULL);
        } else if (disable == 0) {
            s32 ctrl_idx;
            for (ctrl_idx = 0; ctrl_idx >= 0; ctrl_idx--) {
                s8 dx = jfgStartJoyDx(ctrl_idx);
                if (dx > 0) {
                    if ((s32)startscreenOption < gMod063_frontcleanupstartscreen_bss_1) {
                        startscreenOption += 1U;
                        amSndPlay(JFG_START_SFX_MOVE, NULL);
                    } else {
                        amSndPlay(JFG_START_SFX_BLOCKED, NULL);
                    }
                    if ((startscreenOption == JFG_START_OPTION_MULTI) && (numberOfJoypads < 2)) {
                        startscreenOption = 2U;
                    }
                } else if (dx < 0) {
                    if ((s32)startscreenOption > 0) {
                        startscreenOption -= 1U;
                        amSndPlay(JFG_START_SFX_MOVE, NULL);
                    } else {
                        amSndPlay(JFG_START_SFX_BLOCKED, NULL);
                    }
                }
            }
            if ((startscreenOption == JFG_START_OPTION_MULTI) && (numberOfJoypads < 2)) {
                startscreenOption = 0U;
            }
        }
        break;

    case JFG_START_STATE_MULTI_JOIN: {
        s8 *play_status = jfgStartPlayStatus();
        s32 player_idx;

        gMod063_frontcleanupstartscreen_bss_6 = 0;
        numberOfPlayers = 0U;
        for (player_idx = 3; player_idx >= 0; player_idx--) {
            if (play_status[player_idx] == 1) {
                numberOfPlayers += 1U;
            }
        }
        multiPlayerGame = 1U;
        cooperativeGame = 0U;
        numberOfCameras = 1;
        mainChangeLevel(JFG_START_MULTI_CHAR_LEVEL, 0, 0, 6, 1, 0);
        gMod063_frontcleanupstartscreen_bss_3 = JFG_START_STATE_DONE;
        break;
    }

    case JFG_START_STATE_DONE:
        break;
    }

    camStandardOrtho(jfgMenuGfxCursor(), jfgMenuMtxCursor());
    texDPTextureX(jfgMenuGfxCursor(), jfgStartObjWordAsOpaque(gMainExtData_216), 4, 0);

    jfgStartEmitGfxCmd(JFG_START_DL_OTHERMODE_HI, JFG_START_DL_OTHERMODE_LO);
    jfgStartEmitGfxCmd(JFG_START_DL_SETPRIMCOLOR, 0xFFFFFFFFU);
    vtx_addr = jfgStartDataWordAddr(&gMod063_frontcleanupstartscreen_data_9);
    vtx_cmd = ((((vtx_addr & 6U) | 0x48U) & 0xFFU) << 16) | JFG_START_DL_VTX_BASE;
    jfgStartEmitGfxCmd(vtx_cmd, vtx_addr);
    jfgStartEmitGfxCmd(JFG_START_DL_TRI_CMD, jfgStartDataWordAddr(&gMod063_frontcleanupstartscreen_data_10));

    texDPInit(jfgMenuGfxCursor());
    fontBackground(0, 0, 0, 0);
    fontUseFont(2);

    result = gMod063_frontcleanupstartscreen_bss_4;

    switch (gMod063_frontcleanupstartscreen_bss_4) {
    case JFG_START_DRAW_PRESS_START:
        if (gMod063_frontcleanupstartscreen_bss_9 != 0xFF) {
            JfgStartSpriteInst sprite;
            s32 sprite_alpha;

            if (is_pal == 0) {
                sprSetTextureFilter(0);
            }
            sprite.rot_x = 0;
            sprite.rot_y = 0;
            sprite.rot_z = (s16)(-jfgStartCamListHead()->rot_z_04);
            sprite.scale = 1.0f;
            sprite.pos.x = -4.0f;
            sprite.pos.y = (f32)(0x64 - logo_y);
            sprite.pos.z = 1.0f;
            sprite.sprite_param = 0.0f;

            sprite_alpha = ((0xFF - gMod063_frontcleanupstartscreen_bss_9) * gMod063_frontcleanupstartscreen_bss_7) / 255;

            jfgStartEmitGfxCmd(JFG_START_DL_RDPPIPESYNC, 0U);
            jfgStartEmitGfxCmd(JFG_START_DL_SETPRIMCOLOR, ((u32)sprite_alpha & 0xFFU) | 0xFFFFFF00U);
            jfgStartDraw2DSprite(&sprite, gMainExtData_217, 0, (u8)sprite_alpha);
            jfgStartEmitGfxCmd(JFG_START_DL_RDPPIPESYNC, 0U);
            jfgStartEmitGfxCmd(JFG_START_DL_SETPRIMCOLOR, 0xFFFFFFFFU);
            sprSetTextureFilter(1);
        }

        result = gMod063_frontcleanupstartscreen_bss_9;
        if (result != 0) {
            s32 press_alpha = (result * gMod063_frontcleanupstartscreen_bss_7) / 255;
            s32 pulse_alpha;

            if (is_pal == 0) {
                jfgStartDrawTileSym(
                    &gMod063_frontcleanupstartscreen_data_4,
                    0xA0,
                    logo_y,
                    0xFFU,
                    0xFFU,
                    0xFFU,
                    (u8)press_alpha
                );
            } else {
                jfgStartDrawTileXSym(
                    &gMod063_frontcleanupstartscreen_data_4,
                    160.0f,
                    (f32)logo_y,
                    0.75f,
                    1.0f,
                    (s32)((u32)press_alpha | 0xFFFFFF00U),
                    0
                );
            }

            pulse_alpha = (((s32)(Sinf((u32)gMod063_frontcleanupstartscreen_bss_5) * 127.0f) + 0x80) * press_alpha) / 255;
            fontColour((s8)0xFF, (s8)0x80, (s8)0x80, (s8)0xFF, pulse_alpha);
            result = jfgMenuPrintXYStr(0xA0, logo_y + 0x34, &gMod063_frontcleanupstartscreen_data_1, 0xC);
        }
        break;

    case JFG_START_DRAW_MENU: {
        s32 opt_idx = gMod063_frontcleanupstartscreen_bss_1;
        JfgStartMenuItem *items = jfgStartMenuItems();

        result = opt_idx + 1;
        if (result != 0) {
            do {
                JfgStartMenuItem *item = &items[opt_idx];
                s32 shade;

                if (opt_idx == (s32)startscreenOption) {
                    shade = 0xFF;
                } else if (opt_idx == JFG_START_OPTION_MULTI) {
                    shade = (numberOfJoypads < 2) ? 0x40 : 0x80;
                } else {
                    shade = 0x80;
                }

                if (is_pal == 0) {
                    jfgStartDrawTileWord(
                        item->tex_list_word,
                        (s32)item->x,
                        (s32)item->y,
                        (u8)shade,
                        (u8)shade,
                        (u8)shade,
                        (u8)gMod063_frontcleanupstartscreen_bss_7
                    );
                } else {
                    s32 rgba = (shade << 24) | (shade << 16) | (shade << 8) | gMod063_frontcleanupstartscreen_bss_7;
                    jfgStartDrawTileXWord(
                        item->tex_list_word,
                        (f32)item->x,
                        (f32)item->y,
                        0.75f,
                        1.0f,
                        rgba,
                        0
                    );
                }

                fontColour((s8)shade, (s8)shade, (s8)0xFF, (s8)0xFF, gMod063_frontcleanupstartscreen_bss_7);
                jfgMenuPrintXYWord((s32)item->x, (s32)item->y + 0x34, item->label_word, 0xC);
                result = opt_idx;
            } while (opt_idx-- != 0);
        }
        break;
    }

    case JFG_START_DRAW_HIDDEN:
        break;
    }

    return result;
}

void frontCleanupStartScreen(void) {
    jfgStartFreeFrontEndList();
    if (gMod063_frontcleanupstartscreen_data_2 != 0) {
        objFreeObject(jfgStartObjWordAsOpaque(gMod063_frontcleanupstartscreen_data_2));
        gMod063_frontcleanupstartscreen_data_2 = 0;
    }
}
