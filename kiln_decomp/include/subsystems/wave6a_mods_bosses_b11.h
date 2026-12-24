#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B11_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B11_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/bosses/mod_bosses_6_helpers.c and
 * src/game/modules/bosses/mod_bosses_6_ops.c (batch wave6a_mods_bosses_b11).
 */

/* Mizar boss combat, effect, and collision constants. */
#define JFG_MIZAR_LIMB_WING_A             2
#define JFG_MIZAR_LIMB_WING_B             3
#define JFG_MIZAR_LIMB_TAIL_OR_HEAD       6
#define JFG_MIZAR_WING_SUBOBJ_COUNT       6
#define JFG_MIZAR_COLL_PART_COUNT         5
#define JFG_MIZAR_DEBRIS_COUNT            5
#define JFG_MIZAR_SPARK_BURST_COUNT       8
#define JFG_MIZAR_BLOOD_BURST_COUNT       8
#define JFG_MIZAR_BONE_RND_MIN            15
#define JFG_MIZAR_BONE_RND_MAX            19

#define JFG_MIZAR_PHASE_SHIELD            0x0A
#define JFG_MIZAR_HEAVY_DAMAGE_MIN        501
#define JFG_MIZAR_MAX_VERT_SPEED          15.0f
#define JFG_MIZAR_FRAME_RATE_HZ           60.0f
#define JFG_MIZAR_TURN_SNAP_EPS           20.0f
#define JFG_MIZAR_TURN_SPEED_FAST         0x200
#define JFG_MIZAR_HALF_TURN_ANGLE         0x8000
#define JFG_MIZAR_QUARTER_TURN_ANGLE      0x4000

#define JFG_MIZAR_FLAG_PHASE_1            0x0001
#define JFG_MIZAR_FLAG_PHASE_2            0x0002
#define JFG_MIZAR_FLAG_PHASE_3            0x0004
#define JFG_MIZAR_FLAG_PHASE_4            0x0008
#define JFG_MIZAR_FLAG_DEFEATED           0x0010
#define JFG_MIZAR_FLAG_DAMAGE_MASK        0x000E

#define JFG_MIZAR_ANIM_EVT_SPAWN_MINIONS  0x0001
#define JFG_MIZAR_ANIM_EVT_BEAM_FIRE      0x0100
#define JFG_MIZAR_ANIM_EVT_DETACH_WINGS   0x0400

#define JFG_MIZAR_ACT_FLAG_STAGE_B        0x0004
#define JFG_MIZAR_ACT_FLAG_STAGE_C        0x0008
#define JFG_MIZAR_ACT_FLAG_WING_DETACH    0x0400
#define JFG_MIZAR_ACT_FLAG_HEAVY_DMG      0x1000

#define JFG_MIZAR_FX_SPARKS               0x01
#define JFG_MIZAR_FX_BLOOD                0x02
#define JFG_MIZAR_FX_DEBRIS               0x04
#define JFG_MIZAR_FX_WING_BITS            0x08
#define JFG_MIZAR_FX_EXPLOSION            0x10
#define JFG_MIZAR_FX_TRANSITION           0x07
#define JFG_MIZAR_FX_WING_BREAK           0x1B

#define JFG_MIZAR_MESH_FLAG_HIDDEN        0x20U
#define JFG_MIZAR_POLY_FLAG_ACTIVE        0x40U
#define JFG_MIZAR_HIT_MASK_SOLID          0x12U

#define JFG_MIZAR_SUBOBJ_WING_A           0x305
#define JFG_MIZAR_SUBOBJ_WING_B           0x306
#define JFG_MIZAR_SUBOBJ_BEAM_SIDE        0x315
#define JFG_MIZAR_SUBOBJ_BEAM_CENTER      0x31B
#define JFG_MIZAR_SUBOBJ_DEBRIS           0x32A
#define JFG_MIZAR_MINION_TYPE_A           0x18E
#define JFG_MIZAR_MINION_TYPE_B           0x1A7
#define JFG_MIZAR_MINION_TYPE_C           0x06F

#define JFG_MIZAR_ANIM_SPAWN_MINIONS      0x07
#define JFG_MIZAR_ANIM_BEAM_CHARGE        0x17
#define JFG_MIZAR_ANIM_BEAM_END           0x19
#define JFG_MIZAR_ANIM_PHASE_1            0x1E
#define JFG_MIZAR_ANIM_PHASE_2            0x1F
#define JFG_MIZAR_ANIM_MINIONS_END        0x20
#define JFG_MIZAR_ANIM_PHASE_3            0x21
#define JFG_MIZAR_ANIM_SHIELD_A           0x24
#define JFG_MIZAR_ANIM_SHIELD_B           0x2E

#define JFG_MIZAR_SND_EXPLOSION           0x0048U
#define JFG_MIZAR_SND_HIT_SPARK           0x01C8U
#define JFG_MIZAR_SND_PHASE_ROAR          0x01CDU

#define JFG_MIZAR_SPARK_TEX_ID            0x14
#define JFG_MIZAR_SPARK_LIFE              0x0FU
#define JFG_MIZAR_SPARK_ALPHA             0xFFU

/* Colour-cycle keyframe entry (8 bytes). */
typedef struct JfgMizarColourCycleEntry {
    u8 rgba[4];                 /* 0x00..0x03 */
    s32 duration;               /* 0x04 */
} JfgMizarColourCycleEntry;

STATIC_ASSERT(sizeof(JfgMizarColourCycleEntry) == 0x08, "JfgMizarColourCycleEntry must be 8 bytes");

/* Colour-cycle lookup table referenced by JfgMizarColourCycle::table. */
typedef struct JfgMizarColourCycleTable {
    s32 count;                          /* 0x00 */
    s32 total_duration;                 /* 0x04 */
    JfgMizarColourCycleEntry entries[1]; /* 0x08 */
} JfgMizarColourCycleTable;

STATIC_ASSERT(offsetof(JfgMizarColourCycleTable, total_duration) == 0x04, "JfgMizarColourCycleTable.total_duration offset mismatch");

/* 16-byte colour-cycle runtime descriptor (gMod068_mizarinit_data_1..data_4). */
typedef struct JfgMizarColourCycle {
    s32 step_idx;                       /* 0x00 */
    s32 timer;                          /* 0x04 */
    u8 rgba[4];                         /* 0x08..0x0B */
    JfgMizarColourCycleTable *table;    /* 0x0C */
} JfgMizarColourCycle;

STATIC_ASSERT(offsetof(JfgMizarColourCycle, rgba) == 0x08, "JfgMizarColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMizarColourCycle) == 0x10, "JfgMizarColourCycle must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMizarColourCycle, table) == 0x0C, "JfgMizarColourCycle.table offset mismatch");
#endif

/* 10-byte material/vertex color slot in model_inst->colors_04. */
typedef struct Wave6aModsBossesJfgMizarColorEntry {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} Wave6aModsBossesJfgMizarColorEntry;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarColorEntry) == 0x0A, "JfgMizarColorEntry must be 10 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarColorEntry, r) == 0x06, "JfgMizarColorEntry.r offset mismatch");

/* 12-byte collision sphere entry in model_def->spheres_34. */
typedef struct JfgMizarModelSphere {
    u8 reserved_00[0x03];       /* 0x00..0x02 */
    u8 poly_flags;              /* 0x03 */
    u8 reserved_04[0x04];       /* 0x04..0x07 */
    f32 radius;                 /* 0x08 */
} JfgMizarModelSphere;

STATIC_ASSERT(sizeof(JfgMizarModelSphere) == 0x0C, "JfgMizarModelSphere must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMizarModelSphere, poly_flags) == 0x03, "JfgMizarModelSphere.poly_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarModelSphere, radius) == 0x08, "JfgMizarModelSphere.radius offset mismatch");

/* Model definition header at model_inst->model_00. */
typedef struct JfgMizarModelDef {
    u8 reserved_00[0x34];       /* 0x00..0x33 */
    JfgMizarModelSphere *spheres_34; /* 0x34 */
} JfgMizarModelDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarModelDef, spheres_34) == 0x34, "JfgMizarModelDef.spheres_34 offset mismatch");
#endif

/* Model/animation instance referenced by mizar_obj->model_insts[idx]. */
typedef struct Wave6aModsBossesJfgMizarModelInstV2 {
    JfgMizarModelDef *model_00;    /* 0x00 */
    Wave6aModsBossesJfgMizarColorEntry *colors_04; /* 0x04 */
    u8 reserved_08[0x60];          /* 0x08..0x67 */
    Vec3f *anim_base_68;           /* 0x68 */
    Vec3f *anim_mats_6C;           /* 0x6C */
} Wave6aModsBossesJfgMizarModelInstV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV2, colors_04) == 0x04, "JfgMizarModelInst.colors_04 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV2, anim_base_68) == 0x68, "JfgMizarModelInst.anim_base_68 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV2, anim_mats_6C) == 0x6C, "JfgMizarModelInst.anim_mats_6C offset mismatch");
#endif

/* 52-byte mesh part entry inside obj->mesh_ptr->parts_40. */
typedef struct Wave6aModsBossesJfgMizarMeshPartV2 {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    f32 scale_24;               /* 0x24 */
    u8 reserved_28[0x07];       /* 0x28..0x2E */
    s8 alpha_2F;                /* 0x2F */
    u8 flags_30;                /* 0x30 */
    u8 reserved_31[0x03];       /* 0x31..0x33 */
} Wave6aModsBossesJfgMizarMeshPartV2;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarMeshPartV2) == 0x34, "JfgMizarMeshPart must be 52 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMeshPartV2, scale_24) == 0x24, "JfgMizarMeshPart.scale_24 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMeshPartV2, alpha_2F) == 0x2F, "JfgMizarMeshPart.alpha_2F offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMeshPartV2, flags_30) == 0x30, "JfgMizarMeshPart.flags_30 offset mismatch");

/* Mesh header at mizar_obj->mesh_ptr. */
typedef struct Wave6aModsBossesJfgMizarMesh {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    Wave6aModsBossesJfgMizarMeshPartV2 *parts_40; /* 0x40 */
} Wave6aModsBossesJfgMizarMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMesh, parts_40) == 0x40, "JfgMizarMesh.parts_40 offset mismatch");
#endif

/* 12-byte static limb configuration entry at gMod068_mizarinit_data_15. */
typedef struct Wave6aModsBossesJfgMizarLimbConfig {
    s16 bone_idx;               /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 hit_part_start;         /* 0x04 */
    s16 hit_part_end;           /* 0x06 */
    s32 reserved_08;            /* 0x08 */
} Wave6aModsBossesJfgMizarLimbConfig;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarLimbConfig) == 0x0C, "JfgMizarLimbConfig must be 12 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarLimbConfig, hit_part_start) == 0x04, "JfgMizarLimbConfig.hit_part_start offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarLimbConfig, hit_part_end) == 0x06, "JfgMizarLimbConfig.hit_part_end offset mismatch");

/* 32-byte per-limb runtime state entry at gMod068_mizarinit_bss_18. */
typedef struct Wave6aModsBossesJfgMizarLimbState {
    s16 target_rot_x;           /* 0x00 */
    s16 target_rot_y;           /* 0x02 */
    s16 target_rot_z;           /* 0x04 */
    s16 cur_rot_x;              /* 0x06 */
    s16 cur_rot_y;              /* 0x08 */
    s16 cur_rot_z;              /* 0x0A */
    f32 scale;                  /* 0x0C */
    s16 hp;                     /* 0x10 */
    s8 hit_flash_flag;          /* 0x12 */
    s8 hit_enabled;             /* 0x13 */
    f32 rot_x_decay;            /* 0x14 */
    f32 rot_y_decay;            /* 0x18 */
    f32 rot_z_decay;            /* 0x1C */
} Wave6aModsBossesJfgMizarLimbState;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarLimbState) == 0x20, "JfgMizarLimbState must be 32 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarLimbState, cur_rot_x) == 0x06, "JfgMizarLimbState.cur_rot_x offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarLimbState, scale) == 0x0C, "JfgMizarLimbState.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarLimbState, hit_enabled) == 0x13, "JfgMizarLimbState.hit_enabled offset mismatch");

/* Main Mizar boss runtime state block (mizar_obj->state). */
typedef struct Wave6aModsBossesJfgMizarStateV7 {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    f32 timer_10;               /* 0x10 */
    u8 reserved_14[0x08];       /* 0x14..0x1B */
    s32 trigger_mask_1C;        /* 0x1C */
    f32 speed_20;               /* 0x20 */
    f32 dir_x_24;               /* 0x24 */
    f32 dir_z_28;               /* 0x28 */
    f32 vel_x_2C;               /* 0x2C */
    f32 vel_z_30;               /* 0x30 */
    f32 move_speed_34;          /* 0x34 */
    f32 vel_y_38;               /* 0x38 */
    f32 accel_y_3C;             /* 0x3C */
    u8 reserved_40[0x04];       /* 0x40..0x43 */
    f32 damage_flash_44;        /* 0x44 */
    s32 flags_48;               /* 0x48 */
    s32 anim_events_4C;         /* 0x4C */
    s32 action_flags_50;        /* 0x50 */
    s16 phase_flag_54;                /* 0x54 */
    u8 reserved_56[0x02];       /* 0x56..0x57 */
    s32 snd_handle_58;          /* 0x58 */
    u8 reserved_5C[0x04];       /* 0x5C..0x5F */
    u16 flags_60;               /* 0x60 */
    u16 hit_mask_62;            /* 0x62 */
    u8 reserved_64[0x0C];       /* 0x64..0x6F */
    s32 snd_handle_70;          /* 0x70 */
    u8 reserved_74[0x04];       /* 0x74..0x77 */
    s16 phase_flag_78;                /* 0x78 */
    s16 reserved_7A;            /* 0x7A */
    s16 phase_hits_7C;          /* 0x7C */
    u8 reserved_7E[0x04];       /* 0x7E..0x81 */
    s8 shield_active_82;        /* 0x82 */
    s8 reserved_83;             /* 0x83 */
    JfgMizarColourCycle *active_colour_cycle_84; /* 0x84 */
    s16 colour_cycle_id_88;     /* 0x88 */
    s16 colour_cycle_speed_8A;  /* 0x8A */
    s16 mat_start_8C;           /* 0x8C */
    s16 mat_end_8E;             /* 0x8E */
    s16 prev_rot_x_90;          /* 0x90 */
    s16 prev_rot_y_92;          /* 0x92 */
    s16 prev_rot_z_94;          /* 0x94 */
    s16 tilt_roll_96;           /* 0x96 */
    s16 tilt_pitch_98;          /* 0x98 */
    s16 rot_y_9A;               /* 0x9A */
    s16 rot_speed_9C;           /* 0x9C */
    s16 target_rot_y_9E;        /* 0x9E */
    u8 reserved_A0[0x0A];       /* 0xA0..0xA9 */
    s16 main_state_AA;          /* 0xAA */
    u8 reserved_AC[0x04];       /* 0xAC..0xAF */
    s16 step_B0;                /* 0xB0 */
    u8 reserved_B2[0x04];       /* 0xB2..0xB5 */
    s16 reserved_B6;            /* 0xB6 */
    s16 hit_flag_B8;            /* 0xB8 */
    u8 reserved_BA[0x02];       /* 0xBA..0xBB */
    s16 flags_BC;               /* 0xBC */
    u8 reserved_BE[0x0A];       /* 0xBE..0xC7 */
    s32 frame_damage_C8;        /* 0xC8 */
} Wave6aModsBossesJfgMizarStateV7;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, timer_10) == 0x10, "JfgMizarState.timer_10 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, trigger_mask_1C) == 0x1C, "JfgMizarState.trigger_mask_1C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, accel_y_3C) == 0x3C, "JfgMizarState.accel_y_3C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, flags_48) == 0x48, "JfgMizarState.flags_48 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, shield_active_82) == 0x82, "JfgMizarState.shield_active_82 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, active_colour_cycle_84) == 0x84, "JfgMizarState.active_colour_cycle_84 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, colour_cycle_id_88) == 0x88, "JfgMizarState.colour_cycle_id_88 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, rot_y_9A) == 0x9A, "JfgMizarState.rot_y_9A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, main_state_AA) == 0xAA, "JfgMizarState.main_state_AA offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, flags_BC) == 0xBC, "JfgMizarState.flags_BC offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV7, frame_damage_C8) == 0xC8, "JfgMizarState.frame_damage_C8 offset mismatch");
#endif

/* Mizar boss object layout matching JfgObject offsets. */
typedef struct Wave6aModsBossesJfgMizarObjV5 {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    f32 vel_x;                      /* 0x1C */
    f32 vel_y;                      /* 0x20 */
    f32 vel_z;                      /* 0x24 */
    u8 reserved_28[0x12];           /* 0x28..0x39 */
    s8 model_idx;                   /* 0x3A */
    s8 anim_id;                     /* 0x3B */
    OpaquePtr sub_data;             /* 0x3C */
    u8 reserved_40[0x0C];           /* 0x40..0x4B */
    Wave6aModsBossesJfgMizarMesh *mesh_ptr;         /* 0x4C */
    u8 reserved_50[0x04];           /* 0x50..0x53 */
    f32 *light_intensity_ptr;       /* 0x54 */
    u8 reserved_58[0x10];           /* 0x58..0x67 */
    OpaquePtr state;                /* 0x68 */
    Wave6aModsBossesJfgMizarModelInstV2 **model_insts; /* 0x6C */
    u8 reserved_70[0x2F];           /* 0x70..0x9E */
    u8 colour_cycle_flag_9F;        /* 0x9F */
} Wave6aModsBossesJfgMizarObjV5;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, pos) == 0x0C, "JfgMizarObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, vel_x) == 0x1C, "JfgMizarObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, model_idx) == 0x3A, "JfgMizarObj.model_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, sub_data) == 0x3C, "JfgMizarObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, mesh_ptr) == 0x4C, "JfgMizarObj.mesh_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, light_intensity_ptr) == 0x54, "JfgMizarObj.light_intensity_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, model_insts) == 0x6C, "JfgMizarObj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV5, colour_cycle_flag_9F) == 0x9F, "JfgMizarObj.colour_cycle_flag_9F offset mismatch");
#endif

/* 36-byte spark descriptor passed to sparkAdd(). */
typedef struct JfgMizarSparkDesc {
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
} JfgMizarSparkDesc;

STATIC_ASSERT(sizeof(JfgMizarSparkDesc) == 0x24, "JfgMizarSparkDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgMizarSparkDesc, pos) == 0x08, "JfgMizarSparkDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarSparkDesc, color_a) == 0x1C, "JfgMizarSparkDesc.color_a offset mismatch");

/* 44-byte debris setup descriptor passed to objSetupObject() in mizarinit_step_50. */
typedef struct Wave6aModsBossesJfgMizarDebrisSetup {
    s16 type_id;                /* 0x00 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    Vec3f dir;                  /* 0x10..0x1B */
    f32 scale_x;                /* 0x1C */
    f32 scale_y;                /* 0x20 */
    f32 speed;                  /* 0x24 */
    f32 gravity;                /* 0x28 */
} Wave6aModsBossesJfgMizarDebrisSetup;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarDebrisSetup) == 0x2C, "JfgMizarDebrisSetup must be 44 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarDebrisSetup, dir) == 0x10, "JfgMizarDebrisSetup.dir offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarDebrisSetup, gravity) == 0x28, "JfgMizarDebrisSetup.gravity offset mismatch");

/* 48-byte detached wing-bit setup descriptor passed to mizarHandBitInit(). */
typedef struct JfgMizarHandBitSetup {
    s16 type_id;                /* 0x00 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    Vec3f dir;                  /* 0x10..0x1B */
    f32 scale_x;                /* 0x1C */
    f32 scale_y;                /* 0x20 */
    f32 speed;                  /* 0x24 */
    f32 gravity;                /* 0x28 */
    OpaquePtr mtx_array_2C;     /* 0x2C */
} JfgMizarHandBitSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMizarHandBitSetup) == 0x30, "JfgMizarHandBitSetup must be 48 bytes");
STATIC_ASSERT(offsetof(JfgMizarHandBitSetup, mtx_array_2C) == 0x2C, "JfgMizarHandBitSetup.mtx_array_2C offset mismatch");
#endif

/* 44-byte eye-beam projectile setup descriptor passed to objSetupObject() in mizarinit_step_41. */
typedef struct Wave6aModsBossesJfgMizarBeamSetup {
    s16 type_id;                /* 0x00 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
    s16 angle_0C;               /* 0x0C */
    s16 angle_0E;               /* 0x0E */
    s16 angle_10;               /* 0x10 */
    s16 angle_12;               /* 0x12 */
    s16 angle_14;               /* 0x14 */
    s16 angle_16;               /* 0x16 */
    f32 base_duration;          /* 0x18 */
    f32 rand_duration;          /* 0x1C */
    f32 total_duration;         /* 0x20 */
    Vec3f *bone_pos;            /* 0x24 */
    OpaquePtr owner_obj;        /* 0x28 */
} Wave6aModsBossesJfgMizarBeamSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarBeamSetup) == 0x2C, "JfgMizarBeamSetup must be 44 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarBeamSetup, base_duration) == 0x18, "JfgMizarBeamSetup.base_duration offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarBeamSetup, owner_obj) == 0x28, "JfgMizarBeamSetup.owner_obj offset mismatch");
#endif

/* 12-byte minion spawn setup descriptor passed to objSetupObject() in mizarinit_step_42. */
typedef struct JfgMizarMinionSetup {
    s16 type_id;                /* 0x00 */
    u8 flags_02;                /* 0x02 */
    u8 variant_03;              /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
} JfgMizarMinionSetup;

STATIC_ASSERT(sizeof(JfgMizarMinionSetup) == 0x0C, "JfgMizarMinionSetup must be 12 bytes");

/* 40-byte per-part track collision record populated by trackGetPlayerIntersect(). */
typedef struct JfgMizarTrackHitInfo {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f hit_normal;           /* 0x04..0x0F */
    Vec3f plane_normal;         /* 0x10..0x1B */
    f32 dist_sq;                /* 0x1C */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
} JfgMizarTrackHitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMizarTrackHitInfo) == 0x28, "JfgMizarTrackHitInfo must be 40 bytes");
STATIC_ASSERT(offsetof(JfgMizarTrackHitInfo, hit_flags) == 0x25, "JfgMizarTrackHitInfo.hit_flags offset mismatch");
#endif

/* Zero-cast typed accessors for Mizar overlay globals and SDK calls. */

static inline s32 mizarFloatToBits(f32 value) {
    s32 bits = 0;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline f32 mizarReadWordAsF32(const s32 *word_ptr) {
    f32 value = 0.0f;
    memcpy(&value, word_ptr, sizeof(value));
    return value;
}

static inline u8 mizarReadWordLowByte(const s32 *word_ptr) {
    return *(const u8 *)(const void *)word_ptr;
}

static inline s16 *mizarWordAsS16Ptr(s32 *word_ptr) {
    return (s16 *)(void *)word_ptr;
}

static inline Wave6aModsBossesJfgMizarObjV5 *mizarGetPlayerObj(s32 player_idx) {
    return (Wave6aModsBossesJfgMizarObjV5 *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgMizarColourCycle *mizarGetColourCycleById(s16 cycle_id) {
    switch (cycle_id) {
    case 1:
        return (JfgMizarColourCycle *)(void *)&gMod068_mizarinit_data_1;
    case 2:
        return (JfgMizarColourCycle *)(void *)&gMod068_mizarinit_data_2;
    case 3:
        return (JfgMizarColourCycle *)(void *)&gMod068_mizarinit_data_3;
    case 4:
        return (JfgMizarColourCycle *)(void *)&gMod068_mizarinit_data_4;
    default:
        return NULL;
    }
}

static inline const Wave6aModsBossesJfgMizarLimbConfig *mizarGetLimbConfigs(void) {
    return (const Wave6aModsBossesJfgMizarLimbConfig *)(const void *)&gMod068_mizarinit_data_15;
}

static inline Wave6aModsBossesJfgMizarLimbState *mizarGetLimbStates(void) {
    return (Wave6aModsBossesJfgMizarLimbState *)(void *)&gMod068_mizarinit_bss_18;
}

static inline const f32 *mizarGetPartBaseScales(void) {
    return (const f32 *)(const void *)&gMod068_mizarinit_bss_69;
}

static inline Vec3f *mizarGetBonePositions(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_70;
}

static inline Vec3f *mizarGetCollPrevPositions(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_74;
}

static inline Vec3f *mizarGetMinionSpawnPos(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_85;
}

static inline Vec3f *mizarGetBeamOrbitPos(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_86;
}

static inline Vec3f *mizarGetBeamOriginPos(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_88;
}

static inline OpaquePtr *mizarGetWingAHandles(void) {
    return (OpaquePtr *)(void *)&gMod068_mizarinit_bss_4;
}

static inline OpaquePtr *mizarGetWingBHandles(void) {
    return (OpaquePtr *)(void *)&gMod068_mizarinit_bss_5;
}

static inline OpaquePtr mizarGetWingAMtxArray(void) {
    return &gMod068_mizarinit_bss_6;
}

static inline OpaquePtr mizarGetWingBMtxArray(void) {
    return &gMod068_mizarinit_bss_8;
}

static inline Wave6aModsBossesJfgMizarObjV5 *mizarSetupBeamObj(Wave6aModsBossesJfgMizarBeamSetup *setup) {
    OpaquePtr raw = objSetupObject((s16 *)(void *)setup, 1);
    return raw;
}

static inline Wave6aModsBossesJfgMizarObjV5 *mizarSetupDebrisObj(Wave6aModsBossesJfgMizarDebrisSetup *setup) {
    OpaquePtr raw = objSetupObject((s16 *)(void *)setup, 1);
    return raw;
}

static inline Wave6aModsBossesJfgMizarObjV5 *mizarSetupMinionObj(JfgMizarMinionSetup *setup) {
    OpaquePtr raw = objSetupObject((s16 *)(void *)setup, 1);
    return raw;
}

static inline void mizarInitHandBit(OpaquePtr bit_obj, JfgMizarHandBitSetup *setup) {
    mizarHandBitInit(bit_obj, (s16 *)(void *)setup);
}

static inline u32 mizarQueryTrackIntersect(
    Wave6aModsBossesJfgMizarObjV5 *obj,
    Vec3f *next_pos,
    Vec3f *prev_positions,
    Vec3f *cur_positions,
    f32 *radii,
    Vec3f *deltas,
    u16 *poly_masks,
    JfgMizarTrackHitInfo *hit_infos,
    s32 part_count,
    s32 *out_type_idx,
    Vec3f *push_accum
) {
    return (u32)trackGetPlayerIntersect(
        (s32)(intptr_t)obj,
        next_pos,
        (s32)(intptr_t)prev_positions,
        &cur_positions[0].x,
        radii,
        deltas,
        poly_masks,
        (s32)(intptr_t)hit_infos,
        part_count,
        out_type_idx,
        push_accum
    );
}

/*
 * TODO: game_api.h drops the first argument (mizar_obj) from mizarinit_step_43
 * and mizarinit_step_44; the binary passes $a0 (mizar_obj) straight through
 * to mizarinit_step_56 with anim_id 0x24 / 0x2E and blend 0.
 */
static inline void mizarCallStep56WithoutObj(Wave6aModsBossesJfgMizarStateV7 *state, s32 anim_id) {
    (void)state;
    mizarinit_step_56((OpaquePtr)(intptr_t)anim_id, NULL, 0, 0);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B11_H */
