/* HUD font window positioning, string width measurement, window sizing, and font selection. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b10.h"

void fontPrintWindowXY(s32 window_id, s16 x, s16 y, s32 text, s32 number) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();
    Wave2MemAiJfgFontWindow *win;
    BytePtr dl_cursor = NULL;

    if ((window_id >= 0) && (window_id < JFG_FONT_WINDOW_COUNT)) {
        win = &windows[window_id];
        if (x == JFG_FONT_COORD_CENTER) {
            win->cursor_x = (s16)(win->width >> 1);
        } else {
            win->cursor_x = x;
        }
        if (y == JFG_FONT_COORD_CENTER) {
            win->cursor_y = (s16)(win->height >> 1);
        } else {
            win->cursor_y = y;
        }
        /* game_api.h omits the leading dl_cursor parameter on fontPrintWindowXY. */
        ai_helper_22(&dl_cursor, win, text, number);
    }
}

s32 fontStringWidth(BytePtr text, s32 font_id, s32 convert) {
    Wave2MemAiJfgFontInfo *fonts = Font;
    Wave2MemAiJfgFontInfo *font = &fonts[font_id];
    const u8 *dx_table = jfgFontDxTable(font_id);
    BytePtr cursor = text;
    s32 total_width = 0;
    u8 ch;

    if (convert != 0) {
        BytePtr conv_buf = convertBuffer;

        fontConvertString(text, conv_buf);
        cursor = conv_buf;
    }

    ch = *cursor;
    while (ch != 0U) {
        u8 glyph_width = font->x_spacing;
        u8 is_escaped = (u8)(ch & JFG_FONT_ESCAPE_MARKER);

        cursor++;
        if (is_escaped != 0U) {
            u8 glyph_code = *cursor;

            cursor++;
            if ((glyph_code != 0U) && (glyph_code != JFG_FONT_ESCAPE_SPACE)) {
                glyph_width = dx_table[glyph_code];
            }
        }
        ch = *cursor;
        total_width += (s32)glyph_width;
    }

    return total_width;
}

void fontWindowSize(s32 window_id, s16 x1, s16 y1, s16 x2, s32 y2) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();
    Wave2MemAiJfgFontWindow *win;

    if ((window_id > 0) && (window_id < JFG_FONT_WINDOW_COUNT)) {
        win = &windows[window_id];
        win->cursor_x = 0;
        win->cursor_y = 0;

        if (x1 < x2) {
            win->x1 = x1;
            win->x2 = x2;
        } else {
            win->x2 = x1;
            win->x1 = x2;
        }

        if ((s32)y1 < y2) {
            win->y1 = y1;
            win->y2 = (s16)y2;
        } else {
            win->y2 = y1;
            win->y1 = (s16)y2;
        }

        win->width = (s16)((win->x2 - win->x1) + 1);
        win->height = (s16)((win->y2 - win->y1) + 1);
    }
}

void fontWindowUseFont(s32 window_id, s8 font_id) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();

    windows[window_id].font_id = (u8)font_id;
}
