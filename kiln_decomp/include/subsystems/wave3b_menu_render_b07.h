#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B07_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B07_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed collision-polylist and edge-buffer structures, constants, and
 * adapters for planet_map_extra.c and planet_map_helpers.c
 * (batch wave3b_menu_render_b07).
 */

#define JFG_HIT_MAX_MATCHED_OBJS      16
#define JFG_HIT_OBJ_TYPE_SPECIAL      0x37
#define JFG_HIT_PHYS_ENABLED_BIT      0x01U

#define JFG_HIT_TRI_EDGE_MASK_ALL     0x38U
#define JFG_HIT_MASK_X_BITS           0x000000FFU
#define JFG_HIT_MASK_Z_BITS           0x0000FF00U
#define JFG_HIT_MASK_Y_BITS           0x00FF0000U

#define JFG_HIT_TEST_SNAP_FLAG        0x01U
#define JFG_HIT_TEST_SLIDE_MASK       0x81U

#define JFG_HIT_SURF_FLOOR            0x10U
#define JFG_HIT_SURF_WALL             0x20U
#define JFG_HIT_SURF_CEILING          0x40U

/* Level header slice containing collision polylist and edge buffer limits. */
typedef struct JfgHitLevelLimits {
    u8 reserved_00[0xEE];
    s16 max_hit_polys;      /* 0xEE */
    s16 max_hit_edges;      /* 0xF0 */
} JfgHitLevelLimits;

STATIC_ASSERT(offsetof(JfgHitLevelLimits, max_hit_polys) == 0xEE, "JfgHitLevelLimits.max_hit_polys offset mismatch");
STATIC_ASSERT(offsetof(JfgHitLevelLimits, max_hit_edges) == 0xF0, "JfgHitLevelLimits.max_hit_edges offset mismatch");

/* 16-bit local-space collision vertex entry (10 bytes). */
typedef struct Wave3bMenuRenderJfgHitVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 reserved_06[0x04];
} Wave3bMenuRenderJfgHitVertex;

STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitVertex) == 0x0A, "JfgHitVertex must be 10 bytes");

/* Collision triangle record inside model definition (16 bytes). */
typedef struct JfgHitTri {
    u8 flags;               /* 0x00: per-edge special bits (0x04 << edge_idx) */
    u8 vert_indices[3];     /* 0x01..0x03: vertex indices relative to group base */
    u8 reserved_04[0x0C];
} JfgHitTri;

STATIC_ASSERT(sizeof(JfgHitTri) == 0x10, "JfgHitTri must be 16 bytes");

/* Model collision group header (16 bytes; sentinel entry follows last group). */
typedef struct JfgHitGroup {
    u8 reserved_00[0x06];
    s16 base_vertex;        /* 0x06 */
    s16 tri_start;          /* 0x08 */
    u8 reserved_0A[0x02];
    s32 hit_flags;          /* 0x0C */
} JfgHitGroup;

STATIC_ASSERT(sizeof(JfgHitGroup) == 0x10, "JfgHitGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHitGroup, base_vertex) == 0x06, "JfgHitGroup.base_vertex offset mismatch");
STATIC_ASSERT(offsetof(JfgHitGroup, tri_start) == 0x08, "JfgHitGroup.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgHitGroup, hit_flags) == 0x0C, "JfgHitGroup.hit_flags offset mismatch");

/* Plane-test triangle reference record (14 bytes). */
typedef struct JfgHitTriRef {
    u8 raw_bytes[0x0E];
} JfgHitTriRef;

STATIC_ASSERT(sizeof(JfgHitTriRef) == 0x0E, "JfgHitTriRef must be 14 bytes");

/* Collision acceleration / spatial-mask mesh descriptor. */
typedef struct JfgHitMeshData {
    JfgHitTriRef *tri_refs;         /* 0x00 */
    s32 *tri_spatial_masks;         /* 0x04 */
    u8 *tri_edge_flags;             /* 0x08 */
} JfgHitMeshData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitMeshData, tri_spatial_masks) == 0x04, "JfgHitMeshData.tri_spatial_masks offset mismatch");
STATIC_ASSERT(offsetof(JfgHitMeshData, tri_edge_flags) == 0x08, "JfgHitMeshData.tri_edge_flags offset mismatch");
#endif

/* Collision model definition header. */
typedef struct Wave3bMenuRenderJfgHitModelDefV2 {
    u8 reserved_00[0x16];
    s16 group_count;                /* 0x16 */
    u8 reserved_18[0x08];
    JfgHitTri *tris;                /* 0x20 */
    JfgHitGroup *groups;            /* 0x24 */
    u8 reserved_28[0x38];
    JfgHitMeshData *col_mesh;       /* 0x60 */
} Wave3bMenuRenderJfgHitModelDefV2;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV2, group_count) == 0x16, "JfgHitModelDef.group_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV2, tris) == 0x20, "JfgHitModelDef.tris offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV2, groups) == 0x24, "JfgHitModelDef.groups offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV2, col_mesh) == 0x60, "JfgHitModelDef.col_mesh offset mismatch");
#endif

/* 16-bit axis-aligned local bounding box used by hitGetModCompareMask. */
typedef struct JfgHitBounds16 {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgHitBounds16;

STATIC_ASSERT(sizeof(JfgHitBounds16) == 0x0C, "JfgHitBounds16 must be 12 bytes");

/* Per-LOD model instance bound to an object. */
typedef struct Wave3bMenuRenderJfgHitModelInstV2 {
    Wave3bMenuRenderJfgHitModelDefV2 *model_def;      /* 0x00 */
    Wave3bMenuRenderJfgHitVertex *vertices;         /* 0x04 */
    u8 reserved_08[0x04];
    JfgHitMeshData *col_mesh;       /* 0x0C */
    u8 reserved_10[0x7C];
    JfgHitBounds16 bounds;          /* 0x8C */
} Wave3bMenuRenderJfgHitModelInstV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInstV2, vertices) == 0x04, "JfgHitModelInst.vertices offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInstV2, col_mesh) == 0x0C, "JfgHitModelInst.col_mesh offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInstV2, bounds) == 0x8C, "JfgHitModelInst.bounds offset mismatch");
#endif

/* Double-buffered object transform matrices and world-space AABB. */
typedef struct JfgHitRenderState {
    Mtx44 inv_matrices[2];          /* 0x00..0x7F */
    Mtx44 matrices[2];              /* 0x80..0xFF */
    Vec3f bbox_min;                 /* 0x100 */
    Vec3f bbox_max;                 /* 0x10C */
    u8 reserved_118[0x13];
    u8 active_mtx_idx;              /* 0x12B */
    s16 use_mtx_xform;              /* 0x12C */
    u8 reserved_12E[0x05];
    u8 cur_lod;                     /* 0x133 */
} JfgHitRenderState;

STATIC_ASSERT(offsetof(JfgHitRenderState, matrices) == 0x80, "JfgHitRenderState.matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRenderState, bbox_min) == 0x100, "JfgHitRenderState.bbox_min offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRenderState, bbox_max) == 0x10C, "JfgHitRenderState.bbox_max offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRenderState, active_mtx_idx) == 0x12B, "JfgHitRenderState.active_mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRenderState, use_mtx_xform) == 0x12C, "JfgHitRenderState.use_mtx_xform offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRenderState, cur_lod) == 0x133, "JfgHitRenderState.cur_lod offset mismatch");

/* Object physics descriptor slice (flags at +0x0A). */
typedef struct JfgHitObjPhysics {
    u8 reserved_00[0x0A];
    u16 hit_enabled_flags;          /* 0x0A */
} JfgHitObjPhysics;

STATIC_ASSERT(offsetof(JfgHitObjPhysics, hit_enabled_flags) == 0x0A, "JfgHitObjPhysics.hit_enabled_flags offset mismatch");

/* Collidable object instance slice. */
typedef struct JfgHitObj {
    u8 reserved_00[0x48];
    s16 obj_type;                   /* 0x48 */
    u8 reserved_4A[0x02];
    JfgHitObjPhysics *physics;      /* 0x4C */
    u8 reserved_50[0x0C];
    JfgHitRenderState *render_state; /* 0x5C */
    u8 reserved_60[0x0C];
    Wave3bMenuRenderJfgHitModelInstV2 **model_insts;  /* 0x6C */
} JfgHitObj;

STATIC_ASSERT(offsetof(JfgHitObj, obj_type) == 0x48, "JfgHitObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitObj, physics) == 0x4C, "JfgHitObj.physics offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObj, render_state) == 0x5C, "JfgHitObj.render_state offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObj, model_insts) == 0x6C, "JfgHitObj.model_insts offset mismatch");
#endif

/* Buffered world-space polygon edge entry (48 bytes on N64). */
typedef struct JfgPolyEdge {
    Vec3f p0;                       /* 0x00 */
    Vec3f p1;                       /* 0x0C */
    Vec3f dir;                      /* 0x18 */
    f32 length;                     /* 0x24 */
    JfgHitObj *obj;                 /* 0x28 */
    s16 group_idx;                  /* 0x2C */
    s16 edge_flag;                  /* 0x2E */
} JfgPolyEdge;

STATIC_ASSERT(offsetof(JfgPolyEdge, p1) == 0x0C, "JfgPolyEdge.p1 offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyEdge, dir) == 0x18, "JfgPolyEdge.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyEdge, length) == 0x24, "JfgPolyEdge.length offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPolyEdge, obj) == 0x28, "JfgPolyEdge.obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyEdge, group_idx) == 0x2C, "JfgPolyEdge.group_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyEdge, edge_flag) == 0x2E, "JfgPolyEdge.edge_flag offset mismatch");
STATIC_ASSERT(sizeof(JfgPolyEdge) == 0x30, "JfgPolyEdge must be 48 bytes");
#endif

/* Collision intersection result record populated by hitPolyEdgeTest. */
typedef struct JfgPolyHitInfo {
    JfgHitObj *hit_obj;             /* 0x00 */
    Vec3f push_normal;              /* 0x04 */
    Vec3f normal;                   /* 0x10 */
    f32 dist_sq;                    /* 0x1C */
    s32 group_flags;                /* 0x20 */
    s8 hit_flag_24;                 /* 0x24 */
    u8 surface_flags;               /* 0x25 */
    s8 edge_flag;                   /* 0x26 */
    s8 obj_change_count;            /* 0x27 */
} JfgPolyHitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPolyHitInfo, push_normal) == 0x04, "JfgPolyHitInfo.push_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, normal) == 0x10, "JfgPolyHitInfo.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, dist_sq) == 0x1C, "JfgPolyHitInfo.dist_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, group_flags) == 0x20, "JfgPolyHitInfo.group_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, hit_flag_24) == 0x24, "JfgPolyHitInfo.hit_flag_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, surface_flags) == 0x25, "JfgPolyHitInfo.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, edge_flag) == 0x26, "JfgPolyHitInfo.edge_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPolyHitInfo, obj_change_count) == 0x27, "JfgPolyHitInfo.obj_change_count offset mismatch");
STATIC_ASSERT(sizeof(JfgPolyHitInfo) == 0x28, "JfgPolyHitInfo must be 40 bytes");
#endif

/* Typed accessors for engine globals whose game_api.h types are generic. */

static inline f32 hitBitsToF32(u32 bits) {
    f32 val;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline JfgHitLevelLimits *hitGetLevelLimits(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgHitObj **hitGetCandidateObjects(void) {
    OpaquePtr raw = gEngineStateVar_582;
    return raw;
}

static inline OpaquePtr *hitGetPolylist(void) {
    OpaquePtr raw = gEngineStateVar_586;
    return raw;
}

static inline s16 *hitGetPolylistGroupIndices(void) {
    OpaquePtr raw = gEngineStateVar_587;
    return raw;
}

static inline s16 *hitGetPolylistTriIndices(void) {
    OpaquePtr raw = gEngineStateVar_588;
    return raw;
}

static inline JfgPolyEdge *hitGetPolyEdgeBuffer(void) {
    OpaquePtr raw = gEngineStateVar_589;
    return raw;
}

/* Polylist entry tagging: N64 clears bit 31 on object pointers so (> 0) distinguishes them from KSEG0 tri_refs. */

static inline OpaquePtr hitEncodePolylistObj(JfgHitObj *obj) {
    uintptr_t addr = (uintptr_t)obj;
    return (OpaquePtr)(addr & 0x7FFFFFFFU);
}

static inline s32 hitIsPolylistObjEntry(OpaquePtr entry) {
    return (s32)(uintptr_t)entry > 0;
}

static inline JfgHitObj *hitDecodePolylistObj(OpaquePtr entry) {
    uintptr_t addr = (uintptr_t)entry;
    return (JfgHitObj *)(addr | 0x80000000U);
}

static inline s32 hitObjMatchesRawId(JfgHitObj *obj, s32 target_id) {
    return (s32)(uintptr_t)obj == target_id;
}

/* ABI adapter: binary passes (obj, &x, &y, &z) to runlink trampoline;
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void hitTransformSpecialObjPoint(JfgHitObj *obj, f32 *x, f32 *y, f32 *z) {
    OpaquePtr x_raw = x;
    (void)z;
    TrapDanglingJump(obj, x_raw, (f32)(uintptr_t)y);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B07_H */
