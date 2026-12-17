#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B01_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B01_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/objects/anim_events_helpers.c, src/game/objects/anim_events_ops.c,
 * and src/game/objects/projectile_track_physics.c (batch wave4b_objects_b01).
 */

/* Object type dispatch table range (types 1..174). */
#define JFG_OBJ_TYPE_COUNT             0xAEU

/* State buffer alignment and dynamic sizing constants for objects_helper_21. */
#define JFG_OBJ_STATE_ALIGN_MASK       (~3)
#define JFG_OBJ_STATE_WORD_GUARD       4
#define JFG_OBJ_STATE_ALIGN8_BYTES     8
#define JFG_OBJ_STATE_ALIGN16_BYTES    0x10
#define JFG_OBJ_TYPE39_BASE_SIZE       0x30
#define JFG_OBJ_TYPE55_ENTRY_STRIDE    0x28
#define JFG_OBJ_TYPE55_BASE_SIZE       0x30

/* Physics simulation flags (JfgPhysState.flags). */
#define JFG_PHYS_FLAG_IN_LIQUID        0x01U
#define JFG_PHYS_FLAG_RESTING          0x02U
#define JFG_PHYS_FLAG_ATTACHED         0x04U
#define JFG_PHYS_FLAG_SLIDING          0x08U

/* Track collision, slope, audio, and event constants for objects_helper_24. */
#define JFG_PHYS_POLY_EXCLUDE_MASK     0xCE002000U
#define JFG_PHYS_HEIGHT_FLAGS          0x2000
#define JFG_PHYS_HIT_NO_BOUNCE         0x80U
#define JFG_PHYS_POLY_NO_REST          0x10U
#define JFG_PHYS_SURFACE_STEEP_SLOPE   3U
#define JFG_PHYS_SLOPE_SLIDE_SPEED     8.0f
#define JFG_PHYS_BOUNCE_MIN_SPEED      1.0f
#define JFG_PHYS_SND_PRIORITY          4U
#define JFG_PHYS_SND_VOL_MAX           127.0f
#define JFG_PHYS_EVENT_SOUND           0x01U
#define JFG_PHYS_EVENT_LAND            0x04U
#define JFG_PHYS_EVENT_PARAM_B         0x01U
#define JFG_PHYS_EVENT_TYPE_ID         0x47U

/* Collision bounds descriptor referenced at obj->def->col_bounds (+0x50). */
typedef struct JfgPhysColBounds {
    Vec3f offset;               /* 0x00 */
    f32 radius;                 /* 0x0C */
    u8 poly_mask;               /* 0x10 */
    u8 reserved_11[3];          /* 0x11..0x13 */
} JfgPhysColBounds;

STATIC_ASSERT(offsetof(JfgPhysColBounds, radius) == 0x0C, "JfgPhysColBounds.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysColBounds, poly_mask) == 0x10, "JfgPhysColBounds.poly_mask offset mismatch");
STATIC_ASSERT(sizeof(JfgPhysColBounds) == 0x14, "JfgPhysColBounds must be 20 bytes");

/* Physics parameters referenced at obj->def->phys_params (+0xD0). */
typedef struct JfgPhysParams {
    f32 air_gravity;            /* 0x00 */
    f32 air_max_speed;          /* 0x04 */
    f32 ground_gravity;         /* 0x08 */
    f32 ground_max_speed;       /* 0x0C */
    s32 trigger_flags;          /* 0x10 */
    u8 reserved_14[4];          /* 0x14..0x17 */
    f32 restitution;            /* 0x18 */
    u16 land_sfx_id;            /* 0x1C */
    u16 bounce_sfx_id;          /* 0x1E */
} JfgPhysParams;

STATIC_ASSERT(offsetof(JfgPhysParams, trigger_flags) == 0x10, "JfgPhysParams.trigger_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysParams, restitution) == 0x18, "JfgPhysParams.restitution offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysParams, land_sfx_id) == 0x1C, "JfgPhysParams.land_sfx_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysParams, bounce_sfx_id) == 0x1E, "JfgPhysParams.bounce_sfx_id offset mismatch");
STATIC_ASSERT(sizeof(JfgPhysParams) == 0x20, "JfgPhysParams must be 32 bytes");

/* Object definition header shared across objSetup, allocation, and physics. */
typedef struct JfgAnimObjDef {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    s16 obj_type;               /* 0x1C */
    u8 reserved_1E[0x32];       /* 0x1E..0x4F */
    JfgPhysColBounds *col_bounds; /* 0x50 */
    u8 reserved_54[0x7C];       /* 0x54..0xCF */
    JfgPhysParams *phys_params; /* 0xD0 */
} JfgAnimObjDef;

STATIC_ASSERT(offsetof(JfgAnimObjDef, obj_type) == 0x1C, "JfgAnimObjDef.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimObjDef, col_bounds) == 0x50, "JfgAnimObjDef.col_bounds offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjDef, phys_params) == 0xD0, "JfgAnimObjDef.phys_params offset mismatch");
#endif

/* Explosion/effect count descriptor referenced at obj->spawn_3C (+0x3C). */
typedef struct JfgAnimSpawn3C {
    u8 reserved_00[0x31];       /* 0x00..0x30 */
    u8 primary_count;           /* 0x31 */
    u8 secondary_count;         /* 0x32 */
    u8 reserved_33;             /* 0x33 */
} JfgAnimSpawn3C;

STATIC_ASSERT(offsetof(JfgAnimSpawn3C, primary_count) == 0x31, "JfgAnimSpawn3C.primary_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSpawn3C, secondary_count) == 0x32, "JfgAnimSpawn3C.secondary_count offset mismatch");

/* Linked sub-entry read by objects_helper_21 for obj_type == 55. */
typedef struct JfgAnimLink55Sub {
    u8 reserved_00[0x2D];       /* 0x00..0x2C */
    u8 item_count;              /* 0x2D */
} JfgAnimLink55Sub;

STATIC_ASSERT(offsetof(JfgAnimLink55Sub, item_count) == 0x2D, "JfgAnimLink55Sub.item_count offset mismatch");

typedef struct JfgAnimLink55Entry {
    JfgAnimLink55Sub *sub;      /* 0x00 */
} JfgAnimLink55Entry;

/* Object instance slice accessed by objSetup and objects_helper_21. */
typedef struct JfgAnimObj {
    u8 reserved_00[0x3A];       /* 0x00..0x39 */
    s8 owner_idx;               /* 0x3A */
    u8 reserved_3B;             /* 0x3B */
    JfgAnimSpawn3C *spawn_3C;   /* 0x3C */
    JfgAnimObjDef *def;         /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x12];       /* 0x4A..0x5B */
    OpaquePtr hit_model;        /* 0x5C */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    s32 state_addr;             /* 0x68 */
    JfgAnimLink55Entry **link_entries; /* 0x6C */
} JfgAnimObj;

STATIC_ASSERT(offsetof(JfgAnimObj, owner_idx) == 0x3A, "JfgAnimObj.owner_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimObj, spawn_3C) == 0x3C, "JfgAnimObj.spawn_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObj, def) == 0x40, "JfgAnimObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObj, obj_type) == 0x48, "JfgAnimObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObj, hit_model) == 0x5C, "JfgAnimObj.hit_model offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObj, state_addr) == 0x68, "JfgAnimObj.state_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObj, link_entries) == 0x6C, "JfgAnimObj.link_entries offset mismatch");
#endif

/* Moving platform transform state (double-buffered 4x4 matrices). */
typedef struct JfgPlatformMtxState {
    JfgMtx44Cols inv_mtx[2];    /* 0x00..0x7F */
    JfgMtx44Cols cur_mtx[2];    /* 0x80..0xFF */
    u8 reserved_100[0x28];      /* 0x100..0x127 */
    s16 prev_rot_x;             /* 0x128 */
    u8 reserved_12A;            /* 0x12A */
    u8 active_idx;              /* 0x12B */
    s16 active_flag;            /* 0x12C */
    u16 reserved_12E;           /* 0x12E */
} JfgPlatformMtxState;

STATIC_ASSERT(offsetof(JfgPlatformMtxState, cur_mtx) == 0x80, "JfgPlatformMtxState.cur_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlatformMtxState, prev_rot_x) == 0x128, "JfgPlatformMtxState.prev_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPlatformMtxState, active_idx) == 0x12B, "JfgPlatformMtxState.active_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlatformMtxState, active_flag) == 0x12C, "JfgPlatformMtxState.active_flag offset mismatch");

/* Parent platform object attached to a resting physics object. */
typedef struct JfgPhysParentObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x5A];       /* 0x02..0x5B */
    JfgPlatformMtxState *mtx_state; /* 0x5C */
} JfgPhysParentObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhysParentObj, mtx_state) == 0x5C, "JfgPhysParentObj.mtx_state offset mismatch");
#endif

/* Physics state block stored at obj->phys_state (+0x7C). */
typedef struct JfgPhysState {
    u8 flags;                   /* 0x00 */
    u8 reserved_01;             /* 0x01 */
    s16 hit_flag;               /* 0x02 */
    Vec3f hit_normal;           /* 0x04 */
    f32 ground_y;               /* 0x10 */
    f32 speed;                  /* 0x14 */
    s32 snd_handle;             /* 0x18 */
    JfgPhysParentObj *parent_obj; /* 0x1C */
    OpaquePtr ignore_obj;       /* 0x20 */
} JfgPhysState;

STATIC_ASSERT(offsetof(JfgPhysState, hit_flag) == 0x02, "JfgPhysState.hit_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysState, hit_normal) == 0x04, "JfgPhysState.hit_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysState, ground_y) == 0x10, "JfgPhysState.ground_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysState, speed) == 0x14, "JfgPhysState.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysState, snd_handle) == 0x18, "JfgPhysState.snd_handle offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhysState, parent_obj) == 0x1C, "JfgPhysState.parent_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysState, ignore_obj) == 0x20, "JfgPhysState.ignore_obj offset mismatch");
#endif

/* Physics-simulated object instance accessed by objects_helper_24. */
typedef struct JfgPhysObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[4];          /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C */
    u8 reserved_28[0x18];       /* 0x28..0x3F */
    JfgAnimObjDef *def;         /* 0x40 */
    u8 reserved_44[0x38];       /* 0x44..0x7B */
    JfgPhysState *phys_state;   /* 0x7C */
    u8 reserved_80[4];          /* 0x80..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgPhysObj;

STATIC_ASSERT(offsetof(JfgPhysObj, pos) == 0x0C, "JfgPhysObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysObj, vel) == 0x1C, "JfgPhysObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhysObj, def) == 0x40, "JfgPhysObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysObj, phys_state) == 0x7C, "JfgPhysObj.phys_state offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysObj, runtime_flags) == 0x84, "JfgPhysObj.runtime_flags offset mismatch");
#endif

/* 40-byte track intersection output struct populated by trackGetIntersect. */
typedef struct JfgPhysTrackHit {
    JfgPhysParentObj *hit_obj;  /* 0x00 */
    Vec3f normal;               /* 0x04 */
    u8 reserved_10[0x10];       /* 0x10..0x1F */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
} JfgPhysTrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPhysTrackHit) == 0x28, "JfgPhysTrackHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgPhysTrackHit, normal) == 0x04, "JfgPhysTrackHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysTrackHit, surface_flags) == 0x20, "JfgPhysTrackHit.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysTrackHit, surface_type) == 0x24, "JfgPhysTrackHit.surface_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPhysTrackHit, hit_flags) == 0x25, "JfgPhysTrackHit.hit_flags offset mismatch");
#endif

/* Zero-cast ABI bridging helpers matching game_api.h signatures. */
static inline s32 jfgObjToS32Addr(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline s32 jfgF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgSndHandleToOpaque(s32 snd_handle) {
    return (OpaquePtr)(intptr_t)snd_handle;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B01_H */
