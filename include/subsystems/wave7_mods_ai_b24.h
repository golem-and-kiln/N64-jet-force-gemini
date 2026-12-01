#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B24_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B24_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_helpers.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_8_extra.c (batch wave7_mods_ai_b24).
 */

/* Squadron baddy types and formation constants. */
#define JFG_B24_SQUAD_TYPE_SPIDER           0xE1U
#define JFG_B24_SQUAD_TYPE_GALAXIAN_BATS    0x2CEU
#define JFG_B24_FORMATION_FOLLOW_TARGET     5U

/* Squadron mode bits (flags_1A >> 12) and status values (status_30). */
#define JFG_B24_SQUAD_MODE_SHIFT            12
#define JFG_B24_SQUAD_MODE_PATROL_BOUNDS    1U
#define JFG_B24_SQUAD_MODE_ALT_STANDBY      2U
#define JFG_B24_SQUAD_MODE_DISABLED         4U
#define JFG_B24_SQUAD_MODE_SPAWN_CONTINUE   5U

#define JFG_B24_SQUAD_STATUS_IDLE           0U
#define JFG_B24_SQUAD_STATUS_SPAWNING       1U
#define JFG_B24_SQUAD_STATUS_ACTIVE         2U
#define JFG_B24_SQUAD_STATUS_ENGAGING_A     3U
#define JFG_B24_SQUAD_STATUS_RETREAT        4U
#define JFG_B24_SQUAD_STATUS_CHECK_BOUNDS   5U
#define JFG_B24_SQUAD_STATUS_OUT_OF_BOUNDS  6U
#define JFG_B24_SQUAD_STATUS_LOCKED         7U
#define JFG_B24_SQUAD_STATUS_STANDBY        8U
#define JFG_B24_SQUAD_STATUS_RESPAWN_WAIT   9U

/* Squadron flags, timers, and arc-height constants. */
#define JFG_B24_SQUAD_FLAG_RETREAT_LOW_HP   0x0010U
#define JFG_B24_SQUAD_FLAG_CALL_STEP99      0x0040U
#define JFG_B24_SQUAD_FLAG_ARC_MOTION       0x1000U
#define JFG_B24_SQUAD_FLAG_NO_TARGET_FACE   0x4000U

#define JFG_B24_SQUAD_ACTIVE_RESET_TIMER    0x19U
#define JFG_B24_SQUAD_RESPAWN_TICKS         10
#define JFG_B24_SQUAD_BEHAVIOUR_MAX         28U
#define JFG_B24_BOUNDARY_COORD_SCALE        16
#define JFG_B24_ARC_MIN_DIST                1.0f
#define JFG_B24_ARC_HALF_TURN_SCALE         32768.0f
#define JFG_B24_ARC_THREE_HALF_TURN_SCALE   98304.0f
#define JFG_B24_ARC_HALF_WEIGHT             0.5
#define JFG_B24_ARC_HEIGHT_SCALE            16.0
#define JFG_B24_PERCENT_SCALE               100.0f
#define JFG_B24_PERCENT_BASE                100

/* Squaddie flags, event masks, and tribal attachment constants. */
#define JFG_B24_SQUADDIE_FLAG05_ACTIVE      0x01U
#define JFG_B24_SQUADDIE_FLAG_SNAP_LERP     0x0800U
#define JFG_B24_EVENT_SENSE_MASK_ABORT      2
#define JFG_B24_ATTACH_TYPE_PLAYER          1
#define JFG_B24_MISSION_TYPE_ONE            1U
#define JFG_B24_MISSION_TYPE_THREE          3U

/* 52-byte AI patrol node entry in PatrolNodes[]. */
typedef struct JfgB24PatrolNode {
    Vec3f pos;                      /* 0x00..0x0B */
    u8 reserved_0C[0x28];           /* 0x0C..0x33 */
} JfgB24PatrolNode;

STATIC_ASSERT(sizeof(JfgB24PatrolNode) == 0x34, "JfgB24PatrolNode must be 52 bytes");

/* Rareware object instance layout slice used by squadron/squaddie control. */
typedef struct JfgB24SquadObj {
    s16 rot_x;                      /* 0x00 */
    u8 reserved_02[0x0A];           /* 0x02..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 reserved_28[0x20];           /* 0x28..0x47 */
    s16 type_48;                    /* 0x48 */
    u8 reserved_4A[0x1E];           /* 0x4A..0x67 */
    OpaquePtr state_68;             /* 0x68 */
} JfgB24SquadObj;

STATIC_ASSERT(offsetof(JfgB24SquadObj, rot_x) == 0x00, "JfgB24SquadObj.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadObj, pos) == 0x0C, "JfgB24SquadObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadObj, vel) == 0x1C, "JfgB24SquadObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadObj, type_48) == 0x48, "JfgB24SquadObj.type_48 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24SquadObj, state_68) == 0x68, "JfgB24SquadObj.state_68 mismatch");
#endif

/* Leading 4-byte flags/health header of a squaddie state struct. */
typedef union JfgB24SquaddieHeader {
    u32 flags_word_00;              /* 0x00..0x03 */
    struct {
        u16 flags_00;               /* 0x00..0x01 */
        s16 health_02;              /* 0x02..0x03 */
    } half;
} JfgB24SquaddieHeader;

STATIC_ASSERT(sizeof(JfgB24SquaddieHeader) == 4, "JfgB24SquaddieHeader must be 4 bytes");

/* Per-squaddie runtime state (gMod003_squadstidyeventlist_bss_17 / member->state_68). */
typedef struct JfgB24SquaddieState {
    JfgB24SquaddieHeader header;    /* 0x00..0x03 */
    u8 reserved_04;                 /* 0x04 */
    u8 flags_05;                    /* 0x05 */
    u8 reserved_06[0x22];           /* 0x06..0x27 */
    JfgB24SquadObj *next_member_28; /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_2C[0x38];           /* 0x2C..0x63 */
#else
    u8 reserved_30[0x34];           /* 0x30..0x63 */
#endif
    JfgB24SquadObj *attached_obj_64;/* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_68[0x3E];           /* 0x68..0xA5 */
#else
    u8 reserved_6C[0x3A];           /* 0x6C..0xA5 */
#endif
    s16 health_A6;                  /* 0xA6 */
} JfgB24SquaddieState;

STATIC_ASSERT(offsetof(JfgB24SquaddieState, flags_05) == 0x05, "JfgB24SquaddieState.flags_05 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquaddieState, next_member_28) == 0x28, "JfgB24SquaddieState.next_member_28 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24SquaddieState, attached_obj_64) == 0x64, "JfgB24SquaddieState.attached_obj_64 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquaddieState, health_A6) == 0xA6, "JfgB24SquaddieState.health_A6 mismatch");
#endif

/* Squadron controller state (gMod003_squadstidyeventlist_bss_19 / squadron->state_68). */
typedef struct JfgB24SquadronState {
    u8 squad_count_00;              /* 0x00 */
    u8 member_count_01;             /* 0x01 */
    u8 reserved_02[0x0B];           /* 0x02..0x0C */
    u8 retreat_pct_0D;              /* 0x0D */
    u8 reserved_0E[0x07];           /* 0x0E..0x14 */
    s8 anchor_x_15;                 /* 0x15 */
    s8 anchor_y_16;                 /* 0x16 */
    s8 anchor_z_17;                 /* 0x17 */
    u8 radius_xz_18;                /* 0x18 */
    u8 radius_y_19;                 /* 0x19 */
    u16 flags_1A;                   /* 0x1A..0x1B */
    u8 reserved_1C[0x02];           /* 0x1C..0x1D */
    u8 spawn_delay_1E;              /* 0x1E */
    u8 reserved_1F[0x09];           /* 0x1F..0x27 */
    u16 flags_28;                   /* 0x28..0x29 */
    s16 tribal_health_threshold_2A; /* 0x2A..0x2B */
    u16 baddy_type_2C;              /* 0x2C..0x2D */
    s16 timer_2E;                   /* 0x2E..0x2F */
    u8 status_30;                   /* 0x30 */
    u8 reserved_31[0x02];           /* 0x31..0x32 */
    u8 active_33;                   /* 0x33 */
    u8 flags_34;                    /* 0x34 */
    u8 reserved_35[0x07];           /* 0x35..0x3B */
    s16 patrol_node_pair_3C;        /* 0x3C..0x3D */
    s16 timer_3E;                   /* 0x3E..0x3F */
    Vec3s anchor_pos_40;            /* 0x40..0x45 */
    u8 reserved_46[0x02];           /* 0x46..0x47 */
    Vec3f offset_pos_48;            /* 0x48..0x53 */
    s16 *lock_rot_54;               /* 0x54 */
    JfgB24SquadObj *leader_obj_58;  /* 0x58 */
    u8 reserved_5C[0x07];           /* 0x5C..0x62 */
    u8 spawned_count_63;            /* 0x63 */
    u8 reserved_64[0x02];           /* 0x64..0x65 */
    Vec3s start_pos_66;             /* 0x66..0x6B */
    f32 lerp_t_6C;                  /* 0x6C..0x6F */
    f32 lerp_step_70;               /* 0x70..0x73 */
    u8 reserved_74[0x06];           /* 0x74..0x79 */
    s8 food_id_7A;                  /* 0x7A */
    u8 reserved_7B[0x16];           /* 0x7B..0x90 */
    u8 mission_type_91;             /* 0x91 */
} JfgB24SquadronState;

STATIC_ASSERT(offsetof(JfgB24SquadronState, retreat_pct_0D) == 0x0D, "JfgB24SquadronState.retreat_pct_0D mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, anchor_x_15) == 0x15, "JfgB24SquadronState.anchor_x_15 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, flags_1A) == 0x1A, "JfgB24SquadronState.flags_1A mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, spawn_delay_1E) == 0x1E, "JfgB24SquadronState.spawn_delay_1E mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, flags_28) == 0x28, "JfgB24SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, baddy_type_2C) == 0x2C, "JfgB24SquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, status_30) == 0x30, "JfgB24SquadronState.status_30 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, active_33) == 0x33, "JfgB24SquadronState.active_33 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, flags_34) == 0x34, "JfgB24SquadronState.flags_34 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, patrol_node_pair_3C) == 0x3C, "JfgB24SquadronState.patrol_node_pair_3C mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, anchor_pos_40) == 0x40, "JfgB24SquadronState.anchor_pos_40 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, offset_pos_48) == 0x48, "JfgB24SquadronState.offset_pos_48 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24SquadronState, lock_rot_54) == 0x54, "JfgB24SquadronState.lock_rot_54 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, leader_obj_58) == 0x58, "JfgB24SquadronState.leader_obj_58 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, spawned_count_63) == 0x63, "JfgB24SquadronState.spawned_count_63 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, start_pos_66) == 0x66, "JfgB24SquadronState.start_pos_66 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, lerp_t_6C) == 0x6C, "JfgB24SquadronState.lerp_t_6C mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, lerp_step_70) == 0x70, "JfgB24SquadronState.lerp_step_70 mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, food_id_7A) == 0x7A, "JfgB24SquadronState.food_id_7A mismatch");
STATIC_ASSERT(offsetof(JfgB24SquadronState, mission_type_91) == 0x91, "JfgB24SquadronState.mission_type_91 mismatch");
#endif

/* Squadron control data slice at gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgB24SquadCtrlData {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    s16 height_offset_24;           /* 0x24..0x25 */
} JfgB24SquadCtrlData;

STATIC_ASSERT(offsetof(JfgB24SquadCtrlData, height_offset_24) == 0x24, "JfgB24SquadCtrlData.height_offset_24 mismatch");

/* Behaviour callback dispatch table inside gMod003_squadstidyeventlist_data_12. */
typedef void (*JfgB24BehaviourFn)(void);

typedef struct JfgB24Data12Block {
    u8 reserved_000[0x280];                 /* 0x000..0x27F */
    JfgB24BehaviourFn behaviour_handlers[35];  /* 0x280..0x30B */
} JfgB24Data12Block;

STATIC_ASSERT(offsetof(JfgB24Data12Block, behaviour_handlers) == 0x280, "JfgB24Data12Block.behaviour_handlers mismatch");

/* Zero-cast ABI accessors. */
static inline void jfgB24SetFrameTimeScale(f32 frame_scale) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
    memcpy(&gMod003_squadstidyeventlist_bss_15, &frame_scale, sizeof(frame_scale));
}

static inline void jfgB24SetCurrentMemberObj(JfgB24SquadObj *member) {
    gMod003_squadstidyeventlist_bss_16 = member;
}

static inline JfgB24SquaddieState *jfgB24CurrentSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline void jfgB24SetCurrentSquaddieState(JfgB24SquaddieState *state) {
    gMod003_squadstidyeventlist_bss_17 = state;
}

static inline JfgB24SquadObj *jfgB24LeaderObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgB24SquadronState *jfgB24SquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgB24SquadCtrlData *jfgB24SquadCtrlData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline JfgB24SquadObj *jfgB24TargetObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

static inline JfgB24PatrolNode *jfgB24PatrolNodes(void) {
    return PatrolNodes;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_3 / _bss_4 as s32 instead of u8. */
static inline BytePtr jfgB24FormationShapePtr(void) {
    void *raw = &gMod003_squadstidyeventlist_bss_3;
    return raw;
}

static inline BytePtr jfgB24FormationSpacingPtr(void) {
    void *raw = &gMod003_squadstidyeventlist_bss_4;
    return raw;
}

static inline BytePtr jfgB24SquadsBehaviourBytePtr(void) {
    void *raw = &squadsBehaviour;
    return raw;
}

static inline const JfgB24Data12Block *jfgB24Data12(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B24_H */
