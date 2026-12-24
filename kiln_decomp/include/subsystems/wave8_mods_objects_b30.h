#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B30_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B30_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, ROM-grounded tables, and zero-cast ABI adapters
 * for Lupus (dog) player control modules:
 * - src/game/modules/objects/mod_objects_6_ext.c
 * - src/game/modules/objects/mod_objects_6_extra.c
 * - src/game/modules/objects/mod_objects_6_helpers.c
 * (batch wave8_mods_objects_b30).
 */

/* Dog movement state IDs stored in ctrl->move_state. */
typedef enum JfgDogMoveState {
    JFG_DOG_STATE_GROUND   = 0,
    JFG_DOG_STATE_AIR      = 3,
    JFG_DOG_STATE_SWIM     = 4,
    JFG_DOG_STATE_AIM_LOCK = 5
} JfgDogMoveState;

/* Hover thruster state IDs stored in ctrl->hover_state. */
typedef enum JfgDogHoverState {
    JFG_DOG_HOVER_OFF   = 0,
    JFG_DOG_HOVER_IDLE  = 1,
    JFG_DOG_HOVER_BOOST = 2
} JfgDogHoverState;

/* Character slot and weapon constants. */
#define JFG_DOG_CHAR_JETPACK_LUPUS       2
#define JFG_DOG_CHAR_ALT_FORM            6
#define JFG_DOG_WEAPON_SNIPER            7U

/* Input & surface bitmasks. */
#define JFG_DOG_KEY_AIM_HOLD             0x0010U
#define JFG_DOG_TRACK_LAVA_MASK          0x8000
#define JFG_DOG_AIM_FLASH_CLEAR_MASK     0xF0U

/* Angle, aiming, and walk-back constants. */
#define JFG_DOG_AIM_YAW_OFFSET           0x18E3
#define JFG_DOG_AIM_H_RANGE              0x0E38
#define JFG_DOG_AIM_V_MIN                (-0x2AAA)
#define JFG_DOG_AIM_V_MAX                0x2AAA
#define JFG_DOG_YAW_HALF_TURN            0x8000
#define JFG_DOG_WALK_BACK_STOP_YAW       ((s16)0x5000)
#define JFG_DOG_WALK_BACK_START_YAW      ((s16)0x6800)
#define JFG_DOG_HEAD_PITCH_MIN           (-0x1800)
#define JFG_DOG_HEAD_PITCH_MAX           0x3000
#define JFG_DOG_HEAD_YAW_LIMIT           0x1000
#define JFG_DOG_RECOIL_YAW_LIMIT         0x0E38
#define JFG_DOG_RECOIL_PITCH_LIMIT       0x38E3
#define JFG_DOG_SWIM_ROLL_LIMIT          0x1000

/* Movement, physics, jump, and hover thresholds. */
#define JFG_DOG_AIM_BACK_VEL_MIN         (-4.0625f)
#define JFG_DOG_AIM_FWD_VEL_MAX          3.0f
#define JFG_DOG_WALK_FWD_MAX_SPEED       5.0f
#define JFG_DOG_WALK_BACK_MAX_SPEED      3.0f
#define JFG_DOG_RUN_SPEED_THRESH         3.5f
#define JFG_DOG_WALK_SPEED_THRESH        2.0f
#define JFG_DOG_GROUND_VEL_CLAMP         2.0f
#define JFG_DOG_JOY_DEADZONE             0.5f
#define JFG_DOG_VEL_MATCH_TOL            0.5f
#define JFG_DOG_SWIM_DEPTH_DEFAULT       24.0f
#define JFG_DOG_SWIM_DEPTH_ALT           8.0f
#define JFG_DOG_SWIM_EXIT_VEL_Y          5.0f
#define JFG_DOG_SWIM_THRUST_MAX          1.5f
#define JFG_DOG_SWIM_JUMP_VEL_Y          12.0f
#define JFG_DOG_SWIM_ROLL_SCALE          1.5f
#define JFG_DOG_JUMP_CHARGE_FLOOR_MIN    0.25f
#define JFG_DOG_JUMP_VEL_BACK            10.0f
#define JFG_DOG_JUMP_VEL_BASE            6.0f
#define JFG_DOG_JUMP_HOLD_MAX_FRAMES     24
#define JFG_DOG_HOVER_ASCEND_VEL         5.0f
#define JFG_DOG_HOVER_OSC_AMP            0.125f
#define JFG_DOG_HOVER_FALL_DIST_LAND     120.0f
#define JFG_DOG_FALL_HURT_DIST_LOW       240.0f
#define JFG_DOG_FALL_HURT_DIST_HIGH      400.0f
#define JFG_DOG_FALL_DAMAGE_LOW          ((s8)0x80)
#define JFG_DOG_FALL_DAMAGE_HIGH         ((s8)0xC0)
#define JFG_DOG_LAND_WATER_DEPTH_MAX     1.0f
#define JFG_DOG_LAND_SFX_DIST_MAX        200.0f
#define JFG_DOG_LAND_SFX_VOL_BASE        60.0f
#define JFG_DOG_LAND_SFX_VOL_SPAN        40.0f
#define JFG_DOG_LAND_SFX_VOL_MAX         0x64
#define JFG_DOG_LAND_SFX_ID              0xF3

/* Hover timers, fuel thresholds, and animation IDs. */
#define JFG_DOG_HOVER_BOOST_TICKS        0x3C
#define JFG_DOG_HOVER_COOLDOWN_TICKS     0x0C
#define JFG_DOG_HOVER_MAX_OSC_STEPS      4
#define JFG_DOG_HOVER_HUD_TICKS          0x168
#define JFG_DOG_HOVER_FUEL_THRESH_INIT   0x258
#define JFG_DOG_HOVER_FUEL_STEP          0x3C
#define JFG_DOG_HOVER_SFX_BASE           0x169
#define JFG_DOG_HOVER_JET_MASK           0x0F
#define JFG_DOG_ATTITUDE_PITCH_MULT      3.0f
#define JFG_DOG_ATTITUDE_PITCH_MAX       3.0f
#define JFG_DOG_THRUSTER_SCALE_MULT      1400.0f

#define JFG_DOG_ANIM_IDLE                0
#define JFG_DOG_ANIM_WALK                1
#define JFG_DOG_ANIM_RUN                 2
#define JFG_DOG_ANIM_WALK_BACK           3
#define JFG_DOG_ANIM_JUMP                5
#define JFG_DOG_ANIM_FIDGET_BASE         9
#define JFG_DOG_ANIM_FIDGET_MAX          0x0D
#define JFG_DOG_ANIM_FALL                0x10
#define JFG_DOG_ANIM_HOVER               0x13
#define JFG_DOG_ANIM_SWIM_MOVE           0x14
#define JFG_DOG_ANIM_SWIM_IDLE           0x15
#define JFG_DOG_ANIM_ALT_JUMP            0x18
#define JFG_DOG_ANIM_PHASE_QUARTER       0.25f

/* Bone override command IDs written to gMod017_dogcontrol_bss_6. */
#define JFG_DOG_BONE_CMD_SWIM_ROLL       0x04
#define JFG_DOG_BONE_CMD_JET_FLAME_L     0x0C
#define JFG_DOG_BONE_CMD_JET_WING_L      0x10
#define JFG_DOG_BONE_CMD_JET_FLAME_R     0x1E
#define JFG_DOG_BONE_CMD_JET_THRUST_L    0x22
#define JFG_DOG_BONE_CMD_AIM_PITCH       0x30
#define JFG_DOG_BONE_CMD_AIM_YAW         0x32
#define JFG_DOG_BONE_CMD_HEAD_PITCH_ALT  0x36
#define JFG_DOG_BONE_CMD_HEAD_YAW_ALT    0x38
#define JFG_DOG_BONE_CMD_HEAD_PITCH      0x5A
#define JFG_DOG_BONE_CMD_HEAD_YAW        0x5C
#define JFG_DOG_BONE_CMD_JET_FLAME_L2    0x7E
#define JFG_DOG_BONE_CMD_JET_WING_L2     0x82
#define JFG_DOG_BONE_CMD_JET_FLAME_R2    0x90
#define JFG_DOG_BONE_CMD_JET_WING_R2     0x94

/* 5-byte animation remapping entry in mod_017_dogcontrol (.data at 0x8105A2F0). */
typedef struct JfgDogAnimEntry {
    u8 light_anim;
    u8 lock_heavy_anim;
    u8 heavy_anim;
    u8 reserved_03;
    u8 reserved_04;
} JfgDogAnimEntry;

STATIC_ASSERT(sizeof(JfgDogAnimEntry) == 5, "JfgDogAnimEntry must be 5 bytes");

/* Key binding table pointed to by controlModeKeys. */
typedef struct Wave8ModsObjectsJfgDogControlModeKeys {
    u32 reserved_00[3];     /* 0x00..0x0B */
    u32 jump_key;           /* 0x0C */
    u32 hover_boost_key;    /* 0x10 */
    u32 reserved_14[2];     /* 0x14..0x1B */
    u32 zoom_in_key;        /* 0x1C */
    u32 zoom_out_key;       /* 0x20 */
} Wave8ModsObjectsJfgDogControlModeKeys;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogControlModeKeys, jump_key) == 0x0C, "JfgDogControlModeKeys.jump_key mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogControlModeKeys, hover_boost_key) == 0x10, "JfgDogControlModeKeys.hover_boost_key mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogControlModeKeys, zoom_in_key) == 0x1C, "JfgDogControlModeKeys.zoom_in_key mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogControlModeKeys, zoom_out_key) == 0x20, "JfgDogControlModeKeys.zoom_out_key mismatch");

/* Collision rig floor/wall/ceiling masks at ctrl->rig (+0x360). */
typedef struct Wave8ModsObjectsJfgDogCollisionRig {
    u8 reserved_00[5];      /* 0x00..0x04 */
    u8 floor_mask;          /* 0x05 */
} Wave8ModsObjectsJfgDogCollisionRig;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCollisionRig, floor_mask) == 0x05, "JfgDogCollisionRig.floor_mask mismatch");

/* Character weapon state returned by mainGetGameCharacter(). */
typedef struct Wave8ModsObjectsJfgDogCharState {
    u8 reserved_00[0x70];   /* 0x00..0x6F */
    u8 current_weapon;      /* 0x70 */
} Wave8ModsObjectsJfgDogCharState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCharState, current_weapon) == 0x70, "JfgDogCharState.current_weapon mismatch");

/* Active level header slice returned by levelGetLevel(). */
typedef struct Wave8ModsObjectsJfgDogLevelHeader {
    u8 reserved_00[0xE2];   /* 0x00..0xE1 */
    u8 world_id;            /* 0xE2 */
} Wave8ModsObjectsJfgDogLevelHeader;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogLevelHeader, world_id) == 0xE2, "JfgDogLevelHeader.world_id mismatch");

/* Lupus player world object slice passed as arg0 to dogcontrol_step_*. */
typedef struct Wave8ModsObjectsJfgDogActorObjV2 {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 flags_06;           /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[4];      /* 0x18..0x1B */
    Vec3f vel;              /* 0x1C..0x27 */
    f32 anim_frame;         /* 0x28 */
    u8 reserved_2C[0x0F];   /* 0x2C..0x3A */
    s8 anim_id;             /* 0x3B */
    u8 reserved_3C[0x48];   /* 0x3C..0x83 */
    s32 runtime_flags;      /* 0x84 */
} Wave8ModsObjectsJfgDogActorObjV2;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObjV2, pos) == 0x0C, "JfgDogActorObj.pos mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObjV2, vel) == 0x1C, "JfgDogActorObj.vel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObjV2, anim_frame) == 0x28, "JfgDogActorObj.anim_frame mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObjV2, anim_id) == 0x3B, "JfgDogActorObj.anim_id mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObjV2, runtime_flags) == 0x84, "JfgDogActorObj.runtime_flags mismatch");

/* Lupus player controller runtime state passed as arg1 to dogcontrol_step_*. */
typedef struct Wave8ModsObjectsJfgDogCtrlState {
    s8 player_id;                   /* 0x00 */
    s8 char_slot;                   /* 0x01 */
    u8 in_water;                    /* 0x02 */
    u8 no_splash;                   /* 0x03 */
    f32 forward_vel;                /* 0x04 */
    f32 side_speed;                 /* 0x08 */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    f32 side_vel;                   /* 0x10 */
    u8 reserved_14[0x28];           /* 0x14..0x3B */
    Vec3f prev_pos;                 /* 0x3C..0x47 */
    u8 reserved_48[0x18];           /* 0x48..0x5F */
    f32 water_depth;                /* 0x60 */
    u8 reserved_64[0x08];           /* 0x64..0x6B */
    f32 slide_vel_x;                /* 0x6C */
    f32 slide_vel_z;                /* 0x70 */
    f32 prev_vel_y;                 /* 0x74 */
    u8 reserved_78[0x8C];           /* 0x78..0x103 */
    s16 aim_exit_yaw;               /* 0x104 */
    u8 reserved_106[0x07];          /* 0x106..0x10C */
    u8 pad_active;                  /* 0x10D */
    u8 reserved_10E[0x0E];          /* 0x10E..0x11B */
    s16 facing_yaw;                 /* 0x11C */
    s16 turn_vel_11E;               /* 0x11E */
    s16 attitude_pitch;             /* 0x120 */
    u8 reserved_122[0x06];          /* 0x122..0x127 */
    s16 swim_yaw;                   /* 0x128 */
    s16 swim_pitch;                 /* 0x12A */
    s16 swim_roll;                  /* 0x12C */
    u8 reserved_12E[0x0E];          /* 0x12E..0x13B */
    s16 platform_yaw;               /* 0x13C */
    u8 apply_platform_yaw;          /* 0x13E */
    u8 reserved_13F[0x0A];          /* 0x13F..0x148 */
    s8 slide_timer;                 /* 0x149 */
    s8 jet_active_mask;             /* 0x14A */
    s8 hover_locked;                /* 0x14B */
    u8 reserved_14C[0x44];          /* 0x14C..0x18F */
    s8 fall_damage;                 /* 0x190 */
    u8 reserved_191[0x07];          /* 0x191..0x197 */
    u8 fade_block_198;              /* 0x198 */
    s8 ground_contact;              /* 0x199 */
    u8 reserved_19A[0x04];          /* 0x19A..0x19D */
    s8 swim_active_flag;            /* 0x19E */
    u8 transformer_active;          /* 0x19F */
    u8 reserved_1A0[0x26];          /* 0x1A0..0x1C5 */
    s16 aim_world_yaw;              /* 0x1C6 */
    s16 aim_world_pitch;            /* 0x1C8 */
    s16 aim_world_yaw_prev;         /* 0x1CA */
    s16 aim_world_pitch_prev;       /* 0x1CC */
    s16 aim_yaw_cur;                /* 0x1CE */
    s16 aim_pitch_cur;              /* 0x1D0 */
    u8 reserved_1D2[0x06];          /* 0x1D2..0x1D7 */
    s16 aim_delta_yaw;              /* 0x1D8 */
    s16 aim_delta_pitch;            /* 0x1DA */
    s16 aim_yaw_lag;                /* 0x1DC */
    s16 aim_pitch_lag;              /* 0x1DE */
    s16 aim_pitch_smoothed;         /* 0x1E0 */
    s16 aim_pitch_bias;             /* 0x1E2 */
    u8 reserved_1E4[0x08];          /* 0x1E4..0x1EB */
    f32 zoom_factor;                /* 0x1EC */
    u8 reserved_1F0[0x04];          /* 0x1F0..0x1F3 */
    s8 target_lock_flag;            /* 0x1F4 */
    s8 recoil_decay_timer;          /* 0x1F5 */
    s8 osc_timer;                   /* 0x1F6 */
    s8 osc_amp;                     /* 0x1F7 */
    u8 reserved_1F8;                /* 0x1F8 */
    u8 fade_block_1F9;              /* 0x1F9 */
    u8 fade_block_1FA;              /* 0x1FA */
    u8 reserved_1FB[0x159];         /* 0x1FB..0x353 */
    f32 move_offset_x;              /* 0x354 */
    u8 reserved_358[0x04];          /* 0x358..0x35B */
    f32 move_offset_z;              /* 0x35C */
    Wave8ModsObjectsJfgDogCollisionRig *rig;        /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x1AC];         /* 0x364..0x50F */
#else
    u8 reserved_364[0x1A8];
#endif
    OpaquePtr platform_obj;         /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x0C];          /* 0x514..0x51F */
#else
    u8 reserved_514[0x08];
#endif
    s32 track_flags;                /* 0x520 */
    u8 reserved_524[0x0E];          /* 0x524..0x531 */
    u8 rig_active_mask;             /* 0x532 */
    u8 reserved_533;                /* 0x533 */
    u8 no_jump;                     /* 0x534 */
    u8 reserved_535[0x0C];          /* 0x535..0x540 */
    u8 aim_flash_flags;             /* 0x541 */
    u8 reserved_542[0x26];          /* 0x542..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 walking_back;                /* 0x569 */
    u8 prev_move_state;             /* 0x56A */
    u8 reserved_56B[0x0B];          /* 0x56B..0x575 */
    s8 turn_anim_state;             /* 0x576 */
    u8 reserved_577[0x03];          /* 0x577..0x579 */
    s8 jump_charge;                 /* 0x57A */
    u8 jump_hold_frames;            /* 0x57B */
    f32 jump_start_y;               /* 0x57C */
    u8 reserved_580[0x0C];          /* 0x580..0x58B */
    s16 hover_fuel;                 /* 0x58C */
    s8 hover_state;                 /* 0x58E */
    s8 hover_boost_timer;           /* 0x58F */
    s8 hover_cooldown_timer;        /* 0x590 */
    s8 hover_osc_phase;             /* 0x591 */
    s16 hover_hud_timer;            /* 0x592 */
    f32 hover_thrust;               /* 0x594 */
    u8 reserved_598[0x30];          /* 0x598..0x5C7 */
    s16 invuln_timer;               /* 0x5C8 */
    u8 reserved_5CA[0x12];          /* 0x5CA..0x5DB */
    s32 land_snd_handle;            /* 0x5DC */
} Wave8ModsObjectsJfgDogCtrlState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, forward_vel) == 0x04, "JfgDogCtrlState.forward_vel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, side_speed) == 0x08, "JfgDogCtrlState.side_speed mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, side_vel) == 0x10, "JfgDogCtrlState.side_vel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, prev_pos) == 0x3C, "JfgDogCtrlState.prev_pos mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, water_depth) == 0x60, "JfgDogCtrlState.water_depth mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, slide_vel_x) == 0x6C, "JfgDogCtrlState.slide_vel_x mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, prev_vel_y) == 0x74, "JfgDogCtrlState.prev_vel_y mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, aim_exit_yaw) == 0x104, "JfgDogCtrlState.aim_exit_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, pad_active) == 0x10D, "JfgDogCtrlState.pad_active mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, facing_yaw) == 0x11C, "JfgDogCtrlState.facing_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, attitude_pitch) == 0x120, "JfgDogCtrlState.attitude_pitch mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, swim_yaw) == 0x128, "JfgDogCtrlState.swim_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, swim_roll) == 0x12C, "JfgDogCtrlState.swim_roll mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, platform_yaw) == 0x13C, "JfgDogCtrlState.platform_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, apply_platform_yaw) == 0x13E, "JfgDogCtrlState.apply_platform_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, slide_timer) == 0x149, "JfgDogCtrlState.slide_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, jet_active_mask) == 0x14A, "JfgDogCtrlState.jet_active_mask mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_locked) == 0x14B, "JfgDogCtrlState.hover_locked mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, fall_damage) == 0x190, "JfgDogCtrlState.fall_damage mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, ground_contact) == 0x199, "JfgDogCtrlState.ground_contact mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, transformer_active) == 0x19F, "JfgDogCtrlState.transformer_active mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, aim_world_yaw) == 0x1C6, "JfgDogCtrlState.aim_world_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, aim_yaw_cur) == 0x1CE, "JfgDogCtrlState.aim_yaw_cur mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, aim_delta_yaw) == 0x1D8, "JfgDogCtrlState.aim_delta_yaw mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, aim_yaw_lag) == 0x1DC, "JfgDogCtrlState.aim_yaw_lag mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, zoom_factor) == 0x1EC, "JfgDogCtrlState.zoom_factor mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, target_lock_flag) == 0x1F4, "JfgDogCtrlState.target_lock_flag mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, recoil_decay_timer) == 0x1F5, "JfgDogCtrlState.recoil_decay_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, osc_timer) == 0x1F6, "JfgDogCtrlState.osc_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, fade_block_1FA) == 0x1FA, "JfgDogCtrlState.fade_block_1FA mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, move_offset_x) == 0x354, "JfgDogCtrlState.move_offset_x mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, move_offset_z) == 0x35C, "JfgDogCtrlState.move_offset_z mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, rig) == 0x360, "JfgDogCtrlState.rig mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, platform_obj) == 0x510, "JfgDogCtrlState.platform_obj mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, track_flags) == 0x520, "JfgDogCtrlState.track_flags mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, rig_active_mask) == 0x532, "JfgDogCtrlState.rig_active_mask mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, no_jump) == 0x534, "JfgDogCtrlState.no_jump mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, aim_flash_flags) == 0x541, "JfgDogCtrlState.aim_flash_flags mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, move_state) == 0x568, "JfgDogCtrlState.move_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, walking_back) == 0x569, "JfgDogCtrlState.walking_back mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, prev_move_state) == 0x56A, "JfgDogCtrlState.prev_move_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, turn_anim_state) == 0x576, "JfgDogCtrlState.turn_anim_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, jump_charge) == 0x57A, "JfgDogCtrlState.jump_charge mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, jump_hold_frames) == 0x57B, "JfgDogCtrlState.jump_hold_frames mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, jump_start_y) == 0x57C, "JfgDogCtrlState.jump_start_y mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_fuel) == 0x58C, "JfgDogCtrlState.hover_fuel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_state) == 0x58E, "JfgDogCtrlState.hover_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_boost_timer) == 0x58F, "JfgDogCtrlState.hover_boost_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_cooldown_timer) == 0x590, "JfgDogCtrlState.hover_cooldown_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_osc_phase) == 0x591, "JfgDogCtrlState.hover_osc_phase mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_hud_timer) == 0x592, "JfgDogCtrlState.hover_hud_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, hover_thrust) == 0x594, "JfgDogCtrlState.hover_thrust mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, invuln_timer) == 0x5C8, "JfgDogCtrlState.invuln_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogCtrlState, land_snd_handle) == 0x5DC, "JfgDogCtrlState.land_snd_handle mismatch");

/*
 * TODO: The following 4 read-only overlay tables in mod_017_dogcontrol are not yet
 * named in config/symbol_addrs.txt (they precede gMod017_dogcontrol_data_1 at 0x8105A760):
 * - 0x8105A2F0: 29 x 5-byte animation remapping table
 * - 0x8105A384: 24 x f32 default animation speed table
 * - 0x8105A3E4: 28 x f32 char_slot==6 animation speed table
 * - 0x8105A484: 3 x s32 landing surface runtime_flags table
 */
static const JfgDogAnimEntry sDogAnimMapTable[29] = {
    {  0,  0,  0, 0, 0 }, {  1,  1,  1, 0, 0 }, {  2,  2,  2, 0, 0 },
    {  3,  3,  3, 0, 0 }, {  4,  4,  4, 0, 0 }, {  5,  5,  5, 0, 0 },
    {  6,  6,  6, 0, 0 }, {  7,  7,  7, 0, 0 }, {  8,  8,  8, 0, 0 },
    {  9, 18,  9, 0, 0 }, { 10, 18, 10, 0, 0 }, { 11, 18, 11, 0, 0 },
    { 12, 18, 12, 0, 0 }, { 13, 18, 13, 0, 0 }, { 14, 14, 14, 0, 0 },
    { 15, 15, 15, 0, 0 }, { 16, 16, 16, 0, 0 }, { 17, 17, 17, 0, 0 },
    {  9, 18,  9, 0, 0 }, { 19, 19, 19, 0, 0 }, { 20, 20, 20, 0, 0 },
    { 21, 21, 21, 0, 0 }, { 22, 22, 22, 0, 0 }, { 23, 23, 23, 0, 0 },
    { 24, 24, 24, 0, 0 }, { 25, 25, 25, 0, 0 }, { 26, 26, 26, 0, 0 },
    { 27, 27, 27, 0, 0 }, { 28, 28, 28, 0, 0 }
};

static const f32 sDogAnimSpeedsDefault[24] = {
    0.0140f, 0.0110f, 0.0070f, 0.0140f, 0.0120f, 0.0200f, 0.0167f, 0.0100f,
    0.0250f, 0.0050f, 0.0075f, 0.0050f, 0.0050f, 0.0200f, 0.0200f, 0.0050f,
    0.0100f, 0.0334f, 0.0050f, 0.0100f, 0.0100f, 0.0200f, 0.0100f, 0.0067f
};

static const f32 sDogAnimSpeedsAltForm[28] = {
    0.0150f, 0.0175f, 0.0200f, 0.0150f, 0.0120f, 0.0200f, 0.0210f, 0.0120f,
    0.0250f, 0.0150f, 0.0150f, 0.0150f, 0.0150f, 0.0150f, 0.0200f, 0.0050f,
    0.0200f, 0.0250f, 0.0150f, 0.0220f, 0.0120f, 0.0170f, 0.0100f, 0.0067f,
    0.0200f, 0.0500f, 0.0500f, 0.0200f
};

static const s32 sDogLandingSurfaceFlags[3] = {
    0x00000008, 0x00000010, 0x00000040
};

/* Zero-cast ABI adapters and shared utilities for Lupus control. */
static inline s32 jfgDogF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 jfgDogS32BitsToF32(s32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline const Wave8ModsObjectsJfgDogControlModeKeys *jfgDogGetControlModeKeys(void) {
    return (const Wave8ModsObjectsJfgDogControlModeKeys *)(uintptr_t)controlModeKeys;
}

static inline const Wave8ModsObjectsJfgDogLevelHeader *jfgDogGetLevelHeader(void) {
    void *raw = levelGetLevel();
    return raw;
}

static inline Wave8ModsObjectsJfgDogCharState *jfgDogGetGameCharacter(s8 player_id, s8 char_slot) {
    return mainGetGameCharacter((s32)player_id, (s32)char_slot);
}

static inline s32 jfgDogGetWorldLandingFlag(u8 world_id) {
    return sDogLandingSurfaceFlags[world_id];
}

static inline const JfgDogAnimEntry *jfgDogGetAnimMapTable(void) {
    return sDogAnimMapTable;
}

static inline f32 jfgDogGetAnimSpeed(s8 char_slot, s8 cur_anim) {
    if (char_slot == JFG_DOG_CHAR_ALT_FORM) {
        return sDogAnimSpeedsAltForm[cur_anim];
    }
    return sDogAnimSpeedsDefault[cur_anim];
}

/*
 * TODO: jfg_overlay_globals.h types gMod017_dogcontrol_data_1..4 as scalar s32
 * instead of 8-element f32 swim turn/lag curve arrays.
 */
static inline const f32 *jfgDogGetSwimCurve1(void) {
    const void *raw = &gMod017_dogcontrol_data_1;
    return raw;
}

static inline const f32 *jfgDogGetSwimCurve2(void) {
    const void *raw = &gMod017_dogcontrol_data_2;
    return raw;
}

static inline const f32 *jfgDogGetSwimCurve3(void) {
    const void *raw = &gMod017_dogcontrol_data_3;
    return raw;
}

static inline const f32 *jfgDogGetSwimCurve4(void) {
    const void *raw = &gMod017_dogcontrol_data_4;
    return raw;
}

static inline s16 *jfgDogBoneCursorGet(void) {
    return gMod017_dogcontrol_bss_6;
}

static inline void jfgDogBoneCursorSet(s16 *cursor) {
    gMod017_dogcontrol_bss_6 = cursor;
}

static inline void jfgDogStep2(Wave8ModsObjectsJfgDogActorObjV2 *obj, Wave8ModsObjectsJfgDogCtrlState *ctrl, f32 prev_frame, f32 anim_speed) {
    void *ctrl_raw = ctrl;
    dogcontrol_step_2(obj, ctrl_raw, prev_frame, anim_speed);
}

static inline void jfgDogStep5(Wave8ModsObjectsJfgDogActorObjV2 *obj, Wave8ModsObjectsJfgDogCtrlState *ctrl, f32 dt) {
    void *obj_raw = obj;
    void *ctrl_raw = ctrl;
    dogcontrol_step_5(obj_raw, ctrl_raw, dt);
}

static inline void jfgDogStep10(Wave8ModsObjectsJfgDogCtrlState *ctrl, s16 roll, s16 head_pitch, s16 head_yaw) {
    void *ctrl_raw = ctrl;
    dogcontrol_step_10(ctrl_raw, roll, head_pitch, head_yaw);
}

static inline s16 jfgDogStep14(Wave8ModsObjectsJfgDogCtrlState *ctrl, f32 *out_phase) {
    void *ctrl_raw = ctrl;
    return dogcontrol_step_14(ctrl_raw, out_phase);
}

static inline void jfgDogStep15(Wave8ModsObjectsJfgDogActorObjV2 *obj, Wave8ModsObjectsJfgDogCtrlState *ctrl, s32 anim_state, f32 anim_phase) {
    void *ctrl_raw = ctrl;
    dogcontrol_step_15(obj, ctrl_raw, anim_state, jfgDogF32ToS32Bits(anim_phase));
}

static inline s32 jfgDogControlGetManualAim(
    Wave8ModsObjectsJfgDogActorObjV2 *obj,
    Wave8ModsObjectsJfgDogCtrlState *ctrl,
    s16 h_range,
    s16 v_range,
    s32 v_min,
    s32 v_max,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 dt
) {
    return controlGetManualAim(
        (s32)(intptr_t)obj,
        ctrl,
        h_range,
        v_range,
        v_min,
        v_max,
        out_yaw,
        out_pitch,
        dt
    );
}

static inline void jfgDogControlWalkingBack(
    Wave8ModsObjectsJfgDogActorObjV2 *obj,
    Wave8ModsObjectsJfgDogCtrlState *ctrl,
    f32 *stick_mag,
    s16 stick_yaw,
    s16 stop_yaw,
    s16 start_yaw,
    f32 fwd_max,
    f32 back_max
) {
    controlWalkingBack(
        (s32)(intptr_t)obj,
        ctrl,
        stick_mag,
        (s32)stick_yaw,
        stop_yaw,
        start_yaw,
        fwd_max,
        back_max
    );
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B30_H */
