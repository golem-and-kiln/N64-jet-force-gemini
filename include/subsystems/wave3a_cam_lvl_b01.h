#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B01_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B01_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"

/*
 * Typed structures, constants, and inline accessors for camera core/mode
 * operations (src/game/camera/camera_core_ops.c and camera_modes.c).
 */

#define JFG_CAM_SLOT_COUNT           4
#define JFG_CAM_MAX_OVERRIDE_OBJECTS 0x18
#define JFG_CAM_TOP_DOWN_ZOOM_MAX    0x50U
#define JFG_CAM_TOP_DOWN_ZOOM_LIMIT  0x51U
#define JFG_CAM_TOP_DOWN_HEIGHT_BIAS 0x28
#define JFG_CAM_TOP_DOWN_HEIGHT_STEP 512.0f
#define JFG_CAM_KEY_ZOOM_OUT         0x4
#define JFG_CAM_KEY_ZOOM_IN          0x8

#define JFG_CAM_VTX_CACHE_SIZE       3
#define JFG_CAM_VTX_CACHE_INIT_AGE   0x3E8
#define JFG_GFX_CMD_VTX_BASE         0x01000040U
#define JFG_GFX_SEG_ADDR_MASK        0x0FFFFFFFU

#define JFG_MOD_MAX_SUSPENDED_TEX    0x7D
#define JFG_MOD_SUSPEND_ALLOC_BYTES  0x3E8
#define JFG_MOD_SUSPEND_ALLOC_TAG    0xFF00FF

#define JFG_CAM_PROJ_RING_MASK       0xFU
#define JFG_CAM_DEFAULT_FOV          60.0f
#define JFG_CAM_MAX_FOV              90.0f
#define JFG_CAM_ASPECT_4_3           1.3333334f
#define JFG_CAM_NEAR_CLIP            10.0f
#define JFG_CAM_PROJ_SCALE           1.0f
#define JFG_CAM_WIDESCREEN_SCALE_X   0.75f
#define JFG_CAM_DEG_TO_BINANGLE      0xB6
#define JFG_CAM_MAIN_THREAD_ID       3
#define JFG_CAM_MAIN_THREAD_PRI      0xA
#define JFG_VIDEO_MODE_PAL_BIT       1
#define JFG_LEVEL_TYPE_ALT_1         1
#define JFG_LEVEL_TYPE_ALT_2         2

/* Active/per-viewport camera state slot (0x4C bytes at gEngineStateVar_200). */
typedef struct JfgCamViewport {
    s16 rot_x;          /* 0x00 */
    s16 rot_y;          /* 0x02 */
    s16 rot_z;          /* 0x04 */
    s16 reserved_06;    /* 0x06 */
    f32 reserved_08;    /* 0x08 */
    Vec3f pos;          /* 0x0C */
    Vec3f target_pos;   /* 0x18 */
    f32 dist_24;        /* 0x24 */
    f32 dist_28;        /* 0x28 */
    f32 fov;            /* 0x2C */
    Vec3f vel;          /* 0x30 */
    s8 flags_3C;        /* 0x3C */
    u8 zoom_level;      /* 0x3D */
    s16 obj_id_3E;      /* 0x3E */
    f32 timer_40;       /* 0x40 */
    u8 reserved_44[6];  /* 0x44..0x49 */
    s16 flags_4A;       /* 0x4A */
} JfgCamViewport;

STATIC_ASSERT(sizeof(JfgCamViewport) == 0x4C, "JfgCamViewport must be 76 bytes");
STATIC_ASSERT(offsetof(JfgCamViewport, pos) == 0x0C, "JfgCamViewport.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamViewport, target_pos) == 0x18, "JfgCamViewport.target_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamViewport, fov) == 0x2C, "JfgCamViewport.fov offset mismatch");
STATIC_ASSERT(offsetof(JfgCamViewport, vel) == 0x30, "JfgCamViewport.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgCamViewport, zoom_level) == 0x3D, "JfgCamViewport.zoom_level offset mismatch");
STATIC_ASSERT(offsetof(JfgCamViewport, flags_4A) == 0x4A, "JfgCamViewport.flags_4A offset mismatch");

/* Triangle record inside a cached model mesh (0x10 bytes). */
typedef struct JfgVtxCacheModelTri {
    u8 flags_00;        /* 0x00 */
    s8 v0;              /* 0x01 */
    s8 v1;              /* 0x02 */
    s8 v2;              /* 0x03 */
    u8 reserved_04[12]; /* 0x04..0x0F */
} JfgVtxCacheModelTri;

STATIC_ASSERT(sizeof(JfgVtxCacheModelTri) == 0x10, "JfgVtxCacheModelTri must be 16 bytes");

/* Model mesh header passed to vertex-cache lookahead helper. */
typedef struct JfgVtxCacheModel {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 tri_count;              /* 0x16 */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    JfgVtxCacheModelTri *tris;  /* 0x24 */
} JfgVtxCacheModel;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgVtxCacheModel, tris) == 0x24, "JfgVtxCacheModel.tris offset mismatch");

/* Texture descriptor header (frame_stride at 0x16). */
typedef struct JfgTextureObj {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 frame_stride;           /* 0x16 */
} JfgTextureObj;

STATIC_ASSERT(offsetof(JfgTextureObj, frame_stride) == 0x16, "JfgTextureObj.frame_stride offset mismatch");

/* Entry in JfgModelData.tex_entries (0x08 bytes). */
typedef struct JfgModelTexEntry {
    JfgTextureObj *tex;         /* 0x00 */
    s32 reserved_04;            /* 0x04 */
} JfgModelTexEntry;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgModelTexEntry) == 0x08, "JfgModelTexEntry must be 8 bytes");

/* Model asset header (tex_count at 0x10, tex_entries at 0x18, anim_tex_count at 0x2C). */
typedef struct JfgModelData {
    u8 reserved_00[0x10];           /* 0x00..0x0F */
    u8 tex_count;                   /* 0x10 */
    u8 reserved_11[0x07];           /* 0x11..0x17 */
    JfgModelTexEntry *tex_entries;  /* 0x18 */
    u8 reserved_1C[0x10];           /* 0x1C..0x2B */
    u8 anim_tex_count;              /* 0x2C */
} JfgModelData;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgModelData, tex_entries) == 0x18, "JfgModelData.tex_entries offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgModelData, anim_tex_count) == 0x2C, "JfgModelData.anim_tex_count offset mismatch");

/* Per-instance animated texture slot (0x08 bytes). */
typedef struct JfgModelTexSlot {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    s32 flags_and_tex_idx;      /* 0x04 */
} JfgModelTexSlot;

STATIC_ASSERT(sizeof(JfgModelTexSlot) == 0x08, "JfgModelTexSlot must be 8 bytes");

/* Model instance header used by modSetTextureFrame. */
typedef struct JfgModelInst {
    JfgModelData *model_data;   /* 0x00 */
    u8 reserved_04[0x07];       /* 0x04..0x0A */
    s8 active_buf_idx;          /* 0x0B */
    u8 reserved_0C[0x68];       /* 0x0C..0x73 */
    JfgModelTexSlot *tex_slots; /* 0x74 */
    s16 *tex_frame_ptrs[2];     /* 0x78 */
} JfgModelInst;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgModelInst, tex_slots) == 0x74, "JfgModelInst.tex_slots offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgModelInst, tex_frame_ptrs) == 0x78, "JfgModelInst.tex_frame_ptrs offset mismatch");

/* Loaded model directory entry at gEngineStateVar_177 (0x08 bytes). */
typedef struct JfgLoadedModelEntry {
    s32 model_id;               /* 0x00 */
    JfgModelData *model_data;   /* 0x04 */
} JfgLoadedModelEntry;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgLoadedModelEntry) == 0x08, "JfgLoadedModelEntry must be 8 bytes");

/* Suspended texture backup entry allocated at gEngineDataVar_166 (0x08 bytes). */
typedef struct JfgSuspendedTexEntry {
    s32 tex_num;                /* 0x00 */
    JfgTextureObj *tex_ptr;     /* 0x04 */
} JfgSuspendedTexEntry;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgSuspendedTexEntry) == 0x08, "JfgSuspendedTexEntry must be 8 bytes");

/* Boot/main thread stack buffer with canary words at 0x0000 and 0x2000 (gEngineStateVar_196). */
typedef struct JfgBootThreadStack {
    u32 canary_low_hi;          /* 0x0000 */
    u32 canary_low_lo;          /* 0x0004 */
    u8 stack_bytes[0x1FF8];     /* 0x0008..0x1FFF */
    u32 canary_high_hi;         /* 0x2000 */
    u32 canary_high_lo;         /* 0x2004 */
} JfgBootThreadStack;

STATIC_ASSERT(sizeof(JfgBootThreadStack) == 0x2008, "JfgBootThreadStack must be 8200 bytes");
STATIC_ASSERT(offsetof(JfgBootThreadStack, canary_high_hi) == 0x2000, "JfgBootThreadStack.canary_high_hi offset mismatch");

/* Float 4x4 projection matrix (64 bytes at gEngineStateVar_214). */
typedef struct JfgCamProjFloatMtx {
    f32 m[4][4];
} JfgCamProjFloatMtx;

STATIC_ASSERT(sizeof(JfgCamProjFloatMtx) == 64, "JfgCamProjFloatMtx must be 64 bytes");

static inline JfgCamViewport *jfgControlCamera(void) {
    return (JfgCamViewport *)(uintptr_t)controlcam;
}

static inline s32 *jfgCamOverrideObjects(void) {
    return (s32 *)(void *)&gEngineStateVar_173;
}

static inline s8 *jfgCamVtxCacheIds(void) {
    return &gEngineStateVar_190;
}

static inline s16 *jfgCamVtxCacheTimers(void) {
    return (s16 *)(void *)&gEngineStateVar_191;
}

static inline s32 jfgCamOpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline JfgLoadedModelEntry *jfgLoadedModelEntries(void) {
    OpaquePtr raw = gEngineStateVar_177;
    return raw;
}

static inline JfgBootThreadStack *jfgBootThreadStack(void) {
    return (JfgBootThreadStack *)(void *)&gEngineStateVar_196;
}

static inline JfgCamViewport *jfgCameraSlots(void) {
    return (JfgCamViewport *)(void *)&gEngineStateVar_200;
}

static inline JfgCamProjFloatMtx *jfgCamProjFloatMtx(void) {
    return (JfgCamProjFloatMtx *)(void *)&gEngineStateVar_214;
}

static inline JfgMtxFixed44 *jfgCamProjFixedRing(void) {
    return (JfgMtxFixed44 *)(void *)&gEngineStateVar_218;
}

static inline u8 *jfgCamDefaultZoomLevels(void) {
    return (u8 *)(void *)&gEngineDataVar_182;
}

static inline u8 *jfgCamZoomFlags(void) {
    return (u8 *)(void *)&gEngineDataVar_183;
}

static inline u8 *jfgCamWaterLines(void) {
    return (u8 *)(void *)&gEngineDataVar_185;
}

static inline f32 *jfgCamZoomScales(void) {
    return (f32 *)(void *)&gEngineDataVar_187;
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B01_H */
