#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B01_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B01_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/weapons/mod_cyborgmissileinit.c,
 * mod_cyborgmissileinit_helpers.c, and mod_cyborgmissileinit_ops.c
 * (batch wave5_mods_small_b01).
 */

/* Object type IDs referenced by weapon projectiles and attachments. */
#define JFG_WPN_OBJ_TYPE_PLAYER           1
#define JFG_WPN_OBJ_TYPE_DOOR             7
#define JFG_WPN_OBJ_TYPE_SQUADDIE         0x18
#define JFG_WPN_OBJ_TYPE_BRIDGE           0x37
#define JFG_WPN_OBJ_TYPE_SHOT_4E          0x4E
#define JFG_WPN_OBJ_TYPE_WEAPON_PICKUP    0x88
#define JFG_WPN_OBJ_TYPE_SPLASH_SETUP     0xC0
#define JFG_WPN_OBJ_TYPE_MISSILE_BLAST    0x13C

/* Surface, physics, and projectile constants. */
#define JFG_WPN_SURFACE_WATER_MASK        0x2000U
#define JFG_WPN_SURFACE_NO_SPLASH_MASK    0x8000U
#define JFG_WPN_SURFACE_STEEP_SLOPE       3
#define JFG_WPN_PHYS_FLAG_LIQUID          0x01U
#define JFG_WPN_PHYS_FLAG_RESTING         0x02U
#define JFG_WPN_MISSILE_TYPE_HOMING       1
#define JFG_WPN_TARGET_CENTER_PART        0xFFU
#define JFG_WPN_POWERUP_TABLE_COUNT       15
#define JFG_WPN_PICKUP_MAX_ALPHA          0xFF
#define JFG_WPN_HOMING_TURN_LIMIT         0x258

/* Sound IDs and interesting-event IDs. */
#define JFG_WPN_SFX_WATER_SPLASH          0x0DU
#define JFG_WPN_SFX_GRENADE_EXPLODE       0x22U
#define JFG_WPN_SFX_WEAPON_PICKUP         0x8A
#define JFG_WPN_SFX_MISSILE_EXPLODE       0x96U
#define JFG_WPN_SFX_FLARE_EXTINGUISH      0x214U

/* Moving target part entry (0x34 bytes per entry in JfgWeaponTrackLink4C::parts). */
typedef struct JfgMissileTargetPart {
    u8 reserved_00[0x18];             /* 0x00..0x17 */
    Vec3f pos;                        /* 0x18..0x23 */
    u8 reserved_24[0x10];             /* 0x24..0x33 */
} JfgMissileTargetPart;

STATIC_ASSERT(sizeof(JfgMissileTargetPart) == 0x34, "JfgMissileTargetPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgMissileTargetPart, pos) == 0x18, "JfgMissileTargetPart.pos offset mismatch");

/* Projectile parent/target link descriptor at obj->link_4C (+0x4C). */
typedef struct JfgWeaponTrackLink4C {
    u8 reserved_00[0x06];             /* 0x00..0x05 */
    s16 tag_06;                       /* 0x06 */
    u8 reserved_08[0x10];             /* 0x08..0x17 */
    Vec3f center_pos;                 /* 0x18..0x23 */
    u8 reserved_24[0x0E];             /* 0x24..0x31 */
    s16 part_count;                   /* 0x32 */
    u8 reserved_34[0x0C];             /* 0x34..0x3F */
    JfgMissileTargetPart *parts;      /* 0x40 */
} JfgWeaponTrackLink4C;

STATIC_ASSERT(offsetof(JfgWeaponTrackLink4C, tag_06) == 0x06, "JfgWeaponTrackLink4C.tag_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponTrackLink4C, center_pos) == 0x18, "JfgWeaponTrackLink4C.center_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponTrackLink4C, part_count) == 0x32, "JfgWeaponTrackLink4C.part_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWeaponTrackLink4C, parts) == 0x40, "JfgWeaponTrackLink4C.parts offset mismatch");
#endif

/* Moving platform transform state at attached_obj->mtx_state (+0x5C). */
typedef struct JfgWeaponPlatformMtxState {
    JfgMtx44Cols inv_mtx[2];          /* 0x00..0x7F */
    JfgMtx44Cols cur_mtx[2];          /* 0x80..0xFF */
    u8 reserved_100[0x24];            /* 0x100..0x123 */
    s16 prev_rot_z;                   /* 0x124 */
    s16 prev_rot_y;                   /* 0x126 */
    s16 prev_rot_x;                   /* 0x128 */
    u8 reserved_12A;                  /* 0x12A */
    u8 active_idx;                    /* 0x12B */
    s16 active_flag;                  /* 0x12C */
    u16 reserved_12E;                 /* 0x12E */
} JfgWeaponPlatformMtxState;

STATIC_ASSERT(offsetof(JfgWeaponPlatformMtxState, cur_mtx) == 0x80, "JfgWeaponPlatformMtxState.cur_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponPlatformMtxState, prev_rot_z) == 0x124, "JfgWeaponPlatformMtxState.prev_rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponPlatformMtxState, prev_rot_y) == 0x126, "JfgWeaponPlatformMtxState.prev_rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponPlatformMtxState, prev_rot_x) == 0x128, "JfgWeaponPlatformMtxState.prev_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponPlatformMtxState, active_idx) == 0x12B, "JfgWeaponPlatformMtxState.active_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponPlatformMtxState, active_flag) == 0x12C, "JfgWeaponPlatformMtxState.active_flag offset mismatch");

/* Physics state block at obj->phys_state (+0x7C). */
typedef struct JfgWeaponPhysState {
    u8 flags;                         /* 0x00 */
    u8 reserved_01[0x0F];             /* 0x01..0x0F */
    f32 ground_y;                     /* 0x10 */
    f32 speed;                        /* 0x14 */
} JfgWeaponPhysState;

STATIC_ASSERT(offsetof(JfgWeaponPhysState, ground_y) == 0x10, "JfgWeaponPhysState.ground_y offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponPhysState, speed) == 0x14, "JfgWeaponPhysState.speed offset mismatch");

/* Sprite / attachment part slot referenced via obj->part_slots[i] (+0x6C). */
typedef struct JfgWeaponSpriteSlot {
    u8 frame_count;                   /* 0x00 */
    u8 reserved_01[0x09];             /* 0x01..0x09 */
    s8 active_flag;                   /* 0x0A */
    u8 reserved_0B[0x5D];             /* 0x0B..0x67 */
    Vec3f *attach_points;             /* 0x68 */
} JfgWeaponSpriteSlot;

STATIC_ASSERT(offsetof(JfgWeaponSpriteSlot, active_flag) == 0x0A, "JfgWeaponSpriteSlot.active_flag offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWeaponSpriteSlot, attach_points) == 0x68, "JfgWeaponSpriteSlot.attach_points offset mismatch");
#endif

/* Object definition header at obj->def (+0x40). */
typedef struct JfgWeaponObjDef {
    u8 reserved_00[0x1F];             /* 0x00..0x1E */
    s8 part_count;                    /* 0x1F */
} JfgWeaponObjDef;

STATIC_ASSERT(offsetof(JfgWeaponObjDef, part_count) == 0x1F, "JfgWeaponObjDef.part_count offset mismatch");

/* Weapon pickup runtime state stored inline at offset 0x88 on pickup objects. */
typedef struct JfgWeaponPickupData {
    s16 weapon_id;                    /* 0x00 (+0x88) */
    s16 respawn_time;                 /* 0x02 (+0x8A) */
    s16 timer;                        /* 0x04 (+0x8C) */
    s16 fade_alpha;                   /* 0x06 (+0x8E) */
} JfgWeaponPickupData;

STATIC_ASSERT(sizeof(JfgWeaponPickupData) == 8, "JfgWeaponPickupData must be 8 bytes");

/* Core object instance layout shared by projectiles, grenades, flares, and pickups. */
typedef struct JfgWeaponObj {
    s16 rot_x;                        /* 0x00 */
    s16 rot_y;                        /* 0x02 */
    s16 rot_z;                        /* 0x04 */
    s16 flags_06;                     /* 0x06 */
    f32 scale;                        /* 0x08 */
    Vec3f pos;                        /* 0x0C..0x17 */
    u8 reserved_18[4];                /* 0x18..0x1B */
    Vec3f vel;                        /* 0x1C..0x27 */
    f32 anim_frame;                   /* 0x28 */
    u8 reserved_2C[0x0E];             /* 0x2C..0x39 */
    s8 part_index;                    /* 0x3A */
    u8 reserved_3B;                   /* 0x3B */
    OpaquePtr spawn_3C;               /* 0x3C */
    JfgWeaponObjDef *def;             /* 0x40 */
    u8 reserved_44[4];                /* 0x44..0x47 */
    s16 obj_type;                     /* 0x48 */
    s16 model_id;                     /* 0x4A */
    JfgWeaponTrackLink4C *link_4C;    /* 0x4C */
    u8 reserved_50[0x0C];             /* 0x50..0x5B */
    JfgWeaponPlatformMtxState *mtx_state; /* 0x5C */
    u8 reserved_60[0x08];             /* 0x60..0x67 */
    OpaquePtr state_ptr;              /* 0x68 */
    JfgWeaponSpriteSlot **part_slots; /* 0x6C */
    u8 reserved_70[0x0C];             /* 0x70..0x7B */
    JfgWeaponPhysState *phys_state;   /* 0x7C */
    u8 reserved_80[4];                /* 0x80..0x83 */
    s32 trigger_state;                /* 0x84 */
    union {
        struct {
            s32 tag;                  /* 0x88 */
            OpaquePtr light_ptr;      /* 0x8C */
        } missile;
        JfgWeaponPickupData pickup;   /* 0x88..0x8F */
    } extra;
} JfgWeaponObj;

STATIC_ASSERT(offsetof(JfgWeaponObj, pos) == 0x0C, "JfgWeaponObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, vel) == 0x1C, "JfgWeaponObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, anim_frame) == 0x28, "JfgWeaponObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, part_index) == 0x3A, "JfgWeaponObj.part_index offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWeaponObj, spawn_3C) == 0x3C, "JfgWeaponObj.spawn_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, def) == 0x40, "JfgWeaponObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, obj_type) == 0x48, "JfgWeaponObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, link_4C) == 0x4C, "JfgWeaponObj.link_4C offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, mtx_state) == 0x5C, "JfgWeaponObj.mtx_state offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, state_ptr) == 0x68, "JfgWeaponObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, part_slots) == 0x6C, "JfgWeaponObj.part_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, phys_state) == 0x7C, "JfgWeaponObj.phys_state offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, trigger_state) == 0x84, "JfgWeaponObj.trigger_state offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponObj, extra) == 0x88, "JfgWeaponObj.extra offset mismatch");
#endif

/* Cyborg missile state block at obj->state_ptr (+0x68). */
typedef struct JfgCyborgMissileState {
    Vec3f hit_pos;                    /* 0x00..0x0B */
    u32 hit_surface_flags;            /* 0x0C */
    s32 owner_data_10;                /* 0x10 */
    s16 lifetime;                     /* 0x14 */
    u8 hit_state;                     /* 0x16 */
    u8 reserved_17;                   /* 0x17 */
} JfgCyborgMissileState;

STATIC_ASSERT(offsetof(JfgCyborgMissileState, hit_surface_flags) == 0x0C, "JfgCyborgMissileState.hit_surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgCyborgMissileState, lifetime) == 0x14, "JfgCyborgMissileState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgCyborgMissileState, hit_state) == 0x16, "JfgCyborgMissileState.hit_state offset mismatch");

/* Flare state block at obj->state_ptr (+0x68). */
typedef struct JfgFlareState {
    OpaquePtr owner_obj;              /* 0x00 */
    OpaquePtr light_ptr;              /* 0x04 */
    s32 reserved_08;                  /* 0x08 */
    JfgWeaponObj *attached_obj;       /* 0x0C */
    Vec3f local_pos;                  /* 0x10..0x1B */
    s16 hit_state;                    /* 0x1C */
    s16 lifetime;                     /* 0x1E */
} JfgFlareState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlareState, light_ptr) == 0x04, "JfgFlareState.light_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgFlareState, attached_obj) == 0x0C, "JfgFlareState.attached_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgFlareState, local_pos) == 0x10, "JfgFlareState.local_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlareState, hit_state) == 0x1C, "JfgFlareState.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgFlareState, lifetime) == 0x1E, "JfgFlareState.lifetime offset mismatch");
#endif

/* Grenade state block at obj->state_ptr (+0x68). */
typedef struct JfgGrenadeState {
    JfgWeaponObj *owner_obj;          /* 0x00 */
    s32 anim_flags;                   /* 0x04 */
    s16 lifetime;                     /* 0x08 */
    s16 spin_angle;                   /* 0x0A */
    u8 team_id;                       /* 0x0C */
    u8 is_attached;                   /* 0x0D */
    u8 attach_part;                   /* 0x0E */
    u8 reserved_0F;                   /* 0x0F */
} JfgGrenadeState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGrenadeState, anim_flags) == 0x04, "JfgGrenadeState.anim_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgGrenadeState, lifetime) == 0x08, "JfgGrenadeState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgGrenadeState, spin_angle) == 0x0A, "JfgGrenadeState.spin_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgGrenadeState, is_attached) == 0x0D, "JfgGrenadeState.is_attached offset mismatch");
STATIC_ASSERT(offsetof(JfgGrenadeState, attach_part) == 0x0E, "JfgGrenadeState.attach_part offset mismatch");
#endif

/* Missile state block at obj->state_ptr (+0x68). */
typedef struct JfgMissileState {
    Vec3f hit_pos;                    /* 0x00..0x0B */
    u32 hit_surface_flags;            /* 0x0C */
    Vec3f base_pos;                   /* 0x10..0x1B */
    f32 speed;                        /* 0x1C */
    JfgWeaponObj *owner_obj;          /* 0x20 */
    JfgWeaponObj *target_obj;         /* 0x24 */
    s16 lifetime;                     /* 0x28 */
    s16 impact_yaw;                   /* 0x2A */
    s16 impact_pitch;                 /* 0x2C */
    s16 spiral_angle;                 /* 0x2E */
    s16 spiral_angle_step;            /* 0x30 */
    s16 spiral_radius;                /* 0x32 */
    s16 spiral_radius_step;           /* 0x34 */
    u8 hit_state;                     /* 0x36 */
    u8 missile_type;                  /* 0x37 */
    u8 target_part;                   /* 0x38 */
    s8 param_39;                      /* 0x39 */
    u8 reserved_3A[2];                /* 0x3A..0x3B */
} JfgMissileState;

STATIC_ASSERT(offsetof(JfgMissileState, hit_surface_flags) == 0x0C, "JfgMissileState.hit_surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, base_pos) == 0x10, "JfgMissileState.base_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, speed) == 0x1C, "JfgMissileState.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMissileState, owner_obj) == 0x20, "JfgMissileState.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, target_obj) == 0x24, "JfgMissileState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, lifetime) == 0x28, "JfgMissileState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, spiral_radius) == 0x32, "JfgMissileState.spiral_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, hit_state) == 0x36, "JfgMissileState.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileState, missile_type) == 0x37, "JfgMissileState.missile_type offset mismatch");
#endif

/* Init descriptors passed as param_raw to *Init functions. */
typedef struct JfgCyborgMissileInitParams {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    u8 team_id;                       /* 0x0A */
    u8 lifetime_param;                /* 0x0B */
    s16 vel_x;                        /* 0x0C */
    s16 vel_y;                        /* 0x0E */
    s16 vel_z;                        /* 0x10 */
    u8 reserved_12[2];                /* 0x12..0x13 */
    s32 owner_data_14;                /* 0x14 */
} JfgCyborgMissileInitParams;

typedef struct JfgFlareInitParams {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    s16 yaw;                          /* 0x0A */
    s16 pitch;                        /* 0x0C */
    u8 reserved_0E;                   /* 0x0E */
    u8 lifetime_param;                /* 0x0F */
    f32 speed;                        /* 0x10 */
    OpaquePtr owner_obj;              /* 0x14 */
} JfgFlareInitParams;

typedef struct JfgGrenadeInitParams {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    u8 team_id;                       /* 0x0A */
    u8 lifetime_param;                /* 0x0B */
    s16 yaw;                          /* 0x0C */
    s16 pitch;                        /* 0x0E */
    f32 speed;                        /* 0x10 */
    JfgWeaponObj *owner_obj;          /* 0x14 */
    u8 is_attached;                   /* 0x18 */
    u8 attach_part;                   /* 0x19 */
} JfgGrenadeInitParams;

typedef struct JfgMissileInitParams {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    u8 team_id;                       /* 0x0A */
    u8 lifetime_param;                /* 0x0B */
    f32 speed;                        /* 0x0C */
    JfgWeaponObj *owner_obj;          /* 0x10 */
    JfgWeaponObj *target_obj;         /* 0x14 */
    s16 spiral_angle;                 /* 0x18 */
    s16 spiral_angle_step;            /* 0x1A */
    s16 spiral_radius;                /* 0x1C */
    s16 yaw;                          /* 0x1E */
    s16 pitch;                        /* 0x20 */
    s16 spiral_radius_step;           /* 0x22 */
    u8 missile_type;                  /* 0x24 */
    u8 target_part;                   /* 0x25 */
    s8 param_26;                      /* 0x26 */
} JfgMissileInitParams;

typedef struct JfgWeaponPickupInitParams {
    s16 obj_type;                     /* 0x00 */
    u8 reserved_02[0x08];             /* 0x02..0x09 */
    s8 part_idx;                      /* 0x0A */
    s8 respawn_secs;                  /* 0x0B */
} JfgWeaponPickupInitParams;

/* Output descriptor populated by trackNearestIntersection. */
typedef struct JfgWeaponTrackNearestHit {
    JfgWeaponObj *hit_obj;            /* 0x00 */
    Vec3f hit_pos;                    /* 0x04..0x0F */
    Vec3f normal;                     /* 0x10..0x1B */
    u8 reserved_1C[8];                /* 0x1C..0x23 */
    u32 surface_flags;                /* 0x24 */
    s32 surface_type;                 /* 0x28 */
} JfgWeaponTrackNearestHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWeaponTrackNearestHit, hit_pos) == 0x04, "JfgWeaponTrackNearestHit.hit_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponTrackNearestHit, normal) == 0x10, "JfgWeaponTrackNearestHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponTrackNearestHit, surface_flags) == 0x24, "JfgWeaponTrackNearestHit.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponTrackNearestHit, surface_type) == 0x28, "JfgWeaponTrackNearestHit.surface_type offset mismatch");
#endif

/* Object setup descriptor for water splash effect spawned on missile impact. */
typedef struct JfgSplashSetup {
    s16 type_id;                      /* 0x00 */
    s8 param_02;                      /* 0x02 */
    u8 reserved_03;                   /* 0x03 */
    s16 pos_x;                        /* 0x04 */
    s16 pos_y;                        /* 0x06 */
    s16 pos_z;                        /* 0x08 */
    s16 param_0A;                     /* 0x0A */
    f32 scale;                        /* 0x0C */
} JfgSplashSetup;

STATIC_ASSERT(offsetof(JfgSplashSetup, pos_x) == 0x04, "JfgSplashSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSplashSetup, param_0A) == 0x0A, "JfgSplashSetup.param_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgSplashSetup, scale) == 0x0C, "JfgSplashSetup.scale offset mismatch");

/* Object setup descriptor for homing missile blast decal/effect. */
typedef struct JfgMissileBlastSetup {
    s16 type_id;                      /* 0x00 */
    s16 reserved_02;                  /* 0x02 */
    s16 pos_x;                        /* 0x04 */
    s16 pos_y;                        /* 0x06 */
    s16 pos_z;                        /* 0x08 */
    s16 rot_x;                        /* 0x0A */
    s16 rot_y;                        /* 0x0C */
    s16 reserved_0E;                  /* 0x0E */
    u8 hit_bit0;                      /* 0x10 */
    s8 blast_mode_11;                       /* 0x11 */
    u8 level_byte;                    /* 0x12 */
    u8 hit_bit1;                      /* 0x13 */
    OpaquePtr owner_obj;              /* 0x14 */
} JfgMissileBlastSetup;

STATIC_ASSERT(offsetof(JfgMissileBlastSetup, pos_x) == 0x04, "JfgMissileBlastSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMissileBlastSetup, hit_bit0) == 0x10, "JfgMissileBlastSetup.hit_bit0 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMissileBlastSetup, owner_obj) == 0x14, "JfgMissileBlastSetup.owner_obj offset mismatch");
#endif

/* Player state slice, character weapon inventory, weapon def, and level header. */
typedef struct JfgWeaponPlayerState {
    s8 char_id;                       /* 0x00 */
    s8 player_index;                  /* 0x01 */
} JfgWeaponPlayerState;

typedef struct JfgGameCharWeapons {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    u16 owned_weapons_mask;           /* 0x0A */
    u8 reserved_0C[0x08];             /* 0x0C..0x13 */
    u16 ammo[16];                     /* 0x14..0x33 */
    u16 max_ammo[16];                 /* 0x34..0x53 */
    u8 weapon_flags[27];              /* 0x54..0x6E */
    u8 weapon_count;                  /* 0x6F */
} JfgGameCharWeapons;

STATIC_ASSERT(offsetof(JfgGameCharWeapons, owned_weapons_mask) == 0x0A, "JfgGameCharWeapons.owned_weapons_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharWeapons, ammo) == 0x14, "JfgGameCharWeapons.ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharWeapons, max_ammo) == 0x34, "JfgGameCharWeapons.max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharWeapons, weapon_flags) == 0x54, "JfgGameCharWeapons.weapon_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharWeapons, weapon_count) == 0x6F, "JfgGameCharWeapons.weapon_count offset mismatch");

typedef struct Wave5ModsSmallJfgWeaponDef {
    u8 reserved_00[3];                /* 0x00..0x02 */
    u8 default_flag;                       /* 0x03 */
    u8 reserved_04[0x20];             /* 0x04..0x23 */
    s16 default_max_ammo;             /* 0x24 */
    s16 reserved_26;                  /* 0x26 */
    s16 initial_ammo;                 /* 0x28 */
    s16 pickup_ammo;                  /* 0x2A */
} Wave5ModsSmallJfgWeaponDef;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgWeaponDef, default_max_ammo) == 0x24, "JfgWeaponDef.default_max_ammo offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgWeaponDef, initial_ammo) == 0x28, "JfgWeaponDef.initial_ammo offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgWeaponDef, pickup_ammo) == 0x2A, "JfgWeaponDef.pickup_ammo offset mismatch");

typedef struct JfgWeaponLevelDesc {
    u8 reserved_00[0xE2];             /* 0x00..0xE1 */
    u8 level_blast_byte_E2;                       /* 0xE2 */
} JfgWeaponLevelDesc;

STATIC_ASSERT(offsetof(JfgWeaponLevelDesc, level_blast_byte_E2) == 0xE2, "JfgWeaponLevelDesc.level_blast_byte_E2 offset mismatch");

/* Zero-cast ABI bridging helpers matching game_api.h declarations. */
static inline f32 *jfgObjAsHitTarget(OpaquePtr obj_raw) {
    return (f32 *)obj_raw;
}

static inline s32 jfgObjToS32Addr(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline s32 jfgPtrToS32Addr(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline BytePtr *jfgObjAsBytePtrArr(OpaquePtr obj_raw) {
    return (BytePtr *)obj_raw;
}

static inline BytePtr jfgSpriteSlotAsBytes(JfgWeaponSpriteSlot *slot) {
    return (BytePtr)(OpaquePtr)slot;
}

static inline BytePtr jfgPlayerStateAsBytes(JfgWeaponPlayerState *player_state) {
    return (BytePtr)(OpaquePtr)player_state;
}

static inline JfgWeaponObj *jfgObjFromWordPtr(s32 *obj_words) {
    return (JfgWeaponObj *)(OpaquePtr)obj_words;
}

static inline JfgWeaponLevelDesc *jfgGetLevelDesc(void) {
    return (JfgWeaponLevelDesc *)(OpaquePtr)levelGetLevel();
}

static inline s32 jfgF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgAmSndPlayXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgF32ToS32Bits(pos.x), pos.y, jfgF32ToS32Bits(pos.z), flags, handle_out);
}

static inline s32 jfgHitPlayer(Vec3f pos, f32 radius, s32 ignore_y, OpaquePtr *out_player) {
    return hitPlayer(pos.x, pos.y, pos.z, radius, ignore_y, (s32)(intptr_t)out_player);
}

static inline JfgWeaponObj *jfgSetupSplashObj(JfgSplashSetup *setup) {
    return jfgObjFromWordPtr(objSetupObject((s16 *)(OpaquePtr)setup, 1));
}

static inline JfgWeaponObj *jfgSetupMissileBlastObj(JfgMissileBlastSetup *setup) {
    return jfgObjFromWordPtr(objSetupObject((s16 *)(OpaquePtr)setup, 1));
}

/* TODO: game_api.h types hitBridgeMoveWith with garbled scalar types instead of (OpaquePtr, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *). */
static inline void jfgHitBridgeMoveWith(OpaquePtr bridge_obj, Vec3f *local_pos, Vec3f *world_pos) {
    hitBridgeMoveWith(
        (f32)(uintptr_t)bridge_obj,
        (f32)(uintptr_t)&local_pos->x,
        &local_pos->y,
        (BytePtr *)&local_pos->z,
        &world_pos->x,
        (s32)(intptr_t)&world_pos->y,
        (s32)(intptr_t)&world_pos->z
    );
}

/* TODO: game_api.h omits (const Vec3f *src, Vec3f *dst) arguments on pointListRPY. */
static inline void jfgPointListRPY(s32 count, const s16 *rpy, const Vec3f *src, Vec3f *dst) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
    s32 i;

    if (count <= 0) {
        return;
    }

    sx = Sinf((u32)(s32)rpy[0]);
    cx = Cosf((s32)rpy[0]);
    sy = Sinf((u32)(s32)rpy[1]);
    cy = Cosf((s32)rpy[1]);
    sz = Sinf((u32)(s32)rpy[2]);
    cz = Cosf((s32)rpy[2]);

    for (i = 0; i < count; i++) {
        f32 x = src[i].x;
        f32 y = src[i].y;
        f32 z = src[i].z;

        f32 x1 = (x * cz) - (y * sz);
        f32 y1 = (y * cz) + (x * sz);

        f32 y2 = (y1 * cy) - (z * sy);
        f32 z2 = (z * cy) + (y1 * sy);

        dst[i].x = (x1 * cx) + (z2 * sx);
        dst[i].y = y2;
        dst[i].z = (z2 * cx) - (x1 * sx);
    }
}

/* TODO: game_api.h types weaponPowerUpObjects as s32 instead of s16[15]. */
static inline const s16 *jfgWeaponPowerUpTable(void) {
    return (const s16 *)(OpaquePtr)&weaponPowerUpObjects;
}

/*
 * TODO: gMod113_missileinit_data_1 (0x810EFAE0) is followed at 0x810EFAE4 by a u8[]
 * weapon/blast radius table indexed by missile_type; split symbol needed in symbol_addrs.txt.
 */
static inline u8 jfgMissileBlastWeaponType(u8 missile_type) {
    const u8 *table = (const u8 *)(&gMod113_missileinit_data_1 + 1);
    return table[missile_type];
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B01_H */
