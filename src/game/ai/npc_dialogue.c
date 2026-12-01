/* Text window rendering, glyph cache management, and RZIP decompression helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b07.h"

static JfgGfxCommand *emitPipeSyncAndPrimColor(JfgGfxCommand *dl, u32 rgba) {
    dl[0].word0 = JFG_GFX_RDPPIPESYNC;
    dl[0].word1 = 0U;
    dl[1].word0 = JFG_GFX_CMD_SETPRIMCOLOR;
    dl[1].word1 = rgba;
    return dl + 2;
}

static u32 packWindowRgba(u8 r, u8 g, u8 b, u8 a) {
    return ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
}

void ai_helper_22(BytePtr *dl_cursor_ptr, OpaquePtr win_raw, s32 text_str_addr, s32 align_flags) {
    JfgTextWindow *win = win_raw;
    JfgTextWindow *root_win = jfgRootTextWindow();
    JfgFontInfo *fonts = Font;
    BytePtr print_buf = printBuffer;
    OpaquePtr dl_start_raw;
    JfgGfxCommand *dl;
    JfgGfxCommand *init_dl;
    u8 saved_font;
    JfgFontInfo *font;
    s16 cur_x;
    s16 cur_y;
    s32 str_width;
    s32 color_overridden;
    BytePtr text_cursor;
    u32 fg_rgba;

    if (text_str_addr == 0) {
        return;
    }

    dl_start_raw = *dl_cursor_ptr;
    dl = dl_start_raw;
    fontConvertString(jfgAddrToBytePtr((u32)text_str_addr), print_buf);

    saved_font = fontInUse;
    fontInUse = win->font_id;
    font = &fonts[win->font_id];

    init_dl = dl_start_raw;
    *dl_cursor_ptr += sizeof(JfgGfxCommand);
    init_dl->word0 = JFG_GFX_CMD_DL;
    init_dl->word1 = jfgAddressU32(&gEngineDataVar_467);

    if (win != root_win) {
        s16 clip_x1 = win->left;
        s16 clip_y1 = win->top;
        s16 clip_x2 = win->right;
        s16 clip_y2 = win->bottom;

        if ((root_win->right < clip_x1) || (gEngineStateVar_548 < clip_y1) || (clip_x2 < 0) || (clip_y2 < 0)) {
            return;
        }
        if (clip_x1 < 0) {
            clip_x1 = 0;
        }
        if (clip_y1 < 0) {
            clip_y1 = 0;
        }
        if (root_win->right < clip_x2) {
            clip_x2 = root_win->right;
        }
        if (gEngineStateVar_548 < clip_y2) {
            clip_y2 = gEngineStateVar_548;
        }

        dl->word0 = JFG_GFX_CMD_SETSCISSOR
                  | (((u32)(s32)((f32)clip_x1 * 4.0f) & 0xFFFU) << 12)
                  | ((u32)(s32)((f32)clip_y1 * 4.0f) & 0xFFFU);
        dl->word1 = (((u32)(s32)((f32)clip_x2 * 4.0f) & 0xFFFU) << 12)
                  | ((u32)(s32)((f32)clip_y2 * 4.0f) & 0xFFFU);
        dl++;
    }

    cur_x = win->cursor_x;
    cur_y = win->cursor_y;
    str_width = -1;

    if ((align_flags & (JFG_FONT_ALIGN_RIGHT | JFG_FONT_ALIGN_HCENTER)) != 0) {
        str_width = fontStringWidth(print_buf, win->font_id, 0);
        if ((align_flags & JFG_FONT_ALIGN_RIGHT) != 0) {
            cur_x = (s16)((cur_x - str_width) + 1);
        } else {
            cur_x = (s16)(cur_x - (str_width >> 1));
        }
    }
    if ((align_flags & JFG_FONT_ALIGN_BOTTOM) != 0) {
        cur_y = (s16)((cur_y - (s32)font->height) + 1);
    }
    if ((align_flags & JFG_FONT_ALIGN_VCENTER) != 0) {
        cur_y = (s16)(cur_y - ((s32)font->height >> 1));
    }

    if (win->shadow_a != 0U) {
        const JfgFontBgGfxBlock *bg_block = jfgFontBgGfxBlock();
        u32 x2_rect;
        u32 y2_rect;
        u32 x1_rect;
        u32 y1_rect;

        dl->word0 = JFG_GFX_CMD_SETPRIMCOLOR;
        dl->word1 = packWindowRgba(win->shadow_r, win->shadow_g, win->shadow_b, win->shadow_a);
        dl++;

        if (str_width == -1) {
            str_width = fontStringWidth(print_buf, win->font_id, 0);
        }

        dl[0].word0 = JFG_GFX_CMD_SETENVCOLOR;
        dl[0].word1 = ((u32)gEngineDataVar_471 << 24)
                    | (((u32)gEngineDataVar_472 & 0xFFU) << 16)
                    | (((u32)gEngineDataVar_473 & 0xFFU) << 8);
        dl[1].word0 = JFG_GFX_CMD_FONT_BG_RECT;
        dl[1].word1 = jfgKseg0ToPhys(bg_block->bg_rect);

        x2_rect = (u32)(win->left + cur_x + str_width) & 0x3FFU;
        y2_rect = (u32)((s32)font->height + cur_y + win->top) & 0x3FFU;
        x1_rect = (u32)(win->left + cur_x) & 0x3FFU;
        y1_rect = (u32)(cur_y + win->top) & 0x3FFU;

        dl[2].word0 = JFG_GFX_CMD_FILLRECT | (x2_rect << 14) | (y2_rect << 2);
        dl[2].word1 = (x1_rect << 14) | (y1_rect << 2);
        dl[3].word0 = JFG_GFX_RDPPIPESYNC;
        dl[3].word1 = 0U;
        dl += 4;
    }

    fg_rgba = packWindowRgba(win->fg_r, win->fg_g, win->fg_b, win->fg_a);
    dl[0].word0 = JFG_GFX_CMD_SETENVCOLOR;
    dl[0].word1 = (u32)win->env_alpha | ~0xFFU;
    dl[1].word0 = JFG_GFX_CMD_SETPRIMCOLOR;
    dl[1].word1 = fg_rgba;
    dl += 2;

    text_cursor = print_buf;
    color_overridden = 0;

    while ((*text_cursor != 0U) && (cur_y <= win->bottom)) {
        u8 ch = *text_cursor++;

        if ((ch & 0x80U) != 0U) {
            u8 esc_code = *text_cursor++;
            u8 advance;

            if ((esc_code == JFG_FONT_ESC_SPACE) || (esc_code == JFG_FONT_ESC_SPACE_ALT)) {
                advance = font->x_spacing;
            } else {
                const u8 *dx_table = jfgDxTableForFont(fontInUse);
                s32 draw_x;
                s32 draw_y;

                if (buttonMode != 0U) {
                    if (esc_code == JFG_FONT_ESC_COLOR_CYAN) {
                        dl = emitPipeSyncAndPrimColor(dl, JFG_FONT_COLOR_CYAN_RGBA);
                        color_overridden = 1;
                    } else if (esc_code == JFG_FONT_ESC_COLOR_MAG) {
                        dl = emitPipeSyncAndPrimColor(dl, JFG_FONT_COLOR_MAGENTA_RGBA);
                        color_overridden = 1;
                    } else if ((esc_code >= JFG_FONT_ESC_BTN_MIN) && (esc_code < JFG_FONT_ESC_BTN_MAX_EX)) {
                        dl = emitPipeSyncAndPrimColor(dl, JFG_FONT_COLOR_YELLOW_RGBA);
                        color_overridden = 1;
                    } else if (color_overridden != 0) {
                        dl = emitPipeSyncAndPrimColor(dl, fg_rgba);
                        color_overridden = 0;
                    }
                }

                draw_x = win->left + cur_x;
                draw_y = win->top + cur_y;
                advance = dx_table[esc_code];

                if (((draw_x + (s32)font->width) > 0)
                    && ((draw_y + (s32)font->height) > 0)
                    && (draw_x < win->right)
                    && (draw_y < win->bottom)) {
                    OpaquePtr glyph_raw = ai_helper_25(esc_code);
                    JfgGlyphCacheLine *glyph = glyph_raw;

                    if (glyph != NULL) {
                        s32 x4 = draw_x * 4;
                        s32 y4 = ((s32)glyph->v0 + draw_y) * 4;
                        s32 x2_4 = (((s32)glyph->u1 - (s32)glyph->u0) * 4) + x4;
                        s32 y2_4 = (((s32)glyph->v1 - (s32)glyph->v0) * 4) + y4;

                        advance = glyph->advance_x;
                        if ((x2_4 > 0) && (y2_4 > 0)) {
                            s32 s_coord = (s32)glyph->u0 << 5;
                            s32 t_coord = (s32)glyph->v0 << 5;
                            const JfgGfxCommand *dl_tpl = font->dl_template;

                            if (x4 < 0) {
                                s_coord -= x4 * 8;
                                x4 = 0;
                            }
                            if (y4 < 0) {
                                t_coord -= y4 * 8;
                                y4 = 0;
                            }

                            dl->word0 = dl_tpl[0].word0;
                            dl->word1 = cache + glyph->tex_offset;
                            dl++;
                            dl_tpl++;

                            if (font->format == JFG_FONT_FORMAT_CI4) {
                                dl[0].word0 = JFG_GFX_CMD_FONT_TLUT;
                                dl[0].word1 = jfgKseg0ToPhys(dl_tpl);
                                dl[1].word0 = dl_tpl[6].word0;
                                dl[1].word1 = cache + glyph->pal_offset;
                                dl += 2;
                                dl_tpl += 7;
                            }

                            dl[0].word0 = JFG_GFX_CMD_FONT_TILE;
                            dl[0].word1 = jfgKseg0ToPhys(dl_tpl);
                            dl[1].word0 = 0xE4000000U | (((u32)x2_4 & 0xFFFU) << 12) | ((u32)y2_4 & 0xFFFU);
                            dl[1].word1 = (((u32)x4 & 0xFFFU) << 12) | ((u32)y4 & 0xFFFU);
                            dl[2].word0 = JFG_GFX_CMD_RDPTILE_SCALE_BASE;
                            dl[2].word1 = ((u32)s_coord << 16) | ((u32)t_coord & 0xFFFFU);
                            dl[3].word0 = JFG_GFX_CMD_SETPRIMDEPTH_ZERO;
                            dl[3].word1 = JFG_GFX_CMD_SETPRIMDEPTH_VAL;
                            dl += 4;
                        }
                    }
                }
            }

            if ((squash != 0U) && (advance != 0U)) {
                advance--;
            }
            cur_x = (s16)(cur_x + advance);
        } else {
            switch (ch) {
            case JFG_FONT_CTRL_LF:
                cur_x = win->origin_x;
                cur_y = (s16)(cur_y + font->y_spacing);
                break;
            case JFG_FONT_CTRL_TAB: {
                s32 tab_step = (s32)font->x_spacing * 4;
                cur_x = (s16)((cur_x + tab_step) - ((s32)(cur_x - win->origin_x) % tab_step));
                break;
            }
            case JFG_FONT_CTRL_VT:
                cur_y = (s16)(cur_y + font->y_spacing);
                break;
            case JFG_FONT_CTRL_CR:
                cur_x = win->origin_x;
                break;
            default:
                cur_x = (s16)(cur_x + font->x_spacing);
                break;
            }
        }
    }

    win->cursor_x = (s16)(cur_x - win->origin_x);
    win->cursor_y = (s16)(cur_y - win->origin_y);
    fontInUse = saved_font;

    dl_start_raw = dl;
    *dl_cursor_ptr = dl_start_raw;
    texDPInit(dl_cursor_ptr);
    if (win != root_win) {
        camSetScissor(dl_cursor_ptr);
    }
}

void ai_helper_23(BytePtr *dl_cursor_ptr, u32 x2, u32 y2, s32 x1, s32 y1) {
    s32 screen_w = 0;
    s32 screen_h = 0;

    viGetCurrentSize(&screen_w, &screen_h);
    if ((x1 >= 0) && (x2 < (u32)screen_w) && (y1 >= 0) && (y2 < (u32)screen_h)) {
        s32 clamped_x2 = (s32)x2;
        s32 clamped_y2 = (s32)y2;
        OpaquePtr dl_raw = *dl_cursor_ptr;
        JfgGfxCommand *cmd = dl_raw;

        if (clamped_x2 < 0) {
            clamped_x2 = 0;
        }
        if (clamped_y2 < 0) {
            clamped_y2 = 0;
        }

        *dl_cursor_ptr += sizeof(JfgGfxCommand);
        cmd->word0 = JFG_GFX_CMD_FILLRECT | (((u32)x1 & 0x3FFU) << 14) | (((u32)y1 & 0x3FFU) << 2);
        cmd->word1 = (((u32)clamped_x2 & 0x3FFU) << 14) | (((u32)clamped_y2 & 0x3FFU) << 2);
    }
}

void ai_helper_24(BytePtr src, OpaquePtr dst_raw, s32 value) {
    BytePtr dst = dst_raw;
    u8 ch;

    do {
        ch = *src++;
        if ((ch & 0x80U) != 0U) {
            u8 esc_code = *src++;
            if (esc_code == JFG_FONT_ESC_COLOR_MAG) {
                fontStringAddNumber(&dst, value);
            } else {
                *dst++ = ch;
                *dst++ = esc_code;
            }
        } else if (ch == 0x7EU) {
            fontStringAddNumber(&dst, value);
        } else {
            *dst++ = ch;
        }
    } while (ch != 0U);
}

OpaquePtr ai_helper_25(u8 char_code) {
    JfgFontInfo *fonts = Font;
    JfgFontInfo *font = &fonts[fontInUse];
    JfgGlyphCacheLine *cache_lines = cacheLine;
    JfgGlyphCacheLine *found = NULL;
    s32 i;
    u32 needed_lines;
    u32 run_len;

    for (i = 0; i < JFG_FONT_CACHE_LINE_COUNT; i++) {
        if ((cache_lines[i].font_id == fontInUse) && (cache_lines[i].char_code == char_code)) {
            found = &cache_lines[i];
            break;
        }
    }

    if (found != NULL) {
        JfgGlyphCacheLine *slot = found;
        u8 span_rem;

        do {
            span_rem = slot->span_rem;
            slot->lru_ttl = 2U;
            slot++;
        } while (span_rem != 0U);
        return found;
    }

    needed_lines = ((u32)(s32)font->char_data_size + 0x6FU) >> 7;
    run_len = 0U;
    if (needed_lines != 0U) {
        for (i = 0; (i < JFG_FONT_CACHE_LINE_COUNT) && (run_len != needed_lines); i++) {
            if (cache_lines[i].lru_ttl == 0U) {
                if (run_len == 0U) {
                    found = &cache_lines[i];
                }
                run_len++;
            } else {
                run_len = 0U;
            }
        }
    }

    if (run_len != needed_lines) {
        return NULL;
    }

    {
        JfgGlyphCacheLine *slot = found;
        s32 rem_idx = (s32)needed_lines - 1;
        u32 old_span = needed_lines;
        JfgGlyphRomHeader *rom_hdr;
        JfgGlyphRomHeader saved_hdr;
        u32 rom_offset;

        while (rem_idx >= 0) {
            old_span = slot->span_rem;
            slot->span_rem = (u8)rem_idx;
            rem_idx--;
            slot->font_id = fontInUse;
            slot->char_code = char_code;
            slot->lru_ttl = 2U;
            slot++;
        }

        if (old_span != 0U) {
            u8 tail_rem;

            do {
                tail_rem = slot->span_rem;
                slot->font_id = 0xFFU;
                slot->span_rem = 0U;
                slot++;
            } while (tail_rem != 0U);
        }

        rom_hdr = jfgFontCacheHeaderAt(found->cache_offset);
        saved_hdr = *rom_hdr;
        rom_offset = font->rom_offset + ((u32)char_code * (u32)(s32)font->char_data_size);
        /* TODO: game_api.h omits 4th arg (font->char_data_size) on piRomLoadSection. */
        piRomLoadSection(JFG_FONT_ROM_SECTION, jfgAddressS32(rom_hdr), jfgAddrToU32Ptr(rom_offset));

        found->tex_offset = (u16)((found->cache_offset + rom_hdr->tex_offset) - JFG_FONT_CACHE_HDR_PAD);
        found->pal_offset = (u16)((found->cache_offset + rom_hdr->pal_offset) - JFG_FONT_CACHE_HDR_PAD);
        found->u0 = rom_hdr->u0;
        found->v0 = rom_hdr->v0;
        found->u1 = rom_hdr->u1;
        found->v1 = rom_hdr->v1;
        found->advance_x = rom_hdr->advance_x;

        *rom_hdr = saved_hdr;
        return found;
    }
}

void rzipInit(void) {
    gEngineDataVar_480 = mmAlloc(JFG_RZIP_HIST_ALLOC_SIZE, JFG_RZIP_MM_TAG);
    gEngineDataVar_481 = mmAlloc(JFG_RZIP_HDR_ALLOC_SIZE, JFG_RZIP_MM_TAG);
}

s32 rzipUncompressSize(OpaquePtr header_raw) {
    const u8 *header = header_raw;
    return (s32)((u32)header[0]
               | ((u32)header[1] << 8)
               | ((u32)header[2] << 16)
               | ((u32)header[3] << 24));
}

s32 rzipUncompressSizeROM(s32 *rom_offset) {
    /* TODO: game_api.h omits 1st arg (section_id) on rzipUncompressSizeROM and 4th arg (size=8) on piRomLoadSection. */
    piRomLoadSection(0U, jfgAddressS32(gEngineDataVar_481), jfgAddrToU32Ptr(jfgAddressU32(rom_offset)));
    return rzipUncompressSize(gEngineDataVar_481);
}

s32 rzipUncompress(s32 compressed_addr, s32 output_addr) {
    gEngineDataVar_482 = compressed_addr + JFG_RZIP_HDR_SKIP;
    gEngineDataVar_483 = output_addr;
    gEngineStateVar_558 = 0;
    gEngineStateVar_557 = 0;
    while (inflate_block() != 0) {
    }
    return output_addr;
}
