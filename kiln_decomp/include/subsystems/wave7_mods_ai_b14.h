#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B14_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B14_H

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
 * src/game/modules/ai/mod_ai_3.c and
 * src/game/modules/ai/mod_ai_3_ops.c (batch wave7_mods_ai_b14).
 */

/* Patrol node flags and lock parameters. */
#define JFG_B14_PATROL_FLAG_SNIPER          0x02U
#define JFG_B14_PATROL_LOCK_TYPE_SHIFT      6
#define JFG_B14_NODE_CMD_LOCK_MISSION       4U

/* Squaddie member state flags and mission constants. */
#define JFG_B14_SQUAD_FLAG1_SNIPER_FALLBACK 0x20U
#define JFG_B14_SQUAD_FLAG2_ON_ANIM_OBJ     0x02U
#define JFG_B14_SQUAD_FLAG2_BUSY            0x10U /* bit 0x1000 in big-endian u32 at +0x00 */
#define JFG_B14_SQUAD_FLAG3_SKIP_ANIM_SYNC  0x10U /* bit 0x0010 in big-endian u32 at +0x00 */

#define JFG_B14_SQUADRON_FLAG28_CLEAR_1000  0xEFFFU
#define JFG_B14_SQUADRON_STATE_IDLE         0
#define JFG_B14_SQUADRON_STATE_READY        9
#define JFG_B14_SQUADRON_STATE_APPROACH     0x1E
#define JFG_B14_SQUADRON_STATE_ADVANCE      0x1F
#define JFG_B14_SQUADRON_APPROACH_TICKS     0x0A

#define JFG_B14_MISSION_OWNER_FORCE_CLEAR   1
#define JFG_B14_MISSION_OWNER_ANIM_OBJ      2
#define JFG_B14_MISSION_HOLD_ON_ANIM        2
#define JFG_B14_MISSION_ALT_BUSY            0x0AU
#define JFG_B14_MISSION_HIGH_MASK           0x18000
#define JFG_B14_CTRL_HIGH_LIMIT             5
#define JFG_B14_FLOPSY_DOG_BADDY_IDX        0x31

#define JFG_B14_ANIM_OBJ_SLOT_OFFSET        100
#define JFG_B14_SNIPER_RETREAT_DIST         700.0f

#define JFG_B14_LINE_NONE                   0
#define JFG_B14_LINE_INTERSECT              1
#define JFG_B14_LINE_PARALLEL               2

/* 52-byte AI patrol node entry in PatrolNodes[]. */
typedef struct JfgB14PatrolNode {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 reserved_0C[4];          /* 0x0C..0x0F */
    s32 lock_obj_word_10;       /* 0x10..0x13: cached 32-bit object pointer/word */
    u16 path_cost_14;           /* 0x14..0x15 */
    u8 node_id_16;              /* 0x16 */
    u8 flags_17;                /* 0x17: bit 1 = sniper, bits 7..6 = lock type */
    u8 group_tags_18[4];        /* 0x18..0x1B: cmd type + mission/radius params */
    u8 extra_tag_1C;            /* 0x1C: timer / mission extra arg */
    u8 reserved_1D[0x15];       /* 0x1D..0x31 */
    u8 lock_squad_id_32;        /* 0x32 */
    u8 lock_member_id_33;       /* 0x33 */
} JfgB14PatrolNode;

STATIC_ASSERT(sizeof(JfgB14PatrolNode) == 0x34, "JfgB14PatrolNode must be 52 bytes");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, lock_obj_word_10) == 0x10, "JfgB14PatrolNode.lock_obj_word_10 mismatch");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, node_id_16) == 0x16, "JfgB14PatrolNode.node_id_16 mismatch");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, flags_17) == 0x17, "JfgB14PatrolNode.flags_17 mismatch");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, group_tags_18) == 0x18, "JfgB14PatrolNode.group_tags_18 mismatch");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, extra_tag_1C) == 0x1C, "JfgB14PatrolNode.extra_tag_1C mismatch");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, lock_squad_id_32) == 0x32, "JfgB14PatrolNode.lock_squad_id_32 mismatch");
STATIC_ASSERT(offsetof(JfgB14PatrolNode, lock_member_id_33) == 0x33, "JfgB14PatrolNode.lock_member_id_33 mismatch");

/* Rareware object instance layout slice used by squaddie/squadron helpers. */
typedef struct JfgB14SquadObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06..0x07 */
    f32 scale;                  /* 0x08..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[4];          /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x40];       /* 0x28..0x67 */
    OpaquePtr state_68;         /* 0x68: JfgB14SquaddieState* or JfgB14SquadronState* */
} JfgB14SquadObj;

STATIC_ASSERT(offsetof(JfgB14SquadObj, rot) == 0x00, "JfgB14SquadObj.rot mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadObj, pos) == 0x0C, "JfgB14SquadObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadObj, vel) == 0x1C, "JfgB14SquadObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14SquadObj, state_68) == 0x68, "JfgB14SquadObj.state_68 mismatch");
#endif

/* Per-squaddie runtime state (gMod003_squadstidyeventlist_bss_17 / member->state_68). */
typedef struct JfgB14SquaddieState {
    u8 flags_00;                /* 0x00 */
    u8 flags_01;                /* 0x01 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    u8 reserved_04[7];          /* 0x04..0x0A */
    u8 mission_owner_0B;        /* 0x0B */
    u8 reserved_0C[9];          /* 0x0C..0x14 */
    u8 formation_slot_15;       /* 0x15 */
    u8 reserved_16[3];          /* 0x16..0x18 */
    u8 anim_id_19;              /* 0x19 */
    u8 mission_id_1A;           /* 0x1A */
    u8 substate_1B;             /* 0x1B */
    s16 yaw_1C;                 /* 0x1C..0x1D */
    s16 pitch_1E;               /* 0x1E..0x1F */
    f32 speed_20;               /* 0x20..0x23 */
    JfgB14SquadObj *leader_obj_24;   /* 0x24 */
    JfgB14SquadObj *next_squaddie_28; /* 0x28 */
    u8 reserved_2C[0x0C];       /* 0x2C..0x37 */
    Vec3f anim_offset_38;       /* 0x38..0x43 */
    u8 reserved_44[6];          /* 0x44..0x49 */
    s8 dest_extra_tag_4A;                /* 0x4A */
    u8 anim_slot_4B;            /* 0x4B */
    u8 reserved_4C[4];          /* 0x4C..0x4F */
    u8 param_50;                /* 0x50 */
    u8 param_51;                /* 0x51 */
    u8 param_52;                /* 0x52 */
} JfgB14SquaddieState;

STATIC_ASSERT(offsetof(JfgB14SquaddieState, mission_owner_0B) == 0x0B, "JfgB14SquaddieState.mission_owner_0B mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, formation_slot_15) == 0x15, "JfgB14SquaddieState.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, anim_id_19) == 0x19, "JfgB14SquaddieState.anim_id_19 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, mission_id_1A) == 0x1A, "JfgB14SquaddieState.mission_id_1A mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, substate_1B) == 0x1B, "JfgB14SquaddieState.substate_1B mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, yaw_1C) == 0x1C, "JfgB14SquaddieState.yaw_1C mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, pitch_1E) == 0x1E, "JfgB14SquaddieState.pitch_1E mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, speed_20) == 0x20, "JfgB14SquaddieState.speed_20 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14SquaddieState, leader_obj_24) == 0x24, "JfgB14SquaddieState.leader_obj_24 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, next_squaddie_28) == 0x28, "JfgB14SquaddieState.next_squaddie_28 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, anim_offset_38) == 0x38, "JfgB14SquaddieState.anim_offset_38 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, dest_extra_tag_4A) == 0x4A, "JfgB14SquaddieState.dest_extra_tag_4A mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, anim_slot_4B) == 0x4B, "JfgB14SquaddieState.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgB14SquaddieState, param_50) == 0x50, "JfgB14SquaddieState.param_50 mismatch");
#endif

/* Squadron controller state (gMod003_squadstidyeventlist_bss_19 / leader->state_68). */
typedef struct JfgB14SquadronState {
    u8 squad_count;             /* 0x00 */
    u8 reserved_01[0x27];       /* 0x01..0x27 */
    u16 flags_28;               /* 0x28..0x29 */
    s16 reserved_2A;            /* 0x2A..0x2B */
    u16 baddy_type_2C;          /* 0x2C..0x2D */
    s16 timer_2E;               /* 0x2E..0x2F */
    u8 region_30;               /* 0x30 */
    u8 reserved_31[2];          /* 0x31..0x32 */
    s8 active_flag_33;          /* 0x33 */
    u8 reserved_34[8];          /* 0x34..0x3B */
    s16 patrol_node_pair_3C;    /* 0x3C..0x3D */
    s16 timer_3E;               /* 0x3E..0x3F */
    u8 reserved_40[0x14];       /* 0x40..0x53 */
    s32 lock_obj_word_54;       /* 0x54..0x57 */
    JfgB14SquadObj *leader_obj_58; /* 0x58 */
    u8 reserved_5C[0x10];       /* 0x5C..0x6B */
    f32 aggro_scale_6C;         /* 0x6C */
    u8 reserved_70[4];          /* 0x70..0x73 */
    s8 last_sniper_node_74;     /* 0x74 */
} JfgB14SquadronState;

STATIC_ASSERT(offsetof(JfgB14SquadronState, flags_28) == 0x28, "JfgB14SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, baddy_type_2C) == 0x2C, "JfgB14SquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, timer_2E) == 0x2E, "JfgB14SquadronState.timer_2E mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, region_30) == 0x30, "JfgB14SquadronState.region_30 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, active_flag_33) == 0x33, "JfgB14SquadronState.active_flag_33 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, patrol_node_pair_3C) == 0x3C, "JfgB14SquadronState.patrol_node_pair_3C mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, timer_3E) == 0x3E, "JfgB14SquadronState.timer_3E mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, lock_obj_word_54) == 0x54, "JfgB14SquadronState.lock_obj_word_54 mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, leader_obj_58) == 0x58, "JfgB14SquadronState.leader_obj_58 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14SquadronState, aggro_scale_6C) == 0x6C, "JfgB14SquadronState.aggro_scale_6C mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadronState, last_sniper_node_74) == 0x74, "JfgB14SquadronState.last_sniper_node_74 mismatch");
#endif

/* Squadron control/priority flags at gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgB14SquadCtrlFlags {
    u8 reserved_00[0x2B];       /* 0x00..0x2A */
    u8 ctrl_level_2B;                /* 0x2B */
} JfgB14SquadCtrlFlags;

STATIC_ASSERT(offsetof(JfgB14SquadCtrlFlags, ctrl_level_2B) == 0x2B, "JfgB14SquadCtrlFlags.ctrl_level_2B mismatch");

/* Mission override / animation bitmask tables inside gMod003_squadstidyeventlist_data_12. */
typedef struct JfgB14SquadData12Block {
    u8 reserved_000[0x30C];         /* 0x000..0x30B */
    s32 mission_override_masks[26]; /* 0x30C..0x373 */
    u16 mission_anim_masks[14];     /* 0x374..0x38F */
} JfgB14SquadData12Block;

STATIC_ASSERT(offsetof(JfgB14SquadData12Block, mission_override_masks) == 0x30C,
              "JfgB14SquadData12Block.mission_override_masks mismatch");
STATIC_ASSERT(offsetof(JfgB14SquadData12Block, mission_anim_masks) == 0x374,
              "JfgB14SquadData12Block.mission_anim_masks mismatch");

/* Baddy animation group table entry at gMod003_squadstidyeventlist_data_3. */
typedef struct JfgB14AnimGroup {
    u16 start_idx;              /* 0x00 */
    u16 count;                  /* 0x02 */
} JfgB14AnimGroup;

STATIC_ASSERT(sizeof(JfgB14AnimGroup) == 4, "JfgB14AnimGroup must be 4 bytes");

/* Animation rule table entry at gMod003_squadstidyeventlist_data_2. */
typedef struct JfgB14AnimRule {
    u32 pad_00;                /* 0x00 */
    u32 flags_04;               /* 0x04 */
} JfgB14AnimRule;

STATIC_ASSERT(sizeof(JfgB14AnimRule) == 8, "JfgB14AnimRule must be 8 bytes");

/* Zero-cast ABI accessors. */
static inline JfgB14PatrolNode *jfgB14PatrolNodes(void) {
    return PatrolNodes;
}

static inline JfgB14SquadObj *jfgB14CurrentSquaddieObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgB14SquaddieState *jfgB14CurrentSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgB14SquadObj *jfgB14CurrentLeaderObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgB14SquadronState *jfgB14CurrentSquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgB14SquadObj *jfgB14ClosestPlayerObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

static inline JfgB14SquadCtrlFlags *jfgB14SquadCtrlFlags(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgB14GetBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;
    return *slot;
}

static inline const JfgB14SquadData12Block *jfgB14SquadData12(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    return raw;
}

static inline const JfgB14AnimGroup *jfgB14AnimGroups(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_3;
    return raw;
}

static inline const JfgB14AnimRule *jfgB14AnimRules(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_2;
    return raw;
}

static inline JfgB14SquaddieState *jfgB14SquaddieStateOf(const JfgB14SquadObj *obj) {
    return obj->state_68;
}

static inline JfgB14SquadronState *jfgB14SquadronStateOf(const JfgB14SquadObj *obj) {
    return obj->state_68;
}

static inline s32 jfgB14AnimRuleToWord(const JfgB14AnimRule *rule) {
    return (s32)(intptr_t)rule;
}

static inline JfgB14SquadObj *jfgB14WordToSquadObj(s32 word) {
    return (JfgB14SquadObj *)(intptr_t)word;
}

static inline s32 jfgB14SquadObjToWord(JfgB14SquadObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline s16 jfgB14GetClosestPatrolNode(f32 x, f32 y, f32 z, s32 region_group) {
    /* TODO: game_api.h types GetClosestPatrolNode arg 3 as u8 instead of f32. */
    u32 z_bits = 0U;
    memcpy(&z_bits, &z, sizeof(z_bits));
    return GetClosestPatrolNode(x, y, (u8)z_bits, region_group);
}

static inline JfgB14SquadObj *jfgB14GetLockObjectForNode(const JfgB14PatrolNode *node) {
    /* TODO: game_api.h omits GetLockObject's leading (f32 x, f32 y) args and types z as s32. */
    s32 z_bits = 0;
    s32 lock_type = (s32)(node->flags_17 >> JFG_B14_PATROL_LOCK_TYPE_SHIFT);
    memcpy(&z_bits, &node->pos.z, sizeof(z_bits));
    return (JfgB14SquadObj *)(intptr_t)GetLockObject(
        z_bits,
        lock_type,
        node->lock_squad_id_32,
        node->lock_member_id_33
    );
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B14_H */
