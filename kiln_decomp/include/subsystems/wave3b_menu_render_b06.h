#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B06_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B06_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed collision, model-plane, and height-query structs and adapters for:
 *   - src/game/menu/planet_map_6_ops.c (hitGetHeights)
 *   - src/game/menu/planet_map_ext.c   (hitPolyPlaneTest)
 */

#define JFG_HIT_MAX_CANDIDATES          16
#define JFG_HIT_MAX_HEIGHT_HITS         20
#define JFG_HIT_MAX_CONTACTS            10

#define JFG_HIT_HEIGHT_MASK_BITS        0x880
#define JFG_HIT_BOX_ACTIVE_FLAG         0x0001U
#define JFG_HIT_EDGE_FLIP_BIT           0x8000U

#define JFG_HIT_FLAG_FLOOR              0x10U
#define JFG_HIT_FLAG_WALL               0x20U
#define JFG_HIT_FLAG_CEIL               0x40U

#define JFG_HIT_TEST_SPHERE_FLAG        0x0001U
#define JFG_HIT_TEST_PUSH_MASK          0x0081U

#define JFG_HIT_OBJ_TYPE_DYNAMIC_37     0x37
#define JFG_HIT_OBJ_TYPE_A4             0xA4
#define JFG_HIT_OBJ_TYPE_A5             0xA5
#define JFG_HIT_OBJ_TYPE_AA             0xAA
#define JFG_HIT_OBJ_TYPE_AC             0xAC

#define JFG_HIT_ACCUM_A4_STEP           0x2D00
#define JFG_HIT_ACCUM_A5_STEP           0x0F00

#define JFG_HIT_POLY_OBJ_MARKER_BIT     0x80000000U

/* 10-byte collision vertex record in model_inst->vertices. */
typedef struct JfgHitVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgHitVertex;

STATIC_ASSERT(sizeof(JfgHitVertex) == 0x0A, "JfgHitVertex must be 10 bytes");

/* 14-byte triangle-to-plane index descriptor in collision data. */
typedef struct JfgHitTriPlaneInfo {
    u16 plane_idx;              /* 0x00 */
    u16 edge_planes[3];         /* 0x02..0x07 (bit 15 negates edge plane test) */
    u8 reserved_08[6];          /* 0x08..0x0D */
} JfgHitTriPlaneInfo;

STATIC_ASSERT(sizeof(JfgHitTriPlaneInfo) == 0x0E, "JfgHitTriPlaneInfo must be 14 bytes");
STATIC_ASSERT(offsetof(JfgHitTriPlaneInfo, edge_planes) == 0x02, "JfgHitTriPlaneInfo.edge_planes offset mismatch");

/* 16-byte triangle vertex index record in model_def->triangles. */
typedef struct JfgHitModelTri {
    u8 flags;                   /* 0x00 */
    u8 vtx_idx[3];              /* 0x01..0x03 */
    u8 reserved_04[0x0C];       /* 0x04..0x0F */
} JfgHitModelTri;

STATIC_ASSERT(sizeof(JfgHitModelTri) == 0x10, "JfgHitModelTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHitModelTri, vtx_idx) == 0x01, "JfgHitModelTri.vtx_idx offset mismatch");

/* 16-byte model batch descriptor in model_def->batches. */
typedef struct JfgHitModelBatch {
    u8 tex_idx;                 /* 0x00 */
    s8 group_id;                /* 0x01 */
    u8 reserved_02[4];          /* 0x02..0x05 */
    s16 vtx_start;              /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u8 reserved_0A[2];          /* 0x0A..0x0B */
    s32 flags;                  /* 0x0C */
} JfgHitModelBatch;

STATIC_ASSERT(sizeof(JfgHitModelBatch) == 0x10, "JfgHitModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHitModelBatch, vtx_start) == 0x06, "JfgHitModelBatch.vtx_start offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelBatch, tri_start) == 0x08, "JfgHitModelBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelBatch, flags) == 0x0C, "JfgHitModelBatch.flags offset mismatch");

/* Collision plane and triangle-plane table block. */
typedef struct JfgHitCollisionData {
    JfgHitTriPlaneInfo *tri_planes; /* 0x00 */
    u32 *tri_flags;                 /* 0x04 */
    u8 *tri_surf_flags;             /* 0x08 */
    Vec4f *planes;                  /* 0x0C */
} JfgHitCollisionData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitCollisionData, planes) == 0x0C, "JfgHitCollisionData.planes offset mismatch");
#endif

/* Model definition header slice used by collision queries. */
typedef struct Wave3bMenuRenderJfgHitModelDef {
    u8 reserved_00[0x16];           /* 0x00..0x15 */
    s16 num_batches;                /* 0x16 */
    u8 reserved_18[8];              /* 0x18..0x1F */
    JfgHitModelTri *triangles;      /* 0x20 */
    JfgHitModelBatch *batches;      /* 0x24 */
    u8 reserved_28[0x38];           /* 0x28..0x5F */
    JfgHitCollisionData *col_data;  /* 0x60 */
} Wave3bMenuRenderJfgHitModelDef;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDef, num_batches) == 0x16, "JfgHitModelDef.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDef, triangles) == 0x20, "JfgHitModelDef.triangles offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDef, batches) == 0x24, "JfgHitModelDef.batches offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelDef, col_data) == 0x60, "JfgHitModelDef.col_data offset mismatch");
#endif

/* Per-instance runtime model slot referenced by obj->models[slot]. */
typedef struct Wave3bMenuRenderJfgHitModelInst {
    Wave3bMenuRenderJfgHitModelDef *model_def;          /* 0x00 */
    JfgHitVertex *vertices;             /* 0x04 */
    u32 reserved_08;                    /* 0x08 */
    JfgHitCollisionData *col_override;  /* 0x0C */
} Wave3bMenuRenderJfgHitModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInst, vertices) == 0x04, "JfgHitModelInst.vertices offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgHitModelInst, col_override) == 0x0C, "JfgHitModelInst.col_override offset mismatch");
#endif

/* 28-byte floor contact record recorded in state->contacts[0..9]. */
typedef struct JfgHitContact {
    Vec3f local_pos;            /* 0x00..0x0B */
    Vec3f obj_vel;              /* 0x0C..0x17 */
    s8 flags_byte;              /* 0x18 */
    u8 pad_19[3];               /* 0x19..0x1B */
} JfgHitContact;

STATIC_ASSERT(sizeof(JfgHitContact) == 0x1C, "JfgHitContact must be 28 bytes");
STATIC_ASSERT(offsetof(JfgHitContact, obj_vel) == 0x0C, "JfgHitContact.obj_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHitContact, flags_byte) == 0x18, "JfgHitContact.flags_byte offset mismatch");

/* Object hitbox metadata block pointed to by obj->hitbox (+0x4C). */
typedef struct JfgHitObjbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 surface_param_06;       /* 0x06 */
    u16 reserved_08;            /* 0x08..0x09 */
    u16 flags_0A;               /* 0x0A */
} JfgHitObjbox;

STATIC_ASSERT(offsetof(JfgHitObjbox, surface_param_06) == 0x06, "JfgHitObjbox.surface_param_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjbox, flags_0A) == 0x0A, "JfgHitObjbox.flags_0A offset mismatch");

/* Object collision transform and contact state pointed to by obj->state (+0x5C). */
typedef struct JfgHitObjState {
    Mtx44 inv_matrices[2];      /* 0x00..0x7F */
    Mtx44 fwd_matrices[2];      /* 0x80..0xFF */
    BBox3f bounds;              /* 0x100..0x117 */
    u8 reserved_118[0x12];      /* 0x118..0x129 */
    s8 touched_flag_12A;        /* 0x12A */
    u8 active_mtx_idx;          /* 0x12B */
    s16 has_prev_mtx;           /* 0x12C */
    u8 reserved_12E[2];         /* 0x12E..0x12F */
    s16 accum_130;              /* 0x130 */
    u8 contact_count;           /* 0x132 */
    u8 model_slot_idx;          /* 0x133 */
    JfgHitContact *contacts;    /* 0x134 */
} JfgHitObjState;

STATIC_ASSERT(offsetof(JfgHitObjState, fwd_matrices) == 0x80, "JfgHitObjState.fwd_matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, bounds) == 0x100, "JfgHitObjState.bounds offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, touched_flag_12A) == 0x12A, "JfgHitObjState.touched_flag_12A offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, active_mtx_idx) == 0x12B, "JfgHitObjState.active_mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, has_prev_mtx) == 0x12C, "JfgHitObjState.has_prev_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, accum_130) == 0x130, "JfgHitObjState.accum_130 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, contact_count) == 0x132, "JfgHitObjState.contact_count offset mismatch");
STATIC_ASSERT(offsetof(JfgHitObjState, model_slot_idx) == 0x133, "JfgHitObjState.model_slot_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitObjState, contacts) == 0x134, "JfgHitObjState.contacts offset mismatch");
#endif

/* Collidable object instance slice. */
typedef struct JfgHitColObj {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel_or_delta;         /* 0x1C..0x27 */
    u8 reserved_28[0x20];       /* 0x28..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgHitObjbox *hitbox;       /* 0x4C */
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
    JfgHitObjState *state;      /* 0x5C */
    u8 reserved_60[0x0C];       /* 0x60..0x6B */
    Wave3bMenuRenderJfgHitModelInst **models;   /* 0x6C */
} JfgHitColObj;

STATIC_ASSERT(offsetof(JfgHitColObj, scale) == 0x08, "JfgHitColObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgHitColObj, vel_or_delta) == 0x1C, "JfgHitColObj.vel_or_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgHitColObj, obj_type) == 0x48, "JfgHitColObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitColObj, hitbox) == 0x4C, "JfgHitColObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgHitColObj, state) == 0x5C, "JfgHitColObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgHitColObj, models) == 0x6C, "JfgHitColObj.models offset mismatch");
#endif

/* 40-byte plane intersection output structure passed to hitPolyPlaneTest. */
typedef struct JfgHitResult {
    JfgHitColObj *hit_obj;      /* 0x00 */
    Vec3f hit_normal;           /* 0x04..0x0F */
    Vec3f plane_normal;         /* 0x10..0x1B */
    f32 dist_sq;                /* 0x1C */
    s32 surface_flags;          /* 0x20 */
    s8 surface_type_24;         /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    s8 pad_26;                 /* 0x26 */
    s8 hit_count;               /* 0x27 */
} JfgHitResult;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHitResult) == 0x28, "JfgHitResult must be 40 bytes");
STATIC_ASSERT(offsetof(JfgHitResult, hit_normal) == 0x04, "JfgHitResult.hit_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgHitResult, plane_normal) == 0x10, "JfgHitResult.plane_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgHitResult, dist_sq) == 0x1C, "JfgHitResult.dist_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgHitResult, surface_flags) == 0x20, "JfgHitResult.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgHitResult, hit_flags) == 0x25, "JfgHitResult.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgHitResult, hit_count) == 0x27, "JfgHitResult.hit_count offset mismatch");
#endif

/* 20-byte vertical ground height entry in gEngineStateVar_592[20]. */
typedef struct JfgHeightHit {
    f32 y;                      /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    JfgHitColObj *obj;          /* 0x10 */
} JfgHeightHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHeightHit) == 0x14, "JfgHeightHit must be 20 bytes");
STATIC_ASSERT(offsetof(JfgHeightHit, obj) == 0x10, "JfgHeightHit.obj offset mismatch");
#endif

static inline JfgHitColObj **hitGetColObjectList(void) {
    OpaquePtr raw = gEngineStateVar_582;
    return raw;
}

static inline JfgHeightHit *hitGetHeightBuffer(void) {
    OpaquePtr raw = &gEngineStateVar_592;
    return raw;
}

static inline JfgHeightHit **hitGetHeightPtrTable(void) {
    OpaquePtr raw = &gEngineStateVar_594;
    return raw;
}

static inline BytePtr hitGetHeightPtrTableRaw(void) {
    OpaquePtr raw = &gEngineStateVar_594;
    return raw;
}

static inline OpaquePtr *hitGetPolyList(void) {
    OpaquePtr raw = gEngineStateVar_586;
    return raw;
}

static inline const s16 *hitGetBatchIndexTable(void) {
    OpaquePtr raw = gEngineStateVar_587;
    return raw;
}

static inline s32 hitIsPolyListObjMarker(OpaquePtr entry) {
    return (s32)(intptr_t)entry > 0;
}

static inline JfgHitColObj *hitDecodePolyListObj(OpaquePtr entry) {
    uintptr_t addr = (uintptr_t)entry | (uintptr_t)JFG_HIT_POLY_OBJ_MARKER_BIT;
    return (JfgHitColObj *)addr;
}

static inline f32 hitBitsToFloat(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline void hitTrapDynamicObjPrevPos(JfgHitColObj *obj, Vec3f *local_prev) {
    /* ABI adapter: binary passes (obj, &local_prev->x, &local_prev->y, &local_prev->z);
     * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    OpaquePtr x_raw = &local_prev->x;
    s32 *x_word = x_raw;
    (void)TrapDanglingJump(obj, x_word, local_prev->y);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B06_H */
