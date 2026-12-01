#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B19_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B19_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed audio structs, constants, and zero-cast ABI adapters for
 * audio_manager.c, music_sequencer.c, and sfx_3d.c (batch wave2_mem_ai_hud_aud_b19).
 */

#define JFG_TV_TYPE_PAL                0U
#define JFG_AUDIO_PAL_FPS              50.0f
#define JFG_AUDIO_NTSC_FPS             60.0f
#define JFG_AUDIO_US_PER_MINUTE        60000000
#define JFG_AUDIO_MAX_CHANNELS         16
#define JFG_AUDIO_MAX_VOLUME           0x7F
#define JFG_AUDIO_MAX_GLOBAL_VOL       0x100U
#define JFG_AUDIO_TUNE_MAX_SEQ_LEN     0x8001U
#define JFG_AUDIO_DITTY_MAX_SEQ_LEN    0x1001U
#define JFG_AUDIO_PAN_CENTER           0x40U
#define JFG_AUDIO_FX_MIX_WET           0x80U

#define JFG_AUDIO_SAMPLE_RATE          0x5604
#define JFG_AUDIO_SYNTH_FX_TYPE_CUSTOM 6U
#define JFG_AUDIO_FX_PARAMS_BYTES      0x108U
#define JFG_AUDIO_FRAME_ALIGN          0xB8
#define JFG_AUDIO_CMD_BUF_HALF_SIZE    0x37A0
#define JFG_AUDIO_CMD_BUF_ALLOC_SIZE   0x6F40
#define JFG_AUDIO_SAMPLE_BUF_WORDS     0x1000
#define JFG_AUDIO_DMA_NODE_COUNT       76
#define JFG_AUDIO_DMA_BUF_SIZE         0x280U
#define JFG_AUDIO_DMA_POOL_BYTES       0xBE00

#define JFG_AUDIO_POINT_COUNT          40
#define JFG_AUDIO_POINT_POOL_BYTES     0x5A0
#define JFG_AUDIO_POINT_LIST_BYTES     0xA0
#define JFG_AUDIO_POINT_VOL_MIN        0x0B
#define JFG_AUDIO_POINT_FLAG_ONESHOT   0x02U
#define JFG_AUDIO_POINT_FLAG_NO_RETRIG 0x04U
#define JFG_RUNLINK_AUDIO_OVERLAY_ID   0x2C

#define JFG_SNDP_MASTER_SFX_BUS        0U
#define JFG_SNDP_MASTER_MUSIC_BUS      1U
#define JFG_SNDP_MASTER_MAX_VOL        0x7FFFU

#define JFG_SNDP_PARAM_PAN             0x0004
#define JFG_SNDP_PARAM_VOL             0x0008
#define JFG_SNDP_PARAM_PITCH           0x0010
#define JFG_SNDP_PARAM_FXMIX           0x0100

typedef enum JfgAudioMuteMode {
    JFG_AUDIO_MUTE_NONE            = 0,
    JFG_AUDIO_MUTE_SFX_AND_AMBIENT = 1,
    JFG_AUDIO_MUTE_SFX             = 2
} JfgAudioMuteMode;

typedef enum JfgAlPlayerState {
    JFG_AL_STATE_STOPPED = 0,
    JFG_AL_STATE_PLAYING = 1
} JfgAlPlayerState;

/* Partial N64 ALCSPlayer layout for fields inspected by audio_manager/music_sequencer. */
typedef struct JfgAudSeqPlayer {
    u8 reserved_00[0x18];
    u32 target;
    u8 reserved_1C[0x10];
    s32 state;
    u16 chan_mask;
    u16 reserved_32;
} JfgAudSeqPlayer;
STATIC_ASSERT(offsetof(JfgAudSeqPlayer, target) == 0x18, "JfgAudSeqPlayer.target offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSeqPlayer, state) == 0x2C, "JfgAudSeqPlayer.state offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSeqPlayer, chan_mask) == 0x30, "JfgAudSeqPlayer.chan_mask offset mismatch");

/* 3-byte per-sequence metadata record in seqIndex. */
typedef struct JfgAudSeqIndexEntry {
    u8 volume;
    u8 tempo_bpm;
    u8 reverb;
} JfgAudSeqIndexEntry;
STATIC_ASSERT(sizeof(JfgAudSeqIndexEntry) == 3, "JfgAudSeqIndexEntry must be 3 bytes");

/* 8-byte queued delayed SFX trigger entry at gEngineStateVar_11. */
typedef struct JfgAudDelayedSnd {
    u16 sfx_id;
    s16 delay_frames;
    u32 handle_addr;
} JfgAudDelayedSnd;
STATIC_ASSERT(sizeof(JfgAudDelayedSnd) == 8, "JfgAudDelayedSnd must be 8 bytes");
STATIC_ASSERT(offsetof(JfgAudDelayedSnd, delay_frames) == 2, "JfgAudDelayedSnd.delay_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgAudDelayedSnd, handle_addr) == 4, "JfgAudDelayedSnd.handle_addr offset mismatch");

/* 10-byte SFX lookup record in sfxIndex. */
typedef struct JfgAudSfxIndexEntry {
    u16 sound_num;
    u8 volume;
    u8 reserved_03;
    u8 pitch_cents;
    u8 reserved_05[5];
} JfgAudSfxIndexEntry;
STATIC_ASSERT(sizeof(JfgAudSfxIndexEntry) == 0x0A, "JfgAudSfxIndexEntry must be 10 bytes");
STATIC_ASSERT(offsetof(JfgAudSfxIndexEntry, volume) == 2, "JfgAudSfxIndexEntry.volume offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSfxIndexEntry, pitch_cents) == 4, "JfgAudSfxIndexEntry.pitch_cents offset mismatch");

/* N64 ALWaveTable / ALSound / ALInstrument / ALBankFile partial layouts for SFX metadata. */
typedef struct JfgAudAlWaveTable {
    u32 reserved_00;
    s32 loop_count;
} JfgAudAlWaveTable;
STATIC_ASSERT(offsetof(JfgAudAlWaveTable, loop_count) == 4, "JfgAudAlWaveTable.loop_count offset mismatch");

typedef struct JfgAudAlSound {
    u32 wavetable_addr;
} JfgAudAlSound;

typedef struct JfgAudAlInstrument {
    u8 reserved_00[0x0E];
    s16 sound_count;
    u32 sounds[1];
} JfgAudAlInstrument;
STATIC_ASSERT(offsetof(JfgAudAlInstrument, sound_count) == 0x0E, "JfgAudAlInstrument.sound_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAudAlInstrument, sounds) == 0x10, "JfgAudAlInstrument.sounds offset mismatch");

typedef struct JfgAudAlBankFile {
    u8 reserved_00[0x0C];
    u32 instrument_addr;
} JfgAudAlBankFile;
STATIC_ASSERT(offsetof(JfgAudAlBankFile, instrument_addr) == 0x0C, "JfgAudAlBankFile.instrument_addr offset mismatch");

typedef struct JfgAudAlBankWrapper {
    u32 reserved_00;
    u32 bank_file_addr;
} JfgAudAlBankWrapper;
STATIC_ASSERT(offsetof(JfgAudAlBankWrapper, bank_file_addr) == 0x04, "JfgAudAlBankWrapper.bank_file_addr offset mismatch");

/* N64 ALSynConfig synthesizer initialization block passed to amCreateAudioMgr. */
typedef struct JfgAudSynConfig {
    u8 reserved_00[0x0C];
    s32 max_fx_busses;
    u32 dma_proc_addr;
    u32 heap_addr;
    s32 output_rate;
    u8 fx_types[4];
    u32 fx_params_addrs[4];
} JfgAudSynConfig;
STATIC_ASSERT(offsetof(JfgAudSynConfig, max_fx_busses) == 0x0C, "JfgAudSynConfig.max_fx_busses offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSynConfig, dma_proc_addr) == 0x10, "JfgAudSynConfig.dma_proc_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSynConfig, heap_addr) == 0x14, "JfgAudSynConfig.heap_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSynConfig, output_rate) == 0x18, "JfgAudSynConfig.output_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSynConfig, fx_types) == 0x1C, "JfgAudSynConfig.fx_types offset mismatch");
STATIC_ASSERT(offsetof(JfgAudSynConfig, fx_params_addrs) == 0x20, "JfgAudSynConfig.fx_params_addrs offset mismatch");

/* 264-byte (0x108) custom reverb/FX parameter block copied from gEngineDataVar_33. */
typedef struct JfgAudFxParams {
    s32 words[JFG_AUDIO_FX_PARAMS_BYTES / sizeof(s32)];
} JfgAudFxParams;
STATIC_ASSERT(sizeof(JfgAudFxParams) == JFG_AUDIO_FX_PARAMS_BYTES, "JfgAudFxParams must be 0x108 bytes");

/* 20-byte audio DMA cache linked-list node at gEngineStateVar_29 / gEngineStateVar_30. */
typedef struct JfgAudDmaNode {
    u32 next;
    u32 prev;
    u32 rom_addr;
    u32 last_frame;
    u32 ram_buf;
} JfgAudDmaNode;
STATIC_ASSERT(sizeof(JfgAudDmaNode) == 0x14, "JfgAudDmaNode must be 20 bytes");
STATIC_ASSERT(offsetof(JfgAudDmaNode, ram_buf) == 0x10, "JfgAudDmaNode.ram_buf offset mismatch");

/* Audio manager runtime block anchored at gEngineStateVar_19. */
typedef struct JfgAudMgrRuntime {
    u8 thread_and_al[0x280];
    u32 cmd_lists[2];
    u32 orig_cmd_lists[2];
    u8 reserved_290[0x78];
    s16 sample_counts[3];
    u16 reserved_30E;
    u32 sample_bufs[3];
    u32 orig_sample_bufs[3];
} JfgAudMgrRuntime;
STATIC_ASSERT(offsetof(JfgAudMgrRuntime, cmd_lists) == 0x280, "JfgAudMgrRuntime.cmd_lists offset mismatch");
STATIC_ASSERT(offsetof(JfgAudMgrRuntime, orig_cmd_lists) == 0x288, "JfgAudMgrRuntime.orig_cmd_lists offset mismatch");
STATIC_ASSERT(offsetof(JfgAudMgrRuntime, sample_counts) == 0x308, "JfgAudMgrRuntime.sample_counts offset mismatch");
STATIC_ASSERT(offsetof(JfgAudMgrRuntime, sample_bufs) == 0x310, "JfgAudMgrRuntime.sample_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgAudMgrRuntime, orig_sample_bufs) == 0x31C, "JfgAudMgrRuntime.orig_sample_bufs offset mismatch");

/* 36-byte 3D positional audio emitter entry allocated in gEngineStateVar_40. */
typedef struct JfgAudPoint {
    f32 x;
    f32 y;
    f32 z;
    u16 sfx_id;
    u8 max_volume;
    u8 pitch_cents;
    u8 min_volume;
    u8 flags;
    u8 in_range;
    u8 reserved_13;
    s32 max_dist;
    s32 voice_handle;
    u32 reserved_1C;
    u8 falloff_mode;
    u8 priority;
    u8 triggered;
    u8 has_spatial_mod;
} JfgAudPoint;
STATIC_ASSERT(sizeof(JfgAudPoint) == 0x24, "JfgAudPoint must be 36 bytes");
STATIC_ASSERT(offsetof(JfgAudPoint, sfx_id) == 0x0C, "JfgAudPoint.sfx_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, max_volume) == 0x0E, "JfgAudPoint.max_volume offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, pitch_cents) == 0x0F, "JfgAudPoint.pitch_cents offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, min_volume) == 0x10, "JfgAudPoint.min_volume offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, flags) == 0x11, "JfgAudPoint.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, in_range) == 0x12, "JfgAudPoint.in_range offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, max_dist) == 0x14, "JfgAudPoint.max_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, voice_handle) == 0x18, "JfgAudPoint.voice_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, falloff_mode) == 0x20, "JfgAudPoint.falloff_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, priority) == 0x21, "JfgAudPoint.priority offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, triggered) == 0x22, "JfgAudPoint.triggered offset mismatch");
STATIC_ASSERT(offsetof(JfgAudPoint, has_spatial_mod) == 0x23, "JfgAudPoint.has_spatial_mod offset mismatch");

/* 76-byte camera descriptor in the list returned by camGetListPtr. */
typedef struct JfgAudCamEntry {
    u8 reserved_00[0x0C];
    f32 x;
    f32 y;
    f32 z;
    u8 reserved_18[0x34];
} JfgAudCamEntry;
STATIC_ASSERT(sizeof(JfgAudCamEntry) == 0x4C, "JfgAudCamEntry must be 76 bytes");
STATIC_ASSERT(offsetof(JfgAudCamEntry, x) == 0x0C, "JfgAudCamEntry.x offset mismatch");
STATIC_ASSERT(offsetof(JfgAudCamEntry, y) == 0x10, "JfgAudCamEntry.y offset mismatch");
STATIC_ASSERT(offsetof(JfgAudCamEntry, z) == 0x14, "JfgAudCamEntry.z offset mismatch");

/* Zero-cast ABI boundary adapters for game_api.h symbols and signatures. */
static inline OpaquePtr audTuneSeqPlayerOpaque(void) {
    return (OpaquePtr)(uintptr_t)tuneSeqPlayer;
}

static inline OpaquePtr audAmbientSeqPlayerOpaque(void) {
    return (OpaquePtr)ambientSeqPlayer;
}

static inline JfgAudSeqPlayer *audTuneSeqPlayer(void) {
    return (JfgAudSeqPlayer *)(uintptr_t)tuneSeqPlayer;
}

static inline JfgAudSeqPlayer *audAmbientSeqPlayer(void) {
    return (JfgAudSeqPlayer *)(OpaquePtr)ambientSeqPlayer;
}

static inline s32 audTuneSeqPlayerWord(void) {
    return (s32)tuneSeqPlayer;
}

static inline s32 audAmbientSeqPlayerWord(void) {
    return (s32)(uintptr_t)ambientSeqPlayer;
}

static inline const JfgAudSeqIndexEntry *audSeqIndex(void) {
    return (const JfgAudSeqIndexEntry *)(const void *)seqIndex;
}

static inline JfgAudDelayedSnd *audDelayedSndQueue(void) {
    return (JfgAudDelayedSnd *)(void *)&gEngineStateVar_11;
}

static inline s32 *audHandleAddrToPtr(u32 addr) {
    return (s32 *)(uintptr_t)addr;
}

static inline s32 audS32Addr(s32 *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline s32 audS32PtrAddr(s32 *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline const JfgAudSfxIndexEntry *audSfxIndex(void) {
    return (const JfgAudSfxIndexEntry *)(const void *)sfxIndex;
}

static inline OpaquePtr audSfxBankOpaque(void) {
    const JfgAudAlBankWrapper *wrapper = (const JfgAudAlBankWrapper *)(const void *)sfxBankPtr;
    return (OpaquePtr)(uintptr_t)wrapper->bank_file_addr;
}

static inline const JfgAudAlInstrument *audSfxInstrument(void) {
    const JfgAudAlBankFile *bank_file = (const JfgAudAlBankFile *)audSfxBankOpaque();
    return (const JfgAudAlInstrument *)(uintptr_t)bank_file->instrument_addr;
}

static inline const JfgAudAlSound *audAlSoundAt(const JfgAudAlInstrument *inst, s32 one_based_id) {
    return (const JfgAudAlSound *)(uintptr_t)inst->sounds[one_based_id - 1];
}

static inline const JfgAudAlWaveTable *audAlWaveTable(const JfgAudAlSound *snd) {
    return (const JfgAudAlWaveTable *)(uintptr_t)snd->wavetable_addr;
}

static inline s32 *audSndpPlay(
    OpaquePtr bank,
    s16 sfx_num,
    u16 vol,
    u8 pan,
    f32 pitch,
    u8 fx_mix,
    s32 *out_handle
) {
    BytePtr *handle_slot = (BytePtr *)(void *)out_handle;
    return ad_sndp_play(bank, sfx_num, vol, pan, pitch, fx_mix, handle_slot);
}

static inline s32 audF32BitsToS32(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr audS32ToOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline s32 *audS32ToHandlePtr(s32 val) {
    return (s32 *)(uintptr_t)(u32)val;
}

static inline u32 audAddressWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 audAddressSigned(const void *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline s32 *audHeapWordPtr(u32 addr) {
    return (s32 *)(uintptr_t)addr;
}

static inline JfgAudMgrRuntime *audMgrRuntime(void) {
    return (JfgAudMgrRuntime *)(void *)&gEngineStateVar_19;
}

static inline JfgAudDmaNode *audDmaNodePool(void) {
    return (JfgAudDmaNode *)(void *)&gEngineStateVar_29;
}

static inline s32 *audDmaNodeToS32Ptr(JfgAudDmaNode *node) {
    return (s32 *)(void *)node;
}

static inline JfgAudPoint *audPointPool(void) {
    return (JfgAudPoint *)(uintptr_t)(u32)gEngineStateVar_40;
}

static inline u32 *audPointFreeList(void) {
    return (u32 *)(uintptr_t)(u32)gEngineStateVar_42;
}

static inline void audSetPointActiveList(OpaquePtr list_raw) {
    gEngineStateVar_39 = (BytePtr *)list_raw;
}

static inline JfgAudPoint *audActivePointAt(s32 idx) {
    const u32 *slots = (const u32 *)(const void *)gEngineStateVar_39;
    return (JfgAudPoint *)(uintptr_t)slots[idx];
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B19_H */
