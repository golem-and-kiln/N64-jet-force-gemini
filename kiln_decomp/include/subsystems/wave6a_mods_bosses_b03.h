#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B03_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/bosses/mod_bosses_3.c, mod_bosses_3_ext.c, and
 * mod_bosses_3_extra.c (batch wave6a_mods_bosses_b03).
 */

/* Mantis boss constants. */
#define JFG_MANTIS_PART_SLOT_COUNT      6
#define JFG_MANTIS_PART_NONE            (-1)
#define JFG_MANTIS_EXPLOSION_NONE       (-1)
#define JFG_MANTIS_SFX_NONE             (-1)
#define JFG_MANTIS_HIT_HEALTH           0x0F00
#define JFG_MANTIS_HIT_SHAPE            1
#define JFG_MANTIS_HIT_GROUP            1
#define JFG_MANTIS_HIT_MASS             (-1.0f)
#define JFG_MANTIS_HIT_IMPULSE          1.0f
#define JFG_MANTIS_HIT_FLAGS            1U
#define JFG_MANTIS_PHYSICS_FLAG_INIT    0xFFU
#define JFG_MANTIS_LIGHTING_MODULE_ID   0x27

#define JFG_MANTIS_BLOOD_ANGLE_MIN      (-0x8000)
#define JFG_MANTIS_BLOOD_ANGLE_MAX      0x7FFF
#define JFG_MANTIS_BLOOD_PITCH_MAX      0x3000
#define JFG_MANTIS_BLOOD_SPEED_MIN      0x1C2
#define JFG_MANTIS_BLOOD_SPEED_MAX      0x258

#define JFG_MANTIS_SPARK_TEX_ID         0x14
#define JFG_MANTIS_SPARK_LIFE           0x0AU
#define JFG_MANTIS_SPARK_ALPHA          0xFFU
#define JFG_MANTIS_SPARK_SPEED_MIN      0x46
#define JFG_MANTIS_SPARK_SPEED_MAX      0x5A
#define JFG_MANTIS_SPARK_SCALE_MIN      0x19
#define JFG_MANTIS_SPARK_SCALE_MAX      0x32

#define JFG_MANTIS_DEBRIS_PARAM_0E      0x3CU
#define JFG_MANTIS_DEBRIS_PARAM_0F      1U
#define JFG_MANTIS_DEBRIS_SPEED_MIN     0x2EE
#define JFG_MANTIS_DEBRIS_SPEED_MAX     0x384

/* Mantis rock projectile constants. */
#define JFG_MANTIS_ROCK_HIT_SHAPE       1
#define JFG_MANTIS_ROCK_HIT_GROUP       4
#define JFG_MANTIS_ROCK_HIT_SCALE_XZ    10.0f
#define JFG_MANTIS_ROCK_HIT_SCALE_Y     10.0f
#define JFG_MANTIS_ROCK_HIT_MASS        100.0f
#define JFG_MANTIS_ROCK_HIT_IMPULSE     1.0f
#define JFG_MANTIS_ROCK_HIT_FLAGS       0x11U
#define JFG_MANTIS_ROCK_EXPLOSION_ID    3
#define JFG_MANTIS_ROCK_SFX_EXPLODE     0x96U
#define JFG_MANTIS_ROCK_SFX_SHATTER     0x195U
#define JFG_MANTIS_ROCK_FRAG_TYPE       0x138
#define JFG_MANTIS_ROCK_FRAG_LIFE       0x3C
#define JFG_MANTIS_ROCK_FRAG_SCALE      0.25f
#define JFG_MANTIS_ROCK_FRAG_PARAM      0x64
#define JFG_MANTIS_ROCK_FRAG_SPEED_MIN  0x32
#define JFG_MANTIS_ROCK_FRAG_SPEED_MAX  0x4B
#define JFG_MANTIS_ROCK_FRAG_YAW_RANGE  0x800
#define JFG_MANTIS_ROCK_FRAG_PITCH_MIN  0x2800
#define JFG_MANTIS_ROCK_FRAG_PITCH_MAX  0x3800
#define JFG_MANTIS_ROCK_POLY_EXCLUDE    ((s32)0xCE002000U)

/* Mizar lighting and effects constants. */
#define JFG_MIZAR_LIGHT_MAX_SLOTS       4
#define JFG_MIZAR_LIGHT_FLAG_ACTIVE     0x01U
#define JFG_MIZAR_LIGHT_FLAG_AMBIENT    0x20U
#define JFG_MIZAR_LIGHT_TYPE_DIR        0
#define JFG_MIZAR_LIGHT_TYPE_CYLINDER   2
#define JFG_MIZAR_LIGHT_TYPE_SPOT       3
#define JFG_MIZAR_LIGHT_DIST_INIT       1024000000.0f
#define JFG_MIZAR_BBOX_CORNER_COUNT     8

#define JFG_MIZAR_KSEG0_WRAP_BASE       0x80000000U
#define JFG_MIZAR_DL_OP_DL              0x06000000U
#define JFG_MIZAR_DL_OP_MODELDL         0xBF000000U
#define JFG_MIZAR_DL_OP_SETPRIMCOLOR    0xFA000000U
#define JFG_MIZAR_DL_SEG_MASK           0x00FFFFFFU
#define JFG_MIZAR_PRIM_RGB_MASK         0xFFFFFF00U
#define JFG_MIZAR_PRIM_WHITE            0xFFFFFFFFU
#define JFG_MIZAR_FLARE_SPRITE_FLAGS    0x0C
#define JFG_MIZAR_FLARE_SIZE_SCALE      0.0625f
#define JFG_MANTIS_ANIM_TABLE_COUNT     24

/* 8-byte Mantis animation lookup entry (ROM table at 0x810B8308..0x810B83C7). */
typedef struct JfgMantisAnimEntry {
    s32 anim_id;
    f32 anim_speed;
} JfgMantisAnimEntry;

STATIC_ASSERT(sizeof(JfgMantisAnimEntry) == 8, "JfgMantisAnimEntry must be 8 bytes");

/* 24-byte Mantis death/phase event script entry (state->cur_event). */
typedef struct JfgMantisEventStep {
    s32 wait_ticks;             /* 0x00 (0 terminates list) */
    u8 joint_idx;               /* 0x04 */
    s8 part_slot;               /* 0x05 (-1 = none) */
    u8 part_alpha;              /* 0x06 */
    u8 blood_count;             /* 0x07 */
    u8 spark_count;             /* 0x08 */
    u8 debris_count;            /* 0x09 */
    s16 explosion_type;         /* 0x0A (-1 = none) */
    s32 spark_color_a;          /* 0x0C */
    s32 spark_color_b;          /* 0x10 */
    s16 debris_type;            /* 0x14 */
    s16 sfx_id;                 /* 0x16 (-1 = none) */
} JfgMantisEventStep;

STATIC_ASSERT(offsetof(JfgMantisEventStep, joint_idx) == 0x04, "JfgMantisEventStep.joint_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisEventStep, blood_count) == 0x07, "JfgMantisEventStep.blood_count offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisEventStep, explosion_type) == 0x0A, "JfgMantisEventStep.explosion_type offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisEventStep, spark_color_a) == 0x0C, "JfgMantisEventStep.spark_color_a offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisEventStep, debris_type) == 0x14, "JfgMantisEventStep.debris_type offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisEventStep, sfx_id) == 0x16, "JfgMantisEventStep.sfx_id offset mismatch");
STATIC_ASSERT(sizeof(JfgMantisEventStep) == 0x18, "JfgMantisEventStep must be 24 bytes");

/* Spark descriptor passed to sparkAdd() (36 bytes). */
typedef struct JfgMantisSparkDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 tex_id;                 /* 0x18 */
    u8 life;                    /* 0x1A */
    u8 alpha;                   /* 0x1B */
    s32 color_a;                /* 0x1C */
    s32 color_b;                /* 0x20 */
} JfgMantisSparkDesc;

STATIC_ASSERT(offsetof(JfgMantisSparkDesc, pos) == 0x08, "JfgMantisSparkDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisSparkDesc, scale) == 0x14, "JfgMantisSparkDesc.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisSparkDesc, tex_id) == 0x18, "JfgMantisSparkDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisSparkDesc, color_a) == 0x1C, "JfgMantisSparkDesc.color_a offset mismatch");
STATIC_ASSERT(sizeof(JfgMantisSparkDesc) == 0x24, "JfgMantisSparkDesc must be 36 bytes");

/* Debris setup descriptor passed to objSetupObject() in mantismissilefree_step_5. */
typedef struct JfgMantisDebrisSetup {
    s16 type_id;                /* 0x00 */
    u16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 yaw;                    /* 0x0A */
    s16 pitch;                  /* 0x0C */
    u8 param_0E;                /* 0x0E */
    u8 param_0F;                /* 0x0F */
    f32 speed;                  /* 0x10 */
    f32 gravity;                /* 0x14 */
} JfgMantisDebrisSetup;

STATIC_ASSERT(offsetof(JfgMantisDebrisSetup, pos_x) == 0x04, "JfgMantisDebrisSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisDebrisSetup, param_0E) == 0x0E, "JfgMantisDebrisSetup.param_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisDebrisSetup, speed) == 0x10, "JfgMantisDebrisSetup.speed offset mismatch");
STATIC_ASSERT(sizeof(JfgMantisDebrisSetup) == 0x18, "JfgMantisDebrisSetup must be 24 bytes");

/* Rock fragment setup descriptor passed to objSetupObject() in mantisrockControl. */
typedef struct JfgMantisRockFragSetup {
    s16 type_id;                /* 0x00 */
    u16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 yaw;                    /* 0x0A */
    s16 pitch;                  /* 0x0C */
    s16 life_ticks;             /* 0x0E */
    f32 speed_a;                /* 0x10 */
    f32 speed_b;                /* 0x14 */
    f32 scale;                  /* 0x18 */
    s8 param_1C;                /* 0x1C */
    u8 reserved_1D[3];          /* 0x1D..0x1F */
    s32 owner_arg;              /* 0x20 */
} JfgMantisRockFragSetup;

STATIC_ASSERT(offsetof(JfgMantisRockFragSetup, life_ticks) == 0x0E, "JfgMantisRockFragSetup.life_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockFragSetup, speed_a) == 0x10, "JfgMantisRockFragSetup.speed_a offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockFragSetup, scale) == 0x18, "JfgMantisRockFragSetup.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockFragSetup, param_1C) == 0x1C, "JfgMantisRockFragSetup.param_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockFragSetup, owner_arg) == 0x20, "JfgMantisRockFragSetup.owner_arg offset mismatch");

/* Mantis object setup descriptor passed to mantisInit. */
typedef struct JfgMantisSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s8 mantis_id;               /* 0x0A */
    s8 rot_x_hi;                /* 0x0B */
} JfgMantisSetup;

STATIC_ASSERT(offsetof(JfgMantisSetup, mantis_id) == 0x0A, "JfgMantisSetup.mantis_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisSetup, rot_x_hi) == 0x0B, "JfgMantisSetup.rot_x_hi offset mismatch");

/* Mantis runtime state attached at obj->state (+0x68). */
typedef struct Wave6aModsBossesJfgMantisStateV2 {
    s8 mantis_id;               /* 0x00 */
    s8 phase;                   /* 0x01 */
    s8 prev_phase;              /* 0x02 */
    s8 sub_state;               /* 0x03 */
    u8 reserved_04[0x05];       /* 0x04..0x08 */
    s8 flags_09;                /* 0x09 */
    s8 flags_0A;                /* 0x0A */
    s8 flags_0B;                /* 0x0B */
    s8 flags_0C;                /* 0x0C */
    s8 flags_0D;                /* 0x0D */
    s8 flags_0E;                /* 0x0E */
    s8 timer_0F;                /* 0x0F */
    u8 reserved_10[0x24];       /* 0x10..0x33 */
    JfgMantisEventStep *cur_event; /* 0x34 */
    s32 event_timer;            /* 0x38 */
    u8 part_states[JFG_MANTIS_PART_SLOT_COUNT]; /* 0x3C..0x41 */
} Wave6aModsBossesJfgMantisStateV2;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisStateV2, timer_0F) == 0x0F, "JfgMantisState.timer_0F offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisStateV2, cur_event) == 0x34, "JfgMantisState.cur_event offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisStateV2, event_timer) == 0x38, "JfgMantisState.event_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMantisStateV2, part_states) == 0x3C, "JfgMantisState.part_states offset mismatch");
#endif

/* Mantis rock setup descriptor passed to mantisrockInit. */
typedef struct JfgMantisRockSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 size_param;              /* 0x0A */
    u8 life_param;              /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    f32 scale;                  /* 0x10 */
    f32 speed;                  /* 0x14 */
    s32 param_18;               /* 0x18 */
} JfgMantisRockSetup;

STATIC_ASSERT(offsetof(JfgMantisRockSetup, size_param) == 0x0A, "JfgMantisRockSetup.size_param offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockSetup, rot_x) == 0x0C, "JfgMantisRockSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockSetup, scale) == 0x10, "JfgMantisRockSetup.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockSetup, param_18) == 0x18, "JfgMantisRockSetup.param_18 offset mismatch");

/* Mantis rock runtime state attached at obj->state (+0x68). */
typedef struct JfgMantisRockState {
    s32 param_00;               /* 0x00 */
    s16 lifetime;               /* 0x04 */
    u8 size_param;              /* 0x06 */
    u8 hit_wall;                /* 0x07 */
} JfgMantisRockState;

STATIC_ASSERT(offsetof(JfgMantisRockState, lifetime) == 0x04, "JfgMantisRockState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockState, size_param) == 0x06, "JfgMantisRockState.size_param offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisRockState, hit_wall) == 0x07, "JfgMantisRockState.hit_wall offset mismatch");

/* Mizar setup descriptor passed to mizarSetup and mizarAISetup. */
typedef struct JfgMizarSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 rot_x_u8;                /* 0x0A */
    u8 reserved_0B;             /* 0x0B */
    s16 param_0C;               /* 0x0C */
} JfgMizarSetup;

STATIC_ASSERT(offsetof(JfgMizarSetup, rot_x_u8) == 0x0A, "JfgMizarSetup.rot_x_u8 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarSetup, param_0C) == 0x0C, "JfgMizarSetup.param_0C offset mismatch");

typedef struct JfgMizarAISetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 param_0A;               /* 0x0A */
    s16 param_0C;               /* 0x0C */
} JfgMizarAISetup;

typedef struct JfgMizarAIState {
    s16 ai_param_00;               /* 0x00 */
    s16 ai_param_02;               /* 0x02 */
} JfgMizarAIState;

/* Mizar eye/horn flare runtime block (16 bytes, at gMod068_mizarinit_data_5 / _data_6). */
typedef struct JfgMizarFlare {
    Vec3f *origin;              /* 0x00 */
    Vec3f *target;              /* 0x04 */
    s16 reserved_08;            /* 0x08 */
    s16 size_q4;                /* 0x0A */
    s16 rot_z;                  /* 0x0C */
    s16 reserved_0E;            /* 0x0E */
} JfgMizarFlare;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarFlare, target) == 0x04, "JfgMizarFlare.target offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFlare, size_q4) == 0x0A, "JfgMizarFlare.size_q4 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFlare, rot_z) == 0x0C, "JfgMizarFlare.rot_z offset mismatch");
STATIC_ASSERT(sizeof(JfgMizarFlare) == 0x10, "JfgMizarFlare must be 16 bytes");
#endif

/* Mizar flare color/alpha descriptor referenced by JfgMizarState::flare_props. */
typedef struct JfgMizarFlareProps {
    u8 reserved_00[0x0B];       /* 0x00..0x0A */
    u8 alpha;                   /* 0x0B */
} JfgMizarFlareProps;

STATIC_ASSERT(offsetof(JfgMizarFlareProps, alpha) == 0x0B, "JfgMizarFlareProps.alpha offset mismatch");

/* Mizar boss runtime state attached at obj->state (+0x68). */
typedef struct JfgMizarState {
    u8 reserved_00[0x80];       /* 0x00..0x7F */
    s16 shield_alpha;           /* 0x80 */
    s8 shield_active;           /* 0x82 */
    s8 shield_alt;              /* 0x83 */
    JfgMizarFlareProps *flare_props; /* 0x84 */
    s16 eye_flare_active;       /* 0x88 */
    s16 flare_rot_speed;        /* 0x8A */
} JfgMizarState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarState, shield_alpha) == 0x80, "JfgMizarState.shield_alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarState, shield_active) == 0x82, "JfgMizarState.shield_active offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarState, shield_alt) == 0x83, "JfgMizarState.shield_alt offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarState, flare_props) == 0x84, "JfgMizarState.flare_props offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarState, eye_flare_active) == 0x88, "JfgMizarState.eye_flare_active offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarState, flare_rot_speed) == 0x8A, "JfgMizarState.flare_rot_speed offset mismatch");
#endif

/* Shared model definition slice used by Mantis, rocks, and Mizar. */
typedef struct JfgBossModelDef {
    f32 scale;                  /* 0x00 */
    u8 reserved_04[0x38];       /* 0x04..0x3B */
    s16 bbox_min_x;             /* 0x3C */
    s16 bbox_min_y;             /* 0x3E */
    s16 bbox_min_z;             /* 0x40 */
    s16 bbox_max_x;             /* 0x42 */
    s16 bbox_max_y;             /* 0x44 */
    s16 bbox_max_z;             /* 0x46 */
    u8 reserved_48[0x07];       /* 0x48..0x4E */
    s8 bone_count;              /* 0x4F */
    u8 reserved_50[0x20];       /* 0x50..0x6F */
    Vec3f *joint_positions;     /* 0x70 */
    OpaquePtr dl_74;            /* 0x74 */
} JfgBossModelDef;

STATIC_ASSERT(offsetof(JfgBossModelDef, bbox_min_x) == 0x3C, "JfgBossModelDef.bbox_min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelDef, bbox_max_z) == 0x46, "JfgBossModelDef.bbox_max_z offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelDef, bone_count) == 0x4F, "JfgBossModelDef.bone_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossModelDef, joint_positions) == 0x70, "JfgBossModelDef.joint_positions offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelDef, dl_74) == 0x74, "JfgBossModelDef.dl_74 offset mismatch");
#endif

/* Shared model instance slice referenced by obj->models[i]. */
typedef struct JfgBossModelInst {
    JfgBossModelDef *model_def; /* 0x00 */
    OpaquePtr dl_04;            /* 0x04 */
    u8 reserved_08[2];          /* 0x08..0x09 */
    s8 hidden_0A;               /* 0x0A */
    s8 buf_idx;                 /* 0x0B */
    u32 reserved_0C;            /* 0x0C */
    OpaquePtr mtx_or_vtx[2];    /* 0x10..0x17 */
} JfgBossModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossModelInst, hidden_0A) == 0x0A, "JfgBossModelInst.hidden_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelInst, buf_idx) == 0x0B, "JfgBossModelInst.buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelInst, mtx_or_vtx) == 0x10, "JfgBossModelInst.mtx_or_vtx offset mismatch");
#endif

/* Object definition slice referenced by obj->obj_def (+0x40). */
typedef struct JfgBossObjDef {
    f32 scale;                  /* 0x00 */
    u8 reserved_04[0xA8];       /* 0x04..0xAB */
    OpaquePtr *extra_asset_ptrs;/* 0xAC */
    u32 reserved_B0;            /* 0xB0 */
    s16 hit_rx;                 /* 0xB4 */
    s16 hit_ry;                 /* 0xB6 */
    s16 hit_rz;                 /* 0xB8 */
    u8 hit_shape;               /* 0xBA */
    u8 hit_group;               /* 0xBB */
    f32 hit_f1;                 /* 0xBC */
    f32 hit_f2;                 /* 0xC0 */
} JfgBossObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossObjDef, extra_asset_ptrs) == 0xAC, "JfgBossObjDef.extra_asset_ptrs offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObjDef, hit_rx) == 0xB4, "JfgBossObjDef.hit_rx offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObjDef, hit_f1) == 0xBC, "JfgBossObjDef.hit_f1 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObjDef, hit_f2) == 0xC0, "JfgBossObjDef.hit_f2 offset mismatch");
#endif

/* Hitbox / physics block referenced by obj->hitbox (+0x4C). */
typedef struct Wave6aModsBossesJfgBossHitboxV2 {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
    u8 reserved_08[0x1C];       /* 0x08..0x23 */
    f32 radius_24;              /* 0x24 */
    u8 reserved_28[0x09];       /* 0x28..0x30 */
    u8 physics_flag_31;                 /* 0x31 */
} Wave6aModsBossesJfgBossHitboxV2;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossHitboxV2, health_06) == 0x06, "JfgBossHitbox.health_06 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossHitboxV2, radius_24) == 0x24, "JfgBossHitbox.radius_24 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossHitboxV2, physics_flag_31) == 0x31, "JfgBossHitbox.physics_flag_31 offset mismatch");

/* Common boss / projectile object instance layout. */
typedef struct JfgBossObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x12];       /* 0x28..0x39 */
    s8 active_model_idx;        /* 0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr setup_ptr;        /* 0x3C */
    JfgBossObjDef *obj_def;     /* 0x40 */
    u32 reserved_44;            /* 0x44 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    Wave6aModsBossesJfgBossHitboxV2 *hitbox;      /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state;            /* 0x68 */
    JfgBossModelInst **models;  /* 0x6C */
    u8 reserved_70[0x14];       /* 0x70..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgBossObject;

STATIC_ASSERT(offsetof(JfgBossObject, pos) == 0x0C, "JfgBossObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, vel) == 0x1C, "JfgBossObject.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, active_model_idx) == 0x3A, "JfgBossObject.active_model_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossObject, setup_ptr) == 0x3C, "JfgBossObject.setup_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, obj_def) == 0x40, "JfgBossObject.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, hitbox) == 0x4C, "JfgBossObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, state) == 0x68, "JfgBossObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, models) == 0x6C, "JfgBossObject.models offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObject, runtime_flags) == 0x84, "JfgBossObject.runtime_flags offset mismatch");
#endif

/* Dynamic light source entry returned by lightGetLights(). */
typedef struct JfgMizarLightSource {
    u8 type;                    /* 0x00 */
    u8 falloff_mode;            /* 0x01 */
    u8 reserved_02;             /* 0x02 */
    u8 flags;                   /* 0x03 */
    u8 reserved_04[0x14];       /* 0x04..0x17 */
    Vec3f pos;                  /* 0x18..0x23 */
    u8 reserved_24[0x0C];       /* 0x24..0x2F */
    f32 radius_sq;              /* 0x30 */
    f32 inv_radius;             /* 0x34 */
    f32 min_y;                  /* 0x38 */
    f32 max_y;                  /* 0x3C */
    u8 reserved_40[0x03];       /* 0x40..0x42 */
    u8 intensity_byte;          /* 0x43 */
    f32 intensity;              /* 0x44 */
    u8 reserved_48[0x18];       /* 0x48..0x5F */
    Vec3f dir;                  /* 0x60..0x6B */
    u32 reserved_6C;            /* 0x6C */
    s32 color_or_id;            /* 0x70 */
} JfgMizarLightSource;

STATIC_ASSERT(offsetof(JfgMizarLightSource, flags) == 0x03, "JfgMizarLightSource.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, pos) == 0x18, "JfgMizarLightSource.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, radius_sq) == 0x30, "JfgMizarLightSource.radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, min_y) == 0x38, "JfgMizarLightSource.min_y offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, intensity_byte) == 0x43, "JfgMizarLightSource.intensity_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, intensity) == 0x44, "JfgMizarLightSource.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, dir) == 0x60, "JfgMizarLightSource.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightSource, color_or_id) == 0x70, "JfgMizarLightSource.color_or_id offset mismatch");

/* 32-byte per-object light entry inside JfgMizarLightState. */
typedef struct JfgMizarLightEntry {
    Vec3f dir;                  /* 0x00..0x0B */
    s32 max_dot_threshold;      /* 0x0C */
    s32 diffuse_shift_val;      /* 0x10 */
    u8 shift;                   /* 0x14 */
    u8 max_intensity;           /* 0x15 */
    u8 diff_intensity;          /* 0x16 */
    u8 min_intensity;           /* 0x17 */
    s32 color_or_id;            /* 0x18 */
    s16 yaw;                    /* 0x1C */
    s16 pitch;                  /* 0x1E */
} JfgMizarLightEntry;

STATIC_ASSERT(sizeof(JfgMizarLightEntry) == 0x20, "JfgMizarLightEntry must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMizarLightEntry, shift) == 0x14, "JfgMizarLightEntry.shift offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightEntry, max_intensity) == 0x15, "JfgMizarLightEntry.max_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightEntry, color_or_id) == 0x18, "JfgMizarLightEntry.color_or_id offset mismatch");

/* Object dynamic lighting state block passed to mizarLightUp. */
typedef struct JfgMizarLightState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 default_max;             /* 0x0C */
    u8 default_min;             /* 0x0D */
    s16 light_count;            /* 0x0E */
    JfgMizarLightEntry entries[JFG_MIZAR_LIGHT_MAX_SLOTS]; /* 0x10..0x8F */
} JfgMizarLightState;

STATIC_ASSERT(offsetof(JfgMizarLightState, default_max) == 0x0C, "JfgMizarLightState.default_max offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightState, light_count) == 0x0E, "JfgMizarLightState.light_count offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLightState, entries) == 0x10, "JfgMizarLightState.entries offset mismatch");

/* Level header ambient lighting slice returned by levelGetLevel(). */
typedef struct JfgMizarLevelAmbient {
    u8 reserved_00[0xDB];       /* 0x00..0xDA */
    u8 ambient_max;             /* 0xDB */
    u8 ambient_min;             /* 0xDC */
    u8 reserved_DD[2];          /* 0xDD..0xDE */
    u8 use_level_ambient;       /* 0xDF */
} JfgMizarLevelAmbient;

STATIC_ASSERT(offsetof(JfgMizarLevelAmbient, ambient_max) == 0xDB, "JfgMizarLevelAmbient.ambient_max offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLevelAmbient, ambient_min) == 0xDC, "JfgMizarLevelAmbient.ambient_min offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLevelAmbient, use_level_ambient) == 0xDF, "JfgMizarLevelAmbient.use_level_ambient offset mismatch");

/* Camera position slice returned by camGetPtr(). */
typedef struct JfgMizarCamera {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgMizarCamera;

STATIC_ASSERT(offsetof(JfgMizarCamera, pos) == 0x0C, "JfgMizarCamera.pos offset mismatch");

/* Inverse projection matrix slice returned by camGetInvProjMtx(). */
typedef struct JfgMizarInvProjMtx {
    Vec4f row0;                 /* 0x00..0x0F */
    Vec4f row1;                 /* 0x10..0x1F */
    Vec4f row2;                 /* 0x20..0x2F */
} JfgMizarInvProjMtx;

STATIC_ASSERT(offsetof(JfgMizarInvProjMtx, row2) == 0x20, "JfgMizarInvProjMtx.row2 offset mismatch");

/* Track intersection output buffer passed to trackGetIntersect(). */
typedef struct JfgMizarIntersectHit {
    u8 reserved_00[0x34];
} JfgMizarIntersectHit;

/* Mantis animation table (ROM 0x810B8308..0x810B83C7, prior to gMod067_mantismissilefree_data_1). */
static const JfgMantisAnimEntry kMantisAnimTable[JFG_MANTIS_ANIM_TABLE_COUNT] = {
    {  0, 0.005f },
    { 15, 0.00375f },
    { 16, 0.0085f },
    { 17, 0.0085f },
    { 18, 0.0085f },
    { 19, 0.0085f },
    { 18, 0.0075f },
    { 19, 0.0075f },
    { 18, 0.0075f },
    { 19, 0.0075f },
    { 10, 0.007f },
    { 11, 0.005f },
    {  2, 0.005f },
    {  8, 0.01667f },
    {  9, 0.01667f },
    { 20, 0.00667f },
    { 21, 0.00834f },
    { 22, 0.00417f },
    { 23, 0.00417f },
    { 24, 0.00417f },
    { 13, 0.008f },
    { 14, 0.008f },
    { 25, 0.00667f },
    {  7, 0.00413f },
};

/* Zero-cast ABI adapters for mod_bosses_3.c, mod_bosses_3_ext.c, and mod_bosses_3_extra.c. */
static inline JfgBossObject *jfgBossObjFromS16(s16 *obj_rot_raw) {
    OpaquePtr raw = obj_rot_raw;
    return raw;
}

static inline s32 jfgBossObjToS32(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline s32 jfgBossAddrToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 jfgBossF32ToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline void jfgBossPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags) {
    amSndPlayXYZ(sfx_id, jfgBossF32ToBits(pos.x), pos.y, jfgBossF32ToBits(pos.z), flags, NULL);
}

static inline JfgBossObject *jfgBossSetupDebrisObj(s16 *setup_head) {
    OpaquePtr raw = objSetupObject(setup_head, 1);
    return raw;
}

static inline void jfgBossInitHit(
    JfgBossObject *obj,
    s16 health_06,
    s8 shape_type,
    s8 hit_group,
    s16 off_x,
    s16 off_y,
    s16 off_z,
    f32 scale_xz,
    f32 scale_y,
    f32 mass,
    f32 impulse_scale,
    u16 flags_0A
) {
    OpaquePtr obj_opaque = obj;
    f32 *obj_f32 = obj_opaque;
    hitInitObjectHit(
        obj_f32,
        health_06,
        shape_type,
        hit_group,
        off_x,
        off_y,
        off_z,
        scale_xz,
        scale_y,
        mass,
        impulse_scale,
        flags_0A
    );
}

static inline OpaquePtr *jfgMantisGetTwinObjs(void) {
    OpaquePtr raw = &gMod067_mantismissilefree_data_4;
    return raw;
}

static inline s8 jfgMantisAnimIdForPhase(s32 phase_idx) {
    if ((phase_idx >= 0) && (phase_idx < JFG_MANTIS_ANIM_TABLE_COUNT)) {
        return (s8)kMantisAnimTable[phase_idx].anim_id;
    }
    return 0;
}

static inline JfgMizarLevelAmbient *jfgMizarGetLevel(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgMizarLightSource **jfgMizarGetLights(s32 *out_count) {
    s32 arr_word = lightGetLights(out_count);
    return (JfgMizarLightSource **)(intptr_t)arr_word;
}

static inline JfgMizarCamera *jfgMizarGetCam(void) {
    OpaquePtr raw = camGetPtr();
    return raw;
}

static inline JfgMizarInvProjMtx *jfgMizarGetInvProjMtx(void) {
    OpaquePtr raw = camGetInvProjMtx();
    return raw;
}

static inline JfgMizarFlare *jfgMizarGetFlarePtr(s32 *global_slot) {
    OpaquePtr raw = global_slot;
    return raw;
}

static inline s16 jfgMizarReadS16Slot(const s32 *global_slot) {
    const s16 *slot_s16 = (const s16 *)(const void *)global_slot;
    return *slot_s16;
}

static inline s32 *jfgMizarWordToS32Ptr(s32 word) {
    return (s32 *)(intptr_t)word;
}

static inline BytePtr *jfgMizarWordToBytePtrPtr(s32 word) {
    return (BytePtr *)(intptr_t)word;
}

static inline void jfgMizarDrawFlareSprite(
    BytePtr *dl_ptr,
    s32 mtx_ptr_raw,
    s32 vtx_ptr_raw,
    OpaquePtr spr_asset,
    const Vec3f *origin,
    s16 rot_z,
    f32 scale,
    u8 alpha
) {
    camDoSpriteDirect(
        dl_ptr,
        jfgMizarWordToS32Ptr(mtx_ptr_raw),
        jfgMizarWordToBytePtrPtr(vtx_ptr_raw),
        (s32)(intptr_t)spr_asset,
        (s16)(s32)origin->x,
        (s16)(s32)origin->y,
        (s16)(s32)origin->z,
        rot_z,
        scale,
        0,
        JFG_MIZAR_FLARE_SPRITE_FLAGS,
        alpha
    );
}

static inline u32 jfgMizarPtrToSeg0(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr + JFG_MIZAR_KSEG0_WRAP_BASE;
}

static inline void jfgMizarEmitGfxCmd(BytePtr *dl_ptr, u32 word0, u32 word1) {
    u32 *cmd = (u32 *)(void *)(*dl_ptr);
    *dl_ptr += 8;
    cmd[0] = word0;
    cmd[1] = word1;
}

static inline void jfgMizarPushFloatModelMtx(BytePtr *dl_ptr, s32 mtx_ptr_raw, JfgMtx44Cols *mtx) {
    OpaquePtr mtx_opaque = mtx;
    s32 *mtx_s32 = mtx_opaque;
    camPushFloatModelMtx(dl_ptr, jfgMizarWordToS32Ptr(mtx_ptr_raw), mtx_s32);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B03_H */
