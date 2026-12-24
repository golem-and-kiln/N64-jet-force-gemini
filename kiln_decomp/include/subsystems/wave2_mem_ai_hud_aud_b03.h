#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B03_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"

/*
 * Typed structures and constants for wake/trail effect setup (ai_navigation.c)
 * and screen-clear/fade transitions (ai_navigation_helpers.c).
 */

#define JFG_WAKE_MM_TAG             0xFFFF
#define JFG_WAKE_TRI_CMD            0x40
#define JFG_WAKE_POLY_HEIGHT_FLAGS  0x2000

#define JFG_CLEAR_FLAG_FADE_OUT     0x80U
#define JFG_CLEAR_FLAG_PING_PONG    0x40U
#define JFG_CLEAR_FLAG_MODE_MASK    0x3FU
#define JFG_CLEAR_HOLD_INFINITE     0xFFFFU
#define JFG_CLEAR_MAX_DELTA         5

#define JFG_GFX_CMD_DL_HEAD             0x06000000U
#define JFG_GFX_CMD_SETPRIMCOLOR        0xFA000000U
#define JFG_GFX_CMD_SETCOMBINE_SOLID_HI 0xFCFFFFFFU
#define JFG_GFX_CMD_SETCOMBINE_SOLID_LO 0xFFFDF6FBU
#define JFG_GFX_CMD_FILLRECT_HEAD       0xF6000000U

/* Texture header returned by texLoadTexture (dimensions and animation flags). */
typedef struct Wave2MemAiJfgTextureHeader {
    u8 width;
    u8 height;
    u8 reserved_02[4];
    s16 flags;
    u8 reserved_08[0x0A];
    u16 anim_limit;
} Wave2MemAiJfgTextureHeader;
STATIC_ASSERT(offsetof(Wave2MemAiJfgTextureHeader, width) == 0x00, "JfgTextureHeader.width offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgTextureHeader, height) == 0x01, "JfgTextureHeader.height offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgTextureHeader, flags) == 0x06, "JfgTextureHeader.flags offset mismatch");
STATIC_ASSERT(offsetof(Wave2MemAiJfgTextureHeader, anim_limit) == 0x12, "JfgTextureHeader.anim_limit offset mismatch");

/* Rareware 10-byte compressed vertex (position + RGBA color). */
typedef struct JfgWakeVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgWakeVtx;
STATIC_ASSERT(sizeof(JfgWakeVtx) == 0x0A, "JfgWakeVtx must be 10 bytes");
STATIC_ASSERT(offsetof(JfgWakeVtx, r) == 0x06, "JfgWakeVtx.r offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeVtx, g) == 0x07, "JfgWakeVtx.g offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeVtx, b) == 0x08, "JfgWakeVtx.b offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeVtx, a) == 0x09, "JfgWakeVtx.a offset mismatch");

/* Rareware 16-byte textured triangle command (cmd + 3 vertex indices + 3 UV pairs). */
typedef struct JfgWakeTri {
    u8 cmd;
    u8 v0;
    u8 v1;
    u8 v2;
    s16 s0;
    s16 t0;
    s16 s1;
    s16 t1;
    s16 s2;
    s16 t2;
} JfgWakeTri;
STATIC_ASSERT(sizeof(JfgWakeTri) == 0x10, "JfgWakeTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgWakeTri, s0) == 0x04, "JfgWakeTri.s0 offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTri, s1) == 0x08, "JfgWakeTri.s1 offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTri, s2) == 0x0C, "JfgWakeTri.s2 offset mismatch");

/* Draw batch descriptor for wake trail rendering. */
typedef struct JfgWakeSegment {
    JfgWakeVtx *vtx_primary;
    JfgWakeVtx *vtx_secondary;
    JfgWakeTri *tris;
    s16 vtx_count;
    s16 tri_count;
} JfgWakeSegment;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWakeSegment) == 0x10, "JfgWakeSegment must be 16 bytes");
#endif

/* Ring-buffer trail node storing position, age, angle, and width. */
typedef struct JfgWakeNode {
    u8 life;
    u8 alpha_flags;
    s16 angle;
    s16 tex_t;
    s16 pos_y;
    f32 pos_x;
    f32 pos_z;
    f32 width;
} JfgWakeNode;
STATIC_ASSERT(sizeof(JfgWakeNode) == 0x14, "JfgWakeNode must be 20 bytes");

/* Wake trail header allocated by ai_helper_1 (followed inline by tris, segments, nodes, and vertices). */
typedef struct JfgWakeTrail {
    u8 flags;
    u8 max_nodes;
    u8 frame_idx;
    u8 duration_frames;
    f32 start_width;
    s16 alpha;
    s16 uv_step;
    f32 width_step;
    JfgWakeSegment *segments;
    JfgWakeNode *nodes;
    JfgWakeVtx *vtx_buffers[4];
    JfgWakeTri *tris[2];
    Wave2MemAiJfgTextureHeader *texture;
    s16 scroll_pos;
    s16 scroll_speed;
    u8 segment_count;
    u8 head_idx;
    u8 tail_idx;
    u8 node_count;
    u32 reserved_3C;
} JfgWakeTrail;
STATIC_ASSERT(offsetof(JfgWakeTrail, segments) == 0x10, "JfgWakeTrail.segments offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWakeTrail) == 0x40, "JfgWakeTrail must be 64 bytes");
STATIC_ASSERT(offsetof(JfgWakeTrail, nodes) == 0x14, "JfgWakeTrail.nodes offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, vtx_buffers) == 0x18, "JfgWakeTrail.vtx_buffers offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, tris) == 0x28, "JfgWakeTrail.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, texture) == 0x30, "JfgWakeTrail.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, scroll_pos) == 0x34, "JfgWakeTrail.scroll_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, scroll_speed) == 0x36, "JfgWakeTrail.scroll_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, segment_count) == 0x38, "JfgWakeTrail.segment_count offset mismatch");
#endif

/* Object ROM definition fields consumed by wakeSetupRipple. */
typedef struct JfgWakeObjDef {
    u8 reserved_00[0x73];
    s8 trail_mode;
    u8 reserved_74[4];
    f32 ripple_radius;
    s16 ripple_tex_id;
    s16 ripple_scroll_speed;
    f32 trail_start_width;
    f32 trail_end_width;
    f32 trail_duration;
    s16 trail_tex_id;
    s16 trail_scroll_speed;
} JfgWakeObjDef;
STATIC_ASSERT(offsetof(JfgWakeObjDef, trail_mode) == 0x73, "JfgWakeObjDef.trail_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, ripple_radius) == 0x78, "JfgWakeObjDef.ripple_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, ripple_tex_id) == 0x7C, "JfgWakeObjDef.ripple_tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, ripple_scroll_speed) == 0x7E, "JfgWakeObjDef.ripple_scroll_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, trail_start_width) == 0x80, "JfgWakeObjDef.trail_start_width offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, trail_end_width) == 0x84, "JfgWakeObjDef.trail_end_width offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, trail_duration) == 0x88, "JfgWakeObjDef.trail_duration offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, trail_tex_id) == 0x8C, "JfgWakeObjDef.trail_tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObjDef, trail_scroll_speed) == 0x8E, "JfgWakeObjDef.trail_scroll_speed offset mismatch");

/* Per-instance ripple state attached at object offset 0x58. */
typedef struct JfgWakeRipple {
    JfgWakeTri tris[2];
    JfgWakeVtx vtx_buffers[2][4];
    Wave2MemAiJfgTextureHeader *texture;
    u8 frame_idx;
    u8 active;
    s16 alpha;
    s16 scroll_pos;
    s16 scroll_speed;
    f32 radius;
    f32 ground_y;
    JfgWakeTrail *trail;
} JfgWakeRipple;
STATIC_ASSERT(offsetof(JfgWakeRipple, vtx_buffers) == 0x20, "JfgWakeRipple.vtx_buffers offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, texture) == 0x70, "JfgWakeRipple.texture offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWakeRipple) == 0x88, "JfgWakeRipple must be 136 bytes");
STATIC_ASSERT(offsetof(JfgWakeRipple, frame_idx) == 0x74, "JfgWakeRipple.frame_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, scroll_speed) == 0x7A, "JfgWakeRipple.scroll_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, radius) == 0x7C, "JfgWakeRipple.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, ground_y) == 0x80, "JfgWakeRipple.ground_y offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, trail) == 0x84, "JfgWakeRipple.trail offset mismatch");
#endif

/* Object instance header slice matching JfgObject offsets used by wakeSetupRipple. */
typedef struct JfgWakeObject {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x28];
    JfgWakeObjDef *rom_def;
    u8 reserved_44[0x14];
    JfgWakeRipple *ripple;
} JfgWakeObject;
STATIC_ASSERT(offsetof(JfgWakeObject, pos) == 0x0C, "JfgWakeObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeObject, rom_def) == 0x40, "JfgWakeObject.rom_def offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgWakeObject, ripple) == 0x58, "JfgWakeObject.ripple offset mismatch");
#endif

/* Screen-clear / transition configuration block passed to setupClearScreen. */
typedef struct JfgClearScreenConfig {
    u8 flags;
    u8 r;
    u8 g;
    u8 b;
    u16 fade_frames;
    u16 hold_frames;
} JfgClearScreenConfig;
STATIC_ASSERT(sizeof(JfgClearScreenConfig) == 8, "JfgClearScreenConfig must be 8 bytes");
STATIC_ASSERT(offsetof(JfgClearScreenConfig, fade_frames) == 4, "JfgClearScreenConfig.fade_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgClearScreenConfig, hold_frames) == 6, "JfgClearScreenConfig.hold_frames offset mismatch");

/* Inline ABI bridges for game_api.h signatures that pass pointers as s32 or raw BytePtr. */
static inline JfgWakeRipple *wakeRippleAtAddress(s32 addr) {
    return (JfgWakeRipple *)(uintptr_t)addr;
}

static inline JfgClearScreenConfig *clearScreenConfigView(BytePtr raw) {
    return (JfgClearScreenConfig *)(OpaquePtr)raw;
}

static inline s32 clearScreenAddressWord(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline BytePtr clearScreenDataBytes(s32 *ptr) {
    return (BytePtr)ptr;
}

static inline BytePtr *clearScreenMtxCursor(s32 addr) {
    return (BytePtr *)(uintptr_t)addr;
}

static inline f32 clearScreenBitsToFloat(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline void clearScreenEmitGfx(BytePtr *dlist_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(OpaquePtr)(*dlist_cursor);
    *dlist_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B03_H */
