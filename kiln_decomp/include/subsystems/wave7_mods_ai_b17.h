#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B17_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B17_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_state_ctx.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/ai/mod_ai_5_ext.c
 *   - src/game/modules/ai/mod_ai_5_extra.c
 * (batch wave7_mods_ai_b17).
 */

/* Object and AI point constants. */
#define JFG_AI_OBJ_TYPE_ACTOR               0x18
#define JFG_AI_OBJ_TYPE_PROJ_9B             0x9B
#define JFG_AI_OBJ_TYPE_PROJ_A1             0xA1
#define JFG_AI_OBJ_FLAG06_ACTIVE            0x0400

#define JFG_AI_POINT_MODE_REMOVE            2
#define JFG_AI_POINT_MODE_PATROL_MISSION    3
#define JFG_AI_POINT_MODE_MISSION_13        4

#define JFG_AI_MISSION_NONE                 0U
#define JFG_AI_MISSION_PATROL_POINT         0x0DU
#define JFG_AI_MISSION_WAYPOINT_ACTION      0x13U

#define JFG_AI_SQUAD_TYPE_41                0x29U
#define JFG_AI_SQUAD_TYPE_42                0x2AU
#define JFG_AI_SQUAD_TYPE_45                0x2DU
#define JFG_AI_SQUAD_TYPE_84                0x54
#define JFG_AI_SQUAD_TYPE_95                0x5F
#define JFG_AI_SQUAD_TYPE_109               0x6D
#define JFG_AI_SQUAD_TYPE_131               0x83
#define JFG_AI_SQUAD_TYPE_140               0x8C
#define JFG_AI_SQUAD_TYPE_141               0x8D
#define JFG_AI_SQUAD_TYPE_153               0x99
#define JFG_AI_SQUAD_TYPE_156               0x9C
#define JFG_AI_SQUAD_TYPE_EXPLODE_DEATH     0x2CEU

/* Squaddie state flags and masks. */
#define JFG_SQUADDIE_FLAG02_GROUPED         0x02U
#define JFG_SQUADDIE_FLAG07_REMOVED         0x80U
#define JFG_SQUADDIE_WORD00_NO_POINT_MOVE   0x04000000U
#define JFG_AI_ANIM_FLAG_ROT_LOCKED         0x02000000U

/* Minimum free RAM thresholds for spawning debris and projectiles. */
#define JFG_AI_FREE_RAM_DEBRIS_MIN          0xC001
#define JFG_AI_FREE_RAM_WEAPON_MIN          0xC000

/* Path and angle constants. */
#define JFG_AI_PATH_INDEX_NONE              0xFFU
#define JFG_AI_SQUAD_ID_ANY                 0xFFU
#define JFG_AI_TURN_STEP_MAX                1000
#define JFG_AI_BLOOD_PARTICLE_COUNT         32
#define JFG_AI_BLOOD_POS_SPREAD             20
#define JFG_AI_BLOOD_VEL_SPREAD             500

/* Weapon firing tail flow phases (shared with JfgSquadsFireWeaponState). */
#define JFG_FIRE_STEP_RESUME_SND            35
#define JFG_FIRE_STEP_SFX_LOW               36
#define JFG_FIRE_STEP_SFX_MID               37
#define JFG_FIRE_STEP_SFX_JOIN              38
#define JFG_FIRE_STEP_SFX_29_2A             39
#define JFG_FIRE_STEP_SFX_DONE              40
#define JFG_FIRE_STEP_SFX_41                41
#define JFG_FIRE_STEP_SFX_C5                42
#define JFG_FIRE_STEP_SFX_115               43
#define JFG_FIRE_STEP_SFX_1D7               44
#define JFG_FIRE_STEP_SFX_CHECK_2A          45
#define JFG_FIRE_STEP_SFX_EXIT              46
#define JFG_FIRE_STEP_SFX_C4_BRANCH         47
#define JFG_FIRE_STEP_SFX_DEFAULT_BRANCH    48
#define JFG_FIRE_STEP_SFX_0C                49
#define JFG_FIRE_STEP_SFX_C4                50
#define JFG_FIRE_STEP_WEAPON_72             51
#define JFG_FIRE_STEP_LAUNCH_A8_A           52
#define JFG_FIRE_STEP_ATTACH_SHIELD         53
#define JFG_FIRE_STEP_DETACH_SHIELD         54
#define JFG_FIRE_STEP_CHECK_SHIELD          55
#define JFG_FIRE_STEP_WEAPON_38             56
#define JFG_FIRE_STEP_RET_57                57
#define JFG_FIRE_STEP_WEAPON_E2             58
#define JFG_FIRE_STEP_SPAWN_F4              59
#define JFG_FIRE_STEP_WEAPON_A4             60
#define JFG_FIRE_STEP_WEAPON_233            61
#define JFG_FIRE_STEP_WEAPON_234            62
#define JFG_FIRE_STEP_WEAPON_235            63
#define JFG_FIRE_STEP_LAUNCH_A8_B           64
#define JFG_FIRE_STEP_THROW_235_236         65
#define JFG_FIRE_STEP_SETUP_OBJ             66
#define JFG_FIRE_STEP_SETUP_CHECK_TYPE      67
#define JFG_FIRE_STEP_SETUP_DONE            68
#define JFG_FIRE_STEP_SETUP_CHECK_A1        69
#define JFG_FIRE_STEP_SETUP_TAIL            70
#define JFG_FIRE_STEP_REGISTER_DEP          71

#define JFG_FIRE_RETURN_SND_DISPATCH        25
#define JFG_FIRE_RETURN_LOOP_END            22
#define JFG_FIRE_RETURN_DONE                20

/* Sound effect IDs used by squaddie weapon firing. */
#define JFG_AI_SFX_THROW                    0x2FU
#define JFG_AI_SFX_LASER                    0x95U
#define JFG_AI_SFX_SHIELD_FIRE              0x20FU

/* Object definition slice accessed through JfgAiObject::def_40 (+0x40). */
typedef struct JfgAiObjectDef {
    u8 reserved_00[0x2F];               /* 0x00..0x2E */
    u8 blood_type;                      /* 0x2F */
} JfgAiObjectDef;

STATIC_ASSERT(offsetof(JfgAiObjectDef, blood_type) == 0x2F, "JfgAiObjectDef.blood_type offset mismatch");

/* Hitbox slice accessed through JfgAiObject::hitbox (+0x4C). */
typedef struct Wave7ModsAiJfgAiHitboxV3 {
    u8 reserved_00[0x18];               /* 0x00..0x17 */
    Vec3f prev_pos;                     /* 0x18..0x23 */
    u8 reserved_24[0x18];               /* 0x24..0x3B */
    OpaquePtr vel_data;                 /* 0x3C */
} Wave7ModsAiJfgAiHitboxV3;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiHitboxV3, prev_pos) == 0x18, "JfgAiHitbox.prev_pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiHitboxV3, vel_data) == 0x3C, "JfgAiHitbox.vel_data offset mismatch");
#endif

/* Generic AI / projectile object instance layout. */
typedef struct Wave7ModsAiJfgAiObject {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    Vec3f vel;                          /* 0x1C..0x27 */
    u8 reserved_28[0x14];               /* 0x28..0x3B */
    OpaquePtr def_3C;                   /* 0x3C */
    JfgAiObjectDef *def_40;             /* 0x40 */
    u8 reserved_44[0x04];               /* 0x44..0x47 */
    s16 obj_type;                       /* 0x48 */
    s16 model_id;                       /* 0x4A */
    Wave7ModsAiJfgAiHitboxV3 *hitbox;                /* 0x4C */
    u8 reserved_50[0x04];               /* 0x50..0x53 */
    f32 *blood_color_ptr;               /* 0x54 */
    u8 reserved_58[0x10];               /* 0x58..0x67 */
    OpaquePtr state;                    /* 0x68 */
    u8 reserved_6C[0x18];               /* 0x6C..0x83 */
    u32 runtime_flags;                  /* 0x84 */
} Wave7ModsAiJfgAiObject;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, pos) == 0x0C, "JfgAiObject.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, vel) == 0x1C, "JfgAiObject.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, def_3C) == 0x3C, "JfgAiObject.def_3C offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, def_40) == 0x40, "JfgAiObject.def_40 offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, obj_type) == 0x48, "JfgAiObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, hitbox) == 0x4C, "JfgAiObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, blood_color_ptr) == 0x54, "JfgAiObject.blood_color_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, state) == 0x68, "JfgAiObject.state offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiObject, runtime_flags) == 0x84, "JfgAiObject.runtime_flags offset mismatch");
#endif

/* Squaddie runtime state (squaddie->state at +0x68, cached in gMod003_squadstidyeventlist_bss_17). */
typedef struct JfgSquaddieState {
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 flags_02;
            u8 b3;
        } bytes;
    } flags;                            /* 0x00..0x03 */
    u8 reserved_04[0x03];               /* 0x04..0x06 */
    u8 flags_07;                        /* 0x07 */
    u8 reserved_08[0x12];               /* 0x08..0x19 */
    u8 mission_id;                      /* 0x1A */
    u8 reserved_1B[0x09];               /* 0x1B..0x23 */
    Wave7ModsAiJfgAiObject *owner_obj;             /* 0x24 */
    Wave7ModsAiJfgAiObject *next_member;           /* 0x28 */
    u8 reserved_2C[0x0C];               /* 0x2C..0x37 */
    Vec3f target_pos;                   /* 0x38..0x43 */
    u8 reserved_44[0x08];               /* 0x44..0x4B */
    s16 turn_vel;                       /* 0x4C */
    u8 reserved_4E[0x07];               /* 0x4E..0x54 */
    u8 no_blood;                        /* 0x55 */
    u8 reserved_56[0x04];               /* 0x56..0x59 */
    u16 detached_parts_mask;            /* 0x5A */
    u8 reserved_5C[0x08];               /* 0x5C..0x63 */
    Wave7ModsAiJfgAiObject *target_obj;            /* 0x64 */
    u8 reserved_68[0x40];               /* 0x68..0xA7 */
    Wave7ModsAiJfgAiObject *weapon_obj_A8;         /* 0xA8 */
    OpaquePtr weapon_obj_AC;            /* 0xAC */
    u8 reserved_B0[0x0C];               /* 0xB0..0xBB */
    s32 snd_handle;                     /* 0xBC */
} JfgSquaddieState;

STATIC_ASSERT(offsetof(JfgSquaddieState, flags_07) == 0x07, "JfgSquaddieState.flags_07 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, mission_id) == 0x1A, "JfgSquaddieState.mission_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieState, owner_obj) == 0x24, "JfgSquaddieState.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, next_member) == 0x28, "JfgSquaddieState.next_member offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, target_pos) == 0x38, "JfgSquaddieState.target_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, turn_vel) == 0x4C, "JfgSquaddieState.turn_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, no_blood) == 0x55, "JfgSquaddieState.no_blood offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, detached_parts_mask) == 0x5A, "JfgSquaddieState.detached_parts_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, target_obj) == 0x64, "JfgSquaddieState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, weapon_obj_A8) == 0xA8, "JfgSquaddieState.weapon_obj_A8 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, weapon_obj_AC) == 0xAC, "JfgSquaddieState.weapon_obj_AC offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, snd_handle) == 0xBC, "JfgSquaddieState.snd_handle offset mismatch");
#endif

/* Squadron controller runtime state (squad->state at +0x68, cached in gMod003_squadstidyeventlist_bss_19). */
typedef struct Wave7ModsAiJfgSquadronStateV2 {
    u8 active_level;                    /* 0x00 */
    u8 group_id;                        /* 0x01 */
    u8 reserved_02[0x25];               /* 0x02..0x26 */
    u8 accuracy;                        /* 0x27 */
    u8 reserved_28[0x04];               /* 0x28..0x2B */
    u16 squad_type;                     /* 0x2C */
    u8 reserved_2E[0x05];               /* 0x2E..0x32 */
    s8 behaviour;                       /* 0x33 */
    u8 reserved_34[0x20];               /* 0x34..0x53 */
    Wave7ModsAiJfgAiObject *leader_obj;            /* 0x54 */
    Wave7ModsAiJfgAiObject *member_head;           /* 0x58 */
    u8 reserved_5C[0x07];               /* 0x5C..0x62 */
    u8 count_63;                        /* 0x63 */
    u8 squad_id;                        /* 0x64 */
    u8 reserved_65[0x12];               /* 0x65..0x76 */
    u8 path_idx;                        /* 0x77 */
    u8 reserved_78[0x03];               /* 0x78..0x7A */
    u8 bonus_item_type;                 /* 0x7B */
} Wave7ModsAiJfgSquadronStateV2;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, accuracy) == 0x27, "JfgSquadronState.accuracy offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, squad_type) == 0x2C, "JfgSquadronState.squad_type offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, behaviour) == 0x33, "JfgSquadronState.behaviour offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, leader_obj) == 0x54, "JfgSquadronState.leader_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, member_head) == 0x58, "JfgSquadronState.member_head offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, count_63) == 0x63, "JfgSquadronState.count_63 offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, squad_id) == 0x64, "JfgSquadronState.squad_id offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, path_idx) == 0x77, "JfgSquadronState.path_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV2, bonus_item_type) == 0x7B, "JfgSquadronState.bonus_item_type offset mismatch");
#endif

/* AI point controller runtime state (ai_point->state at +0x68). */
typedef struct JfgAiPointState {
    u8 mode;                            /* 0x00 */
    u8 squad_id;                        /* 0x01 */
    u8 reserved_02;                     /* 0x02 */
    u8 radius_xz;                       /* 0x03 */
    u8 radius_y;                        /* 0x04 */
    u8 reserved_05[0x03];               /* 0x05..0x07 */
    u8 mission_arg0;                    /* 0x08 */
    u8 mission_arg1;                    /* 0x09 */
    u8 mission_arg2;                    /* 0x0A */
} JfgAiPointState;

STATIC_ASSERT(offsetof(JfgAiPointState, mission_arg2) == 0x0A, "JfgAiPointState.mission_arg2 offset mismatch");

/* 8-byte detachable baddy body-part descriptor at JfgBaddyData::parts (+0x40). */
typedef struct JfgBaddyPartDef {
    u8 bit_idx;                         /* 0x00 */
    u8 reserved_01;                     /* 0x01 */
    u8 param_02;                        /* 0x02 */
    u8 reserved_03;                     /* 0x03 */
    u8 param_04;                        /* 0x04 */
    u8 param_05;                        /* 0x05 */
    u8 reserved_06[0x02];               /* 0x06..0x07 */
} JfgBaddyPartDef;

STATIC_ASSERT(sizeof(JfgBaddyPartDef) == 8, "JfgBaddyPartDef must be 8 bytes");

/* Baddy config record cached in gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgBaddyData {
    u8 reserved_00[0x28];               /* 0x00..0x27 */
    u8 turn_accel;                      /* 0x28 */
    u8 part_count;                      /* 0x29 */
    u8 reserved_2A[0x16];               /* 0x2A..0x3F */
    JfgBaddyPartDef parts[1];           /* 0x40.. */
} JfgBaddyData;

STATIC_ASSERT(offsetof(JfgBaddyData, turn_accel) == 0x28, "JfgBaddyData.turn_accel offset mismatch");
STATIC_ASSERT(offsetof(JfgBaddyData, part_count) == 0x29, "JfgBaddyData.part_count offset mismatch");
STATIC_ASSERT(offsetof(JfgBaddyData, parts) == 0x40, "JfgBaddyData.parts offset mismatch");

/* Animation metadata record returned by GetAnimData. */
typedef struct JfgAiAnimData {
    u8 reserved_00[0x04];               /* 0x00..0x03 */
    u32 flags;                          /* 0x04 */
} JfgAiAnimData;

STATIC_ASSERT(offsetof(JfgAiAnimData, flags) == 0x04, "JfgAiAnimData.flags offset mismatch");

/* Projectile runtime state (proj->state at +0x68). */
typedef struct JfgAiProjState {
    Wave7ModsAiJfgAiObject *owner_obj;             /* 0x00 */
    u8 reserved_04[0x08];               /* 0x04..0x0B */
    s8 proj_state_0C;                        /* 0x0C */
    s8 proj_state_0D;                        /* 0x0D */
} JfgAiProjState;

STATIC_ASSERT(offsetof(JfgAiProjState, owner_obj) == 0x00, "JfgAiProjState.owner_obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiProjState, proj_state_0C) == 0x0C, "JfgAiProjState.proj_state_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAiProjState, proj_state_0D) == 0x0D, "JfgAiProjState.proj_state_0D offset mismatch");
#endif

/* Stack setup descriptor passed to objSetupObject for detached parts. */
typedef struct JfgDebrisSetup {
    s16 type_id;                        /* 0x00 */
    s8 size_flags;                      /* 0x02 */
    s8 flags_03;                        /* 0x03 */
    s16 pos_x;                          /* 0x04 */
    s16 pos_y;                          /* 0x06 */
    s16 pos_z;                          /* 0x08 */
    u8 reserved_0A[0x02];               /* 0x0A..0x0B */
    OpaquePtr owner_obj;                /* 0x0C */
    u8 part_param_04;                   /* 0x10 */
    u8 part_param_05;                   /* 0x11 */
    u8 part_param_02;                   /* 0x12 */
    u8 reserved_13;                     /* 0x13 */
} JfgDebrisSetup;

STATIC_ASSERT(offsetof(JfgDebrisSetup, pos_x) == 0x04, "JfgDebrisSetup.pos_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDebrisSetup, owner_obj) == 0x0C, "JfgDebrisSetup.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgDebrisSetup, part_param_04) == 0x10, "JfgDebrisSetup.part_param_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgDebrisSetup, part_param_02) == 0x12, "JfgDebrisSetup.part_param_02 offset mismatch");
#endif

/* Zero-cast ABI and global access helpers. */

static inline s32 jfgAiF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgAiGetFreeRam(void) {
    /* TODO: game_api.h types FreeRAM as s32 * instead of s32 byte count. */
    return (s32)(intptr_t)FreeRAM;
}

static inline Wave7ModsAiJfgAiObject *jfgAiObjFromBytes(BytePtr raw) {
    OpaquePtr ptr = raw;
    return ptr;
}

static inline BytePtr jfgAiObjToBytes(Wave7ModsAiJfgAiObject *obj) {
    OpaquePtr ptr = obj;
    return ptr;
}

static inline BytePtr *jfgAiObjToBytesPtr(Wave7ModsAiJfgAiObject *obj) {
    OpaquePtr ptr = obj;
    return ptr;
}

static inline f32 *jfgAiObjToF32Ptr(Wave7ModsAiJfgAiObject *obj) {
    OpaquePtr ptr = obj;
    return ptr;
}

static inline Wave7ModsAiJfgAiObject *jfgAiObjFromWordPtr(s32 *raw) {
    OpaquePtr ptr = raw;
    return ptr;
}

static inline Wave7ModsAiJfgAiObject **jfgAiGetObjList(s32 *start_idx, s32 *end_idx) {
    OpaquePtr raw = objGetObjList(start_idx, end_idx);
    return raw;
}

static inline Wave7ModsAiJfgAiObject **jfgAiGetSquadronList(s32 *count) {
    OpaquePtr raw = squadsGetSquadronList(count);
    return raw;
}

static inline Wave7ModsAiJfgAiObject *jfgAiGetCurrentSquaddie(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgSquaddieState *jfgAiGetCurrentSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline Wave7ModsAiJfgSquadronStateV2 *jfgAiGetCurrentSquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline const JfgBaddyData *jfgAiGetCurrentBaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline Wave7ModsAiJfgAiObject *jfgAiGetCurrentTarget(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

static inline f32 jfgAiGetCurrentSpeed(void) {
    return gMod003_squadstidyeventlist_bss_24;
}

static inline s16 jfgAiGetTargetYaw(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_27 as s32 instead of s16. */
    return (s16)gMod003_squadstidyeventlist_bss_27;
}

static inline void jfgAiSetTargetYaw(s16 yaw) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_27 as s32 instead of s16. */
    gMod003_squadstidyeventlist_bss_27 = (s32)yaw;
}

static inline void jfgAiFreePathSlot(u8 path_idx) {
    s32 *path_slots = &PathLists;
    s32 unused_handle = path_slots[path_idx];

    (void)unused_handle;
    /* TODO: binary passes PathLists[path_idx] in $a0; game_api.h types mmFree(void). */
    mmFree();
    path_slots[path_idx] = 0;
}

static inline const JfgAiAnimData *jfgAiGetAnimData(OpaquePtr obj) {
    /* TODO: game_api.h types GetAnimData return value as s32 instead of pointer. */
    return (const JfgAiAnimData *)(uintptr_t)(u32)GetAnimData(obj);
}

static inline s16 *jfgAiDebrisSetupAsS16(JfgDebrisSetup *setup) {
    OpaquePtr raw = setup;
    return raw;
}

static inline s32 jfgAiPlaySfxXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x / z. */
    return amSndPlayXYZ(sfx_id, jfgAiF32Bits(x), y, jfgAiF32Bits(z), priority, handle_out);
}

static inline u8 jfgAiReadFirstByte(const Wave7ModsAiJfgAiObject *obj) {
    const u8 *bytes = (const u8 *)(const void *)obj;
    return bytes[0];
}

/* State-context handoff adapters for squadsFireWeaponStepTail. */

static inline s32 jfgFireWeaponGetStep(const JfgSquadsFireWeaponState *st) {
    return st->flow_block;
}

static inline void jfgFireWeaponSetStep(JfgSquadsFireWeaponState *st, s32 step) {
    st->flow_block = step;
}

static inline u16 jfgFireWeaponGetSquadType(const JfgSquadsFireWeaponState *st) {
    return st->tmp_v1_3;
}

static inline void jfgFireWeaponSetSoundDesc(JfgSquadsFireWeaponState *st, u16 sfx_id, s32 channel_slot) {
    st->stk_1C2 = sfx_id;
    st->loc_v0 = (BytePtr)(uintptr_t)channel_slot;
}

static inline f32 jfgFireWeaponGetSpeed(const JfgSquadsFireWeaponState *st) {
    return st->loc_f16;
}

static inline void jfgFireWeaponSyncAimAndSpeed(JfgSquadsFireWeaponState *st, f32 speed) {
    st->stk_1B0 = speed;
}

static inline s16 jfgFireWeaponGetAimYaw(const JfgSquadsFireWeaponState *st) {
    return st->stk_1E4;
}

static inline Vec3f jfgFireWeaponGetMuzzlePos(const JfgSquadsFireWeaponState *st) {
    Vec3f pos;
    pos.x = st->stk_1DC;
    pos.y = st->stk_1D8;
    pos.z = st->stk_1D4;
    return pos;
}

static inline Vec3f jfgFireWeaponGetTargetPos(const JfgSquadsFireWeaponState *st) {
    Vec3f pos;
    pos.x = st->stk_1BC;
    pos.y = st->stk_1B8;
    pos.z = st->stk_1B4;
    return pos;
}

static inline s16 *jfgFireWeaponGetSetupPtr(const JfgSquadsFireWeaponState *st) {
    return st->stk_1EC;
}

static inline void jfgFireWeaponSetSetup72(
    JfgSquadsFireWeaponState *st,
    s32 weapon_slot,
    u8 squad_accuracy
) {
    st->stk_1EC = &st->stk_158;
    st->stk_158 = 0x72;
    st->stk_15A = 0x1C;
    st->stk_15B = 0;
    st->stk_164 = 0;
    st->stk_166 = 0;
    st->stk_168 = 0.0f;
    st->stk_15C = (s16)(s32)st->stk_1DC;
    st->stk_15E = (s16)(s32)st->stk_1D8;
    st->stk_160 = (s16)(s32)st->stk_1D4;
    st->stk_162 = (s8)(squad_accuracy + 0x0AU);
    st->stk_163 = 0x1E;
    st->stk_170 = 1;
    st->stk_16C = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    st->stk_171 = (s8)weapon_slot;
}

static inline void jfgFireWeaponSetSetup15(JfgSquadsFireWeaponState *st) {
    st->stk_144 = 0x15;
    st->stk_146 = 0x0A;
    st->stk_147 = 0;
    st->stk_148 = (s16)(s32)st->stk_1DC;
    st->stk_14A = (s16)(s32)st->stk_1D8;
    st->stk_14C = (s16)(s32)st->stk_1D4;
}

static inline s16 *jfgFireWeaponGetSetup15Ptr(JfgSquadsFireWeaponState *st) {
    return &st->stk_144;
}

static inline void jfgFireWeaponSetSetup38(JfgSquadsFireWeaponState *st) {
    st->stk_1EC = &st->stk_128;
    st->stk_128 = 0x38;
    st->stk_12A = 0x10;
    st->stk_12B = 0;
    st->stk_12C = (s16)(s32)st->stk_1DC;
    st->stk_12E = (s16)(s32)st->stk_1D8;
    st->stk_130 = (s16)(s32)st->stk_1D4;
    st->stk_134 = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    jfgAiPlaySfxXYZ(
        JFG_AI_SFX_SHIELD_FIRE,
        (f32)st->stk_12C,
        (f32)st->stk_12E,
        (f32)st->stk_130,
        4U,
        NULL
    );
}

static inline void jfgFireWeaponSetSetupE2(
    JfgSquadsFireWeaponState *st,
    u8 squad_accuracy,
    s16 pitch_elev,
    f32 speed
) {
    st->stk_1EC = &st->stk_110;
    st->stk_110 = 0xE2;
    st->stk_112 = 0x18;
    st->stk_113 = 0;
    st->stk_11C = st->stk_1E4;
    st->stk_1B0 = speed;
    st->stk_114 = (s16)(s32)st->stk_1DC;
    st->stk_116 = (s16)(s32)st->stk_1D8;
    st->stk_118 = (s16)(s32)st->stk_1D4;
    st->stk_11E = pitch_elev;
    st->stk_120 = speed;
    st->stk_11A = (s8)(squad_accuracy + 1U);
    st->stk_11B = 0x1E;
    st->stk_124 = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    jfgAiPlaySfxXYZ(
        JFG_AI_SFX_THROW,
        (f32)st->stk_114,
        (f32)st->stk_116,
        (f32)st->stk_118,
        4U,
        NULL
    );
}

static inline s16 *jfgFireWeaponSetSetupF4(JfgSquadsFireWeaponState *st, u8 squad_accuracy) {
    st->stk_E8 = 0xF4;
    st->stk_EA = 0x28;
    st->stk_EC = (s16)(s32)st->stk_1DC;
    st->stk_EE = (s16)(s32)st->stk_1D8;
    st->stk_F0 = (s16)(s32)st->stk_1D4;
    st->stk_F4 = st->stk_1BC;
    st->stk_F8 = st->stk_1B8;
    st->stk_FC = st->stk_1B4;
    st->stk_100 = (s8)(squad_accuracy + 1U);
    st->stk_108 = 0;
    st->stk_10C = 0;
    st->stk_104 = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    return &st->stk_E8;
}

static inline void jfgFireWeaponSetSetupA4(JfgSquadsFireWeaponState *st, u8 squad_accuracy) {
    Wave7ModsAiJfgAiObject *squaddie = jfgAiGetCurrentSquaddie();

    st->stk_1EC = &st->stk_C0;
    st->stk_C0 = 0xA4;
    st->stk_C2 = 0x28;
    st->stk_C3 = 0;
    st->stk_C4 = (s16)(s32)st->stk_1DC;
    st->stk_C6 = (s16)(s32)st->stk_1D8;
    st->stk_C8 = (s16)(s32)st->stk_1D4;
    st->stk_CA = (s8)(squad_accuracy + 1U);
    st->stk_CB = 0x64;
    st->stk_CC = st->loc_f16;
    st->stk_D0 = jfgAiObjToBytes(squaddie);
    st->stk_D4 = jfgAiObjToBytes(jfgAiGetCurrentTarget());
    st->stk_E0 = 0;
    st->stk_E4 = 1;
    st->stk_E5 = (s8)-1;
    st->stk_E6 = 1;
    st->stk_DE = squaddie->rot_x;
    jfgAiPlaySfxXYZ(
        JFG_AI_SFX_LASER,
        (f32)st->stk_C4,
        (f32)st->stk_C6,
        (f32)st->stk_C8,
        4U,
        NULL
    );
}

static inline void jfgFireWeaponSetSetup233(JfgSquadsFireWeaponState *st, u8 squad_accuracy) {
    st->stk_1EC = &st->stk_A8;
    st->stk_A8 = 0x233;
    st->stk_AA = 0x18;
    st->stk_AB = 0;
    st->stk_AC = (s16)(s32)st->stk_1DC;
    st->stk_AE = (s16)(s32)st->stk_1D8;
    st->stk_B0 = (s16)(s32)st->stk_1D4;
    st->stk_B4 = (s16)(s32)((st->stk_1BC - st->stk_1DC) / 10.0f);
    st->stk_B6 = (s16)(s32)((st->stk_1B8 - st->stk_1D8) / 10.0f);
    st->stk_B8 = (s16)(s32)((st->stk_1B4 - st->stk_1D4) / 10.0f);
    st->stk_B2 = (s8)(squad_accuracy + 1U);
    st->stk_B3 = 0x64;
    st->stk_BC = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    jfgAiPlaySfxXYZ(
        JFG_AI_SFX_LASER,
        (f32)st->stk_AC,
        (f32)st->stk_AE,
        (f32)st->stk_B0,
        4U,
        NULL
    );
    squadstidyeventlist_step_50(&st->stk_B4, &st->stk_B6, &st->stk_B8, 60.0f);
}

static inline void jfgFireWeaponSetSetup234(JfgSquadsFireWeaponState *st, u8 squad_accuracy) {
    st->stk_1EC = &st->stk_90;
    st->stk_90 = 0x234;
    st->stk_92 = 0x18;
    st->stk_93 = 0;
    st->stk_94 = (s16)(s32)st->stk_1DC;
    st->stk_96 = (s16)(s32)st->stk_1D8;
    st->stk_98 = (s16)(s32)st->stk_1D4;
    st->stk_9C = (s16)(s32)((st->stk_1BC - st->stk_1DC) / 10.0f);
    st->stk_9E = (s16)(s32)((st->stk_1B8 - st->stk_1D8) / 10.0f);
    st->stk_A0 = (s16)(s32)((st->stk_1B4 - st->stk_1D4) / 10.0f);
    st->stk_9A = (s8)(squad_accuracy + 1U);
    st->stk_9B = 0x64;
    st->stk_A4 = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    jfgAiPlaySfxXYZ(
        JFG_AI_SFX_LASER,
        (f32)st->stk_94,
        (f32)st->stk_96,
        (f32)st->stk_98,
        4U,
        NULL
    );
    squadstidyeventlist_step_50(&st->stk_9C, &st->stk_9E, &st->stk_A0, 40.0f);
}

static inline void jfgFireWeaponSetSetup235(
    JfgSquadsFireWeaponState *st,
    s32 weapon_slot,
    u8 squad_accuracy
) {
    st->stk_1EC = &st->stk_74;
    st->stk_74 = 0x235;
    st->stk_76 = 0x1C;
    st->stk_77 = 0;
    st->stk_80 = 0;
    st->stk_82 = 0;
    st->stk_84 = 0.0f;
    st->stk_78 = (s16)(s32)st->stk_1DC;
    st->stk_7A = (s16)(s32)st->stk_1D8;
    st->stk_7C = (s16)(s32)st->stk_1D4;
    st->stk_7E = (s8)(squad_accuracy + 0x0AU);
    st->stk_7F = 0x1E;
    st->stk_88 = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    st->stk_8C = (s8)weapon_slot;
}

static inline s16 *jfgFireWeaponSetSetupThrow(
    JfgSquadsFireWeaponState *st,
    s32 weapon_slot,
    u32 weapon_type,
    u8 squad_accuracy,
    s16 pitch_elev,
    f32 speed
) {
    st->stk_50 = (weapon_type == 0x10U) ? 0x235 : 0x236;
    st->stk_52 = 0x1C;
    st->stk_53 = 0;
    st->stk_54 = (s16)(s32)st->stk_1DC;
    st->stk_56 = (s16)(s32)st->stk_1D8;
    st->stk_58 = (s16)(s32)st->stk_1D4;
    st->stk_5A = (s8)(squad_accuracy + 1U);
    st->stk_5B = 0x1E;
    st->stk_5C = st->stk_1E4;
    st->stk_1B0 = speed;
    st->stk_5E = pitch_elev;
    st->stk_60 = speed;
    st->stk_64 = jfgAiObjToBytes(jfgAiGetCurrentSquaddie());
    st->stk_68 = (s8)weapon_slot;
    jfgAiPlaySfxXYZ(
        JFG_AI_SFX_THROW,
        (f32)st->stk_54,
        (f32)st->stk_56,
        (f32)st->stk_58,
        4U,
        NULL
    );
    return &st->stk_50;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B17_H */
