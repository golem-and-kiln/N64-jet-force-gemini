/* N64 n_audio voice state mapping, bank/channel setup, oscillator stop, biquad filter coeffs, and delay buffer DMA helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b17.h"

u8 __n_voiceNeedsNoteKill(OpaquePtr seqp_raw, s32 voice_addr, s32 kill_time) {
    JfgAlCSPlayer *seqp = seqp_raw;
    OpaquePtr target_voice = audUnpackAddr(voice_addr);
    s32 accum_delta = 0;
    u8 needs_kill = 1U;
    OpaquePtr item_raw = seqp->evtq.alloc_list.next;
    JfgAlEventListItem *item = item_raw;

    while (item != NULL) {
        OpaquePtr next_raw = item->node.next;
        JfgAlEventListItem *next_item = next_raw;

        accum_delta += item->delta;
        if ((item->evt.type == JFG_AUD_EVT_NOTE_RELEASE) && (item->evt.msg.note.voice == target_voice)) {
            if (kill_time < accum_delta) {
                if (next_item != NULL) {
                    next_item->delta += item->delta;
                }
                audAlUnlink(&item->node);
                audAlLink(&item->node, &seqp->evtq.free_list);
            } else {
                needs_kill = 0U;
            }
            break;
        }
        item = next_item;
    }

    return needs_kill;
}

s32 * __n_mapVoice(OpaquePtr seqp_raw, s32 key, s32 velocity, s32 channel) {
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlVoiceState *vs = seqp->v_free_list;
    OpaquePtr vs_raw;

    key &= 0xFF;
    velocity &= 0xFF;
    channel &= 0xFF;
    if ((s32)seqp->max_voices < (s32)seqp->v_added) {
        return NULL;
    }

    if (vs != NULL) {
        seqp->v_free_list = vs->next;
        vs->next = NULL;
        if (seqp->v_alloc_head == NULL) {
            seqp->v_alloc_head = vs;
        } else {
            seqp->v_alloc_tail->next = vs;
        }
        seqp->v_alloc_tail = vs;
        vs->channel = (u8)channel;
        vs->key = (u8)key;
        vs->velocity = (u8)velocity;
        vs->voice.client_private_data = vs;
        seqp->v_added = (u8)(seqp->v_added + 1U);
    }

    vs_raw = vs;
    return vs_raw;
}

OpaquePtr __n_lookupVoice(OpaquePtr seqp_raw, s32 key, s32 channel) {
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlVoiceState *vs = seqp->v_alloc_head;

    key &= 0xFF;
    channel &= 0xFF;
    while (vs != NULL) {
        if (((s32)vs->key == key) && ((s32)vs->channel == channel)) {
            u8 phase = vs->phase;

            if ((phase != JFG_AUD_VOICE_PHASE_RELEASE) && (phase != JFG_AUD_VOICE_PHASE_SUSTAIN_REL)) {
                return vs;
            }
        }
        vs = vs->next;
    }

    return NULL;
}

s32 __n_lookupSoundQuick(OpaquePtr seqp_raw, s32 key, s32 velocity, s32 channel) {
    JfgAlCSPlayer *seqp = seqp_raw;
    Wave2MemAiJfgAlInstrument *inst;
    s32 low;
    s32 high;

    key &= 0xFF;
    velocity &= 0xFF;
    channel &= 0xFF;
    inst = seqp->chan_state[channel].instrument;
    low = 1;
    high = (s32)inst->sound_count;

    while (high >= low) {
        s32 mid = (low + high) / 2;
        Wave2MemAiJfgAlSound *sound = inst->sound_array[mid - 1];
        Wave2MemAiJfgAlKeyMap *km = sound->key_map;

        if ((key >= (s32)km->key_min) && (key <= (s32)km->key_max) &&
            (velocity >= (s32)km->velocity_min) && (velocity <= (s32)km->velocity_max)) {
            return audPackAddr(sound);
        }
        if ((key < (s32)km->key_min) || ((velocity < (s32)km->velocity_min) && (key <= (s32)km->key_max))) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return 0;
}

s16 __n_vsVol(OpaquePtr vs_raw, OpaquePtr seqp_raw) {
    JfgAlVoiceState *vs = vs_raw;
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlChanState *chan = &seqp->chan_state[vs->channel];
    s32 env_vol = (s32)((u32)vs->tremolo * (u32)vs->velocity * (u32)vs->env_gain) >> 6;
    s32 chan_vol = ((s32)chan->vol * ((s32)vs->sound->sample_volume * (s32)seqp->vol)) >> 14;
    u32 total_vol;

    if (chan->expression != 0xFFU) {
        chan_vol = (s32)(((u32)chan->expression * (u32)chan_vol + 1U) >> 8);
    }

    total_vol = ((u32)env_vol * (u32)chan_vol) >> 15;
    return (s16)total_vol;
}

s32 __n_vsMix(OpaquePtr vs_raw, OpaquePtr seqp_raw) {
    JfgAlVoiceState *vs = vs_raw;
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlChanState *chan = &seqp->chan_state[vs->channel];
    s32 fx_flag = (s32)(chan->fx_mix & 0x80U);
    s32 mix = (s32)((f32)((s32)(chan->fx_mix & 0x7FU) + (s32)(seqp->fx_mix_offset * 127.0f)) * seqp->fx_mix_scale);

    if (mix >= 0x80) {
        mix = 0x7F;
    }
    if (mix < 0) {
        mix = 0;
    }

    return (mix | fx_flag) & 0xFF;
}

s32 __n_vsDelta(OpaquePtr vs_raw, s32 cur_samples) {
    JfgAlVoiceState *vs = vs_raw;
    s32 delta = vs->env_end_time - cur_samples;

    if (delta >= 0) {
        return delta;
    }
    return JFG_AUD_DELTA_FALLBACK_US;
}

u8 __n_vsPan(OpaquePtr vs_raw, OpaquePtr seqp_raw) {
    JfgAlVoiceState *vs = vs_raw;
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlChanState *chan = &seqp->chan_state[vs->channel];
    s32 pan = ((s32)chan->pan + (s32)vs->sound->sample_pan) - 0x40;

    if (pan <= 0) {
        pan = 0;
    }
    if (pan >= 0x7F) {
        pan = 0x7F;
    }

    return (u8)pan;
}

void __n_initFromBank(OpaquePtr seqp_raw, OpaquePtr bank_raw) {
    JfgAlCSPlayer *seqp = seqp_raw;
    Wave2MemAiJfgAlBank *bank = bank_raw;
    Wave2MemAiJfgAlInstrument *inst = NULL;
    s32 ch = 0;

    while (inst == NULL) {
        inst = bank->inst_array[ch];
        ch += 1;
    }

    for (ch = 0; ch < (s32)seqp->max_channels; ch++) {
        __n_resetPerfChanState(seqp, ch);
        __n_setInstChanState(seqp, inst, ch);
    }

    if (bank->percussion != NULL) {
        __n_resetPerfChanState(seqp, ch);
        __n_setInstChanState(seqp, bank->percussion, JFG_AUD_MIDI_PERCUSSION_CH);
    }
}

void __n_initChanState(OpaquePtr seqp_raw) {
    JfgAlCSPlayer *seqp = seqp_raw;
    s32 ch;

    for (ch = 0; ch < (s32)seqp->max_channels; ch++) {
        seqp->chan_state[ch].instrument = NULL;
        __n_resetPerfChanState(seqp, ch);
    }
}

void __n_resetPerfChanState(OpaquePtr seqp_raw, s32 channel) {
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlChanState *chan = &seqp->chan_state[channel];

    chan->bank_num = 0U;
    chan->fx_mix = 0U;
    chan->pan = 0x40U;
    chan->vol = 0x7FU;
    chan->priority = 5U;
    chan->ctrl_0C = 0U;
    chan->bend_range = 0xC8;
    chan->pitch_bend = 1.0f;
    chan->ctrl_10 = 0U;
    chan->expression = 0xFFU;
    chan->ctrl_0E = 0xFFU;
    chan->ctrl_0F = 0U;
    chan->sustain = 0U;
    chan->ctrl_13 = 0U;
    chan->ctrl_12 = 0U;
    chan->ctrl_11 = 0U;
    chan->bank_msb = 0U;
}

void __n_setInstChanState(OpaquePtr seqp_raw, OpaquePtr inst_raw, s32 channel) {
    JfgAlCSPlayer *seqp = seqp_raw;
    Wave2MemAiJfgAlInstrument *inst = inst_raw;
    JfgAlChanState *chan = &seqp->chan_state[channel];
    Wave2MemAiJfgAlSound *first_sound;

    chan->instrument = inst;
    chan->pan = inst->pan;
    chan->vol = inst->volume;
    chan->priority = inst->priority;
    chan->bend_range = inst->bend_range;

    if (inst->sound_count == 0) {
        return;
    }

    first_sound = inst->sound_array[0];
    /* TODO: binary reads sound_array[0] raw words 0x00..0x0D directly into envelope fields. */
    chan->attack_time = audPackAddr(first_sound->envelope);
    chan->decay_time = audPackAddr(first_sound->key_map);
    chan->release_time = audPackAddr(first_sound->wavetable);
    chan->attack_volume = first_sound->sample_pan;
    chan->decay_volume = first_sound->sample_volume;
    chan->release_volume = 0;
    chan->inst_params[0] = inst->trem_type;
    chan->inst_params[1] = inst->trem_rate;
    chan->inst_params[2] = inst->trem_depth;
    chan->inst_params[3] = inst->trem_delay;
    chan->inst_params[4] = inst->vib_type;
    chan->inst_params[5] = inst->vib_rate;
    chan->inst_params[6] = inst->vib_depth;
    chan->inst_params[7] = inst->vib_delay;
    chan->env_override = 0;
    chan->ctrl_31 = 0U;
}

void __n_seqpStopOsc(OpaquePtr seqp_raw, OpaquePtr vs_raw) {
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgAlVoiceState *vs = vs_raw;
    OpaquePtr item_raw = seqp->evtq.alloc_list.next;
    JfgAlEventListItem *item = item_raw;

    while (item != NULL) {
        OpaquePtr next_raw = item->node.next;
        JfgAlEventListItem *next_item = next_raw;
        s16 evt_type = item->evt.type;

        if (((evt_type == JFG_AUD_EVT_OSC_TREMOLO) || (evt_type == JFG_AUD_EVT_OSC_VIBRATO)) &&
            (item->evt.msg.osc.vs == vs_raw)) {
            seqp->stop_osc(item->evt.msg.osc.osc_state);
            audAlUnlink(&item->node);
            if (next_item != NULL) {
                next_item->delta += item->delta;
            }
            audAlLink(&item->node, &seqp->evtq.free_list);
            if (evt_type == JFG_AUD_EVT_OSC_TREMOLO) {
                vs->flags = (u8)(vs->flags & (u8)(~JFG_AUD_OSC_FLAG_TREMOLO));
            } else {
                vs->flags = (u8)(vs->flags & (u8)(~JFG_AUD_OSC_FLAG_VIBRATO));
            }
            if (vs->flags == 0U) {
                return;
            }
        }
        item = next_item;
    }
}

void audio_helper_19(f32 sample_rate, f32 cutoff, f32 q_factor, OpaquePtr b_coeffs_raw, OpaquePtr a_coeffs_raw) {
    JfgBiquadCoeffs *b_coeffs = b_coeffs_raw;
    JfgBiquadCoeffs *a_coeffs = a_coeffs_raw;
    f32 omega;
    f32 omega2;
    f32 damping;
    f32 norm;

    if ((sample_rate - 200.0f) <= cutoff) {
        cutoff = sample_rate - 200.0f;
    }

    omega = atan2f(cutoff * gEngineDataVar_1050, sample_rate);
    omega2 = omega * omega;
    damping = (omega * gEngineDataVar_1051) / q_factor;
    norm = 1.0f + omega2 + damping;

    b_coeffs->c[0] = omega2 / norm;
    b_coeffs->c[1] = b_coeffs->c[0] * 2.0f;
    b_coeffs->c[2] = b_coeffs->c[0];
    a_coeffs->c[1] = ((omega2 - 1.0f) * 2.0f) / norm;
    a_coeffs->c[2] = ((1.0f + omega2) - damping) / norm;
}

s32 __alCSeqNextDelta(OpaquePtr seq_raw, u32 *out_delta) {
    JfgAlCSeq *seq = seq_raw;
    u32 min_delta = 0xFFFFFFFFU;
    s32 last_delta = seq->last_delta_ticks;
    u32 track;

    if (seq->valid_tracks == 0U) {
        return 0;
    }

    for (track = 0U; track < JFG_AUD_MAX_TRACKS; track++) {
        if (((seq->valid_tracks >> track) & 1U) != 0U) {
            if (seq->delta_flag != 0) {
                seq->evt_delta_ticks[track] -= (u32)last_delta;
            }
            if (seq->evt_delta_ticks[track] < min_delta) {
                min_delta = seq->evt_delta_ticks[track];
            }
        }
    }

    seq->delta_flag = 0;
    *out_delta = min_delta;
    return 1;
}

s32 * _n_loadOutputBuffer(s32 *fx_raw, OpaquePtr delay_raw, s32 chan, s32 out_dmem, s32 *cmd_raw) {
    OpaquePtr fx_ptr = fx_raw;
    JfgAlFx *fx = fx_ptr;
    JfgAlDelay *delay = delay_raw;
    OpaquePtr cmd_ptr = cmd_raw;
    JfgAcmd *cmd = cmd_ptr;
    s32 dmem_buf = JFG_AUD_FX_DMEM_OUT;
    s32 align_samples = 0;
    s32 frame_samples = JFG_AUD_FIXED_SAMPLES;

    if (delay->resampler != NULL) {
        JfgAlResampler *rs = delay->resampler;
        s32 delay_len = delay->output - delay->input;
        f32 mod_ratio = _doModFunc(delay, frame_samples) / (f32)delay_len;
        f32 pitch_ratio;
        f32 total_samples_f;
        s32 total_samples;
        u32 buff_addr;
        OpaquePtr next_cmd_raw;
        s32 pitch_q15;
        s16 out_hi;
        JfgAcmd *resample_cmd;

        mod_ratio = (f32)(s32)(mod_ratio * 32768.0f) / 32768.0f;
        pitch_ratio = 1.0f - mod_ratio;
        total_samples_f = rs->delta + (pitch_ratio * (f32)frame_samples);
        total_samples = (s32)total_samples_f;
        rs->delta = total_samples_f - (f32)total_samples;

        buff_addr = fx->input[chan] + (u32)((delay->output - delay->rs_val) * -2);
        align_samples = (s32)(buff_addr & 7U) >> 1;
        next_cmd_raw = _n_loadBuffer(
            fx_raw,
            chan,
            buff_addr - (u32)(align_samples * 2),
            dmem_buf,
            total_samples + align_samples,
            cmd_ptr
        );
        cmd = next_cmd_raw;

        pitch_q15 = (s32)(pitch_ratio * 32768.0f);
        out_hi = (s16)(out_dmem >> 8);
        resample_cmd = cmd++;
        resample_cmd->w0 = ((u32)osVirtualToPhysical((s32)rs->state[chan], NULL, 0U) & 0xFFFFFFU) | JFG_AUD_ACMD_RESAMPLE;
        resample_cmd->w1 = (((u32)rs->first & 3U) << 30) |
                           (((u32)pitch_q15 & 0xFFFFU) << 14) |
                           (((u32)(dmem_buf + (align_samples * 2)) & 0xFFFU) * 4U) |
                           ((u32)(s32)out_hi & 3U);
        rs->first = 0;
        delay->rs_val += total_samples - frame_samples;
    } else {
        u32 buff_addr = fx->input[chan] + (u32)(delay->output * -2);
        OpaquePtr next_cmd_raw = _n_loadBuffer(fx_raw, chan, buff_addr, out_dmem, frame_samples, cmd_ptr);

        cmd = next_cmd_raw;
    }

    cmd_ptr = cmd;
    return cmd_ptr;
}

s32 * _n_loadBuffer(s32 *fx_raw, s32 chan, u32 buff_addr, s32 dmem_addr, s32 sample_count, s32 *cmd_raw) {
    OpaquePtr fx_ptr = fx_raw;
    JfgAlFx *fx = fx_ptr;
    OpaquePtr cmd_ptr = cmd_raw;
    JfgAcmd *cmd = cmd_ptr;
    u32 base_addr = fx->base[chan];
    u32 end_addr = base_addr + (u32)(fx->length * 2);
    u32 after_addr;

    if (buff_addr < base_addr) {
        buff_addr += (u32)(fx->length * 2);
    }

    after_addr = buff_addr + (u32)(sample_count * 2);
    if (end_addr < after_addr) {
        s32 part2_samples = (s32)(after_addr - end_addr) >> 1;
        s32 part1_samples = (s32)(end_addr - buff_addr) >> 1;
        JfgAcmd *c1 = cmd++;
        JfgAcmd *c2 = cmd++;

        c1->w0 = ((((u32)part1_samples * 2U) & 0xFFFU) << 12) | JFG_AUD_ACMD_LOADBUFF | ((u32)dmem_addr & 0xFFFU);
        c1->w1 = (u32)osVirtualToPhysical((s32)buff_addr, NULL, 0U);
        c2->w0 = ((((u32)part2_samples * 2U) & 0xFFFU) << 12) |
                 JFG_AUD_ACMD_LOADBUFF |
                 ((u32)(dmem_addr + (part1_samples * 2)) & 0xFFFU);
        c2->w1 = (u32)osVirtualToPhysical((s32)base_addr, NULL, 0U);
    } else {
        JfgAcmd *c = cmd++;

        c->w0 = ((((u32)sample_count * 2U) & 0xFFFU) << 12) | JFG_AUD_ACMD_LOADBUFF | ((u32)dmem_addr & 0xFFFU);
        c->w1 = (u32)osVirtualToPhysical((s32)buff_addr, NULL, 0U);
    }

    cmd_ptr = cmd;
    return cmd_ptr;
}

s32 * _n_saveBuffer(s32 *fx_raw, s32 chan, u32 buff_addr, s32 dmem_addr, s32 *cmd_raw) {
    OpaquePtr fx_ptr = fx_raw;
    JfgAlFx *fx = fx_ptr;
    OpaquePtr cmd_ptr = cmd_raw;
    JfgAcmd *cmd = cmd_ptr;
    u32 base_addr = fx->base[chan];
    u32 end_addr = base_addr + (u32)(fx->length * 2);
    u32 after_addr;

    if (buff_addr < base_addr) {
        buff_addr += (u32)(fx->length * 2);
    }

    after_addr = buff_addr + JFG_AUD_FX_SAVE_BYTES;
    if (end_addr < after_addr) {
        s32 part2_samples = (s32)(after_addr - end_addr) >> 1;
        s32 part1_samples = (s32)(end_addr - buff_addr) >> 1;
        JfgAcmd *c1 = cmd++;
        JfgAcmd *c2 = cmd++;

        c1->w0 = ((((u32)part1_samples * 2U) & 0xFFFU) << 12) | JFG_AUD_ACMD_SAVEBUFF | ((u32)dmem_addr & 0xFFFU);
        c1->w1 = (u32)osVirtualToPhysical((s32)buff_addr, NULL, 0U);
        c2->w0 = ((((u32)part2_samples * 2U) & 0xFFFU) << 12) |
                 JFG_AUD_ACMD_SAVEBUFF |
                 ((u32)(dmem_addr + (part1_samples * 2)) & 0xFFFU);
        c2->w1 = (u32)osVirtualToPhysical((s32)base_addr, NULL, 0U);
    } else {
        JfgAcmd *c = cmd++;

        c->w0 = ((u32)dmem_addr & 0xFFFU) | JFG_AUD_ACMD_SAVEBUFF_FRAME;
        c->w1 = (u32)osVirtualToPhysical((s32)buff_addr, NULL, 0U);
    }

    cmd_ptr = cmd;
    return cmd_ptr;
}
