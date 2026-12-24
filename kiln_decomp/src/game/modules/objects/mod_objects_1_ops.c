/* Hint text ROM chunk loaders, state queries, joypad input handling, and choice visibility checks. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b17.h"

OpaquePtr hinttextupdate_step_7(s32 hint_id, s32 rom_section) {
    const s32 *offsets = jfgHintGetLangOffsetTable();
    s32 start_offset = offsets[hint_id];
    s32 size = offsets[hint_id + 1] - start_offset;
    BytePtr buf = mmAlloc(size, JFG_HINT_ALLOC_TAG);
    BytePtr cursor;
    u8 op;

    if (buf == NULL) {
        return NULL;
    }

    jfgHintRomLoadSection(rom_section, buf, start_offset, size);
    cursor = buf;
    op = *cursor;

    while (op != JFG_HINT_OP_END) {
        switch (op) {
        case JFG_HINT_OP_NEWLINE:
            cursor += 4;
            op = *cursor;
            break;
        case JFG_HINT_OP_CENTER:
        case JFG_HINT_OP_TEXT:
        case JFG_HINT_OP_RIGHT:
        case JFG_HINT_OP_BULLET:
            jfgHintRelocateTextCmd(cursor, buf, op);
            cursor += 4;
            op = *cursor;
            break;
        case JFG_HINT_OP_COLOR:
        case JFG_HINT_OP_BG_COLOR:
            cursor += 8;
            op = *cursor;
            break;
        default:
            return buf;
        }
    }

    return buf;
}

OpaquePtr hinttextupdate_step_8(s32 hint_id, s32 rom_section) {
    const s32 *offsets = jfgHintGetLangOffsetTable();
    s32 start_offset = offsets[hint_id];
    s32 size = offsets[hint_id + 1] - start_offset;
    BytePtr buf = mmAlloc(size, JFG_HINT_ALLOC_TAG);
    JfgHintMenu *menu;
    s32 idx;

    if (buf == NULL) {
        return NULL;
    }

    jfgHintRomLoadSection(rom_section, buf, start_offset, size);
    menu = (OpaquePtr)buf;
    for (idx = 0; idx < (s32)menu->option_count; idx++) {
        jfgHintRelocateMenuText(&menu->options[idx], buf);
    }

    return menu;
}

void hinttextStop(void) {
    gMod007_hinttextupdate_data_5 = 0;
    gMod007_hinttextupdate_data_7 = 0;
}

s32 hinttextActive(void) {
    return gMod007_hinttextupdate_data_5;
}

s32 hinttextActiveMagic(void) {
    return gMod007_hinttextupdate_data_6;
}

void hinttextStopMagic(void) {
    s32 queued_hint = gMod007_hinttextupdate_data_8;

    gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_NONE;
    if (queued_hint != -1) {
        hinttextupdate_step_3(queued_hint, gMod007_hinttextupdate_data_9);
    }
}

s32 hinttextTriedToEnd(void) {
    return gMod007_hinttextupdate_data_7;
}

void hinttextupdate_step_9(void) {
    gMod007_hinttextupdate_bss_8 = 0;
    gMod007_hinttextupdate_bss_9 = 0;
    gMod007_hinttextupdate_data_7 = 0;
}

void hinttextupdate_step_10(s32 delta_ticks) {
    s32 pressed = joyGetPressed(0);
    s32 stick_x = joyGetStickX(0);
    s32 stick_y = joyGetStickY(0);

    gMod007_hinttextupdate_bss_1 = pressed & JFG_HINT_BTN_A;
    gMod007_hinttextupdate_bss_2 = pressed & JFG_HINT_BTN_B;
    gMod007_hinttextupdate_bss_3 = pressed & JFG_HINT_BTN_START;
    gMod007_hinttextupdate_bss_4 = 0;
    gMod007_hinttextupdate_bss_5 = 0;
    gMod007_hinttextupdate_bss_6 = 0;
    gMod007_hinttextupdate_bss_7 = 0;

    if ((stick_y >= JFG_HINT_STICK_NEG_THRESHOLD) && (stick_y < JFG_HINT_STICK_THRESHOLD)) {
        gMod007_hinttextupdate_bss_9 = 0;
    } else if (stick_y >= JFG_HINT_STICK_THRESHOLD) {
        if (gMod007_hinttextupdate_bss_9 > 0) {
            gMod007_hinttextupdate_bss_9 -= delta_ticks;
            if (gMod007_hinttextupdate_bss_9 <= 0) {
                gMod007_hinttextupdate_bss_9 = JFG_HINT_REPEAT_NEXT;
                gMod007_hinttextupdate_bss_4 = 1;
            }
        } else {
            gMod007_hinttextupdate_bss_9 = JFG_HINT_REPEAT_INITIAL;
            gMod007_hinttextupdate_bss_4 = 1;
        }
    } else {
        if (gMod007_hinttextupdate_bss_9 < 0) {
            gMod007_hinttextupdate_bss_9 += delta_ticks;
            if (gMod007_hinttextupdate_bss_9 >= 0) {
                gMod007_hinttextupdate_bss_9 = -JFG_HINT_REPEAT_NEXT;
                gMod007_hinttextupdate_bss_5 = 1;
            }
        } else {
            gMod007_hinttextupdate_bss_9 = -JFG_HINT_REPEAT_INITIAL;
            gMod007_hinttextupdate_bss_5 = 1;
        }
    }

    if (stick_x >= JFG_HINT_STICK_THRESHOLD) {
        if (gMod007_hinttextupdate_bss_8 > 0) {
            gMod007_hinttextupdate_bss_8 -= delta_ticks;
            if (gMod007_hinttextupdate_bss_8 <= 0) {
                gMod007_hinttextupdate_bss_8 = JFG_HINT_REPEAT_NEXT;
                gMod007_hinttextupdate_bss_7 = 1;
            }
        } else {
            gMod007_hinttextupdate_bss_8 = JFG_HINT_REPEAT_INITIAL;
            gMod007_hinttextupdate_bss_7 = 1;
        }
    } else if (stick_x < JFG_HINT_STICK_NEG_THRESHOLD) {
        if (gMod007_hinttextupdate_bss_8 < 0) {
            gMod007_hinttextupdate_bss_8 += delta_ticks;
            if (gMod007_hinttextupdate_bss_8 <= 0) {
                gMod007_hinttextupdate_bss_8 = -JFG_HINT_REPEAT_NEXT;
                gMod007_hinttextupdate_bss_6 = 1;
            }
        } else {
            gMod007_hinttextupdate_bss_8 = -JFG_HINT_REPEAT_INITIAL;
            gMod007_hinttextupdate_bss_6 = 1;
        }
    }
}

void hinttextupdate_step_11(s32 delta_ticks) {
    s32 max_lines = (JFG_HINT_BOX_H / fontYSpacing(JFG_HINT_FONT_ID)) - 1;
    s32 scroll_step = gMod007_hinttextupdate_data_10;

    (void)delta_ticks;

    if (scroll_step != 0) {
        if (scroll_step < 0) {
            gMod007_hinttextupdate_data_10 = scroll_step + 1;
            gMod007_hinttextupdate_data_11 -= 1;
        } else {
            gMod007_hinttextupdate_data_10 = scroll_step - 1;
            gMod007_hinttextupdate_data_11 += 1;
        }
    } else if ((gMod007_hinttextupdate_data_12 != 0) && (gMod007_hinttextupdate_bss_1 != 0)) {
        gMod007_hinttextupdate_data_10 = max_lines;
        if (runlinkIsModuleLoaded(JFG_HINT_TALK_MODULE_ID) != 0) {
            mrHintsTalk();
        }
    } else if ((gMod007_hinttextupdate_data_11 >= max_lines) && (gMod007_hinttextupdate_bss_2 != 0)) {
        gMod007_hinttextupdate_data_10 = -max_lines;
        if (runlinkIsModuleLoaded(JFG_HINT_TALK_MODULE_ID) != 0) {
            mrHintsTalk();
        }
    }

    if ((gMod007_hinttextupdate_data_12 == 0) && (gMod007_hinttextupdate_bss_1 != 0)) {
        s32 mode = gMod007_hinttextupdate_data_13;

        if ((mode == JFG_HINT_MODE_SUB_TEXT) && (gMod007_hinttextupdate_data_15 >= 2)) {
            hinttextupdate_step_4();
        } else if ((mode == JFG_HINT_MODE_GROUP_DEFAULT) && (gMod007_hinttextupdate_data_25 != 0)) {
            hinttextupdate_step_3(gMod007_hinttextupdate_data_24, gMod007_hinttextupdate_data_25);
        } else {
            gMod007_hinttextupdate_data_7 = 1;
        }
    } else if ((gMod007_hinttextupdate_bss_2 != 0) && (gMod007_hinttextupdate_data_15 >= 2)) {
        hinttextupdate_step_4();
    }
}

void hinttextupdate_step_12(s32 delta_ticks) {
    JfgHintMenu *menu;

    (void)delta_ticks;

    if (gMod007_hinttextupdate_bss_2 != 0) {
        hinttextupdate_step_4();
    } else if (gMod007_hinttextupdate_bss_1 != 0) {
        hinttextupdate_step_15();
    } else {
        menu = jfgHintGetActiveMenu();
        if ((gMod007_hinttextupdate_bss_4 != 0) && (menu->selected_index > 0)) {
            hinttextupdate_step_5(-1);
        } else if ((gMod007_hinttextupdate_bss_5 != 0) &&
                   (menu->selected_index < (menu->option_count - 1))) {
            hinttextupdate_step_5(1);
        }
    }
}

s32 hinttextupdate_step_13(u32 cond_id) {
    Wave8ModsObjectsJfgHintPlayerObj *player_obj = jfgHintGetPlayerObj(0);
    Wave8ModsObjectsJfgHintPlayerState *player_state = NULL;
    JfgHintCharStats *char_stats = NULL;

    if (player_obj != NULL) {
        player_state = player_obj->state_ptr;
        if (player_state != NULL) {
            char_stats = jfgHintGetGameCharacter(player_state->char_id, player_state->slot_id);
        }
    }

    switch (cond_id) {
    case JFG_HINT_VIS_MISSING_PLAYER_CHAR:
        return jfgHintPlayerHas(player_state, 1) == 0;
    case JFG_HINT_VIS_MISSING_ITEM_10_AND_11:
        return (mainAnyoneHas(0x10) == 0) && (mainAnyoneHas(0x11) == 0);
    case JFG_HINT_VIS_MISSING_ITEM_11:
        return mainAnyoneHas(0x11) == 0;
    case JFG_HINT_VIS_MISSING_WEAPON_BIT_20:
        return (char_stats->weapon_mask & 0x20U) == 0U;
    case JFG_HINT_VIS_MISSING_ITEM_15:
        return mainAnyoneHas(0x15) == 0;
    case JFG_HINT_VIS_FLAG_20_CLEAR:
        return mainGetGameFlag(0x20) == 0;
    case JFG_HINT_VIS_FLAG_21_CLEAR:
        return mainGetGameFlag(0x21) == 0;
    case JFG_HINT_VIS_FLAG_21_SET:
        return mainGetGameFlag(0x21);
    case JFG_HINT_VIS_FLAG_22_CLEAR:
        return mainGetGameFlag(0x22) == 0;
    case JFG_HINT_VIS_FLAG_22_SET:
        return mainGetGameFlag(0x22);
    case JFG_HINT_VIS_FLAG_23_CLEAR:
        return mainGetGameFlag(0x23) == 0;
    case JFG_HINT_VIS_FLAG_23_SET:
        return mainGetGameFlag(0x23);
    case JFG_HINT_VIS_FLAG_24_CLEAR:
        return mainGetGameFlag(0x24) == 0;
    case JFG_HINT_VIS_MISSING_ITEM_16:
        return mainAnyoneHas(0x16) == 0;
    case JFG_HINT_VIS_TUNE_NOT_3C:
        return amTuneGetSeqNo() != 0x3CU;
    case JFG_HINT_VIS_TUNE_NOT_3D:
        return amTuneGetSeqNo() != 0x3DU;
    case JFG_HINT_VIS_TUNE_NOT_3E:
        return amTuneGetSeqNo() != 0x3EU;
    case JFG_HINT_VIS_TUNE_NOT_41:
        return amTuneGetSeqNo() != 0x41U;
    case JFG_HINT_VIS_FLAG_2B_SET:
        return mainGetGameFlag(0x2B);
    case JFG_HINT_VIS_FLAG_2B_CLEAR:
        return mainGetGameFlag(0x2B) == 0;
    default:
        return 1;
    }
}
