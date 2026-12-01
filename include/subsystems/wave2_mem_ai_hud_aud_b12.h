#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B12_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B12_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/* Debug spacing control markers emitted by vsprintf when spacing codes are enabled. */
#define JFG_PRINTF_SPACE_START      0x84U
#define JFG_PRINTF_SPACE_END        0x83U

#define JFG_PRINTF_DEFAULT_PREC     6
#define JFG_PRINTF_NULL_STR_LEN     6
#define JFG_PRINTF_DIGIT_BUF_SIZE   64
#define JFG_PRINTF_FLOAT_SIGN_MASK  0x80000000U

typedef union JfgFloatBits {
    f32 f;
    u32 u;
} JfgFloatBits;

STATIC_ASSERT(sizeof(JfgFloatBits) == 4, "JfgFloatBits must be 4 bytes");

/* Working formatting context for clean-room vsprintf conversion and loop state. */
typedef struct JfgPrintfCtx {
    BytePtr dst;
    BytePtr fmt;
    s32 *arg_cursor;
    s32 written_len;
    s32 width;
    s32 precision;
    s32 left_align;
    s32 force_sign;
    s32 space_sign;
    s32 alt_form;
    u8 pad_char;
    u8 spec_char;
    s32 len_long_long;
    s32 len_long;
    s32 len_short;
    f32 last_exp_scale;
    s32 last_exponent;
} JfgPrintfCtx;

static inline s32 jfgPrintfReadS32(s32 **cursor) {
    s32 val = **cursor;
    (*cursor)++;
    return val;
}

static inline u32 jfgPrintfReadU32(s32 **cursor) {
    u32 val = (u32)(**cursor);
    (*cursor)++;
    return val;
}

static inline u64 jfgPrintfReadU64(s32 **cursor) {
    s32 *cur = *cursor;
    u32 hi;
    u32 lo;

    if (((uintptr_t)cur & 7U) != 0U) {
        cur++;
    }
    hi = (u32)cur[0];
    lo = (u32)cur[1];
    *cursor = cur + 2;
    return ((u64)hi << 32) | (u64)lo;
}

static inline OpaquePtr jfgPrintfReadPtr(s32 **cursor) {
    u32 raw_addr = (u32)(**cursor);
    (*cursor)++;
    return (OpaquePtr)(uintptr_t)raw_addr;
}

static inline s32 jfgPrintfFloatIsNegative(f32 value) {
    JfgFloatBits bits;
    bits.f = value;
    return (bits.u & JFG_PRINTF_FLOAT_SIGN_MASK) != 0U;
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B12_H */
