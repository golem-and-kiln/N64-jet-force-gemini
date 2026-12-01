#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B10_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B10_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed structures, constants, and ABI adapters for level loading,
 * level metadata queries, colour cycling, and region object flags
 * (src/game/level/triggers.c and src/game/level/triggers_5.c).
 */

#define JFG_ROM_FILE_LEVEL_OFFSETS   0x1EU
#define JFG_ROM_FILE_LEVEL_DATA      0x1FU
#define JFG_ROM_FILE_STR_OFFSETS     0x22U
#define JFG_ROM_FILE_STR_DATA        0x23U

#define JFG_LEVEL_MM_TAG             ((s32)0xFFFF00FFU)
#define JFG_LEVEL_NAME_BUF_SIZE      0x20
#define JFG_LEVEL_TYPE_COUNT         16
#define JFG_LEVEL_COLOUR_CYCLE_COUNT 7
#define JFG_LEVEL_FOG_COUNT          4
#define JFG_LEVEL_AMBIENT_SLOTS      3

#define JFG_LEVEL_DEFAULT_FOG_NEAR   0x0384
#define JFG_LEVEL_DEFAULT_FOG_FAR    0x0398

#define JFG_LEVEL_SUMMARY_PACK_SCREEN_MASK 0x07U
#define JFG_LEVEL_SUMMARY_PACK_BLUR_SHIFT  3
#define JFG_LEVEL_SUMMARY_PACK_BLUR_MASK   0x18U
#define JFG_LEVEL_SUMMARY_PACK_GFX_SHIFT   5

#define JFG_MAX_REGION_FLAG_SLOTS    32
#define JFG_REGION_FLAG_BYTES        16
#define JFG_MAX_REGION_OBJECT_ID     0x80

/* 5-byte compact level summary stored in the array at gEngineStateVar_251. */
typedef struct JfgLevelSummary {
    u8 type;
    s8 world;
    u8 region_no;
    u8 packed_flags;
    u8 tune;
} JfgLevelSummary;

STATIC_ASSERT(sizeof(JfgLevelSummary) == 5, "JfgLevelSummary must be 5 bytes");
STATIC_ASSERT(offsetof(JfgLevelSummary, world) == 1, "JfgLevelSummary.world offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelSummary, region_no) == 2, "JfgLevelSummary.region_no offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelSummary, packed_flags) == 3, "JfgLevelSummary.packed_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelSummary, tune) == 4, "JfgLevelSummary.tune offset mismatch");

/* 16-byte runtime colour cycle slot (7 slots at gEngineStateVar_253). */
typedef struct JfgColourCycle {
    s32 step_idx;
    s32 timer;
    u8 rgba[4];
    s32 table_ptr;
} JfgColourCycle;

STATIC_ASSERT(sizeof(JfgColourCycle) == 0x10, "JfgColourCycle must be 16 bytes");
STATIC_ASSERT(offsetof(JfgColourCycle, table_ptr) == 0x0C, "JfgColourCycle.table_ptr offset mismatch");

/* 17-byte per-region object allocation & trigger bitmask block (32 slots at gEngineStateVar_254). */
typedef struct JfgRegionFlags {
    u8 next_object_id;
    u8 flags[JFG_REGION_FLAG_BYTES];
} JfgRegionFlags;

STATIC_ASSERT(sizeof(JfgRegionFlags) == 0x11, "JfgRegionFlags must be 17 bytes");
STATIC_ASSERT(offsetof(JfgRegionFlags, flags) == 0x01, "JfgRegionFlags.flags offset mismatch");

/* 276-byte (0x114) level descriptor header loaded from ROM file 0x1F into gEngineStateVar_247. */
typedef struct JfgLevelHeader {
    u8 reserved_00[0x20];       /* TODO: verify level geometry/header fields 0x00..0x1F */
    s8 world_id;
    u8 reserved_21[0x02];       /* TODO: verify fields 0x21..0x22 */
    s8 gfx_index;
    u8 reserved_24[0x30];       /* TODO: verify fields 0x24..0x53 */
    s16 track_arg_54;
    s16 track_arg_56;
    s16 track_arg_58;
    s16 fog_near;
    s16 fog_far;
    s16 fog_range_param;
    u8 fog_r;
    u8 fog_g;
    u8 fog_b;
    s8 fog_alpha_param;
    u8 reserved_64[0x05];       /* TODO: verify fields 0x64..0x68 */
    s8 sky_tex_flag;
    u8 reserved_6A[0x02];       /* TODO: verify fields 0x6A..0x6B */
    s8 level_type;
    u8 reserved_6D[0x05];       /* TODO: verify fields 0x6D..0x71 */
    u8 tune_id;
    u8 reserved_73;             /* TODO: verify field 0x73 */
    u16 tune_chl_mask;
    u8 reserved_76[0x1C];       /* TODO: verify fields 0x76..0x91 */
    s16 colour_cycle_ids[JFG_LEVEL_COLOUR_CYCLE_COUNT];
    s16 weather_intensity;
    u8 reserved_A2;             /* TODO: verify field 0xA2 */
    u8 weather_type;
    u8 weather_param_A4;
    u8 weather_param_A5;
    s16 weather_vel_x;
    s16 weather_vel_y;
    s16 weather_vel_z;
    s8 fov;
    u8 screen_r;
    u8 screen_g;
    u8 screen_b;
    u8 reserved_B0[0x04];       /* TODO: verify fields 0xB0..0xB3 */
    s32 sky_tex;                /* Texture ID in ROM; overwritten with texLoadTexture handle */
    s16 sky_tex_scroll_x;
    s16 sky_tex_scroll_y;
    s32 mix_cycle_table;        /* Table ID in ROM; overwritten with objGetTable handle */
    u8 reserved_C0[0x02];       /* TODO: verify fields 0xC0..0xC1 */
    s8 init_flag_C2;
    u8 tune_voice_limit;
    u8 reserved_C4[0x04];       /* TODO: verify fields 0xC4..0xC7 */
    s8 blur_effect;
    u8 screen_mode;
    s16 track_arg_CA;
    u8 reserved_CC[0x17];       /* TODO: verify fields 0xCC..0xE2 */
    u8 camera_id;
    s32 obj_table_E4;           /* Table ID in ROM; overwritten with objGetTable handle */
    s16 track_arg_E8;
    u8 reserved_EA[0x0D];       /* TODO: verify fields 0xEA..0xF6 */
    u8 init_flag_F7;
    u8 reserved_F8[0x09];       /* TODO: verify fields 0xF8..0x100 */
    u8 init_timer_101;
    u8 region_no;
    u8 region_slot;
    u8 light_count;
    u8 reserved_105[0x02];      /* TODO: verify fields 0x105..0x106 */
    u8 night_vision;
    s16 ambient_snd_ids[JFG_LEVEL_AMBIENT_SLOTS];
    u8 reserved_10E[0x06];      /* TODO: verify fields 0x10E..0x113 */
} JfgLevelHeader;

STATIC_ASSERT(sizeof(JfgLevelHeader) == 0x114, "JfgLevelHeader must be 0x114 bytes");
STATIC_ASSERT(offsetof(JfgLevelHeader, world_id) == 0x20, "JfgLevelHeader.world_id offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, gfx_index) == 0x23, "JfgLevelHeader.gfx_index offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, track_arg_54) == 0x54, "JfgLevelHeader.track_arg_54 offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, fog_near) == 0x5A, "JfgLevelHeader.fog_near offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, sky_tex_flag) == 0x69, "JfgLevelHeader.sky_tex_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, level_type) == 0x6C, "JfgLevelHeader.level_type offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, tune_id) == 0x72, "JfgLevelHeader.tune_id offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, tune_chl_mask) == 0x74, "JfgLevelHeader.tune_chl_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, colour_cycle_ids) == 0x92, "JfgLevelHeader.colour_cycle_ids offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, weather_intensity) == 0xA0, "JfgLevelHeader.weather_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, fov) == 0xAC, "JfgLevelHeader.fov offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, sky_tex) == 0xB4, "JfgLevelHeader.sky_tex offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, mix_cycle_table) == 0xBC, "JfgLevelHeader.mix_cycle_table offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, tune_voice_limit) == 0xC3, "JfgLevelHeader.tune_voice_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, blur_effect) == 0xC8, "JfgLevelHeader.blur_effect offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, screen_mode) == 0xC9, "JfgLevelHeader.screen_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, track_arg_CA) == 0xCA, "JfgLevelHeader.track_arg_CA offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, camera_id) == 0xE3, "JfgLevelHeader.camera_id offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, obj_table_E4) == 0xE4, "JfgLevelHeader.obj_table_E4 offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, track_arg_E8) == 0xE8, "JfgLevelHeader.track_arg_E8 offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, init_flag_F7) == 0xF7, "JfgLevelHeader.init_flag_F7 offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, init_timer_101) == 0x101, "JfgLevelHeader.init_timer_101 offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, region_no) == 0x102, "JfgLevelHeader.region_no offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, region_slot) == 0x103, "JfgLevelHeader.region_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, light_count) == 0x104, "JfgLevelHeader.light_count offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, night_vision) == 0x107, "JfgLevelHeader.night_vision offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelHeader, ambient_snd_ids) == 0x108, "JfgLevelHeader.ambient_snd_ids offset mismatch");

/* Typed global accessors (zero pointer casts in .c files). */
static inline JfgLevelHeader *lvlGetCurrentLevel(void) {
    OpaquePtr raw = gEngineStateVar_247;
    return raw;
}

static inline void lvlSetCurrentLevel(JfgLevelHeader *level) {
    OpaquePtr raw = level;
    gEngineStateVar_247 = raw;
}

static inline JfgLevelSummary *lvlGetSummaries(void) {
    OpaquePtr raw = gEngineStateVar_251;
    return raw;
}

static inline void lvlSetSummaries(JfgLevelSummary *summaries) {
    OpaquePtr raw = summaries;
    gEngineStateVar_251 = raw;
}

static inline s32 *lvlGetTypeCounts(void) {
    return &gEngineStateVar_252;
}

static inline JfgColourCycle *lvlGetColourCycles(void) {
    OpaquePtr raw = &gEngineStateVar_253;
    return raw;
}

static inline JfgRegionFlags *lvlGetAllRegionFlags(void) {
    OpaquePtr raw = &gEngineStateVar_254;
    return raw;
}

static inline JfgRegionFlags *lvlGetActiveRegionFlags(void) {
    OpaquePtr raw = gEngineDataVar_192;
    return raw;
}

static inline void lvlSetActiveRegionFlags(JfgRegionFlags *region) {
    OpaquePtr raw = region;
    gEngineDataVar_192 = raw;
}

static inline s32 *lvlGetAmbientSndHandles(void) {
    return &gEngineDataVar_190;
}

static inline s16 *lvlGetAmbientSndIds(void) {
    return &gEngineDataVar_191;
}

static inline BytePtr lvlGetNameBuffer(void) {
    OpaquePtr raw = gEngineDataVar_189;
    return raw;
}

static inline s32 *lvlLoadRomTable(u32 file_id) {
    OpaquePtr raw = piRomLoad(file_id);
    return raw;
}

static inline OpaquePtr lvlS32ToOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline s32 lvlOpaqueToS32(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline OpaquePtr lvlByteOffset(BytePtr base, s32 offset_bytes) {
    return base + offset_bytes;
}

/* ABI adapter: binary passes (file_id, dst_buf, section_offset, size);
 * game_api.h types piRomLoadSection(u32, s32, u32 *). */
static inline void lvlPiRomLoadSection(u32 file_id, OpaquePtr dst_buf, u32 section_offset, s32 size) {
    (void)size;
    piRomLoadSection(file_id, (s32)(uintptr_t)dst_buf, (u32 *)(uintptr_t)section_offset);
}

/* ABI adapter: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
static inline void lvlAmSndStop(s32 handle) {
    (void)handle;
    amSndStop();
}

/* ABI adapter: binary passes (track_arg_54, track_arg_58, entry_id, track_arg_56, track_arg_CA, track_arg_E8);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void lvlTrapSetupTrack(
    s16 track_arg_54,
    s16 track_arg_58,
    s32 entry_id,
    s16 track_arg_56,
    s16 track_arg_ca,
    s16 track_arg_e8
) {
    (void)track_arg_56;
    (void)track_arg_ca;
    (void)track_arg_e8;
    TrapDanglingJump(
        (OpaquePtr)(uintptr_t)(s32)track_arg_54,
        (s32 *)(uintptr_t)(s32)track_arg_58,
        (f32)entry_id
    );
}

/* ABI adapter: binary passes ($f12 = 12.0f, $a1 = duration_frames);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void lvlTrapTimedEffect(u32 duration_frames, f32 rate) {
    TrapDanglingJump(NULL, (s32 *)(uintptr_t)duration_frames, rate);
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B10_H */
