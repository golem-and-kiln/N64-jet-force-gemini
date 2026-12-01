#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B07_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B07_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_14_ext.c and
 * src/game/modules/objects/mod_objects_14_helpers.c (batch wave8_mods_objects_b07).
 */

/* -------------------------------------------------------------------------- */
/* Glass pane and shard destruction constants & types (mod_101_glassdraw)     */
/* -------------------------------------------------------------------------- */

#define JFG_GLASS_SHARD_COUNT          40
#define JFG_GLASS_SHARD_VERTS          (JFG_GLASS_SHARD_COUNT * 3)
#define JFG_GLASS_RSP_VTX_CACHE_LIMIT  25
#define JFG_GLASS_TRI_DEFAULT_FLAG     0x40U
#define JFG_GLASS_ROT_VEL_RANGE        0x800
#define JFG_GLASS_ROT_VEL_MIN          0x100
#define JFG_GLASS_HITBOX_RADIUS        32.0f
#define JFG_GLASS_DEFAULT_HEALTH       0x100

/* 6-byte source triangle entry in gMod101_glassdraw_data_1 (3x [u8 x, u8 y]). */
typedef struct JfgGlassShardTriSrc {
    u8 xy[3][2]; /* 0x00..0x05 */
} JfgGlassShardTriSrc;

STATIC_ASSERT(sizeof(JfgGlassShardTriSrc) == 6, "JfgGlassShardTriSrc must be 6 bytes");

/* 10-byte F3DEX-like compact vertex used by glassDraw. */
typedef struct JfgGlassVtx {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 r;  /* 0x06 */
    u8 g;  /* 0x07 */
    u8 b;  /* 0x08 */
    u8 a;  /* 0x09 */
} JfgGlassVtx;

STATIC_ASSERT(sizeof(JfgGlassVtx) == 0x0A, "JfgGlassVtx must be 10 bytes");

/* 16-byte glass triangle descriptor. */
typedef struct JfgGlassTri {
    u8 flags;  /* 0x00 */
    u8 vtx[3]; /* 0x01..0x03 */
    s16 u0;    /* 0x04 */
    s16 v0;    /* 0x06 */
    s16 u1;    /* 0x08 */
    s16 v1;    /* 0x0A */
    s16 u2;    /* 0x0C */
    s16 v2;    /* 0x0E */
} JfgGlassTri;

STATIC_ASSERT(sizeof(JfgGlassTri) == 0x10, "JfgGlassTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgGlassTri, u0) == 0x04, "JfgGlassTri.u0 offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassTri, v2) == 0x0E, "JfgGlassTri.v2 offset mismatch");

/* 12-byte local shard vertex (2D offset + base UV). */
typedef struct JfgGlassShardVert {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    s16 u; /* 0x08 */
    s16 v; /* 0x0A */
} JfgGlassShardVert;

STATIC_ASSERT(sizeof(JfgGlassShardVert) == 0x0C, "JfgGlassShardVert must be 12 bytes");

/* 72-byte simulated glass shard record. */
typedef struct JfgGlassShard {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 rot_vel_x;              /* 0x06 */
    s16 rot_vel_y;              /* 0x08 */
    s16 rot_vel_z;              /* 0x0A */
    Vec3f pos;                  /* 0x0C..0x17 */
    Vec3f vel;                  /* 0x18..0x23 */
    JfgGlassShardVert verts[3]; /* 0x24..0x47 */
} JfgGlassShard;

STATIC_ASSERT(sizeof(JfgGlassShard) == 0x48, "JfgGlassShard must be 72 bytes");
STATIC_ASSERT(offsetof(JfgGlassShard, pos) == 0x0C, "JfgGlassShard.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassShard, vel) == 0x18, "JfgGlassShard.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassShard, verts) == 0x24, "JfgGlassShard.verts offset mismatch");

/* 0x1720-byte contiguous shard allocation (triangles, shards, double-buffered verts). */
typedef struct JfgGlassShardPool {
    JfgGlassTri tris[JFG_GLASS_SHARD_COUNT];             /* 0x0000..0x027F */
    JfgGlassShard shards[JFG_GLASS_SHARD_COUNT];         /* 0x0280..0x0DBF */
    JfgGlassVtx verts[2][JFG_GLASS_SHARD_VERTS];         /* 0x0DC0..0x171F */
} JfgGlassShardPool;

STATIC_ASSERT(sizeof(JfgGlassShardPool) == 0x1720, "JfgGlassShardPool must be 0x1720 bytes");
STATIC_ASSERT(offsetof(JfgGlassShardPool, shards) == 0x0280, "JfgGlassShardPool.shards offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassShardPool, verts) == 0x0DC0, "JfgGlassShardPool.verts offset mismatch");

typedef struct JfgGlassTex {
    u8 width;  /* 0x00 */
    u8 height; /* 0x01 */
} JfgGlassTex;

typedef struct JfgGlassTexSlot {
    JfgGlassTex *tex; /* 0x00 */
    u32 reserved_04;  /* 0x04 */
} JfgGlassTexSlot;

typedef struct JfgGlassModel {
    u8 reserved_00[0x18];      /* 0x00..0x17 */
    JfgGlassTexSlot *textures; /* 0x18 */
} JfgGlassModel;

typedef struct JfgGlassModelRef {
    JfgGlassModel *model; /* 0x00 */
} JfgGlassModelRef;

typedef struct JfgGlassDef {
    f32 base_scale; /* 0x00 */
} JfgGlassDef;

typedef struct JfgGlassState {
    JfgGlassTex *tex;                /* 0x00 */
    JfgGlassTri *pane_tris[2];       /* 0x04..0x0B */
    JfgGlassVtx *pane_verts;         /* 0x0C */
    JfgGlassShard *shards;           /* 0x10 */
    JfgGlassShardPool *shard_tris;   /* 0x14 */
    JfgGlassVtx *shard_verts[2];     /* 0x18..0x1F */
    JfgGlassTri pane_tri_data[2][2]; /* 0x20..0x5F */
} JfgGlassState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGlassState, pane_tris) == 0x04, "JfgGlassState.pane_tris offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassState, pane_verts) == 0x0C, "JfgGlassState.pane_verts offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassState, shards) == 0x10, "JfgGlassState.shards offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassState, shard_tris) == 0x14, "JfgGlassState.shard_tris offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassState, shard_verts) == 0x18, "JfgGlassState.shard_verts offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassState, pane_tri_data) == 0x20, "JfgGlassState.pane_tri_data offset mismatch");
#endif

typedef struct JfgGlassObj {
    s16 rot_x;                    /* 0x00 */
    s16 rot_y;                    /* 0x02 */
    s16 rot_z;                    /* 0x04 */
    s16 flags_06;                 /* 0x06 */
    f32 scale;                    /* 0x08 */
    Vec3f pos;                    /* 0x0C..0x17 */
    u8 reserved_18[0x28];         /* 0x18..0x3F */
    JfgGlassDef *def;             /* 0x40 */
    u8 reserved_44[0x24];         /* 0x44..0x67 */
    JfgGlassState *state;         /* 0x68 */
    JfgGlassModelRef **part_slots;/* 0x6C */
    u8 reserved_70[0x18];         /* 0x70..0x87 */
    s32 intact_timer;             /* 0x88 */
    s32 buf_idx;                  /* 0x8C */
} JfgGlassObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGlassObj, def) == 0x40, "JfgGlassObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassObj, state) == 0x68, "JfgGlassObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassObj, part_slots) == 0x6C, "JfgGlassObj.part_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassObj, intact_timer) == 0x88, "JfgGlassObj.intact_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassObj, buf_idx) == 0x8C, "JfgGlassObj.buf_idx offset mismatch");
#endif

typedef struct JfgGlassSetup {
    u8 reserved_00[0x0A]; /* 0x00..0x09 */
    s16 rot_x;            /* 0x0A */
    s16 rot_y;            /* 0x0C */
    s16 rot_z;            /* 0x0E */
    u8 scale_param;       /* 0x10 */
    u8 reserved_11;       /* 0x11 */
    u8 health_param;      /* 0x12 */
} JfgGlassSetup;

STATIC_ASSERT(offsetof(JfgGlassSetup, rot_x) == 0x0A, "JfgGlassSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassSetup, scale_param) == 0x10, "JfgGlassSetup.scale_param offset mismatch");
STATIC_ASSERT(offsetof(JfgGlassSetup, health_param) == 0x12, "JfgGlassSetup.health_param offset mismatch");

typedef struct JfgGlassCamera {
    s16 rot_x; /* 0x00 */
    s16 rot_y; /* 0x02 */
} JfgGlassCamera;

/* -------------------------------------------------------------------------- */
/* Hitfragment, Frog, Refuel & Cart DMA types (mod_objects_14_helpers.c)      */
/* -------------------------------------------------------------------------- */

#define JFG_CART_DMA_TEST_ROM_OFFSET    0xDC0
#define JFG_CART_DMA_TEST_SIZE          0x10
#define JFG_CART_DMA_MAGIC_HI           0xB06DA99EU
#define JFG_CART_DMA_MAGIC_LO           0x5A0B4670U

#define JFG_HITFRAG_SURF_WATER_MASK     0x2000
#define JFG_HITFRAG_SURF_IGNORE_MASK    0x8000
#define JFG_HITFRAG_SFX_IMPACT_DEFAULT  0x0F
#define JFG_HITFRAG_SFX_IMPACT_SOLID    0x16
#define JFG_HITFRAG_SFX_SPLASH          0x9E

#define JFG_FROG_HOP_DURATION           0x20
#define JFG_FROG_COOLDOWN_FRAMES        0x3C
#define JFG_FROG_SQUASH_WAIT_FRAMES     0x28
#define JFG_FROG_PLAYER_DETECT_RADIUS   96.0f
#define JFG_FROG_PLAYER_STOMP_RADIUS    40.0f
#define JFG_FROG_STOMP_DIST_SQ          1600.0f
#define JFG_FROG_FLEE_HOP_DIST          72.0f
#define JFG_FROG_GROUND_MASK            0x800

#define JFG_REFUEL_DETECT_RADIUS        300.0f
#define JFG_REFUEL_JETPACK_FLAG         4
#define JFG_REFUEL_HUD_TIMER_FRAMES     0x168
#define JFG_REFUEL_HITBOX_RADIUS        32.0f

typedef enum JfgHitFragOutcome {
    JFG_HITFRAG_FLYING       = 0,
    JFG_HITFRAG_HIT_SURFACE  = 1,
    JFG_HITFRAG_HIT_WATER    = 2,
    JFG_HITFRAG_HIT_DAMAGED  = 3,
    JFG_HITFRAG_EXPIRED      = 4
} JfgHitFragOutcome;

typedef enum JfgFrogMode {
    JFG_FROG_MODE_IDLE        = 0,
    JFG_FROG_MODE_HOPPING     = 1,
    JFG_FROG_MODE_SQUASH      = 2,
    JFG_FROG_MODE_SQUASH_WAIT = 3,
    JFG_FROG_MODE_UNSQUASH    = 4,
    JFG_FROG_MODE_FADE_OUT    = 5
} JfgFrogMode;

typedef struct JfgHitFragHitbox {
    u8 reserved_00[0x06]; /* 0x00..0x05 */
    s16 health_06;        /* 0x06 */
} JfgHitFragHitbox;

typedef struct JfgHitFragState {
    f32 gravity;  /* 0x00 */
    s16 lifetime; /* 0x04 */
    u8 spin_rate; /* 0x06 */
    u8 alpha;     /* 0x07 */
} JfgHitFragState;

STATIC_ASSERT(offsetof(JfgHitFragState, alpha) == 0x07, "JfgHitFragState.alpha offset mismatch");

typedef struct JfgHitFragObj {
    s16 rot_x;                 /* 0x00 */
    s16 rot_y;                 /* 0x02 */
    s16 rot_z;                 /* 0x04 */
    s16 flags_06;              /* 0x06 */
    f32 scale;                 /* 0x08 */
    Vec3f pos;                 /* 0x0C..0x17 */
    u8 reserved_18[4];         /* 0x18..0x1B */
    Vec3f vel;                 /* 0x1C..0x27 */
    u8 reserved_28[0x24];      /* 0x28..0x4B */
    JfgHitFragHitbox *hitbox;  /* 0x4C */
    u8 reserved_50[0x18];      /* 0x50..0x67 */
    JfgHitFragState *state;    /* 0x68 */
    u8 reserved_6C[0x18];      /* 0x6C..0x83 */
    s32 trigger_state;         /* 0x84 */
} JfgHitFragObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitFragObj, vel) == 0x1C, "JfgHitFragObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragObj, hitbox) == 0x4C, "JfgHitFragObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragObj, state) == 0x68, "JfgHitFragObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragObj, trigger_state) == 0x84, "JfgHitFragObj.trigger_state offset mismatch");
#endif

typedef struct JfgHitFragRayHit {
    s32 hit_flags;     /* 0x00 */
    Vec3f hit_pos;     /* 0x04..0x0F */
    Vec3f normal;      /* 0x10..0x1B */
    f32 plane_w;       /* 0x1C */
    f32 hit_dist;      /* 0x20 */
    s32 surface_flags; /* 0x24 */
    s32 surface_attr;  /* 0x28 */
} JfgHitFragRayHit;

STATIC_ASSERT(sizeof(JfgHitFragRayHit) == 0x2C, "JfgHitFragRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgHitFragRayHit, hit_pos) == 0x04, "JfgHitFragRayHit.hit_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragRayHit, surface_flags) == 0x24, "JfgHitFragRayHit.surface_flags offset mismatch");

typedef struct JfgHitFragLevel {
    u8 reserved_00[0xE2]; /* 0x00..0xE1 */
    u8 env_sound_type;    /* 0xE2 */
} JfgHitFragLevel;

STATIC_ASSERT(offsetof(JfgHitFragLevel, env_sound_type) == 0xE2, "JfgHitFragLevel.env_sound_type offset mismatch");

typedef struct JfgFrogSetup {
    u8 reserved_00[0x0A]; /* 0x00..0x09 */
    s16 roam_radius;      /* 0x0A */
    u8 despawn_on_hit;    /* 0x0C */
} JfgFrogSetup;

STATIC_ASSERT(offsetof(JfgFrogSetup, roam_radius) == 0x0A, "JfgFrogSetup.roam_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgFrogSetup, despawn_on_hit) == 0x0C, "JfgFrogSetup.despawn_on_hit offset mismatch");

typedef struct JfgFrogState {
    Vec3f home_pos;     /* 0x00..0x0B */
    f32 roam_radius;    /* 0x0C */
    f32 roam_radius_sq; /* 0x10 */
    u8 mode;            /* 0x14 */
    u8 despawn_on_hit;  /* 0x15 */
    s16 idle_timer;     /* 0x16 */
    s8 hop_timer;       /* 0x18 */
    s8 cooldown_timer;  /* 0x19 */
    s16 hop_yaw;        /* 0x1A */
    f32 hop_dist;       /* 0x1C */
    f32 hop_start_x;    /* 0x20 */
    f32 hop_start_z;    /* 0x24 */
    f32 hop_dx;         /* 0x28 */
    f32 hop_dz;         /* 0x2C */
    Vec3f scale_vec;    /* 0x30..0x3B */
    s32 alpha_3C;       /* 0x3C */
} JfgFrogState;

STATIC_ASSERT(offsetof(JfgFrogState, mode) == 0x14, "JfgFrogState.mode offset mismatch");
STATIC_ASSERT(offsetof(JfgFrogState, scale_vec) == 0x30, "JfgFrogState.scale_vec offset mismatch");
STATIC_ASSERT(offsetof(JfgFrogState, alpha_3C) == 0x3C, "JfgFrogState.alpha_3C offset mismatch");

typedef struct JfgFrogObj {
    s16 rot_x;             /* 0x00 */
    s16 rot_y;             /* 0x02 */
    s16 rot_z;             /* 0x04 */
    s16 flags_06;          /* 0x06 */
    f32 scale;             /* 0x08 */
    Vec3f pos;             /* 0x0C..0x17 */
    u8 reserved_18[4];     /* 0x18..0x1B */
    Vec3f vel;             /* 0x1C..0x27 */
    u8 reserved_28[0x12];  /* 0x28..0x39 */
    s8 part_index;         /* 0x3A */
    u8 reserved_3B[0x2D];  /* 0x3B..0x67 */
    JfgFrogState *state;   /* 0x68 */
    u8 reserved_6C[0x18];  /* 0x6C..0x83 */
    s32 trigger_state;     /* 0x84 */
} JfgFrogObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFrogObj, part_index) == 0x3A, "JfgFrogObj.part_index offset mismatch");
STATIC_ASSERT(offsetof(JfgFrogObj, state) == 0x68, "JfgFrogObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgFrogObj, trigger_state) == 0x84, "JfgFrogObj.trigger_state offset mismatch");
#endif

typedef struct JfgRefuelSetup {
    u8 reserved_00[0x0A]; /* 0x00..0x09 */
    u8 radius;            /* 0x0A */
    s8 min_y_offset;      /* 0x0B */
    s8 max_y_offset;      /* 0x0C */
    u8 max_fuel_seconds;  /* 0x0D */
    s8 charges;           /* 0x0E */
} JfgRefuelSetup;

STATIC_ASSERT(offsetof(JfgRefuelSetup, radius) == 0x0A, "JfgRefuelSetup.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgRefuelSetup, charges) == 0x0E, "JfgRefuelSetup.charges offset mismatch");

typedef struct JfgRefuelPlayerState {
    u8 reserved_00;           /* 0x00 */
    s8 ability_flags_01;      /* 0x01 */
    u8 reserved_02[0x58A];    /* 0x02..0x58B */
    s16 jetpack_fuel;         /* 0x58C */
    u8 reserved_58E[4];       /* 0x58E..0x591 */
    s16 jetpack_hud_timer;    /* 0x592 */
} JfgRefuelPlayerState;

STATIC_ASSERT(offsetof(JfgRefuelPlayerState, jetpack_fuel) == 0x58C, "JfgRefuelPlayerState.jetpack_fuel offset mismatch");
STATIC_ASSERT(offsetof(JfgRefuelPlayerState, jetpack_hud_timer) == 0x592, "JfgRefuelPlayerState.jetpack_hud_timer offset mismatch");

typedef struct JfgRefuelPlayerObj {
    u8 reserved_00[0x0C];        /* 0x00..0x0B */
    Vec3f pos;                   /* 0x0C..0x17 */
    u8 reserved_18[0x50];        /* 0x18..0x67 */
    JfgRefuelPlayerState *state; /* 0x68 */
} JfgRefuelPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRefuelPlayerObj, pos) == 0x0C, "JfgRefuelPlayerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgRefuelPlayerObj, state) == 0x68, "JfgRefuelPlayerObj.state offset mismatch");
#endif

typedef struct JfgRefuelState {
    f32 radius;                      /* 0x00 */
    f32 min_y;                       /* 0x04 */
    f32 max_y;                       /* 0x08 */
    JfgRefuelPlayerObj *last_player; /* 0x0C */
    s16 charges;                     /* 0x10 */
    s16 max_fuel;                    /* 0x12 */
    s32 reserved_14;                 /* 0x14 */
    s32 reserved_18;                 /* 0x18 */
    s8 reserved_1C;                  /* 0x1C */
} JfgRefuelState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRefuelState, last_player) == 0x0C, "JfgRefuelState.last_player offset mismatch");
STATIC_ASSERT(offsetof(JfgRefuelState, charges) == 0x10, "JfgRefuelState.charges offset mismatch");
STATIC_ASSERT(offsetof(JfgRefuelState, max_fuel) == 0x12, "JfgRefuelState.max_fuel offset mismatch");
#endif

typedef struct JfgRefuelObj {
    u8 reserved_00[0x0C]; /* 0x00..0x0B */
    Vec3f pos;            /* 0x0C..0x17 */
    u8 reserved_18[0x50]; /* 0x18..0x67 */
    JfgRefuelState *state;/* 0x68 */
    u8 reserved_6C[0x1C]; /* 0x6C..0x87 */
    s32 active_88;        /* 0x88 */
} JfgRefuelObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRefuelObj, state) == 0x68, "JfgRefuelObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgRefuelObj, active_88) == 0x88, "JfgRefuelObj.active_88 offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Zero-cast ABI adapters                                                     */
/* -------------------------------------------------------------------------- */

static inline const JfgGlassShardTriSrc *jfgGlassGetShardSources(void) {
    return (const JfgGlassShardTriSrc *)(OpaquePtr)&gMod101_glassdraw_data_1;
}

static inline JfgGlassVtx *jfgGlassGetPaneVerts(void) {
    return (JfgGlassVtx *)(OpaquePtr)&gMod101_glassdraw_data_3;
}

static inline void jfgGlassInitHitbox(
    JfgGlassObj *glass,
    s16 health,
    s8 shape,
    s8 group,
    f32 rad_xz,
    f32 rad_y,
    f32 mass,
    f32 impulse_scale,
    u16 flags
) {
    hitInitObjectHit(
        (f32 *)(OpaquePtr)glass,
        health,
        shape,
        group,
        0,
        0,
        0,
        rad_xz,
        rad_y,
        mass,
        impulse_scale,
        flags
    );
}

static inline void jfgRefuelInitHitbox(
    JfgRefuelObj *refuel,
    s16 health,
    s8 shape,
    s8 group,
    f32 rad_xz,
    f32 rad_y,
    f32 mass,
    f32 impulse_scale,
    u16 flags
) {
    hitInitObjectHit(
        (f32 *)(OpaquePtr)refuel,
        health,
        shape,
        group,
        0,
        0,
        0,
        rad_xz,
        rad_y,
        mass,
        impulse_scale,
        flags
    );
}

static inline s32 jfgFragTrackNearestIntersection(
    JfgHitFragObj *frag,
    Vec3f *start_pos,
    Vec3f *end_pos,
    JfgHitFragRayHit *out_hit
) {
    return trackNearestIntersection((s32)(intptr_t)frag, start_pos, end_pos, out_hit, 0, 0);
}

static inline const JfgHitFragLevel *jfgFragGetLevel(void) {
    return (const JfgHitFragLevel *)(OpaquePtr)levelGetLevel();
}

static inline void jfgFragPlaySndXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, handle_out);
}

static inline s32 jfgFrogHitPlayer(
    const Vec3f *pos,
    f32 radius,
    s32 ignore_y,
    JfgFrogObj **out_players
) {
    return hitPlayer(pos->x, pos->y, pos->z, radius, ignore_y, (s32)(intptr_t)out_players);
}

static inline s32 jfgRefuelHitPlayer(
    const Vec3f *pos,
    f32 radius,
    s32 ignore_y,
    JfgRefuelPlayerObj **out_players
) {
    return hitPlayer(pos->x, pos->y, pos->z, radius, ignore_y, (s32)(intptr_t)out_players);
}

static inline s32 jfgFrogTrackGetHeights(f32 x, f32 z, s32 exclude_flags, f32 ***out_heights) {
    BytePtr raw_hits = NULL;
    s32 count = trackGetHeights(x, z, exclude_flags, &raw_hits);
    *out_heights = (f32 **)(OpaquePtr)raw_hits;
    return count;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B07_H */
