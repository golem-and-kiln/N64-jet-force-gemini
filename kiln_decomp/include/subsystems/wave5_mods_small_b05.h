#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B05_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B05_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed hit-bridge structures, constants, and zero-cast ABI adapters for
 * src/game/modules/level/mod_level_1_ops.c and
 * src/game/modules/level/mod_level_1_helpers.c (batch wave5_mods_small_b05).
 */

/* Hit-bridge simulation and audio constants. */
#define JFG_BRIDGE_SCALE_NORM          0.015625f
#define JFG_BRIDGE_HIT_HEALTH          ((s16)-1)
#define JFG_BRIDGE_HIT_RADIUS_XZ       32.0f
#define JFG_BRIDGE_HIT_RADIUS_Y        32.0f
#define JFG_BRIDGE_HIT_MASS            (-1.0f)
#define JFG_BRIDGE_HIT_IMPULSE_SCALE   1.0f
#define JFG_BRIDGE_HIT_FLAGS           1U
#define JFG_BRIDGE_HIT_GROUP           8

#define JFG_BRIDGE_HALF                0.5f
#define JFG_BRIDGE_SAG_WEIGHT_STEP     2.0f
#define JFG_BRIDGE_IMPULSE_SCALE       50.0f
#define JFG_BRIDGE_FRAME_RATE_HZ       60.0f
#define JFG_BRIDGE_ANGLE_FULL_TURN     65536.0f
#define JFG_BRIDGE_MIN_OSC_AMP         1.0f
#define JFG_BRIDGE_SND_AMP_THRESHOLD   4.0f
#define JFG_BRIDGE_PUSH_CLEARANCE      1.0f
#define JFG_BRIDGE_PITCH_BASE          100.0f
#define JFG_BRIDGE_PITCH_VEL_SCALE     2.0f
#define JFG_BRIDGE_PITCH_MAX           0xFF
#define JFG_BRIDGE_SFX_STRUM_A         ((u16)0x00BEU)
#define JFG_BRIDGE_SFX_STRUM_B         ((u16)0x00BFU)
#define JFG_BRIDGE_SFX_FLAGS           ((u8)4U)

/* Oscillation state machine values (JfgBridgeState.state). */
typedef enum JfgBridgeOscState {
    JFG_BRIDGE_STATE_IDLE       = 0,
    JFG_BRIDGE_STATE_ASCENDING  = 1,
    JFG_BRIDGE_STATE_DESCENDING = 2,
    JFG_BRIDGE_STATE_SETTLED    = 3
} JfgBridgeOscState;

/* 10-byte model vertex with 16-bit position and RGBA8 vertex color. */
typedef struct JfgBridgeVertex10 {
    s16 x;                              /* 0x00 */
    s16 y;                              /* 0x02 */
    s16 z;                              /* 0x04 */
    u8 r;                               /* 0x06 */
    u8 g;                               /* 0x07 */
    u8 b;                               /* 0x08 */
    u8 a;                               /* 0x09 */
} JfgBridgeVertex10;

STATIC_ASSERT(sizeof(JfgBridgeVertex10) == 0x0A, "JfgBridgeVertex10 must be 10 bytes");
STATIC_ASSERT(offsetof(JfgBridgeVertex10, y) == 0x02, "JfgBridgeVertex10.y offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeVertex10, z) == 0x04, "JfgBridgeVertex10.z offset mismatch");

/* 4-byte bridge joint reference entry pointing to a vertex index. */
typedef struct JfgBridgeJointRef {
    u16 vtx_idx;                        /* 0x00 */
    u16 flags;                          /* 0x02 */
} JfgBridgeJointRef;

STATIC_ASSERT(sizeof(JfgBridgeJointRef) == 0x04, "JfgBridgeJointRef must be 4 bytes");

/* Model definition header referenced by model_inst->def (+0x00). */
typedef struct Wave5ModsSmallJfgBridgeModelDef {
    u8 reserved_00[0x12];               /* 0x00..0x11 */
    s16 num_vertices;                   /* 0x12 */
    u8 reserved_14[0x08];               /* 0x14..0x1B */
    JfgBridgeVertex10 *base_vertices;   /* 0x1C */
    u8 reserved_20[0x0D];               /* 0x20..0x2C */
    u8 num_joints;                      /* 0x2D */
    u8 reserved_2E[0x02];               /* 0x2E..0x2F */
    JfgBridgeJointRef *joints;          /* 0x30 */
} Wave5ModsSmallJfgBridgeModelDef;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelDef, num_vertices) == 0x12, "JfgBridgeModelDef.num_vertices offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelDef, base_vertices) == 0x1C, "JfgBridgeModelDef.base_vertices offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelDef, num_joints) == 0x2D, "JfgBridgeModelDef.num_joints offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelDef, joints) == 0x30, "JfgBridgeModelDef.joints offset mismatch");
#endif

/* Per-instance bridge model slot referenced by obj->model_slots[slot_idx]. */
typedef struct Wave5ModsSmallJfgBridgeModelInst {
    Wave5ModsSmallJfgBridgeModelDef *def;             /* 0x00 */
    JfgBridgeVertex10 *active_verts;    /* 0x04 */
    u8 reserved_08[0x03];               /* 0x08..0x0A */
    s8 vtx_buf_idx;                     /* 0x0B */
    OpaquePtr col_data;                 /* 0x0C */
    u8 reserved_10[0x08];               /* 0x10..0x17 */
    JfgBridgeVertex10 *vtx_bufs[2];     /* 0x18, 0x1C */
    u8 reserved_20[0x6E];               /* 0x20..0x8D */
    s16 min_y;                          /* 0x8E */
    s16 reserved_90;                    /* 0x90 */
    s16 max_x;                          /* 0x92 */
    s16 max_y;                          /* 0x94 */
} Wave5ModsSmallJfgBridgeModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, active_verts) == 0x04, "JfgBridgeModelInst.active_verts offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, vtx_buf_idx) == 0x0B, "JfgBridgeModelInst.vtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, col_data) == 0x0C, "JfgBridgeModelInst.col_data offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, vtx_bufs) == 0x18, "JfgBridgeModelInst.vtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, min_y) == 0x8E, "JfgBridgeModelInst.min_y offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, max_x) == 0x92, "JfgBridgeModelInst.max_x offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBridgeModelInst, max_y) == 0x94, "JfgBridgeModelInst.max_y offset mismatch");
#endif

/* 40-byte simulation node for each bridge segment joint. */
typedef struct JfgBridgeNode {
    f32 x;                              /* 0x00 */
    f32 y;                              /* 0x04 */
    f32 z;                              /* 0x08 */
    f32 sag_offset;                     /* 0x0C */
    f32 rest_sag;                       /* 0x10 */
    f32 osc_amp;                        /* 0x14 */
    f32 cur_y;                          /* 0x18 */
    f32 prev_y;                         /* 0x1C */
    f32 disp;                           /* 0x20 */
    s32 orig_x;                         /* 0x24 */
} JfgBridgeNode;

STATIC_ASSERT(sizeof(JfgBridgeNode) == 0x28, "JfgBridgeNode must be 40 bytes");
STATIC_ASSERT(offsetof(JfgBridgeNode, sag_offset) == 0x0C, "JfgBridgeNode.sag_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeNode, rest_sag) == 0x10, "JfgBridgeNode.rest_sag offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeNode, osc_amp) == 0x14, "JfgBridgeNode.osc_amp offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeNode, cur_y) == 0x18, "JfgBridgeNode.cur_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeNode, prev_y) == 0x1C, "JfgBridgeNode.prev_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeNode, disp) == 0x20, "JfgBridgeNode.disp offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeNode, orig_x) == 0x24, "JfgBridgeNode.orig_x offset mismatch");

/* Dynamic bridge physics state pointed to by obj->bridge_state (+0x68). */
typedef struct JfgBridgeState {
    JfgBridgeNode *nodes;               /* 0x00 */
    s32 snd_handle;                     /* 0x04 */
    f32 damping;                        /* 0x08 */
    f32 sag_step;                       /* 0x0C */
    f32 phase_time;                     /* 0x10 */
    f32 freq;                           /* 0x14 */
    f32 prev_sin;                       /* 0x18 */
    f32 max_amp;                        /* 0x1C */
    f32 amplitude;                      /* 0x20 */
    f32 stiffness;                      /* 0x24 */
    f32 snd_pitch_vel;                  /* 0x28 */
    s16 seg_spacing;                    /* 0x2C */
    s8 state;                           /* 0x2E */
    u8 last_node_idx;                   /* 0x2F */
    JfgBridgeNode node_storage[1];      /* 0x30 */
} JfgBridgeState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBridgeState, snd_handle) == 0x04, "JfgBridgeState.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, damping) == 0x08, "JfgBridgeState.damping offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, sag_step) == 0x0C, "JfgBridgeState.sag_step offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, phase_time) == 0x10, "JfgBridgeState.phase_time offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, freq) == 0x14, "JfgBridgeState.freq offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, prev_sin) == 0x18, "JfgBridgeState.prev_sin offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, max_amp) == 0x1C, "JfgBridgeState.max_amp offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, amplitude) == 0x20, "JfgBridgeState.amplitude offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, stiffness) == 0x24, "JfgBridgeState.stiffness offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, snd_pitch_vel) == 0x28, "JfgBridgeState.snd_pitch_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, seg_spacing) == 0x2C, "JfgBridgeState.seg_spacing offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, state) == 0x2E, "JfgBridgeState.state offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, last_node_idx) == 0x2F, "JfgBridgeState.last_node_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeState, node_storage) == 0x30, "JfgBridgeState.node_storage offset mismatch");
#endif

/* 28-byte floor contact record stored in hit_state->contacts. */
typedef struct JfgBridgeContact {
    Vec3f local_pos;                    /* 0x00..0x0B */
    f32 vel_x;                          /* 0x0C */
    f32 vel_y;                          /* 0x10 */
    f32 vel_z;                          /* 0x14 */
    u32 flags_18;                       /* 0x18 */
} JfgBridgeContact;

STATIC_ASSERT(sizeof(JfgBridgeContact) == 0x1C, "JfgBridgeContact must be 28 bytes");
STATIC_ASSERT(offsetof(JfgBridgeContact, vel_y) == 0x10, "JfgBridgeContact.vel_y offset mismatch");

/* Collision matrix and contact state pointed to by obj->hit_state (+0x5C). */
typedef struct JfgBridgeHitState {
    Mtx44 inv_matrices[2];              /* 0x00..0x7F */
    Mtx44 fwd_matrices[2];              /* 0x80..0xFF */
    BBox3f world_bounds;                /* 0x100..0x117 */
    u8 reserved_118[0x13];              /* 0x118..0x12A */
    u8 active_mtx_idx;                  /* 0x12B */
    u8 reserved_12C[0x06];              /* 0x12C..0x131 */
    u8 contact_count;                   /* 0x132 */
    u8 reserved_133;                    /* 0x133 */
    JfgBridgeContact *contacts;         /* 0x134 */
} JfgBridgeHitState;

STATIC_ASSERT(offsetof(JfgBridgeHitState, fwd_matrices) == 0x80, "JfgBridgeHitState.fwd_matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeHitState, world_bounds) == 0x100, "JfgBridgeHitState.world_bounds offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeHitState, active_mtx_idx) == 0x12B, "JfgBridgeHitState.active_mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeHitState, contact_count) == 0x132, "JfgBridgeHitState.contact_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBridgeHitState, contacts) == 0x134, "JfgBridgeHitState.contacts offset mismatch");
#endif

/* Level setup parameters passed to hitBridgeInit. */
typedef struct JfgBridgeSetup {
    u8 reserved_00[0x0A];               /* 0x00..0x09 */
    u8 stiffness_param;                 /* 0x0A */
    u8 amplitude_param;                 /* 0x0B */
    u8 scale_param;                     /* 0x0C */
    u8 rot_x_param;                     /* 0x0D */
    u8 damping_param;                   /* 0x0E */
    u8 reserved_0F;                     /* 0x0F */
    u8 seg_spacing;                     /* 0x10 */
} JfgBridgeSetup;

STATIC_ASSERT(offsetof(JfgBridgeSetup, stiffness_param) == 0x0A, "JfgBridgeSetup.stiffness_param offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeSetup, amplitude_param) == 0x0B, "JfgBridgeSetup.amplitude_param offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeSetup, scale_param) == 0x0C, "JfgBridgeSetup.scale_param offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeSetup, rot_x_param) == 0x0D, "JfgBridgeSetup.rot_x_param offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeSetup, damping_param) == 0x0E, "JfgBridgeSetup.damping_param offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeSetup, seg_spacing) == 0x10, "JfgBridgeSetup.seg_spacing offset mismatch");

/* Object type descriptor slice pointed to by obj->type_def (+0x40). */
typedef struct JfgBridgeTypeDef {
    f32 base_scale;                     /* 0x00 */
} JfgBridgeTypeDef;

/* Bridge object instance slice matching Rareware's object layout. */
typedef struct JfgBridgeObject {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 reserved_18[0x1C];               /* 0x18..0x33 */
    f32 max_x_scaled;                   /* 0x34 */
    u8 reserved_38[0x02];               /* 0x38..0x39 */
    s8 model_slot_idx;                  /* 0x3A */
    u8 reserved_3B[0x05];               /* 0x3B..0x3F */
    JfgBridgeTypeDef *type_def;         /* 0x40 */
    u8 reserved_44[0x18];               /* 0x44..0x5B */
    JfgBridgeHitState *hit_state;       /* 0x5C */
    u8 reserved_60[0x08];               /* 0x60..0x67 */
    JfgBridgeState *bridge_state;       /* 0x68 */
    Wave5ModsSmallJfgBridgeModelInst **model_slots;   /* 0x6C */
} JfgBridgeObject;

STATIC_ASSERT(offsetof(JfgBridgeObject, scale) == 0x08, "JfgBridgeObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeObject, pos) == 0x0C, "JfgBridgeObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeObject, max_x_scaled) == 0x34, "JfgBridgeObject.max_x_scaled offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeObject, model_slot_idx) == 0x3A, "JfgBridgeObject.model_slot_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBridgeObject, type_def) == 0x40, "JfgBridgeObject.type_def offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeObject, hit_state) == 0x5C, "JfgBridgeObject.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeObject, bridge_state) == 0x68, "JfgBridgeObject.bridge_state offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeObject, model_slots) == 0x6C, "JfgBridgeObject.model_slots offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Zero-cast ABI adapters bridging game_api.h signatures                       */
/* -------------------------------------------------------------------------- */

static inline void jfgBridgeHitInitObjectHit(
    JfgBridgeObject *obj,
    s16 health_06,
    s8 shape_type,
    s8 hit_group,
    s16 off_x,
    s16 off_y,
    s16 off_z,
    f32 scale_xz,
    f32 scale_y,
    f32 mass,
    f32 impulse_scale,
    u16 flags_0A
) {
    OpaquePtr obj_raw = obj;
    f32 *obj_f32 = obj_raw;

    hitInitObjectHit(
        obj_f32,
        health_06,
        shape_type,
        hit_group,
        off_x,
        off_y,
        off_z,
        scale_xz,
        scale_y,
        mass,
        impulse_scale,
        flags_0A
    );
}

static inline void jfgBridgePlaySfxXYZ(
    u16 sfx_id,
    Vec3f pos,
    u8 flags,
    s32 *handle_out
) {
    u32 x_bits = 0U;
    u32 z_bits = 0U;

    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    (void)amSndPlayXYZ(sfx_id, (s32)x_bits, pos.y, (s32)z_bits, flags, handle_out);
}

static inline OpaquePtr jfgBridgeS32HandleToOpaque(s32 handle) {
    return (OpaquePtr)(uintptr_t)(u32)handle;
}

static inline s32 jfgBridgeComputePitchByte(f32 pitch_pct) {
    if ((pitch_pct < 0.0f) || (pitch_pct >= 4294967296.0f)) {
        return JFG_BRIDGE_PITCH_MAX;
    }
    return (s32)((u32)pitch_pct & 0xFFU);
}

/* TODO: game_api.h mistypes hitBridgeMoveWith(OpaquePtr, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *)
 * as (f32, f32, f32 *, BytePtr *, f32 *, s32, s32). */
static inline JfgBridgeObject *jfgBridgeF32BitsToObj(f32 bits) {
    u32 raw_bits = 0U;

    memcpy(&raw_bits, &bits, sizeof(raw_bits));
    return (JfgBridgeObject *)(uintptr_t)raw_bits;
}

/* TODO: game_api.h mistypes hitBridgeMoveWith arg 1 (f32 *) as f32. */
static inline f32 *jfgBridgeF32BitsToF32Ptr(f32 bits) {
    u32 raw_bits = 0U;

    memcpy(&raw_bits, &bits, sizeof(raw_bits));
    return (f32 *)(uintptr_t)raw_bits;
}

/* TODO: game_api.h mistypes hitBridgeMoveWith arg 3 (f32 *) as BytePtr *. */
static inline f32 *jfgBridgeBytePtrPtrToF32Ptr(BytePtr *raw) {
    OpaquePtr tmp = raw;
    return tmp;
}

/* TODO: game_api.h mistypes hitBridgeMoveWith args 5,6 (f32 *) as s32. */
static inline f32 *jfgBridgeS32ToF32Ptr(s32 raw) {
    return (f32 *)(uintptr_t)(u32)raw;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B05_H */
