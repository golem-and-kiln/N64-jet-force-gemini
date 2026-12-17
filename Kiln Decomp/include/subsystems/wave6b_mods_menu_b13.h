#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B13_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B13_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and inline ABI/global accessors for
 * src/game/modules/menu/mod_menu_char_select_ui.c, mod_menu_7.c, and mod_menu_7_ext.c
 * (batch wave6b_mods_menu_b13).
 */

#define JFG_B13_BADGE_SLOT_MAIN          0x0B
#define JFG_B13_BADGE_SLOT_SECONDARY     0x31
#define JFG_B13_BADGE_STAT_COUNT         4
#define JFG_B13_BADGE_STAT_MAX           0x7530
#define JFG_B13_BADGE_ROT_HALF           0x8000
#define JFG_B13_BADGE_ROT_STEP           0x160
#define JFG_B13_BADGE_ROT_CAP            0x1600
#define JFG_B13_BADGE_SFX_MOVE_FAST      0xCE
#define JFG_B13_BADGE_SFX_MOVE_SLOW      0xCD
#define JFG_B13_BADGE_SFX_HUM            0xCF

#define JFG_B13_SLOT_KB_BG               0x1F
#define JFG_B13_SLOT_KB_CURSOR_A         0x33
#define JFG_B13_SLOT_KB_CURSOR_B         0x34
#define JFG_B13_SLOT_ROT_LOCKED          ((s16)-0x8000)
#define JFG_B13_KB_KEY_COUNT             41
#define JFG_B13_KB_SAVE_SLOT_COUNT       6

#define JFG_B13_PLAYER_COUNT             4
#define JFG_B13_CHAR_CHOICE_MAX          0x13
#define JFG_B13_ARM_OBJ_TYPE             0x5C
#define JFG_B13_MULTI_SELECT_DELAY       0x1E
#define JFG_B13_TELEPORTER_MIN_FRAME     0x137
#define JFG_B13_OBJ_FLAG_HIDDEN          0x0400

#define JFG_B13_BTN_CONFIRM              0x9000
#define JFG_B13_BTN_BACK                 0x4000
#define JFG_B13_BTN_DPAD_LEFT            0x0020
#define JFG_B13_BTN_DPAD_RIGHT           0x0010

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgB13MenuFrontSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    s8 flags[4];
} JfgB13MenuFrontSlot;

STATIC_ASSERT(sizeof(JfgB13MenuFrontSlot) == 0x20, "JfgB13MenuFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgB13MenuFrontSlot, def_idx) == 0x06, "JfgB13MenuFrontSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuFrontSlot, scale) == 0x08, "JfgB13MenuFrontSlot.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuFrontSlot, pos) == 0x0C, "JfgB13MenuFrontSlot.pos offset mismatch");

/* Sub-state entry in obj->state_6C[] (stores texture frame delta). */
typedef struct JfgB13BadgeSubState {
    u8 reserved_00[0x0A];
    s8 frame_delta;
} JfgB13BadgeSubState;

STATIC_ASSERT(offsetof(JfgB13BadgeSubState, frame_delta) == 0x0A, "JfgB13BadgeSubState.frame_delta offset mismatch");

/* Frontend/menu object instance header slice. */
typedef struct JfgB13MenuObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x10];
    f32 anim_frame;
    u8 reserved_2C[0x0E];
    s8 tex_frame_3A;
    s8 anim_idx_3B;
    u8 reserved_3C[0x0C];
    s16 obj_type;
    u8 reserved_4A[0x1E];
    OpaquePtr state_68;
    JfgB13BadgeSubState **state_6C;
} JfgB13MenuObj;

STATIC_ASSERT(offsetof(JfgB13MenuObj, flags_06) == 0x06, "JfgB13MenuObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuObj, pos) == 0x0C, "JfgB13MenuObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuObj, anim_frame) == 0x28, "JfgB13MenuObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuObj, tex_frame_3A) == 0x3A, "JfgB13MenuObj.tex_frame_3A offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuObj, obj_type) == 0x48, "JfgB13MenuObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13MenuObj, state_68) == 0x68, "JfgB13MenuObj.state_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuObj, state_6C) == 0x6C, "JfgB13MenuObj.state_6C offset mismatch");
#endif

/* Menu camera state slice (shared by frontCharBadge and frontTeleporterTick). */
typedef struct JfgB13MenuCamState {
    s32 flags;
    JfgB13MenuObj *char_objs[4];
    u8 reserved_14[0x14];
    f32 anim_frame;
    u8 reserved_2C[0x25];
    s8 char_idx;
} JfgB13MenuCamState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB13MenuCamState, char_objs) == 0x04, "JfgB13MenuCamState.char_objs offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuCamState, anim_frame) == 0x28, "JfgB13MenuCamState.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgB13MenuCamState, char_idx) == 0x51, "JfgB13MenuCamState.char_idx offset mismatch");
#endif

/* Frontend entry descriptor slice holding max badge scroll limit at +0x12. */
typedef struct JfgB13BadgeFrontEntry {
    u8 reserved_00[0x12];
    u16 max_scroll;
} JfgB13BadgeFrontEntry;

STATIC_ASSERT(offsetof(JfgB13BadgeFrontEntry, max_scroll) == 0x12, "JfgB13BadgeFrontEntry.max_scroll offset mismatch");

/* Badge stat coordinate entry in gMod041_frontcharbadge_data_3[2][4]. */
typedef struct JfgB13BadgeStatCoord {
    s16 x;
    s16 y;
} JfgB13BadgeStatCoord;

STATIC_ASSERT(sizeof(JfgB13BadgeStatCoord) == 4, "JfgB13BadgeStatCoord size mismatch");

/* Layout of gMod041_frontcharbadge_data_2 (0x2C bytes). */
typedef struct JfgMod041BadgeTable {
    u8 reserved_00[0x20];
    u8 front_slot_idx[4];
    u16 stat_rates[4];
} JfgMod041BadgeTable;

STATIC_ASSERT(sizeof(JfgMod041BadgeTable) == 0x2C, "JfgMod041BadgeTable size mismatch");
STATIC_ASSERT(offsetof(JfgMod041BadgeTable, front_slot_idx) == 0x20, "JfgMod041BadgeTable.front_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMod041BadgeTable, stat_rates) == 0x24, "JfgMod041BadgeTable.stat_rates offset mismatch");

/* 8-byte keyboard key slot entry in gMod042_frontkeyboardgettiltlist_data_6[41]. */
typedef struct JfgKeyboardKeySlot {
    s16 x;
    s16 y;
    f32 anim_val;
} JfgKeyboardKeySlot;

STATIC_ASSERT(sizeof(JfgKeyboardKeySlot) == 8, "JfgKeyboardKeySlot size mismatch");
STATIC_ASSERT(offsetof(JfgKeyboardKeySlot, anim_val) == 0x04, "JfgKeyboardKeySlot.anim_val offset mismatch");

/* 2-byte keyboard save-slot descriptor entry in gMod042_frontkeyboardgettiltlist_bss_53[6]. */
typedef struct JfgKeyboardSaveSlotEntry {
    s8 slot_id;
    s8 status;
} JfgKeyboardSaveSlotEntry;

STATIC_ASSERT(sizeof(JfgKeyboardSaveSlotEntry) == 2, "JfgKeyboardSaveSlotEntry size mismatch");

/* Object setup descriptor slice passed to objSetupObject in frontTeleporterTick. */
typedef struct JfgB13ObjectSetup {
    u16 type_id;
    u16 size_flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 reserved_0A[0x1A];
    s16 scale_x;
    s16 scale_y;
    u8 reserved_28[0x2C];
} JfgB13ObjectSetup;

STATIC_ASSERT(offsetof(JfgB13ObjectSetup, pos_x) == 0x04, "JfgB13ObjectSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ObjectSetup, pos_y) == 0x06, "JfgB13ObjectSetup.pos_y offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ObjectSetup, pos_z) == 0x08, "JfgB13ObjectSetup.pos_z offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ObjectSetup, scale_x) == 0x24, "JfgB13ObjectSetup.scale_x offset mismatch");
STATIC_ASSERT(offsetof(JfgB13ObjectSetup, scale_y) == 0x26, "JfgB13ObjectSetup.scale_y offset mismatch");

/* Character select sub-object wrapper (+0x68 of cam_state->char_objs[i]). */
typedef struct JfgB13CharSelectState {
    JfgB13MenuObj *main_obj;
} JfgB13CharSelectState;

/* Teleporter object state slice (+0x68 of teleporter_obj). */
typedef struct JfgB13TeleporterState {
    u8 reserved_00[0xFCA];
    s16 frame_counter;
} JfgB13TeleporterState;

STATIC_ASSERT(offsetof(JfgB13TeleporterState, frame_counter) == 0xFCA, "JfgB13TeleporterState.frame_counter offset mismatch");

/* Multiplayer arm object state slice (+0x68 of arm_objs[i]). */
typedef struct JfgB13ArmState {
    u8 reserved_00[0x12];
    u8 player_idx;
} JfgB13ArmState;

STATIC_ASSERT(offsetof(JfgB13ArmState, player_idx) == 0x12, "JfgB13ArmState.player_idx offset mismatch");

/* Multiplayer character preset entry in gMod058_frontcleanupcharselect_data_1[]. */
typedef struct JfgMultiCharPreset {
    s8 char_type;
    s8 skin_flags;
    u8 reserved_02[2];
    s32 unlock_mask;
} JfgMultiCharPreset;

STATIC_ASSERT(sizeof(JfgMultiCharPreset) == 8, "JfgMultiCharPreset size mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharPreset, skin_flags) == 0x01, "JfgMultiCharPreset.skin_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharPreset, unlock_mask) == 0x04, "JfgMultiCharPreset.unlock_mask offset mismatch");

/* 118-byte (0x76) multiplayer character state slot in multiCharacter[]. */
typedef struct JfgB13MultiCharData {
    u8 reserved_00[5];
    u8 char_flags;
    u8 reserved_06[0x70];
} JfgB13MultiCharData;

STATIC_ASSERT(sizeof(JfgB13MultiCharData) == 0x76, "JfgB13MultiCharData must be 118 bytes");
STATIC_ASSERT(offsetof(JfgB13MultiCharData, char_flags) == 0x05, "JfgB13MultiCharData.char_flags offset mismatch");

/* Persistent global flags block at &globalflags. */
typedef struct JfgB13GlobalFlags {
    u8 reserved_00[0x64];
    u32 multi_char_unlocks;
} JfgB13GlobalFlags;

STATIC_ASSERT(offsetof(JfgB13GlobalFlags, multi_char_unlocks) == 0x64, "JfgB13GlobalFlags.multi_char_unlocks offset mismatch");

/* 12-byte credit line entry in gMod059_frontcreditsinit_bss_1 / bss_6. */
typedef struct JfgCreditLine {
    s32 text_ptr_or_active;
    s16 timer;
    s16 pos_x;
    s16 pos_y;
    s8 fade_done;
    u8 reserved_0B;
} JfgCreditLine;

STATIC_ASSERT(sizeof(JfgCreditLine) == 0x0C, "JfgCreditLine must be 12 bytes");
STATIC_ASSERT(offsetof(JfgCreditLine, timer) == 0x04, "JfgCreditLine.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgCreditLine, pos_x) == 0x06, "JfgCreditLine.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCreditLine, pos_y) == 0x08, "JfgCreditLine.pos_y offset mismatch");
STATIC_ASSERT(offsetof(JfgCreditLine, fade_done) == 0x0A, "JfgCreditLine.fade_done offset mismatch");

/* Shared engine/menu inline accessors (zero pointer casts in .c files). */
static inline BytePtr *jfgB13GfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgB13MtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline JfgB13MenuFrontSlot *jfgB13CurrentSlots(void) {
    return (JfgB13MenuFrontSlot *)(void *)&currentobjects;
}

static inline JfgB13MenuObj *jfgB13FrontendObj(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return (JfgB13MenuObj *)table[index];
}

static inline const JfgB13BadgeFrontEntry *jfgB13FrontendBadgeEntry(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return (const JfgB13BadgeFrontEntry *)table[index];
}

static inline JfgB13MenuObj *jfgB13ObjListAt(BytePtr *obj_list, s32 index) {
    return (JfgB13MenuObj *)(void *)obj_list[index];
}

static inline s32 jfgB13DataWordAddr(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void jfgB13SndStop(s32 handle) {
    /* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
    (void)handle;
    amSndStop();
}

static inline void jfgB13MmFree(s32 ptr_word) {
    /* TODO: binary passes pointer in $a0; game_api.h types mmFree(void). */
    (void)ptr_word;
    mmFree();
}

static inline void jfgB13TuneSetFade(f32 seconds, s32 target_vol) {
    amTuneSetFade(seconds, target_vol);
}

static inline s8 *jfgB13PlayStatus(void) {
    return &playStatus;
}

static inline s8 *jfgB13PlayChoice(void) {
    return &playChoice;
}

static inline s32 *jfgB13JoyPressed(void) {
    return &frontJoyPressed;
}

static inline s8 *jfgB13JoyDx(void) {
    return &frontJoyDx;
}

static inline JfgB13MultiCharData *jfgB13MultiCharData(s32 slot_idx) {
    return (JfgB13MultiCharData *)(void *)(&multiCharacter + (slot_idx * 0x76));
}

static inline u8 *jfgB13MultiCharTypes(void) {
    return &multiCharacterType;
}

static inline const JfgB13GlobalFlags *jfgB13GlobalFlags(void) {
    return (const JfgB13GlobalFlags *)(const void *)&globalflags;
}

/* mod_041 (frontCharBadge) accessors. */
static inline const JfgMod041BadgeTable *jfgMod041BadgeTable(void) {
    return (const JfgMod041BadgeTable *)(const void *)&gMod041_frontcharbadge_data_2;
}

static inline const JfgB13BadgeStatCoord *jfgMod041StatCoords(s32 badge_idx) {
    return (const JfgB13BadgeStatCoord *)(const void *)&gMod041_frontcharbadge_data_3 + (badge_idx * 4);
}

static inline BytePtr jfgMod041BadgeLabel(s32 badge_idx) {
    BytePtr *labels = (BytePtr *)(void *)&gMod041_frontcharbadge_data_4;
    return labels[badge_idx];
}

static inline s32 jfgMod041BadgeLabelLen(s32 badge_idx) {
    const s32 *lens = (const s32 *)(const void *)&gMod041_frontcharbadge_data_5;
    return lens[badge_idx];
}

static inline s16 jfgMod041GetFlickerTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod041_frontcharbadge_data_8, sizeof(val));
    return val;
}

static inline void jfgMod041SetFlickerTimer(s16 val) {
    memcpy(&gMod041_frontcharbadge_data_8, &val, sizeof(val));
}

static inline u16 jfgMod041GetStatBar(s32 idx) {
    u16 val = 0;
    switch (idx) {
    case 0:
        memcpy(&val, &gMod041_frontcharbadge_bss_1, sizeof(val));
        break;
    case 1:
        val = (u16)gMod041_frontcharbadge_bss_2;
        break;
    case 2:
        memcpy(&val, &gMod041_frontcharbadge_bss_3, sizeof(val));
        break;
    default:
        val = (u16)gMod041_frontcharbadge_bss_4;
        break;
    }
    return val;
}

static inline void jfgMod041SetStatBar(s32 idx, u16 val) {
    switch (idx) {
    case 0:
        memcpy(&gMod041_frontcharbadge_bss_1, &val, sizeof(val));
        break;
    case 1:
        gMod041_frontcharbadge_bss_2 = (s16)val;
        break;
    case 2:
        memcpy(&gMod041_frontcharbadge_bss_3, &val, sizeof(val));
        break;
    default:
        gMod041_frontcharbadge_bss_4 = (s16)val;
        break;
    }
}

static inline s16 jfgMod041GetPhaseTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod041_frontcharbadge_bss_5, sizeof(val));
    return val;
}

static inline void jfgMod041SetPhaseTimer(s16 val) {
    memcpy(&gMod041_frontcharbadge_bss_5, &val, sizeof(val));
}

static inline s16 jfgMod041GetGlowVol(void) {
    s16 val = 0;
    memcpy(&val, &gMod041_frontcharbadge_bss_7, sizeof(val));
    return val;
}

static inline void jfgMod041SetGlowVol(s16 val) {
    memcpy(&gMod041_frontcharbadge_bss_7, &val, sizeof(val));
}

static inline JfgB13MenuObj *jfgMod041CamObj(void) {
    return (JfgB13MenuObj *)gMod041_frontcharbadge_bss_9;
}

static inline JfgB13MenuCamState *jfgMod041CamState(void) {
    return (JfgB13MenuCamState *)gMod041_frontcharbadge_bss_10;
}

/* mod_042 (frontKeyboardInit / frontKeyboardCleanup) accessors. */
static inline s16 *jfgMod042InitList(void) {
    return (s16 *)(void *)&gMod042_frontkeyboardgettiltlist_data_1;
}

static inline s16 *jfgMod042SetupList(void) {
    return (s16 *)(void *)&gMod042_frontkeyboardgettiltlist_data_2;
}

static inline JfgKeyboardKeySlot *jfgMod042KeySlots(void) {
    return (JfgKeyboardKeySlot *)(void *)&gMod042_frontkeyboardgettiltlist_data_6;
}

static inline s8 *jfgMod042NameBuffer(void) {
    return (s8 *)(void *)&gMod042_frontkeyboardgettiltlist_bss_4;
}

static inline void jfgMod042SetNameCursor(s8 *ptr) {
    gMod042_frontkeyboardgettiltlist_bss_5 = (s32)(intptr_t)ptr;
}

static inline void jfgMod042SetCursorBlink(s16 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_6, &val, sizeof(val));
}

static inline void jfgMod042SetInputLock(s8 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_7, &val, sizeof(val));
}

static inline void jfgMod042SetKeyMode(s8 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_8, &val, sizeof(val));
}

static inline void jfgMod042SetConfirmFlag(s8 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_9, &val, sizeof(val));
}

static inline void jfgMod042SetScrollState(s8 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_15, &val, sizeof(val));
}

static inline void jfgMod042SetScrollPos(f32 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_19, &val, sizeof(val));
}

static inline void jfgMod042SetSelectedSlot(s16 val) {
    memcpy(&gMod042_frontkeyboardgettiltlist_bss_52, &val, sizeof(val));
}

static inline JfgKeyboardSaveSlotEntry *jfgMod042SaveSlotEntries(void) {
    return (JfgKeyboardSaveSlotEntry *)(void *)&gMod042_frontkeyboardgettiltlist_bss_53;
}

/* mod_058 (character/multiplayer select) accessors. */
static inline const JfgMultiCharPreset *jfgMod058CharPresets(void) {
    return (const JfgMultiCharPreset *)(const void *)&gMod058_frontcleanupcharselect_data_1;
}

static inline s16 *jfgMod058CharSelectList(void) {
    return (s16 *)(void *)&gMod058_frontcleanupcharselect_data_3;
}

static inline JfgB13ObjectSetup *jfgMod058TeleporterSetup(void) {
    return (JfgB13ObjectSetup *)(void *)&gMod058_frontcleanupcharselect_data_6;
}

static inline JfgB13MenuCamState *jfgMod058CamState(void) {
    return (JfgB13MenuCamState *)gMod058_frontcleanupcharselect_bss_2;
}

static inline JfgB13MenuObj *jfgMod058TeleporterObj(void) {
    return (JfgB13MenuObj *)gMod058_frontcleanupcharselect_bss_9;
}

static inline JfgB13MenuObj *jfgMod058BeamObj(s32 idx) {
    if (idx == 0) {
        return (JfgB13MenuObj *)(intptr_t)gMod058_frontcleanupcharselect_bss_10;
    }
    return (JfgB13MenuObj *)(intptr_t)gMod058_frontcleanupcharselect_bss_11;
}

static inline JfgB13MenuObj **jfgMod058ArmObjs(void) {
    return (JfgB13MenuObj **)(void *)&gMod058_frontcleanupcharselect_bss_14;
}

static inline JfgB13CharSelectState *jfgMod058CharSelectState(JfgB13MenuObj *obj) {
    return (JfgB13CharSelectState *)obj->state_68;
}

static inline const JfgB13TeleporterState *jfgMod058TeleporterState(JfgB13MenuObj *obj) {
    return (const JfgB13TeleporterState *)obj->state_68;
}

static inline const JfgB13ArmState *jfgMod058ArmState(JfgB13MenuObj *obj) {
    return (const JfgB13ArmState *)obj->state_68;
}

static inline OpaquePtr jfgMod058SetupTeleporterObject(JfgB13ObjectSetup *setup) {
    return (OpaquePtr)objSetupObject((s16 *)(void *)setup, 1);
}

static inline void jfgB13SetDefaultMultiChar(JfgB13MultiCharData *char_data) {
    mainSetDefaultCharacter((BytePtr)(void *)char_data, 0);
}

static inline void jfgB13CreateJoyMap(s8 *play_status) {
    joyCreateMap((BytePtr)(void *)play_status);
}

static inline void jfgB13StepCharChoice(s32 move_prev, s32 move_next, s8 *choice_ptr) {
    frontcleanupcharselect_step_1(move_prev, move_next, (BytePtr)(void *)choice_ptr, 0);
}

/* mod_059 (credits init) accessors. */
static inline const s16 *jfgMod059StartX(void) {
    return (const s16 *)(const void *)&gMod059_frontcreditsinit_data_3;
}

static inline const s16 *jfgMod059StartY(void) {
    return (const s16 *)(const void *)&gMod059_frontcreditsinit_data_4;
}

static inline JfgCreditLine *jfgMod059CreditTailLines(void) {
    return (JfgCreditLine *)(void *)&gMod059_frontcreditsinit_bss_6;
}

static inline void jfgMod059SetScriptDelay(s16 val) {
    memcpy(&gMod059_frontcreditsinit_bss_7, &val, sizeof(val));
}

static inline void jfgMod059SetActiveLineIdx(s16 val) {
    memcpy(&gMod059_frontcreditsinit_bss_9, &val, sizeof(val));
}

static inline void jfgMod059SetDoneFlag(s16 val) {
    memcpy(&gMod059_frontcreditsinit_bss_10, &val, sizeof(val));
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B13_H */
