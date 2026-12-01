#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B06_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B06_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"

#define JFG_FX_LINE_BANK_COUNT      2
#define JFG_FX_LINE_MAX_COUNT       0x94
#define JFG_FX_TINY_TEXT_MAX_COUNT  0x10
#define JFG_FX_TINY_TEXT_MAX_CHARS  0x20
#define JFG_FX_TINY_FONT_HEIGHT     6

#define JFG_FX_LINE_MODE_MASK             0x0F
#define JFG_FX_LINE_FLAG_RED_HIGHLIGHT    0x10
#define JFG_FX_LINE_FLAG_DOUBLE_GREEN     0x20
#define JFG_FX_LINE_FLAG_FLIP_PATTERN_X   0x40
#define JFG_FX_LINE_FLAG_DIM_GREEN        0x80

#define JFG_FX_PATTERN_A_LEN 0x12
#define JFG_FX_PATTERN_B_LEN 0x10
#define JFG_FX_PATTERN_C_LEN 0x0F
#define JFG_FX_PATTERN_D_LEN 0x0F

typedef enum JfgFxLineMode {
    JFG_FX_LINE_AXIS = 0,
    JFG_FX_LINE_HBAR3 = 1,
    JFG_FX_LINE_DIAG = 2,
    JFG_FX_LINE_BRUSH3 = 3,
    JFG_FX_LINE_PATTERN_A = 4,
    JFG_FX_LINE_PATTERN_B = 5,
    JFG_FX_LINE_PATTERN_C = 6,
    JFG_FX_LINE_PATTERN_D = 7,
    JFG_FX_LINE_SHADED_GREEN_WHITE = 8,
    JFG_FX_LINE_SHADED_GREEN_DARK = 9,
    JFG_FX_LINE_SHADED_RED_WHITE = 10,
    JFG_FX_LINE_SHADED_RED_DARK = 11,
    JFG_FX_LINE_AA_C = 12,
    JFG_FX_LINE_AA_D = 13,
    JFG_FX_LINE_DIGITAL_NUM = 14,
    JFG_FX_LINE_SHADED_BLUE_WHITE = 15
} JfgFxLineMode;

typedef enum JfgFxTinyGlyphId {
    JFG_FX_GLYPH_DOT = 0x0A,
    JFG_FX_GLYPH_L = 0x0B,
    JFG_FX_GLYPH_O = 0x0C,
    JFG_FX_GLYPH_C = 0x0D,
    JFG_FX_GLYPH_K = 0x0E,
    JFG_FX_GLYPH_MINUS = 0x0F,
    JFG_FX_GLYPH_HASH = 0x10
} JfgFxTinyGlyphId;

/* Queued screen-space line/effect primitive (8 bytes per entry, 148 entries per buffer bank). */
typedef struct JfgFxLineEntry {
    s16 x0;
    s16 x1;
    union {
        s32 y_packed;
        struct {
            u8 y_bytes[3];
            s8 mode_flags;
        } parts;
    } y_info;
} JfgFxLineEntry;

STATIC_ASSERT(sizeof(JfgFxLineEntry) == 8, "JfgFxLineEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgFxLineEntry, x0) == 0x00, "JfgFxLineEntry.x0 offset mismatch");
STATIC_ASSERT(offsetof(JfgFxLineEntry, x1) == 0x02, "JfgFxLineEntry.x1 offset mismatch");
STATIC_ASSERT(offsetof(JfgFxLineEntry, y_info.y_packed) == 0x04, "JfgFxLineEntry.y_packed offset mismatch");
STATIC_ASSERT(offsetof(JfgFxLineEntry, y_info.parts.mode_flags) == 0x07, "JfgFxLineEntry.mode_flags offset mismatch");

typedef struct JfgFxLineBank {
    JfgFxLineEntry entries[JFG_FX_LINE_MAX_COUNT];
} JfgFxLineBank;

STATIC_ASSERT(sizeof(JfgFxLineBank) == 0x4A0, "JfgFxLineBank must be 0x4A0 bytes");

/* Queued tiny-font text string (36 bytes per entry, 16 entries per buffer bank). */
typedef struct JfgFxTinyTextEntry {
    s16 x;
    s16 y;
    u8 text[JFG_FX_TINY_TEXT_MAX_CHARS];
} JfgFxTinyTextEntry;

STATIC_ASSERT(sizeof(JfgFxTinyTextEntry) == 0x24, "JfgFxTinyTextEntry must be 0x24 bytes");
STATIC_ASSERT(offsetof(JfgFxTinyTextEntry, x) == 0x00, "JfgFxTinyTextEntry.x offset mismatch");
STATIC_ASSERT(offsetof(JfgFxTinyTextEntry, y) == 0x02, "JfgFxTinyTextEntry.y offset mismatch");
STATIC_ASSERT(offsetof(JfgFxTinyTextEntry, text) == 0x04, "JfgFxTinyTextEntry.text offset mismatch");

typedef struct JfgFxTinyTextBank {
    JfgFxTinyTextEntry entries[JFG_FX_TINY_TEXT_MAX_COUNT];
} JfgFxTinyTextBank;

STATIC_ASSERT(sizeof(JfgFxTinyTextBank) == 0x240, "JfgFxTinyTextBank must be 0x240 bytes");

/* Relative pixel offset entry for fixed crosshair/reticle sprite patterns. */
typedef struct JfgFxPatternPoint {
    s8 dx;
    s8 dy;
} JfgFxPatternPoint;

STATIC_ASSERT(sizeof(JfgFxPatternPoint) == 2, "JfgFxPatternPoint must be 2 bytes");

static inline JfgFxLineBank *fxLineBankPtr(s32 buf_idx) {
    OpaquePtr raw = &gEngineStateVar_542;
    JfgFxLineBank *banks = raw;
    return &banks[buf_idx];
}

static inline JfgFxTinyTextBank *fxTinyTextBankPtr(s32 buf_idx) {
    OpaquePtr raw = &gEngineStateVar_543;
    JfgFxTinyTextBank *banks = raw;
    return &banks[buf_idx];
}

static inline s32 *fxLineCountPtr(s32 buf_idx) {
    OpaquePtr raw = &gEngineStateVar_544;
    s32 *counts = raw;
    return &counts[buf_idx];
}

static inline s32 *fxTinyTextCountPtr(s32 buf_idx) {
    OpaquePtr raw = &gEngineStateVar_545;
    s32 *counts = raw;
    return &counts[buf_idx];
}

static inline const JfgFxPatternPoint *fxPatternTablePtr(OpaquePtr base) {
    return base;
}

static inline const u8 *fxTinyFontWidthsPtr(void) {
    OpaquePtr raw = &gEngineDataVar_448;
    return raw;
}

static inline const u16 *fxTinyFontOffsetsPtr(void) {
    OpaquePtr raw = &gEngineDataVar_449;
    return raw;
}

static inline const u8 *fxTinyFontBitmapPtr(void) {
    OpaquePtr raw = &gEngineDataVar_447;
    return raw;
}

static inline u16 *fxCurrentScreenPixels(void) {
    OpaquePtr raw = currentScreen;
    return raw;
}

static inline u32 fxScreenHandleU32(void) {
    OpaquePtr raw = currentScreen;
    return (u32)(uintptr_t)raw;
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B06_H */
