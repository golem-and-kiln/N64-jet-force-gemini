#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B01_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B01_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, lookup tables, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_10_ops.c and src/game/modules/ai/mod_ai_11.c
 * (batch wave7_mods_ai_b01, overlay mod_022_sidekickpadfree).
 */

/* N64 KSEG0 -> Segment-0 conversion base and display-list command opcodes. */
#define JFG_ROBOT_KSEG0_WRAP_BASE         0x80000000U
#define JFG_ROBOT_SEG0_ADDR_MASK          0x00FFFFFFU
#define JFG_ROBOT_DL_CMD_DL               0x06000000U
#define JFG_ROBOT_DL_CMD_MOVEMEM          0xBF000000U
#define JFG_ROBOT_DL_CMD_ENDDL            0xBF000000U
#define JFG_ROBOT_DL_CMD_SETSCISSOR       0xED000000U
#define JFG_ROBOT_DL_CMD_TEXRECT          0xF6000000U
#define JFG_ROBOT_DL_CMD_RDPPIPESYNC      0xE7000000U
#define JFG_ROBOT_DL_CMD_SETPRIMCOLOR     0xFA000000U
#define JFG_ROBOT_DL_CMD_SETENVCOLOR      0xFB000000U
#define JFG_ROBOT_DL_CMD_TEX_SETUP        0x02000050U

#define JFG_ROBOT_COLOR_WHITE             0xFFFFFFFFU
#define JFG_ROBOT_COLOR_GHOST_A           0xFF555555U
#define JFG_ROBOT_COLOR_GHOST_B           0xFFAAAAAAU

/* Sidekick pad control states (pad_state->menu_state). */
#define JFG_SIDEKICK_STATE_IDLE           0U
#define JFG_SIDEKICK_STATE_OPEN_DELAY     1U
#define JFG_SIDEKICK_STATE_WINDOW_OPEN    2U
#define JFG_SIDEKICK_STATE_FADE_IN        3U
#define JFG_SIDEKICK_STATE_READY          4U
#define JFG_SIDEKICK_STATE_START_DELAY    5U
#define JFG_SIDEKICK_STATE_CANCEL_DELAY   6U
#define JFG_SIDEKICK_STATE_IN_MISSION     7U
#define JFG_SIDEKICK_STATE_RESULTS        8U
#define JFG_SIDEKICK_STATE_RETRY_FADE     9U
#define JFG_SIDEKICK_STATE_EXIT_DELAY     10U
#define JFG_SIDEKICK_STATE_LEVEL_EXIT     11U
#define JFG_SIDEKICK_STATE_COUNT          12U

/* Player robot control modes (player_state->robot_mode). */
#define JFG_ROBOT_MODE_NONE               0U
#define JFG_ROBOT_MODE_ACTIVE             1U
#define JFG_ROBOT_MODE_PAD_MENU           2U
#define JFG_ROBOT_MODE_FINISHED           3U
#define JFG_ROBOT_MODE_EXIT               4U
#define JFG_ROBOT_MODE_ABORTED            5U

/* Robot mission constants, object types, controller masks, audio, and UI layout. */
#define JFG_ROBOT_MISSION_FREE_PLAY       5U
#define JFG_ROBOT_MISSION_LEVEL_4_OUT     0x134
#define JFG_ROBOT_MISSION_LEVEL_5_OUT     0x157
#define JFG_ROBOT_FREE_PAD_MIN_HP         0x100
#define JFG_ROBOT_PAUSE_DISABLE_FRAMES    ((s16)10)
#define JFG_ROBOT_PLAYER_END_GUARD        ((s16)10)
#define JFG_ROBOT_DELAY_FADE_FRAMES       15
#define JFG_ROBOT_FADE_ALPHA_DONE         0xFF
#define JFG_ROBOT_FADE_STEP               8
#define JFG_ROBOT_WINDOW_FULL_W           0x140
#define JFG_ROBOT_WINDOW_FULL_H           0xF0
#define JFG_ROBOT_WINDOW_X0               0x18
#define JFG_ROBOT_WINDOW_Y0               0x1E
#define JFG_ROBOT_WINDOW_X1               0xA8
#define JFG_ROBOT_WINDOW_Y1               0x8A
#define JFG_ROBOT_WINDOW_STEPS            0x20

#define JFG_ROBOT_JOY_CONFIRM_MASK        0x9000U
#define JFG_ROBOT_JOY_START_MASK          0x8000U
#define JFG_ROBOT_JOY_CANCEL_MASK         0x4000U
#define JFG_ROBOT_JOY_PAGE_MASK           0x2000U

#define JFG_ROBOT_SFX_SELECT              0x16B
#define JFG_ROBOT_SFX_PAGE                0x16C
#define JFG_ROBOT_SFX_PAD_HUM             0xFCU
#define JFG_ROBOT_TUNE_MISSION            0x59U
#define JFG_ROBOT_TUNE_FULL_VOL           0x7F
#define JFG_ROBOT_DITTY_RECORD            0x2B
#define JFG_ROBOT_DITTY_CLEAR             0x0F

#define JFG_ROBOT_OBJ_GLASS               0x4E
#define JFG_ROBOT_OBJ_ANIM_SWITCH         0x60
#define JFG_ROBOT_OBJ_TARGET              0x66
#define JFG_ROBOT_OBJ_COLLECTABLE         0x67
#define JFG_ROBOT_OBJ_START_NODE          0x68
#define JFG_ROBOT_FLAG_GLASS_HIDDEN       0x400

#define JFG_ROBOT_PAGE_PRIMARY            0U
#define JFG_ROBOT_PAGE_BONUS              1U
#define JFG_ROBOT_PAGE_SUMMARY            2U
#define JFG_ROBOT_PAGE_COUNT              3U

#define JFG_ROBOT_RANK_NONE               (-1)
#define JFG_ROBOT_RANK_GHOST              5
#define JFG_ROBOT_RANK_SIX                6
#define JFG_ROBOT_RANK_SEVEN              7
#define JFG_ROBOT_RANK_EIGHT              8
#define JFG_ROBOT_RANK_NINE               9
#define JFG_ROBOT_RANK_TEN                10

#define JFG_ROBOT_UI_FONT_ID              ((s8)2)
#define JFG_ROBOT_UI_ALIGN_CENTER         4
#define JFG_ROBOT_UI_ALIGN_BUTTON         8
#define JFG_ROBOT_UI_ALIGN_RANK           0x0C
#define JFG_ROBOT_TEXT_NONE_IDX           (0x55C / 4)
#define JFG_ROBOT_TEXT_OBJECTIVES_IDX     (0x754 / 4)
#define JFG_ROBOT_TEXT_COLLECTED_IDX      (0x80C / 4)
#define JFG_ROBOT_TEXT_DESTROYED_IDX      (0x810 / 4)
#define JFG_ROBOT_TEXT_PRIMARY_IDX        0x1D6
#define JFG_ROBOT_TEXT_BONUS_IDX          0x1D7

#define JFG_ROBOT_UPDATE_COLLECTED        0
#define JFG_ROBOT_UPDATE_DESTROYED        1
#define JFG_ROBOT_OBJ_KIND_COLLECTED      0U
#define JFG_ROBOT_OBJ_KIND_DESTROYED      1U

/*
 * Unnamed mod_022_sidekickpadfree .rodata tables preceding/interleaved with
 * named data symbols in symbol_addrs.txt:
 * - 0x8106BD48 (6 x s16): mission title front_text indices
 * - 0x8106BD54 (20 x s16): objective label front_text indices
 * - 0x8106BF40, 0x8106BF4C, 0x8106BF58 (12 x u8 each): rank label RGB colors
 */
static const s16 sRobotMissionTitleIds[6] = {
    0x01CF, 0x01D0, 0x01D1, 0x01D2, 0x01D3, 0x01D4,
};

static const s16 sRobotObjectiveTextIds[20] = {
    0x01D8, 0x01D9, 0x01DA, 0x01DB, 0x01DC, 0x01DD, 0x01DE, 0x01DF, 0x01E0, 0x01E1,
    0x01E2, 0x01E3, 0x01E4, 0x01E5, 0x01E6, 0x01E7, 0x020D, 0x020E, 0x020F, 0x0210,
};

static const u8 sRobotRankColorR[12] = {
    0x00U, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U,
};

static const u8 sRobotRankColorG[12] = {
    0x00U, 0xFFU, 0x80U, 0xFFU, 0xE0U, 0xC0U, 0xC0U, 0xC0U, 0xC0U, 0xC0U, 0xC0U, 0x00U,
};

static const u8 sRobotRankColorB[12] = {
    0x00U, 0x00U, 0x40U, 0xFFU, 0x10U, 0x40U, 0x40U, 0x40U, 0x40U, 0x40U, 0x40U, 0x00U,
};

/* Objective entry inside a 0x40-byte robot mission descriptor (4 bytes). */
typedef struct JfgRobotObjectiveDef {
    u8 text_idx;                /* 0x00 */
    u8 kind;                    /* 0x01 */
    u16 target;                 /* 0x02 */
} JfgRobotObjectiveDef;

STATIC_ASSERT(sizeof(JfgRobotObjectiveDef) == 4, "JfgRobotObjectiveDef must be 4 bytes");

/* Rank requirement entry inside a robot mission descriptor (6 bytes). */
typedef struct JfgRobotRankThreshold {
    u16 time_limit_sec;         /* 0x00 */
    u8 req_collected;           /* 0x02 */
    u8 req_destroyed;           /* 0x03 */
    u16 req_flags;              /* 0x04 */
} JfgRobotRankThreshold;

STATIC_ASSERT(sizeof(JfgRobotRankThreshold) == 6, "JfgRobotRankThreshold must be 6 bytes");

/* 64-byte robot mission descriptor in gMod022_sidekickpadfree_data_3[6]. */
typedef struct JfgRobotMissionDef {
    u16 time_limit_param;               /* 0x00 */
    u8 primary_count;                   /* 0x02 */
    u8 bonus_count;                     /* 0x03 */
    JfgRobotObjectiveDef primary_objs[3]; /* 0x04..0x0F */
    JfgRobotObjectiveDef bonus_objs[3]; /* 0x10..0x1B */
    JfgRobotRankThreshold rank_reqs[6]; /* 0x1C..0x3F */
} JfgRobotMissionDef;

STATIC_ASSERT(sizeof(JfgRobotMissionDef) == 0x40, "JfgRobotMissionDef must be 64 bytes");
STATIC_ASSERT(offsetof(JfgRobotMissionDef, primary_objs) == 0x04, "JfgRobotMissionDef.primary_objs offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotMissionDef, bonus_objs) == 0x10, "JfgRobotMissionDef.bonus_objs offset mismatch");

/* Transform struct passed to camPushModelMtx. */
typedef struct JfgRobotModelTransform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 pad_06;                 /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgRobotModelTransform;

STATIC_ASSERT(sizeof(JfgRobotModelTransform) == 0x18, "JfgRobotModelTransform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgRobotModelTransform, scale) == 0x08, "JfgRobotModelTransform.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotModelTransform, pos) == 0x0C, "JfgRobotModelTransform.pos offset mismatch");

/* Level header slice containing ambient tune ID at +0x72. */
typedef struct JfgSidekickLevelData {
    u8 reserved_00[0x72];       /* 0x00..0x71 */
    u8 tune_id;                 /* 0x72 */
} JfgSidekickLevelData;

STATIC_ASSERT(offsetof(JfgSidekickLevelData, tune_id) == 0x72, "JfgSidekickLevelData.tune_id offset mismatch");

/* Game character stats slice containing sidekick energy/uses at +0x12. */
typedef struct JfgSidekickGameChar {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    s16 sidekick_energy;        /* 0x12 */
} JfgSidekickGameChar;

STATIC_ASSERT(offsetof(JfgSidekickGameChar, sidekick_energy) == 0x12, "JfgSidekickGameChar.sidekick_energy offset mismatch");

/* Player hitbox header slice (+0x06 HP). */
typedef struct JfgSidekickHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
} JfgSidekickHitbox;

STATIC_ASSERT(offsetof(JfgSidekickHitbox, hp) == 0x06, "JfgSidekickHitbox.hp offset mismatch");

/* Sidekick robot object state pointed to by robot_obj->state (+0x68). */
typedef struct JfgSidekickRobotState {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 reserved_0C[0x10];       /* 0x0C..0x1B */
    u16 time_limit_1C;          /* 0x1C */
    s16 timer_1E;               /* 0x1E */
    u8 reserved_20[0x40];       /* 0x20..0x5F */
    s16 rot_x;                  /* 0x60 */
    s16 rot_y;                  /* 0x62 */
    s16 rot_z;                  /* 0x64 */
    u8 reserved_66[0x2A];       /* 0x66..0x8F */
    s16 robot_state_90;               /* 0x90 */
} JfgSidekickRobotState;

STATIC_ASSERT(offsetof(JfgSidekickRobotState, time_limit_1C) == 0x1C, "JfgSidekickRobotState.time_limit_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickRobotState, rot_x) == 0x60, "JfgSidekickRobotState.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickRobotState, robot_state_90) == 0x90, "JfgSidekickRobotState.robot_state_90 offset mismatch");

/* Sidekick robot partner object header slice. */
typedef struct JfgSidekickRobotObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgSidekickRobotState *state; /* 0x68 */
} JfgSidekickRobotObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickRobotObj, state) == 0x68, "JfgSidekickRobotObj.state offset mismatch");
#endif

/* Player controller state slice pointed to by player_obj->state (+0x68). */
typedef struct Wave7ModsAiJfgSidekickPlayerState {
    s8 player_no;               /* 0x00 */
    s8 char_slot;               /* 0x01 */
    u8 reserved_02[0x102];      /* 0x02..0x103 */
    s16 saved_cam_angle;        /* 0x104 */
    u8 reserved_106[0x07];      /* 0x106..0x10C */
    u8 robot_mode;              /* 0x10D */
    u8 reserved_10E[0x3FE];     /* 0x10E..0x50B */
    JfgSidekickRobotObj *partner_obj; /* 0x50C */
    u8 reserved_510[0x58];      /* 0x510..0x567 */
    u8 busy_flag;               /* 0x568 */
    u8 reserved_569[0x5F];      /* 0x569..0x5C7 */
    s16 end_guard_timer;        /* 0x5C8 */
} Wave7ModsAiJfgSidekickPlayerState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPlayerState, saved_cam_angle) == 0x104, "JfgSidekickPlayerState.saved_cam_angle offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPlayerState, robot_mode) == 0x10D, "JfgSidekickPlayerState.robot_mode offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPlayerState, partner_obj) == 0x50C, "JfgSidekickPlayerState.partner_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPlayerState, busy_flag) == 0x568, "JfgSidekickPlayerState.busy_flag offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPlayerState, end_guard_timer) == 0x5C8, "JfgSidekickPlayerState.end_guard_timer offset mismatch");
#endif

/* Sidekick pad state slice pointed to by pad_obj->state (+0x68). */
typedef struct Wave7ModsAiJfgSidekickPadState {
    f32 activate_radius;        /* 0x00 */
    f32 min_y;                  /* 0x04 */
    f32 max_y;                  /* 0x08 */
    Wave7ModsAiJfgSidekickPlayerState *active_player; /* 0x0C */
    s32 snd_handle;             /* 0x10 */
    u8 reserved_14;             /* 0x14 */
    u8 mission_id;              /* 0x15 */
    s8 near_pad_flag;           /* 0x16 */
    u8 menu_state;              /* 0x17 */
    u8 reserved_18;             /* 0x18 */
    s8 fade_timer;              /* 0x19 */
    s8 pending_tune;            /* 0x1A */
} Wave7ModsAiJfgSidekickPadState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, max_y) == 0x08, "JfgSidekickPadState.max_y offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, active_player) == 0x0C, "JfgSidekickPadState.active_player offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, snd_handle) == 0x10, "JfgSidekickPadState.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, mission_id) == 0x15, "JfgSidekickPadState.mission_id offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, menu_state) == 0x17, "JfgSidekickPadState.menu_state offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, fade_timer) == 0x19, "JfgSidekickPadState.fade_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadState, pending_tune) == 0x1A, "JfgSidekickPadState.pending_tune offset mismatch");
#endif

/* Start-node state slice (obj_type 0x68, active flag at +0x16). */
typedef struct JfgSidekickNodeState {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 node_id;                /* 0x16 */
} JfgSidekickNodeState;

STATIC_ASSERT(offsetof(JfgSidekickNodeState, node_id) == 0x16, "JfgSidekickNodeState.node_id offset mismatch");

/* Sidekick pad / generic world object slice. */
typedef struct Wave7ModsAiJfgSidekickPadObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    OpaquePtr setup_ptr;        /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgSidekickHitbox *hitbox;  /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state;            /* 0x68 */
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
    s32 runtime_flags;          /* 0x84 */
    s32 runtime_state_88;       /* 0x88 */
} Wave7ModsAiJfgSidekickPadObj;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, pos) == 0x0C, "JfgSidekickPadObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, setup_ptr) == 0x3C, "JfgSidekickPadObj.setup_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, obj_type) == 0x48, "JfgSidekickPadObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, hitbox) == 0x4C, "JfgSidekickPadObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, state) == 0x68, "JfgSidekickPadObj.state offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, runtime_flags) == 0x84, "JfgSidekickPadObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSidekickPadObj, runtime_state_88) == 0x88, "JfgSidekickPadObj.runtime_state_88 offset mismatch");
#endif

/* Model descriptor referenced by robotBorder and trophy subobj_list[0]->model. */
typedef struct JfgRobotModelData {
    u8 reserved_00[0x4E];       /* 0x00..0x4D */
    s8 skip_mtx_flag;           /* 0x4E */
    u8 reserved_4F[0x25];       /* 0x4F..0x73 */
    u32 dl_primary;             /* 0x74 */
    u32 dl_ghost;               /* 0x78 */
} JfgRobotModelData;

STATIC_ASSERT(offsetof(JfgRobotModelData, skip_mtx_flag) == 0x4E, "JfgRobotModelData.skip_mtx_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotModelData, dl_primary) == 0x74, "JfgRobotModelData.dl_primary offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotModelData, dl_ghost) == 0x78, "JfgRobotModelData.dl_ghost offset mismatch");

/* Model animation instance pointed to by robotBorder and trophy->subobj_list[0]. */
typedef struct JfgRobotAnimInst {
    JfgRobotModelData *model;   /* 0x00 */
    u32 seg0_base_04;           /* 0x04 */
    u8 reserved_08[3];          /* 0x08..0x0A */
    s8 cur_buf_idx;             /* 0x0B */
    u32 reserved_0C;            /* 0x0C */
    u32 seg0_bufs[2];           /* 0x10..0x17 */
} JfgRobotAnimInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRobotAnimInst, seg0_base_04) == 0x04, "JfgRobotAnimInst.seg0_base_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotAnimInst, cur_buf_idx) == 0x0B, "JfgRobotAnimInst.cur_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotAnimInst, seg0_bufs) == 0x10, "JfgRobotAnimInst.seg0_bufs offset mismatch");
#endif

/* Trophy preview object stored in gMod022_sidekickpadfree_data_8. */
typedef struct JfgRobotTrophyObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x3C];       /* 0x18..0x53 */
    OpaquePtr light_data;       /* 0x54 */
    u8 reserved_58[0x14];       /* 0x58..0x6B */
    JfgRobotAnimInst **subobj_list; /* 0x6C */
    u8 reserved_70[0x18];       /* 0x70..0x87 */
    s32 cur_rot_x_32;           /* 0x88 */
    s32 prev_rot_x_32;          /* 0x8C */
} JfgRobotTrophyObj;

STATIC_ASSERT(offsetof(JfgRobotTrophyObj, scale) == 0x08, "JfgRobotTrophyObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotTrophyObj, pos) == 0x0C, "JfgRobotTrophyObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRobotTrophyObj, light_data) == 0x54, "JfgRobotTrophyObj.light_data offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotTrophyObj, subobj_list) == 0x6C, "JfgRobotTrophyObj.subobj_list offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotTrophyObj, cur_rot_x_32) == 0x88, "JfgRobotTrophyObj.cur_rot_x_32 offset mismatch");
STATIC_ASSERT(offsetof(JfgRobotTrophyObj, prev_rot_x_32) == 0x8C, "JfgRobotTrophyObj.prev_rot_x_32 offset mismatch");
#endif

/* ============================================================================
 * Zero-Cast ABI Helpers & Overlay Global Accessors
 * ============================================================================ */

static inline s32 jfgAiF32AsS32Bits(f32 value) {
    s32 bits = 0;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline u32 jfgAiPtrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgAiEmitGfxCmd(BytePtr *gfx_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)*gfx_cursor;
    *gfx_cursor += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline Wave7ModsAiJfgSidekickPadObj *jfgAiGetPlayerObj(s32 player_no) {
    return (Wave7ModsAiJfgSidekickPadObj *)(intptr_t)objGetPlayerNo(player_no);
}

static inline Wave7ModsAiJfgSidekickPlayerState *jfgAiPadPlayerState(Wave7ModsAiJfgSidekickPadObj *player_obj) {
    return (Wave7ModsAiJfgSidekickPlayerState *)player_obj->state;
}

static inline Wave7ModsAiJfgSidekickPadState *jfgAiPadState(Wave7ModsAiJfgSidekickPadObj *pad_obj) {
    return (Wave7ModsAiJfgSidekickPadState *)pad_obj->state;
}

static inline JfgSidekickNodeState *jfgAiNodeState(Wave7ModsAiJfgSidekickPadObj *node_obj) {
    return (JfgSidekickNodeState *)node_obj->state;
}

static inline JfgSidekickGameChar *jfgAiGetGameCharacter(s8 player_no, s8 char_slot) {
    return (JfgSidekickGameChar *)mainGetGameCharacter((s32)player_no, (s32)char_slot);
}

static inline JfgSidekickLevelData *jfgAiGetLevel(void) {
    return (JfgSidekickLevelData *)(void *)levelGetLevel();
}

static inline Wave7ModsAiJfgSidekickPadObj **jfgAiGetObjList(s32 *start_idx, s32 *count_out) {
    return (Wave7ModsAiJfgSidekickPadObj **)(void *)objGetObjList(start_idx, count_out);
}

static inline BytePtr jfgAiPlayerStateAsBytes(Wave7ModsAiJfgSidekickPlayerState *player_state) {
    return (BytePtr)(void *)player_state;
}

static inline BytePtr jfgAiClearScreenParams(void) {
    return (BytePtr)(void *)&gMod022_sidekickpadfree_data_4;
}

static inline const s16 *jfgAiGetRankLabelIds(void) {
    return (const s16 *)(const void *)&gMod022_sidekickpadfree_data_1;
}

static inline const s16 *jfgAiGetButtonLabelIds(void) {
    return (const s16 *)(const void *)&gMod022_sidekickpadfree_data_2;
}

static inline const JfgRobotMissionDef *jfgAiGetMissionTable(void) {
    return (const JfgRobotMissionDef *)(const void *)&gMod022_sidekickpadfree_data_3;
}

static inline OpaquePtr jfgAiGetMissionOpaque(s32 mission_id) {
    const JfgRobotMissionDef *table = jfgAiGetMissionTable();
    return (OpaquePtr)(uintptr_t)&table[mission_id];
}

static inline const JfgRobotMissionDef *jfgAiGetCurrentMission(void) {
    return (const JfgRobotMissionDef *)(const void *)gMod022_sidekickpadfree_data_6;
}

static inline JfgRobotTrophyObj *jfgAiGetTrophyObj(void) {
    return (JfgRobotTrophyObj *)gMod022_sidekickpadfree_data_8;
}

static inline const s32 *jfgAiGetTimerDivisors(void) {
    return (const s32 *)(const void *)&gMod022_sidekickpadfree_data_21;
}

static inline const char *jfgAiGetStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline JfgRobotAnimInst *jfgAiGetRobotBorderInst(void) {
    return (JfgRobotAnimInst *)(void *)robotBorder;
}

static inline BytePtr jfgAiGetRobotButtonTile(s32 idx) {
    return (BytePtr)(intptr_t)(&robotButton)[idx];
}

static inline void jfgAiClearRobotButtons(void) {
    s32 *buttons = &robotButton;
    buttons[0] = 0;
    buttons[1] = 0;
    buttons[2] = 0;
}

/* TODO: jfg_overlay_globals.h types gMod022_sidekickpadfree_data_12/13 as s32, whereas the binary loads/stores s16. */
static inline s16 jfgAiGetOpenDelayTimer(void) {
    return (s16)gMod022_sidekickpadfree_data_12;
}

static inline void jfgAiSetOpenDelayTimer(s16 val) {
    gMod022_sidekickpadfree_data_12 = (s32)val;
}

static inline s16 jfgAiGetPanelAlpha(void) {
    return (s16)gMod022_sidekickpadfree_data_13;
}

static inline void jfgAiSetPanelAlpha(s16 val) {
    gMod022_sidekickpadfree_data_13 = (s32)val;
}

static inline void jfgAiTuneFadeScaled(f32 fade_seconds, s32 target_volume) {
    /* TODO: binary passes (f32 fade_seconds, s32 target_volume) in $f12/$a1; game_api.h types amTuneSetFadeScaled(s32). */
    (void)fade_seconds;
    amTuneSetFadeScaled(target_volume);
}

static inline void jfgAiSndPlayXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    (void)amSndPlayXYZ(
        sfx_id,
        jfgAiF32AsS32Bits(pos.x),
        pos.y,
        jfgAiF32AsS32Bits(pos.z),
        flags,
        handle_out
    );
}

static inline void jfgAiCameraInit(Wave7ModsAiJfgSidekickPadObj *pad_obj, s32 angle, s32 enable) {
    sidekickpadCameraInit((OpaquePtr)pad_obj, angle, enable);
}

static inline void jfgAiPrintXY(BytePtr *gfx_cursor, s32 x, s32 y, s32 text_ptr_word, s32 align) {
    /* TODO: binary passes BytePtr *gfx_cursor and 5th arg align to fontPrintXY; game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)gfx_cursor, x, y, text_ptr_word);
}

static inline void jfgAiPushModelMtx(
    BytePtr *gfx_cursor, s32 mtx_cursor_addr, JfgRobotModelTransform *xform, f32 scale, f32 extra
) {
    camPushModelMtx(gfx_cursor, (s32 *)(intptr_t)mtx_cursor_addr, (s32)(intptr_t)xform, scale, extra);
}

static inline void jfgAiCamStandardPersp(BytePtr *gfx_cursor, s32 mtx_cursor_addr) {
    camStandardPersp(gfx_cursor, (BytePtr *)(intptr_t)mtx_cursor_addr);
}

static inline s32 jfgAiFormatInt(char *dst, const char *fmt, s32 val) {
    return sprintf(dst, fmt, val);
}

static inline void jfgAiGenAnimMatrices(
    JfgRobotAnimInst *anim_inst, JfgRobotModelData *model, JfgRobotTrophyObj *trophy
) {
    modGenAnimMatrices((BytePtr)(void *)anim_inst, (OpaquePtr)model, (OpaquePtr)trophy, 1.0f, 0.0f);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B01_H */
