/* Compressed sequence player MIDI message dispatcher (note on/off, pressure) and tempo change handler. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b16.h"

static void cseqScheduleNoteOff(JfgCSeqPlayer *seqp, const Wave2MemAiJfgSeqEvent *event, u8 chan, u8 key) {
    if (event->msg.midi.duration != 0) {
        Wave2MemAiJfgSeqEvent note_off_evt = {0};
        s32 delay = seqp->us_per_tick * event->msg.midi.duration;

        note_off_evt.type = JFG_CSEQ_EVT_MIDI;
        note_off_evt.msg.midi.status = (u8)(chan | JFG_MIDI_NOTE_OFF);
        note_off_evt.msg.midi.byte1 = key;
        note_off_evt.msg.midi.byte2 = 0U;

        cseqSetChanNoteEndTime(chan, delay);
        cseqPostEvent(&seqp->evtq, &note_off_evt, delay);
    }
}

static void cseqHandleNoteOff(JfgCSeqPlayer *seqp, u8 chan, u8 key) {
    Wave2MemAiJfgSeqVoiceState *voice = cseqLookupVoice(seqp, key, chan);
    Wave2MemAiJfgSeqChanState *chan_state;

    if (voice == NULL) {
        return;
    }

    chan_state = &seqp->chan_state[chan];
    if (voice->state == JFG_CSEQ_VOICE_SUSTAINED) {
        voice->state = JFG_CSEQ_VOICE_SUST_OFF;
    } else {
        s32 rel_time;

        voice->state = JFG_CSEQ_VOICE_RELEASING;
        if (chan_state->env_override != 0U) {
            rel_time = chan_state->release_time;
        } else {
            rel_time = voice->sound->envelope->release_time;
        }
        __n_seqpReleaseVoice(seqp, &voice->voice, rel_time);
    }

    if (((chan_state->cue_flags & 2U) != 0U) && (seqp->msg_queue != 0)) {
        u32 msg_val = ((u32)key << 16) | 8U | ((u32)chan_state->cue_flags >> 2);
        cseqSendCueMesg(seqp->msg_queue, msg_val);
    }
}

static u8 cseqFloatToTremoloByte(f32 val) {
    if ((val < 0.0f) || (val >= 4294967296.0f)) {
        return 0xFFU;
    }
    return (u8)(u32)val;
}

static void cseqStartVoiceOscillators(
    JfgCSeqPlayer *seqp,
    Wave2MemAiJfgSeqVoiceState *voice,
    const Wave2MemAiJfgSeqChanState *chan_state,
    const JfgSeqInstrument *inst,
    u8 chan
) {
    f32 osc_val = 127.0f;
    u8 osc_type = (chan_state->env_override != 0U) ? chan_state->trem_type : inst->trem_type;

    if ((osc_type != 0U) && (seqp->osc_start != NULL)) {
        OpaquePtr osc_state = NULL;
        s32 osc_delta;

        if (chan_state->env_override != 0U) {
            osc_delta = seqp->osc_start(
                &osc_state,
                &osc_val,
                chan_state->trem_type,
                chan_state->trem_rate,
                chan_state->trem_depth,
                chan_state->trem_delay,
                chan_state->osc_param
            );
        } else {
            osc_delta = seqp->osc_start(
                &osc_state,
                &osc_val,
                inst->trem_type,
                inst->trem_rate,
                inst->trem_depth,
                inst->trem_delay,
                chan_state->osc_param
            );
        }

        if (osc_delta != 0) {
            Wave2MemAiJfgSeqEvent osc_evt = {0};

            osc_evt.type = JFG_CSEQ_EVT_TREM_OSC;
            osc_evt.msg.osc.voice = voice;
            osc_evt.msg.osc.state = osc_state;
            cseqPostEvent(&seqp->evtq, &osc_evt, osc_delta);
            voice->flags |= JFG_CSEQ_FLAG_TREM_OSC;
            voice->trem_osc = osc_state;
        }
    }
    voice->tremolo = cseqFloatToTremoloByte(osc_val);

    osc_val = 1.0f;
    osc_type = (chan_state->env_override != 0U) ? chan_state->vib_type : inst->vib_type;
    if ((osc_type != 0U) && (seqp->osc_start != NULL)) {
        OpaquePtr osc_state = NULL;
        s32 osc_delta;

        if (chan_state->env_override != 0U) {
            osc_delta = seqp->osc_start(
                &osc_state,
                &osc_val,
                chan_state->vib_type,
                chan_state->vib_rate,
                chan_state->vib_depth,
                chan_state->vib_delay,
                chan_state->osc_param
            );
        } else {
            osc_delta = seqp->osc_start(
                &osc_state,
                &osc_val,
                inst->vib_type,
                inst->vib_rate,
                inst->vib_depth,
                inst->vib_delay,
                chan_state->osc_param
            );
        }

        if (osc_delta != 0) {
            Wave2MemAiJfgSeqEvent osc_evt = {0};

            osc_evt.type = JFG_CSEQ_EVT_VIB_OSC;
            osc_evt.msg.osc.voice = voice;
            osc_evt.msg.osc.state = osc_state;
            osc_evt.msg.osc.chan = chan;
            cseqPostEvent(&seqp->evtq, &osc_evt, osc_delta);
            voice->flags |= JFG_CSEQ_FLAG_VIB_OSC;
            voice->vib_osc = osc_state;
        }
    }
    voice->vibrato = osc_val;
}

static void cseqHandleNoteOn(JfgCSeqPlayer *seqp, const Wave2MemAiJfgSeqEvent *event, u8 chan, u8 key, u8 vel) {
    Wave2MemAiJfgSeqChanState *chan_state;
    JfgSeqSound *sound;
    Wave2MemAiJfgSeqVoiceState *voice;
    JfgSeqVoiceCfg voice_cfg = {0};
    JfgSeqKeyMap *keymap;
    JfgSeqInstrument *inst;
    s16 cents;
    s32 attack_time;
    s32 fx_mix;
    u8 lpf_gain;
    f32 lpf_freq;
    u8 pan;
    s16 vol;
    f32 pitch;
    Wave2MemAiJfgSeqEvent env_evt = {0};

    if (vel == 0U) {
        cseqHandleNoteOff(seqp, chan, key);
        return;
    }

    if ((seqp->state != JFG_CSEQ_STATE_PLAYING) || ((seqp->chan_mask & (1U << chan)) == 0U)) {
        cseqScheduleNoteOff(seqp, event, chan, key);
        return;
    }

    chan_state = &seqp->chan_state[chan];
    sound = cseqLookupSoundQuick(seqp, key, vel, chan);
    if (sound == NULL) {
        return;
    }

    voice_cfg.priority = (s16)chan_state->priority;
    voice_cfg.fx_bus = (s16)chan_state->fx_bus;
    voice_cfg.unity_pitch = 0U;

    voice = cseqMapVoice(seqp, key, vel, chan);
    if (voice == NULL) {
        return;
    }

    cseqAllocVoice(&voice->voice, &voice_cfg);
    voice->sound = sound;
    voice->env_phase = 0U;
    voice->state = (chan_state->sustain >= 0x40U) ? JFG_CSEQ_VOICE_SUSTAINED : JFG_CSEQ_VOICE_PLAYING;

    keymap = sound->keymap;
    cents = (s16)((((s32)key - (s32)keymap->key_base) * 100) + (s32)keymap->detune);
    if (chan_state->env_override != 0U) {
        cents = (s16)((s32)cents + (s32)chan_state->detune);
    }
    voice->pitch = cseqCents2Ratio((s32)cents);

    if (chan_state->env_override != 0U) {
        voice->env_vol = chan_state->attack_volume;
        voice->env_end_time = seqp->cur_time + chan_state->attack_time;
    } else {
        voice->env_vol = sound->envelope->attack_volume;
        voice->env_end_time = seqp->cur_time + sound->envelope->attack_time;
    }
    voice->flags = 0U;

    inst = chan_state->instrument;
    cseqStartVoiceOscillators(seqp, voice, chan_state, inst, chan);

    pitch = voice->pitch * chan_state->pitch_bend * voice->vibrato;
    fx_mix = __n_vsMix(voice, seqp);
    lpf_gain = chan_state->lpf_gain;
    if (lpf_gain != 0U) {
        s32 semitones = ((cents / 100) + (s32)chan_state->lpf_cutoff) - 0x40;
        lpf_freq = alSemitones2Ratio(semitones) * 440.0f * chan_state->pitch_bend;
    } else {
        lpf_freq = 127.0f;
    }

    pan = __n_vsPan(voice, seqp);
    vol = __n_vsVol(voice, seqp);
    attack_time = (chan_state->env_override != 0U) ? chan_state->attack_time : sound->envelope->attack_time;

    cseqStartVoiceParams(
        &voice->voice,
        sound->wavetable,
        pitch,
        vol,
        pan,
        fx_mix,
        lpf_gain,
        lpf_freq,
        chan_state->distort,
        attack_time
    );

    env_evt.type = JFG_CSEQ_EVT_ENV;
    env_evt.msg.env.voice = &voice->voice;
    if (chan_state->env_override != 0U) {
        env_evt.msg.env.vol = chan_state->decay_volume;
        env_evt.msg.env.time = chan_state->decay_time;
    } else {
        env_evt.msg.env.vol = sound->envelope->decay_volume;
        env_evt.msg.env.time = sound->envelope->decay_time;
    }
    cseqPostEvent(&seqp->evtq, &env_evt, attack_time);

    cseqScheduleNoteOff(seqp, event, chan, key);

    if (((chan_state->cue_flags & 1U) != 0U) && (seqp->msg_queue != 0)) {
        u32 end_time = (u32)cseqGetChanNoteEndTime(chan);
        u32 msg_val = (end_time & ~0xFFU) | ((u32)chan_state->cue_flags >> 2);
        cseqSendCueMesg(seqp->msg_queue, msg_val);
    }
}

void audio_helper_7(OpaquePtr seqp_raw, s16 *event_raw) {
    JfgCSeqPlayer *seqp = seqp_raw;
    OpaquePtr evt_ptr = event_raw;
    Wave2MemAiJfgSeqEvent *event = evt_ptr;
    u8 status = event->msg.midi.status & 0xF0U;
    u8 chan = event->msg.midi.status & 0x0FU;
    u8 byte1 = event->msg.midi.byte1;
    u8 byte2 = event->msg.midi.byte2;

    switch (status) {
    case JFG_MIDI_NOTE_OFF:
        cseqHandleNoteOff(seqp, chan, byte1);
        break;
    case JFG_MIDI_NOTE_ON:
        cseqHandleNoteOn(seqp, event, chan, byte1, byte2);
        break;
    case JFG_MIDI_POLY_PRESSURE: {
        Wave2MemAiJfgSeqVoiceState *voice = cseqLookupVoice(seqp, byte1, chan);

        if (voice != NULL) {
            s16 vol;

            voice->velocity = byte2;
            vol = __n_vsVol(voice, seqp);
            n_alSynSetVol(voice->voice.words, (u32)(s32)vol, __n_vsDelta(voice, seqp->cur_time));
        }
        break;
    }
    case JFG_MIDI_CHAN_PRESSURE: {
        Wave2MemAiJfgSeqVoiceState *voice;

        for (voice = seqp->voice_head; voice != NULL; voice = voice->next) {
            if (voice->channel == chan) {
                s16 vol;

                voice->velocity = byte1;
                vol = __n_vsVol(voice, seqp);
                n_alSynSetVol(voice->voice.words, (u32)(s32)vol, __n_vsDelta(voice, seqp->cur_time));
            }
        }
        break;
    }
    case JFG_MIDI_CTRL_CHANGE:
    case JFG_MIDI_PROG_CHANGE:
    case JFG_MIDI_PITCH_BEND:
        audio_helper_7StepTail(seqp_raw, event_raw, NULL);
        break;
    default:
        break;
    }
}

void audio_helper_8(OpaquePtr seqp_raw, s16 *event_raw) {
    JfgCSeqPlayer *seqp = seqp_raw;
    OpaquePtr evt_ptr = event_raw;
    const Wave2MemAiJfgSeqEvent *event = evt_ptr;
    JfgSeqEventListItem *reschedule_head = NULL;
    JfgSeqEventListItem *item;
    s32 time_accum = 0;
    s32 old_us_per_tick;
    s32 tempo_us;

    if ((event->msg.tempo.status != JFG_MIDI_META_STATUS) || (event->msg.tempo.meta_type != JFG_MIDI_META_TEMPO)) {
        return;
    }

    old_us_per_tick = seqp->us_per_tick;
    tempo_us = ((s32)event->msg.tempo.b0 << 16) | ((s32)event->msg.tempo.b1 << 8) | (s32)event->msg.tempo.b2;
    audio_helper_10(seqp, (f32)tempo_us);

    item = seqp->evtq.alloc_list_next;
    while (item != NULL) {
        JfgSeqEventListItem *next_item = item->next;

        time_accum += item->delta;
        if (item->evt.type == JFG_CSEQ_EVT_MIDI) {
            s32 saved_time = time_accum;

            cseqUnlinkItem(item);
            seqp->evtq.event_count--;

            if (reschedule_head != NULL) {
                cseqLinkItem(item, reschedule_head);
            } else {
                item->next = NULL;
                item->prev = NULL;
                reschedule_head = item;
            }

            if (next_item != NULL) {
                time_accum -= item->delta;
                next_item->delta += item->delta;
            }
            item->delta = saved_time;
        }
        item = next_item;
    }

    item = reschedule_head;
    while (item != NULL) {
        JfgSeqEventListItem *next_item = item->next;
        s32 ticks = item->delta / old_us_per_tick;

        item->delta = seqp->us_per_tick * ticks;
        cseqInsertQueueItem(&seqp->evtq, item);
        item = next_item;
    }
}
