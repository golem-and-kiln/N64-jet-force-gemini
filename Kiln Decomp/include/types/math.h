#ifndef TYPES_MATH_H
#define TYPES_MATH_H

#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;
STATIC_ASSERT(sizeof(Vec2f) == 8, "Vec2f must be 8 bytes");

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
STATIC_ASSERT(sizeof(Vec3f) == 12, "Vec3f must be 12 bytes");

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
STATIC_ASSERT(sizeof(Vec3s) == 6, "Vec3s must be 6 bytes");

typedef struct Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4f;
STATIC_ASSERT(sizeof(Vec4f) == 16, "Vec4f must be 16 bytes");

typedef struct Quat4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat4f;
STATIC_ASSERT(sizeof(Quat4f) == 16, "Quat4f must be 16 bytes");

typedef struct Mtx44 {
    f32 m[4][4];
} Mtx44;
STATIC_ASSERT(sizeof(Mtx44) == 64, "Mtx44 must be 64 bytes");

typedef struct BBox3f {
    Vec3f min;
    Vec3f max;
} BBox3f;
STATIC_ASSERT(sizeof(BBox3f) == 24, "BBox3f must be 24 bytes");

typedef struct ColorRGBA8 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA8;
STATIC_ASSERT(sizeof(ColorRGBA8) == 4, "ColorRGBA8 must be 4 bytes");

#endif /* TYPES_MATH_H */
