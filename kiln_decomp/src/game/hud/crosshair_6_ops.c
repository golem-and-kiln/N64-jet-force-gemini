/* HUD font display-list template builder, ASCII-to-glyph string converter, word-wrap line splitter, and line spacing getter. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b10.h"

static void fontEmitTileLoadSequence(
    JfgGfxCommand **cursor,
    u32 timg_cmd,
    u32 load_tile_cmd,
    s32 texel_count_m1,
    u32 set_tile_cmd,
    u32 set_tile_word1,
    u32 tile_size_word1
) {
    s32 clamped_texels = (texel_count_m1 < JFG_FONT_MAX_LOAD_TEXELS) ? texel_count_m1 : JFG_FONT_MAX_LOAD_TEXELS;
    u32 load_block_word1 = (((u32)clamped_texels & 0xFFFU) << 12) | JFG_GFX_LOADBLOCK_TILE0_HI;

    jfgFontWriteGfxCmd(cursor, timg_cmd, cache);
    jfgFontWriteGfxCmd(cursor, load_tile_cmd, JFG_GFX_LOADTILE_WORD1);
    jfgFontWriteGfxCmd(cursor, JFG_GFX_RDPTILESYNC, 0U);
    jfgFontWriteGfxCmd(cursor, JFG_GFX_LOADBLOCK_BASE, load_block_word1);
    jfgFontWriteGfxCmd(cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgFontWriteGfxCmd(cursor, set_tile_cmd, set_tile_word1);
    jfgFontWriteGfxCmd(cursor, JFG_GFX_SETTILESIZE_BASE, tile_size_word1);
}

void fontCreateDisplayList(OpaquePtr font_raw) {
    Wave2MemAiJfgFontInfo *font = font_raw;
    OpaquePtr dl_raw = mmAlloc(JFG_FONT_DL_ALLOC_SIZE, JFG_FONT_DL_ALLOC_TAG);
    JfgGfxCommand *cursor = dl_raw;
    const void *trailer = &gEngineDataVar_468;
    s32 width;
    s32 height;
    u32 tile_size;

    font->dl_cmds = cursor;
    if (cursor == NULL) {
        return;
    }

    width = (s32)font->width;
    height = (s32)font->height;
    tile_size = ((((u32)(width - 1) * 4U) & 0xFFFU) << 12) | (((u32)(height - 1) * 4U) & 0xFFFU);

    switch (font->format) {
    case 0:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_RGBA16_32,
            JFG_GFX_LOADTILE_FMT_4,
            (((width * height) + 3) >> 2) - 1,
            (((((u32)((width >> 1) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_CI4),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        break;
    case 1:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_CI8,
            JFG_GFX_LOADTILE_FMT_8,
            (((width * height) + 1) >> 1) - 1,
            (((((u32)(width + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_CI8),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        break;
    case 2:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_RGBA32,
            JFG_GFX_LOADTILE_FMT_16,
            (width * height) - 1,
            (((((u32)((width * 2) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_RGBA32),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        break;
    case 3:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_RGBA16_32,
            JFG_GFX_LOADTILE_FMT_4,
            (width * height) - 1,
            (((((u32)((width * 2) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_RGBA16),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        break;
    case 4:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_RGBA16_32,
            JFG_GFX_LOADTILE_FMT_4,
            (width * height) - 1,
            (((((u32)((width * 2) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_RGBA16),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_IA4,
            JFG_GFX_LOADTILE_FMT_IA4_T1,
            (((width * height) + 3) >> 2) - 1,
            (((((u32)((width >> 1) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_IA4_T1),
            JFG_GFX_SETTILE_TILE1_WORD1,
            tile_size | 0x01000000U
        );
        trailer = &gEngineDataVar_469;
        break;
    case 5:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_IA4,
            JFG_GFX_LOADTILE_FMT_IA4,
            (((width * height) + 3) >> 2) - 1,
            (((((u32)((width >> 1) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_IA4),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        break;
    case 6:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_IA4,
            JFG_GFX_LOADTILE_FMT_IA4,
            (((width * height) + 1) >> 1) - 1,
            (((((u32)(width + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_IA8),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        break;
    case 7:
        fontEmitTileLoadSequence(
            &cursor,
            JFG_GFX_SETTIMG_IA4,
            JFG_GFX_LOADTILE_FMT_IA4,
            (((width * height) + 3) >> 2) - 1,
            (((((u32)((width >> 1) + 7) >> 3) & 0x1FFU) << 9) | JFG_GFX_SETTILE_IA4),
            JFG_GFX_SETTILE_TILE0_WORD1,
            tile_size
        );
        trailer = &gEngineDataVar_470;
        break;
    default:
        break;
    }

    jfgFontCopy2Gfx(cursor, trailer);
}

void fontConvertString(BytePtr src, BytePtr dst) {
    const u8 *ascii_map = jfgFontAsciiToGlyphMap();
    u8 ch;

    do {
        ch = *src;
        src++;
        if ((ch & JFG_FONT_ESCAPE_MARKER) != 0U) {
            *dst = ch;
            dst[1] = *src;
            src++;
            dst += 2;
        } else if (ch < JFG_FONT_ASCII_PRINTABLE_MIN) {
            *dst = ch;
            dst++;
        } else {
            *dst = JFG_FONT_ESCAPE_MARKER;
            dst[1] = ascii_map[ch - JFG_FONT_ASCII_PRINTABLE_MIN];
            dst += 2;
        }
    } while (ch != 0U);
}

OpaquePtr fontGetLine(s32 font_id, BytePtr text, s32 max_width, BytePtr *out_line_start) {
    Wave2MemAiJfgFontInfo *fonts = Font;
    const u8 *dx_table = NULL;
    BytePtr cursor = text;
    s32 line_width = 0;
    s32 is_first = 1;
    s32 exceeded = 0;
    s32 hit_nul = 0;

    while ((exceeded == 0) && (hit_nul == 0)) {
        BytePtr word_start = cursor;
        s32 word_width = 0;
        s32 found_glyph = 0;
        u8 ch;

        while ((found_glyph == 0) && (hit_nul == 0)) {
            ch = cursor[0];
            if ((ch == JFG_FONT_ESCAPE_MARKER) && (cursor[1] == JFG_FONT_ESCAPE_SPACE)) {
                cursor += 2;
                if (is_first == 0) {
                    word_width += (s32)fonts[font_id].x_spacing;
                }
            } else if (ch == 0U) {
                hit_nul = 1;
            } else if (ch != JFG_FONT_ESCAPE_MARKER) {
                cursor++;
            } else {
                found_glyph = 1;
            }
        }

        if (is_first != 0) {
            is_first = 0;
            if (hit_nul != 0) {
                return NULL;
            }
            *out_line_start = cursor;
        }

        ch = cursor[0];
        if (ch == JFG_FONT_ESCAPE_MARKER) {
            u8 glyph_code = cursor[1];

            if (glyph_code != JFG_FONT_ESCAPE_SPACE) {
                dx_table = jfgFontDxTable(font_id);
                do {
                    word_width += (s32)dx_table[glyph_code];
                    cursor += 2;
                    ch = cursor[0];
                    if (ch != JFG_FONT_ESCAPE_MARKER) {
                        break;
                    }
                    glyph_code = cursor[1];
                } while (glyph_code != JFG_FONT_ESCAPE_SPACE);
            }
        }

        line_width += word_width;
        if (line_width > max_width) {
            ch = *word_start;
            exceeded = 1;
            line_width -= word_width;
            cursor = word_start;
        }
        if (ch == 0U) {
            hit_nul = 1;
        }
    }

    if (cursor == *out_line_start) {
        return NULL;
    }

    return cursor;
}

u8 fontYSpacing(s32 font_id) {
    Wave2MemAiJfgFontInfo *fonts = Font;

    return fonts[font_id].y_spacing;
}
