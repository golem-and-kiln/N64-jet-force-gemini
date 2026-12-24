#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B06_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B06_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global adapters for:
 *   - src/game/modules/ai/mod_ai_13_ops.c
 *   - src/game/modules/ai/mod_ai_14.c
 *   - src/game/modules/ai/mod_ai_14_helpers.c
 * (batch wave7_mods_ai_b06).
 */

/* Full 4-argument pointListRPY implementation defined in camera_spline_7_ops.c. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Damage-crate stage flags and constants. */
#define JFG_CRATE_FLAG_SFX_WOOD          0x01
#define JFG_CRATE_FLAG_SFX_METAL         0x02
#define JFG_CRATE_FLAG_DISABLE_HITBOX    0x10
#define JFG_CRATE_FLAG_RESET_SHAKE       0x20

#define JFG_CRATE_HITBOX_ACTIVE          0x0001
#define JFG_CRATE_SHAKE_DONE             0x20
#define JFG_CRATE_SFX_WOOD               0x0022U
#define JFG_CRATE_SFX_METAL              0x0195U
#define JFG_CRATE_BLAST_DAMAGE_FLAGS     0x64
#define JFG_CRATE_TRACK_POLY_MASK        0xCE000000U
#define JFG_CRATE_INTERSECT_MASK         0x0020U
#define JFG_CRATE_HIT_GROUND             0x02
#define JFG_CRATE_HIT_SUPPORT            0x10
#define JFG_CRATE_FALL_UP                1
#define JFG_CRATE_FALL_DOWN              2
#define JFG_CRATE_DEBRIS_BLOOD           1
#define JFG_CRATE_POINT_SLOTS            8
#define JFG_CRATE_MAX_DEBRIS_POINTS      8

/* Terminal interaction states and constants. */
#define JFG_TERM_STATE_IDLE              0
#define JFG_TERM_STATE_OPENING           1
#define JFG_TERM_STATE_SPIN_UP           2
#define JFG_TERM_STATE_SPIN_DOWN         3
#define JFG_TERM_STATE_READING           4
#define JFG_TERM_STATE_CLOSING           5

#define JFG_TERM_HOLO_OBJ_TYPE           0x7E
#define JFG_TERM_OBJ_HIDDEN_FLAG         0x0400
#define JFG_TERM_JOY_ACTIVATE_MASK       0x8000U
#define JFG_TERM_JOY_SKIP_MASK           0x1000U
#define JFG_TERM_SFX_HUM                 0x1BE
#define JFG_TERM_SFX_CHIME               0x1BF
#define JFG_TERM_PAUSE_LOCK_FRAMES       0x0A
#define JFG_TERM_DOOR_OPEN_SPEED         0.0084f
#define JFG_TERM_DOOR_CLOSE_SPEED        (-0.0084f)
#define JFG_TERM_HOLO_CLOSE_ANIM_SPEED   0.0167f
#define JFG_TERM_HOLO_OPEN_ANIM_SPEED    (-0.0167f)
#define JFG_TERM_YAW_RANGE_MIN           (-0x1555)
#define JFG_TERM_YAW_RANGE_MAX           0x1556

/* Lens-flare camlight descriptor defaults. */
#define JFG_LENSFLARE_FLAG_BASE          0x21U
#define JFG_LENSFLARE_FLAG_ALT           0x23U
#define JFG_LENSFLARE_FLAG_EXTRA         0x04U
#define JFG_LENSFLARE_SPRITE_ACTIVE      0x61
#define JFG_LENSFLARE_SIZE_BYTE          0x50
#define JFG_LENSFLARE_VIS_DIST           0x64
#define JFG_LENSFLARE_FLASH_DIST         0x64

/* 32-byte damage-crate stage table entry returned by damagecrateinit_step_1(). */
typedef struct JfgDamageCrateStage {
    u8 flags;                   /* 0x00 */
    u8 debris_count;            /* 0x01 */
    u8 point_mask;              /* 0x02 */
    u8 debris_kind;             /* 0x03 */
    s16 debris_model_id;        /* 0x04 */
    s8 explosion_type;          /* 0x06 */
    u8 explosion_pt_idx;        /* 0x07 */
    s32 trigger_mask;           /* 0x08 */
    s16 trigger_timer;          /* 0x0C */
    u16 trigger_bits;           /* 0x0E */
    f32 blast_radius;           /* 0x10 */
    f32 blast_damage;           /* 0x14 */
    f32 blast_force;            /* 0x18 */
    s16 hp_add;                 /* 0x1C */
    s16 hits_min;               /* 0x1E */
} JfgDamageCrateStage;

STATIC_ASSERT(sizeof(JfgDamageCrateStage) == 0x20, "JfgDamageCrateStage must be 32 bytes");
STATIC_ASSERT(offsetof(JfgDamageCrateStage, hp_add) == 0x1C, "JfgDamageCrateStage.hp_add offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateStage, hits_min) == 0x1E, "JfgDamageCrateStage.hits_min offset mismatch");

/* 24-byte debris spawn setup passed to objSetupObject() and flyingdebrisInit(). */
typedef struct JfgFlyingDebrisSetup {
    s16 model_id;               /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    u8 life_frames;             /* 0x0E */
    u8 trigger_flag;            /* 0x0F */
    f32 speed;                  /* 0x10 */
    f32 gravity;                /* 0x14 */
} JfgFlyingDebrisSetup;

STATIC_ASSERT(sizeof(JfgFlyingDebrisSetup) == 0x18, "JfgFlyingDebrisSetup must be 24 bytes");
STATIC_ASSERT(offsetof(JfgFlyingDebrisSetup, rot_x) == 0x0A, "JfgFlyingDebrisSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFlyingDebrisSetup, speed) == 0x10, "JfgFlyingDebrisSetup.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgFlyingDebrisSetup, gravity) == 0x14, "JfgFlyingDebrisSetup.gravity offset mismatch");

/* Damage-crate object definition slice (+0x1F stage count). */
typedef struct JfgDamageCrateObjDef {
    u8 reserved_00[0x1F];       /* 0x00..0x1E */
    s8 stage_count;             /* 0x1F */
} JfgDamageCrateObjDef;

STATIC_ASSERT(offsetof(JfgDamageCrateObjDef, stage_count) == 0x1F, "JfgDamageCrateObjDef.stage_count offset mismatch");

/* Damage-crate hitbox slice (+0x06 hp, +0x0A flags). */
typedef struct JfgDamageCrateHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    u16 flags;                  /* 0x0A */
} JfgDamageCrateHitbox;

STATIC_ASSERT(offsetof(JfgDamageCrateHitbox, hp) == 0x06, "JfgDamageCrateHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateHitbox, flags) == 0x0A, "JfgDamageCrateHitbox.flags offset mismatch");

/* Damage-source info slice (+0x130 incoming hit count/damage). */
typedef struct JfgDamageCrateSrc {
    u8 reserved_00[0x130];      /* 0x000..0x12F */
    s16 damage;                 /* 0x130 */
} JfgDamageCrateSrc;

STATIC_ASSERT(offsetof(JfgDamageCrateSrc, damage) == 0x130, "JfgDamageCrateSrc.damage offset mismatch");

/* Damage-crate per-instance runtime state attached at obj->state (+0x68). */
typedef struct Wave7ModsAiJfgDamageCrateState {
    s16 hp;                     /* 0x00 */
    s8 shake_timer;             /* 0x02 */
    s8 trigger_timer;           /* 0x03 */
    s32 trigger_bits;           /* 0x04 */
    s8 fall_check;              /* 0x08 */
    s8 grounded;                /* 0x09 */
    s8 fall_state;              /* 0x0A */
    s8 is_shaking;              /* 0x0B */
    f32 base_y;                 /* 0x0C */
    f32 share_y;                /* 0x10 */
    OpaquePtr ground_obj;       /* 0x14 */
    s32 level_flag_id;          /* 0x18 */
    s32 hit_flag;               /* 0x1C */
} Wave7ModsAiJfgDamageCrateState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgDamageCrateState, base_y) == 0x0C, "JfgDamageCrateState.base_y offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave7ModsAiJfgDamageCrateState) == 0x20, "JfgDamageCrateState must be 32 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgDamageCrateState, ground_obj) == 0x14, "JfgDamageCrateState.ground_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgDamageCrateState, hit_flag) == 0x1C, "JfgDamageCrateState.hit_flag offset mismatch");
#endif

/* Damage-crate object instance layout. */
typedef struct JfgDamageCrateObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    f32 anim_frame;             /* 0x28 */
    s16 repair_model_id;        /* 0x2C */
    s16 block_id;               /* 0x2E */
    u8 reserved_30[0x0A];       /* 0x30..0x39 */
    s8 stage_idx;               /* 0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr setup_ptr;        /* 0x3C */
    JfgDamageCrateObjDef *obj_def; /* 0x40 */
    u32 reserved_44;            /* 0x44 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgDamageCrateHitbox *hitbox; /* 0x4C */
    f32 *y_out_ptr;             /* 0x50 */
    f32 *blood_alpha_ptr;       /* 0x54 */
    OpaquePtr reserved_58;      /* 0x58 */
    JfgDamageCrateSrc *damage_src; /* 0x5C */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    Wave7ModsAiJfgDamageCrateState *state; /* 0x68 */
    OpaquePtr models;           /* 0x6C */
    u8 reserved_70[0x14];       /* 0x70..0x83 */
    s32 runtime_flags;          /* 0x84 */
    s32 extra_damage;           /* 0x88 */
} JfgDamageCrateObj;

STATIC_ASSERT(offsetof(JfgDamageCrateObj, pos) == 0x0C, "JfgDamageCrateObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObj, vel) == 0x1C, "JfgDamageCrateObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObj, repair_model_id) == 0x2C, "JfgDamageCrateObj.repair_model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObj, stage_idx) == 0x3A, "JfgDamageCrateObj.stage_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDamageCrateObj, obj_def) == 0x40, "JfgDamageCrateObj.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObj, hitbox) == 0x4C, "JfgDamageCrateObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObj, state) == 0x68, "JfgDamageCrateObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageCrateObj, extra_damage) == 0x88, "JfgDamageCrateObj.extra_damage offset mismatch");
#endif

/* Track intersection output buffer populated by trackGetIntersect(). */
typedef struct JfgDamageCrateTrackHit {
    OpaquePtr hit_obj;          /* 0x00 */
    u8 reserved_04[0x21];       /* 0x04..0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 reserved_26[0x0E];       /* 0x26..0x33 */
} JfgDamageCrateTrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDamageCrateTrackHit, hit_flags) == 0x25, "JfgDamageCrateTrackHit.hit_flags offset mismatch");
#endif

/* Flying-debris object instance layout. */
typedef struct JfgFlyingDebrisObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    f32 anim_frame;             /* 0x28 */
    s16 reserved_2C;            /* 0x2C */
    s16 block_id;               /* 0x2E */
    u8 reserved_30[0x0C];       /* 0x30..0x3B */
    OpaquePtr setup_ptr;        /* 0x3C */
    u8 reserved_40[0x44];       /* 0x40..0x83 */
    s32 trigger_flag;           /* 0x84 */
    f32 gravity;                /* 0x88 */
    s32 life_timer;             /* 0x8C */
} JfgFlyingDebrisObj;

STATIC_ASSERT(offsetof(JfgFlyingDebrisObj, vel) == 0x1C, "JfgFlyingDebrisObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgFlyingDebrisObj, block_id) == 0x2E, "JfgFlyingDebrisObj.block_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlyingDebrisObj, setup_ptr) == 0x3C, "JfgFlyingDebrisObj.setup_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgFlyingDebrisObj, trigger_flag) == 0x84, "JfgFlyingDebrisObj.trigger_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgFlyingDebrisObj, gravity) == 0x88, "JfgFlyingDebrisObj.gravity offset mismatch");
STATIC_ASSERT(offsetof(JfgFlyingDebrisObj, life_timer) == 0x8C, "JfgFlyingDebrisObj.life_timer offset mismatch");
#endif

/* Terminal ROM setup record passed to terminalInit(). */
typedef struct JfgTerminalSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 hint_id;                 /* 0x0A */
    u8 yaw_byte;                /* 0x0B */
} JfgTerminalSetup;

STATIC_ASSERT(offsetof(JfgTerminalSetup, hint_id) == 0x0A, "JfgTerminalSetup.hint_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalSetup, yaw_byte) == 0x0B, "JfgTerminalSetup.yaw_byte offset mismatch");

/* Terminal player state slice (+0x1F9 input lock byte). */
typedef struct JfgTerminalPlayerState {
    u8 reserved_00[0x1F9];      /* 0x000..0x1F8 */
    s8 input_lock_1F9;          /* 0x1F9 */
} JfgTerminalPlayerState;

STATIC_ASSERT(offsetof(JfgTerminalPlayerState, input_lock_1F9) == 0x1F9, "JfgTerminalPlayerState.input_lock_1F9 offset mismatch");

/* Terminal model texture header and info slices for UV scrolling. */
typedef struct JfgTerminalTexInfo {
    u8 reserved_00;             /* 0x00 */
    u8 height_log2;             /* 0x01 */
} JfgTerminalTexInfo;

typedef struct JfgTerminalModelTexHdr {
    u8 reserved_00[0x38];       /* 0x00..0x37 */
    JfgTerminalTexInfo *tex_info; /* 0x38 */
} JfgTerminalModelTexHdr;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTerminalModelTexHdr, tex_info) == 0x38, "JfgTerminalModelTexHdr.tex_info offset mismatch");
#endif

/* 16-byte terminal model batch entry. */
typedef struct JfgTerminalModelBatch {
    u8 type;                    /* 0x00 */
    u8 reserved_01[0x07];       /* 0x01..0x07 */
    s16 start_tri;              /* 0x08 */
    u8 reserved_0A[0x06];       /* 0x0A..0x0F */
} JfgTerminalModelBatch;

STATIC_ASSERT(sizeof(JfgTerminalModelBatch) == 0x10, "JfgTerminalModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTerminalModelBatch, start_tri) == 0x08, "JfgTerminalModelBatch.start_tri offset mismatch");

/* 16-byte terminal model triangle entry (V coordinates at +0x06, +0x0A, +0x0E). */
typedef struct JfgTerminalTri {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 v0;                     /* 0x06 */
    s16 reserved_08;            /* 0x08 */
    s16 v1;                     /* 0x0A */
    s16 reserved_0C;            /* 0x0C */
    s16 v2;                     /* 0x0E */
} JfgTerminalTri;

STATIC_ASSERT(sizeof(JfgTerminalTri) == 0x10, "JfgTerminalTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTerminalTri, v0) == 0x06, "JfgTerminalTri.v0 offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalTri, v1) == 0x0A, "JfgTerminalTri.v1 offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalTri, v2) == 0x0E, "JfgTerminalTri.v2 offset mismatch");

/* 8-byte terminal animated vertex slot. */
typedef struct JfgTerminalVtxAnim {
    s16 value_00;               /* 0x00 */
    s16 value_02;               /* 0x02 */
    s32 flags;                  /* 0x04 */
} JfgTerminalVtxAnim;

STATIC_ASSERT(sizeof(JfgTerminalVtxAnim) == 0x08, "JfgTerminalVtxAnim must be 8 bytes");
STATIC_ASSERT(offsetof(JfgTerminalVtxAnim, flags) == 0x04, "JfgTerminalVtxAnim.flags offset mismatch");

/* Terminal model header slice. */
typedef struct JfgTerminalModel {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 batch_count;            /* 0x16 */
    JfgTerminalModelTexHdr *tex_hdr; /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
    JfgTerminalTri *tris;       /* 0x20 */
    JfgTerminalModelBatch *batches; /* 0x24 */
    u32 reserved_28;            /* 0x28 */
    u8 mat_count;               /* 0x2C */
} JfgTerminalModel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTerminalModel, tex_hdr) == 0x18, "JfgTerminalModel.tex_hdr offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalModel, tris) == 0x20, "JfgTerminalModel.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalModel, batches) == 0x24, "JfgTerminalModel.batches offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalModel, mat_count) == 0x2C, "JfgTerminalModel.mat_count offset mismatch");
#endif

/* Terminal model instance slice (+0x00 model, +0x74 vtx_anims). */
typedef struct JfgTerminalModelInst {
    JfgTerminalModel *model;    /* 0x00 */
    u8 reserved_04[0x70];       /* 0x04..0x73 */
    JfgTerminalVtxAnim *vtx_anims; /* 0x74 */
} JfgTerminalModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTerminalModelInst, vtx_anims) == 0x74, "JfgTerminalModelInst.vtx_anims offset mismatch");
#endif

struct JfgTerminalObj;

/* Terminal per-instance runtime state attached at obj->state (+0x68). */
typedef struct JfgTerminalState {
    u8 mode;                    /* 0x00 */
    u8 hint_id;                 /* 0x01 */
    s16 timer;                  /* 0x02 */
    f32 anim_speed;             /* 0x04 */
    struct JfgTerminalObj *holo_obj; /* 0x08 */
    s32 holo_orbit_angle;       /* 0x0C */
    s32 holo_spin_speed;        /* 0x10 */
    f32 holo_accel_z;           /* 0x14 */
    f32 holo_vel_z;             /* 0x18 */
    s32 snd_handle;             /* 0x1C */
} JfgTerminalState;

STATIC_ASSERT(offsetof(JfgTerminalState, anim_speed) == 0x04, "JfgTerminalState.anim_speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTerminalState) == 0x20, "JfgTerminalState must be 32 bytes");
STATIC_ASSERT(offsetof(JfgTerminalState, holo_obj) == 0x08, "JfgTerminalState.holo_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalState, snd_handle) == 0x1C, "JfgTerminalState.snd_handle offset mismatch");
#endif

/* Terminal / hologram / camera object layout. */
typedef struct JfgTerminalObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x1C];       /* 0x2C..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    OpaquePtr hitbox;           /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state;            /* 0x68 */
    JfgTerminalModelInst **models; /* 0x6C */
    u8 reserved_70[0x14];       /* 0x70..0x83 */
    s32 runtime_flags;          /* 0x84 */
    s32 hover_phase;            /* 0x88 */
    s32 fade_alpha;             /* 0x8C */
} JfgTerminalObj;

STATIC_ASSERT(offsetof(JfgTerminalObj, pos) == 0x0C, "JfgTerminalObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalObj, anim_frame) == 0x28, "JfgTerminalObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalObj, obj_type) == 0x48, "JfgTerminalObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTerminalObj, state) == 0x68, "JfgTerminalObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalObj, models) == 0x6C, "JfgTerminalObj.models offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalObj, runtime_flags) == 0x84, "JfgTerminalObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgTerminalObj, fade_alpha) == 0x8C, "JfgTerminalObj.fade_alpha offset mismatch");
#endif

/* ROM setup record passed to lensflareInit() and flareswitchInit(). */
typedef struct JfgLensFlareSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_y;                  /* 0x0A */
    s16 rot_x;                  /* 0x0C */
    u8 alt_flag_0E;                 /* 0x0E */
    u8 light_enable_0F;                 /* 0x0F */
    u8 sprite_enable_10;                 /* 0x10 */
    u8 reserved_11;             /* 0x11 */
    u8 r;                       /* 0x12 */
    u8 g;                       /* 0x13 */
    u8 b;                       /* 0x14 */
    u8 a;                       /* 0x15 */
} JfgLensFlareSetup;

STATIC_ASSERT(offsetof(JfgLensFlareSetup, rot_y) == 0x0A, "JfgLensFlareSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgLensFlareSetup, rot_x) == 0x0C, "JfgLensFlareSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgLensFlareSetup, alt_flag_0E) == 0x0E, "JfgLensFlareSetup.alt_flag_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgLensFlareSetup, r) == 0x12, "JfgLensFlareSetup.r offset mismatch");

/* 32-byte camlight spawn descriptor passed to camlightAdd(). */
typedef struct JfgLensFlareCamLightDesc {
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
} JfgLensFlareCamLightDesc;

STATIC_ASSERT(sizeof(JfgLensFlareCamLightDesc) == 0x20, "JfgLensFlareCamLightDesc must be 32 bytes");
STATIC_ASSERT(offsetof(JfgLensFlareCamLightDesc, offset) == 0x08, "JfgLensFlareCamLightDesc.offset offset mismatch");
STATIC_ASSERT(offsetof(JfgLensFlareCamLightDesc, sprite_id) == 0x18, "JfgLensFlareCamLightDesc.sprite_id offset mismatch");

/* RGBALight / LensFlare / FlareSwitch object instance slice. */
typedef struct JfgLightModObj {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 scale;                  /* 0x08 */
    u8 reserved_0C[0x5C];       /* 0x0C..0x67 */
    OpaquePtr light_ptr;        /* 0x68 */
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
    s32 *camlight_ptr;          /* 0x88 */
} JfgLightModObj;

STATIC_ASSERT(offsetof(JfgLightModObj, scale) == 0x08, "JfgLightModObj.scale offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightModObj, light_ptr) == 0x68, "JfgLightModObj.light_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgLightModObj, camlight_ptr) == 0x88, "JfgLightModObj.camlight_ptr offset mismatch");
#endif

/* =========================================================================
 * ABI & Overlay-Global Adapters (concentrated here to keep .c cast-free)
 * ========================================================================= */

static inline s32 jfgModAiB06F32ToBits(f32 value) {
    s32 bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline f32 jfgModAiB06BitsToF32(s32 bits) {
    f32 value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

/* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x/z. */
static inline s32 jfgDamageCratePlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgModAiB06F32ToBits(pos.x), pos.y, jfgModAiB06F32ToBits(pos.z), flags, handle_out);
}

/* TODO: game_api.h types trackGetIntersect arg 0 as s32 instead of OpaquePtr obj. */
static inline s32 jfgDamageCrateGetIntersect(
    JfgDamageCrateObj *obj,
    Vec3f *ray_start,
    Vec3f *ray_end,
    f32 radius,
    u16 mask,
    JfgDamageCrateTrackHit *hit_out
) {
    return trackGetIntersect((s32)(intptr_t)obj, ray_start, ray_end, radius, mask, hit_out);
}

/* TODO: game_api.h types trackMakePolylist arg 0 as f32 instead of s32 count and appends 6 unused args. */
static inline s32 jfgDamageCrateMakePolylist(Vec3f *ray_start, Vec3f *ray_end, f32 *radius_ptr, u32 flags) {
    return trackMakePolylist(1.0f, ray_start, ray_end, radius_ptr, (s32)flags, 0, NULL, 0, 0, 0, 0, 0, 0);
}

static inline JfgDamageCrateStage *jfgDamageCrateGetStageTable(s16 model_id) {
    return (JfgDamageCrateStage *)damagecrateinit_step_1(model_id);
}

static inline OpaquePtr jfgDamageCrateMultiPointTable(void) {
    return (OpaquePtr)&gMod087_damagecrateinit_data_6;
}

static inline OpaquePtr jfgDamageCratePointListData(void) {
    return (OpaquePtr)&gMod087_damagecrateinit_data_7;
}

/* TODO: game_api.h types damagecrateinit_step_2 arg 3 as s32 * instead of Vec3f *dst_points. */
static inline s32 jfgDamageCrateComputePoints(
    JfgDamageCrateObj *obj,
    s32 count,
    OpaquePtr src_points,
    Vec3f *dst_points
) {
    return damagecrateinit_step_2(obj, count, src_points, (s32 *)(void *)dst_points);
}

static inline JfgFlyingDebrisObj *jfgDamageCrateSpawnDebris(JfgFlyingDebrisSetup *setup) {
    return (JfgFlyingDebrisObj *)(void *)objSetupObject((s16 *)(void *)setup, 1);
}

/* TODO: gMod095_flamethrowerdraw_bss_1 is typed as s32 instead of s32 *[4] in jfg_overlay_globals.h. */
static inline void jfgFlamethrowerRegisterSlot(s32 slot_idx, s32 *state_ptr) {
    s32 **slots = (s32 **)(void *)&gMod095_flamethrowerdraw_bss_1;
    slots[slot_idx] = state_ptr;
}

/* TODO: game_api.h types hitInitObjectHit arg 0 as f32 * instead of OpaquePtr obj. */
static inline void jfgTerminalInitHitbox(JfgTerminalObj *obj) {
    hitInitObjectHit((f32 *)(void *)obj, -1, 0, 8, 0, 0, 0, 4.0f, 4.0f, -1.0f, 1.0f, 1U);
}

static inline JfgTerminalObj *jfgTerminalObjFromPlayerIdx(s32 player_idx) {
    return (JfgTerminalObj *)(intptr_t)objGetPlayerNo(player_idx);
}

static inline JfgTerminalObj *jfgTerminalObjFromBytePtr(BytePtr ptr) {
    return (JfgTerminalObj *)(void *)ptr;
}

/* TODO: jfg_overlay_globals.h types terminal camera bss_1..3, bss_9, bss_13..15 as s32 instead of f32/s16. */
static inline Vec3f jfgTermCamGetPivot(void) {
    Vec3f pivot;
    pivot.x = jfgModAiB06BitsToF32(gMod127_terminalinit_bss_1);
    pivot.y = jfgModAiB06BitsToF32(gMod127_terminalinit_bss_2);
    pivot.z = jfgModAiB06BitsToF32(gMod127_terminalinit_bss_3);
    return pivot;
}

static inline void jfgTermCamSetPivot(Vec3f pivot) {
    gMod127_terminalinit_bss_1 = jfgModAiB06F32ToBits(pivot.x);
    gMod127_terminalinit_bss_2 = jfgModAiB06F32ToBits(pivot.y);
    gMod127_terminalinit_bss_3 = jfgModAiB06F32ToBits(pivot.z);
}

static inline s16 jfgTermCamGetSavedYaw(void) {
    return (s16)gMod127_terminalinit_bss_9;
}

static inline void jfgTermCamSetSavedYaw(s16 yaw) {
    gMod127_terminalinit_bss_9 = (s32)yaw;
}

static inline f32 jfgTermCamGetCurDist(void) {
    return jfgModAiB06BitsToF32(gMod127_terminalinit_bss_13);
}

static inline void jfgTermCamSetCurDist(f32 dist) {
    gMod127_terminalinit_bss_13 = jfgModAiB06F32ToBits(dist);
}

static inline f32 jfgTermCamGetCurHeight(void) {
    return jfgModAiB06BitsToF32(gMod127_terminalinit_bss_14);
}

static inline void jfgTermCamSetCurHeight(f32 height) {
    gMod127_terminalinit_bss_14 = jfgModAiB06F32ToBits(height);
}

static inline s16 jfgTermCamGetCurYaw(void) {
    return (s16)gMod127_terminalinit_bss_15;
}

static inline void jfgTermCamSetCurYaw(s16 yaw) {
    gMod127_terminalinit_bss_15 = (s32)yaw;
}

/* TODO: game_api.h types rgbalightInit param 1 as s32 and addRomdefLight param 0 as s32. */
static inline OpaquePtr jfgRgbaLightAddRomdef(OpaquePtr obj_raw, s32 romdef_arg) {
    return addRomdefLight((s32)(intptr_t)obj_raw, (OpaquePtr)(intptr_t)romdef_arg);
}

static inline s32 *jfgLensFlareAddCamlight(JfgLightModObj *obj, JfgLensFlareCamLightDesc *desc) {
    return camlightAdd((s32)(intptr_t)obj, desc);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B06_H */
