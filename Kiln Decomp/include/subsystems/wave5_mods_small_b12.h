#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B12_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 *   - src/game/modules/minigames/mod_minigames_1.c
 *   - src/game/modules/minigames/mod_minigames_1_helpers.c
 * (batch wave5_mods_small_b12).
 */

#define JFG_RACECHECK_TABLE_SIZE        256
#define JFG_RACECHECK_OBJ_TYPE          0x79
#define JFG_RACE_PICKUP_MARKER_MODEL    0x274
#define JFG_RACE_LANE_COUNT             4
#define JFG_SPRINT_MAX_PLAYERS          4
#define JFG_SPRINT_MAX_BOOSTS           100

#define JFG_SPRINT_WEAPON_NONE          0
#define JFG_SPRINT_WEAPON_OIL           1
#define JFG_SPRINT_WEAPON_BOMB          2

#define JFG_SPRINT_OBJ_OIL_SINGLE       0x1FB
#define JFG_SPRINT_OBJ_OIL_MULTI        0x278
#define JFG_SPRINT_OBJ_BOMB             0x279
#define JFG_SPRINT_HAZARD_SCALE_OIL     0x258
#define JFG_SPRINT_HAZARD_SCALE_BOMB    0x1E0

#define JFG_SPRINT_SFX_BOMB_DROP        0x215U
#define JFG_SPRINT_SFX_OIL_DROP         0x216U
#define JFG_SPRINT_SFX_OIL_HIT          0x21CU
#define JFG_SPRINT_SFX_PRIORITY         4U

#define JFG_SPRINT_COUNTDOWN_LIMIT      0x78
#define JFG_SPRINT_COUNTDOWN_SINGLE     0x168
#define JFG_SPRINT_COUNTDOWN_MULTI      0x294

#define JFG_SPRINT_BTN_FIRE             0x2000
#define JFG_SPRINT_BTN_BOOST            0x8000

#define JFG_SPRINT_DEFAULT_DIST         32768.0f
#define JFG_SPRINT_OIL_RUMBLE_POWER     0.2f

/* 2D XZ target waypoint for an AI racing lane inside JfgRacecheckState. */
typedef struct JfgRaceLaneTarget {
    f32 x;  /* 0x00 */
    f32 z;  /* 0x04 */
} JfgRaceLaneTarget;

STATIC_ASSERT(sizeof(JfgRaceLaneTarget) == 0x08, "JfgRaceLaneTarget must be 8 bytes");

/* Setup record passed to racecheckInit. */
typedef struct JfgRacecheckSetup {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u8 index;               /* 0x0A */
    u8 speed_units;         /* 0x0B */
    u8 yaw_units;           /* 0x0C */
    u8 radius_units;        /* 0x0D */
    s8 lane_offsets[4];     /* 0x0E..0x11 */
    u8 checkpoint_idx_12;            /* 0x12 */
    u8 allow_lane_switch;   /* 0x13 */
} JfgRacecheckSetup;

STATIC_ASSERT(offsetof(JfgRacecheckSetup, index) == 0x0A, "JfgRacecheckSetup.index offset mismatch");
STATIC_ASSERT(offsetof(JfgRacecheckSetup, lane_offsets) == 0x0E, "JfgRacecheckSetup.lane_offsets offset mismatch");
STATIC_ASSERT(offsetof(JfgRacecheckSetup, allow_lane_switch) == 0x13, "JfgRacecheckSetup.allow_lane_switch offset mismatch");

/* Race checkpoint plane and AI lane targets stored at obj->state_ptr (+0x68). */
typedef struct JfgRacecheckState {
    u8 index;                   /* 0x00 */
    u8 checkpoint_idx_01;                /* 0x01 */
    u8 allow_lane_switch;       /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s32 reserved_04;            /* 0x04 */
    f32 speed_scale;            /* 0x08 */
    f32 radius_sq;              /* 0x0C */
    Vec3f plane_normal;         /* 0x10..0x1B */
    f32 plane_d;                /* 0x1C */
    JfgRaceLaneTarget lane_targets[JFG_RACE_LANE_COUNT]; /* 0x20..0x3F */
} JfgRacecheckState;

STATIC_ASSERT(sizeof(JfgRacecheckState) == 0x40, "JfgRacecheckState must be 64 bytes");
STATIC_ASSERT(offsetof(JfgRacecheckState, speed_scale) == 0x08, "JfgRacecheckState.speed_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgRacecheckState, radius_sq) == 0x0C, "JfgRacecheckState.radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgRacecheckState, plane_normal) == 0x10, "JfgRacecheckState.plane_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgRacecheckState, plane_d) == 0x1C, "JfgRacecheckState.plane_d offset mismatch");
STATIC_ASSERT(offsetof(JfgRacecheckState, lane_targets) == 0x20, "JfgRacecheckState.lane_targets offset mismatch");

/* Sprint racer player object runtime state slice stored at player->state_ptr (+0x68). */
typedef struct JfgSprintPlayerState {
    s8 player_id;               /* 0x000 */
    u8 reserved_001[0x11B];     /* 0x001..0x11B */
    s16 base_angle;             /* 0x11C */
    u8 reserved_11E[0x1E];      /* 0x11E..0x13B */
    s16 spin_angle;             /* 0x13C */
    s8 spin_state;              /* 0x13E */
    u8 reserved_13F[0x437];     /* 0x13F..0x575 */
    s8 oil_timer;               /* 0x576 */
    u8 reserved_577[0x69];      /* 0x577..0x5DF */
    s32 sfx_handle_hit;         /* 0x5E0 */
    s32 reserved_5E4;           /* 0x5E4 */
    s32 sfx_handle_voice;       /* 0x5E8 */
} JfgSprintPlayerState;

STATIC_ASSERT(offsetof(JfgSprintPlayerState, base_angle) == 0x11C, "JfgSprintPlayerState.base_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintPlayerState, spin_angle) == 0x13C, "JfgSprintPlayerState.spin_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintPlayerState, spin_state) == 0x13E, "JfgSprintPlayerState.spin_state offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintPlayerState, oil_timer) == 0x576, "JfgSprintPlayerState.oil_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintPlayerState, sfx_handle_hit) == 0x5E0, "JfgSprintPlayerState.sfx_handle_hit offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintPlayerState, sfx_handle_voice) == 0x5E8, "JfgSprintPlayerState.sfx_handle_voice offset mismatch");

/* Object header slice shared by race checkpoints, players, and hazards. */
typedef struct JfgRaceObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    s32 owner_obj_3C;               /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    u8 reserved_4C[0x1C];       /* 0x4C..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
} JfgRaceObject;

STATIC_ASSERT(offsetof(JfgRaceObject, scale) == 0x08, "JfgRaceObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObject, pos) == 0x0C, "JfgRaceObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObject, owner_obj_3C) == 0x3C, "JfgRaceObject.owner_obj_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObject, obj_type) == 0x48, "JfgRaceObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObject, model_id) == 0x4A, "JfgRaceObject.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgRaceObject, state_ptr) == 0x68, "JfgRaceObject.state_ptr offset mismatch");

/* 40-byte per-racer progress and AI state record at gMod031_sprintinit_bss_10. */
typedef struct JfgSprintRacerState {
    OpaquePtr prev_check;       /* 0x00 */
    OpaquePtr next_check;       /* 0x04 */
    s32 lap;                    /* 0x08 */
    s32 checkpoint_idx;         /* 0x0C */
    f32 next_check_dist;        /* 0x10 */
    u8 wrong_way_lap;           /* 0x14 */
    u8 is_ai;                   /* 0x15 */
    s8 ai_skill;                /* 0x16 */
    u8 ai_lane;                 /* 0x17 */
    u8 rank;                    /* 0x18 */
    u8 boost_count;             /* 0x19 */
    u8 weapon_type;             /* 0x1A */
    s8 boost_cooldown;          /* 0x1B */
    s16 rank_timer;             /* 0x1C */
    u8 finished;                /* 0x1E */
    u8 reserved_1F;             /* 0x1F */
    s32 reserved_20;            /* 0x20 */
    s32 stuck_timer;            /* 0x24 */
} JfgSprintRacerState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSprintRacerState) == 0x28, "JfgSprintRacerState must be 40 bytes");
STATIC_ASSERT(offsetof(JfgSprintRacerState, next_check_dist) == 0x10, "JfgSprintRacerState.next_check_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintRacerState, is_ai) == 0x15, "JfgSprintRacerState.is_ai offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintRacerState, boost_count) == 0x19, "JfgSprintRacerState.boost_count offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintRacerState, weapon_type) == 0x1A, "JfgSprintRacerState.weapon_type offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintRacerState, boost_cooldown) == 0x1B, "JfgSprintRacerState.boost_cooldown offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintRacerState, stuck_timer) == 0x24, "JfgSprintRacerState.stuck_timer offset mismatch");
#endif

/* Stack setup descriptor passed to objSetupObject by sprintPlayerFire. */
typedef struct JfgSprintHazardSetup {
    s16 type_id;                /* 0x00 */
    u16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 scale_param;            /* 0x0A */
    OpaquePtr owner_obj;        /* 0x0C */
} JfgSprintHazardSetup;

STATIC_ASSERT(offsetof(JfgSprintHazardSetup, pos_x) == 0x04, "JfgSprintHazardSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintHazardSetup, scale_param) == 0x0A, "JfgSprintHazardSetup.scale_param offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSprintHazardSetup, owner_obj) == 0x0C, "JfgSprintHazardSetup.owner_obj offset mismatch");
#endif

/* Character voice SFX min/max range entry at gMod031_sprintinit_data_23. */
typedef struct JfgSprintVoiceRange {
    s16 min_sfx;                /* 0x00 */
    s16 max_sfx;                /* 0x02 */
} JfgSprintVoiceRange;

STATIC_ASSERT(sizeof(JfgSprintVoiceRange) == 4, "JfgSprintVoiceRange must be 4 bytes");

/* Height point record returned by trackGetHeights. */
typedef struct JfgTrackHeightPoint {
    f32 y;                      /* 0x00 */
} JfgTrackHeightPoint;

/* Zero-cast ABI and overlay-table adapters matching game_api.h signatures. */

static inline JfgSprintRacerState *jfgSprintRacers(void) {
    return (JfgSprintRacerState *)(void *)&gMod031_sprintinit_bss_10;
}

static inline JfgRaceObject **jfgRacecheckTable(void) {
    return (JfgRaceObject **)(void *)&gMod031_sprintinit_bss_3;
}

static inline JfgRaceObject **jfgPickupMarkerTable(void) {
    return (JfgRaceObject **)(void *)&gMod031_sprintinit_bss_5;
}

static inline JfgSprintVoiceRange jfgSprintVoiceRangeAt(u8 character_idx) {
    const JfgSprintVoiceRange *table = (const JfgSprintVoiceRange *)(const void *)&gMod031_sprintinit_data_23;
    return table[character_idx];
}

static inline JfgRaceObject **jfgSprintGetObjList(s32 *out_start, s32 *out_end) {
    return (JfgRaceObject **)(void *)objGetObjList(out_start, out_end);
}

static inline s32 jfgSprintObjListWord(JfgRaceObject **obj_list) {
    return (s32)(intptr_t)obj_list;
}

static inline JfgRaceObject **jfgSprintGetPlayerList(s32 *out_count) {
    return (JfgRaceObject **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline JfgRaceObject *jfgSprintGetPlayerByNo(s32 player_idx) {
    return (JfgRaceObject *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgRaceObject *jfgSprintSetupObject(JfgSprintHazardSetup *setup) {
    return (JfgRaceObject *)(void *)objSetupObject((s16 *)(void *)setup, 1);
}

static inline s32 jfgSprintTrackGetHeights(f32 x, f32 z, JfgTrackHeightPoint ***out_pts) {
    return trackGetHeights(x, z, 0, (BytePtr *)(void *)out_pts);
}

static inline s32 jfgSprintF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgSprintAmSndPlayXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgSprintF32Bits(pos.x), pos.y, jfgSprintF32Bits(pos.z), flags, handle_out);
}

static inline void jfgSprintFontPrintXY(s32 dl_cursor, s32 x, s32 y, s32 text_ptr) {
    /* TODO: binary passes 5th arg align_mode to fontPrintXY; game_api.h types fontPrintXY(s16, s32, s32, s32). */
    fontPrintXY((s16)dl_cursor, x, y, text_ptr);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B12_H */
