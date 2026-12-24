/* Texture TMEM/tile display-list builder and sprite, texture, colour-cycle, and mix-cycle animators. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b17.h"

void render_helper_7(BytePtr *dl_cursor, OpaquePtr tex_raw, s32 tile_offset, s32 tmem_addr) {
    JfgGfxCommand *dl = jfgTexBeginGfxCursor(dl_cursor);
    Wave3bMenuRenderJfgTextureHeader *tex = tex_raw;
    u32 tex_format = (u32)(tex->format_info & 0xFU);
    s32 tex_subfmt = (s32)((tex->format_info >> 4) & 0xFU);
    u8 height = tex->height;
    u8 width = tex->width;
    s32 tile_size;
    s32 load_size;
    s32 load_round;
    s32 load_shift;
    s32 bpp_bytes;
    s32 rdp_fmt;
    s32 line_bytes;
    u32 fmt_bits;
    u32 load_size_bits;
    u32 texel_seg0;

    switch (tex_format) {
    case JFG_TEX_FMT_RGBA32:
        tile_size = 3;
        load_size = 3;
        load_round = 0;
        load_shift = 0;
        bpp_bytes = 2;
        break;
    case JFG_TEX_FMT_RGBA16:
    case JFG_TEX_FMT_IA16:
        tile_size = 2;
        load_size = 2;
        load_round = 0;
        load_shift = 0;
        bpp_bytes = 2;
        break;
    case JFG_TEX_FMT_I8:
    case JFG_TEX_FMT_IA8:
        tile_size = 1;
        load_size = 2;
        load_round = 1;
        load_shift = 1;
        bpp_bytes = 1;
        break;
    case JFG_TEX_FMT_I4:
    default:
        tile_size = 0;
        load_size = 2;
        load_round = 3;
        load_shift = 2;
        bpp_bytes = 0;
        break;
    }

    switch (tex_format) {
    case JFG_TEX_FMT_RGBA32:
    case JFG_TEX_FMT_RGBA16:
        rdp_fmt = 0;
        if ((tex_subfmt == 0) || (tex_subfmt == 2)) {
            tex->flags = (s16)(tex->flags | JFG_TEX_FLAG_XLU_PASS);
        }
        break;
    case JFG_TEX_FMT_IA16:
    case JFG_TEX_FMT_IA8:
    case JFG_TEX_FMT_IA4:
        rdp_fmt = 3;
        tex->flags = (s16)(tex->flags | JFG_TEX_FLAG_XLU_PASS);
        break;
    case JFG_TEX_FMT_I8:
    case JFG_TEX_FMT_I4:
    default:
        rdp_fmt = 4;
        break;
    }

    if (tile_size == 0) {
        line_bytes = (s32)width >> 1;
    } else {
        line_bytes = (s32)width * bpp_bytes;
    }

    fmt_bits = ((u32)(rdp_fmt & 7)) << 21;
    load_size_bits = ((u32)(load_size & 3)) << 19;
    texel_seg0 = jfgTexKseg0ToSeg0(jfgTexPixelBase(tex));

    if (tex->mipmap_count >= 2U) {
        s32 mip_count = (s32)tex->mipmap_count;
        s32 total_texels = 0;
        s32 mip;
        s32 load_dx;
        u32 settile_load_w0;

        for (mip = 0; mip < mip_count; mip++) {
            total_texels += ((s32)width >> mip) * ((s32)height >> mip);
        }

        dl->word0 = JFG_TEX_DL_CMD_SETTIMG | fmt_bits | load_size_bits;
        dl->word1 = texel_seg0;
        dl++;

        settile_load_w0 = JFG_TEX_DL_CMD_SETTILE | fmt_bits;
        dl->word0 = settile_load_w0 | load_size_bits | ((u32)tmem_addr & 0x1FFU);
        dl->word1 = JFG_TEX_DL_CMD_LOAD_TILE;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_RDPLOADSYNC;
        dl->word1 = 0U;
        dl++;

        load_dx = ((total_texels + load_round) >> load_shift) - 1;
        if (load_dx > JFG_TEX_LOADBLOCK_MAX_DX) {
            load_dx = JFG_TEX_LOADBLOCK_MAX_DX;
        }
        dl->word0 = JFG_TEX_DL_CMD_LOADBLOCK;
        dl->word1 = (((u32)load_dx & 0xFFFU) << 12) | JFG_TEX_DL_CMD_LOAD_TILE;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_RDPPIPESYNC;
        dl->word1 = 0U;
        dl++;

        for (mip = 0; mip < mip_count; mip++) {
            s32 stride_words = (line_bytes + 7) >> 3;
            u32 tile_bits = ((u32)tile_offset & 7U) << 24;
            u32 mip_bits = (u32)mip & 0xFU;

            dl->word0 = settile_load_w0 | (((u32)tile_size & 3U) << 19) |
                        (((u32)stride_words & 0x1FFU) << 9) | ((u32)tmem_addr & 0x1FFU);
            dl->word1 = tile_bits | (((u32)tex->cmt & 3U) << 18) |
                        ((((u32)tex->maskt - (u32)mip) & 0xFU) << 14) | (mip_bits << 10) |
                        (((u32)tex->cms & 3U) << 8) |
                        ((((u32)tex->masks - (u32)mip) & 0xFU) << 4) | mip_bits;
            dl++;

            dl->word0 = JFG_TEX_DL_CMD_SETTILESIZE;
            dl->word1 = tile_bits | (((((u32)width - 1U) << 2) & 0xFFFU) << 12) |
                        ((((u32)height - 1U) << 2) & 0xFFFU);
            dl++;

            tmem_addr += stride_words * (s32)height;
            tile_offset++;
            width = (u8)((s32)width >> 1);
            height = (u8)((s32)height >> 1);
            line_bytes >>= 1;
        }

        dl->word0 = JFG_TEX_DL_CMD_TEXTURE | (((u32)(mip_count - 1) & 7U) << 11);
        dl->word1 = 0U;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_ENDDL;
        dl->word1 = 0U;
        dl++;
    } else {
        u32 settile_base_w0 = JFG_TEX_DL_CMD_SETTILE | fmt_bits;
        u32 tmem_bits = (u32)tmem_addr & 0x1FFU;
        u32 wrap_mask_bits = (((u32)tex->cmt & 3U) << 18) | (((u32)tex->maskt & 0xFU) << 14) |
                             (((u32)tex->cms & 3U) << 8) | (((u32)tex->masks & 0xFU) << 4);
        s32 load_dx = ((((s32)width * (s32)height) + load_round) >> load_shift) - 1;
        s32 stride_words = (line_bytes + 7) >> 3;
        u32 tile_bits = ((u32)tile_offset & 7U) << 24;

        if (load_dx > JFG_TEX_LOADBLOCK_MAX_DX) {
            load_dx = JFG_TEX_LOADBLOCK_MAX_DX;
        }

        dl->word0 = JFG_TEX_DL_CMD_SETTIMG | fmt_bits | load_size_bits;
        dl->word1 = texel_seg0;
        dl++;

        dl->word0 = settile_base_w0 | load_size_bits | tmem_bits;
        dl->word1 = JFG_TEX_DL_CMD_LOAD_TILE | wrap_mask_bits;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_RDPLOADSYNC;
        dl->word1 = 0U;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_LOADBLOCK;
        dl->word1 = (((u32)load_dx & 0xFFFU) << 12) | JFG_TEX_DL_CMD_LOAD_TILE;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_RDPPIPESYNC;
        dl->word1 = 0U;
        dl++;

        dl->word0 = settile_base_w0 | (((u32)tile_size & 3U) << 19) |
                    (((u32)stride_words & 0x1FFU) << 9) | tmem_bits;
        dl->word1 = tile_bits | wrap_mask_bits;
        dl++;

        dl->word0 = JFG_TEX_DL_CMD_SETTILESIZE;
        dl->word1 = tile_bits | (((((u32)width - 1U) << 2) & 0xFFFU) << 12) |
                    ((((u32)height - 1U) << 2) & 0xFFFU);
        dl++;
    }

    jfgTexEndGfxCursor(dl_cursor, dl);
}

s32 texAnimateSprite(
    BytePtr sprite_raw,
    s32 *flags_ptr,
    s32 speed,
    f32 *frame_ptr,
    s32 delta_ticks
) {
    s32 flags = *flags_ptr;
    JfgSprite *spr;
    Wave3bMenuRenderJfgTextureHeader *first_tex;
    f32 cur_frame;
    f32 min_frame;
    f32 max_frame;
    f32 delta_frame;
    s32 is_loop;
    s32 is_pingpong;
    s32 wrapped = 0;

    if ((flags & JFG_SPR_ANIM_ACTIVE) == 0) {
        return 0;
    }
    if (frame_ptr == NULL) {
        return 0;
    }

    spr = jfgTexBytesAsSprite(sprite_raw);
    first_tex = spr->textures[0];
    cur_frame = *frame_ptr;
    is_loop = (flags & JFG_SPR_ANIM_LOOP) != 0;
    is_pingpong = (flags & JFG_SPR_ANIM_PINGPONG) != 0;

    if ((first_tex->flags & JFG_TEX_FLAG_ANIM_BLEND) == 0) {
        if (is_pingpong) {
            max_frame = (f32)spr->frame_count - JFG_SPR_ANIM_HALF_FRAME;
            min_frame = is_loop ? JFG_SPR_ANIM_HALF_FRAME : 0.0f;
        } else {
            min_frame = 0.0f;
            max_frame = (f32)spr->frame_count - gEngineDataVar_824;
        }
    } else {
        min_frame = 0.0f;
        if (!is_pingpong && is_loop && (first_tex->loop_flag != 0U)) {
            max_frame = (f32)spr->frame_count;
        } else {
            max_frame = (f32)spr->frame_count - 1.0f;
        }
    }

    delta_frame = (f32)(speed * delta_ticks) / JFG_SPR_ANIM_FRAME_RATE;
    if ((flags & JFG_SPR_ANIM_REVERSE) != 0) {
        cur_frame -= delta_frame;
        if (cur_frame < min_frame) {
            wrapped = 1;
            if (is_pingpong) {
                if (is_loop) {
                    cur_frame = (min_frame - cur_frame) + min_frame;
                    *flags_ptr = flags & ~JFG_SPR_ANIM_REVERSE;
                } else {
                    cur_frame = min_frame;
                }
            } else if (is_loop) {
                cur_frame += max_frame;
            } else {
                cur_frame = min_frame;
            }
        }
    } else {
        cur_frame += delta_frame;
        if (cur_frame > max_frame) {
            wrapped = 1;
            if (is_pingpong) {
                cur_frame = max_frame - (cur_frame - max_frame);
                *flags_ptr = flags | JFG_SPR_ANIM_REVERSE;
            } else if (is_loop) {
                cur_frame -= max_frame;
            } else {
                cur_frame = max_frame;
            }
        }
    }

    *frame_ptr = cur_frame;
    return wrapped;
}

void texAnimateTexSprite(OpaquePtr tex_raw, s32 *flags_ptr) {
    Wave3bMenuRenderJfgTextureHeader *tex = tex_raw;
    JfgSprite sprite_proxy;

    memset(&sprite_proxy, 0, sizeof(sprite_proxy));
    sprite_proxy.frame_count = (u8)((s32)tex->anim_limit >> 8);
    sprite_proxy.textures = &tex;
    texAnimateSprite(jfgTexSpriteProxyAsBytes(&sprite_proxy), flags_ptr, 0, NULL, 0);
}

void texAnimateTexture(OpaquePtr tex_raw, s32 *flags_ptr, s32 *frame_ptr, s32 delta_ticks) {
    Wave3bMenuRenderJfgTextureHeader *tex = tex_raw;
    s32 flags = *flags_ptr;
    s32 frame = *frame_ptr;
    s32 limit = (s32)tex->anim_limit;
    s32 step = (s32)tex->anim_speed * delta_ticks;

    if ((flags & JFG_TEX_ANIM_BLINK_BIT) != 0) {
        if ((flags & JFG_TEX_ANIM_PINGPONG_BIT) == 0) {
            if (blinkMode == JFG_TEX_BLINK_MODE_AUTO) {
                if (mathRnd(0, JFG_TEX_BLINK_PROB_MAX) >= JFG_TEX_BLINK_PROB_THRESHOLD) {
                    flags = (flags & ~JFG_TEX_ANIM_REVERSE_BIT) | JFG_TEX_ANIM_PINGPONG_BIT;
                }
            } else if (blinkMode != JFG_TEX_BLINK_MODE_HOLD_OPEN) {
                flags = (flags & ~JFG_TEX_ANIM_REVERSE_BIT) | JFG_TEX_ANIM_PINGPONG_BIT;
            }
        } else if ((flags & JFG_TEX_ANIM_REVERSE_BIT) == 0) {
            frame += step;
            if (frame >= limit) {
                if (blinkMode == JFG_TEX_BLINK_MODE_HOLD_CLOSED) {
                    frame = limit - 1;
                } else {
                    frame = ((limit * 2) - frame) - 1;
                    if (frame < 0) {
                        frame = 0;
                        flags &= JFG_TEX_ANIM_CLEAR_PP_REV_MASK;
                    } else {
                        flags |= JFG_TEX_ANIM_REVERSE_BIT;
                    }
                }
            }
        } else {
            frame -= step;
            if (frame < 0) {
                frame = 0;
                flags &= JFG_TEX_ANIM_CLEAR_PP_REV_MASK;
            }
        }
        blinkMode = JFG_TEX_BLINK_MODE_AUTO;
    } else if ((flags & JFG_TEX_ANIM_PINGPONG_BIT) != 0) {
        s32 bounced;

        if ((flags & JFG_TEX_ANIM_REVERSE_BIT) == 0) {
            frame += step;
        } else {
            frame -= step;
        }

        do {
            bounced = 0;
            if (frame < 0) {
                frame = -frame;
                flags &= ~JFG_TEX_ANIM_REVERSE_BIT;
                bounced = 1;
            }
            if (frame >= limit) {
                frame = ((limit * 2) - frame) - 1;
                flags |= JFG_TEX_ANIM_REVERSE_BIT;
                bounced = 1;
            }
        } while (bounced != 0);
    } else if ((flags & JFG_TEX_ANIM_REVERSE_BIT) == 0) {
        frame += step;
        while (frame >= limit) {
            frame -= limit;
        }
    } else {
        frame -= step;
        while (frame < 0) {
            frame += limit;
        }
    }

    *frame_ptr = frame;
    *flags_ptr = flags;
}

void initColourCycle(OpaquePtr cycle_raw, s32 table_id) {
    Wave3bMenuRenderJfgColourCycle *cycle = cycle_raw;

    cycle->table = jfgTexGetColourCycleTable(table_id);
    resetColourCycle(cycle);
}

void resetColourCycle(OpaquePtr cycle_raw) {
    Wave3bMenuRenderJfgColourCycle *cycle = cycle_raw;
    Wave3bMenuRenderJfgColourCycleTable *table = cycle->table;
    s32 ch;

    cycle->step_idx = 0;
    cycle->timer = 0;
    for (ch = 0; ch < 4; ch++) {
        cycle->rgba[ch] = table->entries[0].rgba[ch];
    }
}

void updateColourCycle(OpaquePtr cycle_raw, s32 delta_ticks) {
    Wave3bMenuRenderJfgColourCycle *cycle = cycle_raw;
    Wave3bMenuRenderJfgColourCycleTable *table = cycle->table;

    if (table->count >= 2) {
        s32 timer = cycle->timer + delta_ticks;
        s32 step;
        s32 next_step;
        s32 frac;
        s32 ch;

        cycle->timer = timer;
        while (timer >= table->total_duration) {
            timer -= table->total_duration;
            cycle->timer = timer;
        }

        step = cycle->step_idx;
        while (timer >= table->entries[step].duration) {
            timer -= table->entries[step].duration;
            cycle->timer = timer;
            step++;
            if (step >= table->count) {
                step = 0;
            }
            cycle->step_idx = step;
        }

        next_step = step + 1;
        if (next_step >= table->count) {
            next_step = 0;
        }

        frac = (timer << 16) / table->entries[step].duration;
        for (ch = 0; ch < 4; ch++) {
            s32 base_c = (s32)table->entries[step].rgba[ch];
            s32 next_c = (s32)table->entries[next_step].rgba[ch];

            cycle->rgba[ch] = (u8)(((u32)((next_c - base_c) * frac) >> 16) + (u32)base_c);
        }
    }
}

void resetMixCycle(OpaquePtr mix_raw) {
    JfgMixCycle *mix = mix_raw;
    s32 count = (s32)mix->count;
    s32 i;

    mix->step_idx = 0U;
    mix->timer = 0U;
    mix->total_duration = 0U;
    mix->value = (s32)mix->entries[0].value;

    for (i = 0; i < count; i++) {
        mix->total_duration = (u16)(mix->total_duration + mix->entries[i].duration);
    }
}

void updateMixCycle(OpaquePtr mix_raw, s32 delta_ticks) {
    JfgMixCycle *mix = mix_raw;

    if (mix->count >= 2U) {
        u16 total = mix->total_duration;
        u16 timer = (u16)(mix->timer + (u16)delta_ticks);
        u16 step;
        u16 next_step;

        mix->timer = timer;
        while (timer >= total) {
            timer = (u16)(timer - total);
            mix->timer = timer;
        }

        step = mix->step_idx;
        while (timer >= mix->entries[step].duration) {
            timer = (u16)(timer - mix->entries[step].duration);
            mix->timer = timer;
            step++;
            if (step >= mix->count) {
                step = 0U;
            }
            mix->step_idx = step;
        }

        next_step = (u16)(step + 1U);
        if (next_step >= mix->count) {
            next_step = 0U;
        }

        mix->value = (((s32)mix->entries[next_step].value * (s32)timer) /
                      (s32)mix->entries[step].duration) +
                     (s32)mix->entries[step].value;
    }
}
