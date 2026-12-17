#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B24_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B24_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_4_extra.c and
 * src/game/modules/objects/mod_objects_4_helpers.c (batch wave8_mods_objects_b24).
 *
 * TODO (shared header / symbol_addrs.txt notes):
 * - 0x810487D8 (swim idle anim blend target f32) immediately follows
 *   gMod015_girlcontrol_data_95 (0x810487D4); add a dedicated symbol in symbol_addrs.txt.
 * - gMod015_girlcontrol_bss_11 (0x81048844) is typed as s32 in jfg_overlay_globals.h
 *   but holds an f32 swim surface depth threshold.
 * - gMod015_girlcontrol_data_8 (0x81048504) and gMod015_girlcontrol_data_9 (0x81048524)
 *   are f32 turn-rate lookup arrays rather than scalar s32s in jfg_overlay_globals.h.
 */

/* Player movement state IDs. */
#define JFG_B24_MOVE_IDLE               0U
#define JFG_B24_MOVE_AIR                3U
#define JFG_B24_MOVE_BOY_SWIM           4U
#define JFG_B24_MOVE_GIRL_SWIM          4U
#define JFG_B24_MOVE_AIM_LOCK           5U
#define JFG_B24_MOVE_SLIDE              8U
#define JFG_B24_MOVE_DEAD               0x0AU
#define JFG_B24_MOVE_JETPACK            0x0BU
#define JFG_B24_MOVE_AIM_BIT            0x20U

/* Boy animation IDs checked in boyCanFire. */
#define JFG_B24_BOY_ANIM_BLOCK_FIRE     8
#define JFG_B24_BOY_ANIM_ALT_A          0x0E
#define JFG_B24_BOY_ANIM_BURST_A        0x15
#define JFG_B24_BOY_ANIM_ALT_B          0x21
#define JFG_B24_BOY_ANIM_BURST_B        0x2E

/* Girl animation IDs used in swim and climb step handlers. */
#define JFG_B24_GIRL_ANIM_JUMP          6
#define JFG_B24_GIRL_ANIM_AIR_FALL      0x19
#define JFG_B24_GIRL_ANIM_CLIMB         0x23
#define JFG_B24_GIRL_ANIM_HANG          0x25
#define JFG_B24_GIRL_ANIM_SWIM_FAST     0x2D

/* Boy splash / droplet constants. */
#define JFG_B24_SPLASH_SND_ID           0x0D
#define JFG_B24_SPLASH_VOL_SCALE        15.0f
#define JFG_B24_SPLASH_VOL_CAP          0x80
#define JFG_B24_SPLASH_VOL_MAX          0x7F
#define JFG_B24_SPLASH_VEL_Y_THRES      (-5.0f)
#define JFG_B24_SPLASH_INTENSITY_MAX    10.0f
#define JFG_B24_SPLASH_OBJ_TYPE         0xC0
#define JFG_B24_SPLASH_OBJ_SIZE_FLAGS   0x10
#define JFG_B24_SPLASH_OBJ_PARAM        0x100
#define JFG_B24_SPLASH_RIPPLE_FLAGS     0x40

#define JFG_B24_WADE_MIN_VEL            (-1.0f)
#define JFG_B24_WADE_FWD_OFF            16.0f
#define JFG_B24_WADE_SIDE_OFF           4.0f
#define JFG_B24_SWIM_MIN_DEPTH          45.0f
#define JFG_B24_SWIM_MAX_DEPTH          48.5f
#define JFG_B24_SWIM_ANIM_TRIG          0.875f
#define JFG_B24_SWIM_FWD_OFF            (-12.0f)
#define JFG_B24_SWIM_SIDE_OFF           6.0f
#define JFG_B24_DROPLET_VEL_SCALE       0.25f

/* Boy hitbox damage, rumble, and flash constants. */
#define JFG_B24_PART_HIT_BIT            0x40U
#define JFG_B24_RUMBLE_TIMER_INIT       0x0F
#define JFG_B24_RUMBLE_HI_SHIFT         5
#define JFG_B24_RUMBLE_MID_SHIFT        4
#define JFG_B24_RUMBLE_LO_SHIFT         3
#define JFG_B24_RUMBLE_HI_TAG           8
#define JFG_B24_RUMBLE_HI_DUR           0x14
#define JFG_B24_RUMBLE_LO_TAG           6
#define JFG_B24_RUMBLE_LO_DUR           0x3C

#define JFG_B24_HP_ALIVE_MIN            0x100
#define JFG_B24_DMG_HEAVY               0x200
#define JFG_B24_DMG_LIGHT_STATE         0x80U
#define JFG_B24_DMG_HEAVY_STATE         0xC0U
#define JFG_B24_DMG_FLASH_TIMER         0x3CU
#define JFG_B24_DMG_FLASH_MASK          0x3FU
#define JFG_B24_HURT_FLASH_FRAMES       8
#define JFG_B24_SPEAK_HURT              3U
#define JFG_B24_DAMAGE_FLASH_RGBA       ((s32)0xFF0000FFU)

/* Girl swim, bubble, death, and climb constants. */
#define JFG_B24_CEIL_HEIGHT             52.0f
#define JFG_B24_CEIL_RADIUS             13.0f
#define JFG_B24_SWIM_JUMP_VEL_Y         10.0f
#define JFG_B24_SWIM_DIVE_VEL_Y         2.5f
#define JFG_B24_SWIM_BLEND_BASE         0.875f
#define JFG_B24_WALK_BACK_STOP_YAW      ((s16)0x5000)
#define JFG_B24_WALK_BACK_START_YAW     ((s16)0x6800)
#define JFG_B24_WALK_FWD_SPEED          5.0f
#define JFG_B24_WALK_BACK_SPEED         3.0f
#define JFG_B24_SWIM_TILT_LIMIT         0x2000
#define JFG_B24_BONE_PITCH_TAG          0
#define JFG_B24_BONE_ROLL_TAG           4

#define JFG_B24_BUBBLE_OBJ_TYPE         0xBA
#define JFG_B24_BUBBLE_SIZE_FLAGS       0x14
#define JFG_B24_BUBBLE_SFX_BASE         0xD4
#define JFG_B24_BUBBLE_SFX_PRIO         4U
#define JFG_B24_DEAD_PAUSE_FRAMES       ((s16)0x0A)
#define JFG_B24_DEAD_BUBBLE_RATE_MAX    0xF0

/* Model asset definition header referenced by model_inst->model_data (+0x00). */
typedef struct JfgB24ModelData {
    u8 reserved_00[0x2D];           /* 0x00..0x2C */
    u8 joint_count_2d;              /* 0x2D */
    u8 reserved_2E;                 /* 0x2E */
    u8 joint_count_2f;              /* 0x2F */
} JfgB24ModelData;

STATIC_ASSERT(offsetof(JfgB24ModelData, joint_count_2d) == 0x2D, "JfgB24ModelData.joint_count_2d mismatch");
STATIC_ASSERT(offsetof(JfgB24ModelData, joint_count_2f) == 0x2F, "JfgB24ModelData.joint_count_2f mismatch");

/* Model instance slice referenced by player_obj->model_insts[lod_idx]. */
typedef struct JfgB24ModelInst {
    JfgB24ModelData *model_data;    /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x5A];           /* 0x04..0x5D */
#else
    u8 reserved_04[0x56];
#endif
    s16 anim_state_5e;              /* 0x5E */
    u8 reserved_60[0x08];           /* 0x60..0x67 */
    Vec3f *joint_positions_68;      /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x04];           /* 0x6C..0x6F */
#endif
    Vec3f *joint_positions_70;      /* 0x70 */
} JfgB24ModelInst;

STATIC_ASSERT(offsetof(JfgB24ModelInst, anim_state_5e) == 0x5E, "JfgB24ModelInst.anim_state_5e mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24ModelInst, joint_positions_68) == 0x68, "JfgB24ModelInst.joint_positions_68 mismatch");
STATIC_ASSERT(offsetof(JfgB24ModelInst, joint_positions_70) == 0x70, "JfgB24ModelInst.joint_positions_70 mismatch");
#endif

/* 52-byte hitbox sub-part entry in hitbox->parts (+0x40). */
typedef struct JfgB24HitPart {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u16 hit_flags_0a;               /* 0x0A */
    u8 reserved_0C[0x28];           /* 0x0C..0x33 */
} JfgB24HitPart;

STATIC_ASSERT(sizeof(JfgB24HitPart) == 0x34, "JfgB24HitPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgB24HitPart, hit_flags_0a) == 0x0A, "JfgB24HitPart.hit_flags_0a mismatch");

/* Player hitbox block pointed to by player_obj->hitbox (+0x4C). */
typedef struct JfgB24Hitbox {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 hp;                         /* 0x06 */
    u8 reserved_08[0x2A];           /* 0x08..0x31 */
    s16 part_count;                 /* 0x32 */
    u8 reserved_34[0x0C];           /* 0x34..0x3F */
    JfgB24HitPart *parts;           /* 0x40 */
} JfgB24Hitbox;

STATIC_ASSERT(offsetof(JfgB24Hitbox, hp) == 0x06, "JfgB24Hitbox.hp mismatch");
STATIC_ASSERT(offsetof(JfgB24Hitbox, part_count) == 0x32, "JfgB24Hitbox.part_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24Hitbox, parts) == 0x40, "JfgB24Hitbox.parts mismatch");
#endif

/* Collision rig surface contact masks referenced at ctrl->rig (+0x360). */
typedef struct JfgB24CollisionRig {
    u8 reserved_00[5];              /* 0x00..0x04 */
    u8 floor_mask;                  /* 0x05 */
    u8 wall_mask;                   /* 0x06 */
} JfgB24CollisionRig;

STATIC_ASSERT(offsetof(JfgB24CollisionRig, floor_mask) == 0x05, "JfgB24CollisionRig.floor_mask mismatch");
STATIC_ASSERT(offsetof(JfgB24CollisionRig, wall_mask) == 0x06, "JfgB24CollisionRig.wall_mask mismatch");

/* Shared player actor object layout used by both boy and girl control steps. */
typedef struct JfgB24ActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    f32 anim_time;                  /* 0x28 */
    u8 reserved_2C[0x0E];           /* 0x2C..0x39 */
    s8 lod_idx;                     /* 0x3A */
    s8 anim_id;                     /* 0x3B */
    OpaquePtr parent_def;           /* 0x3C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_40[0x0C];           /* 0x40..0x4B */
#else
    u8 reserved_40[0x08];
#endif
    JfgB24Hitbox *hitbox;           /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x1C];           /* 0x50..0x6B */
#else
    u8 reserved_50[0x18];
#endif
    JfgB24ModelInst **model_insts;  /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];           /* 0x70..0x83 */
#else
    u8 reserved_70[0x0C];
#endif
    s32 runtime_flags;              /* 0x84 */
} JfgB24ActorObj;

STATIC_ASSERT(offsetof(JfgB24ActorObj, pos) == 0x0C, "JfgB24ActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, vel) == 0x1C, "JfgB24ActorObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, anim_time) == 0x28, "JfgB24ActorObj.anim_time mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, lod_idx) == 0x3A, "JfgB24ActorObj.lod_idx mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, anim_id) == 0x3B, "JfgB24ActorObj.anim_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24ActorObj, parent_def) == 0x3C, "JfgB24ActorObj.parent_def mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, hitbox) == 0x4C, "JfgB24ActorObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, model_insts) == 0x6C, "JfgB24ActorObj.model_insts mismatch");
STATIC_ASSERT(offsetof(JfgB24ActorObj, runtime_flags) == 0x84, "JfgB24ActorObj.runtime_flags mismatch");
#endif

/* Boy controller runtime state block at obj->ctrl (+0x68). */
typedef struct JfgB24BoyCtrl {
    s8 player_id;                   /* 0x00 */
    u8 reserved_01[0x03];           /* 0x01..0x03 */
    f32 forward_vel;                /* 0x04 */
    u8 reserved_08[0x54];           /* 0x08..0x5B */
    f32 water_level;                /* 0x5C */
    f32 water_depth;                /* 0x60 */
    u8 reserved_64[0x10];           /* 0x64..0x73 */
    f32 prev_vel_y;                 /* 0x74 */
    u8 reserved_78[0x5C];           /* 0x78..0xD3 */
    s32 snd_handle_d4;              /* 0xD4 */
    u8 reserved_D8[0x66];           /* 0xD8..0x13D */
    u8 half_turn_active;            /* 0x13E */
    u8 reserved_13F[0x09];          /* 0x13F..0x147 */
    s8 hurt_flash_timer_148;        /* 0x148 */
    u8 reserved_149;                /* 0x149 */
    s8 jet_active_mask;             /* 0x14A */
    u8 reserved_14B[0x45];          /* 0x14B..0x18F */
    u8 damage_flash_190;            /* 0x190 */
    u8 reserved_191[0x1AF];         /* 0x191..0x33F */
    s8 rumble_lo_timer_340;         /* 0x340 */
    u8 rumble_lo_shift_341;         /* 0x341 */
    s8 rumble_hi_timer_342;         /* 0x342 */
    u8 rumble_hi_shift_343;         /* 0x343 */
    u8 reserved_344[0x1F9];         /* 0x344..0x53C */
    s8 burst_delay;                 /* 0x53D */
    u8 reserved_53E[0x2A];          /* 0x53E..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 reserved_569[0x0D];          /* 0x569..0x575 */
    s8 turn_anim_state;             /* 0x576 */
    u8 reserved_577[0x51];          /* 0x577..0x5C7 */
    s16 invuln_flag_5c8;            /* 0x5C8 */
} JfgB24BoyCtrl;

STATIC_ASSERT(offsetof(JfgB24BoyCtrl, forward_vel) == 0x04, "JfgB24BoyCtrl.forward_vel mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, water_level) == 0x5C, "JfgB24BoyCtrl.water_level mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, water_depth) == 0x60, "JfgB24BoyCtrl.water_depth mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, prev_vel_y) == 0x74, "JfgB24BoyCtrl.prev_vel_y mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, snd_handle_d4) == 0xD4, "JfgB24BoyCtrl.snd_handle_d4 mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, half_turn_active) == 0x13E, "JfgB24BoyCtrl.half_turn_active mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, hurt_flash_timer_148) == 0x148, "JfgB24BoyCtrl.hurt_flash_timer_148 mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, jet_active_mask) == 0x14A, "JfgB24BoyCtrl.jet_active_mask mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, damage_flash_190) == 0x190, "JfgB24BoyCtrl.damage_flash_190 mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, rumble_lo_timer_340) == 0x340, "JfgB24BoyCtrl.rumble_lo_timer_340 mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, rumble_hi_timer_342) == 0x342, "JfgB24BoyCtrl.rumble_hi_timer_342 mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, burst_delay) == 0x53D, "JfgB24BoyCtrl.burst_delay mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, move_state) == 0x568, "JfgB24BoyCtrl.move_state mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, turn_anim_state) == 0x576, "JfgB24BoyCtrl.turn_anim_state mismatch");
STATIC_ASSERT(offsetof(JfgB24BoyCtrl, invuln_flag_5c8) == 0x5C8, "JfgB24BoyCtrl.invuln_flag_5c8 mismatch");

/* Girl controller runtime state block at obj->ctrl (+0x68). */
typedef struct JfgB24GirlCtrl {
    s8 player_id;                   /* 0x00 */
    u8 reserved_01;                 /* 0x01 */
    u8 in_water;                    /* 0x02 */
    u8 reserved_03;                 /* 0x03 */
    f32 forward_vel;                /* 0x04 */
    f32 side_speed_08;              /* 0x08 */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    f32 side_vel;                   /* 0x10 */
    u8 reserved_14[0x48];           /* 0x14..0x5B */
    f32 water_level;                /* 0x5C */
    f32 water_depth;                /* 0x60 */
    u8 reserved_64[0xB8];           /* 0x64..0x11B */
    s16 facing_yaw;                 /* 0x11C */
    u8 reserved_11E[0x0A];          /* 0x11E..0x127 */
    s16 swim_yaw;                   /* 0x128 */
    s16 swim_pitch_12a;             /* 0x12A */
    s16 swim_roll_12c;              /* 0x12C */
    s8 bubble_spawn_flag_12e;       /* 0x12E */
    s8 bubble_snd_flag_12f;         /* 0x12F */
    u8 reserved_130[0x1A];          /* 0x130..0x149 */
    s8 jet_active_mask;             /* 0x14A */
    s8 move_flag_14B;                    /* 0x14B */
    u8 reserved_14C[0x24];          /* 0x14C..0x16F */
    f32 climb_vel_x_170;            /* 0x170 */
    f32 climb_vel_z_174;            /* 0x174 */
    f32 climb_end_y_178;            /* 0x178 */
    s16 climb_turn_step_17c;        /* 0x17C */
    u8 reserved_17E[0x0C];          /* 0x17E..0x189 */
    u8 death_bubble_rate_18a;       /* 0x18A */
    s8 death_bubble_timer_18b;      /* 0x18B */
    u8 reserved_18C[0x10];          /* 0x18C..0x19B */
    s8 aim_flag_19C;                    /* 0x19C */
    u8 reserved_19D;                /* 0x19D */
    s8 reset_flag_19e;              /* 0x19E */
    u8 reserved_19F[0x5C];          /* 0x19F..0x1FA */
    u8 swim_flag_1fb;               /* 0x1FB */
    u8 reserved_1FC[0x164];         /* 0x1FC..0x35F */
    JfgB24CollisionRig *rig;        /* 0x360 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_364[0x148];         /* 0x364..0x4AB */
#else
    u8 reserved_364[0x144];
#endif
    f32 ledge_y_4ac;                /* 0x4AC */
    u8 reserved_4B0[0x60];          /* 0x4B0..0x50F */
    JfgB24ActorObj *platform_obj;   /* 0x510 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_514[0x1E];          /* 0x514..0x531 */
#else
    u8 reserved_514[0x1A];
#endif
    u8 rig_active_mask;             /* 0x532 */
    u8 water_flag_533;              /* 0x533 */
    u8 reserved_534[0x0D];          /* 0x534..0x540 */
    u8 aim_flash;                   /* 0x541 */
    u8 reserved_542[0x26];          /* 0x542..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 walking_back;                /* 0x569 */
    u8 reserved_56A[0x0E];          /* 0x56A..0x577 */
    s8 climb_timer_578;             /* 0x578 */
    u8 reserved_579;                /* 0x579 */
    s8 turn_flag_57A;                    /* 0x57A */
    u8 reserved_57B;                /* 0x57B */
    f32 fall_start_y;               /* 0x57C */
    u8 reserved_580[0x0E];          /* 0x580..0x58D */
    s8 fall_anim_flag;              /* 0x58E */
    u8 reserved_58F[0x05];          /* 0x58F..0x593 */
    f32 jet_fuel_594;               /* 0x594 */
} JfgB24GirlCtrl;

STATIC_ASSERT(offsetof(JfgB24GirlCtrl, in_water) == 0x02, "JfgB24GirlCtrl.in_water mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, forward_vel) == 0x04, "JfgB24GirlCtrl.forward_vel mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, side_speed_08) == 0x08, "JfgB24GirlCtrl.side_speed_08 mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, side_vel) == 0x10, "JfgB24GirlCtrl.side_vel mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, water_level) == 0x5C, "JfgB24GirlCtrl.water_level mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, water_depth) == 0x60, "JfgB24GirlCtrl.water_depth mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, facing_yaw) == 0x11C, "JfgB24GirlCtrl.facing_yaw mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, swim_yaw) == 0x128, "JfgB24GirlCtrl.swim_yaw mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, swim_pitch_12a) == 0x12A, "JfgB24GirlCtrl.swim_pitch_12a mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, swim_roll_12c) == 0x12C, "JfgB24GirlCtrl.swim_roll_12c mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, bubble_spawn_flag_12e) == 0x12E, "JfgB24GirlCtrl.bubble_spawn_flag_12e mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, bubble_snd_flag_12f) == 0x12F, "JfgB24GirlCtrl.bubble_snd_flag_12f mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, jet_active_mask) == 0x14A, "JfgB24GirlCtrl.jet_active_mask mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, move_flag_14B) == 0x14B, "JfgB24GirlCtrl.move_flag_14B mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, climb_vel_x_170) == 0x170, "JfgB24GirlCtrl.climb_vel_x_170 mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, climb_turn_step_17c) == 0x17C, "JfgB24GirlCtrl.climb_turn_step_17c mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, death_bubble_rate_18a) == 0x18A, "JfgB24GirlCtrl.death_bubble_rate_18a mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, death_bubble_timer_18b) == 0x18B, "JfgB24GirlCtrl.death_bubble_timer_18b mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, aim_flag_19C) == 0x19C, "JfgB24GirlCtrl.aim_flag_19C mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, reset_flag_19e) == 0x19E, "JfgB24GirlCtrl.reset_flag_19e mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, swim_flag_1fb) == 0x1FB, "JfgB24GirlCtrl.swim_flag_1fb mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, rig) == 0x360, "JfgB24GirlCtrl.rig mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, ledge_y_4ac) == 0x4AC, "JfgB24GirlCtrl.ledge_y_4ac mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, platform_obj) == 0x510, "JfgB24GirlCtrl.platform_obj mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, rig_active_mask) == 0x532, "JfgB24GirlCtrl.rig_active_mask mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, water_flag_533) == 0x533, "JfgB24GirlCtrl.water_flag_533 mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, aim_flash) == 0x541, "JfgB24GirlCtrl.aim_flash mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, move_state) == 0x568, "JfgB24GirlCtrl.move_state mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, walking_back) == 0x569, "JfgB24GirlCtrl.walking_back mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, climb_timer_578) == 0x578, "JfgB24GirlCtrl.climb_timer_578 mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, turn_flag_57A) == 0x57A, "JfgB24GirlCtrl.turn_flag_57A mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, fall_start_y) == 0x57C, "JfgB24GirlCtrl.fall_start_y mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, fall_anim_flag) == 0x58E, "JfgB24GirlCtrl.fall_anim_flag mismatch");
STATIC_ASSERT(offsetof(JfgB24GirlCtrl, jet_fuel_594) == 0x594, "JfgB24GirlCtrl.jet_fuel_594 mismatch");
#endif

/* Water dive splash object setup descriptor passed to objSetupObject. */
typedef struct JfgB24SplashSetup {
    s16 type_id;                    /* 0x00 */
    s8 size_flags;                  /* 0x02 */
    u8 reserved_03;                 /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 param_0a;                   /* 0x0A */
    f32 intensity_0c;               /* 0x0C */
} JfgB24SplashSetup;

STATIC_ASSERT(sizeof(JfgB24SplashSetup) == 0x10, "JfgB24SplashSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB24SplashSetup, size_flags) == 0x02, "JfgB24SplashSetup.size_flags mismatch");
STATIC_ASSERT(offsetof(JfgB24SplashSetup, pos_x) == 0x04, "JfgB24SplashSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgB24SplashSetup, param_0a) == 0x0A, "JfgB24SplashSetup.param_0a mismatch");
STATIC_ASSERT(offsetof(JfgB24SplashSetup, intensity_0c) == 0x0C, "JfgB24SplashSetup.intensity_0c mismatch");

/* Underwater bubble object setup descriptor passed to objSetupObject. */
typedef struct JfgB24BubbleSetup {
    s16 type_id;                    /* 0x00 */
    s8 size_flags;                  /* 0x02 */
    u8 reserved_03;                 /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 param_0a;                   /* 0x0A */
    f32 intensity_0c;               /* 0x0C */
    f32 water_level_10;             /* 0x10 */
} JfgB24BubbleSetup;

STATIC_ASSERT(sizeof(JfgB24BubbleSetup) == 0x14, "JfgB24BubbleSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgB24BubbleSetup, water_level_10) == 0x10, "JfgB24BubbleSetup.water_level_10 mismatch");

/* Zero-cast ABI adapters and overlay global accessors. */
static inline s32 jfgB24FloatBits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline JfgB24ActorObj *jfgB24ObjFromSetup(s32 *setup_res) {
    void *raw = setup_res;
    return raw;
}

static inline void jfgB24PushBoyRumbleWord(s16 val) {
    s16 *cursor = gMod016_boycontrol_bss_3;
    *cursor = val;
    gMod016_boycontrol_bss_3 = cursor + 1;
}

static inline void jfgB24PushGirlBoneWord(s16 val) {
    s16 *cursor = gMod015_girlcontrol_bss_3;
    *cursor = val;
    gMod015_girlcontrol_bss_3 = cursor + 1;
}

static inline const u32 *jfgB24GetControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline const f32 *jfgB24GetGirlSwimYawCurve(void) {
    const void *raw = &gMod015_girlcontrol_data_8;
    return raw;
}

static inline const f32 *jfgB24GetGirlSwimPitchYawCurve(void) {
    const void *raw = &gMod015_girlcontrol_data_9;
    return raw;
}

static inline f32 jfgB24GetGirlSwimIdleBlend(void) {
    /*
     * TODO: 0x810487D8 immediately follows gMod015_girlcontrol_data_95 (0x810487D4);
     * add a dedicated symbol in symbol_addrs.txt.
     */
    const f32 *base = &gMod015_girlcontrol_data_95;
    return base[1];
}

static inline f32 jfgB24GetGirlSwimSurfaceDepth(void) {
    /*
     * TODO: jfg_overlay_globals.h types gMod015_girlcontrol_bss_11 as s32
     * instead of f32.
     */
    f32 val = 0.0f;

    memcpy(&val, &gMod015_girlcontrol_bss_11, sizeof(val));
    return val;
}

static inline void jfgB24PlaySndXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 bit patterns instead of f32 x/z. */
    amSndPlayXYZ(sfx_id, jfgB24FloatBits(pos.x), pos.y, jfgB24FloatBits(pos.z), priority, handle_out);
}

static inline s32 jfgB24ControlCeiling(Vec3f pos, f32 height, f32 radius) {
    return controlCeiling(pos.x, pos.y, pos.z, height, jfgB24FloatBits(radius));
}

static inline void jfgB24ControlWalkingBack(
    JfgB24ActorObj *obj,
    JfgB24GirlCtrl *ctrl,
    f32 *target_speed,
    s16 target_yaw,
    s16 stop_yaw,
    s16 start_yaw,
    f32 fwd_max,
    f32 back_max
) {
    controlWalkingBack(
        (s32)(intptr_t)obj,
        ctrl,
        target_speed,
        (s32)target_yaw,
        stop_yaw,
        start_yaw,
        fwd_max,
        back_max
    );
}

static inline void jfgB24ControlFrozen(JfgB24ActorObj *obj, JfgB24GirlCtrl *ctrl) {
    void *raw = ctrl;
    controlFrozen(obj, raw);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B24_H */
