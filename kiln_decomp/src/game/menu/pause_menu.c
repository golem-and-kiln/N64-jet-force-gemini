/* Pause menu controller helpers, subtitle system lifecycle/rendering, refraction framebuffer assembler, and bitstream/command readers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b04.h"

void frontSetTargetControl(s32 port, s32 enabled) {
    OpaquePtr controls_raw = &gEngineStateVar_432;
    u8 *target_controls = controls_raw;

    target_controls[port & 3] = (u8)(enabled & 1);
}

void frontCharSelectSetQuitMode(s8 mode) {
    charselquitmode = mode;
}

void subtitlesInit(void) {
    OpaquePtr bufs_raw = &gEngineStateVar_573;
    BytePtr *text_bufs = bufs_raw;
    BytePtr alloc_buf;
    BytePtr second_buf;

    gEngineStateVar_561 = (s16)((piRomGetFileSize(JFG_SUBTITLE_ROM_INDEX_FILE) >> 2) - 2);
    alloc_buf = mmAlloc(JFG_SUBTITLE_ALLOC_BYTES, JFG_SUBTITLE_ALLOC_TAG);
    second_buf = alloc_buf + JFG_SUBTITLE_BUFFER_STRIDE;
    text_bufs[0] = alloc_buf;
    text_bufs[1] = second_buf;
    gEngineStateVar_560 = second_buf + JFG_SUBTITLE_BUFFER_STRIDE;

    gEngineStateVar_575 = 0;
    gEngineStateVar_569 = 0;
    gEngineStateVar_562 = 0;
    gEngineStateVar_563 = JFG_SUBTITLE_FADE_SPEED;
    gEngineStateVar_571 = 0;
    gEngineStateVar_565 = JFG_SUBTITLE_WIN_LEFT;
    gEngineStateVar_567 = JFG_SUBTITLE_WIN_RIGHT;
    if (gOsTvType == 0U) {
        gEngineStateVar_566 = JFG_SUBTITLE_WIN_TOP_NTSC;
        gEngineStateVar_568 = JFG_SUBTITLE_WIN_BOTTOM_NTSC;
    } else {
        gEngineStateVar_566 = JFG_SUBTITLE_WIN_TOP_PAL;
        gEngineStateVar_568 = JFG_SUBTITLE_WIN_BOTTOM_PAL;
    }
    gEngineDataVar_484 = 1;
}

void subtitlesFree(void) {
    if (gEngineDataVar_484 != 0) {
        /* TODO: binary passes text_bufs[0] in $a0; game_api.h types mmFree(void). */
        mmFree();
        fontWindowDisable(JFG_SUBTITLE_FONT_WINDOW_ID);
        fontWindowFlushStrings(JFG_SUBTITLE_FONT_WINDOW_ID);
        gEngineDataVar_484 = 0;
        gEngineStateVar_569 = 0;
    }
}

void subtitlesEnable(s32 enabled) {
    gEngineDataVar_485 = enabled;
}

void menu_helper_1(void) {
    OpaquePtr lines_raw = &gEngineStateVar_572;
    JfgSubtitleLine **lines = lines_raw;
    s32 line_y;
    s32 i;

    fontWindowFlushStrings(JFG_SUBTITLE_FONT_WINDOW_ID);
    fontWindowSize(
        JFG_SUBTITLE_FONT_WINDOW_ID,
        gEngineStateVar_565,
        gEngineStateVar_566,
        gEngineStateVar_567,
        (s32)gEngineStateVar_568
    );
    fontWindowColour(
        JFG_SUBTITLE_FONT_WINDOW_ID,
        0,
        0x60,
        0,
        ((s32)gEngineStateVar_562 * JFG_SUBTITLE_BG_ALPHA_NUM) >> 8
    );
    fontWindowFontBackground(JFG_SUBTITLE_FONT_WINDOW_ID, 0, 0, 0, 0);

    line_y = ((((s32)gEngineStateVar_568 - (s32)gEngineStateVar_566)
               - ((s32)gEngineStateVar_570 * 12)
               - ((s32)gEngineStateVar_570 * 2)) + 2) >> 1;

    for (i = 0; i < (s32)gEngineStateVar_570; i++) {
        JfgSubtitleLine *line = lines[i];
        s32 line_x;

        fontWindowUseFont(JFG_SUBTITLE_FONT_WINDOW_ID, (s8)line->font_id);
        if (line->align == JFG_SUBTITLE_ALIGN_CENTER) {
            line_x = ((s32)gEngineStateVar_567 - (s32)gEngineStateVar_565) >> 1;
        } else if (line->align == JFG_SUBTITLE_ALIGN_RIGHT) {
            line_x = ((s32)gEngineStateVar_567 - (s32)gEngineStateVar_565) - JFG_SUBTITLE_MARGIN_X;
        } else {
            line_x = JFG_SUBTITLE_MARGIN_X;
        }

        fontWindowFontColour(
            JFG_SUBTITLE_FONT_WINDOW_ID,
            (s8)line->red,
            (s8)line->green,
            (s8)line->blue,
            0xFF,
            ((s32)line->alpha * (s32)gEngineStateVar_562) >> 8
        );
        menuFontWindowAddStringXY(
            JFG_SUBTITLE_FONT_WINDOW_ID,
            line_x,
            line_y,
            line->text,
            1,
            (s32)line->align
        );

        fontWindowFontColour(
            JFG_SUBTITLE_FONT_WINDOW_ID,
            0,
            0,
            0,
            0xFF,
            ((s32)gEngineStateVar_562 * 0xFF) >> 8
        );
        menuFontWindowAddStringXY(
            JFG_SUBTITLE_FONT_WINDOW_ID,
            line_x + 1,
            line_y + 1,
            line->text,
            1,
            (s32)line->align
        );

        line_y += JFG_SUBTITLE_LINE_HEIGHT;
    }

    fontWindowEnable(JFG_SUBTITLE_FONT_WINDOW_ID);
}

void menu_helper_2(void) {
    OpaquePtr lines_raw = &gEngineStateVar_572;
    JfgSubtitleLine **lines = lines_raw;
    u8 *cursor = gEngineStateVar_574;
    u8 slot_byte;
    s32 page_done = 0;

    gEngineStateVar_570 = 0;
    gEngineStateVar_564 = 0;
    slot_byte = cursor[0];

    while ((slot_byte != 0U) && (page_done == 0)) {
        OpaquePtr line_raw = cursor;
        JfgSubtitleLine *line = line_raw;

        gEngineStateVar_571 = (s16)((s32)slot_byte - 1);
        lines[gEngineStateVar_570] = line;
        gEngineStateVar_564 = (s16)objTvTimes((s32)line->duration * JFG_SUBTITLE_TIME_SCALE);

        cursor = line->text;
        gEngineStateVar_574 = cursor;
        do {
            u8 ch = cursor[0];
            cursor += ((ch & 0x80U) != 0U) ? 2 : 1;
            gEngineStateVar_574 = cursor;
        } while (cursor[0] != 0U);

        cursor += 1;
        gEngineStateVar_570 = (s16)(gEngineStateVar_570 + 1);
        if (gEngineStateVar_570 >= JFG_SUBTITLE_MAX_LINES) {
            page_done = 1;
        }

        gEngineStateVar_574 = cursor;
        slot_byte = cursor[0];
        if (slot_byte == JFG_SUBTITLE_CTRL_NEWLINE) {
            cursor += 1;
            gEngineStateVar_574 = cursor;
            slot_byte = cursor[0];
        } else if (slot_byte == JFG_SUBTITLE_CTRL_PAGE_BREAK) {
            cursor += 1;
            gEngineStateVar_574 = cursor;
            slot_byte = cursor[0];
            page_done = 1;
        }
    }

    if (gEngineStateVar_570 > 0) {
        gEngineStateVar_569 = 1;
    }
}

void subtitlesTick(s32 dt) {
    if (gEngineDataVar_484 == 0) {
        return;
    }

    if (gEngineDataVar_485 == 0) {
        gEngineStateVar_569 = 0;
    }

    if (gEngineStateVar_569 != 0) {
        if (gEngineStateVar_564 <= 0) {
            gEngineStateVar_562 = (s16)(gEngineStateVar_562 - (dt * gEngineStateVar_563));
            if (gEngineStateVar_562 < 0) {
                gEngineStateVar_562 = 0;
                gEngineStateVar_569 = 0;
                fontWindowDisable(JFG_SUBTITLE_FONT_WINDOW_ID);
                fontWindowFlushStrings(JFG_SUBTITLE_FONT_WINDOW_ID);
            }
        } else {
            gEngineStateVar_562 = (s16)(gEngineStateVar_562 + (dt * gEngineStateVar_563));
            if (gEngineStateVar_562 > JFG_SUBTITLE_MAX_ALPHA) {
                gEngineStateVar_562 = JFG_SUBTITLE_MAX_ALPHA;
            }
            gEngineStateVar_564 = (s16)(gEngineStateVar_564 - dt);
            if (gEngineStateVar_564 <= 0) {
                menu_helper_2();
            }
        }

        if (gEngineStateVar_569 != 0) {
            menu_helper_1();
        }
    }
}

void subtitleStart(s32 subtitle_id) {
    OpaquePtr bufs_raw = &gEngineStateVar_573;
    OpaquePtr *text_bufs = bufs_raw;
    u32 *index_pair;
    s32 entry_idx = subtitle_id;
    u32 start_off;
    u32 end_off;

    if ((gEngineDataVar_484 == 0) || (subtitle_id < 0) || (subtitle_id >= (s32)gEngineStateVar_561)) {
        return;
    }

    switch (frontGetLanguage()) {
    case JFG_SW_1:
        entry_idx += JFG_SUBTITLE_LANG_BASE_1;
        break;
    case JFG_SW_2:
        entry_idx += JFG_SUBTITLE_LANG_BASE_2;
        break;
    case JFG_SW_3:
        entry_idx += JFG_SUBTITLE_LANG_BASE_3;
        break;
    case JFG_SW_4:
        entry_idx += JFG_SUBTITLE_LANG_BASE_4;
        break;
    default:
        break;
    }

    menuPiRomLoadSection(JFG_SUBTITLE_ROM_INDEX_FILE, gEngineStateVar_560, (u32)(entry_idx & ~1) * 4U, 0x10U);
    index_pair = gEngineStateVar_560;
    start_off = index_pair[entry_idx & 1] & JFG_SUBTITLE_ROM_OFFSET_MASK;
    end_off = index_pair[(entry_idx & 1) + 1] & JFG_SUBTITLE_ROM_OFFSET_MASK;
    menuPiRomLoadSection(JFG_SUBTITLE_ROM_TEXT_FILE, text_bufs[gEngineStateVar_575], start_off, end_off - start_off);

    gEngineStateVar_574 = text_bufs[gEngineStateVar_575];
    menu_helper_2();
    gEngineStateVar_575 = (gEngineStateVar_575 + 1) & 1;
}

void refractOutputAssembler(s32 unused_arg) {
    OpaquePtr buf_raw;
    OpaquePtr screen_raw;
    JfgRefractWord *refract_words;
    u16 *screen_u16;
    s32 *span_base;
    s32 *span_out;
    s32 refract_word_idx = 0;
    s32 screen_word_idx = 0;
    s32 span_start_word_idx = 0;
    s32 first_skip_bytes;

    (void)unused_arg;

    if (refractDelay != 0) {
        refractDelay -= 1;
        return;
    }

    buf_raw = refractGetActiveBuffer();
    if (buf_raw == NULL) {
        return;
    }

    screen_raw = currentScreen;
    refract_words = buf_raw;
    screen_u16 = screen_raw;
    span_base = &gEngineStateVar_345;
    span_out = span_base;

    while (refract_word_idx < JFG_REFRACT_BUFFER_WORDS) {
        s32 skip_bytes;
        s32 run_start_word_idx;
        u32 word;

        while ((refract_word_idx < JFG_REFRACT_BUFFER_WORDS) && (refract_words[refract_word_idx].word == 0U)) {
            refract_word_idx += 1;
        }
        if (refract_word_idx >= JFG_REFRACT_BUFFER_WORDS) {
            break;
        }

        skip_bytes = (refract_word_idx - span_start_word_idx) * 4;
        screen_word_idx += skip_bytes / 4;
        *span_out++ = skip_bytes;
        run_start_word_idx = screen_word_idx;

        word = refract_words[refract_word_idx].word;
        while (word != 0U) {
            u32 hi = word >> 16;
            u32 lo = word & 0xFFFFU;
            s32 base_px = screen_word_idx * 2;

            if (hi != 0U) {
                s32 dx = (s32)(hi >> 11) - JFG_REFRACT_OFFSET_BIAS;
                s32 dy = (s32)((hi >> 1) & JFG_REFRACT_DY_MASK) - JFG_REFRACT_OFFSET_BIAS;
                u32 tint = hi & JFG_REFRACT_TINT_MASK;
                u16 src_px = screen_u16[base_px + dx + (dy * JFG_REFRACT_SCREEN_WIDTH)];

                refract_words[refract_word_idx].half[0] = (s16)(src_px + tint + (tint >> 5));
            }
            if (lo != 0U) {
                s32 dx = (s32)(lo >> 11) - JFG_REFRACT_OFFSET_BIAS;
                s32 dy = (s32)((lo >> 1) & JFG_REFRACT_DY_MASK) - JFG_REFRACT_OFFSET_BIAS;
                u32 tint = lo & JFG_REFRACT_TINT_MASK;
                u16 src_px = screen_u16[base_px + dx + (dy * JFG_REFRACT_SCREEN_WIDTH) + 1];

                refract_words[refract_word_idx].half[1] = (s16)(src_px + tint + (tint >> 5));
            }

            refract_word_idx += 1;
            if (refract_word_idx >= JFG_REFRACT_BUFFER_WORDS) {
                *span_out++ = (refract_word_idx - span_start_word_idx) * 4;
                break;
            }
            word = refract_words[refract_word_idx].word;
            screen_word_idx += 1;
        }

        span_start_word_idx = refract_word_idx;
        refract_word_idx += 1;
        *span_out++ = (screen_word_idx - run_start_word_idx) * 4;
    }

    if (span_start_word_idx < JFG_REFRACT_BUFFER_WORDS) {
        *span_out = (refract_word_idx - span_start_word_idx) * 4;
    }

    first_skip_bytes = span_base[0];
    refract_word_idx = first_skip_bytes / 4;
    if (refract_word_idx < JFG_REFRACT_BUFFER_WORDS) {
        s32 *refract_s32 = buf_raw;
        s32 *screen_s32 = screen_raw;
        s32 *src = refract_s32 + refract_word_idx;
        s32 *dst = screen_s32 + refract_word_idx;
        s32 *src_end = refract_s32 + JFG_REFRACT_BUFFER_WORDS;
        s32 *span_in = span_base + 1;

        while (src < src_end) {
            s32 run_words = *span_in++ / 4;
            s32 skip_words;

            while (run_words >= 8) {
                run_words -= 8;
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                dst[4] = src[4];
                dst[5] = src[5];
                dst[6] = src[6];
                dst[7] = src[7];
                src += 8;
                dst += 8;
            }
            while (run_words > 0) {
                run_words -= 1;
                *dst++ = *src++;
            }

            skip_words = *span_in++ / 4;
            src += skip_words;
            dst += skip_words;
        }
    }
}

void menu_helper_3(BytePtr *cursor_ptr) {
    menuBitStreamSaveOutputPtr(cursor_ptr);
    gEngineStateVar_579 = *cursor_ptr;
    gEngineStateVar_580 = JFG_BITSTREAM_INIT_MASK;
}

s32 menu_helper_4(s32 bit_count) {
    s32 value = 0;

    if (bit_count != 0) {
        u8 *cursor = gEngineStateVar_579;
        u32 out_bit = 1U << ((u32)(bit_count - 1) & 31U);

        do {
            u32 bit_mask = gEngineStateVar_580;

            if (bit_mask == 0U) {
                cursor += 1;
                gEngineStateVar_579 = cursor;
                bit_mask = JFG_BITSTREAM_INIT_MASK;
            }
            if ((*cursor & bit_mask) != 0U) {
                value |= (s32)out_bit;
            }
            out_bit >>= 1;
            gEngineStateVar_580 = bit_mask >> 1;
        } while (out_bit != 0U);
    }

    return value;
}

s32 menu_helper_5(s32 bit_count) {
    s32 value = 0;

    if (bit_count != 0) {
        u32 shift = (u32)(bit_count - 1) & 31U;
        s32 sign_mask = (s32)(0xFFFFFFFFU << shift);
        u32 out_bit = 1U << shift;
        u8 *cursor = gEngineStateVar_579;

        do {
            u32 bit_mask = gEngineStateVar_580;

            if (bit_mask == 0U) {
                cursor += 1;
                gEngineStateVar_579 = cursor;
                bit_mask = JFG_BITSTREAM_INIT_MASK;
            }
            if ((*cursor & bit_mask) != 0U) {
                value |= (s32)out_bit;
            }
            out_bit >>= 1;
            gEngineStateVar_580 = bit_mask >> 1;
        } while (out_bit != 0U);

        if ((value & sign_mask) != 0) {
            value |= sign_mask;
        }
    }

    return value;
}

void menu_helper_6(void) {
    BytePtr *output_cursor = menuBitStreamLoadOutputPtr();

    if (gEngineStateVar_580 != JFG_BITSTREAM_INIT_MASK) {
        u8 *cursor = gEngineStateVar_579;
        gEngineStateVar_579 = cursor + 1;
    }
    *output_cursor = gEngineStateVar_579;
}

void menu_helper_7(void) {
    if (gEngineDataVar_501 != 0U) {
        gEngineDataVar_501 = 0U;
        gEngineDataVar_502 = NULL;
        gEngineDataVar_503 = 0;
    }
}

s8 menu_helper_8(OpaquePtr cmd_raw) {
    const JfgMenuCmd *cmd = cmd_raw;
    OpaquePtr len_table_raw = &gEngineDataVar_509;
    const s8 *len_table = len_table_raw;
    s32 opcode = ((s32)cmd->cmd_info >> 8) & 0xFF;

    return len_table[opcode];
}

s32 menu_helper_9(void) {
    JfgMenuCmd *cmd = menuGetCmdStreamStart();
    s32 step_count = 0;
    s32 done = 0;
    s32 total_bytes = 0;

    if (cmd == NULL) {
        return 0;
    }

    while (done == 0) {
        s32 opcode = ((s32)cmd->cmd_info >> 8) & 0xFF;
        s8 cmd_len;

        if (opcode == JFG_MENU_CMD_OPCODE_END) {
            done = 1;
        }

        cmd_len = menu_helper_8(cmd);
        total_bytes += (s32)cmd_len;
        if (cmd_len != 0) {
            s32 step_bytes = (s32)cmd_len & ~1;

            step_count += 1;
            cmd = menuAdvanceCmd(cmd, step_bytes);
            if (step_count >= JFG_MENU_CMD_MAX_STEPS) {
                done = 1;
            }
        } else {
            total_bytes = 0;
            done = 1;
        }
    }

    return total_bytes;
}
