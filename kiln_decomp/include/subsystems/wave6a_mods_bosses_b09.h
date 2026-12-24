#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B09_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B09_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_5_ops.c and
 * src/game/modules/bosses/mod_bosses_6.c (batch wave6a_mods_bosses_b09).
 */

/* Mizar boss object types, animation IDs, sound IDs, and tuning constants. */
#define JFG_MIZAR_OBJ_TYPE_BOSS        0x1A3
#define JFG_MIZAR_OBJ_TYPE_EXPLOSION   0x13B
#define JFG_MIZAR_OBJ_TYPE_FAN_SHOT    0x14A
#define JFG_MIZAR_OBJ_TYPE_BEAM        0x252
#define JFG_MIZAR_OBJ_TYPE_ORB         0x30E
#define JFG_MIZAR_OBJ_TYPE_SHOCKWAVE   0x313

#define JFG_MIZAR_SND_DEATH_BOOM       0x1CC
#define JFG_MIZAR_SND_ORB_FIRE         0x1D0

#define JFG_MIZAR_ANIM_SPAWN           0x0D
#define JFG_MIZAR_ANIM_RISE            0x0E
#define JFG_MIZAR_ANIM_BEAM_AIM        0x0F
#define JFG_MIZAR_ANIM_BEAM_END        0x11
#define JFG_MIZAR_ANIM_DEATH           0x13
#define JFG_MIZAR_ANIM_SLAM_A          0x14
#define JFG_MIZAR_ANIM_SLAM_B          0x16
#define JFG_MIZAR_ANIM_ORB_AIM_P1      0x1A
#define JFG_MIZAR_ANIM_ORB_END_P1      0x1C
#define JFG_MIZAR_ANIM_POUND_INIT      0x27
#define JFG_MIZAR_ANIM_BEAM_P2_START   0x28
#define JFG_MIZAR_ANIM_BEAM_P2_END     0x2A
#define JFG_MIZAR_ANIM_ORB_P2_START    0x2B
#define JFG_MIZAR_ANIM_ORB_P2_END      0x2D

#define JFG_MIZAR_PLAYER_ACT_SPECIAL   0x2A
#define JFG_MIZAR_FLAG_CUTSCENE_LOCK   0x200
#define JFG_MIZAR_HALF_TURN            0x8000
#define JFG_MIZAR_QUARTER_TURN         0x4000
#define JFG_MIZAR_FAN_STEP_ANGLE       0x1554
#define JFG_MIZAR_FAN_COUNT            7
#define JFG_MIZAR_DEATH_SPAWN_COUNT    4
#define JFG_MIZAR_BASE_TIMER           0x64
#define JFG_MIZAR_IDLE_TIMER           0xFF
#define JFG_MIZAR_SPEED_TIMER_SCALE    7.75f
#define JFG_MIZAR_JAW_OPEN_ANGLE       0x3300
#define JFG_MIZAR_CHARGE_READY_LEVEL   0xE6
#define JFG_MIZAR_FRAME_RATE_HZ        60.0f
#define JFG_MIZAR_SHAKE_AMP_SMALL      2.0f
#define JFG_MIZAR_SHAKE_FRAMES_SHORT   0xF
#define JFG_MIZAR_DEATH_ROT_Y          (-0x4000)
#define JFG_MIZAR_DEATH_ROT_Z          0x1E
#define JFG_MIZAR_DEATH_SCALE          0.5f

/* 20-byte object setup descriptor for standard explosions (type 0x13B). */
typedef struct Wave6aModsBossesJfgMizarObjSetup {
    s16 type_id;                /* 0x00 */
    s8 flags_02;                /* 0x02 */
    s8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    f32 scale;                  /* 0x10 */
} Wave6aModsBossesJfgMizarObjSetup;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarObjSetup) == 0x14, "JfgMizarObjSetup must be 20 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjSetup, pos_x) == 0x04, "JfgMizarObjSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjSetup, scale) == 0x10, "JfgMizarObjSetup.scale offset mismatch");

/* 20-byte shockwave ring setup descriptor (type 0x313). */
typedef struct JfgMizarShockwaveSetup {
    s16 type_id;                /* 0x00 */
    s8 flags_02;                /* 0x02 */
    s8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 radius_param;           /* 0x0A */
    f32 scale_a;                /* 0x0C */
    f32 scale_b;                /* 0x10 */
} JfgMizarShockwaveSetup;

STATIC_ASSERT(sizeof(JfgMizarShockwaveSetup) == 0x14, "JfgMizarShockwaveSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgMizarShockwaveSetup, scale_a) == 0x0C, "JfgMizarShockwaveSetup.scale_a offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarShockwaveSetup, scale_b) == 0x10, "JfgMizarShockwaveSetup.scale_b offset mismatch");

/* 36-byte fan projectile setup descriptor (type 0x14A). */
typedef struct JfgMizarFanShotSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 param_0C;               /* 0x0C */
    s16 param_0E;               /* 0x0E */
    f32 param_10;               /* 0x10 */
    f32 speed;                  /* 0x14 */
    f32 param_18;               /* 0x18 */
    s8 param_1C;                /* 0x1C */
    u8 reserved_1D[3];          /* 0x1D..0x1F */
    s32 param_20;               /* 0x20 */
} JfgMizarFanShotSetup;

STATIC_ASSERT(sizeof(JfgMizarFanShotSetup) == 0x24, "JfgMizarFanShotSetup must be 36 bytes");
STATIC_ASSERT(offsetof(JfgMizarFanShotSetup, param_10) == 0x10, "JfgMizarFanShotSetup.param_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFanShotSetup, param_1C) == 0x1C, "JfgMizarFanShotSetup.param_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFanShotSetup, param_20) == 0x20, "JfgMizarFanShotSetup.param_20 offset mismatch");

/* 36-byte laser beam segment setup descriptor (type 0x252). */
typedef struct JfgMizarBeamSetup {
    s16 type_id;                /* 0x00 */
    s8 flags_02;                /* 0x02 */
    s8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0A;               /* 0x0A */
    f32 step_dist;              /* 0x0C */
    f32 dir_x;                  /* 0x10 */
    f32 dir_y;                  /* 0x14 */
    f32 dir_z;                  /* 0x18 */
    f32 remaining_dist;         /* 0x1C */
    OpaquePtr owner_obj;        /* 0x20 */
} JfgMizarBeamSetup;

STATIC_ASSERT(offsetof(JfgMizarBeamSetup, step_dist) == 0x0C, "JfgMizarBeamSetup.step_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamSetup, remaining_dist) == 0x1C, "JfgMizarBeamSetup.remaining_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarBeamSetup, owner_obj) == 0x20, "JfgMizarBeamSetup.owner_obj offset mismatch");

/* 28-byte homing orb setup descriptor (type 0x30E). */
typedef struct JfgMizarOrbSetup {
    s16 type_id;                /* 0x00 */
    s8 flags_02;                /* 0x02 */
    s8 flags_03;                /* 0x03 */
    s16 src_x;                  /* 0x04 */
    s16 src_y;                  /* 0x06 */
    s16 src_z;                  /* 0x08 */
    s16 dst_x;                  /* 0x0A */
    s16 dst_y;                  /* 0x0C */
    s16 dst_z;                  /* 0x0E */
    f32 speed;                  /* 0x10 */
    OpaquePtr owner_obj;        /* 0x14 */
    Vec3f *origin_ptr;          /* 0x18 */
} JfgMizarOrbSetup;

STATIC_ASSERT(offsetof(JfgMizarOrbSetup, speed) == 0x10, "JfgMizarOrbSetup.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarOrbSetup, owner_obj) == 0x14, "JfgMizarOrbSetup.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarOrbSetup, origin_ptr) == 0x18, "JfgMizarOrbSetup.origin_ptr offset mismatch");
#endif

/* Visibility / alpha state record at obj->vis_50. */
typedef struct Wave6aModsBossesJfgMizarVisState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    s8 alpha_0C;                /* 0x0C */
} Wave6aModsBossesJfgMizarVisState;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarVisState, alpha_0C) == 0x0C, "JfgMizarVisState.alpha_0C offset mismatch");

/* Animation bounding box record at anim_data->bounds_34. */
typedef struct JfgMizarAnimBounds {
    u8 reserved_00[0x38];       /* 0x00..0x37 */
    f32 offset_y_38;            /* 0x38 */
} JfgMizarAnimBounds;

STATIC_ASSERT(offsetof(JfgMizarAnimBounds, offset_y_38) == 0x38, "JfgMizarAnimBounds.offset_y_38 offset mismatch");

/* Model animation header passed as anim_data to step_36. */
typedef struct JfgMizarAnimData {
    u8 reserved_00[0x34];       /* 0x00..0x33 */
    JfgMizarAnimBounds *bounds_34; /* 0x34 */
} JfgMizarAnimData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarAnimData, bounds_34) == 0x34, "JfgMizarAnimData.bounds_34 offset mismatch");
#endif

/* Animation controller instance passed as model_inst to steps 35, 37, 38, 39, 40. */
typedef struct Wave6aModsBossesJfgMizarAnimObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    Vec3f *anim_base_68;        /* 0x68 */
    Vec3f *anim_mats_6C;        /* 0x6C */
} Wave6aModsBossesJfgMizarAnimObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarAnimObj, anim_base_68) == 0x68, "JfgMizarAnimObj.anim_base_68 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarAnimObj, anim_mats_6C) == 0x6C, "JfgMizarAnimObj.anim_mats_6C offset mismatch");
#endif

/* Charge / glow progress block at state->charge_state_84. */
typedef struct JfgMizarChargeState {
    u8 reserved_00[0x0B];       /* 0x00..0x0A */
    u8 level_0B;                /* 0x0B */
} JfgMizarChargeState;

STATIC_ASSERT(offsetof(JfgMizarChargeState, level_0B) == 0x0B, "JfgMizarChargeState.level_0B offset mismatch");

/* Player state fields read by Mizar boss logic. */
typedef struct Wave6aModsBossesJfgMizarPlayerStateV2 {
    u8 reserved_00[0x568];      /* 0x00..0x567 */
    u8 action_568;              /* 0x568 */
} Wave6aModsBossesJfgMizarPlayerStateV2;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarPlayerStateV2, action_568) == 0x568, "JfgMizarPlayerState.action_568 offset mismatch");

/* Main Mizar boss state structure (at mizar_obj->state). */
typedef struct Wave6aModsBossesJfgMizarStateV5 {
    Vec3f pos;                  /* 0x00..0x0B */
    s16 yaw_0C;                 /* 0x0C */
    u8 alpha_0E;                /* 0x0E */
    u8 variant_0F;              /* 0x0F */
    f32 timer_10;               /* 0x10 */
    s32 phase_counter_14;       /* 0x14 */
    f32 timer_18;               /* 0x18 */
    s32 trigger_mask_1C;        /* 0x1C */
    f32 speed_20;               /* 0x20 */
    f32 dir_x_24;               /* 0x24 */
    f32 dir_z_28;               /* 0x28 */
    f32 vel_x_2C;               /* 0x2C */
    f32 vel_z_30;               /* 0x30 */
    f32 move_speed_34;          /* 0x34 */
    f32 vel_y_38;               /* 0x38 */
    f32 timer_3C;               /* 0x3C */
    f32 target_dist_40;         /* 0x40 */
    f32 vel_offset_44;          /* 0x44 */
    s32 flags_48;               /* 0x48 */
    s32 anim_events_4C;         /* 0x4C */
    s32 action_flags_50;        /* 0x50 */
    s16 phase_flag_54;                /* 0x54 */
    u8 reserved_56[0x0A];       /* 0x56..0x5F */
    u16 flags_60;               /* 0x60 */
    u8 reserved_62[0x1C];       /* 0x62..0x7D */
    s16 jaw_angle_7E;           /* 0x7E */
    s16 state_timer_80;         /* 0x80 */
    s8 jaw_flap_active_82;      /* 0x82 */
    s8 jaw_flap_phase_83;       /* 0x83 */
    JfgMizarChargeState *charge_state_84; /* 0x84 */
    s16 attack_phase_88;                /* 0x88 */
    u8 reserved_8A[0x0C];       /* 0x8A..0x95 */
    s16 tilt_roll_96;           /* 0x96 */
    s16 tilt_pitch_98;          /* 0x98 */
    s16 rot_y_9A;               /* 0x9A */
    u8 reserved_9C[0x02];       /* 0x9C..0x9D */
    s16 target_rot_y_9E;        /* 0x9E */
    u8 reserved_A0[0x08];       /* 0xA0..0xA7 */
    s16 sub_state_A8;           /* 0xA8 */
    s16 main_state_AA;          /* 0xAA */
    s16 move_state_AC;          /* 0xAC */
    s16 attack_mode_AE;         /* 0xAE */
    s16 step_B0;                /* 0xB0 */
    u8 reserved_B2[0x02];       /* 0xB2..0xB3 */
    s16 sub_phase_B4;                /* 0xB4 */
    s16 reserved_B6;            /* 0xB6 */
    s16 hit_flag_B8;            /* 0xB8 */
    s16 side_BA;                /* 0xBA */
    s16 flags_BC;               /* 0xBC */
    s16 shot_count_BE;                /* 0xBE */
    f32 back_dir_x_C0;          /* 0xC0 */
    f32 back_dir_z_C4;          /* 0xC4 */
} Wave6aModsBossesJfgMizarStateV5;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, timer_10) == 0x10, "JfgMizarState.timer_10 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, vel_y_38) == 0x38, "JfgMizarState.vel_y_38 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, flags_48) == 0x48, "JfgMizarState.flags_48 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, jaw_angle_7E) == 0x7E, "JfgMizarState.jaw_angle_7E offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, jaw_flap_phase_83) == 0x83, "JfgMizarState.jaw_flap_phase_83 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, charge_state_84) == 0x84, "JfgMizarState.charge_state_84 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, tilt_roll_96) == 0x96, "JfgMizarState.tilt_roll_96 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV5, back_dir_z_C4) == 0xC4, "JfgMizarState.back_dir_z_C4 offset mismatch");
#endif

/* Mizar/level object layout matching JfgObject offsets. */
typedef struct Wave6aModsBossesJfgMizarObjV3 {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
    f32 vel_y;                  /* 0x20 */
    u8 reserved_24[0x17];       /* 0x24..0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr sub_data;         /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    OpaquePtr mesh_ptr;         /* 0x4C */
    Wave6aModsBossesJfgMizarVisState *vis_50;   /* 0x50 */
    u8 reserved_54[0x14];       /* 0x54..0x67 */
    OpaquePtr state;            /* 0x68 */
} Wave6aModsBossesJfgMizarObjV3;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, pos) == 0x0C, "JfgMizarObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, vel_y) == 0x20, "JfgMizarObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, anim_id) == 0x3B, "JfgMizarObj.anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, sub_data) == 0x3C, "JfgMizarObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, obj_type) == 0x48, "JfgMizarObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, vis_50) == 0x50, "JfgMizarObj.vis_50 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV3, state) == 0x68, "JfgMizarObj.state offset mismatch");
#endif

/* 12-byte part definition entry in gMod068_mizarinit_data_15. */
typedef struct Wave6aModsBossesJfgMizarPartDef {
    s16 waypt_idx;              /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 start_bone;             /* 0x04 */
    s16 end_bone;               /* 0x06 */
    s16 init_param;             /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
} Wave6aModsBossesJfgMizarPartDef;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarPartDef) == 0x0C, "JfgMizarPartDef must be 12 bytes");

/* Zero-cast ABI helpers for mod_bosses_5_ops.c and mod_bosses_6.c. */
static inline Wave6aModsBossesJfgMizarObjV3 *jfgMizarObjFromOpaque(OpaquePtr raw) {
    return (Wave6aModsBossesJfgMizarObjV3 *)raw;
}

static inline Wave6aModsBossesJfgMizarObjV3 *jfgMizarObjFromBytes(BytePtr raw) {
    return (Wave6aModsBossesJfgMizarObjV3 *)(void *)raw;
}

static inline Wave6aModsBossesJfgMizarObjV3 *jfgMizarObjFromWord(s32 raw_word) {
    return (Wave6aModsBossesJfgMizarObjV3 *)(uintptr_t)(u32)raw_word;
}

static inline s16 *jfgMizarSetupAsS16(void *setup) {
    return (s16 *)setup;
}

static inline const Wave6aModsBossesJfgMizarPartDef *jfgMizarPartDefs(const s32 *base) {
    return (const Wave6aModsBossesJfgMizarPartDef *)(const void *)base;
}

static inline Vec3f *jfgMizarVec3Array(s32 *base) {
    return (Vec3f *)(void *)base;
}

static inline s16 *jfgMizarGetAnimCmdCursor(void) {
    return (s16 *)gMod068_mizarinit_bss_1;
}

static inline void jfgMizarSetAnimCmdCursor(s16 *cursor) {
    gMod068_mizarinit_bss_1 = cursor;
}

static inline s32 jfgMizarTicksFromOpaque(OpaquePtr raw) {
    return (s32)(intptr_t)raw;
}

static inline s32 jfgMizarFloatBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 jfgMizarRodataNextF32(const f32 *base) {
    return base[1];
}

/* Shared helper: spawn a shockwave ring (0x313) and 7-way projectile fan (0x14A). */
static inline void jfgMizarSpawnShockwaveAndFan(
    f32 center_x,
    f32 center_y,
    f32 center_z,
    s16 base_yaw,
    f32 shockwave_scale_a,
    f32 shockwave_scale_b,
    f32 fan_radius,
    f32 fan_speed,
    f32 fan_param10,
    f32 fan_param18
) {
    JfgMizarShockwaveSetup shockwave_setup;
    JfgMizarFanShotSetup fan_setup;
    Wave6aModsBossesJfgMizarObjV3 *spawned;
    s32 center_y_int = (s32)center_y;
    s16 angle = (s16)(base_yaw - JFG_MIZAR_QUARTER_TURN);
    s32 i;

    memset(&shockwave_setup, 0, sizeof(shockwave_setup));
    shockwave_setup.type_id = JFG_MIZAR_OBJ_TYPE_SHOCKWAVE;
    shockwave_setup.flags_02 = 0x14;
    shockwave_setup.flags_03 = 0;
    shockwave_setup.pos_x = (s16)(s32)center_x;
    shockwave_setup.pos_y = (s16)center_y_int;
    shockwave_setup.pos_z = (s16)(s32)center_z;
    shockwave_setup.radius_param = 0x200;
    shockwave_setup.scale_a = shockwave_scale_a;
    shockwave_setup.scale_b = shockwave_scale_b;

    spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&shockwave_setup), 1));
    if (spawned != NULL) {
        spawned->sub_data = NULL;
    }

    memset(&fan_setup, 0, sizeof(fan_setup));
    fan_setup.type_id = JFG_MIZAR_OBJ_TYPE_FAN_SHOT;
    fan_setup.pos_y = (s16)(center_y_int + 0xF);
    fan_setup.param_0C = 0x2000;
    fan_setup.param_0E = 0x3C;
    fan_setup.param_10 = fan_param10;
    fan_setup.speed = fan_speed;
    fan_setup.param_18 = fan_param18;
    fan_setup.param_1C = 0x64;
    fan_setup.param_20 = 0;

    for (i = 0; i < JFG_MIZAR_FAN_COUNT; i += 1) {
        f32 offset_x = Sinf((u32)(s32)angle) * fan_radius;
        f32 offset_z = Cosf((s32)angle) * fan_radius;

        fan_setup.pos_x = (s16)(s32)(center_x - offset_x);
        fan_setup.pos_z = (s16)(s32)(center_z - offset_z);
        fan_setup.rot_x = angle;
        spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&fan_setup), 1));
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }
        angle = (s16)(angle + JFG_MIZAR_FAN_STEP_ANGLE);
    }
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B09_H */
