#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B12_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B12_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed prop visibility, track BSP traversal, frustum culling, and track
 * display-list structures and zero-cast ABI adapters for
 * props_7_helpers.c and props_7_ops.c (batch wave4b_objects_b12).
 */

#define JFG_FRUSTUM_PLANE_COUNT         3
#define JFG_BOX_CORNER_COUNT            8
#define JFG_ALPHA_OPAQUE                0xFF
#define JFG_TRACK_TEX_NONE              0xFFU

#define JFG_TRACK_PASS_ALPHA            0x10000000
#define JFG_TRACK_PASS_EXTRA            4
#define JFG_TRACK_PASS_WATER            0x20000000

#define JFG_TRACK_FLAG_MASK_DEFAULT     0x10000400
#define JFG_TRACK_FLAG_MASK_EXTRA       0x30000400
#define JFG_TRACK_FLAG_HAS_LOCAL_MODE   0x180
#define JFG_TRACK_FLAG_WATER_EFFECT     0x4000
#define JFG_TRACK_FLAG_FORCE_TEX_BIT    0x2
#define JFG_TRACK_FLAG_ENV_MASK         0x30
#define JFG_TRACK_FLAG_ENV_MATCH        0x20
#define JFG_TEX_FLAG_PRIM_ALPHA         0x40
#define JFG_TEX_MODE_ALPHA_BLEND        2

#define JFG_GFX_CMD_SETPRIMCOLOR        0xFB000000U
#define JFG_GFX_CMD_VTX                 0x04000000U
#define JFG_GFX_CMD_TRI                 0x05000000U
#define JFG_GFX_DEFAULT_PRIM_COLOR      0xFFFFFF00U

#define JFG_TRACK_NEAR_DIST_THRESHOLD   1000.0f
#define JFG_TRACK_BOX_EXPAND            4
#define JFG_TRACK_INIT_MIN_Y_DIFF       0x7FFF

#define JFG_PLAYER_MODE_CUT_ALPHA       0xAU
#define JFG_PROP_TYPE_PLAYER            1
#define JFG_PROP_TYPE_ATTACHED          2
#define JFG_PROP_TYPE_FADE_55           24
#define JFG_PROP_TYPE_KEEP_36           36
#define JFG_PROP_TYPE_ALPHA_08          38
#define JFG_PROP_TYPE_OVERRIDE_43       43
#define JFG_PROP_TYPE_KEEP_46           46
#define JFG_PROP_TYPE_KEEP_47           47
#define JFG_PROP_TYPE_KEEP_48           48
#define JFG_PROP_TYPE_KEEP_49           49
#define JFG_PROP_TYPE_KEEP_51           51
#define JFG_PROP_TYPE_OVERRIDE_61       61
#define JFG_PROP_TYPE_KEEP_64           64
#define JFG_PROP_TYPE_OVERLAY_66        66
#define JFG_PROP_TYPE_OVERRIDE_80       80
#define JFG_PROP_TYPE_OVERRIDE_81       81
#define JFG_PROP_TYPE_KEEP_82           82
#define JFG_PROP_TYPE_ALPHA_07_84       84
#define JFG_PROP_TYPE_OVERRIDE_85       85
#define JFG_PROP_TYPE_OVERRIDE_86       86
#define JFG_PROP_TYPE_OVERRIDE_94       94
#define JFG_PROP_TYPE_OVERRIDE_102      102
#define JFG_PROP_TYPE_OVERRIDE_103      103
#define JFG_PROP_TYPE_CLAMP_110         110
#define JFG_PROP_TYPE_KEEP_113          113
#define JFG_PROP_TYPE_OVERRIDE_122      122
#define JFG_PROP_TYPE_OVERRIDE_123      123
#define JFG_PROP_TYPE_OVERRIDE_126      126
#define JFG_PROP_TYPE_OVERRIDE_134      134
#define JFG_PROP_TYPE_KEEP_139          139
#define JFG_PROP_TYPE_KEEP_161          161
#define JFG_PROP_TYPE_OVERRIDE_166      166
#define JFG_PROP_TYPE_OVERRIDE_167      167
#define JFG_PROP_TYPE_ALPHA_07_168      168
#define JFG_PROP_TYPE_KEEP_171          171

/* Prop object definition header referenced at obj->def (+0x40). */
typedef struct JfgPropObjDef {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 max_draw_dist;          /* 0x16 */
} JfgPropObjDef;

STATIC_ASSERT(offsetof(JfgPropObjDef, max_draw_dist) == 0x16, "JfgPropObjDef.max_draw_dist offset mismatch");

/* Player-specific state slice referenced at obj->state (+0x68) in objects_helper_42. */
typedef struct JfgPropPlayerState {
    s8 cam_no;                  /* 0x00 */
    u8 reserved_01[0x19B];      /* 0x01..0x19B */
    s8 fade_alpha;              /* 0x19C */
    u8 reserved_19D[0x3CB];     /* 0x19D..0x567 */
    u8 mode;                    /* 0x568 */
    u8 reserved_569[0x57];      /* 0x569..0x5BF */
    s32 cut_camera_active;      /* 0x5C0 */
} JfgPropPlayerState;

STATIC_ASSERT(offsetof(JfgPropPlayerState, cam_no) == 0x00, "JfgPropPlayerState.cam_no offset mismatch");
STATIC_ASSERT(offsetof(JfgPropPlayerState, fade_alpha) == 0x19C, "JfgPropPlayerState.fade_alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgPropPlayerState, mode) == 0x568, "JfgPropPlayerState.mode offset mismatch");
STATIC_ASSERT(offsetof(JfgPropPlayerState, cut_camera_active) == 0x5C0, "JfgPropPlayerState.cut_camera_active offset mismatch");

/* Prop-specific state slice referenced at obj->state (+0x68) in objects_helper_43. */
typedef struct JfgPropObjectState {
    u8 reserved_00[0x07];       /* 0x00..0x06 */
    u8 alpha_07;                /* 0x07 */
    u8 alpha_08;                /* 0x08 */
    u8 reserved_09[0x1B];       /* 0x09..0x23 */
    BytePtr *target_obj;        /* 0x24 */
    u8 reserved_28[0x2D];       /* 0x28..0x54 */
    u8 fade_55;                 /* 0x55 */
    u8 reserved_56[0x3A];       /* 0x56..0x8F */
    s16 base_alpha;             /* 0x90 */
} JfgPropObjectState;

STATIC_ASSERT(offsetof(JfgPropObjectState, alpha_07) == 0x07, "JfgPropObjectState.alpha_07 offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObjectState, alpha_08) == 0x08, "JfgPropObjectState.alpha_08 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPropObjectState, target_obj) == 0x24, "JfgPropObjectState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObjectState, fade_55) == 0x55, "JfgPropObjectState.fade_55 offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObjectState, base_alpha) == 0x90, "JfgPropObjectState.base_alpha offset mismatch");
#endif

/* Prop object instance layout accessed by objects_helper_42 and objects_helper_43. */
typedef struct JfgPropObject {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x1C];       /* 0x18..0x33 */
    f32 radius;                 /* 0x34 */
    u8 reserved_38;             /* 0x38 */
    u8 alpha;                   /* 0x39 */
    u8 reserved_3A[0x06];       /* 0x3A..0x3F */
    JfgPropObjDef *def;         /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    OpaquePtr state;            /* 0x68 */
    u8 reserved_6C[0x20];       /* 0x6C..0x8B */
    s32 alpha_override;         /* 0x8C */
} JfgPropObject;

STATIC_ASSERT(offsetof(JfgPropObject, pos) == 0x0C, "JfgPropObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObject, radius) == 0x34, "JfgPropObject.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObject, alpha) == 0x39, "JfgPropObject.alpha offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPropObject, def) == 0x40, "JfgPropObject.def offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObject, obj_type) == 0x48, "JfgPropObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObject, state) == 0x68, "JfgPropObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgPropObject, alpha_override) == 0x8C, "JfgPropObject.alpha_override offset mismatch");
#endif

/* 12-byte 16-bit axis-aligned bounding box for a track block. */
typedef struct JfgPropTrackBounds16 {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgPropTrackBounds16;

STATIC_ASSERT(sizeof(JfgPropTrackBounds16) == 0x0C, "JfgPropTrackBounds16 must be 12 bytes");

/* 10-byte track vertex record. */
typedef struct JfgPropTrackVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgPropTrackVertex;

STATIC_ASSERT(sizeof(JfgPropTrackVertex) == 0x0A, "JfgPropTrackVertex must be 10 bytes");

/* 16-byte track triangle batch record. */
typedef struct JfgPropTrackTri {
    u8 raw_00[0x10];
} JfgPropTrackTri;

STATIC_ASSERT(sizeof(JfgPropTrackTri) == 0x10, "JfgPropTrackTri must be 16 bytes");

/* 16-byte track polygon group descriptor (sentinel entry follows last group). */
typedef struct JfgPropTrackGroup {
    u8 tex_idx;                 /* 0x00 */
    u8 reserved_01[0x05];       /* 0x01..0x05 */
    s16 vtx_start;              /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u16 prim_alpha;             /* 0x0A */
    s32 flags;                  /* 0x0C */
} JfgPropTrackGroup;

STATIC_ASSERT(sizeof(JfgPropTrackGroup) == 0x10, "JfgPropTrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgPropTrackGroup, vtx_start) == 0x06, "JfgPropTrackGroup.vtx_start offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackGroup, tri_start) == 0x08, "JfgPropTrackGroup.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackGroup, prim_alpha) == 0x0A, "JfgPropTrackGroup.prim_alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackGroup, flags) == 0x0C, "JfgPropTrackGroup.flags offset mismatch");

/* Track texture header flags slice. */
typedef struct JfgPropTrackTexHeader {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
} JfgPropTrackTexHeader;

STATIC_ASSERT(offsetof(JfgPropTrackTexHeader, flags_06) == 0x06, "JfgPropTrackTexHeader.flags_06 offset mismatch");

/* 8-byte texture table entry in JfgPropTrackData.textures. */
typedef struct JfgPropTrackTexEntry {
    JfgPropTrackTexHeader *tex; /* 0x00 */
    s32 reserved_04;            /* 0x04 */
} JfgPropTrackTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPropTrackTexEntry) == 0x08, "JfgPropTrackTexEntry must be 8 bytes");
#endif

/* 8-byte BSP tree node in JfgPropTrackData.bsp_nodes. */
typedef struct JfgPropTrackBspNode {
    s16 left_child;             /* 0x00 */
    s16 right_child;            /* 0x02 */
    u8 axis;                    /* 0x04 */
    u8 split_block;             /* 0x05 */
    s16 split_coord;            /* 0x06 */
} JfgPropTrackBspNode;

STATIC_ASSERT(sizeof(JfgPropTrackBspNode) == 0x08, "JfgPropTrackBspNode must be 8 bytes");
STATIC_ASSERT(offsetof(JfgPropTrackBspNode, axis) == 0x04, "JfgPropTrackBspNode.axis offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackBspNode, split_block) == 0x05, "JfgPropTrackBspNode.split_block offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackBspNode, split_coord) == 0x06, "JfgPropTrackBspNode.split_coord offset mismatch");

/* 72-byte (0x48) track block descriptor in JfgPropTrackData.blocks. */
typedef struct JfgPropTrackBlock {
    JfgPropTrackVertex *vertices;   /* 0x00 */
    JfgPropTrackTri *tris;          /* 0x04 */
    u8 reserved_08[0x04];           /* 0x08..0x0B */
    JfgPropTrackGroup *groups;      /* 0x0C */
    u8 reserved_10[0x18];           /* 0x10..0x27 */
    s16 group_count;                /* 0x28 */
    u8 reserved_2A[0x1C];           /* 0x2A..0x45 */
    u8 alpha_group_start;           /* 0x46 */
    u8 extra_group_start;           /* 0x47 */
} JfgPropTrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPropTrackBlock) == 0x48, "JfgPropTrackBlock must be 72 bytes");
STATIC_ASSERT(offsetof(JfgPropTrackBlock, tris) == 0x04, "JfgPropTrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackBlock, groups) == 0x0C, "JfgPropTrackBlock.groups offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackBlock, group_count) == 0x28, "JfgPropTrackBlock.group_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackBlock, alpha_group_start) == 0x46, "JfgPropTrackBlock.alpha_group_start offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackBlock, extra_group_start) == 0x47, "JfgPropTrackBlock.extra_group_start offset mismatch");
#endif

/* Loaded level track geometry header pointed to by global `track`. */
typedef struct JfgPropTrackData {
    JfgPropTrackTexEntry *textures;     /* 0x00 */
    JfgPropTrackBlock *blocks;          /* 0x04 */
    JfgPropTrackBounds16 *block_bounds; /* 0x08 */
    u8 reserved_0C[0x04];               /* 0x0C..0x0F */
    u8 *pvs_data;                       /* 0x10 */
    JfgPropTrackBspNode *bsp_nodes;     /* 0x14 */
    u8 reserved_18[0x02];               /* 0x18..0x19 */
    s16 block_count;                    /* 0x1A */
} JfgPropTrackData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPropTrackData, blocks) == 0x04, "JfgPropTrackData.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackData, block_bounds) == 0x08, "JfgPropTrackData.block_bounds offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackData, pvs_data) == 0x10, "JfgPropTrackData.pvs_data offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackData, bsp_nodes) == 0x14, "JfgPropTrackData.bsp_nodes offset mismatch");
STATIC_ASSERT(offsetof(JfgPropTrackData, block_count) == 0x1A, "JfgPropTrackData.block_count offset mismatch");
#endif

/* Active camera state header pointed to by gEngineStateVar_113. */
typedef struct JfgPropCamState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgPropCamState;

STATIC_ASSERT(offsetof(JfgPropCamState, pos) == 0x0C, "JfgPropCamState.pos offset mismatch");

/* 36-byte frustum plane triangle template stored in gEngineDataVar_66[3]. */
typedef struct JfgFrustumTri {
    Vec3f v0;
    Vec3f v1;
    Vec3f v2;
} JfgFrustumTri;

STATIC_ASSERT(sizeof(JfgFrustumTri) == 0x24, "JfgFrustumTri must be 36 bytes");

/* 16-byte world-space frustum plane equation stored in gEngineStateVar_120[3]. */
typedef struct JfgFrustumPlane {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} JfgFrustumPlane;

STATIC_ASSERT(sizeof(JfgFrustumPlane) == 0x10, "JfgFrustumPlane must be 16 bytes");

/* 8-byte RSP display-list command written to gEngineStateVar_109. */
typedef struct JfgPropGfxCmd {
    u32 word0;
    u32 word1;
} JfgPropGfxCmd;

STATIC_ASSERT(sizeof(JfgPropGfxCmd) == 8, "JfgPropGfxCmd must be 8 bytes");

/* Zero-cast ABI adapters bridging game_api.h signatures and N64 word slots. */

static inline JfgPropObject *jfgPropObjectFromRaw(BytePtr *raw) {
    return (JfgPropObject *)(void *)raw;
}

static inline JfgPropTrackData *jfgPropGetTrack(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline const JfgPropCamState *jfgPropGetCamState(void) {
    return (const JfgPropCamState *)gEngineStateVar_113;
}

static inline const JfgFrustumTri *jfgPropGetFrustumTris(void) {
    return (const JfgFrustumTri *)(const void *)&gEngineDataVar_66;
}

static inline JfgFrustumPlane *jfgPropGetFrustumPlanes(void) {
    return (JfgFrustumPlane *)(void *)&gEngineStateVar_120;
}

static inline BytePtr *jfgPropDlCursorPtr(void) {
    return (BytePtr *)(void *)&gEngineStateVar_109;
}

static inline void jfgPropEmitGfxCmd(u32 word0, u32 word1) {
    JfgPropGfxCmd *cmd = (JfgPropGfxCmd *)(uintptr_t)gEngineStateVar_109;
    gEngineStateVar_109 += (u32)sizeof(JfgPropGfxCmd);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgPropToRspAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr + 0x80000000U;
}

static inline s32 jfgPropTrackBoundsToWord(const JfgPropTrackBounds16 *bounds) {
    return (s32)(intptr_t)bounds;
}

static inline u8 jfgPropQueryOverlayAlpha(JfgPropObject *obj, s32 cam_no) {
    /* TODO: runlink overlay call passes (obj, cam_no); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    return (u8)TrapDanglingJump(obj, (s32 *)(intptr_t)cam_no, 0.0f);
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B12_H */
