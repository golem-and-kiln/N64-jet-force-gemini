#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B13_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B13_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_17_ops.c and
 * src/game/modules/objects/mod_objects_18.c (batch wave8_mods_objects_b13).
 */

/* Shiruken control constants. */
#define JFG_SHIRUKEN_CTRL_HEALTH        0xA00
#define JFG_SHIRUKEN_SPIN_STEP          0x1D6B
#define JFG_SHIRUKEN_OBJ_BRIDGE         0x37
#define JFG_SHIRUKEN_OBJ_BREAKABLE      0x4E
#define JFG_SHIRUKEN_OBJ_TARGET_57      0x57
#define JFG_SHIRUKEN_POLY_EXCLUDE_FLAGS ((s32)0xCE000000U)
#define JFG_SHIRUKEN_DEF_NO_STICK_MASK  0x8000U
#define JFG_SHIRUKEN_SURF_BOUNCE_MASK   0x0400U
#define JFG_SHIRUKEN_SURF_WATER_MASK    0x2000U
#define JFG_SHIRUKEN_SURF_TYPE_BOUNCE   3U
#define JFG_SHIRUKEN_FLAG_STUCK         0x01U
#define JFG_SHIRUKEN_FLAG_FIRST_HOMING  0x02U
#define JFG_SHIRUKEN_FLAG_RETURN_OWNER  0x04U
#define JFG_SHIRUKEN_FLAG_NO_HOMING     0x08U
#define JFG_SHIRUKEN_FLAG_TUMBLING      0x20U
#define JFG_SHIRUKEN_HIT_FLAG_ACTIVE    0x02U
#define JFG_SHIRUKEN_HOMING_SPEED       5.5f
#define JFG_SHIRUKEN_MIN_SPEED_XZ       4.0f
#define JFG_SHIRUKEN_MAX_YAW_STEP       0x5DC
#define JFG_SHIRUKEN_ROLL_SCALE         10
#define JFG_SHIRUKEN_OWNER_Y_SCALE      0.75f
#define JFG_SHIRUKEN_BOUNCE_XZ_SCALE    (-0.5f)
#define JFG_SHIRUKEN_BOUNCE_SPIN_MAX    5000
#define JFG_SHIRUKEN_WATER_SPIN_MAX     1000
#define JFG_SHIRUKEN_REBOUND_VEL_SCALE  3.0f
#define JFG_SHIRUKEN_SFX_STICK          0x9AU
#define JFG_SHIRUKEN_SFX_PRIORITY       4U

/* Spinlight constants. */
#define JFG_SPINLIGHT_OBJ_LIGHT_TYPE    3U
#define JFG_SPINLIGHT_LIGHT_FLAGS       0x61U
#define JFG_SPINLIGHT_CAM_LIGHT_FLAGS   0xC4U
#define JFG_SPINLIGHT_CAM_LIGHT_SIZE    0x50U
#define JFG_SPINLIGHT_CAM_SPRITE_ID     0x61

/* Totem pole constants. */
#define JFG_TOTEM_STATE_IDLE            0
#define JFG_TOTEM_STATE_ACTIVE          1
#define JFG_TOTEM_DITTY_ACTIVATE        0x1D
#define JFG_TOTEM_MSG_ACTIVATE          0x1BC
#define JFG_TOTEM_ANIM_RATE_BITS        0x3C8B4396U

/* Twinkle projectile constants. */
#define JFG_TWINKLE_HIT_SURFACE         1U
#define JFG_TWINKLE_HIT_FLOOR           2U
#define JFG_TWINKLE_FLOOR_PITCH_MAX     0x2000
#define JFG_TWINKLE_SURF_WATER_MASK     0x2000
#define JFG_TWINKLE_SURF_SKY_MASK       0x8000
#define JFG_TWINKLE_IMPACT_OBJ_TYPE     0xC0
#define JFG_TWINKLE_IMPACT_PARAM_02     0x10
#define JFG_TWINKLE_IMPACT_PARAM_0A     0x100
#define JFG_TWINKLE_IMPACT_SCALE        20.0f
#define JFG_TWINKLE_SFX_SPLASH          0x0DU
#define JFG_TWINKLE_SFX_EXPLODE         0x96U
#define JFG_TWINKLE_SFX_PRIORITY        4U
#define JFG_TWINKLE_LIGHT_RADIUS        500.0f
#define JFG_TWINKLE_LIGHT_INNER         300.0f

/* Twister projectile constants. */
#define JFG_TWISTER_LEVEL_COUNT         4
#define JFG_TWISTER_ALPHA_MAX           0xFFU
#define JFG_TWISTER_OBJ_PLAYER          1
#define JFG_TWISTER_SURF_WATER_MASK     0x2000
#define JFG_TWISTER_SURF_SKY_MASK       0x8000
#define JFG_TWISTER_SPRITE_FLAGS        0x0E
#define JFG_TWISTER_LIGHT_RADIUS        400.0f
#define JFG_TWISTER_LIGHT_INNER         250.0f
#define JFG_TWISTER_GFX_SETPRIMCOLOR    0xFA000000U
#define JFG_TWISTER_GFX_SETENVCOLOR     0xFB000000U

/* CIC6105 cart test 4 constants. */
#define JFG_CART_TEST4_ADDR_BASE        0xB0000A5CU
#define JFG_CART_TEST4_KSEG1_BIT        0xA0000000U
#define JFG_CART_TEST4_EXPECTED         0x1740FFF9

/* Real-time reflection constants. */
#define JFG_REFLECT_SURF_FLAG_MASK      0x20000000
#define JFG_REFLECT_MAX_SURFACES        15
#define JFG_REFLECT_MAX_OBJECTS         0x3C

/* Full-signature prototype for pointListRPY (game_api.h omits src/dst Vec3f pointers). */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* -------------------------------------------------------------------------- */
/* Shiruken & Spinlight structs                                               */
/* -------------------------------------------------------------------------- */

typedef struct JfgShirukenCollInfo {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    f32 radius;                 /* 0x0C */
    u8 flags_10;                /* 0x10 */
    u8 reserved_11[0x03];       /* 0x11..0x13 */
} JfgShirukenCollInfo;

STATIC_ASSERT(offsetof(JfgShirukenCollInfo, radius) == 0x0C, "JfgShirukenCollInfo.radius mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCollInfo, flags_10) == 0x10, "JfgShirukenCollInfo.flags_10 mismatch");

typedef struct JfgShirukenModelDef {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    u16 flags_14;               /* 0x14 */
    u8 reserved_16[0x09];       /* 0x16..0x1E */
    s8 max_lod;                 /* 0x1F */
    u8 reserved_20[0x30];       /* 0x20..0x4F */
    JfgShirukenCollInfo *coll_info; /* 0x50 */
} JfgShirukenModelDef;

STATIC_ASSERT(offsetof(JfgShirukenModelDef, flags_14) == 0x14, "JfgShirukenModelDef.flags_14 mismatch");
STATIC_ASSERT(offsetof(JfgShirukenModelDef, max_lod) == 0x1F, "JfgShirukenModelDef.max_lod mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenModelDef, coll_info) == 0x50, "JfgShirukenModelDef.coll_info mismatch");
#endif

typedef struct JfgShirukenHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
    u8 reserved_08[0x20];       /* 0x08..0x27 */
    f32 radius_y;               /* 0x28 */
} JfgShirukenHitbox;

STATIC_ASSERT(offsetof(JfgShirukenHitbox, health) == 0x06, "JfgShirukenHitbox.health mismatch");
STATIC_ASSERT(offsetof(JfgShirukenHitbox, radius_y) == 0x28, "JfgShirukenHitbox.radius_y mismatch");

typedef struct JfgShirukenCtrlHitFlags {
    u8 flags_00;                /* 0x00 */
} JfgShirukenCtrlHitFlags;

typedef struct JfgShirukenMtxState {
    Mtx44 inv_matrices[2];      /* 0x00..0x7F */
    Mtx44 fwd_matrices[2];      /* 0x80..0xFF */
    u8 reserved_100[0x2A];      /* 0x100..0x129 */
    s8 break_flag;              /* 0x12A */
    u8 mtx_idx;                 /* 0x12B */
    s16 active_flag;            /* 0x12C */
    u8 reserved_12E[0x02];      /* 0x12E..0x12F */
    s16 break_timer;            /* 0x130 */
} JfgShirukenMtxState;

STATIC_ASSERT(offsetof(JfgShirukenMtxState, fwd_matrices) == 0x80, "JfgShirukenMtxState.fwd_matrices mismatch");
STATIC_ASSERT(offsetof(JfgShirukenMtxState, break_flag) == 0x12A, "JfgShirukenMtxState.break_flag mismatch");
STATIC_ASSERT(offsetof(JfgShirukenMtxState, mtx_idx) == 0x12B, "JfgShirukenMtxState.mtx_idx mismatch");
STATIC_ASSERT(offsetof(JfgShirukenMtxState, active_flag) == 0x12C, "JfgShirukenMtxState.active_flag mismatch");
STATIC_ASSERT(offsetof(JfgShirukenMtxState, break_timer) == 0x130, "JfgShirukenMtxState.break_timer mismatch");

typedef struct JfgShirukenAttachedObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x28];       /* 0x18..0x3F */
    JfgShirukenModelDef *model_def; /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgShirukenHitbox *hitbox;  /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
#else
    u8 reserved_50[0x04];
#endif
    JfgShirukenMtxState *mtx_state; /* 0x5C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_60[0x28];       /* 0x60..0x87 */
#else
    u8 reserved_60[0x20];
#endif
    s32 health_or_state;        /* 0x88 */
} JfgShirukenAttachedObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenAttachedObj, model_def) == 0x40, "JfgShirukenAttachedObj.model_def mismatch");
STATIC_ASSERT(offsetof(JfgShirukenAttachedObj, obj_type) == 0x48, "JfgShirukenAttachedObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgShirukenAttachedObj, hitbox) == 0x4C, "JfgShirukenAttachedObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgShirukenAttachedObj, mtx_state) == 0x5C, "JfgShirukenAttachedObj.mtx_state mismatch");
STATIC_ASSERT(offsetof(JfgShirukenAttachedObj, health_or_state) == 0x88, "JfgShirukenAttachedObj.health_or_state mismatch");
#endif

typedef struct JfgShirukenCtrlState {
    OpaquePtr owner_obj;        /* 0x00 */
    OpaquePtr target_obj;       /* 0x04 */
    Vec3f prev_pos;             /* 0x08..0x13 */
    f32 steer_x;                /* 0x14 */
    f32 steer_y;                /* 0x18 */
    f32 steer_z;                /* 0x1C */
    f32 reserved_20;            /* 0x20 */
    f32 bank_abs;               /* 0x24 */
    f32 bank_prev;              /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_2C[0x04];       /* 0x2C..0x2F */
#endif
    JfgShirukenAttachedObj *attached_obj; /* 0x30 */
    Mtx44 rel_mtx;              /* 0x34..0x73 (row 3 at +0x64 is local_pos) */
    s16 reserved_74;            /* 0x74 */
    s16 prev_yaw;               /* 0x76 */
    s16 spin_yaw;               /* 0x78 */
    s16 spin_vx;                /* 0x7A */
    s16 spin_vy;                /* 0x7C */
    s16 spin_vz;                /* 0x7E */
    u16 lifetime;               /* 0x80 */
    u8 flags_82;                /* 0x82 */
    u8 reserved_83;             /* 0x83 */
    s32 age;                    /* 0x84 */
} JfgShirukenCtrlState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, prev_pos) == 0x08, "JfgShirukenCtrlState.prev_pos mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, steer_x) == 0x14, "JfgShirukenCtrlState.steer_x mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, attached_obj) == 0x30, "JfgShirukenCtrlState.attached_obj mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, rel_mtx) == 0x34, "JfgShirukenCtrlState.rel_mtx mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, prev_yaw) == 0x76, "JfgShirukenCtrlState.prev_yaw mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, spin_yaw) == 0x78, "JfgShirukenCtrlState.spin_yaw mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, lifetime) == 0x80, "JfgShirukenCtrlState.lifetime mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, flags_82) == 0x82, "JfgShirukenCtrlState.flags_82 mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlState, age) == 0x84, "JfgShirukenCtrlState.age mismatch");
#endif

typedef struct JfgShirukenCtrlObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x18];       /* 0x28..0x3F */
    JfgShirukenModelDef *model_def; /* 0x40 */
    u8 reserved_44[0x08];       /* 0x44..0x4B */
    JfgShirukenHitbox *hitbox;  /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_50[0x10];
#endif
    JfgShirukenCtrlState *state; /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x10];       /* 0x6C..0x7B */
#else
    u8 reserved_6C[0x08];
#endif
    JfgShirukenCtrlHitFlags *hit_flags; /* 0x7C */
    u8 reserved_80[0x04];       /* 0x80..0x83 */
    s32 part_trigger_flags;     /* 0x84 */
} JfgShirukenCtrlObj;

STATIC_ASSERT(offsetof(JfgShirukenCtrlObj, vel) == 0x1C, "JfgShirukenCtrlObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenCtrlObj, model_def) == 0x40, "JfgShirukenCtrlObj.model_def mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlObj, hitbox) == 0x4C, "JfgShirukenCtrlObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlObj, state) == 0x68, "JfgShirukenCtrlObj.state mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlObj, hit_flags) == 0x7C, "JfgShirukenCtrlObj.hit_flags mismatch");
STATIC_ASSERT(offsetof(JfgShirukenCtrlObj, part_trigger_flags) == 0x84, "JfgShirukenCtrlObj.part_trigger_flags mismatch");
#endif

typedef struct JfgShirukenTrackHit {
    JfgShirukenAttachedObj *hit_obj; /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    f32 pad_10;               /* 0x10 */
    f32 pad_14;               /* 0x14 */
    f32 pad_18;               /* 0x18 */
    f32 hit_dist;               /* 0x1C */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
} JfgShirukenTrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgShirukenTrackHit) == 0x28, "JfgShirukenTrackHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgShirukenTrackHit, normal) == 0x04, "JfgShirukenTrackHit.normal mismatch");
STATIC_ASSERT(offsetof(JfgShirukenTrackHit, surface_flags) == 0x20, "JfgShirukenTrackHit.surface_flags mismatch");
STATIC_ASSERT(offsetof(JfgShirukenTrackHit, surface_type) == 0x24, "JfgShirukenTrackHit.surface_type mismatch");
#endif

typedef struct JfgSpinlightInitParams {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 lod_param;               /* 0x0A */
    u8 rot_x_hi;                /* 0x0B */
    u8 rot_y_hi;                /* 0x0C */
    u8 r;                       /* 0x0D */
    u8 g;                       /* 0x0E */
    u8 b;                       /* 0x0F */
    u8 intensity;               /* 0x10 */
    u8 falloff_mode;            /* 0x11 */
    u8 obj_light_radius;        /* 0x12 */
    u8 cam_light_alpha;         /* 0x13 */
    u8 reserved_14;             /* 0x14 */
    u8 cam_light_dist;          /* 0x15 */
    u8 spread_x;                /* 0x16 */
    u8 spread_y;                /* 0x17 */
    u8 spin_mode;               /* 0x18 */
    u8 reserved_19;             /* 0x19 */
    s16 spin_period;            /* 0x1A */
} JfgSpinlightInitParams;

STATIC_ASSERT(offsetof(JfgSpinlightInitParams, lod_param) == 0x0A, "JfgSpinlightInitParams.lod_param mismatch");
STATIC_ASSERT(offsetof(JfgSpinlightInitParams, spin_mode) == 0x18, "JfgSpinlightInitParams.spin_mode mismatch");
STATIC_ASSERT(offsetof(JfgSpinlightInitParams, spin_period) == 0x1A, "JfgSpinlightInitParams.spin_period mismatch");

typedef struct Wave8ModsObjectsJfgSpinlightState {
    OpaquePtr obj_light;        /* 0x00 */
    s32 *cam_light;             /* 0x04 */
    u8 spin_mode;               /* 0x08 */
    s8 base_rot_x;              /* 0x09 */
    s8 base_rot_y;              /* 0x0A */
    s8 base_rot_z;              /* 0x0B */
    s16 timer;                  /* 0x0C */
    s16 spin_period;            /* 0x0E */
} Wave8ModsObjectsJfgSpinlightState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightState, cam_light) == 0x04, "JfgSpinlightState.cam_light mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightState, spin_mode) == 0x08, "JfgSpinlightState.spin_mode mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightState, timer) == 0x0C, "JfgSpinlightState.timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightState, spin_period) == 0x0E, "JfgSpinlightState.spin_period mismatch");
#endif

typedef struct Wave8ModsObjectsJfgSpinlightObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    u8 lod_idx;                 /* 0x3A */
    u8 reserved_3B[0x05];       /* 0x3B..0x3F */
    JfgShirukenModelDef *model_def; /* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    Wave8ModsObjectsJfgSpinlightState *state;   /* 0x68 */
} Wave8ModsObjectsJfgSpinlightObj;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightObj, lod_idx) == 0x3A, "JfgSpinlightObj.lod_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightObj, model_def) == 0x40, "JfgSpinlightObj.model_def mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSpinlightObj, state) == 0x68, "JfgSpinlightObj.state mismatch");
#endif

typedef struct JfgSpinlightObjLightDesc {
    u8 type;                    /* 0x00 */
    u8 falloff_mode;            /* 0x01 */
    u8 flags;                   /* 0x02 */
    s8 joint_idx;               /* 0x03 */
    u16 id;                     /* 0x04 */
    s16 offset_x;               /* 0x06 */
    s16 offset_y;               /* 0x08 */
    s16 offset_z;               /* 0x0A */
    u16 radius;                 /* 0x0C */
    u16 cylinder_height;        /* 0x0E */
    u8 r;                       /* 0x10 */
    u8 g;                       /* 0x11 */
    u8 b;                       /* 0x12 */
    u8 intensity;               /* 0x13 */
    s16 colour_cycle_id;        /* 0x14 */
    u8 spread_x;                /* 0x16 */
    u8 spread_y;                /* 0x17 */
} JfgSpinlightObjLightDesc;

STATIC_ASSERT(sizeof(JfgSpinlightObjLightDesc) == 0x18, "JfgSpinlightObjLightDesc must be 24 bytes");

typedef struct JfgSpinlightCamLightDesc {
    u8 flags;                   /* 0x00 */
    u8 size_byte;               /* 0x01 */
    s16 rot_x;                  /* 0x02 */
    s16 rot_y;                  /* 0x04 */
    s16 rot_z;                  /* 0x06 */
    Vec3f offset;               /* 0x08..0x13 */
    u8 r;                       /* 0x14 */
    u8 g;                       /* 0x15 */
    u8 b;                       /* 0x16 */
    u8 a;                       /* 0x17 */
    s16 sprite_id;              /* 0x18 */
    s16 vis_dist;               /* 0x1A */
    s16 flash_dist;             /* 0x1C */
    s8 joint_idx;               /* 0x1E */
    u8 init_visible;            /* 0x1F */
} JfgSpinlightCamLightDesc;

STATIC_ASSERT(sizeof(JfgSpinlightCamLightDesc) == 0x20, "JfgSpinlightCamLightDesc must be 32 bytes");

/* -------------------------------------------------------------------------- */
/* Totem Pole, Twinkle, Twister, Weather, and RealReflect structs             */
/* -------------------------------------------------------------------------- */

typedef struct JfgTotemState {
    u16 game_flag_id;           /* 0x00 */
    s8 mode;                    /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    f32 trigger_radius;         /* 0x04 */
    f32 min_y;                  /* 0x08 */
    f32 max_y;                  /* 0x0C */
} JfgTotemState;

STATIC_ASSERT(offsetof(JfgTotemState, mode) == 0x02, "JfgTotemState.mode mismatch");
STATIC_ASSERT(offsetof(JfgTotemState, trigger_radius) == 0x04, "JfgTotemState.trigger_radius mismatch");
STATIC_ASSERT(offsetof(JfgTotemState, max_y) == 0x0C, "JfgTotemState.max_y mismatch");

typedef struct JfgTotemPlayerObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    BytePtr state;              /* 0x68 */
} JfgTotemPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTotemPlayerObj, state) == 0x68, "JfgTotemPlayerObj.state mismatch");
#endif

typedef struct JfgTotemObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgTotemState *state;       /* 0x68 */
    OpaquePtr *model_insts;     /* 0x6C */
} JfgTotemObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTotemObj, state) == 0x68, "JfgTotemObj.state mismatch");
STATIC_ASSERT(offsetof(JfgTotemObj, model_insts) == 0x6C, "JfgTotemObj.model_insts mismatch");
#endif

typedef struct JfgTwinkleHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    Vec3f prev_pos;             /* 0x18..0x23 */
} JfgTwinkleHitbox;

STATIC_ASSERT(offsetof(JfgTwinkleHitbox, health) == 0x06, "JfgTwinkleHitbox.health mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleHitbox, pos) == 0x0C, "JfgTwinkleHitbox.pos mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleHitbox, prev_pos) == 0x18, "JfgTwinkleHitbox.prev_pos mismatch");

typedef struct JfgTwinkleInitParams {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 radius_param;            /* 0x0A */
    u8 lifetime_param;          /* 0x0B */
    s16 vel_x;                  /* 0x0C */
    s16 vel_y;                  /* 0x0E */
    s16 vel_z;                  /* 0x10 */
    s16 reserved_12;            /* 0x12 */
    OpaquePtr owner_obj;        /* 0x14 */
} JfgTwinkleInitParams;

STATIC_ASSERT(offsetof(JfgTwinkleInitParams, radius_param) == 0x0A, "JfgTwinkleInitParams.radius_param mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleInitParams, vel_x) == 0x0C, "JfgTwinkleInitParams.vel_x mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwinkleInitParams, owner_obj) == 0x14, "JfgTwinkleInitParams.owner_obj mismatch");
#endif

typedef struct JfgTwinkleState {
    Vec3f hit_pos;              /* 0x00..0x0B */
    s32 surface_flags;          /* 0x0C */
    OpaquePtr owner_obj;        /* 0x10 */
    s16 lifetime;               /* 0x14 */
    u8 hit_state;               /* 0x16 */
    u8 reserved_17;             /* 0x17 */
} JfgTwinkleState;

STATIC_ASSERT(offsetof(JfgTwinkleState, surface_flags) == 0x0C, "JfgTwinkleState.surface_flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwinkleState, lifetime) == 0x14, "JfgTwinkleState.lifetime mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleState, hit_state) == 0x16, "JfgTwinkleState.hit_state mismatch");
#endif

typedef struct JfgTwinkleObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x24];       /* 0x28..0x4B */
    JfgTwinkleHitbox *hitbox;   /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_50[0x10];
#endif
    JfgTwinkleState *state;     /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
#else
    u8 reserved_6C[0x10];
#endif
    s32 part_trigger_flags;     /* 0x84 */
    s32 initial_health;         /* 0x88 */
    OpaquePtr track_light;      /* 0x8C */
} JfgTwinkleObj;

STATIC_ASSERT(offsetof(JfgTwinkleObj, vel) == 0x1C, "JfgTwinkleObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwinkleObj, hitbox) == 0x4C, "JfgTwinkleObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleObj, state) == 0x68, "JfgTwinkleObj.state mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleObj, part_trigger_flags) == 0x84, "JfgTwinkleObj.part_trigger_flags mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleObj, initial_health) == 0x88, "JfgTwinkleObj.initial_health mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleObj, track_light) == 0x8C, "JfgTwinkleObj.track_light mismatch");
#endif

typedef struct JfgTwinkleImpactSetup {
    s16 type_id;                /* 0x00 */
    s8 param_02;                /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0A;               /* 0x0A */
    f32 scale;                  /* 0x0C */
} JfgTwinkleImpactSetup;

STATIC_ASSERT(sizeof(JfgTwinkleImpactSetup) == 0x10, "JfgTwinkleImpactSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTwinkleImpactSetup, param_02) == 0x02, "JfgTwinkleImpactSetup.param_02 mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleImpactSetup, pos_x) == 0x04, "JfgTwinkleImpactSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleImpactSetup, scale) == 0x0C, "JfgTwinkleImpactSetup.scale mismatch");

typedef struct JfgTwinkleSpawnedObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    OpaquePtr parent_def;       /* 0x3C */
} JfgTwinkleSpawnedObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwinkleSpawnedObj, parent_def) == 0x3C, "JfgTwinkleSpawnedObj.parent_def mismatch");
#endif

typedef struct JfgTwinkleRayHit {
    s32 hit_obj_word;           /* 0x00 */
    Vec3f hit_pos;              /* 0x04..0x0F */
    Vec3f normal;               /* 0x10..0x1B */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgTwinkleRayHit;

STATIC_ASSERT(sizeof(JfgTwinkleRayHit) == 0x2C, "JfgTwinkleRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgTwinkleRayHit, hit_pos) == 0x04, "JfgTwinkleRayHit.hit_pos mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleRayHit, normal) == 0x10, "JfgTwinkleRayHit.normal mismatch");
STATIC_ASSERT(offsetof(JfgTwinkleRayHit, surface_flags) == 0x24, "JfgTwinkleRayHit.surface_flags mismatch");

typedef struct JfgTwisterOwnerObj {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    s16 obj_type;               /* 0x48 */
} JfgTwisterOwnerObj;

STATIC_ASSERT(offsetof(JfgTwisterOwnerObj, obj_type) == 0x48, "JfgTwisterOwnerObj.obj_type mismatch");

typedef struct JfgTwisterInitParams {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 level_param;             /* 0x0A */
    u8 lifetime_param;          /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    f32 speed;                  /* 0x10 */
    JfgTwisterOwnerObj *owner_obj; /* 0x14 */
} JfgTwisterInitParams;

STATIC_ASSERT(offsetof(JfgTwisterInitParams, speed) == 0x10, "JfgTwisterInitParams.speed mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwisterInitParams, owner_obj) == 0x14, "JfgTwisterInitParams.owner_obj mismatch");
#endif

typedef struct JfgTwisterState {
    Vec3f hit_pos;              /* 0x00..0x0B */
    s32 surface_flags;          /* 0x0C */
    u8 hit_state;               /* 0x10 */
    u8 alpha_fade;              /* 0x11 */
    s16 lifetime;               /* 0x12 */
    f32 radius;                 /* 0x14 */
    JfgTwisterOwnerObj *owner_obj; /* 0x18 */
} JfgTwisterState;

STATIC_ASSERT(offsetof(JfgTwisterState, surface_flags) == 0x0C, "JfgTwisterState.surface_flags mismatch");
STATIC_ASSERT(offsetof(JfgTwisterState, hit_state) == 0x10, "JfgTwisterState.hit_state mismatch");
STATIC_ASSERT(offsetof(JfgTwisterState, alpha_fade) == 0x11, "JfgTwisterState.alpha_fade mismatch");
STATIC_ASSERT(offsetof(JfgTwisterState, lifetime) == 0x12, "JfgTwisterState.lifetime mismatch");
STATIC_ASSERT(offsetof(JfgTwisterState, radius) == 0x14, "JfgTwisterState.radius mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwisterState, owner_obj) == 0x18, "JfgTwisterState.owner_obj mismatch");
#endif

typedef struct JfgTwisterTrail {
    u8 reserved_00[0x1A];       /* 0x00..0x19 */
    s16 offset_x;               /* 0x1A */
    u8 reserved_1C[0x22];       /* 0x1C..0x3D */
    s16 neg_offset_x;           /* 0x3E */
} JfgTwisterTrail;

STATIC_ASSERT(offsetof(JfgTwisterTrail, offset_x) == 0x1A, "JfgTwisterTrail.offset_x mismatch");
STATIC_ASSERT(offsetof(JfgTwisterTrail, neg_offset_x) == 0x3E, "JfgTwisterTrail.neg_offset_x mismatch");

typedef struct JfgTwisterObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x24];       /* 0x28..0x4B */
    JfgTwinkleHitbox *hitbox;   /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];       /* 0x50..0x67 */
#else
    u8 reserved_50[0x10];
#endif
    JfgTwisterState *state;     /* 0x68 */
    s32 *model_inst_words;      /* 0x6C */
    JfgTwisterTrail *trail;     /* 0x70 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_74[0x10];       /* 0x74..0x83 */
#else
    u8 reserved_74[0x04];
#endif
    s32 part_trigger_flags;     /* 0x84 */
    s32 spin_phase;             /* 0x88 */
    OpaquePtr track_light;      /* 0x8C */
} JfgTwisterObj;

STATIC_ASSERT(offsetof(JfgTwisterObj, pos) == 0x0C, "JfgTwisterObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, vel) == 0x1C, "JfgTwisterObj.vel mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTwisterObj, hitbox) == 0x4C, "JfgTwisterObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, state) == 0x68, "JfgTwisterObj.state mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, model_inst_words) == 0x6C, "JfgTwisterObj.model_inst_words mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, trail) == 0x70, "JfgTwisterObj.trail mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, part_trigger_flags) == 0x84, "JfgTwisterObj.part_trigger_flags mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, spin_phase) == 0x88, "JfgTwisterObj.spin_phase mismatch");
STATIC_ASSERT(offsetof(JfgTwisterObj, track_light) == 0x8C, "JfgTwisterObj.track_light mismatch");
#endif

typedef struct JfgTwisterDrawSpriteObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} JfgTwisterDrawSpriteObj;

STATIC_ASSERT(offsetof(JfgTwisterDrawSpriteObj, scale) == 0x08, "JfgTwisterDrawSpriteObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgTwisterDrawSpriteObj, pos) == 0x0C, "JfgTwisterDrawSpriteObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgTwisterDrawSpriteObj, sprite_param) == 0x28, "JfgTwisterDrawSpriteObj.sprite_param mismatch");

typedef struct JfgTwisterColorOverride {
    u8 r0;
    u8 g0;
    u8 b0;
    u8 r1;
    u8 g1;
    u8 b1;
} JfgTwisterColorOverride;

STATIC_ASSERT(sizeof(JfgTwisterColorOverride) == 6, "JfgTwisterColorOverride must be 6 bytes");

typedef struct JfgWeatherInitParams {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 radius;                 /* 0x0A */
} JfgWeatherInitParams;

STATIC_ASSERT(offsetof(JfgWeatherInitParams, radius) == 0x0A, "JfgWeatherInitParams.radius mismatch");

typedef struct JfgWeatherDef {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    s16 vel_x;                  /* 0x0C */
    s16 vel_y;                  /* 0x0E */
    s16 vel_z;                  /* 0x10 */
    u8 density;                 /* 0x12 */
    u8 alpha;                   /* 0x13 */
    s16 duration;               /* 0x14 */
} JfgWeatherDef;

STATIC_ASSERT(offsetof(JfgWeatherDef, vel_x) == 0x0C, "JfgWeatherDef.vel_x mismatch");
STATIC_ASSERT(offsetof(JfgWeatherDef, density) == 0x12, "JfgWeatherDef.density mismatch");
STATIC_ASSERT(offsetof(JfgWeatherDef, duration) == 0x14, "JfgWeatherDef.duration mismatch");

typedef struct JfgWeatherObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    JfgWeatherDef *weather_def; /* 0x3C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_40[0x48];       /* 0x40..0x87 */
#else
    u8 reserved_40[0x44];
#endif
    f32 radius_sq;              /* 0x88 */
} JfgWeatherObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWeatherObj, weather_def) == 0x3C, "JfgWeatherObj.weather_def mismatch");
STATIC_ASSERT(offsetof(JfgWeatherObj, radius_sq) == 0x88, "JfgWeatherObj.radius_sq mismatch");
#endif

typedef struct JfgReflectTrackVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgReflectTrackVertex;

STATIC_ASSERT(sizeof(JfgReflectTrackVertex) == 0x0A, "JfgReflectTrackVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgReflectTrackVertex, y) == 0x02, "JfgReflectTrackVertex.y mismatch");

typedef struct JfgReflectTrackTri {
    u8 flags_00;                /* 0x00 */
    u8 vtx_idx_0;               /* 0x01 */
    u8 reserved_02[0x0E];       /* 0x02..0x0F */
} JfgReflectTrackTri;

STATIC_ASSERT(sizeof(JfgReflectTrackTri) == 0x10, "JfgReflectTrackTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgReflectTrackTri, vtx_idx_0) == 0x01, "JfgReflectTrackTri.vtx_idx_0 mismatch");

typedef struct JfgReflectTrackGroup {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 vtx_base;               /* 0x06 */
    s16 tri_start;              /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
    s32 flags;                  /* 0x0C */
} JfgReflectTrackGroup;

STATIC_ASSERT(sizeof(JfgReflectTrackGroup) == 0x10, "JfgReflectTrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgReflectTrackGroup, vtx_base) == 0x06, "JfgReflectTrackGroup.vtx_base mismatch");
STATIC_ASSERT(offsetof(JfgReflectTrackGroup, tri_start) == 0x08, "JfgReflectTrackGroup.tri_start mismatch");
STATIC_ASSERT(offsetof(JfgReflectTrackGroup, flags) == 0x0C, "JfgReflectTrackGroup.flags mismatch");

typedef struct JfgReflectTrackBlock {
    JfgReflectTrackVertex *vertices; /* 0x00 */
    JfgReflectTrackTri *tris;   /* 0x04 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    JfgReflectTrackGroup *groups; /* 0x0C */
    u8 reserved_10[0x18];       /* 0x10..0x27 */
    s16 group_count;            /* 0x28 */
    u8 reserved_2A[0x1E];       /* 0x2A..0x47 */
} JfgReflectTrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgReflectTrackBlock, tris) == 0x04, "JfgReflectTrackBlock.tris mismatch");
STATIC_ASSERT(offsetof(JfgReflectTrackBlock, groups) == 0x0C, "JfgReflectTrackBlock.groups mismatch");
STATIC_ASSERT(offsetof(JfgReflectTrackBlock, group_count) == 0x28, "JfgReflectTrackBlock.group_count mismatch");
STATIC_ASSERT(sizeof(JfgReflectTrackBlock) == 0x48, "JfgReflectTrackBlock must be 72 bytes");
#endif

typedef struct JfgReflectTrackHeader {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    JfgReflectTrackBlock *blocks; /* 0x04 */
    u8 reserved_08[0x12];       /* 0x08..0x19 */
    s16 block_count;            /* 0x1A */
} JfgReflectTrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgReflectTrackHeader, blocks) == 0x04, "JfgReflectTrackHeader.blocks mismatch");
STATIC_ASSERT(offsetof(JfgReflectTrackHeader, block_count) == 0x1A, "JfgReflectTrackHeader.block_count mismatch");
#endif

typedef struct JfgRealReflectObj {
    u8 reserved_00[0x92];       /* 0x00..0x91 */
    s8 defer_shadow;            /* 0x92 */
} JfgRealReflectObj;

STATIC_ASSERT(offsetof(JfgRealReflectObj, defer_shadow) == 0x92, "JfgRealReflectObj.defer_shadow mismatch");

typedef struct JfgRealReflectEntry {
    OpaquePtr obj;              /* 0x00 */
    f32 surface_y;              /* 0x04 */
} JfgRealReflectEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgRealReflectEntry) == 0x08, "JfgRealReflectEntry must be 8 bytes");
#endif

/* -------------------------------------------------------------------------- */
/* Zero-cast ABI adapters                                                     */
/* -------------------------------------------------------------------------- */

static inline s32 jfgMod13FloatBits(f32 value) {
    s32 bits = 0;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline f32 jfgMod13BitsToFloat(u32 bits) {
    f32 value = 0.0f;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static inline s32 jfgMod13PtrToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void jfgMod13PlaySndXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(sfx_id, jfgMod13FloatBits(x), y, jfgMod13FloatBits(z), flags, handle_out);
}

static inline s32 *jfgMod13MtxAsS32Ptr(Mtx44 *mtx) {
    void *raw = mtx;
    return raw;
}

static inline void jfgShirukenBridgeMoveWith(JfgShirukenCtrlObj *obj, JfgShirukenAttachedObj *attached, f32 *local_xyz) {
    u32 attached_u32 = (u32)(uintptr_t)attached;
    u32 in_x_u32 = (u32)(uintptr_t)&local_xyz[0];
    f32 attached_bits = 0.0f;
    f32 in_x_bits = 0.0f;
    void *in_z_void = &local_xyz[2];
    BytePtr *in_z_raw = in_z_void;

    memcpy(&attached_bits, &attached_u32, sizeof(attached_bits));
    memcpy(&in_x_bits, &in_x_u32, sizeof(in_x_bits));
    hitBridgeMoveWith(
        attached_bits,
        in_x_bits,
        &local_xyz[1],
        in_z_raw,
        &obj->xfm.pos.x,
        (s32)(intptr_t)&obj->xfm.pos.y,
        (s32)(intptr_t)&obj->xfm.pos.z
    );
}

static inline f32 *jfgSpinlightObjAsF32Ptr(Wave8ModsObjectsJfgSpinlightObj *obj) {
    void *raw = obj;
    return raw;
}

static inline JfgTotemPlayerObj *jfgTotemPlayerFromWord(s32 obj_word) {
    return (JfgTotemPlayerObj *)(uintptr_t)(u32)obj_word;
}

static inline f32 *jfgTwinkleObjAsF32Ptr(JfgTwinkleObj *obj) {
    void *raw = obj;
    return raw;
}

static inline JfgTwinkleSpawnedObj *jfgTwinkleSpawnedFromPtr(s32 *obj_words) {
    void *raw = obj_words;
    return raw;
}

static inline f32 *jfgTwisterObjAsF32Ptr(JfgTwisterObj *obj) {
    void *raw = obj;
    return raw;
}

static inline const f32 *jfgTwisterOrbitRadiusTable(void) {
    /* Table at 0x810FC2E4 immediately follows gMod131_twisterdraw_data_1 (0x810FC2E0). */
    const void *raw = &gMod131_twisterdraw_data_1 + 1;
    return raw;
}

static inline const f32 *jfgTwisterHitRadiusTable(void) {
    /* Table at 0x810FC2F4 follows the 4-entry orbit radius table at 0x810FC2E4. */
    const void *raw = &gMod131_twisterdraw_data_1 + 5;
    return raw;
}

static inline const JfgTwisterColorOverride *jfgTwisterColorTable(void) {
    const void *raw = &gMod131_twisterdraw_data_2;
    return raw;
}

static inline s32 *jfgMod13WordToS32Ptr(s32 word_addr) {
    return (s32 *)(uintptr_t)(u32)word_addr;
}

static inline BytePtr *jfgMod13WordToBytePtrPtr(s32 word_addr) {
    return (BytePtr *)(uintptr_t)(u32)word_addr;
}

static inline void jfgTwisterEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    void *raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor += sizeof(JfgGfxCommand);
}

static inline void jfgCartTest4PiWaitReady(void) {
    volatile u32 *pi_status = &gHardwareIoReg_28;
    while ((*pi_status & 3U) != 0U) {
    }
}

static inline s32 jfgCartTest4ReadWord(s32 addr_offset) {
    volatile s32 *cart_word = (volatile s32 *)(uintptr_t)((u32)addr_offset | JFG_CART_TEST4_ADDR_BASE | JFG_CART_TEST4_KSEG1_BIT);
    return *cart_word;
}

static inline JfgTotemPlayerObj *jfgWeatherPlayerFromWord(s32 obj_word) {
    return (JfgTotemPlayerObj *)(uintptr_t)(u32)obj_word;
}

static inline s16 *jfgRealReflectSurfaceHeights(void) {
    void *raw = &gMod137_realreflectcreatelist_bss_5;
    return raw;
}

static inline JfgRealReflectEntry *jfgRealReflectListEntries(void) {
    void *raw = &gMod137_realreflectcreatelist_bss_4;
    return raw;
}

static inline OpaquePtr *jfgRealReflectObjArrayFromWord(s32 word_addr) {
    return (OpaquePtr *)(uintptr_t)(u32)word_addr;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B13_H */
