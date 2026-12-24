#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B13_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B13_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_7_extra.c and
 * src/game/modules/bosses/mod_bosses_7_helpers.c (batch wave6a_mods_bosses_b13).
 */

/* Rockstorm projectile modes, effect flags, and spawn constants. */
#define JFG_ROCK_MODE_FLY              0
#define JFG_ROCK_MODE_SHATTER          1
#define JFG_ROCK_MODE_EXPLODE          2
#define JFG_ROCK_MODE_IMPACT           3

#define JFG_ROCK_FX_SPARKS             0x01
#define JFG_ROCK_FX_DEBRIS             0x02
#define JFG_ROCK_FX_IMPACT             0x04
#define JFG_ROCK_FX_SHAKE              0x08
#define JFG_ROCK_FX_SND_SHATTER        0x10
#define JFG_ROCK_FX_SND_EXPLODE        0x20

#define JFG_ROCK_POLY_EXCLUDE          0xCE000000U
#define JFG_ROCK_SND_LOOP              0x1C5U
#define JFG_ROCK_SND_SHATTER           0x22U
#define JFG_ROCK_SND_EXPLODE           0x1C6U

#define JFG_ROCK_OBJ_DEBRIS            0x2EE
#define JFG_ROCK_OBJ_IMPACT            0x1CF
#define JFG_ROCK_SPARK_COUNT           6
#define JFG_ROCK_DEBRIS_COUNT          4
#define JFG_ROCK_SPARK_TEX_ID          0x14
#define JFG_ROCK_SPARK_LIFE            0x0A
#define JFG_ROCK_SPARK_ALPHA           0xFFU
#define JFG_ROCK_SPARK_COL_A           (-0x7F01)
#define JFG_ROCK_SPARK_COL_B_DEFAULT   0xFFFFU
#define JFG_ROCK_SPARK_COL_B_RED       0xFF0000FFU
#define JFG_ROCK_SPARK_COL_B_GREEN     0x00FF00FFU
#define JFG_ROCK_DEBRIS_LIFETIME       0x3C
#define JFG_ROCK_DEBRIS_ALPHA          0x64
#define JFG_ROCK_HALF_TURN             0x8000
#define JFG_ROCK_SPREAD_ANGLE          0x1000
#define JFG_ROCK_SHAKE_DECAY_SEC       2.0f
#define JFG_ROCK_PLAYER_TARGET_Y       40.0f
#define JFG_ROCK_MAX_WAYPOINTS         5

/* Mizar beam/death/electro display list and geometry constants. */
#define JFG_MIZAR_KSEG0_WRAP_BASE      0x80000000U
#define JFG_MIZAR_GFX_SETPRIMCOLOR     0xFA000000U
#define JFG_MIZAR_GFX_SETENVCOLOR      0xFB000000U
#define JFG_MIZAR_GFX_RDPPIPESYNC      0xE7000000U
#define JFG_MIZAR_GFX_VTX_BASE         0x04000000U
#define JFG_MIZAR_GFX_TRI2_GLOW        0x05510060U
#define JFG_MIZAR_GFX_TRI_STRIP        0x05F10100U
#define JFG_MIZAR_BEAM_PRIM_COLOR      0xFFFFFFBEU
#define JFG_MIZAR_BEAM_COLOR_WHITE     0xFFFFFFFFU

#define JFG_MIZAR_BEAM_VTX_COUNT       72
#define JFG_MIZAR_BEAM_HALF_VTX        18
#define JFG_MIZAR_BEAM_HALF_BYTES      0xB4
#define JFG_MIZAR_BEAM_STRIP_COUNT     2
#define JFG_MIZAR_BEAM_STEP_COUNT      9
#define JFG_MIZAR_BEAM_TRI_CMD_COUNT   16
#define JFG_MIZAR_BEAM_TRI_PAIR_COUNT  8
#define JFG_MIZAR_BEAM_UV_WRAP_MIN     (-0x800)
#define JFG_MIZAR_BEAM_UV_WRAP_ADD     0x1000
#define JFG_MIZAR_DEATH_RADIUS_AMP     70.0f
#define JFG_MIZAR_DEATH_WIDTH_SCALE    18.0f
#define JFG_MIZAR_ELECTRO_SPR_FLAGS    0x0C
#define JFG_MIZAR_DEATH_PART_TABLE_IDX 4

/* 8-byte RDP/RSP display list command. */
typedef struct JfgMizarGfxCmd {
    u32 word0;
    u32 word1;
} JfgMizarGfxCmd;

STATIC_ASSERT(sizeof(JfgMizarGfxCmd) == 8, "JfgMizarGfxCmd must be 8 bytes");

/* Hitbox block attached at obj->hitbox (0x4C). */
typedef struct JfgMizarHitbox7 {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
    u16 reserved_08;            /* 0x08 */
    u16 flags_0A;               /* 0x0A */
} JfgMizarHitbox7;

STATIC_ASSERT(offsetof(JfgMizarHitbox7, health_06) == 0x06, "JfgMizarHitbox7.health_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHitbox7, flags_0A) == 0x0A, "JfgMizarHitbox7.flags_0A offset mismatch");

/* Object definition slice attached at obj->obj_def (0x40). */
typedef struct JfgMizarObjDef7 {
    u8 reserved_00[0xAC];       /* 0x00..0xAB */
    OpaquePtr *extra_assets;    /* 0xAC */
} JfgMizarObjDef7;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarObjDef7, extra_assets) == 0xAC, "JfgMizarObjDef7.extra_assets offset mismatch");
#endif

/* Model instance slice referenced via obj->child_list_6C[0]. */
typedef struct JfgMizarModelInst7 {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    Vec3f *vertices;            /* 0x70 */
} JfgMizarModelInst7;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarModelInst7, vertices) == 0x70, "JfgMizarModelInst7.vertices offset mismatch");
#endif

/* Shared boss/projectile object layout. */
typedef struct JfgMizarCommonObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x0C];       /* 0x28..0x33 */
    f32 draw_dist;              /* 0x34 */
    u8 reserved_38[0x04];       /* 0x38..0x3B */
    OpaquePtr sub_data;         /* 0x3C */
    JfgMizarObjDef7 *obj_def;   /* 0x40 */
    u8 reserved_44[0x08];       /* 0x44..0x4B */
    JfgMizarHitbox7 *hitbox;    /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state;            /* 0x68 */
    JfgMizarModelInst7 **child_list_6C; /* 0x6C */
    u8 reserved_70[0x14];       /* 0x70..0x83 */
    s32 trigger_mask;           /* 0x84 */
} JfgMizarCommonObj;

STATIC_ASSERT(offsetof(JfgMizarCommonObj, scale) == 0x08, "JfgMizarCommonObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, pos) == 0x0C, "JfgMizarCommonObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, vel) == 0x1C, "JfgMizarCommonObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, draw_dist) == 0x34, "JfgMizarCommonObj.draw_dist offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarCommonObj, sub_data) == 0x3C, "JfgMizarCommonObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, obj_def) == 0x40, "JfgMizarCommonObj.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, hitbox) == 0x4C, "JfgMizarCommonObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, state) == 0x68, "JfgMizarCommonObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, child_list_6C) == 0x6C, "JfgMizarCommonObj.child_list_6C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarCommonObj, trigger_mask) == 0x84, "JfgMizarCommonObj.trigger_mask offset mismatch");
#endif

/* Rockstorm color/intensity parameter block at state->params. */
typedef struct JfgRockstormParams {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    u8 r;                       /* 0x08 */
    u8 g;                       /* 0x09 */
    u8 b;                       /* 0x0A */
    u8 intensity;               /* 0x0B */
} JfgRockstormParams;

STATIC_ASSERT(offsetof(JfgRockstormParams, r) == 0x08, "JfgRockstormParams.r offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormParams, intensity) == 0x0B, "JfgRockstormParams.intensity offset mismatch");

/* Rockstorm projectile state at obj->state (0x68). */
typedef struct JfgRockstormState {
    JfgRockstormParams *params; /* 0x00 */
    Vec3f waypoints[JFG_ROCK_MAX_WAYPOINTS]; /* 0x04..0x3F */
    Vec3f dir;                  /* 0x40..0x4B */
    f32 speed;                  /* 0x4C */
    Vec3f impact_normal;        /* 0x50..0x5B */
    f32 poly_radius;            /* 0x5C */
    f32 timeout_timer;          /* 0x60 */
    u8 reserved_64[0x08];       /* 0x64..0x6B */
    s8 color_r;                 /* 0x6C */
    s8 color_g;                 /* 0x6D */
    s8 color_b;                 /* 0x6E */
    u8 reserved_6F;             /* 0x6F */
    s16 waypoint_idx;           /* 0x70 */
    s16 rot_speed;              /* 0x72 */
    s16 variant;                /* 0x74 */
    s16 mode;                   /* 0x76 */
} JfgRockstormState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRockstormState, waypoints) == 0x04, "JfgRockstormState.waypoints offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, dir) == 0x40, "JfgRockstormState.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, speed) == 0x4C, "JfgRockstormState.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, impact_normal) == 0x50, "JfgRockstormState.impact_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, poly_radius) == 0x5C, "JfgRockstormState.poly_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, timeout_timer) == 0x60, "JfgRockstormState.timeout_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, color_r) == 0x6C, "JfgRockstormState.color_r offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, waypoint_idx) == 0x70, "JfgRockstormState.waypoint_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, rot_speed) == 0x72, "JfgRockstormState.rot_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, variant) == 0x74, "JfgRockstormState.variant offset mismatch");
STATIC_ASSERT(offsetof(JfgRockstormState, mode) == 0x76, "JfgRockstormState.mode offset mismatch");
#endif

/* Spark descriptor passed to sparkAdd() (36 bytes). */
typedef struct JfgRockSparkDesc {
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
} JfgRockSparkDesc;

STATIC_ASSERT(sizeof(JfgRockSparkDesc) == 0x24, "JfgRockSparkDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgRockSparkDesc, pos) == 0x08, "JfgRockSparkDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgRockSparkDesc, tex_id) == 0x18, "JfgRockSparkDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgRockSparkDesc, color_b) == 0x20, "JfgRockSparkDesc.color_b offset mismatch");

/* Debris object setup descriptor passed to objSetupObject() (36 bytes). */
typedef struct JfgRockDebrisSetup {
    s16 type_id;                /* 0x00 */
    s16 flags_02;               /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 yaw;                    /* 0x0A */
    s16 pitch;                  /* 0x0C */
    s16 lifetime;               /* 0x0E */
    f32 scale;                  /* 0x10 */
    f32 speed;                  /* 0x14 */
    f32 gravity;                /* 0x18 */
    s8 alpha;                   /* 0x1C */
    u8 reserved_1D[3];          /* 0x1D..0x1F */
    s32 param_20;               /* 0x20 */
} JfgRockDebrisSetup;

STATIC_ASSERT(sizeof(JfgRockDebrisSetup) == 0x24, "JfgRockDebrisSetup must be 36 bytes");
STATIC_ASSERT(offsetof(JfgRockDebrisSetup, lifetime) == 0x0E, "JfgRockDebrisSetup.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgRockDebrisSetup, scale) == 0x10, "JfgRockDebrisSetup.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgRockDebrisSetup, alpha) == 0x1C, "JfgRockDebrisSetup.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgRockDebrisSetup, param_20) == 0x20, "JfgRockDebrisSetup.param_20 offset mismatch");

/* Mizar impact ring setup descriptor passed to objSetupObject() and mizarImpactInit() (20 bytes). */
typedef struct Wave6aModsBossesJfgMizarImpactSetup {
    s16 type_id;                /* 0x00 */
    s16 flags_02;               /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 damage;                 /* 0x0A */
    f32 start_time;             /* 0x0C */
    f32 end_time;               /* 0x10 */
} Wave6aModsBossesJfgMizarImpactSetup;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarImpactSetup) == 0x14, "JfgMizarImpactSetup must be 20 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactSetup, damage) == 0x0A, "JfgMizarImpactSetup.damage offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactSetup, start_time) == 0x0C, "JfgMizarImpactSetup.start_time offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactSetup, end_time) == 0x10, "JfgMizarImpactSetup.end_time offset mismatch");

/* Mizar impact ring runtime state at obj->state (0x68). */
typedef struct Wave6aModsBossesJfgMizarImpactState {
    s32 sfx_handle;             /* 0x00 */
    f32 timer;                  /* 0x04 */
    f32 start_time;             /* 0x08 */
    f32 end_time;               /* 0x0C */
    f32 expand_speed;           /* 0x10 */
    f32 scale;                  /* 0x14 */
    s32 damage;                 /* 0x18 */
} Wave6aModsBossesJfgMizarImpactState;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarImpactState) == 0x1C, "JfgMizarImpactState must be 28 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactState, start_time) == 0x08, "JfgMizarImpactState.start_time offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactState, expand_speed) == 0x10, "JfgMizarImpactState.expand_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactState, scale) == 0x14, "JfgMizarImpactState.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarImpactState, damage) == 0x18, "JfgMizarImpactState.damage offset mismatch");

/* Track intersection result filled by trackGetIntersect() (40 bytes). */
typedef struct JfgRockTrackHit {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    u8 reserved_10[0x18];       /* 0x10..0x27 */
} JfgRockTrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgRockTrackHit) == 0x28, "JfgRockTrackHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgRockTrackHit, normal) == 0x04, "JfgRockTrackHit.normal offset mismatch");
#endif

/* 10-byte compressed vertex used by Mizar death and electro beam ribbons. */
typedef struct JfgMizarBeamVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    s8 r;                       /* 0x06 */
    s8 g;                       /* 0x07 */
    s8 b;                       /* 0x08 */
    s8 a;                       /* 0x09 */
} JfgMizarBeamVtx;

STATIC_ASSERT(sizeof(JfgMizarBeamVtx) == 0x0A, "JfgMizarBeamVtx must be 10 bytes");

/* 16-byte triangle descriptor used by G_TRI_STRIP commands in Mizar beams. */
typedef struct JfgMizarBeamTriCmd {
    s8 cmd;                     /* 0x00 */
    s8 v0;                      /* 0x01 */
    s8 v1;                      /* 0x02 */
    s8 v2;                      /* 0x03 */
    s16 s0;                     /* 0x04 */
    s16 t0;                     /* 0x06 */
    s16 s1;                     /* 0x08 */
    s16 t1;                     /* 0x0A */
    s16 s2;                     /* 0x0C */
    s16 t2;                     /* 0x0E */
} JfgMizarBeamTriCmd;

STATIC_ASSERT(sizeof(JfgMizarBeamTriCmd) == 0x10, "JfgMizarBeamTriCmd must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMizarBeamTriCmd, t0) == 0x06, "JfgMizarBeamTriCmd.t0 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamTriCmd, t1) == 0x0A, "JfgMizarBeamTriCmd.t1 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamTriCmd, t2) == 0x0E, "JfgMizarBeamTriCmd.t2 offset mismatch");

/* 32-byte pair of triangle commands forming one quad segment along a beam strip. */
typedef struct JfgMizarBeamTriPair {
    JfgMizarBeamTriCmd tri_a;   /* 0x00..0x0F */
    JfgMizarBeamTriCmd tri_b;   /* 0x10..0x1F */
} JfgMizarBeamTriPair;

STATIC_ASSERT(sizeof(JfgMizarBeamTriPair) == 0x20, "JfgMizarBeamTriPair must be 32 bytes");

/* Mizar death-beam setup descriptor passed to mizarDeathInit(). */
typedef struct JfgMizarDeathSetup {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    OpaquePtr target_obj;       /* 0x0C */
    s16 init_angles[2];         /* 0x10..0x13 */
    s16 spin_speeds[2];         /* 0x14..0x17 */
    s16 twist_steps[2];         /* 0x18..0x1B */
    s32 part_idx;               /* 0x1C */
} JfgMizarDeathSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarDeathSetup, target_obj) == 0x0C, "JfgMizarDeathSetup.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDeathSetup, init_angles) == 0x10, "JfgMizarDeathSetup.init_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDeathSetup, spin_speeds) == 0x14, "JfgMizarDeathSetup.spin_speeds offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDeathSetup, twist_steps) == 0x18, "JfgMizarDeathSetup.twist_steps offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDeathSetup, part_idx) == 0x1C, "JfgMizarDeathSetup.part_idx offset mismatch");
#endif

/* 12-byte body-part descriptor entry in gMod068_mizarinit_data_15 table. */
typedef struct JfgMizarPartDef7 {
    s16 waypoint_idx;           /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 mesh_start;             /* 0x04 */
    s16 mesh_end;               /* 0x06 */
    s32 reserved_08;            /* 0x08 */
} JfgMizarPartDef7;

STATIC_ASSERT(sizeof(JfgMizarPartDef7) == 0x0C, "JfgMizarPartDef7 must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMizarPartDef7, mesh_start) == 0x04, "JfgMizarPartDef7.mesh_start offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarPartDef7, mesh_end) == 0x06, "JfgMizarPartDef7.mesh_end offset mismatch");

/* Shared beam state used by mizarDeath* and mizarElectro* (0x6E4 bytes). */
typedef struct JfgMizarBeamState {
    union {
        JfgMizarBeamTriCmd tri_cmds[JFG_MIZAR_BEAM_TRI_CMD_COUNT];
        JfgMizarBeamTriPair tri_pairs[JFG_MIZAR_BEAM_TRI_PAIR_COUNT];
    } tri_data;                 /* 0x000..0x0FF */
    JfgMizarBeamVtx vtx_buffers[JFG_MIZAR_BEAM_STRIP_COUNT][JFG_MIZAR_BEAM_VTX_COUNT]; /* 0x100..0x69F */
    s16 spin_angles[2];         /* 0x6A0..0x6A3 */
    s16 spin_speeds[2];         /* 0x6A4..0x6A7 */
    s16 twist_steps[2];         /* 0x6A8..0x6AB */
    union {
        Vec3f end_pos;
        struct {
            f32 beam_scale;
            f32 fade_in;
            f32 hold_time;
        } electro;
    } mode_data;                /* 0x6AC..0x6B7 */
    s16 part_idx;               /* 0x6B8 */
    u8 active_flag;             /* 0x6BA */
    u8 death_buf_idx;           /* 0x6BB */
    OpaquePtr target_obj;       /* 0x6BC */
    u8 reserved_6C0[0x14];      /* 0x6C0..0x6D3 */
    Vec3f electro_sprite_pos;   /* 0x6D4..0x6DF */
    s32 electro_buf_idx;        /* 0x6E0 */
} JfgMizarBeamState;

STATIC_ASSERT(offsetof(JfgMizarBeamState, vtx_buffers) == 0x100, "JfgMizarBeamState.vtx_buffers offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, spin_angles) == 0x6A0, "JfgMizarBeamState.spin_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, spin_speeds) == 0x6A4, "JfgMizarBeamState.spin_speeds offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, twist_steps) == 0x6A8, "JfgMizarBeamState.twist_steps offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, mode_data) == 0x6AC, "JfgMizarBeamState.mode_data offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, part_idx) == 0x6B8, "JfgMizarBeamState.part_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, active_flag) == 0x6BA, "JfgMizarBeamState.active_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, death_buf_idx) == 0x6BB, "JfgMizarBeamState.death_buf_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarBeamState, target_obj) == 0x6BC, "JfgMizarBeamState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, electro_sprite_pos) == 0x6D4, "JfgMizarBeamState.electro_sprite_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamState, electro_buf_idx) == 0x6E0, "JfgMizarBeamState.electro_buf_idx offset mismatch");
#endif

/* Zero-cast ABI and overlay global accessors. */

static inline JfgMizarCommonObj *jfgMizarObjFromOpaque(OpaquePtr raw) {
    return (JfgMizarCommonObj *)raw;
}

static inline JfgMizarCommonObj *jfgMizarObjFromBytePtrPtr(BytePtr *raw) {
    return (JfgMizarCommonObj *)(void *)raw;
}

static inline JfgMizarCommonObj *jfgMizarGetPlayerObj(s32 player_no) {
    return (JfgMizarCommonObj *)(uintptr_t)(u32)objGetPlayerNo(player_no);
}

static inline JfgMizarCommonObj *jfgMizarSetupObject(OpaquePtr setup_ptr, s32 flag) {
    return (JfgMizarCommonObj *)(void *)objSetupObject((s16 *)setup_ptr, flag);
}

static inline s32 jfgMizarObjWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgMizarOpaqueFromWord(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline s32 *jfgMizarMtxPtrFromBytePtrPtr(BytePtr *mtx_ptr) {
    return (s32 *)(void *)mtx_ptr;
}

static inline s32 *jfgMizarMtxPtrFromWord(s32 mtx_word) {
    return (s32 *)(intptr_t)mtx_word;
}

static inline BytePtr *jfgMizarVtxPtrFromWord(s32 vtx_word) {
    return (BytePtr *)(intptr_t)vtx_word;
}

static inline u32 jfgMizarRawAddrU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgMizarSeg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_MIZAR_KSEG0_WRAP_BASE;
}

static inline s32 jfgMizarFloatBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline void jfgMizarPlaySndXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(sfx_id, jfgMizarFloatBits(pos.x), pos.y, jfgMizarFloatBits(pos.z), flags, handle_out);
}

static inline const JfgMizarPartDef7 *jfgMizarPartDefs(void) {
    return (const JfgMizarPartDef7 *)(const void *)&gMod068_mizarinit_data_15;
}

static inline const Vec3f *jfgMizarWaypoints(void) {
    return (const Vec3f *)(const void *)&gMod068_mizarinit_bss_70;
}

static inline const f32 *jfgMizarDeathProfile(void) {
    return (const f32 *)(const void *)&gMod068_mizarinit_data_53;
}

static inline const u32 *jfgMizarBeamEnvColors(void) {
    return (const u32 *)(const void *)&gMod068_mizarinit_data_57;
}

static inline const u8 *jfgMizarElectroColorOverride(void) {
    return (const u8 *)(const void *)&gMod068_mizarinit_bss_92;
}

static inline void jfgMizarEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgMizarGfxCmd *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    cmd++;
    raw = cmd;
    *dl_cursor = raw;
}

static inline void jfgMizarEmitBeamStrips(
    BytePtr *dl_cursor,
    const JfgMizarBeamState *state,
    const JfgMizarBeamVtx *vtx_cursor
) {
    const u32 *env_colors = jfgMizarBeamEnvColors();
    u32 tri_seg0 = jfgMizarSeg0Addr(&state->tri_data);
    s32 pass;

    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_SETPRIMCOLOR, JFG_MIZAR_BEAM_PRIM_COLOR);

    for (pass = 0; pass < JFG_MIZAR_BEAM_STRIP_COUNT; pass++) {
        u32 vtx_seg0_a = jfgMizarSeg0Addr(vtx_cursor);
        u32 vtx_seg0_b;
        u32 vtx_cmd_a = ((((vtx_seg0_a & 6U) | 0x90U) & 0xFFU) << 16) | JFG_MIZAR_GFX_VTX_BASE | 0xBCU;
        u32 vtx_cmd_b;

        jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_SETENVCOLOR, env_colors[pass]);
        jfgMizarEmitGfxCmd(dl_cursor, vtx_cmd_a, vtx_seg0_a);
        jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_TRI_STRIP, tri_seg0);
        jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_RDPPIPESYNC, 0U);

        vtx_cursor += JFG_MIZAR_BEAM_HALF_VTX;
        vtx_seg0_b = jfgMizarSeg0Addr(vtx_cursor);
        vtx_cmd_b = ((((vtx_seg0_b & 6U) | 0x90U) & 0xFFU) << 16) | JFG_MIZAR_GFX_VTX_BASE | 0xBCU;

        jfgMizarEmitGfxCmd(dl_cursor, vtx_cmd_b, vtx_seg0_b);
        jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_TRI_STRIP, tri_seg0);
        jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_RDPPIPESYNC, 0U);

        vtx_cursor += JFG_MIZAR_BEAM_HALF_VTX;
    }
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B13_H */
