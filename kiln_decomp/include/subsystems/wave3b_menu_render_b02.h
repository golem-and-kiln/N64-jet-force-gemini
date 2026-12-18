#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B02_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed collision, hitbox, and player aim-lock structures and ABI adapters
 * for options_menu_extra.c and options_menu_helpers.c (batch wave3b_menu_render_b02).
 */

/* Object type IDs referenced during hit resolution and player aim targeting. */
#define JFG_MENU_OBJ_TYPE_PLAYER          1
#define JFG_MENU_OBJ_TYPE_ACTOR           0x18
#define JFG_MENU_OBJ_TYPE_PROJ_2C         0x2C
#define JFG_MENU_OBJ_TYPE_CRATE_40        0x40
#define JFG_MENU_OBJ_TYPE_LOCK_5A         0x5A
#define JFG_MENU_OBJ_TYPE_TARGET_6C       0x6C
#define JFG_MENU_OBJ_TYPE_TARGET_82       0x82
#define JFG_MENU_OBJ_TYPE_PROJ_97         0x97
#define JFG_MENU_OBJ_TYPE_BEAM_98         0x98
#define JFG_MENU_OBJ_TYPE_PROJ_99         0x99
#define JFG_MENU_OBJ_TYPE_PROJ_9B         0x9B
#define JFG_MENU_OBJ_TYPE_PROJ_9E         0x9E
#define JFG_MENU_OBJ_TYPE_PROJ_A2         0xA2
#define JFG_MENU_OBJ_TYPE_PROJ_A3         0xA3
#define JFG_MENU_OBJ_TYPE_PROJ_A4         0xA4
#define JFG_MENU_OBJ_TYPE_PROJ_A8         0xA8
#define JFG_MENU_OBJ_TYPE_BEAM_AE         0xAE

/* Hitbox, type-info, and lock-on bitmasks / constants. */
#define JFG_MENU_HIT_TYPE_FLAG_HITTABLE   0x40U
#define JFG_MENU_HIT_TYPE_FLAG_MULTIPART  0x4000U
#define JFG_MENU_HIT_GROUP_1              1U
#define JFG_MENU_HIT_GROUP_2              2U

#define JFG_MENU_HIT_FLAG_WEAPON_MASK     0x0FU
#define JFG_MENU_HIT_FLAG_PLAYER_HIT      0x10U
#define JFG_MENU_HIT_FLAG_FROM_BEHIND     0x20U
#define JFG_MENU_HIT_FLAG_NO_LOCK         0x40U

#define JFG_MENU_HIT_PART_PASS_THROUGH    0x20000000U
#define JFG_MENU_HIT_PART_NO_LOCK         0x40000000U

#define JFG_MENU_HIT_ARMOR_FULL_ATK       0x64U
#define JFG_MENU_HIT_ARMOR_FULL_HP        0xFFU
#define JFG_MENU_HIT_WEAPON_DEFAULT       0x0FU

#define JFG_MENU_HIT_ACTOR_NO_STATS       0x08U
#define JFG_MENU_HIT_TARGET_FRIENDLY      0x2000U

#define JFG_MENU_HIT_PLAYER_KILL_HP_MIN   0x100
#define JFG_MENU_HIT_SFX_PROJECTILE_HIT   0x98U
#define JFG_MENU_HIT_SFX_LOCK_ON          0x1D
#define JFG_MENU_HIT_SUB_ID_SPECIAL       0xB7
#define JFG_MENU_HIT_RAND_RANGE           0x1388
#define JFG_MENU_HIT_ENTRY_STRIDE         0x1C
#define JFG_MENU_HIT_PART_STRIDE          52
#define JFG_MENU_HIT_ANGLE_QUADRANT       0x4000
#define JFG_MENU_HIT_ANGLE_NEG_LIMIT      (-0x3FFF)
#define JFG_MENU_HIT_KNOCKBACK_SPEED      10.0f
#define JFG_MENU_HIT_KNOCKBACK_TIMER      0x28
#define JFG_MENU_HIT_LOCK_BTN_MASK        0x10U
#define JFG_MENU_HIT_LOCK_SLOTS           6
#define JFG_MENU_HIT_AIM_WEAPON_ALT       9

/* Mood IDs passed to controlAlterMood on projectile/beam hit. */
#define JFG_MENU_MOOD_HIT_SPECIAL         0x0A
#define JFG_MENU_MOOD_KILL_SPECIAL        0x0B
#define JFG_MENU_MOOD_HIT_NORMAL          0x06
#define JFG_MENU_MOOD_KILL_NORMAL         0x08

typedef struct JfgMenuHitObject JfgMenuHitObject;

/* Object type definition header pointed to by obj->type_info (+0x40). */
typedef struct JfgMenuHitObjTypeInfo {
    u8 reserved_00[0x14];
    u16 flags_14;
    u8 reserved_16[0x19];
    u8 hit_effect_type;
} JfgMenuHitObjTypeInfo;

STATIC_ASSERT(offsetof(JfgMenuHitObjTypeInfo, flags_14) == 0x14, "JfgMenuHitObjTypeInfo.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObjTypeInfo, hit_effect_type) == 0x2F, "JfgMenuHitObjTypeInfo.hit_effect_type offset mismatch");

/* Model definition slice referenced by model_inst->model_def (+0x00). */
typedef struct JfgMenuHitModelDef {
    u8 reserved_00[0x2F];
    u8 part_armor_2F;
} JfgMenuHitModelDef;

STATIC_ASSERT(offsetof(JfgMenuHitModelDef, part_armor_2F) == 0x2F, "JfgMenuHitModelDef.part_armor_2F offset mismatch");

/* Model instance slice referenced via obj->model_slots[slot]. */
typedef struct JfgMenuHitModelInst {
    JfgMenuHitModelDef *model_def;
} JfgMenuHitModelInst;

/* Sub-hitbox part entry (52 bytes) in hitbox->parts (+0x40). */
typedef struct JfgMenuHitPart {
    u8 reserved_00[0x2C];
    s16 damage_accum;
    u8 param_2E;
    u8 armor;
    u32 flags;
} JfgMenuHitPart;

STATIC_ASSERT(offsetof(JfgMenuHitPart, damage_accum) == 0x2C, "JfgMenuHitPart.damage_accum offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPart, armor) == 0x2F, "JfgMenuHitPart.armor offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPart, flags) == 0x30, "JfgMenuHitPart.flags offset mismatch");
STATIC_ASSERT(sizeof(JfgMenuHitPart) == 0x34, "JfgMenuHitPart must be 52 bytes");

/* Object hitbox block pointed to by obj->hitbox (+0x4C). */
typedef struct JfgMenuHitbox {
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
    JfgMenuHitPart *parts;
} JfgMenuHitbox;

STATIC_ASSERT(offsetof(JfgMenuHitbox, hp) == 0x06, "JfgMenuHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, hit_flags) == 0x08, "JfgMenuHitbox.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, active_flags) == 0x09, "JfgMenuHitbox.active_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, state_flags) == 0x0A, "JfgMenuHitbox.state_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, pos) == 0x0C, "JfgMenuHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, prev_pos) == 0x18, "JfgMenuHitbox.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, radius_xz) == 0x24, "JfgMenuHitbox.radius_xz offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, group_id) == 0x30, "JfgMenuHitbox.group_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitbox, last_hit_part) == 0x31, "JfgMenuHitbox.last_hit_part offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuHitbox, parts) == 0x40, "JfgMenuHitbox.parts offset mismatch");
#endif

/* Target flags block referenced by actor_state->target_obj->state_ptr (+0x68). */
typedef struct JfgMenuHitTargetState {
    u8 reserved_00[0x28];
    u16 flags_28;
} JfgMenuHitTargetState;

STATIC_ASSERT(offsetof(JfgMenuHitTargetState, flags_28) == 0x28, "JfgMenuHitTargetState.flags_28 offset mismatch");

/* Actor runtime state block referenced by obj->state_ptr when obj_type == 0x18. */
typedef struct JfgMenuHitActorState {
    u32 flags;
    u8 reserved_04[0x20];
    JfgMenuHitObject *target_obj;
    u8 reserved_28[0x3C];
    JfgMenuHitObject *attacker_obj;
} JfgMenuHitActorState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuHitActorState, target_obj) == 0x24, "JfgMenuHitActorState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitActorState, attacker_obj) == 0x64, "JfgMenuHitActorState.attacker_obj offset mismatch");
#endif

/* Beam state block referenced by obj->state_ptr when obj_type == 0x98. */
typedef struct JfgMenuHitBeamState98 {
    u8 reserved_00[0xA48];
    Vec3f hit_pos;
} JfgMenuHitBeamState98;

STATIC_ASSERT(offsetof(JfgMenuHitBeamState98, hit_pos) == 0xA48, "JfgMenuHitBeamState98.hit_pos offset mismatch");

/* Beam state block referenced by obj->state_ptr when obj_type == 0xAE. */
typedef struct JfgMenuHitBeamStateAE {
    u8 reserved_00[0x6C8];
    Vec3f hit_pos;
} JfgMenuHitBeamStateAE;

STATIC_ASSERT(offsetof(JfgMenuHitBeamStateAE, hit_pos) == 0x6C8, "JfgMenuHitBeamStateAE.hit_pos offset mismatch");

/* Projectile state block referenced by obj->state_ptr when obj_type == 0xA2. */
typedef struct JfgMenuHitProjStateA2 {
    u8 reserved_00[0x7C];
    s8 weapon_id;
} JfgMenuHitProjStateA2;

STATIC_ASSERT(offsetof(JfgMenuHitProjStateA2, weapon_id) == 0x7C, "JfgMenuHitProjStateA2.weapon_id offset mismatch");

/* Projectile state block referenced by obj->state_ptr when obj_type == 0x2C. */
typedef struct JfgMenuHitProjState2C {
    u8 reserved_00[0x13];
    u8 flags_13;
} JfgMenuHitProjState2C;

STATIC_ASSERT(offsetof(JfgMenuHitProjState2C, flags_13) == 0x13, "JfgMenuHitProjState2C.flags_13 offset mismatch");

/* Projectile/destructible state block shared by types 0x99, 0x9E, 0xA8. */
typedef struct JfgMenuHitProjStateGeneric {
    u8 reserved_00[0x08];
    s8 weapon_id_08;
    u8 reserved_09[0x27];
    s32 spin_state_30;
    u8 reserved_34[0x05];
    s8 weapon_id_39;
    u8 reserved_3A[0x40];
    s16 rot_7A[3];
} JfgMenuHitProjStateGeneric;

STATIC_ASSERT(offsetof(JfgMenuHitProjStateGeneric, weapon_id_08) == 0x08, "JfgMenuHitProjStateGeneric.weapon_id_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitProjStateGeneric, spin_state_30) == 0x30, "JfgMenuHitProjStateGeneric.spin_state_30 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitProjStateGeneric, weapon_id_39) == 0x39, "JfgMenuHitProjStateGeneric.weapon_id_39 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitProjStateGeneric, rot_7A) == 0x7A, "JfgMenuHitProjStateGeneric.rot_7A offset mismatch");

/* Destructible crate state block referenced by obj->state_ptr when obj_type == 0x40. */
typedef struct JfgMenuHitObjState40 {
    u8 reserved_00[0x18];
    s16 rot_18[3];
} JfgMenuHitObjState40;

STATIC_ASSERT(offsetof(JfgMenuHitObjState40, rot_18) == 0x18, "JfgMenuHitObjState40.rot_18 offset mismatch");

/* Target state block referenced by obj->state_ptr when obj_type == 0x9B. */
typedef struct JfgMenuHitObjState9B {
    u8 reserved_00[0x08];
    s16 target_state_08;
} JfgMenuHitObjState9B;

STATIC_ASSERT(offsetof(JfgMenuHitObjState9B, target_state_08) == 0x08, "JfgMenuHitObjState9B.target_state_08 offset mismatch");

/* Player runtime state block referenced by player_obj->state_ptr (+0x68). */
typedef struct JfgMenuHitPlayerState {
    s8 player_id;
    s8 char_slot;
    u8 reserved_02[0x6A];
    f32 knockback_vx;
    f32 knockback_vz;
    u8 reserved_74[0x50];
    s32 lock_snd_handle;
    u8 reserved_C8[0x81];
    s8 knockback_timer;
    u8 reserved_14A[0x5E];
    JfgMenuHitObject *lock_targets[JFG_MENU_HIT_LOCK_SLOTS];
    u8 lock_part_idx[JFG_MENU_HIT_LOCK_SLOTS];
    s16 aim_rot_x;
    s16 aim_rot_y;
} JfgMenuHitPlayerState;

STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, knockback_vx) == 0x6C, "JfgMenuHitPlayerState.knockback_vx offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, knockback_vz) == 0x70, "JfgMenuHitPlayerState.knockback_vz offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, lock_snd_handle) == 0xC4, "JfgMenuHitPlayerState.lock_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, knockback_timer) == 0x149, "JfgMenuHitPlayerState.knockback_timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, lock_targets) == 0x1A8, "JfgMenuHitPlayerState.lock_targets offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, lock_part_idx) == 0x1C0, "JfgMenuHitPlayerState.lock_part_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, aim_rot_x) == 0x1C6, "JfgMenuHitPlayerState.aim_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitPlayerState, aim_rot_y) == 0x1C8, "JfgMenuHitPlayerState.aim_rot_y offset mismatch");
#endif

/* Character weapon state returned by mainGetGameCharacter(). */
typedef struct JfgMenuHitCharWeaponState {
    u8 reserved_00[0x70];
    u8 weapon_id;
} JfgMenuHitCharWeaponState;

STATIC_ASSERT(offsetof(JfgMenuHitCharWeaponState, weapon_id) == 0x70, "JfgMenuHitCharWeaponState.weapon_id offset mismatch");

/* Generic Rareware object layout used across hit resolution and aim targeting. */
struct JfgMenuHitObject {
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
    u8 reserved_2E[0x0C];
    s8 active_model_slot;
    u8 reserved_3B[0x05];
    JfgMenuHitObjTypeInfo *type_info;
    u8 reserved_44[4];
    s16 obj_type;
    s16 model_id;
    JfgMenuHitbox *hitbox;
    u8 reserved_50[4];
    f32 *health_ptr;
    u8 reserved_58[0x10];
    OpaquePtr state_ptr;
    JfgMenuHitModelInst **model_slots;
    u8 reserved_70[0x0C];
    u8 *flags_7C;
    u8 reserved_80[0x13];
    u8 lock_state[4];
    u8 lock_part[4];
    u8 lock_flag[4];
};

STATIC_ASSERT(offsetof(JfgMenuHitObject, pos) == 0x0C, "JfgMenuHitObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, vel) == 0x1C, "JfgMenuHitObject.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, sub_id) == 0x2C, "JfgMenuHitObject.sub_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, active_model_slot) == 0x3A, "JfgMenuHitObject.active_model_slot offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuHitObject, type_info) == 0x40, "JfgMenuHitObject.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, obj_type) == 0x48, "JfgMenuHitObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, model_id) == 0x4A, "JfgMenuHitObject.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, hitbox) == 0x4C, "JfgMenuHitObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, health_ptr) == 0x54, "JfgMenuHitObject.health_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, state_ptr) == 0x68, "JfgMenuHitObject.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, model_slots) == 0x6C, "JfgMenuHitObject.model_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, flags_7C) == 0x7C, "JfgMenuHitObject.flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, lock_state) == 0x93, "JfgMenuHitObject.lock_state offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, lock_part) == 0x97, "JfgMenuHitObject.lock_part offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitObject, lock_flag) == 0x9B, "JfgMenuHitObject.lock_flag offset mismatch");
#endif

/* Raycast query struct passed to hitVectorCheck (44 bytes). */
typedef struct JfgMenuHitRayQuery {
    u8 reserved_00[0x0C];
    Vec3f end;
    Vec3f start;
    f32 scale_x;
    f32 scale_y;
} JfgMenuHitRayQuery;

STATIC_ASSERT(offsetof(JfgMenuHitRayQuery, end) == 0x0C, "JfgMenuHitRayQuery.end offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitRayQuery, start) == 0x18, "JfgMenuHitRayQuery.start offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuHitRayQuery, scale_x) == 0x24, "JfgMenuHitRayQuery.scale_x offset mismatch");
STATIC_ASSERT(sizeof(JfgMenuHitRayQuery) == 0x2C, "JfgMenuHitRayQuery must be 44 bytes");

/* Hit entry returned via out_hit from hitVectorCheck (28 bytes on 32-bit N64). */
typedef struct JfgMenuHitVectorResult {
    JfgMenuHitObject *hit_obj;
    JfgMenuHitbox *hitbox;
    JfgMenuHitPart *part;
    f32 t;
    Vec3f hit_pos;
} JfgMenuHitVectorResult;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuHitVectorResult, hit_pos) == 0x10, "JfgMenuHitVectorResult.hit_pos offset mismatch");
STATIC_ASSERT(sizeof(JfgMenuHitVectorResult) == 0x1C, "JfgMenuHitVectorResult must be 28 bytes");
#endif

/* Zero-cast inline ABI adapters for game_api.h symbols and state-struct access. */
static inline JfgMenuHitObject **jfgMenuHitGetObjList(s32 *start_idx, s32 *end_idx) {
    OpaquePtr raw = objGetObjList(start_idx, end_idx);
    return raw;
}

static inline JfgMenuHitObject *jfgMenuHitGetPlayerObj(s32 player_idx) {
    uintptr_t addr = (uintptr_t)(u32)objGetPlayerNo(player_idx);
    OpaquePtr raw = (OpaquePtr)addr;
    return raw;
}

static inline void jfgMenuHitSetAttackerObj(s32 idx, JfgMenuHitObject *obj) {
    gEngineStateVar_584[idx] = (BytePtr)(OpaquePtr)obj;
}

static inline s32 jfgMenuHitCheckLineRay(
    JfgMenuHitRayQuery *query,
    s32 candidate_count,
    JfgMenuHitVectorResult **out_hit,
    JfgMenuHitObject *ignore_obj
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
    *out_hit = (JfgMenuHitVectorResult *)(OpaquePtr)hit_bytes;
    return hits;
}

static inline s32 jfgMenuHitPartIndex(const JfgMenuHitbox *hitbox, const JfgMenuHitPart *part) {
    return (s32)((const u8 *)part - (const u8 *)hitbox->parts) / JFG_MENU_HIT_PART_STRIDE;
}

static inline const JfgMenuHitbox *jfgMenuHitPartAsBox(const JfgMenuHitPart *part) {
    return (const JfgMenuHitbox *)(const void *)part;
}

static inline s32 jfgMenuHitPartIsRootBox(const JfgMenuHitbox *hitbox, const JfgMenuHitPart *part) {
    return (const void *)part == (const void *)hitbox;
}

static inline void jfgMenuHitPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags) {
    s32 x_bits = 0;
    s32 z_bits = 0;

    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, NULL);
}

/* ABI adapter: runlink call at 0x8007B20C passes (hit_obj, source_obj, 0.0f). */
static inline void jfgMenuTrapPlayerHitActor(JfgMenuHitObject *hit_obj, JfgMenuHitObject *source_obj) {
    TrapDanglingJump((OpaquePtr)hit_obj, (s32 *)(OpaquePtr)source_obj, 0.0f);
}

/* ABI adapter: runlink call at 0x8007B804 passes ($f12=pos.x, $f14=pos.y, $a2=pos.z, $a3=alpha, sp+0x10=effect_type);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgMenuTrapSpawnHitEffect(Vec3f hit_pos, s32 alpha, u8 effect_type) {
    (void)effect_type;
    TrapDanglingJump((OpaquePtr)(uintptr_t)(s32)hit_pos.y, (s32 *)(uintptr_t)alpha, hit_pos.x);
    (void)hit_pos.z;
}

/* ABI adapter: runlink calls at 0x8007B8E0 / 0x8007B900 pass (hit_obj, atk_obj, hit_entry). */
static inline void jfgMenuTrapHitObjectCallback(
    JfgMenuHitObject *hit_obj,
    JfgMenuHitObject *atk_obj,
    JfgMenuHitVectorResult *hit
) {
    (void)hit;
    TrapDanglingJump((OpaquePtr)hit_obj, (s32 *)(OpaquePtr)atk_obj, 0.0f);
}

static inline JfgMenuHitVectorResult *jfgMenuHitGetStepEntry(const JfgHitUpdateState *st) {
    const OpaquePtr *base_slot = (const OpaquePtr *)(const void *)&st->stk_B4;
    const u8 *base_bytes = (const u8 *)(*base_slot);

    if (base_bytes == NULL) {
        return NULL;
    }
    return (JfgMenuHitVectorResult *)(OpaquePtr)(base_bytes + st->loc_fp);
}

static inline void jfgMenuHitStoreActorState(JfgHitUpdateState *st, JfgMenuHitActorState *actor_state) {
    if (sizeof(OpaquePtr) == sizeof(st->stk_B0)) {
        st->stk_B0 = (u32)(uintptr_t)actor_state;
    }
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B02_H */
