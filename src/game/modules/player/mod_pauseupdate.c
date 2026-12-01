/* Pause menu lifecycle, screen transitions, multiplayer pause overlay, and charge effect texture init. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b00.h"

void pauseInit(s32 pause_arg) {
    s32 player_raw;
    s32 level_num;
    s32 world_id;
    s32 entry_idx;
    JfgPauseWorldEntry *world_table;

    if (mainGetPauseMode() != 0) {
        return;
    }

    player_raw = objGetPlayerNo(0);
    if (player_raw != 0) {
        JfgPausePlayerObj *player = jfgPausePlayerFromWord(player_raw);
        gMod019_pauseupdate_bss_3 = (s32)player->state->character_id;
    } else {
        gMod019_pauseupdate_bss_3 = (s32)mainGetNextCharacter();
    }

    gMod019_pauseupdate_bss_4 = gMod019_pauseupdate_bss_3;
    level_num = levelGetNumber();
    gMod019_pauseupdate_bss_1 = level_num;
    gMod019_pauseupdate_bss_2 = level_num;

    world_id = (s32)levelGetWorld(level_num);
    world_table = jfgPauseWorldEntries(&gMod019_pauseupdate_data_1);
    gMod019_pauseupdate_data_3 = 0;
    entry_idx = 0;
    while ((world_table[entry_idx].entry_word != 0) && ((s32)world_table[entry_idx].world_id != world_id)) {
        entry_idx += 1;
    }
    if (world_table[entry_idx].entry_word != 0) {
        gMod019_pauseupdate_data_3 = entry_idx;
    }

    gMod019_pauseupdate_bss_5 = (s32)cooperativeGame;
    gMod019_pauseupdate_bss_12 = 0;
    gMod019_pauseupdate_bss_13 = 0;
    gMod019_pauseupdate_bss_14 = 0;
    gMod019_pauseupdate_bss_15 = 0;

    mainSetPauseMode(1);
    gMod012_frontmenuframetrackdrawi_bss_19 = (s32)amTuneGetVolume();
    amTuneSetFade(JFG_PAUSE_TUNE_FADE_HALF, 0);
    frontSetMenuFrame(JFG_PAUSE_FRAME_W, JFG_PAUSE_FRAME_H);
    amSndPlay(JFG_PAUSE_SND_OPEN, NULL);

    gMod019_pauseupdate_bss_17 = 0;
    gMod019_pauseupdate_bss_16 = 1;
    gMod019_pauseupdate_bss_11 = pause_arg;
    gMod019_pauseupdate_bss_18 = JFG_PAUSE_SCREEN_EXIT_GAME;
    gMod019_pauseupdate_bss_19 = JFG_PAUSE_SCREEN_NONE;
    gMod019_pauseupdate_bss_6 = JFG_PAUSE_TRANS_IDLE;
    pauseSetScreen(JFG_PAUSE_SCREEN_MENU);
    gMod019_pauseupdate_bss_20 = 0;
}

void pauseSetScreen(s32 screen_id) {
    gMod019_pauseupdate_bss_19 = screen_id;
    gMod019_pauseupdate_bss_6 = JFG_PAUSE_TRANS_PENDING;
}

s32 pauseGetScreen(void) {
    return gMod019_pauseupdate_bss_18;
}

void pauseupdate_step_1(void) {
    runlinkFreeCode(JFG_PAUSE_MOD_PAUSE);
}

s32 pauseGetPauseCharacter(void) {
    return gMod019_pauseupdate_bss_3;
}

void pauseupdate_step_2(s32 unused_arg) {
    (void)unused_arg;

    switch ((JfgPauseScreenId)gMod019_pauseupdate_bss_18) {
    case JFG_PAUSE_SCREEN_MENU:
        menuScreenCleanup();
        break;
    case JFG_PAUSE_SCREEN_MAP:
        frontCleanupMap();
        runlinkFreeCode(JFG_PAUSE_MOD_MAP_TRIBAL);
        frontMenuFrameSetEnable(1);
        break;
    case JFG_PAUSE_SCREEN_TRIBAL:
        tribalScreenCleanup();
        runlinkFreeCode(JFG_PAUSE_MOD_MAP_TRIBAL);
        frontMenuFrameSetEnable(1);
        break;
    case JFG_PAUSE_SCREEN_WEAPON:
        weaponScreenCleanup();
        frontMenuFrameSetEnable(1);
        break;
    case JFG_PAUSE_SCREEN_HEALTH:
        healthScreenCleanup();
        runlinkFreeCode(JFG_PAUSE_MOD_HEALTH);
        frontMenuFrameSetEnable(1);
        break;
    case JFG_PAUSE_SCREEN_OPTIONS:
        frontCleanupOptionsPage();
        runlinkFreeCode(JFG_PAUSE_MOD_OPTIONS);
        break;
    case JFG_PAUSE_SCREEN_INVENTORY:
        inventoryScreenCleanup();
        frontMenuFrameSetEnable(1);
        break;
    case JFG_PAUSE_SCREEN_SHIP:
        shipScreenCleanup();
        break;
    case JFG_PAUSE_SCREEN_MULTI:
        pauseupdate_step_4();
        break;
    default:
        break;
    }
}

void pauseSetNewLevel(s32 level_id, s32 character_id, s32 setup_id, s32 mode_flags) {
    gMod019_pauseupdate_bss_7 = level_id;
    gMod019_pauseupdate_bss_8 = character_id;
    gMod019_pauseupdate_bss_9 = setup_id;
    gMod019_pauseupdate_bss_10 = mode_flags;
    gMod019_pauseupdate_bss_19 = JFG_PAUSE_SCREEN_CHANGE_LVL;
    gMod019_pauseupdate_bss_6 = JFG_PAUSE_TRANS_PENDING;
}

void pauseUpdate(BytePtr *gfx_ptr, s32 *mtx_ptr, s32 *vtx_ptr, s32 delta_ticks) {
    s32 pending_screen;
    s32 start_transition;

    frontgfx = jfgPauseBytesAsU32(*gfx_ptr);
    frontmtx = (u32)(*mtx_ptr);
    frontvtx = (u32)(*vtx_ptr);

    fontWindowDisable(1);
    if (runlinkIsModuleLoaded(JFG_PAUSE_MOD_RAIN) != 0) {
        rainSetDraw(0);
    }

    pending_screen = gMod019_pauseupdate_bss_19;
    if ((pending_screen != JFG_PAUSE_SCREEN_NONE) && (gMod019_pauseupdate_bss_20 != 0)) {
        switch ((JfgPauseScreenId)pending_screen) {
        case JFG_PAUSE_SCREEN_MENU:
            menuScreenInit();
            break;
        case JFG_PAUSE_SCREEN_MAP:
            frontInitMap(1);
            break;
        case JFG_PAUSE_SCREEN_TRIBAL:
            tribalScreenInit();
            break;
        case JFG_PAUSE_SCREEN_WEAPON:
            weaponScreenInit();
            break;
        case JFG_PAUSE_SCREEN_HEALTH:
            healthScreenInit();
            break;
        case JFG_PAUSE_SCREEN_OPTIONS:
            frontInitOptionsPage(1);
            break;
        case JFG_PAUSE_SCREEN_INVENTORY:
            inventoryScreenInit();
            break;
        case JFG_PAUSE_SCREEN_SHIP:
            shipScreenInit();
            break;
        case JFG_PAUSE_SCREEN_EXIT_GAME:
            mmFlushFreeStack();
            mmSetDelay(0);
            pauseupdate_step_1();
            mmSetDelay(2);
            frontClearMenuFrame(2);
            if (runlinkIsModuleLoaded(JFG_PAUSE_MOD_EXTRA_12) != 0) {
                runlinkFreeCode(JFG_PAUSE_MOD_EXTRA_12);
            }
            break;
        case JFG_PAUSE_SCREEN_CHANGE_LVL:
            mmFlushFreeStack();
            mmSetDelay(0);
            pauseupdate_step_1();
            mmSetDelay(2);
            frontClearMenuFrame(2);
            if (runlinkIsModuleLoaded(JFG_PAUSE_MOD_EXTRA_12) != 0) {
                runlinkFreeCode(JFG_PAUSE_MOD_EXTRA_12);
            }
            menuFrameChangeLevel(
                gMod019_pauseupdate_bss_7,
                gMod019_pauseupdate_bss_8,
                gMod019_pauseupdate_bss_9,
                gMod019_pauseupdate_bss_10
            );
            break;
        case JFG_PAUSE_SCREEN_MULTI:
            pauseupdate_step_3();
            break;
        default:
            break;
        }

        gMod019_pauseupdate_bss_18 = gMod019_pauseupdate_bss_19;
        gMod019_pauseupdate_bss_19 = JFG_PAUSE_SCREEN_NONE;
        gMod019_pauseupdate_bss_6 = JFG_PAUSE_TRANS_IDLE;
        gMod019_pauseupdate_bss_20 = 0;
        pending_screen = JFG_PAUSE_SCREEN_NONE;
    }

    start_transition = (pending_screen != JFG_PAUSE_SCREEN_NONE)
        && ((s32)frontGetMenuFrameAlpha() == JFG_PAUSE_ALPHA_FULL)
        && (frontGetMenuFullyOpen() != 0)
        && (gMod019_pauseupdate_bss_6 == JFG_PAUSE_TRANS_PENDING)
        && (frontMenuFrameTrackDrawingOn() == 0);

    if (start_transition == 0) {
        switch ((JfgPauseScreenId)gMod019_pauseupdate_bss_18) {
        case JFG_PAUSE_SCREEN_MENU:
        case JFG_PAUSE_SCREEN_8:
            pauseClearScreen();
            menuScreen((s8)delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_MAP:
            frontMap(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_TRIBAL:
            pauseClearScreen();
            tribalScreen(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_WEAPON:
            pauseClearScreen();
            weaponScreen(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_HEALTH:
            pauseClearScreen();
            healthScreen(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_OPTIONS:
            frontOptionsPage(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_INVENTORY:
            pauseClearScreen();
            inventoryScreen(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_SHIP:
            pauseClearScreen();
            shipScreen(delta_ticks);
            break;
        case JFG_PAUSE_SCREEN_MULTI:
            pauseClearScreen();
            pauseupdate_step_5(delta_ticks, NULL, NULL);
            break;
        default:
            break;
        }
    }

    if (gMod019_pauseupdate_bss_19 != JFG_PAUSE_SCREEN_NONE) {
        if (gMod019_pauseupdate_bss_6 == JFG_PAUSE_TRANS_PENDING) {
            if (start_transition != 0) {
                mmFlushFreeStack();
                mmSetDelay(0);
                pauseupdate_step_2(gMod019_pauseupdate_bss_18);
                mmSetDelay(2);
                gMod019_pauseupdate_bss_20 = 1;
            } else {
                frontSetMenuFrameFade(JFG_PAUSE_FADE_IN_STEP);
            }
        }
    } else {
        frontSetMenuFrameFade(JFG_PAUSE_FADE_OUT_STEP);
    }

    *gfx_ptr = jfgPauseU32AsBytes(frontgfx);
    *mtx_ptr = (s32)frontmtx;
    *vtx_ptr = (s32)frontvtx;
}

s32 targetMode(void) {
    return gMod019_pauseupdate_data_2;
}

void multiPlayerPauseInit(void) {
    if (mainGetPauseMode() == 0) {
        mainSetPauseMode(1);
        gMod012_frontmenuframetrackdrawi_bss_19 = (s32)amTuneGetVolume();
        amTuneSetFade(JFG_PAUSE_TUNE_FADE_HALF, 0);
        frontSetMenuFrame(JFG_PAUSE_FRAME_W, JFG_PAUSE_FRAME_H);
        amSndPlay(JFG_PAUSE_SND_OPEN, NULL);
        gMod019_pauseupdate_bss_17 = 0;
        gMod019_pauseupdate_bss_16 = 1;
        gMod019_pauseupdate_bss_18 = JFG_PAUSE_SCREEN_EXIT_GAME;
        gMod019_pauseupdate_bss_19 = JFG_PAUSE_SCREEN_NONE;
        gMod019_pauseupdate_bss_6 = JFG_PAUSE_TRANS_IDLE;
        pauseSetScreen(JFG_PAUSE_SCREEN_MULTI);
        gMod019_pauseupdate_bss_20 = 0;
    }
}

void pauseupdate_step_3(void) {
    loadFrontEndList(jfgPauseS32SlotAsS16(&gMod019_pauseupdate_data_4));
    setupFrontEndList(jfgPauseS32SlotAsS16(&gMod019_pauseupdate_data_5));
    gMod019_pauseupdate_bss_21 = 0;
    gMod019_pauseupdate_bss_24 = 0;
    gMod019_pauseupdate_bss_22 = JFG_PAUSE_PULSE_STEP;
    gMod019_pauseupdate_bss_23 = 0;
    gMod019_pauseupdate_bss_25 = 0;
}

void pauseupdate_step_4(void) {
    freeFrontEndList(jfgPauseS32SlotAsS16(&gMod019_pauseupdate_data_4));
}

void pauseupdate_step_5(s32 delta_ticks, s32 *unused_arg2, BytePtr unused_arg3) {
    s32 dy_pos_count = 0;
    s32 dy_neg_count = 0;
    s32 dx_pos_count = 0;
    s32 dx_neg_count = 0;
    s32 any_select = 0;
    s32 any_back = 0;
    s32 player_idx;
    s32 pulse_delta;
    s32 pulse_val;
    s32 saved_cam_mode;
    s32 saved_cam_no;
    f32 saved_fov;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 center_x;

    (void)unused_arg2;
    (void)unused_arg3;

    if (numberOfPlayers != 0U) {
        for (player_idx = (s32)numberOfPlayers - 1; player_idx >= 0; player_idx -= 1) {
            s32 pressed = jfgPauseJoyPressedAt(player_idx);
            s8 joy_dy = jfgPauseJoyDyAt(player_idx);
            s8 joy_dx = jfgPauseJoyDxAt(player_idx);

            any_select |= pressed & JFG_PAUSE_JOY_CONFIRM_MASK;
            any_back |= pressed & JFG_PAUSE_JOY_CANCEL_MASK;
            dy_pos_count += (joy_dy > 0) ? 1 : 0;
            dy_neg_count += (joy_dy < 0) ? 1 : 0;
            dx_neg_count += (joy_dx < 0) ? 1 : 0;
            dx_pos_count += (joy_dx > 0) ? 1 : 0;
        }
    }

    pulse_delta = gMod019_pauseupdate_bss_22;
    pulse_val = gMod019_pauseupdate_bss_21 + (delta_ticks * pulse_delta);
    gMod019_pauseupdate_bss_21 = pulse_val;
    if (pulse_val >= JFG_PAUSE_PULSE_LIMIT) {
        gMod019_pauseupdate_bss_21 = JFG_PAUSE_PULSE_BOUNCE_MAX - pulse_val;
        gMod019_pauseupdate_bss_22 = -pulse_delta;
    } else if (pulse_val < 0) {
        gMod019_pauseupdate_bss_21 = -pulse_val;
        gMod019_pauseupdate_bss_22 = -pulse_delta;
    }

    saved_cam_mode = camGetMode();
    saved_cam_no = camGetNo();
    saved_fov = camGetFOV();

    camSetMode(0);
    camSetNo(0);
    camSetScissor(jfgPauseGlobalGfxSlot());
    viGetCurrentSize(&screen_w, &screen_h);
    center_x = (s32)((u32)screen_w >> 1);
    (void)((u32)screen_h >> 1);

    rcpClearScreen(jfgPauseGlobalGfxSlot(), jfgPauseGlobalMtxWord(), 0);
    texDPInit(jfgPauseGlobalGfxSlot());
    jfgPauseEmitGfxCmd(JFG_PAUSE_DL_SETFOGCOLOR, 0xFFFFFFFFU);
    jfgPauseEmitGfxCmd(JFG_PAUSE_DL_FOG_MOVEWORD, JFG_PAUSE_DL_FOG_DATA);
    jfgPauseEmitGfxCmd(JFG_GFX_RDPPIPESYNC, 0U);
    pauseClearScreen();

    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_PAUSE_MULTI_FOV, 1);
    camResetView(jfgPauseGlobalGfxSlot());
    camStandardPersp(jfgPauseGlobalGfxSlot(), jfgPauseGlobalMtxSlot());
    frontDrawObj(JFG_PAUSE_MULTI_OBJ_ID);

    fontUseFont(JFG_PAUSE_MULTI_FONT_ID);
    fontColour((s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
    fontBackground(0, 0, 0, 0);

    if (gMod019_pauseupdate_bss_25 == 0) {
        jfgPausePrintXY(center_x, JFG_PAUSE_FONT_Y_ROW0, front_text[JFG_PAUSE_TEXT_RESUME]);
        if (gMod019_pauseupdate_bss_23 == 0) {
            fontColour(0, (s8)gMod019_pauseupdate_bss_21, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        } else {
            fontColour(0, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        }
        jfgPausePrintXY(center_x, JFG_PAUSE_FONT_Y_ROW1, front_text[JFG_PAUSE_TEXT_EXIT]);
        if (gMod019_pauseupdate_bss_23 == 1) {
            fontColour(0, (s8)gMod019_pauseupdate_bss_21, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        } else {
            fontColour(0, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        }
        jfgPausePrintXY(center_x, JFG_PAUSE_FONT_Y_ROW2, front_text[JFG_PAUSE_TEXT_QUIT]);
    } else {
        jfgPausePrintXY(center_x, JFG_PAUSE_FONT_Y_ROW0, front_text[JFG_PAUSE_TEXT_QUIT]);
        fontColour(0, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        jfgPausePrintXY(center_x, JFG_PAUSE_FONT_Y_ROW1, front_text[JFG_PAUSE_TEXT_CONFIRM]);
        if (gMod019_pauseupdate_bss_23 == 0) {
            fontColour(0, (s8)gMod019_pauseupdate_bss_21, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        } else {
            fontColour(0, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        }
        jfgPausePrintXY(center_x - JFG_PAUSE_FONT_X_OFFSET, JFG_PAUSE_FONT_Y_ROW2, front_text[JFG_PAUSE_TEXT_YES]);
        if (gMod019_pauseupdate_bss_23 == 1) {
            fontColour(0, (s8)gMod019_pauseupdate_bss_21, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        } else {
            fontColour(0, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, (s8)JFG_PAUSE_ALPHA_FULL, JFG_PAUSE_ALPHA_FULL);
        }
        jfgPausePrintXY(center_x + JFG_PAUSE_FONT_X_OFFSET, JFG_PAUSE_FONT_Y_ROW2, front_text[JFG_PAUSE_TEXT_NO]);
    }

    if (gMod019_pauseupdate_bss_24 == 0) {
        if (gMod019_pauseupdate_bss_25 != 0) {
            if ((any_back != 0) || ((any_select != 0) && (gMod019_pauseupdate_bss_23 == 1))) {
                amSndPlay(JFG_PAUSE_SND_SELECT, NULL);
                gMod019_pauseupdate_bss_23 = 1;
                gMod019_pauseupdate_bss_25 = 0;
            } else if (any_select != 0) {
                amSndPlay(JFG_PAUSE_SND_SELECT, NULL);
                gMod019_pauseupdate_bss_24 = 1;
                if (racingInGame != 0U) {
                    multiFinished = JFG_PAUSE_MULTI_FINISHING;
                    if (raceGameSingleScreen != 0) {
                        pauseSetNewLevel(
                            (s32)racingReturnLevel,
                            (s32)racingCharacter,
                            (s32)racingReturnSetup,
                            JFG_PAUSE_RACE_EXIT_FLAGS
                        );
                    } else {
                        pauseSetNewLevel(
                            JFG_PAUSE_RACE_HUB_LEVEL,
                            JFG_PAUSE_RACE_HUB_CHAR,
                            0,
                            JFG_PAUSE_RACE_EXIT_FLAGS
                        );
                    }
                } else {
                    multiFinished = JFG_PAUSE_MULTI_FINISHING;
                    pauseSetNewLevel(0, 0, 0, JFG_PAUSE_COOP_EXIT_FLAGS);
                }
            } else if ((dx_pos_count != 0) || (dx_neg_count != 0)) {
                amSndPlay(JFG_PAUSE_SND_MOVE, NULL);
                gMod019_pauseupdate_bss_23 = (gMod019_pauseupdate_bss_23 + 1) & 1;
            }
        } else if ((any_back != 0) || ((any_select != 0) && (gMod019_pauseupdate_bss_23 == 0))) {
            amSndPlay(JFG_PAUSE_SND_SELECT, NULL);
            gMod019_pauseupdate_bss_24 = 1;
            pauseSetScreen(JFG_PAUSE_SCREEN_EXIT_GAME);
        } else if (any_select != 0) {
            amSndPlay(JFG_PAUSE_SND_SELECT, NULL);
            gMod019_pauseupdate_bss_25 = 1;
            gMod019_pauseupdate_bss_23 = 1;
        } else if ((dy_pos_count != 0) || (dy_neg_count != 0)) {
            amSndPlay(JFG_PAUSE_SND_MOVE, NULL);
            gMod019_pauseupdate_bss_23 = (gMod019_pauseupdate_bss_23 + 1) & 1;
        }
    }

    camSetMode(saved_cam_mode);
    camSetNo(saved_cam_no);
    camSetScissor(jfgPauseGlobalGfxSlot());
    camSetFOV(saved_fov, 1);
}

void chargeeffectfree_step_1(void) {
    OpaquePtr tex_raw = texLoadTexture(JFG_CHARGE_TEX_ID);

    gMod081_chargeeffectfree_data_3 = jfgChargeWordFromOpaque(tex_raw);
    if (tex_raw != NULL) {
        JfgChargeTexHeader *tex_hdr = tex_raw;
        s16 max_uv = (s16)(((s32)tex_hdr->width - 1) << 5);
        JfgChargeTriTemplate *tri_tmpl = jfgChargeTriTemplatePtr(&gMod081_chargeeffectfree_data_2);
        JfgChargeEffect *pool = jfgChargeEffectPool(&gMod081_chargeeffectfree_bss_1);
        s32 slot_idx;

        tri_tmpl->uv_08 = max_uv;
        tri_tmpl->uv_0E = max_uv;
        tri_tmpl->uv_14 = max_uv;
        tri_tmpl->uv_1A = max_uv;
        tri_tmpl->uv_1C = max_uv;
        tri_tmpl->uv_1E = max_uv;
        for (slot_idx = 0; slot_idx < JFG_CHARGE_POOL_COUNT; slot_idx += 1) {
            pool[slot_idx].particles = NULL;
        }
    }
}
