#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B14_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B14_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global accessors for
 * src/game/modules/menu/mod_menu_7_extra.c and
 * src/game/modules/menu/mod_menu_7_helpers.c (batch wave6b_mods_menu_b14).
 */

/* Display-list / KSEG0 helpers. */
#define JFG_MENU_KSEG0_WRAP_BASE            0x80000000U
#define JFG_MENU_DL_SETPRIMCOLOR            0xFA000000U
#define JFG_MENU_DL_CALL_DL                 0x06000000U
#define JFG_MENU_DL_LOAD_VTX                0x07000000U
#define JFG_MENU_DL_RDPHALF_1               0xB3000000U
#define JFG_MENU_DL_RDPHALF_2               0xB2000000U

/* Credits screen constants (frontCredits). */
#define JFG_CREDITS_LINE_COUNT              5
#define JFG_CREDITS_CENTER_X                0xA0
#define JFG_CREDITS_EXIT_RIGHT_X            0x17C
#define JFG_CREDITS_EXIT_LEFT_X             (-0x3C)
#define JFG_CREDITS_MOVE_SPEED_SHIFT        3
#define JFG_CREDITS_CMD_END                 (-4)
#define JFG_CREDITS_CMD_RELEASE             (-3)
#define JFG_CREDITS_CMD_HOLD                (-2)
#define JFG_CREDITS_CMD_SPAWN               (-1)
#define JFG_CREDITS_SFX_WHOOSH              0x1C4
#define JFG_CREDITS_FONT_ID                 2
#define JFG_CREDITS_TEXT_ALIGN              0x0C

/* Multiplayer instruments constants (frontInitMultiInstruments / frontCleanupMultiInstruments). */
#define JFG_MULTI_INST_RING_SEGMENTS        16
#define JFG_MULTI_INST_ANGLE_STEP           0x1000
#define JFG_MULTI_INST_OUTER_RADIUS         17.0f
#define JFG_MULTI_INST_INNER_RADIUS         15.0f
#define JFG_MULTI_INST_DIAL_CENTER          0x220
#define JFG_MULTI_INST_DIAL_RADIUS          512.0f
#define JFG_MULTI_INST_DIAL_OFFSET          544.0f
#define JFG_MULTI_INST_PLAYER_COUNT         4
#define JFG_MULTI_INST_CYCLE_ID_A           0x29
#define JFG_MULTI_INST_CYCLE_ID_B           0x2A
#define JFG_MULTI_INST_TEX_BASE             0x26A

/* Rareware logo / intro page constants (frontInitRarepage / frontRarepage). */
#define JFG_RAREPAGE_STATE_IDLE             0
#define JFG_RAREPAGE_STATE_SCREEN0_IN       1
#define JFG_RAREPAGE_STATE_COPYRIGHT_IN     2
#define JFG_RAREPAGE_STATE_DOLBY_LOGO       3
#define JFG_RAREPAGE_STATE_PAK_LOGO         4
#define JFG_RAREPAGE_STATE_SCREEN1_LOGO     5
#define JFG_RAREPAGE_STATE_RARE_FMV         6
#define JFG_RAREPAGE_STATE_EXIT_HOLD        7

#define JFG_RAREPAGE_TEX_DOLBY              0x28E
#define JFG_RAREPAGE_TEX_PAK_LOGO           0x28F
#define JFG_RAREPAGE_TEX_PAK_TEXT           0x290
#define JFG_RAREPAGE_TUNE_INTRO             0x55
#define JFG_RAREPAGE_TUNE_VOL               0x7F
#define JFG_RAREPAGE_HOLD_SHORT             0x3C
#define JFG_RAREPAGE_HOLD_MEDIUM            0x78
#define JFG_RAREPAGE_HOLD_EXIT              0xB4
#define JFG_RAREPAGE_FMV_FADE_IN_END        0x200
#define JFG_RAREPAGE_FMV_FADE_OUT_START     0x2301
#define JFG_RAREPAGE_FMV_END_FRAME          0x2500
#define JFG_RAREPAGE_FONT_ID                2
#define JFG_RAREPAGE_TEXT_X                 0xA0
#define JFG_RAREPAGE_COPYRIGHT_Y            0x88
#define JFG_RAREPAGE_RARE_TEXT_Y            0xC0
#define JFG_RAREPAGE_TEXT_ALIGN             0x0C

#define JFG_RAREPAGE_DOLBY_RECT_W0          0xE43A0370U
#define JFG_RAREPAGE_DOLBY_RECT_W1          0x00160290U
#define JFG_RAREPAGE_PAK_RECT0_W0           0xE4280380U
#define JFG_RAREPAGE_PAK_RECT0_W1           0x00100280U
#define JFG_RAREPAGE_PAK_RECT1_W0           0xE4400380U
#define JFG_RAREPAGE_PAK_RECT1_W1           0x00280280U
#define JFG_RAREPAGE_RDPHALF1_DOLBY         0x00000700U
#define JFG_RAREPAGE_RDPHALF1_PAK           0x00000800U
#define JFG_RAREPAGE_RDPHALF2_DEFAULT       0x0400FC00U

/* Character select screen constants (frontInitCharSelect / frontCharSelect). */
#define JFG_CHARSEL_OBJ_FLAG_HIDDEN         0x0400
#define JFG_CHARSEL_INIT_EXIT_TIMER         0x28
#define JFG_CHARSEL_INTRO_DELAY             0x1E0
#define JFG_CHARSEL_BACK_LOCKOUT            0x1E
#define JFG_CHARSEL_FADE_DELAY              0x50
#define JFG_CHARSEL_BTN_BACK                0x4000U
#define JFG_CHARSEL_BTN_SKIP                0x8000U
#define JFG_CHARSEL_CAM_FLAG_ACTIVE         0x02
#define JFG_CHARSEL_CAM_FLAG_CONFIRMED      0x04
#define JFG_CHARSEL_TELEPORTER_TEX_ID       0x31
#define JFG_CHARSEL_SFX_TELEPORT_ARM        0xD0

/* 12-byte credit line slot in gMod059_frontcreditsinit_bss_1[5]. */
typedef struct Wave6bModsMenuJfgCreditLine {
    s32 text;       /* 0x00 (32-bit string word from gMod059_frontcreditsinit_data_1) */
    s16 timer;      /* 0x04 */
    s16 x;          /* 0x06 */
    s16 y;          /* 0x08 */
    s8 hold;        /* 0x0A */
    u8 pad_0B;      /* 0x0B */
} Wave6bModsMenuJfgCreditLine;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgCreditLine) == 0x0C, "JfgCreditLine must be 12 bytes");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgCreditLine, timer) == 0x04, "JfgCreditLine.timer offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgCreditLine, x) == 0x06, "JfgCreditLine.x offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgCreditLine, y) == 0x08, "JfgCreditLine.y offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgCreditLine, hold) == 0x0A, "JfgCreditLine.hold offset mismatch");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct Wave6bModsMenuJfgMenuFrontSlotV2 {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    u32 reserved_1C;
} Wave6bModsMenuJfgMenuFrontSlotV2;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMenuFrontSlotV2) == 0x20, "JfgMenuFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuFrontSlotV2, scale) == 0x08, "JfgMenuFrontSlot.scale offset mismatch");

/* Frontend object header slice referenced via frontendptrs[]. */
typedef struct JfgMenuFrontObj {
    u8 reserved_00[0x28];
    f32 anim_frame;
} JfgMenuFrontObj;

STATIC_ASSERT(offsetof(JfgMenuFrontObj, anim_frame) == 0x28, "JfgMenuFrontObj.anim_frame offset mismatch");

/* 10-byte compact vertex used by multiplayer HUD ring buffers. */
typedef struct JfgMultiMeterVtx {
    s16 x;          /* 0x00 */
    s16 y;          /* 0x02 */
    s16 z;          /* 0x04 */
    u8 r;           /* 0x06 */
    u8 g;           /* 0x07 */
    u8 b;           /* 0x08 */
    u8 a;           /* 0x09 */
} JfgMultiMeterVtx;

STATIC_ASSERT(sizeof(JfgMultiMeterVtx) == 0x0A, "JfgMultiMeterVtx must be 10 bytes");

/* 16-byte dial quad entry in gMod061_frontcleanupmultiinstrum_data_4[16]. */
typedef struct JfgMultiDialQuad {
    u16 reserved_00;    /* 0x00 */
    u16 reserved_02;    /* 0x02 */
    s16 center_x;       /* 0x04 */
    s16 center_y;       /* 0x06 */
    s16 x0;             /* 0x08 */
    s16 y0;             /* 0x0A */
    s16 x1;             /* 0x0C */
    s16 y1;             /* 0x0E */
} JfgMultiDialQuad;

STATIC_ASSERT(sizeof(JfgMultiDialQuad) == 0x10, "JfgMultiDialQuad must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMultiDialQuad, center_x) == 0x04, "JfgMultiDialQuad.center_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiDialQuad, x1) == 0x0C, "JfgMultiDialQuad.x1 offset mismatch");

/* 16-byte per-player HUD bar state in gMod061_frontcleanupmultiinstrum_bss_8[4]. */
typedef struct JfgMultiHudBarSlot {
    s8 val_a;
    s8 val_b;
    s16 reserved;
} JfgMultiHudBarSlot;

typedef struct JfgMultiPlayerHudState {
    JfgMultiHudBarSlot bars[4];
} JfgMultiPlayerHudState;

STATIC_ASSERT(sizeof(JfgMultiPlayerHudState) == 0x10, "JfgMultiPlayerHudState must be 16 bytes");

/* Texture header slice for Rarepage Fast3D texture rectangle drawing. */
typedef struct JfgRareTexHeader {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    s16 pal_count;          /* 0x0A */
    u32 data_addr;          /* 0x0C */
} JfgRareTexHeader;

STATIC_ASSERT(offsetof(JfgRareTexHeader, pal_count) == 0x0A, "JfgRareTexHeader.pal_count offset mismatch");
STATIC_ASSERT(offsetof(JfgRareTexHeader, data_addr) == 0x0C, "JfgRareTexHeader.data_addr offset mismatch");

/* FMV playback handle slice returned by fmvStart(). */
typedef struct JfgFmvState {
    u8 reserved_00[3];      /* 0x00..0x02 */
    u8 alpha;               /* 0x03 */
    s32 progress;           /* 0x04 */
} JfgFmvState;

STATIC_ASSERT(offsetof(JfgFmvState, alpha) == 0x03, "JfgFmvState.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgFmvState, progress) == 0x04, "JfgFmvState.progress offset mismatch");

/* Character select camera state pointed to by cam_obj->state_ptr (+0x68). */
typedef struct JfgCharSelectCamState {
    s32 flags_00;           /* 0x00 */
    u8 reserved_04[0x4D];   /* 0x04..0x50 */
    s8 char_slot_51;        /* 0x51 */
} JfgCharSelectCamState;

STATIC_ASSERT(offsetof(JfgCharSelectCamState, char_slot_51) == 0x51, "JfgCharSelectCamState.char_slot_51 offset mismatch");

/* Per-character save block slice at mainGetGame() + 0x15C + char_id * 0x76. */
typedef struct JfgCharSaveSlot {
    u8 reserved_00[4];      /* 0x00..0x03 */
    u8 reserved_04;         /* 0x04 */
    u8 spawn_entry_05;      /* 0x05 */
    u8 reserved_06[0x6E];   /* 0x06..0x73 */
    u16 level_74;           /* 0x74 */
} JfgCharSaveSlot;

STATIC_ASSERT(sizeof(JfgCharSaveSlot) == 0x76, "JfgCharSaveSlot must be 118 bytes");
STATIC_ASSERT(offsetof(JfgCharSaveSlot, spawn_entry_05) == 0x05, "JfgCharSaveSlot.spawn_entry_05 offset mismatch");
STATIC_ASSERT(offsetof(JfgCharSaveSlot, level_74) == 0x74, "JfgCharSaveSlot.level_74 offset mismatch");

typedef struct JfgCharGameState {
    u8 header_00[0x15C];
    JfgCharSaveSlot char_slots[4];
} JfgCharGameState;

STATIC_ASSERT(offsetof(JfgCharGameState, char_slots) == 0x15C, "JfgCharGameState.char_slots offset mismatch");

/* Track geometry structures for locating the teleporter surface in frontCharSelect. */
typedef struct JfgCharTrackTri {
    u8 reserved_00[4];      /* 0x00..0x03 */
    s16 tex_frame_04;       /* 0x04 */
    u8 reserved_06[0x0A];   /* 0x06..0x0F */
} JfgCharTrackTri;

STATIC_ASSERT(sizeof(JfgCharTrackTri) == 0x10, "JfgCharTrackTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgCharTrackTri, tex_frame_04) == 0x04, "JfgCharTrackTri.tex_frame_04 offset mismatch");

typedef struct JfgCharTrackGroup {
    u8 tex_id;              /* 0x00 */
    u8 reserved_01[7];      /* 0x01..0x07 */
    s16 tri_start;          /* 0x08 */
    u8 reserved_0A[6];      /* 0x0A..0x0F */
} JfgCharTrackGroup;

STATIC_ASSERT(sizeof(JfgCharTrackGroup) == 0x10, "JfgCharTrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgCharTrackGroup, tri_start) == 0x08, "JfgCharTrackGroup.tri_start offset mismatch");

typedef struct JfgCharTrackBlock {
    u8 reserved_00[4];          /* 0x00..0x03 */
    JfgCharTrackTri *tris;      /* 0x04 */
    u8 reserved_08[4];          /* 0x08..0x0B */
    JfgCharTrackGroup *groups;  /* 0x0C */
    u8 reserved_10[0x18];       /* 0x10..0x27 */
    s16 group_count;            /* 0x28 */
    u8 reserved_2A[0x1E];       /* 0x2A..0x47 */
} JfgCharTrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgCharTrackBlock) == 0x48, "JfgCharTrackBlock must be 72 bytes");
STATIC_ASSERT(offsetof(JfgCharTrackBlock, tris) == 0x04, "JfgCharTrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgCharTrackBlock, groups) == 0x0C, "JfgCharTrackBlock.groups offset mismatch");
STATIC_ASSERT(offsetof(JfgCharTrackBlock, group_count) == 0x28, "JfgCharTrackBlock.group_count offset mismatch");
#endif

typedef struct JfgCharTrackData {
    u8 reserved_00[4];          /* 0x00..0x03 */
    JfgCharTrackBlock *blocks;  /* 0x04 */
    u8 reserved_08[0x12];       /* 0x08..0x19 */
    s16 block_count;            /* 0x1A */
} JfgCharTrackData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCharTrackData, blocks) == 0x04, "JfgCharTrackData.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgCharTrackData, block_count) == 0x1A, "JfgCharTrackData.block_count offset mismatch");
#endif

/* Common display-list / frontend ABI adapters (keeps .c files free of pointer casts). */
static inline BytePtr *jfgMenuGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline void jfgMenuEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)(u32)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgMenuDataAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgMenuPackPrimGrayAlpha(s32 intensity) {
    u32 c = (u32)intensity & 0xFFU;
    return (c << 24) | (c << 16) | (c << 8) | 0xFFU;
}

static inline void jfgMenuPrintXY(BytePtr *dl_cursor, s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_word);
}

static inline void jfgMenuPrintXYStr(BytePtr *dl_cursor, s32 x, s32 y, const void *str_ptr, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, str_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)str_ptr);
}

static inline Wave6bModsMenuJfgMenuFrontSlotV2 *jfgMenuCurrentSlots(void) {
    return (Wave6bModsMenuJfgMenuFrontSlotV2 *)(void *)&currentobjects;
}

static inline JfgMenuFrontObj *jfgMenuFrontendObj(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return (JfgMenuFrontObj *)table[index];
}

/* mod_059 credits accessors. */
static inline Wave6bModsMenuJfgCreditLine *jfgMod059CreditLines(void) {
    return (Wave6bModsMenuJfgCreditLine *)(void *)&gMod059_frontcreditsinit_bss_1;
}

static inline const s32 *jfgMod059StringTable(void) {
    return (const s32 *)(const void *)&gMod059_frontcreditsinit_data_1;
}

static inline s16 jfgMod059GetTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod059_frontcreditsinit_bss_7, sizeof(val));
    return val;
}

static inline void jfgMod059SetTimer(s16 val) {
    memcpy(&gMod059_frontcreditsinit_bss_7, &val, sizeof(val));
}

static inline s16 *jfgMod059GetScriptPtr(void) {
    return (s16 *)gMod059_frontcreditsinit_bss_8;
}

static inline void jfgMod059SetScriptPtr(s16 *ptr) {
    gMod059_frontcreditsinit_bss_8 = (OpaquePtr)ptr;
}

static inline s16 jfgMod059GetStringIdx(void) {
    s16 val = 0;
    memcpy(&val, &gMod059_frontcreditsinit_bss_9, sizeof(val));
    return val;
}

static inline void jfgMod059SetStringIdx(s16 val) {
    memcpy(&gMod059_frontcreditsinit_bss_9, &val, sizeof(val));
}

static inline s16 jfgMod059GetDone(void) {
    s16 val = 0;
    memcpy(&val, &gMod059_frontcreditsinit_bss_10, sizeof(val));
    return val;
}

static inline void jfgMod059SetDone(s16 val) {
    memcpy(&gMod059_frontcreditsinit_bss_10, &val, sizeof(val));
}

/* mod_061 multiplayer instruments accessors. */
static inline s16 *jfgMod061FeLoadList(void) {
    return (s16 *)(void *)&gMod061_frontcleanupmultiinstrum_data_14;
}

static inline s16 *jfgMod061FeSetupList(void) {
    return (s16 *)(void *)&gMod061_frontcleanupmultiinstrum_data_15;
}

static inline JfgMultiMeterVtx *jfgMod061OuterRingVerts(void) {
    return (JfgMultiMeterVtx *)(void *)&gMod061_frontcleanupmultiinstrum_bss_1;
}

static inline JfgMultiMeterVtx *jfgMod061InnerRingVerts(void) {
    return (JfgMultiMeterVtx *)(void *)&gMod061_frontcleanupmultiinstrum_bss_3;
}

static inline JfgMultiDialQuad *jfgMod061DialQuads(void) {
    return (JfgMultiDialQuad *)(void *)&gMod061_frontcleanupmultiinstrum_data_4;
}

static inline JfgMultiPlayerHudState *jfgMod061HudStates(void) {
    return (JfgMultiPlayerHudState *)(void *)&gMod061_frontcleanupmultiinstrum_bss_8;
}

static inline OpaquePtr jfgMod061CycleA(void) {
    return (OpaquePtr)&gMod061_frontcleanupmultiinstrum_bss_5;
}

static inline OpaquePtr jfgMod061CycleB(void) {
    return (OpaquePtr)&gMod061_frontcleanupmultiinstrum_bss_6;
}

static inline void jfgMod061SetMeterTimer(f32 val) {
    memcpy(&gMod061_frontcleanupmultiinstrum_bss_7, &val, sizeof(val));
}

static inline OpaquePtr jfgMod061GetPanelTex(s32 slot) {
    s32 raw = 0;
    switch (slot) {
        case 0: raw = gMod061_frontcleanupmultiinstrum_data_16; break;
        case 1: raw = gMod061_frontcleanupmultiinstrum_data_17; break;
        case 2: raw = gMod061_frontcleanupmultiinstrum_data_18; break;
        default: raw = gMod061_frontcleanupmultiinstrum_data_19; break;
    }
    return (OpaquePtr)(intptr_t)raw;
}

static inline void jfgMod061SetPanelTex(s32 slot, OpaquePtr tex) {
    s32 raw = (s32)(intptr_t)tex;
    switch (slot) {
        case 0: gMod061_frontcleanupmultiinstrum_data_16 = raw; break;
        case 1: gMod061_frontcleanupmultiinstrum_data_17 = raw; break;
        case 2: gMod061_frontcleanupmultiinstrum_data_18 = raw; break;
        default: gMod061_frontcleanupmultiinstrum_data_19 = raw; break;
    }
}

/* mod_042 tilt list accessor. */
static inline s32 jfgMod042TiltListAddr(void) {
    return (s32)(intptr_t)&gMod042_frontkeyboardgettiltlist_bss_2;
}

/* mod_057 Rarepage accessors. */
static inline s32 jfgMenuS32PtrToWord(const s32 *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline BytePtr jfgMenuOpaqueToBytePtr(OpaquePtr ptr) {
    return (BytePtr)ptr;
}

static inline const void *jfgMod057RareDlPtr(void) {
    return (const void *)&gMod057_frontcleanuprarepage_data_15;
}

static inline const void *jfgMod057CopyrightStr(void) {
    return (const void *)&gMod057_frontcleanuprarepage_data_16;
}

static inline const void *jfgMod057RareTextStr(void) {
    return (const void *)&gMod057_frontcleanuprarepage_data_17;
}

/* mod_058 character select accessors. */
static inline s16 *jfgMod058FeLoadList(void) {
    return (s16 *)(void *)&gMod058_frontcleanupcharselect_data_3;
}

static inline s16 *jfgMod058FeSetupList(void) {
    return (s16 *)(void *)&gMod058_frontcleanupcharselect_data_4;
}

static inline s16 *jfgMod058TeleporterObjDesc(void) {
    return (s16 *)(void *)&gMod058_frontcleanupcharselect_data_5;
}

static inline const s8 *jfgMod058CharIdMap(void) {
    return (const s8 *)(const void *)&gMod058_frontcleanupcharselect_data_5 + 0x18;
}

static inline BytePtr jfgMod058ClearScreenDesc(void) {
    return (BytePtr)&gMod058_frontcleanupcharselect_data_2;
}

static inline s16 jfgMod058GetFadeTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod058_frontcleanupcharselect_bss_4, sizeof(val));
    return val;
}

static inline void jfgMod058SetFadeTimer(s16 val) {
    memcpy(&gMod058_frontcleanupcharselect_bss_4, &val, sizeof(val));
}

static inline s16 jfgMod058GetIntroTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod058_frontcleanupcharselect_bss_5, sizeof(val));
    return val;
}

static inline void jfgMod058SetIntroTimer(s16 val) {
    memcpy(&gMod058_frontcleanupcharselect_bss_5, &val, sizeof(val));
}

static inline void jfgMod058SetCharObj(s32 slot, OpaquePtr obj) {
    s32 raw = (s32)(intptr_t)obj;
    if (slot == 0) {
        gMod058_frontcleanupcharselect_bss_10 = raw;
    } else {
        gMod058_frontcleanupcharselect_bss_11 = raw;
    }
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B14_H */
