#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B13_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B13_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_2.c and
 * src/game/modules/ai/mod_ai_2_ops.c (batch wave7_mods_ai_b13).
 */

/* Squadron patrol, animpath ring, and combat constants. */
#define JFG_SQUAD_OBJ_TYPE_BRANCH       0x1B
#define JFG_SQUAD_BRANCH_COUNT          4
#define JFG_SQUAD_ANIM_RING_LEN         4
#define JFG_SQUAD_ANIM_SLOT_STRIDE      0xB0
#define JFG_SQUAD_ANIM_NEXT_ARRAY_OFF   0xB00
#define JFG_SQUAD_ANIMPATH_ALLOC_SIZE   0x34
#define JFG_SQUAD_ANIMPATH_FLAG_LOOP    0x80U
#define JFG_SQUAD_ANIMPATH_TYPE_53      0x53
#define JFG_SQUAD_ALLOC_TAG             ((s32)0xFFFF00FFU)
#define JFG_SQUAD_PATH_LIST_MAX         16
#define JFG_SQUAD_PATH_LIST_NONE        0xFFU
#define JFG_SQUAD_OBJ_FLAG_ACTIVE       0x0400

#define JFG_SQUAD_FIRE_ANGLE_THRESH     0x0B
#define JFG_SQUAD_TURN_STEP_MAX         0x190
#define JFG_SQUAD_PATROL_RANGE_BONUS    0x28U
#define JFG_SQUAD_ORBIT_ANGLE_STEP      0x8C40U
#define JFG_SQUAD_ANCHOR_SCALE          0x10
#define JFG_SQUAD_ORBIT_Y_SCALE         8
#define JFG_SQUAD_BEHAVIOUR_IDLE        0
#define JFG_SQUAD_BEHAVIOUR_ORBIT       0x14
#define JFG_SQUAD_BEHAVIOUR_FACED       0x16
#define JFG_SQUAD_BEHAVIOUR_NODE_WAIT   0x17

#define JFG_PATROL_CMD_TYPE_NONE        1U
#define JFG_PATROL_CMD_MISSION_13_A     3U
#define JFG_PATROL_CMD_MISSION_13_B     9U
#define JFG_PATROL_CMD_POST_CHANGE_MASK 0x208U

#define JFG_SQUADDIE_FLAG02_BIT3        0x08U

typedef struct JfgAiActorObj JfgAiActorObj;

/* 52-byte AI patrol waypoint node stored in PatrolNodes[]. */
typedef struct JfgPatrolNodeB13 {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 reserved_0C[0x0C];       /* 0x0C..0x17 */
    u8 cmd_type_18;             /* 0x18 */
    u8 reserved_19[0x03];       /* 0x19..0x1B */
    u8 cmd_wait_1C;             /* 0x1C */
    u8 reserved_1D[0x14];       /* 0x1D..0x30 */
    u8 radius_31;               /* 0x31 */
    u8 reserved_32[0x02];       /* 0x32..0x33 */
} JfgPatrolNodeB13;

STATIC_ASSERT(sizeof(JfgPatrolNodeB13) == 0x34, "JfgPatrolNodeB13 must be 52 bytes");
STATIC_ASSERT(offsetof(JfgPatrolNodeB13, cmd_type_18) == 0x18, "JfgPatrolNodeB13.cmd_type_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolNodeB13, cmd_wait_1C) == 0x1C, "JfgPatrolNodeB13.cmd_wait_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolNodeB13, radius_31) == 0x31, "JfgPatrolNodeB13.radius_31 offset mismatch");

/* 20-byte trail history sample stored in PathLists[slot][idx]. */
typedef struct JfgTrailSample {
    Vec3f pos;                  /* 0x00..0x0B */
    Vec3s rot;                  /* 0x0C..0x11 */
    u16 reserved_12;            /* 0x12..0x13 */
} JfgTrailSample;

STATIC_ASSERT(sizeof(JfgTrailSample) == 0x14, "JfgTrailSample must be 20 bytes");
STATIC_ASSERT(offsetof(JfgTrailSample, rot) == 0x0C, "JfgTrailSample.rot offset mismatch");

/* Branch-selector object state (obj_type == 0x1B, obj->state_ptr). */
typedef struct JfgBranchNodeState {
    s16 path_ids[JFG_SQUAD_BRANCH_COUNT];     /* 0x00..0x07 */
    u8 weights[JFG_SQUAD_BRANCH_COUNT];       /* 0x08..0x0B */
    u8 node_indices[JFG_SQUAD_BRANCH_COUNT];  /* 0x0C..0x0F */
    u8 reserved_10;                           /* 0x10 */
    u8 tag_11;                                /* 0x11 */
} JfgBranchNodeState;

STATIC_ASSERT(offsetof(JfgBranchNodeState, weights) == 0x08, "JfgBranchNodeState.weights offset mismatch");
STATIC_ASSERT(offsetof(JfgBranchNodeState, node_indices) == 0x0C, "JfgBranchNodeState.node_indices offset mismatch");
STATIC_ASSERT(offsetof(JfgBranchNodeState, tag_11) == 0x11, "JfgBranchNodeState.tag_11 offset mismatch");

/* 44-byte doubly-linked animpath node copied into squadron ring buffers. */
typedef struct JfgSquadAnimNode {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s8 path_id_06;              /* 0x06 */
    u8 flags_07;                /* 0x07 */
    f32 speed_08;               /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    s16 aux_rot_x_18;               /* 0x18 */
    s16 aux_rot_y_1A;               /* 0x1A */
    s16 aux_rot_z_1C;               /* 0x1C */
    u8 branch_tag_1E;           /* 0x1E */
    u8 reserved_1F;             /* 0x1F */
    f32 aux_speed_20;               /* 0x20 */
    struct JfgSquadAnimNode *prev; /* 0x24 */
    struct JfgSquadAnimNode *next; /* 0x28 */
} JfgSquadAnimNode;

STATIC_ASSERT(offsetof(JfgSquadAnimNode, path_id_06) == 0x06, "JfgSquadAnimNode.path_id_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadAnimNode, pos) == 0x0C, "JfgSquadAnimNode.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadAnimNode, branch_tag_1E) == 0x1E, "JfgSquadAnimNode.branch_tag_1E offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSquadAnimNode) == 0x2C, "JfgSquadAnimNode must be 44 bytes");
STATIC_ASSERT(offsetof(JfgSquadAnimNode, prev) == 0x24, "JfgSquadAnimNode.prev offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadAnimNode, next) == 0x28, "JfgSquadAnimNode.next offset mismatch");
#endif

/* 52-byte animpath header stored in animpath[path_id]. */
typedef struct JfgSquadAnimPath {
    u8 param_00;                /* 0x00 */
    u8 remaining_nodes;         /* 0x01 */
    s16 param_02;               /* 0x02 */
    s16 param_04;               /* 0x04 */
    u8 param_06;                /* 0x06 */
    u8 param_07;                /* 0x07 */
    JfgAiActorObj *obj;         /* 0x08 */
    f32 rate_0C;                /* 0x0C */
    f32 progress_10;            /* 0x10 */
    u8 cur_06;                  /* 0x14 */
    u8 cur_07;                  /* 0x15 */
    u8 flags_16;                /* 0x16 */
    u8 node_count;              /* 0x17 */
    JfgSquadAnimNode *cur_node; /* 0x18 */
    f32 timer_1C;               /* 0x1C */
    JfgSquadAnimNode *nodes;    /* 0x20 */
    u8 reserved_24[0x10];       /* 0x24..0x33 */
} JfgSquadAnimPath;

STATIC_ASSERT(offsetof(JfgSquadAnimPath, obj) == 0x08, "JfgSquadAnimPath.obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSquadAnimPath) == 0x34, "JfgSquadAnimPath must be 52 bytes");
STATIC_ASSERT(offsetof(JfgSquadAnimPath, flags_16) == 0x16, "JfgSquadAnimPath.flags_16 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadAnimPath, cur_node) == 0x18, "JfgSquadAnimPath.cur_node offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadAnimPath, nodes) == 0x20, "JfgSquadAnimPath.nodes offset mismatch");
#endif

/* Squaddie per-member runtime state (gMod003_squadstidyeventlist_bss_17). */
typedef struct JfgSquaddieStateB13 {
    u8 flags_00;                /* 0x00 */
    u8 flags_01;                /* 0x01 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    u8 reserved_04[0x11];       /* 0x04..0x14 */
    u8 formation_slot_15;       /* 0x15 */
    u8 reserved_16[0x06];       /* 0x16..0x1B */
    s16 yaw_1C;                 /* 0x1C */
    u8 reserved_1E[0x0A];       /* 0x1E..0x27 */
    JfgAiActorObj *next_member; /* 0x28 */
    u8 reserved_2C[0x7A];       /* 0x2C..0xA5 */
    s16 health_A6;              /* 0xA6 */
} JfgSquaddieStateB13;

STATIC_ASSERT(offsetof(JfgSquaddieStateB13, formation_slot_15) == 0x15, "JfgSquaddieStateB13.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieStateB13, yaw_1C) == 0x1C, "JfgSquaddieStateB13.yaw_1C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieStateB13, next_member) == 0x28, "JfgSquaddieStateB13.next_member mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieStateB13, health_A6) == 0xA6, "JfgSquaddieStateB13.health_A6 mismatch");
#endif

/* Squadron mission/controller state (gMod003_squadstidyeventlist_bss_19). */
typedef struct JfgSquadMissionStateB13 {
    u8 squad_count_00;          /* 0x00 */
    u8 squad_count_01;          /* 0x01 */
    u8 reserved_02[0x0E];       /* 0x02..0x0F */
    s8 anchor_x_10;             /* 0x10 */
    s8 anchor_y_11;             /* 0x11 */
    s8 anchor_z_12;             /* 0x12 */
    u8 orbit_radius_13;         /* 0x13 */
    u8 orbit_height_14;         /* 0x14 */
    u8 reserved_15[0x09];       /* 0x15..0x1D */
    u8 trail_spacing_1E;        /* 0x1E */
    u8 reserved_1F[0x05];       /* 0x1F..0x23 */
    s8 move_speed_24;           /* 0x24 */
    u8 reserved_25[0x09];       /* 0x25..0x2D */
    s16 wait_timer_2E;          /* 0x2E */
    u8 region_30;               /* 0x30 */
    u8 follow_path_31;          /* 0x31 */
    u8 reserved_32;             /* 0x32 */
    s8 behaviour_33;            /* 0x33 */
    u8 reserved_34;             /* 0x34 */
    u8 cmd_active_35;           /* 0x35 */
    u8 trail_cursor_36;         /* 0x36 */
    u8 reserved_37[0x05];       /* 0x37..0x3B */
    s16 patrol_node_pair_3C;    /* 0x3C */
    s16 target_yaw_3E;          /* 0x3E */
    s16 node_pos_x;             /* 0x40 */
    s16 node_pos_y;             /* 0x42 */
    s16 node_pos_z;             /* 0x44 */
    u8 reserved_46[0x02];       /* 0x46..0x47 */
    Vec3f target_pos;           /* 0x48..0x53 */
    JfgAiActorObj *path_obj_54; /* 0x54 */
    JfgAiActorObj *member_head_58; /* 0x58 */
    u8 reserved_5C[0x04];       /* 0x5C..0x5F */
    u8 fire_delay_min_60;       /* 0x60 */
    u8 fire_delay_max_61;       /* 0x61 */
    u8 reserved_62[0x0A];       /* 0x62..0x6B */
    f32 speed_scale_6C;         /* 0x6C */
    u8 reserved_70[0x07];       /* 0x70..0x76 */
    u8 path_list_idx_77;        /* 0x77 */
    s8 squad_slot_78;           /* 0x78 */
    u8 ring_phase_79;           /* 0x79 */
} JfgSquadMissionStateB13;

STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, anchor_x_10) == 0x10, "JfgSquadMissionStateB13.anchor_x_10 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, trail_spacing_1E) == 0x1E, "JfgSquadMissionStateB13.trail_spacing_1E mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, move_speed_24) == 0x24, "JfgSquadMissionStateB13.move_speed_24 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, wait_timer_2E) == 0x2E, "JfgSquadMissionStateB13.wait_timer_2E mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, patrol_node_pair_3C) == 0x3C, "JfgSquadMissionStateB13.patrol_node_pair_3C mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, target_pos) == 0x48, "JfgSquadMissionStateB13.target_pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, path_obj_54) == 0x54, "JfgSquadMissionStateB13.path_obj_54 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, member_head_58) == 0x58, "JfgSquadMissionStateB13.member_head_58 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, fire_delay_min_60) == 0x60, "JfgSquadMissionStateB13.fire_delay_min_60 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, speed_scale_6C) == 0x6C, "JfgSquadMissionStateB13.speed_scale_6C mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, squad_slot_78) == 0x78, "JfgSquadMissionStateB13.squad_slot_78 mismatch");
STATIC_ASSERT(offsetof(JfgSquadMissionStateB13, ring_phase_79) == 0x79, "JfgSquadMissionStateB13.ring_phase_79 mismatch");
#endif

/* Player/camera control slice (gMod003_squadstidyeventlist_bss_21). */
typedef struct JfgSquadCtrlStateB13 {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    s16 offset_y_24;            /* 0x24 */
} JfgSquadCtrlStateB13;

STATIC_ASSERT(offsetof(JfgSquadCtrlStateB13, offset_y_24) == 0x24, "JfgSquadCtrlStateB13.offset_y_24 offset mismatch");

/* Generic AI actor / player / branch object instance. */
struct JfgAiActorObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale_08;               /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x20];       /* 0x28..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
    u8 reserved_6C[0x34];       /* 0x6C..0x9F */
    u8 queued_for_removal;      /* 0xA0 */
};

STATIC_ASSERT(offsetof(JfgAiActorObj, pos) == 0x0C, "JfgAiActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAiActorObj, vel) == 0x1C, "JfgAiActorObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgAiActorObj, obj_type) == 0x48, "JfgAiActorObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgAiActorObj, state_ptr) == 0x68, "JfgAiActorObj.state_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiActorObj, queued_for_removal) == 0xA0, "JfgAiActorObj.queued_for_removal offset mismatch");
#endif

/* Zero-cast ABI accessors for overlay globals and game_api.h interop. */

static inline JfgAiActorObj *jfgSquadGetCurActor(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline void jfgSquadSetCurActor(JfgAiActorObj *actor) {
    gMod003_squadstidyeventlist_bss_16 = actor;
}

static inline JfgSquaddieStateB13 *jfgSquadGetCurState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline void jfgSquadSetCurState(JfgSquaddieStateB13 *state) {
    gMod003_squadstidyeventlist_bss_17 = state;
}

static inline JfgAiActorObj *jfgSquadGetLeaderObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgSquadMissionStateB13 *jfgSquadGetMission(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline const JfgSquadCtrlStateB13 *jfgSquadGetCtrlState(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline JfgAiActorObj *jfgSquadGetTargetObj(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

static inline JfgAiActorObj *jfgSquadGetTrackedObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

static inline JfgPatrolNodeB13 *jfgSquadGetPatrolNodes(void) {
    return PatrolNodes;
}

static inline JfgTrailSample **jfgSquadGetPathLists(void) {
    void *raw = &PathLists;
    return raw;
}

static inline s32 *jfgSquadGetAnimPathNumbers(void) {
    return &AnimPathNumbers;
}

static inline JfgSquadAnimPath *jfgSquadGetAnimPath(s32 path_id) {
    uintptr_t addr = (uintptr_t)animpath[path_id];
    return (JfgSquadAnimPath *)addr;
}

static inline JfgSquadAnimPath *jfgSquadAllocAnimPath(s32 path_id) {
    OpaquePtr mem = mmAlloc(JFG_SQUAD_ANIMPATH_ALLOC_SIZE, JFG_SQUAD_ALLOC_TAG);
    animpath[path_id] = (u32)(uintptr_t)mem;
    return mem;
}

static inline JfgSquadAnimPath *jfgSquadWhichPathHasObject(JfgAiActorObj *obj) {
    OpaquePtr raw = animseqWhichPathHasObject((s32)(intptr_t)obj);
    return raw;
}

static inline JfgAiActorObj **jfgSquadGetObjList(s32 *out_start, s32 *out_end) {
    void *raw = objGetObjList(out_start, out_end);
    return raw;
}

/*
 * TODO: gMod003_squadstidyeventlist_bss_34 is typed as scalar s32 in
 * jfg_overlay_globals.h; it actually backs the 16x4 squad animpath ring buffer
 * (0xB0 bytes per slot) followed at +0xB00 (before bss_35) by the
 * 16-entry OpaquePtr cursor array for next source animpath nodes.
 */
static inline JfgSquadAnimNode *jfgSquadGetAnimRing(s32 squad_slot) {
    u8 *base = (u8 *)(void *)&gMod003_squadstidyeventlist_bss_34;
    void *slot_ptr = base + (squad_slot * JFG_SQUAD_ANIM_SLOT_STRIDE);
    return slot_ptr;
}

static inline JfgSquadAnimNode *jfgSquadGetNextSourceNode(s32 squad_slot) {
    u8 *base = (u8 *)(void *)&gMod003_squadstidyeventlist_bss_34;
    void *array_raw = base + JFG_SQUAD_ANIM_NEXT_ARRAY_OFF;
    JfgSquadAnimNode **slots = array_raw;
    return slots[squad_slot];
}

static inline void jfgSquadSetNextSourceNode(s32 squad_slot, JfgSquadAnimNode *node) {
    u8 *base = (u8 *)(void *)&gMod003_squadstidyeventlist_bss_34;
    void *array_raw = base + JFG_SQUAD_ANIM_NEXT_ARRAY_OFF;
    JfgSquadAnimNode **slots = array_raw;
    slots[squad_slot] = node;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B13_H */
