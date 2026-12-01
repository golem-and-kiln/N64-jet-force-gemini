#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B06_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B06_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"

/* Forward declarations for functions defined in game_api.h (included before this header). */
struct JfgBspTempNode;
struct JfgBspNode;
struct JfgLevelRegion;

/* 2D region polygon vertex (4 bytes). */
typedef struct JfgRegionVertex {
    s16 x;
    s16 y;
} JfgRegionVertex;

STATIC_ASSERT(sizeof(JfgRegionVertex) == 0x04, "JfgRegionVertex must be 4 bytes");
STATIC_ASSERT(offsetof(JfgRegionVertex, x) == 0x00, "JfgRegionVertex.x offset mismatch");
STATIC_ASSERT(offsetof(JfgRegionVertex, y) == 0x02, "JfgRegionVertex.y offset mismatch");

/* 2D edge segment used during BSP construction and stored in final BSP leaf ranges (20 bytes). */
typedef struct JfgBspEdge {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    u8 vertex_idx;
    u8 region_idx;
    u16 pad_12;
} JfgBspEdge;

STATIC_ASSERT(sizeof(JfgBspEdge) == 0x14, "JfgBspEdge must be 20 bytes");
STATIC_ASSERT(offsetof(JfgBspEdge, x1) == 0x00, "JfgBspEdge.x1 offset mismatch");
STATIC_ASSERT(offsetof(JfgBspEdge, y1) == 0x04, "JfgBspEdge.y1 offset mismatch");
STATIC_ASSERT(offsetof(JfgBspEdge, x2) == 0x08, "JfgBspEdge.x2 offset mismatch");
STATIC_ASSERT(offsetof(JfgBspEdge, y2) == 0x0C, "JfgBspEdge.y2 offset mismatch");
STATIC_ASSERT(offsetof(JfgBspEdge, vertex_idx) == 0x10, "JfgBspEdge.vertex_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBspEdge, region_idx) == 0x11, "JfgBspEdge.region_idx offset mismatch");

/* Candidate split-plane evaluation entry used by createbspfromregion_step_7 (20 bytes). */
typedef struct JfgBspSplitCandidate {
    f32 slope;
    f32 intercept;
    s32 edge_idx;
    s16 above_count;
    s16 below_count;
    u16 split_count;
    u16 pad_12;
} JfgBspSplitCandidate;

STATIC_ASSERT(sizeof(JfgBspSplitCandidate) == 0x14, "JfgBspSplitCandidate must be 20 bytes");
STATIC_ASSERT(offsetof(JfgBspSplitCandidate, slope) == 0x00, "JfgBspSplitCandidate.slope offset mismatch");
STATIC_ASSERT(offsetof(JfgBspSplitCandidate, intercept) == 0x04, "JfgBspSplitCandidate.intercept offset mismatch");
STATIC_ASSERT(offsetof(JfgBspSplitCandidate, edge_idx) == 0x08, "JfgBspSplitCandidate.edge_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBspSplitCandidate, above_count) == 0x0C, "JfgBspSplitCandidate.above_count offset mismatch");
STATIC_ASSERT(offsetof(JfgBspSplitCandidate, below_count) == 0x0E, "JfgBspSplitCandidate.below_count offset mismatch");
STATIC_ASSERT(offsetof(JfgBspSplitCandidate, split_count) == 0x10, "JfgBspSplitCandidate.split_count offset mismatch");

/* Scratch BSP tree node used while recursively partitioning edges (20 bytes on N64). */
typedef struct JfgBspTempNode {
    struct JfgBspTempNode *left;
    struct JfgBspTempNode *right;
    f32 slope;
    f32 intercept;
    u16 edge_start;
    u16 edge_count;
} JfgBspTempNode;

/* Finalized BSP tree node stored in region->bsp_nodes (20 bytes on N64). */
typedef struct JfgBspNode {
    union {
        struct {
            struct JfgBspNode *left;
            struct JfgBspNode *right;
        } branch;
        struct {
            s16 edge_start;
            u16 edge_count;
        } leaf;
    } u;
    f32 slope;
    f32 intercept;
    s8 is_leaf;
    u8 pad_11;
    u16 pad_12;
} JfgBspNode;

/* Level navigation / trigger region record (44 bytes on N64). */
typedef struct JfgLevelRegion {
    JfgRegionVertex *vertices;
    s32 num_vertices;
    s16 min_y;
    s16 max_y;
    struct JfgLevelRegion *parent;
    struct JfgLevelRegion *next;
    u32 flags;
    JfgBspNode *bsp_nodes;
    JfgBspEdge *bsp_edges;
    /* TODO: verify purpose of fields 0x20..0x2A populated by level command 0x69. */
    s16 field_20;
    s16 field_22;
    s16 field_24;
    s16 pad_26;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 pad_2B;
} JfgLevelRegion;

/* Inline bridges for split-line globals typed as s32 in jfg_overlay_globals.h. */
static inline f32 bspGetSplitSlope(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod142_createbspfromregion_bss_12, sizeof(val));
    return val;
}

static inline void bspSetSplitSlope(f32 val) {
    memcpy(&gMod142_createbspfromregion_bss_12, &val, sizeof(val));
}

static inline f32 bspGetSplitIntercept(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod142_createbspfromregion_bss_13, sizeof(val));
    return val;
}

static inline void bspSetSplitIntercept(f32 val) {
    memcpy(&gMod142_createbspfromregion_bss_13, &val, sizeof(val));
}

/* Inline bridges for scalar-typed engine API parameters in game_api.h. */
static inline s32 bspGetRegionIndex(JfgLevelRegion *region) {
    return GetRegionIndex((s32)(uintptr_t)region);
}

static inline JfgBspEdge *bspNodesEndEdgePtr(JfgBspNode *nodes, s32 num_nodes) {
    return (JfgBspEdge *)(nodes + num_nodes);
}

static inline void bspShrinkAlloc(OpaquePtr ptr, s32 size) {
    mmAllocAtAddr(size, (u32)(uintptr_t)ptr, -1);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B06_H */
