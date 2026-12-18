#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B19_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B19_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_3_ext.c and
 * src/game/modules/objects/mod_objects_3_extra.c (batch wave8_mods_objects_b19).
 */

/* Input button bitmasks (controlKeys / controlDkeys). */
#define JFG_GIRL_KEY_AIM                    0x0010

/* Girl control mode / weapon state values stored in ctrl->weapon_mode_568. */
#define JFG_GIRL_MODE_GROUND                0U
#define JFG_GIRL_MODE_CROUCH                1U
#define JFG_GIRL_MODE_CRAWL                 2U
#define JFG_GIRL_MODE_AIR                   3U
#define JFG_GIRL_MODE_AIM_ALT               5U
#define JFG_GIRL_MODE_AIM                   0x0BU

/* Animation command IDs passed to girlcontrol_step_16(). */
#define JFG_GIRL_ANIM_CROUCH_IDLE           4
#define JFG_GIRL_ANIM_STAND_JUMP            5
#define JFG_GIRL_ANIM_RUN_JUMP              6
#define JFG_GIRL_ANIM_BACK_JUMP             7
#define JFG_GIRL_ANIM_STAND_FROM_CRAWL      8
#define JFG_GIRL_ANIM_CROUCH_STOP           0x0D
#define JFG_GIRL_ANIM_GET_UP                0x0E
#define JFG_GIRL_ANIM_TURN_OR_BRAKE         0x0F
#define JFG_GIRL_ANIM_CRAWL_IDLE            0x17
#define JFG_GIRL_ANIM_FALL                  0x19
#define JFG_GIRL_ANIM_HARD_LAND             0x1A
#define JFG_GIRL_ANIM_JETPACK_START         0x2E

/* Object animation state IDs checked in obj->anim_id_3B. */
#define JFG_GIRL_OBJ_ANIM_CROUCH            0x0B
#define JFG_GIRL_OBJ_ANIM_ROLL_A            0x16
#define JFG_GIRL_OBJ_ANIM_FALL              0x19
#define JFG_GIRL_OBJ_ANIM_LAND              0x1A
#define JFG_GIRL_OBJ_ANIM_ROLL_B            0x31
#define JFG_GIRL_OBJ_ANIM_CROUCH_ALT        0x32

/* Character slot IDs in ctrl->char_slot. */
#define JFG_GIRL_CHAR_JUNO                  0
#define JFG_GIRL_CHAR_JETPACK_VELA          4

/* Movement, ceiling probe, and aiming thresholds. */
#define JFG_GIRL_WALK_BACK_STOP_YAW         ((s16)0x5000)
#define JFG_GIRL_WALK_BACK_START_YAW        ((s16)0x6800)
#define JFG_GIRL_HALF_TURN_START_YAW        ((s16)0x6AAA)
#define JFG_GIRL_HALF_TURN_STOP_YAW         ((s16)0x038E)
#define JFG_GIRL_ANGLE_HALF_TURN            0x8000U

#define JFG_GIRL_CEIL_HEIGHT                52.0f
#define JFG_GIRL_CEIL_RADIUS                13.0f
#define JFG_GIRL_WALK_FWD_MAX_SPEED         5.0f
#define JFG_GIRL_WALK_BACK_MAX_SPEED        3.0f
#define JFG_GIRL_CRAWL_MAX_SPEED            1.25f
#define JFG_GIRL_RUN_JUMP_SPEED_MIN         1.25f
#define JFG_GIRL_ROLL_SPEED_MIN             2.0f
#define JFG_GIRL_LEAN_SPEED_MAX             3.0f
#define JFG_GIRL_BRAKE_ACCEL_THRESH         (-0.5f)
#define JFG_GIRL_JUMP_VEL_HIGH              10.0f
#define JFG_GIRL_JUMP_VEL_BASE              6.0f
#define JFG_GIRL_JUMP_HOLD_MAX_FRAMES       0x18U
#define JFG_GIRL_FALL_DIST_LAND             120.0f
#define JFG_GIRL_FALL_DIST_HURT_LOW         240.0f
#define JFG_GIRL_FALL_DIST_HURT_HIGH        400.0f
#define JFG_GIRL_JETPACK_ASCEND_VEL         5.0f
#define JFG_GIRL_JETPACK_OSC_AMP            0.125f
#define JFG_GIRL_TARGET_FLAG_MASK           0x0FU
#define JFG_GIRL_TRACK_WATER_FLAG           0x8000
#define JFG_GIRL_AIM_FOV_STEP               ((s16)0x0E38)
#define JFG_GIRL_AIM_YAW_MIN                (-0x2AAA)
#define JFG_GIRL_AIM_YAW_MAX                0x2AAA
#define JFG_GIRL_AIM_PITCH_BIAS_MIN         (-0x0A80)
#define JFG_GIRL_AIM_PITCH_BIAS_MAX         0x1555
#define JFG_GIRL_AIM_EXIT_YAW_BASE          0x8000

/* Timers, fuel, and SFX constants. */
#define JFG_GIRL_BRAKE_TURN_FRAMES          4
#define JFG_GIRL_ROLL_TURN_FRAMES           0x28
#define JFG_GIRL_LAND_WAIT_FRAMES           0x1E
#define JFG_GIRL_BACK_JUMP_CHARGE           0x14
#define JFG_GIRL_STAND_JUMP_CHARGE          0x18
#define JFG_GIRL_FIRE_HOLD_FRAMES           0x0F
#define JFG_GIRL_JETPACK_HUD_FRAMES         0x168
#define JFG_GIRL_JETPACK_SFX_FUEL_LIMIT     0x259
#define JFG_GIRL_JETPACK_SFX_STEP           0x3C
#define JFG_GIRL_JETPACK_SFX_SLOTS          11
#define JFG_GIRL_JETPACK_SFX_BASE           0x15F

/* Aiming register command stream opcodes emitted to gMod015_girlcontrol_bss_3. */
#define JFG_GIRL_AIM_CMD_PITCH_OUT          6
#define JFG_GIRL_AIM_CMD_YAW_OUT            8
#define JFG_GIRL_AIM_CMD_BOB_PITCH          0x12
#define JFG_GIRL_AIM_CMD_AIM_YAW            0x14
#define JFG_GIRL_AIM_CMD_PITCH_LAG          0x3C
#define JFG_GIRL_AIM_CMD_YAW_LAG            0x3E

/* Control mode key-mask table pointed to by controlModeKeys. */
typedef struct JfgGirlControlModeKeys {
    u32 shoot_mask_00;          /* 0x00 */
    u32 reserved_04;            /* 0x04 */
    u32 reserved_08;            /* 0x08 */
    u32 jump_mask_0C;           /* 0x0C */
    u32 action_mask_10;         /* 0x10: crouch/roll on ground, jetpack boost in air */
    u32 reserved_14;            /* 0x14 */
    u32 reserved_18;            /* 0x18 */
    u32 target_lock_a_1C;       /* 0x1C */
    u32 target_lock_b_20;       /* 0x20 */
} JfgGirlControlModeKeys;

STATIC_ASSERT(offsetof(JfgGirlControlModeKeys, jump_mask_0C) == 0x0C, "JfgGirlControlModeKeys.jump_mask_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlControlModeKeys, action_mask_10) == 0x10, "JfgGirlControlModeKeys.action_mask_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlControlModeKeys, target_lock_a_1C) == 0x1C, "JfgGirlControlModeKeys.target_lock_a_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlControlModeKeys, target_lock_b_20) == 0x20, "JfgGirlControlModeKeys.target_lock_b_20 offset mismatch");

/* Girl actor object slice (passed as obj_raw to girlcontrol_step_*). */
typedef struct JfgGirlActorObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
    f32 vel_y;                  /* 0x20 */
    f32 vel_z;                  /* 0x24 */
    f32 anim_frame_28;          /* 0x28 */
    u8 reserved_2C[0x0F];       /* 0x2C..0x3A */
    s8 anim_id_3B;              /* 0x3B */
    u8 reserved_3C[0x48];       /* 0x3C..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgGirlActorObj;

STATIC_ASSERT(offsetof(JfgGirlActorObj, pos) == 0x0C, "JfgGirlActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlActorObj, vel_y) == 0x20, "JfgGirlActorObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlActorObj, anim_frame_28) == 0x28, "JfgGirlActorObj.anim_frame_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlActorObj, anim_id_3B) == 0x3B, "JfgGirlActorObj.anim_id_3B offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlActorObj, runtime_flags) == 0x84, "JfgGirlActorObj.runtime_flags offset mismatch");

/* Moving platform object referenced by ctrl->platform_obj_510. */
typedef struct JfgGirlPlatformObj {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    f32 vel_y;                  /* 0x20 */
} JfgGirlPlatformObj;

STATIC_ASSERT(offsetof(JfgGirlPlatformObj, vel_y) == 0x20, "JfgGirlPlatformObj.vel_y offset mismatch");

/* Ground track segment referenced by ctrl->track_seg_360. */
typedef struct JfgGirlTrackSegment {
    u8 reserved_00[0x05];       /* 0x00..0x04 */
    u8 flags_05;                /* 0x05 */
} JfgGirlTrackSegment;

STATIC_ASSERT(offsetof(JfgGirlTrackSegment, flags_05) == 0x05, "JfgGirlTrackSegment.flags_05 offset mismatch");

/* Level descriptor returned by levelGetLevel(). */
typedef struct JfgGirlLevelState {
    u8 reserved_00[0xE2];       /* 0x00..0xE1 */
    u8 world_id_E2;             /* 0xE2 */
} JfgGirlLevelState;

STATIC_ASSERT(offsetof(JfgGirlLevelState, world_id_E2) == 0xE2, "JfgGirlLevelState.world_id_E2 offset mismatch");

/* Girl player controller state block (passed as ctrl_raw to girlcontrol_step_*). */
typedef struct JfgGirlCtrlState {
    s8 player_id;                   /* 0x000 */
    s8 char_slot;                   /* 0x001 */
    u8 mode_02;                     /* 0x002 */
    u8 prev_mode_03;                /* 0x003 */
    f32 move_speed_04;              /* 0x004 */
    u8 reserved_008[0x08];          /* 0x008..0x00F */
    f32 side_speed_10;              /* 0x010 */
    f32 turn_rate_14;               /* 0x014 */
    u8 reserved_018[0x48];          /* 0x018..0x05F */
    f32 floor_dist_60;              /* 0x060 */
    u8 reserved_064[0xA0];          /* 0x064..0x103 */
    s16 aim_exit_yaw_104;           /* 0x104 */
    u8 reserved_106[0x04];          /* 0x106..0x109 */
    s16 aim_yaw_offset_10A;         /* 0x10A */
    u8 reserved_10C[0x10];          /* 0x10C..0x11B */
    s16 aim_yaw_11C;                /* 0x11C */
    s16 angle_11E;                  /* 0x11E */
    s16 attitude_pitch_120;         /* 0x120 */
    u8 reserved_122[0x06];          /* 0x122..0x127 */
    s16 hover_yaw_128;              /* 0x128 */
    u8 reserved_12A[0x14];          /* 0x12A..0x13D */
    u8 apply_platform_yaw_13E;      /* 0x13E */
    u8 reserved_13F[0x0B];          /* 0x13F..0x149 */
    s8 hover_active_14A;            /* 0x14A */
    s8 hover_locked_14B;            /* 0x14B */
    u8 reserved_14C[0x3D];          /* 0x14C..0x188 */
    s8 hover_disabled_189;          /* 0x189 */
    u8 reserved_18A[0x06];          /* 0x18A..0x18F */
    s8 fall_damage_190;             /* 0x190 */
    u8 reserved_191[0x35];          /* 0x191..0x1C5 */
    s16 aim_world_yaw_1C6;          /* 0x1C6 */
    s16 aim_world_pitch_1C8;        /* 0x1C8 */
    s16 aim_world_yaw_prev_1CA;     /* 0x1CA */
    s16 aim_world_pitch_prev_1CC;   /* 0x1CC */
    s16 aim_yaw_cur_1CE;            /* 0x1CE */
    s16 aim_pitch_cur_1D0;          /* 0x1D0 */
    u8 reserved_1D2[0x0A];          /* 0x1D2..0x1DB */
    s16 aim_yaw_lag_1DC;            /* 0x1DC */
    s16 aim_pitch_lag_1DE;          /* 0x1DE */
    s16 aim_pitch_smoothed_1E0;     /* 0x1E0 */
    s16 aim_pitch_bias_1E2;         /* 0x1E2 */
    f32 aim_vel_x_1E4;              /* 0x1E4 */
    f32 aim_vel_y_1E8;              /* 0x1E8 */
    f32 zoom_1EC;                   /* 0x1EC */
    u8 reserved_1F0[0x04];          /* 0x1F0..0x1F3 */
    s8 fire_hold_timer_1F4;         /* 0x1F4 */
    u8 reserved_1F5;                /* 0x1F5 */
    s8 bob_phase_1F6;               /* 0x1F6 */
    s8 bob_amp_1F7;                 /* 0x1F7 */
    u8 reserved_1F8[0x168];         /* 0x1F8..0x35F */
    JfgGirlTrackSegment *track_seg_360; /* 0x360 */
    u8 reserved_364[0x1AC];         /* 0x364..0x50F */
    JfgGirlPlatformObj *platform_obj_510; /* 0x510 */
    u8 reserved_514[0x0C];          /* 0x514..0x51F */
    s32 track_flags_520;            /* 0x520 */
    u8 reserved_524[0x0E];          /* 0x524..0x531 */
    u8 track_mask_532;              /* 0x532 */
    u8 reserved_533;                /* 0x533 */
    u8 no_jump_534;                 /* 0x534 */
    u8 reserved_535[0x0B];          /* 0x535..0x53F */
    u16 flags_540;                  /* 0x540 */
    u8 reserved_542[0x26];          /* 0x542..0x567 */
    u8 weapon_mode_568;             /* 0x568 */
    u8 backward_569;                /* 0x569 */
    u8 prev_weapon_mode_56A;        /* 0x56A */
    s8 jump_wait_56B;               /* 0x56B */
    u8 in_water_or_air_56C;         /* 0x56C */
    u8 reserved_56D[0x09];          /* 0x56D..0x575 */
    s8 turn_timer_576;              /* 0x576 */
    u8 reserved_577[0x03];          /* 0x577..0x579 */
    s8 jump_charge_57A;             /* 0x57A */
    u8 jump_hold_57B;               /* 0x57B */
    f32 jump_start_y_57C;           /* 0x57C */
    u8 reserved_580[0x0C];          /* 0x580..0x58B */
    s16 hover_fuel_58C;             /* 0x58C */
    s8 jump_boost_ready_58E;        /* 0x58E */
    u8 reserved_58F[0x02];          /* 0x58F..0x590 */
    s8 hover_osc_591;               /* 0x591 */
    s16 hover_hud_timer_592;        /* 0x592 */
    f32 hover_thrust_594;           /* 0x594 */
    u8 reserved_598[0x30];          /* 0x598..0x5C7 */
    s16 invuln_timer_5C8;           /* 0x5C8 */
} JfgGirlCtrlState;

STATIC_ASSERT(offsetof(JfgGirlCtrlState, move_speed_04) == 0x004, "JfgGirlCtrlState.move_speed_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, side_speed_10) == 0x010, "JfgGirlCtrlState.side_speed_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, turn_rate_14) == 0x014, "JfgGirlCtrlState.turn_rate_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, floor_dist_60) == 0x060, "JfgGirlCtrlState.floor_dist_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, aim_exit_yaw_104) == 0x104, "JfgGirlCtrlState.aim_exit_yaw_104 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, aim_yaw_offset_10A) == 0x10A, "JfgGirlCtrlState.aim_yaw_offset_10A offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, aim_yaw_11C) == 0x11C, "JfgGirlCtrlState.aim_yaw_11C offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, attitude_pitch_120) == 0x120, "JfgGirlCtrlState.attitude_pitch_120 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, hover_yaw_128) == 0x128, "JfgGirlCtrlState.hover_yaw_128 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, apply_platform_yaw_13E) == 0x13E, "JfgGirlCtrlState.apply_platform_yaw_13E offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, hover_active_14A) == 0x14A, "JfgGirlCtrlState.hover_active_14A offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, hover_locked_14B) == 0x14B, "JfgGirlCtrlState.hover_locked_14B offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, hover_disabled_189) == 0x189, "JfgGirlCtrlState.hover_disabled_189 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, fall_damage_190) == 0x190, "JfgGirlCtrlState.fall_damage_190 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, aim_world_yaw_1C6) == 0x1C6, "JfgGirlCtrlState.aim_world_yaw_1C6 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, aim_yaw_lag_1DC) == 0x1DC, "JfgGirlCtrlState.aim_yaw_lag_1DC offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, zoom_1EC) == 0x1EC, "JfgGirlCtrlState.zoom_1EC offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, fire_hold_timer_1F4) == 0x1F4, "JfgGirlCtrlState.fire_hold_timer_1F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, bob_phase_1F6) == 0x1F6, "JfgGirlCtrlState.bob_phase_1F6 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, track_seg_360) == 0x360, "JfgGirlCtrlState.track_seg_360 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlCtrlState, platform_obj_510) == 0x510, "JfgGirlCtrlState.platform_obj_510 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, track_flags_520) == 0x520, "JfgGirlCtrlState.track_flags_520 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, track_mask_532) == 0x532, "JfgGirlCtrlState.track_mask_532 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, no_jump_534) == 0x534, "JfgGirlCtrlState.no_jump_534 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, flags_540) == 0x540, "JfgGirlCtrlState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, weapon_mode_568) == 0x568, "JfgGirlCtrlState.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, turn_timer_576) == 0x576, "JfgGirlCtrlState.turn_timer_576 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, jump_charge_57A) == 0x57A, "JfgGirlCtrlState.jump_charge_57A offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, jump_start_y_57C) == 0x57C, "JfgGirlCtrlState.jump_start_y_57C offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, hover_fuel_58C) == 0x58C, "JfgGirlCtrlState.hover_fuel_58C offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, hover_thrust_594) == 0x594, "JfgGirlCtrlState.hover_thrust_594 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlState, invuln_timer_5C8) == 0x5C8, "JfgGirlCtrlState.invuln_timer_5C8 offset mismatch");
#endif

/* Zero-cast ABI helpers and shared girl control utilities. */
static inline const JfgGirlControlModeKeys *jfgGirlGetControlModeKeys(void) {
    return (const JfgGirlControlModeKeys *)(uintptr_t)controlModeKeys;
}

static inline s32 jfgGirlObjToWord(const JfgGirlActorObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline s32 jfgGirlF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline const JfgGirlLevelState *jfgGirlGetLevelState(void) {
    void *raw = levelGetLevel();
    return raw;
}

/*
 * TODO: gMod015_girlcontrol_data_3 (0x81048170) is followed at +0x28 (0x81048198)
 * by a per-world runtime flag bitmask table indexed by level->world_id_E2.
 */
static inline s32 jfgGirlGetWorldLandingFlag(u8 world_id) {
    const void *raw = &gMod015_girlcontrol_data_3;
    const s32 *table = raw;
    return table[10 + world_id];
}

static inline void jfgGirlResetAimAngles(const JfgGirlActorObj *obj, JfgGirlCtrlState *ctrl) {
    ctrl->aim_pitch_bias_1E2 = 0;
    ctrl->aim_pitch_smoothed_1E0 = 0;
    ctrl->aim_yaw_cur_1CE = 0;
    ctrl->aim_pitch_cur_1D0 = 0;
    ctrl->aim_vel_x_1E4 = 0.0f;
    ctrl->aim_vel_y_1E8 = 0.0f;
    ctrl->aim_world_yaw_1C6 = obj->rot_x;
    ctrl->aim_world_pitch_1C8 = obj->rot_y;
    ctrl->aim_yaw_lag_1DC = ctrl->aim_yaw_cur_1CE;
    ctrl->aim_world_yaw_prev_1CA = ctrl->aim_world_yaw_1C6;
    ctrl->aim_world_pitch_prev_1CC = ctrl->aim_world_pitch_1C8;
    ctrl->aim_pitch_lag_1DE = ctrl->aim_pitch_cur_1D0;
}

static inline void jfgGirlEmitAimCmd5(
    s16 cmd0,
    s16 val0,
    s16 cmd1,
    s16 val1,
    s16 cmd2,
    s16 val2,
    s16 cmd3,
    s16 val3,
    s16 cmd4,
    s16 val4
) {
    s16 *cursor = gMod015_girlcontrol_bss_3;
    cursor[0] = cmd0;
    cursor[1] = val0;
    cursor[2] = cmd1;
    cursor[3] = val1;
    cursor[4] = cmd2;
    cursor[5] = val2;
    cursor[6] = cmd3;
    cursor[7] = val3;
    cursor[8] = cmd4;
    cursor[9] = val4;
    gMod015_girlcontrol_bss_3 = &cursor[10];
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B19_H */
