/* Sound-effect parameter control, audio manager initialization, and 3D positional audio map. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b19.h"

void amSndSetPan(s32 voice_handle, s32 pan) {
    if (voice_handle != 0) {
        gsSndpSetParam(voice_handle, JFG_SNDP_PARAM_PAN, pan);
    }
}

void amSndSetPitchDirect(s32 voice_handle, s32 pitch_bits) {
    if (voice_handle != 0) {
        gsSndpSetParam(voice_handle, JFG_SNDP_PARAM_PITCH, pitch_bits);
    }
}

u16 amGetSfxCount(void) {
    const JfgAudAlInstrument *inst = audSfxInstrument();

    return (u16)inst->sound_count;
}

void amGetSfxSettings(s32 *out_sfx_index, s32 *out_index_size, s32 *out_max_sound) {
    if (out_sfx_index != NULL) {
        *out_sfx_index = audAddressSigned(sfxIndex);
    }
    if (out_index_size != NULL) {
        *out_index_size = sfxIndexSize;
    }
    if (out_max_sound != NULL) {
        *out_max_sound = maxSound;
    }
}

s32 amSoundIsLooped(s32 sfx_num) {
    s32 id = sfx_num & 0xFFFF;
    const JfgAudAlInstrument *inst;
    const JfgAudAlSound *snd;
    const JfgAudAlWaveTable *wavetable;

    if (id <= 0) {
        return 0;
    }

    inst = audSfxInstrument();
    if ((s32)inst->sound_count < id) {
        return 0;
    }

    snd = audAlSoundAt(inst, id);
    wavetable = audAlWaveTable(snd);
    return (wavetable->loop_count == -1) ? 1 : 0;
}

void amTuneSetReverbOnOff(s32 enabled) {
    (void)enabled;
}

void amCreateAudioMgr(OpaquePtr config_raw, s32 thread_pri, s32 sched_word) {
    JfgAudSynConfig *config = config_raw;
    JfgAudFxParams fx_params_buf;
    JfgAudMgrRuntime *mgr = audMgrRuntime();
    JfgAudDmaNode *dma_nodes = audDmaNodePool();
    s32 *heap_ptr;
    f32 raw_samples;
    s32 samples;
    s32 aligned_samples;
    s32 *cmd_buf;
    u32 cmd_buf_addr;
    s32 *sample_buf;
    u32 sample_cursor;
    s32 *dma_buf;
    u32 dma_cursor;
    s32 i;

    gEngineStateVar_15 = sched_word;
    gEngineStateVar_16 = (s32)config->heap_addr;
    config->output_rate = osAiSetFrequency(JFG_AUDIO_SAMPLE_RATE);
    config->dma_proc_addr = audAddressWord(&core_helper_8);

    for (i = 0; i < config->max_fx_busses; i++) {
        if (config->fx_types[i] == JFG_AUDIO_SYNTH_FX_TYPE_CUSTOM) {
            memcpy(&fx_params_buf, &gEngineDataVar_33, JFG_AUDIO_FX_PARAMS_BYTES);
            config->fx_params_addrs[i] = audAddressWord(&fx_params_buf);
        }
    }

    n_alInit(&gEngineStateVar_22, config_raw);

    raw_samples = ((f32)config->output_rate * 2.0f) / (f32)viFramesPerSecond;
    samples = (s32)raw_samples;
    if ((f32)samples < raw_samples) {
        samples += 1;
    }
    aligned_samples = ((samples / JFG_AUDIO_FRAME_ALIGN) * JFG_AUDIO_FRAME_ALIGN) + JFG_AUDIO_FRAME_ALIGN;
    gEngineStateVar_31 = aligned_samples;
    gEngineStateVar_32 = aligned_samples - JFG_AUDIO_FRAME_ALIGN;
    gEngineStateVar_33 = JFG_AUDIO_SAMPLE_BUF_WORDS;

    heap_ptr = audHeapWordPtr(config->heap_addr);
    cmd_buf = alHeapDBAlloc(0, 0, heap_ptr, 1, JFG_AUDIO_CMD_BUF_ALLOC_SIZE);
    cmd_buf_addr = audAddressWord(cmd_buf);
    mgr->cmd_lists[0] = cmd_buf_addr;
    mgr->cmd_lists[1] = cmd_buf_addr + (u32)JFG_AUDIO_CMD_BUF_HALF_SIZE;
    mgr->orig_cmd_lists[0] = cmd_buf_addr;
    mgr->orig_cmd_lists[1] = cmd_buf_addr + (u32)JFG_AUDIO_CMD_BUF_HALF_SIZE;

    sample_buf = alHeapDBAlloc(0, 0, heap_ptr, 1, gEngineStateVar_33 * 12);
    sample_cursor = audAddressWord(sample_buf);
    for (i = 0; i < 3; i++) {
        mgr->sample_counts[i] = 0;
        mgr->sample_bufs[i] = sample_cursor;
        mgr->orig_sample_bufs[i] = sample_cursor;
        sample_cursor += (u32)(gEngineStateVar_33 * 4);
    }

    dma_buf = alHeapDBAlloc(0, 0, heap_ptr, 1, JFG_AUDIO_DMA_POOL_BYTES);
    dma_cursor = audAddressWord(dma_buf);
    dma_nodes[0].next = 0U;
    dma_nodes[0].prev = 0U;
    for (i = 0; i < (JFG_AUDIO_DMA_NODE_COUNT - 1); i++) {
        alLink(audDmaNodeToS32Ptr(&dma_nodes[i + 1]), &dma_nodes[i]);
        dma_nodes[i].ram_buf = dma_cursor;
        dma_cursor += JFG_AUDIO_DMA_BUF_SIZE;
    }
    dma_nodes[JFG_AUDIO_DMA_NODE_COUNT - 1].ram_buf = dma_cursor;

    osCreateMesgQueue(&gEngineStateVar_25, &gEngineStateVar_27, 8);
    osCreateMesgQueue(&gEngineStateVar_24, &gEngineStateVar_26, 8);
    osCreateMesgQueue(&gEngineStateVar_35, &gEngineStateVar_36, JFG_AUDIO_DMA_NODE_COUNT);
    osCreateThread(&gEngineStateVar_19, -4, &core_helper_4, 0, &gEngineStateVar_18, thread_pri);
}

void amGo(void) {
    osStartThread(&gEngineStateVar_19);
}

void amStop(void) {
    osStopThread(&gEngineStateVar_19);
}

s32 amAudioMgrGetNextFrameCount(void) {
    return gEngineDataVar_31;
}

void amAudioMgrSetScheduleMode(s32 mode) {
    gEngineDataVar_27 = mode;
    if (mode == 1) {
        gEngineDataVar_29 = 0;
    }
}

s32 amAudioMgrHaveRunALargeFrame(void) {
    return gEngineDataVar_30;
}

s32 amAudioMgrHaveFreedLargeBuffers(void) {
    return (gEngineDataVar_20 == NULL) ? 1 : 0;
}

void amInitAudioMap(void) {
    JfgAudPoint *points;
    s32 i;

    amGetSfxSettings(&gEngineStateVar_38, NULL, NULL);
    gEngineStateVar_40 = audAddressSigned(mmAlloc(JFG_AUDIO_POINT_POOL_BYTES, -1));
    gEngineStateVar_42 = audAddressSigned(mmAlloc(JFG_AUDIO_POINT_LIST_BYTES, -1));
    audSetPointActiveList(mmAlloc(JFG_AUDIO_POINT_LIST_BYTES, -1));
    gEngineDataVar_35 = 0U;

    points = audPointPool();
    for (i = 0; i < JFG_AUDIO_POINT_COUNT; i++) {
        points[i].voice_handle = 0;
    }

    amResetAudioMap();
}

void amAmbientPause(void) {
    amAmbientStop();
    gEngineStateVar_43 = 1;
}

void amAmbientRestart(void) {
    gEngineStateVar_43 = 0;
}

void amResetAudioMap(void) {
    JfgAudPoint *points = audPointPool();
    u32 *free_list = audPointFreeList();
    s32 active_count;
    s32 i;

    gEngineStateVar_41 = 0U;
    for (i = 0; i < JFG_AUDIO_POINT_COUNT; i++) {
        free_list[i] = audAddressWord(&points[i]);
        gEngineStateVar_41 = (u8)(i + 1);
    }
    gEngineStateVar_41 = (u8)(JFG_AUDIO_POINT_COUNT - 1);

    active_count = (s32)gEngineDataVar_35;
    for (i = 0; i < active_count; i++) {
        JfgAudPoint *pt = audActivePointAt(i);
        s32 handle = pt->voice_handle;

        pt->in_range = 0U;
        if (handle != 0) {
            /* TODO: binary passes handle in $a0; game_api.h types amSndStop(void). */
            amSndStop();
        }
    }

    gEngineDataVar_35 = 0U;
    gEngineStateVar_43 = 0;
    gEngineStateVar_45 = 0;
    gEngineStateVar_46 = 0;
    gEngineStateVar_47 = 0;
    gEngineStateVar_48 = 0;
    gEngineStateVar_49 = 0;
    gEngineStateVar_50 = 0;
    gEngineStateVar_51 = 0;
    gEngineStateVar_52 = 0;
    gEngineStateVar_53 = 0;
    gEngineStateVar_54 = 0;
    gEngineStateVar_55 = 0;
    gEngineStateVar_56 = 0;

    if (runlinkIsModuleLoaded(JFG_RUNLINK_AUDIO_OVERLAY_ID) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
}

void amPlayAudioMap(s32 unused_a, s32 unused_b, s32 unused_c) {
    s32 num_cams = (s32)mainGetNumberOfCameras();
    OpaquePtr cam_list_raw;
    const JfgAudCamEntry *cams;
    u32 stereo_word = 0U;
    s32 count;
    s32 i;

    (void)unused_a;
    (void)unused_b;
    (void)unused_c;

    if (num_cams == 1) {
        camGetPlayerProjMtx(0, &gEngineStateVar_44);
    }

    cam_list_raw = camGetListPtr();
    cams = cam_list_raw;
    count = (s32)gEngineDataVar_35;

    for (i = 0; i < count; i++) {
        JfgAudPoint *pt = audActivePointAt(i);
        s32 best_vol = 0;

        if ((pt->flags & JFG_AUDIO_POINT_FLAG_ONESHOT) != 0U) {
            if (num_cams == 1) {
                f32 dx = pt->x - cams[0].x;
                f32 dy = pt->y - cams[0].y;
                f32 dz = pt->z - cams[0].z;
                s32 dist = (s32)sqrtf((dx * dx) + (dy * dy) + (dz * dz));

                if ((dist < pt->max_dist) && (pt->in_range == 0U)) {
                    f32 pitch = (f32)pt->pitch_cents / 100.0f;
                    u32 stereo = (u32)amCalcSfxStereo(pt->x, pt->y, audF32BitsToS32(pt->z));
                    u32 pan = stereo;
                    u32 fx_mix = 0U;

                    if ((stereo >> 24) != 0U) {
                        pan = stereo & 0xFFU;
                        fx_mix = JFG_AUDIO_FX_MIX_WET;
                    }
                    if (num_cams != 1) {
                        pan = JFG_AUDIO_PAN_CENTER;
                    }

                    if ((pt->voice_handle == 0) &&
                        ((pt->triggered == 0U) || ((pt->flags & JFG_AUDIO_POINT_FLAG_NO_RETRIG) == 0U))) {
                        amSndPlayDirect(
                            (s32)pt->sfx_id,
                            pt->max_volume,
                            (u8)(pan & 0xFFU),
                            pitch,
                            (u8)fx_mix,
                            &pt->voice_handle
                        );
                        pt->triggered = 1U;
                    } else if (pt->voice_handle != 0) {
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_VOL, scalevol((s32)pt->max_volume << 8));
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_PITCH, audF32BitsToS32(pitch));
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_PAN, (s32)pan);
                        amSndSetEcho(
                            pt->voice_handle,
                            audF32BitsToS32(pt->x),
                            audF32BitsToS32(pt->y),
                            audF32BitsToS32(pt->z)
                        );
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_FXMIX, (s32)fx_mix);
                    }
                    pt->in_range = 1U;
                } else if ((pt->max_dist < dist) && (pt->in_range != 0U)) {
                    pt->in_range = 0U;
                }
            }
            count = (s32)gEngineDataVar_35;
        } else {
            s32 cam_idx;

            for (cam_idx = 0; cam_idx < num_cams; cam_idx++) {
                f32 dx = pt->x - cams[cam_idx].x;
                f32 dy = pt->y - cams[cam_idx].y;
                f32 dz = pt->z - cams[cam_idx].z;
                s32 dist = (s32)sqrtf((dx * dx) + (dy * dy) + (dz * dz));

                if (dist < pt->max_dist) {
                    s32 cam_vol;

                    if (pt->falloff_mode == 0U) {
                        cam_vol = (s32)((1.0f - ((f32)dist / (f32)pt->max_dist)) * (f32)pt->max_volume);
                    } else {
                        f32 ratio = (f32)(pt->max_dist - dist) / (f32)pt->max_dist;
                        cam_vol = (s32)(ratio * ratio * (f32)pt->max_volume);
                    }

                    if (best_vol < cam_vol) {
                        best_vol = cam_vol;
                        stereo_word = (u32)amCalcSfxStereo(pt->x, pt->y, audF32BitsToS32(pt->z));
                    }
                }
            }

            if (best_vol < (s32)pt->min_volume) {
                f32 closest_dist = gEngineDataVar_575;

                for (cam_idx = 0; cam_idx < num_cams; cam_idx++) {
                    f32 dx = pt->x - cams[cam_idx].x;
                    f32 dy = pt->y - cams[cam_idx].y;
                    f32 dz = pt->z - cams[cam_idx].z;
                    s32 dist = (s32)sqrtf((dx * dx) + (dy * dy) + (dz * dz));

                    if ((f32)dist < closest_dist) {
                        stereo_word = (u32)amCalcSfxStereo(pt->x, pt->y, audF32BitsToS32(pt->z));
                        closest_dist = (f32)dist;
                    }
                }
                best_vol = (s32)pt->min_volume;
            }

            if (best_vol >= JFG_AUDIO_POINT_VOL_MIN) {
                f32 pitch = (f32)pt->pitch_cents / 100.0f;
                u32 fx_mix = 0U;

                if (num_cams != 1) {
                    stereo_word = JFG_AUDIO_PAN_CENTER;
                }
                if ((stereo_word >> 24) != 0U) {
                    stereo_word &= 0xFFU;
                    fx_mix = JFG_AUDIO_FX_MIX_WET;
                }

                if (pt->has_spatial_mod == 0U) {
                    if ((pt->voice_handle == 0) &&
                        ((pt->triggered == 0U) || ((pt->flags & JFG_AUDIO_POINT_FLAG_NO_RETRIG) == 0U))) {
                        amSndPlayDirect(
                            (s32)pt->sfx_id,
                            (u8)(best_vol & 0xFF),
                            (u8)(stereo_word & 0xFFU),
                            pitch,
                            (u8)fx_mix,
                            &pt->voice_handle
                        );
                        pt->triggered = 1U;
                    } else if (pt->voice_handle != 0) {
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_VOL, scalevol(best_vol << 8));
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_PITCH, audF32BitsToS32(pitch));
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_PAN, (s32)stereo_word);
                        gsSndpSetPriority(audS32ToOpaque(pt->voice_handle), (s32)pt->priority);
                        amSndSetEcho(
                            pt->voice_handle,
                            audF32BitsToS32(pt->x),
                            audF32BitsToS32(pt->y),
                            audF32BitsToS32(pt->z)
                        );
                        gsSndpSetParam(pt->voice_handle, JFG_SNDP_PARAM_FXMIX, (s32)fx_mix);
                    }
                } else {
                    core_helper_10(
                        pt,
                        best_vol,
                        audF32BitsToS32(pitch),
                        (s32)stereo_word,
                        (s32)fx_mix
                    );
                }
                count = (s32)gEngineDataVar_35;
            } else {
                if (pt->voice_handle != 0) {
                    /* TODO: binary passes pt->voice_handle in $a0; game_api.h types amSndStop(void). */
                    amSndStop();
                    if (pt->has_spatial_mod != 0U) {
                        core_helper_12(pt);
                    }
                } else {
                    pt->triggered = 1U;
                }
                count = (s32)gEngineDataVar_35;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        core_helper_11(i);
    }

    count = (s32)gEngineDataVar_35;
    for (i = 0; i < count; i++) {
        JfgAudPoint *pt = audActivePointAt(i);

        if (pt->has_spatial_mod != 0U) {
            pt->triggered = 1U;
        }
        if (((pt->flags & JFG_AUDIO_POINT_FLAG_NO_RETRIG) != 0U) &&
            (pt->triggered != 0U) &&
            (pt->voice_handle == 0)) {
            core_helper_13(i);
        }
        count = (s32)gEngineDataVar_35;
    }

    if (runlinkIsModuleLoaded(JFG_RUNLINK_AUDIO_OVERLAY_ID) != 0) {
        TrapDanglingJump(cam_list_raw, audS32ToHandlePtr(num_cams), 0.0f);
    }
}
