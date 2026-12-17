/* Debug/HUD fixed-point integer formatting, 3D projected line queuing, and RGBA5551 pixel color addition helpers. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b08.h"

s32 fxInttostr(BytePtr out_str, s32 value, s32 has_decimal) {
    s32 divisor = 1000000;
    s32 has_digits = 0;

    if (value < 0) {
        value = -value;
        *out_str++ = '-';
    }

    do {
        s32 digit = value / divisor;
        value %= divisor;

        if ((digit != 0) || (has_digits != 0) || (divisor == 100)) {
            *out_str++ = (u8)(digit + '0');
            has_digits = 1;
        }

        divisor /= 10;
        if (divisor == 10) {
            if (has_decimal != 0) {
                *out_str++ = '.';
            } else {
                divisor = 0;
            }
        }
    } while (divisor != 0);

    *out_str = '\0';
    return 0;
}

void fxDrawLine3DCoords(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, u8 color) {
    s32 active_buf = gEngineStateVar_546;
    s32 *line_counts = fxGetLineCounts();
    JfgFxLineBuffer *line_buffers = fxGetLineBuffers();
    f32 proj_x = 0.0f;
    f32 proj_y = 0.0f;
    s16 x1_screen;
    s16 y1_screen;
    s16 x2_screen;
    s16 y2_screen;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 line_idx;
    JfgFxLineEntry *entry;

    if (line_counts[active_buf] >= JFG_FX_MAX_LINES) {
        return;
    }
    if (camProjectPoint(x1, y1, z1, &proj_x, &proj_y, 1) == 0) {
        return;
    }
    x1_screen = (s16)(s32)proj_x;
    y1_screen = (s16)(s32)proj_y;

    if (camProjectPoint(x2, y2, z2, &proj_x, &proj_y, 1) == 0) {
        return;
    }
    x2_screen = (s16)(s32)proj_x;
    y2_screen = (s16)(s32)proj_y;

    viGetCurrentSize(&screen_w, &screen_h);
    if (ai_helper_17(&x1_screen, &y1_screen, &x2_screen, &y2_screen, 1, 1, screen_w - 2, screen_h - 2) == 0) {
        return;
    }
    if ((x1_screen == x2_screen) && (y1_screen == y2_screen)) {
        return;
    }

    active_buf = gEngineStateVar_546;
    line_idx = line_counts[active_buf];
    line_counts[active_buf] = line_idx + 1;

    entry = &line_buffers[active_buf].entries[line_idx];
    entry->x1 = x1_screen;
    entry->x2 = x2_screen;
    entry->packed_y_color = fxPackLineYColor(y1_screen, y2_screen, color);
}

void fxDrawLine3D(s32 z1_bits, f32 *x2_ptr, f32 *y2_ptr, s32 z2_bits, u8 color) {
    /* TODO: game_api.h omits (f32 x1, f32 y1) and mistypes (f32 z1, f32 x2, f32 y2, f32 z2) as (s32, f32 *, f32 *, s32); use fxDrawLine3DCoords once updated. */
    (void)z1_bits;
    (void)x2_ptr;
    (void)y2_ptr;
    (void)z2_bits;
    (void)color;
}

void PlotAddRGB(u16 *pixel, s8 delta_r, s8 delta_g, s8 delta_b) {
    u16 color = *pixel;
    s32 red = (((s32)color >> 11) & JFG_RGBA5551_MASK) + (s32)delta_r;
    s32 green = (((s32)color >> 6) & JFG_RGBA5551_MASK) + (s32)delta_g;
    s32 blue = (((s32)color >> 1) & JFG_RGBA5551_MASK) + (s32)delta_b;

    if (red >= JFG_RGBA5551_LIMIT) {
        red = JFG_RGBA5551_MAX;
    } else if (red < 0) {
        red = 0;
    }
    if (green >= JFG_RGBA5551_LIMIT) {
        green = JFG_RGBA5551_MAX;
    } else if (green < 0) {
        green = 0;
    }
    if (blue >= JFG_RGBA5551_LIMIT) {
        blue = JFG_RGBA5551_MAX;
    } else if (blue < 0) {
        blue = 0;
    }

    *pixel = (u16)(((u32)red << 11) | ((u32)green << 6) | ((u32)blue << 1) | 1U);
}

void PlotAddRG(u16 *pixel, s32 delta_r, s32 delta_g) {
    u16 color = *pixel;
    s32 red = (((s32)color >> 11) & JFG_RGBA5551_MASK) + (delta_r & 0xFF);
    s32 green = (((s32)color >> 6) & JFG_RGBA5551_MASK) + (delta_g & 0xFF);
    s32 blue = ((s32)color >> 1) & JFG_RGBA5551_MASK;

    if (red >= JFG_RGBA5551_LIMIT) {
        red = JFG_RGBA5551_MAX;
    }
    if (green >= JFG_RGBA5551_LIMIT) {
        green = JFG_RGBA5551_MAX;
    }

    *pixel = (u16)(((u32)red << 11) | ((u32)green << 6) | ((u32)blue << 1) | 1U);
}
