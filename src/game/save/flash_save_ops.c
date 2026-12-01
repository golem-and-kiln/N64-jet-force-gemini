/* Sound player event dispatcher, voice allocation/stealing, queue flushing, and state pool management. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b03.h"

static u32 sndComputeVoiceVol(const JfgSoundState *state, const JfgAlSound *sound, const JfgAlKeyMap *keymap) {
    s32 env_scaled = ((s32)((u32)(s32)state->env_vol * (u32)(s32)state->vol) * (s32)sound->sample_volume) / 16129;
    s16 table_val = sndReadVolTableEntry((u32)keymap->key_min & 0x3FU);
    s32 vol_scaled = (s32)((u32)(s32)table_val * (u32)env_scaled) / 32767;
    u32 out_vol = (vol_scaled <= 0) ? 0U : (u32)(vol_scaled - 1);

    return (out_vol * gEngineDataVar_520) >> 8;
}

static u8 sndClampPan(const JfgSoundState *state, const JfgAlSound *sound) {
    s32 raw_pan = ((s32)state->pan + (s32)sound->sample_pan) - 0x40;

    if (raw_pan <= 0) {
        return 0U;
    }
    if (raw_pan >= 0x7F) {
        return 0x7FU;
    }
    return (u8)raw_pan;
}

static s32 sndClampFxMix(const JfgSoundState *state, const JfgAlKeyMap *keymap) {
    s32 raw_fx = (s32)(state->fx_mix & 0x7FU) + ((s32)(keymap->key_max & 0x0FU) * 8);

    if (raw_fx < 0) {
        raw_fx = 0;
    } else if (raw_fx >= 0x80) {
        raw_fx = 0x7F;
    }
    return raw_fx | (s32)(state->fx_mix & 0x80U);
}

static s32 sndCalcDuration(s32 base_time, f32 base_pitch, f32 pitch) {
    return (s32)(((f32)base_time / base_pitch) / pitch);
}

static void sndBeginDecayPhase(
    JfgSndPlayer *sndp,
    JfgSoundState *state,
    const JfgAlSound *sound,
    const JfgAlKeyMap *keymap
) {
    JfgSndEvent end_evt = {0};
    u32 vol;
    s32 decay_time;

    state->env_vol = (s16)sound->envelope->decay_volume;
    vol = sndComputeVoiceVol(state, sound, keymap);
    decay_time = sndCalcDuration(sound->envelope->decay_time, state->base_pitch, state->pitch);
    state->end_time = sndp->cur_time + decay_time;

    n_alSynSetVol(state->voice.words, vol, decay_time);

    end_evt.type = JFG_SND_EVT_STOP;
    end_evt.state = state;
    sndPostEvent(&sndp->evtq, &end_evt, decay_time);

    if ((state->flags & JFG_SND_FLAG_DETUNE) != 0U) {
        sndScheduleDetune(state);
    }
}

static s32 sndTryStealLowerPriorityVoice(JfgSndPlayer *sndp, JfgSoundState *requester, JfgSndEvent *evt) {
    JfgSoundState *cand = sndGetActiveTail();
    s32 still_full = 1;

    while ((still_full != 0) && (cand != NULL)) {
        if (((s32)requester->priority >= (s32)cand->priority) &&
            ((cand->flags & (JFG_SND_FLAG_LOOP | JFG_SND_FLAG_CHAIN)) == 0U) &&
            ((cand->flags & JFG_SND_FLAG_VOICE) != 0U) &&
            (cand->play_state != JFG_SND_STATE_STEALING)) {
            JfgSndEvent steal_evt = {0};

            still_full = 0;
            cand->play_state = JFG_SND_STATE_STEALING;
            steal_evt.type = JFG_SND_EVT_END;
            steal_evt.state = cand;
            sndPostEvent(&sndp->evtq, &steal_evt, 1000);
            n_alSynSetVol(cand->voice.words, 0U, 1000);
        }
        cand = cand->prev;
    }

    if (still_full == 0) {
        requester->retries = 2;
        sndPostEvent(&sndp->evtq, evt, 1001);
        return 1;
    }
    return 0;
}

static s32 sndHandleStartEvent(
    JfgSndPlayer *sndp,
    JfgSoundState *state,
    const JfgAlSound *sound,
    const JfgAlKeyMap *keymap,
    JfgSndEvent *evt
) {
    JfgAlVoiceCfg voice_cfg = {0};
    s32 over_limit;
    s32 allocated = 0;

    if ((state->play_state != JFG_SND_STATE_PENDING) && (state->play_state != JFG_SND_STATE_RETRY)) {
        return 0;
    }
    if (state->play_state == JFG_SND_STATE_PLAYING) {
        sndLogPrintf(&gEngineDataVar_1036, 0, 0U, 0U, 0, 0.0f);
    }

    voice_cfg.fx_bus = 0;
    voice_cfg.priority = (s16)state->priority;
    voice_cfg.unity_pitch = 0U;

    over_limit = (gEngineDataVar_521 >= sndp->max_voices);
    if ((over_limit == 0) || ((state->flags & JFG_SND_FLAG_CHAIN) != 0U)) {
        allocated = sndAllocVoice(&state->voice, &voice_cfg);
    }

    if (allocated == 0) {
        if (((state->flags & (JFG_SND_FLAG_LOOP | JFG_SND_FLAG_CHAIN)) != 0U) || (state->retries > 0)) {
            state->play_state = JFG_SND_STATE_RETRY;
            state->retries -= 1;
            sndPostEvent(&sndp->evtq, evt, JFG_SND_DELAY_FRAME);
        } else if (over_limit != 0) {
            if (sndTryStealLowerPriorityVoice(sndp, state, evt) == 0) {
                sndFreeSoundState(state);
            }
        } else {
            sndFreeSoundState(state);
        }
        return 0;
    }

    {
        s32 attack_time = sndCalcDuration(sound->envelope->attack_time, state->pitch, state->base_pitch);
        u32 vol;
        u8 pan;
        s32 fx_mix;

        state->flags |= JFG_SND_FLAG_VOICE;
        state->env_vol = (s16)sound->envelope->attack_volume;
        state->end_time = sndp->cur_time + attack_time;

        vol = sndComputeVoiceVol(state, sound, keymap);
        pan = sndClampPan(state, sound);
        fx_mix = sndClampFxMix(state, keymap);

        sndStartVoiceParams(
            &state->voice,
            sound->wavetable,
            state->pitch * state->base_pitch,
            vol,
            (s32)pan,
            fx_mix,
            0,
            0.0f,
            0,
            attack_time
        );

        state->play_state = JFG_SND_STATE_PLAYING;
        gEngineDataVar_521 += 1;

        if ((state->flags & JFG_SND_FLAG_LOOP) == 0U) {
            if (attack_time == 0) {
                sndBeginDecayPhase(sndp, state, sound, keymap);
            } else {
                JfgSndEvent decay_evt = {0};
                s32 post_delay = sndCalcDuration(sound->envelope->attack_time, state->pitch, state->base_pitch);
                decay_evt.type = JFG_SND_EVT_DECAY;
                decay_evt.state = state;
                sndPostEvent(&sndp->evtq, &decay_evt, post_delay);
            }
        }
    }
    return 1;
}

static void sndHandleStopEvent(
    JfgSndPlayer *sndp,
    JfgSoundState *state,
    const JfgAlSound *sound,
    JfgSndEvent *evt
) {
    if ((evt->type != JFG_SND_EVT_STOP_FORCE) || ((state->flags & JFG_SND_FLAG_LOOP) != 0U)) {
        switch (state->play_state) {
            case JFG_SND_STATE_PLAYING: {
                s32 release_time;

                sndFlushEvents(&sndp->evtq, state, (u16)JFG_SND_EVT_DECAY);
                release_time = sndCalcDuration(sound->envelope->release_time, state->base_pitch, state->pitch);
                n_alSynSetVol(state->voice.words, 0U, release_time);
                if (release_time != 0) {
                    JfgSndEvent end_evt = {0};
                    end_evt.type = JFG_SND_EVT_END;
                    end_evt.state = state;
                    sndPostEvent(&sndp->evtq, &end_evt, release_time);
                    state->play_state = JFG_SND_STATE_RELEASE;
                } else {
                    sndFreeSoundState(state);
                }
                break;
            }
            case JFG_SND_STATE_RETRY:
            case JFG_SND_STATE_PENDING:
                sndFreeSoundState(state);
                break;
            default:
                break;
        }

        if (evt->type == JFG_SND_EVT_STOP) {
            evt->type = JFG_SND_EVT_STOP_FORCE;
        }
    }
}

void save_helper_2(u16 *event_raw) {
    OpaquePtr evt_ptr = event_raw;
    JfgSndEvent *evt = evt_ptr;
    JfgSndPlayer *sndp = sndGetPlayer();
    JfgSndEvent local_evt = {0};
    JfgSoundState *state = NULL;
    JfgSoundState *next_state = NULL;
    s32 has_head_flag = 1;

    for (;;) {
        JfgAlSound *sound;
        JfgAlKeyMap *keymap;
        u32 stop_mask;

        if (next_state != NULL) {
            local_evt.state = state;
            local_evt.type = evt->type;
            local_evt.data = evt->data;
            evt = &local_evt;
        }

        state = evt->state;
        sound = state->sound;
        if (sound == NULL) {
            u16 free_count = 0U;
            u16 active_count = 0U;
            getSoundStateCounts(&free_count, &active_count);
            sndLogPrintf(&gEngineDataVar_1035, gEngineDataVar_521, free_count, active_count, (s32)evt->type, evt->data.f);
            return;
        }

        keymap = sound->keymap;
        next_state = state->next;

        switch (evt->type) {
            case JFG_SND_EVT_START:
                if (sndHandleStartEvent(sndp, state, sound, keymap, evt) == 0) {
                    return;
                }
                break;

            case JFG_SND_EVT_STOP:
            case JFG_SND_EVT_FADE_STOP:
            case JFG_SND_EVT_STOP_FORCE:
                sndHandleStopEvent(sndp, state, sound, evt);
                break;

            case JFG_SND_EVT_PAN:
                state->pan = (u8)evt->data.i;
                if (state->play_state == JFG_SND_STATE_PLAYING) {
                    n_alSynSetPan(state->voice.words, sndClampPan(state, sound));
                }
                break;

            case JFG_SND_EVT_PITCH:
                state->pitch = evt->data.f;
                if (state->play_state == JFG_SND_STATE_PLAYING) {
                    n_alSynSetPitch(state->voice.words, state->pitch * state->base_pitch);
                    if ((state->flags & JFG_SND_FLAG_DETUNE) != 0U) {
                        sndScheduleDetune(state);
                    }
                }
                break;

            case JFG_SND_EVT_FXMIX:
                state->fx_mix = (u8)evt->data.i;
                if (state->play_state == JFG_SND_STATE_PLAYING) {
                    n_alSynSetFXMix(state->voice.words, sndClampFxMix(state, keymap));
                }
                break;

            case JFG_SND_EVT_VOL:
                state->vol = (s16)evt->data.i;
                if (state->play_state == JFG_SND_STATE_PLAYING) {
                    u32 vol = sndComputeVoiceVol(state, sound, keymap);
                    s32 rem_time = state->end_time - sndp->cur_time;
                    if (rem_time < 1000) {
                        rem_time = 1000;
                    }
                    n_alSynSetVol(state->voice.words, vol, rem_time);
                }
                break;

            case JFG_SND_EVT_RELEASE:
                if (state->play_state == JFG_SND_STATE_PLAYING) {
                    s32 release_time = sndCalcDuration(sound->envelope->release_time, state->base_pitch, state->pitch);
                    u32 vol = sndComputeVoiceVol(state, sound, keymap);
                    n_alSynSetVol(state->voice.words, vol, release_time);
                }
                break;

            case JFG_SND_EVT_DECAY:
                if ((state->flags & JFG_SND_FLAG_LOOP) == 0U) {
                    sndBeginDecayPhase(sndp, state, sound, keymap);
                }
                break;

            case JFG_SND_EVT_END:
                sndFreeSoundState(state);
                break;

            case JFG_SND_EVT_CHAIN:
                if ((state->flags & JFG_SND_FLAG_CHAIN) != 0U) {
                    ad_sndp_play(
                        evt->bank,
                        (s16)evt->data.i,
                        (u16)state->vol,
                        state->pan,
                        state->pitch,
                        state->fx_mix,
                        state->handle
                    );
                }
                break;

            default:
                sndLogPrintf(&gEngineDataVar_1037, 0, 0U, 0U, 0, 0.0f);
                break;
        }

        stop_mask = (u32)evt->type & JFG_SND_STOP_MASK;
        state = next_state;
        if ((state != NULL) && (stop_mask == 0U)) {
            has_head_flag = (s32)(state->flags & JFG_SND_FLAG_HEAD);
        }
        if ((has_head_flag != 0) || (state == NULL) || (stop_mask != 0U)) {
            break;
        }
    }
}

void save_helper_3(s32 *state_raw) {
    OpaquePtr raw = state_raw;
    JfgSoundState *state = raw;
    JfgSndPlayer *sndp = sndGetPlayer();

    if ((state->flags & JFG_SND_FLAG_VOICE) != 0U) {
        n_alSynStopVoice(&state->voice);
        n_alSynFreeVoice(&state->voice);
    }
    sndRemoveState(state);
    sndFlushEvents(&sndp->evtq, state, 0xFFFFU);
}

void save_helper_4(s32 *state_raw) {
    OpaquePtr raw = state_raw;
    JfgSoundState *state = raw;
    JfgSndPlayer *sndp = sndGetPlayer();
    JfgSndEvent pitch_evt = {0};

    pitch_evt.type = JFG_SND_EVT_PITCH;
    pitch_evt.state = state;
    pitch_evt.data.f = sndCents2Ratio((s32)state->sound->keymap->detune) * state->pitch;
    sndPostEvent(&sndp->evtq, &pitch_evt, JFG_SND_DELAY_FRAME);
}

void save_helper_5(OpaquePtr evtq_raw, s32 *state_raw, u16 type_mask) {
    JfgAlEventQueue *evtq = evtq_raw;
    OpaquePtr target_raw = state_raw;
    JfgSoundState *target_state = target_raw;
    s32 prev_mask = osSetIntMask(1);
    JfgAlEventItem *cur = evtq->alloc_list_next;

    while (cur != NULL) {
        JfgAlEventItem *next = cur->next;

        if ((cur->evt.state == target_state) && ((cur->evt.type & type_mask) != 0U)) {
            if (next != NULL) {
                next->delta += cur->delta;
            }
            sndUnlinkNode(cur);
            evtq->event_count -= 1;
            sndLinkNode(cur, evtq);
        }
        cur = next;
    }

    osSetIntMask(prev_mask);
}

u16 getSoundStateCounts(u16 *out_free_count, u16 *out_active_count) {
    s32 prev_mask = osSetIntMask(1);
    JfgSoundState *active_cur = sndGetActiveHead();
    JfgSoundState *free_cur = sndGetFreeHead();
    JfgSoundState *tail_cur = sndGetActiveTail();
    u16 active_count = 0U;
    u16 free_count = 0U;
    u16 tail_count = 0U;

    while (active_cur != NULL) {
        active_count += 1U;
        active_cur = active_cur->next;
    }
    while (free_cur != NULL) {
        free_count += 1U;
        free_cur = free_cur->next;
    }
    while (tail_cur != NULL) {
        tail_count += 1U;
        tail_cur = tail_cur->prev;
    }

    *out_free_count = free_count;
    *out_active_count = active_count;
    osSetIntMask(prev_mask);
    return tail_count;
}

s32 * save_helper_6(OpaquePtr bank_raw, OpaquePtr sound_raw) {
    JfgAlSound *sound = sound_raw;
    JfgAlKeyMap *keymap = sound->keymap;
    s32 prev_mask = osSetIntMask(1);
    JfgSoundState *state = sndGetFreeHead();
    (void)bank_raw;

    if (state != NULL) {
        JfgSoundState *active_head;
        s32 is_looped;

        sndSetFreeHead(state->next);
        sndUnlinkNode(state);

        active_head = sndGetActiveHead();
        if (active_head != NULL) {
            state->next = active_head;
            state->prev = NULL;
            active_head->prev = state;
            sndSetActiveHead(state);
        } else {
            state->prev = NULL;
            state->next = NULL;
            sndSetActiveHead(state);
            sndSetActiveTail(state);
        }
        osSetIntMask(prev_mask);

        is_looped = (sound->envelope->decay_time + 1) == 0;
        state->sound = sound;
        state->priority = (u8)(is_looped + 0x40);
        state->play_state = JFG_SND_STATE_PENDING;
        state->pitch = 1.0f;
        state->retries = 2;
        state->flags = (u8)(keymap->key_max & 0xF0U);
        state->handle = NULL;

        if ((state->flags & JFG_SND_FLAG_DETUNE) != 0U) {
            state->base_pitch = sndCents2Ratio(((s32)keymap->key_base * 100) - 6000);
        } else {
            state->base_pitch = sndCents2Ratio((((s32)keymap->key_base * 100) + (s32)keymap->detune) - 6000);
        }

        if (is_looped != 0) {
            state->flags |= JFG_SND_FLAG_LOOP;
        }
        state->fx_mix = 0U;
        state->pan = 0x40U;
        state->vol = 0x7FFF;
    } else {
        osSetIntMask(prev_mask);
    }

    {
        OpaquePtr state_raw = state;
        return state_raw;
    }
}
