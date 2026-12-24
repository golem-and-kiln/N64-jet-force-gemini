#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B30_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B30_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_9_helpers.c and
 * src/game/modules/ai/mod_ai_9_ops.c (batch wave7_mods_ai_b30).
 */

/* AI navigation region & line-crossing constants. */
#define JFG_AI_REGION_STRIDE            44
#define JFG_AI_REGION_MIN_VERTICES      3U
#define JFG_AI_REGION_EDGE_NONE         0xFFU
#define JFG_AI_REGION_NO_SKIP_EDGE      (-1)

/* Clone shadow constants. */
#define JFG_CLONE_SHADOW_TEX_WIDTH      0x40U
#define JFG_CLONE_SHADOW_TEX_HEIGHT     0x40U
#define JFG_CLONE_SHADOW_TEX_FORMAT     5U
#define JFG_CLONE_SHADOW_TEX_HDR_PAD    0x20
#define JFG_CLONE_SHADOW_TEX_SCALE_Q    0x1000
#define JFG_CLONE_SHADOW_FLAG_ENABLED   0x20U
#define JFG_CLONE_SHADOW_GFX_FLAGS      0x400
#define JFG_CLONE_SHADOW_GFX_ALPHA      0x0B
#define JFG_CLONE_SHADOW_TASK_PENDING   2
#define JFG_CLONE_SHADOW_RCP_TASK_TYPE  3
#define JFG_CLONE_SHADOW_MAX_SLOTS      16

#define JFG_CLONE_SIZE_MODE_RADIUS      0U
#define JFG_CLONE_SIZE_MODE_SPHERES     1U
#define JFG_CLONE_SIZE_MODE_FIXED       2U

#define JFG_CLONE_BOUNDS_INIT_MIN       32000.0f
#define JFG_CLONE_BOUNDS_INIT_MAX       (-32000.0f)
#define JFG_CLONE_BOUNDS_PAD            10.0f
#define JFG_CLONE_DIAM_PCT_TOLERANCE    5.0f
#define JFG_CLONE_TEX_WORLD_SIZE        64.0f

/* 4-byte 2D polygon vertex used by AI navigation regions. */
typedef struct JfgAiRegionVertex {
    s16 x;                      /* 0x00 */
    s16 z;                      /* 0x02 */
} JfgAiRegionVertex;

STATIC_ASSERT(sizeof(JfgAiRegionVertex) == 4, "JfgAiRegionVertex must be 4 bytes");

/* 44-byte AI navigation polygon region record (stride 0x2C). */
typedef struct Wave7ModsAiJfgAiRegion {
    JfgAiRegionVertex *verts;   /* 0x00 */
    u32 vert_count;             /* 0x04 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_08[0x10];       /* 0x08..0x17 */
#else
    u8 reserved_08[0x0C];
#endif
    OpaquePtr root_bsp;         /* 0x18 */
    OpaquePtr edges;            /* 0x1C */
    u8 reserved_20[0x0C];       /* 0x20..0x2B */
} Wave7ModsAiJfgAiRegion;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave7ModsAiJfgAiRegion) == 0x2C, "JfgAiRegion must be 44 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiRegion, vert_count) == 0x04, "JfgAiRegion.vert_count mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiRegion, root_bsp) == 0x18, "JfgAiRegion.root_bsp mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiRegion, edges) == 0x1C, "JfgAiRegion.edges mismatch");
#endif

/* Region crossing query output filled by DoesLineCrossRegion. */
typedef struct JfgAiRegionCrossInfo {
    s16 hit_x;                  /* 0x00 */
    s16 hit_z;                  /* 0x02 */
    u8 edge_idx;                /* 0x04 */
    u8 adj_edge_a;              /* 0x05 */
    u8 adj_edge_b;              /* 0x06 */
    u8 region_idx;              /* 0x07 */
    s8 extra_flag;              /* 0x08 */
    u8 reserved_09;             /* 0x09 */
} JfgAiRegionCrossInfo;

STATIC_ASSERT(offsetof(JfgAiRegionCrossInfo, hit_z) == 0x02, "JfgAiRegionCrossInfo.hit_z mismatch");
STATIC_ASSERT(offsetof(JfgAiRegionCrossInfo, edge_idx) == 0x04, "JfgAiRegionCrossInfo.edge_idx mismatch");
STATIC_ASSERT(offsetof(JfgAiRegionCrossInfo, adj_edge_a) == 0x05, "JfgAiRegionCrossInfo.adj_edge_a mismatch");
STATIC_ASSERT(offsetof(JfgAiRegionCrossInfo, adj_edge_b) == 0x06, "JfgAiRegionCrossInfo.adj_edge_b mismatch");
STATIC_ASSERT(offsetof(JfgAiRegionCrossInfo, region_idx) == 0x07, "JfgAiRegionCrossInfo.region_idx mismatch");
STATIC_ASSERT(offsetof(JfgAiRegionCrossInfo, extra_flag) == 0x08, "JfgAiRegionCrossInfo.extra_flag mismatch");

/* 32-byte shadow texture header placed at tex_buf_20 - 0x20. */
typedef struct JfgShadowTexHeader {
    u8 width_00;                /* 0x00 */
    u8 height_01;               /* 0x01 */
    u8 format_02;               /* 0x02 */
    u8 tex_flags_03;                /* 0x03 */
    u8 mipmap_count_04;                /* 0x04 */
    u8 tex_param_05;                /* 0x05 */
    s16 flags_06;               /* 0x06 */
    s16 ref_count;               /* 0x08 */
    s16 tile_words_0A;               /* 0x0A */
    u32 palette_addr_0C;        /* 0x0C */
    s16 anim_timer_10;               /* 0x10 */
    s16 frame_count;               /* 0x12 */
    s16 frame_step;               /* 0x14 */
    s16 frame_size_16;               /* 0x16 */
    u8 loop_flag;                /* 0x18 */
    u8 is_compressed;                /* 0x19 */
    u8 palette_fmt_1A;                /* 0x1A */
    u8 tex_param_1B;                /* 0x1B */
    u8 clamp_s_mode;                /* 0x1C */
    u8 mask_s_1D;                /* 0x1D */
    u8 clamp_t_mode;                /* 0x1E */
    u8 mask_t_1F;                /* 0x1F */
} JfgShadowTexHeader;

STATIC_ASSERT(sizeof(JfgShadowTexHeader) == 0x20, "JfgShadowTexHeader must be 32 bytes");
STATIC_ASSERT(offsetof(JfgShadowTexHeader, palette_addr_0C) == 0x0C, "JfgShadowTexHeader.palette_addr_0C mismatch");
STATIC_ASSERT(offsetof(JfgShadowTexHeader, frame_size_16) == 0x16, "JfgShadowTexHeader.frame_size_16 mismatch");
STATIC_ASSERT(offsetof(JfgShadowTexHeader, clamp_t_mode) == 0x1E, "JfgShadowTexHeader.clamp_t_mode mismatch");

/* 32-byte scene directional light entry inside JfgCloneLightList. */
typedef struct JfgCloneSceneLight {
    Vec3f dir;                  /* 0x00..0x0B */
    u8 reserved_0C[0x09];       /* 0x0C..0x14 */
    u8 intensity_15;            /* 0x15 */
    u8 reserved_16[0x0A];       /* 0x16..0x1F */
} JfgCloneSceneLight;

STATIC_ASSERT(sizeof(JfgCloneSceneLight) == 0x20, "JfgCloneSceneLight must be 32 bytes");
STATIC_ASSERT(offsetof(JfgCloneSceneLight, intensity_15) == 0x15, "JfgCloneSceneLight.intensity_15 mismatch");

/* Per-object active lights list at owner->light_list_54. */
typedef struct JfgCloneLightList {
    u8 reserved_00[0x0E];       /* 0x00..0x0D */
    s16 light_count_0E;         /* 0x0E */
    u8 reserved_10[0x20];       /* 0x10..0x2F */
    JfgCloneSceneLight lights_30[1]; /* 0x30 */
} JfgCloneLightList;

STATIC_ASSERT(offsetof(JfgCloneLightList, light_count_0E) == 0x0E, "JfgCloneLightList.light_count_0E mismatch");
STATIC_ASSERT(offsetof(JfgCloneLightList, lights_30) == 0x30, "JfgCloneLightList.lights_30 mismatch");

/* 72-byte light projection slot in gMod004_clonesetupshadow_bss_1..3. */
typedef struct JfgCloneShadowSlot {
    Mtx44 mtx;                  /* 0x00..0x3F */
    JfgCloneSceneLight *light_40; /* 0x40 */
    s32 intensity_44;           /* 0x44 */
} JfgCloneShadowSlot;

STATIC_ASSERT(offsetof(JfgCloneShadowSlot, light_40) == 0x40, "JfgCloneShadowSlot.light_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgCloneShadowSlot) == 0x48, "JfgCloneShadowSlot must be 72 bytes");
STATIC_ASSERT(offsetof(JfgCloneShadowSlot, intensity_44) == 0x44, "JfgCloneShadowSlot.intensity_44 mismatch");
#endif

/* 12-byte bounding sphere entry in model_data->spheres_38. */
typedef struct JfgCloneSphereBound {
    f32 pad_00;               /* 0x00 */
    f32 pad_04;               /* 0x04 */
    f32 radius_08;              /* 0x08 */
} JfgCloneSphereBound;

STATIC_ASSERT(sizeof(JfgCloneSphereBound) == 0x0C, "JfgCloneSphereBound must be 12 bytes");
STATIC_ASSERT(offsetof(JfgCloneSphereBound, radius_08) == 0x08, "JfgCloneSphereBound.radius_08 mismatch");

/* Model geometry definition slice at model_inst->model_data_00. */
typedef struct JfgCloneModelData {
    u8 reserved_00[0x2F];       /* 0x00..0x2E */
    u8 sphere_count_2F;         /* 0x2F */
    u8 reserved_30[0x08];       /* 0x30..0x37 */
    JfgCloneSphereBound *spheres_38; /* 0x38 */
} JfgCloneModelData;

STATIC_ASSERT(offsetof(JfgCloneModelData, sphere_count_2F) == 0x2F, "JfgCloneModelData.sphere_count_2F mismatch");
STATIC_ASSERT(offsetof(JfgCloneModelData, spheres_38) == 0x38, "JfgCloneModelData.spheres_38 mismatch");

/* Model instance slice in owner->model_insts_6C[]. */
typedef struct JfgCloneModelInst {
    JfgCloneModelData *model_data_00; /* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 skip_shadow_0A;          /* 0x0A */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_0B[0x65];       /* 0x0B..0x6F */
#else
    u8 reserved_0B[0x61];
#endif
    Vec3f *sphere_centers_70;   /* 0x70 */
} JfgCloneModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneModelInst, skip_shadow_0A) == 0x0A, "JfgCloneModelInst.skip_shadow_0A mismatch");
STATIC_ASSERT(offsetof(JfgCloneModelInst, sphere_centers_70) == 0x70, "JfgCloneModelInst.sphere_centers_70 mismatch");
#endif

/* Clone shadow instance pointed to by owner->shadow_link_50->shadow_1C. */
typedef struct JfgCloneShadow {
    f32 scale_00;               /* 0x00 */
    JfgShadowTexHeader *tex_header_04; /* 0x04 */
    s16 rot_x_08;               /* 0x08 */
    s16 rot_y_0A;               /* 0x0A */
    u8 flags_0C;                /* 0x0C */
    u8 max_lights_0D;           /* 0x0D */
    u8 shadow_layer_0E;                /* 0x0E */
    u8 active_flag_0F;                /* 0x0F */
    u8 reserved_10[0x10];       /* 0x10..0x1F */
    OpaquePtr tex_buf_20;       /* 0x20 */
    OpaquePtr alloc_24;         /* 0x24 */
    OpaquePtr dl_buf_28;        /* 0x28 */
    OpaquePtr mtx_buf_2C;       /* 0x2C */
    OpaquePtr dl_end_30;        /* 0x30 */
    OpaquePtr extra_alloc_34;   /* 0x34 */
    OpaquePtr extra_ptrs_38[10]; /* 0x38..0x5F */
    JfgCloneModelInst *model_inst_60; /* 0x60 */
    JfgCloneModelInst *shadow_model_inst_64; /* 0x64 */
    BytePtr gfx_model_68;       /* 0x68 */
    Mtx44 shadow_mtx_6C;        /* 0x6C..0xAB */
    f32 fixed_scale_AC;         /* 0xAC */
    f32 cached_diam_B0;         /* 0xB0 */
    s16 yaw_B4;                 /* 0xB4 */
    s16 pitch_B6;               /* 0xB6 */
    u8 extra_count_B8;          /* 0xB8 */
    s8 task_state_B9;           /* 0xB9 */
    u8 size_mode_BA;            /* 0xBA */
    u8 reserved_BB;             /* 0xBB */
} JfgCloneShadow;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadow, flags_0C) == 0x0C, "JfgCloneShadow.flags_0C mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, max_lights_0D) == 0x0D, "JfgCloneShadow.max_lights_0D mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, tex_buf_20) == 0x20, "JfgCloneShadow.tex_buf_20 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, dl_end_30) == 0x30, "JfgCloneShadow.dl_end_30 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, model_inst_60) == 0x60, "JfgCloneShadow.model_inst_60 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, shadow_mtx_6C) == 0x6C, "JfgCloneShadow.shadow_mtx_6C mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, fixed_scale_AC) == 0xAC, "JfgCloneShadow.fixed_scale_AC mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, cached_diam_B0) == 0xB0, "JfgCloneShadow.cached_diam_B0 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, yaw_B4) == 0xB4, "JfgCloneShadow.yaw_B4 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, extra_count_B8) == 0xB8, "JfgCloneShadow.extra_count_B8 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, task_state_B9) == 0xB9, "JfgCloneShadow.task_state_B9 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadow, size_mode_BA) == 0xBA, "JfgCloneShadow.size_mode_BA mismatch");
#endif

/* Clone shadow descriptor link at owner->shadow_link_50. */
typedef struct JfgCloneShadowLink {
    f32 scale_00;               /* 0x00 */
    u8 reserved_04[0x08];       /* 0x04..0x0B */
    u8 flags_0C;                /* 0x0C */
    u8 max_lights_0D;           /* 0x0D */
    u8 shadow_layer_0E;                /* 0x0E */
    u8 reserved_0F[0x0D];       /* 0x0F..0x1B */
    JfgCloneShadow *shadow_1C;  /* 0x1C */
} JfgCloneShadowLink;

STATIC_ASSERT(offsetof(JfgCloneShadowLink, flags_0C) == 0x0C, "JfgCloneShadowLink.flags_0C mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowLink, shadow_1C) == 0x1C, "JfgCloneShadowLink.shadow_1C mismatch");
#endif

/* Object definition slice at owner->obj_def_40. */
typedef struct JfgCloneOwnerDef {
    u8 reserved_00[0x5C];       /* 0x00..0x5B */
    f32 shadow_radius_5C;       /* 0x5C */
    s8 shadow_model_idx_60;     /* 0x60 */
} JfgCloneOwnerDef;

STATIC_ASSERT(offsetof(JfgCloneOwnerDef, shadow_radius_5C) == 0x5C, "JfgCloneOwnerDef.shadow_radius_5C mismatch");
STATIC_ASSERT(offsetof(JfgCloneOwnerDef, shadow_model_idx_60) == 0x60, "JfgCloneOwnerDef.shadow_model_idx_60 mismatch");

/* Object instance passed to cloneSetupShadow / cloneShadowCreate. */
typedef struct JfgCloneOwnerObj {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 scale_08;               /* 0x08 */
    Vec3f pos_0C;               /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 model_idx_3A;            /* 0x3A */
    u8 reserved_3B[0x05];       /* 0x3B..0x3F */
    JfgCloneOwnerDef *obj_def_40; /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x0C];       /* 0x44..0x4F */
#else
    u8 reserved_48[0x08];
#endif
    JfgCloneShadowLink *shadow_link_50; /* 0x50 */
    JfgCloneLightList *light_list_54; /* 0x54 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_58[0x14];       /* 0x58..0x6B */
#else
    u8 reserved_60[0x0C];
#endif
    JfgCloneModelInst **model_insts_6C; /* 0x6C */
} JfgCloneOwnerObj;

STATIC_ASSERT(offsetof(JfgCloneOwnerObj, scale_08) == 0x08, "JfgCloneOwnerObj.scale_08 mismatch");
STATIC_ASSERT(offsetof(JfgCloneOwnerObj, pos_0C) == 0x0C, "JfgCloneOwnerObj.pos_0C mismatch");
STATIC_ASSERT(offsetof(JfgCloneOwnerObj, model_idx_3A) == 0x3A, "JfgCloneOwnerObj.model_idx_3A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneOwnerObj, obj_def_40) == 0x40, "JfgCloneOwnerObj.obj_def_40 mismatch");
STATIC_ASSERT(offsetof(JfgCloneOwnerObj, shadow_link_50) == 0x50, "JfgCloneOwnerObj.shadow_link_50 mismatch");
STATIC_ASSERT(offsetof(JfgCloneOwnerObj, light_list_54) == 0x54, "JfgCloneOwnerObj.light_list_54 mismatch");
STATIC_ASSERT(offsetof(JfgCloneOwnerObj, model_insts_6C) == 0x6C, "JfgCloneOwnerObj.model_insts_6C mismatch");
#endif

/* Active level lighting descriptor returned by levelGetLevel(). */
typedef struct JfgShadowLevelInfo {
    u8 reserved_00[0xD4];       /* 0x00..0xD3 */
    s16 default_light_yaw_D4;   /* 0xD4 */
    s16 default_light_pitch_D6; /* 0xD6 */
    u8 reserved_D8[0x06];       /* 0xD8..0xDD */
    u8 ambient_level_DE;        /* 0xDE */
} JfgShadowLevelInfo;

STATIC_ASSERT(offsetof(JfgShadowLevelInfo, default_light_yaw_D4) == 0xD4, "JfgShadowLevelInfo.default_light_yaw_D4 mismatch");
STATIC_ASSERT(offsetof(JfgShadowLevelInfo, default_light_pitch_D6) == 0xD6, "JfgShadowLevelInfo.default_light_pitch_D6 mismatch");
STATIC_ASSERT(offsetof(JfgShadowLevelInfo, ambient_level_DE) == 0xDE, "JfgShadowLevelInfo.ambient_level_DE mismatch");

/* Zero-cast ABI helpers for region operations. */
static inline Wave7ModsAiJfgAiRegion *jfgGetRegionPtr(s32 region_idx) {
    return (Wave7ModsAiJfgAiRegion *)(uintptr_t)(u32)GetRegion(region_idx);
}

static inline Wave7ModsAiJfgAiRegion *jfgRegionFromAddr(u32 region_addr) {
    return (Wave7ModsAiJfgAiRegion *)(uintptr_t)region_addr;
}

static inline u32 jfgGetRegionAddrByIdx(s32 region_idx) {
    return (u32)gMod003_squadstidyeventlist_data_6 + (u32)(region_idx * JFG_AI_REGION_STRIDE);
}

/* TODO: jfg_overlay_globals.h types bss_35 and bss_36 as s32 instead of OpaquePtr. */
static inline void jfgSetRegionQueryRoots(OpaquePtr root_bsp, OpaquePtr edges) {
    gMod003_squadstidyeventlist_bss_35 = (s32)(uintptr_t)root_bsp;
    gMod003_squadstidyeventlist_bss_36 = (s32)(uintptr_t)edges;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_52 as s32 instead of u8. */
static inline u8 jfgReadHitRegionIdx(void) {
    return (u8)gMod003_squadstidyeventlist_bss_52;
}

/* TODO: game_api.h types DoesLineCrossRegionIdx as (s32, s32, s32, f32, f32, u8)
 * instead of (f32, f32, f32, f32, s32, OpaquePtr, s32, u8). */
static inline f32 jfgS32BitsToF32(s32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 jfgF32BitsToS32(f32 val) {
    s32 out = 0;
    memcpy(&out, &val, sizeof(out));
    return out;
}

static inline OpaquePtr jfgF32BitsToOpaque(f32 val) {
    u32 bits = 0U;
    memcpy(&bits, &val, sizeof(bits));
    return (OpaquePtr)(uintptr_t)bits;
}

/* Zero-cast ABI helpers for clone shadow operations. */
static inline JfgShadowTexHeader *jfgGetShadowTexHeader(JfgCloneShadow *shadow) {
    u8 *tex_bytes = shadow->tex_buf_20;
    void *hdr_raw = tex_bytes - JFG_CLONE_SHADOW_TEX_HDR_PAD;
    return hdr_raw;
}

static inline u32 jfgGetCloneShadowPaletteAddr(void) {
    return (u32)(uintptr_t)&gMod004_clonesetupshadow_data_1;
}

/* TODO: jfg_overlay_globals.h types gMod004_clonesetupshadow_data_5 as s32 instead of s8. */
static inline s8 jfgGetCloneTaskCount(void) {
    return (s8)gMod004_clonesetupshadow_data_5;
}

static inline void jfgSetCloneTaskCount(s8 count) {
    gMod004_clonesetupshadow_data_5 = (s32)count;
}

/* TODO: jfg_overlay_globals.h types gMod004_clonesetupshadow_bss_4 as s32 instead of JfgCloneShadow*[]. */
static inline JfgCloneShadow **jfgGetCloneTaskQueue(void) {
    void *raw = &gMod004_clonesetupshadow_bss_4;
    return raw;
}

/* TODO: jfg_overlay_globals.h types gMod004_clonesetupshadow_bss_1..3 as s32 instead of JfgCloneShadowSlot[4]. */
static inline JfgCloneShadowSlot *jfgGetCloneShadowSlots(void) {
    void *raw = &gMod004_clonesetupshadow_bss_1;
    return raw;
}

static inline s32 jfgOpaqueToWord(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline JfgShadowLevelInfo *jfgGetShadowLevelInfo(void) {
    void *raw = levelGetLevel();
    return raw;
}

static inline void jfgCloneShadowStep1(
    JfgCloneOwnerObj *owner,
    JfgCloneShadowSlot **slot_ptrs,
    s32 slot_count
) {
    void *owner_raw = owner;
    void *ptrs_raw = slot_ptrs;
    BytePtr *ptrs_bp = ptrs_raw;

    clonesetupshadow_step_1(owner_raw, ptrs_bp, slot_count);
}

static inline void jfgCloneShadowStep2(s16 *angles, s32 intensity, JfgCloneShadowSlot *slot) {
    clonesetupshadow_step_2(angles, intensity, &slot->mtx.m[0][0]);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B30_H */
