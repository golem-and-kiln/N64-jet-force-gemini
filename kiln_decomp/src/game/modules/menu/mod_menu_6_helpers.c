/* Jet Force Gemini options slider bar and multiplayer post-match scoreboard screens. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b11.h"

s32 frontcleanupoptionspage_step_1(s32 slider_val, s32 unused_y, s32 screen_y) {
    s32 coord_x = JFG_OPT_SLIDER_BASE_X;
    s32 coord_y = screen_y;
    f32 slider_f;
    s32 bar_width;
    s32 ticks_left;

    (void)unused_y;

    if (frontJoyDxRepeat < 0) {
        slider_val -= JFG_OPT_SLIDER_STEP;
        if (slider_val < 0) {
            slider_val = 0;
        }
    }
    if (frontJoyDxRepeat > 0) {
        slider_val += JFG_OPT_SLIDER_STEP;
        if (slider_val >= (JFG_OPT_SLIDER_MAX + 1)) {
            slider_val = JFG_OPT_SLIDER_MAX;
        }
    }

    instScreenToSpriteCoord(&coord_x, &coord_y);
    gMainExtData_259 = (f32)(coord_y - JFG_OPT_SLIDER_Y_OFFSET);

    camStandardOrtho(jfgB11GfxCursor(), jfgB11MtxCursor());
    frontDrawObj(JFG_OPT_SLIDER_OBJ_ID);

    slider_f = (f32)slider_val;
    bar_width = (s32)((slider_f * JFG_OPT_SLIDER_FULL_WIDTH) * JFG_OPT_SLIDER_INV_MAX);

    texDPTextureX(jfgB11GfxCursor(), NULL, 0, 0);
    jfgB11EmitGfxCmd(JFG_OPT_DL_CALL_CMD, jfgB11DataWordAddr(&gMod037_frontcleanupoptionspage_data_2));

    coord_x -= JFG_OPT_SLIDER_X_OFFSET;
    coord_y -= JFG_OPT_SLIDER_SPRITE_Y_OFF;
    instSpriteToScreenCoord(&coord_x, &coord_y);

    if (bar_width > 0) {
        s32 step_x;
        JfgB11ColourCycle cycle;

        for (step_x = 0; step_x < bar_width; step_x += JFG_OPT_SLIDER_BAR_STEP_PX) {
            u32 rgba;
            u32 rect_w0;
            u32 rect_w1;

            initColourCycle(&cycle, JFG_OPT_COLOUR_CYCLE_ID);
            updateColourCycle(
                &cycle,
                (objTvTimes(JFG_OPT_COLOUR_CYCLE_PERIOD) * step_x) / JFG_OPT_COLOUR_CYCLE_SCALE
            );

            rgba = ((u32)cycle.rgba[0] << 24) |
                   ((u32)cycle.rgba[1] << 16) |
                   ((u32)cycle.rgba[2] << 8) |
                   0xFFU;
            jfgB11EmitGfxCmd(JFG_OPT_DL_SETPRIMCOLOR, rgba);

            rect_w0 = JFG_OPT_DL_FILLRECT_OP |
                      (((u32)(coord_x + 1) & 0x3FFU) << 14) |
                      (((u32)(coord_y - 3) & 0x3FFU) << 2);
            rect_w1 = (((u32)coord_x & 0x3FFU) << 14) |
                      (((u32)(coord_y - 8) & 0x3FFU) << 2);
            jfgB11EmitGfxCmd(rect_w0, rect_w1);

            coord_x += JFG_OPT_SLIDER_BAR_STEP_PX;
        }
    }

    coord_x = JFG_OPT_SLIDER_TICK_START_X;
    coord_y += JFG_OPT_SLIDER_TICK_Y_OFF;
    ticks_left = (s32)((slider_f * JFG_OPT_SLIDER_TICK_WIDTH) * JFG_OPT_SLIDER_INV_MAX);

    if (ticks_left > 0) {
        const u32 *bar_colors = jfgMod037BarColors();
        s32 seg_idx;

        for (seg_idx = 0; (seg_idx < JFG_OPT_SLIDER_TICK_SEGMENTS) && (ticks_left > 0); seg_idx++) {
            s32 tick_top = (ticks_left >= (JFG_OPT_SLIDER_TICK_SLICE + 1))
                               ? (coord_y - JFG_OPT_SLIDER_TICK_SLICE)
                               : (coord_y - ticks_left);
            u32 rect_w0 = JFG_OPT_DL_FILLRECT_OP |
                          (((u32)(coord_x + 2) & 0x3FFU) << 14) |
                          (((u32)coord_y & 0x3FFU) << 2);
            u32 rect_w1 = (((u32)(coord_x + 1) & 0x3FFU) << 14) |
                          (((u32)tick_top & 0x3FFU) << 2);

            jfgB11EmitGfxCmd(JFG_OPT_DL_SETPRIMCOLOR, bar_colors[seg_idx]);
            jfgB11EmitGfxCmd(rect_w0, rect_w1);

            ticks_left -= JFG_OPT_SLIDER_TICK_SLICE;
            coord_x += JFG_OPT_SLIDER_TICK_STEP_PX;
        }
    }

    return slider_val;
}

void frontInitMultiStats(void) {
    s16 *page_titles = jfgMod040PageTitles();
    Wave6bModsMenuJfgMultiStatsPlayer **ordered = jfgMod040OrderedPlayers();
    const s8 *rank_points = jfgMod040RankPoints();
    s32 player_count;
    s32 i;

    loadFrontEndList(jfgMod040ListC());
    setupFrontEndList(jfgMod040ListB());
    loadFrontEndList(jfgMod040ListA());

    page_titles[0] = -1;
    page_titles[5] = -1;
    jfgMod040SetCurPage(JFG_MSTATS_PAGE_MAIN);
    jfgMod040SetNextPage(0);
    jfgMod040SetPanelInX(JFG_MSTATS_PANEL_SLIDE_LEFT);
    gMod040_frontmultistatsbargettil_bss_2 = JFG_MSTATS_PANEL_SLIDE_RIGHT;
    gMod040_frontmultistatsbargettil_bss_7 = JFG_MSTATS_INTRO_DELAY_INIT;

    switch ((s32)frontGetMode()) {
    case JFG_SW_18:
    case JFG_SW_19:
        sortByKills();
        break;
    case JFG_SW_20:
    case JFG_SW_21:
    case JFG_SW_22:
        sortPlayers(4);
        break;
    default:
        break;
    }

    player_count = (s32)numberOfPlayers;
    for (i = 0; i < player_count; i++) {
        Wave6bModsMenuJfgMultiStatsPlayer *player = ordered[i];
        s32 rank_idx = ((s32)player->rank - 1) & 3;
        s32 new_points = (s32)rank_points[rank_idx] + (s32)player->total_points;

        if (new_points > JFG_MSTATS_SCORE_CAP) {
            new_points = JFG_MSTATS_SCORE_CAP;
        }
        player->total_points = (u16)new_points;
        player->place_counts[rank_idx] = (u16)(player->place_counts[rank_idx] + 1U);
    }

    objAnimSetMove(gMainExtData_212, 0, 1.0f);
    runInOneFrame = 1;
}

static void multiStatsUpdateCubeMesh(JfgMultiStatsObj *cube_obj, s32 delta) {
    JfgMultiStatsSubState *sub = cube_obj->state_6C[0];
    JfgMultiStatsMesh *mesh = sub->mesh;
    s16 *uv_out = sub->uv_out_ptrs[sub->slot_idx];
    JfgMultiStatsAnimSlot *slots = sub->anim_slots;
    s32 slot_count = (s32)mesh->slot_count;
    s8 active_face = jfgMod040GetActiveFace();
    s32 i;

    sub->frame_delta = (s8)delta;

    for (i = 0; i < slot_count; i++) {
        u32 slot_tag = slots[i].tag_04 & 0xFFU;
        const JfgMultiStatsMeshPart *part = mesh->parts[slot_tag].part;

        if (slot_tag == JFG_MSTATS_CUBE_FACE_SLOT_TAG) {
            slots[i].frame_a = (s16)((s32)active_face << 8);
        }

        *uv_out++ = (s16)(((s32)slots[i].frame_a >> 8) * (s32)part->uv_scale);
        if (slots[i].frame_b >= 0) {
            *uv_out++ = (s16)(((s32)slots[i].frame_b >> 8) * (s32)part->uv_scale);
        }
    }
}

void frontMultiStats(s32 delta) {
    s32 should_exit = 0;
    s32 prev_tilt;
    s32 next_tilt;
    JfgMultiStatsTilt *tilt;
    JfgMultiStatsObj *cube_obj;

    camStandardOrtho(jfgB11GfxCursor(), jfgB11MtxCursor());
    pauseClearScreen();
    texDPInit(jfgB11GfxCursor());

    gMod040_frontmultistatsbargettil_bss_15 = (s32)frontGetMode();

    if (gMod040_frontmultistatsbargettil_bss_7 >= 0) {
        gMod040_frontmultistatsbargettil_bss_7 = (s16)(gMod040_frontmultistatsbargettil_bss_7 - delta);
        if (gMod040_frontmultistatsbargettil_bss_7 < 0) {
            amSndPlay(JFG_MSTATS_SFX_PAGE, NULL);
        }
    } else {
        s8 prev_page = jfgMod040GetCurPage();
        s8 prev_next_page = jfgMod040GetNextPage();
        s8 cur_next_page;

        switch ((s32)prev_page) {
        case JFG_SW_1:
            switch (gMod040_frontmultistatsbargettil_bss_15) {
            case JFG_SW_18:
            case JFG_SW_19:
                gMod040_frontmultistatsbargettil_bss_12 = 0;
                sortByKills();
                frontmultistatsbargettiltlist_step_1(delta);
                break;
            case JFG_SW_20:
                gMod040_frontmultistatsbargettil_bss_12 = 0;
                sortPlayers(4);
                frontmultistatsbargettiltlist_step_3(delta, NULL);
                break;
            case JFG_SW_21:
                gMod040_frontmultistatsbargettil_bss_12 = 1;
                sortPlayers(4);
                frontmultistatsbargettiltlist_step_3(delta, NULL);
                break;
            case JFG_SW_22:
                gMod040_frontmultistatsbargettil_bss_12 = 2;
                sortPlayers(4);
                frontmultistatsbargettiltlist_step_1(delta);
                break;
            default:
                break;
            }
            break;

        case JFG_SW_2:
            gMod040_frontmultistatsbargettil_bss_12 = 0;
            frontmultistatsbargettiltlist_step_2(delta, &gMod040_frontmultistatsbargettil_bss_15);
            break;

        case JFG_SW_3:
            gMod040_frontmultistatsbargettil_bss_12 = 4;
            frontmultistatsbargettiltlist_step_4(delta, &gMod040_frontmultistatsbargettil_bss_15);
            break;

        case JFG_SW_4:
            gMod040_frontmultistatsbargettil_bss_12 = 6;
            sortPlayers(3);
            frontmultistatsbargettiltlist_step_5(delta);
            if (jfgMod040GetCurPage() >= JFG_MSTATS_PAGE_EXIT) {
                should_exit = 1;
            }
            break;

        default:
            break;
        }

        cur_next_page = jfgMod040GetNextPage();
        if ((cur_next_page != 0) && (prev_next_page != cur_next_page)) {
            amSndPlay(JFG_MSTATS_SFX_PAGE, NULL);
        }

        if (prev_page != jfgMod040GetCurPage()) {
            amSndPlay(JFG_MSTATS_SFX_PAGE, NULL);
            jfgMod040SetBarTickTimer(JFG_MSTATS_BAR_TICK_FRAMES);
            gMod040_frontmultistatsbargettil_bss_10 = JFG_MSTATS_TILT_TARGET;
            if (gMod040_frontmultistatsbargettil_bss_9 >= JFG_MSTATS_TILT_FLIP_THRESHOLD) {
                gMod040_frontmultistatsbargettil_bss_9 -= JFG_MSTATS_TILT_TARGET;
            }
        }
    }

    prev_tilt = gMod040_frontmultistatsbargettil_bss_9;
    next_tilt = prev_tilt + ((gMod040_frontmultistatsbargettil_bss_10 - prev_tilt) >> 3);
    gMod040_frontmultistatsbargettil_bss_9 = next_tilt;

    if ((next_tilt >= JFG_MSTATS_TILT_FLIP_THRESHOLD) && (prev_tilt < JFG_MSTATS_TILT_FLIP_THRESHOLD)) {
        jfgMod040SetActiveFace(gMod040_frontmultistatsbargettil_bss_12);
    }

    camSetNo(0);
    camSetView(jfgB11GfxCursor(), NULL);
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MSTATS_CAM_FOV, 1);
    camStandardPersp(jfgB11GfxCursor(), jfgB11MtxCursor());

    tilt = jfgMod040TiltList();
    tilt->flags = JFG_MSTATS_TILT_FLAGS;
    tilt->scale = JFG_MSTATS_TILT_SCALE;
    tilt->angle = (s16)gMod040_frontmultistatsbargettil_bss_9;

    cube_obj = jfgMod040CubeObj();
    objAnimDframe(cube_obj, JFG_MSTATS_CUBE_ANIM_STEP, (f32)delta);
    multiStatsUpdateCubeMesh(cube_obj, delta);

    frontDrawObj(JFG_MSTATS_OBJ_CUBE);
    frontDrawObj(JFG_MSTATS_OBJ_BG_GRID);
    camSetFOV(JFG_MSTATS_CAM_FOV, 1);

    if (gMod040_frontmultistatsbargettil_bss_7 < 0) {
        s32 fade_step = delta * JFG_MSTATS_FADE_SPEED;
        s16 *page_titles = jfgMod040PageTitles();
        u8 *title_alphas = jfgMod040PageTitleAlphas();
        s32 cur_page = (s32)jfgMod040GetCurPage();
        s32 i;

        for (i = 0; i < JFG_MSTATS_TITLE_COUNT; i++) {
            s32 alpha = (s32)title_alphas[i];

            if (i == cur_page) {
                alpha = (alpha < (JFG_MSTATS_ALPHA_MAX - fade_step))
                            ? (alpha + fade_step)
                            : JFG_MSTATS_ALPHA_MAX;
            } else {
                alpha = (alpha < fade_step) ? 0 : (alpha - fade_step);
            }
            title_alphas[i] = (u8)alpha;

            if ((page_titles[i] != -1) && (alpha > 0)) {
                fontColour(0, 0, (s8)0x80, (s8)0xFF, alpha);
                jfgB11PrintXY(
                    jfgB11GfxCursor(),
                    JFG_MSTATS_TITLE_X,
                    JFG_MSTATS_TITLE_Y,
                    front_text[page_titles[i]],
                    0
                );
            }
        }
    }

    fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, JFG_MSTATS_ALPHA_MAX);
    jfgB11EmitGfxCmd(JFG_OPT_DL_SETPRIMCOLOR, 0xFFFFFFFFU);

    if (should_exit != 0) {
        mainChangeLevel(0, 0, 0, 8, 1, 0);
    }
}

void frontCleanupMultiStats(void) {
    freeFrontEndList(jfgMod040ListC());
    runInOneFrame = 0;
}

void frontmultistatsbargettiltlist_step_1(s32 delta) {
    Wave6bModsMenuJfgMultiStatsSpriteInst sprite;
    s16 *page_titles = jfgMod040PageTitles();
    u16 *bar_counts = jfgMod040BarCounts();
    const s8 *rank_points = jfgMod040RankPoints();
    Wave6bModsMenuJfgMultiStatsPlayer **ordered = jfgMod040OrderedPlayers();
    s32 mode = (s32)frontGetMode();
    s8 cur_page = jfgMod040GetCurPage();
    s8 next_page = jfgMod040GetNextPage();
    s32 slide_step = delta * JFG_MSTATS_PANEL_SLIDE_SPEED;
    s32 page_switched = 0;
    s32 bar_ticked = 0;
    s32 player_count;
    s32 row_y;
    s32 i;

    memset(&sprite, 0, sizeof(sprite));

    if (mode == JFG_MSTATS_MODE_14) {
        page_titles[cur_page] = JFG_MSTATS_TITLE_MODE_14;
    } else if (mode == JFG_MSTATS_MODE_16) {
        page_titles[cur_page] = JFG_MSTATS_TITLE_MODE_16;
    } else {
        page_titles[cur_page] = JFG_MSTATS_TITLE_KILL_DEATH;
    }

    if (next_page != 0) {
        s16 in_x = (s16)(jfgMod040GetPanelInX() - slide_step);

        jfgMod040SetPanelInX(in_x);
        gMod040_frontmultistatsbargettil_bss_2 = (s16)(gMod040_frontmultistatsbargettil_bss_2 + slide_step);

        if (in_x < JFG_MSTATS_PANEL_SLIDE_LEFT) {
            jfgMod040SetCurPage(next_page);
            page_switched = 1;
            jfgMod040SetNextPage(0);
        }
    } else {
        s16 in_x = (s16)(jfgMod040GetPanelInX() + slide_step);
        s16 out_x = (s16)(gMod040_frontmultistatsbargettil_bss_2 - slide_step);

        if (in_x > JFG_MSTATS_PANEL_TARGET_X) {
            in_x = JFG_MSTATS_PANEL_TARGET_X;
        }
        jfgMod040SetPanelInX(in_x);

        if (out_x < JFG_MSTATS_PANEL_TARGET_X) {
            gMod040_frontmultistatsbargettil_bss_2 = JFG_MSTATS_PANEL_TARGET_X;
        } else {
            gMod040_frontmultistatsbargettil_bss_2 = out_x;
            bar_counts[0] = 0U;
            bar_counts[1] = 0U;
            bar_counts[2] = 0U;
            bar_counts[3] = 0U;
        }
    }

    texDPInit(jfgB11GfxCursor());
    jfgB11EmitGfxCmd(JFG_OPT_DL_SETPRIMCOLOR, 0xFFFFFFFFU);
    fontUseFont(2);

    if (((s32)bar_counts[0] < (s32)rank_points[0]) &&
        (jfgMod040GetPanelInX() == JFG_MSTATS_PANEL_TARGET_X) &&
        (gMod040_frontmultistatsbargettil_bss_2 == JFG_MSTATS_PANEL_TARGET_X)) {
        s16 timer = (s16)(jfgMod040GetBarTickTimer() - delta);

        jfgMod040SetBarTickTimer(timer);
        if (timer < 0) {
            jfgMod040SetBarTickTimer((s16)(timer + JFG_MSTATS_BAR_TICK_FRAMES));
            amSndPlay(JFG_MSTATS_SFX_TICK, NULL);
            bar_ticked = 1;
        }
    }

    player_count = (s32)numberOfPlayers;
    row_y = JFG_MSTATS_ROW_START_Y;
    for (i = 0; i < player_count; i++) {
        Wave6bModsMenuJfgMultiStatsPlayer *player = ordered[i];
        s32 net_score = (s32)player->net_score;
        s32 rank_idx = ((s32)player->rank - 1) & 3;
        s32 spr_x = (s32)jfgMod040GetPanelX(i);
        s32 spr_y = row_y;
        char text_buf[64];
        s32 pip;

        if (bar_ticked != 0) {
            if ((s32)bar_counts[i] < (s32)rank_points[rank_idx]) {
                bar_counts[i] = (u16)(bar_counts[i] + 1U);
            }
        }

        instScreenToSpriteCoord(&spr_x, &spr_y);
        sprite.pos.x = (f32)spr_x;
        sprite.pos.y = (f32)spr_y;
        sprite.sprite_param = (f32)rank_idx;
        sprite.scale = JFG_MSTATS_BADGE_SCALE;
        camDo2DSprite(
            jfgB11GfxCursor(),
            jfgB11MtxS32Cursor(),
            jfgB11VtxCursor(),
            &sprite,
            jfgMod040FrontendPtrWord(JFG_MSTATS_PTR_RANK_BADGE),
            0,
            JFG_MSTATS_ALPHA_MAX
        );

        sprite.pos.x += JFG_MSTATS_CHAR_ICON_OFFSET_X;
        sprite.sprite_param = (f32)player->player_id;
        camDo2DSprite(
            jfgB11GfxCursor(),
            jfgB11MtxS32Cursor(),
            jfgB11VtxCursor(),
            &sprite,
            jfgMod040FrontendPtrWord(JFG_MSTATS_PTR_CHAR_ICON),
            0,
            JFG_MSTATS_ALPHA_MAX
        );

        instSpriteToScreenCoord(&spr_x, &spr_y);
        spr_x += JFG_MSTATS_SCORE_X_OFFSET;
        jfgB11FormatS32(text_buf, &gMod040_frontmultistatsbargettil_data_6, net_score);
        jfgB11PrintXYStr(jfgB11GfxCursor(), spr_x - 2, row_y, text_buf, 1);
        jfgB11PrintXY(jfgB11GfxCursor(), spr_x + 2, row_y, front_text[JFG_MSTATS_TEXT_COLON_WORD], 0);

        spr_x += JFG_MSTATS_COUNT_X_OFFSET;
        jfgB11FormatS32(text_buf, &gMod040_frontmultistatsbargettil_data_7, (s32)bar_counts[i]);
        jfgB11PrintXYStr(jfgB11GfxCursor(), spr_x, row_y, text_buf, 0);

        spr_x += JFG_MSTATS_PIP_X_OFFSET;
        spr_y = row_y + JFG_MSTATS_PIP_Y_OFFSET;
        instScreenToSpriteCoord(&spr_x, &spr_y);

        sprite.pos.x = (f32)spr_x;
        sprite.pos.y = (f32)spr_y;
        sprite.sprite_param = 0.0f;
        sprite.scale = 1.0f;

        for (pip = 0; pip < (s32)bar_counts[i]; pip++) {
            if ((pip + 1) == (s32)bar_counts[i]) {
                sprite.sprite_param = 1.0f;
            }
            camDo2DSprite(
                jfgB11GfxCursor(),
                jfgB11MtxS32Cursor(),
                jfgB11VtxCursor(),
                &sprite,
                jfgMod040FrontendPtrWord(JFG_MSTATS_PTR_BAR_PIP),
                0,
                JFG_MSTATS_ALPHA_MAX
            );
            sprite.pos.y += JFG_MSTATS_PIP_STEP_Y;
        }

        if (page_switched == 0) {
            if ((joyGetPressed((s32)player->player_id) & JFG_MSTATS_BTN_CONFIRM) != 0U) {
                if (gMod040_frontmultistatsbargettil_bss_15 == JFG_MSTATS_MODE_16) {
                    jfgMod040SetNextPage(JFG_MSTATS_PAGE_SUB_B);
                } else {
                    jfgMod040SetNextPage(JFG_MSTATS_PAGE_SUB_A);
                }
            }
        }

        row_y += JFG_MSTATS_ROW_STEP_Y;
    }
}
