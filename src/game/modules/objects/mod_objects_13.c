/* Procedural torch fire IA88 texture generator module. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b05.h"

static s16 torchComputeIA88Texel(u8 heat) {
    s32 alpha_scale = (s32)heat >> JFG_TORCH_FIRE_ALPHA_NIBBLE_SHIFT;
    s32 alpha = (alpha_scale == 0) ? (s32)heat : ((s32)heat * alpha_scale);
    s32 intensity = (s32)heat + JFG_TORCH_FIRE_INTENSITY_BIAS;

    if (intensity > JFG_TORCH_FIRE_BYTE_MAX) {
        intensity = JFG_TORCH_FIRE_BYTE_MAX;
    }
    if (alpha > JFG_TORCH_FIRE_BYTE_MAX) {
        alpha = JFG_TORCH_FIRE_BYTE_MAX;
    }
    return (s16)((intensity << 8) | alpha);
}

void GenerateTorchFireTex(s32 buf_idx, OpaquePtr tex_raw, s32 unused_arg2, s32 unused_arg3) {
    JfgB05TorchTexHeader *tex = tex_raw;
    s32 width = (s32)tex->width;
    s32 height = (s32)tex->height;
    u8 *src_buf = (gMod065_generatetorchfiretex_data_1 != 0) ? jfgB05GetCpuTexBufA(buf_idx) : jfgB05GetCpuTexBufB(buf_idx);
    u8 *dst_buf = NULL;
    s32 seed_rows = height - JFG_TORCH_FIRE_SEED_MARGIN_ROWS;
    s32 seed_row_offset = seed_rows * width;
    s32 inner_width = width - JFG_TORCH_FIRE_SEED_MARGIN_COLS;
    u8 *seed_ptr = src_buf + seed_row_offset + JFG_TORCH_FIRE_SEED_EDGE_PAD;
    s32 half_width = width >> 1;
    const u8 *src_row = NULL;
    u8 *dst_row = NULL;
    u8 *copy_dst = NULL;
    const u8 *copy_src = NULL;
    s16 *out_tex = NULL;
    const u8 *fire_ptr = NULL;

    (void)unused_arg2;
    (void)unused_arg3;

    if (gMod065_generatetorchfiretex_data_2 == 0) {
        for (s32 rem = inner_width - 1; rem >= 0; rem--) {
            s32 edge_dist = (half_width - rem) - JFG_TORCH_FIRE_SEED_EDGE_PAD;
            if (edge_dist <= 0) {
                edge_dist = -edge_dist;
            }
            *seed_ptr++ = (u8)mathRnd(0, JFG_TORCH_FIRE_MAX_INTENSITY - (edge_dist << JFG_TORCH_FIRE_EDGE_FALLOFF_SHIFT));
        }
        gMod065_generatetorchfiretex_data_2 = 1;
    } else {
        for (s32 rem = inner_width - 1; rem >= 0; rem--) {
            s32 edge_dist = (half_width - rem) - JFG_TORCH_FIRE_SEED_EDGE_PAD;
            s32 max_val;
            s32 val;

            if (edge_dist <= 0) {
                edge_dist = -edge_dist;
            }
            max_val = JFG_TORCH_FIRE_MAX_INTENSITY - (edge_dist << JFG_TORCH_FIRE_EDGE_FALLOFF_SHIFT);
            val = mathRnd(-JFG_TORCH_FIRE_PERTURB_RANGE, JFG_TORCH_FIRE_PERTURB_RANGE) + (s32)(*seed_ptr);
            if (val > max_val) {
                val = max_val;
            }
            if (val < 0) {
                val = 0;
            }
            *seed_ptr++ = (u8)val;
        }
    }

    gMod065_generatetorchfiretex_data_1 ^= 1U;
    dst_buf = (gMod065_generatetorchfiretex_data_1 != 0) ? jfgB05GetCpuTexBufA(buf_idx) : jfgB05GetCpuTexBufB(buf_idx);

    src_row = src_buf;
    dst_row = dst_buf;
    for (s32 row = 0; row < seed_rows; row++) {
        *dst_row++ = 0;
        src_row++;
        if (width != 2) {
            const u8 *below = src_row + width;
            for (s32 x = 0; x < (width - 2); x++) {
                s32 avg = ((s32)below[0] * 4 + (s32)src_row[0] * 2 + (s32)below[-1] + (s32)below[1]) >> 3;
                if (avg < JFG_TORCH_FIRE_DECAY_THRESHOLD) {
                    avg -= 1;
                }
                if (avg < 0) {
                    avg = 0;
                }
                *dst_row++ = (u8)avg;
                src_row++;
                below++;
            }
        }
        *dst_row++ = 0;
        src_row++;
    }

    dst_row += width;
    src_row += width;
    for (s32 row = 0; row < JFG_TORCH_FIRE_LOWER_ROWS; row++) {
        *dst_row++ = 0;
        src_row++;
        if (width != 2) {
            const u8 *above = src_row - width;
            for (s32 x = 0; x < (width - 2); x++) {
                s32 avg = ((s32)above[0] + (s32)above[-1] + (s32)above[1]) >> 2;
                if (avg < JFG_TORCH_FIRE_DECAY_THRESHOLD) {
                    avg -= 1;
                }
                if (avg < 0) {
                    avg = 0;
                }
                *dst_row++ = (u8)avg;
                src_row++;
                above++;
            }
        }
        *dst_row++ = 0;
        src_row++;
    }

    copy_dst = dst_buf + seed_row_offset;
    copy_src = copy_dst - width;
    for (s32 x = 0; x < width; x++) {
        *copy_dst++ = *copy_src++;
    }

    if (height == 0) {
        return;
    }

    out_tex = tex->pixels;
    fire_ptr = dst_buf;
    for (s32 y_rem = height - 1; y_rem >= 0; y_rem--) {
        if ((y_rem & 1) != 0) {
            for (s32 x = 0; x < width; x++) {
                *out_tex++ = torchComputeIA88Texel(*fire_ptr++);
            }
        } else {
            for (s32 x = 0; x < width; x++) {
                s32 swap_offset = ((x & 2) != 0) ? -JFG_TORCH_FIRE_TMEM_SWAP_OFFSET : JFG_TORCH_FIRE_TMEM_SWAP_OFFSET;
                out_tex[x + swap_offset] = torchComputeIA88Texel(*fire_ptr++);
            }
            out_tex += width;
        }
    }
}
