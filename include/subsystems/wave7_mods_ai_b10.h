#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B10_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B10_H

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
 * src/game/modules/ai/mod_ai_16_ops.c (batch wave7_mods_ai_b10).
 *
 * TODO (shared header ABI notes):
 * - game_api.h types getclosestpatrolnode_step_3 and getclosestpatrolnode_step_5
 *   as returning u8, but the binary returns u16 with bit 0x0100 indicating a
 *   complete path to the target node (checked by FallBackToSniperPoint).
 * - game_api.h types getclosestpatrolnode_step_6 as returning u8, but the
 *   binary returns signed s32 status codes (-1, -2, -3) or u8 blocked_by.
 * - game_api.h types GetClosestPatrolNode and GetFurthestPatrolNode arg 3 as
 *   u8 instead of f32 (pos_z).
 */

#define JFG_PATROL_QUEUE_CAP                24
#define JFG_PATROL_MAX_NEIGHBORS            6
#define JFG_PATROL_INITIAL_COST             0xFFFFU

#define JFG_PATROL_QUEUE_EMPTY              0U
#define JFG_PATROL_QUEUE_OPEN               1U
#define JFG_PATROL_QUEUE_VISITED            2U
#define JFG_PATROL_QUEUE_CLOSED             3U

#define JFG_PATROL_PATH_FOUND_BIT           0x0100U

#define JFG_PATROL_NODE_FLAG_SNIPER         0x02U
#define JFG_PATROL_NODE_FLAG_RESTRICTED     0x04U
#define JFG_PATROL_LINK_WEIGHT_MASK         0x1FU
#define JFG_PATROL_LINK_FLAG_20             0x20U

#define JFG_PATROL_STATUS_SAME_NODE         (-1)
#define JFG_PATROL_STATUS_ZERO_NODE         (-2)
#define JFG_PATROL_STATUS_RESTRICTED        (-3)
#define JFG_PATROL_STATUS_SQUAD_BLOCK_MIN   2

#define JFG_PATROL_BADDY_ALLOW_RESTRICTED   0x0200

#define JFG_SQUAD_MODE_FLEE_FURTHEST        0x13U
#define JFG_PATHFIND_MODE_CLOSEST           0x03U

#define JFG_SQUAD_BADDY_FLAG28_LINK_20      0x0020U
#define JFG_SQUAD_BADDY_FLAG28_AT_GOAL      0x0400U

#define JFG_SNIPER_CANDIDATE_COUNT          4
#define JFG_SNIPER_MIN_PLAYER_DIST          700.0f

/* 52-byte AI patrol waypoint node stored in PatrolNodes[]. */
typedef struct JfgPatrolWaypoint {
    Vec3f pos;                  /* 0x00 */
    u8 pad_0C[4];               /* 0x0C */
    s32 runtime_10;             /* 0x10 */
    u16 path_cost;              /* 0x14 */
    u8 node_id;                 /* 0x16 */
    u8 flags_17;                /* 0x17 */
    u8 group_tags[4];           /* 0x18 */
    u8 extra_tag;               /* 0x1C */
    u8 neighbors[6];            /* 0x1D */
    u8 neighbor_flags[6];       /* 0x23 */
    u8 neighbor_costs[6];       /* 0x29 */
    u8 blocked_by;              /* 0x2F */
    u8 region_group;            /* 0x30 */
    u8 param_31;                /* 0x31 */
    u8 param_32;                /* 0x32 */
    u8 param_33;                /* 0x33 */
} JfgPatrolWaypoint;

STATIC_ASSERT(sizeof(JfgPatrolWaypoint) == 0x34, "JfgPatrolWaypoint must be 52 bytes");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, path_cost) == 0x14, "JfgPatrolWaypoint.path_cost offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, node_id) == 0x16, "JfgPatrolWaypoint.node_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, flags_17) == 0x17, "JfgPatrolWaypoint.flags_17 offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, neighbors) == 0x1D, "JfgPatrolWaypoint.neighbors offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, neighbor_flags) == 0x23, "JfgPatrolWaypoint.neighbor_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, neighbor_costs) == 0x29, "JfgPatrolWaypoint.neighbor_costs offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, blocked_by) == 0x2F, "JfgPatrolWaypoint.blocked_by offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolWaypoint, region_group) == 0x30, "JfgPatrolWaypoint.region_group offset mismatch");

/* 16-byte A* / BFS search queue entry at gMod154_getclosestpatrolnode_bss_1. */
typedef struct JfgPatrolQueueSlot {
    f32 score;                  /* 0x00 */
    u16 cost;                   /* 0x04 */
    u8 path_nodes[8];           /* 0x06 */
    u8 depth;                   /* 0x0E */
    u8 state;                   /* 0x0F */
} JfgPatrolQueueSlot;

STATIC_ASSERT(sizeof(JfgPatrolQueueSlot) == 0x10, "JfgPatrolQueueSlot must be 16 bytes");
STATIC_ASSERT(offsetof(JfgPatrolQueueSlot, cost) == 0x04, "JfgPatrolQueueSlot.cost offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolQueueSlot, path_nodes) == 0x06, "JfgPatrolQueueSlot.path_nodes offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolQueueSlot, depth) == 0x0E, "JfgPatrolQueueSlot.depth offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolQueueSlot, state) == 0x0F, "JfgPatrolQueueSlot.state offset mismatch");

/* Active squadron controller state cached in gMod154_getclosestpatrolnode_bss_8. */
typedef struct JfgPatrolSquadState {
    u8 pad_00[0x28];            /* 0x00..0x27 */
    u16 flags_28;               /* 0x28 */
    u8 pad_2A[0x08];            /* 0x2A..0x31 */
    u8 mode_32;                 /* 0x32 */
    u8 pad_33[0x25];            /* 0x33..0x57 */
    JfgObject *leader_obj;      /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_5C[0x08];            /* 0x5C..0x63 */
#else
    u8 pad_60[0x04];            /* 0x60..0x63 */
#endif
    u8 squad_id_64;             /* 0x64 */
    u8 pad_65[0x0F];            /* 0x65..0x73 */
    u8 current_node_74;         /* 0x74 */
} JfgPatrolSquadState;

STATIC_ASSERT(offsetof(JfgPatrolSquadState, flags_28) == 0x28, "JfgPatrolSquadState.flags_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolSquadState, mode_32) == 0x32, "JfgPatrolSquadState.mode_32 offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolSquadState, leader_obj) == 0x58, "JfgPatrolSquadState.leader_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolSquadState, squad_id_64) == 0x64, "JfgPatrolSquadState.squad_id_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolSquadState, current_node_74) == 0x74, "JfgPatrolSquadState.current_node_74 offset mismatch");

/* Baddy table entry cached in gMod154_getclosestpatrolnode_bss_9. */
typedef struct JfgPatrolBaddyDef {
    u8 pad_00[0x24];            /* 0x00..0x23 */
    s32 flags_24;               /* 0x24 */
} JfgPatrolBaddyDef;

STATIC_ASSERT(offsetof(JfgPatrolBaddyDef, flags_24) == 0x24, "JfgPatrolBaddyDef.flags_24 offset mismatch");

STATIC_ASSERT(sizeof(gMod154_getclosestpatrolnode_bss_4) == sizeof(f32), "bss_4 must store 32-bit float");
STATIC_ASSERT(sizeof(gMod154_getclosestpatrolnode_bss_5) == sizeof(f32), "bss_5 must store 32-bit float");

/* Zero-cast ABI helpers. */
static inline JfgPatrolWaypoint *jfgGetPatrolWaypoints(void) {
    OpaquePtr raw = PatrolNodes;
    return raw;
}

static inline JfgPatrolQueueSlot *jfgGetPatrolQueue(void) {
    OpaquePtr raw = &gMod154_getclosestpatrolnode_bss_1;
    return raw;
}

static inline JfgPatrolQueueSlot *jfgGetPatrolQueueCursor(void) {
    OpaquePtr raw = gMod154_getclosestpatrolnode_bss_3;
    return raw;
}

static inline void jfgSetPatrolQueueCursor(JfgPatrolQueueSlot *slot) {
    gMod154_getclosestpatrolnode_bss_3 = slot;
}

static inline f32 jfgGetPatrolTargetX(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod154_getclosestpatrolnode_bss_4, sizeof(val));
    return val;
}

static inline void jfgSetPatrolTargetX(f32 val) {
    memcpy(&gMod154_getclosestpatrolnode_bss_4, &val, sizeof(val));
}

static inline f32 jfgGetPatrolTargetZ(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod154_getclosestpatrolnode_bss_5, sizeof(val));
    return val;
}

static inline void jfgSetPatrolTargetZ(f32 val) {
    memcpy(&gMod154_getclosestpatrolnode_bss_5, &val, sizeof(val));
}

static inline JfgPatrolSquadState *jfgGetPatrolSquadState(void) {
    OpaquePtr raw = gMod154_getclosestpatrolnode_bss_8;
    return raw;
}

static inline JfgPatrolBaddyDef *jfgGetPatrolBaddyDef(void) {
    OpaquePtr raw = gMod154_getclosestpatrolnode_bss_9;
    return raw;
}

static inline JfgObject *jfgGetPatrolTrackedPlayer(void) {
    OpaquePtr raw = gMod154_getclosestpatrolnode_bss_10;
    return raw;
}

static inline OpaquePtr jfgQueueFullSentinel(void) {
    return (OpaquePtr)(uintptr_t)1U;
}

static inline s16 jfgGetClosestPatrolNodePos(f32 x, f32 y, f32 z, s32 region_group) {
    /* TODO: game_api.h types GetClosestPatrolNode arg 3 as u8 instead of f32. */
    u32 z_bits = 0;
    memcpy(&z_bits, &z, sizeof(z_bits));
    return GetClosestPatrolNode(x, y, (u8)z_bits, region_group);
}

static inline s32 jfgGetFurthestPatrolNodePos(f32 x, f32 y, f32 z, s32 region_group) {
    /* TODO: game_api.h types GetFurthestPatrolNode arg 3 as u8 instead of f32. */
    u32 z_bits = 0;
    memcpy(&z_bits, &z, sizeof(z_bits));
    return GetFurthestPatrolNode(x, y, (u8)z_bits, region_group);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B10_H */
