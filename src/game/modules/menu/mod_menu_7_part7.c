/* Frontend keyboard/file-select state transitions, save-slot copy/erase actions, and 3D key/badge rendering tail. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b16.h"

static void kbdCopySelectStartGame(void) {
    JfgKbdSaveSlot *saves = jfgMod042SaveSlots();
    s32 selected_slot = (s32)gMod042_frontkeyboardgettiltlist_bss_7;

    amSndPlay(JFG_KBD_SFX_CONFIRM, NULL);
    memcpy(mainGetGame(), &saves[selected_slot], sizeof(JfgKbdSaveSlot));
    cooperativeGame = (gMod042_frontkeyboardgettiltlist_bss_8 == 0) ? 0U : 1U;
    mainChangeLevel(0x7F, 0, 0, 5, 1, 0);
    frontCharSelectSetQuitMode(1);
    gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_CLOSING;
}

static void kbdHandleFileMenuAction(s32 delta_frames, JfgFrontKeyboardState *st, s32 run_action) {
    JfgKbdSaveSlot *saves = jfgMod042SaveSlots();

    if (run_action != 0) {
        s8 action = gMod042_frontkeyboardgettiltlist_bss_8;

        amSndPlay(JFG_KBD_SFX_CONFIRM, NULL);
        switch ((s32)action) {
        case 0:
        case 3:
            kbdCopySelectStartGame();
            break;
        case 1: {
            s32 dst_slot = 0;

            gMod042_frontkeyboardgettiltlist_bss_8 = 0;
            gMod042_frontkeyboardgettiltlist_bss_9 = gMod042_frontkeyboardgettiltlist_bss_7;
            while (saves[dst_slot].save_slot != -1) {
                dst_slot += 1;
                if (dst_slot >= JFG_KBD_SAVE_SLOT_COUNT) {
                    dst_slot = 0;
                }
            }
            gMod042_frontkeyboardgettiltlist_bss_8 = (s8)dst_slot;
            gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_COPY_DEST;
            break;
        }
        case 2:
            gMod042_frontkeyboardgettiltlist_bss_17 = 0;
            gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_ERASE_CONFIRM;
            break;
        default:
            break;
        }
    }

    if ((joyGetPressed(gMod042_frontkeyboardgettiltlist_data_4) & JFG_KBD_JOY_BTN_B) != 0U) {
        amSndPlay(JFG_KBD_SFX_CONFIRM, NULL);
        gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_RETURN_FILE;
    }

    if (gMod042_frontkeyboardgettiltlist_bss_6 >= (JFG_KBD_TILT_BACK_THRESHOLD + 1)) {
        if (delta_frames > 0) {
            jfgMod042LerpCamZoom(JFG_KBD_CAM_ZOOM_FRONT, delta_frames);
        }
    }

    jfgKbdSetResumePhase(st, JFG_KBD_RESUME_FILE_MENU_END);
}

static void kbdHandleCopyZoomOut(s32 delta_frames, JfgFrontKeyboardState *st) {
    if (delta_frames > 0) {
        jfgMod042LerpCamZoom(JFG_KBD_CAM_ZOOM_BACK, delta_frames);
    }

    if (jfgMod042GetCamZoom() < gMod042_frontkeyboardgettiltlist_data_24) {
        JfgKbdSaveSlot *saves = jfgMod042SaveSlots();
        JfgKbdSlotBadge *badges = jfgMod042SlotBadges();
        s32 i;

        for (i = 0; i < JFG_KBD_SAVE_SLOT_COUNT; i++) {
            badges[i].icon_id = (s8)(JFG_KBD_BADGE_ICON_BASE + i);
            badges[i].enabled = (saves[i].save_slot == -1) ? 1 : 0;
        }
    }

    jfgKbdSetResumePhase(st, JFG_KBD_RESUME_DRAW);
}

static void kbdHandleCopySelect(s32 delta_frames, JfgFrontKeyboardState *st) {
    JfgKbdSaveSlot *saves = jfgMod042SaveSlots();
    char text_buf[64];
    u16 pressed;

    if (delta_frames > 0) {
        jfgMod042LerpCamZoom(JFG_KBD_CAM_ZOOM_FRONT, delta_frames);
    }

    jfgKbdFormatStrSlot(
        text_buf,
        jfgMod042FmtCopyFile(),
        jfgKbdFrontTextWord(JFG_KBD_TEXT_COPY_FILE),
        (s32)gMod042_frontkeyboardgettiltlist_bss_9 + 1
    );
    jfgKbdPrintXYStr(0xA0, 0x68, text_buf);

    jfgKbdPrintXYStr(0xA0, 0x77, saves[(s32)gMod042_frontkeyboardgettiltlist_bss_7].name);

    jfgKbdFormatStrSlot(
        text_buf,
        jfgMod042FmtToFile(),
        jfgKbdFrontTextWord(JFG_KBD_TEXT_TO_FILE),
        (s32)gMod042_frontkeyboardgettiltlist_bss_8 + 1
    );
    jfgKbdPrintXYStr(0xA0, 0x86, text_buf);

    if (jfgKbdIsJoyRight(st)) {
        s32 dst_slot = (s32)gMod042_frontkeyboardgettiltlist_bss_8;

        do {
            dst_slot += 1;
            if (dst_slot >= JFG_KBD_SAVE_SLOT_COUNT) {
                dst_slot = 0;
            }
        } while (saves[dst_slot].save_slot != -1);

        gMod042_frontkeyboardgettiltlist_bss_8 = (s8)dst_slot;
        jfgKbdMarkNavMoved(st);
    }

    if (jfgKbdIsJoyLeft(st)) {
        s32 dst_slot = (s32)gMod042_frontkeyboardgettiltlist_bss_8;

        do {
            dst_slot -= 1;
            if (dst_slot < 0) {
                dst_slot = JFG_KBD_SAVE_SLOT_COUNT - 1;
            }
        } while (saves[dst_slot].save_slot != -1);

        gMod042_frontkeyboardgettiltlist_bss_8 = (s8)dst_slot;
        jfgKbdMarkNavMoved(st);
    }

    pressed = joyGetPressed(gMod042_frontkeyboardgettiltlist_data_4);
    if ((pressed & JFG_KBD_JOY_BTN_A) != 0U) {
        amSndPlay(JFG_KBD_SFX_CONFIRM, NULL);
        gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_START_GAME;
        gMod042_frontkeyboardgettiltlist_bss_16 = 1;
    } else if ((pressed & JFG_KBD_JOY_BTN_B) != 0U) {
        amSndPlay(JFG_KBD_SFX_CONFIRM, NULL);
        gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_EXIT_SUBMENU;
    }

    jfgKbdSetResumePhase(st, JFG_KBD_RESUME_DRAW);
}

static void kbdHandleStartRipple(s32 delta_frames, JfgFrontKeyboardState *st, s32 run_tilt) {
    s32 *phases = jfgMod042RipplePhases();
    s32 ripple_step;
    s32 i;

    if ((run_tilt != 0) && (delta_frames > 0)) {
        jfgMod042LerpTiltToFlip(delta_frames);
    }

    ripple_step = delta_frames << JFG_KBD_RIPPLE_STEP_SHIFT;
    for (i = 0; i < JFG_KBD_RIPPLE_COUNT; i++) {
        phases[i] += ripple_step;
        if (phases[i] >= (JFG_KBD_RIPPLE_MAX + 1)) {
            phases[i] = JFG_KBD_RIPPLE_MAX;
        }
    }

    if (phases[JFG_KBD_RIPPLE_COUNT - 1] == JFG_KBD_RIPPLE_MAX) {
        jfgMod042ResetNameCursor();
        gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_TYPE_NAME;
    }

    jfgKbdSetResumePhase(st, JFG_KBD_RESUME_DRAW);
}

static void kbdDrawKeyboardKeys(
    s32 delta_frames,
    const JfgFrontKeyboardState *st,
    const JfgKbdBoneMtx *host_bones,
    JfgKbdFrontSlot *slots,
    JfgKbdObj *badge_obj
) {
    JfgKbdKeyEntry *keys = jfgMod042Keys();
    const s32 *ripple_phases = jfgMod042RipplePhases();
    s32 row_idx = 0;
    s32 key_idx;

    slots[JFG_KBD_SLOT_KEY_BADGE].rot_y = gMod042_frontkeyboardgettiltlist_bss_6;
    jfgKbdEmitGfxCmd(0xF8000000U, 0x002828A4U);
    jfgKbdEmitGfxCmd(0xBC000008U, 0x0280FE80U);

    for (key_idx = 0; key_idx < JFG_KBD_KEY_COUNT; key_idx++) {
        JfgKbdKeyEntry *key = &keys[key_idx];
        s32 is_selected = ((key_idx == gMod042_frontkeyboardgettiltlist_data_5) &&
                           (gMod042_frontkeyboardgettiltlist_bss_15 == JFG_KBD_MODE_TYPE_NAME));
        f32 target_push = is_selected ? JFG_KBD_KEY_PRESS_DEPTH : 0.0f;
        const JfgKbdBoneMtx *key_bone;
        Mtx44 pitch_mtx;
        f32 xfm_x = 0.0f;
        f32 xfm_y = 0.0f;
        f32 xfm_z = 0.0f;

        badge_obj->tex_frame_3A = key->tex_frame;
        if (is_selected) {
            jfgKbdEmitGfxCmd(0xBC000008U, 0x00190019U);
        }

        if (gMod042_frontkeyboardgettiltlist_bss_15 == JFG_KBD_MODE_START_GAME) {
            s32 phase;

            if ((key_idx == 10) || (key_idx == 20) || (key_idx == 30)) {
                row_idx += 1;
            }
            if (key_idx == (JFG_KBD_KEY_COUNT - 1)) {
                phase = ripple_phases[7];
            } else {
                phase = ripple_phases[(key_idx % 10) + row_idx];
            }

            if (phase < 0) {
                key->push_z = JFG_KBD_KEY_PRESS_DEPTH;
            } else {
                key->push_z = (Sinf((u32)phase) * JFG_KBD_KEY_PRESS_DEPTH) + JFG_KBD_KEY_PRESS_DEPTH;
            }
        } else if (delta_frames > 0) {
            f32 push_z = key->push_z;
            s32 step;

            for (step = 0; step < delta_frames; step++) {
                push_z += (target_push - push_z) * JFG_KBD_LERP_FACTOR;
            }
            key->push_z = push_z;
        }

        matrixID(&pitch_mtx);
        matrixPitchMtx(-(s32)gMod042_frontkeyboardgettiltlist_bss_6, &pitch_mtx);
        mathMtxXFMF(&pitch_mtx, 0.0f, 0.0f, key->push_z, &xfm_x, &xfm_y, &xfm_z);

        key_bone = &host_bones[(s32)key->mtx_sub_idx];
        slots[JFG_KBD_SLOT_KEY_BADGE].pos.x = key_bone->pos.x + xfm_x;
        slots[JFG_KBD_SLOT_KEY_BADGE].pos.y = key_bone->pos.y + xfm_y;
        slots[JFG_KBD_SLOT_KEY_BADGE].pos.z = key_bone->pos.z + xfm_z;
        frontDrawObj(JFG_KBD_OBJ_KEY_BADGE);

        if (is_selected) {
            jfgKbdEmitGfxCmd(0xBC000008U, 0x0280FE80U);
        }
    }
    (void)st;
}

static void kbdDrawKeyboardAndBadges(s32 delta_frames, JfgFrontKeyboardState *st, s32 draw_keys) {
    const JfgKbdBoneMtx *host_bones = jfgKbdGetHostBones(st);
    JfgKbdFrontSlot *slots = jfgKbdCurrentSlots();
    JfgKbdObj *badge_obj = jfgKbdBadgeObj();
    const JfgKbdSlotBadge *badges = jfgMod042SlotBadges();
    Mtx44 pitch_mtx;
    f32 xfm_x = 0.0f;
    f32 xfm_y = 0.0f;
    f32 xfm_z = 0.0f;
    f32 saved_scale;
    s32 i;

    if (draw_keys != 0) {
        kbdDrawKeyboardKeys(delta_frames, st, host_bones, slots, badge_obj);
    }

    matrixID(&pitch_mtx);
    matrixPitchMtx(-(s32)gMod042_frontkeyboardgettiltlist_bss_6, &pitch_mtx);
    mathMtxXFMF(&pitch_mtx, 0.0f, jfgMod042GetCamZoom(), 0.0f, &xfm_x, &xfm_y, &xfm_z);

    slots[JFG_KBD_SLOT_KEY_BADGE].pos.x = host_bones[2].pos.x + xfm_x;
    slots[JFG_KBD_SLOT_KEY_BADGE].pos.y = host_bones[2].pos.y + xfm_y + 9.0f;
    slots[JFG_KBD_SLOT_KEY_BADGE].rot_y = (s16)(0x8000 - (s32)gMod042_frontkeyboardgettiltlist_bss_6);
    slots[JFG_KBD_SLOT_KEY_BADGE].pos.z = host_bones[2].pos.z + xfm_z;
    saved_scale = slots[JFG_KBD_SLOT_KEY_BADGE].scale;
    slots[JFG_KBD_SLOT_KEY_BADGE].scale = gMod042_frontkeyboardgettiltlist_data_26;

    jfgKbdEmitGfxCmd(0xF8000000U, 0x002828A4U);
    if (badges[0].icon_id == JFG_KBD_BADGE_ICON_BASE) {
        slots[JFG_KBD_SLOT_KEY_BADGE].rot_x = 0;
    }

    for (i = 0; i < JFG_KBD_SAVE_SLOT_COUNT; i++) {
        if (badges[i].icon_id != -1) {
            badge_obj->tex_frame_3A = badges[i].icon_id;
            objtrans = (badges[i].enabled != 0) ? 0xFF : 0x40;
            if (i == (s32)gMod042_frontkeyboardgettiltlist_bss_8) {
                jfgKbdEmitGfxCmd(0xBC000008U, 0x00190019U);
            } else {
                jfgKbdEmitGfxCmd(0xBC000008U, 0x0280FE80U);
            }
            frontDrawObj(JFG_KBD_OBJ_KEY_BADGE);
        }
    }

    objtrans = 0xFF;
    slots[JFG_KBD_SLOT_KEY_BADGE].scale = saved_scale;
    slots[JFG_KBD_SLOT_KEY_BADGE].rot_x = JFG_KBD_SLOT_ROT_LOCKED;

    fontColour(0, 0, (s8)0xFFU, (s8)0xFFU, 0xFF);
    switch ((s32)gMod042_frontkeyboardgettiltlist_bss_15) {
    case JFG_KBD_MODE_SELECT_FILE:
        jfgKbdPrintXY(0xA0, 0x30, jfgKbdFrontTextWord(JFG_KBD_TEXT_SELECT_FILE));
        break;
    case JFG_KBD_MODE_TYPE_NAME:
    case JFG_KBD_MODE_START_GAME:
        if (gMod042_frontkeyboardgettiltlist_bss_18 != 0) {
            jfgKbdPrintXY(0xA0, 0x30, jfgKbdFrontTextWord(JFG_KBD_TEXT_RENAME_PROMPT));
        } else {
            jfgKbdPrintXYStr(0xA0, 0x30, jfgMod042NameBuf());
        }
        break;
    case JFG_KBD_MODE_FILE_MENU:
        jfgKbdPrintXY(0xA0, 0x30, jfgKbdFrontTextWord(JFG_KBD_TEXT_FILE_OPTIONS));
        break;
    case JFG_KBD_MODE_COPY_DEST:
        jfgKbdPrintXY(0xA0, 0x30, jfgKbdFrontTextWord(JFG_KBD_TEXT_COPY_FILE));
        break;
    case JFG_KBD_MODE_ERASE_CONFIRM:
        jfgKbdPrintXY(0xA0, 0x30, jfgKbdFrontTextWord(JFG_KBD_TEXT_ENTER_NAME));
        break;
    default:
        break;
    }

    if (jfgKbdWasNavMoved(st)) {
        amSndPlay(JFG_KBD_SFX_MOVE, NULL);
    }

    camSetFOV(JFG_KBD_CAM_FOV_DEFAULT, 1);
    jfgKbdSetResumePhase(st, JFG_KBD_RESUME_EXIT);
}

void frontKeyboardStepTail(s8 delta_frames, JfgFrontKeyboardState *st) {
    s32 steps = (s32)delta_frames;
    JfgKbdTailPhase entry_phase = jfgKbdGetEntryPhase(st);

    switch (entry_phase) {
    case JFG_KBD_ENTRY_FILE_MENU_REM:
    case JFG_KBD_ENTRY_FILE_MENU_MAIN:
        if (steps > 0) {
            jfgMod042LerpCamZoom(JFG_KBD_CAM_ZOOM_FRONT, steps);
        }
        jfgKbdSetResumePhase(st, JFG_KBD_RESUME_FILE_MENU_BTN);
        break;

    case JFG_KBD_ENTRY_FILE_MENU_ACT:
        kbdHandleFileMenuAction(steps, st, 1);
        break;

    case JFG_KBD_ENTRY_FILE_MENU_TAIL:
        kbdHandleFileMenuAction(steps, st, 0);
        break;

    case JFG_KBD_ENTRY_ERASE_ZOOM:
    case JFG_KBD_ENTRY_ERASE_DONE:
        if ((entry_phase == JFG_KBD_ENTRY_ERASE_ZOOM) && (steps > 0)) {
            jfgMod042LerpCamZoom(JFG_KBD_CAM_ZOOM_BACK, steps);
        }
        if (jfgMod042GetCamZoom() < gMod042_frontkeyboardgettiltlist_data_23) {
            gMod042_frontkeyboardgettiltlist_bss_8 = gMod042_frontkeyboardgettiltlist_bss_7;
            gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_SELECT_FILE;
        }
        jfgKbdSetResumePhase(st, JFG_KBD_RESUME_DRAW);
        break;

    case JFG_KBD_ENTRY_COPY_ZOOM_OUT:
        kbdHandleCopyZoomOut(steps, st);
        break;

    case JFG_KBD_ENTRY_COPY_SELECT:
        kbdHandleCopySelect(steps, st);
        break;

    case JFG_KBD_ENTRY_EXIT_ZOOM:
    case JFG_KBD_ENTRY_EXIT_DONE:
        if ((entry_phase == JFG_KBD_ENTRY_EXIT_ZOOM) && (steps > 0)) {
            jfgMod042LerpCamZoom(JFG_KBD_CAM_ZOOM_BACK, steps);
        }
        if (jfgMod042GetCamZoom() < gMod042_frontkeyboardgettiltlist_data_25) {
            gMod042_frontkeyboardgettiltlist_bss_15 =
                (jfgKbdGetEmptySlotCount(st) > 0) ? JFG_KBD_MODE_FILE_MENU : JFG_KBD_MODE_SELECT_FILE;
            gMod042_frontkeyboardgettiltlist_bss_8 = 0;
        }
        jfgKbdSetResumePhase(st, JFG_KBD_RESUME_DRAW);
        break;

    case JFG_KBD_ENTRY_START_TILT:
        kbdHandleStartRipple(steps, st, 1);
        break;

    case JFG_KBD_ENTRY_START_RIPPLE:
        kbdHandleStartRipple(steps, st, 0);
        break;

    case JFG_KBD_ENTRY_TYPE_TILT:
    case JFG_KBD_ENTRY_TYPE_TAIL:
        if ((entry_phase == JFG_KBD_ENTRY_TYPE_TILT) && (steps > 0)) {
            jfgMod042LerpTiltToFlip(steps);
        }
        if (((joyGetPressed(gMod042_frontkeyboardgettiltlist_data_4) & JFG_KBD_JOY_BTN_B) != 0U) &&
            (gMod042_frontkeyboardgettiltlist_bss_15 == JFG_KBD_MODE_TYPE_NAME)) {
            gMod042_frontkeyboardgettiltlist_bss_8 = gMod042_frontkeyboardgettiltlist_bss_7;
            gMod042_frontkeyboardgettiltlist_bss_15 = JFG_KBD_MODE_SELECT_FILE;
        }
        jfgKbdSetResumePhase(st, JFG_KBD_RESUME_DRAW);
        break;

    case JFG_KBD_ENTRY_DRAW_KEYS:
        kbdDrawKeyboardAndBadges(steps, st, 1);
        break;

    case JFG_KBD_ENTRY_DRAW_BACK:
        kbdDrawKeyboardAndBadges(steps, st, 0);
        break;

    default:
        jfgKbdSetResumePhase(st, JFG_KBD_PHASE_INVALID);
        break;
    }
}
