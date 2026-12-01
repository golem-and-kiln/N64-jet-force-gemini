/* Music/ambient sequence control, ditty playback, and direct sound-effect triggering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b19.h"

s16 amTuneGetTempoBPM(void) {
    return gEngineStateVar_6;
}

void amAmbientPlay(u8 seq_id) {
    if (amDittyPlaying() == 0U) {
        gEngineStateVar_4 = seq_id;
        core_helper_1(seq_id, audAmbientSeqPlayerWord());
        gEngineDataVar_10 = 1;
    }
}

void amAmbientSetTempoBPM(s32 bpm) {
    n_alCSPSetTempo(
        audAmbientSeqPlayerOpaque(),
        (s32)((1.0f / (f32)bpm) * gEngineDataVar_574),
        bpm
    );
}

void amTuneStop(void) {
    if (gEngineDataVar_5 == 0) {
        core_helper_3(audTuneSeqPlayerWord());
    }
}

void amAmbientStop(void) {
    if (amDittyPlaying() == 0U) {
        gEngineStateVar_4 = 0U;
        core_helper_3(audAmbientSeqPlayerWord());
    }
}

u8 amTuneGetSeqNo(void) {
    const JfgAudSeqPlayer *tune_player = audTuneSeqPlayer();

    if ((gEngineStateVar_3 != 0U) && (tune_player->state == JFG_AL_STATE_PLAYING)) {
        return gEngineStateVar_3;
    }
    return 0U;
}

u8 amAmbientGetSeqNo(void) {
    return gEngineStateVar_4;
}

void amTuneSetVolume(s32 volume) {
    s32 clamped_vol = volume & 0xFF;

    if (clamped_vol >= 0x80) {
        clamped_vol = JFG_AUDIO_MAX_VOLUME;
    }
    gEngineDataVar_1 = (u8)clamped_vol;
    n_alCSPSetVol(
        audTuneSeqPlayerOpaque(),
        (s16)((u32)clamped_vol * gEngineDataVar_11),
        (s8)clamped_vol
    );
    gEngineDataVar_18 = 1;
}

void amTuneSetGlobalVolume(u32 volume) {
    u32 clamped_vol = (volume < 0x101U) ? volume : JFG_AUDIO_MAX_GLOBAL_VOL;

    gEngineDataVar_11 = clamped_vol;
    n_alCSPSetVol(
        audTuneSeqPlayerOpaque(),
        (s16)((u32)gEngineDataVar_1 * clamped_vol),
        (s8)clamped_vol
    );
}

u8 amTuneGetVolume(void) {
    return gEngineDataVar_1;
}

void amAmbientSetVolume(u8 volume) {
    gEngineDataVar_2 = volume;
    n_alCSPSetVol(
        audAmbientSeqPlayerOpaque(),
        (s16)(gsSndpGetGlobalVolume() * (u32)gEngineDataVar_2),
        0
    );
}

void amAmbientSetPan(s32 pan) {
    s32 ch;

    for (ch = 0; ch < JFG_AUDIO_MAX_CHANNELS; ch++) {
        n_alCSPSetChlPan(audAmbientSeqPlayerOpaque(), ch & 0xFF, pan & 0xFF);
    }
}

void amDittyPlay(s32 seq_id) {
    u8 id = (u8)(seq_id & 0xFF);
    const s32 *seq_lengths = seqLen;

    if ((u32)seq_lengths[id] < JFG_AUDIO_DITTY_MAX_SEQ_LEN) {
        gEngineDataVar_4 = 1U;
        gEngineStateVar_4 = id;
        core_helper_1(id, audAmbientSeqPlayerWord());
    }
}

u8 amDittyPlaying(void) {
    const JfgAudSeqPlayer *ambient_player = audAmbientSeqPlayer();

    if ((gEngineStateVar_4 != 0U) &&
        (gEngineDataVar_4 != 0U) &&
        (ambient_player->state == JFG_AL_STATE_PLAYING)) {
        return gEngineStateVar_4;
    }
    gEngineDataVar_4 = 0U;
    return 0U;
}

void amSndStop(void) {
    gsSndpStop(NULL);
}

void amSndPlay(s32 sfx_id, s32 *out_handle) {
    s32 id = sfx_id & 0xFFFF;
    const JfgAudSfxIndexEntry *entries = audSfxIndex();
    const JfgAudSfxIndexEntry *entry;
    u16 sound_num;
    f32 pitch;

    if (maxSound < id) {
        if (out_handle != NULL) {
            *out_handle = 0;
        }
        return;
    }

    entry = &entries[id];
    sound_num = entry->sound_num;
    if (sound_num == 0U) {
        if (out_handle != NULL) {
            *out_handle = 0;
        }
        return;
    }

    pitch = (f32)entry->pitch_cents / 100.0f;
    audSndpPlay(
        audSfxBankOpaque(),
        (s16)sound_num,
        (u16)(scalevol((s32)entry->volume << 8) & 0xFFFF),
        (u8)JFG_AUDIO_PAN_CENTER,
        pitch,
        0U,
        out_handle
    );
}

void amSndPlayDirect(s32 sfx_num, u8 volume, u8 pan, f32 pitch, u8 fx_mix, s32 *out_handle) {
    s32 id = sfx_num & 0xFFFF;

    if ((id <= 0) || ((s32)amGetSfxCount() < id)) {
        if (out_handle != NULL) {
            *out_handle = 0;
        }
        return;
    }

    audSndpPlay(
        audSfxBankOpaque(),
        (s16)id,
        (u16)(scalevol((s32)volume << 8) & 0xFFFF),
        pan,
        pitch,
        fx_mix,
        out_handle
    );
}

void amSndSetVol(s32 sfx_id, s32 voice_handle, s32 volume) {
    const JfgAudSfxIndexEntry *entries = audSfxIndex();
    u32 clamped_vol = (u32)volume & 0xFFU;
    s32 scaled_vol = (s32)((f32)entries[sfx_id & 0xFFFF].volume * ((f32)clamped_vol / 127.0f));

    if (voice_handle != 0) {
        gsSndpSetParam(voice_handle, JFG_SNDP_PARAM_VOL, scalevol(scaled_vol << 8));
    }
}
