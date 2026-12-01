#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B23_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B23_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_4_ext.c (batch wave8_mods_objects_b23).
 */

/* Player movement state IDs used in boyControl. */
typedef enum JfgBoyMoveState {
    JFG_BOY_STATE_IDLE     = 0,
    JFG_BOY_STATE_WALK     = 1,
    JFG_BOY_STATE_RUN      = 2,
    JFG_BOY_STATE_FALL     = 3,
    JFG_BOY_STATE_SWIM     = 4,
    JFG_BOY_STATE_AIM_LOCK = 5,
    JFG_BOY_STATE_CLIMB    = 6,
    JFG_BOY_STATE_HANG     = 7,
    JFG_BOY_STATE_SLIDE    = 8,
    JFG_BOY_STATE_DEAD     = 0x0A,
    JFG_BOY_STATE_JETPACK  = 0x0B,
    JFG_BOY_STATE_LEDGE    = 0x0C
} JfgBoyMoveState;

/* Player throw weapon transition outcomes. */
typedef enum JfgBoyThrowResult {
    JFG_BOY_THROW_NONE = 0,
    JFG_BOY_THROW_LOW  = 1,
    JFG_BOY_THROW_HIGH = 2
} JfgBoyThrowResult;

/* Movement, physics, animation, and item constants. */
#define JFG_BOY_VEL_CLAMP_LIMIT         50.0f
#define JFG_BOY_JOY_MAG_MAX             65.0f
#define JFG_BOY_DEFAULT_JOY_SCALE       0.0625f
#define JFG_BOY_SWIM_ENTER_DEPTH        48.5f
#define JFG_BOY_WADE_MAX_DEPTH          50.0f
#define JFG_BOY_SLIDE_VEL_THRESHOLD     1.0f
#define JFG_BOY_SHADOW_HEIGHT_OFFSET    4.0f
#define JFG_BOY_SHADOW_HEIGHT_MAX       64.0f
#define JFG_BOY_SHADOW_ALPHA_SCALE      4.0f
#define JFG_BOY_DEFORM_SCALE_FIXED      32768.0f

#define JFG_BOY_FALL_AIR_TICKS          0x10
#define JFG_BOY_WADE_TIMER_MAX          0x80U
#define JFG_BOY_WADE_TIMER_LIMIT        0x81U
#define JFG_BOY_HP_ALIVE_MIN            0x100
#define JFG_BOY_HP_INVULN_VALUE         0x2200
#define JFG_BOY_THROW_COOLDOWN_TICKS    0x28
#define JFG_BOY_ALL_WEAPONS_COUNT       0x0FU
#define JFG_BOY_ALL_WEAPONS_MASK        0x7FFFU
#define JFG_BOY_JETPACK_WEAPON_BIT      0x20U
#define JFG_BOY_JETPACK_ITEM_ID         0x0A
#define JFG_BOY_QUICK_WEAPON_SLOTS      4
#define JFG_BOY_DEFORM_JOINT_COUNT      6
#define JFG_BOY_BONE_STRIDE             6

#define JFG_BOY_POLY_HEIGHT_MASK        0x8000A000U
#define JFG_BOY_POLY_OBJ_BIT            0x80000000U
#define JFG_BOY_POLY_WATER_BIT          0x2000
#define JFG_BOY_POLY_WADE_BIT           0x8000
#define JFG_BOY_ARITH_SUM_MAGIC         0xDB4FU

#define JFG_BOY_FLAG540_BARREL_MASK     0x04U
#define JFG_BOY_FLAG540_CLEAR_SPIN      0xCFU
#define JFG_BOY_FLAG540_CLEAR_CHARGE    0x7FU
#define JFG_BOY_FLAG543_JET_HIDE        0x40U

#define JFG_BOY_BONE_CMD_MASK           0x4000
#define JFG_BOY_BONE_CMD_END            0x1000
#define JFG_BOY_BONE_HIDE_X             0x4024
#define JFG_BOY_BONE_HIDE_Y             0x4026
#define JFG_BOY_BONE_HIDE_Z             0x4028
#define JFG_BOY_BONE_HIDE_SCALE         0x20

#define JFG_BOY_ANIM_THROW_LOW          0x15
#define JFG_BOY_ANIM_DEAD               0x17
#define JFG_BOY_ANIM_FALL               0x18
#define JFG_BOY_ANIM_SWIM_FAST          0x25
#define JFG_BOY_ANIM_SWIM_IDLE          0x26
#define JFG_BOY_ANIM_LOCKED             0x27
#define JFG_BOY_ANIM_THROW_HIGH         0x2E

#define JFG_BOY_SFX_DEATH_TUNE          0x38U
#define JFG_BOY_SFX_SLIDE               0x1C
#define JFG_BOY_SFX_JETPACK             0x9C
#define JFG_BOY_JET_FLAME_BURN_FLAGS    0x100
#define JFG_BOY_JET_FLAME_IGNITE_FLAGS  0x80
#define JFG_BOY_RIPPLE_MOVING_BIT       0x02U
#define JFG_BOY_RUNTIME_CLEAR_SLIDE     6

#define JFG_BOY_SHIELD_SCALE_RUN        1.5f
#define JFG_BOY_SHIELD_RATE_RUN         0.5f
#define JFG_BOY_SHIELD_SCALE_DEFAULT    1.0f
#define JFG_BOY_SHIELD_RATE_WALK        0.75f
#define JFG_BOY_SHIELD_TIMER_RUN        0x28
#define JFG_BOY_SHIELD_TIMER_DEFAULT    0x78

/* Collision rig surface contact masks referenced at ctrl->rig (+0x360). */
typedef struct JfgBoyCollisionRig {
    u8 reserved_00[5];  /* 0x00..0x04 */
    u8 floor_mask;      /* 0x05 */
    u8 wall_mask;       /* 0x06 */
    u8 ceiling_mask;    /* 0x07 */
} JfgBoyCollisionRig;

STATIC_ASSERT(offsetof(JfgBoyCollisionRig, floor_mask) == 0x05, "JfgBoyCollisionRig.floor_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCollisionRig, wall_mask) == 0x06, "JfgBoyCollisionRig.wall_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCollisionRig, ceiling_mask) == 0x07, "JfgBoyCollisionRig.ceiling_mask offset mismatch");

/* Character weapon state returned by mainGetGameCharacter(). */
typedef struct JfgBoyCharState {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 weapon_mask;        /* 0x0A */
    u8 reserved_0C[0x63];   /* 0x0C..0x6E */
    u8 weapon_count;        /* 0x6F */
    u8 current_weapon;      /* 0x70 */
} JfgBoyCharState;

STATIC_ASSERT(offsetof(JfgBoyCharState, weapon_mask) == 0x0A, "JfgBoyCharState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCharState, weapon_count) == 0x6F, "JfgBoyCharState.weapon_count offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCharState, current_weapon) == 0x70, "JfgBoyCharState.current_weapon offset mismatch");

/* 48-byte weapon table entry in weaponTable. */
typedef struct JfgBoyWeaponDef {
    u8 reserved_00[0x0C];   /* 0x00..0x0B */
    f32 aim_max_range;      /* 0x0C */
    f32 shot_range;         /* 0x10 */
    f32 aim_cone_yaw;       /* 0x14 */
    f32 aim_cone_pitch;     /* 0x18 */
    f32 aim_lock_yaw;       /* 0x1C */
    f32 aim_lock_pitch;     /* 0x20 */
    u8 reserved_24[0x0C];   /* 0x24..0x2F */
} JfgBoyWeaponDef;

STATIC_ASSERT(sizeof(JfgBoyWeaponDef) == 0x30, "JfgBoyWeaponDef must be 48 bytes");
STATIC_ASSERT(offsetof(JfgBoyWeaponDef, aim_max_range) == 0x0C, "JfgBoyWeaponDef.aim_max_range offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyWeaponDef, aim_cone_yaw) == 0x14, "JfgBoyWeaponDef.aim_cone_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyWeaponDef, aim_cone_pitch) == 0x18, "JfgBoyWeaponDef.aim_cone_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyWeaponDef, aim_lock_yaw) == 0x1C, "JfgBoyWeaponDef.aim_lock_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyWeaponDef, aim_lock_pitch) == 0x20, "JfgBoyWeaponDef.aim_lock_pitch offset mismatch");

/* Save state slice returned by mainGetGame(). */
typedef struct JfgBoySaveGame {
    u8 reserved_00[0x534];  /* 0x00..0x533 */
    u8 quick_weapons[4];    /* 0x534..0x537 */
} JfgBoySaveGame;

STATIC_ASSERT(offsetof(JfgBoySaveGame, quick_weapons) == 0x534, "JfgBoySaveGame.quick_weapons offset mismatch");

/* Active level header slice returned by levelGetLevel(). */
typedef struct JfgBoyLevelHeader {
    u8 reserved_00[0xE2];   /* 0x00..0xE1 */
    u8 slide_surface_idx;   /* 0xE2 */
} JfgBoyLevelHeader;

STATIC_ASSERT(offsetof(JfgBoyLevelHeader, slide_surface_idx) == 0xE2, "JfgBoyLevelHeader.slide_surface_idx offset mismatch");

/* Active camera control object pointed to by controlcam. */
typedef struct JfgBoyCamControlObj {
    s16 rot_x;              /* 0x00 */
} JfgBoyCamControlObj;

/* Player hitbox slice referenced at obj->hitbox (+0x4C). */
typedef struct JfgBoyHitbox {
    u8 reserved_00[0x06];   /* 0x00..0x05 */
    s16 hp;                 /* 0x06 */
} JfgBoyHitbox;

STATIC_ASSERT(offsetof(JfgBoyHitbox, hp) == 0x06, "JfgBoyHitbox.hp offset mismatch");

/* Shadow alpha sub-struct referenced at obj->shadow_alpha (+0x50). */
typedef struct JfgBoyShadowAlpha {
    u8 reserved_00[0x0E];   /* 0x00..0x0D */
    s8 alpha;               /* 0x0E */
} JfgBoyShadowAlpha;

STATIC_ASSERT(offsetof(JfgBoyShadowAlpha, alpha) == 0x0E, "JfgBoyShadowAlpha.alpha offset mismatch");

/* Shadow / water ripple state referenced at obj->shadow_state (+0x58). */
typedef struct JfgBoyShadowObj {
    u8 reserved_00[0x75];   /* 0x00..0x74 */
    s8 in_water;            /* 0x75 */
    u8 reserved_76[0x0A];   /* 0x76..0x7F */
    f32 water_y;            /* 0x80 */
    u8 *ripple_flags;       /* 0x84 */
} JfgBoyShadowObj;

STATIC_ASSERT(offsetof(JfgBoyShadowObj, in_water) == 0x75, "JfgBoyShadowObj.in_water offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyShadowObj, water_y) == 0x80, "JfgBoyShadowObj.water_y offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBoyShadowObj, ripple_flags) == 0x84, "JfgBoyShadowObj.ripple_flags offset mismatch");
#endif

/* Model asset header slice pointed to by model_inst->model_data (+0x00). */
typedef struct JfgBoyModelData {
    u8 reserved_00[0x11];   /* 0x00..0x10 */
    u8 tex_anim_flag;       /* 0x11 */
} JfgBoyModelData;

STATIC_ASSERT(offsetof(JfgBoyModelData, tex_anim_flag) == 0x11, "JfgBoyModelData.tex_anim_flag offset mismatch");

/* Model bounds block pointed to by model_inst->bounds (+0x70). */
typedef struct JfgBoyModelBounds {
    u8 reserved_00[0x70];   /* 0x00..0x6F */
    f32 top_y;              /* 0x70 */
} JfgBoyModelBounds;

STATIC_ASSERT(offsetof(JfgBoyModelBounds, top_y) == 0x70, "JfgBoyModelBounds.top_y offset mismatch");

/* Model instance entry referenced by obj->model_insts[lod_idx]. */
typedef struct JfgBoyModelInst {
    JfgBoyModelData *model_data;    /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x06];           /* 0x04..0x09 */
#else
    u8 reserved_04[0x02];
#endif
    s8 dirty;                       /* 0x0A */
    s8 mtx_buf_idx;                 /* 0x0B */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    s32 *mtx_bufs[2];               /* 0x10..0x17 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_18[0x58];           /* 0x18..0x6F */
#else
    u8 reserved_18[0x48];
#endif
    JfgBoyModelBounds *bounds;      /* 0x70 */
} JfgBoyModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBoyModelInst, dirty) == 0x0A, "JfgBoyModelInst.dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyModelInst, mtx_buf_idx) == 0x0B, "JfgBoyModelInst.mtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyModelInst, mtx_bufs) == 0x10, "JfgBoyModelInst.mtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyModelInst, bounds) == 0x70, "JfgBoyModelInst.bounds offset mismatch");
#endif

/* Boy player controller runtime state at obj->ctrl (+0x68). */
typedef struct JfgBoyCtrlState {
    s8 player_id;                   /* 0x00 */
    s8 char_slot;                   /* 0x01 */
    u8 in_water;                    /* 0x02 */
    u8 no_splash;                   /* 0x03 */
    f32 forward_vel;                /* 0x04 */
    f32 side_speed_08;              /* 0x08 */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    f32 side_vel;                   /* 0x10 */
    u8 reserved_14[0x34];           /* 0x14..0x47 */
    f32 anim_blend;                 /* 0x48 */
    u8 reserved_4C[0x04];           /* 0x4C..0x4F */
    f32 dir_z;                      /* 0x50 */
    f32 dir_x;                      /* 0x54 */
    f32 dir_y;                      /* 0x58 */
    f32 water_level;                /* 0x5C */
    f32 water_depth;                /* 0x60 */
    u8 reserved_64[0x10];           /* 0x64..0x73 */
    f32 prev_vel_y;                 /* 0x74 */
    Mtx44 gun_mtx;                  /* 0x78..0xB7 */
    u8 reserved_B8[0x10];           /* 0xB8..0xC7 */
    s32 slide_snd_handle;           /* 0xC8 */
    s32 jet_snd_handle;             /* 0xCC */
    u8 reserved_D0[0x3D];           /* 0xD0..0x10C */
    u8 cam_flags_10D;               /* 0x10D */
    u8 reserved_10E[0x0E];          /* 0x10E..0x11B */
    s16 facing_yaw;                 /* 0x11C */
    s16 turn_vel_11E;               /* 0x11E */
    s16 attitude_pitch;             /* 0x120 */
    u8 reserved_122[0x06];          /* 0x122..0x127 */
    s16 swim_yaw;                   /* 0x128 */
    s16 swim_pitch_12A;             /* 0x12A */
    s16 swim_roll_12C;              /* 0x12C */
    u8 reserved_12E[0x10];          /* 0x12E..0x13D */
    s8 half_turn_active;            /* 0x13E */
    u8 reserved_13F[0x0B];          /* 0x13F..0x149 */
    s8 jet_active_mask;             /* 0x14A */
    u8 reserved_14B[0x21];          /* 0x14B..0x16B */
    OpaquePtr hang_platform;        /* 0x16C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_170[0x15];          /* 0x170..0x184 */
#else
    u8 reserved_170[0x0D];
#endif
    s8 air_timer;                   /* 0x185 */
    s8 squash_ignore_timer;         /* 0x186 */
    u8 reserved_187;                /* 0x187 */
    u8 squash_active;               /* 0x188 */
    s8 crush_state;                 /* 0x189 */
    u8 reserved_18A[0x03];          /* 0x18A..0x18C */
    u8 wade_timer;                  /* 0x18D */
    u8 reserved_18E[0x06];          /* 0x18E..0x193 */
    s8 zero_gravity;                /* 0x194 */
    u8 reserved_195[0x03];          /* 0x195..0x197 */
    u8 lock_flag_198;               /* 0x198 */
    u8 reserved_199[0x05];          /* 0x199..0x19D */
    s8 reset_flag_19E;              /* 0x19E */
    u8 lock_flag_19F;               /* 0x19F */
    u8 reserved_1A0[0x54];          /* 0x1A0..0x1F3 */
    s8 aim_timer_1F4;               /* 0x1F4 */
    s8 reserved_1F5;                /* 0x1F5 */
    s8 recoil_timer_1F6;            /* 0x1F6 */
    u8 reserved_1F7;                /* 0x1F7 */
    s8 aim_timer_1F8;               /* 0x1F8 */
    u8 lock_flag_1F9;               /* 0x1F9 */
    u8 lock_flag_1FA;               /* 0x1FA */
    u8 reserved_1FB[0x45];          /* 0x1FB..0x23F */
    s16 bone_overrides[0x90];       /* 0x240..0x35F */
    JfgBoyCollisionRig *rig;        /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x1AC];         /* 0x364..0x50F */
#else
    u8 reserved_364[0x1A8];
#endif
    OpaquePtr platform_obj;         /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x1E];          /* 0x514..0x531 */
#else
    u8 reserved_514[0x1A];
#endif
    u8 rig_active_mask;             /* 0x532 */
    u8 reserved_533[0x03];          /* 0x533..0x535 */
    s16 rumble_strength;            /* 0x536 */
    s8 weapon_fire_delay;           /* 0x538 */
    u8 reserved_539[0x03];          /* 0x539..0x53B */
    s8 swim_flag_53C;               /* 0x53C */
    s8 burst_delay;                 /* 0x53D */
    u8 reserved_53E[0x02];          /* 0x53E..0x53F */
    u8 flags_540;                   /* 0x540 */
    u8 aim_flash;                   /* 0x541 */
    u8 fire_heat;                   /* 0x542 */
    u8 flags_543;                   /* 0x543 */
    Vec3f barrel_pos;               /* 0x544..0x54F */
    u8 reserved_550[0x18];          /* 0x550..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 reserved_569;                /* 0x569 */
    u8 prev_move_state;             /* 0x56A */
    s8 disable_joy_timer;           /* 0x56B */
    u8 reserved_56C[0x0A];          /* 0x56C..0x575 */
    s8 slide_flag_576;              /* 0x576 */
    s8 throw_anim_timer;            /* 0x577 */
    u8 reserved_578[0x04];          /* 0x578..0x57B */
    f32 fall_start_y;               /* 0x57C */
    u8 reserved_580[0x05];          /* 0x580..0x584 */
    s8 selected_weapon;             /* 0x585 */
    u8 reserved_586[0x08];          /* 0x586..0x58D */
    s8 fall_anim_flag;              /* 0x58E */
    u8 reserved_58F[0x05];          /* 0x58F..0x593 */
    f32 jet_fuel_594;               /* 0x594 */
    u8 reserved_598[0x24];          /* 0x598..0x5BB */
    OpaquePtr shield_obj;           /* 0x5BC */
    s32 cam_override;               /* 0x5C0 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C4[0x2A];          /* 0x5C4..0x5ED */
#else
    u8 reserved_5C4[0x26];
#endif
    u8 water_block_flag;            /* 0x5EE */
} JfgBoyCtrlState;

STATIC_ASSERT(offsetof(JfgBoyCtrlState, forward_vel) == 0x04, "JfgBoyCtrlState.forward_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, side_vel) == 0x10, "JfgBoyCtrlState.side_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, anim_blend) == 0x48, "JfgBoyCtrlState.anim_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, dir_z) == 0x50, "JfgBoyCtrlState.dir_z offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, water_level) == 0x5C, "JfgBoyCtrlState.water_level offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, water_depth) == 0x60, "JfgBoyCtrlState.water_depth offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, prev_vel_y) == 0x74, "JfgBoyCtrlState.prev_vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, gun_mtx) == 0x78, "JfgBoyCtrlState.gun_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, slide_snd_handle) == 0xC8, "JfgBoyCtrlState.slide_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, jet_snd_handle) == 0xCC, "JfgBoyCtrlState.jet_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, cam_flags_10D) == 0x10D, "JfgBoyCtrlState.cam_flags_10D offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, facing_yaw) == 0x11C, "JfgBoyCtrlState.facing_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, attitude_pitch) == 0x120, "JfgBoyCtrlState.attitude_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, swim_yaw) == 0x128, "JfgBoyCtrlState.swim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, half_turn_active) == 0x13E, "JfgBoyCtrlState.half_turn_active offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, jet_active_mask) == 0x14A, "JfgBoyCtrlState.jet_active_mask offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBoyCtrlState, hang_platform) == 0x16C, "JfgBoyCtrlState.hang_platform offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, air_timer) == 0x185, "JfgBoyCtrlState.air_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, crush_state) == 0x189, "JfgBoyCtrlState.crush_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, wade_timer) == 0x18D, "JfgBoyCtrlState.wade_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, zero_gravity) == 0x194, "JfgBoyCtrlState.zero_gravity offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, aim_timer_1F4) == 0x1F4, "JfgBoyCtrlState.aim_timer_1F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, recoil_timer_1F6) == 0x1F6, "JfgBoyCtrlState.recoil_timer_1F6 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, aim_timer_1F8) == 0x1F8, "JfgBoyCtrlState.aim_timer_1F8 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, bone_overrides) == 0x240, "JfgBoyCtrlState.bone_overrides offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, rig) == 0x360, "JfgBoyCtrlState.rig offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, platform_obj) == 0x510, "JfgBoyCtrlState.platform_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, rig_active_mask) == 0x532, "JfgBoyCtrlState.rig_active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, rumble_strength) == 0x536, "JfgBoyCtrlState.rumble_strength offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, weapon_fire_delay) == 0x538, "JfgBoyCtrlState.weapon_fire_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, flags_540) == 0x540, "JfgBoyCtrlState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, flags_543) == 0x543, "JfgBoyCtrlState.flags_543 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, barrel_pos) == 0x544, "JfgBoyCtrlState.barrel_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, move_state) == 0x568, "JfgBoyCtrlState.move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, fall_start_y) == 0x57C, "JfgBoyCtrlState.fall_start_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, selected_weapon) == 0x585, "JfgBoyCtrlState.selected_weapon offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, jet_fuel_594) == 0x594, "JfgBoyCtrlState.jet_fuel_594 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, shield_obj) == 0x5BC, "JfgBoyCtrlState.shield_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, cam_override) == 0x5C0, "JfgBoyCtrlState.cam_override offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyCtrlState, water_block_flag) == 0x5EE, "JfgBoyCtrlState.water_block_flag offset mismatch");
#endif

/* Boy actor object layout passed to boyControl. */
typedef struct JfgBoyActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 reserved_28[0x12];           /* 0x28..0x39 */
    s8 model_lod_idx;               /* 0x3A */
    s8 anim_id;                     /* 0x3B */
    u8 reserved_3C[0x10];           /* 0x3C..0x4B */
    JfgBoyHitbox *hitbox;           /* 0x4C */
    JfgBoyShadowAlpha *shadow_50;   /* 0x50 */
    OpaquePtr light_state;          /* 0x54 */
    JfgBoyShadowObj *shadow_58;     /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x0C];           /* 0x5C..0x67 */
#endif
    JfgBoyCtrlState *ctrl;          /* 0x68 */
    JfgBoyModelInst **model_insts;  /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];           /* 0x70..0x83 */
#endif
    s32 runtime_flags;              /* 0x84 */
    u8 reserved_88[0x17];           /* 0x88..0x9E */
    s8 priority_9F;                 /* 0x9F */
} JfgBoyActorObj;

STATIC_ASSERT(offsetof(JfgBoyActorObj, pos) == 0x0C, "JfgBoyActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, vel) == 0x1C, "JfgBoyActorObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, model_lod_idx) == 0x3A, "JfgBoyActorObj.model_lod_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, anim_id) == 0x3B, "JfgBoyActorObj.anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBoyActorObj, hitbox) == 0x4C, "JfgBoyActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, shadow_50) == 0x50, "JfgBoyActorObj.shadow_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, light_state) == 0x54, "JfgBoyActorObj.light_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, shadow_58) == 0x58, "JfgBoyActorObj.shadow_58 offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, ctrl) == 0x68, "JfgBoyActorObj.ctrl offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, model_insts) == 0x6C, "JfgBoyActorObj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, runtime_flags) == 0x84, "JfgBoyActorObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgBoyActorObj, priority_9F) == 0x9F, "JfgBoyActorObj.priority_9F offset mismatch");
#endif

/* Typed ABI adapters bridging game_api.h signatures without casts in .c files. */
static inline s32 jfgB23F32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline const JfgBoyWeaponDef *jfgB23GetWeaponTable(void) {
    return (const JfgBoyWeaponDef *)(const void *)&weaponTable;
}

static inline const u32 *jfgB23GetControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline const u32 *jfgB23GetQuickWeaponKeys(void) {
    return (const u32 *)(const void *)&quickWeaponKey;
}

static inline const u16 *jfgB23GetArithmeticSumsU16(void) {
    return (const u16 *)(const void *)&arithmeticSums;
}

static inline const JfgBoyCamControlObj *jfgB23GetControlCamObj(void) {
    return (const JfgBoyCamControlObj *)(uintptr_t)controlcam;
}

static inline const JfgBoyLevelHeader *jfgB23GetLevelHeader(void) {
    return (const JfgBoyLevelHeader *)(const void *)levelGetLevel();
}

static inline const JfgBoySaveGame *jfgB23GetSaveGame(void) {
    return (const JfgBoySaveGame *)mainGetGame();
}

static inline JfgBoyCharState *jfgB23GetGameCharacter(s8 player_id, s8 char_slot) {
    return (JfgBoyCharState *)mainGetGameCharacter((s32)player_id, (s32)char_slot);
}

static inline OpaquePtr jfgB23GetLedgeParamsOpaque(void) {
    return (OpaquePtr)&gMod016_boycontrol_data_3;
}

/*
 * TODO: 0x81051F58 (level slide runtime_flags lookup table) immediately follows
 * gMod016_boycontrol_data_3 (0x81051F3C, 0x1C bytes); add a dedicated symbol
 * in symbol_addrs.txt.
 */
static inline const s32 *jfgB23GetSlideRuntimeFlagsTable(void) {
    const u8 *base = (const u8 *)(const void *)&gMod016_boycontrol_data_3;
    return (const s32 *)(const void *)(base + 0x1C);
}

static inline const s32 *jfgB23GetDeformJointIds(void) {
    return (const s32 *)(const void *)&gMod016_boycontrol_data_4;
}

static inline const f32 *jfgB23GetDeformJointScales(void) {
    return (const f32 *)(const void *)&gMod016_boycontrol_data_5;
}

static inline s16 *jfgB23GetBoneOverrideCursor(void) {
    return (s16 *)gMod016_boycontrol_bss_3;
}

static inline void jfgB23SetBoneOverrideCursor(s16 *cursor) {
    gMod016_boycontrol_bss_3 = cursor;
}

static inline BytePtr jfgB23ModelInstAsBytes(JfgBoyModelInst *inst) {
    return (BytePtr)inst;
}

static inline void jfgB23ControlFSUvels(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl) {
    controlFSUvels(obj, (s32)(intptr_t)ctrl);
}

static inline void jfgB23ObjEnsureNotTargetted(JfgBoyActorObj *obj) {
    objEnsureNotTargetted((s32)(intptr_t)obj);
}

/* TODO: binary passes handle in $a0; game_api.h types amSndStop(void). */
static inline void jfgB23SndStop(s32 handle) {
    (void)handle;
    amSndStop();
}

/* TODO: game_api.h truncates mainPlayerHas(player_id, char_slot, item_id) to (item_id). */
static inline s32 jfgB23PlayerHasItem(s8 player_id, s8 char_slot, s32 item_id) {
    (void)player_id;
    (void)char_slot;
    return mainPlayerHas(item_id);
}

/* TODO: game_api.h truncates mainPlayerCollected(player_id, char_slot, item_id) to (char_slot, item_id). */
static inline void jfgB23PlayerCollectedItem(s8 player_id, s8 char_slot, s32 item_id) {
    (void)player_id;
    mainPlayerCollected((s32)char_slot, item_id);
}

static inline s32 jfgB23ControlSelectWeapon(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, s32 weapon_id) {
    return controlSelectWeapon((s32)(intptr_t)obj, ctrl, weapon_id);
}

static inline void jfgB23ControlSelectNextWeapon(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl) {
    controlSelectNextWeapon((s32)(intptr_t)obj, ctrl);
}

static inline void jfgB23ControlSelectPreviousWeapon(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl) {
    controlSelectPreviousWeapon((s32)(intptr_t)obj, ctrl);
}

static inline void jfgB23ControlFireDummyShot(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl) {
    controlFireDummyShot((s32)(intptr_t)obj, ctrl);
}

/*
 * TODO: binary passes (player_id, base_mask, rumble_type, weapon_event, strength);
 * game_api.h types controlSetRumble(base_mask, rumble_type, strength).
 */
static inline void jfgB23ControlSetRumble(
    s8 player_id,
    s32 base_mask,
    s32 rumble_type,
    s32 weapon_event,
    s32 strength
) {
    (void)player_id;
    (void)weapon_event;
    controlSetRumble(base_mask, rumble_type, strength);
}

static inline void jfgB23BoycontrolStep7(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_7((s32 *)obj, (s32 *)ctrl, stick_mag, stick_yaw, dt_f);
}

static inline void jfgB23BoycontrolStep11(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_11((s32 *)obj, (s32 *)ctrl, jfgB23F32ToS32Bits(stick_mag), (s32)stick_yaw, dt_f);
}

static inline void jfgB23BoycontrolStep12(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_12((s32 *)obj, (s32 *)ctrl, jfgB23F32ToS32Bits(stick_mag), (s32)stick_yaw, dt_f);
}

static inline void jfgB23BoycontrolStep13(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, s32 dt) {
    boycontrol_step_13((s32)(intptr_t)obj, ctrl, dt);
}

static inline void jfgB23BoycontrolStep16(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    s32 anim_id,
    f32 arg3
) {
    boycontrol_step_16((s32 *)obj, (s32 *)ctrl, anim_id, arg3);
}

static inline void jfgB23BoycontrolStep17(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    f32 dt_f
) {
    boycontrol_step_17((s32 *)obj, (s32 *)ctrl, stick_mag, dt_f);
}

/* TODO: game_api.h types boycontrol_step_18 arg0 as f32; binary passes player_obj (OpaquePtr) in $a0. */
static inline void jfgB23BoycontrolStep18(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, f32 dt_f) {
    u32 obj_bits = (u32)(uintptr_t)obj;
    f32 obj_f = 0.0f;
    memcpy(&obj_f, &obj_bits, sizeof(obj_f));
    boycontrol_step_18(obj_f, ctrl, dt_f);
}

static inline void jfgB23BoycontrolStep20(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_20((s32 *)obj, (s32 *)ctrl, jfgB23F32ToS32Bits(stick_mag), stick_yaw, dt_f);
}

static inline void jfgB23BoycontrolStep21(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_21(
        obj,
        ctrl,
        jfgB23F32ToS32Bits(stick_mag),
        jfgB23F32ToS32Bits((f32)stick_yaw),
        dt_f
    );
}

static inline void jfgB23BoycontrolStep22(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, f32 dt_f) {
    boycontrol_step_22((s32 *)obj, (s32 *)ctrl, dt_f);
}

static inline void jfgB23BoycontrolStep23(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_23((s32 *)obj, (s32 *)ctrl, stick_mag, stick_yaw, dt_f);
}

static inline void jfgB23BoycontrolStep24(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, f32 dt_f) {
    boycontrol_step_24((s32 *)obj, (s32 *)ctrl, jfgB23F32ToS32Bits(dt_f));
}

static inline void jfgB23BoycontrolStep25(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    boycontrol_step_25((s32 *)obj, (s32 *)ctrl, jfgB23F32ToS32Bits(stick_mag), (s32)stick_yaw, dt_f);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B23_H */
