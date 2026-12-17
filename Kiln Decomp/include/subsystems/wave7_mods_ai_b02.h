#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B02_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, lookup tables, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_11_helpers.c (mod_029_girlmagicfog) and
 * src/game/modules/ai/mod_ai_11_ops.c (mod_022_sidekickpadfree)
 * (batch wave7_mods_ai_b02).
 *
 * TODO (shared header / symbol_addrs.txt notes):
 * - 0x8106BF28 (11 x s16 reward object type IDs) sits between
 *   gMod022_sidekickpadfree_data_3 and _data_4 (unnamed in symbol_addrs.txt).
 * - mainPlayerCollected in game_api.h is (s32, s32), whereas the N64 binary
 *   passes (s32 player_idx, s32 char_idx, s32 item_id) in $a0/$a1/$a2.
 * - Several mod_022/mod_029 globals in jfg_overlay_globals.h are typed as s32
 *   instead of f32/s16/s8 (gMod029_girlmagicfog_bss_5..8, 10..14;
 *   gMod022_sidekickpadfree_data_7, 12, 13, 15, 16; bss_6, 7).
 */

/* --- Girl Magic (mod_029_girlmagicfog) Constants --- */
typedef enum JfgGirlMagicState {
    JFG_GIRL_MAGIC_IDLE   = 0,
    JFG_GIRL_MAGIC_START  = 1,
    JFG_GIRL_MAGIC_CHARGE = 2,
    JFG_GIRL_MAGIC_SEARCH = 3,
    JFG_GIRL_MAGIC_STRIKE = 4,
    JFG_GIRL_MAGIC_FINISH = 5
} JfgGirlMagicState;

#define JFG_GIRL_MAGIC_ENEMY_TYPE        0x18
#define JFG_GIRL_MAGIC_EFFECT_TYPE       0x56
#define JFG_GIRL_MAGIC_EFFECT_PARAM_B    0x40
#define JFG_GIRL_MAGIC_FLAG_HIDDEN       0x400
#define JFG_GIRL_MAGIC_CHARGE_FRAMES     0xB4
#define JFG_GIRL_MAGIC_STRIKE_FRAMES     0x3C
#define JFG_GIRL_MAGIC_COOLDOWN_FRAMES   0x78
#define JFG_GIRL_MAGIC_FINISH_FRAMES     0xB4
#define JFG_GIRL_MAGIC_HEIGHT_MASK       0x800
#define JFG_GIRL_MAGIC_EXPLOSION_TYPE    0x0C
#define JFG_GIRL_MAGIC_EXPLOSION_BLAST   0x0F
#define JFG_GIRL_MAGIC_DAMAGE            0x5000
#define JFG_GIRL_MAGIC_SFX_CAST          0xF1
#define JFG_GIRL_MAGIC_SFX_HIT           0x22U
#define JFG_GIRL_MAGIC_SND_FLAGS         4U
#define JFG_GIRL_MAGIC_RAND_MAX          0x10000
#define JFG_GIRL_MAGIC_YAW_HALF_TURN     0x8000
#define JFG_GIRL_MAGIC_FOG_FADE_SEC      2.75f
#define JFG_GIRL_MAGIC_SKY_OFFSET_Y      2000.0f
#define JFG_GIRL_MAGIC_HIT_OFFSET_Y      8.0f
#define JFG_GIRL_MAGIC_CUT_DIST          75.0f
#define JFG_GIRL_MAGIC_CUT_HEIGHT        400.0f
#define JFG_GIRL_MAGIC_CUT_DURATION_SEC  4.0f
#define JFG_GIRL_MAGIC_STRIKE_DIVISOR    60.0f
#define JFG_GIRL_MAGIC_CAM_HEIGHT_OFF    45.0f
#define JFG_GIRL_MAGIC_CAM_TARGET_DIST   100.0f
#define JFG_GIRL_MAGIC_CAM_TARGET_HEIGHT 180.0f
#define JFG_GIRL_MAGIC_CAM_YAW_ACCEL     0x1F
#define JFG_GIRL_MAGIC_CAM_YAW_MAX       0x10F
#define JFG_GIRL_MAGIC_CAM_ROT_DAMP      0.875f

/* --- Sidekick Pad / Robot Mission (mod_022_sidekickpadfree) Constants --- */
#define JFG_ROBOT_MEDAL_TIERS            5
#define JFG_ROBOT_SCORE_COUNT            4
#define JFG_ROBOT_REWARD_TABLE_LEN       11
#define JFG_ROBOT_TICKS_PER_SEC          0x3C
#define JFG_ROBOT_PAD_OBJ_TYPE           0x5D

#define JFG_ROBOT_RANK_BONUS_MIN         4
#define JFG_ROBOT_RANK_MISSION0_BONUS    6
#define JFG_ROBOT_RANK_MISSION1_BONUS    7
#define JFG_ROBOT_RANK_MISSION2_BONUS    8
#define JFG_ROBOT_RANK_MISSION3_BONUS    9
#define JFG_ROBOT_RANK_ALL_GOLD_BONUS    10
#define JFG_ROBOT_RANK_MAX_SCORE         5

#define JFG_ROBOT_FLAG_M0_REWARDED       0x01U
#define JFG_ROBOT_FLAG_M3_REWARDED       0x04U
#define JFG_ROBOT_ENGINE_FLAG_ALL_GOLD   0x20000

#define JFG_ROBOT_GAME_FLAG_ALL_GOLD     0x11
#define JFG_ROBOT_GAME_FLAG_M1_CHECK     0x20
#define JFG_ROBOT_GAME_FLAG_M0_REWARD    0x49
#define JFG_ROBOT_GAME_FLAG_M3_REWARD    0x4B
#define JFG_ROBOT_ITEM_M1_REWARD         0x1A
#define JFG_ROBOT_ITEM_M2_REWARD         0x1B

#define JFG_ROBOT_SCORE_STATUS_NONE      0
#define JFG_ROBOT_SCORE_STATUS_CLEAR     1
#define JFG_ROBOT_SCORE_STATUS_BEST      2

#define JFG_ROBOT_PAUSE_MAIN_MENU        2
#define JFG_ROBOT_PAUSE_CONFIRM_QUIT     5
#define JFG_ROBOT_PAUSE_OPT_COUNT        3
#define JFG_ROBOT_PAUSE_JOY_ACCEPT       0x9000U
#define JFG_ROBOT_PAUSE_JOY_CANCEL       0x4000U
#define JFG_ROBOT_PAUSE_JOY_CYCLE        0x2000U
#define JFG_ROBOT_SFX_MENU_SELECT        0x16B
#define JFG_ROBOT_SFX_MENU_MOVE          0x16C
#define JFG_ROBOT_PLAYER_STATE_EXIT      5

#define JFG_ROBOT_WIN_FULL_X0            0
#define JFG_ROBOT_WIN_FULL_Y0            0
#define JFG_ROBOT_WIN_FULL_X1            0x140
#define JFG_ROBOT_WIN_FULL_Y1            0xF0
#define JFG_ROBOT_WIN_PAUSE_X0           0x18
#define JFG_ROBOT_WIN_PAUSE_Y0           0x1E
#define JFG_ROBOT_WIN_PAUSE_X1           0xA8
#define JFG_ROBOT_WIN_PAUSE_Y1           0x8A
#define JFG_ROBOT_WIN_OPEN_FRAMES        0x20

#define JFG_ROBOT_CAM_YAW_HALF_TURN      0x8000
#define JFG_ROBOT_CAM_HEIGHT_OFF         50.0f
#define JFG_ROBOT_CAM_TARGET_DIST        200.0f
#define JFG_ROBOT_CAM_TARGET_HEIGHT      75.0f
#define JFG_ROBOT_CAM_YAW_ACCEL          0x0C
#define JFG_ROBOT_CAM_YAW_MAX            0xC0
#define JFG_ROBOT_CAM_INIT_TIMER         0x12C
#define JFG_ROBOT_CAM_ROT_DAMP           0.875f

#define JFG_ROBOT_PAD_BOB_AMP            8.0f
#define JFG_ROBOT_PAD_HOVER_CHAR1        45.0f
#define JFG_ROBOT_PAD_HOVER_CHAR2        55.0f
#define JFG_ROBOT_PAD_HOVER_OTHER        47.5f

/* Reward object type table at 0x8106BF28 (indexed by rank 0..10). */
static const s16 sRobotRewardObjTypes[JFG_ROBOT_REWARD_TABLE_LEN] = {
    -1, 579, 578, 577, 576, 39, 3, 589, 373, 3, 94
};

/* --- Typed Object / State Slices --- */

/* Hitbox block attached to enemy objects (obj->hitbox at +0x4C). */
typedef struct JfgGirlEnemyHitbox {
    u8 reserved_00[6];          /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 reserved_08[0x34];       /* 0x08..0x3B */
    s32 hit_timer;              /* 0x3C */
} JfgGirlEnemyHitbox;

STATIC_ASSERT(offsetof(JfgGirlEnemyHitbox, hp) == 0x06, "JfgGirlEnemyHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlEnemyHitbox, hit_timer) == 0x3C, "JfgGirlEnemyHitbox.hit_timer offset mismatch");

/* Object instance slice shared by Lupus/Vela magic, targets, and cameras. */
typedef struct JfgGirlMagicObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[8];          /* 0x18..0x1F */
    f32 vel_y;                  /* 0x20 */
    u8 reserved_24[0x18];       /* 0x24..0x3B */
    s32 owner_obj_3C;               /* 0x3C */
    u8 reserved_40[8];          /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgGirlEnemyHitbox *hitbox; /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgGirlMagicObj;

STATIC_ASSERT(offsetof(JfgGirlMagicObj, flags_06) == 0x06, "JfgGirlMagicObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, pos) == 0x0C, "JfgGirlMagicObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, vel_y) == 0x20, "JfgGirlMagicObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, owner_obj_3C) == 0x3C, "JfgGirlMagicObj.owner_obj_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, obj_type) == 0x48, "JfgGirlMagicObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, model_id) == 0x4A, "JfgGirlMagicObj.model_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlMagicObj, hitbox) == 0x4C, "JfgGirlMagicObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, state_ptr) == 0x68, "JfgGirlMagicObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObj, runtime_flags) == 0x84, "JfgGirlMagicObj.runtime_flags offset mismatch");
#endif

/* Player controller state slice used by girlUpdateMagic. */
typedef struct JfgGirlMagicPlayerState {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    f32 move_timer;             /* 0x04 */
    u8 reserved_08[0x195];      /* 0x08..0x19C */
    u8 magic_state;             /* 0x19D */
    u8 reserved_19E[0x3CA];     /* 0x19E..0x567 */
    u8 disable_magic;           /* 0x568 */
} JfgGirlMagicPlayerState;

STATIC_ASSERT(offsetof(JfgGirlMagicPlayerState, move_timer) == 0x04, "JfgGirlMagicPlayerState.move_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicPlayerState, magic_state) == 0x19D, "JfgGirlMagicPlayerState.magic_state offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicPlayerState, disable_magic) == 0x568, "JfgGirlMagicPlayerState.disable_magic offset mismatch");

/* Setup block passed to objSetupObject when spawning the magic bolt object. */
typedef struct JfgGirlMagicObjSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 param_0A;                /* 0x0A */
    s8 param_0B;                /* 0x0B */
    s8 param_0C;                /* 0x0C */
    s8 param_0D;                /* 0x0D */
} JfgGirlMagicObjSetup;

STATIC_ASSERT(offsetof(JfgGirlMagicObjSetup, pos_x) == 0x04, "JfgGirlMagicObjSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlMagicObjSetup, param_0B) == 0x0B, "JfgGirlMagicObjSetup.param_0B offset mismatch");

/* 6-byte Floyd medal tier threshold entry in mission descriptor. */
typedef struct JfgRobotMedalTier {
    u16 max_time_sec;           /* 0x00 */
    u8 min_collected;           /* 0x02 */
    u8 min_destroyed;           /* 0x03 */
    u16 required_flags;         /* 0x04 */
} JfgRobotMedalTier;

STATIC_ASSERT(sizeof(JfgRobotMedalTier) == 6, "JfgRobotMedalTier must be 6 bytes");

/* Floyd mission descriptor pointed to by gMod022_sidekickpadfree_data_6. */
typedef struct JfgRobotMissionDesc {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    JfgRobotMedalTier tiers[JFG_ROBOT_MEDAL_TIERS]; /* 0x1C..0x39 */
} JfgRobotMissionDesc;

STATIC_ASSERT(offsetof(JfgRobotMissionDesc, tiers) == 0x1C, "JfgRobotMissionDesc.tiers offset mismatch");

/* Pad info descriptor passed to sidekickpadfree_step_8. */
typedef struct JfgRobotPadInfo {
    s8 player_idx;              /* 0x00 */
    s8 char_id;                 /* 0x01 */
} JfgRobotPadInfo;

/* Game progress slice returned by mainGetGame(). */
typedef struct JfgRobotGameProgress {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    u8 robot_scores[JFG_ROBOT_SCORE_COUNT]; /* 0x28..0x2B */
} JfgRobotGameProgress;

STATIC_ASSERT(offsetof(JfgRobotGameProgress, robot_scores) == 0x28, "JfgRobotGameProgress.robot_scores offset mismatch");

/* Player state slice used by robotPauseUpdate and sidekickpadMovePlayer. */
typedef struct JfgRobotPlayerState {
    u8 reserved_00;             /* 0x00 */
    s8 char_id;                 /* 0x01 */
    u8 reserved_02[0x10B];      /* 0x02..0x10C */
    s8 action_state;            /* 0x10D */
    u8 reserved_10E[0x486];     /* 0x10E..0x593 */
    f32 hover_blend;            /* 0x594 */
} JfgRobotPlayerState;

STATIC_ASSERT(offsetof(JfgRobotPlayerState, char_id) == 0x01, "JfgRobotPlayerState.char_id offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotPlayerState, action_state) == 0x10D, "JfgRobotPlayerState.action_state offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotPlayerState, hover_blend) == 0x594, "JfgRobotPlayerState.hover_blend offset mismatch");

/* Sidekick pad object state slice (pad_obj->state_ptr). */
typedef struct JfgRobotPadState {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    u8 bob_phase;               /* 0x18 */
} JfgRobotPadState;

STATIC_ASSERT(offsetof(JfgRobotPadState, bob_phase) == 0x18, "JfgRobotPadState.bob_phase offset mismatch");

/* Reward object setup descriptor passed to objSetupObject. */
typedef struct JfgRobotRewardSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgRobotRewardSetup;

STATIC_ASSERT(offsetof(JfgRobotRewardSetup, pos_x) == 0x04, "JfgRobotRewardSetup.pos_x offset mismatch");

/* --- Zero-Cast ABI & Overlay-Global Adapters --- */

static inline s32 jfgAiFloatBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline JfgGirlMagicObj *jfgGirlControlCamObj(void) {
    return (JfgGirlMagicObj *)(uintptr_t)controlcam;
}

static inline JfgGirlMagicObj *jfgGirlCamListObj(void) {
    return (JfgGirlMagicObj *)(void *)camGetListPtr();
}

static inline JfgGirlMagicObj * const *jfgGirlObjList(s32 *start_idx, s32 *count) {
    return (JfgGirlMagicObj * const *)(void *)objGetObjList(start_idx, count);
}

static inline JfgGirlMagicObj *jfgGirlSetupMagicObj(JfgGirlMagicObjSetup *setup, s32 flag) {
    return (JfgGirlMagicObj *)(void *)objSetupObject((s16 *)(void *)setup, flag);
}

static inline f32 jfgGirlHeightAt(BytePtr heights_raw) {
    f32 * const *heights = (f32 * const *)(void *)heights_raw;
    return *heights[0];
}

static inline void jfgGirlExplosionStart(s16 explosion_type, s16 pos_x, s16 pos_y, s16 pos_z, s32 blast_type, OpaquePtr owner) {
    explosionStart(explosion_type, pos_x, pos_y, pos_z, blast_type, (s32)(intptr_t)owner);
}

/* mod_029_girlmagicfog BSS typed accessors (fields declared as s32 in jfg_overlay_globals.h). */
static inline f32 jfgGirlGetTargetX(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_5, sizeof(val));
    return val;
}

static inline void jfgGirlSetTargetX(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_5, &val, sizeof(val));
}

static inline f32 jfgGirlGetTargetY(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_6, sizeof(val));
    return val;
}

static inline void jfgGirlSetTargetY(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_6, &val, sizeof(val));
}

static inline f32 jfgGirlGetTargetZ(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_7, sizeof(val));
    return val;
}

static inline void jfgGirlSetTargetZ(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_7, &val, sizeof(val));
}

static inline f32 jfgGirlGetCamCenterX(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_8, sizeof(val));
    return val;
}

static inline void jfgGirlSetCamCenterX(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_8, &val, sizeof(val));
}

static inline f32 jfgGirlGetCamCenterZ(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_10, sizeof(val));
    return val;
}

static inline void jfgGirlSetCamCenterZ(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_10, &val, sizeof(val));
}

static inline f32 jfgGirlGetCamDist(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_11, sizeof(val));
    return val;
}

static inline void jfgGirlSetCamDist(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_11, &val, sizeof(val));
}

static inline f32 jfgGirlGetCamHeight(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod029_girlmagicfog_bss_12, sizeof(val));
    return val;
}

static inline void jfgGirlSetCamHeight(f32 val) {
    memcpy(&gMod029_girlmagicfog_bss_12, &val, sizeof(val));
}

static inline s16 jfgGirlGetCamYaw(void) {
    s16 val = 0;
    memcpy(&val, &gMod029_girlmagicfog_bss_13, sizeof(val));
    return val;
}

static inline void jfgGirlSetCamYaw(s16 val) {
    memcpy(&gMod029_girlmagicfog_bss_13, &val, sizeof(val));
}

static inline s16 jfgGirlGetCamYawSpeed(void) {
    s16 val = 0;
    memcpy(&val, &gMod029_girlmagicfog_bss_14, sizeof(val));
    return val;
}

static inline void jfgGirlSetCamYawSpeed(s16 val) {
    memcpy(&gMod029_girlmagicfog_bss_14, &val, sizeof(val));
}

/* mod_022_sidekickpadfree helpers & typed accessors. */
static inline JfgGirlMagicObj * const *jfgRobotObjList(s32 *start_idx, s32 *count) {
    return (JfgGirlMagicObj * const *)(void *)objGetObjList(start_idx, count);
}

static inline JfgGirlMagicObj *jfgRobotGetPlayerObj(s32 player_idx) {
    return (JfgGirlMagicObj *)(intptr_t)objGetPlayerNo(player_idx);
}

static inline void jfgRobotClearScreen(void) {
    setupClearScreen((BytePtr)(void *)&gMod022_sidekickpadfree_data_4);
}

static inline OpaquePtr jfgRobotSetupRewardObj(JfgRobotRewardSetup *setup, s32 flag) {
    return (OpaquePtr)objSetupObject((s16 *)(void *)setup, flag);
}

static inline void jfgRobotMainPlayerCollected(s32 player_idx, s32 char_idx, s32 item_id) {
    /* TODO: game_api.h omits player_idx ($a0) on mainPlayerCollected; binary passes (player_idx, char_idx, item_id). */
    (void)player_idx;
    mainPlayerCollected(char_idx, item_id);
}

static inline s8 jfgRobotGetRank(void) {
    s8 val = 0;
    memcpy(&val, &gMod022_sidekickpadfree_data_7, sizeof(val));
    return val;
}

static inline void jfgRobotSetRank(s8 val) {
    memcpy(&gMod022_sidekickpadfree_data_7, &val, sizeof(val));
}

static inline void jfgRobotSetCamTimer(s16 val) {
    memcpy(&gMod022_sidekickpadfree_data_12, &val, sizeof(val));
}

static inline void jfgRobotSetPauseActive(s16 val) {
    memcpy(&gMod022_sidekickpadfree_data_13, &val, sizeof(val));
}

static inline u8 jfgRobotGetMenuOpt(void) {
    u8 val = 0;
    memcpy(&val, &gMod022_sidekickpadfree_data_15, sizeof(val));
    return val;
}

static inline void jfgRobotSetMenuOpt(u8 val) {
    memcpy(&gMod022_sidekickpadfree_data_15, &val, sizeof(val));
}

static inline s8 jfgRobotGetPauseMode(void) {
    s8 val = 0;
    memcpy(&val, &gMod022_sidekickpadfree_data_16, sizeof(val));
    return val;
}

static inline void jfgRobotSetPauseMode(s8 val) {
    memcpy(&gMod022_sidekickpadfree_data_16, &val, sizeof(val));
}

static inline s16 jfgRobotGetCamYaw(void) {
    s16 val = 0;
    memcpy(&val, &gMod022_sidekickpadfree_bss_6, sizeof(val));
    return val;
}

static inline void jfgRobotSetCamYaw(s16 val) {
    memcpy(&gMod022_sidekickpadfree_bss_6, &val, sizeof(val));
}

static inline s16 jfgRobotGetCamYawSpeed(void) {
    s16 val = 0;
    memcpy(&val, &gMod022_sidekickpadfree_bss_7, sizeof(val));
    return val;
}

static inline void jfgRobotSetCamYawSpeed(s16 val) {
    memcpy(&gMod022_sidekickpadfree_bss_7, &val, sizeof(val));
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B02_H */
