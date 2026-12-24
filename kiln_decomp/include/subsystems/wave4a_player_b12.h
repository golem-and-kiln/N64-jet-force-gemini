#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B12_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed track geometry, spatial polylist, and dynamic track lighting
 * structures and ABI adapters for player/player_movement_ops.c
 * (batch wave4a_player_b12).
 */

#define JFG_TRACK_POLY_MARGIN_INIT      100000
#define JFG_TRACK_POLY_BOX_PAD          5
#define JFG_TRACK_MAX_MATCHED_BLOCKS    10
#define JFG_TRACK_POLY_EXCLUDE_DEFAULT  (0x800 | 0x80)

#define JFG_TRACK_MASK_LOW16            0x0000FFFFU
#define JFG_TRACK_MASK_HIGH16           0xFFFF0000U
#define JFG_TRACK_Y_MASK_BITS           0xFFU
#define JFG_TRACK_XZ_MASK_BIT_LIMIT     0x10000U
#define JFG_TRACK_Y_MASK_BIT_LIMIT      0x100U

#define JFG_TRACK_LIGHT_RAMP_COUNT      32
#define JFG_TRACK_LIGHT_PEAK_IDX        31
#define JFG_TRACK_LIGHT_MAX_BLOCKS      128

/* 12-byte 16-bit axis-aligned bounding box for a track block. */
typedef struct JfgTrackBounds16 {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgTrackBounds16;

STATIC_ASSERT(sizeof(JfgTrackBounds16) == 0x0C, "JfgTrackBounds16 must be 12 bytes");

/* 10-byte track vertex with 16-bit position and RGBA8 vertex color. */
typedef struct Wave4aPlayerJfgTrackVertexV4 {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Wave4aPlayerJfgTrackVertexV4;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackVertexV4) == 0x0A, "JfgTrackVertex must be 10 bytes");

/* 8-byte collision triangle entry referenced by PLlist. */
typedef struct Wave4aPlayerJfgTrackTriV4 {
    u8 raw_00[8];
} Wave4aPlayerJfgTrackTriV4;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackTriV4) == 0x08, "JfgTrackTri must be 8 bytes");

/* 16-byte track polygon group descriptor (sentinel entry follows last group). */
typedef struct Wave4aPlayerJfgTrackGroup {
    u8 reserved_00[0x08];
    u16 tri_start;      /* 0x08 */
    u16 reserved_0A;    /* 0x0A */
    s32 flags;          /* 0x0C */
} Wave4aPlayerJfgTrackGroup;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackGroup) == 0x10, "JfgTrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackGroup, tri_start) == 0x08, "JfgTrackGroup.tri_start offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackGroup, flags) == 0x0C, "JfgTrackGroup.flags offset mismatch");

/* Dynamic lighting backing store allocated per track block at block->light_buf. */
typedef struct JfgTrackLightBuf {
    u8 *base_colors;        /* 0x00 */
    u16 *lit_mask_words;    /* 0x04 */
} JfgTrackLightBuf;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackLightBuf, lit_mask_words) == 0x04, "JfgTrackLightBuf.lit_mask_words offset mismatch");
#endif

/* 72-byte (0x48) track block record stored in track->blocks. */
typedef struct Wave4aPlayerJfgTrackBlockV3 {
    Wave4aPlayerJfgTrackVertexV4 *vertices;   /* 0x00 */
    u8 reserved_04[0x08];       /* 0x04..0x0B */
    Wave4aPlayerJfgTrackGroup *groups;      /* 0x0C */
    u32 *tri_xz_masks;          /* 0x10 */
    u8 *tri_y_masks;            /* 0x14 */
    Wave4aPlayerJfgTrackTriV4 *tris;          /* 0x18 */
    u8 reserved_1C[0x08];       /* 0x1C..0x23 */
    s16 vtx_count;              /* 0x24 */
    s16 tri_count;              /* 0x26 */
    u16 group_count;            /* 0x28 */
    u8 reserved_2A[0x08];       /* 0x2A..0x31 */
    u8 lit_flags;               /* 0x32 */
    u8 reserved_33;             /* 0x33 */
    JfgTrackLightBuf *light_buf; /* 0x34 */
    u8 reserved_38[0x10];       /* 0x38..0x47 */
} Wave4aPlayerJfgTrackBlockV3;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, groups) == 0x0C, "JfgTrackBlock.groups offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, tri_xz_masks) == 0x10, "JfgTrackBlock.tri_xz_masks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, tri_y_masks) == 0x14, "JfgTrackBlock.tri_y_masks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, tris) == 0x18, "JfgTrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, vtx_count) == 0x24, "JfgTrackBlock.vtx_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, group_count) == 0x28, "JfgTrackBlock.group_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, lit_flags) == 0x32, "JfgTrackBlock.lit_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV3, light_buf) == 0x34, "JfgTrackBlock.light_buf offset mismatch");
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackBlockV3) == 0x48, "JfgTrackBlock must be 72 bytes");
#endif

/* Loaded level track geometry header pointed to by global `track`. */
typedef struct JfgTrackHeader {
    OpaquePtr textures;             /* 0x00 */
    Wave4aPlayerJfgTrackBlockV3 *blocks;          /* 0x04 */
    JfgTrackBounds16 *block_bounds; /* 0x08 */
    u8 reserved_0C[0x0E];           /* 0x0C..0x19 */
    s16 block_count;                /* 0x1A */
} JfgTrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackHeader, blocks) == 0x04, "JfgTrackHeader.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHeader, block_bounds) == 0x08, "JfgTrackHeader.block_bounds offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHeader, block_count) == 0x1A, "JfgTrackHeader.block_count offset mismatch");
#endif

/* Level header slice containing maximum track polylist capacity (+0xEA). */
typedef struct JfgTrackLevelLimits {
    u8 reserved_00[0xEA];
    s16 max_track_polys;        /* 0xEA */
} JfgTrackLevelLimits;

STATIC_ASSERT(offsetof(JfgTrackLevelLimits, max_track_polys) == 0xEA, "JfgTrackLevelLimits.max_track_polys offset mismatch");

/* 128-byte (0x80) dynamic point light descriptor passed to trackLightAsm. */
typedef struct JfgTrackLight {
    Vec3f pos;                                          /* 0x00 */
    f32 radius;                                         /* 0x0C */
    u32 reserved_10;                                    /* 0x10 */
    f32 radius_sq;                                      /* 0x14 */
    f32 inner_radius_sq;                                /* 0x18 */
    f32 falloff_scale;                                  /* 0x1C */
    u8 color_ramp[JFG_TRACK_LIGHT_RAMP_COUNT][3];       /* 0x20..0x7F */
} JfgTrackLight;

STATIC_ASSERT(offsetof(JfgTrackLight, radius) == 0x0C, "JfgTrackLight.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLight, radius_sq) == 0x14, "JfgTrackLight.radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLight, inner_radius_sq) == 0x18, "JfgTrackLight.inner_radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLight, falloff_scale) == 0x1C, "JfgTrackLight.falloff_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLight, color_ramp) == 0x20, "JfgTrackLight.color_ramp offset mismatch");
STATIC_ASSERT(sizeof(JfgTrackLight) == 0x80, "JfgTrackLight must be 128 bytes");

/* Typed accessors and ABI adapters bridging game_api.h signatures without casts in .c files. */

static inline JfgTrackHeader *trackGetCurrentTrack(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline JfgTrackLevelLimits *trackGetLevelLimits(void) {
    return (JfgTrackLevelLimits *)(uintptr_t)level;
}

static inline s16 *trackGetPolylistGroups(void) {
    return (s16 *)(uintptr_t)PLgrps;
}

static inline u16 *trackGetPolylistTris(void) {
    OpaquePtr raw = PLpolys;
    return raw;
}

/* Polylist entry tagging: N64 clears bit 31 on block pointers so (> 0) distinguishes them from KSEG0 tri pointers. */
static inline BytePtr trackEncodePolylistBlock(Wave4aPlayerJfgTrackBlockV3 *block) {
    uintptr_t addr = (uintptr_t)block;
    return (BytePtr)(addr & 0x7FFFFFFFU);
}

static inline BytePtr trackEncodePolylistTri(Wave4aPlayerJfgTrackTriV4 *tri) {
    OpaquePtr raw = tri;
    return raw;
}

/* TODO: game_api.h types trackMakePolylist arg0 as f32 instead of s32 count. */
static inline s32 trackDecodeSegCount(f32 seg_count_raw) {
    if ((seg_count_raw > 0.0f) && (seg_count_raw < 1.0f)) {
        u32 raw_bits = 0U;
        memcpy(&raw_bits, &seg_count_raw, sizeof(raw_bits));
        return (s32)raw_bits;
    }
    return (s32)seg_count_raw;
}

/* TODO: game_api.h types getXZCompareMask return as f32 instead of u32 bitmask. */
static inline f32 trackPackCompareMaskF32(u32 mask) {
    f32 raw = 0.0f;
    memcpy(&raw, &mask, sizeof(raw));
    return raw;
}

static inline u32 trackQueryXZCompareMask(
    JfgTrackBounds16 *bounds,
    s16 min_x,
    s16 min_z,
    s16 max_x,
    s32 max_z
) {
    f32 raw = getXZCompareMask(bounds, min_x, min_z, max_x, max_z);
    u32 mask = 0U;
    memcpy(&mask, &raw, sizeof(mask));
    return mask;
}

static inline void trackCallHitMakePolylist(
    Vec3f *box_min,
    Vec3f *box_max,
    s32 exclude_flags,
    s32 include_flags,
    OpaquePtr ignore_obj
) {
    hitMakePolylist(box_min, box_max, exclude_flags, include_flags, (s32)(intptr_t)ignore_obj);
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B12_H */
