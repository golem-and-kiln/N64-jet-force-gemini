#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B04_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B04_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/ai/mod_ai_12_ops.c (chest control & reward helpers)
 *   - src/game/modules/ai/mod_ai_13.c (smallcluster, cutcamera, damagecrate)
 */

/* -------------------------------------------------------------------------- */
/* Common AI / object constants                                               */
/* -------------------------------------------------------------------------- */

#define JFG_JOY_BTN_ACTION_OPEN        0x8000U
#define JFG_JOY_BTN_CHEST_SKIP         0xD000U

#define JFG_PAUSE_LOCK_FRAMES          0x0A
#define JFG_CHEST_MIN_PLAYER_HP        0x0100
#define JFG_CHEST_MAX_PLAYER_YAW_DIFF  0x6000
#define JFG_CHEST_TURN_RATE_SHIFT      6
#define JFG_CHEST_SPARKLE_OBJ_TYPE     0xC3
#define JFG_CHEST_SPARKLE_MAX_TICKS    0x80
#define JFG_CHEST_HINT_ALREADY_OWNED   0x2A
#define JFG_CHEST_DITTY_REWARD         0x0F
#define JFG_CHEST_SFX_OPEN             0xF2
#define JFG_CHEST_SFX_CLOSE            0xF4
#define JFG_CHEST_SFX_CREAK_1          0x200
#define JFG_CHEST_SFX_CREAK_2          0x201
#define JFG_CHEST_SFX_CREAK_3          0x202
#define JFG_CHEST_ANIM_OPEN_RATE       (1.0f / 120.0f)
#define JFG_CHEST_ANIM_CLOSE_RATE      (-1.0f / 60.0f)
#define JFG_CHEST_LIGHT_BLINK_MASK     0x20

#define JFG_CLUSTER_POLY_COLLIDE_MASK  ((s32)0xCE002000U)
#define JFG_CLUSTER_POLY_HEIGHT_MASK   0x2000
#define JFG_CLUSTER_FLAG_GROUNDED      0x01U
#define JFG_CLUSTER_FLAG_FALLING       0x02U
#define JFG_CLUSTER_HIT_FULL           0x800
#define JFG_CLUSTER_CHILD_OBJ_TYPE     0x139
#define JFG_CLUSTER_SFX_BOUNCE         0x9E
#define JFG_CLUSTER_SFX_EXPLODE        0x96
#define JFG_CLUSTER_ANIM_GROUND_RATE   (-0.0167f)
#define JFG_CLUSTER_ANIM_AIR_RATE      0.0334f

#define JFG_CUTCAM_OBJ_TYPE            0x64
#define JFG_CUTCAM_RAIN_MODULE_ID      5
#define JFG_CUTCAM_PITCH_FLIP          0x8000

#define JFG_CRATE_TYPE_716             716
#define JFG_CRATE_TYPE_734             734
#define JFG_CRATE_TYPE_735             735
#define JFG_CRATE_HIT_SOLID_MASK       0xFFFEU
#define JFG_CRATE_HEIGHT_MASK          0x800

/* Chest interaction state machine (JfgChestState.status). */
typedef enum JfgChestStatus {
    JFG_CHEST_STATUS_CLOSED   = 0,
    JFG_CHEST_STATUS_APPROACH = 1,
    JFG_CHEST_STATUS_OPENING  = 2,
    JFG_CHEST_STATUS_DISPLAY  = 3,
    JFG_CHEST_STATUS_CLOSING  = 4,
    JFG_CHEST_STATUS_OPENED   = 5
} JfgChestStatus;

/* -------------------------------------------------------------------------- */
/* Shared hitbox, texture animation, and save-character slices                */
/* -------------------------------------------------------------------------- */

typedef struct JfgAiHitbox {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 hit_value;                  /* 0x06 */
    u8 reserved_08[0x02];           /* 0x08..0x09 */
    u16 flags;                      /* 0x0A */
} JfgAiHitbox;

STATIC_ASSERT(offsetof(JfgAiHitbox, hit_value) == 0x06, "JfgAiHitbox.hit_value offset mismatch");
STATIC_ASSERT(offsetof(JfgAiHitbox, flags) == 0x0A, "JfgAiHitbox.flags offset mismatch");

typedef struct JfgAiTexData {
    u8 reserved_00[0x16];           /* 0x00..0x15 */
    s16 frame_step;                 /* 0x16 */
} JfgAiTexData;

STATIC_ASSERT(offsetof(JfgAiTexData, frame_step) == 0x16, "JfgAiTexData.frame_step offset mismatch");

typedef struct JfgAiModelTexEntry {
    JfgAiTexData *tex;              /* 0x00 */
    s32 reserved_04;                /* 0x04 */
} JfgAiModelTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAiModelTexEntry) == 0x08, "JfgAiModelTexEntry must be 8 bytes");
#endif

typedef struct JfgAiModelData {
    u8 reserved_00[0x18];           /* 0x00..0x17 */
    JfgAiModelTexEntry *tex_entries;/* 0x18 */
    u8 reserved_1C[0x10];           /* 0x1C..0x2B */
    u8 anim_tex_count;              /* 0x2C */
} JfgAiModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiModelData, tex_entries) == 0x18, "JfgAiModelData.tex_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgAiModelData, anim_tex_count) == 0x2C, "JfgAiModelData.anim_tex_count offset mismatch");
#endif

typedef struct JfgAiModelTexSlot {
    s16 frame_a;                    /* 0x00 */
    s16 frame_b;                    /* 0x02 */
    s32 flags_and_tex_idx;          /* 0x04 */
} JfgAiModelTexSlot;

STATIC_ASSERT(sizeof(JfgAiModelTexSlot) == 0x08, "JfgAiModelTexSlot must be 8 bytes");

typedef struct JfgAiModelInst {
    JfgAiModelData *model_data;     /* 0x00 */
    u8 reserved_04[0x06];           /* 0x04..0x09 */
    s8 anim_dirty;                  /* 0x0A */
    s8 active_buf_idx;              /* 0x0B */
    u8 reserved_0C[0x68];           /* 0x0C..0x73 */
    JfgAiModelTexSlot *tex_slots;   /* 0x74 */
    s16 *tex_frame_ptrs[2];         /* 0x78..0x7F */
} JfgAiModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiModelInst, anim_dirty) == 0x0A, "JfgAiModelInst.anim_dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgAiModelInst, active_buf_idx) == 0x0B, "JfgAiModelInst.active_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAiModelInst, tex_slots) == 0x74, "JfgAiModelInst.tex_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgAiModelInst, tex_frame_ptrs) == 0x78, "JfgAiModelInst.tex_frame_ptrs offset mismatch");
#endif

typedef struct JfgAiSaveChar {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u16 weapon_mask;                /* 0x0A */
    u8 reserved_0C[0x08];           /* 0x0C..0x13 */
    s16 weapon_ammo[16];            /* 0x14..0x33 */
    s16 weapon_max_ammo[16];        /* 0x34..0x53 */
    u8 weapon_flags[16];            /* 0x54..0x63 */
    u8 reserved_64[0x0B];           /* 0x64..0x6E */
    u8 weapon_count;                /* 0x6F */
} JfgAiSaveChar;

STATIC_ASSERT(offsetof(JfgAiSaveChar, weapon_mask) == 0x0A, "JfgAiSaveChar.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgAiSaveChar, weapon_ammo) == 0x14, "JfgAiSaveChar.weapon_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgAiSaveChar, weapon_max_ammo) == 0x34, "JfgAiSaveChar.weapon_max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgAiSaveChar, weapon_flags) == 0x54, "JfgAiSaveChar.weapon_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgAiSaveChar, weapon_count) == 0x6F, "JfgAiSaveChar.weapon_count offset mismatch");

typedef struct JfgAiWeaponDef {
    u8 reserved_00[0x03];           /* 0x00..0x02 */
    u8 slot_flag;                   /* 0x03 */
    u8 reserved_04[0x20];           /* 0x04..0x23 */
    s16 initial_max_ammo;           /* 0x24 */
    u8 reserved_26[0x02];           /* 0x26..0x27 */
    s16 initial_ammo;               /* 0x28 */
} JfgAiWeaponDef;

STATIC_ASSERT(offsetof(JfgAiWeaponDef, slot_flag) == 0x03, "JfgAiWeaponDef.slot_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgAiWeaponDef, initial_max_ammo) == 0x24, "JfgAiWeaponDef.initial_max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgAiWeaponDef, initial_ammo) == 0x28, "JfgAiWeaponDef.initial_ammo offset mismatch");

/* -------------------------------------------------------------------------- */
/* Player state and object slices                                             */
/* -------------------------------------------------------------------------- */

typedef struct JfgAiPlayerState {
    s8 player_idx;                  /* 0x00 */
    s8 char_id;                     /* 0x01 */
    u8 reserved_02[0x11A];          /* 0x02..0x11B */
    s16 target_yaw;                 /* 0x11C */
    u8 reserved_11E[0xDC];          /* 0x11E..0x1F9 */
    s8 chest_open_state;            /* 0x1FA */
    u8 reserved_1FB[0x36D];         /* 0x1FB..0x567 */
    u8 busy_flag;                   /* 0x568 */
    u8 reserved_569[0x57];          /* 0x569..0x5BF */
    OpaquePtr cutcamera_obj;        /* 0x5C0 */
    s16 freeze_timer;               /* 0x5C8 */
} JfgAiPlayerState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiPlayerState, char_id) == 0x01, "JfgAiPlayerState.char_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerState, target_yaw) == 0x11C, "JfgAiPlayerState.target_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerState, chest_open_state) == 0x1FA, "JfgAiPlayerState.chest_open_state offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerState, busy_flag) == 0x568, "JfgAiPlayerState.busy_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerState, cutcamera_obj) == 0x5C0, "JfgAiPlayerState.cutcamera_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerState, freeze_timer) == 0x5C8, "JfgAiPlayerState.freeze_timer offset mismatch");
#endif

typedef struct JfgAiPlayerObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x34];           /* 0x18..0x4B */
    JfgAiHitbox *hitbox;            /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    JfgAiPlayerState *state;        /* 0x68 */
} JfgAiPlayerObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiPlayerObject, pos) == 0x0C, "JfgAiPlayerObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerObject, hitbox) == 0x4C, "JfgAiPlayerObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgAiPlayerObject, state) == 0x68, "JfgAiPlayerObject.state offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Chest structs (mod_ai_12_ops.c)                                            */
/* -------------------------------------------------------------------------- */

typedef struct Wave7ModsAiJfgChestState {
    s32 light_timer;                /* 0x00 */
    u8 status;                      /* 0x04 */
    u8 item_type;                   /* 0x05 */
    s16 anim_mode;                  /* 0x06 */
    f32 anim_speed;                 /* 0x08 */
    f32 start_y;                    /* 0x0C */
    Vec3f interact_offset;          /* 0x10..0x1B */
    f32 interact_radius;            /* 0x1C */
    f32 interact_max_dy;            /* 0x20 */
} Wave7ModsAiJfgChestState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgChestState, status) == 0x04, "JfgChestState.status offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgChestState, item_type) == 0x05, "JfgChestState.item_type offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgChestState, interact_offset) == 0x10, "JfgChestState.interact_offset offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgChestState, interact_radius) == 0x1C, "JfgChestState.interact_radius offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgChestState, interact_max_dy) == 0x20, "JfgChestState.interact_max_dy offset mismatch");

typedef struct JfgChestSparkleState {
    u8 reserved_00[0xA8];           /* 0x00..0xA7 */
    f32 radius_a;                   /* 0xA8 */
    u8 reserved_AC[0x08];           /* 0xAC..0xB3 */
    f32 radius_b;                   /* 0xB4 */
    u8 reserved_B8[0x13];           /* 0xB8..0xCA */
    s8 alpha;                       /* 0xCB */
} JfgChestSparkleState;

STATIC_ASSERT(offsetof(JfgChestSparkleState, radius_a) == 0xA8, "JfgChestSparkleState.radius_a offset mismatch");
STATIC_ASSERT(offsetof(JfgChestSparkleState, radius_b) == 0xB4, "JfgChestSparkleState.radius_b offset mismatch");
STATIC_ASSERT(offsetof(JfgChestSparkleState, alpha) == 0xCB, "JfgChestSparkleState.alpha offset mismatch");

typedef struct JfgChestSparkleObject {
    u8 reserved_00[0x3C];           /* 0x00..0x3B */
    s32 owner_or_param;             /* 0x3C */
    u8 reserved_40[0x28];           /* 0x40..0x67 */
    JfgChestSparkleState *state;    /* 0x68 */
    u8 reserved_6C[0x1C];           /* 0x6C..0x87 */
    s32 active_flag;                /* 0x88 */
} JfgChestSparkleObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgChestSparkleObject, owner_or_param) == 0x3C, "JfgChestSparkleObject.owner_or_param offset mismatch");
STATIC_ASSERT(offsetof(JfgChestSparkleObject, state) == 0x68, "JfgChestSparkleObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgChestSparkleObject, active_flag) == 0x88, "JfgChestSparkleObject.active_flag offset mismatch");
#endif

typedef struct JfgChestFxSetup {
    s16 type_id;                    /* 0x00 */
    s16 reserved_02;                /* 0x02 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 radius_xz;                  /* 0x0A */
    s16 radius_y;                   /* 0x0C */
    s16 param_0E;                   /* 0x0E */
    s16 param_10;                   /* 0x10 */
    s16 count_12;                   /* 0x12 */
    s8 param_14;                    /* 0x14 */
    s8 param_15;                    /* 0x15 */
    s8 param_16;                    /* 0x16 */
    s8 color_r;                     /* 0x17 */
    s8 color_g;                     /* 0x18 */
    s8 color_b;                     /* 0x19 */
    s16 param_1A;                   /* 0x1A */
    s8 scale_1C;                    /* 0x1C */
    s8 scale_1D;                    /* 0x1D */
    s8 param_1E;                    /* 0x1E */
    s8 param_1F;                    /* 0x1F */
    s16 param_20;                   /* 0x20 */
    s16 rot_x;                      /* 0x22 */
} JfgChestFxSetup;

STATIC_ASSERT(sizeof(JfgChestFxSetup) == 0x24, "JfgChestFxSetup must be 36 bytes");
STATIC_ASSERT(offsetof(JfgChestFxSetup, pos_x) == 0x04, "JfgChestFxSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgChestFxSetup, radius_y) == 0x0C, "JfgChestFxSetup.radius_y offset mismatch");
STATIC_ASSERT(offsetof(JfgChestFxSetup, color_g) == 0x18, "JfgChestFxSetup.color_g offset mismatch");
STATIC_ASSERT(offsetof(JfgChestFxSetup, rot_x) == 0x22, "JfgChestFxSetup.rot_x offset mismatch");

typedef struct JfgChestLightSlot {
    OpaquePtr light_ptr;            /* 0x00 */
} JfgChestLightSlot;

typedef struct JfgChestObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x10];           /* 0x18..0x27 */
    f32 anim_frame;                 /* 0x28 */
    u8 reserved_2C[0x0E];           /* 0x2C..0x39 */
    s8 model_slot;                  /* 0x3A */
    u8 reserved_3B[0x2D];           /* 0x3B..0x67 */
    Wave7ModsAiJfgChestState *state;           /* 0x68 */
    JfgAiModelInst **models;        /* 0x6C */
    u8 reserved_70[0x04];           /* 0x70..0x73 */
    JfgChestLightSlot *lights;      /* 0x74 */
    u8 reserved_78[0x10];           /* 0x78..0x87 */
    JfgChestSparkleObject *sparkle; /* 0x88 */
    s32 sparkle_timer;              /* 0x8C */
} JfgChestObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgChestObject, anim_frame) == 0x28, "JfgChestObject.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObject, model_slot) == 0x3A, "JfgChestObject.model_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObject, state) == 0x68, "JfgChestObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObject, models) == 0x6C, "JfgChestObject.models offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObject, lights) == 0x74, "JfgChestObject.lights offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObject, sparkle) == 0x88, "JfgChestObject.sparkle offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObject, sparkle_timer) == 0x8C, "JfgChestObject.sparkle_timer offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Smallcluster, cutcamera, and damagecrate structs (mod_ai_13.c)             */
/* -------------------------------------------------------------------------- */

typedef struct JfgClusterChildSetup {
    s16 type_id;                    /* 0x00 */
    s16 reserved_02;                /* 0x02 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 rot_x;                      /* 0x0A */
    s16 rot_y;                      /* 0x0C */
    s16 param_0E;                   /* 0x0E */
    f32 speed_y;                    /* 0x10 */
    f32 speed_xz;                   /* 0x14 */
    f32 scale;                      /* 0x18 */
    s8 param_1C;                    /* 0x1C */
    u8 reserved_1D[3];              /* 0x1D..0x1F */
    OpaquePtr owner;                /* 0x20 */
} JfgClusterChildSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgClusterChildSetup) == 0x24, "JfgClusterChildSetup must be 36 bytes");
STATIC_ASSERT(offsetof(JfgClusterChildSetup, speed_y) == 0x10, "JfgClusterChildSetup.speed_y offset mismatch");
STATIC_ASSERT(offsetof(JfgClusterChildSetup, param_1C) == 0x1C, "JfgClusterChildSetup.param_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgClusterChildSetup, owner) == 0x20, "JfgClusterChildSetup.owner offset mismatch");
#endif

typedef struct JfgClusterOwnerObj {
    u8 reserved_00[0x48];           /* 0x00..0x47 */
    s16 obj_type;                   /* 0x48 */
} JfgClusterOwnerObj;

STATIC_ASSERT(offsetof(JfgClusterOwnerObj, obj_type) == 0x48, "JfgClusterOwnerObj.obj_type offset mismatch");

typedef struct JfgSmallClusterObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    f32 vel_x;                      /* 0x1C */
    f32 vel_y;                      /* 0x20 */
    f32 vel_z;                      /* 0x24 */
    u8 reserved_28[0x24];           /* 0x28..0x4B */
    JfgAiHitbox *hitbox;            /* 0x4C */
    u8 reserved_50[0x34];           /* 0x50..0x83 */
    s32 runtime_flags;              /* 0x84 */
    u8 cluster_flags;               /* 0x88 */
    u8 spin_phase;                  /* 0x89 */
    s16 lifetime_timer;             /* 0x8A */
    JfgClusterOwnerObj *owner_obj;  /* 0x8C */
} JfgSmallClusterObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmallClusterObject, vel_z) == 0x24, "JfgSmallClusterObject.vel_z offset mismatch");
STATIC_ASSERT(offsetof(JfgSmallClusterObject, hitbox) == 0x4C, "JfgSmallClusterObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgSmallClusterObject, runtime_flags) == 0x84, "JfgSmallClusterObject.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgSmallClusterObject, cluster_flags) == 0x88, "JfgSmallClusterObject.cluster_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgSmallClusterObject, lifetime_timer) == 0x8A, "JfgSmallClusterObject.lifetime_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSmallClusterObject, owner_obj) == 0x8C, "JfgSmallClusterObject.owner_obj offset mismatch");
#endif

typedef struct JfgCutcameraState {
    Vec3f saved_cam_pos;            /* 0x00..0x0B */
    s16 saved_rot_z;                /* 0x0C */
    s16 saved_rot_y;                /* 0x0E */
    s16 saved_rot_x;                /* 0x10 */
    s16 remaining_time;             /* 0x12 */
    s16 duration;                   /* 0x14 */
    u8 cam_saved_flag;              /* 0x16 */
    u8 camera_id;                   /* 0x17 */
} JfgCutcameraState;

STATIC_ASSERT(sizeof(JfgCutcameraState) == 0x18, "JfgCutcameraState must be 24 bytes");
STATIC_ASSERT(offsetof(JfgCutcameraState, saved_rot_z) == 0x0C, "JfgCutcameraState.saved_rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgCutcameraState, remaining_time) == 0x12, "JfgCutcameraState.remaining_time offset mismatch");
STATIC_ASSERT(offsetof(JfgCutcameraState, cam_saved_flag) == 0x16, "JfgCutcameraState.cam_saved_flag offset mismatch");

typedef struct JfgCutcameraSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    s16 rot_z;                      /* 0x0A */
    s16 rot_y;                      /* 0x0C */
    s16 rot_x;                      /* 0x0E */
    s16 duration;                   /* 0x10 */
    u8 camera_id;                   /* 0x12 */
} JfgCutcameraSetup;

STATIC_ASSERT(offsetof(JfgCutcameraSetup, rot_z) == 0x0A, "JfgCutcameraSetup.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgCutcameraSetup, duration) == 0x10, "JfgCutcameraSetup.duration offset mismatch");
STATIC_ASSERT(offsetof(JfgCutcameraSetup, camera_id) == 0x12, "JfgCutcameraSetup.camera_id offset mismatch");

typedef struct JfgCutcameraObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x30];           /* 0x18..0x47 */
    s16 obj_type;                   /* 0x48 */
    u8 reserved_4A[0x1E];           /* 0x4A..0x67 */
    JfgCutcameraState *state;       /* 0x68 */
} JfgCutcameraObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCutcameraObject, pos) == 0x0C, "JfgCutcameraObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCutcameraObject, obj_type) == 0x48, "JfgCutcameraObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgCutcameraObject, state) == 0x68, "JfgCutcameraObject.state offset mismatch");
#endif

typedef struct JfgCutcameraEntry {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x34];           /* 0x18..0x4B */
} JfgCutcameraEntry;

STATIC_ASSERT(sizeof(JfgCutcameraEntry) == 0x4C, "JfgCutcameraEntry must be 76 bytes");
STATIC_ASSERT(offsetof(JfgCutcameraEntry, pos) == 0x0C, "JfgCutcameraEntry.pos offset mismatch");

typedef struct JfgDamageCrateTypeInfo {
    u8 reserved_00[0x1C];           /* 0x00..0x1B */
    s16 health;                     /* 0x1C */
} JfgDamageCrateTypeInfo;

STATIC_ASSERT(offsetof(JfgDamageCrateTypeInfo, health) == 0x1C, "JfgDamageCrateTypeInfo.health offset mismatch");

typedef struct JfgDamageCrateDef {
    f32 base_scale;                 /* 0x00 */
    u8 reserved_04[0x1B];           /* 0x04..0x1E */
    s8 model_slot_count;            /* 0x1F */
    u8 reserved_20[0x34];           /* 0x20..0x53 */
    f32 base_height;                /* 0x54 */
} JfgDamageCrateDef;

STATIC_ASSERT(offsetof(JfgDamageCrateDef, model_slot_count) == 0x1F, "JfgDamageCrateDef.model_slot_count offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateDef, base_height) == 0x54, "JfgDamageCrateDef.base_height offset mismatch");

typedef struct JfgDamageCrateSetup {
    s16 obj_type;                   /* 0x00 */
    u8 reserved_02[0x09];           /* 0x02..0x0A */
    u8 scale_byte;                  /* 0x0B */
    u8 yaw_byte;                    /* 0x0C */
} JfgDamageCrateSetup;

STATIC_ASSERT(offsetof(JfgDamageCrateSetup, scale_byte) == 0x0B, "JfgDamageCrateSetup.scale_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateSetup, yaw_byte) == 0x0C, "JfgDamageCrateSetup.yaw_byte offset mismatch");

typedef struct JfgDamageCrateState {
    s16 health;                     /* 0x00 */
    s8 bounce_timer;                /* 0x02 */
    s8 hit_flash_timer;             /* 0x03 */
    s32 trigger_bits;               /* 0x04 */
    s8 supported_flag;              /* 0x08 */
    s8 on_ground;                   /* 0x09 */
    s8 fall_state;                  /* 0x0A */
    s8 wobble_flag;                 /* 0x0B */
    f32 ground_y;                   /* 0x0C */
    f32 base_height;                /* 0x10 */
    OpaquePtr support_obj;          /* 0x14 */
    s32 level_obj_id;               /* 0x18 */
} JfgDamageCrateState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDamageCrateState, ground_y) == 0x0C, "JfgDamageCrateState.ground_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateState, base_height) == 0x10, "JfgDamageCrateState.base_height offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateState, level_obj_id) == 0x18, "JfgDamageCrateState.level_obj_id offset mismatch");
#endif

typedef struct JfgDamageCrateObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x08];           /* 0x18..0x1F */
    f32 vel_y;                      /* 0x20 */
    u8 reserved_24[0x16];           /* 0x24..0x39 */
    s8 model_slot;                  /* 0x3A */
    u8 reserved_3B[0x05];           /* 0x3B..0x3F */
    JfgDamageCrateDef *def;         /* 0x40 */
    u8 reserved_44[0x08];           /* 0x44..0x4B */
    JfgAiHitbox *hitbox;            /* 0x4C */
    f32 *height_out_ptr;            /* 0x50 */
    u8 reserved_54[0x14];           /* 0x54..0x67 */
    JfgDamageCrateState *state;     /* 0x68 */
    u8 reserved_6C[0x1C];           /* 0x6C..0x87 */
    s32 damage_accum;               /* 0x88 */
} JfgDamageCrateObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDamageCrateObject, vel_y) == 0x20, "JfgDamageCrateObject.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObject, model_slot) == 0x3A, "JfgDamageCrateObject.model_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObject, def) == 0x40, "JfgDamageCrateObject.def offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObject, hitbox) == 0x4C, "JfgDamageCrateObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObject, height_out_ptr) == 0x50, "JfgDamageCrateObject.height_out_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObject, state) == 0x68, "JfgDamageCrateObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObject, damage_accum) == 0x88, "JfgDamageCrateObject.damage_accum offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Zero-cast ABI adapters                                                     */
/* -------------------------------------------------------------------------- */

static inline JfgAiPlayerObject *jfgAiGetPlayerObject(s32 player_no) {
    return (JfgAiPlayerObject *)(uintptr_t)(u32)objGetPlayerNo(player_no);
}

static inline JfgChestSparkleObject *jfgAiSetupChestFx(JfgChestFxSetup *setup) {
    return (JfgChestSparkleObject *)(void *)objSetupObject((s16 *)setup, 1);
}

static inline OpaquePtr jfgAiSetupClusterChild(JfgClusterChildSetup *setup) {
    return (OpaquePtr)objSetupObject((s16 *)setup, 1);
}

static inline void jfgAiSetSpawnedOwnerZero(OpaquePtr obj_raw) {
    JfgChestSparkleObject *obj = (JfgChestSparkleObject *)obj_raw;
    obj->owner_or_param = 0;
}

static inline void jfgAiGenAnimMatrices(
    JfgAiModelInst *model_inst,
    JfgAiModelData *model_data,
    JfgChestObject *chest,
    f32 scale,
    f32 weight
) {
    modGenAnimMatrices((BytePtr)model_inst, model_data, chest, scale, weight);
}

/* TODO: game_api.h truncates mainPlayerHas(player_idx, char_id, item_id) to (item_id). */
static inline s32 jfgAiPlayerHasItem(s32 player_idx, s32 char_id, s32 item_id) {
    (void)player_idx;
    (void)char_id;
    return mainPlayerHas(item_id);
}

/* TODO: game_api.h omits player_idx ($a0) on mainPlayerCollected(player_idx, char_id, item_id). */
static inline void jfgAiPlayerCollectedItem(s32 player_idx, s32 char_id, s32 item_id) {
    (void)player_idx;
    mainPlayerCollected(char_id, item_id);
}

static inline void jfgAiPlaySndXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, handle_out);
}

static inline s32 jfgAiTrackGetIntersect(
    OpaquePtr obj_raw,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 radius,
    u16 flags,
    OpaquePtr hit_out
) {
    return trackGetIntersect((s32)(intptr_t)obj_raw, start_pos, end_pos, radius, flags, hit_out);
}

static inline s32 jfgAiClusterOwnerToS32(JfgClusterOwnerObj *owner) {
    return (s32)(intptr_t)owner;
}

static inline JfgCutcameraObject **jfgAiGetObjList(s32 *start_idx, s32 *end_idx) {
    return (JfgCutcameraObject **)(void *)objGetObjList(start_idx, end_idx);
}

static inline JfgCutcameraEntry *jfgAiGetCamList(void) {
    return (JfgCutcameraEntry *)(void *)camGetListPtr();
}

static inline Vec3f *jfgAiS32PtrToVec3f(s32 *ptr) {
    return (Vec3f *)(void *)ptr;
}

static inline void jfgAiInitCrateHitbox(
    JfgDamageCrateObject *crate,
    s16 health,
    s8 shape,
    s8 group,
    s16 rx,
    s16 ry,
    s16 rz,
    f32 rad_x,
    f32 rad_y,
    f32 scale_x,
    f32 scale_y,
    u16 flags
) {
    hitInitObjectHit((f32 *)(void *)crate, health, shape, group, rx, ry, rz, rad_x, rad_y, scale_x, scale_y, flags);
}

static inline s32 jfgAiTrackGetHeights(f32 x, f32 z, s32 mask, f32 ***heights_out) {
    BytePtr raw_out = NULL;
    s32 count = trackGetHeights(x, z, mask, &raw_out);
    *heights_out = (f32 **)(void *)raw_out;
    return count;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B04_H */
