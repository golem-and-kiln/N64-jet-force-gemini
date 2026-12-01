/* Interrupt disable stub, particle kinematics helpers, and debug bitmap printf renderer. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b11.h"

static void hudLoadFontPage(
    BytePtr *dl_cursor,
    s32 tex_word,
    u32 load_tile_end,
    u32 tile_fmt_word,
    u32 tile_size_word
) {
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_SETTIMG | 0x00700000U, hudTexDataPhysAddr(tex_word));
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_SETTILE | 0x00700000U, 0x07080200U);
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_RDPLOADSYNC, 0U);
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_LOADBLOCK, load_tile_end);
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_RDPPIPESYNC, 0U);
    hudEmitGfxCmd(dl_cursor, tile_fmt_word, 0x00080200U);
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_SETTILESIZE, tile_size_word);
}

static void hudFlushSpanBackground(BytePtr *dl_cursor) {
    if (gEngineStateVar_488 == 0) {
        hud_helper_5(
            dl_cursor,
            gEngineStateVar_486,
            hudDiPrintfGetSpanStartY(),
            gEngineStateVar_484,
            (s32)gEngineStateVar_485 + JFG_HUD_DIPRINTF_LINE_HEIGHT
        );
    }
}

void disableInterrupts(void) {
    if (gEngineDataVar_257 != 0) {
        /* TODO: clear COP0 Status IE bit (Status &= ~1) and return previous IE bit once HAL exposes COP0 status. */
    }
}

void hud_helper_1(OpaquePtr particle_raw) {
    JfgHudParticle *particle = particle_raw;
    s32 step;

    for (step = 0; step < gEngineStateVar_477; step++) {
        Vec3f vel_delta;

        particle->pos.x += particle->vel.x;
        particle->pos.y += particle->vel.y;
        particle->pos.z += particle->vel.z;
        particle->scale += particle->scale_vel;
        particle->rot_x = (s16)(particle->rot_x + particle->rot_vel_x);
        particle->rot_y = (s16)(particle->rot_y + particle->rot_vel_y);
        particle->rot_z = (s16)(particle->rot_z + particle->rot_vel_z);

        vel_delta.x = 0.0f;
        vel_delta.y = -particle->thrust;
        vel_delta.z = 0.0f;
        /* TODO: binary passes (1, &particle->rot_x, &vel_delta, &vel_delta); game_api.h types pointListRPY(s32, s16 *). */
        pointListRPY(1, &particle->rot_x);

        particle->vel.x += vel_delta.x;
        particle->vel.y += vel_delta.y;
        particle->vel.y -= particle->gravity;
        particle->vel.z += vel_delta.z;
    }
}

void hud_helper_2(OpaquePtr particle_raw) {
    JfgHudParticle *particle = particle_raw;
    s32 step;

    for (step = 0; step < gEngineStateVar_477; step++) {
        f32 vel_y = particle->vel.y;

        particle->pos.x += particle->vel.x;
        particle->pos.y += vel_y;
        particle->vel.y = vel_y - particle->gravity;
        particle->pos.z += particle->vel.z;
        particle->scale += particle->scale_vel;
        particle->rot_x = (s16)(particle->rot_x + particle->rot_vel_x);
        particle->rot_y = (s16)(particle->rot_y + particle->rot_vel_y);
        particle->rot_z = (s16)(particle->rot_z + particle->rot_vel_z);
    }
}

void hud_helper_3(OpaquePtr particle_raw) {
    JfgHudParticle *particle = particle_raw;
    s32 step;

    for (step = 0; step < gEngineStateVar_477; step++) {
        particle->vel.x = 0.0f;
        particle->vel.y = 0.0f;
        particle->vel.z = -particle->thrust;
        mathOneFloatPY(&particle->rot_x, &particle->vel);

        particle->pos.x += particle->vel.x;
        particle->pos.y += particle->vel.y - particle->gravity;
        particle->pos.z += particle->vel.z;
        particle->scale += particle->scale_vel;
        particle->rot_x = (s16)(particle->rot_x + particle->rot_vel_x);
        particle->rot_y = (s16)(particle->rot_y + particle->rot_vel_y);
        particle->rot_z = (s16)(particle->rot_z + particle->rot_vel_z);
    }
}

void diPrintfInit(void) {
    gEngineStateVar_481 = hudOpaqueToWord(texLoadTexture(0));
    gEngineStateVar_482 = hudOpaqueToWord(texLoadTexture(1));
    gEngineStateVar_483 = hudOpaqueToWord(texLoadTexture(2));
    hudDiPrintfSetCursor(&gEngineStateVar_480);
}

s32 diPrintf(BytePtr fmt, s32 first_arg, s32 unused_arg2, s32 unused_arg3) {
    BytePtr cursor = hudDiPrintfGetCursor();
    s32 written;

    (void)unused_arg2;
    (void)unused_arg3;

    if ((cursor - &gEngineStateVar_480) >= JFG_HUD_DIPRINTF_MAX_OFFSET) {
        return -1;
    }

    sprintfSetSpacingCodes(1);
    written = Jfg_FormatBufferVa(cursor, fmt, &first_arg);
    sprintfSetSpacingCodes(0);

    if (written > 0) {
        hudDiPrintfSetCursor(cursor + written + 1);
    }
    return 0;
}

void diPrintfAll(BytePtr *dl_cursor) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    BytePtr buf_end;
    BytePtr text_pos;
    u32 scissor_w;
    u32 scissor_h;

    rcpInitDp(dl_cursor);
    viGetCurrentSize(&screen_w, &screen_h);
    gEngineStateVar_494 = (u16)screen_w;
    gEngineStateVar_495 = (u16)screen_h;

    scissor_w = (u32)((f32)gEngineStateVar_494 * 4.0f) & 0xFFFU;
    scissor_h = (u32)((f32)gEngineStateVar_495 * 4.0f) & 0xFFFU;
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_SETSCISSOR, (scissor_w << 12) | scissor_h);

    hud_helper_7();
    hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_DL, hudPtrToWord(&gEngineDataVar_398));
    hud_helper_8();

    gEngineStateVar_493 = -1;
    gEngineStateVar_487 = 0;
    gEngineStateVar_486 = gEngineStateVar_484;
    hudDiPrintfSetSpanStartY(gEngineStateVar_485);

    buf_end = hudDiPrintfGetCursor();
    text_pos = &gEngineStateVar_480;
    while (text_pos != buf_end) {
        gEngineStateVar_488 = 0;
        text_pos += hud_helper_4(dl_cursor, text_pos);
    }

    hud_helper_5(
        dl_cursor,
        gEngineStateVar_486,
        hudDiPrintfGetSpanStartY(),
        gEngineStateVar_484,
        (s32)gEngineStateVar_485 + JFG_HUD_DIPRINTF_LINE_HEIGHT
    );
    hud_helper_8();
    gEngineStateVar_493 = -1;
    gEngineStateVar_487 = 0;

    text_pos = &gEngineStateVar_480;
    while (text_pos != buf_end) {
        gEngineStateVar_488 = 1;
        text_pos += hud_helper_4(dl_cursor, text_pos);
    }

    hudDiPrintfSetCursor(&gEngineStateVar_480);
}

void diPrintfSetCol(s8 r, s8 g, s8 b, s8 a) {
    BytePtr cursor = hudDiPrintfGetCursor();

    cursor[0] = JFG_HUD_DIPRINTF_CMD_COL;
    cursor[1] = (u8)r;
    cursor[2] = (u8)g;
    cursor[3] = (u8)b;
    cursor[4] = (u8)a;
    cursor[5] = 0U;
    hudDiPrintfSetCursor(cursor + 6);
}

void diPrintfSetBG(s8 r, s8 g, s8 b, s8 a) {
    BytePtr cursor = hudDiPrintfGetCursor();

    cursor[0] = JFG_HUD_DIPRINTF_CMD_BG;
    cursor[1] = (u8)r;
    cursor[2] = (u8)g;
    cursor[3] = (u8)b;
    cursor[4] = (u8)a;
    cursor[5] = 0U;
    hudDiPrintfSetCursor(cursor + 6);
}

void diPrintfSetXY(s8 x, s8 y) {
    BytePtr cursor = hudDiPrintfGetCursor();

    cursor[0] = JFG_HUD_DIPRINTF_CMD_XY;
    cursor[1] = (u8)x;
    cursor[2] = (u8)((s32)x >> 8);
    cursor[3] = (u8)y;
    cursor[4] = (u8)((s32)y >> 8);
    cursor[5] = 0U;
    hudDiPrintfSetCursor(cursor + 6);
}

s32 hud_helper_4(BytePtr *dl_cursor, BytePtr text) {
    BytePtr start = text;
    u8 ch = *text++;

    while (ch != 0U) {
        u16 cur_x = gEngineStateVar_484;
        s32 fixed_width = gEngineStateVar_487;
        s32 advance = 0;

        if (ch < 0x0BU) {
            if (ch == '\t') {
                s32 tab_rem = (s16)cur_x % JFG_HUD_DIPRINTF_TAB_WIDTH;

                advance = (tab_rem == 0) ? JFG_HUD_DIPRINTF_TAB_WIDTH : (JFG_HUD_DIPRINTF_TAB_WIDTH - tab_rem);
            } else if (ch == '\n') {
                hudFlushSpanBackground(dl_cursor);
                hud_helper_9();
                cur_x = gEngineStateVar_484;
                gEngineStateVar_486 = cur_x;
                hudDiPrintfSetSpanStartY(gEngineStateVar_485);
                fixed_width = gEngineStateVar_487;
            } else {
                advance = hud_helper_6(dl_cursor, (s32)ch);
                cur_x = gEngineStateVar_484;
                fixed_width = gEngineStateVar_487;
            }
        } else if (ch < 0x21U) {
            if (ch == ' ') {
                advance = JFG_HUD_DIPRINTF_SPACE_WIDTH;
            } else {
                advance = hud_helper_6(dl_cursor, (s32)ch);
                cur_x = gEngineStateVar_484;
                fixed_width = gEngineStateVar_487;
            }
        } else {
            switch (ch) {
                case JFG_HUD_DIPRINTF_CMD_COL: {
                    u8 r = text[0];
                    u8 g = text[1];
                    u8 b = text[2];
                    u8 a = text[3];

                    text += 4;
                    if (gEngineStateVar_488 != 0) {
                        u32 color = ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;

                        hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_SETENVCOLOR, color);
                    }
                    break;
                }
                case JFG_HUD_DIPRINTF_CMD_XY: {
                    u16 new_x;
                    u16 new_y;

                    hudFlushSpanBackground(dl_cursor);
                    new_x = (u16)((u16)text[0] | ((u16)text[1] << 8));
                    new_y = (u16)((u16)text[2] | ((u16)text[3] << 8));
                    text += 4;
                    gEngineStateVar_484 = new_x;
                    gEngineStateVar_485 = new_y;
                    gEngineStateVar_486 = new_x;
                    hudDiPrintfSetSpanStartY(new_y);
                    cur_x = new_x;
                    fixed_width = gEngineStateVar_487;
                    break;
                }
                case JFG_HUD_DIPRINTF_CMD_VARWIDTH:
                    gEngineStateVar_487 = 0;
                    fixed_width = 0;
                    break;
                case JFG_HUD_DIPRINTF_CMD_FIXWIDTH:
                    gEngineStateVar_487 = 1;
                    fixed_width = 1;
                    break;
                case JFG_HUD_DIPRINTF_CMD_BG: {
                    u8 r = text[0];
                    u8 g = text[1];
                    u8 b = text[2];
                    u8 a = text[3];

                    text += 4;
                    if (gEngineStateVar_488 == 0) {
                        u32 color = ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;

                        hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_SETPRIMCOLOR, color);
                    }
                    break;
                }
                default:
                    advance = hud_helper_6(dl_cursor, (s32)ch);
                    cur_x = gEngineStateVar_484;
                    fixed_width = gEngineStateVar_487;
                    break;
            }
        }

        if ((fixed_width != 0) && (ch >= ' ') && (ch < 0x80U)) {
            advance = JFG_HUD_DIPRINTF_FIXED_WIDTH;
        }

        {
            s32 max_x = (s32)gEngineStateVar_494 - 0x10;
            u16 next_x = (u16)(cur_x + (u16)advance);

            gEngineStateVar_484 = next_x;
            if ((s32)next_x > max_x) {
                hudFlushSpanBackground(dl_cursor);
                hud_helper_9();
                gEngineStateVar_486 = gEngineStateVar_484;
                hudDiPrintfSetSpanStartY(gEngineStateVar_485);
            }
        }

        ch = *text++;
    }

    return (s32)(text - start);
}

void hud_helper_5(BytePtr *dl_cursor, u16 x0, u16 y0, u16 x1, s32 y1) {
    u16 left = x0;
    u16 right;
    u32 rect_word0;
    u32 rect_word1;

    if ((left == x1) || ((s32)y0 == y1)) {
        return;
    }

    if (left >= 2U) {
        left -= 2U;
    }
    right = (u16)(x1 + 2U);

    hudEmitGfxCmd(dl_cursor, 0xFCFFFFFFU, 0xFFFDF6FBU);
    rect_word0 = JFG_HUD_DL_OP_FILLRECT | (((u32)right & 0x3FFU) << 14) | (((u32)y1 & 0x3FFU) << 2);
    rect_word1 = (((u32)left & 0x3FFU) << 14) | (((u32)y0 & 0x3FFU) << 2);
    hudEmitGfxCmd(dl_cursor, rect_word0, rect_word1);
}

s32 hud_helper_6(BytePtr *dl_cursor, s32 ch) {
    s32 glyph_idx = ch;
    JfgDiFontGlyphSpan span;
    s32 glyph_width;

    if (glyph_idx < 0x40) {
        if (gEngineStateVar_493 != 0) {
            if (gEngineStateVar_488 != 0) {
                hudLoadFontPage(dl_cursor, gEngineStateVar_481, 0x0741F000U, 0xF5683000U, 0x002FC028U);
            }
            gEngineStateVar_493 = 0;
        }
        glyph_idx -= 0x21;
    } else if (glyph_idx < 0x60) {
        if (gEngineStateVar_493 != 1) {
            if (gEngineStateVar_488 != 0) {
                hudLoadFontPage(dl_cursor, gEngineStateVar_482, 0x07553000U, 0xF5683E00U, 0x003DC028U);
            }
            gEngineStateVar_493 = 1;
        }
        glyph_idx -= 0x40;
    } else if (glyph_idx < 0x80) {
        glyph_idx -= 0x60;
        if (gEngineStateVar_493 != 2) {
            if (gEngineStateVar_488 != 0) {
                hudLoadFontPage(dl_cursor, gEngineStateVar_483, 0x0741F000U, 0xF5683000U, 0x002FC028U);
            }
            gEngineStateVar_493 = 2;
        }
    }

    span = hudDiFontGetGlyphSpan(gEngineStateVar_493, glyph_idx);
    glyph_width = ((s32)span.end_x - (s32)span.start_x) + 1;

    if (gEngineStateVar_488 != 0) {
        u32 rect_x1 = ((u32)((s32)gEngineStateVar_484 + glyph_width) * 4U) & 0xFFFU;
        u32 rect_y1 = ((u32)((s32)gEngineStateVar_485 + JFG_HUD_DIPRINTF_LINE_HEIGHT) * 4U) & 0xFFFU;
        u32 rect_x0 = ((u32)gEngineStateVar_484 * 4U) & 0xFFFU;
        u32 rect_y0 = ((u32)gEngineStateVar_485 * 4U) & 0xFFFU;

        hudEmitGfxCmd(dl_cursor, 0xFCFF9BFFU, 0xFF36FF7FU);
        hudEmitGfxCmd(
            dl_cursor,
            JFG_HUD_DL_OP_TEXRECT | (rect_x1 << 12) | rect_y1,
            (rect_x0 << 12) | rect_y0
        );
        hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_RDPHALF_1, (u32)span.start_x << 21);
        hudEmitGfxCmd(dl_cursor, JFG_HUD_DL_OP_RDPHALF_2, 0x04000400U);
    }

    return glyph_width;
}

void hud_helper_7(void) {
    if (gEngineStateVar_494 < 0x141U) {
        gEngineStateVar_489 = 0x10;
        gEngineStateVar_490 = (s32)gEngineStateVar_494 - 0x10;
    } else {
        gEngineStateVar_489 = 0x20;
        gEngineStateVar_490 = (s32)gEngineStateVar_494 - 0x20;
    }

    if (gEngineStateVar_495 < 0xF1U) {
        gEngineStateVar_491 = 0x10;
        gEngineStateVar_492 = (s32)gEngineStateVar_495 - 0x10;
    } else {
        gEngineStateVar_491 = 0x20;
        gEngineStateVar_492 = (s32)gEngineStateVar_495 - 0x20;
    }
}

void hud_helper_8(void) {
    gEngineStateVar_484 = (u16)gEngineStateVar_489;
    gEngineStateVar_485 = (u16)gEngineStateVar_491;
}
