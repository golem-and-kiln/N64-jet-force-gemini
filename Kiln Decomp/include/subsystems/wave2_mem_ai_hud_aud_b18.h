#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B18_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B18_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed audio driver, RSP audio command, trig lookup, and Controller Pak PFS
 * structures for ambient_audio_8.c, ambient_audio_8_ops.c, and ambient_audio_ops.c.
 */

#define GS_SNDP_EVENT_FRAME_TICK    0x20
#define GS_SNDP_DEFAULT_FRAME_TIME  0x3E80
#define GS_AL_EVENT_LIST_ITEM_SIZE  0x1C

#define GS_ACMD_ADPCM               0x01000000U
#define GS_ACMD_ENVMIXER            0x03000000U
#define GS_ACMD_LOADBUFF            0x04000000U
#define GS_ACMD_FILTER              0x0B000020U
#define GS_ACMD_RESAMPLE_STATE      0x0E000000U
#define GS_ACMD_SETLOOP             0x0F000000U

#define GS_AL_PAN_STEP_SAMPLES      0xB8
#define GS_AL_PAN_OUT_BYTES         0x170

#define JFG_PFS_INODE_PAGES         128
#define JFG_PFS_MAP_BYTES           256
#define JFG_PFS_BANK_UNSET          0xFFU
#define JFG_PFS_EOF_PAGE            1U
#define JFG_PFS_ERR_CONTRFAIL       3
#define JFG_PFS_ERR_INVALID         5
#define JFG_PFS_ERR_CORRUPT_LIMIT   2

/* 8-byte RSP audio command list word pair (Acmd). */
typedef struct GsAudioCmd {
    u32 word0;
    u32 word1;
} GsAudioCmd;
STATIC_ASSERT(sizeof(GsAudioCmd) == 8, "GsAudioCmd must be 8 bytes");

/* Audio filter buffer descriptor passed to _n_filterBuffer. */
typedef struct GsAlFilterBuffer {
    u8 reserved_00[0x02];
    s16 count;
    u8 reserved_04[0x04];
    u8 state[0x20];
    s32 first;
    s32 dram_bufs[1];
} GsAlFilterBuffer;
STATIC_ASSERT(offsetof(GsAlFilterBuffer, count) == 0x02, "GsAlFilterBuffer.count offset mismatch");
STATIC_ASSERT(offsetof(GsAlFilterBuffer, state) == 0x08, "GsAlFilterBuffer.state offset mismatch");
STATIC_ASSERT(offsetof(GsAlFilterBuffer, first) == 0x28, "GsAlFilterBuffer.first offset mismatch");
STATIC_ASSERT(offsetof(GsAlFilterBuffer, dram_bufs) == 0x2C, "GsAlFilterBuffer.dram_bufs offset mismatch");

/* Triangle-wave LFO modulation state passed to _doModFunc. */
typedef struct GsAlModState {
    u8 reserved_00[0x10];
    f32 rate;
    f32 phase;
    f32 reserved_18;
    f32 depth;
} GsAlModState;
STATIC_ASSERT(offsetof(GsAlModState, rate) == 0x10, "GsAlModState.rate offset mismatch");
STATIC_ASSERT(offsetof(GsAlModState, phase) == 0x14, "GsAlModState.phase offset mismatch");
STATIC_ASSERT(offsetof(GsAlModState, depth) == 0x1C, "GsAlModState.depth offset mismatch");

/* Envelope mixer / voice synthesis state used by audio_helper_20. */
typedef struct GsAlEnvMixerState {
    u8 reserved_00[0x54];
    s32 dram_buf;
    s16 pan;
    s16 vol;
    s16 ltvol;
    s16 rtvol;
    s16 dry_amt;
    s16 wet_amt;
    s16 lratl;
    s16 lratm;
    s16 ltgt;
    s16 rratl;
    s16 rratm;
    s16 rtgt;
    s32 delta;
    s32 seg_end;
    s32 first;
    u8 reserved_7C[0x08];
    s32 motion;
} GsAlEnvMixerState;
STATIC_ASSERT(offsetof(GsAlEnvMixerState, dram_buf) == 0x54, "GsAlEnvMixerState.dram_buf offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, pan) == 0x58, "GsAlEnvMixerState.pan offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, ltvol) == 0x5C, "GsAlEnvMixerState.ltvol offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, lratl) == 0x64, "GsAlEnvMixerState.lratl offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, rratl) == 0x6A, "GsAlEnvMixerState.rratl offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, delta) == 0x70, "GsAlEnvMixerState.delta offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, first) == 0x78, "GsAlEnvMixerState.first offset mismatch");
STATIC_ASSERT(offsetof(GsAlEnvMixerState, motion) == 0x84, "GsAlEnvMixerState.motion offset mismatch");

typedef s32 (*GsAudioDmaProc)(s32 offset, s32 len, s32 arg);

/* ADPCM DMA/decoder state used by audio_helper_23. */
typedef struct GsAlAdpcmLoadState {
    u8 reserved_00[0x0C];
    s32 state_addr;
    s32 loop_addr;
    u8 reserved_14[0x14];
    GsAudioDmaProc dma_cb;
    s32 dma_arg2;
    u8 reserved_30[0x08];
    s32 first;
    s32 dma_offset;
} GsAlAdpcmLoadState;
STATIC_ASSERT(offsetof(GsAlAdpcmLoadState, state_addr) == 0x0C, "GsAlAdpcmLoadState.state_addr offset mismatch");
STATIC_ASSERT(offsetof(GsAlAdpcmLoadState, loop_addr) == 0x10, "GsAlAdpcmLoadState.loop_addr offset mismatch");
STATIC_ASSERT(offsetof(GsAlAdpcmLoadState, dma_cb) == 0x28, "GsAlAdpcmLoadState.dma_cb offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(GsAlAdpcmLoadState, dma_arg2) == 0x2C, "GsAlAdpcmLoadState.dma_arg2 offset mismatch");
STATIC_ASSERT(offsetof(GsAlAdpcmLoadState, first) == 0x38, "GsAlAdpcmLoadState.first offset mismatch");
STATIC_ASSERT(offsetof(GsAlAdpcmLoadState, dma_offset) == 0x3C, "GsAlAdpcmLoadState.dma_offset offset mismatch");
#endif

/* Sound player initialization config passed to gsSndpNew. */
typedef struct GsSndpConfig {
    u32 max_sounds;
    s32 max_events;
    s32 max_voices;
    s32 *heap;
    u16 num_channels;
} GsSndpConfig;
STATIC_ASSERT(offsetof(GsSndpConfig, max_sounds) == 0x00, "GsSndpConfig.max_sounds offset mismatch");
STATIC_ASSERT(offsetof(GsSndpConfig, max_events) == 0x04, "GsSndpConfig.max_events offset mismatch");
STATIC_ASSERT(offsetof(GsSndpConfig, max_voices) == 0x08, "GsSndpConfig.max_voices offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(GsSndpConfig, heap) == 0x0C, "GsSndpConfig.heap offset mismatch");
STATIC_ASSERT(offsetof(GsSndpConfig, num_channels) == 0x10, "GsSndpConfig.num_channels offset mismatch");
#endif

/* 72-byte per-sound state entry in GsSndPlayer. */
typedef struct GsSndState {
    u8 reserved_00[0x40];
    s8 priority;
    u8 reserved_41[0x03];
    u8 state;
    u8 reserved_45[0x03];
} GsSndState;
STATIC_ASSERT(sizeof(GsSndState) == 0x48, "GsSndState must be 72 bytes");
STATIC_ASSERT(offsetof(GsSndState, priority) == 0x40, "GsSndState.priority offset mismatch");
STATIC_ASSERT(offsetof(GsSndState, state) == 0x44, "GsSndState.state offset mismatch");

/* Global sound player instance pointed to by gEngineDataVar_519. */
typedef struct GsSndPlayer {
    OpaquePtr next;
    OpaquePtr client_data;
    OpaquePtr handler;
    s32 samples_left;
    s32 reserved_10;
    u8 evtq[0x18];
    u8 next_event[0x14];
    s32 active_count;
    OpaquePtr snd_states;
    s32 max_voices;
    s32 frame_time;
    s32 next_delta;
    s32 reserved_54;
    s32 voice_limit;
} GsSndPlayer;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(GsSndPlayer, evtq) == 0x14, "GsSndPlayer.evtq offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, next_event) == 0x2C, "GsSndPlayer.next_event offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, active_count) == 0x40, "GsSndPlayer.active_count offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, snd_states) == 0x44, "GsSndPlayer.snd_states offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, max_voices) == 0x48, "GsSndPlayer.max_voices offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, frame_time) == 0x4C, "GsSndPlayer.frame_time offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, next_delta) == 0x50, "GsSndPlayer.next_delta offset mismatch");
STATIC_ASSERT(offsetof(GsSndPlayer, voice_limit) == 0x58, "GsSndPlayer.voice_limit offset mismatch");
#endif

/* N64 libultra OSPfs handle fields accessed by PFS inode helpers. */
typedef struct JfgPfsHandle {
    u8 reserved_00[0x60];
    s32 inode_start_page;
    u8 banks;
    u8 active_bank;
    u8 reserved_66[0x02];
} JfgPfsHandle;
STATIC_ASSERT(sizeof(JfgPfsHandle) == 0x68, "JfgPfsHandle must be 104 bytes");
STATIC_ASSERT(offsetof(JfgPfsHandle, inode_start_page) == 0x60, "JfgPfsHandle.inode_start_page offset mismatch");
STATIC_ASSERT(offsetof(JfgPfsHandle, banks) == 0x64, "JfgPfsHandle.banks offset mismatch");

/* N64 libultra __OSInodeUnit (big-endian bank/page pair). */
typedef struct JfgPfsInodeUnit {
    u8 bank;
    u8 page;
} JfgPfsInodeUnit;
STATIC_ASSERT(sizeof(JfgPfsInodeUnit) == 2, "JfgPfsInodeUnit must be 2 bytes");

/* N64 libultra __OSInode (128 page entries = 256 bytes). */
typedef struct JfgPfsInode {
    JfgPfsInodeUnit inode_page[JFG_PFS_INODE_PAGES];
} JfgPfsInode;
STATIC_ASSERT(sizeof(JfgPfsInode) == 0x100, "JfgPfsInode must be 256 bytes");

/* N64 libultra __OSInodeCache used by corrupted_init and corrupted. */
typedef struct JfgPfsInodeCache {
    JfgPfsInode inode;
    u8 bank;
    u8 map[JFG_PFS_MAP_BYTES];
} JfgPfsInodeCache;
STATIC_ASSERT(offsetof(JfgPfsInodeCache, bank) == 0x100, "JfgPfsInodeCache.bank offset mismatch");
STATIC_ASSERT(offsetof(JfgPfsInodeCache, map) == 0x101, "JfgPfsInodeCache.map offset mismatch");
STATIC_ASSERT(sizeof(JfgPfsInodeCache) == 0x201, "JfgPfsInodeCache must be 513 bytes");

static inline u16 jfgPfsInodeUnitVal(JfgPfsInodeUnit unit) {
    return (u16)(((u16)unit.bank << 8) | (u16)unit.page);
}

static inline GsAudioCmd *audPushCmd(GsAudioCmd *cmd, u32 word0, u32 word1) {
    cmd->word0 = word0;
    cmd->word1 = word1;
    return cmd + 1;
}

static inline s32 audPtrVirtToPhys(const void *ptr) {
    return osVirtualToPhysical((s32)(uintptr_t)ptr, NULL, 0);
}

static inline s32 audEvtqNew(OpaquePtr evtq, OpaquePtr buf, s32 max_events) {
    return n_alEvtqNew(evtq, (s32)(uintptr_t)buf, max_events);
}

static inline s32 audEvtqPostEvent(OpaquePtr evtq, s16 *evt, s32 delta) {
    return n_alEvtqPostEvent((s32)(uintptr_t)evtq, evt, delta);
}

static inline OpaquePtr audSndpHandlerOpaque(void) {
    return (OpaquePtr)&save_helper_1;
}

static inline s32 audPtrToAddr(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline void audInitChannelVolumes(s32 buf_addr, u16 count, s16 default_vol) {
    s16 *volumes = (s16 *)(uintptr_t)(u32)buf_addr;
    u16 idx;

    for (idx = 0; idx < count; idx++) {
        volumes[idx] = default_vol;
    }
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B18_H */
