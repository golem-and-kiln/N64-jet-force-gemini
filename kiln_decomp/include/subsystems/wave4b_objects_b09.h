#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B09_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B09_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/objects/pickups_ops.c
 *   - src/game/objects/props.c
 *   - src/game/objects/props_10.c
 * (batch wave4b_objects_b09).
 */

/* N64 KSEG0 -> Segment-0 wrap constant (0x80xxxxxx + 0x80000000 == 0x00xxxxxx). */
#define JFG_KSEG0_WRAP_BASE            0x80000000U

/* Display list command words emitted by trackDraw / sky renderers. */
#define JFG_GFX_CMD_CLEARGEOMETRYMODE  0xB6000000U
#define JFG_GFX_CMD_MOVEWORD_02        0xBC000002U
#define JFG_GFX_CMD_RDP_PIPESYNC       0xE7000000U
#define JFG_GFX_CMD_SETFILLCOLOR       0xF9000000U
#define JFG_GFX_CMD_SETPRIMCOLOR       0xFA000000U
#define JFG_GFX_CMD_SETENVCOLOR        0xFB000000U
#define JFG_GFX_CMD_VTX_BASE           0x04000000U

#define JFG_GFX_GEOM_ZBUFFER           0x1000U
#define JFG_GFX_TRACK_FILL_COLOR       0x0064U
#define JFG_GFX_COLOR_WHITE            0xFFFFFFFFU
#define JFG_GFX_COLOR_YELLOW_ENV       0xFFFFFF00U

#define JFG_SKY_PERSP_VTX_FLAG         0x48U
#define JFG_SKY_PERSP_VTX_BYTES_M2     0x62U
#define JFG_SKY_PERSP_TRI_CMD          0x05710080U
#define JFG_SKY_ORTHO_VTX_FLAG         0x20U
#define JFG_SKY_ORTHO_VTX_BYTES        0x30U
#define JFG_SKY_ORTHO_TRI_CMD          0x05100020U

/* Track, sky, water ripple, and ambient sound constants. */
#define JFG_OBJ_TYPE_AMBIENT_SFX       0xA7
#define JFG_SFX_WATERFALL_LOOP         0xFB
#define JFG_RUNLINK_MOD_FX_1           1
#define JFG_RUNLINK_MOD_FX_8           8
#define JFG_RUNLINK_MOD_FX_A           0xA

#define JFG_LEVEL_TYPE_1               1
#define JFG_LEVEL_TYPE_2               2
#define JFG_WEATHER_LIMIT_MIN          (-1)
#define JFG_WEATHER_LIMIT_MAX          (-0x200)

#define JFG_WATER_PROBE_DIST           10.0f
#define JFG_WATER_SUBMERGE_MARGIN      16.0f
#define JFG_WATER_POLY_FLAG            0x2000

#define JFG_SKY_HEIGHT_OFFSET          192.0f
#define JFG_SKY_QUAD_RADIUS            1280.0f
#define JFG_SKY_UV_WORLD_SCALE         0.25f
#define JFG_SKY_INNER_VTX_COUNT        5
#define JFG_SKY_TOTAL_VTX_COUNT        9
#define JFG_SKY_TRI_PAIR_COUNT         4
#define JFG_SKY_TRI_FLAGS              0x40
#define JFG_SKY_ORTHO_Z                0x10
#define JFG_SKY_SETUP_DESC_SIZE        0x0A

#define JFG_TRACK_TEX_NONE             0xFFU
#define JFG_TRACK_TEX_ANIM_FLAG        0x10000
#define JFG_TRACK_TEX_STOP_FRAMES      0x100U
#define JFG_MAX_TEX_SCROLLS            16
#define JFG_TEX_SCROLL_HIRES_LIMIT     0x41U

/* Animation sequence constants. */
#define JFG_ANIMSEQ_MAX_PATHS          256
#define JFG_ANIMSEQ_MAX_MATCHES        3
#define JFG_ANIMSEQ_OUT_SLOTS          4
#define JFG_ANIMSEQ_Y_RANGE            16.0f
#define JFG_ANIMSEQ_XZ_DIST_SQ         1024.0f
#define JFG_CAM_HALF_ROT               0x8000

/* State block for ambient sound objects (obj_type == 0xA7). */
typedef struct JfgAmbientSfxState {
    u8 reserved_00[0xAC];   /* 0x00..0xAB */
    u8 active_flag;         /* 0xAC */
} JfgAmbientSfxState;

STATIC_ASSERT(offsetof(JfgAmbientSfxState, active_flag) == 0xAC, "JfgAmbientSfxState.active_flag offset mismatch");

/* Object instance slice for ambient sound emitters. */
typedef struct JfgAmbientSfxObj {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x30];           /* 0x18..0x47 */
    s16 obj_type;                   /* 0x48 */
    u8 reserved_4A[0x1E];           /* 0x4A..0x67 */
    JfgAmbientSfxState *state;      /* 0x68 */
} JfgAmbientSfxObj;

STATIC_ASSERT(offsetof(JfgAmbientSfxObj, pos) == 0x0C, "JfgAmbientSfxObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAmbientSfxObj, obj_type) == 0x48, "JfgAmbientSfxObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmbientSfxObj, state) == 0x68, "JfgAmbientSfxObj.state offset mismatch");
#endif

/* Camera entry in camGetListPtr() / camGetPtr() (0x4C bytes). */
typedef struct JfgTrackCam {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 flags_06;           /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x18];   /* 0x18..0x2F */
    Vec3f sky_offset;       /* 0x30..0x3B */
    s16 reserved_3C;        /* 0x3C */
    s16 block_idx;          /* 0x3E */
    u8 reserved_40[0x0C];   /* 0x40..0x4B */
} JfgTrackCam;

STATIC_ASSERT(sizeof(JfgTrackCam) == 0x4C, "JfgTrackCam must be 76 bytes");
STATIC_ASSERT(offsetof(JfgTrackCam, pos) == 0x0C, "JfgTrackCam.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackCam, sky_offset) == 0x30, "JfgTrackCam.sky_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackCam, block_idx) == 0x3E, "JfgTrackCam.block_idx offset mismatch");

/* Texture header used by water effect, sky dome, and track texture animation. */
typedef struct JfgTrackTexHeader {
    u8 width;               /* 0x00 */
    u8 height;              /* 0x01 */
    u8 reserved_02[0x10];   /* 0x02..0x11 */
    u16 frame_count;        /* 0x12 */
    u16 frame_step;         /* 0x14 */
} JfgTrackTexHeader;

STATIC_ASSERT(offsetof(JfgTrackTexHeader, frame_count) == 0x12, "JfgTrackTexHeader.frame_count offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackTexHeader, frame_step) == 0x14, "JfgTrackTexHeader.frame_step offset mismatch");

/* Entry in track->textures (8-byte stride). */
typedef struct JfgTrackTexSlot {
    JfgTrackTexHeader *tex; /* 0x00 */
    u32 reserved_04;        /* 0x04 */
} JfgTrackTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTrackTexSlot) == 8, "JfgTrackTexSlot must be 8 bytes");
#endif

/* Rareware compact 10-byte vertex emitted into gEngineStateVar_111. */
typedef struct JfgCompactVtx {
    s16 x;                  /* 0x00 */
    s16 y;                  /* 0x02 */
    s16 z;                  /* 0x04 */
    u8 r;                   /* 0x06 */
    u8 g;                   /* 0x07 */
    u8 b;                   /* 0x08 */
    u8 a;                   /* 0x09 */
} JfgCompactVtx;

STATIC_ASSERT(sizeof(JfgCompactVtx) == 0x0A, "JfgCompactVtx must be 10 bytes");

/* Rareware 16-byte triangle entry emitted into gEngineStateVar_112 / track blocks. */
typedef struct Wave4bObjectsJfgTrackTri {
    u8 flags;               /* 0x00 */
    u8 v0;                  /* 0x01 */
    u8 v1;                  /* 0x02 */
    u8 v2;                  /* 0x03 */
    s16 s0;                 /* 0x04 */
    s16 t0;                 /* 0x06 */
    s16 s1;                 /* 0x08 */
    s16 t1;                 /* 0x0A */
    s16 s2;                 /* 0x0C */
    s16 t2;                 /* 0x0E */
} Wave4bObjectsJfgTrackTri;

STATIC_ASSERT(sizeof(Wave4bObjectsJfgTrackTri) == 0x10, "JfgTrackTri must be 16 bytes");

/* Track polygon group (16 bytes per entry in block->groups). */
typedef struct JfgTrackPolyGroup {
    u8 tex_id;              /* 0x00 */
    u8 reserved_01[7];      /* 0x01..0x07 */
    s16 tri_start;          /* 0x08 */
    u16 tex_frame;          /* 0x0A */
    s32 flags;              /* 0x0C */
} JfgTrackPolyGroup;

STATIC_ASSERT(sizeof(JfgTrackPolyGroup) == 0x10, "JfgTrackPolyGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTrackPolyGroup, tri_start) == 0x08, "JfgTrackPolyGroup.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackPolyGroup, tex_frame) == 0x0A, "JfgTrackPolyGroup.tex_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackPolyGroup, flags) == 0x0C, "JfgTrackPolyGroup.flags offset mismatch");

/* Track geometry block (0x48 bytes per entry in track->blocks). */
typedef struct Wave4bObjectsJfgTrackBlock {
    u8 reserved_00[4];          /* 0x00..0x03 */
    Wave4bObjectsJfgTrackTri *tris;          /* 0x04 */
    u8 reserved_08[4];          /* 0x08..0x0B */
    JfgTrackPolyGroup *groups;  /* 0x0C */
    u8 reserved_10[0x18];       /* 0x10..0x27 */
    s16 group_count;            /* 0x28 */
    u8 reserved_2A[6];          /* 0x2A..0x2F */
    s16 env_id;                 /* 0x30 */
    u8 reserved_32[0x16];       /* 0x32..0x47 */
} Wave4bObjectsJfgTrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave4bObjectsJfgTrackBlock) == 0x48, "JfgTrackBlock must be 72 bytes");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTrackBlock, tris) == 0x04, "JfgTrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTrackBlock, groups) == 0x0C, "JfgTrackBlock.groups offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTrackBlock, group_count) == 0x28, "JfgTrackBlock.group_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTrackBlock, env_id) == 0x30, "JfgTrackBlock.env_id offset mismatch");
#endif

/* Active level track header pointed to by global `track`. */
typedef struct Wave4bObjectsJfgTrackData {
    JfgTrackTexSlot *textures;  /* 0x00 */
    Wave4bObjectsJfgTrackBlock *blocks;      /* 0x04 */
    u8 reserved_08[0x12];       /* 0x08..0x19 */
    s16 block_count;            /* 0x1A */
    s16 reserved_1C;            /* 0x1C */
    s16 tex_anim_count;         /* 0x1E */
} Wave4bObjectsJfgTrackData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTrackData, block_count) == 0x1A, "JfgTrackData.block_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTrackData, tex_anim_count) == 0x1E, "JfgTrackData.tex_anim_count offset mismatch");
#endif

/* Active level state header pointed to by global `level`. */
typedef struct JfgLevelState {
    u8 reserved_00[0x69];       /* 0x00..0x68 */
    s8 sky_mode;                /* 0x69 */
    u8 reserved_6A[2];          /* 0x6A..0x6B */
    s8 level_type;              /* 0x6C */
    u8 reserved_6D[0x33];       /* 0x6D..0x9F */
    s16 weather_count;          /* 0xA0 */
    u8 reserved_A2[0x0E];       /* 0xA2..0xAF */
    u8 sky_scale_u;             /* 0xB0 */
    u8 sky_scale_v;             /* 0xB1 */
    s8 sky_scroll_u;            /* 0xB2 */
    s8 sky_scroll_v;            /* 0xB3 */
    JfgTrackTexHeader *sky_tex; /* 0xB4 */
    s16 sky_offset_u;           /* 0xB8 */
    s16 sky_offset_v;           /* 0xBA */
    s32 mix_cycle;              /* 0xBC */
    u8 reserved_C0[0x0D];       /* 0xC0..0xCC */
    s8 glob_flag_trigger;       /* 0xCD */
    u8 sky_bot_r;               /* 0xCE */
    u8 sky_bot_g;               /* 0xCF */
    u8 sky_bot_b;               /* 0xD0 */
    u8 sky_top_r;               /* 0xD1 */
    u8 sky_top_g;               /* 0xD2 */
    u8 sky_top_b;               /* 0xD3 */
    u8 reserved_D4[0x0D];       /* 0xD4..0xE0 */
    u8 sky_rot_speed;           /* 0xE1 */
} JfgLevelState;

STATIC_ASSERT(offsetof(JfgLevelState, sky_mode) == 0x69, "JfgLevelState.sky_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, level_type) == 0x6C, "JfgLevelState.level_type offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, weather_count) == 0xA0, "JfgLevelState.weather_count offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, sky_scale_u) == 0xB0, "JfgLevelState.sky_scale_u offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, sky_scroll_u) == 0xB2, "JfgLevelState.sky_scroll_u offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLevelState, sky_tex) == 0xB4, "JfgLevelState.sky_tex offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, sky_offset_u) == 0xB8, "JfgLevelState.sky_offset_u offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, mix_cycle) == 0xBC, "JfgLevelState.mix_cycle offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, glob_flag_trigger) == 0xCD, "JfgLevelState.glob_flag_trigger offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, sky_bot_r) == 0xCE, "JfgLevelState.sky_bot_r offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, sky_top_r) == 0xD1, "JfgLevelState.sky_top_r offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelState, sky_rot_speed) == 0xE1, "JfgLevelState.sky_rot_speed offset mismatch");
#endif

/* 10-byte sky spawn descriptor constructed on stack by initSky. */
typedef struct JfgSkySetupDesc {
    s16 type_id;                /* 0x00 */
    s8 entry_size;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgSkySetupDesc;

STATIC_ASSERT(sizeof(JfgSkySetupDesc) == 0x0A, "JfgSkySetupDesc must be 10 bytes");
STATIC_ASSERT(offsetof(JfgSkySetupDesc, entry_size) == 0x02, "JfgSkySetupDesc.entry_size offset mismatch");
STATIC_ASSERT(offsetof(JfgSkySetupDesc, pos_x) == 0x04, "JfgSkySetupDesc.pos_x offset mismatch");

/* Sky dome object mesh metadata slice. */
typedef struct JfgSkyMeshData {
    u8 reserved_00[0xA2];       /* 0x00..0xA1 */
    u8 tex_scroll_mode;         /* 0xA2 */
} JfgSkyMeshData;

STATIC_ASSERT(offsetof(JfgSkyMeshData, tex_scroll_mode) == 0xA2, "JfgSkyMeshData.tex_scroll_mode offset mismatch");

/* Sky dome object instance stored in gEngineStateVar_115. */
typedef struct JfgSkyObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    OpaquePtr romdef;           /* 0x3C */
    JfgSkyMeshData *mesh;       /* 0x40 */
    u8 reserved_44[0x06];       /* 0x44..0x49 */
    s16 model_id;               /* 0x4A */
} JfgSkyObj;

STATIC_ASSERT(offsetof(JfgSkyObj, pos) == 0x0C, "JfgSkyObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSkyObj, romdef) == 0x3C, "JfgSkyObj.romdef offset mismatch");
STATIC_ASSERT(offsetof(JfgSkyObj, mesh) == 0x40, "JfgSkyObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgSkyObj, model_id) == 0x4A, "JfgSkyObj.model_id offset mismatch");
#endif

/* Static sky triangle index table + ortho quad triangles rooted at gEngineDataVar_72 (0x800A0D90..0x800A0DC7). */
typedef struct JfgSkyDataBlock {
    u8 tri_vtx_indices[4][6];       /* 0x00..0x17: gEngineDataVar_72 */
    Wave4bObjectsJfgTrackTri ortho_quad_tris[2]; /* 0x18..0x37: splitscreen sky quad triangles */
} JfgSkyDataBlock;

STATIC_ASSERT(sizeof(JfgSkyDataBlock) == 0x38, "JfgSkyDataBlock must be 56 bytes");
STATIC_ASSERT(offsetof(JfgSkyDataBlock, ortho_quad_tris) == 0x18, "JfgSkyDataBlock.ortho_quad_tris offset mismatch");

/* Fixed-point 16.16 view normal vector rooted at gEngineStateVar_130. */
typedef struct Wave4bObjectsJfgViewNormalFixed {
    s32 x;
    s32 y;
    s32 z;
} Wave4bObjectsJfgViewNormalFixed;

STATIC_ASSERT(sizeof(Wave4bObjectsJfgViewNormalFixed) == 0x0C, "JfgViewNormalFixed must be 12 bytes");

/* Camera animation node referenced by animcamera[cam_idx]. */
typedef struct JfgAnimCameraNode {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 reserved_06;        /* 0x06 */
    f32 reserved_08;        /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x16];   /* 0x18..0x2D */
    s16 block_idx;          /* 0x2E */
} JfgAnimCameraNode;

STATIC_ASSERT(offsetof(JfgAnimCameraNode, pos) == 0x0C, "JfgAnimCameraNode.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimCameraNode, block_idx) == 0x2E, "JfgAnimCameraNode.block_idx offset mismatch");

/* Linked animation path node in an animpath entry. */
typedef struct Wave4bObjectsJfgAnimPathNode {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x10];           /* 0x18..0x27 */
    struct Wave4bObjectsJfgAnimPathNode *next;   /* 0x28 */
} Wave4bObjectsJfgAnimPathNode;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimPathNode, pos) == 0x0C, "JfgAnimPathNode.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimPathNode, next) == 0x28, "JfgAnimPathNode.next offset mismatch");
#endif

/* Animation path header stored in animpath[path_idx]. */
typedef struct JfgAnimPathHeader {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    s32 obj_id;                 /* 0x08 */
    u8 reserved_0C[0x14];       /* 0x0C..0x1F */
    Wave4bObjectsJfgAnimPathNode *head;      /* 0x20 */
} JfgAnimPathHeader;

STATIC_ASSERT(offsetof(JfgAnimPathHeader, obj_id) == 0x08, "JfgAnimPathHeader.obj_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimPathHeader, head) == 0x20, "JfgAnimPathHeader.head offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h types and N64 word state. */

static inline BytePtr *jfgGdlCursor(void) {
    return (BytePtr *)(void *)&gEngineStateVar_109;
}

static inline BytePtr *jfgMtxCursor(void) {
    return (BytePtr *)(void *)&gEngineStateVar_110;
}

static inline BytePtr *jfgVtxCursor(void) {
    return (BytePtr *)(void *)&gEngineStateVar_111;
}

static inline s32 *jfgGdlS32Ptr(void) {
    return (s32 *)(void *)&gEngineStateVar_109;
}

static inline s32 *jfgMtxS32Ptr(void) {
    return (s32 *)(void *)&gEngineStateVar_110;
}

static inline s32 *jfgVtxS32Ptr(void) {
    return (s32 *)(void *)&gEngineStateVar_111;
}

static inline s32 *jfgPolS32Ptr(void) {
    return (s32 *)(void *)&gEngineStateVar_112;
}

static inline u32 jfgGdlWordFromBytes(BytePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline BytePtr jfgGdlBytesFromWord(u32 addr) {
    return (BytePtr)(uintptr_t)addr;
}

static inline OpaquePtr jfgS32ToOpaque(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline u32 jfgKseg0WordToPhys(u32 addr) {
    return addr + JFG_KSEG0_WRAP_BASE;
}

static inline u32 jfgKseg0PtrToPhys(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_KSEG0_WRAP_BASE;
}

static inline void jfgEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)gEngineStateVar_109;
    gEngineStateVar_109 += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline JfgCompactVtx *jfgVtxCursorPtr(void) {
    return (JfgCompactVtx *)(uintptr_t)gEngineStateVar_111;
}

static inline void jfgSetVtxCursorPtr(const JfgCompactVtx *vtx) {
    gEngineStateVar_111 = (u32)(uintptr_t)vtx;
}

static inline Wave4bObjectsJfgTrackTri *jfgTriCursorPtr(void) {
    return (Wave4bObjectsJfgTrackTri *)(uintptr_t)gEngineStateVar_112;
}

static inline void jfgSetTriCursorPtr(const Wave4bObjectsJfgTrackTri *tri) {
    gEngineStateVar_112 = (u32)(uintptr_t)tri;
}

static inline Wave4bObjectsJfgTrackData *jfgTrackHeader(void) {
    return (Wave4bObjectsJfgTrackData *)(void *)track;
}

static inline JfgLevelState *jfgLevelState(void) {
    return (JfgLevelState *)(uintptr_t)level;
}

static inline const JfgSkyDataBlock *jfgSkyData(void) {
    return (const JfgSkyDataBlock *)(const void *)&gEngineDataVar_72;
}

static inline const Wave4bObjectsJfgViewNormalFixed *jfgViewNormalFixed(void) {
    return (const Wave4bObjectsJfgViewNormalFixed *)(const void *)&gEngineStateVar_130;
}

static inline s32 *jfgTexScrollQueue(void) {
    return &gEngineStateVar_131;
}

static inline void jfgDiRcpTrace(u32 dl_word, s32 *tag_ptr, s32 line_no) {
    diRcpTrace((s32)dl_word, (s32)(intptr_t)tag_ptr, line_no);
}

static inline void jfgCamOffsetZero(void) {
    camOffsetZero((s32)(intptr_t)&gEngineStateVar_109, (s32)(intptr_t)&gEngineStateVar_110);
}

static inline void jfgTrapBeamScroll(s32 tick_delta) {
    TrapDanglingJump((OpaquePtr)(intptr_t)tick_delta, NULL, 0.0f);
}

static inline void jfgPlaySfxXYZ(u16 sfx_id, const Vec3f *pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos->x, sizeof(x_bits));
    memcpy(&z_bits, &pos->z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos->y, z_bits, flags, handle_out);
}

static inline void jfgSetSfxXYZ(s32 handle, const Vec3f *pos) {
    amSndSetXYZ((OpaquePtr)(intptr_t)handle, pos->x, pos->y, pos->z);
}

static inline JfgAnimCameraNode **jfgAnimCamSlots(void) {
    return (JfgAnimCameraNode **)(void *)&animcamera;
}

static inline JfgAnimPathHeader **jfgAnimPathSlots(void) {
    return (JfgAnimPathHeader **)(void *)animpath;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B09_H */
