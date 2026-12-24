#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B02_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/menu/mod_menu_2_helpers.c and
 * src/game/modules/menu/mod_menu_2_ops.c (batch wave6b_mods_menu_b02).
 */

/* KSEG0 -> Segment-0 address wrap mask (0x80xxxxxx + 0x80000000 == 0x00xxxxxx on N64). */
#define JFG_MAP_KSEG0_WRAP_BASE         0x80000000U

/* Screen dimensions and projection constants for the world/planet map. */
#define JFG_MAP_SCREEN_W                320
#define JFG_MAP_SCREEN_H                240
#define JFG_MAP_SCREEN_MAX_X            319
#define JFG_MAP_SCREEN_MAX_Y            239
#define JFG_MAP_SCREEN_HALF_W           160.0f
#define JFG_MAP_SCREEN_HALF_H           120.0f

/* Planet ring mesh geometry constants. */
#define JFG_MAP_RING_TRI_COUNT          23
#define JFG_MAP_RING_VTX_COUNT          24
#define JFG_MAP_RING_HEAD_TRI_COUNT     16
#define JFG_MAP_RING_ANGLE_STEP         0x0B21
#define JFG_MAP_RING_OUTER_RADIUS_PAD   3.0f
#define JFG_MAP_RING_RND_RANGE          0x20
#define JFG_MAP_TEX_COORD_SHIFT         5
#define JFG_MAP_TRI_CMD_OP              0x40
#define JFG_MAP_ALPHA_OPAQUE            0xFFU

/* Star-grid rectangle table size. */
#define JFG_MAP_STAR_RECT_COUNT         8

/* Character carousel input, cooldown, and yaw constants. */
#define JFG_MAP_JOY_PREV_CHAR           0x0002U
#define JFG_MAP_JOY_NEXT_CHAR           0x0001U
#define JFG_MAP_CHAR_SWITCH_COOLDOWN    7
#define JFG_MAP_CHAR_HALF_TURN          0x8000
#define JFG_MAP_CHAR_FULL_TURN          0x10000
#define JFG_MAP_CHAR_MIDPOINT_YAW       0x4001
#define JFG_MAP_CHAR_SWAP_TARGET_SLOT   3
#define JFG_MAP_LEVEL_ID_SHIFT          5
#define JFG_MAP_NODE_TERM               0xFFU
#define JFG_MAP_OBJ_LIGHTED_DEF         0x7F

/* Planet scale decay constants (1.0f - (timer * 0.5f) / 60.0f). */
#define JFG_MAP_SCALE_DECAY_NUM         0.5f
#define JFG_MAP_SCALE_DECAY_DEN         60.0f

/* Texture animation state constants. */
#define JFG_MAP_TEX_ANIM_FLAG           0x10000U
#define JFG_MAP_TEX_IDX_MASK            0xFFU
#define JFG_MAP_TEX_FRAME_SHIFT         8
#define JFG_MAP_TEX_FRAME_STEP          0x100

/* Fast3D / DKR microcode display-list commands for map rendering. */
#define JFG_MAP_DL_MTX                  0x01000040U
#define JFG_MAP_DL_VTX_BASE             0x040000F8U
#define JFG_MAP_DL_VTX_ALIGN_MASK       0x6U
#define JFG_MAP_DL_VTX_COUNT_MASK       0xC0U
#define JFG_MAP_DL_TRI_HEAD             0x05F10100U
#define JFG_MAP_DL_TRI_TAIL             0x05610070U
#define JFG_MAP_DL_SETOTHERMODE_H       0xBA001402U
#define JFG_MAP_DL_RDPPIPESYNC          0xE7000000U
#define JFG_MAP_DL_FILLRECT             0xF6000000U
#define JFG_MAP_DL_SETPRIMCOLOR         0xFA000000U
#define JFG_MAP_DL_SETCOMBINE           0xFCFFFFFFU
#define JFG_MAP_DL_COMBINE_FILL         0xFFFDF6FBU
#define JFG_MAP_STAR_RECT_COLOR         0x00FF0080U
#define JFG_MAP_RECT_COORD_MASK         0x3FFU
#define JFG_MAP_MTX_BYTE_SIZE           0x40U

/* Menu frame constants (mod_012_frontmenuframetrackdrawingon). */
#define JFG_MENUFRAME_SFX_CLEAR         0x172
#define JFG_MENUFRAME_FLAG_ACTIVE       0x01
#define JFG_MENUFRAME_FLAG_VISIBLE      0x04
#define JFG_MENUFRAME_INIT_TIMER        10
#define JFG_MENUFRAME_INIT_FADE         4
#define JFG_MENUFRAME_INIT_ALPHA        230.0f

/* 16-byte microcode triangle entry with per-vertex S10.5 UV coordinates. */
typedef struct JfgMapTri {
    s8 op;      /* 0x00 */
    s8 v0;      /* 0x01 */
    s8 v1;      /* 0x02 */
    s8 v2;      /* 0x03 */
    s16 s0;     /* 0x04 */
    s16 t0;     /* 0x06 */
    s16 s1;     /* 0x08 */
    s16 t1;     /* 0x0A */
    s16 s2;     /* 0x0C */
    s16 t2;     /* 0x0E */
} JfgMapTri;

STATIC_ASSERT(sizeof(JfgMapTri) == 0x10, "JfgMapTri must be 16 bytes");

/* 10-byte microcode vertex entry (position + RGBA color). */
typedef struct JfgMapVtx {
    s16 x;      /* 0x00 */
    s16 y;      /* 0x02 */
    s16 z;      /* 0x04 */
    u8 r;       /* 0x06 */
    u8 g;       /* 0x07 */
    u8 b;       /* 0x08 */
    u8 a;       /* 0x09 */
} JfgMapVtx;

STATIC_ASSERT(sizeof(JfgMapVtx) == 0x0A, "JfgMapVtx must be 10 bytes");

/* Texture header layout used by planet/map UV scrolling and animation swapping. */
typedef struct JfgMapTexHeader {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
    u8 reserved_02[0x10];       /* 0x02..0x11 */
    u16 total_frames_q8;        /* 0x12 */
    u8 reserved_14[2];          /* 0x14..0x15 */
    s16 frame_stride;           /* 0x16 */
} JfgMapTexHeader;

STATIC_ASSERT(offsetof(JfgMapTexHeader, total_frames_q8) == 0x12, "JfgMapTexHeader.total_frames_q8 mismatch");
STATIC_ASSERT(offsetof(JfgMapTexHeader, frame_stride) == 0x16, "JfgMapTexHeader.frame_stride mismatch");

/* Planet / map node static descriptor passed to frontcleanupmap_step_9. */
typedef struct JfgMapPlanetDesc {
    s16 tex_inner_idx;          /* 0x00 */
    s16 tex_outer_idx;          /* 0x02 */
    u8 radius;                  /* 0x04 */
    u8 pad_05;                  /* 0x05 */
    s16 screen_x;               /* 0x06 */
    s16 screen_y;               /* 0x08 */
    s8 anim_period;             /* 0x0A */
    u8 pad_0B;                  /* 0x0B */
    s16 inner_scroll_u;         /* 0x0C */
    s16 inner_scroll_v;         /* 0x0E */
    s16 outer_scroll_u;         /* 0x10 */
    s16 outer_scroll_v;         /* 0x12 */
    u32 outer_prim_color;       /* 0x14 */
    s8 parent_idx;              /* 0x18 */
    u8 pad_19[3];               /* 0x19..0x1B */
    f32 orbit_scale;            /* 0x1C */
    s16 orbit_yaw;              /* 0x20 */
    s16 orbit_pitch;            /* 0x22 */
    s16 orbit_roll;             /* 0x24 */
    s16 orbit_speed;            /* 0x26 */
    s16 orbit_radius;           /* 0x28 */
    s16 orbit_dpitch;           /* 0x2A */
    s16 orbit_droll;            /* 0x2C */
} JfgMapPlanetDesc;

STATIC_ASSERT(offsetof(JfgMapPlanetDesc, anim_period) == 0x0A, "JfgMapPlanetDesc.anim_period mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetDesc, outer_prim_color) == 0x14, "JfgMapPlanetDesc.outer_prim_color mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetDesc, orbit_pitch) == 0x22, "JfgMapPlanetDesc.orbit_pitch mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetDesc, orbit_roll) == 0x24, "JfgMapPlanetDesc.orbit_roll mismatch");

/* 0x4E0-byte runtime planet/ring render node stored in gMod009_frontcleanupmap_bss_1[]. */
typedef struct JfgMapPlanetNode {
    JfgMapTri inner_tris[JFG_MAP_RING_TRI_COUNT]; /* 0x000..0x16F */
    JfgMapVtx inner_vtx[JFG_MAP_RING_VTX_COUNT];  /* 0x170..0x25F */
    JfgMapTri outer_tris[JFG_MAP_RING_TRI_COUNT]; /* 0x260..0x3CF */
    JfgMapVtx outer_vtx[JFG_MAP_RING_VTX_COUNT];  /* 0x3D0..0x4BF */
    JfgMapTexHeader *tex_inner;                   /* 0x4C0 */
    JfgMapTexHeader *tex_outer;                   /* 0x4C4 */
    JfgMapPlanetDesc *desc;                       /* 0x4C8 */
    s16 screen_x;                                 /* 0x4CC */
    s16 screen_y;                                 /* 0x4CE */
    s16 scale_timer;                              /* 0x4D0 */
    s16 scroll_timer;                             /* 0x4D2 */
    s16 rot_angle;                                /* 0x4D4 */
    s16 orbit_pitch;                              /* 0x4D6 */
    s16 orbit_roll;                               /* 0x4D8 */
    s8 visible;                                   /* 0x4DA */
    u8 pad_4DB[5];                                /* 0x4DB..0x4DF */
} JfgMapPlanetNode;

STATIC_ASSERT(offsetof(JfgMapPlanetNode, inner_vtx) == 0x170, "JfgMapPlanetNode.inner_vtx mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetNode, outer_tris) == 0x260, "JfgMapPlanetNode.outer_tris mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetNode, outer_vtx) == 0x3D0, "JfgMapPlanetNode.outer_vtx mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetNode, tex_inner) == 0x4C0, "JfgMapPlanetNode.tex_inner mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMapPlanetNode) == 0x4E0, "JfgMapPlanetNode must be 0x4E0 bytes");
STATIC_ASSERT(offsetof(JfgMapPlanetNode, desc) == 0x4C8, "JfgMapPlanetNode.desc mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetNode, scale_timer) == 0x4D0, "JfgMapPlanetNode.scale_timer mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanetNode, scroll_timer) == 0x4D2, "JfgMapPlanetNode.scroll_timer mismatch");
#endif

/* 8-byte background star-rect table entry starting at gMod009_frontcleanupmap_data_13. */
typedef struct JfgMapStarRect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} JfgMapStarRect;

STATIC_ASSERT(sizeof(JfgMapStarRect) == 8, "JfgMapStarRect must be 8 bytes");

/* 12-byte map selectable node entry starting at gMod009_frontcleanupmap_data_15. */
typedef struct JfgMapNodeEntry {
    u8 kind;                    /* 0x00 (0xFF = table terminator) */
    u8 node_idx;                /* 0x01 */
    u8 world_id;                /* 0x02 */
    u8 unlocked;                /* 0x03 */
    u8 reserved_04[8];          /* 0x04..0x0B */
} JfgMapNodeEntry;

STATIC_ASSERT(sizeof(JfgMapNodeEntry) == 0x0C, "JfgMapNodeEntry must be 12 bytes");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMapObjectSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    f32 extra;                  /* 0x18 */
    s8 variant_idx;             /* 0x1C */
    u8 reserved_1D[3];          /* 0x1D..0x1F */
} JfgMapObjectSlot;

STATIC_ASSERT(sizeof(JfgMapObjectSlot) == 0x20, "JfgMapObjectSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMapObjectSlot, variant_idx) == 0x1C, "JfgMapObjectSlot.variant_idx mismatch");

/* Per-character save block slice (0x76 bytes) inside game state from mainGetGame(). */
typedef struct Wave6bModsMenuJfgMapCharSaveV2 {
    u8 reserved_00[0x74];       /* 0x00..0x73 */
    u16 last_level_packed;      /* 0x74 */
} Wave6bModsMenuJfgMapCharSaveV2;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMapCharSaveV2) == 0x76, "JfgMapCharSave must be 0x76 bytes");

typedef struct JfgMapGameData {
    u8 reserved_00[0x15C];      /* 0x000..0x15B */
    Wave6bModsMenuJfgMapCharSaveV2 chars[4];    /* 0x15C..0x333 */
} JfgMapGameData;

STATIC_ASSERT(offsetof(JfgMapGameData, chars) == 0x15C, "JfgMapGameData.chars mismatch");

/* Texture definition entry and animated model structures for character swapping. */
typedef struct JfgMapTexDefEntry {
    JfgMapTexHeader *tex;       /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgMapTexDefEntry;

typedef struct JfgMapModelDef {
    u8 reserved_00[0x18];           /* 0x00..0x17 */
    JfgMapTexDefEntry *tex_entries; /* 0x18 */
    u8 reserved_1C[0x10];           /* 0x1C..0x2B */
    u8 tex_anim_count;              /* 0x2C */
} JfgMapModelDef;

STATIC_ASSERT(offsetof(JfgMapModelDef, tex_entries) == 0x18, "JfgMapModelDef.tex_entries mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMapModelDef, tex_anim_count) == 0x2C, "JfgMapModelDef.tex_anim_count mismatch");
#endif

typedef struct JfgMapTexAnimState {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    u32 flags;                  /* 0x04 */
} JfgMapTexAnimState;

STATIC_ASSERT(sizeof(JfgMapTexAnimState) == 8, "JfgMapTexAnimState must be 8 bytes");

typedef struct JfgMapModelInst {
    JfgMapModelDef *def;            /* 0x00 */
    u8 reserved_04[0x07];           /* 0x04..0x0A */
    s8 anim_slot_idx;               /* 0x0B */
    u8 reserved_0C[0x68];           /* 0x0C..0x73 */
    JfgMapTexAnimState *tex_states; /* 0x74 */
    s16 *tex_scroll_buffers[4];     /* 0x78..0x87 */
} JfgMapModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMapModelInst, anim_slot_idx) == 0x0B, "JfgMapModelInst.anim_slot_idx mismatch");
STATIC_ASSERT(offsetof(JfgMapModelInst, tex_states) == 0x74, "JfgMapModelInst.tex_states mismatch");
STATIC_ASSERT(offsetof(JfgMapModelInst, tex_scroll_buffers) == 0x78, "JfgMapModelInst.tex_scroll_buffers mismatch");
#endif

typedef struct JfgMapActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C */
    u8 reserved_18[0x22];           /* 0x18..0x39 */
    s8 variant_idx;                 /* 0x3A */
    u8 reserved_3B[0x19];           /* 0x3B..0x53 */
    OpaquePtr light_data;           /* 0x54 */
    u8 reserved_58[0x14];           /* 0x58..0x6B */
    JfgMapModelInst **model_slots;  /* 0x6C */
} JfgMapActorObj;

STATIC_ASSERT(offsetof(JfgMapActorObj, scale) == 0x08, "JfgMapActorObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgMapActorObj, pos) == 0x0C, "JfgMapActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgMapActorObj, variant_idx) == 0x3A, "JfgMapActorObj.variant_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMapActorObj, light_data) == 0x54, "JfgMapActorObj.light_data mismatch");
STATIC_ASSERT(offsetof(JfgMapActorObj, model_slots) == 0x6C, "JfgMapActorObj.model_slots mismatch");
#endif

/* Zero-cast ABI and display-list helpers. */
static inline BytePtr *jfgMapGlobalGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMapGlobalMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline BytePtr *jfgMapGlobalVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline OpaquePtr jfgMapGlobalMtxPtr(void) {
    return (OpaquePtr)(uintptr_t)frontmtx;
}

static inline void jfgMapEmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgMapKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_MAP_KSEG0_WRAP_BASE;
}

static inline u32 jfgMapWordKseg0ToSeg0(u32 addr) {
    return addr + JFG_MAP_KSEG0_WRAP_BASE;
}

static inline u32 jfgMapBuildVtxCmdWord0(u32 vtx_seg_addr) {
    u32 hdr = ((vtx_seg_addr & JFG_MAP_DL_VTX_ALIGN_MASK) | JFG_MAP_DL_VTX_COUNT_MASK) & 0xFFU;
    return JFG_MAP_DL_VTX_BASE | (hdr << 16);
}

static inline OpaquePtr jfgMapGetAssetPtr(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return table[index];
}

static inline JfgMapTexHeader *jfgMapGetAssetTex(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return table[index];
}

static inline JfgMapObjectSlot *jfgMapCurrentObjects(void) {
    return (JfgMapObjectSlot *)(void *)&currentobjects;
}

static inline s32 jfgMapGetSelectableCharacter(s32 char_idx, s32 direction) {
    return (s32)(intptr_t)frontGetSelectableCharacter(char_idx, direction);
}

static inline s16 jfgMapGetCharCooldown(void) {
    s16 val = 0;
    memcpy(&val, &gMod009_frontcleanupmap_data_22, sizeof(val));
    return val;
}

static inline void jfgMapSetCharCooldown(s16 val) {
    memcpy(&gMod009_frontcleanupmap_data_22, &val, sizeof(val));
}

static inline const JfgMapNodeEntry *jfgMapNodeTable(void) {
    const void *raw = &gMod009_frontcleanupmap_data_15;
    return raw;
}

static inline const JfgMapStarRect *jfgMapStarRectTable(void) {
    const void *raw = &gMod009_frontcleanupmap_data_13;
    return raw;
}

static inline JfgMapPlanetNode *jfgMapPlanetNodes(void) {
    void *raw = &gMod009_frontcleanupmap_bss_1;
    return raw;
}

static inline u8 jfgMapInnerCenterShade(void) {
    u8 val = 0U;
    memcpy(&val, &gMod009_frontcleanupmap_data_4, sizeof(val));
    return val;
}

static inline const u8 *jfgMapInnerRimShades(void) {
    const void *raw = &gMod009_frontcleanupmap_data_5;
    return raw;
}

static inline u8 jfgMapOuterCenterShade(void) {
    u8 val = 0U;
    memcpy(&val, &gMod009_frontcleanupmap_data_6, sizeof(val));
    return val;
}

static inline const u8 *jfgMapOuterRimShades(void) {
    const void *raw = &gMod009_frontcleanupmap_data_7;
    return raw;
}

static inline f32 jfgMapGetCamX(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod009_frontcleanupmap_bss_10, sizeof(val));
    return val;
}

static inline f32 jfgMapGetCamY(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod009_frontcleanupmap_bss_11, sizeof(val));
    return val;
}

static inline f32 jfgMapGetStarOriginX(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod009_frontcleanupmap_bss_12, sizeof(val));
    return val;
}

static inline f32 jfgMapGetStarOriginY(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod009_frontcleanupmap_bss_13, sizeof(val));
    return val;
}

static inline f32 jfgMapGetStarZoom(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod009_frontcleanupmap_bss_17, sizeof(val));
    return val;
}

static inline s16 *jfgMapMenuFrameList(void) {
    void *raw = &gMod012_frontmenuframetrackdrawi_data_11;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B02_H */
