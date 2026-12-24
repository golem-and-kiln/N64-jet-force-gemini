#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B18_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B18_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed sprite, texture, and video-interface (VI) structures, constants, and
 * zero-cast ABI adapters for src/game/render/textures_ops.c and
 * src/game/render/viewport.c (batch wave3b_menu_render_b18).
 */

/* KSEG0 -> Segment-0 wrap constant (0x80xxxxxx + 0x80000000 == 0x00xxxxxx). */
#define JFG_RENDER_KSEG0_WRAP_BASE      0x80000000U

/* Sprite / texture ROM loading and allocation constants. */
#define JFG_SPRITE_ROM_SECTION          0x15U
#define JFG_SPRITE_CACHE_MAX            0x64
#define JFG_SPRITE_ALLOC_TAG_DEFAULT    (-0xFF0001) /* 0xFF00FFFF */
#define JFG_SPRITE_ALLOC_TAG_TEX        0x00FF0163
#define JFG_SPRITE_HEADER_BYTES         0x18
#define JFG_SPRITE_BATCH_MAX_QUADS      5
#define JFG_SPRITE_TRI_FLAGS_QUAD       0x40U
#define JFG_SPRITE_VTX_WHITE            0xFFU

/* Sprite / texture flags and format constants. */
#define JFG_TEX_FLAG_MIP_INTERP         0x40
#define JFG_TEX_FLAG_MASK_COPY          0xC07B
#define JFG_SPRITE_FLAG_200             0x200
#define JFG_TEX_FMT_NIBBLE_MASK         0x0F
#define JFG_TEX_TMEM_WORDS_TOTAL        0x1000
#define JFG_TEX_TMEM_ALT_OFFSET         0x100
#define JFG_TEX_SINGLE_MIP_LIMIT        2

/* Fast3D / Rareware GBI command words emitted for sprite display lists. */
#define JFG_SPRITE_DL_OP_VTX            0x04000000U
#define JFG_SPRITE_DL_OP_TRI2           0x05110020U
#define JFG_SPRITE_DL_OP_TEXDL          0x07000000U
#define JFG_SPRITE_DL_OP_RDPPIPESYNC    0xE7000000U
#define JFG_SPRITE_DL_OP_ENDDL          0xB8000000U

/* Video interface (VI) constants. */
#define JFG_VI_TV_PAL                   0U
#define JFG_VI_TV_MPAL                  2U
#define JFG_VI_FPS_PAL                  50
#define JFG_VI_FPS_NTSC                 60
#define JFG_VI_HEIGHT_PAL               0x108
#define JFG_VI_HEIGHT_NTSC              0xF0
#define JFG_VI_BASE_WIDTH_F             320.0f
#define JFG_VI_BASE_HEIGHT_F            240.0f
#define JFG_VI_DEFAULT_ASPECT_F         1.0f
#define JFG_VI_MESG_QUEUE_CAP           8
#define JFG_VI_SC_CLIENT_ID             2
#define JFG_VI_FB_ALIGN_PAD             0x30
#define JFG_VI_FB_ALIGN_MASK            0x3F
#define JFG_VI_MODE_MASK                3
#define JFG_VI_MODE_MPAL_OFFSET         4
#define JFG_VI_MODE_PAL_OFFSET          8
#define JFG_VI_RESET_MODE_NTSC          0x0C
#define JFG_VI_RESET_MODE_MPAL          0x0D
#define JFG_VI_RESET_MODE_PAL           0x0E
#define JFG_VI_SPECIAL_FEATURES         0x52
#define JFG_VI_WIDE_ADJUST_MIN          (-0x1E)
#define JFG_VI_WIDE_ADJUST_MAX          0x1E
#define JFG_VI_SYNC_SKIP_RENDER_MODE    8
#define JFG_VI_SYNC_SLOW_THRESHOLD      3
#define JFG_VI_SYNC_RECOVER_FRAMES      0x1F
#define JFG_VI_WIDE_ADJUST_FLAG_BIT     0x40000000U
#define JFG_VI_MODE_STRUCT_SIZE         0x50

/* Sprite cache slot in gEngineStateVar_377 (8 bytes on 32-bit N64). */
typedef struct JfgSpriteCacheEntry {
    s32 sprite_id;
    OpaquePtr sprite;
} JfgSpriteCacheEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSpriteCacheEntry) == 8, "JfgSpriteCacheEntry must be 8 bytes");
#endif

/* ROM-loaded sprite descriptor header in gEngineStateVar_378. */
typedef struct JfgSpriteRomHeader {
    s16 base_tex_id;
    s16 frame_count;
    s16 origin_x;
    s16 origin_y;
    u8 anim_params[6];
    s16 flags_0E;
    u8 pad_10[4];
    u8 frame_tex_starts[1];
} JfgSpriteRomHeader;

STATIC_ASSERT(offsetof(JfgSpriteRomHeader, frame_count) == 0x02, "JfgSpriteRomHeader.frame_count mismatch");
STATIC_ASSERT(offsetof(JfgSpriteRomHeader, origin_x) == 0x04, "JfgSpriteRomHeader.origin_x mismatch");
STATIC_ASSERT(offsetof(JfgSpriteRomHeader, origin_y) == 0x06, "JfgSpriteRomHeader.origin_y mismatch");
STATIC_ASSERT(offsetof(JfgSpriteRomHeader, anim_params) == 0x08, "JfgSpriteRomHeader.anim_params mismatch");
STATIC_ASSERT(offsetof(JfgSpriteRomHeader, flags_0E) == 0x0E, "JfgSpriteRomHeader.flags_0E mismatch");
STATIC_ASSERT(offsetof(JfgSpriteRomHeader, frame_tex_starts) == 0x14, "JfgSpriteRomHeader.frame_tex_starts mismatch");

/* Loaded texture header used by sprite compilation and render_helper_6. */
typedef struct Wave3bMenuRenderJfgTextureHeaderV2 {
    u8 width;
    u8 height;
    u8 format_byte;
    u8 offset_x;
    u8 offset_y;
    u8 pad_05;
    s16 flags_06;
    u8 pad_08[2];
    s16 dl_cmd_count;
    OpaquePtr dl_ptr;
    u8 pad_10[6];
    s16 tmem_words;
    u8 anim_speed;
    u8 pad_19[2];
    u8 mip_count;
} Wave3bMenuRenderJfgTextureHeaderV2;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeaderV2, flags_06) == 0x06, "JfgTextureHeader.flags_06 mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeaderV2, dl_cmd_count) == 0x0A, "JfgTextureHeader.dl_cmd_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeaderV2, dl_ptr) == 0x0C, "JfgTextureHeader.dl_ptr mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeaderV2, tmem_words) == 0x16, "JfgTextureHeader.tmem_words mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeaderV2, anim_speed) == 0x18, "JfgTextureHeader.anim_speed mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgTextureHeaderV2, mip_count) == 0x1B, "JfgTextureHeader.mip_count mismatch");
#endif

/* Loaded sprite header allocated by texLoadSprite. */
typedef struct JfgSprite {
    s8 frame_count_byte;
    u8 anim_speed;
    s16 tex_count;
    s16 ref_count;
    s16 flags_06;
    u8 anim_params[6];
    u8 pad_0E[2];
    OpaquePtr *textures;
    u8 *batch_counts;
    s32 *frame_dls[1];
} JfgSprite;

STATIC_ASSERT(offsetof(JfgSprite, tex_count) == 0x02, "JfgSprite.tex_count mismatch");
STATIC_ASSERT(offsetof(JfgSprite, ref_count) == 0x04, "JfgSprite.ref_count mismatch");
STATIC_ASSERT(offsetof(JfgSprite, flags_06) == 0x06, "JfgSprite.flags_06 mismatch");
STATIC_ASSERT(offsetof(JfgSprite, anim_params) == 0x08, "JfgSprite.anim_params mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSprite, textures) == 0x10, "JfgSprite.textures mismatch");
STATIC_ASSERT(offsetof(JfgSprite, batch_counts) == 0x14, "JfgSprite.batch_counts mismatch");
STATIC_ASSERT(offsetof(JfgSprite, frame_dls) == 0x18, "JfgSprite.frame_dls mismatch");
#endif

/* 10-byte sprite quad vertex record (40 bytes per quad). */
typedef struct JfgSpriteVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 color[4];
} JfgSpriteVtx;

STATIC_ASSERT(sizeof(JfgSpriteVtx) == 10, "JfgSpriteVtx must be 10 bytes");

/* 16-byte sprite triangle record and 32-byte quad triangle pair. */
typedef struct JfgSpriteTri {
    u8 flags;
    u8 v0;
    u8 v1;
    u8 v2;
    s16 s0;
    s16 t0;
    s16 s1;
    s16 t1;
    s16 s2;
    s16 t2;
} JfgSpriteTri;

STATIC_ASSERT(sizeof(JfgSpriteTri) == 16, "JfgSpriteTri must be 16 bytes");

typedef struct JfgSpriteTriPair {
    JfgSpriteTri tri0;
    JfgSpriteTri tri1;
} JfgSpriteTriPair;

STATIC_ASSERT(sizeof(JfgSpriteTriPair) == 32, "JfgSpriteTriPair must be 32 bytes");

/* 40-byte video mode configuration table entry at gEngineDataVar_319. */
typedef struct JfgViModeEntry {
    s32 width;
    s32 height;
    s32 disp_width;
    s32 disp_height;
    s32 v_offset;
    u32 mode_id;
    u32 pad_18[4];
} JfgViModeEntry;

STATIC_ASSERT(sizeof(JfgViModeEntry) == 0x28, "JfgViModeEntry must be 40 bytes");

/* Per-field VI register block inside OSViMode (20 bytes). */
typedef struct JfgViFieldRegs {
    s32 origin;
    s32 y_scale;
    s32 v_start;
    u32 v_burst;
    u32 v_intr;
} JfgViFieldRegs;

STATIC_ASSERT(sizeof(JfgViFieldRegs) == 0x14, "JfgViFieldRegs must be 20 bytes");

/* 80-byte OSViMode layout at gEngineStateVar_352. */
typedef struct JfgViMode {
    u8 type;
    u8 pad_01[3];
    u32 ctrl;
    s32 width;
    u32 burst;
    u32 v_sync;
    u32 h_sync;
    u32 leap;
    u32 h_start;
    s32 x_scale;
    u32 v_current;
    JfgViFieldRegs fld_regs[2];
} JfgViMode;

STATIC_ASSERT(sizeof(JfgViMode) == 0x50, "JfgViMode must be 80 bytes");
STATIC_ASSERT(offsetof(JfgViMode, width) == 0x08, "JfgViMode.width mismatch");
STATIC_ASSERT(offsetof(JfgViMode, x_scale) == 0x20, "JfgViMode.x_scale mismatch");
STATIC_ASSERT(offsetof(JfgViMode, fld_regs) == 0x28, "JfgViMode.fld_regs mismatch");

/* Zero-cast ABI adapters for sprite/texture and VI subsystems. */
static inline u32 jfgRenderKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_RENDER_KSEG0_WRAP_BASE;
}

static inline s32 jfgRenderOpaqueAsWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgRenderInvalidSprite(void) {
    return (OpaquePtr)(intptr_t)(-1);
}

static inline s32 *jfgRenderWordAsS32Array(s32 word) {
    return (s32 *)(uintptr_t)(u32)word;
}

static inline s32 *jfgRenderAlignedZbuf(OpaquePtr raw_ptr) {
    return (s32 *)(((uintptr_t)raw_ptr + (uintptr_t)JFG_VI_FB_ALIGN_MASK) & ~(uintptr_t)JFG_VI_FB_ALIGN_MASK);
}

static inline s32 jfgRenderWordAsBufAddr(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 *jfgRenderOffsetAsRomPtr(s32 rom_offset) {
    return (u32 *)(uintptr_t)(u32)rom_offset;
}

static inline JfgSpriteCacheEntry *jfgRenderSpriteCache(void) {
    return (JfgSpriteCacheEntry *)gEngineStateVar_377;
}

static inline JfgSpriteRomHeader *jfgRenderSpriteRomHeader(void) {
    return (JfgSpriteRomHeader *)gEngineStateVar_378;
}

static inline JfgGfxCommand *jfgRenderSpriteGfxCursor(void) {
    return (JfgGfxCommand *)(void *)gEngineStateVar_383;
}

static inline void jfgRenderSetSpriteGfxCursor(JfgGfxCommand *cursor) {
    gEngineStateVar_383 = (s32 *)(void *)cursor;
}

static inline void jfgRenderEmitGfx(JfgGfxCommand *cmd, u32 word0, u32 word1) {
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgRenderAssignSpriteSubBuffers(
    BytePtr sprite_base,
    s32 tri_off,
    s32 gfx_off,
    s32 tex_off,
    s32 vtx_off,
    s32 batch_off
) {
    JfgSprite *sprite = (JfgSprite *)(void *)sprite_base;

    gEngineStateVar_384 = sprite_base + tri_off;
    gEngineStateVar_383 = (s32 *)(void *)(sprite_base + gfx_off);
    gEngineStateVar_382 = sprite_base + vtx_off;
    sprite->textures = (OpaquePtr *)(void *)(sprite_base + tex_off);
    sprite->batch_counts = sprite_base + batch_off;
}

static inline const JfgViModeEntry *jfgRenderViModeTable(void) {
    return (const JfgViModeEntry *)(const void *)&gEngineDataVar_319;
}

static inline s32 *jfgRenderViRawBuffers(void) {
    return &gEngineDataVar_312;
}

static inline s32 *jfgRenderViAlignedBuffers(void) {
    return &gEngineDataVar_314;
}

static inline JfgViMode *jfgRenderViModeRegs(void) {
    return (JfgViMode *)(void *)&gEngineStateVar_352;
}

static inline s32 *jfgRenderViModeAsS32(void) {
    return &gEngineStateVar_352;
}

static inline BytePtr jfgRenderS32ArrayAsBytes(s32 *ptr) {
    return (BytePtr)ptr;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B18_H */
