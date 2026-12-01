/* Screen-space software line, reticle pattern, digital number, and tiny-font rasterizer (fxOutputLines). */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b06.h"

static void fxPlotBrushPoint(u16 *pixel_ptr, s32 screen_w, s32 mode, s8 add_r, s8 add_g) {
    switch (mode) {
        case JFG_FX_LINE_BRUSH3: {
            u16 *row_above = pixel_ptr - screen_w;
            u16 *row_below = pixel_ptr + screen_w;
            s32 r1 = add_r & 0xFF;
            s32 g1 = add_g & 0xFF;
            s32 r2 = (add_r * 2) & 0xFF;
            s32 g2 = (add_g * 2) & 0xFF;
            s32 r4 = (add_r * 4) & 0xFF;
            s32 g4 = (add_g * 4) & 0xFF;

            PlotAddRG(row_above - 1, r1, g1);
            PlotAddRG(row_above, r2, g2);
            PlotAddRG(row_above + 1, r1, g1);
            PlotAddRG(pixel_ptr - 1, r2, g2);
            PlotAddRG(pixel_ptr, r4, g4);
            PlotAddRG(pixel_ptr + 1, r2, g2);
            PlotAddRG(row_below - 1, r1, g1);
            PlotAddRG(row_below, r2, g2);
            PlotAddRG(row_below + 1, r1, g1);
            break;
        }

        case JFG_FX_LINE_SHADED_GREEN_WHITE:
            PlotAddRG(pixel_ptr - screen_w, 0, 0x10);
            PlotAddRG(pixel_ptr - 1, 0, 0x10);
            PlotAddRG(pixel_ptr, 0, 0x10);
            PlotAddRG(pixel_ptr + 1, 0, 0x10);
            PlotAddRGB(pixel_ptr + screen_w, 0x10, 0x10, 0x10);
            break;

        case JFG_FX_LINE_SHADED_GREEN_DARK:
            PlotAddRG(pixel_ptr - screen_w, 0, 0x10);
            PlotAddRG(pixel_ptr - 1, 0, 0x10);
            PlotAddRG(pixel_ptr, 0, 0x10);
            PlotAddRG(pixel_ptr + 1, 0, 0x10);
            PlotAddRGB(pixel_ptr + screen_w, -0x10, -0x10, -0x10);
            break;

        case JFG_FX_LINE_SHADED_RED_WHITE:
            PlotAddRG(pixel_ptr - screen_w, 0x10, 0);
            PlotAddRG(pixel_ptr - 1, 0x10, 0);
            PlotAddRG(pixel_ptr, 0x10, 0);
            PlotAddRG(pixel_ptr + 1, 0x10, 0);
            PlotAddRGB(pixel_ptr + screen_w, 0x10, 0x10, 0x10);
            break;

        case JFG_FX_LINE_SHADED_RED_DARK:
            PlotAddRG(pixel_ptr - screen_w, 0x10, 0);
            PlotAddRG(pixel_ptr - 1, 0x10, 0);
            PlotAddRG(pixel_ptr, 0x10, 0);
            PlotAddRG(pixel_ptr + 1, 0x10, 0);
            PlotAddRGB(pixel_ptr + screen_w, -0x10, -0x10, -0x10);
            break;

        case JFG_FX_LINE_SHADED_BLUE_WHITE:
            PlotAddRGB(pixel_ptr - screen_w, 0, 0, 0x10);
            PlotAddRGB(pixel_ptr - 1, 0, 0, 0x10);
            PlotAddRGB(pixel_ptr, 0, 0, 0x10);
            PlotAddRGB(pixel_ptr + 1, 0, 0, 0x10);
            PlotAddRGB(pixel_ptr + screen_w, 0x10, 0x10, 0x10);
            break;

        default:
            break;
    }
}

static void fxDrawBresenhamLine(
    const JfgFxLineEntry *line_entry,
    u16 *pixel_ptr,
    s32 screen_w,
    s32 x0,
    s32 y0,
    s32 y1,
    s8 add_r,
    s8 add_g
) {
    s32 dx = x0 - (s32)line_entry->x1;
    s32 dy = y0 - y1;
    s32 abs_dx = ABS(dx);
    s32 abs_dy = ABS(dy);
    s32 prev_coord = -1;
    s32 step_count;
    s32 accum;
    s32 slope;
    s32 major_step;
    s32 minor_step;
    s32 i;

    if (abs_dy < abs_dx) {
        step_count = abs_dx;
        accum = (s32)((u32)y0 << 16);
        slope = (s32)((u32)dy << 16) / abs_dx;
        major_step = (dx >= 0) ? -1 : 1;
        minor_step = (dy >= 0) ? -screen_w : screen_w;
    } else {
        step_count = abs_dy;
        accum = (s32)((u32)x0 << 16);
        slope = (abs_dy != 0) ? ((s32)((u32)dx << 16) / abs_dy) : 0;
        major_step = (dy >= 0) ? -screen_w : screen_w;
        minor_step = (dx >= 0) ? -1 : 1;
    }

    for (i = 0; i < step_count; i++) {
        s32 brush_mode = line_entry->y_info.parts.mode_flags & JFG_FX_LINE_MODE_MASK;
        s32 new_coord;

        if ((brush_mode >= JFG_FX_LINE_BRUSH3) && (brush_mode <= JFG_FX_LINE_SHADED_BLUE_WHITE)) {
            fxPlotBrushPoint(pixel_ptr, screen_w, brush_mode, add_r, add_g);
        }

        accum = (s32)((u32)accum + (u32)slope);
        new_coord = accum >> 16;
        pixel_ptr += major_step;
        if (prev_coord != new_coord) {
            prev_coord = new_coord;
            pixel_ptr += minor_step;
        }
    }
}

static void fxDrawSteppedDiagonal(
    const JfgFxLineEntry *line_entry,
    u16 *pixel_ptr,
    u16 *screen_pixels,
    s32 screen_w,
    s32 x0,
    s32 y0,
    s32 y1,
    s8 add_r,
    s8 add_g
) {
    s32 x1 = (s32)line_entry->x1;
    s32 step_count;
    s32 step_x;
    s32 step_y;
    s32 step_total;
    s32 i;

    if (x0 < x1) {
        step_count = x1 - x0;
        step_x = 1;
    } else {
        step_count = x0 - x1;
        step_x = -1;
    }

    step_y = (y0 < y1) ? screen_w : -screen_w;
    step_total = step_x + step_y;

    for (i = 0; i < step_count; i++) {
        if (pixel_ptr < screen_pixels) {
            break;
        }
        PlotAddRG(pixel_ptr, add_r & 0xFF, add_g & 0xFF);
        pixel_ptr += step_total;
    }
}

static void fxDrawAxisLine(
    const JfgFxLineEntry *line_entry,
    u16 *pixel_ptr,
    s32 screen_w,
    s32 x0,
    s32 y0,
    s32 y1,
    s8 add_r,
    s8 add_g
) {
    s32 r_val = add_r & 0xFF;
    s32 g_val = add_g & 0xFF;

    if (y1 == y0) {
        s32 span = ((s32)line_entry->x1 - x0) + 1;
        s32 i;

        for (i = 0; i < span; i++) {
            PlotAddRG(pixel_ptr, r_val, g_val);
            pixel_ptr += 1;
        }
    } else if ((s32)line_entry->x1 == x0) {
        s32 span = (y1 - y0) + 1;
        s32 i;

        for (i = 0; i < span; i++) {
            PlotAddRG(pixel_ptr, r_val, g_val);
            pixel_ptr += screen_w;
        }
    }
}

static void fxDrawHorizontalBar3(
    const JfgFxLineEntry *line_entry,
    u16 *pixel_ptr,
    s32 screen_w,
    s32 x0,
    s8 add_r,
    s8 add_g
) {
    s32 span = ((s32)line_entry->x1 - x0) + 1;
    s32 r_val = add_r & 0xFF;
    s32 g_val = add_g & 0xFF;
    s32 i;

    for (i = 0; i < span; i++) {
        PlotAddRG(pixel_ptr - screen_w, r_val, g_val);
        PlotAddRG(pixel_ptr, r_val, g_val);
        PlotAddRG(pixel_ptr + screen_w, r_val, g_val);
        pixel_ptr += 1;
    }
}

static void fxDrawPatternPoints(
    const JfgFxLineEntry *line_entry,
    const JfgFxPatternPoint *pattern_pts,
    s32 point_count,
    u16 *pixel_ptr,
    s32 screen_w,
    s8 add_r,
    s8 add_g
) {
    s32 r_val = add_r & 0xFF;
    s32 g_val = add_g & 0xFF;
    s32 flip_x = (line_entry->y_info.parts.mode_flags & JFG_FX_LINE_FLAG_FLIP_PATTERN_X) != 0;
    s32 i;

    for (i = 0; i < point_count; i++) {
        s32 dx = (s32)pattern_pts[i].dx;
        s32 dy = (s32)pattern_pts[i].dy;

        if (flip_x) {
            dx = -dx;
        }
        PlotAddRG(pixel_ptr + (dy * screen_w) + dx, r_val, g_val);
    }
}

static void fxOutputSingleLine(
    const JfgFxLineEntry *line_entry,
    u16 *screen_pixels,
    s32 screen_w,
    s8 *add_r_out,
    s8 *add_g_out
) {
    s8 flags_byte = line_entry->y_info.parts.mode_flags;
    s32 mode = flags_byte & JFG_FX_LINE_MODE_MASK;
    s32 y_packed = line_entry->y_info.y_packed;
    s32 y0 = y_packed >> 20;
    s32 y1 = (s32)((u32)y_packed << 12) >> 20;
    s32 x0 = (s32)line_entry->x0;
    u16 *pixel_ptr;
    const JfgFxPatternPoint *pattern_pts = NULL;
    s32 pattern_len = 0;
    s8 add_r = 0;
    s8 add_g = 8;

    if (mode == JFG_FX_LINE_DIGITAL_NUM) {
        ai_helper_20(x0, y0, line_entry->x1, y1);
        return;
    }

    if ((mode == JFG_FX_LINE_AA_D) || (mode == JFG_FX_LINE_AA_C)) {
        s32 is_mode_d = (mode == JFG_FX_LINE_AA_D) ? 1 : 0;
        ai_helper_18(fxScreenHandleU32(), x0, y0, (s32)line_entry->x1, y1, is_mode_d);
        return;
    }

    pixel_ptr = &screen_pixels[(y0 * screen_w) + x0];

    if ((flags_byte & JFG_FX_LINE_FLAG_RED_HIGHLIGHT) != 0) {
        add_r = 0x18;
        add_g = 0;
    }

    if ((flags_byte & JFG_FX_LINE_FLAG_DOUBLE_GREEN) != 0) {
        add_g = (s8)(add_g * 2);
    } else if ((flags_byte & JFG_FX_LINE_FLAG_DIM_GREEN) != 0) {
        add_g = 6;
    }

    *add_r_out = add_r;
    *add_g_out = add_g;

    switch (mode) {
        case JFG_FX_LINE_AXIS:
            fxDrawAxisLine(line_entry, pixel_ptr, screen_w, x0, y0, y1, add_r, add_g);
            break;

        case JFG_FX_LINE_HBAR3:
            fxDrawHorizontalBar3(line_entry, pixel_ptr, screen_w, x0, add_r, add_g);
            break;

        case JFG_FX_LINE_DIAG:
            fxDrawSteppedDiagonal(line_entry, pixel_ptr, screen_pixels, screen_w, x0, y0, y1, add_r, add_g);
            break;

        case JFG_FX_LINE_BRUSH3:
        case JFG_FX_LINE_SHADED_GREEN_WHITE:
        case JFG_FX_LINE_SHADED_GREEN_DARK:
        case JFG_FX_LINE_SHADED_RED_WHITE:
        case JFG_FX_LINE_SHADED_RED_DARK:
        case JFG_FX_LINE_SHADED_BLUE_WHITE:
            fxDrawBresenhamLine(line_entry, pixel_ptr, screen_w, x0, y0, y1, add_r, add_g);
            break;

        case JFG_FX_LINE_PATTERN_A:
            pattern_len = JFG_FX_PATTERN_A_LEN;
            pattern_pts = fxPatternTablePtr(&gEngineDataVar_443);
            break;

        case JFG_FX_LINE_PATTERN_B:
            pattern_len = JFG_FX_PATTERN_B_LEN;
            pattern_pts = fxPatternTablePtr(&gEngineDataVar_444);
            break;

        case JFG_FX_LINE_PATTERN_C:
            pattern_len = JFG_FX_PATTERN_C_LEN;
            pattern_pts = fxPatternTablePtr(&gEngineDataVar_445);
            break;

        case JFG_FX_LINE_PATTERN_D:
            pattern_len = JFG_FX_PATTERN_D_LEN;
            pattern_pts = fxPatternTablePtr(&gEngineDataVar_446);
            break;

        default:
            break;
    }

    if ((pattern_pts != NULL) && (pattern_len != 0)) {
        fxDrawPatternPoints(line_entry, pattern_pts, pattern_len, pixel_ptr, screen_w, add_r, add_g);
    }
}

static u8 fxMapTinyCharToGlyph(u8 ch) {
    switch (ch) {
        case '#':
            return JFG_FX_GLYPH_HASH;
        case '-':
            return JFG_FX_GLYPH_MINUS;
        case '.':
            return JFG_FX_GLYPH_DOT;
        case 'C':
            return JFG_FX_GLYPH_C;
        case 'K':
            return JFG_FX_GLYPH_K;
        case 'L':
            return JFG_FX_GLYPH_L;
        case 'O':
            return JFG_FX_GLYPH_O;
        default:
            return (u8)(ch - '0');
    }
}

static void fxOutputTinyTextEntry(
    const JfgFxTinyTextEntry *text_entry,
    u16 *screen_pixels,
    s32 screen_w,
    s8 add_r,
    s8 add_g
) {
    const u8 *glyph_widths = fxTinyFontWidthsPtr();
    const u16 *glyph_offsets = fxTinyFontOffsetsPtr();
    const u8 *font_bitmap = fxTinyFontBitmapPtr();
    const u8 *str_ptr = &text_entry->text[1];
    u16 *pixel_ptr = &screen_pixels[((s32)text_entry->y * screen_w) + (s32)text_entry->x];
    u8 ch = text_entry->text[0];
    s32 char_idx;

    if (ch == 0) {
        return;
    }

    for (char_idx = 0; char_idx < JFG_FX_TINY_TEXT_MAX_CHARS; char_idx++) {
        u16 *char_origin = pixel_ptr;
        u8 glyph_idx = fxMapTinyCharToGlyph(ch);
        u8 glyph_w = glyph_widths[glyph_idx];
        const u8 *glyph_data = &font_bitmap[glyph_offsets[glyph_idx]];
        s32 row_stride = screen_w - (s32)glyph_w;
        s32 row;

        for (row = 0; row < JFG_FX_TINY_FONT_HEIGHT; row++) {
            s32 col;

            for (col = 0; col < (s32)glyph_w; col++) {
                u8 shift = *glyph_data;
                glyph_data += 1;
                if (shift != 0) {
                    PlotAddRG(pixel_ptr, (add_r >> shift) & 0xFF, (add_g >> shift) & 0xFF);
                }
                pixel_ptr += 1;
            }
            pixel_ptr += row_stride;
        }

        pixel_ptr = char_origin + glyph_w + 1;
        if (glyph_idx == JFG_FX_GLYPH_HASH) {
            pixel_ptr -= 1;
        }

        if (char_idx == (JFG_FX_TINY_TEXT_MAX_CHARS - 1)) {
            break;
        }
        ch = *str_ptr;
        str_ptr += 1;
        if (ch == 0) {
            break;
        }
    }
}

void fxOutputLines(void) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 buf_idx;
    s32 *line_count_ptr;
    s32 *tiny_count_ptr;
    s32 line_count;
    s32 tiny_count;
    JfgFxLineBank *line_bank;
    JfgFxTinyTextBank *tiny_bank;
    u16 *screen_pixels;
    s8 add_r = 0;
    s8 add_g = 8;
    s32 i;

    viGetCurrentSize(&screen_w, &screen_h);
    buf_idx = gEngineStateVar_546 ^ 1;
    gEngineStateVar_546 = buf_idx;

    line_count_ptr = fxLineCountPtr(buf_idx);
    line_count = *line_count_ptr;
    line_bank = fxLineBankPtr(buf_idx);
    screen_pixels = fxCurrentScreenPixels();

    for (i = 0; i < line_count; i++) {
        fxOutputSingleLine(&line_bank->entries[i], screen_pixels, screen_w, &add_r, &add_g);
    }

    *line_count_ptr = 0;
    add_r = (s8)(add_r * 2);
    add_g = (s8)(add_g * 2);

    tiny_count_ptr = fxTinyTextCountPtr(buf_idx);
    tiny_count = *tiny_count_ptr;
    tiny_bank = fxTinyTextBankPtr(buf_idx);

    for (i = 0; i < tiny_count; i++) {
        fxOutputTinyTextEntry(&tiny_bank->entries[i], screen_pixels, screen_w, add_r, add_g);
    }

    *tiny_count_ptr = 0;
}
