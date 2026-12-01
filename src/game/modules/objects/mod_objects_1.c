/* Hint text allocation, trigger rule matching, page stack, and choice cache management. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b00.h"

void hinttextFree(void) {
    OpaquePtr trigger_table;
    OpaquePtr lang_table;
    JfgHintCacheEntry *cache;
    s32 idx;

    hinttextFreeObject();

    gMod007_hinttextupdate_data_21 = -1;
    gMod007_hinttextupdate_data_22 = -1;

    trigger_table = jfgHintGetTriggerTable();
    gMod007_hinttextupdate_data_23 = 0;
    gMod007_hinttextupdate_data_25 = 0;
    if (trigger_table != NULL) {
        jfgHintMmFree(trigger_table);
    }

    lang_table = jfgHintGetLangOffsetTable();
    if (lang_table != NULL) {
        jfgHintMmFree(lang_table);
    }

    cache = jfgHintGetCache();
    for (idx = 0; idx < JFG_HINT_CACHE_CAPACITY; idx++) {
        if ((gMod007_hinttextupdate_data_14 != 0) && (cache[idx].data != NULL)) {
            jfgHintMmFree(cache[idx].data);
        }
        cache[idx].data = NULL;
        cache[idx].hint_id = -1;
    }

    gMod007_hinttextupdate_data_14 = 0;
    gMod007_hinttextupdate_data_15 = 0;
    gMod007_hinttextupdate_data_4 = 0;
    gMod007_hinttextupdate_data_5 = 0;
    gMod007_hinttextupdate_data_6 = 0;
    gMod007_hinttextupdate_data_8 = -1;
    gMod007_hinttextupdate_data_9 = -1;
    gMod007_hinttextupdate_data_10 = 0;
    gMod007_hinttextupdate_data_11 = 0;
    gMod007_hinttextupdate_data_12 = 0;
    gMod007_hinttextupdate_data_16 = 0;
    gMod007_hinttextupdate_data_17 = 0;
    gMod007_hinttextupdate_data_18 = NULL;
    gMod007_hinttextupdate_data_19 = NULL;
}

void hinttextStart(s32 hint_group_id, s32 context_flag) {
    u32 lang_rom_file;
    const JfgHintRuleEntry *rule;
    s32 rule_count = 0;
    s32 remaining;

    hinttextFree();
    if ((hint_group_id < 0) || (hint_group_id >= JFG_HINT_GROUP_COUNT)) {
        return;
    }

    gMod007_hinttextupdate_data_23 = context_flag;
    jfgHintSetTriggerTable(piRomLoad(JFG_HINT_ROM_TRIGGERS));

    switch ((s32)frontGetLanguage()) {
    case JFG_HINT_LANG_FRENCH:
        lang_rom_file = JFG_HINT_ROM_OFFSETS_FRENCH;
        break;
    case JFG_HINT_LANG_GERMAN:
        lang_rom_file = JFG_HINT_ROM_OFFSETS_GERMAN;
        break;
    case JFG_HINT_LANG_SPANISH:
        lang_rom_file = JFG_HINT_ROM_OFFSETS_SPANISH;
        break;
    case JFG_HINT_LANG_JAPANESE:
        lang_rom_file = JFG_HINT_ROM_OFFSETS_JAPANESE;
        break;
    default:
        lang_rom_file = JFG_HINT_ROM_OFFSETS_ENGLISH;
        break;
    }
    jfgHintSetLangOffsetTable(piRomLoad(lang_rom_file));

    rule = jfgHintGetGroupRules(hint_group_id, &rule_count);
    for (remaining = rule_count - 1; remaining != 0; remaining--) {
        s32 cond_a_ok = hinttextupdate_step_2((s32)(rule->cond_a & JFG_HINT_COND_ID_MASK));
        s32 cond_b_ok;
        s32 matched;

        if ((rule->cond_a & JFG_HINT_COND_NEGATE_BIT) != 0U) {
            cond_a_ok = (cond_a_ok == 0) ? 1 : 0;
        }

        cond_b_ok = hinttextupdate_step_2((s32)(rule->cond_b & JFG_HINT_COND_ID_MASK));
        if ((rule->cond_b & JFG_HINT_COND_NEGATE_BIT) != 0U) {
            cond_b_ok = (cond_b_ok == 0) ? 1 : 0;
        }

        if (rule->combine_op == JFG_HINT_COMBINE_AND) {
            matched = (cond_a_ok != 0) && (cond_b_ok != 0);
        } else if (rule->combine_op == JFG_HINT_COMBINE_OR) {
            matched = (cond_a_ok != 0) || (cond_b_ok != 0);
        } else {
            matched = (cond_a_ok != 0);
        }

        if (matched != 0) {
            break;
        }
        rule++;
    }

    gMod007_hinttextupdate_data_24 = (s32)rule->next_hint_id;
    gMod007_hinttextupdate_data_25 = (s32)rule->next_mode;
    if (hinttextupdate_step_3((s32)rule->hint_id, JFG_HINT_MODE_GROUP_DEFAULT) != NULL) {
        gMod007_hinttextupdate_data_5 = 1;
    }
    hinttextupdate_step_9();
}

s32 hinttextupdate_step_1(void) {
    const s32 *flag_table = jfgHintGetFlagTable();
    s32 count = 0;
    s32 idx;

    for (idx = 0; idx < JFG_HINT_FLAG_TABLE_COUNT; idx++) {
        if (mainGetGameFlag(flag_table[idx]) != 0) {
            count++;
        }
    }

    return count;
}

s32 hinttextupdate_step_2(s32 cond_id) {
    JfgHintPlayerObj *player_obj = jfgHintGetPlayerObj(0);
    JfgHintPlayerState *player_state;
    JfgHintGameCharacter *char_state;

    if (player_obj == NULL) {
        return 1;
    }

    player_state = player_obj->state_ptr;
    char_state = jfgHintGetGameCharacter(player_state->char_id, player_state->slot_id);

    switch (cond_id) {
    case JFG_HINT_COND_START_CONTEXT:
        return gMod007_hinttextupdate_data_23;
    case JFG_HINT_COND_HAS_PLAYER_CHAR:
        /* TODO: binary passes (char_id, slot_id, 1); game_api.h types mainPlayerHas(s32). */
        return mainPlayerHas((s32)player_state->char_id);
    case JFG_HINT_COND_ANYONE_HAS_ITEM_15:
        return mainAnyoneHas(JFG_HINT_ITEM_15);
    case JFG_HINT_COND_HAS_WEAPON_BIT_20:
        return (s32)(char_state->weapon_mask & JFG_HINT_CHAR_WEAPON_BIT_20);
    case JFG_HINT_COND_FLAG_20:
        return mainGetGameFlag(JFG_HINT_FLAG_20);
    case JFG_HINT_COND_FLAG_59:
        return mainGetGameFlag(JFG_HINT_FLAG_59);
    case JFG_HINT_COND_FLAG_21:
        return mainGetGameFlag(JFG_HINT_FLAG_21);
    case JFG_HINT_COND_FLAG_22:
        return mainGetGameFlag(JFG_HINT_FLAG_22);
    case JFG_HINT_COND_FLAG_23:
        return mainGetGameFlag(JFG_HINT_FLAG_23);
    case JFG_HINT_COND_FLAG_24:
        return mainGetGameFlag(JFG_HINT_FLAG_24);
    case JFG_HINT_COND_FLAGS_NONE:
        return (hinttextupdate_step_1() == 0) ? 1 : 0;
    case JFG_HINT_COND_FLAGS_BELOW_7:
        return (hinttextupdate_step_1() < JFG_HINT_MID_FLAGS_THRESHOLD) ? 1 : 0;
    case JFG_HINT_COND_FLAGS_AT_LEAST_7:
        return (hinttextupdate_step_1() >= JFG_HINT_MID_FLAGS_THRESHOLD) ? 1 : 0;
    case JFG_HINT_COND_FLAGS_ALL_12:
        return (hinttextupdate_step_1() == JFG_HINT_ALL_FLAGS_COMPLETE_COUNT) ? 1 : 0;
    case JFG_HINT_COND_FLAG_58:
        return mainGetGameFlag(JFG_HINT_FLAG_58);
    case JFG_HINT_COND_DISGUISE_NONE:
        return (player_state->disguise_189 == JFG_HINT_DISGUISE_NONE) ? 1 : 0;
    case JFG_HINT_COND_DISGUISE_ACTIVE:
        return (player_state->disguise_189 == JFG_HINT_DISGUISE_ACTIVE) ? 1 : 0;
    case JFG_HINT_COND_ANYONE_HAS_ITEM_16:
        return mainAnyoneHas(JFG_HINT_ITEM_16);
    case JFG_HINT_COND_FLAG_2B:
        return mainGetGameFlag(JFG_HINT_FLAG_2B);
    case JFG_HINT_COND_ANYONE_HAS_ITEM_11:
        return mainAnyoneHas(JFG_HINT_ITEM_11);
    default:
        return 1;
    }
}

OpaquePtr hinttextupdate_step_3(s32 hint_id, s32 mode) {
    OpaquePtr loaded_data = NULL;

    if (gMod007_hinttextupdate_data_6 != 0) {
        gMod007_hinttextupdate_data_8 = hint_id;
        gMod007_hinttextupdate_data_9 = mode;
        return NULL;
    }

    gMod007_hinttextupdate_data_8 = -1;
    gMod007_hinttextupdate_data_9 = -1;

    if (gMod007_hinttextupdate_data_15 >= JFG_HINT_STACK_CAPACITY) {
        return NULL;
    }

    if (mode == JFG_HINT_MODE_LEVEL_CHANGE) {
        gMod007_hinttextupdate_data_22 = hint_id;
        gMod007_hinttextupdate_data_6 = JFG_HINT_MODE_LEVEL_CHANGE;
    } else {
        if (mode == JFG_HINT_MODE_CHOICE_MENU) {
            gMod007_hinttextupdate_data_19 = hinttextupdate_step_6(hint_id, 1);
            loaded_data = NULL;
            if (hinttextupdate_step_5(0) != 0) {
                loaded_data = gMod007_hinttextupdate_data_19;
                gMod007_hinttextupdate_data_13 = JFG_HINT_MODE_CHOICE_MENU;
            }
        } else {
            gMod007_hinttextupdate_data_18 = hinttextupdate_step_6(hint_id, JFG_HINT_MODE_SUB_TEXT);
            gMod007_hinttextupdate_data_10 = 0;
            gMod007_hinttextupdate_data_11 = 0;
            gMod007_hinttextupdate_data_12 = 0;
            gMod007_hinttextupdate_data_13 = mode;
            loaded_data = gMod007_hinttextupdate_data_18;
        }
    }

    if (loaded_data != NULL) {
        JfgHintStackEntry *stack = jfgHintGetStack();
        s32 depth = gMod007_hinttextupdate_data_15;

        stack[depth].hint_id = (s16)hint_id;
        stack[depth].mode = (s16)mode;
        stack[depth].data = loaded_data;
        gMod007_hinttextupdate_data_15 = depth + 1;
    }

    if (runlinkIsModuleLoaded(JFG_HINT_TALK_MODULE_ID) != 0) {
        mrHintsTalk();
    }

    return loaded_data;
}

void hinttextupdate_step_4(void) {
    s32 depth = gMod007_hinttextupdate_data_15;
    s32 new_depth;
    const JfgHintStackEntry *prev;

    if (depth <= 0) {
        return;
    }

    new_depth = depth - 1;
    gMod007_hinttextupdate_data_15 = new_depth;
    if (new_depth <= 0) {
        return;
    }

    hinttextFreeObject();
    prev = &jfgHintGetStack()[gMod007_hinttextupdate_data_15 - 1];
    gMod007_hinttextupdate_data_13 = (s32)prev->mode;

    if (prev->mode != JFG_HINT_MODE_CHOICE_MENU) {
        gMod007_hinttextupdate_data_18 = prev->data;
        gMod007_hinttextupdate_data_10 = 0;
        gMod007_hinttextupdate_data_11 = 0;
        gMod007_hinttextupdate_data_12 = 0;
    } else {
        gMod007_hinttextupdate_data_19 = prev->data;
        if (hinttextupdate_step_5(0) == 0) {
            hinttextupdate_step_4();
        }
    }

    if (runlinkIsModuleLoaded(JFG_HINT_TALK_MODULE_ID) != 0) {
        mrHintsTalk();
    }
}

s32 hinttextupdate_step_5(s32 direction) {
    JfgHintChoiceMenu *menu = jfgHintGetActiveChoiceMenu();
    s32 visible_count = 0;
    s32 idx;
    s32 selected;

    if (menu == NULL) {
        return 0;
    }

    for (idx = 0; idx < (s32)menu->option_count; idx++) {
        if (hinttextupdate_step_13((u32)(s32)menu->options[idx].visibility_cond) != 0) {
            visible_count++;
        }
    }

    if (visible_count == 0) {
        return 0;
    }

    selected = (s32)menu->selected_index;
    if (direction > 0) {
        do {
            selected++;
        } while ((selected < (s32)menu->option_count) &&
                 (hinttextupdate_step_13((u32)(s32)menu->options[selected].visibility_cond) == 0));
    } else if (direction < 0) {
        do {
            selected--;
        } while ((selected >= 0) &&
                 (hinttextupdate_step_13((u32)(s32)menu->options[selected].visibility_cond) == 0));
    } else {
        if (hinttextupdate_step_13((u32)(s32)menu->options[selected].visibility_cond) == 0) {
            do {
                selected--;
            } while ((selected >= 0) &&
                     (hinttextupdate_step_13((u32)(s32)menu->options[selected].visibility_cond) == 0));

            if (selected < 0) {
                selected = (s32)menu->selected_index;
                do {
                    selected++;
                } while ((selected < (s32)menu->option_count) &&
                         (hinttextupdate_step_13((u32)(s32)menu->options[selected].visibility_cond) == 0));
            }
        }
    }

    if ((selected >= 0) && (selected < (s32)menu->option_count)) {
        menu->selected_index = (s16)selected;
    }

    return visible_count;
}

OpaquePtr hinttextupdate_step_6(s32 hint_id, s32 is_choice_menu) {
    JfgHintCacheEntry *cache = jfgHintGetCache();
    s32 idx;
    s32 free_slot = 0;
    s32 lang_rom_file;
    OpaquePtr loaded;

    for (idx = 0; idx < JFG_HINT_CACHE_CAPACITY; idx++) {
        if ((cache[idx].data != NULL) && (cache[idx].hint_id == hint_id)) {
            return cache[idx].data;
        }
    }

    while ((free_slot < JFG_HINT_CACHE_CAPACITY) && (cache[free_slot].data != NULL)) {
        free_slot++;
    }
    if (free_slot >= JFG_HINT_CACHE_CAPACITY) {
        return NULL;
    }

    switch ((s32)frontGetLanguage()) {
    case JFG_HINT_LANG_FRENCH:
        lang_rom_file = JFG_HINT_ROM_TEXT_FRENCH;
        break;
    case JFG_HINT_LANG_GERMAN:
        lang_rom_file = JFG_HINT_ROM_TEXT_GERMAN;
        break;
    case JFG_HINT_LANG_JAPANESE:
        lang_rom_file = JFG_HINT_ROM_TEXT_JAPANESE;
        break;
    default:
        lang_rom_file = JFG_HINT_ROM_TEXT_ENGLISH;
        break;
    }

    if (is_choice_menu == 1) {
        loaded = hinttextupdate_step_8(hint_id, lang_rom_file);
    } else {
        loaded = hinttextupdate_step_7(hint_id, lang_rom_file);
    }

    cache[free_slot].data = loaded;
    if (loaded != NULL) {
        cache[free_slot].hint_id = hint_id;
        gMod007_hinttextupdate_data_14 += 1;
    }

    return loaded;
}
