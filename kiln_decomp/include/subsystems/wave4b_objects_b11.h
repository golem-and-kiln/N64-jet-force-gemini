#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B11_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B11_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/objects/props_7_extra.c (batch wave4b_objects_b11).
 */

#define JFG_TRACK_POLY_SKIP_FLAG        0x0040U
#define JFG_TRACK_HIT_FLAG_PRIMARY      0x01U
#define JFG_TRACK_HIT_FLAG_FLOOR_MASK   0x12U
#define JFG_TRACK_HIT_FLAG_CEIL_MASK    0x48U
#define JFG_TRACK_HIT_FLAG_STUCK_LIMIT  0x80U
#define JFG_TRACK_SURFACE_TYPE_SPECIAL  3U

#define JFG_TRACK_MAX_PART_SUBITERS     11
#define JFG_TRACK_MAX_PASS_ITERS        11
#define JFG_TRACK_MASK_PASS_OVERFLOW    0xFFFF0000U
#define JFG_TRACK_MASK_CRUSH_CONFLICT   0x11110000U

/* 40-byte per-part track collision intersection record populated by trackGetPlayerIntersect. */
typedef struct JfgTrackHitInfo {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f hit_normal;           /* 0x04..0x0F */
    Vec3f plane_normal;         /* 0x10..0x1B */
    f32 dist_sq;                /* 0x1C */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
} JfgTrackHitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTrackHitInfo) == 0x28, "JfgTrackHitInfo must be 40 bytes");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, hit_normal) == 0x04, "JfgTrackHitInfo.hit_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, plane_normal) == 0x10, "JfgTrackHitInfo.plane_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, dist_sq) == 0x1C, "JfgTrackHitInfo.dist_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, surface_flags) == 0x20, "JfgTrackHitInfo.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, surface_type) == 0x24, "JfgTrackHitInfo.surface_type offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, hit_flags) == 0x25, "JfgTrackHitInfo.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, ceiling_flag) == 0x26, "JfgTrackHitInfo.ceiling_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackHitInfo, hit_sub_type) == 0x27, "JfgTrackHitInfo.hit_sub_type offset mismatch");
#endif

static inline OpaquePtr jfgTrackIgnoreObjFromWord(s32 obj_addr) {
    return (OpaquePtr)(intptr_t)obj_addr;
}

static inline Vec3f *jfgTrackVec3ArrayFromWord(s32 vec_addr) {
    return (Vec3f *)(intptr_t)vec_addr;
}

static inline Vec3f *jfgTrackVec3ArrayFromFloats(f32 *floats) {
    OpaquePtr raw = floats;
    return raw;
}

static inline JfgTrackHitInfo *jfgTrackHitArrayFromWord(s32 hit_addr) {
    return (JfgTrackHitInfo *)(intptr_t)hit_addr;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B11_H */
