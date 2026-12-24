#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B22_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B22_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for:
 *   - src/game/modules/ai/mod_ai_7_extra.c
 *   - src/game/modules/ai/mod_ai_7_helpers.c
 *   - src/game/modules/ai/mod_ai_7_ops.c
 * (batch wave7_mods_ai_b22).
 */

/* Object, baddy, and formation identifiers. */
#define JFG_OBJ_TYPE_SQUADDIE               0x18
#define JFG_OBJ_TYPE_CONTROL                0x17
#define JFG_OBJ_TYPE_ELECTRO_FX             0x29AU
#define JFG_SQUAD_TYPE_REFRACT              0xE6U
#define JFG_SQUAD_TYPE_FLOPSY_DOG           0x112U
#define JFG_BADDY_CLASS_INSTAKILL_FIRE      5U
#define JFG_BADDY_FLAG24_INSTAKILL_FIRE     0x10U
#define JFG_BADDY_FLAG24_AIM_ENABLED        0x800U
#define JFG_BADDY_PITCH_LOCK_FLAT           1U

/* Formation and spawn modes. */
#define JFG_SPAWN_MODE_MASK                 0x0FU
#define JFG_SPAWN_MODE_FORMATION            1
#define JFG_SPAWN_MODE_PATROL_4             4
#define JFG_SPAWN_MODE_PATROL_5             5
#define JFG_SPAWN_MODE_PATROL_NODE          6
#define JFG_FORMATION_RING                  5U
#define JFG_FORMATION_STACK_GRID            8U
#define JFG_FORMATION_VERTICAL              9U
#define JFG_SQUAD_BEHAVIOUR_ANIM_ANCHOR     0x1FU

/* Squaddie state flags. */
#define JFG_SQUADDIE_FLAG00_INITIALIZED     0x01U
#define JFG_SQUADDIE_FLAG00_HAS_SPEED       0x10U
#define JFG_SQUADDIE_FLAG00_ON_FIRE         0x40U
#define JFG_SQUADDIE_FLAG01_HAS_ROMDEF_POS  0x08U
#define JFG_SQUADDIE_FLAG03_IS_TRIBAL       0x08U
#define JFG_SQUADDIE_FLAG03_SKIP_ANIM_ANCHOR 0x10U
#define JFG_SQUADDIE_FLAG04_AIM_ACTIVE      0x01U
#define JFG_SQUADDIE_FLAG06_FIRE_CLEAR      0x10U
#define JFG_SQUADDIE_FLAG06_TILT_MODE_MASK  0x03U
#define JFG_SQUADDIE_FLAG07_CLASS5          0x01U
#define JFG_SQUADDIE_FLAG07_AIM_BIT02       0x04U
#define JFG_SQUADDIE_FLAG07_UPPER_IN_BOUNDS 0x08U
#define JFG_SQUADDIE_FLAG07_HEAD_IN_BOUNDS  0x10U
#define JFG_SQUADDIE_FLAG07_UPPER_ALIGNED   0x20U
#define JFG_SQUADDIE_FLAG07_HEAD_ALIGNED    0x40U
#define JFG_SQUADDIE_FLAG08_ELECTROCUTING   0x03U
#define JFG_SQUADDIE_FLAG08_ELECTRO_LOCKED  0x04U

/* Hitbox, spawn, animation, and sound constants. */
#define JFG_HITBOX_STATUS_FIRE_DEATH        0x06U
#define JFG_HITBOX_DEFAULT_GROUP            0x10
#define JFG_HITBOX_DEFAULT_FLAGS            0x11U
#define JFG_SPAWN_DEFAULT_SIZE_FLAGS        0x12
#define JFG_ELECTRO_SETUP_SIZE_FLAGS        0x10
#define JFG_SFX_FIRE_SCREAM_BASE            0x191
#define JFG_SFX_PRIORITY_DEFAULT            4U
#define JFG_ANIM_TYPE_TILT_EXTRA_A          0x3EU
#define JFG_ANIM_TYPE_TILT_EXTRA_B          0x3FU
#define JFG_ANIM_FLAG_TILT_HEAD             0x01U
#define JFG_ANIM_FLAG_TILT_UPPER            0x02U
#define JFG_SQUADDIE_VAR_19_EXTRA           5U

/* Tilt command list and angle limits. */
#define JFG_TILT_BADDY_TYPE_DRAGONFLY       0x17
#define JFG_TILT_BADDY_TYPE_ALT_A           0x21
#define JFG_TILT_BADDY_TYPE_ALT_B           0x22
#define JFG_TILT_CMD_END                    ((s16)0x1000)
#define JFG_TILT_CMD_YAW_OFFSET             2U
#define JFG_TILT_CMD_EXTRA_JOINT            ((s16)0x2074)
#define JFG_TILT_CMD_PART_FLAG              0x4000
#define JFG_TILT_CMD_PART_VALUE             ((s16)0x20)
#define JFG_TILT_ANGLE_DEADZONE_MAX         0x200
#define JFG_TILT_ANGLE_DEADZONE_MIN         (-0x1FF)
#define JFG_TILT_PITCH_MAX                  0x2000
#define JFG_TILT_PITCH_MIN                  (-0x1000)
#define JFG_TILT_EXTRA_LIMIT_ADD            0x2F80
#define JFG_TILT_EXTRA_WEIGHT_NUM           95.0f
#define JFG_TILT_QUARTER_TURN               16384.0f
#define JFG_TILT_PART_BIT_COUNT             15

typedef struct Wave7ModsAiJfgSquadActorObj JfgSquadActorObj;
typedef struct JfgSquaddieState JfgSquaddieState;
typedef struct Wave7ModsAiJfgSquadronObj JfgSquadronObj;
typedef struct Wave7ModsAiJfgSquadronStateV4 JfgSquadronState;

/* 52-byte patrol waypoint entry in PatrolNodes[]. */
typedef struct Wave7ModsAiJfgPatrolNodeV2 {
    Vec3f pos;                      /* 0x00..0x0B */
    u8 reserved_0C[0x28];           /* 0x0C..0x33 */
} Wave7ModsAiJfgPatrolNodeV2;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgPatrolNodeV2) == 0x34, "JfgPatrolNode must be 52 bytes");

/* 8-byte detachable baddy body-part descriptor at JfgBaddyData::parts (+0x40). */
typedef struct Wave7ModsAiJfgBaddyPartDef {
    u8 bit_idx;                     /* 0x00 */
    u8 reserved_01;                 /* 0x01 */
    u8 reserved_02;                 /* 0x02 */
    u8 joint_idx;                   /* 0x03 */
    u8 reserved_04[0x04];           /* 0x04..0x07 */
} Wave7ModsAiJfgBaddyPartDef;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgBaddyPartDef) == 8, "JfgBaddyPartDef must be 8 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyPartDef, joint_idx) == 0x03, "JfgBaddyPartDef.joint_idx mismatch");

/* 128-byte baddy configuration entry in BaddyDataArray[] (gMod003_squadstidyeventlist_bss_21). */
typedef struct Wave7ModsAiJfgBaddyData {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    u32 flags_24;                   /* 0x24 */
    u8 turn_accel;                  /* 0x28 */
    u8 part_count;                  /* 0x29 */
    u8 reserved_2A;                 /* 0x2A */
    u8 baddy_class;                 /* 0x2B */
    u8 pitch_lock_mode;             /* 0x2C */
    u8 reserved_2D[0x07];           /* 0x2D..0x33 */
    u8 tilt_joint_a;                /* 0x34 */
    u8 tilt_joint_b;                /* 0x35 */
    u8 tilt_joint_c;                /* 0x36 */
    u8 tilt_weight_a;               /* 0x37 */
    u8 tilt_weight_b;               /* 0x38 */
    u8 tilt_weight_c;               /* 0x39 */
    u8 head_joint;                  /* 0x3A */
    u8 head_yaw_max;                /* 0x3B */
    u8 head_yaw_min;                /* 0x3C */
    u8 upper_joint;                 /* 0x3D */
    u8 upper_yaw_max;               /* 0x3E */
    u8 upper_yaw_min;               /* 0x3F */
    Wave7ModsAiJfgBaddyPartDef parts[8];       /* 0x40..0x7F */
} Wave7ModsAiJfgBaddyData;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgBaddyData) == 0x80, "JfgBaddyData must be 128 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, flags_24) == 0x24, "JfgBaddyData.flags_24 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, turn_accel) == 0x28, "JfgBaddyData.turn_accel mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, baddy_class) == 0x2B, "JfgBaddyData.baddy_class mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, tilt_joint_a) == 0x34, "JfgBaddyData.tilt_joint_a mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, head_joint) == 0x3A, "JfgBaddyData.head_joint mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, upper_joint) == 0x3D, "JfgBaddyData.upper_joint mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgBaddyData, parts) == 0x40, "JfgBaddyData.parts mismatch");

/* Animation metadata record returned by GetAnimData(). */
typedef struct JfgSquaddieAnimInfo {
    u8 reserved_00[0x03];           /* 0x00..0x02 */
    u8 anim_type;                   /* 0x03 */
    u32 flags;                      /* 0x04 */
} JfgSquaddieAnimInfo;

STATIC_ASSERT(offsetof(JfgSquaddieAnimInfo, anim_type) == 0x03, "JfgSquaddieAnimInfo.anim_type mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimInfo, flags) == 0x04, "JfgSquaddieAnimInfo.flags mismatch");

/* Actor object definition slice at squaddie->def_40 (+0x40). */
typedef struct Wave7ModsAiJfgSquaddieDef {
    u8 reserved_00[0xB4];           /* 0x00..0xB3 */
    s16 hit_off_x;                  /* 0xB4 */
    s16 hit_off_y;                  /* 0xB6 */
    s16 hit_off_z;                  /* 0xB8 */
    u8 hit_shape;                   /* 0xBA */
    u8 reserved_BB;                 /* 0xBB */
    f32 hit_radius;                 /* 0xBC */
    f32 hit_height;                 /* 0xC0 */
} Wave7ModsAiJfgSquaddieDef;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieDef, hit_off_x) == 0xB4, "JfgSquaddieDef.hit_off_x mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieDef, hit_shape) == 0xBA, "JfgSquaddieDef.hit_shape mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieDef, hit_radius) == 0xBC, "JfgSquaddieDef.hit_radius mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieDef, hit_height) == 0xC0, "JfgSquaddieDef.hit_height mismatch");

/* Hitbox slice at obj->hitbox_4C (+0x4C). */
typedef struct Wave7ModsAiJfgSquaddieHitbox {
    u8 reserved_00[0x08];           /* 0x00..0x07 */
    u8 hit_status;                  /* 0x08 */
    u8 reserved_09[0x03];           /* 0x09..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
} Wave7ModsAiJfgSquaddieHitbox;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieHitbox, hit_status) == 0x08, "JfgSquaddieHitbox.hit_status mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieHitbox, pos) == 0x0C, "JfgSquaddieHitbox.pos mismatch");

/* Squadron controller link record at squadron->def_3C (+0x3C). */
typedef struct JfgSquadronDef3C {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    s8 active_mode;                 /* 0x24 */
} JfgSquadronDef3C;

STATIC_ASSERT(offsetof(JfgSquadronDef3C, active_mode) == 0x24, "JfgSquadronDef3C.active_mode mismatch");

/* ROM definition block passed to SquaddieInitFromRomdef(). */
typedef struct Wave7ModsAiJfgSquadRomdef {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    u8 move_yaw;                    /* 0x0A */
    u8 move_pitch;                  /* 0x0B */
    u8 move_speed;                  /* 0x0C */
    u8 rot_x;                       /* 0x0D */
    u8 rot_y;                       /* 0x0E */
    u8 rot_z;                       /* 0x0F */
    u8 def_index;                   /* 0x10 */
    u8 squad_id;                    /* 0x11 */
    s16 target_x;                   /* 0x12 */
    s16 target_y;                   /* 0x14 */
    s16 target_z;                   /* 0x16 */
    u8 link_slot;                   /* 0x18 */
} Wave7ModsAiJfgSquadRomdef;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadRomdef, pos_x) == 0x04, "JfgSquadRomdef.pos_x mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadRomdef, move_yaw) == 0x0A, "JfgSquadRomdef.move_yaw mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadRomdef, def_index) == 0x10, "JfgSquadRomdef.def_index mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadRomdef, target_x) == 0x12, "JfgSquadRomdef.target_x mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadRomdef, link_slot) == 0x18, "JfgSquadRomdef.link_slot mismatch");

/* Stack setup descriptor passed to objSetupObject() when spawning a squaddie. */
typedef struct JfgSquaddieSpawnSetup {
    u16 type_id;                    /* 0x00 */
    s8 size_flags;                  /* 0x02 */
    s8 reserved_03;                 /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 reserved_0A;                /* 0x0A */
    s16 reserved_0C;                /* 0x0C */
    s16 rot_x;                      /* 0x0E */
    s8 param_10;                    /* 0x10 */
    u8 reserved_11;                 /* 0x11 */
} JfgSquaddieSpawnSetup;

STATIC_ASSERT(offsetof(JfgSquaddieSpawnSetup, pos_x) == 0x04, "JfgSquaddieSpawnSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieSpawnSetup, rot_x) == 0x0E, "JfgSquaddieSpawnSetup.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieSpawnSetup, param_10) == 0x10, "JfgSquaddieSpawnSetup.param_10 mismatch");

/* Stack setup descriptor passed to objSetupObject() for electrocution FX. */
typedef struct JfgElectroSetup {
    u16 type_id;                    /* 0x00 */
    s8 size_flags;                  /* 0x02 */
    s8 reserved_03;                 /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    u8 reserved_0A[0x02];           /* 0x0A..0x0B */
    JfgSquadActorObj *owner;        /* 0x0C */
} JfgElectroSetup;

STATIC_ASSERT(offsetof(JfgElectroSetup, pos_x) == 0x04, "JfgElectroSetup.pos_x mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgElectroSetup, owner) == 0x0C, "JfgElectroSetup.owner mismatch");
#endif

/* Per-squaddie runtime state (gMod003_squadstidyeventlist_bss_17). */
struct JfgSquaddieState {
    u8 flags_00;                    /* 0x00 */
    u8 flags_01;                    /* 0x01 */
    u8 flags_02;                    /* 0x02 */
    u8 flags_03;                    /* 0x03 */
    u16 flags_04;                   /* 0x04 */
    u8 flags_06;                    /* 0x06 */
    u8 flags_07;                    /* 0x07 */
    u8 flags_08;                    /* 0x08 */
    u8 turn_shift_09;               /* 0x09 */
    u8 reserved_0A[0x02];           /* 0x0A..0x0B */
    s16 tilt_angle_0C;              /* 0x0C */
    s16 reserved_0E;                /* 0x0E */
    s16 field_10;                   /* 0x10 */
    u8 reserved_12[0x02];           /* 0x12..0x13 */
    u8 squad_id_14;                 /* 0x14 */
    u8 formation_slot_15;           /* 0x15 */
    u8 reserved_16;                 /* 0x16 */
    s8 field_17;                    /* 0x17 */
    u8 reserved_18;                 /* 0x18 */
    u8 field_19;                    /* 0x19 */
    u8 reserved_1A[0x02];           /* 0x1A..0x1B */
    s16 yaw_1C;                     /* 0x1C */
    s16 pitch_1E;                   /* 0x1E */
    f32 speed_20;                   /* 0x20 */
    JfgSquadronObj *owner_obj_24;   /* 0x24 */
    JfgSquadActorObj *next_member_28; /* 0x28 */
    Vec3f prev_pos_2C;              /* 0x2C..0x37 */
    Vec3f target_pos_38;            /* 0x38..0x43 */
    u8 reserved_44[0x02];           /* 0x44..0x45 */
    s16 field_46;                   /* 0x46 */
    u8 reserved_48[0x06];           /* 0x48..0x4D */
    s16 field_4E;                   /* 0x4E */
    u8 reserved_50[0x04];           /* 0x50..0x53 */
    s8 field_54;                    /* 0x54 */
    u8 reserved_55[0x02];           /* 0x55..0x56 */
    u8 field_57;                    /* 0x57 */
    u8 reserved_58[0x02];           /* 0x58..0x59 */
    u16 disabled_parts_mask_5A;     /* 0x5A */
    u8 reserved_5C[0x08];           /* 0x5C..0x63 */
    JfgSquadActorObj *target_obj_64;/* 0x64 */
    Vec3f home_pos_68;              /* 0x68..0x73 */
    Vec3f head_aim_pos_74;          /* 0x74..0x7F */
    Vec3f upper_aim_pos_80;         /* 0x80..0x8B */
    s16 head_yaw_8C;                /* 0x8C */
    s16 head_yaw_vel_8E;            /* 0x8E */
    s16 head_pitch_90;              /* 0x90 */
    s16 head_pitch_vel_92;          /* 0x92 */
    s16 upper_yaw_94;               /* 0x94 */
    s16 upper_yaw_vel_96;           /* 0x96 */
    s16 upper_pitch_98;             /* 0x98 */
    s16 upper_pitch_vel_9A;         /* 0x9A */
    s16 yaw_9C;                     /* 0x9C */
    u8 reserved_9E[0x08];           /* 0x9E..0xA5 */
    s16 field_A6;                   /* 0xA6 */
    union {
        JfgSquadActorObj *held_obj;
        s16 tilt_val;
    } slot_A8;                      /* 0xA8 */
    u8 reserved_AC[0x10];           /* 0xAC..0xBB */
    s32 snd_handle_BC;              /* 0xBC */
    u8 reserved_C0[0x08];           /* 0xC0..0xC7 */
    JfgSquadActorObj *electro_obj_C8; /* 0xC8 */
};

STATIC_ASSERT(offsetof(JfgSquaddieState, flags_04) == 0x04, "JfgSquaddieState.flags_04 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, turn_shift_09) == 0x09, "JfgSquaddieState.turn_shift_09 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, tilt_angle_0C) == 0x0C, "JfgSquaddieState.tilt_angle_0C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, formation_slot_15) == 0x15, "JfgSquaddieState.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, speed_20) == 0x20, "JfgSquaddieState.speed_20 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieState, owner_obj_24) == 0x24, "JfgSquaddieState.owner_obj_24 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, next_member_28) == 0x28, "JfgSquaddieState.next_member_28 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, target_pos_38) == 0x38, "JfgSquaddieState.target_pos_38 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, disabled_parts_mask_5A) == 0x5A, "JfgSquaddieState.disabled_parts_mask_5A mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, target_obj_64) == 0x64, "JfgSquaddieState.target_obj_64 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, head_aim_pos_74) == 0x74, "JfgSquaddieState.head_aim_pos_74 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, upper_aim_pos_80) == 0x80, "JfgSquaddieState.upper_aim_pos_80 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, head_yaw_8C) == 0x8C, "JfgSquaddieState.head_yaw_8C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, upper_yaw_94) == 0x94, "JfgSquaddieState.upper_yaw_94 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, slot_A8) == 0xA8, "JfgSquaddieState.slot_A8 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, snd_handle_BC) == 0xBC, "JfgSquaddieState.snd_handle_BC mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, electro_obj_C8) == 0xC8, "JfgSquaddieState.electro_obj_C8 mismatch");
#endif

/* Squaddie / target actor object instance (gMod003_squadstidyeventlist_bss_16). */
struct Wave7ModsAiJfgSquadActorObj {
    Vec3s rot;                      /* 0x00..0x05 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 reserved_28[0x0C];           /* 0x28..0x33 */
    f32 hit_radius;                 /* 0x34 */
    u8 reserved_38[0x02];           /* 0x38..0x39 */
    u8 def_index;                   /* 0x3A */
    u8 reserved_3B;                 /* 0x3B */
    OpaquePtr def_3C;               /* 0x3C */
    Wave7ModsAiJfgSquaddieDef *def_40;         /* 0x40 */
    u8 reserved_44[0x04];           /* 0x44..0x47 */
    s16 obj_type;                   /* 0x48 */
    s16 model_id;                   /* 0x4A */
    Wave7ModsAiJfgSquaddieHitbox *hitbox_4C;   /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    JfgSquaddieState *state_68;     /* 0x68 */
};

STATIC_ASSERT(offsetof(JfgSquadActorObj, scale) == 0x08, "JfgSquadActorObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, pos) == 0x0C, "JfgSquadActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, vel) == 0x1C, "JfgSquadActorObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, hit_radius) == 0x34, "JfgSquadActorObj.hit_radius mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, def_index) == 0x3A, "JfgSquadActorObj.def_index mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadActorObj, def_3C) == 0x3C, "JfgSquadActorObj.def_3C mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, def_40) == 0x40, "JfgSquadActorObj.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, obj_type) == 0x48, "JfgSquadActorObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, hitbox_4C) == 0x4C, "JfgSquadActorObj.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, state_68) == 0x68, "JfgSquadActorObj.state_68 mismatch");
#endif

/* Squadron controller runtime state (gMod003_squadstidyeventlist_bss_19). */
struct Wave7ModsAiJfgSquadronStateV4 {
    u8 squad_count_00;              /* 0x00 */
    u8 reserved_01;                 /* 0x01 */
    u8 scale_02;                    /* 0x02 */
    u8 reserved_03[0x0D];           /* 0x03..0x0F */
    s8 ring_off_x_10;               /* 0x10 */
    s8 ring_off_y_11;               /* 0x11 */
    s8 ring_off_z_12;               /* 0x12 */
    u8 reserved_13[0x07];           /* 0x13..0x19 */
    u8 behaviour_mode_1A;           /* 0x1A */
    s8 yaw_1B;                      /* 0x1B */
    s8 pitch_1C;                    /* 0x1C */
    s8 speed_1D;                    /* 0x1D */
    u8 reserved_1E[0x0C];           /* 0x1E..0x29 */
    s16 squad_param_2A;                   /* 0x2A */
    u16 baddy_type_2C;              /* 0x2C */
    u8 reserved_2E[0x05];           /* 0x2E..0x32 */
    u8 behaviour_33;                /* 0x33 */
    u8 reserved_34[0x14];           /* 0x34..0x47 */
    Vec3f offset_pos_48;            /* 0x48..0x53 */
    u8 reserved_54[0x04];           /* 0x54..0x57 */
    JfgSquadActorObj *member_head_58; /* 0x58 */
    u8 reserved_5C[0x06];           /* 0x5C..0x61 */
    u8 default_def_idx_62;                    /* 0x62 */
    u8 count_63;                    /* 0x63 */
    u8 squad_id_64;                 /* 0x64 */
    u8 reserved_65[0x11];           /* 0x65..0x75 */
    u8 vel_jitter_76;               /* 0x76 */
    u8 reserved_77[0x15];           /* 0x77..0x8B */
    s32 next_slot_8C;               /* 0x8C */
};

STATIC_ASSERT(offsetof(JfgSquadronState, scale_02) == 0x02, "JfgSquadronState.scale_02 mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, behaviour_mode_1A) == 0x1A, "JfgSquadronState.behaviour_mode_1A mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, speed_1D) == 0x1D, "JfgSquadronState.speed_1D mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, baddy_type_2C) == 0x2C, "JfgSquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, behaviour_33) == 0x33, "JfgSquadronState.behaviour_33 mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, offset_pos_48) == 0x48, "JfgSquadronState.offset_pos_48 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadronState, member_head_58) == 0x58, "JfgSquadronState.member_head_58 mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, squad_id_64) == 0x64, "JfgSquadronState.squad_id_64 mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, vel_jitter_76) == 0x76, "JfgSquadronState.vel_jitter_76 mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, next_slot_8C) == 0x8C, "JfgSquadronState.next_slot_8C mismatch");
#endif

/* Squadron controller object (gMod003_squadstidyeventlist_bss_18). */
struct Wave7ModsAiJfgSquadronObj {
    Vec3s rot;                      /* 0x00..0x05 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x24];           /* 0x18..0x3B */
    JfgSquadronDef3C *def_3C;       /* 0x3C */
    u8 reserved_40[0x28];           /* 0x40..0x67 */
    JfgSquadronState *state_68;     /* 0x68 */
};

STATIC_ASSERT(offsetof(JfgSquadronObj, pos) == 0x0C, "JfgSquadronObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadronObj, def_3C) == 0x3C, "JfgSquadronObj.def_3C mismatch");
STATIC_ASSERT(offsetof(JfgSquadronObj, state_68) == 0x68, "JfgSquadronObj.state_68 mismatch");
#endif

/* Zero-cast ABI and overlay global helpers. */
static inline s32 jfgF32Bits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline JfgSquadActorObj *jfgActiveSquaddieObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgSquaddieState *jfgActiveSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgSquadronObj *jfgActiveSquadronObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgSquadronState *jfgActiveSquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline Wave7ModsAiJfgBaddyData *jfgActiveBaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline JfgSquadActorObj *jfgActivePlayerObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_14 as scalar s32 instead of s16[64]. */
static inline s16 *jfgTiltListBuffer(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_14;

    return raw;
}

static inline s32 jfgTiltListToWord(s16 *buf) {
    return (s32)(intptr_t)buf;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgGetBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;

    return *slot;
}

static inline void jfgSetBaddyTypeIdx(s16 idx) {
    void *raw = &gMod003_squadstidyeventlist_bss_20;
    s16 *slot = raw;

    *slot = idx;
}

/* TODO: game_api.h types BaddyDataArray as s32 instead of JfgBaddyData *. */
static inline Wave7ModsAiJfgBaddyData *jfgGetBaddyDataTable(void) {
    return (Wave7ModsAiJfgBaddyData *)(uintptr_t)(u32)BaddyDataArray;
}

static inline s32 jfgBaddyDataToWord(const Wave7ModsAiJfgBaddyData *data) {
    return (s32)(intptr_t)data;
}

/* TODO: game_api.h types GetAnimData return value as s32 instead of pointer. */
static inline const JfgSquaddieAnimInfo *jfgGetAnimData(OpaquePtr obj) {
    return (const JfgSquaddieAnimInfo *)(uintptr_t)(u32)GetAnimData(obj);
}

static inline const Wave7ModsAiJfgPatrolNodeV2 *jfgGetPatrolNodes(void) {
    return PatrolNodes;
}

/* TODO: game_api.h types GetClosestPatrolNode arg 3 as u8 instead of f32 z. */
static inline s16 jfgGetClosestPatrolNode(f32 x, f32 y, f32 z, s32 region_group) {
    return GetClosestPatrolNode(x, y, (u8)jfgF32Bits(z), region_group);
}

static inline JfgSquadActorObj *jfgSpawnObject(OpaquePtr setup_desc) {
    OpaquePtr spawned = objSetupObject((s16 *)setup_desc, 1);

    return spawned;
}

static inline JfgSquadronObj *jfgGetSquadronFromId(s16 squad_id) {
    OpaquePtr squadron = GetSquadronFromIdentifier(squad_id);

    return squadron;
}

static inline JfgSquadronObj *jfgGetClosestControlType(f32 x, f32 y, f32 z, s32 control_type) {
    OpaquePtr closest = objGetClosestControlType(x, y, z, control_type);

    return closest;
}

static inline s32 jfgPlaySfxXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x/z. */
    return amSndPlayXYZ(sfx_id, jfgF32Bits(x), y, jfgF32Bits(z), priority, handle_out);
}

static inline void jfgInitObjectHit(
    JfgSquadActorObj *obj,
    s16 hit_id,
    s8 shape,
    s8 group,
    s16 off_x,
    s16 off_y,
    s16 off_z,
    f32 radius,
    f32 height,
    f32 mass,
    f32 impulse,
    u16 flags
) {
    /* TODO: game_api.h types hitInitObjectHit arg 0 as f32 * instead of OpaquePtr obj. */
    OpaquePtr raw = obj;

    hitInitObjectHit((f32 *)raw, hit_id, shape, group, off_x, off_y, off_z, radius, height, mass, impulse, flags);
}

static inline void jfgDragonflyTilt(JfgSquadActorObj *squaddie, s16 **cursor_io) {
    OpaquePtr raw_cursor = *cursor_io;
    BytePtr byte_cursor = raw_cursor;

    DragonflyTilt(squaddie, &byte_cursor);
    raw_cursor = byte_cursor;
    *cursor_io = raw_cursor;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B22_H */
