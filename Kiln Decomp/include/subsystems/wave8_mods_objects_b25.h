#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B25_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B25_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_4_ops.c and
 * src/game/modules/objects/mod_objects_juno_movement.c (batch wave8_mods_objects_b25).
 */

/* Shared player movement state IDs (ctrl->move_state). */
#define JFG_B25_STATE_GROUND            0U
#define JFG_B25_STATE_WALK              1U
#define JFG_B25_STATE_CRAWL             2U
#define JFG_B25_STATE_AIR               3U
#define JFG_B25_STATE_SWIM              4U
#define JFG_B25_STATE_AIM               5U
#define JFG_B25_STATE_LEDGE_UP          7U
#define JFG_B25_STATE_GRAB              8U
#define JFG_B25_STATE_DEAD              0x0AU
#define JFG_B25_STATE_AIM_LOCK          0x0BU
#define JFG_B25_STATE_SPECIAL           0x0CU

/* Vela action animation IDs passed to girlcontrol_step_16(). */
#define JFG_GIRL_B25_ANIM_FALL          0x19
#define JFG_GIRL_B25_ANIM_LEDGE_START   0x23
#define JFG_GIRL_B25_ANIM_LEDGE_CLIMB   0x24

/* Juno action animation IDs passed to boycontrol_step_16(). */
#define JFG_BOY_B25_ANIM_CROUCH_IDLE    4
#define JFG_BOY_B25_ANIM_STAND_JUMP     5
#define JFG_BOY_B25_ANIM_RUN_JUMP       6
#define JFG_BOY_B25_ANIM_BACK_JUMP      7
#define JFG_BOY_B25_ANIM_STAND_CRAWL    8
#define JFG_BOY_B25_ANIM_CROUCH_STOP    0x0D
#define JFG_BOY_B25_ANIM_GET_UP         0x0E
#define JFG_BOY_B25_ANIM_TURN_BRAKE     0x0F
#define JFG_BOY_B25_ANIM_CRAWL_IDLE     0x16

/* Juno object animation IDs checked in obj->anim_id. */
#define JFG_BOY_B25_OBJ_ANIM_CROUCH     0x0B
#define JFG_BOY_B25_OBJ_ANIM_ROLL_A     0x15
#define JFG_BOY_B25_OBJ_ANIM_LAND       0x19
#define JFG_BOY_B25_OBJ_ANIM_ROLL_B     0x2E
#define JFG_BOY_B25_OBJ_ANIM_CROUCH_ALT 0x31

/* Physics, aiming, and input constants. */
#define JFG_B25_KEY_AIM                 0x0010
#define JFG_B25_TARGET_FLAG_MASK        0x0FU
#define JFG_B25_ANGLE_HALF_TURN         0x8000U
#define JFG_B25_WALK_BACK_STOP_YAW      ((s16)0x5000)
#define JFG_B25_WALK_BACK_START_YAW     ((s16)0x6800)
#define JFG_B25_HALF_TURN_START_YAW     ((s16)0x6AAA)
#define JFG_B25_HALF_TURN_STOP_YAW      ((s16)0x071C)

#define JFG_GIRL_B25_SLOPE_BASE_DENOM   4.0f
#define JFG_GIRL_B25_SLOPE_DRAG_SCALE   35.0f
#define JFG_GIRL_B25_SWIM_UP_VEL_LIMIT  4.0f
#define JFG_GIRL_B25_VEL_MATCH_STEP     0.5f
#define JFG_GIRL_B25_FWD_CLAMP          2.0f
#define JFG_GIRL_B25_STRAFE_CLAMP       1.75f
#define JFG_GIRL_B25_KNOCKBACK_TICKS    8
#define JFG_GIRL_B25_AIM_PITCH_LIMIT    0x2AAA
#define JFG_GIRL_B25_AIM_YAW_LIMIT      0x1000
#define JFG_GIRL_B25_LAG_PITCH_LIMIT    0x38E3
#define JFG_GIRL_B25_LAG_YAW_LIMIT      0x0E38
#define JFG_GIRL_B25_STICK_CLIMB_THRESH 2.0f

#define JFG_BOY_B25_WALK_FWD_MAX        5.0f
#define JFG_BOY_B25_WALK_BACK_MAX       3.0f
#define JFG_BOY_B25_CRAWL_MAX           1.25f
#define JFG_BOY_B25_RUN_JUMP_MIN_VEL    1.25f
#define JFG_BOY_B25_ROLL_MIN_VEL        2.0f
#define JFG_BOY_B25_ROLL_STICK_MIN      0.5f
#define JFG_BOY_B25_LEAN_MAX_VEL        3.0f
#define JFG_BOY_B25_BRAKE_ACCEL_THRESH  (-0.5f)
#define JFG_BOY_B25_JUMP_VEL_BASE       10.0f
#define JFG_BOY_B25_JUMP_VEL_MP_CRUSH   12.0f
#define JFG_BOY_B25_BACK_JUMP_CHARGE    7
#define JFG_BOY_B25_STAND_JUMP_CHARGE   0x18
#define JFG_BOY_B25_FIRE_HOLD_FRAMES    0x0F
#define JFG_BOY_B25_ROLL_TURN_FRAMES    0x28
#define JFG_BOY_B25_BRAKE_TURN_FRAMES   4
#define JFG_BOY_B25_CROUCH_WATER_DEPTH  30.0f
#define JFG_BOY_B25_CRAWL_WATER_DEPTH   15.0f
#define JFG_BOY_B25_WATER_TIMER_LIMIT   0x79
#define JFG_BOY_B25_CEIL_HEIGHT         60.0f
#define JFG_BOY_B25_CEIL_RADIUS         15.0f

/* Control-mode key binding table pointed to by controlModeKeys. */
typedef struct JfgB25ControlModeKeys {
    u32 shoot_mask;             /* 0x00 */
    u32 next_weapon_mask;       /* 0x04 */
    u32 prev_weapon_mask;       /* 0x08 */
    u32 jump_mask;              /* 0x0C */
    u32 action_mask;            /* 0x10 */
} JfgB25ControlModeKeys;

STATIC_ASSERT(offsetof(JfgB25ControlModeKeys, shoot_mask) == 0x00, "JfgB25ControlModeKeys.shoot_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgB25ControlModeKeys, jump_mask) == 0x0C, "JfgB25ControlModeKeys.jump_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgB25ControlModeKeys, action_mask) == 0x10, "JfgB25ControlModeKeys.action_mask offset mismatch");

/* Collision track / rig surface contact masks at ctrl->track_seg (+0x360). */
typedef struct JfgB25TrackSegment {
    u8 reserved_00[5];          /* 0x00..0x04 */
    u8 floor_mask;              /* 0x05 */
    u8 wall_mask;               /* 0x06 */
} JfgB25TrackSegment;

STATIC_ASSERT(offsetof(JfgB25TrackSegment, floor_mask) == 0x05, "JfgB25TrackSegment.floor_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgB25TrackSegment, wall_mask) == 0x06, "JfgB25TrackSegment.wall_mask offset mismatch");

/* Moving platform object referenced at ctrl->platform_obj (+0x510). */
typedef struct JfgB25PlatformObj {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    f32 vel_y;                  /* 0x20 */
} JfgB25PlatformObj;

STATIC_ASSERT(offsetof(JfgB25PlatformObj, vel_y) == 0x20, "JfgB25PlatformObj.vel_y offset mismatch");

/* Player actor object slice shared by Vela and Juno movement steps. */
typedef struct JfgB25ActorObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x13];       /* 0x28..0x3A */
    s8 anim_id;                 /* 0x3B */
} JfgB25ActorObj;

STATIC_ASSERT(offsetof(JfgB25ActorObj, rot_z) == 0x04, "JfgB25ActorObj.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, pos) == 0x0C, "JfgB25ActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, vel) == 0x1C, "JfgB25ActorObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, anim_id) == 0x3B, "JfgB25ActorObj.anim_id offset mismatch");

/* Vela controller state layout accessed by girlcontrol_step_18..23. */
typedef struct JfgGirlB25CtrlState {
    u8 reserved_00[0x02];       /* 0x000..0x001 */
    u8 in_water;                /* 0x002 */
    u8 reserved_03;             /* 0x003 */
    f32 move_speed;             /* 0x004 */
    f32 side_speed_08;          /* 0x008 */
    u8 reserved_0C[0x04];       /* 0x00C..0x00F */
    f32 side_speed;             /* 0x010 */
    u8 reserved_14[0x28];       /* 0x014..0x03B */
    Vec3f prev_pos;             /* 0x03C..0x047 */
    u8 reserved_48[0x08];       /* 0x048..0x04F */
    f32 slope_z;                /* 0x050 */
    u8 reserved_54[0x08];       /* 0x054..0x05B */
    f32 water_level;            /* 0x05C */
    u8 reserved_60[0x0C];       /* 0x060..0x06B */
    f32 knockback_vel_x;        /* 0x06C */
    f32 knockback_vel_z;        /* 0x070 */
    f32 prev_vel_y;             /* 0x074 */
    u8 reserved_78[0x95];       /* 0x078..0x10C */
    u8 robot_active;            /* 0x10D */
    u8 reserved_10E[0x0E];      /* 0x10E..0x11B */
    s16 aim_yaw;                /* 0x11C */
    u8 reserved_11E[0x0A];      /* 0x11E..0x127 */
    s16 hover_yaw;              /* 0x128 */
    u8 reserved_12A[0x0E];      /* 0x12A..0x137 */
    f32 scale_factor_138;       /* 0x138 */
    s16 platform_yaw;           /* 0x13C */
    u8 apply_platform_yaw;      /* 0x13E */
    u8 reserved_13F[0x0A];      /* 0x13F..0x148 */
    s8 knockback_timer;         /* 0x149 */
    s8 hover_active;            /* 0x14A */
    u8 reserved_14B[0x25];      /* 0x14B..0x16F */
    f32 ledge_fwd_vel;          /* 0x170 */
    f32 ledge_side_vel;         /* 0x174 */
    f32 ledge_top_y;            /* 0x178 */
    s16 ledge_yaw_step;         /* 0x17C */
    u8 reserved_17E[0x06];      /* 0x17E..0x183 */
    s8 ledge_hold_flag;         /* 0x184 */
    u8 reserved_185[0x0F];      /* 0x185..0x193 */
    s8 zero_gravity;            /* 0x194 */
    u8 reserved_195[0x04];      /* 0x195..0x198 */
    s8 ground_hit_flag;         /* 0x199 */
    u8 reserved_19A[0x05];      /* 0x19A..0x19E */
    u8 transformer_active;      /* 0x19F */
    u8 reserved_1A0[0x26];      /* 0x1A0..0x1C5 */
    s16 aim_world_yaw;          /* 0x1C6 */
    s16 aim_world_pitch;        /* 0x1C8 */
    u8 reserved_1CA[0x04];      /* 0x1CA..0x1CD */
    s16 aim_yaw_cur;            /* 0x1CE */
    s16 aim_pitch_cur;          /* 0x1D0 */
    u8 reserved_1D2[0x06];      /* 0x1D2..0x1D7 */
    s16 aim_yaw_target;         /* 0x1D8 */
    s16 aim_pitch_target;       /* 0x1DA */
    s16 aim_yaw_lag;            /* 0x1DC */
    s16 aim_pitch_lag;          /* 0x1DE */
    u8 reserved_1E0[0x14];      /* 0x1E0..0x1F3 */
    s8 fire_hold_timer;         /* 0x1F4 */
    s8 aim_lag_timer;           /* 0x1F5 */
    s8 bob_phase;               /* 0x1F6 */
    s8 bob_amp;                 /* 0x1F7 */
    u8 reserved_1F8[0x15C];     /* 0x1F8..0x353 */
    Vec3f platform_delta;       /* 0x354..0x35F */
    JfgB25TrackSegment *track_seg; /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x1AC];     /* 0x364..0x50F */
#else
    u8 reserved_364[0x1A8];
#endif
    OpaquePtr platform_obj;     /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x1E];      /* 0x514..0x531 */
#else
    u8 reserved_514[0x1A];
#endif
    u8 track_mask;              /* 0x532 */
    u8 reserved_533;            /* 0x533 */
    u8 no_jump;                 /* 0x534 */
    u8 reserved_535[0x33];      /* 0x535..0x567 */
    u8 move_state;              /* 0x568 */
    u8 reserved_569[0x0F];      /* 0x569..0x577 */
    s8 ledge_move_steps;        /* 0x578 */
    s8 ledge_turn_steps;        /* 0x579 */
    u8 reserved_57A[0x02];      /* 0x57A..0x57B */
    f32 jump_start_y;           /* 0x57C */
    u8 reserved_580[0x0E];      /* 0x580..0x58D */
    s8 jump_boost_ready;        /* 0x58E */
    u8 reserved_58F[0x05];      /* 0x58F..0x593 */
    f32 hover_thrust;           /* 0x594 */
} JfgGirlB25CtrlState;

STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, move_speed) == 0x004, "JfgGirlB25CtrlState.move_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, prev_pos) == 0x03C, "JfgGirlB25CtrlState.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, slope_z) == 0x050, "JfgGirlB25CtrlState.slope_z offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, water_level) == 0x05C, "JfgGirlB25CtrlState.water_level offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, prev_vel_y) == 0x074, "JfgGirlB25CtrlState.prev_vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, robot_active) == 0x10D, "JfgGirlB25CtrlState.robot_active offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, aim_yaw) == 0x11C, "JfgGirlB25CtrlState.aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, scale_factor_138) == 0x138, "JfgGirlB25CtrlState.scale_factor_138 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, knockback_timer) == 0x149, "JfgGirlB25CtrlState.knockback_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, ledge_fwd_vel) == 0x170, "JfgGirlB25CtrlState.ledge_fwd_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, ledge_hold_flag) == 0x184, "JfgGirlB25CtrlState.ledge_hold_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, zero_gravity) == 0x194, "JfgGirlB25CtrlState.zero_gravity offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, ground_hit_flag) == 0x199, "JfgGirlB25CtrlState.ground_hit_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, transformer_active) == 0x19F, "JfgGirlB25CtrlState.transformer_active offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, aim_world_yaw) == 0x1C6, "JfgGirlB25CtrlState.aim_world_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, aim_pitch_lag) == 0x1DE, "JfgGirlB25CtrlState.aim_pitch_lag offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, fire_hold_timer) == 0x1F4, "JfgGirlB25CtrlState.fire_hold_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, platform_delta) == 0x354, "JfgGirlB25CtrlState.platform_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, track_seg) == 0x360, "JfgGirlB25CtrlState.track_seg offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, platform_obj) == 0x510, "JfgGirlB25CtrlState.platform_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, track_mask) == 0x532, "JfgGirlB25CtrlState.track_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, move_state) == 0x568, "JfgGirlB25CtrlState.move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, ledge_move_steps) == 0x578, "JfgGirlB25CtrlState.ledge_move_steps offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, jump_start_y) == 0x57C, "JfgGirlB25CtrlState.jump_start_y offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, jump_boost_ready) == 0x58E, "JfgGirlB25CtrlState.jump_boost_ready offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlB25CtrlState, hover_thrust) == 0x594, "JfgGirlB25CtrlState.hover_thrust offset mismatch");

/* Juno controller state layout accessed by boycontrol_step_4..6. */
typedef struct JfgBoyB25CtrlState {
    s8 player_id;               /* 0x000 */
    u8 reserved_01[0x03];       /* 0x001..0x003 */
    f32 forward_vel;            /* 0x004 */
    u8 reserved_08[0x08];       /* 0x008..0x00F */
    f32 side_vel;               /* 0x010 */
    f32 turn_rate;              /* 0x014 */
    u8 reserved_18[0x48];       /* 0x018..0x05F */
    f32 water_depth;            /* 0x060 */
    u8 reserved_64[0xA6];       /* 0x064..0x109 */
    s16 aim_yaw_offset;         /* 0x10A */
    u8 reserved_10C[0x10];      /* 0x10C..0x11B */
    s16 facing_yaw;             /* 0x11C */
    s16 turn_vel_11E;           /* 0x11E */
    s16 attitude_pitch;         /* 0x120 */
    u8 reserved_122[0x1C];      /* 0x122..0x13D */
    u8 half_turn_active;        /* 0x13E */
    u8 reserved_13F[0x4A];      /* 0x13F..0x188 */
    s8 crush_state;             /* 0x189 */
    u8 reserved_18A[0x3C];      /* 0x18A..0x1C5 */
    s16 aim_world_yaw;          /* 0x1C6 */
    s16 aim_world_pitch;        /* 0x1C8 */
    s16 aim_world_yaw_prev;     /* 0x1CA */
    s16 aim_world_pitch_prev;   /* 0x1CC */
    s16 aim_yaw_cur;            /* 0x1CE */
    s16 aim_pitch_cur;          /* 0x1D0 */
    u8 reserved_1D2[0x0A];      /* 0x1D2..0x1DB */
    s16 aim_yaw_lag;            /* 0x1DC */
    s16 aim_pitch_lag;          /* 0x1DE */
    s16 aim_pitch_smoothed;     /* 0x1E0 */
    s16 aim_pitch_bias;         /* 0x1E2 */
    f32 aim_vel_x;              /* 0x1E4 */
    f32 aim_vel_y;              /* 0x1E8 */
    u8 reserved_1EC[0x08];      /* 0x1EC..0x1F3 */
    s8 aim_timer_1F4;           /* 0x1F4 */
    u8 reserved_1F5[0x16B];     /* 0x1F5..0x35F */
    JfgB25TrackSegment *rig;    /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x1AC];     /* 0x364..0x50F */
#else
    u8 reserved_364[0x1A8];
#endif
    JfgB25PlatformObj *platform_obj; /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x1E];      /* 0x514..0x531 */
#else
    u8 reserved_514[0x1A];
#endif
    u8 rig_active_mask;         /* 0x532 */
    u8 reserved_533;            /* 0x533 */
    u8 no_jump;                 /* 0x534 */
    u8 reserved_535[0x0B];      /* 0x535..0x53F */
    u16 flags_540;              /* 0x540 */
    u8 reserved_542[0x26];      /* 0x542..0x567 */
    u8 move_state;              /* 0x568 */
    u8 walking_back;            /* 0x569 */
    u8 reserved_56A;            /* 0x56A */
    s8 jump_wait;               /* 0x56B */
    u8 in_water_or_air;         /* 0x56C */
    u8 reserved_56D[0x09];      /* 0x56D..0x575 */
    s8 turn_timer;              /* 0x576 */
    u8 reserved_577[0x03];      /* 0x577..0x579 */
    s8 jump_charge;             /* 0x57A */
    u8 jump_hold;               /* 0x57B */
    f32 fall_start_y;           /* 0x57C */
    u8 reserved_580[0x0E];      /* 0x580..0x58D */
    s8 jump_boost_ready;        /* 0x58E */
    u8 reserved_58F[0x3B];      /* 0x58F..0x5C9 */
    s16 crouch_timer;           /* 0x5CA */
} JfgBoyB25CtrlState;

STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, forward_vel) == 0x004, "JfgBoyB25CtrlState.forward_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, side_vel) == 0x010, "JfgBoyB25CtrlState.side_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, turn_rate) == 0x014, "JfgBoyB25CtrlState.turn_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, water_depth) == 0x060, "JfgBoyB25CtrlState.water_depth offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, aim_yaw_offset) == 0x10A, "JfgBoyB25CtrlState.aim_yaw_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, facing_yaw) == 0x11C, "JfgBoyB25CtrlState.facing_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, attitude_pitch) == 0x120, "JfgBoyB25CtrlState.attitude_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, half_turn_active) == 0x13E, "JfgBoyB25CtrlState.half_turn_active offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, crush_state) == 0x189, "JfgBoyB25CtrlState.crush_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, aim_world_yaw) == 0x1C6, "JfgBoyB25CtrlState.aim_world_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, aim_pitch_lag) == 0x1DE, "JfgBoyB25CtrlState.aim_pitch_lag offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, aim_vel_y) == 0x1E8, "JfgBoyB25CtrlState.aim_vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, aim_timer_1F4) == 0x1F4, "JfgBoyB25CtrlState.aim_timer_1F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, rig) == 0x360, "JfgBoyB25CtrlState.rig offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, platform_obj) == 0x510, "JfgBoyB25CtrlState.platform_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, rig_active_mask) == 0x532, "JfgBoyB25CtrlState.rig_active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, flags_540) == 0x540, "JfgBoyB25CtrlState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, move_state) == 0x568, "JfgBoyB25CtrlState.move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, turn_timer) == 0x576, "JfgBoyB25CtrlState.turn_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, fall_start_y) == 0x57C, "JfgBoyB25CtrlState.fall_start_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB25CtrlState, crouch_timer) == 0x5CA, "JfgBoyB25CtrlState.crouch_timer offset mismatch");

/* Zero-cast ABI adapters bridging game_api.h / jfg_overlay_globals.h signatures. */
static inline const JfgB25ControlModeKeys *jfgB25GetControlModeKeys(void) {
    return (const JfgB25ControlModeKeys *)(uintptr_t)controlModeKeys;
}

static inline s32 jfgB25F32ToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

/* TODO: game_api.h types girlcontrol_step_18 arg0 as f32; binary passes player_obj (OpaquePtr) in $a0. */
static inline JfgB25ActorObj *jfgGirlB25ObjFromF32Bits(f32 obj_bits) {
    u32 raw_addr = 0U;
    memcpy(&raw_addr, &obj_bits, sizeof(raw_addr));
    return (JfgB25ActorObj *)(uintptr_t)raw_addr;
}

/* TODO: jfg_overlay_globals.h types gMod015_girlcontrol_bss_11 as s32 instead of f32. */
static inline void jfgGirlB25SetBss11F32(f32 val) {
    gMod015_girlcontrol_bss_11 = jfgB25F32ToBits(val);
}

static inline void jfgBoyB25ResetAimAngles(const JfgB25ActorObj *obj, JfgBoyB25CtrlState *ctrl) {
    ctrl->aim_pitch_bias = 0;
    ctrl->aim_pitch_smoothed = 0;
    ctrl->aim_yaw_cur = 0;
    ctrl->aim_pitch_cur = 0;
    ctrl->aim_vel_x = 0.0f;
    ctrl->aim_vel_y = 0.0f;
    ctrl->aim_world_yaw = obj->rot_x;
    ctrl->aim_world_pitch = obj->rot_y;
    ctrl->aim_yaw_lag = ctrl->aim_yaw_cur;
    ctrl->aim_world_yaw_prev = ctrl->aim_world_yaw;
    ctrl->aim_world_pitch_prev = ctrl->aim_world_pitch;
    ctrl->aim_pitch_lag = ctrl->aim_pitch_cur;
}

static inline void jfgBoyB25ControlWalkingBack(
    const JfgB25ActorObj *obj,
    JfgBoyB25CtrlState *ctrl,
    f32 *speed_ptr,
    s16 target_yaw,
    f32 fwd_max,
    f32 back_max
) {
    controlWalkingBack(
        (s32)(intptr_t)obj,
        ctrl,
        speed_ptr,
        (s32)target_yaw,
        JFG_B25_WALK_BACK_STOP_YAW,
        JFG_B25_WALK_BACK_START_YAW,
        fwd_max,
        back_max
    );
}

static inline s32 jfgBoyB25ControlCeiling(const JfgB25ActorObj *obj, f32 height, f32 radius) {
    return controlCeiling(obj->pos.x, obj->pos.y, obj->pos.z, height, jfgB25F32ToBits(radius));
}

static inline void jfgBoyB25Step14(JfgB25ActorObj *obj, JfgBoyB25CtrlState *ctrl, s32 mode, f32 dt) {
    boycontrol_step_14((s32 *)obj, (s32 *)ctrl, mode, dt);
}

static inline s32 jfgBoyB25Step15(JfgBoyB25CtrlState *ctrl) {
    return boycontrol_step_15((s32 *)ctrl);
}

static inline void jfgBoyB25Step16(JfgB25ActorObj *obj, JfgBoyB25CtrlState *ctrl, s32 anim_state, f32 anim_progress) {
    boycontrol_step_16((s32 *)obj, (s32 *)ctrl, anim_state, anim_progress);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B25_H */
