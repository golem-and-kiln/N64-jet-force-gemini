#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B16_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B16_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and inline ABI/global accessors for
 * src/game/modules/menu/mod_menu_save_slot_screen.c (batch wave6b_mods_menu_b16).
 */

/* Keyboard/file-select state machine constants. */
#define JFG_KBD_MODE_SELECT_FILE    0
#define JFG_KBD_MODE_TYPE_NAME      1
#define JFG_KBD_MODE_START_GAME     2
#define JFG_KBD_MODE_FLIP_OPEN      3
#define JFG_KBD_MODE_FILE_MENU      4
#define JFG_KBD_MODE_COPY_DEST      5
#define JFG_KBD_MODE_EXIT_SUBMENU   6
#define JFG_KBD_MODE_RETURN_FILE    7
#define JFG_KBD_MODE_ERASE_CONFIRM  8
#define JFG_KBD_MODE_CLOSING        9

#define JFG_KBD_KEY_COUNT           41
#define JFG_KBD_SAVE_SLOT_COUNT     6
#define JFG_KBD_RIPPLE_COUNT        14
#define JFG_KBD_RIPPLE_STEP_SHIFT   11
#define JFG_KBD_RIPPLE_MAX          0x1C000
#define JFG_KBD_TILT_FLIP_TARGET    0x1800
#define JFG_KBD_TILT_BACK_THRESHOLD 0x7A00

#define JFG_KBD_CAM_FOV_DEFAULT     52.0f
#define JFG_KBD_CAM_ZOOM_FRONT      22.0f
#define JFG_KBD_CAM_ZOOM_BACK       (-20.0f)
#define JFG_KBD_LERP_FACTOR         0.25f
#define JFG_KBD_KEY_PRESS_DEPTH     8.0f

#define JFG_KBD_OBJ_KEY_BADGE       0x34
#define JFG_KBD_SLOT_KEY_BADGE      0x34
#define JFG_KBD_SLOT_ROT_LOCKED     ((s16)-0x8000)

#define JFG_KBD_BADGE_ICON_BASE     0x2C
#define JFG_KBD_JOY_BTN_A           0x8000U
#define JFG_KBD_JOY_BTN_B           0x4000U

#define JFG_KBD_SFX_MOVE            0x16B
#define JFG_KBD_SFX_CONFIRM         0x16C

/* front_text[] pointer-table indices (byte_offset / 4). */
#define JFG_KBD_TEXT_ENTER_NAME     (0x708 / 4)
#define JFG_KBD_TEXT_COPY_FILE      (0x70C / 4)
#define JFG_KBD_TEXT_TO_FILE        (0x710 / 4)
#define JFG_KBD_TEXT_RENAME_PROMPT  (0x714 / 4)
#define JFG_KBD_TEXT_SELECT_FILE    (0x718 / 4)
#define JFG_KBD_TEXT_FILE_OPTIONS   (0x71C / 4)

/* Entry/resume blocks shared with frontKeyboard (mod_menu_7_ops.c). */
typedef enum JfgKbdTailPhase {
    JFG_KBD_PHASE_INVALID        = -1,
    JFG_KBD_RESUME_EXIT          = 2,
    JFG_KBD_RESUME_DRAW          = 3,
    JFG_KBD_RESUME_FILE_MENU_END = 42,
    JFG_KBD_RESUME_FILE_MENU_BTN = 44,
    JFG_KBD_ENTRY_FILE_MENU_REM  = 45,
    JFG_KBD_ENTRY_FILE_MENU_MAIN = 47,
    JFG_KBD_ENTRY_FILE_MENU_ACT  = 48,
    JFG_KBD_ENTRY_FILE_MENU_TAIL = 49,
    JFG_KBD_ENTRY_ERASE_ZOOM     = 63,
    JFG_KBD_ENTRY_ERASE_DONE     = 64,
    JFG_KBD_ENTRY_COPY_ZOOM_OUT  = 68,
    JFG_KBD_ENTRY_COPY_SELECT    = 70,
    JFG_KBD_ENTRY_EXIT_ZOOM      = 81,
    JFG_KBD_ENTRY_EXIT_DONE      = 82,
    JFG_KBD_ENTRY_START_TILT     = 86,
    JFG_KBD_ENTRY_START_RIPPLE   = 87,
    JFG_KBD_ENTRY_TYPE_TILT      = 94,
    JFG_KBD_ENTRY_TYPE_TAIL      = 95,
    JFG_KBD_ENTRY_DRAW_KEYS      = 102,
    JFG_KBD_ENTRY_DRAW_BACK      = 103
} JfgKbdTailPhase;

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgKbdFrontSlot {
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
} JfgKbdFrontSlot;

STATIC_ASSERT(sizeof(JfgKbdFrontSlot) == 0x20, "JfgKbdFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgKbdFrontSlot, rot_y) == 0x02, "JfgKbdFrontSlot.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgKbdFrontSlot, scale) == 0x08, "JfgKbdFrontSlot.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgKbdFrontSlot, pos) == 0x0C, "JfgKbdFrontSlot.pos offset mismatch");

/* 64-byte bone transform matrix entry inside sub_state->mtx_list[]. */
typedef struct JfgKbdBoneMtx {
    u8 reserved_00[0x30];
    Vec3f pos;
    u8 pad_3C[4];
} JfgKbdBoneMtx;

STATIC_ASSERT(sizeof(JfgKbdBoneMtx) == 0x40, "JfgKbdBoneMtx must be 64 bytes");
STATIC_ASSERT(offsetof(JfgKbdBoneMtx, pos) == 0x30, "JfgKbdBoneMtx.pos offset mismatch");

/* Animation/matrix sub-state referenced by st->stk_178. */
typedef struct JfgKbdSubState {
    OpaquePtr mesh;
    u8 reserved_04[7];
    s8 mtx_idx;
    u8 reserved_0C[4];
    OpaquePtr mtx_list[22];
} JfgKbdSubState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgKbdSubState, mtx_idx) == 0x0B, "JfgKbdSubState.mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgKbdSubState, mtx_list) == 0x10, "JfgKbdSubState.mtx_list offset mismatch");
#endif

/* Frontend object instance header slice for key/badge rendering. */
typedef struct JfgKbdObj {
    u8 reserved_00[0x3A];
    s8 tex_frame_3A;
} JfgKbdObj;

STATIC_ASSERT(offsetof(JfgKbdObj, tex_frame_3A) == 0x3A, "JfgKbdObj.tex_frame_3A offset mismatch");

/* 8-byte keyboard key descriptor in gMod042_frontkeyboardgettiltlist_data_6[]. */
typedef struct JfgKbdKeyEntry {
    s8 tex_frame;
    s8 mtx_sub_idx;
    u8 key_code;
    u8 pad_03;
    f32 push_z;
} JfgKbdKeyEntry;

STATIC_ASSERT(sizeof(JfgKbdKeyEntry) == 8, "JfgKbdKeyEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgKbdKeyEntry, push_z) == 4, "JfgKbdKeyEntry.push_z offset mismatch");

/* 2-byte file-slot badge descriptor in gMod042_frontkeyboardgettiltlist_bss_53[]. */
typedef struct JfgKbdSlotBadge {
    s8 icon_id;
    s8 enabled;
} JfgKbdSlotBadge;

STATIC_ASSERT(sizeof(JfgKbdSlotBadge) == 2, "JfgKbdSlotBadge must be 2 bytes");

/* 0x538-byte cached save slot in gMod042_frontkeyboardgettiltlist_bss_20[]. */
typedef struct JfgKbdSaveSlot {
    u8 reserved_00[3];
    s8 save_slot;
    u8 reserved_04[0x518];
    char name[0x1C];
} JfgKbdSaveSlot;

STATIC_ASSERT(sizeof(JfgKbdSaveSlot) == 0x538, "JfgKbdSaveSlot must be 0x538 bytes");
STATIC_ASSERT(offsetof(JfgKbdSaveSlot, save_slot) == 0x03, "JfgKbdSaveSlot.save_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgKbdSaveSlot, name) == 0x51C, "JfgKbdSaveSlot.name offset mismatch");

/* Matrix pitch helper implemented in src/game/math/vector_math.c. */
void matrixPitchMtx(s32 angle, Mtx44 *mtx);

/* State-context handoff adapters for frontKeyboardStepTail. */
static inline JfgKbdTailPhase jfgKbdGetEntryPhase(const JfgFrontKeyboardState *st) {
    return (JfgKbdTailPhase)st->flow_block;
}

static inline void jfgKbdSetResumePhase(JfgFrontKeyboardState *st, JfgKbdTailPhase phase) {
    st->flow_block = (s32)phase;
}

static inline s32 jfgKbdGetEmptySlotCount(const JfgFrontKeyboardState *st) {
    return st->loc_s0;
}

static inline s32 jfgKbdIsJoyRight(const JfgFrontKeyboardState *st) {
    return st->stk_1A8 != 0;
}

static inline s32 jfgKbdIsJoyLeft(const JfgFrontKeyboardState *st) {
    return st->stk_1AC != 0;
}

static inline void jfgKbdMarkNavMoved(JfgFrontKeyboardState *st) {
    st->stk_110 = 1;
}

static inline s32 jfgKbdWasNavMoved(const JfgFrontKeyboardState *st) {
    return st->stk_110 != 0;
}

static inline const JfgKbdBoneMtx *jfgKbdGetHostBones(const JfgFrontKeyboardState *st) {
    const JfgKbdSubState *sub = (const JfgKbdSubState *)(const void *)st->stk_178;
    return (const JfgKbdBoneMtx *)sub->mtx_list[(s32)sub->mtx_idx];
}

/* Display-list / ABI inline adapters (keeps .c files free of pointer casts). */
static inline JfgKbdFrontSlot *jfgKbdCurrentSlots(void) {
    return (JfgKbdFrontSlot *)(void *)&currentobjects;
}

static inline JfgKbdObj *jfgKbdBadgeObj(void) {
    return (JfgKbdObj *)gMainExtData_219;
}

static inline void jfgKbdEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgKbdPrintXY(s32 x, s32 y, s32 text_word) {
    /* TODO: binary passes (&frontgfx, x, y, text_ptr, 4); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    fontPrintXY((s16)(intptr_t)(void *)&frontgfx, x, y, text_word);
}

static inline void jfgKbdPrintXYStr(s32 x, s32 y, const char *str) {
    /* TODO: binary passes (&frontgfx, x, y, str, 4); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    fontPrintXY((s16)(intptr_t)(void *)&frontgfx, x, y, (s32)(intptr_t)str);
}

static inline void jfgKbdFormatStrSlot(char *dst, const void *fmt_sym, s32 label_word, s32 slot_num) {
    sprintf(dst, (const char *)fmt_sym, (const char *)(intptr_t)label_word, slot_num);
}

static inline s32 jfgKbdFrontTextWord(s32 index) {
    return front_text[index];
}

/* mod_042 global accessors (matches binary RDRAM types). */
static inline JfgKbdKeyEntry *jfgMod042Keys(void) {
    return (JfgKbdKeyEntry *)(void *)&gMod042_frontkeyboardgettiltlist_data_6;
}

static inline const void *jfgMod042FmtCopyFile(void) {
    return (const void *)&gMod042_frontkeyboardgettiltlist_data_17;
}

static inline const void *jfgMod042FmtToFile(void) {
    return (const void *)&gMod042_frontkeyboardgettiltlist_data_18;
}

static inline JfgKbdSaveSlot *jfgMod042SaveSlots(void) {
    return (JfgKbdSaveSlot *)(void *)&gMod042_frontkeyboardgettiltlist_bss_20;
}

static inline JfgKbdSlotBadge *jfgMod042SlotBadges(void) {
    return (JfgKbdSlotBadge *)(void *)&gMod042_frontkeyboardgettiltlist_bss_53;
}

static inline s32 *jfgMod042RipplePhases(void) {
    return &gMod042_frontkeyboardgettiltlist_bss_10;
}

static inline char *jfgMod042NameBuf(void) {
    return (char *)(void *)&gMod042_frontkeyboardgettiltlist_bss_4;
}

static inline void jfgMod042ResetNameCursor(void) {
    char *buf = jfgMod042NameBuf();
    buf[0] = '\0';
    gMod042_frontkeyboardgettiltlist_bss_5 = (s32)(intptr_t)buf;
}

static inline f32 jfgMod042GetCamZoom(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod042_frontkeyboardgettiltlist_bss_19, sizeof(val));
    return val;
}

static inline void jfgMod042SetCamZoom(f32 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_19, &val, sizeof(val));
}

static inline void jfgMod042LerpCamZoom(f32 target, s32 steps) {
    f32 zoom = jfgMod042GetCamZoom();
    s32 i;

    for (i = 0; i < steps; i++) {
        zoom += (target - zoom) * JFG_KBD_LERP_FACTOR;
    }
    jfgMod042SetCamZoom(zoom);
}

static inline void jfgMod042LerpTiltToFlip(s32 steps) {
    s16 tilt = gMod042_frontkeyboardgettiltlist_bss_6;
    s32 i;

    for (i = 0; i < steps; i++) {
        tilt = (s16)(tilt + ((JFG_KBD_TILT_FLIP_TARGET - (s32)tilt) >> 4));
    }
    gMod042_frontkeyboardgettiltlist_bss_6 = tilt;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B16_H */
