#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B06_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B06_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI adapters for
 * src/game/modules/menu/mod_menu_4_helpers.c and
 * src/game/modules/menu/mod_menu_4_ops.c (batch wave6b_mods_menu_b06).
 */

/* Tribal / region summary screen constants. */
#define JFG_MENU_WORLD_COUNT            0x0F
#define JFG_MENU_REGION_SAVE_COUNT      31
#define JFG_MENU_REGION_BUF_SIZE        56
#define JFG_MENU_WEAPON_STAT_COUNT      16
#define JFG_MENU_DPAD_SLOT_COUNT        4
#define JFG_MENU_DPAD_WEAPON_OFFSET     0x0A
#define JFG_MENU_CHAR_SLOT_COUNT        3

#define JFG_MENU_JOY_AXIS_THRESH        0x20
#define JFG_MENU_JOY_B_MASK             0x4000U
#define JFG_MENU_PAUSE_SCREEN_MAIN      1

#define JFG_MENU_SND_MOVE               0x16B
#define JFG_MENU_SND_BUMP               0x16E
#define JFG_MENU_SND_REVEAL             0x190
#define JFG_MENU_TUNE_REGION_STATS      0x2AU

#define JFG_MENU_FONT_DEFAULT           2
#define JFG_MENU_ALPHA_FULL             0xFF
#define JFG_MENU_COLOUR_BYTE_FF         ((s8)0xFF)
#define JFG_MENU_COLOUR_BYTE_C0         ((s8)0xC0)

#define JFG_MENU_CAM_FOV_TRIBAL         52.0f
#define JFG_MENU_TRIBAL_ICON_SCALE      0.75f

#define JFG_MENU_OBJ_WEAPON_SLOT        0
#define JFG_MENU_OBJ_TRIBAL_ICON        0x0D
#define JFG_MENU_OBJ_CLOCK_ICON         0x35

#define JFG_MENU_TEXT_TIME_ELAPSED      0x2C8
#define JFG_MENU_TEXT_KILLS             0x538
#define JFG_MENU_TEXT_TRIBAL_STATUS     0x60C
#define JFG_MENU_TEXT_REGION_BASE       0x65C
#define JFG_MENU_TEXT_WEAPON_BASE       0x0E4
#define JFG_MENU_TEXT_TRIBALS_LEFT      0x728
#define JFG_MENU_TEXT_STAT_CAT_BASE     0x72C
#define JFG_MENU_TEXT_STAT_SAVED        0x7E4
#define JFG_MENU_TEXT_STAT_DEAD         0x7E8
#define JFG_MENU_TEXT_STAT_REMAIN       0x7EC
#define JFG_MENU_TEXT_NEW_RECORD        0x7F0
#define JFG_MENU_TEXT_REGION_SUMMARY    0x7F4
#define JFG_MENU_TEXT_TIME_TAKEN        0x7F8
#define JFG_MENU_TEXT_BEST_TIME_LABEL   0x738

#define JFG_MENU_FLAG_CHAR_VELA         0
#define JFG_MENU_FLAG_CHAR_LUPUS        2
#define JFG_MENU_FLAG_ALL_TRIBALS       0x58

#define JFG_MENU_REGION_SUMMARY_MAX_T   0x12C
#define JFG_MENU_BLINK_PERIOD           0x5A
#define JFG_MENU_BLINK_ON_THRESH        0x1FU
#define JFG_MENU_REVEAL_T_TRIBALS       0x1E
#define JFG_MENU_REVEAL_T_STAT0         0x3C
#define JFG_MENU_REVEAL_T_STAT1         0x5A
#define JFG_MENU_REVEAL_T_STAT2         0x78
#define JFG_MENU_REVEAL_T_TIME          0x96

#define JFG_MENU_BAR_MAX_RECTS          64
#define JFG_MENU_BAR_STEP_PX            4
#define JFG_MENU_BAR_COLOUR_CYCLE_ID    0x3B
#define JFG_MENU_BAR_COLOUR_CYCLE_PERIOD 0x3C
#define JFG_MENU_BAR_FILL_ALPHA         0xFF
#define JFG_MENU_BAR_BG_ALPHA           0x30

#define JFG_MENU_DL_SETFOGCOLOR         0xF8000000U
#define JFG_MENU_DL_FOG_MOVEWORD        0xBC000008U
#define JFG_MENU_DL_FOG_DATA            0x64009867U

#define JFG_MENU_TRIBAL_INIT_VAL        0x90

/* Worlds with wider world icons positioned at X = -0x55 on the tribal screen. */
typedef enum JfgTribalWorldId {
    JFG_TRIBAL_WORLD_1  = 1,
    JFG_TRIBAL_WORLD_2  = 2,
    JFG_TRIBAL_WORLD_3  = 3,
    JFG_TRIBAL_WORLD_6  = 6,
    JFG_TRIBAL_WORLD_8  = 8,
    JFG_TRIBAL_WORLD_9  = 9,
    JFG_TRIBAL_WORLD_12 = 12
} JfgTribalWorldId;

/* Weapon summary categories displayed by frontdisplayregion_step_11. */
typedef enum JfgRegionStatType {
    JFG_REGION_STAT_KILLS    = 0,
    JFG_REGION_STAT_ACCURACY = 1,
    JFG_REGION_STAT_SHOTS    = 2
} JfgRegionStatType;

/* 8-byte per-region saved tribal counts, kill score, and best time. */
typedef struct JfgMenuRegionSaveStats {
    u8 tribals_saved;           /* 0x00 */
    u8 tribals_dead;            /* 0x01 */
    u16 best_score;             /* 0x02 */
    s32 best_time;              /* 0x04 */
} JfgMenuRegionSaveStats;

STATIC_ASSERT(sizeof(JfgMenuRegionSaveStats) == 0x08, "JfgMenuRegionSaveStats must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMenuRegionSaveStats, best_score) == 0x02, "JfgMenuRegionSaveStats.best_score offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuRegionSaveStats, best_time) == 0x04, "JfgMenuRegionSaveStats.best_time offset mismatch");

/* 118-byte per-character save block inside JfgMenuGameSave (starting at +0x1C0). */
typedef struct JfgMenuCharSaveBlock {
    u16 unlocked_worlds;        /* 0x00 */
    u8 reserved_02[0x0B];       /* 0x02..0x0C */
    u8 current_world;           /* 0x0D */
    u8 reserved_0E[0x68];       /* 0x0E..0x75 */
} JfgMenuCharSaveBlock;

STATIC_ASSERT(sizeof(JfgMenuCharSaveBlock) == 0x76, "JfgMenuCharSaveBlock must be 118 bytes");
STATIC_ASSERT(offsetof(JfgMenuCharSaveBlock, current_world) == 0x0D, "JfgMenuCharSaveBlock.current_world offset mismatch");

/* Save/game state slice returned by mainGetGame(). */
typedef struct JfgMenuGameSave {
    u8 reserved_00[0x03];                       /* 0x000..0x002 */
    s8 save_slot;                               /* 0x003 */
    u8 cur_tribals_saved;                       /* 0x004 */
    u8 cur_tribals_dead;                        /* 0x005 */
    u8 cur_tribals_remaining;                   /* 0x006 */
    u8 reserved_07[0x1B9];                      /* 0x007..0x1BF */
    JfgMenuCharSaveBlock chars[JFG_MENU_CHAR_SLOT_COUNT]; /* 0x1C0..0x321 */
    u8 reserved_322[0x12];                      /* 0x322..0x333 */
    JfgMenuRegionSaveStats regions[JFG_MENU_REGION_SAVE_COUNT]; /* 0x334..0x42B */
    u8 reserved_42C[0x48];                      /* 0x42C..0x473 */
    u32 weapon_shots[JFG_MENU_WEAPON_STAT_COUNT]; /* 0x474..0x4B3 */
    u32 weapon_hits[JFG_MENU_WEAPON_STAT_COUNT];  /* 0x4B4..0x4F3 */
    u16 weapon_kills[JFG_MENU_WEAPON_STAT_COUNT]; /* 0x4F4..0x513 */
    u32 level_time_ticks;                       /* 0x514..0x517 */
    u8 reserved_518[0x1C];                      /* 0x518..0x533 */
    u8 dpad_weapons[JFG_MENU_DPAD_SLOT_COUNT];  /* 0x534..0x537 */
} JfgMenuGameSave;

STATIC_ASSERT(offsetof(JfgMenuGameSave, save_slot) == 0x003, "JfgMenuGameSave.save_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, cur_tribals_saved) == 0x004, "JfgMenuGameSave.cur_tribals_saved offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, cur_tribals_dead) == 0x005, "JfgMenuGameSave.cur_tribals_dead offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, cur_tribals_remaining) == 0x006, "JfgMenuGameSave.cur_tribals_remaining offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, chars) == 0x1C0, "JfgMenuGameSave.chars offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, regions) == 0x334, "JfgMenuGameSave.regions offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, weapon_shots) == 0x474, "JfgMenuGameSave.weapon_shots offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, weapon_hits) == 0x4B4, "JfgMenuGameSave.weapon_hits offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, weapon_kills) == 0x4F4, "JfgMenuGameSave.weapon_kills offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, level_time_ticks) == 0x514, "JfgMenuGameSave.level_time_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameSave, dpad_weapons) == 0x534, "JfgMenuGameSave.dpad_weapons offset mismatch");

/* Active level header slice returned by levelGetLevel(). */
typedef struct JfgMenuLevelState {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    s8 world_id;                /* 0x20 */
    u8 reserved_21[0xE1];       /* 0x21..0x101 */
    u8 region_id;               /* 0x102 */
} JfgMenuLevelState;

STATIC_ASSERT(offsetof(JfgMenuLevelState, world_id) == 0x20, "JfgMenuLevelState.world_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuLevelState, region_id) == 0x102, "JfgMenuLevelState.region_id offset mismatch");

/* Player object prefix with state pointer at +0x68. */
typedef struct JfgMenuPlayerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    BytePtr state;              /* 0x68 */
} JfgMenuPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuPlayerObj, state) == 0x68, "JfgMenuPlayerObj.state offset mismatch");
#endif

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMenuObjectSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    f32 extra;                  /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
} JfgMenuObjectSlot;

STATIC_ASSERT(sizeof(JfgMenuObjectSlot) == 0x20, "JfgMenuObjectSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMenuObjectSlot, def_idx) == 0x06, "JfgMenuObjectSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObjectSlot, scale) == 0x08, "JfgMenuObjectSlot.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObjectSlot, pos) == 0x0C, "JfgMenuObjectSlot.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObjectSlot, extra) == 0x18, "JfgMenuObjectSlot.extra offset mismatch");

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgMenuRect {
    s16 x0;                     /* 0x00 */
    s16 y0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 y1;                     /* 0x06 */
    u32 color;                  /* 0x08 */
} JfgMenuRect;

STATIC_ASSERT(sizeof(JfgMenuRect) == 0x0C, "JfgMenuRect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMenuRect, color) == 0x08, "JfgMenuRect.color offset mismatch");

/* 16-byte colour-cycle runtime state passed to initColourCycle / updateColourCycle. */
typedef struct JfgMenuColourCycle {
    s32 step_idx;               /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 rgba[4];                 /* 0x08 */
    OpaquePtr table;            /* 0x0C */
} JfgMenuColourCycle;

STATIC_ASSERT(offsetof(JfgMenuColourCycle, rgba) == 0x08, "JfgMenuColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMenuColourCycle) == 0x10, "JfgMenuColourCycle must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMenuColourCycle, table) == 0x0C, "JfgMenuColourCycle.table offset mismatch");
#endif

/* Zero-cast ABI adapters and overlay data helpers. */

static inline BytePtr *jfgMenuGlobalGfxSlot(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenuGlobalMtxSlot(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 jfgMenuGlobalMtxWord(void) {
    return (s32)(intptr_t)&frontmtx;
}

static inline void jfgMenuEmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline JfgMenuObjectSlot *jfgMenuCurrentObjects(void) {
    return (JfgMenuObjectSlot *)(void *)&currentobjects;
}

static inline s32 jfgMenuIsItemLoaded(s32 item_id) {
    const s32 *slots = (const s32 *)(const void *)&frontendptrs;
    return slots[item_id] != 0;
}

static inline s8 jfgMenuJoyDxAt(s32 player_idx) {
    const s8 *table = &frontJoyDx;
    return table[player_idx];
}

static inline const s8 *jfgMenuTribalTable(void) {
    return (const s8 *)(const void *)tribaltable;
}

static inline JfgMenuGameSave *jfgMenuGameSave(void) {
    return mainGetGame();
}

static inline JfgMenuLevelState *jfgMenuLevelState(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgMenuPlayerObj *jfgMenuPlayerFromWord(s32 raw_word) {
    return (JfgMenuPlayerObj *)(uintptr_t)(u32)raw_word;
}

static inline s16 *jfgMenuDpadSlots(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_42;
}

static inline s16 *jfgMenuS32AsS16(s32 *slot) {
    return (s16 *)(void *)slot;
}

static inline const char *jfgMenuStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline s32 jfgMenuFrontTextWord(s32 byte_offset) {
    return front_text[byte_offset / 4];
}

static inline s32 jfgMenuFrontTextIndexedWord(s32 base_byte_offset, s32 index) {
    return front_text[(base_byte_offset / 4) + index];
}

static inline void jfgMenuPrintXY(s32 x, s32 y, s32 text_id, s32 align) {
    /* TODO: binary passes (&frontgfx, x, y, text_id, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, text_id);
}

static inline void jfgMenuPrintXYStr(s32 x, s32 y, const char *str, s32 align) {
    /* TODO: binary passes (&frontgfx, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, (s32)(intptr_t)str);
}

static inline void jfgMenuPrintXYPtr(BytePtr *gfx_ptr, s32 x, s32 y, s32 text_id, s32 align) {
    /* TODO: binary passes (gfx_ptr, x, y, text_id, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)gfx_ptr, x, y, text_id);
}

static inline void jfgMenuPrintXYPtrStr(BytePtr *gfx_ptr, s32 x, s32 y, const char *str, s32 align) {
    /* TODO: binary passes (gfx_ptr, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)gfx_ptr, x, y, (s32)(intptr_t)str);
}

static inline void jfgMenuGetHourTime(s32 ticks, char *hours_buf, char *mins_buf, char *secs_buf, char *cs_buf) {
    frontGetHourTime(
        ticks,
        (s32)(intptr_t)hours_buf,
        (s32)(intptr_t)mins_buf,
        (s32)(intptr_t)secs_buf,
        (s32)(intptr_t)cs_buf
    );
}

static inline void jfgMenuDrawRectangles(BytePtr *gfx_ptr, s32 count, OpaquePtr rects, s32 flags) {
    /* TODO: binary passes s32 count in $a1; game_api.h types frontDrawRectangles(..., s16 *, ...). */
    frontDrawRectangles(gfx_ptr, (s16 *)(intptr_t)count, rects, flags);
}

static inline s32 jfgMenuStringWidth(const char *str, s32 font_id, s32 scale) {
    return fontStringWidth((BytePtr)(uintptr_t)str, font_id, scale);
}

static inline s32 jfgMenuFrontTextWidth(s32 text_id, s32 font_id, s32 scale) {
    return fontStringWidth((BytePtr)(uintptr_t)(u32)text_id, font_id, scale);
}

static inline void jfgMenuDrawWindow(BytePtr *gfx_ptr, s32 style, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    fxDrawWindow((s32)(intptr_t)gfx_ptr, style, x, y, w, h, alpha);
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B06_H */
