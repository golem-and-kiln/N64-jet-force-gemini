/* Jet Force Gemini save-file select, copy/erase menus, and 3D name-entry keyboard screen. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b15.h"

static void jfgKbStepCamYaw(s16 target_yaw, s8 delta_ticks) {
    s16 *cam_yaw = jfgKbCamYawPtr();
    s32 tick;

    for (tick = 0; tick < (s32)delta_ticks; tick++) {
        s32 cur = (s32)(*cam_yaw);
        *cam_yaw = (s16)(cur + (((s32)target_yaw - cur) >> 4));
    }
}

static void jfgKbStepPitchOffset(f32 target_pitch, s8 delta_ticks) {
    f32 *pitch_offset = jfgKbCamPitchOffsetPtr();
    s32 tick;

    for (tick = 0; tick < (s32)delta_ticks; tick++) {
        f32 cur = *pitch_offset;
        *pitch_offset = cur + ((target_pitch - cur) * JFG_KB_PITCH_LERP_RATE);
    }
}

static void jfgKbBumpTextAlpha(s8 delta_ticks) {
    s16 *text_alpha = jfgKbTextAlphaPtr();
    s16 updated = (s16)(*text_alpha + ((s32)delta_ticks * 4));

    if (updated >= 0x100) {
        updated = 0xFF;
    }
    *text_alpha = updated;
}

static void jfgKbAdvanceOptionEmpty(s8 dir) {
    JfgKbSaveSlot *slots = jfgKbSaveSlots();
    s8 *option_idx = jfgKbOptionIdxPtr();
    s8 idx = *option_idx;

    do {
        idx = (s8)(idx + dir);
        if (idx >= JFG_KB_SLOT_COUNT) {
            idx = 0;
        } else if (idx < 0) {
            idx = (s8)(JFG_KB_SLOT_COUNT - 1);
        }
    } while (slots[idx].char_or_active != -1);

    *option_idx = idx;
}

static void jfgKbUpdateActionMenu(
    s8 delta_ticks,
    s32 joy_port,
    s32 empty_count,
    s32 stick_left,
    s32 stick_right,
    s32 *play_move_sfx
) {
    JfgKbSaveSlot *slots = jfgKbSaveSlots();
    JfgKbIconEntry *icons = jfgKbIcons();
    s8 *slot_idx = jfgKbSlotIdxPtr();
    s8 *option_idx = jfgKbOptionIdxPtr();
    s8 *copy_src_slot = jfgKbCopySrcSlotPtr();
    u8 *menu_state = jfgKbMenuStatePtr();
    s8 *confirm_yes = jfgKbConfirmYesPtr();
    char text_buf[64];
    s32 coop_unlocked;
    u16 pressed;

    jfgKbStepCamYaw((s16)JFG_KB_YAW_SLOTS_TARGET, delta_ticks);
    if (*jfgKbCamYawPtr() < (JFG_KB_YAW_GRID_LIMIT + 1)) {
        return;
    }

    jfgKbStepPitchOffset(JFG_KB_PITCH_UP, delta_ticks);
    jfgKbBumpTextAlpha(delta_ticks);

    icons[0].tex_id = JFG_KB_ICON_TEX_PLAY;
    icons[0].enabled = 1;
    icons[1].tex_id = JFG_KB_ICON_TEX_COPY;
    icons[1].enabled = (empty_count == 0) ? 0 : 1;
    icons[2].tex_id = JFG_KB_ICON_TEX_ERASE;
    icons[2].enabled = 1;
    icons[3].tex_id = -1;
    icons[4].tex_id = -1;
    icons[5].tex_id = -1;

    if ((mainGetGameFlagGamePtr(&slots[*slot_idx], 3) != 0) && (numberOfJoypads >= 2)) {
        icons[3].tex_id = JFG_KB_ICON_TEX_COOP;
        icons[3].enabled = 1;
    }

    coop_unlocked = (mainGetGameFlagGamePtr(&slots[*slot_idx], 3) != 0) && (gMainExtData_161 != 0U);
    if (coop_unlocked != 0) {
        if (stick_right != 0) {
            s8 cur = *option_idx;

            switch ((JfgKeyboardActionOpt)cur) {
            case JFG_KB_OPT_PLAY:
                *option_idx = JFG_KB_OPT_COOP;
                break;
            case JFG_KB_OPT_COOP:
                *option_idx = JFG_KB_OPT_COPY;
                break;
            default:
                cur = (s8)(cur + 1);
                if (cur >= 3) {
                    cur = JFG_KB_OPT_PLAY;
                }
                *option_idx = cur;
                break;
            }
            if ((*option_idx == JFG_KB_OPT_COPY) && (empty_count == 0)) {
                *option_idx = JFG_KB_OPT_ERASE;
            }
            *play_move_sfx = 1;
        }
        if (stick_left != 0) {
            s8 cur = *option_idx;

            *play_move_sfx = 1;
            switch ((JfgKeyboardActionOpt)cur) {
            case JFG_KB_OPT_PLAY:
                *option_idx = JFG_KB_OPT_ERASE;
                break;
            case JFG_KB_OPT_COPY:
                *option_idx = JFG_KB_OPT_COOP;
                break;
            case JFG_KB_OPT_ERASE:
                *option_idx = (empty_count == 0) ? JFG_KB_OPT_COOP : JFG_KB_OPT_COPY;
                break;
            case JFG_KB_OPT_COOP:
                *option_idx = JFG_KB_OPT_PLAY;
                break;
            default:
                break;
            }
        }
    } else {
        if (*option_idx == JFG_KB_OPT_COOP) {
            *option_idx = JFG_KB_OPT_PLAY;
        }
        if (stick_right != 0) {
            s8 next = (s8)(*option_idx + 1);

            if (next >= 3) {
                next = JFG_KB_OPT_PLAY;
            }
            if ((next == JFG_KB_OPT_COPY) && (empty_count == 0)) {
                next = JFG_KB_OPT_ERASE;
            }
            *option_idx = next;
            *play_move_sfx = 1;
        }
        if (stick_left != 0) {
            s8 prev = (s8)(*option_idx - 1);

            if (prev < 0) {
                prev = JFG_KB_OPT_ERASE;
            }
            if ((prev == JFG_KB_OPT_COPY) && (empty_count == 0)) {
                prev = JFG_KB_OPT_PLAY;
            }
            *option_idx = prev;
            *play_move_sfx = 1;
        }
    }

    switch ((JfgKeyboardActionOpt)(*option_idx)) {
    case JFG_KB_OPT_PLAY:
        jfgKbFormatStrTwoS32(
            text_buf,
            &gMod042_frontkeyboardgettiltlist_data_12,
            jfgMenu7FrontTextWord(JFG_KB_TEXT_PLAY),
            (s32)*slot_idx + 1
        );
        break;
    case JFG_KB_OPT_COPY:
        jfgKbFormatStrTwoS32(
            text_buf,
            &gMod042_frontkeyboardgettiltlist_data_13,
            jfgMenu7FrontTextWord(JFG_KB_TEXT_COPY),
            (s32)*slot_idx + 1
        );
        break;
    case JFG_KB_OPT_ERASE:
        jfgKbFormatStrTwoS32(
            text_buf,
            &gMod042_frontkeyboardgettiltlist_data_14,
            jfgMenu7FrontTextWord(JFG_KB_TEXT_ERASE),
            (s32)*slot_idx + 1
        );
        break;
    case JFG_KB_OPT_COOP:
        jfgKbFormatStrTwoS32(
            text_buf,
            &gMod042_frontkeyboardgettiltlist_data_15,
            jfgMenu7FrontTextWord(JFG_KB_TEXT_COOP),
            (s32)*slot_idx + 1
        );
        break;
    default:
        break;
    }

    jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x68, text_buf, 4);
    jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x77, slots[*slot_idx].player_name, 4);

    pressed = joyGetPressed(joy_port);
    if ((pressed & JFG_KB_BTN_CONFIRM) != 0U) {
        amSndPlay(JFG_KB_SFX_SELECT, NULL);
        switch ((JfgKeyboardActionOpt)(*option_idx)) {
        case JFG_KB_OPT_PLAY:
        case JFG_KB_OPT_COOP: {
            JfgKbSaveSlot *active_game = jfgKbGetActiveGame();

            amSndPlay(JFG_KB_SFX_SELECT, NULL);
            *active_game = slots[*slot_idx];
            cooperativeGame = (*option_idx == JFG_KB_OPT_PLAY) ? 0U : 1U;
            mainChangeLevel(0x7F, 0, 0, 5, 1, 0);
            frontCharSelectSetQuitMode(1);
            *menu_state = JFG_KB_STATE_EXITING;
            break;
        }
        case JFG_KB_OPT_COPY:
            *copy_src_slot = *slot_idx;
            *option_idx = 0;
            if (slots[0].char_or_active != -1) {
                jfgKbAdvanceOptionEmpty(1);
            }
            *menu_state = JFG_KB_STATE_COPY_DEST;
            break;
        case JFG_KB_OPT_ERASE:
            *confirm_yes = 0;
            *menu_state = JFG_KB_STATE_ERASE_CONF;
            break;
        default:
            break;
        }
    }

    if ((joyGetPressed(joy_port) & JFG_KB_BTN_BACK) != 0U) {
        amSndPlay(JFG_KB_SFX_SELECT, NULL);
        *menu_state = JFG_KB_STATE_SLOT_BACK;
    }
}

static void jfgKbUpdateEnterName(
    s8 delta_ticks,
    s32 joy_port,
    s32 stick_left,
    s32 stick_right,
    s32 stick_up,
    s32 stick_down,
    s32 *play_move_sfx
) {
    JfgKbSaveSlot *slots = jfgKbSaveSlots();
    JfgKbKeyEntry *keys = jfgKbKeys();
    s8 *slot_idx = jfgKbSlotIdxPtr();
    s8 *option_idx = jfgKbOptionIdxPtr();
    s8 *copy_src_slot = jfgKbCopySrcSlotPtr();
    u8 *menu_state = jfgKbMenuStatePtr();
    s8 *is_copy_mode = jfgKbCopyModePtr();
    s8 *name_blank = jfgKbNameBlankPtr();
    char *name_buf = jfgKbNameBuf();
    char *name_cursor = jfgKbNameCursor();
    s32 selected_key = gMod042_frontkeyboardgettiltlist_data_5;
    s32 name_len;

    if (stick_left != 0) {
        selected_key -= 1;
        if (selected_key < 0) {
            selected_key += JFG_KB_KEY_COUNT;
        }
        gMod042_frontkeyboardgettiltlist_data_5 = selected_key;
        *play_move_sfx = 1;
    }

    if (stick_right != 0) {
        selected_key += 1;
        if (selected_key >= JFG_KB_KEY_COUNT) {
            selected_key -= JFG_KB_KEY_COUNT;
        }
        gMod042_frontkeyboardgettiltlist_data_5 = selected_key;
        *play_move_sfx = 1;
    }

    if (stick_up != 0) {
        *play_move_sfx = 1;
        switch (selected_key) {
        case JFG_KB_KEY_ROW0_MID_L:
        case JFG_KB_KEY_ROW0_MID_R:
            selected_key = JFG_KB_KEY_SPACE_IDX;
            break;
        case JFG_KB_KEY_SPACE_IDX:
            selected_key = JFG_KB_KEY_ROW3_MID_R;
            break;
        default:
            selected_key -= JFG_KB_KEY_ROW_STRIDE;
            if (selected_key < 0) {
                selected_key += JFG_KB_KEY_SPACE_IDX;
            }
            break;
        }
        gMod042_frontkeyboardgettiltlist_data_5 = selected_key;
    }

    if (stick_down != 0) {
        *play_move_sfx = 1;
        switch (selected_key) {
        case JFG_KB_KEY_ROW3_MID_L:
        case JFG_KB_KEY_ROW3_MID_R:
            selected_key = JFG_KB_KEY_SPACE_IDX;
            break;
        case JFG_KB_KEY_SPACE_IDX:
            selected_key = JFG_KB_KEY_ROW0_MID_L;
            break;
        default:
            selected_key += JFG_KB_KEY_ROW_STRIDE;
            if (selected_key >= JFG_KB_KEY_COUNT) {
                selected_key -= JFG_KB_KEY_SPACE_IDX;
            }
            break;
        }
        gMod042_frontkeyboardgettiltlist_data_5 = selected_key;
    }

    name_len = (s32)(name_cursor - name_buf);
    if ((joyGetPressed(joy_port) & JFG_KB_BTN_CONFIRM) != 0U) {
        JfgKbKeyEntry *key = &keys[gMod042_frontkeyboardgettiltlist_data_5];
        u8 ch = key->ch;

        *name_blank = 0;
        key->tilt_z = 0.0f;

        switch (ch) {
        case JFG_KB_KEY_CH_BACKSPACE:
            if (name_len > 0) {
                name_cursor -= 1;
                *name_cursor = '\0';
                jfgKbSetNameCursor(name_cursor);
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
            } else {
                amSndPlay(JFG_KB_SFX_ERROR, NULL);
            }
            break;
        case JFG_KB_KEY_CH_CONFIRM:
            if (*is_copy_mode == 0) {
                JfgKbSaveSlot *active_game = jfgKbGetActiveGame();

                mainSetDefaultGame(active_game);
                jfgKbCopyNameFmt(
                    active_game->player_name,
                    &gMod042_frontkeyboardgettiltlist_data_19,
                    name_buf
                );
                mainSaveGame((s32)*slot_idx);
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
                mainChangeLevel(0x142, 0, 0, 0, 1, 0);
                *menu_state = JFG_KB_STATE_EXITING;
            } else {
                JfgKbSaveSlot *active_game = jfgKbGetActiveGame();
                JfgKbSaveSlot *dst_slot = &slots[*option_idx];
                JfgKbSaveSlot *src_slot = &slots[*copy_src_slot];

                *dst_slot = *src_slot;
                *active_game = *src_slot;
                jfgKbCopyNameFmt(
                    dst_slot->player_name,
                    &gMod042_frontkeyboardgettiltlist_data_20,
                    name_buf
                );
                jfgKbCopyNameFmt(
                    active_game->player_name,
                    &gMod042_frontkeyboardgettiltlist_data_21,
                    name_buf
                );
                dst_slot->char_or_active = *option_idx;
                active_game->char_or_active = *option_idx;
                mainSaveGame((s32)*option_idx);
                *option_idx = *copy_src_slot;
                *menu_state = JFG_KB_STATE_SLOT_SELECT;
            }
            break;
        default:
            if (name_len < JFG_KB_MAX_NAME_LEN) {
                *name_cursor = (char)ch;
                name_cursor += 1;
                *name_cursor = '\0';
                jfgKbSetNameCursor(name_cursor);
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
            } else {
                amSndPlay(JFG_KB_SFX_ERROR, NULL);
            }
            break;
        }
    }

    jfgKbStepCamYaw((s16)JFG_KB_YAW_KEYS_TARGET, delta_ticks);
    if (((joyGetPressed(joy_port) & JFG_KB_BTN_BACK) != 0U) && (*menu_state == JFG_KB_STATE_ENTER_NAME)) {
        *option_idx = *slot_idx;
        *menu_state = JFG_KB_STATE_SLOT_SELECT;
    }
}

void frontKeyboard(s8 delta_ticks) {
    JfgKbSaveSlot *slots = jfgKbSaveSlots();
    JfgKbIconEntry *icons = jfgKbIcons();
    JfgKbKeyEntry *keys = jfgKbKeys();
    JfgMenu7ObjSlot *obj_slots = jfgMenu7CurrentSlots();
    JfgKbObj218 *obj_218;
    JfgKbObj219 *obj_219;
    JfgKbAnimCtrl *anim_ctrl;
    s16 *tilt_list;
    s16 *cam_yaw = jfgKbCamYawPtr();
    s8 *slot_idx = jfgKbSlotIdxPtr();
    s8 *option_idx = jfgKbOptionIdxPtr();
    s8 *copy_src_slot = jfgKbCopySrcSlotPtr();
    u8 *menu_state = jfgKbMenuStatePtr();
    s8 *is_copy_mode = jfgKbCopyModePtr();
    s8 *confirm_yes = jfgKbConfirmYesPtr();
    s8 *name_blank = jfgKbNameBlankPtr();
    f32 *cam_pitch_offset = jfgKbCamPitchOffsetPtr();
    s16 *text_alpha = jfgKbTextAlphaPtr();
    s32 *wave_timers = jfgKbWaveTimers();
    s32 joy_port;
    s8 stick_dx;
    s8 stick_dy;
    s32 stick_left = 0;
    s32 stick_right = 0;
    s32 stick_down = 0;
    s32 stick_up = 0;
    s32 play_move_sfx = 0;
    s32 empty_count = 0;
    s8 pulse_dir;
    s16 pulse_alpha;
    Mtx44 mtx_buf;
    f32 xfm_x = 0.0f;
    f32 xfm_y = 0.0f;
    f32 xfm_z = 0.0f;
    char text_buf[64];
    s32 i;

    if (gMod042_frontkeyboardgettiltlist_data_3 == 0) {
        return;
    }

    if (gMod042_frontkeyboardgettiltlist_bss_1 < JFG_KB_INTRO_LOCK_TICKS) {
        gMod042_frontkeyboardgettiltlist_bss_1 += (s32)delta_ticks;
    }

    pauseClearScreen();
    fontUseFont(2);
    fontColour(0, 0, (s8)0xFF, (s8)0xFF, (s32)(*text_alpha));
    texDPInit(jfgMenu7GfxCursor());

    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_2, 0U);
    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_SETOTHERMODE_L, 0x1001U);
    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_SETFOGCOLOR, 0xFFFFFFFFU);
    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_8, JFG_KB_DL_VAL_MW_INIT);
    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_RDPPIPESYNC, 0U);

    camSetNo(0);
    camSetView(jfgMenu7GfxCursor(), NULL);
    camSetFOV(JFG_KB_FOV_DEFAULT, 1);

    tilt_list = jfgKbTiltList();
    tilt_list[0] = 0x2006;
    tilt_list[1] = *cam_yaw;
    tilt_list[2] = 0x1000;
    jfgKbSetTiltCursor(&tilt_list[3]);

    joy_port = gMod042_frontkeyboardgettiltlist_data_4;
    stick_dx = jfgKbJoyDx(joy_port);
    if (stick_dx < JFG_KB_STICK_NEG_THRESH) {
        stick_left = 1;
    } else if (stick_dx >= JFG_KB_STICK_POS_THRESH) {
        stick_right = 1;
    }

    stick_dy = jfgKbJoyDy(joy_port);
    if (stick_dy < JFG_KB_STICK_NEG_THRESH) {
        stick_down = 1;
    } else if (stick_dy >= JFG_KB_STICK_POS_THRESH) {
        stick_up = 1;
    }

    camStandardPersp(jfgMenu7GfxCursor(), jfgMenu7MtxCursor());
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_KB_FOV_DEFAULT, 1);
    camStandardPersp(jfgMenu7GfxCursor(), jfgMenu7MtxCursor());

    frontDrawObj(JFG_KB_OBJ_BG_GRID);

    obj_218 = jfgKbGetObj218();
    anim_ctrl = obj_218->anim_holder->ctrl;
    anim_ctrl->step_0a = delta_ticks;
    modGenAnimMatrices((BytePtr)anim_ctrl, anim_ctrl->anim_data, obj_218, 1.0f, 0.0f);
    anim_ctrl->step_0a = 0;

    frontDrawObj(JFG_KB_OBJ_BACK_FRAME);

    pulse_dir = *jfgKbPulseDirPtr();
    pulse_alpha = (s16)(*jfgKbPulseAlphaPtr() + (pulse_dir * delta_ticks));
    *jfgKbPulseAlphaPtr() = pulse_alpha;
    if (pulse_alpha >= 0x100) {
        *jfgKbPulseAlphaPtr() = (s16)(0x1FE - pulse_alpha);
        *jfgKbPulseDirPtr() = (s8)(-pulse_dir);
    } else if (pulse_alpha < 0) {
        *jfgKbPulseAlphaPtr() = (s16)(-pulse_alpha);
        *jfgKbPulseDirPtr() = (s8)(-pulse_dir);
    }

    for (i = 0; i < JFG_KB_SLOT_COUNT; i++) {
        if (slots[i].char_or_active == -1) {
            empty_count += 1;
        }
    }

    switch ((JfgKeyboardStateId)(*menu_state)) {
    case JFG_KB_STATE_SLOT_SELECT:
        jfgKbStepCamYaw((s16)JFG_KB_YAW_SLOTS_TARGET, delta_ticks);
        if (*cam_yaw >= (JFG_KB_YAW_GRID_LIMIT + 1)) {
            jfgKbBumpTextAlpha(delta_ticks);
            for (i = 0; i < JFG_KB_SLOT_COUNT; i++) {
                icons[i].tex_id = (s8)(JFG_KB_ICON_TEX_SLOT_BASE + i);
                icons[i].enabled = 1;
            }
            if (stick_right != 0) {
                s8 next = (s8)(*option_idx + 1);
                if (next >= JFG_KB_SLOT_COUNT) {
                    next = 0;
                }
                *option_idx = next;
                play_move_sfx = 1;
            }
            if (stick_left != 0) {
                s8 prev = (s8)(*option_idx - 1);
                if (prev < 0) {
                    prev = (s8)(JFG_KB_SLOT_COUNT - 1);
                }
                *option_idx = prev;
                play_move_sfx = 1;
            }
            if ((joyGetPressed(joy_port) & JFG_KB_BTN_CONFIRM) != 0U) {
                *menu_state = JFG_KB_STATE_TO_ACTION;
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
                for (i = 0; i < JFG_KB_WAVE_TIMER_COUNT; i++) {
                    wave_timers[i] = -(i * 0x1000);
                }
            }
            jfgKbStepPitchOffset(JFG_KB_PITCH_UP, delta_ticks);
            jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_RDPPIPESYNC, 0U);

            *slot_idx = *option_idx;
            jfgKbFormatStrTwoS32(
                text_buf,
                &gMod042_frontkeyboardgettiltlist_data_10,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_GAME),
                (s32)*slot_idx + 1
            );
            jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x68, text_buf, 4);

            if (slots[*slot_idx].char_or_active == -1) {
                jfgMenu7PrintXYWord(
                    jfgMenu7GfxCursor(),
                    0xA0,
                    0x77,
                    jfgMenu7FrontTextWord(JFG_KB_TEXT_EMPTY),
                    4
                );
            } else {
                f32 total_secs = (f32)slots[*slot_idx].play_time_frames / 60.0f;
                s32 hours = (s32)total_secs / 3600;
                s32 mins = (s32)(total_secs - ((f32)hours * 3600.0f)) / 60;

                jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x77, slots[*slot_idx].player_name, 4);
                if (hours >= 1000) {
                    hours = 999;
                    mins = 59;
                }
                jfgKbFormatStrThreeS32(
                    text_buf,
                    &gMod042_frontkeyboardgettiltlist_data_11,
                    jfgMenu7FrontTextWord(JFG_KB_TEXT_TIME_FMT),
                    hours,
                    mins
                );
                jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x86, text_buf, 4);
            }

            if (((joyGetPressed(joy_port) & JFG_KB_BTN_BACK) != 0U)
                && (gMod042_frontkeyboardgettiltlist_bss_1 >= JFG_KB_INTRO_LOCK_TICKS)) {
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
                mainTitlePageInit();
                *menu_state = JFG_KB_STATE_EXITING;
            }
        }
        frontkeyboardgettiltlist_step_1(delta_ticks);
        break;

    case JFG_KB_STATE_TO_ACTION:
        jfgKbStepPitchOffset(JFG_KB_PITCH_DOWN, delta_ticks);
        if (*cam_pitch_offset < gMod042_frontkeyboardgettiltlist_data_22) {
            if (slots[*slot_idx].char_or_active == -1) {
                *menu_state = JFG_KB_STATE_WAVE_IN;
                *is_copy_mode = 0;
            } else {
                *menu_state = JFG_KB_STATE_ACTION_MENU;
                *option_idx = 0;
            }
        }
        break;

    case JFG_KB_STATE_ACTION_MENU:
        jfgKbUpdateActionMenu(delta_ticks, joy_port, empty_count, stick_left, stick_right, &play_move_sfx);
        break;

    case JFG_KB_STATE_ERASE_CONF:
        jfgKbBumpTextAlpha(delta_ticks);
        jfgKbFormatStrTwoS32(
            text_buf,
            &gMod042_frontkeyboardgettiltlist_data_16,
            jfgMenu7FrontTextWord(JFG_KB_TEXT_ERASE),
            (s32)*slot_idx + 1
        );
        jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x68, text_buf, 4);
        jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x77, slots[*slot_idx].player_name, 4);

        if (*confirm_yes != 0) {
            fontColour(0, 0, (s8)0xFF, (s8)0xFF, ((s32)(*jfgKbPulseAlphaPtr()) * (s32)(*text_alpha)) >> 8);
        } else {
            fontColour(0, 0, (s8)0xFF, (s8)0xFF, (s32)(*text_alpha));
        }
        jfgMenu7PrintXYWord(jfgMenu7GfxCursor(), 0x7D, 0x86, jfgMenu7FrontTextWord(JFG_KB_TEXT_YES), 4);

        if (*confirm_yes == 0) {
            fontColour(0, 0, (s8)0xFF, (s8)0xFF, ((s32)(*jfgKbPulseAlphaPtr()) * (s32)(*text_alpha)) >> 8);
        } else {
            fontColour(0, 0, (s8)0xFF, (s8)0xFF, (s32)(*text_alpha));
        }
        jfgMenu7PrintXYWord(jfgMenu7GfxCursor(), 0xC3, 0x86, jfgMenu7FrontTextWord(JFG_KB_TEXT_NO), 4);

        if ((stick_left != 0) || (stick_right != 0)) {
            *confirm_yes = (s8)(*confirm_yes ^ 1);
        }
        if ((joyGetPressed(joy_port) & JFG_KB_BTN_CONFIRM) != 0U) {
            amSndPlay(JFG_KB_SFX_SELECT, NULL);
            if (*confirm_yes != 0) {
                mainDeleteGame((s32)*slot_idx);
                slots[*slot_idx].char_or_active = -1;
            }
            *menu_state = JFG_KB_STATE_SLOT_BACK;
        }
        if ((joyGetPressed(joy_port) & JFG_KB_BTN_BACK) != 0U) {
            amSndPlay(JFG_KB_SFX_SELECT, NULL);
            *menu_state = JFG_KB_STATE_SLOT_BACK;
        }
        break;

    case JFG_KB_STATE_SLOT_BACK:
        jfgKbStepPitchOffset(JFG_KB_PITCH_DOWN, delta_ticks);
        if (*cam_pitch_offset < gMod042_frontkeyboardgettiltlist_data_23) {
            *option_idx = *slot_idx;
            *menu_state = JFG_KB_STATE_SLOT_SELECT;
        }
        break;

    case JFG_KB_STATE_COPY_DEST:
        jfgKbBumpTextAlpha(delta_ticks);
        if (icons[0].tex_id != JFG_KB_ICON_TEX_SLOT_BASE) {
            jfgKbStepPitchOffset(JFG_KB_PITCH_DOWN, delta_ticks);
            if (*cam_pitch_offset < gMod042_frontkeyboardgettiltlist_data_24) {
                for (i = 0; i < JFG_KB_SLOT_COUNT; i++) {
                    icons[i].tex_id = (s8)(JFG_KB_ICON_TEX_SLOT_BASE + i);
                    icons[i].enabled = (slots[i].char_or_active == -1) ? 1 : 0;
                }
            }
        } else {
            jfgKbStepPitchOffset(JFG_KB_PITCH_UP, delta_ticks);
            jfgKbFormatStrTwoS32(
                text_buf,
                &gMod042_frontkeyboardgettiltlist_data_17,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_COPY),
                (s32)*copy_src_slot + 1
            );
            jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x68, text_buf, 4);
            jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x77, slots[*slot_idx].player_name, 4);

            jfgKbFormatStrTwoS32(
                text_buf,
                &gMod042_frontkeyboardgettiltlist_data_18,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_TO),
                (s32)*option_idx + 1
            );
            jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x86, text_buf, 4);

            if (stick_right != 0) {
                jfgKbAdvanceOptionEmpty(1);
                play_move_sfx = 1;
            }
            if (stick_left != 0) {
                jfgKbAdvanceOptionEmpty(-1);
                play_move_sfx = 1;
            }
            if ((joyGetPressed(joy_port) & JFG_KB_BTN_CONFIRM) != 0U) {
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
                *menu_state = JFG_KB_STATE_WAVE_IN;
                *is_copy_mode = 1;
            } else if ((joyGetPressed(joy_port) & JFG_KB_BTN_BACK) != 0U) {
                amSndPlay(JFG_KB_SFX_SELECT, NULL);
                *menu_state = JFG_KB_STATE_COPY_BACK;
            }
        }
        break;

    case JFG_KB_STATE_COPY_BACK:
        jfgKbStepPitchOffset(JFG_KB_PITCH_DOWN, delta_ticks);
        if (*cam_pitch_offset < gMod042_frontkeyboardgettiltlist_data_25) {
            *menu_state = (empty_count > 0) ? JFG_KB_STATE_ACTION_MENU : JFG_KB_STATE_SLOT_SELECT;
            *option_idx = 0;
        }
        break;

    case JFG_KB_STATE_WAVE_IN: {
        s32 step = (s32)delta_ticks << JFG_KB_WAVE_TIMER_STEP_SHIFT;

        *text_alpha = 0;
        *name_blank = 1;
        for (i = 0; i < JFG_KB_SLOT_COUNT; i++) {
            icons[i].tex_id = -1;
        }

        jfgKbStepCamYaw((s16)JFG_KB_YAW_KEYS_TARGET, delta_ticks);

        for (i = 0; i < JFG_KB_WAVE_TIMER_COUNT; i++) {
            s32 next_timer = wave_timers[i] + step;

            if (next_timer >= (JFG_KB_WAVE_TIMER_MAX + 1)) {
                next_timer = JFG_KB_WAVE_TIMER_MAX;
            }
            wave_timers[i] = next_timer;
        }

        if (wave_timers[JFG_KB_WAVE_TIMER_COUNT - 1] == JFG_KB_WAVE_TIMER_MAX) {
            jfgKbSetNameCursor(jfgKbNameBuf());
            jfgKbNameBuf()[0] = '\0';
            *menu_state = JFG_KB_STATE_ENTER_NAME;
        }
        break;
    }

    case JFG_KB_STATE_ENTER_NAME:
        jfgKbUpdateEnterName(
            delta_ticks, joy_port, stick_left, stick_right, stick_up, stick_down, &play_move_sfx
        );
        break;

    default:
        break;
    }

    obj_219 = jfgKbGetObj219();
    if (*cam_yaw < JFG_KB_YAW_GRID_LIMIT) {
        s32 wave_row = 0;
        s32 selected_key = gMod042_frontkeyboardgettiltlist_data_5;

        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].rot_y = *cam_yaw;
        jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_SETFOGCOLOR, JFG_KB_DL_VAL_FOG_MENU);
        jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_8, JFG_KB_DL_VAL_MW_NORMAL);

        for (i = 0; i < JFG_KB_KEY_COUNT; i++) {
            JfgKbKeyEntry *key = &keys[i];
            s32 is_selected = (i == selected_key) && (*menu_state == JFG_KB_STATE_ENTER_NAME);
            f32 target_tilt;
            JfgMtx44Cols *bone_mtx;

            obj_219->tex_id_3a = key->tex_id;
            if (is_selected) {
                jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_8, JFG_KB_DL_VAL_MW_HIGHLIGHT);
                target_tilt = JFG_KB_KEY_TILT_SELECTED;
            } else {
                target_tilt = 0.0f;
            }

            if (*menu_state == JFG_KB_STATE_WAVE_IN) {
                s32 wave_angle;

                if ((i == 10) || (i == 20) || (i == 30)) {
                    wave_row += 1;
                }
                if (i == JFG_KB_KEY_SPACE_IDX) {
                    wave_angle = wave_timers[7];
                } else {
                    wave_angle = wave_timers[(i % JFG_KB_KEY_ROW_STRIDE) + wave_row];
                }
                if (wave_angle < 0) {
                    key->tilt_z = JFG_KB_KEY_TILT_SELECTED;
                } else {
                    key->tilt_z = (Sinf((u32)wave_angle) * JFG_KB_KEY_TILT_SELECTED) + JFG_KB_KEY_TILT_SELECTED;
                }
            } else {
                s32 tick;

                for (tick = 0; tick < (s32)delta_ticks; tick++) {
                    f32 cur = key->tilt_z;
                    key->tilt_z = cur + ((target_tilt - cur) * JFG_KB_PITCH_LERP_RATE);
                }
            }

            matrixID(&mtx_buf);
            matrixPitchMtx(-(s32)(*cam_yaw), &mtx_buf);
            mathMtxXFMF(&mtx_buf, 0.0f, 0.0f, key->tilt_z, &xfm_x, &xfm_y, &xfm_z);

            bone_mtx = &anim_ctrl->mtx_ptrs[anim_ctrl->frame_0b][(s32)key->mtx_idx];
            obj_slots[JFG_KB_SLOT_KEY_OR_ICON].pos.x = bone_mtx->col3.x + xfm_x;
            obj_slots[JFG_KB_SLOT_KEY_OR_ICON].pos.y = bone_mtx->col3.y + xfm_y;
            obj_slots[JFG_KB_SLOT_KEY_OR_ICON].pos.z = bone_mtx->col3.z + xfm_z;

            frontDrawObj(JFG_KB_OBJ_KEY_OR_ICON);

            if (is_selected) {
                jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_8, JFG_KB_DL_VAL_MW_NORMAL);
            }
        }
    } else {
        JfgMtx44Cols *base_mtx;
        f32 saved_scale;

        matrixID(&mtx_buf);
        matrixPitchMtx(-(s32)(*cam_yaw), &mtx_buf);
        mathMtxXFMF(&mtx_buf, 0.0f, *cam_pitch_offset, 0.0f, &xfm_x, &xfm_y, &xfm_z);

        base_mtx = &anim_ctrl->mtx_ptrs[anim_ctrl->frame_0b][2];
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].pos.x = base_mtx->col3.x + xfm_x;
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].pos.y = base_mtx->col3.y + xfm_y + JFG_KB_ICON_POS_Y_OFFSET;
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].rot_y = (s16)(JFG_KB_YAW_SLOTS_TARGET - (s32)(*cam_yaw));
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].pos.z = base_mtx->col3.z + xfm_z;

        saved_scale = obj_slots[JFG_KB_SLOT_KEY_OR_ICON].scale;
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].scale = gMod042_frontkeyboardgettiltlist_data_26;

        jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_SETFOGCOLOR, JFG_KB_DL_VAL_FOG_MENU);
        if (icons[0].tex_id == JFG_KB_ICON_TEX_SLOT_BASE) {
            obj_slots[JFG_KB_SLOT_KEY_OR_ICON].rot_x = 0;
        }

        for (i = 0; i < JFG_KB_SLOT_COUNT; i++) {
            if (icons[i].tex_id != -1) {
                obj_219->tex_id_3a = icons[i].tex_id;
                objtrans = (icons[i].enabled != 0) ? 0xFF : 0x40;

                if (i == (s32)(*option_idx)) {
                    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_8, JFG_KB_DL_VAL_MW_HIGHLIGHT);
                } else {
                    jfgMenu7EmitGfxCmd(JFG_KB_DL_OP_MOVEWORD_8, JFG_KB_DL_VAL_MW_NORMAL);
                }

                frontDrawObj(JFG_KB_OBJ_KEY_OR_ICON);
            }
        }

        objtrans = 0xFF;
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].scale = saved_scale;
        obj_slots[JFG_KB_SLOT_KEY_OR_ICON].rot_x = JFG_KB_SLOT_ROT_LOCKED;
        fontColour(0, 0, (s8)0xFF, (s8)0xFF, 0xFF);

        switch ((JfgKeyboardStateId)(*menu_state)) {
        case JFG_KB_STATE_ENTER_NAME:
        case JFG_KB_STATE_WAVE_IN:
            if (*name_blank != 0) {
                jfgMenu7PrintXYWord(
                    jfgMenu7GfxCursor(),
                    0xA0,
                    0x30,
                    jfgMenu7FrontTextWord(JFG_KB_TEXT_ENTER_NAME),
                    4
                );
            } else {
                jfgMenu7PrintXYStr(jfgMenu7GfxCursor(), 0xA0, 0x30, jfgKbNameBuf(), 4);
            }
            break;
        case JFG_KB_STATE_SLOT_SELECT:
            jfgMenu7PrintXYWord(
                jfgMenu7GfxCursor(),
                0xA0,
                0x30,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_SELECT_GAME),
                4
            );
            break;
        case JFG_KB_STATE_ACTION_MENU:
            jfgMenu7PrintXYWord(
                jfgMenu7GfxCursor(),
                0xA0,
                0x30,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_SELECT_OPTION),
                4
            );
            break;
        case JFG_KB_STATE_ERASE_CONF:
            jfgMenu7PrintXYWord(
                jfgMenu7GfxCursor(),
                0xA0,
                0x30,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_ERASE),
                4
            );
            break;
        case JFG_KB_STATE_COPY_DEST:
            jfgMenu7PrintXYWord(
                jfgMenu7GfxCursor(),
                0xA0,
                0x30,
                jfgMenu7FrontTextWord(JFG_KB_TEXT_COPY),
                4
            );
            break;
        default:
            break;
        }

        if (play_move_sfx != 0) {
            amSndPlay(JFG_KB_SFX_MOVE, NULL);
        }
        camSetFOV(JFG_KB_FOV_DEFAULT, 1);
    }
}
