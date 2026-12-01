#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B10_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B10_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed shadow buffer, shadow projection, and dynamic lighting structures
 * and zero-cast ABI adapters for gfx_commands.c and gfx_commands_ops.c
 * (batch wave3b_menu_render_b10).
 */

#define JFG_SHADOW_BUF_COUNT          4
#define JFG_SHADOW_VTX_STRIDE         10
#define JFG_SHADOW_TRI_STRIDE         16
#define JFG_SHADOW_BATCH_STRIDE       8
#define JFG_SHADOW_SLAB_COUNT         4
#define JFG_SHADOW_SLAB_MAX_VERTS     32
#define JFG_SHADOW_ALLOC_TAG          ((s32)0xFFFF00FFU)

#define JFG_SHADOW_BUF_ALT_BIT        2
#define JFG_SHADOW_MODE_CAM_CHECK     1U
#define JFG_SHADOW_FLAG_OVERLAY_FORCE 0x04U
#define JFG_SHADOW_FLAG_OVERLAY_TIMED 0x08U
#define JFG_SHADOW_FLAG_OVERLAY_STATIC 0x10U
#define JFG_SHADOW_FLAG_HAS_ALT       (JFG_SHADOW_FLAG_OVERLAY_TIMED | JFG_SHADOW_FLAG_OVERLAY_STATIC)

#define JFG_SHADOW_OBJ_FLAG_HIDDEN    0x0400
#define JFG_SHADOW_DEF_FLAG_SKIP      0x0001U
#define JFG_SHADOW_OBJ_TYPE_PLAYER    1
#define JFG_SHADOW_MODEL_ID_SPECIAL   0x0278
#define JFG_SHADOW_FALLBACK_DIST      32768.0f
#define JFG_SHADOW_MAX_LOCAL_DIRS     16

#define JFG_LIGHT_COS_ANGLE_SCALE     16384.0f
#define JFG_LIGHT_SHIFT_MASK          7
#define JFG_LIGHT_BYTE_MASK           0xFF

typedef enum JfgLightFalloffMode {
    JFG_LIGHT_FALLOFF_LINEAR = 1,
    JFG_LIGHT_FALLOFF_SQRT   = 2,
    JFG_LIGHT_FALLOFF_COS    = 3,
    JFG_LIGHT_FALLOFF_COS_SQ = 4,
    JFG_LIGHT_FALLOFF_INV_SQ = 5
} JfgLightFalloffMode;

/* Shadow buffer pool and current frame counters rooted at gEngineDataVar_77. */
typedef struct JfgShadowBufferTables {
    s32 vtx_bufs[JFG_SHADOW_BUF_COUNT];
    s32 tri_bufs[JFG_SHADOW_BUF_COUNT];
    s32 batch_bufs[JFG_SHADOW_BUF_COUNT];
    s32 cur_vtx_buf;
    s32 cur_tri_buf;
    s32 cur_batch_buf;
    s32 cur_vtx_count;
    s32 cur_tri_count;
    s32 cur_batch_count;
    s32 cur_buf_parity;
} JfgShadowBufferTables;

STATIC_ASSERT(offsetof(JfgShadowBufferTables, tri_bufs) == 0x10, "JfgShadowBufferTables.tri_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, batch_bufs) == 0x20, "JfgShadowBufferTables.batch_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_vtx_buf) == 0x30, "JfgShadowBufferTables.cur_vtx_buf offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_tri_buf) == 0x34, "JfgShadowBufferTables.cur_tri_buf offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_batch_buf) == 0x38, "JfgShadowBufferTables.cur_batch_buf offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_vtx_count) == 0x3C, "JfgShadowBufferTables.cur_vtx_count offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_tri_count) == 0x40, "JfgShadowBufferTables.cur_tri_count offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_batch_count) == 0x44, "JfgShadowBufferTables.cur_batch_count offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBufferTables, cur_buf_parity) == 0x48, "JfgShadowBufferTables.cur_buf_parity offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowBufferTables) == 0x4C, "JfgShadowBufferTables must be 76 bytes");

/* 6-byte directional shadow source (rooted at gEngineDataVar_90 / gEngineDataVar_91). */
typedef struct JfgShadowDir {
    s16 yaw;
    s16 pitch;
    s16 intensity;
} JfgShadowDir;

STATIC_ASSERT(sizeof(JfgShadowDir) == 0x06, "JfgShadowDir must be 6 bytes");

/* 8-byte shadow batch record stored in cur_batch_buf. */
typedef struct JfgShadowBatch {
    s32 texture;
    s16 tri_offset;
    s16 vtx_offset;
} JfgShadowBatch;

STATIC_ASSERT(offsetof(JfgShadowBatch, tri_offset) == 0x04, "JfgShadowBatch.tri_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowBatch, vtx_offset) == 0x06, "JfgShadowBatch.vtx_offset offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowBatch) == 0x08, "JfgShadowBatch must be 8 bytes");

/* 16-byte plane equation (a*x + b*y + c*z + d = 0). */
typedef struct JfgShadowPlane {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} JfgShadowPlane;

STATIC_ASSERT(sizeof(JfgShadowPlane) == 0x10, "JfgShadowPlane must be 16 bytes");

/* 16-byte shadow polygon vertex used by shadowBoxPolyOverlap and shadowYHeight. */
typedef struct JfgShadowPolyVtx {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} JfgShadowPolyVtx;

STATIC_ASSERT(sizeof(JfgShadowPolyVtx) == 0x10, "JfgShadowPolyVtx must be 16 bytes");

/* 8-byte 2D XZ shadow vertex used by shadowBoundingBox. */
typedef struct JfgShadowVert2D {
    f32 x;
    f32 z;
} JfgShadowVert2D;

STATIC_ASSERT(sizeof(JfgShadowVert2D) == 0x08, "JfgShadowVert2D must be 8 bytes");

/* 16-byte shadow vertex paired with a 32-bit plane pointer word (shadowMakeYs). */
typedef struct JfgShadowVertPlane {
    f32 x;
    f32 y;
    f32 z;
    s32 plane_word;
} JfgShadowVertPlane;

STATIC_ASSERT(sizeof(JfgShadowVertPlane) == 0x10, "JfgShadowVertPlane must be 16 bytes");

/* 32-byte extended shadow vertex inside a 0x400-byte slab (shadowMakeYs). */
typedef struct JfgShadowVertPlaneExt {
    f32 x;
    f32 y;
    f32 z;
    s32 plane_word;
    u8 extra_data[0x10];
} JfgShadowVertPlaneExt;

STATIC_ASSERT(sizeof(JfgShadowVertPlaneExt) == 0x20, "JfgShadowVertPlaneExt must be 32 bytes");

typedef struct JfgShadowSlab {
    JfgShadowVertPlaneExt verts[JFG_SHADOW_SLAB_MAX_VERTS];
} JfgShadowSlab;

STATIC_ASSERT(sizeof(JfgShadowSlab) == 0x400, "JfgShadowSlab must be 1024 bytes");

/* Height query context passed to shadowYHeight. */
typedef struct JfgShadowHeightQuery {
    s32 obj_word;
    s32 reserved_04;
    s32 plane_word;
    u8 reserved_0C[0x0C];
    f32 max_y;
} JfgShadowHeightQuery;

STATIC_ASSERT(offsetof(JfgShadowHeightQuery, plane_word) == 0x08, "JfgShadowHeightQuery.plane_word offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowHeightQuery, max_y) == 0x18, "JfgShadowHeightQuery.max_y offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowHeightQuery) == 0x1C, "JfgShadowHeightQuery must be 28 bytes");

/* 32-byte per-object light entry (also used by gEngineStateVar_152). */
typedef struct JfgObjLightEntry {
    Vec3f dir;
    s32 max_dot_threshold;
    s32 diffuse_shift_val;
    u8 shift;
    u8 max_intensity;
    u8 diff_intensity;
    u8 min_intensity;
    s32 light_ptr_or_id;
    s16 yaw;
    s16 pitch;
} JfgObjLightEntry;

STATIC_ASSERT(offsetof(JfgObjLightEntry, max_dot_threshold) == 0x0C, "JfgObjLightEntry.max_dot_threshold offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, diffuse_shift_val) == 0x10, "JfgObjLightEntry.diffuse_shift_val offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, shift) == 0x14, "JfgObjLightEntry.shift offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, max_intensity) == 0x15, "JfgObjLightEntry.max_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, diff_intensity) == 0x16, "JfgObjLightEntry.diff_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, min_intensity) == 0x17, "JfgObjLightEntry.min_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, light_ptr_or_id) == 0x18, "JfgObjLightEntry.light_ptr_or_id offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, yaw) == 0x1C, "JfgObjLightEntry.yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightEntry, pitch) == 0x1E, "JfgObjLightEntry.pitch offset mismatch");
STATIC_ASSERT(sizeof(JfgObjLightEntry) == 0x20, "JfgObjLightEntry must be 32 bytes");

/* Dynamic object lighting state block at obj->light_state (+0x54). */
typedef struct JfgObjLightState {
    f32 intensity_scale;
    u8 reserved_04[0x0A];
    s16 light_count;
    JfgObjLightEntry entries[8];
} JfgObjLightState;

STATIC_ASSERT(offsetof(JfgObjLightState, light_count) == 0x0E, "JfgObjLightState.light_count offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightState, entries) == 0x10, "JfgObjLightState.entries offset mismatch");

/* Object shadow configuration block at obj->shadow (+0x50). */
typedef struct JfgShadowInfo {
    f32 alpha;
    s32 texture;
    u8 reserved_08[0x04];
    u8 flags_0C;
    u8 max_shadows;
    u8 reserved_0E;
    u8 active_shadows;
    s16 batch_indices[6];
    struct JfgShadowInfo *alt_shadow;
} JfgShadowInfo;

STATIC_ASSERT(offsetof(JfgShadowInfo, flags_0C) == 0x0C, "JfgShadowInfo.flags_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowInfo, max_shadows) == 0x0D, "JfgShadowInfo.max_shadows offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowInfo, active_shadows) == 0x0F, "JfgShadowInfo.active_shadows offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShadowInfo, alt_shadow) == 0x1C, "JfgShadowInfo.alt_shadow offset mismatch");
#endif

/* Object definition slice at obj->obj_def (+0x40). */
typedef struct JfgShadowObjDef {
    u8 reserved_00[0x14];
    u16 flags_14;
    u8 reserved_16[0x08];
    s8 skip_lighting;
    u8 reserved_1F[0x49];
    s16 shadow_far_dist;
    s16 shadow_near_dist;
} JfgShadowObjDef;

STATIC_ASSERT(offsetof(JfgShadowObjDef, flags_14) == 0x14, "JfgShadowObjDef.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowObjDef, skip_lighting) == 0x1E, "JfgShadowObjDef.skip_lighting offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowObjDef, shadow_far_dist) == 0x68, "JfgShadowObjDef.shadow_far_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowObjDef, shadow_near_dist) == 0x6A, "JfgShadowObjDef.shadow_near_dist offset mismatch");

/* Object instance slice for shadow generation and object lighting. */
typedef struct JfgShadowEntity {
    JfgTransform xfm;
    u8 reserved_18[0x28];
    JfgShadowObjDef *obj_def;
    u8 reserved_44[0x04];
    s16 obj_type;
    s16 model_id;
    u8 reserved_4C[0x04];
    JfgShadowInfo *shadow;
    JfgObjLightState *light_state;
    u8 reserved_58[0x49];
    u8 queued_for_removal;
} JfgShadowEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShadowEntity, obj_def) == 0x40, "JfgShadowEntity.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowEntity, obj_type) == 0x48, "JfgShadowEntity.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowEntity, model_id) == 0x4A, "JfgShadowEntity.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowEntity, shadow) == 0x50, "JfgShadowEntity.shadow offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowEntity, light_state) == 0x54, "JfgShadowEntity.light_state offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowEntity, queued_for_removal) == 0xA1, "JfgShadowEntity.queued_for_removal offset mismatch");
#endif

/* Level header slice returned by levelGetLevel(). */
typedef struct JfgShadowLevel {
    u8 reserved_00[0x6B];
    s8 light_mode_6B;
    u8 reserved_6C[0x68];
    s16 shadow_yaw;
    s16 shadow_pitch;
    u8 reserved_D8[0x06];
    u8 shadow_intensity;
} JfgShadowLevel;

STATIC_ASSERT(offsetof(JfgShadowLevel, light_mode_6B) == 0x6B, "JfgShadowLevel.light_mode_6B offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowLevel, shadow_yaw) == 0xD4, "JfgShadowLevel.shadow_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowLevel, shadow_pitch) == 0xD6, "JfgShadowLevel.shadow_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowLevel, shadow_intensity) == 0xDE, "JfgShadowLevel.shadow_intensity offset mismatch");

/* Dynamic point light source entry referenced by gEngineDataVar_96. */
typedef struct JfgLightSource {
    u8 reserved_00[0x18];
    Vec3f pos;
    u8 reserved_24[0x0C];
    f32 radius_sq;
    f32 inv_radius;
    u8 reserved_38[0x0C];
    f32 intensity;
} JfgLightSource;

STATIC_ASSERT(offsetof(JfgLightSource, pos) == 0x18, "JfgLightSource.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLightSource, radius_sq) == 0x30, "JfgLightSource.radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgLightSource, inv_radius) == 0x34, "JfgLightSource.inv_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgLightSource, intensity) == 0x44, "JfgLightSource.intensity offset mismatch");

/* Model definition slice referenced by JfgLightModelInst::model_def. */
typedef struct JfgLightModelDef {
    u8 reserved_00[0x20];
    s32 geom_20;
    u8 reserved_24[0x2B];
    s8 bone_count;
    u8 reserved_50[0x18];
    s32 color_table;
    s32 *light_cmds;
    BytePtr enviro_map;
} JfgLightModelDef;

STATIC_ASSERT(offsetof(JfgLightModelDef, geom_20) == 0x20, "JfgLightModelDef.geom_20 offset mismatch");
STATIC_ASSERT(offsetof(JfgLightModelDef, bone_count) == 0x4F, "JfgLightModelDef.bone_count offset mismatch");
STATIC_ASSERT(offsetof(JfgLightModelDef, color_table) == 0x68, "JfgLightModelDef.color_table offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightModelDef, light_cmds) == 0x6C, "JfgLightModelDef.light_cmds offset mismatch");
STATIC_ASSERT(offsetof(JfgLightModelDef, enviro_map) == 0x70, "JfgLightModelDef.enviro_map offset mismatch");
#endif

/* Model instance slice passed to lightObject. */
typedef struct JfgLightModelInst {
    JfgLightModelDef *model_def;
    s32 vtx_ptr;
} JfgLightModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightModelInst, model_def) == 0x00, "JfgLightModelInst.model_def offset mismatch");
STATIC_ASSERT(offsetof(JfgLightModelInst, vtx_ptr) == 0x04, "JfgLightModelInst.vtx_ptr offset mismatch");
#endif

/* Camera position slice returned by camGetPtr(). */
typedef struct JfgLightCamera {
    u8 reserved_00[0x0C];
    Vec3f pos;
} JfgLightCamera;

STATIC_ASSERT(offsetof(JfgLightCamera, pos) == 0x0C, "JfgLightCamera.pos offset mismatch");

/* Zero-cast ABI adapters bridging game_api.h placeholder signatures. */
static inline JfgShadowBufferTables *shadowGetBufferTables(void) {
    OpaquePtr raw = &gEngineDataVar_77;
    return raw;
}

static inline JfgShadowDir *shadowGetLevelDir(void) {
    OpaquePtr raw = &gEngineDataVar_90;
    return raw;
}

static inline JfgShadowLevel *shadowGetLevel(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgShadowEntity **shadowGetObjList(s32 *start_idx, s32 *end_idx) {
    OpaquePtr raw = objGetObjList(start_idx, end_idx);
    return raw;
}

static inline OpaquePtr shadowWordToOpaque(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline s32 shadowOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline JfgShadowBatch *shadowBatchBufFromWord(s32 word) {
    return (JfgShadowBatch *)(intptr_t)word;
}

static inline const JfgShadowEntity *shadowEntityFromWord(s32 word) {
    return (const JfgShadowEntity *)(intptr_t)word;
}

static inline const JfgShadowPlane *shadowPlaneFromWord(s32 word) {
    return (const JfgShadowPlane *)(intptr_t)word;
}

static inline s32 shadowInvokeOverlayCheck(JfgShadowEntity *obj, s32 flag, f32 frame_delta) {
    /* TODO: binary passes integer flag in $a1; game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    return TrapDanglingJump(obj, (s32 *)(intptr_t)flag, frame_delta);
}

static inline void shadowEmitShadow(JfgShadowEntity *obj, JfgShadowDir *dir, JfgShadowInfo *shadow) {
    OpaquePtr shadow_raw = shadow;
    player_helper_10(obj, dir, shadow_raw);
}

static inline OpaquePtr *lightGetArray(void) {
    return (OpaquePtr *)(intptr_t)gEngineDataVar_96;
}

static inline OpaquePtr lightGetJointPosBuf(void) {
    return (OpaquePtr)(intptr_t)gEngineDataVar_98;
}

static inline const JfgLightCamera *lightGetCamera(void) {
    return camGetPtr();
}

static inline s32 *lightMtxToS32Ptr(Mtx44 *mtx) {
    OpaquePtr raw = mtx;
    return raw;
}

static inline s32 lightInvokeObjectCallback(JfgShadowEntity *obj, JfgObjLightState *light_state) {
    OpaquePtr state_raw = light_state;
    return TrapDanglingJump(obj, state_raw, 0.0f);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B10_H */
