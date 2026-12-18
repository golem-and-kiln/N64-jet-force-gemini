#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B26_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B26_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_5.c and
 * src/game/modules/objects/mod_objects_5_ext.c
 * (batch wave8_mods_objects_b26).
 */

/* Player movement state IDs used in boyControl and its step helpers. */
typedef enum JfgBoyB26MoveState {
    JFG_BOY_B26_STATE_IDLE     = 0,
    JFG_BOY_B26_STATE_WALK     = 1,
    JFG_BOY_B26_STATE_RUN      = 2,
    JFG_BOY_B26_STATE_FALL     = 3,
    JFG_BOY_B26_STATE_SWIM     = 4,
    JFG_BOY_B26_STATE_AIM_LOCK = 5,
    JFG_BOY_B26_STATE_DEAD     = 0x0A,
    JFG_BOY_B26_STATE_JETPACK  = 0x0B,
    JFG_BOY_B26_STATE_LEDGE    = 0x0C
} JfgBoyB26MoveState;

/* Animation IDs triggered by boycontrol_step_7 and boycontrol_step_20. */
#define JFG_BOY_B26_ANIM_RUN            0x04
#define JFG_BOY_B26_ANIM_SWIM_UP        0x06
#define JFG_BOY_B26_ANIM_WALK           0x0D
#define JFG_BOY_B26_ANIM_FALL           0x18
#define JFG_BOY_B26_ANIM_LAND_HEAVY     0x19
#define JFG_BOY_B26_ANIM_JETPACK        0x33

/* Bone override stream command IDs emitted by boycontrol_step_8 and step_20. */
#define JFG_BOY_B26_BONE_SWIM_TILT      0x04
#define JFG_BOY_B26_BONE_SPINE_PITCH    0x06
#define JFG_BOY_B26_BONE_SPINE_YAW      0x08
#define JFG_BOY_B26_BONE_CHEST_PITCH    0x12
#define JFG_BOY_B26_BONE_HEAD_PITCH     0x3C
#define JFG_BOY_B26_BONE_HEAD_YAW       0x3E

/* Angle, timer, sound, and physics constants. */
#define JFG_BOY_B26_YAW_HALF_TURN       0x8000
#define JFG_BOY_B26_WALK_BACK_MIN       0x5000
#define JFG_BOY_B26_WALK_BACK_MAX       0x6800
#define JFG_BOY_B26_AIM_MAX_PITCH       0x2AAA
#define JFG_BOY_B26_AIM_MAX_YAW         0x1000
#define JFG_BOY_B26_MANUAL_AIM_RATE     0x0E38
#define JFG_BOY_B26_AIM_OFFSET_MIN      (-0x0A80)
#define JFG_BOY_B26_AIM_OFFSET_MAX      0x1555
#define JFG_BOY_B26_SWIM_ROLL_MAX       0x1000
#define JFG_BOY_B26_SWIM_PITCH_MIN      (-0x2000)
#define JFG_BOY_B26_AIM_TARGET_PITCH    0x38E3
#define JFG_BOY_B26_AIM_TARGET_YAW      0x0E38

#define JFG_BOY_B26_JET_CHARGE_MAX      0x18
#define JFG_BOY_B26_JET_FUEL_SFX_LIMIT  0x259
#define JFG_BOY_B26_JET_SFX_STEPS       0x0B
#define JFG_BOY_B26_JET_SFX_STEP_FUEL   0x3C
#define JFG_BOY_B26_JET_SFX_BASE_ID     0x15F
#define JFG_BOY_B26_JET_RECHARGE_DELAY  0x168
#define JFG_BOY_B26_AIM_WATER_TIMEOUT   0x79
#define JFG_BOY_B26_BUBBLE_OBJ_TYPE     0x00BA
#define JFG_BOY_B26_BUBBLE_RATE_MAX     0xF0

/* Control mode key indices in controlModeKeys table. */
#define JFG_BOY_B26_KEY_FIRE            0
#define JFG_BOY_B26_KEY_JUMP            3
#define JFG_BOY_B26_KEY_JETPACK         4
#define JFG_BOY_B26_KEY_ZOOM_IN         7
#define JFG_BOY_B26_KEY_ZOOM_OUT        8

#define JFG_BOY_B26_KEY_MANUAL_AIM      0x10U
#define JFG_BOY_B26_FLASH_MASK          0xF0U

/* Collision rig surface contact masks referenced at ctrl->rig (+0x360). */
typedef struct JfgBoyB26CollisionRig {
    u8 reserved_00[5];  /* 0x00..0x04 */
    u8 floor_mask;      /* 0x05 */
} JfgBoyB26CollisionRig;

STATIC_ASSERT(offsetof(JfgBoyB26CollisionRig, floor_mask) == 0x05, "JfgBoyB26CollisionRig.floor_mask offset mismatch");

/* Active level header slice returned by levelGetLevel(). */
typedef struct JfgBoyB26LevelHeader {
    u8 reserved_00[0xE2];   /* 0x00..0xE1 */
    u8 slide_surface_idx;   /* 0xE2 */
} JfgBoyB26LevelHeader;

STATIC_ASSERT(offsetof(JfgBoyB26LevelHeader, slide_surface_idx) == 0xE2, "JfgBoyB26LevelHeader.slide_surface_idx offset mismatch");

/* Player hitbox slice referenced at obj->hitbox (+0x4C). */
typedef struct JfgBoyB26Hitbox {
    u8 reserved_00[0x06];   /* 0x00..0x05 */
    s16 hp;                 /* 0x06 */
} JfgBoyB26Hitbox;

STATIC_ASSERT(offsetof(JfgBoyB26Hitbox, hp) == 0x06, "JfgBoyB26Hitbox.hp offset mismatch");

/* Model asset header slice pointed to by model_inst->model_data (+0x00). */
typedef struct JfgBoyB26ModelData {
    u8 reserved_00[0x2F];   /* 0x00..0x2E */
    u8 vertex_count;        /* 0x2F */
} JfgBoyB26ModelData;

STATIC_ASSERT(offsetof(JfgBoyB26ModelData, vertex_count) == 0x2F, "JfgBoyB26ModelData.vertex_count offset mismatch");

/* Model instance entry referenced by obj->model_insts[lod_idx]. */
typedef struct JfgBoyB26ModelInst {
    JfgBoyB26ModelData *model_data; /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x6C];           /* 0x04..0x6F */
#else
    u8 reserved_04[0x68];           /* 0x08..0x6F */
#endif
    Vec3f *vertices;                /* 0x70 */
} JfgBoyB26ModelInst;

STATIC_ASSERT(offsetof(JfgBoyB26ModelInst, vertices) == 0x70, "JfgBoyB26ModelInst.vertices offset mismatch");

/* Spawned bubble object slice returned by objSetupObject(). */
typedef struct JfgBoyB26SpawnedObj {
    u8 reserved_00[0x3C];   /* 0x00..0x3B */
    s32 state_3C;           /* 0x3C */
} JfgBoyB26SpawnedObj;

STATIC_ASSERT(offsetof(JfgBoyB26SpawnedObj, state_3C) == 0x3C, "JfgBoyB26SpawnedObj.state_3C offset mismatch");

/* Stack descriptor passed to objSetupObject() when spawning underwater bubbles. */
typedef struct JfgBoyB26BubbleSetup {
    s16 type_id;            /* 0x00 */
    s8 param_02;            /* 0x02 */
    s8 param_03;            /* 0x03 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    s16 yaw;                /* 0x0A */
    f32 scale_0C;           /* 0x0C */
    f32 water_level_10;     /* 0x10 */
} JfgBoyB26BubbleSetup;

STATIC_ASSERT(offsetof(JfgBoyB26BubbleSetup, water_level_10) == 0x10, "JfgBoyB26BubbleSetup.water_level_10 offset mismatch");

/* Boy player controller runtime state at obj->ctrl (+0x68). */
typedef struct JfgBoyB26CtrlState {
    s8 player_id;                   /* 0x00 */
    s8 char_slot;                   /* 0x01 */
    u8 in_water;                    /* 0x02 */
    u8 no_splash;                   /* 0x03 */
    f32 forward_vel;                /* 0x04 */
    f32 side_speed_08;              /* 0x08 */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    f32 side_vel;                   /* 0x10 */
    u8 reserved_14[0x28];           /* 0x14..0x3B */
    f32 prev_pos_x;                 /* 0x3C */
    f32 prev_pos_y;                 /* 0x40 */
    f32 prev_pos_z;                 /* 0x44 */
    u8 reserved_48[0x08];           /* 0x48..0x4F */
    f32 dir_z;                      /* 0x50 */
    u8 reserved_54[0x08];           /* 0x54..0x5B */
    f32 water_level;                /* 0x5C */
    f32 water_depth;                /* 0x60 */
    u8 reserved_64[0x08];           /* 0x64..0x6B */
    f32 push_vel_x;                 /* 0x6C */
    f32 push_vel_z;                 /* 0x70 */
    f32 prev_vel_y;                 /* 0x74 */
    u8 reserved_78[0x8C];           /* 0x78..0x103 */
    s16 aim_exit_yaw_104;           /* 0x104 */
    u8 reserved_106[0x07];          /* 0x106..0x10C */
    u8 cam_flags_10D;               /* 0x10D */
    u8 reserved_10E[0x0E];          /* 0x10E..0x11B */
    s16 facing_yaw;                 /* 0x11C */
    u8 reserved_11E[0x0A];          /* 0x11E..0x127 */
    s16 swim_yaw;                   /* 0x128 */
    s16 swim_pitch_12A;             /* 0x12A */
    s16 swim_roll_12C;              /* 0x12C */
    u8 reserved_12E[0x0E];          /* 0x12E..0x13B */
    s16 half_turn_yaw;              /* 0x13C */
    s8 half_turn_active;            /* 0x13E */
    u8 reserved_13F[0x0A];          /* 0x13F..0x148 */
    s8 push_timer_149;              /* 0x149 */
    s8 jet_active_mask;             /* 0x14A */
    s8 jet_sub_14B;                 /* 0x14B */
    u8 reserved_14C[0x3D];          /* 0x14C..0x188 */
    s8 crush_state;                 /* 0x189 */
    u8 bubble_rate_18A;             /* 0x18A */
    s8 bubble_timer_18B;            /* 0x18B */
    u8 reserved_18C[0x04];          /* 0x18C..0x18F */
    s8 squash_timer_190;            /* 0x190 */
    u8 reserved_191[0x08];          /* 0x191..0x198 */
    s8 ground_hit_flag_199;         /* 0x199 */
    u8 reserved_19A[0x02];          /* 0x19A..0x19B */
    s8 dead_flag_19C;               /* 0x19C */
    u8 reserved_19D;                /* 0x19D */
    s8 reset_flag_19E;              /* 0x19E */
    u8 lock_flag_19F;               /* 0x19F */
    u8 reserved_1A0[0x26];          /* 0x1A0..0x1C5 */
    s16 aim_world_yaw_1C6;          /* 0x1C6 */
    s16 aim_world_pitch_1C8;        /* 0x1C8 */
    s16 aim_world_yaw_prev_1CA;     /* 0x1CA */
    s16 aim_world_pitch_prev_1CC;   /* 0x1CC */
    s16 head_yaw_1CE;               /* 0x1CE */
    s16 head_pitch_1D0;             /* 0x1D0 */
    u8 reserved_1D2[0x06];          /* 0x1D2..0x1D7 */
    s16 aim_target_yaw_1D8;         /* 0x1D8 */
    s16 aim_target_pitch_1DA;       /* 0x1DA */
    s16 aim_yaw_1DC;                /* 0x1DC */
    s16 aim_pitch_1DE;              /* 0x1DE */
    s16 aim_pitch_smooth_1E0;       /* 0x1E0 */
    s16 aim_pitch_offset_1E2;       /* 0x1E2 */
    u8 reserved_1E4[0x08];          /* 0x1E4..0x1EB */
    f32 cam_zoom_1EC;               /* 0x1EC */
    u8 reserved_1F0[0x04];          /* 0x1F0..0x1F3 */
    s8 aim_timer_1F4;               /* 0x1F4 */
    s8 aim_hold_timer_1F5;          /* 0x1F5 */
    s8 recoil_timer_1F6;            /* 0x1F6 */
    s8 recoil_amp_1F7;              /* 0x1F7 */
    u8 reserved_1F8[0x15C];         /* 0x1F8..0x353 */
    f32 platform_offset_x;          /* 0x354 */
    u8 reserved_358[0x04];          /* 0x358..0x35B */
    f32 platform_offset_z;          /* 0x35C */
    JfgBoyB26CollisionRig *rig;     /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x1AC];         /* 0x364..0x50F */
#else
    u8 reserved_364[0x1A8];         /* 0x368..0x50F */
#endif
    OpaquePtr platform_obj;         /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x1E];          /* 0x514..0x531 */
#else
    u8 reserved_514[0x1A];          /* 0x518..0x531 */
#endif
    u8 rig_active_mask;             /* 0x532 */
    u8 reserved_533;                /* 0x533 */
    u8 ground_clamp_534;            /* 0x534 */
    u8 reserved_535[0x0C];          /* 0x535..0x540 */
    u8 aim_flash;                   /* 0x541 */
    u8 reserved_542[0x26];          /* 0x542..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 facing_dir_569;              /* 0x569 */
    u8 prev_move_state;             /* 0x56A */
    s8 disable_joy_timer;           /* 0x56B */
    u8 reserved_56C[0x0A];          /* 0x56C..0x575 */
    s8 slide_flag_576;              /* 0x576 */
    u8 reserved_577[0x03];          /* 0x577..0x579 */
    s8 jet_hover_timer_57A;         /* 0x57A */
    u8 jet_charge_57B;              /* 0x57B */
    f32 fall_start_y;               /* 0x57C */
    u8 reserved_580[0x0C];          /* 0x580..0x58B */
    s16 jet_fuel_58C;               /* 0x58C */
    s8 fall_anim_flag;              /* 0x58E */
    u8 reserved_58F[0x02];          /* 0x58F..0x590 */
    s8 jet_wobble_phase_591;        /* 0x591 */
    s16 jet_recharge_delay_592;     /* 0x592 */
    f32 jet_fuel_594;               /* 0x594 */
    u8 reserved_598[0x32];          /* 0x598..0x5C9 */
    s16 aim_water_timer_5CA;        /* 0x5CA */
} JfgBoyB26CtrlState;

STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, forward_vel) == 0x04, "JfgBoyB26CtrlState.forward_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, side_vel) == 0x10, "JfgBoyB26CtrlState.side_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, prev_pos_x) == 0x3C, "JfgBoyB26CtrlState.prev_pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, dir_z) == 0x50, "JfgBoyB26CtrlState.dir_z offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, water_depth) == 0x60, "JfgBoyB26CtrlState.water_depth offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, prev_vel_y) == 0x74, "JfgBoyB26CtrlState.prev_vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, aim_exit_yaw_104) == 0x104, "JfgBoyB26CtrlState.aim_exit_yaw_104 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, cam_flags_10D) == 0x10D, "JfgBoyB26CtrlState.cam_flags_10D offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, facing_yaw) == 0x11C, "JfgBoyB26CtrlState.facing_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, swim_yaw) == 0x128, "JfgBoyB26CtrlState.swim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, half_turn_active) == 0x13E, "JfgBoyB26CtrlState.half_turn_active offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, jet_active_mask) == 0x14A, "JfgBoyB26CtrlState.jet_active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, crush_state) == 0x189, "JfgBoyB26CtrlState.crush_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, squash_timer_190) == 0x190, "JfgBoyB26CtrlState.squash_timer_190 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, aim_world_yaw_1C6) == 0x1C6, "JfgBoyB26CtrlState.aim_world_yaw_1C6 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, aim_pitch_offset_1E2) == 0x1E2, "JfgBoyB26CtrlState.aim_pitch_offset_1E2 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, cam_zoom_1EC) == 0x1EC, "JfgBoyB26CtrlState.cam_zoom_1EC offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, aim_timer_1F4) == 0x1F4, "JfgBoyB26CtrlState.aim_timer_1F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, platform_offset_x) == 0x354, "JfgBoyB26CtrlState.platform_offset_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, rig) == 0x360, "JfgBoyB26CtrlState.rig offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, platform_obj) == 0x510, "JfgBoyB26CtrlState.platform_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, rig_active_mask) == 0x532, "JfgBoyB26CtrlState.rig_active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, move_state) == 0x568, "JfgBoyB26CtrlState.move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, fall_start_y) == 0x57C, "JfgBoyB26CtrlState.fall_start_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, jet_fuel_58C) == 0x58C, "JfgBoyB26CtrlState.jet_fuel_58C offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, jet_fuel_594) == 0x594, "JfgBoyB26CtrlState.jet_fuel_594 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26CtrlState, aim_water_timer_5CA) == 0x5CA, "JfgBoyB26CtrlState.aim_water_timer_5CA offset mismatch");

/* Boy actor object layout passed to boycontrol_step_* helpers. */
typedef struct JfgBoyB26ActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    f32 frozen_factor;              /* 0x28 */
    u8 reserved_2C[0x0E];           /* 0x2C..0x39 */
    s8 model_lod_idx;               /* 0x3A */
    s8 anim_id;                     /* 0x3B */
    u8 reserved_3C[0x10];           /* 0x3C..0x4B */
    JfgBoyB26Hitbox *hitbox;        /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x1C];           /* 0x50..0x6B */
#else
    u8 reserved_58[0x14];           /* 0x58..0x6B */
#endif
    JfgBoyB26ModelInst **model_insts; /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];           /* 0x70..0x83 */
#else
    u8 reserved_78[0x0C];           /* 0x78..0x83 */
#endif
    s32 runtime_flags;              /* 0x84 */
} JfgBoyB26ActorObj;

STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, pos) == 0x0C, "JfgBoyB26ActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, vel) == 0x1C, "JfgBoyB26ActorObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, frozen_factor) == 0x28, "JfgBoyB26ActorObj.frozen_factor offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, model_lod_idx) == 0x3A, "JfgBoyB26ActorObj.model_lod_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, anim_id) == 0x3B, "JfgBoyB26ActorObj.anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, hitbox) == 0x4C, "JfgBoyB26ActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, model_insts) == 0x6C, "JfgBoyB26ActorObj.model_insts offset mismatch");
#endif
STATIC_ASSERT(offsetof(JfgBoyB26ActorObj, runtime_flags) == 0x84, "JfgBoyB26ActorObj.runtime_flags offset mismatch");

/* Typed ABI adapters bridging game_api.h signatures without casts in .c files. */
static inline JfgBoyB26ActorObj *jfgB26ObjFromS32Ptr(s32 *raw) {
    return (JfgBoyB26ActorObj *)(void *)raw;
}

static inline JfgBoyB26CtrlState *jfgB26CtrlFromS32Ptr(s32 *raw) {
    return (JfgBoyB26CtrlState *)(void *)raw;
}

/* TODO: game_api.h types boycontrol_step_18 arg0 as f32; binary passes player_obj pointer in $a0. */
static inline JfgBoyB26ActorObj *jfgB26ObjFromF32Bits(f32 obj_bits_f) {
    u32 obj_bits = 0;
    memcpy(&obj_bits, &obj_bits_f, sizeof(obj_bits));
    return (JfgBoyB26ActorObj *)(uintptr_t)obj_bits;
}

static inline f32 jfgB26S32BitsToF32(s32 val_bits) {
    f32 val = 0.0f;
    memcpy(&val, &val_bits, sizeof(val));
    return val;
}

static inline const u32 *jfgB26GetControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline const JfgBoyB26LevelHeader *jfgB26GetLevelHeader(void) {
    return (const JfgBoyB26LevelHeader *)(const void *)levelGetLevel();
}

/*
 * TODO: 0x81051F64 (level landing runtime_flags lookup table) follows
 * gMod016_boycontrol_data_3 (0x81051F3C) at +0x28; add a dedicated symbol
 * in symbol_addrs.txt.
 */
static inline const s32 *jfgB26GetLandingRuntimeFlagsTable(void) {
    const u8 *base = (const u8 *)(const void *)&gMod016_boycontrol_data_3;
    return (const s32 *)(const void *)(base + 0x28);
}

static inline const f32 *jfgB26GetSwimYawCurve(void) {
    return (const f32 *)(const void *)&gMod016_boycontrol_data_8;
}

static inline const f32 *jfgB26GetSwimTurnCurve(void) {
    return (const f32 *)(const void *)&gMod016_boycontrol_data_9;
}

static inline s16 *jfgB26GetBoneOverrideCursor(void) {
    return (s16 *)gMod016_boycontrol_bss_3;
}

static inline void jfgB26SetBoneOverrideCursor(s16 *cursor) {
    gMod016_boycontrol_bss_3 = cursor;
}

static inline BytePtr jfgB26CtrlAsBytes(JfgBoyB26CtrlState *ctrl) {
    return (BytePtr)ctrl;
}

static inline JfgBoyB26SpawnedObj *jfgB26ObjSetupBubble(JfgBoyB26BubbleSetup *setup) {
    return (JfgBoyB26SpawnedObj *)(void *)objSetupObject((s16 *)(void *)setup, 1);
}

static inline void jfgB26BoycontrolStep16(
    JfgBoyB26ActorObj *obj,
    JfgBoyB26CtrlState *ctrl,
    s32 anim_id,
    f32 arg3
) {
    boycontrol_step_16((s32 *)(void *)obj, (s32 *)(void *)ctrl, anim_id, arg3);
}

static inline s32 jfgB26BoycontrolStep15(JfgBoyB26CtrlState *ctrl) {
    return boycontrol_step_15((s32 *)(void *)ctrl);
}

static inline void jfgB26ControlWalkingBack(
    JfgBoyB26ActorObj *obj,
    JfgBoyB26CtrlState *ctrl,
    f32 *stick_mag,
    s32 stick_yaw
) {
    controlWalkingBack(
        (s32)(intptr_t)obj,
        ctrl,
        stick_mag,
        stick_yaw,
        (s16)JFG_BOY_B26_WALK_BACK_MIN,
        (s16)JFG_BOY_B26_WALK_BACK_MAX,
        5.0f,
        3.0f
    );
}

static inline s32 jfgB26ControlGetManualAim(
    JfgBoyB26ActorObj *obj,
    JfgBoyB26CtrlState *ctrl,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 dt_f
) {
    return controlGetManualAim(
        (s32)(intptr_t)obj,
        ctrl,
        (s16)JFG_BOY_B26_MANUAL_AIM_RATE,
        (s16)JFG_BOY_B26_MANUAL_AIM_RATE,
        -JFG_BOY_B26_AIM_MAX_PITCH,
        JFG_BOY_B26_AIM_MAX_PITCH,
        out_yaw,
        out_pitch,
        dt_f
    );
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B26_H */
