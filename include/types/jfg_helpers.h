#ifndef TYPES_JFG_HELPERS_H
#define TYPES_JFG_HELPERS_H

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"

static inline f32 Jfg_BitwiseF32(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline u32 Jfg_BitwiseU32(f32 val) {
    u32 out = 0U;
    memcpy(&out, &val, sizeof(out));
    return out;
}

static inline s32 Jfg_BitwiseS32(f32 val) {
    s32 out = 0;
    memcpy(&out, &val, sizeof(out));
    return out;
}

static inline f64 Jfg_BitwiseF64(u64 bits) {
    f64 out = 0.0;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 Jfg_FormatBuffer(OpaquePtr dst, OpaquePtr fmt, ...) {
    va_list ap;
    s32 n;
    va_start(ap, fmt);
    n = vsprintf((char *)dst, (const char *)fmt, ap);
    va_end(ap);
    return n;
}

static inline s32 Jfg_FormatBufferVa(OpaquePtr dst, OpaquePtr fmt, OpaquePtr args) {
    (void)args;
    if (dst == NULL || fmt == NULL) {
        return 0;
    }
    return sprintf((char *)dst, "%s", (const char *)fmt);
}

static inline s32 Jfg_MaskEq(u32 val, u32 mask, u32 expected) {
    return (val & mask) == expected;
}

static inline void Jfg_Bcopy(OpaquePtr src, OpaquePtr dst, s32 len) {
    if (src != NULL && dst != NULL && len > 0) {
        memmove(dst, src, (size_t)len);
    }
}

static inline void Jfg_Bzero(OpaquePtr dst, s32 len) {
    if (dst != NULL && len > 0) {
        memset(dst, 0, (size_t)len);
    }
}

static inline s32 Jfg_Bcmp(OpaquePtr a, OpaquePtr b, s32 len) {
    if (len <= 0 || a == NULL || b == NULL) {
        return 0;
    }
    return memcmp(a, b, (size_t)len);
}

#endif /* TYPES_JFG_HELPERS_H */
