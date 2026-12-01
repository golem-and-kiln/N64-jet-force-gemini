#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B27_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B27_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * mod_objects_5_extra.c, mod_objects_5_helpers.c, and mod_objects_5_ops.c
 * (batch wave8_mods_objects_b27).
 *
 * TODO (shared header / symbol_addrs.txt notes):
 * - gMod016_boycontrol_data_2 (0x81051D68) stores 5-byte JfgBoyB27AnimEntry
 *   records (0x104 bytes total), immediately followed at +0x104 (0x81051E6C)
 *   by the f32 animation speed table; declare a dedicated symbol for 0x81051E6C
 *   and type gMod016_boycontrol_data_2 as JfgBoyB27AnimEntry[] in overlay headers.
 * - gMod016_boycontrol_data_1, gMod016_boycontrol_data_6, gMod016_boycontrol_data_7
 *   are transition/velocity curve tables typed as scalar s32 in jfg_overlay_globals.h.
 */

/* Boy player movement state IDs stored in ctrl->move_state. */
typedef enum JfgBoyB27MoveState {
    JFG_BOY_B27_STATE_IDLE     = 0,
    JFG_BOY_B27_STATE_WALK     = 1,
    JFG_BOY_B27_STATE_FALL     = 3,
    JFG_BOY_B27_STATE_SWIM     = 4,
    JFG_BOY_B27_STATE_AIM_LOCK = 5,
    JFG_BOY_B27_STATE_HANG     = 7,
    JFG_BOY_B27_STATE_SLIDE    = 8
} JfgBoyB27MoveState;

/* Boy animation command IDs passed to boycontrol_step_16 / switched in boycontrol_step_17. */
typedef enum JfgBoyB27AnimId {
    JFG_BOY_B27_ANIM_NONE               = -1,
    JFG_BOY_B27_ANIM_IDLE               = 0,
    JFG_BOY_B27_ANIM_WALK               = 1,
    JFG_BOY_B27_ANIM_RUN                = 2,
    JFG_BOY_B27_ANIM_WALK_BACK          = 3,
    JFG_BOY_B27_ANIM_CROUCH_IDLE        = 4,
    JFG_BOY_B27_ANIM_CROUCH_HOLD        = 5,
    JFG_BOY_B27_ANIM_STAND_FROM_CRAWL   = 8,
    JFG_BOY_B27_ANIM_STRAFE_LEFT        = 9,
    JFG_BOY_B27_ANIM_STRAFE_RIGHT       = 10,
    JFG_BOY_B27_ANIM_STRAFE_R_FAST      = 11,
    JFG_BOY_B27_ANIM_STRAFE_R_AIM       = 12,
    JFG_BOY_B27_ANIM_AIM_CROUCH_FAST    = 13,
    JFG_BOY_B27_ANIM_AIM_CROUCH_FINISH  = 14,
    JFG_BOY_B27_ANIM_TURN_OR_BRAKE      = 15,
    JFG_BOY_B27_ANIM_FIDGET_MIN         = 16,
    JFG_BOY_B27_ANIM_FIDGET_17          = 17,
    JFG_BOY_B27_ANIM_FIDGET_LOCK        = 18,
    JFG_BOY_B27_ANIM_FIDGET_MAX         = 19,
    JFG_BOY_B27_ANIM_FIDGET_20          = 20,
    JFG_BOY_B27_ANIM_LAND_ACTION        = 21,
    JFG_BOY_B27_ANIM_CRAWL_IDLE         = 22,
    JFG_BOY_B27_ANIM_FALL               = 24,
    JFG_BOY_B27_ANIM_IDLE_ALT_26        = 26,
    JFG_BOY_B27_ANIM_FIDGET_27          = 27,
    JFG_BOY_B27_ANIM_IDLE_ALT_28        = 28,
    JFG_BOY_B27_ANIM_WALK_ALT_29        = 29,
    JFG_BOY_B27_ANIM_RUN_ALT_30         = 30,
    JFG_BOY_B27_ANIM_STRAFE_ALT_31      = 31,
    JFG_BOY_B27_ANIM_STRAFE_ALT_32      = 32,
    JFG_BOY_B27_ANIM_CROUCH_ALT_33      = 33,
    JFG_BOY_B27_ANIM_RUN_ALT_34         = 34,
    JFG_BOY_B27_ANIM_WALK_ALT_35        = 35,
    JFG_BOY_B27_ANIM_IDLE_ALT_36        = 36,
    JFG_BOY_B27_ANIM_SWIM_MOVE          = 37,
    JFG_BOY_B27_ANIM_SWIM_TREAD         = 38,
    JFG_BOY_B27_ANIM_SIDEKICK_LOCK      = 39,
    JFG_BOY_B27_ANIM_LEDGE_GRAB         = 40,
    JFG_BOY_B27_ANIM_LEDGE_PULL_UP      = 41,
    JFG_BOY_B27_ANIM_LEDGE_CLIMB        = 42,
    JFG_BOY_B27_ANIM_TELEPORT_POSE      = 43,
    JFG_BOY_B27_ANIM_CROUCH_ALT_44      = 44,
    JFG_BOY_B27_ANIM_FIDGET_45          = 45,
    JFG_BOY_B27_ANIM_LAND_ACTION_ALT_46 = 46,
    JFG_BOY_B27_ANIM_STRAFE_ALT_47      = 47,
    JFG_BOY_B27_ANIM_STRAFE_ALT_48      = 48,
    JFG_BOY_B27_ANIM_STRAFE_L_FAST      = 49,
    JFG_BOY_B27_ANIM_STRAFE_L_AIM       = 50
} JfgBoyB27AnimId;

/* Directional strafe state values stored in ctrl->strafe_dir_584. */
typedef enum JfgBoyB27StrafeDir {
    JFG_BOY_B27_STRAFE_NONE       = 0,
    JFG_BOY_B27_STRAFE_FAST_LEFT  = 1,
    JFG_BOY_B27_STRAFE_FAST_RIGHT = 2,
    JFG_BOY_B27_STRAFE_AIM_LEFT   = 3,
    JFG_BOY_B27_STRAFE_AIM_RIGHT  = 4
} JfgBoyB27StrafeDir;

/* Input, aiming, physics, and animation constants. */
#define JFG_BOY_B27_KEY_AIM_HOLD         0x10U
#define JFG_BOY_B27_WEAPON_SNIPER        7U
#define JFG_BOY_B27_YAW_HALF_TURN        0x8000
#define JFG_BOY_B27_AIM_FOV_STEP         ((s16)0x0E38)
#define JFG_BOY_B27_AIM_V_MIN            (-0x2AAA)
#define JFG_BOY_B27_AIM_V_MAX            0x2AAA
#define JFG_BOY_B27_JOY_MAX_MAG          65.0f
#define JFG_BOY_B27_AIM_MOVE_MAX         3.0f
#define JFG_BOY_B27_STRAFE_MAX           2.5f
#define JFG_BOY_B27_WALK_SPEED_THRESH    1.75f
#define JFG_BOY_B27_RUN_SPEED_THRESH     3.5f
#define JFG_BOY_B27_STRAFE_ANIM_PHASE    0.25f
#define JFG_BOY_B27_CROUCH_STOP_PHASE    0.75f
#define JFG_BOY_B27_ANIM_END_PHASE       1.0f
#define JFG_BOY_B27_HANG_STICK_MIN       2.0f
#define JFG_BOY_B27_SLIDE_IMPULSE_SCALE  2.0f
#define JFG_BOY_B27_SLIDE_TIMER_TICKS    8
#define JFG_BOY_B27_TILT_CMD_LEAN        0x44
#define JFG_BOY_B27_ANIM_SPEED_OFFSET_W  (0x104 / 4)

/* Collision rig surface contact masks at ctrl->rig (+0x360). */
typedef struct JfgBoyB27CollisionRig {
    u8 reserved_00[5];  /* TODO: verify rig bytes 0x00..0x04 */
    u8 floor_mask;      /* 0x05 */
    u8 wall_mask;       /* 0x06 */
} JfgBoyB27CollisionRig;

STATIC_ASSERT(offsetof(JfgBoyB27CollisionRig, floor_mask) == 0x05, "JfgBoyB27CollisionRig.floor_mask mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27CollisionRig, wall_mask) == 0x06, "JfgBoyB27CollisionRig.wall_mask mismatch");

/* Game character state returned by mainGetGameCharacter(). */
typedef struct JfgBoyB27CharState {
    u8 reserved_00[0x70]; /* TODO: verify character bytes 0x00..0x6F */
    u8 current_weapon;    /* 0x70 */
} JfgBoyB27CharState;

STATIC_ASSERT(offsetof(JfgBoyB27CharState, current_weapon) == 0x70, "JfgBoyB27CharState.current_weapon mismatch");

/* Control-mode key binding table referenced by controlModeKeys (0x800A18B0). */
typedef struct JfgBoyB27ModeKeyTable {
    u32 reserved_00;      /* TODO: verify key table entry 0x00 */
    u32 reserved_04;      /* TODO: verify key table entry 0x04 */
    u32 reserved_08;      /* TODO: verify key table entry 0x08 */
    u32 jump_key;         /* 0x0C */
    u32 action_key;       /* 0x10 */
    u32 strafe_left_key;  /* 0x14 */
    u32 strafe_right_key; /* 0x18 */
    u32 zoom_in_key;      /* 0x1C */
    u32 zoom_out_key;     /* 0x20 */
} JfgBoyB27ModeKeyTable;

STATIC_ASSERT(offsetof(JfgBoyB27ModeKeyTable, jump_key) == 0x0C, "JfgBoyB27ModeKeyTable.jump_key mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27ModeKeyTable, action_key) == 0x10, "JfgBoyB27ModeKeyTable.action_key mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27ModeKeyTable, strafe_left_key) == 0x14, "JfgBoyB27ModeKeyTable.strafe_left_key mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27ModeKeyTable, strafe_right_key) == 0x18, "JfgBoyB27ModeKeyTable.strafe_right_key mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27ModeKeyTable, zoom_in_key) == 0x1C, "JfgBoyB27ModeKeyTable.zoom_in_key mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27ModeKeyTable, zoom_out_key) == 0x20, "JfgBoyB27ModeKeyTable.zoom_out_key mismatch");

/* 5-byte animation/rig mapping entry at gMod016_boycontrol_data_2 (0x81051D68). */
typedef struct JfgBoyB27AnimEntry {
    u8 light_anim;       /* 0x00: animation index when unarmed or light weapon */
    u8 lock_heavy_anim;  /* 0x01: animation index when target-locked with heavy gun */
    u8 heavy_anim;       /* 0x02: animation index when holding object or heavy gun */
    u8 default_rig;      /* 0x03: control rig index */
    u8 lock_heavy_rig;   /* 0x04: control rig index when target-locked with heavy gun */
} JfgBoyB27AnimEntry;

STATIC_ASSERT(sizeof(JfgBoyB27AnimEntry) == 5, "JfgBoyB27AnimEntry must be 5 bytes");

/* Boy actor object slice passed to boycontrol_step_* functions. */
typedef struct JfgBoyB27Object {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    u8 reserved_06[0x06];   /* TODO: verify object bytes 0x06..0x0B */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x04];   /* TODO: verify object bytes 0x18..0x1B */
    Vec3f vel;              /* 0x1C..0x27 */
    f32 anim_frame;         /* 0x28 */
    u8 reserved_2C[0x0F];   /* TODO: verify object bytes 0x2C..0x3A */
    s8 anim_id;             /* 0x3B */
} JfgBoyB27Object;

STATIC_ASSERT(offsetof(JfgBoyB27Object, pos) == 0x0C, "JfgBoyB27Object.pos mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Object, vel) == 0x1C, "JfgBoyB27Object.vel mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Object, anim_frame) == 0x28, "JfgBoyB27Object.anim_frame mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Object, anim_id) == 0x3B, "JfgBoyB27Object.anim_id mismatch");

/* Boy player controller state slice passed to boycontrol_step_* functions. */
typedef struct JfgBoyB27Ctrl {
    s8 player_id;                   /* 0x000 */
    s8 char_slot;                   /* 0x001 */
    u8 reserved_002[0x02];          /* TODO: verify bytes 0x002..0x003 */
    f32 forward_vel;                /* 0x004 */
    f32 vel_z_08;                   /* 0x008 */
    u8 reserved_00C[0x04];          /* TODO: verify bytes 0x00C..0x00F */
    f32 side_vel;                   /* 0x010 */
    u8 reserved_014[0x58];          /* TODO: verify bytes 0x014..0x06B */
    f32 slide_vel_x;                /* 0x06C */
    f32 slide_vel_z;                /* 0x070 */
    u8 reserved_074[0x90];          /* TODO: verify bytes 0x074..0x103 */
    s16 aim_exit_yaw_104;           /* 0x104 */
    u8 reserved_106[0x07];          /* TODO: verify bytes 0x106..0x10C */
    u8 cam_flags_10D;               /* 0x10D */
    u8 reserved_10E[0x0E];          /* TODO: verify bytes 0x10E..0x11B */
    s16 facing_yaw;                 /* 0x11C */
    u8 reserved_11E[0x20];          /* TODO: verify bytes 0x11E..0x13D */
    s8 half_turn_active;            /* 0x13E */
    u8 reserved_13F[0x0A];          /* TODO: verify bytes 0x13F..0x148 */
    s8 slide_timer;                 /* 0x149 */
    s8 jet_active_mask;             /* 0x14A */
    s8 jet_locked_14B;              /* 0x14B */
    u8 reserved_14C[0x24];          /* TODO: verify bytes 0x14C..0x16F */
    f32 hang_vel_x_170;             /* 0x170 */
    f32 hang_vel_z_174;             /* 0x174 */
    f32 hang_top_y_178;             /* 0x178 */
    s16 hang_yaw_step_17C;          /* 0x17C */
    u8 reserved_17E[0x06];          /* TODO: verify bytes 0x17E..0x183 */
    s8 can_hang_184;                /* 0x184 */
    u8 reserved_185[0x0F];          /* TODO: verify bytes 0x185..0x193 */
    s8 zero_gravity;                /* 0x194 */
    u8 reserved_195[0x03];          /* TODO: verify bytes 0x195..0x197 */
    u8 lock_flag_198;               /* 0x198 */
    u8 reserved_199[0x06];          /* TODO: verify bytes 0x199..0x19E */
    u8 lock_flag_19F;               /* 0x19F */
    u8 reserved_1A0[0x26];          /* TODO: verify bytes 0x1A0..0x1C5 */
    s16 aim_world_yaw_1C6;          /* 0x1C6 */
    s16 aim_world_pitch_1C8;        /* 0x1C8 */
    s16 aim_world_yaw_prev_1CA;     /* 0x1CA */
    s16 aim_world_pitch_prev_1CC;   /* 0x1CC */
    s16 aim_yaw_cur_1CE;            /* 0x1CE */
    s16 aim_pitch_cur_1D0;          /* 0x1D0 */
    u8 reserved_1D2[0x0A];          /* TODO: verify bytes 0x1D2..0x1DB */
    s16 aim_yaw_lag_1DC;            /* 0x1DC */
    s16 aim_pitch_lag_1DE;          /* 0x1DE */
    s16 aim_pitch_smoothed_1E0;     /* 0x1E0 */
    s16 aim_pitch_bias_1E2;         /* 0x1E2 */
    u8 reserved_1E4[0x08];          /* TODO: verify bytes 0x1E4..0x1EB */
    f32 zoom_1EC;                   /* 0x1EC */
    u8 reserved_1F0[0x04];          /* TODO: verify bytes 0x1F0..0x1F3 */
    s8 aim_timer_1F4;               /* 0x1F4 */
    u8 reserved_1F5;                /* 0x1F5 */
    s8 recoil_timer_1F6;            /* 0x1F6 */
    s8 recoil_amp_1F7;              /* 0x1F7 */
    u8 reserved_1F8;                /* 0x1F8 */
    u8 fade_block_1F9;              /* 0x1F9 */
    u8 fade_block_1FA;              /* 0x1FA */
    u8 reserved_1FB[0x165];         /* TODO: verify bytes 0x1FB..0x35F */
    JfgBoyB27CollisionRig *rig;     /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x148];         /* TODO: verify bytes 0x364..0x4AB */
#else
    u8 reserved_364[0x144];         /* host 64-bit alignment for rig pointer */
#endif
    f32 hand_probe_y_4AC;           /* 0x4AC (part_prev_pos[3].y) */
    u8 reserved_4B0[0x82];          /* TODO: verify bytes 0x4B0..0x531 */
    u8 rig_active_mask;             /* 0x532 */
    u8 no_grab_533;                 /* 0x533 */
    u8 reserved_534[0x34];          /* TODO: verify bytes 0x534..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 walking_back;                /* 0x569 */
    u8 reserved_56A[0x02];          /* TODO: verify bytes 0x56A..0x56B */
    u8 strafe_active_56C;           /* 0x56C */
    u8 reserved_56D[0x09];          /* TODO: verify bytes 0x56D..0x575 */
    s8 turn_anim_state;             /* 0x576 */
    u8 reserved_577;                /* TODO: verify byte 0x577 */
    s8 hang_move_steps_578;         /* 0x578 */
    s8 hang_turn_steps_579;         /* 0x579 */
    u8 reserved_57A[0x02];          /* TODO: verify bytes 0x57A..0x57B */
    f32 fall_start_y;               /* 0x57C */
    s32 tilt_angle_580;             /* 0x580 */
    s8 strafe_dir_584;              /* 0x584 */
    u8 reserved_585[0x09];          /* TODO: verify bytes 0x585..0x58D */
    s8 fall_anim_flag;              /* 0x58E */
    u8 reserved_58F[0x05];          /* TODO: verify bytes 0x58F..0x593 */
    f32 jet_fuel_594;               /* 0x594 */
    u8 reserved_598[0x34];          /* TODO: verify bytes 0x598..0x5CB */
    OpaquePtr held_obj;             /* 0x5CC */
} JfgBoyB27Ctrl;

STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, forward_vel) == 0x004, "JfgBoyB27Ctrl.forward_vel mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, side_vel) == 0x010, "JfgBoyB27Ctrl.side_vel mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, slide_vel_x) == 0x06C, "JfgBoyB27Ctrl.slide_vel_x mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, facing_yaw) == 0x11C, "JfgBoyB27Ctrl.facing_yaw mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, half_turn_active) == 0x13E, "JfgBoyB27Ctrl.half_turn_active mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, slide_timer) == 0x149, "JfgBoyB27Ctrl.slide_timer mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, hang_vel_x_170) == 0x170, "JfgBoyB27Ctrl.hang_vel_x_170 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, hang_top_y_178) == 0x178, "JfgBoyB27Ctrl.hang_top_y_178 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, can_hang_184) == 0x184, "JfgBoyB27Ctrl.can_hang_184 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, zero_gravity) == 0x194, "JfgBoyB27Ctrl.zero_gravity mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, aim_world_yaw_1C6) == 0x1C6, "JfgBoyB27Ctrl.aim_world_yaw_1C6 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, zoom_1EC) == 0x1EC, "JfgBoyB27Ctrl.zoom_1EC mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, aim_timer_1F4) == 0x1F4, "JfgBoyB27Ctrl.aim_timer_1F4 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, recoil_timer_1F6) == 0x1F6, "JfgBoyB27Ctrl.recoil_timer_1F6 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, rig) == 0x360, "JfgBoyB27Ctrl.rig mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, hand_probe_y_4AC) == 0x4AC, "JfgBoyB27Ctrl.hand_probe_y_4AC mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, rig_active_mask) == 0x532, "JfgBoyB27Ctrl.rig_active_mask mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, move_state) == 0x568, "JfgBoyB27Ctrl.move_state mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, strafe_active_56C) == 0x56C, "JfgBoyB27Ctrl.strafe_active_56C mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, hang_move_steps_578) == 0x578, "JfgBoyB27Ctrl.hang_move_steps_578 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, hang_turn_steps_579) == 0x579, "JfgBoyB27Ctrl.hang_turn_steps_579 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, fall_start_y) == 0x57C, "JfgBoyB27Ctrl.fall_start_y mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, tilt_angle_580) == 0x580, "JfgBoyB27Ctrl.tilt_angle_580 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, strafe_dir_584) == 0x584, "JfgBoyB27Ctrl.strafe_dir_584 mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, fall_anim_flag) == 0x58E, "JfgBoyB27Ctrl.fall_anim_flag mismatch");
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, jet_fuel_594) == 0x594, "JfgBoyB27Ctrl.jet_fuel_594 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBoyB27Ctrl, held_obj) == 0x5CC, "JfgBoyB27Ctrl.held_obj mismatch");
#endif

/* Zero-cast ABI adapters and overlay global accessors. */
static inline JfgBoyB27Object *jfgBoyB27AsObj(void *raw) {
    return raw;
}

static inline JfgBoyB27Ctrl *jfgBoyB27AsCtrl(void *raw) {
    return raw;
}

static inline JfgBoyB27CharState *jfgBoyB27AsCharState(void *raw) {
    return raw;
}

static inline const JfgBoyB27ModeKeyTable *jfgBoyB27GetModeKeys(void) {
    return (const JfgBoyB27ModeKeyTable *)(uintptr_t)controlModeKeys;
}

static inline const JfgBoyB27AnimEntry *jfgBoyB27GetAnimTable(void) {
    const void *raw = &gMod016_boycontrol_data_2;
    return raw;
}

static inline const f32 *jfgBoyB27GetAnimSpeedTable(void) {
    const void *raw = &gMod016_boycontrol_data_2 + JFG_BOY_B27_ANIM_SPEED_OFFSET_W;
    return raw;
}

static inline s16 *jfgBoyB27GetTiltCursor(void) {
    return gMod016_boycontrol_bss_3;
}

static inline void jfgBoyB27SetTiltCursor(s16 *cursor) {
    gMod016_boycontrol_bss_3 = cursor;
}

static inline s32 jfgBoyB27GetManualAim(
    JfgBoyB27Object *obj,
    JfgBoyB27Ctrl *ctrl,
    s16 yaw_step,
    s16 pitch_step,
    s32 min_pitch,
    s32 max_pitch,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 dt
) {
    return controlGetManualAim(
        (s32)(intptr_t)obj,
        ctrl,
        yaw_step,
        pitch_step,
        min_pitch,
        max_pitch,
        out_yaw,
        out_pitch,
        dt
    );
}

static inline f32 jfgBoyB27MakeStrafeVel(
    f32 t0,
    f32 t1,
    const s32 *curve_table,
    f32 dt
) {
    return controlMakeV(t0, t1, (s32)(intptr_t)curve_table, dt);
}

static inline void jfgBoyB27SetTransition(
    JfgBoyB27Object *obj,
    JfgBoyB27Ctrl *ctrl,
    s32 rig_idx
) {
    controlSetTransition(
        (s32)(intptr_t)obj,
        ctrl,
        (s32)(intptr_t)&gMod016_boycontrol_data_1,
        rig_idx
    );
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B27_H */
