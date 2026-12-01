#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B18_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B18_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/camera/mod_camera_1_ops.c and mod_camera_2.c
 * (batch wave5_mods_small_b18).
 */

/* Spline camera constants. */
#define JFG_OBJ_TYPE_SPLINE_CAM_NODE     0x12
#define JFG_SPLINE_LINK_SLOTS            3
#define JFG_SPLINE_LINK_NONE             0xFFU
#define JFG_SPLINE_CHECK_STEP_BACK       (-0.08f)
#define JFG_SPLINE_BRANCH_STEP           0.75f
#define JFG_SPLINE_BRANCH_SPAN           1.5f
#define JFG_SPLINE_MAX_CANDIDATES        4
#define JFG_SPLINE_MAX_TRACKERS          2
#define JFG_SPLINE_ANGLE_HALF            32768.0f
#define JFG_SPLINE_ANGLE_FULL            65536.0f
#define JFG_SPLINE_YAW_FLIP              0x8000

/* Hovership control constants. */
#define JFG_HOVERSHIP_VEL_MIN            (-25.0f)
#define JFG_HOVERSHIP_VEL_MAX            25.0f
#define JFG_HOVERSHIP_VEL_Y_MIN          (-20.0f)
#define JFG_HOVERSHIP_VEL_Y_MAX          10.0f
#define JFG_HOVERSHIP_STICK_MAX          65.0f
#define JFG_HOVERSHIP_BOOST_STICK_MIN    60.0f
#define JFG_HOVERSHIP_BOOST_THRESHOLD    0x12D
#define JFG_HOVERSHIP_BOOST_STATE        3
#define JFG_HOVERSHIP_RUMBLE_STRENGTH    0x28
#define JFG_HOVERSHIP_RUMBLE_DURATION    0.2f
#define JFG_HOVERSHIP_AIR_TIMER_MAX      0x10
#define JFG_HOVERSHIP_POLY_MASK          0x2000
#define JFG_HOVERSHIP_FLOOR_MARGIN       16.0f
#define JFG_HOVERSHIP_MIN_DRAW_DIST      0x100
#define JFG_HOVERSHIP_ENGINE_SFX         0x18EU
#define JFG_HOVERSHIP_PITCH_SCALE        100.0f
#define JFG_HOVERSHIP_SHIELD_SX          1.5f
#define JFG_HOVERSHIP_SHIELD_SY          0.5f
#define JFG_HOVERSHIP_SHIELD_TIMER       0x28
#define JFG_HOVERSHIP_AIM_RANGE          1000.0f
#define JFG_HOVERSHIP_AIM_CONE_YAW       10.0f
#define JFG_HOVERSHIP_AIM_CONE_PITCH     60.0f
#define JFG_HOVERSHIP_AIM_LOCK_YAW       15.0f
#define JFG_HOVERSHIP_AIM_LOCK_PITCH     65.0f
#define JFG_HOVERSHIP_ANIM_Y_SCALE       16.0f
#define JFG_HOVERSHIP_ANIM_Y_MAX         20.0f
#define JFG_HOVERSHIP_FLAG_540_CLEAR     0x04U
#define JFG_HOVERSHIP_RUNTIME_FLASH_FLAG 0x80
#define JFG_HOVERSHIP_JET_FLAME_IGNITE   3
#define JFG_HOVERSHIP_RACE_MULTI_TYPE    4

typedef enum JfgHovershipMoveState {
    JFG_HOVERSHIP_MOVE_IDLE     = 0,
    JFG_HOVERSHIP_MOVE_AIRBORNE = 3,
    JFG_HOVERSHIP_MOVE_AIM_A    = 5,
    JFG_HOVERSHIP_MOVE_STATE_10 = 10,
    JFG_HOVERSHIP_MOVE_AIM_B    = 11
} JfgHovershipMoveState;

struct JfgSplineNode;

/* 12-byte spline link slot connecting a node along one spline ID. */
typedef struct JfgSplineNodeLink {
    u8 link_id;                     /* 0x00 (0xFF = unused) */
    u8 prev_cap_flag;               /* 0x01 */
    u8 next_cap_flag;               /* 0x02 */
    u8 reserved_03;                 /* 0x03 */
    struct JfgSplineNode *prev_node; /* 0x04 */
    struct JfgSplineNode *next_node; /* 0x08 */
} JfgSplineNodeLink;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSplineNodeLink) == 0x0C, "JfgSplineNodeLink must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSplineNodeLink, prev_node) == 0x04, "JfgSplineNodeLink.prev_node offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineNodeLink, next_node) == 0x08, "JfgSplineNodeLink.next_node offset mismatch");
#endif

/* Spline camera node state pointed to by obj->state_ptr on type 0x12 objects. */
typedef struct JfgSplineNode {
    u8 spline_id;                   /* 0x00 */
    u8 node_id;                     /* 0x01 */
    s16 radius;                     /* 0x02 */
    f32 cam_offset;                 /* 0x04 */
    Vec3f player_pos;               /* 0x08..0x13 */
    Vec3f cam_pos;                  /* 0x14..0x1F */
    Vec3f cam_rot;                  /* 0x20..0x2B */
    JfgSplineNodeLink links[JFG_SPLINE_LINK_SLOTS]; /* 0x2C..0x4F */
} JfgSplineNode;

STATIC_ASSERT(offsetof(JfgSplineNode, cam_offset) == 0x04, "JfgSplineNode.cam_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineNode, player_pos) == 0x08, "JfgSplineNode.player_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineNode, cam_pos) == 0x14, "JfgSplineNode.cam_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineNode, cam_rot) == 0x20, "JfgSplineNode.cam_rot offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSplineNode, links) == 0x2C, "JfgSplineNode.links offset mismatch");
STATIC_ASSERT(sizeof(JfgSplineNode) == 0x50, "JfgSplineNode must be 80 bytes");
#endif

/* Active spline camera cursor/tracker passed to splinecamMovementCheck and splinecamCameraPos. */
typedef struct JfgSplineCamTracker {
    s16 flags_00;                   /* 0x00 */
    s16 spline_id;                  /* 0x02 */
    JfgSplineNode *node;            /* 0x04 */
    f32 t;                          /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    f32 dist_sq;                    /* 0x18 */
    f32 blend_weight;               /* 0x1C */
} JfgSplineCamTracker;

STATIC_ASSERT(offsetof(JfgSplineCamTracker, spline_id) == 0x02, "JfgSplineCamTracker.spline_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSplineCamTracker, node) == 0x04, "JfgSplineCamTracker.node offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamTracker, t) == 0x08, "JfgSplineCamTracker.t offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamTracker, pos) == 0x0C, "JfgSplineCamTracker.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamTracker, dist_sq) == 0x18, "JfgSplineCamTracker.dist_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamTracker, blend_weight) == 0x1C, "JfgSplineCamTracker.blend_weight offset mismatch");
STATIC_ASSERT(sizeof(JfgSplineCamTracker) == 0x20, "JfgSplineCamTracker must be 32 bytes");
#endif

/* Half-pair spline sample evaluated by splinecammakespline_step_8. */
typedef struct JfgSplineEvalSample {
    JfgSplineNode *node;            /* 0x00 */
    f32 t;                          /* 0x04 */
    Vec3f pos;                      /* 0x08..0x13 */
    f32 dist_sq;                    /* 0x14 */
} JfgSplineEvalSample;

/* Bidirectional candidate pair tested around a spline node during movement checks. */
typedef struct JfgSplineEvalPair {
    JfgSplineEvalSample neg;        /* 0x00..0x17 */
    JfgSplineEvalSample pos;        /* 0x18..0x2F */
    f32 step_size;                  /* 0x30 */
    s32 spline_id;                  /* 0x34 */
} JfgSplineEvalPair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSplineEvalSample) == 0x18, "JfgSplineEvalSample must be 24 bytes");
STATIC_ASSERT(offsetof(JfgSplineEvalPair, pos) == 0x18, "JfgSplineEvalPair.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineEvalPair, step_size) == 0x30, "JfgSplineEvalPair.step_size offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineEvalPair, spline_id) == 0x34, "JfgSplineEvalPair.spline_id offset mismatch");
STATIC_ASSERT(sizeof(JfgSplineEvalPair) == 0x38, "JfgSplineEvalPair must be 56 bytes");
#endif

/* Target descriptor slice passed to splinecamCameraPos / lobbycamGetFocalPoint. */
typedef struct JfgSplineTarget {
    u8 reserved_00[0x06];           /* TODO: verify header bytes 0x00..0x05 */
    s16 use_ypr;                    /* 0x06 */
    Vec3f pos;                      /* 0x08..0x13 */
} JfgSplineTarget;

STATIC_ASSERT(offsetof(JfgSplineTarget, use_ypr) == 0x06, "JfgSplineTarget.use_ypr offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineTarget, pos) == 0x08, "JfgSplineTarget.pos offset mismatch");

/* Object list entry slice scanned by splinecammakespline_step_11. */
typedef struct JfgSplineObjEntry {
    u8 reserved_00[0x48];           /* TODO: verify object fields 0x00..0x47 */
    s16 obj_type;                   /* 0x48 */
    u8 reserved_4A[0x1E];           /* TODO: verify object fields 0x4A..0x67 */
    JfgSplineNode *node;            /* 0x68 */
} JfgSplineObjEntry;

STATIC_ASSERT(offsetof(JfgSplineObjEntry, obj_type) == 0x48, "JfgSplineObjEntry.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSplineObjEntry, node) == 0x68, "JfgSplineObjEntry.node offset mismatch");
#endif

/* Active camera object slice pointed to by controlcam. */
typedef struct JfgHovershipCamObj {
    s16 rot_x;                      /* 0x00 */
} JfgHovershipCamObj;

/* Control rig slice pointed to by state->rig (+0x360). */
typedef struct JfgHovershipRig {
    u8 reserved_00[0x05];           /* TODO: verify rig header bytes 0x00..0x04 */
    u8 ground_mask;                 /* 0x05 */
} JfgHovershipRig;

STATIC_ASSERT(offsetof(JfgHovershipRig, ground_mask) == 0x05, "JfgHovershipRig.ground_mask offset mismatch");

/* Object definition slice pointed to by obj->def (+0x4C). */
typedef struct JfgHovershipObjDef {
    u8 reserved_00[0x06];           /* TODO: verify def header bytes 0x00..0x05 */
    s16 min_draw_dist;              /* 0x06 */
} JfgHovershipObjDef;

STATIC_ASSERT(offsetof(JfgHovershipObjDef, min_draw_dist) == 0x06, "JfgHovershipObjDef.min_draw_dist offset mismatch");

/* Model instance slice referenced by obj->model_insts[obj->model_lod_idx]. */
typedef struct JfgHovershipModelInst {
    OpaquePtr model_hdr;            /* 0x00 */
    u8 reserved_04[0x06];           /* TODO: verify model inst bytes 0x04..0x09 */
    s8 anim_dirty;                  /* 0x0A */
    s8 mtx_buf_idx;                 /* 0x0B */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    s32 *matrices[2];               /* 0x10..0x17 */
} JfgHovershipModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHovershipModelInst, anim_dirty) == 0x0A, "JfgHovershipModelInst.anim_dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipModelInst, mtx_buf_idx) == 0x0B, "JfgHovershipModelInst.mtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipModelInst, matrices) == 0x10, "JfgHovershipModelInst.matrices offset mismatch");
#endif

/* Hovership player control state referenced by obj->state (+0x68). */
typedef struct JfgHovershipState {
    s8 player_idx;                  /* 0x000 */
    u8 reserved_001[0x03];          /* 0x001..0x003 */
    f32 forward_vel;                /* 0x004 */
    f32 side_vel;                   /* 0x008 */
    u8 reserved_00C[0x08];          /* 0x00C..0x013 */
    f32 anim_speed_14;              /* 0x014 */
    u8 reserved_018[0x30];          /* TODO: verify state fields 0x018..0x047 */
    f32 squash_y;                   /* 0x048 */
    u8 reserved_04C[0x04];          /* 0x04C..0x04F */
    f32 forward_z;                  /* 0x050 */
    f32 forward_x;                  /* 0x054 */
    f32 forward_y;                  /* 0x058 */
    f32 floor_height;               /* 0x05C */
    f32 floor_penetration;          /* 0x060 */
    u8 reserved_064[0x58];          /* TODO: verify state fields 0x064..0x0BB */
    s32 xyz_snd_handle;             /* 0x0BC */
    u8 reserved_0C0[0x0C];          /* 0x0C0..0x0CB */
    s32 direct_snd_handle;          /* 0x0CC */
    u8 reserved_0D0[0x3D];          /* TODO: verify state fields 0x0D0..0x10C */
    u8 cam_flags_10D;               /* 0x10D */
    u8 reserved_10E[0x0E];          /* 0x10E..0x11B */
    s16 aim_yaw;                    /* 0x11C */
    s16 lean_yaw;                   /* 0x11E */
    s16 lean_pitch;                 /* 0x120 */
    u8 reserved_122[0x27];          /* TODO: verify state fields 0x122..0x148 */
    s8 disable_pad_timer;           /* 0x149 */
    s8 boost_state;                 /* 0x14A */
    s8 invuln_flash_timer;          /* 0x14B */
    u8 reserved_14C[0x39];          /* TODO: verify state fields 0x14C..0x184 */
    s8 air_timer;                   /* 0x185 */
    u8 reserved_186[0x02];          /* 0x186..0x187 */
    u8 lock_flags_188;              /* 0x188 */
    u8 reserved_189[0x0F];          /* 0x189..0x197 */
    u8 flag_198;                    /* 0x198 */
    u8 reserved_199[0x5B];          /* TODO: verify state fields 0x199..0x1F3 */
    s8 sniper_aim_flag;             /* 0x1F4 */
    u8 reserved_1F5[0x04];          /* 0x1F5..0x1F8 */
    u8 flag_1F9;                    /* 0x1F9 */
    u8 flag_1FA;                    /* 0x1FA */
    u8 reserved_1FB[0x45];          /* TODO: verify state fields 0x1FB..0x23F */
    s16 anim_cmd_buf[0x90];         /* 0x240..0x35F */
    JfgHovershipRig *rig;           /* 0x360 */
    u8 reserved_364[0x1CE];         /* TODO: verify state fields 0x364..0x531 */
    u8 ground_bit_532;              /* 0x532 */
    u8 reserved_533[0x0D];          /* 0x533..0x53F */
    u8 state_flags_540;             /* 0x540 */
    u8 reserved_541[0x27];          /* TODO: verify state fields 0x541..0x567 */
    u8 move_state;                  /* 0x568 */
    u8 reserved_569;                /* 0x569 */
    u8 prev_move_state;             /* 0x56A */
    u8 reserved_56B[0x11];          /* 0x56B..0x57B */
    f32 ground_y;                   /* 0x57C */
    u8 reserved_580[0x0C];          /* 0x580..0x58B */
    s16 boost_timer;                /* 0x58C */
    u8 reserved_58E[0x2E];          /* TODO: verify state fields 0x58E..0x5BB */
    OpaquePtr shield_obj;           /* 0x5BC */
    u8 reserved_5C0[0x20];          /* 0x5C0..0x5DF */
    OpaquePtr extra_snds[3];        /* 0x5E0..0x5EB */
} JfgHovershipState;

STATIC_ASSERT(offsetof(JfgHovershipState, forward_vel) == 0x004, "JfgHovershipState.forward_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, squash_y) == 0x048, "JfgHovershipState.squash_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, forward_z) == 0x050, "JfgHovershipState.forward_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, floor_penetration) == 0x060, "JfgHovershipState.floor_penetration offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, xyz_snd_handle) == 0x0BC, "JfgHovershipState.xyz_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, direct_snd_handle) == 0x0CC, "JfgHovershipState.direct_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, cam_flags_10D) == 0x10D, "JfgHovershipState.cam_flags_10D offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, aim_yaw) == 0x11C, "JfgHovershipState.aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, anim_cmd_buf) == 0x240, "JfgHovershipState.anim_cmd_buf offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHovershipState, rig) == 0x360, "JfgHovershipState.rig offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, ground_bit_532) == 0x532, "JfgHovershipState.ground_bit_532 offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, state_flags_540) == 0x540, "JfgHovershipState.state_flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, move_state) == 0x568, "JfgHovershipState.move_state offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, ground_y) == 0x57C, "JfgHovershipState.ground_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, boost_timer) == 0x58C, "JfgHovershipState.boost_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, shield_obj) == 0x5BC, "JfgHovershipState.shield_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipState, extra_snds) == 0x5E0, "JfgHovershipState.extra_snds offset mismatch");
#endif

/* Hovership object instance slice passed to hovershipControl. */
typedef struct JfgHovershipObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 reserved_28[0x12];           /* 0x28..0x39 */
    s8 model_lod_idx;               /* 0x3A */
    u8 reserved_3B[0x11];           /* 0x3B..0x4B */
    JfgHovershipObjDef *def;        /* 0x4C */
    u8 reserved_50[0x04];           /* 0x50..0x53 */
    OpaquePtr light_ptr;            /* 0x54 */
    u8 reserved_58[0x10];           /* 0x58..0x67 */
    JfgHovershipState *state;       /* 0x68 */
    JfgHovershipModelInst **model_insts; /* 0x6C */
    u8 reserved_70[0x14];           /* 0x70..0x83 */
    s32 runtime_flags;              /* 0x84 */
} JfgHovershipObj;

STATIC_ASSERT(offsetof(JfgHovershipObj, pos) == 0x0C, "JfgHovershipObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipObj, vel) == 0x1C, "JfgHovershipObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipObj, model_lod_idx) == 0x3A, "JfgHovershipObj.model_lod_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHovershipObj, def) == 0x4C, "JfgHovershipObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipObj, light_ptr) == 0x54, "JfgHovershipObj.light_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipObj, state) == 0x68, "JfgHovershipObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipObj, model_insts) == 0x6C, "JfgHovershipObj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipObj, runtime_flags) == 0x84, "JfgHovershipObj.runtime_flags offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h and jfg_overlay_globals.h signatures. */

static inline JfgSplineNode *jfgSplineStep5(
    JfgSplineNode *node,
    s16 spline_id,
    f32 x,
    f32 y,
    f32 z,
    f32 *out_blend
) {
    OpaquePtr raw = splinecammakespline_step_5(
        (BytePtr *)(void *)node,
        (BytePtr *)(intptr_t)spline_id,
        x,
        y,
        z,
        out_blend
    );
    return raw;
}

static inline void jfgSplineStep6(
    JfgSplineNode **node_ptr,
    s32 spline_id,
    f32 *t_ptr,
    f32 step
) {
    splinecammakespline_step_6(
        (BytePtr *)(void *)node_ptr,
        (BytePtr *)(intptr_t)spline_id,
        t_ptr,
        step
    );
}

static inline void jfgSplineStep8(
    JfgSplineEvalPair *pair,
    f32 target_x,
    f32 target_y,
    f32 *target_z_raw
) {
    splinecammakespline_step_8((BytePtr *)(void *)pair, target_x, target_y, target_z_raw);
}

static inline JfgSplineNode *jfgSplineStep2(JfgSplineNode *node, s16 spline_id) {
    OpaquePtr raw = splinecammakespline_step_2(
        (BytePtr *)(void *)node,
        (BytePtr *)(intptr_t)spline_id
    );
    return raw;
}

static inline void jfgSplineStep9(f32 a0, f32 a1, f32 a2, f32 a3, f32 *out_angles) {
    s32 a2_bits = 0;
    s32 a3_bits = 0;

    memcpy(&a2_bits, &a2, sizeof(a2_bits));
    memcpy(&a3_bits, &a3, sizeof(a3_bits));
    splinecammakespline_step_9(a0, a1, a2_bits, a3_bits, out_angles);
}

static inline s32 jfgSplineStep10(
    JfgSplineNode *node,
    s32 spline_id,
    JfgSplineNode **out_prev,
    JfgSplineNode **out_curr,
    JfgSplineNode **out_next,
    JfgSplineNode **out_next2
) {
    return splinecammakespline_step_10(
        (BytePtr *)(void *)node,
        (BytePtr *)(intptr_t)spline_id,
        (BytePtr *)(void *)out_prev,
        (BytePtr *)(void *)out_curr,
        (BytePtr *)(void *)out_next,
        (BytePtr *)(void *)out_next2
    );
}

static inline JfgSplineNode *jfgSplineRawToNode(BytePtr *raw) {
    return (JfgSplineNode *)(void *)raw;
}

static inline JfgSplineNode **jfgSplineRawToNodePtr(BytePtr *raw) {
    return (JfgSplineNode **)(void *)raw;
}

static inline s32 jfgSplineRawToId(BytePtr *raw) {
    return (s32)(intptr_t)raw;
}

static inline JfgSplineObjEntry **jfgSplineObjListFromAddr(s32 addr) {
    return (JfgSplineObjEntry **)(uintptr_t)(u32)addr;
}

static inline BytePtr jfgSplineNodeToBytePtr(JfgSplineNode *node) {
    return (BytePtr)(void *)node;
}

static inline void jfgSplinecamEvalPlayerPos(
    JfgSplineNode *node,
    s32 spline_id,
    f32 t,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z
) {
    JfgSplineNode *prev = NULL;
    JfgSplineNode *curr = NULL;
    JfgSplineNode *next = NULL;
    JfgSplineNode *next2 = NULL;

    if (jfgSplineStep10(node, spline_id, &prev, &curr, &next, &next2) != 0) {
        *out_x = splinePos(prev->player_pos.x, curr->player_pos.x, next->player_pos.x, next2->player_pos.x, t);
        *out_y = splinePos(prev->player_pos.y, curr->player_pos.y, next->player_pos.y, next2->player_pos.y, t);
        *out_z = splinePos(prev->player_pos.z, curr->player_pos.z, next->player_pos.z, next2->player_pos.z, t);
    }
}

static inline f32 *jfgHovershipSpeedMulTable(void) {
    return (f32 *)(void *)&gMod053_hovershipcamera_bss_4;
}

static inline f32 *jfgHovershipBss5Table(void) {
    return (f32 *)(void *)&gMod053_hovershipcamera_bss_5;
}

static inline f32 *jfgHovershipBss6Table(void) {
    return (f32 *)(void *)&gMod053_hovershipcamera_bss_6;
}

static inline s16 *jfgHovershipLeanTargetYawPtr(void) {
    return (s16 *)(void *)&gMod053_hovershipcamera_bss_2;
}

static inline s16 *jfgHovershipLeanTargetPitchPtr(void) {
    return (s16 *)(void *)&gMod053_hovershipcamera_bss_3;
}

static inline s16 *jfgHovershipGetAnimCmdCursor(void) {
    OpaquePtr raw = gMod053_hovershipcamera_bss_1;
    return raw;
}

static inline void jfgHovershipSetAnimCmdCursor(s16 *cursor) {
    gMod053_hovershipcamera_bss_1 = cursor;
}

static inline const JfgHovershipCamObj *jfgHovershipCamObj(void) {
    return (const JfgHovershipCamObj *)(uintptr_t)controlcam;
}

static inline const u32 *jfgHovershipControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline s32 jfgHovershipF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgHovershipS32ToOpaque(s32 val) {
    return (OpaquePtr)(intptr_t)val;
}

static inline void jfgHovershipControlFSUvels(JfgHovershipObj *obj, JfgHovershipState *state) {
    controlFSUvels(obj, (s32)(intptr_t)state);
}

static inline void jfgHovershipStep3(
    s16 *obj_raw,
    JfgHovershipState *state,
    f32 speed,
    s16 yaw,
    f32 dt
) {
    hovershipcamera_step_3(obj_raw, (s32)(intptr_t)state, speed, yaw, dt);
}

static inline void jfgHovershipGenAnimMatrices(
    JfgHovershipModelInst *inst,
    OpaquePtr model_hdr,
    OpaquePtr obj_raw,
    f32 squash_y,
    f32 trans_y
) {
    modGenAnimMatrices((BytePtr)(void *)inst, model_hdr, obj_raw, squash_y, trans_y);
}

static inline void jfgHovershipStep9(
    OpaquePtr model_hdr,
    JfgHovershipModelInst *inst,
    JfgHovershipState *state,
    s8 dirty
) {
    hovershipcamera_step_9((s32)(intptr_t)model_hdr, inst, state, dirty);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B18_H */
