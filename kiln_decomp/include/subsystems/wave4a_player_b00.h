#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B00_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B00_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/player/floyd_companion.c and src/game/player/floyd_companion_6.c
 * (batch wave4a_player_b00).
 */

/* Water bubble flags and constants. */
#define JFG_BUBBLE_FLAG_ABOVE_CAM      0x0008
#define JFG_BUBBLE_FLAG_CLEAR_MASK     0xFFF7
#define JFG_BUBBLE_TRIGGER_POP         2

/* Invisibility pickup timing, fade, and audio constants. */
#define JFG_INVIS_SECS_TO_TICKS        60
#define JFG_INVIS_HIT_RADIUS           40.0f
#define JFG_INVIS_MAX_HIT_PLAYERS      10
#define JFG_INVIS_FADE_RATE_SHIFT      4
#define JFG_INVIS_ALPHA_MAX            0xFF
#define JFG_INVIS_SND_PICKUP           0x8A
#define JFG_INVIS_RUNLINK_EFFECT_ID    0x88

/* Shockwave geometry, table, and animation constants. */
#define JFG_SHOCKWAVE_OBJ_TYPE         0x73
#define JFG_SHOCKWAVE_SIZE_FLAGS       0x22
#define JFG_SHOCKWAVE_NUM_SEGMENTS     10
#define JFG_SHOCKWAVE_RING_VERTS       40
#define JFG_SHOCKWAVE_ANGLE_STEP       0x1999
#define JFG_SHOCKWAVE_ALPHA_SHIFT      8
#define JFG_SHOCKWAVE_UV_HALF_SCALE    8
#define JFG_SHOCKWAVE_UV_CENTER_SCALE  16
#define JFG_SHOCKWAVE_DEFAULT_RGBA     0xFFU

/* Explosion sprite constants. */
#define JFG_EXPSPRITE_ALPHA_MAX        0xFF

/* Player knockback clamp threshold. */
#define JFG_KNOCKBACK_MIN_ABS_Y        1.5f

/* Player controller init constants. */
#define JFG_PLAYER_MAX_AIMLOCKS        6
#define JFG_PLAYER_MAX_CONES           4
#define JFG_PLAYER_MAX_RIG_PARTS       8
#define JFG_PLAYER_HEALTH_CAP_INIT     0x1000
#define JFG_PLAYER_FLAGS_CLEAR_REINIT  0xFBFF
#define JFG_PLAYER_CHAR_COUNT          8
#define JFG_PLAYER_CHAR_MASK           3
#define JFG_PLAYER_ANIM_DEFAULT        0x10
#define JFG_PLAYER_ANIM_LUPUS          9
#define JFG_PLAYER_SHADOW_MODE         2
#define JFG_PLAYER_SHADOW_FLAGS        0x11U
#define JFG_PLAYER_SHADOW_HEIGHT       (-1.0f)
#define JFG_PLAYER_CAM_TARGET_Z        (-48.0f)
#define JFG_PLAYER_AUX_OBJ_TYPE        0xAC
#define JFG_PLAYER_AUX_OBJ_FLAGS       0x0C
#define JFG_PLAYER_CONE_RND_MIN        (-0x80)
#define JFG_PLAYER_CONE_RND_MAX        0x7F
#define JFG_PLAYER_CAMLIGHT_RAD        0xFA
#define JFG_PLAYER_OBJLIGHT_RAD        0x96

/* Camera list entry read by waterbubbleControl. */
typedef struct JfgBubbleCamEntry {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
} JfgBubbleCamEntry;

STATIC_ASSERT(offsetof(JfgBubbleCamEntry, pos) == 0x0C, "JfgBubbleCamEntry.pos offset mismatch");

/* Water bubble state (obj->state_ptr). */
typedef struct JfgWaterBubbleState {
    f32 target_scale;           /* 0x00 */
    f32 scale_progress;         /* 0x04 */
    f32 target_vel_y;           /* 0x08 */
    f32 water_surface_y;        /* 0x0C */
} JfgWaterBubbleState;

STATIC_ASSERT(sizeof(JfgWaterBubbleState) == 0x10, "JfgWaterBubbleState must be 16 bytes");

/* Water bubble object layout (velocity at +0x1C..+0x24). */
typedef struct JfgWaterBubbleObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[4];          /* 0x18..0x1B */
    Vec3f velocity;             /* 0x1C */
    u8 reserved_28[0x40];       /* 0x28..0x67 */
    JfgWaterBubbleState *state; /* 0x68 */
    OpaquePtr link_6C;          /* 0x6C */
    u8 reserved_70[0x14];       /* 0x70..0x83 */
    s32 pop_flag;               /* 0x84 */
} JfgWaterBubbleObj;

STATIC_ASSERT(offsetof(JfgWaterBubbleObj, flags_06) == 0x06, "JfgWaterBubbleObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBubbleObj, scale) == 0x08, "JfgWaterBubbleObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBubbleObj, pos) == 0x0C, "JfgWaterBubbleObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBubbleObj, velocity) == 0x1C, "JfgWaterBubbleObj.velocity offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWaterBubbleObj, state) == 0x68, "JfgWaterBubbleObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBubbleObj, pop_flag) == 0x84, "JfgWaterBubbleObj.pop_flag offset mismatch");
#endif

/* Invisibility pickup placement definition. */
typedef struct JfgInvisibilityDef {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s8 duration_secs;           /* 0x0A */
    s8 respawn_secs;            /* 0x0B */
} JfgInvisibilityDef;

STATIC_ASSERT(offsetof(JfgInvisibilityDef, duration_secs) == 0x0A, "JfgInvisibilityDef.duration_secs offset mismatch");
STATIC_ASSERT(offsetof(JfgInvisibilityDef, respawn_secs) == 0x0B, "JfgInvisibilityDef.respawn_secs offset mismatch");

/* Invisibility pickup object with inline state fields at +0x88..+0x8F. */
typedef struct JfgInvisibilityObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x70];       /* 0x18..0x87 */
    s16 duration_ticks;         /* 0x88 */
    s16 respawn_ticks;          /* 0x8A */
    s16 cooldown_timer;         /* 0x8C */
    s16 fade_alpha;             /* 0x8E */
} JfgInvisibilityObj;

STATIC_ASSERT(offsetof(JfgInvisibilityObj, pos) == 0x0C, "JfgInvisibilityObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgInvisibilityObj, duration_ticks) == 0x88, "JfgInvisibilityObj.duration_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgInvisibilityObj, respawn_ticks) == 0x8A, "JfgInvisibilityObj.respawn_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgInvisibilityObj, cooldown_timer) == 0x8C, "JfgInvisibilityObj.cooldown_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgInvisibilityObj, fade_alpha) == 0x8E, "JfgInvisibilityObj.fade_alpha offset mismatch");

/* Player state slice modified when collecting an invisibility pickup. */
typedef struct JfgInvisPlayerState {
    u8 reserved_00[0x10E];      /* 0x00..0x10D */
    s16 invis_timer;            /* 0x10E */
} JfgInvisPlayerState;

STATIC_ASSERT(offsetof(JfgInvisPlayerState, invis_timer) == 0x10E, "JfgInvisPlayerState.invis_timer offset mismatch");

/* Generic player hit-result object returned by hitPlayer. */
typedef struct JfgHitPlayerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgInvisPlayerState *state; /* 0x68 */
} JfgHitPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitPlayerObj, state) == 0x68, "JfgHitPlayerObj.state offset mismatch");
#endif

/* Shockwave setup descriptor passed to objSetupObject and shockwaveInit. */
typedef struct JfgShockwaveSetupDesc {
    s16 type_id;                /* 0x00 */
    s8 size_flags;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_y;                  /* 0x0A */
    s16 inner_radius;           /* 0x0C */
    s16 outer_radius;           /* 0x0E */
    s16 inner_vel;              /* 0x10 */
    s16 outer_vel;              /* 0x12 */
    s16 inner_accel;            /* 0x14 */
    s16 outer_accel;            /* 0x16 */
    s16 delay_ticks;            /* 0x18 */
    s16 tex_id;                 /* 0x1A */
    u16 fade_rate;              /* 0x1C */
    u8 cycle_id_inner;          /* 0x1E */
    u8 cycle_id_outer;          /* 0x1F */
    u8 initial_alpha;           /* 0x20 */
    u8 reserved_21[3];          /* 0x21..0x23 */
} JfgShockwaveSetupDesc;

STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, size_flags) == 0x02, "JfgShockwaveSetupDesc.size_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, pos_x) == 0x04, "JfgShockwaveSetupDesc.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, rot_y) == 0x0A, "JfgShockwaveSetupDesc.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, inner_radius) == 0x0C, "JfgShockwaveSetupDesc.inner_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, delay_ticks) == 0x18, "JfgShockwaveSetupDesc.delay_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, fade_rate) == 0x1C, "JfgShockwaveSetupDesc.fade_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveSetupDesc, initial_alpha) == 0x20, "JfgShockwaveSetupDesc.initial_alpha offset mismatch");

/* 10-byte vertex used in shockwave ring meshes and model vertex tables. */
typedef struct JfgRingVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgRingVertex;

STATIC_ASSERT(sizeof(JfgRingVertex) == 10, "JfgRingVertex must be 10 bytes");

/* Paired outer + inner ring vertices per angular segment (20 bytes). */
typedef struct JfgShockwaveSegPair {
    JfgRingVertex outer;        /* 0x00 */
    JfgRingVertex inner;        /* 0x0A */
} JfgShockwaveSegPair;

STATIC_ASSERT(sizeof(JfgShockwaveSegPair) == 0x14, "JfgShockwaveSegPair must be 20 bytes");

/* 16-byte colour cycle block embedded in shockwave and expsprite state. */
typedef struct JfgCompColourCycle {
    s32 step_index;             /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 r;                       /* 0x08 */
    u8 g;                       /* 0x09 */
    u8 b;                       /* 0x0A */
    u8 a;                       /* 0x0B */
    OpaquePtr table;            /* 0x0C */
} JfgCompColourCycle;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgCompColourCycle) == 0x10, "JfgCompColourCycle must be 16 bytes");
#endif

/* Minimal texture header slice read by shockwaveControl. */
typedef struct JfgShockwaveTexHeader {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
} JfgShockwaveTexHeader;

/* 16-byte triangle UV entry in gEngineStateVar_103. */
typedef struct JfgShockwaveTri {
    u8 flags;                   /* 0x00 */
    u8 v_indices[3];            /* 0x01..0x03 */
    s16 tex_coords[6];          /* 0x04..0x0F */
} JfgShockwaveTri;

STATIC_ASSERT(sizeof(JfgShockwaveTri) == 0x10, "JfgShockwaveTri must be 16 bytes");

/* Shockwave runtime state (obj->state_ptr). */
typedef struct JfgShockwaveState {
    union {
        JfgRingVertex verts[JFG_SHOCKWAVE_RING_VERTS];
        JfgShockwaveSegPair rings[2][JFG_SHOCKWAVE_NUM_SEGMENTS];
    } mesh;                     /* 0x000..0x18F */
    JfgShockwaveTexHeader *texture; /* 0x190 */
    f32 inner_radius;           /* 0x194 */
    f32 outer_radius;           /* 0x198 */
    f32 inner_vel;              /* 0x19C */
    f32 outer_vel;              /* 0x1A0 */
    f32 inner_accel;            /* 0x1A4 */
    f32 outer_accel;            /* 0x1A8 */
    JfgCompColourCycle cycle_inner; /* 0x1AC */
    JfgCompColourCycle cycle_outer; /* 0x1BC */
    s32 tex_anim_frame;         /* 0x1CC */
    s32 tex_anim_timer;         /* 0x1D0 */
    u16 alpha_fixed;            /* 0x1D4 */
    u16 fade_rate;              /* 0x1D6 */
    s16 delay_ticks;            /* 0x1D8 */
    u8 buf_index;               /* 0x1DA */
} JfgShockwaveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShockwaveState, texture) == 0x190, "JfgShockwaveState.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, inner_radius) == 0x194, "JfgShockwaveState.inner_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, cycle_inner) == 0x1AC, "JfgShockwaveState.cycle_inner offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, cycle_outer) == 0x1BC, "JfgShockwaveState.cycle_outer offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, tex_anim_frame) == 0x1CC, "JfgShockwaveState.tex_anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, alpha_fixed) == 0x1D4, "JfgShockwaveState.alpha_fixed offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, delay_ticks) == 0x1D8, "JfgShockwaveState.delay_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgShockwaveState, buf_index) == 0x1DA, "JfgShockwaveState.buf_index offset mismatch");
#endif

/* Shockwave object header. */
typedef struct JfgShockwaveObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    u8 reserved_08[0x34];       /* 0x08..0x3B */
    s32 anim_timer;             /* 0x3C */
    u8 reserved_40[0x28];       /* 0x40..0x67 */
    JfgShockwaveState *state;   /* 0x68 */
} JfgShockwaveObj;

STATIC_ASSERT(offsetof(JfgShockwaveObj, anim_timer) == 0x3C, "JfgShockwaveObj.anim_timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShockwaveObj, state) == 0x68, "JfgShockwaveObj.state offset mismatch");
#endif

/* Explosion sprite definition passed to expspriteInit. */
typedef struct JfgExpSpriteDef {
    u8 reserved_00[4];          /* 0x00..0x03 */
    s16 vel_x;                  /* 0x04 */
    s16 vel_y;                  /* 0x06 */
    s16 vel_z;                  /* 0x08 */
    u8 reserved_0A[2];          /* 0x0A..0x0B */
    s16 hold_frames;            /* 0x0C */
    s16 sprite_id;              /* 0x0E */
    u8 reserved_10[2];          /* 0x10..0x11 */
    u16 scale_u16;              /* 0x12 */
    u8 fade_out_rate;           /* 0x14 */
    u8 fade_in_rate;            /* 0x15 */
    u8 anim_flags;              /* 0x16 */
    u8 cycle_id_prim;           /* 0x17 */
    u8 cycle_id_env;            /* 0x18 */
    u8 reserved_19;             /* 0x19 */
    u16 rot_z_speed;            /* 0x1A */
} JfgExpSpriteDef;

STATIC_ASSERT(offsetof(JfgExpSpriteDef, hold_frames) == 0x0C, "JfgExpSpriteDef.hold_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteDef, sprite_id) == 0x0E, "JfgExpSpriteDef.sprite_id offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteDef, scale_u16) == 0x12, "JfgExpSpriteDef.scale_u16 offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteDef, fade_out_rate) == 0x14, "JfgExpSpriteDef.fade_out_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteDef, rot_z_speed) == 0x1A, "JfgExpSpriteDef.rot_z_speed offset mismatch");

/* Explosion sprite runtime state (obj->state_ptr). */
typedef struct JfgExpSpriteState {
    s16 dir_x;                  /* 0x00 */
    s16 dir_y;                  /* 0x02 */
    s16 dir_z;                  /* 0x04 */
    s16 elapsed_frames;         /* 0x06 */
    u8 alpha;                   /* 0x08 */
    u8 anim_flags;              /* 0x09 */
    u8 reserved_0A[6];          /* 0x0A..0x0F */
    JfgCompColourCycle cycle_prim; /* 0x10 */
    JfgCompColourCycle cycle_env;  /* 0x20 */
    JfgExpSpriteDef *def;       /* 0x30 */
} JfgExpSpriteState;

STATIC_ASSERT(offsetof(JfgExpSpriteState, elapsed_frames) == 0x06, "JfgExpSpriteState.elapsed_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteState, alpha) == 0x08, "JfgExpSpriteState.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteState, anim_flags) == 0x09, "JfgExpSpriteState.anim_flags offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgExpSpriteState, cycle_prim) == 0x10, "JfgExpSpriteState.cycle_prim offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteState, cycle_env) == 0x20, "JfgExpSpriteState.cycle_env offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteState, def) == 0x30, "JfgExpSpriteState.def offset mismatch");
#endif

/* Explosion sprite object layout. */
typedef struct JfgExpSpriteObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x0D];       /* 0x2C..0x38 */
    u8 alpha;                   /* 0x39 */
    u8 reserved_3A[2];          /* 0x3A..0x3B */
    s32 anim_timer;             /* 0x3C */
    u8 reserved_40[0x28];       /* 0x40..0x67 */
    JfgExpSpriteState *state;   /* 0x68 */
    BytePtr *sprite_slot;       /* 0x6C */
} JfgExpSpriteObj;

STATIC_ASSERT(offsetof(JfgExpSpriteObj, anim_frame) == 0x28, "JfgExpSpriteObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteObj, alpha) == 0x39, "JfgExpSpriteObj.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteObj, anim_timer) == 0x3C, "JfgExpSpriteObj.anim_timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgExpSpriteObj, state) == 0x68, "JfgExpSpriteObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgExpSpriteObj, sprite_slot) == 0x6C, "JfgExpSpriteObj.sprite_slot offset mismatch");
#endif

/* Radial blast parameters read by player_helper_23. */
typedef struct JfgKnockbackBlast {
    Vec3f pos;                  /* 0x00 */
    f32 radius;                 /* 0x0C */
    f32 inv_radius_angle;       /* 0x10 */
    f32 damage;                 /* 0x14 */
} JfgKnockbackBlast;

STATIC_ASSERT(offsetof(JfgKnockbackBlast, inv_radius_angle) == 0x10, "JfgKnockbackBlast.inv_radius_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgKnockbackBlast, damage) == 0x14, "JfgKnockbackBlast.damage offset mismatch");

/* 52-byte sub-hitbox entry referenced by JfgHitboxTarget. */
typedef struct JfgSubHitbox {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    f32 radius;                 /* 0x24 */
    u8 reserved_28[0x0C];       /* 0x28..0x33 */
} JfgSubHitbox;

STATIC_ASSERT(sizeof(JfgSubHitbox) == 0x34, "JfgSubHitbox must be 52 bytes");
STATIC_ASSERT(offsetof(JfgSubHitbox, pos) == 0x0C, "JfgSubHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSubHitbox, radius) == 0x24, "JfgSubHitbox.radius offset mismatch");

/* Target hitbox state passed to player_helper_24. */
typedef struct JfgHitboxTarget {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    f32 radius;                 /* 0x24 */
    u8 reserved_28[0x0A];       /* 0x28..0x31 */
    s16 sub_hitbox_count;       /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgSubHitbox *sub_hitboxes; /* 0x40 */
} JfgHitboxTarget;

STATIC_ASSERT(offsetof(JfgHitboxTarget, pos) == 0x0C, "JfgHitboxTarget.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitboxTarget, radius) == 0x24, "JfgHitboxTarget.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgHitboxTarget, sub_hitbox_count) == 0x32, "JfgHitboxTarget.sub_hitbox_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitboxTarget, sub_hitboxes) == 0x40, "JfgHitboxTarget.sub_hitboxes offset mismatch");
#endif

/* Aimlock target object cleared by controlClearAimlocks. */
typedef struct JfgAimlockTargetObj {
    u8 reserved_00[0x93];       /* 0x00..0x92 */
    s8 aimlock_slots[4];        /* 0x93..0x96 */
} JfgAimlockTargetObj;

STATIC_ASSERT(offsetof(JfgAimlockTargetObj, aimlock_slots) == 0x93, "JfgAimlockTargetObj.aimlock_slots offset mismatch");

/* Companion object linked at JfgPlayerCtrlState.companion_obj_1A0. */
typedef struct JfgPlayerCompanionState {
    u8 reserved_00[0xA0];       /* 0x00..0x9F */
    s32 active_flag_A0;         /* 0xA0 */
} JfgPlayerCompanionState;

typedef struct JfgPlayerCompanionObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgPlayerCompanionState *state; /* 0x68 */
} JfgPlayerCompanionObj;

/* Setup descriptor passed to controlPlayerInit. */
typedef struct JfgPlayerInitDesc {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_z;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_x;                  /* 0x0E */
    u8 player_idx;              /* 0x10 */
    u8 character_id;            /* 0x11 */
} JfgPlayerInitDesc;

STATIC_ASSERT(offsetof(JfgPlayerInitDesc, rot_z) == 0x0A, "JfgPlayerInitDesc.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerInitDesc, rot_y) == 0x0C, "JfgPlayerInitDesc.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerInitDesc, rot_x) == 0x0E, "JfgPlayerInitDesc.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerInitDesc, player_idx) == 0x10, "JfgPlayerInitDesc.player_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerInitDesc, character_id) == 0x11, "JfgPlayerInitDesc.character_id offset mismatch");

/* Union buffer matching controlPlayerInit's s32 * ABI parameter without pointer casts. */
typedef union JfgPlayerInitDescBuf {
    JfgPlayerInitDesc desc;
    s32 raw_words[5];
} JfgPlayerInitDescBuf;

/* Game character profile entry returned by mainGetGameCharacter. */
typedef struct JfgGameCharProfile {
    s16 health_00;              /* 0x00 */
    s16 max_health_units;       /* 0x02 */
    u16 flags_04;               /* 0x04 */
    u8 reserved_06[6];          /* 0x06..0x0B */
    s16 weapon_cap_0C;          /* 0x0C */
    s16 weapon_cap_0E;          /* 0x0E */
    s16 weapon_cap_10;          /* 0x10 */
    u8 reserved_12[0x5E];       /* 0x12..0x6F */
    u8 char_byte_70;            /* 0x70 */
} JfgGameCharProfile;

STATIC_ASSERT(offsetof(JfgGameCharProfile, flags_04) == 0x04, "JfgGameCharProfile.flags_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharProfile, weapon_cap_0C) == 0x0C, "JfgGameCharProfile.weapon_cap_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharProfile, char_byte_70) == 0x70, "JfgGameCharProfile.char_byte_70 offset mismatch");

/* Rig part and rig descriptor referenced by JfgPlayerCtrlState.rig. */
typedef struct JfgCtrlRigPart {
    Vec3f base_pos;             /* 0x00 */
} JfgCtrlRigPart;

typedef struct JfgCtrlRig {
    JfgCtrlRigPart **parts;     /* 0x00 */
    u8 rig_flag_04;                 /* 0x04 */
} JfgCtrlRig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCtrlRig, rig_flag_04) == 0x04, "JfgCtrlRig.rig_flag_04 offset mismatch");
#endif

/* 16-byte jetpack exhaust cone config entry in gEngineDataVar_117. */
typedef struct JfgJetpackConeCfg {
    u8 cone_count;              /* 0x00 */
    u8 attach_start_idx;        /* 0x01 */
    s16 cone_arg_02;            /* 0x02 */
    s16 cone_arg_04;            /* 0x04 */
    s16 cone_arg_06;            /* 0x06 */
    s16 cone_arg_08;            /* 0x08 */
    s16 cone_arg_0A;            /* 0x0A */
    s16 cone_arg_0C;            /* 0x0C */
    s16 cone_arg_0E;            /* 0x0E */
} JfgJetpackConeCfg;

STATIC_ASSERT(sizeof(JfgJetpackConeCfg) == 0x10, "JfgJetpackConeCfg must be 16 bytes");

/* Model attachment point and model slice read during cone allocation. */
typedef struct JfgCtrlAttachPoint {
    u16 vtx_idx;                /* 0x00 */
    u16 bone_idx;               /* 0x02 */
} JfgCtrlAttachPoint;

STATIC_ASSERT(sizeof(JfgCtrlAttachPoint) == 4, "JfgCtrlAttachPoint must be 4 bytes");

typedef struct JfgCtrlModel {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    JfgRingVertex *vertices;    /* 0x1C */
    u8 reserved_20[0x10];       /* 0x20..0x2F */
    JfgCtrlAttachPoint *attach_points; /* 0x30 */
} JfgCtrlModel;

typedef struct JfgCtrlModelSlot {
    JfgCtrlModel *model;        /* 0x00 */
} JfgCtrlModelSlot;

/* Shadow/collision state slice referenced by JfgCtrlPlayerObj.shadow. */
typedef struct JfgCtrlShadowState {
    u8 reserved_00[6];          /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
    u8 reserved_08;             /* 0x08 */
    s8 mode_09;                 /* 0x09 */
    u16 flags_0A;               /* 0x0A */
    u8 reserved_0C[0x28];       /* 0x0C..0x33 */
    f32 height_34;              /* 0x34 */
} JfgCtrlShadowState;

STATIC_ASSERT(offsetof(JfgCtrlShadowState, health_06) == 0x06, "JfgCtrlShadowState.health_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlShadowState, mode_09) == 0x09, "JfgCtrlShadowState.mode_09 offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlShadowState, flags_0A) == 0x0A, "JfgCtrlShadowState.flags_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlShadowState, height_34) == 0x34, "JfgCtrlShadowState.height_34 offset mismatch");

/* Camera target state at gEngineStateVar_164. */
typedef struct JfgPlayerCamTarget {
    u8 reserved_00[6];          /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    u8 reserved_08[0x0C];       /* 0x08..0x13 */
    Vec3f offset;               /* 0x14 */
} JfgPlayerCamTarget;

STATIC_ASSERT(offsetof(JfgPlayerCamTarget, flags_06) == 0x06, "JfgPlayerCamTarget.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamTarget, offset) == 0x14, "JfgPlayerCamTarget.offset offset mismatch");

/* Camera light descriptor passed to camlightAdd by controlPlayerInit. */
typedef struct JfgCtrlCamLightDesc {
    s8 active;                  /* 0x00 */
    s8 pad_01;                 /* 0x01 */
    s16 rot_x;                  /* 0x02 */
    s16 rot_y;                  /* 0x04 */
    s16 rot_z;                  /* 0x06 */
    Vec3f offset;               /* 0x08 */
    s8 r;                       /* 0x14 */
    s8 g;                       /* 0x15 */
    s8 b;                       /* 0x16 */
    s8 a;                       /* 0x17 */
    s16 sprite_id;              /* 0x18 */
    s16 radius_x;               /* 0x1A */
    s16 radius_y;               /* 0x1C */
    s8 joint_idx;               /* 0x1E */
    s8 init_visible;            /* 0x1F */
} JfgCtrlCamLightDesc;

STATIC_ASSERT(sizeof(JfgCtrlCamLightDesc) == 0x20, "JfgCtrlCamLightDesc must be 32 bytes");

/* Object light descriptor passed to addObjectLight by controlPlayerInit. */
typedef struct JfgCtrlObjLightDesc {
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
} JfgCtrlObjLightDesc;

STATIC_ASSERT(sizeof(JfgCtrlObjLightDesc) == 0x18, "JfgCtrlObjLightDesc must be 24 bytes");

/* Auxiliary object setup descriptor and instance spawned at state->aux_obj_55C. */
typedef struct JfgPlayerAuxSetupDesc {
    s16 type_id;                /* 0x00 */
    s8 size_flags;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgPlayerAuxSetupDesc;

STATIC_ASSERT(offsetof(JfgPlayerAuxSetupDesc, size_flags) == 0x02, "JfgPlayerAuxSetupDesc.size_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerAuxSetupDesc, pos_x) == 0x04, "JfgPlayerAuxSetupDesc.pos_x offset mismatch");

typedef struct JfgPlayerAuxObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x16];       /* 0x18..0x2D */
    s16 block_id;               /* 0x2E */
    u8 reserved_30[0x0C];       /* 0x30..0x3B */
    s32 anim_timer;             /* 0x3C */
    u8 reserved_40[0x48];       /* 0x40..0x87 */
    OpaquePtr owner_obj;        /* 0x88 */
} JfgPlayerAuxObj;

STATIC_ASSERT(offsetof(JfgPlayerAuxObj, pos) == 0x0C, "JfgPlayerAuxObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerAuxObj, block_id) == 0x2E, "JfgPlayerAuxObj.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerAuxObj, anim_timer) == 0x3C, "JfgPlayerAuxObj.anim_timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerAuxObj, owner_obj) == 0x88, "JfgPlayerAuxObj.owner_obj offset mismatch");
#endif

/* Full player controller state referenced by obj->state_ptr. */
typedef struct JfgPlayerCtrlState {
    s8 player_idx;              /* 0x000 */
    s8 character_id;            /* 0x001 */
    s8 state_02;                /* 0x002 */
    s8 state_03;                /* 0x003 */
    u8 reserved_004[0x10];      /* 0x004..0x013 */
    f32 char_scale_14;          /* 0x014 */
    u8 reserved_018[0x24];      /* 0x018..0x03B */
    Vec3f pos_copy;             /* 0x03C */
    f32 scale_x_48;             /* 0x048 */
    f32 scale_y_4C;             /* 0x04C */
    u8 reserved_050[0x6C];      /* 0x050..0x0BB */
    u8 marker_BC[4];            /* 0x0BC..0x0BF */
    s32 snd_handle;             /* 0x0C0 */
    u8 reserved_0C4[0x30];      /* 0x0C4..0x0F3 */
    u8 range_F4[0x0C];          /* 0x0F4..0x0FF */
    u8 marker_100[4];           /* 0x100..0x103 */
    s16 cam_yaw;                /* 0x104 */
    u8 reserved_106[0x16];      /* 0x106..0x11B */
    s16 aim_yaw;                /* 0x11C */
    s16 angle_11E;              /* 0x11E */
    s16 angle_120;              /* 0x120 */
    u8 reserved_122[6];         /* 0x122..0x127 */
    s16 alt_yaw;                /* 0x128 */
    u8 reserved_12A[4];         /* 0x12A..0x12D */
    s8 breath_timer_12E;                /* 0x12E */
    s8 breath_sub_12F;                /* 0x12F */
    f32 value_130;              /* 0x130 */
    f32 value_134;              /* 0x134 */
    u8 reserved_138[0x4E];      /* 0x138..0x185 */
    s8 lock_cam_pos_flag;       /* 0x186 */
    u8 reserved_187[2];         /* 0x187..0x188 */
    s8 char_flags_189;          /* 0x189 */
    u8 reserved_18A[8];         /* 0x18A..0x191 */
    s8 state_192;               /* 0x192 */
    u8 reserved_193[7];         /* 0x193..0x199 */
    s8 state_19A;               /* 0x19A */
    u8 reserved_19B[5];         /* 0x19B..0x19F */
    JfgPlayerCompanionObj *companion_obj_1A0; /* 0x1A0 */
    u8 reserved_1A4[4];         /* 0x1A4..0x1A7 */
    JfgAimlockTargetObj *aimlocks[JFG_PLAYER_MAX_AIMLOCKS]; /* 0x1A8..0x1BF */
    u8 reserved_1C0[0x2C];      /* 0x1C0..0x1EB */
    f32 scale_1EC;              /* 0x1EC */
    u8 reserved_1F0[8];         /* 0x1F0..0x1F7 */
    s8 mode_1F8;                /* 0x1F8 */
    u8 reserved_1F9[3];         /* 0x1F9..0x1FB */
    s16 timer_1FC;              /* 0x1FC */
    s16 timer_1FE;              /* 0x1FE */
    s32 state_200;              /* 0x200 */
    f32 value_204;              /* 0x204 */
    Vec3f prev_pos_208;         /* 0x208 */
    u8 reserved_214[8];         /* 0x214..0x21B */
    s16 value_21C;              /* 0x21C */
    s16 value_21E;              /* 0x21E */
    s32 value_220;              /* 0x220 */
    f32 value_224;              /* 0x224 */
    u8 reserved_228[0x14];      /* 0x228..0x23B */
    JfgPlayerCamTarget *cam_target_23C; /* 0x23C */
    s16 health_cap_240;         /* 0x240 */
    u8 reserved_242[0xFE];      /* 0x242..0x33F */
    u8 range_340[4];            /* 0x340..0x343 */
    s8 state_344;               /* 0x344 */
    s8 state_345;               /* 0x345 */
    s16 value_346;              /* 0x346 */
    s16 value_348;              /* 0x348 */
    s16 value_34A;              /* 0x34A */
    f32 value_34C;              /* 0x34C */
    f32 value_350;              /* 0x350 */
    u8 reserved_354[0x0C];      /* 0x354..0x35F */
    JfgCtrlRig *rig;            /* 0x360 */
    Vec3f part_base_pos[JFG_PLAYER_MAX_RIG_PARTS];  /* 0x364..0x3C3 */
    Vec3f part_world_pos[JFG_PLAYER_MAX_RIG_PARTS]; /* 0x3C4..0x423 */
    Vec3f part_vel[JFG_PLAYER_MAX_RIG_PARTS];       /* 0x424..0x483 */
    Vec3f prev_part_world_pos[JFG_PLAYER_MAX_RIG_PARTS]; /* 0x484..0x4E3 */
    u8 reserved_4E4[0x2C];      /* 0x4E4..0x50F */
    u8 range_510[4];            /* 0x510..0x513 */
    s32 flags_514;              /* 0x514 */
    s32 flags_518;              /* 0x518 */
    s32 flags_51C;              /* 0x51C */
    u8 reserved_520[0x10];      /* 0x520..0x52F */
    s8 part_count;              /* 0x530 */
    u8 rig_flag_531;            /* 0x531 */
    u8 reserved_532[3];         /* 0x532..0x534 */
    s8 part_timer;              /* 0x535 */
    u8 reserved_536[4];         /* 0x536..0x539 */
    s16 active_snd_id;          /* 0x53A */
    u8 reserved_53C[4];         /* 0x53C..0x53F */
    u8 flags_540;               /* 0x540 */
    u8 reserved_541[0x0F];      /* 0x541..0x54F */
    s32 hud_handle;             /* 0x550 */
    s32 *cam_light;             /* 0x554 */
    OpaquePtr obj_light;        /* 0x558 */
    JfgPlayerAuxObj *aux_obj_55C; /* 0x55C */
    u8 reserved_560[4];         /* 0x560..0x563 */
    s32 state_564;              /* 0x564 */
    s8 state_568;               /* 0x568 */
    u8 reserved_569[0x13];      /* 0x569..0x57B */
    f32 ground_y;               /* 0x57C */
    u8 reserved_580[5];         /* 0x580..0x584 */
    u8 char_byte_585;           /* 0x585 */
    s16 weapon_cap_586;         /* 0x586 */
    s16 weapon_cap_588;         /* 0x588 */
    s16 weapon_cap_58A;         /* 0x58A */
    s16 timer_58C;              /* 0x58C */
    u8 reserved_58E[4];         /* 0x58E..0x591 */
    s16 timer_592;              /* 0x592 */
    u8 reserved_594[4];         /* 0x594..0x597 */
    OpaquePtr cone_ptrs[JFG_PLAYER_MAX_CONES]; /* 0x598..0x5A7 */
    s8 cone_rand_phase[JFG_PLAYER_MAX_CONES];  /* 0x5A8..0x5AB */
    s8 cone_timer[JFG_PLAYER_MAX_CONES];       /* 0x5AC..0x5AF */
    u8 cone_attach_idx[JFG_PLAYER_MAX_CONES];  /* 0x5B0..0x5B3 */
    u8 cone_bone_idx[JFG_PLAYER_MAX_CONES];    /* 0x5B4..0x5B7 */
    s8 cone_flags[JFG_PLAYER_MAX_CONES];       /* 0x5B8..0x5BB */
    OpaquePtr aux_obj_5BC;      /* 0x5BC */
    u8 reserved_5C0[0x0A];      /* 0x5C0..0x5C9 */
    s16 marker_5CA;             /* 0x5CA */
    OpaquePtr held_obj;         /* 0x5CC */
    u8 reserved_5D0[0x1E];      /* 0x5D0..0x5ED */
    s8 ctrl_flag_5EE;                /* 0x5EE */
} JfgPlayerCtrlState;

STATIC_ASSERT(offsetof(JfgPlayerCtrlState, char_scale_14) == 0x014, "JfgPlayerCtrlState.char_scale_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, pos_copy) == 0x03C, "JfgPlayerCtrlState.pos_copy offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, marker_BC) == 0x0BC, "JfgPlayerCtrlState.marker_BC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, snd_handle) == 0x0C0, "JfgPlayerCtrlState.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, cam_yaw) == 0x104, "JfgPlayerCtrlState.cam_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_yaw) == 0x11C, "JfgPlayerCtrlState.aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, char_flags_189) == 0x189, "JfgPlayerCtrlState.char_flags_189 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, companion_obj_1A0) == 0x1A0, "JfgPlayerCtrlState.companion_obj_1A0 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aimlocks) == 0x1A8, "JfgPlayerCtrlState.aimlocks offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, cam_target_23C) == 0x23C, "JfgPlayerCtrlState.cam_target_23C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, health_cap_240) == 0x240, "JfgPlayerCtrlState.health_cap_240 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, rig) == 0x360, "JfgPlayerCtrlState.rig offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, part_base_pos) == 0x364, "JfgPlayerCtrlState.part_base_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, part_world_pos) == 0x3C4, "JfgPlayerCtrlState.part_world_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, prev_part_world_pos) == 0x484, "JfgPlayerCtrlState.prev_part_world_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, part_count) == 0x530, "JfgPlayerCtrlState.part_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hud_handle) == 0x550, "JfgPlayerCtrlState.hud_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, cone_ptrs) == 0x598, "JfgPlayerCtrlState.cone_ptrs offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aux_obj_5BC) == 0x5BC, "JfgPlayerCtrlState.aux_obj_5BC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, marker_5CA) == 0x5CA, "JfgPlayerCtrlState.marker_5CA offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, held_obj) == 0x5CC, "JfgPlayerCtrlState.held_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, ctrl_flag_5EE) == 0x5EE, "JfgPlayerCtrlState.ctrl_flag_5EE offset mismatch");
#endif

/* Player object layout used by controlPlayerReInit and controlPlayerInit. */
typedef struct JfgCtrlPlayerObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x16];       /* 0x18..0x2D */
    s16 block_id;               /* 0x2E */
    u8 reserved_30[9];          /* 0x30..0x38 */
    u8 alpha;                   /* 0x39 */
    s8 model_idx;               /* 0x3A */
    u8 reserved_3B[0x11];       /* 0x3B..0x4B */
    JfgCtrlShadowState *shadow; /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    JfgPlayerCtrlState *state;  /* 0x68 */
    JfgCtrlModelSlot **models;  /* 0x6C */
} JfgCtrlPlayerObj;

STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, pos) == 0x0C, "JfgCtrlPlayerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, block_id) == 0x2E, "JfgCtrlPlayerObj.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, alpha) == 0x39, "JfgCtrlPlayerObj.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, model_idx) == 0x3A, "JfgCtrlPlayerObj.model_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, shadow) == 0x4C, "JfgCtrlPlayerObj.shadow offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, state) == 0x68, "JfgCtrlPlayerObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgCtrlPlayerObj, models) == 0x6C, "JfgCtrlPlayerObj.models offset mismatch");
#endif

/* Zero-cast ABI adapters for mistyped game_api.h signatures and shared globals. */
static inline OpaquePtr jfgShockwaveF32BitsToObj(f32 obj_bits) {
    u32 addr = 0;
    memcpy(&addr, &obj_bits, sizeof(addr));
    return (OpaquePtr)(uintptr_t)addr;
}

static inline s32 jfgShockwaveOpaqueToS32(OpaquePtr raw) {
    return (s32)(intptr_t)raw;
}

static inline f32 jfgBitsU32ToF32(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline f32 jfgBitsS32ToF32(s32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 jfgHitPlayersToWord(JfgHitPlayerObj **players) {
    return (s32)(intptr_t)players;
}

static inline void jfgInvisRunlinkNotify(JfgInvisPlayerState *player_state) {
    /* TODO: runlink overlay call passes (player_state, 0x88); game_api.h types (OpaquePtr, s32 *, f32). */
    TrapDanglingJump(player_state, (s32 *)(uintptr_t)JFG_INVIS_RUNLINK_EFFECT_ID, 0.0f);
}

static inline s32 jfgCreatePlayerHudHandle(void) {
    /* TODO: runlink overlay call passes (0x18, 3, 5, 75.0f, 175.0f); game_api.h types (OpaquePtr, s32 *, f32). */
    return TrapDanglingJump((OpaquePtr)(uintptr_t)0x18U, (s32 *)(uintptr_t)3U, 0.0f);
}

static inline void jfgZeroStateRange(OpaquePtr start_ptr, OpaquePtr end_ptr) {
    level_helper_16((u32)(uintptr_t)start_ptr, (u32)(uintptr_t)end_ptr);
}

static inline JfgShockwaveTri *jfgGetShockwaveTris(void) {
    OpaquePtr raw = &gEngineStateVar_103;
    return raw;
}

static inline JfgJetpackConeCfg *jfgGetJetpackConeCfgs(void) {
    OpaquePtr raw = &gEngineDataVar_117;
    return raw;
}

static inline JfgPlayerCamTarget *jfgGetPlayerCamTarget(void) {
    OpaquePtr raw = &gEngineStateVar_164;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B00_H */
