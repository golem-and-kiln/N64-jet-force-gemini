#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B11_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B11_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/render/mod_render_3.c and mod_render_3_ops.c
 * (batch wave5_mods_small_b11).
 */

/* Shard cluster physics and display-list generation constants. */
#define JFG_SHARD_GRAVITY_FP          0x7530
#define JFG_SHARD_TEX_NONE            0xFFU
#define JFG_SHARD_PART_HIDDEN_FLAG    0x400
#define JFG_SHARD_TEX_ANIM_BIT        0x40
#define JFG_SHARD_TEX_ANIM_STEP       0x100
#define JFG_SHARD_TEX_SHIFT_BITS      14U
#define JFG_SHARD_TRI_CMD             0x40U
#define JFG_SHARD_VTX_BATCH_MAX       24
#define JFG_SHARD_SPEED_MIN           50
#define JFG_SHARD_SPEED_MAX           300
#define JFG_SHARD_MM_TAG              ((s32)0xFF0000FFU)
#define JFG_SHARD_SEG_ADDR_MASK       0x0FFFFFFFU
#define JFG_SHARD_DL_OP_VTX           0x04000000U
#define JFG_SHARD_DL_OP_TRI           0x05000000U
#define JFG_SHARD_DL_OP_ENDDL         0xB8000000U

/* Laser beam constants. */
#define JFG_LASER_SFX_ID              0x125U
#define JFG_LASER_SFX_PRIORITY        1U
#define JFG_LASER_HIT_SHAPE           ((s8)1)
#define JFG_LASER_HIT_GROUP           ((s8)4)
#define JFG_LASER_HIT_SCALE_XZ        4.0f
#define JFG_LASER_HIT_SCALE_Y         4.0f
#define JFG_LASER_HIT_MASS            (-1.0f)
#define JFG_LASER_HIT_IMPULSE         1.0f
#define JFG_LASER_HIT_FLAGS           0x0011U
#define JFG_LASER_POLY_EXCLUDE_FLAGS  ((s32)0xCE000000U)

/* Window border drawing constants. */
#define JFG_WINDOW_MAX_RECTS          24

/* 10-byte model/shard vertex with 16-bit position and RGBA8 color. */
typedef struct JfgShardVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgShardVtx;

STATIC_ASSERT(sizeof(JfgShardVtx) == 0x0A, "JfgShardVtx must be 10 bytes");

/* 16-byte triangle descriptor shared by shard clusters and laser quads. */
typedef struct JfgShardTri {
    u8 cmd;                     /* 0x00 */
    u8 vtx_idx[3];              /* 0x01..0x03 */
    s16 uv[6];                  /* 0x04..0x0F */
} JfgShardTri;

STATIC_ASSERT(sizeof(JfgShardTri) == 0x10, "JfgShardTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgShardTri, uv) == 0x04, "JfgShardTri.uv offset mismatch");

/* 44-byte per-shard physics and local vertex offset record. */
typedef struct JfgShardPiece {
    s32 pos_x_fp;               /* 0x00 */
    s32 pos_y_fp;               /* 0x04 */
    s32 pos_z_fp;               /* 0x08 */
    s32 vel_x_fp;               /* 0x0C */
    s32 vel_y_fp;               /* 0x10 */
    s32 vel_z_fp;               /* 0x14 */
    s16 local_x[3];             /* 0x18..0x1D */
    s16 local_y[3];             /* 0x1E..0x23 */
    s16 local_z[3];             /* 0x24..0x29 */
    s16 reserved_2A;            /* 0x2A */
} JfgShardPiece;

STATIC_ASSERT(sizeof(JfgShardPiece) == 0x2C, "JfgShardPiece must be 44 bytes");
STATIC_ASSERT(offsetof(JfgShardPiece, vel_x_fp) == 0x0C, "JfgShardPiece.vel_x_fp offset mismatch");
STATIC_ASSERT(offsetof(JfgShardPiece, local_x) == 0x18, "JfgShardPiece.local_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShardPiece, local_y) == 0x1E, "JfgShardPiece.local_y offset mismatch");
STATIC_ASSERT(offsetof(JfgShardPiece, local_z) == 0x24, "JfgShardPiece.local_z offset mismatch");

/* Shard cluster instance state stored at obj->cluster_state (offset 0x68). */
typedef struct Wave5ModsSmallJfgShardClusterState {
    JfgShardPiece *pieces;      /* 0x00 */
    JfgShardVtx *vtx_buf;       /* 0x04 */
    JfgShardTri *tris;          /* 0x08 */
    BytePtr dl_buf;             /* 0x0C */
    OpaquePtr source_obj;       /* 0x10 */
    s32 floor_y_fp;             /* 0x14 */
    u16 shard_count;            /* 0x18 */
    s16 fade_delay;             /* 0x1A */
    s32 reserved_1C;            /* 0x1C */
    Vec3f center;               /* 0x20..0x2B */
} Wave5ModsSmallJfgShardClusterState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgShardClusterState, source_obj) == 0x10, "JfgShardClusterState.source_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgShardClusterState, floor_y_fp) == 0x14, "JfgShardClusterState.floor_y_fp offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgShardClusterState, shard_count) == 0x18, "JfgShardClusterState.shard_count offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgShardClusterState, fade_delay) == 0x1A, "JfgShardClusterState.fade_delay offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgShardClusterState, center) == 0x20, "JfgShardClusterState.center offset mismatch");
#endif

/* Texture descriptor header referenced by JfgShardTexSlot. */
typedef struct JfgShardTexHeader {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    u8 reserved_08[0x0A];       /* 0x08..0x11 */
    u16 anim_frame_limit;       /* 0x12 */
    u8 reserved_14[0x04];       /* 0x14..0x17 */
    u8 anim_loop;               /* 0x18 */
} JfgShardTexHeader;

STATIC_ASSERT(offsetof(JfgShardTexHeader, flags_06) == 0x06, "JfgShardTexHeader.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgShardTexHeader, anim_frame_limit) == 0x12, "JfgShardTexHeader.anim_frame_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgShardTexHeader, anim_loop) == 0x18, "JfgShardTexHeader.anim_loop offset mismatch");

/* Texture table entry inside JfgShardModel::textures. */
typedef struct JfgShardTexSlot {
    JfgShardTexHeader *tex;     /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgShardTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgShardTexSlot) == 8, "JfgShardTexSlot must be 8 bytes");
#endif

/* 8-byte texture animation slot populated during shard DL build. */
typedef struct JfgShardTexAnim {
    s16 base_frame;             /* 0x00 */
    s16 next_frame;             /* 0x02 */
    s32 flags_and_tex;          /* 0x04 */
} JfgShardTexAnim;

STATIC_ASSERT(sizeof(JfgShardTexAnim) == 8, "JfgShardTexAnim must be 8 bytes");

/* 16-byte model part descriptor (followed by sentinel entry for tri_end). */
typedef struct JfgShardModelPart {
    u8 tex_idx;                 /* 0x00 */
    s8 bone_indices[3];         /* 0x01..0x03 */
    s8 vtx_split_0;             /* 0x04 */
    s8 vtx_split_1;             /* 0x05 */
    s16 vtx_base;               /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u8 tex_shift_0A;            /* 0x0A */
    u8 tex_anim_shift;          /* 0x0B */
    s32 flags;                  /* 0x0C */
} JfgShardModelPart;

STATIC_ASSERT(sizeof(JfgShardModelPart) == 0x10, "JfgShardModelPart must be 16 bytes");
STATIC_ASSERT(offsetof(JfgShardModelPart, tri_start) == 0x08, "JfgShardModelPart.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgShardModelPart, tex_anim_shift) == 0x0B, "JfgShardModelPart.tex_anim_shift offset mismatch");
STATIC_ASSERT(offsetof(JfgShardModelPart, flags) == 0x0C, "JfgShardModelPart.flags offset mismatch");

/* Model definition slice accessed by shardclusterdestroy_step_1. */
typedef struct Wave5ModsSmallJfgShardModel {
    u8 reserved_00[0x11];       /* 0x00..0x10 */
    u8 has_tex_anim;            /* 0x11 */
    u8 reserved_12[0x04];       /* 0x12..0x15 */
    s16 part_count;             /* 0x16 */
    JfgShardTexSlot *textures;  /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
    JfgShardTri *tris;          /* 0x20 */
    JfgShardModelPart *parts;   /* 0x24 */
    JfgShardTexAnim *tex_anims; /* 0x28 */
} Wave5ModsSmallJfgShardModel;

/* Model instance slice accessed by shardclusterdestroy_step_1. */
typedef struct JfgShardModelInst {
    Wave5ModsSmallJfgShardModel *model;       /* 0x00 */
    JfgShardVtx *vertices;      /* 0x04 */
    u8 reserved_08[0x03];       /* 0x08..0x0A */
    s8 active_mtx_bank;         /* 0x0B */
    u32 reserved_0C;            /* 0x0C */
    JfgMtxFixed44 *mtx_banks[2]; /* 0x10..0x17 */
} JfgShardModelInst;

/* Object header slice for shard cluster and source model objects. */
typedef struct JfgShardObj {
    u8 reserved_00[0x39];       /* 0x00..0x38 */
    u8 alpha;                   /* 0x39 */
    s8 mesh_idx;                /* 0x3A */
    u8 reserved_3B[0x2D];       /* 0x3B..0x67 */
    Wave5ModsSmallJfgShardClusterState *cluster_state; /* 0x68 */
    JfgShardModelInst **model_insts;     /* 0x6C */
} JfgShardObj;

STATIC_ASSERT(offsetof(JfgShardObj, alpha) == 0x39, "JfgShardObj.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgShardObj, mesh_idx) == 0x3A, "JfgShardObj.mesh_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgShardObj, cluster_state) == 0x68, "JfgShardObj.cluster_state offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShardObj, model_insts) == 0x6C, "JfgShardObj.model_insts offset mismatch");
#endif

/* Spanner hand child state and object slices (BTSBSpannerHand). */
typedef struct JfgSpannerChildState {
    u32 reserved_00;            /* 0x00 */
    Vec3f child_pos;            /* 0x04..0x0F */
    Vec3f target_pos;           /* 0x10..0x1B */
} JfgSpannerChildState;

STATIC_ASSERT(offsetof(JfgSpannerChildState, child_pos) == 0x04, "JfgSpannerChildState.child_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSpannerChildState, target_pos) == 0x10, "JfgSpannerChildState.target_pos offset mismatch");

typedef struct JfgSpannerChildObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgSpannerChildState *state; /* 0x68 */
} JfgSpannerChildObj;

STATIC_ASSERT(offsetof(JfgSpannerChildObj, pos) == 0x0C, "JfgSpannerChildObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSpannerChildObj, state) == 0x68, "JfgSpannerChildObj.state offset mismatch");

typedef struct JfgSpannerParentState {
    u8 reserved_00[0xAC];       /* 0x00..0xAB */
    JfgSpannerChildObj *hand_obj; /* 0xAC */
} JfgSpannerParentState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpannerParentState, hand_obj) == 0xAC, "JfgSpannerParentState.hand_obj offset mismatch");
#endif

typedef struct JfgSpannerParentObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgSpannerParentState *state; /* 0x68 */
} JfgSpannerParentObj;

STATIC_ASSERT(offsetof(JfgSpannerParentObj, state) == 0x68, "JfgSpannerParentObj.state offset mismatch");

/* Laser beam initialization parameters passed to LaserBeamInit. */
typedef struct JfgLaserInitParams {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    s16 target_x;               /* 0x04 */
    s16 target_y;               /* 0x06 */
    s16 target_z;               /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
    Vec3f start_pos;            /* 0x0C..0x17 */
    u8 health_scale;            /* 0x18 */
    u8 reserved_19[0x03];       /* 0x19..0x1B */
    s32 owner_param_00;         /* 0x1C */
    s32 param_88;               /* 0x20 */
    s32 param_8C;               /* 0x24 */
} JfgLaserInitParams;

STATIC_ASSERT(offsetof(JfgLaserInitParams, target_x) == 0x04, "JfgLaserInitParams.target_x offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserInitParams, start_pos) == 0x0C, "JfgLaserInitParams.start_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserInitParams, health_scale) == 0x18, "JfgLaserInitParams.health_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserInitParams, owner_param_00) == 0x1C, "JfgLaserInitParams.owner_param_00 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserInitParams, param_88) == 0x20, "JfgLaserInitParams.param_88 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserInitParams, param_8C) == 0x24, "JfgLaserInitParams.param_8C offset mismatch");

/* Laser beam object state at obj->state (offset 0x68). */
typedef struct JfgLaserBeamState {
    s32 owner_param_00;         /* 0x00 */
    Vec3f target_pos;           /* 0x04..0x0F */
    Vec3f start_pos;            /* 0x10..0x1B */
    u8 health_scale;            /* 0x1C */
    u8 reserved_1D[0x03];       /* 0x1D..0x1F */
    JfgShardTri tris[2];        /* 0x20..0x3F */
    u8 reserved_40[0x40];       /* 0x40..0x7F */
    s8 active_flag;             /* 0x80 */
    u8 reserved_81[0x07];       /* 0x81..0x87 */
    s32 param_88;               /* 0x88 */
    s32 param_8C;               /* 0x8C */
    s32 snd_handle;             /* 0x90 */
} JfgLaserBeamState;

STATIC_ASSERT(offsetof(JfgLaserBeamState, target_pos) == 0x04, "JfgLaserBeamState.target_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, start_pos) == 0x10, "JfgLaserBeamState.start_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, health_scale) == 0x1C, "JfgLaserBeamState.health_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, tris) == 0x20, "JfgLaserBeamState.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, active_flag) == 0x80, "JfgLaserBeamState.active_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, param_88) == 0x88, "JfgLaserBeamState.param_88 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, param_8C) == 0x8C, "JfgLaserBeamState.param_8C offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamState, snd_handle) == 0x90, "JfgLaserBeamState.snd_handle offset mismatch");

/* Laser beam collision bounds and object definition slices. */
typedef struct JfgLaserColBounds {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    f32 radius;                 /* 0x0C */
    u8 poly_mask;               /* 0x10 */
    u8 reserved_11[0x03];       /* 0x11..0x13 */
} JfgLaserColBounds;

STATIC_ASSERT(offsetof(JfgLaserColBounds, radius) == 0x0C, "JfgLaserColBounds.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserColBounds, poly_mask) == 0x10, "JfgLaserColBounds.poly_mask offset mismatch");

typedef struct JfgLaserObjDef {
    u8 reserved_00[0x50];       /* 0x00..0x4F */
    JfgLaserColBounds *col_bounds; /* 0x50 */
} JfgLaserObjDef;

typedef struct JfgLaserBeamObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x18];       /* 0x28..0x3F */
    JfgLaserObjDef *def;        /* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    JfgLaserBeamState *state;   /* 0x68 */
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgLaserBeamObj;

STATIC_ASSERT(offsetof(JfgLaserBeamObj, pos) == 0x0C, "JfgLaserBeamObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamObj, vel) == 0x1C, "JfgLaserBeamObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamObj, def) == 0x40, "JfgLaserBeamObj.def offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLaserBeamObj, state) == 0x68, "JfgLaserBeamObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserBeamObj, runtime_flags) == 0x84, "JfgLaserBeamObj.runtime_flags offset mismatch");
#endif

/* Track intersection output struct populated by trackGetIntersect. */
typedef struct JfgLaserIntersectHit {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    Vec3f hit_pos;              /* 0x10..0x1B */
    f32 hit_dist;               /* 0x1C */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
    u32 reserved_28;            /* 0x28 */
} JfgLaserIntersectHit;

/* 9-byte window border template entry and 12-byte output rectangle for fxDrawWindow. */
typedef struct JfgWindowRectEntry {
    s8 x0_mode;
    s8 x0_off;
    s8 y0_mode;
    s8 y0_off;
    s8 x1_mode;
    s8 x1_off;
    s8 y1_mode;
    s8 y1_off;
    s8 alpha_scale;
} JfgWindowRectEntry;

STATIC_ASSERT(sizeof(JfgWindowRectEntry) == 9, "JfgWindowRectEntry must be 9 bytes");

typedef struct JfgWindowRect {
    s16 x0;                     /* 0x00 */
    s16 y0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 y1;                     /* 0x06 */
    u32 color;                  /* 0x08 */
} JfgWindowRect;

STATIC_ASSERT(sizeof(JfgWindowRect) == 0x0C, "JfgWindowRect must be 12 bytes");

/* ABI adapter helpers bridging game_api.h signatures without casts in .c files. */

static inline BytePtr jfgShardGetMakeBuffer(s32 *out_size) {
    OpaquePtr raw = modGetMakeBuffer(out_size);
    return raw;
}

static inline u32 jfgShardToSegAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr & JFG_SHARD_SEG_ADDR_MASK;
}

static inline void jfgShardEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgShardCopyGfx(BytePtr dst_raw, BytePtr src_raw, s32 cmd_count) {
    JfgGfxCommand *dst = (JfgGfxCommand *)(void *)dst_raw;
    const JfgGfxCommand *src = (const JfgGfxCommand *)(const void *)src_raw;
    s32 i;

    for (i = 0; i < cmd_count; i++) {
        dst[i] = src[i];
    }
}

static inline f32 *jfgLaserObjAsF32Handle(OpaquePtr obj_raw) {
    return (f32 *)obj_raw;
}

static inline s32 jfgLaserF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgLaserSndHandleAsOpaque(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline s32 jfgLaserObjAsS32Word(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline BytePtr *jfgWindowWordAsByteCursor(s32 addr) {
    return (BytePtr *)(uintptr_t)(u32)addr;
}

static inline s16 *jfgWindowCountAsS16Ptr(s32 count) {
    return (s16 *)(intptr_t)count;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B11_H */
