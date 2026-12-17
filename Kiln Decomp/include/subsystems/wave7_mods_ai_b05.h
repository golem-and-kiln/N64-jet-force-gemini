#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B05_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B05_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global helpers for
 * src/game/modules/ai/mod_ai_13_ext.c and mod_ai_13_helpers.c
 * (batch wave7_mods_ai_b05, flamethrower module).
 */

#define JFG_FLAME_MAX_PARTICLES         30
#define JFG_FLAME_PARTICLE_LIFE         0x3C
#define JFG_FLAME_PARTICLE_FADE_DELAY   0x2D
#define JFG_FLAME_PARTICLE_ALPHA_INIT   0xFFU
#define JFG_FLAME_PARTICLE_ALPHA_STEP   0x11U
#define JFG_FLAME_EMBER_MIN_LIFE        0x29

#define JFG_FLAME_OBJ_PLAYER            1
#define JFG_FLAME_OBJ_SQUADDIE          0x18
#define JFG_FLAME_OBJ_ICE_BLOCK         0x4E
#define JFG_FLAME_OBJ_BURNABLE          0x5B
#define JFG_FLAME_OBJ_CRATE_A           0xA6
#define JFG_FLAME_OBJ_CRATE_B           0xA7

#define JFG_FLAME_SETUP_EMBER_TYPE      0x0142U
#define JFG_FLAME_SETUP_EMBER_FLAGS     0x14U
#define JFG_FLAME_RND_SCALE_MAX         0x0BB8U
#define JFG_FLAME_SPR_ANIM_FLAGS        9
#define JFG_FLAME_SPR_ANIM_SPEED        0x14
#define JFG_FLAME_DRAW_MODE             2

#define JFG_FLAME_CONSTRAIN_INIT_GAP    2.0f
#define JFG_FLAME_CONSTRAIN_SEG_LEN     10.0f
#define JFG_FLAME_CONSTRAIN_STEP_BACK   1.5f
#define JFG_FLAME_CONSTRAIN_LIFE_LIMIT  4
#define JFG_FLAME_HIT_SCALE_MULT        4.0f
#define JFG_FLAME_LIGHT_MAX_INTENSITY   0xFF
#define JFG_FLAME_LIGHT_INTENSITY_SHIFT 4
#define JFG_FLAME_HEAT_PER_TICK         16

#define JFG_FLAME_CTRL_HEAD_SHIFT       26
#define JFG_FLAME_CTRL_HEAD_MASK        0xFC000000U
#define JFG_FLAME_CTRL_COUNT_SHIFT      20
#define JFG_FLAME_CTRL_COUNT_MASK       0x03F00000U
#define JFG_FLAME_CTRL_BUDGET_SHIFT     14
#define JFG_FLAME_CTRL_BUDGET_MASK      0x000FC000U
#define JFG_FLAME_CTRL_EXTINGUISH       0x00002000U

#define JFG_FLAME_GFX_SETENVCOLOR       0xFB000000U
#define JFG_FLAME_GFX_SETPRIMCOLOR      0xFA000000U
#define JFG_FLAME_COLOR_WHITE           0xFFFFFFFFU
#define JFG_FLAME_COLOR_ALPHA_BASE      0xFFFFFF00U

struct JfgFlamethrowerOwnerObj;
struct JfgFlamethrowerState;

/* 52-byte (0x34) individual flamethrower particle entry in the 30-slot ring buffer. */
typedef struct JfgFlamethrowerParticle {
    Vec3f pos;                  /* 0x00 */
    Vec3f vel;                  /* 0x0C */
    f32 scale;                  /* 0x18 */
    f32 anim_frame;             /* 0x1C */
    Vec3f owner_vel;            /* 0x20 */
    s16 life;                   /* 0x2C */
    s16 fade_delay;             /* 0x2E */
    u8 alpha_step;              /* 0x30 */
    u8 alpha;                   /* 0x31 */
    u8 reserved_32[2];          /* 0x32 */
} JfgFlamethrowerParticle;

STATIC_ASSERT(sizeof(JfgFlamethrowerParticle) == 0x34, "JfgFlamethrowerParticle must be 52 bytes");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, vel) == 0x0C, "JfgFlamethrowerParticle.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, scale) == 0x18, "JfgFlamethrowerParticle.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, anim_frame) == 0x1C, "JfgFlamethrowerParticle.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, owner_vel) == 0x20, "JfgFlamethrowerParticle.owner_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, life) == 0x2C, "JfgFlamethrowerParticle.life offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, fade_delay) == 0x2E, "JfgFlamethrowerParticle.fade_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, alpha_step) == 0x30, "JfgFlamethrowerParticle.alpha_step offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerParticle, alpha) == 0x31, "JfgFlamethrowerParticle.alpha offset mismatch");

/* Dynamic object light attached to an active flamethrower stream. */
typedef struct JfgFlameLight {
    u8 reserved_00[0x18];       /* 0x00 */
    Vec3f pos;                  /* 0x18 */
    u8 reserved_24[0x1F];       /* 0x24 */
    u8 intensity;               /* 0x43 */
    f32 intensity_f;            /* 0x44 */
} JfgFlameLight;

STATIC_ASSERT(offsetof(JfgFlameLight, pos) == 0x18, "JfgFlameLight.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameLight, intensity) == 0x43, "JfgFlameLight.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameLight, intensity_f) == 0x44, "JfgFlameLight.intensity_f offset mismatch");

/* Sprite pointer table referenced at owner->def_ptr->sprite_table (+0xAC). */
typedef struct JfgFlameSpriteTable {
    BytePtr default_sprite;     /* 0x00 */
    u8 reserved_04[0x08];       /* 0x04 */
    BytePtr player_sprite;      /* 0x0C */
} JfgFlameSpriteTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlameSpriteTable, player_sprite) == 0x0C, "JfgFlameSpriteTable.player_sprite offset mismatch");
#endif

/* Object definition header slice holding the flamethrower sprite table at +0xAC. */
typedef struct JfgFlameObjDef {
    u8 reserved_00[0xAC];
    JfgFlameSpriteTable *sprite_table; /* 0xAC */
} JfgFlameObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlameObjDef, sprite_table) == 0xAC, "JfgFlameObjDef.sprite_table offset mismatch");
#endif

/* Target mesh slice holding hit sphere radius at +0x24. */
typedef struct JfgFlameObjMesh {
    u8 reserved_00[0x24];
    f32 hit_radius;             /* 0x24 */
} JfgFlameObjMesh;

STATIC_ASSERT(offsetof(JfgFlameObjMesh, hit_radius) == 0x24, "JfgFlameObjMesh.hit_radius offset mismatch");

/* Player object state slice accessed by flamethrowerFire, flamethrowerHits, and _AutoExit00095. */
typedef struct JfgFlamePlayerState {
    u8 reserved_00[0xC0];
    s32 snd_handle;                             /* 0xC0 */
    u8 reserved_C4[0x476];
    u16 flame_sfx_active;                       /* 0x53A */
    u8 reserved_53C[0x28];
    struct JfgFlamethrowerState *flamethrower_564; /* 0x564 */
    u8 reserved_568[7];
    s8 hit_timer_56F;                           /* 0x56F */
    struct JfgFlamethrowerOwnerObj *attacker_570; /* 0x570 */
} JfgFlamePlayerState;

STATIC_ASSERT(offsetof(JfgFlamePlayerState, snd_handle) == 0xC0, "JfgFlamePlayerState.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamePlayerState, flame_sfx_active) == 0x53A, "JfgFlamePlayerState.flame_sfx_active offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlamePlayerState, flamethrower_564) == 0x564, "JfgFlamePlayerState.flamethrower_564 offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamePlayerState, hit_timer_56F) == 0x56F, "JfgFlamePlayerState.hit_timer_56F offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamePlayerState, attacker_570) == 0x570, "JfgFlamePlayerState.attacker_570 offset mismatch");
#endif

/* Crate/barrel object state slice hit by flamethrowerHits. */
typedef struct JfgFlameCrateState {
    u8 reserved_00[0x9A];
    s16 hit_flag;               /* 0x9A */
} JfgFlameCrateState;

STATIC_ASSERT(offsetof(JfgFlameCrateState, hit_flag) == 0x9A, "JfgFlameCrateState.hit_flag offset mismatch");

/* Meltable ice object state slice updated by flamethrowerUpdate. */
typedef struct JfgFlameIceState {
    u8 reserved_00[0x12A];
    s8 melting;                 /* 0x12A */
    u8 reserved_12B[5];
    s16 heat;                   /* 0x130 */
} JfgFlameIceState;

STATIC_ASSERT(offsetof(JfgFlameIceState, melting) == 0x12A, "JfgFlameIceState.melting offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameIceState, heat) == 0x130, "JfgFlameIceState.heat offset mismatch");

/* Object instance slice shared by flamethrower owners and hit targets. */
typedef struct JfgFlamethrowerOwnerObj {
    u8 reserved_00[0x0C];
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[4];
    Vec3f vel;                  /* 0x1C */
    u8 reserved_28[0x18];
    JfgFlameObjDef *def_ptr;    /* 0x40 */
    u8 reserved_44[4];
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[2];
    JfgFlameObjMesh *mesh_ptr;  /* 0x4C */
    u8 reserved_50[0x0C];
    JfgFlameIceState *ice_state; /* 0x5C */
    u8 reserved_60[8];
    OpaquePtr state_ptr;        /* 0x68 */
    u8 reserved_6C[0x1C];
    s32 burn_heat;              /* 0x88 */
} JfgFlamethrowerOwnerObj;

STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, pos) == 0x0C, "JfgFlamethrowerOwnerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, vel) == 0x1C, "JfgFlamethrowerOwnerObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, def_ptr) == 0x40, "JfgFlamethrowerOwnerObj.def_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, obj_type) == 0x48, "JfgFlamethrowerOwnerObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, mesh_ptr) == 0x4C, "JfgFlamethrowerOwnerObj.mesh_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, ice_state) == 0x5C, "JfgFlamethrowerOwnerObj.ice_state offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, state_ptr) == 0x68, "JfgFlamethrowerOwnerObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerOwnerObj, burn_heat) == 0x88, "JfgFlamethrowerOwnerObj.burn_heat offset mismatch");
#endif

/* 0x624-byte flamethrower emitter state containing 30 particles and packed control bits. */
typedef struct JfgFlamethrowerState {
    JfgFlamethrowerOwnerObj *owner; /* 0x000 */
    JfgFlameLight *light;           /* 0x004 */
    JfgFlamethrowerParticle particles[JFG_FLAME_MAX_PARTICLES]; /* 0x008 */
    u32 control;                    /* 0x620 */
} JfgFlamethrowerState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgFlamethrowerState) == 0x624, "JfgFlamethrowerState must be 0x624 bytes");
STATIC_ASSERT(offsetof(JfgFlamethrowerState, light) == 0x004, "JfgFlamethrowerState.light offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerState, particles) == 0x008, "JfgFlamethrowerState.particles offset mismatch");
STATIC_ASSERT(offsetof(JfgFlamethrowerState, control) == 0x620, "JfgFlamethrowerState.control offset mismatch");
#endif

/* 44-byte raycast hit result populated by trackNearestIntersection. */
typedef struct JfgFlameTrackRayHit {
    s32 hit_obj_word;           /* 0x00 */
    Vec3f hit_pos;              /* 0x04 */
    Vec3f normal;               /* 0x10 */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgFlameTrackRayHit;

STATIC_ASSERT(sizeof(JfgFlameTrackRayHit) == 0x2C, "JfgFlameTrackRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgFlameTrackRayHit, hit_pos) == 0x04, "JfgFlameTrackRayHit.hit_pos offset mismatch");

/* Sprite placement object passed to camDoSprite inside flamethrowerDraw. */
typedef struct JfgFlameSpriteObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x10];       /* 0x18 */
    f32 sprite_param;           /* 0x28 */
} JfgFlameSpriteObj;

STATIC_ASSERT(offsetof(JfgFlameSpriteObj, scale) == 0x08, "JfgFlameSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameSpriteObj, pos) == 0x0C, "JfgFlameSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameSpriteObj, sprite_param) == 0x28, "JfgFlameSpriteObj.sprite_param offset mismatch");

/* Stack setup descriptor passed to objSetupObject for trailing flame embers. */
typedef struct JfgFlameEmberSetup {
    u16 type_id;                /* 0x00 */
    u8 setup_flags_02;                 /* 0x02 */
    u8 setup_flags_03;                 /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 reserved_0A[4];          /* 0x0A */
    s8 param_0E;                /* 0x0E */
    u8 reserved_0F;             /* 0x0F */
    f32 param_10;               /* 0x10 */
} JfgFlameEmberSetup;

STATIC_ASSERT(sizeof(JfgFlameEmberSetup) == 0x14, "JfgFlameEmberSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgFlameEmberSetup, setup_flags_02) == 0x02, "JfgFlameEmberSetup.setup_flags_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameEmberSetup, pos_x) == 0x04, "JfgFlameEmberSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameEmberSetup, param_0E) == 0x0E, "JfgFlameEmberSetup.param_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgFlameEmberSetup, param_10) == 0x10, "JfgFlameEmberSetup.param_10 offset mismatch");

/* Spawned ember object header slice holding the timer/state word at +0x3C. */
typedef struct JfgFlameSpawnedObj {
    u8 reserved_00[0x3C];
    s32 owner_obj_3C;               /* 0x3C */
} JfgFlameSpawnedObj;

STATIC_ASSERT(offsetof(JfgFlameSpawnedObj, owner_obj_3C) == 0x3C, "JfgFlameSpawnedObj.owner_obj_3C offset mismatch");

/* Full-signature typed implementation for flamethrowerHits (game_api.h mistypes args as f32, f32). */
void flamethrowerHitsState(OpaquePtr state_raw);

/* Packed control bitfield accessors on JfgFlamethrowerState.control. */
static inline u32 jfgFlameGetHeadIdx(const JfgFlamethrowerState *state) {
    return (state->control & JFG_FLAME_CTRL_HEAD_MASK) >> JFG_FLAME_CTRL_HEAD_SHIFT;
}

static inline void jfgFlameSetHeadIdx(JfgFlamethrowerState *state, u32 head_idx) {
    state->control = (state->control & ~JFG_FLAME_CTRL_HEAD_MASK) |
                     ((head_idx << JFG_FLAME_CTRL_HEAD_SHIFT) & JFG_FLAME_CTRL_HEAD_MASK);
}

static inline u32 jfgFlameGetActiveCount(const JfgFlamethrowerState *state) {
    return (state->control & JFG_FLAME_CTRL_COUNT_MASK) >> JFG_FLAME_CTRL_COUNT_SHIFT;
}

static inline void jfgFlameSetActiveCount(JfgFlamethrowerState *state, u32 count) {
    state->control = (state->control & ~JFG_FLAME_CTRL_COUNT_MASK) |
                     ((count << JFG_FLAME_CTRL_COUNT_SHIFT) & JFG_FLAME_CTRL_COUNT_MASK);
}

static inline u32 jfgFlameGetEmitBudget(const JfgFlamethrowerState *state) {
    return (state->control & JFG_FLAME_CTRL_BUDGET_MASK) >> JFG_FLAME_CTRL_BUDGET_SHIFT;
}

static inline void jfgFlameSetEmitBudget(JfgFlamethrowerState *state, u32 budget) {
    state->control = (state->control & ~JFG_FLAME_CTRL_BUDGET_MASK) |
                     ((budget << JFG_FLAME_CTRL_BUDGET_SHIFT) & JFG_FLAME_CTRL_BUDGET_MASK);
}

/* Zero-cast ABI and global adapters bridging game_api.h and typed C99 structs. */
static inline BytePtr jfgFlameGetSpritePtr(const JfgFlamethrowerOwnerObj *owner) {
    if (owner->obj_type == JFG_FLAME_OBJ_PLAYER) {
        return owner->def_ptr->sprite_table->player_sprite;
    }
    return owner->def_ptr->sprite_table->default_sprite;
}

static inline JfgFlamethrowerState **jfgFlameInstanceTable(void) {
    return (JfgFlamethrowerState **)(void *)&gMod095_flamethrowerdraw_bss_1;
}

static inline OpaquePtr jfgFlameLightDesc(void) {
    return (OpaquePtr)&gMod095_flamethrowerdraw_data_1;
}

static inline JfgFlamethrowerOwnerObj *jfgFlameObjFromWord(s32 word_addr) {
    return (JfgFlamethrowerOwnerObj *)(uintptr_t)(u32)word_addr;
}

static inline JfgFlamethrowerOwnerObj *jfgFlameObjListAt(BytePtr *obj_list, s32 idx) {
    return (JfgFlamethrowerOwnerObj *)(void *)obj_list[idx];
}

static inline s32 jfgFlameObjAsS32(const JfgFlamethrowerOwnerObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline s32 jfgFlameSpriteId(BytePtr sprite_ptr) {
    return (s32)(intptr_t)sprite_ptr;
}

static inline BytePtr jfgFlameVtxCursorFromWord(s32 addr_word) {
    return (BytePtr)(uintptr_t)(u32)addr_word;
}

static inline s32 jfgFlameVtxWordFromCursor(BytePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void jfgFlameEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgFlameStopSnd(s32 snd_handle) {
    /* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
    (void)snd_handle;
    amSndStop();
}

static inline void jfgFlameFreeState(JfgFlamethrowerState *state) {
    /* TODO: binary passes pointer in $a0; game_api.h types mmFree(void). */
    (void)state;
    mmFree();
}

static inline JfgFlameSpawnedObj *jfgFlameSpawnEmber(JfgFlameEmberSetup *setup) {
    OpaquePtr raw = objSetupObject((s16 *)(void *)setup, 1);
    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B05_H */
