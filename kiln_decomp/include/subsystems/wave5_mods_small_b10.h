#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B10_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B10_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed beam, window-beam, and fire-explosion structures, constants, and
 * zero-cast ABI adapters for:
 *   - src/game/modules/render/mod_render_2_helpers.c
 *   - src/game/modules/render/mod_render_2_ops.c
 * (batch wave5_mods_small_b10).
 */

/* KSEG0-to-segment-0 address mask/offset used in display list commands. */
#define JFG_BEAM_KSEG0_BIT          0x80000000U

/* Display list GBI opcodes and constants used by beamDraw and windowDrawBeams. */
#define JFG_BEAM_GFX_VTX_BASE       0x04000000U
#define JFG_BEAM_GFX_VTX_INNER_CMD  0x04000030U
#define JFG_BEAM_GFX_VTX_OUTER_CMD  0x04000058U
#define JFG_BEAM_GFX_TRI_BASE       0x05000000U
#define JFG_BEAM_GFX_TRI_INNER_CMD  0x05100020U
#define JFG_BEAM_GFX_TRI_OUTER_CMD  0x05710080U
#define JFG_BEAM_GFX_MODELDL        0xBF000000U
#define JFG_BEAM_GFX_SETPRIMCOLOR   0xFA000000U
#define JFG_BEAM_GFX_SETENVCOLOR    0xFB000000U

#define JFG_BEAM_COLOR_WHITE        0xFFFFFFFFU
#define JFG_BEAM_COLOR_INNER_PRIM   0xFFFFFFD0U
#define JFG_BEAM_COLOR_ENV_MASK     0xFFFFFF00U

/* Beam configuration and draw flags (JfgBeamState::config_flags / draw_flags). */
#define JFG_BEAM_FLAG_INNER         0x01U
#define JFG_BEAM_FLAG_EXTRUDE       0x02U
#define JFG_BEAM_FLAG_SECONDARY     0x04U
#define JFG_BEAM_TEX_MODE           0x17
#define JFG_BEAM_DESTRUCT_TYPE      2
#define JFG_BEAM_DESTRUCT_TIMER     2
#define JFG_BEAM_SCROLL_WRAP_MASK   0x03FF
#define JFG_BEAM_SCROLL_TRI_COUNT   8
#define JFG_BEAM_QUAD_VERTS         4
#define JFG_BEAM_MAX_VERTS          8

/* Window beam constants (windowMakeBeams / windowDrawBeams). */
#define JFG_WINDOW_TEX_MODE         0x16
#define JFG_WINDOW_NO_TEX           0xFFU
#define JFG_WINDOW_BATCH_SKIP_FLAG  0x0400

/* Fire explosion initial mode (fireExplosionInit). */
#define JFG_FIRE_EXP_MODE_INIT      4

/* 10-byte vertex record shared by beam and window-beam dynamic vertex buffers. */
typedef struct JfgBeamVertex {
    s16 x;      /* 0x00 */
    s16 y;      /* 0x02 */
    s16 z;      /* 0x04 */
    u8 r;       /* 0x06 */
    u8 g;       /* 0x07 */
    u8 b;       /* 0x08 */
    u8 a;       /* 0x09 */
} JfgBeamVertex;

STATIC_ASSERT(sizeof(JfgBeamVertex) == 0x0A, "JfgBeamVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgBeamVertex, r) == 0x06, "JfgBeamVertex.r offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamVertex, a) == 0x09, "JfgBeamVertex.a offset mismatch");

/* 16-byte triangle UV record in mod_076_beamdraw and window model triangle tables. */
typedef struct Wave5ModsSmallJfgBeamTri {
    u8 reserved_00[4];  /* 0x00..0x03 */
    s16 u0;             /* 0x04 */
    s16 v0;             /* 0x06 */
    s16 u1;             /* 0x08 */
    s16 v1;             /* 0x0A */
    s16 u2;             /* 0x0C */
    s16 v2;             /* 0x0E */
} Wave5ModsSmallJfgBeamTri;

STATIC_ASSERT(sizeof(Wave5ModsSmallJfgBeamTri) == 0x10, "JfgBeamTri must be 16 bytes");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBeamTri, v0) == 0x06, "JfgBeamTri.v0 offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBeamTri, v1) == 0x0A, "JfgBeamTri.v1 offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgBeamTri, v2) == 0x0E, "JfgBeamTri.v2 offset mismatch");

/* 6-byte base V-coordinate triplet scrolled by beamScroll. */
typedef struct JfgBeamScrollCoords {
    s16 v0;     /* 0x00 */
    s16 v1;     /* 0x02 */
    s16 v2;     /* 0x04 */
} JfgBeamScrollCoords;

STATIC_ASSERT(sizeof(JfgBeamScrollCoords) == 0x06, "JfgBeamScrollCoords must be 6 bytes");

/* Beam setup record passed to beamInit. */
typedef struct JfgBeamSetup {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 width_units;        /* 0x0A */
    u16 height_units;       /* 0x0C */
    s16 offset_x;           /* 0x0E */
    s16 offset_y;           /* 0x10 */
    s16 offset_z;           /* 0x12 */
    u8 min_dist_units;      /* 0x14 */
    u8 max_dist_units;      /* 0x15 */
    u8 color_r;             /* 0x16 */
    u8 color_g;             /* 0x17 */
    u8 color_b;             /* 0x18 */
    u8 color_a;             /* 0x19 */
    u16 beam_length_units;  /* 0x1A */
    u8 scale_x_units;       /* 0x1C */
    u8 scale_y_units;       /* 0x1D */
    u8 config_flags;        /* 0x1E */
    s8 rot_z_shifted;       /* 0x1F */
    s16 rot_y;              /* 0x20 */
    s16 rot_x;              /* 0x22 */
} JfgBeamSetup;

STATIC_ASSERT(offsetof(JfgBeamSetup, width_units) == 0x0A, "JfgBeamSetup.width_units offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamSetup, offset_x) == 0x0E, "JfgBeamSetup.offset_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamSetup, min_dist_units) == 0x14, "JfgBeamSetup.min_dist_units offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamSetup, beam_length_units) == 0x1A, "JfgBeamSetup.beam_length_units offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamSetup, rot_x) == 0x22, "JfgBeamSetup.rot_x offset mismatch");

/* Beam runtime state attached to JfgBeamObject::state (0xD0 bytes). */
typedef struct JfgBeamState {
    JfgBeamVertex verts[2][JFG_BEAM_MAX_VERTS]; /* 0x00..0x9F */
    Vec3f offset;                               /* 0xA0..0xAB */
    f32 width;                                  /* 0xAC */
    f32 height;                                 /* 0xB0 */
    f32 beam_length;                            /* 0xB4 */
    f32 scale_x;                                /* 0xB8 */
    f32 scale_y;                                /* 0xBC */
    f32 min_dist;                               /* 0xC0 */
    f32 max_dist;                               /* 0xC4 */
    u8 color_r;                                 /* 0xC8 */
    u8 color_g;                                 /* 0xC9 */
    u8 color_b;                                 /* 0xCA */
    u8 color_a;                                 /* 0xCB */
    u8 config_flags;                            /* 0xCC */
    u8 buf_index;                               /* 0xCD */
    u16 draw_flags;                             /* 0xCE */
} JfgBeamState;

STATIC_ASSERT(sizeof(JfgBeamState) == 0xD0, "JfgBeamState must be 208 bytes");
STATIC_ASSERT(offsetof(JfgBeamState, offset) == 0xA0, "JfgBeamState.offset offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamState, width) == 0xAC, "JfgBeamState.width offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamState, color_r) == 0xC8, "JfgBeamState.color_r offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamState, config_flags) == 0xCC, "JfgBeamState.config_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamState, buf_index) == 0xCD, "JfgBeamState.buf_index offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamState, draw_flags) == 0xCE, "JfgBeamState.draw_flags offset mismatch");

/* Beam object instance layout accessed by beamInit, beamControl, and beamDraw. */
typedef struct JfgBeamObject {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 flags_06;           /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x50];   /* 0x18..0x67 */
    JfgBeamState *state;    /* 0x68 */
    OpaquePtr *tex_slot;    /* 0x6C */
    u8 reserved_70[0x18];   /* 0x70..0x87 */
    s32 color_dirty;        /* 0x88 */
} JfgBeamObject;

STATIC_ASSERT(offsetof(JfgBeamObject, scale) == 0x08, "JfgBeamObject.scale offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBeamObject, state) == 0x68, "JfgBeamObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamObject, tex_slot) == 0x6C, "JfgBeamObject.tex_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamObject, color_dirty) == 0x88, "JfgBeamObject.color_dirty offset mismatch");
#endif

/* 8-byte texture table slot in JfgWindowModelData::textures. */
typedef struct JfgWindowTexSlot {
    OpaquePtr tex;      /* 0x00 */
    u32 reserved_04;    /* 0x04 */
} JfgWindowTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWindowTexSlot) == 8, "JfgWindowTexSlot must be 8 bytes");
#endif

/* 16-byte window model batch entry (sentinel entry follows the final batch). */
typedef struct JfgWindowBatch {
    u8 tex_idx;         /* 0x00 */
    u8 reserved_01[5];  /* 0x01..0x05 */
    s16 vtx_start;      /* 0x06 */
    s16 tri_start;      /* 0x08 */
    u16 reserved_0A;    /* 0x0A */
    s32 flags;          /* 0x0C */
} JfgWindowBatch;

STATIC_ASSERT(sizeof(JfgWindowBatch) == 0x10, "JfgWindowBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgWindowBatch, vtx_start) == 0x06, "JfgWindowBatch.vtx_start offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowBatch, tri_start) == 0x08, "JfgWindowBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowBatch, flags) == 0x0C, "JfgWindowBatch.flags offset mismatch");

/* Window beam model geometry header referenced by JfgWindowModelRef::model. */
typedef struct JfgWindowModelData {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    s16 vertex_count;           /* 0x12 */
    s16 reserved_14;            /* 0x14 */
    s16 batch_count;            /* 0x16 */
    JfgWindowTexSlot *textures; /* 0x18 */
    JfgBeamVertex *vertices;    /* 0x1C */
    Wave5ModsSmallJfgBeamTri *tris;           /* 0x20 */
    JfgWindowBatch *batches;    /* 0x24 */
} JfgWindowModelData;

STATIC_ASSERT(offsetof(JfgWindowModelData, vertex_count) == 0x12, "JfgWindowModelData.vertex_count offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowModelData, batch_count) == 0x16, "JfgWindowModelData.batch_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWindowModelData, textures) == 0x18, "JfgWindowModelData.textures offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowModelData, vertices) == 0x1C, "JfgWindowModelData.vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowModelData, tris) == 0x20, "JfgWindowModelData.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowModelData, batches) == 0x24, "JfgWindowModelData.batches offset mismatch");
#endif

/* Model slot entry in JfgWindowFxObject::part_slots[]. */
typedef struct JfgWindowModelRef {
    JfgWindowModelData *model;  /* 0x00 */
    JfgBeamVertex *vert_buf;    /* 0x04 */
} JfgWindowModelRef;

/* Double-buffered window-beam runtime state attached at obj->state (+0x68). */
typedef struct JfgWindowFxState {
    JfgBeamVertex *vert_bufs[2];    /* 0x00..0x07 */
    u8 buf_index;                   /* 0x08 */
    u8 animpath_idx;                /* 0x09 */
    u8 max_beam_len;                /* 0x0A */
} JfgWindowFxState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWindowFxState, buf_index) == 0x08, "JfgWindowFxState.buf_index offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowFxState, max_beam_len) == 0x0A, "JfgWindowFxState.max_beam_len offset mismatch");
#endif

/* Window-beam object instance layout accessed by windowMakeBeams and windowDrawBeams. */
typedef struct JfgWindowFxObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x22];           /* 0x18..0x39 */
    s8 model_slot_idx;              /* 0x3A */
    u8 reserved_3B[0x09];           /* 0x3B..0x43 */
    JfgBeamVertex *active_verts;    /* 0x44 */
    u8 reserved_48[0x20];           /* 0x48..0x67 */
    JfgWindowFxState *state;        /* 0x68 */
    JfgWindowModelRef **part_slots; /* 0x6C */
} JfgWindowFxObject;

STATIC_ASSERT(offsetof(JfgWindowFxObject, pos) == 0x0C, "JfgWindowFxObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowFxObject, model_slot_idx) == 0x3A, "JfgWindowFxObject.model_slot_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWindowFxObject, active_verts) == 0x44, "JfgWindowFxObject.active_verts offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowFxObject, state) == 0x68, "JfgWindowFxObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgWindowFxObject, part_slots) == 0x6C, "JfgWindowFxObject.part_slots offset mismatch");
#endif

/* Fire explosion setup record passed to fireExplosionInit. */
typedef struct JfgFireExplosionSetup {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    s16 min_delay;          /* 0x0A */
    s16 max_delay;          /* 0x0C */
    u8 reserved_0E[0x02];   /* 0x0E..0x0F */
    s8 intensity;           /* 0x10 */
    s8 spread;              /* 0x11 */
    s8 flags_12;            /* 0x12 */
    s8 child_type;          /* 0x13 */
    s32 trigger_param;      /* 0x14 */
} JfgFireExplosionSetup;

STATIC_ASSERT(offsetof(JfgFireExplosionSetup, min_delay) == 0x0A, "JfgFireExplosionSetup.min_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgFireExplosionSetup, intensity) == 0x10, "JfgFireExplosionSetup.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgFireExplosionSetup, trigger_param) == 0x14, "JfgFireExplosionSetup.trigger_param offset mismatch");

/* Fire explosion runtime state attached to JfgBeamObject::state (+0x68). */
typedef struct Wave5ModsSmallJfgFireExplosionState {
    s8 mode;                /* 0x00 */
    s8 intensity;           /* 0x01 */
    s8 substate;            /* 0x02 */
    s8 flags_03;            /* 0x03 */
    s16 min_delay;          /* 0x04 */
    s16 max_delay;          /* 0x06 */
    s32 timer;              /* 0x08 */
    s8 spread;              /* 0x0C */
    s8 child_type;          /* 0x0D */
    u8 reserved_0E[2];      /* 0x0E..0x0F */
    s32 trigger_param;      /* 0x10 */
} Wave5ModsSmallJfgFireExplosionState;

STATIC_ASSERT(sizeof(Wave5ModsSmallJfgFireExplosionState) == 0x14, "JfgFireExplosionState must be 20 bytes");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFireExplosionState, min_delay) == 0x04, "JfgFireExplosionState.min_delay offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFireExplosionState, timer) == 0x08, "JfgFireExplosionState.timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFireExplosionState, spread) == 0x0C, "JfgFireExplosionState.spread offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgFireExplosionState, trigger_param) == 0x10, "JfgFireExplosionState.trigger_param offset mismatch");

/* Fire explosion object header slice. */
typedef struct JfgFireExplosionObject {
    u8 reserved_00[0x68];           /* 0x00..0x67 */
    Wave5ModsSmallJfgFireExplosionState *state;   /* 0x68 */
} JfgFireExplosionObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFireExplosionObject, state) == 0x68, "JfgFireExplosionObject.state offset mismatch");
#endif

/* Zero-cast ABI adapters for display list emission and mod_076_beamdraw globals. */

static inline void jfgBeamEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    cmd++;
    raw = cmd;
    *dl_cursor = raw;
}

static inline s32 *jfgBeamMtxWordPtr(s32 mtx_addr) {
    return (s32 *)(uintptr_t)(u32)mtx_addr;
}

static inline s32 jfgBeamAddrWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgBeamToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_BEAM_KSEG0_BIT;
}

static inline u32 jfgBeamRawAddrU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s16 *jfgBeamScrollAccumPtr(void) {
    return (s16 *)(void *)&gMod076_beamdraw_data_2;
}

static inline const Wave5ModsSmallJfgBeamTri *jfgBeamInnerTris(void) {
    return (const Wave5ModsSmallJfgBeamTri *)(const void *)&gMod076_beamdraw_data_3;
}

static inline Wave5ModsSmallJfgBeamTri *jfgBeamOuterTris(void) {
    return (Wave5ModsSmallJfgBeamTri *)(void *)&gMod076_beamdraw_data_4;
}

static inline const JfgBeamScrollCoords *jfgBeamOuterBaseCoords(void) {
    return (const JfgBeamScrollCoords *)(const void *)&gMod076_beamdraw_data_5;
}

static inline Wave5ModsSmallJfgBeamTri *jfgBeamSecondaryTris(void) {
    return (Wave5ModsSmallJfgBeamTri *)(void *)&gMod076_beamdraw_data_6;
}

static inline const JfgBeamScrollCoords *jfgBeamSecondaryBaseCoords(void) {
    return (const JfgBeamScrollCoords *)(const void *)&gMod076_beamdraw_data_7;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B10_H */
