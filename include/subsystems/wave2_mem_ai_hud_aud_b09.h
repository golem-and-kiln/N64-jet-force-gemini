#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B09_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B09_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_helpers.h"
#include "game_api.h"

/* Level effect pool capacity and effect type IDs (gEngineStateVar_507 array). */
#define JFG_LEVEL_EFFECT_COUNT      32
#define JFG_LEVEL_EFFECT_TYPE_NONE  0U
#define JFG_LEVEL_EFFECT_TYPE_SPR   4U
#define JFG_LEVEL_EFFECT_SPRITE_ID  0x57

/* Debug text font table metrics and video-mode row limits. */
#define JFG_CPU_FONT_FIRST_CHAR     0x21
#define JFG_CPU_FONT_LAST_CHAR      0x5A
#define JFG_CPU_FONT_GLYPH_WORDS    5
#define JFG_CPU_FONT_ROW_COUNT      5
#define JFG_CPU_PRINTF_Y_LIMIT      0x74
#define JFG_RMON_FAULT_PACKET_BYTES 0x230U

/* Cone geometry and Fast3D/F3DEX display-list command constants. */
#define JFG_CONE_FLARE_RING_VERTS   8
#define JFG_CONE_FLARE_TOTAL_VERTS  17
#define JFG_CONE_ANGLE_STEP_8       0x2000
#define JFG_CONE_FULL_CIRCLE_ANGLE  0x10000
#define JFG_CONE_INTENSITY_MIN      0x80
#define JFG_CONE_INTENSITY_MAX      0x100
#define JFG_CONE_INTENSITY_SCALE    0.0078125f

#define JFG_HUD_GFX_VTX             0x04000000U
#define JFG_HUD_GFX_TRI             0x05000000U
#define JFG_HUD_GFX_SETPRIMCOLOR    0xFA000000U
#define JFG_HUD_GFX_SETENVCOLOR     0xFB000000U

/* 44-byte level effect slot stored in the 32-entry pool at gEngineStateVar_507. */
typedef struct JfgLevelEffect {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 type;
    u8 allocated;
    f32 scale;
    Vec3f pos;
    s16 timer;
    s16 age;
    s16 level_id;
    s16 reserved_1E;
    u32 reserved_20;
    OpaquePtr sprite;
    f32 anim_frame;
} JfgLevelEffect;

STATIC_ASSERT(offsetof(JfgLevelEffect, type) == 0x06, "JfgLevelEffect.type offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelEffect, allocated) == 0x07, "JfgLevelEffect.allocated offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelEffect, pos) == 0x0C, "JfgLevelEffect.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelEffect, timer) == 0x18, "JfgLevelEffect.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelEffect, age) == 0x1A, "JfgLevelEffect.age offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelEffect, level_id) == 0x1C, "JfgLevelEffect.level_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgLevelEffect) == 0x2C, "JfgLevelEffect must be 44 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgLevelEffect, sprite) == 0x24, "JfgLevelEffect.sprite offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelEffect, anim_frame) == 0x28, "JfgLevelEffect.anim_frame offset mismatch");
#endif

/* 10-byte transformed cone vertex written by hud_helper_42 and fxMakeConeLength. */
typedef struct JfgConeVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgConeVertex;

STATIC_ASSERT(sizeof(JfgConeVertex) == 0x0A, "JfgConeVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgConeVertex, r) == 0x06, "JfgConeVertex.r offset mismatch");

/* Texture coordinate pair for a single cone triangle corner (S10.5). */
typedef struct JfgConeTexUV {
    s16 s;
    s16 t;
} JfgConeTexUV;

STATIC_ASSERT(sizeof(JfgConeTexUV) == 4, "JfgConeTexUV must be 4 bytes");

/* 16-byte cone triangle command entry (indices + 3 UV pairs). */
typedef struct JfgConeTri {
    u8 v[4];
    JfgConeTexUV uv[3];
} JfgConeTri;

STATIC_ASSERT(sizeof(JfgConeTri) == 0x10, "JfgConeTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgConeTri, uv) == 0x04, "JfgConeTri.uv offset mismatch");

/* Texture descriptor header referenced by cone->tex0 (width/height in texel blocks). */
typedef struct JfgConeTexHeader {
    u8 width;
    u8 height;
} JfgConeTexHeader;

STATIC_ASSERT(sizeof(JfgConeTexHeader) == 2, "JfgConeTexHeader must be 2 bytes");

/* 40-byte dynamic cone/jet-plume effect descriptor used by fxDrawCone & helpers. */
typedef struct JfgConeEffect {
    OpaquePtr tex0;
    OpaquePtr tex1;
    JfgConeVertex *vtx_bufs[2];
    JfgConeTri *tri_cmds;
    u8 num_vertices;
    u8 num_segments;
    u8 active_buf;
    u8 reserved_17;
    f32 radius;
    s16 rot_x;
    s16 rot_y;
    s16 length;
    s16 origin_x;
    s16 origin_y;
    s16 origin_z;
} JfgConeEffect;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgConeEffect) == 0x28, "JfgConeEffect must be 40 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgConeEffect, vtx_bufs) == 0x08, "JfgConeEffect.vtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, tri_cmds) == 0x10, "JfgConeEffect.tri_cmds offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, num_vertices) == 0x14, "JfgConeEffect.num_vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, num_segments) == 0x15, "JfgConeEffect.num_segments offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, active_buf) == 0x16, "JfgConeEffect.active_buf offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, radius) == 0x18, "JfgConeEffect.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, rot_x) == 0x1C, "JfgConeEffect.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, length) == 0x20, "JfgConeEffect.length offset mismatch");
STATIC_ASSERT(offsetof(JfgConeEffect, origin_x) == 0x22, "JfgConeEffect.origin_x offset mismatch");
#endif

/* 40-byte HUD text window descriptor (8 windows starting at Window / 0x80103FA8). */
typedef struct JfgFontWindow {
    s16 cursor_x;
    s16 cursor_y;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 width;
    s16 height;
    s8 bg_r;
    s8 bg_g;
    s8 bg_b;
    s8 bg_a;
    s8 fg_r;
    s8 fg_g;
    s8 fg_b;
    s8 fg_a;
    s8 shadow_r;
    s8 shadow_g;
    s8 shadow_b;
    s8 shadow_a;
    s8 flags_1C;
    s8 font_id;
    u8 reserved_1E[0x0A];
} JfgFontWindow;

STATIC_ASSERT(sizeof(JfgFontWindow) == 0x28, "JfgFontWindow must be 40 bytes");
STATIC_ASSERT(offsetof(JfgFontWindow, x2) == 0x08, "JfgFontWindow.x2 offset mismatch");
STATIC_ASSERT(offsetof(JfgFontWindow, width) == 0x0C, "JfgFontWindow.width offset mismatch");
STATIC_ASSERT(offsetof(JfgFontWindow, fg_r) == 0x14, "JfgFontWindow.fg_r offset mismatch");
STATIC_ASSERT(offsetof(JfgFontWindow, shadow_r) == 0x18, "JfgFontWindow.shadow_r offset mismatch");
STATIC_ASSERT(offsetof(JfgFontWindow, flags_1C) == 0x1C, "JfgFontWindow.flags_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgFontWindow, font_id) == 0x1D, "JfgFontWindow.font_id offset mismatch");

/* ABI adapter: formats a printf buffer where game_api.h passes fmt as s32. */
static inline void hudFormatBufferVa(u8 *dst, s32 fmt_addr, s32 *first_arg) {
    Jfg_FormatBufferVa(dst, (OpaquePtr)(uintptr_t)(u32)fmt_addr, first_arg);
}

/* ABI adapter: calls TrapDanglingJump from __rmonSendFault (game_api.h types count as s32* and flags as f32). */
static inline u32 hudRmonSendFaultChunk(s32 buf_addr, u32 offset, u32 total_bytes) {
    OpaquePtr chunk_ptr = (OpaquePtr)(uintptr_t)(u32)(buf_addr + (s32)offset);
    s32 *rem_bytes_arg = (s32 *)(uintptr_t)(total_bytes - offset);

    return (u32)TrapDanglingJump(chunk_ptr, rem_bytes_arg, 2.0f);
}

static inline void hudGfxEmitCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 hudGfxPhysAddr(const void *ptr) {
    u32 virt_addr = (u32)(uintptr_t)ptr;
    return virt_addr + 0x80000000U;
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B09_H */
