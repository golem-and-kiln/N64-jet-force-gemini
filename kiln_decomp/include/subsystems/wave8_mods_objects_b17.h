#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B17_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B17_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_1_ops.c and mod_objects_2.c
 * (batch wave8_mods_objects_b17).
 */

/* Hint text display / stack modes. */
#define JFG_HINT_MODE_CHOICE_MENU           1
#define JFG_HINT_MODE_LEVEL_CHANGE          2
#define JFG_HINT_MODE_GROUP_DEFAULT         3
#define JFG_HINT_MODE_SUB_TEXT              4

/* Hint text magic action states (gMod007_hinttextupdate_data_6). */
#define JFG_HINT_MAGIC_NONE                 0
#define JFG_HINT_MAGIC_LOAD_OBJ             1
#define JFG_HINT_MAGIC_CHANGE_LEVEL         2

/* Hint UI layout, font, and fade constants. */
#define JFG_HINT_ALLOC_TAG                  0xFF00FF
#define JFG_HINT_FONT_ID                    2
#define JFG_HINT_BOX_X                      0x5C
#define JFG_HINT_BOX_Y                      0x14
#define JFG_HINT_BOX_W                      0xD0
#define JFG_HINT_BOX_H                      0x58
#define JFG_HINT_TEXT_LEFT_X                0x60
#define JFG_HINT_TEXT_WRAP_W                0xC8
#define JFG_HINT_LINE_INDENT_X              8
#define JFG_HINT_ARROW_X                    0xC4
#define JFG_HINT_UP_ARROW_Y                 0x14
#define JFG_HINT_DOWN_ARROW_Y               0x6C
#define JFG_HINT_MAX_RECTS                  24
#define JFG_HINT_FADE_MAX                   0x100
#define JFG_HINT_FADE_STEP                  0x10
#define JFG_HINT_TALK_MODULE_ID             0x20

/* Joypad bitmasks and stick repeat thresholds. */
#define JFG_HINT_BTN_A                      0x8000
#define JFG_HINT_BTN_B                      0x4000
#define JFG_HINT_BTN_START                  0x1000
#define JFG_HINT_STICK_THRESHOLD            0x1F
#define JFG_HINT_STICK_NEG_THRESHOLD        (-0x1E)
#define JFG_HINT_REPEAT_INITIAL             20
#define JFG_HINT_REPEAT_NEXT                10

/* Hint text script opcodes (step_7). */
typedef enum JfgHintTextOp {
    JFG_HINT_OP_END = 0,
    JFG_HINT_OP_NEWLINE = 1,
    JFG_HINT_OP_CENTER = 2,
    JFG_HINT_OP_TEXT = 3,
    JFG_HINT_OP_RIGHT = 4,
    JFG_HINT_OP_BULLET = 5,
    JFG_HINT_OP_COLOR = 6,
    JFG_HINT_OP_BG_COLOR = 7
} JfgHintTextOp;

/* Choice menu visibility condition IDs (step_13). */
typedef enum JfgHintChoiceVisCond {
    JFG_HINT_VIS_MISSING_PLAYER_CHAR = 0,
    JFG_HINT_VIS_MISSING_ITEM_10_AND_11 = 1,
    JFG_HINT_VIS_MISSING_ITEM_11 = 2,
    JFG_HINT_VIS_MISSING_WEAPON_BIT_20 = 3,
    JFG_HINT_VIS_MISSING_ITEM_15 = 4,
    JFG_HINT_VIS_FLAG_20_CLEAR = 5,
    JFG_HINT_VIS_FLAG_21_CLEAR = 6,
    JFG_HINT_VIS_FLAG_21_SET = 7,
    JFG_HINT_VIS_FLAG_22_CLEAR = 8,
    JFG_HINT_VIS_FLAG_22_SET = 9,
    JFG_HINT_VIS_FLAG_23_CLEAR = 10,
    JFG_HINT_VIS_FLAG_23_SET = 11,
    JFG_HINT_VIS_FLAG_24_CLEAR = 12,
    JFG_HINT_VIS_MISSING_ITEM_16 = 14,
    JFG_HINT_VIS_TUNE_NOT_3C = 15,
    JFG_HINT_VIS_TUNE_NOT_3D = 16,
    JFG_HINT_VIS_TUNE_NOT_3E = 17,
    JFG_HINT_VIS_TUNE_NOT_41 = 18,
    JFG_HINT_VIS_FLAG_2B_SET = 19,
    JFG_HINT_VIS_FLAG_2B_CLEAR = 20
} JfgHintChoiceVisCond;

/* Choice option requirement condition IDs (step_14). */
typedef enum JfgHintChoiceReqCond {
    JFG_HINT_REQ_ITEM_0 = 0,
    JFG_HINT_REQ_ITEM_10 = 1,
    JFG_HINT_REQ_FLAGS_2C_2D_2E = 2,
    JFG_HINT_REQ_ITEM_14 = 3,
    JFG_HINT_REQ_TOKENS_5 = 4,
    JFG_HINT_REQ_TOKENS_10 = 5,
    JFG_HINT_REQ_ITEMS_17_18_19 = 6,
    JFG_HINT_REQ_ITEM_1A = 7
} JfgHintChoiceReqCond;

/* Choice option action codes (step_15 / step_16). */
#define JFG_HINT_ACT_KIND_MASK              0xF000
#define JFG_HINT_ACT_ARG_MASK               0x0FFF
#define JFG_HINT_ACT_KIND_SPECIAL           0x0000
#define JFG_HINT_ACT_KIND_SUB_TEXT          0x1000
#define JFG_HINT_ACT_KIND_CHOICE_MENU       0x2000
#define JFG_HINT_ACT_KIND_CHANGE_LEVEL      0x3000
#define JFG_HINT_ACT_KIND_BACK              0x4000

/* 16-byte choice option entry inside a JfgHintMenu chunk (stride 0x10). */
typedef struct JfgHintMenuOption {
    BytePtr text;               /* 0x00 (chunk +0x04) */
    s16 visibility_cond;        /* 0x04 (chunk +0x08) */
    s16 req_cond;               /* 0x06 (chunk +0x0A) */
    s16 action_code;            /* 0x08 (chunk +0x0C) */
    s16 fail_hint_id;           /* 0x0A (chunk +0x0E) */
    s16 pass_hint_id;           /* 0x0C (chunk +0x10) */
    s16 reserved_0E;            /* 0x0E (chunk +0x12) */
} JfgHintMenuOption;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHintMenuOption) == 0x10, "JfgHintMenuOption must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHintMenuOption, visibility_cond) == 0x04, "JfgHintMenuOption.visibility_cond mismatch");
STATIC_ASSERT(offsetof(JfgHintMenuOption, req_cond) == 0x06, "JfgHintMenuOption.req_cond mismatch");
STATIC_ASSERT(offsetof(JfgHintMenuOption, action_code) == 0x08, "JfgHintMenuOption.action_code mismatch");
STATIC_ASSERT(offsetof(JfgHintMenuOption, fail_hint_id) == 0x0A, "JfgHintMenuOption.fail_hint_id mismatch");
STATIC_ASSERT(offsetof(JfgHintMenuOption, pass_hint_id) == 0x0C, "JfgHintMenuOption.pass_hint_id mismatch");
#endif

/* Choice menu chunk referenced by gMod007_hinttextupdate_data_19. */
typedef struct JfgHintMenu {
    s16 option_count;           /* 0x00 */
    s16 selected_index;         /* 0x02 */
    JfgHintMenuOption options[1]; /* 0x04 */
} JfgHintMenu;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHintMenu, options) == 0x04, "JfgHintMenu.options mismatch");
#endif

/* Player state slice referenced by player_obj->state_ptr (+0x68). */
typedef struct Wave8ModsObjectsJfgHintPlayerState {
    s8 char_id;                 /* 0x00 */
    s8 slot_id;                 /* 0x01 */
} Wave8ModsObjectsJfgHintPlayerState;

/* Player mesh/health HUD slice referenced by player_obj->mesh_ptr (+0x4C). */
typedef struct JfgHintPlayerHud {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_display;         /* 0x06 */
} JfgHintPlayerHud;

STATIC_ASSERT(offsetof(JfgHintPlayerHud, health_display) == 0x06, "JfgHintPlayerHud.health_display mismatch");

/* Player object slice returned by objGetPlayerNo(0). */
typedef struct Wave8ModsObjectsJfgHintPlayerObj {
    u8 reserved_00[0x4C];           /* 0x00..0x4B */
    JfgHintPlayerHud *hud_ptr;      /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    Wave8ModsObjectsJfgHintPlayerState *state_ptr;  /* 0x68 */
} Wave8ModsObjectsJfgHintPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHintPlayerObj, hud_ptr) == 0x4C, "JfgHintPlayerObj.hud_ptr mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHintPlayerObj, state_ptr) == 0x68, "JfgHintPlayerObj.state_ptr mismatch");
#endif

/* Character progression & inventory state returned by mainGetGameCharacter(). */
typedef struct JfgHintCharStats {
    s16 max_health;             /* 0x00 */
    s16 health_upgrades;        /* 0x02 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    u16 weapon_mask;            /* 0x0A */
    u8 reserved_0C[0x06];       /* 0x0C..0x11 */
    s16 tokens;                 /* 0x12 */
    u16 ammo[16];               /* 0x14..0x33 */
    u16 max_ammo[16];           /* 0x34..0x53 */
    u8 reserved_54[0x05];       /* 0x54..0x58 */
    u8 special_ammo_type;       /* 0x59 */
    u8 reserved_5A[0x15];       /* 0x5A..0x6E */
    u8 weapon_count;            /* 0x6F */
} JfgHintCharStats;

STATIC_ASSERT(offsetof(JfgHintCharStats, health_upgrades) == 0x02, "JfgHintCharStats.health_upgrades mismatch");
STATIC_ASSERT(offsetof(JfgHintCharStats, weapon_mask) == 0x0A, "JfgHintCharStats.weapon_mask mismatch");
STATIC_ASSERT(offsetof(JfgHintCharStats, tokens) == 0x12, "JfgHintCharStats.tokens mismatch");
STATIC_ASSERT(offsetof(JfgHintCharStats, ammo) == 0x14, "JfgHintCharStats.ammo mismatch");
STATIC_ASSERT(offsetof(JfgHintCharStats, max_ammo) == 0x34, "JfgHintCharStats.max_ammo mismatch");
STATIC_ASSERT(offsetof(JfgHintCharStats, special_ammo_type) == 0x59, "JfgHintCharStats.special_ammo_type mismatch");
STATIC_ASSERT(offsetof(JfgHintCharStats, weapon_count) == 0x6F, "JfgHintCharStats.weapon_count mismatch");

/* Weapon definition slice returned by controlGetWeaponDef(). */
typedef struct JfgHintWeaponDef {
    u8 reserved_00[0x03];       /* 0x00..0x02 */
    u8 ammo_type;               /* 0x03 */
    u8 reserved_04[0x20];       /* 0x04..0x23 */
    s16 max_ammo;               /* 0x24 */
    u8 reserved_26[0x02];       /* 0x26..0x27 */
    s16 start_ammo;             /* 0x28 */
} JfgHintWeaponDef;

STATIC_ASSERT(offsetof(JfgHintWeaponDef, ammo_type) == 0x03, "JfgHintWeaponDef.ammo_type mismatch");
STATIC_ASSERT(offsetof(JfgHintWeaponDef, max_ammo) == 0x24, "JfgHintWeaponDef.max_ammo mismatch");
STATIC_ASSERT(offsetof(JfgHintWeaponDef, start_ammo) == 0x28, "JfgHintWeaponDef.start_ammo mismatch");

/* 9-byte packed rectangle template used by hinttextupdate_step_17. */
typedef struct JfgHintRectDef {
    s8 add_extra_x0;            /* 0x00: <0 terminates list */
    s8 x0;                      /* 0x01 */
    s8 add_extra_y0;            /* 0x02 */
    s8 y0;                      /* 0x03 */
    s8 add_extra_x1;            /* 0x04 */
    s8 x1;                      /* 0x05 */
    s8 add_extra_y1;            /* 0x06 */
    s8 y1;                      /* 0x07 */
    s8 color_scale;             /* 0x08 */
} JfgHintRectDef;

STATIC_ASSERT(sizeof(JfgHintRectDef) == 9, "JfgHintRectDef must be 9 bytes");

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgHintRect {
    s16 x0;                     /* 0x00 */
    s16 y0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 y1;                     /* 0x06 */
    u32 color;                  /* 0x08 */
} JfgHintRect;

STATIC_ASSERT(sizeof(JfgHintRect) == 12, "JfgHintRect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgHintRect, x1) == 0x04, "JfgHintRect.x1 mismatch");
STATIC_ASSERT(offsetof(JfgHintRect, y1) == 0x06, "JfgHintRect.y1 mismatch");
STATIC_ASSERT(offsetof(JfgHintRect, color) == 0x08, "JfgHintRect.color mismatch");

/* Zero-cast ABI adapters for mod_objects_1_ops.c and mod_objects_2.c. */
static inline const s32 *jfgHintGetLangOffsetTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod007_hinttextupdate_data_17 as s32 instead of s32 *. */
    return (const s32 *)(uintptr_t)(u32)gMod007_hinttextupdate_data_17;
}

static inline void jfgHintRomLoadSection(s32 section_id, OpaquePtr dst_buf, s32 rom_offset, s32 size) {
    /* TODO: game_api.h omits 4th arg (size) on piRomLoadSection and mistypes dst_buf/rom_offset. */
    (void)size;
    piRomLoadSection((u32)section_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)(u32)rom_offset);
}

static inline void jfgHintRelocateTextCmd(BytePtr cmd_ptr, BytePtr base_buf, u8 opcode) {
    void *raw = cmd_ptr;
    u32 *word_ptr = raw;
    u32 offset = *word_ptr & 0x00FFFFFFU;

    *word_ptr = (offset | 0x80000000U) + (u32)(uintptr_t)base_buf;
    *cmd_ptr = opcode;
}

static inline void jfgHintRelocateMenuText(JfgHintMenuOption *opt, BytePtr base_buf) {
    if (opt->text == NULL) {
        if (opt->action_code == 0x4000) {
            void *raw = &gMod007_hinttextupdate_data_2;
            opt->text = raw;
        } else {
            void *raw = &gMod007_hinttextupdate_data_3;
            opt->text = raw;
        }
    } else {
        opt->text = base_buf + (u32)(uintptr_t)opt->text;
    }
}

static inline JfgHintMenu *jfgHintGetActiveMenu(void) {
    return gMod007_hinttextupdate_data_19;
}

static inline Wave8ModsObjectsJfgHintPlayerObj *jfgHintGetPlayerObj(s32 player_idx) {
    /* TODO: game_api.h types objGetPlayerNo return as s32 instead of OpaquePtr. */
    return (Wave8ModsObjectsJfgHintPlayerObj *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgHintCharStats *jfgHintGetGameCharacter(s8 char_id, s8 slot_id) {
    return mainGetGameCharacter((s32)char_id, (s32)slot_id);
}

static inline const JfgHintWeaponDef *jfgHintGetWeaponDef(s32 weapon_id) {
    return controlGetWeaponDef(weapon_id);
}

static inline s32 jfgHintPlayerHas(const Wave8ModsObjectsJfgHintPlayerState *state, s32 item_id) {
    /* TODO: binary passes (char_id, slot_id, item_id); game_api.h types mainPlayerHas(s32). */
    (void)item_id;
    return mainPlayerHas((s32)state->char_id);
}

static inline void jfgHintPlayerCollected(const Wave8ModsObjectsJfgHintPlayerState *state, s32 item_id) {
    /* TODO: binary passes (char_id, slot_id, item_id); game_api.h types mainPlayerCollected(s32, s32). */
    (void)item_id;
    mainPlayerCollected((s32)state->char_id, (s32)state->slot_id);
}

static inline void jfgHintPlayerDropped(const Wave8ModsObjectsJfgHintPlayerState *state, s32 item_id) {
    /* TODO: binary passes (char_id, slot_id, item_id); game_api.h types mainPlayerDropped(s32, s32). */
    (void)item_id;
    mainPlayerDropped((s32)state->char_id, (s32)state->slot_id);
}

static inline BytePtr jfgHintGetBoxRectDefs(void) {
    void *raw = &gMod007_hinttextupdate_data_1;
    return raw;
}

static inline void jfgHintDrawRectangles(s32 dl_ctx, s32 count, JfgHintRect *rects) {
    frontDrawRectangles((BytePtr *)(intptr_t)dl_ctx, (s16 *)(intptr_t)count, rects, 0);
}

static inline void jfgHintSetFontColour(u8 r, u8 g, u8 b, u8 a, s32 alpha) {
    fontColour((s8)r, (s8)g, (s8)b, (s8)a, alpha);
}

static inline void jfgHintPrintXY(s32 dl_ctx, s32 x, s32 y, const void *text_ptr, s32 flags) {
    /* TODO: binary passes BytePtr *dl_ptr and 5th arg flags (0 or 0xC) to fontPrintXY;
     * game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)flags;
    fontPrintXY((s16)dl_ctx, x, y, (s32)(intptr_t)text_ptr);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B17_H */
