#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B17_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B17_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed spline-camera structures, constants, and zero-cast ABI adapters for
 * src/game/modules/camera/mod_camera_1.c (batch wave5_mods_small_b17).
 */

#define JFG_OBJ_TYPE_SPLINECAM_NODE     0x12
#define JFG_SPLINECAM_GROUP_COUNT       8
#define JFG_SPLINECAM_SLOTS_PER_GROUP   0x1F
#define JFG_SPLINECAM_LINK_COUNT        3
#define JFG_SPLINECAM_NODE_TABLE_CAP    256
#define JFG_SPLINECAM_NODE_TABLE_BYTES  0x0400
#define JFG_SPLINECAM_MM_TAG            0x7F7F7FFF
#define JFG_SPLINECAM_SPLINE_NONE       0xFFU
#define JFG_SPLINECAM_NODE_NONE         0xFFU
#define JFG_SPLINECAM_SAMPLE_STEPS      16

/* 3-byte ROM spline link descriptor inside JfgSplineCamNodeRomDef. */
typedef struct JfgSplineCamRomLink {
    u8 spline_id;               /* 0x00 */
    u8 prev_id;                 /* 0x01 */
    u8 next_id;                 /* 0x02 */
} JfgSplineCamRomLink;

STATIC_ASSERT(sizeof(JfgSplineCamRomLink) == 3, "JfgSplineCamRomLink must be 3 bytes");

/* ROM setup descriptor referenced by obj->romdef (+0x3C). */
typedef struct JfgSplineCamNodeRomDef {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    s16 player_pos[3];          /* 0x04..0x09 */
    u8 group_id;                /* 0x0A */
    u8 node_id;                 /* 0x0B */
    u8 radius_div4;             /* 0x0C */
    u8 stop_at_prev_mask;       /* 0x0D */
    u8 stop_at_next_mask;       /* 0x0E */
    JfgSplineCamRomLink links[JFG_SPLINECAM_LINK_COUNT]; /* 0x0F..0x17 */
    s16 cam_pos[3];             /* 0x18..0x1D */
    u16 look_angles[3];         /* 0x1E..0x23 */
    u8 cam_weight;              /* 0x24 */
} JfgSplineCamNodeRomDef;

STATIC_ASSERT(offsetof(JfgSplineCamNodeRomDef, links) == 0x0F, "JfgSplineCamNodeRomDef.links offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamNodeRomDef, cam_weight) == 0x24, "JfgSplineCamNodeRomDef.cam_weight offset mismatch");

struct JfgSplineCamNode;

/* 12-byte spline link slot inside JfgSplineCamNode; prev/next hold node_idx until resolved. */
typedef struct JfgSplineCamLink {
    u8 spline_id;               /* 0x00 */
    u8 stop_at_prev;            /* 0x01 */
    u8 stop_at_next;            /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    union {
        struct JfgSplineCamNode *node;
        s32 node_idx;
    } prev;                     /* 0x04 */
    union {
        struct JfgSplineCamNode *node;
        s32 node_idx;
    } next;                     /* 0x08 */
} JfgSplineCamLink;

STATIC_ASSERT(offsetof(JfgSplineCamLink, stop_at_prev) == 0x01, "JfgSplineCamLink.stop_at_prev offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamLink, stop_at_next) == 0x02, "JfgSplineCamLink.stop_at_next offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSplineCamLink) == 0x0C, "JfgSplineCamLink must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSplineCamLink, prev) == 0x04, "JfgSplineCamLink.prev offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamLink, next) == 0x08, "JfgSplineCamLink.next offset mismatch");
#endif

/* Spline-camera node instance stored at obj->state_ptr (+0x68). */
typedef struct JfgSplineCamNode {
    u8 group_id;                /* 0x00 */
    u8 node_id;                 /* 0x01 */
    s16 radius;                 /* 0x02 */
    f32 cam_weight;             /* 0x04 */
    Vec3f player_pos;           /* 0x08..0x13 */
    Vec3f cam_pos;              /* 0x14..0x1F */
    Vec3f look_angles;          /* 0x20..0x2B */
    JfgSplineCamLink links[JFG_SPLINECAM_LINK_COUNT]; /* 0x2C..0x4F */
} JfgSplineCamNode;

STATIC_ASSERT(offsetof(JfgSplineCamNode, radius) == 0x02, "JfgSplineCamNode.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamNode, cam_weight) == 0x04, "JfgSplineCamNode.cam_weight offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamNode, player_pos) == 0x08, "JfgSplineCamNode.player_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamNode, cam_pos) == 0x14, "JfgSplineCamNode.cam_pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSplineCamNode, links) == 0x2C, "JfgSplineCamNode.links offset mismatch");
STATIC_ASSERT(sizeof(JfgSplineCamNode) == 0x50, "JfgSplineCamNode must be 80 bytes");
#endif

/* Object header slice covering spline-camera node objects (obj_type == 0x12). */
typedef struct JfgSplineCamObject {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    JfgSplineCamNodeRomDef *romdef; /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    JfgSplineCamNode *state_ptr; /* 0x68 */
} JfgSplineCamObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSplineCamObject, romdef) == 0x3C, "JfgSplineCamObject.romdef offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamObject, obj_type) == 0x48, "JfgSplineCamObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamObject, state_ptr) == 0x68, "JfgSplineCamObject.state_ptr offset mismatch");
#endif

/* 24-byte spline sample endpoint used during bisection search in step_8. */
typedef struct JfgSplineCamEndpoint {
    JfgSplineCamNode *node;     /* 0x00 */
    f32 t;                      /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 dist_sq;                /* 0x14 */
} JfgSplineCamEndpoint;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSplineCamEndpoint) == 0x18, "JfgSplineCamEndpoint must be 24 bytes");
STATIC_ASSERT(offsetof(JfgSplineCamEndpoint, t) == 0x04, "JfgSplineCamEndpoint.t offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamEndpoint, pos) == 0x08, "JfgSplineCamEndpoint.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamEndpoint, dist_sq) == 0x14, "JfgSplineCamEndpoint.dist_sq offset mismatch");
#endif

/* 56-byte bisection bracket passed to splinecammakespline_step_8. */
typedef struct JfgSplineCamBracket {
    JfgSplineCamEndpoint lo;    /* 0x00..0x17 */
    JfgSplineCamEndpoint hi;    /* 0x18..0x2F */
    f32 step_size;              /* 0x30 */
    s32 spline_id;              /* 0x34 */
} JfgSplineCamBracket;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSplineCamBracket) == 0x38, "JfgSplineCamBracket must be 56 bytes");
STATIC_ASSERT(offsetof(JfgSplineCamBracket, hi) == 0x18, "JfgSplineCamBracket.hi offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamBracket, step_size) == 0x30, "JfgSplineCamBracket.step_size offset mismatch");
STATIC_ASSERT(offsetof(JfgSplineCamBracket, spline_id) == 0x34, "JfgSplineCamBracket.spline_id offset mismatch");
#endif

/*
 * Global spline head table (8 groups * 31 slots * 4 bytes = 0x3E0 bytes),
 * starting at gMod009_frontcleanupmap_bss_8 and ending at gMod009_frontcleanupmap_bss_9.
 */
static inline s32 *jfgSplineCamHeadTable(void) {
    return &gMod009_frontcleanupmap_bss_8;
}

static inline s32 jfgSplineCamNodeToHeadWord(JfgSplineCamNode *node) {
    return (s32)(intptr_t)node;
}

static inline JfgSplineCamNode **jfgSplineCamAllocNodeTable(void) {
    return (JfgSplineCamNode **)mmAlloc(JFG_SPLINECAM_NODE_TABLE_BYTES, JFG_SPLINECAM_MM_TAG);
}

static inline JfgSplineCamObject *jfgSplineCamObjFromBytes(BytePtr raw) {
    return (JfgSplineCamObject *)(void *)raw;
}

static inline s32 jfgSplineCamObjListToWord(BytePtr *obj_list) {
    return (s32)(intptr_t)obj_list;
}

static inline JfgSplineCamNode *jfgSplineCamNodeFromBytes(BytePtr raw) {
    return (JfgSplineCamNode *)(void *)raw;
}

static inline BytePtr jfgSplineCamNodeToBytes(JfgSplineCamNode *node) {
    return (BytePtr)(void *)node;
}

static inline JfgSplineCamNode *jfgSplineCamNodeFromOpaque(OpaquePtr raw) {
    return (JfgSplineCamNode *)raw;
}

static inline OpaquePtr jfgSplineCamNodeToOpaque(JfgSplineCamNode *node) {
    return (OpaquePtr)node;
}

static inline JfgSplineCamNode *jfgSplineCamNodeFromHandle(BytePtr *raw) {
    return (JfgSplineCamNode *)(void *)raw;
}

static inline BytePtr *jfgSplineCamNodeToHandle(JfgSplineCamNode *node) {
    return (BytePtr *)(void *)node;
}

static inline s32 jfgSplineCamHandleToWord(BytePtr *raw) {
    return (s32)(intptr_t)raw;
}

static inline BytePtr *jfgSplineCamWordToHandle(s32 val) {
    return (BytePtr *)(intptr_t)val;
}

static inline JfgSplineCamNode **jfgSplineCamNodeCursorFromHandle(BytePtr *raw) {
    return (JfgSplineCamNode **)(void *)raw;
}

static inline BytePtr *jfgSplineCamNodeCursorToHandle(JfgSplineCamNode **cursor) {
    return (BytePtr *)(void *)cursor;
}

static inline JfgSplineCamBracket *jfgSplineCamBracketFromHandle(BytePtr *raw) {
    return (JfgSplineCamBracket *)(void *)raw;
}

static inline f32 jfgSplineCamBitsFromF32Ptr(f32 *raw) {
    u32 bits = (u32)(uintptr_t)raw;
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B17_H */
