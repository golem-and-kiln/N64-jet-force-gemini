/* HUD font window colour/enable setters, pooled string insertion, number formatting, and window drawing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b10.h"

void fontWindowColour(s32 window_id, s8 r, s8 g, s8 b, s32 a) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();

    if ((window_id > 0) && (window_id < JFG_FONT_WINDOW_COUNT)) {
        Wave2MemAiJfgFontWindow *win = &windows[window_id];

        win->bg_r = (u8)r;
        win->bg_g = (u8)g;
        win->bg_b = (u8)b;
        win->bg_a = (u8)a;
    }
}

void fontWindowFontColour(s32 window_id, s8 r, s8 g, s8 b, s32 a, s32 flags) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();

    if ((window_id > 0) && (window_id < JFG_FONT_WINDOW_COUNT)) {
        Wave2MemAiJfgFontWindow *win = &windows[window_id];

        win->fg_r = (u8)r;
        win->fg_g = (u8)g;
        win->fg_b = (u8)b;
        win->fg_a = (u8)a;
        win->flags_1C = (u8)flags;
    }
}

void fontWindowFontBackground(s32 window_id, s8 r, s8 g, s8 b, s32 a) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();

    if ((window_id > 0) && (window_id < JFG_FONT_WINDOW_COUNT)) {
        Wave2MemAiJfgFontWindow *win = &windows[window_id];

        win->shadow_r = (u8)r;
        win->shadow_g = (u8)g;
        win->shadow_b = (u8)b;
        win->shadow_a = (u8)a;
    }
}

OpaquePtr fontWindowAddStringXY(s32 window_id, s32 x, s32 y, s32 text_addr, s32 number, s32 flags) {
    JfgFontString *pool = jfgFontStrings();
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();
    Wave2MemAiJfgFontInfo *fonts = Font;
    JfgFontString *free_str = NULL;
    Wave2MemAiJfgFontWindow *win;
    JfgFontString **prev_next;
    JfgFontString *cur;
    BytePtr text_ptr;
    u8 font_id;
    s32 i;

    if (text_addr == 0) {
        return NULL;
    }

    for (i = 0; (i < JFG_FONT_STRING_POOL_COUNT) && (free_str == NULL); i++) {
        if (pool[i].param == JFG_FONT_STRING_FREE) {
            free_str = &pool[i];
        }
    }

    if (free_str == NULL) {
        return NULL;
    }

    win = &windows[window_id];
    if (x == JFG_FONT_COORD_CENTER) {
        x = win->width >> 1;
    }
    if (y == JFG_FONT_COORD_CENTER) {
        y = win->height >> 1;
    }

    text_ptr = jfgFontTextFromAddr(text_addr);
    font_id = win->font_id;
    if (font_id != JFG_FONT_NONE) {
        Wave2MemAiJfgFontInfo *font = &fonts[font_id];

        if ((flags & (JFG_FONT_ALIGN_RIGHT | JFG_FONT_ALIGN_HCENTER)) != 0) {
            BytePtr comb_buf = combineBuffer;
            s32 str_width;

            ai_helper_24(text_ptr, comb_buf, number);
            str_width = fontStringWidth(comb_buf, (s32)win->font_id, 1);
            if ((flags & JFG_FONT_ALIGN_RIGHT) != 0) {
                x = (x - str_width) + 1;
            } else {
                x -= str_width >> 1;
            }
        }
        if ((flags & JFG_FONT_ALIGN_BOTTOM) != 0) {
            y = (y - (s32)font->height) + 1;
        }
        if ((flags & JFG_FONT_ALIGN_VCENTER) != 0) {
            y -= (s32)font->height >> 1;
        }
    }

    prev_next = &win->strings;
    cur = win->strings;
    while ((cur != NULL) && (number < (s32)cur->param)) {
        prev_next = &cur->next;
        cur = cur->next;
    }
    *prev_next = free_str;
    free_str->next = cur;

    free_str->param = (u8)number;
    free_str->text = text_ptr;
    free_str->x = (s16)x;
    free_str->y = (s16)y;
    free_str->offset_x = 0;
    free_str->offset_y = 0;
    free_str->fg_r = win->fg_r;
    free_str->fg_g = win->fg_g;
    free_str->fg_b = win->fg_b;
    free_str->fg_a = win->fg_a;
    free_str->shadow_r = win->shadow_r;
    free_str->shadow_g = win->shadow_g;
    free_str->shadow_b = win->shadow_b;
    free_str->shadow_a = win->shadow_a;
    free_str->flags_18 = win->flags_1C;
    free_str->font_id = win->font_id;
    free_str->flags_1A = win->flags_1E;

    return free_str;
}

void fontWindowFlushStrings(s32 window_id) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();
    Wave2MemAiJfgFontWindow *win = &windows[window_id];
    JfgFontString *cur = win->strings;

    if (cur != NULL) {
        while (cur != NULL) {
            cur->param = JFG_FONT_STRING_FREE;
            cur = cur->next;
        }
        win->strings = NULL;
    }
}

void fontWindowEnable(s32 window_id) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();

    windows[window_id].flags_1E |= JFG_FONT_WINDOW_ENABLED;
}

void fontWindowDisable(s32 window_id) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();

    windows[window_id].flags_1E &= (u16)(~JFG_FONT_WINDOW_ENABLED);
}

void fontStringAddNumber(BytePtr *dst_ptr, s32 value) {
    BytePtr out = *dst_ptr;
    const s32 *pow10 = jfgFontPow10Table();
    s32 started = 0;

    if (value < 0) {
        *out = '-';
        out++;
        value = -value;
    }

    while (*pow10 != 0) {
        s32 divisor = *pow10;
        u8 digit = '0';

        if (value >= divisor) {
            s32 quotient = value / divisor;

            started = 1;
            digit = (u8)((quotient + '0') & 0xFF);
            value -= quotient * divisor;
        }
        if (started != 0) {
            *out = digit;
            out++;
        }
        pow10++;
    }

    *out = (u8)(value + '0');
    *dst_ptr = out + 1;
}

void fontWindowsDraw(BytePtr *dl_cursor, s32 unused1, s32 unused2) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();
    s32 window_id;

    (void)unused1;
    (void)unused2;

    for (window_id = 1; window_id < JFG_FONT_WINDOW_COUNT; window_id++) {
        if ((windows[window_id].flags_1E & JFG_FONT_WINDOW_ENABLED) != 0U) {
            fontWindowDraw(dl_cursor, 0, 0, window_id);
        }
    }
}

void fontWindowDraw(BytePtr *dl_cursor, s32 unused1, s32 unused2, s32 window_id) {
    Wave2MemAiJfgFontWindow *windows = jfgFontWindows();
    Wave2MemAiJfgFontWindow *win = &windows[window_id];
    JfgFontString *str;

    (void)unused1;
    (void)unused2;

    if (win->bg_a != 0U) {
        u32 noise_color = ((u32)gEngineDataVar_471 << 24)
            | (((u32)gEngineDataVar_472 & 0xFFU) << 16)
            | (((u32)gEngineDataVar_473 & 0xFFU) << 8);
        u32 bg_color = ((u32)win->bg_r << 24)
            | ((u32)win->bg_g << 16)
            | ((u32)win->bg_b << 8)
            | (u32)win->bg_a;
        const JfgFontBgBand *band;
        s16 x1;
        s16 y1;
        s16 x2;
        s16 y2;

        jfgFontEmitGfx(dl_cursor, JFG_GFX_DL_CALL, jfgFontAddressU32(&gEngineDataVar_467));
        jfgFontEmitGfx(dl_cursor, JFG_GFX_SETPRIMCOLOR, noise_color);
        jfgFontEmitGfx(dl_cursor, JFG_GFX_COPY_CMDS_2, jfgFontKseg0ToPhys(jfgFontBgGfxBlock()->bg_rect));
        jfgFontEmitGfx(dl_cursor, JFG_GFX_SETENVCOLOR, 0U);

        x1 = win->x1;
        y1 = win->y1;
        x2 = win->x2;
        y2 = win->y2;
        if (((x2 - x1) < 10) || ((y2 - y1) < 10)) {
            ai_helper_23(dl_cursor, (u32)(x1 - 2), (u32)(y1 - 2), x2 + 2, y2 + 2);
        } else {
            ai_helper_23(dl_cursor, (u32)(x1 - 2), (u32)(y1 + 2), x1 + 2, y2 - 2);
            ai_helper_23(dl_cursor, (u32)(x1 - 2), (u32)(y1 - 2), x2 + 2, y1 + 2);
            ai_helper_23(dl_cursor, (u32)(x2 - 2), (u32)(y1 + 2), x2 + 2, y2 - 2);
            ai_helper_23(dl_cursor, (u32)(x1 - 2), (u32)(y2 - 2), x2 + 2, y2 + 2);
        }

        jfgFontEmitGfx(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
        jfgFontEmitGfx(dl_cursor, JFG_GFX_SETENVCOLOR, bg_color);

        band = jfgFontBgBands();
        while (band->x_offset >= 0) {
            s32 band_y1 = (band->y1_anchor != 0) ? (win->y2 + band->y1_offset) : (win->y1 + band->y1_offset);
            s32 band_y2 = (band->y2_anchor != 0) ? (win->y2 + band->y2_offset) : (win->y1 + band->y2_offset);

            ai_helper_23(
                dl_cursor,
                (u32)(band->x_offset + win->x1),
                (u32)band_y1,
                win->x2 - band->x_offset,
                band_y2
            );
            band++;
        }

        jfgFontEmitGfx(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    }

    str = win->strings;
    while (str != NULL) {
        BytePtr comb_buf = combineBuffer;

        win->cursor_x = (s16)(str->x + str->offset_x);
        win->cursor_y = (s16)(str->y + str->offset_y);
        win->fg_r = str->fg_r;
        win->fg_g = str->fg_g;
        win->fg_b = str->fg_b;
        win->fg_a = str->fg_a;
        win->shadow_r = str->shadow_r;
        win->shadow_g = str->shadow_g;
        win->shadow_b = str->shadow_b;
        win->shadow_a = str->shadow_a;
        win->flags_1C = str->flags_18;
        win->font_id = str->font_id;

        ai_helper_24(str->text, comb_buf, (s32)str->param);
        jfgFontPrintCombined(dl_cursor, win);
        str = str->next;
    }
}
