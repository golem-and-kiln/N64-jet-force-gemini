#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B00_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B00_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_1.c and
 * src/game/modules/ai/mod_ai_10.c (batch wave7_mods_ai_b00).
 */

/* Squaddie / Patrol AI constants. */
#define JFG_SQUADDIE_SUBSTATE_INIT          1U
#define JFG_SQUADDIE_SUBSTATE_APPROACH      3U
#define JFG_SQUADDIE_SUBSTATE_ACTIVE        4U
#define JFG_SQUADDIE_SUBSTATE_AT_GOAL       5U
#define JFG_SQUADDIE_SUBSTATE_FINISH        7U

#define JFG_SQUADDIE_MODE_FALLING           0x33U
#define JFG_SQUADDIE_MODE_IDLE_CUTOFF       5U

#define JFG_SQUADDIE_FLAG0_CLEAR_20         0xDFU
#define JFG_SQUADDIE_FLAG0_CLEAR_02         0xFDU
#define JFG_SQUADDIE_FLAG0_CLEAR_40         0xBFU
#define JFG_SQUADDIE_FLAG1_SET_04           0x04U
#define JFG_SQUADDIE_FLAG1_HEARD_CRY        0x10U
#define JFG_SQUADDIE_FLAG3_CLEAR_80         0x7FU
#define JFG_SQUADDIE_FLAG6_HAS_LAND_TARGET  0x10U
#define JFG_SQUADDIE_FLAG6_TURN_DELTA_VALID 0x40U

#define JFG_SQUADDIE_ANIM_SLOT_NONE         0U
#define JFG_SQUADDIE_ANIM_SLOT_ACTION       2U
#define JFG_SQUADDIE_ANIM_SLOT_IDLE         3U
#define JFG_SQUADDIE_ANIM_SLOT_FALL         9U

#define JFG_SQUADDIE_ANIM_RULE_FALL_BIT     0x04000000U
#define JFG_SQUADDIE_WIGGLE_ANGLE_STEP      0x3E80
#define JFG_SQUADDIE_WIGGLE_PERIOD_TICKS    50
#define JFG_SQUADDIE_APPROACH_DIST_SQ       500.0f
#define JFG_SQUADDIE_FINISH_DIST_SQ         2000.0f
#define JFG_SQUADDIE_DEFAULT_WAIT_TICKS     0x96U
#define JFG_SQUADDIE_FALL_END_WAIT_TICKS    0x19U
#define JFG_SQUADDIE_POLY_SEARCH_FLAGS      0x2000

#define JFG_SQUADDIE_CRY_SOUND_ID           0xDBU
#define JFG_SQUADDIE_CRY_SOUND_VOL          4U
#define JFG_SQUADDIE_BLEED_RATE_SHIFT       2
#define JFG_SQUADDIE_BLEED_MAX              0xFF

#define JFG_SQUADDIE_MISSION_STATE_ALT      0x0AU
#define JFG_SQUADDIE_MISSION_STATE_WAIT     0x11U
#define JFG_SQUADDIE_ANIM_HOLD_ID           0x3B
#define JFG_SQUADDIE_ANIM_CRY_ID            0x24U
#define JFG_SQUADDIE_ANIM_STAND_ID          0x20U

/* Clone shadow setup constants. */
#define JFG_CLONE_SHADOW_TEX_ALLOC_SIZE     0x10B4
#define JFG_CLONE_SHADOW_ALLOC_TAG          ((s32)0xFF7F7FFFU)
#define JFG_CLONE_SHADOW_ALIGN_BIAS         0x20U
#define JFG_CLONE_SHADOW_ALIGN_MASK         0x3FU
#define JFG_CLONE_SHADOW_TEX_HEADER_PAD     0x80U
#define JFG_CLONE_SHADOW_SIMPLE_MODE        1
#define JFG_CLONE_SHADOW_SIMPLE_VTX_COUNT   0x28
#define JFG_CLONE_SHADOW_SIMPLE_DL_COUNT    6
#define JFG_CLONE_SHADOW_FULL_VTX_COUNT     0x3C
#define JFG_CLONE_SHADOW_FULL_DL_COUNT      0x0A
#define JFG_CLONE_SHADOW_BLUR_SPAN          62
#define JFG_CLONE_SHADOW_TEX_STRIDE         0x40
#define JFG_CLONE_SHADOW_TEX_WORDS          1024

/* Starfield & rain particle system constants. */
#define JFG_FIXED_Q8_INV                    0.00390625f
#define JFG_STARFIELD_PALETTE_ENTRIES       256
#define JFG_STARFIELD_PALETTE_BYTES         0x200
#define JFG_STARFIELD_MIN_Z                 8.0f
#define JFG_STARFIELD_MAX_Z                 300.0f
#define JFG_STARFIELD_G_DL_CMD              0x06000000U
#define JFG_STARFIELD_G_SETPRIMCOLOR_CMD    0xFA000000U
#define JFG_STARFIELD_G_FILLRECT_CMD        0xF6000000U
#define JFG_RAIN_CAM_ANGLE_OFFSET           0x8000

/* Sidekick pad constants. */
#define JFG_SIDEKICK_PAD_SPAWN_HEIGHT_OFF   70.0f
#define JFG_SIDEKICK_PAD_MARKER_ALPHA_MAX   0xFF
#define JFG_SIDEKICK_PAD_HIT_SHAPE          0
#define JFG_SIDEKICK_PAD_HIT_GROUP          8
#define JFG_SIDEKICK_PAD_HIT_RADIUS         32.0f
#define JFG_SIDEKICK_PAD_HIT_MASS           (-1.0f)
#define JFG_SIDEKICK_PAD_HIT_IMPULSE        1.0f
#define JFG_SIDEKICK_PAD_HIT_FLAGS          1U

/* Patrol node entry (stride 0x34 bytes in PatrolNodes). */
typedef struct JfgPatrolNode {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 reserved_0C[0x28];       /* 0x0C..0x33 */
} JfgPatrolNode;

STATIC_ASSERT(sizeof(JfgPatrolNode) == 0x34, "JfgPatrolNode must be 52 bytes");

/* Leader/target object state slice at leader_obj->state_68. */
typedef struct JfgSquaddieLeaderState {
    u8 reserved_00[0x33];       /* 0x00..0x32 */
    s8 active_flag_33;          /* 0x33 */
    u8 reserved_34[0x14];       /* 0x34..0x47 */
    Vec3f pos;                  /* 0x48..0x53 */
} JfgSquaddieLeaderState;

STATIC_ASSERT(offsetof(JfgSquaddieLeaderState, active_flag_33) == 0x33, "JfgSquaddieLeaderState.active_flag_33 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieLeaderState, pos) == 0x48, "JfgSquaddieLeaderState.pos mismatch");

/* Squaddie hitbox slice at actor->hitbox_4C. */
typedef struct JfgSquaddieHitbox {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 fall_threshold_28;      /* 0x28 */
} JfgSquaddieHitbox;

STATIC_ASSERT(offsetof(JfgSquaddieHitbox, pos) == 0x0C, "JfgSquaddieHitbox.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieHitbox, fall_threshold_28) == 0x28, "JfgSquaddieHitbox.fall_threshold_28 mismatch");

/* Squaddie / tribal actor object passed to squadstidyeventlist_step_*. */
typedef struct JfgSquaddieObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x24];       /* 0x28..0x4B */
    JfgSquaddieHitbox *hitbox_4C; /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    JfgSquaddieLeaderState *state_68; /* 0x68 */
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
    s32 action_state_84;        /* 0x84 */
    u8 reserved_88[0x17];       /* 0x88..0x9E */
    s8 anim_flags_9F;                /* 0x9F */
} JfgSquaddieObj;

STATIC_ASSERT(offsetof(JfgSquaddieObj, rot) == 0x00, "JfgSquaddieObj.rot mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieObj, pos) == 0x0C, "JfgSquaddieObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieObj, vel) == 0x1C, "JfgSquaddieObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieObj, hitbox_4C) == 0x4C, "JfgSquaddieObj.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieObj, state_68) == 0x68, "JfgSquaddieObj.state_68 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieObj, action_state_84) == 0x84, "JfgSquaddieObj.action_state_84 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieObj, anim_flags_9F) == 0x9F, "JfgSquaddieObj.anim_flags_9F mismatch");
#endif

/* Active squaddie AI runtime block at gMod003_squadstidyeventlist_bss_17. */
typedef struct JfgSquaddieRuntime {
    u8 flags_00;                /* 0x00 */
    u8 flags_01;                /* 0x01 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    u8 flags_04;                /* 0x04 */
    u8 flags_05;                /* 0x05 */
    u8 flags_06;                /* 0x06 */
    u8 flags_07;                /* 0x07 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    u8 mode_0A;                 /* 0x0A */
    u8 reserved_0B[0x05];       /* 0x0B..0x0F */
    s16 turn_delta_10;          /* 0x10 */
    u8 reserved_12[0x03];       /* 0x12..0x14 */
    u8 formation_slot_15;       /* 0x15 */
    u8 reserved_16[0x05];       /* 0x16..0x1A */
    u8 substate_1B;             /* 0x1B */
    u8 reserved_1C[0x08];       /* 0x1C..0x23 */
    JfgSquaddieObj *leader_obj_24; /* 0x24 */
    u8 reserved_28[0x10];       /* 0x28..0x37 */
    Vec3f target_pos;           /* 0x38..0x43 */
    u8 reserved_44[0x07];       /* 0x44..0x4A */
    u8 anim_slot_4B;            /* 0x4B */
    u8 reserved_4C[0x04];       /* 0x4C..0x4F */
    u8 param_50;                /* 0x50 */
    u8 param_51;                /* 0x51 */
    u8 param_52;                /* 0x52 */
    s8 param_53;                /* 0x53 */
    s8 target_idx_54;           /* 0x54 */
    u8 bleed_timer_55;          /* 0x55 */
    u8 reserved_56[0x6A];       /* 0x56..0xBF */
    OpaquePtr track_light_C0;   /* 0xC0 */
    OpaquePtr light_C4;         /* 0xC4 */
} JfgSquaddieRuntime;

STATIC_ASSERT(offsetof(JfgSquaddieRuntime, mode_0A) == 0x0A, "JfgSquaddieRuntime.mode_0A mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, turn_delta_10) == 0x10, "JfgSquaddieRuntime.turn_delta_10 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, formation_slot_15) == 0x15, "JfgSquaddieRuntime.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, substate_1B) == 0x1B, "JfgSquaddieRuntime.substate_1B mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, leader_obj_24) == 0x24, "JfgSquaddieRuntime.leader_obj_24 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, target_pos) == 0x38, "JfgSquaddieRuntime.target_pos mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, anim_slot_4B) == 0x4B, "JfgSquaddieRuntime.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, param_50) == 0x50, "JfgSquaddieRuntime.param_50 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, target_idx_54) == 0x54, "JfgSquaddieRuntime.target_idx_54 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, track_light_C0) == 0xC0, "JfgSquaddieRuntime.track_light_C0 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieRuntime, light_C4) == 0xC4, "JfgSquaddieRuntime.light_C4 mismatch");
#endif

/* Squad mission state slice at gMod003_squadstidyeventlist_bss_19. */
typedef struct JfgSquadMissionState {
    u8 reserved_00[0x30];       /* 0x00..0x2F */
    u8 substate_30;             /* 0x30 */
    u8 reserved_31;             /* 0x31 */
    u8 state_32;                /* 0x32 */
    u8 reserved_33[0x31];       /* 0x33..0x63 */
    u8 tribal_id_64;            /* 0x64 */
} JfgSquadMissionState;

STATIC_ASSERT(offsetof(JfgSquadMissionState, substate_30) == 0x30, "JfgSquadMissionState.substate_30 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionState, state_32) == 0x32, "JfgSquadMissionState.state_32 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionState, tribal_id_64) == 0x64, "JfgSquadMissionState.tribal_id_64 mismatch");

/* Camera/control state slice at gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgSquadCtrlFlags {
    u8 reserved_00[0x34];       /* 0x00..0x33 */
    u8 mode_flag_34;                 /* 0x34 */
    u8 mode_flag_35;                 /* 0x35 */
    u8 mode_flag_36;                 /* 0x36 */
} JfgSquadCtrlFlags;

STATIC_ASSERT(offsetof(JfgSquadCtrlFlags, mode_flag_34) == 0x34, "JfgSquadCtrlFlags.mode_flag_34 mismatch");

/* Target/event entry in gMod003_squadstidyeventlist_bss_28 (stride 0x10). */
typedef struct JfgSquadTargetEntry {
    s16 pos_x;                  /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_z;                  /* 0x04 */
    s16 reserved_06;            /* 0x06 */
    u8 active;                  /* 0x08 */
    u8 reserved_09[0x07];       /* 0x09..0x0F */
} JfgSquadTargetEntry;

STATIC_ASSERT(sizeof(JfgSquadTargetEntry) == 0x10, "JfgSquadTargetEntry must be 16 bytes");

/* Baddy animation group table entry at gMod003_squadstidyeventlist_data_3. */
typedef struct JfgSquaddieAnimGroup {
    u16 start_idx;              /* 0x00 */
    u16 count;                  /* 0x02 */
} JfgSquaddieAnimGroup;

STATIC_ASSERT(sizeof(JfgSquaddieAnimGroup) == 4, "JfgSquaddieAnimGroup must be 4 bytes");

/* Animation rule table entry at gMod003_squadstidyeventlist_data_2. */
typedef struct JfgSquaddieAnimRule {
    u32 pad_00;                /* 0x00 */
    u32 flags_04;               /* 0x04 */
} JfgSquaddieAnimRule;

STATIC_ASSERT(sizeof(JfgSquaddieAnimRule) == 8, "JfgSquaddieAnimRule must be 8 bytes");

/* Clone shadow setup types (mod_ai_10.c). */
typedef struct JfgCloneShadowOwnerCfg {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    s8 shadow_mode_20;                /* 0x20 */
} JfgCloneShadowOwnerCfg;

STATIC_ASSERT(offsetof(JfgCloneShadowOwnerCfg, shadow_mode_20) == 0x20, "JfgCloneShadowOwnerCfg.shadow_mode_20 mismatch");

typedef struct JfgCloneShadowSubCfg {
    u8 reserved_00[0x1F];       /* 0x00..0x1E */
    s8 extra_gfx_count_1F;      /* 0x1F */
} JfgCloneShadowSubCfg;

STATIC_ASSERT(offsetof(JfgCloneShadowSubCfg, extra_gfx_count_1F) == 0x1F, "JfgCloneShadowSubCfg.extra_gfx_count_1F mismatch");

typedef struct JfgCloneShadowSubObj {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    JfgCloneShadowSubCfg *cfg_40; /* 0x40 */
    u8 reserved_44[0x28];       /* 0x44..0x6B */
    BytePtr **gfx_sources_6C;   /* 0x6C */
} JfgCloneShadowSubObj;

STATIC_ASSERT(offsetof(JfgCloneShadowSubObj, cfg_40) == 0x40, "JfgCloneShadowSubObj.cfg_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowSubObj, gfx_sources_6C) == 0x6C, "JfgCloneShadowSubObj.gfx_sources_6C mismatch");
#endif

typedef struct JfgCloneShadowChildList {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    JfgCloneShadowSubObj *sub_obj_04; /* 0x04 */
} JfgCloneShadowChildList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowChildList, sub_obj_04) == 0x04, "JfgCloneShadowChildList.sub_obj_04 mismatch");
#endif

typedef struct JfgCloneShadowOwner {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    JfgCloneShadowOwnerCfg *cfg_40; /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 mode_48;                /* 0x48 */
    u8 reserved_4A[0x16];       /* 0x4A..0x5F */
    JfgCloneShadowChildList *child_list_60; /* 0x60 */
} JfgCloneShadowOwner;

STATIC_ASSERT(offsetof(JfgCloneShadowOwner, cfg_40) == 0x40, "JfgCloneShadowOwner.cfg_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowOwner, mode_48) == 0x48, "JfgCloneShadowOwner.mode_48 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowOwner, child_list_60) == 0x60, "JfgCloneShadowOwner.child_list_60 mismatch");
#endif

typedef struct JfgCloneShadowState {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    OpaquePtr tex_buf_aligned_20; /* 0x20 */
    OpaquePtr tex_alloc_24;     /* 0x24 */
    OpaquePtr vtx_buf_28;       /* 0x28 */
    OpaquePtr dl_buf_2C;        /* 0x2C */
    u32 reserved_30;            /* 0x30 */
    BytePtr main_gfx_34;        /* 0x34 */
    BytePtr extra_gfx_38[11];   /* 0x38..0x63 */
    BytePtr *model_data_64;     /* 0x64 */
    u8 reserved_68[0x50];       /* 0x68..0xB7 */
    s8 extra_gfx_count_B8;      /* 0xB8 */
} JfgCloneShadowState;

STATIC_ASSERT(offsetof(JfgCloneShadowState, tex_buf_aligned_20) == 0x20, "JfgCloneShadowState.tex_buf_aligned_20 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowState, tex_alloc_24) == 0x24, "JfgCloneShadowState.tex_alloc_24 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowState, main_gfx_34) == 0x34, "JfgCloneShadowState.main_gfx_34 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowState, extra_gfx_38) == 0x38, "JfgCloneShadowState.extra_gfx_38 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowState, model_data_64) == 0x64, "JfgCloneShadowState.model_data_64 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowState, extra_gfx_count_B8) == 0xB8, "JfgCloneShadowState.extra_gfx_count_B8 mismatch");
#endif

/* Camera slice returned by camGetPtr() for rainMove/rainDraw. */
typedef struct JfgRainCamera {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgRainCamera;

STATIC_ASSERT(offsetof(JfgRainCamera, pos) == 0x0C, "JfgRainCamera.pos mismatch");

/* Unsymboled trailing fields in starfield/rain static control blocks. */
typedef struct JfgParticleAuxState {
    f32 max_dist;
    f32 fade_step;
    s32 reserved_2C;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
} JfgParticleAuxState;

/* Sidekick pad types (mod_ai_10.c). */
typedef struct JfgSidekickPadInitDef {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 range_0A;                /* 0x0A */
    s8 min_y_off_0B;            /* 0x0B */
    s8 max_y_off_0C;            /* 0x0C */
    u8 pad_id_0D;               /* 0x0D */
} JfgSidekickPadInitDef;

STATIC_ASSERT(offsetof(JfgSidekickPadInitDef, range_0A) == 0x0A, "JfgSidekickPadInitDef.range_0A mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPadInitDef, pad_id_0D) == 0x0D, "JfgSidekickPadInitDef.pad_id_0D mismatch");

typedef struct JfgSidekickMarkerState {
    u8 reserved_00[0x02];       /* 0x00..0x01 */
    s16 alpha_02;               /* 0x02 */
} JfgSidekickMarkerState;

STATIC_ASSERT(offsetof(JfgSidekickMarkerState, alpha_02) == 0x02, "JfgSidekickMarkerState.alpha_02 mismatch");

typedef struct JfgSidekickPadMarkerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgSidekickMarkerState *state_68; /* 0x68 */
} JfgSidekickPadMarkerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickPadMarkerObj, state_68) == 0x68, "JfgSidekickPadMarkerObj.state_68 mismatch");
#endif

typedef struct JfgSidekickPadState {
    f32 activate_radius_00;     /* 0x00 */
    f32 min_y_04;               /* 0x04 */
    f32 max_y_08;               /* 0x08 */
    OpaquePtr player_ctrl_0C;   /* 0x0C */
    s32 pad_timer_10;               /* 0x10 */
    s8 pad_state_14;                /* 0x14 */
    u8 pad_id_15;               /* 0x15 */
    s8 in_range_16;             /* 0x16 */
    u8 active_flag_17;          /* 0x17 */
    u8 reserved_18;             /* 0x18 */
    s8 pad_step_19;                /* 0x19 */
    s8 pad_slot_1A;                /* 0x1A */
    u8 needs_spawn_1B;          /* 0x1B */
    JfgSidekickPadMarkerObj *marker_obj_1C; /* 0x1C */
} JfgSidekickPadState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickPadState, pad_id_15) == 0x15, "JfgSidekickPadState.pad_id_15 mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPadState, active_flag_17) == 0x17, "JfgSidekickPadState.active_flag_17 mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPadState, needs_spawn_1B) == 0x1B, "JfgSidekickPadState.needs_spawn_1B mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPadState, marker_obj_1C) == 0x1C, "JfgSidekickPadState.marker_obj_1C mismatch");
#endif

typedef struct JfgSidekickRobotConfig {
    BytePtr *robot_border_00;   /* 0x00 */
    s32 robot_button_04[3];     /* 0x04..0x0F */
} JfgSidekickRobotConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickRobotConfig, robot_button_04) == 0x04, "JfgSidekickRobotConfig.robot_button_04 mismatch");
#endif

typedef struct JfgSidekickPadModelDef {
    u8 reserved_00[0xAC];       /* 0x00..0xAB */
    JfgSidekickRobotConfig *robot_cfg_AC; /* 0xAC */
} JfgSidekickPadModelDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickPadModelDef, robot_cfg_AC) == 0xAC, "JfgSidekickPadModelDef.robot_cfg_AC mismatch");
#endif

typedef struct JfgSidekickPadObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x28];       /* 0x18..0x3F */
    JfgSidekickPadModelDef *def_40; /* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    JfgSidekickPadState *state_68; /* 0x68 */
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
    s32 pad_runtime_88;               /* 0x88 */
} JfgSidekickPadObj;

STATIC_ASSERT(offsetof(JfgSidekickPadObj, pos) == 0x0C, "JfgSidekickPadObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPadObj, def_40) == 0x40, "JfgSidekickPadObj.def_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickPadObj, state_68) == 0x68, "JfgSidekickPadObj.state_68 mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPadObj, pad_runtime_88) == 0x88, "JfgSidekickPadObj.pad_runtime_88 mismatch");
#endif

/* Zero-cast ABI helpers for mod_ai_1.c (squaddies / patrol). */
static inline const JfgPatrolNode *jfgPatrolNodesTable(void) {
    return PatrolNodes;
}

static inline JfgSquaddieRuntime *jfgSquaddieRuntime(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgSquaddieObj *jfgSquaddieLeaderObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgSquadMissionState *jfgSquadMission(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgSquadCtrlFlags *jfgSquadCtrlFlags(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgSquaddieGetBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;

    return *slot;
}

static inline const JfgSquaddieAnimGroup *jfgSquaddieAnimGroups(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_3;
    return raw;
}

static inline const JfgSquaddieAnimRule *jfgSquaddieAnimRules(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_2;
    return raw;
}

static inline const JfgSquadTargetEntry *jfgSquaddieTargets(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_28;
    return raw;
}

static inline void jfgSquadCallFormationPosition(
    JfgSquaddieObj *leader,
    s32 slot_idx,
    s32 out_x_word,
    s32 out_y_word,
    s32 out_z_word
) {
    squadsGetFormationPosition(
        leader,
        slot_idx,
        (f32 *)(intptr_t)out_x_word,
        (f32 *)(intptr_t)out_y_word,
        (f32 *)(intptr_t)out_z_word
    );
}

static inline void jfgSquadKillActor(JfgSquaddieObj *actor) {
    OpaquePtr actor_opaque = actor;
    squadsKillSquaddie((BytePtr)actor_opaque);
}

/* Zero-cast ABI helpers for mod_ai_10.c (clone shadow, starfield, rain, sidekick pad). */
static inline void jfgAiMmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

static inline OpaquePtr jfgCloneShadowAlignTex(OpaquePtr raw_alloc) {
    uintptr_t aligned = (((uintptr_t)raw_alloc + JFG_CLONE_SHADOW_ALIGN_BIAS) &
                         ~(uintptr_t)JFG_CLONE_SHADOW_ALIGN_MASK) +
                        JFG_CLONE_SHADOW_TEX_HEADER_PAD;
    return (OpaquePtr)aligned;
}

static inline s32 jfgOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline f32 jfgStarfieldGetMinX(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod005_rainactive_bss_1, sizeof(val));
    return val;
}

static inline void jfgStarfieldSetMinX(f32 val) {
    memcpy(&gMod005_rainactive_bss_1, &val, sizeof(val));
}

static inline f32 jfgRainGetMinX(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod005_rainactive_bss_11, sizeof(val));
    return val;
}

static inline void jfgRainSetMinX(f32 val) {
    memcpy(&gMod005_rainactive_bss_11, &val, sizeof(val));
}

static inline OpaquePtr jfgAdvanceBytes(OpaquePtr base, s32 byte_offset) {
    BytePtr ptr = base;
    return ptr + byte_offset;
}

static inline u32 jfgStarfieldSetupDlAddr(void) {
    return (u32)(uintptr_t)&gMod005_rainactive_data_6;
}

static inline s32 *jfgRainColorsPtr(void) {
    return gMod005_rainactive_bss_27;
}

static inline JfgObjectSetup *jfgSidekickPadSpawnSetup(void) {
    void *raw = &gMod022_sidekickpadfree_data_19;
    return raw;
}

static inline JfgSidekickPadMarkerObj *jfgSidekickSetupSpawnObject(JfgObjectSetup *setup, s32 add_to_list) {
    void *setup_raw = setup;
    void *obj_raw = objSetupObject((s16 *)setup_raw, add_to_list);
    return obj_raw;
}

/* TODO: game_api.h types robotButton as scalar s32 instead of s32[3] (0x800A3210..0x800A3218). */
static inline s32 *jfgRobotButtonSlots(void) {
    return &robotButton;
}

static inline f32 *jfgSidekickObjAsF32Handle(JfgSidekickPadObj *obj) {
    void *raw = obj;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B00_H */
