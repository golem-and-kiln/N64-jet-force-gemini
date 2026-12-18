/* Jet Force Gemini frontend keyboard tilt stub, Rareware intro sequence, and character select screen. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b14.h"

static void rarepageEmitPrimAlpha(s32 alpha) {
    jfgMenuEmitGfxCmd(JFG_MENU_DL_SETPRIMCOLOR, jfgMenuPackPrimGrayAlpha(alpha));
}

static void rarepageEmitTexRect(
    const JfgRareTexHeader *tex,
    u32 rect_w0,
    u32 rect_w1,
    u32 half1_w1
) {
    u32 pal = (u32)tex->pal_count;
    u32 vtx_cmd = JFG_MENU_DL_LOAD_VTX | ((pal & 0xFFU) << 16) | ((pal * 8U) & 0xFFFFU);

    jfgMenuEmitGfxCmd(vtx_cmd, tex->data_addr + JFG_MENU_KSEG0_WRAP_BASE);
    jfgMenuEmitGfxCmd(rect_w0, rect_w1);
    jfgMenuEmitGfxCmd(JFG_MENU_DL_RDPHALF_1, half1_w1);
    jfgMenuEmitGfxCmd(JFG_MENU_DL_RDPHALF_2, JFG_RAREPAGE_RDPHALF2_DEFAULT);
}

static void rarepageFadeInOut(s32 *alpha_io, s32 delta, s32 next_state, s32 next_hold) {
    s32 hold_timer = gMod057_frontcleanuprarepage_data_14;
    s32 step = delta * 8;

    if (hold_timer <= 0) {
        s32 next_alpha = *alpha_io - step;

        *alpha_io = next_alpha;
        if (next_alpha <= 0) {
            *alpha_io = 0;
            gMod057_frontcleanuprarepage_data_14 = next_hold;
            gMod057_frontcleanuprarepage_data_7 = next_state;
        }
    } else if (*alpha_io < 0xFF) {
        s32 next_alpha = *alpha_io + step;

        if (next_alpha >= 0x100) {
            next_alpha = 0xFF;
        }
        *alpha_io = next_alpha;
    } else {
        gMod057_frontcleanuprarepage_data_14 = hold_timer - delta;
    }
}

s32 frontKeyboardGetTiltList(void) {
    return jfgMod042TiltListAddr();
}

void frontkeyboardgettiltlist_step_1(s8 player_idx) {
    (void)player_idx;
}

void frontInitRarepage(void) {
    gMod057_frontcleanuprarepage_data_1 = jfgMenuS32PtrToWord(screenLoad(0));
    gMod057_frontcleanuprarepage_data_2 = jfgMenuS32PtrToWord(screenLoad(1));
    gMod057_frontcleanuprarepage_data_3 = texLoadTexture(JFG_RAREPAGE_TEX_DOLBY);
    gMod057_frontcleanuprarepage_data_4 = texLoadTexture(JFG_RAREPAGE_TEX_PAK_LOGO);
    gMod057_frontcleanuprarepage_data_5 = texLoadTexture(JFG_RAREPAGE_TEX_PAK_TEXT);
    gMod057_frontcleanuprarepage_data_6 = fmvStart(0, 0x7C, 0x41, 0, 0);
    gMod057_frontcleanuprarepage_data_7 = JFG_RAREPAGE_STATE_SCREEN0_IN;
    gMod057_frontcleanuprarepage_data_8 = 0;
    gMod057_frontcleanuprarepage_data_9 = 0;
    gMod057_frontcleanuprarepage_data_10 = 0;
    gMod057_frontcleanuprarepage_data_11 = 0;
    gMod057_frontcleanuprarepage_data_12 = 0;
    gMod057_frontcleanuprarepage_data_13 = 0;
}

void frontRarepage(s32 delta) {
    BytePtr *gfx_cursor = jfgMenuGfxCursor();
    JfgFmvState *fmv = gMod057_frontcleanuprarepage_data_6;

    switch (gMod057_frontcleanuprarepage_data_7) {
        case JFG_RAREPAGE_STATE_SCREEN0_IN: {
            s32 next_alpha = gMod057_frontcleanuprarepage_data_8 + (delta * 4);

            gMod057_frontcleanuprarepage_data_8 = next_alpha;
            if (next_alpha >= 0xFF) {
                amTunePlay(JFG_RAREPAGE_TUNE_INTRO);
                amTuneSetVolume(JFG_RAREPAGE_TUNE_VOL);
                gMod057_frontcleanuprarepage_data_8 = 0xFF;
                gMod057_frontcleanuprarepage_data_7 = JFG_RAREPAGE_STATE_COPYRIGHT_IN;
            }
            break;
        }
        case JFG_RAREPAGE_STATE_COPYRIGHT_IN: {
            s32 next_alpha = gMod057_frontcleanuprarepage_data_9 + (delta * 4);

            gMod057_frontcleanuprarepage_data_9 = next_alpha;
            if (next_alpha >= 0xFF) {
                gMod057_frontcleanuprarepage_data_9 = 0xFF;
                gMod057_frontcleanuprarepage_data_14 = JFG_RAREPAGE_HOLD_SHORT;
                gMod057_frontcleanuprarepage_data_7 = JFG_RAREPAGE_STATE_DOLBY_LOGO;
            }
            break;
        }
        case JFG_RAREPAGE_STATE_DOLBY_LOGO:
            rarepageFadeInOut(
                &gMod057_frontcleanuprarepage_data_10,
                delta,
                JFG_RAREPAGE_STATE_PAK_LOGO,
                JFG_RAREPAGE_HOLD_SHORT
            );
            break;
        case JFG_RAREPAGE_STATE_PAK_LOGO: {
            s32 hold_timer = gMod057_frontcleanuprarepage_data_14;

            if (hold_timer <= 0) {
                s32 step = delta * 8;
                s32 pak_alpha = gMod057_frontcleanuprarepage_data_11 - step;

                gMod057_frontcleanuprarepage_data_8 -= step;
                gMod057_frontcleanuprarepage_data_9 -= step;
                gMod057_frontcleanuprarepage_data_11 = pak_alpha;
                if (pak_alpha <= 0) {
                    gMod057_frontcleanuprarepage_data_8 = 0;
                    gMod057_frontcleanuprarepage_data_9 = 0;
                    gMod057_frontcleanuprarepage_data_11 = 0;
                    gMod057_frontcleanuprarepage_data_14 = JFG_RAREPAGE_HOLD_MEDIUM;
                    gMod057_frontcleanuprarepage_data_7 = JFG_RAREPAGE_STATE_SCREEN1_LOGO;
                }
            } else if (gMod057_frontcleanuprarepage_data_11 < 0xFF) {
                s32 next_alpha = gMod057_frontcleanuprarepage_data_11 + (delta * 8);

                if (next_alpha >= 0x100) {
                    next_alpha = 0xFF;
                }
                gMod057_frontcleanuprarepage_data_11 = next_alpha;
            } else {
                gMod057_frontcleanuprarepage_data_14 = hold_timer - delta;
            }
            break;
        }
        case JFG_RAREPAGE_STATE_SCREEN1_LOGO:
            rarepageFadeInOut(
                &gMod057_frontcleanuprarepage_data_12,
                delta,
                JFG_RAREPAGE_STATE_RARE_FMV,
                gMod057_frontcleanuprarepage_data_14
            );
            break;
        case JFG_RAREPAGE_STATE_RARE_FMV: {
            s32 frame;

            fmvUpdate(fmv, delta);
            frame = fmv->progress;
            if (frame < JFG_RAREPAGE_FMV_FADE_IN_END) {
                gMod057_frontcleanuprarepage_data_13 = frame >> 1;
            } else if (frame >= JFG_RAREPAGE_FMV_FADE_OUT_START) {
                gMod057_frontcleanuprarepage_data_13 = (JFG_RAREPAGE_FMV_END_FRAME - frame) >> 1;
            } else {
                gMod057_frontcleanuprarepage_data_13 = 0xFF;
            }

            if (fmv->progress >= JFG_RAREPAGE_FMV_END_FRAME) {
                gMod057_frontcleanuprarepage_data_13 = 0;
                gMod057_frontcleanuprarepage_data_7 = JFG_RAREPAGE_STATE_EXIT_HOLD;
                gMod057_frontcleanuprarepage_data_14 = JFG_RAREPAGE_HOLD_EXIT;
            }
            break;
        }
        case JFG_RAREPAGE_STATE_EXIT_HOLD: {
            s32 next_hold = gMod057_frontcleanuprarepage_data_14 - delta;

            gMod057_frontcleanuprarepage_data_14 = next_hold;
            if (next_hold <= 0) {
                gMod057_frontcleanuprarepage_data_7 = JFG_RAREPAGE_STATE_IDLE;
                mainTitlePageInit();
            }
            break;
        }
        default:
            break;
    }

    if (gMod057_frontcleanuprarepage_data_8 != 0) {
        rarepageEmitPrimAlpha(gMod057_frontcleanuprarepage_data_8);
        screenDraw(gfx_cursor, gMod057_frontcleanuprarepage_data_1, 0);
    }

    if (gMod057_frontcleanuprarepage_data_10 != 0) {
        const JfgRareTexHeader *dolby_tex = gMod057_frontcleanuprarepage_data_3;

        rarepageEmitPrimAlpha(gMod057_frontcleanuprarepage_data_10);
        jfgMenuEmitGfxCmd(JFG_MENU_DL_CALL_DL, jfgMenuDataAddr(jfgMod057RareDlPtr()));
        rarepageEmitTexRect(
            dolby_tex,
            JFG_RAREPAGE_DOLBY_RECT_W0,
            JFG_RAREPAGE_DOLBY_RECT_W1,
            JFG_RAREPAGE_RDPHALF1_DOLBY
        );
        texDPInit(gfx_cursor);
    }

    if (gMod057_frontcleanuprarepage_data_11 != 0) {
        const JfgRareTexHeader *pak_logo_tex = gMod057_frontcleanuprarepage_data_4;
        const JfgRareTexHeader *pak_text_tex = gMod057_frontcleanuprarepage_data_5;

        rarepageEmitPrimAlpha(gMod057_frontcleanuprarepage_data_11);
        jfgMenuEmitGfxCmd(JFG_MENU_DL_CALL_DL, jfgMenuDataAddr(jfgMod057RareDlPtr()));
        rarepageEmitTexRect(
            pak_logo_tex,
            JFG_RAREPAGE_PAK_RECT0_W0,
            JFG_RAREPAGE_PAK_RECT0_W1,
            JFG_RAREPAGE_RDPHALF1_PAK
        );
        rarepageEmitTexRect(
            pak_text_tex,
            JFG_RAREPAGE_PAK_RECT1_W0,
            JFG_RAREPAGE_PAK_RECT1_W1,
            JFG_RAREPAGE_RDPHALF1_PAK
        );
        texDPInit(gfx_cursor);
    }

    if (gMod057_frontcleanuprarepage_data_9 != 0) {
        fontUseFont(JFG_RAREPAGE_FONT_ID);
        fontBackground(0, 0, 0, 0);
        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, gMod057_frontcleanuprarepage_data_9);
        jfgMenuPrintXYStr(
            gfx_cursor,
            JFG_RAREPAGE_TEXT_X,
            JFG_RAREPAGE_COPYRIGHT_Y,
            jfgMod057CopyrightStr(),
            JFG_RAREPAGE_TEXT_ALIGN
        );
    }

    if (gMod057_frontcleanuprarepage_data_12 != 0) {
        rarepageEmitPrimAlpha(gMod057_frontcleanuprarepage_data_12);
        screenDraw(gfx_cursor, gMod057_frontcleanuprarepage_data_2, 0);
    }

    if (gMod057_frontcleanuprarepage_data_13 != 0) {
        fmv->alpha = (u8)gMod057_frontcleanuprarepage_data_13;
        fmvDraw(fmv, gfx_cursor, 1.0f);
        fontUseFont(JFG_RAREPAGE_FONT_ID);
        fontBackground(0, 0, 0, 0);
        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, gMod057_frontcleanuprarepage_data_13);
        jfgMenuPrintXYStr(
            gfx_cursor,
            JFG_RAREPAGE_TEXT_X,
            JFG_RAREPAGE_RARE_TEXT_Y,
            jfgMod057RareTextStr(),
            JFG_RAREPAGE_TEXT_ALIGN
        );
    }
}

void frontCleanupRarepage(void) {
    fmvStop(jfgMenuOpaqueToBytePtr(gMod057_frontcleanuprarepage_data_6));
    texFreeTexture(gMod057_frontcleanuprarepage_data_5);
    texFreeTexture(gMod057_frontcleanuprarepage_data_4);
    texFreeTexture(gMod057_frontcleanuprarepage_data_3);
    /* TODO: binary passes screen_1 and screen_0 in $a0; game_api.h types mmFree(void). */
    mmFree();
    mmFree();
    frontSetScreenMode((s32)frontRecallScreenMode());
}

void frontInitCharSelect(void) {
    s16 *obj_desc = jfgMod058TeleporterObjDesc();
    OpaquePtr obj_left_raw;
    OpaquePtr obj_right_raw;
    JfgObject *obj_left;
    JfgObject *obj_right;
    JfgMenuFrontObj *fe_obj;

    modelSetModelFlags(0);
    loadFrontEndList(jfgMod058FeLoadList());
    modelSetModelFlags(8);
    setupFrontEndList(jfgMod058FeSetupList());

    gMod058_frontcleanupcharselect_bss_3 = NULL;
    gMod058_frontcleanupcharselect_bss_6 = 1U;
    gMod058_frontcleanupcharselect_bss_1 = NULL;
    gMod058_frontcleanupcharselect_bss_2 = NULL;
    gMod058_frontcleanupcharselect_bss_12 = JFG_CHARSEL_INIT_EXIT_TIMER;
    jfgMod058SetIntroTimer(JFG_CHARSEL_INTRO_DELAY);
    gMod058_frontcleanupcharselect_bss_7 = 0U;
    gMod058_frontcleanupcharselect_bss_8 = 0;

    obj_left_raw = objSetupObject(obj_desc, 1);
    jfgMod058SetCharObj(0, obj_left_raw);
    obj_left = obj_left_raw;
    obj_right_raw = objSetupObject(obj_desc, 1);
    jfgMod058SetCharObj(1, obj_right_raw);
    obj_right = obj_right_raw;
    obj_left->flags_06 = (s16)(obj_left->flags_06 | JFG_CHARSEL_OBJ_FLAG_HIDDEN);
    obj_right->flags_06 = (s16)(obj_right->flags_06 | JFG_CHARSEL_OBJ_FLAG_HIDDEN);

    fe_obj = jfgMenuFrontendObj((s32)gMainExtData_247);
    fe_obj->anim_frame = 1.0f;

    if ((viGetVideoMode() & 1) != 0) {
        gMainExtData_248 += 20.0f;
    }

    gMod058_frontcleanupcharselect_bss_13 = 0;
}

static void charSelectLaunchSelected(const JfgCharSelectCamState *cam_state) {
    const s8 *char_map = jfgMod058CharIdMap();
    s32 char_id = (s32)char_map[(s32)cam_state->char_slot_51];
    JfgCharGameState *game_state = mainGetGame();
    JfgCharSaveSlot *char_save = &game_state->char_slots[char_id];
    s32 region;
    s32 sublevel;
    s32 spawn_entry;

    mainSetMode(0);
    if (levelGetRegionNo((s32)((u32)char_save->level_74 >> 5)) != 0U) {
        char_save->spawn_entry_05 = (u8)(char_save->spawn_entry_05 & 0xFFE0U);
    }

    region = (s32)((u32)char_save->level_74 >> 5);
    sublevel = (s32)(char_save->level_74 & 0x1FU);
    spawn_entry = (s32)(char_save->spawn_entry_05 & 0x1FU);
    mainValidateRestart(&region, &sublevel, &spawn_entry);

    char_save->level_74 = (u16)(((u32)region << 5) | (char_save->level_74 & 0x1FU));
    char_save->level_74 = (u16)((char_save->level_74 & 0xFFE0U) | ((u32)sublevel & 0x1FU));
    char_save->spawn_entry_05 = (u8)((char_save->spawn_entry_05 & 0xFFE0U) | ((u32)spawn_entry & 0x1FU));

    mainChangeLevel(
        (s32)((u32)char_save->level_74 >> 5),
        char_id,
        (s32)(char_save->level_74 & 0x1FU),
        0x10,
        1,
        0
    );
}

static void charSelectUpdateTeleporterPad(JfgCharSelectCamState *cam_state) {
    JfgCharTrackTri *teleporter_tri = gMod058_frontcleanupcharselect_bss_3;

    if (teleporter_tri == NULL) {
        OpaquePtr track_raw = trackGetTrack();
        JfgCharTrackData *track = track_raw;
        s32 b;

        for (b = 0; b < (s32)track->block_count; b++) {
            JfgCharTrackBlock *block = &track->blocks[b];
            s32 g;

            for (g = 0; g < (s32)block->group_count; g++) {
                JfgCharTrackGroup *group = &block->groups[g];

                if (group->tex_id == JFG_CHARSEL_TELEPORTER_TEX_ID) {
                    gMod058_frontcleanupcharselect_bss_3 = &block->tris[group->tri_start];
                }
            }
        }
        return;
    }

    if (((teleporter_tri->tex_frame_04 >> 5) % 32) >= 2) {
        gMod058_frontcleanupcharselect_bss_6 = 1U;
    } else if (gMod058_frontcleanupcharselect_bss_6 != 0U) {
        if ((cam_state != NULL) &&
            (((cam_state->flags_00 & JFG_CHARSEL_CAM_FLAG_ACTIVE) == 0) ||
             (cam_state->char_slot_51 == 0))) {
            amSndPlay(JFG_CHARSEL_SFX_TELEPORT_ARM, NULL);
        }
        gMod058_frontcleanupcharselect_bss_6 = 0U;
    }
}

void frontCharSelect(s32 delta) {
    JfgObject *cam_obj = gMod058_frontcleanupcharselect_bss_1;
    JfgCharSelectCamState *cam_state;

    if (cam_obj == NULL) {
        cam_obj = menuCamGetObjPtr();
        gMod058_frontcleanupcharselect_bss_1 = cam_obj;
    }

    if (cam_obj == NULL) {
        return;
    }

    cam_state = cam_obj->state_ptr;
    gMod058_frontcleanupcharselect_bss_2 = cam_state;
    if (cam_state == NULL) {
        return;
    }

    if (gMod058_frontcleanupcharselect_bss_13 < JFG_CHARSEL_BACK_LOCKOUT) {
        gMod058_frontcleanupcharselect_bss_13 += delta;
    }

    if ((mainGetGameFlag(1) == 0) || (mainGetGameFlag(0x5B) != 0)) {
        animseqStopPath(0);
    }
    if ((mainGetGameFlag(0) == 0) || (mainGetGameFlag(0x5A) != 0)) {
        animseqStopPath(1);
    }
    if ((mainGetGameFlag(2) == 0) || (mainGetGameFlag(0x5C) != 0)) {
        animseqStopPath(2);
    }

    frontCharBadge(0, 0, delta);

    if (((gMod058_frontcleanupcharselect_bss_8 & JFG_CHARSEL_CAM_FLAG_ACTIVE) == 0) &&
        ((joyGetPressed(0) & JFG_CHARSEL_BTN_BACK) != 0U) &&
        (charselquitmode != 0) &&
        (gMod058_frontcleanupcharselect_bss_13 >= JFG_CHARSEL_BACK_LOCKOUT)) {
        amTuneSetFade(0.75f, 0);
        mainTitlePageInit();
    }

    if ((cam_state->flags_00 & JFG_CHARSEL_CAM_FLAG_CONFIRMED) != 0) {
        s16 intro_timer = jfgMod058GetIntroTimer();

        if (((joyGetPressed(0) & JFG_CHARSEL_BTN_SKIP) != 0U) &&
            (intro_timer != JFG_CHARSEL_INTRO_DELAY)) {
            intro_timer = 0;
        } else {
            intro_timer = (s16)(intro_timer - delta);
        }
        jfgMod058SetIntroTimer(intro_timer);

        if (intro_timer <= 0) {
            if (gMod058_frontcleanupcharselect_bss_7 == 0U) {
                setupClearScreen(jfgMod058ClearScreenDesc());
                gMod058_frontcleanupcharselect_bss_7 = 1U;
                jfgMod058SetFadeTimer(JFG_CHARSEL_FADE_DELAY);
                amTuneSetFade(gMod058_frontcleanupcharselect_data_8, 0);
            } else {
                s16 fade_timer = (s16)(jfgMod058GetFadeTimer() - delta);

                jfgMod058SetFadeTimer(fade_timer);
                if (fade_timer <= 0) {
                    charSelectLaunchSelected(cam_state);
                }
            }
        }
    }

    charSelectUpdateTeleporterPad(cam_state);

    cam_state = gMod058_frontcleanupcharselect_bss_2;
    gMod058_frontcleanupcharselect_bss_8 = cam_state->flags_00;
}
