/* Low-pass filter command builder, LFO modulation, envelope mixer, fast trig, and Controller Pak PFS inode helpers. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b18.h"

OpaquePtr _n_filterBuffer(OpaquePtr filter_raw, s32 buf_index, s32 out_shift, OpaquePtr cmd_list_raw) {
    GsAlFilterBuffer *filter = filter_raw;
    GsAudioCmd *cmd = cmd_list_raw;
    s16 dmem_hi = (s16)(out_shift >> 8);
    s32 buf_phys;
    u32 word0;
    u32 word1;

    cmd = audPushCmd(cmd, GS_ACMD_FILTER, (u32)audPtrVirtToPhys(filter->state));

    word0 = (((u32)filter->first & 0xFFU) << 16) | GS_ACMD_RESAMPLE_STATE | ((u32)(u16)filter->count & 0xFFFFU);
    buf_phys = osVirtualToPhysical(filter->dram_bufs[buf_index], NULL, 0);
    word1 = ((u32)buf_phys & 0x00FFFFFFU) | (((u32)(u8)dmem_hi) << 24);
    cmd = audPushCmd(cmd, word0, word1);

    filter->first = 0;
    return cmd;
}

f32 _doModFunc(OpaquePtr mod_raw, s32 sample_count) {
    GsAlModState *mod = mod_raw;
    f32 tri_val;

    mod->phase += mod->rate * (f32)sample_count;
    if (mod->phase > 2.0f) {
        mod->phase -= 4.0f;
    }

    tri_val = mod->phase;
    if (tri_val < 0.0f) {
        tri_val = -tri_val;
    }
    tri_val -= 1.0f;
    return mod->depth * tri_val;
}

OpaquePtr audio_helper_20(OpaquePtr voice_raw, s16 *out_len, s32 scratch, s32 sample_count, OpaquePtr cmd_list_raw) {
    GsAlEnvMixerState *voice = voice_raw;
    GsAudioCmd *cmd = cmd_list_raw;
    OpaquePtr pan_left_raw = &gEngineDataVar_529;
    OpaquePtr pan_right_raw = &gEngineDataVar_530;
    const s16 *pan_left_tbl = pan_left_raw;
    const s16 *pan_right_tbl = pan_right_raw;

    (void)scratch;

    if ((voice->motion != 1) || (sample_count == 0)) {
        return cmd;
    }

    cmd = n_alLPFilterPull(voice, out_len, sample_count, cmd);
    if (voice->first != 0) {
        s32 dram_phys;
        u32 word0;
        u32 word1;

        voice->first = 0;
        voice->ltgt = (s16)(((s32)((u32)(s32)pan_left_tbl[voice->pan] * (u32)(s32)voice->vol)) >> 15);
        voice->lratm = audio_helper_21((f32)voice->ltvol, (f32)voice->ltgt, voice->seg_end, &voice->lratl);
        voice->rtgt = (s16)(((s32)((u32)(s32)pan_right_tbl[-voice->pan] * (u32)(s32)voice->vol)) >> 15);
        voice->rratm = audio_helper_21((f32)voice->rtvol, (f32)voice->rtgt, voice->seg_end, &voice->rratl);

        word0 = ((u32)(u16)voice->ltvol) | 0x09060000U;
        word1 = (((u32)(u16)voice->dry_amt) << 16) | ((u32)(u16)voice->wet_amt);
        cmd = audPushCmd(cmd, word0, word1);

        word0 = ((u32)(u16)voice->rtgt) | 0x09040000U;
        word1 = (((u32)(u16)voice->rratm) << 16) | ((u32)(u16)voice->rratl);
        cmd = audPushCmd(cmd, word0, word1);

        word0 = ((u32)(u16)voice->ltgt) | 0x09000000U;
        word1 = (((u32)(u16)voice->lratm) << 16) | ((u32)(u16)voice->lratl);
        cmd = audPushCmd(cmd, word0, word1);

        word0 = ((u32)(u16)voice->rtvol) | 0x03010000U;
        dram_phys = osVirtualToPhysical(voice->dram_buf, NULL, 0);
        cmd = audPushCmd(cmd, word0, (u32)dram_phys);
    } else {
        s32 dram_phys = osVirtualToPhysical(voice->dram_buf, NULL, 0);
        cmd = audPushCmd(cmd, GS_ACMD_ENVMIXER, (u32)dram_phys);
    }

    *out_len = (s16)(*out_len + GS_AL_PAN_OUT_BYTES);
    voice->delta += GS_AL_PAN_STEP_SAMPLES;
    return cmd;
}

s16 audio_helper_21(f32 start_vol, f32 end_vol, s32 num_samples, s16 *rate_frac_out) {
    f32 cur_start = start_vol;
    f32 cur_end = end_vol;
    f32 inv_samples;
    f32 step;
    f32 frac;
    f32 scaled_frac;
    s16 int_part;
    s16 carry;
    s32 frac_fixed;

    if (num_samples == 0) {
        if (cur_start <= cur_end) {
            *rate_frac_out = -1;
            return 0x7FFF;
        }
        *rate_frac_out = 0;
        return (s16)(-0x8000);
    }

    inv_samples = 1.0f / (f32)num_samples;
    if (cur_end < 1.0f) {
        cur_end = 1.0f;
    }
    if (cur_start <= 0.0f) {
        cur_start = 1.0f;
    }

    step = (cur_end - cur_start) * inv_samples * 8.0f;
    int_part = (s16)(s32)step;
    frac = step - (f32)int_part;
    int_part = (s16)(int_part - 1);
    frac += 1.0f;
    carry = (s16)(s32)frac;
    int_part = (s16)(int_part + carry);
    frac -= (f32)carry;
    scaled_frac = gEngineDataVar_1063 * frac;

    if (scaled_frac >= 2147483648.0f) {
        if (scaled_frac < 4294967296.0f) {
            frac_fixed = (s32)((u32)scaled_frac);
        } else {
            frac_fixed = -1;
        }
    } else {
        frac_fixed = (s32)scaled_frac;
        if (frac_fixed < 0) {
            frac_fixed = -1;
        }
    }

    *rate_frac_out = (s16)frac_fixed;
    return int_part;
}

s16 audio_helper_22(s16 cur_vol, s32 num_samples, s16 rate_int, s32 rate_frac) {
    s32 steps = num_samples >> 3;
    s32 frac_delta;
    s32 total_delta;

    if (steps == 0) {
        return cur_vol;
    }

    frac_delta = (s32)(((u32)(rate_frac & 0xFFFF) * (u32)steps)) >> 16;
    total_delta = frac_delta + ((s32)rate_int * steps);
    return (s16)(cur_vol + total_delta);
}

f32 atan2f(f32 y, f32 x) {
    f32 angle = 0.0f;
    f32 hypot_len;

    if (y == 0.0f) {
        if (x >= 0.0f) {
            angle = 0.0f;
        } else {
            angle = gEngineDataVar_1064;
        }
    } else if (x == 0.0f) {
        if (y > 0.0f) {
            angle = gEngineDataVar_1065;
        } else {
            angle = gEngineDataVar_1066;
        }
    } else {
        hypot_len = sqrtf((y * y) + (x * x));
        if (x < y) {
            angle = acosf(x / hypot_len);
            if (y < 0.0f) {
                angle = gEngineDataVar_1067 - angle;
            }
        } else {
            angle = gEngineDataVar_1068 - acosf(y / hypot_len);
            if (x < 0.0f) {
                angle = gEngineDataVar_1069 - angle;
            }
            if (angle < 0.0f) {
                angle += gEngineDataVar_1070;
            }
        }
    }

    return angle;
}

s32 *audio_helper_23(s32 *cmd_list, OpaquePtr load_state_raw, s32 sample_count, s32 dma_len, s16 dmem_addr, s16 out_addr, s32 flags) {
    GsAlAdpcmLoadState *load_state = load_state_raw;
    OpaquePtr cmd_raw = cmd_list;
    GsAudioCmd *cmd = cmd_raw;
    OpaquePtr out_raw;
    s32 align_off = 0;
    u32 word0;
    u32 word1;

    if (dma_len > 0) {
        s32 dma_addr = load_state->dma_cb(load_state->dma_offset, dma_len, load_state->dma_arg2);
        s32 total_len;

        align_off = dma_addr & 7;
        total_len = dma_len + align_off;
        word0 = ((u32)(((total_len - (total_len & 7)) + 8) & 0xFFF) << 12) | GS_ACMD_LOADBUFF | ((u32)out_addr & 0xFFFU);
        word1 = (u32)(dma_addr - align_off);
        cmd = audPushCmd(cmd, word0, word1);
    }

    if ((flags & 2) != 0) {
        cmd = audPushCmd(cmd, GS_ACMD_SETLOOP, (u32)load_state->loop_addr & 0x1FFFFFFFU);
    }

    word0 = ((u32)load_state->state_addr & 0x00FFFFFFU) | GS_ACMD_ADPCM;
    word1 = (((u32)flags & 0xFU) << 28) |
            (((u32)(sample_count * 2) & 0xFFFU) << 16) |
            (((u32)align_off & 0xFU) << 12) |
            ((u32)dmem_addr & 0xFFFU);
    cmd = audPushCmd(cmd, word0, word1);

    load_state->first = 0;
    out_raw = cmd;
    return out_raw;
}

f32 acosf(f32 x) {
    s16 fixed_x;
    u16 angle_u16;

    if (x >= 1.0f) {
        fixed_x = 0x7FFF;
    } else if (x <= -1.0f) {
        fixed_x = -0x7FFF;
    } else {
        fixed_x = (s16)(s32)(x * gEngineDataVar_1075);
    }

    angle_u16 = acoss(fixed_x);
    return ((f32)angle_u16 * gEngineDataVar_1076) / gEngineDataVar_1077;
}

s32 tableval(s32 key) {
    OpaquePtr table_raw;
    const u16 *table;
    s32 mask;
    s32 shift;
    s32 idx;
    s32 entry0;
    s32 entry1;

    if (key >= 0x7FE0) {
        mask = 7;
        shift = 3;
        table_raw = &gEngineDataVar_533;
        key -= 0x7FE0;
    } else if (key >= 0x7800) {
        mask = 0x1F;
        shift = 5;
        table_raw = &gEngineDataVar_532;
        key -= 0x7800;
    } else {
        mask = 0x1FF;
        shift = 9;
        table_raw = &gEngineDataVar_531;
    }

    table = table_raw;
    idx = key >> shift;
    entry0 = (s32)table[idx];
    entry1 = (s32)table[idx + 1];
    return entry0 - (((entry0 - entry1) * (key & mask)) >> shift);
}

u16 acoss(s16 x) {
    s32 abs_x = (x >= 0) ? (s32)x : -(s32)x;
    s32 val = tableval(abs_x);

    if (x < 0) {
        val = 0xFFFF - val;
    }
    return (u16)val;
}

s16 asins(s16 x) {
    s32 abs_x = (x >= 0) ? (s32)x : -(s32)x;
    s32 val = tableval(abs_x);

    if (x >= 0) {
        val = 0x7FFF - val;
    } else {
        val -= 0x8000;
    }
    return (s16)val;
}

void audio_helper_24(s32 pad_len, BytePtr dst) {
    u8 cmd_pkt[0x27] = { 0xFFU, 0x23U, 0x01U, 0x03U, 0xC0U, 0U };

    cmd_pkt[5] = (u8)(__osContAddressCrc(0x600, pad_len) | 0xC000);
    if (pad_len > 0) {
        memset(dst, 0, (size_t)pad_len);
        dst += pad_len;
    }

    memcpy(dst, cmd_pkt, sizeof(cmd_pkt));
    dst[0x27] = 0xFEU;
}

s32 corrupted_init(OpaquePtr pfs_raw, OpaquePtr cache_raw) {
    JfgPfsHandle *pfs = pfs_raw;
    JfgPfsInodeCache *cache = cache_raw;
    JfgPfsInode local_inode;
    s32 bank;

    memset(cache->map, 0, sizeof(cache->map));
    cache->bank = JFG_PFS_BANK_UNSET;

    for (bank = 0; bank < (s32)pfs->banks; bank++) {
        s32 start_page = (bank > 0) ? 1 : pfs->inode_start_page;
        s32 ret = __osPfsRWInode(pfs, &local_inode, 0, bank);
        s32 page;

        if ((ret != 0) && (ret != JFG_PFS_ERR_CONTRFAIL)) {
            return ret;
        }

        for (page = start_page; page < JFG_PFS_INODE_PAGES; page++) {
            JfgPfsInodeUnit entry = local_inode.inode_page[page];
            u16 ipage = jfgPfsInodeUnitVal(entry);

            if (((s32)ipage >= pfs->inode_start_page) && ((u8)bank != entry.bank)) {
                u32 map_idx = (((u32)entry.bank & 7U) << 5) + (((u32)entry.page & 0x7FU) >> 2);
                cache->map[map_idx] |= (u8)(1U << (bank & 7));
            }
        }
    }

    return 0;
}

s32 corrupted(OpaquePtr pfs_raw, u8 target_unit, BytePtr cache_raw) {
    JfgPfsHandle *pfs = pfs_raw;
    OpaquePtr cache_opaque = cache_raw;
    JfgPfsInodeCache *cache = cache_opaque;
    JfgPfsInodeUnit target;
    u16 target_ipage;
    u32 map_idx;
    s32 matches = 0;
    s32 bank;

    target.bank = target_unit;
    target.page = 0U;
    target_ipage = jfgPfsInodeUnitVal(target);
    map_idx = (((u32)target.bank & 7U) << 5) + (((u32)target.page & 0x7FU) >> 2);

    for (bank = 0; bank < (s32)pfs->banks; bank++) {
        s32 start_page = (bank > 0) ? 1 : pfs->inode_start_page;

        if ((target.bank == (u8)bank) || ((cache->map[map_idx] & (1U << (bank & 7))) != 0U)) {
            if (cache->bank != (u8)bank) {
                s32 ret = __osPfsRWInode(pfs, &cache->inode, 0, bank);

                if ((ret != 0) && (ret != JFG_PFS_ERR_CONTRFAIL)) {
                    return ret;
                }
                cache->bank = (u8)bank;
            }

            if ((matches < JFG_PFS_ERR_CORRUPT_LIMIT) && (start_page < JFG_PFS_INODE_PAGES)) {
                s32 page;

                for (page = start_page; (matches < JFG_PFS_ERR_CORRUPT_LIMIT) && (page < JFG_PFS_INODE_PAGES); page++) {
                    if (jfgPfsInodeUnitVal(cache->inode.inode_page[page]) == target_ipage) {
                        matches++;
                    }
                }
            }

            if (matches >= JFG_PFS_ERR_CORRUPT_LIMIT) {
                return JFG_PFS_ERR_CORRUPT_LIMIT;
            }
        }
    }

    return matches;
}
