#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B05_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B05_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed collision/object structures, constants, and ABI adapters for
 * planet_map.c (menu_helper_20) and planet_map_6.c (hitSquashCheck).
 */

/* Object type IDs dispatched in object-pair collision handling. */
#define JFG_COLL_OBJ_TYPE_PLAYER          1
#define JFG_COLL_OBJ_TYPE_CARRYABLE       2
#define JFG_COLL_OBJ_TYPE_SHOT_LOW        0x18
#define JFG_COLL_OBJ_TYPE_TERRAIN_SOLID   0x37
#define JFG_COLL_OBJ_TYPE_SPECIAL_3D      0x3D
#define JFG_COLL_OBJ_TYPE_ALLY_40         0x40
#define JFG_COLL_OBJ_TYPE_TRIGGER_57      0x57
#define JFG_COLL_OBJ_TYPE_IGNORE_86       0x86
#define JFG_COLL_OBJ_TYPE_IGNORED_97      0x97
#define JFG_COLL_OBJ_TYPE_PICKUP_OR_SHOT  0x99
#define JFG_COLL_OBJ_TYPE_MINE_9A         0x9A
#define JFG_COLL_OBJ_TYPE_CRATE_9B        0x9B
#define JFG_COLL_OBJ_TYPE_SHOT_9C         0x9C
#define JFG_COLL_OBJ_TYPE_HAZARD_A1       0xA1
#define JFG_COLL_OBJ_TYPE_LINKED_A6       0xA6
#define JFG_COLL_OBJ_TYPE_LINKED_A7       0xA7

/* Misc collision/effect constants. */
#define JFG_COLL_PLAYER_MODE_MASK         0x03
#define JFG_COLL_PLAYER_SPECIAL_MODEL     0x2CE
#define JFG_COLL_HITBOX_FLAG_ACTIVE       0x0001U
#define JFG_COLL_HITBOX_FLAG_COLLIDED     0x0020U
#define JFG_COLL_TYPE_FLAG_PASSTHROUGH    0x8000U
#define JFG_COLL_PICKUP_FLAG_OWNER_HIT    0x25U
#define JFG_COLL_PICKUP_FLAG_OTHER_HIT    0x21U
#define JFG_COLL_PICKUP_FLAG_NO_SOLID     0x20U
#define JFG_COLL_SHOT_FLAG_DETONATED      0x04U
#define JFG_COLL_STATE_FLAG_BIT3          0x08U
#define JFG_COLL_HAZARD_FLAG_NO_LOCK      0x01U
#define JFG_COLL_PLAYER_FLAG_190_HIT      0x80U
#define JFG_COLL_HITBOX_MODE_2D_XZ        2
#define JFG_COLL_CARRY_RADIUS             12.0f
#define JFG_COLL_DITTY_PICKUP             0x0D
#define JFG_COLL_SFX_MINE_POP             0x22U
#define JFG_COLL_SFX_SHOT_HIT             0x9AU
#define JFG_COLL_SFX_FLAG_WORLD_POS       0x04U
#define JFG_COLL_EXPLOSION_MINE           0x10
#define JFG_COLL_EXPLOSION_HAZARD         0x0E
#define JFG_COLL_EXPLOSION_POWER          0x64
#define JFG_COLL_WEAPON_INDEX_9           9
#define JFG_COLL_MOOD_ALERT               9
#define JFG_COLL_STATE_SUBMODE_5          5
#define JFG_COLL_BATCH_SKIP_FLAGS         0x880
#define JFG_COLL_TRI_MASK_BYTE0           0x0000FF
#define JFG_COLL_TRI_MASK_BYTE1           0x00FF00
#define JFG_COLL_TRI_MASK_BYTE2           0xFF0000
#define JFG_COLL_EDGE_PLANE_SIGN_BIT      0x8000U

/* Plane equation (normal xyz + d) used by collision meshes. */
typedef struct JfgHitPlane {
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
} JfgHitPlane;
STATIC_ASSERT(sizeof(JfgHitPlane) == 0x10, "JfgHitPlane must be 16 bytes");

/* Collision triangle plane/edge-plane indices (14 bytes per triangle). */
typedef struct JfgHitTriEdges {
    u16 plane_idx;
    u16 edge_planes[3];
    u16 trailing_words[3];
} JfgHitTriEdges;
STATIC_ASSERT(sizeof(JfgHitTriEdges) == 0x0E, "JfgHitTriEdges must be 14 bytes");

/* Collision mesh block containing triangle plane mappings and bounds masks. */
typedef struct JfgHitMesh {
    JfgHitTriEdges *tris;
    s32 *tri_masks;
    s32 reserved_08;
    JfgHitPlane *planes;
} JfgHitMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitMesh, tri_masks) == 0x04, "JfgHitMesh.tri_masks offset mismatch");
STATIC_ASSERT(offsetof(JfgHitMesh, planes) == 0x0C, "JfgHitMesh.planes offset mismatch");
#endif

/* 10-byte vertex entry in a collision model's vertex buffer. */
typedef struct JfgModelVertex {
    s16 x;
    s16 y;
    s16 z;
    u16 reserved_06[2];
} JfgModelVertex;
STATIC_ASSERT(sizeof(JfgModelVertex) == 0x0A, "JfgModelVertex must be 10 bytes");

/* 16-byte triangle entry storing 3 vertex indices at +0x01..+0x03. */
typedef struct JfgModelTri {
    u8 flags_00;
    u8 vert_idx[3];
    u8 reserved_04[0x0C];
} JfgModelTri;
STATIC_ASSERT(sizeof(JfgModelTri) == 0x10, "JfgModelTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgModelTri, vert_idx) == 0x01, "JfgModelTri.vert_idx offset mismatch");

/* 16-byte model batch descriptor (batches[i + 1].tri_start serves as tri_end). */
typedef struct Wave3bMenuRenderJfgModelBatch {
    u8 reserved_00[0x06];
    s16 vert_base;
    s16 tri_start;
    s16 reserved_0A;
    s32 flags;
} Wave3bMenuRenderJfgModelBatch;
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgModelBatch) == 0x10, "JfgModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelBatch, vert_base) == 0x06, "JfgModelBatch.vert_base offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelBatch, tri_start) == 0x08, "JfgModelBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelBatch, flags) == 0x0C, "JfgModelBatch.flags offset mismatch");

/* Static model geometry header referenced by JfgCollModelInst->model_data. */
typedef struct Wave3bMenuRenderJfgModelData {
    u8 reserved_00[0x16];
    s16 batch_count;
    u8 reserved_18[0x08];
    JfgModelTri *tris;
    Wave3bMenuRenderJfgModelBatch *batches;
    u8 reserved_28[0x38];
    JfgHitMesh *hit_mesh;
} Wave3bMenuRenderJfgModelData;
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelData, batch_count) == 0x16, "JfgModelData.batch_count offset mismatch");

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelData, tris) == 0x20, "JfgModelData.tris offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelData, batches) == 0x24, "JfgModelData.batches offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgModelData, hit_mesh) == 0x60, "JfgModelData.hit_mesh offset mismatch");
#endif

/* Per-instance model geometry wrapper referenced by obj->model_links[idx]. */
typedef struct JfgCollModelInst {
    Wave3bMenuRenderJfgModelData *model_data;
    JfgModelVertex *verts;
    s32 reserved_08;
    JfgHitMesh *hit_mesh;
    u8 reserved_10[0x7C];
    u8 mod_bounds;
} JfgCollModelInst;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCollModelInst, verts) == 0x04, "JfgCollModelInst.verts offset mismatch");
STATIC_ASSERT(offsetof(JfgCollModelInst, hit_mesh) == 0x0C, "JfgCollModelInst.hit_mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgCollModelInst, mod_bounds) == 0x8C, "JfgCollModelInst.mod_bounds offset mismatch");
#endif

/* Double-buffered inverse/forward 4x4 matrices and world AABB on obj->render_state (+0x5C). */
typedef struct JfgCollRenderState {
    Mtx44 inv_matrices[2];
    Mtx44 fwd_matrices[2];
    f32 bbox_min[3];
    f32 bbox_max[3];
    u8 reserved_118[0x13];
    u8 active_mtx_idx;
    s16 coll_enabled;
    u8 reserved_12E[0x05];
    u8 model_idx;
} JfgCollRenderState;
STATIC_ASSERT(offsetof(JfgCollRenderState, fwd_matrices) == 0x80, "JfgCollRenderState.fwd_matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgCollRenderState, bbox_min) == 0x100, "JfgCollRenderState.bbox_min offset mismatch");
STATIC_ASSERT(offsetof(JfgCollRenderState, bbox_max) == 0x10C, "JfgCollRenderState.bbox_max offset mismatch");
STATIC_ASSERT(offsetof(JfgCollRenderState, active_mtx_idx) == 0x12B, "JfgCollRenderState.active_mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgCollRenderState, coll_enabled) == 0x12C, "JfgCollRenderState.coll_enabled offset mismatch");
STATIC_ASSERT(offsetof(JfgCollRenderState, model_idx) == 0x133, "JfgCollRenderState.model_idx offset mismatch");

/* Object type definition header pointed to by obj->type_info (+0x40). */
typedef struct JfgCollObjTypeInfo {
    u8 reserved_00[0x14];
    u16 flags_14;
    u8 reserved_16[0x19];
    u8 param_2F;
} JfgCollObjTypeInfo;
STATIC_ASSERT(offsetof(JfgCollObjTypeInfo, flags_14) == 0x14, "JfgCollObjTypeInfo.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObjTypeInfo, param_2F) == 0x2F, "JfgCollObjTypeInfo.param_2F offset mismatch");

/* Collision hitbox/capsule descriptor pointed to by obj->hitbox (+0x4C). */
typedef struct JfgCollHitbox {
    u8 reserved_00[0x06];
    s16 flags_06;
    u8 reserved_08[0x02];
    u16 flags_0A;
    Vec3f pos;
    Vec3f anchor;
    f32 radius;
    u8 reserved_28[0x08];
    u8 mode_30;
    u8 reserved_31[0x03];
    f32 inv_mass;
    u8 reserved_38[0x04];
    OpaquePtr collided_obj;
    OpaquePtr spheres;
} JfgCollHitbox;
STATIC_ASSERT(offsetof(JfgCollHitbox, flags_06) == 0x06, "JfgCollHitbox.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, flags_0A) == 0x0A, "JfgCollHitbox.flags_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, pos) == 0x0C, "JfgCollHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, anchor) == 0x18, "JfgCollHitbox.anchor offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, radius) == 0x24, "JfgCollHitbox.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, mode_30) == 0x30, "JfgCollHitbox.mode_30 offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, inv_mass) == 0x34, "JfgCollHitbox.inv_mass offset mismatch");

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCollHitbox, collided_obj) == 0x3C, "JfgCollHitbox.collided_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgCollHitbox, spheres) == 0x40, "JfgCollHitbox.spheres offset mismatch");
#endif

/* Core collision object layout used by menu_helper_20 and hitSquashCheck. */
typedef struct JfgCollObj {
    u8 reserved_00[0x08];
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x21];
    s8 active_39;
    u8 reserved_3A[0x06];
    JfgCollObjTypeInfo *type_info;
    u8 reserved_44[0x04];
    s16 obj_type;
    s16 model_id;
    JfgCollHitbox *hitbox;
    u8 reserved_50[0x04];
    f32 *health_ptr;
    u8 reserved_58[0x04];
    JfgCollRenderState *render_state;
    u8 reserved_60[0x08];
    OpaquePtr state_ptr;
    JfgCollModelInst **model_links;
    u8 reserved_70[0x30];
    u8 queued_for_removal;
} JfgCollObj;
STATIC_ASSERT(offsetof(JfgCollObj, scale) == 0x08, "JfgCollObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, pos) == 0x0C, "JfgCollObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, active_39) == 0x39, "JfgCollObj.active_39 offset mismatch");

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCollObj, type_info) == 0x40, "JfgCollObj.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, obj_type) == 0x48, "JfgCollObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, model_id) == 0x4A, "JfgCollObj.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, hitbox) == 0x4C, "JfgCollObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, health_ptr) == 0x54, "JfgCollObj.health_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, render_state) == 0x5C, "JfgCollObj.render_state offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, state_ptr) == 0x68, "JfgCollObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, model_links) == 0x6C, "JfgCollObj.model_links offset mismatch");
STATIC_ASSERT(offsetof(JfgCollObj, queued_for_removal) == 0xA0, "JfgCollObj.queued_for_removal offset mismatch");
#endif

/* Player state slice referenced at obj->state_ptr (+0x68) when obj_type == 1. */
typedef struct JfgPlayerCollState {
    s8 player_idx;
    s8 sub_mode;
    u8 reserved_02[0x18E];
    u8 flags_190;
    u8 reserved_191[0x37B];
    OpaquePtr vehicle_obj;
} JfgPlayerCollState;
STATIC_ASSERT(offsetof(JfgPlayerCollState, sub_mode) == 0x01, "JfgPlayerCollState.sub_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCollState, flags_190) == 0x190, "JfgPlayerCollState.flags_190 offset mismatch");

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerCollState, vehicle_obj) == 0x50C, "JfgPlayerCollState.vehicle_obj offset mismatch");
#endif

/* Carryable object state slice (+0x68) when obj_type == 2. */
typedef struct JfgCarryCollState {
    Vec3f offset_pos;
} JfgCarryCollState;
STATIC_ASSERT(sizeof(JfgCarryCollState) == 0x0C, "JfgCarryCollState must be 12 bytes");

/* Projectile/hazard state slice (+0x68) when obj_type == 0x18. */
typedef struct JfgHazardCollState {
    union {
        u32 flags_word;
        struct {
            u8 pad_00;
            u8 pad_01;
            u8 flags_02;
            u8 pad_03;
        } bytes;
    } head;
} JfgHazardCollState;
STATIC_ASSERT(sizeof(JfgHazardCollState) == 4, "JfgHazardCollState must be 4 bytes");
STATIC_ASSERT(offsetof(JfgHazardCollState, head.bytes.flags_02) == 2, "JfgHazardCollState.flags_02 offset mismatch");

/* Weapon/pickup state slice (+0x68) when obj_type >= 0x99. */
typedef struct JfgWeaponCollState {
    OpaquePtr owner_obj;
    OpaquePtr latched_obj;
    s16 timer_08;
    u8 reserved_0A[0x78];
    u8 flags_82;
    u8 reserved_83[0x1D];
    OpaquePtr linked_obj;
} JfgWeaponCollState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWeaponCollState, latched_obj) == 0x04, "JfgWeaponCollState.latched_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponCollState, timer_08) == 0x08, "JfgWeaponCollState.timer_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponCollState, flags_82) == 0x82, "JfgWeaponCollState.flags_82 offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponCollState, linked_obj) == 0xA0, "JfgWeaponCollState.linked_obj offset mismatch");
#endif

/* Hit result struct returned from TrapDanglingJump overlay callback. */
typedef struct JfgTrapHitState {
    u8 reserved_00[0x24];
    u32 flags_24;
} JfgTrapHitState;
STATIC_ASSERT(offsetof(JfgTrapHitState, flags_24) == 0x24, "JfgTrapHitState.flags_24 offset mismatch");

/* Game character stats returned by mainGetGameCharacter. */
typedef struct JfgGameCharStats {
    u8 reserved_00[0x26];
    u16 ammo_count;
    u8 reserved_28[0x1E];
    u16 max_ammo;
} JfgGameCharStats;
STATIC_ASSERT(offsetof(JfgGameCharStats, ammo_count) == 0x26, "JfgGameCharStats.ammo_count offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharStats, max_ammo) == 0x46, "JfgGameCharStats.max_ammo offset mismatch");

/* Zero-cast ABI adapters for game_api.h signatures. */
static inline JfgCollObj *jfgBytePtrAsCollObj(BytePtr raw) {
    OpaquePtr opaque = raw;
    return opaque;
}

static inline JfgCollObj *jfgF32BitsAsCollObj(f32 bits) {
    u32 raw_bits = 0U;
    memcpy(&raw_bits, &bits, sizeof(raw_bits));
    return (JfgCollObj *)(uintptr_t)raw_bits;
}

static inline JfgCollHitbox *jfgF32BitsAsCollHitbox(f32 bits) {
    u32 raw_bits = 0U;
    memcpy(&raw_bits, &bits, sizeof(raw_bits));
    return (JfgCollHitbox *)(uintptr_t)raw_bits;
}

static inline OpaquePtr jfgS32AsOpaquePtr(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline JfgCollObj *jfgS32AsCollObj(s32 val) {
    OpaquePtr raw = (OpaquePtr)(uintptr_t)(u32)val;
    return raw;
}

static inline s32 *jfgOpaqueAsS32Ptr(OpaquePtr ptr) {
    return (s32 *)ptr;
}

static inline s32 *jfgS32AsPtr(s32 val) {
    return (s32 *)(uintptr_t)(u32)val;
}

static inline void jfgSndPlayXYZPos(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, handle_out);
}

static inline void jfgDecapitatePlayerObj(JfgCollObj *player_obj) {
    controlDecapitatePlayer((s32)(uintptr_t)player_obj);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B05_H */
