#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B11_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B11_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed weather, particle, VI buffer, and texture-cache structures and ABI
 * adapters for render/lighting.c, render/lighting_ops.c, and render/models.c
 * (batch wave3b_menu_render_b11).
 */

/* Display list command encodings used by snow and rain splash rendering. */
#define JFG_GFX_CMD_MTX_NOPUSH       0x01000040U
#define JFG_GFX_CMD_VTX_BASE         0x04000000U
#define JFG_GFX_CMD_TRI_BASE         0x05000000U
#define JFG_GFX_CMD_SETPRIMCOLOR     0xFA000000U
#define JFG_GFX_CMD_SETENVCOLOR      0xFB000000U
#define JFG_GFX_RAIN_QUAD_TRI_CMD    0x05110020U
#define JFG_GFX_SNOW_PRIM_COLOR      0xE0F0FFA0U
#define JFG_GFX_SNOW_ENV_COLOR       0x4080FF00U
#define JFG_GFX_RAIN_ENV_COLOR       0xFFFFFF00U
#define JFG_GFX_RAIN_RIPPLE_COLOR    0xC0E0FFFFU
#define JFG_GFX_COLOR_WHITE          0xFFFFFFFFU
#define JFG_RAIN_QUAD_TRI_DATA_PHYS  0x000A5CD8U

#define JFG_GFX_VTX_CMD(vtx_count, phys_addr) \
    (JFG_GFX_CMD_VTX_BASE | \
     ((((((u32)(vtx_count) * 8U) | ((u32)(phys_addr) & 6U)) & 0xFFU) << 16)) | \
     (((u32)(vtx_count) * 10U + 8U) & 0xFFFFU))

#define JFG_GFX_TRI_CMD(quad_count) \
    (JFG_GFX_CMD_TRI_BASE | \
     ((((((u32)((quad_count) - 1) * 16U) | 1U) & 0xFFU) << 16)) | \
     (((u32)(quad_count) * 16U) & 0xFFFFU))

/* Rain, snow, weather, and texture-cache constants. */
#define JFG_RAIN_MAX_DROPS           16
#define JFG_RAIN_DROP_SPRITE_ID      0x4A
#define JFG_RAIN_RIPPLE_TEX_ID       0x1AC
#define JFG_RAIN_DROP_LIFETIME       4.0f
#define JFG_RAIN_DROP_STATE_NONE     0
#define JFG_RAIN_DROP_STATE_SPLASH   1
#define JFG_RAIN_DROP_STATE_RIPPLE   2
#define JFG_RAIN_SPAWN_THRESHOLD     0x4001
#define JFG_RAIN_THUNDER_THRESHOLD   0xC001
#define JFG_RAIN_LIGHTNING_THRESHOLD 0x8001
#define JFG_RAIN_SFX_AMBIENT         4
#define JFG_RAIN_SFX_THUNDER         6
#define JFG_RAIN_SFX_LIGHTNING       7
#define JFG_RAIN_OVERLAY_PARAM       0x2BC
#define JFG_WEATHER_FIXED_INV        0.0000152587890625f
#define JFG_WEATHER_FIXED_SCALE      65536.0f
#define JFG_PART_LIST_COUNT          5
#define JFG_PART_LIB_ROM_FILE        0x3C
#define JFG_PART_TYPE_MASK           0xC000
#define JFG_PART_TYPE_MODEL          0x0000
#define JFG_PART_TYPE_SPRITE         0x8000
#define JFG_PART_TYPE_TEX            0xC000
#define JFG_TEX_ROM_TABLE_MAIN       3
#define JFG_TEX_ROM_TABLE_ALT        1
#define JFG_TEX_ROM_ANIM_TABLE       0x16
#define JFG_TEX_ROM_FILE_MAIN        2
#define JFG_TEX_ROM_FILE_ALT         0
#define JFG_TEX_ALT_BANK_BIT         0x8000U
#define JFG_TEX_INDEX_MASK           0x7FFFU
#define JFG_TEX_ALLOC_TAG            0xFF00FFFF
#define JFG_TEX_HEADER_SIZE          0x28
#define JFG_TEX_EXTRA_ALLOC          0x90
#define JFG_TEX_COMP_SLACK           0x20
#define JFG_TEX_MAX_ACTIVE_COUNT     0x2BD
#define JFG_TEX_MAX_STATE_COUNT      0x280

/* 10-byte vertex record used by snow and rain-ripple display lists. */
typedef struct JfgWeatherVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgWeatherVtx;
STATIC_ASSERT(sizeof(JfgWeatherVtx) == 0x0A, "JfgWeatherVtx must be 10 bytes");

/* 16-byte snow particle position entry in gEngineDataVar_354. */
typedef struct JfgSnowParticle {
    s32 x;
    s32 y;
    s32 z;
    u8 reserved_0C[4];
} JfgSnowParticle;
STATIC_ASSERT(sizeof(JfgSnowParticle) == 0x10, "JfgSnowParticle must be 16 bytes");

/* 44-byte snow wrapping & bounding-box configuration block at gEngineDataVar_355. */
typedef struct JfgSnowConfig {
    u32 buffer_word;    /* 0x00 */
    s32 count;          /* 0x04 */
    u32 tex_word;       /* 0x08 (gEngineDataVar_356) */
    s32 origin_x;       /* 0x0C */
    s32 origin_y;       /* 0x10 */
    s32 origin_z;       /* 0x14 */
    s32 mask_x;         /* 0x18 */
    s32 mask_y;         /* 0x1C */
    s32 mask_z;         /* 0x20 */
    s16 half_width;     /* 0x24 */
    s16 half_height;    /* 0x26 */
    s32 reserved_28;    /* 0x28 */
} JfgSnowConfig;
STATIC_ASSERT(offsetof(JfgSnowConfig, origin_x) == 0x0C, "JfgSnowConfig.origin_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSnowConfig, mask_x) == 0x18, "JfgSnowConfig.mask_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSnowConfig, half_width) == 0x24, "JfgSnowConfig.half_width offset mismatch");
STATIC_ASSERT(sizeof(JfgSnowConfig) == 0x2C, "JfgSnowConfig must be 44 bytes");

/* 44-byte active rain drop / ripple record in gEngineDataVar_364[16]. */
typedef struct JfgRainDrop {
    u8 reserved_00[6];
    s16 state;          /* 0x06 */
    u8 reserved_08[4];
    Vec3f pos;          /* 0x0C..0x17 */
    s16 alpha;          /* 0x18 */
    u8 reserved_1A[0x0E];
    f32 age;            /* 0x28 */
} JfgRainDrop;
STATIC_ASSERT(offsetof(JfgRainDrop, state) == 0x06, "JfgRainDrop.state offset mismatch");
STATIC_ASSERT(offsetof(JfgRainDrop, pos) == 0x0C, "JfgRainDrop.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgRainDrop, alpha) == 0x18, "JfgRainDrop.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgRainDrop, age) == 0x28, "JfgRainDrop.age offset mismatch");
STATIC_ASSERT(sizeof(JfgRainDrop) == 0x2C, "JfgRainDrop must be 44 bytes");

/* 64-byte weather wind & density interpolation block at gEngineStateVar_451. */
typedef struct JfgWeatherWindState {
    s32 density;
    s32 density_step;
    s32 density_target;
    s32 wind_x;
    s32 wind_x_step;
    s32 wind_x_target;
    s32 wind_y;
    s32 wind_y_step;
    s32 wind_y_target;
    s32 wind_z;
    s32 wind_z_step;
    s32 wind_z_target;
    s32 near_t;
    s32 near_step;
    s32 near_target;
    s32 timer;
} JfgWeatherWindState;
STATIC_ASSERT(offsetof(JfgWeatherWindState, wind_x) == 0x0C, "JfgWeatherWindState.wind_x offset mismatch");
STATIC_ASSERT(offsetof(JfgWeatherWindState, wind_y) == 0x18, "JfgWeatherWindState.wind_y offset mismatch");
STATIC_ASSERT(offsetof(JfgWeatherWindState, wind_z) == 0x24, "JfgWeatherWindState.wind_z offset mismatch");
STATIC_ASSERT(sizeof(JfgWeatherWindState) == 0x40, "JfgWeatherWindState must be 64 bytes");

/* 8-byte snow Z-clipping range block at gEngineStateVar_452. */
typedef struct JfgSnowClipBounds {
    s16 max_z;
    s16 min_z_range;
    s32 min_z;
} JfgSnowClipBounds;
STATIC_ASSERT(sizeof(JfgSnowClipBounds) == 0x08, "JfgSnowClipBounds must be 8 bytes");

/* Camera header slice returned by camGetPtr() and cached in gEngineStateVar_460. */
typedef struct JfgWeatherCam {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
} JfgWeatherCam;
STATIC_ASSERT(offsetof(JfgWeatherCam, pos) == 0x0C, "JfgWeatherCam.pos offset mismatch");

/* Level descriptor slice returned by levelGetLevel(). */
typedef struct JfgWeatherLevelDesc {
    u8 reserved_00[0xA2];
    u8 weather_flags;
} JfgWeatherLevelDesc;
STATIC_ASSERT(offsetof(JfgWeatherLevelDesc, weather_flags) == 0xA2, "JfgWeatherLevelDesc.weather_flags offset mismatch");

/* Track ground-probe result returned via trackGetHeights(). */
typedef struct JfgTrackHeightHit {
    f32 height;
    u8 reserved_04[0x0F];
    s8 surface_type;
} JfgTrackHeightHit;
STATIC_ASSERT(offsetof(JfgTrackHeightHit, surface_type) == 0x13, "JfgTrackHeightHit.surface_type offset mismatch");

/* Line-effect entry (stride 0x148) stored in lines[maxlines]. */
typedef struct JfgPartLineEffect {
    u8 reserved_00[0x124];
    u8 has_texture;
    u8 reserved_125[3];
    OpaquePtr texture;
    u8 reserved_12C[0x1C];
} JfgPartLineEffect;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartLineEffect, has_texture) == 0x124, "JfgPartLineEffect.has_texture offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineEffect, texture) == 0x128, "JfgPartLineEffect.texture offset mismatch");
STATIC_ASSERT(sizeof(JfgPartLineEffect) == 0x148, "JfgPartLineEffect must be 328 bytes");
#endif

/* Point-stream entry (stride 0xC0) stored in pointstreams[maxpointstreams]. */
typedef struct JfgPartPointStream {
    u8 reserved_00[0xA4];
    u8 has_texture;
    u8 reserved_A5[0x13];
    OpaquePtr texture;
    u8 reserved_BC[4];
} JfgPartPointStream;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartPointStream, has_texture) == 0xA4, "JfgPartPointStream.has_texture offset mismatch");
STATIC_ASSERT(offsetof(JfgPartPointStream, texture) == 0xB8, "JfgPartPointStream.texture offset mismatch");
STATIC_ASSERT(sizeof(JfgPartPointStream) == 0xC0, "JfgPartPointStream must be 192 bytes");
#endif

/* Shared particle vertex buffer header at partvertices. */
typedef struct JfgPartVerticesState {
    OpaquePtr buffer;
    s32 count;
} JfgPartVerticesState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPartVerticesState) == 0x08, "JfgPartVerticesState must be 8 bytes");
#endif

/* Active particle item (stride 0x78) inside JfgParticleList. */
typedef struct JfgParticleEntry {
    u8 reserved_00[0x2C];
    s16 kind;
    u8 reserved_2E[0x1E];
    OpaquePtr resource;
    u8 reserved_50[0x28];
} JfgParticleEntry;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgParticleEntry, kind) == 0x2C, "JfgParticleEntry.kind offset mismatch");
STATIC_ASSERT(offsetof(JfgParticleEntry, resource) == 0x4C, "JfgParticleEntry.resource offset mismatch");
STATIC_ASSERT(sizeof(JfgParticleEntry) == 0x78, "JfgParticleEntry must be 120 bytes");
#endif

/* Particle list header freed by render_helper_24. */
typedef struct JfgParticleList {
    u8 reserved_00[0x14];
    JfgParticleEntry *entries;
    s32 count;
} JfgParticleList;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgParticleList, entries) == 0x14, "JfgParticleList.entries offset mismatch");
STATIC_ASSERT(offsetof(JfgParticleList, count) == 0x18, "JfgParticleList.count offset mismatch");
#endif

/* 8-byte texture cache slot in gEngineStateVar_370. */
typedef struct JfgTexCacheEntry {
    s32 tex_id;
    OpaquePtr tex_ptr;
} JfgTexCacheEntry;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTexCacheEntry) == 0x08, "JfgTexCacheEntry must be 8 bytes");
#endif

/* Texture header (0x20 header + pixel payload, 0x28 staging buffer at gEngineStateVar_385). */
typedef struct JfgTexHeader {
    u8 reserved_00[8];
    u16 ref_count;
    u8 reserved_0A[8];
    u16 frame_count;
    u8 reserved_14[2];
    s16 frame_size;
    u8 reserved_18;
    u8 is_compressed;
    u8 reserved_1A[6];
    u8 data[8];
} JfgTexHeader;
STATIC_ASSERT(offsetof(JfgTexHeader, ref_count) == 0x08, "JfgTexHeader.ref_count offset mismatch");
STATIC_ASSERT(offsetof(JfgTexHeader, frame_count) == 0x12, "JfgTexHeader.frame_count offset mismatch");
STATIC_ASSERT(offsetof(JfgTexHeader, frame_size) == 0x16, "JfgTexHeader.frame_size offset mismatch");
STATIC_ASSERT(offsetof(JfgTexHeader, is_compressed) == 0x19, "JfgTexHeader.is_compressed offset mismatch");
STATIC_ASSERT(offsetof(JfgTexHeader, data) == 0x20, "JfgTexHeader.data offset mismatch");
STATIC_ASSERT(sizeof(JfgTexHeader) == 0x28, "JfgTexHeader must be 40 bytes");

/* Zero-cast ABI adapters for globals, pointers, and runlink/OS/audio signatures. */
static inline JfgSnowConfig *jfgGetSnowConfig(void) {
    OpaquePtr raw = &gEngineDataVar_355;
    return raw;
}

static inline JfgSnowParticle *jfgGetSnowParticles(void) {
    OpaquePtr raw = gEngineDataVar_354;
    return raw;
}

static inline s16 *jfgGetSnowIndices(void) {
    OpaquePtr raw = gEngineDataVar_360;
    return raw;
}

static inline JfgRainDrop *jfgGetRainDrops(void) {
    OpaquePtr raw = &gEngineDataVar_364;
    return raw;
}

static inline JfgWeatherWindState *jfgGetWeatherWindState(void) {
    OpaquePtr raw = &gEngineStateVar_451;
    return raw;
}

static inline JfgSnowClipBounds *jfgGetSnowClipBounds(void) {
    OpaquePtr raw = &gEngineStateVar_452;
    return raw;
}

static inline const s32 *jfgGetSnowTexIds(void) {
    return (const s32 *)(uintptr_t)gEngineDataVar_362;
}

static inline BytePtr jfgGetClearScreenDesc(void) {
    OpaquePtr raw = &gEngineDataVar_388;
    return raw;
}

static inline JfgWeatherLevelDesc *jfgGetWeatherLevelDesc(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgObject *jfgGetPlayerObj(s32 player_idx) {
    return (JfgObject *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline f32 jfgReadFirstHitHeight(BytePtr hit_ptr_table) {
    OpaquePtr raw = hit_ptr_table;
    const f32 *const *ptrs = raw;
    return ptrs[0][0];
}

static inline JfgTrackHeightHit *jfgGetFirstTrackHit(BytePtr hit_ptr_table) {
    OpaquePtr raw = hit_ptr_table;
    JfgTrackHeightHit *const *ptrs = raw;
    return ptrs[0];
}

static inline const s16 *jfgLoadPartLibTable(void) {
    OpaquePtr raw = piRomLoad(JFG_PART_LIB_ROM_FILE);
    return raw;
}

static inline OpaquePtr jfgWordToOpaque(s32 word_val) {
    return (OpaquePtr)(uintptr_t)(u32)word_val;
}

static inline s32 jfgOpaqueToWord(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline u32 jfgKseg0ToPhys(OpaquePtr ptr) {
    return ((u32)(uintptr_t)ptr) & 0x1FFFFFFFU;
}

static inline JfgGfxCommand *jfgGfxCursorFromWord(u32 word_addr) {
    return (JfgGfxCommand *)(uintptr_t)word_addr;
}

static inline u32 jfgGfxWordFromCursor(const JfgGfxCommand *dl) {
    return (u32)(uintptr_t)dl;
}

static inline BytePtr *jfgGfxCursorAddr(u32 *dl_word_var) {
    OpaquePtr raw = dl_word_var;
    return raw;
}

static inline JfgWeatherVtx *jfgVtxCursorFromWord(u32 word_addr) {
    return (JfgWeatherVtx *)(uintptr_t)word_addr;
}

static inline u32 jfgVtxWordFromCursor(const JfgWeatherVtx *vtx) {
    return (u32)(uintptr_t)vtx;
}

static inline JfgWeatherVtx *jfgVtxCursorFromOpaque(OpaquePtr ptr) {
    return ptr;
}

static inline void jfgEmitRainInitOverlay(s32 range_val) {
    /* TODO: overlay runlink callback takes (unused, 0x2BC, 0x2BC, 0x2BC, ...); game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(intptr_t)range_val, (s32 *)(intptr_t)range_val, (f32)range_val);
}

static inline void jfgEmitRainTickOverlay(f32 wind_x, f32 wind_y, f32 wind_z, s32 delta_frames) {
    /* TODO: binary passes (wind_x, wind_y, wind_z, delta_frames) to overlay stub; game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    u32 x_bits = 0U;
    u32 z_bits = 0U;
    (void)delta_frames;
    memcpy(&x_bits, &wind_x, sizeof(x_bits));
    memcpy(&z_bits, &wind_z, sizeof(z_bits));
    TrapDanglingJump((OpaquePtr)(uintptr_t)x_bits, (s32 *)(uintptr_t)z_bits, wind_y);
}

static inline void jfgSndSetXYZPos(s32 handle, Vec3f pos) {
    /* TODO: binary passes (handle, f32 x, f32 y, f32 z); game_api.h types amSndSetXYZ(OpaquePtr, f32, f32, f32). */
    amSndSetXYZ((OpaquePtr)(intptr_t)handle, pos.x, pos.y, pos.z);
}

static inline void jfgSndPlayXYZPos(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, handle_out);
}

static inline OpaquePtr *jfgGetPartGraphicsArray(void) {
    OpaquePtr raw = partgraphics;
    return raw;
}

static inline BytePtr *jfgGetPartListTable(void) {
    OpaquePtr raw = &partlists;
    return raw;
}

static inline JfgPartLineEffect *jfgGetLinesArray(void) {
    OpaquePtr raw = lines;
    return raw;
}

static inline JfgPartPointStream *jfgGetPointStreamsArray(void) {
    OpaquePtr raw = pointstreams;
    return raw;
}

static inline JfgPartVerticesState *jfgGetPartVerticesState(void) {
    OpaquePtr raw = &partvertices;
    return raw;
}

static inline JfgParticleList *jfgPartListFromBytePtr(BytePtr list_bytes) {
    OpaquePtr raw = list_bytes;
    return raw;
}

static inline s32 **jfgGetScreenBufferArray(void) {
    OpaquePtr raw = &gEngineDataVar_314;
    return raw;
}

static inline s32 *jfgScreenPtrFromWord(s32 addr_word) {
    return (s32 *)(uintptr_t)(u32)addr_word;
}

static inline s32 jfgScreenWordFromPtr(const s32 *screen_ptr) {
    return (s32)(intptr_t)screen_ptr;
}

static inline u32 **jfgGetTexTables(void) {
    OpaquePtr raw = &gEngineStateVar_369;
    return raw;
}

static inline s32 *jfgGetTexTableCounts(void) {
    OpaquePtr raw = &gEngineStateVar_373;
    return raw;
}

static inline JfgTexCacheEntry *jfgGetTexCache(void) {
    return gEngineStateVar_370;
}

static inline OpaquePtr jfgTexInvalidSlotPtr(void) {
    return (OpaquePtr)(intptr_t)-1;
}

static inline OpaquePtr jfgTexPtrFromWord(s32 addr_word) {
    return (OpaquePtr)(uintptr_t)(u32)addr_word;
}

static inline void jfgTexRomLoadSection(u32 file_id, OpaquePtr dst_buf, u32 rom_offset, s32 size_bytes) {
    /* TODO: binary passes (file_id, dst_buf, rom_offset, size_bytes); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    (void)size_bytes;
    piRomLoadSection(file_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline OpaquePtr jfgTexAlloc(s32 size_bytes, u32 addr_word, s32 color_tag) {
    if (addr_word != 0U) {
        return (OpaquePtr)(uintptr_t)mmAllocAtAddr(size_bytes, addr_word, color_tag);
    }
    return mmAlloc2(size_bytes, color_tag);
}

static inline BytePtr jfgTexAlignStagingBuf(BytePtr tex_buf, s32 alloc_size, s32 rom_size) {
    uintptr_t raw = (uintptr_t)(tex_buf + alloc_size - rom_size);
    return (BytePtr)(raw & ~(uintptr_t)0x0FU);
}

static inline void jfgTexRzipUncompress(BytePtr src_buf, BytePtr dst_buf) {
    rzipUncompress((s32)(intptr_t)src_buf, (s32)(intptr_t)dst_buf);
}

static inline OpaquePtr jfgTexAlign16Ptr(BytePtr end_ptr) {
    return (OpaquePtr)(uintptr_t)mmAlign16((s32)(intptr_t)end_ptr);
}

static inline JfgGfxCommand *jfgGfxCursorFromBytePtr(BytePtr dl_bytes) {
    OpaquePtr raw = dl_bytes;
    return raw;
}

static inline BytePtr jfgBytePtrFromGfxCursor(JfgGfxCommand *dl) {
    OpaquePtr raw = dl;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B11_H */
