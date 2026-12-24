#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B09_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B09_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_16.c and
 * src/game/modules/ai/mod_ai_16_helpers.c (batch wave7_mods_ai_b09).
 */

/* Spider spit procedural texture constants. */
#define JFG_SPIT_INIT_PARTICLE_BURST    8
#define JFG_SPIT_SPAWN_INTERVAL_FRAMES  3
#define JFG_SPIT_PARTICLE_COUNT         16
#define JFG_SPIT_INTENSITY_SCALE        8
#define JFG_SPIT_ALPHA_HI_SHIFT         4
#define JFG_SPIT_ALPHA_MAX              0xFF
#define JFG_SPIT_TMEM_WORD_SWAP_MASK    2

/* Patrol node and pathfinding constants. */
#define JFG_PATROL_MAX_NEIGHBORS        6
#define JFG_PATROL_ITEM_TYPE_LINK       0x60
#define JFG_PATROL_ITEM_TYPE_NODE       0x61
#define JFG_PATROL_ALLOC_TAG            ((s32)0xFFFF00FFU)
#define JFG_PATROL_LINK_DIR_FWD         0x40U
#define JFG_PATROL_LINK_DIR_REV         0x80U
#define JFG_PATROL_LINK_FLAGS_MASK      0x1FU
#define JFG_PATROL_NODE_FLAGS_MASK      0x3FU
#define JFG_PATROL_NODE_HI_SHIFT        6
#define JFG_PATROL_NODE_HI_MASK         0xC0U

#define JFG_PATH_QUEUE_CAP              24
#define JFG_PATH_QUEUE_STATE_END        0
#define JFG_PATH_QUEUE_STATE_OPEN       1
#define JFG_PATH_QUEUE_MAX_DEPTH        7

/* Squadron node command and state constants. */
#define JFG_SQUAD_STATUS_ACTIVE_LIMIT   6
#define JFG_SQUAD_MODE_PATROL           2
#define JFG_SQUAD_MODE_ALT              0x0C
#define JFG_SQUAD_FALLBACK_BEHAVIOUR    3

#define JFG_NODE_CMD_SET_BEHAVIOUR      2
#define JFG_NODE_CMD_MISSION_13_A       3
#define JFG_NODE_CMD_MISSION_2          4
#define JFG_NODE_CMD_DISBAND            7
#define JFG_NODE_CMD_INVULN_STATE       8
#define JFG_NODE_CMD_MISSION_13_B       9

#define JFG_NODE_CMD_MISSION_TYPE       2
#define JFG_NODE_CMD_MISSION_SUB_13     0x13
#define JFG_NODE_CMD_MISSION_SUB_2      2
#define JFG_NODE_CMD_STATE_33_VAL       0x22

#define JFG_SQUAD_EXIT_SLOT_COUNT       4
#define JFG_SQUAD_SMART_RECORD_CAP      0x40
#define JFG_AI_REGION_EXCLUSION_FLAG    0x10

/* 12-byte spider spit particle state (16 entries at gMod151_spiderspitinit_bss_1). */
typedef struct JfgSpitParticle {
    s16 x;          /* 0x00 (8.8 fixed-point pixel X) */
    s16 y;          /* 0x02 (8.8 fixed-point pixel Y) */
    s16 vx;         /* 0x04 (8.8 fixed-point velocity X) */
    s16 vy;         /* 0x06 (8.8 fixed-point velocity Y) */
    s16 reserved;   /* 0x08 */
    s16 lifetime;   /* 0x0A */
} JfgSpitParticle;

STATIC_ASSERT(sizeof(JfgSpitParticle) == 0x0C, "JfgSpitParticle must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSpitParticle, lifetime) == 0x0A, "JfgSpitParticle.lifetime offset mismatch");

/* CPU-generated spit texture descriptor passed to GenerateSpitTexture. */
typedef struct JfgSpitTextureDesc {
    u8 width;       /* 0x00 */
    u8 height;      /* 0x01 */
    u8 pad_02[0x1E];
    s16 pixels[1];  /* 0x20: IA88 texel buffer */
} JfgSpitTextureDesc;

STATIC_ASSERT(offsetof(JfgSpitTextureDesc, pixels) == 0x20, "JfgSpitTextureDesc.pixels offset mismatch");

/* 52-byte AI patrol waypoint node stored in PatrolNodes[]. */
typedef struct Wave7ModsAiJfgPatrolNode {
    Vec3f pos;                  /* 0x00 */
    u8 pad_0C[4];               /* 0x0C */
    s32 runtime_10;             /* 0x10 */
    u16 path_cost;              /* 0x14 */
    u8 node_id;                 /* 0x16 */
    u8 flags_17;                /* 0x17 */
    u8 group_tags[4];           /* 0x18 */
    u8 extra_tag;               /* 0x1C */
    u8 neighbors[6];            /* 0x1D */
    s8 neighbor_flags[6];       /* 0x23 */
    u8 neighbor_costs[6];       /* 0x29 */
    u8 blocked_by;              /* 0x2F */
    u8 region_group;            /* 0x30 */
    u8 param_31;                /* 0x31 */
    u8 param_32;                /* 0x32 */
    u8 param_33;                /* 0x33 */
} Wave7ModsAiJfgPatrolNode;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgPatrolNode) == 0x34, "JfgPatrolNode must be 52 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgPatrolNode, neighbors) == 0x1D, "JfgPatrolNode.neighbors offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgPatrolNode, neighbor_flags) == 0x23, "JfgPatrolNode.neighbor_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgPatrolNode, neighbor_costs) == 0x29, "JfgPatrolNode.neighbor_costs offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgPatrolNode, blocked_by) == 0x2F, "JfgPatrolNode.blocked_by offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgPatrolNode, region_group) == 0x30, "JfgPatrolNode.region_group offset mismatch");

/* 16-byte A* / BFS search queue entry at gMod154_getclosestpatrolnode_bss_1. */
typedef struct JfgPathQueueEntry {
    f32 score;                  /* 0x00 */
    u16 cost;                   /* 0x04 */
    u8 path_nodes[8];           /* 0x06 */
    u8 depth;                   /* 0x0E */
    u8 state;                   /* 0x0F */
} JfgPathQueueEntry;

STATIC_ASSERT(sizeof(JfgPathQueueEntry) == 0x10, "JfgPathQueueEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgPathQueueEntry, cost) == 0x04, "JfgPathQueueEntry.cost offset mismatch");
STATIC_ASSERT(offsetof(JfgPathQueueEntry, depth) == 0x0E, "JfgPathQueueEntry.depth offset mismatch");
STATIC_ASSERT(offsetof(JfgPathQueueEntry, state) == 0x0F, "JfgPathQueueEntry.state offset mismatch");

/* Squad member state attached at JfgObject.state_ptr (0x68). */
typedef struct Wave7ModsAiJfgSquadMemberState {
    u8 pad_00[0x28];            /* 0x00 */
    JfgObject *next_squaddie;   /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_2C[4];               /* 0x2C */
#endif
    u8 status_30;               /* 0x30 */
    u8 pad_31;                  /* 0x31 */
    u8 mode_32;                 /* 0x32 */
    u8 pad_33[9];               /* 0x33 */
    s16 patrol_node_pair;       /* 0x3C */
    u8 pad_3E[0x0C];            /* 0x3E */
    u8 mission_param_4A;        /* 0x4A */
    u8 pad_4B[0x19];            /* 0x4B */
    u8 squad_id_64;             /* 0x64 */
} Wave7ModsAiJfgSquadMemberState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberState, next_squaddie) == 0x28, "JfgSquadMemberState.next_squaddie offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberState, status_30) == 0x30, "JfgSquadMemberState.status_30 offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberState, mode_32) == 0x32, "JfgSquadMemberState.mode_32 offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberState, patrol_node_pair) == 0x3C, "JfgSquadMemberState.patrol_node_pair offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberState, mission_param_4A) == 0x4A, "JfgSquadMemberState.mission_param_4A offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberState, squad_id_64) == 0x64, "JfgSquadMemberState.squad_id_64 offset mismatch");

/* Active squadron controller baddy state cached in gMod154_getclosestpatrolnode_bss_8. */
typedef struct JfgSquadBaddyState {
    u8 squad_count;             /* 0x00 */
    u8 pad_01[3];               /* 0x01 */
    u8 mode_04;                 /* 0x04 */
    u8 pad_05[2];               /* 0x05 */
    u8 behaviour_07;            /* 0x07 */
    u8 pad_08[0x24];            /* 0x08 */
    u16 baddy_type;             /* 0x2C */
    u8 pad_2E[5];               /* 0x2E */
    s8 cmd_state_33;                /* 0x33 */
    u8 pad_34[8];               /* 0x34 */
    s16 patrol_node_pair;       /* 0x3C */
    s16 cmd_timer_3E;               /* 0x3E */
    s16 node_pos_x;             /* 0x40 */
    s16 node_pos_y;             /* 0x42 */
    s16 node_pos_z;             /* 0x44 */
    u8 pad_46[2];               /* 0x46 */
    Vec3f target_pos;           /* 0x48 */
    u8 pad_54[4];               /* 0x54 */
    JfgObject *leader_obj;      /* 0x58 */
} JfgSquadBaddyState;

STATIC_ASSERT(offsetof(JfgSquadBaddyState, mode_04) == 0x04, "JfgSquadBaddyState.mode_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, behaviour_07) == 0x07, "JfgSquadBaddyState.behaviour_07 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, baddy_type) == 0x2C, "JfgSquadBaddyState.baddy_type offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, cmd_state_33) == 0x33, "JfgSquadBaddyState.cmd_state_33 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, patrol_node_pair) == 0x3C, "JfgSquadBaddyState.patrol_node_pair offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, node_pos_x) == 0x40, "JfgSquadBaddyState.node_pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, target_pos) == 0x48, "JfgSquadBaddyState.target_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyState, leader_obj) == 0x58, "JfgSquadBaddyState.leader_obj offset mismatch");

/* Patrol node command descriptor passed to PerformNodeCommand. */
typedef struct JfgNodeCommand {
    u8 pad_00[0x18];            /* 0x00 */
    u8 cmd_type;                /* 0x18 */
    u8 arg1;                    /* 0x19 */
    u8 arg2;                    /* 0x1A */
    u8 arg3;                    /* 0x1B */
    u8 arg4;                    /* 0x1C */
} JfgNodeCommand;

STATIC_ASSERT(offsetof(JfgNodeCommand, cmd_type) == 0x18, "JfgNodeCommand.cmd_type offset mismatch");
STATIC_ASSERT(offsetof(JfgNodeCommand, arg4) == 0x1C, "JfgNodeCommand.arg4 offset mismatch");

/* Level item stream record headers parsed by PatrolPathsInit. */
typedef struct JfgLevelItemHeader {
    s16 type;                   /* 0x00 */
    u8 size;                    /* 0x02 */
} JfgLevelItemHeader;

typedef struct JfgLevelPatrolNodeDef {
    s16 type;                   /* 0x00 (0x61) */
    u8 size;                    /* 0x02 */
    u8 pad_03;                  /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 group_tags[4];           /* 0x0A */
    u8 extra_tag;               /* 0x0E */
    u8 node_id;                 /* 0x0F */
    u8 flags_10;                /* 0x10 */
    u8 param_11;                /* 0x11 */
    u8 param_12;                /* 0x12 */
    u8 pad_13;                  /* 0x13 */
    u8 param_14;                /* 0x14 */
    s8 flags_15;                /* 0x15 */
} JfgLevelPatrolNodeDef;

STATIC_ASSERT(offsetof(JfgLevelPatrolNodeDef, pos_x) == 0x04, "JfgLevelPatrolNodeDef.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelPatrolNodeDef, node_id) == 0x0F, "JfgLevelPatrolNodeDef.node_id offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelPatrolNodeDef, flags_15) == 0x15, "JfgLevelPatrolNodeDef.flags_15 offset mismatch");

typedef struct JfgLevelPatrolLinkDef {
    s16 type;                   /* 0x00 (0x60) */
    u8 size;                    /* 0x02 */
    u8 pad_03[7];               /* 0x03 */
    u8 node_a;                  /* 0x0A */
    u8 node_b;                  /* 0x0B */
    u8 link_flags;              /* 0x0C */
    u8 edge_cost;               /* 0x0D */
    u8 pad_0E;                  /* 0x0E */
    u8 dir_flags;               /* 0x0F */
} JfgLevelPatrolLinkDef;

STATIC_ASSERT(offsetof(JfgLevelPatrolLinkDef, node_a) == 0x0A, "JfgLevelPatrolLinkDef.node_a offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelPatrolLinkDef, dir_flags) == 0x0F, "JfgLevelPatrolLinkDef.dir_flags offset mismatch");

/* 16-byte smart squadron allocation slot freed in _AutoExit00155. */
typedef struct JfgSquadExitSlot {
    u8 pad_00[8];               /* 0x00 */
    OpaquePtr alloc_ptr;        /* 0x08 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_0C[4];               /* 0x0C */
#endif
} JfgSquadExitSlot;

STATIC_ASSERT(sizeof(JfgSquadExitSlot) == 0x10, "JfgSquadExitSlot must be 16 bytes");
STATIC_ASSERT(offsetof(JfgSquadExitSlot, alloc_ptr) == 0x08, "JfgSquadExitSlot.alloc_ptr offset mismatch");

/* 20-byte smart squadron navigation record at gMod155_squadroncontrolsmart_bss_2. */
typedef struct JfgSquadSmartRecord {
    s16 x0;                     /* 0x00 */
    s16 z0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 z1;                     /* 0x06 */
    u32 timestamp;              /* 0x08 */
    s32 param4;                 /* 0x0C */
    s32 flags_10;               /* 0x10 */
} JfgSquadSmartRecord;

STATIC_ASSERT(sizeof(JfgSquadSmartRecord) == 0x14, "JfgSquadSmartRecord must be 20 bytes");
STATIC_ASSERT(offsetof(JfgSquadSmartRecord, timestamp) == 0x08, "JfgSquadSmartRecord.timestamp offset mismatch");

/* Linked AI region descriptor checked by squadroncontrolsmart_step_2. */
typedef struct JfgAiRegion {
    u8 pad_00[0x10];            /* 0x00 */
    struct JfgAiRegion *next;   /* 0x10 */
    s32 flags;                  /* 0x14 (32-bit) / 0x18 (64-bit) */
} JfgAiRegion;

STATIC_ASSERT(offsetof(JfgAiRegion, next) == 0x10, "JfgAiRegion.next offset mismatch");
STATIC_ASSERT(offsetof(JfgAiRegion, flags) == (0x10 + sizeof(OpaquePtr)), "JfgAiRegion.flags offset mismatch");

/* 128-byte baddy table entry addressed via BaddyDataArray + (idx << 7). */
typedef struct JfgBaddyDataEntry {
    u8 data[0x80];
} JfgBaddyDataEntry;

STATIC_ASSERT(sizeof(JfgBaddyDataEntry) == 0x80, "JfgBaddyDataEntry must be 128 bytes");

/* Zero-cast ABI helpers. */
static inline u8 *jfgGetCpuTexBufA(s32 slot_idx) {
    s32 *slots = &CpuTexSpaceA;
    return (u8 *)(uintptr_t)(u32)slots[slot_idx];
}

static inline u8 *jfgGetCpuTexBufB(s32 slot_idx) {
    s32 *slots = &CpuTexSpaceB;
    return (u8 *)(uintptr_t)(u32)slots[slot_idx];
}

static inline JfgSpitParticle *jfgGetSpitParticles(void) {
    OpaquePtr raw = &gMod151_spiderspitinit_bss_1;
    return raw;
}

static inline Wave7ModsAiJfgPatrolNode *jfgGetPatrolNodes(void) {
    OpaquePtr raw = PatrolNodes;
    return raw;
}

static inline JfgPathQueueEntry *jfgGetPathQueueEntries(void) {
    OpaquePtr raw = &gMod154_getclosestpatrolnode_bss_1;
    return raw;
}

static inline JfgObject **jfgGetSquadronList(s32 *out_count) {
    OpaquePtr raw = squadsGetSquadronList(out_count);
    return raw;
}

static inline JfgSquadBaddyState *jfgGetCurrentBaddyState(void) {
    OpaquePtr raw = gMod154_getclosestpatrolnode_bss_8;
    return raw;
}

static inline void jfgSetCurrentBaddyState(JfgSquadBaddyState *state) {
    gMod154_getclosestpatrolnode_bss_8 = state;
}

static inline void jfgRemoveSquaddieObj(JfgObject *obj) {
    OpaquePtr raw = obj;
    RemoveSquaddie(raw);
}

static inline const JfgLevelItemHeader *jfgLevelItemHeaderAt(const u8 *cursor) {
    const void *raw = cursor;
    return raw;
}

static inline const JfgLevelPatrolNodeDef *jfgLevelPatrolNodeAt(const u8 *cursor) {
    const void *raw = cursor;
    return raw;
}

static inline const JfgLevelPatrolLinkDef *jfgLevelPatrolLinkAt(const u8 *cursor) {
    const void *raw = cursor;
    return raw;
}

static inline OpaquePtr jfgGetClosestPlayerObj(void) {
    return (OpaquePtr)(uintptr_t)(u32)squadsGetClosestPlayer();
}

static inline OpaquePtr jfgGetBaddyDataEntry(s32 baddy_idx) {
    JfgBaddyDataEntry *table = (JfgBaddyDataEntry *)(uintptr_t)(u32)BaddyDataArray;
    return &table[baddy_idx];
}

static inline JfgObject *jfgGetPlayerObject(s32 player_idx) {
    return (JfgObject *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgSquadExitSlot *jfgGetSquadExitSlots(void) {
    OpaquePtr raw = &gMod155_squadroncontrolsmart_bss_24;
    return raw;
}

static inline JfgSquadSmartRecord *jfgGetSquadSmartRecords(void) {
    OpaquePtr raw = gMod155_squadroncontrolsmart_bss_2;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B09_H */
