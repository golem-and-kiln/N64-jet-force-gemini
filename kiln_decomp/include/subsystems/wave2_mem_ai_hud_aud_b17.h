#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B17_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B17_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast adapters for N64 n_audio sequence
 * player, event queue, voice allocation, and delay/resampler helpers
 * (ambient_audio_6.c and ambient_audio_7.c, batch wave2_mem_ai_hud_aud_b17).
 */

#define JFG_AUD_SEQ_STATE_PLAYING       1
#define JFG_AUD_USPT_DEFAULT            0x1E8

#define JFG_AUD_MIDI_META_EVENT         0xFFU
#define JFG_AUD_META_TEMPO              0x51U
#define JFG_AUD_META_END_OF_TRACK       0x2FU
#define JFG_AUD_META_MARKER_2E          0x2EU
#define JFG_AUD_META_LOOP_2D            0x2DU
#define JFG_AUD_LZ_ESCAPE_BYTE          0xFEU

#define JFG_AUD_EVT_SEQ_NEXT            0
#define JFG_AUD_EVT_MIDI                1
#define JFG_AUD_EVT_TEMPO               3
#define JFG_AUD_EVT_SEQ_END             4
#define JFG_AUD_EVT_NOTE_RELEASE        5
#define JFG_AUD_EVT_ENV_DECAY           6
#define JFG_AUD_EVT_TRACK_END           0x12
#define JFG_AUD_EVT_MARKER_2E           0x13
#define JFG_AUD_EVT_LOOP_2D             0x14
#define JFG_AUD_EVT_OSC_TREMOLO         0x16
#define JFG_AUD_EVT_OSC_VIBRATO         0x17

#define JFG_AUD_VOICE_PHASE_RELEASE     3U
#define JFG_AUD_VOICE_PHASE_SUSTAIN_REL 4U
#define JFG_AUD_OSC_FLAG_TREMOLO        0x01U
#define JFG_AUD_OSC_FLAG_VIBRATO        0x02U

#define JFG_AUD_FIXED_SAMPLES           0xB8
#define JFG_AUD_FX_DMEM_OUT             0x2E0
#define JFG_AUD_FX_SAVE_BYTES           0x170U
#define JFG_AUD_RELEASE_OFFSET_US       0x7D00
#define JFG_AUD_DELTA_FALLBACK_US       0x3E8
#define JFG_AUD_MIDI_PERCUSSION_CH      9
#define JFG_AUD_MAX_TRACKS              16U

#define JFG_AUD_ACMD_LOADBUFF           0x04000000U
#define JFG_AUD_ACMD_RESAMPLE           0x05000000U
#define JFG_AUD_ACMD_SAVEBUFF           0x06000000U
#define JFG_AUD_ACMD_SAVEBUFF_FRAME     0x06170000U

typedef void (*JfgAlStopOscFn)(OpaquePtr osc_state);

typedef struct JfgAlLink {
    struct JfgAlLink *next;
    struct JfgAlLink *prev;
} JfgAlLink;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAlLink) == 8, "JfgAlLink must be 8 bytes");
#endif

typedef struct JfgAcmd {
    u32 w0;
    u32 w1;
} JfgAcmd;

STATIC_ASSERT(sizeof(JfgAcmd) == 8, "JfgAcmd must be 8 bytes");
STATIC_ASSERT(offsetof(JfgAcmd, w0) == 0x00, "JfgAcmd.w0 offset mismatch");
STATIC_ASSERT(offsetof(JfgAcmd, w1) == 0x04, "JfgAcmd.w1 offset mismatch");

typedef struct JfgBiquadCoeffs {
    f32 c[3];
} JfgBiquadCoeffs;

STATIC_ASSERT(sizeof(JfgBiquadCoeffs) == 12, "JfgBiquadCoeffs must be 12 bytes");

typedef struct JfgAlParam {
    struct JfgAlParam *next;
} JfgAlParam;

typedef struct JfgAlEvent {
    s16 type;
    u16 reserved_02;
    union {
        struct {
            OpaquePtr voice;
        } note;
        struct {
            OpaquePtr vs;
            OpaquePtr osc_state;
        } osc;
        struct {
            u32 reserved_04;
            u8 status;
            u8 byte1;
            u8 byte2;
            u8 reserved_0B;
            s32 duration;
        } midi;
        struct {
            u32 reserved_04;
            u8 status;
            u8 type;
            u8 reserved_0A;
            u8 byte1;
            u8 byte2;
            u8 byte3;
        } tempo;
    } msg;
} JfgAlEvent;

typedef struct JfgAlEventListItem {
    JfgAlLink node;
    s32 delta;
    JfgAlEvent evt;
} JfgAlEventListItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlEventListItem, delta) == 0x08, "JfgAlEventListItem.delta offset mismatch");
STATIC_ASSERT(offsetof(JfgAlEventListItem, evt) == 0x0C, "JfgAlEventListItem.evt offset mismatch");
#endif

typedef struct Wave2MemAiJfgAlEventQueue {
    JfgAlLink free_list;
    JfgAlLink alloc_list;
    s16 event_count;
    s16 reserved_12;
} Wave2MemAiJfgAlEventQueue;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlEventQueue, free_list) == 0x00, "JfgAlEventQueue.free_list offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlEventQueue, alloc_list) == 0x08, "JfgAlEventQueue.alloc_list offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlEventQueue, event_count) == 0x10, "JfgAlEventQueue.event_count offset mismatch");
#endif

typedef struct JfgAlCSeq {
    OpaquePtr base;
    u32 valid_tracks;
    f32 qnpt;
    u32 last_ticks;
    s32 last_delta_ticks;
    s32 delta_flag;
    BytePtr cur_loc[16];
    BytePtr cur_bup_loc[16];
    u8 cur_bup_cnt[16];
    u8 last_status[16];
    u32 evt_delta_ticks[16];
} JfgAlCSeq;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlCSeq, valid_tracks) == 0x04, "JfgAlCSeq.valid_tracks offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, qnpt) == 0x08, "JfgAlCSeq.qnpt offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, last_delta_ticks) == 0x10, "JfgAlCSeq.last_delta_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, delta_flag) == 0x14, "JfgAlCSeq.delta_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, cur_loc) == 0x18, "JfgAlCSeq.cur_loc offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, cur_bup_loc) == 0x58, "JfgAlCSeq.cur_bup_loc offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, cur_bup_cnt) == 0x98, "JfgAlCSeq.cur_bup_cnt offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, last_status) == 0xA8, "JfgAlCSeq.last_status offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSeq, evt_delta_ticks) == 0xB8, "JfgAlCSeq.evt_delta_ticks offset mismatch");
#endif

typedef struct Wave2MemAiJfgAlKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
} Wave2MemAiJfgAlKeyMap;

STATIC_ASSERT(sizeof(Wave2MemAiJfgAlKeyMap) == 6, "JfgAlKeyMap must be 6 bytes");

typedef struct Wave2MemAiJfgAlSound {
    OpaquePtr envelope;
    Wave2MemAiJfgAlKeyMap *key_map;
    OpaquePtr wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} Wave2MemAiJfgAlSound;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave2MemAiJfgAlSound) == 0x10, "JfgAlSound must be 16 bytes");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlSound, key_map) == 0x04, "JfgAlSound.key_map offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlSound, sample_pan) == 0x0C, "JfgAlSound.sample_pan offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlSound, sample_volume) == 0x0D, "JfgAlSound.sample_volume offset mismatch");
#endif

typedef struct Wave2MemAiJfgAlInstrument {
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
    Wave2MemAiJfgAlSound *sound_array[1];
} Wave2MemAiJfgAlInstrument;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlInstrument, bend_range) == 0x0C, "JfgAlInstrument.bend_range offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlInstrument, sound_count) == 0x0E, "JfgAlInstrument.sound_count offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlInstrument, sound_array) == 0x10, "JfgAlInstrument.sound_array offset mismatch");
#endif

typedef struct Wave2MemAiJfgAlBank {
    s16 inst_count;
    u8 flags;
    u8 reserved_03;
    s32 sample_rate;
    Wave2MemAiJfgAlInstrument *percussion;
    Wave2MemAiJfgAlInstrument *inst_array[1];
} Wave2MemAiJfgAlBank;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlBank, percussion) == 0x08, "JfgAlBank.percussion offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgAlBank, inst_array) == 0x0C, "JfgAlBank.inst_array offset mismatch");
#endif

typedef struct JfgAlChanState {
    Wave2MemAiJfgAlInstrument *instrument;
    s16 bend_range;
    u8 bank_num;
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fx_mix;
    u8 sustain;
    u8 ctrl_0C;
    u8 expression;
    u8 ctrl_0E;
    u8 ctrl_0F;
    u8 ctrl_10;
    u8 ctrl_11;
    u8 ctrl_12;
    u8 ctrl_13;
    f32 pitch_bend;
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    s8 env_override;
    u8 attack_volume;
    u8 decay_volume;
    s8 release_volume;
    u8 inst_params[8];
    u8 ctrl_30;
    u8 ctrl_31;
    u8 bank_msb;
    u8 reserved_33;
} JfgAlChanState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAlChanState) == 0x34, "JfgAlChanState must be 52 bytes");
STATIC_ASSERT(offsetof(JfgAlChanState, bend_range) == 0x04, "JfgAlChanState.bend_range offset mismatch");
STATIC_ASSERT(offsetof(JfgAlChanState, pitch_bend) == 0x14, "JfgAlChanState.pitch_bend offset mismatch");
STATIC_ASSERT(offsetof(JfgAlChanState, env_override) == 0x24, "JfgAlChanState.env_override offset mismatch");
STATIC_ASSERT(offsetof(JfgAlChanState, inst_params) == 0x28, "JfgAlChanState.inst_params offset mismatch");
STATIC_ASSERT(offsetof(JfgAlChanState, bank_msb) == 0x32, "JfgAlChanState.bank_msb offset mismatch");
#endif

typedef struct JfgNAlVoice {
    JfgAlLink node;
    OpaquePtr pvoice;
    OpaquePtr table;
    OpaquePtr client_private_data;
    s16 key;
    s16 priority;
    s16 fx_bus;
    u8 state;
    u8 unity_pitch;
} JfgNAlVoice;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgNAlVoice) == 0x1C, "JfgNAlVoice must be 28 bytes");
STATIC_ASSERT(offsetof(JfgNAlVoice, client_private_data) == 0x10, "JfgNAlVoice.client_private_data offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlVoice, priority) == 0x16, "JfgNAlVoice.priority offset mismatch");
#endif

typedef struct JfgAlVoiceState {
    struct JfgAlVoiceState *next;
    JfgNAlVoice voice;
    Wave2MemAiJfgAlSound *sound;
    s32 env_end_time;
    f32 pitch;
    f32 vibrato;
    u8 env_gain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 env_phase;
    u8 phase;
    u8 tremolo;
    u8 flags;
} JfgAlVoiceState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlVoiceState, voice) == 0x04, "JfgAlVoiceState.voice offset mismatch");
STATIC_ASSERT(offsetof(JfgAlVoiceState, sound) == 0x20, "JfgAlVoiceState.sound offset mismatch");
STATIC_ASSERT(offsetof(JfgAlVoiceState, env_end_time) == 0x24, "JfgAlVoiceState.env_end_time offset mismatch");
STATIC_ASSERT(offsetof(JfgAlVoiceState, env_gain) == 0x30, "JfgAlVoiceState.env_gain offset mismatch");
STATIC_ASSERT(offsetof(JfgAlVoiceState, flags) == 0x37, "JfgAlVoiceState.flags offset mismatch");
#endif

typedef struct JfgAlPlayer {
    struct JfgAlPlayer *next;
    struct JfgAlPlayer *prev;
    OpaquePtr handler;
    OpaquePtr client_data;
    s32 samples_left;
} JfgAlPlayer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlPlayer, samples_left) == 0x10, "JfgAlPlayer.samples_left offset mismatch");
#endif

typedef struct JfgAlCSPlayer {
    JfgAlPlayer node;
    u32 reserved_14;
    JfgAlCSeq *target;
    s32 cur_samples;
    s32 reserved_20;
    s32 uspt;
    s32 next_delta;
    s32 state;
    u16 chan_mask;
    s16 vol;
    u8 max_channels;
    u8 debug_flags;
    u8 reserved_36[0x12];
    Wave2MemAiJfgAlEventQueue evtq;
    u32 reserved_5C[2];
    JfgAlChanState *chan_state;
    JfgAlVoiceState *v_alloc_head;
    JfgAlVoiceState *v_alloc_tail;
    JfgAlVoiceState *v_free_list;
    OpaquePtr osc_list;
    OpaquePtr update_osc;
    JfgAlStopOscFn stop_osc;
    f32 fx_mix_offset;
    f32 fx_mix_scale;
    u8 reserved_88[4];
    u8 max_voices;
    u8 v_added;
} JfgAlCSPlayer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlCSPlayer, target) == 0x18, "JfgAlCSPlayer.target offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, uspt) == 0x24, "JfgAlCSPlayer.uspt offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, state) == 0x2C, "JfgAlCSPlayer.state offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, vol) == 0x32, "JfgAlCSPlayer.vol offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, max_channels) == 0x34, "JfgAlCSPlayer.max_channels offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, evtq) == 0x48, "JfgAlCSPlayer.evtq offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, chan_state) == 0x64, "JfgAlCSPlayer.chan_state offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, v_alloc_head) == 0x68, "JfgAlCSPlayer.v_alloc_head offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, stop_osc) == 0x7C, "JfgAlCSPlayer.stop_osc offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, fx_mix_offset) == 0x80, "JfgAlCSPlayer.fx_mix_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, max_voices) == 0x8C, "JfgAlCSPlayer.max_voices offset mismatch");
STATIC_ASSERT(offsetof(JfgAlCSPlayer, v_added) == 0x8D, "JfgAlCSPlayer.v_added offset mismatch");
#endif

typedef struct JfgNAlPVoice {
    JfgAlLink node;
    JfgNAlVoice *vvoice;
    u8 reserved_0C[0x7C];
    s32 offset;
} JfgNAlPVoice;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgNAlPVoice, vvoice) == 0x08, "JfgNAlPVoice.vvoice offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlPVoice, offset) == 0x88, "JfgNAlPVoice.offset offset mismatch");
#endif

typedef struct JfgNAlSynth {
    JfgAlPlayer *head;
    JfgAlLink p_free_list;
    JfgAlLink p_alloc_list;
    JfgAlLink p_lame_list;
    s32 reserved_1C;
    s32 cur_samples;
    s32 reserved_24;
    s32 reserved_28;
    JfgAlParam *param_list;
    u8 reserved_30[0x10];
    s32 output_rate;
} JfgNAlSynth;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgNAlSynth, p_free_list) == 0x04, "JfgNAlSynth.p_free_list offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlSynth, p_alloc_list) == 0x0C, "JfgNAlSynth.p_alloc_list offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlSynth, p_lame_list) == 0x14, "JfgNAlSynth.p_lame_list offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlSynth, cur_samples) == 0x20, "JfgNAlSynth.cur_samples offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlSynth, param_list) == 0x2C, "JfgNAlSynth.param_list offset mismatch");
STATIC_ASSERT(offsetof(JfgNAlSynth, output_rate) == 0x40, "JfgNAlSynth.output_rate offset mismatch");
#endif

typedef struct JfgAlResampler {
    u8 reserved_00[0x14];
    u32 state[2];
    u8 reserved_1C[0x08];
    f32 delta;
    s32 first;
} JfgAlResampler;

STATIC_ASSERT(offsetof(JfgAlResampler, state) == 0x14, "JfgAlResampler.state offset mismatch");
STATIC_ASSERT(offsetof(JfgAlResampler, delta) == 0x24, "JfgAlResampler.delta offset mismatch");
STATIC_ASSERT(offsetof(JfgAlResampler, first) == 0x28, "JfgAlResampler.first offset mismatch");

typedef struct JfgAlDelay {
    s32 input;
    s32 output;
    s16 ffcoef;
    s16 fbcoef;
    s16 gain;
    s16 reserved_0E;
    f32 rsinc;
    f32 rsgain;
    s32 rs_val;
    f32 rs_delta;
    OpaquePtr lp;
    JfgAlResampler *resampler;
} JfgAlDelay;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlDelay, output) == 0x04, "JfgAlDelay.output offset mismatch");
STATIC_ASSERT(offsetof(JfgAlDelay, rs_val) == 0x18, "JfgAlDelay.rs_val offset mismatch");
STATIC_ASSERT(offsetof(JfgAlDelay, resampler) == 0x24, "JfgAlDelay.resampler offset mismatch");
#endif

typedef struct JfgAlFx {
    s32 length;
    JfgAlDelay *delay;
    u32 reserved_08[6];
    u32 base[2];
    u32 input[2];
} JfgAlFx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAlFx, base) == 0x20, "JfgAlFx.base offset mismatch");
STATIC_ASSERT(offsetof(JfgAlFx, input) == 0x28, "JfgAlFx.input offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h prototypes that type pointers as s32 / s32 *. */
static inline s32 audPackAddr(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr audUnpackAddr(s32 addr) {
    return (OpaquePtr)(intptr_t)addr;
}

static inline void audAlLink(JfgAlLink *item, JfgAlLink *after) {
    OpaquePtr item_raw = item;
    OpaquePtr after_raw = after;
    alLink(item_raw, after_raw);
}

static inline void audAlUnlink(JfgAlLink *item) {
    OpaquePtr item_raw = item;
    alUnlink(item_raw);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B17_H */
