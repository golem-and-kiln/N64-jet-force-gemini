#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B14_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B14_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_7_ops.c,
 * src/game/modules/bosses/mod_bosses_8.c, and
 * src/game/modules/bosses/mod_bosses_8_ext.c (batch wave6a_mods_bosses_b14).
 */

#define JFG_BOSS_KSEG0_BASE               0x80000000U
#define JFG_BOSS_DL_OP_DL                 0x06000000U
#define JFG_BOSS_DL_OP_MODELDL            0xBF000000U
#define JFG_BOSS_DL_OP_SETPRIMCOLOR       0xFA000000U
#define JFG_BOSS_DL_SEG_MASK              0x00FFFFFFU
#define JFG_BOSS_DL_PRIM_WHITE            0xFFFFFFFFU

#define JFG_ELECTRO_TRI_COUNT             16
#define JFG_ELECTRO_QUAD_COUNT            8
#define JFG_ELECTRO_VTX_BUF_COUNT         2
#define JFG_ELECTRO_VTX_PER_BUF           72
#define JFG_ELECTRO_SEG_COUNT             9
#define JFG_ELECTRO_RING_VTX_OFFSET       18
#define JFG_ELECTRO_SPARK_COUNT           6
#define JFG_ELECTRO_SPARK_COLOR           0x00FF64FF
#define JFG_ELECTRO_TRACER_PRIM           (-1)
#define JFG_ELECTRO_TRACER_ENV            ((s32)0x8C0EF4FFU)
#define JFG_ELECTRO_TRACER_FLAGS          0x200
#define JFG_ELECTRO_SPRITE_FLAGS          0x0C
#define JFG_ELECTRO_SPRITE_SCALE          2.0f
#define JFG_ELECTRO_HIT_HEALTH            0x100
#define JFG_ELECTRO_UV_SCROLL_WRAP        (-0x800)
#define JFG_ELECTRO_UV_SCROLL_PERIOD      0x1000

#define JFG_MIZAR_OBJ_FLAG_HIDDEN         0x0400
#define JFG_MIZAR_FIREBALL_COUNT          6
#define JFG_MIZAR_FIREBALL_TYPE           0x65
#define JFG_MIZAR_SND_ROCK_IMPACT         0x16
#define JFG_MIZAR_MONOLITH_HIT_SCALE      32.0f

#define JFG_MAGGOT_EXPLOSION_TYPE         0x13C
#define JFG_MAGGOT_ANIM_RATE              0.0167f
#define JFG_MAGGOT_SND_EXPLODE            0x22
#define JFG_MAGGOT_SND_LAND_MIN           0xAA
#define JFG_MAGGOT_SND_LAND_MAX           0xAD

#define JFG_WATERBOSS_SEG_STRIDE          0x90
#define JFG_WATERBOSS_SEG_COUNT           7
#define JFG_WATERBOSS_WAVE_STEP           0x708
#define JFG_WATERBOSS_ANGLE_STEP          0x3333
#define JFG_WATERBOSS_PITCH_STEP          (-0x1147)
#define JFG_WATERBOSS_RADIUS_STEP         0x5A

/* 16-byte textured triangle entry for Mizar electro beam. */
typedef struct JfgElectroTri {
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
} JfgElectroTri;

STATIC_ASSERT(sizeof(JfgElectroTri) == 0x10, "JfgElectroTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgElectroTri, t0) == 0x06, "JfgElectroTri.t0 offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroTri, t1) == 0x0A, "JfgElectroTri.t1 offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroTri, t2) == 0x0E, "JfgElectroTri.t2 offset mismatch");

/* 10-byte vertex entry in Mizar electro beam double-buffered vertex arrays. */
typedef struct JfgElectroVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgElectroVtx;

STATIC_ASSERT(sizeof(JfgElectroVtx) == 0x0A, "JfgElectroVtx must be 10 bytes");

/* State block for Mizar electro beam (at obj->state). */
typedef struct JfgElectroBeamState {
    JfgElectroTri tris[JFG_ELECTRO_TRI_COUNT];                                  /* 0x000..0x0FF */
    JfgElectroVtx vtx_bufs[JFG_ELECTRO_VTX_BUF_COUNT][JFG_ELECTRO_VTX_PER_BUF]; /* 0x100..0x69F */
    s16 rot_phase[2];                                                           /* 0x6A0..0x6A3 */
    s16 rot_speed[2];                                                           /* 0x6A4..0x6A7 */
    s16 rot_step[2];                                                            /* 0x6A8..0x6AB */
    f32 progress;                                                               /* 0x6AC */
    f32 grow_time;                                                              /* 0x6B0 */
    f32 hold_time;                                                              /* 0x6B4 */
    f32 total_time;                                                             /* 0x6B8 */
    f32 elapsed_time;                                                           /* 0x6BC */
    Vec3f *source_pos;                                                          /* 0x6C0 */
    s32 param_6C4;                                                              /* 0x6C4 */
    Vec3f beam_end_pos;                                                         /* 0x6C8..0x6D3 */
    Vec3f mid_offset;                                                           /* 0x6D4..0x6DF */
    s32 active_vtx_buf;                                                         /* 0x6E0 */
} JfgElectroBeamState;

STATIC_ASSERT(offsetof(JfgElectroBeamState, vtx_bufs) == 0x100, "JfgElectroBeamState.vtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroBeamState, rot_phase) == 0x6A0, "JfgElectroBeamState.rot_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroBeamState, progress) == 0x6AC, "JfgElectroBeamState.progress offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroBeamState, source_pos) == 0x6C0, "JfgElectroBeamState.source_pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgElectroBeamState, beam_end_pos) == 0x6C8, "JfgElectroBeamState.beam_end_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroBeamState, active_vtx_buf) == 0x6E0, "JfgElectroBeamState.active_vtx_buf offset mismatch");
#endif

/* Init parameters passed to mizarElectroInit. */
typedef struct JfgElectroInitParams {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    s16 rot_phase[2];           /* 0x0C..0x0F */
    s16 rot_speed[2];           /* 0x10..0x13 */
    s16 rot_step[2];            /* 0x14..0x17 */
    f32 grow_time;              /* 0x18 */
    f32 hold_time;              /* 0x1C */
    f32 total_time;             /* 0x20 */
    Vec3f *source_pos;          /* 0x24 */
    s32 param_28;               /* 0x28 */
} JfgElectroInitParams;

STATIC_ASSERT(offsetof(JfgElectroInitParams, rot_phase) == 0x0C, "JfgElectroInitParams.rot_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroInitParams, grow_time) == 0x18, "JfgElectroInitParams.grow_time offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgElectroInitParams, source_pos) == 0x24, "JfgElectroInitParams.source_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroInitParams, param_28) == 0x28, "JfgElectroInitParams.param_28 offset mismatch");
#endif

/* 36-byte spark descriptor passed to sparkAdd(). */
typedef struct JfgElectroSparkDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 tex_id;                 /* 0x18 */
    s8 param_1A;                /* 0x1A */
    s8 param_1B;                /* 0x1B */
    s32 param_1C;               /* 0x1C */
    s32 color_20;               /* 0x20 */
} JfgElectroSparkDesc;

STATIC_ASSERT(sizeof(JfgElectroSparkDesc) == 0x24, "JfgElectroSparkDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgElectroSparkDesc, pos) == 0x08, "JfgElectroSparkDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroSparkDesc, tex_id) == 0x18, "JfgElectroSparkDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroSparkDesc, color_20) == 0x20, "JfgElectroSparkDesc.color_20 offset mismatch");

/* Sprite palette/color override entry (at obj->def->sprites_AC[i]). */
typedef struct JfgBossSpriteDef {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    u8 col_08[6];               /* 0x08..0x0D */
} JfgBossSpriteDef;

STATIC_ASSERT(offsetof(JfgBossSpriteDef, col_08) == 0x08, "JfgBossSpriteDef.col_08 offset mismatch");

/* Target/endpoint block referenced at obj->mesh_ptr (0x4C) by mizarEyeBeamDraw / mizarElectroControl. */
typedef struct JfgElectroTarget {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 timer_06;               /* 0x06 */
    u8 reserved_08[0x10];       /* 0x08..0x17 */
    Vec3f end_pos;              /* 0x18..0x23 */
} JfgElectroTarget;

STATIC_ASSERT(offsetof(JfgElectroTarget, timer_06) == 0x06, "JfgElectroTarget.timer_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroTarget, end_pos) == 0x18, "JfgElectroTarget.end_pos offset mismatch");

/* Light/trail sub-struct referenced through obj->trail_74->sub_04. */
typedef struct JfgElectroTrailSub {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    Vec3f offset_08;            /* 0x08..0x13 */
    u8 reserved_14[0x2C];       /* 0x14..0x3F */
    u8 rgb_40[3];               /* 0x40..0x42 */
} JfgElectroTrailSub;

STATIC_ASSERT(offsetof(JfgElectroTrailSub, offset_08) == 0x08, "JfgElectroTrailSub.offset_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgElectroTrailSub, rgb_40) == 0x40, "JfgElectroTrailSub.rgb_40 offset mismatch");

typedef struct JfgElectroTrailLink {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    JfgElectroTrailSub *sub_04; /* 0x04 */
} JfgElectroTrailLink;

/* Rockstorm display model and mesh slot descriptors. */
typedef struct JfgBossRockModel {
    u8 reserved_00[0x74];       /* 0x00..0x73 */
    u32 dl_addr_74;             /* 0x74 */
} JfgBossRockModel;

STATIC_ASSERT(offsetof(JfgBossRockModel, dl_addr_74) == 0x74, "JfgBossRockModel.dl_addr_74 offset mismatch");

typedef struct JfgBossRockMeshSlot {
    JfgBossRockModel *model_00; /* 0x00 */
    u32 vtx_addr_04;            /* 0x04 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    s8 slot_dirty_0A;                 /* 0x0A */
    s8 vtx_cmd_idx_0B;          /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    u32 vtx_cmds_10[4];         /* 0x10..0x1F */
} JfgBossRockMeshSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossRockMeshSlot, vtx_addr_04) == 0x04, "JfgBossRockMeshSlot.vtx_addr_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossRockMeshSlot, vtx_cmd_idx_0B) == 0x0B, "JfgBossRockMeshSlot.vtx_cmd_idx_0B offset mismatch");
STATIC_ASSERT(offsetof(JfgBossRockMeshSlot, vtx_cmds_10) == 0x10, "JfgBossRockMeshSlot.vtx_cmds_10 offset mismatch");
#endif

/* Object definition blocks for sprite-based and rockstorm boss objects. */
typedef struct JfgBossSpriteObjDef {
    f32 base_scale_00;          /* 0x00 */
    u8 reserved_04[0xA8];       /* 0x04..0xAB */
    JfgBossSpriteDef **sprites_AC; /* 0xAC */
} JfgBossSpriteObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossSpriteObjDef, sprites_AC) == 0xAC, "JfgBossSpriteObjDef.sprites_AC offset mismatch");
#endif

typedef struct JfgRockStormObjDef {
    f32 base_scale_00;          /* 0x00 */
    u8 reserved_04[0xA8];       /* 0x04..0xAB */
    JfgBossRockMeshSlot **slots_AC; /* 0xAC */
} JfgRockStormObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRockStormObjDef, slots_AC) == 0xAC, "JfgRockStormObjDef.slots_AC offset mismatch");
#endif

/* Rockstorm state (at obj->state). */
typedef struct JfgRockStormState {
    u8 reserved_00[0x6C];       /* 0x00..0x6B */
    u8 r;                       /* 0x6C */
    u8 g;                       /* 0x6D */
    u8 b;                       /* 0x6E */
    u8 reserved_6F[0x07];       /* 0x6F..0x75 */
    s16 hit_flag_76;            /* 0x76 */
} JfgRockStormState;

STATIC_ASSERT(offsetof(JfgRockStormState, r) == 0x6C, "JfgRockStormState.r offset mismatch");
STATIC_ASSERT(offsetof(JfgRockStormState, hit_flag_76) == 0x76, "JfgRockStormState.hit_flag_76 offset mismatch");

/* Doppler audio helper state passed to mizarinit_step_59. */
typedef struct JfgBossDopplerState {
    u8 reserved_00[0x64];       /* 0x00..0x63 */
    f32 prev_dist;              /* 0x64 */
    f32 pitch_offset;           /* 0x68 */
} JfgBossDopplerState;

STATIC_ASSERT(offsetof(JfgBossDopplerState, prev_dist) == 0x64, "JfgBossDopplerState.prev_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgBossDopplerState, pitch_offset) == 0x68, "JfgBossDopplerState.pitch_offset offset mismatch");

/* Camera / generic position-bearing object header. */
typedef struct JfgBossPosObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgBossPosObj;

STATIC_ASSERT(offsetof(JfgBossPosObj, pos) == 0x0C, "JfgBossPosObj.pos offset mismatch");

/* Mizar wing-bit / hand-bit runtime state (at obj->state). */
typedef struct JfgMizarBitState {
    f32 gravity;                /* 0x00 */
    f32 life_time;              /* 0x04 */
    f32 fade_time;              /* 0x08 */
    s16 spin_speed;             /* 0x0C */
    s16 active;                 /* 0x0E */
    Mtx44 *mtx_10;              /* 0x10 */
} JfgMizarBitState;

STATIC_ASSERT(offsetof(JfgMizarBitState, spin_speed) == 0x0C, "JfgMizarBitState.spin_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBitState, mtx_10) == 0x10, "JfgMizarBitState.mtx_10 offset mismatch");

/* Mizar wing-bit / hand-bit init params (passed as s16 *). */
typedef struct JfgMizarBitInitParams {
    s16 type_id;                /* 0x00 */
    s8 flags_02;                /* 0x02 */
    u8 active_flag;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    f32 dir_x;                  /* 0x10 */
    f32 dir_y;                  /* 0x14 */
    f32 dir_z;                  /* 0x18 */
    f32 life_time;              /* 0x1C */
    f32 fade_time;              /* 0x20 */
    f32 speed;                  /* 0x24 */
    f32 gravity;                /* 0x28 */
    Mtx44 *mtx_2C;              /* 0x2C */
} JfgMizarBitInitParams;

STATIC_ASSERT(offsetof(JfgMizarBitInitParams, rot_x) == 0x0A, "JfgMizarBitInitParams.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBitInitParams, dir_x) == 0x10, "JfgMizarBitInitParams.dir_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBitInitParams, gravity) == 0x28, "JfgMizarBitInitParams.gravity offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarBitInitParams, mtx_2C) == 0x2C, "JfgMizarBitInitParams.mtx_2C offset mismatch");
#endif

/* Monolith init params, vertex, model, anim, and bone-matrix blocks. */
typedef struct JfgMonolithInitParams {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_x;                  /* 0x0A */
    u8 size_0C;                 /* 0x0C */
} JfgMonolithInitParams;

STATIC_ASSERT(offsetof(JfgMonolithInitParams, rot_x) == 0x0A, "JfgMonolithInitParams.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMonolithInitParams, size_0C) == 0x0C, "JfgMonolithInitParams.size_0C offset mismatch");

typedef struct JfgMonolithVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 reserved_06[0x04];       /* 0x06..0x09 */
} JfgMonolithVtx;

STATIC_ASSERT(sizeof(JfgMonolithVtx) == 0x0A, "JfgMonolithVtx must be 10 bytes");

typedef struct JfgMonolithIdxEntry {
    u16 vtx_idx;                /* 0x00 */
    u16 reserved_02;            /* 0x02 */
} JfgMonolithIdxEntry;

STATIC_ASSERT(sizeof(JfgMonolithIdxEntry) == 0x04, "JfgMonolithIdxEntry must be 4 bytes");

typedef struct JfgMonolithModel {
    u8 reserved_00[0x1C];               /* 0x00..0x1B */
    JfgMonolithVtx *verts_1C;           /* 0x1C */
    u8 reserved_20[0x10];               /* 0x20..0x2F */
    JfgMonolithIdxEntry *idx_table_30;  /* 0x30 */
} JfgMonolithModel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMonolithModel, verts_1C) == 0x1C, "JfgMonolithModel.verts_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgMonolithModel, idx_table_30) == 0x30, "JfgMonolithModel.idx_table_30 offset mismatch");
#endif

typedef struct JfgMonolithAnimObj {
    JfgMonolithModel *model_00; /* 0x00 */
    u8 reserved_04[0x90];       /* 0x04..0x93 */
    s16 radius_94;              /* 0x94 */
} JfgMonolithAnimObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMonolithAnimObj, radius_94) == 0x94, "JfgMonolithAnimObj.radius_94 offset mismatch");
#endif

typedef struct JfgMonolithBoneSource {
    u8 reserved_00[0x80];       /* 0x00..0x7F */
    Mtx44 mats_80[2];           /* 0x80..0xFF */
    u8 reserved_100[0x2B];      /* 0x100..0x12A */
    u8 active_buf_12B;          /* 0x12B */
} JfgMonolithBoneSource;

STATIC_ASSERT(offsetof(JfgMonolithBoneSource, mats_80) == 0x80, "JfgMonolithBoneSource.mats_80 offset mismatch");
STATIC_ASSERT(offsetof(JfgMonolithBoneSource, active_buf_12B) == 0x12B, "JfgMonolithBoneSource.active_buf_12B offset mismatch");

/* Track raycast intersection output block. */
typedef struct Wave6aModsBossesJfgTrackHitResult {
    s32 hit_flags;              /* 0x00 */
    Vec3f pos;                  /* 0x04..0x0F */
} Wave6aModsBossesJfgTrackHitResult;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgTrackHitResult, pos) == 0x04, "JfgTrackHitResult.pos offset mismatch");

/* Maggot bomb state and explosion setup descriptor. */
typedef struct JfgMaggotBombState {
    u16 state_00;               /* 0x00 */
    u16 fuse_02;                /* 0x02 */
} JfgMaggotBombState;

STATIC_ASSERT(sizeof(JfgMaggotBombState) == 0x04, "JfgMaggotBombState must be 4 bytes");

typedef struct JfgMaggotExplosionSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 reserved_0E;            /* 0x0E */
    s8 param_10;                /* 0x10 */
    s8 param_11;                /* 0x11 */
    s8 param_12;                /* 0x12 */
    s8 param_13;                /* 0x13 */
    s32 param_14;               /* 0x14 */
} JfgMaggotExplosionSetup;

STATIC_ASSERT(offsetof(JfgMaggotExplosionSetup, pos_x) == 0x04, "JfgMaggotExplosionSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMaggotExplosionSetup, param_10) == 0x10, "JfgMaggotExplosionSetup.param_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgMaggotExplosionSetup, param_14) == 0x14, "JfgMaggotExplosionSetup.param_14 offset mismatch");

/* Slug boss mover state. */
typedef struct JfgSlugMoveState {
    u8 reserved_00;             /* 0x00 */
    u8 mode_01;                 /* 0x01 */
    u8 reserved_02[0x02];       /* 0x02..0x03 */
    Vec3f target_pos;           /* 0x04..0x0F */
    Vec3f start_pos;            /* 0x10..0x1B */
    s32 phase_1C;               /* 0x1C */
    s16 reserved_20;            /* 0x20 */
    s16 speed_22;               /* 0x22 */
} JfgSlugMoveState;

STATIC_ASSERT(offsetof(JfgSlugMoveState, target_pos) == 0x04, "JfgSlugMoveState.target_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugMoveState, start_pos) == 0x10, "JfgSlugMoveState.start_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugMoveState, phase_1C) == 0x1C, "JfgSlugMoveState.phase_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugMoveState, speed_22) == 0x22, "JfgSlugMoveState.speed_22 offset mismatch");

/* Water boss segment & global BSS state. */
typedef struct JfgWaterBossSeg {
    u8 reserved_00[0x84];       /* 0x00..0x83 */
    s16 phase_84;               /* 0x84 */
    u8 reserved_86[0x02];       /* 0x86..0x87 */
    s16 yaw_88;                 /* 0x88 */
    u8 reserved_8A[0x06];       /* 0x8A..0x8F */
} JfgWaterBossSeg;

STATIC_ASSERT(sizeof(JfgWaterBossSeg) == JFG_WATERBOSS_SEG_STRIDE, "JfgWaterBossSeg must be 144 bytes");
STATIC_ASSERT(offsetof(JfgWaterBossSeg, phase_84) == 0x84, "JfgWaterBossSeg.phase_84 offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossSeg, yaw_88) == 0x88, "JfgWaterBossSeg.yaw_88 offset mismatch");

typedef struct JfgWaterBossBss {
    JfgWaterBossSeg segments[JFG_WATERBOSS_SEG_COUNT]; /* 0x000..0x3EF */
    u8 reserved_3F0[0x20];                             /* 0x3F0..0x40F */
    s32 wave_timer_410;                                /* 0x410 */
    u8 reserved_414[0x06];                             /* 0x414..0x419 */
    s16 wave_start_angle_41A;                          /* 0x41A */
    s16 wave_end_angle_41C;                            /* 0x41C */
} JfgWaterBossBss;

STATIC_ASSERT(offsetof(JfgWaterBossBss, wave_timer_410) == 0x410, "JfgWaterBossBss.wave_timer_410 offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossBss, wave_start_angle_41A) == 0x41A, "JfgWaterBossBss.wave_start_angle_41A offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossBss, wave_end_angle_41C) == 0x41C, "JfgWaterBossBss.wave_end_angle_41C offset mismatch");

typedef struct JfgWaterBossInnerState {
    u8 reserved_00[0x1B];       /* 0x00..0x1A */
    s8 yaw_byte_1B;             /* 0x1B */
} JfgWaterBossInnerState;

STATIC_ASSERT(offsetof(JfgWaterBossInnerState, yaw_byte_1B) == 0x1B, "JfgWaterBossInnerState.yaw_byte_1B offset mismatch");

/* Generic boss object layout matching JfgObject offsets. */
typedef struct Wave6aModsBossesJfgBossActorObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    f32 vel_x;                  /* 0x1C */
    f32 vel_y;                  /* 0x20 */
    f32 vel_z;                  /* 0x24 */
    f32 param_28;               /* 0x28 */
    s16 reserved_2C;            /* 0x2C */
    s16 block_id_2E;            /* 0x2E */
    u8 reserved_30[0x04];       /* 0x30..0x33 */
    f32 radius_34;              /* 0x34 */
    u8 reserved_38[0x02];       /* 0x38..0x39 */
    s8 owner_id;                /* 0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr sub_data;         /* 0x3C */
    OpaquePtr def_40;           /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    OpaquePtr mesh_ptr;         /* 0x4C */
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
    OpaquePtr bone_src_5C;      /* 0x5C */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    OpaquePtr state;            /* 0x68 */
    OpaquePtr *child_list_6C;   /* 0x6C */
    u8 reserved_70[0x04];       /* 0x70..0x73 */
    OpaquePtr trail_74;         /* 0x74 */
    u8 reserved_78[0x04];       /* 0x78..0x7B */
    u8 *flag_ptr_7C;            /* 0x7C */
    u8 reserved_80[0x04];       /* 0x80..0x83 */
    s32 runtime_flags;          /* 0x84 */
} Wave6aModsBossesJfgBossActorObj;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, pos) == 0x0C, "JfgBossActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, vel_x) == 0x1C, "JfgBossActorObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, block_id_2E) == 0x2E, "JfgBossActorObj.block_id_2E offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, radius_34) == 0x34, "JfgBossActorObj.radius_34 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, owner_id) == 0x3A, "JfgBossActorObj.owner_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, sub_data) == 0x3C, "JfgBossActorObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, def_40) == 0x40, "JfgBossActorObj.def_40 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, obj_type) == 0x48, "JfgBossActorObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, mesh_ptr) == 0x4C, "JfgBossActorObj.mesh_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, bone_src_5C) == 0x5C, "JfgBossActorObj.bone_src_5C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, state) == 0x68, "JfgBossActorObj.state offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, child_list_6C) == 0x6C, "JfgBossActorObj.child_list_6C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, trail_74) == 0x74, "JfgBossActorObj.trail_74 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, flag_ptr_7C) == 0x7C, "JfgBossActorObj.flag_ptr_7C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossActorObj, runtime_flags) == 0x84, "JfgBossActorObj.runtime_flags offset mismatch");
#endif

typedef struct JfgSlugBossState {
    u8 reserved_00[0x5A];       /* 0x00..0x59 */
    u16 flags_5A;               /* 0x5A */
    u8 reserved_5C[0x08];       /* 0x5C..0x63 */
    Wave6aModsBossesJfgBossActorObj *target_64; /* 0x64 */
    u8 reserved_68[0x40];       /* 0x68..0xA7 */
    JfgSlugMoveState *move_A8;  /* 0xA8 */
} JfgSlugBossState;

STATIC_ASSERT(offsetof(JfgSlugBossState, flags_5A) == 0x5A, "JfgSlugBossState.flags_5A offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSlugBossState, target_64) == 0x64, "JfgSlugBossState.target_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossState, move_A8) == 0xA8, "JfgSlugBossState.move_A8 offset mismatch");
#endif

typedef struct JfgWaterBossState {
    u8 reserved_00[0x24];          /* 0x00..0x23 */
    Wave6aModsBossesJfgBossActorObj *inner_obj_24; /* 0x24 */
} JfgWaterBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWaterBossState, inner_obj_24) == 0x24, "JfgWaterBossState.inner_obj_24 offset mismatch");
#endif

/* Zero-cast ABI helpers for wave6a_mods_bosses_b14. */
static inline s32 jfgBossFloatBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 jfgBossBitsToF32(u32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline f64 jfgBossF64FromWords(f32 hi_word, f32 lo_word) {
    u32 hi_bits = 0U;
    u32 lo_bits = 0U;
    u64 combined;
    f64 out = 0.0;
    memcpy(&hi_bits, &hi_word, sizeof(hi_bits));
    memcpy(&lo_bits, &lo_word, sizeof(lo_bits));
    combined = ((u64)hi_bits << 32) | (u64)lo_bits;
    memcpy(&out, &combined, sizeof(out));
    return out;
}

static inline s32 jfgBossOpaqueWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 jfgBossObjWord(Wave6aModsBossesJfgBossActorObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline f32 *jfgBossObjAsF32(Wave6aModsBossesJfgBossActorObj *obj) {
    return (f32 *)(void *)obj;
}

static inline s16 *jfgBossObjAngles(Wave6aModsBossesJfgBossActorObj *obj) {
    return &obj->rot_x;
}

static inline BytePtr *jfgBossPosAsBytePtrPtr(Vec3f *pos) {
    return (BytePtr *)(void *)pos;
}

static inline s32 *jfgBossBytePtrToS32Ptr(BytePtr *ptr) {
    return (s32 *)(void *)ptr;
}

static inline BytePtr *jfgBossWordToBytePtrPtr(s32 raw_word) {
    return (BytePtr *)(uintptr_t)(u32)raw_word;
}

static inline s32 *jfgBossWordToS32Ptr(s32 raw_word) {
    return (s32 *)(uintptr_t)(u32)raw_word;
}

static inline Wave6aModsBossesJfgBossActorObj *jfgBossObjFromWord(s32 raw_word) {
    return (Wave6aModsBossesJfgBossActorObj *)(uintptr_t)(u32)raw_word;
}

static inline Wave6aModsBossesJfgBossActorObj *jfgBossObjFromS32Ptr(s32 *raw_ptr) {
    return (Wave6aModsBossesJfgBossActorObj *)(void *)raw_ptr;
}

static inline s32 jfgBossSpriteWord(JfgBossSpriteDef *spr) {
    return (s32)(intptr_t)spr;
}

static inline void jfgBossEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor += sizeof(JfgGfxCommand);
}

static inline void jfgBossBuildScaleRpyXyzMtx(const Wave6aModsBossesJfgBossActorObj *obj, Mtx44 *out_mtx) {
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

static inline f32 jfgBossAlCents2Ratio(s32 cents) {
    return alCents2Ratio(40.0f, cents, 0);
}

static inline Vec3f *jfgBossTargetVec3(s32 *bss_sym) {
    return (Vec3f *)(void *)bss_sym;
}

static inline u8 *jfgBossByteArray(s32 *bss_sym) {
    return (u8 *)(void *)bss_sym;
}

static inline const f32 *jfgBossF32Table(s32 *data_sym) {
    return (const f32 *)(void *)data_sym;
}

static inline Mtx44 *jfgBossMtxFromData(s32 *data_sym) {
    return (Mtx44 *)(void *)data_sym;
}

static inline s32 *jfgBossS32Words(s32 *bss_sym) {
    return bss_sym;
}

static inline s32 *jfgBossMtxWords(Mtx44 *mtx) {
    return (s32 *)(void *)mtx;
}

static inline s16 *jfgBossBitParamsS16(JfgMizarBitInitParams *params) {
    return (s16 *)(void *)params;
}

static inline s16 *jfgBossExplosionSetupS16(JfgMaggotExplosionSetup *setup) {
    return (s16 *)(void *)setup;
}

static inline JfgWaterBossBss *jfgBossWaterBss(void) {
    return (JfgWaterBossBss *)(void *)&gMod152_waterbossdrawsprites_bss_1;
}

static inline JfgWaterBossSeg *jfgBossWaterSegFromF32(f32 *seg_raw) {
    return (JfgWaterBossSeg *)(void *)seg_raw;
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B14_H */
