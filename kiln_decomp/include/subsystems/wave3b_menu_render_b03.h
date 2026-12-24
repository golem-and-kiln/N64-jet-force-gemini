#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B03_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed collision/hitbox structures, constants, and zero-cast ABI adapters
 * for hitUpdate and hitsCheckLineOfSight (batch wave3b_menu_render_b03).
 */

#define JFG_HIT_MAX_SHADOW_OBJS       0x50
#define JFG_HIT_MAX_QUEUE_OBJS        0x100

#define JFG_HIT_OBJ_TYPE_PLAYER       1
#define JFG_HIT_OBJ_TYPE_PATH_ANCHOR  2
#define JFG_HIT_OBJ_TYPE_ACTOR        0x18
#define JFG_HIT_OBJ_TYPE_PROJ_2C      0x2C
#define JFG_HIT_OBJ_TYPE_CRATE_40     0x40
#define JFG_HIT_OBJ_TYPE_TARGET_6C    0x6C
#define JFG_HIT_OBJ_TYPE_PROJ_97      0x97
#define JFG_HIT_OBJ_TYPE_BEAM_98      0x98
#define JFG_HIT_OBJ_TYPE_PROJ_99      0x99
#define JFG_HIT_OBJ_TYPE_PROJ_9B      0x9B
#define JFG_HIT_OBJ_TYPE_PROJ_9E      0x9E
#define JFG_HIT_OBJ_TYPE_PROJ_9F      0x9F
#define JFG_HIT_OBJ_TYPE_PROJ_A0      0xA0
#define JFG_HIT_OBJ_TYPE_PROJ_A2      0xA2
#define JFG_HIT_OBJ_TYPE_PROJ_A3      0xA3
#define JFG_HIT_OBJ_TYPE_PROJ_A4      0xA4
#define JFG_HIT_OBJ_TYPE_PROJ_A5      0xA5
#define JFG_HIT_OBJ_TYPE_PROJ_A8      0xA8
#define JFG_HIT_OBJ_TYPE_PROJ_AA      0xAA
#define JFG_HIT_OBJ_TYPE_PROJ_AB      0xAB
#define JFG_HIT_OBJ_TYPE_PROJ_AC      0xAC
#define JFG_HIT_OBJ_TYPE_PROJ_AD      0xAD
#define JFG_HIT_OBJ_TYPE_BEAM_AE      0xAE

#define JFG_HIT_TYPE_FLAG_HITTABLE    0x40U
#define JFG_HIT_LOS_TRACK_FLAGS       0x2000

#define JFG_HIT_ACTIVE_PUSHABLE       0x02U
#define JFG_HIT_ACTIVE_ATTACKER       0x04U
#define JFG_HIT_ACTIVE_RECORD_SHADOW  0x08U
#define JFG_HIT_ACTIVE_DEFENDER_MASK  0x13U

#define JFG_HIT_STATE_ENABLED         0x01U
#define JFG_HIT_STATE_CLEAR_MASK      0x60U

#define JFG_HIT_FLAG_WEAPON_MASK      0x0FU
#define JFG_HIT_FLAG_PLAYER_HIT       0x10U
#define JFG_HIT_FLAG_FROM_BEHIND      0x20U

#define JFG_HIT_PART_FLAG_ABSORB      0x20000000U
#define JFG_HIT_PART_FLAG_IMMUNE      0x40000000U

#define JFG_HIT_ARMOR_FULL_ATK        0x64U
#define JFG_HIT_ARMOR_FULL_HP         0xFFU
#define JFG_HIT_WEAPON_DEFAULT        0x0FU

#define JFG_HIT_ACTOR_FLAG_NO_STATS   0x08U
#define JFG_HIT_TARGET_FLAG_FRIENDLY  0x2000U

#define JFG_HIT_PLAYER_KILL_HP_MIN    0x100
#define JFG_HIT_SFX_PROJECTILE_HIT    0x98U
#define JFG_HIT_SUB_ID_SPECIAL        0xB7

typedef struct Wave3bMenuRenderJfgHitObject JfgHitObject;

/* Object type definition header pointed to by obj->type_info (+0x40). */
typedef struct JfgHitObjTypeInfo {
    u8 reserved_00[0x14];
    u16 flags_14;
    u8 reserved_16[0x19];
    u8 hit_effect_type;
} JfgHitObjTypeInfo;

STATIC_ASSERT(offsetof(JfgHitObjTypeInfo, flags_14) == 0x14, "JfgHitObjTypeInfo.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjTypeInfo, hit_effect_type) == 0x2F, "JfgHitObjTypeInfo.hit_effect_type offset mismatch");

/* Sub-hitbox part entry (52 bytes) in hitbox->parts (+0x40). */
typedef struct JfgHitPart {
    u8 reserved_00[0x2C];
    s16 damage_accum;
    u8 param_2E;
    u8 armor;
    u32 flags;
} JfgHitPart;

STATIC_ASSERT(offsetof(JfgHitPart, damage_accum) == 0x2C, "JfgHitPart.damage_accum offset mismatch");
STATIC_ASSERT(offsetof(JfgHitPart, armor) == 0x2F, "JfgHitPart.armor offset mismatch");
STATIC_ASSERT(offsetof(JfgHitPart, flags) == 0x30, "JfgHitPart.flags offset mismatch");
STATIC_ASSERT(sizeof(JfgHitPart) == 0x34, "JfgHitPart must be 52 bytes");

/* Object hitbox block pointed to by obj->hitbox (+0x4C). */
typedef struct Wave3bMenuRenderJfgHitbox {
    s16 offset_x;
    s16 offset_y;
    s16 offset_z;
    s16 hp;
    u8 hit_flags;
    u8 active_flags;
    u16 state_flags;
    Vec3f pos;
    Vec3f prev_pos;
    f32 radius_xz;
    f32 half_height;
    s16 damage_accum;
    u8 param_2E;
    u8 armor;
    u8 group_id;
    s8 last_hit_part;
    u8 reserved_32[0x0A];
    s32 hit_timer;
    JfgHitPart *parts;
} Wave3bMenuRenderJfgHitbox;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, hp) == 0x06, "JfgHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, hit_flags) == 0x08, "JfgHitbox.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, active_flags) == 0x09, "JfgHitbox.active_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, state_flags) == 0x0A, "JfgHitbox.state_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, pos) == 0x0C, "JfgHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, prev_pos) == 0x18, "JfgHitbox.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, radius_xz) == 0x24, "JfgHitbox.radius_xz offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, half_height) == 0x28, "JfgHitbox.half_height offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, last_hit_part) == 0x31, "JfgHitbox.last_hit_part offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, hit_timer) == 0x3C, "JfgHitbox.hit_timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitbox, parts) == 0x40, "JfgHitbox.parts offset mismatch");
#endif

/* Recorded object shadow transform block pointed to by obj->shadow (+0x5C). */
typedef struct JfgHitShadowState {
    u8 reserved_00[0x118];
    Vec3f pos;
    s16 rot_z;
    s16 rot_y;
    s16 rot_x;
    u8 reserved_12A[4];
    s16 active;
} JfgHitShadowState;

STATIC_ASSERT(offsetof(JfgHitShadowState, pos) == 0x118, "JfgHitShadowState.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitShadowState, rot_z) == 0x124, "JfgHitShadowState.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHitShadowState, rot_y) == 0x126, "JfgHitShadowState.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHitShadowState, rot_x) == 0x128, "JfgHitShadowState.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitShadowState, active) == 0x12E, "JfgHitShadowState.active offset mismatch");

/* Target flags block referenced by actor_state->target_obj->state_ptr (+0x68). */
typedef struct JfgHitTargetState {
    u8 reserved_00[0x28];
    u16 flags_28;
} JfgHitTargetState;

STATIC_ASSERT(offsetof(JfgHitTargetState, flags_28) == 0x28, "JfgHitTargetState.flags_28 offset mismatch");

/* Actor runtime state block referenced by obj->state_ptr when obj_type == 0x18. */
typedef struct Wave3bMenuRenderJfgHitActorState {
    u32 flags;
    u8 reserved_04[0x20];
    JfgHitObject *target_obj;
    u8 reserved_28[0x2D];
    u8 inactive_flag;
    u8 reserved_56[0x0E];
    JfgHitObject *attacker_obj;
    u8 reserved_68[0x3E];
    s16 health;
} Wave3bMenuRenderJfgHitActorState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitActorState, target_obj) == 0x24, "JfgHitActorState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitActorState, inactive_flag) == 0x55, "JfgHitActorState.inactive_flag offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitActorState, attacker_obj) == 0x64, "JfgHitActorState.attacker_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitActorState, health) == 0xA6, "JfgHitActorState.health offset mismatch");
#endif

/* Beam state block referenced by obj->state_ptr when obj_type == 0x98. */
typedef struct JfgHitBeamState98 {
    u8 reserved_00[0xA38];
    JfgHitObject *source_obj;
    u8 reserved_A3C[0x0C];
    Vec3f hit_pos;
    u8 reserved_A54[0x24];
    s16 active;
} JfgHitBeamState98;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitBeamState98, source_obj) == 0xA38, "JfgHitBeamState98.source_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBeamState98, hit_pos) == 0xA48, "JfgHitBeamState98.hit_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBeamState98, active) == 0xA78, "JfgHitBeamState98.active offset mismatch");
#endif

/* Beam state block referenced by obj->state_ptr when obj_type == 0xAE. */
typedef struct JfgHitBeamStateAE {
    u8 reserved_00[0x6C4];
    JfgHitObject *source_obj;
    Vec3f hit_pos;
} JfgHitBeamStateAE;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitBeamStateAE, source_obj) == 0x6C4, "JfgHitBeamStateAE.source_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgHitBeamStateAE, hit_pos) == 0x6C8, "JfgHitBeamStateAE.hit_pos offset mismatch");
#endif

/* Projectile state block referenced by obj->state_ptr when obj_type == 0xA2. */
typedef struct JfgHitProjStateA2 {
    u8 reserved_00[0x5C];
    s32 hit_timer;
    s8 hit_flag;
    u8 reserved_61[0x0F];
    JfgHitObject *source_obj;
    u8 reserved_74[8];
    s8 weapon_id;
} JfgHitProjStateA2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitProjStateA2, hit_timer) == 0x5C, "JfgHitProjStateA2.hit_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateA2, hit_flag) == 0x60, "JfgHitProjStateA2.hit_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateA2, source_obj) == 0x70, "JfgHitProjStateA2.source_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateA2, weapon_id) == 0x7C, "JfgHitProjStateA2.weapon_id offset mismatch");
#endif

/* Projectile state block referenced by obj->state_ptr when obj_type == 0xA3. */
typedef struct JfgHitProjStateA3 {
    u8 reserved_00[0x0C];
    s32 hit_timer;
    u8 hit_flag;
    u8 reserved_11[7];
    JfgHitObject *source_obj;
} JfgHitProjStateA3;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitProjStateA3, hit_timer) == 0x0C, "JfgHitProjStateA3.hit_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateA3, hit_flag) == 0x10, "JfgHitProjStateA3.hit_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateA3, source_obj) == 0x18, "JfgHitProjStateA3.source_obj offset mismatch");
#endif

/* Projectile state block referenced by obj->state_ptr when obj_type == 0x2C. */
typedef struct JfgHitProjState2C {
    JfgHitObject *source_obj;
    u8 reserved_04[0x0F];
    u8 flags_13;
} JfgHitProjState2C;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitProjState2C, flags_13) == 0x13, "JfgHitProjState2C.flags_13 offset mismatch");
#endif

/* Projectile/destructible state block shared by types 0x99, 0x9E..0xA0, 0xA8..0xAD. */
typedef struct JfgHitProjStateGeneric {
    JfgHitObject *source_00;
    u8 reserved_04[4];
    s8 weapon_id_08;
    u8 reserved_09[3];
    JfgHitObject *source_0C;
    JfgHitObject *source_10;
    u8 reserved_14[0x0C];
    JfgHitObject *source_20;
    u8 reserved_24[0x0C];
    s32 proj_state_30;
    u8 reserved_34[5];
    s8 weapon_id_39;
    u8 reserved_3A[0x40];
    s16 rot_7A[3];
} JfgHitProjStateGeneric;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, weapon_id_08) == 0x08, "JfgHitProjStateGeneric.weapon_id_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, source_0C) == 0x0C, "JfgHitProjStateGeneric.source_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, source_10) == 0x10, "JfgHitProjStateGeneric.source_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, source_20) == 0x20, "JfgHitProjStateGeneric.source_20 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, proj_state_30) == 0x30, "JfgHitProjStateGeneric.proj_state_30 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, weapon_id_39) == 0x39, "JfgHitProjStateGeneric.weapon_id_39 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitProjStateGeneric, rot_7A) == 0x7A, "JfgHitProjStateGeneric.rot_7A offset mismatch");
#endif

/* Destructible state block referenced by obj->state_ptr when obj_type == 0x40. */
typedef struct JfgHitObjState40 {
    u8 reserved_00[0x18];
    s16 rot_18[3];
} JfgHitObjState40;

STATIC_ASSERT(offsetof(JfgHitObjState40, rot_18) == 0x18, "JfgHitObjState40.rot_18 offset mismatch");

/* Target state block referenced by obj->state_ptr when obj_type == 0x9B. */
typedef struct JfgHitObjState9B {
    u8 reserved_00[8];
    s16 obj_state_08;
} JfgHitObjState9B;

STATIC_ASSERT(offsetof(JfgHitObjState9B, obj_state_08) == 0x08, "JfgHitObjState9B.obj_state_08 offset mismatch");

/* Player 0 knockback fields in player_obj->state_ptr (+0x68). */
typedef struct JfgHitPlayerState0 {
    u8 reserved_00[0x6C];
    f32 knockback_vx;
    f32 knockback_vz;
    u8 reserved_74[0xD5];
    s8 knockback_timer;
} JfgHitPlayerState0;

STATIC_ASSERT(offsetof(JfgHitPlayerState0, knockback_vx) == 0x6C, "JfgHitPlayerState0.knockback_vx offset mismatch");
STATIC_ASSERT(offsetof(JfgHitPlayerState0, knockback_vz) == 0x70, "JfgHitPlayerState0.knockback_vz offset mismatch");
STATIC_ASSERT(offsetof(JfgHitPlayerState0, knockback_timer) == 0x149, "JfgHitPlayerState0.knockback_timer offset mismatch");

/* Generic Rareware object layout used across hit detection and resolution. */
struct Wave3bMenuRenderJfgHitObject {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u32 flags_18;
    Vec3f vel;
    u8 reserved_28[4];
    s16 sub_id;
    u8 reserved_2E[0x12];
    JfgHitObjTypeInfo *type_info;
    u8 reserved_44[4];
    s16 obj_type;
    s16 model_id;
    Wave3bMenuRenderJfgHitbox *hitbox;
    u8 reserved_50[4];
    f32 *health_ptr;
    u8 reserved_58[4];
    JfgHitShadowState *shadow;
    u8 reserved_60[8];
    OpaquePtr state_ptr;
    u8 reserved_6C[0x10];
    u8 *flags_7C;
    u8 reserved_80[0x0C];
    JfgHitObject *owner_obj;
};

STATIC_ASSERT(offsetof(JfgHitObject, pos) == 0x0C, "JfgHitObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, vel) == 0x1C, "JfgHitObject.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, sub_id) == 0x2C, "JfgHitObject.sub_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitObject, type_info) == 0x40, "JfgHitObject.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, obj_type) == 0x48, "JfgHitObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, hitbox) == 0x4C, "JfgHitObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, health_ptr) == 0x54, "JfgHitObject.health_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, shadow) == 0x5C, "JfgHitObject.shadow offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, state_ptr) == 0x68, "JfgHitObject.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, flags_7C) == 0x7C, "JfgHitObject.flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObject, owner_obj) == 0x8C, "JfgHitObject.owner_obj offset mismatch");
#endif

/* Raycast result struct populated by trackNearestIntersection (44 bytes). */
typedef struct JfgHitTrackResult {
    s32 hit_flags;
    Vec3f hit_pos;
    Vec3f normal;
    f32 param_1C;
    f32 hit_dist;
    s32 tri_id;
    s32 surface_flags;
} JfgHitTrackResult;

STATIC_ASSERT(sizeof(JfgHitTrackResult) == 0x2C, "JfgHitTrackResult must be 44 bytes");

/* Raycast query struct passed to hitVectorCheck (44 bytes). */
typedef struct Wave3bMenuRenderJfgHitRayQuery {
    u8 reserved_00[0x0C];
    Vec3f end;
    Vec3f start;
    f32 scale_x;
    f32 scale_y;
} Wave3bMenuRenderJfgHitRayQuery;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitRayQuery, end) == 0x0C, "JfgHitRayQuery.end offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitRayQuery, start) == 0x18, "JfgHitRayQuery.start offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitRayQuery, scale_x) == 0x24, "JfgHitRayQuery.scale_x offset mismatch");
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitRayQuery) == 0x2C, "JfgHitRayQuery must be 44 bytes");

/* Hit entry returned via out_hit from hitVectorCheck (28 bytes). */
typedef struct Wave3bMenuRenderJfgHitVectorResult {
    JfgHitObject *hit_obj;
    Wave3bMenuRenderJfgHitbox *hitbox;
    JfgHitPart *part;
    f32 t;
    Vec3f hit_pos;
} Wave3bMenuRenderJfgHitVectorResult;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitVectorResult, hit_pos) == 0x10, "JfgHitVectorResult.hit_pos offset mismatch");
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgHitVectorResult) == 0x1C, "JfgHitVectorResult must be 28 bytes");
#endif

/* Zero-cast typed global accessors and ABI adapters for game_api.h symbols. */
static inline JfgHitObject **jfgHitGetObjList(s32 *start_idx, s32 *end_idx) {
    OpaquePtr raw = objGetObjList(start_idx, end_idx);
    return raw;
}

static inline JfgHitObject *jfgHitGetPlayerObj(s32 player_idx) {
    uintptr_t addr = (uintptr_t)(u32)objGetPlayerNo(player_idx);
    OpaquePtr raw = (OpaquePtr)addr;
    return raw;
}

static inline JfgHitObject **jfgHitGetShadowList(void) {
    OpaquePtr raw = gEngineStateVar_582;
    return raw;
}

static inline JfgHitObject **jfgHitGetDefenderList(void) {
    OpaquePtr raw = gEngineStateVar_583;
    return raw;
}

static inline JfgHitObject **jfgHitGetAttackerList(void) {
    OpaquePtr raw = gEngineStateVar_584;
    return raw;
}

static inline void jfgHitSetShadowObj(s32 idx, JfgHitObject *obj) {
    gEngineStateVar_582[idx] = (BytePtr)(OpaquePtr)obj;
}

static inline void jfgHitSetDefenderObj(s32 idx, JfgHitObject *obj) {
    gEngineStateVar_583[idx] = (BytePtr)(OpaquePtr)obj;
}

static inline void jfgHitSetAttackerObj(s32 idx, JfgHitObject *obj) {
    gEngineStateVar_584[idx] = (BytePtr)(OpaquePtr)obj;
}

/*
 * pointListRPY in the binary takes 4 args (count, rpy, src, dst) to rotate
 * `count` Vec3f entries by Euler angles `rpy[0..2]`; game_api.h omits src/dst.
 */
static inline void jfgHitPointListRPY(s32 count, const s16 *rpy, const Vec3f *src, Vec3f *dst) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
    s32 i;

    if (count <= 0) {
        return;
    }

    sx = Sinf((u32)(s32)rpy[0]);
    cx = Cosf((s32)rpy[0]);
    sy = Sinf((u32)(s32)rpy[1]);
    cy = Cosf((s32)rpy[1]);
    sz = Sinf((u32)(s32)rpy[2]);
    cz = Cosf((s32)rpy[2]);

    for (i = 0; i < count; i++) {
        f32 x = src[i].x;
        f32 y = src[i].y;
        f32 z = src[i].z;

        f32 x1 = (x * cz) - (y * sz);
        f32 y1 = (y * cz) + (x * sz);

        f32 y2 = (y1 * cy) - (z * sy);
        f32 z2 = (z * cy) + (y1 * sy);

        dst[i].x = (x1 * cx) + (z2 * sx);
        dst[i].y = y2;
        dst[i].z = (z2 * cx) - (x1 * sx);
    }
}

static inline s32 jfgHitCheckObjectRay(
    JfgHitObject *atk_obj,
    Wave3bMenuRenderJfgHitbox *atk_hitbox,
    s32 defender_count,
    Wave3bMenuRenderJfgHitVectorResult **out_hits,
    JfgHitObject *source_obj
) {
    BytePtr hit_bytes = NULL;
    s32 hits = hitVectorCheck(
        (f32 *)(OpaquePtr)atk_obj,
        (s32 *)(OpaquePtr)atk_hitbox,
        defender_count,
        gEngineStateVar_583,
        &hit_bytes,
        (f32 *)(OpaquePtr)source_obj
    );
    *out_hits = (Wave3bMenuRenderJfgHitVectorResult *)(OpaquePtr)hit_bytes;
    return hits;
}

static inline s32 jfgHitCheckLineRay(
    Wave3bMenuRenderJfgHitRayQuery *query,
    s32 candidate_count,
    Wave3bMenuRenderJfgHitVectorResult **out_hit,
    JfgHitObject *ignore_obj
) {
    BytePtr hit_bytes = NULL;
    s32 hits = hitVectorCheck(
        NULL,
        (s32 *)(OpaquePtr)query,
        candidate_count,
        gEngineStateVar_584,
        &hit_bytes,
        (f32 *)(OpaquePtr)ignore_obj
    );
    *out_hit = (Wave3bMenuRenderJfgHitVectorResult *)(OpaquePtr)hit_bytes;
    return hits;
}

/* TODO: game_api.h mistypes menu_helper_20 arg 3 as f32 instead of OpaquePtr (JfgHitbox *). */
static inline s32 jfgHitResolveOverlap(
    JfgHitObject *obj_a,
    Wave3bMenuRenderJfgHitbox *hitbox_a,
    JfgHitObject *obj_b,
    Wave3bMenuRenderJfgHitbox *hitbox_b
) {
    return menu_helper_20(
        (BytePtr)(OpaquePtr)obj_a,
        (OpaquePtr)hitbox_a,
        (BytePtr)(OpaquePtr)obj_b,
        (f32)(uintptr_t)(OpaquePtr)hitbox_b
    );
}

static inline void jfgHitPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags) {
    s32 x_bits = 0;
    s32 z_bits = 0;

    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, NULL);
}

/* ABI adapter: runlink call at 0x8007AA74 passes (obj_a, obj_b). */
static inline s32 jfgTrapActorPairCollision(JfgHitObject *obj_a, JfgHitObject *obj_b) {
    return TrapDanglingJump((OpaquePtr)obj_a, (s32 *)(OpaquePtr)obj_b, 0.0f);
}

/* ABI adapter: runlink call at 0x8007ADD4 passes (hit_obj). */
static inline void jfgTrapNotifyHitBeam98(JfgHitObject *hit_obj) {
    TrapDanglingJump((OpaquePtr)hit_obj, NULL, 0.0f);
}

/* ABI adapter: runlink call at 0x8007B20C passes (hit_obj, source_obj). */
static inline void jfgTrapPlayerHitActor(JfgHitObject *hit_obj, JfgHitObject *source_obj) {
    TrapDanglingJump((OpaquePtr)hit_obj, (s32 *)(OpaquePtr)source_obj, 0.0f);
}

/* ABI adapter: runlink call at 0x8007B804 passes ($f12=pos.x, $f14=pos.y, $a2=pos.z, $a3=alpha, sp+0x10=effect_type);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgTrapSpawnHitEffect(Vec3f hit_pos, s32 alpha, u8 effect_type) {
    (void)effect_type;
    TrapDanglingJump((OpaquePtr)(uintptr_t)(s32)hit_pos.y, (s32 *)(uintptr_t)alpha, hit_pos.x);
    (void)hit_pos.z;
}

/* ABI adapter: runlink calls at 0x8007B8E0 / 0x8007B900 pass (hit_obj, atk_obj, hit_entry). */
static inline void jfgTrapHitObjectCallback(
    JfgHitObject *hit_obj,
    JfgHitObject *atk_obj,
    Wave3bMenuRenderJfgHitVectorResult *hit
) {
    (void)hit;
    TrapDanglingJump((OpaquePtr)hit_obj, (s32 *)(OpaquePtr)atk_obj, 0.0f);
}

static inline void jfgHitSetupObjectParts(JfgHitObject *obj, Wave3bMenuRenderJfgHitbox *hitbox) {
    menu_helper_16((f32 *)(OpaquePtr)obj, (OpaquePtr)hitbox);
}

static inline s32 jfgHitTrackNearestIntersection(
    Vec3f *start_pos,
    Vec3f *end_pos,
    JfgHitTrackResult *out_result,
    s32 track_flags
) {
    return trackNearestIntersection(0, (OpaquePtr)start_pos, (OpaquePtr)end_pos, (OpaquePtr)out_result, track_flags, 0);
}

static inline s32 jfgHitPartIsRootHitbox(const JfgHitPart *part, const Wave3bMenuRenderJfgHitbox *hitbox) {
    const void *part_raw = part;
    const void *hitbox_raw = hitbox;
    return part_raw == hitbox_raw;
}

static inline OpaquePtr jfgHitObjToOpaque(JfgHitObject *obj) {
    return (OpaquePtr)obj;
}

static inline JfgHitObject *jfgHitFromPlayerArg(f32 *player_raw) {
    OpaquePtr raw = player_raw;
    return raw;
}

static inline JfgHitObject *jfgHitFromS32Arg(s32 obj_word) {
    uintptr_t addr = (uintptr_t)(u32)obj_word;
    OpaquePtr raw = (OpaquePtr)addr;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B03_H */
