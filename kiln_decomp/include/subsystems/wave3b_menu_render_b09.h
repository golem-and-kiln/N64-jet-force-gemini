#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B09_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B09_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed frontend options, collision ledge, and crate-hit structures for
 * src/game/menu/title_screen.c and src/game/menu/ledge_and_crate_collision.c.
 */

#define JFG_FRONT_SCREEN_MODE_MASK   0x03
#define JFG_FRONT_SCREEN_BIT0_MASK   0x40000000
#define JFG_FRONT_SCREEN_BIT1_MASK   0x20000000
#define JFG_FRONT_FLAG_SCREEN_BIT0   0x40U
#define JFG_FRONT_FLAG_SCREEN_BIT1   0x20U
#define JFG_FRONT_FLAG_SPLIT_BIT     0x10U
#define JFG_FRONT_STEREO_MODE_MIN    0
#define JFG_FRONT_STEREO_MODE_MAX    3
#define JFG_FRONT_AUDIO_VOL_MIN      0
#define JFG_FRONT_AUDIO_VOL_MAX      0x100
#define JFG_FRONT_PLAYER_MASK        0x03

#define JFG_HIT_KSEG0_BIT            0x80000000U
#define JFG_HIT_LEDGE_EDGE_MASK      0x07U
#define JFG_HIT_LEDGE_SHIFT          3
#define JFG_HIT_LEDGE_UP_SCALE       10.0f
#define JFG_HIT_LEDGE_MIDPOINT_T     0.5f
#define JFG_HIT_OBJ_TYPE_CRATE       0x5B
#define JFG_HIT_HITBOX_ACTIVE_BIT    0x01U
#define JFG_HIT_CRATE_TIMER_RESET    (-0x7D00)

/* Persistent 128-byte globalflags block (byte 0x6C holds screen/split option bits). */
typedef union JfgFrontGlobalFlags {
    u32 words[32];
    struct {
        u8 pad_00[0x6C];
        u8 display_options_6C;
        u8 pad_6D[0x13];
    } fields;
} JfgFrontGlobalFlags;

STATIC_ASSERT(sizeof(JfgFrontGlobalFlags) == 0x80, "JfgFrontGlobalFlags must be 128 bytes");
STATIC_ASSERT(offsetof(JfgFrontGlobalFlags, fields.display_options_6C) == 0x6C, "JfgFrontGlobalFlags.display_options_6C offset mismatch");

/* 10-byte model vertex record used by collision polygon queries. */
typedef struct Wave3bMenuRenderJfgHitVertexV2 {
    s16 x;
    s16 y;
    s16 z;
    u8 color[4];
} Wave3bMenuRenderJfgHitVertexV2;

STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitVertexV2) == 0x0A, "JfgHitVertex must be 10 bytes");

/* 16-byte model triangle record with 3 vertex indices starting at offset 1. */
typedef struct Wave3bMenuRenderJfgHitTriV2 {
    u8 flags_00;
    u8 vtx_indices[3];
    u8 pad_04[0x0C];
} Wave3bMenuRenderJfgHitTriV2;

STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitTriV2) == 0x10, "JfgHitTri must be 16 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitTriV2, vtx_indices) == 0x01, "JfgHitTri.vtx_indices offset mismatch");

/* 16-byte model batch header holding the starting vertex index at offset 6. */
typedef struct Wave3bMenuRenderJfgHitBatch {
    u8 pad_00[0x06];
    s16 vtx_start;
    u8 pad_08[0x08];
} Wave3bMenuRenderJfgHitBatch;

STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitBatch) == 0x10, "JfgHitBatch must be 16 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitBatch, vtx_start) == 0x06, "JfgHitBatch.vtx_start offset mismatch");

/* 14-byte per-triangle collision metadata entry. */
typedef struct JfgHitTriMeta {
    u16 surface_idx;
    u8 pad_02[0x0C];
} JfgHitTriMeta;

STATIC_ASSERT(sizeof(JfgHitTriMeta) == 0x0E, "JfgHitTriMeta must be 14 bytes");

/* 16-byte collision surface descriptor entry. */
typedef struct JfgHitSurfaceEntry {
    u8 data[0x10];
} JfgHitSurfaceEntry;

STATIC_ASSERT(sizeof(JfgHitSurfaceEntry) == 0x10, "JfgHitSurfaceEntry must be 16 bytes");

/* Collision surface and ledge-flag table attached to a model or instance. */
typedef struct Wave3bMenuRenderJfgHitCollisionData {
    JfgHitTriMeta *tri_meta;
    u8 pad_04[0x04];
    u8 *tri_flags;
    JfgHitSurfaceEntry *surface_table;
} Wave3bMenuRenderJfgHitCollisionData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitCollisionData, tri_meta) == 0x00, "JfgHitCollisionData.tri_meta offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitCollisionData, tri_flags) == 0x08, "JfgHitCollisionData.tri_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitCollisionData, surface_table) == 0x0C, "JfgHitCollisionData.surface_table offset mismatch");
#endif

/* Model geometry header referenced by JfgHitModelInst. */
typedef struct JfgHitModel {
    u8 pad_00[0x20];
    Wave3bMenuRenderJfgHitTriV2 *triangles;
    Wave3bMenuRenderJfgHitBatch *batches;
    u8 pad_28[0x38];
    Wave3bMenuRenderJfgHitCollisionData *default_hit_data;
} JfgHitModel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitModel, triangles) == 0x20, "JfgHitModel.triangles offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModel, batches) == 0x24, "JfgHitModel.batches offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModel, default_hit_data) == 0x60, "JfgHitModel.default_hit_data offset mismatch");
#endif

/* Per-object model instance referenced by obj->models[model_slot]. */
typedef struct Wave3bMenuRenderJfgHitModelInstV3 {
    JfgHitModel *model;
    Wave3bMenuRenderJfgHitVertexV2 *vertices;
    u8 pad_08[0x04];
    Wave3bMenuRenderJfgHitCollisionData *hit_data;
} Wave3bMenuRenderJfgHitModelInstV3;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInstV3, model) == 0x00, "JfgHitModelInst.model offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInstV3, vertices) == 0x04, "JfgHitModelInst.vertices offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInstV3, hit_data) == 0x0C, "JfgHitModelInst.hit_data offset mismatch");
#endif

/* Object transform, bounding box, and model-slot collision state at obj->hit_state (+0x5C). */
typedef struct Wave3bMenuRenderJfgHitObjState {
    Mtx44 inv_matrices[2];
    Mtx44 fwd_matrices[2];
    f32 aabb_min[3];
    f32 aabb_max[3];
    f32 pad_118;
    f32 y_threshold;
    u8 pad_120[0x0B];
    u8 active_mtx_idx;
    s16 crate_active;
    u8 pad_12E[0x05];
    u8 model_slot;
} Wave3bMenuRenderJfgHitObjState;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, inv_matrices) == 0x00, "JfgHitObjState.inv_matrices offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, fwd_matrices) == 0x80, "JfgHitObjState.fwd_matrices offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, aabb_min) == 0x100, "JfgHitObjState.aabb_min offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, aabb_max) == 0x10C, "JfgHitObjState.aabb_max offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, y_threshold) == 0x11C, "JfgHitObjState.y_threshold offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, active_mtx_idx) == 0x12B, "JfgHitObjState.active_mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, crate_active) == 0x12C, "JfgHitObjState.crate_active offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjState, model_slot) == 0x133, "JfgHitObjState.model_slot offset mismatch");

/* Object hitbox flags block at obj->hitbox (+0x4C). */
typedef struct Wave3bMenuRenderJfgHitboxV2 {
    u8 pad_00[0x0A];
    u16 flags_0A;
} Wave3bMenuRenderJfgHitboxV2;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitboxV2, flags_0A) == 0x0A, "JfgHitbox.flags_0A offset mismatch");

/* Crate runtime state block at obj->crate_state (+0x68). */
typedef struct JfgCrateState {
    s16 timer;
    u8 pad_02[0x1A];
    s32 triggered;
} JfgCrateState;

STATIC_ASSERT(offsetof(JfgCrateState, timer) == 0x00, "JfgCrateState.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgCrateState, triggered) == 0x1C, "JfgCrateState.triggered offset mismatch");

/* Object header slice used by hitGetLedgeCrossed, hitGetAdjacentLedge, and hitCrateCheck. */
typedef struct Wave3bMenuRenderJfgHitObjectV2 {
    u8 pad_00[0x10];
    f32 pos_y;
    u8 pad_14[0x34];
    s16 obj_type;
    s16 model_id;
    Wave3bMenuRenderJfgHitboxV2 *hitbox;
    u8 pad_50[0x0C];
    Wave3bMenuRenderJfgHitObjState *hit_state;
    u8 pad_60[0x08];
    JfgCrateState *crate_state;
    Wave3bMenuRenderJfgHitModelInstV3 **models;
} Wave3bMenuRenderJfgHitObjectV2;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjectV2, pos_y) == 0x10, "JfgHitObject.pos_y offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjectV2, obj_type) == 0x48, "JfgHitObject.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjectV2, hitbox) == 0x4C, "JfgHitObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjectV2, hit_state) == 0x5C, "JfgHitObject.hit_state offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjectV2, crate_state) == 0x68, "JfgHitObject.crate_state offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjectV2, models) == 0x6C, "JfgHitObject.models offset mismatch");
#endif

/* 32-byte ledge edge query/output record used by hitGetLedgeCrossed and hitGetAdjacentLedge. */
typedef struct JfgHitLedgeInfo {
    Vec3f v0;
    Vec3f v1;
    f32 edge_t;
    s32 surface_ptr;
} JfgHitLedgeInfo;

STATIC_ASSERT(sizeof(JfgHitLedgeInfo) == 0x20, "JfgHitLedgeInfo must be 32 bytes");
STATIC_ASSERT(offsetof(JfgHitLedgeInfo, v0) == 0x00, "JfgHitLedgeInfo.v0 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitLedgeInfo, v1) == 0x0C, "JfgHitLedgeInfo.v1 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitLedgeInfo, edge_t) == 0x18, "JfgHitLedgeInfo.edge_t offset mismatch");
STATIC_ASSERT(offsetof(JfgHitLedgeInfo, surface_ptr) == 0x1C, "JfgHitLedgeInfo.surface_ptr offset mismatch");

/* Zero-cast ABI adapters for frontend option globals and hit polylist tables. */
static inline JfgFrontGlobalFlags *frontGetGlobalFlags(void) {
    OpaquePtr raw = &globalflags;
    return raw;
}

static inline u8 frontGetStereoOutputType(s32 mode) {
    OpaquePtr raw = &gEngineDataVar_352;
    const u8 *output_types = raw;
    return output_types[mode];
}

static inline u8 frontGetPlayerTargetControl(s32 player_idx) {
    OpaquePtr raw = &gEngineStateVar_432;
    const u8 *target_controls = raw;
    return target_controls[player_idx & JFG_FRONT_PLAYER_MASK];
}

static inline const s32 *hitGetPolylistObjs(void) {
    OpaquePtr raw = gEngineStateVar_586;
    return raw;
}

static inline const s16 *hitGetPolylistBatches(void) {
    OpaquePtr raw = gEngineStateVar_587;
    return raw;
}

static inline const s16 *hitGetPolylistTris(void) {
    OpaquePtr raw = gEngineStateVar_588;
    return raw;
}

static inline Wave3bMenuRenderJfgHitObjectV2 *const *hitGetCrateCandidates(void) {
    OpaquePtr raw = gEngineStateVar_582;
    return raw;
}

static inline Wave3bMenuRenderJfgHitObjectV2 *hitDecodePolylistObj(s32 entry_word, s32 *out_obj_word) {
    u32 obj_addr = ((u32)entry_word) | JFG_HIT_KSEG0_BIT;
    if (out_obj_word != NULL) {
        *out_obj_word = (s32)obj_addr;
    }
    return (Wave3bMenuRenderJfgHitObjectV2 *)(uintptr_t)obj_addr;
}

static inline s32 hitSurfaceEntryWord(const JfgHitSurfaceEntry *entry) {
    return (s32)(uintptr_t)entry;
}

static inline const f32 *hitWordToConstF32Ptr(s32 addr_word) {
    return (const f32 *)(uintptr_t)(u32)addr_word;
}

static inline const Wave3bMenuRenderJfgHitObjectV2 *hitWordToObjPtr(s32 addr_word) {
    return (const Wave3bMenuRenderJfgHitObjectV2 *)(uintptr_t)(u32)addr_word;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B09_H */
