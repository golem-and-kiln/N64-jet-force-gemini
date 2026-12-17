#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B07_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B07_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, display-list constants, and zero-cast ABI adapters for
 * water droplet simulation/rendering and refraction buffer initialization in:
 *   - src/game/modules/render/mod_render_1.c
 */

#define JFG_DROPLET_MAX_COUNT             32
#define JFG_DROPLET_SPRITE_ID_DROP        0x48
#define JFG_DROPLET_SPRITE_ID_SPLASH      0x45
#define JFG_DROPLET_TEX_ID_RIPPLE         0x1AC

#define JFG_DROPLET_STATE_INACTIVE        0U
#define JFG_DROPLET_STATE_FALLING         1U
#define JFG_DROPLET_STATE_SPLASHING       2U

#define JFG_DROPLET_LIFE_INIT             0x80U
#define JFG_DROPLET_LIFE_STEP             2U
#define JFG_DROPLET_FADE_THRESHOLD        0x20
#define JFG_DROPLET_ALPHA_SHIFT           3U
#define JFG_DROPLET_RIPPLE_MAX_RADIUS     24.0f
#define JFG_DROPLET_RIPPLE_RADIUS_STEP    0.1875f
#define JFG_DROPLET_SPLASH_TIME_STEP      0.5f

#define JFG_DROPLET_FALL_DRAW_MODE        6
#define JFG_DROPLET_SPLASH_DRAW_MODE      0x0E
#define JFG_DROPLET_RIPPLE_TEX_MODE       0x0E
#define JFG_DROPLET_SPLASH_ALPHA          0xA0U
#define JFG_DROPLET_ALPHA_OPAQUE          0xFFU

#define JFG_DROPLET_DESTRUCT_MOD_ID       1
#define JFG_DROPLET_DESTRUCT_TIMEOUT      0x32
#define JFG_DROPLET_DESTRUCT_PARAM        0x0A

#define JFG_DROPLET_KSEG0_WRAP            0x80000000U
#define JFG_DROPLET_GFX_CMD_VTX_BASE      0x04000030U
#define JFG_DROPLET_GFX_CMD_VTX_COUNT_BIT 0x20U
#define JFG_DROPLET_GFX_CMD_VTX_ALIGN_MSK 0x06U
#define JFG_DROPLET_GFX_CMD_TRI2_QUAD     0x05110020U
#define JFG_DROPLET_GFX_RDPPIPESYNC       0xE7000000U
#define JFG_DROPLET_GFX_SETPRIMCOLOR      0xFA000000U
#define JFG_DROPLET_GFX_SETENVCOLOR       0xFB000000U
#define JFG_DROPLET_COLOR_WHITE_RGBA      0xFFFFFFFFU
#define JFG_DROPLET_COLOR_WHITE_RGB0      0xFFFFFF00U

#define JFG_REFRACT_ALIGN_BYTES           0x40U
#define JFG_REFRACT_DEFAULT_DELAY         2

/* 10-byte compressed vertex used by droplet ripple quads. */
typedef struct JfgDropletVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgDropletVtx;

STATIC_ASSERT(sizeof(JfgDropletVtx) == 0x0A, "JfgDropletVtx must be 10 bytes");
STATIC_ASSERT(offsetof(JfgDropletVtx, r) == 0x06, "JfgDropletVtx.r offset mismatch");

/* 16-byte textured triangle entry for the double-triangle ripple quad. */
typedef struct JfgDropletTri {
    u8 cmd;                     /* 0x00 */
    u8 v0;                      /* 0x01 */
    u8 v1;                      /* 0x02 */
    u8 v2;                      /* 0x03 */
    s16 s0;                     /* 0x04 */
    s16 t0;                     /* 0x06 */
    s16 s1;                     /* 0x08 */
    s16 t1;                     /* 0x0A */
    s16 s2;                     /* 0x0C */
    s16 t2;                     /* 0x0E */
} JfgDropletTri;

STATIC_ASSERT(sizeof(JfgDropletTri) == 0x10, "JfgDropletTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgDropletTri, s1) == 0x08, "JfgDropletTri.s1 offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletTri, t1) == 0x0A, "JfgDropletTri.t1 offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletTri, s2) == 0x0C, "JfgDropletTri.s2 offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletTri, t2) == 0x0E, "JfgDropletTri.t2 offset mismatch");

/* Per-droplet simulation state and double-buffered 4-vertex ripple quad (0x80 bytes). */
typedef struct JfgDroplet {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 flags_04;               /* 0x04 */
    u8 state;                   /* 0x06 */
    u8 life;                    /* 0x07 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    f32 ground_y;               /* 0x18 */
    Vec3f vel;                  /* 0x1C */
    f32 splash_timer;           /* 0x28 */
    s32 vtx_buf_idx;            /* 0x2C */
    JfgDropletVtx vtx_bufs[2][4]; /* 0x30 */
} JfgDroplet;

STATIC_ASSERT(sizeof(JfgDroplet) == 0x80, "JfgDroplet must be 128 bytes");
STATIC_ASSERT(offsetof(JfgDroplet, flags_04) == 0x04, "JfgDroplet.flags_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, state) == 0x06, "JfgDroplet.state offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, life) == 0x07, "JfgDroplet.life offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, scale) == 0x08, "JfgDroplet.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, pos) == 0x0C, "JfgDroplet.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, ground_y) == 0x18, "JfgDroplet.ground_y offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, vel) == 0x1C, "JfgDroplet.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, splash_timer) == 0x28, "JfgDroplet.splash_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, vtx_buf_idx) == 0x2C, "JfgDroplet.vtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgDroplet, vtx_bufs) == 0x30, "JfgDroplet.vtx_bufs offset mismatch");

/* Texture dimension prefix returned by texLoadTexture. */
typedef struct JfgDropletTexHeader {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
} JfgDropletTexHeader;

STATIC_ASSERT(offsetof(JfgDropletTexHeader, height) == 0x01, "JfgDropletTexHeader.height offset mismatch");

/* Sprite header prefix returned by texLoadSprite. */
typedef struct JfgDropletSpriteHeader {
    u8 frame_count;             /* 0x00 */
} JfgDropletSpriteHeader;

/* Level descriptor slice holding droplet/water tint RGB bytes at +0xF3..+0xF5. */
typedef struct JfgDropletLevelHeader {
    u8 reserved_00[0xF3];       /* 0x00..0xF2 */
    u8 water_r;                 /* 0xF3 */
    u8 water_g;                 /* 0xF4 */
    u8 water_b;                 /* 0xF5 */
} JfgDropletLevelHeader;

STATIC_ASSERT(offsetof(JfgDropletLevelHeader, water_r) == 0xF3, "JfgDropletLevelHeader.water_r offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletLevelHeader, water_g) == 0xF4, "JfgDropletLevelHeader.water_g offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletLevelHeader, water_b) == 0xF5, "JfgDropletLevelHeader.water_b offset mismatch");

/* Camera transform slice returned by camGetPtr(). */
typedef struct JfgDropletCamState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C */
} JfgDropletCamState;

STATIC_ASSERT(offsetof(JfgDropletCamState, pos) == 0x0C, "JfgDropletCamState.pos offset mismatch");

static inline JfgDroplet *jfgDropletPool(void) {
    return (JfgDroplet *)(void *)&gMod001_dropletupdateall_bss_1;
}

static inline JfgDropletTri *jfgDropletQuadTris(void) {
    return (JfgDropletTri *)(void *)&gMod001_dropletupdateall_data_1;
}

static inline void jfgDropletSetDropSprite(OpaquePtr spr) {
    gMod001_dropletupdateall_data_2 = (s32)(intptr_t)spr;
}

static inline OpaquePtr jfgDropletGetDropSpriteOpaque(void) {
    return (OpaquePtr)(intptr_t)gMod001_dropletupdateall_data_2;
}

static inline s32 jfgDropletGetDropSpriteId(void) {
    return gMod001_dropletupdateall_data_2;
}

static inline void jfgDropletSetSplashSprite(OpaquePtr spr) {
    gMod001_dropletupdateall_data_3 = (s32)(intptr_t)spr;
}

static inline OpaquePtr jfgDropletGetSplashSpriteOpaque(void) {
    return (OpaquePtr)(intptr_t)gMod001_dropletupdateall_data_3;
}

static inline s32 jfgDropletGetSplashSpriteId(void) {
    return gMod001_dropletupdateall_data_3;
}

static inline const JfgDropletSpriteHeader *jfgDropletGetSplashSpriteHeader(void) {
    return (const JfgDropletSpriteHeader *)(intptr_t)gMod001_dropletupdateall_data_3;
}

static inline void jfgDropletSetRippleTex(OpaquePtr tex) {
    gMod001_dropletupdateall_data_4 = (s32)(intptr_t)tex;
}

static inline OpaquePtr jfgDropletGetRippleTexOpaque(void) {
    return (OpaquePtr)(intptr_t)gMod001_dropletupdateall_data_4;
}

static inline const JfgDropletTexHeader *jfgDropletGetRippleTexHeader(void) {
    return (const JfgDropletTexHeader *)(intptr_t)gMod001_dropletupdateall_data_4;
}

static inline s32 jfgDropletTicksFromOpaque(OpaquePtr ticks_raw) {
    return (s32)(intptr_t)ticks_raw;
}

static inline const JfgDropletLevelHeader *jfgDropletGetLevelHeader(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline const JfgDropletCamState *jfgDropletGetCamera(void) {
    return camGetPtr();
}

static inline void jfgDropletEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgDropletKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_DROPLET_KSEG0_WRAP;
}

static inline u32 jfgDropletPtrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 *jfgDropletS32ToMtxCursor(s32 addr) {
    return (s32 *)(intptr_t)addr;
}

static inline BytePtr *jfgDropletS32ToVtxCursor(s32 addr) {
    return (BytePtr *)(intptr_t)addr;
}

static inline s32 *jfgRefractGetBufferArray(void) {
    return &refractBuffers;
}

static inline void jfgRefractSetAllocBase(OpaquePtr ptr) {
    gMod001_dropletupdateall_bss_2 = (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgRefractGetAllocBase(void) {
    return (OpaquePtr)(intptr_t)gMod001_dropletupdateall_bss_2;
}

static inline s32 jfgRefractAlign64(OpaquePtr raw) {
    uintptr_t addr = ((uintptr_t)raw + (JFG_REFRACT_ALIGN_BYTES - 1U)) & ~(uintptr_t)(JFG_REFRACT_ALIGN_BYTES - 1U);
    return (s32)addr;
}

static inline void jfgRefractMmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B07_H */
