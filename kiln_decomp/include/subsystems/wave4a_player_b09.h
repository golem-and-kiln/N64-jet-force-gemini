#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B09_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B09_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_enums.h"
#include "game_api.h"

/*
 * Typed collision-cube, shadow-projection, dynamic lighting, starfield, and
 * software line-rasterizer structures and zero-cast ABI adapters for:
 *   - src/game/player/player_jetpack.c
 *   - src/game/player/player_jetpack_ops.c
 */

/* Dynamic light allocator & table geometry constants. */
#define JFG_LIGHT_ALLOC_TAG             ((s32)0xFF00FFFFU)
#define JFG_LIGHT_AUX_BUF_SIZE          0x240
#define JFG_LIGHT_TABLE_STRIDE          0x200
#define JFG_LIGHT_PTR_STRIDE_N64        4
#define JFG_DYNAMIC_LIGHT_SIZE_N64      0x74
#define JFG_LIGHT_SLOT_STRIDE_N64       (JFG_LIGHT_PTR_STRIDE_N64 + JFG_DYNAMIC_LIGHT_SIZE_N64)

/* Dynamic light types. */
#define JFG_LIGHT_TYPE_DIRECTIONAL      0U
#define JFG_LIGHT_TYPE_CYLINDER         2U
#define JFG_LIGHT_TYPE_SPOT             3U

/* Dynamic light dirty flags (byte +0x02) & state flags (byte +0x03). */
#define JFG_LIGHT_DIRTY_POS             0x01U
#define JFG_LIGHT_DIRTY_COLOR           0x02U
#define JFG_LIGHT_DIRTY_DIR             0x04U
#define JFG_LIGHT_DIRTY_ALL             0x07U

#define JFG_LIGHT_FLAG_ENABLED          0x01U
#define JFG_LIGHT_FLAG_LOCK_INTENSITY   0x10U
#define JFG_LIGHT_FLAG_AMBIENT_BOOST    0x20U
#define JFG_LIGHT_FLAG_NO_TRACK         0x40U
#define JFG_LIGHT_ROMDEF_ACTIVE_MASK    0x61U

/* Romdef / level lighting constants. */
#define JFG_LIGHT_ROMDEF_TYPE_MASK      0xE0U
#define JFG_LIGHT_ROMDEF_TYPE_SPOT      0x40U
#define JFG_LIGHT_LEVEL_CYCLE_SLOTS     7
#define JFG_LIGHT_AMBIENT_BOOST_MIN     0x40
#define JFG_LIGHT_AMBIENT_BOOST_SCALE   0x13F
#define JFG_LIGHT_MAX_SLOTS             4

/* Shadow / track collision constants. */
#define JFG_SHADOW_PROBE_HALF_EXTENT    16.0f
#define JFG_SHADOW_NORMAL_THRESHOLD     0.5f
#define JFG_TRACK_BATCH_SKIP_MASK       0x3480U
#define JFG_SHADOW_BATCH_SKIP_MASK      0x1C80U
#define JFG_TRACK_LIGHT_INNER_SCALE     1.25f

/* 16-bit RGBA5551 software line rasterizer masks. */
#define JFG_CPU_LINE_RB_MASK            0xF83EU
#define JFG_CPU_LINE_G_MASK             0x07C0U
#define JFG_CPU_LINE_ALPHA_BIT          0x0001U

/* Full-signature cross-module helper whose game_api.h prototype omits src/dst points. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* 12-byte integer AABB bounds for a track cube. */
typedef struct JfgTrackBounds {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgTrackBounds;
STATIC_ASSERT(sizeof(JfgTrackBounds) == 0x0C, "JfgTrackBounds must be 12 bytes");

/* 10-byte compressed track / model vertex. */
typedef struct Wave4aPlayerJfgTrackVertexV3 {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Wave4aPlayerJfgTrackVertexV3;
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackVertexV3) == 0x0A, "JfgTrackVertex must be 10 bytes");

/* 16-byte track / model triangle entry. */
typedef struct Wave4aPlayerJfgTrackTriV3 {
    u8 flags;
    u8 v_idx[3];
    u8 reserved_04[0x0C];
} Wave4aPlayerJfgTrackTriV3;
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackTriV3) == 0x10, "JfgTrackTri must be 16 bytes");

/* 16-byte triangle batch entry (batches[i + 1].tri_start serves as tri_end). */
typedef struct Wave4aPlayerJfgTrackBatchV2 {
    u8 reserved_00[0x06];
    s16 vtx_base;
    s16 tri_start;
    u8 reserved_0A[0x02];
    u32 flags;
} Wave4aPlayerJfgTrackBatchV2;
STATIC_ASSERT(sizeof(Wave4aPlayerJfgTrackBatchV2) == 0x10, "JfgTrackBatch must be 16 bytes");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBatchV2, vtx_base) == 0x06, "JfgTrackBatch.vtx_base mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBatchV2, tri_start) == 0x08, "JfgTrackBatch.tri_start mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgTrackBatchV2, flags) == 0x0C, "JfgTrackBatch.flags mismatch");

/* 72-byte (0x48) track cube descriptor. */
typedef struct JfgTrackCube {
    Wave4aPlayerJfgTrackVertexV3 *verts;          /* 0x00 */
    Wave4aPlayerJfgTrackTriV3 *tris;              /* 0x04 */
    u32 reserved_08;                /* 0x08 */
    Wave4aPlayerJfgTrackBatchV2 *batches;         /* 0x0C */
    u32 *tri_masks;                 /* 0x10 */
    u8 reserved_14[0x14];           /* 0x14..0x27 */
    s16 batch_count;                /* 0x28 */
    u8 reserved_2A[0x1E];           /* 0x2A..0x47 */
} JfgTrackCube;
STATIC_ASSERT(offsetof(JfgTrackCube, verts) == 0x00, "JfgTrackCube.verts mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTrackCube, tris) == 0x04, "JfgTrackCube.tris mismatch");
STATIC_ASSERT(offsetof(JfgTrackCube, batches) == 0x0C, "JfgTrackCube.batches mismatch");
STATIC_ASSERT(offsetof(JfgTrackCube, tri_masks) == 0x10, "JfgTrackCube.tri_masks mismatch");
STATIC_ASSERT(offsetof(JfgTrackCube, batch_count) == 0x28, "JfgTrackCube.batch_count mismatch");
STATIC_ASSERT(sizeof(JfgTrackCube) == 0x48, "JfgTrackCube must be 72 bytes");
#endif

/* Root track geometry header at gEngineStateVar_148. */
typedef struct JfgTrackData {
    u32 reserved_00;                /* 0x00 */
    JfgTrackCube *cubes;            /* 0x04 */
    JfgTrackBounds *cube_bounds;    /* 0x08 */
} JfgTrackData;

/* 14-byte triangle-to-plane lookup record. */
typedef struct JfgModelTriPlane {
    u16 plane_idx;
    u8 reserved_02[0x0C];
} JfgModelTriPlane;
STATIC_ASSERT(sizeof(JfgModelTriPlane) == 0x0E, "JfgModelTriPlane must be 14 bytes");

/* Plane array block referenced by model instance or model definition. */
typedef struct JfgModelPlaneSource {
    JfgModelTriPlane *tri_planes;   /* 0x00 */
    u32 reserved_04[2];             /* 0x04..0x0B */
    Vec4f *planes;                  /* 0x0C */
} JfgModelPlaneSource;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModelPlaneSource, planes) == 0x0C, "JfgModelPlaneSource.planes mismatch");
#endif

/* Model definition header slice used by shadow projection & joint lighting. */
typedef struct JfgJetpackModelDef {
    u8 reserved_00[0x16];           /* 0x00..0x15 */
    s16 batch_count;                /* 0x16 */
    u8 reserved_18[0x08];           /* 0x18..0x1F */
    Wave4aPlayerJfgTrackTriV3 *tris;              /* 0x20 */
    Wave4aPlayerJfgTrackBatchV2 *batches;         /* 0x24 */
    u8 reserved_28[0x05];           /* 0x28..0x2C */
    u8 joint_count;                 /* 0x2D */
    u8 reserved_2E[0x32];           /* 0x2E..0x5F */
    JfgModelPlaneSource *default_plane_src; /* 0x60 */
} JfgJetpackModelDef;
STATIC_ASSERT(offsetof(JfgJetpackModelDef, batch_count) == 0x16, "JfgJetpackModelDef.batch_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgJetpackModelDef, tris) == 0x20, "JfgJetpackModelDef.tris mismatch");
STATIC_ASSERT(offsetof(JfgJetpackModelDef, batches) == 0x24, "JfgJetpackModelDef.batches mismatch");
STATIC_ASSERT(offsetof(JfgJetpackModelDef, joint_count) == 0x2D, "JfgJetpackModelDef.joint_count mismatch");
STATIC_ASSERT(offsetof(JfgJetpackModelDef, default_plane_src) == 0x60, "JfgJetpackModelDef.default_plane_src mismatch");
#endif

/* Model instance slot referenced by obj->model_slots[idx]. */
typedef struct JfgJetpackModelInst {
    JfgJetpackModelDef *model_def;  /* 0x00 */
    Wave4aPlayerJfgTrackVertexV3 *verts;          /* 0x04 */
    u32 reserved_08;                /* 0x08 */
    JfgModelPlaneSource *plane_src; /* 0x0C */
    u8 reserved_10[0x58];           /* 0x10..0x67 */
    Vec3f *joint_positions;         /* 0x68 */
} JfgJetpackModelInst;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgJetpackModelInst, verts) == 0x04, "JfgJetpackModelInst.verts mismatch");
STATIC_ASSERT(offsetof(JfgJetpackModelInst, plane_src) == 0x0C, "JfgJetpackModelInst.plane_src mismatch");
STATIC_ASSERT(offsetof(JfgJetpackModelInst, joint_positions) == 0x68, "JfgJetpackModelInst.joint_positions mismatch");
#endif

/* Object type metadata slice used by player_helper_15. */
typedef struct JfgJetpackTypeInfo {
    u8 reserved_00[0x6C];
    s16 y_min_offset;               /* 0x6C */
    s16 y_max_offset;               /* 0x6E */
} JfgJetpackTypeInfo;
STATIC_ASSERT(offsetof(JfgJetpackTypeInfo, y_min_offset) == 0x6C, "JfgJetpackTypeInfo.y_min_offset mismatch");
STATIC_ASSERT(offsetof(JfgJetpackTypeInfo, y_max_offset) == 0x6E, "JfgJetpackTypeInfo.y_max_offset mismatch");

/* Animation/matrix state block referenced by obj->anim_state (+0x5C). */
typedef struct JfgJetpackAnimState {
    u8 reserved_00[0x12B];
    u8 mtx_idx;                     /* 0x12B */
    u8 reserved_12C[0x07];
    u8 model_idx;                   /* 0x133 */
} JfgJetpackAnimState;
STATIC_ASSERT(offsetof(JfgJetpackAnimState, mtx_idx) == 0x12B, "JfgJetpackAnimState.mtx_idx mismatch");
STATIC_ASSERT(offsetof(JfgJetpackAnimState, model_idx) == 0x133, "JfgJetpackAnimState.model_idx mismatch");

/* 20-byte shadow projection output triangle (3 x Vec3s + 2-byte slot). */
typedef struct JfgShadowOutTri {
    Vec3s v[3];
    s16 reserved_12;
} JfgShadowOutTri;
STATIC_ASSERT(sizeof(JfgShadowOutTri) == 0x14, "JfgShadowOutTri must be 20 bytes");

/* 16-byte colour cycle runtime state embedded inside JfgDynamicLight. */
typedef struct JfgLightColourCycle {
    s32 step_idx;                   /* 0x00 */
    s32 timer;                      /* 0x04 */
    u8 r;                           /* 0x08 */
    u8 g;                           /* 0x09 */
    u8 b;                           /* 0x0A */
    u8 a;                           /* 0x0B */
    OpaquePtr table;                /* 0x0C */
} JfgLightColourCycle;
STATIC_ASSERT(offsetof(JfgLightColourCycle, r) == 0x08, "JfgLightColourCycle.r mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightColourCycle, table) == 0x0C, "JfgLightColourCycle.table mismatch");
STATIC_ASSERT(sizeof(JfgLightColourCycle) == 0x10, "JfgLightColourCycle must be 16 bytes");
#endif

/* 32-byte directional/point/spot slot inside JfgLightingState. */
typedef struct JfgLitSlot {
    Vec3f dir;                      /* 0x00..0x0B */
    s32 dot_max;                    /* 0x0C */
    s32 intensity_scale;            /* 0x10 */
    u8 shift_val;                   /* 0x14 */
    u8 max_intensity;               /* 0x15 */
    u8 range_intensity;             /* 0x16 */
    u8 min_intensity;               /* 0x17 */
    s32 *light_table;               /* 0x18 */
    s16 yaw;                        /* 0x1C */
    s16 pitch;                      /* 0x1E */
} JfgLitSlot;
STATIC_ASSERT(offsetof(JfgLitSlot, dot_max) == 0x0C, "JfgLitSlot.dot_max mismatch");
STATIC_ASSERT(offsetof(JfgLitSlot, intensity_scale) == 0x10, "JfgLitSlot.intensity_scale mismatch");
STATIC_ASSERT(offsetof(JfgLitSlot, max_intensity) == 0x15, "JfgLitSlot.max_intensity mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLitSlot, light_table) == 0x18, "JfgLitSlot.light_table mismatch");
STATIC_ASSERT(sizeof(JfgLitSlot) == 0x20, "JfgLitSlot must be 32 bytes");
#endif

/* Per-object dynamic lighting runtime state at obj->light_state (+0x54). */
typedef struct JfgLightingState {
    f32 blend_scale;                /* 0x00 */
    u8 reserved_04[0x08];           /* 0x04..0x0B */
    u8 ambient_max;                 /* 0x0C */
    u8 ambient_min;                 /* 0x0D */
    s16 light_count;                /* 0x0E */
    JfgLitSlot lights[4];           /* 0x10..0x8F */
} JfgLightingState;
STATIC_ASSERT(offsetof(JfgLightingState, ambient_max) == 0x0C, "JfgLightingState.ambient_max mismatch");
STATIC_ASSERT(offsetof(JfgLightingState, light_count) == 0x0E, "JfgLightingState.light_count mismatch");
STATIC_ASSERT(offsetof(JfgLightingState, lights) == 0x10, "JfgLightingState.lights mismatch");

/* Object layout slice shared across lighting, shadow, and surface-blend helpers. */
typedef struct JfgJetpackObj {
    Vec3s rot;                      /* 0x00..0x05 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x16];           /* 0x18..0x2D */
    s16 cube_id;                    /* 0x2E */
    u8 reserved_30[0x0A];           /* 0x30..0x39 */
    s8 model_idx;                   /* 0x3A */
    u8 reserved_3B[0x05];           /* 0x3B..0x3F */
    JfgJetpackTypeInfo *type_info;  /* 0x40 */
    u8 reserved_44[0x10];           /* 0x44..0x53 */
    JfgLightingState *light_state;  /* 0x54 */
    u8 reserved_58[0x04];           /* 0x58..0x5B */
    JfgJetpackAnimState *anim_state;/* 0x5C */
    u8 reserved_60[0x0C];           /* 0x60..0x6B */
    JfgJetpackModelInst **model_slots; /* 0x6C */
    u8 reserved_70[0x30];           /* 0x70..0x9F */
    u8 inactive_flag;               /* 0xA0 */
} JfgJetpackObj;
STATIC_ASSERT(offsetof(JfgJetpackObj, scale) == 0x08, "JfgJetpackObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, pos) == 0x0C, "JfgJetpackObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, cube_id) == 0x2E, "JfgJetpackObj.cube_id mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, model_idx) == 0x3A, "JfgJetpackObj.model_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgJetpackObj, type_info) == 0x40, "JfgJetpackObj.type_info mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, light_state) == 0x54, "JfgJetpackObj.light_state mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, anim_state) == 0x5C, "JfgJetpackObj.anim_state mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, model_slots) == 0x6C, "JfgJetpackObj.model_slots mismatch");
STATIC_ASSERT(offsetof(JfgJetpackObj, inactive_flag) == 0xA0, "JfgJetpackObj.inactive_flag mismatch");
#endif

/* 116-byte (0x74) pooled dynamic light instance. */
typedef struct JfgDynamicLight {
    u8 type;                        /* 0x00 */
    u8 falloff_mode;                /* 0x01 */
    u8 dirty_flags;                 /* 0x02 */
    u8 flags;                       /* 0x03 */
    u16 id;                         /* 0x04 */
    s16 joint_idx;                  /* 0x06 */
    Vec3f offset;                   /* 0x08..0x13 */
    JfgJetpackObj *parent_obj;      /* 0x14 */
    Vec3f pos;                      /* 0x18..0x23 */
    f32 radius;                     /* 0x24 */
    f32 y_range;                    /* 0x28 */
    f32 base_radius;                /* 0x2C */
    f32 radius_sq;                  /* 0x30 */
    f32 inv_radius;                 /* 0x34 */
    f32 y_min;                      /* 0x38 */
    f32 y_max;                      /* 0x3C */
    u8 r;                           /* 0x40 */
    u8 g;                           /* 0x41 */
    u8 b;                           /* 0x42 */
    u8 intensity;                   /* 0x43 */
    f32 intensity_f;                /* 0x44 */
    JfgLightColourCycle colour_cycle; /* 0x48..0x57 */
    s16 rot_x;                      /* 0x58 */
    s16 rot_y;                      /* 0x5A */
    s16 rot_vel_x;                  /* 0x5C */
    s16 rot_vel_y;                  /* 0x5E */
    Vec3f dir;                      /* 0x60..0x6B */
    OpaquePtr track_light;          /* 0x6C */
    s32 *light_table;               /* 0x70 */
} JfgDynamicLight;
STATIC_ASSERT(offsetof(JfgDynamicLight, joint_idx) == 0x06, "JfgDynamicLight.joint_idx mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, offset) == 0x08, "JfgDynamicLight.offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDynamicLight, parent_obj) == 0x14, "JfgDynamicLight.parent_obj mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, pos) == 0x18, "JfgDynamicLight.pos mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, radius) == 0x24, "JfgDynamicLight.radius mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, inv_radius) == 0x34, "JfgDynamicLight.inv_radius mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, r) == 0x40, "JfgDynamicLight.r mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, intensity_f) == 0x44, "JfgDynamicLight.intensity_f mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, colour_cycle) == 0x48, "JfgDynamicLight.colour_cycle mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, rot_x) == 0x58, "JfgDynamicLight.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, dir) == 0x60, "JfgDynamicLight.dir mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, track_light) == 0x6C, "JfgDynamicLight.track_light mismatch");
STATIC_ASSERT(offsetof(JfgDynamicLight, light_table) == 0x70, "JfgDynamicLight.light_table mismatch");
STATIC_ASSERT(sizeof(JfgDynamicLight) == 0x74, "JfgDynamicLight must be 116 bytes");
#endif

/* 32-byte level romdef dynamic light placement descriptor. */
typedef struct JfgRomdefLightDesc {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    u8 type_and_falloff;            /* 0x0A */
    u8 flags_0B;                    /* 0x0B */
    u8 r;                           /* 0x0C */
    u8 g;                           /* 0x0D */
    u8 b;                           /* 0x0E */
    u8 intensity;                   /* 0x0F */
    s16 radius;                     /* 0x10 */
    s16 cylinder_height;            /* 0x12 */
    u8 reserved_14[0x02];           /* 0x14..0x15 */
    s16 rot_x;                      /* 0x16 */
    s16 rot_y;                      /* 0x18 */
    s16 rot_vel_x;                  /* 0x1A */
    s16 rot_vel_y;                  /* 0x1C */
    u8 cycle_slot;                  /* 0x1E */
    u8 inactive_mask;               /* 0x1F */
} JfgRomdefLightDesc;
STATIC_ASSERT(sizeof(JfgRomdefLightDesc) == 0x20, "JfgRomdefLightDesc must be 32 bytes");

/* 24-byte object-attached dynamic light descriptor. */
typedef struct JfgObjectLightDesc {
    u8 type;                        /* 0x00 */
    u8 falloff_mode;                /* 0x01 */
    u8 flags;                       /* 0x02 */
    s8 joint_idx;                   /* 0x03 */
    u16 id;                         /* 0x04 */
    s16 offset_x;                   /* 0x06 */
    s16 offset_y;                   /* 0x08 */
    s16 offset_z;                   /* 0x0A */
    u16 radius;                     /* 0x0C */
    u16 cylinder_height;            /* 0x0E */
    u8 r;                           /* 0x10 */
    u8 g;                           /* 0x11 */
    u8 b;                           /* 0x12 */
    u8 intensity;                   /* 0x13 */
    s16 colour_cycle_id;            /* 0x14 */
    u8 rot_x_hi;                    /* 0x16 */
    u8 rot_y_hi;                    /* 0x17 */
} JfgObjectLightDesc;
STATIC_ASSERT(sizeof(JfgObjectLightDesc) == 0x18, "JfgObjectLightDesc must be 24 bytes");

/* Level header slice for dynamic light colour cycles & ambient bounds. */
typedef struct JfgLightLevelHeader {
    u8 reserved_00[0x92];           /* 0x00..0x91 */
    s16 light_cycle_ids[7];         /* 0x92..0x9F */
    u8 reserved_A0[0x3B];           /* 0xA0..0xDA */
    u8 light_max;                   /* 0xDB */
    u8 light_min;                   /* 0xDC */
    u8 reserved_DD[0x02];           /* 0xDD..0xDE */
    u8 use_level_light;             /* 0xDF */
} JfgLightLevelHeader;
STATIC_ASSERT(offsetof(JfgLightLevelHeader, light_cycle_ids) == 0x92, "JfgLightLevelHeader.light_cycle_ids mismatch");
STATIC_ASSERT(offsetof(JfgLightLevelHeader, light_max) == 0xDB, "JfgLightLevelHeader.light_max mismatch");
STATIC_ASSERT(offsetof(JfgLightLevelHeader, light_min) == 0xDC, "JfgLightLevelHeader.light_min mismatch");
STATIC_ASSERT(offsetof(JfgLightLevelHeader, use_level_light) == 0xDF, "JfgLightLevelHeader.use_level_light mismatch");

/* Zero-cast ABI adapters for wave4a_player_b09. */
static inline f32 jfgBitsToF32(u32 bits) {
    f32 out = 0.0f;

    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline u32 jfgGetXZCompareMask(
    JfgTrackBounds *bounds,
    s16 min_x,
    s16 min_z,
    s16 max_x,
    s32 max_z
) {
    /* TODO: game_api.h declares getXZCompareMask as returning f32 instead of u32 bitmask. */
    f32 raw = getXZCompareMask(bounds, min_x, min_z, max_x, max_z);
    u32 mask = 0U;

    memcpy(&mask, &raw, sizeof(mask));
    return mask;
}

static inline const f32 *jfgSurfaceBlendTable(void) {
    const void *raw = &gEngineDataVar_92;
    return raw;
}

static inline Mtx44 *jfgAnimMtxSlot(JfgJetpackAnimState *anim_state, u32 byte_offset) {
    BytePtr base = (BytePtr)(void *)anim_state;
    void *slot_raw = base + ((u32)anim_state->mtx_idx << 6) + byte_offset;
    return slot_raw;
}

static inline JfgDynamicLight **jfgLightPtrTable(void) {
    return (JfgDynamicLight **)(uintptr_t)(u32)gEngineDataVar_96;
}

static inline void jfgSetLightPtrTable(OpaquePtr ptr) {
    gEngineDataVar_96 = (s32)(intptr_t)ptr;
}

static inline JfgDynamicLight *jfgLightPoolBase(void) {
    return (JfgDynamicLight *)(uintptr_t)(u32)gEngineDataVar_97;
}

static inline void jfgSetLightPoolBase(OpaquePtr ptr) {
    gEngineDataVar_97 = (s32)(intptr_t)ptr;
}

static inline void jfgSetLightAuxBuffer(OpaquePtr ptr) {
    gEngineDataVar_98 = (s32)(intptr_t)ptr;
}

static inline s32 *jfgLightTablePool(void) {
    return (s32 *)(uintptr_t)(u32)gEngineStateVar_151;
}

static inline void jfgSetLightTablePool(OpaquePtr ptr) {
    gEngineStateVar_151 = (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgLightPoolByteOffset(OpaquePtr base_ptr, s32 byte_offset) {
    BytePtr bytes = base_ptr;
    return bytes + byte_offset;
}

static inline s32 *jfgLightTableSlot(OpaquePtr table_base, s32 slot_idx) {
    BytePtr bytes = table_base;
    void *slot_raw = bytes + JFG_LIGHT_TABLE_STRIDE + (slot_idx * JFG_LIGHT_TABLE_STRIDE);
    return slot_raw;
}

static inline JfgLightLevelHeader *jfgGetLightLevelHeader(void) {
    void *raw = levelGetLevel();
    return raw;
}

static inline JfgDynamicLight *jfgLightFromWord(s32 word_addr) {
    return (JfgDynamicLight *)(uintptr_t)(u32)word_addr;
}

static inline JfgJetpackObj *jfgObjFromWord(s32 word_addr) {
    return (JfgJetpackObj *)(uintptr_t)(u32)word_addr;
}

static inline u16 *jfgFramebufferFromWord(s32 buf_addr) {
    return (u16 *)(uintptr_t)(u32)buf_addr;
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B09_H */
