#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B17_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B17_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed texture, sprite, render-mode table, colour-cycle, and mix-cycle
 * structures, constants, and zero-cast ABI adapters for
 * src/game/render/textures.c and src/game/render/textures_helpers.c.
 */

/* KSEG0 -> Segment-0 wrap constant (0x80xxxxxx + 0x80000000 == 0x00xxxxxx on 32-bit N64). */
#define JFG_TEX_KSEG0_TO_SEG0_OFFSET   0x80000000U
#define JFG_TEX_HEADER_SIZE            0x20U
#define JFG_TEX_TILE_DL_ALT_OFFSET     0x38U

/* Texture and sprite flag bits. */
#define JFG_TEX_FLAG_XLU_PASS          0x0004
#define JFG_TEX_FLAG_ANIM_BLEND        0x0040
#define JFG_TEX_FLAG_FOG_OVERRIDE      0x0080
#define JFG_TEX_FLAG_BIT8              0x0100
#define JFG_TEX_FLAG_BIT9              0x0200
#define JFG_TEX_FLAG_NOTEX_ALT         0x0400
#define JFG_TEX_FLAG_MODE_MASK         0x0070
#define JFG_TEX_FLAG_MODE_SHIFT        4
#define JFG_TEX_FLAG_SPR_WRAP_MASK     0xC000
#define JFG_TEX_FLAG_SPR_WRAP_A        0x4000
#define JFG_TEX_FLAG_SPR_WRAP_B        0x8000

/* Render-mode lookup table strides and state bitmasks. */
#define JFG_TEX_MODE_STRIDE_MIP        0x20
#define JFG_TEX_MODE_STRIDE_FOG        0x08
#define JFG_TEX_MODE_STRIDE_BIT8       0x10
#define JFG_TEX_MODE_STRIDE_BIT9       0x18
#define JFG_TEX_MODE_STRIDE_NOTEX_ALT  0x08
#define JFG_TEX_OMODE_BIT_ZBUFFER      0x02
#define JFG_TEX_OMODE_BIT_FOG          0x08
#define JFG_TEX_GEOM_ZBUFFER           0x00000001U
#define JFG_TEX_GEOM_FOG               0x00010000U

/* Fast3D / Rareware RDP display-list command opcodes and helpers. */
#define JFG_TEX_DL_CMD_DL              0x06000000U
#define JFG_TEX_DL_CMD_TILE_DL         0x07060030U
#define JFG_TEX_DL_CMD_SPR_TILE_DL     0x07070038U
#define JFG_TEX_DL_CMD_LOAD_TILE       0x07000000U
#define JFG_TEX_DL_CMD_CLEARGEOM       0xB6000000U
#define JFG_TEX_DL_CMD_SETGEOM         0xB7000000U
#define JFG_TEX_DL_CMD_ENDDL           0xB8000000U
#define JFG_TEX_DL_CMD_TEXTURE         0xBB000001U
#define JFG_TEX_DL_CMD_RDPLOADSYNC     0xE6000000U
#define JFG_TEX_DL_CMD_RDPPIPESYNC     0xE7000000U
#define JFG_TEX_DL_CMD_SETTILESIZE     0xF2000000U
#define JFG_TEX_DL_CMD_LOADBLOCK       0xF3000000U
#define JFG_TEX_DL_CMD_SETTILE         0xF5000000U
#define JFG_TEX_DL_CMD_SETPRIMCOLOR    0xFA000000U
#define JFG_TEX_DL_CMD_SETENVCOLOR     0xFB000000U
#define JFG_TEX_DL_CMD_SETTIMG         0xFD000000U
#define JFG_TEX_COLOR_WHITE            0xFFFFFFFFU
#define JFG_TEX_ENV_WHITE_RGB_MASK     0xFFFFFF00U
#define JFG_TEX_LOADBLOCK_MAX_DX       0x7FF

/* Sprite and texture animation flags and constants. */
#define JFG_SPR_ANIM_ACTIVE            0x01
#define JFG_SPR_ANIM_REVERSE           0x02
#define JFG_SPR_ANIM_PINGPONG          0x04
#define JFG_SPR_ANIM_LOOP              0x08
#define JFG_SPR_ANIM_FRAME_RATE        60.0f
#define JFG_SPR_ANIM_HALF_FRAME        0.5f

#define JFG_TEX_ANIM_BLINK_BIT         0x00020000
#define JFG_TEX_ANIM_PINGPONG_BIT      0x00040000
#define JFG_TEX_ANIM_REVERSE_BIT       0x00080000
#define JFG_TEX_ANIM_CLEAR_PP_REV_MASK 0xFFF3FFFF
#define JFG_TEX_BLINK_PROB_MAX         1000
#define JFG_TEX_BLINK_PROB_THRESHOLD   986
#define JFG_TEX_BLINK_MODE_AUTO        0U
#define JFG_TEX_BLINK_MODE_HOLD_OPEN   2U
#define JFG_TEX_BLINK_MODE_HOLD_CLOSED 3U

/* N64 texture format identifiers stored in JfgTextureHeader.format_info & 0xF. */
typedef enum JfgTexFormatId {
    JFG_TEX_FMT_RGBA32 = 0,
    JFG_TEX_FMT_RGBA16 = 1,
    JFG_TEX_FMT_I8     = 2,
    JFG_TEX_FMT_I4     = 3,
    JFG_TEX_FMT_IA16   = 4,
    JFG_TEX_FMT_IA8    = 5,
    JFG_TEX_FMT_IA4    = 6,
    JFG_TEX_FMT_COUNT  = 7
} JfgTexFormatId;

/* Pre-built G_SETTIMG + tile setup display list pair referenced by JfgTextureHeader. */
typedef struct JfgTexTileDL {
    JfgGfxCommand settimg_0;
    JfgGfxCommand tile_cmds_0[6];
    JfgGfxCommand settimg_1;
    JfgGfxCommand tile_cmds_1[6];
} JfgTexTileDL;

STATIC_ASSERT(sizeof(JfgTexTileDL) == 0x70, "JfgTexTileDL must be 112 bytes");
STATIC_ASSERT(offsetof(JfgTexTileDL, tile_cmds_0) == 0x08, "JfgTexTileDL.tile_cmds_0 offset mismatch");
STATIC_ASSERT(offsetof(JfgTexTileDL, settimg_1) == 0x38, "JfgTexTileDL.settimg_1 offset mismatch");
STATIC_ASSERT(offsetof(JfgTexTileDL, tile_cmds_1) == 0x40, "JfgTexTileDL.tile_cmds_1 offset mismatch");

/* 32-byte texture header (pixel/texel frames immediately follow at +0x20). */
typedef struct Wave3bMenuRenderJfgTextureHeader {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
    u8 format_info;             /* 0x02: low nibble = format, high nibble = subformat */
    u8 reserved_03[2];          /* 0x03..0x04 */
    u8 cpu_tex_id;              /* 0x05 */
    s16 flags;                  /* 0x06 */
    u8 reserved_08[4];          /* 0x08..0x0B */
    JfgTexTileDL *tile_dl;      /* 0x0C */
    u8 reserved_10[2];          /* 0x10..0x11 */
    u16 anim_limit;             /* 0x12: high byte = frame count; u16 = 8.8 limit */
    u16 anim_speed;             /* 0x14 */
    s16 frame_stride;           /* 0x16 */
    u8 loop_flag;               /* 0x18 */
    u8 reserved_19[2];          /* 0x19..0x1A */
    u8 mipmap_count;            /* 0x1B */
    u8 cms;                     /* 0x1C */
    u8 masks;                   /* 0x1D */
    u8 cmt;                     /* 0x1E */
    u8 maskt;                   /* 0x1F */
} Wave3bMenuRenderJfgTextureHeader;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, width) == 0x00, "JfgTextureHeader.width offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, height) == 0x01, "JfgTextureHeader.height offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, format_info) == 0x02, "JfgTextureHeader.format_info offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, cpu_tex_id) == 0x05, "JfgTextureHeader.cpu_tex_id offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, flags) == 0x06, "JfgTextureHeader.flags offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgTextureHeader) == 0x20, "JfgTextureHeader must be 32 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, tile_dl) == 0x0C, "JfgTextureHeader.tile_dl offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, anim_limit) == 0x12, "JfgTextureHeader.anim_limit offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, anim_speed) == 0x14, "JfgTextureHeader.anim_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, frame_stride) == 0x16, "JfgTextureHeader.frame_stride offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, loop_flag) == 0x18, "JfgTextureHeader.loop_flag offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, mipmap_count) == 0x1B, "JfgTextureHeader.mipmap_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, cms) == 0x1C, "JfgTextureHeader.cms offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, masks) == 0x1D, "JfgTextureHeader.masks offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, cmt) == 0x1E, "JfgTextureHeader.cmt offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeader, maskt) == 0x1F, "JfgTextureHeader.maskt offset mismatch");
#endif

/* Multi-frame/multi-tile sprite descriptor passed to sprDPset and texAnimateSprite. */
typedef struct JfgSprite {
    u8 frame_count;             /* 0x00 */
    u8 loop_flag;               /* 0x01 */
    s16 total_tiles;            /* 0x02 */
    u8 reserved_04[2];          /* 0x04..0x05 */
    s16 flags;                  /* 0x06 */
    u8 prim_r;                  /* 0x08 */
    u8 prim_g;                  /* 0x09 */
    u8 prim_b;                  /* 0x0A */
    u8 env_r;                   /* 0x0B */
    u8 env_g;                   /* 0x0C */
    u8 env_b;                   /* 0x0D */
    u8 reserved_0E[2];          /* 0x0E..0x0F */
    Wave3bMenuRenderJfgTextureHeader **textures;/* 0x10 */
    u8 *tile_cmd_counts;        /* 0x14 */
    union {
        JfgGfxCommand *tile_dls;
        u32 frame_dls[1];
    } dl_data;                  /* 0x18 */
} JfgSprite;

STATIC_ASSERT(offsetof(JfgSprite, frame_count) == 0x00, "JfgSprite.frame_count offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, loop_flag) == 0x01, "JfgSprite.loop_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, total_tiles) == 0x02, "JfgSprite.total_tiles offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, flags) == 0x06, "JfgSprite.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, prim_r) == 0x08, "JfgSprite.prim_r offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, env_r) == 0x0B, "JfgSprite.env_r offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSprite, textures) == 0x10, "JfgSprite.textures offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, tile_cmd_counts) == 0x14, "JfgSprite.tile_cmd_counts offset mismatch");
STATIC_ASSERT(offsetof(JfgSprite, dl_data) == 0x18, "JfgSprite.dl_data offset mismatch");
#endif

/* 16-byte RDP other-mode lookup table entry used by texDPTextureX and sprDPset. */
typedef struct JfgTexRenderModeEntry {
    JfgGfxCommand *othermode_h; /* 0x00 */
    JfgGfxCommand *othermode_l; /* 0x04 */
    s32 flag_mask;              /* 0x08 */
    s32 base_flags;             /* 0x0C */
} JfgTexRenderModeEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTexRenderModeEntry) == 0x10, "JfgTexRenderModeEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTexRenderModeEntry, othermode_l) == 0x04, "JfgTexRenderModeEntry.othermode_l offset mismatch");
STATIC_ASSERT(offsetof(JfgTexRenderModeEntry, flag_mask) == 0x08, "JfgTexRenderModeEntry.flag_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgTexRenderModeEntry, base_flags) == 0x0C, "JfgTexRenderModeEntry.base_flags offset mismatch");
#endif

/* 8-byte keyframe entry inside a colour-cycle table. */
typedef struct JfgColourCycleEntry {
    u8 rgba[4];                 /* 0x00 */
    s32 duration;               /* 0x04 */
} JfgColourCycleEntry;

STATIC_ASSERT(sizeof(JfgColourCycleEntry) == 0x08, "JfgColourCycleEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgColourCycleEntry, duration) == 0x04, "JfgColourCycleEntry.duration offset mismatch");

/* Colour-cycle lookup table returned by objGetTable. */
typedef struct Wave3bMenuRenderJfgColourCycleTable {
    s32 count;                  /* 0x00 */
    s32 total_duration;         /* 0x04 */
    JfgColourCycleEntry entries[1]; /* 0x08 */
} Wave3bMenuRenderJfgColourCycleTable;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgColourCycleTable, total_duration) == 0x04, "JfgColourCycleTable.total_duration offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgColourCycleTable, entries) == 0x08, "JfgColourCycleTable.entries offset mismatch");

/* 16-byte colour-cycle runtime state. */
typedef struct Wave3bMenuRenderJfgColourCycle {
    s32 step_idx;               /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 rgba[4];                 /* 0x08 */
    Wave3bMenuRenderJfgColourCycleTable *table; /* 0x0C */
} Wave3bMenuRenderJfgColourCycle;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgColourCycle, timer) == 0x04, "JfgColourCycle.timer offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgColourCycle, rgba) == 0x08, "JfgColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgColourCycle) == 0x10, "JfgColourCycle must be 16 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgColourCycle, table) == 0x0C, "JfgColourCycle.table offset mismatch");
#endif

/* 4-byte keyframe entry inside a scalar mix-cycle block. */
typedef struct JfgMixCycleEntry {
    u16 value;                  /* 0x00 */
    u16 duration;               /* 0x02 */
} JfgMixCycleEntry;

STATIC_ASSERT(sizeof(JfgMixCycleEntry) == 0x04, "JfgMixCycleEntry must be 4 bytes");
STATIC_ASSERT(offsetof(JfgMixCycleEntry, duration) == 0x02, "JfgMixCycleEntry.duration offset mismatch");

/* Scalar mix-cycle runtime state + inline keyframe array. */
typedef struct JfgMixCycle {
    u16 count;                  /* 0x00 */
    u16 step_idx;               /* 0x02 */
    u16 timer;                  /* 0x04 */
    u16 total_duration;         /* 0x06 */
    s32 value;                  /* 0x08 */
    JfgMixCycleEntry entries[1];/* 0x0C */
} JfgMixCycle;

STATIC_ASSERT(offsetof(JfgMixCycle, step_idx) == 0x02, "JfgMixCycle.step_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMixCycle, timer) == 0x04, "JfgMixCycle.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgMixCycle, total_duration) == 0x06, "JfgMixCycle.total_duration offset mismatch");
STATIC_ASSERT(offsetof(JfgMixCycle, value) == 0x08, "JfgMixCycle.value offset mismatch");
STATIC_ASSERT(offsetof(JfgMixCycle, entries) == 0x0C, "JfgMixCycle.entries offset mismatch");

/* Zero-cast ABI adapters for display-list emission, globals, and pointer conversions. */
static inline JfgGfxCommand *jfgTexBeginGfxCursor(BytePtr *dl_cursor) {
    OpaquePtr raw = *dl_cursor;
    return raw;
}

static inline void jfgTexEndGfxCursor(BytePtr *dl_cursor, JfgGfxCommand *dl_end) {
    OpaquePtr raw = dl_end;
    *dl_cursor = raw;
}

static inline u32 jfgTexPtrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgTexKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_TEX_KSEG0_TO_SEG0_OFFSET;
}

static inline u8 *jfgTexPixelBase(Wave3bMenuRenderJfgTextureHeader *tex) {
    u8 *base = (u8 *)tex;
    return base + JFG_TEX_HEADER_SIZE;
}

static inline u8 *jfgTexFrameBytes(Wave3bMenuRenderJfgTextureHeader *tex, s32 frame_idx) {
    return jfgTexPixelBase(tex) + ((u32)frame_idx * (u32)(s32)tex->frame_stride);
}

static inline u32 jfgTexTileDLAltSeg0(const JfgTexTileDL *tile_dl) {
    const u8 *base = (const u8 *)tile_dl;
    return (u32)(uintptr_t)(base + JFG_TEX_TILE_DL_ALT_OFFSET) + JFG_TEX_KSEG0_TO_SEG0_OFFSET;
}

static inline const JfgTexRenderModeEntry *jfgTexGetModeTableTex(void) {
    OpaquePtr raw = &gEngineDataVar_320;
    return raw;
}

static inline const JfgTexRenderModeEntry *jfgTexGetModeTableNoTex(void) {
    OpaquePtr raw = &gEngineDataVar_321;
    return raw;
}

static inline const JfgTexRenderModeEntry *jfgTexGetModeTableSprite(void) {
    OpaquePtr raw = &gEngineDataVar_322;
    return raw;
}

static inline s32 jfgTexIsActiveModeTable(const JfgTexRenderModeEntry *table) {
    const void *table_ptr = table;
    const void *cached_ptr = gEngineStateVar_386;
    return table_ptr == cached_ptr;
}

static inline void jfgTexSetActiveModeTable(const JfgTexRenderModeEntry *table) {
    gEngineStateVar_386 = (s32 *)(uintptr_t)table;
}

static inline Wave3bMenuRenderJfgColourCycleTable *jfgTexGetColourCycleTable(s32 table_id) {
    return (Wave3bMenuRenderJfgColourCycleTable *)(uintptr_t)(u32)objGetTable(table_id);
}

static inline BytePtr jfgTexSpriteProxyAsBytes(JfgSprite *sprite) {
    OpaquePtr raw = sprite;
    return raw;
}

static inline JfgSprite *jfgTexBytesAsSprite(BytePtr bytes) {
    OpaquePtr raw = bytes;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B17_H */
