/* N64 n_audio sequence event decoding, event queue insertion, synth parameter/PVoice pooling, and voice release helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b17.h"

void audio_helper_9(OpaquePtr evtq_raw, s32 *item_raw) {
    Wave2MemAiJfgAlEventQueue *evtq = evtq_raw;
    OpaquePtr item_opaque = item_raw;
    JfgAlEventListItem *item = item_opaque;
    s32 prev_mask = osSetIntMask(1);
    JfgAlLink *node = &evtq->alloc_list;

    while (node != NULL) {
        if (node->next == NULL) {
            audAlLink(&item->node, node);
            evtq->event_count += 1;
            break;
        } else {
            OpaquePtr next_raw = node->next;
            JfgAlEventListItem *next_item = next_raw;

            if (item->delta < next_item->delta) {
                next_item->delta -= item->delta;
                audAlLink(&item->node, node);
                evtq->event_count += 1;
                break;
            } else {
                item->delta -= next_item->delta;
                node = node->next;
            }
        }
    }

    osSetIntMask(prev_mask);
}

void audio_helper_10(OpaquePtr seqp_raw, f32 qnpt_scale) {
    JfgAlCSPlayer *seqp = seqp_raw;

    if (seqp->target != NULL) {
        seqp->uspt = (s32)(qnpt_scale * seqp->target->qnpt);
    } else {
        seqp->uspt = JFG_AUD_USPT_DEFAULT;
    }
}

void __n_CSPPostNextSeqEvent(OpaquePtr seqp_raw) {
    JfgAlCSPlayer *seqp = seqp_raw;
    u32 delta_ticks = 0U;
    JfgAlEvent evt;

    if ((seqp->state != JFG_AUD_SEQ_STATE_PLAYING) || (seqp->target == NULL)) {
        return;
    }
    if (__alCSeqNextDelta(seqp->target, &delta_ticks) == 0) {
        return;
    }

    memset(&evt, 0, sizeof(evt));
    evt.type = JFG_AUD_EVT_SEQ_NEXT;
    n_alEvtqPostEvent(audPackAddr(&seqp->evtq), &evt.type, (s32)((u32)seqp->uspt * delta_ticks));
}

void audio_helper_11(void) {
}

s32 audio_helper_12(OpaquePtr seq_raw, s32 track, OpaquePtr evt_raw, s32 do_loop) {
    JfgAlCSeq *seq = seq_raw;
    JfgAlEvent *evt = evt_raw;
    u8 status = audio_helper_14(seq, track);

    if (status == JFG_AUD_MIDI_META_EVENT) {
        u8 meta_type = audio_helper_14(seq, track);

        if (meta_type == JFG_AUD_META_TEMPO) {
            evt->type = JFG_AUD_EVT_TEMPO;
            evt->msg.tempo.status = status;
            evt->msg.tempo.type = meta_type;
            evt->msg.tempo.byte1 = audio_helper_14(seq, track);
            evt->msg.tempo.byte2 = audio_helper_14(seq, track);
            evt->msg.tempo.byte3 = audio_helper_14(seq, track);
            seq->last_status[track] = 0U;
        } else if (meta_type == JFG_AUD_META_END_OF_TRACK) {
            u32 track_bit = 1U << (u32)track;

            seq->valid_tracks ^= track_bit;
            if (seq->valid_tracks != 0U) {
                evt->type = JFG_AUD_EVT_TRACK_END;
            } else {
                evt->type = JFG_AUD_EVT_SEQ_END;
            }
        } else if (meta_type == JFG_AUD_META_MARKER_2E) {
            u8 hi_byte = audio_helper_14(seq, track);
            u8 lo_byte;

            evt->msg.midi.duration = (s32)hi_byte << 8;
            lo_byte = audio_helper_14(seq, track);
            evt->msg.midi.duration += (s32)lo_byte;
            seq->last_status[track] = 0U;
            evt->type = JFG_AUD_EVT_MARKER_2E;
        } else if (meta_type == JFG_AUD_META_LOOP_2D) {
            BytePtr cursor = seq->cur_loc[track];
            u8 init_count = *cursor;
            u8 rem_count;

            cursor++;
            rem_count = *cursor;
            if ((rem_count == 0U) || (do_loop == 0)) {
                *cursor = init_count;
                seq->cur_loc[track] = cursor + 5;
            } else {
                s32 back_off;

                if (rem_count != 0xFFU) {
                    *cursor = (u8)(rem_count - 1U);
                }
                cursor++;
                back_off = (s32)(*cursor++) << 24;
                back_off += (s32)(*cursor++) << 16;
                back_off += (s32)(*cursor++) << 8;
                back_off += (s32)(*cursor++);
                seq->cur_loc[track] = cursor - back_off;
            }
            seq->last_status[track] = 0U;
            evt->type = JFG_AUD_EVT_LOOP_2D;
        }
    } else {
        u8 msg_cmd;

        evt->type = JFG_AUD_EVT_MIDI;
        if ((status & 0x80U) != 0U) {
            evt->msg.midi.status = (u8)((status & 0xF0U) | (u32)track);
            evt->msg.midi.byte1 = audio_helper_14(seq, track);
            seq->last_status[track] = evt->msg.midi.status;
        } else {
            evt->msg.midi.status = seq->last_status[track];
            evt->msg.midi.byte1 = status;
        }

        msg_cmd = (u8)(evt->msg.midi.status & 0xF0U);
        if ((msg_cmd != 0xC0U) && (msg_cmd != 0xD0U)) {
            evt->msg.midi.byte2 = audio_helper_14(seq, track);
            if (msg_cmd == 0x90U) {
                evt->msg.midi.duration = audio_helper_15(seq, track);
            }
        } else {
            evt->msg.midi.byte2 = 0U;
        }
    }

    return 1;
}

void audio_helper_13(void) {
}

u8 audio_helper_14(OpaquePtr seq_raw, s32 track) {
    JfgAlCSeq *seq = seq_raw;
    u8 out_byte;

    if (seq->cur_bup_cnt[track] != 0U) {
        out_byte = *seq->cur_bup_loc[track];
        seq->cur_bup_loc[track] += 1;
        seq->cur_bup_cnt[track] = (u8)(seq->cur_bup_cnt[track] - 1U);
    } else {
        out_byte = *seq->cur_loc[track];
        seq->cur_loc[track] += 1;
        if (out_byte == JFG_AUD_LZ_ESCAPE_BYTE) {
            u8 next_byte = *seq->cur_loc[track];

            seq->cur_loc[track] += 1;
            if (next_byte != JFG_AUD_LZ_ESCAPE_BYTE) {
                u8 hi_off = next_byte;
                u8 lo_off = *seq->cur_loc[track];
                u8 run_len;
                s32 back_off;

                seq->cur_loc[track] += 1;
                run_len = *seq->cur_loc[track];
                seq->cur_loc[track] += 1;
                back_off = ((s32)hi_off << 8) + (s32)lo_off;
                seq->cur_bup_loc[track] = (seq->cur_loc[track] - back_off) - 4;
                seq->cur_bup_cnt[track] = run_len;
                out_byte = *seq->cur_bup_loc[track];
                seq->cur_bup_loc[track] += 1;
                seq->cur_bup_cnt[track] = (u8)(seq->cur_bup_cnt[track] - 1U);
            }
        }
    }

    return out_byte;
}

s32 audio_helper_15(OpaquePtr seq_raw, s32 track) {
    s32 value = (s32)audio_helper_14(seq_raw, track);

    if ((value & 0x80) != 0) {
        s32 next_byte;

        value &= 0x7F;
        do {
            next_byte = (s32)audio_helper_14(seq_raw, track);
            value = (value << 7) + (next_byte & 0x7F);
        } while ((next_byte & 0x80) != 0);
    }

    return value;
}

s32 * __n_allocParam(void) {
    JfgNAlSynth *synth = gEngineDataVar_525;
    JfgAlParam *param = synth->param_list;
    OpaquePtr param_raw = NULL;

    if (param != NULL) {
        synth->param_list = param->next;
        param->next = NULL;
        gEngineDataVar_526 += 1;
        if (gEngineDataVar_527 < gEngineDataVar_526) {
            gEngineDataVar_527 = gEngineDataVar_526;
        }
        param_raw = param;
    }

    return param_raw;
}

void _n_freeParam(s32 *param_raw) {
    JfgNAlSynth *synth = gEngineDataVar_525;
    OpaquePtr raw = param_raw;
    JfgAlParam *param = raw;

    param->next = synth->param_list;
    synth->param_list = param;
    gEngineDataVar_526 -= 1;
}

void _n_collectPVoices(void) {
    JfgNAlSynth *synth = gEngineDataVar_525;

    while (synth->p_lame_list.next != NULL) {
        JfgAlLink *pvoice = synth->p_lame_list.next;

        audAlUnlink(pvoice);
        audAlLink(pvoice, &synth->p_free_list);
    }
}

void _n_freePVoice(s32 *pvoice_raw) {
    JfgNAlSynth *synth = gEngineDataVar_525;
    OpaquePtr raw = pvoice_raw;
    JfgAlLink *pvoice = raw;

    audAlUnlink(pvoice);
    audAlLink(pvoice, &synth->p_lame_list);
}

s32 audio_helper_16(s32 microseconds) {
    JfgNAlSynth *synth = gEngineDataVar_525;
    f32 samples = (((f32)microseconds * (f32)synth->output_rate) / gEngineDataVar_1047) + 0.5f;

    return (s32)samples;
}

s32 _n_timeToSamples(s32 microseconds) {
    return audio_helper_16(microseconds) & ~0xF;
}

s32 audio_helper_17(BytePtr *out_player) {
    JfgNAlSynth *synth = gEngineDataVar_525;
    s32 min_delta = 0x7FFFFFFF;
    JfgAlPlayer *cur = synth->head;
    JfgAlPlayer *selected;
    OpaquePtr selected_raw;

    *out_player = NULL;
    while (cur != NULL) {
        s32 delta = cur->samples_left - synth->cur_samples;

        if (delta < min_delta) {
            OpaquePtr cur_raw = cur;

            *out_player = cur_raw;
            min_delta = delta;
        }
        cur = cur->next;
    }

    selected_raw = *out_player;
    selected = selected_raw;
    return selected->samples_left;
}

s32 audio_helper_18(BytePtr *out_pvoice, s16 priority) {
    JfgNAlSynth *synth = gEngineDataVar_525;
    s32 stolen = 0;

    if (synth->p_lame_list.next != NULL) {
        OpaquePtr pv_raw = synth->p_lame_list.next;
        JfgAlLink *pv_node = pv_raw;

        *out_pvoice = pv_raw;
        audAlUnlink(pv_node);
        audAlLink(pv_node, &synth->p_alloc_list);
    } else if (synth->p_free_list.next != NULL) {
        OpaquePtr pv_raw = synth->p_free_list.next;
        JfgAlLink *pv_node = pv_raw;

        *out_pvoice = pv_raw;
        audAlUnlink(pv_node);
        audAlLink(pv_node, &synth->p_alloc_list);
    } else {
        OpaquePtr pv_raw = synth->p_alloc_list.next;
        JfgNAlPVoice *pv = pv_raw;

        while (pv != NULL) {
            if ((priority >= pv->vvoice->priority) && (pv->offset == 0)) {
                OpaquePtr candidate_raw = pv;

                *out_pvoice = candidate_raw;
                priority = pv->vvoice->priority;
                stolen = 1;
            }
            pv_raw = pv->node.next;
            pv = pv_raw;
        }
    }

    return stolen;
}

void __n_unmapVoice(OpaquePtr seqp_raw, s32 voice_addr) {
    JfgAlCSPlayer *seqp = seqp_raw;
    OpaquePtr target_voice = audUnpackAddr(voice_addr);
    JfgAlVoiceState *prev = NULL;
    JfgAlVoiceState *vs = seqp->v_alloc_head;

    while (vs != NULL) {
        OpaquePtr vs_voice = &vs->voice;

        if (vs_voice == target_voice) {
            if (prev != NULL) {
                prev->next = vs->next;
            } else {
                seqp->v_alloc_head = vs->next;
            }
            if (seqp->v_alloc_tail == vs) {
                seqp->v_alloc_tail = prev;
            }
            vs->next = seqp->v_free_list;
            seqp->v_free_list = vs;
            seqp->v_added = (u8)(seqp->v_added - 1U);
            return;
        }
        prev = vs;
        vs = vs->next;
    }
}

void __n_seqpReleaseVoice(OpaquePtr seqp_raw, OpaquePtr voice_raw, s32 delta_time) {
    JfgAlCSPlayer *seqp = seqp_raw;
    JfgNAlVoice *voice = voice_raw;
    JfgAlVoiceState *vs = voice->client_private_data;
    JfgAlEvent evt;

    if (vs->env_phase == 0U) {
        OpaquePtr item_raw = seqp->evtq.alloc_list.next;
        JfgAlEventListItem *item = item_raw;

        while (item != NULL) {
            OpaquePtr next_raw = item->node.next;
            JfgAlEventListItem *next_item = next_raw;

            if ((item->evt.type == JFG_AUD_EVT_ENV_DECAY) && (item->evt.msg.note.voice == voice_raw)) {
                if (next_item != NULL) {
                    next_item->delta += item->delta;
                }
                audAlUnlink(&item->node);
                audAlLink(&item->node, &seqp->evtq.free_list);
            }
            item = next_item;
        }
    }

    vs->velocity = 0U;
    vs->env_phase = JFG_AUD_VOICE_PHASE_RELEASE;
    vs->env_gain = 0U;
    vs->env_end_time = seqp->cur_samples + delta_time;
    n_alSynSetPriority(voice_raw, 0);
    n_alSynSetVol(voice_raw, 0U, delta_time);

    memset(&evt, 0, sizeof(evt));
    evt.type = JFG_AUD_EVT_NOTE_RELEASE;
    evt.msg.note.voice = voice_raw;
    delta_time += JFG_AUD_RELEASE_OFFSET_US;
    n_alEvtqPostEvent(audPackAddr(&seqp->evtq), &evt.type, delta_time);
}
