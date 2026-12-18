/* Audio mute modes, sequence playback, volume fades, MIDI sync, and channel/tempo control. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b19.h"

void amSetMuteMode(s32 mute_mode) {
    switch (mute_mode) {
        case JFG_AUDIO_MUTE_SFX_AND_AMBIENT:
            gsSndpSetMasterVolume(JFG_SNDP_MASTER_SFX_BUS, 0U);
            gsSndpSetMasterVolume(JFG_SNDP_MASTER_MUSIC_BUS, JFG_SNDP_MASTER_MAX_VOL);
            n_alCSPSetVol(audAmbientSeqPlayerOpaque(), 0, 0);
            break;
        case JFG_AUDIO_MUTE_SFX:
            gsSndpSetMasterVolume(JFG_SNDP_MASTER_SFX_BUS, 0U);
            break;
        default:
            gsSndpSetMasterVolume(JFG_SNDP_MASTER_SFX_BUS, JFG_SNDP_MASTER_MAX_VOL);
            gsSndpSetMasterVolume(JFG_SNDP_MASTER_MUSIC_BUS, JFG_SNDP_MASTER_MAX_VOL);
            n_alCSPSetVol(
                audAmbientSeqPlayerOpaque(),
                (s16)(gsSndpGetGlobalVolume() * (u32)gEngineDataVar_2),
                0
            );
            break;
    }
    gEngineDataVar_15 = (s8)mute_mode;
}

void amTunePlay(u8 seq_id) {
    const s32 *seq_lengths = seqLen;

    if ((gEngineDataVar_5 == 0) && ((u32)seq_lengths[seq_id] < JFG_AUDIO_TUNE_MAX_SEQ_LEN)) {
        if (gEngineDataVar_3 != 0U) {
            amTuneStop();
            core_helper_1(seq_id, audTuneSeqPlayerWord());
        }
        gEngineStateVar_5 = n_alCSPGetTempo(audTuneSeqPlayerOpaque());
        gEngineDataVar_6 = osGetCount();
        gEngineStateVar_13 = -1;
    }
}

void amTuneVoiceLimit(s32 voice_limit) {
    if (gEngineDataVar_17 == 0U) {
        n_alCSPVoiceLimit(audTuneSeqPlayerOpaque(), voice_limit & 0xFF);
    }
}

void amTuneSetFade(f32 fade_seconds, s32 target_volume) {
    s32 clamped_vol = target_volume & 0xFF;
    f32 frame_rate;

    if (clamped_vol >= 0x80) {
        clamped_vol = JFG_AUDIO_MAX_VOLUME;
    }
    gEngineStateVar_7 = clamped_vol;

    frame_rate = (gOsTvType == JFG_TV_TYPE_PAL) ? JFG_AUDIO_PAL_FPS : JFG_AUDIO_NTSC_FPS;
    gEngineDataVar_7 = (s32)(fade_seconds * frame_rate);
    if (gEngineDataVar_7 > 0) {
        gEngineStateVar_8 = (((s32)gEngineDataVar_1 - clamped_vol) * 0x10000) / gEngineDataVar_7;
        return;
    }
    amTuneSetVolume(clamped_vol);
}

void amTuneSetFadeScaled(s32 target_volume) {
    /* TODO: game_api.h types (s32); binary ABI accepts (f32 fade_seconds, s32 target_volume) in $f12/$a1. */
    s32 clamped_vol = target_volume & 0xFF;
    const JfgAudSeqIndexEntry *entries = audSeqIndex();
    s32 scaled_vol;

    if (clamped_vol >= 0x80) {
        clamped_vol = JFG_AUDIO_MAX_VOLUME;
    }
    scaled_vol = ((s32)entries[gEngineStateVar_3].volume * clamped_vol) / JFG_AUDIO_MAX_VOLUME;
    amTuneSetFade(0.0f, scaled_vol & 0xFF);
}

void amTuneResetFade(void) {
    gEngineDataVar_7 = 0;
}

void amAmbientSetFade(f32 fade_seconds, s32 target_volume) {
    s32 clamped_vol = target_volume & 0xFF;
    f32 frame_rate;

    if (clamped_vol >= 0x80) {
        clamped_vol = JFG_AUDIO_MAX_VOLUME;
    }
    gEngineStateVar_9 = clamped_vol;

    frame_rate = (gOsTvType == JFG_TV_TYPE_PAL) ? JFG_AUDIO_PAL_FPS : JFG_AUDIO_NTSC_FPS;
    gEngineDataVar_8 = (s32)(fade_seconds * frame_rate);
    if (gEngineDataVar_8 > 0) {
        gEngineStateVar_10 = (((s32)gEngineDataVar_1 - clamped_vol) * 0x10000) / gEngineDataVar_8;
        return;
    }
    amTuneSetVolume(clamped_vol);
}

void amAmbientResetFade(void) {
    gEngineDataVar_8 = 0;
}

void amAudioTick(s32 delta_frames) {
    s32 elapsed = delta_frames & 0xFF;
    s32 sync_msg = 0;
    const JfgAudSeqPlayer *tune_player;

    if (osRecvMesg(&animCtrlQueue, &sync_msg, 0) == 0) {
        gEngineStateVar_14 = 1;
    }

    if ((gEngineDataVar_7 > 0) || (gEngineDataVar_16 != -1)) {
        s32 remaining = gEngineDataVar_7 - elapsed;
        s32 faded_vol;

        if (remaining < 0) {
            remaining = 0;
        }
        gEngineDataVar_7 = remaining;
        faded_vol = ((s32)((u32)gEngineStateVar_8 * (u32)remaining) >> 16) + gEngineStateVar_7;
        amTuneSetVolume(faded_vol & 0xFF);
    }

    if (gEngineDataVar_8 > 0) {
        s32 remaining = gEngineDataVar_8 - elapsed;
        s32 faded_vol;

        if (remaining < 0) {
            remaining = 0;
        }
        gEngineDataVar_8 = remaining;
        faded_vol = ((s32)((u32)gEngineStateVar_10 * (u32)remaining) >> 16) + gEngineStateVar_9;
        amAmbientSetVolume((u8)(faded_vol & 0xFF));
    }

    if (gEngineDataVar_12 > 0) {
        JfgAudDelayedSnd *queue = audDelayedSndQueue();
        s32 count = gEngineDataVar_12;
        s32 idx = 0;

        while (idx < count) {
            queue[idx].delay_frames = (s16)((s32)queue[idx].delay_frames - elapsed);
            if (queue[idx].delay_frames <= 0) {
                amSndPlay((s32)queue[idx].sfx_id, audHandleAddrToPtr(queue[idx].handle_addr));
                count = gEngineDataVar_12 - 1;
                gEngineDataVar_12 = count;
                if (idx < count) {
                    queue[idx] = queue[idx + 1];
                }
            } else {
                idx += 1;
            }
        }
    }

    core_helper_2(
        audTuneSeqPlayerWord(),
        audS32Addr(&gEngineStateVar_1),
        &gEngineDataVar_13,
        audS32PtrAddr(tuneCSeqp)
    );
    core_helper_2(
        audAmbientSeqPlayerWord(),
        audS32Addr(&gEngineStateVar_2),
        &gEngineDataVar_14,
        audS32Addr(&gEngineStateVar_12)
    );

    tune_player = audTuneSeqPlayer();
    if ((gEngineStateVar_6 == -1) && (tune_player->target != 0U)) {
        gEngineStateVar_6 = (s16)(JFG_AUDIO_US_PER_MINUTE / n_alCSPGetTempo(audTuneSeqPlayerOpaque()));
    }

    gEngineDataVar_18 = 0;
    gEngineDataVar_19 = 0;
}

void amWaitForMidiSync(void) {
    s32 sync_msg = 0;

    if (gEngineStateVar_14 != 0) {
        gEngineStateVar_14 = 0;
        return;
    }

    while (osRecvMesg(&animCtrlQueue, &sync_msg, 0) != 0) {
        mainPreNMI();
    }
}

void amResetMidiSync(void) {
    gEngineStateVar_14 = 0;
}

void amTuneSetChlMask(s32 chl_mask) {
    u32 mask = (u32)chl_mask & 0xFFFFU;
    JfgAudSeqPlayer *tune_player;
    s32 ch;

    if (gEngineDataVar_13 != 0U) {
        gEngineStateVar_13 = (s32)mask;
        return;
    }

    tune_player = audTuneSeqPlayer();
    tune_player->chan_mask = (u16)mask;
    for (ch = 0; ch < JFG_AUDIO_MAX_CHANNELS; ch++) {
        if ((mask & (1U << ch)) != 0U) {
            amTuneUnmuteChl(ch & 0xFF);
        } else {
            amTuneMuteChl(ch & 0xFF);
        }
    }
}

void amTuneMuteChl(s32 channel) {
    (void)channel;
}

void amTuneUnmuteChl(s32 channel) {
    (void)channel;
}

void amTuneSetChlVolume(s32 channel, s32 volume) {
    s32 ch = channel & 0xFF;

    if (ch < JFG_AUDIO_MAX_CHANNELS) {
        n_alCSPSetChlVol(audTuneSeqPlayerOpaque(), ch & 0xFF, volume & 0xFF, ch);
    }
}

void amTuneResetChls(void) {
    s32 ch;

    if (gEngineDataVar_5 == 0) {
        for (ch = 0; ch < JFG_AUDIO_MAX_CHANNELS; ch++) {
            amTuneUnmuteChl(ch & 0xFF);
            amTuneSetChlVolume(ch & 0xFF, JFG_AUDIO_MAX_VOLUME);
        }
    }
}

void amTuneScaleTempo(f32 scale) {
    amTuneSetTempoBPM((s32)((f32)(amTuneGetTempoBPM() & 0xFF) * scale));
}

void amTuneSetTempoBPM(s32 bpm) {
    if (bpm != 0) {
        n_alCSPSetTempo(
            audTuneSeqPlayerOpaque(),
            (s32)((1.0f / (f32)bpm) * gEngineDataVar_573),
            bpm
        );
        gEngineStateVar_6 = (s16)bpm;
    }
}
