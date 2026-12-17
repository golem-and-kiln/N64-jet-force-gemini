/* Jet Force Gemini character select teleporter, multiplayer character select, and credits init. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b13.h"

void frontTeleporterTick(s32 dt) {
    JfgB13MenuCamState *cam_state = jfgMod058CamState();
    s8 char_idx;
    JfgB13MenuObj *teleporter_obj;
    JfgB13MenuObj *target_obj;
    JfgB13MenuObj *beam0;
    JfgB13MenuObj *beam1;

    if ((cam_state->flags & 2) == 0) {
        return;
    }

    char_idx = cam_state->char_idx;
    teleporter_obj = jfgMod058TeleporterObj();
    target_obj = jfgMod058CharSelectState(cam_state->char_objs[(s32)char_idx])->main_obj;

    if (teleporter_obj == NULL) {
        JfgB13ObjectSetup *setup = jfgMod058TeleporterSetup();

        if (char_idx == 2) {
            setup->scale_x = 0xA5;
            setup->scale_y = 0x50;
        } else {
            setup->scale_x = 0x64;
            setup->scale_y = 0x64;
        }

        setup->pos_x = (s16)(s32)target_obj->pos.x;
        setup->pos_y = (s16)(s32)target_obj->pos.y;
        setup->pos_z = (s16)(s32)target_obj->pos.z;
        gMod058_frontcleanupcharselect_bss_9 = jfgMod058SetupTeleporterObject(setup);
        return;
    }

    beam0 = jfgMod058BeamObj(0);
    beam1 = jfgMod058BeamObj(1);

    if ((jfgMod058TeleporterState(teleporter_obj)->frame_counter >= JFG_B13_TELEPORTER_MIN_FRAME) &&
        (gMod058_frontcleanupcharselect_bss_12 > 0)) {
        const s16 *cam_rot;

        beam0->flags_06 = (s16)(beam0->flags_06 & ~JFG_B13_OBJ_FLAG_HIDDEN);
        beam1->flags_06 = (s16)(beam1->flags_06 & ~JFG_B13_OBJ_FLAG_HIDDEN);
        camSetNo(0);
        cam_rot = camGetPtr();

        beam0->pos.x = target_obj->pos.x;
        beam0->pos.y = target_obj->pos.y + 35.0f;
        beam0->pos.z = target_obj->pos.z;
        beam0->rot_x = (s16)(0xC000 - *cam_rot);

        beam1->pos.x = target_obj->pos.x;
        beam1->pos.y = target_obj->pos.y + 35.0f;
        beam1->pos.z = target_obj->pos.z;
        beam1->rot_x = (s16)(0x4000 - *cam_rot);

        gMod058_frontcleanupcharselect_bss_12 -= dt;
    } else {
        beam0->flags_06 = (s16)(beam0->flags_06 | JFG_B13_OBJ_FLAG_HIDDEN);
        beam1->flags_06 = (s16)(beam1->flags_06 | JFG_B13_OBJ_FLAG_HIDDEN);
    }
}

void frontCleanupCharSelect(void) {
    freeFrontEndList(jfgMod058CharSelectList());
    if (gMod058_frontcleanupcharselect_bss_9 != NULL) {
        objFreeObject(gMod058_frontcleanupcharselect_bss_9);
        gMod058_frontcleanupcharselect_bss_9 = NULL;
    }
    gMod058_frontcleanupcharselect_bss_1 = NULL;
    objFreeObject(jfgMod058BeamObj(0));
    objFreeObject(jfgMod058BeamObj(1));
}

void frontInitMultiSelect(void) {
    s8 *play_status = jfgB13PlayStatus();
    s8 *play_choice = jfgB13PlayChoice();
    JfgB13MenuObj **arm_objs = jfgMod058ArmObjs();
    s32 i;

    joyResetMap();
    numberOfCameras = 1;
    gMod058_frontcleanupcharselect_data_7 = jfgB13DataWordAddr(screenLoad(0));
    amTunePlay(0x0E);

    for (i = 0; i < JFG_B13_PLAYER_COUNT; i++) {
        if (play_status[i] != 0) {
            play_status[i] = (play_choice[i] == 0) ? 2 : 1;
        }
        arm_objs[i] = NULL;
    }

    mainInitMultiPlayerPoints();
    gMod058_frontcleanupcharselect_bss_13 = 0;
}

static void frontCollectMultiSelectArms(JfgB13MenuObj **arm_objs) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 arm_slot = 0;
    s32 i;

    for (i = start_idx; i < end_idx; i++) {
        JfgB13MenuObj *obj = jfgB13ObjListAt(obj_list, i);
        if (obj->obj_type == JFG_B13_ARM_OBJ_TYPE) {
            arm_objs[arm_slot++] = obj;
        }
    }
}

static void frontConfirmMultiSelectMatch(void) {
    const JfgMultiCharPreset *presets = jfgMod058CharPresets();
    s8 *play_status = jfgB13PlayStatus();
    s8 *play_choice = jfgB13PlayChoice();
    u8 *multi_char_types = jfgB13MultiCharTypes();
    s32 active_slot = 0;
    s32 player_idx;

    okayed = 1;
    jfgB13TuneSetFade(0.5f, 0);

    for (player_idx = 0; player_idx < JFG_B13_PLAYER_COUNT; player_idx++) {
        if (play_status[player_idx] != 0) {
            s8 choice = play_choice[player_idx];

            if ((choice != 1) && (choice != 0)) {
                JfgB13MultiCharData *char_data = jfgB13MultiCharData(active_slot);
                const JfgMultiCharPreset *preset = &presets[(s32)choice];

                jfgB13SetDefaultMultiChar(char_data);
                char_data->char_flags = (u8)((preset->skin_flags & 0x1F) | (char_data->char_flags & 0xE0));
                multi_char_types[active_slot] = (u8)preset->char_type;
            }
            active_slot++;
        }
    }

    jfgB13CreateJoyMap(play_status);
    mainChangeLevel(0, 0, 0, 8, 1, 0);
}

void frontMultiSelect(s32 dt) {
    JfgB13MenuObj **arm_objs = jfgMod058ArmObjs();
    s8 *play_status = jfgB13PlayStatus();
    s8 *play_choice = jfgB13PlayChoice();
    s32 *joy_pressed_arr = jfgB13JoyPressed();
    s8 *joy_dx_arr = jfgB13JoyDx();
    u8 *multi_char_types = jfgB13MultiCharTypes();
    s32 player_idx;

    if (gMod058_frontcleanupcharselect_bss_13 < JFG_B13_MULTI_SELECT_DELAY) {
        gMod058_frontcleanupcharselect_bss_13 += dt;
    }

    if (arm_objs[0] == NULL) {
        frontCollectMultiSelectArms(arm_objs);
    }

    if ((okayed != 0) || (disable != 0)) {
        return;
    }

    for (player_idx = 0; player_idx < JFG_B13_PLAYER_COUNT; player_idx++) {
        s32 joy_pressed = joy_pressed_arr[player_idx];
        s8 joy_dx = joy_dx_arr[player_idx];
        s32 move_prev = (joy_dx < 0) || ((joy_pressed & JFG_B13_BTN_DPAD_LEFT) != 0);
        s32 move_next = (joy_dx > 0) || ((joy_pressed & JFG_B13_BTN_DPAD_RIGHT) != 0);
        s32 btn_confirm = joy_pressed & JFG_B13_BTN_CONFIRM;
        s32 btn_back = joy_pressed & JFG_B13_BTN_BACK;
        s32 back_from_random = 0;
        s32 arm_idx;

        switch (play_status[player_idx]) {
        case 0:
            if (btn_confirm != 0) {
                play_status[player_idx] = 1;
                numberOfPlayers++;
            }
            break;

        case 1:
            if (btn_confirm != 0) {
                play_status[player_idx] = 2;
            } else if ((btn_back != 0) && (gMod058_frontcleanupcharselect_bss_13 >= JFG_B13_MULTI_SELECT_DELAY)) {
                play_status[player_idx] = 0;
                numberOfPlayers--;
                if (numberOfPlayers == 0) {
                    okayed = 1;
                    jfgB13TuneSetFade(0.5f, 0);
                    mainTitlePageInit();
                }
            } else {
                jfgB13StepCharChoice(move_prev, move_next, &play_choice[player_idx]);
            }
            break;

        case 2:
            if ((btn_confirm != 0) && (numberOfPlayers >= 2)) {
                s32 all_ready = 1;
                s32 j;

                for (j = 0; j < JFG_B13_PLAYER_COUNT; j++) {
                    if (play_status[j] == 1) {
                        all_ready = 0;
                    }
                }
                if (all_ready != 0) {
                    frontConfirmMultiSelectMatch();
                }
            } else if (btn_back != 0) {
                if (play_choice[player_idx] == 0) {
                    play_choice[player_idx] = 1;
                    back_from_random = 1;
                }
                play_status[player_idx] = 1;
            }
            break;

        default:
            break;
        }

        for (arm_idx = 0; arm_idx < JFG_B13_PLAYER_COUNT; arm_idx++) {
            JfgB13MenuObj *arm = arm_objs[arm_idx];
            const JfgB13ArmState *arm_state = jfgMod058ArmState(arm);

            if ((arm_state != NULL) && (arm_state->player_idx == (u8)player_idx)) {
                s8 cur_status = play_status[player_idx];
                s8 cur_choice = play_choice[player_idx];
                s32 anim_dir = 0;

                if (move_prev != 0) {
                    anim_dir = 1;
                } else if ((move_next != 0) || (back_from_random != 0)) {
                    anim_dir = 2;
                }
                if (cur_status == 2) {
                    anim_dir = 0;
                }

                if (cur_choice == 0) {
                    multiCharArmSetStatus(arm, (s32)cur_status, (s32)multi_char_types[player_idx], anim_dir, 1);
                } else {
                    multiCharArmSetStatus(arm, (s32)cur_status, (s32)cur_choice, anim_dir, 0);
                }
                break;
            }
        }
    }
}

void frontcleanupcharselect_step_1(s32 move_prev, s32 move_next, BytePtr choice_ptr, s32 unused_flag) {
    const JfgMultiCharPreset *presets = jfgMod058CharPresets();
    const JfgB13GlobalFlags *flags = jfgB13GlobalFlags();
    s8 choice = (s8)*choice_ptr;
    s32 found = 0;

    (void)unused_flag;

    if (move_next != 0) {
        do {
            choice++;
            if (choice >= JFG_B13_CHAR_CHOICE_MAX) {
                choice = 1;
            } else if (((u32)presets[(s32)choice].unlock_mask & flags->multi_char_unlocks) != 0U) {
                found = 1;
            }
        } while (found == 0);
    } else if (move_prev != 0) {
        do {
            choice--;
            if (choice < 2) {
                choice = JFG_B13_CHAR_CHOICE_MAX;
            } else if (((u32)presets[(s32)choice].unlock_mask & flags->multi_char_unlocks) != 0U) {
                found = 1;
            }
        } while (found == 0);
    }

    *choice_ptr = (u8)choice;
}

void frontCleanupMultiSelect(void) {
    jfgB13MmFree(gMod058_frontcleanupcharselect_data_7);
}

OpaquePtr frontCreditsInit(void) {
    const s16 *start_x = jfgMod059StartX();
    const s16 *start_y = jfgMod059StartY();
    JfgCreditLine *tail_lines = jfgMod059CreditTailLines();
    s32 i;

    gMod059_frontcreditsinit_bss_1 = 0;
    gMod059_frontcreditsinit_bss_2 = 0;
    gMod059_frontcreditsinit_bss_3 = start_x[0];
    gMod059_frontcreditsinit_bss_4 = start_y[0];
    gMod059_frontcreditsinit_bss_5 = 0;

    for (i = 0; i < 4; i++) {
        tail_lines[i].timer = 0;
        tail_lines[i].fade_done = 0;
        tail_lines[i].pos_x = start_x[(i + 1) & 1];
        tail_lines[i].pos_y = start_y[i + 1];
        tail_lines[i].text_ptr_or_active = 0;
    }

    jfgMod059SetScriptDelay(0);
    jfgMod059SetActiveLineIdx(0);
    jfgMod059SetDoneFlag(0);
    gMod059_frontcreditsinit_bss_8 = &gMod059_frontcreditsinit_data_2;
    gMod059_frontcreditsinit_bss_11 = 0;

    return &tail_lines[3];
}
