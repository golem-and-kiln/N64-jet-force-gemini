/* Night vision, SPDP ripple, screen effect queue/blit, and CPU-generated texture slots. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b05.h"

void fxInitNightVision(s32 instant) {
    if (instant != 0) {
        gEngineDataVar_453 = JFG_NIGHT_VISION_INIT_STEPS;
    } else {
        gEngineDataVar_453 = 1;
    }
    gEngineDataVar_455 = 1U;
    gEngineDataVar_456 = 1U;
}

void fxFreeNightVision(s32 instant) {
    if (instant != 0) {
        gEngineDataVar_453 = 0;
    } else {
        gEngineDataVar_453 = JFG_NIGHT_VISION_INIT_STEPS;
    }
    gEngineDataVar_455 = 0U;
}

s32 fxNightVision(void) {
    return gEngineDataVar_453;
}

void fxDrawNightVision(BytePtr *dl_cursor) {
    s32 screen_width = 0;
    s32 screen_height = 0;
    u8 bits_str[16];
    s16 text_y;
    s32 row;

    if (gEngineDataVar_453 == 0) {
        return;
    }

    viGetCurrentSize(&screen_width, &screen_height);

    if (gEngineDataVar_453 < JFG_NIGHT_VISION_MAX_STEPS) {
        s32 step = gEngineDataVar_453;

        gEngineStateVar_513 = (u8)(((step * -0xFF) >> 5) + 0xFF);
        gEngineStateVar_514 = (u8)(((step * -0x10) >> 5) + 0xFF);
        gEngineStateVar_515 = (u8)(((step * -0xC4) >> 5) + 0xFF);
        gEngineStateVar_516 = 0U;
        gEngineStateVar_517 = (u8)((step * 0x10) >> 5);
        gEngineStateVar_518 = (u8)((step * 4) >> 5);

        if (gEngineDataVar_455 != 0U) {
            gEngineDataVar_453 += 1;
        } else {
            gEngineDataVar_453 -= 1;
        }
    }

    if (gEngineDataVar_456 != 0U) {
        gEngineDataVar_454 = 1;
        fxScreenEffect(
            dl_cursor,
            jfgOpaqueToWord(otherScreen),
            screen_width,
            screen_height,
            0,
            0,
            screen_width,
            screen_height,
            NULL
        );
    }

    gEngineDataVar_456 = 1U;
    jfgGfxEmitCmd(
        dl_cursor,
        JFG_GFX_SETPRIMCOLOR,
        0x00FF0000U | (((u32)gEngineDataVar_453 * 5U) & 0xFFU)
    );
    jfgGfxEmitDlCall(dl_cursor, &gEngineDataVar_452);
    texDPInit(dl_cursor);

    text_y = JFG_NIGHT_VISION_TEXT_START_Y;
    for (row = 0; row < JFG_NIGHT_VISION_TEXT_ROWS; row++) {
        s32 rnd = mathRnd(0, 0xFF);
        s32 bit_idx;

        for (bit_idx = 0; bit_idx < JFG_NIGHT_VISION_TEXT_BITS; bit_idx++) {
            bits_str[bit_idx] = (u8)((rnd & 1) + '0');
            rnd >>= 1;
        }
        bits_str[JFG_NIGHT_VISION_TEXT_BITS] = 0U;
        fxTinyPrint(JFG_NIGHT_VISION_TEXT_X, text_y, bits_str);
        text_y = (s16)(text_y + JFG_NIGHT_VISION_TEXT_STEP_Y);
    }
}

void fxNightVisionSkip(void) {
    gEngineDataVar_456 = 0U;
}

void fxSPDPRipple(BytePtr *dl_cursor, s32 x0, s32 y0, s32 x1, s32 y1, s32 speed) {
    OpaquePtr level_raw = levelGetLevel();
    JfgLevelRippleHeader *level = level_raw;
    u8 intensity;
    s16 base_phase_a;
    s16 base_phase_b;
    s16 base_phase_c;
    s32 phase_a;
    s32 phase_b;
    s32 phase_c;
    s32 alpha_base;
    s32 alpha_pos;
    s32 alpha_neg;
    s32 y;

    if ((level == NULL) || (level->ripple_intensity == 0U)) {
        return;
    }

    texDPTextureX(dl_cursor, NULL, 4, 0);
    jfgGfxEmitCmd(dl_cursor, JFG_GFX_RIPPLE_COMBINE_W0, JFG_GFX_RIPPLE_COMBINE_W1);

    intensity = level->ripple_intensity;
    base_phase_a = (s16)(gEngineDataVar_457 + ((speed * 0x2000) >> 4));
    base_phase_b = (s16)(gEngineDataVar_458 + ((speed * -0x3C00) >> 4));
    base_phase_c = (s16)(gEngineDataVar_459 + ((speed * 0x1800) >> 4));
    gEngineDataVar_457 = base_phase_a;
    gEngineDataVar_458 = base_phase_b;
    gEngineDataVar_459 = base_phase_c;

    phase_a = (s32)base_phase_a + (y0 * 0x400);
    phase_b = (s32)base_phase_b + (y0 * 0xBA2);
    phase_c = (s32)base_phase_c + (y0 * 0x28F);

    alpha_base = ((s32)intensity * 0x50) >> 7;
    alpha_pos = ((s32)intensity * 0x58) >> 7;
    alpha_neg = ((s32)intensity * 0x48) >> 7;

    if (y0 < y1) {
        u32 x0_field = ((u32)x0 & 0x3FFU) << 14;
        u32 x1_field = JFG_GFX_FILLRECT | (((u32)x1 & 0x3FFU) << 14);

        for (y = y0; y < y1; y++) {
            s32 sin_b = mathSin((u32)(s32)(s16)phase_b);
            s32 sin_a = mathSin((u32)(s32)(s16)phase_a);
            s32 sin_c = mathSin((u32)(s32)(s16)phase_c);
            s32 wave = ((sin_c << 6) + (sin_a * 0xC0) + (sin_b * 0x60)) >> 8;
            s32 mag;
            s32 target_r;
            s32 target_g;
            s32 target_b;
            s32 target_a;
            s32 red;
            s32 green;
            s32 blue;
            s32 alpha;
            u32 prim_rgba;

            if (wave < 0) {
                mag = -wave;
                target_a = alpha_neg;
                target_r = 8;
                target_g = 0x20;
                target_b = 0xA0;
            } else {
                mag = wave;
                target_a = alpha_pos;
                target_r = 0x80;
                target_g = 0xC0;
                target_b = 0xFF;
            }

            if (mag >= 0x10001) {
                mag = 0x10000;
            }

            phase_a += 0x400;
            phase_b += 0xBA2;
            phase_c += 0x28F;

            red = (((target_r - 0x20) * mag) >> 16) + 0x20;
            green = (((target_g - 0x78) * mag) >> 16) + 0x78;
            blue = (((target_b - 0xFF) * mag) >> 16) + 0xFF;
            alpha = (((target_a - alpha_base) * mag) >> 16) + alpha_base;

            prim_rgba = ((u32)red << 24)
                | (((u32)green & 0xFFU) << 16)
                | (((u32)blue & 0xFFU) << 8)
                | ((u32)alpha & 0xFFU);

            jfgGfxEmitCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, prim_rgba);
            jfgGfxEmitCmd(
                dl_cursor,
                x1_field | (((u32)(y + 1) & 0x3FFU) << 2),
                x0_field | (((u32)y & 0x3FFU) << 2)
            );
            jfgGfxEmitCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
        }
    }

    texDPInit(dl_cursor);
}

void fxQueueScreenEffect(
    s32 src_fb,
    s16 src_w,
    s16 src_h,
    s16 dst_x0,
    s32 dst_y0,
    s32 dst_x1,
    s32 dst_y1,
    s32 prim_color
) {
    if (gEngineDataVar_464 < JFG_MAX_SCREEN_EFFECTS) {
        OpaquePtr queue_raw = &gEngineStateVar_519;
        JfgScreenEffectEntry *queue = queue_raw;
        JfgScreenEffectEntry *entry = &queue[gEngineDataVar_464];

        gEngineDataVar_464 += 1;
        entry->src_fb = src_fb;
        entry->src_w = src_w;
        entry->src_h = src_h;
        entry->dst_x0 = dst_x0;
        entry->dst_y0 = (s16)dst_y0;
        entry->dst_x1 = (s16)dst_x1;
        entry->dst_y1 = (s16)dst_y1;
        entry->prim_color = prim_color;
    }
}

void fxUnQueueScreenEffect(BytePtr *dl_cursor) {
    OpaquePtr queue_raw = &gEngineStateVar_519;
    JfgScreenEffectEntry *queue = queue_raw;
    s32 idx;

    for (idx = 0; idx < gEngineDataVar_464; idx++) {
        JfgScreenEffectEntry *entry = &queue[idx];

        fxScreenEffect(
            dl_cursor,
            entry->src_fb,
            (s32)entry->src_w,
            (s32)entry->src_h,
            (s32)entry->dst_x0,
            (s32)entry->dst_y0,
            (s32)entry->dst_x1,
            (s32)entry->dst_y1,
            jfgWordToColorArg(entry->prim_color)
        );
    }

    gEngineDataVar_464 = 0;
}

void fxScreenEffect(
    BytePtr *dl_cursor,
    s32 src_fb,
    s32 src_w,
    s32 src_h,
    s32 dst_x0,
    s32 dst_y0,
    s32 dst_x1,
    s32 dst_y1,
    s32 *prim_color
) {
    OpaquePtr tex_dl_raw;
    JfgGfxCommand *tex_dl;
    s32 video_mode = viGetVideoMode();
    s32 y_cur;
    s32 y_end;
    u32 fb_addr;
    s32 fb_row_step;

    (void)src_h;

    if ((video_mode == JFG_VI_MODE_HI_RES_A) || (video_mode == JFG_VI_MODE_HI_RES_B)) {
        tex_dl_raw = &gEngineDataVar_463;
    } else {
        tex_dl_raw = &gEngineDataVar_462;
    }
    tex_dl = tex_dl_raw;

    if (gEngineDataVar_454 != 0) {
        u32 night_prim_rgba = ((u32)gEngineStateVar_513 << 24)
            | ((u32)gEngineStateVar_514 << 16)
            | ((u32)gEngineStateVar_515 << 8)
            | 0xFFU;
        u32 night_env_rgba = ((u32)gEngineStateVar_516 << 24)
            | ((u32)gEngineStateVar_517 << 16)
            | ((u32)gEngineStateVar_518 << 8)
            | 0xFFU;

        gEngineDataVar_454 = 0;
        jfgGfxEmitDlCall(dl_cursor, &gEngineDataVar_461);
        jfgGfxEmitCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, night_prim_rgba);
        jfgGfxEmitCmd(dl_cursor, JFG_GFX_SETENVCOLOR, night_env_rgba);
    } else {
        jfgGfxEmitDlCall(dl_cursor, &gEngineDataVar_460);
        jfgGfxEmitCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, jfgColorArgToWord(prim_color));
    }

    y_cur = dst_y0 * 4;
    y_end = dst_y1 * 4;
    fb_row_step = src_w * 8;
    fb_addr = (u32)src_fb + (u32)(src_w * dst_y0 * 2);

    if (y_cur < y_end) {
        u32 tex_dl_body_phys = jfgGfxPhysAddr(&tex_dl[1]);
        u32 rect_w0_base = JFG_GFX_TEXRECT | ((((u32)dst_x1 * 4U) & 0xFFFU) << 12);
        u32 rect_w1_base = (((u32)dst_x0 * 4U) & 0xFFFU) << 12;
        u32 tex_coord_w1 = (u32)(dst_x0 << 5) << 16;

        while (y_cur < y_end) {
            s32 y_start = y_cur;

            jfgGfxEmitCmd(dl_cursor, tex_dl->word0, fb_addr);
            jfgGfxEmitCmd(dl_cursor, JFG_GFX_DL_PHYS_7_CMDS, tex_dl_body_phys);

            y_cur += 0x10;
            fb_addr += (u32)fb_row_step;
            if (y_cur > y_end) {
                y_cur = y_end;
            }

            jfgGfxEmitCmd(
                dl_cursor,
                rect_w0_base | ((u32)y_cur & 0xFFFU),
                rect_w1_base | ((u32)y_start & 0xFFFU)
            );
            jfgGfxEmitCmd(dl_cursor, JFG_GFX_TEXRECT_COORD, tex_coord_w1);
            jfgGfxEmitCmd(dl_cursor, JFG_GFX_TEXRECT_DELTA, JFG_GFX_TEXRECT_DELTA_1X);
        }
    }

    texDPInit(dl_cursor);
    jfgGfxEmitCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, 0xFFFFFFFFU);
    jfgGfxEmitCmd(dl_cursor, JFG_GFX_SETENVCOLOR, 0xFFFFFFFFU);
}

s32 ai_helper_21(void) {
    s32 *space_a = jfgCpuTexSlotsA();
    s32 *space_b = jfgCpuTexSlotsB();
    s32 *callbacks = jfgCpuTexSlotCallbacks();
    s32 slot;

    gEngineStateVar_523 = 0;

    for (slot = JFG_CPU_TEX_SLOTS - 1; slot >= 0; slot--) {
        space_a[slot] = 0;
        space_b[slot] = 0;
        *jfgCpuTexTrapFlagAtEnd(slot) = (u8)jfgIsTrapDanglingJumpSlot(callbacks[slot]);
    }

    return 0;
}

s32 fxGenerateTextures(void) {
    s32 *callbacks = jfgCpuTexSlotCallbacks();
    s32 *descs = jfgCpuTexSlotDescs();
    s32 slot;

    for (slot = JFG_CPU_TEX_SLOTS - 1; slot >= 0; slot--) {
        if ((gEngineStateVar_523 & (1 << slot)) != 0) {
            runlinkEnsureJumpIsValid(&callbacks[slot]);
            if (callbacks[slot] != 0) {
                jfgInvokeCpuTexCallback(callbacks[slot], slot, descs[slot], 0);
            }
        }
    }

    gEngineStateVar_523 = 0;
    return 0;
}

void fxCpuTextureRequired(s32 slot_id, OpaquePtr tex_desc_raw) {
    JfgCpuTextureDesc *tex_desc = tex_desc_raw;
    s32 *space_a = jfgCpuTexSlotsA();
    s32 *space_b = jfgCpuTexSlotsB();
    s32 *descs = jfgCpuTexSlotDescs();
    s32 *callbacks = jfgCpuTexSlotCallbacks();
    s32 slot = slot_id - 1;

    gEngineStateVar_523 |= (1 << slot);
    descs[slot] = jfgOpaqueToWord(tex_desc_raw);

    if (space_a[slot] == 0) {
        s32 buf_size = (s32)tex_desc->width * (s32)tex_desc->height;
        BytePtr buf_a = mmAlloc(buf_size, 0xFFFF);
        BytePtr buf_b;

        space_a[slot] = jfgOpaqueToWord(buf_a);
        buf_size = (s32)tex_desc->width * (s32)tex_desc->height;
        buf_b = mmAlloc(buf_size, 0xFFFF);
        space_b[slot] = jfgOpaqueToWord(buf_b);

        if ((buf_a == NULL) || (buf_b == NULL)) {
            space_a[slot] = 0;
            space_b[slot] = 0;
        } else {
            s32 i;

            for (i = 0; i < buf_size; i++) {
                buf_a[i] = 0U;
                buf_b[i] = 0U;
            }
            runlinkEnsureJumpIsValid(&callbacks[slot]);
            if (callbacks[slot] != 0) {
                jfgInvokeCpuTexCallback(callbacks[slot], slot, descs[slot], 1);
            }
        }
    }
}

s32 fxCpuTextureFlush(void) {
    s32 *space_a = jfgCpuTexSlotsA();
    s32 *space_b = jfgCpuTexSlotsB();
    s32 *callbacks = jfgCpuTexSlotCallbacks();
    s32 trap_word = jfgTrapDanglingJumpSlotWord();
    s32 slot;

    for (slot = JFG_CPU_TEX_SLOTS - 1; slot >= 0; slot--) {
        if (space_a[slot] != 0) {
            /* TODO: binary passes space_a[slot] and space_b[slot]; game_api.h types mmFree(void). */
            mmFree();
            mmFree();
            space_a[slot] = 0;
            space_b[slot] = 0;
        }
        if (*jfgCpuTexTrapFlagAtEnd(slot) != 0U) {
            callbacks[slot] = trap_word;
        }
    }

    gEngineStateVar_523 = 0;
    return 0;
}
