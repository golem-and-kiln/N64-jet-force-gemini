/* Hint text choice condition checks, action execution, main update loop, and UI box rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b17.h"

s32 hinttextupdate_step_14(u32 cond_id) {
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
    case JFG_HINT_REQ_ITEM_0:
        return jfgHintPlayerHas(player_state, 0);
    case JFG_HINT_REQ_ITEM_10:
        return jfgHintPlayerHas(player_state, 0x10);
    case JFG_HINT_REQ_FLAGS_2C_2D_2E:
        return (mainGetGameFlag(0x2C) != 0) &&
               (mainGetGameFlag(0x2D) != 0) &&
               (mainGetGameFlag(0x2E) != 0);
    case JFG_HINT_REQ_ITEM_14:
        return jfgHintPlayerHas(player_state, 0x14);
    case JFG_HINT_REQ_TOKENS_5:
        return char_stats->tokens >= 5;
    case JFG_HINT_REQ_TOKENS_10:
        return char_stats->tokens >= 10;
    case JFG_HINT_REQ_ITEMS_17_18_19:
        return (jfgHintPlayerHas(player_state, 0x17) != 0) &&
               (jfgHintPlayerHas(player_state, 0x18) != 0) &&
               (jfgHintPlayerHas(player_state, 0x19) != 0);
    case JFG_HINT_REQ_ITEM_1A:
        return jfgHintPlayerHas(player_state, 0x1A);
    default:
        return 1;
    }
}

void hinttextupdate_step_15(void) {
    JfgHintMenu *menu = jfgHintGetActiveMenu();
    const JfgHintMenuOption *opt;

    if (menu == NULL) {
        return;
    }

    opt = &menu->options[menu->selected_index];
    if (hinttextupdate_step_14((u32)(s32)opt->req_cond) != 0) {
        s32 action = (s32)opt->action_code;
        s32 action_kind = action & JFG_HINT_ACT_KIND_MASK;
        s32 action_arg = action & JFG_HINT_ACT_ARG_MASK;

        switch (action_kind) {
        case JFG_HINT_ACT_KIND_SPECIAL:
            hinttextupdate_step_16((u32)action);
            break;
        case JFG_HINT_ACT_KIND_SUB_TEXT:
            hinttextupdate_step_3(action_arg, JFG_HINT_MODE_SUB_TEXT);
            break;
        case JFG_HINT_ACT_KIND_CHOICE_MENU:
            hinttextupdate_step_3(action_arg, JFG_HINT_MODE_CHOICE_MENU);
            break;
        case JFG_HINT_ACT_KIND_CHANGE_LEVEL:
            gMod007_hinttextupdate_data_22 = action_arg;
            gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_CHANGE_LEVEL;
            break;
        case JFG_HINT_ACT_KIND_BACK:
            hinttextupdate_step_4();
            break;
        default:
            gMod007_hinttextupdate_data_5 = 0;
            break;
        }

        if (opt->pass_hint_id != -1) {
            hinttextupdate_step_3((s32)opt->pass_hint_id, JFG_HINT_MODE_SUB_TEXT);
        }
    } else if (opt->fail_hint_id != -1) {
        hinttextupdate_step_3((s32)opt->fail_hint_id, JFG_HINT_MODE_SUB_TEXT);
    }
}

void hinttextupdate_step_16(u32 action_id) {
    Wave8ModsObjectsJfgHintPlayerObj *player_obj = jfgHintGetPlayerObj(0);
    Wave8ModsObjectsJfgHintPlayerState *player_state = NULL;
    JfgHintCharStats *char_stats = NULL;
    const JfgHintWeaponDef *weapon_def;
    s32 slot;

    if (player_obj != NULL) {
        player_state = player_obj->state_ptr;
        if (player_state != NULL) {
            char_stats = jfgHintGetGameCharacter(player_state->char_id, player_state->slot_id);
        }
    }

    switch (action_id) {
    case 0:
        jfgHintPlayerCollected(player_state, 0x01);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x17D;
        return;
    case 1:
        jfgHintPlayerCollected(player_state, 0x10);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x18A;
        return;
    case 2:
        jfgHintPlayerCollected(player_state, 0x11);
        jfgHintPlayerDropped(player_state, 0x10);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x185;
        return;
    case 3:
    case 4:
        if (action_id == 4U) {
            jfgHintPlayerDropped(player_state, 0x17);
            jfgHintPlayerDropped(player_state, 0x18);
            jfgHintPlayerDropped(player_state, 0x19);
        }
        weapon_def = jfgHintGetWeaponDef(5);
        char_stats->weapon_mask |= 0x20U;
        char_stats->weapon_count += 1;
        char_stats->max_ammo[5] = (u16)weapon_def->max_ammo;
        char_stats->ammo[5] = (u16)weapon_def->start_ammo;
        char_stats->special_ammo_type = weapon_def->ammo_type;
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x271;
        return;
    case 5:
        jfgHintPlayerCollected(player_state, 0x15);
        jfgHintPlayerDropped(player_state, 0x14);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x27D;
        return;
    case 6:
        char_stats->max_health = (s16)((char_stats->health_upgrades * 5) + 4);
        player_obj->hud_ptr->health_display = (s16)(char_stats->max_health << 8);
        char_stats->tokens -= 5;
        return;
    case 7:
        for (slot = 0; slot < 16; slot++) {
            if ((char_stats->weapon_mask & (1U << slot)) != 0U) {
                char_stats->ammo[slot] = char_stats->max_ammo[slot];
            }
        }
        char_stats->tokens -= 10;
        return;
    case 8:
        mainSetGameFlag(0x20, 1);
        jfgHintPlayerDropped(player_state, 0x1A);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x2E6;
        return;
    case 9:
        mainSetGameFlag(0x21, 1);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x2E8;
        return;
    case 10:
        mainSetGameFlag(0x22, 1);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x2E9;
        return;
    case 11:
        mainSetGameFlag(0x23, 1);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x2EA;
        return;
    case 12:
        mainSetGameFlag(0x24, 1);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x2EB;
        return;
    case 13:
        jfgHintPlayerCollected(player_state, 0x16);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x2C1;
        return;
    case 14:
        amTuneStop();
        amTunePlay(0x3CU);
        return;
    case 15:
        amTuneStop();
        amTunePlay(0x3DU);
        return;
    case 16:
        amTuneStop();
        amTunePlay(0x3EU);
        return;
    case 17:
        amTuneStop();
        amTunePlay(0x41U);
        return;
    case 18:
        mainSetGameFlag(0x2B, 1);
        gMod007_hinttextupdate_data_6 = JFG_HINT_MAGIC_LOAD_OBJ;
        gMod007_hinttextupdate_data_21 = 0x6C;
        return;
    default:
        hinttextupdate_step_4();
        return;
    }
}

void hinttextUpdate(s32 dl_ctx, s32 delta_ticks) {
    hinttextupdate_step_10(delta_ticks);

    if ((gMod007_hinttextupdate_data_5 != 0) &&
        (gMod007_hinttextupdate_data_6 == JFG_HINT_MAGIC_NONE)) {
        if ((gMod007_hinttextupdate_data_13 != JFG_HINT_MODE_CHOICE_MENU) &&
            (gMod007_hinttextupdate_data_18 != NULL)) {
            hinttextupdate_step_11(delta_ticks);
        } else if (gMod007_hinttextupdate_data_19 != NULL) {
            hinttextupdate_step_12(delta_ticks);
        }

        gMod007_hinttextupdate_data_4 += delta_ticks * JFG_HINT_FADE_STEP;
        if (gMod007_hinttextupdate_data_4 >= (JFG_HINT_FADE_MAX + 1)) {
            gMod007_hinttextupdate_data_4 = JFG_HINT_FADE_MAX;
        }
    } else if (gMod007_hinttextupdate_data_4 > 0) {
        gMod007_hinttextupdate_data_4 -= delta_ticks * JFG_HINT_FADE_STEP;
        if (gMod007_hinttextupdate_data_4 <= 0) {
            if (gMod007_hinttextupdate_data_6 == JFG_HINT_MAGIC_NONE) {
                hinttextFree();
            } else {
                gMod007_hinttextupdate_data_4 = 0;
            }
        }
    }

    fontSetButtonMode(1);
    if (gMod007_hinttextupdate_data_4 != 0) {
        if (gMod007_hinttextupdate_data_13 != JFG_HINT_MODE_CHOICE_MENU) {
            hinttextupdate_step_18(dl_ctx);
        } else {
            hinttextupdate_step_19(dl_ctx);
        }
    }
    fontSetButtonMode(0);
}

void hinttextupdate_step_17(s32 dl_ctx, BytePtr rect_defs_raw, s32 base_x, s32 base_y,
                            s32 extra_x, s32 extra_y, s32 alpha) {
    JfgHintRect rects[JFG_HINT_MAX_RECTS];
    OpaquePtr raw_defs = rect_defs_raw;
    const JfgHintRectDef *def = raw_defs;
    s32 count = 0;

    while ((def->add_extra_x0 >= 0) && (count < JFG_HINT_MAX_RECTS)) {
        JfgHintRect *dst = &rects[count];

        dst->x0 = (s16)((s32)def->x0 + base_x);
        if (def->add_extra_x0 != 0) {
            dst->x0 += (s16)extra_x;
        }

        dst->y0 = (s16)((s32)def->y0 + base_y);
        if (def->add_extra_y0 != 0) {
            dst->y0 += (s16)extra_y;
        }

        dst->x1 = (s16)((s32)def->x1 + base_x);
        if (def->add_extra_x1 != 0) {
            dst->x1 += (s16)extra_x;
        }

        dst->y1 = (s16)((s32)def->y1 + base_y);
        if (def->add_extra_y1 != 0) {
            dst->y1 += (s16)extra_y;
        }

        dst->color = (u32)(((s32)def->color_scale * alpha) >> 7);
        count += 1;
        def += 1;
    }

    jfgHintDrawRectangles(dl_ctx, count, rects);
}

void hinttextupdate_step_18(s32 dl_ctx) {
    s32 fade = gMod007_hinttextupdate_data_4;
    s32 has_more;
    s32 mode;

    hinttextupdate_step_17(
        dl_ctx,
        jfgHintGetBoxRectDefs(),
        JFG_HINT_BOX_X,
        JFG_HINT_BOX_Y,
        JFG_HINT_BOX_W,
        JFG_HINT_BOX_H,
        (fade * 0xA0) >> 8
    );

    has_more = hinttextupdate_step_20(
        dl_ctx,
        gMod007_hinttextupdate_data_18,
        gMod007_hinttextupdate_data_11
    );
    gMod007_hinttextupdate_data_12 = has_more;

    fontBackground(0, 0, 0, 0);
    jfgHintSetFontColour(0xFFU, 0xC0U, 0x00U, 0xFFU, (gMod007_hinttextupdate_data_4 * 0xFF) >> 8);

    if (gMod007_hinttextupdate_data_11 != 0) {
        jfgHintPrintXY(
            dl_ctx,
            JFG_HINT_ARROW_X,
            JFG_HINT_UP_ARROW_Y,
            &gMod007_hinttextupdate_data_28,
            0x0C
        );
    }

    mode = gMod007_hinttextupdate_data_13;
    if ((has_more != 0) ||
        ((mode == JFG_HINT_MODE_SUB_TEXT) && (gMod007_hinttextupdate_data_15 >= 2)) ||
        ((mode == JFG_HINT_MODE_GROUP_DEFAULT) && (gMod007_hinttextupdate_data_25 != 0))) {
        jfgHintPrintXY(
            dl_ctx,
            JFG_HINT_ARROW_X,
            JFG_HINT_DOWN_ARROW_Y,
            &gMod007_hinttextupdate_data_29,
            0x0C
        );
    }
}

void hinttextupdate_step_19(s32 dl_ctx) {
    JfgHintMenu *menu = jfgHintGetActiveMenu();
    s32 y_spacing;
    s32 remaining_lines;
    s32 fade_alpha;
    s32 cursor_y;
    s32 option_idx = 0;
    BytePtr line_tail = NULL;

    hinttextupdate_step_17(
        dl_ctx,
        jfgHintGetBoxRectDefs(),
        JFG_HINT_BOX_X,
        JFG_HINT_BOX_Y,
        JFG_HINT_BOX_W,
        JFG_HINT_BOX_H,
        (gMod007_hinttextupdate_data_4 * 0xA0) >> 8
    );

    y_spacing = fontYSpacing(JFG_HINT_FONT_ID);
    remaining_lines = (JFG_HINT_BOX_H / y_spacing) - 1;
    fontUseFont(JFG_HINT_FONT_ID);
    fontBackground(0, 0, 0, 0);
    fade_alpha = (gMod007_hinttextupdate_data_4 * 0xFF) >> 8;
    cursor_y = ((JFG_HINT_BOX_H - (remaining_lines * y_spacing)) >> 1) + JFG_HINT_BOX_Y;

    while ((option_idx < (s32)menu->option_count) && (remaining_lines > 0)) {
        const JfgHintMenuOption *opt = &menu->options[option_idx];
        BytePtr text_ptr;
        s32 cursor_x = JFG_HINT_TEXT_LEFT_X;
        s32 first_line = 1;

        if (option_idx == (s32)menu->selected_index) {
            jfgHintSetFontColour(0xFFU, 0xFFU, 0xFFU, 0xFFU, fade_alpha);
        } else {
            jfgHintSetFontColour(0x00U, 0xC0U, 0xC0U, 0xFFU, fade_alpha);
        }

        text_ptr = opt->text;
        if (hinttextupdate_step_13((u32)(s32)opt->visibility_cond) == 0) {
            text_ptr = NULL;
        }

        while ((text_ptr != NULL) && (remaining_lines > 0)) {
            BytePtr line_start = NULL;

            text_ptr = fontGetLine(JFG_HINT_FONT_ID, text_ptr, JFG_HINT_TEXT_WRAP_W, &line_start);
            if (text_ptr != NULL) {
                u8 saved_ch = *text_ptr;

                *text_ptr = '\0';
                jfgHintPrintXY(dl_ctx, cursor_x, cursor_y, line_start, 0);
                *text_ptr = saved_ch;

                cursor_y += y_spacing;
                if (first_line != 0) {
                    cursor_x += JFG_HINT_LINE_INDENT_X;
                    first_line = 0;
                }
                remaining_lines -= 1;
            }
        }

        line_tail = text_ptr;
        option_idx += 1;
    }

    fontBackground(0, 0, 0, 0);
    jfgHintSetFontColour(0xFFU, 0xC0U, 0x00U, 0xFFU, fade_alpha);
    if ((option_idx < (s32)menu->option_count) || (line_tail != NULL)) {
        jfgHintPrintXY(
            dl_ctx,
            JFG_HINT_ARROW_X,
            JFG_HINT_DOWN_ARROW_Y,
            &gMod007_hinttextupdate_data_30,
            0x0C
        );
    }
}
