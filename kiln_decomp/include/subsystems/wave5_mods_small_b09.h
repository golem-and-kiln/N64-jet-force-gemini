#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B09_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B09_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/render/mod_render_2.c and mod_render_2_ext.c
 * (batch wave5_mods_small_b09).
 */

/* Trackbeam, shrinkbeam, explosion init, and windowfx constants (mod_render_2.c). */
#define JFG_OBJ_TYPE_SHRINKBEAM          0x98
#define JFG_OBJ_TYPE_SHRINKBEAM_CHILD    0xB6
#define JFG_TRACKBEAM_TYPE_ALT           0x1BD
#define JFG_TRACKBEAM_SUBTYPE_SELF       0x0A
#define JFG_TRACKBEAM_CHILD_SIZE_HI      0x2C
#define JFG_TRACKBEAM_DEFAULT_LEN        0xFA
#define JFG_TRACKBEAM_FLAG_HIDDEN        0x0400
#define JFG_TRACKBEAM_PARAM_16           0x4000
#define JFG_TRACKBEAM_PARAM_1A           0x0800
#define JFG_TRACKBEAM_PARAM_1C           (-0x1200)
#define JFG_TRACKBEAM_PARAM_1E           0x0800
#define JFG_TRACKBEAM_PARAM_20           0x2000
#define JFG_TRACKBEAM_PARAM_22           0x2000
#define JFG_TRACKBEAM_PARAM_24           (-0x2000)

#define JFG_SHRINKBEAM_SKIP_LEVEL        0xD4
#define JFG_SHRINKBEAM_SFX_ID            0x9BU
#define JFG_SHRINKBEAM_SFX_FLAGS         1U

#define JFG_EXP_ROM_INDEX_FILE           0x3FU
#define JFG_EXP_ROM_DATA_FILE            0x40U
#define JFG_EXP_ALLOC_TAG                ((s32)0xC0C040FFU)
#define JFG_EXP_DEF_TYPE_ID              0x4B
#define JFG_EXP_DEF_SIZE_HI              0x58
#define JFG_EXP_PERIODIC_TYPE_ID         0x73
#define JFG_EXP_PERIODIC_SIZE_HI         0x22
#define JFG_EXP_TIMED_TYPE_ID            0x80
#define JFG_EXP_TIMED_SIZE_HI            0x1C

#define JFG_SHOCKWAVE_TRI_COUNT          20
#define JFG_SHOCKWAVE_TRI_FLAGS          0x40U
#define JFG_SHOCKWAVE_UV_HALF            0x0400
#define JFG_SHOCKWAVE_UV_FULL            0x0800

#define JFG_WINDOWFX_VTX_STRIDE          10
#define JFG_WINDOWFX_NO_PATH             0xFFU
#define JFG_WINDOWFX_FLAG_HIDDEN         0x0400
#define JFG_WINDOWFX_PATH_ACTIVE         0x01U
#define JFG_WINDOWFX_LIGHT_QUARTER_SCALE 0.25f

/* Fire explosion, smoking fire, fire ring, and shard cluster constants (mod_render_2_ext.c). */
#define JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS  2
#define JFG_FIRE_EXP_ANIM_PARAM          0x0F
#define JFG_FIRE_EXP_SHADOW_ALPHA_DECAY  4
#define JFG_FIRE_EXP_SHADOW_MAX_ALPHA    0x80U

#define JFG_FIRE_EXP_SPARK_COUNT_SP      4
#define JFG_FIRE_EXP_SPARK_COUNT_MP      2
#define JFG_FIRE_EXP_SPARK_YAW_MIN       (-0x8000)
#define JFG_FIRE_EXP_SPARK_YAW_MAX       0x7FFF
#define JFG_FIRE_EXP_SPARK_PITCH_MIN     0x1000
#define JFG_FIRE_EXP_SPARK_PITCH_MAX     0x3000
#define JFG_FIRE_EXP_SPARK_SPEED_MIN     0x46
#define JFG_FIRE_EXP_SPARK_SPEED_MAX     0x5A
#define JFG_FIRE_EXP_SPARK_SCALE_MIN     0x19
#define JFG_FIRE_EXP_SPARK_SCALE_MAX     0x32
#define JFG_FIRE_EXP_SPARK_TEX_ID        0x14
#define JFG_FIRE_EXP_SPARK_LIFETIME      0x0A
#define JFG_FIRE_EXP_SPARK_ALPHA         0xFFU
#define JFG_FIRE_EXP_SPARK_COLOR_A       (-0x7F01)
#define JFG_FIRE_EXP_SPARK_COLOR_B       0xFF0000FFU

#define JFG_FIRE_EXP_CHILD_TYPE_SPARK    0x14A
#define JFG_FIRE_EXP_CHILD_TYPE_ALT      0x139
#define JFG_FIRE_EXP_CHILD_TYPE_BASE     0x138
#define JFG_FIRE_EXP_SMOKE_TYPE          0x13D
#define JFG_FIRE_EXP_RING_TYPE           0x13B

#define JFG_FIRE_EXP_YAW_FULL_MIN        (-0x8000)
#define JFG_FIRE_EXP_YAW_FULL_MAX        0x7FFF
#define JFG_FIRE_EXP_YAW_SPREAD          0x3000
#define JFG_FIRE_EXP_PITCH_SPREAD        0x2000
#define JFG_FIRE_EXP_PITCH_OMNI_MIN      0x3000
#define JFG_FIRE_EXP_PITCH_OMNI_MAX      0x3C00
#define JFG_FIRE_EXP_PITCH_SPARK_MIN     0x1000
#define JFG_FIRE_EXP_PITCH_SPARK_MAX     0x2000
#define JFG_FIRE_EXP_SPEED_STD_MIN       0x32
#define JFG_FIRE_EXP_SPEED_STD_MAX       0x4B
#define JFG_FIRE_EXP_DIST_STD_MIN        0x96
#define JFG_FIRE_EXP_DIST_STD_MAX        0xB4
#define JFG_FIRE_EXP_PARAM_STD           0xB4
#define JFG_FIRE_EXP_SPEED_SPARK_MIN     0x0F
#define JFG_FIRE_EXP_SPEED_SPARK_MAX     0x19
#define JFG_FIRE_EXP_DIST_SPARK_MIN      0x32
#define JFG_FIRE_EXP_DIST_SPARK_MAX      0x50
#define JFG_FIRE_EXP_PARAM_SPARK         0x78
#define JFG_FIRE_EXP_SCALE_B4_LARGE      0.45f
#define JFG_FIRE_EXP_DIR_PITCH_MIN       0x3001
#define JFG_FIRE_EXP_DIR_PITCH_MAX       0x5000

#define JFG_FIRE_EXP_SMOKE_Y_OFFSET      3.0f
#define JFG_FIRE_EXP_SMOKE_SCALE_MULT    85.0f
#define JFG_FIRE_EXP_RING_ROT_Y          (-0x4000)
#define JFG_FIRE_EXP_RING_TRIGGER_FRAME  0x14
#define JFG_FIRE_EXP_RING_DUR_PRIMARY    0x46
#define JFG_FIRE_EXP_RING_DUR_SECONDARY  0x2D
#define JFG_FIRE_EXP_RING_SCALE_PRIMARY  0.5f
#define JFG_FIRE_EXP_RING_SCALE_SEC      0.7f

#define JFG_SMOKINGFIRE_LIGHT_TYPE       1
#define JFG_SMOKINGFIRE_LIGHT_FLAGS      3
#define JFG_SMOKINGFIRE_LIGHT_MODE       0x31
#define JFG_SMOKINGFIRE_LIGHT_PARAM_03   (-1)
#define JFG_SMOKINGFIRE_LIGHT_RADIUS     0x100
#define JFG_SMOKINGFIRE_LIGHT_INTENSITY  0xFF
#define JFG_SMOKINGFIRE_LIGHT_CYCLE_ID   0x12
#define JFG_SMOKINGFIRE_DURATION_MULT    6
#define JFG_SMOKINGFIRE_ANIM_PARAM       0x0A
#define JFG_SMOKINGFIRE_ANIM_DIR_INIT    9
#define JFG_SMOKINGFIRE_FADE_THRESHOLD   0x40
#define JFG_SMOKINGFIRE_ALPHA_INIT       0xFF

#define JFG_FIRERING_ALPHA_INIT          0xFF
#define JFG_FIRERING_FADE_THRESHOLD      0x20

#define JFG_SHARD_MM_TAG                 ((s32)0xFF0000FFU)
#define JFG_SHARD_STRIDE_BYTES           0x2C
#define JFG_SHARD_TRI_STRIDE_BYTES       0x1E
#define JFG_SHARD_VTX_STRIDE_BYTES       0x10
#define JFG_SHARD_DEFAULT_TIMER          0xC8
#define JFG_SHARD_BATCH_SKIP_FLAG        0x400
#define JFG_SHARD_STEP_MODE              6
#define JFG_SHARD_FIXED_SCALE            65536.0f

typedef enum JfgFireExplosionMode {
    JFG_FIRE_EXP_MODE_OMNI = 0,
    JFG_FIRE_EXP_MODE_DIR = 1,
    JFG_FIRE_EXP_MODE_SPARK = 2
} JfgFireExplosionMode;

/* Core object header fields shared across render/effect modules in this batch. */
typedef struct Wave5ModsSmallJfgRenderObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 status_18;               /* 0x18 */
    u8 flags_19;                /* 0x19 */
    u8 flags_1A;                /* 0x1A */
    u8 state_1B;                /* 0x1B */
    f32 vel_x;                  /* 0x1C */
    f32 vel_y;                  /* 0x20 */
    OpaquePtr parent_obj;       /* 0x24 */
    f32 anim_frame;             /* 0x28 */
    s16 reserved_2C;            /* 0x2C */
    s16 param_2E;               /* 0x2E */
    u8 reserved_30[0x09];       /* 0x30..0x38 */
    u8 shard_alpha_39;          /* 0x39 */
    s8 model_idx;               /* 0x3A */
    u8 shadow_alpha_3B;         /* 0x3B */
    s32 timer_3C;               /* 0x3C */
    f32 *base_scale_ptr;        /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    OpaquePtr mesh_ptr;         /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
    OpaquePtr link_6C;          /* 0x6C */
    u8 reserved_70[0x08];       /* 0x70..0x77 */
    struct Wave5ModsSmallJfgRenderObject **shadow_slot; /* 0x78 */
    u8 reserved_7C[0x08];       /* 0x7C..0x83 */
    s32 runtime_flags;          /* 0x84 */
} Wave5ModsSmallJfgRenderObject;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, flags_06) == 0x06, "JfgRenderObject.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, scale) == 0x08, "JfgRenderObject.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, pos) == 0x0C, "JfgRenderObject.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, vel_y) == 0x20, "JfgRenderObject.vel_y offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, anim_frame) == 0x28, "JfgRenderObject.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, param_2E) == 0x2E, "JfgRenderObject.param_2E offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, model_idx) == 0x3A, "JfgRenderObject.model_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, shadow_alpha_3B) == 0x3B, "JfgRenderObject.shadow_alpha_3B offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, timer_3C) == 0x3C, "JfgRenderObject.timer_3C offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, base_scale_ptr) == 0x40, "JfgRenderObject.base_scale_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, obj_type) == 0x48, "JfgRenderObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, state_ptr) == 0x68, "JfgRenderObject.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, link_6C) == 0x6C, "JfgRenderObject.link_6C offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, shadow_slot) == 0x78, "JfgRenderObject.shadow_slot offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRenderObject, runtime_flags) == 0x84, "JfgRenderObject.runtime_flags offset mismatch");
STATIC_ASSERT(sizeof(Wave5ModsSmallJfgRenderObject) == 0x88, "JfgRenderObject must be 136 bytes");
#endif

/* Trackbeam object instance with inline beam length at +0x8C. */
typedef struct JfgTrackbeamObj {
    Wave5ModsSmallJfgRenderObject base;       /* 0x00..0x87 */
    s32 reserved_88;            /* 0x88 */
    s32 beam_length;            /* 0x8C */
} JfgTrackbeamObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackbeamObj, beam_length) == 0x8C, "JfgTrackbeamObj.beam_length offset mismatch");
#endif

/* Trackbeam setup descriptor passed to trackbeamInit. */
typedef struct JfgTrackbeamDef {
    s16 type_id;                /* 0x00 */
    u8 subtype;                 /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 beam_length;            /* 0x0E */
    u8 param_10;                /* 0x10 */
    u8 reserved_11[3];          /* 0x11..0x13 */
    OpaquePtr owner_obj;        /* 0x14 */
} JfgTrackbeamDef;

STATIC_ASSERT(offsetof(JfgTrackbeamDef, beam_length) == 0x0E, "JfgTrackbeamDef.beam_length offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackbeamDef, param_10) == 0x10, "JfgTrackbeamDef.param_10 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackbeamDef, owner_obj) == 0x14, "JfgTrackbeamDef.owner_obj offset mismatch");
#endif

/* Child shrinkbeam setup descriptor constructed on stack in trackbeamInit. */
typedef struct JfgTrackbeamBeamSetup {
    s16 type_id;                /* 0x00 */
    s8 size_flags_hi;           /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    OpaquePtr owner_obj;        /* 0x10 */
    s16 param_14;               /* 0x14 */
    s16 param_16;               /* 0x16 */
    s16 param_18;               /* 0x18 */
    s16 param_1A;               /* 0x1A */
    s16 param_1C;               /* 0x1C */
    s16 param_1E;               /* 0x1E */
    s16 param_20;               /* 0x20 */
    s16 param_22;               /* 0x22 */
    s16 param_24;               /* 0x24 */
    s16 beam_length;            /* 0x26 */
    u8 param_28;                /* 0x28 */
    s8 param_29;                /* 0x29 */
    s8 is_alt_type;             /* 0x2A */
    u8 reserved_2B;             /* 0x2B */
} JfgTrackbeamBeamSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTrackbeamBeamSetup) == 0x2C, "JfgTrackbeamBeamSetup must be 44 bytes");
STATIC_ASSERT(offsetof(JfgTrackbeamBeamSetup, beam_length) == 0x26, "JfgTrackbeamBeamSetup.beam_length offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackbeamBeamSetup, is_alt_type) == 0x2A, "JfgTrackbeamBeamSetup.is_alt_type offset mismatch");
#endif

/* Trackbeam object state block (obj->state_ptr). */
typedef struct JfgTrackbeamState {
    Wave5ModsSmallJfgRenderObject *beam_obj;  /* 0x00 */
} JfgTrackbeamState;

/* Shrinkbeam state slice referenced by trackbeamControl and shrinkbeamSoundUpdate. */
typedef struct JfgShrinkbeamState {
    u8 reserved_00[0xA78];      /* 0x000..0xA77 */
    s16 length_a78;             /* 0xA78 */
    s16 target_length_a7a;      /* 0xA7A */
    u8 reserved_a7c;            /* 0xA7C */
    s8 active_a7d;              /* 0xA7D */
} JfgShrinkbeamState;

STATIC_ASSERT(offsetof(JfgShrinkbeamState, length_a78) == 0xA78, "JfgShrinkbeamState.length_a78 offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkbeamState, target_length_a7a) == 0xA7A, "JfgShrinkbeamState.target_length_a7a offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkbeamState, active_a7d) == 0xA7D, "JfgShrinkbeamState.active_a7d offset mismatch");

/* Camera list entry returned by camGetListPtr (0x4C bytes per camera). */
typedef struct JfgShrinkbeamCamEntry {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
} JfgShrinkbeamCamEntry;

STATIC_ASSERT(sizeof(JfgShrinkbeamCamEntry) == 0x4C, "JfgShrinkbeamCamEntry must be 76 bytes");
STATIC_ASSERT(offsetof(JfgShrinkbeamCamEntry, pos) == 0x0C, "JfgShrinkbeamCamEntry.pos offset mismatch");

/* ROM periodic spawn entry inside an explosion definition (0x22 bytes). */
typedef struct JfgExpPeriodicRomEntry {
    s16 type_id;                /* 0x00 */
    s8 size_flags_hi;           /* 0x02 */
    s8 size_flags_lo;           /* 0x03 */
    u8 reserved_04[0x1E];       /* 0x04..0x21 */
} JfgExpPeriodicRomEntry;

STATIC_ASSERT(sizeof(JfgExpPeriodicRomEntry) == 0x22, "JfgExpPeriodicRomEntry must be 34 bytes");

/* ROM timed spawn entry inside an explosion definition (0x1C bytes). */
typedef struct JfgExpTimedRomEntry {
    s16 type_id;                /* 0x00 */
    s8 size_flags_hi;           /* 0x02 */
    s8 size_flags_lo;           /* 0x03 */
    u8 reserved_04[0x18];       /* 0x04..0x1B */
} JfgExpTimedRomEntry;

STATIC_ASSERT(sizeof(JfgExpTimedRomEntry) == 0x1C, "JfgExpTimedRomEntry must be 28 bytes");

/* ROM explosion type definition header relocated in-place by objInitExplosions. */
typedef struct JfgExpRomDef {
    s16 type_id;                /* 0x00 */
    s8 size_flags_hi;           /* 0x02 */
    s8 size_flags_lo;           /* 0x03 */
    u8 reserved_04[0x08];       /* 0x04..0x0B */
    u32 reloc_offsets[8];       /* 0x0C..0x2B (periodic_spawns at [3], timed_spawns at [7]) */
    u8 reserved_2C[0x05];       /* 0x2C..0x30 */
    u8 periodic_spawn_count;    /* 0x31 */
    u8 timed_spawn_count;       /* 0x32 */
    u8 reserved_33[0x25];       /* 0x33..0x57 */
} JfgExpRomDef;

STATIC_ASSERT(offsetof(JfgExpRomDef, reloc_offsets) == 0x0C, "JfgExpRomDef.reloc_offsets offset mismatch");
STATIC_ASSERT(offsetof(JfgExpRomDef, periodic_spawn_count) == 0x31, "JfgExpRomDef.periodic_spawn_count offset mismatch");
STATIC_ASSERT(offsetof(JfgExpRomDef, timed_spawn_count) == 0x32, "JfgExpRomDef.timed_spawn_count offset mismatch");
STATIC_ASSERT(sizeof(JfgExpRomDef) == 0x58, "JfgExpRomDef must be 88 bytes");

/* 16-byte shockwave triangle UV entry starting at swpolygons (0x800F2D58). */
typedef struct JfgShockwaveTriEntry {
    u8 flags;                   /* 0x00 */
    u8 v_indices[3];            /* 0x01..0x03 */
    s16 u0;                     /* 0x04 */
    s16 v0;                     /* 0x06 */
    s16 u1;                     /* 0x08 */
    s16 v1;                     /* 0x0A */
    s16 u2;                     /* 0x0C */
    s16 v2;                     /* 0x0E */
} JfgShockwaveTriEntry;

STATIC_ASSERT(sizeof(JfgShockwaveTriEntry) == 0x10, "JfgShockwaveTriEntry must be 16 bytes");

/* WindowFX setup descriptor passed to windowfxInit. */
typedef struct JfgWindowfxDef {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    u8 path_id;                 /* 0x10 */
    u8 param_11;                /* 0x11 */
} JfgWindowfxDef;

STATIC_ASSERT(offsetof(JfgWindowfxDef, rot_x) == 0x0A, "JfgWindowfxDef.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowfxDef, path_id) == 0x10, "JfgWindowfxDef.path_id offset mismatch");

/* WindowFX runtime state (obj->state_ptr). */
typedef struct JfgWindowfxState {
    s16 *vtx_bufs[2];           /* 0x00..0x07 */
    s8 initialized;             /* 0x08 */
    u8 path_id;                 /* 0x09 */
    u8 param_0A;                /* 0x0A */
} JfgWindowfxState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWindowfxState, initialized) == 0x08, "JfgWindowfxState.initialized offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowfxState, path_id) == 0x09, "JfgWindowfxState.path_id offset mismatch");
#endif

/* Minimal model header slice read by windowfxInit. */
typedef struct JfgWindowfxModel {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    s16 num_verts;              /* 0x12 */
    u8 reserved_14[0x08];       /* 0x14..0x1B */
    s16 *verts;                 /* 0x1C */
} JfgWindowfxModel;

STATIC_ASSERT(offsetof(JfgWindowfxModel, num_verts) == 0x12, "JfgWindowfxModel.num_verts offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWindowfxModel, verts) == 0x1C, "JfgWindowfxModel.verts offset mismatch");
#endif

/* Model slot entry in obj->link_6C[obj->model_idx]. */
typedef struct JfgWindowfxModelRef {
    JfgWindowfxModel *model;    /* 0x00 */
} JfgWindowfxModelRef;

/* Animpath entry referenced by windowfxControl. */
typedef struct JfgWindowfxAnimPath {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    Wave5ModsSmallJfgRenderObject *target_obj;/* 0x08 */
    u8 reserved_0C[0x0A];       /* 0x0C..0x15 */
    u8 flags_16;                /* 0x16 */
} JfgWindowfxAnimPath;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWindowfxAnimPath, target_obj) == 0x08, "JfgWindowfxAnimPath.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowfxAnimPath, flags_16) == 0x16, "JfgWindowfxAnimPath.flags_16 offset mismatch");
#endif

/* Light descriptor slice returned by lightGetStrongestEffect in windowfxControl. */
typedef struct JfgWindowfxLight {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    Vec3f pos;                  /* 0x18..0x23 */
    f32 strength;               /* 0x24 */
    u8 reserved_28[0x1C];       /* 0x28..0x43 */
    f32 intensity;              /* 0x44 */
} JfgWindowfxLight;

STATIC_ASSERT(offsetof(JfgWindowfxLight, pos) == 0x18, "JfgWindowfxLight.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowfxLight, strength) == 0x24, "JfgWindowfxLight.strength offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowfxLight, intensity) == 0x44, "JfgWindowfxLight.intensity offset mismatch");

/* Fire explosion state block (obj->state_ptr). */
typedef struct JfgFireExplosionState {
    s8 burst_count;             /* 0x00 */
    u8 mode;                    /* 0x01 */
    s8 ring_timer;              /* 0x02 */
    u8 sub_type;                /* 0x03 */
    s16 rot_x;                  /* 0x04 */
    s16 rot_y;                  /* 0x06 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    s8 param_0C;                /* 0x0C */
    s8 has_dir;                 /* 0x0D */
    u8 reserved_0E[0x02];       /* 0x0E..0x0F */
    s32 param_10;               /* 0x10 */
} JfgFireExplosionState;

STATIC_ASSERT(offsetof(JfgFireExplosionState, rot_x) == 0x04, "JfgFireExplosionState.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFireExplosionState, has_dir) == 0x0D, "JfgFireExplosionState.has_dir offset mismatch");
STATIC_ASSERT(offsetof(JfgFireExplosionState, param_10) == 0x10, "JfgFireExplosionState.param_10 offset mismatch");

/* Spark descriptor passed to sparkAdd by fireExplosionControl (0x24 bytes). */
typedef struct JfgSparkSpawnDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 tex_id;                 /* 0x18 */
    u8 lifetime;                /* 0x1A */
    u8 alpha;                   /* 0x1B */
    s32 color_a;                /* 0x1C */
    u32 color_b;                /* 0x20 */
} JfgSparkSpawnDesc;

STATIC_ASSERT(sizeof(JfgSparkSpawnDesc) == 0x24, "JfgSparkSpawnDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgSparkSpawnDesc, pos) == 0x08, "JfgSparkSpawnDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSparkSpawnDesc, tex_id) == 0x18, "JfgSparkSpawnDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSparkSpawnDesc, color_b) == 0x20, "JfgSparkSpawnDesc.color_b offset mismatch");

/* Fireball setup descriptor passed to objSetupObject by fireExplosionControl (0x24 bytes). */
typedef struct JfgFireballSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 yaw;                    /* 0x0A */
    s16 pitch;                  /* 0x0C */
    s16 param_0E;               /* 0x0E */
    f32 scale_10;               /* 0x10 */
    f32 speed_14;               /* 0x14 */
    f32 param_18;               /* 0x18 */
    s8 param_1C;                /* 0x1C */
    u8 reserved_1D[3];          /* 0x1D..0x1F */
    s32 param_20;               /* 0x20 */
} JfgFireballSetup;

STATIC_ASSERT(sizeof(JfgFireballSetup) == 0x24, "JfgFireballSetup must be 36 bytes");
STATIC_ASSERT(offsetof(JfgFireballSetup, param_18) == 0x18, "JfgFireballSetup.param_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgFireballSetup, param_20) == 0x20, "JfgFireballSetup.param_20 offset mismatch");

/* Smoking fire setup descriptor passed to objSetupObject and smokingfireInit (0x0C bytes). */
typedef struct JfgSmokeSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 scale_byte;              /* 0x0A */
    s8 pitch_byte;              /* 0x0B */
} JfgSmokeSetup;

STATIC_ASSERT(sizeof(JfgSmokeSetup) == 0x0C, "JfgSmokeSetup must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSmokeSetup, scale_byte) == 0x0A, "JfgSmokeSetup.scale_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgSmokeSetup, pitch_byte) == 0x0B, "JfgSmokeSetup.pitch_byte offset mismatch");

/* Fire ring setup descriptor passed to objSetupObject and fireringInit (0x14 bytes). */
typedef struct JfgFireRingSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 duration;               /* 0x0E */
    f32 target_scale;           /* 0x10 */
} JfgFireRingSetup;

STATIC_ASSERT(sizeof(JfgFireRingSetup) == 0x14, "JfgFireRingSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgFireRingSetup, duration) == 0x0E, "JfgFireRingSetup.duration offset mismatch");
STATIC_ASSERT(offsetof(JfgFireRingSetup, target_scale) == 0x10, "JfgFireRingSetup.target_scale offset mismatch");

/* Object light descriptor passed to addObjectLight by smokingfireInit (0x18 bytes). */
typedef struct JfgSmokingFireLightDesc {
    s8 type;                    /* 0x00 */
    s8 flags;                   /* 0x01 */
    s8 mode;                    /* 0x02 */
    s8 param_03;                /* 0x03 */
    s16 offset_x;               /* 0x04 */
    s16 offset_y;               /* 0x06 */
    s16 offset_z;               /* 0x08 */
    s16 joint_idx;              /* 0x0A */
    s16 radius;                 /* 0x0C */
    s16 cylinder_height;        /* 0x0E */
    u8 r;                       /* 0x10 */
    u8 g;                       /* 0x11 */
    u8 b;                       /* 0x12 */
    u8 intensity;               /* 0x13 */
    s16 colour_cycle_id;        /* 0x14 */
    s8 falloff_mode;            /* 0x16 */
    s8 id;                      /* 0x17 */
} JfgSmokingFireLightDesc;

STATIC_ASSERT(sizeof(JfgSmokingFireLightDesc) == 0x18, "JfgSmokingFireLightDesc must be 24 bytes");

/* Smoking fire object with inline light handle, timer, and alpha at +0x88..+0x8F. */
typedef struct JfgSmokingFireObj {
    Wave5ModsSmallJfgRenderObject base;       /* 0x00..0x87 */
    OpaquePtr obj_light;        /* 0x88 */
    s16 timer;                  /* 0x8C */
    s16 alpha;                  /* 0x8E */
} JfgSmokingFireObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmokingFireObj, obj_light) == 0x88, "JfgSmokingFireObj.obj_light offset mismatch");
STATIC_ASSERT(offsetof(JfgSmokingFireObj, timer) == 0x8C, "JfgSmokingFireObj.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSmokingFireObj, alpha) == 0x8E, "JfgSmokingFireObj.alpha offset mismatch");
#endif

/* Fire ring object with inline scale rate, timer, and alpha at +0x88..+0x8F. */
typedef struct JfgFireRingObj {
    Wave5ModsSmallJfgRenderObject base;       /* 0x00..0x87 */
    f32 scale_rate;             /* 0x88 */
    s16 timer;                  /* 0x8C */
    s16 alpha;                  /* 0x8E */
} JfgFireRingObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFireRingObj, scale_rate) == 0x88, "JfgFireRingObj.scale_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgFireRingObj, timer) == 0x8C, "JfgFireRingObj.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgFireRingObj, alpha) == 0x8E, "JfgFireRingObj.alpha offset mismatch");
#endif

/* Shard cluster setup descriptor passed to shardClusterInit. */
typedef struct JfgShardClusterDef {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 part_min;                /* 0x0A */
    u8 part_max;                /* 0x0B */
    f32 param_0C;               /* 0x0C */
    Wave5ModsSmallJfgRenderObject *src_obj;   /* 0x10 */
} JfgShardClusterDef;

STATIC_ASSERT(offsetof(JfgShardClusterDef, part_min) == 0x0A, "JfgShardClusterDef.part_min offset mismatch");
STATIC_ASSERT(offsetof(JfgShardClusterDef, param_0C) == 0x0C, "JfgShardClusterDef.param_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgShardClusterDef, src_obj) == 0x10, "JfgShardClusterDef.src_obj offset mismatch");

/* Model batch descriptor read by shardClusterInit (0x10 bytes). */
typedef struct JfgShardModelBatch {
    u8 tex_idx;                 /* 0x00 */
    s8 part_id;                 /* 0x01 */
    u8 reserved_02[0x06];       /* 0x02..0x07 */
    s16 tri_start;              /* 0x08 */
    u8 reserved_0A[0x02];       /* 0x0A..0x0B */
    s32 flags;                  /* 0x0C */
} JfgShardModelBatch;

STATIC_ASSERT(sizeof(JfgShardModelBatch) == 0x10, "JfgShardModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgShardModelBatch, part_id) == 0x01, "JfgShardModelBatch.part_id offset mismatch");
STATIC_ASSERT(offsetof(JfgShardModelBatch, tri_start) == 0x08, "JfgShardModelBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgShardModelBatch, flags) == 0x0C, "JfgShardModelBatch.flags offset mismatch");

/* Model header slice read by shardClusterInit. */
typedef struct JfgShardModel {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 num_batches;            /* 0x16 */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    JfgShardModelBatch *batches;/* 0x24 */
} JfgShardModel;

STATIC_ASSERT(offsetof(JfgShardModel, num_batches) == 0x16, "JfgShardModel.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShardModel, batches) == 0x24, "JfgShardModel.batches offset mismatch");
#endif

/* Model slot entry in src_obj->link_6C[src_obj->model_idx]. */
typedef struct JfgShardModelRef {
    JfgShardModel *model;       /* 0x00 */
} JfgShardModelRef;

/* Individual shard record (0x2C bytes) allocated by shardClusterInit. */
typedef struct JfgShardEntry {
    s32 x;                      /* 0x00 */
    s32 y;                      /* 0x04 */
    s32 z;                      /* 0x08 */
    u8 reserved_0C[0x20];       /* 0x0C..0x2B */
} JfgShardEntry;

STATIC_ASSERT(sizeof(JfgShardEntry) == 0x2C, "JfgShardEntry must be 44 bytes");

/* Shard cluster state block (obj->state_ptr). */
typedef struct JfgShardClusterState {
    JfgShardEntry *shards;      /* 0x00 */
    OpaquePtr tris;             /* 0x04 */
    OpaquePtr verts;            /* 0x08 */
    s32 shard_count;            /* 0x0C */
    Wave5ModsSmallJfgRenderObject *src_obj;   /* 0x10 */
    s32 param_14;               /* 0x14 */
    u16 total_tris;             /* 0x18 */
    s16 timer;                  /* 0x1A */
    u8 reserved_1C[0x04];       /* 0x1C..0x1F */
    f32 center_x;               /* 0x20 */
    f32 center_y;               /* 0x24 */
    f32 center_z;               /* 0x28 */
} JfgShardClusterState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShardClusterState, shard_count) == 0x0C, "JfgShardClusterState.shard_count offset mismatch");
STATIC_ASSERT(offsetof(JfgShardClusterState, param_14) == 0x14, "JfgShardClusterState.param_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgShardClusterState, total_tris) == 0x18, "JfgShardClusterState.total_tris offset mismatch");
STATIC_ASSERT(offsetof(JfgShardClusterState, center_x) == 0x20, "JfgShardClusterState.center_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShardClusterState, center_z) == 0x28, "JfgShardClusterState.center_z offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h signatures. */
static inline s32 jfgB09F32ToBits(f32 val) {
    union {
        f32 f;
        s32 i;
    } u;
    u.f = val;
    return u.i;
}

static inline void jfgB09PlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(sfx_id, jfgB09F32ToBits(pos.x), pos.y, jfgB09F32ToBits(pos.z), flags, handle_out);
}

static inline void jfgB09SetSfxXYZ(s32 handle, Vec3f pos) {
    /* TODO: binary passes s32 handle in $a0; game_api.h types amSndSetXYZ(OpaquePtr, f32, f32, f32). */
    amSndSetXYZ((OpaquePtr)(intptr_t)handle, pos.x, pos.y, pos.z);
}

static inline JfgExpRomDef *jfgB09GetExpDefAt(s32 *type_data_base, s32 byte_offset) {
    OpaquePtr base_opaque = type_data_base;
    BytePtr base = base_opaque;
    OpaquePtr entry_opaque = base + byte_offset;
    return entry_opaque;
}

static inline void jfgB09RelocateExpDef(JfgExpRomDef *def, JfgExpPeriodicRomEntry **out_periodic, JfgExpTimedRomEntry **out_timed) {
    OpaquePtr def_opaque = def;
    BytePtr base = def_opaque;
    u32 periodic_off = def->reloc_offsets[3];
    u32 timed_off = def->reloc_offsets[7];
    s32 i;

    for (i = 0; i < 8; i++) {
        def->reloc_offsets[i] = (u32)(uintptr_t)(base + def->reloc_offsets[i]);
    }

    *out_periodic = (OpaquePtr)(base + periodic_off);
    *out_timed = (OpaquePtr)(base + timed_off);
}

static inline JfgShockwaveTriEntry *jfgB09GetShockwaveTris(void) {
    OpaquePtr raw = &swpolygons;
    return raw;
}

static inline OpaquePtr jfgB09AddObjectLight(OpaquePtr obj_raw, OpaquePtr desc_raw) {
    return addObjectLight((s32)(intptr_t)obj_raw, desc_raw);
}

static inline void jfgB09ShardClusterStep1(
    s32 *shard_count_ptr,
    OpaquePtr obj_raw,
    OpaquePtr src_obj_raw,
    s32 mode,
    s32 param4,
    s32 part_min,
    s32 part_max
) {
    /* TODO: binary passes &state->shard_count in $a0; game_api.h types BytePtr *. */
    BytePtr *count_slot = (BytePtr *)(OpaquePtr)shard_count_ptr;
    shardclusterdestroy_step_1(count_slot, obj_raw, src_obj_raw, mode, param4, part_min, part_max);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B09_H */
