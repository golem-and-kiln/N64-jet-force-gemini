/* Sound player runtime controls and compact MIDI sequence player event dispatch/voice updates. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b15.h"

void gsSndpStop(OpaquePtr state_raw) {
    JfgAudSoundState *state = state_raw;
    JfgAudSndEvent evt = {0};

    evt.type = JFG_SNDP_EVT_FADE_STOP;
    evt.state = state;

    if (state != NULL) {
        state->flags &= (u8)~JFG_SNDP_FLAG_CHAIN;
        audPostSndEvent(&audGetSndPlayer()->evtq, &evt, 0);
    } else {
        osSyncPrintf(&gEngineDataVar_1039, 0, 0, 0, 0, 0.0f);
    }
}

void gsSndpStopAll(void) {
    save_helper_8(JFG_SNDP_STOP_ALL_MASK);
}

void gsSndpStopAllRetrigger(void) {
    save_helper_8(JFG_SNDP_STOP_RETRIGGER_MASK);
}

void gsSndpStopAllLooped(void) {
    save_helper_8(JFG_SNDP_STOP_LOOPED_MASK);
}

void gsSndpSetParam(s32 state_raw, s16 event_type, s32 param_data) {
    JfgAudSndEvent evt = {0};

    evt.type = (u16)event_type;
    evt.state = audSndStateFromS32(state_raw);
    evt.data = param_data;

    if (state_raw != 0) {
        audPostSndEvent(&audGetSndPlayer()->evtq, &evt, 0);
    } else {
        osSyncPrintf(&gEngineDataVar_1040, 0, 0, 0, 0, 0.0f);
    }
}

u16 gsSndpGetMasterVolume(s32 group_id) {
    return audReadMasterVolEntry((u8)(group_id & 0xFF));
}

void audio_helper_1(void) {
}

void gsSndpSetMasterVolume(u8 group_id, u16 volume) {
    s32 saved_mask = osSetIntMask(1);
    JfgAudSoundState *cur = audGetActiveSoundHead();

    audWriteMasterVolEntry(group_id, volume);

    while (cur != NULL) {
        if ((cur->sound->keymap->key_min & JFG_SNDP_BANK_MASK) == group_id) {
            JfgAudSndEvent evt = {0};
            evt.type = JFG_SNDP_EVT_RELEASE;
            evt.state = cur;
            audPostSndEvent(&audGetSndPlayer()->evtq, &evt, 0);
        }
        cur = cur->next;
    }

    osSetIntMask(saved_mask);
}

void gsSndpSetGlobalVolume(u32 volume) {
    if (volume > JFG_SNDP_GLOBAL_VOL_MAX) {
        volume = JFG_SNDP_GLOBAL_VOL_MAX;
    }
    gEngineDataVar_520 = volume;
}

u32 gsSndpGetGlobalVolume(void) {
    return gEngineDataVar_520;
}

void audio_helper_2(void) {
}

void gsSndpLimitVoices(s32 limit) {
    JfgAudSndPlayer *player = audGetSndPlayer();

    if (player->max_voices >= limit) {
        player->voice_limit = limit;
    } else {
        player->voice_limit = player->max_voices;
    }
}

s32 audio_helper_3(OpaquePtr player_raw) {
    JfgSeqPlayer *player = player_raw;

    do {
        switch ((JfgSeqEventType)player->cur_event.type) {
            case JFG_SEQ_EVT_REF_SEQ:
                audio_helper_4(player);
                break;

            case JFG_SEQ_EVT_FRAME: {
                JfgSeqEvent frame_evt = {0};
                frame_evt.type = JFG_SEQ_EVT_FRAME;
                audPostSndEvent(&player->evtq, &frame_evt, player->frame_time);
                break;
            }

            case JFG_SEQ_EVT_VOICE_OFF: {
                JfgSeqVoiceHandle *voice = player->cur_event.data.voice_msg.voice;
                JfgSeqVoiceState *vstate;

                n_alSynStopVoice(voice);
                n_alSynFreeVoice(voice);
                vstate = voice->vstate;
                if (vstate->osc_flags != 0U) {
                    __n_seqpStopOsc(player, vstate);
                }
                audSeqUnmapVoice(player, voice);
                break;
            }

            case JFG_SEQ_EVT_VOICE_VOL: {
                JfgSeqVoiceHandle *voice = player->cur_event.data.voice_msg.voice;
                JfgSeqVoiceState *vstate = voice->vstate;
                s32 delta = player->cur_event.data.voice_msg.delta;

                if (vstate->env_phase == 0U) {
                    vstate->env_phase = 1U;
                }
                vstate->env_end_time = player->cur_time + delta;
                vstate->env_gain = player->cur_event.data.voice_msg.val;
                n_alSynSetVol(voice->words, (u32)(s32)__n_vsVol(vstate, player), delta);
                break;
            }

            case JFG_SEQ_EVT_OSC_VOL: {
                JfgSeqVoiceState *vstate = player->cur_event.data.osc.vstate;
                OpaquePtr osc_state = player->cur_event.data.osc.osc_state;
                f32 osc_val = 0.0f;
                s32 next_delta = player->update_osc(osc_state, &osc_val);
                u32 osc_u32 = 0xFFFFFFFFU;
                s16 vol;
                s32 delta;
                JfgSeqEvent next_evt = {0};

                if ((osc_val >= 0.0f) && (osc_val < 4294967296.0f)) {
                    osc_u32 = (u32)osc_val;
                }
                vstate->tremolo = (u8)(osc_u32 & 0xFFU);

                vol = __n_vsVol(vstate, player);
                delta = __n_vsDelta(vstate, player->cur_time);
                n_alSynSetVol(vstate->voice.words, (u32)(s32)vol, delta);

                next_evt.type = JFG_SEQ_EVT_OSC_VOL;
                next_evt.data.osc.vstate = vstate;
                next_evt.data.osc.osc_state = osc_state;
                audPostSndEvent(&player->evtq, &next_evt, next_delta);
                break;
            }

            case JFG_SEQ_EVT_OSC_PITCH: {
                JfgSeqVoiceState *vstate = player->cur_event.data.osc.vstate;
                OpaquePtr osc_state = player->cur_event.data.osc.osc_state;
                u8 chan = player->cur_event.data.osc.chan;
                f32 osc_val = 0.0f;
                s32 next_delta = player->update_osc(osc_state, &osc_val);
                JfgSeqChanState *ch = &player->chan_state[chan];
                JfgSeqEvent next_evt = {0};

                vstate->vibrato = osc_val;
                n_alSynSetPitch(vstate->voice.words, ch->pitch_bend * (vstate->pitch * vstate->vibrato));

                if (ch->lpf_gain != 0U) {
                    JfgAudSound *sound = vstate->sound;
                    s32 semitones = (s32)vstate->key - (s32)sound->keymap->key_base;
                    f32 freq = ch->pitch_bend * (JFG_SEQ_LPF_BASE_HZ * alSemitones2Ratio(semitones)) * vstate->vibrato;
                    n_alSynSetLpf_freq(&vstate->voice, freq);
                }

                next_evt.type = JFG_SEQ_EVT_OSC_PITCH;
                next_evt.data.osc.vstate = vstate;
                next_evt.data.osc.osc_state = osc_state;
                next_evt.data.osc.chan = chan;
                audPostSndEvent(&player->evtq, &next_evt, next_delta);
                break;
            }

            case JFG_SEQ_EVT_SP_MIDI:
            case JFG_SEQ_EVT_MIDI_QUEUE:
                audSeqHandleMidiEvent(player, &player->cur_event);
                break;

            case JFG_SEQ_EVT_META:
                audSeqHandleMetaEvent(player, &player->cur_event);
                break;

            case JFG_SEQ_EVT_VOL: {
                JfgSeqVoiceState *vstate;

                player->master_vol = player->cur_event.data.vol.vol;
                for (vstate = player->alloc_list; vstate != NULL; vstate = vstate->next) {
                    s16 vol = __n_vsVol(vstate, player);
                    s32 delta = __n_vsDelta(vstate, player->cur_time);
                    n_alSynSetVol(vstate->voice.words, (u32)(s32)vol, delta);
                }
                break;
            }

            case JFG_SEQ_EVT_FXMIX: {
                JfgSeqVoiceState *vstate;

                player->fx_ptr_80 = player->cur_event.data.generic.ptr;
                player->fx_data_84 = player->cur_event.data.generic.word1;
                for (vstate = player->alloc_list; vstate != NULL; vstate = vstate->next) {
                    n_alSynSetFXMix(vstate->voice.words, __n_vsMix(vstate, player) & 0xFF);
                }
                break;
            }

            case JFG_SEQ_EVT_FXPARAM: {
                u8 fx_bus = player->cur_event.data.fx.fx_bus;
                u8 param_id = player->cur_event.data.fx.param_id;
                u8 aux_bus = player->cur_event.data.fx.aux_bus;

                if ((s32)param_id < 8) {
                    s32 fx_ref = n_alSynGetFXRef(fx_bus);
                    if (fx_ref != 0) {
                        n_alSynSetFXParam(fx_ref, ((s32)aux_bus << 3) | ((s32)param_id & 7), &player->cur_event.data.fx.param_val);
                    }
                } else {
                    s32 lp_ref = n_alSynGetOutputLPRef(fx_bus);
                    if (lp_ref != 0) {
                        n_alSynSetOutputLPParam(lp_ref, param_id, &player->cur_event.data.fx.param_val);
                    }
                }
                break;
            }

            case JFG_SEQ_EVT_PLAY:
                if (player->state != JFG_SEQ_STATE_PLAYING) {
                    player->state = JFG_SEQ_STATE_PLAYING;
                    __n_CSPPostNextSeqEvent(player);
                }
                break;

            case JFG_SEQ_EVT_STOP:
                if (player->state == JFG_SEQ_STATE_STOPPING) {
                    JfgSeqVoiceState *vstate;

                    while ((vstate = player->alloc_list) != NULL) {
                        n_alSynStopVoice(&vstate->voice);
                        n_alSynFreeVoice(&vstate->voice);
                        if (vstate->osc_flags != 0U) {
                            __n_seqpStopOsc(player, vstate);
                        }
                        audSeqUnmapVoice(player, &vstate->voice);
                    }
                    player->state = JFG_SEQ_STATE_STOPPED;
                }
                break;

            case JFG_SEQ_EVT_STOP_NOW:
                if (player->state == JFG_SEQ_STATE_PLAYING) {
                    JfgSeqVoiceState *vstate;
                    JfgSeqEvent stop_evt = {0};

                    n_alEvtqFlushType(&player->evtq, JFG_SEQ_EVT_REF_SEQ);
                    n_alEvtqFlushType(&player->evtq, JFG_SEQ_EVT_MIDI_QUEUE);
                    n_alEvtqFlushType(&player->evtq, JFG_SEQ_EVT_SP_MIDI);
                    n_alEvtqFlushType(&player->evtq, JFG_SEQ_EVT_OSC_VOL);
                    n_alEvtqFlushType(&player->evtq, JFG_SEQ_EVT_OSC_PITCH);

                    for (vstate = player->alloc_list; vstate != NULL; vstate = vstate->next) {
                        if (audSeqVoiceNeedsNoteKill(player, &vstate->voice, JFG_SEQ_KILL_TIME_US) != 0U) {
                            __n_seqpReleaseVoice(player, &vstate->voice, JFG_SEQ_KILL_TIME_US);
                        }
                    }

                    player->state = JFG_SEQ_STATE_STOPPING;
                    stop_evt.type = JFG_SEQ_EVT_STOP;
                    audPostSndEvent(&player->evtq, &stop_evt, JFG_SEQ_STOP_END_DELTA);
                }
                break;

            case JFG_SEQ_EVT_CHAN_PRI: {
                u8 chan = player->cur_event.data.chan_byte.chan;
                player->chan_state[chan].priority = player->cur_event.data.chan_byte.val;
                break;
            }

            case JFG_SEQ_EVT_SET_SEQ:
                player->target = player->cur_event.data.generic.ptr;
                player->chan_mask = 0xFFFFU;
                if (player->bank != NULL) {
                    __n_initFromBank(player, player->bank);
                }
                break;

            case JFG_SEQ_EVT_SET_BANK:
                player->bank = player->cur_event.data.generic.ptr;
                __n_initFromBank(player, player->bank);
                break;

            default:
                break;
        }

        player->next_delta = n_alEvtqNextEvent(&player->evtq, &player->cur_event);
    } while (player->next_delta == 0);

    player->cur_time += player->next_delta;
    return player->next_delta;
}

void audio_helper_4(OpaquePtr player_raw) {
    JfgSeqPlayer *player = player_raw;
    JfgSeqEvent evt = {0};

    if (player->target == NULL) {
        return;
    }

    audSeqNextEvent(player->target, &evt, 1);

    switch ((JfgSeqEventType)evt.type) {
        case JFG_SEQ_EVT_MIDI:
            audSeqHandleMidiEvent(player, &evt);
            __n_CSPPostNextSeqEvent(player);
            break;

        case JFG_SEQ_EVT_SYSEX:
            audSeqHandleMetaEvent(player, &evt);
            __n_CSPPostNextSeqEvent(player);
            break;

        case JFG_SEQ_EVT_END:
            if (gEngineDataVar_523 == 0) {
                JfgSeqEvent stop_evt = {0};
                player->state = JFG_SEQ_STATE_STOPPING;
                stop_evt.type = JFG_SEQ_EVT_STOP;
                audPostSndEvent(&player->evtq, &stop_evt, JFG_SEQ_STOP_END_DELTA);
            }
            break;

        case JFG_SEQ_EVT_CTRL_18:
        case JFG_SEQ_EVT_CTRL_19:
        case JFG_SEQ_EVT_CTRL_20:
            __n_CSPPostNextSeqEvent(player);
            break;

        default:
            break;
    }
}

void audio_helper_5(OpaquePtr player_raw, u8 chan) {
    JfgSeqPlayer *player = player_raw;
    JfgSeqVoiceState *vstate;

    for (vstate = player->alloc_list; vstate != NULL; vstate = vstate->next) {
        if ((vstate->channel == chan) && (vstate->env_phase != JFG_SEQ_VOICE_RELEASING)) {
            s16 vol = __n_vsVol(vstate, player);
            s32 delta = __n_vsDelta(vstate, player->cur_time);
            n_alSynSetVol(vstate->voice.words, (u32)(s32)vol, delta);
        }
    }
}

void audio_helper_6(OpaquePtr player_raw, u8 chan) {
    JfgSeqPlayer *player = player_raw;
    JfgSeqChanState *ch = &player->chan_state[chan];
    s8 cutoff_offset = (s8)((s32)ch->lpf_cutoff_offset - JFG_SEQ_LPF_CUTOFF_BIAS);
    f32 pitch_bend = ch->pitch_bend;
    JfgSeqVoiceState *vstate;

    for (vstate = player->alloc_list; vstate != NULL; vstate = vstate->next) {
        if (vstate->channel == chan) {
            s16 lpf_gain = (s16)ch->lpf_gain;
            n_alSynSetLpf_gain(&vstate->voice, lpf_gain);

            if (lpf_gain != 0) {
                JfgAudSound *sound = vstate->sound;
                s32 semitones = ((s32)vstate->key - (s32)sound->keymap->key_base) + (s32)cutoff_offset;
                f32 freq = alSemitones2Ratio(semitones) * JFG_SEQ_LPF_BASE_HZ * pitch_bend;
                n_alSynSetLpf_freq(&vstate->voice, freq);
            }
        }
    }
}
