/* Frontend mode lifecycle, update loop, demo banner, numeric printing, and 2D rectangle/flash rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b00.h"

void frontFreeMode(void) {
    if (runlinkIsModuleLoaded(JFG_FRONT_RUNLINK_BOOT_MOD) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }

    if (gEngineDataVar_338 != 0U) {
        switch ((JfgFrontMode)gEngineDataVar_342) {
        case JFG_FRONT_MODE_NONE:
            fontWindowFlushStrings(1);
            break;
        case JFG_FRONT_MODE_2:
        case JFG_FRONT_MODE_3:
        case JFG_FRONT_MODE_4:
        case JFG_FRONT_MODE_5:
        case JFG_FRONT_MODE_6:
        case JFG_FRONT_MODE_8:
        case JFG_FRONT_MODE_18:
        case JFG_FRONT_MODE_19:
        case JFG_FRONT_MODE_20:
        case JFG_FRONT_MODE_21:
        case JFG_FRONT_MODE_22:
        case JFG_FRONT_MODE_24:
            TrapDanglingJump(NULL, NULL, 0.0f);
            break;
        case JFG_FRONT_MODE_INGAME_HUD:
            if (((multiPlayerGame != 0U) && (multiGameType == 4U)) || (racingInGame != 0U)) {
                TrapDanglingJump(NULL, NULL, 0.0f);
            } else if (numberOfPlayers == 1U) {
                TrapDanglingJump(NULL, NULL, 0.0f);
            } else {
                TrapDanglingJump(NULL, NULL, 0.0f);
            }
            break;
        case JFG_FRONT_MODE_17:
            TrapDanglingJump(NULL, NULL, 0.0f);
            runlinkFreeCode(JFG_FRONT_RUNLINK_CREDITS_MOD);
            break;
        default:
            break;
        }
        gEngineDataVar_338 = 0U;
    }
}

void frontInitMode(void) {
    TrapDanglingJump(NULL, NULL, 0.0f);

    if (gEngineDataVar_338 == 0U) {
        switch ((JfgFrontMode)gEngineDataVar_342) {
        case JFG_FRONT_MODE_2:
        case JFG_FRONT_MODE_3:
        case JFG_FRONT_MODE_4:
        case JFG_FRONT_MODE_5:
        case JFG_FRONT_MODE_6:
        case JFG_FRONT_MODE_8:
        case JFG_FRONT_MODE_17:
        case JFG_FRONT_MODE_18:
        case JFG_FRONT_MODE_19:
        case JFG_FRONT_MODE_20:
        case JFG_FRONT_MODE_21:
        case JFG_FRONT_MODE_22:
        case JFG_FRONT_MODE_23:
        case JFG_FRONT_MODE_24:
            TrapDanglingJump(NULL, NULL, 0.0f);
            break;
        case JFG_FRONT_MODE_INGAME_HUD:
            if (((multiPlayerGame != 0U) && (multiGameType == 4U)) || (racingInGame != 0U)) {
                TrapDanglingJump(NULL, NULL, 0.0f);
            } else {
                runlinkDownloadCode(JFG_FRONT_RUNLINK_HUD_MOD);
                if (numberOfPlayers == 1U) {
                    TrapDanglingJump(NULL, NULL, 0.0f);
                } else {
                    TrapDanglingJump(NULL, NULL, 0.0f);
                }
            }
            break;
        default:
            break;
        }
        gEngineDataVar_338 = 1U;
    }
}

void frontSetMode(s32 mode) {
    frontFreeMode();
    gEngineDataVar_342 = (u8)mode;
    frontInitMode();
    render_helper_8();
    okayed = 0;
    disable = 1;
    if (mode == JFG_FRONT_MODE_NONE) {
        multiPlayerGame = 0U;
        numberOfPlayers = 1U;
        numberOfCameras = 1;
    }
}

u8 frontGetMode(void) {
    return gEngineDataVar_342;
}

s32 frontUpdate(
    BytePtr *gfx_ptr,
    BytePtr *mtx_ptr,
    BytePtr *vtx_ptr,
    s32 *pol_ptr,
    BytePtr *ctrl_ptr
) {
    render_helper_9(jfgFrontAddrWord(ctrl_ptr));
    frontgfx = jfgFrontBytesWord(*gfx_ptr);
    frontmtx = jfgFrontBytesWord(*mtx_ptr);
    frontvtx = jfgFrontBytesWord(*vtx_ptr);
    frontpol = (u32)(*pol_ptr);
    diRcpTrace((s32)frontgfx, jfgFrontAddrWord(&gEngineDataVar_825), JFG_FRONT_TRACE_UPDATE_START);

    if (TrapDanglingJump(NULL, NULL, 0.0f) != 0) {
        switch ((JfgFrontMode)gEngineDataVar_342) {
        case JFG_FRONT_MODE_2:
        case JFG_FRONT_MODE_3:
        case JFG_FRONT_MODE_4:
        case JFG_FRONT_MODE_5:
        case JFG_FRONT_MODE_6:
        case JFG_FRONT_MODE_8:
        case JFG_FRONT_MODE_17:
        case JFG_FRONT_MODE_18:
        case JFG_FRONT_MODE_19:
        case JFG_FRONT_MODE_20:
        case JFG_FRONT_MODE_21:
        case JFG_FRONT_MODE_22:
        case JFG_FRONT_MODE_23:
        case JFG_FRONT_MODE_24:
            TrapDanglingJump(ctrl_ptr, NULL, 0.0f);
            break;
        case JFG_FRONT_MODE_INGAME_HUD:
            frontInstruments(ctrl_ptr);
            break;
        default:
            break;
        }
    }

    TrapDanglingJump(NULL, NULL, 0.0f);
    TrapDanglingJump(ctrl_ptr, NULL, 0.0f);
    diRcpTrace((s32)frontgfx, jfgFrontAddrWord(&gEngineDataVar_826), JFG_FRONT_TRACE_UPDATE_END);

    *gfx_ptr = jfgFrontWordAsBytes(frontgfx);
    *mtx_ptr = jfgFrontWordAsBytes(frontmtx);
    *vtx_ptr = jfgFrontWordAsBytes(frontvtx);
    *pol_ptr = (s32)frontpol;
    disable = 0;
    return 0;
}

void frontDemoMessage(s32 dl_addr, s32 delta_ticks) {
    u8 blink_timer = (u8)(gEngineDataVar_337 + (u8)delta_ticks);

    gEngineDataVar_337 = blink_timer;
    if ((blink_timer & JFG_FRONT_DEMO_BLINK_MASK) != 0U) {
        s32 pos_x = JFG_FRONT_DEMO_MSG_X;
        s32 pos_y = JFG_FRONT_DEMO_MSG_Y;
        s32 msg_id = front_text[JFG_FRONT_DEMO_TEXT_IDX];

        viConvertXY(&pos_x, &pos_y);
        setLanguage((s32)frontGetLanguage());
        fontUseFont(JFG_FRONT_FONT_DEMO);
        fontBackground(0, 0, 0, 0);
        fontColour(0, 0, 0, (s8)JFG_FRONT_FONT_ALPHA_OPAQUE, JFG_FRONT_FONT_ALPHA_OPAQUE);
        /* TODO: binary passes BytePtr *dl_ptr and 5th arg 0xC to fontPrintXY; game_api.h types fontPrintXY(s16, s32, s32, s32). */
        fontPrintXY((s16)dl_addr, pos_x + 1, pos_y + 1, msg_id);
        fontColour(
            (s8)JFG_FRONT_FONT_ALPHA_OPAQUE,
            (s8)JFG_FRONT_FONT_ALPHA_OPAQUE,
            (s8)JFG_FRONT_FONT_ALPHA_OPAQUE,
            0,
            JFG_FRONT_FONT_ALPHA_OPAQUE
        );
        fontPrintXY((s16)dl_addr, pos_x, pos_y, msg_id);
    }
}

void frontInstruments(BytePtr *gfx_arg) {
    s32 player_count = 0;
    s32 *player_list = jfgFrontWordAsS32Array(objGetPlayerlist(&player_count));

    if (multiPlayerGame != 0U) {
        switch ((JfgMultiInstrumentMode)(multiGameType & 0xFU)) {
        case JFG_MULTI_INST_MODE_0:
            TrapDanglingJump(jfgFrontWordAsOpaque(player_count), player_list, jfgFrontAddrAsF32(gfx_arg));
            break;
        case JFG_MULTI_INST_MODE_4:
        case JFG_MULTI_INST_MODE_6:
            /* TODO: binary passes (&frontgfx, &frontmtx, &frontvtx, numberOfPlayers) to overlay stub. */
            TrapDanglingJump(&frontgfx, jfgFrontU32CursorAsS32Ptr(&frontmtx), jfgFrontAddrAsF32(&frontvtx));
            break;
        default:
            break;
        }
    } else if (racingInGame != 0U) {
        /* TODO: binary passes (&frontgfx, &frontmtx, &frontvtx, numberOfPlayers) to overlay stub. */
        TrapDanglingJump(&frontgfx, jfgFrontU32CursorAsS32Ptr(&frontmtx), jfgFrontAddrAsF32(&frontvtx));
    } else if (player_count > 0) {
        TrapDanglingJump(jfgFrontWordAsOpaque(player_list[0]), jfgFrontByteCursorAsS32Ptr(gfx_arg), 0.0f);
    }
}

s32 frontUpdateTimer(s32 unused_arg, s32 max_time, s32 delta_time) {
    s32 reached_limit = 0;

    (void)unused_arg;

    if (mainGetPauseMode() == 0) {
        currentGameTime += delta_time;
    }
    if (currentGameTime >= max_time) {
        currentGameTime = max_time;
        reached_limit = 1;
    }
    return reached_limit;
}

static OpaquePtr frontEmitNumGlyph(
    s32 rect_x1,
    s32 rect_y1,
    s32 rect_x0,
    s32 rect_y0,
    s32 s_coord,
    s32 t_coord
) {
    OpaquePtr rect_cmd = jfgFrontEmitGlobalGfxCmd(
        JFG_FRONT_DL_OP_TEXRECT | (((u32)rect_x1 & 0xFFFU) << 12) | ((u32)rect_y1 & 0xFFFU),
        (((u32)rect_x0 & 0xFFFU) << 12) | ((u32)rect_y0 & 0xFFFU)
    );

    jfgFrontEmitGlobalGfxCmd(
        JFG_FRONT_DL_OP_TEXRECT_COORD,
        (((u32)s_coord & 0xFFFFU) << 16) | ((u32)t_coord & 0xFFFFU)
    );
    jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_TEXRECT_FLIP, JFG_FRONT_DL_TEXRECT_SCALE_DEF);
    return rect_cmd;
}

OpaquePtr frontPrintNum(
    s32 value,
    s32 x,
    s32 y,
    s32 tex_index,
    s32 min_digits,
    s32 digit_color,
    s32 pad_color
) {
    u32 screen_w = 0;
    u32 screen_h = 0;
    OpaquePtr tex_raw;
    const JfgFrontTexHeader *tex;
    OpaquePtr last_cmd = NULL;
    s32 glyph_w = 0;
    s32 glyph_advance = 0;
    s32 t_coord;
    s32 rect_y0;
    s32 rect_y1;
    s32 rect_x0;
    s32 rect_x1;
    s32 advance_fp;
    s32 pal_last_idx;
    s32 digit_count;
    s32 pad_count;
    u32 frame_addr;

    jfgFrontViGetCurrentSize(&screen_w, &screen_h);
    tex_raw = jfgFrontGetAssetPtr(tex_index);
    if (tex_raw == NULL) {
        return NULL;
    }

    tex = tex_raw;
    if (tex_index == JFG_FRONT_NUM_TEX_LARGE) {
        glyph_w = JFG_FRONT_GLYPH_W_LARGE;
        glyph_advance = JFG_FRONT_GLYPH_ADV_LARGE;
    } else if (tex_index == JFG_FRONT_NUM_TEX_SMALL) {
        glyph_w = JFG_FRONT_GLYPH_W_SMALL;
        glyph_advance = JFG_FRONT_GLYPH_ADV_SMALL;
    }

    jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_DL, jfgFrontDataWordAddr(&gEngineDataVar_349));
    jfgFrontEmitGlobalGfxCmd(
        JFG_FRONT_DL_CMD_VTX_NUM_SETUP,
        jfgFrontKseg0ToSeg0(&gEngineDataVar_349) + (u32)JFG_FRONT_VAR349_SETUP_OFFSET
    );

    t_coord = ((s32)tex->height - 1) << 5;
    rect_y0 = ((s32)(screen_h >> 1) - y) * 4;
    rect_y1 = ((s32)tex->height * 4) + rect_y0;
    rect_x0 = (x + (s32)(screen_w >> 1)) * 4;
    rect_x1 = (glyph_w * 4) + rect_x0;

    frame_addr = jfgFrontKseg0ToSeg0(texFrame(tex_raw, 0));
    jfgFrontEmitGlobalGfxCmd((u32)tex->data[0], frame_addr);

    pal_last_idx = (s32)tex->pal_count - 1;
    jfgFrontEmitGlobalGfxCmd(
        JFG_FRONT_DL_OP_VTX | (((u32)pal_last_idx & 0xFFU) << 16) | (((u32)(pal_last_idx * 8)) & 0xFFFFU),
        jfgFrontKseg0ToSeg0(&tex->data[2])
    );

    jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETPRIMCOLOR, (u32)digit_color);

    advance_fp = glyph_advance * 4;
    digit_count = 0;
    if (value != 0) {
        do {
            s32 digit_idx = (value - 1) % 10;

            rect_x1 -= advance_fp;
            rect_x0 -= advance_fp;
            digit_count += 1;
            last_cmd = frontEmitNumGlyph(
                rect_x1,
                rect_y1,
                rect_x0,
                rect_y0,
                digit_idx * (glyph_w << 5),
                t_coord
            );
            value /= 10;
        } while (value != 0);
    }

    jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETPRIMCOLOR, (u32)pad_color);

    pad_count = min_digits - digit_count;
    while (pad_count > 0) {
        rect_x1 -= advance_fp;
        rect_x0 -= advance_fp;
        last_cmd = frontEmitNumGlyph(
            rect_x1,
            rect_y1,
            rect_x0,
            rect_y0,
            JFG_FRONT_DIGIT_ZERO_IDX * (glyph_w << 5),
            t_coord
        );
        pad_count -= 1;
    }

    return last_cmd;
}

void frontDrawRectangles(BytePtr *dl_ptr, s16 *count_as_ptr, OpaquePtr rects_raw, s32 use_alpha) {
    /* TODO: binary passes s32 rect count in arg 2; game_api.h types it s16 *. */
    s32 count = jfgFrontS16CountAsS32(count_as_ptr);
    const JfgFrontRect *rects = rects_raw;
    u32 screen_w = 0;
    u32 screen_h = 0;
    u32 prev_color;
    s32 i;

    jfgFrontViGetCurrentSize(&screen_w, &screen_h);

    jfgFrontEmitGfxCmd(dl_ptr, JFG_FRONT_DL_OP_DL, jfgFrontDataWordAddr(&gEngineDataVar_350));
    jfgFrontEmitGfxCmd(
        dl_ptr,
        JFG_FRONT_DL_OP_SETOTHERMODE_L,
        (use_alpha != 0) ? JFG_FRONT_DL_RM_RECT_XLU : JFG_FRONT_DL_RM_RECT_OPA
    );

    prev_color = rects[0].color;
    jfgFrontEmitGfxCmd(dl_ptr, JFG_FRONT_DL_OP_SETPRIMCOLOR, prev_color);

    for (i = 0; i < count; i++) {
        const JfgFrontRect *rect = &rects[i];
        s16 x1 = rect->x1;
        s16 y1 = rect->y1;

        if ((x1 >= 0) && (y1 >= 0)) {
            s16 x0 = rect->x0;
            s16 y0 = rect->y0;

            if ((x0 < (s32)screen_w) && (y0 < (s32)screen_h)) {
                if (x0 < 0) {
                    x0 = 0;
                }
                if (y0 < 0) {
                    y0 = 0;
                }
                if ((s32)screen_w < (s32)x1) {
                    x1 = (s16)screen_w;
                }
                if ((s32)screen_h < (s32)y1) {
                    y1 = (s16)screen_h;
                }

                if (rect->color != prev_color) {
                    prev_color = rect->color;
                    jfgFrontEmitGfxCmd(dl_ptr, JFG_FRONT_DL_OP_RDPPIPESYNC, 0U);
                    jfgFrontEmitGfxCmd(dl_ptr, JFG_FRONT_DL_OP_SETPRIMCOLOR, prev_color);
                }

                jfgFrontEmitGfxCmd(
                    dl_ptr,
                    JFG_FRONT_DL_OP_FILLRECT | (((u32)x1 & 0x3FFU) << 14) | (((u32)y1 & 0x3FFU) << 2),
                    (((u32)x0 & 0x3FFU) << 14) | (((u32)y0 & 0x3FFU) << 2)
                );
            }
        }
    }

    texDPInit(dl_ptr);
    jfgFrontEmitGfxCmd(dl_ptr, JFG_FRONT_DL_OP_SETPRIMCOLOR, JFG_FRONT_COLOR_WHITE);
}

void frontDrawRectangle(s16 x0, s16 y0, s16 x1, s32 y1, s32 color) {
    JfgFrontRect rect;

    rect.x0 = x0;
    rect.y0 = y0;
    rect.x1 = x1;
    rect.y1 = (s16)y1;
    rect.color = (u32)color;

    /* TODO: binary receives BytePtr *dl_ptr in $a0 before x0; game_api.h omits arg 0. */
    frontDrawRectangles(jfgFrontGlobalGfxCursor(), jfgFrontCountAsS16Ptr(1), &rect, 1);
}

void frontFlashScreen(s32 dl_cursor_addr, s32 player_idx, s32 prim_color) {
    s32 x0 = 0;
    s32 y0 = 0;
    s32 x1 = 0;
    s32 y1 = 0;
    u32 screen_w = 0;
    u32 screen_h = 0;

    frontPlayerScreenLimits(player_idx, &x0, &y0, &x1, &y1);
    jfgFrontViGetCurrentSize(&screen_w, &screen_h);

    if (dl_cursor_addr != 0) {
        fxScreenEffect(
            jfgFrontWordAsByteCursor(dl_cursor_addr),
            jfgFrontAddrWord(otherScreen),
            (s32)screen_w,
            (s32)screen_h,
            x0,
            y0,
            x1,
            y1,
            jfgFrontWordAsS32Array(prim_color)
        );
        return;
    }

    fxQueueScreenEffect(
        jfgFrontAddrWord(otherScreen),
        (s16)screen_w,
        (s16)screen_h,
        (s16)x0,
        y0,
        x1,
        y1,
        prim_color
    );
}
