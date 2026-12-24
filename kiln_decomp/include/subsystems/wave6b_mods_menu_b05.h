#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B05_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B05_H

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
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/menu/mod_menu_4.c and src/game/modules/menu/mod_menu_4_ext.c
 * (batch wave6b_mods_menu_b05).
 */

/* KSEG0 -> Segment-0 address wrap offset for RCP display-list pointers. */
#define JFG_MENU_KSEG0_WRAP_BASE         0x80000000U

/* Fast3D / RDP display-list opcodes and constants used by HUD instruments. */
#define JFG_HUD_DL_OP_MTX                0x01000040U
#define JFG_HUD_DL_OP_VTX                0x04000000U
#define JFG_HUD_DL_OP_VTX_BEAR_BAR_HDR   0x04000058U
#define JFG_HUD_DL_CMD_TRI_BEAR_BAR      0x05310040U
#define JFG_HUD_DL_CMD_TRI_SHADOW_BAR    0x05110020U
#define JFG_HUD_DL_CMD_TRI_HUD_A         0x05510060U
#define JFG_HUD_DL_CMD_TRI_HUD_B         0x059100A0U
#define JFG_HUD_DL_CMD_TRI_HUD_C         0x05200030U
#define JFG_HUD_DL_CMD_VTX_SHADOW_SETUP  0x07020010U
#define JFG_HUD_DL_OP_RDPPIPESYNC        0xE7000000U
#define JFG_HUD_DL_OP_SETSCISSOR         0xED000000U
#define JFG_HUD_DL_SETSCISSOR_MSG_UL     0xED148000U
#define JFG_HUD_DL_OP_SETPRIMCOLOR       0xFA000000U
#define JFG_HUD_DL_OP_SETENVCOLOR        0xFB000000U

#define JFG_HUD_COLOR_WHITE              0xFFFFFFFFU
#define JFG_HUD_COLOR_BLACK_OPAQUE       0x000000FFU
#define JFG_HUD_COLOR_SHADOW_ENV         0x00283260U
#define JFG_HUD_COLOR_SHADOW_PRIM        0x001E5A00U
#define JFG_HUD_AMMO_COLOR_ACTIVE        0xFFFF00A0U
#define JFG_HUD_AMMO_COLOR_PAD           0xFFFF0040U
#define JFG_HUD_MAX_AMMO_COLOR_ACTIVE    0xFFFFFFA0U
#define JFG_HUD_MAX_AMMO_COLOR_PAD       0xFFFFFF40U

/* HUD layout, geometry, and weapon meter constants. */
#define JFG_HUD_BEAR_BAR_MAX_X           69.0f
#define JFG_HUD_BEAR_BAR_MIN_X           (-91.0f)
#define JFG_HUD_BEAR_BAR_STEP_SPEED      8
#define JFG_HUD_BEAR_BAR_VTX_COUNT       8
#define JFG_HUD_BEAR_BAR_FIXED_VERTS     4
#define JFG_HUD_BEAR_BAR_SCISSOR_ULX     0x45
#define JFG_HUD_BEAR_BAR_SCISSOR_H       0x11
#define JFG_HUD_MSG_HIDDEN_X             (-78.0f)
#define JFG_HUD_MSG_POS_X                (-82.0f)
#define JFG_HUD_SCREEN_HALF_W            160.0f
#define JFG_HUD_SCREEN_HALF_H            120.0f
#define JFG_HUD_TRIBAL_OBJ_SLOT          0x0D
#define JFG_HUD_TRIBAL_ROW_Y             62.0f
#define JFG_HUD_TRIBAL_COL_STEP          48.0f
#define JFG_HUD_TRIBAL_TEXT_OFFSET_X     180.0f
#define JFG_HUD_TRIBAL_TEXT_BASE_Y       117.0f
#define JFG_HUD_TRIBAL_TEXT_STEP_X       0x30
#define JFG_HUD_BG_TRANS_Y_THRESHOLD     46.0f
#define JFG_HUD_BG_TRANS_LERP            0.125f
#define JFG_HUD_WEAPON_ITEM_BASE         0x0A
#define JFG_HUD_WEAPON_SENTINEL          (-5)
#define JFG_HUD_WEAPON_ID_MACHINE_GUN    0U
#define JFG_HUD_WEAPON_ID_SHOTGUN        3U
#define JFG_HUD_WEAPON_ID_FLAMETHROWER   4U
#define JFG_HUD_WEAPON_ID_TRIROCKET      6U
#define JFG_HUD_CHARGE_OFFSET_SHOTGUN    0x20
#define JFG_HUD_HEAT_BAR_MAX             0xFC
#define JFG_HUD_HEAT_SEG_STEP            0x2A
#define JFG_HUD_CHARGE_BAR_SEGMENTS      6
#define JFG_HUD_CHARGE_BAR_RECT_TOTAL    7
#define JFG_HUD_BAR_ALPHA_ACTIVE         0xFFU
#define JFG_HUD_BAR_ALPHA_INACTIVE       0x55U
#define JFG_HUD_COLOR_CHANNEL_MAX        0xFF
#define JFG_HUD_FONT_DEFAULT             2
#define JFG_HUD_NUM_TEX_LARGE            8
#define JFG_HUD_NUM_TEX_SMALL            9
#define JFG_HUD_NUM_MIN_DIGITS           3
#define JFG_HUD_MSG_FONT_FLAGS           8
#define JFG_HUD_ALPHA_MAX                0xFF

/* Weapon selection screen constants. */
#define JFG_WEAPON_DPAD_SLOTS            4
#define JFG_WEAPON_FRONTEND_ITEM_BASE    0x4A
#define JFG_WEAPON_MAX_SLOTS             15
#define JFG_WEAPON_INIT_TIMER            0x1E
#define JFG_WEAPON_SCREEN_PAL_BIT        1
#define JFG_WEAPON_SLOT_MODEL_IDX        24

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgHudRect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} JfgHudRect;

STATIC_ASSERT(sizeof(JfgHudRect) == 0x0C, "JfgHudRect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgHudRect, color) == 0x08, "JfgHudRect.color offset mismatch");

/* 10-byte Rareware HUD vertex (3x s16 position + 4x u8 RGBA). */
typedef struct JfgHudStreamVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgHudStreamVtx;

STATIC_ASSERT(sizeof(JfgHudStreamVtx) == 0x0A, "JfgHudStreamVtx must be 10 bytes");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct Wave6bModsMenuJfgHudObjSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    u32 reserved_1C;
} Wave6bModsMenuJfgHudObjSlot;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgHudObjSlot) == 0x20, "JfgHudObjSlot must be 32 bytes");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgHudObjSlot, def_idx) == 0x06, "JfgHudObjSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgHudObjSlot, pos) == 0x0C, "JfgHudObjSlot.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgHudObjSlot, extra) == 0x18, "JfgHudObjSlot.extra offset mismatch");

/* Global game save header slice returned by mainGetGame(). */
typedef struct JfgHudGameState {
    u8 pad_00[4];          /* 0x00..0x03: unreferenced padding */
    u8 tribals[3];              /* 0x04..0x06: rescued tribal counts per character */
} JfgHudGameState;

STATIC_ASSERT(offsetof(JfgHudGameState, tribals) == 0x04, "JfgHudGameState.tribals offset mismatch");

/* 80-byte per-player HUD message queue entry in msgQueues[]. */
typedef struct JfgHudMsgQueue {
    s16 active_flag;            /* 0x00 */
    s16 text_id;                /* 0x02 */
    u8 pad_04[0x4C];       /* 0x04..0x4F: unreferenced padding */
} JfgHudMsgQueue;

STATIC_ASSERT(sizeof(JfgHudMsgQueue) == 0x50, "JfgHudMsgQueue must be 80 bytes");
STATIC_ASSERT(offsetof(JfgHudMsgQueue, text_id) == 0x02, "JfgHudMsgQueue.text_id offset mismatch");

/* Player runtime state slice at player_obj->state (0x68). */
typedef struct Wave6bModsMenuJfgHudPlayerState {
    s8 player_idx;              /* 0x00 */
    s8 character_id;            /* 0x01 */
    u8 pad_02[0x53C];      /* 0x02..0x53D: unreferenced padding */
    s16 weapon_charge_53E;      /* 0x53E */
    u8 pad_540[2];         /* 0x540..0x541: unreferenced padding */
    u8 weapon_heat_542;         /* 0x542 */
    u8 pad_543[0x42];      /* 0x543..0x584: unreferenced padding */
    u8 weapon_585;              /* 0x585 */
} Wave6bModsMenuJfgHudPlayerState;

STATIC_ASSERT(offsetof(Wave6bModsMenuJfgHudPlayerState, weapon_charge_53E) == 0x53E, "JfgHudPlayerState.weapon_charge_53E offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgHudPlayerState, weapon_heat_542) == 0x542, "JfgHudPlayerState.weapon_heat_542 offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgHudPlayerState, weapon_585) == 0x585, "JfgHudPlayerState.weapon_585 offset mismatch");

/* Player object header slice returned via objGetPlayerlist / objGetPlayerNo. */
typedef struct JfgHudPlayerObj {
    u8 pad_00[0x68];       /* 0x00..0x67: unreferenced padding */
    Wave6bModsMenuJfgHudPlayerState *state;   /* 0x68 */
} JfgHudPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHudPlayerObj, state) == 0x68, "JfgHudPlayerObj.state offset mismatch");
#endif

/* Per-character save progress slice returned by mainGetGameCharacter(). */
typedef struct JfgHudSaveChar {
    u8 pad_00[0x0A];       /* 0x00..0x09: unreferenced padding */
    u16 weapon_flags_0A;        /* 0x0A: unlocked weapon bitmask */
    u8 pad_0C[0x08];       /* 0x0C..0x13: unreferenced padding */
    u16 ammo[16];               /* 0x14..0x33: current ammo counts */
    u16 max_ammo[16];           /* 0x34..0x53: max ammo capacities */
    u8 pad_54[0x1C];       /* 0x54..0x6F: unreferenced padding */
    u8 selected_weapon;         /* 0x70 */
} JfgHudSaveChar;

STATIC_ASSERT(offsetof(JfgHudSaveChar, weapon_flags_0A) == 0x0A, "JfgHudSaveChar.weapon_flags_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgHudSaveChar, ammo) == 0x14, "JfgHudSaveChar.ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgHudSaveChar, max_ammo) == 0x34, "JfgHudSaveChar.max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgHudSaveChar, selected_weapon) == 0x70, "JfgHudSaveChar.selected_weapon offset mismatch");

/* Inline ABI adapters (keeps .c files free of raw casts and pointer arithmetic). */
static inline BytePtr *jfgHudGlobalGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgHudGlobalMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline void jfgHudEmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline Wave6bModsMenuJfgHudObjSlot *jfgHudObjSlots(void) {
    return (Wave6bModsMenuJfgHudObjSlot *)(void *)&currentobjects;
}

static inline OpaquePtr *jfgHudFrontendPtrs(void) {
    return (OpaquePtr *)(void *)&frontendptrs;
}

static inline JfgHudMsgQueue *jfgHudMsgQueues(void) {
    return (JfgHudMsgQueue *)(void *)&msgQueues;
}

static inline JfgHudGameState *jfgHudGetGame(void) {
    return mainGetGame();
}

static inline JfgHudPlayerObj **jfgHudGetPlayerList(s32 *out_count) {
    return (JfgHudPlayerObj **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline JfgHudPlayerObj *jfgHudGetPlayerNo(s32 idx) {
    return (JfgHudPlayerObj *)(uintptr_t)(u32)objGetPlayerNo(idx);
}

static inline Wave6bModsMenuJfgHudPlayerState *jfgHudPlayerStateFromBytes(BytePtr raw) {
    return (Wave6bModsMenuJfgHudPlayerState *)(void *)raw;
}

static inline BytePtr jfgHudPlayerStateAsBytes(Wave6bModsMenuJfgHudPlayerState *state) {
    return (BytePtr)(void *)state;
}

static inline JfgHudSaveChar *jfgHudSaveCharFromOpaque(OpaquePtr raw) {
    return raw;
}

static inline JfgHudStreamVtx *jfgHudFrontVtxCursor(void) {
    return (JfgHudStreamVtx *)(uintptr_t)frontvtx;
}

static inline OpaquePtr jfgHudWordAsOpaque(s32 word) {
    return (OpaquePtr)(uintptr_t)(u32)word;
}

static inline u32 jfgHudDataWordAddr(const void *sym) {
    return (u32)(uintptr_t)sym;
}

static inline const char *jfgHudStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline const char *jfgHudFrontTextStr(s32 text_id) {
    return (const char *)(uintptr_t)(u32)front_text[text_id];
}

static inline s16 *jfgHudDataAsS16Ptr(s32 *sym) {
    return (s16 *)(void *)sym;
}

static inline s16 *jfgHudCountAsS16Ptr(s32 count) {
    return (s16 *)(intptr_t)count;
}

/* TODO: binary passes (BytePtr *dl_cursor, s32 x, s32 y, const char *text, s32 flags);
 * game_api.h types fontPrintXY(s16, s32, s32, s32). */
static inline void jfgHudPrintXY(BytePtr *dl_cursor, s32 x, s32 y, const char *text, s32 flags) {
    (void)flags;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)text);
}

/* TODO: jfg_overlay_globals.h types gMod014_frontdisplayregion_bss_2 as s32 instead of s16. */
static inline s16 *jfgHudBearBarTimerPtr(void) {
    return (s16 *)(void *)&gMod014_frontdisplayregion_bss_2;
}

static inline const JfgHudStreamVtx *jfgHudBearBarSrcVtx(void) {
    return (const JfgHudStreamVtx *)(const void *)&gMod014_frontdisplayregion_data_7;
}

/* TODO: mod_014 .data tables at 0x8103E628 (data_31) and 0x8103E638 (data_32) form a single s32[8] table. */
static inline const s32 *jfgHudBearBarXTable(void) {
    return &gMod014_frontdisplayregion_data_31;
}

static inline JfgHudRect *jfgHudChargeBarSegs(void) {
    return (JfgHudRect *)(void *)&gMod014_frontdisplayregion_data_19;
}

/* TODO: gMod018_frontmenupodiumgettiltli_bss_42..bss_45 form a 4-entry s16 D-pad slot array. */
static inline s16 *jfgWeaponDpadSlots(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_42;
}

/* TODO: jfg_overlay_globals.h omits the f32 scale table at 0x8106256C (4 bytes past data_8). */
static inline const f32 *jfgWeaponScaleTable(void) {
    return (const f32 *)(const void *)((const u8 *)&gMod018_frontmenupodiumgettiltli_data_8 + 4);
}

static inline const u16 *jfgWeaponMaskTable(void) {
    return (const u16 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_9;
}

/* TODO: jfg_overlay_globals.h types gMod018_frontmenupodiumgettiltli_data_7 as s32 instead of u8. */
static inline u8 jfgWeaponGetCurrentItemId(void) {
    return *(const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_7;
}

static inline void jfgWeaponSetCurrentItemId(u8 item_id) {
    *(u8 *)(void *)&gMod018_frontmenupodiumgettiltli_data_7 = item_id;
}

/* TODO: jfg_overlay_globals.h types gMod018_frontmenupodiumgettiltli_bss_46 as s32 instead of f32. */
static inline void jfgWeaponSetFadeZero(void) {
    *(f32 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_46 = 0.0f;
}

/* TODO: jfg_overlay_globals.h types gMod018_frontmenupodiumgettiltli_bss_48 as s32 instead of s16. */
static inline void jfgWeaponSetTimer(s16 timer) {
    *(s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_48 = timer;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B05_H */
