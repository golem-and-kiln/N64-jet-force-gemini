/* Direct RGBA5551 framebuffer line highlighting, 7-segment digital glyphs, and digital HUD queue. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b04.h"

void ai_helper_18(u32 framebuffer_addr, s32 x0, s32 y0, s32 x1, s32 y1, s32 vertical) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    u16 *fb;
    u16 *px;
    u16 *px_next;
    u16 *px_prev;
    u16 *px_next2;
    s32 count;
    s32 step;

    viGetCurrentSize(&screen_w, &screen_h);

    if (((vertical == 0) && (x1 < x0)) || ((vertical != 0) && (y1 < y0))) {
        s32 tmp_x = x0;
        s32 tmp_y = y0;

        x0 = x1;
        y0 = y1;
        x1 = tmp_x;
        y1 = tmp_y;
    }

    fb = fxFramebufferU16(framebuffer_addr);
    px = &fb[(y0 * screen_w) + x0];

    if (vertical == 0) {
        px_next = px + screen_w;
        px_prev = px - screen_w;
        px_next2 = px_next + screen_w;
        count = (x1 - x0) + 1;
        step = 1;
        if (y0 < y1) {
            step += screen_w;
        }
        if (y1 < y0) {
            step -= screen_w;
        }
    } else {
        px_next = px + 1;
        px_prev = px - 1;
        px_next2 = px + 2;
        count = (y1 - y0) + 1;
        step = screen_w;
        if (x0 < x1) {
            step += 1;
        }
        if (x1 < x0) {
            step -= 1;
        }
    }

    while (count-- != 0) {
        *px_prev = *px_prev;
        px_prev += step;
        *px_next2 = *px_next2;
        px_next2 += step;

        *px = fxBoostRgba5551Channel(*px, JFG_RGBA5551_GREEN_MASK, JFG_LINE_GREEN_BOOST);
        px += step;
        *px_next = fxBoostRgba5551Channel(*px_next, JFG_RGBA5551_GREEN_MASK, JFG_LINE_GREEN_BOOST);
        px_next += step;
    }
}

void ai_helper_19(u32 framebuffer_addr, u8 glyph_mask, s32 pos_x, s32 pos_y, s32 is_red) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    u16 *fb;
    u16 *px;
    u32 chan_mask = JFG_RGBA5551_GREEN_MASK;
    s32 chan_shift = JFG_RGBA5551_GREEN_SHIFT;
    const s32 *rows = fxDigitalBitmapRows();
    s32 row;

    viGetCurrentSize(&screen_w, &screen_h);
    fb = fxFramebufferU16(framebuffer_addr);
    px = &fb[(pos_y * screen_w) + pos_x];

    if (is_red != 0) {
        chan_mask = JFG_RGBA5551_RED_MASK;
        chan_shift = JFG_RGBA5551_RED_SHIFT;
    }

    for (row = 0; row < JFG_DIGITAL_BITMAP_ROWS; row++) {
        s32 row_bits = rows[row];
        s32 col;

        for (col = 0; col < JFG_DIGITAL_GLYPH_COLS; col++) {
            s32 slot = row_bits & 7;

            row_bits >>= 3;
            if (slot != 0) {
                u32 delta = (((u32)glyph_mask & (1U << slot)) != 0U) ? JFG_GLYPH_BRIGHT_BOOST : JFG_GLYPH_DIM_BOOST;
                *px = fxBoostRgba5551Channel(*px, chan_mask, delta << chan_shift);
            }
            px++;
        }

        px += screen_w - JFG_DIGITAL_GLYPH_COLS;
    }
}

void ai_helper_20(s32 pos_x, s32 pos_y, s16 min_digits, s32 is_red) {
    /* TODO: game_api.h omits the 3rd integer value parameter passed in $a2 before min_digits. */
    char digit_buf[32];
    const u8 *glyphs = fxDigitalGlyphTable();
    s32 cur_x = pos_x;
    s32 len = 0;

    sprintf(digit_buf, fxDigitalFormatStr(), 0);
    len = (s32)strlen(digit_buf);

    if ((s32)min_digits >= len) {
        const char *cursor = digit_buf;

        do {
            u8 glyph = glyphs[JFG_DIGITAL_GLYPH_SPACE_IDX];

            if (len < (s32)min_digits) {
                len++;
            } else {
                u8 ch = (u8)*cursor++;

                if (ch == (u8)'-') {
                    glyph = glyphs[JFG_DIGITAL_GLYPH_MINUS_IDX];
                } else if ((ch >= (u8)'0') && (ch <= (u8)'9')) {
                    glyph = glyphs[ch - (u8)'0'];
                }
            }

            ai_helper_19(fxScreenToAddr(currentScreen), glyph, cur_x, pos_y, is_red);
            cur_x += JFG_DIGITAL_GLYPH_ADVANCE_X;
        } while (*cursor != '\0');
    }
}

s32 fxDrawDigitalNumber(s32 pos_x, s32 pos_y, s16 value, s32 min_digits, s32 is_red) {
    s32 slot = gEngineStateVar_546;
    s32 *counts = fxDigitalQueueCounts();
    s32 count = counts[slot];

    if (count < JFG_DIGITAL_QUEUE_CAP) {
        JfgDigitalDrawEntry *entry = &fxDigitalQueueSlot(slot)[count];
        u32 packed;

        counts[slot] = count + 1;
        entry->info.parts.y_packed = (s16)((pos_y * 0x10) | (entry->info.parts.y_packed & 0xF));
        packed = entry->info.packed;
        entry->info.packed = (((u32)((u32)min_digits ^ (packed >> 8)) << 20) >> 12) ^ packed;
        entry->value = value;
        entry->info.parts.op_flags = JFG_DIGITAL_CMD_NUMBER;
        entry->pos_x = (s16)pos_x;
        if (is_red != 0) {
            entry->info.parts.op_flags = (s8)(entry->info.parts.op_flags | JFG_DIGITAL_CMD_RED_FLAG);
        }
    }

    return 0;
}
