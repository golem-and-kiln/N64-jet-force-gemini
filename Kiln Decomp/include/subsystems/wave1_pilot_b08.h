#ifndef SUBSYSTEMS_WAVE1_PILOT_B08_H
#define SUBSYSTEMS_WAVE1_PILOT_B08_H

#include <stddef.h>
#include "common.h"

/* Per-character progression slot inside the gameplay state block (118 bytes). */
typedef struct JfgCharacterProgress {
    u8 pad_00[0x04];
    u16 state_04;
    u8 pad_06[0x6B];
    s8 level_id;
    u8 pad_72[0x04];
} JfgCharacterProgress;

STATIC_ASSERT(sizeof(JfgCharacterProgress) == 0x76, "JfgCharacterProgress must be 118 bytes");
STATIC_ASSERT(offsetof(JfgCharacterProgress, state_04) == 0x04, "JfgCharacterProgress.state_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgCharacterProgress, level_id) == 0x71, "JfgCharacterProgress.level_id offset mismatch");

/* Main gameplay progress and active region state block referenced by gameplay. */
typedef struct JfgGameplayState {
    u8 pad_00;
    s8 current_world;
    s8 current_level;
    u8 pad_03;
    u8 tribals_saved_count;
    u8 tribals_killed_count;
    s8 tribals_remaining_count;
    u8 pad_07[0x29];
    u8 game_flags[0x2C];
    u16 tribal_saved[64];
    u16 tribal_killed[64];
    JfgCharacterProgress characters[4];
    u8 pad_334[0x140];
    u32 region_counters_a[16];
    u32 region_counters_b[16];
    s16 region_shorts_c[16];
    s32 region_word_514;
    u8 pad_518[0x18];
    s16 region_half_530;
} JfgGameplayState;

STATIC_ASSERT(offsetof(JfgGameplayState, current_world) == 0x01, "JfgGameplayState.current_world offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, current_level) == 0x02, "JfgGameplayState.current_level offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, tribals_saved_count) == 0x04, "JfgGameplayState.tribals_saved_count offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, tribals_killed_count) == 0x05, "JfgGameplayState.tribals_killed_count offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, tribals_remaining_count) == 0x06, "JfgGameplayState.tribals_remaining_count offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, game_flags) == 0x30, "JfgGameplayState.game_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, tribal_saved) == 0x5C, "JfgGameplayState.tribal_saved offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, tribal_killed) == 0xDC, "JfgGameplayState.tribal_killed offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, characters) == 0x15C, "JfgGameplayState.characters offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, region_counters_a) == 0x474, "JfgGameplayState.region_counters_a offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, region_counters_b) == 0x4B4, "JfgGameplayState.region_counters_b offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, region_shorts_c) == 0x4F4, "JfgGameplayState.region_shorts_c offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, region_word_514) == 0x514, "JfgGameplayState.region_word_514 offset mismatch");
STATIC_ASSERT(offsetof(JfgGameplayState, region_half_530) == 0x530, "JfgGameplayState.region_half_530 offset mismatch");

/* Persistent 128-byte global unlock/progress bitfield block at globalflags. */
typedef union JfgGlobalFlagsBlock {
    u32 words[32];
    struct {
        u8 pad_00[0x64];
        u32 unlock_bits_64;
        u16 unlock_bits_68;
        u8 unlock_bits_6A;
        u8 unlock_bits_6B;
        u8 pad_6C[0x0D];
        u8 unlock_bits_79;
        u8 pad_7A[0x06];
    } fields;
} JfgGlobalFlagsBlock;

STATIC_ASSERT(sizeof(JfgGlobalFlagsBlock) == 0x80, "JfgGlobalFlagsBlock must be 128 bytes");
STATIC_ASSERT(offsetof(JfgGlobalFlagsBlock, fields.unlock_bits_64) == 0x64, "JfgGlobalFlagsBlock.unlock_bits_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgGlobalFlagsBlock, fields.unlock_bits_68) == 0x68, "JfgGlobalFlagsBlock.unlock_bits_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgGlobalFlagsBlock, fields.unlock_bits_6A) == 0x6A, "JfgGlobalFlagsBlock.unlock_bits_6A offset mismatch");
STATIC_ASSERT(offsetof(JfgGlobalFlagsBlock, fields.unlock_bits_6B) == 0x6B, "JfgGlobalFlagsBlock.unlock_bits_6B offset mismatch");
STATIC_ASSERT(offsetof(JfgGlobalFlagsBlock, fields.unlock_bits_79) == 0x79, "JfgGlobalFlagsBlock.unlock_bits_79 offset mismatch");

/* Queued screen-space Z-buffer visibility check slot (8 entries at gEngineStateVar_255). */
typedef struct JfgZBCheckEntry {
    s16 x;
    s16 y;
    u8 pad_04;
    s8 width;
    s8 height;
    s8 result;
} JfgZBCheckEntry;

STATIC_ASSERT(sizeof(JfgZBCheckEntry) == 8, "JfgZBCheckEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgZBCheckEntry, width) == 0x05, "JfgZBCheckEntry.width offset mismatch");
STATIC_ASSERT(offsetof(JfgZBCheckEntry, height) == 0x06, "JfgZBCheckEntry.height offset mismatch");
STATIC_ASSERT(offsetof(JfgZBCheckEntry, result) == 0x07, "JfgZBCheckEntry.result offset mismatch");

/* Multiplayer/racing player character slot (160-byte stride starting at gEngineStateVar_398). */
typedef struct JfgPlayerConfigSlot {
    u8 character_id;
    u8 pad_01[0x9F];
} JfgPlayerConfigSlot;

STATIC_ASSERT(sizeof(JfgPlayerConfigSlot) == 0xA0, "JfgPlayerConfigSlot must be 160 bytes");

/* Level descriptor header returned by levelGetLevel(). */
typedef struct JfgLevelDesc {
    u8 pad_00[0x103];
    u8 region_slot;
} JfgLevelDesc;

STATIC_ASSERT(offsetof(JfgLevelDesc, region_slot) == 0x103, "JfgLevelDesc.region_slot offset mismatch");

/* game_api.h types gameplay as u32; expose its typed JfgGameplayState pointer cleanly. */
static inline JfgGameplayState *jfgGetGameplay(void) {
    uintptr_t addr = (uintptr_t)gameplay;
    void *raw = (void *)addr;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B08_H */
