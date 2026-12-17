#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B26_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B26_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_8_ops.c (batch wave7_mods_ai_b26).
 */

/* Object types and squaddie model/type identifiers. */
#define JFG_B26_OBJ_TYPE_PLAYER             1
#define JFG_B26_OBJ_TYPE_VEHICLE            2

#define JFG_B26_SQUAD_TYPE_103              0x67U
#define JFG_B26_SQUAD_TYPE_112              0x70U
#define JFG_B26_SQUAD_TYPE_141              0x8DU
#define JFG_B26_SQUAD_TYPE_151              0x97U
#define JFG_B26_SQUAD_TYPE_189              0xBDU
#define JFG_B26_SQUAD_TYPE_230              0xE6U
#define JFG_B26_SQUAD_TYPE_274              0x112U
#define JFG_B26_SQUAD_TYPE_289              0x121U
#define JFG_B26_SQUAD_TYPE_324              0x144U
#define JFG_B26_SQUAD_TYPE_336              0x150U
#define JFG_B26_SQUAD_TYPE_718              0x2CEU

/* Spawned debris/effect object IDs. */
#define JFG_B26_SPAWN_PART_DETACH           0x36
#define JFG_B26_SPAWN_DEBRIS                0x89
#define JFG_B26_SPAWN_BLAST_A               0x10B
#define JFG_B26_SPAWN_BLAST_B               0x17F
#define JFG_B26_SPAWN_HIT_FX                0x1B2

/* Squadron status, mode, and behaviour codes. */
#define JFG_B26_STATUS_IDLE                 1U
#define JFG_B26_STATUS_PATROL               2U
#define JFG_B26_STATUS_COMBAT               3U
#define JFG_B26_STATUS_ALERT_4              4U
#define JFG_B26_STATUS_SLEEP                8U
#define JFG_B26_STATUS_DESPAWN              9U

#define JFG_B26_MODE_REGION_LOCK            6U
#define JFG_B26_MODE_FIXED_8                8U
#define JFG_B26_MODE_HOLD_9                 9U
#define JFG_B26_MODE_10                     0x0AU
#define JFG_B26_MODE_11                     0x0BU
#define JFG_B26_MODE_14                     0x0EU
#define JFG_B26_MODE_15                     0x0FU
#define JFG_B26_MODE_AMBUSH                 0x11U
#define JFG_B26_MODE_33                     0x21U

#define JFG_B26_BEHAVIOUR_MIRROR            8U
#define JFG_B26_BEHAVIOUR_HOLD_POS          0x19U
#define JFG_B26_BEHAVIOUR_ALERT             0x21U

/* Mission IDs and animation group/slot IDs. */
#define JFG_B26_MISSION_NONE                0U
#define JFG_B26_MISSION_7                   7U
#define JFG_B26_MISSION_12                  0x0CU
#define JFG_B26_MISSION_13                  0x0DU
#define JFG_B26_MISSION_15                  0x0FU
#define JFG_B26_MISSION_19                  0x13U

#define JFG_B26_ANIM_SLOT_DEFAULT           0U
#define JFG_B26_ANIM_SLOT_TURN              1U
#define JFG_B26_ANIM_SLOT_5                 5U
#define JFG_B26_ANIM_SLOT_6                 6U
#define JFG_B26_ANIM_SLOT_8                 8U
#define JFG_B26_ANIM_SLOT_10                0x0AU
#define JFG_B26_ANIM_SLOT_11                0x0BU
#define JFG_B26_ANIM_SLOT_12                0x0CU
#define JFG_B26_ANIM_SLOT_13                0x0DU

/* Squaddie state flags across bytes 0x00..0x08. */
#define JFG_B26_FLAG00_NO_FALL_ROT          0x04U
#define JFG_B26_FLAG00_STUCK                0x10U
#define JFG_B26_FLAG00_DYING_DOT            0x40U

#define JFG_B26_FLAG01_VISIBLE              0x01U
#define JFG_B26_FLAG01_NO_GRAVITY           0x04U
#define JFG_B26_FLAG01_STUCK_LATCH          0x40U

#define JFG_B26_FLAG02_HIT_FLASH            0x01U
#define JFG_B26_FLAG02_AIR_LOCK             0x02U
#define JFG_B26_FLAG02_FIRE_WEAPON          0x04U
#define JFG_B26_FLAG02_FALLING              0x08U
#define JFG_B26_FLAG02_BUSY                 0x10U
#define JFG_B26_FLAG02_OUT_OF_VIEW          0x80U

#define JFG_B26_FLAG03_BIT0                 0x01U
#define JFG_B26_FLAG03_BIT1                 0x02U
#define JFG_B26_FLAG03_OUTSIDE_REGION       0x04U
#define JFG_B26_FLAG03_TRIBAL               0x08U
#define JFG_B26_FLAG03_ALLOW_AIR_TILT       0x10U
#define JFG_B26_FLAG03_KEEP_ROLL            0x20U

#define JFG_B26_FLAG05_HAS_LOS_GOAL         0x01U
#define JFG_B26_FLAG06_SKIP_TURN            0x40U
#define JFG_B26_FLAG07_BIT2                 0x04U
#define JFG_B26_FLAG07_BIT3                 0x08U
#define JFG_B26_FLAG07_BIT4                 0x10U
#define JFG_B26_FLAG08_STOP_SPURT           0x03U
#define JFG_B26_FLAG08_NO_BODY_HIT          0x04U
#define JFG_B26_FLAG08_TURN_PENDING         0x08U

/* Squadron, baddy, hitbox, and animation flag masks. */
#define JFG_B26_SQUAD_FLAG28_NO_OBJ_FLAG    0x0004U
#define JFG_B26_SQUAD_FLAG28_PATROL_MOVE    0x0040U
#define JFG_B26_SQUAD_FLAG28_VIS_CULL       0x0800U
#define JFG_B26_SQUAD_FLAG28_NO_TURN_IDLE   0x4000U

#define JFG_B26_BADDY_FLAG24_SURVIVE_HIT    0x0010U
#define JFG_B26_BADDY_FLAG24_NO_FALL_STOP   0x0200U
#define JFG_B26_BADDY_FLAG24_TURN_TEST      0x0800U

#define JFG_B26_HITBOX_STATE_MASK           0xF0U
#define JFG_B26_HITBOX_STATE_DYING          0x06U
#define JFG_B26_HITBOX_FLAG_NO_ANIM_HIT     0x10U
#define JFG_B26_HITBOX_FLAG_NO_FLIP_KNOCK   0x20U

#define JFG_B26_ANIM_FLAG_ROT_LOCKED        0x02000000U
#define JFG_B26_DEF_FLAG14_CHECK_LOS        0x0080U

/* Gameplay thresholds and tuning constants. */
#define JFG_B26_FREE_RAM_DEBRIS_MIN         0xC001
#define JFG_B26_VIS_TIMEOUT_TICKS           0x96U
#define JFG_B26_YAW_HALF_TURN               0x8000
#define JFG_B26_TURN_CLAMP_MAX              0x6978
#define JFG_B26_TURN_DEADBAND               0x1900
#define JFG_B26_RETARGET_LIMIT              6U
#define JFG_B26_DEBRIS_SPEED_CLAMP          1000.0f
#define JFG_B26_GOAL_TURN_DIST_SQ           50.0f

/* 8-byte detachable baddy body-part descriptor at JfgB26BaddyData::parts (+0x40). */
typedef struct JfgB26BaddyPartDef {
    u8 bit_idx;                 /* 0x00 */
    u8 hit_part_01;             /* 0x01 */
    u8 debris_slot_02;          /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    u8 debris_param_04;         /* 0x04 */
    u8 debris_param_05;         /* 0x05 */
    u8 emit_mode_06;            /* 0x06 */
    u8 hit_bit_07;              /* 0x07 */
} JfgB26BaddyPartDef;

STATIC_ASSERT(sizeof(JfgB26BaddyPartDef) == 8, "JfgB26BaddyPartDef must be 8 bytes");

/* Baddy config record cached in gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgB26BaddyData {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    f32 tilt_accel_18;          /* 0x18 */
    f32 tilt_max_1C;            /* 0x1C */
    f32 tilt_scale_20;          /* 0x20 */
    u32 flags_24;               /* 0x24 */
    u8 turn_accel_28;           /* 0x28 */
    u8 part_count_29;           /* 0x29 */
    u8 death_mode_2A;           /* 0x2A */
    u8 move_mode_2B;            /* 0x2B */
    u8 tilt_mode_2C;            /* 0x2C */
    u8 reserved_2D[0x13];       /* 0x2D..0x3F */
    JfgB26BaddyPartDef parts[1];/* 0x40.. */
} JfgB26BaddyData;

STATIC_ASSERT(offsetof(JfgB26BaddyData, tilt_accel_18) == 0x18, "JfgB26BaddyData.tilt_accel_18 mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, tilt_max_1C) == 0x1C, "JfgB26BaddyData.tilt_max_1C mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, tilt_scale_20) == 0x20, "JfgB26BaddyData.tilt_scale_20 mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, flags_24) == 0x24, "JfgB26BaddyData.flags_24 mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, turn_accel_28) == 0x28, "JfgB26BaddyData.turn_accel_28 mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, part_count_29) == 0x29, "JfgB26BaddyData.part_count_29 mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, death_mode_2A) == 0x2A, "JfgB26BaddyData.death_mode_2A mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, move_mode_2B) == 0x2B, "JfgB26BaddyData.move_mode_2B mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, tilt_mode_2C) == 0x2C, "JfgB26BaddyData.tilt_mode_2C mismatch");
STATIC_ASSERT(offsetof(JfgB26BaddyData, parts) == 0x40, "JfgB26BaddyData.parts mismatch");

/* 8-byte baddy SFX table entry at gMod003_squadstidyeventlist_data_12. */
typedef struct JfgB26BaddySfxEntry {
    u16 hit_sfx_id;             /* 0x00 */
    u16 death_sfx_id;           /* 0x02 */
    u8 hit_sfx_count;           /* 0x04 */
    u8 death_sfx_count;         /* 0x05 */
    u16 ambient_sfx_id;         /* 0x06 */
} JfgB26BaddySfxEntry;

STATIC_ASSERT(sizeof(JfgB26BaddySfxEntry) == 8, "JfgB26BaddySfxEntry must be 8 bytes");

/* 16-byte AI sensory event entry in gMod003_squadstidyeventlist_bss_28[16]. */
typedef struct JfgB26EventEntry {
    s16 pos_x;                  /* 0x00 */
    s16 pos_y;                  /* 0x02 */
    s16 pos_z;                  /* 0x04 */
    u8 sense_flags;             /* 0x06 */
    u8 event_type;              /* 0x07 */
    u8 active;                  /* 0x08 */
    u8 sfx_id;                  /* 0x09 */
    u8 reserved_0A[2];          /* 0x0A..0x0B */
    u32 source_word;            /* 0x0C */
} JfgB26EventEntry;

STATIC_ASSERT(sizeof(JfgB26EventEntry) == 0x10, "JfgB26EventEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB26EventEntry, event_type) == 0x07, "JfgB26EventEntry.event_type mismatch");
STATIC_ASSERT(offsetof(JfgB26EventEntry, source_word) == 0x0C, "JfgB26EventEntry.source_word mismatch");

/* Velocity history record pointed to by hitbox->vel_data_3C (+0x3C). */
typedef struct JfgB26VelData {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
} JfgB26VelData;

STATIC_ASSERT(offsetof(JfgB26VelData, vel) == 0x1C, "JfgB26VelData.vel mismatch");

/* Hitbox slice at actor->hitbox_4C (+0x4C). */
typedef struct JfgB26Hitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 state_08;                /* 0x08 */
    u8 reserved_09[0x28];       /* 0x09..0x30 */
    u8 last_hit_part_31;        /* 0x31 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_32[0x0A];       /* 0x32..0x3B */
#else
    u8 reserved_32[0x0E];       /* 0x32..0x3F */
#endif
    JfgB26VelData *vel_data_3C; /* 0x3C */
} JfgB26Hitbox;

STATIC_ASSERT(offsetof(JfgB26Hitbox, hp) == 0x06, "JfgB26Hitbox.hp mismatch");
STATIC_ASSERT(offsetof(JfgB26Hitbox, state_08) == 0x08, "JfgB26Hitbox.state_08 mismatch");
STATIC_ASSERT(offsetof(JfgB26Hitbox, last_hit_part_31) == 0x31, "JfgB26Hitbox.last_hit_part_31 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26Hitbox, vel_data_3C) == 0x3C, "JfgB26Hitbox.vel_data_3C mismatch");
#endif

/* Collision polylist bounds slice at def_40->poly_bounds_50 (+0x50). */
typedef struct JfgB26PolyBounds {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    f32 radius_0C;              /* 0x0C */
    u8 flags_10;                /* 0x10 */
} JfgB26PolyBounds;

STATIC_ASSERT(offsetof(JfgB26PolyBounds, radius_0C) == 0x0C, "JfgB26PolyBounds.radius_0C mismatch");
STATIC_ASSERT(offsetof(JfgB26PolyBounds, flags_10) == 0x10, "JfgB26PolyBounds.flags_10 mismatch");

/* Object definition slice at actor->def_40 (+0x40). */
typedef struct JfgB26ObjectDef {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    u16 flags_14;               /* 0x14 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_16[0x3A];       /* 0x16..0x4F */
#else
    u8 reserved_16[0x3E];       /* 0x16..0x53 */
#endif
    JfgB26PolyBounds *poly_bounds_50; /* 0x50 */
} JfgB26ObjectDef;

STATIC_ASSERT(offsetof(JfgB26ObjectDef, flags_14) == 0x14, "JfgB26ObjectDef.flags_14 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26ObjectDef, poly_bounds_50) == 0x50, "JfgB26ObjectDef.poly_bounds_50 mismatch");
#endif

/* Model definition slice at inst->model_00 (+0x00). */
typedef struct JfgB26ModelDef {
    u8 reserved_00[0x2F];       /* 0x00..0x2E */
    u8 blood_type_2F;           /* 0x2F */
} JfgB26ModelDef;

STATIC_ASSERT(offsetof(JfgB26ModelDef, blood_type_2F) == 0x2F, "JfgB26ModelDef.blood_type_2F mismatch");

/* Model instance slot at actor->inst_list_6C[0]. */
typedef struct JfgB26ModelInst {
    JfgB26ModelDef *model_00;   /* 0x00 */
} JfgB26ModelInst;

/* Animation metadata returned by GetAnimData. */
typedef struct JfgB26AnimData {
    u8 reserved_00[0x02];       /* 0x00..0x01 */
    u8 anim_id_02;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    u32 flags_04;               /* 0x04 */
} JfgB26AnimData;

STATIC_ASSERT(offsetof(JfgB26AnimData, anim_id_02) == 0x02, "JfgB26AnimData.anim_id_02 mismatch");
STATIC_ASSERT(offsetof(JfgB26AnimData, flags_04) == 0x04, "JfgB26AnimData.flags_04 mismatch");

/* Track intersection output buffer passed to trackGetIntersect. */
typedef struct JfgB26TrackIntersect {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 hit_y_08;               /* 0x08 */
    u8 reserved_0C[0x28];       /* 0x0C..0x33 */
} JfgB26TrackIntersect;

STATIC_ASSERT(offsetof(JfgB26TrackIntersect, hit_y_08) == 0x08, "JfgB26TrackIntersect.hit_y_08 mismatch");

/* Setup descriptors passed to objSetupObject. */
typedef struct JfgB26PartDetachedSetup {
    s16 type_id;                /* 0x00 (0x36) */
    s8 size_flags;              /* 0x02 (0x14) */
    s8 flags_03;                /* 0x03 (0) */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 part_param_04;           /* 0x0A */
    u8 part_param_05;           /* 0x0B */
    f32 pos_y_f;                /* 0x0C */
    OpaquePtr owner_obj;        /* 0x10 */
} JfgB26PartDetachedSetup;

STATIC_ASSERT(offsetof(JfgB26PartDetachedSetup, part_param_04) == 0x0A, "JfgB26PartDetachedSetup.part_param_04 mismatch");
STATIC_ASSERT(offsetof(JfgB26PartDetachedSetup, pos_y_f) == 0x0C, "JfgB26PartDetachedSetup.pos_y_f mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26PartDetachedSetup, owner_obj) == 0x10, "JfgB26PartDetachedSetup.owner_obj mismatch");
#endif

typedef struct JfgB26DebrisSetup {
    s16 type_id;                /* 0x00 (0x89) */
    s8 size_flags;              /* 0x02 (0x14) */
    s8 flags_03;                /* 0x03 (0) */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 reserved_0A[0x02];       /* 0x0A..0x0B */
    OpaquePtr owner_obj;        /* 0x0C */
    u8 part_param_04;           /* 0x10 */
    u8 part_param_05;           /* 0x11 */
    u8 part_param_02;           /* 0x12 */
    u8 reserved_13;             /* 0x13 */
} JfgB26DebrisSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26DebrisSetup, owner_obj) == 0x0C, "JfgB26DebrisSetup.owner_obj mismatch");
STATIC_ASSERT(offsetof(JfgB26DebrisSetup, part_param_04) == 0x10, "JfgB26DebrisSetup.part_param_04 mismatch");
STATIC_ASSERT(offsetof(JfgB26DebrisSetup, part_param_02) == 0x12, "JfgB26DebrisSetup.part_param_02 mismatch");
#endif

typedef struct JfgB26HitFxSetup {
    s16 type_id;                /* 0x00 (0x1B2) */
    s8 size_flags;              /* 0x02 */
    s8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 reserved_0A;             /* 0x0A */
    s8 mode_0B;                 /* 0x0B (0x40) */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
} JfgB26HitFxSetup;

STATIC_ASSERT(offsetof(JfgB26HitFxSetup, pos_x) == 0x04, "JfgB26HitFxSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgB26HitFxSetup, mode_0B) == 0x0B, "JfgB26HitFxSetup.mode_0B mismatch");

typedef struct JfgB26DeathBlastSetup {
    s16 type_id;                /* 0x00 (0x10B / 0x17F) */
    s8 size_flags;              /* 0x02 (0x0E) */
    s8 flags_03;                /* 0x03 (0) */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 param_0A;                /* 0x0A (0x0F) */
    s8 param_0B;                /* 0x0B ((s8)0x80) */
    s8 param_0C;                /* 0x0C (0) */
    u8 reserved_0D[0x03];       /* 0x0D..0x0F */
} JfgB26DeathBlastSetup;

STATIC_ASSERT(offsetof(JfgB26DeathBlastSetup, pos_x) == 0x04, "JfgB26DeathBlastSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgB26DeathBlastSetup, param_0A) == 0x0A, "JfgB26DeathBlastSetup.param_0A mismatch");
STATIC_ASSERT(offsetof(JfgB26DeathBlastSetup, param_0C) == 0x0C, "JfgB26DeathBlastSetup.param_0C mismatch");

typedef struct JfgB26Actor JfgB26Actor;

/* Squaddie runtime state (gMod003_squadstidyeventlist_bss_17). */
typedef struct JfgB26SquaddieState {
    u8 flags_00;                /* 0x00 */
    u8 flags_01;                /* 0x01 */
    u8 flags_02;                /* 0x02 */
    u8 flags_03;                /* 0x03 */
    u8 flags_04;                /* 0x04 */
    u8 flags_05;                /* 0x05 */
    u8 flags_06;                /* 0x06 */
    u8 flags_07;                /* 0x07 */
    u8 flags_08;                /* 0x08 */
    u8 turn_shift_09;           /* 0x09 */
    u8 mode_0A;                 /* 0x0A */
    u8 reserved_0B;             /* 0x0B */
    s16 head_yaw_0C;            /* 0x0C */
    s16 turn_vel_0E;            /* 0x0E */
    s16 turn_target_10;         /* 0x10 */
    u8 reserved_12;             /* 0x12 */
    u8 flags_13;                /* 0x13 */
    u8 reserved_14;             /* 0x14 */
    u8 formation_slot_15;       /* 0x15 */
    u8 reserved_16;             /* 0x16 */
    u8 stuck_timer_17;          /* 0x17 */
    u8 reserved_18[0x02];       /* 0x18..0x19 */
    u8 mission_id_1A;           /* 0x1A */
    u8 substate_1B;             /* 0x1B */
    s16 move_yaw_1C;            /* 0x1C */
    s16 reserved_1E;            /* 0x1E..0x1F */
    f32 speed_20;               /* 0x20 */
    u8 reserved_24[0x08];       /* 0x24..0x2B */
    Vec3f prev_pos_2C;          /* 0x2C..0x37 */
    u8 reserved_38[0x0C];       /* 0x38..0x43 */
    s16 spin_vel_44;            /* 0x44 */
    s16 spin_vel_46;            /* 0x46 */
    s16 spin_vel_48;            /* 0x48 */
    u8 timer_4A;                /* 0x4A */
    u8 anim_slot_4B;            /* 0x4B */
    s16 turn_vel_bias_4C;       /* 0x4C */
    u16 tick_count_4E;          /* 0x4E */
    u8 reserved_50[0x02];       /* 0x50..0x51 */
    u8 electro_timer_52;        /* 0x52 */
    u8 reserved_53;             /* 0x53 */
    s8 event_idx_54;            /* 0x54 */
    u8 dissolve_timer_55;       /* 0x55 */
    u8 reserved_56;             /* 0x56 */
    u8 obj_flag_57;             /* 0x57 */
    u16 vis_timer_58;           /* 0x58 */
    u16 disabled_parts_5A;      /* 0x5A */
    u8 reserved_5C[0x08];       /* 0x5C..0x63 */
    JfgB26Actor *target_obj_64; /* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_68[0x38];       /* 0x68..0x9F */
#else
    u8 reserved_68[0x34];       /* 0x6C..0x9F */
#endif
    u16 detached_parts_A0;      /* 0xA0 */
    u16 detached_parts_A2;      /* 0xA2 */
    u16 hit_parts_A4;           /* 0xA4 */
    s16 prev_hp_A6;             /* 0xA6 */
    JfgB26Actor *held_obj_A8;   /* 0xA8 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_AC[0x08];       /* 0xAC..0xB3 */
#else
    u8 reserved_AC[0x04];       /* 0xB0..0xB3 */
#endif
    OpaquePtr muzzle_obj_B4;    /* 0xB4 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_B8[0x04];       /* 0xB8..0xBB */
#endif
    s32 snd_handle_BC;          /* 0xBC */
} JfgB26SquaddieState;

STATIC_ASSERT(offsetof(JfgB26SquaddieState, flags_08) == 0x08, "JfgB26SquaddieState.flags_08 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, turn_target_10) == 0x10, "JfgB26SquaddieState.turn_target_10 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, flags_13) == 0x13, "JfgB26SquaddieState.flags_13 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, formation_slot_15) == 0x15, "JfgB26SquaddieState.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, stuck_timer_17) == 0x17, "JfgB26SquaddieState.stuck_timer_17 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, mission_id_1A) == 0x1A, "JfgB26SquaddieState.mission_id_1A mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, speed_20) == 0x20, "JfgB26SquaddieState.speed_20 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, prev_pos_2C) == 0x2C, "JfgB26SquaddieState.prev_pos_2C mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, spin_vel_44) == 0x44, "JfgB26SquaddieState.spin_vel_44 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, anim_slot_4B) == 0x4B, "JfgB26SquaddieState.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, tick_count_4E) == 0x4E, "JfgB26SquaddieState.tick_count_4E mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, event_idx_54) == 0x54, "JfgB26SquaddieState.event_idx_54 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, vis_timer_58) == 0x58, "JfgB26SquaddieState.vis_timer_58 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26SquaddieState, target_obj_64) == 0x64, "JfgB26SquaddieState.target_obj_64 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, detached_parts_A0) == 0xA0, "JfgB26SquaddieState.detached_parts_A0 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, prev_hp_A6) == 0xA6, "JfgB26SquaddieState.prev_hp_A6 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, held_obj_A8) == 0xA8, "JfgB26SquaddieState.held_obj_A8 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, muzzle_obj_B4) == 0xB4, "JfgB26SquaddieState.muzzle_obj_B4 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquaddieState, snd_handle_BC) == 0xBC, "JfgB26SquaddieState.snd_handle_BC mismatch");
#endif

/* Squadron controller runtime state (gMod003_squadstidyeventlist_bss_19). */
typedef struct JfgB26SquadronState {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    u16 flags_28;               /* 0x28 */
    s16 damage_scale_2A;        /* 0x2A */
    u16 squad_type_2C;          /* 0x2C */
    s16 timer_2E;               /* 0x2E */
    u8 status_30;               /* 0x30 */
    u8 reserved_31;             /* 0x31 */
    u8 mode_32;                 /* 0x32 */
    u8 behaviour_33;            /* 0x33 */
    u8 hit_react_34;            /* 0x34 */
    u8 reserved_35[0x2B];       /* 0x35..0x5F */
    u8 rnd_anim_min_60;         /* 0x60 */
    u8 rnd_anim_max_61;         /* 0x61 */
    u8 reserved_62[0x02];       /* 0x62..0x63 */
    u8 tribal_id_64;            /* 0x64 */
    u8 reserved_65[0x10];       /* 0x65..0x74 */
    u8 door_id_75;              /* 0x75 */
    u8 reserved_76[0x04];       /* 0x76..0x79 */
    s8 region_idx_7A;           /* 0x7A */
    u8 reserved_7B[0x11];       /* 0x7B..0x8B */
    s32 active_member_count_8C;               /* 0x8C */
    u8 reserved_90;             /* 0x90 */
    u8 flags_91;                /* 0x91 */
    u16 despawn_range_92;       /* 0x92 */
} JfgB26SquadronState;

STATIC_ASSERT(offsetof(JfgB26SquadronState, flags_28) == 0x28, "JfgB26SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, damage_scale_2A) == 0x2A, "JfgB26SquadronState.damage_scale_2A mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, squad_type_2C) == 0x2C, "JfgB26SquadronState.squad_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, status_30) == 0x30, "JfgB26SquadronState.status_30 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, hit_react_34) == 0x34, "JfgB26SquadronState.hit_react_34 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, rnd_anim_min_60) == 0x60, "JfgB26SquadronState.rnd_anim_min_60 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, tribal_id_64) == 0x64, "JfgB26SquadronState.tribal_id_64 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, door_id_75) == 0x75, "JfgB26SquadronState.door_id_75 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, region_idx_7A) == 0x7A, "JfgB26SquadronState.region_idx_7A mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, active_member_count_8C) == 0x8C, "JfgB26SquadronState.active_member_count_8C mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, flags_91) == 0x91, "JfgB26SquadronState.flags_91 mismatch");
STATIC_ASSERT(offsetof(JfgB26SquadronState, despawn_range_92) == 0x92, "JfgB26SquadronState.despawn_range_92 mismatch");

/* Vehicle state slice (target->state_68 when obj_type == 2). */
typedef struct JfgB26VehicleState {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    JfgB26Actor *driver_24;     /* 0x24 */
} JfgB26VehicleState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26VehicleState, driver_24) == 0x24, "JfgB26VehicleState.driver_24 mismatch");
#endif

/* Player state slice (target->state_68 when obj_type == 1). */
typedef struct JfgB26PlayerState {
    u8 reserved_00[0x10D];      /* 0x00..0x10C */
    u8 has_partner_10D;         /* 0x10D */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_10E[0x3FE];     /* 0x10E..0x50B */
#else
    u8 reserved_10E[0x402];     /* 0x10E..0x50F */
#endif
    JfgB26Actor *partner_50C;   /* 0x50C */
} JfgB26PlayerState;

STATIC_ASSERT(offsetof(JfgB26PlayerState, has_partner_10D) == 0x10D, "JfgB26PlayerState.has_partner_10D mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26PlayerState, partner_50C) == 0x50C, "JfgB26PlayerState.partner_50C mismatch");
#endif

/* Shared world actor object (squaddie, target, player, vehicle, spawned debris). */
struct JfgB26Actor {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale_08;               /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x06];       /* 0x28..0x2D */
    s16 block_2E;               /* 0x2E */
    u8 reserved_30[0x0C];       /* 0x30..0x3B */
    s32 link_3C;                /* 0x3C */
    JfgB26ObjectDef *def_40;    /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x04];       /* 0x44..0x47 */
#endif
    s16 obj_type_48;            /* 0x48 */
    s16 model_id_4A;            /* 0x4A */
    JfgB26Hitbox *hitbox_4C;    /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_50[0x14];       /* 0x54..0x67 */
#endif
    OpaquePtr state_68;         /* 0x68 */
    JfgB26ModelInst **inst_list_6C; /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];       /* 0x70..0x83 */
#else
    u8 reserved_70[0x0C];       /* 0x78..0x83 */
#endif
    s32 action_state_84;        /* 0x84 */
    u8 reserved_88[0x04];       /* 0x88..0x8B */
    JfgB26Actor *owner_8C;      /* 0x8C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_90[0x0F];       /* 0x90..0x9E */
#else
    u8 reserved_90[0x0B];       /* 0x94..0x9E */
#endif
    s8 anim_flags_9F;                /* 0x9F */
};

STATIC_ASSERT(offsetof(JfgB26Actor, pos) == 0x0C, "JfgB26Actor.pos mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, vel) == 0x1C, "JfgB26Actor.vel mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, block_2E) == 0x2E, "JfgB26Actor.block_2E mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, link_3C) == 0x3C, "JfgB26Actor.link_3C mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB26Actor, def_40) == 0x40, "JfgB26Actor.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, obj_type_48) == 0x48, "JfgB26Actor.obj_type_48 mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, hitbox_4C) == 0x4C, "JfgB26Actor.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, state_68) == 0x68, "JfgB26Actor.state_68 mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, inst_list_6C) == 0x6C, "JfgB26Actor.inst_list_6C mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, action_state_84) == 0x84, "JfgB26Actor.action_state_84 mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, owner_8C) == 0x8C, "JfgB26Actor.owner_8C mismatch");
STATIC_ASSERT(offsetof(JfgB26Actor, anim_flags_9F) == 0x9F, "JfgB26Actor.anim_flags_9F mismatch");
#endif

typedef void (*JfgB26MissionPosFn)(OpaquePtr actor, f32 *out_x, f32 *out_y, f32 *out_z);
typedef void (*JfgB26BaddyTickFn)(OpaquePtr actor);

typedef struct JfgB26Data12Table {
    JfgB26BaddySfxEntry sfx[1]; /* 0x000.. */
} JfgB26Data12Table;

typedef struct JfgB26MissionPosTable {
    u8 reserved_000[0x1B0];             /* 0x000..0x1AF */
    JfgB26MissionPosFn handlers[1];     /* 0x1B0.. */
} JfgB26MissionPosTable;

STATIC_ASSERT(offsetof(JfgB26MissionPosTable, handlers) == 0x1B0, "JfgB26MissionPosTable.handlers mismatch");

/* Zero-cast ABI and overlay-global accessors. */

static inline s32 jfgB26F32Bits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgB26F32OpaqueBits(f32 val) {
    return (OpaquePtr)(intptr_t)jfgB26F32Bits(val);
}

static inline s32 jfgB26OpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline BytePtr jfgB26ActorToBytes(JfgB26Actor *actor) {
    OpaquePtr raw = actor;

    return raw;
}

static inline JfgB26Actor *jfgB26ActorFromWordPtr(s32 *word_ptr) {
    OpaquePtr raw = word_ptr;

    return raw;
}

static inline s16 *jfgB26SetupAsS16(OpaquePtr setup) {
    return setup;
}

static inline s32 jfgB26GetFreeRam(void) {
    /* TODO: game_api.h types FreeRAM as s32 * instead of s32 byte count. */
    return (s32)(intptr_t)FreeRAM;
}

static inline JfgB26SquaddieState *jfgB26CurrentSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgB26Actor *jfgB26CurrentSquadronObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgB26SquadronState *jfgB26CurrentSquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgB26GetBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;

    return *slot;
}

static inline const JfgB26BaddyData *jfgB26CurrentBaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline JfgB26Actor *jfgB26CurrentTargetObj(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

static inline void jfgB26SetCurrentTargetObj(JfgB26Actor *target) {
    gMod003_squadstidyeventlist_bss_22 = target;
}

static inline JfgB26Actor *jfgB26ClosestPlayerObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
static inline f32 jfgB26GetDeltaTimeF(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_15, sizeof(val));
    return val;
}

static inline void jfgB26SetDeltaTimeF(f32 val) {
    memcpy(&gMod003_squadstidyeventlist_bss_15, &val, sizeof(val));
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_9..11 as s32 instead of f32. */
static inline Vec3f jfgB26GetGoalPos(void) {
    Vec3f goal = {0.0f, 0.0f, 0.0f};

    memcpy(&goal.x, &gMod003_squadstidyeventlist_bss_9, sizeof(goal.x));
    memcpy(&goal.y, &gMod003_squadstidyeventlist_bss_10, sizeof(goal.y));
    memcpy(&goal.z, &gMod003_squadstidyeventlist_bss_11, sizeof(goal.z));
    return goal;
}

static inline void jfgB26SetGoalPos(Vec3f goal) {
    memcpy(&gMod003_squadstidyeventlist_bss_9, &goal.x, sizeof(goal.x));
    memcpy(&gMod003_squadstidyeventlist_bss_10, &goal.y, sizeof(goal.y));
    memcpy(&gMod003_squadstidyeventlist_bss_11, &goal.z, sizeof(goal.z));
}

static inline void jfgB26GetGoalPosPtrs(f32 **out_x, f32 **out_y, f32 **out_z) {
    void *px = &gMod003_squadstidyeventlist_bss_9;
    void *py = &gMod003_squadstidyeventlist_bss_10;
    void *pz = &gMod003_squadstidyeventlist_bss_11;

    *out_x = px;
    *out_y = py;
    *out_z = pz;
}

static inline void jfgB26GetFormationInfoPtrs(BytePtr *out_form, BytePtr *out_space) {
    void *pform = &gMod003_squadstidyeventlist_bss_3;
    void *pspace = &gMod003_squadstidyeventlist_bss_4;

    *out_form = pform;
    *out_space = pspace;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_26/27 as s32 instead of s16. */
static inline void jfgB26SetDesiredYaw(s16 yaw) {
    void *raw = &gMod003_squadstidyeventlist_bss_26;
    s16 *slot = raw;

    *slot = yaw;
}

static inline void jfgB26SetTargetYaw(s16 yaw) {
    void *raw = &gMod003_squadstidyeventlist_bss_27;
    s16 *slot = raw;

    *slot = yaw;
}

static inline s32 jfgB26IsTrackBlockVisible(s16 block_idx) {
    const u8 *vis = &gEngineStateVar_128;

    return (vis[block_idx] != 0U) ? 1 : 0;
}

static inline OpaquePtr jfgB26EventSourceWithTag(JfgB26Actor *actor, u32 tag) {
    u8 *bytes = (u8 *)(void *)actor;

    return bytes + tag;
}

static inline JfgB26EventEntry *jfgB26EventList(void) {
    void *raw = &gMod003_squadstidyeventlist_bss_28;

    return raw;
}

static inline s32 jfgB26EventIndex(const JfgB26EventEntry *ev) {
    const JfgB26EventEntry *base = jfgB26EventList();

    return (s32)(ev - base);
}

static inline JfgB26Actor *jfgB26EventSourceActor(u32 source_word) {
    return (JfgB26Actor *)(uintptr_t)(source_word & ~3U);
}

static inline const JfgB26BaddySfxEntry *jfgB26BaddySfxTable(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    const JfgB26Data12Table *tbl = raw;

    return tbl->sfx;
}

static inline JfgB26MissionPosFn jfgB26GetMissionPosFn(u8 mission_id) {
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    const JfgB26MissionPosTable *tbl = raw;

    return tbl->handlers[mission_id];
}

static inline void jfgB26InvokeBaddyTick(s16 baddy_type_idx, JfgB26Actor *squaddie) {
    s32 *jump_slots = &gMod003_squadstidyeventlist_data_4;
    s32 slot_val;

    runlinkEnsureJumpIsValid(&jump_slots[baddy_type_idx]);
    if (jfgB26CurrentSquadronState()->mode_32 != JFG_B26_MODE_11) {
        slot_val = jump_slots[baddy_type_idx];
        if (slot_val != 0) {
            JfgB26BaddyTickFn tick_fn = (JfgB26BaddyTickFn)(uintptr_t)(u32)slot_val;

            tick_fn(squaddie);
        }
    }
}

static inline const JfgB26AnimData *jfgB26GetAnimData(OpaquePtr obj) {
    /* TODO: game_api.h types GetAnimData return value as s32 instead of pointer. */
    return (const JfgB26AnimData *)(uintptr_t)(u32)GetAnimData(obj);
}

static inline s32 jfgB26PlaySfxXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x / z. */
    return amSndPlayXYZ(sfx_id, jfgB26F32Bits(x), y, jfgB26F32Bits(z), priority, handle_out);
}

static inline void jfgB26EmitModelPart(
    JfgB26Actor *squaddie,
    f32 vx,
    f32 vy,
    f32 vz,
    s32 emit_mode
) {
    /* TODO: game_api.h types partModelObjEmitModelPart args 1 and 2 as OpaquePtr instead of f32. */
    partModelObjEmitModelPart(
        squaddie,
        jfgB26F32OpaqueBits(vx),
        jfgB26F32OpaqueBits(vy),
        vz,
        emit_mode
    );
}

static inline s32 jfgB26IsPointInRegionIdx(f32 x, f32 z, s32 region_idx) {
    /* TODO: game_api.h types IsPointInRegionIdx(s32) instead of (f32 x, f32 z, s32 region_idx). */
    (void)x;
    (void)z;
    return IsPointInRegionIdx(region_idx);
}

static inline BytePtr jfgB26SquadsBehaviourBytePtr(void) {
    void *raw = &squadsBehaviour;

    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B26_H */
