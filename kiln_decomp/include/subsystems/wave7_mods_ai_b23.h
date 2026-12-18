#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B23_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B23_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for:
 *   - src/game/modules/ai/mod_ai_squaddie_triggers.c
 *   - src/game/modules/ai/mod_ai_8.c
 *   - src/game/modules/ai/mod_ai_8_ext.c
 * (batch wave7_mods_ai_b23).
 */

/* Squaddie / baddy / projectile constants. */
#define JFG_SQUADDIE_MODEL_FLOPSY_DOG       0x112
#define JFG_BADDY_NO_HEAD_PART              0x1FU

#define JFG_SQUADDIE_FLAG00_ALERT_BIT       0x00000008U
#define JFG_SQUADDIE_FLAG00_TRIGGER_FALL    0x40000000U
#define JFG_SQUADDIE_FLAG02_WEAPON_TRIG     0x04U
#define JFG_SQUADDIE_MODE_FALLING           0x33U

#define JFG_WEAPON_ANIM_INVALID             0x7FU
#define JFG_WEAPON_TRIGGER_COUNT            4
#define JFG_WEAPON_SLOTS_ALL_EMPTY          0xFFF00000U
#define JFG_WEAPON_SLOT_MASK                0x7U
#define JFG_WEAPON_SLOT0_SHIFT              29U
#define JFG_WEAPON_SLOT1_SHIFT              26U
#define JFG_WEAPON_SLOT2_SHIFT              23U
#define JFG_WEAPON_SLOT3_SHIFT              20U

#define JFG_ANIM_INDEX_LSHIFT               10U
#define JFG_ANIM_INDEX_RSHIFT               25U

#define JFG_TRIGGER_ANGLE_MIN               (-0x8000)
#define JFG_TRIGGER_ANGLE_MAX               0x7FFF

#define JFG_ALERT_TIMER_SHOT                10
#define JFG_ALERT_TYPE_SPOTTED              1U
#define JFG_ALERT_TYPE_DISGUISED            2U

/* Squadron trigger and status constants. */
#define JFG_SQUAD_TRIGGER_MODE_SHIFT        4U
#define JFG_SQUAD_TRIGGER_CLOSEST_PLAYER    1U
#define JFG_SQUAD_TRIGGER_WATCH             2U
#define JFG_SQUAD_TRIGGER_IMMEDIATE         3U
#define JFG_SQUAD_TRIGGER_CLOSEST_CLASS     5U
#define JFG_SQUAD_TRIGGER_FOOD              6U

#define JFG_SQUAD_CLOSEST_TARGET_CLASS      8
#define JFG_SQUAD_VOLUME_UNIT_SCALE         16
#define JFG_SQUAD_DEFAULT_BEHAVIOR          0x18
#define JFG_SQUAD_YAW_BASE                  0xC000
#define JFG_SQUAD_YAW_SHIFT                 8

#define JFG_SQUAD_STATUS_SPAWNING           1U
#define JFG_SQUAD_STATUS_ACTIVE             2U
#define JFG_SQUAD_STATUS_ALERTED            3U
#define JFG_SQUAD_STATUS_WATCHING           8U

#define JFG_SQUAD_FLAG28_ALERT_ALL          0x0040U

#define JFG_SQUAD_STEP_ACTIVATED            1
#define JFG_SQUAD_STEP_NOT_READY            2

typedef struct JfgB23AiActor JfgB23AiActor;

/* Animation metadata record returned by GetAnimData(). */
typedef struct JfgB23AnimData {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    u32 flags_04;                   /* 0x04 */
} JfgB23AnimData;

STATIC_ASSERT(offsetof(JfgB23AnimData, flags_04) == 0x04, "JfgB23AnimData.flags_04 mismatch");

/* 24-byte animation weapon-trigger entry in gMod003_squadstidyeventlist_data_1[]. */
typedef struct JfgB23AnimWeaponEntry {
    f32 trigger_times[4];           /* 0x00..0x0F */
    u8 fire_params[8];              /* 0x10..0x17 */
} JfgB23AnimWeaponEntry;

STATIC_ASSERT(sizeof(JfgB23AnimWeaponEntry) == 0x18, "JfgB23AnimWeaponEntry must be 24 bytes");
STATIC_ASSERT(offsetof(JfgB23AnimWeaponEntry, fire_params) == 0x10, "JfgB23AnimWeaponEntry.fire_params mismatch");

/* Baddy config record cached in gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgB23BaddyData {
    u8 reserved_00[0x2D];           /* 0x00..0x2C */
    u8 head_part_id_2D;             /* 0x2D */
} JfgB23BaddyData;

STATIC_ASSERT(offsetof(JfgB23BaddyData, head_part_id_2D) == 0x2D, "JfgB23BaddyData.head_part_id_2D mismatch");

/* Actor hitbox slice at actor->hitbox (+0x4C). */
typedef struct JfgB23Hitbox {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 hp_06;                      /* 0x06 */
    u8 reserved_08[0x1C];           /* 0x08..0x23 */
    f32 radius_xz;                  /* 0x24 */
    f32 half_height_28;             /* 0x28 */
    u8 reserved_2C[0x05];           /* 0x2C..0x30 */
    u8 hit_part_31;                 /* 0x31 */
    u8 reserved_32[0x0A];           /* 0x32..0x3B */
    OpaquePtr hit_source_3C;        /* 0x3C */
} JfgB23Hitbox;

STATIC_ASSERT(offsetof(JfgB23Hitbox, hp_06) == 0x06, "JfgB23Hitbox.hp_06 mismatch");
STATIC_ASSERT(offsetof(JfgB23Hitbox, radius_xz) == 0x24, "JfgB23Hitbox.radius_xz mismatch");
STATIC_ASSERT(offsetof(JfgB23Hitbox, half_height_28) == 0x28, "JfgB23Hitbox.half_height_28 mismatch");
STATIC_ASSERT(offsetof(JfgB23Hitbox, hit_part_31) == 0x31, "JfgB23Hitbox.hit_part_31 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB23Hitbox, hit_source_3C) == 0x3C, "JfgB23Hitbox.hit_source_3C mismatch");
#endif

/* Projectile runtime state slice at projectile->state (+0x68). */
typedef struct JfgB23ProjState {
    OpaquePtr owner_obj;            /* 0x00 */
} JfgB23ProjState;

STATIC_ASSERT(offsetof(JfgB23ProjState, owner_obj) == 0x00, "JfgB23ProjState.owner_obj mismatch");

/* Per-squaddie runtime state at squaddie->state (+0x68) / gMod003_squadstidyeventlist_bss_17. */
typedef struct JfgB23SquaddieState {
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 flags_02;
            u8 b3;
        } bytes;
    } flags_00;                     /* 0x00..0x03 */
    u32 weapon_bits_04;             /* 0x04..0x07 */
    u8 reserved_08[0x02];           /* 0x08..0x09 */
    u8 mode_0A;                     /* 0x0A */
    u8 reserved_0B[0x1D];           /* 0x0B..0x27 */
    JfgB23AiActor *next_member;     /* 0x28 */
    u8 reserved_2C[0x34];           /* 0x2C..0x5F */
    f32 prev_anim_time_60;          /* 0x60 */
    OpaquePtr target_obj;           /* 0x64 */
} JfgB23SquaddieState;

STATIC_ASSERT(offsetof(JfgB23SquaddieState, flags_00) == 0x00, "JfgB23SquaddieState.flags_00 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquaddieState, weapon_bits_04) == 0x04, "JfgB23SquaddieState.weapon_bits_04 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquaddieState, mode_0A) == 0x0A, "JfgB23SquaddieState.mode_0A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB23SquaddieState, next_member) == 0x28, "JfgB23SquaddieState.next_member mismatch");
STATIC_ASSERT(offsetof(JfgB23SquaddieState, prev_anim_time_60) == 0x60, "JfgB23SquaddieState.prev_anim_time_60 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquaddieState, target_obj) == 0x64, "JfgB23SquaddieState.target_obj mismatch");
#endif

/* Squadron controller runtime state at squadron->state (+0x68) / gMod003_squadstidyeventlist_bss_19. */
typedef struct JfgB23SquadronState {
    u8 squad_count_00;              /* 0x00 */
    u8 member_count_01;             /* 0x01 */
    u8 reserved_02;                 /* 0x02 */
    u8 init_mode_03;                    /* 0x03 */
    u8 reserved_04[0x0C];           /* 0x04..0x0F */
    s8 spawn_offset_x_10;           /* 0x10 */
    s8 spawn_offset_y_11;           /* 0x11 */
    s8 spawn_offset_z_12;           /* 0x12 */
    u8 reserved_13[0x02];           /* 0x13..0x14 */
    s8 trigger_offset_x_15;         /* 0x15 */
    s8 trigger_offset_y_16;         /* 0x16 */
    s8 trigger_offset_z_17;         /* 0x17 */
    u8 trigger_radius_xz_18;        /* 0x18 */
    u8 trigger_radius_y_19;         /* 0x19 */
    u8 trigger_cfg_1A;              /* 0x1A: upper 4 bits hold trigger mode */
    s8 yaw_1B;                      /* 0x1B */
    u8 reserved_1C[0x02];           /* 0x1C..0x1D */
    u8 spawn_delay_1E;              /* 0x1E */
    u8 reserved_1F[0x09];           /* 0x1F..0x27 */
    u16 flags_28;                   /* 0x28..0x29 */
    u8 reserved_2A[0x02];           /* 0x2A..0x2B */
    u16 baddy_type_2C;              /* 0x2C..0x2D */
    u8 reserved_2E[0x02];           /* 0x2E..0x2F */
    u8 status_30;                   /* 0x30 */
    u8 active_mode_31;                    /* 0x31 */
    s8 behavior_32;                 /* 0x32 */
    u8 reserved_33[0x09];           /* 0x33..0x3B */
    s16 remaining_spawns_3C;        /* 0x3C..0x3D */
    s16 spawn_timer_3E;             /* 0x3E..0x3F */
    u8 reserved_40[0x08];           /* 0x40..0x47 */
    Vec3f spawn_pos;                /* 0x48..0x53 */
    JfgB23AiActor *leader_obj;      /* 0x54 */
    JfgB23AiActor *member_head;     /* 0x58 */
    u8 reserved_5C[0x07];           /* 0x5C..0x62 */
    u8 spawned_count_63;            /* 0x63 */
    u8 squad_id_64;                 /* 0x64 */
    u8 reserved_65[0x15];           /* 0x65..0x79 */
    s8 region_idx_7A;               /* 0x7A */
} JfgB23SquadronState;

STATIC_ASSERT(offsetof(JfgB23SquadronState, squad_count_00) == 0x00, "JfgB23SquadronState.squad_count_00 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, member_count_01) == 0x01, "JfgB23SquadronState.member_count_01 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, init_mode_03) == 0x03, "JfgB23SquadronState.init_mode_03 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, spawn_offset_x_10) == 0x10, "JfgB23SquadronState.spawn_offset_x_10 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, trigger_offset_x_15) == 0x15, "JfgB23SquadronState.trigger_offset_x_15 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, trigger_radius_xz_18) == 0x18, "JfgB23SquadronState.trigger_radius_xz_18 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, trigger_cfg_1A) == 0x1A, "JfgB23SquadronState.trigger_cfg_1A mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, yaw_1B) == 0x1B, "JfgB23SquadronState.yaw_1B mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, spawn_delay_1E) == 0x1E, "JfgB23SquadronState.spawn_delay_1E mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, flags_28) == 0x28, "JfgB23SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, baddy_type_2C) == 0x2C, "JfgB23SquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, status_30) == 0x30, "JfgB23SquadronState.status_30 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, remaining_spawns_3C) == 0x3C, "JfgB23SquadronState.remaining_spawns_3C mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, spawn_pos) == 0x48, "JfgB23SquadronState.spawn_pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB23SquadronState, leader_obj) == 0x54, "JfgB23SquadronState.leader_obj mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, member_head) == 0x58, "JfgB23SquadronState.member_head mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, spawned_count_63) == 0x63, "JfgB23SquadronState.spawned_count_63 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, squad_id_64) == 0x64, "JfgB23SquadronState.squad_id_64 mismatch");
STATIC_ASSERT(offsetof(JfgB23SquadronState, region_idx_7A) == 0x7A, "JfgB23SquadronState.region_idx_7A mismatch");
#endif

/* Shared world actor object layout (squaddie, projectile, squadron controller, target). */
struct JfgB23AiActor {
    s16 rot_x;                      /* 0x00 */
    u8 reserved_02[0x0A];           /* 0x02..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x10];           /* 0x18..0x27 */
    f32 anim_time_28;               /* 0x28 */
    u8 reserved_2C[0x1E];           /* 0x2C..0x49 */
    s16 model_id;                   /* 0x4A */
    JfgB23Hitbox *hitbox;           /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    OpaquePtr state;                /* 0x68 */
};

STATIC_ASSERT(offsetof(JfgB23AiActor, rot_x) == 0x00, "JfgB23AiActor.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgB23AiActor, pos) == 0x0C, "JfgB23AiActor.pos mismatch");
STATIC_ASSERT(offsetof(JfgB23AiActor, anim_time_28) == 0x28, "JfgB23AiActor.anim_time_28 mismatch");
STATIC_ASSERT(offsetof(JfgB23AiActor, model_id) == 0x4A, "JfgB23AiActor.model_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB23AiActor, hitbox) == 0x4C, "JfgB23AiActor.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgB23AiActor, state) == 0x68, "JfgB23AiActor.state mismatch");
#endif

/* Zero-cast ABI and overlay-global access helpers. */

static inline JfgB23AiActor *jfgB23CurrentSquaddie(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgB23SquaddieState *jfgB23CurrentSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgB23SquadronState *jfgB23CurrentSquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline const JfgB23BaddyData *jfgB23CurrentBaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline JfgB23AiActor *jfgB23ClosestPlayer(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

static inline const JfgB23AnimWeaponEntry *jfgB23AnimWeaponTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_1 as s32 instead of JfgB23AnimWeaponEntry[]. */
    const void *raw = &gMod003_squadstidyeventlist_data_1;
    return raw;
}

static inline void jfgB23SetAlertTimer(s8 ticks) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_6 as s32 instead of s8. */
    void *raw = &gMod003_squadstidyeventlist_bss_6;
    s8 *slot = raw;
    *slot = ticks;
}

static inline const JfgB23AnimData *jfgB23GetAnimData(JfgB23AiActor *actor) {
    /* TODO: game_api.h types GetAnimData return as s32 instead of pointer. */
    return (const JfgB23AnimData *)(uintptr_t)(u32)GetAnimData(actor);
}

static inline s32 jfgB23AnimDataToWord(const JfgB23AnimData *anim_data) {
    return (s32)(intptr_t)anim_data;
}

static inline s32 jfgB23OpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgB23WordToOpaque(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline JfgB23AiActor *jfgB23ClosestClassObj(f32 x, f32 y, f32 z, s32 obj_class) {
    OpaquePtr raw = objGetClosestClass(x, y, z, obj_class);
    return raw;
}

static inline f32 jfgB23SinfAngle(s16 angle) {
    return Sinf((u32)(s32)angle);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B23_H */
