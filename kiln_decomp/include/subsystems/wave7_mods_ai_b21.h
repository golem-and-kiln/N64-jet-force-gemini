#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B21_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B21_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for:
 *   - src/game/modules/ai/mod_ai_7.c
 *   - src/game/modules/ai/mod_ai_7_ext.c
 * (batch wave7_mods_ai_b21).
 */

/* Squaddie runtime flags at JfgSquadUnitRuntime::flags_00..08. */
#define JFG_SQUAD_FLAG00_NO_GRAVITY_BIT     0x04U
#define JFG_SQUAD_FLAG00_NO_COLLISION       0x02U
#define JFG_SQUAD_FLAG00_MISSION_SET        0x20U
#define JFG_SQUAD_FLAG00_FIRE_INHIBIT       0x40U

#define JFG_SQUAD_FLAG01_FORCE_MOVE         0x04U
#define JFG_SQUAD_FLAG01_FIRE_INHIBIT       0x20U

#define JFG_SQUAD_FLAG02_INACTIVE_GUARD     0x02U
#define JFG_SQUAD_FLAG02_AIRBORNE_LOCK      0x08U
#define JFG_SQUAD_FLAG02_GRAVITY_SKIP       0x10U

#define JFG_SQUAD_FLAG03_LOS_RESULT         0x01U
#define JFG_SQUAD_FLAG03_LOS_CACHED         0x02U
#define JFG_SQUAD_FLAG03_ALERT_BIT          0x08U
#define JFG_SQUAD_FLAG03_ACTIVE_OVERRIDE    0x10U

#define JFG_SQUAD_FLAG05_SPOTTED            0x01U
#define JFG_SQUAD_FLAG05_HIT_SFX_MASK       0x0EU

#define JFG_SQUAD_FLAG07_AIM_CHECK          0x04U
#define JFG_SQUAD_FLAG07_AIM_OVERRIDE_A     0x20U
#define JFG_SQUAD_FLAG07_AIM_OVERRIDE_B     0x40U

#define JFG_SQUAD_FLAG08_AIM_BLOCK          0x08U
#define JFG_SQUAD_FLAG08_MISSION_SHIFT      4U

/* Baddy config flags at JfgSquadBaddyData::flags_26 and behaviour_mode_2B. */
#define JFG_BADDY_FLAG26_GRAVITY            0x04U
#define JFG_BADDY_FLAG26_AIM_OVERRIDE       0x08U
#define JFG_BADDY_MODE_SUPPRESS_ALERT       5U

/* Squadron controller flags and baddy types. */
#define JFG_SQUADRON_FLAG28_MOVING_MASK     0x0030U
#define JFG_SQUADRON_FLAG28_PLAYER_SPOTTED  0x0040U
#define JFG_SQUADRON_FLAG28_NO_FIRE         0x1000U

#define JFG_BADDY_TYPE_SLUG_BOSS            0x0067U
#define JFG_BADDY_TYPE_FLOPSY_DOG           0x0112U

#define JFG_SQUADRON_STATUS_IDLE            1U
#define JFG_SQUADRON_STATUS_ALERT           2U
#define JFG_SQUADRON_STATUS_ENGAGED         3U
#define JFG_SQUADRON_STATUS_PATROL          4U

#define JFG_SQUADRON_ALERT_BIT              0x01U
#define JFG_SQUADRON_ALERT_MEDIUM           2U
#define JFG_SQUADRON_ALERT_HIGH             3U

#define JFG_SQUAD_DEF_FLAG14_ESCAPE         0x0080U
#define JFG_SQUAD_OBJ_TYPE_PLAYER_1         1
#define JFG_SQUAD_OBJ_TYPE_PLAYER_2         2

/* Mission, animation, sound, and physics constants. */
#define JFG_SQUAD_ANIM_NONE_U8              0xFFU
#define JFG_SQUAD_MISSION_STATE_MELEE       5U
#define JFG_SQUAD_MISSION_STATE_WAYPOINT    0x13U
#define JFG_SQUAD_MISSION_REQ_FIRE          4
#define JFG_SQUAD_MISSION_REQ_LOS           0x11

#define JFG_SQUAD_HITBOX_WEAPON_MASK        0x0FU
#define JFG_SQUAD_PART_ACTION_KILL          2U
#define JFG_SQUAD_PART_SLOT_ALT             0x0FU

#define JFG_SQUAD_LOS_RANGE_SHIFT           6
#define JFG_SQUAD_LOS_FOV_SCALE             0x5B
#define JFG_SQUAD_LOS_CLOSE_RANGE           300.0f
#define JFG_SQUAD_LOS_FAR_RANGE             1200.0f
#define JFG_SQUAD_FIRE_MAX_RANGE            1200.0f
#define JFG_SQUAD_FIRE_DEFAULT_FOV          ((s16)0x2000)

#define JFG_SQUAD_SFX_COLLISION             0x0047U
#define JFG_SQUAD_SFX_PRIORITY              4U
#define JFG_SQUAD_POLYLIST_FLAGS            ((s32)0xCE002000U)
#define JFG_SQUAD_HIT_FLAG_SURFACE_MASK     0x12U

#define JFG_SQUAD_NAV_FLAG03_ARRIVED        0x04U
#define JFG_SQUAD_ANIM_RULE_WEAPON_SHIFT    15U
#define JFG_SQUAD_ANIM_RULE_WEAPON_MASK     0x7FU
#define JFG_SQUAD_WEAPON_PARAM_COUNT        4

struct JfgSquadActorObj;

/* 40-byte track intersection output struct populated by trackGetIntersect(). */
typedef struct JfgSquadTrackHit {
    OpaquePtr hit_obj;              /* 0x00 */
    Vec3f normal;                   /* 0x04..0x0F */
    Vec3f hit_pos;                  /* 0x10..0x1B */
    f32 hit_dist;                   /* 0x1C */
    u32 surface_flags;              /* 0x20 */
    u8 surface_type;                /* 0x24 */
    u8 hit_flags;                   /* 0x25 */
    u8 ceiling_flag;                /* 0x26 */
    s8 hit_sub_type;                /* 0x27 */
} JfgSquadTrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadTrackHit, normal) == 0x04, "JfgSquadTrackHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadTrackHit, hit_dist) == 0x1C, "JfgSquadTrackHit.hit_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadTrackHit, hit_flags) == 0x25, "JfgSquadTrackHit.hit_flags offset mismatch");
STATIC_ASSERT(sizeof(JfgSquadTrackHit) == 0x28, "JfgSquadTrackHit must be 40 bytes");
#endif

/* Collision bounds descriptor at JfgSquadActorDef::bounds_50. */
typedef struct JfgSquadActorBounds {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    f32 y_offset_0C;                /* 0x0C */
    u8 intersect_mask_10;           /* 0x10 */
    u8 reserved_11[0x03];           /* 0x11..0x13 */
} JfgSquadActorBounds;

STATIC_ASSERT(offsetof(JfgSquadActorBounds, y_offset_0C) == 0x0C, "JfgSquadActorBounds.y_offset_0C mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorBounds, intersect_mask_10) == 0x10, "JfgSquadActorBounds.intersect_mask_10 mismatch");

/* Object definition slice at obj->def_40. */
typedef struct JfgSquadActorDef {
    u8 reserved_00[0x14];           /* 0x00..0x13 */
    u16 flags_14;                   /* 0x14 */
    u8 reserved_16[0x08];           /* 0x16..0x1D */
    s8 has_direct_pos_1E;           /* 0x1E */
    u8 reserved_1F[0x31];           /* 0x1F..0x4F */
    JfgSquadActorBounds *bounds_50; /* 0x50 */
} JfgSquadActorDef;

STATIC_ASSERT(offsetof(JfgSquadActorDef, flags_14) == 0x14, "JfgSquadActorDef.flags_14 mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorDef, has_direct_pos_1E) == 0x1E, "JfgSquadActorDef.has_direct_pos_1E mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorDef, bounds_50) == 0x50, "JfgSquadActorDef.bounds_50 mismatch");

/* Actor hitbox slice at obj->hitbox_4C. */
typedef struct JfgSquadActorHitbox {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 health_06;                  /* 0x06 */
    u8 state_08;                    /* 0x08 */
    u8 reserved_09[0x03];           /* 0x09..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x19];           /* 0x18..0x30 */
    u8 hit_part_id_31;              /* 0x31 */
} JfgSquadActorHitbox;

STATIC_ASSERT(offsetof(JfgSquadActorHitbox, health_06) == 0x06, "JfgSquadActorHitbox.health_06 mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorHitbox, state_08) == 0x08, "JfgSquadActorHitbox.state_08 mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorHitbox, pos) == 0x0C, "JfgSquadActorHitbox.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorHitbox, hit_part_id_31) == 0x31, "JfgSquadActorHitbox.hit_part_id_31 mismatch");

/* Smart navigation runtime slice at runtime->nav_state_B0. */
typedef struct JfgSquadNavState {
    s8 mode_00;                     /* 0x00 */
    u8 wait_timer_01;               /* 0x01 */
    u8 stuck_ticks_02;              /* 0x02 */
    u8 flags_03;                    /* 0x03 */
} JfgSquadNavState;

STATIC_ASSERT(offsetof(JfgSquadNavState, flags_03) == 0x03, "JfgSquadNavState.flags_03 mismatch");

/* 8-byte detachable baddy body-part descriptor at JfgSquadBaddyData::parts. */
typedef struct JfgSquadBaddyPartDef {
    u8 bit_idx;                     /* 0x00 */
    u8 part_id;                     /* 0x01 */
    u8 hit_action;                  /* 0x02 */
    u8 reserved_03[0x03];           /* 0x03..0x05 */
    u8 detach_slot;                 /* 0x06 */
    u8 reserved_07;                 /* 0x07 */
} JfgSquadBaddyPartDef;

STATIC_ASSERT(sizeof(JfgSquadBaddyPartDef) == 8, "JfgSquadBaddyPartDef must be 8 bytes");

/* Baddy configuration block cached in gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgSquadBaddyData {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    u8 flags_24;                    /* 0x24 */
    u8 flags_25;                    /* 0x25 */
    u8 flags_26;                    /* 0x26 */
    s8 flags_27;                    /* 0x27 */
    u8 turn_accel_28;               /* 0x28 */
    u8 part_count_29;               /* 0x29 */
    u8 reserved_2A;                 /* 0x2A */
    u8 behaviour_mode_2B;           /* 0x2B */
    u8 reserved_2C[0x14];           /* 0x2C..0x3F */
    JfgSquadBaddyPartDef parts[1];  /* 0x40.. */
} JfgSquadBaddyData;

STATIC_ASSERT(offsetof(JfgSquadBaddyData, flags_26) == 0x26, "JfgSquadBaddyData.flags_26 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyData, flags_27) == 0x27, "JfgSquadBaddyData.flags_27 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyData, part_count_29) == 0x29, "JfgSquadBaddyData.part_count_29 mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyData, behaviour_mode_2B) == 0x2B, "JfgSquadBaddyData.behaviour_mode_2B mismatch");
STATIC_ASSERT(offsetof(JfgSquadBaddyData, parts) == 0x40, "JfgSquadBaddyData.parts mismatch");

/* Per-squaddie runtime state (gMod003_squadstidyeventlist_bss_17 / obj->state_68). */
typedef struct Wave7ModsAiJfgSquadUnitRuntime {
    u8 flags_00;                    /* 0x00 */
    u8 flags_01;                    /* 0x01 */
    u8 flags_02;                    /* 0x02 */
    u8 flags_03;                    /* 0x03 */
    u8 flags_04;                    /* 0x04 */
    u8 flags_05;                    /* 0x05 */
    u8 flags_06;                    /* 0x06 */
    u8 flags_07;                    /* 0x07 */
    u8 flags_08;                    /* 0x08 */
    u8 reserved_09[0x0F];           /* 0x09..0x17 */
    u8 hit_flags_18;                /* 0x18 */
    u8 reserved_19;                 /* 0x19 */
    u8 mission_id_1A;               /* 0x1A */
    u8 reserved_1B[0x09];           /* 0x1B..0x23 */
    struct JfgSquadActorObj *leader_obj_24;   /* 0x24 */
    struct JfgSquadActorObj *next_squaddie_28; /* 0x28 */
    Vec3f prev_pos_2C;              /* 0x2C..0x37 */
    u8 reserved_38[0x12];           /* 0x38..0x49 */
    u8 fire_inhibit_4A;             /* 0x4A */
    u8 anim_slot_4B;                /* 0x4B */
    u8 reserved_4C[0x0E];           /* 0x4C..0x59 */
    u16 disabled_child_mask_5A;     /* 0x5A */
    u8 reserved_5C[0x08];           /* 0x5C..0x63 */
    struct JfgSquadActorObj *target_obj_64;   /* 0x64 */
    Vec3f aim_pos_68;               /* 0x68..0x73 */
    u8 reserved_74[0x28];           /* 0x74..0x9B */
    s16 look_yaw_9C;                /* 0x9C */
    u8 reserved_9E[0x02];           /* 0x9E..0x9F */
    u16 detached_parts_A0;          /* 0xA0 */
    u16 detached_parts_A2;          /* 0xA2 */
    u8 reserved_A4[0x0C];           /* 0xA4..0xAF */
    JfgSquadNavState *nav_state_B0; /* 0xB0 */
    struct JfgSquadActorObj *muzzle_obj_B4;   /* 0xB4 */
    s32 snd_handle_B8;              /* 0xB8 */
} Wave7ModsAiJfgSquadUnitRuntime;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, flags_08) == 0x08, "JfgSquadUnitRuntime.flags_08 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, hit_flags_18) == 0x18, "JfgSquadUnitRuntime.hit_flags_18 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, mission_id_1A) == 0x1A, "JfgSquadUnitRuntime.mission_id_1A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, leader_obj_24) == 0x24, "JfgSquadUnitRuntime.leader_obj_24 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, next_squaddie_28) == 0x28, "JfgSquadUnitRuntime.next_squaddie_28 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, prev_pos_2C) == 0x2C, "JfgSquadUnitRuntime.prev_pos_2C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, fire_inhibit_4A) == 0x4A, "JfgSquadUnitRuntime.fire_inhibit_4A mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, anim_slot_4B) == 0x4B, "JfgSquadUnitRuntime.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, disabled_child_mask_5A) == 0x5A, "JfgSquadUnitRuntime.disabled_child_mask_5A mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, target_obj_64) == 0x64, "JfgSquadUnitRuntime.target_obj_64 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, aim_pos_68) == 0x68, "JfgSquadUnitRuntime.aim_pos_68 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, look_yaw_9C) == 0x9C, "JfgSquadUnitRuntime.look_yaw_9C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, detached_parts_A0) == 0xA0, "JfgSquadUnitRuntime.detached_parts_A0 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, detached_parts_A2) == 0xA2, "JfgSquadUnitRuntime.detached_parts_A2 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, nav_state_B0) == 0xB0, "JfgSquadUnitRuntime.nav_state_B0 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, muzzle_obj_B4) == 0xB4, "JfgSquadUnitRuntime.muzzle_obj_B4 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadUnitRuntime, snd_handle_B8) == 0xB8, "JfgSquadUnitRuntime.snd_handle_B8 mismatch");
#endif

/* Squadron controller state (gMod003_squadstidyeventlist_bss_19 / leader->state_68). */
typedef struct Wave7ModsAiJfgSquadBaddyCtrl {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    u8 aggro_chance_0C;             /* 0x0C */
    u8 alert_chance_0D;             /* 0x0D */
    u8 reserved_0E[0x11];           /* 0x0E..0x1E */
    u8 sight_range_1F;              /* 0x1F */
    u8 fov_20;                      /* 0x20 */
    u8 reserved_21[0x07];           /* 0x21..0x27 */
    u16 flags_28;                   /* 0x28 */
    u8 reserved_2A[0x02];           /* 0x2A..0x2B */
    u16 baddy_type_2C;              /* 0x2C */
    u8 reserved_2E[0x02];           /* 0x2E..0x2F */
    u8 status_30;                   /* 0x30 */
    u8 reserved_31[0x27];           /* 0x31..0x57 */
    struct JfgSquadActorObj *head_obj_58; /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x34];           /* 0x5C..0x8F */
#else
    u8 reserved_60[0x30];           /* 0x60..0x8F */
#endif
    u8 disguise_seen_90;            /* 0x90 */
    u8 alert_state_91;              /* 0x91 */
} Wave7ModsAiJfgSquadBaddyCtrl;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, aggro_chance_0C) == 0x0C, "JfgSquadBaddyCtrl.aggro_chance_0C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, alert_chance_0D) == 0x0D, "JfgSquadBaddyCtrl.alert_chance_0D mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, sight_range_1F) == 0x1F, "JfgSquadBaddyCtrl.sight_range_1F mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, fov_20) == 0x20, "JfgSquadBaddyCtrl.fov_20 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, flags_28) == 0x28, "JfgSquadBaddyCtrl.flags_28 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, baddy_type_2C) == 0x2C, "JfgSquadBaddyCtrl.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, status_30) == 0x30, "JfgSquadBaddyCtrl.status_30 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, head_obj_58) == 0x58, "JfgSquadBaddyCtrl.head_obj_58 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, disguise_seen_90) == 0x90, "JfgSquadBaddyCtrl.disguise_seen_90 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadBaddyCtrl, alert_state_91) == 0x91, "JfgSquadBaddyCtrl.alert_state_91 mismatch");
#endif

/* Actor / target object instance. */
typedef struct JfgSquadActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale_08;                   /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 reserved_28[0x06];           /* 0x28..0x2D */
    s16 block_id;                   /* 0x2E */
    u8 reserved_30[0x10];           /* 0x30..0x3F */
    JfgSquadActorDef *def_40;       /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x04];           /* 0x44..0x47 */
#endif
    s16 obj_type;                   /* 0x48 */
    s16 model_id;                   /* 0x4A */
    JfgSquadActorHitbox *hitbox_4C; /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];           /* 0x50..0x67 */
#else
    u8 reserved_54[0x14];           /* 0x54..0x67 */
#endif
    OpaquePtr state_68;             /* 0x68 */
} JfgSquadActorObj;

STATIC_ASSERT(offsetof(JfgSquadActorObj, rot_x) == 0x00, "JfgSquadActorObj.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, pos) == 0x0C, "JfgSquadActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, vel) == 0x1C, "JfgSquadActorObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, block_id) == 0x2E, "JfgSquadActorObj.block_id mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, def_40) == 0x40, "JfgSquadActorObj.def_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadActorObj, obj_type) == 0x48, "JfgSquadActorObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, model_id) == 0x4A, "JfgSquadActorObj.model_id mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, hitbox_4C) == 0x4C, "JfgSquadActorObj.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorObj, state_68) == 0x68, "JfgSquadActorObj.state_68 mismatch");
#endif

/* Animation group table entry at gMod003_squadstidyeventlist_data_3. */
typedef struct JfgSquadAnimGroup {
    u16 start_idx;                  /* 0x00 */
    u16 count;                      /* 0x02 */
} JfgSquadAnimGroup;

STATIC_ASSERT(sizeof(JfgSquadAnimGroup) == 4, "JfgSquadAnimGroup must be 4 bytes");

/* Animation rule table entry at gMod003_squadstidyeventlist_data_2. */
typedef struct JfgSquadAnimRule {
    u32 pad_00;                    /* 0x00 */
    u32 flags_04;                   /* 0x04 */
} JfgSquadAnimRule;

STATIC_ASSERT(sizeof(JfgSquadAnimRule) == 8, "JfgSquadAnimRule must be 8 bytes");

/* 24-byte weapon-fire table entry at gMod003_squadstidyeventlist_data_1. */
typedef struct JfgSquadWeaponEntry {
    u8 reserved_00[0x10];           /* 0x00..0x0F */
    u8 child_idx[4];                /* 0x10..0x13 */
    u8 weapon_type[4];              /* 0x14..0x17 */
} JfgSquadWeaponEntry;

STATIC_ASSERT(sizeof(JfgSquadWeaponEntry) == 0x18, "JfgSquadWeaponEntry must be 24 bytes");
STATIC_ASSERT(offsetof(JfgSquadWeaponEntry, weapon_type) == 0x14, "JfgSquadWeaponEntry.weapon_type mismatch");

/* Zero-cast ABI helpers and overlay global accessors. */

static inline s32 jfgSquadF32ToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 jfgSquadBitsToF32(s32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline JfgSquadActorObj *jfgSquadCurrentActor(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline Wave7ModsAiJfgSquadUnitRuntime *jfgSquadCurrentRuntime(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline Wave7ModsAiJfgSquadBaddyCtrl *jfgSquadCurrentCtrl(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgSquadBaddyData *jfgSquadCurrentBaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline JfgSquadActorObj *jfgSquadClosestPlayer(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgSquadGetBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;
    return *slot;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
static inline f32 jfgSquadGetFrameTimeScale(void) {
    f32 scale = 0.0f;
    memcpy(&scale, &gMod003_squadstidyeventlist_bss_15, sizeof(scale));
    return scale;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_7 as s32 instead of u8. */
static inline u8 jfgSquadGetDisableSightCheck(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_7;
    const u8 *flag = raw;
    return *flag;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_6 as s32 instead of u8. */
static inline u8 jfgSquadGetSightOverrideActive(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_6;
    const u8 *flag = raw;
    return *flag;
}

static inline const JfgSquadAnimGroup *jfgSquadAnimGroups(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_3 as s32 instead of JfgSquadAnimGroup[]. */
    const void *raw = &gMod003_squadstidyeventlist_data_3;
    return raw;
}

static inline const JfgSquadAnimRule *jfgSquadAnimRules(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_2 as s32 instead of JfgSquadAnimRule[]. */
    const void *raw = &gMod003_squadstidyeventlist_data_2;
    return raw;
}

static inline const JfgSquadWeaponEntry *jfgSquadWeaponTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_1 as s32 instead of JfgSquadWeaponEntry[]. */
    const void *raw = &gMod003_squadstidyeventlist_data_1;
    return raw;
}

static inline s32 jfgSquadCheckHitsLOS(
    JfgSquadActorObj *squaddie,
    JfgSquadActorObj *target,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    const Vec3f *aim_pos
) {
    /* TODO: game_api.h types hitsCheckLineOfSight arg 0 as f32 * and arg 1 as s32 instead of OpaquePtr. */
    OpaquePtr squaddie_raw = squaddie;
    return hitsCheckLineOfSight(
        (f32 *)squaddie_raw,
        (s32)(intptr_t)target,
        target_x,
        target_y,
        target_z,
        aim_pos->x,
        aim_pos->y,
        aim_pos->z
    );
}

static inline s32 jfgSquadMakeTrackPolylist(
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 *y_offset_ptr,
    s32 flags
) {
    /* TODO: game_api.h types trackMakePolylist arg 0 as f32 instead of s32 count and appends 6 unused args. */
    return trackMakePolylist(1.0f, start_pos, end_pos, y_offset_ptr, flags, 0, NULL, 0, 0, 0, 0, 0, 0);
}

static inline OpaquePtr jfgSquadTrackGetIntersect(
    JfgSquadActorObj *squaddie,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 y_offset,
    u16 mask,
    JfgSquadTrackHit *hit_out
) {
    /* TODO: game_api.h types trackGetIntersect arg 0 and return as s32 instead of OpaquePtr. */
    return (OpaquePtr)(intptr_t)trackGetIntersect(
        (s32)(intptr_t)squaddie,
        start_pos,
        end_pos,
        y_offset,
        mask,
        hit_out
    );
}

static inline s32 jfgSquadPlaySfxXYZ(u16 sfx_id, const Vec3f *pos, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x/z. */
    return amSndPlayXYZ(sfx_id, jfgSquadF32ToBits(pos->x), pos->y, jfgSquadF32ToBits(pos->z), priority, handle_out);
}

static inline void jfgSquadSetSfxVolXYZ(s32 handle, s32 vol) {
    amSndSetVolXYZ((OpaquePtr)(intptr_t)handle, vol);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B21_H */
