/* Sequence playback, RSP audio task scheduling, audio DMA sample cache, and sound priority queue. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b09.h"

void core_helper_1(u8 seq_id, s32 seq_player) {
    OpaquePtr seq_file_raw = seqFile;
    const JfgSeqFileHeader *seq_hdr = seq_file_raw;

    core_helper_3(seq_player);
    if ((s32)seq_id < (s32)seq_hdr->count) {
        if ((u32)seq_player == tuneSeqPlayer) {
            gEngineDataVar_13 = seq_id;
            return;
        }
        gEngineDataVar_14 = seq_id;
    }
}

void core_helper_2(s32 seq_player, s32 seq_buf, BytePtr pending_seq_id, s32 seq_state) {
    /* TODO: game_api.h omits seq_player arg on n_alCSPGetState and 4th arg (seqLen[song_id]) on piRomLoadSection. */
    if ((n_alCSPGetState() == 0) && (*pending_seq_id != 0U)) {
        u8 song_id = *pending_seq_id;
        OpaquePtr seq_file_raw = seqFile;
        OpaquePtr seq_index_raw = seqIndex;
        const JfgSeqFileEntry *file_entries = seq_file_raw;
        const JfgSeqIndexEntry *index_entries = seq_index_raw;
        s32 base_offset = piRomGetSectionPtr(JFG_SEQ_ROM_SECTION, 0);
        u32 seq_size = (u32)(file_entries[song_id].end_offset - base_offset);

        piRomLoadSection(JFG_SEQ_ROM_SECTION, seq_buf, jfgU32ToOpaque(seq_size));
        n_alCSeqNew(seq_state, seq_buf);
        n_alCSPSetSeq(seq_player, seq_state);
        n_alCSPPlay(seq_player);

        if ((u32)seq_player == tuneSeqPlayer) {
            u8 tempo_bpm;
            s32 ch;

            gEngineStateVar_3 = *pending_seq_id;
            gEngineDataVar_9 = 1U;
            if (gEngineDataVar_18 != 0) {
                amTuneSetVolume((s32)gEngineDataVar_1);
            } else {
                amTuneSetVolume((s32)index_entries[*pending_seq_id].volume);
            }

            tempo_bpm = index_entries[*pending_seq_id].tempo_bpm;
            if (tempo_bpm != 0U) {
                amTuneSetTempoBPM((s32)tempo_bpm);
            } else {
                gEngineStateVar_6 = -1;
            }

            amTuneSetReverbOnOff((s32)index_entries[*pending_seq_id].reverb);
            if (gEngineStateVar_13 != -1) {
                for (ch = 0; ch < 16; ch++) {
                    if ((gEngineStateVar_13 & (1 << ch)) != 0) {
                        amTuneUnmuteChl(ch);
                    } else {
                        amTuneMuteChl(ch);
                    }
                }
            }
        } else {
            u8 tempo_bpm = index_entries[*pending_seq_id].tempo_bpm;

            amAmbientSetVolume(index_entries[*pending_seq_id].volume);
            if (tempo_bpm != 0U) {
                amAmbientSetTempoBPM((s32)tempo_bpm);
            }
            gEngineStateVar_4 = *pending_seq_id;
        }
        *pending_seq_id = 0U;
    }
    gEngineDataVar_18 = 0;
    gEngineDataVar_19 = 0;
}

void core_helper_3(s32 seq_player) {
    /* TODO: game_api.h omits seq_player arg on n_alCSPStop. */
    OpaquePtr ambient_raw = ambientSeqPlayer;

    if (((u32)seq_player == tuneSeqPlayer) && (gEngineDataVar_9 != 0U)) {
        n_alCSPStop();
        gEngineDataVar_9 = 0U;
        gEngineDataVar_13 = 0U;
    } else if ((jfgS32ToOpaque(seq_player) == ambient_raw) && (gEngineDataVar_10 != 0)) {
        n_alCSPStop();
        gEngineDataVar_10 = 0;
        gEngineDataVar_14 = 0U;
    }
}

void forcelink(void) {
    n_alCSPNew(NULL, NULL);
    n_alCSPSetMessageQ(NULL, NULL);
}

s32 scalevol(s32 volume) {
    return (s32)((f32)volume * 0.5f);
}

void core_helper_4(s32 unused_arg) {
    s32 sched_msg_word = 0;
    s32 rsp_msg_word = 0;
    s32 should_exit = 0;
    OpaquePtr sched_raw = jfgS32ToOpaque(gEngineStateVar_15);

    (void)unused_arg;
    osScAddClient(sched_raw, &gEngineStateVar_17, &gEngineStateVar_24, 1);

    while (should_exit == 0) {
        const JfgSchedMsg *msg;

        osRecvMesg(&gEngineStateVar_24, &sched_msg_word, 1);
        msg = jfgS32ToOpaque(sched_msg_word);
        switch (msg->type) {
            case JFG_AUDIO_MSG_PRE_NMI:
                break;
            case JFG_AUDIO_MSG_RETRACE:
                core_helper_5();
                osRecvMesg(&gEngineStateVar_25, &rsp_msg_word, 1);
                core_helper_6();
                break;
            case JFG_AUDIO_MSG_STOP:
                should_exit = 1;
                break;
            default:
                break;
        }
    }

    n_alClose(&gEngineStateVar_22);
}

void core_helper_5(void) {
    /* TODO: game_api.h omits pointer args on mmFree and extra unused args on osVirtualToPhysical/osScGetCmdQ. */
    OpaquePtr mgr_raw = &gEngineStateVar_19;
    OpaquePtr cache_raw = &gEngineStateVar_28;
    JfgAudioMgrState *audio_mgr = mgr_raw;
    JfgAudioDmaCache *cache = cache_raw;
    s32 cmd_count = 0;
    u32 ai_words;
    s32 req_mode;
    s32 phys_out;
    s32 cmd_start;
    s32 cmd_end;
    s32 cmd_q;
    s32 i;

    core_helper_9();
    ai_words = gHardwareIoReg_19 >> 2;
    osAiSetNextBuffer(
        jfgOpaqueToS32(audio_mgr->sample_bufs[gEngineDataVar_23]),
        (s32)audio_mgr->sample_counts[gEngineDataVar_23] * 4
    );

    req_mode = gEngineDataVar_27;
    if (req_mode == 1) {
        gEngineStateVar_37 += 2;
        if (gEngineStateVar_37 >= JFG_AUDIO_RAMP_MAX) {
            gEngineStateVar_37 = JFG_AUDIO_RAMP_MAX;
            gEngineDataVar_30 = 1;
        } else {
            gEngineDataVar_30 = 0;
        }
    }

    if (gEngineDataVar_29 > 0) {
        gEngineDataVar_29 -= 1;
        if (gEngineDataVar_29 <= 0) {
            OpaquePtr pool_raw = gEngineDataVar_20;
            JfgAudioDmaPool *pool = pool_raw;

            mmFree();
            mmFree();
            for (i = 0; i < JFG_AUDIO_DMA_NODE_COUNT; i++) {
                JfgAudioDmaNode *node = &pool->nodes[i];
                OpaquePtr node_raw = node;

                if (cache->active_head == node) {
                    cache->active_head = node->next;
                }
                if (cache->free_head == node) {
                    cache->free_head = node->next;
                }
                alUnlink(node_raw);
            }
            mmFree();
            gEngineDataVar_20 = NULL;
        }
    }

    if (gEngineDataVar_28 != req_mode) {
        gEngineDataVar_30 = 0;
        if ((req_mode == 1) && (gEngineDataVar_20 == NULL)) {
            OpaquePtr cmd_pair_raw = mmAlloc(JFG_AUDIO_CMD_BUF_ALLOC_SIZE, -1);
            JfgAudioCmdBufPair *cmd_pair = cmd_pair_raw;
            OpaquePtr sample_alloc_raw = mmAlloc(gEngineStateVar_33 * 0x48, -1);
            u8 *sample_cursor = sample_alloc_raw;
            s32 sample_stride = gEngineStateVar_33 * 0x18;
            OpaquePtr pool_raw;
            JfgAudioDmaPool *pool;

            audio_mgr->highrate_cmd_lists[0] = cmd_pair->buf[0];
            audio_mgr->highrate_cmd_lists[1] = cmd_pair->buf[1];
            for (i = 0; i < JFG_AUDIO_RING_BUFS; i++) {
                audio_mgr->highrate_sample_bufs[i] = sample_cursor;
                audio_mgr->sample_bufs[i] = sample_cursor;
                sample_cursor += sample_stride;
            }
            audio_mgr->cmd_lists[0] = audio_mgr->highrate_cmd_lists[0];
            audio_mgr->cmd_lists[1] = audio_mgr->highrate_cmd_lists[1];

            pool_raw = mmAlloc(JFG_AUDIO_DMA_POOL_ALLOC_SIZE, -1);
            pool = pool_raw;
            gEngineDataVar_20 = pool_raw;
            if (cache->free_head != NULL) {
                alLink(pool_raw, cache->free_head);
            } else {
                cache->free_head = &pool->nodes[0];
                pool->nodes[0].next = NULL;
                pool->nodes[0].prev = NULL;
            }
            for (i = 0; i < JFG_AUDIO_DMA_NODE_COUNT - 1; i++) {
                OpaquePtr next_raw = &pool->nodes[i + 1];
                OpaquePtr cur_raw = &pool->nodes[i];

                alLink(next_raw, cur_raw);
                pool->nodes[i].ram_buf = pool->buffers[i];
            }
            pool->nodes[JFG_AUDIO_DMA_NODE_COUNT - 1].ram_buf = pool->buffers[JFG_AUDIO_DMA_NODE_COUNT - 1];
            gEngineStateVar_37 = 1;
        } else {
            for (i = 0; i < JFG_AUDIO_RING_BUFS; i++) {
                audio_mgr->sample_bufs[i] = audio_mgr->orig_sample_bufs[i];
            }
            gEngineDataVar_29 = JFG_AUDIO_FREE_DELAY_FRAMES;
            audio_mgr->cmd_lists[0] = audio_mgr->orig_cmd_lists[0];
            audio_mgr->cmd_lists[1] = audio_mgr->orig_cmd_lists[1];
        }
        gEngineDataVar_28 = req_mode;
    }

    if (req_mode == 0) {
        gEngineDataVar_31 = 2;
    } else {
        gEngineDataVar_31 = gEngineStateVar_37 * 2;
    }

    phys_out = osVirtualToPhysical(jfgOpaqueToS32(audio_mgr->sample_bufs[gEngineDataVar_22]), NULL, 0);
    if ((ai_words >= JFG_AUDIO_SAMPLE_THRESH) && (gEngineDataVar_26 != 0)) {
        gEngineDataVar_26 = 0;
        audio_mgr->sample_counts[gEngineDataVar_22] = (s16)gEngineStateVar_32;
    } else {
        gEngineDataVar_26 = 1;
        audio_mgr->sample_counts[gEngineDataVar_22] = (s16)gEngineStateVar_31;
    }

    if (gEngineDataVar_27 == 1) {
        audio_mgr->sample_counts[gEngineDataVar_22] =
            (s16)(audio_mgr->sample_counts[gEngineDataVar_22] * gEngineStateVar_37);
    }

    cmd_start = jfgOpaqueToS32(audio_mgr->cmd_lists[gEngineDataVar_21]);
    cmd_end = n_alAudioFrame(
        cmd_start,
        &cmd_count,
        phys_out,
        audio_mgr->sample_counts[gEngineDataVar_22]
    );
    if (gEngineDataVar_32 < cmd_count) {
        gEngineDataVar_32 = cmd_count;
    }

    audio_mgr->task_msg_q = &gEngineStateVar_25;
    audio_mgr->task_status = 1;
    audio_mgr->task_total_time = -1;
    audio_mgr->task_flags = 2U;
    audio_mgr->task_next = NULL;
    audio_mgr->task_msg = 0;
    audio_mgr->task_reserved_2F8 = 0xFF;
    audio_mgr->task_reserved_2F4 = 0;
    audio_mgr->task_reserved_2FC = 0;
    audio_mgr->ostask_type = 2U;
    audio_mgr->ostask_flags = 2U;
    audio_mgr->ostask_ucode_boot = &gRspMicrocodeChunk_2;
    audio_mgr->ostask_ucode_boot_size = jfgPtrDiffBytes(&gRspMicrocodeChunk_3, &gRspMicrocodeChunk_2);
    audio_mgr->ostask_ucode = &gRspMicrocodeChunk_1;
    audio_mgr->ostask_ucode_data = &gEngineDataVar_1099;
    audio_mgr->ostask_ucode_size = 0x1000;
    audio_mgr->ostask_ucode_data_size = 0x800;
    audio_mgr->ostask_data_ptr = jfgS32ToOpaque(cmd_start);
    audio_mgr->ostask_yield_data_ptr = NULL;
    audio_mgr->ostask_data_size = ((cmd_end - cmd_start) >> 3) * 8;
    audio_mgr->ostask_yield_data_size = 0;

    cmd_q = osScGetCmdQ(gEngineStateVar_15, cmd_end, &gRspMicrocodeChunk_2);
    osSendMesg(cmd_q, &gEngineStateVar_23, 0);

    gEngineDataVar_21 ^= 1;
    gEngineDataVar_23 = gEngineDataVar_22;
    gEngineDataVar_22 = (gEngineDataVar_22 + 1) % JFG_AUDIO_RING_BUFS;
    gEngineDataVar_24 += 1U;
}

void core_helper_6(void) {
    if ((osAiGetLength() >> 2) == 0U) {
        if (gEngineDataVar_34 == NULL) {
            gEngineDataVar_34 = NULL;
        }
    }
}

s32 core_helper_7(u32 rom_addr, s32 len, s32 unused_arg) {
    OpaquePtr cache_raw = &gEngineStateVar_28;
    OpaquePtr io_mesgs_raw = &gEngineStateVar_34;
    JfgAudioDmaCache *cache = cache_raw;
    JfgOsPiIoMesg *io_mesgs = io_mesgs_raw;
    u32 align_off = rom_addr & 1U;
    JfgAudioDmaNode *prev_node = NULL;
    JfgAudioDmaNode *cur = cache->active_head;
    JfgAudioDmaNode *free_node;
    u32 dma_rom_addr;
    OpaquePtr ram_buf;
    OpaquePtr free_node_raw;
    OpaquePtr io_mesg_raw;

    (void)unused_arg;
    while (cur != NULL) {
        if (rom_addr < cur->rom_addr) {
            break;
        }
        prev_node = cur;
        if ((s32)(rom_addr + (u32)len) <= (s32)(cur->rom_addr + JFG_AUDIO_DMA_BUF_SIZE)) {
            u8 *ram_bytes = cur->ram_buf;

            cur->last_frame = gEngineDataVar_24;
            return osVirtualToPhysical(
                jfgOpaqueToS32(&ram_bytes[rom_addr - cur->rom_addr]),
                NULL,
                0U
            );
        }
        cur = cur->next;
    }

    free_node = cache->free_head;
    if (free_node == NULL) {
        if (prev_node == NULL) {
            prev_node = cache->active_head;
        }
        return osVirtualToPhysical(jfgOpaqueToS32(prev_node->ram_buf), NULL, 0U) + (s32)align_off;
    }

    cache->free_head = free_node->next;
    free_node_raw = free_node;
    alUnlink(free_node_raw);

    if (prev_node != NULL) {
        alLink(free_node_raw, prev_node);
    } else {
        JfgAudioDmaNode *head = cache->active_head;

        cache->active_head = free_node;
        if (head != NULL) {
            free_node->next = head;
            free_node->prev = NULL;
            head->prev = free_node;
        } else {
            free_node->next = NULL;
            free_node->prev = NULL;
        }
    }

    dma_rom_addr = rom_addr - align_off;
    free_node->rom_addr = dma_rom_addr;
    free_node->last_frame = gEngineDataVar_24;
    ram_buf = free_node->ram_buf;

    io_mesg_raw = &io_mesgs[gEngineDataVar_25];
    gEngineDataVar_25 += 1U;
    osPiStartDma(
        io_mesg_raw,
        1,
        0,
        (s32)dma_rom_addr,
        ram_buf,
        JFG_AUDIO_DMA_BUF_SIZE,
        &gEngineStateVar_35
    );

    return osVirtualToPhysical(jfgOpaqueToS32(ram_buf), NULL, 0U) + (s32)align_off;
}

OpaquePtr core_helper_8(BytePtr *out_cache) {
    OpaquePtr cache_raw = &gEngineStateVar_28;
    OpaquePtr static_nodes_raw = &gEngineStateVar_29;
    JfgAudioDmaCache *cache = cache_raw;

    if (cache->initialized == 0U) {
        cache->active_head = NULL;
        cache->free_head = static_nodes_raw;
        cache->initialized = 1U;
    }
    *out_cache = cache_raw;
    return core_helper_7;
}

void core_helper_9(void) {
    OpaquePtr cache_raw = &gEngineStateVar_28;
    JfgAudioDmaCache *cache = cache_raw;
    JfgAudioDmaNode *cur;
    s32 dma_msg = 0;
    u32 i;

    for (i = 0U; i < gEngineDataVar_25; i++) {
        osRecvMesg(&gEngineStateVar_35, &dma_msg, 0);
    }

    cur = cache->active_head;
    while (cur != NULL) {
        JfgAudioDmaNode *next = cur->next;

        if ((cur->last_frame + 1U) < gEngineDataVar_24) {
            OpaquePtr cur_raw = cur;

            if (cur == cache->active_head) {
                cache->active_head = next;
            }
            alUnlink(cur_raw);
            if (cache->free_head != NULL) {
                alLink(cur_raw, cache->free_head);
            } else {
                cache->free_head = cur;
                cur->next = NULL;
                cur->prev = NULL;
            }
        }
        cur = next;
    }

    gEngineDataVar_25 = 0U;
}

void core_helper_10(OpaquePtr snd_raw, s32 priority, s32 pitch_bits, s32 pan, s32 fx_mix) {
    /* TODO: game_api.h omits voice_handle arg on amSndStop. */
    JfgSoundInstance *snd = snd_raw;
    u8 bank = snd->queue_bank;
    const void *counts_raw = &gEngineDataVar_35;
    const s32 *counts = counts_raw;
    OpaquePtr banks_raw = &gEngineStateVar_45;
    JfgSoundBankGroup *banks = banks_raw;
    s32 slot_count = counts[bank];
    JfgSoundQueueSlot *slots;
    f32 pitch_val = jfgBitsToF32((u32)pitch_bits);
    u8 min_priority;
    s32 best_idx = 0;
    s32 i;

    if ((bank == 0U) || (slot_count <= 0)) {
        return;
    }

    slots = banks[bank - 1U].slots;
    for (i = 0; i < slot_count; i++) {
        if (slots[i].snd == snd) {
            slots[i].pitch = pitch_val;
            slots[i].pan_word = pan;
            slots[i].priority = (u8)priority;
            slots[i].fx_mix = (u8)fx_mix;
            return;
        }
    }

    min_priority = slots[0].priority;
    for (i = 0; i < slot_count; i++) {
        if (slots[i].snd == NULL) {
            slots[i].snd = snd;
            slots[i].pitch = pitch_val;
            slots[i].pan_word = pan;
            slots[i].priority = (u8)priority;
            slots[i].fx_mix = (u8)fx_mix;
            return;
        }
        if ((s32)min_priority >= (s32)slots[i].priority) {
            min_priority = slots[i].priority;
            best_idx = i;
        }
    }

    if ((s32)min_priority < priority) {
        JfgSoundQueueSlot *victim = &slots[best_idx];

        if (victim->snd->voice_handle != 0) {
            amSndStop();
        }
        victim->snd = snd;
        victim->pitch = pitch_val;
        victim->pan_word = pan;
        victim->priority = (u8)priority;
        victim->fx_mix = (u8)fx_mix;
    }
}

void core_helper_11(s32 bank_idx) {
    const void *counts_raw = &gEngineDataVar_36;
    const s32 *bank_counts = counts_raw;
    OpaquePtr banks_raw = &gEngineStateVar_45;
    JfgSoundBankGroup *banks = banks_raw;
    s32 slot_count = bank_counts[bank_idx];
    JfgSoundQueueSlot *slots = banks[bank_idx].slots;
    s32 i;

    for (i = 0; i < slot_count; i++) {
        JfgSoundInstance *snd = slots[i].snd;

        if (snd != NULL) {
            s32 handle = snd->voice_handle;

            if ((handle == 0) && (((snd->flags_11 & 4U) == 0U) || (snd->started_flag == 0U))) {
                amSndPlayDirect(
                    (s32)snd->sfx_id,
                    slots[i].priority,
                    (u8)((u32)slots[i].pan_word & 0xFFU),
                    slots[i].pitch,
                    slots[i].fx_mix,
                    &snd->voice_handle
                );
                handle = snd->voice_handle;
            }

            if (handle != 0) {
                gsSndpSetParam(handle, 8, scalevol((s32)((u32)slots[i].priority << 8)));
                gsSndpSetParam(handle, 0x10, jfgF32ToS32(slots[i].pitch));
                gsSndpSetParam(handle, 4, slots[i].pan_word);
                gsSndpSetPriority(jfgS32ToOpaque(handle), (s32)snd->snd_priority);
                amSndSetEcho(handle, snd->echo_a, snd->echo_b, snd->echo_c);
                gsSndpSetParam(handle, 0x100, (s32)slots[i].fx_mix);
            }

            snd->started_flag = 1U;
            slot_count = bank_counts[bank_idx];
        }
    }
}

void core_helper_12(OpaquePtr snd_raw) {
    JfgSoundInstance *snd = snd_raw;
    u8 bank = snd->queue_bank;
    const void *counts_raw = &gEngineDataVar_35;
    const s32 *counts = counts_raw;
    OpaquePtr banks_raw = &gEngineStateVar_45;
    JfgSoundBankGroup *banks = banks_raw;
    s32 slot_count = counts[bank];
    JfgSoundQueueSlot *slots;
    s32 i;

    if ((bank == 0U) || (slot_count <= 0)) {
        return;
    }

    slots = banks[bank - 1U].slots;
    for (i = 0; i < slot_count; i++) {
        if (slots[i].snd == snd) {
            slots[i].snd = NULL;
            return;
        }
    }
}

void core_helper_13(s32 active_idx) {
    /* TODO: game_api.h omits voice_handle arg on amSndStop. */
    u16 count = (u16)gEngineDataVar_35;

    if (count != 0U) {
        OpaquePtr active_raw = gEngineStateVar_39;
        JfgSoundInstance **active_sounds = active_raw;
        JfgSoundInstance *snd = active_sounds[active_idx];
        OpaquePtr history_raw = jfgS32ToOpaque(gEngineStateVar_42);
        JfgSoundInstance **history = history_raw;

        if (snd->voice_handle != 0) {
            amSndStop();
        }
        if (snd->external_handle_ptr != NULL) {
            *snd->external_handle_ptr = 0;
        }
        if (snd->queue_bank != 0U) {
            core_helper_12(snd);
        }

        gEngineStateVar_41 = (u8)(gEngineStateVar_41 + 1U);
        history[gEngineStateVar_41] = active_sounds[active_idx];
        active_sounds[active_idx] = active_sounds[count - 1U];
        count = (u16)(count - 1U);
        gEngineDataVar_35 = count;
        active_sounds[count] = NULL;
    }
}

f32 _depth2Cents(s32 depth) {
    f32 base = gEngineDataVar_578;
    f32 result = 1.0f;
    u32 exp = (u32)depth & 0xFFU;

    while (exp != 0U) {
        if ((exp & 1U) != 0U) {
            result *= base;
        }
        base *= base;
        exp = (exp >> 1) & 0xFFU;
    }

    return result;
}
