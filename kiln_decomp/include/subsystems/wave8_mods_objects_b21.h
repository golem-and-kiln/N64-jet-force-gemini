#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B21_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B21_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_3_ops.c and
 * src/game/modules/objects/mod_objects_vela_aim.c (batch wave8_mods_objects_b21).
 *
 * TODO (shared header / symbol_addrs.txt notes):
 * - controlUpdatePlayerAim in binary receives 8 args (extra s32 frames at 0x1C($sp));
 *   game_api.h declares 7 args.
 * - controlHangOK / controlGrabOK in binary receive dt at 0x10($sp) before
 *   ledge_params_raw at 0x14($sp); game_api.h declares 5 args (omitting dt).
 * - girlcontrol_step_18 in game_api.h types arg0 as f32 instead of OpaquePtr.
 * - girlcontrol_step_26 / girlcontrol_step_27 in game_api.h type arg2/arg3 as s32
 *   whereas binary passes f32 stick_mag / f32 or s16 stick_yaw.
 * - mainPlayerHas / mainPlayerCollected in binary receive (player_id, char_slot, 0xA);
 *   game_api.h declares 1 and 2 args respectively.
 * - amSndStop in binary receives sound handle in $a0; game_api.h types amSndStop(void).
 * - controlSetRumble in binary receives 5 args (player_id, mask1, mask2, cursor_ptr,
 *   rumble_accum / frames); game_api.h types controlSetRumble(s32, s32, s32).
 * - gMod015_girlcontrol_data_3 (0x81048170) is 0x1C bytes of ledge params followed at
 *   +0x1C (0x8104818C) by a u32 surface runtime-flags table indexed by level->surface_type.
 * - gMod015_girlcontrol_data_4 (6 x s32 bone IDs) and gMod015_girlcontrol_data_5
 *   (6 x f32 scales) are arrays rather than scalar s32s in jfg_overlay_globals.h.
 */

/* Vela player movement state IDs (ctrl->move_state). */
typedef enum JfgGirlCtrlMoveState {
    JFG_GIRL_CTRL_STATE_GROUND     = 0,
    JFG_GIRL_CTRL_STATE_WALK       = 1,
    JFG_GIRL_CTRL_STATE_RUN        = 2,
    JFG_GIRL_CTRL_STATE_AIR        = 3,
    JFG_GIRL_CTRL_STATE_SWIM       = 4,
    JFG_GIRL_CTRL_STATE_CLIMB      = 5,
    JFG_GIRL_CTRL_STATE_HANG       = 6,
    JFG_GIRL_CTRL_STATE_LEDGE_UP   = 7,
    JFG_GIRL_CTRL_STATE_GRAB       = 8,
    JFG_GIRL_CTRL_STATE_DEAD       = 10,
    JFG_GIRL_CTRL_STATE_SLIDE      = 11,
    JFG_GIRL_CTRL_STATE_SPECIAL    = 12
} JfgGirlCtrlMoveState;

/* Action animation IDs passed to girlcontrol_step_16. */
#define JFG_GIRL_CTRL_ACT_STRAFE_R_FAST  0x0B
#define JFG_GIRL_CTRL_ACT_STRAFE_R_AIM   0x0C
#define JFG_GIRL_CTRL_ACT_THROW_A        0x16
#define JFG_GIRL_CTRL_ACT_DEATH          0x18
#define JFG_GIRL_CTRL_ACT_FALL           0x19
#define JFG_GIRL_CTRL_ACT_SWIM_IDLE      0x2C
#define JFG_GIRL_CTRL_ACT_SWIM_MOVE      0x2D
#define JFG_GIRL_CTRL_ACT_SIDEKICK_LOCK  0x2F
#define JFG_GIRL_CTRL_ACT_THROW_B        0x31
#define JFG_GIRL_CTRL_ACT_STRAFE_L_FAST  0x32
#define JFG_GIRL_CTRL_ACT_STRAFE_L_AIM   0x33

/* Controller input masks & weapon/character constants. */
#define JFG_GIRL_CTRL_KEY_AIM_HOLD       0x10U
#define JFG_GIRL_CTRL_WEAPON_SNIPER      7U
#define JFG_GIRL_CTRL_WEAPONS_ALL_COUNT  0x0FU
#define JFG_GIRL_CTRL_WEAPONS_ALL_MASK   0x7FFFU
#define JFG_GIRL_CTRL_ITEM_JETPACK_FLAG  0x20U
#define JFG_GIRL_CTRL_QUICK_WEAPON_COUNT 4
#define JFG_GIRL_CTRL_DEFORM_PART_COUNT  6
#define JFG_GIRL_CTRL_CHAR_LUPUS         2

/* Physics, water, shadow, and health thresholds. */
#define JFG_GIRL_CTRL_SENSITIVITY_DEF    0.0625f
#define JFG_GIRL_CTRL_JOY_MAX_MAG        65.0f
#define JFG_GIRL_CTRL_VEL_XZ_LIMIT       20.0f
#define JFG_GIRL_CTRL_VEL_Y_MIN          (-20.0f)
#define JFG_GIRL_CTRL_VEL_Y_MAX          15.0f
#define JFG_GIRL_CTRL_SWIM_VEL_EPS       0.5f
#define JFG_GIRL_CTRL_WADE_VEL_EPS       1.0f
#define JFG_GIRL_CTRL_SHADOW_DIST_MAX    50.0f
#define JFG_GIRL_CTRL_LIGHT_MAX_DIFF     64.0f
#define JFG_GIRL_CTRL_STRAFE_MAX         2.5f
#define JFG_GIRL_CTRL_AIM_MOVE_MAX       3.0f
#define JFG_GIRL_CTRL_RUN_SPEED_THRESH   3.0f
#define JFG_GIRL_CTRL_WALK_SPEED_THRESH  1.75f
#define JFG_GIRL_CTRL_FALL_TRIGGER_TICKS 0x10
#define JFG_GIRL_CTRL_AIM_LOCK_TICKS     0x28
#define JFG_GIRL_CTRL_HIT_STUN_TICKS     0x3C
#define JFG_GIRL_CTRL_HP_MIN_ALIVE       0x100
#define JFG_GIRL_CTRL_HP_INVULN          0x2200
#define JFG_GIRL_CTRL_SHIELD_DUR_TICKS   0x78
#define JFG_GIRL_CTRL_YAW_HALF_TURN      0x8000

/* Surface / poly height flags & sound IDs. */
#define JFG_GIRL_CTRL_POLY_WATER_MASK    0x80002000U
#define JFG_GIRL_CTRL_POLY_WATER_BIT     0x2000
#define JFG_GIRL_CTRL_HIT_LAVA_MASK      0x8000
#define JFG_GIRL_CTRL_FLAME_BURN_FLAGS   0x800
#define JFG_GIRL_CTRL_FLAME_IGN_FLAGS    0x400
#define JFG_GIRL_CTRL_TUNE_DEATH         0x38U
#define JFG_GIRL_CTRL_SFX_WADE           0x1C
#define JFG_GIRL_CTRL_SFX_JET            0x9C
#define JFG_GIRL_CTRL_SFX_BURN           0x214

/* Aiming & tilt command constants. */
#define JFG_GIRL_CTRL_AIM_H_RANGE        0xE38
#define JFG_GIRL_CTRL_AIM_V_MIN          (-0x2AAA)
#define JFG_GIRL_CTRL_AIM_V_MAX          0x2AAA
#define JFG_GIRL_CTRL_TILT_CMD_END       0x1000
#define JFG_GIRL_CTRL_TILT_CMD_SCALE_BIT 0x4000
#define JFG_GIRL_CTRL_TILT_CMD_LEAN      0x56
#define JFG_GIRL_CTRL_FLAG540_CHARGING   0x80U
#define JFG_GIRL_CTRL_FLAG540_SPIN_MASK  0x30U
#define JFG_GIRL_CTRL_FLAG540_BARREL     0x04U
#define JFG_GIRL_CTRL_FLAG543_HEAD_SCALE 0x40U

/* Hitbox record referenced at obj->hitbox (+0x4C). */
typedef struct JfgGirlCtrlHitbox {
    u8 pad_00[6];          /* 0x00..0x05: unreferenced padding */
    s16 hp;                     /* 0x06 */
} JfgGirlCtrlHitbox;

STATIC_ASSERT(offsetof(JfgGirlCtrlHitbox, hp) == 0x06, "JfgGirlCtrlHitbox.hp offset mismatch");

/* Shadow descriptor referenced at obj->shadow (+0x50). */
typedef struct JfgGirlCtrlShadow {
    u8 pad_00[0x0E];       /* 0x00..0x0D: unreferenced padding */
    s8 alpha;                   /* 0x0E */
} JfgGirlCtrlShadow;

STATIC_ASSERT(offsetof(JfgGirlCtrlShadow, alpha) == 0x0E, "JfgGirlCtrlShadow.alpha offset mismatch");

/* Ground shadow/ripple state referenced at obj->ground_fx (+0x58). */
typedef struct JfgGirlCtrlGroundFx {
    u8 pad_00[0x75];       /* 0x00..0x74: unreferenced padding */
    s8 shadow_active;           /* 0x75 */
    u8 pad_76[0x0A];       /* 0x76..0x7F: unreferenced padding */
    f32 shadow_y;               /* 0x80 */
    u8 *ripple_flags;           /* 0x84 */
} JfgGirlCtrlGroundFx;

STATIC_ASSERT(offsetof(JfgGirlCtrlGroundFx, shadow_active) == 0x75, "JfgGirlCtrlGroundFx.shadow_active offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlGroundFx, shadow_y) == 0x80, "JfgGirlCtrlGroundFx.shadow_y offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlCtrlGroundFx, ripple_flags) == 0x84, "JfgGirlCtrlGroundFx.ripple_flags offset mismatch");
#endif

/* Animation model definition referenced by JfgGirlCtrlAnimInst::def (+0x00). */
typedef struct JfgGirlCtrlAnimDef {
    u8 pad_00[0x11];       /* 0x00..0x10: unreferenced padding */
    u8 tex_anim_count;          /* 0x11 */
} JfgGirlCtrlAnimDef;

STATIC_ASSERT(offsetof(JfgGirlCtrlAnimDef, tex_anim_count) == 0x11, "JfgGirlCtrlAnimDef.tex_anim_count offset mismatch");

/* Camera/ground reference attached to anim_inst->cam_target (+0x70). */
typedef struct JfgGirlCtrlAnimTarget {
    u8 pad_00[0x70];       /* 0x00..0x6F: unreferenced padding */
    f32 ground_y;               /* 0x70 */
} JfgGirlCtrlAnimTarget;

STATIC_ASSERT(offsetof(JfgGirlCtrlAnimTarget, ground_y) == 0x70, "JfgGirlCtrlAnimTarget.ground_y offset mismatch");

/* Sub-object animation instance at obj->subobj_list[obj->subobj_idx]. */
typedef struct JfgGirlCtrlAnimInst {
    JfgGirlCtrlAnimDef *def;            /* 0x00 */
    u8 pad_04[6];                  /* 0x04..0x09: unreferenced padding */
    s8 dirty;                           /* 0x0A */
    s8 light_idx;                       /* 0x0B */
    u8 pad_0C[4];                  /* 0x0C..0x0F: unreferenced padding */
    s32 *light_tables[24];              /* 0x10..0x6F */
    JfgGirlCtrlAnimTarget *cam_target;  /* 0x70 */
} JfgGirlCtrlAnimInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlCtrlAnimInst, dirty) == 0x0A, "JfgGirlCtrlAnimInst.dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlAnimInst, light_idx) == 0x0B, "JfgGirlCtrlAnimInst.light_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlAnimInst, light_tables) == 0x10, "JfgGirlCtrlAnimInst.light_tables offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlAnimInst, cam_target) == 0x70, "JfgGirlCtrlAnimInst.cam_target offset mismatch");
#endif

/* Vela actor object layout passed to girlControl and girlcontrol_step_*. */
typedef struct JfgGirlCtrlObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 pad_18[4];                  /* 0x18..0x1B: unreferenced padding */
    Vec3f vel;                          /* 0x1C */
    f32 anim_frame;                     /* 0x28 */
    u8 pad_2C[0x0E];               /* 0x2C..0x39: unreferenced padding */
    s8 subobj_idx;                      /* 0x3A */
    s8 cur_anim_id;                     /* 0x3B */
    u8 pad_3C[0x10];               /* 0x3C..0x4B: unreferenced padding */
    JfgGirlCtrlHitbox *hitbox;          /* 0x4C */
    JfgGirlCtrlShadow *shadow;          /* 0x50 */
    OpaquePtr light;                    /* 0x54 */
    JfgGirlCtrlGroundFx *ground_fx;     /* 0x58 */
    u8 pad_5C[0x0C];               /* 0x5C..0x67: unreferenced padding */
    OpaquePtr state;                    /* 0x68 */
    JfgGirlCtrlAnimInst **subobj_list;  /* 0x6C */
    u8 pad_70[0x14];               /* 0x70..0x83: unreferenced padding */
    s32 runtime_flags;                  /* 0x84 */
} JfgGirlCtrlObj;

STATIC_ASSERT(offsetof(JfgGirlCtrlObj, pos) == 0x0C, "JfgGirlCtrlObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, vel) == 0x1C, "JfgGirlCtrlObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, anim_frame) == 0x28, "JfgGirlCtrlObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, subobj_idx) == 0x3A, "JfgGirlCtrlObj.subobj_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, cur_anim_id) == 0x3B, "JfgGirlCtrlObj.cur_anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, hitbox) == 0x4C, "JfgGirlCtrlObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, shadow) == 0x50, "JfgGirlCtrlObj.shadow offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, light) == 0x54, "JfgGirlCtrlObj.light offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, ground_fx) == 0x58, "JfgGirlCtrlObj.ground_fx offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, state) == 0x68, "JfgGirlCtrlObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, subobj_list) == 0x6C, "JfgGirlCtrlObj.subobj_list offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlObj, runtime_flags) == 0x84, "JfgGirlCtrlObj.runtime_flags offset mismatch");
#endif

/* Collision shape descriptor referenced at ctrl->shape (+0x360). */
typedef struct JfgGirlCtrlCollisionShape {
    u8 pad_00[5];          /* 0x00..0x04: unreferenced padding */
    u8 ground_mask;             /* 0x05 */
    u8 air_mask_06;             /* 0x06 */
    u8 air_mask_07;             /* 0x07 */
} JfgGirlCtrlCollisionShape;

STATIC_ASSERT(offsetof(JfgGirlCtrlCollisionShape, ground_mask) == 0x05, "JfgGirlCtrlCollisionShape.ground_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlCollisionShape, air_mask_06) == 0x06, "JfgGirlCtrlCollisionShape.air_mask_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlCollisionShape, air_mask_07) == 0x07, "JfgGirlCtrlCollisionShape.air_mask_07 offset mismatch");

/* Vela player controller state (obj->state). */
typedef struct Wave8ModsObjectsJfgGirlCtrlState {
    s8 player_id;                       /* 0x00 */
    s8 char_slot;                       /* 0x01 */
    u8 in_water_02;                     /* 0x02 */
    u8 water_mode_03;                   /* 0x03 */
    f32 move_speed_04;                  /* 0x04 */
    f32 vel_z_08;                       /* 0x08 */
    u8 pad_0C[4];                  /* 0x0C..0x0F: unreferenced padding */
    f32 strafe_speed;                   /* 0x10 */
    u8 pad_14[0x34];               /* 0x14..0x47: unreferenced padding */
    f32 anim_blend_48;                  /* 0x48 */
    u8 pad_4C[4];                  /* 0x4C..0x4F: unreferenced padding */
    f32 forward_z_50;                   /* 0x50 */
    f32 forward_x_54;                   /* 0x54 */
    f32 forward_y_58;                   /* 0x58 */
    f32 poly_height_5C;                 /* 0x5C */
    f32 water_depth_60;                 /* 0x60 */
    u8 pad_64[0x10];               /* 0x64..0x73: unreferenced padding */
    f32 water_vel_74;                   /* 0x74 */
    f32 gun_mtx_78[16];                 /* 0x78..0xB7 */
    u8 pad_B8[0x10];               /* 0xB8..0xC7: unreferenced padding */
    s32 water_snd_C8;                   /* 0xC8 */
    s32 jet_snd_CC;                     /* 0xCC */
    u8 pad_D0[4];                  /* 0xD0..0xD3: unreferenced padding */
    s32 hurt_snd_D4;                    /* 0xD4 */
    u8 pad_D8[0x2C];               /* 0xD8..0x103: unreferenced padding */
    s16 aim_exit_yaw_104;               /* 0x104 */
    u8 pad_106[7];                 /* 0x106..0x10C: unreferenced padding */
    u8 sidekick_mode_10D;               /* 0x10D */
    u8 pad_10E[0x0E];              /* 0x10E..0x11B: unreferenced padding */
    s16 aim_yaw_11C;                    /* 0x11C */
    s16 angle_11E;                      /* 0x11E */
    s16 attitude_pitch_120;             /* 0x120 */
    u8 pad_122[6];                 /* 0x122..0x127: unreferenced padding */
    s16 swim_yaw_128;                   /* 0x128 */
    s16 tilt_12A;                       /* 0x12A */
    s16 tilt_12C;                       /* 0x12C */
    s8 breath_timer_12E;                        /* 0x12E */
    u8 pad_12F[9];                 /* 0x12F..0x137: unreferenced padding */
    f32 blend_138;                      /* 0x138 */
    s16 yaw_13C;                        /* 0x13C */
    u8 apply_platform_yaw_13E;          /* 0x13E */
    u8 pad_13F[0x0B];              /* 0x13F..0x149: unreferenced padding */
    s8 jet_active_14A;                  /* 0x14A */
    s8 hit_stun_timer_14B;              /* 0x14B */
    u8 pad_14C[0x20];              /* 0x14C..0x16B: unreferenced padding */
    s32 hang_platform_16C;              /* 0x16C */
    u8 pad_170[0x15];              /* 0x170..0x184: unreferenced padding */
    s8 fall_timer_185;                  /* 0x185 */
    s8 squash_ignore_timer_186;         /* 0x186 */
    u8 squash_trigger_187;              /* 0x187 */
    u8 squash_active_188;               /* 0x188 */
    s8 char_id_189;                     /* 0x189 */
    u8 pad_18A[0x0A];              /* 0x18A..0x193: unreferenced padding */
    s8 dead_flag_194;                   /* 0x194 */
    u8 pad_195[3];                 /* 0x195..0x197: unreferenced padding */
    u8 fade_block_198;                        /* 0x198 */
    u8 pad_199[5];                 /* 0x199..0x19D: unreferenced padding */
    s8 swim_active_flag;                        /* 0x19E */
    u8 transformer_active;                        /* 0x19F */
    u8 pad_1A0[0x26];              /* 0x1A0..0x1C5: unreferenced padding */
    s16 world_yaw_1C6;                  /* 0x1C6 */
    s16 world_pitch_1C8;                /* 0x1C8 */
    s16 world_yaw_1CA;                  /* 0x1CA */
    s16 world_pitch_1CC;                /* 0x1CC */
    s16 aim_reticle_x_1CE;              /* 0x1CE */
    s16 aim_reticle_1D0;                /* 0x1D0 */
    u8 pad_1D2[0x0A];              /* 0x1D2..0x1DB: unreferenced padding */
    s16 aim_yaw_1DC;                    /* 0x1DC */
    s16 aim_pitch_1DE;                  /* 0x1DE */
    s16 aim_reticle_y_1E0;              /* 0x1E0 */
    s16 aim_pitch_1E2;                  /* 0x1E2 */
    u8 pad_1E4[8];                 /* 0x1E4..0x1EB: unreferenced padding */
    f32 zoom_factor;                    /* 0x1EC */
    u8 pad_1F0[4];                 /* 0x1F0..0x1F3: unreferenced padding */
    s8 flags_1F4;                       /* 0x1F4 */
    u8 pad_1F5;                    /* 0x1F5: unreferenced padding */
    s8 osc_timer_1F6;                   /* 0x1F6 */
    s8 osc_amp_1F7;                     /* 0x1F7 */
    s8 flags_1F8;                       /* 0x1F8 */
    u8 fade_block_1F9;                        /* 0x1F9 */
    u8 fade_block_1FA;                        /* 0x1FA */
    u8 pad_1FB[0x45];              /* 0x1FB..0x23F: unreferenced padding */
    s16 tilt_list_240[0x90];            /* 0x240..0x35F */
    JfgGirlCtrlCollisionShape *shape;   /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_364[0x1AC];             /* 0x364..0x50F: unreferenced padding */
#else
    u8 reserved_364[0x1A8];             /* 64-bit pointer alignment adjustment */
#endif
    s32 platform_obj_510;               /* 0x510 */
    u8 pad_514[0x0C];              /* 0x514..0x51F: unreferenced padding */
    s32 hit_flags_520;                  /* 0x520 */
    u8 pad_524[0x0E];              /* 0x524..0x531: unreferenced padding */
    u8 ground_bit_532;                  /* 0x532 */
    u8 wade_disable_533;                /* 0x533 */
    u8 pad_534[2];                 /* 0x534..0x535: unreferenced padding */
    s16 rumble_accum_536;               /* 0x536 */
    s8 weapon_anim_flag_538;            /* 0x538 */
    u8 pad_539[3];                 /* 0x539..0x53B: unreferenced padding */
    s8 swim_flag_53C;                   /* 0x53C */
    s8 weapon_ready_53D;                /* 0x53D */
    u8 pad_53E[2];                 /* 0x53E..0x53F: unreferenced padding */
    u8 flags_540;                       /* 0x540 */
    u8 aim_flash_541;                   /* 0x541 */
    u8 fire_heat_542;                   /* 0x542 */
    u8 flags_543;                       /* 0x543 */
    Vec3f barrel_pos;                   /* 0x544..0x54F */
    u8 pad_550[0x18];              /* 0x550..0x567: unreferenced padding */
    u8 move_state;                      /* 0x568 */
    u8 sprint_flag_569;                 /* 0x569 */
    u8 prev_move_state_56A;             /* 0x56A */
    s8 input_lock_timer_56B;            /* 0x56B */
    u8 strafe_active_56C;               /* 0x56C */
    u8 pad_56D[9];                 /* 0x56D..0x575: unreferenced padding */
    s8 flags_576;                       /* 0x576 */
    s8 aim_lock_timer_577;              /* 0x577 */
    u8 pad_578[2];                 /* 0x578..0x579: unreferenced padding */
    s8 standing_state_57A;              /* 0x57A */
    u8 pad_57B;                    /* 0x57B: unreferenced padding */
    f32 ground_y_57C;                   /* 0x57C */
    s32 tilt_angle_580;                 /* 0x580 */
    s8 strafe_dir_584;                  /* 0x584 */
    s8 last_weapon_585;                 /* 0x585 */
    u8 pad_586[8];                 /* 0x586..0x58D: unreferenced padding */
    s8 hover_state;                        /* 0x58E */
    u8 pad_58F[5];                 /* 0x58F..0x593: unreferenced padding */
    f32 vel_594;                        /* 0x594 */
    u8 pad_598[0x24];              /* 0x598..0x5BB: unreferenced padding */
    OpaquePtr shield_obj_5BC;           /* 0x5BC */
    s32 lock_5C0;                       /* 0x5C0 */
    u8 pad_5C4[4];                 /* 0x5C4..0x5C7: unreferenced padding */
    s16 invuln_timer_5C8;               /* 0x5C8 */
    u8 pad_5CA[0x24];              /* 0x5CA..0x5ED: unreferenced padding */
    u8 under_poly_5EE;                  /* 0x5EE */
} Wave8ModsObjectsJfgGirlCtrlState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, move_speed_04) == 0x04, "JfgGirlCtrlState.move_speed_04 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, strafe_speed) == 0x10, "JfgGirlCtrlState.strafe_speed mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, anim_blend_48) == 0x48, "JfgGirlCtrlState.anim_blend_48 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, forward_z_50) == 0x50, "JfgGirlCtrlState.forward_z_50 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, poly_height_5C) == 0x5C, "JfgGirlCtrlState.poly_height_5C mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, water_depth_60) == 0x60, "JfgGirlCtrlState.water_depth_60 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, water_vel_74) == 0x74, "JfgGirlCtrlState.water_vel_74 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, gun_mtx_78) == 0x78, "JfgGirlCtrlState.gun_mtx_78 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, water_snd_C8) == 0xC8, "JfgGirlCtrlState.water_snd_C8 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, jet_snd_CC) == 0xCC, "JfgGirlCtrlState.jet_snd_CC mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, hurt_snd_D4) == 0xD4, "JfgGirlCtrlState.hurt_snd_D4 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_exit_yaw_104) == 0x104, "JfgGirlCtrlState.aim_exit_yaw_104 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, sidekick_mode_10D) == 0x10D, "JfgGirlCtrlState.sidekick_mode_10D mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_yaw_11C) == 0x11C, "JfgGirlCtrlState.aim_yaw_11C mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, breath_timer_12E) == 0x12E, "JfgGirlCtrlState.breath_timer_12E mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, blend_138) == 0x138, "JfgGirlCtrlState.blend_138 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, apply_platform_yaw_13E) == 0x13E, "JfgGirlCtrlState.apply_platform_yaw_13E mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, jet_active_14A) == 0x14A, "JfgGirlCtrlState.jet_active_14A mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, hit_stun_timer_14B) == 0x14B, "JfgGirlCtrlState.hit_stun_timer_14B mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, hang_platform_16C) == 0x16C, "JfgGirlCtrlState.hang_platform_16C mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, fall_timer_185) == 0x185, "JfgGirlCtrlState.fall_timer_185 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, char_id_189) == 0x189, "JfgGirlCtrlState.char_id_189 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, swim_active_flag) == 0x19E, "JfgGirlCtrlState.swim_active_flag mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, world_yaw_1C6) == 0x1C6, "JfgGirlCtrlState.world_yaw_1C6 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_reticle_x_1CE) == 0x1CE, "JfgGirlCtrlState.aim_reticle_x_1CE mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_yaw_1DC) == 0x1DC, "JfgGirlCtrlState.aim_yaw_1DC mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_reticle_y_1E0) == 0x1E0, "JfgGirlCtrlState.aim_reticle_y_1E0 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_pitch_1E2) == 0x1E2, "JfgGirlCtrlState.aim_pitch_1E2 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, zoom_factor) == 0x1EC, "JfgGirlCtrlState.zoom_factor mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, osc_timer_1F6) == 0x1F6, "JfgGirlCtrlState.osc_timer_1F6 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, tilt_list_240) == 0x240, "JfgGirlCtrlState.tilt_list_240 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, shape) == 0x360, "JfgGirlCtrlState.shape mismatch");
#endif
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, platform_obj_510) == 0x510, "JfgGirlCtrlState.platform_obj_510 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, hit_flags_520) == 0x520, "JfgGirlCtrlState.hit_flags_520 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, ground_bit_532) == 0x532, "JfgGirlCtrlState.ground_bit_532 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, rumble_accum_536) == 0x536, "JfgGirlCtrlState.rumble_accum_536 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, weapon_anim_flag_538) == 0x538, "JfgGirlCtrlState.weapon_anim_flag_538 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, weapon_ready_53D) == 0x53D, "JfgGirlCtrlState.weapon_ready_53D mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, flags_540) == 0x540, "JfgGirlCtrlState.flags_540 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, flags_543) == 0x543, "JfgGirlCtrlState.flags_543 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, barrel_pos) == 0x544, "JfgGirlCtrlState.barrel_pos mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, move_state) == 0x568, "JfgGirlCtrlState.move_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, strafe_active_56C) == 0x56C, "JfgGirlCtrlState.strafe_active_56C mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, flags_576) == 0x576, "JfgGirlCtrlState.flags_576 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, aim_lock_timer_577) == 0x577, "JfgGirlCtrlState.aim_lock_timer_577 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, ground_y_57C) == 0x57C, "JfgGirlCtrlState.ground_y_57C mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, tilt_angle_580) == 0x580, "JfgGirlCtrlState.tilt_angle_580 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, strafe_dir_584) == 0x584, "JfgGirlCtrlState.strafe_dir_584 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, last_weapon_585) == 0x585, "JfgGirlCtrlState.last_weapon_585 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, vel_594) == 0x594, "JfgGirlCtrlState.vel_594 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, shield_obj_5BC) == 0x5BC, "JfgGirlCtrlState.shield_obj_5BC mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, invuln_timer_5C8) == 0x5C8, "JfgGirlCtrlState.invuln_timer_5C8 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlCtrlState, under_poly_5EE) == 0x5EE, "JfgGirlCtrlState.under_poly_5EE mismatch");
#endif

/* Character inventory/weapon state returned by mainGetGameCharacter(). */
typedef struct JfgGirlCtrlCharState {
    u8 pad_00[0x0A];       /* 0x00..0x09: unreferenced padding */
    u16 weapon_mask;            /* 0x0A */
    u8 pad_0C[0x63];       /* 0x0C..0x6E: unreferenced padding */
    u8 weapon_count;            /* 0x6F */
    u8 current_weapon;          /* 0x70 */
} JfgGirlCtrlCharState;

STATIC_ASSERT(offsetof(JfgGirlCtrlCharState, weapon_mask) == 0x0A, "JfgGirlCtrlCharState.weapon_mask mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlCharState, weapon_count) == 0x6F, "JfgGirlCtrlCharState.weapon_count mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlCharState, current_weapon) == 0x70, "JfgGirlCtrlCharState.current_weapon mismatch");

/* Global game state slice returned by mainGetGame(). */
typedef struct JfgGirlCtrlGameState {
    u8 pad_00[0x534];      /* 0x00..0x533: unreferenced padding */
    u8 quick_weapon_slots[JFG_GIRL_CTRL_QUICK_WEAPON_COUNT]; /* 0x534 */
} JfgGirlCtrlGameState;

STATIC_ASSERT(offsetof(JfgGirlCtrlGameState, quick_weapon_slots) == 0x534, "JfgGirlCtrlGameState.quick_weapon_slots mismatch");

/* Active level header slice returned by levelGetLevel(). */
typedef struct JfgGirlCtrlLevelSlice {
    u8 pad_00[0xE0];       /* 0x00..0xDF: unreferenced padding */
    u8 flags_E0;                /* 0xE0 */
    u8 pad_E1;             /* 0xE1: unreferenced padding */
    u8 surface_type;            /* 0xE2 */
} JfgGirlCtrlLevelSlice;

STATIC_ASSERT(offsetof(JfgGirlCtrlLevelSlice, flags_E0) == 0xE0, "JfgGirlCtrlLevelSlice.flags_E0 mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlLevelSlice, surface_type) == 0xE2, "JfgGirlCtrlLevelSlice.surface_type mismatch");

/* 48-byte weapon table entry at weaponTable (0x800A1490). */
typedef struct JfgGirlCtrlWeaponDef {
    u8 pad_00[0x0C];       /* 0x00..0x0B: unreferenced padding */
    f32 aim_max_range;          /* 0x0C */
    f32 range;                  /* 0x10 */
    f32 aim_cone_yaw;           /* 0x14 */
    f32 aim_cone_pitch;         /* 0x18 */
    f32 aim_lock_yaw;           /* 0x1C */
    f32 aim_lock_pitch;         /* 0x20 */
    u8 pad_24[0x0C];       /* 0x24..0x2F: unreferenced padding */
} JfgGirlCtrlWeaponDef;

STATIC_ASSERT(sizeof(JfgGirlCtrlWeaponDef) == 0x30, "JfgGirlCtrlWeaponDef must be 48 bytes");
STATIC_ASSERT(offsetof(JfgGirlCtrlWeaponDef, aim_max_range) == 0x0C, "JfgGirlCtrlWeaponDef.aim_max_range mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlWeaponDef, aim_cone_yaw) == 0x14, "JfgGirlCtrlWeaponDef.aim_cone_yaw mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlWeaponDef, aim_cone_pitch) == 0x18, "JfgGirlCtrlWeaponDef.aim_cone_pitch mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlWeaponDef, aim_lock_yaw) == 0x1C, "JfgGirlCtrlWeaponDef.aim_lock_yaw mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlWeaponDef, aim_lock_pitch) == 0x20, "JfgGirlCtrlWeaponDef.aim_lock_pitch mismatch");

/* Control-mode key binding table referenced by controlModeKeys (0x800A18B0). */
typedef struct JfgGirlCtrlModeKeyTable {
    u32 reserved_00;            /* 0x00 */
    u32 next_weapon_key;        /* 0x04 */
    u32 prev_weapon_key;        /* 0x08 */
    u32 jump_key;               /* 0x0C */
    u32 reserved_10;            /* 0x10 */
    u32 strafe_left_key;        /* 0x14 */
    u32 strafe_right_key;       /* 0x18 */
    u32 zoom_in_key;            /* 0x1C */
    u32 zoom_out_key;           /* 0x20 */
} JfgGirlCtrlModeKeyTable;

STATIC_ASSERT(offsetof(JfgGirlCtrlModeKeyTable, next_weapon_key) == 0x04, "next_weapon_key mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlModeKeyTable, prev_weapon_key) == 0x08, "prev_weapon_key mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlModeKeyTable, strafe_left_key) == 0x14, "strafe_left_key mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlModeKeyTable, strafe_right_key) == 0x18, "strafe_right_key mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlModeKeyTable, zoom_in_key) == 0x1C, "zoom_in_key mismatch");
STATIC_ASSERT(offsetof(JfgGirlCtrlModeKeyTable, zoom_out_key) == 0x20, "zoom_out_key mismatch");

/* Active camera slice referenced by controlcam. */
typedef struct JfgGirlCtrlCamObj {
    s16 yaw;                    /* 0x00 */
} JfgGirlCtrlCamObj;

/* Zero-cast ABI adapters and overlay global accessors. */
static inline const JfgGirlCtrlModeKeyTable *jfgGirlCtrlGetModeKeys(void) {
    return (const JfgGirlCtrlModeKeyTable *)(uintptr_t)controlModeKeys;
}

static inline const JfgGirlCtrlWeaponDef *jfgGirlCtrlGetWeaponTable(void) {
    const void *raw = &weaponTable;
    return raw;
}

static inline const s32 *jfgGirlCtrlQuickWeaponKeys(void) {
    return &quickWeaponKey;
}

static inline const JfgGirlCtrlCamObj *jfgGirlCtrlGetCam(void) {
    return (const JfgGirlCtrlCamObj *)(uintptr_t)controlcam;
}

static inline const JfgGirlCtrlLevelSlice *jfgGirlCtrlGetLevel(void) {
    const void *raw = levelGetLevel();
    return raw;
}

static inline const u32 *jfgGirlCtrlSurfaceFlagsTable(void) {
    /*
     * gMod015_girlcontrol_data_3 (0x81048170) is 0x1C bytes of ledge params;
     * the u32 surface runtime-flags table sits immediately after at +0x1C (0x8104818C).
     */
    const void *raw = &gMod015_girlcontrol_data_3 + 7;
    return raw;
}

static inline const s32 *jfgGirlCtrlDeformedPartIds(void) {
    return &gMod015_girlcontrol_data_4;
}

static inline const f32 *jfgGirlCtrlDeformedPartScales(void) {
    const void *raw = &gMod015_girlcontrol_data_5;
    return raw;
}

static inline s16 *jfgGirlCtrlTiltCursorGet(void) {
    return gMod015_girlcontrol_bss_3;
}

static inline void jfgGirlCtrlTiltCursorSet(s16 *cursor) {
    gMod015_girlcontrol_bss_3 = cursor;
}

static inline s32 jfgGirlCtrlFloatToWord(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgGirlCtrlPtrToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline BytePtr jfgGirlCtrlAnimInstAsBytes(JfgGirlCtrlAnimInst *inst) {
    void *raw = inst;
    return raw;
}

static inline void jfgGirlCtrlStep18(OpaquePtr obj, OpaquePtr ctrl, f32 dt) {
    /* TODO: game_api.h types girlcontrol_step_18 arg0 as f32 instead of OpaquePtr. */
    u32 addr = (u32)(uintptr_t)obj;
    f32 obj_bits = 0.0f;
    memcpy(&obj_bits, &addr, sizeof(obj_bits));
    girlcontrol_step_18(obj_bits, ctrl, dt);
}

static inline void jfgGirlCtrlStep26(OpaquePtr obj, OpaquePtr ctrl, f32 stick_mag, s16 stick_yaw, f32 dt) {
    /* TODO: game_api.h types arg2/arg3 as s32; binary passes f32 stick_mag and (f32)stick_yaw. */
    girlcontrol_step_26(
        obj,
        ctrl,
        jfgGirlCtrlFloatToWord(stick_mag),
        jfgGirlCtrlFloatToWord((f32)stick_yaw),
        dt
    );
}

static inline void jfgGirlCtrlStep27(OpaquePtr obj, OpaquePtr ctrl, f32 stick_mag, s16 stick_yaw, f32 dt) {
    /* TODO: game_api.h types arg2 as s32; binary passes f32 stick_mag and s16 stick_yaw. */
    girlcontrol_step_27(obj, ctrl, jfgGirlCtrlFloatToWord(stick_mag), (s32)stick_yaw, dt);
}

static inline s32 jfgGirlCtrlSelectWeapon(JfgGirlCtrlObj *obj, Wave8ModsObjectsJfgGirlCtrlState *ctrl, s32 weapon_id) {
    return controlSelectWeapon((s32)(intptr_t)obj, ctrl, weapon_id);
}

static inline void jfgGirlCtrlSelectNextWeapon(JfgGirlCtrlObj *obj, Wave8ModsObjectsJfgGirlCtrlState *ctrl) {
    controlSelectNextWeapon((s32)(intptr_t)obj, ctrl);
}

static inline void jfgGirlCtrlSelectPreviousWeapon(JfgGirlCtrlObj *obj, Wave8ModsObjectsJfgGirlCtrlState *ctrl) {
    controlSelectPreviousWeapon((s32)(intptr_t)obj, ctrl);
}

static inline s32 jfgGirlCtrlGetManualAim(
    JfgGirlCtrlObj *obj,
    Wave8ModsObjectsJfgGirlCtrlState *ctrl,
    s16 max_yaw,
    s16 max_pitch,
    s32 min_yaw,
    s32 max_yaw_lim,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 dt
) {
    return controlGetManualAim(
        (s32)(intptr_t)obj,
        ctrl,
        max_yaw,
        max_pitch,
        min_yaw,
        max_yaw_lim,
        out_yaw,
        out_pitch,
        dt
    );
}

static inline void jfgGirlCtrlStopSnd(s32 snd_handle) {
    /* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
    (void)snd_handle;
    amSndStop();
}

static inline s16 jfgGirlCtrlScaleToFixed15(f32 scale) {
    f32 scaled = scale * 32768.0f;
    u32 raw = 0U;
    if (scaled >= 2147483648.0f) {
        f32 rem = scaled - 2147483648.0f;
        if (rem >= 2147483648.0f) {
            return -1;
        }
        raw = ((u32)(s32)rem) | 0x80000000U;
    } else {
        s32 signed_val = (s32)scaled;
        if (signed_val < 0) {
            return -1;
        }
        raw = (u32)signed_val;
    }
    return (s16)raw;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B21_H */
