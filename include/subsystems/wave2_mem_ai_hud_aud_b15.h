#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B15_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B15_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed structures, constants, and ABI adapters for audio/ambient_audio.c
 * and audio/ambient_audio_5.c (batch wave2_mem_ai_hud_aud_b15).
 */

/* --- 3D Audio Point & Oscillator Constants --- */
#define JFG_AUDIO_MAX_POINTS           0x28U
#define JFG_AUDIO_DIRECT_RANGE         0x3A98U
#define JFG_AUDIO_DIRECT_MIN_VOL       0x64U
#define JFG_AUDIO_DIRECT_FALLOFF_FLAG  0x3FU

#define JFG_STEREO_CENTER_PAN          0x40
#define JFG_STEREO_OCTANT              0x2000
#define JFG_STEREO_REAR_EDGE           0x6000
#define JFG_STEREO_REAR_FLAG           0xFF000000U
#define JFG_STEREO_PAN_SCALE           0x3F
#define JFG_STEREO_REAR_OFFSET         0x17A000

#define JFG_OSC_POOL_COUNT             16U
#define JFG_OSC_FRAME_US               0x3E80
#define JFG_OSC_MAX_VAL                0x7F
#define JFG_OSC_MAX_VAL_F              127.0f
#define JFG_OSC_PERIOD_BASE            0x100
#define JFG_OSC_SIN_PERIOD_BASE        0x103

typedef enum JfgOscType {
    JFG_OSC_TREMOLO_SIN      = 0x01,
    JFG_OSC_TREMOLO_SQR      = 0x02,
    JFG_OSC_TREMOLO_SAW_DOWN = 0x03,
    JFG_OSC_TREMOLO_SAW_UP   = 0x04,
    JFG_OSC_VIBRATO_SIN      = 0x80,
    JFG_OSC_VIBRATO_SQR      = 0x81,
    JFG_OSC_VIBRATO_SAW_DOWN = 0x82,
    JFG_OSC_VIBRATO_SAW_UP   = 0x83
} JfgOscType;

/* --- Sound Player & Compact Sequence Player Constants --- */
#define JFG_SNDP_GLOBAL_VOL_MAX        0x100U
#define JFG_SNDP_EVT_FADE_STOP         0x0400U
#define JFG_SNDP_EVT_RELEASE           0x0800U
#define JFG_SNDP_FLAG_CHAIN            0x10U
#define JFG_SNDP_BANK_MASK             0x3FU
#define JFG_SNDP_STOP_ALL_MASK         0x01U
#define JFG_SNDP_STOP_LOOPED_MASK      0x03U
#define JFG_SNDP_STOP_RETRIGGER_MASK   0x11U

#define JFG_SEQ_STATE_STOPPED          0
#define JFG_SEQ_STATE_PLAYING          1
#define JFG_SEQ_STATE_STOPPING         2
#define JFG_SEQ_KILL_TIME_US           0xC350
#define JFG_SEQ_STOP_END_DELTA         0x7FFFFFFF
#define JFG_SEQ_LPF_BASE_HZ            440.0f
#define JFG_SEQ_LPF_CUTOFF_BIAS        0x40
#define JFG_SEQ_VOICE_RELEASING        3

typedef enum JfgSeqEventType {
    JFG_SEQ_EVT_REF_SEQ    = 0,
    JFG_SEQ_EVT_MIDI       = 1,
    JFG_SEQ_EVT_SP_MIDI    = 2,
    JFG_SEQ_EVT_SYSEX      = 3,
    JFG_SEQ_EVT_END        = 4,
    JFG_SEQ_EVT_VOICE_OFF  = 5,
    JFG_SEQ_EVT_VOICE_VOL  = 6,
    JFG_SEQ_EVT_META       = 7,
    JFG_SEQ_EVT_FRAME      = 9,
    JFG_SEQ_EVT_VOL        = 10,
    JFG_SEQ_EVT_CHAN_PRI   = 12,
    JFG_SEQ_EVT_SET_SEQ    = 13,
    JFG_SEQ_EVT_SET_BANK   = 14,
    JFG_SEQ_EVT_PLAY       = 15,
    JFG_SEQ_EVT_STOP       = 16,
    JFG_SEQ_EVT_STOP_NOW   = 17,
    JFG_SEQ_EVT_CTRL_18    = 18,
    JFG_SEQ_EVT_CTRL_19    = 19,
    JFG_SEQ_EVT_CTRL_20    = 20,
    JFG_SEQ_EVT_MIDI_QUEUE = 21,
    JFG_SEQ_EVT_OSC_VOL    = 22,
    JFG_SEQ_EVT_OSC_PITCH  = 23,
    JFG_SEQ_EVT_FXMIX      = 24,
    JFG_SEQ_EVT_FXPARAM    = 25
} JfgSeqEventType;

/* --- 3D SFX Definition Entry (10 bytes at gEngineStateVar_38) --- */
typedef struct JfgSfxDef {
    u16 sound_id;
    u8 max_vol;
    u8 min_vol;
    u8 pitch;
    u8 owner_param;
    u16 range;
    u8 falloff_type;
    u8 reserved_09;
} JfgSfxDef;

STATIC_ASSERT(sizeof(JfgSfxDef) == 0x0A, "JfgSfxDef must be 10 bytes");
STATIC_ASSERT(offsetof(JfgSfxDef, sound_id) == 0x00, "JfgSfxDef.sound_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSfxDef, max_vol) == 0x02, "JfgSfxDef.max_vol offset mismatch");
STATIC_ASSERT(offsetof(JfgSfxDef, min_vol) == 0x03, "JfgSfxDef.min_vol offset mismatch");
STATIC_ASSERT(offsetof(JfgSfxDef, pitch) == 0x04, "JfgSfxDef.pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgSfxDef, owner_param) == 0x05, "JfgSfxDef.owner_param offset mismatch");
STATIC_ASSERT(offsetof(JfgSfxDef, range) == 0x06, "JfgSfxDef.range offset mismatch");
STATIC_ASSERT(offsetof(JfgSfxDef, falloff_type) == 0x08, "JfgSfxDef.falloff_type offset mismatch");

/* --- 3D Audio Point Instance (0x24 bytes on 32-bit N64) --- */
typedef struct JfgAudioPoint {
    Vec3f pos;
    s16 sfx_id;
    u8 vol;
    u8 pitch;
    u8 min_vol;
    u8 flags;
    s8 active_flag;
    u8 reserved_13;
    s32 range;
    s32 snd_handle;
    BytePtr *handle_out;
    u8 falloff_type;
    u8 unused_flag_21;
    s8 triggered;
    s8 owner_param;
} JfgAudioPoint;

STATIC_ASSERT(offsetof(JfgAudioPoint, pos) == 0x00, "JfgAudioPoint.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, sfx_id) == 0x0C, "JfgAudioPoint.sfx_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, vol) == 0x0E, "JfgAudioPoint.vol offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, pitch) == 0x0F, "JfgAudioPoint.pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, min_vol) == 0x10, "JfgAudioPoint.min_vol offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, flags) == 0x11, "JfgAudioPoint.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, range) == 0x14, "JfgAudioPoint.range offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioPoint, snd_handle) == 0x18, "JfgAudioPoint.snd_handle offset mismatch");

/* --- Tremolo / Vibrato Oscillator State (0x14 bytes on 32-bit N64) --- */
typedef struct JfgOscTremoloData {
    u8 amp;
    u8 center;
    u8 alt;
    u8 reserved_03;
} JfgOscTremoloData;

typedef struct JfgOscVibratoSinData {
    f32 depth_cents;
} JfgOscVibratoSinData;

typedef struct JfgOscVibratoSqrData {
    f32 low_ratio;
    f32 high_ratio;
} JfgOscVibratoSqrData;

typedef struct JfgOscVibratoSawData {
    s32 start_cents;
    s32 span_cents;
} JfgOscVibratoSawData;

typedef union JfgOscPayload {
    JfgOscTremoloData trem;
    JfgOscVibratoSinData vib_sin;
    JfgOscVibratoSqrData vib_sqr;
    JfgOscVibratoSawData vib_saw;
} JfgOscPayload;

typedef struct JfgOscState {
    struct JfgOscState *next;
    u8 type;
    u8 state;
    u16 period;
    u16 phase;
    u16 reserved_0A;
    JfgOscPayload data;
} JfgOscState;

STATIC_ASSERT(offsetof(JfgOscTremoloData, amp) == 0x00, "JfgOscTremoloData.amp offset mismatch");
STATIC_ASSERT(offsetof(JfgOscTremoloData, center) == 0x01, "JfgOscTremoloData.center offset mismatch");
STATIC_ASSERT(offsetof(JfgOscTremoloData, alt) == 0x02, "JfgOscTremoloData.alt offset mismatch");

/* --- Sound Player Structures (ambient_audio_5.c gsSndp*) --- */
typedef struct JfgAudKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
} JfgAudKeyMap;

STATIC_ASSERT(sizeof(JfgAudKeyMap) == 0x06, "JfgAudKeyMap must be 6 bytes");

typedef struct JfgAudSound {
    OpaquePtr envelope;
    JfgAudKeyMap *keymap;
    OpaquePtr wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} JfgAudSound;

typedef struct JfgAudSoundState {
    struct JfgAudSoundState *next;
    struct JfgAudSoundState *prev;
    JfgAudSound *sound;
    s32 voice_words[7];
    f32 base_pitch;
    f32 pitch;
    BytePtr *handle;
    s32 retries;
    s16 vol;
    s16 env_vol;
    s32 end_time;
    u8 priority;
    u8 pan;
    u8 fx_mix;
    u8 flags;
    u8 play_state;
} JfgAudSoundState;

typedef struct JfgAudEventQueue {
    OpaquePtr free_list_next;
    OpaquePtr free_list_prev;
    OpaquePtr alloc_list_next;
    OpaquePtr alloc_list_prev;
    s16 event_count;
    s16 max_events;
} JfgAudEventQueue;

typedef struct JfgAudSndEvent {
    u16 type;
    u16 reserved_02;
    JfgAudSoundState *state;
    s32 data;
    OpaquePtr bank;
} JfgAudSndEvent;

typedef struct JfgAudSndPlayer {
    u8 reserved_00[0x14];
    JfgAudEventQueue evtq;
    u8 reserved_28[0x04];
    JfgAudSndEvent cur_event;
    u8 reserved_3C[0x04];
    JfgAudSoundState *last_state;
    u8 reserved_44[0x04];
    s32 max_voices;
    s32 frame_time;
    s32 next_delta;
    s32 cur_time;
    s32 voice_limit;
} JfgAudSndPlayer;

/* --- Compact Sequence Player Structures (audio_helper_3..6) --- */
struct JfgSeqVoiceState;

typedef struct JfgSeqVoiceHandle {
    s32 words[4];
    struct JfgSeqVoiceState *vstate;
    s32 words_tail[2];
} JfgSeqVoiceHandle;

typedef struct JfgSeqVoiceState {
    struct JfgSeqVoiceState *next;
    JfgSeqVoiceHandle voice;
    JfgAudSound *sound;
    s32 env_end_time;
    f32 pitch;
    f32 vibrato;
    u8 env_gain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 env_phase;
    u8 sustain_state;
    u8 tremolo;
    u8 osc_flags;
} JfgSeqVoiceState;

typedef struct JfgSeqChanState {
    OpaquePtr instrument;
    u8 reserved_04[0x04];
    u8 priority;
    u8 vol;
    u8 reserved_0A;
    u8 fx_mix;
    u8 sustain;
    u8 reserved_0D[0x04];
    u8 lpf_gain;
    s8 lpf_cutoff_offset;
    u8 distort;
    f32 pitch_bend;
    u8 reserved_18[0x1C];
} JfgSeqChanState;

STATIC_ASSERT(offsetof(JfgSeqChanState, lpf_gain) - offsetof(JfgSeqChanState, priority) == 0x09, "JfgSeqChanState.lpf_gain relative offset mismatch");
STATIC_ASSERT(offsetof(JfgSeqChanState, lpf_cutoff_offset) - offsetof(JfgSeqChanState, priority) == 0x0A, "JfgSeqChanState.lpf_cutoff_offset relative offset mismatch");
STATIC_ASSERT(offsetof(JfgSeqChanState, pitch_bend) - offsetof(JfgSeqChanState, priority) == 0x0C, "JfgSeqChanState.pitch_bend relative offset mismatch");

typedef union JfgSeqEventPayload {
    struct {
        JfgSeqVoiceHandle *voice;
        s32 delta;
        u8 val;
    } voice_msg;
    struct {
        JfgSeqVoiceState *vstate;
        OpaquePtr osc_state;
        u8 chan;
    } osc;
    struct {
        u8 fx_bus;
        u8 param_id;
        u8 aux_bus;
        u8 reserved_03;
        s32 param_val;
    } fx;
    struct {
        u8 chan;
        u8 val;
    } chan_byte;
    struct {
        s16 vol;
    } vol;
    struct {
        OpaquePtr ptr;
        s32 word1;
    } generic;
} JfgSeqEventPayload;

typedef struct JfgSeqEvent {
    u16 type;
    u16 reserved_02;
    JfgSeqEventPayload data;
} JfgSeqEvent;

typedef s32 (*JfgSeqOscUpdateFn)(OpaquePtr osc_state, f32 *val_out);

typedef struct JfgSeqPlayer {
    u8 reserved_00[0x18];
    OpaquePtr target;
    s32 cur_time;
    OpaquePtr bank;
    s32 us_per_tick;
    s32 next_delta;
    s32 state;
    u16 chan_mask;
    s16 master_vol;
    u32 reserved_34;
    JfgSeqEvent cur_event;
    JfgAudEventQueue evtq;
    s32 reserved_5C;
    s32 frame_time;
    JfgSeqChanState *chan_state;
    JfgSeqVoiceState *alloc_list;
    u8 reserved_6C[0x0C];
    JfgSeqOscUpdateFn update_osc;
    u32 reserved_7C;
    OpaquePtr fx_ptr_80;
    s32 fx_data_84;
} JfgSeqPlayer;

/* --- Typed ABI Adapters & Global Accessors --- */
static inline f32 audBitsToF32(s32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline void audWriteOscF32(s32 *out, f32 val) {
    memcpy(out, &val, sizeof(val));
}

static inline f32 audCents2Ratio(s32 cents) {
    /* TODO: game_api.h types alCents2Ratio as (f32, s32, s32) instead of (s32). */
    return alCents2Ratio((f32)cents, 0, 0);
}

static inline const JfgSfxDef *audGetSfxTable(void) {
    /* TODO: game_api.h types gEngineStateVar_38 as s32 instead of const JfgSfxDef *. */
    return (const JfgSfxDef *)(intptr_t)gEngineStateVar_38;
}

static inline JfgAudioPoint *audGetActivePoint(s32 index) {
    OpaquePtr raw = gEngineStateVar_39[index];
    return raw;
}

static inline void audSetActivePoint(u16 index, JfgAudioPoint *point) {
    gEngineStateVar_39[index] = (BytePtr)point;
}

static inline JfgAudioPoint *audPopFreeAudioPoint(void) {
    /* TODO: game_api.h types gEngineStateVar_42 as s32 instead of JfgAudioPoint **. */
    JfgAudioPoint **pool = (JfgAudioPoint **)(intptr_t)gEngineStateVar_42;
    JfgAudioPoint *point = pool[gEngineStateVar_41];
    gEngineStateVar_41 -= 1;
    return point;
}

static inline s32 audPointMatchesHandle(JfgAudioPoint *point, s32 handle) {
    return (s32)(intptr_t)point == handle;
}

static inline void audStorePointHandle(BytePtr *handle_out, JfgAudioPoint *point) {
    *handle_out = (BytePtr)point;
}

static inline BytePtr *audHandleFromS32(s32 raw_handle) {
    return (BytePtr *)(intptr_t)raw_handle;
}

static inline JfgOscState *audPopFreeOsc(void) {
    OpaquePtr head_raw = gEngineStateVar_57;
    JfgOscState *osc = head_raw;
    if (osc != NULL) {
        OpaquePtr next_raw = osc->next;
        gEngineStateVar_57 = next_raw;
    }
    return osc;
}

static inline void audPushFreeOsc(BytePtr *osc_node) {
    OpaquePtr node_raw = osc_node;
    JfgOscState *osc = node_raw;
    OpaquePtr head_raw = gEngineStateVar_57;
    osc->next = head_raw;
    gEngineStateVar_57 = osc_node;
}

static inline void audSetOscFreeHead(JfgOscState *head) {
    OpaquePtr head_raw = head;
    gEngineStateVar_57 = head_raw;
}

static inline void audStoreOscHandle(BytePtr *out, JfgOscState *osc) {
    *out = (BytePtr)osc;
}

static inline JfgAudSndPlayer *audGetSndPlayer(void) {
    return gEngineDataVar_519;
}

static inline JfgAudSoundState *audGetActiveSoundHead(void) {
    OpaquePtr raw = gEngineDataVar_516;
    return raw;
}

static inline JfgAudSoundState *audSndStateFromS32(s32 raw_state) {
    return (JfgAudSoundState *)(intptr_t)raw_state;
}

static inline void audPostSndEvent(JfgAudEventQueue *evtq, OpaquePtr evt_raw, s32 delta) {
    /* TODO: game_api.h types n_alEvtqPostEvent arg 0 as s32 and arg 1 as s16 *. */
    n_alEvtqPostEvent((s32)(intptr_t)evtq, (s16 *)evt_raw, delta);
}

static inline u16 audReadMasterVolEntry(u8 group_id) {
    /* TODO: game_api.h types gEngineStateVar_602 as s32 instead of u16 *. */
    const u16 *table = (const u16 *)(intptr_t)gEngineStateVar_602;
    return table[group_id];
}

static inline void audWriteMasterVolEntry(u8 group_id, u16 vol) {
    /* TODO: game_api.h types gEngineStateVar_602 as s32 instead of u16 *. */
    u16 *table = (u16 *)(intptr_t)gEngineStateVar_602;
    table[group_id] = vol;
}

static inline s32 audSeqNextEvent(OpaquePtr cseq, JfgSeqEvent *evt, s32 arg2) {
    /* TODO: game_api.h types n_alCSeqNextEvent arg 0 as s32 and arg 1 as s16 *. */
    OpaquePtr evt_raw = evt;
    return n_alCSeqNextEvent((s32)(intptr_t)cseq, (s16 *)evt_raw, arg2);
}

static inline void audSeqUnmapVoice(JfgSeqPlayer *player, JfgSeqVoiceHandle *voice) {
    /* TODO: game_api.h types __n_unmapVoice arg 1 as s32 instead of OpaquePtr. */
    __n_unmapVoice(player, (s32)(intptr_t)voice);
}

static inline u8 audSeqVoiceNeedsNoteKill(JfgSeqPlayer *player, JfgSeqVoiceHandle *voice, s32 release_us) {
    /* TODO: game_api.h types __n_voiceNeedsNoteKill arg 1 as s32 instead of OpaquePtr. */
    return __n_voiceNeedsNoteKill(player, (s32)(intptr_t)voice, release_us);
}

static inline void audSeqHandleMidiEvent(JfgSeqPlayer *player, JfgSeqEvent *evt) {
    /* TODO: game_api.h types audio_helper_7 arg 1 as s16 *. */
    OpaquePtr evt_raw = evt;
    audio_helper_7(player, (s16 *)evt_raw);
}

static inline void audSeqHandleMetaEvent(JfgSeqPlayer *player, JfgSeqEvent *evt) {
    /* TODO: game_api.h types audio_helper_8 arg 1 as s16 *. */
    OpaquePtr evt_raw = evt;
    audio_helper_8(player, (s16 *)evt_raw);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B15_H */
