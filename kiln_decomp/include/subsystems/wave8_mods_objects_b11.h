#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B11_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B11_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_16_ops.c and
 * src/game/modules/objects/mod_objects_17.c (batch wave8_mods_objects_b11).
 */

/* Mine control states, object types, and sound/effect constants. */
typedef enum JfgMineStateMode {
    JFG_MINE_STATE_FLYING           = 0,
    JFG_MINE_STATE_PROXIMITY_ARM    = 1,
    JFG_MINE_STATE_PROXIMITY_ACTIVE = 2,
    JFG_MINE_STATE_TIMED_BEEP       = 3,
    JFG_MINE_STATE_ATTACHED_BEEP    = 4,
    JFG_MINE_STATE_DETONATE         = 5,
    JFG_MINE_STATE_FADE_OUT         = 6
} JfgMineStateMode;

#define JFG_MINE_TYPE_PROXIMITY         0U
#define JFG_MINE_TYPE_TIMED             1U
#define JFG_MINE_TYPE_REMOTE            2U

#define JFG_MINE_OBJ_PLAYER             1
#define JFG_MINE_OBJ_SWITCH             7
#define JFG_MINE_OBJ_SQUADDIE           0x18
#define JFG_MINE_OBJ_BRIDGE             0x37
#define JFG_MINE_OBJ_TARGET_ALT         0x4D
#define JFG_MINE_OBJ_BREAKABLE          0x4E

#define JFG_MINE_OBJ_SETUP_BLAST_FX     0x13C
#define JFG_MINE_EXPLOSION_WATER        6
#define JFG_MINE_TRACK_WATER_MASK       0x2000
#define JFG_MINE_ATTR_BOUNCE            3
#define JFG_MINE_SWITCH_DESTROYED_MASK  5U

#define JFG_MINE_PROX_DIST_SQ           6400.0f
#define JFG_MINE_WATER_DEPTH_MIN        10.0f
#define JFG_MINE_BOUNCE_XZ_SCALE        8.0f
#define JFG_MINE_ANIM_RATE              0.0167f
#define JFG_MINE_BLAST_RADIUS           160.0f
#define JFG_MINE_BLAST_DAMAGE           80.0f
#define JFG_MINE_BLAST_DURATION         0.5f

#define JFG_MINE_SFX_EXPLOSION          0x22U
#define JFG_MINE_SFX_WATER_SPLASH       0x9EU
#define JFG_MINE_SFX_PROX_ARM           0xCDU
#define JFG_MINE_SFX_ATTACHED_BEEP      0xCFU
#define JFG_MINE_SFX_TIMED_BEEP         0xD0U
#define JFG_MINE_SFX_PRIORITY           4U

#define JFG_MINE_BEEP_INTERVAL          60
#define JFG_MINE_EVENT_RADIUS           0x96U
#define JFG_MINE_ANGLE_HALF_TURN        0x8000

/* Robot mission & Shiruken constants. */
#define JFG_ROBOT_COLLECT_MODEL_ANIM    0x2C5
#define JFG_ROBOT_COLLECT_ACTIVE        0xFF
#define JFG_ROBOT_CHECK_FINAL_ID        0xFF
#define JFG_ROBOT_COLLECT_ANIM_RATE     0.01f
#define JFG_ROBOT_TOKEN_RANGE_SQ        1600.0f
#define JFG_ROBOT_TOKEN_MAX             0x7D00
#define JFG_ROBOT_SFX_COLLECT           0x8A
#define JFG_ROBOT_SFX_TOKEN             0x1EB
#define JFG_ROBOT_UPDATE_COLLECTED      0
#define JFG_ROBOT_UPDATE_CHECKPOINT     2

#define JFG_SHIRUKEN_OBJ_TYPE           0x99
#define JFG_SHIRUKEN_MAX_ACTIVE         11
#define JFG_SHIRUKEN_LIFETIME_FRAMES    0x258
#define JFG_SHIRUKEN_HIT_HEALTH         0xA00
#define JFG_SHIRUKEN_HIT_SIZE           16.0f
#define JFG_SHIRUKEN_HIT_MASS           1.0f
#define JFG_SHIRUKEN_HIT_IMPULSE        0.75f
#define JFG_SHIRUKEN_HIT_FLAGS          0x11U
#define JFG_SHIRUKEN_SQUADDIE_FALLBACK_Y 40.0f
#define JFG_SHIRUKEN_PLAYER_Y_SCALE     0.75f
#define JFG_SHIRUKEN_OBJ_PLAYER         1
#define JFG_SHIRUKEN_OBJ_SQUADDIE       0x18
#define JFG_SHIRUKEN_OBJ_TARGET_ALT     0x5A

/* Attached switch/door state slice (obj_type == 7) at attached->state_ptr. */
typedef struct JfgMineAttachedState {
    u8 reserved_00[0x3E];       /* 0x00..0x3D */
    u16 status_flags;           /* 0x3E */
} JfgMineAttachedState;

STATIC_ASSERT(offsetof(JfgMineAttachedState, status_flags) == 0x3E, "JfgMineAttachedState.status_flags mismatch");

/* Attached player state slice (obj_type == 1) at owner->state_ptr. */
typedef struct JfgMinePlayerState {
    u8 reserved_00[0x1A0];      /* 0x00..0x19F */
    OpaquePtr attached_mine;    /* 0x1A0 */
} JfgMinePlayerState;

STATIC_ASSERT(offsetof(JfgMinePlayerState, attached_mine) == 0x1A0, "JfgMinePlayerState.attached_mine mismatch");

/* Matrix transform state slice at attached_obj->mtx_state (+0x5C). */
typedef struct JfgMineMtxState {
    Mtx44 inv_matrices[2];      /* 0x00..0x7F */
    Mtx44 fwd_matrices[2];      /* 0x80..0xFF */
    u8 reserved_100[0x2B];      /* 0x100..0x12A */
    u8 mtx_idx;                 /* 0x12B */
    s16 active_flag;            /* 0x12C */
} JfgMineMtxState;

STATIC_ASSERT(offsetof(JfgMineMtxState, inv_matrices) == 0x00, "JfgMineMtxState.inv_matrices mismatch");
STATIC_ASSERT(offsetof(JfgMineMtxState, fwd_matrices) == 0x80, "JfgMineMtxState.fwd_matrices mismatch");
STATIC_ASSERT(offsetof(JfgMineMtxState, mtx_idx) == 0x12B, "JfgMineMtxState.mtx_idx mismatch");
STATIC_ASSERT(offsetof(JfgMineMtxState, active_flag) == 0x12C, "JfgMineMtxState.active_flag mismatch");

/* Attached/owner world object referenced by mine state. */
typedef struct JfgMineAttachedObj {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x12];       /* 0x4A..0x5B */
    JfgMineMtxState *mtx_state; /* 0x5C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_60[0x08];       /* 0x60..0x67 */
#else
    u8 reserved_60[0x04];
#endif
    OpaquePtr state_ptr;        /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
#else
    u8 reserved_6C[0x18];
#endif
    s32 health_or_state;        /* 0x88 */
} JfgMineAttachedObj;

STATIC_ASSERT(offsetof(JfgMineAttachedObj, obj_type) == 0x48, "JfgMineAttachedObj.obj_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMineAttachedObj, mtx_state) == 0x5C, "JfgMineAttachedObj.mtx_state mismatch");
STATIC_ASSERT(offsetof(JfgMineAttachedObj, state_ptr) == 0x68, "JfgMineAttachedObj.state_ptr mismatch");
STATIC_ASSERT(offsetof(JfgMineAttachedObj, health_or_state) == 0x88, "JfgMineAttachedObj.health_or_state mismatch");
#endif

/* Mine hitbox slice at obj->hitbox (+0x4C). */
typedef struct JfgMineHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
} JfgMineHitbox;

STATIC_ASSERT(offsetof(JfgMineHitbox, health) == 0x06, "JfgMineHitbox.health mismatch");

/* Model header slice at model_inst->model_data (+0x00). */
typedef struct JfgMineModelData {
    u8 reserved_00[0x11];       /* 0x00..0x10 */
    u8 tex_anim_flag;           /* 0x11 */
    u8 reserved_12[0x3C];       /* 0x12..0x4D */
    s8 has_bones;               /* 0x4E */
} JfgMineModelData;

STATIC_ASSERT(offsetof(JfgMineModelData, tex_anim_flag) == 0x11, "JfgMineModelData.tex_anim_flag mismatch");
STATIC_ASSERT(offsetof(JfgMineModelData, has_bones) == 0x4E, "JfgMineModelData.has_bones mismatch");

/* Model instance slice in obj->model_insts[lod_idx]. */
typedef struct JfgMineModelInst {
    JfgMineModelData *model_data; /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x06];       /* 0x04..0x09 */
#else
    u8 reserved_04[0x02];
#endif
    s8 dirty;                   /* 0x0A */
    s8 mtx_buf_idx;             /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    s32 *mtx_bufs[2];           /* 0x10 */
} JfgMineModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMineModelInst, dirty) == 0x0A, "JfgMineModelInst.dirty mismatch");
STATIC_ASSERT(offsetof(JfgMineModelInst, mtx_buf_idx) == 0x0B, "JfgMineModelInst.mtx_buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgMineModelInst, mtx_bufs) == 0x10, "JfgMineModelInst.mtx_bufs mismatch");
#endif

/* Mine object private state block at obj->state (+0x68). */
typedef struct Wave8ModsObjectsJfgMineState {
    u8 mine_type;               /* 0x00 */
    u8 mode;                    /* 0x01 */
    s8 beep_timer;              /* 0x02 */
    s8 beep_count;              /* 0x03 */
    u8 flags_04;                /* 0x04 */
    u8 pulse_phase;             /* 0x05 */
    s16 flight_timer;           /* 0x06 */
    Mtx44 rel_mtx;              /* 0x08..0x47 (row 3 at +0x38 is local_pos) */
    Mtx44 world_mtx;            /* 0x48..0x87 */
    Vec4f hit_plane;            /* 0x88..0x97 */
    s16 stuck_flag;             /* 0x98 */
    s16 damaged_flag;           /* 0x9A */
    JfgMineAttachedObj *owner_obj;    /* 0x9C */
    JfgMineAttachedObj *blast_owner;  /* 0xA0 */
    JfgMineAttachedObj *attached_obj; /* 0xA4 */
    s32 snd_handle;             /* 0xA8 */
    s8 snd_pending;             /* 0xAC */
    u8 reserved_AD[0x03];       /* 0xAD..0xAF */
} Wave8ModsObjectsJfgMineState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, mine_type) == 0x00, "JfgMineState.mine_type mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, mode) == 0x01, "JfgMineState.mode mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, flight_timer) == 0x06, "JfgMineState.flight_timer mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, rel_mtx) == 0x08, "JfgMineState.rel_mtx mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, world_mtx) == 0x48, "JfgMineState.world_mtx mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, hit_plane) == 0x88, "JfgMineState.hit_plane mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, stuck_flag) == 0x98, "JfgMineState.stuck_flag mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, damaged_flag) == 0x9A, "JfgMineState.damaged_flag mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, owner_obj) == 0x9C, "JfgMineState.owner_obj mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, blast_owner) == 0xA0, "JfgMineState.blast_owner mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, attached_obj) == 0xA4, "JfgMineState.attached_obj mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, snd_handle) == 0xA8, "JfgMineState.snd_handle mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineState, snd_pending) == 0xAC, "JfgMineState.snd_pending mismatch");
#endif

/* Mine world object layout passed to mineControl. */
typedef struct Wave8ModsObjectsJfgMineObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x12];       /* 0x28..0x39 */
    s8 lod_idx;                 /* 0x3A */
    u8 reserved_3B;             /* 0x3B */
    OpaquePtr parent_def;       /* 0x3C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_40[0x08];       /* 0x40..0x47 */
#else
    u8 reserved_40[0x04];
#endif
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgMineHitbox *hitbox;      /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x04];       /* 0x50..0x53 */
#endif
    OpaquePtr light_state;      /* 0x54 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_58[0x10];       /* 0x58..0x67 */
#else
    u8 reserved_58[0x0C];
#endif
    Wave8ModsObjectsJfgMineState *state;        /* 0x68 */
    JfgMineModelInst **model_insts; /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];       /* 0x70..0x83 */
#else
    u8 reserved_70[0x0C];
#endif
    s32 part_trigger_flags;     /* 0x84 */
    s32 water_flag;             /* 0x88 */
    s32 fade_alpha;             /* 0x8C */
} Wave8ModsObjectsJfgMineObj;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, vel) == 0x1C, "JfgMineObj.vel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, lod_idx) == 0x3A, "JfgMineObj.lod_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, parent_def) == 0x3C, "JfgMineObj.parent_def mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, obj_type) == 0x48, "JfgMineObj.obj_type mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, hitbox) == 0x4C, "JfgMineObj.hitbox mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, light_state) == 0x54, "JfgMineObj.light_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, state) == 0x68, "JfgMineObj.state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, model_insts) == 0x6C, "JfgMineObj.model_insts mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, part_trigger_flags) == 0x84, "JfgMineObj.part_trigger_flags mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, water_flag) == 0x88, "JfgMineObj.water_flag mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgMineObj, fade_alpha) == 0x8C, "JfgMineObj.fade_alpha mismatch");
#endif

/* 44-byte raycast intersection output populated by trackNearestIntersection. */
typedef struct JfgMineRayHit {
    s32 hit_obj_word;           /* 0x00 */
    Vec3f hit_pos;              /* 0x04..0x0F */
    Vec3f normal;               /* 0x10..0x1B */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgMineRayHit;

STATIC_ASSERT(sizeof(JfgMineRayHit) == 0x2C, "JfgMineRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgMineRayHit, hit_pos) == 0x04, "JfgMineRayHit.hit_pos mismatch");
STATIC_ASSERT(offsetof(JfgMineRayHit, normal) == 0x10, "JfgMineRayHit.normal mismatch");
STATIC_ASSERT(offsetof(JfgMineRayHit, plane_w) == 0x1C, "JfgMineRayHit.plane_w mismatch");
STATIC_ASSERT(offsetof(JfgMineRayHit, surface_attr) == 0x28, "JfgMineRayHit.surface_attr mismatch");

/* Explosion effect spawn descriptor passed to objSetupObject on mine detonation. */
typedef struct JfgMineExplosionSetup {
    s16 type_id;                /* 0x00 */
    u16 flags_02;               /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    s8 param_10;                /* 0x10 */
    u8 blast_type;              /* 0x11 */
    s8 param_12;                /* 0x12 */
    s8 stuck_flag;              /* 0x13 */
    s32 owner_word;             /* 0x14 */
} JfgMineExplosionSetup;

STATIC_ASSERT(sizeof(JfgMineExplosionSetup) == 0x18, "JfgMineExplosionSetup must be 24 bytes");
STATIC_ASSERT(offsetof(JfgMineExplosionSetup, pos_x) == 0x04, "JfgMineExplosionSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgMineExplosionSetup, param_10) == 0x10, "JfgMineExplosionSetup.param_10 mismatch");
STATIC_ASSERT(offsetof(JfgMineExplosionSetup, owner_word) == 0x14, "JfgMineExplosionSetup.owner_word mismatch");

/* Robot mission target object state (+0x68). */
typedef struct JfgRobotTargetState {
    Vec3f pos;                  /* 0x00..0x0B */
} JfgRobotTargetState;

typedef struct JfgRobotTargetObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgRobotTargetState *state; /* 0x68 */
} JfgRobotTargetObj;

STATIC_ASSERT(offsetof(JfgRobotTargetObj, state) == 0x68, "JfgRobotTargetObj.state mismatch");

/* Player state slice used by robot collectables, checkpoints, and tokens. */
typedef struct Wave8ModsObjectsJfgRobotPlayerState {
    s8 player_idx;              /* 0x00 */
    s8 char_slot;               /* 0x01 */
    u8 reserved_02[0x10B];      /* 0x02..0x10C */
    u8 robot_active;            /* 0x10D */
    u8 reserved_10E[0x3FE];     /* 0x10E..0x50B */
    OpaquePtr partner_obj;      /* 0x50C */
} Wave8ModsObjectsJfgRobotPlayerState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgRobotPlayerState, player_idx) == 0x00, "JfgRobotPlayerState.player_idx mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgRobotPlayerState, char_slot) == 0x01, "JfgRobotPlayerState.char_slot mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgRobotPlayerState, robot_active) == 0x10D, "JfgRobotPlayerState.robot_active mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgRobotPlayerState, partner_obj) == 0x50C, "JfgRobotPlayerState.partner_obj mismatch");
#endif

typedef struct JfgRobotPlayerObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    Wave8ModsObjectsJfgRobotPlayerState *state; /* 0x68 */
} JfgRobotPlayerObj;

STATIC_ASSERT(offsetof(JfgRobotPlayerObj, state) == 0x68, "JfgRobotPlayerObj.state mismatch");

/* Character progression stats returned by mainGetGameCharacter. */
typedef struct JfgRobotCharStats {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    s16 tokens;                 /* 0x12 */
} JfgRobotCharStats;

STATIC_ASSERT(offsetof(JfgRobotCharStats, tokens) == 0x12, "JfgRobotCharStats.tokens mismatch");

/* Robot collectable object layout. */
typedef struct JfgRobotCollectableObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x32];       /* 0x18..0x49 */
    s16 model_id;               /* 0x4A */
    u8 reserved_4C[0x3C];       /* 0x4C..0x87 */
    f32 collect_radius;         /* 0x88 */
    s16 objective_id;           /* 0x8C */
    s16 fade_timer;             /* 0x8E */
} JfgRobotCollectableObj;

STATIC_ASSERT(offsetof(JfgRobotCollectableObj, model_id) == 0x4A, "JfgRobotCollectableObj.model_id mismatch");
STATIC_ASSERT(offsetof(JfgRobotCollectableObj, collect_radius) == 0x88, "JfgRobotCollectableObj.collect_radius mismatch");
STATIC_ASSERT(offsetof(JfgRobotCollectableObj, objective_id) == 0x8C, "JfgRobotCollectableObj.objective_id mismatch");
STATIC_ASSERT(offsetof(JfgRobotCollectableObj, fade_timer) == 0x8E, "JfgRobotCollectableObj.fade_timer mismatch");

/* Robot checkpoint level spawn parameters passed to robotcheckInit. */
typedef struct JfgRobotCheckInitParams {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 objective_id;            /* 0x0A */
    u8 checkpoint_id;           /* 0x0B */
    u8 radius;                  /* 0x0C */
    u8 yaw;                     /* 0x0D */
    u8 pitch;                   /* 0x0E */
} JfgRobotCheckInitParams;

STATIC_ASSERT(offsetof(JfgRobotCheckInitParams, objective_id) == 0x0A, "JfgRobotCheckInitParams.objective_id mismatch");
STATIC_ASSERT(offsetof(JfgRobotCheckInitParams, pitch) == 0x0E, "JfgRobotCheckInitParams.pitch mismatch");

/* Robot checkpoint state block at obj->state (+0x68). */
typedef struct JfgRobotCheckState {
    f32 plane_a;                /* 0x00 */
    f32 plane_b;                /* 0x04 */
    f32 plane_c;                /* 0x08 */
    f32 plane_d;                /* 0x0C */
    f32 radius;                 /* 0x10 */
    s16 objective_id;           /* 0x14 */
    s16 checkpoint_id;          /* 0x16 */
} JfgRobotCheckState;

STATIC_ASSERT(offsetof(JfgRobotCheckState, radius) == 0x10, "JfgRobotCheckState.radius mismatch");
STATIC_ASSERT(offsetof(JfgRobotCheckState, objective_id) == 0x14, "JfgRobotCheckState.objective_id mismatch");
STATIC_ASSERT(offsetof(JfgRobotCheckState, checkpoint_id) == 0x16, "JfgRobotCheckState.checkpoint_id mismatch");

/* Robot checkpoint object layout. */
typedef struct JfgRobotCheckObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgRobotCheckState *state;  /* 0x68 */
} JfgRobotCheckObj;

STATIC_ASSERT(offsetof(JfgRobotCheckObj, state) == 0x68, "JfgRobotCheckObj.state mismatch");

/* Robot partner / token simple world object layout. */
typedef struct JfgRobotSimpleObj {
    JfgTransform xfm;           /* 0x00..0x17 */
} JfgRobotSimpleObj;

/* Shiruken spawn parameters passed to ShirukenInit. */
typedef struct JfgShirukenInitParams {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    OpaquePtr owner_obj;        /* 0x0C */
} JfgShirukenInitParams;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenInitParams, owner_obj) == 0x0C, "JfgShirukenInitParams.owner_obj mismatch");
#endif

/* Shiruken hitbox flags block at obj->hit_flags (+0x7C). */
typedef struct JfgShirukenHitFlags {
    u8 flags_00;                /* 0x00 */
} JfgShirukenHitFlags;

/* Shiruken private state block at obj->state (+0x68). */
typedef struct JfgShirukenState {
    OpaquePtr owner_obj;        /* 0x00 */
    OpaquePtr target_obj;       /* 0x04 */
    Vec3f prev_pos;             /* 0x08..0x13 */
    f32 vel_14;                 /* 0x14 */
    f32 vel_y_18;               /* 0x18 */
    f32 vel_1C;                 /* 0x1C */
    f32 pad_20;               /* 0x20 */
    f32 accel_x_24;               /* 0x24 */
    f32 accel_y_28;               /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_2C[0x48];       /* 0x2C..0x73 */
#else
    u8 reserved_2C[0x40];
#endif
    s16 spin_angle_74;               /* 0x74 */
    u8 reserved_76[0x0A];       /* 0x76..0x7F */
    s16 lifetime;               /* 0x80 */
    u8 flags_82;                /* 0x82 */
    u8 reserved_83;             /* 0x83 */
    u32 age;                    /* 0x84 */
} JfgShirukenState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenState, prev_pos) == 0x08, "JfgShirukenState.prev_pos mismatch");
STATIC_ASSERT(offsetof(JfgShirukenState, spin_angle_74) == 0x74, "JfgShirukenState.spin_angle_74 mismatch");
STATIC_ASSERT(offsetof(JfgShirukenState, lifetime) == 0x80, "JfgShirukenState.lifetime mismatch");
STATIC_ASSERT(offsetof(JfgShirukenState, flags_82) == 0x82, "JfgShirukenState.flags_82 mismatch");
STATIC_ASSERT(offsetof(JfgShirukenState, age) == 0x84, "JfgShirukenState.age mismatch");
#endif

/* Shiruken world object layout. */
typedef struct JfgShirukenObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x30];       /* 0x18..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    JfgShirukenState *state;    /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x10];       /* 0x6C..0x7B */
#else
    u8 reserved_6C[0x0C];
#endif
    JfgShirukenHitFlags *hit_flags; /* 0x7C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_80[0x20];       /* 0x80..0x9F */
#else
    u8 reserved_80[0x1C];
#endif
    u8 queued_for_removal;      /* 0xA0 */
} JfgShirukenObj;

STATIC_ASSERT(offsetof(JfgShirukenObj, obj_type) == 0x48, "JfgShirukenObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgShirukenObj, state) == 0x68, "JfgShirukenObj.state mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenObj, hit_flags) == 0x7C, "JfgShirukenObj.hit_flags mismatch");
STATIC_ASSERT(offsetof(JfgShirukenObj, queued_for_removal) == 0xA0, "JfgShirukenObj.queued_for_removal mismatch");
#endif

/* Target hitbox, baddy data, and model instance slices used by shirukenpushmtx_step_1. */
typedef struct JfgShirukenTargetHitbox {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    f32 radius_y;               /* 0x28 */
} JfgShirukenTargetHitbox;

STATIC_ASSERT(offsetof(JfgShirukenTargetHitbox, radius_y) == 0x28, "JfgShirukenTargetHitbox.radius_y mismatch");

typedef struct JfgShirukenBaddyData {
    u8 reserved_00[0x36];       /* 0x00..0x35 */
    u8 aim_bone;                /* 0x36 */
} JfgShirukenBaddyData;

STATIC_ASSERT(offsetof(JfgShirukenBaddyData, aim_bone) == 0x36, "JfgShirukenBaddyData.aim_bone mismatch");

typedef struct JfgShirukenModelInst {
    u8 reserved_00[0x0B];       /* 0x00..0x0A */
    s8 mtx_buf_idx;             /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    Mtx44 *mtx_bufs[2];         /* 0x10 */
} JfgShirukenModelInst;

STATIC_ASSERT(offsetof(JfgShirukenModelInst, mtx_buf_idx) == 0x0B, "JfgShirukenModelInst.mtx_buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgShirukenModelInst, mtx_bufs) == 0x10, "JfgShirukenModelInst.mtx_bufs mismatch");

typedef struct JfgShirukenTargetObj {
    JfgTransform xfm;           /* 0x00..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 lod_idx;                 /* 0x3A */
    u8 reserved_3B[0x0D];       /* 0x3B..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgShirukenTargetHitbox *hitbox; /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x1C];       /* 0x50..0x6B */
#else
    u8 reserved_50[0x18];
#endif
    JfgShirukenModelInst **model_insts; /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x30];       /* 0x70..0x9F */
#else
    u8 reserved_70[0x28];
#endif
    u8 queued_for_removal;      /* 0xA0 */
} JfgShirukenTargetObj;

STATIC_ASSERT(offsetof(JfgShirukenTargetObj, lod_idx) == 0x3A, "JfgShirukenTargetObj.lod_idx mismatch");
STATIC_ASSERT(offsetof(JfgShirukenTargetObj, obj_type) == 0x48, "JfgShirukenTargetObj.obj_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShirukenTargetObj, hitbox) == 0x4C, "JfgShirukenTargetObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgShirukenTargetObj, model_insts) == 0x6C, "JfgShirukenTargetObj.model_insts mismatch");
STATIC_ASSERT(offsetof(JfgShirukenTargetObj, queued_for_removal) == 0xA0, "JfgShirukenTargetObj.queued_for_removal mismatch");
#endif

/* Zero-cast ABI helpers for mineControl. */
static inline s32 jfgMineFloatBits(f32 value) {
    s32 bits = 0;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline s32 jfgMinePtrToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgMineWordToOpaque(s32 word) {
    return (OpaquePtr)(uintptr_t)(u32)word;
}

static inline JfgMineAttachedObj *jfgMineAttachedFromWord(s32 word) {
    return (JfgMineAttachedObj *)(uintptr_t)(u32)word;
}

static inline Wave8ModsObjectsJfgMineObj *jfgMineObjFromBytes(BytePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline Wave8ModsObjectsJfgMineObj *jfgMineObjFromSetup(s32 *setup_res) {
    void *ptr = setup_res;
    return ptr;
}

static inline BytePtr jfgMineModelInstAsBytes(JfgMineModelInst *inst) {
    void *ptr = inst;
    return ptr;
}

static inline u8 jfgMineGetBlastType(u8 mine_type) {
    /*
     * TODO: gMod112_minepushmtx_data_1 (0x810EEB20) is followed at 0x810EEB24
     * by a u8[] blast-type lookup table (accessed via lui 0x810F / -0x14DC).
     */
    const void *raw = &gMod112_minepushmtx_data_1 + 1;
    const u8 *table = raw;
    return table[mine_type];
}

static inline void jfgMinePlaySndXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(sfx_id, jfgMineFloatBits(x), y, jfgMineFloatBits(z), flags, handle_out);
}

static inline s32 *jfgMineMtxAsS32Ptr(Mtx44 *mtx) {
    void *raw = mtx;
    return raw;
}

static inline void jfgMineBridgeMoveWith(Wave8ModsObjectsJfgMineObj *obj, JfgMineAttachedObj *attached, f32 *local_xyz) {
    /*
     * TODO: game_api.h types hitBridgeMoveWith args 0, 1, 3, 5, 6 as f32/BytePtr/s32
     * instead of typed pointers for object, input vec3, and output vec3.
     */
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

static inline void jfgMineExplosionAddBlast(
    f32 x,
    f32 y,
    f32 z,
    f32 radius,
    f32 damage,
    f32 duration,
    u8 blast_type,
    JfgMineAttachedObj *owner
) {
    /* TODO: game_api.h types explosionAddBlast arg 6 (blast_type) as f32; binary passes u8/s32. */
    explosionAddBlast(x, y, z, radius, damage, duration, (f32)blast_type, jfgMinePtrToWord(owner));
}

/* Zero-cast ABI helpers for mod_objects_17.c. */
static inline JfgRobotPlayerObj *jfgRobotPlayerFromWord(s32 obj_word) {
    return (JfgRobotPlayerObj *)(uintptr_t)(u32)obj_word;
}

static inline BytePtr jfgRobotCollectClearScreenPtr(void) {
    /* TODO: jfg_overlay_globals.h types gMod118_robottargetinit_data_1 as s32 instead of u8[]. */
    void *raw = &gMod118_robottargetinit_data_1;
    return raw;
}

static inline JfgShirukenObj *jfgShirukenObjFromBytes(BytePtr raw) {
    void *ptr = raw;
    return ptr;
}

static inline f32 *jfgShirukenObjAsF32Ptr(JfgShirukenObj *obj) {
    /* TODO: game_api.h types hitInitObjectHit arg 0 as f32 * instead of OpaquePtr. */
    void *raw = obj;
    return raw;
}

static inline BytePtr *jfgShirukenObjAsBytePtrPtr(JfgShirukenObj *obj) {
    void *raw = obj;
    return raw;
}

static inline JfgShirukenBaddyData *jfgShirukenBaddyFromWord(s32 word) {
    return (JfgShirukenBaddyData *)(uintptr_t)(u32)word;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B11_H */
