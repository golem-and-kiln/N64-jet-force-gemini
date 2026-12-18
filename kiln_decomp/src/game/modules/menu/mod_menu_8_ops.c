/* Multiplayer HUD radar, countdown timer, deathmatch end handler, and mode-select initializer. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b19.h"

void frontcleanupmultiinstruments_step_3(OpaquePtr player_obj_raw, s32 unused_1, s32 unused_2) {
    JfgMultiPlayerObj *player_obj = player_obj_raw;
    JfgMultiPlayerState *player_state = player_obj->state_ptr;
    const JfgMultiRadarBlip *blips;
    const u32 *radar_colors = jfgMod061RadarColors();
    Mtx44 ortho_mtx;
    s32 radar_x = 0;
    s32 radar_y = 0;
    s32 screen_x = 0;
    s32 screen_y = 0;
    s8 player_no = player_state->player_no;
    s32 player_idx;

    (void)unused_1;
    (void)unused_2;

    instGetPos(JFG_MULTI_INST_RADAR_ID, (s32)player_no, &radar_x, &radar_y);
    camCopyOrthoMatrix(&ortho_mtx);
    matrixTranslate((f32)radar_x, (f32)radar_y, 0.0f, &ortho_mtx);
    mathMtxF2L(&ortho_mtx, jfgMultiFrontMtxOpaque());

    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_DL_SPRITE, jfgMultiKseg0ToSeg0(jfgMultiGetTex198()->tile_dl));
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_MTX, jfgMultiKseg0ValToSeg0(frontmtx));
    frontmtx += 0x40;

    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_RDPPIPESYNC, 0U);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETENVCOLOR, JFG_MENU_COLOR_RADAR_BG_ENV);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETPRIMCOLOR, JFG_MENU_COLOR_RADAR_BG_PRIM);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_DL_MODE, jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_12));
    jfgMultiEmitGfxCmd(
        jfgMultiMakeVtxCmd(jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_6), 0x48U, 0x62U),
        jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_6)
    );
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_TRI_8, jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_5));

    camStandardOrtho(jfgMultiGfxCursor(), jfgMultiMtxCursor());
    texDPInit(jfgMultiGfxCursor());

    blips = jfgMod061RadarBlipsForPlayer(player_no);
    for (player_idx = 0; player_idx < (s32)numberOfPlayers; player_idx++) {
        if ((player_idx != (s32)player_state->player_no) || (blips[player_idx].visible_flag != 0U)) {
            u32 blip_color = radar_colors[blips[player_idx].color_idx] | (u32)blips[player_idx].visible_flag;

            screen_x = (s32)blips[player_idx].dx + radar_x;
            screen_y = (s32)blips[player_idx].dy + radar_y;
            instSpriteToScreenCoord(&screen_x, &screen_y);
            jfgMultiDrawRect(
                jfgMultiGfxCursor(),
                (s16)(screen_x - 1),
                (s16)(screen_y - 1),
                screen_x + 1,
                screen_y + 1,
                blip_color
            );
        }
    }

    if (radarMode == JFG_MULTI_RADAR_MODE_ROTATE) {
        jfgMultiMatrixRoll(jfgMod061GetRadarAngle(), &ortho_mtx);
        mathMtxF2L(&ortho_mtx, jfgMultiFrontMtxOpaque());

        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_MTX, jfgMultiKseg0ValToSeg0(frontmtx));
        frontmtx += 0x40;

        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_DL_MODE, jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_13));
        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETPRIMCOLOR, JFG_MENU_COLOR_RADAR_ARROW_PRIM);
        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_DL_SPRITE, jfgMultiKseg0ToSeg0(jfgMultiGetTex197()->tile_dl));
        jfgMultiEmitGfxCmd(
            jfgMultiMakeVtxCmd(jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_8), 0x20U, 0x30U),
            jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_8)
        );
        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_TRI_2, jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_7));

        camStandardOrtho(jfgMultiGfxCursor(), jfgMultiMtxCursor());
        texDPInit(jfgMultiGfxCursor());
    }

    screen_x = radar_x;
    screen_y = radar_y;
    instSpriteToScreenCoord(&screen_x, &screen_y);
    jfgMultiDrawRect(
        jfgMultiGfxCursor(),
        (s16)(screen_x - 1),
        (s16)(screen_y - 1),
        screen_x + 1,
        screen_y + 1,
        JFG_MENU_COLOR_WHITE
    );
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETPRIMCOLOR, JFG_MENU_COLOR_WHITE);
}

s32 frontcleanupmultiinstruments_step_4(s32 player_count, s32 time_limit, s32 frame_delta) {
    JfgMultiColourCycle *cycle_a = jfgMod061TimerCycleA();
    JfgMultiColourCycle *cycle_b = jfgMod061TimerCycleB();
    Mtx44 ortho_mtx;
    f32 offset_x = 0.0f;
    f32 offset_y = 0.0f;
    f32 blend;
    f32 inv_blend;
    f32 alpha_f;
    u32 col_r;
    u32 col_g;
    u32 col_b;
    u32 col_a;
    u32 vtx_cmd0;
    u32 vtx_cmd1;
    u32 tri_cmd1;
    s32 finished;
    s32 angle;
    s32 cycle_step;

    if (mainGetPauseMode() == 0) {
        currentGameTime += frame_delta;
    }
    if (currentGameTime >= time_limit) {
        currentGameTime = time_limit;
        finished = 1;
    } else {
        finished = 0;
    }

    camCopyOrthoMatrix(&ortho_mtx);
    if (player_count == JFG_MULTI_TIMER_TWO_PLAYERS) {
        if (!(viGetVideoMode() & 1) && (frontGet2PlayerSplit() == 0U)) {
            offset_x = JFG_MULTI_TIMER_SPLIT_OFF_X;
        } else {
            offset_y = JFG_MULTI_TIMER_SPLIT_OFF_Y;
        }
    }

    matrixTranslate(offset_x, offset_y, 0.0f, &ortho_mtx);
    mathMtxF2L(&ortho_mtx, jfgMultiFrontMtxOpaque());

    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_MTX, jfgMultiKseg0ValToSeg0(frontmtx));
    frontmtx += 0x40;

    angle = (s32)(((f32)(time_limit - currentGameTime) * JFG_MULTI_TIMER_ANGLE_SCALE) / (f32)time_limit);
    resetColourCycle(cycle_a);
    cycle_step = (0x3C0000 - (angle * JFG_MULTI_TIMER_CYCLE_STEPS)) / 0x10000;
    updateColourCycle(cycle_a, cycle_step);

    if ((time_limit - currentGameTime) < JFG_MULTI_TIMER_WARN_TICKS) {
        updateColourCycle(cycle_b, frame_delta);
        if (frame_delta > 0) {
            s32 step_idx = 0;
            s32 rem = frame_delta & 3;
            f32 cur_blend = jfgMod061GetTimerBlend();

            if (rem != 0) {
                do {
                    cur_blend += (1.0f - cur_blend) * gMod061_frontcleanupmultiinstrum_data_23;
                    step_idx++;
                } while (step_idx != rem);
            }
            while (step_idx != frame_delta) {
                f32 rate4 = gMod061_frontcleanupmultiinstrum_data_24;
                cur_blend += (1.0f - cur_blend) * rate4;
                cur_blend += (1.0f - cur_blend) * rate4;
                cur_blend += (1.0f - cur_blend) * rate4;
                cur_blend += (1.0f - cur_blend) * rate4;
                step_idx += 4;
            }
            jfgMod061SetTimerBlend(cur_blend);
        }
    }

    blend = jfgMod061GetTimerBlend();
    inv_blend = 1.0f - blend;
    col_r = (u32)(((f32)cycle_a->rgba[0] * inv_blend) + (blend * (f32)cycle_b->rgba[0]));
    col_g = (u32)(((f32)cycle_a->rgba[1] * inv_blend) + (blend * (f32)cycle_b->rgba[1]));
    col_b = (u32)(((f32)cycle_a->rgba[2] * inv_blend) + (blend * (f32)cycle_b->rgba[2]));

    texDPTextureX(jfgMultiGfxCursor(), jfgMultiGetTex196Opaque(), 0x205, 0);

    alpha_f = JFG_MULTI_TIMER_ALPHA_BASE + (JFG_MULTI_TIMER_ALPHA_RANGE * blend);
    col_a = (alpha_f >= 0.0f) ? (u32)alpha_f : 0xFFU;
    jfgMultiEmitGfxCmd(
        JFG_MENU_DL_CMD_SETPRIMCOLOR,
        ((col_r & 0xFFU) << 24) | ((col_g & 0xFFU) << 16) | ((col_b & 0xFFU) << 8) | (col_a & 0xFFU)
    );

    vtx_cmd0 = jfgMultiMakeVtxCmd(jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_2), 0x20U, 0x30U);
    vtx_cmd1 = jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_2);
    tri_cmd1 = jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_3);
    jfgMultiEmitGfxCmd(vtx_cmd0, vtx_cmd1);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_TRI_2, tri_cmd1);

    if (finished == 0) {
        s32 sector_count;
        s32 snapped_angle;

        camCopyOrthoMatrix(&ortho_mtx);
        matrixTranslate(offset_x + 1.0f, offset_y + 1.0f, 0.0f, &ortho_mtx);
        mathMtxF2L(&ortho_mtx, jfgMultiFrontMtxOpaque());

        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_MTX, jfgMultiKseg0ValToSeg0(frontmtx));
        frontmtx += 0x40;

        texDPTextureX(jfgMultiGfxCursor(), jfgMultiGetTex194Opaque(), 5, 0);
        jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETPRIMCOLOR, JFG_MENU_COLOR_TIMER_PIE_PRIM);
        jfgMultiEmitGfxCmd(
            jfgMultiMakeVtxCmd(jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_bss_3), 0x88U, 0xB2U),
            jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_bss_3)
        );

        sector_count = angle / JFG_MULTI_TIMER_SECTOR_ANGLE;
        snapped_angle = sector_count << JFG_MULTI_TIMER_SECTOR_SHIFT;
        if (sector_count != 0) {
            jfgMultiEmitGfxCmd(
                jfgMultiMakeTriNibbleCmd(sector_count),
                jfgMultiPtrWord(&gMod061_frontcleanupmultiinstrum_data_4)
            );
        }

        if (angle != snapped_angle) {
            f32 sin_ang = Sinf((u32)angle);
            f32 cos_ang = Cosf(angle);
            f32 sin_snap;
            f32 cos_snap;
            u32 vtx_seg0 = jfgMultiKseg0ValToSeg0(frontvtx);
            JfgMultiTimerVtx *vtx = jfgMultiAllocTimerVtx();
            u32 poly_seg0;
            JfgMultiTimerPoly *poly;

            jfgMultiEmitGfxCmd(jfgMultiMakeVtxCmd(vtx_seg0, 0x08U, 0x2212U), vtx_seg0);
            vtx->x = (s16)(s32)(JFG_MULTI_TIMER_PIE_RADIUS * sin_ang);
            vtx->y = (s16)(s32)(JFG_MULTI_TIMER_PIE_RADIUS * cos_ang);
            vtx->z = 0;
            vtx->r = 0xFFU;
            vtx->g = 0xFFU;
            vtx->b = 0xFFU;
            vtx->a = 0xFFU;

            sin_snap = Sinf((u32)snapped_angle);
            cos_snap = Cosf(snapped_angle);
            poly_seg0 = jfgMultiKseg0ValToSeg0(frontpol);
            poly = jfgMultiAllocTimerPoly();
            poly->cmd = 0x40U;
            poly->flags = 0U;
            poly->v0 = (u8)(sector_count + 1);
            poly->v1 = 0x11U;
            poly->s0 = 0x220;
            poly->t0 = 0x220;
            poly->s1 = (s16)(s32)((sin_snap * JFG_MULTI_TIMER_TEX_RADIUS) + JFG_MULTI_TIMER_TEX_CENTER);
            poly->t1 = (s16)(s32)((cos_snap * JFG_MULTI_TIMER_TEX_RADIUS) + JFG_MULTI_TIMER_TEX_CENTER);
            poly->s2 = (s16)(s32)((JFG_MULTI_TIMER_TEX_RADIUS * sin_ang) + JFG_MULTI_TIMER_TEX_CENTER);
            poly->t2 = (s16)(s32)((JFG_MULTI_TIMER_TEX_RADIUS * cos_ang) + JFG_MULTI_TIMER_TEX_CENTER);

            jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_TRI_1, poly_seg0);
        }
    }

    camCopyOrthoMatrix(&ortho_mtx);
    matrixTranslate(offset_x, offset_y, 0.0f, &ortho_mtx);
    mathMtxF2L(&ortho_mtx, jfgMultiFrontMtxOpaque());

    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_MTX, jfgMultiKseg0ValToSeg0(frontmtx));
    frontmtx += 0x40;

    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETPRIMCOLOR, JFG_MENU_COLOR_WHITE);
    texDPTextureX(jfgMultiGfxCursor(), jfgMultiGetTex195Opaque(), 0, 0);
    jfgMultiEmitGfxCmd(vtx_cmd0, vtx_cmd1);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_TRI_2, tri_cmd1);

    return finished;
}

void frontEndDeathMatch(s32 player_count, s32 player_list_addr, s32 unused_arg) {
    JfgMultiPlayerObj * const *player_objs = jfgMultiPlayerObjArray(player_list_addr);
    s32 i;

    (void)unused_arg;

    multiFinished = 1U;
    for (i = 0; i < player_count; i++) {
        if (player_objs[i] != NULL) {
            player_objs[i]->state_ptr->end_match_timer = JFG_MULTI_END_DELAY_FRAMES;
        }
    }

    amTuneSetFade(JFG_MULTI_END_TUNE_FADE_SEC, 0);
}

void frontInitMultiModeSelect(void) {
    s32 *mode_titles = jfgMod062ModeTitleWords();
    s32 *tbl_20 = jfgMod062TextTable20();
    s32 *tbl_21 = jfgMod062TextTable21();
    s32 *tbl_22 = jfgMod062TextTable22();
    s32 *tbl_23 = jfgMod062TextTable23();
    s32 *tbl_24 = jfgMod062TextTable24();
    s32 *tbl_25 = jfgMod062TextTable25();
    s32 *tbl_26 = jfgMod062TextTable26();
    s32 *tbl_27 = jfgMod062TextTable27();

    loadFrontEndList(jfgMod062ListA());
    setupFrontEndList(jfgMod062SetupList());
    loadFrontEndList(jfgMod062ListB());

    mode_titles[0] = front_text[JFG_MULTI_TEXT_5A0];
    mode_titles[1] = front_text[JFG_MULTI_TEXT_5A4];
    mode_titles[2] = front_text[JFG_MULTI_TEXT_5A8];

    tbl_20[0] = front_text[JFG_MULTI_TEXT_504];
    tbl_20[1] = front_text[JFG_MULTI_TEXT_508];
    tbl_20[2] = front_text[JFG_MULTI_TEXT_50C];

    tbl_21[0] = front_text[JFG_MULTI_TEXT_5AC];
    tbl_21[1] = front_text[JFG_MULTI_TEXT_5B0];
    tbl_21[2] = front_text[JFG_MULTI_TEXT_5B4];
    tbl_21[3] = front_text[JFG_MULTI_TEXT_6FC];
    tbl_21[4] = front_text[JFG_MULTI_TEXT_5B8];
    tbl_21[5] = front_text[JFG_MULTI_TEXT_5BC];
    tbl_21[6] = front_text[JFG_MULTI_TEXT_6F8];
    tbl_21[7] = front_text[JFG_MULTI_TEXT_6F4];

    tbl_22[0] = front_text[JFG_MULTI_TEXT_518];
    tbl_22[1] = front_text[JFG_MULTI_TEXT_51C];
    tbl_22[2] = front_text[JFG_MULTI_TEXT_520];

    tbl_23[0] = front_text[JFG_MULTI_TEXT_544];
    tbl_23[1] = front_text[JFG_MULTI_TEXT_548];

    tbl_24[0] = front_text[JFG_MULTI_TEXT_54C];
    tbl_24[1] = front_text[JFG_MULTI_TEXT_550];
    tbl_24[2] = front_text[JFG_MULTI_TEXT_82C];
    tbl_24[3] = front_text[JFG_MULTI_TEXT_830];

    tbl_25[0] = front_text[JFG_MULTI_TEXT_554];
    tbl_25[1] = front_text[JFG_MULTI_TEXT_504];

    tbl_26[0] = front_text[JFG_MULTI_TEXT_280];
    tbl_26[1] = front_text[JFG_MULTI_TEXT_5AC];

    tbl_27[0] = front_text[JFG_MULTI_TEXT_544];
    tbl_27[1] = front_text[JFG_MULTI_TEXT_598];
    tbl_27[2] = front_text[JFG_MULTI_TEXT_59C];

    gMod062_frontcleanupmultimodesel_bss_3 = 0;
    gMod062_frontcleanupmultimodesel_bss_4 = -1;
    gMod062_frontcleanupmultimodesel_bss_1 = JFG_MULTI_MODE_INIT_HALF_W;
    jfgMod062SetPanelY(JFG_MULTI_MODE_INIT_HALF_H);
    gMod062_frontcleanupmultimodesel_bss_18 = 0;
    amTunePlay(JFG_MULTI_MODE_TUNE_ID);
    gMod062_frontcleanupmultimodesel_bss_6 = 0;
}
