#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B13_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B13_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed track-collision, texture-animation, shockwave-render, and animpath
 * structures, constants, and zero-cast ABI adapters for:
 *   src/game/objects/track_polygon_queries.c
 *   src/game/objects/props_8.c
 *   src/game/objects/props_8_ext.c
 * (batch wave4b_objects_b13).
 */

/* Track collision hit flags (JfgB13TrackHit::hit_flags) and query flags. */
#define JFG_TRACK_HIT_FLOOR            0x02U
#define JFG_TRACK_HIT_WALL             0x04U
#define JFG_TRACK_HIT_CEILING          0x08U
#define JFG_TRACK_QUERY_SLIDE_MASK     0x81U
#define JFG_TRACK_QUERY_SNAP_SURFACE   0x01U

/* Track triangle edge-plane flip bit and KSEG0 polylist tag bit. */
#define JFG_TRACK_EDGE_FLIP_BIT        0x8000U
#define JFG_TRACK_TRI_EDGE_COUNT       3
#define JFG_B13_KSEG0_BIT              0x80000000U

/* Track texture animation constants (animInit / animControl). */
#define JFG_TEXANIM_INVALID_BLOCK      (-1)
#define JFG_TEXANIM_INVALID_TEX        0xFFU
#define JFG_TEXANIM_SKIP_TRI_BIT       0x80U
#define JFG_TEXANIM_INIT_RATE          0x20000
#define JFG_TEXANIM_FRAC_MASK          0x0F
#define JFG_TEXANIM_FRAC_SHIFT         4
#define JFG_TEXANIM_WRAP_SHIFT         7

/* Shockwave display-list GBI opcodes and geometry constants (objDrawShockWave). */
#define JFG_SW_GFX_VTX_CMD_BASE        0x040000D0U
#define JFG_SW_GFX_VTX_FLAG_BASE       0xA0U
#define JFG_SW_GFX_VTX_ALIGN_MASK      0x06U
#define JFG_SW_GFX_TRI_BATCH1_CMD      0x05F10100U
#define JFG_SW_GFX_TRI_BATCH2_CMD      0x05310040U
#define JFG_SW_GFX_TRI_BATCH2_OFFSET   0x100U
#define JFG_SW_GFX_SETPRIMCOLOR        0xFA000000U
#define JFG_SW_GFX_SETENVCOLOR         0xFB000000U
#define JFG_SW_TEX_MODE                0x20E
#define JFG_SW_TEX_FLAG_ENV_ALPHA      0x40
#define JFG_SW_NUM_SEGMENTS            10
#define JFG_SW_RING_VERTS              40

/* Animpath setup constants (animseqInitPath). */
#define JFG_ANIMPATH_ID_MASK           0xFF
#define JFG_ANIMPATH_SETUP_SIZE        0x0A
#define JFG_ANIMPATH_OBJ_FLAG_ACTIVE   0x0400
#define JFG_ANIMPATH_OBJ_ANIMPLAYER    0x33
#define JFG_ANIMPATH_CHAR_FLAG_ALT     0x5F
#define JFG_ANIMPATH_LEVEL_TYPE_1      1
#define JFG_ANIMPATH_LEVEL_TYPE_2      2
#define JFG_ANIMPATH_TYPE_CHAR_A       0xC5
#define JFG_ANIMPATH_TYPE_CHAR_B       0xC6
#define JFG_ANIMPATH_TYPE_MULTI_A      0x8A
#define JFG_ANIMPATH_TYPE_MULTI_B      0x106
#define JFG_ANIMPATH_TYPE_MULTI_C      0x10A
#define JFG_ANIMPATH_TYPE_RACER_A      0x29B
#define JFG_ANIMPATH_TYPE_RACER_B      0x29C
#define JFG_ANIMPATH_TYPE_RACER_C      0x29D
#define JFG_ANIMPATH_STATE_READY       0x64
#define JFG_ANIMPATH_HIT_FLAG_CLEAR    0xFFFEU

/* 8-byte collision triangle in JfgB13TrackBlock / PLlist. */
typedef struct JfgB13TrackTri {
    u16 plane_idx;                              /* 0x00 */
    u16 edge_planes[JFG_TRACK_TRI_EDGE_COUNT];  /* 0x02..0x07 */
} JfgB13TrackTri;

STATIC_ASSERT(sizeof(JfgB13TrackTri) == 8, "JfgB13TrackTri must be 8 bytes");
STATIC_ASSERT(offsetof(JfgB13TrackTri, edge_planes) == 2, "JfgB13TrackTri.edge_planes offset mismatch");

/* 16-byte track render triangle with flags and S10.5 UVs. */
typedef struct JfgB13TrackRenderTri {
    u8 flags;           /* 0x00 */
    u8 reserved_01[3];  /* 0x01..0x03 */
    s16 u0;             /* 0x04 */
    s16 v0;             /* 0x06 */
    s16 u1;             /* 0x08 */
    s16 v1;             /* 0x0A */
    s16 u2;             /* 0x0C */
    s16 v2;             /* 0x0E */
} JfgB13TrackRenderTri;

STATIC_ASSERT(sizeof(JfgB13TrackRenderTri) == 0x10, "JfgB13TrackRenderTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB13TrackRenderTri, u0) == 0x04, "JfgB13TrackRenderTri.u0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackRenderTri, v2) == 0x0E, "JfgB13TrackRenderTri.v2 offset mismatch");

/* 16-byte track polygon batch/group descriptor (sentinel follows last group). */
typedef struct JfgB13TrackGroup {
    u8 tex_idx;         /* 0x00 */
    u8 reserved_01[7];  /* 0x01..0x07 */
    s16 tri_start;      /* 0x08 */
    u16 reserved_0A;    /* 0x0A */
    s32 flags;          /* 0x0C */
} JfgB13TrackGroup;

STATIC_ASSERT(sizeof(JfgB13TrackGroup) == 0x10, "JfgB13TrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB13TrackGroup, tri_start) == 0x08, "JfgB13TrackGroup.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackGroup, flags) == 0x0C, "JfgB13TrackGroup.flags offset mismatch");

/* Texture descriptor header read by animControl and objDrawShockWave. */
typedef struct JfgB13TexHeader {
    u8 width_units;     /* 0x00 */
    u8 height_units;    /* 0x01 */
    u8 reserved_02[4];  /* 0x02..0x05 */
    s16 flags_06;       /* 0x06 */
} JfgB13TexHeader;

STATIC_ASSERT(offsetof(JfgB13TexHeader, flags_06) == 0x06, "JfgB13TexHeader.flags_06 offset mismatch");

/* 8-byte texture table entry in JfgB13TrackHeader::textures. */
typedef struct JfgB13TrackTexSlot {
    JfgB13TexHeader *tex;   /* 0x00 */
    u8 reserved_04[3];      /* 0x04..0x06 */
    u8 surface_type;        /* 0x07 */
} JfgB13TrackTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB13TrackTexSlot) == 8, "JfgB13TrackTexSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgB13TrackTexSlot, surface_type) == 0x07, "JfgB13TrackTexSlot.surface_type offset mismatch");
#endif

/* 72-byte (0x48) track block record stored in JfgB13TrackHeader::blocks. */
typedef struct JfgB13TrackBlock {
    OpaquePtr vertices;                 /* 0x00 */
    JfgB13TrackRenderTri *render_tris;  /* 0x04 */
    u32 reserved_08;                    /* 0x08 */
    JfgB13TrackGroup *groups;           /* 0x0C */
    u8 reserved_10[0x0C];               /* 0x10..0x1B */
    Vec4f *planes;                      /* 0x1C */
    u8 reserved_20[0x08];               /* 0x20..0x27 */
    s16 group_count;                    /* 0x28 */
    u8 reserved_2A[0x1E];               /* 0x2A..0x47 */
} JfgB13TrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB13TrackBlock) == 0x48, "JfgB13TrackBlock must be 72 bytes");
STATIC_ASSERT(offsetof(JfgB13TrackBlock, render_tris) == 0x04, "JfgB13TrackBlock.render_tris offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackBlock, groups) == 0x0C, "JfgB13TrackBlock.groups offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackBlock, planes) == 0x1C, "JfgB13TrackBlock.planes offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackBlock, group_count) == 0x28, "JfgB13TrackBlock.group_count offset mismatch");
#endif

/* Loaded level track geometry header pointed to by `track` / trackGetTrack(). */
typedef struct JfgB13TrackHeader {
    JfgB13TrackTexSlot *textures;   /* 0x00 */
    JfgB13TrackBlock *blocks;       /* 0x04 */
} JfgB13TrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13TrackHeader, blocks) == 0x04, "JfgB13TrackHeader.blocks offset mismatch");
#endif

/* 48-byte buffered track polygon edge entry in trackEdges. */
typedef struct JfgB13TrackEdge {
    Vec3f p0;                   /* 0x00 */
    Vec3f p1;                   /* 0x0C */
    Vec3f dir;                  /* 0x18 */
    f32 length;                 /* 0x24 */
    JfgB13TrackBlock *block;    /* 0x28 */
    s16 group_idx;              /* 0x2C */
    s16 edge_flag;              /* 0x2E */
} JfgB13TrackEdge;

STATIC_ASSERT(offsetof(JfgB13TrackEdge, p1) == 0x0C, "JfgB13TrackEdge.p1 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackEdge, dir) == 0x18, "JfgB13TrackEdge.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackEdge, length) == 0x24, "JfgB13TrackEdge.length offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13TrackEdge, block) == 0x28, "JfgB13TrackEdge.block offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackEdge, group_idx) == 0x2C, "JfgB13TrackEdge.group_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackEdge, edge_flag) == 0x2E, "JfgB13TrackEdge.edge_flag offset mismatch");
STATIC_ASSERT(sizeof(JfgB13TrackEdge) == 0x30, "JfgB13TrackEdge must be 48 bytes");
#endif

/* 40-byte track collision result struct populated by objects_helper_44/45. */
typedef struct JfgB13TrackHit {
    OpaquePtr hit_obj;      /* 0x00 */
    Vec3f normal;           /* 0x04..0x0F */
    Vec3f hit_normal;       /* 0x10..0x1B */
    f32 dist_sq;            /* 0x1C */
    s32 surface_flags;      /* 0x20 */
    u8 surface_type;        /* 0x24 */
    u8 hit_flags;           /* 0x25 */
    s8 edge_flag;           /* 0x26 */
    u8 reserved_27;         /* 0x27 */
} JfgB13TrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13TrackHit, normal) == 0x04, "JfgB13TrackHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackHit, hit_normal) == 0x10, "JfgB13TrackHit.hit_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackHit, dist_sq) == 0x1C, "JfgB13TrackHit.dist_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackHit, surface_flags) == 0x20, "JfgB13TrackHit.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackHit, surface_type) == 0x24, "JfgB13TrackHit.surface_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackHit, hit_flags) == 0x25, "JfgB13TrackHit.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TrackHit, edge_flag) == 0x26, "JfgB13TrackHit.edge_flag offset mismatch");
STATIC_ASSERT(sizeof(JfgB13TrackHit) == 0x28, "JfgB13TrackHit must be 40 bytes");
#endif

/* Collision slide threshold bundle shared between poly and edge collision responses. */
typedef struct JfgB13SlideThresholds {
    f32 snap_push_offset;
    f32 snap_floor_ny;
    f32 snap_ceil_ny;
    f32 free_floor_ny;
    f32 free_floor_y_offset;
    f32 free_ceil_ny;
    f32 free_ceil_push_offset;
    f32 free_wall_push_offset;
} JfgB13SlideThresholds;

/* Setup record passed to animInit (from level object definition). */
typedef struct JfgB13TexAnimSetup {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    s8 batch_idx;           /* 0x0A */
    s8 u_speed;             /* 0x0B */
    s8 v_speed;             /* 0x0C */
} JfgB13TexAnimSetup;

STATIC_ASSERT(offsetof(JfgB13TexAnimSetup, batch_idx) == 0x0A, "JfgB13TexAnimSetup.batch_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TexAnimSetup, u_speed) == 0x0B, "JfgB13TexAnimSetup.u_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgB13TexAnimSetup, v_speed) == 0x0C, "JfgB13TexAnimSetup.v_speed offset mismatch");

/* Runtime state block attached to obj->state_ptr for JFG_OBJ_TYPE_ANIM (0x22). */
typedef struct JfgB13TexAnimState {
    s16 block_idx;      /* 0x00 */
    s16 batch_idx;      /* 0x02 */
    s16 u_speed;        /* 0x04 */
    s16 v_speed;        /* 0x06 */
    s16 u_accum;        /* 0x08 */
    s16 v_accum;        /* 0x0A */
} JfgB13TexAnimState;

STATIC_ASSERT(sizeof(JfgB13TexAnimState) == 0x0C, "JfgB13TexAnimState must be 12 bytes");

/* 10-byte shockwave ring vertex and 20-byte paired segment. */
typedef struct JfgB13RingVertex {
    s16 x;  /* 0x00 */
    s16 y;  /* 0x02 */
    s16 z;  /* 0x04 */
    u8 r;   /* 0x06 */
    u8 g;   /* 0x07 */
    u8 b;   /* 0x08 */
    u8 a;   /* 0x09 */
} JfgB13RingVertex;

STATIC_ASSERT(sizeof(JfgB13RingVertex) == 10, "JfgB13RingVertex must be 10 bytes");

typedef struct JfgB13ShockwaveSegPair {
    JfgB13RingVertex outer;     /* 0x00 */
    JfgB13RingVertex inner;     /* 0x0A */
} JfgB13ShockwaveSegPair;

STATIC_ASSERT(sizeof(JfgB13ShockwaveSegPair) == 0x14, "JfgB13ShockwaveSegPair must be 20 bytes");

/* 16-byte colour cycle block embedded inside JfgB13ShockwaveState. */
typedef struct JfgB13ColourCycle {
    s32 step_index;     /* 0x00 */
    s32 timer;          /* 0x04 */
    u8 r;               /* 0x08 */
    u8 g;               /* 0x09 */
    u8 b;               /* 0x0A */
    u8 a;               /* 0x0B */
    OpaquePtr table;    /* 0x0C */
} JfgB13ColourCycle;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB13ColourCycle) == 0x10, "JfgB13ColourCycle must be 16 bytes");
#endif

/* Shockwave object runtime state (obj->state_ptr). */
typedef struct JfgB13ShockwaveState {
    union {
        JfgB13RingVertex verts[JFG_SW_RING_VERTS];
        JfgB13ShockwaveSegPair rings[2][JFG_SW_NUM_SEGMENTS];
    } mesh;                             /* 0x000..0x18F */
    JfgB13TexHeader *texture;           /* 0x190 */
    u8 reserved_194[0x18];              /* 0x194..0x1AB */
    JfgB13ColourCycle cycle_inner;      /* 0x1AC..0x1BB */
    JfgB13ColourCycle cycle_outer;      /* 0x1BC..0x1CB */
    s32 tex_anim_frame;                 /* 0x1CC */
    s32 tex_anim_timer;                 /* 0x1D0 */
    u16 alpha_fixed;                    /* 0x1D4 */
    u16 fade_rate;                      /* 0x1D6 */
    s16 delay_ticks;                    /* 0x1D8 */
    u8 buf_index;                       /* 0x1DA */
} JfgB13ShockwaveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13ShockwaveState, texture) == 0x190, "JfgB13ShockwaveState.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ShockwaveState, cycle_inner) == 0x1AC, "JfgB13ShockwaveState.cycle_inner offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ShockwaveState, cycle_outer) == 0x1BC, "JfgB13ShockwaveState.cycle_outer offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ShockwaveState, tex_anim_timer) == 0x1D0, "JfgB13ShockwaveState.tex_anim_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ShockwaveState, alpha_fixed) == 0x1D4, "JfgB13ShockwaveState.alpha_fixed offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ShockwaveState, buf_index) == 0x1DA, "JfgB13ShockwaveState.buf_index offset mismatch");
#endif

/* Camera header slice read by objDrawShockWave. */
typedef struct JfgB13Camera {
    s16 rot_x;  /* 0x00 */
} JfgB13Camera;

/* Hit/collision state slice cleared on animpath object spawn. */
typedef struct JfgB13ObjHitState {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 flags_0A;           /* 0x0A */
} JfgB13ObjHitState;

STATIC_ASSERT(offsetof(JfgB13ObjHitState, flags_0A) == 0x0A, "JfgB13ObjHitState.flags_0A offset mismatch");

/* Object definition slice read by animseqInitPath. */
typedef struct JfgB13ObjDef {
    u8 reserved_00[0x1F];   /* 0x00..0x1E */
    s8 part_count;          /* 0x1F */
} JfgB13ObjDef;

STATIC_ASSERT(offsetof(JfgB13ObjDef, part_count) == 0x1F, "JfgB13ObjDef.part_count offset mismatch");

/* Object instance layout shared across track_polygon_queries, props_8, and props_8_ext. */
typedef struct JfgB13Object {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 model_idx;               /* 0x3A */
    s8 anim_idx;                /* 0x3B */
    s32 anim_timer;             /* 0x3C */
    JfgB13ObjDef *def;          /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgB13ObjHitState *hit_state; /* 0x4C */
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
    OpaquePtr subpart_5C;       /* 0x5C */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
} JfgB13Object;

STATIC_ASSERT(offsetof(JfgB13Object, flags_06) == 0x06, "JfgB13Object.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, pos) == 0x0C, "JfgB13Object.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, model_idx) == 0x3A, "JfgB13Object.model_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, anim_timer) == 0x3C, "JfgB13Object.anim_timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13Object, def) == 0x40, "JfgB13Object.def offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, obj_type) == 0x48, "JfgB13Object.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, hit_state) == 0x4C, "JfgB13Object.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, subpart_5C) == 0x5C, "JfgB13Object.subpart_5C offset mismatch");
STATIC_ASSERT(offsetof(JfgB13Object, state_ptr) == 0x68, "JfgB13Object.state_ptr offset mismatch");
#endif

/* Linked animation path node and path header referenced by animpath[id]. */
typedef struct JfgB13AnimPathNode {
    u8 reserved_00[0x0C];   /* 0x00..0x0B */
    Vec3f pos;              /* 0x0C..0x17 */
} JfgB13AnimPathNode;

STATIC_ASSERT(offsetof(JfgB13AnimPathNode, pos) == 0x0C, "JfgB13AnimPathNode.pos offset mismatch");

typedef struct JfgB13AnimPathEntry {
    u8 reserved_00[0x02];       /* 0x00..0x01 */
    s16 obj_type;               /* 0x02 */
    u8 reserved_04[0x04];       /* 0x04..0x07 */
    JfgB13Object *obj;          /* 0x08 */
    u8 reserved_0C[0x14];       /* 0x0C..0x1F */
    JfgB13AnimPathNode *head;   /* 0x20 */
    s8 state_24;                /* 0x24 */
    s8 state_25;                /* 0x25 */
    s8 state_26;                /* 0x26 */
    s8 state_27;                /* 0x27 */
    s8 state_28;                /* 0x28 */
    s8 state_29;                /* 0x29 */
    s16 state_2A;               /* 0x2A */
    f32 speed_2C;               /* 0x2C */
    f32 progress_30;            /* 0x30 */
} JfgB13AnimPathEntry;

STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, obj_type) == 0x02, "JfgB13AnimPathEntry.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, obj) == 0x08, "JfgB13AnimPathEntry.obj offset mismatch");
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, head) == 0x20, "JfgB13AnimPathEntry.head offset mismatch");
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, state_24) == 0x24, "JfgB13AnimPathEntry.state_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, state_28) == 0x28, "JfgB13AnimPathEntry.state_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, state_2A) == 0x2A, "JfgB13AnimPathEntry.state_2A offset mismatch");
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, speed_2C) == 0x2C, "JfgB13AnimPathEntry.speed_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgB13AnimPathEntry, progress_30) == 0x30, "JfgB13AnimPathEntry.progress_30 offset mismatch");
#endif

/* 10-byte object spawn descriptor passed to objSetupObject by animseqInitPath. */
typedef struct JfgB13AnimPathSetupDesc {
    s16 type_id;        /* 0x00 */
    s8 entry_size;      /* 0x02 */
    u8 reserved_03;     /* 0x03 */
    s16 pos_x;          /* 0x04 */
    s16 pos_y;          /* 0x06 */
    s16 pos_z;          /* 0x08 */
} JfgB13AnimPathSetupDesc;

STATIC_ASSERT(sizeof(JfgB13AnimPathSetupDesc) == JFG_ANIMPATH_SETUP_SIZE, "JfgB13AnimPathSetupDesc must be 10 bytes");
STATIC_ASSERT(offsetof(JfgB13AnimPathSetupDesc, pos_x) == 0x04, "JfgB13AnimPathSetupDesc.pos_x offset mismatch");

/* Level header slice read by animseqInitPath. */
typedef struct JfgB13LevelHeader {
    u8 reserved_00[0x6C];   /* 0x00..0x6B */
    s8 level_type;          /* 0x6C */
} JfgB13LevelHeader;

STATIC_ASSERT(offsetof(JfgB13LevelHeader, level_type) == 0x6C, "JfgB13LevelHeader.level_type offset mismatch");

/* Zero-cast ABI adapters bridging game_api.h signatures and global declarations. */

static inline f32 jfgB13ReadF32FromU32(u32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline JfgB13TrackHeader *jfgB13GetGlobalTrack(void) {
    OpaquePtr raw = *track;
    return raw;
}

static inline JfgB13TrackHeader *jfgB13GetTrack(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline const s32 *jfgB13GetPolylistWords(void) {
    OpaquePtr raw = PLlist;
    return raw;
}

static inline const JfgB13TrackTri *jfgB13PolylistWordAsTri(s32 word) {
    return (const JfgB13TrackTri *)(intptr_t)word;
}

static inline const JfgB13TrackBlock *jfgB13DecodeTrackBlock(s32 word) {
    u32 addr = ((u32)word) | JFG_B13_KSEG0_BIT;
    return (const JfgB13TrackBlock *)(uintptr_t)addr;
}

static inline const s16 *jfgB13GetPolylistGroups(void) {
    return (const s16 *)(uintptr_t)PLgrps;
}

static inline JfgB13TrackEdge *jfgB13GetTrackEdges(void) {
    OpaquePtr raw = trackEdges;
    return raw;
}

static inline u32 jfgB13Kseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_B13_KSEG0_BIT;
}

static inline u32 jfgB13GetShockwavePolysSeg0(u32 byte_offset) {
    const u8 *base = (const u8 *)(const void *)&swpolygons;
    return jfgB13Kseg0ToSeg0(base + byte_offset);
}

static inline JfgGfxCommand *jfgB13BeginGfxList(BytePtr dlist) {
    OpaquePtr raw = dlist;
    return raw;
}

static inline BytePtr jfgB13EndGfxList(JfgGfxCommand *dl) {
    OpaquePtr raw = dl;
    return raw;
}

static inline s32 jfgB13ObjToS32(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline JfgB13AnimPathEntry *jfgB13GetAnimPathEntry(s32 path_id) {
    uintptr_t addr = animpath[path_id & JFG_ANIMPATH_ID_MASK];
    return (JfgB13AnimPathEntry *)addr;
}

static inline const JfgB13LevelHeader *jfgB13GetLevelHeader(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline const s16 *jfgB13GetCharTable510(void) {
    return (const s16 *)(const void *)&gEngineDataVar_510;
}

static inline const s16 *jfgB13GetCharTable511(void) {
    return (const s16 *)(const void *)&gEngineDataVar_511;
}

static inline const s16 *jfgB13GetCharTable512(void) {
    return (const s16 *)(const void *)&gEngineDataVar_512;
}

static inline JfgB13Object *jfgB13SetupObject(JfgB13AnimPathSetupDesc *desc, s32 flag) {
    OpaquePtr raw = objSetupObject((s16 *)(void *)desc, flag);
    return raw;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B13_H */
