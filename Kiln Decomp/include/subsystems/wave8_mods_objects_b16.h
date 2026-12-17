#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B16_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B16_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_19_helpers.c and
 * src/game/modules/objects/mod_objects_19_ops.c (batch wave8_mods_objects_b16).
 */

/* FatBob phase/event IDs, part indices, object types, and sound/effect constants. */
typedef enum JfgFatBobPhaseEvent {
    JFG_FATBOB_EVT_AIM_PLASMA       = 1,
    JFG_FATBOB_EVT_FIRE_PLASMA      = 2,
    JFG_FATBOB_EVT_PREP_BAT_RETREAT = 3,
    JFG_FATBOB_EVT_RELEASE_BATS     = 4,
    JFG_FATBOB_EVT_END_BAT_PHASE    = 5,
    JFG_FATBOB_EVT_ARMOR_BREAK      = 6,
    JFG_FATBOB_EVT_MODE_BEAM_1      = 7,
    JFG_FATBOB_EVT_MODE_BEAM_2      = 8,
    JFG_FATBOB_EVT_NOOP             = 9,
    JFG_FATBOB_EVT_SHOCKWAVE_BURST  = 10
} JfgFatBobPhaseEvent;

#define JFG_FATBOB_OBJ_CRATE            0x5B
#define JFG_FATBOB_OBJ_SHOCKWAVE_BEAM   0xDB
#define JFG_FATBOB_OBJ_BURST            0x2CA
#define JFG_FATBOB_OBJ_FIREBALL         0x2D4
#define JFG_FATBOB_CRATE_HITSMIN        0x2CC

#define JFG_FATBOB_SQUAD_SKIP_ID        0x144U
#define JFG_FATBOB_BEAM_COUNT           8
#define JFG_FATBOB_TRAIL_LEN            0x29
#define JFG_FATBOB_PART_DAMAGE_LIMIT    0x701

#define JFG_FATBOB_PART_CORE            15
#define JFG_FATBOB_PART_LOWER_RIGHT     18
#define JFG_FATBOB_PART_LOWER_LEFT      20
#define JFG_FATBOB_PART_UPPER_LEFT      21
#define JFG_FATBOB_PART_UPPER_RIGHT     22

#define JFG_FATBOB_PART_FLAG_HIDDEN     0x20U
#define JFG_FATBOB_PART_FLAG_BROKEN     0x40U

#define JFG_FATBOB_FLAG_PART_18         0x10U
#define JFG_FATBOB_FLAG_PART_20         0x08U
#define JFG_FATBOB_FLAG_PART_21         0x02U
#define JFG_FATBOB_FLAG_PART_22         0x04U

#define JFG_FATBOB_RUNTIME_BIT_18       0x01
#define JFG_FATBOB_RUNTIME_BIT_20       0x02
#define JFG_FATBOB_RUNTIME_BIT_21       0x04
#define JFG_FATBOB_RUNTIME_BIT_22       0x08
#define JFG_FATBOB_RUNTIME_ATTACK_MASK  0x30

#define JFG_FATBOB_SFX_FIREBALL         0x95U
#define JFG_FATBOB_SFX_BURST            0x1CC
#define JFG_BAT_SFX_CHIRP               0x1E3U
#define JFG_BAT_SFX_PRIORITY            4U

#define JFG_BAT_MAX_FLIGHT_TICKS        0xB5U
#define JFG_BAT_KILL_HEALTH             (-0x400)
#define JFG_BAT_MODE_ACTIVE             1U
#define JFG_BAT_MODE_RETREAT            3U
#define JFG_BAT_MODE_IDLE               7U
#define JFG_BAT_MODE_DESPAWN            0xAU

/* Object transform header matching offsets 0x00..0x17 of JfgObject. */
typedef struct JfgFatBobTransform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgFatBobTransform;

STATIC_ASSERT(sizeof(JfgFatBobTransform) == 0x18, "JfgFatBobTransform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgFatBobTransform, flags_06) == 0x06, "JfgFatBobTransform.flags_06 mismatch");
STATIC_ASSERT(offsetof(JfgFatBobTransform, pos) == 0x0C, "JfgFatBobTransform.pos mismatch");

/* 52-byte articulated model part record in boss model_inst->parts. */
typedef struct JfgFatBobModelPart {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x14];       /* 0x18..0x2B */
    s16 damage;                 /* 0x2C..0x2D */
    u8 reserved_2E;             /* 0x2E */
    s8 flash_timer;             /* 0x2F */
    u8 part_flags;              /* 0x30 */
    u8 reserved_31[0x03];       /* 0x31..0x33 */
} JfgFatBobModelPart;

STATIC_ASSERT(sizeof(JfgFatBobModelPart) == 0x34, "JfgFatBobModelPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgFatBobModelPart, pos) == 0x0C, "JfgFatBobModelPart.pos mismatch");
STATIC_ASSERT(offsetof(JfgFatBobModelPart, damage) == 0x2C, "JfgFatBobModelPart.damage mismatch");
STATIC_ASSERT(offsetof(JfgFatBobModelPart, flash_timer) == 0x2F, "JfgFatBobModelPart.flash_timer mismatch");
STATIC_ASSERT(offsetof(JfgFatBobModelPart, part_flags) == 0x30, "JfgFatBobModelPart.part_flags mismatch");

/* Shared hitbox / model-instance block at obj->hitbox_data (+0x4C). */
typedef struct JfgFatBobHitboxData {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    Vec3f pos_0C;               /* 0x0C..0x17 */
    Vec3f pos_18;               /* 0x18..0x23 */
    u8 reserved_24[0x0E];       /* 0x24..0x31 */
    s16 part_count;             /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgFatBobModelPart *parts;  /* 0x40 */
} JfgFatBobHitboxData;

STATIC_ASSERT(offsetof(JfgFatBobHitboxData, health) == 0x06, "JfgFatBobHitboxData.health mismatch");
STATIC_ASSERT(offsetof(JfgFatBobHitboxData, pos_0C) == 0x0C, "JfgFatBobHitboxData.pos_0C mismatch");
STATIC_ASSERT(offsetof(JfgFatBobHitboxData, pos_18) == 0x18, "JfgFatBobHitboxData.pos_18 mismatch");
STATIC_ASSERT(offsetof(JfgFatBobHitboxData, part_count) == 0x32, "JfgFatBobHitboxData.part_count mismatch");
STATIC_ASSERT(offsetof(JfgFatBobHitboxData, parts) == 0x40, "JfgFatBobHitboxData.parts mismatch");

/* Sprite descriptor entry & object definition header for FatBob CPU texture lookup. */
typedef struct JfgFatBobSpriteEntry {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    OpaquePtr *textures;        /* 0x10 */
} JfgFatBobSpriteEntry;

STATIC_ASSERT(offsetof(JfgFatBobSpriteEntry, textures) == 0x10, "JfgFatBobSpriteEntry.textures mismatch");

typedef struct JfgFatBobObjDef {
    u8 reserved_00[0xAC];       /* 0x00..0xAB */
    JfgFatBobSpriteEntry **sprites; /* 0xAC */
} JfgFatBobObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobObjDef, sprites) == 0xAC, "JfgFatBobObjDef.sprites mismatch");
#endif

/* Crate object record found in objGetObjList with obj_type == 0x5B. */
typedef struct JfgFatBobCrateObj {
    u8 reserved_00[0x3A];       /* 0x00..0x39 */
    s8 destroyed_3A;            /* 0x3A */
    u8 reserved_3B[0x0D];       /* 0x3B..0x47 */
    s16 obj_type;               /* 0x48 */
} JfgFatBobCrateObj;

STATIC_ASSERT(offsetof(JfgFatBobCrateObj, destroyed_3A) == 0x3A, "JfgFatBobCrateObj.destroyed_3A mismatch");
STATIC_ASSERT(offsetof(JfgFatBobCrateObj, obj_type) == 0x48, "JfgFatBobCrateObj.obj_type mismatch");

/* Shockwave beam sub-object and state blocks. */
typedef struct JfgFatBobBeamSubState {
    u8 reserved_00[0xA78];      /* 0x00..0xA77 */
    s16 length_a;               /* 0xA78 */
    s16 length_b;               /* 0xA7A */
} JfgFatBobBeamSubState;

STATIC_ASSERT(offsetof(JfgFatBobBeamSubState, length_a) == 0xA78, "JfgFatBobBeamSubState.length_a mismatch");
STATIC_ASSERT(offsetof(JfgFatBobBeamSubState, length_b) == 0xA7A, "JfgFatBobBeamSubState.length_b mismatch");

typedef struct JfgFatBobBeamSubObj {
    JfgFatBobTransform xfm;     /* 0x00..0x17 */
    u8 reserved_18[0x16];       /* 0x18..0x2D */
    s16 room_id;                /* 0x2E */
    u8 reserved_30[0x38];       /* 0x30..0x67 */
    JfgFatBobBeamSubState *state; /* 0x68 */
} JfgFatBobBeamSubObj;

STATIC_ASSERT(offsetof(JfgFatBobBeamSubObj, room_id) == 0x2E, "JfgFatBobBeamSubObj.room_id mismatch");
STATIC_ASSERT(offsetof(JfgFatBobBeamSubObj, state) == 0x68, "JfgFatBobBeamSubObj.state mismatch");

typedef struct JfgFatBobBeamState {
    JfgFatBobBeamSubObj *subobj; /* 0x00 */
} JfgFatBobBeamState;

typedef struct JfgFatBobBeamObj {
    JfgFatBobTransform xfm;     /* 0x00..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgFatBobBeamState *state;  /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x20];       /* 0x6C..0x8B */
#else
    u8 reserved_6C[0x1C];
#endif
    s32 fade_alpha;             /* 0x8C */
} JfgFatBobBeamObj;

STATIC_ASSERT(offsetof(JfgFatBobBeamObj, state) == 0x68, "JfgFatBobBeamObj.state mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobBeamObj, fade_alpha) == 0x8C, "JfgFatBobBeamObj.fade_alpha mismatch");
#endif

/* Spawned burst/fireball object returned by objSetupObject. */
typedef struct JfgFatBobSpawnedObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    OpaquePtr parent_def;       /* 0x3C */
} JfgFatBobSpawnedObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobSpawnedObj, parent_def) == 0x3C, "JfgFatBobSpawnedObj.parent_def mismatch");
#endif

/* Global FatBob encounter state block at gMod143_fatbobdrawshockwave_bss_4 (56 bytes). */
typedef struct JfgFatBobState {
    u8 shockwave_active;        /* 0x00 */
    u8 phase_flags;             /* 0x01 */
    u8 attack_mode;             /* 0x02 */
    u8 anim_flash_timer;        /* 0x03 */
    u8 reserved_04[0x04];       /* 0x04..0x07 */
    JfgFatBobBeamObj *shockwave_beams[JFG_FATBOB_BEAM_COUNT]; /* 0x08..0x27 */
    s8 beam_start_nodes[JFG_FATBOB_BEAM_COUNT];               /* 0x28..0x2F */
    s8 beam_end_nodes[JFG_FATBOB_BEAM_COUNT];                 /* 0x30..0x37 */
} JfgFatBobState;

STATIC_ASSERT(offsetof(JfgFatBobState, shockwave_beams) == 0x08, "JfgFatBobState.shockwave_beams mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgFatBobState) == 0x38, "JfgFatBobState must be 56 bytes");
STATIC_ASSERT(offsetof(JfgFatBobState, beam_start_nodes) == 0x28, "JfgFatBobState.beam_start_nodes mismatch");
STATIC_ASSERT(offsetof(JfgFatBobState, beam_end_nodes) == 0x30, "JfgFatBobState.beam_end_nodes mismatch");
#endif

/* Player object returned by squadsGetClosestPlayer. */
typedef struct JfgFatBobPlayerObj {
    JfgFatBobTransform xfm;     /* 0x00..0x17 */
    u8 reserved_18[0x16];       /* 0x18..0x2D */
    s16 room_id;                /* 0x2E */
    u8 reserved_30[0x1C];       /* 0x30..0x4B */
    JfgFatBobHitboxData *hitbox_data; /* 0x4C */
} JfgFatBobPlayerObj;

STATIC_ASSERT(offsetof(JfgFatBobPlayerObj, room_id) == 0x2E, "JfgFatBobPlayerObj.room_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobPlayerObj, hitbox_data) == 0x4C, "JfgFatBobPlayerObj.hitbox_data mismatch");
#endif

/* Parent squadron state referenced via boss_state->parent_obj->state. */
typedef struct JfgFatBobParentState {
    u8 reserved_00[0x2A];       /* 0x00..0x29 */
    s16 health_2A;              /* 0x2A */
    u8 reserved_2C[0x04];       /* 0x2C..0x2F */
    u8 mode_30;                 /* 0x30 */
} JfgFatBobParentState;

STATIC_ASSERT(offsetof(JfgFatBobParentState, health_2A) == 0x2A, "JfgFatBobParentState.health_2A mismatch");
STATIC_ASSERT(offsetof(JfgFatBobParentState, mode_30) == 0x30, "JfgFatBobParentState.mode_30 mismatch");

typedef struct JfgFatBobParentObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgFatBobParentState *state; /* 0x68 */
} JfgFatBobParentObj;

STATIC_ASSERT(offsetof(JfgFatBobParentObj, state) == 0x68, "JfgFatBobParentObj.state mismatch");

/* Boss squaddie private state block at boss->state (+0x68). */
typedef struct JfgFatBobObjState {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s16 target_yaw;             /* 0x10 */
    u8 reserved_12[0x08];       /* 0x12..0x19 */
    u8 action_1A;               /* 0x1A */
    u8 reserved_1B[0x09];       /* 0x1B..0x23 */
    JfgFatBobParentObj *parent_obj; /* 0x24 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_28[0x22];       /* 0x28..0x49 */
#else
    u8 reserved_28[0x1E];
#endif
    u8 busy_4A;                 /* 0x4A */
    s8 obj_flag_4B;                /* 0x4B */
    u8 reserved_4C[0x0E];       /* 0x4C..0x59 */
    u16 parts_broken_flags;     /* 0x5A */
    u8 reserved_5C[0x08];       /* 0x5C..0x63 */
    JfgFatBobPlayerObj *target_obj; /* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_68[0x38];       /* 0x68..0x9F */
#else
    u8 reserved_68[0x34];
#endif
    u16 hit_flags_A0;           /* 0xA0 */
    u8 reserved_A2[0x02];       /* 0xA2..0xA3 */
    u16 phase_part_flags_A4;    /* 0xA4 */
    u8 reserved_A6[0x02];       /* 0xA6..0xA7 */
    JfgFatBobState *fatbob_state; /* 0xA8 */
} JfgFatBobObjState;

STATIC_ASSERT(offsetof(JfgFatBobObjState, target_yaw) == 0x10, "JfgFatBobObjState.target_yaw mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, action_1A) == 0x1A, "JfgFatBobObjState.action_1A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobObjState, parent_obj) == 0x24, "JfgFatBobObjState.parent_obj mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, busy_4A) == 0x4A, "JfgFatBobObjState.busy_4A mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, parts_broken_flags) == 0x5A, "JfgFatBobObjState.parts_broken_flags mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, target_obj) == 0x64, "JfgFatBobObjState.target_obj mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, hit_flags_A0) == 0xA0, "JfgFatBobObjState.hit_flags_A0 mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, phase_part_flags_A4) == 0xA4, "JfgFatBobObjState.phase_part_flags_A4 mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObjState, fatbob_state) == 0xA8, "JfgFatBobObjState.fatbob_state mismatch");
#endif

/* Main FatBob boss object layout. */
typedef struct JfgFatBobObj {
    JfgFatBobTransform xfm;     /* 0x00..0x17 */
    u8 reserved_18[0x28];       /* 0x18..0x3F */
    JfgFatBobObjDef *def;       /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x08];       /* 0x44..0x4B */
#else
    u8 reserved_44[0x04];
#endif
    JfgFatBobHitboxData *hitbox_data; /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_50[0x14];
#endif
    JfgFatBobObjState *state;   /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
#else
    u8 reserved_6C[0x14];
#endif
    s32 runtime_flags;          /* 0x84 */
} JfgFatBobObj;

STATIC_ASSERT(offsetof(JfgFatBobObj, def) == 0x40, "JfgFatBobObj.def mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobObj, hitbox_data) == 0x4C, "JfgFatBobObj.hitbox_data mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObj, state) == 0x68, "JfgFatBobObj.state mismatch");
STATIC_ASSERT(offsetof(JfgFatBobObj, runtime_flags) == 0x84, "JfgFatBobObj.runtime_flags mismatch");
#endif

/* Galaxian bat individual state and world object structures. */
typedef struct JfgGalaxianBatObj JfgGalaxianBatObj;

typedef struct JfgGalaxianBatState {
    u8 flags_00;                /* 0x00 */
    u8 phase_01;                /* 0x01 */
    u8 reserved_02[0x16];       /* 0x02..0x17 */
    u8 dead_18;                 /* 0x18 */
    u8 reserved_19;             /* 0x19 */
    u8 flags_1A;                /* 0x1A */
    u8 reserved_1B[0x0D];       /* 0x1B..0x27 */
    JfgGalaxianBatObj *next_in_squad; /* 0x28 */
    u16 squad_id_2C;            /* 0x2C */
    u8 reserved_2E[0x02];       /* 0x2E..0x2F */
    u8 mode_30;                 /* 0x30 */
    u8 reserved_31[0x07];       /* 0x31..0x37 */
    Vec3f target_pos;           /* 0x38..0x43 */
    u8 reserved_44[0x1F];       /* 0x44..0x62 */
    u8 saved_submode_63;        /* 0x63 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    JfgFatBobObj *target_obj;   /* 0x64 */
    u8 reserved_68[0x29];       /* 0x68..0x90 */
#else
    JfgFatBobObj *target_obj;
    u8 reserved_68[0x25];
#endif
    s8 counter_91;              /* 0x91 */
    u8 reserved_92[0x14];       /* 0x92..0xA5 */
    s16 health_A6;              /* 0xA6 */
    u16 timer_A8;               /* 0xA8 */
    u16 expired_AA;             /* 0xAA */
} JfgGalaxianBatState;

STATIC_ASSERT(offsetof(JfgGalaxianBatState, flags_1A) == 0x1A, "JfgGalaxianBatState.flags_1A mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, next_in_squad) == 0x28, "JfgGalaxianBatState.next_in_squad mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGalaxianBatState, squad_id_2C) == 0x2C, "JfgGalaxianBatState.squad_id_2C mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, mode_30) == 0x30, "JfgGalaxianBatState.mode_30 mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, target_pos) == 0x38, "JfgGalaxianBatState.target_pos mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, saved_submode_63) == 0x63, "JfgGalaxianBatState.saved_submode_63 mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, target_obj) == 0x64, "JfgGalaxianBatState.target_obj mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, counter_91) == 0x91, "JfgGalaxianBatState.counter_91 mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, health_A6) == 0xA6, "JfgGalaxianBatState.health_A6 mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, timer_A8) == 0xA8, "JfgGalaxianBatState.timer_A8 mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatState, expired_AA) == 0xAA, "JfgGalaxianBatState.expired_AA mismatch");
#endif

struct JfgGalaxianBatObj {
    JfgFatBobTransform xfm;     /* 0x00..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    JfgFatBobHitboxData *hitbox_data; /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_50[0x14];
#endif
    JfgGalaxianBatState *state; /* 0x68 */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGalaxianBatObj, hitbox_data) == 0x4C, "JfgGalaxianBatObj.hitbox_data mismatch");
STATIC_ASSERT(offsetof(JfgGalaxianBatObj, state) == 0x68, "JfgGalaxianBatObj.state mismatch");
#endif

/* Galaxian bat squadron descriptor passed to GalaxianBatsSoundsHandler. */
typedef struct JfgGalaxianBatSquadObj {
    u8 member_count;            /* 0x00 */
    u8 reserved_01[0x57];       /* 0x01..0x57 */
    JfgGalaxianBatObj *head_obj; /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x28];       /* 0x5C..0x83 */
#else
    u8 reserved_5C[0x24];
#endif
    s32 sound_handle;           /* 0x84 */
} JfgGalaxianBatSquadObj;

STATIC_ASSERT(offsetof(JfgGalaxianBatSquadObj, head_obj) == 0x58, "JfgGalaxianBatSquadObj.head_obj mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGalaxianBatSquadObj, sound_handle) == 0x84, "JfgGalaxianBatSquadObj.sound_handle mismatch");
#endif

/* Player position history ring sample in gMod143_fatbobdrawshockwave_bss_1 (16 bytes). */
typedef struct JfgFatBobTrailSample {
    Vec3f pos;                  /* 0x00..0x0B */
    s8 dt;                      /* 0x0C */
    u8 reserved_0D[0x03];       /* 0x0D..0x0F */
} JfgFatBobTrailSample;

STATIC_ASSERT(sizeof(JfgFatBobTrailSample) == 0x10, "JfgFatBobTrailSample must be 16 bytes");

/* Setup descriptors passed on the stack to objSetupObject. */
typedef struct JfgFatBobFireballSetup {
    s16 type_id;                /* 0x00 */
    u8 size_flags;              /* 0x02 */
    s8 param_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 param_0A;                /* 0x0A */
    s8 param_0B;                /* 0x0B */
    s16 vel_x;                  /* 0x0C */
    s16 vel_y;                  /* 0x0E */
    s16 vel_z;                  /* 0x10 */
    u8 reserved_12[0x02];       /* 0x12..0x13 */
    OpaquePtr owner;            /* 0x14 */
} JfgFatBobFireballSetup;

STATIC_ASSERT(offsetof(JfgFatBobFireballSetup, vel_x) == 0x0C, "JfgFatBobFireballSetup.vel_x mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobFireballSetup, owner) == 0x14, "JfgFatBobFireballSetup.owner mismatch");
#endif

typedef struct JfgFatBobBurstSetup {
    s16 type_id;                /* 0x00 */
    u8 size_flags;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgFatBobBurstSetup;

STATIC_ASSERT(sizeof(JfgFatBobBurstSetup) == 0x0A, "JfgFatBobBurstSetup must be 10 bytes");

typedef struct JfgFatBobBeamSetup {
    s16 type_id;                /* 0x00 */
    u8 size_flags;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    s8 param_10;                /* 0x10 */
    s8 param_11;                /* 0x11 */
    u8 reserved_12[0x02];       /* 0x12..0x13 */
    OpaquePtr owner;            /* 0x14 */
} JfgFatBobBeamSetup;

STATIC_ASSERT(offsetof(JfgFatBobBeamSetup, param_10) == 0x10, "JfgFatBobBeamSetup.param_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFatBobBeamSetup, owner) == 0x14, "JfgFatBobBeamSetup.owner mismatch");
#endif

/* Zero-cast ABI helpers for mod_objects_19_helpers.c and mod_objects_19_ops.c. */
static inline JfgFatBobPlayerObj *jfgFatBobClosestPlayer(void) {
    /* TODO: game_api.h types squadsGetClosestPlayer return as s32 instead of OpaquePtr. */
    return (JfgFatBobPlayerObj *)(uintptr_t)(u32)squadsGetClosestPlayer();
}

static inline void jfgFatBobEnsureNotTargetted(JfgFatBobObj *boss) {
    /* TODO: game_api.h types objEnsureNotTargetted arg 0 as s32 instead of OpaquePtr. */
    objEnsureNotTargetted((s32)(intptr_t)boss);
}

static inline void jfgFatBobPlaySndXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &x, sizeof(x_bits));
    memcpy(&z_bits, &z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, y, z_bits, flags, handle_out);
}

static inline JfgFatBobState *jfgFatBobGlobalState(void) {
    void *raw = &gMod143_fatbobdrawshockwave_bss_4;
    return raw;
}

static inline JfgFatBobTrailSample *jfgFatBobTrailArray(void) {
    void *raw = &gMod143_fatbobdrawshockwave_bss_1;
    return raw;
}

static inline JfgGalaxianBatState *jfgFatBobBatStateFromOpaque(OpaquePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline JfgGalaxianBatObj *jfgFatBobBatObjFromOpaque(OpaquePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline JfgGalaxianBatObj *jfgFatBobBatObjFromBytePtr(BytePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline JfgFatBobCrateObj *jfgFatBobCrateFromBytePtr(BytePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline OpaquePtr jfgFatBobCrateToOpaque(JfgFatBobCrateObj *crate) {
    void *ptr = crate;
    return ptr;
}

static inline JfgFatBobCrateObj *jfgFatBobCrateFromOpaque(OpaquePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline JfgFatBobSpawnedObj *jfgFatBobSetupSpawnedObj(void *setup) {
    s16 *setup_s16 = setup;
    void *obj_raw = objSetupObject(setup_s16, 1);
    return obj_raw;
}

static inline JfgFatBobBeamObj *jfgFatBobSetupBeamObj(JfgFatBobBeamSetup *setup) {
    void *setup_raw = setup;
    s16 *setup_s16 = setup_raw;
    void *beam_raw = objSetupObject(setup_s16, 1);
    return beam_raw;
}

static inline u8 jfgFatBobGetNodeCount(u8 attack_mode) {
    /*
     * TODO: gMod143_fatbobdrawshockwave_data_1 (0x81108A38) spans through 0x81108DEB;
     * 0x81108DE8 (+0x3B0) holds the u8 pair count per shockwave attack_mode.
     */
    const void *raw = &gMod143_fatbobdrawshockwave_data_1;
    const u8 *bytes = raw;
    return bytes[0x3B0U + attack_mode];
}

static inline const s8 *jfgFatBobGetNodePairs(u8 attack_mode) {
    /*
     * TODO: gMod143_fatbobdrawshockwave_data_1 (0x81108A38) + 0x3A4 (0x81108DDC)
     * holds the per-mode pointer table of (start_node, end_node) s8 pairs.
     */
    const void *raw = &gMod143_fatbobdrawshockwave_data_1;
    const u8 *bytes = raw;
    const void *table_raw = &bytes[0x3A4U];
    const s8 * const *table = table_raw;
    return table[attack_mode];
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B16_H */
