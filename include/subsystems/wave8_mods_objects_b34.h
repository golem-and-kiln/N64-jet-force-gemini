#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B34_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B34_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for particle library
 * setup and model collision-hull (phit) initialization in
 * mod_objects_8_extra.c, mod_objects_8_helpers.c, and mod_objects_8_ops.c
 * (batch wave8_mods_objects_b34).
 */

/* Particle setup defaults, strides, and ROM table flags. */
#define JFG_PART_DEFAULT_TRIS               0x10
#define JFG_PART_DEFAULT_RECTS              0x10
#define JFG_PART_DEFAULT_POINTS             0xD0
#define JFG_PART_DEFAULT_LINES              0xA0
#define JFG_PART_DEFAULT_STREAMS            0x40
#define JFG_PART_DEFAULT_EXTRAS             0x0F
#define JFG_PART_DEFAULT_TRIGGERS           0x20

#define JFG_PART_LIB_ROM_FILE               0x3C
#define JFG_PART_LIB_END_MARKER             (-1)
#define JFG_PART_TYPE_MASK                  0xC000
#define JFG_PART_TYPE_MODEL                 0x0000
#define JFG_PART_TYPE_SPRITE                0x8000
#define JFG_PART_TYPE_TEXTURE               0xC000
#define JFG_PART_ID_MASK                    0x3FFF

#define JFG_PART_LIST_HDR_SIZE              0x38
#define JFG_PART_ENTRY_STRIDE               0x78
#define JFG_PART_ENTRY_INACTIVE_TYPE        0x80
#define JFG_PART_LINE_SEG_COUNT             9
#define JFG_PART_LINE_STRIDE                0x148
#define JFG_PART_STREAM_SLOT_COUNT          15
#define JFG_PART_STREAM_STRIDE              0xC0
#define JFG_PART_POLY_STRIDE_CAP            0x10
#define JFG_PART_MM_TAG                     ((s32)0x80808080U)

/* Model phit initialization constants and flags. */
#define JFG_PHIT_SCRATCH_BYTES              0x8000
#define JFG_PHIT_HEADER_SIZE                0x14
#define JFG_PHIT_MM_TAG                     ((s32)0xFF0000FFU)
#define JFG_PHIT_INIT_INSTANCED_FLAG        0x04
#define JFG_PHIT_BATCH_SKIP_MASK            0x0880
#define JFG_PHIT_TRI_FLAG_SKIP              0x80
#define JFG_PHIT_EDGE_CONCAVE_SHIFT         2
#define JFG_PHIT_EDGE_FLAG_SHARED_SHIFT     3
#define JFG_PHIT_EDGE_SHARED_MASK           0x8000U
#define JFG_PHIT_TRI_FLAGS_CLEAR_MASK       0xF8U
#define JFG_PHIT_EXTRUDE_DIST               10.0f
#define JFG_PHIT_BBOX_INIT_EXTENT           0x7D00
#define JFG_PHIT_GRID_CELLS_PER_AXIS        8

/* 10-byte particle vertex record stored in double-buffered partvertices. */
typedef struct JfgPartB34Vtx {
    s16 x;
    s16 y;
    s16 z;
    u8 rgba[4];
} JfgPartB34Vtx;
STATIC_ASSERT(sizeof(JfgPartB34Vtx) == 0x0A, "JfgPartB34Vtx must be 10 bytes");

/* 40-byte child trigger state slot in trigdatbuffers[]. */
typedef struct JfgPartB34TrigSlot {
    u8 reserved_00[0x24];
    u8 active;                  /* 0x24 */
    u8 reserved_25[0x03];
} JfgPartB34TrigSlot;
STATIC_ASSERT(offsetof(JfgPartB34TrigSlot, active) == 0x24, "JfgPartB34TrigSlot.active offset mismatch");
STATIC_ASSERT(sizeof(JfgPartB34TrigSlot) == 0x28, "JfgPartB34TrigSlot must be 40 bytes");

/* 120-byte particle slot inside JfgPartB34ListHeader::entries. */
typedef struct JfgPartB34SlotEntry {
    u8 reserved_00[0x2C];
    s16 list_type;              /* 0x2C */
    u8 reserved_2E[0x1E];
    OpaquePtr graphic;          /* 0x4C */
    u8 reserved_50[0x28];
} JfgPartB34SlotEntry;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartB34SlotEntry, list_type) == 0x2C, "JfgPartB34SlotEntry.list_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34SlotEntry, graphic) == 0x4C, "JfgPartB34SlotEntry.graphic offset mismatch");
STATIC_ASSERT(sizeof(JfgPartB34SlotEntry) == 0x78, "JfgPartB34SlotEntry must be 120 bytes");
#endif

/* 56-byte particle pool header allocated by partsetuplib_step_2. */
typedef struct JfgPartB34ListHeader {
    u8 reserved_00[0x04];
    s32 verts_per_part;         /* 0x04 */
    s32 poly_flag;              /* 0x08 */
    s32 *vlut;                  /* 0x0C */
    u8 reserved_10[0x04];
    JfgPartB34SlotEntry *entries; /* 0x14 */
    s32 capacity;               /* 0x18 */
    s32 active_count;           /* 0x1C */
    u32 *free_mask;             /* 0x20 */
    s32 last_mask_idx;          /* 0x24 */
    s32 alloc_hint;             /* 0x28 */
    s32 *polys_base;            /* 0x2C */
    BytePtr polys_buf0;         /* 0x30 */
    BytePtr polys_buf1;         /* 0x34 */
} JfgPartB34ListHeader;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartB34ListHeader, vlut) == 0x0C, "JfgPartB34ListHeader.vlut offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34ListHeader, entries) == 0x14, "JfgPartB34ListHeader.entries offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34ListHeader, free_mask) == 0x20, "JfgPartB34ListHeader.free_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34ListHeader, polys_base) == 0x2C, "JfgPartB34ListHeader.polys_base offset mismatch");
STATIC_ASSERT(sizeof(JfgPartB34ListHeader) == 0x38, "JfgPartB34ListHeader must be 56 bytes");
#endif

/* 28-byte line-trail cross-section segment. */
typedef struct JfgPartB34LineSeg {
    u8 reserved_00[0x1C];
} JfgPartB34LineSeg;
STATIC_ASSERT(sizeof(JfgPartB34LineSeg) == 0x1C, "JfgPartB34LineSeg must be 28 bytes");

/* 328-byte line-trail emitter entry allocated by partsetuplib_step_3. */
typedef struct JfgPartB34LineState {
    s32 count;                                          /* 0x00 */
    JfgPartB34LineSeg *segments[JFG_PART_LINE_SEG_COUNT]; /* 0x04..0x27 */
    JfgPartB34LineSeg seg_pool[JFG_PART_LINE_SEG_COUNT];  /* 0x28..0x123 */
    u8 active;                                          /* 0x124 */
    u8 reserved_125[0x23];                              /* 0x125..0x147 */
} JfgPartB34LineState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartB34LineState, segments) == 0x04, "JfgPartB34LineState.segments offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34LineState, seg_pool) == 0x28, "JfgPartB34LineState.seg_pool offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34LineState, active) == 0x124, "JfgPartB34LineState.active offset mismatch");
STATIC_ASSERT(sizeof(JfgPartB34LineState) == 0x148, "JfgPartB34LineState must be 328 bytes");
#endif

/* 192-byte point-stream emitter entry allocated by partsetuplib_step_4. */
typedef struct JfgPartB34StreamState {
    OpaquePtr particles[JFG_PART_STREAM_SLOT_COUNT];    /* 0x00..0x3B */
    s32 count;                                          /* 0x3C */
    u8 reserved_40[0x64];                               /* 0x40..0xA3 */
    u8 active;                                          /* 0xA4 */
    u8 reserved_A5[0x1B];                               /* 0xA5..0xBF */
} JfgPartB34StreamState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartB34StreamState, count) == 0x3C, "JfgPartB34StreamState.count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartB34StreamState, active) == 0xA4, "JfgPartB34StreamState.active offset mismatch");
STATIC_ASSERT(sizeof(JfgPartB34StreamState) == 0xC0, "JfgPartB34StreamState must be 192 bytes");
#endif

/* Model vertex record (10 bytes). */
typedef struct JfgPhitModelVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 reserved_06[0x04];       /* 0x06..0x09 */
} JfgPhitModelVtx;
STATIC_ASSERT(sizeof(JfgPhitModelVtx) == 0x0A, "JfgPhitModelVtx must be 10 bytes");

/* Model triangle record (16 bytes). */
typedef struct JfgPhitModelTri {
    u8 flags;                   /* 0x00 */
    u8 vtx_indices[3];          /* 0x01..0x03 */
    u8 reserved_04[0x0C];       /* 0x04..0x0F */
} JfgPhitModelTri;
STATIC_ASSERT(offsetof(JfgPhitModelTri, vtx_indices) == 0x01, "JfgPhitModelTri.vtx_indices offset mismatch");
STATIC_ASSERT(sizeof(JfgPhitModelTri) == 0x10, "JfgPhitModelTri must be 16 bytes");

/* Model batch record (16 bytes; batches[i + 1].tri_start marks batch end). */
typedef struct JfgPhitModelBatch {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 base_vtx_idx;           /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u16 reserved_0A;            /* 0x0A..0x0B */
    s32 flags;                  /* 0x0C */
} JfgPhitModelBatch;
STATIC_ASSERT(offsetof(JfgPhitModelBatch, base_vtx_idx) == 0x06, "JfgPhitModelBatch.base_vtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelBatch, tri_start) == 0x08, "JfgPhitModelBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelBatch, flags) == 0x0C, "JfgPhitModelBatch.flags offset mismatch");
STATIC_ASSERT(sizeof(JfgPhitModelBatch) == 0x10, "JfgPhitModelBatch must be 16 bytes");

/* Model geometry definition used by modPhitInit and helpers. */
typedef struct JfgPhitModelData {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    s16 num_tris;               /* 0x14 */
    s16 num_batches;            /* 0x16 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    JfgPhitModelVtx *base_verts;/* 0x1C */
    JfgPhitModelTri *tris;      /* 0x20 */
    JfgPhitModelBatch *batches; /* 0x24 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_28[0x26];       /* 0x28..0x4D */
#else
    u8 reserved_28[0x16];
#endif
    s8 has_bones;               /* 0x4E */
    u8 reserved_4F[0x11];       /* 0x4F..0x5F */
    BytePtr phit_data;          /* 0x60 */
} JfgPhitModelData;
STATIC_ASSERT(offsetof(JfgPhitModelData, num_tris) == 0x14, "JfgPhitModelData.num_tris offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelData, num_batches) == 0x16, "JfgPhitModelData.num_batches offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelData, has_bones) == 0x4E, "JfgPhitModelData.has_bones offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhitModelData, tris) == 0x20, "JfgPhitModelData.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelData, batches) == 0x24, "JfgPhitModelData.batches offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelData, phit_data) == 0x60, "JfgPhitModelData.phit_data offset mismatch");
#endif

/* Model part instance slice passed to modphitinit_step_1/2/6. */
typedef struct JfgPhitModelPart {
    JfgPhitModelData *model;    /* 0x00 */
    JfgPhitModelVtx *verts;     /* 0x04 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    BytePtr phit_inst;          /* 0x0C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_10[0x7C];       /* 0x10..0x8B */
#else
    u8 reserved_10[0x6C];
#endif
    s16 bbox_min_x;             /* 0x8C */
    s16 bbox_min_y;             /* 0x8E */
    s16 bbox_min_z;             /* 0x90 */
    s16 bbox_max_x;             /* 0x92 */
    s16 bbox_max_y;             /* 0x94 */
    s16 bbox_max_z;             /* 0x96 */
} JfgPhitModelPart;
STATIC_ASSERT(offsetof(JfgPhitModelPart, bbox_min_x) == 0x8C, "JfgPhitModelPart.bbox_min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelPart, bbox_max_z) == 0x96, "JfgPhitModelPart.bbox_max_z offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhitModelPart, verts) == 0x04, "JfgPhitModelPart.verts offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitModelPart, phit_inst) == 0x0C, "JfgPhitModelPart.phit_inst offset mismatch");
#endif

/* Object definition header read by modPhitInit. */
typedef struct JfgPhitObjDef {
    u8 reserved_00[0x1F];       /* 0x00..0x1E */
    s8 num_parts;               /* 0x1F */
    u8 reserved_20[0x51];       /* 0x20..0x70 */
    s8 active_part_idx;         /* 0x71 */
} JfgPhitObjDef;
STATIC_ASSERT(offsetof(JfgPhitObjDef, num_parts) == 0x1F, "JfgPhitObjDef.num_parts offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitObjDef, active_part_idx) == 0x71, "JfgPhitObjDef.active_part_idx offset mismatch");

/* Object instance slice passed as arg0 to modPhitInit. */
typedef struct JfgPhitActorObj {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    JfgPhitObjDef *obj_def;     /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x28];       /* 0x44..0x6B */
#else
    u8 reserved_44[0x24];
#endif
    JfgPhitModelPart **parts;   /* 0x6C */
} JfgPhitActorObj;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhitActorObj, obj_def) == 0x40, "JfgPhitActorObj.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitActorObj, parts) == 0x6C, "JfgPhitActorObj.parts offset mismatch");
#endif

/* 14-byte collision triangle connectivity & plane indices record. */
typedef struct JfgPhitTri {
    u16 face_plane_idx;         /* 0x00 */
    u16 edge_plane_idx[3];      /* 0x02..0x07 */
    u16 adj_tri_idx[3];         /* 0x08..0x0D */
} JfgPhitTri;
STATIC_ASSERT(offsetof(JfgPhitTri, edge_plane_idx) == 0x02, "JfgPhitTri.edge_plane_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitTri, adj_tri_idx) == 0x08, "JfgPhitTri.adj_tri_idx offset mismatch");
STATIC_ASSERT(sizeof(JfgPhitTri) == 0x0E, "JfgPhitTri must be 14 bytes");

/* 16-byte plane equation record (nx*x + ny*y + nz*z + d = 0). */
typedef struct JfgPhitPlane {
    f32 nx;                     /* 0x00 */
    f32 ny;                     /* 0x04 */
    f32 nz;                     /* 0x08 */
    f32 d;                      /* 0x0C */
} JfgPhitPlane;
STATIC_ASSERT(sizeof(JfgPhitPlane) == 0x10, "JfgPhitPlane must be 16 bytes");

/* 20-byte collision hull (phit) header block. */
typedef struct JfgPhitHeader {
    JfgPhitTri *tris;           /* 0x00 */
    u32 *tri_grid_masks;        /* 0x04 */
    u8 *tri_flags;              /* 0x08 */
    JfgPhitPlane *planes;       /* 0x0C */
    s16 num_face_planes;        /* 0x10 */
    s16 num_edge_planes;        /* 0x12 */
} JfgPhitHeader;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPhitHeader, tri_grid_masks) == 0x04, "JfgPhitHeader.tri_grid_masks offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitHeader, tri_flags) == 0x08, "JfgPhitHeader.tri_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitHeader, planes) == 0x0C, "JfgPhitHeader.planes offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitHeader, num_face_planes) == 0x10, "JfgPhitHeader.num_face_planes offset mismatch");
STATIC_ASSERT(offsetof(JfgPhitHeader, num_edge_planes) == 0x12, "JfgPhitHeader.num_edge_planes offset mismatch");
STATIC_ASSERT(sizeof(JfgPhitHeader) == 0x14, "JfgPhitHeader must be 20 bytes");
#endif

/* Zero-cast ABI adapters for particle setup globals and allocations. */
static inline JfgPartB34Vtx *jfgB34AllocPartVertices(s32 total_verts) {
    OpaquePtr raw = mmAlloc(total_verts * 2 * (s32)sizeof(JfgPartB34Vtx), JFG_PART_MM_TAG);
    return raw;
}

static inline void jfgB34SetPartVertexBuffers(JfgPartB34Vtx *buf, s32 total_verts) {
    partvertices = (u32)(uintptr_t)buf;
    gMainExtData_1 = &buf[total_verts];
}

static inline void jfgB34SetPartList(s32 index, s32 *list_ptr) {
    switch (index) {
    case 0:
        partlists = (u32)(uintptr_t)list_ptr;
        break;
    case 1:
        gEngineStateVar_470 = list_ptr;
        break;
    case 2:
        gEngineStateVar_471 = (s32)(intptr_t)list_ptr;
        break;
    case 3:
        gEngineStateVar_472 = (s32)(intptr_t)list_ptr;
        break;
    case 4:
        gEngineStateVar_473 = (u32)(uintptr_t)list_ptr;
        break;
    default:
        break;
    }
}

static inline const s16 *jfgB34LoadPartLibTable(void) {
    OpaquePtr raw = piRomLoad(JFG_PART_LIB_ROM_FILE);
    return raw;
}

static inline OpaquePtr *jfgB34AllocPartGraphics(s32 count) {
    OpaquePtr raw = mmAlloc(count * 4, JFG_PART_MM_TAG);
    partgraphics = raw;
    return raw;
}

static inline JfgPartB34TrigSlot *jfgB34AllocTrigBuffers(s32 count) {
    OpaquePtr raw = mmAlloc(count * (s32)sizeof(JfgPartB34TrigSlot), JFG_PART_MM_TAG);
    trigdatbuffers = raw;
    return raw;
}

static inline BytePtr jfgB34AllocListBuffer(s32 total_bytes) {
    OpaquePtr raw = mmAlloc(total_bytes, JFG_PART_MM_TAG);
    return raw;
}

static inline JfgPartB34ListHeader *jfgB34ListFromBytes(BytePtr buf) {
    OpaquePtr raw = buf;
    return raw;
}

static inline JfgPartB34SlotEntry *jfgB34EntriesFromBytes(BytePtr buf) {
    OpaquePtr raw = buf;
    return raw;
}

static inline u32 *jfgB34U32FromBytes(BytePtr buf) {
    OpaquePtr raw = buf;
    return raw;
}

static inline BytePtr jfgB34S32ToBytes(s32 *ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline s32 *jfgB34ListToS32(JfgPartB34ListHeader *list) {
    OpaquePtr raw = list;
    return raw;
}

static inline JfgPartB34LineState *jfgB34AllocLineStates(s32 count) {
    OpaquePtr raw = mmAlloc(count * JFG_PART_LINE_STRIDE, JFG_PART_MM_TAG);
    return raw;
}

static inline s32 *jfgB34LinesToS32(JfgPartB34LineState *line_buf) {
    OpaquePtr raw = line_buf;
    return raw;
}

static inline s16 *jfgB34S32ToS16(s32 *ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline JfgPartB34StreamState *jfgB34AllocStreamStates(s32 count) {
    OpaquePtr raw = mmAlloc(count * JFG_PART_STREAM_STRIDE, JFG_PART_MM_TAG);
    return raw;
}

static inline s32 *jfgB34StreamsToS32(JfgPartB34StreamState *stream_buf) {
    OpaquePtr raw = stream_buf;
    return raw;
}

static inline BytePtr *jfgB34S32ToBytePtrPtr(s32 *ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

/* Zero-cast ABI adapters for model phit initialization. */
static inline JfgPhitModelPart *jfgB34PhitModelPartFromRaw(BytePtr *part_raw) {
    OpaquePtr raw = part_raw;
    return raw;
}

static inline BytePtr *jfgB34PhitModelPartToRaw(JfgPhitModelPart *part) {
    OpaquePtr raw = part;
    return raw;
}

static inline JfgPhitHeader *jfgB34PhitHeaderFromS16(s16 *phit_raw) {
    OpaquePtr raw = phit_raw;
    return raw;
}

static inline s16 *jfgB34PhitHeaderToS16(JfgPhitHeader *phit) {
    OpaquePtr raw = phit;
    return raw;
}

static inline BytePtr jfgB34PhitHeaderToBytes(JfgPhitHeader *phit) {
    OpaquePtr raw = phit;
    return raw;
}

static inline JfgPhitHeader *jfgB34AllocPhitScratch(void) {
    OpaquePtr raw = mmAlloc2(JFG_PHIT_SCRATCH_BYTES, JFG_PHIT_MM_TAG);
    return raw;
}

static inline JfgPhitTri *jfgB34PhitTrisFromBytes(BytePtr buf) {
    OpaquePtr raw = buf;
    return raw;
}

static inline u32 *jfgB34Align4U32(BytePtr ptr) {
    return (u32 *)(uintptr_t)mmAlign4((s32)(intptr_t)ptr);
}

static inline JfgPhitPlane *jfgB34Align4Planes(BytePtr ptr) {
    return (JfgPhitPlane *)(uintptr_t)mmAlign4((s32)(intptr_t)ptr);
}

static inline BytePtr jfgB34U32EndBytes(u32 *masks, s32 count) {
    OpaquePtr raw = &masks[count];
    return raw;
}

static inline BytePtr jfgB34PlanesEndBytes(JfgPhitPlane *planes, s32 count) {
    OpaquePtr raw = &planes[count];
    return raw;
}

static inline void jfgB34PhitReallocExact(JfgPhitHeader *phit, s32 exact_bytes) {
    mmAllocAtAddr(exact_bytes, (u32)(uintptr_t)phit, JFG_PHIT_MM_TAG);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B34_H */
