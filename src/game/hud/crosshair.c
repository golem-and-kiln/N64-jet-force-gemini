/* Debug bitmap text rendering, RMON fault transmission, stack trace probe, and level effect pool management. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b09.h"

s32 hud_helper_34(s32 x, s32 y, u16 *glyph_rows) {
    s32 fb_width = 0;
    s32 fb_height = 0;
    OpaquePtr fb_raw = otherScreen;
    u16 *fb = fb_raw;
    u16 *row_dst;
    OpaquePtr pal_raw;
    const u16 *palette;
    s32 scanline_repeat;
    s32 row;

    viGetCurrentSize(&fb_width, &fb_height);
    row_dst = &fb[(y * fb_width) + x];

    if (gEngineDataVar_410 == 2) {
        pal_raw = &gEngineDataVar_414;
    } else if (gEngineDataVar_410 == 0) {
        pal_raw = &gEngineDataVar_412;
    } else {
        pal_raw = &gEngineDataVar_413;
    }
    palette = pal_raw;

    for (row = 0; row < JFG_CPU_FONT_ROW_COUNT; row++) {
        s32 line;

        scanline_repeat = (gEngineDataVar_409 != 0) ? 2 : 1;
        for (line = 0; line < scanline_repeat; line++) {
            u16 row_bits = glyph_rows[row];
            u16 *dst = row_dst;

            while (row_bits != 0U) {
                *dst = palette[row_bits & 3U];
                dst++;
                row_bits = (u16)(row_bits >> 2);
            }
            row_dst += fb_width;
        }
    }

    return 0;
}

void hud_helper_35(s32 x, s32 y, BytePtr text) {
    OpaquePtr font_raw = &gEngineDataVar_411;
    u16 *font_table = font_raw;
    s32 cur_x = x;
    s32 cur_y = y;
    u8 ch = *text;

    while (ch != 0U) {
        u8 upper = ch;

        text++;
        if ((ch >= 'a') && (ch <= 'z')) {
            upper = (u8)(ch - 0x20U);
        }

        if (upper == '\n') {
            cur_y += 6;
            cur_x = 0x20;
        } else if (upper == '\t') {
            cur_x = (cur_x - (cur_x & 0xF)) + 0x10;
        } else if (upper == ' ') {
            cur_x += 4;
        } else if ((upper >= JFG_CPU_FONT_FIRST_CHAR) && (upper <= JFG_CPU_FONT_LAST_CHAR)) {
            s32 glyph_idx = (s32)upper - JFG_CPU_FONT_FIRST_CHAR;

            hud_helper_34(cur_x, cur_y, &font_table[glyph_idx * JFG_CPU_FONT_GLYPH_WORDS]);
            cur_x += 8;
        }

        ch = *text;
    }
}

void cpuXYPrintf(s32 x, s32 y, s32 fmt_addr, s32 first_arg) {
    u8 text_buf[260];
    s32 draw_y = y;

    hudFormatBufferVa(text_buf, fmt_addr, &first_arg);
    if (gEngineDataVar_409 != 0) {
        s32 adj_y = (gEngineDataVar_409 == 1) ? (y - 8) : (y - 0x68);

        if ((adj_y < 0) || (adj_y >= JFG_CPU_PRINTF_Y_LIMIT)) {
            return;
        }
        draw_y = adj_y * 2;
    }
    hud_helper_35(x, draw_y, text_buf);
}

s32 hud_helper_36(void) {
    s32 fb_width = 0;
    s32 fb_height = 0;
    s32 pixel_count;
    OpaquePtr fb_raw;
    u16 *fb;
    s32 i;

    viGetCurrentSize(&fb_width, &fb_height);
    pixel_count = fb_width * fb_height;
    if (pixel_count == 0) {
        return -1;
    }

    fb_raw = otherScreen;
    fb = fb_raw;
    for (i = 0; i < pixel_count; i++) {
        fb[i] = 0U;
    }

    return 0;
}

void __rmonSendFault(s32 fault_buf_addr) {
    u32 sent = 0U;

    do {
        sent += hudRmonSendFaultChunk(fault_buf_addr, sent, JFG_RMON_FAULT_PACKET_BYTES);
    } while (sent < JFG_RMON_FAULT_PACKET_BYTES);
}

OpaquePtr diCpuTraceCurrentStack(void) {
    u8 stack_marker = 0U;
    volatile OpaquePtr sp = &stack_marker;

    return sp;
}

void fxInitLevelEffects(void) {
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgLevelEffect *effects = pool_raw;
    s32 i;

    for (i = 0; i < JFG_LEVEL_EFFECT_COUNT; i++) {
        effects[i].type = JFG_LEVEL_EFFECT_TYPE_NONE;
        effects[i].allocated = 0U;
    }
}

void fxAddLevelEffect(s32 type, f32 x, f32 y, f32 z, s16 rot_x, s16 rot_y, s16 rot_z, f32 scale, s32 duration) {
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgLevelEffect *effects = pool_raw;
    JfgLevelEffect *slot = NULL;
    OpaquePtr slot_raw;
    s32 i;

    for (i = 0; i < JFG_LEVEL_EFFECT_COUNT; i++) {
        if (effects[i].type == JFG_LEVEL_EFFECT_TYPE_NONE) {
            slot = &effects[i];
            break;
        }
    }

    if (slot == NULL) {
        u8 best_alloc = effects[0].allocated;

        slot = &effects[0];
        for (i = 1; i < JFG_LEVEL_EFFECT_COUNT; i++) {
            if (effects[i].allocated == 0U) {
                if ((best_alloc != 0U) || (slot->age < effects[i].age)) {
                    best_alloc = 0U;
                    slot = &effects[i];
                }
            } else if ((best_alloc != 0U) && (slot->age < effects[i].age)) {
                slot = &effects[i];
            }
        }
    }

    slot_raw = slot;
    if (slot->allocated != 0U) {
        hud_helper_39(slot_raw);
    }

    slot->rot_x = rot_x;
    slot->rot_y = rot_y;
    slot->rot_z = rot_z;
    slot->type = (u8)type;
    slot->scale = scale;
    slot->pos.x = x;
    slot->pos.y = y;
    slot->pos.z = z;
    slot->age = 0;
    slot->timer = (s16)duration;
    slot->level_id = (s16)levelGetNumber();
    slot->anim_frame = 0.0f;

    hud_helper_37(slot_raw);
    hud_helper_38(slot_raw);
}

void fxClearLevelEffects(void) {
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgLevelEffect *effects = pool_raw;
    s32 i;

    for (i = 0; i < JFG_LEVEL_EFFECT_COUNT; i++) {
        if (effects[i].allocated != 0U) {
            OpaquePtr slot_raw = &effects[i];

            hud_helper_39(slot_raw);
        }
        effects[i].type = JFG_LEVEL_EFFECT_TYPE_NONE;
    }
}

void fxLevelFreeLevelEffects(void) {
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgLevelEffect *effects = pool_raw;
    s32 i;

    for (i = 0; i < JFG_LEVEL_EFFECT_COUNT; i++) {
        if (effects[i].allocated != 0U) {
            OpaquePtr slot_raw = &effects[i];

            hud_helper_39(slot_raw);
        }
    }
}

void fxLevelAllocateLevelEffects(s32 level_id) {
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgLevelEffect *effects = pool_raw;
    s32 i;

    for (i = 0; i < JFG_LEVEL_EFFECT_COUNT; i++) {
        if ((effects[i].type != JFG_LEVEL_EFFECT_TYPE_NONE) && (level_id == (s32)effects[i].level_id)) {
            OpaquePtr slot_raw = &effects[i];

            hud_helper_38(slot_raw);
        }
    }
}

void hud_helper_37(s32 *effect_raw) {
    (void)effect_raw;
}

void hud_helper_38(s32 *effect_raw) {
    OpaquePtr raw = effect_raw;
    JfgLevelEffect *effect = raw;

    if (effect->allocated == 0U) {
        if (effect->type == JFG_LEVEL_EFFECT_TYPE_SPR) {
            effect->sprite = texLoadSprite(JFG_LEVEL_EFFECT_SPRITE_ID, 0);
        }
        effect->allocated = 1U;
    }
}

void hud_helper_39(s32 *effect_raw) {
    OpaquePtr raw = effect_raw;
    JfgLevelEffect *effect = raw;

    if (effect->allocated != 0U) {
        if (effect->type == JFG_LEVEL_EFFECT_TYPE_SPR) {
            texFreeSprite(effect->sprite);
        }
        effect->allocated = 0U;
    }
}

void fxUpdateLevelEffects(s32 delta_time) {
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgLevelEffect *effects = pool_raw;
    s32 i;

    for (i = 0; i < JFG_LEVEL_EFFECT_COUNT; i++) {
        if (effects[i].type != JFG_LEVEL_EFFECT_TYPE_NONE) {
            effects[i].timer = (s16)(effects[i].timer - delta_time);
            effects[i].age = (s16)(effects[i].age + delta_time);
            if (effects[i].timer <= 0) {
                effects[i].timer = 0;
                if (effects[i].allocated != 0U) {
                    OpaquePtr slot_raw = &effects[i];

                    hud_helper_39(slot_raw);
                }
                effects[i].type = JFG_LEVEL_EFFECT_TYPE_NONE;
            } else if (effects[i].type == JFG_LEVEL_EFFECT_TYPE_SPR) {
                s32 sprite_frames = 1;

                if (texAnimateSprite(effects[i].sprite, &sprite_frames, 0x0F, &effects[i].anim_frame, delta_time) != 0) {
                    effects[i].timer = 0;
                }
            }
        }
    }
}
