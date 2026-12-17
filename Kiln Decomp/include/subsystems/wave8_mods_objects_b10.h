#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B10_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B10_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_16_ext.c and
 * src/game/modules/objects/mod_objects_16_helpers.c
 * (batch wave8_mods_objects_b10).
 */

/* N64 KSEG0 -> Segment-0 wrap offset (0x80xxxxxx + 0x80000000 == 0x00xxxxxx on 32-bit N64). */
#define JFG_B10_KSEG0_WRAP_BASE         0x80000000U

/* F3D / Rareware Gfx display-list command opcodes used by mineDraw. */
#define JFG_B10_GFX_CMD_TEXTURE_NULL    0x02000050U
#define JFG_B10_GFX_CMD_DL              0x06000000U
#define JFG_B10_GFX_CMD_MODELDL         0xBF000000U
#define JFG_B10_GFX_CMD_SETENVCOLOR     0xFA000000U
#define JFG_B10_GFX_CMD_SETPRIMCOLOR    0xFB000000U

/* Mine rendering constants. */
#define JFG_MINE_DESTRUCT_TYPE          2
#define JFG_MINE_DESTRUCT_TIMER         2
#define JFG_MINE_MODE_ALT_A             2
#define JFG_MINE_MODE_ALT_B             5
#define JFG_MINE_TIMER_LIMIT            0x80
#define JFG_MINE_ALPHA_CAP              0x40
#define JFG_MINE_TIMER_DIVISOR          127.0f
#define JFG_MINE_RING_SCALE_NUM         80.0f
#define JFG_MINE_RING_ORTHO_YAW         0x4000
#define JFG_MINE_RING_PITCH_OFFSET      (-0x8000)

/* Shared object / hitbox flags and setup constants. */
#define JFG_B10_OBJ_FLAG_HIDDEN         0x0400
#define JFG_B10_HIT_FLAG_ACTIVE         0x0001U
#define JFG_B10_HIT_DEFAULT_FLAGS       0x0011U
#define JFG_B10_TARGET_OPEN_MAX         0x0100
#define JFG_B10_MULTIPTARGET_PITCH_BASE (-0x4000)
#define JFG_B10_MULTIPTARGET_DESTROY_SFX 0x13

/* Night-vision pad constants. */
#define JFG_NVPAD_BTN_ACTIVATE          0x8000U
#define JFG_NVPAD_ITEM_NIGHT_VISION     0x16
#define JFG_NVPAD_MODE_IDLE             0U
#define JFG_NVPAD_MODE_ENABLE           1U
#define JFG_NVPAD_MODE_DISABLE          2U
#define JFG_NVPAD_MODE_WAIT_CAM         3U
#define JFG_NVPAD_TRANSITION_TICKS      0x3C
#define JFG_NVPAD_SFX_TOGGLE            0x1EF
#define JFG_NVPAD_TRACK_FADE_MAX        0xFF

/* Region particle emitter constants. */
#define JFG_REGION_PARTICLE_COUNT       20
#define JFG_REGION_OBJ_TYPE_CHILD       0xC3
#define JFG_REGION_SPR_FLAGS            7
#define JFG_REGION_SFX_ENTER            0x210U
#define JFG_REGION_SFX_EXIT             0x211U
#define JFG_REGION_HIT_RADIUS_SCALE     96.0f
#define JFG_REGION_DRAW_Y_OFFSET        8.0f
#define JFG_REGION_SPR_SCALE_AMP        0.125f
#define JFG_REGION_LIGHT_MAX            255.0f

/* Robot target / collectable constants. */
#define JFG_OBJ_TYPE_ROBOT_TARGET_2     2
#define JFG_ROBOT_TARGET_SFX_DESTROY    0x22
#define JFG_ROBOT_COLLECT_ALPHA_INIT    0xFF

/* Camera header prefix read by mineDraw. */
typedef struct JfgB10Camera {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
} JfgB10Camera;

STATIC_ASSERT(sizeof(JfgB10Camera) == 6, "JfgB10Camera must be 6 bytes");

/* Transform layout passed on the stack to camPushModelMtx(). */
typedef struct JfgB10Transform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgB10Transform;

STATIC_ASSERT(sizeof(JfgB10Transform) == 0x18, "JfgB10Transform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgB10Transform, scale) == 0x08, "JfgB10Transform.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Transform, pos) == 0x0C, "JfgB10Transform.pos offset mismatch");

/* Sprite descriptor layout passed to camDoSprite(). */
typedef struct JfgB10SpriteObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} JfgB10SpriteObj;

STATIC_ASSERT(offsetof(JfgB10SpriteObj, scale) == 0x08, "JfgB10SpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgB10SpriteObj, pos) == 0x0C, "JfgB10SpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB10SpriteObj, sprite_param) == 0x28, "JfgB10SpriteObj.sprite_param offset mismatch");

/* Spark descriptor passed to sparkAdd() (36 bytes). */
typedef struct JfgB10SparkSpawnDesc {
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
} JfgB10SparkSpawnDesc;

STATIC_ASSERT(sizeof(JfgB10SparkSpawnDesc) == 0x24, "JfgB10SparkSpawnDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgB10SparkSpawnDesc, pos) == 0x08, "JfgB10SparkSpawnDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB10SparkSpawnDesc, tex_id) == 0x18, "JfgB10SparkSpawnDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgB10SparkSpawnDesc, color_b) == 0x20, "JfgB10SparkSpawnDesc.color_b offset mismatch");

/* Object hitbox fields read and updated by targets. */
typedef struct JfgB10Hitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    u16 flags_0A;               /* 0x0A */
} JfgB10Hitbox;

STATIC_ASSERT(offsetof(JfgB10Hitbox, health_06) == 0x06, "JfgB10Hitbox.health_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Hitbox, flags_0A) == 0x0A, "JfgB10Hitbox.flags_0A offset mismatch");

/* Incoming damage descriptor referenced via obj->damage_source (at +0x5C). */
typedef struct JfgB10DamageSource {
    u8 reserved_00[0x130];      /* 0x00..0x12F */
    s16 damage_130;             /* 0x130 */
} JfgB10DamageSource;

STATIC_ASSERT(offsetof(JfgB10DamageSource, damage_130) == 0x130, "JfgB10DamageSource.damage_130 offset mismatch");

/* Object definition header referenced via obj->def (at +0x40). */
typedef struct JfgB10ObjDef {
    f32 base_scale;             /* 0x00 */
    u8 reserved_04[0xA8];       /* 0x04..0xAB */
    s32 *sprites_AC;            /* 0xAC */
} JfgB10ObjDef;

STATIC_ASSERT(offsetof(JfgB10ObjDef, base_scale) == 0x00, "JfgB10ObjDef.base_scale offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB10ObjDef, sprites_AC) == 0xAC, "JfgB10ObjDef.sprites_AC offset mismatch");
#endif

/* Player runtime state accessed by nightvisionpadControl and robottargetControl. */
typedef struct JfgB10PlayerState {
    s8 player_idx;              /* 0x00 */
    s8 character_id;            /* 0x01 */
    u8 reserved_02[0x10B];      /* 0x02..0x10C */
    u8 robot_mode_10D;          /* 0x10D */
    u8 reserved_10E[0x4B2];      /* 0x10E..0x5BF */
    OpaquePtr cutcamera_obj;    /* 0x5C0 */
} JfgB10PlayerState;

STATIC_ASSERT(offsetof(JfgB10PlayerState, robot_mode_10D) == 0x10D, "JfgB10PlayerState.robot_mode_10D offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB10PlayerState, cutcamera_obj) == 0x5C0, "JfgB10PlayerState.cutcamera_obj offset mismatch");
#endif

/* Mine ring model & part slot structures. */
typedef struct JfgB10MineModel {
    u8 reserved_00[0x78];       /* 0x00..0x77 */
    u32 dl_addr_78;             /* 0x78 */
} JfgB10MineModel;

STATIC_ASSERT(offsetof(JfgB10MineModel, dl_addr_78) == 0x78, "JfgB10MineModel.dl_addr_78 offset mismatch");

typedef struct JfgB10MinePartSlot {
    JfgB10MineModel *model;     /* 0x00 */
    u32 vtx_addr_04;            /* 0x04 */
    u8 reserved_08[0x84];       /* 0x08..0x8B */
    s16 scale_ref_8C;           /* 0x8C */
} JfgB10MinePartSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB10MinePartSlot, vtx_addr_04) == 0x04, "JfgB10MinePartSlot.vtx_addr_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgB10MinePartSlot, scale_ref_8C) == 0x8C, "JfgB10MinePartSlot.scale_ref_8C offset mismatch");
#endif

typedef struct JfgB10MineState {
    u8 type_00;                 /* 0x00 */
    u8 mode_01;                 /* 0x01 */
    u8 reserved_02[0x03];       /* 0x02..0x04 */
    u8 timer_05;                /* 0x05 */
    u8 reserved_06[0x42];       /* 0x06..0x47 */
    Mtx44 mtx_48;               /* 0x48..0x87 */
} JfgB10MineState;

STATIC_ASSERT(offsetof(JfgB10MineState, timer_05) == 0x05, "JfgB10MineState.timer_05 offset mismatch");
STATIC_ASSERT(offsetof(JfgB10MineState, mtx_48) == 0x48, "JfgB10MineState.mtx_48 offset mismatch");

/* Target / multiptarget state & setup descriptors. */
typedef struct JfgB10TargetState {
    s16 delay_ticks;            /* 0x00 */
    s16 active_ticks;           /* 0x02 */
    s16 open_progress;          /* 0x04 */
    s16 health;                 /* 0x06 */
} JfgB10TargetState;

STATIC_ASSERT(sizeof(JfgB10TargetState) == 8, "JfgB10TargetState must be 8 bytes");

typedef struct JfgB10TargetSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 delay_pct_0A;           /* 0x0A */
    s16 active_pct_0C;          /* 0x0C */
    u8 rot_x_0E;                /* 0x0E */
    u8 rot_zy_0F;               /* 0x0F */
    u8 health_10;               /* 0x10 */
    u8 score_11;                /* 0x11 */
    s16 scale_12;               /* 0x12 */
} JfgB10TargetSetup;

STATIC_ASSERT(offsetof(JfgB10TargetSetup, delay_pct_0A) == 0x0A, "JfgB10TargetSetup.delay_pct_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB10TargetSetup, scale_12) == 0x12, "JfgB10TargetSetup.scale_12 offset mismatch");

/* Night-vision pad state & setup descriptors. */
typedef struct JfgB10NvPadState {
    f32 radius_sq;              /* 0x00 */
    f32 min_y;                  /* 0x04 */
    f32 max_y;                  /* 0x08 */
    u8 on_cutcam_id;            /* 0x0C */
    u8 off_cutcam_id;           /* 0x0D */
    u8 mode;                    /* 0x0E */
    s8 timer;                   /* 0x0F */
} JfgB10NvPadState;

STATIC_ASSERT(sizeof(JfgB10NvPadState) == 0x10, "JfgB10NvPadState must be 16 bytes");

typedef struct JfgB10NvPadSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u16 radius_0A;              /* 0x0A */
    s8 min_y_off_0C;            /* 0x0C */
    s8 max_y_off_0D;            /* 0x0D */
    u8 on_cutcam_0E;            /* 0x0E */
    u8 off_cutcam_0F;           /* 0x0F */
} JfgB10NvPadSetup;

STATIC_ASSERT(offsetof(JfgB10NvPadSetup, radius_0A) == 0x0A, "JfgB10NvPadSetup.radius_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB10NvPadSetup, off_cutcam_0F) == 0x0F, "JfgB10NvPadSetup.off_cutcam_0F offset mismatch");

/* Region color table entry, child object, particle entry, state, and setup descriptors. */
typedef struct JfgB10RegionColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgB10RegionColor;

STATIC_ASSERT(sizeof(JfgB10RegionColor) == 4, "JfgB10RegionColor must be 4 bytes");

typedef struct JfgB10RegionParticle {
    s16 angle_00;               /* 0x00 */
    s16 phase_02;               /* 0x02 */
    s16 speed_04;               /* 0x04 */
    s16 phase_step_06;          /* 0x06 */
    f32 radius_mul_08;          /* 0x08 */
    s8 sprite_phase_0C;         /* 0x0C */
    s8 sprite_phase_step_0D;    /* 0x0D */
    s8 rot_phase_0E;            /* 0x0E */
    s8 rot_phase_step_0F;       /* 0x0F */
} JfgB10RegionParticle;

STATIC_ASSERT(sizeof(JfgB10RegionParticle) == 0x10, "JfgB10RegionParticle must be 16 bytes");

typedef struct JfgB10RegionChildState {
    u8 reserved_00[0xB8];       /* 0x00..0xB7 */
    f32 alpha_B8;               /* 0xB8 */
    f32 alpha_BC;               /* 0xBC */
} JfgB10RegionChildState;

STATIC_ASSERT(offsetof(JfgB10RegionChildState, alpha_B8) == 0xB8, "JfgB10RegionChildState.alpha_B8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionChildState, alpha_BC) == 0xBC, "JfgB10RegionChildState.alpha_BC offset mismatch");

typedef struct JfgB10RegionChildObject {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    OpaquePtr setup;            /* 0x3C */
    u8 reserved_40[0x28];       /* 0x40..0x67 */
    JfgB10RegionChildState *state; /* 0x68 */
} JfgB10RegionChildObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB10RegionChildObject, setup) == 0x3C, "JfgB10RegionChildObject.setup offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionChildObject, state) == 0x68, "JfgB10RegionChildObject.state offset mismatch");
#endif

typedef struct JfgB10RegionState {
    s16 max_spread;             /* 0x00 */
    s16 y_scale;                /* 0x02 */
    s16 min_spread;             /* 0x04 */
    s16 region_width_06;               /* 0x06 */
    s16 region_height_08;               /* 0x08 */
    s16 hit_radius_0A;          /* 0x0A */
    u8 color_r;                 /* 0x0C */
    u8 color_g;                 /* 0x0D */
    u8 color_b;                 /* 0x0E */
    u8 intensity;               /* 0x0F */
    JfgB10RegionChildObject *child_obj; /* 0x10 */
    JfgB10RegionParticle particles[JFG_REGION_PARTICLE_COUNT]; /* 0x14..0x153 */
    u8 player_inside;           /* 0x154 */
} JfgB10RegionState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB10RegionState, child_obj) == 0x10, "JfgB10RegionState.child_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionState, particles) == 0x14, "JfgB10RegionState.particles offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionState, player_inside) == 0x154, "JfgB10RegionState.player_inside offset mismatch");
#endif

typedef struct JfgB10RegionSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 color_idx_0A;            /* 0x0A */
    u8 max_spread_0B;           /* 0x0B */
    u8 y_scale_0C;              /* 0x0C */
    u8 min_spread_0D;           /* 0x0D */
    u8 rot_x_0E;                /* 0x0E */
    u8 rot_y_0F;                /* 0x0F */
    u8 width_units_10;                /* 0x10 */
    u8 height_units_11;                /* 0x11 */
    u8 hit_radius_12;           /* 0x12 */
    u8 particle_size_13;        /* 0x13 */
    u8 child_14;                /* 0x14 */
    u8 child_15;                /* 0x15 */
    u8 child_16;                /* 0x16 */
    u8 child_17;                /* 0x17 */
} JfgB10RegionSetup;

STATIC_ASSERT(offsetof(JfgB10RegionSetup, color_idx_0A) == 0x0A, "JfgB10RegionSetup.color_idx_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionSetup, child_17) == 0x17, "JfgB10RegionSetup.child_17 offset mismatch");

/* Setup struct passed on the stack to objSetupObject() by regionidinit_step_1(). */
typedef struct JfgB10RegionChildSetup {
    s16 type_id;                /* 0x00 */
    s16 flags_02;               /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0A;               /* 0x0A */
    s16 param_0C;               /* 0x0C */
    s16 param_0E;               /* 0x0E */
    s16 param_10;               /* 0x10 */
    s16 param_12;               /* 0x12 */
    u8 param_14;                /* 0x14 */
    u8 param_15;                /* 0x15 */
    u8 color_r;                 /* 0x16 */
    u8 color_g;                 /* 0x17 */
    u8 color_b;                 /* 0x18 */
    u8 param_19;                /* 0x19 */
    s16 param_1A;               /* 0x1A */
    u8 param_1C;                /* 0x1C */
    u8 param_1D;                /* 0x1D */
    u8 param_1E;                /* 0x1E */
    u8 param_1F;                /* 0x1F */
    s16 rot_y;                  /* 0x20 */
    s16 rot_x;                  /* 0x22 */
} JfgB10RegionChildSetup;

STATIC_ASSERT(sizeof(JfgB10RegionChildSetup) == 0x24, "JfgB10RegionChildSetup must be 36 bytes");
STATIC_ASSERT(offsetof(JfgB10RegionChildSetup, color_r) == 0x16, "JfgB10RegionChildSetup.color_r offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionChildSetup, rot_y) == 0x20, "JfgB10RegionChildSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RegionChildSetup, rot_x) == 0x22, "JfgB10RegionChildSetup.rot_x offset mismatch");

/* Robot target and robot collectable inline state blocks at obj+0x88. */
typedef struct JfgB10RobotTargetState {
    u8 objective_id_00;         /* 0x00 (+0x88) */
    u8 health_01;               /* 0x01 (+0x89) */
    u8 spark_count_02;          /* 0x02 (+0x8A) */
    u8 hide_on_hit_03;          /* 0x03 (+0x8B) */
    u8 anim_cmd_04;             /* 0x04 (+0x8C) */
    u8 anim_arg_05;             /* 0x05 (+0x8D) */
    s16 target_id_06;               /* 0x06 (+0x8E) */
} JfgB10RobotTargetState;

STATIC_ASSERT(sizeof(JfgB10RobotTargetState) == 8, "JfgB10RobotTargetState must be 8 bytes");

typedef struct JfgB10RobotTargetSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 objective_id_0A;         /* 0x0A */
    u8 health_0B;               /* 0x0B */
    u8 spark_count_0C;          /* 0x0C */
    u8 hide_on_hit_0D;          /* 0x0D */
    u8 rot_x_0E;                /* 0x0E */
    u8 rot_y_0F;                /* 0x0F */
    u8 anim_cmd_10;             /* 0x10 */
    u8 anim_arg_11;             /* 0x11 */
} JfgB10RobotTargetSetup;

STATIC_ASSERT(offsetof(JfgB10RobotTargetSetup, objective_id_0A) == 0x0A, "JfgB10RobotTargetSetup.objective_id_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB10RobotTargetSetup, anim_arg_11) == 0x11, "JfgB10RobotTargetSetup.anim_arg_11 offset mismatch");

typedef struct JfgB10RobotCollectableState {
    f32 radius;                 /* 0x00 (+0x88) */
    s16 objective_id;           /* 0x04 (+0x8C) */
    s16 alpha;                  /* 0x06 (+0x8E) */
} JfgB10RobotCollectableState;

STATIC_ASSERT(sizeof(JfgB10RobotCollectableState) == 8, "JfgB10RobotCollectableState must be 8 bytes");

typedef struct JfgB10RobotCollectableSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 objective_id_0A;         /* 0x0A */
    u8 radius_0B;               /* 0x0B */
} JfgB10RobotCollectableSetup;

STATIC_ASSERT(offsetof(JfgB10RobotCollectableSetup, radius_0B) == 0x0B, "JfgB10RobotCollectableSetup.radius_0B offset mismatch");

/* Shared Rareware object layout used across wave8_mods_objects_b10. */
typedef struct JfgB10Object {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 flags_3A;                /* 0x3A */
    u8 reserved_3B;             /* 0x3B */
    OpaquePtr setup;            /* 0x3C */
    JfgB10ObjDef *def;          /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgB10Hitbox *hitbox;       /* 0x4C */
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
    JfgB10DamageSource *damage_source; /* 0x5C */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    OpaquePtr state;            /* 0x68 */
    JfgB10MinePartSlot **part_slots; /* 0x6C */
    u8 reserved_70[0x04];       /* 0x70..0x73 */
    OpaquePtr *light_slot;      /* 0x74 */
    u8 reserved_78[0x10];       /* 0x78..0x87 */
    union {
        s32 score_88;
        struct {
            s32 pad_88;
            s32 alpha_8C;
        } mine;
        JfgB10RobotTargetState robot_target;
        JfgB10RobotCollectableState robot_collect;
    } ext_88;                   /* 0x88..0x8F */
} JfgB10Object;

STATIC_ASSERT(offsetof(JfgB10Object, pos) == 0x0C, "JfgB10Object.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, flags_3A) == 0x3A, "JfgB10Object.flags_3A offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB10Object, setup) == 0x3C, "JfgB10Object.setup offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, def) == 0x40, "JfgB10Object.def offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, obj_type) == 0x48, "JfgB10Object.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, hitbox) == 0x4C, "JfgB10Object.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, damage_source) == 0x5C, "JfgB10Object.damage_source offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, state) == 0x68, "JfgB10Object.state offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, part_slots) == 0x6C, "JfgB10Object.part_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, light_slot) == 0x74, "JfgB10Object.light_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgB10Object, ext_88) == 0x88, "JfgB10Object.ext_88 offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h signatures and global data. */
static inline void jfgB10EmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    cmd++;
    raw = cmd;
    *dl_cursor = raw;
}

static inline u32 jfgB10NullTexAddrU32(void) {
    return (u32)(uintptr_t)&NullTextureOffsets;
}

static inline s32 *jfgB10MtxWords(Mtx44 *mtx) {
    return (s32 *)(OpaquePtr)mtx;
}

static inline s32 *jfgB10WordAsS32Ptr(s32 word) {
    return (s32 *)(intptr_t)word;
}

static inline BytePtr *jfgB10WordAsBytePtrPtr(s32 word) {
    return (BytePtr *)(intptr_t)word;
}

static inline s32 jfgB10TransformWord(JfgB10Transform *xf) {
    return (s32)(intptr_t)xf;
}

static inline f32 *jfgB10ObjAsF32(JfgB10Object *obj) {
    return (f32 *)(OpaquePtr)obj;
}

static inline JfgB10Object *jfgB10PlayerFromWord(s32 word) {
    return (JfgB10Object *)(intptr_t)word;
}

static inline JfgB10Object **jfgB10GetObjList(s32 *start_idx, s32 *end_idx) {
    return (JfgB10Object **)(OpaquePtr)objGetObjList(start_idx, end_idx);
}

static inline JfgB10RegionChildObject *jfgB10RegionChildFromWords(s32 *words) {
    return (JfgB10RegionChildObject *)(OpaquePtr)words;
}

static inline const JfgB10RegionColor *jfgB10RegionColors(void) {
    return (const JfgB10RegionColor *)(const void *)&gMod117_regionidinit_data_1;
}

static inline s32 jfgB10FloatBits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline void jfgB10PlaySndXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(sfx_id, jfgB10FloatBits(pos.x), pos.y, jfgB10FloatBits(pos.z), flags, handle_out);
}

static inline s32 jfgB10HitPlayer(Vec3f pos, f32 radius, OpaquePtr *out_players) {
    return hitPlayer(pos.x, pos.y, pos.z, radius, 0, (s32)(intptr_t)out_players);
}

static inline void jfgB10BuildScaleRpyXyzMtx(const JfgB10Object *obj, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)obj->rot_x);
    f32 cos_r = Cosf((s32)obj->rot_x);
    f32 sin_p = Sinf((u32)(s32)obj->rot_y);
    f32 cos_p = Cosf((s32)obj->rot_y);
    f32 sin_y = Sinf((u32)(s32)obj->rot_z);
    f32 cos_y = Cosf((s32)obj->rot_z);
    f32 scale = obj->scale;

    out_mtx->m[0][0] = (((sin_y * sin_r) * sin_p) + (cos_y * cos_r)) * scale;
    out_mtx->m[0][1] = (sin_y * cos_p) * scale;
    out_mtx->m[0][2] = (((sin_y * cos_r) * sin_p) - (sin_r * cos_y)) * scale;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = (((sin_r * cos_y) * sin_p) - (sin_y * cos_r)) * scale;
    out_mtx->m[1][1] = (cos_y * cos_p) * scale;
    out_mtx->m[1][2] = (((cos_y * cos_r) * sin_p) + (sin_y * sin_r)) * scale;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = (sin_r * cos_p) * scale;
    out_mtx->m[2][1] = (-sin_p) * scale;
    out_mtx->m[2][2] = (cos_p * cos_r) * scale;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = obj->pos.x;
    out_mtx->m[3][1] = obj->pos.y;
    out_mtx->m[3][2] = obj->pos.z;
    out_mtx->m[3][3] = 1.0f;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B10_H */
