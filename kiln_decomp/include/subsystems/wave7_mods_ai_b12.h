#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B12_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for:
 *   src/game/modules/ai/mod_ai_17_ops.c
 *   src/game/modules/ai/mod_ai_18.c
 *   src/game/modules/ai/mod_ai_1_ops.c
 * (batch wave7_mods_ai_b12).
 */

/* Smart squadron navigation & pathfinding constants (mod_155_squadroncontrolsmart). */
#define JFG_SMART_PATH_POOL_CAP         32
#define JFG_SMART_PATH_MAX_STEPS        20
#define JFG_SMART_VISITED_CAP           64
#define JFG_SMART_NAV_ALLOC_TAG         0xFFFF

#define JFG_SMART_FLAG_ACTIVE           0x01U
#define JFG_SMART_FLAG_OPEN             0x02U
#define JFG_SMART_FLAG_ARRIVED          0x04U
#define JFG_SMART_FLAG_STATE_MASK       0x03U
#define JFG_SMART_GEN_SHIFT             2

#define JFG_SMART_CTRL_STATE_MASK       0x04000000U
#define JFG_SMART_CTRL_FORCE_BIT        0x00000800U
#define JFG_SMART_CTRL_BADDY_OVERRIDE   0x00000200U
#define JFG_SMART_STATUS_BLOCKED        0x04U
#define JFG_SMART_FLAGS7_HOLD           0x01U
#define JFG_SMART_MISSION_ATTACK        0x13U
#define JFG_SMART_MISSION_HOLD_FACE     0x0BU
#define JFG_SMART_REGION_MISSION_FLAG   2
#define JFG_SMART_STUCK_THRESHOLD       6
#define JFG_SMART_ARRIVAL_DIST_SQ       200.0f
#define JFG_SMART_VERTEX_INSET_PAD      15.0f
#define JFG_SMART_ANGLE_HALF_TURN       0x8000
#define JFG_SMART_ANGLE_QUARTER_TURN    0x4000
#define JFG_SMART_EDGE_NONE             0xFFU
#define JFG_SMART_REGION_NONE           0U
#define JFG_SMART_DIST_INFINITE         0xFFFFFFFFU
#define JFG_SMART_F32_U32_LIMIT         4294967296.0f

/* Squaddie event handler constants (mod_003_squadstidyeventlist). */
#define JFG_SQUAD_SUBSTATE_INIT         1U
#define JFG_SQUAD_SUBSTATE_ACTIVE       4U
#define JFG_SQUAD_SUBSTATE_FINISH       5U

#define JFG_SQUAD_FLAG0_ACTIVE          0x20U
#define JFG_SQUAD_FLAG2_AIRBORNE_LOCK   0x08U
#define JFG_SQUAD_FLAG6_TURN_VALID      0x40U
#define JFG_SQUAD_FLAG8_EFFECT_ACTIVE   0x04U
#define JFG_SQUAD_DEF_FLAG_NO_ESCAPE    0x80U
#define JFG_SQUAD_HITBOX_DEAD_BIT       0x04U
#define JFG_SQUAD_HITBOX_STATE_MASK     0xF0U

#define JFG_SQUAD_ANIM_SLOT_IDLE        0
#define JFG_SQUAD_ANIM_SLOT_ACTION      3
#define JFG_SQUAD_ANIM_GROUP_ACTION     3
#define JFG_SQUAD_BADDY_FLOPSY          0x112U
#define JFG_SQUAD_MIN_ALIVE_COUNT       2
#define JFG_SQUAD_MISSION_STATE_READY   2U
#define JFG_SQUAD_MISSION_STATE_DONE    3U
#define JFG_SQUAD_MISSION_RECOVER       0x10
#define JFG_SQUAD_HOLD_ANIM_ID          0x3B
#define JFG_SQUAD_ACTION_TIMER_A        0x2DU
#define JFG_SQUAD_ACTION_TIMER_B        0x1EU
#define JFG_SQUAD_FALL_ANIM_THRESHOLD   0.5f
#define JFG_SQUAD_ANGLE_OFFSET_BASE     0xC000
#define JFG_SQUAD_BYTE_ANGLE_SHIFT      8

/* 4-byte 2D region vertex coordinate pair. */
typedef struct Wave7ModsAiJfgRegionVertexV2 {
    s16 x;                      /* 0x00 */
    s16 z;                      /* 0x02 */
} Wave7ModsAiJfgRegionVertexV2;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgRegionVertexV2) == 4, "JfgRegionVertex must be 4 bytes");

/* AI navigation polygon region header returned by GetRegion. */
typedef struct JfgSmartAiRegion {
    Wave7ModsAiJfgRegionVertexV2 *verts;     /* 0x00 */
    u32 vert_count;             /* 0x04 */
    u8 reserved_08[0x08];       /* 0x08..0x0F */
    struct JfgSmartAiRegion *next; /* 0x10 */
    s32 flags;                  /* 0x14 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    u8 mission_a_28;            /* 0x28 */
    u8 mission_b_29;            /* 0x29 */
    u8 mission_c_2A;            /* 0x2A */
    u8 reserved_2B;             /* 0x2B */
} JfgSmartAiRegion;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartAiRegion, vert_count) == 0x04, "JfgSmartAiRegion.vert_count mismatch");
STATIC_ASSERT(offsetof(JfgSmartAiRegion, next) == 0x10, "JfgSmartAiRegion.next mismatch");
STATIC_ASSERT(offsetof(JfgSmartAiRegion, flags) == 0x14, "JfgSmartAiRegion.flags mismatch");
STATIC_ASSERT(offsetof(JfgSmartAiRegion, mission_a_28) == 0x28, "JfgSmartAiRegion.mission_a_28 mismatch");
#endif

/* Line-of-sight / region-crossing query result populated by DoesLineCrossRegion. */
typedef struct JfgRegionCrossResult {
    s16 hit_x;                  /* 0x00 */
    s16 hit_z;                  /* 0x02 */
    u8 edge_idx;                /* 0x04 */
    u8 adj_edge_a;              /* 0x05 */
    u8 adj_edge_b;              /* 0x06 */
    u8 region_idx;              /* 0x07 */
    u8 extra_flag;              /* 0x08 */
    u8 reserved_09;             /* 0x09 */
} JfgRegionCrossResult;

STATIC_ASSERT(offsetof(JfgRegionCrossResult, edge_idx) == 0x04, "JfgRegionCrossResult.edge_idx mismatch");
STATIC_ASSERT(offsetof(JfgRegionCrossResult, adj_edge_a) == 0x05, "JfgRegionCrossResult.adj_edge_a mismatch");
STATIC_ASSERT(offsetof(JfgRegionCrossResult, adj_edge_b) == 0x06, "JfgRegionCrossResult.adj_edge_b mismatch");
STATIC_ASSERT(offsetof(JfgRegionCrossResult, region_idx) == 0x07, "JfgRegionCrossResult.region_idx mismatch");
STATIC_ASSERT(offsetof(JfgRegionCrossResult, extra_flag) == 0x08, "JfgRegionCrossResult.extra_flag mismatch");

/* 20-byte smart squadron navigation record at gMod155_squadroncontrolsmart_bss_2. */
typedef struct JfgSmartRecord {
    s16 x0;                     /* 0x00 */
    s16 z0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 z1;                     /* 0x06 */
    u32 timestamp;              /* 0x08 */
    s32 param4;                 /* 0x0C */
    s32 flags_10;               /* 0x10 */
} JfgSmartRecord;

STATIC_ASSERT(sizeof(JfgSmartRecord) == 0x14, "JfgSmartRecord must be 20 bytes");
STATIC_ASSERT(offsetof(JfgSmartRecord, param4) == 0x0C, "JfgSmartRecord.param4 mismatch");
STATIC_ASSERT(offsetof(JfgSmartRecord, flags_10) == 0x10, "JfgSmartRecord.flags_10 mismatch");

/* 132-byte path candidate node in gMod155_squadroncontrolsmart_bss_1[32]. */
typedef struct Wave7ModsAiJfgSmartPathNode {
    s16 x[JFG_SMART_PATH_MAX_STEPS];            /* 0x00..0x27 */
    s16 z[JFG_SMART_PATH_MAX_STEPS];            /* 0x28..0x4F */
    u8 edge_idx[JFG_SMART_PATH_MAX_STEPS];      /* 0x50..0x63 */
    u8 region_idx[JFG_SMART_PATH_MAX_STEPS];    /* 0x64..0x77 */
    u8 count_78;                                /* 0x78 */
    u8 flags_79;                                /* 0x79 */
    u16 reserved_7A;                            /* 0x7A..0x7B */
    f32 path_len_7C;                            /* 0x7C..0x7F */
    u32 dist_to_goal_80;                        /* 0x80..0x83 */
} Wave7ModsAiJfgSmartPathNode;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgSmartPathNode) == 0x84, "JfgSmartPathNode must be 132 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, z) == 0x28, "JfgSmartPathNode.z mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, edge_idx) == 0x50, "JfgSmartPathNode.edge_idx mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, region_idx) == 0x64, "JfgSmartPathNode.region_idx mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, count_78) == 0x78, "JfgSmartPathNode.count_78 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, flags_79) == 0x79, "JfgSmartPathNode.flags_79 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, path_len_7C) == 0x7C, "JfgSmartPathNode.path_len_7C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartPathNode, dist_to_goal_80) == 0x80, "JfgSmartPathNode.dist_to_goal_80 mismatch");

/* 8-byte visited cell entry in gMod155_squadroncontrolsmart_bss_7[64]. */
typedef struct JfgSmartVisitedCell {
    s16 x;                      /* 0x00 */
    s16 z;                      /* 0x02 */
    u32 best_dist;              /* 0x04 */
} JfgSmartVisitedCell;

STATIC_ASSERT(sizeof(JfgSmartVisitedCell) == 8, "JfgSmartVisitedCell must be 8 bytes");

/* 32-byte per-member smart navigation runtime allocated at ctrl_state->nav_state_B0. */
typedef struct Wave7ModsAiJfgSmartNavState {
    s8 mode_00;                 /* 0x00 */
    u8 wait_timer_01;           /* 0x01 */
    u8 stuck_ticks_02;          /* 0x02 */
    u8 flags_03;                /* 0x03 */
    s32 record_id_04;           /* 0x04 */
    s16 safe_x_08;              /* 0x08 */
    s16 safe_z_0A;              /* 0x0A */
    s16 goal_x_0C;              /* 0x0C */
    s16 goal_z_0E;              /* 0x0E */
    s16 step_x_10;              /* 0x10 */
    s16 step_z_12;              /* 0x12 */
    s16 wp_x_14;                /* 0x14 */
    s16 wp_z_16;                /* 0x16 */
    u32 best_dist_sq_18;        /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
} Wave7ModsAiJfgSmartNavState;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgSmartNavState) == 0x20, "JfgSmartNavState must be 32 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartNavState, safe_x_08) == 0x08, "JfgSmartNavState.safe_x_08 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartNavState, goal_x_0C) == 0x0C, "JfgSmartNavState.goal_x_0C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartNavState, step_x_10) == 0x10, "JfgSmartNavState.step_x_10 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartNavState, wp_x_14) == 0x14, "JfgSmartNavState.wp_x_14 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartNavState, best_dist_sq_18) == 0x18, "JfgSmartNavState.best_dist_sq_18 mismatch");

/* Baddy data record slice returned by GetBaddyData(). */
typedef struct Wave7ModsAiJfgSmartBaddyData {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    u32 flags_24;               /* 0x24 */
} Wave7ModsAiJfgSmartBaddyData;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSmartBaddyData, flags_24) == 0x24, "JfgSmartBaddyData.flags_24 mismatch");

/* Smart leader squadron state slice at leader_obj->state_ptr. */
typedef struct JfgSmartLeaderState {
    u8 reserved_00[0x38];       /* 0x00..0x37 */
    u8 mode_even_38;            /* 0x38 */
    u8 mode_odd_39;             /* 0x39 */
    u8 reserved_3A[0x2A];       /* 0x3A..0x63 */
    u8 squad_id_64;             /* 0x64 */
    u8 reserved_65[0x15];       /* 0x65..0x79 */
    s8 region_id_7A;            /* 0x7A */
} JfgSmartLeaderState;

STATIC_ASSERT(offsetof(JfgSmartLeaderState, mode_even_38) == 0x38, "JfgSmartLeaderState.mode_even_38 mismatch");
STATIC_ASSERT(offsetof(JfgSmartLeaderState, squad_id_64) == 0x64, "JfgSmartLeaderState.squad_id_64 mismatch");
STATIC_ASSERT(offsetof(JfgSmartLeaderState, region_id_7A) == 0x7A, "JfgSmartLeaderState.region_id_7A mismatch");

/* Smart object hitbox slice at obj->hitbox_4C. */
typedef struct JfgSmartObjHitbox {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    f32 radius_24;              /* 0x24 */
} JfgSmartObjHitbox;

STATIC_ASSERT(offsetof(JfgSmartObjHitbox, radius_24) == 0x24, "JfgSmartObjHitbox.radius_24 mismatch");

typedef struct JfgSmartObj JfgSmartObj;

/* Smart squaddie controller state slice at obj->state_ptr (0x68). */
typedef struct JfgSmartCtrlState {
    s32 flags_00;               /* 0x00 */
    u8 reserved_04[0x03];       /* 0x04..0x06 */
    u8 flags_07;                /* 0x07 */
    u8 reserved_08[0x0D];       /* 0x08..0x14 */
    u8 formation_slot_15;       /* 0x15 */
    u8 reserved_16[0x02];       /* 0x16..0x17 */
    u8 status_18;               /* 0x18 */
    u8 reserved_19;             /* 0x19 */
    u8 mission_type_1A;         /* 0x1A */
    u8 reserved_1B[0x09];       /* 0x1B..0x23 */
    JfgSmartObj *leader_obj;    /* 0x24 */
    u8 reserved_28[0x10];       /* 0x28..0x37 */
    Vec3f dest_pos;             /* 0x38..0x43 */
    u8 reserved_44[0x20];       /* 0x44..0x63 */
    JfgSmartObj *target_obj;    /* 0x64 */
    u8 reserved_68[0x48];       /* 0x68..0xAF */
    Wave7ModsAiJfgSmartNavState *nav_state_B0; /* 0xB0 */
} JfgSmartCtrlState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartCtrlState, formation_slot_15) == 0x15, "JfgSmartCtrlState.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgSmartCtrlState, leader_obj) == 0x24, "JfgSmartCtrlState.leader_obj mismatch");
STATIC_ASSERT(offsetof(JfgSmartCtrlState, dest_pos) == 0x38, "JfgSmartCtrlState.dest_pos mismatch");
STATIC_ASSERT(offsetof(JfgSmartCtrlState, target_obj) == 0x64, "JfgSmartCtrlState.target_obj mismatch");
STATIC_ASSERT(offsetof(JfgSmartCtrlState, nav_state_B0) == 0xB0, "JfgSmartCtrlState.nav_state_B0 mismatch");
#endif

/* Smart actor object passed to SmartMover, SmartFacer, and step_7. */
struct JfgSmartObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    JfgSmartObjHitbox *hitbox_4C; /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
};

STATIC_ASSERT(offsetof(JfgSmartObj, pos) == 0x0C, "JfgSmartObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartObj, hitbox_4C) == 0x4C, "JfgSmartObj.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgSmartObj, state_ptr) == 0x68, "JfgSmartObj.state_ptr mismatch");
#endif

/* Candidate entry checked by squadroncontrolsmart_step_8. */
typedef struct JfgSmartMemberTag {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s32 squad_member_id_10;     /* 0x10 */
} JfgSmartMemberTag;

STATIC_ASSERT(offsetof(JfgSmartMemberTag, squad_member_id_10) == 0x10, "JfgSmartMemberTag.squad_member_id_10 mismatch");

/* Squaddie event handler structures (mod_ai_1_ops.c / mod_003_squadstidyeventlist). */
typedef struct JfgSquaddieDef {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    u16 flags_14;               /* 0x14 */
} JfgSquaddieDef;

STATIC_ASSERT(offsetof(JfgSquaddieDef, flags_14) == 0x14, "JfgSquaddieDef.flags_14 mismatch");

typedef struct JfgSquaddieActorHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
    u8 state_08;                /* 0x08 */
    u8 reserved_09[0x07];       /* 0x09..0x0F */
    f32 pos_y_10;               /* 0x10 */
    u8 reserved_14[0x08];       /* 0x14..0x1B */
    f32 vel_y_1C;               /* 0x1C */
    u8 reserved_20[0x08];       /* 0x20..0x27 */
    f32 fall_threshold_28;      /* 0x28 */
} JfgSquaddieActorHitbox;

STATIC_ASSERT(offsetof(JfgSquaddieActorHitbox, health_06) == 0x06, "JfgSquaddieActorHitbox.health_06 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieActorHitbox, state_08) == 0x08, "JfgSquaddieActorHitbox.state_08 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieActorHitbox, pos_y_10) == 0x10, "JfgSquaddieActorHitbox.pos_y_10 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieActorHitbox, vel_y_1C) == 0x1C, "JfgSquaddieActorHitbox.vel_y_1C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieActorHitbox, fall_threshold_28) == 0x28, "JfgSquaddieActorHitbox.fall_threshold_28 mismatch");

typedef struct JfgSquaddieActor {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x18];       /* 0x28..0x3F */
    JfgSquaddieDef *def_40;     /* 0x40 */
    u8 reserved_44[0x08];       /* 0x44..0x4B */
    JfgSquaddieActorHitbox *hitbox_4C; /* 0x4C */
} JfgSquaddieActor;

STATIC_ASSERT(offsetof(JfgSquaddieActor, pos) == 0x0C, "JfgSquaddieActor.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieActor, vel) == 0x1C, "JfgSquaddieActor.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieActor, def_40) == 0x40, "JfgSquaddieActor.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieActor, hitbox_4C) == 0x4C, "JfgSquaddieActor.hitbox_4C mismatch");
#endif

typedef struct JfgSquaddieCtrlRuntime {
    u8 flags_00;                /* 0x00 */
    u8 reserved_01;             /* 0x01 */
    u8 flags_02;                /* 0x02 */
    u8 reserved_03[0x03];       /* 0x03..0x05 */
    u8 flags_06;                /* 0x06 */
    u8 reserved_07;             /* 0x07 */
    u8 flags_08;                /* 0x08 */
    s8 flags_09;                /* 0x09 */
    u8 reserved_0A[0x06];       /* 0x0A..0x0F */
    s16 turn_delta_10;          /* 0x10 */
    u8 reserved_12[0x08];       /* 0x12..0x19 */
    s8 mission_type_1A;         /* 0x1A */
    u8 substate_1B;             /* 0x1B */
    u8 reserved_1C[0x14];       /* 0x1C..0x2F */
    f32 timer_30;               /* 0x30 */
    u8 reserved_34[0x17];       /* 0x34..0x4A */
    u8 anim_slot_4B;            /* 0x4B */
    u8 reserved_4C[0x04];       /* 0x4C..0x4F */
    u8 param_50;                /* 0x50 */
    u8 param_51;                /* 0x51 */
    u8 param_52;                /* 0x52 */
    u8 reserved_53[0x6D];       /* 0x53..0xBF */
    OpaquePtr track_light_C0;   /* 0xC0 */
    OpaquePtr light_C4;         /* 0xC4 */
    OpaquePtr effect_obj_C8;    /* 0xC8 */
} JfgSquaddieCtrlRuntime;

STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, turn_delta_10) == 0x10, "JfgSquaddieCtrlRuntime.turn_delta_10 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, substate_1B) == 0x1B, "JfgSquaddieCtrlRuntime.substate_1B mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, timer_30) == 0x30, "JfgSquaddieCtrlRuntime.timer_30 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, anim_slot_4B) == 0x4B, "JfgSquaddieCtrlRuntime.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, param_50) == 0x50, "JfgSquaddieCtrlRuntime.param_50 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, track_light_C0) == 0xC0, "JfgSquaddieCtrlRuntime.track_light_C0 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, light_C4) == 0xC4, "JfgSquaddieCtrlRuntime.light_C4 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlRuntime, effect_obj_C8) == 0xC8, "JfgSquaddieCtrlRuntime.effect_obj_C8 mismatch");
#endif

typedef struct JfgSquaddieMission {
    u8 count_00;                /* 0x00 */
    u8 reserved_01[0x29];       /* 0x01..0x29 */
    s16 drain_factor_2A;        /* 0x2A */
    u16 baddy_type_2C;          /* 0x2C */
    u8 reserved_2E[0x02];       /* 0x2E..0x2F */
    u8 substate_30;             /* 0x30 */
    u8 reserved_31[0x04];       /* 0x31..0x34 */
    s8 mission_flag_35;                 /* 0x35 */
} JfgSquaddieMission;

STATIC_ASSERT(offsetof(JfgSquaddieMission, drain_factor_2A) == 0x2A, "JfgSquaddieMission.drain_factor_2A mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieMission, baddy_type_2C) == 0x2C, "JfgSquaddieMission.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieMission, substate_30) == 0x30, "JfgSquaddieMission.substate_30 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieMission, mission_flag_35) == 0x35, "JfgSquaddieMission.mission_flag_35 mismatch");

/* Zero-cast ABI helpers for mod_ai_17_ops.c & mod_ai_18.c. */
static inline JfgSmartRecord *jfgGetSmartRecords(void) {
    return gMod155_squadroncontrolsmart_bss_2;
}

static inline JfgSmartRecord *jfgGetSmartActiveRecord(void) {
    return gMod155_squadroncontrolsmart_bss_19;
}

static inline void jfgSetSmartActiveRecord(JfgSmartRecord *rec) {
    gMod155_squadroncontrolsmart_bss_19 = rec;
}

static inline Wave7ModsAiJfgSmartPathNode *jfgGetSmartPathPool(void) {
    void *raw = &gMod155_squadroncontrolsmart_bss_1;
    return raw;
}

static inline JfgSmartVisitedCell *jfgGetSmartVisitedTable(void) {
    void *raw = &gMod155_squadroncontrolsmart_bss_7;
    return raw;
}

static inline Wave7ModsAiJfgSmartPathNode *jfgGetSmartPathCursor(void) {
    return (Wave7ModsAiJfgSmartPathNode *)(uintptr_t)(u32)gMod155_squadroncontrolsmart_bss_5;
}

static inline void jfgSetSmartPathCursor(Wave7ModsAiJfgSmartPathNode *node) {
    gMod155_squadroncontrolsmart_bss_5 = (s32)(uintptr_t)node;
}

static inline Wave7ModsAiJfgSmartPathNode *jfgS32PtrToSmartPathNode(s32 *raw_ptr) {
    void *raw = raw_ptr;
    return raw;
}

static inline s32 *jfgSmartPathNodeToS32Ptr(Wave7ModsAiJfgSmartPathNode *node) {
    void *raw = node;
    return raw;
}

static inline Wave7ModsAiJfgSmartPathNode *jfgU32ToSmartPathNode(u32 addr) {
    return (Wave7ModsAiJfgSmartPathNode *)(uintptr_t)addr;
}

static inline u32 jfgSmartPathNodeToU32(Wave7ModsAiJfgSmartPathNode *node) {
    return (u32)(uintptr_t)node;
}

static inline JfgSmartObj *jfgGetCurrentSmartObj(void) {
    return gMod155_squadroncontrolsmart_bss_13;
}

static inline JfgSmartCtrlState *jfgGetSmartCtrlState(void) {
    return gMod155_squadroncontrolsmart_bss_14;
}

static inline JfgSmartLeaderState *jfgGetSmartLeaderState(void) {
    return gMod155_squadroncontrolsmart_bss_16;
}

static inline Wave7ModsAiJfgSmartNavState *jfgGetSmartNavState(void) {
    return gMod155_squadroncontrolsmart_bss_17;
}

static inline Wave7ModsAiJfgSmartBaddyData *jfgGetSmartBaddyData(void) {
    return gMod155_squadroncontrolsmart_bss_25;
}

static inline JfgSmartAiRegion *jfgGetSmartRegionById(s32 region_id) {
    return (JfgSmartAiRegion *)(uintptr_t)(u32)GetRegion(region_id);
}

static inline JfgSmartAiRegion *jfgGetSmartCurrentRegion(void) {
    return (JfgSmartAiRegion *)(uintptr_t)(u32)gMod155_squadroncontrolsmart_bss_18;
}

static inline OpaquePtr jfgGetSmartCurrentRegionOpaque(void) {
    return (OpaquePtr)(uintptr_t)(u32)gMod155_squadroncontrolsmart_bss_18;
}

static inline void jfgSetSmartBaddyDataFromWord(s32 baddy_word) {
    gMod155_squadroncontrolsmart_bss_25 = (OpaquePtr)(uintptr_t)(u32)baddy_word;
}

static inline void jfgCallSmartStep6(JfgSmartObj *target) {
    void *raw = target;
    squadroncontrolsmart_step_6(raw);
}

/* TODO: jfg_overlay_globals.h types bss_3/4/11/12/22 as s32 instead of s16. */
static inline s16 jfgReadSmartHalfGlobal(const s32 *slot) {
    s16 val = 0;
    memcpy(&val, slot, sizeof(val));
    return val;
}

static inline void jfgWriteSmartHalfGlobal(s32 *slot, s16 val) {
    memcpy(slot, &val, sizeof(val));
}

static inline u32 jfgClampFloatToU32(f32 val) {
    if ((val < 0.0f) || (val >= JFG_SMART_F32_U32_LIMIT)) {
        return JFG_SMART_DIST_INFINITE;
    }
    return (u32)val;
}

/* Zero-cast ABI helpers for mod_ai_1_ops.c. */
static inline JfgSquaddieCtrlRuntime *jfgGetSquaddieCtrlRuntime(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgSquaddieMission *jfgGetSquaddieMission(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgSquaddieActor *jfgGetSquaddieTargetObj(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

static inline JfgSquaddieActor *jfgGetSquaddieFocusObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
static inline f32 jfgGetSquadBleedDt(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod003_squadstidyeventlist_bss_15, sizeof(val));
    return val;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B12_H */
