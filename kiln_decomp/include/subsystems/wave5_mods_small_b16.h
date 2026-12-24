#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B16_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B16_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/minigames/mod_minigames_3_ops.c (batch wave5_mods_small_b16).
 */

/* Racing pickup & obstacle model IDs. */
#define JFG_RACE_MODEL_OIL_PICKUP       0x275
#define JFG_RACE_MODEL_BOMB_PICKUP      0x276
#define JFG_RACE_MODEL_OIL_SINGLE       0x1FB
#define JFG_RACE_MODEL_OIL_MULTI        0x278
#define JFG_RACE_MODEL_BOMB_HAZARD      0x279

/* Bitmask flags in raceGamePickups. */
#define JFG_RACE_PICKUP_FLAG_BOOST      0x01
#define JFG_RACE_PICKUP_FLAG_OIL        0x02
#define JFG_RACE_PICKUP_FLAG_BOMB       0x04

/* Racing pickup & obstacle tuning and audio constants. */
#define JFG_RACE_HIT_RADIUS             64.0f
#define JFG_RACE_ALPHA_INIT_CHECK       0x100
#define JFG_RACE_ALPHA_MAX              0xFF
#define JFG_RACE_ALPHA_FADE_STEP        8
#define JFG_RACE_FADE_OUT_THRESHOLD     0x40
#define JFG_RACE_RESPAWN_DELAY          0x168
#define JFG_RACE_ROT_SPEED_SHIFT        9
#define JFG_RACE_MAX_HIT_PLAYERS        8
#define JFG_RACE_SFX_PICKUP             0x193U
#define JFG_RACE_SFX_OIL_HIT            0x21DU
#define JFG_RACE_SFX_BOMB_EXPLODE       0x22U
#define JFG_RACE_SFX_PRIORITY           4U
#define JFG_RACE_BOMB_TRIGGER_IDX       2

/* Flopsy dog AI state constants and animation IDs. */
#define JFG_FLOPSY_STATE_COUNT          18
#define JFG_FLOPSY_STATE_ROAM           1
#define JFG_FLOPSY_STATE_PICK_DEST      2
#define JFG_FLOPSY_STATE_IDLE           3
#define JFG_FLOPSY_STATE_SIT            4
#define JFG_FLOPSY_STATE_BARK_SHORT     5
#define JFG_FLOPSY_STATE_CHASE_A        6
#define JFG_FLOPSY_STATE_CHASE_B        7
#define JFG_FLOPSY_STATE_WAIT_SHORT     8
#define JFG_FLOPSY_STATE_SNIFF_FLAG     9
#define JFG_FLOPSY_STATE_ALERT          10
#define JFG_FLOPSY_STATE_BARK_WAIT      11
#define JFG_FLOPSY_STATE_GROWL          17

#define JFG_FLOPSY_FLAG_SNIFFING        0x02U
#define JFG_FLOPSY_DEST_MAX_RETRIES     9
#define JFG_FLOPSY_ANIM_GROUP_BODY      3
#define JFG_FLOPSY_ANIM_GROUP_HEAD      0x0B
#define JFG_FLOPSY_ANIM_WALK            0x0B
#define JFG_FLOPSY_ANIM_RUN             0x0D
#define JFG_FLOPSY_ANIM_IDLE            0x0E
#define JFG_FLOPSY_ANIM_GROWL           0x15
#define JFG_FLOPSY_ANIM_BARK            0x26
#define JFG_FLOPSY_ANIM_HOWL            0x29
#define JFG_FLOPSY_ANIM_LISTEN          0x2A
#define JFG_FLOPSY_ANIM_SIT             0x36

/* Sprint racer state prefix holding player index. */
typedef struct JfgRacePlayerState {
    s8 player_idx;                  /* 0x00 */
} JfgRacePlayerState;

STATIC_ASSERT(offsetof(JfgRacePlayerState, player_idx) == 0x00, "JfgRacePlayerState.player_idx offset mismatch");

/* Sprint racer object prefix with typed state pointer at +0x68. */
typedef struct JfgRacePlayerObj {
    u8 reserved_00[0x68];           /* 0x00..0x67 */
    JfgRacePlayerState *state;      /* 0x68 */
} JfgRacePlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRacePlayerObj, state) == 0x68, "JfgRacePlayerObj.state offset mismatch");
#endif

/* Racing track pickup object layout. */
typedef struct Wave5ModsSmallJfgRacePickupObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    u8 reserved_04[0x08];           /* 0x04..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x32];           /* 0x18..0x49 */
    s16 model_id;                   /* 0x4A */
    u8 reserved_4C[0x3C];           /* 0x4C..0x87 */
    s32 timer;                      /* 0x88 */
    s32 alpha;                      /* 0x8C */
} Wave5ModsSmallJfgRacePickupObj;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRacePickupObj, pos) == 0x0C, "JfgRacePickupObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRacePickupObj, model_id) == 0x4A, "JfgRacePickupObj.model_id offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRacePickupObj, timer) == 0x88, "JfgRacePickupObj.timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgRacePickupObj, alpha) == 0x8C, "JfgRacePickupObj.alpha offset mismatch");

/* Setup record passed to raceobstacleInit. */
typedef struct JfgRaceObstacleSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    s16 lifetime;                   /* 0x0A */
    OpaquePtr owner_obj;            /* 0x0C */
} JfgRaceObstacleSetup;

STATIC_ASSERT(offsetof(JfgRaceObstacleSetup, lifetime) == 0x0A, "JfgRaceObstacleSetup.lifetime offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRaceObstacleSetup, owner_obj) == 0x0C, "JfgRaceObstacleSetup.owner_obj offset mismatch");
#endif

/* Per-instance state stored at raceobstacle->state (+0x68). */
typedef struct JfgRaceObstacleState {
    s32 lifetime;                   /* 0x00 */
    OpaquePtr owner_obj;            /* 0x04 */
} JfgRaceObstacleState;

STATIC_ASSERT(offsetof(JfgRaceObstacleState, lifetime) == 0x00, "JfgRaceObstacleState.lifetime offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRaceObstacleState, owner_obj) == 0x04, "JfgRaceObstacleState.owner_obj offset mismatch");
#endif

/* Racing track obstacle (oil slick / bomb) object layout. */
typedef struct JfgRaceObstacleObj {
    u8 reserved_00[0x08];           /* 0x00..0x07 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x32];           /* 0x18..0x49 */
    s16 model_id;                   /* 0x4A */
    u8 reserved_4C[0x1C];           /* 0x4C..0x67 */
    JfgRaceObstacleState *state;    /* 0x68 */
    u8 reserved_6C[0x18];           /* 0x6C..0x83 */
    s32 runtime_flags;              /* 0x84 */
    s32 reserved_88;                /* 0x88 */
    s32 alpha;                      /* 0x8C */
} JfgRaceObstacleObj;

STATIC_ASSERT(offsetof(JfgRaceObstacleObj, scale) == 0x08, "JfgRaceObstacleObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObstacleObj, pos) == 0x0C, "JfgRaceObstacleObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObstacleObj, model_id) == 0x4A, "JfgRaceObstacleObj.model_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRaceObstacleObj, state) == 0x68, "JfgRaceObstacleObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObstacleObj, runtime_flags) == 0x84, "JfgRaceObstacleObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObstacleObj, alpha) == 0x8C, "JfgRaceObstacleObj.alpha offset mismatch");
#endif

/* Squaddie region state accessed through Flopsy's squad object. */
typedef struct JfgFlopsySquadState {
    u8 reserved_00[0x7A];           /* 0x00..0x79 */
    s8 region_idx;                  /* 0x7A */
} JfgFlopsySquadState;

STATIC_ASSERT(offsetof(JfgFlopsySquadState, region_idx) == 0x7A, "JfgFlopsySquadState.region_idx offset mismatch");

/* Squaddie parent object linked from Flopsy state (+0x24). */
typedef struct JfgFlopsySquadObj {
    u8 reserved_00[0x68];           /* 0x00..0x67 */
    JfgFlopsySquadState *state;     /* 0x68 */
} JfgFlopsySquadObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlopsySquadObj, state) == 0x68, "JfgFlopsySquadObj.state offset mismatch");
#endif

/* Flopsy dog AI runtime state stored at obj->state (+0x68). */
typedef struct Wave5ModsSmallJfgFlopsyState {
    u8 reserved_00;                 /* 0x00 */
    u8 flags_01;                    /* 0x01 */
    u8 reserved_02[0x22];           /* 0x02..0x23 */
    JfgFlopsySquadObj *squad_obj;   /* 0x24 */
    u8 reserved_28[0x10];           /* 0x28..0x37 */
    f32 target_x;                   /* 0x38 */
    f32 reserved_3C;                /* 0x3C */
    f32 target_z;                   /* 0x40 */
    u8 reserved_44[0x0C];           /* 0x44..0x4F */
    u8 timer;                       /* 0x50 */
    u8 idle_variant;                /* 0x51 */
    u8 move_speed;                  /* 0x52 */
    s8 turn_delta;                  /* 0x53 */
} Wave5ModsSmallJfgFlopsyState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, flags_01) == 0x01, "JfgFlopsyState.flags_01 offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, squad_obj) == 0x24, "JfgFlopsyState.squad_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, target_x) == 0x38, "JfgFlopsyState.target_x offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, target_z) == 0x40, "JfgFlopsyState.target_z offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, timer) == 0x50, "JfgFlopsyState.timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, idle_variant) == 0x51, "JfgFlopsyState.idle_variant offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, move_speed) == 0x52, "JfgFlopsyState.move_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyState, turn_delta) == 0x53, "JfgFlopsyState.turn_delta offset mismatch");
#endif

/* Flopsy dog object layout. */
typedef struct Wave5ModsSmallJfgFlopsyObj {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x50];           /* 0x18..0x67 */
    Wave5ModsSmallJfgFlopsyState *state;          /* 0x68 */
} Wave5ModsSmallJfgFlopsyObj;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyObj, pos) == 0x0C, "JfgFlopsyObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFlopsyObj, state) == 0x68, "JfgFlopsyObj.state offset mismatch");
#endif

/* Allowed-source-state bitmasks per Flopsy state from mod_146_flopsydogfoodgone .rodata. */
static const u32 kFlopsyStatePriorityMask[JFG_FLOPSY_STATE_COUNT] = {
    0x00001001U, 0x00001FFFU, 0x00001BE3U, 0x00001003U,
    0x00001009U, 0x00001003U, 0x00001021U, 0x0000107BU,
    0x00001081U, 0x000011FBU, 0x00001003U, 0x00001401U,
    0x00001401U, 0x00011BFFU, 0x00033FFFU, 0x00037FFFU,
    0x00001BE7U, 0x00013FFFU
};

/* Zero-cast ABI adapters bridging game_api.h signatures. */

static inline s32 jfgMinigamesF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgMinigamesPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgMinigamesF32Bits(pos.x), pos.y, jfgMinigamesF32Bits(pos.z), priority, handle_out);
}

static inline s32 jfgMinigamesHitPlayer(Vec3f pos, f32 radius, s32 mode, OpaquePtr *out_hits) {
    /* TODO: binary passes OpaquePtr *out_hits as 6th arg; game_api.h types hitPlayer arg 5 as s32. */
    return hitPlayer(pos.x, pos.y, pos.z, radius, mode, (s32)(intptr_t)out_hits);
}

static inline s32 jfgFlopsyIsPointInRegionIdx(f32 x, f32 z, s32 region_idx) {
    /* TODO: binary passes (x, z, region_idx) in ($f12, $f14, $a2); game_api.h types IsPointInRegionIdx(s32). */
    (void)z;
    (void)region_idx;
    return IsPointInRegionIdx(jfgMinigamesF32Bits(x));
}

static inline s32 jfgFlopsyDoesLineCrossRegionIdx(f32 x0, f32 z0, f32 x1, f32 z1, s32 region_idx, u8 flags) {
    /* TODO: binary passes (x0, z0, x1, z1, region_idx, 0, -1, 0xFF); game_api.h types DoesLineCrossRegionIdx(s32, s32, s32, f32, f32, u8). */
    (void)z0;
    return DoesLineCrossRegionIdx(
        jfgMinigamesF32Bits(x0),
        jfgMinigamesF32Bits(z0),
        jfgMinigamesF32Bits(x1),
        z1,
        (f32)region_idx,
        flags);
}

static inline f32 jfgFlopsySinf(s16 angle) {
    return Sinf((u32)(s32)angle);
}

static inline f32 jfgFlopsyCosf(s16 angle) {
    return Cosf((s32)angle);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B16_H */
