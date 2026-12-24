#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B15_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B15_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_8_extra.c and
 * src/game/modules/bosses/mod_bosses_8_helpers.c (batch wave6a_mods_bosses_b15).
 */

/* Water boss tentacle, wave, and sprite-sorting constants. */
#define JFG_WATER_BOSS_ARM_COUNT         5
#define JFG_WATER_BOSS_SEG_COUNT         8
#define JFG_WATER_BOSS_MAX_SPRITES       40
#define JFG_WATER_BOSS_STATE_IDLE        1
#define JFG_WATER_BOSS_STATE_TRANSITION  2
#define JFG_WATER_BOSS_STATE_PUSH        3
#define JFG_WATER_BOSS_SCALE_DIVISOR     142.0f
#define JFG_WATER_BOSS_PUSH_MAX_DIST     2000.0f
#define JFG_WATER_BOSS_BLEND_MAX         0x80
#define JFG_WATER_BOSS_BLEND_STEP_OUT    2
#define JFG_WATER_BOSS_BLEND_STEP_IN     (-1)
#define JFG_WATER_BOSS_SMOOTH_SPEED      0x177U
#define JFG_WATER_BOSS_SMOOTH_LIMIT      0xFFFF
#define JFG_WATER_BOSS_SMOOTH_RESET      0x186A1
#define JFG_WATER_BOSS_WAVE_PHASE_STEP   0x20A
#define JFG_WATER_BOSS_SEG_PHASE_INIT    0xEF03
#define JFG_WATER_BOSS_SEG_PHASE_STEP    (-0x2225)
#define JFG_WATER_BOSS_SEG_RADIUS_SCALE  25.0f
#define JFG_WATER_BOSS_SEG_SPEED_MIN     0x113
#define JFG_WATER_BOSS_SEG_SPEED_MAX     0x1F4

/* Slug boss, FlowerBolt, and MaggotBomb constants. */
#define JFG_SLUG_BOMB_OBJ_TYPE           0x30A
#define JFG_SLUG_BOMB_SPAWN_COUNT        5
#define JFG_SLUG_BOMB_SETUP_FLAGS_02     0x0A
#define JFG_SLUG_ANCHOR_OBJ_TYPE         0x61
#define JFG_SLUG_ARENA_HALF_WIDTH        205.0f
#define JFG_SLUG_SPAWN_RANGE_X           60.0f
#define JFG_SLUG_PART_FLASH_TIMER        0x64
#define JFG_SLUG_PART_FLAG_HIDDEN        0x20U
#define JFG_SLUG_PHASE_DONE_FLAG         0x80U
#define JFG_SLUG_MAX_HIT_COUNT           5U

#define JFG_SLUG_PHASE_1                 1
#define JFG_SLUG_PHASE_2                 2
#define JFG_SLUG_PHASE_3                 3
#define JFG_SLUG_PHASE_4                 4

#define JFG_SLUG_EVT_SPAWN_BOMBS         3
#define JFG_SLUG_EVT_CLEAR_DONE          4
#define JFG_SLUG_EVT_PART4_FLASH_ON      5
#define JFG_SLUG_EVT_PART4_FLASH_OFF     6
#define JFG_SLUG_EVT_PART5_FLASH_ON      7
#define JFG_SLUG_EVT_PART5_FLASH_OFF     8
#define JFG_SLUG_EVT_PARTS45_FLASH_ON    9
#define JFG_SLUG_EVT_PARTS45_FLASH_OFF   10
#define JFG_SLUG_EVT_FRONT_FLASH_ON      11
#define JFG_SLUG_EVT_HEAD_FLASH_OFF_A    12
#define JFG_SLUG_EVT_REAR_FLASH_ON       13
#define JFG_SLUG_EVT_HEAD_FLASH_OFF_B    14

#define JFG_FLOWER_BOLT_HIT_TYPE         0x0A
#define JFG_FLOWER_BOLT_HIT_FLAGS        0x11U
#define JFG_FLOWER_BOLT_POLY_EXCLUDE     (-0x32000000)
#define JFG_FLOWER_BOLT_MIN_AGE          0x0A
#define JFG_FLOWER_BOLT_TARGET_SPEED     7.5f
#define JFG_FLOWER_BOLT_STEER_DIST       200.0f
#define JFG_FLOWER_BOLT_MAX_TURN         0xBB8

#define JFG_MAGGOT_BOMB_FUSE_MIN         0x96
#define JFG_MAGGOT_BOMB_FUSE_MAX         0xFA

/* Single tentacle segment position + sprite scale (16 bytes). */
typedef struct JfgWaterBossSegment {
    Vec3f pos;                      /* 0x00..0x0B */
    f32 scale;                      /* 0x0C */
} JfgWaterBossSegment;

STATIC_ASSERT(sizeof(JfgWaterBossSegment) == 0x10, "JfgWaterBossSegment must be 16 bytes");
STATIC_ASSERT(offsetof(JfgWaterBossSegment, scale) == 0x0C, "JfgWaterBossSegment.scale offset mismatch");

/* Single tentacle arm with 8 segments and wave/yaw parameters (144 bytes). */
typedef struct JfgWaterBossTentacle {
    JfgWaterBossSegment segments[JFG_WATER_BOSS_SEG_COUNT]; /* 0x00..0x7F */
    s32 reserved_80;                /* 0x80 */
    s16 wave_angle;                 /* 0x84 */
    s16 wave_speed;                 /* 0x86 */
    s16 yaw_cur;                    /* 0x88 */
    s16 yaw_start;                  /* 0x8A */
    s16 yaw_target;                 /* 0x8C */
    s16 pad_8E;                     /* 0x8E */
} JfgWaterBossTentacle;

STATIC_ASSERT(sizeof(JfgWaterBossTentacle) == 0x90, "JfgWaterBossTentacle must be 144 bytes");
STATIC_ASSERT(offsetof(JfgWaterBossTentacle, wave_angle) == 0x84, "JfgWaterBossTentacle.wave_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossTentacle, yaw_target) == 0x8C, "JfgWaterBossTentacle.yaw_target offset mismatch");

/* Back-to-front depth sort record for water boss tentacle sprites (8 bytes). */
typedef struct JfgWaterBossSpriteSortEntry {
    f32 neg_proj_z;                 /* 0x00 */
    u8 arm_idx;                     /* 0x04 */
    u8 seg_idx;                     /* 0x05 */
    u8 pad_06[2];                   /* 0x06..0x07 */
} JfgWaterBossSpriteSortEntry;

STATIC_ASSERT(sizeof(JfgWaterBossSpriteSortEntry) == 0x08, "JfgWaterBossSpriteSortEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgWaterBossSpriteSortEntry, arm_idx) == 0x04, "JfgWaterBossSpriteSortEntry.arm_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossSpriteSortEntry, seg_idx) == 0x05, "JfgWaterBossSpriteSortEntry.seg_idx offset mismatch");

/* Water boss BSS workspace rooted at gMod152_waterbossdrawsprites_bss_1. */
typedef struct JfgWaterBossWorkspace {
    JfgWaterBossTentacle tentacles[JFG_WATER_BOSS_ARM_COUNT]; /* 0x000..0x2CF */
    JfgWaterBossSpriteSortEntry sort_entries[JFG_WATER_BOSS_MAX_SPRITES]; /* 0x2D0..0x40F */
    s32 smooth_timer;               /* 0x410 */
    u16 smooth_speed;               /* 0x414 */
    s16 wave_phase;                 /* 0x416 */
    s16 cur_yaw;                    /* 0x418 */
    s16 start_yaw;                  /* 0x41A */
    s16 target_yaw;                 /* 0x41C */
    s16 pad_41E;                    /* 0x41E */
    s16 state;                      /* 0x420 */
    s16 blend_progress;             /* 0x422 */
    s16 blend_step;                 /* 0x424 */
} JfgWaterBossWorkspace;

STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, sort_entries) == 0x2D0, "JfgWaterBossWorkspace.sort_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, smooth_timer) == 0x410, "JfgWaterBossWorkspace.smooth_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, smooth_speed) == 0x414, "JfgWaterBossWorkspace.smooth_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, wave_phase) == 0x416, "JfgWaterBossWorkspace.wave_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, cur_yaw) == 0x418, "JfgWaterBossWorkspace.cur_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, state) == 0x420, "JfgWaterBossWorkspace.state offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, blend_progress) == 0x422, "JfgWaterBossWorkspace.blend_progress offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossWorkspace, blend_step) == 0x424, "JfgWaterBossWorkspace.blend_step offset mismatch");

/* 52-byte mesh part entry driven by water boss tentacle segment positions. */
typedef struct JfgWaterBossMeshPart {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    Vec3f prev_pos;                 /* 0x18..0x23 */
    f32 radius_24;                  /* 0x24 */
    f32 scale_28;                   /* 0x28 */
    u8 reserved_2C[0x08];           /* 0x2C..0x33 */
} JfgWaterBossMeshPart;

STATIC_ASSERT(sizeof(JfgWaterBossMeshPart) == 0x34, "JfgWaterBossMeshPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgWaterBossMeshPart, pos) == 0x0C, "JfgWaterBossMeshPart.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossMeshPart, prev_pos) == 0x18, "JfgWaterBossMeshPart.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossMeshPart, radius_24) == 0x24, "JfgWaterBossMeshPart.radius_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossMeshPart, scale_28) == 0x28, "JfgWaterBossMeshPart.scale_28 offset mismatch");

/* Water boss mesh container at obj->mesh. */
typedef struct JfgWaterBossMesh {
    u8 reserved_00[0x40];           /* 0x00..0x3F */
    JfgWaterBossMeshPart *parts;    /* 0x40 */
} JfgWaterBossMesh;

/* Parent object state referenced from water boss state->parent. */
typedef struct JfgWaterBossParentState {
    u8 reserved_00[0x02];           /* 0x00..0x01 */
    u8 scale_param_02;              /* 0x02 */
    u8 reserved_03[0x18];           /* 0x03..0x1A */
    s8 state_1B;                    /* 0x1B */
} JfgWaterBossParentState;

STATIC_ASSERT(offsetof(JfgWaterBossParentState, scale_param_02) == 0x02, "JfgWaterBossParentState.scale_param_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossParentState, state_1B) == 0x1B, "JfgWaterBossParentState.state_1B offset mismatch");

typedef struct JfgWaterBossParentObj {
    u8 reserved_00[0x68];           /* 0x00..0x67 */
    JfgWaterBossParentState *state; /* 0x68 */
} JfgWaterBossParentObj;

/* Water boss object state at boss_obj->state (0x68). */
typedef struct Wave6aModsBossesJfgWaterBossState {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    JfgWaterBossParentObj *parent;  /* 0x24 */
    u8 reserved_28[0x7C];           /* 0x28..0xA3 */
    u16 part_mask;                  /* 0xA4 */
    u16 pad_A6;                     /* 0xA6 */
    JfgWaterBossWorkspace *ws;      /* 0xA8 */
} Wave6aModsBossesJfgWaterBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgWaterBossState, parent) == 0x24, "JfgWaterBossState.parent offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgWaterBossState, part_mask) == 0xA4, "JfgWaterBossState.part_mask offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgWaterBossState, ws) == 0xA8, "JfgWaterBossState.ws offset mismatch");
#endif

/* Water boss / player object layout. */
typedef struct JfgWaterBossObj {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x34];           /* 0x18..0x4B */
    JfgWaterBossMesh *mesh;         /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    Wave6aModsBossesJfgWaterBossState *state;       /* 0x68 */
} JfgWaterBossObj;

STATIC_ASSERT(offsetof(JfgWaterBossObj, pos) == 0x0C, "JfgWaterBossObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWaterBossObj, mesh) == 0x4C, "JfgWaterBossObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBossObj, state) == 0x68, "JfgWaterBossObj.state offset mismatch");
#endif

/* Stack setup descriptor passed to objSetupObject for MaggotBomb spawns. */
typedef struct JfgSlugObjSetup {
    s16 type_id;                    /* 0x00 */
    s8 flags_02;                    /* 0x02 */
    s8 flags_03;                    /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 pad_0A;                     /* 0x0A */
} JfgSlugObjSetup;

STATIC_ASSERT(offsetof(JfgSlugObjSetup, pos_x) == 0x04, "JfgSlugObjSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugObjSetup, pos_z) == 0x08, "JfgSlugObjSetup.pos_z offset mismatch");

/* 52-byte mesh part entry inside SlugBoss mesh->parts. */
typedef struct JfgSlugBossMeshPart {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    f32 hit_scale_24;               /* 0x24 */
    u8 reserved_28[0x07];           /* 0x28..0x2E */
    s8 flash_timer_2F;              /* 0x2F */
    u8 flags_30;                    /* 0x30 */
    u8 reserved_31[0x03];           /* 0x31..0x33 */
} JfgSlugBossMeshPart;

STATIC_ASSERT(sizeof(JfgSlugBossMeshPart) == 0x34, "JfgSlugBossMeshPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgSlugBossMeshPart, hit_scale_24) == 0x24, "JfgSlugBossMeshPart.hit_scale_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossMeshPart, flash_timer_2F) == 0x2F, "JfgSlugBossMeshPart.flash_timer_2F offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossMeshPart, flags_30) == 0x30, "JfgSlugBossMeshPart.flags_30 offset mismatch");

/* Mesh header at obj->mesh (0x4C) for SlugBoss and MaggotBomb. */
typedef struct JfgSlugBossMesh {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    f32 hit_scale_24;               /* 0x24 */
    u8 reserved_28[0x18];           /* 0x28..0x3F */
    JfgSlugBossMeshPart *parts;     /* 0x40 */
} JfgSlugBossMesh;

/* Visibility / collision bounds at obj->def_40->vis_50. */
typedef struct JfgSlugBossVis {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    f32 hit_radius_0C;              /* 0x0C */
    u8 hit_flags_10;                /* 0x10 */
} JfgSlugBossVis;

STATIC_ASSERT(offsetof(JfgSlugBossVis, hit_radius_0C) == 0x0C, "JfgSlugBossVis.hit_radius_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossVis, hit_flags_10) == 0x10, "JfgSlugBossVis.hit_flags_10 offset mismatch");

typedef struct JfgSlugBossDef {
    u8 reserved_00[0x50];           /* 0x00..0x4F */
    JfgSlugBossVis *vis_50;         /* 0x50 */
} JfgSlugBossDef;

/* SlugBoss phase/hit sub-state at boss_state->slug_data (0xA8). */
typedef struct JfgSlugPhaseData {
    u8 reserved_00;                 /* 0x00 */
    u8 phase;                       /* 0x01 */
    u8 hit_count;                   /* 0x02 */
} JfgSlugPhaseData;

/* SlugBoss state at boss_obj->state (0x68). */
typedef struct Wave6aModsBossesJfgSlugBossState {
    u8 reserved_00[0x5A];           /* 0x00..0x59 */
    u16 part_flags_5A;              /* 0x5A */
    u8 reserved_5C[0x48];           /* 0x5C..0xA3 */
    u16 flash_mask_A4;              /* 0xA4 */
    u16 pad_A6;                     /* 0xA6 */
    JfgSlugPhaseData *slug_data;    /* 0xA8 */
} Wave6aModsBossesJfgSlugBossState;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossState, part_flags_5A) == 0x5A, "JfgSlugBossState.part_flags_5A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossState, flash_mask_A4) == 0xA4, "JfgSlugBossState.flash_mask_A4 offset mismatch");

/* FlowerBolt runtime state at bolt_obj->state (0x68). */
typedef struct JfgFlowerBoltState {
    OpaquePtr owner_obj;            /* 0x00 */
    u8 reserved_04[0x0C];           /* 0x04..0x0F */
    s16 age;                        /* 0x10 */
    s16 target_x;                   /* 0x12 */
    s16 target_y;                   /* 0x14 */
    s16 target_z;                   /* 0x16 */
    Vec3f prev_pos;                 /* 0x18..0x23 */
    f32 steer_x;                    /* 0x24 */
    f32 steer_z;                    /* 0x28 */
    f32 total_xz_dist;              /* 0x2C */
    f32 total_dy;                   /* 0x30 */
} JfgFlowerBoltState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlowerBoltState, age) == 0x10, "JfgFlowerBoltState.age offset mismatch");
STATIC_ASSERT(offsetof(JfgFlowerBoltState, prev_pos) == 0x18, "JfgFlowerBoltState.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlowerBoltState, steer_x) == 0x24, "JfgFlowerBoltState.steer_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFlowerBoltState, total_dy) == 0x30, "JfgFlowerBoltState.total_dy offset mismatch");
#endif

/* FlowerBolt spawn parameter block passed to FlowerBoltInit. */
typedef struct JfgFlowerBoltInitParams {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    OpaquePtr owner_obj;            /* 0x0C */
} JfgFlowerBoltInitParams;

/* MaggotBomb runtime state at bomb_obj->state (0x68). */
typedef struct Wave6aModsBossesJfgMaggotBombState {
    s16 detonated;                  /* 0x00 */
    s16 fuse_timer;                 /* 0x02 */
} Wave6aModsBossesJfgMaggotBombState;

/* Shared object header for SlugBoss, FlowerBolt, and MaggotBomb. */
typedef struct JfgSlugBossObj {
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
    u8 reserved_28[0x14];           /* 0x28..0x3B */
    OpaquePtr sub_data;             /* 0x3C */
    JfgSlugBossDef *def_40;         /* 0x40 */
    u8 reserved_44[0x08];           /* 0x44..0x4B */
    JfgSlugBossMesh *mesh;          /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    OpaquePtr state;                /* 0x68 */
    u8 reserved_6C[0x18];           /* 0x6C..0x83 */
    s32 runtime_flags;              /* 0x84 */
} JfgSlugBossObj;

STATIC_ASSERT(offsetof(JfgSlugBossObj, scale) == 0x08, "JfgSlugBossObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, pos) == 0x0C, "JfgSlugBossObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, vel_x) == 0x1C, "JfgSlugBossObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, vel_z) == 0x24, "JfgSlugBossObj.vel_z offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSlugBossObj, sub_data) == 0x3C, "JfgSlugBossObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, def_40) == 0x40, "JfgSlugBossObj.def_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, mesh) == 0x4C, "JfgSlugBossObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, state) == 0x68, "JfgSlugBossObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossObj, runtime_flags) == 0x84, "JfgSlugBossObj.runtime_flags offset mismatch");
#endif

/* Zero-cast ABI helpers for mod_bosses_8_extra.c. */
static inline JfgWaterBossWorkspace *jfgWaterBossWorkspace(void) {
    return (JfgWaterBossWorkspace *)(void *)&gMod152_waterbossdrawsprites_bss_1;
}

static inline JfgWaterBossSpriteSortEntry *jfgWaterBossSortBuffer(void) {
    return (JfgWaterBossSpriteSortEntry *)(void *)&gMod152_waterbossdrawsprites_bss_11;
}

static inline JfgWaterBossObj *jfgWaterBossObjFromWord(s32 raw_addr) {
    return (JfgWaterBossObj *)(uintptr_t)(u32)raw_addr;
}

static inline f32 *jfgWaterBossTentacleAsF32(JfgWaterBossTentacle *tentacle) {
    return (f32 *)(void *)tentacle;
}

static inline void jfgWaterBossSetPlayerDist(f32 dist) {
    memcpy(&gMod152_waterbossdrawsprites_bss_15, &dist, sizeof(dist));
}

static inline f32 jfgWaterBossGetPlayerDist(void) {
    f32 dist = 0.0f;
    memcpy(&dist, &gMod152_waterbossdrawsprites_bss_15, sizeof(dist));
    return dist;
}

static inline void jfgWaterBossCallDoSpriteDirect(
    s32 dl_word,
    s32 mtx_word,
    s32 vtx_word,
    s32 sprite_tex,
    s16 pos_x,
    s16 pos_y,
    s16 pos_z,
    f32 scale,
    s32 flags,
    u8 alpha
) {
    camDoSpriteDirect(
        (BytePtr *)(uintptr_t)(u32)dl_word,
        (s32 *)(uintptr_t)(u32)mtx_word,
        (BytePtr *)(uintptr_t)(u32)vtx_word,
        sprite_tex,
        pos_x,
        pos_y,
        pos_z,
        0,
        scale,
        0,
        flags,
        alpha
    );
}

/* Zero-cast ABI helpers for mod_bosses_8_helpers.c. */
static inline JfgSlugBossObj *jfgSlugBossObjFromWord(s32 raw_addr) {
    return (JfgSlugBossObj *)(uintptr_t)(u32)raw_addr;
}

static inline JfgSlugBossObj *jfgSlugBossSpawnObject(JfgSlugObjSetup *setup) {
    OpaquePtr obj_raw = objSetupObject((s16 *)(void *)setup, 1);
    return obj_raw;
}

static inline JfgFlowerBoltInitParams *jfgFlowerBoltParamsFromS16(s16 *raw) {
    return (JfgFlowerBoltInitParams *)(void *)raw;
}

static inline void jfgSlugBossInitHit(
    JfgSlugBossObj *obj,
    s16 hit_type,
    s8 team,
    s8 flags,
    f32 radius,
    f32 height,
    f32 weight,
    f32 scale,
    u16 hit_flags
) {
    hitInitObjectHit(
        (f32 *)(void *)obj,
        hit_type,
        team,
        flags,
        0,
        0,
        0,
        radius,
        height,
        weight,
        scale,
        hit_flags
    );
}

/* TODO: game_api.h types trackMakePolylist arg 0 as f32 instead of s32 count and appends 6 unused args. */
static inline s32 jfgFlowerBoltMakePolylist(
    Vec3f *prev_pos,
    Vec3f *cur_pos,
    f32 *radius_ptr,
    s32 exclude_flags
) {
    return trackMakePolylist(
        1.0f,
        prev_pos,
        cur_pos,
        radius_ptr,
        exclude_flags,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );
}

static inline s32 jfgFlowerBoltGetIntersect(
    JfgSlugBossObj *obj,
    Vec3f *prev_pos,
    Vec3f *cur_pos,
    f32 radius,
    u16 hit_flags,
    s32 *out_hit
) {
    return trackGetIntersect(
        (s32)(intptr_t)obj,
        prev_pos,
        cur_pos,
        radius,
        hit_flags,
        out_hit
    );
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B15_H */
