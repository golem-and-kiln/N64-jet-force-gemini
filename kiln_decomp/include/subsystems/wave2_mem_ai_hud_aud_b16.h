#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B16_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B16_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/* MIDI status nibbles and event types for Rareware n_alCSPlayer. */
#define JFG_MIDI_NOTE_OFF        0x80U
#define JFG_MIDI_NOTE_ON         0x90U
#define JFG_MIDI_POLY_PRESSURE   0xA0U
#define JFG_MIDI_CTRL_CHANGE     0xB0U
#define JFG_MIDI_PROG_CHANGE     0xC0U
#define JFG_MIDI_CHAN_PRESSURE   0xD0U
#define JFG_MIDI_PITCH_BEND      0xE0U

#define JFG_MIDI_META_STATUS     0xFFU
#define JFG_MIDI_META_TEMPO      0x51U

#define JFG_CSEQ_EVT_ENV         6
#define JFG_CSEQ_EVT_MIDI        0x15
#define JFG_CSEQ_EVT_TREM_OSC    0x16
#define JFG_CSEQ_EVT_VIB_OSC     0x17

#define JFG_CSEQ_STATE_STOPPED   0
#define JFG_CSEQ_STATE_PLAYING   1

#define JFG_CSEQ_VOICE_PLAYING   0U
#define JFG_CSEQ_VOICE_SUSTAINED 2U
#define JFG_CSEQ_VOICE_RELEASING 3U
#define JFG_CSEQ_VOICE_SUST_OFF  4U

#define JFG_CSEQ_ENV_RELEASE     3U

#define JFG_CSEQ_FLAG_TREM_OSC   0x01U
#define JFG_CSEQ_FLAG_VIB_OSC    0x02U

#define JFG_CSEQ_MIN_RELEASE_US  0x3E80

/* Controller IDs (MIDI CC 0xB0). */
#define JFG_CC_MOD_WHEEL         0x01U
#define JFG_CC_DETUNE            0x02U
#define JFG_CC_BEND_RANGE_UNITS  0x03U
#define JFG_CC_BEND_RANGE_SEMI   0x04U
#define JFG_CC_VOLUME            0x07U
#define JFG_CC_PAN               0x0AU
#define JFG_CC_VIB_TYPE          0x0BU
#define JFG_CC_VIB_RATE          0x0CU
#define JFG_CC_VIB_DEPTH         0x0DU
#define JFG_CC_VIB_DELAY         0x0EU
#define JFG_CC_TREM_TYPE         0x0FU
#define JFG_CC_PRIORITY          0x10U
#define JFG_CC_TREM_RATE         0x11U
#define JFG_CC_TREM_DEPTH        0x12U
#define JFG_CC_TREM_DELAY        0x13U
#define JFG_CC_ATTACK_TIME       0x14U
#define JFG_CC_ATTACK_VOL        0x15U
#define JFG_CC_DECAY_TIME        0x16U
#define JFG_CC_DECAY_VOL         0x17U
#define JFG_CC_RELEASE_TIME      0x18U
#define JFG_CC_OSC_PARAM         0x19U
#define JFG_CC_NOOP_1A           0x1AU
#define JFG_CC_CUE_TRIGGER       0x1EU
#define JFG_CC_BANK_SELECT       0x20U
#define JFG_CC_LPF_GAIN          0x21U
#define JFG_CC_LPF_CUTOFF        0x22U
#define JFG_CC_DISTORT           0x23U
#define JFG_CC_SUSTAIN           0x40U
#define JFG_CC_REVERB_BIT        0x41U
#define JFG_CC_FX_MIX            0x5BU
#define JFG_CC_FX_BUS            0x5CU
#define JFG_CC_FADE_INSTANT      0xFCU
#define JFG_CC_FADE_RATE         0xFDU
#define JFG_CC_FADE_STEP         0xFEU
#define JFG_CC_FADE_START        0xFFU

/* Audio bank / instrument / envelope structures for CSeqPlayer. */
typedef struct JfgSeqEnvelope {
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 attack_volume;
    u8 decay_volume;
    u16 reserved_0E;
} JfgSeqEnvelope;

STATIC_ASSERT(sizeof(JfgSeqEnvelope) == 0x10, "JfgSeqEnvelope must be 16 bytes");
STATIC_ASSERT(offsetof(JfgSeqEnvelope, attack_volume) == 0x0C, "JfgSeqEnvelope.attack_volume offset");
STATIC_ASSERT(offsetof(JfgSeqEnvelope, decay_volume) == 0x0D, "JfgSeqEnvelope.decay_volume offset");

typedef struct JfgSeqKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
} JfgSeqKeyMap;

STATIC_ASSERT(sizeof(JfgSeqKeyMap) == 0x06, "JfgSeqKeyMap must be 6 bytes");
STATIC_ASSERT(offsetof(JfgSeqKeyMap, key_base) == 0x04, "JfgSeqKeyMap.key_base offset");
STATIC_ASSERT(offsetof(JfgSeqKeyMap, detune) == 0x05, "JfgSeqKeyMap.detune offset");

typedef struct JfgSeqWaveTable {
    OpaquePtr base;
    s32 len;
} JfgSeqWaveTable;

typedef struct JfgSeqSound {
    JfgSeqEnvelope *envelope;
    JfgSeqKeyMap *keymap;
    JfgSeqWaveTable *wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} JfgSeqSound;

typedef struct JfgSeqInstrument {
    u8 volume;
    u8 pan;
    u8 priority;
    u8 flags;
    u8 trem_type;
    u8 trem_rate;
    u8 trem_depth;
    u8 trem_delay;
    u8 vib_type;
    u8 vib_rate;
    u8 vib_depth;
    u8 vib_delay;
    s16 bend_range;
    s16 sound_count;
    JfgSeqSound *sound_array[1];
} JfgSeqInstrument;

typedef struct JfgSeqBank {
    s16 inst_count;
    s16 flags;
    s16 reserved_04;
    s16 sample_rate;
    JfgSeqInstrument *percussion;
    JfgSeqInstrument *inst_array[1];
} JfgSeqBank;

typedef struct JfgSeqVoiceCfg {
    s16 priority;
    s16 fx_bus;
    u8 unity_pitch;
    u8 reserved_05;
} JfgSeqVoiceCfg;

STATIC_ASSERT(sizeof(JfgSeqVoiceCfg) == 0x06, "JfgSeqVoiceCfg must be 6 bytes");

typedef struct JfgSeqAlVoice {
    s32 words[7];
} JfgSeqAlVoice;

STATIC_ASSERT(sizeof(JfgSeqAlVoice) == 0x1C, "JfgSeqAlVoice must be 28 bytes");

typedef struct JfgSeqOscState {
    struct JfgSeqOscState *next;
    u8 type;
    u8 reserved_05[7];
    f32 depth_cents;
    f32 neg_depth_cents;
} JfgSeqOscState;

typedef struct Wave2MemAiJfgSeqVoiceState {
    struct Wave2MemAiJfgSeqVoiceState *next;
    JfgSeqAlVoice voice;
    JfgSeqSound *sound;
    s32 env_end_time;
    f32 pitch;
    f32 vibrato;
    u8 env_vol;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 env_phase;
    u8 state;
    u8 tremolo;
    u8 flags;
    OpaquePtr trem_osc;
    JfgSeqOscState *vib_osc;
} Wave2MemAiJfgSeqVoiceState;

typedef struct Wave2MemAiJfgSeqChanState {
    JfgSeqInstrument *instrument;
    s16 bend_range;
    u8 reserved_06;
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fx_mix;
    u8 fx_bus;
    u8 sustain;
    u8 fade_vol;
    u8 fade_target;
    u8 fade_rate;
    u8 cue_flags;
    u8 lpf_gain;
    u8 lpf_cutoff;
    u8 distort;
    f32 pitch_bend;
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 env_override;
    u8 attack_volume;
    u8 decay_volume;
    s8 detune;
    u8 trem_type;
    u8 trem_rate;
    u8 trem_depth;
    u8 trem_delay;
    u8 vib_type;
    u8 vib_rate;
    u8 vib_depth;
    u8 vib_delay;
    u8 reserved_30;
    u8 osc_param;
    u8 bank_select;
    u8 reserved_33;
} Wave2MemAiJfgSeqChanState;

typedef struct JfgSeqMidiMsg {
    OpaquePtr reserved_00;
    u8 status;
    u8 byte1;
    u8 byte2;
    u8 reserved_07;
    s32 duration;
} JfgSeqMidiMsg;

typedef struct JfgSeqTempoMsg {
    OpaquePtr reserved_00;
    u8 status;
    u8 meta_type;
    u8 reserved_06;
    u8 b0;
    u8 b1;
    u8 b2;
} JfgSeqTempoMsg;

typedef struct JfgSeqOscMsg {
    OpaquePtr voice;
    OpaquePtr state;
    u8 chan;
} JfgSeqOscMsg;

typedef struct JfgSeqEnvMsg {
    OpaquePtr voice;
    s32 time;
    u8 vol;
} JfgSeqEnvMsg;

typedef union JfgSeqEventMsg {
    JfgSeqMidiMsg midi;
    JfgSeqTempoMsg tempo;
    JfgSeqOscMsg osc;
    JfgSeqEnvMsg env;
} JfgSeqEventMsg;

typedef struct Wave2MemAiJfgSeqEvent {
    s16 type;
    u16 reserved_02;
    JfgSeqEventMsg msg;
} Wave2MemAiJfgSeqEvent;

typedef struct JfgSeqEventListItem {
    struct JfgSeqEventListItem *next;
    struct JfgSeqEventListItem *prev;
    s32 delta;
    Wave2MemAiJfgSeqEvent evt;
} JfgSeqEventListItem;

typedef struct JfgSeqEventQueue {
    JfgSeqEventListItem *free_list_next;
    JfgSeqEventListItem *free_list_prev;
    JfgSeqEventListItem *alloc_list_next;
    JfgSeqEventListItem *alloc_list_prev;
    s16 event_count;
    s16 max_events;
} JfgSeqEventQueue;

typedef s32 (*JfgCSeqOscStartFn)(
    OpaquePtr *osc_state_out,
    f32 *init_val_out,
    u8 osc_type,
    u8 osc_rate,
    u8 osc_depth,
    u8 osc_delay,
    u8 osc_param
);

typedef struct JfgCSeqPlayer {
    u8 reserved_00[0x10];
    s32 player_id;
    u8 reserved_14[0x04];
    OpaquePtr target;
    s32 cur_time;
    JfgSeqBank *bank;
    s32 us_per_tick;
    u8 reserved_28[0x04];
    s32 state;
    u16 chan_mask;
    s16 master_vol;
    u8 max_channels;
    u8 reserved_35[0x13];
    JfgSeqEventQueue evtq;
    u8 reserved_5C[0x08];
    Wave2MemAiJfgSeqChanState *chan_state;
    Wave2MemAiJfgSeqVoiceState *voice_head;
    Wave2MemAiJfgSeqVoiceState *voice_tail;
    Wave2MemAiJfgSeqVoiceState *voice_free;
    JfgCSeqOscStartFn osc_start;
    u8 reserved_78[0x08];
    f32 reverb_send;
    f32 reverb_scale;
    s32 msg_queue;
    u8 max_voices;
    u8 active_voices;
} JfgCSeqPlayer;

typedef struct JfgAlSynth {
    u8 reserved_00[0x3C];
    s32 max_fx_busses;
    s32 output_rate;
} JfgAlSynth;

/* Typed global accessors and SDK adapters for mismatched game_api.h prototypes. */

static inline JfgAlSynth *cseqGetSynth(void) {
    return gEngineDataVar_525;
}

static inline s32 cseqReadEnvTimeTable(u8 index) {
    /* TODO: game_api.h types gEngineDataVar_522 as scalar s32 instead of s32[128]. */
    const s32 *table = &gEngineDataVar_522;
    return table[index];
}

static inline s32 cseqGetChanNoteEndTime(u8 chan) {
    /* TODO: game_api.h types gEngineStateVar_603 as scalar s32 instead of s32[16]. */
    const s32 *table = &gEngineStateVar_603;
    return table[chan];
}

static inline void cseqSetChanNoteEndTime(u8 chan, s32 delay) {
    /* TODO: game_api.h types gEngineStateVar_603 as scalar s32 instead of s32[16]. */
    s32 *table = &gEngineStateVar_603;
    table[chan] = delay;
}

static inline void cseqPostEvent(JfgSeqEventQueue *evtq, Wave2MemAiJfgSeqEvent *evt, s32 delta) {
    /* TODO: game_api.h types n_alEvtqPostEvent arg 0 as s32 and arg 1 as s16 *. */
    OpaquePtr evt_raw = evt;
    n_alEvtqPostEvent((s32)(intptr_t)evtq, evt_raw, delta);
}

static inline JfgSeqSound *cseqLookupSoundQuick(JfgCSeqPlayer *seqp, u8 key, u8 vel, u8 chan) {
    /* TODO: game_api.h types __n_lookupSoundQuick return as s32 instead of OpaquePtr. */
    OpaquePtr raw = (OpaquePtr)(intptr_t)__n_lookupSoundQuick(seqp, (s32)key, (s32)vel, (s32)chan);
    return raw;
}

static inline Wave2MemAiJfgSeqVoiceState *cseqMapVoice(JfgCSeqPlayer *seqp, u8 key, u8 vel, u8 chan) {
    OpaquePtr raw = __n_mapVoice(seqp, (s32)key, (s32)vel, (s32)chan);
    return raw;
}

static inline Wave2MemAiJfgSeqVoiceState *cseqLookupVoice(JfgCSeqPlayer *seqp, u8 key, u8 chan) {
    return __n_lookupVoice(seqp, (s32)key, (s32)chan);
}

static inline void cseqAllocVoice(JfgSeqAlVoice *voice, JfgSeqVoiceCfg *cfg) {
    /* TODO: game_api.h types n_alSynAllocVoice arg 1 as s16 *. */
    OpaquePtr cfg_raw = cfg;
    n_alSynAllocVoice(voice->words, cfg_raw);
}

static inline void cseqStartVoiceParams(
    JfgSeqAlVoice *voice,
    JfgSeqWaveTable *wavetable,
    f32 pitch,
    s16 vol,
    u8 pan,
    s32 fx_mix,
    u8 lpf_gain,
    f32 lpf_freq,
    u8 distort,
    s32 time
) {
    /* TODO: game_api.h types n_alSynStartVoiceParams arg 1 as s32 instead of OpaquePtr. */
    n_alSynStartVoiceParams(
        voice->words,
        (s32)(intptr_t)wavetable,
        pitch,
        (u32)(s32)vol,
        (s32)pan,
        fx_mix,
        (s32)lpf_gain,
        lpf_freq,
        (s32)distort,
        time
    );
}

static inline f32 cseqCents2Ratio(s32 cents) {
    /* TODO: game_api.h types alCents2Ratio as (f32, s32, s32) instead of (s32). */
    return alCents2Ratio((f32)cents, 0, 0);
}

static inline void cseqSendCueMesg(s32 msg_queue, u32 msg_val) {
    osSendMesg(msg_queue, (OpaquePtr)(uintptr_t)msg_val, 0);
}

static inline void cseqUnlinkItem(JfgSeqEventListItem *item) {
    OpaquePtr raw = item;
    alUnlink(raw);
}

static inline void cseqLinkItem(JfgSeqEventListItem *item, JfgSeqEventListItem *prev_item) {
    OpaquePtr raw = item;
    alLink(raw, prev_item);
}

static inline void cseqInsertQueueItem(JfgSeqEventQueue *evtq, JfgSeqEventListItem *item) {
    OpaquePtr raw = item;
    audio_helper_9(evtq, raw);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B16_H */
