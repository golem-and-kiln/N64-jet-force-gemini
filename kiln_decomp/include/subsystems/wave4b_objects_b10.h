#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B10_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B10_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_enums.h"
#include "game_api.h"

/*
 * Typed scene-render, player weapon overlay, and track-intersection
 * structures, constants, and zero-cast ABI adapters for:
 *   - src/game/objects/props_7.c
 *   - src/game/objects/props_7_ext.c
 */

/* Track intersection query constants (trackGetIntersect). */
#define JFG_INTERSECT_FLAG_EDGE         0x10U
#define JFG_INTERSECT_FLAG_SINGLE_PASS  0x40U
#define JFG_INTERSECT_MAX_ITERATIONS    6

/* Scene pass constants (objects_helper_35, objects_helper_36). */
#define JFG_MAX_VISIBLE_BLOCKS          144
#define JFG_BLOCK_RENDER_MODE_OPAQUE    0x10000000
#define JFG_BLOCK_RENDER_MODE_WATER     0x20000000
#define JFG_BLOCK_RENDER_MODE_TRANS     4

#define JFG_OBJ_FLAG_TRANSPARENT        0x0004
#define JFG_OBJ_FLAG_OVERLAY_PASS       0x0008
#define JFG_OBJ_FLAG_OPAQUE_MASK        0x000C
#define JFG_OBJ_FLAG_SPECIAL_DRAW       0x0200

#define JFG_SHADOW_FLAG_HAS_PARENT      0x18U
#define JFG_ALPHA_OPAQUE                0xFFU

#define JFG_OBJ_TYPE_PLAYER             1
#define JFG_OBJ_TYPE_SPECIAL_24         0x24
#define JFG_OBJ_TYPE_SPECIAL_8E         0x8E
#define JFG_MODEL_ID_RACING_FIRST       0x1FB

#define JFG_WEAPON_DRAW_BIT_SHIFT       6U
#define JFG_WEAPON_DRAW_MASK_SHIFT      26U

#define JFG_RUNLINK_MOD_WATER           1
#define JFG_RUNLINK_MOD_EFFECTS_8       8
#define JFG_RUNLINK_MOD_EFFECTS_10      0x0A

#define JFG_RCP_TRACE_LINE_START        0x63C
#define JFG_RCP_TRACE_LINE_LIGHT        0x650
#define JFG_RCP_TRACE_LINE_OPAQUE_1     0x683
#define JFG_RCP_TRACE_LINE_SHADOWS      0x68F
#define JFG_RCP_TRACE_LINE_OPAQUE_2     0x6A3
#define JFG_RCP_TRACE_LINE_OVERLAY      0x6AF
#define JFG_RCP_TRACE_LINE_BLOCKS_TRANS 0x6BF
#define JFG_RCP_TRACE_LINE_WATER_PASS   0x6CD
#define JFG_RCP_TRACE_LINE_POST_WATER   0x6E8
#define JFG_RCP_TRACE_LINE_RIPPLES      0x6F0
#define JFG_RCP_TRACE_LINE_TRANS_OBJ    0x707
#define JFG_RCP_TRACE_LINE_PARTICLES    0x725
#define JFG_RCP_TRACE_LINE_PLAYER_FX    0x731
#define JFG_RCP_TRACE_LINE_END          0x736

/* 40-byte track intersection output struct populated by trackGetIntersect. */
typedef struct JfgTrackIntersectHit {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    f32 plane_normal_x;               /* 0x10 */
    f32 plane_normal_y;               /* 0x14 */
    f32 plane_normal_z;               /* 0x18 */
    f32 hit_dist;               /* 0x1C */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
} JfgTrackIntersectHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTrackIntersectHit) == 0x28, "JfgTrackIntersectHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, normal) == 0x04, "JfgTrackIntersectHit.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, plane_normal_x) == 0x10, "JfgTrackIntersectHit.plane_normal_x offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, hit_dist) == 0x1C, "JfgTrackIntersectHit.hit_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, surface_flags) == 0x20, "JfgTrackIntersectHit.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, surface_type) == 0x24, "JfgTrackIntersectHit.surface_type offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, hit_flags) == 0x25, "JfgTrackIntersectHit.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, ceiling_flag) == 0x26, "JfgTrackIntersectHit.ceiling_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectHit, hit_sub_type) == 0x27, "JfgTrackIntersectHit.hit_sub_type offset mismatch");
#endif

/* Loaded track header slice read by scene visibility sorting. */
typedef struct JfgRenderTrackHeader {
    u8 reserved_00[0x1A];       /* 0x00..0x19 */
    s16 block_count;            /* 0x1A */
} JfgRenderTrackHeader;

STATIC_ASSERT(offsetof(JfgRenderTrackHeader, block_count) == 0x1A, "JfgRenderTrackHeader.block_count offset mismatch");

/* Loaded level header slice read by scene pass dispatch. */
typedef struct JfgRenderLevelHeader {
    u8 reserved_00[0xF2];       /* 0x00..0xF1 */
    s8 has_water_pass;          /* 0xF2 */
} JfgRenderLevelHeader;

STATIC_ASSERT(offsetof(JfgRenderLevelHeader, has_water_pass) == 0xF2, "JfgRenderLevelHeader.has_water_pass offset mismatch");

/* Object shadow/attachment descriptor at obj->shadow_info (+0x50). */
typedef struct JfgObjShadowInfo {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 flags_0C;                /* 0x0C */
    u8 reserved_0D[0x0F];       /* 0x0D..0x1B */
    OpaquePtr secondary_shadow; /* 0x1C */
} JfgObjShadowInfo;

STATIC_ASSERT(offsetof(JfgObjShadowInfo, flags_0C) == 0x0C, "JfgObjShadowInfo.flags_0C offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjShadowInfo, secondary_shadow) == 0x1C, "JfgObjShadowInfo.secondary_shadow offset mismatch");
#endif

/* Held weapon state slice accessed by objects_helper_35. */
typedef struct JfgPlayerWeaponState {
    u8 reserved_00[0x620];      /* 0x00..0x61F */
    u32 flags_620;              /* 0x620 */
} JfgPlayerWeaponState;

STATIC_ASSERT(offsetof(JfgPlayerWeaponState, flags_620) == 0x620, "JfgPlayerWeaponState.flags_620 offset mismatch");

/* Player state slice accessed by objects_helper_35. */
typedef struct Wave4bObjectsJfgPlayerCtrlState {
    u8 reserved_00[0x564];              /* 0x00..0x563 */
    JfgPlayerWeaponState *weapon_state; /* 0x564 */
} Wave4bObjectsJfgPlayerCtrlState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgPlayerCtrlState, weapon_state) == 0x564, "JfgPlayerCtrlState.weapon_state offset mismatch");
#endif

/* Object instance slice used by scene rendering passes in props_7.c. */
typedef struct JfgRenderObject {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 flags_06;                   /* 0x06 */
    u8 reserved_08[0x26];           /* 0x08..0x2D */
    s16 block_id;                   /* 0x2E */
    u8 reserved_30[0x09];           /* 0x30..0x38 */
    u8 alpha;                       /* 0x39 */
    u8 reserved_3A[0x0E];           /* 0x3A..0x47 */
    s16 obj_type;                   /* 0x48 */
    s16 model_id;                   /* 0x4A */
    u8 reserved_4C[0x04];           /* 0x4C..0x4F */
    JfgObjShadowInfo *shadow_info;  /* 0x50 */
    u8 reserved_54[0x04];           /* 0x54..0x57 */
    OpaquePtr ripple_ptr;           /* 0x58 */
    OpaquePtr subpart_ptr;          /* 0x5C */
    u8 reserved_60[0x08];           /* 0x60..0x67 */
    Wave4bObjectsJfgPlayerCtrlState *player_state; /* 0x68 */
    u8 reserved_6C[0x26];           /* 0x6C..0x91 */
    u8 defer_shadow;                /* 0x92 */
} JfgRenderObject;

STATIC_ASSERT(offsetof(JfgRenderObject, flags_06) == 0x06, "JfgRenderObject.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, block_id) == 0x2E, "JfgRenderObject.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, alpha) == 0x39, "JfgRenderObject.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, obj_type) == 0x48, "JfgRenderObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, model_id) == 0x4A, "JfgRenderObject.model_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRenderObject, shadow_info) == 0x50, "JfgRenderObject.shadow_info offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, ripple_ptr) == 0x58, "JfgRenderObject.ripple_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, subpart_ptr) == 0x5C, "JfgRenderObject.subpart_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, player_state) == 0x68, "JfgRenderObject.player_state offset mismatch");
STATIC_ASSERT(offsetof(JfgRenderObject, defer_shadow) == 0x92, "JfgRenderObject.defer_shadow offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h signatures and globals. */

static inline f32 jfgPackPtrBitsF32(const void *ptr) {
    u32 addr_bits = (u32)(uintptr_t)ptr;
    f32 result = 0.0f;
    memcpy(&result, &addr_bits, sizeof(result));
    return result;
}

static inline OpaquePtr jfgObjWordToOpaque(s32 obj_word) {
    return (OpaquePtr)(intptr_t)obj_word;
}

static inline JfgRenderTrackHeader *jfgGetRenderTrack(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline JfgRenderLevelHeader *jfgGetRenderLevel(void) {
    return (JfgRenderLevelHeader *)(uintptr_t)level;
}

static inline JfgRenderObject **jfgGetRenderObjectListBuffer(void) {
    OpaquePtr raw = generalBuffer;
    return raw;
}

static inline u8 *jfgGetTrackVisibleBlocks(void) {
    /* TODO: trackVisibleBlocks (0x800F31E0) and gEngineStateVar_128 (0x800F31E1) form a 128-byte visibility array. */
    return (u8 *)(void *)&trackVisibleBlocks;
}

static inline JfgRenderObject **jfgGetPlayerObjList(s32 *out_count) {
    return (JfgRenderObject **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline JfgRenderObject *jfgGetRenderObjectByIndex(s32 obj_idx) {
    OpaquePtr raw = objGetObject(obj_idx);
    return raw;
}

static inline s32 jfgIsObjVisibleInBlock(JfgRenderObject *obj) {
    OpaquePtr raw = obj;
    return objects_helper_43(raw);
}

static inline void jfgInitMainTexDP(void) {
    (void)texDPInit((BytePtr *)(void *)&gEngineStateVar_109);
}

static inline void jfgRcpTraceMarker(const s32 *label, s32 line_no) {
    diRcpTrace((s32)gEngineStateVar_109, (s32)(intptr_t)label, line_no);
}

static inline void jfgPrintRenderObject(JfgRenderObject *obj) {
    objPrintObject(
        (BytePtr *)(void *)&gEngineStateVar_109,
        (BytePtr *)(void *)&gEngineStateVar_110,
        (BytePtr *)(void *)&gEngineStateVar_111,
        obj
    );
}

static inline void jfgDrawPlayerEffectsObj(JfgRenderObject *obj) {
    objDrawPlayerEffects(
        (BytePtr *)(void *)&gEngineStateVar_109,
        (BytePtr *)(void *)&gEngineStateVar_110,
        obj
    );
}

static inline void jfgDrawObjWakeRipple(OpaquePtr ripple) {
    wakeDrawRipple(ripple, (BytePtr *)(void *)&gEngineStateVar_109);
}

static inline void jfgDrawLevelFx(void) {
    fxDrawLevelEffects(
        (s32)(intptr_t)&gEngineStateVar_109,
        (s32)(intptr_t)&gEngineStateVar_110,
        (s32)(intptr_t)&gEngineStateVar_111,
        (s32)(intptr_t)&gEngineStateVar_112
    );
}

static inline void jfgDrawParticlePass(void) {
    partDraw((BytePtr *)(void *)&gEngineStateVar_109, (s32)(intptr_t)&gEngineStateVar_110);
}

static inline void jfgDrawPlayerHeldItems(void) {
    objects_helper_35(
        (BytePtr *)(void *)&gEngineStateVar_109,
        (s32 *)(void *)&gEngineStateVar_110,
        (s32 *)(void *)&gEngineStateVar_111
    );
}

static inline void jfgTrapDrawWeapon(
    JfgRenderObject *player_obj,
    JfgPlayerWeaponState *weapon_state,
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 *vtx_cursor
) {
    /* TODO: binary passes (player_obj, weapon_state, dl_cursor, mtx_cursor, vtx_cursor) to runlink stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)mtx_cursor;
    (void)vtx_cursor;
    TrapDanglingJump(player_obj, (s32 *)(void *)weapon_state, jfgPackPtrBitsF32(dl_cursor));
}

static inline void jfgTrapLevelPassInit(s32 render_count, JfgRenderObject **render_list) {
    /* TODO: binary passes (render_count, render_list) to runlink stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(intptr_t)render_count, (s32 *)(void *)render_list, 0.0f);
}

static inline void jfgTrapDrawModulePass3(void) {
    /* TODO: binary passes (&gEngineStateVar_109, &gEngineStateVar_110, &gEngineStateVar_111) to runlink stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump(&gEngineStateVar_109, (s32 *)(void *)&gEngineStateVar_110, jfgPackPtrBitsF32(&gEngineStateVar_111));
}

static inline void jfgTrapDrawModule10Pass(void) {
    /* TODO: binary passes (&gEngineStateVar_109, &gEngineStateVar_111) to runlink stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump(&gEngineStateVar_109, (s32 *)(void *)&gEngineStateVar_111, 0.0f);
}

static inline void jfgTrapDrawSpecialObj3(JfgRenderObject *obj) {
    /* TODO: binary passes (&gEngineStateVar_109, &gEngineStateVar_110, obj) to runlink stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump(&gEngineStateVar_109, (s32 *)(void *)&gEngineStateVar_110, jfgPackPtrBitsF32(obj));
}

static inline void jfgTrapDrawSpecialObj4(JfgRenderObject *obj) {
    /* TODO: binary passes (&gEngineStateVar_109, &gEngineStateVar_110, &gEngineStateVar_111, obj) to runlink stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)obj;
    TrapDanglingJump(&gEngineStateVar_109, (s32 *)(void *)&gEngineStateVar_110, jfgPackPtrBitsF32(&gEngineStateVar_111));
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B10_H */
