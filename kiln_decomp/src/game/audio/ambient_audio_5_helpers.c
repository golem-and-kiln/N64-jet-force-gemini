/* Compressed sequence player MIDI controller, program change, and pitch-bend dispatch helpers. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b16.h"

static void cseqUpdateFadeStep(JfgCSeqPlayer *seqp, Wave2MemAiJfgSeqEvent *event, u8 chan, Wave2MemAiJfgSeqChanState *chan_state) {
    u8 cur_vol = chan_state->fade_vol;
    u8 target_vol = chan_state->fade_target;
    u8 rate = chan_state->fade_rate;
    s32 delta = (s32)target_vol - (s32)cur_vol;
    s32 step;

    if (delta > 0) {
        step = ((rate & 0x80U) != 0U) ? ((s32)(rate & 0x7FU) * 2) : (s32)(rate & 0x7FU);
        if (step < delta) {
            delta = step;
        }
    } else {
        step = (s32)(rate & 0x7FU);
        if (delta < -step) {
            delta = -step;
        }
    }

    cur_vol = (u8)((s32)cur_vol + delta);
    chan_state->fade_vol = cur_vol;
    if (cur_vol != target_vol) {
        cseqPostEvent(&seqp->evtq, event, seqp->us_per_tick * 100);
    }

    if (cur_vol == 0U) {
        seqp->chan_mask &= (u16)~(1U << chan);
    } else {
        seqp->chan_mask |= (u16)(1U << chan);
    }
    audio_helper_5(seqp, chan);
}

static void cseqApplyChanFxMix(JfgCSeqPlayer *seqp, u8 chan, const Wave2MemAiJfgSeqChanState *chan_state) {
    Wave2MemAiJfgSeqVoiceState *voice;

    for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
        if (voice->channel == chan) {
            n_alSynSetFXMix(voice->voice.words, (s32)chan_state->fx_mix);
        }
    }
}

static void cseqHandleSustainPedal(JfgCSeqPlayer *seqp, u8 chan, Wave2MemAiJfgSeqChanState *chan_state, u8 val) {
    Wave2MemAiJfgSeqVoiceState *voice;

    chan_state->sustain = val;
    for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
        if ((voice->channel == chan) && (voice->state != JFG_CSEQ_VOICE_RELEASING)) {
            if (val >= 0x40U) {
                if (voice->state == JFG_CSEQ_VOICE_PLAYING) {
                    voice->state = JFG_CSEQ_VOICE_SUSTAINED;
                }
            } else if (voice->state == JFG_CSEQ_VOICE_SUSTAINED) {
                voice->state = JFG_CSEQ_VOICE_PLAYING;
            } else if (voice->state == JFG_CSEQ_VOICE_SUST_OFF) {
                s32 rel_time;

                voice->state = JFG_CSEQ_VOICE_RELEASING;
                if (chan_state->env_override != 0U) {
                    rel_time = chan_state->release_time;
                } else {
                    rel_time = voice->sound->envelope->release_time;
                }
                if (rel_time < JFG_CSEQ_MIN_RELEASE_US) {
                    rel_time = JFG_CSEQ_MIN_RELEASE_US;
                }
                __n_seqpReleaseVoice(seqp, &voice->voice, rel_time);
            }
        }
    }
}

static void cseqHandleModWheel(JfgCSeqPlayer *seqp, u8 chan, u8 val) {
    u8 scaled_depth = (u8)(val * 2U);
    Wave2MemAiJfgSeqVoiceState *voice;

    for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
        if ((voice->channel == chan) && (voice->vib_osc != NULL)) {
            JfgSeqOscState *osc = voice->vib_osc;
            u8 osc_type = osc->type & 0x7FU;

            switch (osc_type) {
            case 2:
                osc->neg_depth_cents = -_depth2Cents((s32)scaled_depth);
                osc->depth_cents = _depth2Cents((s32)scaled_depth);
                break;
            case 7:
            case 9:
            case 13:
                osc->depth_cents = _depth2Cents((s32)scaled_depth) / 2.0f;
                break;
            case 10:
                osc->depth_cents = _depth2Cents((s32)scaled_depth) * 2.0f;
                break;
            default:
                osc->depth_cents = _depth2Cents((s32)scaled_depth);
                break;
            }
        }
    }
}

static void cseqHandleControlChange(JfgCSeqPlayer *seqp, Wave2MemAiJfgSeqEvent *event, u8 chan, u8 ctrl, u8 val) {
    Wave2MemAiJfgSeqChanState *chan_state = &seqp->chan_state[chan];
    Wave2MemAiJfgSeqVoiceState *voice;

    switch (ctrl) {
    case JFG_CC_MOD_WHEEL:
        cseqHandleModWheel(seqp, chan, val);
        break;
    case JFG_CC_DETUNE:
        chan_state->detune = (s8)((s32)val - 0x40);
        break;
    case JFG_CC_BEND_RANGE_UNITS:
        chan_state->bend_range = (s16)(((chan_state->bend_range / 100) * 100) + (s32)val);
        break;
    case JFG_CC_BEND_RANGE_SEMI:
        chan_state->bend_range = (s16)((chan_state->bend_range % 100) + ((s32)val * 100));
        break;
    case JFG_CC_VOLUME:
        chan_state->vol = val;
        for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
            if ((voice->channel == chan) && (voice->env_phase != JFG_CSEQ_ENV_RELEASE)) {
                s16 vol = __n_vsVol(voice, seqp);
                n_alSynSetVol(voice->voice.words, (u32)(s32)vol, __n_vsDelta(voice, seqp->cur_time));
            }
        }
        break;
    case JFG_CC_PAN:
        chan_state->pan = val;
        for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
            if (voice->channel == chan) {
                n_alSynSetPan(voice->voice.words, __n_vsPan(voice, seqp));
            }
        }
        break;
    case JFG_CC_VIB_TYPE:
        chan_state->vib_type = (val != 0U) ? (u8)(val + 0x80U) : 0U;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_VIB_RATE:
        chan_state->vib_rate = val;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_VIB_DEPTH:
        chan_state->vib_depth = (u8)(val * 2U);
        chan_state->env_override = 1U;
        break;
    case JFG_CC_VIB_DELAY:
        chan_state->vib_delay = val;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_TREM_TYPE:
        chan_state->trem_type = val;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_PRIORITY:
        chan_state->priority = val;
        break;
    case JFG_CC_TREM_RATE:
        chan_state->trem_rate = val;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_TREM_DEPTH:
        chan_state->trem_depth = val;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_TREM_DELAY:
        chan_state->trem_delay = val;
        chan_state->env_override = 1U;
        break;
    case JFG_CC_ATTACK_TIME:
        chan_state->attack_time = cseqReadEnvTimeTable(val);
        break;
    case JFG_CC_ATTACK_VOL:
        chan_state->attack_volume = val;
        break;
    case JFG_CC_DECAY_TIME:
        chan_state->decay_time = cseqReadEnvTimeTable(val);
        break;
    case JFG_CC_DECAY_VOL:
        chan_state->decay_volume = val;
        break;
    case JFG_CC_RELEASE_TIME:
        chan_state->release_time = cseqReadEnvTimeTable(val);
        break;
    case JFG_CC_OSC_PARAM:
        chan_state->osc_param = val;
        break;
    case JFG_CC_CUE_TRIGGER:
        if (seqp->msg_queue != 0) {
            u32 msg_val = ((u32)val & 7U) | 0x10U | (((u32)seqp->player_id << 5) & ~0xFFU);
            cseqSendCueMesg(seqp->msg_queue, msg_val);
        }
        break;
    case JFG_CC_BANK_SELECT:
        chan_state->bank_select = val;
        break;
    case JFG_CC_LPF_GAIN:
        chan_state->lpf_gain = val;
        audio_helper_6(seqp, chan);
        break;
    case JFG_CC_LPF_CUTOFF:
        chan_state->lpf_cutoff = val;
        audio_helper_6(seqp, chan);
        break;
    case JFG_CC_DISTORT:
        chan_state->distort = val;
        for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
            if (voice->channel == chan) {
                n_alSynSetDistort(&voice->voice, val);
            }
        }
        break;
    case JFG_CC_SUSTAIN:
        cseqHandleSustainPedal(seqp, chan, chan_state, val);
        break;
    case JFG_CC_REVERB_BIT:
        chan_state->fx_mix = (u8)((chan_state->fx_mix & 0x7FU) | (val << 7));
        cseqApplyChanFxMix(seqp, chan, chan_state);
        break;
    case JFG_CC_FX_MIX:
        chan_state->fx_mix = (u8)((chan_state->fx_mix & 0x80U) | val);
        cseqApplyChanFxMix(seqp, chan, chan_state);
        break;
    case JFG_CC_FX_BUS: {
        JfgAlSynth *synth = cseqGetSynth();

        if (((s32)val >= 0) && ((s32)val < synth->max_fx_busses)) {
            chan_state->fx_bus = val;
        }
        break;
    }
    case JFG_CC_FADE_INSTANT:
        chan_state->fade_vol = val;
        chan_state->fade_target = val;
        if (val == 0U) {
            seqp->chan_mask &= (u16)~(1U << chan);
        } else {
            seqp->chan_mask |= (u16)(1U << chan);
        }
        audio_helper_5(seqp, chan);
        break;
    case JFG_CC_FADE_RATE:
        chan_state->fade_rate = val;
        break;
    case JFG_CC_FADE_STEP:
        cseqUpdateFadeStep(seqp, event, chan, chan_state);
        break;
    case JFG_CC_FADE_START:
        if (chan_state->fade_rate == 0U) {
            chan_state->fade_rate = 0x90U;
        }
        if (chan_state->fade_target != val) {
            if (chan_state->fade_vol == chan_state->fade_target) {
                chan_state->fade_target = val;
                event->msg.midi.byte1 = JFG_CC_FADE_STEP;
                cseqUpdateFadeStep(seqp, event, chan, chan_state);
            } else {
                chan_state->fade_target = val;
            }
        }
        break;
    case JFG_CC_NOOP_1A:
    default:
        break;
    }
}

static void cseqHandlePitchBend(JfgCSeqPlayer *seqp, u8 chan, u8 lsb, u8 msb) {
    Wave2MemAiJfgSeqChanState *chan_state = &seqp->chan_state[chan];
    s32 bend_raw = (((s32)msb << 7) + (s32)lsb) - 0x2000;
    s32 cents = ((s32)chan_state->bend_range * bend_raw) / 8192;
    f32 ratio = cseqCents2Ratio(cents);
    Wave2MemAiJfgSeqVoiceState *voice;

    chan_state->pitch_bend = ratio;
    for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
        if (voice->channel == chan) {
            n_alSynSetPitch(voice->voice.words, voice->pitch * ratio * voice->vibrato);
            if (chan_state->lpf_gain != 0U) {
                s32 semitones = (s32)voice->key - (s32)voice->sound->keymap->key_base;
                f32 lpf_freq = alSemitones2Ratio(semitones) * 440.0f * ratio * voice->vibrato;
                n_alSynSetLpf_freq(&voice->voice, lpf_freq);
            }
        }
    }
}

void audio_helper_7StepTail(OpaquePtr seqp_raw, s16 *event_raw, JfgAudio_helper_7State *st) {
    JfgCSeqPlayer *seqp = seqp_raw;
    OpaquePtr evt_ptr = event_raw;
    Wave2MemAiJfgSeqEvent *event = evt_ptr;
    u8 status = event->msg.midi.status & 0xF0U;
    u8 chan = event->msg.midi.status & 0x0FU;
    u8 byte1 = event->msg.midi.byte1;
    u8 byte2 = event->msg.midi.byte2;

    (void)st;

    switch (status) {
    case JFG_MIDI_CTRL_CHANGE:
        cseqHandleControlChange(seqp, event, chan, byte1, byte2);
        break;
    case JFG_MIDI_PROG_CHANGE: {
        Wave2MemAiJfgSeqChanState *chan_state = &seqp->chan_state[chan];
        s32 inst_idx = ((s32)chan_state->bank_select << 7) + (s32)byte1;

        if (inst_idx < (s32)seqp->bank->inst_count) {
            __n_setInstChanState(seqp, seqp->bank->inst_array[inst_idx], (s32)chan);
        }
        break;
    }
    case JFG_MIDI_PITCH_BEND:
        cseqHandlePitchBend(seqp, chan, byte1, byte2);
        break;
    default:
        break;
    }
}
