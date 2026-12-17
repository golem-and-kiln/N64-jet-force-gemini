#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B14_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B14_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/minigames/mod_minigames_2_ext.c
 *   - src/game/modules/minigames/mod_minigames_2_extra.c
 *   - src/game/modules/minigames/mod_minigames_2_helpers.c
 * (batch wave5_mods_small_b14).
 */

/* Duck Shoot (Clay Pigeon) minigame constants. */
#define JFG_DUCKSHOOT_KSEG0_TO_SEG0       0x80000000U
#define JFG_DUCKSHOOT_MAX_PLAYERS         4
#define JFG_DUCKSHOOT_MAX_HIT_CANDIDATES  64
#define JFG_DUCKSHOOT_STICK_LIMIT_ABS     0x44
#define JFG_DUCKSHOOT_STICK_Y_LIMIT_ABS   0x34
#define JFG_DUCKSHOOT_STICK_DEADZONE      5
#define JFG_DUCKSHOOT_STICK_CURVE_MAX     0x3C
#define JFG_DUCKSHOOT_CURSOR_X_MIN        24.0f
#define JFG_DUCKSHOOT_CURSOR_X_MAX        296.0f
#define JFG_DUCKSHOOT_CURSOR_Y_MIN        16.0f
#define JFG_DUCKSHOOT_CURSOR_Y_MAX        224.0f
#define JFG_DUCKSHOOT_PROJ_HALF_SPAN      16.0f
#define JFG_DUCKSHOOT_RAY_FAR_Z           (-2048.0f)
#define JFG_DUCKSHOOT_CAM_FLIP_ROT_X      (-0x8000)
#define JFG_DUCKSHOOT_FIRE_BUTTON_MASK    0x2000
#define JFG_DUCKSHOOT_SHOT_OBJ_TYPE       0x50
#define JFG_DUCKSHOOT_SHOT_PARAM_0A       1
#define JFG_DUCKSHOOT_SHOT_PARAM_0B       0x0A
#define JFG_DUCKSHOOT_SHOT_SPEED          100.0f
#define JFG_DUCKSHOOT_SHOT_SFX_ID         0xDA
#define JFG_DUCKSHOOT_HIT_FLAG_TARGETABLE 0x40U
#define JFG_DUCKSHOOT_HITBOX_KIND_A       1U
#define JFG_DUCKSHOOT_HITBOX_KIND_B       2U
#define JFG_DUCKSHOOT_LINE_COUNT          14
#define JFG_DUCKSHOOT_VTX_COUNT           12
#define JFG_DUCKSHOOT_SCREEN_HALF_W       160
#define JFG_DUCKSHOOT_SCREEN_HALF_H       120
#define JFG_DUCKSHOOT_SCREEN_W            320
#define JFG_DUCKSHOOT_SCREEN_H            240
#define JFG_DUCKSHOOT_HUD_BAR_TOP         192
#define JFG_DUCKSHOOT_HUD_BAR_ALPHA       0x80
#define JFG_DUCKSHOOT_TEX_MODE            5
#define JFG_DUCKSHOOT_DL_SETPRIMCOLOR     0xFA000000U
#define JFG_DUCKSHOOT_DL_VTX_BASE         0x04000080U
#define JFG_DUCKSHOOT_DL_TRIS             0x05300040U
#define JFG_DUCKSHOOT_DL_RDPPIPESYNC      0xE7000000U
#define JFG_DUCKSHOOT_COLOR_WHITE         0xFFFFFFFFU
#define JFG_DUCKSHOOT_BANNER_SHADOW_X     0xA1
#define JFG_DUCKSHOOT_BANNER_FG_X         0x9F
#define JFG_DUCKSHOOT_BANNER_WIN_Y        0x40
#define JFG_DUCKSHOOT_BANNER_DRAW_Y       0x48
#define JFG_DUCKSHOOT_BANNER_ALIGN        0x0C
#define JFG_DUCKSHOOT_TROPHY_X            160.0f
#define JFG_DUCKSHOOT_TROPHY_Y            80.0f
#define JFG_DUCKSHOOT_TROPHY_SCALE        1.5f
#define JFG_DUCKSHOOT_FONT_BANNER         1
#define JFG_DUCKSHOOT_FONT_HUD            2
#define JFG_DUCKSHOOT_HUD_ALPHA           0xF0
#define JFG_DUCKSHOOT_AMMO_Y_OFFSET       10
#define JFG_DUCKSHOOT_TEXT_IDX_WIN        (0x820 / 4)
#define JFG_DUCKSHOOT_TEXT_IDX_DRAW       (0x81C / 4)
#define JFG_DUCKSHOOT_FINISH_ACTIVE       0
#define JFG_DUCKSHOOT_FINISH_FADE_IN      1
#define JFG_DUCKSHOOT_FINISH_WAIT_INPUT   2
#define JFG_DUCKSHOOT_FINISH_FADE_OUT     3
#define JFG_DUCKSHOOT_FINISH_DONE         4
#define JFG_DUCKSHOOT_SKIP_BUTTON_MASK    0x9000U
#define JFG_DUCKSHOOT_FRONT_EXIT_MODE     0x16

/* Arcade camera constants. */
#define JFG_ARCADE_YAW_HALF_TURN          0x8000
#define JFG_ARCADE_YAW_STEP_MAX           0x200

/* Per-player Duck Shoot target state attached at obj->state (+0x68). */
typedef struct JfgDuckShootPlayerState {
    u8 player_id;               /* 0x00 */
    u8 reserved_01;             /* 0x01 */
    u16 shots_fired;            /* 0x02 */
    u16 misses;                 /* 0x04 */
    u16 hits;                   /* 0x06 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    s16 ammo;                   /* 0x0C */
    u8 reserved_0E[0x02];       /* 0x0E..0x0F */
    f32 cursor_x;               /* 0x10 */
    f32 cursor_y;               /* 0x14 */
    f32 vel_x;                  /* 0x18 */
    f32 vel_y;                  /* 0x1C */
} JfgDuckShootPlayerState;

STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, shots_fired) == 0x02, "JfgDuckShootPlayerState.shots_fired offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, misses) == 0x04, "JfgDuckShootPlayerState.misses offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, hits) == 0x06, "JfgDuckShootPlayerState.hits offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, ammo) == 0x0C, "JfgDuckShootPlayerState.ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, cursor_x) == 0x10, "JfgDuckShootPlayerState.cursor_x offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, cursor_y) == 0x14, "JfgDuckShootPlayerState.cursor_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, vel_x) == 0x18, "JfgDuckShootPlayerState.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootPlayerState, vel_y) == 0x1C, "JfgDuckShootPlayerState.vel_y offset mismatch");

/* Object definition flags slice at obj->def (+0x40). */
typedef struct JfgDuckShootObjDef {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    u16 flags_14;               /* 0x14 */
} JfgDuckShootObjDef;

STATIC_ASSERT(offsetof(JfgDuckShootObjDef, flags_14) == 0x14, "JfgDuckShootObjDef.flags_14 offset mismatch");

/* Object hitbox slice at obj->hitbox (+0x4C). */
typedef struct JfgDuckShootHitbox {
    u8 reserved_00[0x30];       /* 0x00..0x2F */
    u8 kind;                    /* 0x30 */
} JfgDuckShootHitbox;

STATIC_ASSERT(offsetof(JfgDuckShootHitbox, kind) == 0x30, "JfgDuckShootHitbox.kind offset mismatch");

/* Generic camera, target, or projectile object slice used by Duck Shoot. */
typedef struct JfgDuckShootObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    u8 reserved_06[0x06];           /* 0x06..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x16];           /* 0x18..0x2D */
    s16 block_id;                   /* 0x2E */
    u8 reserved_30[0x0C];           /* 0x30..0x3B */
    s32 owner_obj_3C;                   /* 0x3C */
    JfgDuckShootObjDef *def;        /* 0x40 */
    u8 reserved_44[0x08];           /* 0x44..0x4B */
    JfgDuckShootHitbox *hitbox;     /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    JfgDuckShootPlayerState *state; /* 0x68 */
} JfgDuckShootObj;

STATIC_ASSERT(offsetof(JfgDuckShootObj, pos) == 0x0C, "JfgDuckShootObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootObj, block_id) == 0x2E, "JfgDuckShootObj.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootObj, owner_obj_3C) == 0x3C, "JfgDuckShootObj.owner_obj_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootObj, def) == 0x40, "JfgDuckShootObj.def offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDuckShootObj, hitbox) == 0x4C, "JfgDuckShootObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootObj, state) == 0x68, "JfgDuckShootObj.state offset mismatch");
#endif

/* Shot projectile setup descriptor passed to objSetupObject. */
typedef struct JfgDuckShootShotSetup {
    s16 type_id;                /* 0x00 */
    u16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 param_0A;                /* 0x0A */
    s8 param_0B;                /* 0x0B */
    s16 rot_y;                  /* 0x0C */
    s16 rot_x;                  /* 0x0E */
    s8 param_10;                /* 0x10 */
    s8 param_11;                /* 0x11 */
    u8 reserved_12;             /* 0x12 */
    u8 player_id;               /* 0x13 */
    f32 speed;                  /* 0x14 */
    OpaquePtr owner;            /* 0x18 */
    OpaquePtr data_1;           /* 0x1C */
    OpaquePtr data_2;           /* 0x20 */
} JfgDuckShootShotSetup;

STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, pos_x) == 0x04, "JfgDuckShootShotSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, rot_y) == 0x0C, "JfgDuckShootShotSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, player_id) == 0x13, "JfgDuckShootShotSetup.player_id offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, speed) == 0x14, "JfgDuckShootShotSetup.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, owner) == 0x18, "JfgDuckShootShotSetup.owner offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, data_1) == 0x1C, "JfgDuckShootShotSetup.data_1 offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootShotSetup, data_2) == 0x20, "JfgDuckShootShotSetup.data_2 offset mismatch");
#endif

/* Swept ray query structure passed to hitVectorCheck. */
typedef struct JfgDuckShootRayQuery {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f ray_end;              /* 0x0C..0x17 */
    Vec3f ray_start;            /* 0x18..0x23 */
    f32 radius_xz;              /* 0x24 */
    f32 radius_y;               /* 0x28 */
} JfgDuckShootRayQuery;

STATIC_ASSERT(offsetof(JfgDuckShootRayQuery, ray_end) == 0x0C, "JfgDuckShootRayQuery.ray_end offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootRayQuery, ray_start) == 0x18, "JfgDuckShootRayQuery.ray_start offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootRayQuery, radius_xz) == 0x24, "JfgDuckShootRayQuery.radius_xz offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootRayQuery, radius_y) == 0x28, "JfgDuckShootRayQuery.radius_y offset mismatch");

/* Hit record returned in *out_hits by hitVectorCheck. */
typedef struct JfgDuckShootHitResult {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    Vec3f hit_pos;              /* 0x10..0x1B */
} JfgDuckShootHitResult;

STATIC_ASSERT(offsetof(JfgDuckShootHitResult, hit_pos) == 0x10, "JfgDuckShootHitResult.hit_pos offset mismatch");

/* Track intersection result filled by trackNearestIntersection. */
typedef struct JfgDuckShootTrackHit {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    f32 hit_dist;               /* 0x20 */
    u8 reserved_24[0x08];       /* 0x24..0x2B */
} JfgDuckShootTrackHit;

STATIC_ASSERT(sizeof(JfgDuckShootTrackHit) == 0x2C, "JfgDuckShootTrackHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgDuckShootTrackHit, hit_dist) == 0x20, "JfgDuckShootTrackHit.hit_dist offset mismatch");

/* 5-byte reticle line segment entry in gMod069_duckshootinit_data_6. */
typedef struct JfgDuckShootLine {
    s8 x0;                      /* 0x00 */
    s8 y0;                      /* 0x01 */
    s8 x1;                      /* 0x02 */
    s8 y1;                      /* 0x03 */
    s8 intensity;               /* 0x04 */
} JfgDuckShootLine;

STATIC_ASSERT(sizeof(JfgDuckShootLine) == 5, "JfgDuckShootLine must be 5 bytes");

/* 2-byte reticle vertex offset entry in gMod069_duckshootinit_data_7. */
typedef struct JfgDuckShootVtxOffset {
    s8 dx;                      /* 0x00 */
    s8 dy;                      /* 0x01 */
} JfgDuckShootVtxOffset;

STATIC_ASSERT(sizeof(JfgDuckShootVtxOffset) == 2, "JfgDuckShootVtxOffset must be 2 bytes");

/* 10-byte ortho N64 vertex record built by duckshootinit_step_3. */
typedef struct JfgDuckShootVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgDuckShootVtx;

STATIC_ASSERT(sizeof(JfgDuckShootVtx) == 0x0A, "JfgDuckShootVtx must be 10 bytes");

/* 4-byte player RGBA color entry in gMod069_duckshootinit_data_3. */
typedef struct JfgDuckShootColor {
    u8 r;                       /* 0x00 */
    u8 g;                       /* 0x01 */
    u8 b;                       /* 0x02 */
    u8 a;                       /* 0x03 */
} JfgDuckShootColor;

STATIC_ASSERT(sizeof(JfgDuckShootColor) == 4, "JfgDuckShootColor must be 4 bytes");

/* 12-byte per-player HUD label coordinates for Duck Shoot. */
typedef struct JfgDuckShootHudSlot {
    s16 shots_x;                /* 0x00 */
    s16 shots_y;                /* 0x02 */
    s16 hits_x;                 /* 0x04 */
    s16 hits_y;                 /* 0x06 */
    s16 misses_x;               /* 0x08 */
    s16 misses_y;               /* 0x0A */
} JfgDuckShootHudSlot;

STATIC_ASSERT(sizeof(JfgDuckShootHudSlot) == 0x0C, "JfgDuckShootHudSlot must be 12 bytes");

/* Multiplayer scoreboard slot (0xA0 bytes per player at &multiPlayer). */
typedef struct JfgDuckShootMultiPlayer {
    u16 hits;                   /* 0x00 */
    u8 reserved_02[0x06];       /* 0x02..0x07 */
    u16 misses;                 /* 0x08 */
    u8 reserved_0A[0x06];       /* 0x0A..0x0F */
    s16 net_score;              /* 0x10 */
    u8 reserved_12[0x02];       /* 0x12..0x13 */
    u8 rank;                    /* 0x14 */
    u8 reserved_15[0x77];       /* 0x15..0x8B */
    u8 player_id;               /* 0x8C */
    u8 reserved_8D[0x03];       /* 0x8D..0x8F */
    s32 accuracy;               /* 0x90 */
    u8 reserved_94[0x0C];       /* 0x94..0x9F */
} JfgDuckShootMultiPlayer;

STATIC_ASSERT(offsetof(JfgDuckShootMultiPlayer, misses) == 0x08, "JfgDuckShootMultiPlayer.misses offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootMultiPlayer, net_score) == 0x10, "JfgDuckShootMultiPlayer.net_score offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootMultiPlayer, rank) == 0x14, "JfgDuckShootMultiPlayer.rank offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootMultiPlayer, player_id) == 0x8C, "JfgDuckShootMultiPlayer.player_id offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckShootMultiPlayer, accuracy) == 0x90, "JfgDuckShootMultiPlayer.accuracy offset mismatch");
STATIC_ASSERT(sizeof(JfgDuckShootMultiPlayer) == 0xA0, "JfgDuckShootMultiPlayer must be 160 bytes");

/* Arcade camera state attached to the arcade cabinet object (+0x68). */
typedef struct JfgArcadeObjState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    f32 target_dist;            /* 0x0C */
    f32 target_height;          /* 0x10 */
    s32 target_yaw;             /* 0x14 */
    Vec3f look_at_pos;          /* 0x18..0x23 */
} JfgArcadeObjState;

STATIC_ASSERT(offsetof(JfgArcadeObjState, target_dist) == 0x0C, "JfgArcadeObjState.target_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeObjState, target_height) == 0x10, "JfgArcadeObjState.target_height offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeObjState, target_yaw) == 0x14, "JfgArcadeObjState.target_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeObjState, look_at_pos) == 0x18, "JfgArcadeObjState.look_at_pos offset mismatch");

/* Arcade cabinet object header slice. */
typedef struct JfgArcadeObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgArcadeObjState *state;   /* 0x68 */
} JfgArcadeObj;

STATIC_ASSERT(offsetof(JfgArcadeObj, pos) == 0x0C, "JfgArcadeObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeObj, state) == 0x68, "JfgArcadeObj.state offset mismatch");

/* Arcade camera object slice. */
typedef struct JfgArcadeCamObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    u8 reserved_06[0x06];       /* 0x06..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgArcadeCamObj;

STATIC_ASSERT(offsetof(JfgArcadeCamObj, pos) == 0x0C, "JfgArcadeCamObj.pos offset mismatch");

/* Contiguous arcade camera globals block starting at &gMod075_arcadeinit_bss_1. */
typedef struct JfgArcadeCamGlobals {
    Vec3f look_at_pos;          /* 0x00..0x0B (bss_1..bss_3) */
    Vec3f pivot_pos;            /* 0x0C..0x17 (bss_4..bss_6) */
    f32 orbit_dist;             /* 0x18 (bss_7) */
    f32 orbit_height;           /* 0x1C (bss_8) */
    s16 orbit_yaw;              /* 0x20 (bss_9) */
    s16 reserved_22;            /* 0x22 */
    f32 target_dist;            /* 0x24 (bss_10) */
    f32 target_height;          /* 0x28 (bss_11) */
    s16 target_yaw;             /* 0x2C (bss_12) */
    s16 reserved_2E;            /* 0x2E */
} JfgArcadeCamGlobals;

STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, pivot_pos) == 0x0C, "JfgArcadeCamGlobals.pivot_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, orbit_dist) == 0x18, "JfgArcadeCamGlobals.orbit_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, orbit_height) == 0x1C, "JfgArcadeCamGlobals.orbit_height offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, orbit_yaw) == 0x20, "JfgArcadeCamGlobals.orbit_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, target_dist) == 0x24, "JfgArcadeCamGlobals.target_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, target_height) == 0x28, "JfgArcadeCamGlobals.target_height offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCamGlobals, target_yaw) == 0x2C, "JfgArcadeCamGlobals.target_yaw offset mismatch");

/* Zero-cast ABI adapters bridging game_api.h and overlay globals without casts in .c files. */

static inline JfgDuckShootObj *jfgDuckShootGetCamObj(void) {
    OpaquePtr raw = camGetPtr();
    return raw;
}

static inline JfgDuckShootObj **jfgDuckShootTargetObjs(void) {
    return (JfgDuckShootObj **)(void *)&gMod069_duckshootinit_bss_1;
}

static inline const f32 *jfgDuckShootStickCurve(void) {
    return (const f32 *)(const void *)&gMod069_duckshootinit_data_5;
}

static inline const u32 *jfgDuckShootCrosshairColors(void) {
    const u8 *base = (const u8 *)(const void *)&gMod069_duckshootinit_data_5;
    return (const u32 *)(const void *)(base + 0xF4);
}

static inline const JfgDuckShootLine *jfgDuckShootLines(void) {
    return (const JfgDuckShootLine *)(const void *)&gMod069_duckshootinit_data_6;
}

static inline const JfgDuckShootVtxOffset *jfgDuckShootVtxOffsets(void) {
    return (const JfgDuckShootVtxOffset *)(const void *)&gMod069_duckshootinit_data_7;
}

static inline const JfgDuckShootColor *jfgDuckShootPlayerColors(void) {
    return (const JfgDuckShootColor *)(const void *)&gMod069_duckshootinit_data_3;
}

static inline const u32 *jfgDuckShootPlayerColorWords(void) {
    return (const u32 *)(const void *)&gMod069_duckshootinit_data_3;
}

static inline const JfgDuckShootHudSlot *jfgDuckShootHudLayout(s32 player_count) {
    const u8 *base = (const u8 *)(const void *)&gMod069_duckshootinit_data_3;
    const JfgDuckShootHudSlot *const *table = (const JfgDuckShootHudSlot *const *)(const void *)(base + 0x84);
    return table[player_count];
}

static inline const Vec3f *jfgDuckShootCursorOffsets(s32 player_count) {
    const u8 *base = (const u8 *)(const void *)&gMod069_duckshootinit_data_2;
    const Vec3f *const *table = (const Vec3f *const *)(const void *)(base + 0xD4);
    return table[player_count];
}

static inline BytePtr *jfgDuckShootWinnerTexSlot(void) {
    return (BytePtr *)(void *)&gMod069_duckshootinit_data_4;
}

static inline OpaquePtr jfgDuckShootGetWinnerTex(void) {
    OpaquePtr *slot = (OpaquePtr *)(void *)&gMod069_duckshootinit_data_4;
    return *slot;
}

static inline void jfgDuckShootSetWinnerTex(OpaquePtr tex) {
    OpaquePtr *slot = (OpaquePtr *)(void *)&gMod069_duckshootinit_data_4;
    *slot = tex;
}

static inline s16 jfgDuckShootWinnerTexId(s32 player_idx) {
    const u8 *base = (const u8 *)(const void *)&gMod069_duckshootinit_data_4;
    const s16 *ids = (const s16 *)(const void *)(base + 0x18);
    return ids[player_idx];
}

static inline const char *jfgDuckShootLabelShots(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_9;
}

static inline const char *jfgDuckShootFmtShots(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_10;
}

static inline const char *jfgDuckShootLabelHits(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_11;
}

static inline const char *jfgDuckShootFmtHits(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_12;
}

static inline const char *jfgDuckShootLabelMisses(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_13;
}

static inline const char *jfgDuckShootFmtMisses(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_14;
}

static inline const char *jfgDuckShootLabelAmmo(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_15;
}

static inline const char *jfgDuckShootFmtAmmo(void) {
    return (const char *)(const void *)&gMod069_duckshootinit_data_16;
}

static inline JfgDuckShootMultiPlayer *jfgDuckShootMultiPlayers(void) {
    OpaquePtr raw = &multiPlayer;
    return raw;
}

static inline JfgDuckShootMultiPlayer **jfgDuckShootOrderedPlayers(void) {
    OpaquePtr raw = &orderedPlayers;
    return raw;
}

static inline JfgDuckShootObj *jfgDuckShootSetupShot(JfgDuckShootShotSetup *setup) {
    OpaquePtr raw = objSetupObject((s16 *)(void *)setup, 1);
    return raw;
}

static inline s32 jfgDuckShootHitVectorCheck(
    JfgDuckShootRayQuery *query,
    s32 count,
    BytePtr *candidates,
    JfgDuckShootHitResult **out_hits,
    JfgDuckShootObj *ignore_obj
) {
    BytePtr hit_bytes = NULL;
    s32 hit_count = hitVectorCheck(
        NULL,
        (s32 *)(void *)query,
        count,
        candidates,
        &hit_bytes,
        (f32 *)(void *)ignore_obj
    );
    *out_hits = (JfgDuckShootHitResult *)(void *)hit_bytes;
    return hit_count;
}

static inline void jfgDuckShootRotatePoint(const Vec3s *angles, Vec3f *point) {
    /* TODO: binary passes (1, &angles->x, point, point); game_api.h types pointListRPY(s32, s16 *). */
    f32 sx = Sinf((u32)(s32)angles->x);
    f32 cx = Cosf((s32)angles->x);
    f32 sy = Sinf((u32)(s32)angles->y);
    f32 cy = Cosf((s32)angles->y);
    f32 sz = Sinf((u32)(s32)angles->z);
    f32 cz = Cosf((s32)angles->z);
    f32 x1 = (point->x * cz) - (point->y * sz);
    f32 y1 = (point->y * cz) + (point->x * sz);
    f32 y2 = (y1 * cy) - (point->z * sy);
    f32 z2 = (point->z * cy) + (y1 * sy);

    point->x = (x1 * cx) + (z2 * sx);
    point->y = y2;
    point->z = (z2 * cx) - (x1 * sx);
}

static inline void jfgDuckShootRotateOffset(const Vec3s *angles, const Vec3f *src, Vec3f *dst) {
    /* TODO: binary passes (1, &angles->x, src, dst); game_api.h types pointListRPY(s32, s16 *). */
    Vec3f tmp = *src;
    jfgDuckShootRotatePoint(angles, &tmp);
    *dst = tmp;
}

static inline u32 jfgDuckShootToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_DUCKSHOOT_KSEG0_TO_SEG0;
}

static inline u32 jfgDuckShootRawAddrU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgDuckShootEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    cmd++;
    raw = cmd;
    *dl_cursor = raw;
}

static inline void jfgDuckShootScreenEffect(
    BytePtr *dl_cursor,
    s32 width,
    s32 height,
    u32 rgba_word
) {
    fxScreenEffect(
        dl_cursor,
        (s32)(intptr_t)otherScreen,
        width,
        height,
        0,
        0,
        width,
        height,
        (s32 *)(uintptr_t)rgba_word
    );
}

static inline const char *jfgDuckShootFrontText(s32 index) {
    return (const char *)(intptr_t)front_text[index];
}

static inline void jfgDuckShootPrintXY(
    BytePtr *dl_cursor,
    s32 x,
    s32 y,
    const char *text,
    s32 align_flags
) {
    /* TODO: binary passes (dl_cursor, x, y, text, align_flags); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align_flags;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)text);
}

static inline void jfgDuckShootDrawRect(
    BytePtr *dl_cursor,
    s16 x0,
    s16 y0,
    s16 x1,
    s32 y1,
    s32 alpha
) {
    /* TODO: binary passes (dl_cursor, x0, y0, x1, y1, alpha); game_api.h types frontDrawRectangle(s16, s16, s16, s32, s32). */
    (void)alpha;
    frontDrawRectangle((s16)(intptr_t)dl_cursor, x0, y0, (s32)x1, y1);
}

static inline JfgArcadeCamObj *jfgArcadeGetCamObj(void) {
    OpaquePtr raw = camGetPtr();
    return raw;
}

static inline JfgArcadeCamGlobals *jfgArcadeCamGlobals(void) {
    return (JfgArcadeCamGlobals *)(void *)&gMod075_arcadeinit_bss_1;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B14_H */
