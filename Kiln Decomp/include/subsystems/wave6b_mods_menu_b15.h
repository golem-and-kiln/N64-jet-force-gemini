#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B15_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B15_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "subsystems/wave1_pilot_b00.h"
#include "game_api.h"

/*
 * Typed structures, constants, and inline ABI/global accessors for
 * src/game/modules/menu/mod_menu_7_ops.c and
 * src/game/modules/menu/mod_menu_deathmatch_hud.c (batch wave6b_mods_menu_b15).
 */

/* Keyboard / file-select menu constants. */
#define JFG_KB_SLOT_COUNT               6
#define JFG_KB_KEY_COUNT                41
#define JFG_KB_KEY_SPACE_IDX            40
#define JFG_KB_KEY_ROW_STRIDE           10
#define JFG_KB_WAVE_TIMER_COUNT         14
#define JFG_KB_WAVE_TIMER_MAX           0x1C000
#define JFG_KB_WAVE_TIMER_STEP_SHIFT    11
#define JFG_KB_MAX_NAME_LEN             16
#define JFG_KB_INTRO_LOCK_TICKS         0x1E
#define JFG_KB_YAW_GRID_LIMIT           0x7A00
#define JFG_KB_YAW_SLOTS_TARGET         0x8000
#define JFG_KB_YAW_KEYS_TARGET          0x1800
#define JFG_KB_OBJ_BG_GRID              0x1F
#define JFG_KB_OBJ_BACK_FRAME           0x33
#define JFG_KB_OBJ_KEY_OR_ICON          0x34
#define JFG_KB_SLOT_KEY_OR_ICON         0x34
#define JFG_KB_SLOT_ROT_LOCKED          ((s16)-0x8000)

#define JFG_KB_STICK_NEG_THRESH         (-32)
#define JFG_KB_STICK_POS_THRESH         33
#define JFG_KB_BTN_CONFIRM              0x8000U
#define JFG_KB_BTN_BACK                 0x4000U

#define JFG_KB_SFX_MOVE                 0x16B
#define JFG_KB_SFX_SELECT               0x16C
#define JFG_KB_SFX_ERROR                0x16E

#define JFG_KB_FOV_DEFAULT              52.0f
#define JFG_KB_PITCH_UP                 22.0f
#define JFG_KB_PITCH_DOWN               (-20.0f)
#define JFG_KB_PITCH_LERP_RATE          0.25f
#define JFG_KB_KEY_TILT_SELECTED        8.0f
#define JFG_KB_ICON_POS_Y_OFFSET        9.0f

#define JFG_KB_ICON_TEX_PLAY            0x29
#define JFG_KB_ICON_TEX_COPY            0x2A
#define JFG_KB_ICON_TEX_ERASE           0x2B
#define JFG_KB_ICON_TEX_SLOT_BASE       0x2C
#define JFG_KB_ICON_TEX_COOP            0x32

#define JFG_KB_KEY_CH_BACKSPACE         1U
#define JFG_KB_KEY_CH_CONFIRM           2U

#define JFG_KB_DL_OP_MOVEWORD_2         0xBC000002U
#define JFG_KB_DL_OP_SETOTHERMODE_L     0xB6000000U
#define JFG_KB_DL_OP_SETFOGCOLOR        0xF8000000U
#define JFG_KB_DL_OP_MOVEWORD_8         0xBC000008U
#define JFG_KB_DL_OP_RDPPIPESYNC        0xE7000000U
#define JFG_KB_DL_VAL_FOG_MENU          0x002828A4U
#define JFG_KB_DL_VAL_MW_HIGHLIGHT      0x00190019U
#define JFG_KB_DL_VAL_MW_NORMAL         0x0280FE80U
#define JFG_KB_DL_VAL_MW_INIT           0x64009867U

#define JFG_KB_TEXT_NO                  (0x8C / 4)
#define JFG_KB_TEXT_YES                 (0xAC / 4)
#define JFG_KB_TEXT_GAME                (0x700 / 4)
#define JFG_KB_TEXT_EMPTY               (0x704 / 4)
#define JFG_KB_TEXT_ERASE               (0x708 / 4)
#define JFG_KB_TEXT_COPY                (0x70C / 4)
#define JFG_KB_TEXT_TO                  (0x710 / 4)
#define JFG_KB_TEXT_ENTER_NAME          (0x714 / 4)
#define JFG_KB_TEXT_SELECT_GAME         (0x718 / 4)
#define JFG_KB_TEXT_SELECT_OPTION       (0x71C / 4)
#define JFG_KB_TEXT_TIME_FMT            (0x720 / 4)
#define JFG_KB_TEXT_PLAY                (0x804 / 4)
#define JFG_KB_TEXT_COOP                (0x808 / 4)

typedef enum JfgKeyboardStateId {
    JFG_KB_STATE_SLOT_SELECT = 0,
    JFG_KB_STATE_ENTER_NAME  = 1,
    JFG_KB_STATE_WAVE_IN     = 2,
    JFG_KB_STATE_TO_ACTION   = 3,
    JFG_KB_STATE_ACTION_MENU = 4,
    JFG_KB_STATE_COPY_DEST   = 5,
    JFG_KB_STATE_COPY_BACK   = 6,
    JFG_KB_STATE_SLOT_BACK   = 7,
    JFG_KB_STATE_ERASE_CONF  = 8,
    JFG_KB_STATE_EXITING     = 9
} JfgKeyboardStateId;

typedef enum JfgKeyboardActionOpt {
    JFG_KB_OPT_PLAY  = 0,
    JFG_KB_OPT_COPY  = 1,
    JFG_KB_OPT_ERASE = 2,
    JFG_KB_OPT_COOP  = 3
} JfgKeyboardActionOpt;

typedef enum JfgKeyboardSpecialKey {
    JFG_KB_KEY_ROW0_MID_L = 4,
    JFG_KB_KEY_ROW0_MID_R = 5,
    JFG_KB_KEY_ROW3_MID_L = 34,
    JFG_KB_KEY_ROW3_MID_R = 35
} JfgKeyboardSpecialKey;

typedef enum JfgDmFinishState {
    JFG_DM_FINISH_RUNNING    = 0,
    JFG_DM_FINISH_FADE_IN    = 1,
    JFG_DM_FINISH_WAIT_INPUT = 2,
    JFG_DM_FINISH_EXITING    = 3
} JfgDmFinishState;

/* Deathmatch HUD / scoreboard constants. */
#define JFG_DM_MODE_MASK                0x30U
#define JFG_DM_MODE_TIMED               0x10U
#define JFG_DM_MODE_SPECIAL             0x20U
#define JFG_DM_MODE_SURVIVOR            0x30U
#define JFG_DM_SURVIVAL_TIME_CAP        0x57E40U
#define JFG_DM_SURVIVAL_TIME_MAX        0x57E3FU
#define JFG_DM_ALARM_FLAG_MASK          0x30000000U
#define JFG_DM_FINISH_CUTOFF            10
#define JFG_DM_FADE_MAX                 0xFFU
#define JFG_DM_TILE_ALPHA_CAP           0xFEU
#define JFG_DM_BTN_SKIP                 0x9000U
#define JFG_DM_SFX_LOW_HEALTH           0x8B
#define JFG_DM_OBJ_WEAPON_ICON          0
#define JFG_DM_WEAPON_MODE_5            5U
#define JFG_DM_WEAPON_MODE_11           0xBU

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMenu7ObjSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
} JfgMenu7ObjSlot;

STATIC_ASSERT(sizeof(JfgMenu7ObjSlot) == 0x20, "JfgMenu7ObjSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMenu7ObjSlot, def_idx) == 0x06, "JfgMenu7ObjSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu7ObjSlot, pos) == 0x0C, "JfgMenu7ObjSlot.pos offset mismatch");

/* 8-byte keyboard key entry in gMod042_frontkeyboardgettiltlist_data_6[41]. */
typedef struct JfgKbKeyEntry {
    s8 tex_id;                  /* 0x00 */
    s8 mtx_idx;                 /* 0x01 */
    u8 ch;                      /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    f32 tilt_z;                 /* 0x04 */
} JfgKbKeyEntry;

STATIC_ASSERT(sizeof(JfgKbKeyEntry) == 0x08, "JfgKbKeyEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgKbKeyEntry, ch) == 0x02, "JfgKbKeyEntry.ch offset mismatch");
STATIC_ASSERT(offsetof(JfgKbKeyEntry, tilt_z) == 0x04, "JfgKbKeyEntry.tilt_z offset mismatch");

/* 2-byte slot/action icon descriptor at gMod042_frontkeyboardgettiltlist_bss_53[6]. */
typedef struct JfgKbIconEntry {
    s8 tex_id;                  /* 0x00 */
    s8 enabled;                 /* 0x01 */
} JfgKbIconEntry;

STATIC_ASSERT(sizeof(JfgKbIconEntry) == 0x02, "JfgKbIconEntry must be 2 bytes");

/* 0x538-byte save-game slot starting at gMod042_frontkeyboardgettiltlist_bss_20[6]. */
typedef struct JfgKbSaveSlot {
    u8 reserved_00[0x03];       /* 0x000..0x002 */
    s8 char_or_active;          /* 0x003 (-1 = empty) */
    u8 reserved_04[0x514];      /* 0x004..0x517 */
    u32 play_time_frames;       /* 0x518 */
    char player_name[0x1C];     /* 0x51C..0x537 */
} JfgKbSaveSlot;

STATIC_ASSERT(sizeof(JfgKbSaveSlot) == 0x538, "JfgKbSaveSlot must be 0x538 bytes");
STATIC_ASSERT(offsetof(JfgKbSaveSlot, char_or_active) == 0x03, "JfgKbSaveSlot.char_or_active offset mismatch");
STATIC_ASSERT(offsetof(JfgKbSaveSlot, play_time_frames) == 0x518, "JfgKbSaveSlot.play_time_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgKbSaveSlot, player_name) == 0x51C, "JfgKbSaveSlot.player_name offset mismatch");

/* Animation control block referenced by gMainExtData_218->anim_holder->ctrl. */
typedef struct JfgKbAnimCtrl {
    OpaquePtr anim_data;        /* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 step_0a;                 /* 0x0A */
    s8 frame_0b;                /* 0x0B */
    u8 reserved_0c[0x04];       /* 0x0C..0x0F */
    JfgMtx44Cols *mtx_ptrs[4];  /* 0x10.. */
} JfgKbAnimCtrl;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgKbAnimCtrl, step_0a) == 0x0A, "JfgKbAnimCtrl.step_0a offset mismatch");
STATIC_ASSERT(offsetof(JfgKbAnimCtrl, frame_0b) == 0x0B, "JfgKbAnimCtrl.frame_0b offset mismatch");
STATIC_ASSERT(offsetof(JfgKbAnimCtrl, mtx_ptrs) == 0x10, "JfgKbAnimCtrl.mtx_ptrs offset mismatch");
#endif

typedef struct JfgKbAnimHolder {
    JfgKbAnimCtrl *ctrl;        /* 0x00 */
} JfgKbAnimHolder;

typedef struct JfgKbObj218 {
    u8 reserved_00[0x6C];       /* 0x00..0x6B */
    JfgKbAnimHolder *anim_holder; /* 0x6C */
} JfgKbObj218;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgKbObj218, anim_holder) == 0x6C, "JfgKbObj218.anim_holder offset mismatch");
#endif

typedef struct JfgKbObj219 {
    u8 reserved_00[0x3A];       /* 0x00..0x39 */
    s8 tex_id_3a;               /* 0x3A */
} JfgKbObj219;

STATIC_ASSERT(offsetof(JfgKbObj219, tex_id_3a) == 0x3A, "JfgKbObj219.tex_id_3a offset mismatch");

/* 160-byte multiplayer scoreboard slot in multiPlayer[]. */
typedef struct JfgDmScoreSlot {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s16 kills_10;               /* 0x10 */
    u8 reserved_12;             /* 0x12 */
    s8 lives_13;                /* 0x13 */
    u8 place_14;                /* 0x14 */
    u8 finished_15;             /* 0x15 */
    u8 reserved_16[0x7A];       /* 0x16..0x8F */
    u32 survival_time_90;       /* 0x90 */
    u8 reserved_94[0x0C];       /* 0x94..0x9F */
} JfgDmScoreSlot;

STATIC_ASSERT(sizeof(JfgDmScoreSlot) == 0xA0, "JfgDmScoreSlot must be 160 bytes");
STATIC_ASSERT(offsetof(JfgDmScoreSlot, kills_10) == 0x10, "JfgDmScoreSlot.kills_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgDmScoreSlot, lives_13) == 0x13, "JfgDmScoreSlot.lives_13 offset mismatch");
STATIC_ASSERT(offsetof(JfgDmScoreSlot, place_14) == 0x14, "JfgDmScoreSlot.place_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgDmScoreSlot, finished_15) == 0x15, "JfgDmScoreSlot.finished_15 offset mismatch");
STATIC_ASSERT(offsetof(JfgDmScoreSlot, survival_time_90) == 0x90, "JfgDmScoreSlot.survival_time_90 offset mismatch");

typedef struct JfgDmPlayerMesh {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp_06;                  /* 0x06 */
} JfgDmPlayerMesh;

STATIC_ASSERT(offsetof(JfgDmPlayerMesh, hp_06) == 0x06, "JfgDmPlayerMesh.hp_06 offset mismatch");

typedef struct JfgDmPlayerState {
    s8 player_id;               /* 0x00 */
    s8 char_id;                 /* 0x01 */
    u8 reserved_02[0x53E];      /* 0x02..0x53F */
    u32 flags_540;              /* 0x540 */
    u8 reserved_544[0x24];      /* 0x544..0x567 */
    u8 weapon_mode_568;         /* 0x568 */
} JfgDmPlayerState;

STATIC_ASSERT(offsetof(JfgDmPlayerState, flags_540) == 0x540, "JfgDmPlayerState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgDmPlayerState, weapon_mode_568) == 0x568, "JfgDmPlayerState.weapon_mode_568 offset mismatch");

typedef struct JfgDmPlayerObj {
    u8 reserved_00[0x4C];       /* 0x00..0x4B */
    JfgDmPlayerMesh *mesh;      /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    JfgDmPlayerState *state;    /* 0x68 */
} JfgDmPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgDmPlayerObj, mesh) == 0x4C, "JfgDmPlayerObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgDmPlayerObj, state) == 0x68, "JfgDmPlayerObj.state offset mismatch");
#endif

typedef struct JfgDmCharData {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    u16 ammo_counts_14[46];     /* 0x14..0x6F */
    u8 weapon_idx_70;           /* 0x70 */
} JfgDmCharData;

STATIC_ASSERT(offsetof(JfgDmCharData, ammo_counts_14) == 0x14, "JfgDmCharData.ammo_counts_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgDmCharData, weapon_idx_70) == 0x70, "JfgDmCharData.weapon_idx_70 offset mismatch");

/* Placement tables embedded in gMod061_frontcleanupmultiinstrum_data_19. */
typedef struct JfgMod061PlaceTables {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    s32 tile_words[4];          /* 0x18..0x27 */
    s32 text_words[4];          /* 0x28..0x37 */
    u32 flash_rgb[4];           /* 0x38..0x47 */
} JfgMod061PlaceTables;

STATIC_ASSERT(sizeof(JfgMod061PlaceTables) == 0x48, "JfgMod061PlaceTables must be 72 bytes");
STATIC_ASSERT(offsetof(JfgMod061PlaceTables, tile_words) == 0x18, "JfgMod061PlaceTables.tile_words offset mismatch");
STATIC_ASSERT(offsetof(JfgMod061PlaceTables, text_words) == 0x28, "JfgMod061PlaceTables.text_words offset mismatch");
STATIC_ASSERT(offsetof(JfgMod061PlaceTables, flash_rgb) == 0x38, "JfgMod061PlaceTables.flash_rgb offset mismatch");

/* Shared frontend/display-list helpers. */
static inline BytePtr *jfgMenu7GfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenu7MtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline JfgMenu7ObjSlot *jfgMenu7CurrentSlots(void) {
    return (JfgMenu7ObjSlot *)(void *)&currentobjects;
}

static inline void jfgMenu7EmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgMenu7PrintXYWord(BytePtr *dl_cursor, s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_word);
}

static inline void jfgMenu7PrintXYStr(BytePtr *dl_cursor, s32 x, s32 y, const char *str, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)str);
}

static inline s32 jfgMenu7FrontTextWord(s32 idx) {
    return front_text[idx];
}

/* Keyboard global/overlay accessors. */
static inline s8 jfgKbJoyDx(s32 port) {
    return (&frontJoyDx)[port];
}

static inline s8 jfgKbJoyDy(s32 port) {
    return (&frontJoyDy)[port];
}

static inline s16 *jfgKbTiltList(void) {
    return (s16 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_2;
}

static inline void jfgKbSetTiltCursor(s16 *cursor) {
    gMod042_frontkeyboardgettiltlist_bss_3 = cursor;
}

static inline char *jfgKbNameBuf(void) {
    return (char *)(void *)&gMod042_frontkeyboardgettiltlist_bss_4;
}

static inline char *jfgKbNameCursor(void) {
    return (char *)(uintptr_t)(u32)gMod042_frontkeyboardgettiltlist_bss_5;
}

static inline void jfgKbSetNameCursor(char *cursor) {
    gMod042_frontkeyboardgettiltlist_bss_5 = (s32)(intptr_t)cursor;
}

static inline s16 *jfgKbCamYawPtr(void) {
    return (s16 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_6;
}

static inline s8 *jfgKbSlotIdxPtr(void) {
    return (s8 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_7;
}

static inline s8 *jfgKbOptionIdxPtr(void) {
    return (s8 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_8;
}

static inline s8 *jfgKbCopySrcSlotPtr(void) {
    return (s8 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_9;
}

static inline s32 *jfgKbWaveTimers(void) {
    return &gMod042_frontkeyboardgettiltlist_bss_10;
}

static inline u8 *jfgKbMenuStatePtr(void) {
    return (u8 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_15;
}

static inline s8 *jfgKbCopyModePtr(void) {
    return &gMod042_frontkeyboardgettiltlist_bss_16;
}

static inline s8 *jfgKbConfirmYesPtr(void) {
    return (s8 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_17;
}

static inline s8 *jfgKbNameBlankPtr(void) {
    return &gMod042_frontkeyboardgettiltlist_bss_18;
}

static inline f32 *jfgKbCamPitchOffsetPtr(void) {
    return (f32 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_19;
}

static inline JfgKbSaveSlot *jfgKbSaveSlots(void) {
    return (JfgKbSaveSlot *)(void *)&gMod042_frontkeyboardgettiltlist_bss_20;
}

static inline JfgKbSaveSlot *jfgKbGetActiveGame(void) {
    return mainGetGame();
}

static inline s16 *jfgKbTextAlphaPtr(void) {
    return (s16 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_52;
}

static inline JfgKbIconEntry *jfgKbIcons(void) {
    return (JfgKbIconEntry *)(void *)&gMod042_frontkeyboardgettiltlist_bss_53;
}

static inline JfgKbKeyEntry *jfgKbKeys(void) {
    return (JfgKbKeyEntry *)(void *)&gMod042_frontkeyboardgettiltlist_data_6;
}

static inline s16 *jfgKbPulseAlphaPtr(void) {
    return (s16 *)(void *)&gMod042_frontkeyboardgettiltlist_data_8;
}

static inline s8 *jfgKbPulseDirPtr(void) {
    return (s8 *)(void *)&gMod042_frontkeyboardgettiltlist_data_9;
}

static inline JfgKbObj218 *jfgKbGetObj218(void) {
    return gMainExtData_218;
}

static inline JfgKbObj219 *jfgKbGetObj219(void) {
    return gMainExtData_219;
}

static inline void jfgKbFormatStrWord(char *dst, const void *fmt_sym, s32 arg1) {
    /* TODO: binary calls sprintf(dst, fmt, arg1) with format string in .data symbol. */
    sprintf(dst, (const char *)fmt_sym, arg1);
}

static inline void jfgKbFormatStrTwoS32(char *dst, const void *fmt_sym, s32 arg1, s32 arg2) {
    /* TODO: binary calls sprintf(dst, fmt, arg1, arg2) with format string in .data symbol. */
    sprintf(dst, (const char *)fmt_sym, arg1, arg2);
}

static inline void jfgKbFormatStrThreeS32(char *dst, const void *fmt_sym, s32 arg1, s32 arg2, s32 arg3) {
    /* TODO: binary calls sprintf(dst, fmt, arg1, arg2, arg3) with format string in .data symbol. */
    sprintf(dst, (const char *)fmt_sym, arg1, arg2, arg3);
}

static inline void jfgKbCopyNameFmt(char *dst, const void *fmt_sym, const char *src) {
    /* TODO: binary calls sprintf(dst, fmt, src) with format string in .data symbol. */
    sprintf(dst, (const char *)fmt_sym, src);
}

/* Deathmatch scoreboard helpers. */
static inline JfgDmScoreSlot *jfgDmScoreSlots(void) {
    return (JfgDmScoreSlot *)(void *)&multiPlayer;
}

static inline u16 *jfgDmGameoverFade(void) {
    return (u16 *)(void *)&gameoverFade;
}

static inline s32 *jfgDmJoyPressed(void) {
    return &frontJoyPressed;
}

static inline JfgDmPlayerObj *jfgDmPlayerObjAt(BytePtr *player_objs, s32 idx) {
    return (JfgDmPlayerObj *)(void *)player_objs[idx];
}

static inline JfgDmCharData *jfgDmGetCharData(s32 player_id, s32 char_id) {
    return mainGetGameCharacter(player_id, char_id);
}

static inline void jfgDmStep3(JfgDmPlayerObj *player_obj, BytePtr *player_objs, s32 delta_ticks) {
    /* TODO: binary passes BytePtr *player_objs in arg 2; game_api.h types arg 2 as s32. */
    frontcleanupmultiinstruments_step_3(player_obj, (s32)(intptr_t)player_objs, delta_ticks);
}

static inline void jfgDmEndDeathMatch(s32 player_count, BytePtr *player_objs, s32 unused_arg) {
    /* TODO: binary passes BytePtr *player_objs in arg 2; game_api.h types arg 2 as s32. */
    frontEndDeathMatch(player_count, (s32)(intptr_t)player_objs, unused_arg);
}

static inline void jfgDmFlashScreen(BytePtr *dl_cursor, s32 player_idx, s32 rgba) {
    /* TODO: binary passes BytePtr *dl_cursor in arg 1; game_api.h types arg 1 as s32. */
    frontFlashScreen((s32)(intptr_t)dl_cursor, player_idx, rgba);
}

static inline void jfgDmSndStop(s32 handle) {
    /* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
    (void)handle;
    amSndStop();
}

static inline const JfgMod061PlaceTables *jfgDmPlaceTables(void) {
    return (const JfgMod061PlaceTables *)(const void *)&gMod061_frontcleanupmultiinstrum_data_19;
}

static inline BytePtr *jfgDmPlaceTile(u8 place) {
    s32 idx = (place > 0U) ? ((s32)place - 1) : 0;
    return (BytePtr *)(uintptr_t)(u32)jfgDmPlaceTables()->tile_words[idx];
}

static inline s32 jfgDmPlaceTextWord(u8 place) {
    s32 idx = (place > 0U) ? ((s32)place - 1) : 0;
    return jfgDmPlaceTables()->text_words[idx];
}

static inline u32 jfgDmPlaceFlashRgb(u8 place) {
    s32 idx = (place > 0U) ? ((s32)place - 1) : 0;
    return jfgDmPlaceTables()->flash_rgb[idx];
}

static inline s16 *jfgDmObjAsS16Ptr(JfgDmPlayerObj *obj) {
    return (s16 *)(void *)obj;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B15_H */
