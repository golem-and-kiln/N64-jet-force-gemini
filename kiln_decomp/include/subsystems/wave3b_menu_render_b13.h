#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B13_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B13_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed particle-batch, display-list, and object-lighting structures and
 * zero-cast ABI adapters for src/game/render/particles_ops.c and
 * src/game/render/rdp_state.c (batch wave3b_menu_render_b13).
 */

/* Particle renderer constants and F3DJFG display-list opcodes. */
#define JFG_PART_KSEG0_BIT            0x80000000U
#define JFG_PART_DL_OP_VTX            0x04000000U
#define JFG_PART_DL_OP_TRI            0x05000000U
#define JFG_PART_DL_OP_RDPPIPESYNC    0xE7000000U
#define JFG_PART_DL_OP_SETPRIMCOLOR   0xFA000000U
#define JFG_PART_TEX_FMT_MODE         0x12
#define JFG_PART_TEX_FMT_20           0x20U
#define JFG_PART_TEX_FMT_40           0x40U
#define JFG_PART_KIND_INACTIVE        0x80
#define JFG_PART_VTX_BATCH_LIMIT      0x18
#define JFG_PART_ALPHA_DEFAULT        0xFF
#define JFG_PART_FLAG_MODULATE_RGB    0x800
#define JFG_PART_ROT_MODE_Z_X         1
#define JFG_PART_ROT_MODE_Y_X         2
#define JFG_PART_ROT_MODE_X           4
#define JFG_PART_Q16_SCALE            65536.0f

/* Lighting constants. */
#define JFG_LIGHT_MODE_DIRECTIONAL    0
#define JFG_LIGHT_MODE_UNLIT          1
#define JFG_LIGHT_DEFAULT_STATE_SIZE  0x90
#define JFG_LIGHT_UNLIT_STATE_SIZE    8
#define JFG_LIGHT_GLOW_FLAGS          0x41U
#define JFG_LIGHT_GLOW_SPRITE_ID      0x61
#define JFG_LIGHT_TABLE_LEN           0x80
#define JFG_LIGHT_NORMAL_SCALE        127.0f
#define JFG_LIGHT_RGB_FULL_MASK       0xFFFFFFFFU
#define JFG_LIGHT_BYTE_MAX            0xFFU

/* 4-byte 2D vertex offset pair used as particle template geometry. */
typedef struct JfgPartVec2s {
    s16 x;
    s16 y;
} JfgPartVec2s;
STATIC_ASSERT(sizeof(JfgPartVec2s) == 4, "JfgPartVec2s must be 4 bytes");

/* 10-byte transformed particle / lit model vertex. */
typedef struct JfgPartVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgPartVertex;
STATIC_ASSERT(sizeof(JfgPartVertex) == 10, "JfgPartVertex must be 10 bytes");

/* Texture header slice inspected for format byte (+0x00). */
typedef struct Wave3bMenuRenderJfgPartTexture {
    u8 format;
} Wave3bMenuRenderJfgPartTexture;

/* 120-byte (0x78) active particle item in a particle batch. */
typedef struct JfgPartItem {
    Vec3s rot;              /* 0x00..0x05 */
    u16 reserved_06;        /* 0x06..0x07 */
    f32 scale;              /* 0x08..0x0B */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x10];   /* 0x18..0x27 */
    f32 anim_frame;         /* 0x28..0x2B */
    s16 kind;               /* 0x2C..0x2D */
    u8 reserved_2E[0x1E];   /* 0x2E..0x4B */
    Wave3bMenuRenderJfgPartTexture *tex;    /* 0x4C..0x4F */
    s32 flags_50;           /* 0x50..0x53 */
    s32 rot_mode_flags;     /* 0x54..0x57 */
    u8 reserved_58[0x0C];   /* 0x58..0x63 */
    s16 alpha_packed;       /* 0x64..0x65 */
    u8 reserved_66[0x09];   /* 0x66..0x6E */
    u8 color_scale;         /* 0x6F */
    u8 reserved_70;         /* 0x70 */
    u8 r;                   /* 0x71 */
    u8 g;                   /* 0x72 */
    u8 b;                   /* 0x73 */
    u8 reserved_74[0x04];   /* 0x74..0x77 */
} JfgPartItem;

STATIC_ASSERT(offsetof(JfgPartItem, scale) == 0x08, "JfgPartItem.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, pos) == 0x0C, "JfgPartItem.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, anim_frame) == 0x28, "JfgPartItem.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, kind) == 0x2C, "JfgPartItem.kind offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartItem, tex) == 0x4C, "JfgPartItem.tex offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, flags_50) == 0x50, "JfgPartItem.flags_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, rot_mode_flags) == 0x54, "JfgPartItem.rot_mode_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, alpha_packed) == 0x64, "JfgPartItem.alpha_packed offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, color_scale) == 0x6F, "JfgPartItem.color_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPartItem, r) == 0x71, "JfgPartItem.r offset mismatch");
STATIC_ASSERT(sizeof(JfgPartItem) == 0x78, "JfgPartItem must be 120 bytes");
#endif

/* Particle batch descriptor passed to render_helper_27. */
typedef struct JfgPartBatchCtx {
    u32 reserved_00;        /* 0x00 */
    s32 verts_per_item;     /* 0x04 */
    s32 tris_per_item;      /* 0x08 */
    JfgPartVec2s *template_verts; /* 0x0C */
    u32 reserved_10;        /* 0x10 */
    JfgPartItem *items;     /* 0x14 */
    s32 num_items;          /* 0x18 */
    s32 active_count;       /* 0x1C */
    u32 reserved_20[3];     /* 0x20..0x2B */
    s32 dl_mode_40;         /* 0x2C */
    s32 dl_mode_20;         /* 0x30 */
    s32 dl_mode_other;      /* 0x34 */
} JfgPartBatchCtx;

STATIC_ASSERT(offsetof(JfgPartBatchCtx, verts_per_item) == 0x04, "JfgPartBatchCtx.verts_per_item offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, tris_per_item) == 0x08, "JfgPartBatchCtx.tris_per_item offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartBatchCtx, template_verts) == 0x0C, "JfgPartBatchCtx.template_verts offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, items) == 0x14, "JfgPartBatchCtx.items offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, num_items) == 0x18, "JfgPartBatchCtx.num_items offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, active_count) == 0x1C, "JfgPartBatchCtx.active_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, dl_mode_40) == 0x2C, "JfgPartBatchCtx.dl_mode_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, dl_mode_20) == 0x30, "JfgPartBatchCtx.dl_mode_20 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartBatchCtx, dl_mode_other) == 0x34, "JfgPartBatchCtx.dl_mode_other offset mismatch");
#endif

/* 24-byte object light descriptor in JfgLightObjTypeInfo->light_descs. */
typedef struct JfgLightSourceDesc {
    u8 raw_bytes[0x18];
} JfgLightSourceDesc;
STATIC_ASSERT(sizeof(JfgLightSourceDesc) == 0x18, "JfgLightSourceDesc must be 24 bytes");

/* 32-byte lens-flare / camlight descriptor in JfgLightObjTypeInfo->flare_descs. */
typedef struct JfgLightFlareDesc {
    u8 flags;
    u8 size_byte;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    Vec3f offset;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 sprite_id;
    s16 vis_dist;
    s16 flash_dist;
    s8 joint_idx;
    u8 init_visible;
} JfgLightFlareDesc;
STATIC_ASSERT(sizeof(JfgLightFlareDesc) == 0x20, "JfgLightFlareDesc must be 32 bytes");
STATIC_ASSERT(offsetof(JfgLightFlareDesc, offset) == 0x08, "JfgLightFlareDesc.offset offset mismatch");
STATIC_ASSERT(offsetof(JfgLightFlareDesc, sprite_id) == 0x18, "JfgLightFlareDesc.sprite_id offset mismatch");
STATIC_ASSERT(offsetof(JfgLightFlareDesc, joint_idx) == 0x1E, "JfgLightFlareDesc.joint_idx offset mismatch");

/* Glowing light definition attached to obj->glow_desc (+0x3C). */
typedef struct JfgGlowLightDesc {
    u8 reserved_00[0x04];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 vis_dist;
    u8 flash_pct;
    u8 reserved_11[0x02];
    u8 size_byte;
} JfgGlowLightDesc;
STATIC_ASSERT(offsetof(JfgGlowLightDesc, pos_x) == 0x04, "JfgGlowLightDesc.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgGlowLightDesc, r) == 0x0A, "JfgGlowLightDesc.r offset mismatch");
STATIC_ASSERT(offsetof(JfgGlowLightDesc, vis_dist) == 0x0E, "JfgGlowLightDesc.vis_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgGlowLightDesc, flash_pct) == 0x10, "JfgGlowLightDesc.flash_pct offset mismatch");
STATIC_ASSERT(offsetof(JfgGlowLightDesc, size_byte) == 0x13, "JfgGlowLightDesc.size_byte offset mismatch");

/* Object type lighting metadata at obj->type_info (+0x40). */
typedef struct JfgLightObjTypeInfo {
    u8 reserved_00[0x1E];
    s8 light_mode;                  /* 0x1E */
    u8 reserved_1F[0x06];
    s8 num_lights;                  /* 0x25 */
    u8 num_flares;                  /* 0x26 */
    u8 reserved_27[0x21];
    JfgLightSourceDesc *light_descs; /* 0x48 */
    JfgLightFlareDesc *flare_descs;  /* 0x4C */
    u8 reserved_50[0x40];
    f32 light_max_f;                /* 0x90 */
    f32 light_min_f;                /* 0x94 */
    u8 reserved_98[0x04];
    s16 light_pitch;                /* 0x9C */
    s16 light_yaw;                  /* 0x9E */
    s16 light_shift;                /* 0xA0 */
} JfgLightObjTypeInfo;

STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, light_mode) == 0x1E, "JfgLightObjTypeInfo.light_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, num_lights) == 0x25, "JfgLightObjTypeInfo.num_lights offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, num_flares) == 0x26, "JfgLightObjTypeInfo.num_flares offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, light_descs) == 0x48, "JfgLightObjTypeInfo.light_descs offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, flare_descs) == 0x4C, "JfgLightObjTypeInfo.flare_descs offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, light_max_f) == 0x90, "JfgLightObjTypeInfo.light_max_f offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, light_min_f) == 0x94, "JfgLightObjTypeInfo.light_min_f offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObjTypeInfo, light_pitch) == 0x9C, "JfgLightObjTypeInfo.light_pitch offset mismatch");
#endif

/* Level header slice containing global sun lighting parameters. */
typedef struct JfgLightLevel {
    u8 reserved_00[0xD4];
    s16 sun_yaw;                    /* 0xD4 */
    s16 sun_pitch;                  /* 0xD6 */
    u8 reserved_D8[0x03];
    u8 light_max;                   /* 0xDB */
    u8 light_min;                   /* 0xDC */
    u8 reserved_DD[0x02];
    u8 use_level_light;             /* 0xDF */
} JfgLightLevel;

STATIC_ASSERT(offsetof(JfgLightLevel, sun_yaw) == 0xD4, "JfgLightLevel.sun_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgLightLevel, sun_pitch) == 0xD6, "JfgLightLevel.sun_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgLightLevel, light_max) == 0xDB, "JfgLightLevel.light_max offset mismatch");
STATIC_ASSERT(offsetof(JfgLightLevel, light_min) == 0xDC, "JfgLightLevel.light_min offset mismatch");
STATIC_ASSERT(offsetof(JfgLightLevel, use_level_light) == 0xDF, "JfgLightLevel.use_level_light offset mismatch");

/* 32-byte active directional light source entry used during vertex lighting. */
typedef struct JfgObjLightSource {
    Vec3f dir;                      /* 0x00..0x0B */
    s32 dot_max;                    /* 0x0C */
    s32 intensity_scale;            /* 0x10 */
    u8 shift_val;                   /* 0x14 */
    u8 max_intensity;               /* 0x15 */
    u8 range_intensity;             /* 0x16 */
    u8 min_intensity;               /* 0x17 */
    const u8 *light_table;          /* 0x18 */
    s16 yaw;                        /* 0x1C */
    s16 pitch;                      /* 0x1E */
} JfgObjLightSource;

STATIC_ASSERT(offsetof(JfgObjLightSource, dot_max) == 0x0C, "JfgObjLightSource.dot_max offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightSource, intensity_scale) == 0x10, "JfgObjLightSource.intensity_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightSource, max_intensity) == 0x15, "JfgObjLightSource.max_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightSource, min_intensity) == 0x17, "JfgObjLightSource.min_intensity offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjLightSource, light_table) == 0x18, "JfgObjLightSource.light_table offset mismatch");
STATIC_ASSERT(sizeof(JfgObjLightSource) == 0x20, "JfgObjLightSource must be 32 bytes");
#endif

/* Per-object lighting runtime block attached at obj->light_state (+0x54). */
typedef struct JfgObjLightingState {
    f32 blend_scale;                /* 0x00 */
    u8 color_params[7];             /* 0x04..0x0A */
    u8 reserved_0B[3];              /* 0x0B..0x0D */
    s16 light_count;                /* 0x0E */
    JfgObjLightSource primary_light; /* 0x10 */
} JfgObjLightingState;

STATIC_ASSERT(offsetof(JfgObjLightingState, color_params) == 0x04, "JfgObjLightingState.color_params offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightingState, light_count) == 0x0E, "JfgObjLightingState.light_count offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightingState, primary_light) == 0x10, "JfgObjLightingState.primary_light offset mismatch");

/* Object slice used by lightSetupLightSources, lightSetupFlareSources, lightInitObjectLighting, lightAdjustGlowingLight. */
typedef struct JfgLightObj {
    u8 reserved_00[0x3C];
    JfgGlowLightDesc *glow_desc;    /* 0x3C */
    JfgLightObjTypeInfo *type_info; /* 0x40 */
    u8 reserved_44[0x10];
    OpaquePtr light_state;          /* 0x54 */
    u8 reserved_58[0x10];
    s32 *glow_handle;               /* 0x68 */
    u8 reserved_6C[0x08];
    OpaquePtr *light_handles;       /* 0x74 */
    s32 **flare_handles;            /* 0x78 */
} JfgLightObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightObj, glow_desc) == 0x3C, "JfgLightObj.glow_desc offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObj, type_info) == 0x40, "JfgLightObj.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObj, light_state) == 0x54, "JfgLightObj.light_state offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObj, glow_handle) == 0x68, "JfgLightObj.glow_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObj, light_handles) == 0x74, "JfgLightObj.light_handles offset mismatch");
STATIC_ASSERT(offsetof(JfgLightObj, flare_handles) == 0x78, "JfgLightObj.flare_handles offset mismatch");
#endif

/* 6-byte source normal + base RGB record in model vertex data. */
typedef struct JfgLightSrcVtx {
    s8 nx;
    s8 ny;
    s8 nz;
    u8 r;
    u8 g;
    u8 b;
} JfgLightSrcVtx;
STATIC_ASSERT(sizeof(JfgLightSrcVtx) == 6, "JfgLightSrcVtx must be 6 bytes");

/* Full-signature cross-module helpers whose game_api.h prototypes omit stack/register args. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);
void lightTwoLightsFull(s32 vtx_base_addr, s32 *stream_ptr, s32 joint_normals_addr, s32 num_joints, OpaquePtr light0_raw, OpaquePtr light1_raw, s32 src_vtx_base_addr);

/* Zero-cast ABI adapters for particles_ops.c and rdp_state.c. */
static inline void partEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 partPtrToKseg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_PART_KSEG0_BIT;
}

static inline u32 partWordToKseg0(s32 word) {
    return (u32)word + JFG_PART_KSEG0_BIT;
}

static inline JfgPartVertex *partCursorAsVerts(BytePtr cursor) {
    OpaquePtr raw = cursor;
    return raw;
}

static inline OpaquePtr lightAddObjLightAdapter(JfgLightObj *obj, JfgLightSourceDesc *desc) {
    return addObjectLight((s32)(intptr_t)obj, desc);
}

static inline s32 *lightAddFlareAdapter(JfgLightObj *obj, JfgLightFlareDesc *desc) {
    return camlightAdd((s32)(intptr_t)obj, desc);
}

static inline JfgLightLevel *lightGetLevelPtr(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline void lightSetPrimaryLight(JfgObjLightSource *light_src, s32 min_inten, s32 max_inten, s16 pitch, s16 yaw, s32 shift) {
    OpaquePtr raw = light_src;
    s32 *words = raw;
    lightSetObjectLight(words, min_inten, max_inten, pitch, yaw, shift);
}

static inline JfgPartVertex *lightVertsFromAddr(s32 addr_word) {
    return (JfgPartVertex *)(uintptr_t)(u32)addr_word;
}

static inline const JfgLightSrcVtx *lightSrcVtxAt(s32 base_addr, u32 offset_bytes) {
    return (const JfgLightSrcVtx *)(uintptr_t)((u32)base_addr + offset_bytes);
}

static inline const s8 *lightJointNormalsAt(s32 base_addr, s32 offset_bytes) {
    return (const s8 *)(uintptr_t)((u32)base_addr + (u32)offset_bytes);
}

static inline const u8 *lightStreamAsBytes(const s32 *stream_ptr) {
    const void *raw = stream_ptr;
    return raw;
}

static inline u32 lightReadBeU32(const u8 *p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3];
}

static inline u64 lightReadBeU64(const u8 *p) {
    return ((u64)p[0] << 56) | ((u64)p[1] << 48) | ((u64)p[2] << 40) | ((u64)p[3] << 32)
         | ((u64)p[4] << 24) | ((u64)p[5] << 16) | ((u64)p[6] << 8) | (u64)p[7];
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B13_H */
