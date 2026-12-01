#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B00_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B00_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_1.c (batch wave8_mods_objects_b00).
 */

/* Hint language IDs returned by frontGetLanguage() and ROM file IDs for piRomLoad(). */
typedef enum JfgHintLanguageId {
    JFG_HINT_LANG_ENGLISH = 0,
    JFG_HINT_LANG_FRENCH = 1,
    JFG_HINT_LANG_GERMAN = 2,
    JFG_HINT_LANG_SPANISH = 3,
    JFG_HINT_LANG_JAPANESE = 4
} JfgHintLanguageId;

#define JFG_HINT_ROM_TRIGGERS               8U
#define JFG_HINT_ROM_OFFSETS_ENGLISH        9U
#define JFG_HINT_ROM_OFFSETS_FRENCH         0x0BU
#define JFG_HINT_ROM_OFFSETS_GERMAN         0x0DU
#define JFG_HINT_ROM_OFFSETS_SPANISH        0x0FU
#define JFG_HINT_ROM_OFFSETS_JAPANESE       0x11U

#define JFG_HINT_ROM_TEXT_ENGLISH           0x0A
#define JFG_HINT_ROM_TEXT_FRENCH            0x0C
#define JFG_HINT_ROM_TEXT_GERMAN            0x0E
#define JFG_HINT_ROM_TEXT_JAPANESE          0x12

#define JFG_HINT_GROUP_COUNT                0x2D
#define JFG_HINT_STACK_CAPACITY             0x10
#define JFG_HINT_CACHE_CAPACITY             0x20
#define JFG_HINT_FLAG_TABLE_COUNT           12
#define JFG_HINT_ALL_FLAGS_COMPLETE_COUNT   0x0C
#define JFG_HINT_MID_FLAGS_THRESHOLD        7
#define JFG_HINT_TALK_MODULE_ID             0x20

/* Hint trigger condition masks & operators (8-byte JfgHintRuleEntry). */
#define JFG_HINT_COND_ID_MASK               0x7FU
#define JFG_HINT_COND_NEGATE_BIT            0x80U
#define JFG_HINT_COMBINE_AND                0U
#define JFG_HINT_COMBINE_OR                 1U

/* Hint display / stack entry modes. */
#define JFG_HINT_MODE_CHOICE_MENU           1
#define JFG_HINT_MODE_LEVEL_CHANGE          2
#define JFG_HINT_MODE_GROUP_DEFAULT         3
#define JFG_HINT_MODE_SUB_TEXT              4

/* Condition IDs evaluated by hinttextupdate_step_2(). */
typedef enum JfgHintTriggerCondId {
    JFG_HINT_COND_START_CONTEXT = 1,
    JFG_HINT_COND_HAS_PLAYER_CHAR = 2,
    JFG_HINT_COND_ANYONE_HAS_ITEM_15 = 3,
    JFG_HINT_COND_HAS_WEAPON_BIT_20 = 4,
    JFG_HINT_COND_FLAG_20 = 5,
    JFG_HINT_COND_FLAG_59 = 6,
    JFG_HINT_COND_FLAG_21 = 7,
    JFG_HINT_COND_FLAG_22 = 8,
    JFG_HINT_COND_FLAG_23 = 9,
    JFG_HINT_COND_FLAGS_NONE = 10,
    JFG_HINT_COND_FLAGS_BELOW_7 = 11,
    JFG_HINT_COND_FLAGS_AT_LEAST_7 = 12,
    JFG_HINT_COND_FLAGS_ALL_12 = 13,
    JFG_HINT_COND_FLAG_58 = 14,
    JFG_HINT_COND_DISGUISE_NONE = 15,
    JFG_HINT_COND_DISGUISE_ACTIVE = 16,
    JFG_HINT_COND_FLAG_24 = 17,
    JFG_HINT_COND_ANYONE_HAS_ITEM_16 = 18,
    JFG_HINT_COND_FLAG_2B = 19,
    JFG_HINT_COND_ANYONE_HAS_ITEM_11 = 20
} JfgHintTriggerCondId;

#define JFG_HINT_CHAR_WEAPON_BIT_20         0x20U
#define JFG_HINT_ITEM_11                    0x11
#define JFG_HINT_ITEM_15                    0x15
#define JFG_HINT_ITEM_16                    0x16
#define JFG_HINT_FLAG_20                    0x20
#define JFG_HINT_FLAG_21                    0x21
#define JFG_HINT_FLAG_22                    0x22
#define JFG_HINT_FLAG_23                    0x23
#define JFG_HINT_FLAG_24                    0x24
#define JFG_HINT_FLAG_2B                    0x2B
#define JFG_HINT_FLAG_58                    0x58
#define JFG_HINT_FLAG_59                    0x59
#define JFG_HINT_DISGUISE_NONE              0
#define JFG_HINT_DISGUISE_ACTIVE            2

/* 8-byte trigger rule inside a hint group (stride 8). */
typedef struct JfgHintRuleEntry {
    u8 cond_a;          /* 0x00: bits 0..6 = JfgHintTriggerCondId, bit 7 = negate */
    u8 combine_op;      /* 0x01: 0 = AND, 1 = OR, else cond_a only */
    u8 cond_b;          /* 0x02: bits 0..6 = JfgHintTriggerCondId, bit 7 = negate */
    u8 next_mode;       /* 0x03: follow-up mode stored into gMod007_hinttextupdate_data_25 */
    s16 hint_id;        /* 0x04 */
    s16 next_hint_id;   /* 0x06 */
} JfgHintRuleEntry;

STATIC_ASSERT(sizeof(JfgHintRuleEntry) == 8, "JfgHintRuleEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgHintRuleEntry, hint_id) == 4, "JfgHintRuleEntry.hint_id offset mismatch");
STATIC_ASSERT(offsetof(JfgHintRuleEntry, next_hint_id) == 6, "JfgHintRuleEntry.next_hint_id offset mismatch");

/* 8-byte cached hint chunk slot in gMod007_hinttextupdate_bss_10[32] (bss_11 is slot[0].data). */
typedef struct JfgHintCacheEntry {
    s32 hint_id;        /* 0x00 */
    OpaquePtr data;     /* 0x04 */
} JfgHintCacheEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHintCacheEntry) == 8, "JfgHintCacheEntry must be 8 bytes");
#endif

/* 8-byte hint history stack entry in gMod007_hinttextupdate_bss_12[16]. */
typedef struct JfgHintStackEntry {
    s16 hint_id;        /* 0x00 */
    s16 mode;           /* 0x02 */
    OpaquePtr data;     /* 0x04 */
} JfgHintStackEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHintStackEntry) == 8, "JfgHintStackEntry must be 8 bytes");
#endif

/* 16-byte choice option entry inside a JfgHintChoiceMenu chunk (stride 0x10). */
typedef struct JfgHintChoiceOption {
    BytePtr text;           /* 0x00 (chunk +0x04) */
    s16 visibility_cond;    /* 0x04 (chunk +0x08) */
    s16 req_cond;           /* 0x06 (chunk +0x0A) */
    s16 action_code;        /* 0x08 (chunk +0x0C) */
    s16 fail_hint_id;       /* 0x0A (chunk +0x0E) */
    s16 pass_hint_id;       /* 0x0C (chunk +0x10) */
    s16 reserved_0E;        /* 0x0E (chunk +0x12) */
} JfgHintChoiceOption;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHintChoiceOption) == 0x10, "JfgHintChoiceOption must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHintChoiceOption, visibility_cond) == 0x04, "JfgHintChoiceOption.visibility_cond mismatch");
#endif

/* Choice menu chunk referenced by gMod007_hinttextupdate_data_19. */
typedef struct JfgHintChoiceMenu {
    s16 option_count;               /* 0x00 */
    s16 selected_index;             /* 0x02 */
    JfgHintChoiceOption options[1]; /* 0x04 */
} JfgHintChoiceMenu;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHintChoiceMenu, options) == 0x04, "JfgHintChoiceMenu.options mismatch");
#endif

/* Player state slice referenced by player_obj->state_ptr (+0x68). */
typedef struct JfgHintPlayerState {
    s8 char_id;             /* 0x00 */
    s8 slot_id;             /* 0x01 */
    u8 reserved_02[0x187];  /* 0x02..0x188 */
    s8 disguise_189;        /* 0x189 */
} JfgHintPlayerState;

STATIC_ASSERT(offsetof(JfgHintPlayerState, disguise_189) == 0x189, "JfgHintPlayerState.disguise_189 mismatch");

/* Player object slice returned by objGetPlayerNo(0). */
typedef struct JfgHintPlayerObj {
    u8 reserved_00[0x68];               /* 0x00..0x67 */
    JfgHintPlayerState *state_ptr;      /* 0x68 */
} JfgHintPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHintPlayerObj, state_ptr) == 0x68, "JfgHintPlayerObj.state_ptr mismatch");
#endif

/* Save character state slice returned by mainGetGameCharacter(). */
typedef struct JfgHintGameCharacter {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 weapon_mask;        /* 0x0A */
} JfgHintGameCharacter;

STATIC_ASSERT(offsetof(JfgHintGameCharacter, weapon_mask) == 0x0A, "JfgHintGameCharacter.weapon_mask mismatch");

/* Zero-cast ABI helpers for mod_objects_1.c. */
static inline void jfgHintMmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

static inline OpaquePtr jfgHintGetTriggerTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod007_hinttextupdate_data_16 as s32 instead of OpaquePtr. */
    return (OpaquePtr)(uintptr_t)(u32)gMod007_hinttextupdate_data_16;
}

static inline void jfgHintSetTriggerTable(u32 *table_ptr) {
    gMod007_hinttextupdate_data_16 = (s32)(uintptr_t)table_ptr;
}

static inline OpaquePtr jfgHintGetLangOffsetTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod007_hinttextupdate_data_17 as s32 instead of OpaquePtr. */
    return (OpaquePtr)(uintptr_t)(u32)gMod007_hinttextupdate_data_17;
}

static inline void jfgHintSetLangOffsetTable(u32 *table_ptr) {
    gMod007_hinttextupdate_data_17 = (s32)(uintptr_t)table_ptr;
}

static inline JfgHintCacheEntry *jfgHintGetCache(void) {
    /* TODO: jfg_overlay_globals.h types gMod007_hinttextupdate_bss_10 as s32 instead of JfgHintCacheEntry[32]. */
    void *raw = &gMod007_hinttextupdate_bss_10;
    return raw;
}

static inline JfgHintStackEntry *jfgHintGetStack(void) {
    /* TODO: jfg_overlay_globals.h types gMod007_hinttextupdate_bss_12 as s32 instead of JfgHintStackEntry[16]. */
    void *raw = &gMod007_hinttextupdate_bss_12;
    return raw;
}

static inline const s32 *jfgHintGetFlagTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod007_hinttextupdate_data_26 as s32 instead of s32[12] ending at data_27. */
    return &gMod007_hinttextupdate_data_26;
}

static inline const JfgHintRuleEntry *jfgHintGetGroupRules(s32 group_index, s32 *out_rule_count) {
    BytePtr cursor = jfgHintGetTriggerTable();
    s32 remaining = group_index;

    while (remaining != 0) {
        void *hdr_raw = cursor;
        const s16 *entry_count = hdr_raw;

        cursor += ((s32)(*entry_count) * (s32)sizeof(JfgHintRuleEntry)) + 2;
        remaining -= 1;
    }

    {
        void *hdr_raw = cursor;
        const s16 *entry_count = hdr_raw;
        void *rules_raw = cursor + 2;

        *out_rule_count = (s32)(*entry_count);
        return rules_raw;
    }
}

static inline JfgHintPlayerObj *jfgHintGetPlayerObj(s32 player_idx) {
    /* TODO: game_api.h types objGetPlayerNo return as s32 instead of OpaquePtr. */
    return (JfgHintPlayerObj *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgHintGameCharacter *jfgHintGetGameCharacter(s8 char_id, s8 slot_id) {
    return mainGetGameCharacter((s32)char_id, (s32)slot_id);
}

static inline JfgHintChoiceMenu *jfgHintGetActiveChoiceMenu(void) {
    return gMod007_hinttextupdate_data_19;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B00_H */
