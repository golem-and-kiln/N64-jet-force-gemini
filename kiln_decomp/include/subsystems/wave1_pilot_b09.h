#ifndef SUBSYSTEMS_WAVE1_PILOT_B09_H
#define SUBSYSTEMS_WAVE1_PILOT_B09_H

#include <stddef.h>
#include <string.h>
#include "common.h"

/*
 * Typed structures and inline conversion adapters for core/main_loop.c,
 * core/main_loop_ops.c, and core/timers.c (batch wave1_pilot_b09).
 */

#define JFG_AUDIO_DMA_NODE_COUNT 76
#define JFG_AUDIO_DMA_BUF_SIZE 0x280
#define JFG_AUDIO_DMA_POOL_ALLOC_SIZE 0xC3F0
#define JFG_AUDIO_CMD_BUF_HALF_SIZE 0x14DC0
#define JFG_AUDIO_CMD_BUF_ALLOC_SIZE 0x29B80
#define JFG_AUDIO_RING_BUFS 3
#define JFG_AUDIO_CMD_LISTS 2
#define JFG_AUDIO_MAX_SFX_BANKS 4
#define JFG_AUDIO_SLOTS_PER_BANK 3
#define JFG_AUDIO_SAMPLE_THRESH 0x139U
#define JFG_AUDIO_RAMP_MAX 6
#define JFG_AUDIO_FREE_DELAY_FRAMES 12
#define JFG_SEQ_ROM_SECTION 0x34U
#define JFG_SAVE_MAX_CHARS 4
#define JFG_SAVE_MAX_WEAPONS 16
#define JFG_MULTI_MAX_PLAYERS 4
#define JFG_MULTI_POINTS_COUNT 5

typedef enum JfgAudioMsgType {
    JFG_AUDIO_MSG_RETRACE = 1,
    JFG_AUDIO_MSG_PRE_NMI = 4,
    JFG_AUDIO_MSG_STOP = 10
} JfgAudioMsgType;

typedef struct JfgSchedMsg {
    s16 type;
} JfgSchedMsg;

typedef struct JfgSeqFileHeader {
    s16 reserved_00;
    s16 count;
} JfgSeqFileHeader;
STATIC_ASSERT(sizeof(JfgSeqFileHeader) == 4, "JfgSeqFileHeader must be 4 bytes");

typedef struct JfgSeqFileEntry {
    s32 start_offset;
    s32 end_offset;
} JfgSeqFileEntry;
STATIC_ASSERT(sizeof(JfgSeqFileEntry) == 8, "JfgSeqFileEntry must be 8 bytes");

typedef struct JfgSeqIndexEntry {
    u8 volume;
    u8 tempo_bpm;
    u8 reverb;
} JfgSeqIndexEntry;
STATIC_ASSERT(sizeof(JfgSeqIndexEntry) == 3, "JfgSeqIndexEntry must be 3 bytes");

typedef struct JfgAudioDmaNode {
    struct JfgAudioDmaNode *next;
    struct JfgAudioDmaNode *prev;
    u32 rom_addr;
    u32 last_frame;
    OpaquePtr ram_buf;
} JfgAudioDmaNode;

typedef struct JfgAudioDmaCache {
    u8 initialized;
    JfgAudioDmaNode *active_head;
    JfgAudioDmaNode *free_head;
} JfgAudioDmaCache;

typedef struct JfgAudioDmaPool {
    JfgAudioDmaNode nodes[JFG_AUDIO_DMA_NODE_COUNT];
    u8 buffers[JFG_AUDIO_DMA_NODE_COUNT][JFG_AUDIO_DMA_BUF_SIZE];
} JfgAudioDmaPool;

typedef struct JfgAudioCmdBufPair {
    u8 buf[JFG_AUDIO_CMD_LISTS][JFG_AUDIO_CMD_BUF_HALF_SIZE];
} JfgAudioCmdBufPair;
STATIC_ASSERT(sizeof(JfgAudioCmdBufPair) == JFG_AUDIO_CMD_BUF_ALLOC_SIZE, "JfgAudioCmdBufPair size mismatch");

typedef struct JfgOsPiIoMesg {
    u8 bytes[0x18];
} JfgOsPiIoMesg;
STATIC_ASSERT(sizeof(JfgOsPiIoMesg) == 0x18, "JfgOsPiIoMesg must be 24 bytes");

typedef struct JfgAudioMgrState {
    OpaquePtr cmd_lists[JFG_AUDIO_CMD_LISTS];
    OpaquePtr orig_cmd_lists[JFG_AUDIO_CMD_LISTS];
    OpaquePtr highrate_cmd_lists[JFG_AUDIO_CMD_LISTS];
    OpaquePtr task_next;
    u32 task_state;
    u32 task_flags;
    OpaquePtr task_framebuffer;
    u32 ostask_type;
    u32 ostask_flags;
    OpaquePtr ostask_ucode_boot;
    s32 ostask_ucode_boot_size;
    OpaquePtr ostask_ucode;
    s32 ostask_ucode_size;
    OpaquePtr ostask_ucode_data;
    s32 ostask_ucode_data_size;
    OpaquePtr ostask_dram_stack;
    s32 ostask_dram_stack_size;
    OpaquePtr ostask_output_buff;
    OpaquePtr ostask_output_buff_size;
    OpaquePtr ostask_data_ptr;
    s32 ostask_data_size;
    OpaquePtr ostask_yield_data_ptr;
    s32 ostask_yield_data_size;
    OpaquePtr task_msg_q;
    s32 task_msg;
    s32 task_total_time;
    s32 task_reserved_2F4;
    s32 task_reserved_2F8;
    s32 task_reserved_2FC;
    s32 task_reserved_300;
    s32 task_status;
    s16 sample_counts[JFG_AUDIO_RING_BUFS];
    OpaquePtr sample_bufs[JFG_AUDIO_RING_BUFS];
    OpaquePtr orig_sample_bufs[JFG_AUDIO_RING_BUFS];
    OpaquePtr highrate_sample_bufs[JFG_AUDIO_RING_BUFS];
} JfgAudioMgrState;

typedef struct JfgSoundInstance {
    s32 echo_a;
    s32 echo_b;
    s32 echo_c;
    u16 sfx_id;
    u8 reserved_0E[3];
    u8 flags_11;
    u8 reserved_12[6];
    s32 voice_handle;
    s32 *external_handle_ptr;
    u8 reserved_20;
    u8 snd_priority;
    u8 started_flag;
    u8 queue_bank;
} JfgSoundInstance;

typedef struct JfgSoundQueueSlot {
    JfgSoundInstance *snd;
    f32 pitch;
    u8 priority;
    u8 fx_mix;
    s32 pan_word;
} JfgSoundQueueSlot;

typedef struct JfgSoundBankGroup {
    JfgSoundQueueSlot slots[JFG_AUDIO_SLOTS_PER_BANK];
} JfgSoundBankGroup;

typedef struct JfgTitleLevelEntry {
    s16 level_id;
    u16 flag_mask;
} JfgTitleLevelEntry;
STATIC_ASSERT(sizeof(JfgTitleLevelEntry) == 4, "JfgTitleLevelEntry must be 4 bytes");

typedef struct JfgWeaponDef {
    u8 reserved_00[3];
    u8 default_flag;
    u8 reserved_04[0x20];
    s16 max_ammo;
    s16 reserved_26;
    s16 default_ammo;
} JfgWeaponDef;
STATIC_ASSERT(offsetof(JfgWeaponDef, default_flag) == 0x03, "JfgWeaponDef.default_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponDef, max_ammo) == 0x24, "JfgWeaponDef.max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponDef, default_ammo) == 0x28, "JfgWeaponDef.default_ammo offset mismatch");

typedef struct JfgSaveCharacter {
    s16 health;
    s16 capacity_tier;
    u16 level_packed_04;
    s16 char_stat_06;
    s16 char_stat_08;
    u16 weapon_mask;
    s16 head_rot_x;
    s16 head_rot_y;
    s16 head_rot_z;
    s16 aim_angle_12;
    s16 weapon_ammo[JFG_SAVE_MAX_WEAPONS];
    s16 weapon_max_ammo[JFG_SAVE_MAX_WEAPONS];
    u8 weapon_flags[JFG_SAVE_MAX_WEAPONS];
    s16 unlocked_worlds;
    u8 collected_bits[8];
    u8 reserved_6E;
    s8 weapon_count;
    s8 current_weapon;
    u8 reserved_71[3];
    u16 level_packed_74;
} JfgSaveCharacter;
STATIC_ASSERT(sizeof(JfgSaveCharacter) == 0x76, "JfgSaveCharacter must be 0x76 bytes");
STATIC_ASSERT(offsetof(JfgSaveCharacter, level_packed_04) == 0x04, "JfgSaveCharacter.level_packed_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, weapon_mask) == 0x0A, "JfgSaveCharacter.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, weapon_ammo) == 0x14, "JfgSaveCharacter.weapon_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, weapon_max_ammo) == 0x34, "JfgSaveCharacter.weapon_max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, weapon_flags) == 0x54, "JfgSaveCharacter.weapon_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, unlocked_worlds) == 0x64, "JfgSaveCharacter.unlocked_worlds offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, collected_bits) == 0x66, "JfgSaveCharacter.collected_bits offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, weapon_count) == 0x6F, "JfgSaveCharacter.weapon_count offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveCharacter, level_packed_74) == 0x74, "JfgSaveCharacter.level_packed_74 offset mismatch");

typedef struct JfgSaveEntry334 {
    s8 entry_byte_00;
    s8 entry_byte_01;
    s16 entry_half_02;
    s32 entry_flags_04;
} JfgSaveEntry334;
STATIC_ASSERT(sizeof(JfgSaveEntry334) == 8, "JfgSaveEntry334 must be 8 bytes");

typedef struct JfgSaveGame {
    u8 current_char_idx;
    u8 current_level_id;
    s8 current_world_id;
    u8 reserved_03;
    s8 save_flag_04;
    s8 save_flag_05;
    s8 save_val_06;
    u8 reserved_07;
    s8 array_08[0x20];
    s8 array_28[0x08];
    s8 array_30[0x2C];
    s16 array_5C[0x40];
    s16 array_DC[0x40];
    JfgSaveCharacter chars[JFG_SAVE_MAX_CHARS];
    JfgSaveEntry334 entries_334[0x28];
    u32 weapon_shots[JFG_SAVE_MAX_WEAPONS];
    u32 weapon_hits[JFG_SAVE_MAX_WEAPONS];
    u16 weapon_kills[JFG_SAVE_MAX_WEAPONS];
    s32 timer_514;
    s32 timer_518;
    u8 reserved_51C[0x14];
    s16 save_stat_530;
    u8 reserved_532[2];
    s8 quick_weapons[4];
} JfgSaveGame;
STATIC_ASSERT(sizeof(JfgSaveGame) == 0x538, "JfgSaveGame must be 0x538 bytes");
STATIC_ASSERT(offsetof(JfgSaveGame, chars) == 0x15C, "JfgSaveGame.chars offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, entries_334) == 0x334, "JfgSaveGame.entries_334 offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, weapon_shots) == 0x474, "JfgSaveGame.weapon_shots offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, weapon_hits) == 0x4B4, "JfgSaveGame.weapon_hits offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, weapon_kills) == 0x4F4, "JfgSaveGame.weapon_kills offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, timer_514) == 0x514, "JfgSaveGame.timer_514 offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, save_stat_530) == 0x530, "JfgSaveGame.save_stat_530 offset mismatch");
STATIC_ASSERT(offsetof(JfgSaveGame, quick_weapons) == 0x534, "JfgSaveGame.quick_weapons offset mismatch");

typedef struct JfgMultiPlayer {
    s16 kills_p0;
    s16 kills_p1;
    s16 kills_p2;
    s16 kills_p3;
    s16 deaths_p0;
    s16 deaths_p1;
    s16 deaths_p2;
    s16 deaths_p3;
    s16 score;
    u8 character_type;
    u8 lives;
    u8 reserved_14;
    s8 status_flag_15;
    JfgSaveCharacter char_state;
    s8 player_index;
    u8 reserved_8D[3];
    s32 time_score;
    s16 points[JFG_MULTI_POINTS_COUNT];
    u8 reserved_9E[2];
} JfgMultiPlayer;
STATIC_ASSERT(sizeof(JfgMultiPlayer) == 0xA0, "JfgMultiPlayer must be 0xA0 bytes");
STATIC_ASSERT(offsetof(JfgMultiPlayer, char_state) == 0x16, "JfgMultiPlayer.char_state offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiPlayer, player_index) == 0x8C, "JfgMultiPlayer.player_index offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiPlayer, time_score) == 0x90, "JfgMultiPlayer.time_score offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiPlayer, points) == 0x94, "JfgMultiPlayer.points offset mismatch");

/* Zero-cast scalar/address adapters for game_api.h signatures that type pointers as u32/s32. */
static inline OpaquePtr jfgU32ToOpaque(u32 val) {
    return (OpaquePtr)(uintptr_t)val;
}

static inline OpaquePtr jfgS32ToOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline s32 jfgOpaqueToS32(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline s32 jfgPtrDiffBytes(const void *end_ptr, const void *start_ptr) {
    return (s32)((const u8 *)end_ptr - (const u8 *)start_ptr);
}

static inline f32 jfgBitsToF32(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 jfgF32ToS32(f32 val) {
    s32 out = 0;
    memcpy(&out, &val, sizeof(out));
    return out;
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B09_H */
