/* RCP checkerboard clear and textured 2D sprite tile display-list emitters. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b01.h"

static void rcpEmitCheckerPass(
    JfgGfxCommand **dl,
    u32 screen_w,
    u32 screen_h,
    u32 cell_w,
    u32 cell_h,
    u32 prim_rgba,
    u32 start_parity
) {
    u32 y = 0U;
    u32 row_parity = start_parity;

    rcpEmitCmd(dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, prim_rgba);

    if (screen_h == 0U) {
        return;
    }

    do {
        u32 x = row_parity * cell_w;

        if (x < screen_w) {
            u32 y_bottom = ((y + cell_h) & 0x3FFU) << 2;
            u32 y_top = (y & 0x3FFU) << 2;

            do {
                u32 x_right = ((x + cell_w) & 0x3FFU) << 14;
                u32 x_left = (x & 0x3FFU) << 14;

                rcpEmitCmd(dl, JFG_GFX_CMD_OP_FILLRECT | x_right | y_bottom, x_left | y_top);
                x += cell_w * 2U;
            } while (x < screen_w);
        }

        y += cell_h;
        row_parity ^= 1U;
    } while (y < screen_h);
}

static void rcpEmitSpriteTileCmds(
    JfgGfxCommand **dl,
    JfgTextureHeader *tex,
    s32 frame,
    s32 xl,
    s32 yl,
    s32 xh,
    s32 yh,
    s32 s_start,
    s32 t_start,
    s32 dsdx,
    s32 dtdy
) {
    JfgGfxCommand *tex_cmds = tex->dl_cmds;
    OpaquePtr tex_opaque = tex;
    OpaquePtr frame_ptr = texFrame(tex_opaque, frame);

    rcpEmitCmd(dl, tex_cmds[0].word0, rcpSegZeroAddr(frame_ptr));
    rcpEmitCmd(dl, rcpBuildTexDlCmdWord((s32)tex->cmd_count - 1), rcpSegZeroAddr(&tex_cmds[1]));
    rcpEmitCmd(
        dl,
        JFG_GFX_CMD_OP_TEXRECT | (((u32)xh & 0xFFFU) << 12) | ((u32)yh & 0xFFFU),
        (((u32)xl & 0xFFFU) << 12) | ((u32)yl & 0xFFFU)
    );
    rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT_COEFF, ((u32)s_start << 16) | ((u32)t_start & 0xFFFFU));
    rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT_FLIP, ((u32)dsdx << 16) | ((u32)dtdy & 0xFFFFU));
}

void rcpCheckClear(BytePtr *dl_cursor) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    u32 cell_w = (u32)gEngineStateVar_311;
    u32 cell_h = (u32)gEngineStateVar_312;
    u32 color_even = ((u32)gEngineStateVar_303 << 24) |
                     ((u32)gEngineStateVar_304 << 16) |
                     ((u32)gEngineStateVar_305 << 8) |
                     (u32)gEngineStateVar_306;
    u32 color_odd = ((u32)gEngineStateVar_307 << 24) |
                    ((u32)gEngineStateVar_308 << 16) |
                    ((u32)gEngineStateVar_309 << 8) |
                    (u32)gEngineStateVar_310;
    JfgGfxCommand *dl;

    viGetCurrentSize(&screen_w, &screen_h);
    dl = rcpGetDlCursor(dl_cursor);

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_294));
    rcpEmitCheckerPass(&dl, (u32)screen_w, (u32)screen_h, cell_w, cell_h, color_even, 0U);
    rcpEmitCheckerPass(&dl, (u32)screen_w, (u32)screen_h, cell_w, cell_h, color_odd, 1U);
    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);

    rcpSetDlCursor(dl_cursor, dl);
}

void rcpTileWrite(
    BytePtr *dl_cursor,
    BytePtr *tile_list_raw,
    s32 x,
    s32 y,
    u8 red,
    u8 green,
    u8 blue,
    u8 alpha
) {
    OpaquePtr list_opaque = tile_list_raw;
    JfgTileSpriteEntry *entry = list_opaque;
    JfgGfxCommand *dl = rcpGetDlCursor(dl_cursor);
    u32 prim_rgba = ((u32)red << 24) | ((u32)green << 16) | ((u32)blue << 8) | (u32)alpha;
    s32 base_x = x * 4;
    s32 base_y = y * 4;

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_295));
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, prim_rgba);

    while (entry->tex != NULL) {
        JfgTextureHeader *tex = entry->tex;
        s32 xl = ((s32)entry->offset_x * 4) + base_x;
        s32 yl = ((s32)entry->offset_y * 4) + base_y;
        s32 xh = ((s32)tex->width * 4) + xl;
        s32 yh = ((s32)tex->height * 4) + yl;

        if ((xh > 0) && (yh > 0)) {
            s32 s_start = 0;
            s32 t_start = 0;

            if (xl < 0) {
                s_start = -(xl * 8);
                xl = 0;
            }
            if (yl < 0) {
                t_start = -(yl * 8);
                yl = 0;
            }

            rcpEmitSpriteTileCmds(&dl, tex, entry->frame, xl, yl, xh, yh, s_start, t_start, 0x0400, 0x0400);
        }

        entry++;
    }

    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, 0xFFFFFFFFU);
    rcpSetDlCursor(dl_cursor, dl);
}

void rcpTileWriteX(
    BytePtr *dl_cursor,
    BytePtr *tile_list_raw,
    f32 x,
    f32 y,
    f32 scale_x,
    f32 scale_y,
    s32 color_rgba,
    s32 flags
) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    OpaquePtr list_opaque = tile_list_raw;
    JfgTileSpriteEntry *entry = list_opaque;
    JfgGfxCommand *dl = rcpGetDlCursor(dl_cursor);
    u32 mode_idx = (u32)flags & 0xFFU;
    OpaquePtr mode_table = (((u32)color_rgba & 0xFFU) == 0xFFU)
                               ? &gEngineDataVar_297
                               : &gEngineDataVar_298;
    JfgTileRenderMode *mode_entry = rcpGetTileModeEntry(mode_table, mode_idx);
    f32 scale_x4 = scale_x * 4.0f;
    f32 scale_y4 = scale_y * 4.0f;
    s32 base_x = (s32)(x * 4.0f);
    s32 base_y = (s32)(y * 4.0f);
    s32 flip_x = flags & JFG_TILE_FLAG_FLIP_X;
    s32 flip_y = flags & JFG_TILE_FLAG_FLIP_Y;

    viGetCurrentSize(&screen_w, &screen_h);
    screen_w *= 4;
    screen_h *= 4;

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_296));
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_TILE_MODE, rcpSegZeroAddr(mode_entry));
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, (u32)color_rgba);

    while (entry->tex != NULL) {
        JfgTextureHeader *tex = entry->tex;
        s32 xl;
        s32 yl;
        s32 xh = 0;
        s32 yh = 0;

        if (flip_x == 0) {
            xl = (s32)((f32)entry->offset_x * scale_x4) + base_x;
        } else {
            xh = base_x - (s32)((f32)entry->offset_x * scale_x4);
            xl = xh - (s32)((f32)(u32)tex->width * scale_x4);
        }

        if (flip_y == 0) {
            yl = (s32)((f32)entry->offset_y * scale_y4) + base_y;
        } else {
            yh = base_y - (s32)((f32)entry->offset_y * scale_y4);
            yl = yh - (s32)((f32)(u32)tex->height * scale_y4);
        }

        if ((xl < screen_w) && (yl < screen_h)) {
            if (flip_x == 0) {
                xh = (s32)((f32)(u32)tex->width * scale_x4) + xl;
            }
            if (flip_y == 0) {
                yh = (s32)((f32)(u32)tex->height * scale_y4) + yl;
            }

            if ((xh > 0) && (yh > 0) && (xl < xh) && (yl < yh)) {
                s32 max_s = (s32)tex->width - 1;
                s32 max_t = (s32)tex->height - 1;
                s32 s_start = 0;
                s32 t_start = 0;
                s32 dsdx = (s32)((u32)max_s << 12) / (xh - xl);
                s32 dtdy = (s32)((u32)max_t << 12) / (yh - yl);

                if (flip_x != 0) {
                    s_start = (s32)((u32)max_s << 5);
                    dsdx = -dsdx;
                }
                if (flip_y != 0) {
                    t_start = (s32)((u32)max_t << 5);
                    dtdy = -dtdy;
                }
                if (xl < 0) {
                    s_start += ((-xl) * dsdx) >> 7;
                    xl = 0;
                }
                if (yl < 0) {
                    t_start += ((-yl) * dtdy) >> 7;
                    yl = 0;
                }

                rcpEmitSpriteTileCmds(&dl, tex, entry->frame, xl, yl, xh, yh, s_start, t_start, dsdx, dtdy);
            }
        }

        entry++;
    }

    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, 0xFFFFFFFFU);
    rcpSetDlCursor(dl_cursor, dl);
}
