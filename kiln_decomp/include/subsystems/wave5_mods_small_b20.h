#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B20_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B20_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/camera/mod_camera_2_ops.c and mod_camera_3.c
 * (batch wave5_mods_small_b20).
 */

/* Hovership camera / flight control constants (mod_053_hovershipcamera). */
#define JFG_HOVER_AIM_KEY_MASK          0x0010
#define JFG_HOVER_BRAKE_KEY_MASK        0x4000
#define JFG_HOVER_BOOST_KEY_MASK        0x8000
#define JFG_HOVER_MULTI_RACE_TYPE       4U
#define JFG_HOVER_MANUAL_AIM_MODE       0x0BU
#define JFG_HOVER_BOOST_DURATION        0x1A4
#define JFG_HOVER_BOOST_SFX_ID          0x18F
#define JFG_HOVER_BOOST_SFX_PRIORITY    4U
#define JFG_HOVER_MODE_SWITCH_FRAMES    0x0F
#define JFG_HOVER_TURN_YAW_STEP         0x88C
#define JFG_HOVER_TURN_DIR_CENTER       8U
#define JFG_HOVER_TURN_DIR_MAX          0x10U
#define JFG_HOVER_TURN_DIFF_THRESH      0x280
#define JFG_HOVER_TURN_SPIN_FRAMES      0x3C
#define JFG_HOVER_TURN_FLIP_THRESH      0x7000
#define JFG_HOVER_TURN_ALIGN_TOL        0x38D
#define JFG_HOVER_YAW_DAMP_DEFAULT      0.94f
#define JFG_HOVER_ACCEL_DECEL_FACTOR    0.985f
#define JFG_HOVER_PITCH_TILT_SCALE      8192.0f
#define JFG_HOVER_PITCH_TILT_MIN        (-0xC00)
#define JFG_HOVER_PITCH_TILT_MAX        0xE00
#define JFG_HOVER_ROLL_TILT_SCALE       6.0f
#define JFG_HOVER_ROLL_TILT_MIN         (-0x1100)
#define JFG_HOVER_ROLL_TILT_MAX         0x1100
#define JFG_HOVER_AIM_FOV_STEP          ((s16)0x0E38)
#define JFG_HOVER_AIM_PITCH_MIN         (-0x2AAA)
#define JFG_HOVER_AIM_PITCH_MAX         0x2AAA
#define JFG_HOVER_ANGLE_FLIP            0x8000
#define JFG_HOVER_HEIGHT_GAUGE_SCALE    0.03125f
#define JFG_HOVER_HEIGHT_MAX            1.5f
#define JFG_HOVER_SINK_TIMER_LIMIT      0x80
#define JFG_HOVER_DEAD_FLAG_BIT         0x0400
#define JFG_HOVER_RUMBLE_TIME           0x28
#define JFG_HOVER_RUMBLE_STRENGTH       0.2f

/* Hovership aiming display-list / register command constants. */
#define JFG_HOVER_CMD_PITCH_LAG         0x24
#define JFG_HOVER_CMD_YAW_LAG           0x26
#define JFG_HOVER_CMD_AIM_PITCH         0x18
#define JFG_HOVER_CMD_AIM_YAW           0x1A
#define JFG_HOVER_CMD_EYE_PITCH         0x12
#define JFG_HOVER_CMD_EYE_YAW           0x14
#define JFG_HOVER_CMD_COUNT             12

/* Transformer pad & menu camera constants (mod_129_transformerinit, mod_135_menucamfacingtvcleanup). */
#define JFG_XFORM_OBJ_TYPE_PAD          0x7C
#define JFG_XFORM_TRIGGER_KEY_MASK      0x8000U
#define JFG_XFORM_MIN_HP                0x100
#define JFG_XFORM_CHAR_MASK             0x1FU
#define JFG_XFORM_CHAR_CLEAR_MASK       0xFFE0U
#define JFG_XFORM_INVULN_FRAMES         0x0A
#define JFG_XFORM_STEP1_HEIGHT_BITS     0x40800000
#define JFG_XFORM_ENTER_SFX_ID          0x18U
#define JFG_XFORM_SWAP_SFX_ID           0xDBU
#define JFG_XFORM_ENTER_DELAY           0xF0U
#define JFG_XFORM_FADE_IN_DELAY         0x4BU
#define JFG_XFORM_FADE_OUT_DELAY        0x3CU
#define JFG_XFORM_CAM_DEFAULT_DIST      120.0f
#define JFG_XFORM_CAM_ANG_ACCEL         8
#define JFG_XFORM_CAM_ANG_VEL_MAX       0xC0
#define JFG_XFORM_BOB_AMP               8.0f
#define JFG_XFORM_HOVER_BASE_HEIGHT     40.0f
#define JFG_XFORM_DEF_ATTACH_FLAG       0x08U
#define JFG_XFORM_GFX_ALLOC_SIZE        0x400
#define JFG_XFORM_GFX_MODE              0x0B
#define JFG_XFORM_GFX_ALPHA             0xFF

#define JFG_MENU_CAM_TARGET_KIND        8U
#define JFG_MENU_CAM_INIT_TIMER         0x28

/* Hitbox block pointed to by obj->hitbox (+0x4C). */
typedef struct JfgHoverHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
} JfgHoverHitbox;

STATIC_ASSERT(offsetof(JfgHoverHitbox, hp) == 0x06, "JfgHoverHitbox.hp offset mismatch");

/* Hovership / player actor object slice (passed as s16 * in hovershipcamera_step_*). */
typedef struct JfgHoverObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
    f32 vel_y;                  /* 0x20 */
    u32 reserved_24;            /* 0x24 */
    f32 slope_metric_28;        /* 0x28 */
    u8 reserved_2C[0x20];       /* 0x2C..0x4B */
    JfgHoverHitbox *hitbox;     /* 0x4C */
} JfgHoverObj;

STATIC_ASSERT(offsetof(JfgHoverObj, rot_y) == 0x02, "JfgHoverObj.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverObj, flags_06) == 0x06, "JfgHoverObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverObj, pos) == 0x0C, "JfgHoverObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverObj, vel_y) == 0x20, "JfgHoverObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverObj, slope_metric_28) == 0x28, "JfgHoverObj.slope_metric_28 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHoverObj, hitbox) == 0x4C, "JfgHoverObj.hitbox offset mismatch");
#endif

/* Hovership controller runtime state block (mod_053_hovershipcamera). */
typedef struct JfgHoverCtrlState {
    s8 player_id;               /* 0x000 */
    s8 char_slot;               /* 0x001 */
    u8 mode_02;                 /* 0x002 */
    u8 prev_mode_03;            /* 0x003 */
    f32 move_speed_04;          /* 0x004 */
    u8 reserved_008[0x08];      /* 0x008..0x00F */
    f32 side_speed_10;          /* 0x010 */
    u8 reserved_014[0x4C];      /* 0x014..0x05F */
    f32 thrust_gauge_60;        /* 0x060 */
    u8 reserved_064[0xA0];      /* 0x064..0x103 */
    s16 cam_yaw_base_104;       /* 0x104 */
    u8 reserved_106[0x16];      /* 0x106..0x11B */
    s16 aim_yaw_11C;            /* 0x11C */
    u8 reserved_11E[0x0A];      /* 0x11E..0x127 */
    s16 body_yaw_128;           /* 0x128 */
    u8 reserved_12A[0x12];      /* 0x12A..0x13B */
    s16 turn_target_yaw_13C;    /* 0x13C */
    u8 turn_mode_13E;           /* 0x13E */
    u8 turn_dir_13F;            /* 0x13F */
    u8 reserved_140[0x53];      /* 0x140..0x192 */
    s8 sink_flag_193;           /* 0x193 */
    u8 reserved_194[0x08];      /* 0x194..0x19B */
    s8 sink_timer_19C;          /* 0x19C */
    u8 reserved_19D[0x29];      /* 0x19D..0x1C5 */
    s16 aim_world_yaw_1C6;      /* 0x1C6 */
    s16 aim_world_pitch_1C8;    /* 0x1C8 */
    s16 aim_world_yaw_prev_1CA; /* 0x1CA */
    s16 aim_world_pitch_prev_1CC; /* 0x1CC */
    s16 aim_yaw_cur_1CE;        /* 0x1CE */
    s16 aim_pitch_cur_1D0;      /* 0x1D0 */
    u8 reserved_1D2[0x0A];      /* 0x1D2..0x1DB */
    s16 aim_yaw_lag_1DC;        /* 0x1DC */
    s16 aim_pitch_lag_1DE;      /* 0x1DE */
    s16 aim_pitch_smoothed_1E0; /* 0x1E0 */
    s16 aim_pitch_bias_1E2;     /* 0x1E2 */
    f32 aim_aux_1E4;            /* 0x1E4 */
    f32 aim_aux_1E8;            /* 0x1E8 */
    u8 reserved_1EC[0x08];      /* 0x1EC..0x1F3 */
    s8 mode_timer_1F4;          /* 0x1F4 */
    u8 reserved_1F5;            /* 0x1F5 */
    s8 bob_phase_1F6;           /* 0x1F6 */
    s8 bob_amp_1F7;             /* 0x1F7 */
    u8 reserved_1F8[0x349];     /* 0x1F8..0x540 */
    u8 flags_541;               /* 0x541 */
    u8 reserved_542[0x26];      /* 0x542..0x567 */
    u8 weapon_mode_568;         /* 0x568 */
    u8 reserved_569[0x0D];      /* 0x569..0x575 */
    s8 turn_timer_576;          /* 0x576 */
    u8 reserved_577[0x15];      /* 0x577..0x58B */
    s16 boost_timer_58C;        /* 0x58C */
    u8 reserved_58E[0x06];      /* 0x58E..0x593 */
    f32 hover_height_594;       /* 0x594 */
} JfgHoverCtrlState;

STATIC_ASSERT(offsetof(JfgHoverCtrlState, mode_02) == 0x002, "JfgHoverCtrlState.mode_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, move_speed_04) == 0x004, "JfgHoverCtrlState.move_speed_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, side_speed_10) == 0x010, "JfgHoverCtrlState.side_speed_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, thrust_gauge_60) == 0x060, "JfgHoverCtrlState.thrust_gauge_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, cam_yaw_base_104) == 0x104, "JfgHoverCtrlState.cam_yaw_base_104 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, aim_yaw_11C) == 0x11C, "JfgHoverCtrlState.aim_yaw_11C offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, body_yaw_128) == 0x128, "JfgHoverCtrlState.body_yaw_128 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, turn_target_yaw_13C) == 0x13C, "JfgHoverCtrlState.turn_target_yaw_13C offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, turn_mode_13E) == 0x13E, "JfgHoverCtrlState.turn_mode_13E offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, turn_dir_13F) == 0x13F, "JfgHoverCtrlState.turn_dir_13F offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, sink_flag_193) == 0x193, "JfgHoverCtrlState.sink_flag_193 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, sink_timer_19C) == 0x19C, "JfgHoverCtrlState.sink_timer_19C offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, aim_world_yaw_1C6) == 0x1C6, "JfgHoverCtrlState.aim_world_yaw_1C6 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, aim_yaw_lag_1DC) == 0x1DC, "JfgHoverCtrlState.aim_yaw_lag_1DC offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, aim_pitch_bias_1E2) == 0x1E2, "JfgHoverCtrlState.aim_pitch_bias_1E2 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, mode_timer_1F4) == 0x1F4, "JfgHoverCtrlState.mode_timer_1F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, bob_phase_1F6) == 0x1F6, "JfgHoverCtrlState.bob_phase_1F6 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, flags_541) == 0x541, "JfgHoverCtrlState.flags_541 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, weapon_mode_568) == 0x568, "JfgHoverCtrlState.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, turn_timer_576) == 0x576, "JfgHoverCtrlState.turn_timer_576 offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, boost_timer_58C) == 0x58C, "JfgHoverCtrlState.boost_timer_58C offset mismatch");
STATIC_ASSERT(offsetof(JfgHoverCtrlState, hover_height_594) == 0x594, "JfgHoverCtrlState.hover_height_594 offset mismatch");

/* Transformer pad state stored at transformer_obj->state (+0x68). */
typedef struct Wave5ModsSmallJfgTransformerState {
    f32 trigger_radius_sq;      /* 0x00 */
    f32 min_y;                  /* 0x04 */
    f32 max_y;                  /* 0x08 */
    u8 target_slot;             /* 0x0C */
    u8 phase;                   /* 0x0D */
    u8 next_phase;              /* 0x0E */
    u8 delay_timer;             /* 0x0F */
    s32 snd_handle;             /* 0x10 */
} Wave5ModsSmallJfgTransformerState;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerState, min_y) == 0x04, "JfgTransformerState.min_y offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerState, target_slot) == 0x0C, "JfgTransformerState.target_slot offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerState, phase) == 0x0D, "JfgTransformerState.phase offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerState, snd_handle) == 0x10, "JfgTransformerState.snd_handle offset mismatch");

/* Transformer pad object (obj_type == 0x7C). */
typedef struct Wave5ModsSmallJfgTransformerObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x30];       /* 0x18..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    Wave5ModsSmallJfgTransformerState *state; /* 0x68 */
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
    s32 anim_timer;             /* 0x88 */
    s32 active_flag;            /* 0x8C */
} Wave5ModsSmallJfgTransformerObj;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerObj, pos) == 0x0C, "JfgTransformerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerObj, obj_type) == 0x48, "JfgTransformerObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerObj, state) == 0x68, "JfgTransformerObj.state offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerObj, anim_timer) == 0x88, "JfgTransformerObj.anim_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgTransformerObj, active_flag) == 0x8C, "JfgTransformerObj.active_flag offset mismatch");
#endif

/* Model instance slice swapped during player character transformation. */
typedef struct JfgTransformerModelInst {
    BytePtr model_header;       /* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 anim_step_0A;            /* 0x0A */
} JfgTransformerModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTransformerModelInst, anim_step_0A) == 0x0A, "JfgTransformerModelInst.anim_step_0A offset mismatch");
#endif

/* Secondary attachment / backpack block updated when switching character models. */
typedef struct JfgTransformerAttachment {
    u8 reserved_00[0x34];       /* 0x00..0x33 */
    BytePtr gfx_buf_34;         /* 0x34 */
    u8 reserved_38[0x28];       /* 0x38..0x5F */
    JfgTransformerModelInst *model_60;   /* 0x60 */
    JfgTransformerModelInst *model_64;   /* 0x64 */
    JfgTransformerModelInst *model_b_68; /* 0x68 */
} JfgTransformerAttachment;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTransformerAttachment, gfx_buf_34) == 0x34, "JfgTransformerAttachment.gfx_buf_34 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerAttachment, model_60) == 0x60, "JfgTransformerAttachment.model_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerAttachment, model_b_68) == 0x68, "JfgTransformerAttachment.model_b_68 offset mismatch");
#endif

/* Object extra descriptor pointed to by player_obj->extra_def (+0x50). */
typedef struct JfgTransformerExtraDef {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 flags_0C;                /* 0x0C */
    u8 reserved_0D[0x0F];       /* 0x0D..0x1B */
    JfgTransformerAttachment *attach_1C; /* 0x1C */
} JfgTransformerExtraDef;

STATIC_ASSERT(offsetof(JfgTransformerExtraDef, flags_0C) == 0x0C, "JfgTransformerExtraDef.flags_0C offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTransformerExtraDef, attach_1C) == 0x1C, "JfgTransformerExtraDef.attach_1C offset mismatch");
#endif

/* Player controller state slice accessed by transformer functions. */
typedef struct JfgTransformerPlayerCtrl {
    s8 player_id;               /* 0x000 */
    s8 char_slot;               /* 0x001 */
    u8 reserved_002[0x46];      /* 0x002..0x047 */
    f32 anim_blend_48;          /* 0x048 */
    u8 reserved_04C[0xCC];      /* 0x04C..0x117 */
    f32 speed_scale_118;        /* 0x118 */
    u8 reserved_11C[0x6D];      /* 0x11C..0x188 */
    u8 transform_char_189;      /* 0x189 */
    u8 reserved_18A[0x15];      /* 0x18A..0x19E */
    s8 in_transformer_19F;      /* 0x19F */
    u8 reserved_1A0[0x3C8];     /* 0x1A0..0x567 */
    u8 weapon_mode_568;         /* 0x568 */
    u8 reserved_569[0x2B];      /* 0x569..0x593 */
    f32 hover_height_594;       /* 0x594 */
    u8 reserved_598[0x30];      /* 0x598..0x5C7 */
    s16 invuln_timer_5C8;       /* 0x5C8 */
} JfgTransformerPlayerCtrl;

STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, char_slot) == 0x001, "JfgTransformerPlayerCtrl.char_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, anim_blend_48) == 0x048, "JfgTransformerPlayerCtrl.anim_blend_48 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, speed_scale_118) == 0x118, "JfgTransformerPlayerCtrl.speed_scale_118 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, transform_char_189) == 0x189, "JfgTransformerPlayerCtrl.transform_char_189 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, in_transformer_19F) == 0x19F, "JfgTransformerPlayerCtrl.in_transformer_19F offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, weapon_mode_568) == 0x568, "JfgTransformerPlayerCtrl.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, hover_height_594) == 0x594, "JfgTransformerPlayerCtrl.hover_height_594 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerCtrl, invuln_timer_5C8) == 0x5C8, "JfgTransformerPlayerCtrl.invuln_timer_5C8 offset mismatch");

/* Player actor object slice used in transformerControl, transformerMovePlayer, and transformerinit_step_8. */
typedef struct JfgTransformerPlayerObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
    f32 vel_y;                  /* 0x20 */
    u32 reserved_24;            /* 0x24 */
    f32 anim_frame_28;          /* 0x28 */
    u8 reserved_2C[0x0F];       /* 0x2C..0x3A */
    s8 anim_id_3B;              /* 0x3B */
    u8 reserved_3C[0x10];       /* 0x3C..0x4B */
    JfgHoverHitbox *hitbox;     /* 0x4C */
    JfgTransformerExtraDef *extra_def; /* 0x50 */
    u8 reserved_54[0x14];       /* 0x54..0x67 */
    JfgTransformerPlayerCtrl *control; /* 0x68 */
    JfgTransformerModelInst **model_insts; /* 0x6C */
} JfgTransformerPlayerObj;

STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, pos) == 0x0C, "JfgTransformerPlayerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, vel_y) == 0x20, "JfgTransformerPlayerObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, anim_frame_28) == 0x28, "JfgTransformerPlayerObj.anim_frame_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, anim_id_3B) == 0x3B, "JfgTransformerPlayerObj.anim_id_3B offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, hitbox) == 0x4C, "JfgTransformerPlayerObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, extra_def) == 0x50, "JfgTransformerPlayerObj.extra_def offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, control) == 0x68, "JfgTransformerPlayerObj.control offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerPlayerObj, model_insts) == 0x6C, "JfgTransformerPlayerObj.model_insts offset mismatch");
#endif

/* Per-character save state slice returned by mainGetGameCharacter(). */
typedef struct JfgTransformerGameChar {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    u16 flags_04;               /* 0x04 */
    u8 reserved_06[0x0C];       /* 0x06..0x11 */
    s16 charges_12;             /* 0x12 */
} JfgTransformerGameChar;

STATIC_ASSERT(offsetof(JfgTransformerGameChar, flags_04) == 0x04, "JfgTransformerGameChar.flags_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerGameChar, charges_12) == 0x12, "JfgTransformerGameChar.charges_12 offset mismatch");

/* Camera object slice accessed by transformerinit_step_7 and transformerCamera. */
typedef struct JfgTransformerCamObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    u8 reserved_04[0x08];       /* 0x04..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgTransformerCamObj;

STATIC_ASSERT(offsetof(JfgTransformerCamObj, pos) == 0x0C, "JfgTransformerCamObj.pos offset mismatch");

/* Menu camera focus & TV camera structs (mod_135_menucamfacingtvcleanup). */
typedef struct JfgMenuCamAnimPath {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    f32 speed_0C;               /* 0x0C */
} JfgMenuCamAnimPath;

STATIC_ASSERT(offsetof(JfgMenuCamAnimPath, speed_0C) == 0x0C, "JfgMenuCamAnimPath.speed_0C offset mismatch");

typedef struct JfgMenuCamFocusParams {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 anim_id_0C;              /* 0x0C */
    u8 anim_speed_0D;           /* 0x0D */
} JfgMenuCamFocusParams;

STATIC_ASSERT(offsetof(JfgMenuCamFocusParams, anim_id_0C) == 0x0C, "JfgMenuCamFocusParams.anim_id_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamFocusParams, anim_speed_0D) == 0x0D, "JfgMenuCamFocusParams.anim_speed_0D offset mismatch");

typedef struct JfgMenuCamCandidateDef {
    u8 reserved_00[0x1B];       /* 0x00..0x1A */
    u8 kind_1B;                 /* 0x1B */
} JfgMenuCamCandidateDef;

STATIC_ASSERT(offsetof(JfgMenuCamCandidateDef, kind_1B) == 0x1B, "JfgMenuCamCandidateDef.kind_1B offset mismatch");

typedef struct JfgMenuCamCandidateObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x28];       /* 0x18..0x3F */
    JfgMenuCamCandidateDef *def; /* 0x40 */
} JfgMenuCamCandidateObj;

STATIC_ASSERT(offsetof(JfgMenuCamCandidateObj, pos) == 0x0C, "JfgMenuCamCandidateObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuCamCandidateObj, def) == 0x40, "JfgMenuCamCandidateObj.def offset mismatch");
#endif

typedef struct JfgMenuCamFocusState {
    JfgMenuCamCandidateObj *focus_obj; /* 0x00 */
    JfgMenuCamAnimPath *anim_path;     /* 0x04 */
} JfgMenuCamFocusState;

typedef struct JfgMenuCamFocusObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    JfgMenuCamFocusParams *params; /* 0x3C */
    u8 reserved_40[0x28];       /* 0x40..0x67 */
    JfgMenuCamFocusState *state; /* 0x68 */
} JfgMenuCamFocusObj;

STATIC_ASSERT(offsetof(JfgMenuCamFocusObj, pos) == 0x0C, "JfgMenuCamFocusObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuCamFocusObj, params) == 0x3C, "JfgMenuCamFocusObj.params offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamFocusObj, state) == 0x68, "JfgMenuCamFocusObj.state offset mismatch");
#endif

typedef struct JfgMenuCamState {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    f32 timer_f_28;             /* 0x28 */
    u8 reserved_2C[0x1E];       /* 0x2C..0x49 */
    s16 state_4A;               /* 0x4A */
    u8 reserved_4C[0x04];       /* 0x4C..0x4F */
    s8 active_flag_50;          /* 0x50 */
    u8 reserved_51[0x03];       /* 0x51..0x53 */
    s8 timer_54;                /* 0x54 */
} JfgMenuCamState;

STATIC_ASSERT(offsetof(JfgMenuCamState, timer_f_28) == 0x28, "JfgMenuCamState.timer_f_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamState, state_4A) == 0x4A, "JfgMenuCamState.state_4A offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamState, active_flag_50) == 0x50, "JfgMenuCamState.active_flag_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamState, timer_54) == 0x54, "JfgMenuCamState.timer_54 offset mismatch");

typedef struct JfgMenuCamObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgMenuCamState *state;     /* 0x68 */
} JfgMenuCamObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuCamObj, state) == 0x68, "JfgMenuCamObj.state offset mismatch");
#endif

/* Zero-cast inline ABI adapters bridging game_api.h signatures. */

static inline JfgHoverObj *jfgHoverObjFromS16(s16 *obj_raw) {
    return (JfgHoverObj *)(void *)obj_raw;
}

static inline s32 jfgHoverObjToS32(const JfgHoverObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline JfgHoverCtrlState *jfgHoverStateFromS32(s32 raw) {
    return (JfgHoverCtrlState *)(intptr_t)raw;
}

static inline s32 jfgCamF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline const s32 *jfgCamKeysPtrFromAddr(u32 addr) {
    return (const s32 *)(uintptr_t)addr;
}

static inline s16 *jfgHoverCmdCursorGet(const OpaquePtr *cursor) {
    return (s16 *)(*cursor);
}

static inline OpaquePtr jfgHoverCmdCursorAdvance(s16 *next_ptr) {
    return (OpaquePtr)next_ptr;
}

static inline JfgTransformerPlayerObj *jfgTransformerPlayerFromS32(s32 addr) {
    return (JfgTransformerPlayerObj *)(intptr_t)addr;
}

static inline Wave5ModsSmallJfgTransformerObj *jfgTransformerObjFromBytePtr(BytePtr ptr) {
    return (Wave5ModsSmallJfgTransformerObj *)(void *)ptr;
}

static inline s32 jfgTransformerStateToS32(const Wave5ModsSmallJfgTransformerState *state) {
    return (s32)(intptr_t)state;
}

static inline const s16 *jfgTransformerModelListFromS32(s32 addr) {
    return (const s16 *)(intptr_t)addr;
}

static inline BytePtr jfgClearScreenDescAsBytePtr(s32 *desc) {
    return (BytePtr)desc;
}

static inline BytePtr jfgTransformerBytePtrFromModelInst(JfgTransformerModelInst *inst) {
    return (BytePtr)inst;
}

static inline f32 jfgReadF32Word(const s32 *word_ptr) {
    f32 val = 0.0f;
    memcpy(&val, word_ptr, sizeof(val));
    return val;
}

static inline void jfgWriteF32Word(s32 *word_ptr, f32 val) {
    memcpy(word_ptr, &val, sizeof(val));
}

static inline JfgMenuCamCandidateObj *jfgMenuCamCandidateFromBytePtr(BytePtr ptr) {
    return (JfgMenuCamCandidateObj *)(void *)ptr;
}

static inline s32 jfgMenuCamObjToS32(const void *obj) {
    return (s32)(intptr_t)obj;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B20_H */
