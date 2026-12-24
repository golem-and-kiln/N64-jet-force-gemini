#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B09_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B09_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed object, projectile, shield, key, fade-exception, and mine structures
 * plus zero-cast ABI adapters for wave8_mods_objects_b09:
 *   - src/game/modules/objects/mod_objects_15_helpers.c
 *   - src/game/modules/objects/mod_objects_15_ops.c
 *   - src/game/modules/objects/mod_objects_16.c
 */

#define JFG_SHIELD_KSEG0_WRAP          0x80000000U
#define JFG_SHIELD_RING_COUNT          3
#define JFG_SHIELD_SEG_COUNT           9
#define JFG_SHIELD_VTX_PER_RING        18
#define JFG_SHIELD_QUAD_COUNT          8
#define JFG_SHIELD_SINCOS_COUNT        32
#define JFG_SHIELD_ANGLE_STEP          0x800
#define JFG_SHIELD_SFX_LOOP            0x00F9U
#define JFG_SHIELD_GFX_SETPRIMCOLOR    0xFA000000U
#define JFG_SHIELD_GFX_SETENVCOLOR     0xFB000000U
#define JFG_SHIELD_GFX_VTX_BASE        0x040000BCU
#define JFG_SHIELD_GFX_TRIDRAW         0x05F10100U
#define JFG_SHIELD_PRIM_RGB_WHITE      0xFFFFFF00U

#define JFG_KEY_MODEL_BASE_ID          0x0258
#define JFG_KEY_SFX_COLLECT            0x01F4
#define JFG_KEY_MSG_BASE               0x0170
#define JFG_KEY_PICKUP_DIST_XZ_SQ      1024.0f
#define JFG_KEY_PICKUP_HALF_Y          45.0f

#define JFG_LASER_SETUP_TYPE_ID        0x0050
#define JFG_LASER_SETUP_SIZE_FLAGS     0x24U
#define JFG_LASER_DEFAULT_LIGHT_RGBA   ((s32)0xFFC01000U)
#define JFG_LASER_FLYBY_DIST_THRESHOLD 900.0f
#define JFG_LASER_SURF_NO_BOUNCE_MASK  0xA000
#define JFG_LASER_SURF_SKY_MASK        0x2000
#define JFG_LASER_SFX_FLYBY_MIN        0x0219
#define JFG_LASER_SFX_FLYBY_MAX        0x021B

#define JFG_MARKERBOX_MODEL_ID         0x01C8
#define JFG_MAX_FADE_EXCEPTIONS        128
#define JFG_FADE_LIST_ALLOC_BYTES      0x0400

#define JFG_CART_TEST3_ADDR_BASE       0xB0000454U
#define JFG_CART_TEST3_KSEG1_BIT       0xA0000000U
#define JFG_CART_TEST3_EXPECTED        0x0109082B

/* Shared object hitbox slice (obj->hitbox at +0x4C). */
typedef struct JfgObjHitboxSlice {
    u8 pad_00[6];               /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
    u8 pad_08[4];               /* 0x08..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgObjHitboxSlice;

STATIC_ASSERT(offsetof(JfgObjHitboxSlice, health) == 0x06, "JfgObjHitboxSlice.health offset mismatch");
STATIC_ASSERT(offsetof(JfgObjHitboxSlice, pos) == 0x0C, "JfgObjHitboxSlice.pos offset mismatch");

/* Shared object model definition slice (obj->model_def at +0x40). */
typedef struct JfgObjModelDefSlice {
    f32 base_scale;             /* 0x00 */
    u8 pad_04[0x1B];            /* 0x04..0x1E */
    s8 max_anim_frames;         /* 0x1F */
    u8 pad_20[0x8C];            /* 0x20..0xAB */
    OpaquePtr *textures;        /* 0xAC */
} JfgObjModelDefSlice;

STATIC_ASSERT(offsetof(JfgObjModelDefSlice, max_anim_frames) == 0x1F, "JfgObjModelDefSlice.max_anim_frames offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjModelDefSlice, textures) == 0xAC, "JfgObjModelDefSlice.textures offset mismatch");
#endif

/* Active level header slice returned by levelGetLevel(). */
typedef struct JfgLevelSurfaceSlice {
    u8 pad_00[0xE2];            /* 0x00..0xE1 */
    u8 surface_type;            /* 0xE2 */
} JfgLevelSurfaceSlice;

STATIC_ASSERT(offsetof(JfgLevelSurfaceSlice, surface_type) == 0xE2, "JfgLevelSurfaceSlice.surface_type offset mismatch");

/* 16-byte colour cycle runtime state embedded in JfgShieldState. */
typedef struct JfgShieldColourCycle {
    s32 step_idx;               /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 rgba[4];                 /* 0x08 */
    OpaquePtr table;            /* 0x0C */
} JfgShieldColourCycle;

STATIC_ASSERT(offsetof(JfgShieldColourCycle, rgba) == 0x08, "JfgShieldColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgShieldColourCycle) == 0x10, "JfgShieldColourCycle must be 16 bytes");
#endif

/* Dynamic light position slice returned by addObjectLight(). */
typedef struct JfgShieldLightSlice {
    u8 pad_00[0x18];            /* 0x00..0x17 */
    Vec3f pos;                  /* 0x18..0x23 */
} JfgShieldLightSlice;

STATIC_ASSERT(offsetof(JfgShieldLightSlice, pos) == 0x18, "JfgShieldLightSlice.pos offset mismatch");

/* 24-byte object light descriptor passed to addObjectLight(). */
typedef struct JfgShieldObjLightDesc {
    s8 light_type;              /* 0x00 */
    s8 flags;                   /* 0x01 */
    s8 mode;                    /* 0x02 */
    s8 mode_arg;                /* 0x03 */
    s16 flags_04;               /* 0x04 */
    s16 offset_x;               /* 0x06 */
    s16 offset_y;               /* 0x08 */
    s16 offset_z;               /* 0x0A */
    s16 radius;                 /* 0x0C */
    s16 inner_radius;           /* 0x0E */
    u8 color_rgba[4];           /* 0x10 */
    s16 colour_cycle_id;        /* 0x14 */
    s8 fade_in;                 /* 0x16 */
    s8 fade_out;                /* 0x17 */
} JfgShieldObjLightDesc;

STATIC_ASSERT(sizeof(JfgShieldObjLightDesc) == 0x18, "JfgShieldObjLightDesc must be 24 bytes");

/* 10-byte shield ring vertex entry. */
typedef struct JfgShieldVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgShieldVtx;

STATIC_ASSERT(sizeof(JfgShieldVtx) == 0x0A, "JfgShieldVtx must be 10 bytes");

/* 16-byte Rare triangle display-list command. */
typedef struct JfgTriCmd16 {
    u8 cmd;                     /* 0x00 */
    u8 v0;                      /* 0x01 */
    u8 v1;                      /* 0x02 */
    u8 v2;                      /* 0x03 */
    s16 u0;                     /* 0x04 */
    s16 t0;                     /* 0x06 */
    s16 u1;                     /* 0x08 */
    s16 t1;                     /* 0x0A */
    s16 u2;                     /* 0x0C */
    s16 t2;                     /* 0x0E */
} JfgTriCmd16;

STATIC_ASSERT(sizeof(JfgTriCmd16) == 0x10, "JfgTriCmd16 must be 16 bytes");

/* 32-byte quad pair of triangle commands in gMod107_objdrawinvincibilityshie_bss_1. */
typedef struct JfgShieldQuadCmd {
    JfgTriCmd16 tri0;           /* 0x00 */
    JfgTriCmd16 tri1;           /* 0x10 */
} JfgShieldQuadCmd;

STATIC_ASSERT(sizeof(JfgShieldQuadCmd) == 0x20, "JfgShieldQuadCmd must be 32 bytes");

/* 4-byte precomputed sin/cos table entry in gMod107_objdrawinvincibilityshie_bss_2. */
typedef struct JfgShieldSinCos {
    s16 sin_val;                /* 0x00 */
    s16 cos_val;                /* 0x02 */
} JfgShieldSinCos;

STATIC_ASSERT(sizeof(JfgShieldSinCos) == 0x04, "JfgShieldSinCos must be 4 bytes");

/* Invincibility shield spawn definition passed to invincibilityShieldInit(). */
typedef struct JfgShieldDef {
    u8 pad_00[0x0A];            /* 0x00..0x09 */
    s16 height;                 /* 0x0A */
    s16 y_offset;               /* 0x0C */
    s16 ring_phase[3];          /* 0x0E */
    s16 ring_phase_speed[3];    /* 0x14 */
    s16 ring_seg_step[3];       /* 0x1A */
    s16 ring_wave_step[3];      /* 0x20 */
    s16 ring_angle[3];          /* 0x26 */
    s16 ring_angle_speed[3];    /* 0x2C */
    s16 cycle_table_id[3];      /* 0x32 */
    s16 ring_rad_phase[3];      /* 0x38 */
    s16 ring_rad_speed[3];      /* 0x3E */
    f32 ring_rad_amp[3];        /* 0x44 */
    u8 pad_50[4];               /* 0x50..0x53 */
    OpaquePtr owner_obj;        /* 0x54 */
} JfgShieldDef;

STATIC_ASSERT(offsetof(JfgShieldDef, height) == 0x0A, "JfgShieldDef.height offset mismatch");
STATIC_ASSERT(offsetof(JfgShieldDef, ring_rad_amp) == 0x44, "JfgShieldDef.ring_rad_amp offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShieldDef, owner_obj) == 0x54, "JfgShieldDef.owner_obj offset mismatch");
#endif

/* Invincibility shield runtime state (obj->state at +0x68). */
typedef struct Wave8ModsObjectsJfgShieldState {
    JfgShieldVtx rings_vtx[2][3][18]; /* 0x000..0x437 */
    s16 height;                 /* 0x438 */
    s16 y_offset;               /* 0x43A */
    s16 ring_phase[3];          /* 0x43C */
    s16 ring_phase_speed[3];    /* 0x442 */
    s16 ring_seg_step[3];       /* 0x448 */
    s16 ring_wave_step[3];      /* 0x44E */
    JfgObject *owner_obj;       /* 0x454 */
    s16 ring_angle[3];          /* 0x458 */
    s16 ring_angle_speed[3];    /* 0x45E */
    s16 ring_rad_phase[3];      /* 0x464 */
    s16 ring_rad_speed[3];      /* 0x46A */
    f32 ring_rad_amp[3];        /* 0x470 */
    f32 ring_radius[3];         /* 0x47C */
    JfgShieldColourCycle ring_cycles[3]; /* 0x488 */
    f32 target_scale_xz;        /* 0x4B8 */
    f32 target_scale_y;         /* 0x4BC */
    s16 target_y_offset;        /* 0x4C0 */
    s16 timer;                  /* 0x4C2 */
    f32 scale_xz;               /* 0x4C4 */
    f32 scale_y;                /* 0x4C8 */
    f32 orb_x[3];               /* 0x4CC */
    f32 orb_y[3];               /* 0x4D8 */
    f32 orb_z[3];               /* 0x4E4 */
    s16 orb_rot_z[3];           /* 0x4F0 */
    s16 vtx_buf_idx;            /* 0x4F6 */
    OpaquePtr ring_lights[3];   /* 0x4F8 */
    s32 sound_handle;           /* 0x504 */
} Wave8ModsObjectsJfgShieldState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, height) == 0x438, "JfgShieldState.height offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, owner_obj) == 0x454, "JfgShieldState.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, ring_angle) == 0x458, "JfgShieldState.ring_angle offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, ring_cycles) == 0x488, "JfgShieldState.ring_cycles offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, target_scale_xz) == 0x4B8, "JfgShieldState.target_scale_xz offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, vtx_buf_idx) == 0x4F6, "JfgShieldState.vtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgShieldState, sound_handle) == 0x504, "JfgShieldState.sound_handle offset mismatch");
STATIC_ASSERT(sizeof(Wave8ModsObjectsJfgShieldState) == 0x508, "JfgShieldState must be 1288 bytes");
#endif

/* Invincibility shield object view. */
typedef struct JfgShieldObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[0x21];            /* 0x18..0x38 */
    u8 alpha;                   /* 0x39 */
    u8 pad_3A[0x06];            /* 0x3A..0x3F */
    JfgObjModelDefSlice *model_def; /* 0x40 */
    u8 pad_44[0x24];            /* 0x44..0x67 */
    Wave8ModsObjectsJfgShieldState *state;      /* 0x68 */
} JfgShieldObj;

STATIC_ASSERT(offsetof(JfgShieldObj, alpha) == 0x39, "JfgShieldObj.alpha offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShieldObj, model_def) == 0x40, "JfgShieldObj.model_def offset mismatch");
STATIC_ASSERT(offsetof(JfgShieldObj, state) == 0x68, "JfgShieldObj.state offset mismatch");
#endif

/* Key pickup definition, state, player state, and object view. */
typedef struct JfgKeyDef {
    u8 pad_00[0x0B];            /* 0x00..0x0A */
    u8 scale_param;             /* 0x0B */
} JfgKeyDef;

typedef struct JfgKeyState {
    u8 key_id;                  /* 0x00 */
} JfgKeyState;

typedef struct JfgKeyPlayerState {
    s8 player_idx;              /* 0x00 */
    s8 char_idx;                /* 0x01 */
} JfgKeyPlayerState;

typedef struct JfgKeyPlayerObj {
    u8 pad_00[0x0C];            /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[0x50];            /* 0x18..0x67 */
    JfgKeyPlayerState *state;   /* 0x68 */
} JfgKeyPlayerObj;

typedef struct JfgKeyObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[0x28];            /* 0x18..0x3F */
    JfgObjModelDefSlice *model_def; /* 0x40 */
    u8 pad_44[0x04];            /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    u8 pad_4C[0x1C];            /* 0x4C..0x67 */
    JfgKeyState *state;         /* 0x68 */
} JfgKeyObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgKeyObj, model_id) == 0x4A, "JfgKeyObj.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgKeyObj, state) == 0x68, "JfgKeyObj.state offset mismatch");
#endif

/* Laserbolt texture tile dimension table entry (obj->tex_frames[i]). */
typedef struct JfgLaserboltTexEntry {
    u8 u_tiles;                 /* 0x00 */
    u8 v_tiles;                 /* 0x01 */
} JfgLaserboltTexEntry;

/* Laserbolt spawn descriptor passed to laserboltInit / objSetupObject. */
typedef struct JfgLaserboltDef {
    s16 type_id;                /* 0x00 */
    u8 size_flags;              /* 0x02 */
    u8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 bolt_type;               /* 0x0A */
    u8 life_secs;               /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    u8 spread_count;            /* 0x10 */
    u8 bounce_flag;             /* 0x11 */
    s8 bolt_param_12;                /* 0x12 */
    s8 color_override;          /* 0x13 */
    f32 speed;                  /* 0x14 */
    JfgObject *owner_obj;       /* 0x18 */
    s32 *impact_part_table;     /* 0x1C */
    u16 *impact_sfx_table;      /* 0x20 */
} JfgLaserboltDef;

STATIC_ASSERT(offsetof(JfgLaserboltDef, speed) == 0x14, "JfgLaserboltDef.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLaserboltDef, owner_obj) == 0x18, "JfgLaserboltDef.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltDef, impact_sfx_table) == 0x20, "JfgLaserboltDef.impact_sfx_table offset mismatch");
#endif

/* Laserbolt runtime state (obj->state at +0x68). */
typedef struct JfgLaserboltState {
    JfgTriCmd16 tris[2];        /* 0x00..0x1F */
    u8 pad_20[0x3C];            /* 0x20..0x5B */
    s32 surface_flags;          /* 0x5C */
    u8 hit_state;               /* 0x60 */
    u8 bolt_type;               /* 0x61 */
    u8 spread_count;            /* 0x62 */
    u8 bounce_flag;             /* 0x63 */
    f32 speed;                  /* 0x64 */
    u16 pad_68;                 /* 0x68..0x69 */
    s16 life_ticks;             /* 0x6A */
    f32 range;                  /* 0x6C */
    JfgObject *owner_obj;       /* 0x70 */
    s32 *impact_part_table;     /* 0x74 */
    u16 *impact_sfx_table;      /* 0x78 */
    s8 bolt_param_7C;                /* 0x7C */
    s8 flyby_played;            /* 0x7D */
    u8 pad_7E[2];               /* 0x7E..0x7F */
    f32 distance_traveled;      /* 0x80 */
} JfgLaserboltState;

STATIC_ASSERT(offsetof(JfgLaserboltState, surface_flags) == 0x5C, "JfgLaserboltState.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltState, range) == 0x6C, "JfgLaserboltState.range offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLaserboltState, owner_obj) == 0x70, "JfgLaserboltState.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltState, distance_traveled) == 0x80, "JfgLaserboltState.distance_traveled offset mismatch");
#endif

/* Laserbolt object view. */
typedef struct JfgLaserboltObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[4];               /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 pad_28[0x0C];            /* 0x28..0x33 */
    f32 dist_to_hitbox;         /* 0x34 */
    u8 pad_38[2];               /* 0x38..0x39 */
    s8 anim_frame;              /* 0x3A */
    u8 pad_3B;                  /* 0x3B */
    s32 anim_timer;             /* 0x3C */
    JfgObjModelDefSlice *model_def; /* 0x40 */
    u8 pad_44[4];               /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgObjHitboxSlice *hitbox;  /* 0x4C */
    u8 pad_50[0x18];            /* 0x50..0x67 */
    JfgLaserboltState *state;   /* 0x68 */
    JfgLaserboltTexEntry **tex_frames; /* 0x6C */
    u8 pad_70[0x14];            /* 0x70..0x83 */
    s32 part_trigger_id;        /* 0x84 */
    OpaquePtr light_ptr;        /* 0x88 */
    s32 light_color_rgba;       /* 0x8C */
} JfgLaserboltObj;

STATIC_ASSERT(offsetof(JfgLaserboltObj, vel) == 0x1C, "JfgLaserboltObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltObj, dist_to_hitbox) == 0x34, "JfgLaserboltObj.dist_to_hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltObj, anim_frame) == 0x3A, "JfgLaserboltObj.anim_frame offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLaserboltObj, hitbox) == 0x4C, "JfgLaserboltObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltObj, state) == 0x68, "JfgLaserboltObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserboltObj, light_color_rgba) == 0x8C, "JfgLaserboltObj.light_color_rgba offset mismatch");
#endif

/* 44-byte raycast intersection output populated by trackNearestIntersection. */
typedef struct JfgLaserRayHit {
    s32 hit_flags;              /* 0x00 */
    Vec3f hit_pos;              /* 0x04..0x0F */
    Vec3f normal;               /* 0x10..0x1B */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgLaserRayHit;

STATIC_ASSERT(sizeof(JfgLaserRayHit) == 0x2C, "JfgLaserRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgLaserRayHit, normal) == 0x10, "JfgLaserRayHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserRayHit, surface_flags) == 0x24, "JfgLaserRayHit.surface_flags offset mismatch");

/* Laserbolt module data block at gMod109_laserboltinit_data_1 (0x810ED000..0x810ED033). */
typedef struct JfgLaserboltDataBlock {
    s32 destruct_id;            /* 0x00 */
    s32 override_light_rgba[4]; /* 0x04 */
    s32 type_light_rgba[4];     /* 0x14 */
    f32 type_speeds[4];         /* 0x24 */
} JfgLaserboltDataBlock;

STATIC_ASSERT(sizeof(JfgLaserboltDataBlock) == 0x34, "JfgLaserboltDataBlock must be 52 bytes");

/* Markerbox definition and track vertex fade-exception structs. */
typedef struct JfgMarkerBoxDef {
    u8 pad_00[4];               /* 0x00..0x03 */
    s16 center_x;               /* 0x04 */
    s16 center_y;               /* 0x06 */
    s16 center_z;               /* 0x08 */
    s16 half_x;                 /* 0x0A */
    s16 half_y;                 /* 0x0C */
    s16 half_z;                 /* 0x0E */
} JfgMarkerBoxDef;

typedef struct JfgFadeTrackVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    s16 color_words[2];         /* 0x06..0x09 */
} JfgFadeTrackVtx;

STATIC_ASSERT(sizeof(JfgFadeTrackVtx) == 0x0A, "JfgFadeTrackVtx must be 10 bytes");

typedef struct JfgFadeTrackBlock {
    JfgFadeTrackVtx *vertices;  /* 0x00 */
    u8 pad_04[0x20];            /* 0x04..0x23 */
    s16 num_vertices;           /* 0x24 */
    u8 pad_26[0x22];            /* 0x26..0x47 */
} JfgFadeTrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFadeTrackBlock, num_vertices) == 0x24, "JfgFadeTrackBlock.num_vertices offset mismatch");
STATIC_ASSERT(sizeof(JfgFadeTrackBlock) == 0x48, "JfgFadeTrackBlock must be 72 bytes");
#endif

typedef struct JfgFadeTrack {
    OpaquePtr surfaces;         /* 0x00 */
    JfgFadeTrackBlock *blocks;  /* 0x04 */
} JfgFadeTrack;

typedef struct JfgFadeException {
    s16 *color_ptr;             /* 0x00 */
    s16 color_hi;               /* 0x04 */
    s16 color_lo;               /* 0x06 */
} JfgFadeException;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgFadeException) == 0x08, "JfgFadeException must be 8 bytes");
#endif

/* Mine spawn definition, runtime state, and object view. */
typedef struct JfgMineDef {
    u8 pad_00[3];               /* 0x00..0x02 */
    u8 is_projectile;           /* 0x03 */
    u8 pad_04[6];               /* 0x04..0x09 */
    u8 mine_type;               /* 0x0A */
    u8 param_0B;                /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    f32 speed;                  /* 0x10 */
    s32 damage_param;           /* 0x14 */
    u8 param_18;                /* 0x18 */
    u8 fuse_secs;               /* 0x19 */
} JfgMineDef;

typedef struct JfgMineState {
    u8 mine_type;               /* 0x00 */
    u8 mode;                    /* 0x01 */
    s8 timer_02;                /* 0x02 */
    u8 param_03;                /* 0x03 */
    u8 param_04;                /* 0x04 */
    s8 anim_seed;               /* 0x05 */
    s16 fuse_ticks;             /* 0x06 */
    u8 pad_08[0x92];            /* 0x08..0x99 */
    s16 detonate_timer_9A;               /* 0x9A */
    s32 damage_9C;              /* 0x9C */
    s32 damage_A0;              /* 0xA0 */
    u8 pad_A4[4];               /* 0xA4..0xA7 */
    s32 sound_handle;           /* 0xA8 */
    s8 active_flag;             /* 0xAC */
} JfgMineState;

STATIC_ASSERT(offsetof(JfgMineState, detonate_timer_9A) == 0x9A, "JfgMineState.detonate_timer_9A offset mismatch");
STATIC_ASSERT(offsetof(JfgMineState, sound_handle) == 0xA8, "JfgMineState.sound_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgMineState, active_flag) == 0xAC, "JfgMineState.active_flag offset mismatch");

typedef struct JfgMineObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[4];               /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 pad_28[0x14];            /* 0x28..0x3B */
    s32 owner_obj_3C;               /* 0x3C */
    u8 pad_40[0x28];            /* 0x40..0x67 */
    JfgMineState *state;        /* 0x68 */
    u8 pad_6C[0x1C];            /* 0x6C..0x87 */
    s32 light_88;               /* 0x88 */
    s32 color_8C;               /* 0x8C */
} JfgMineObj;

STATIC_ASSERT(offsetof(JfgMineObj, vel) == 0x1C, "JfgMineObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMineObj, state) == 0x68, "JfgMineObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMineObj, color_8C) == 0x8C, "JfgMineObj.color_8C offset mismatch");
#endif

/* Zero-cast ABI adapters. */
static inline s32 jfgObjFloatToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgObjWordToOpaque(s32 word_val) {
    return (OpaquePtr)(intptr_t)word_val;
}

static inline s32 jfgObjOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgObjAddrWordU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline f32 *jfgObjAsF32Ptr(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline BytePtr *jfgObjAsBytePtrPtr(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline JfgLaserboltDataBlock *jfgLaserboltData(void) {
    OpaquePtr raw = &gMod109_laserboltinit_data_1;
    return raw;
}

static inline const s16 *jfgLaserboltSpreadYawTable(void) {
    OpaquePtr raw = &gMod109_laserboltinit_data_2;
    return raw;
}

static inline const s16 *jfgLaserboltSpreadPitchTable(void) {
    OpaquePtr raw = &gMod109_laserboltinit_data_3;
    return raw;
}

static inline JfgObject **jfgLaserboltPlayerList(s32 *out_count) {
    return (JfgObject **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline JfgLaserboltObj *jfgLaserboltSetupChild(JfgLaserboltDef *desc) {
    OpaquePtr raw = objSetupObject(&desc->type_id, 1);
    return raw;
}

static inline BytePtr jfgKeyPlayerStateAsBytes(JfgKeyPlayerState *player_state) {
    OpaquePtr raw = player_state;
    return raw;
}

static inline JfgLevelSurfaceSlice *jfgLaserboltGetLevel(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgFadeTrack *jfgFadeGetTrack(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline const s16 *jfgShieldOrbInitRotTable(void) {
    OpaquePtr raw = &gMod107_objdrawinvincibilityshie_data_1;
    return raw;
}

static inline JfgShieldQuadCmd *jfgShieldQuadCmdTable(void) {
    OpaquePtr raw = &gMod107_objdrawinvincibilityshie_bss_1;
    return raw;
}

static inline JfgShieldSinCos *jfgShieldSinCosTable(void) {
    OpaquePtr raw = &gMod107_objdrawinvincibilityshie_bss_2;
    return raw;
}

static inline u8 jfgShieldTablesInitialized(void) {
    OpaquePtr raw = &gMod107_objdrawinvincibilityshie_bss_3;
    const u8 *flag_ptr = raw;
    return *flag_ptr;
}

static inline void jfgShieldEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;
    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor += sizeof(JfgGfxCommand);
}

static inline BytePtr jfgShieldWordToBytePtr(s32 word_val) {
    return (BytePtr)(uintptr_t)(u32)word_val;
}

static inline s32 jfgShieldBytePtrToWord(BytePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void jfgPiWaitReady(void) {
    volatile u32 *pi_status = &gHardwareIoReg_28;
    while ((*pi_status & 3U) != 0U) {
    }
}

static inline s32 jfgCartTest3ReadWord(s32 addr_offset) {
    volatile s32 *cart_word = (volatile s32 *)(uintptr_t)((u32)addr_offset | JFG_CART_TEST3_ADDR_BASE | JFG_CART_TEST3_KSEG1_BIT);
    return *cart_word;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B09_H */
