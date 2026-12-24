#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B08_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B08_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed collision, hit-model, and multiplayer scoring structures and ABI adapters
 * for menu/planet_map_ops.c and menu/hit_model_raycast.c (batch wave3b_menu_render_b08).
 */

#define JFG_HIT_MAX_PLAYERS       4
#define JFG_HIT_MAX_CANDIDATES    16
#define JFG_HIT_OBJ_TYPE_PLAYER   1
#define JFG_HIT_OBJ_TYPE_RAY      2
#define JFG_HIT_OBJ_TYPE_DYNAMIC  0x37
#define JFG_HIT_OBJ_TYPE_OWNER    0x76
#define JFG_HIT_OBJ_TYPE_TARGET   0x78
#define JFG_HIT_OBJ_TYPE_PROJ_9E  0x9E
#define JFG_HIT_OBJ_TYPE_PROJ_A2  0xA2
#define JFG_HIT_OBJ_TYPE_PROJ_A3  0xA3
#define JFG_HIT_OBJ_TYPE_PROJ_A8  0xA8
#define JFG_HIT_MODEL_ID_SPECIAL  0x245
#define JFG_HIT_MULTI_LIVES_MASK  0x30U
#define JFG_HIT_DEF_FLAG_ACTIVE   0x01U
#define JFG_HIT_ROT_ALIGN_MASK    0xFFF0
#define JFG_HIT_EDGE_FLIP_BIT     0x8000U
#define JFG_HIT_SUB_ID_DEFAULT    0xFF
#define JFG_HIT_KILL_SFX_ID       0x9F

/* 12-byte 16-bit axis-aligned bounding box (track block or local hit model). */
typedef struct Wave3bMenuRenderJfgHitBox16 {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} Wave3bMenuRenderJfgHitBox16;
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitBox16) == 0x0C, "JfgHitBox16 must be 12 bytes");

/* Dual Vec3f ray endpoints stored in ray-object state_ptr (obj_type == 2). */
typedef struct JfgHitRayState {
    Vec3f end;
    Vec3f start;
} JfgHitRayState;
STATIC_ASSERT(sizeof(JfgHitRayState) == 0x18, "JfgHitRayState must be 24 bytes");

/* Raycast query descriptor passed to menu_helper_21. */
typedef struct Wave3bMenuRenderJfgHitRayQueryV2 {
    u8 reserved_00[0x0C];
    Vec3f end;
    Vec3f start;
    f32 scale_24;
    f32 scale_28;
} Wave3bMenuRenderJfgHitRayQueryV2;
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitRayQueryV2, end) == 0x0C, "JfgHitRayQuery.end offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitRayQueryV2, start) == 0x18, "JfgHitRayQuery.start offset mismatch");
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitRayQueryV2) == 0x2C, "JfgHitRayQuery must be 44 bytes");

/* Double-buffered inverse/forward hit-model transform & world AABB state (0x134 bytes). */
typedef struct JfgHitModelState {
    Mtx44 inv_mtx[2];       /* 0x000..0x07F */
    Mtx44 fwd_mtx[2];       /* 0x080..0x0FF */
    Vec3f world_bounds_min; /* 0x100..0x10B */
    Vec3f world_bounds_max; /* 0x10C..0x117 */
    Vec3f prev_pos;         /* 0x118..0x123 */
    s16 prev_rot_z;         /* 0x124 */
    s16 prev_rot_y;         /* 0x126 */
    s16 prev_rot_x;         /* 0x128 */
    u8 was_hit;             /* 0x12A */
    u8 mtx_parity;          /* 0x12B */
    s16 moved_flag;         /* 0x12C */
    s16 hit_state_12E;          /* 0x12E */
    s16 accum_damage;       /* 0x130 */
    s8 hit_flag_132;           /* 0x132 */
    u8 active_model_idx;    /* 0x133 */
} JfgHitModelState;
STATIC_ASSERT(offsetof(JfgHitModelState, fwd_mtx) == 0x80, "JfgHitModelState.fwd_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, world_bounds_min) == 0x100, "JfgHitModelState.world_bounds_min offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, world_bounds_max) == 0x10C, "JfgHitModelState.world_bounds_max offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, prev_pos) == 0x118, "JfgHitModelState.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, prev_rot_z) == 0x124, "JfgHitModelState.prev_rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, prev_rot_y) == 0x126, "JfgHitModelState.prev_rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, prev_rot_x) == 0x128, "JfgHitModelState.prev_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, was_hit) == 0x12A, "JfgHitModelState.was_hit offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, mtx_parity) == 0x12B, "JfgHitModelState.mtx_parity offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, moved_flag) == 0x12C, "JfgHitModelState.moved_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, accum_damage) == 0x130, "JfgHitModelState.accum_damage offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelState, active_model_idx) == 0x133, "JfgHitModelState.active_model_idx offset mismatch");
STATIC_ASSERT(sizeof(JfgHitModelState) == 0x134, "JfgHitModelState must be 308 bytes");

/* 14-byte collision triangle plane & edge-plane indices. */
typedef struct Wave3bMenuRenderJfgHitTri {
    u16 plane_idx;
    u16 edge_planes[3];
    u16 reserved_08[3];
} Wave3bMenuRenderJfgHitTri;
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitTri) == 0x0E, "JfgHitTri must be 14 bytes");

/* 16-byte model batch descriptor; tri_end is batches[i + 1].tri_start (+0x18 from batch i). */
typedef struct JfgHitBatch {
    u8 reserved_00[0x08];
    s16 tri_start;
    u16 reserved_0A;
    s32 flags;
} JfgHitBatch;
STATIC_ASSERT(sizeof(JfgHitBatch) == 0x10, "JfgHitBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHitBatch, tri_start) == 0x08, "JfgHitBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBatch, flags) == 0x0C, "JfgHitBatch.flags offset mismatch");

/* Collision mesh data block referenced by slot->hit_data or model_def->hit_data. */
typedef struct JfgHitData {
    Wave3bMenuRenderJfgHitTri *tris;
    s32 *tri_masks;
    u32 reserved_08;
    Vec4f *planes;
} JfgHitData;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitData, planes) == 0x0C, "JfgHitData.planes offset mismatch");
#endif

/* Model definition header referenced by slot->def (+0x00). */
typedef struct Wave3bMenuRenderJfgHitModelDefV3 {
    u8 reserved_00[0x16];
    s16 num_batches;
    u8 reserved_18[0x0C];
    JfgHitBatch *batches;
    u8 reserved_28[0x38];
    JfgHitData *hit_data;
} Wave3bMenuRenderJfgHitModelDefV3;
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV3, num_batches) == 0x16, "JfgHitModelDef.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV3, batches) == 0x24, "JfgHitModelDef.batches offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDefV3, hit_data) == 0x60, "JfgHitModelDef.hit_data offset mismatch");
#endif

/* Per-slot collision model entry pointed to by obj->model_slots[idx]. */
typedef struct JfgHitModelSlot {
    Wave3bMenuRenderJfgHitModelDefV3 *def;
    u8 reserved_04[0x08];
    JfgHitData *hit_data;
    u8 reserved_10[0x7C];
    Wave3bMenuRenderJfgHitBox16 local_bounds;
} JfgHitModelSlot;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitModelSlot, hit_data) == 0x0C, "JfgHitModelSlot.hit_data offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelSlot, local_bounds) == 0x8C, "JfgHitModelSlot.local_bounds offset mismatch");
#endif

/* Object type definition slice pointed to by obj->type_info (+0x40). */
typedef struct Wave3bMenuRenderJfgHitObjTypeInfo {
    u8 reserved_00[0x71];
    s8 default_model_idx;
} Wave3bMenuRenderJfgHitObjTypeInfo;
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitObjTypeInfo, default_model_idx) == 0x71, "JfgHitObjTypeInfo.default_model_idx offset mismatch");

/* Object instance definition slice pointed to by obj->def (+0x4C). */
typedef struct JfgHitObjDef {
    u8 reserved_00[0x06];
    s16 damage_06;
    u16 reserved_08;
    u16 flags_0A;
} JfgHitObjDef;
STATIC_ASSERT(offsetof(JfgHitObjDef, damage_06) == 0x06, "JfgHitObjDef.damage_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjDef, flags_0A) == 0x0A, "JfgHitObjDef.flags_0A offset mismatch");

/* Player state prefix referenced by player_obj->state_ptr (+0x68). */
typedef struct JfgHitPlayerState {
    s8 player_idx;
    u8 reserved_01[3];
} JfgHitPlayerState;

/* Projectile state slice referencing its firing owner at +0x70. */
typedef struct JfgHitProjState {
    u8 reserved_00[0x70];
    OpaquePtr owner_obj;
} JfgHitProjState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitProjState, owner_obj) == 0x70, "JfgHitProjState.owner_obj offset mismatch");
#endif

/* Owner scoring state updated on lethal hit in multiplayer. */
typedef struct JfgHitOwnerState {
    u32 reserved_00;
    u16 count_a;
    u16 count_b;
    s32 diff;
} JfgHitOwnerState;
STATIC_ASSERT(offsetof(JfgHitOwnerState, count_a) == 0x04, "JfgHitOwnerState.count_a offset mismatch");
STATIC_ASSERT(offsetof(JfgHitOwnerState, count_b) == 0x06, "JfgHitOwnerState.count_b offset mismatch");
STATIC_ASSERT(offsetof(JfgHitOwnerState, diff) == 0x08, "JfgHitOwnerState.diff offset mismatch");

/* Core hit-capable object layout matching Rareware's object struct. */
typedef struct JfgHitEntity {
    JfgTransform xfm;
    u8 reserved_18[0x16];
    s16 block_id;
    u8 reserved_30[0x0A];
    s8 model_slot_idx;
    u8 reserved_3B[5];
    Wave3bMenuRenderJfgHitObjTypeInfo *type_info;
    u32 reserved_44;
    s16 obj_type;
    s16 model_id;
    JfgHitObjDef *def;
    u8 reserved_50[0x0C];
    JfgHitModelState *hit_state;
    u8 reserved_60[0x08];
    OpaquePtr state_ptr;
    JfgHitModelSlot **model_slots;
} JfgHitEntity;
STATIC_ASSERT(offsetof(JfgHitEntity, block_id) == 0x2E, "JfgHitEntity.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, model_slot_idx) == 0x3A, "JfgHitEntity.model_slot_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitEntity, type_info) == 0x40, "JfgHitEntity.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, obj_type) == 0x48, "JfgHitEntity.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, model_id) == 0x4A, "JfgHitEntity.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, def) == 0x4C, "JfgHitEntity.def offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, hit_state) == 0x5C, "JfgHitEntity.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, state_ptr) == 0x68, "JfgHitEntity.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHitEntity, model_slots) == 0x6C, "JfgHitEntity.model_slots offset mismatch");
#endif

/* Raycast intersection output record populated by hitNearestIntersection (44 bytes). */
typedef struct Wave3bMenuRenderJfgHitResult {
    JfgHitEntity *hit_obj;
    Vec3f hit_pos;
    Vec4f hit_plane;
    f32 hit_dist;
    s32 surface_flags;
    s32 hit_sub_id;
} Wave3bMenuRenderJfgHitResult;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitResult, hit_pos) == 0x04, "JfgHitResult.hit_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitResult, hit_plane) == 0x10, "JfgHitResult.hit_plane offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitResult, hit_dist) == 0x20, "JfgHitResult.hit_dist offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitResult, surface_flags) == 0x24, "JfgHitResult.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitResult, hit_sub_id) == 0x28, "JfgHitResult.hit_sub_id offset mismatch");
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitResult) == 0x2C, "JfgHitResult must be 44 bytes");
#endif

/* Multiplayer scoreboard slot (0xA0 bytes per player at &multiPlayer). */
typedef struct JfgHitMultiPlayer {
    u16 kills_against[JFG_HIT_MAX_PLAYERS];
    u16 deaths_from[JFG_HIT_MAX_PLAYERS];
    s16 score;
    u8 character_type;
    s8 lives;
    u8 reserved_14[0x8C];
} JfgHitMultiPlayer;
STATIC_ASSERT(offsetof(JfgHitMultiPlayer, deaths_from) == 0x08, "JfgHitMultiPlayer.deaths_from offset mismatch");
STATIC_ASSERT(offsetof(JfgHitMultiPlayer, score) == 0x10, "JfgHitMultiPlayer.score offset mismatch");
STATIC_ASSERT(offsetof(JfgHitMultiPlayer, lives) == 0x13, "JfgHitMultiPlayer.lives offset mismatch");
STATIC_ASSERT(sizeof(JfgHitMultiPlayer) == 0xA0, "JfgHitMultiPlayer must be 160 bytes");

/* Internal helpers declared in planet_map_ops.c and called across the hit module. */
void menu_helper_21(OpaquePtr obj_raw, OpaquePtr ray_raw, f32 start_x, f32 start_y, f32 start_z, f32 end_x, f32 end_y, f32 end_z);
void menu_helper_22(OpaquePtr obj_raw, s32 force_update);
void menu_helper_23(OpaquePtr obj_raw);

/* Typed ABI adapters bridging game_api.h placeholder signatures without casts in .c files. */
static inline JfgHitEntity **hitGetModelList(void) {
    OpaquePtr raw = gEngineStateVar_582;
    return raw;
}

static inline s32 hitModelListAsWord(BytePtr *model_list) {
    return (s32)(intptr_t)model_list;
}

static inline JfgHitEntity **hitGetPlayerList(s32 *out_count) {
    return (JfgHitEntity **)(intptr_t)objGetPlayerlist(out_count);
}

static inline JfgHitEntity **hitEntityArrayFromWord(s32 list_addr_word) {
    return (JfgHitEntity **)(intptr_t)list_addr_word;
}

static inline const Wave3bMenuRenderJfgHitBox16 *hitGetBlockBounds(s16 block_id) {
    return (const Wave3bMenuRenderJfgHitBox16 *)(intptr_t)trackBlockDim((s32)block_id);
}

static inline JfgHitMultiPlayer *hitGetMultiPlayers(void) {
    OpaquePtr raw = &multiPlayer;
    return raw;
}

static inline void hitNotifyPlayerKilled(OpaquePtr killer_state, s32 sound_id) {
    /* TODO: overlay runlink callback takes (player_state, sound_id); game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump(killer_state, (s32 *)(intptr_t)sound_id, 0.0f);
}

static inline void hitTransformSpecialPoint(JfgHitEntity *obj, Vec3f *point) {
    /* TODO: overlay runlink callback takes (obj, &x, &y, &z); game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    OpaquePtr x_raw = &point->x;
    u32 y_bits = (u32)(uintptr_t)&point->y;
    f32 y_f32 = 0.0f;

    memcpy(&y_f32, &y_bits, sizeof(y_f32));
    TrapDanglingJump(obj, x_raw, y_f32);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B08_H */
