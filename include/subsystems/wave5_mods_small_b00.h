#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B00_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B00_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI helpers for
 * src/game/modules/player/mod_pauseupdate.c and
 * src/game/modules/player/mod_pauseupdate_ops.c (batch wave5_mods_small_b00).
 */

/* Pause menu layout, sound, module, and input constants. */
#define JFG_PAUSE_FRAME_W              0x140
#define JFG_PAUSE_FRAME_H              0xF0
#define JFG_PAUSE_SND_OPEN             0x21
#define JFG_PAUSE_SND_MOVE             0x16B
#define JFG_PAUSE_SND_SELECT           0x16D
#define JFG_PAUSE_TUNE_FADE_HALF       0.5f
#define JFG_PAUSE_FADE_IN_STEP         4
#define JFG_PAUSE_FADE_OUT_STEP        (-4)
#define JFG_PAUSE_ALPHA_FULL           0xFF
#define JFG_PAUSE_MOD_RAIN             5
#define JFG_PAUSE_MOD_MAP_TRIBAL       9
#define JFG_PAUSE_MOD_EXTRA_12         0x12
#define JFG_PAUSE_MOD_OPTIONS          0x25
#define JFG_PAUSE_MOD_PAUSE            0x26
#define JFG_PAUSE_MOD_HEALTH           0x29
#define JFG_PAUSE_JOY_CONFIRM_MASK     0x9000
#define JFG_PAUSE_JOY_CANCEL_MASK      0x4000
#define JFG_PAUSE_MULTI_OBJ_ID         0x1F
#define JFG_PAUSE_MULTI_FONT_ID        2
#define JFG_PAUSE_MULTI_FOV            52.0f
#define JFG_PAUSE_PULSE_STEP           10
#define JFG_PAUSE_PULSE_LIMIT          0x100
#define JFG_PAUSE_PULSE_BOUNCE_MAX     0x1FE
#define JFG_PAUSE_MULTI_FINISHING      0x0A
#define JFG_PAUSE_RACE_HUB_LEVEL       0x11D
#define JFG_PAUSE_RACE_HUB_CHAR        3
#define JFG_PAUSE_RACE_EXIT_FLAGS      0x10
#define JFG_PAUSE_COOP_EXIT_FLAGS      8
#define JFG_PAUSE_FONT_X_OFFSET        0x19
#define JFG_PAUSE_FONT_Y_ROW0          0x32
#define JFG_PAUSE_FONT_Y_ROW1          0x64
#define JFG_PAUSE_FONT_Y_ROW2          0x8C
#define JFG_PAUSE_TEXT_RESUME          0x1FF
#define JFG_PAUSE_TEXT_EXIT            0x200
#define JFG_PAUSE_TEXT_QUIT            0x28
#define JFG_PAUSE_TEXT_CONFIRM         0x13C
#define JFG_PAUSE_TEXT_YES             0x13D
#define JFG_PAUSE_TEXT_NO              0x13E
#define JFG_PAUSE_DL_SETFOGCOLOR       0xF8000000U
#define JFG_PAUSE_DL_FOG_MOVEWORD      0xBC000008U
#define JFG_PAUSE_DL_FOG_DATA          0x64009867U

/* Charge particle effect constants. */
#define JFG_CHARGE_POOL_COUNT          4
#define JFG_CHARGE_TEX_ID              0x257
#define JFG_CHARGE_TEX_FMT_FLAGS       0x216
#define JFG_CHARGE_ALLOC_TAG           0xFF00FF
#define JFG_CHARGE_ALLOC_STRIDE        0x68
#define JFG_CHARGE_MAX_SPAWN_PER_TICK  4
#define JFG_CHARGE_ALPHA_STEP          16
#define JFG_CHARGE_ALPHA_MAX           0xFF
#define JFG_CHARGE_YAW_MIN             (-0x8000)
#define JFG_CHARGE_YAW_MAX             0x7FFF
#define JFG_CHARGE_SPEED_RND_MIN       0x3C
#define JFG_CHARGE_SPEED_RND_MAX       0x64
#define JFG_CHARGE_BLUE_FADE           (-170.0f)
#define JFG_CHARGE_KSEG0_TO_SEG0       0x80000000U
#define JFG_CHARGE_DL_MTX              0x01010040U
#define JFG_CHARGE_DL_VTX_BASE         0x04000030U
#define JFG_CHARGE_DL_TRI              0x05110020U
#define JFG_CHARGE_DL_SETPRIMCOLOR     0xFA000000U
#define JFG_CHARGE_DL_SETENVCOLOR      0xFB000000U

typedef enum JfgPauseScreenId {
    JFG_PAUSE_SCREEN_NONE       = 0,
    JFG_PAUSE_SCREEN_MENU       = 1,
    JFG_PAUSE_SCREEN_MAP        = 2,
    JFG_PAUSE_SCREEN_TRIBAL     = 3,
    JFG_PAUSE_SCREEN_WEAPON     = 4,
    JFG_PAUSE_SCREEN_HEALTH     = 5,
    JFG_PAUSE_SCREEN_OPTIONS    = 6,
    JFG_PAUSE_SCREEN_INVENTORY  = 7,
    JFG_PAUSE_SCREEN_8          = 8,
    JFG_PAUSE_SCREEN_SHIP       = 9,
    JFG_PAUSE_SCREEN_EXIT_GAME  = 10,
    JFG_PAUSE_SCREEN_CHANGE_LVL = 11,
    JFG_PAUSE_SCREEN_MULTI      = 12
} JfgPauseScreenId;

typedef enum JfgPauseTransitionState {
    JFG_PAUSE_TRANS_PENDING = 1,
    JFG_PAUSE_TRANS_IDLE    = 2
} JfgPauseTransitionState;

/* Player controller state prefix holding player index and character ID. */
typedef struct JfgPausePlayerState {
    s8 player_idx;              /* 0x00 */
    s8 character_id;            /* 0x01 */
} JfgPausePlayerState;

STATIC_ASSERT(offsetof(JfgPausePlayerState, character_id) == 0x01, "JfgPausePlayerState.character_id offset mismatch");

/* Player object prefix with typed state pointer at +0x68. */
typedef struct JfgPausePlayerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgPausePlayerState *state; /* 0x68 */
} JfgPausePlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPausePlayerObj, state) == 0x68, "JfgPausePlayerObj.state offset mismatch");
#endif

/* 8-byte pause world lookup table entry starting at gMod019_pauseupdate_data_1. */
typedef struct JfgPauseWorldEntry {
    s32 entry_word;             /* 0x00 (0 terminates table) */
    s16 world_id;               /* 0x04 */
    s16 reserved_06;            /* 0x06 */
} JfgPauseWorldEntry;

STATIC_ASSERT(sizeof(JfgPauseWorldEntry) == 8, "JfgPauseWorldEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgPauseWorldEntry, world_id) == 4, "JfgPauseWorldEntry.world_id offset mismatch");

/* Texture header prefix read by chargeeffectfree_step_1. */
typedef struct JfgChargeTexHeader {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
} JfgChargeTexHeader;

/* 32-byte triangle command template at gMod081_chargeeffectfree_data_2. */
typedef struct JfgChargeTriTemplate {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    s16 uv_08;                  /* 0x08 */
    u8 reserved_0A[0x04];       /* 0x0A..0x0D */
    s16 uv_0E;                  /* 0x0E */
    u8 reserved_10[0x04];       /* 0x10..0x13 */
    s16 uv_14;                  /* 0x14 */
    u8 reserved_16[0x04];       /* 0x16..0x19 */
    s16 uv_1A;                  /* 0x1A */
    s16 uv_1C;                  /* 0x1C */
    s16 uv_1E;                  /* 0x1E */
} JfgChargeTriTemplate;

STATIC_ASSERT(sizeof(JfgChargeTriTemplate) == 0x20, "JfgChargeTriTemplate must be 32 bytes");
STATIC_ASSERT(offsetof(JfgChargeTriTemplate, uv_1E) == 0x1E, "JfgChargeTriTemplate.uv_1E offset mismatch");

/* 10-byte quad vertex stored in double-buffered particle vertex arrays. */
typedef struct JfgChargeVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgChargeVertex;

STATIC_ASSERT(sizeof(JfgChargeVertex) == 0x0A, "JfgChargeVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgChargeVertex, r) == 0x06, "JfgChargeVertex.r offset mismatch");

/* 24-byte individual charge particle state. */
typedef struct JfgChargeParticle {
    u8 active;                  /* 0x00 */
    u8 size;                    /* 0x01 */
    s16 alpha;                  /* 0x02 */
    Vec3f dir;                  /* 0x04 */
    f32 life;                   /* 0x10 */
    f32 speed;                  /* 0x14 */
} JfgChargeParticle;

STATIC_ASSERT(sizeof(JfgChargeParticle) == 0x18, "JfgChargeParticle must be 24 bytes");
STATIC_ASSERT(offsetof(JfgChargeParticle, dir) == 0x04, "JfgChargeParticle.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgChargeParticle, life) == 0x10, "JfgChargeParticle.life offset mismatch");
STATIC_ASSERT(offsetof(JfgChargeParticle, speed) == 0x14, "JfgChargeParticle.speed offset mismatch");

/* 24-byte charge effect instance (4-slot static pool at gMod081_chargeeffectfree_bss_1). */
typedef struct JfgChargeEffect {
    u8 active_count;            /* 0x00 */
    u8 unused_01;               /* 0x01 */
    u8 target_count;            /* 0x02 */
    u8 max_particles;           /* 0x03 */
    u8 vtx_buf_idx;             /* 0x04 */
    u8 min_size;                /* 0x05 */
    u8 max_size;                /* 0x06 */
    u8 spread_angle;            /* 0x07 */
    f32 radius_scale;           /* 0x08 */
    JfgChargeParticle *particles; /* 0x0C */
    JfgChargeVertex *vtx_bufs[2]; /* 0x10, 0x14 */
} JfgChargeEffect;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgChargeEffect) == 0x18, "JfgChargeEffect must be 24 bytes");
STATIC_ASSERT(offsetof(JfgChargeEffect, particles) == 0x0C, "JfgChargeEffect.particles offset mismatch");
STATIC_ASSERT(offsetof(JfgChargeEffect, vtx_bufs) == 0x10, "JfgChargeEffect.vtx_bufs offset mismatch");
#endif

/* Stack transform input block passed to mathRpyXyzMtx in chargeEffectDraw. */
typedef struct JfgChargeTransformInput {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 reserved_06;            /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
} JfgChargeTransformInput;

STATIC_ASSERT(sizeof(JfgChargeTransformInput) == 0x18, "JfgChargeTransformInput must be 24 bytes");

/* Zero-cast ABI helpers for mod_pauseupdate.c and mod_pauseupdate_ops.c. */
static inline JfgPausePlayerObj *jfgPausePlayerFromWord(s32 raw_word) {
    return (JfgPausePlayerObj *)(uintptr_t)(u32)raw_word;
}

static inline JfgPauseWorldEntry *jfgPauseWorldEntries(s32 *base) {
    return (JfgPauseWorldEntry *)(void *)base;
}

static inline s16 *jfgPauseS32SlotAsS16(s32 *slot) {
    return (s16 *)(void *)slot;
}

static inline BytePtr *jfgPauseGlobalGfxSlot(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgPauseGlobalMtxSlot(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 jfgPauseGlobalMtxWord(void) {
    return (s32)(intptr_t)&frontmtx;
}

static inline u32 jfgPauseBytesAsU32(BytePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline BytePtr jfgPauseU32AsBytes(u32 addr) {
    return (BytePtr)(uintptr_t)addr;
}

static inline void jfgPauseEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgPausePrintXY(s32 x, s32 y, s32 text_id) {
    /* TODO: binary passes (&frontgfx, x, y, text_id, 4); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, text_id);
}

static inline s32 jfgPauseJoyPressedAt(s32 idx) {
    s32 *table = &frontJoyPressed;
    return table[idx];
}

static inline s8 jfgPauseJoyDxAt(s32 idx) {
    s8 *table = &frontJoyDx;
    return table[idx];
}

static inline s8 jfgPauseJoyDyAt(s32 idx) {
    s8 *table = &frontJoyDy;
    return table[idx];
}

static inline s32 jfgChargeWordFromOpaque(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgChargeOpaqueFromWord(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline JfgChargeTriTemplate *jfgChargeTriTemplatePtr(s32 *base) {
    return (JfgChargeTriTemplate *)(void *)base;
}

static inline JfgChargeEffect *jfgChargeEffectPool(s32 *base) {
    return (JfgChargeEffect *)(void *)base;
}

static inline JfgChargeVertex *jfgChargeVtxBufAfterParticles(JfgChargeParticle *particles, s32 count) {
    BytePtr base = (BytePtr)(void *)particles;
    return (JfgChargeVertex *)(void *)(base + (count * (s32)sizeof(JfgChargeParticle)));
}

static inline JfgChargeVertex *jfgChargeVtxBufSecond(JfgChargeVertex *first_buf, s32 count) {
    BytePtr base = (BytePtr)(void *)first_buf;
    return (JfgChargeVertex *)(void *)(base + (count * 4 * (s32)sizeof(JfgChargeVertex)));
}

static inline u32 jfgChargeSeg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_CHARGE_KSEG0_TO_SEG0;
}

static inline u32 jfgChargeAddrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgChargeMtxAddrWord(Mtx44 *mtx) {
    return (s32)(intptr_t)mtx;
}

static inline void jfgChargeEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B00_H */
