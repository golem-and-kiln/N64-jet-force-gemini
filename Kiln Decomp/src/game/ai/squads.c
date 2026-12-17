/* Screen-wipe transition meshes/fades and 2D debug line/tiny-print buffers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b07.h"

static JfgGfxCommand *allocWipeGfxCmd(BytePtr *dl_cursor_ptr) {
    OpaquePtr cmd_raw = *dl_cursor_ptr;
    *dl_cursor_ptr += sizeof(JfgGfxCommand);
    return cmd_raw;
}

static void emitClearWipeMeshDl(BytePtr *dl_cursor_ptr, u32 vtx_type_flag, u32 vtx_len, u32 tri_cmd_word) {
    JfgGfxCommand *cmd;
    u32 vtx_phys;
    u32 tri_phys;

    texDPInit(NULL);

    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = JFG_GFX_CMD_DL;
    cmd->word1 = jfgAddressU32(&gEngineDataVar_441);

    vtx_phys = jfgKseg0ToPhys(jfgWipeVtxBuffer(gEngineDataVar_428));
    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = JFG_GFX_CMD_WIPE_VTX | (((vtx_phys & 6U) | vtx_type_flag) << 16) | vtx_len;
    cmd->word1 = vtx_phys;

    tri_phys = jfgKseg0ToPhys(jfgWipeTriBuffer(gEngineDataVar_428));
    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = tri_cmd_word;
    cmd->word1 = tri_phys;

    texDPInit(dl_cursor_ptr);
}

void ai_helper_9(
    BytePtr flags_ptr,
    s32 vert_count,
    s32 tri_count,
    s32 coords_addr,
    BytePtr src_idx_a,
    BytePtr src_idx_b,
    BytePtr src_alpha_a,
    BytePtr src_alpha_b,
    BytePtr tri_indices
) {
    f32 scale_x = 0.0f;
    f32 scale_y = 0.0f;
    f32 inv_duration;
    s32 buf_idx;
    s32 i;

    viGetScaleXY(&scale_x, &scale_y);

    if ((*flags_ptr & 0x80U) != 0U) {
        BytePtr tmp_idx = src_idx_b;
        BytePtr tmp_alpha = src_alpha_b;
        src_idx_b = src_idx_a;
        src_idx_a = tmp_idx;
        src_alpha_b = src_alpha_a;
        src_alpha_a = tmp_alpha;
    }

    inv_duration = 1.0f / (f32)gEngineDataVar_420;

    if (vert_count > 0) {
        const s16 *coords = jfgWipeCoordTable(coords_addr);
        JfgWipeInterpVert *cur = jfgWipeInterpCur();
        JfgWipeInterpVert *delta = jfgWipeInterpDelta();
        JfgWipeInterpVert *target = jfgWipeInterpTarget();

        for (i = 0; i < vert_count; i++) {
            u8 idx_a = src_idx_a[i];
            u8 idx_b = src_idx_b[i];

            cur[i].x = (f32)coords[idx_a] * scale_x;
            cur[i].y = (f32)coords[idx_a + 1] * scale_y;
            cur[i].alpha = (f32)src_alpha_a[i];

            target[i].x = (f32)coords[idx_b] * scale_x;
            target[i].y = (f32)coords[idx_b + 1] * scale_y;
            target[i].alpha = (f32)src_alpha_b[i];

            delta[i].x = (target[i].x - cur[i].x) * inv_duration;
            delta[i].y = (target[i].y - cur[i].y) * inv_duration;
            delta[i].alpha = (target[i].alpha - cur[i].alpha) * inv_duration;
        }
    }

    for (buf_idx = 0; buf_idx < JFG_WIPE_BUFFER_COUNT; buf_idx++) {
        JfgWipeVertex *verts = jfgWipeVtxBuffer(buf_idx);
        for (i = 0; i < vert_count; i++) {
            verts[i].z = JFG_WIPE_Z_DEPTH;
            verts[i].r = gEngineStateVar_522;
            verts[i].g = gEngineStateVar_524;
            verts[i].b = gEngineStateVar_526;
        }
    }

    for (buf_idx = 0; buf_idx < JFG_WIPE_BUFFER_COUNT; buf_idx++) {
        JfgWipeTri *tris = jfgWipeTriBuffer(buf_idx);
        for (i = 0; i < tri_count; i++) {
            tris[i].cmd = JFG_WIPE_TRI_CMD_OPCODE;
            tris[i].v0 = tri_indices[(i * 3) + 0];
            tris[i].v1 = tri_indices[(i * 3) + 1];
            tris[i].v2 = tri_indices[(i * 3) + 2];
            tris[i].pad_04 = 0;
            tris[i].pad_06 = 0;
            tris[i].pad_08 = 0;
            tris[i].pad_0A = 0;
            tris[i].pad_0C = 0;
            tris[i].pad_0E = 0;
        }
    }

    gEngineDataVar_419 = 1;
    gEngineStateVar_541 = vert_count;
}

void ai_helper_10(s32 dt) {
    s32 i;

    if ((s32)gEngineDataVar_420 > 0) {
        JfgWipeInterpVert *cur = jfgWipeInterpCur();
        JfgWipeInterpVert *delta = jfgWipeInterpDelta();
        JfgWipeInterpVert *target = jfgWipeInterpTarget();
        JfgWipeVertex *verts = jfgWipeVtxBuffer(gEngineDataVar_428);

        if (dt < (s32)gEngineDataVar_420) {
            f32 dt_f = (f32)dt;
            for (i = 0; i < gEngineStateVar_541; i++) {
                cur[i].x += dt_f * delta[i].x;
                cur[i].y += dt_f * delta[i].y;
                cur[i].alpha += dt_f * delta[i].alpha;
            }
            gEngineDataVar_420 = (u16)((s32)gEngineDataVar_420 - dt);
        } else {
            for (i = 0; i < gEngineStateVar_541; i++) {
                cur[i] = target[i];
            }
            gEngineDataVar_420 = 0U;
        }

        for (i = 0; i < gEngineStateVar_541; i++) {
            verts[i].x = (s16)cur[i].x;
            verts[i].y = (s16)cur[i].y;
            verts[i].a = (s8)(s32)cur[i].alpha;
        }
    } else if (gEngineDataVar_421 != JFG_WIPE_HOLD_INFINITE) {
        if (dt < (s32)gEngineDataVar_421) {
            gEngineDataVar_421 = (u16)((s32)gEngineDataVar_421 - dt);
        } else {
            gEngineDataVar_421 = 0U;
        }
    }
}

void ai_helper_11(BytePtr *dl_cursor_ptr, s32 unused_a1, s32 unused_a2) {
    (void)unused_a1;
    (void)unused_a2;
    emitClearWipeMeshDl(dl_cursor_ptr, 0x60U, 0x80U, JFG_GFX_CMD_WIPE_TRI_1);
}

void ai_helper_12(BytePtr *dl_cursor_ptr, s32 unused_a1, s32 unused_a2) {
    (void)unused_a1;
    (void)unused_a2;
    emitClearWipeMeshDl(dl_cursor_ptr, 0x60U, 0x80U, JFG_GFX_CMD_WIPE_TRI_1);
}

void ai_helper_13(BytePtr *dl_cursor_ptr, s32 unused_a1, s32 unused_a2) {
    (void)unused_a1;
    (void)unused_a2;
    emitClearWipeMeshDl(dl_cursor_ptr, 0x50U, 0x6CU, JFG_GFX_CMD_WIPE_TRI_2);
}

void ai_helper_14(s32 unused_arg) {
    s32 duration = (s32)gEngineDataVar_420;
    (void)unused_arg;

    gEngineStateVar_529 <<= 16;
    gEngineStateVar_530 <<= 16;
    gEngineStateVar_531 <<= 16;
    gEngineStateVar_528 = 0xFFU;
    gEngineStateVar_536 = 255.0f;
    gEngineStateVar_537 = 0.0f;
    gEngineStateVar_532 = (((s32)gEngineStateVar_522 << 16) - gEngineStateVar_529) / duration;
    gEngineStateVar_534 = (((s32)gEngineStateVar_524 << 16) - gEngineStateVar_530) / duration;
    gEngineStateVar_535 = (((s32)gEngineStateVar_526 << 16) - gEngineStateVar_531) / duration;
    gEngineDataVar_419 = 1;
}

void ai_helper_15(s32 dt) {
    if ((s32)gEngineDataVar_420 > 0) {
        gEngineStateVar_529 += gEngineStateVar_532 * dt;
        gEngineStateVar_530 += gEngineStateVar_534 * dt;
        gEngineStateVar_531 += gEngineStateVar_535 * dt;
        if (dt >= (s32)gEngineDataVar_420) {
            gEngineStateVar_529 = (s32)gEngineStateVar_522 << 16;
            gEngineStateVar_530 = (s32)gEngineStateVar_524 << 16;
            gEngineStateVar_531 = (s32)gEngineStateVar_526 << 16;
            gEngineDataVar_420 = 0U;
        } else {
            gEngineDataVar_420 = (u16)((s32)gEngineDataVar_420 - dt);
        }
    } else if (gEngineDataVar_421 != JFG_WIPE_HOLD_INFINITE) {
        s32 remaining = (s32)gEngineDataVar_421 - dt;
        if ((remaining & 0xFFFF) > 0) {
            gEngineDataVar_421 = (u16)remaining;
        } else {
            gEngineDataVar_421 = 0U;
        }
    }
}

void ai_helper_16(BytePtr *dl_cursor_ptr, s32 unused_a1, s32 unused_a2) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    JfgGfxCommand *cmd;

    (void)unused_a1;
    (void)unused_a2;

    viGetCurrentSize(&screen_w, &screen_h);

    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = JFG_GFX_CMD_DL;
    cmd->word1 = jfgAddressU32(&gEngineDataVar_429);

    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = JFG_GFX_CMD_SETENVCOLOR;
    cmd->word1 = ((u32)(gEngineStateVar_529 >> 16) << 24)
               | (((u32)(gEngineStateVar_530 >> 16) & 0xFFU) << 16)
               | (((u32)(gEngineStateVar_531 >> 16) & 0xFFU) << 8)
               | 0xFFU;

    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = JFG_GFX_CMD_SETCOMBINE_SOLID;
    cmd->word1 = JFG_GFX_WIPE_COMBINE_LO;

    cmd = allocWipeGfxCmd(dl_cursor_ptr);
    cmd->word0 = JFG_GFX_CMD_FILLRECT
               | (((u32)screen_w & 0x3FFU) << 14)
               | (((u32)screen_h & 0x3FFU) << 2);
    cmd->word1 = 0U;

    texDPInit(dl_cursor_ptr);
}

void fxInitLines(void) {
    s32 *line_counts = jfgFxLineCounts();
    s32 *tiny_counts = jfgFxTinyPrintCounts();

    line_counts[0] = 0;
    line_counts[1] = 0;
    tiny_counts[0] = 0;
    tiny_counts[1] = 0;
    gEngineStateVar_546 = 0;
    gEngineStateVar_547 = -1;
}

s32 ai_helper_17(s16 *x1_ptr, s16 *y1_ptr, s16 *x2_ptr, s16 *y2_ptr, s32 min_x, s32 min_y, s32 max_x, s32 max_y) {
    s16 left_x;
    s16 left_y;
    s16 right_x;
    s16 right_y;
    s32 swapped;

    if (*x2_ptr >= *x1_ptr) {
        left_x = *x1_ptr;
        left_y = *y1_ptr;
        right_x = *x2_ptr;
        right_y = *y2_ptr;
        swapped = 0;
    } else {
        left_x = *x2_ptr;
        left_y = *y2_ptr;
        right_x = *x1_ptr;
        right_y = *y1_ptr;
        swapped = 1;
    }

    if ((right_x < min_x) || (max_x < left_x)) {
        return 0;
    }

    if (left_x != right_x) {
        s32 dx = right_x - left_x;
        s32 dy = right_y - left_y;

        if (max_x < right_x) {
            right_y = (s16)((((max_x - left_x) * dy) / dx) + left_y);
            right_x = (s16)max_x;
        }
        if (left_x < min_x) {
            left_y = (s16)(left_y + (((min_x - left_x) * dy) / dx));
            left_x = (s16)min_x;
        }
    }

    if (right_y < left_y) {
        s16 tmp_x = left_x;
        s16 tmp_y = left_y;
        left_x = right_x;
        left_y = right_y;
        right_x = tmp_x;
        right_y = tmp_y;
        swapped ^= 1;
    }

    if ((right_y < min_y) || (max_y < left_y)) {
        return 0;
    }

    if (left_y != right_y) {
        s32 dx = right_x - left_x;
        s32 dy = right_y - left_y;

        if (max_y < right_y) {
            right_x = (s16)((((max_y - left_y) * dx) / dy) + left_x);
            right_y = (s16)max_y;
        }
        if (left_y < min_y) {
            left_x = (s16)(left_x + (((min_y - left_y) * dx) / dy));
            left_y = (s16)min_y;
        }
    }

    if (swapped != 0) {
        *x1_ptr = right_x;
        *y1_ptr = right_y;
        *x2_ptr = left_x;
        *y2_ptr = left_y;
    } else {
        *x1_ptr = left_x;
        *y1_ptr = left_y;
        *x2_ptr = right_x;
        *y2_ptr = right_y;
    }
    return 1;
}

s32 fxDrawLine(s16 x1, s16 y1, s16 x2, s16 y2, u8 color) {
    s32 *line_counts = jfgFxLineCounts();

    if (line_counts[gEngineStateVar_546] < JFG_FX_MAX_LINES) {
        s32 min_x;
        s32 min_y;
        s32 max_x;
        s32 max_y;

        if (gEngineStateVar_547 != -1) {
            s32 win_left = 0;
            s32 win_top = 0;
            s32 win_right = 0;
            s32 win_bottom = 0;

            frontPlayerScreenLimits(gEngineStateVar_547, &win_left, &win_top, &win_right, &win_bottom);
            min_x = win_left + 1;
            min_y = win_top + 1;
            max_x = win_right - 2;
            max_y = win_bottom - 2;
        } else {
            s32 screen_w = 0;
            s32 screen_h = 0;

            viGetCurrentSize(&screen_w, &screen_h);
            min_x = 1;
            min_y = 1;
            max_x = screen_w - 2;
            max_y = screen_h - 2;
        }

        if ((ai_helper_17(&x1, &y1, &x2, &y2, min_x, min_y, max_x, max_y) != 0)
            && ((x1 != x2) || (y1 != y2))) {
            u8 style = color & 0x0FU;
            s32 line_idx;
            JfgDebugLine *line;

            if ((style != 0x0CU) && (style != 0x0DU) && (style != 2U)) {
                if (x2 < x1) {
                    s16 tmp_x = x1;
                    x1 = x2;
                    x2 = tmp_x;
                }
                if (y2 < y1) {
                    s16 tmp_y = y1;
                    y1 = y2;
                    y2 = tmp_y;
                }
            }

            line_idx = line_counts[gEngineStateVar_546];
            line_counts[gEngineStateVar_546] = line_idx + 1;
            line = &jfgFxLineBuffer(gEngineStateVar_546)[line_idx];

            line->x1 = x1;
            line->x2 = x2;
            line->packed_y_color.fields.y1_hi = (s16)((y1 << 4) | (line->packed_y_color.fields.y1_hi & 0xF));
            {
                u32 word = line->packed_y_color.word;
                u32 y2_bits = ((u32)(s32)y2 ^ (word >> 8)) << 20;
                line->packed_y_color.word = (y2_bits >> 12) ^ word;
            }
            line->packed_y_color.fields.color = color;
        }
    }
    return 0;
}

s32 fxDrawLineInWindow(s16 x1, s16 y1, s16 x2, s16 y2, u8 color, s32 window_id) {
    s32 saved_window = gEngineStateVar_547;
    gEngineStateVar_547 = window_id;
    fxDrawLine(x1, y1, x2, y2, color);
    gEngineStateVar_547 = saved_window;
    return 0;
}

void fxSetClipWindow(s32 window_id) {
    gEngineStateVar_547 = window_id;
}

void fxTinyPrint(s16 x, s16 y, BytePtr text) {
    if (multiPlayerGame == 0U) {
        s32 screen_w = 0;
        s32 screen_h = 0;

        viGetCurrentSize(&screen_w, &screen_h);
        if ((x > 0) && (x <= (screen_w - 6)) && (y > 0) && (y <= (screen_h - 6))) {
            s32 *tiny_counts = jfgFxTinyPrintCounts();
            s32 entry_idx = tiny_counts[gEngineStateVar_546];

            if (entry_idx < JFG_FX_MAX_TINYPRINTS) {
                JfgTinyPrintEntry *entry = &jfgFxTinyPrintBuffer(gEngineStateVar_546)[entry_idx];
                s32 i;

                tiny_counts[gEngineStateVar_546] = entry_idx + 1;
                entry->x = x;
                entry->y = y;
                for (i = 0; i < JFG_FX_TINYPRINT_STR_LEN; i++) {
                    entry->text[i] = text[i];
                }
            }
        }
    }
}
