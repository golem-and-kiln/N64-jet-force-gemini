#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B10_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B10_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, display-list constants, and inline accessors for
 * HUD font windows, string pooling, display-list templates, and text
 * layout in crosshair_5_ops.c, crosshair_6.c, and crosshair_6_ops.c.
 */

#define JFG_FONT_WINDOW_COUNT        8
#define JFG_FONT_STRING_POOL_COUNT   32
#define JFG_FONT_COORD_CENTER        (-0x8000)
#define JFG_FONT_STRING_FREE         0xFFU
#define JFG_FONT_NONE                0xFFU
#define JFG_FONT_WINDOW_ENABLED      0x8000U

#define JFG_FONT_ALIGN_RIGHT         0x1
#define JFG_FONT_ALIGN_BOTTOM        0x2
#define JFG_FONT_ALIGN_HCENTER       0x4
#define JFG_FONT_ALIGN_VCENTER       0x8

#define JFG_FONT_ESCAPE_MARKER       0x80U
#define JFG_FONT_ESCAPE_SPACE        0x0FU
#define JFG_FONT_ASCII_PRINTABLE_MIN 0x20U

#define JFG_FONT_DL_ALLOC_SIZE       0x80
#define JFG_FONT_DL_ALLOC_TAG        ((s32)0xFF0000FFU)
#define JFG_FONT_MAX_LOAD_TEXELS     0x7FF

#define JFG_GFX_DL_CALL              0x06000000U
#define JFG_GFX_COPY_CMDS_2          0x07020010U
#define JFG_GFX_RDPTILESYNC          0xE6000000U
#define JFG_GFX_SETTILESIZE_BASE     0xF2000000U
#define JFG_GFX_LOADBLOCK_BASE       0xF3000000U
#define JFG_GFX_LOADBLOCK_TILE0_HI   0x07000000U
#define JFG_GFX_LOADTILE_FMT_4       0xF5100000U
#define JFG_GFX_LOADTILE_FMT_8       0xF5700000U
#define JFG_GFX_LOADTILE_FMT_16      0xF5180000U
#define JFG_GFX_LOADTILE_FMT_IA4     0xF5900000U
#define JFG_GFX_LOADTILE_FMT_IA4_T1  0xF5900100U
#define JFG_GFX_SETTILE_CI4          0xF5600000U
#define JFG_GFX_SETTILE_CI8          0xF5680000U
#define JFG_GFX_SETTILE_RGBA16       0xF5100000U
#define JFG_GFX_SETTILE_RGBA32       0xF5180000U
#define JFG_GFX_SETTILE_IA4          0xF5800000U
#define JFG_GFX_SETTILE_IA4_T1       0xF5800100U
#define JFG_GFX_SETTILE_IA8          0xF5880000U
#define JFG_GFX_LOADTILE_WORD1       0x07020080U
#define JFG_GFX_SETTILE_TILE0_WORD1  0x00020080U
#define JFG_GFX_SETTILE_TILE1_WORD1  0x01020080U
#define JFG_GFX_SETTIMG_RGBA16_32    0xFD100000U
#define JFG_GFX_SETTIMG_RGBA32       0xFD180000U
#define JFG_GFX_SETTIMG_CI8          0xFD700000U
#define JFG_GFX_SETTIMG_IA4          0xFD900000U
#define JFG_GFX_SETPRIMCOLOR         0xFA000000U
#define JFG_GFX_SETENVCOLOR          0xFB000000U

typedef struct JfgFontString JfgFontString;

/* 40-byte HUD text window descriptor (8 windows starting at Window). */
typedef struct Wave2MemAiJfgFontWindow {
    s16 cursor_x;            /* 0x00 */
    s16 cursor_y;            /* 0x02 */
    s16 x1;                  /* 0x04 */
    s16 y1;                  /* 0x06 */
    s16 x2;                  /* 0x08 */
    s16 y2;                  /* 0x0A */
    s16 width;               /* 0x0C */
    s16 height;              /* 0x0E */
    u8 bg_r;                 /* 0x10 */
    u8 bg_g;                 /* 0x11 */
    u8 bg_b;                 /* 0x12 */
    u8 bg_a;                 /* 0x13 */
    u8 fg_r;                 /* 0x14 */
    u8 fg_g;                 /* 0x15 */
    u8 fg_b;                 /* 0x16 */
    u8 fg_a;                 /* 0x17 */
    u8 shadow_r;             /* 0x18 */
    u8 shadow_g;             /* 0x19 */
    u8 shadow_b;             /* 0x1A */
    u8 shadow_a;             /* 0x1B */
    u8 flags_1C;             /* 0x1C */
    u8 font_id;              /* 0x1D */
    u16 flags_1E;            /* 0x1E */
    u32 reserved_20;         /* 0x20 */
    JfgFontString *strings;  /* 0x24 */
} Wave2MemAiJfgFontWindow;

STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, x1) == 0x04, "JfgFontWindow.x1 offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, width) == 0x0C, "JfgFontWindow.width offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, bg_r) == 0x10, "JfgFontWindow.bg_r offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, fg_r) == 0x14, "JfgFontWindow.fg_r offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, shadow_r) == 0x18, "JfgFontWindow.shadow_r offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, font_id) == 0x1D, "JfgFontWindow.font_id offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, flags_1E) == 0x1E, "JfgFontWindow.flags_1E offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontWindow, strings) == 0x24, "JfgFontWindow.strings offset mismatch");
STATIC_ASSERT(sizeof(Wave2MemAiJfgFontWindow) == 0x28, "JfgFontWindow must be 40 bytes on N64");
#endif

/* 32-byte pooled HUD window string entry (32 entries starting at String). */
struct JfgFontString {
    u8 reserved_00;          /* 0x00 */
    u8 param;                /* 0x01 (0xFF = free; sort key and format number) */
    u16 reserved_02;         /* 0x02 */
    BytePtr text;            /* 0x04 */
    s16 x;                   /* 0x08 */
    s16 y;                   /* 0x0A */
    s16 offset_x;            /* 0x0C */
    s16 offset_y;            /* 0x0E */
    u8 fg_r;                 /* 0x10 */
    u8 fg_g;                 /* 0x11 */
    u8 fg_b;                 /* 0x12 */
    u8 fg_a;                 /* 0x13 */
    u8 shadow_r;             /* 0x14 */
    u8 shadow_g;             /* 0x15 */
    u8 shadow_b;             /* 0x16 */
    u8 shadow_a;             /* 0x17 */
    u8 flags_18;             /* 0x18 */
    u8 font_id;              /* 0x19 */
    u16 flags_1A;            /* 0x1A */
    JfgFontString *next;     /* 0x1C */
};

STATIC_ASSERT(offsetof(JfgFontString, param) == 0x01, "JfgFontString.param offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgFontString) == 0x20, "JfgFontString must be 32 bytes on N64");
STATIC_ASSERT(offsetof(JfgFontString, text) == 0x04, "JfgFontString.text offset mismatch");
STATIC_ASSERT(offsetof(JfgFontString, x) == 0x08, "JfgFontString.x offset mismatch");
STATIC_ASSERT(offsetof(JfgFontString, fg_r) == 0x10, "JfgFontString.fg_r offset mismatch");
STATIC_ASSERT(offsetof(JfgFontString, next) == 0x1C, "JfgFontString.next offset mismatch");
#endif

/* 16-byte font descriptor entry (array pointed to by Font). */
typedef struct Wave2MemAiJfgFontInfo {
    u8 width;                /* 0x00 */
    u8 height;               /* 0x01 */
    u8 x_spacing;            /* 0x02 */
    u8 y_spacing;            /* 0x03 */
    u32 rom_offset;          /* 0x04 */
    s16 char_data_size;      /* 0x08 */
    u16 format;              /* 0x0A */
    JfgGfxCommand *dl_cmds;  /* 0x0C */
} Wave2MemAiJfgFontInfo;

STATIC_ASSERT(offsetof(Wave2MemAiJfgFontInfo, rom_offset) == 0x04, "JfgFontInfo.rom_offset offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontInfo, format) == 0x0A, "JfgFontInfo.format offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave2MemAiJfgFontInfo, dl_cmds) == 0x0C, "JfgFontInfo.dl_cmds offset mismatch");
STATIC_ASSERT(sizeof(Wave2MemAiJfgFontInfo) == 0x10, "JfgFontInfo must be 16 bytes on N64");
#endif

/* 5-byte gradient/noise band descriptor in gEngineDataVar_475 (terminated by x_offset < 0). */
typedef struct JfgFontBgBand {
    s8 x_offset;             /* 0x00 */
    s8 y1_anchor;            /* 0x01 (0 = relative to y1, nonzero = relative to y2) */
    s8 y1_offset;            /* 0x02 */
    s8 y2_anchor;            /* 0x03 (0 = relative to y1, nonzero = relative to y2) */
    s8 y2_offset;            /* 0x04 */
} JfgFontBgBand;

STATIC_ASSERT(sizeof(JfgFontBgBand) == 5, "JfgFontBgBand must be 5 bytes");

/* Paired 16-byte RDP snippet block around gEngineDataVar_470. */
typedef struct Wave2MemAiJfgFontBgGfxBlock {
    JfgGfxCommand snippet_00[2]; /* 0x00..0x0F: gEngineDataVar_470 */
    JfgGfxCommand bg_rect[2];    /* 0x10..0x1F: background fill snippet */
} Wave2MemAiJfgFontBgGfxBlock;

STATIC_ASSERT(sizeof(Wave2MemAiJfgFontBgGfxBlock) == 0x20, "JfgFontBgGfxBlock must be 32 bytes");

static inline Wave2MemAiJfgFontWindow *jfgFontWindows(void) {
    return (Wave2MemAiJfgFontWindow *)(void *)&Window;
}

static inline JfgFontString *jfgFontStrings(void) {
    return (JfgFontString *)(void *)&String;
}

static inline const u8 *jfgFontDxTable(s32 font_id) {
    const u32 *tables = &dxTable;
    return (const u8 *)(uintptr_t)tables[font_id];
}

static inline const s32 *jfgFontPow10Table(void) {
    return &gEngineDataVar_474;
}

static inline const JfgFontBgBand *jfgFontBgBands(void) {
    return (const JfgFontBgBand *)(const void *)&gEngineDataVar_475;
}

static inline const u8 *jfgFontAsciiToGlyphMap(void) {
    return (const u8 *)(const void *)&gEngineDataVar_476;
}

static inline const Wave2MemAiJfgFontBgGfxBlock *jfgFontBgGfxBlock(void) {
    return (const Wave2MemAiJfgFontBgGfxBlock *)(const void *)&gEngineDataVar_470;
}

static inline u32 jfgFontKseg0ToPhys(const void *ptr) {
    return (u32)(uintptr_t)ptr + 0x80000000U;
}

static inline u32 jfgFontAddressU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline BytePtr jfgFontTextFromAddr(s32 addr) {
    return (BytePtr)(uintptr_t)(u32)addr;
}

static inline void jfgFontPrintCombined(BytePtr *dl_cursor, Wave2MemAiJfgFontWindow *win) {
    ai_helper_22(dl_cursor, win, (s32)(intptr_t)combineBuffer, 0);
}

static inline void jfgFontEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgFontWriteGfxCmd(JfgGfxCommand **cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = *cursor;

    cmd->word0 = word0;
    cmd->word1 = word1;
    *cursor = cmd + 1;
}

static inline void jfgFontCopy2Gfx(JfgGfxCommand *dst, const void *src_raw) {
    const JfgGfxCommand *src = (const JfgGfxCommand *)src_raw;

    dst[0] = src[0];
    dst[1] = src[1];
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B10_H */
