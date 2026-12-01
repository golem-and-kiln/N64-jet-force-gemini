#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B18_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B18_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global accessors for:
 *   - src/game/modules/menu/mod_menu_8_ext.c
 *   - src/game/modules/menu/mod_menu_8_extra.c
 * (batch wave6b_mods_menu_b18).
 */

/* Multiplayer mode-select constants (mod_062_frontcleanupmultimodeselect). */
#define JFG_MM_ROW_LIMIT                 1
#define JFG_MM_ROW_TYPE_OR_LEVEL         2
#define JFG_MM_ROW_RADAR_OR_BOOST        3
#define JFG_MM_ROW_LEVEL_OR_AMMO         4
#define JFG_MM_ROW_SPACER                5
#define JFG_MM_ROW_OBJECTS_OR_LAPS       6
#define JFG_MM_ROW_START_MATCH           7
#define JFG_MM_ROW_NAV_MODE              8

#define JFG_MM_DM_TYPE_TIME              0
#define JFG_MM_DM_TYPE_KILLS             1
#define JFG_MM_DM_TYPE_LIVES             2
#define JFG_MM_DM_LEVEL_COUNT            8
#define JFG_MM_DM_TYPE_MAX               2
#define JFG_MM_DM_OBJ_LIST_MAX           2
#define JFG_MM_DM_TIME_MAX               29
#define JFG_MM_DM_KILLS_MAX              20
#define JFG_MM_DM_LIFE_MAX               9
#define JFG_MM_FRAMES_PER_MINUTE         0xE10

#define JFG_MM_RACE_TYPE_LAPS            0
#define JFG_MM_RACE_TYPE_TIME            1
#define JFG_MM_RACE_LEVEL_COUNT          4
#define JFG_MM_RACE_LAPS_MAX             50
#define JFG_MM_RACE_TIME_MAX             60
#define JFG_MM_RACE_PICKUP_COUNT         8
#define JFG_MM_RACE_BOOST_MAX            10
#define JFG_MM_RACE_GAME_TYPE            4

#define JFG_MM_TARGET_LEVEL_COUNT        3
#define JFG_MM_TARGET_AMMO_COUNT         5
#define JFG_MM_TARGET_CURSOR_COUNT       3
#define JFG_MM_TARGET_GAME_TYPE          6

#define JFG_MM_SFX_ADJUST                0x16C
#define JFG_MM_SFX_CONFIRM               0x16D
#define JFG_MM_LEVEL_EXIT_TRANSITION     0x10

/* front_text[] pointer-table indices (byte_offset / 4). */
#define JFG_MM_TEXT_MINUTES              (0x528 / 4)
#define JFG_MM_TEXT_MINUTE               (0x52C / 4)
#define JFG_MM_TEXT_LIVES                (0x530 / 4)
#define JFG_MM_TEXT_LIFE                 (0x534 / 4)
#define JFG_MM_TEXT_KILLS                (0x538 / 4)
#define JFG_MM_TEXT_KILL                 (0x53C / 4)
#define JFG_MM_TEXT_LAPS                 (0x554 / 4)
#define JFG_MM_TEXT_RACE_PICKUPS_BASE    (0x55C / 4)
#define JFG_MM_TEXT_START_BOOST          (0x560 / 4)
#define JFG_MM_TEXT_UNLIMITED            (0x580 / 4)
#define JFG_MM_TEXT_AMMO_UNIT            (0x584 / 4)

/* Start screen constants (mod_063_frontcleanupstartscreen). */
#define JFG_START_STATE_FADE_IN          0
#define JFG_START_STATE_WAIT_PRESS       1
#define JFG_START_STATE_MENU_SELECT      2
#define JFG_START_STATE_MULTI_JOIN       3
#define JFG_START_STATE_DONE             4

#define JFG_START_DRAW_PRESS_START       0
#define JFG_START_DRAW_MENU              1
#define JFG_START_DRAW_HIDDEN            3

#define JFG_START_BTN_CONFIRM            0x9000
#define JFG_START_BTN_BACK               0x4000
#define JFG_START_OPTION_MULTI           1
#define JFG_START_FRONT_GAME_SETUP       0x18
#define JFG_START_MULTI_CHAR_LEVEL       0xA1
#define JFG_START_TUNE_TITLE             0x0B
#define JFG_START_TUNE_VOL_MAX           0x7F
#define JFG_START_LOGO_HOLD_FRAMES       0x168
#define JFG_START_PULSE_PHASE_INIT       0xC000U

#define JFG_START_SFX_MOVE               0x16B
#define JFG_START_SFX_CONFIRM            0x16D
#define JFG_START_SFX_BLOCKED            0x16E

#define JFG_START_DL_OTHERMODE_HI        0xEF082C0FU
#define JFG_START_DL_OTHERMODE_LO        0x00504340U
#define JFG_START_DL_SETPRIMCOLOR        0xFA000000U
#define JFG_START_DL_RDPPIPESYNC         0xE7000000U
#define JFG_START_DL_VTX_BASE            0x04000062U
#define JFG_START_DL_TRI_CMD             0x05710080U

#define JFG_START_FRONT_PTR_TILE_0       (0x198 / 4)
#define JFG_START_FRONT_PTR_TILE_1       (0x19C / 4)
#define JFG_START_FRONT_PTR_TILE_2       (0x1A0 / 4)
#define JFG_START_FRONT_PTR_TILE_3       (0x1A4 / 4)

/* Global unlock flags slice at &globalflags (0x800FF318). */
typedef struct JfgGlobalUnlockFlags {
    u8 reserved_00[0x68];
    u16 dm_level_unlock_mask;       /* 0x68 (0x800FF380) */
    u8 race_level_unlock_mask;      /* 0x6A (0x800FF382 / gMainExtData_186) */
    u8 target_level_unlock_mask;    /* 0x6B (0x800FF383 / gMainExtData_187) */
} JfgGlobalUnlockFlags;

STATIC_ASSERT(offsetof(JfgGlobalUnlockFlags, dm_level_unlock_mask) == 0x68, "JfgGlobalUnlockFlags.dm_level_unlock_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgGlobalUnlockFlags, race_level_unlock_mask) == 0x6A, "JfgGlobalUnlockFlags.race_level_unlock_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgGlobalUnlockFlags, target_level_unlock_mask) == 0x6B, "JfgGlobalUnlockFlags.target_level_unlock_mask offset mismatch");

/* 4-player multiplayer score/fade slots starting at &gameoverFade (0x800FF1B8..0x800FF1BF). */
typedef struct JfgMultiFadeSlots {
    s16 slots[4];
} JfgMultiFadeSlots;

STATIC_ASSERT(sizeof(JfgMultiFadeSlots) == 8, "JfgMultiFadeSlots must be 8 bytes");

/* 160-byte multiplayer slot starting at &multiPlayer (0x800FED50). */
typedef struct JfgMultiPlayerEntry {
    u8 reserved_00[0x12];
    s8 race_laps;
    u8 reserved_13[0x8D];
} JfgMultiPlayerEntry;

STATIC_ASSERT(sizeof(JfgMultiPlayerEntry) == 0xA0, "JfgMultiPlayerEntry must be 160 bytes");
STATIC_ASSERT(offsetof(JfgMultiPlayerEntry, race_laps) == 0x12, "JfgMultiPlayerEntry.race_laps offset mismatch");

/* Mode-select UI icon frame slots + lookup tables at gMod062_frontcleanupmultimodesel_data_7 (0x810AE9C4..0x810AE9E7). */
typedef struct JfgMultiModeIconTables {
    s8 slot_frames[8];              /* 0x00: 0x810AE9C4 */
    u8 reserved_08[0x10];           /* 0x08..0x17 */
    s8 race_level_icon[4];          /* 0x18: 0x810AE9DC */
    s8 dm_type_icon[4];             /* 0x1C: 0x810AE9E0 */
    s8 race_type_icon[4];           /* 0x20: 0x810AE9E4 */
} JfgMultiModeIconTables;

STATIC_ASSERT(sizeof(JfgMultiModeIconTables) == 0x24, "JfgMultiModeIconTables must be 36 bytes");
STATIC_ASSERT(offsetof(JfgMultiModeIconTables, race_level_icon) == 0x18, "JfgMultiModeIconTables.race_level_icon offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeIconTables, dm_type_icon) == 0x1C, "JfgMultiModeIconTables.dm_type_icon offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeIconTables, race_type_icon) == 0x20, "JfgMultiModeIconTables.race_type_icon offset mismatch");

/* 4-byte deathmatch level entry at gMod062_frontcleanupmultimodesel_data_8 (0x810AE9E8). */
typedef struct JfgDmLevelEntry {
    u16 unlock_bit;
    s16 level_id;
} JfgDmLevelEntry;

STATIC_ASSERT(sizeof(JfgDmLevelEntry) == 4, "JfgDmLevelEntry must be 4 bytes");

/* Deathmatch level table + mode lookup tables spanning gMod062_frontcleanupmultimodesel_data_8 (0x810AE9E8..0x810AEA1B). */
typedef struct JfgDmConfigBlock {
    JfgDmLevelEntry levels[JFG_MM_DM_LEVEL_COUNT]; /* 0x00: 0x810AE9E8 */
    s16 limit_text_ids[4];                         /* 0x20: 0x810AEA08 */
    s32 game_types[3];                             /* 0x28: 0x810AEA10 */
} JfgDmConfigBlock;

STATIC_ASSERT(sizeof(JfgDmConfigBlock) == 0x34, "JfgDmConfigBlock must be 52 bytes");
STATIC_ASSERT(offsetof(JfgDmConfigBlock, limit_text_ids) == 0x20, "JfgDmConfigBlock.limit_text_ids offset mismatch");
STATIC_ASSERT(offsetof(JfgDmConfigBlock, game_types) == 0x28, "JfgDmConfigBlock.game_types offset mismatch");

/* 6-byte race level entry at gMod062_frontcleanupmultimodesel_data_9 (0x810AEA1C). */
typedef struct JfgRaceLevelEntry {
    u16 unlock_bit;
    s16 level_id;
    u8 single_screen;
    u8 reserved_05;
} JfgRaceLevelEntry;

STATIC_ASSERT(sizeof(JfgRaceLevelEntry) == 6, "JfgRaceLevelEntry must be 6 bytes");
STATIC_ASSERT(offsetof(JfgRaceLevelEntry, single_screen) == 0x04, "JfgRaceLevelEntry.single_screen offset mismatch");

/* Race level table + limit text IDs spanning gMod062_frontcleanupmultimodesel_data_9 (0x810AEA1C..0x810AEA37). */
typedef struct JfgRaceConfigBlock {
    JfgRaceLevelEntry levels[JFG_MM_RACE_LEVEL_COUNT]; /* 0x00: 0x810AEA1C */
    s16 limit_text_ids[2];                             /* 0x18: 0x810AEA34 */
} JfgRaceConfigBlock;

STATIC_ASSERT(sizeof(JfgRaceConfigBlock) == 0x1C, "JfgRaceConfigBlock must be 28 bytes");
STATIC_ASSERT(offsetof(JfgRaceConfigBlock, limit_text_ids) == 0x18, "JfgRaceConfigBlock.limit_text_ids offset mismatch");

/* 8-byte target-range level entry at gMod062_frontcleanupmultimodesel_data_10 (0x810AEA38). */
typedef struct JfgTargetLevelEntry {
    u16 unlock_bit;
    s16 level_id;
    s32 game_time;
} JfgTargetLevelEntry;

STATIC_ASSERT(sizeof(JfgTargetLevelEntry) == 8, "JfgTargetLevelEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgTargetLevelEntry, game_time) == 0x04, "JfgTargetLevelEntry.game_time offset mismatch");

/* Target-range level table + ammo count table spanning gMod062_frontcleanupmultimodesel_data_10 (0x810AEA38..0x810AEA59). */
typedef struct JfgTargetConfigBlock {
    JfgTargetLevelEntry levels[JFG_MM_TARGET_LEVEL_COUNT]; /* 0x00: 0x810AEA38 */
    s16 ammo_counts[JFG_MM_TARGET_AMMO_COUNT];             /* 0x18: 0x810AEA50 */
} JfgTargetConfigBlock;

STATIC_ASSERT(offsetof(JfgTargetConfigBlock, ammo_counts) == 0x18, "JfgTargetConfigBlock.ammo_counts offset mismatch");

/* 12-byte start screen menu item descriptor (gMod063_frontcleanupstartscreen_data_11). */
typedef struct JfgStartMenuItem {
    s16 x;
    s16 y;
    s32 tex_list_word;
    s32 label_word;
} JfgStartMenuItem;

STATIC_ASSERT(sizeof(JfgStartMenuItem) == 0x0C, "JfgStartMenuItem must be 12 bytes");
STATIC_ASSERT(offsetof(JfgStartMenuItem, tex_list_word) == 0x04, "JfgStartMenuItem.tex_list_word offset mismatch");
STATIC_ASSERT(offsetof(JfgStartMenuItem, label_word) == 0x08, "JfgStartMenuItem.label_word offset mismatch");

/* 44-byte 2D sprite instance passed to camDo2DSprite on the start screen. */
typedef struct JfgStartSpriteInst {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[16];
    f32 sprite_param;
} JfgStartSpriteInst;

STATIC_ASSERT(sizeof(JfgStartSpriteInst) == 0x2C, "JfgStartSpriteInst must be 44 bytes");
STATIC_ASSERT(offsetof(JfgStartSpriteInst, rot_z) == 0x04, "JfgStartSpriteInst.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgStartSpriteInst, scale) == 0x08, "JfgStartSpriteInst.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgStartSpriteInst, pos) == 0x0C, "JfgStartSpriteInst.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgStartSpriteInst, sprite_param) == 0x28, "JfgStartSpriteInst.sprite_param offset mismatch");

/* Camera list header slice returned by camGetListPtr(). */
typedef struct JfgStartCamListHead {
    u8 reserved_00[4];
    s16 rot_z_04;
} JfgStartCamListHead;

STATIC_ASSERT(offsetof(JfgStartCamListHead, rot_z_04) == 0x04, "JfgStartCamListHead.rot_z_04 offset mismatch");

/* Shared display-list and global accessors. */
static inline BytePtr *jfgMenuGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenuMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgMenuMtxS32Cursor(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline BytePtr *jfgMenuVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline const JfgGlobalUnlockFlags *jfgMenuGlobalUnlockFlags(void) {
    return (const JfgGlobalUnlockFlags *)(const void *)&globalflags;
}

static inline void jfgMenuResetMultiFadeSlots(void) {
    JfgMultiFadeSlots *fade = (JfgMultiFadeSlots *)(void *)&gameoverFade;
    fade->slots[0] = 0;
    fade->slots[1] = 0;
    fade->slots[2] = 0;
    fade->slots[3] = 0;
}

static inline void jfgMenuSetAllRaceLaps(s8 laps) {
    JfgMultiPlayerEntry *players = (JfgMultiPlayerEntry *)(void *)&multiPlayer;
    players[0].race_laps = laps;
    players[1].race_laps = laps;
    players[2].race_laps = laps;
    players[3].race_laps = laps;
}

static inline s32 jfgMenuFrontTextWord(s32 index) {
    return front_text[index];
}

static inline s32 jfgMenuPrintXYWord(s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    return fontPrintXY((s16)(intptr_t)&frontgfx, x, y, text_word);
}

static inline s32 jfgMenuPrintXYStr(s32 x, s32 y, const void *str, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    return fontPrintXY((s16)(intptr_t)&frontgfx, x, y, (s32)(intptr_t)str);
}

static inline void jfgMenuFormatIntText(char *dst, const void *fmt_sym, s32 val, s32 text_word) {
    sprintf(dst, (const char *)fmt_sym, val, (const char *)(intptr_t)text_word);
}

static inline void jfgMenuFormatTextInt(char *dst, const void *fmt_sym, s32 text_word, s32 val) {
    sprintf(dst, (const char *)fmt_sym, (const char *)(intptr_t)text_word, val);
}

static inline void jfgMenuFormatTextText(char *dst, const void *fmt_sym, s32 text_word_a, s32 text_word_b) {
    sprintf(dst, (const char *)fmt_sym, (const char *)(intptr_t)text_word_a, (const char *)(intptr_t)text_word_b);
}

/* mod_062 overlay data/bss accessors. */
static inline JfgMultiModeIconTables *jfgMod062IconTables(void) {
    return (JfgMultiModeIconTables *)(void *)&gMod062_frontcleanupmultimodesel_data_7;
}

static inline const JfgDmConfigBlock *jfgMod062DmConfig(void) {
    return (const JfgDmConfigBlock *)(const void *)&gMod062_frontcleanupmultimodesel_data_8;
}

static inline const JfgRaceConfigBlock *jfgMod062RaceConfig(void) {
    return (const JfgRaceConfigBlock *)(const void *)&gMod062_frontcleanupmultimodesel_data_9;
}

static inline const JfgTargetConfigBlock *jfgMod062TargetConfig(void) {
    return (const JfgTargetConfigBlock *)(const void *)&gMod062_frontcleanupmultimodesel_data_10;
}

static inline s32 jfgMod062DmTypeText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_20)[idx];
}

static inline s32 jfgMod062DmLevelText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_21)[idx];
}

static inline s32 jfgMod062DmObjListText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_22)[idx];
}

static inline s32 jfgMod062RadarModeText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_23)[idx];
}

static inline s32 jfgMod062RaceLevelText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_24)[idx];
}

static inline s32 jfgMod062RaceTypeText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_25)[idx];
}

static inline s32 jfgMod062TargetLevelText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_26)[idx];
}

static inline s32 jfgMod062TargetCursorText(s32 idx) {
    return (&gMod062_frontcleanupmultimodesel_bss_27)[idx];
}

static inline void jfgMod062FreeFrontEndLists(void) {
    freeFrontEndList((s16 *)(void *)&gMod062_frontcleanupmultimodesel_data_4);
    freeFrontEndList((s16 *)(void *)&gMod062_frontcleanupmultimodesel_data_2);
}

/* mod_063 start screen accessors. */
static inline s8 *jfgStartPlayStatus(void) {
    return &playStatus;
}

static inline s32 jfgStartJoyPressed(s32 ctrl_idx) {
    return (&frontJoyPressed)[ctrl_idx];
}

static inline s8 jfgStartJoyDx(s32 ctrl_idx) {
    return (&frontJoyDx)[ctrl_idx];
}

static inline s32 jfgStartFrontendPtrWord(s32 word_idx) {
    return (&frontendptrs)[word_idx];
}

static inline s32 jfgStartMenuItemsAddrWord(void) {
    return (s32)(intptr_t)&gMod063_frontcleanupstartscreen_data_11;
}

static inline JfgStartMenuItem *jfgStartMenuItems(void) {
    return (JfgStartMenuItem *)(intptr_t)gMod063_frontcleanupstartscreen_data_8;
}

static inline void jfgStartLoadFrontEndList(void) {
    loadFrontEndList((s16 *)(void *)&gMod063_frontcleanupstartscreen_data_3);
}

static inline void jfgStartFreeFrontEndList(void) {
    freeFrontEndList((s16 *)(void *)&gMod063_frontcleanupstartscreen_data_3);
}

static inline OpaquePtr jfgStartObjWordAsOpaque(s32 obj_word) {
    return (OpaquePtr)(intptr_t)obj_word;
}

static inline const JfgStartCamListHead *jfgStartCamListHead(void) {
    return (const JfgStartCamListHead *)(const void *)camGetListPtr();
}

static inline void jfgStartEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)(u32)frontgfx;
    frontgfx += (s32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgStartDataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgStartDraw2DSprite(JfgStartSpriteInst *sprite, s32 tex_word, s32 flags, u8 alpha) {
    camDo2DSprite(jfgMenuGfxCursor(), jfgMenuMtxS32Cursor(), jfgMenuVtxCursor(), sprite, tex_word, flags, alpha);
}

static inline void jfgStartDrawTileWord(s32 tex_list_word, s32 x, s32 y, u8 r, u8 g, u8 b, u8 a) {
    rcpTileWrite(jfgMenuGfxCursor(), (BytePtr *)(intptr_t)tex_list_word, x, y, r, g, b, a);
}

static inline void jfgStartDrawTileSym(void *tex_list_sym, s32 x, s32 y, u8 r, u8 g, u8 b, u8 a) {
    rcpTileWrite(jfgMenuGfxCursor(), (BytePtr *)tex_list_sym, x, y, r, g, b, a);
}

static inline void jfgStartDrawTileXWord(s32 tex_list_word, f32 x, f32 y, f32 sx, f32 sy, s32 rgba, s32 flags) {
    rcpTileWriteX(jfgMenuGfxCursor(), (BytePtr *)(intptr_t)tex_list_word, x, y, sx, sy, rgba, flags);
}

static inline void jfgStartDrawTileXSym(void *tex_list_sym, f32 x, f32 y, f32 sx, f32 sy, s32 rgba, s32 flags) {
    rcpTileWriteX(jfgMenuGfxCursor(), (BytePtr *)tex_list_sym, x, y, sx, sy, rgba, flags);
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B18_H */
