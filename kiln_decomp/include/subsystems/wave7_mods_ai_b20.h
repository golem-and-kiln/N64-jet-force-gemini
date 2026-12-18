#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B20_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B20_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/ai/mod_ai_6.c
 *   - src/game/modules/ai/mod_ai_6_ops.c
 * (batch wave7_mods_ai_b20).
 */

/* Squaddie state flags and thresholds. */
#define JFG_B20_SQUADDIE_FLAG0_AIRBORNE     0x04U
#define JFG_B20_SQUADDIE_FLAG0_FIXED_YAW    0x10U
#define JFG_B20_SQUADDIE_FLAG0_SPEED_5X     0x40U

#define JFG_B20_SQUADDIE_FLAG1_SPEED_5X_ALT 0x02U
#define JFG_B20_SQUADDIE_FLAG1_FALL_CHECK   0x04U
#define JFG_B20_SQUADDIE_FLAG1_YAW_LOCKED   0x08U
#define JFG_B20_SQUADDIE_FLAG1_MODE_0C_OVR  0x20U
#define JFG_B20_SQUADDIE_FLAG1_AIM_TARGET   0x40U

#define JFG_B20_SQUADDIE_FLAG2_HOVER_BRAKE  0x08U
#define JFG_B20_SQUADDIE_FLAG2_SPEED_2X     0x10U

#define JFG_B20_SQUADDIE_FLAG3_NO_MOVE      0x04

#define JFG_B20_SQUADDIE_MODE_IDLE          5U
#define JFG_B20_SQUADDIE_MODE_HOLD_6        6U
#define JFG_B20_SQUADDIE_MODE_HOLD_7        7U
#define JFG_B20_SQUADDIE_MODE_INACTIVE      0x14U

#define JFG_B20_MISSION_WAYPOINT_ACTION     0x13U
#define JFG_B20_MISSION_PATROL_POINT        0x0DU
#define JFG_B20_MISSION_HOLD                5U
#define JFG_B20_ANIM_HOLD_THRESHOLD         9

/* Squadron mode / behaviour / flags constants. */
#define JFG_B20_SQUAD_MODE_PATROL_2         2U
#define JFG_B20_SQUAD_MODE_HOLD_9           9U
#define JFG_B20_SQUAD_MODE_FOLLOW_B         0x0BU
#define JFG_B20_SQUAD_MODE_FOLLOW_C         0x0CU
#define JFG_B20_SQUAD_MODE_SMART_FACER      0x11U
#define JFG_B20_SQUAD_MODE_FOLLOW_12        0x12U
#define JFG_B20_SQUAD_MODE_PATROL_13        0x13U

#define JFG_B20_SQUAD_BEHAVIOUR_TARGET_19   0x19U
#define JFG_B20_SQUAD_BEHAVIOUR_PATROL_1D   0x1DU
#define JFG_B20_SQUAD_BEHAVIOUR_EVENT_21    0x21U

#define JFG_B20_SQUAD_SUBSTATE_3            3U
#define JFG_B20_SQUAD_SUBSTATE_4            4U
#define JFG_B20_SQUAD_SUBSTATE31_TARGET     5U
#define JFG_B20_SQUAD_SUBSTATE31_RETREAT_7  7U
#define JFG_B20_SQUAD_SUBSTATE31_RETREAT_A  0x0AU

#define JFG_B20_SQUAD_FLAG28_NO_GROUND      0x0030U
#define JFG_B20_SQUAD_FLAG28_AIM_TARGET     0x0400U
#define JFG_B20_SQUAD_FLAG28_FORCE_HEADING  0x1000U

#define JFG_B20_SQUAD_TYPE_FLOPSY_DOG       0x0112U

#define JFG_B20_BADDY_FLAG_WALK_STEP        0x0010U
#define JFG_B20_BADDY_FLAG_GRAVITY          0x0400U
#define JFG_B20_ANIM_FLAG_ROT_LOCKED        0x02000000U
#define JFG_B20_PATROL_NODE_TYPE_FIXED_Y    8U

/* Angle, speed, and physics constants. */
#define JFG_B20_TURN_ANGLE_MIN              0x1000
#define JFG_B20_TURN_ANGLE_SPAN             0x2000
#define JFG_B20_TURN_ANGLE_INV_SCALE        (1.0f / 8192.0f)
#define JFG_B20_YAW_HALF_TURN               0x8000
#define JFG_B20_FIXED_YAW_BASE              0xC000
#define JFG_B20_HEAD_YAW_LIMIT              0x6978
#define JFG_B20_ACCEL_SCALE_10              10.0f
#define JFG_B20_BRAKE_RANGE_THRESHOLD       20.0f
#define JFG_B20_GROUND_SNAP_MARGIN          12.0f

/* 52-byte patrol waypoint node stored in PatrolNodes[]. */
typedef struct JfgB20PatrolNode {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 reserved_0C[0x0C];       /* 0x0C..0x17 */
    u8 node_type_18;            /* 0x18 */
    u8 reserved_19[0x1B];       /* 0x19..0x33 */
} JfgB20PatrolNode;

STATIC_ASSERT(sizeof(JfgB20PatrolNode) == 0x34, "JfgB20PatrolNode must be 52 bytes");
STATIC_ASSERT(offsetof(JfgB20PatrolNode, node_type_18) == 0x18, "JfgB20PatrolNode.node_type_18 mismatch");

/* 16-byte AI sensory event entry in gMod003_squadstidyeventlist_bss_28[]. */
typedef struct JfgB20SquadEventEntry {
    s16 pos_x;                  /* 0x00 */
    s16 pos_y;                  /* 0x02 */
    s16 pos_z;                  /* 0x04 */
    u8 reserved_06[0x0A];       /* 0x06..0x0F */
} JfgB20SquadEventEntry;

STATIC_ASSERT(sizeof(JfgB20SquadEventEntry) == 0x10, "JfgB20SquadEventEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB20SquadEventEntry, pos_z) == 0x04, "JfgB20SquadEventEntry.pos_z mismatch");

/* Actor setup definition slice at squaddie->setup_ptr_3C. */
typedef struct JfgB20SquaddieSetupDef {
    u8 reserved_00[0x0D];       /* 0x00..0x0C */
    u8 yaw_byte_0D;             /* 0x0D */
} JfgB20SquaddieSetupDef;

STATIC_ASSERT(offsetof(JfgB20SquaddieSetupDef, yaw_byte_0D) == 0x0D, "JfgB20SquaddieSetupDef.yaw_byte_0D mismatch");

/* Animation metadata record returned by GetAnimData(). */
typedef struct JfgB20AnimData {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    u32 flags_04;               /* 0x04 */
} JfgB20AnimData;

STATIC_ASSERT(offsetof(JfgB20AnimData, flags_04) == 0x04, "JfgB20AnimData.flags_04 mismatch");

/* Shared actor object instance (squaddie, squadron controller, target). */
typedef struct JfgB20SquadObj {
    Vec3s rot;                              /* 0x00..0x05 */
    u8 reserved_06[0x06];                   /* 0x06..0x0B */
    Vec3f pos;                              /* 0x0C..0x17 */
    u8 reserved_18[0x04];                   /* 0x18..0x1B */
    Vec3f vel;                              /* 0x1C..0x27 */
    u8 reserved_28[0x14];                   /* 0x28..0x3B */
    JfgB20SquaddieSetupDef *setup_ptr_3C;   /* 0x3C */
} JfgB20SquadObj;

STATIC_ASSERT(offsetof(JfgB20SquadObj, rot) == 0x00, "JfgB20SquadObj.rot mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadObj, pos) == 0x0C, "JfgB20SquadObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadObj, vel) == 0x1C, "JfgB20SquadObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB20SquadObj, setup_ptr_3C) == 0x3C, "JfgB20SquadObj.setup_ptr_3C mismatch");
#endif

/* Per-squaddie runtime state at gMod003_squadstidyeventlist_bss_17. */
typedef struct JfgB20SquaddieState {
    u8 flags_00;                /* 0x00 */
    u8 flags_01;                /* 0x01 */
    u8 flags_02;                /* 0x02 */
    s8 flags_03;                /* 0x03 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    u8 mode_0A;                 /* 0x0A */
    u8 reserved_0B;             /* 0x0B */
    s16 head_yaw_0C;            /* 0x0C */
    u8 reserved_0E[0x09];       /* 0x0E..0x16 */
    u8 squaddie_flag_17;                /* 0x17 */
    u8 reserved_18[0x02];       /* 0x18..0x19 */
    u8 mission_id_1A;           /* 0x1A */
    u8 substate_1B;             /* 0x1B */
    s16 move_yaw_1C;            /* 0x1C */
    s16 turn_timer_1E;          /* 0x1E */
    f32 speed_20;               /* 0x20 */
    u8 reserved_24[0x27];       /* 0x24..0x4A */
    u8 anim_slot_4B;            /* 0x4B */
    s16 turn_vel_4C;            /* 0x4C */
    u8 reserved_4E[0x16];       /* 0x4E..0x63 */
    JfgB20SquadObj *target_obj_64; /* 0x64 */
} JfgB20SquaddieState;

STATIC_ASSERT(offsetof(JfgB20SquaddieState, flags_03) == 0x03, "JfgB20SquaddieState.flags_03 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, mode_0A) == 0x0A, "JfgB20SquaddieState.mode_0A mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, head_yaw_0C) == 0x0C, "JfgB20SquaddieState.head_yaw_0C mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, squaddie_flag_17) == 0x17, "JfgB20SquaddieState.squaddie_flag_17 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, mission_id_1A) == 0x1A, "JfgB20SquaddieState.mission_id_1A mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, substate_1B) == 0x1B, "JfgB20SquaddieState.substate_1B mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, move_yaw_1C) == 0x1C, "JfgB20SquaddieState.move_yaw_1C mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, turn_timer_1E) == 0x1E, "JfgB20SquaddieState.turn_timer_1E mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, speed_20) == 0x20, "JfgB20SquaddieState.speed_20 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, anim_slot_4B) == 0x4B, "JfgB20SquaddieState.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgB20SquaddieState, turn_vel_4C) == 0x4C, "JfgB20SquaddieState.turn_vel_4C mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB20SquaddieState, target_obj_64) == 0x64, "JfgB20SquaddieState.target_obj_64 mismatch");
#endif

/* Squadron controller state at gMod003_squadstidyeventlist_bss_19. */
typedef struct JfgB20SquadronState {
    u8 reserved_00[0x1B];       /* 0x00..0x1A */
    s8 fixed_yaw_1B;            /* 0x1B */
    u8 reserved_1C[0x08];       /* 0x1C..0x23 */
    s8 max_fwd_speed_24;        /* 0x24 */
    s8 min_speed_25;            /* 0x25 */
    u8 max_accel_26;            /* 0x26 */
    u8 reserved_27;             /* 0x27 */
    u16 flags_28;               /* 0x28 */
    u8 reserved_2A[0x02];       /* 0x2A..0x2B */
    u16 baddy_type_2C;          /* 0x2C */
    u8 reserved_2E[0x02];       /* 0x2E..0x2F */
    u8 substate_30;             /* 0x30 */
    u8 substate_31;             /* 0x31 */
    u8 mode_32;                 /* 0x32 */
    u8 behaviour_33;            /* 0x33 */
    u8 reserved_34[0x08];       /* 0x34..0x3B */
    s16 patrol_nodes_3C;        /* 0x3C */
    u8 reserved_3E[0x0A];       /* 0x3E..0x47 */
    Vec3f offset_pos_48;        /* 0x48..0x53 (y == height_4C) */
    u8 reserved_54[0x04];       /* 0x54..0x57 */
    JfgB20SquadObj *member_head_58; /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x09];       /* 0x5C..0x64 */
#else
    u8 reserved_60[0x05];       /* 0x60..0x64 */
#endif
    s8 event_idx_65;            /* 0x65 */
} JfgB20SquadronState;

STATIC_ASSERT(offsetof(JfgB20SquadronState, fixed_yaw_1B) == 0x1B, "JfgB20SquadronState.fixed_yaw_1B mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, max_fwd_speed_24) == 0x24, "JfgB20SquadronState.max_fwd_speed_24 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, min_speed_25) == 0x25, "JfgB20SquadronState.min_speed_25 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, max_accel_26) == 0x26, "JfgB20SquadronState.max_accel_26 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, flags_28) == 0x28, "JfgB20SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, baddy_type_2C) == 0x2C, "JfgB20SquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, mode_32) == 0x32, "JfgB20SquadronState.mode_32 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, patrol_nodes_3C) == 0x3C, "JfgB20SquadronState.patrol_nodes_3C mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, offset_pos_48) == 0x48, "JfgB20SquadronState.offset_pos_48 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, member_head_58) == 0x58, "JfgB20SquadronState.member_head_58 mismatch");
STATIC_ASSERT(offsetof(JfgB20SquadronState, event_idx_65) == 0x65, "JfgB20SquadronState.event_idx_65 mismatch");

/* Baddy configuration block at gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgB20BaddyData {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    f32 stop_dist_10;           /* 0x10 */
    f32 engage_dist_14;         /* 0x14 */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    u32 flags_24;               /* 0x24 */
} JfgB20BaddyData;

STATIC_ASSERT(offsetof(JfgB20BaddyData, stop_dist_10) == 0x10, "JfgB20BaddyData.stop_dist_10 mismatch");
STATIC_ASSERT(offsetof(JfgB20BaddyData, engage_dist_14) == 0x14, "JfgB20BaddyData.engage_dist_14 mismatch");
STATIC_ASSERT(offsetof(JfgB20BaddyData, flags_24) == 0x24, "JfgB20BaddyData.flags_24 mismatch");

/* Mission yaw-override handler stored in gMod003_squadstidyeventlist_data_12 + 0x218. */
typedef s32 (*JfgB20MissionYawHandlerFn)(
    OpaquePtr actor,
    s16 *out_yaw,
    s32 target_x_bits,
    s32 target_z_bits
);

typedef struct JfgB20SquadData12Block {
    u8 reserved_000[0x218];                             /* 0x000..0x217 */
    JfgB20MissionYawHandlerFn mission_yaw_handlers[1];  /* 0x218.. */
} JfgB20SquadData12Block;

STATIC_ASSERT(offsetof(JfgB20SquadData12Block, mission_yaw_handlers) == 0x218,
              "JfgB20SquadData12Block.mission_yaw_handlers mismatch");

/* Zero-cast ABI and overlay-global accessors. */

static inline s32 jfgB20F32Bits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline const JfgB20PatrolNode *jfgB20PatrolNodes(void) {
    return PatrolNodes;
}

static inline const JfgB20SquadEventEntry *jfgB20SquadEvents(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_28;
    return raw;
}

static inline const JfgB20SquadData12Block *jfgB20SquadData12(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    return raw;
}

static inline JfgB20SquadObj *jfgB20SquaddieObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgB20SquaddieState *jfgB20SquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgB20SquadObj *jfgB20SquadronObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgB20SquadronState *jfgB20SquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline const JfgB20BaddyData *jfgB20BaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline f32 jfgB20GetTargetDist(void) {
    return gMod003_squadstidyeventlist_bss_24;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_8 as s32 instead of f32. */
static inline f32 jfgB20GetDesiredSpeed(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_8, sizeof(val));
    return val;
}

static inline void jfgB20SetDesiredSpeed(f32 val) {
    memcpy(&gMod003_squadstidyeventlist_bss_8, &val, sizeof(val));
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_9..11 as s32 instead of f32. */
static inline f32 jfgB20GetGoalPosX(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_9, sizeof(val));
    return val;
}

static inline f32 jfgB20GetGoalPosY(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_10, sizeof(val));
    return val;
}

static inline f32 jfgB20GetGoalPosZ(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_11, sizeof(val));
    return val;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_26/27 as s32 instead of s16. */
static inline s16 jfgB20GetDesiredYaw(void) {
    return (s16)gMod003_squadstidyeventlist_bss_26;
}

static inline s16 jfgB20GetTargetYaw(void) {
    return (s16)gMod003_squadstidyeventlist_bss_27;
}

static inline void jfgB20SetTargetYaw(s16 yaw) {
    gMod003_squadstidyeventlist_bss_27 = (s32)yaw;
}

/* TODO: game_api.h types GetAnimData return value as s32 instead of pointer. */
static inline const JfgB20AnimData *jfgB20GetAnimData(OpaquePtr obj) {
    return (const JfgB20AnimData *)(uintptr_t)(u32)GetAnimData(obj);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B20_H */
