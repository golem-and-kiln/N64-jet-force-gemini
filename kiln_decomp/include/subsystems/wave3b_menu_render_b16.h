#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B16_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B16_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed screen, frontend asset/input, and weather structures and ABI helpers
 * for src/game/render/sprites.c and src/game/render/sprites_ops.c.
 */

/* Screen loader and renderer constants. */
#define JFG_SCREEN_ROM_INDEX_FILE        0x14U
#define JFG_SCREEN_ROM_DATA_FILE         0x13U
#define JFG_SCREEN_TEMP_HDR_BYTES        0x10
#define JFG_SCREEN_RZIP_PAD_BYTES        0x80
#define JFG_SCREEN_ALIGN_MASK            0x0FU
#define JFG_SCREEN_MM_TAG_DEFAULT        0xFFFF
#define JFG_SCREEN_STD_WIDTH             320U
#define JFG_SCREEN_STD_HEIGHT            240U
#define JFG_SCREEN_STRIP_COUNT           40U
#define JFG_SCREEN_STRIP_ROWS            6
#define JFG_SCREEN_STRIP_BYTES           0xF00
#define JFG_SCREEN_DATA_OFFSET           0x10
#define JFG_SCREEN_STRIDE_FP_X           0x50000U
#define JFG_SCREEN_STRIDE_FP_Y           0x3C000U
#define JFG_SCREEN_UNIT_SCALE            0x400U
#define JFG_SCREEN_DL_OP_DL              0x06000000U
#define JFG_SCREEN_DL_CMD_STRIP_SETUP    0x07060030U
#define JFG_SCREEN_DL_OP_TEXRECT         0xE4000000U
#define JFG_SCREEN_DL_OP_TEXRECT_COORD   0xB3000000U
#define JFG_SCREEN_DL_OP_TEXRECT_FLIP    0xB2000000U
#define JFG_SCREEN_KSEG0_WRAP_BASE       0x80000000U
#define JFG_SCREEN_STRIP_DL_OFFSET       8U

/* Language table constants. */
#define JFG_LANG_ROM_INDEX_FILE          7U
#define JFG_LANG_ROM_DATA_FILE           6U

typedef enum JfgLanguageCode {
    JFG_LANG_CODE_1 = 1,
    JFG_LANG_CODE_2 = 2,
    JFG_LANG_CODE_3 = 3,
    JFG_LANG_CODE_4 = 4
} JfgLanguageCode;

/* Frontend initialization, input repeat, and asset loading constants. */
#define JFG_FRONT_POLY_ALLOC_BYTES       0xFA8
#define JFG_FRONT_POLY_SLOT_STRIDE       0x538
#define JFG_FRONT_POLY_SLOT_COUNT        3
#define JFG_FRONT_TEXT_ALLOC_BYTES       0x3000
#define JFG_FRONT_ASSET_PTR_COUNT        180
#define JFG_FRONT_ASSET_ROM_FILE         0x1AU
#define JFG_FRONT_PLAY_CHOICE_DEFAULT    2
#define JFG_FRONT_JOY_PLAYERS            4
#define JFG_FRONT_JOY_STICK_NEG_THRESH   (-35)
#define JFG_FRONT_JOY_STICK_POS_THRESH   36
#define JFG_FRONT_JOY_REPEAT_INIT        20
#define JFG_FRONT_JOY_REPEAT_NEXT        15
#define JFG_FRONT_ASSET_MASK_TYPE        0xC000U
#define JFG_FRONT_ASSET_FLAG_TEX         0xC000U
#define JFG_FRONT_ASSET_FLAG_SPRITE      0x8000U
#define JFG_FRONT_ASSET_FLAG_OBJ         0x4000U
#define JFG_FRONT_ASSET_ID_MASK          0x3FFFU
#define JFG_FRONT_OBJ_SETUP_FLAG         0x0A
#define JFG_FRONT_OBJ_SETUP_ROT_Y        0x40
#define JFG_FRONT_OBJ_SUBSTATE_MODE      2

/* Weather subsystem constants. */
#define JFG_WEATHER_ROM_FILE             0x1BU
#define JFG_WEATHER_ALLOC_TAG            ((s32)0xAA55FFFFU)
#define JFG_WEATHER_DEFAULT_GRID         6
#define JFG_WEATHER_LIMIT_MIN_INIT       (-1)
#define JFG_WEATHER_LIMIT_MAX_INIT       (-0x200)
#define JFG_WEATHER_MAX_TYPE             2
#define JFG_WEATHER_MODE_SNOW            0
#define JFG_WEATHER_MODE_RAIN            1
#define JFG_WEATHER_PARTICLE_DATA_STRIDE 0x0C
#define JFG_WEATHER_VTX_PER_PARTICLE     4
#define JFG_WEATHER_VTX_ALPHA_OPAQUE     0xFFU
#define JFG_WEATHER_FRAMES_PER_SEC       60.0f

/* 32-byte frontend object slot in gEngineDataVar_348 and currentobjects. */
typedef struct JfgFrontSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    s8 flags_1C;
    s8 flags_1D;
    s8 flags_1E;
    s8 flags_1F;
} JfgFrontSlot;

STATIC_ASSERT(sizeof(JfgFrontSlot) == 0x20, "JfgFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgFrontSlot, scale) == 0x08, "JfgFrontSlot.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontSlot, pos) == 0x0C, "JfgFrontSlot.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontSlot, extra) == 0x18, "JfgFrontSlot.extra offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontSlot, flags_1C) == 0x1C, "JfgFrontSlot.flags_1C offset mismatch");

/* Setup descriptor passed to objSetupObject by loadFrontEndItem. */
typedef struct JfgFrontObjSetup {
    s16 type_id;
    s8 size_flags;
    s8 reserved_03;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s8 rot_z;
    s8 rot_y;
    s8 rot_x;
    s8 reserved_0D;
} JfgFrontObjSetup;

STATIC_ASSERT(offsetof(JfgFrontObjSetup, size_flags) == 0x02, "JfgFrontObjSetup.size_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjSetup, pos_x) == 0x04, "JfgFrontObjSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjSetup, rot_z) == 0x0A, "JfgFrontObjSetup.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjSetup, rot_y) == 0x0B, "JfgFrontObjSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjSetup, rot_x) == 0x0C, "JfgFrontObjSetup.rot_x offset mismatch");

/* Object definition header field checked after spawning a frontend object. */
typedef struct JfgFrontObjDef {
    u8 reserved_00[0x1F];
    s8 anim_flag_1F;
} JfgFrontObjDef;

STATIC_ASSERT(offsetof(JfgFrontObjDef, anim_flag_1F) == 0x1F, "JfgFrontObjDef.anim_flag_1F offset mismatch");

/* Sub-state entry whose +0x0A byte is initialized on spawned frontend objects. */
typedef struct JfgFrontObjSubState {
    u8 reserved_00[0x0A];
    s8 mode_0A;
} JfgFrontObjSubState;

STATIC_ASSERT(offsetof(JfgFrontObjSubState, mode_0A) == 0x0A, "JfgFrontObjSubState.mode_0A offset mismatch");

/* Spawned frontend object header slice accessed by loadFrontEndItem. */
typedef struct JfgFrontObjInstance {
    u8 reserved_00[0x40];
    JfgFrontObjDef *def_40;
    u8 reserved_44[0x28];
    JfgFrontObjSubState **state_6C;
} JfgFrontObjInstance;

STATIC_ASSERT(offsetof(JfgFrontObjInstance, def_40) == 0x40, "JfgFrontObjInstance.def_40 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFrontObjInstance, state_6C) == 0x6C, "JfgFrontObjInstance.state_6C offset mismatch");
#endif

/* 44-byte weather preset/active configuration record (gEngineDataVar_353 / gEngineDataVar_355). */
typedef struct JfgWeatherConfig {
    u32 particle_data_word;
    s32 variant_count;
    u32 mode_or_tex_word;
    s32 origin_x;
    s32 origin_y;
    s32 origin_z;
    s32 mask_x;
    s32 mask_y;
    s32 mask_z;
    s16 half_w;
    s16 half_h;
    u32 reserved_28;
} JfgWeatherConfig;

STATIC_ASSERT(sizeof(JfgWeatherConfig) == 0x2C, "JfgWeatherConfig must be 44 bytes");
STATIC_ASSERT(offsetof(JfgWeatherConfig, mode_or_tex_word) == 0x08, "JfgWeatherConfig.mode_or_tex_word offset mismatch");
STATIC_ASSERT(offsetof(JfgWeatherConfig, mask_x) == 0x18, "JfgWeatherConfig.mask_x offset mismatch");

/* 64-byte weather interpolation state (gEngineStateVar_451). */
typedef struct JfgWeatherState {
    s32 density_cur;
    s32 density_step;
    s32 density_target;
    s32 vel_x_cur;
    s32 vel_x_step;
    s32 vel_x_target;
    s32 vel_y_cur;
    s32 vel_y_step;
    s32 vel_y_target;
    s32 vel_z_cur;
    s32 vel_z_step;
    s32 vel_z_target;
    s32 alpha_cur;
    s32 alpha_step;
    s32 alpha_target;
    s32 timer;
} JfgWeatherState;

STATIC_ASSERT(sizeof(JfgWeatherState) == 0x40, "JfgWeatherState must be 64 bytes");
STATIC_ASSERT(offsetof(JfgWeatherState, alpha_cur) == 0x30, "JfgWeatherState.alpha_cur offset mismatch");
STATIC_ASSERT(offsetof(JfgWeatherState, timer) == 0x3C, "JfgWeatherState.timer offset mismatch");

/* 8-byte weather depth/fog limits (gEngineStateVar_452). */
typedef struct JfgWeatherLimits {
    s16 min_z;
    s16 max_z;
    s32 cur_z;
} JfgWeatherLimits;

STATIC_ASSERT(sizeof(JfgWeatherLimits) == 8, "JfgWeatherLimits must be 8 bytes");

/* 16-byte weather particle entry (gEngineDataVar_354). */
typedef struct JfgWeatherParticle {
    s32 x;
    s32 y;
    s32 z;
    s8 phase_x;
    s8 phase_y;
    s8 phase_z;
    s8 variant;
} JfgWeatherParticle;

STATIC_ASSERT(sizeof(JfgWeatherParticle) == 0x10, "JfgWeatherParticle must be 16 bytes");

/* 10-byte weather vertex entry (gEngineDataVar_361[0..1]). */
typedef struct Wave3bMenuRenderJfgWeatherVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Wave3bMenuRenderJfgWeatherVtx;

STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgWeatherVtx) == 0x0A, "JfgWeatherVtx must be 10 bytes");

/* 16-byte weather triangle descriptor (gEngineDataVar_359). */
typedef struct JfgWeatherTri {
    u8 flags;
    u8 v0;
    u8 v1;
    u8 v2;
    s16 s0;
    s16 t0;
    s16 s1;
    s16 t1;
    s16 s2;
    s16 t2;
} JfgWeatherTri;

STATIC_ASSERT(sizeof(JfgWeatherTri) == 0x10, "JfgWeatherTri must be 16 bytes");

/* 2-byte texture header prefix storing log2 dimensions. */
typedef struct JfgWeatherTexHdr {
    u8 width_shift;
    u8 height_shift;
} JfgWeatherTexHdr;

/* ABI and typed-access inline helpers (keeps .c files free of casts). */
static inline u32 jfgSpriteDataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgSpriteAddrWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgSpriteKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_SCREEN_KSEG0_WRAP_BASE;
}

static inline u32 jfgSpriteBytesWord(BytePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 *jfgSpriteOpaqueAsS32Ptr(OpaquePtr ptr) {
    return (s32 *)ptr;
}

static inline BytePtr jfgSpriteOpaqueAsBytes(OpaquePtr ptr) {
    return (BytePtr)ptr;
}

static inline u32 jfgSpriteOpaqueWord(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline OpaquePtr jfgSpriteWordAsOpaque(u32 word) {
    return (OpaquePtr)(uintptr_t)word;
}

static inline s32 *jfgSpriteS32WordAsPtr(s32 word) {
    return (s32 *)(intptr_t)word;
}

static inline u32 *jfgSpriteWordAsU32Ptr(u32 word) {
    return (u32 *)(uintptr_t)word;
}

static inline const s32 *jfgSpriteU32AsConstS32Ptr(const u32 *ptr) {
    return (const s32 *)(const void *)ptr;
}

static inline s32 *jfgSpriteU32AsS32Ptr(u32 *ptr) {
    return (s32 *)(void *)ptr;
}

static inline BytePtr jfgSpriteAlignDown16(BytePtr ptr) {
    uintptr_t addr = (uintptr_t)ptr;
    return (BytePtr)(addr - (addr & (uintptr_t)JFG_SCREEN_ALIGN_MASK));
}

static inline s32 *jfgSpriteMainExtFallback(void) {
    return &gMainExtData_305;
}

static inline BytePtr jfgScreenPixelStart(s32 screen_word) {
    return (BytePtr)(uintptr_t)(u32)screen_word + JFG_SCREEN_DATA_OFFSET;
}

static inline void jfgSpriteViGetCurrentSize(u32 *out_w, u32 *out_h) {
    viGetCurrentSize((s32 *)(void *)out_w, (s32 *)(void *)out_h);
}

static inline void jfgSpriteEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgSpriteWriteS8Global(void *addr, s8 val) {
    *(s8 *)addr = val;
}

static inline const s16 *jfgFrontAssetDefTable(void) {
    return (const s16 *)(const void *)gEngineDataVar_345;
}

static inline OpaquePtr *jfgFrontAssetPtrs(void) {
    return (OpaquePtr *)(void *)&frontendptrs;
}

static inline u8 *jfgFrontAssetLoadedFlags(void) {
    return (u8 *)(void *)&gEngineStateVar_447;
}

static inline const JfgFrontSlot *jfgFrontDefaultSlots(void) {
    return (const JfgFrontSlot *)(const void *)&gEngineDataVar_348;
}

static inline JfgFrontSlot *jfgFrontCurrentSlots(void) {
    return (JfgFrontSlot *)(void *)&currentobjects;
}

static inline s32 *jfgFrontPolySlotArray(void) {
    return &gEngineStateVar_434;
}

static inline s32 *jfgFrontJoyHeldTable(void) {
    return &frontJoyHeld;
}

static inline s32 *jfgFrontJoyPressedTable(void) {
    return &frontJoyPressed;
}

static inline s8 *jfgFrontJoyDxTable(void) {
    return &frontJoyDx;
}

static inline s8 *jfgFrontJoyDyTable(void) {
    return &frontJoyDy;
}

static inline s32 *jfgFrontJoyPrevSlot(s32 player_idx) {
    if (player_idx == 0) {
        return &gEngineStateVar_443;
    }
    if (player_idx == 1) {
        return &gEngineStateVar_444;
    }
    if (player_idx == 2) {
        return &gEngineStateVar_445;
    }
    return &gEngineStateVar_446;
}

static inline s8 *jfgFrontJoyDxRepeatSlot(s32 player_idx) {
    if (player_idx == 0) {
        return &frontJoyDxRepeat;
    }
    if (player_idx == 1) {
        return &gEngineStateVar_436;
    }
    if (player_idx == 2) {
        return &gEngineStateVar_437;
    }
    return &gEngineStateVar_438;
}

static inline s8 *jfgFrontJoyDyRepeatSlot(s32 player_idx) {
    if (player_idx == 0) {
        return &gEngineStateVar_439;
    }
    if (player_idx == 1) {
        return &gEngineStateVar_440;
    }
    if (player_idx == 2) {
        return &gEngineStateVar_441;
    }
    return &gEngineStateVar_442;
}

static inline const JfgWeatherConfig *jfgWeatherPresets(void) {
    return (const JfgWeatherConfig *)(const void *)&gEngineDataVar_353;
}

static inline JfgWeatherConfig *jfgWeatherConfig(void) {
    return (JfgWeatherConfig *)(void *)&gEngineDataVar_355;
}

static inline JfgWeatherState *jfgWeatherState(void) {
    return (JfgWeatherState *)(void *)&gEngineStateVar_451;
}

static inline JfgWeatherLimits *jfgWeatherLimits(void) {
    return (JfgWeatherLimits *)(void *)&gEngineStateVar_452;
}

static inline u32 *jfgWeatherVtxBufWords(void) {
    return (u32 *)(void *)&gEngineDataVar_361;
}

static inline Wave3bMenuRenderJfgWeatherVtx *jfgWeatherVtxBufPtr(u32 word) {
    return (Wave3bMenuRenderJfgWeatherVtx *)(uintptr_t)word;
}

static inline JfgWeatherParticle *jfgWeatherParticles(void) {
    return (JfgWeatherParticle *)(void *)gEngineDataVar_354;
}

static inline JfgWeatherTri *jfgWeatherTris(void) {
    return (JfgWeatherTri *)(void *)gEngineDataVar_359;
}

static inline const JfgWeatherTexHdr *jfgWeatherTexHdr(u32 word) {
    return (const JfgWeatherTexHdr *)(uintptr_t)word;
}

static inline JfgFrontObjInstance *jfgFrontObjFromSetupResult(s32 *raw) {
    return (JfgFrontObjInstance *)(void *)raw;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B16_H */
