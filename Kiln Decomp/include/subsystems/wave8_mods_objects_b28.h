#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B28_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B28_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_lupus_control.c (batch wave8_mods_objects_b28).
 */

/* Lupus / dog player movement state IDs used in dogControl. */
typedef enum JfgDogMoveState {
    JFG_DOG_STATE_IDLE     = 0,
    JFG_DOG_STATE_WALK     = 1,
    JFG_DOG_STATE_RUN      = 2,
    JFG_DOG_STATE_FALL     = 3,
    JFG_DOG_STATE_SWIM     = 4,
    JFG_DOG_STATE_AIM_LOCK = 5,
    JFG_DOG_STATE_SLIDE    = 8,
    JFG_DOG_STATE_DEAD     = 0x0A,
    JFG_DOG_STATE_HOVER    = 0x0B
} JfgDogMoveState;

/* Character slot IDs checked in dogControl. */
#define JFG_DOG_CHAR_SLOT_WALKING   2
#define JFG_DOG_CHAR_SLOT_LUPUS     6

/* Movement, physics, animation, and item constants. */
#define JFG_DOG_VEL_CLAMP_XZ        20.0f
#define JFG_DOG_VEL_CLAMP_Y_MIN     (-20.0f)
#define JFG_DOG_VEL_CLAMP_Y_MAX     15.0f
#define JFG_DOG_JOY_MAG_MAX         65.0f
#define JFG_DOG_JOY_SCALE           0.0625f
#define JFG_DOG_SWIM_ENTER_DEPTH_6  12.5f
#define JFG_DOG_SWIM_ENTER_DEPTH_2  28.0f
#define JFG_DOG_WADE_MAX_DEPTH      50.0f
#define JFG_DOG_SLIDE_VEL_THRESHOLD 1.0f
#define JFG_DOG_THRUSTER_VEL_Z_LIM  0.5f
#define JFG_DOG_LAVA_LAUNCH_VEL_Y   6.0f
#define JFG_DOG_SHADOW_HEIGHT_OFF   4.0f
#define JFG_DOG_SHADOW_HEIGHT_MAX   64.0f
#define JFG_DOG_SHADOW_ALPHA_SCALE  4.0f

/*
 * TODO: 0x8105A828 immediately follows gMod017_dogcontrol_data_8 (0x8105A824)
 * in mod_017_dogcontrol .rodata and holds 0.96f; add a symbol in symbol_addrs.txt.
 */
#define JFG_DOG_HOVER_TILT_IDLE_DECAY 0.96f

#define JFG_DOG_FALL_AIR_TICKS      0x10
#define JFG_DOG_HP_ALIVE_MIN        0x100
#define JFG_DOG_HP_INVULN_VALUE     0x2200
#define JFG_DOG_LAVA_DAMAGE         0x900
#define JFG_DOG_LAVA_KNOCK_TICKS    0x3C
#define JFG_DOG_THROW_COOLDOWN      0x28
#define JFG_DOG_ALL_WEAPONS_COUNT   0x0FU
#define JFG_DOG_ALL_WEAPONS_MASK    0x7FFFU
#define JFG_DOG_JETPACK_WEAPON_BIT  0x20U
#define JFG_DOG_JETPACK_ITEM_ID     0x0A
#define JFG_DOG_QUICK_WEAPON_SLOTS  4

#define JFG_DOG_POLY_HEIGHT_MASK    0x80002000U
#define JFG_DOG_POLY_OBJ_BIT        0x80000000U
#define JFG_DOG_POLY_WATER_BIT      0x2000
#define JFG_DOG_HAZARD_MASK_520     0x8000

#define JFG_DOG_FLAG540_BARREL_MASK 0x04U
#define JFG_DOG_FLAG540_CLEAR_SPIN  0xCFU
#define JFG_DOG_FLAG540_CLEAR_7F    0x7FU
#define JFG_DOG_FLAG543_JET_HIDE    0x40U

#define JFG_DOG_BONE_HOVER_NEG      0x5E
#define JFG_DOG_BONE_HOVER_POS      0x52
#define JFG_DOG_BONE_ROLL_SLOT6     0x3A
#define JFG_DOG_BONE_ROLL_DEFAULT   0x5E
#define JFG_DOG_BONE_HIDE_X         0x4030
#define JFG_DOG_BONE_HIDE_Y         0x4032
#define JFG_DOG_BONE_HIDE_Z         0x4034
#define JFG_DOG_BONE_HIDE_SCALE     0x20
#define JFG_DOG_BONE_CMD_END        0x1000

#define JFG_DOG_ANIM_LAVA_HOP       5
#define JFG_DOG_ANIM_SWIM_SLOT6     6
#define JFG_DOG_ANIM_ROLL_A         9
#define JFG_DOG_ANIM_ROLL_B         0x0C
#define JFG_DOG_ANIM_THROW_DEFAULT  0x0E
#define JFG_DOG_ANIM_FALL           0x10
#define JFG_DOG_ANIM_SWIM_FAST      0x14
#define JFG_DOG_ANIM_SWIM_IDLE      0x15
#define JFG_DOG_ANIM_LOCKED         0x16
#define JFG_DOG_ANIM_DEAD           0x17
#define JFG_DOG_ANIM_THROW_SWIM6    0x1B
#define JFG_DOG_ANIM_DEAD_SWIM6     0x1C

#define JFG_DOG_SFX_SLIDE           0x1C
#define JFG_DOG_SFX_DEATH_TUNE      0x38U
#define JFG_DOG_SFX_JETPACK         0x9C
#define JFG_DOG_SFX_ROLL            0x135U
#define JFG_DOG_SFX_THRUST_LOOP     0x1F8
#define JFG_DOG_SFX_THRUST_STOP     0x1F9
#define JFG_DOG_SFX_LAVA_HIT        0x214
#define JFG_DOG_THRUST_VOL_INIT     0x7FU
#define JFG_DOG_THRUST_VOL_MIN      0x30

#define JFG_DOG_JET_FLAME_BURN      0xF000
#define JFG_DOG_JET_FLAME_IGNITE    0xF00
#define JFG_DOG_RIPPLE_MOVING_BIT   0x02U
#define JFG_DOG_RUNTIME_LAVA_HIT    0x80
#define JFG_DOG_RUNTIME_CLEAR_SLIDE 6

#define JFG_DOG_SHIELD_SCALE_FAST   1.5f
#define JFG_DOG_SHIELD_RATE_FAST    0.5f
#define JFG_DOG_SHIELD_SCALE_NORM   1.0f
#define JFG_DOG_SHIELD_RATE_WALK    0.75f
#define JFG_DOG_SHIELD_TIMER_RUN    0x28
#define JFG_DOG_SHIELD_TIMER_DEF    0x78

/*
 * TODO: 0x8105A478 (level slide surface runtime_flags table in mod_017_dogcontrol
 * .rodata) has no symbol in symbol_addrs.txt; add a dedicated symbol there.
 */
static const s32 kJfgDogSlideRuntimeFlags[6] = { 2, 4, 2, 8, 0x10, 0x40 };

/* Collision rig surface contact masks referenced at ctrl->rig (+0x360). */
typedef struct JfgDogCollisionRig {
    u8 reserved_00[5];  /* 0x00..0x04 */
    u8 floor_mask;      /* 0x05 */
} JfgDogCollisionRig;

STATIC_ASSERT(offsetof(JfgDogCollisionRig, floor_mask) == 0x05, "JfgDogCollisionRig.floor_mask offset mismatch");

/* Character weapon state returned by mainGetGameCharacter(). */
typedef struct JfgDogCharState {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 weapon_mask;        /* 0x0A */
    u8 reserved_0C[0x63];   /* 0x0C..0x6E */
    u8 weapon_count;        /* 0x6F */
    u8 current_weapon;      /* 0x70 */
} JfgDogCharState;

STATIC_ASSERT(offsetof(JfgDogCharState, weapon_mask) == 0x0A, "JfgDogCharState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCharState, weapon_count) == 0x6F, "JfgDogCharState.weapon_count offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCharState, current_weapon) == 0x70, "JfgDogCharState.current_weapon offset mismatch");

/* 48-byte weapon table entry in weaponTable. */
typedef struct JfgDogWeaponDef {
    u8 reserved_00[0x0C];   /* 0x00..0x0B */
    f32 aim_max_range;      /* 0x0C */
    f32 shot_range;         /* 0x10 */
    f32 aim_cone_yaw;       /* 0x14 */
    f32 aim_cone_pitch;     /* 0x18 */
    f32 aim_lock_yaw;       /* 0x1C */
    f32 aim_lock_pitch;     /* 0x20 */
    u8 reserved_24[0x0C];   /* 0x24..0x2F */
} JfgDogWeaponDef;

STATIC_ASSERT(sizeof(JfgDogWeaponDef) == 0x30, "JfgDogWeaponDef must be 48 bytes");
STATIC_ASSERT(offsetof(JfgDogWeaponDef, aim_max_range) == 0x0C, "JfgDogWeaponDef.aim_max_range offset mismatch");
STATIC_ASSERT(offsetof(JfgDogWeaponDef, aim_cone_yaw) == 0x14, "JfgDogWeaponDef.aim_cone_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgDogWeaponDef, aim_cone_pitch) == 0x18, "JfgDogWeaponDef.aim_cone_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgDogWeaponDef, aim_lock_yaw) == 0x1C, "JfgDogWeaponDef.aim_lock_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgDogWeaponDef, aim_lock_pitch) == 0x20, "JfgDogWeaponDef.aim_lock_pitch offset mismatch");

/* Save state slice returned by mainGetGame(). */
typedef struct JfgDogSaveGame {
    u8 reserved_00[0x534];  /* 0x00..0x533 */
    u8 quick_weapons[4];    /* 0x534..0x537 */
} JfgDogSaveGame;

STATIC_ASSERT(offsetof(JfgDogSaveGame, quick_weapons) == 0x534, "JfgDogSaveGame.quick_weapons offset mismatch");

/* Active level header slice returned by levelGetLevel(). */
typedef struct JfgDogLevelHeader {
    u8 reserved_00[0xE2];   /* 0x00..0xE1 */
    u8 slide_surface_idx;   /* 0xE2 */
} JfgDogLevelHeader;

STATIC_ASSERT(offsetof(JfgDogLevelHeader, slide_surface_idx) == 0xE2, "JfgDogLevelHeader.slide_surface_idx offset mismatch");

/* Active camera control object pointed to by controlcam. */
typedef struct JfgDogCamControlObj {
    s16 rot_x;              /* 0x00 */
} JfgDogCamControlObj;

/* Player hitbox slice referenced at obj->hitbox (+0x4C). */
typedef struct JfgDogHitbox {
    u8 reserved_00[0x06];   /* 0x00..0x05 */
    s16 hp;                 /* 0x06 */
} JfgDogHitbox;

STATIC_ASSERT(offsetof(JfgDogHitbox, hp) == 0x06, "JfgDogHitbox.hp offset mismatch");

/* Shadow alpha sub-struct referenced at obj->shadow_50 (+0x50). */
typedef struct JfgDogShadowAlpha {
    u8 reserved_00[0x0E];   /* 0x00..0x0D */
    s8 alpha;               /* 0x0E */
} JfgDogShadowAlpha;

STATIC_ASSERT(offsetof(JfgDogShadowAlpha, alpha) == 0x0E, "JfgDogShadowAlpha.alpha offset mismatch");

/* Shadow / water ripple state referenced at obj->shadow_58 (+0x58). */
typedef struct JfgDogShadowObj {
    u8 reserved_00[0x75];   /* 0x00..0x74 */
    s8 in_water;            /* 0x75 */
    u8 reserved_76[0x0A];   /* 0x76..0x7F */
    f32 water_y;            /* 0x80 */
    u8 *ripple_flags;       /* 0x84 */
} JfgDogShadowObj;

STATIC_ASSERT(offsetof(JfgDogShadowObj, in_water) == 0x75, "JfgDogShadowObj.in_water offset mismatch");
STATIC_ASSERT(offsetof(JfgDogShadowObj, water_y) == 0x80, "JfgDogShadowObj.water_y offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogShadowObj, ripple_flags) == 0x84, "JfgDogShadowObj.ripple_flags offset mismatch");
#endif

/* Model asset header slice pointed to by model_inst->model_data (+0x00). */
typedef struct JfgDogModelData {
    u8 reserved_00[0x2F];   /* 0x00..0x2E */
    u8 shadow_flag_2F;      /* 0x2F */
} JfgDogModelData;

STATIC_ASSERT(offsetof(JfgDogModelData, shadow_flag_2F) == 0x2F, "JfgDogModelData.shadow_flag_2F offset mismatch");

/* Model bounds block pointed to by model_inst->bounds (+0x70). */
typedef struct JfgDogModelBounds {
    u8 reserved_00[0x1C];   /* 0x00..0x1B */
    f32 top_y;              /* 0x1C */
} JfgDogModelBounds;

STATIC_ASSERT(offsetof(JfgDogModelBounds, top_y) == 0x1C, "JfgDogModelBounds.top_y offset mismatch");

/* Model instance entry referenced by obj->model_insts[lod_idx]. */
typedef struct JfgDogModelInst {
    JfgDogModelData *model_data;    /* 0x00 */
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
    JfgDogModelBounds *bounds;      /* 0x70 */
} JfgDogModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogModelInst, dirty) == 0x0A, "JfgDogModelInst.dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgDogModelInst, mtx_buf_idx) == 0x0B, "JfgDogModelInst.mtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgDogModelInst, mtx_bufs) == 0x10, "JfgDogModelInst.mtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgDogModelInst, bounds) == 0x70, "JfgDogModelInst.bounds offset mismatch");
#endif

/* Dog player controller runtime state at obj->ctrl (+0x68). */
typedef struct JfgDogCtrlState {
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
    u16 xyz_snd_id_B8;              /* 0xB8 */
    u8 reserved_BA[0x02];           /* 0xBA..0xBB */
    s32 xyz_snd_handle_BC;          /* 0xBC */
    u8 reserved_C0[0x08];           /* 0xC0..0xC7 */
    s32 slide_snd_handle;           /* 0xC8 */
    s32 jet_snd_handle;             /* 0xCC */
    u8 reserved_D0[0x04];           /* 0xD0..0xD3 */
    s32 hazard_snd_handle_D4;       /* 0xD4 */
    u8 reserved_D8[0x35];           /* 0xD8..0x10C */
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
    s8 lava_knockback_timer_14B;    /* 0x14B */
    u8 reserved_14C[0x39];          /* 0x14C..0x184 */
    s8 air_timer;                   /* 0x185 */
    s8 squash_ignore_timer;         /* 0x186 */
    u8 reserved_187;                /* 0x187 */
    u8 squash_active;               /* 0x188 */
    u8 reserved_189[0x0F];          /* 0x189..0x197 */
    u8 lock_flag_198;               /* 0x198 */
    u8 reserved_199[0x05];          /* 0x199..0x19D */
    s8 reset_flag_19E;              /* 0x19E */
    u8 lock_flag_19F;               /* 0x19F */
    u8 reserved_1A0[0x54];          /* 0x1A0..0x1F3 */
    s8 aim_timer_1F4;               /* 0x1F4 */
    s8 reserved_1F5;                /* 0x1F5 */
    s8 recoil_timer_1F6;            /* 0x1F6 */
    s8 reserved_1F7;                /* 0x1F7 */
    u8 reserved_1F8;                /* 0x1F8 */
    u8 lock_flag_1F9;               /* 0x1F9 */
    u8 lock_flag_1FA;               /* 0x1FA */
    u8 reserved_1FB[0x45];          /* 0x1FB..0x23F */
    s16 bone_overrides[0x85];       /* 0x240..0x349 */
    s16 jet_tilt_34A;               /* 0x34A */
    u8 reserved_34C[0x14];          /* 0x34C..0x35F */
    JfgDogCollisionRig *rig;        /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x1BC];         /* 0x364..0x51F */
#else
    u8 reserved_364[0x1B8];
#endif
    s32 flags_520;                  /* 0x520 */
    u8 reserved_524[0x0E];          /* 0x524..0x531 */
    u8 rig_active_mask;             /* 0x532 */
    u8 reserved_533[0x03];          /* 0x533..0x535 */
    s16 rumble_strength;            /* 0x536 */
    s8 weapon_fire_delay;           /* 0x538 */
    u8 reserved_539[0x04];          /* 0x539..0x53C */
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
    u8 reserved_578[0x02];          /* 0x578..0x579 */
    s8 jump_lock_57A;               /* 0x57A */
    u8 reserved_57B;                /* 0x57B */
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
    u8 reserved_5C4[0x04];          /* 0x5C4..0x5C7 */
    s16 hazard_invuln_5C8;          /* 0x5C8 */
    u8 reserved_5CA[0x0E];          /* 0x5CA..0x5D7 */
    s32 thruster_snd_handle_5D8;    /* 0x5D8 */
    u8 reserved_5DC[0x10];          /* 0x5DC..0x5EB */
    u8 thruster_snd_stopping_5EC;   /* 0x5EC */
    u8 thruster_snd_vol_5ED;        /* 0x5ED */
    u8 water_block_flag;            /* 0x5EE */
} JfgDogCtrlState;

STATIC_ASSERT(offsetof(JfgDogCtrlState, forward_vel) == 0x04, "JfgDogCtrlState.forward_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, side_vel) == 0x10, "JfgDogCtrlState.side_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, anim_blend) == 0x48, "JfgDogCtrlState.anim_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, dir_z) == 0x50, "JfgDogCtrlState.dir_z offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, water_level) == 0x5C, "JfgDogCtrlState.water_level offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, water_depth) == 0x60, "JfgDogCtrlState.water_depth offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, prev_vel_y) == 0x74, "JfgDogCtrlState.prev_vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, gun_mtx) == 0x78, "JfgDogCtrlState.gun_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, xyz_snd_id_B8) == 0xB8, "JfgDogCtrlState.xyz_snd_id_B8 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, xyz_snd_handle_BC) == 0xBC, "JfgDogCtrlState.xyz_snd_handle_BC offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, slide_snd_handle) == 0xC8, "JfgDogCtrlState.slide_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, jet_snd_handle) == 0xCC, "JfgDogCtrlState.jet_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, hazard_snd_handle_D4) == 0xD4, "JfgDogCtrlState.hazard_snd_handle_D4 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, cam_flags_10D) == 0x10D, "JfgDogCtrlState.cam_flags_10D offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, facing_yaw) == 0x11C, "JfgDogCtrlState.facing_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, attitude_pitch) == 0x120, "JfgDogCtrlState.attitude_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, swim_yaw) == 0x128, "JfgDogCtrlState.swim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, half_turn_active) == 0x13E, "JfgDogCtrlState.half_turn_active offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, jet_active_mask) == 0x14A, "JfgDogCtrlState.jet_active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, lava_knockback_timer_14B) == 0x14B, "JfgDogCtrlState.lava_knockback_timer_14B offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, air_timer) == 0x185, "JfgDogCtrlState.air_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, squash_active) == 0x188, "JfgDogCtrlState.squash_active offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, lock_flag_198) == 0x198, "JfgDogCtrlState.lock_flag_198 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, reset_flag_19E) == 0x19E, "JfgDogCtrlState.reset_flag_19E offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, lock_flag_19F) == 0x19F, "JfgDogCtrlState.lock_flag_19F offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, aim_timer_1F4) == 0x1F4, "JfgDogCtrlState.aim_timer_1F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, recoil_timer_1F6) == 0x1F6, "JfgDogCtrlState.recoil_timer_1F6 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, lock_flag_1F9) == 0x1F9, "JfgDogCtrlState.lock_flag_1F9 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, lock_flag_1FA) == 0x1FA, "JfgDogCtrlState.lock_flag_1FA offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, bone_overrides) == 0x240, "JfgDogCtrlState.bone_overrides offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, jet_tilt_34A) == 0x34A, "JfgDogCtrlState.jet_tilt_34A offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, rig) == 0x360, "JfgDogCtrlState.rig offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogCtrlState, flags_520) == 0x520, "JfgDogCtrlState.flags_520 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, rig_active_mask) == 0x532, "JfgDogCtrlState.rig_active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, rumble_strength) == 0x536, "JfgDogCtrlState.rumble_strength offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, weapon_fire_delay) == 0x538, "JfgDogCtrlState.weapon_fire_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, burst_delay) == 0x53D, "JfgDogCtrlState.burst_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, flags_540) == 0x540, "JfgDogCtrlState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, flags_543) == 0x543, "JfgDogCtrlState.flags_543 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, barrel_pos) == 0x544, "JfgDogCtrlState.barrel_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, move_state) == 0x568, "JfgDogCtrlState.move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, prev_move_state) == 0x56A, "JfgDogCtrlState.prev_move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, disable_joy_timer) == 0x56B, "JfgDogCtrlState.disable_joy_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, slide_flag_576) == 0x576, "JfgDogCtrlState.slide_flag_576 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, throw_anim_timer) == 0x577, "JfgDogCtrlState.throw_anim_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, jump_lock_57A) == 0x57A, "JfgDogCtrlState.jump_lock_57A offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, fall_start_y) == 0x57C, "JfgDogCtrlState.fall_start_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, selected_weapon) == 0x585, "JfgDogCtrlState.selected_weapon offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, fall_anim_flag) == 0x58E, "JfgDogCtrlState.fall_anim_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, jet_fuel_594) == 0x594, "JfgDogCtrlState.jet_fuel_594 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, shield_obj) == 0x5BC, "JfgDogCtrlState.shield_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, cam_override) == 0x5C0, "JfgDogCtrlState.cam_override offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, hazard_invuln_5C8) == 0x5C8, "JfgDogCtrlState.hazard_invuln_5C8 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, thruster_snd_handle_5D8) == 0x5D8, "JfgDogCtrlState.thruster_snd_handle_5D8 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, thruster_snd_stopping_5EC) == 0x5EC, "JfgDogCtrlState.thruster_snd_stopping_5EC offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, thruster_snd_vol_5ED) == 0x5ED, "JfgDogCtrlState.thruster_snd_vol_5ED offset mismatch");
STATIC_ASSERT(offsetof(JfgDogCtrlState, water_block_flag) == 0x5EE, "JfgDogCtrlState.water_block_flag offset mismatch");
#endif

/* Dog actor object layout passed to dogControl. */
typedef struct JfgDogActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    f32 anim_progress_28;           /* 0x28 */
    u8 reserved_2C[0x0E];           /* 0x2C..0x39 */
    s8 model_lod_idx;               /* 0x3A */
    s8 anim_id;                     /* 0x3B */
    u8 reserved_3C[0x10];           /* 0x3C..0x4B */
    JfgDogHitbox *hitbox;           /* 0x4C */
    JfgDogShadowAlpha *shadow_50;   /* 0x50 */
    OpaquePtr light_state;          /* 0x54 */
    JfgDogShadowObj *shadow_58;     /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x0C];           /* 0x5C..0x67 */
#endif
    JfgDogCtrlState *ctrl;          /* 0x68 */
    JfgDogModelInst **model_insts;  /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];           /* 0x70..0x83 */
#endif
    s32 runtime_flags;              /* 0x84 */
    u8 reserved_88[0x17];           /* 0x88..0x9E */
    s8 priority_9F;                 /* 0x9F */
} JfgDogActorObj;

STATIC_ASSERT(offsetof(JfgDogActorObj, pos) == 0x0C, "JfgDogActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, vel) == 0x1C, "JfgDogActorObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, anim_progress_28) == 0x28, "JfgDogActorObj.anim_progress_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, model_lod_idx) == 0x3A, "JfgDogActorObj.model_lod_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, anim_id) == 0x3B, "JfgDogActorObj.anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDogActorObj, hitbox) == 0x4C, "JfgDogActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, shadow_50) == 0x50, "JfgDogActorObj.shadow_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, light_state) == 0x54, "JfgDogActorObj.light_state offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, shadow_58) == 0x58, "JfgDogActorObj.shadow_58 offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, ctrl) == 0x68, "JfgDogActorObj.ctrl offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, model_insts) == 0x6C, "JfgDogActorObj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, runtime_flags) == 0x84, "JfgDogActorObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgDogActorObj, priority_9F) == 0x9F, "JfgDogActorObj.priority_9F offset mismatch");
#endif

/* Typed ABI adapters bridging game_api.h signatures without casts in .c files. */
static inline JfgDogActorObj *jfgB28ActorFromRaw(s32 *obj_raw) {
    void *raw = obj_raw;
    return raw;
}

static inline s32 jfgB28F32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline const JfgDogWeaponDef *jfgB28GetWeaponTable(void) {
    return (const JfgDogWeaponDef *)(const void *)&weaponTable;
}

static inline const u32 *jfgB28GetControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline const u32 *jfgB28GetQuickWeaponKeys(void) {
    return (const u32 *)(const void *)&quickWeaponKey;
}

static inline const JfgDogCamControlObj *jfgB28GetControlCamObj(void) {
    return (const JfgDogCamControlObj *)(uintptr_t)controlcam;
}

static inline const JfgDogLevelHeader *jfgB28GetLevelHeader(void) {
    return (const JfgDogLevelHeader *)(const void *)levelGetLevel();
}

static inline const JfgDogSaveGame *jfgB28GetSaveGame(void) {
    return (const JfgDogSaveGame *)mainGetGame();
}

static inline JfgDogCharState *jfgB28GetGameCharacter(s8 player_id, s8 char_slot) {
    return (JfgDogCharState *)mainGetGameCharacter((s32)player_id, (s32)char_slot);
}

static inline s16 *jfgB28GetBoneOverrideCursor(void) {
    return (s16 *)gMod017_dogcontrol_bss_6;
}

static inline void jfgB28SetBoneOverrideCursor(s16 *cursor) {
    gMod017_dogcontrol_bss_6 = cursor;
}

static inline BytePtr jfgB28ModelInstAsBytes(JfgDogModelInst *inst) {
    return (BytePtr)inst;
}

static inline void jfgB28ControlFSUvels(JfgDogActorObj *obj, JfgDogCtrlState *ctrl) {
    controlFSUvels(obj, (s32)(intptr_t)ctrl);
}

static inline void jfgB28ObjEnsureNotTargetted(JfgDogActorObj *obj) {
    objEnsureNotTargetted((s32)(intptr_t)obj);
}

/* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
static inline void jfgB28SndStop(s32 handle) {
    (void)handle;
    amSndStop();
}

static inline void jfgB28SndSetXYZ(s32 handle, f32 x, f32 y, f32 z) {
    amSndSetXYZ((OpaquePtr)(intptr_t)handle, x, y, z);
}

/* TODO: game_api.h truncates mainPlayerHas(player_id, char_slot, item_id) to (item_id). */
static inline s32 jfgB28PlayerHasItem(s8 player_id, s8 char_slot, s32 item_id) {
    (void)player_id;
    (void)char_slot;
    return mainPlayerHas(item_id);
}

/* TODO: game_api.h truncates mainPlayerCollected(player_id, char_slot, item_id) to (char_slot, item_id). */
static inline void jfgB28PlayerCollectedItem(s8 player_id, s8 char_slot, s32 item_id) {
    (void)player_id;
    mainPlayerCollected((s32)char_slot, item_id);
}

static inline s32 jfgB28ControlSelectWeapon(JfgDogActorObj *obj, JfgDogCtrlState *ctrl, s32 weapon_id) {
    return controlSelectWeapon((s32)(intptr_t)obj, ctrl, weapon_id);
}

static inline void jfgB28ControlSelectNextWeapon(JfgDogActorObj *obj, JfgDogCtrlState *ctrl) {
    controlSelectNextWeapon((s32)(intptr_t)obj, ctrl);
}

static inline void jfgB28ControlSelectPreviousWeapon(JfgDogActorObj *obj, JfgDogCtrlState *ctrl) {
    controlSelectPreviousWeapon((s32)(intptr_t)obj, ctrl);
}

/*
 * TODO: binary passes (player_id, base_mask, rumble_type, weapon_event, strength);
 * game_api.h types controlSetRumble(base_mask, rumble_type, strength).
 */
static inline void jfgB28ControlSetRumble(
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

static inline void jfgB28DogcontrolStep3(JfgDogActorObj *obj, JfgDogCtrlState *ctrl, s32 dt) {
    dogcontrol_step_3((f32 *)obj, ctrl, dt);
}

static inline void jfgB28DogcontrolStep6(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw
) {
    dogcontrol_step_6(
        (s32)(intptr_t)obj,
        (s32)(intptr_t)ctrl,
        jfgB28F32ToS32Bits(stick_mag),
        (s32)stick_yaw
    );
}

static inline void jfgB28DogcontrolStep7(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_7((f32 *)obj, (f32 *)ctrl, stick_mag, stick_yaw, dt_f);
}

/* TODO: game_api.h types dogcontrol_step_8 arg4 as f32 * instead of f32 dt_f. */
static inline void jfgB28DogcontrolStep8(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_8(
        obj,
        (f32 *)ctrl,
        jfgB28F32ToS32Bits(stick_mag),
        (s32)stick_yaw,
        (f32 *)(uintptr_t)(u32)jfgB28F32ToS32Bits(dt_f)
    );
}

static inline void jfgB28DogcontrolStep9(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_9((f32 *)obj, (f32 *)ctrl, stick_mag, stick_yaw, dt_f);
}

static inline void jfgB28DogcontrolStep12(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_12((f32 *)obj, (f32 *)ctrl, jfgB28F32ToS32Bits(stick_mag), (s32)stick_yaw, dt_f);
}

static inline void jfgB28DogcontrolStep13(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_13((f32 *)obj, (f32 *)ctrl, jfgB28F32ToS32Bits(stick_mag), (s32)stick_yaw, dt_f);
}

static inline void jfgB28DogcontrolStep15(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    s32 anim_id,
    s32 blend_bits
) {
    dogcontrol_step_15(obj, (f32 *)ctrl, anim_id, blend_bits);
}

static inline void jfgB28DogcontrolStep16(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    f32 dt_f
) {
    dogcontrol_step_16(obj, (f32 *)ctrl, jfgB28F32ToS32Bits(stick_mag), dt_f);
}

static inline void jfgB28DogcontrolStep18(JfgDogActorObj *obj, JfgDogCtrlState *ctrl, s32 dt) {
    dogcontrol_step_18(obj, (f32 *)ctrl, dt);
}

static inline void jfgB28DogcontrolStep19(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_19((f32 *)obj, (f32 *)ctrl, stick_mag, stick_yaw, dt_f);
}

static inline void jfgB28DogcontrolStep20(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    dogcontrol_step_20(
        obj,
        ctrl,
        jfgB28F32ToS32Bits(stick_mag),
        jfgB28F32ToS32Bits((f32)stick_yaw),
        dt_f
    );
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B28_H */
