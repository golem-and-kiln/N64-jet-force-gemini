#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B11_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B11_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed shadow projection, track-polygon clipping, and shadow mesh emission
 * structures and zero-cast ABI adapters for player_movement_extra.c and
 * player_movement_helpers.c (batch wave4a_player_b11).
 */

#define JFG_SHADOW_MAX_POLY_CLIP_VERTS 8
#define JFG_SHADOW_MAX_BASE_VERTS      32
#define JFG_SHADOW_SLAB_COUNT          4
#define JFG_SHADOW_SLAB_VERTS          32
#define JFG_SHADOW_BATCH_MAX_VERTS     24
#define JFG_SHADOW_INITIAL_VTX_COUNT   25

#define JFG_SHADOW_FLAG_NO_ROTATE      0x20U
#define JFG_SHADOW_OBJ_TYPE_PLAYER     1
#define JFG_SHADOW_MODEL_SPECIAL_MIN   0x3F
#define JFG_SHADOW_MODEL_SPECIAL_MAX   0x42

#define JFG_SHADOW_BATCH_MASK_NORMAL   0x3480U
#define JFG_SHADOW_BATCH_MASK_SPECIAL  0x0400U
#define JFG_SHADOW_FLOOR_NORMAL_MIN_Y  0.5f
#define JFG_SHADOW_DEFAULT_GROUND_Y    (-32768.0f)
#define JFG_SHADOW_BASE_Y_OFFSET       2.0f

/* Object definition slice for shadow vertical range and height-fade scaling. */
typedef struct JfgPlayerShadowObjDef {
    u8 reserved_00[0x58];
    f32 height_fade_scale;
    u8 reserved_5C[0x10];
    s16 shadow_min_y;
    s16 shadow_max_y;
} JfgPlayerShadowObjDef;

STATIC_ASSERT(offsetof(JfgPlayerShadowObjDef, height_fade_scale) == 0x58, "JfgPlayerShadowObjDef.height_fade_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowObjDef, shadow_min_y) == 0x6C, "JfgPlayerShadowObjDef.shadow_min_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowObjDef, shadow_max_y) == 0x6E, "JfgPlayerShadowObjDef.shadow_max_y offset mismatch");

/* Object instance slice accessed by shadow projection functions. */
typedef struct JfgPlayerShadowObj {
    Vec3s rot;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 status_18[4];
    Vec3f vel;
    f32 vel_z_28;
    f32 prev_x;
    f32 speed_30;
    u8 reserved_34[0x0C];
    JfgPlayerShadowObjDef *obj_def;
    u8 reserved_44[0x04];
    s16 obj_type;
    s16 model_id;
} JfgPlayerShadowObj;

STATIC_ASSERT(offsetof(JfgPlayerShadowObj, pos) == 0x0C, "JfgPlayerShadowObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowObj, speed_30) == 0x30, "JfgPlayerShadowObj.speed_30 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerShadowObj, obj_def) == 0x40, "JfgPlayerShadowObj.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowObj, obj_type) == 0x48, "JfgPlayerShadowObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowObj, model_id) == 0x4A, "JfgPlayerShadowObj.model_id offset mismatch");
#endif

/* 6-byte directional shadow light source. */
typedef struct JfgPlayerShadowDir {
    s16 yaw;
    s16 pitch;
    s16 intensity;
} JfgPlayerShadowDir;

STATIC_ASSERT(sizeof(JfgPlayerShadowDir) == 0x06, "JfgPlayerShadowDir must be 6 bytes");

/* Texture header slice providing shadow texture dimensions. */
typedef struct JfgPlayerShadowTex {
    u8 width;
    u8 height;
} JfgPlayerShadowTex;

STATIC_ASSERT(offsetof(JfgPlayerShadowTex, width) == 0x00, "JfgPlayerShadowTex.width offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowTex, height) == 0x01, "JfgPlayerShadowTex.height offset mismatch");

/* Per-object shadow configuration block. */
typedef struct JfgPlayerShadowInfo {
    f32 alpha;
    s32 texture;
    u8 reserved_08[0x04];
    u8 flags_0C;
    u8 max_shadows;
    u8 height_0E;
    u8 active_shadows;
    s16 batch_indices[6];
} JfgPlayerShadowInfo;

STATIC_ASSERT(offsetof(JfgPlayerShadowInfo, texture) == 0x04, "JfgPlayerShadowInfo.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowInfo, flags_0C) == 0x0C, "JfgPlayerShadowInfo.flags_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowInfo, height_0E) == 0x0E, "JfgPlayerShadowInfo.height_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowInfo, active_shadows) == 0x0F, "JfgPlayerShadowInfo.active_shadows offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerShadowInfo, batch_indices) == 0x10, "JfgPlayerShadowInfo.batch_indices offset mismatch");

/* 8-byte 2D XZ shadow quad corner. */
typedef struct Wave4aPlayerJfgShadowVert2D {
    f32 x;
    f32 z;
} Wave4aPlayerJfgShadowVert2D;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgShadowVert2D) == 0x08, "JfgShadowVert2D must be 8 bytes");

/* 16-byte plane equation (a*x + b*y + c*z + d = 0). */
typedef struct Wave4aPlayerJfgShadowPlane {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} Wave4aPlayerJfgShadowPlane;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgShadowPlane) == 0x10, "JfgShadowPlane must be 16 bytes");

/* 16-byte polygon vertex used during 2D clipping against the shadow quad. */
typedef struct JfgShadowPolyClipVtx {
    f32 x;
    f32 y;
    f32 z;
    s16 pad_0C;
    s16 clip_vert_idx;
} JfgShadowPolyClipVtx;

STATIC_ASSERT(sizeof(JfgShadowPolyClipVtx) == 0x10, "JfgShadowPolyClipVtx must be 16 bytes");
STATIC_ASSERT(offsetof(JfgShadowPolyClipVtx, z) == 0x08, "JfgShadowPolyClipVtx.z offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowPolyClipVtx, clip_vert_idx) == 0x0E, "JfgShadowPolyClipVtx.clip_vert_idx offset mismatch");

/* 16-byte staged unclipped vertex paired with its plane pointer word. */
typedef struct Wave4aPlayerJfgShadowVertPlane {
    f32 x;
    f32 y;
    f32 z;
    s32 plane_word;
} Wave4aPlayerJfgShadowVertPlane;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgShadowVertPlane) == 0x10, "JfgShadowVertPlane must be 16 bytes");

/* 32-byte staged clipped edge-intersection vertex inside gEngineStateVar_136 slabs. */
typedef struct JfgShadowClipVert {
    f32 x;
    f32 y;
    f32 z;
    s32 plane_word;
    f32 edge_x0;
    f32 edge_z0;
    f32 edge_x1;
    f32 edge_z1;
} JfgShadowClipVert;

STATIC_ASSERT(sizeof(JfgShadowClipVert) == 0x20, "JfgShadowClipVert must be 32 bytes");
STATIC_ASSERT(offsetof(JfgShadowClipVert, edge_x0) == 0x10, "JfgShadowClipVert.edge_x0 offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowClipVert, edge_z1) == 0x1C, "JfgShadowClipVert.edge_z1 offset mismatch");

/* 12-byte staged shadow polygon entry stored in gEngineStateVar_138. */
typedef struct JfgShadowPoly {
    u8 vtx_count;
    u8 clipped_mask;
    u8 vert_indices[8];
    s16 group_idx;
} JfgShadowPoly;

STATIC_ASSERT(sizeof(JfgShadowPoly) == 0x0C, "JfgShadowPoly must be 12 bytes");
STATIC_ASSERT(offsetof(JfgShadowPoly, clipped_mask) == 0x01, "JfgShadowPoly.clipped_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowPoly, vert_indices) == 0x02, "JfgShadowPoly.vert_indices offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowPoly, group_idx) == 0x0A, "JfgShadowPoly.group_idx offset mismatch");

/* 10-byte output shadow vertex stored in gEngineDataVar_83 buffer. */
typedef struct JfgShadowOutVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgShadowOutVtx;

STATIC_ASSERT(sizeof(JfgShadowOutVtx) == 0x0A, "JfgShadowOutVtx must be 10 bytes");

/* 16-byte output shadow triangle stored in gEngineDataVar_84 buffer. */
typedef struct Wave4aPlayerJfgShadowOutTri {
    u8 flags;
    u8 v0;
    u8 v1;
    u8 v2;
    u32 uv0;
    u32 uv1;
    u32 uv2;
} Wave4aPlayerJfgShadowOutTri;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgShadowOutTri) == 0x10, "JfgShadowOutTri must be 16 bytes");

/* 8-byte output shadow batch stored in gEngineDataVar_85 buffer. */
typedef struct JfgShadowOutBatch {
    s32 texture;
    s16 tri_offset;
    s16 vtx_offset;
} JfgShadowOutBatch;

STATIC_ASSERT(sizeof(JfgShadowOutBatch) == 0x08, "JfgShadowOutBatch must be 8 bytes");
STATIC_ASSERT(offsetof(JfgShadowOutBatch, tri_offset) == 0x04, "JfgShadowOutBatch.tri_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowOutBatch, vtx_offset) == 0x06, "JfgShadowOutBatch.vtx_offset offset mismatch");

/* 72-byte shadow projection context passed across player_helper_10..14. */
typedef struct JfgShadowProjCtx {
    JfgPlayerShadowObj *obj;
    JfgPlayerShadowTex *texture;
    s32 plane_word;
    s16 min_y;
    s16 max_y;
    s32 reserved_10;
    f32 y_offset;
    f32 ground_y_offset;
    f32 fade_start_dist;
    f32 fade_range;
    f32 inv_scale_factor;
    f32 area_extent;
    f32 half_width;
    f32 half_height;
    f32 proj_height;
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
} JfgShadowProjCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgShadowProjCtx) == 0x48, "JfgShadowProjCtx must be 72 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, texture) == 0x04, "JfgShadowProjCtx.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, plane_word) == 0x08, "JfgShadowProjCtx.plane_word offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, min_y) == 0x0C, "JfgShadowProjCtx.min_y offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, y_offset) == 0x14, "JfgShadowProjCtx.y_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, ground_y_offset) == 0x18, "JfgShadowProjCtx.ground_y_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, fade_start_dist) == 0x1C, "JfgShadowProjCtx.fade_start_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, min_x) == 0x38, "JfgShadowProjCtx.min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowProjCtx, max_z) == 0x44, "JfgShadowProjCtx.max_z offset mismatch");
#endif

/* Track block vertex, triangle, batch, plane-ref, and bounding-dim records. */
typedef struct JfgShadowTrackVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 pad_06[4];
} JfgShadowTrackVtx;

STATIC_ASSERT(sizeof(JfgShadowTrackVtx) == 0x0A, "JfgShadowTrackVtx must be 10 bytes");

typedef struct JfgShadowTrackTri {
    u8 flags_00;
    u8 v_idx[3];
    u8 pad_04[0x0C];
} JfgShadowTrackTri;

STATIC_ASSERT(sizeof(JfgShadowTrackTri) == 0x10, "JfgShadowTrackTri must be 16 bytes");

typedef struct JfgShadowTrackBatch {
    u8 pad_00[0x06];
    s16 vtx_base;
    s16 tri_start;
    u8 pad_0A[0x02];
    u32 flags;
} JfgShadowTrackBatch;

STATIC_ASSERT(sizeof(JfgShadowTrackBatch) == 0x10, "JfgShadowTrackBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgShadowTrackBatch, vtx_base) == 0x06, "JfgShadowTrackBatch.vtx_base offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBatch, tri_start) == 0x08, "JfgShadowTrackBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBatch, flags) == 0x0C, "JfgShadowTrackBatch.flags offset mismatch");

typedef struct JfgShadowTriPlaneRef {
    u16 plane_idx;
    u8 pad_02[0x06];
} JfgShadowTriPlaneRef;

STATIC_ASSERT(sizeof(JfgShadowTriPlaneRef) == 0x08, "JfgShadowTriPlaneRef must be 8 bytes");

typedef struct JfgShadowTrackBlockDim {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgShadowTrackBlockDim;

STATIC_ASSERT(sizeof(JfgShadowTrackBlockDim) == 0x0C, "JfgShadowTrackBlockDim must be 12 bytes");

typedef struct JfgShadowTrackBlock {
    JfgShadowTrackVtx *verts;
    JfgShadowTrackTri *tris;
    u8 pad_08[0x04];
    JfgShadowTrackBatch *batches;
    u32 *tri_xz_masks;
    u8 pad_14[0x04];
    JfgShadowTriPlaneRef *tri_plane_refs;
    Wave4aPlayerJfgShadowPlane *planes;
    u8 pad_20[0x08];
    s16 batch_count;
    u8 pad_2A[0x1E];
} JfgShadowTrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgShadowTrackBlock) == 0x48, "JfgShadowTrackBlock must be 72 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, verts) == 0x00, "JfgShadowTrackBlock.verts offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, tris) == 0x04, "JfgShadowTrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, batches) == 0x0C, "JfgShadowTrackBlock.batches offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, tri_xz_masks) == 0x10, "JfgShadowTrackBlock.tri_xz_masks offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, tri_plane_refs) == 0x18, "JfgShadowTrackBlock.tri_plane_refs offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, planes) == 0x1C, "JfgShadowTrackBlock.planes offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrackBlock, batch_count) == 0x28, "JfgShadowTrackBlock.batch_count offset mismatch");
#endif

typedef struct JfgShadowTrack {
    u8 pad_00[0x04];
    JfgShadowTrackBlock *blocks;
    JfgShadowTrackBlockDim *block_dims;
} JfgShadowTrack;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShadowTrack, blocks) == 0x04, "JfgShadowTrack.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowTrack, block_dims) == 0x08, "JfgShadowTrack.block_dims offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h placeholder types cleanly. */
static inline JfgShadowTrack *shadowGetTrack(void) {
    return gEngineStateVar_148;
}

static inline Wave4aPlayerJfgShadowVertPlane *shadowGetBaseVerts(void) {
    OpaquePtr raw = &gEngineStateVar_134;
    return raw;
}

static inline s32 *shadowGetSlabCounts(void) {
    OpaquePtr raw = &gEngineStateVar_135;
    return raw;
}

static inline JfgShadowClipVert *shadowGetClipVertsFlat(void) {
    OpaquePtr raw = &gEngineStateVar_136;
    return raw;
}

static inline JfgShadowClipVert *shadowGetSlabVerts(s32 edge_idx) {
    return &shadowGetClipVertsFlat()[edge_idx * JFG_SHADOW_SLAB_VERTS];
}

static inline JfgShadowPoly *shadowGetPolys(void) {
    OpaquePtr raw = &gEngineStateVar_138;
    return raw;
}

static inline JfgShadowOutVtx *shadowGetOutVtxBuf(void) {
    return (JfgShadowOutVtx *)(intptr_t)gEngineDataVar_83;
}

static inline Wave4aPlayerJfgShadowOutTri *shadowGetOutTriBuf(void) {
    return (Wave4aPlayerJfgShadowOutTri *)(intptr_t)gEngineDataVar_84;
}

static inline JfgShadowOutBatch *shadowGetOutBatchBuf(void) {
    return (JfgShadowOutBatch *)(intptr_t)gEngineDataVar_85;
}

static inline JfgPlayerShadowTex *shadowTexFromWord(s32 word) {
    return (JfgPlayerShadowTex *)(intptr_t)word;
}

static inline s32 shadowTexToWord(JfgPlayerShadowTex *tex) {
    return (s32)(intptr_t)tex;
}

static inline s32 shadowPlaneToWord(const Wave4aPlayerJfgShadowPlane *plane) {
    return (s32)(intptr_t)plane;
}

static inline JfgShadowProjCtx *shadowProjCtxFromBytesPtr(BytePtr *raw) {
    OpaquePtr tmp = raw;
    return tmp;
}

static inline BytePtr *shadowProjCtxAsBytesPtr(JfgShadowProjCtx *ctx) {
    OpaquePtr tmp = ctx;
    return tmp;
}

static inline JfgPlayerShadowInfo *shadowInfoFromF32Ptr(f32 *raw) {
    OpaquePtr tmp = raw;
    return tmp;
}

static inline f32 *shadowInfoAsF32Ptr(JfgPlayerShadowInfo *info) {
    OpaquePtr tmp = info;
    return tmp;
}

static inline JfgShadowPolyClipVtx *shadowClipVertsFromF32Ptr(f32 *raw) {
    OpaquePtr tmp = raw;
    return tmp;
}

static inline f32 *shadowClipVertsAsF32Ptr(JfgShadowPolyClipVtx *verts) {
    OpaquePtr tmp = verts;
    return tmp;
}

static inline Wave4aPlayerJfgShadowVert2D *shadowVerts2DFromF32Ptr(f32 *raw) {
    OpaquePtr tmp = raw;
    return tmp;
}

static inline f32 *shadowVerts2DAsF32Ptr(Wave4aPlayerJfgShadowVert2D *verts) {
    OpaquePtr tmp = verts;
    return tmp;
}

static inline s32 shadowGetXZCompareMask(
    JfgShadowTrackBlockDim *block_dim,
    s16 min_x,
    s16 min_z,
    s16 max_x,
    s32 max_z
) {
    /* TODO: game_api.h mistypes getXZCompareMask return type as f32 instead of s32 bitmask. */
    return (s32)getXZCompareMask(block_dim, min_x, min_z, max_x, max_z);
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B11_H */
