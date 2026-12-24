#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B15_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B15_H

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
 * src/game/modules/ai/mod_ai_4.c (batch wave7_mods_ai_b15).
 */

/* Squaddie animation and event constants. */
#define JFG_SQUADDIE_FREE_RAM_MIN_DROP       0xC001
#define JFG_SQUADDIE_DROP_MAX_SLOT           7U
#define JFG_SQUADDIE_DROP_OBJ_TYPE           0x89
#define JFG_SQUADDIE_DROP_SIZE_FLAGS         0x14

#define JFG_SQUADDIE_ANIM_NONE_U8            0xFFU
#define JFG_SQUADDIE_ANIM_CANDIDATE_CAP      16

#define JFG_SQUADDIE_MISSION_FLAG_BIT1       0x0002U
#define JFG_SQUADDIE_MISSION_FLAG_ALT        0x8000U
#define JFG_SQUADDIE_MISSION_SUBSTATE_HOLD   3U
#define JFG_SQUADDIE_MISSION_SQUAD_SPECIAL   0xBD

#define JFG_SQUADDIE_CTRL_FLAG_NO_REENTER    0x20U
#define JFG_SQUADDIE_FLAG6_DROPPED           0x08U
#define JFG_SQUADDIE_FLAG7_ALT_A             0x20U
#define JFG_SQUADDIE_FLAG7_ALT_B             0x40U
#define JFG_SQUADDIE_HITBOX_FLAG_BIT29       0x20000000U

#define JFG_SQUADDIE_STATE_ALT_BASE          5
#define JFG_SQUADDIE_STATE_ALT_SWAP          6
#define JFG_SQUADDIE_STATE_ALT_C             0x0C
#define JFG_SQUADDIE_STATE_ALT_34            0x34
#define JFG_SQUADDIE_STATE_RANGE_LO          0x16
#define JFG_SQUADDIE_STATE_RANGE_HI          0x20
#define JFG_SQUADDIE_STATE_LOCK_A            0x21U
#define JFG_SQUADDIE_STATE_LOCK_B            0x25U
#define JFG_SQUADDIE_STATE_CHAIN             0x35U
#define JFG_SQUADDIE_STATE_HOLD              0x3B
#define JFG_SQUADDIE_STATE_REQ_NO_HIT29      0x3CU
#define JFG_SQUADDIE_STATE_REQ_HIT29         0x3DU

#define JFG_SQUADDIE_ANIM_SLOT_LOCK_CHAIN    9U
#define JFG_SQUADDIE_LOOP_INFINITE           0x0F

/* Animation group table entry at gMod003_squadstidyeventlist_data_3. */
typedef struct Wave7ModsAiJfgSquaddieAnimGroup {
    u16 start_idx;                  /* 0x00 */
    u16 count;                      /* 0x02 */
} Wave7ModsAiJfgSquaddieAnimGroup;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgSquaddieAnimGroup) == 4, "JfgSquaddieAnimGroup must be 4 bytes");

/* Animation rule table entry at gMod003_squadstidyeventlist_data_2. */
typedef struct Wave7ModsAiJfgSquaddieAnimRule {
    s16 duration_00;                /* 0x00 */
    u8 primary_state_02;            /* 0x02 */
    u8 secondary_state_03;          /* 0x03 */
    u32 flags_04;                   /* 0x04 */
} Wave7ModsAiJfgSquaddieAnimRule;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgSquaddieAnimRule) == 8, "JfgSquaddieAnimRule must be 8 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieAnimRule, primary_state_02) == 0x02, "JfgSquaddieAnimRule.primary_state_02 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieAnimRule, secondary_state_03) == 0x03, "JfgSquaddieAnimRule.secondary_state_03 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieAnimRule, flags_04) == 0x04, "JfgSquaddieAnimRule.flags_04 mismatch");

/* Squaddie hitbox slice at actor->hitbox_4C. */
typedef struct JfgSquaddieAnimHitbox {
    u8 reserved_00[0x08];           /* 0x00..0x07 */
    u32 flags_08;                   /* 0x08 */
    u8 reserved_0C[0x25];           /* 0x0C..0x30 */
    u8 variant_31;                  /* 0x31 */
} JfgSquaddieAnimHitbox;

STATIC_ASSERT(offsetof(JfgSquaddieAnimHitbox, flags_08) == 0x08, "JfgSquaddieAnimHitbox.flags_08 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimHitbox, variant_31) == 0x31, "JfgSquaddieAnimHitbox.variant_31 mismatch");

/* Squaddie runtime/state block at actor->state_68 and gMod003_squadstidyeventlist_bss_17. */
typedef struct JfgSquaddieAnimState {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    u8 flags_04;                    /* 0x04 */
    u8 flags_05;                    /* 0x05 */
    u8 flags_06;                    /* 0x06 (0x08 = bit 11 of big-endian word at +0x04) */
    u8 flags_07;                    /* 0x07 (0x20/0x40 = bits 5/6 of big-endian word at +0x04) */
    u8 reserved_08[0x02];           /* 0x08..0x09 */
    u8 mode_0A;                     /* 0x0A */
    u8 reserved_0B[0x0E];           /* 0x0B..0x18 */
    u8 anim_idx_19;                 /* 0x19 */
    u8 reserved_1A[0x31];           /* 0x1A..0x4A */
    u8 anim_slot_4B;                /* 0x4B */
    u8 reserved_4C[0x09];           /* 0x4C..0x54 */
    u8 bleed_timer_55;              /* 0x55 */
    s8 loop_counter_56;             /* 0x56 */
    u8 reserved_57[0x03];           /* 0x57..0x59 */
    u16 drop_mask_5A;               /* 0x5A */
    u8 reserved_5C[0x04];           /* 0x5C..0x5F */
    f32 anim_frame_60;              /* 0x60 */
    u8 reserved_64[0x42];           /* 0x64..0xA5 */
    s16 health_A6;                  /* 0xA6 */
    OpaquePtr aux_obj_A8;           /* 0xA8 */
    OpaquePtr aux_obj_AC;           /* 0xAC */
} JfgSquaddieAnimState;

STATIC_ASSERT(offsetof(JfgSquaddieAnimState, flags_04) == 0x04, "JfgSquaddieAnimState.flags_04 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, flags_06) == 0x06, "JfgSquaddieAnimState.flags_06 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, flags_07) == 0x07, "JfgSquaddieAnimState.flags_07 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, mode_0A) == 0x0A, "JfgSquaddieAnimState.mode_0A mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, anim_idx_19) == 0x19, "JfgSquaddieAnimState.anim_idx_19 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, anim_slot_4B) == 0x4B, "JfgSquaddieAnimState.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, bleed_timer_55) == 0x55, "JfgSquaddieAnimState.bleed_timer_55 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, loop_counter_56) == 0x56, "JfgSquaddieAnimState.loop_counter_56 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, drop_mask_5A) == 0x5A, "JfgSquaddieAnimState.drop_mask_5A mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, anim_frame_60) == 0x60, "JfgSquaddieAnimState.anim_frame_60 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, health_A6) == 0xA6, "JfgSquaddieAnimState.health_A6 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, aux_obj_A8) == 0xA8, "JfgSquaddieAnimState.aux_obj_A8 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimState, aux_obj_AC) == 0xAC, "JfgSquaddieAnimState.aux_obj_AC mismatch");
#endif

/* Squaddie actor object at gMod003_squadstidyeventlist_bss_16. */
typedef struct JfgSquaddieAnimActor {
    u8 reserved_00[0x28];           /* 0x00..0x27 */
    f32 anim_frame_28;              /* 0x28 */
    u8 reserved_2C[0x20];           /* 0x2C..0x4B */
    JfgSquaddieAnimHitbox *hitbox_4C; /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    JfgSquaddieAnimState *state_68; /* 0x68 */
    u8 reserved_6C[0x18];           /* 0x6C..0x83 */
    s32 action_state_84;            /* 0x84 */
} JfgSquaddieAnimActor;

STATIC_ASSERT(offsetof(JfgSquaddieAnimActor, anim_frame_28) == 0x28, "JfgSquaddieAnimActor.anim_frame_28 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieAnimActor, hitbox_4C) == 0x4C, "JfgSquaddieAnimActor.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimActor, state_68) == 0x68, "JfgSquaddieAnimActor.state_68 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAnimActor, action_state_84) == 0x84, "JfgSquaddieAnimActor.action_state_84 mismatch");
#endif

/* Squad mission state slice at gMod003_squadstidyeventlist_bss_19. */
typedef struct JfgSquaddieMissionSlice {
    u8 reserved_00[0x28];           /* 0x00..0x27 */
    u16 flags_28;                   /* 0x28 */
    u8 reserved_2A[0x02];           /* 0x2A..0x2B */
    u16 squad_id_2C;                /* 0x2C */
    u8 reserved_2E[0x02];           /* 0x2E..0x2F */
    u8 substate_30;                 /* 0x30 */
    u8 reserved_31[0x03];           /* 0x31..0x33 */
    u8 flags_34;                    /* 0x34 */
} JfgSquaddieMissionSlice;

STATIC_ASSERT(offsetof(JfgSquaddieMissionSlice, flags_28) == 0x28, "JfgSquaddieMissionSlice.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieMissionSlice, squad_id_2C) == 0x2C, "JfgSquaddieMissionSlice.squad_id_2C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieMissionSlice, substate_30) == 0x30, "JfgSquaddieMissionSlice.substate_30 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieMissionSlice, flags_34) == 0x34, "JfgSquaddieMissionSlice.flags_34 mismatch");

/* Drop descriptor entry inside gMod003_squadstidyeventlist_bss_21 + 0x40. */
typedef struct JfgSquadDropEntry {
    u8 flag_bit_00;                 /* 0x00 */
    u8 reserved_01;                 /* 0x01 */
    u8 extra_02;                    /* 0x02 */
    u8 reserved_03;                 /* 0x03 */
    u8 extra_04;                    /* 0x04 */
    u8 extra_05;                    /* 0x05 */
    u8 reserved_06[0x02];           /* 0x06..0x07 */
} JfgSquadDropEntry;

STATIC_ASSERT(sizeof(JfgSquadDropEntry) == 8, "JfgSquadDropEntry must be 8 bytes");

/* Control block slice at gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgSquaddieCtrlSlice {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    u32 flags_24;                   /* 0x24 */
    u8 reserved_28[0x07];           /* 0x28..0x2E */
    u8 drop_slot_2F;                /* 0x2F */
    u8 reserved_30[0x10];           /* 0x30..0x3F */
    JfgSquadDropEntry drop_entries_40[8]; /* 0x40..0x7F */
} JfgSquaddieCtrlSlice;

STATIC_ASSERT(offsetof(JfgSquaddieCtrlSlice, flags_24) == 0x24, "JfgSquaddieCtrlSlice.flags_24 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlSlice, drop_slot_2F) == 0x2F, "JfgSquaddieCtrlSlice.drop_slot_2F mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieCtrlSlice, drop_entries_40) == 0x40, "JfgSquaddieCtrlSlice.drop_entries_40 mismatch");

/* Stack setup descriptor passed to objSetupObject in squadstidyeventlist_step_53. */
typedef struct JfgSquaddieDropSetup {
    s16 type_id;                    /* 0x00 */
    s8 size_flags_02;               /* 0x02 */
    s8 reserved_03;                 /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    u16 reserved_0A;                /* 0x0A */
    OpaquePtr owner_actor_0C;       /* 0x0C */
    u8 extra_10;                    /* 0x10 */
    u8 extra_11;                    /* 0x11 */
    u8 extra_12;                    /* 0x12 */
    u8 reserved_13;                 /* 0x13 */
} JfgSquaddieDropSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquaddieDropSetup, owner_actor_0C) == 0x0C, "JfgSquaddieDropSetup.owner_actor_0C mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieDropSetup, extra_10) == 0x10, "JfgSquaddieDropSetup.extra_10 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieDropSetup, extra_11) == 0x11, "JfgSquaddieDropSetup.extra_11 mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieDropSetup, extra_12) == 0x12, "JfgSquaddieDropSetup.extra_12 mismatch");
#endif

/* Spawned drop object velocity slice returned by objSetupObject. */
typedef struct JfgSpawnedDropObj {
    u8 reserved_00[0x1C];           /* 0x00..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
} JfgSpawnedDropObj;

STATIC_ASSERT(offsetof(JfgSpawnedDropObj, vel) == 0x1C, "JfgSpawnedDropObj.vel mismatch");

/* Zero-cast ABI helpers for mod_ai_4.c. */
static inline JfgSquaddieAnimActor *jfgAnimActiveActor(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgSquaddieAnimState *jfgAnimActiveRuntime(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgSquaddieMissionSlice *jfgAnimActiveMission(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgSquaddieCtrlSlice *jfgAnimCtrlSlice(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgAnimBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;

    return *slot;
}

static inline const Wave7ModsAiJfgSquaddieAnimGroup *jfgAnimGroupsTable(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_3;

    return raw;
}

static inline const Wave7ModsAiJfgSquaddieAnimRule *jfgAnimRulesTable(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_2;

    return raw;
}

static inline const Wave7ModsAiJfgSquaddieAnimRule *jfgGetAnimRuleForActor(OpaquePtr actor) {
    return (const Wave7ModsAiJfgSquaddieAnimRule *)(uintptr_t)(u32)GetAnimData(actor);
}

/* TODO: game_api.h types FreeRAM as s32 * instead of s32 byte count. */
static inline s32 jfgGetFreeRamBytes(void) {
    return (s32)(intptr_t)FreeRAM;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32 frame dt. */
static inline f32 jfgAnimFrameDt(void) {
    f32 dt = 0.0f;

    memcpy(&dt, &gMod003_squadstidyeventlist_bss_15, sizeof(dt));
    return dt;
}

static inline JfgSpawnedDropObj *jfgSpawnDropObject(JfgSquaddieDropSetup *setup) {
    void *setup_raw = setup;
    void *obj_raw = objSetupObject((s16 *)setup_raw, 1);

    return obj_raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B15_H */
