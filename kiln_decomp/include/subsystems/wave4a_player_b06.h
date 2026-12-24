#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B06_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B06_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed track collision, height-probe, BSP relocation, shadow display-list,
 * and fog-slot structures and ABI adapters for player_control_ext.c and
 * player_control_extra.c (batch wave4a_player_b06).
 */

#define JFG_TRACK_MAX_CUBE_BLOCKS       8
#define JFG_TRACK_MAX_LIST_BLOCKS       32
#define JFG_TRACK_MAX_HEIGHT_HITS       20
#define JFG_TRACK_DEFAULT_SURFACE       2
#define JFG_TRACK_NEAREST_INIT_DIST     32768.0f
#define JFG_TRACK_BATCH_FLAG_SURFACE    0x2000

#define JFG_SHADOW_KSEG0_OFFSET         0x80000000U
#define JFG_SHADOW_DP_TEX_SHIFT         8
#define JFG_SHADOW_DP_TEX_FMT           0x0E
#define JFG_SHADOW_GFX_SETPRIMCOLOR     0xFA000000U
#define JFG_SHADOW_GFX_VTX_BASE         0x04000000U
#define JFG_SHADOW_GFX_TRI_BASE         0x05000000U
#define JFG_SHADOW_GFX_END_ALPHA        0xFFFFFFFFU

#define JFG_FOG_MAX_FAR_DIST            0x03FF
#define JFG_FOG_MIN_SPAN                5

#define JFG_SHADOW_GFX_VTX_CMD(vtx_count, phys_addr) \
    (JFG_SHADOW_GFX_VTX_BASE | \
     ((((((u32)(vtx_count) * 8U) | ((u32)(phys_addr) & 6U)) & 0xFFU) << 16)) | \
     ((((u32)(vtx_count) * 10U) + 8U) & 0xFFFFU))

#define JFG_SHADOW_GFX_TRI_CMD(tri_count) \
    (JFG_SHADOW_GFX_TRI_BASE | \
     ((((((u32)((tri_count) - 1) * 16U) | 1U) & 0xFFU) << 16)) | \
     (((u32)(tri_count) * 16U) & 0xFFFFU))

/* 12-byte 16-bit axis-aligned bounding box for a track block. */
typedef struct JfgTrackBlockBox {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgTrackBlockBox;
STATIC_ASSERT(sizeof(JfgTrackBlockBox) == 0x0C, "JfgTrackBlockBox must be 12 bytes");

/* 10-byte track vertex record (x, y, z + 4 attribute bytes). */
typedef struct Wave4aPlayerJfgTrackVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 attr[4];
} Wave4aPlayerJfgTrackVertex;
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackVertex) == 0x0A, "JfgTrackVertex must be 10 bytes");

/* 16-byte track triangle record (vertex indices at bytes 1..3). */
typedef struct Wave4aPlayerJfgTrackTri {
    u8 flags_00;
    u8 v0;
    u8 v1;
    u8 v2;
    u8 reserved_04[0x0C];
} Wave4aPlayerJfgTrackTri;
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackTri) == 0x10, "JfgTrackTri must be 16 bytes");

/* 8-byte per-triangle plane reference record. */
typedef struct JfgTrackTriPlaneRef {
    u16 plane_idx;
    u8 reserved_02[6];
} JfgTrackTriPlaneRef;
STATIC_ASSERT(sizeof(JfgTrackTriPlaneRef) == 0x08, "JfgTrackTriPlaneRef must be 8 bytes");

/* 16-byte track batch header; tri_end is batches[i + 1].tri_start (+0x18). */
typedef struct JfgTrackBatch {
    u8 tex_idx;
    u8 reserved_01[5];
    s16 vtx_base;
    s16 tri_start;
    u16 reserved_0A;
    s32 flags;
} JfgTrackBatch;
STATIC_ASSERT(sizeof(JfgTrackBatch) == 0x10, "JfgTrackBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTrackBatch, vtx_base) == 0x06, "JfgTrackBatch.vtx_base offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackBatch, tri_start) == 0x08, "JfgTrackBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackBatch, flags) == 0x0C, "JfgTrackBatch.flags offset mismatch");

/* 8-byte track texture slot entry. */
typedef struct JfgTrackTextureEntry {
    OpaquePtr texture;
    u8 reserved_04[3];
    s8 surface_type;
} JfgTrackTextureEntry;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackTextureEntry, surface_type) == 0x07, "JfgTrackTextureEntry.surface_type offset mismatch");
STATIC_ASSERT(sizeof(JfgTrackTextureEntry) == 0x08, "JfgTrackTextureEntry must be 8 bytes");
#endif

/* 72-byte track block descriptor. */
typedef struct Wave4aPlayerJfgTrackBlock {
    Wave4aPlayerJfgTrackVertex *vertices;
    Wave4aPlayerJfgTrackTri *tris;
    OpaquePtr reserved_08;
    JfgTrackBatch *batches;
    u32 *tri_xz_masks;
    u8 *tri_y_masks;
    JfgTrackTriPlaneRef *tri_plane_refs;
    Vec4f *planes;
    u8 reserved_20[8];
    s16 num_batches;
    u8 reserved_2A[10];
    OpaquePtr extra_mem;
    u8 reserved_38[0x10];
} Wave4aPlayerJfgTrackBlock;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, batches) == 0x0C, "JfgTrackBlock.batches offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, tri_xz_masks) == 0x10, "JfgTrackBlock.tri_xz_masks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, tri_y_masks) == 0x14, "JfgTrackBlock.tri_y_masks offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, tri_plane_refs) == 0x18, "JfgTrackBlock.tri_plane_refs offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, planes) == 0x1C, "JfgTrackBlock.planes offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, num_batches) == 0x28, "JfgTrackBlock.num_batches offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBlock, extra_mem) == 0x34, "JfgTrackBlock.extra_mem offset mismatch");
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackBlock) == 0x48, "JfgTrackBlock must be 72 bytes");
#endif

/* Root level track geometry structure pointed to by `track`. */
typedef struct JfgTrack {
    JfgTrackTextureEntry *textures;
    Wave4aPlayerJfgTrackBlock *blocks;
    JfgTrackBlockBox *block_boxes;
    u8 reserved_0C[0x0C];
    s16 num_textures;
    s16 num_blocks;
} JfgTrack;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrack, blocks) == 0x04, "JfgTrack.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgTrack, block_boxes) == 0x08, "JfgTrack.block_boxes offset mismatch");
STATIC_ASSERT(offsetof(JfgTrack, num_textures) == 0x18, "JfgTrack.num_textures offset mismatch");
STATIC_ASSERT(offsetof(JfgTrack, num_blocks) == 0x1A, "JfgTrack.num_blocks offset mismatch");
#endif

/* 20-byte height-probe hit record stored in gEngineStateVar_121[20]. */
typedef struct JfgTrackHeightHit {
    f32 height;
    f32 normal_x;
    f32 normal_y;
    f32 normal_z;
    union {
        s32 flags;
        struct {
            u8 flag_bytes[3];
            s8 surface_type;
        } parts;
    } surface;
} JfgTrackHeightHit;
STATIC_ASSERT(offsetof(JfgTrackHeightHit, surface) == 0x10, "JfgTrackHeightHit.surface offset mismatch");
STATIC_ASSERT(sizeof(JfgTrackHeightHit) == 0x14, "JfgTrackHeightHit must be 20 bytes");

/* BSP tree node relocated in-place by trackMakeAbsolute. */
typedef struct JfgTrackBspNode {
    u32 header_00;
    BytePtr left;
    BytePtr right;
} JfgTrackBspNode;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackBspNode, left) == 0x04, "JfgTrackBspNode.left offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackBspNode, right) == 0x08, "JfgTrackBspNode.right offset mismatch");
#endif

/* Shadow owner object slice (reads opacity byte at +0x39). */
typedef struct JfgShadowOwnerObj {
    u8 reserved_00[0x39];
    u8 shadow_alpha;
} JfgShadowOwnerObj;
STATIC_ASSERT(offsetof(JfgShadowOwnerObj, shadow_alpha) == 0x39, "JfgShadowOwnerObj.shadow_alpha offset mismatch");

/* Object shadow configuration block (active_shadows <= 3; batch_indices[i]..batch_indices[i+3]). */
typedef struct JfgShadowRenderInfo {
    f32 alpha;
    s32 texture;
    u16 tex_param;
    u16 reserved_0A;
    u8 buf_mode;
    u8 max_shadows;
    u8 reserved_0E;
    u8 active_shadows;
    s16 batch_indices[6];
} JfgShadowRenderInfo;
STATIC_ASSERT(offsetof(JfgShadowRenderInfo, tex_param) == 0x08, "JfgShadowRenderInfo.tex_param offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowRenderInfo, buf_mode) == 0x0C, "JfgShadowRenderInfo.buf_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowRenderInfo, active_shadows) == 0x0F, "JfgShadowRenderInfo.active_shadows offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowRenderInfo, batch_indices) == 0x10, "JfgShadowRenderInfo.batch_indices offset mismatch");

/* 8-byte shadow batch entry in the shadow batch buffer. */
typedef struct Wave4aPlayerJfgShadowBatch {
    s32 texture;
    s16 tri_offset;
    s16 vtx_offset;
} Wave4aPlayerJfgShadowBatch;
STATIC_ASSERT(offsetof(Wave4aPlayerJfgShadowBatch, tri_offset) == 0x04, "JfgShadowBatch.tri_offset offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgShadowBatch, vtx_offset) == 0x06, "JfgShadowBatch.vtx_offset offset mismatch");
STATIC_ASSERT(sizeof(Wave4aPlayerJfgShadowBatch) == 0x08, "JfgShadowBatch must be 8 bytes");

/* 10-byte shadow vertex entry (alpha byte at +0x09). */
typedef struct JfgShadowVtx {
    u8 reserved_00[0x09];
    u8 alpha;
} JfgShadowVtx;
STATIC_ASSERT(offsetof(JfgShadowVtx, alpha) == 0x09, "JfgShadowVtx.alpha offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowVtx) == 0x0A, "JfgShadowVtx must be 10 bytes");

/* 64-byte per-viewport fog slot at gEngineStateVar_129 (0x800F3260). */
typedef struct JfgFogSlot {
    s32 r_fp16;
    s32 g_fp16;
    s32 b_fp16;
    s32 near_fp16;
    s32 far_fp16;
    s32 cur_near_fp16;
    s32 depth_fp16;
    s32 dr_fp16;
    s32 dg_fp16;
    s32 db_fp16;
    s32 dnear_fp16;
    s32 dfar_fp16;
    u8 target_r;
    u8 target_g;
    u8 target_b;
    s8 flags;
    s16 target_near;
    s16 target_far;
    s32 ddepth_fp16;
    s32 fade_timer;
} JfgFogSlot;
STATIC_ASSERT(offsetof(JfgFogSlot, target_r) == 0x30, "JfgFogSlot.target_r offset mismatch");
STATIC_ASSERT(offsetof(JfgFogSlot, target_near) == 0x34, "JfgFogSlot.target_near offset mismatch");
STATIC_ASSERT(offsetof(JfgFogSlot, fade_timer) == 0x3C, "JfgFogSlot.fade_timer offset mismatch");
STATIC_ASSERT(sizeof(JfgFogSlot) == 0x40, "JfgFogSlot must be 64 bytes");

/* Inline ABI adapters bridging game_api.h types with zero pointer casts in .c files. */
static inline JfgTrack *jfgGetTrackData(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline s32 *jfgGetTrackAsWords(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline u32 jfgTrackXZCompareMask(
    JfgTrackBlockBox *box,
    s16 min_x,
    s16 min_z,
    s16 max_x,
    s16 max_z
) {
    /* TODO: game_api.h types getXZCompareMask returning f32 instead of a 32-bit bitmask. */
    OpaquePtr box_ptr = box;
    return Jfg_BitwiseU32(getXZCompareMask(box_ptr, min_x, min_z, max_x, (s32)max_z));
}

static inline u8 jfgTrackYCompareMask(JfgTrackBlockBox *box, s16 min_y, s16 max_y) {
    OpaquePtr box_ptr = box;
    return (u8)getYCompareMask(box_ptr, min_y, max_y);
}

static inline JfgTrackHeightHit *jfgGetTrackHeightHits(void) {
    OpaquePtr raw = &gEngineStateVar_121;
    return raw;
}

static inline JfgTrackHeightHit **jfgGetTrackHeightHitPtrs(void) {
    OpaquePtr raw = &gEngineStateVar_123;
    return raw;
}

static inline void jfgRecordTrackHeightHit(
    s32 hit_idx,
    f32 height,
    const Vec4f *plane,
    s32 batch_flags,
    s8 surface_type
) {
    JfgTrackHeightHit *hits = jfgGetTrackHeightHits();
    JfgTrackHeightHit *hit = &hits[hit_idx];

    hit->height = height;
    hit->normal_x = plane->x;
    hit->normal_y = plane->y;
    hit->normal_z = plane->z;
    hit->surface.flags = batch_flags;
    hit->surface.parts.surface_type = surface_type;
}

static inline void jfgSortTrackHeightHits(s32 hit_count, BytePtr *out_hits) {
    JfgTrackHeightHit *hits = jfgGetTrackHeightHits();
    JfgTrackHeightHit **hit_ptrs = jfgGetTrackHeightHitPtrs();
    OpaquePtr table_raw = hit_ptrs;
    s32 i;
    s32 sorted;

    for (i = 0; i < hit_count; i++) {
        hit_ptrs[i] = &hits[i];
    }

    do {
        sorted = 1;
        for (i = 0; i < (hit_count - 1); i++) {
            if (hit_ptrs[i]->height < hit_ptrs[i + 1]->height) {
                JfgTrackHeightHit *swap_hit = hit_ptrs[i];
                hit_ptrs[i] = hit_ptrs[i + 1];
                hit_ptrs[i + 1] = swap_hit;
                sorted = 0;
            }
        }
    } while (sorted == 0);

    *out_hits = table_raw;
}

static inline BytePtr jfgPlaneAsBytePtr(Vec4f *plane) {
    OpaquePtr raw = plane;
    return raw;
}

static inline s32 jfgCheckRomBaseFreeTrackEdges(void) {
    /* TODO: TrapDanglingJump is a runlink stub taking u32 gOsRomBase in $a0; game_api.h types (OpaquePtr, s32 *, f32). */
    return TrapDanglingJump((OpaquePtr)(uintptr_t)gOsRomBase, NULL, 0.0f);
}

static inline JfgShadowVtx *jfgShadowVtxFromWord(s32 word_addr) {
    return (JfgShadowVtx *)(uintptr_t)(u32)word_addr;
}

static inline Wave4aPlayerJfgShadowBatch *jfgShadowBatchFromWord(s32 word_addr) {
    return (Wave4aPlayerJfgShadowBatch *)(uintptr_t)(u32)word_addr;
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

static inline OpaquePtr jfgShadowWordToOpaque(s32 word_val) {
    return (OpaquePtr)(uintptr_t)(u32)word_val;
}

static inline JfgFogSlot *jfgGetFogSlot(s32 slot_idx) {
    OpaquePtr raw = &gEngineStateVar_129;
    JfgFogSlot *slots = raw;
    return &slots[slot_idx];
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B06_H */
