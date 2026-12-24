#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B19_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B19_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_5_ops.c (batch wave7_mods_ai_b19).
 */

/* Formation behaviour modes (out_behaviour from GetFormationInfo). */
#define JFG_BEHAVIOUR_FOLLOW_TARGET_A   6
#define JFG_BEHAVIOUR_FOLLOW_TARGET_B   7
#define JFG_BEHAVIOUR_MIRROR_TARGET     8
#define JFG_BEHAVIOUR_HOLD_POS_9        9
#define JFG_BEHAVIOUR_HOLD_POS_10       10
#define JFG_BEHAVIOUR_HOLD_POS_11       11
#define JFG_BEHAVIOUR_SPIDER_PATROL     13
#define JFG_BEHAVIOUR_HOLD_POS_14       14
#define JFG_BEHAVIOUR_HOLD_POS_15       15
#define JFG_BEHAVIOUR_CUSTOM_MOVER      16
#define JFG_BEHAVIOUR_SMART_MOVER       17
#define JFG_BEHAVIOUR_FLOATER_MOVER     18
#define JFG_BEHAVIOUR_HOLD_POS_33       33

/* Custom mover squadron object type IDs (JfgSquadronState.squad_type). */
#define JFG_SQUAD_TYPE_ANT_SHIP         0x6DU
#define JFG_SQUAD_TYPE_SPIDER           0xE1U
#define JFG_SQUAD_TYPE_DRAGONFLY        0xF2U
#define JFG_SQUAD_TYPE_FLOPSY_DOG       0x112U
#define JFG_SQUAD_TYPE_GALAXIAN_BATS    0x2CEU

/* Formation layout shapes (out_formation from GetFormationInfo). */
#define JFG_FORMATION_COLUMN            1
#define JFG_FORMATION_GRID              2
#define JFG_FORMATION_LINE              3
#define JFG_FORMATION_WEDGE             4
#define JFG_FORMATION_RING              5
#define JFG_FORMATION_CIRCLE_A          6
#define JFG_FORMATION_CIRCLE_B          7
#define JFG_FORMATION_STACK_GRID        8
#define JFG_FORMATION_VERTICAL          9
#define JFG_FORMATION_RING_OFFSET       10

/* Squad member state flags and thresholds. */
#define JFG_SQUAD_FLAG0_INACTIVE        0x10U
#define JFG_SQUAD_FLAG1_BIT04           0x04U
#define JFG_SQUAD_FLAG1_LOCKED          0x80U
#define JFG_SQUAD_FLAG3_AT_FORMATION    0x80U
#define JFG_SQUAD_ANIM_HOLD_THRESHOLD   9
#define JFG_CIRCLE_MIN_RADIUS           80.0f

/* Target lock modes and throw elevation constants. */
#define JFG_LOCK_MODE_CLOSEST_CLASS     1
#define JFG_LOCK_MODE_SQUADDIE          2
#define JFG_LOCK_TARGET_CLASS           8
#define JFG_THROW_HEIGHT_OFFSET         50.0f
#define JFG_THROW_DEFAULT_ELEVATION     ((s16)0x2000)

typedef struct JfgSquadMemberObj JfgSquadMemberObj;

/* Individual squad member AI state at member_obj->state_68. */
typedef struct Wave7ModsAiJfgSquadMemberStateV2 {
    u8 flags_00;                /* 0x00 */
    u8 flags_01;                /* 0x01 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    u8 reserved_04[0x11];       /* 0x04..0x14 */
    u8 formation_slot;          /* 0x15 */
    u8 reserved_16;             /* 0x16 */
    s8 member_flag_17;                /* 0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    JfgSquadMemberObj *next_member; /* 0x28 */
    u8 reserved_2C[0x0C];       /* 0x2C..0x37 */
    Vec3f target_pos;           /* 0x38..0x43 */
    u8 reserved_44[0x07];       /* 0x44..0x4A */
    u8 anim_slot;               /* 0x4B */
} Wave7ModsAiJfgSquadMemberStateV2;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberStateV2, flags_03) == 0x03, "JfgSquadMemberState.flags_03 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberStateV2, formation_slot) == 0x15, "JfgSquadMemberState.formation_slot mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberStateV2, member_flag_17) == 0x17, "JfgSquadMemberState.member_flag_17 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberStateV2, next_member) == 0x28, "JfgSquadMemberState.next_member mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberStateV2, target_pos) == 0x38, "JfgSquadMemberState.target_pos mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadMemberStateV2, anim_slot) == 0x4B, "JfgSquadMemberState.anim_slot mismatch");
#endif

/* Individual squad member or target object instance. */
struct JfgSquadMemberObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x40];       /* 0x28..0x67 */
    Wave7ModsAiJfgSquadMemberStateV2 *state_68; /* 0x68 */
};

STATIC_ASSERT(offsetof(JfgSquadMemberObj, pos) == 0x0C, "JfgSquadMemberObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadMemberObj, vel) == 0x1C, "JfgSquadMemberObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadMemberObj, state_68) == 0x68, "JfgSquadMemberObj.state_68 mismatch");
#endif

/* Squadron controller state at squadron->state_68. */
typedef struct Wave7ModsAiJfgSquadronStateV3 {
    u8 squad_count;             /* 0x00 */
    u8 member_count;            /* 0x01 */
    u8 reserved_02[0x2A];       /* 0x02..0x2B */
    u16 squad_type;             /* 0x2C */
    u8 reserved_2E[0x1A];       /* 0x2E..0x47 */
    Vec3f offset_pos;           /* 0x48..0x53 */
    u8 reserved_54[0x04];       /* 0x54..0x57 */
    JfgSquadMemberObj *leader_obj; /* 0x58 */
} Wave7ModsAiJfgSquadronStateV3;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV3, squad_type) == 0x2C, "JfgSquadronState.squad_type mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV3, offset_pos) == 0x48, "JfgSquadronState.offset_pos mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronStateV3, leader_obj) == 0x58, "JfgSquadronState.leader_obj mismatch");

/* Squadron controller object passed to squadsGetFormationPosition / squadstidyeventlist_step_64. */
typedef struct JfgSquadronObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x66];       /* 0x02..0x67 */
    Wave7ModsAiJfgSquadronStateV3 *state_68; /* 0x68 */
} JfgSquadronObj;

STATIC_ASSERT(offsetof(JfgSquadronObj, rot_x) == 0x00, "JfgSquadronObj.rot_x mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadronObj, state_68) == 0x68, "JfgSquadronObj.state_68 mismatch");
#endif

static inline JfgSquadMemberObj *jfgActiveSquaddieObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgSquadMemberObj *jfgSquadTargetObj(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

/* TODO: game_api.h types GetLockObject return as s32 instead of OpaquePtr. */
static inline s32 jfgObjHandleToWord(OpaquePtr obj) {
    return (s32)(intptr_t)obj;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B19_H */
