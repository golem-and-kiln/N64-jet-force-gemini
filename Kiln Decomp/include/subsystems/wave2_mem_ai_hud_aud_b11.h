#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B11_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B11_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/* Level effect pool capacity and sprite effect type ID (gEngineStateVar_507). */
#define JFG_HUD_LEVEL_EFFECT_COUNT     32
#define JFG_HUD_LEVEL_EFFECT_TYPE_SPR  4U
#define JFG_HUD_LEVEL_EFFECT_DRAW_MODE 2

/* Cone allocation defaults when segment count == 0. */
#define JFG_HUD_CONE_DEFAULT_TRI_BYTES 0x280
#define JFG_HUD_CONE_DEFAULT_VTX_BYTES 0x154

/* Debug printf buffer and screen margin constants. */
#define JFG_HUD_DIPRINTF_MAX_OFFSET    0x801
#define JFG_HUD_DIPRINTF_LINE_HEIGHT   10
#define JFG_HUD_DIPRINTF_TAB_WIDTH     32
#define JFG_HUD_DIPRINTF_SPACE_WIDTH   6
#define JFG_HUD_DIPRINTF_FIXED_WIDTH   7
#define JFG_HUD_DIPRINTF_FONT_PAGES    3
#define JFG_HUD_DIPRINTF_PAGE_GLYPHS   32

/* Debug printf inline control codes. */
#define JFG_HUD_DIPRINTF_CMD_COL       0x81U
#define JFG_HUD_DIPRINTF_CMD_XY        0x82U
#define JFG_HUD_DIPRINTF_CMD_VARWIDTH  0x83U
#define JFG_HUD_DIPRINTF_CMD_FIXWIDTH  0x84U
#define JFG_HUD_DIPRINTF_CMD_BG        0x85U

/* Fast3D / F3DEX RDP display-list command opcodes used by diPrintf. */
#define JFG_HUD_DL_OP_DL               0x06000000U
#define JFG_HUD_DL_OP_TEXRECT          0xE4000000U
#define JFG_HUD_DL_OP_RDPLOADSYNC      0xE6000000U
#define JFG_HUD_DL_OP_RDPPIPESYNC      0xE7000000U
#define JFG_HUD_DL_OP_SETSCISSOR       0xED000000U
#define JFG_HUD_DL_OP_SETTILESIZE      0xF2000000U
#define JFG_HUD_DL_OP_LOADBLOCK        0xF3000000U
#define JFG_HUD_DL_OP_SETTILE          0xF5000000U
#define JFG_HUD_DL_OP_FILLRECT         0xF6000000U
#define JFG_HUD_DL_OP_SETPRIMCOLOR     0xFA000000U
#define JFG_HUD_DL_OP_SETENVCOLOR      0xFB000000U
#define JFG_HUD_DL_OP_SETTIMG          0xFD000000U
#define JFG_HUD_DL_OP_RDPHALF_1        0xB3000000U
#define JFG_HUD_DL_OP_RDPHALF_2        0xB2000000U

/* Camera transform slice returned by camGetPtr() (pos at +0x0C). */
typedef struct JfgHudCamera {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
} JfgHudCamera;

STATIC_ASSERT(offsetof(JfgHudCamera, pos) == 0x0C, "JfgHudCamera.pos offset mismatch");

/* 44-byte level effect slot stored in the 32-entry pool at gEngineStateVar_507. */
typedef struct JfgHudLevelEffect {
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
} JfgHudLevelEffect;

STATIC_ASSERT(offsetof(JfgHudLevelEffect, type) == 0x06, "JfgHudLevelEffect.type offset mismatch");
STATIC_ASSERT(offsetof(JfgHudLevelEffect, allocated) == 0x07, "JfgHudLevelEffect.allocated offset mismatch");
STATIC_ASSERT(offsetof(JfgHudLevelEffect, pos) == 0x0C, "JfgHudLevelEffect.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHudLevelEffect) == 0x2C, "JfgHudLevelEffect must be 44 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgHudLevelEffect, sprite) == 0x24, "JfgHudLevelEffect.sprite offset mismatch");
#endif

/* 10-byte transformed cone vertex. */
typedef struct JfgHudConeVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgHudConeVertex;

STATIC_ASSERT(sizeof(JfgHudConeVertex) == 0x0A, "JfgHudConeVertex must be 10 bytes");

/* 16-byte cone triangle command entry. */
typedef struct JfgHudConeTri {
    u8 v[4];
    s16 uv[6];
} JfgHudConeTri;

STATIC_ASSERT(sizeof(JfgHudConeTri) == 0x10, "JfgHudConeTri must be 16 bytes");

/* 40-byte dynamic cone/jet-plume effect descriptor allocated by fxAllocateCone. */
typedef struct JfgHudConeEffect {
    OpaquePtr tex0;
    OpaquePtr tex1;
    JfgHudConeVertex *vtx_bufs[2];
    JfgHudConeTri *tri_cmds;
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
} JfgHudConeEffect;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHudConeEffect) == 0x28, "JfgHudConeEffect must be 40 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgHudConeEffect, vtx_bufs) == 0x08, "JfgHudConeEffect.vtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgHudConeEffect, tri_cmds) == 0x10, "JfgHudConeEffect.tri_cmds offset mismatch");
STATIC_ASSERT(offsetof(JfgHudConeEffect, num_vertices) == 0x14, "JfgHudConeEffect.num_vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgHudConeEffect, radius) == 0x18, "JfgHudConeEffect.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgHudConeEffect, rot_x) == 0x1C, "JfgHudConeEffect.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHudConeEffect, length) == 0x20, "JfgHudConeEffect.length offset mismatch");
STATIC_ASSERT(offsetof(JfgHudConeEffect, origin_x) == 0x22, "JfgHudConeEffect.origin_x offset mismatch");
#endif

/* 120-byte particle instance updated by hud_helper_1/2/3. */
typedef struct JfgHudParticle {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_06[2];
    f32 scale;
    Vec3f pos;
    f32 scale_vel;
    Vec3f vel;
    u8 reserved_28[0x14];
    f32 thrust;
    f32 gravity;
    u8 reserved_44[0x1A];
    s16 rot_vel_x;
    s16 rot_vel_y;
    s16 rot_vel_z;
    u8 reserved_64[0x14];
} JfgHudParticle;

STATIC_ASSERT(sizeof(JfgHudParticle) == 0x78, "JfgHudParticle must be 120 bytes");
STATIC_ASSERT(offsetof(JfgHudParticle, scale) == 0x08, "JfgHudParticle.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgHudParticle, pos) == 0x0C, "JfgHudParticle.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHudParticle, scale_vel) == 0x18, "JfgHudParticle.scale_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHudParticle, vel) == 0x1C, "JfgHudParticle.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHudParticle, thrust) == 0x3C, "JfgHudParticle.thrust offset mismatch");
STATIC_ASSERT(offsetof(JfgHudParticle, gravity) == 0x40, "JfgHudParticle.gravity offset mismatch");
STATIC_ASSERT(offsetof(JfgHudParticle, rot_vel_x) == 0x5E, "JfgHudParticle.rot_vel_x offset mismatch");

/* 2-byte [start_x, end_x] pixel span entry in the debug font glyph table (gEngineDataVar_397). */
typedef struct JfgDiFontGlyphSpan {
    u8 start_x;
    u8 end_x;
} JfgDiFontGlyphSpan;

STATIC_ASSERT(sizeof(JfgDiFontGlyphSpan) == 2, "JfgDiFontGlyphSpan must be 2 bytes");

/* ABI adapters bridging game_api.h placeholder types without casts in .c files. */
static inline void hudDrawLevelEffectSprite(
    s32 dl_cursor_addr,
    s32 mtx_cursor_addr,
    s32 vtx_cursor_addr,
    JfgHudLevelEffect *effect
) {
    BytePtr *dl_cursor = (BytePtr *)(uintptr_t)(u32)dl_cursor_addr;
    s32 *mtx_cursor = (s32 *)(uintptr_t)(u32)mtx_cursor_addr;
    BytePtr *vtx_cursor = (BytePtr *)(uintptr_t)(u32)vtx_cursor_addr;
    s32 sprite_id = (s32)(intptr_t)effect->sprite;

    camDoSprite(dl_cursor, mtx_cursor, vtx_cursor, effect, sprite_id, JFG_HUD_LEVEL_EFFECT_DRAW_MODE, 0xFFU);
}

static inline s32 hudOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 hudPtrToWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void hudEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 hudTexDataPhysAddr(s32 tex_word) {
    return (u32)tex_word + 0x80000000U + 0x20U;
}

/* game_api.h types gEngineDataVar_396 as BytePtr * instead of BytePtr (u8 *). */
static inline BytePtr hudDiPrintfGetCursor(void) {
    OpaquePtr raw = gEngineDataVar_396;
    return raw;
}

static inline void hudDiPrintfSetCursor(BytePtr cursor) {
    OpaquePtr raw = cursor;
    gEngineDataVar_396 = raw;
}

/* jfg_overlay_globals.h types gMainExtData_423 as s32, but the binary accesses it as u16. */
static inline u16 hudDiPrintfGetSpanStartY(void) {
    OpaquePtr raw = &gMainExtData_423;
    const u16 *ptr = raw;
    return *ptr;
}

static inline void hudDiPrintfSetSpanStartY(u16 y) {
    OpaquePtr raw = &gMainExtData_423;
    u16 *ptr = raw;
    *ptr = y;
}

static inline JfgDiFontGlyphSpan hudDiFontGetGlyphSpan(s32 page, s32 glyph_idx) {
    OpaquePtr raw = &gEngineDataVar_397;
    const JfgDiFontGlyphSpan *table = raw;
    return table[(page * JFG_HUD_DIPRINTF_PAGE_GLYPHS) + glyph_idx];
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B11_H */
