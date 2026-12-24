#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B07_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B07_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed track geometry, broadphase bounding, ledge, and ray-intersection
 * structures and ABI adapters for player/player_control_helpers.c and
 * player/player_control_ops.c (batch wave4a_player_b07).
 */

#define JFG_TRACK_KSEG0_BIT            0x80000000U
#define JFG_TRACK_MAX_BLOCKS_AT_XZ     32
#define JFG_TRACK_MAX_CANDIDATES       20
#define JFG_TRACK_HEIGHT_MISS          (-32768.0f)
#define JFG_TRACK_LEDGE_SHIFT          3
#define JFG_TRACK_LEDGE_EDGE_MASK      0x07U
#define JFG_TRACK_LEDGE_UP_SCALE       10.0f
#define JFG_TRACK_LEDGE_MIDPOINT_T     0.5f
#define JFG_TRACK_RAY_FILTER_MASK      0xCE000880U
#define JFG_TRACK_EDGE_FLIP_BIT        0x8000U
#define JFG_TRACK_XZ_LO_MASK           0xFFFFU
#define JFG_TRACK_XZ_HI_MASK           0xFFFF0000U

/* 12-byte 16-bit axis-aligned bounding box for a track block. */
typedef struct JfgTrackBox16 {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgTrackBox16;

STATIC_ASSERT(sizeof(JfgTrackBox16) == 0x0C, "JfgTrackBox16 must be 12 bytes");

/* 10-byte track vertex record. */
typedef struct Wave4aPlayerJfgTrackVertexV2 {
    s16 x;
    s16 y;
    s16 z;
    u8 color[4];
} Wave4aPlayerJfgTrackVertexV2;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackVertexV2) == 0x0A, "JfgTrackVertex must be 10 bytes");

/* 16-byte track triangle record holding 3 batch-relative vertex indices. */
typedef struct Wave4aPlayerJfgTrackTriV2 {
    u8 flags_00;
    u8 vtx_indices[3];
    u8 pad_04[0x0C];
} Wave4aPlayerJfgTrackTriV2;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackTriV2) == 0x10, "JfgTrackTri must be 16 bytes");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackTriV2, vtx_indices) == 0x01, "JfgTrackTri.vtx_indices offset mismatch");

/* 16-byte track batch header; tri_end is batches[i + 1].tri_start (+0x18 from batch i). */
typedef struct Wave4aPlayerJfgTrackBatch {
    u8 surface_idx;
    u8 pad_01[5];
    s16 vtx_start;
    s16 tri_start;
    u16 pad_0A;
    s32 flags;
} Wave4aPlayerJfgTrackBatch;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackBatch) == 0x10, "JfgTrackBatch must be 16 bytes");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBatch, vtx_start) == 0x06, "JfgTrackBatch.vtx_start offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBatch, tri_start) == 0x08, "JfgTrackBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBatch, flags) == 0x0C, "JfgTrackBatch.flags offset mismatch");

/* 8-byte triangle face plane and edge-plane index table entry. */
typedef struct JfgTrackTriPlanes {
    u16 plane_idx;
    u16 edge_planes[3];
} JfgTrackTriPlanes;

STATIC_ASSERT(sizeof(JfgTrackTriPlanes) == 0x08, "JfgTrackTriPlanes must be 8 bytes");

/* 8-byte track surface descriptor entry. */
typedef struct JfgTrackSurfaceEntry {
    u8 pad_00[7];
    u8 attr_07;
} JfgTrackSurfaceEntry;

STATIC_ASSERT(sizeof(JfgTrackSurfaceEntry) == 0x08, "JfgTrackSurfaceEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgTrackSurfaceEntry, attr_07) == 0x07, "JfgTrackSurfaceEntry.attr_07 offset mismatch");

/* 0x48-byte track block geometry and spatial acceleration tables. */
typedef struct Wave4aPlayerJfgTrackBlockV2 {
    Wave4aPlayerJfgTrackVertexV2 *vertices;
    Wave4aPlayerJfgTrackTriV2 *tris;
    u32 pad_08;
    Wave4aPlayerJfgTrackBatch *batches;
    s32 *tri_xz_masks;
    u8 *tri_y_masks;
    JfgTrackTriPlanes *tri_planes;
    Vec4f *planes;
    u8 *tri_flags;
    u32 pad_24;
    s16 num_batches;
    u8 pad_2A[0x1E];
} Wave4aPlayerJfgTrackBlockV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, tris) == 0x04, "JfgTrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, batches) == 0x0C, "JfgTrackBlock.batches offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, tri_xz_masks) == 0x10, "JfgTrackBlock.tri_xz_masks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, tri_y_masks) == 0x14, "JfgTrackBlock.tri_y_masks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, tri_planes) == 0x18, "JfgTrackBlock.tri_planes offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, planes) == 0x1C, "JfgTrackBlock.planes offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, tri_flags) == 0x20, "JfgTrackBlock.tri_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlockV2, num_batches) == 0x28, "JfgTrackBlock.num_batches offset mismatch");
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackBlockV2) == 0x48, "JfgTrackBlock must be 72 bytes");
#endif

/* Root track header referenced by global `track`. */
typedef struct Wave4aPlayerJfgTrack {
    JfgTrackSurfaceEntry *surfaces;
    Wave4aPlayerJfgTrackBlockV2 *blocks;
    JfgTrackBox16 *block_bounds;
    u8 pad_0C[0x0E];
    s16 num_blocks;
} Wave4aPlayerJfgTrack;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrack, blocks) == 0x04, "JfgTrack.blocks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrack, block_bounds) == 0x08, "JfgTrack.block_bounds offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrack, num_blocks) == 0x1A, "JfgTrack.num_blocks offset mismatch");
#endif

/* 32-byte ledge edge query/output record used by trackGetLedgeCrossed and trackGetAdjacentLedge. */
typedef struct JfgTrackLedgeInfo {
    Vec3f v0;
    Vec3f v1;
    f32 edge_t;
    s32 plane_ptr;
} JfgTrackLedgeInfo;

STATIC_ASSERT(sizeof(JfgTrackLedgeInfo) == 0x20, "JfgTrackLedgeInfo must be 32 bytes");
STATIC_ASSERT(offsetof(JfgTrackLedgeInfo, v0) == 0x00, "JfgTrackLedgeInfo.v0 offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLedgeInfo, v1) == 0x0C, "JfgTrackLedgeInfo.v1 offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLedgeInfo, edge_t) == 0x18, "JfgTrackLedgeInfo.edge_t offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLedgeInfo, plane_ptr) == 0x1C, "JfgTrackLedgeInfo.plane_ptr offset mismatch");

/* 44-byte raycast intersection output populated by trackNearestIntersection. */
typedef struct JfgTrackRayHit {
    s32 hit_flags;
    Vec3f hit_pos;
    Vec3f normal;
    f32 plane_w;
    f32 hit_dist;
    s32 surface_flags;
    s32 surface_attr;
} JfgTrackRayHit;

STATIC_ASSERT(sizeof(JfgTrackRayHit) == 0x2C, "JfgTrackRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgTrackRayHit, hit_pos) == 0x04, "JfgTrackRayHit.hit_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackRayHit, normal) == 0x10, "JfgTrackRayHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackRayHit, plane_w) == 0x1C, "JfgTrackRayHit.plane_w offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackRayHit, hit_dist) == 0x20, "JfgTrackRayHit.hit_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackRayHit, surface_flags) == 0x24, "JfgTrackRayHit.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackRayHit, surface_attr) == 0x28, "JfgTrackRayHit.surface_attr offset mismatch");

/* Zero-cast ABI adapters for track globals and game_api.h placeholder types. */
static inline Wave4aPlayerJfgTrack *trackGetGlobalTrack(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline const s32 *trackGetPolylistBlocks(void) {
    OpaquePtr raw = PLlist;
    return raw;
}

static inline const s16 *trackGetPolylistBatches(void) {
    /* TODO: game_api.h types PLgrps as scalar u32 instead of s16 * (or BytePtr *). */
    return (const s16 *)(uintptr_t)PLgrps;
}

static inline const s16 *trackGetPolylistTris(void) {
    OpaquePtr raw = PLpolys;
    return raw;
}

static inline const Wave4aPlayerJfgTrackBlockV2 *trackDecodePolylistBlock(s32 entry_word) {
    u32 block_addr = ((u32)entry_word) | JFG_TRACK_KSEG0_BIT;
    return (const Wave4aPlayerJfgTrackBlockV2 *)(uintptr_t)block_addr;
}

static inline s32 trackPlaneToWord(const Vec4f *plane) {
    return (s32)(uintptr_t)plane;
}

static inline OpaquePtr trackWordToOpaque(s32 addr_word) {
    return (OpaquePtr)(uintptr_t)(u32)addr_word;
}

static inline u32 trackGetXZCompareMask(const JfgTrackBox16 *bounds, s16 min_x, s16 min_z, s16 max_x, s32 max_z) {
    /* TODO: game_api.h mistypes getXZCompareMask return type as f32 instead of s32/u32. */
    OpaquePtr bounds_raw = (OpaquePtr)(uintptr_t)bounds;
    return (u32)(s32)getXZCompareMask(bounds_raw, min_x, min_z, max_x, max_z);
}

static inline u8 trackGetYCompareMask(const JfgTrackBox16 *bounds, s16 min_y, s16 max_y) {
    OpaquePtr bounds_raw = (OpaquePtr)(uintptr_t)bounds;
    return (u8)getYCompareMask(bounds_raw, min_y, max_y);
}

static inline s32 trackMathXZInTri(
    s32 x,
    s32 z,
    const Wave4aPlayerJfgTrackVertexV2 *v0,
    const Wave4aPlayerJfgTrackVertexV2 *v1,
    const Wave4aPlayerJfgTrackVertexV2 *v2
) {
    return mathXZInTri(x, z, (OpaquePtr)(uintptr_t)v0, (OpaquePtr)(uintptr_t)v1, (OpaquePtr)(uintptr_t)v2);
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B07_H */
