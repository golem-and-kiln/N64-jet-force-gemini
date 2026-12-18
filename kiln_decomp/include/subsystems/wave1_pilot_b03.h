#ifndef SUBSYSTEMS_WAVE1_PILOT_B03_H
#define SUBSYSTEMS_WAVE1_PILOT_B03_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/* Axis-aligned 16-bit bounding box used by hitGetModCompareMask. */
typedef struct JfgHitBox16 {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgHitBox16;

STATIC_ASSERT(sizeof(JfgHitBox16) == 0x0C, "JfgHitBox16 must be 12 bytes");
STATIC_ASSERT(offsetof(JfgHitBox16, min_x) == 0x00, "JfgHitBox16.min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBox16, min_y) == 0x02, "JfgHitBox16.min_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBox16, min_z) == 0x04, "JfgHitBox16.min_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBox16, max_x) == 0x06, "JfgHitBox16.max_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBox16, max_y) == 0x08, "JfgHitBox16.max_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBox16, max_z) == 0x0A, "JfgHitBox16.max_z offset mismatch");

/* Object physics sub-descriptor referenced at JfgHitObject+0x4C. */
typedef struct JfgObjectPhysicsInfo {
    u8 reserved_00[0x34];
    f32 mass;
} JfgObjectPhysicsInfo;

STATIC_ASSERT(offsetof(JfgObjectPhysicsInfo, mass) == 0x34, "JfgObjectPhysicsInfo.mass offset mismatch");

/* Object layout slice used by hitGetInelasticVelocity. */
typedef struct JfgHitObject {
    u8 reserved_00[0x1C];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u8 reserved_28[0x24];
    JfgObjectPhysicsInfo *physics; /* N64 offset 0x4C */
} JfgHitObject;

STATIC_ASSERT(offsetof(JfgHitObject, vel_x) == 0x1C, "JfgHitObject.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, vel_y) == 0x20, "JfgHitObject.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, vel_z) == 0x24, "JfgHitObject.vel_z offset mismatch");

/* FMV player slot array element (Player[2] at 0x80104E58). */
typedef struct JfgFmvPlayer {
    s8 state;
    u8 reserved_01[0x13];
    s32 fmv_state_14;
    s32 fmv_state_18;
    s32 fmv_state_1C;
    s32 fmv_state_20;
} JfgFmvPlayer;

STATIC_ASSERT(sizeof(JfgFmvPlayer) == 0x24, "JfgFmvPlayer must be 36 bytes");
STATIC_ASSERT(offsetof(JfgFmvPlayer, fmv_state_14) == 0x14, "JfgFmvPlayer.fmv_state_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgFmvPlayer, fmv_state_20) == 0x20, "JfgFmvPlayer.fmv_state_20 offset mismatch");

/* N64 audio / Rareware n_alSndPlayer structures. */
typedef struct JfgAlEnvelope {
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 attack_volume;
    u8 decay_volume;
    u16 reserved_0E;
} JfgAlEnvelope;

STATIC_ASSERT(sizeof(JfgAlEnvelope) == 0x10, "JfgAlEnvelope must be 16 bytes");
STATIC_ASSERT(offsetof(JfgAlEnvelope, attack_volume) == 0x0C, "JfgAlEnvelope.attack_volume offset mismatch");
STATIC_ASSERT(offsetof(JfgAlEnvelope, decay_volume) == 0x0D, "JfgAlEnvelope.decay_volume offset mismatch");

typedef struct JfgAlKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
} JfgAlKeyMap;

STATIC_ASSERT(sizeof(JfgAlKeyMap) == 0x06, "JfgAlKeyMap must be 6 bytes");

typedef struct JfgAlWaveTable {
    OpaquePtr base;
    s32 len;
} JfgAlWaveTable;

typedef struct JfgAlSound {
    JfgAlEnvelope *envelope;
    JfgAlKeyMap *keymap;
    JfgAlWaveTable *wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} JfgAlSound;

typedef struct JfgAlInstrument {
    u8 volume;
    u8 pan;
    u8 priority;
    u8 flags;
    s16 trem_type;
    s16 trem_rate;
    s16 vib_type;
    s16 sound_count;
    JfgAlSound *sound_array[1];
} JfgAlInstrument;

typedef struct JfgAlBank {
    s16 inst_count;
    s16 flags;
    s16 reserved_04;
    s16 sample_rate;
    JfgAlInstrument *percussion;
    JfgAlInstrument *inst_array[1];
} JfgAlBank;

typedef struct JfgAlVoiceCfg {
    s16 priority;
    s16 fx_bus;
    u8 unity_pitch;
    u8 reserved_05;
} JfgAlVoiceCfg;

STATIC_ASSERT(sizeof(JfgAlVoiceCfg) == 0x06, "JfgAlVoiceCfg must be 6 bytes");

typedef struct JfgAlVoice {
    s32 words[7];
} JfgAlVoice;

STATIC_ASSERT(sizeof(JfgAlVoice) == 0x1C, "JfgAlVoice must be 28 bytes");

typedef union JfgSndEventData {
    s32 i;
    u32 u;
    f32 f;
} JfgSndEventData;

typedef struct JfgSoundState {
    struct JfgSoundState *next;
    struct JfgSoundState *prev;
    JfgAlSound *sound;
    JfgAlVoice voice;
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
} JfgSoundState;

typedef struct JfgSndEvent {
    u16 type;
    u16 reserved_02;
    JfgSoundState *state;
    JfgSndEventData data;
    OpaquePtr bank;
} JfgSndEvent;

typedef struct JfgAlEventItem {
    struct JfgAlEventItem *next;
    struct JfgAlEventItem *prev;
    s32 delta;
    JfgSndEvent evt;
} JfgAlEventItem;

typedef struct JfgAlEventQueue {
    JfgAlEventItem *free_list_next;
    JfgAlEventItem *free_list_prev;
    JfgAlEventItem *alloc_list_next;
    JfgAlEventItem *alloc_list_prev;
    s16 event_count;
    s16 max_events;
} JfgAlEventQueue;

typedef struct JfgSndPlayer {
    u8 reserved_00[0x14];
    JfgAlEventQueue evtq;
    u8 reserved_28[0x04];
    JfgSndEvent cur_event;
    u8 reserved_3C[0x04];
    JfgSoundState *last_state;
    u8 reserved_44[0x08];
    s32 frame_time;
    s32 next_delta;
    s32 cur_time;
    s32 max_voices;
} JfgSndPlayer;

/* Sound event / flag constants. */
#define JFG_SND_EVT_START      0x0001U
#define JFG_SND_EVT_STOP       0x0002U
#define JFG_SND_EVT_PAN        0x0004U
#define JFG_SND_EVT_VOL        0x0008U
#define JFG_SND_EVT_PITCH      0x0010U
#define JFG_SND_EVT_PAUSE      0x0020U
#define JFG_SND_EVT_DECAY      0x0040U
#define JFG_SND_EVT_END        0x0080U
#define JFG_SND_EVT_FXMIX      0x0100U
#define JFG_SND_EVT_CHAIN      0x0200U
#define JFG_SND_EVT_FADE_STOP  0x0400U
#define JFG_SND_EVT_RELEASE    0x0800U
#define JFG_SND_EVT_STOP_FORCE 0x1000U

#define JFG_SND_STOP_MASK      0x02D1U
#define JFG_SND_DELAY_FRAME    0x8235

#define JFG_SND_FLAG_HEAD      0x01U
#define JFG_SND_FLAG_LOOP      0x02U
#define JFG_SND_FLAG_VOICE     0x04U
#define JFG_SND_FLAG_CHAIN     0x10U
#define JFG_SND_FLAG_DETUNE    0x20U

#define JFG_SND_STATE_STOPPED  0U
#define JFG_SND_STATE_PLAYING  1U
#define JFG_SND_STATE_RELEASE  2U
#define JFG_SND_STATE_STEALING 3U
#define JFG_SND_STATE_RETRY    4U
#define JFG_SND_STATE_PENDING  5U

/* Typed global accessors and SDK adapters for mismatched game_api.h prototypes. */

static inline void fmvSetTable(u32 *table_ptr) {
    /* TODO: game_api.h types Table as s32 instead of OpaquePtr. */
    Table = (s32)(intptr_t)table_ptr;
}

static inline JfgSndPlayer *sndGetPlayer(void) {
    return gEngineDataVar_519;
}

static inline JfgSoundState *sndGetActiveHead(void) {
    OpaquePtr raw = gEngineDataVar_516;
    return raw;
}

static inline void sndSetActiveHead(JfgSoundState *state) {
    OpaquePtr raw = state;
    gEngineDataVar_516 = raw;
}

static inline JfgSoundState *sndGetActiveTail(void) {
    OpaquePtr raw = gEngineDataVar_517;
    return raw;
}

static inline void sndSetActiveTail(JfgSoundState *state) {
    OpaquePtr raw = state;
    gEngineDataVar_517 = raw;
}

static inline JfgSoundState *sndGetFreeHead(void) {
    OpaquePtr raw = gEngineDataVar_518;
    return raw;
}

static inline void sndSetFreeHead(JfgSoundState *state) {
    OpaquePtr raw = state;
    gEngineDataVar_518 = raw;
}

static inline s16 sndReadVolTableEntry(u32 index) {
    /* TODO: game_api.h types gEngineStateVar_602 as s32 instead of const s16 *. */
    const s16 *table = (const s16 *)(intptr_t)gEngineStateVar_602;
    return table[index];
}

static inline void sndPostEvent(JfgAlEventQueue *evtq, JfgSndEvent *evt, s32 delta) {
    /* TODO: game_api.h types n_alEvtqPostEvent arg 0 as s32 and arg 1 as s16 *. */
    OpaquePtr evt_raw = evt;
    n_alEvtqPostEvent((s32)(intptr_t)evtq, evt_raw, delta);
}

static inline s32 sndNextEvent(JfgAlEventQueue *evtq, JfgSndEvent *evt) {
    return n_alEvtqNextEvent(evtq, evt);
}

static inline s32 sndAllocVoice(JfgAlVoice *voice, JfgAlVoiceCfg *cfg) {
    /* TODO: game_api.h types n_alSynAllocVoice arg 1 as s16 *. */
    OpaquePtr cfg_raw = cfg;
    return n_alSynAllocVoice(voice->words, cfg_raw);
}

static inline void sndStartVoiceParams(
    JfgAlVoice *voice,
    JfgAlWaveTable *wavetable,
    f32 pitch,
    u32 vol,
    s32 pan,
    s32 fx_mix,
    s32 env_vol,
    f32 arg7,
    s32 arg8,
    s32 time
) {
    /* TODO: game_api.h types n_alSynStartVoiceParams arg 1 as s32 instead of OpaquePtr. */
    n_alSynStartVoiceParams(voice->words, (s32)(intptr_t)wavetable, pitch, vol, pan, fx_mix, env_vol, arg7, arg8, time);
}

static inline f32 sndCents2Ratio(s32 cents) {
    /* TODO: game_api.h types alCents2Ratio as (f32, s32, s32) instead of (s32). */
    return alCents2Ratio((f32)cents, 0, 0);
}

static inline void sndUnlinkNode(OpaquePtr node) {
    alUnlink(node);
}

static inline void sndLinkNode(OpaquePtr node, OpaquePtr list) {
    alLink(node, list);
}

static inline JfgSoundState *sndAllocSoundState(JfgAlBank *bank, JfgAlSound *sound) {
    OpaquePtr raw = save_helper_6(bank, sound);
    return raw;
}

static inline void sndFreeSoundState(JfgSoundState *state) {
    OpaquePtr raw = state;
    save_helper_3(raw);
}

static inline void sndRemoveState(JfgSoundState *state) {
    OpaquePtr raw = state;
    save_helper_7(raw);
}

static inline void sndScheduleDetune(JfgSoundState *state) {
    OpaquePtr raw = state;
    save_helper_4(raw);
}

static inline void sndFlushEvents(JfgAlEventQueue *evtq, JfgSoundState *state, u16 mask) {
    OpaquePtr raw = state;
    save_helper_5(evtq, raw, mask);
}

static inline void sndLogPrintf(s32 *fmt, s16 a1, u16 a2, u16 a3, s32 a4, f32 a5) {
    osSyncPrintf(fmt, a1, a2, a3, a4, a5);
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B03_H */
