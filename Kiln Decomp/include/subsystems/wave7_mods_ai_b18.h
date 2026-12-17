#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B18_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B18_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_5_helpers.c (batch wave7_mods_ai_b18).
 */

/* Baddy / actor type IDs checked by squadsFireWeapon. */
#define JFG_BADDY_TYPE_SLOT_MASKED          0x67U
#define JFG_BADDY_TYPE_STATE_TARGET         0x8DU
#define JFG_TARGET_OBJ_TYPE_ALT             0x18

/* Runtime and baddy flag masks. */
#define JFG_SQUAD_RUNTIME_PITCH_FLAG        0x00100000U
#define JFG_SQUAD_RUNTIME_REMOVED_FLAG      0x00004000
#define JFG_SQUAD_BADDY_FLAG_TRANSFER       0x0001U
#define JFG_SQUAD_BADDY_FLAG_ALT_END        0x0004U
#define JFG_SQUAD_BADDY_FLAG_DOOR_UNLOCKED  0x0008U
#define JFG_SQUAD_BADDY_FLAG_PITCH_BIAS     0x0080U
#define JFG_SQUAD_BADDY_PITCH_BIAS_VAL      0x28
#define JFG_SQUAD_BADDY_STATUS_COMPLETE     5U
#define JFG_SQUAD_BADDY_STATUS_UNLOCKED     7
#define JFG_SQUAD_BADDY_STATUS_ALT          9U
#define JFG_SQUAD_BADDY_COMPLETE_TIMER      0x3C
#define JFG_SQUAD_UNLOCK_PARAM_DEFAULT      0x10

/* Weapon / projectile constants. */
#define JFG_FREE_RAM_SPAWN_MIN              0xC000
#define JFG_WEAPON_SPREAD_SHIFT             4
#define JFG_WEAPON_YAW_FLIP                 0x8000
#define JFG_WEAPON_THROW_ROLL_MAX           0xFFFF
#define JFG_WEAPON_ANIM_INVALID             0x7FU
#define JFG_WEAPON_SLOT_EMPTY               7U
#define JFG_WEAPON_PASS_COUNT               4
#define JFG_WEAPON_SFX_PRIORITY             4U
#define JFG_WEAPON_HIT_FLAGS_BIT            0x0400

#define JFG_WEAPON_OBJ_BOLT                 0x50
#define JFG_WEAPON_OBJ_BURST                0x38
#define JFG_WEAPON_OBJ_MELEE_HIT            0x15
#define JFG_WEAPON_OBJ_ALT_ARC              0x72
#define JFG_WEAPON_OBJ_HOMING               0xA4
#define JFG_WEAPON_OBJ_MUZZLE               0xAC
#define JFG_WEAPON_OBJ_GRENADE              0xE2
#define JFG_WEAPON_OBJ_BEAM                 0xF4
#define JFG_WEAPON_OBJ_DIRECT_FAST          0x233
#define JFG_WEAPON_OBJ_DIRECT_MED           0x234
#define JFG_WEAPON_OBJ_ALT_PROJ_A           0x235
#define JFG_WEAPON_OBJ_ALT_PROJ_B           0x236

#define JFG_WEAPON_DEPEND_TYPE_A            0x9B
#define JFG_WEAPON_DEPEND_TYPE_B            0xA1

#define JFG_WEAPON_SFX_DEFAULT              0x0CU
#define JFG_WEAPON_SFX_THROW                0x2FU
#define JFG_WEAPON_SFX_HOMING               0x95U
#define JFG_WEAPON_SFX_LASER_ALT            0xC4U
#define JFG_WEAPON_SFX_LASER_HEAVY          0xC5U
#define JFG_WEAPON_SFX_PLASMA               0x115U
#define JFG_WEAPON_SFX_PULSE                0x1D7U
#define JFG_WEAPON_SFX_BURST                0x20FU

/* Target object state slice (at target->state_ptr). */
typedef struct JfgSquadTargetState {
    u8 reserved_00[0x68];   /* 0x00..0x67 */
    Vec3f aim_pos;          /* 0x68..0x73 */
} JfgSquadTargetState;

STATIC_ASSERT(offsetof(JfgSquadTargetState, aim_pos) == 0x68, "JfgSquadTargetState.aim_pos mismatch");

/* Target object mesh slice (at target->mesh_ptr). */
typedef struct JfgSquadTargetMesh {
    u8 reserved_00[0x18];   /* 0x00..0x17 */
    Vec3f center_pos;       /* 0x18..0x23 */
} JfgSquadTargetMesh;

STATIC_ASSERT(offsetof(JfgSquadTargetMesh, center_pos) == 0x18, "JfgSquadTargetMesh.center_pos mismatch");

/* Target object pointed to by gMod003_squadstidyeventlist_bss_22. */
typedef struct JfgSquadTargetObj {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x20];       /* 0x28..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x02];       /* 0x4A..0x4B */
    JfgSquadTargetMesh *mesh_ptr; /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_54[0x14];       /* 0x54..0x67 */
#endif
    JfgSquadTargetState *state_ptr; /* 0x68 */
} JfgSquadTargetObj;

STATIC_ASSERT(offsetof(JfgSquadTargetObj, vel) == 0x1C, "JfgSquadTargetObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgSquadTargetObj, obj_type) == 0x48, "JfgSquadTargetObj.obj_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadTargetObj, mesh_ptr) == 0x4C, "JfgSquadTargetObj.mesh_ptr mismatch");
STATIC_ASSERT(offsetof(JfgSquadTargetObj, state_ptr) == 0x68, "JfgSquadTargetObj.state_ptr mismatch");
#endif

/* Projectile / attached object state slice (at spawned_obj->state.proj). */
typedef struct JfgSquadProjectileState {
    struct JfgSquadActorObj *owner_00; /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x08];   /* 0x04..0x0B */
#else
    u8 reserved_08[0x04];   /* 0x08..0x0B */
#endif
    s8 active_0C;           /* 0x0C */
    s8 active_0D;           /* 0x0D */
} JfgSquadProjectileState;

STATIC_ASSERT(offsetof(JfgSquadProjectileState, active_0C) == 0x0C, "JfgSquadProjectileState.active_0C mismatch");
STATIC_ASSERT(offsetof(JfgSquadProjectileState, active_0D) == 0x0D, "JfgSquadProjectileState.active_0D mismatch");

struct JfgSquadActorObj;

/* Per-squaddie runtime state (gMod003_squadstidyeventlist_bss_17 and actor->state.runtime). */
typedef struct JfgSquadUnitRuntime {
    u32 flags_00;                   /* 0x00 */
    u32 weapon_bits_04;             /* 0x04 */
    u8 reserved_08[0x0D];           /* 0x08..0x14 */
    u8 formation_slot_15;           /* 0x15 */
    u8 reserved_16[0x0E];           /* 0x16..0x23 */
    struct JfgSquadActorObj *leader_obj_24;   /* 0x24 */
    struct JfgSquadActorObj *next_squaddie_28; /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_2C[0x2E];           /* 0x2C..0x59 */
#else
    u8 reserved_34[0x26];           /* 0x34..0x59 */
#endif
    u16 disabled_child_mask_5A;     /* 0x5A */
    u8 reserved_5C[0x4C];           /* 0x5C..0xA7 */
    struct JfgSquadActorObj *held_obj_A8;     /* 0xA8 */
    struct JfgSquadActorObj *beam_obj_AC;     /* 0xAC */
    u8 reserved_B0[0x04];           /* 0xB0..0xB3 */
    struct JfgSquadActorObj *muzzle_obj_B4;   /* 0xB4 */
} JfgSquadUnitRuntime;

STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, flags_00) == 0x00, "JfgSquadUnitRuntime.flags_00 mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, weapon_bits_04) == 0x04, "JfgSquadUnitRuntime.weapon_bits_04 mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, formation_slot_15) == 0x15, "JfgSquadUnitRuntime.formation_slot_15 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, leader_obj_24) == 0x24, "JfgSquadUnitRuntime.leader_obj_24 mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, next_squaddie_28) == 0x28, "JfgSquadUnitRuntime.next_squaddie_28 mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, disabled_child_mask_5A) == 0x5A, "JfgSquadUnitRuntime.disabled_child_mask_5A mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, held_obj_A8) == 0xA8, "JfgSquadUnitRuntime.held_obj_A8 mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, beam_obj_AC) == 0xAC, "JfgSquadUnitRuntime.beam_obj_AC mismatch");
STATIC_ASSERT(offsetof(JfgSquadUnitRuntime, muzzle_obj_B4) == 0xB4, "JfgSquadUnitRuntime.muzzle_obj_B4 mismatch");
#endif

/* Actor / projectile object instance. */
typedef struct JfgSquadActorObj {
    union {
        s16 rot_x;
        u8 active_00;
    } head_00;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale_08;                   /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 reserved_28[0x06];           /* 0x28..0x2D */
    s16 field_2E;                   /* 0x2E */
    u8 reserved_30[0x0C];           /* 0x30..0x3B */
    s32 link_3C;                    /* 0x3C */
    u8 reserved_40[0x08];           /* 0x40..0x47 */
    s16 obj_type;                   /* 0x48 */
    u8 reserved_4A[0x1E];           /* 0x4A..0x67 */
    union {
        JfgSquadUnitRuntime *runtime;
        JfgSquadProjectileState *proj;
        OpaquePtr raw;
    } state;                        /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x18];           /* 0x6C..0x83 */
#else
    u8 reserved_70[0x14];           /* 0x70..0x83 */
#endif
    s32 action_state_84;            /* 0x84 */
    struct JfgSquadActorObj *owner_88; /* 0x88 */
} JfgSquadActorObj;

STATIC_ASSERT(offsetof(JfgSquadActorObj, rot_y) == 0x02, "JfgSquadActorObj.rot_y mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, rot_z) == 0x04, "JfgSquadActorObj.rot_z mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, flags_06) == 0x06, "JfgSquadActorObj.flags_06 mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, pos) == 0x0C, "JfgSquadActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, vel) == 0x1C, "JfgSquadActorObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, field_2E) == 0x2E, "JfgSquadActorObj.field_2E mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, link_3C) == 0x3C, "JfgSquadActorObj.link_3C mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, obj_type) == 0x48, "JfgSquadActorObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, state) == 0x68, "JfgSquadActorObj.state mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, action_state_84) == 0x84, "JfgSquadActorObj.action_state_84 mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, owner_88) == 0x88, "JfgSquadActorObj.owner_88 mismatch");

/* Squadron controller baddy state (gMod003_squadstidyeventlist_bss_19). */
typedef struct JfgSquadBaddyCtrl {
    u8 squad_count_00;              /* 0x00 */
    u8 squad_target_01;                    /* 0x01 */
    u8 reserved_02[0x0D];           /* 0x02..0x0E */
    u8 spread_0F;                   /* 0x0F */
    u8 reserved_10[0x17];           /* 0x10..0x26 */
    u8 team_27;                     /* 0x27 */
    u16 flags_28;                   /* 0x28 */
    u8 reserved_2A[0x02];           /* 0x2A..0x2B */
    u16 baddy_type;                 /* 0x2C */
    s16 timer_2E;                   /* 0x2E */
    u8 status_30;                   /* 0x30 */
    u8 reserved_31[0x27];           /* 0x31..0x57 */
    JfgSquadActorObj *head_obj_58;  /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x07];           /* 0x5C..0x62 */
#else
    u8 reserved_60[0x03];           /* 0x60..0x62 */
#endif
    u8 squad_cur_63;                    /* 0x63 */
    u8 reserved_64[0x11];           /* 0x64..0x74 */
    u8 door_id_75;                  /* 0x75 */
} JfgSquadBaddyCtrl;

STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, squad_count_00) == 0x00, "JfgSquadBaddyCtrl.squad_count_00 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, spread_0F) == 0x0F, "JfgSquadBaddyCtrl.spread_0F mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, team_27) == 0x27, "JfgSquadBaddyCtrl.team_27 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, flags_28) == 0x28, "JfgSquadBaddyCtrl.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, baddy_type) == 0x2C, "JfgSquadBaddyCtrl.baddy_type mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, timer_2E) == 0x2E, "JfgSquadBaddyCtrl.timer_2E mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, status_30) == 0x30, "JfgSquadBaddyCtrl.status_30 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, head_obj_58) == 0x58, "JfgSquadBaddyCtrl.head_obj_58 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, squad_cur_63) == 0x63, "JfgSquadBaddyCtrl.squad_cur_63 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyCtrl, door_id_75) == 0x75, "JfgSquadBaddyCtrl.door_id_75 mismatch");

/* Animation metadata returned by GetAnimData(). */
typedef struct JfgSquadAnimInfo {
    u8 reserved_00[0x04];   /* 0x00..0x03 */
    u32 flags_04;           /* 0x04 */
} JfgSquadAnimInfo;

STATIC_ASSERT(offsetof(JfgSquadAnimInfo, flags_04) == 0x04, "JfgSquadAnimInfo.flags_04 mismatch");

/* 24-byte weapon-fire table entry at gMod003_squadstidyeventlist_data_1. */
typedef struct JfgAnimWeaponEntry {
    u8 reserved_00[0x10];   /* 0x00..0x0F */
    u8 fire_params[8];      /* 0x10..0x17: [0..3]=child_idx, [4..7]=weapon_type */
} JfgAnimWeaponEntry;

STATIC_ASSERT(sizeof(JfgAnimWeaponEntry) == 0x18, "JfgAnimWeaponEntry must be 24 bytes");
STATIC_ASSERT(offsetof(JfgAnimWeaponEntry, fire_params) == 0x10, "JfgAnimWeaponEntry.fire_params mismatch");

/* Stack setup descriptors passed to objSetupObject(). */
typedef struct JfgSquadBulletSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 team_id;             /* 0x0A */
    s8 life_ticks;          /* 0x0B */
    s16 yaw;                /* 0x0C */
    s16 pitch;              /* 0x0E */
    s8 param_10;            /* 0x10 */
    s8 param_11;            /* 0x11 */
    s8 damage;              /* 0x12 */
    s8 param_13;            /* 0x13 */
    f32 speed;              /* 0x14 */
    JfgSquadActorObj *owner;/* 0x18 */
    s32 reserved_1C;        /* 0x1C */
    s32 reserved_20;        /* 0x20 */
} JfgSquadBulletSetup;

STATIC_ASSERT(offsetof(JfgSquadBulletSetup, speed) == 0x14, "JfgSquadBulletSetup.speed mismatch");
STATIC_ASSERT(offsetof(JfgSquadBulletSetup, owner) == 0x18, "JfgSquadBulletSetup.owner mismatch");

typedef struct JfgSquadMuzzleSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 pad_03;              /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    s8 child_idx;           /* 0x0A */
    s8 param_0B;            /* 0x0B */
} JfgSquadMuzzleSetup;

STATIC_ASSERT(sizeof(JfgSquadMuzzleSetup) == 0x0C, "JfgSquadMuzzleSetup must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSquadMuzzleSetup, child_idx) == 0x0A, "JfgSquadMuzzleSetup.child_idx mismatch");

typedef struct JfgSquadArcShotSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 team_id;             /* 0x0A */
    s8 life_ticks;          /* 0x0B */
    s16 yaw;                /* 0x0C */
    s16 pitch;              /* 0x0E */
    f32 speed;              /* 0x10 */
    JfgSquadActorObj *owner;/* 0x14 */
    s8 param_18;            /* 0x18 */
    s8 param_19;            /* 0x19 */
    u8 pad_1A[2];           /* 0x1A..0x1B */
} JfgSquadArcShotSetup;

STATIC_ASSERT(offsetof(JfgSquadArcShotSetup, speed) == 0x10, "JfgSquadArcShotSetup.speed mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadArcShotSetup, owner) == 0x14, "JfgSquadArcShotSetup.owner mismatch");
#endif

typedef struct JfgSquadMeleeHitSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
} JfgSquadMeleeHitSetup;

STATIC_ASSERT(offsetof(JfgSquadMeleeHitSetup, pos_z) == 0x08, "JfgSquadMeleeHitSetup.pos_z mismatch");

typedef struct JfgSquadBurstSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 pad_0A[2];           /* 0x0A..0x0B */
    JfgSquadActorObj *owner;/* 0x0C */
} JfgSquadBurstSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadBurstSetup, owner) == 0x0C, "JfgSquadBurstSetup.owner mismatch");
#endif

typedef struct JfgSquadGrenadeSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 team_id;             /* 0x0A */
    s8 life_ticks;          /* 0x0B */
    s16 yaw;                /* 0x0C */
    s16 pitch;              /* 0x0E */
    f32 speed;              /* 0x10 */
    JfgSquadActorObj *owner;/* 0x14 */
} JfgSquadGrenadeSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadGrenadeSetup, owner) == 0x14, "JfgSquadGrenadeSetup.owner mismatch");
#endif

typedef struct JfgSquadBeamSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 pad_03;              /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 pad_0A[2];           /* 0x0A..0x0B */
    Vec3f target_pos;       /* 0x0C..0x17 */
    u8 team_id;             /* 0x18 */
    u8 pad_19[3];           /* 0x19..0x1B */
    JfgSquadActorObj *owner;/* 0x1C */
    s32 param_20;           /* 0x20 */
    s32 param_24;           /* 0x24 */
} JfgSquadBeamSetup;

STATIC_ASSERT(offsetof(JfgSquadBeamSetup, target_pos) == 0x0C, "JfgSquadBeamSetup.target_pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadBeamSetup, team_id) == 0x18, "JfgSquadBeamSetup.team_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadBeamSetup, owner) == 0x1C, "JfgSquadBeamSetup.owner mismatch");
#endif

typedef struct JfgSquadHomingSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 team_id;             /* 0x0A */
    s8 speed_scale;         /* 0x0B */
    f32 speed;              /* 0x0C */
    JfgSquadActorObj *owner;/* 0x10 */
    JfgSquadTargetObj *target; /* 0x14 */
    u8 pad_18[6];           /* 0x18..0x1D */
    s16 rot_x;              /* 0x1E */
    s16 param_20;           /* 0x20 */
    u8 pad_22[2];           /* 0x22..0x23 */
    u8 param_24;            /* 0x24 */
    u8 param_25;            /* 0x25 */
    u8 param_26;            /* 0x26 */
    u8 pad_27;              /* 0x27 */
} JfgSquadHomingSetup;

STATIC_ASSERT(offsetof(JfgSquadHomingSetup, speed) == 0x0C, "JfgSquadHomingSetup.speed mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadHomingSetup, rot_x) == 0x1E, "JfgSquadHomingSetup.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgSquadHomingSetup, param_26) == 0x26, "JfgSquadHomingSetup.param_26 mismatch");
STATIC_ASSERT(sizeof(JfgSquadHomingSetup) == 0x28, "JfgSquadHomingSetup must be 40 bytes");
#endif

typedef struct JfgSquadDirectShotSetup {
    s16 type_id;            /* 0x00 */
    s8 size_bytes;          /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    u8 team_id;             /* 0x0A */
    s8 speed_scale;         /* 0x0B */
    s16 vel_x;              /* 0x0C */
    s16 vel_y;              /* 0x0E */
    s16 vel_z;              /* 0x10 */
    u8 pad_12[2];           /* 0x12..0x13 */
    JfgSquadActorObj *owner;/* 0x14 */
} JfgSquadDirectShotSetup;

STATIC_ASSERT(offsetof(JfgSquadDirectShotSetup, vel_x) == 0x0C, "JfgSquadDirectShotSetup.vel_x mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadDirectShotSetup, owner) == 0x14, "JfgSquadDirectShotSetup.owner mismatch");
#endif

/* Zero-cast ABI helpers. */
static inline s32 jfgSquadF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgSquadGetFreeRamBytes(void) {
    /* TODO: game_api.h types FreeRAM as s32 * instead of s32 byte count. */
    return (s32)(intptr_t)FreeRAM;
}

static inline f32 jfgSquadGetFrameTimeScale(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
    f32 val = 0.0f;
    memcpy(&val, &gMod003_squadstidyeventlist_bss_15, sizeof(val));
    return val;
}

static inline JfgSquadActorObj *jfgSquadActorObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgSquadUnitRuntime *jfgSquadUnitRuntime(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgSquadBaddyCtrl *jfgSquadBaddyCtrl(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgSquadTargetObj *jfgSquadTargetObj(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

static inline const u8 *jfgBaddySlotMaskTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_13 as s32 instead of u8[]. */
    const void *raw = &gMod003_squadstidyeventlist_data_13;
    return raw;
}

static inline s32 *jfgWeaponSoundHandles(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_9 as scalar s32 instead of s32[4]. */
    return &gMod003_squadstidyeventlist_data_9;
}

static inline s8 *jfgWeaponSoundActiveFlags(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_10 as s32 instead of s8[4]. */
    void *raw = &gMod003_squadstidyeventlist_data_10;
    return raw;
}

static inline const JfgAnimWeaponEntry *jfgAnimWeaponTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_1 as s32 instead of JfgAnimWeaponEntry[]. */
    const void *raw = &gMod003_squadstidyeventlist_data_1;
    return raw;
}

static inline const JfgSquadAnimInfo *jfgSquadGetAnimInfo(JfgSquadActorObj *actor) {
    /* TODO: game_api.h types GetAnimData return as s32 instead of pointer. */
    return (const JfgSquadAnimInfo *)(uintptr_t)(u32)GetAnimData(actor);
}

static inline s32 jfgSquadPlaySfxXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x/z. */
    return amSndPlayXYZ(sfx_id, jfgSquadF32Bits(x), y, jfgSquadF32Bits(z), priority, handle_out);
}

static inline JfgSquadActorObj *jfgSquadSpawnObject(OpaquePtr setup_desc) {
    OpaquePtr spawned = objSetupObject((s16 *)setup_desc, 1);
    return spawned;
}

static inline void jfgSquadComputePitchYawVel(JfgSquadActorObj *obj) {
    mathOneFloatPY(&obj->head_00.rot_x, &obj->vel.x);
}

static inline void jfgSquadInitMeleeHit(JfgSquadActorObj *obj) {
    /* TODO: game_api.h types hitInitObjectHit arg 0 as f32 * instead of OpaquePtr obj. */
    OpaquePtr raw = obj;
    hitInitObjectHit((f32 *)raw, 4, 1, 4, 0, 0, 0, 32.0f, 32.0f, -1.0f, 1.0f, 0x11U);
}

static inline void jfgSquadRegisterDependency(JfgSquadActorObj *child, JfgSquadActorObj *parent) {
    OpaquePtr child_raw = child;
    objRegisterDependancy((BytePtr *)child_raw, parent);
}

static inline JfgSquadActorObj *jfgSquadFindFallbackMember(JfgSquadActorObj *leader_obj) {
    return squadstidyeventlist_step_64(leader_obj);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B18_H */
