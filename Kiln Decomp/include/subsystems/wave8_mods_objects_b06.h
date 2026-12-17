#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B06_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B06_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and ABI adapters for:
 *   - src/game/modules/objects/mod_objects_13_helpers.c
 *   - src/game/modules/objects/mod_objects_13_ops.c
 *   - src/game/modules/objects/mod_objects_14.c
 * (batch wave8_mods_objects_b06).
 */

/* ========================================================================= */
/* Butterfly constants and structs (mod_objects_13_helpers.c, mod_objects_13_ops.c) */
/* ========================================================================= */

typedef enum JfgButterflyStateId {
    JFG_BUTTERFLY_STATE_IDLE   = 0,
    JFG_BUTTERFLY_STATE_RETURN = 1,
    JFG_BUTTERFLY_STATE_RECALL = 2,
    JFG_BUTTERFLY_STATE_CHASE  = 3,
    JFG_BUTTERFLY_STATE_CIRCLE = 4,
    JFG_BUTTERFLY_STATE_DYING  = 5
} JfgButterflyStateId;

#define JFG_BUTTERFLY_SUBTYPE_MOTH          2U
#define JFG_BUTTERFLY_BASE_MAX_SPEED        3.0f
#define JFG_BUTTERFLY_SPEED_ACCEL           0.25f
#define JFG_BUTTERFLY_WING_ENTRY_COUNT      8
#define JFG_BUTTERFLY_WING_VTX_COUNT        6
#define JFG_BUTTERFLY_WING_SCALE            64.0f
#define JFG_BUTTERFLY_PHASE_SCALE_NORMAL    32768.0f
#define JFG_BUTTERFLY_PHASE_SCALE_MOTH      65536.0f
#define JFG_BUTTERFLY_TURN_RATE_STEP        0x10
#define JFG_BUTTERFLY_TURN_RATE_MIN         0x180
#define JFG_BUTTERFLY_TURN_RATE_MAX         0x480
#define JFG_BUTTERFLY_TARGET_LOCK_TICKS     240
#define JFG_BUTTERFLY_TARGET_SHORT_TICKS    120
#define JFG_BUTTERFLY_ARRIVE_DIST           4.0f
#define JFG_BUTTERFLY_CIRCLE_ENTER_DIST_SQ  256.0f
#define JFG_BUTTERFLY_CIRCLE_SEARCH_RADIUS  150.0f
#define JFG_BUTTERFLY_CIRCLE_HEIGHT_PAD     40.0f
#define JFG_BUTTERFLY_CIRCLE_MAX_PLAYERS    16
#define JFG_BUTTERFLY_CIRCLE_FLIP_ROLL_MAX  100
#define JFG_BUTTERFLY_CIRCLE_FLIP_THRESHOLD 99
#define JFG_BUTTERFLY_ALPHA_INIT            0x100
#define JFG_BUTTERFLY_ALPHA_FADE_FLOOR      0x48
#define JFG_BUTTERFLY_ALPHA_STEP_PRIMARY    0x18
#define JFG_BUTTERFLY_ALPHA_STEP_SECONDARY  0x20
#define JFG_BUTTERFLY_TEX_COORD_SHIFT       5

typedef struct JfgButterflyHomeParams {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    s16 origin_x;               /* 0x04 */
    s16 origin_y;               /* 0x06 */
    s16 origin_z;               /* 0x08 */
    u16 radius;                 /* 0x0A */
    u8 subtype;                 /* 0x0C */
} JfgButterflyHomeParams;

STATIC_ASSERT(offsetof(JfgButterflyHomeParams, origin_x) == 0x04, "JfgButterflyHomeParams.origin_x mismatch");
STATIC_ASSERT(offsetof(JfgButterflyHomeParams, radius) == 0x0A, "JfgButterflyHomeParams.radius mismatch");
STATIC_ASSERT(offsetof(JfgButterflyHomeParams, subtype) == 0x0C, "JfgButterflyHomeParams.subtype mismatch");

typedef struct JfgButterflyTargetBox {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgButterflyTargetBox;

STATIC_ASSERT(offsetof(JfgButterflyTargetBox, pos) == 0x0C, "JfgButterflyTargetBox.pos mismatch");

typedef struct JfgButterflyTargetObj {
    u8 reserved_00[0x4C];           /* 0x00..0x4B */
    JfgButterflyTargetBox *hitbox;  /* 0x4C */
} JfgButterflyTargetObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgButterflyTargetObj, hitbox) == 0x4C, "JfgButterflyTargetObj.hitbox mismatch");
#endif

typedef struct JfgButterflyTexEntry {
    u8 header_bytes[4];         /* 0x00..0x03 */
    s16 uv_pairs[3][2];         /* 0x04..0x0F */
} JfgButterflyTexEntry;

STATIC_ASSERT(sizeof(JfgButterflyTexEntry) == 0x10, "JfgButterflyTexEntry must be 16 bytes");

typedef struct JfgButterflyWingVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgButterflyWingVtx;

STATIC_ASSERT(sizeof(JfgButterflyWingVtx) == 10, "JfgButterflyWingVtx must be 10 bytes");

typedef struct JfgButterflyWingTex {
    u8 width_units;             /* 0x00 */
    u8 height_units;            /* 0x01 */
} JfgButterflyWingTex;

typedef struct JfgButterflyState {
    JfgButterflyTexEntry tex_entries[JFG_BUTTERFLY_WING_ENTRY_COUNT];       /* 0x00..0x7F */
    JfgButterflyWingVtx wing_verts[2][JFG_BUTTERFLY_WING_VTX_COUNT];        /* 0x80..0xF7 */
    JfgButterflyWingTex *tex_ptr;                                           /* 0xF8 */
    u8 wing_buf_idx;                                                        /* 0xFC */
    u8 ai_state;                                                            /* 0xFD */
    u8 bob_dir;                                                             /* 0xFE */
    u8 reserved_FF;                                                         /* 0xFF */
    JfgButterflyTargetObj *target_obj;                                      /* 0x100 */
    u16 timer_104;                                                          /* 0x104 */
    s16 turn_speed;                                                         /* 0x106 */
    f32 speed;                                                              /* 0x108 */
    f32 fade_scale;                                                         /* 0x10C */
    s32 alpha_primary;                                                      /* 0x110 */
    s32 alpha_secondary;                                                    /* 0x114 */
} JfgButterflyState;

STATIC_ASSERT(offsetof(JfgButterflyState, wing_verts) == 0x80, "JfgButterflyState.wing_verts mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgButterflyState, tex_ptr) == 0xF8, "JfgButterflyState.tex_ptr mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, wing_buf_idx) == 0xFC, "JfgButterflyState.wing_buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, ai_state) == 0xFD, "JfgButterflyState.ai_state mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, target_obj) == 0x100, "JfgButterflyState.target_obj mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, timer_104) == 0x104, "JfgButterflyState.timer_104 mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, turn_speed) == 0x106, "JfgButterflyState.turn_speed mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, speed) == 0x108, "JfgButterflyState.speed mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, fade_scale) == 0x10C, "JfgButterflyState.fade_scale mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, alpha_primary) == 0x110, "JfgButterflyState.alpha_primary mismatch");
STATIC_ASSERT(offsetof(JfgButterflyState, alpha_secondary) == 0x114, "JfgButterflyState.alpha_secondary mismatch");
#endif

typedef struct JfgButterflyDef {
    u8 reserved_00[0x1F];       /* 0x00..0x1E */
    s8 part_count;              /* 0x1F */
} JfgButterflyDef;

STATIC_ASSERT(offsetof(JfgButterflyDef, part_count) == 0x1F, "JfgButterflyDef.part_count mismatch");

typedef struct JfgButterflySetup {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 tex_idx;                 /* 0x0C */
    u8 scale_byte;              /* 0x0D */
} JfgButterflySetup;

STATIC_ASSERT(offsetof(JfgButterflySetup, tex_idx) == 0x0C, "JfgButterflySetup.tex_idx mismatch");
STATIC_ASSERT(offsetof(JfgButterflySetup, scale_byte) == 0x0D, "JfgButterflySetup.scale_byte mismatch");

typedef struct JfgButterflyObj {
    s16 yaw;                        /* 0x00 */
    s16 pitch;                      /* 0x02 */
    s16 roll;                       /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    f32 anim_phase;                 /* 0x28 */
    u8 reserved_2C[0x10];           /* 0x2C..0x3B */
    JfgButterflyHomeParams *home_params; /* 0x3C */
    JfgButterflyDef *def;           /* 0x40 */
    u8 reserved_44[0x24];           /* 0x44..0x67 */
    JfgButterflyState *state;       /* 0x68 */
    JfgButterflyWingTex **part_slots; /* 0x6C */
    u8 reserved_70[0x14];           /* 0x70..0x83 */
    s32 trigger_active;             /* 0x84 */
} JfgButterflyObj;

STATIC_ASSERT(offsetof(JfgButterflyObj, scale) == 0x08, "JfgButterflyObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, pos) == 0x0C, "JfgButterflyObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, vel) == 0x1C, "JfgButterflyObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, anim_phase) == 0x28, "JfgButterflyObj.anim_phase mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgButterflyObj, home_params) == 0x3C, "JfgButterflyObj.home_params mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, def) == 0x40, "JfgButterflyObj.def mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, state) == 0x68, "JfgButterflyObj.state mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, part_slots) == 0x6C, "JfgButterflyObj.part_slots mismatch");
STATIC_ASSERT(offsetof(JfgButterflyObj, trigger_active) == 0x84, "JfgButterflyObj.trigger_active mismatch");
#endif

/* ========================================================================= */
/* Generic player, security check, ammo pickup, bubbler, buoy (mod_objects_13_ops.c) */
/* ========================================================================= */

#define JFG_CART_DMA_ROM_OFFSET     0xF80
#define JFG_CART_DMA_READ_BYTES     0x10
#define JFG_CIC6105_MAGIC_WORD0     0x6E5F923AU
#define JFG_CIC6105_MAGIC_WORD1     0xFB0BE5F6U

typedef enum JfgAmmoPickupType {
    JFG_AMMO_PICKUP_SMALL    = 0xCF,
    JFG_AMMO_PICKUP_CAPACITY = 0xE7,
    JFG_AMMO_PICKUP_FULL     = 0xE8,
    JFG_AMMO_PICKUP_LARGE    = 0x17E
} JfgAmmoPickupType;

#define JFG_AMMO_PICKUP_HIT_RADIUS      40.0f
#define JFG_AMMO_PICKUP_MAX_PLAYERS     16
#define JFG_AMMO_PICKUP_ALPHA_MAX       0xFF
#define JFG_AMMO_PICKUP_FADE_STEP       4
#define JFG_AMMO_PICKUP_YAW_SHIFT       7
#define JFG_AMMO_PICKUP_FLAG_OFFSET     0x80
#define JFG_AMMO_PICKUP_TICKS_PER_SEC   60
#define JFG_AMMO_PICKUP_SND_DEFAULT     0x1E9
#define JFG_AMMO_PICKUP_SND_CAPACITY    0x1EA
#define JFG_AMMO_MSG_BASE_SMALL         0x48
#define JFG_AMMO_MSG_BASE_LARGE         0x57
#define JFG_AMMO_MSG_BASE_FULL          0x66
#define JFG_AMMO_MSG_BASE_CAPACITY      0x75
#define JFG_BUBBLER_RAND_MAX            0x400
#define JFG_BUOY_HIT_SHAPE              1
#define JFG_BUOY_HIT_GROUP              1
#define JFG_BUOY_HIT_RADIUS             30.0f
#define JFG_BUOY_HIT_MASS               (-1.0f)
#define JFG_BUOY_HIT_IMPULSE            1.0f
#define JFG_BUOY_HIT_FLAGS              0x11U
#define JFG_BUOY_SPIN_RATE              8.0f

typedef struct JfgGenericPlayerSetup {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    u8 player_index;            /* 0x10 */
    u8 char_id;                 /* 0x11 */
} JfgGenericPlayerSetup;

STATIC_ASSERT(offsetof(JfgGenericPlayerSetup, player_index) == 0x10, "JfgGenericPlayerSetup.player_index mismatch");

typedef struct JfgGenericPlayerState {
    u8 player_index;            /* 0x00 */
    u8 char_id;                 /* 0x01 */
    s16 aim_pitch_02;               /* 0x02 */
    s16 aim_yaw_04;               /* 0x04 */
    s16 aim_flags_06;               /* 0x06 */
    s32 score_timer_08;               /* 0x08 */
    s16 ammo;                   /* 0x0C */
    s16 grenades;               /* 0x0E */
    f32 center_x;               /* 0x10 */
    f32 center_y;               /* 0x14 */
    f32 crosshair_dx;               /* 0x18 */
    f32 crosshair_dy;               /* 0x1C */
} JfgGenericPlayerState;

STATIC_ASSERT(sizeof(JfgGenericPlayerState) == 0x20, "JfgGenericPlayerState must be 32 bytes");

typedef struct JfgGenericPlayerObj {
    u8 reserved_00[0x68];           /* 0x00..0x67 */
    JfgGenericPlayerState *state;   /* 0x68 */
} JfgGenericPlayerObj;

typedef struct JfgAmmoPickupSetup {
    s16 pickup_type;            /* 0x00 */
    u8 reserved_02[0x08];       /* 0x02..0x09 */
    s8 respawn_secs;            /* 0x0A */
    u8 weapon_id;               /* 0x0B */
    u8 yaw_byte;                /* 0x0C */
    u8 reserved_0D;             /* 0x0D */
    u16 flag_id;                /* 0x0E */
} JfgAmmoPickupSetup;

STATIC_ASSERT(offsetof(JfgAmmoPickupSetup, respawn_secs) == 0x0A, "JfgAmmoPickupSetup.respawn_secs mismatch");
STATIC_ASSERT(offsetof(JfgAmmoPickupSetup, flag_id) == 0x0E, "JfgAmmoPickupSetup.flag_id mismatch");

typedef struct JfgAmmoPickupState {
    s16 pickup_type;            /* 0x00 */
    u8 respawn_secs;            /* 0x02 */
    u8 weapon_id;               /* 0x03 */
    s16 respawn_timer;          /* 0x04 */
    union {
        s16 alpha;
        struct {
            u8 high_byte;
            u8 low_byte;
        } bytes;
    } fade;                     /* 0x06..0x07 */
    u16 flag_id;                /* 0x08 */
} JfgAmmoPickupState;

STATIC_ASSERT(sizeof(JfgAmmoPickupState) == 0x0A, "JfgAmmoPickupState must be 10 bytes");
STATIC_ASSERT(offsetof(JfgAmmoPickupState, flag_id) == 0x08, "JfgAmmoPickupState.flag_id mismatch");

typedef struct JfgAmmoPickupObj {
    s16 yaw;                    /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgAmmoPickupState *state;  /* 0x68 */
} JfgAmmoPickupObj;

STATIC_ASSERT(offsetof(JfgAmmoPickupObj, pos) == 0x0C, "JfgAmmoPickupObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmmoPickupObj, state) == 0x68, "JfgAmmoPickupObj.state mismatch");
#endif

typedef struct JfgAmmoPlayerState {
    s8 player_idx;              /* 0x00 */
    s8 char_id;                 /* 0x01 */
} JfgAmmoPlayerState;

typedef struct JfgAmmoPlayerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgAmmoPlayerState *state;  /* 0x68 */
} JfgAmmoPlayerObj;

typedef struct JfgAmmoCharStats {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u16 unlocked_weapons;       /* 0x0A */
    u8 reserved_0C[0x08];       /* 0x0C..0x13 */
    u16 ammo[16];               /* 0x14..0x33 */
    u16 max_ammo[16];           /* 0x34..0x53 */
} JfgAmmoCharStats;

STATIC_ASSERT(offsetof(JfgAmmoCharStats, unlocked_weapons) == 0x0A, "JfgAmmoCharStats.unlocked_weapons mismatch");
STATIC_ASSERT(offsetof(JfgAmmoCharStats, ammo) == 0x14, "JfgAmmoCharStats.ammo mismatch");
STATIC_ASSERT(offsetof(JfgAmmoCharStats, max_ammo) == 0x34, "JfgAmmoCharStats.max_ammo mismatch");

typedef struct JfgAmmoWeaponDef {
    u8 reserved_00[0x26];       /* 0x00..0x25 */
    s16 capacity_upgrade;       /* 0x26 */
    s16 reserved_28;            /* 0x28 */
    s16 ammo_small;             /* 0x2A */
    s16 ammo_large;             /* 0x2C */
    s16 capacity_cap;           /* 0x2E */
} JfgAmmoWeaponDef;

STATIC_ASSERT(offsetof(JfgAmmoWeaponDef, capacity_upgrade) == 0x26, "JfgAmmoWeaponDef.capacity_upgrade mismatch");
STATIC_ASSERT(offsetof(JfgAmmoWeaponDef, ammo_small) == 0x2A, "JfgAmmoWeaponDef.ammo_small mismatch");
STATIC_ASSERT(offsetof(JfgAmmoWeaponDef, capacity_cap) == 0x2E, "JfgAmmoWeaponDef.capacity_cap mismatch");

typedef struct JfgBubblerSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 param_0A;                /* 0x0A */
    u8 param_0B;                /* 0x0B */
    u16 spawn_chance;           /* 0x0C */
} JfgBubblerSetup;

typedef struct JfgBubblerObj {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    OpaquePtr trigger_70;       /* 0x70 */
    u8 reserved_74[0x10];       /* 0x74..0x83 */
    s32 trigger_active;         /* 0x84 */
    s32 spawn_chance;           /* 0x88 */
} JfgBubblerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBubblerObj, trigger_70) == 0x70, "JfgBubblerObj.trigger_70 mismatch");
STATIC_ASSERT(offsetof(JfgBubblerObj, trigger_active) == 0x84, "JfgBubblerObj.trigger_active mismatch");
STATIC_ASSERT(offsetof(JfgBubblerObj, spawn_chance) == 0x88, "JfgBubblerObj.spawn_chance mismatch");
#endif

typedef struct JfgBuoyObj {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    f32 anim_phase;             /* 0x28 */
} JfgBuoyObj;

STATIC_ASSERT(offsetof(JfgBuoyObj, anim_phase) == 0x28, "JfgBuoyObj.anim_phase mismatch");

/* ========================================================================= */
/* Firework and Fish structs (mod_objects_14.c)                              */
/* ========================================================================= */

#define JFG_FIREWORK_FLAG_HIDDEN            0x400
#define JFG_FIREWORK_FLAG_VISIBLE_MASK      0xFBFF
#define JFG_FIREWORK_PHASE_ASCEND           0U
#define JFG_FIREWORK_PHASE_BURST_END        3U
#define JFG_FIREWORK_PHASE_EXPIRE           0x7BU
#define JFG_FIREWORK_ASCEND_LIGHT_LEVEL     0x40
#define JFG_FIREWORK_BURST_LIGHT_LEVEL      0xFF
#define JFG_FIREWORK_FADE_DENOM             120.0f
#define JFG_FIREWORK_SPARK_SCALE            10.0f
#define JFG_FIREWORK_SPARK_TYPE             0x14
#define JFG_FIREWORK_SPARK_YAW_MIN          (-0x8000)
#define JFG_FIREWORK_SPARK_YAW_MAX          0x7FFF
#define JFG_FIREWORK_SPARK_PITCH_MIN        (-0x4000)
#define JFG_FIREWORK_SPARK_PITCH_MAX        0x4000

#define JFG_FISH_OBJ_TYPE_PLAYER            1
#define JFG_FISH_OBJ_TYPE_FOOD              0x4D
#define JFG_FISH_OBJ_TYPE_PREDATOR_A        0x9B
#define JFG_FISH_OBJ_TYPE_PREDATOR_B        0xA6
#define JFG_FISH_PLAYER_DETECT_DIST_SQ      14400.0f
#define JFG_FISH_FLEE_TICKS                 0x258
#define JFG_FISH_POLY_WATER_FLAG            0x2000
#define JFG_FISH_BBOX_EXTENT_COUNT          6
#define JFG_FISH_PHASE_RAND_MAX             0x10000
#define JFG_FISH_FREQ_SHIFT                 4
#define JFG_FISH_TICKS_PER_SEC              60

typedef struct JfgFireworkDef {
    f32 base_scale;             /* 0x00 */
} JfgFireworkDef;

typedef struct JfgFireworkState {
    u8 phase;                   /* 0x00 */
    u8 color_r;                 /* 0x01 */
    u8 color_g;                 /* 0x02 */
    u8 color_b;                 /* 0x03 */
    u8 reserved_04;             /* 0x04 */
    u8 spark_count;             /* 0x05 */
    u8 min_life;                /* 0x06 */
    u8 max_life;                /* 0x07 */
    s16 min_speed;              /* 0x08 */
    s16 max_speed;              /* 0x0A */
    f32 burst_scale;            /* 0x0C */
    u8 reserved_10[0x0E];       /* 0x10..0x1D */
    s16 fuse_ticks;             /* 0x1E */
} JfgFireworkState;

STATIC_ASSERT(offsetof(JfgFireworkState, burst_scale) == 0x0C, "JfgFireworkState.burst_scale mismatch");
STATIC_ASSERT(offsetof(JfgFireworkState, fuse_ticks) == 0x1E, "JfgFireworkState.fuse_ticks mismatch");

typedef struct JfgFireworkSparkDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 type_id;                /* 0x18 */
    u8 life;                    /* 0x1A */
    u8 alpha_byte;              /* 0x1B */
    s32 param_1C;               /* 0x1C */
    u32 rgba;                   /* 0x20 */
} JfgFireworkSparkDesc;

STATIC_ASSERT(sizeof(JfgFireworkSparkDesc) == 0x24, "JfgFireworkSparkDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgFireworkSparkDesc, life) == 0x1A, "JfgFireworkSparkDesc.life mismatch");
STATIC_ASSERT(offsetof(JfgFireworkSparkDesc, rgba) == 0x20, "JfgFireworkSparkDesc.rgba mismatch");

typedef struct JfgFireworkObj {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x06];       /* 0x28..0x2D */
    s16 block_id;               /* 0x2E */
    u8 reserved_30[0x10];       /* 0x30..0x3F */
    JfgFireworkDef *def;        /* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    JfgFireworkState *state;    /* 0x68 */
    u8 reserved_6C[0x08];       /* 0x6C..0x73 */
    OpaquePtr *light_slot;      /* 0x74 */
    u8 reserved_78[0x0C];       /* 0x78..0x83 */
    s32 trigger_active;         /* 0x84 */
    s32 launch_delay;           /* 0x88 */
    s32 fuse_timer;             /* 0x8C */
} JfgFireworkObj;

STATIC_ASSERT(offsetof(JfgFireworkObj, vel) == 0x1C, "JfgFireworkObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgFireworkObj, block_id) == 0x2E, "JfgFireworkObj.block_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFireworkObj, state) == 0x68, "JfgFireworkObj.state mismatch");
STATIC_ASSERT(offsetof(JfgFireworkObj, light_slot) == 0x74, "JfgFireworkObj.light_slot mismatch");
STATIC_ASSERT(offsetof(JfgFireworkObj, launch_delay) == 0x88, "JfgFireworkObj.launch_delay mismatch");
#endif

typedef struct JfgFishFoodState {
    u8 reserved_00[0x0E];       /* 0x00..0x0D */
    u8 active_0E;               /* 0x0E */
} JfgFishFoodState;

typedef struct JfgFishCandidateObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x30];       /* 0x18..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    JfgFishFoodState *food_state; /* 0x68 */
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
    s32 active_88;              /* 0x88 */
} JfgFishCandidateObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFishCandidateObj, obj_type) == 0x48, "JfgFishCandidateObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgFishCandidateObj, food_state) == 0x68, "JfgFishCandidateObj.food_state mismatch");
STATIC_ASSERT(offsetof(JfgFishCandidateObj, active_88) == 0x88, "JfgFishCandidateObj.active_88 mismatch");
#endif

typedef struct JfgFishModelData {
    u8 reserved_00[0x8C];                       /* 0x00..0x8B */
    s16 bbox_extents[JFG_FISH_BBOX_EXTENT_COUNT]; /* 0x8C..0x97 */
} JfgFishModelData;

STATIC_ASSERT(offsetof(JfgFishModelData, bbox_extents) == 0x8C, "JfgFishModelData.bbox_extents mismatch");

typedef struct JfgFishState {
    s16 bound_flags;                    /* 0x00 */
    s16 yaw_speed;                      /* 0x02 */
    f32 radius;                         /* 0x04 */
    JfgFishCandidateObj *player_target; /* 0x08 */
    JfgFishCandidateObj *food_target;   /* 0x0C */
    JfgFishCandidateObj *predator_target; /* 0x10 */
    Vec3f home_pos;                     /* 0x14..0x1F */
    f32 range_x;                        /* 0x20 */
    f32 range_y;                        /* 0x24 */
    f32 range_z;                        /* 0x28 */
    f32 speed;                          /* 0x2C */
    s16 wander_state_30;                       /* 0x30 */
    s16 phase_x;                        /* 0x32 */
    s16 phase_y;                        /* 0x34 */
    s16 phase_z;                        /* 0x36 */
    s16 freq_x;                         /* 0x38 */
    s16 freq_y;                         /* 0x3A */
    s16 freq_z;                         /* 0x3C */
    u8 ignore_targets;                  /* 0x3E */
    s8 in_water;                        /* 0x3F */
    f32 water_y;                        /* 0x40 */
    s16 bite_cooldown_44;                       /* 0x44 */
    s16 timer_46;                       /* 0x46 */
    s16 swim_phase_48;                       /* 0x48 */
    s16 flee_timer;                     /* 0x4A */
} JfgFishState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFishState, home_pos) == 0x14, "JfgFishState.home_pos mismatch");
STATIC_ASSERT(offsetof(JfgFishState, ignore_targets) == 0x3E, "JfgFishState.ignore_targets mismatch");
STATIC_ASSERT(offsetof(JfgFishState, water_y) == 0x40, "JfgFishState.water_y mismatch");
STATIC_ASSERT(offsetof(JfgFishState, flee_timer) == 0x4A, "JfgFishState.flee_timer mismatch");
#endif

typedef struct JfgFishSetup {
    u8 reserved_00[0x03];       /* 0x00..0x02 */
    u8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 reserved_0A;             /* 0x0A */
    u8 range_x;                 /* 0x0B */
    u8 range_y;                 /* 0x0C */
    u8 range_z;                 /* 0x0D */
    u8 scale_byte;              /* 0x0E */
    u8 reserved_0F;             /* 0x0F */
    u8 freq_x_byte;             /* 0x10 */
    u8 freq_y_byte;             /* 0x11 */
    u8 freq_z_byte;             /* 0x12 */
    u8 yaw_byte;                /* 0x13 */
    u8 param_14;                /* 0x14 */
    u8 param_15;                /* 0x15 */
} JfgFishSetup;

STATIC_ASSERT(offsetof(JfgFishSetup, scale_byte) == 0x0E, "JfgFishSetup.scale_byte mismatch");
STATIC_ASSERT(offsetof(JfgFishSetup, param_15) == 0x15, "JfgFishSetup.param_15 mismatch");

typedef struct JfgFishObj {
    u8 reserved_00[0x08];           /* 0x00..0x07 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x50];           /* 0x18..0x67 */
    JfgFishState *state;            /* 0x68 */
    JfgFishModelData **part_slots;  /* 0x6C */
} JfgFishObj;

STATIC_ASSERT(offsetof(JfgFishObj, pos) == 0x0C, "JfgFishObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFishObj, state) == 0x68, "JfgFishObj.state mismatch");
STATIC_ASSERT(offsetof(JfgFishObj, part_slots) == 0x6C, "JfgFishObj.part_slots mismatch");
#endif

/* ========================================================================= */
/* Clean zero-cast ABI adapters                                              */
/* ========================================================================= */

static inline s32 jfgButterflyTargetsWord(JfgButterflyTargetObj **targets) {
    return (s32)(intptr_t)targets;
}

static inline const JfgButterflyTexEntry *jfgButterflyTexTable(void) {
    const void *raw = &gMod080_butterflyinit_data_1;
    return raw;
}

static inline const Vec3s *jfgButterflyWingTable(void) {
    const void *raw = &gMod080_butterflyinit_data_2;
    return raw;
}

static inline s32 jfgAmmoPlayersWord(JfgAmmoPlayerObj **players) {
    return (s32)(intptr_t)players;
}

static inline JfgAmmoPlayerObj *jfgAmmoPlayerFromHandle(s32 player_handle) {
    OpaquePtr raw = (OpaquePtr)(intptr_t)player_handle;
    return raw;
}

static inline BytePtr jfgAmmoPlayerStateAsBytes(JfgAmmoPlayerState *state) {
    OpaquePtr raw = state;
    return raw;
}

static inline f32 *jfgBuoyObjHandleAsF32Ptr(s32 obj_handle) {
    OpaquePtr raw = (OpaquePtr)(intptr_t)obj_handle;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B06_H */
