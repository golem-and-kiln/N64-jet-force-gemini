#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B31_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B31_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_6_ops.c and
 * src/game/modules/objects/mod_objects_7.c (batch wave8_mods_objects_b31).
 *
 * TODO (shared header / symbol_addrs.txt notes):
 * - dogcontrol_step_8 in game_api.h types its 5th parameter as f32 * whereas
 *   the binary passes f32 dt_frames by value on the stack at 0x10($sp).
 * - amSndPlayXYZ in game_api.h types pos.x and pos.z as s32 instead of f32
 *   (pos.y is typed as f32).
 * - gMod023_daygetfog_data_1 is declared as scalar s32 in jfg_overlay_globals.h
 *   whereas it is actually a 12-entry array of 20-byte JfgDayKeyframeB31 records.
 */

/* Input button bitmasks (controlKeys / controlDkeys). */
#define JFG_DOG_KEY_AIM                     0x10U

/* Lupus control states stored in ctrl->move_state_568. */
#define JFG_DOG_STATE_GROUND                0U
#define JFG_DOG_STATE_CROUCH                1U
#define JFG_DOG_STATE_AIR                   3U
#define JFG_DOG_STATE_AIM                   0x0BU

/* Lupus animation IDs and commands passed to dogcontrol_step_15(). */
#define JFG_DOG_OBJ_ANIM_ROLL_A             0x0E
#define JFG_DOG_OBJ_ANIM_LAND               0x11
#define JFG_DOG_OBJ_ANIM_ROLL_B             0x1B

#define JFG_DOG_CMD_IDLE                    0
#define JFG_DOG_CMD_STAND_JUMP              4
#define JFG_DOG_CMD_RUN_JUMP                5
#define JFG_DOG_CMD_CROUCH                  7
#define JFG_DOG_CMD_ROLL_OR_BRAKE           8

/* Lupus ground movement, jump, and turn constants. */
#define JFG_DOG_WALK_BACK_STOP_YAW          ((s16)0x5000)
#define JFG_DOG_WALK_BACK_START_YAW         ((s16)0x6800)
#define JFG_DOG_WALK_FWD_MAX_SPEED          5.0f
#define JFG_DOG_WALK_BACK_MAX_SPEED         3.0f
#define JFG_DOG_HALF_TURN_START_YAW         ((s16)0x6AAA)
#define JFG_DOG_HALF_TURN_STOP_YAW          ((s16)0x038E)
#define JFG_DOG_HALF_TURN_SENSITIVITY       0.0625f
#define JFG_DOG_ANGLE_HALF_TURN             0x8000U
#define JFG_DOG_BACK_JUMP_CHARGE            0x14
#define JFG_DOG_STAND_JUMP_CHARGE           0x18
#define JFG_DOG_RUN_JUMP_SPEED_MIN          1.25f
#define JFG_DOG_JUMP_VEL_HIGH               10.0f
#define JFG_DOG_ROLL_SPEED_MIN              2.0f
#define JFG_DOG_ROLL_TURN_FRAMES            0x28
#define JFG_DOG_BRAKE_TURN_FRAMES           4
#define JFG_DOG_FIRE_HOLD_FRAMES            0x0F
#define JFG_DOG_TARGET_FLAG_MASK            0x000FU
#define JFG_DOG_LEAN_SPEED_MAX              3.0f

/* Lupus swim / bubbleconstants. */
#define JFG_DOG_SWIM_FLASH_CLEAR_MASK       0xF0U
#define JFG_DOG_SWIM_HOVER_THRUST           0.875f
#define JFG_DOG_BUBBLE_TIMER_MAX            0xF0U
#define JFG_DOG_BUBBLE_OBJ_TYPE             ((s16)0x00BA)
#define JFG_DOG_BUBBLE_SUB_MODE             ((s8)0x14)
#define JFG_DOG_BUBBLE_YAW_MIN              (-0x8000)
#define JFG_DOG_BUBBLE_YAW_MAX              0x7FFF
#define JFG_DOG_BUBBLE_SCALE_RND_MAX        0x23

/* Tree and firefly object constants. */
#define JFG_PROP_FLAG_HITBOX_ACTIVE         0x0002
#define JFG_PROP_FLAG_FIREFLY_GLOW          0x0400
#define JFG_TREE_SCALE_MIN                  10.0f
#define JFG_TREE_SCALE_DIVISOR              64.0f
#define JFG_TREE_HIT_RADIUS                 20.0f
#define JFG_TREE_HIT_HEIGHT                 10.0f
#define JFG_TREE_HIT_MASS                   (-1.0f)
#define JFG_TREE_HIT_IMPULSE                1.0f
#define JFG_TREE_HIT_FLAGS                  0x11U
#define JFG_TREE_SHAKE_HIT_MASK             0x0002U
#define JFG_TREE_SHAKE_VEL_INIT             0x071C
#define JFG_TREE_SHAKE_COOLDOWN             0x0A
#define JFG_TREE_SHAKE_DAMP_NUM             (-200)
#define JFG_FIREFLY_SCALE_INV               0.015625f
#define JFG_FIREFLY_SPECIAL_ID              0x01B2
#define JFG_FIREFLY_LIFETIME_INIT           0x02D0
#define JFG_FIREFLY_LIFETIME_CAP            0x00B4
#define JFG_FIREFLY_LIFETIME_ACTIVE_MIN     0x00B5
#define JFG_FIREFLY_SFX_ID                  0x01BDU
#define JFG_FIREFLY_HIT_RADIUS              600.0f

/* Day-night cycle and track initialization constants. */
#define JFG_DAY_KEYFRAME_COUNT              12
#define JFG_DAY_NOON_INDEX                  6
#define JFG_DAY_LIGHT_DIRTY_ROT             0x04U
#define JFG_TRACK_GENERAL_BUF_SIZE          0x0800
#define JFG_TRACK_ALLOC_TAG                 0xFFFF
#define JFG_TRACK_SHADOW_MAX_OBJS           0x01F4
#define JFG_TRACK_SHADOW_BUF_SIZE           0x00C8
#define JFG_TRACK_SHADOW_RESERVED           0x0064
#define JFG_TRACK_SKY_FLAGS_INIT            0x10000

/* Control mode key-mask table pointed to by controlModeKeys. */
typedef struct JfgDogB31ControlModeKeys {
    u32 shoot_mask_00;          /* 0x00 */
    u32 reserved_04;            /* 0x04 */
    u32 reserved_08;            /* 0x08 */
    u32 jump_mask_0C;           /* 0x0C */
    u32 action_mask_10;         /* 0x10 */
} JfgDogB31ControlModeKeys;

STATIC_ASSERT(offsetof(JfgDogB31ControlModeKeys, jump_mask_0C) == 0x0C, "JfgDogB31ControlModeKeys.jump_mask_0C mismatch");
STATIC_ASSERT(offsetof(JfgDogB31ControlModeKeys, action_mask_10) == 0x10, "JfgDogB31ControlModeKeys.action_mask_10 mismatch");

/* Shared hitbox header referenced at obj->hitbox (+0x4C). */
typedef struct JfgB31Hitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp_06;                  /* 0x06 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    u16 flags_0A;               /* 0x0A */
    u8 reserved_0C[0x30];       /* 0x0C..0x3B */
    s32 attacker_3C;            /* 0x3C */
} JfgB31Hitbox;

STATIC_ASSERT(offsetof(JfgB31Hitbox, hp_06) == 0x06, "JfgB31Hitbox.hp_06 mismatch");
STATIC_ASSERT(offsetof(JfgB31Hitbox, flags_0A) == 0x0A, "JfgB31Hitbox.flags_0A mismatch");
STATIC_ASSERT(offsetof(JfgB31Hitbox, attacker_3C) == 0x3C, "JfgB31Hitbox.attacker_3C mismatch");

/* Moving platform object referenced by ctrl->platform_obj_510. */
typedef struct JfgDogB31PlatformObj {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    f32 vel_y;                  /* 0x20 */
} JfgDogB31PlatformObj;

STATIC_ASSERT(offsetof(JfgDogB31PlatformObj, vel_y) == 0x20, "JfgDogB31PlatformObj.vel_y mismatch");

/* Lupus model definition referenced by JfgDogB31AnimInst::def. */
typedef struct JfgDogB31AnimDef {
    u8 reserved_00[0x2F];       /* 0x00..0x2E */
    u8 bubble_point_count_2F;   /* 0x2F */
} JfgDogB31AnimDef;

STATIC_ASSERT(offsetof(JfgDogB31AnimDef, bubble_point_count_2F) == 0x2F, "JfgDogB31AnimDef.bubble_point_count_2F mismatch");

/* Lupus sub-object animation instance at obj->subobj_list[obj->subobj_idx_3A]. */
typedef struct JfgDogB31AnimInst {
    JfgDogB31AnimDef *def;      /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x6C];       /* 0x04..0x6F */
#else
    u8 reserved_04[0x68];
#endif
    Vec3f *bubble_points_70;    /* 0x70 */
} JfgDogB31AnimInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogB31AnimInst, bubble_points_70) == 0x70, "JfgDogB31AnimInst.bubble_points_70 mismatch");
#endif

/* Bubble spawn descriptor passed to objSetupObject in dogcontrol_step_20. */
typedef struct JfgDogB31BubbleSetup {
    s16 type_id;                /* 0x00 */
    s8 sub_mode;                /* 0x02 */
    s8 sub_flag;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_y;                  /* 0x0A */
    f32 scale;                  /* 0x0C */
    f32 water_y;                /* 0x10 */
} JfgDogB31BubbleSetup;

STATIC_ASSERT(sizeof(JfgDogB31BubbleSetup) == 0x14, "JfgDogB31BubbleSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgDogB31BubbleSetup, scale) == 0x0C, "JfgDogB31BubbleSetup.scale mismatch");
STATIC_ASSERT(offsetof(JfgDogB31BubbleSetup, water_y) == 0x10, "JfgDogB31BubbleSetup.water_y mismatch");

/* Spawned bubble object slice returned by objSetupObject. */
typedef struct JfgDogB31SpawnedObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    s32 owner_3C;               /* 0x3C */
} JfgDogB31SpawnedObj;

STATIC_ASSERT(offsetof(JfgDogB31SpawnedObj, owner_3C) == 0x3C, "JfgDogB31SpawnedObj.owner_3C mismatch");

/* Lupus actor object layout passed to dogcontrol_step_7, _8, _20. */
typedef struct JfgDogB31ActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x08];           /* 0x18..0x1F */
    f32 vel_y;                      /* 0x20 */
    f32 vel_z;                      /* 0x24 */
    f32 anim_frame_28;              /* 0x28 */
    u8 reserved_2C[0x0E];           /* 0x2C..0x39 */
    s8 subobj_idx_3A;               /* 0x3A */
    s8 anim_id_3B;                  /* 0x3B */
    u8 reserved_3C[0x10];           /* 0x3C..0x4B */
    JfgB31Hitbox *hitbox;           /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x1C];           /* 0x50..0x6B */
#else
    u8 reserved_50[0x18];
#endif
    JfgDogB31AnimInst **subobj_list;/* 0x6C */
} JfgDogB31ActorObj;

STATIC_ASSERT(offsetof(JfgDogB31ActorObj, pos) == 0x0C, "JfgDogB31ActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgDogB31ActorObj, vel_y) == 0x20, "JfgDogB31ActorObj.vel_y mismatch");
STATIC_ASSERT(offsetof(JfgDogB31ActorObj, anim_frame_28) == 0x28, "JfgDogB31ActorObj.anim_frame_28 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31ActorObj, subobj_idx_3A) == 0x3A, "JfgDogB31ActorObj.subobj_idx_3A mismatch");
STATIC_ASSERT(offsetof(JfgDogB31ActorObj, anim_id_3B) == 0x3B, "JfgDogB31ActorObj.anim_id_3B mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogB31ActorObj, hitbox) == 0x4C, "JfgDogB31ActorObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgDogB31ActorObj, subobj_list) == 0x6C, "JfgDogB31ActorObj.subobj_list mismatch");
#endif

/* Lupus controller runtime state passed to dogcontrol_step_7, _8, _20. */
typedef struct JfgDogB31CtrlState {
    s8 player_id;                       /* 0x000 */
    s8 char_slot;                       /* 0x001 */
    u8 in_water_02;                     /* 0x002 */
    u8 reserved_003;                    /* 0x003 */
    f32 move_speed_04;                  /* 0x004 */
    u8 reserved_008[0x08];              /* 0x008..0x00F */
    f32 side_speed_10;                  /* 0x010 */
    f32 turn_rate_14;                   /* 0x014 */
    u8 reserved_018[0x44];              /* 0x018..0x05B */
    f32 water_level_5C;                 /* 0x05C */
    u8 reserved_060[0xAA];              /* 0x060..0x109 */
    s16 aim_yaw_offset_10A;             /* 0x10A */
    u8 reserved_10C[0x10];              /* 0x10C..0x11B */
    s16 aim_yaw_11C;                    /* 0x11C */
    s16 angle_11E;                      /* 0x11E */
    s16 attitude_pitch_120;             /* 0x120 */
    u8 reserved_122[0x1C];              /* 0x122..0x13D */
    u8 apply_platform_yaw_13E;          /* 0x13E */
    u8 reserved_13F[0x4B];              /* 0x13F..0x189 */
    u8 water_bubble_timer_18A;          /* 0x18A */
    s8 water_bubble_delay_18B;          /* 0x18B */
    u8 reserved_18C[0x10];              /* 0x18C..0x19B */
    s8 flag_19C;                        /* 0x19C */
    u8 reserved_19D[0x29];              /* 0x19D..0x1C5 */
    s16 aim_world_yaw_1C6;              /* 0x1C6 */
    s16 aim_world_pitch_1C8;            /* 0x1C8 */
    s16 aim_world_yaw_prev_1CA;         /* 0x1CA */
    s16 aim_world_pitch_prev_1CC;       /* 0x1CC */
    s16 aim_yaw_cur_1CE;                /* 0x1CE */
    s16 aim_pitch_cur_1D0;              /* 0x1D0 */
    u8 reserved_1D2[0x0A];              /* 0x1D2..0x1DB */
    s16 aim_yaw_lag_1DC;                /* 0x1DC */
    s16 aim_pitch_lag_1DE;              /* 0x1DE */
    s16 aim_pitch_smoothed_1E0;         /* 0x1E0 */
    s16 aim_pitch_bias_1E2;             /* 0x1E2 */
    f32 aim_vel_x_1E4;                  /* 0x1E4 */
    f32 aim_vel_y_1E8;                  /* 0x1E8 */
    u8 reserved_1EC[0x08];              /* 0x1EC..0x1F3 */
    s8 fire_hold_timer_1F4;             /* 0x1F4 */
    u8 reserved_1F5[0x31B];             /* 0x1F5..0x50F */
    JfgDogB31PlatformObj *platform_obj_510; /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x20];              /* 0x514..0x533 */
#else
    u8 reserved_514[0x1C];
#endif
    u8 no_jump_534;                     /* 0x534 */
    u8 reserved_535[0x0B];              /* 0x535..0x53F */
    union {
        u16 flags_540;                  /* 0x540 (big-endian halfword) */
        struct {
            u8 flags_540_hi;            /* 0x540 */
            u8 aim_flash_541;           /* 0x541 */
        } bytes;
    } status_540;
    u8 reserved_542[0x26];              /* 0x542..0x567 */
    u8 move_state_568;                  /* 0x568 */
    u8 backward_569;                    /* 0x569 */
    u8 reserved_56A;                    /* 0x56A */
    s8 jump_wait_56B;                   /* 0x56B */
    u8 in_water_or_air_56C;             /* 0x56C */
    u8 reserved_56D[0x09];              /* 0x56D..0x575 */
    s8 turn_timer_576;                  /* 0x576 */
    u8 reserved_577[0x03];              /* 0x577..0x579 */
    s8 jump_charge_57A;                 /* 0x57A */
    u8 jump_hold_57B;                   /* 0x57B */
    f32 jump_start_y_57C;               /* 0x57C */
    u8 reserved_580[0x0E];              /* 0x580..0x58D */
    s8 jump_boost_ready_58E;            /* 0x58E */
    u8 reserved_58F[0x05];              /* 0x58F..0x593 */
    f32 hover_thrust_594;               /* 0x594 */
} JfgDogB31CtrlState;

STATIC_ASSERT(offsetof(JfgDogB31CtrlState, move_speed_04) == 0x004, "JfgDogB31CtrlState.move_speed_04 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, side_speed_10) == 0x010, "JfgDogB31CtrlState.side_speed_10 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, turn_rate_14) == 0x014, "JfgDogB31CtrlState.turn_rate_14 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, water_level_5C) == 0x05C, "JfgDogB31CtrlState.water_level_5C mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, aim_yaw_offset_10A) == 0x10A, "JfgDogB31CtrlState.aim_yaw_offset_10A mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, aim_yaw_11C) == 0x11C, "JfgDogB31CtrlState.aim_yaw_11C mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, attitude_pitch_120) == 0x120, "JfgDogB31CtrlState.attitude_pitch_120 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, apply_platform_yaw_13E) == 0x13E, "JfgDogB31CtrlState.apply_platform_yaw_13E mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, water_bubble_timer_18A) == 0x18A, "JfgDogB31CtrlState.water_bubble_timer_18A mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, water_bubble_delay_18B) == 0x18B, "JfgDogB31CtrlState.water_bubble_delay_18B mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, flag_19C) == 0x19C, "JfgDogB31CtrlState.flag_19C mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, aim_world_yaw_1C6) == 0x1C6, "JfgDogB31CtrlState.aim_world_yaw_1C6 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, fire_hold_timer_1F4) == 0x1F4, "JfgDogB31CtrlState.fire_hold_timer_1F4 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, platform_obj_510) == 0x510, "JfgDogB31CtrlState.platform_obj_510 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, no_jump_534) == 0x534, "JfgDogB31CtrlState.no_jump_534 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, status_540) == 0x540, "JfgDogB31CtrlState.status_540 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, move_state_568) == 0x568, "JfgDogB31CtrlState.move_state_568 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, turn_timer_576) == 0x576, "JfgDogB31CtrlState.turn_timer_576 mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, jump_start_y_57C) == 0x57C, "JfgDogB31CtrlState.jump_start_y_57C mismatch");
STATIC_ASSERT(offsetof(JfgDogB31CtrlState, hover_thrust_594) == 0x594, "JfgDogB31CtrlState.hover_thrust_594 mismatch");
#endif

/* Tree / firefly object definition referenced by obj->def_40. */
typedef struct JfgPropB31Def {
    f32 base_scale_00;          /* 0x00 */
    u8 reserved_04[0x1B];       /* 0x04..0x1E */
    s8 variant_count_1F;        /* 0x1F */
    u8 reserved_20[0x02];       /* 0x20..0x21 */
    s8 trigger_count_22;        /* 0x22 */
    u8 reserved_23[0x31];       /* 0x23..0x53 */
    f32 shadow_scale_54;        /* 0x54 */
} JfgPropB31Def;

STATIC_ASSERT(offsetof(JfgPropB31Def, variant_count_1F) == 0x1F, "JfgPropB31Def.variant_count_1F mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Def, trigger_count_22) == 0x22, "JfgPropB31Def.trigger_count_22 mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Def, shadow_scale_54) == 0x54, "JfgPropB31Def.shadow_scale_54 mismatch");

/* Tree shadow descriptor referenced by obj->shadow_50. */
typedef struct JfgPropB31Shadow {
    f32 radius_00;              /* 0x00 */
} JfgPropB31Shadow;

/* Tree / firefly setup descriptor passed to treeInit / fireflyInit. */
typedef struct JfgPropB31Setup {
    s16 type_id_00;             /* 0x00 */
    u8 reserved_02[0x08];       /* 0x02..0x09 */
    u8 variant_0A;              /* 0x0A */
    u8 scale_0B;                /* 0x0B */
    u8 yaw_0C;                  /* 0x0C */
    u8 has_hitbox_0D;           /* 0x0D */
} JfgPropB31Setup;

STATIC_ASSERT(offsetof(JfgPropB31Setup, variant_0A) == 0x0A, "JfgPropB31Setup.variant_0A mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Setup, scale_0B) == 0x0B, "JfgPropB31Setup.scale_0B mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Setup, yaw_0C) == 0x0C, "JfgPropB31Setup.yaw_0C mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Setup, has_hitbox_0D) == 0x0D, "JfgPropB31Setup.has_hitbox_0D mismatch");

/* Tree / firefly actor object layout. */
typedef struct JfgPropB31Obj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x22];           /* 0x18..0x39 */
    u8 model_variant_3A;            /* 0x3A */
    u8 reserved_3B[0x05];           /* 0x3B..0x3F */
    JfgPropB31Def *def_40;          /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x04];           /* 0x44..0x47 */
#endif
    s16 obj_type_48;                /* 0x48 */
    s16 model_id_4A;                /* 0x4A */
    JfgB31Hitbox *hitbox_4C;        /* 0x4C */
    JfgPropB31Shadow *shadow_50;    /* 0x50 */
    u8 reserved_54[0x14];           /* 0x54..0x67 */
    s32 *snd_handle_68;             /* 0x68 */
    u8 reserved_6C[0x18];           /* 0x6C..0x83 */
    s32 runtime_flags;              /* 0x84 */
    s32 state_88;                   /* 0x88 */
    union {
        s32 state_8C;               /* 0x8C (firefly state) */
        struct {
            s16 shake_timer_8C;     /* 0x8C (tree shake timer) */
            s16 shake_vel_8E;       /* 0x8E (tree shake velocity) */
        } shake;
    } aux_8C;
} JfgPropB31Obj;

STATIC_ASSERT(offsetof(JfgPropB31Obj, pos) == 0x0C, "JfgPropB31Obj.pos mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, model_variant_3A) == 0x3A, "JfgPropB31Obj.model_variant_3A mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, def_40) == 0x40, "JfgPropB31Obj.def_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPropB31Obj, model_id_4A) == 0x4A, "JfgPropB31Obj.model_id_4A mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, hitbox_4C) == 0x4C, "JfgPropB31Obj.hitbox_4C mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, shadow_50) == 0x50, "JfgPropB31Obj.shadow_50 mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, snd_handle_68) == 0x68, "JfgPropB31Obj.snd_handle_68 mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, runtime_flags) == 0x84, "JfgPropB31Obj.runtime_flags mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, state_88) == 0x88, "JfgPropB31Obj.state_88 mismatch");
STATIC_ASSERT(offsetof(JfgPropB31Obj, aux_8C) == 0x8C, "JfgPropB31Obj.aux_8C mismatch");
#endif

/* Light setup descriptor passed to addObjectLight in dayInit. */
typedef struct JfgDayB31LightDesc {
    u8 type;                    /* 0x00 */
    u8 flags;                   /* 0x01 */
    u8 id;                      /* 0x02 */
    s8 joint_idx;               /* 0x03 */
    s16 offset_x;               /* 0x04 */
    s16 offset_y;               /* 0x06 */
    s16 offset_z;               /* 0x08 */
    s16 falloff_mode;           /* 0x0A */
    s16 radius;                 /* 0x0C */
    s16 cylinder_height;        /* 0x0E */
    u8 r;                       /* 0x10 */
    u8 g;                       /* 0x11 */
    u8 b;                       /* 0x12 */
    u8 intensity;               /* 0x13 */
    s16 colour_cycle_id;        /* 0x14 */
    u8 rot_x_hi;                /* 0x16 */
    u8 rot_y_hi;                /* 0x17 */
} JfgDayB31LightDesc;

STATIC_ASSERT(sizeof(JfgDayB31LightDesc) == 0x18, "JfgDayB31LightDesc must be 24 bytes");
STATIC_ASSERT(offsetof(JfgDayB31LightDesc, intensity) == 0x13, "JfgDayB31LightDesc.intensity mismatch");
STATIC_ASSERT(offsetof(JfgDayB31LightDesc, colour_cycle_id) == 0x14, "JfgDayB31LightDesc.colour_cycle_id mismatch");

/* Dynamic light object slice updated by dayUpdate. */
typedef struct JfgDayB31LightObj {
    u8 reserved_00[0x02];       /* 0x00..0x01 */
    u8 dirty_flags_02;          /* 0x02 */
    u8 reserved_03[0x55];       /* 0x03..0x57 */
    s16 rot_x_58;               /* 0x58 */
    s16 rot_y_5A;               /* 0x5A */
} JfgDayB31LightObj;

STATIC_ASSERT(offsetof(JfgDayB31LightObj, dirty_flags_02) == 0x02, "JfgDayB31LightObj.dirty_flags_02 mismatch");
STATIC_ASSERT(offsetof(JfgDayB31LightObj, rot_x_58) == 0x58, "JfgDayB31LightObj.rot_x_58 mismatch");
STATIC_ASSERT(offsetof(JfgDayB31LightObj, rot_y_5A) == 0x5A, "JfgDayB31LightObj.rot_y_5A mismatch");

/* Day-night keyframe entry in gMod023_daygetfog_data_1 (12 entries x 20 bytes). */
typedef struct JfgDayKeyframeB31 {
    u8 fade_r;                  /* 0x00 */
    u8 fade_g;                  /* 0x01 */
    u8 fade_b;                  /* 0x02 */
    u8 fog_r;                   /* 0x03 */
    u8 fog_g;                   /* 0x04 */
    u8 fog_b;                   /* 0x05 */
    u16 fog_near;               /* 0x06 */
    u16 fog_far;                /* 0x08 */
    u8 light_r;                 /* 0x0A */
    u8 light_g;                 /* 0x0B */
    u8 light_b;                 /* 0x0C */
    u8 light_intensity;         /* 0x0D */
    s16 light_rot_y;            /* 0x0E */
    s16 light_rot_x;            /* 0x10 */
    u8 sky_col_a;               /* 0x12 */
    u8 sky_col_b;               /* 0x13 */
} JfgDayKeyframeB31;

STATIC_ASSERT(sizeof(JfgDayKeyframeB31) == 0x14, "JfgDayKeyframeB31 must be 20 bytes");
STATIC_ASSERT(offsetof(JfgDayKeyframeB31, fog_near) == 0x06, "JfgDayKeyframeB31.fog_near mismatch");
STATIC_ASSERT(offsetof(JfgDayKeyframeB31, light_rot_y) == 0x0E, "JfgDayKeyframeB31.light_rot_y mismatch");
STATIC_ASSERT(offsetof(JfgDayKeyframeB31, sky_col_a) == 0x12, "JfgDayKeyframeB31.sky_col_a mismatch");

/* Level descriptor slice returned by levelGetLevel() and stored in `level`. */
typedef struct JfgLevelB31State {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    u8 model_flags_mode_68;     /* 0x68 */
    u8 reserved_69[0x03];       /* 0x69..0x6B */
    s8 hit_mode_6C;             /* 0x6C */
    u8 reserved_6D[0x1B];       /* 0x6D..0x87 */
    s16 water_tex_88;           /* 0x88 */
    u8 reserved_8A[0x51];       /* 0x8A..0xDA */
    u8 sky_col_a_next_DB;       /* 0xDB */
    u8 sky_col_a_DC;            /* 0xDC */
    u8 reserved_DD;             /* 0xDD */
    u8 sky_col_b_DE;            /* 0xDE */
    u8 sky_dirty_DF;            /* 0xDF */
    u8 reserved_E0[0x12];       /* 0xE0..0xF1 */
    s8 reflect_flag_F2;         /* 0xF2 */
} JfgLevelB31State;

STATIC_ASSERT(offsetof(JfgLevelB31State, model_flags_mode_68) == 0x68, "JfgLevelB31State.model_flags_mode_68 mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, hit_mode_6C) == 0x6C, "JfgLevelB31State.hit_mode_6C mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, water_tex_88) == 0x88, "JfgLevelB31State.water_tex_88 mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, sky_col_a_next_DB) == 0xDB, "JfgLevelB31State.sky_col_a_next_DB mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, sky_col_a_DC) == 0xDC, "JfgLevelB31State.sky_col_a_DC mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, sky_col_b_DE) == 0xDE, "JfgLevelB31State.sky_col_b_DE mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, sky_dirty_DF) == 0xDF, "JfgLevelB31State.sky_dirty_DF mismatch");
STATIC_ASSERT(offsetof(JfgLevelB31State, reflect_flag_F2) == 0xF2, "JfgLevelB31State.reflect_flag_F2 mismatch");

/* Object light record attached at obj->light_54. */
typedef struct JfgDayB31ObjLight {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s32 cycle_10;               /* 0x10 */
} JfgDayB31ObjLight;

STATIC_ASSERT(offsetof(JfgDayB31ObjLight, cycle_10) == 0x10, "JfgDayB31ObjLight.cycle_10 mismatch");

/* Object definition slice for day-light opt-out check. */
typedef struct JfgDayB31ObjDef {
    u8 reserved_00[0x1E];       /* 0x00..0x1D */
    s8 no_day_light_1E;         /* 0x1E */
} JfgDayB31ObjDef;

STATIC_ASSERT(offsetof(JfgDayB31ObjDef, no_day_light_1E) == 0x1E, "JfgDayB31ObjDef.no_day_light_1E mismatch");

/* Object instance slice iterated by objGetObjList in dayUpdate. */
typedef struct JfgDayB31Obj {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    JfgDayB31ObjDef *def_40;    /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x10];       /* 0x44..0x53 */
#else
    u8 reserved_44[0x0C];
#endif
    JfgDayB31ObjLight *light_54;/* 0x54 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_58[0x49];       /* 0x58..0xA0 */
#else
    u8 reserved_58[0x45];
#endif
    u8 skip_day_light_A1;       /* 0xA1 */
} JfgDayB31Obj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDayB31Obj, def_40) == 0x40, "JfgDayB31Obj.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgDayB31Obj, light_54) == 0x54, "JfgDayB31Obj.light_54 mismatch");
STATIC_ASSERT(offsetof(JfgDayB31Obj, skip_day_light_A1) == 0xA1, "JfgDayB31Obj.skip_day_light_A1 mismatch");
#endif

/* Zero-cast ABI adapters and overlay global accessors. */
static inline JfgDogB31ActorObj *jfgDogB31AsActorObj(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline JfgDogB31CtrlState *jfgDogB31AsCtrlState(OpaquePtr ctrl_raw) {
    return ctrl_raw;
}

static inline JfgDogB31SpawnedObj *jfgDogB31AsSpawnedObj(OpaquePtr spawned_raw) {
    return spawned_raw;
}

static inline s32 jfgB31PtrToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 jfgB31FloatToWord(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 jfgDogB31DecodeF32Arg(const f32 *raw_bits_arg) {
    /*
     * TODO: game_api.h types dogcontrol_step_8 param 4 as f32 * whereas the
     * binary passes f32 dt_frames by value in 0x10($sp).
     */
    u32 raw_bits = (u32)(uintptr_t)raw_bits_arg;
    f32 val = 0.0f;
    memcpy(&val, &raw_bits, sizeof(val));
    return val;
}

static inline const JfgDogB31ControlModeKeys *jfgDogB31GetControlModeKeys(void) {
    return (const JfgDogB31ControlModeKeys *)(uintptr_t)controlModeKeys;
}

static inline JfgPropB31Obj *jfgPropB31AsObj(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline const JfgPropB31Setup *jfgPropB31AsSetup(OpaquePtr setup_raw) {
    return setup_raw;
}

static inline s32 jfgObjB31PlaySndXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *out_handle) {
    /*
     * TODO: game_api.h types amSndPlayXYZ pos.x/z as s32 instead of f32.
     */
    s32 x_bits = jfgB31FloatToWord(pos.x);
    s32 z_bits = jfgB31FloatToWord(pos.z);
    return amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, out_handle);
}

static inline JfgLevelB31State *jfgDayB31GetLevel(void) {
    void *raw = levelGetLevel();
    return raw;
}

static inline const JfgLevelB31State *jfgTrackB31GetLevelGlobal(void) {
    return (const JfgLevelB31State *)(uintptr_t)level;
}

static inline const JfgDayKeyframeB31 *jfgDayB31GetKeyframes(void) {
    const void *raw = &gMod023_daygetfog_data_1;
    return raw;
}

static inline JfgDayB31LightObj *jfgDayB31GetDayLight(void) {
    return gMod023_daygetfog_data_2;
}

static inline JfgDayB31Obj *jfgDayB31AsObj(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline s32 jfgDayB31LerpFixed14(s32 start_val, s32 end_val, s32 t_fixed14) {
    return start_val + (((end_val - start_val) * t_fixed14) >> 14);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B31_H */
