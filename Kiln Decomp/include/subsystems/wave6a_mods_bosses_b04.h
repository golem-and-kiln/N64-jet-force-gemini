#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B04_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B04_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for Mantis boss
 * split-fog GFX, homing missiles, and plasma bolts in
 * src/game/modules/bosses/mod_bosses_3_helpers.c (batch wave6a_mods_bosses_b04).
 */

/* Display list opcodes and fog/color constants used by Mantis rendering. */
#define JFG_MANTIS_GFX_SETFOGCOLOR        0xF8000000U
#define JFG_MANTIS_GFX_MOVEWORD_FOG       0xBC000008U
#define JFG_MANTIS_GFX_SETPRIMCOLOR       0xFA000000U
#define JFG_MANTIS_GFX_SETENVCOLOR        0xFB000000U
#define JFG_MANTIS_GFX_RDPPIPESYNC        0xE7000000U
#define JFG_MANTIS_GFX_VTX_BASE           0x04000000U
#define JFG_MANTIS_GFX_VTX_BOLT_HDR       0x0028003AU
#define JFG_MANTIS_GFX_TRI_BOLT           0x05310040U

#define JFG_MANTIS_FOG_DEFAULT_RANGE      0x05000500U
#define JFG_MANTIS_FOG_FLASH_WHITE        0xFFFFFFFFU
#define JFG_MANTIS_FOG_FLASH_GREEN        0x32FF32FFU
#define JFG_MANTIS_FOG_FLASH_RED          0xFF3232FFU
#define JFG_MANTIS_FOG_SCALE_NUM          0x1F400

/* Mantis split-part flash flags. */
#define JFG_MANTIS_PART_COUNT             6
#define JFG_MANTIS_FLASH_WHITE_BIT        0x40U
#define JFG_MANTIS_FLASH_GREEN_BIT        0x10U
#define JFG_MANTIS_FLASH_RED_BIT          0x04U

/* Mantis missile state machine modes and parameters. */
#define JFG_MANTIS_MISSILE_MODE_LAUNCH    0U
#define JFG_MANTIS_MISSILE_MODE_IGNITE    1U
#define JFG_MANTIS_MISSILE_MODE_HOMING    2U
#define JFG_MANTIS_MISSILE_MODE_EXPLODE   3U

#define JFG_MANTIS_MISSILE_FLAG_IGNITE    1
#define JFG_MANTIS_MISSILE_FLAG_HOMING    6
#define JFG_MANTIS_MISSILE_TURN_LIMIT     0x6000
#define JFG_MANTIS_MISSILE_DAMAGE         0x200
#define JFG_MANTIS_MISSILE_HIT_RADIUS     32.0f
#define JFG_MANTIS_MISSILE_THRUSTER_MAX   2.0f
#define JFG_MANTIS_MISSILE_LIGHT_THRESH   1.25f
#define JFG_MANTIS_MISSILE_LIGHT_SCALE    128.0f
#define JFG_MANTIS_MISSILE_CONE_ROT_X     ((s16)-0x8000)
#define JFG_MANTIS_MISSILE_CONE_RADIUS    20.0f
#define JFG_MANTIS_MISSILE_CONE_LENGTH    200.0f
#define JFG_MANTIS_MISSILE_CONE_SEGS      8
#define JFG_MANTIS_MISSILE_CONE_TEX0      0x10
#define JFG_MANTIS_MISSILE_CONE_MODE      6
#define JFG_MANTIS_MISSILE_SFX_IGNITE     0x00BAU
#define JFG_MANTIS_MISSILE_SFX_EXPLODE    0x0096U
#define JFG_MANTIS_MISSILE_SFX_FLAGS      4U
#define JFG_MANTIS_MISSILE_EXP_TYPE       3
#define JFG_MANTIS_MISSILE_EXP_SCALE      0x64
#define JFG_MANTIS_LIFETIME_TICKS_MULT    6

/* Mantis bolt parameters. */
#define JFG_MANTIS_BOLT_HIT_SHAPE_SPHERE  1
#define JFG_MANTIS_BOLT_HIT_GROUP         4
#define JFG_MANTIS_BOLT_HIT_RADIUS_XZ     80.0f
#define JFG_MANTIS_BOLT_HIT_RADIUS_Y      80.0f
#define JFG_MANTIS_BOLT_HIT_MASS          100.0f
#define JFG_MANTIS_BOLT_HIT_FLAGS         0x11U
#define JFG_MANTIS_BOLT_POLY_EXCLUDE      ((s32)0xCE002000U)
#define JFG_MANTIS_BOLT_TEX_MODE          0x207
#define JFG_MANTIS_BOLT_TRAIL_COUNT       5
#define JFG_MANTIS_BOLT_TRAIL_SCALE_0     0.5f
#define JFG_MANTIS_BOLT_TRAIL_SCALE_STEP  0.125f
#define JFG_MANTIS_BOLT_TRAIL_BACK_STEPS  4.0f
#define JFG_MANTIS_BOLT_TRAIL_ROLL_STEP   0x800
#define JFG_MANTIS_BOLT_PRIM_COLOR_STEP   0x3D
#define JFG_MANTIS_BOLT_PRIM_ALPHA_STEP   0x33
#define JFG_MANTIS_BOLT_EXP_TYPE          3
#define JFG_MANTIS_BOLT_EXP_SCALE         0x64

/* 8-byte display list command word pair. */
typedef struct JfgMantisGfxCmd {
    u32 word0;                          /* 0x00 */
    u32 word1;                          /* 0x04 */
} JfgMantisGfxCmd;

STATIC_ASSERT(sizeof(JfgMantisGfxCmd) == 8, "JfgMantisGfxCmd must be 8 bytes");

/* 10-byte model vertex record. */
typedef struct JfgMantisModelVtx {
    s16 x;                              /* 0x00 */
    s16 y;                              /* 0x02 */
    s16 z;                              /* 0x04 */
    u8 r;                               /* 0x06 */
    u8 g;                               /* 0x07 */
    u8 b;                               /* 0x08 */
    u8 a;                               /* 0x09 */
} JfgMantisModelVtx;

STATIC_ASSERT(sizeof(JfgMantisModelVtx) == 10, "JfgMantisModelVtx must be 10 bytes");

/* Attachment point record referencing a model vertex index. */
typedef struct JfgMantisAttachPoint {
    u16 vtx_idx;                        /* 0x00 */
} JfgMantisAttachPoint;

/* Model definition header slice used to locate thruster attachment vertices. */
typedef struct JfgMantisModel {
    u8 reserved_00[0x1C];               /* 0x00..0x1B */
    JfgMantisModelVtx *vertices;        /* 0x1C */
    u8 reserved_20[0x10];               /* 0x20..0x2F */
    JfgMantisAttachPoint *attach_points;/* 0x30 */
} JfgMantisModel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisModel, vertices) == 0x1C, "JfgMantisModel.vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisModel, attach_points) == 0x30, "JfgMantisModel.attach_points offset mismatch");
#endif

/* Model instance header referencing the shared model definition. */
typedef struct JfgMantisModelInst {
    JfgMantisModel *model;              /* 0x00 */
} JfgMantisModelInst;

/* Thruster light slot entry referenced via obj->light_slot (+0x78). */
typedef struct JfgMantisLight {
    u8 reserved_00[0x3B];               /* 0x00..0x3A */
    u8 intensity;                       /* 0x3B */
} JfgMantisLight;

STATIC_ASSERT(offsetof(JfgMantisLight, intensity) == 0x3B, "JfgMantisLight.intensity offset mismatch");

/* Mantis boss state slice storing per-part hit/flash flags. */
typedef struct JfgMantisBossState {
    u8 reserved_00[0x09];               /* 0x00..0x08 */
    u8 part_flash_flags[JFG_MANTIS_PART_COUNT]; /* 0x09..0x0E */
} JfgMantisBossState;

STATIC_ASSERT(offsetof(JfgMantisBossState, part_flash_flags) == 0x09, "JfgMantisBossState.part_flash_flags offset mismatch");

/* Mantis boss object slice accessed by mantisSplitGfx. */
typedef struct JfgMantisBossObj {
    u8 reserved_00[0x68];               /* 0x00..0x67 */
    JfgMantisBossState *state;          /* 0x68 */
} JfgMantisBossObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisBossObj, state) == 0x68, "JfgMantisBossObj.state offset mismatch");
#endif

/* Object hitbox descriptor layout (shared with hitVectorCheck ray input). */
typedef struct JfgMantisHitbox {
    s16 off_x;                          /* 0x00 */
    s16 off_y;                          /* 0x02 */
    s16 off_z;                          /* 0x04 */
    s16 health_06;                      /* 0x06 */
    u8 flags_08;                        /* 0x08 */
    s8 hit_group;                       /* 0x09 */
    u16 flags_0A;                       /* 0x0A */
    Vec3f pos;                          /* 0x0C */
    Vec3f prev_pos;                     /* 0x18 */
    f32 radius_xz;                      /* 0x24 */
    f32 radius_y;                       /* 0x28 */
    u8 reserved_2C[0x18];               /* 0x2C..0x43 */
} JfgMantisHitbox;

STATIC_ASSERT(offsetof(JfgMantisHitbox, health_06) == 0x06, "JfgMantisHitbox.health_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisHitbox, pos) == 0x0C, "JfgMantisHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisHitbox, prev_pos) == 0x18, "JfgMantisHitbox.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisHitbox, radius_xz) == 0x24, "JfgMantisHitbox.radius_xz offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisHitbox, radius_y) == 0x28, "JfgMantisHitbox.radius_y offset mismatch");

/* Target actor object referenced by homing missiles. */
typedef struct JfgMantisTargetObj {
    u8 reserved_00[0x4C];               /* 0x00..0x4B */
    JfgMantisHitbox *hitbox;            /* 0x4C */
} JfgMantisTargetObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisTargetObj, hitbox) == 0x4C, "JfgMantisTargetObj.hitbox offset mismatch");
#endif

/* Setup descriptor passed to mantismissileInit. */
typedef struct JfgMantisMissileSetup {
    u8 reserved_00[0x0A];               /* 0x00..0x09 */
    s16 rot_x;                          /* 0x0A */
    s16 rot_y;                          /* 0x0C */
    s16 rot_z;                          /* 0x0E */
    u8 scale_byte;                      /* 0x10 */
    s8 vel_y_byte;                      /* 0x11 */
    u16 speed_u16;                      /* 0x12 */
    s16 turn_rate_x;                    /* 0x14 */
    s16 turn_rate_y;                    /* 0x16 */
    s16 roll_rate;                      /* 0x18 */
    s16 lifetime_ticks;                 /* 0x1A */
    JfgMantisTargetObj *target_obj;     /* 0x1C */
} JfgMantisMissileSetup;

STATIC_ASSERT(offsetof(JfgMantisMissileSetup, rot_x) == 0x0A, "JfgMantisMissileSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileSetup, scale_byte) == 0x10, "JfgMantisMissileSetup.scale_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileSetup, speed_u16) == 0x12, "JfgMantisMissileSetup.speed_u16 offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileSetup, turn_rate_x) == 0x14, "JfgMantisMissileSetup.turn_rate_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileSetup, lifetime_ticks) == 0x1A, "JfgMantisMissileSetup.lifetime_ticks offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisMissileSetup, target_obj) == 0x1C, "JfgMantisMissileSetup.target_obj offset mismatch");
#endif

/* Runtime state block attached to a Mantis missile object (obj->state). */
typedef struct JfgMantisMissileState {
    u8 mode;                            /* 0x00 */
    u8 lifetime;                        /* 0x01 */
    u8 tex_scroll_a;                    /* 0x02 */
    u8 tex_scroll_b;                    /* 0x03 */
    f32 thruster_scale;                 /* 0x04 */
    OpaquePtr cone;                     /* 0x08 */
    f32 accel_blend;                    /* 0x0C */
    f32 max_speed;                      /* 0x10 */
    s16 turn_rate_x;                    /* 0x14 */
    s16 turn_rate_y;                    /* 0x16 */
    s16 roll_rate;                      /* 0x18 */
    s16 ang_vel_x;                      /* 0x1A */
    s16 ang_vel_y;                      /* 0x1C */
    s16 ang_vel_z;                      /* 0x1E */
    JfgMantisTargetObj *target_obj;     /* 0x20 */
} JfgMantisMissileState;

STATIC_ASSERT(offsetof(JfgMantisMissileState, thruster_scale) == 0x04, "JfgMantisMissileState.thruster_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileState, cone) == 0x08, "JfgMantisMissileState.cone offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisMissileState, accel_blend) == 0x0C, "JfgMantisMissileState.accel_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileState, max_speed) == 0x10, "JfgMantisMissileState.max_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileState, turn_rate_x) == 0x14, "JfgMantisMissileState.turn_rate_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileState, ang_vel_x) == 0x1A, "JfgMantisMissileState.ang_vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileState, target_obj) == 0x20, "JfgMantisMissileState.target_obj offset mismatch");
#endif

/* Mantis missile object instance layout. */
typedef struct JfgMantisMissileObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    Vec3f vel;                          /* 0x1C */
    u8 reserved_28[0x06];               /* 0x28..0x2D */
    s16 block_id;                       /* 0x2E */
    u8 reserved_30[0x38];               /* 0x30..0x67 */
    JfgMantisMissileState *state;       /* 0x68 */
    JfgMantisModelInst **models;        /* 0x6C */
    u8 reserved_70[0x08];               /* 0x70..0x77 */
    JfgMantisLight **light_slot;        /* 0x78 */
    u8 reserved_7C[0x08];               /* 0x7C..0x83 */
    s32 runtime_flags;                  /* 0x84 */
} JfgMantisMissileObj;

STATIC_ASSERT(offsetof(JfgMantisMissileObj, scale) == 0x08, "JfgMantisMissileObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileObj, pos) == 0x0C, "JfgMantisMissileObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileObj, vel) == 0x1C, "JfgMantisMissileObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileObj, block_id) == 0x2E, "JfgMantisMissileObj.block_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisMissileObj, state) == 0x68, "JfgMantisMissileObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileObj, models) == 0x6C, "JfgMantisMissileObj.models offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileObj, light_slot) == 0x78, "JfgMantisMissileObj.light_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisMissileObj, runtime_flags) == 0x84, "JfgMantisMissileObj.runtime_flags offset mismatch");
#endif

/* Setup descriptor passed to mantisboltInit. */
typedef struct JfgMantisBoltSetup {
    u8 reserved_00[0x0A];               /* 0x00..0x09 */
    u8 damage;                          /* 0x0A */
    u8 lifetime_ticks;                  /* 0x0B */
    s16 rot_x;                          /* 0x0C */
    s16 rot_y;                          /* 0x0E */
    f32 scale;                          /* 0x10 */
    f32 speed;                          /* 0x14 */
    OpaquePtr owner;                    /* 0x18 */
} JfgMantisBoltSetup;

STATIC_ASSERT(offsetof(JfgMantisBoltSetup, damage) == 0x0A, "JfgMantisBoltSetup.damage offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltSetup, rot_x) == 0x0C, "JfgMantisBoltSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltSetup, scale) == 0x10, "JfgMantisBoltSetup.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltSetup, speed) == 0x14, "JfgMantisBoltSetup.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltSetup, owner) == 0x18, "JfgMantisBoltSetup.owner offset mismatch");

/* Runtime state block attached to a Mantis plasma bolt object (obj->state). */
typedef struct JfgMantisBoltState {
    OpaquePtr owner;                    /* 0x00 */
    s16 lifetime;                       /* 0x04 */
    u8 damage;                          /* 0x06 */
    u8 hit_ground;                      /* 0x07 */
} JfgMantisBoltState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisBoltState, lifetime) == 0x04, "JfgMantisBoltState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltState, damage) == 0x06, "JfgMantisBoltState.damage offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltState, hit_ground) == 0x07, "JfgMantisBoltState.hit_ground offset mismatch");
#endif

/* Mantis plasma bolt object instance layout. */
typedef struct JfgMantisBoltObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    Vec3f vel;                          /* 0x1C */
    u8 reserved_28[0x24];               /* 0x28..0x4B */
    JfgMantisHitbox *hitbox;            /* 0x4C */
    u8 reserved_50[0x18];               /* 0x50..0x67 */
    JfgMantisBoltState *state;          /* 0x68 */
    OpaquePtr *textures;                /* 0x6C */
} JfgMantisBoltObj;

STATIC_ASSERT(offsetof(JfgMantisBoltObj, scale) == 0x08, "JfgMantisBoltObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltObj, pos) == 0x0C, "JfgMantisBoltObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltObj, vel) == 0x1C, "JfgMantisBoltObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisBoltObj, hitbox) == 0x4C, "JfgMantisBoltObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltObj, state) == 0x68, "JfgMantisBoltObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisBoltObj, textures) == 0x6C, "JfgMantisBoltObj.textures offset mismatch");
#endif

/* Track raycast result block populated by trackNearestIntersection. */
typedef struct JfgMantisTrackRayHit {
    OpaquePtr hit_obj;                  /* 0x00 */
    Vec3f hit_pos;                      /* 0x04 */
} JfgMantisTrackRayHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMantisTrackRayHit) == 0x10, "JfgMantisTrackRayHit must be 16 bytes");
#endif

/* Track intersection output block populated by trackGetIntersect. */
typedef struct JfgMantisTrackIntersectHit {
    OpaquePtr hit_obj;                  /* 0x00 */
    Vec3f normal;                       /* 0x04 */
    u8 reserved_10[0x18];               /* 0x10..0x27 */
} JfgMantisTrackIntersectHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMantisTrackIntersectHit) == 0x28, "JfgMantisTrackIntersectHit must be 40 bytes");
#endif

/* Zero-cast ABI adapters for display list emission and game_api.h calls. */
static inline void jfgMantisEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgMantisGfxCmd *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    cmd++;
    raw = cmd;
    *dl_cursor = raw;
}

static inline void jfgMantisTrackGetFog(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
    /*
     * trackGetFog declares s16 * for r/g/b in game_api.h, but its runtime
     * implementation writes one byte per channel via jfgFogWriteByteOut.
     */
    trackGetFog(
        cam_idx,
        out_near,
        out_far,
        out_max_near,
        (s16 *)(void *)out_r,
        (s16 *)(void *)out_g,
        (s16 *)(void *)out_b,
        out_wave_speed
    );
}

static inline s32 jfgMantisObjAddrWord(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline s32 *jfgMantisMtxWordPtr(s32 mtx_addr) {
    return (s32 *)(uintptr_t)(u32)mtx_addr;
}

static inline s32 jfgMantisF32ToS32Bits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 *jfgMantisConeAsS32Ptr(OpaquePtr cone_raw) {
    return cone_raw;
}

static inline f32 *jfgMantisObjAsF32Ptr(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline s32 *jfgMantisHitboxAsS32Ptr(JfgMantisHitbox *hb) {
    OpaquePtr raw = hb;
    return raw;
}

static inline BytePtr jfgMantisTargetAsBytePtr(JfgMantisTargetObj *target) {
    OpaquePtr raw = target;
    return raw;
}

static inline u32 jfgMantisRawAddrU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B04_H */
