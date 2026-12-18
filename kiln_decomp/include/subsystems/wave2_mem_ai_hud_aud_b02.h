#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B02_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B02_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/memory.h"

/*
 * Typed structures, constants, and zero-cast adapters for memory/allocator,
 * rumble pak control, and Controller Pak directory operations (batch wave2_mem_ai_hud_aud_b02).
 */

#define JFG_MM_MAIN_REGION_SLOTS       0x640
#define JFG_MM_EXPANSION_OFFSET        0x200000
#define JFG_MM_PANIC_FREE_THRESHOLD    0x14000
#define JFG_MM_CRITICAL_FREE_THRESHOLD 0xC000
#define JFG_MM_RUNLINK_PANIC_MODULE    3

#define JFG_MM_STATE_FREE              0
#define JFG_MM_STATE_ALLOCATED         1
#define JFG_MM_STATE_LOCKED            4

#define JFG_MAX_CONTROLLERS            4
#define JFG_RUMBLE_PRESET_COUNT        3
#define JFG_RUMBLE_FLAG_PRESENT        0x04U
#define JFG_RUMBLE_FLAG_ACTIVE         0x08U
#define JFG_RUMBLE_MODE_SHIFT          4U
#define JFG_RUMBLE_LOW_NIBBLE_MASK     0x0FU
#define JFG_RUMBLE_MODE_IDLE           0U
#define JFG_RUMBLE_MODE_ACTIVE         1U
#define JFG_RUMBLE_MODE_COOLDOWN       2U
#define JFG_RUMBLE_MODE_STOPPING       3U
#define JFG_RUMBLE_MAX_ACTIVE_TICKS    0x78
#define JFG_RUMBLE_PWM_THRESHOLD       0x100
#define JFG_RUMBLE_PWM_STEP            4
#define JFG_RUMBLE_FORCE_START_THRESH  490.0f
#define JFG_RUMBLE_TICKS_PER_SEC       60.0f

#define JFG_PACK_ERR_FILE_EMPTY        5
#define JFG_PACK_ERR_IO                6
#define JFG_PACK_LANG_JAPANESE         4U
#define JFG_PACK_GAME_CODE_JP          0x4E44594AU
#define JFG_PACK_GAME_CODE_US          0x4E445945U
#define JFG_PACK_GAME_CODE_PAL         0x4E445950U
#define JFG_PACK_COMPANY_CODE_RARE     0x3459U
#define JFG_PACK_GAME_NAME_LEN         0x10
#define JFG_PACK_EXT_NAME_LEN          4
#define JFG_PACK_DIR_ALLOC_TAG         0xFF
#define JFG_PACK_ENTRY_EMPTY           0xFFU
#define JFG_PACK_ENTRY_USED            1U

/* 20-byte memory block descriptor inside each memory region's slot table. */
typedef struct JfgMmSlot {
    u32 addr;          /* 0x00 */
    s32 size;          /* 0x04 */
    s16 state;         /* 0x08 */
    s16 prev_idx;      /* 0x0A */
    s16 next_idx;      /* 0x0C */
    s16 free_slot_idx; /* 0x0E */
    u32 tag;           /* 0x10 */
} JfgMmSlot;
STATIC_ASSERT(sizeof(JfgMmSlot) == 0x14, "JfgMmSlot must be 20 bytes");
STATIC_ASSERT(offsetof(JfgMmSlot, addr) == 0x00, "JfgMmSlot.addr offset mismatch");
STATIC_ASSERT(offsetof(JfgMmSlot, size) == 0x04, "JfgMmSlot.size offset mismatch");
STATIC_ASSERT(offsetof(JfgMmSlot, state) == 0x08, "JfgMmSlot.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMmSlot, prev_idx) == 0x0A, "JfgMmSlot.prev_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMmSlot, next_idx) == 0x0C, "JfgMmSlot.next_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMmSlot, free_slot_idx) == 0x0E, "JfgMmSlot.free_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMmSlot, tag) == 0x10, "JfgMmSlot.tag offset mismatch");

/* 16-byte memory region header array rooted at gEngineStateVar_272. */
typedef struct JfgMmRegion {
    s32 max_slots;         /* 0x00 */
    s32 active_slot_count; /* 0x04 */
    JfgMmSlot *slots;      /* 0x08 */
    s32 total_bytes;       /* 0x0C */
} JfgMmRegion;
STATIC_ASSERT(offsetof(JfgMmRegion, max_slots) == 0x00, "JfgMmRegion.max_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgMmRegion, active_slot_count) == 0x04, "JfgMmRegion.active_slot_count offset mismatch");
STATIC_ASSERT(offsetof(JfgMmRegion, slots) == 0x08, "JfgMmRegion.slots offset mismatch");

/* libultra OSPfs handle (104 bytes per controller port) rooted at gEngineStateVar_282. */
typedef struct JfgPfsState {
    u8 raw_bytes[0x68];
} JfgPfsState;
STATIC_ASSERT(sizeof(JfgPfsState) == 0x68, "JfgPfsState must be 104 bytes");

/* libultra OSPfsState file metadata record returned by osPfsFileState. */
typedef struct JfgPfsFileState {
    u32 file_size;       /* 0x00 */
    u32 game_code;       /* 0x04 */
    u16 company_code;    /* 0x08 */
    u8 ext_name[4];      /* 0x0A */
    u8 game_name[16];    /* 0x0E */
    u16 reserved_1E;     /* 0x1E */
} JfgPfsFileState;
STATIC_ASSERT(sizeof(JfgPfsFileState) == 0x20, "JfgPfsFileState must be 32 bytes");
STATIC_ASSERT(offsetof(JfgPfsFileState, file_size) == 0x00, "JfgPfsFileState.file_size offset mismatch");
STATIC_ASSERT(offsetof(JfgPfsFileState, game_code) == 0x04, "JfgPfsFileState.game_code offset mismatch");
STATIC_ASSERT(offsetof(JfgPfsFileState, company_code) == 0x08, "JfgPfsFileState.company_code offset mismatch");
STATIC_ASSERT(offsetof(JfgPfsFileState, ext_name) == 0x0A, "JfgPfsFileState.ext_name offset mismatch");
STATIC_ASSERT(offsetof(JfgPfsFileState, game_name) == 0x0E, "JfgPfsFileState.game_name offset mismatch");

/* 24-byte directory entry string buffer allocated by packDirectory. */
typedef struct JfgPackDirEntry {
    u8 game_name[0x12]; /* 0x00 */
    u8 ext_name[0x06];  /* 0x12 */
} JfgPackDirEntry;
STATIC_ASSERT(sizeof(JfgPackDirEntry) == 0x18, "JfgPackDirEntry must be 24 bytes");
STATIC_ASSERT(offsetof(JfgPackDirEntry, game_name) == 0x00, "JfgPackDirEntry.game_name offset mismatch");
STATIC_ASSERT(offsetof(JfgPackDirEntry, ext_name) == 0x12, "JfgPackDirEntry.ext_name offset mismatch");

/* Per-controller rumble state (10 bytes each) rooted at gEngineStateVar_283. */
typedef struct JfgRumbleChannel {
    u8 flags;         /* 0x00: mode in bits 4..7, present=0x04, active=0x08 */
    s8 stop_retries;  /* 0x01 */
    s16 intensity;    /* 0x02 */
    s16 accumulator;  /* 0x04 */
    s16 timer;        /* 0x06 */
    s16 active_ticks; /* 0x08 */
} JfgRumbleChannel;
STATIC_ASSERT(sizeof(JfgRumbleChannel) == 0x0A, "JfgRumbleChannel must be 10 bytes");
STATIC_ASSERT(offsetof(JfgRumbleChannel, flags) == 0x00, "JfgRumbleChannel.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleChannel, stop_retries) == 0x01, "JfgRumbleChannel.stop_retries offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleChannel, intensity) == 0x02, "JfgRumbleChannel.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleChannel, accumulator) == 0x04, "JfgRumbleChannel.accumulator offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleChannel, timer) == 0x06, "JfgRumbleChannel.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleChannel, active_ticks) == 0x08, "JfgRumbleChannel.active_ticks offset mismatch");

/* Rumble preset table entry (8 bytes each) rooted at gEngineDataVar_265. */
typedef struct JfgRumblePreset {
    s32 strength; /* 0x00 */
    f32 duration; /* 0x04 */
} JfgRumblePreset;
STATIC_ASSERT(sizeof(JfgRumblePreset) == 0x08, "JfgRumblePreset must be 8 bytes");

static inline JfgMmRegion *mmGetRegions(void) {
    OpaquePtr raw = &gEngineStateVar_272;
    return raw;
}

static inline s32 *mmGetFreeStackPtrs(void) {
    return &gEngineStateVar_275;
}

static inline u8 *mmGetFreeStackDelays(void) {
    return &gEngineStateVar_276;
}

static inline s32 *mmGetRegionFreeBytes(void) {
    return &gEngineStateVar_279;
}

static inline s32 mmGetFreeRamBytes(void) {
    /* TODO: game_api.h types FreeRAM as s32 * instead of s32 byte count. */
    return (s32)(intptr_t)FreeRAM;
}

static inline void mmSetFreeRamBytes(s32 bytes) {
    FreeRAM = (s32 *)(intptr_t)bytes;
}

static inline OpaquePtr mmComputeMainHeapEnd(u8 extended) {
    OpaquePtr raw_end = &gMainExtData_427;
    BytePtr base_end = raw_end;
    if (extended != 0U) {
        return base_end + JFG_MM_EXPANSION_OFFSET;
    }
    return base_end;
}

static inline void mmSetHeapEnd(OpaquePtr heap_end) {
    /* TODO: game_api.h types gEngineStateVar_280 as s32 instead of OpaquePtr. */
    gEngineStateVar_280 = (s32)(intptr_t)heap_end;
}

static inline s32 mmPtrDiffBytes(OpaquePtr end_ptr, OpaquePtr start_ptr) {
    const u8 *end_bytes = end_ptr;
    const u8 *start_bytes = start_ptr;
    return (s32)(end_bytes - start_bytes);
}

static inline u32 mmAlignAddr16(OpaquePtr ptr) {
    u32 addr = (u32)(uintptr_t)ptr;
    if ((addr & 0xFU) != 0U) {
        addr = (addr & ~0xFU) + 0x10U;
    }
    return addr;
}

static inline s32 mmOpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr mmS32ToOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline u32 mmOpaqueToU32(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline JfgMmSlot *mmS32PtrToSlots(s32 *ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline s32 *mmSlotsToS32Ptr(JfgMmSlot *slots) {
    OpaquePtr raw = slots;
    return raw;
}

static inline JfgPfsState *packGetPfsStates(void) {
    OpaquePtr raw = &gEngineStateVar_282;
    return raw;
}

static inline s32 packOsPfsFileState(JfgPfsState *pfs, s32 file_no, JfgPfsFileState *out_state) {
    OpaquePtr raw_state = out_state;
    return osPfsFileState(pfs, file_no, raw_state);
}

static inline JfgRumbleChannel *rumbleGetChannels(void) {
    OpaquePtr raw = &gEngineStateVar_283;
    return raw;
}

static inline JfgRumblePreset *rumbleGetPresets(void) {
    OpaquePtr raw = &gEngineDataVar_265;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B02_H */
