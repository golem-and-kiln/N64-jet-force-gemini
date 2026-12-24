#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B05_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B05_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_3_ops.c (mantisControl) and
 * src/game/modules/bosses/mod_bosses_4.c (mizarHitCallBack,
 * mizarExplosionCallBack, mizarCutCamera) (batch wave6a_mods_bosses_b05).
 */

/* ============================================================================
 * Mantis Boss Constants, Enums, and Structures (mod_067_mantismissilefree)
 * ============================================================================ */

#define JFG_MANTIS_PAIR_COUNT             2
#define JFG_MANTIS_LIMB_COUNT             6
#define JFG_MANTIS_JOINT_CMD_HEADER_COUNT 5
#define JFG_MANTIS_VOLLEY_SHOT_COUNT      5

#define JFG_MANTIS_END_SENTINEL           0xFFU
#define JFG_MANTIS_NO_LIMB_SENTINEL       0xFEU
#define JFG_MANTIS_PART_INACTIVE          0xFFU
#define JFG_MANTIS_HITBOX_NO_HIT          0xFFU

#define JFG_MANTIS_HITBOX_FLAG_ACTIVE     0x20U
#define JFG_MANTIS_HITBOX_FLAG_DAMAGED    0x40U

#define JFG_MANTIS_LIMB_FLAG_DESTROYED    0x01U
#define JFG_MANTIS_LIMB_FLAG_ATTACKING    0x02U
#define JFG_MANTIS_LIMB_FLAG_HIT          0x04U
#define JFG_MANTIS_LIMB_MASK_PHASE_A      0x30U
#define JFG_MANTIS_LIMB_MASK_PHASE_B      0xC0U

#define JFG_MANTIS_JOINT_CMD_END          0x1000
#define JFG_MANTIS_JOINT_HIDE_FLAG        0x4000
#define JFG_MANTIS_JOINT_HIDE_VALUE       0x20

#define JFG_MANTIS_JOINT_NECK_BASE        8
#define JFG_MANTIS_JOINT_HEAD_0           0xC8
#define JFG_MANTIS_JOINT_HEAD_1           0xCE
#define JFG_MANTIS_JOINT_HEAD_2           0xD4
#define JFG_MANTIS_JOINT_HEAD_3           0xDA

#define JFG_MANTIS_CMD_DIE_PHASE_1        (-0x0B)
#define JFG_MANTIS_CMD_DIE_PHASE_2        (-0x0C)
#define JFG_MANTIS_CMD_DIE_PHASE_3        (-0x0D)
#define JFG_MANTIS_CMD_DIE_FINAL          (-0x11)

#define JFG_MANTIS_HP_PLAYER_MIN_GUARD    0x100
#define JFG_MANTIS_HP_PHASE_2             0xF00
#define JFG_MANTIS_HP_PHASE_3             0x1E00
#define JFG_MANTIS_HP_PHASE_4             0x3200

#define JFG_MANTIS_IDLE_SYNC_TICKS        0x0F
#define JFG_MANTIS_PLAYER_WIN_TIMER       0x3C
#define JFG_MANTIS_VICTORY_LEVEL_ID       0x189

#define JFG_MANTIS_ANIM_SPD_FIRE_MISSILES 0.0037499999f
#define JFG_MANTIS_ANIM_SPD_JUMP          0.0085000005f
#define JFG_MANTIS_ANIM_SPD_JAW_A         0.0070000002f
#define JFG_MANTIS_ANIM_SPD_JAW_B         0.0049999999f
#define JFG_MANTIS_ANIM_SPD_CHEST         0.00667f
#define JFG_MANTIS_ANIM_SPD_VOLLEY        0.0083400002f
#define JFG_MANTIS_ANIM_SPD_PHASE_RECOVER 0.0041700001f
#define JFG_MANTIS_ANIM_SPD_TAIL          0.0080000004f
#define JFG_MANTIS_ANIM_SPD_DEATH         0.0041299998f

#define JFG_MANTIS_JUMP_ARC_HIGH          400.0f
#define JFG_MANTIS_JUMP_ARC_LOW           250.0f
#define JFG_MANTIS_JUMP_PHASE_5_DENOM     0.375f
#define JFG_MANTIS_HALF_TURN_RAD_UNITS    32768.0f

#define JFG_MANTIS_OBJ_TYPE_MISSILE       0x2D6
#define JFG_MANTIS_OBJ_TYPE_BOLT          0x2D9
#define JFG_MANTIS_OBJ_TYPE_ENERGY        0x2E7
#define JFG_MANTIS_MISSILE_YAW_OFFSET     0x4000
#define JFG_MANTIS_VOLLEY_YAW_START       0x7800
#define JFG_MANTIS_VOLLEY_YAW_STEP        0x400
#define JFG_MANTIS_YAW_HALF_TURN          0x8000

#define JFG_MANTIS_MISSILE_PARAM_10       5
#define JFG_MANTIS_MISSILE_PARAM_11       (-0x4B)
#define JFG_MANTIS_MISSILE_PARAM_12       0x113
#define JFG_MANTIS_MISSILE_PARAM_14       0x16C
#define JFG_MANTIS_MISSILE_PARAM_16       0x16C
#define JFG_MANTIS_MISSILE_PARAM_18       0x888
#define JFG_MANTIS_MISSILE_PARAM_1A       0x28

#define JFG_MANTIS_BOLT_KIND_JAW          2
#define JFG_MANTIS_BOLT_KIND_CHEST        3
#define JFG_MANTIS_BOLT_KIND_TAIL         4
#define JFG_MANTIS_BOLT_PARAM_DEFAULT     0x14
#define JFG_MANTIS_BOLT_PARAM_VOLLEY      0x19
#define JFG_MANTIS_BOLT_SCALE_JAW         0.25f
#define JFG_MANTIS_BOLT_SCALE_VOLLEY      0.5f
#define JFG_MANTIS_BOLT_SCALE_CHEST       1.0f
#define JFG_MANTIS_BOLT_SPEED_JAW         16.0f
#define JFG_MANTIS_BOLT_SPEED_CHEST       20.0f
#define JFG_MANTIS_BOLT_SPEED_VOLLEY      16.0f
#define JFG_MANTIS_BOLT_SPEED_TAIL        20.0f

#define JFG_MANTIS_SFX_MISSILE            0xF3
#define JFG_MANTIS_SFX_JAW_SHOT           0x1BB
#define JFG_MANTIS_SFX_CHEST_SHOT         0x1BC
#define JFG_MANTIS_SFX_VOLLEY_SHOT        0xC4
#define JFG_MANTIS_SFX_TAIL_SHOT          0xC5
#define JFG_MANTIS_SFX_ROAR               0x1B2
#define JFG_MANTIS_SFX_FLAGS              4

#define JFG_MANTIS_PHASE4_TUNE_ID         0x35
#define JFG_MANTIS_PHASE4_TUNE_VOL        0x70
#define JFG_MANTIS_PHASE4_TUNE_FADE_SEC   10.0f
#define JFG_MANTIS_PHASE4_TUNE_FADE_ARG   0x50
#define JFG_MANTIS_DEATH_TUNE_FADE_SEC    0.5f

typedef enum JfgMantisAiState {
    JFG_MANTIS_STATE_IDLE_A        = 0,
    JFG_MANTIS_STATE_FIRE_MISSILES = 1,
    JFG_MANTIS_STATE_JUMP_A        = 2,
    JFG_MANTIS_STATE_JUMP_B        = 3,
    JFG_MANTIS_STATE_HOP_A         = 4,
    JFG_MANTIS_STATE_HOP_B         = 5,
    JFG_MANTIS_STATE_HOP_C         = 6,
    JFG_MANTIS_STATE_HOP_D         = 7,
    JFG_MANTIS_STATE_HOP_E         = 8,
    JFG_MANTIS_STATE_HOP_F         = 9,
    JFG_MANTIS_STATE_JAW_ATTACK_A  = 10,
    JFG_MANTIS_STATE_JAW_ATTACK_B  = 11,
    JFG_MANTIS_STATE_IDLE_B        = 12,
    JFG_MANTIS_STATE_TRANSITION_A  = 13,
    JFG_MANTIS_STATE_TRANSITION_B  = 14,
    JFG_MANTIS_STATE_CHEST_ATTACK  = 15,
    JFG_MANTIS_STATE_VOLLEY_ATTACK = 16,
    JFG_MANTIS_STATE_RECOVER_P2    = 17,
    JFG_MANTIS_STATE_RECOVER_P3    = 18,
    JFG_MANTIS_STATE_RECOVER_P4    = 19,
    JFG_MANTIS_STATE_TAIL_ATTACK_A = 20,
    JFG_MANTIS_STATE_TAIL_ATTACK_B = 21,
    JFG_MANTIS_STATE_ROAR_PHASE4   = 22,
    JFG_MANTIS_STATE_DEATH         = 23
} JfgMantisAiState;

typedef enum JfgMantisSpawnCmd {
    JFG_MANTIS_SPAWN_NONE          = 0,
    JFG_MANTIS_SPAWN_MISSILES      = 1,
    JFG_MANTIS_SPAWN_JAW_A         = 10,
    JFG_MANTIS_SPAWN_JAW_B         = 11,
    JFG_MANTIS_SPAWN_CHEST         = 15,
    JFG_MANTIS_SPAWN_VOLLEY        = 16,
    JFG_MANTIS_SPAWN_TAIL_A        = 20,
    JFG_MANTIS_SPAWN_TAIL_B        = 21
} JfgMantisSpawnCmd;

/* Animation ID and playback speed entry in mod_067_mantismissilefree (8 bytes). */
typedef struct Wave6aModsBossesJfgMantisAnimEntry {
    s32 anim_id;                /* 0x00 */
    f32 speed;                  /* 0x04 */
} Wave6aModsBossesJfgMantisAnimEntry;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMantisAnimEntry) == 8, "JfgMantisAnimEntry must be 8 bytes");

/* Hitbox part-to-limb mapping entry at gMod067_mantismissilefree_data_1 (2 bytes). */
typedef struct JfgMantisPartMapEntry {
    u8 part_index;              /* 0x00 */
    u8 limb_index;              /* 0x01 */
} JfgMantisPartMapEntry;

STATIC_ASSERT(sizeof(JfgMantisPartMapEntry) == 2, "JfgMantisPartMapEntry must be 2 bytes");

/* Joint override command entry in JfgMantisState::joint_cmds (4 bytes). */
typedef struct JfgMantisJointCmd {
    s16 cmd_id;                 /* 0x00 */
    s16 value;                  /* 0x02 */
} JfgMantisJointCmd;

STATIC_ASSERT(sizeof(JfgMantisJointCmd) == 4, "JfgMantisJointCmd must be 4 bytes");

/* 52-byte hitbox part entry used by Mantis hitbox->parts array. */
typedef struct JfgMantisHitboxPart {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x18];       /* 0x18..0x2F */
    u8 flags_30;                /* 0x30 */
    u8 reserved_31[0x03];       /* 0x31..0x33 */
} JfgMantisHitboxPart;

STATIC_ASSERT(sizeof(JfgMantisHitboxPart) == 0x34, "JfgMantisHitboxPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgMantisHitboxPart, pos) == 0x0C, "JfgMantisHitboxPart.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisHitboxPart, flags_30) == 0x30, "JfgMantisHitboxPart.flags_30 offset mismatch");

/* Mantis/player hitbox header at obj->hitbox (+0x4C). */
typedef struct Wave6aModsBossesJfgMantisHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 reserved_08[0x29];       /* 0x08..0x30 */
    u8 hit_part_31;             /* 0x31 */
    u8 reserved_32[0x0E];       /* 0x32..0x3F */
    JfgMantisHitboxPart *parts; /* 0x40 */
} Wave6aModsBossesJfgMantisHitbox;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisHitbox, hp) == 0x06, "JfgMantisHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisHitbox, hit_part_31) == 0x31, "JfgMantisHitbox.hit_part_31 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisHitbox, parts) == 0x40, "JfgMantisHitbox.parts offset mismatch");

/* Exact layout of Mantis AI state block (+0x68) matching binary offsets. */
typedef struct JfgMantisCtrlState {
    s8 mantis_id;                       /* 0x00 */
    s8 ai_state;                        /* 0x01 */
    s8 jump_slot;                       /* 0x02 */
    u8 spawn_cmd;                       /* 0x03 */
    u8 reserved_04[0x05];               /* 0x04..0x08 */
    u8 limb_flags[6];                   /* 0x09..0x0E */
    s8 idle_timer;                      /* 0x0F */
    Vec3f jump_start;                   /* 0x10..0x1B */
    s16 jump_rot_start_x;               /* 0x1C */
    s16 jump_rot_start_y;               /* 0x1E */
    Vec3f jump_delta;                   /* 0x20..0x2B */
    s16 jump_rot_delta_x;               /* 0x2C */
    s16 jump_rot_delta_y;               /* 0x2E */
    s32 neck_yaw;                       /* 0x30 */
    OpaquePtr explosion_script;         /* 0x34 */
    s32 explosion_timer;                /* 0x38 */
    u8 detached_parts[6];               /* 0x3C..0x41 */
    JfgMantisJointCmd joint_cmds[32];   /* 0x42.. */
} JfgMantisCtrlState;

STATIC_ASSERT(offsetof(JfgMantisCtrlState, limb_flags) == 0x09, "JfgMantisCtrlState.limb_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, idle_timer) == 0x0F, "JfgMantisCtrlState.idle_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, jump_start) == 0x10, "JfgMantisCtrlState.jump_start offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, jump_rot_start_x) == 0x1C, "JfgMantisCtrlState.jump_rot_start_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, jump_delta) == 0x20, "JfgMantisCtrlState.jump_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, jump_rot_delta_x) == 0x2C, "JfgMantisCtrlState.jump_rot_delta_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, neck_yaw) == 0x30, "JfgMantisCtrlState.neck_yaw offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisCtrlState, explosion_script) == 0x34, "JfgMantisCtrlState.explosion_script offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, explosion_timer) == 0x38, "JfgMantisCtrlState.explosion_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, detached_parts) == 0x3C, "JfgMantisCtrlState.detached_parts offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisCtrlState, joint_cmds) == 0x42, "JfgMantisCtrlState.joint_cmds offset mismatch");
#endif

/* Mount positions block A at anim_model->mounts_68 (+0x68). */
typedef struct JfgMantisMountsA {
    Vec3f tail_pos;             /* 0x00..0x0B */
    Vec3f left_missile_pos;     /* 0x0C..0x17 */
    Vec3f right_missile_pos;    /* 0x18..0x23 */
    u8 reserved_24[0x3C];       /* 0x24..0x5F */
    Vec3f jaw_pos;              /* 0x60..0x6B */
    u8 reserved_6C[0x24];       /* 0x6C..0x8F */
    Vec3f chest_pos;            /* 0x90..0x9B */
} JfgMantisMountsA;

STATIC_ASSERT(offsetof(JfgMantisMountsA, left_missile_pos) == 0x0C, "JfgMantisMountsA.left_missile_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMountsA, right_missile_pos) == 0x18, "JfgMantisMountsA.right_missile_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMountsA, jaw_pos) == 0x60, "JfgMantisMountsA.jaw_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMountsA, chest_pos) == 0x90, "JfgMantisMountsA.chest_pos offset mismatch");

/* Mount positions block B at anim_model->mounts_70 (+0x70). */
typedef struct JfgMantisMountsB {
    u8 reserved_00[0xE4];       /* 0x00..0xE3 */
    Vec3f volley_pos;           /* 0xE4..0xEF */
} JfgMantisMountsB;

STATIC_ASSERT(offsetof(JfgMantisMountsB, volley_pos) == 0xE4, "JfgMantisMountsB.volley_pos offset mismatch");

/* Mantis animated model instance pointed to by *mantis_obj->model_slot (+0x6C). */
typedef struct JfgMantisAnimModel {
    OpaquePtr anim_data;        /* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 dirty_0A;                /* 0x0A */
    s8 light_slot_idx;          /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    s32 *light_slots[8];        /* 0x10.. */
    u8 reserved_30[0x38];       /* 0x30..0x67 */
    JfgMantisMountsA *mounts_a; /* 0x68 */
    u8 reserved_6C[0x04];       /* 0x6C..0x6F */
    JfgMantisMountsB *mounts_b; /* 0x70 */
} JfgMantisAnimModel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisAnimModel, dirty_0A) == 0x0A, "JfgMantisAnimModel.dirty_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisAnimModel, light_slot_idx) == 0x0B, "JfgMantisAnimModel.light_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisAnimModel, light_slots) == 0x10, "JfgMantisAnimModel.light_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisAnimModel, mounts_a) == 0x68, "JfgMantisAnimModel.mounts_a offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisAnimModel, mounts_b) == 0x70, "JfgMantisAnimModel.mounts_b offset mismatch");
#endif

/* Player controller state at player_obj->state (+0x68). */
typedef struct JfgMantisPlayerState {
    u8 reserved_00[0x5C8];      /* 0x00..0x5C7 */
    s16 level_exit_timer;       /* 0x5C8 */
} JfgMantisPlayerState;

STATIC_ASSERT(offsetof(JfgMantisPlayerState, level_exit_timer) == 0x5C8, "JfgMantisPlayerState.level_exit_timer offset mismatch");

/* Player object prefix used by mantisControl. */
typedef struct JfgMantisPlayerObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    Wave6aModsBossesJfgMantisHitbox *hitbox;    /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    JfgMantisPlayerState *state;/* 0x68 */
} JfgMantisPlayerObj;

STATIC_ASSERT(offsetof(JfgMantisPlayerObj, pos) == 0x0C, "JfgMantisPlayerObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisPlayerObj, hitbox) == 0x4C, "JfgMantisPlayerObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisPlayerObj, state) == 0x68, "JfgMantisPlayerObj.state offset mismatch");
#endif

/* Mantis boss object layout matching binary offsets. */
typedef struct Wave6aModsBossesJfgMantisObjV2 {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x10];           /* 0x18..0x27 */
    f32 anim_frame;                 /* 0x28 */
    u8 reserved_2C[0x20];           /* 0x2C..0x4B */
    Wave6aModsBossesJfgMantisHitbox *hitbox;        /* 0x4C */
    u8 reserved_50[0x04];           /* 0x50..0x53 */
    OpaquePtr light_data;           /* 0x54 */
    u8 reserved_58[0x10];           /* 0x58..0x67 */
    JfgMantisCtrlState *state;      /* 0x68 */
    JfgMantisAnimModel **model_slot;/* 0x6C */
} Wave6aModsBossesJfgMantisObjV2;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisObjV2, pos) == 0x0C, "JfgMantisObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisObjV2, anim_frame) == 0x28, "JfgMantisObj.anim_frame offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisObjV2, hitbox) == 0x4C, "JfgMantisObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisObjV2, light_data) == 0x54, "JfgMantisObj.light_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisObjV2, state) == 0x68, "JfgMantisObj.state offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisObjV2, model_slot) == 0x6C, "JfgMantisObj.model_slot offset mismatch");
#endif

/* Missile setup descriptor (0x2D6) passed to objSetupObject. */
typedef struct Wave6aModsBossesJfgMantisMissileSetup {
    s16 obj_type;               /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 yaw;                    /* 0x0A */
    s16 pitch;                  /* 0x0C */
    s16 roll;                   /* 0x0E */
    s8 param_10;                /* 0x10 */
    s8 param_11;                /* 0x11 */
    s16 param_12;               /* 0x12 */
    s16 param_14;               /* 0x14 */
    s16 param_16;               /* 0x16 */
    s16 param_18;               /* 0x18 */
    s16 param_1A;               /* 0x1A */
} Wave6aModsBossesJfgMantisMissileSetup;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMantisMissileSetup) == 0x1C, "JfgMantisMissileSetup must be 28 bytes");

/* Bolt/energy projectile setup descriptor (0x2D9 / 0x2E7) passed to objSetupObject. */
typedef struct JfgMantisShotSetup {
    s16 obj_type;               /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 kind;                    /* 0x0A */
    s8 param_0B;                /* 0x0B */
    s16 yaw;                    /* 0x0C */
    s16 pitch;                  /* 0x0E */
    f32 scale;                  /* 0x10 */
    f32 speed;                  /* 0x14 */
    Wave6aModsBossesJfgMantisObjV2 *owner;        /* 0x18 */
} JfgMantisShotSetup;

STATIC_ASSERT(offsetof(JfgMantisShotSetup, yaw) == 0x0C, "JfgMantisShotSetup.yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisShotSetup, scale) == 0x10, "JfgMantisShotSetup.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisShotSetup, speed) == 0x14, "JfgMantisShotSetup.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisShotSetup, owner) == 0x18, "JfgMantisShotSetup.owner offset mismatch");

/* Spawned projectile header with timer field at +0x3C. */
typedef struct JfgMantisSpawnedShot {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    s32 timer_3C;               /* 0x3C */
} JfgMantisSpawnedShot;

STATIC_ASSERT(offsetof(JfgMantisSpawnedShot, pos) == 0x0C, "JfgMantisSpawnedShot.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisSpawnedShot, timer_3C) == 0x3C, "JfgMantisSpawnedShot.timer_3C offset mismatch");

/* ============================================================================
 * Mizar Boss Constants, Enums, and Structures (mod_068_mizarinit)
 * ============================================================================ */

#define JFG_MIZAR_HIT_TYPE_SPURT          0x9E
#define JFG_MIZAR_STATE_FLAG_LOW_SPURT    0x20
#define JFG_MIZAR_SPURT_COUNT             6
#define JFG_MIZAR_SPURT_ANGLE_JITTER      0x1000
#define JFG_MIZAR_SPURT_LOW_SPEED_MIN     1
#define JFG_MIZAR_SPURT_LOW_SPEED_MAX     4
#define JFG_MANTIS_UNUSED_ZERO            0
#define JFG_MIZAR_SPURT_HIGH_SPEED_MIN    5
#define JFG_MIZAR_SPURT_HIGH_SPEED_MAX    10
#define JFG_MIZAR_SPURT_BLOOD_TYPE        4
#define JFG_MIZAR_SPURT_BLOOD_SCALE       2.0f
#define JFG_MIZAR_HIT_SFX_MIN             0xAB
#define JFG_MIZAR_HIT_SFX_MAX             0xAD
#define JFG_MIZAR_HIT_SFX_FLAGS           4
#define JFG_MIZAR_ALPHA_MAX_F             255.0f
#define JFG_MIZAR_YAW_HALF_TURN           0x8000

#define JFG_MIZAR_BODY_REGION_COUNT       11

/* Mizar body region definition in gMod068_mizarinit_data_15 (12 bytes). */
typedef struct JfgMizarBodyRegion {
    s16 reserved_00;            /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 start_part;             /* 0x04 */
    s16 end_part;               /* 0x06 */
    s16 reserved_08;            /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
} JfgMizarBodyRegion;

STATIC_ASSERT(sizeof(JfgMizarBodyRegion) == 12, "JfgMizarBodyRegion must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMizarBodyRegion, start_part) == 4, "JfgMizarBodyRegion.start_part offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisHitbox, parts) == 0x40, "JfgMantisHitbox.parts offset mismatch");

/* Mizar per-region runtime state in gMod068_mizarinit_bss_18 (32 bytes). */
typedef struct JfgMizarRegionState {
    u8 reserved_00[0x13];       /* 0x00..0x12 */
    s8 active;                  /* 0x13 */
    u8 reserved_14[0x0C];       /* 0x14..0x1F */
} JfgMizarRegionState;

STATIC_ASSERT(sizeof(JfgMizarRegionState) == 0x20, "JfgMizarRegionState must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMizarRegionState, active) == 0x13, "JfgMizarRegionState.active offset mismatch");

/* Mizar hitbox part descriptor in mizarExplosionCallBack (52 bytes). */
typedef struct JfgMizarHitboxPart {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    f32 radius;                 /* 0x24 */
    u8 reserved_28[0x04];       /* 0x28..0x2B */
    s16 damage;                 /* 0x2C */
    u8 reserved_2E[0x06];       /* 0x2E..0x33 */
} JfgMizarHitboxPart;

STATIC_ASSERT(sizeof(JfgMizarHitboxPart) == 0x34, "JfgMizarHitboxPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgMizarHitboxPart, pos) == 0x0C, "JfgMizarHitboxPart.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHitboxPart, radius) == 0x24, "JfgMizarHitboxPart.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHitboxPart, damage) == 0x2C, "JfgMizarHitboxPart.damage offset mismatch");

/* Mizar hitbox header at mizar_obj->hitbox (+0x4C). */
typedef struct JfgMizarHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 total_hp;               /* 0x06 */
    u8 reserved_08[0x38];       /* 0x08..0x3F */
    JfgMizarHitboxPart *parts;  /* 0x40 */
} JfgMizarHitbox;

STATIC_ASSERT(offsetof(JfgMizarHitbox, total_hp) == 0x06, "JfgMizarHitbox.total_hp offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHitbox, parts) == 0x40, "JfgMizarHitbox.parts offset mismatch");

/* Mizar hit-part definition pointed to by JfgMizarHitRecord::def. */
typedef struct JfgMizarHitPartDef {
    u8 reserved_00[0x2F];       /* 0x00..0x2E */
    u8 active_flag;             /* 0x2F */
} JfgMizarHitPartDef;

STATIC_ASSERT(offsetof(JfgMizarHitPartDef, active_flag) == 0x2F, "JfgMizarHitPartDef.active_flag offset mismatch");

/* Mizar hit callback part record passed as 3rd argument to mizarHitCallBack. */
typedef struct JfgMizarHitRecord {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    JfgMizarHitPartDef *def;    /* 0x08 */
    u32 reserved_0C;            /* 0x0C */
    Vec3f pos;                  /* 0x10..0x1B */
} JfgMizarHitRecord;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarHitRecord, def) == 0x08, "JfgMizarHitRecord.def offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHitRecord, pos) == 0x10, "JfgMizarHitRecord.pos offset mismatch");
#endif

/* Mizar incoming projectile/hit descriptor passed as 2nd argument to mizarHitCallBack. */
typedef struct JfgMizarHitInfo {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    Vec3f dir;                  /* 0x1C..0x27 */
    u8 reserved_28[0x20];       /* 0x28..0x47 */
    s16 hit_type;               /* 0x48 */
} JfgMizarHitInfo;

STATIC_ASSERT(offsetof(JfgMizarHitInfo, dir) == 0x1C, "JfgMizarHitInfo.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHitInfo, hit_type) == 0x48, "JfgMizarHitInfo.hit_type offset mismatch");

/* Mizar explosion event descriptor passed to mizarExplosionCallBack. */
typedef struct JfgMizarExplosion {
    Vec3f pos;                  /* 0x00..0x0B */
    f32 max_dist;               /* 0x0C */
    f32 falloff_rate;           /* 0x10 */
} JfgMizarExplosion;

STATIC_ASSERT(offsetof(JfgMizarExplosion, max_dist) == 0x0C, "JfgMizarExplosion.max_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarExplosion, falloff_rate) == 0x10, "JfgMizarExplosion.falloff_rate offset mismatch");

/* Mizar AI state block at mizar_obj->state (+0x68). */
typedef struct Wave6aModsBossesJfgMizarState {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    s32 flags;                  /* 0x48 */
} Wave6aModsBossesJfgMizarState;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarState, flags) == 0x48, "JfgMizarState.flags offset mismatch");

/* Mizar boss object prefix. */
typedef struct JfgMizarObj {
    u8 reserved_00[0x4C];       /* 0x00..0x4B */
    JfgMizarHitbox *hitbox;     /* 0x4C */
    u8 reserved_50[0x04];       /* 0x50..0x53 */
    f32 *alpha_ptr;             /* 0x54 */
    u8 reserved_58[0x10];       /* 0x58..0x67 */
    Wave6aModsBossesJfgMizarState *state;       /* 0x68 */
} JfgMizarObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarObj, hitbox) == 0x4C, "JfgMizarObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObj, alpha_ptr) == 0x54, "JfgMizarObj.alpha_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObj, state) == 0x68, "JfgMizarObj.state offset mismatch");
#endif

/* Cutscene camera object passed to mizarCutCamera. */
typedef struct JfgMizarCam {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    u8 reserved_06[0x06];       /* 0x06..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgMizarCam;

STATIC_ASSERT(offsetof(JfgMizarCam, pos) == 0x0C, "JfgMizarCam.pos offset mismatch");

/* ============================================================================
 * Zero-Cast ABI Helpers
 * ============================================================================ */

static inline s32 jfg_boss_f32_bits(f32 value) {
    s32 bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline void jfg_boss_snd_play_xyz(u16 sfx_id, Vec3f pos, u8 flags) {
    (void)amSndPlayXYZ(sfx_id, jfg_boss_f32_bits(pos.x), pos.y, jfg_boss_f32_bits(pos.z), flags, NULL);
}

/* Mantis ABI helpers */

static inline Wave6aModsBossesJfgMantisObjV2 *jfg_mantis_obj_from_s16(s16 *obj_raw) {
    return (Wave6aModsBossesJfgMantisObjV2 *)(void *)obj_raw;
}

static inline JfgMantisPlayerObj *jfg_mantis_get_player(s32 player_idx) {
    return (JfgMantisPlayerObj *)(intptr_t)objGetPlayerNo(player_idx);
}

static inline Wave6aModsBossesJfgMantisObjV2 **jfg_mantis_pair_table(void) {
    return (Wave6aModsBossesJfgMantisObjV2 **)(void *)&gMod067_mantismissilefree_data_4;
}

static inline const JfgMantisPartMapEntry *jfg_mantis_part_map(void) {
    return (const JfgMantisPartMapEntry *)(const void *)&gMod067_mantismissilefree_data_1;
}

/*
 * TODO: The 24-entry Mantis animation table at 0x810B8308..0x810B83C7 immediately precedes
 * gMod067_mantismissilefree_data_1 (0x810B83C8) and is not yet named in symbol_addrs.txt.
 */
static inline const Wave6aModsBossesJfgMantisAnimEntry *jfg_mantis_anim_table(void) {
    const u8 *data1_bytes = (const u8 *)(const void *)&gMod067_mantismissilefree_data_1;
    return (const Wave6aModsBossesJfgMantisAnimEntry *)(const void *)(data1_bytes - 0xC0);
}

/*
 * 5 symmetric volley speed multipliers [0.9f, 0.95f, 1.0f, 0.95f, 0.9f] ending at
 * gMod067_mantismissilefree_data_9 (0x810B8B58).
 */
static inline const f32 *jfg_mantis_volley_speeds(void) {
    const u8 *end_bytes = (const u8 *)(const void *)&gMod067_mantismissilefree_data_9;
    return (const f32 *)(const void *)(end_bytes - 0x10);
}

static inline OpaquePtr jfg_mantis_explosion_script_p1(void) {
    return (OpaquePtr)(void *)&gMod067_mantismissilefree_data_5;
}

static inline OpaquePtr jfg_mantis_explosion_script_p2(void) {
    return (OpaquePtr)(void *)&gMod067_mantismissilefree_data_6;
}

static inline OpaquePtr jfg_mantis_explosion_script_p3(void) {
    return (OpaquePtr)(void *)&gMod067_mantismissilefree_data_7;
}

static inline OpaquePtr jfg_mantis_explosion_script_p4(void) {
    return (OpaquePtr)(void *)&gMod067_mantismissilefree_data_8;
}

static inline void jfg_mantis_edit_menu(Wave6aModsBossesJfgMantisObjV2 *mantis_obj) {
    mantisEditMenu((s32)(intptr_t)mantis_obj);
}

static inline void jfg_mantis_ensure_not_targetted(Wave6aModsBossesJfgMantisObjV2 *mantis_obj) {
    objEnsureNotTargetted((s32)(intptr_t)mantis_obj);
}

static inline void jfg_mantis_land(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *state) {
    mantisLand((OpaquePtr)mantis_obj, (s32)(intptr_t)state);
}

static inline void jfg_mantis_step3_cmd(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *state, s32 cmd_code) {
    /* TODO: game_api.h types param 3 of mantismissilefree_step_3 as s16 *, though the binary passes integer command codes. */
    mantismissilefree_step_3((s16 *)(void *)mantis_obj, (OpaquePtr)state, (s16 *)(intptr_t)cmd_code);
}

static inline void jfg_mantis_step4(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *state) {
    mantismissilefree_step_4((s16 *)(void *)mantis_obj, (OpaquePtr)state);
}

static inline void jfg_mantis_step5(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *state, s32 dt) {
    mantismissilefree_step_5((s16 *)(void *)mantis_obj, (OpaquePtr)state, dt);
}

static inline JfgMantisSpawnedShot *jfg_mantis_spawn_missile(Wave6aModsBossesJfgMantisMissileSetup *setup) {
    return (JfgMantisSpawnedShot *)(void *)objSetupObject((s16 *)(void *)setup, 1);
}

static inline JfgMantisSpawnedShot *jfg_mantis_spawn_shot(JfgMantisShotSetup *setup) {
    return (JfgMantisSpawnedShot *)(void *)objSetupObject((s16 *)(void *)setup, 1);
}

static inline void jfg_mantis_gen_anim_and_light(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisAnimModel *model) {
    modGenAnimMatrices((BytePtr)model, model->anim_data, (OpaquePtr)mantis_obj, 1.0f, 0.0f);
    lightObject((OpaquePtr)mantis_obj, (OpaquePtr)model, mantis_obj->light_data,
                model->light_slots[model->light_slot_idx]);
}

/* Mizar ABI helpers */

static inline const JfgMizarBodyRegion *jfg_mizar_body_regions(void) {
    return (const JfgMizarBodyRegion *)(const void *)&gMod068_mizarinit_data_15;
}

static inline const JfgMizarRegionState *jfg_mizar_region_states(void) {
    return (const JfgMizarRegionState *)(const void *)&gMod068_mizarinit_bss_18;
}

/* TODO: jfg_overlay_globals.h types gMod068_mizarinit_bss_88 as s32 instead of f32. */
static inline f32 jfg_mizar_cam_base_x(void) {
    f32 value;
    memcpy(&value, &gMod068_mizarinit_bss_88, sizeof(value));
    return value;
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B05_H */
