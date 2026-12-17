#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B07_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B07_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/render.h"

/*
 * Typed structures, display-list constants, and inline accessors for
 * font/rzip text rendering (src/game/ai/npc_dialogue.c) and screen-wipe /
 * debug-line HUD primitives (src/game/ai/squads.c).
 */

#define JFG_FONT_ROM_SECTION           0x3BU
#define JFG_FONT_CACHE_LINE_COUNT      0x100
#define JFG_FONT_CACHE_HDR_PAD         0x10U
#define JFG_FONT_FORMAT_CI4            4U

#define JFG_FONT_ALIGN_RIGHT           0x1
#define JFG_FONT_ALIGN_BOTTOM          0x2
#define JFG_FONT_ALIGN_HCENTER         0x4
#define JFG_FONT_ALIGN_VCENTER         0x8

#define JFG_RZIP_HIST_ALLOC_SIZE       0x2800
#define JFG_RZIP_HDR_ALLOC_SIZE        0x10
#define JFG_RZIP_MM_TAG                0xFF
#define JFG_RZIP_HDR_SKIP              5

#define JFG_WIPE_Z_DEPTH               (-0x10)
#define JFG_WIPE_TRI_CMD_OPCODE        0x40U
#define JFG_WIPE_HOLD_INFINITE         0xFFFFU
#define JFG_WIPE_BUFFER_COUNT          2

#define JFG_FX_MAX_LINES               0x94
#define JFG_FX_MAX_TINYPRINTS          0x10
#define JFG_FX_TINYPRINT_STR_LEN       32

#define JFG_GFX_CMD_DL                 0x06000000U
#define JFG_GFX_CMD_FONT_TLUT          0x07060030U
#define JFG_GFX_CMD_FONT_TILE          0x07080040U
#define JFG_GFX_CMD_FONT_BG_RECT       0x07020010U
#define JFG_GFX_CMD_WIPE_VTX           0x04000000U
#define JFG_GFX_CMD_WIPE_TRI_1         0x05700080U
#define JFG_GFX_CMD_WIPE_TRI_2         0x05500060U
#define JFG_GFX_CMD_SETPRIMDEPTH_ZERO  0xB2000000U
#define JFG_GFX_CMD_SETPRIMDEPTH_VAL   0x04000400U
#define JFG_GFX_CMD_SETSCISSOR         0xED000000U
#define JFG_GFX_CMD_FILLRECT           0xF6000000U
#define JFG_GFX_CMD_SETENVCOLOR        0xFA000000U
#define JFG_GFX_CMD_SETPRIMCOLOR       0xFB000000U
#define JFG_GFX_CMD_SETCOMBINE_SOLID   0xFCFFFFFFU
#define JFG_GFX_WIPE_COMBINE_LO        0xFFFDF6FBU
#define JFG_GFX_CMD_RDPTILE_SCALE_BASE 0xB3000000U

#define JFG_FONT_COLOR_CYAN_RGBA       0x0000FFFFU
#define JFG_FONT_COLOR_MAGENTA_RGBA    0x00FF00FFU
#define JFG_FONT_COLOR_YELLOW_RGBA     0xFFFF00FFU

typedef enum JfgFontControlChar {
    JFG_FONT_CTRL_TAB = 9,
    JFG_FONT_CTRL_LF  = 10,
    JFG_FONT_CTRL_VT  = 11,
    JFG_FONT_CTRL_CR  = 13
} JfgFontControlChar;

typedef enum JfgFontEscapeCode {
    JFG_FONT_ESC_SPACE       = 0x00,
    JFG_FONT_ESC_COLOR_CYAN  = 0x02,
    JFG_FONT_ESC_COLOR_MAG   = 0x0E,
    JFG_FONT_ESC_SPACE_ALT   = 0x0F,
    JFG_FONT_ESC_BTN_MIN     = 0x41,
    JFG_FONT_ESC_BTN_MAX_EX  = 0x45
} JfgFontEscapeCode;

/* Text rendering window descriptor (0x28 bytes; Window is slot 0). */
typedef struct JfgTextWindow {
    s16 cursor_x;      /* 0x00 */
    s16 cursor_y;      /* 0x02 */
    s16 left;          /* 0x04 */
    s16 top;           /* 0x06 */
    s16 right;         /* 0x08 */
    s16 bottom;        /* 0x0A */
    s16 width;         /* 0x0C */
    s16 height;        /* 0x0E */
    u8 bg_r;           /* 0x10 */
    u8 bg_g;           /* 0x11 */
    u8 bg_b;           /* 0x12 */
    u8 bg_a;           /* 0x13 */
    u8 fg_r;           /* 0x14 */
    u8 fg_g;           /* 0x15 */
    u8 fg_b;           /* 0x16 */
    u8 fg_a;           /* 0x17 */
    u8 shadow_r;       /* 0x18 */
    u8 shadow_g;       /* 0x19 */
    u8 shadow_b;       /* 0x1A */
    u8 shadow_a;       /* 0x1B */
    u8 env_alpha;      /* 0x1C */
    u8 font_id;        /* 0x1D */
    u8 reserved_1E[2]; /* 0x1E..0x1F */
    s16 origin_x;      /* 0x20 */
    s16 origin_y;      /* 0x22 */
    u8 reserved_24[4]; /* 0x24..0x27 */
} JfgTextWindow;

STATIC_ASSERT(sizeof(JfgTextWindow) == 0x28, "JfgTextWindow must be 40 bytes");
STATIC_ASSERT(offsetof(JfgTextWindow, bottom) == 0x0A, "JfgTextWindow.bottom offset mismatch");
STATIC_ASSERT(offsetof(JfgTextWindow, font_id) == 0x1D, "JfgTextWindow.font_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTextWindow, origin_x) == 0x20, "JfgTextWindow.origin_x offset mismatch");

/* Font table entry (0x10 bytes on 32-bit N64 target). */
typedef struct JfgFontInfo {
    u8 width;                    /* 0x00 */
    u8 height;                   /* 0x01 */
    u8 x_spacing;                /* 0x02 */
    u8 y_spacing;                /* 0x03 */
    u32 rom_offset;              /* 0x04 */
    s16 char_data_size;          /* 0x08 */
    u16 format;                  /* 0x0A */
    JfgGfxCommand *dl_template;  /* 0x0C */
} JfgFontInfo;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgFontInfo) == 0x10, "JfgFontInfo must be 16 bytes on N64");
STATIC_ASSERT(offsetof(JfgFontInfo, rom_offset) == 0x04, "JfgFontInfo.rom_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgFontInfo, char_data_size) == 0x08, "JfgFontInfo.char_data_size offset mismatch");
STATIC_ASSERT(offsetof(JfgFontInfo, format) == 0x0A, "JfgFontInfo.format offset mismatch");

/* Cached font glyph slot entry (0x10 bytes in cacheLine array). */
typedef struct JfgGlyphCacheLine {
    u8 font_id;        /* 0x00 */
    u8 char_code;      /* 0x01 */
    u16 cache_offset;  /* 0x02 */
    u8 lru_ttl;        /* 0x04 */
    u8 span_rem;       /* 0x05 */
    u16 tex_offset;    /* 0x06 */
    u16 pal_offset;    /* 0x08 */
    u8 u0;             /* 0x0A */
    u8 v0;             /* 0x0B */
    u8 u1;             /* 0x0C */
    u8 v1;             /* 0x0D */
    u8 advance_x;      /* 0x0E */
    u8 reserved_0F;    /* 0x0F */
} JfgGlyphCacheLine;

STATIC_ASSERT(sizeof(JfgGlyphCacheLine) == 0x10, "JfgGlyphCacheLine must be 16 bytes");
STATIC_ASSERT(offsetof(JfgGlyphCacheLine, tex_offset) == 0x06, "JfgGlyphCacheLine.tex_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgGlyphCacheLine, u0) == 0x0A, "JfgGlyphCacheLine.u0 offset mismatch");
STATIC_ASSERT(offsetof(JfgGlyphCacheLine, advance_x) == 0x0E, "JfgGlyphCacheLine.advance_x offset mismatch");

/* 16-byte ROM glyph header loaded ahead of glyph pixel data. */
typedef struct JfgGlyphRomHeader {
    u16 tex_offset;    /* 0x00 */
    u16 pal_offset;    /* 0x02 */
    u8 u0;             /* 0x04 */
    u8 v0;             /* 0x05 */
    u8 u1;             /* 0x06 */
    u8 v1;             /* 0x07 */
    u8 advance_x;      /* 0x08 */
    u8 reserved_09[7]; /* 0x09..0x0F */
} JfgGlyphRomHeader;

STATIC_ASSERT(sizeof(JfgGlyphRomHeader) == 0x10, "JfgGlyphRomHeader must be 16 bytes");

/* Paired 16-byte RDP snippet block around gEngineDataVar_470 (0x800A6E88..0x800A6EA7). */
typedef struct JfgFontBgGfxBlock {
    JfgGfxCommand snippet_00[2]; /* 0x00..0x0F: gEngineDataVar_470 */
    JfgGfxCommand bg_rect[2];    /* 0x10..0x1F: 0x800A6E98 */
} JfgFontBgGfxBlock;

STATIC_ASSERT(sizeof(JfgFontBgGfxBlock) == 0x20, "JfgFontBgGfxBlock must be 32 bytes");

/* Screen-wipe vertex entry (10 bytes, N64 2D triangle vertex). */
typedef struct JfgWipeVertex {
    s16 x;       /* 0x00 */
    s16 y;       /* 0x02 */
    s16 z;       /* 0x04 */
    u8 r;        /* 0x06 */
    u8 g;        /* 0x07 */
    u8 b;        /* 0x08 */
    s8 a;        /* 0x09 */
} JfgWipeVertex;

STATIC_ASSERT(sizeof(JfgWipeVertex) == 0x0A, "JfgWipeVertex must be 10 bytes");

/* Screen-wipe triangle command entry (16 bytes). */
typedef struct JfgWipeTri {
    u8 cmd;      /* 0x00 */
    u8 v0;       /* 0x01 */
    u8 v1;       /* 0x02 */
    u8 v2;       /* 0x03 */
    s16 pad_04;  /* 0x04 */
    s16 pad_06;  /* 0x06 */
    s16 pad_08;  /* 0x08 */
    s16 pad_0A;  /* 0x0A */
    s16 pad_0C;  /* 0x0C */
    s16 pad_0E;  /* 0x0E */
} JfgWipeTri;

STATIC_ASSERT(sizeof(JfgWipeTri) == 0x10, "JfgWipeTri must be 16 bytes");

/* Screen-wipe float interpolation state per vertex (12 bytes). */
typedef struct JfgWipeInterpVert {
    f32 x;       /* 0x00 */
    f32 y;       /* 0x04 */
    f32 alpha;   /* 0x08 */
} JfgWipeInterpVert;

STATIC_ASSERT(sizeof(JfgWipeInterpVert) == 0x0C, "JfgWipeInterpVert must be 12 bytes");

/* Buffered 2D debug line primitive (8 bytes). */
typedef struct JfgDebugLine {
    s16 x1;             /* 0x00 */
    s16 x2;             /* 0x02 */
    union {
        u32 word;       /* 0x04 */
        struct {
            s16 y1_hi;  /* 0x04 */
            u8 y2_lo;   /* 0x06 */
            u8 color;   /* 0x07 */
        } fields;
    } packed_y_color;   /* 0x04..0x07 */
} JfgDebugLine;

STATIC_ASSERT(sizeof(JfgDebugLine) == 0x08, "JfgDebugLine must be 8 bytes");

/* Buffered 2D debug tiny-print entry (36 bytes). */
typedef struct JfgTinyPrintEntry {
    s16 x;                              /* 0x00 */
    s16 y;                              /* 0x02 */
    u8 text[JFG_FX_TINYPRINT_STR_LEN];  /* 0x04..0x23 */
} JfgTinyPrintEntry;

STATIC_ASSERT(sizeof(JfgTinyPrintEntry) == 0x24, "JfgTinyPrintEntry must be 36 bytes");

static inline u32 jfgKseg0ToPhys(const void *ptr) {
    return (u32)(uintptr_t)ptr + 0x80000000U;
}

static inline BytePtr jfgAddrToBytePtr(u32 addr) {
    return (BytePtr)(uintptr_t)addr;
}

static inline u32 *jfgAddrToU32Ptr(u32 addr) {
    return (u32 *)(uintptr_t)addr;
}

static inline s32 jfgAddressS32(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgAddressU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline const u8 *jfgDxTableForFont(u8 font_id) {
    const u32 *tables = &dxTable;
    return (const u8 *)(uintptr_t)tables[font_id];
}

static inline JfgGlyphRomHeader *jfgFontCacheHeaderAt(u16 cache_offset) {
    u32 addr = (cache + (u32)cache_offset) - JFG_FONT_CACHE_HDR_PAD;
    return (JfgGlyphRomHeader *)(uintptr_t)addr;
}

static inline JfgTextWindow *jfgRootTextWindow(void) {
    return (JfgTextWindow *)(void *)&Window;
}

static inline const JfgFontBgGfxBlock *jfgFontBgGfxBlock(void) {
    return (const JfgFontBgGfxBlock *)(const void *)&gEngineDataVar_470;
}

static inline JfgWipeVertex *jfgWipeVtxBuffer(s32 buf_idx) {
    const s32 *ptrs = &gEngineDataVar_424;
    return (JfgWipeVertex *)(uintptr_t)(u32)ptrs[buf_idx];
}

static inline JfgWipeTri *jfgWipeTriBuffer(s32 buf_idx) {
    const s32 *ptrs = &gEngineDataVar_426;
    return (JfgWipeTri *)(uintptr_t)(u32)ptrs[buf_idx];
}

static inline JfgWipeInterpVert *jfgWipeInterpCur(void) {
    return (JfgWipeInterpVert *)(uintptr_t)(u32)gEngineStateVar_538;
}

static inline JfgWipeInterpVert *jfgWipeInterpDelta(void) {
    return (JfgWipeInterpVert *)(uintptr_t)(u32)gEngineStateVar_539;
}

static inline JfgWipeInterpVert *jfgWipeInterpTarget(void) {
    return (JfgWipeInterpVert *)(uintptr_t)(u32)gEngineStateVar_540;
}

static inline const s16 *jfgWipeCoordTable(s32 coords_addr) {
    return (const s16 *)(uintptr_t)(u32)coords_addr;
}

static inline s32 *jfgFxLineCounts(void) {
    return &gEngineStateVar_544;
}

static inline s32 *jfgFxTinyPrintCounts(void) {
    return &gEngineStateVar_545;
}

static inline JfgDebugLine *jfgFxLineBuffer(s32 buf_idx) {
    u8 *base = (u8 *)&gEngineStateVar_542;
    return (JfgDebugLine *)(void *)(base + (buf_idx * 0x4A0));
}

static inline JfgTinyPrintEntry *jfgFxTinyPrintBuffer(s32 buf_idx) {
    u8 *base = (u8 *)&gEngineStateVar_543;
    return (JfgTinyPrintEntry *)(void *)(base + (buf_idx * 0x240));
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B07_H */
