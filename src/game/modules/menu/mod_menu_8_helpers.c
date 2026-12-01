/* Multiplayer mode-select menu screen update, input handling, and animated panel rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b19.h"

static void menuMultiModePollInputs(const JfgMultiModePanelObj *panel_obj) {
    s32 player_idx;

    gMod062_frontcleanupmultimodesel_bss_17 = 0;
    gMod062_frontcleanupmultimodesel_bss_16 = 0;
    gMod062_frontcleanupmultimodesel_bss_15 = 0;
    gMod062_frontcleanupmultimodesel_bss_14 = 0;
    gMod062_frontcleanupmultimodesel_bss_13 = 0;
    gMod062_frontcleanupmultimodesel_bss_12 = 0;
    gMod062_frontcleanupmultimodesel_bss_10 = 0;
    gMod062_frontcleanupmultimodesel_bss_9 = 0;

    if ((okayed != 0) || (panel_obj->anim_frame < 1.0f)) {
        return;
    }

    for (player_idx = 0; player_idx < (s32)numberOfPlayers; player_idx++) {
        s32 pressed = jfgMultiJoyPressedAt(player_idx);
        s32 held = jfgMultiJoyHeldAt(player_idx);
        s8 dx = jfgMultiJoyDxAt(player_idx);
        s8 dy = jfgMultiJoyDyAt(player_idx);

        gMod062_frontcleanupmultimodesel_bss_9 |= (s32)((u32)pressed & JFG_MULTI_JOY_CONFIRM_MASK);
        gMod062_frontcleanupmultimodesel_bss_10 |= (s32)((u32)pressed & JFG_MULTI_JOY_CANCEL_MASK);
        gMod062_frontcleanupmultimodesel_bss_12 += held & JFG_MULTI_JOY_DPAD_UP;
        gMod062_frontcleanupmultimodesel_bss_13 += held & JFG_MULTI_JOY_DPAD_DOWN;
        gMod062_frontcleanupmultimodesel_bss_14 += (dy > 0) ? 1 : 0;
        gMod062_frontcleanupmultimodesel_bss_15 += (dy < 0) ? 1 : 0;
        gMod062_frontcleanupmultimodesel_bss_17 += (dx > 0) ? 1 : 0;
        gMod062_frontcleanupmultimodesel_bss_16 += (dx < 0) ? 1 : 0;
    }
}

static void menuMultiModeUpdatePanelMesh(
    JfgMultiModeSubState *sub_state,
    f32 anim_frame,
    s32 frame_delta
) {
    JfgMultiModeMesh *mesh = sub_state->mesh;
    s8 *row_chars = jfgMod062RowChars();
    const s8 *slot_part_ids = jfgMod062SlotPartIds();
    s32 slot_idx;
    s32 group_idx;

    if (anim_frame < gMod062_frontcleanupmultimodesel_data_27) {
        row_chars[6] = 0;
        row_chars[7] = 0;
        if (anim_frame < gMod062_frontcleanupmultimodesel_data_28) {
            row_chars[4] = 0;
            row_chars[5] = 0;
            if (anim_frame < gMod062_frontcleanupmultimodesel_data_29) {
                row_chars[2] = 0;
                row_chars[3] = 0;
                if (anim_frame < gMod062_frontcleanupmultimodesel_data_30) {
                    row_chars[0] = 0;
                    row_chars[1] = 0;
                }
            }
        }
    }

    for (slot_idx = 0; slot_idx < JFG_MULTI_MODE_OPT_COUNT; slot_idx++) {
        JfgMultiModeVtxAnim *vtx_anim = sub_state->vtx_anims;
        s16 *out_buf = sub_state->out_buffers[(s32)sub_state->cur_buf_idx];
        s32 anim_idx;

        for (anim_idx = 0; anim_idx < (s32)mesh->anim_count; anim_idx++) {
            s32 part_id = vtx_anim[anim_idx].part_flags_04 & 0xFF;
            const JfgMultiModePartHdr *part_hdr = mesh->parts[part_id].header;

            if (part_id == (s32)slot_part_ids[slot_idx]) {
                vtx_anim[anim_idx].value_00 = (s16)((s32)row_chars[slot_idx] << 8);
            }
            *out_buf++ = (s16)((vtx_anim[anim_idx].value_00 >> 8) * part_hdr->scale_16);
            if (vtx_anim[anim_idx].value_02 >= 0) {
                *out_buf++ = (s16)((vtx_anim[anim_idx].value_02 >> 8) * part_hdr->scale_16);
            }
        }
    }

    for (group_idx = 0; group_idx < (s32)mesh->group_count; group_idx++) {
        const JfgMultiModeGroup *group = &mesh->groups[group_idx];
        s8 group_id = group->group_id;
        s32 shade = JFG_MULTI_MODE_DEFAULT_SHADE;

        if (group_id == jfgMod062GetActiveGroupId(gMod062_frontcleanupmultimodesel_bss_3)) {
            s16 pulse_angle = jfgMod062GetPulseAngle();

            shade = (s32)((Sinf((u32)(s32)pulse_angle) * JFG_MULTI_MODE_PULSE_AMP) + JFG_MULTI_MODE_PULSE_BASE);
            jfgMod062SetPulseAngle((s16)(pulse_angle + (frame_delta << 10)));
        }

        if ((group_id != 6) && (group_id != 1)) {
            s32 vtx_start = group->vtx_start;
            s32 vtx_end = group[1].vtx_start;
            JfgMultiModeVtx *vtx = &sub_state->vtx_bufs[(s32)sub_state->cur_buf_idx][vtx_start];
            s32 count = vtx_end - vtx_start;
            s32 i;

            for (i = 0; i < count; i++) {
                vtx[i].r = (s8)shade;
                vtx[i].g = (s8)shade;
                vtx[i].b = (s8)shade;
            }
        }
    }
}

static void menuMultiModeUpdateSelection(void) {
    s32 sel = gMod062_frontcleanupmultimodesel_bss_3;
    s32 move_up = gMod062_frontcleanupmultimodesel_bss_14;
    s32 move_down = gMod062_frontcleanupmultimodesel_bss_15;
    s32 move_left = gMod062_frontcleanupmultimodesel_bss_16;
    s32 move_right = gMod062_frontcleanupmultimodesel_bss_17;

    gMod062_frontcleanupmultimodesel_bss_11 = sel;

    if (move_down != 0) {
        sel = (sel == 6) ? 1 : (sel + 2);
    }
    if (move_up != 0) {
        sel = (sel == 1) ? 6 : (sel - 2);
    }
    if (move_left != 0) {
        sel -= 1;
    }
    if (move_right != 0) {
        sel += 1;
    }

    if (sel < 0) {
        sel = 7;
    } else if (sel >= JFG_MULTI_MODE_OPT_COUNT) {
        sel = 0;
    }

    while (jfgMod062GetOptionLabelIdx(gameType, sel) == -1) {
        if (move_up != 0) {
            sel = (sel == 1) ? 6 : (sel - 2);
        } else if (move_down != 0) {
            sel = (sel == 6) ? 1 : (sel + 2);
        } else if (move_left != 0) {
            sel -= 1;
        } else if (move_right != 0) {
            sel += 1;
        }
    }

    gMod062_frontcleanupmultimodesel_bss_3 = sel;
    if (sel != gMod062_frontcleanupmultimodesel_bss_11) {
        amSndPlay(JFG_MULTI_MODE_SFX_MOVE, NULL);
    }
}

static void menuMultiModeCycleGameType(void) {
    const JfgMultiGlobalFlags *flags = jfgMultiGlobalFlags();

    if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
        if (gameType == JFG_MULTI_MODE_BATTLE) {
            if (flags->target_unlocked != 0U) {
                gameType = JFG_MULTI_MODE_TARGET;
                amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
            } else if (flags->racing_unlocked != 0U) {
                gameType = JFG_MULTI_MODE_RACING;
                amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
            }
        } else if (gameType == JFG_MULTI_MODE_RACING) {
            gameType = JFG_MULTI_MODE_BATTLE;
            amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
        } else {
            gameType = (flags->racing_unlocked != 0U) ? JFG_MULTI_MODE_RACING : JFG_MULTI_MODE_BATTLE;
            amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
        }
    }

    if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
        if (gameType == JFG_MULTI_MODE_BATTLE) {
            if (flags->racing_unlocked != 0U) {
                gameType = JFG_MULTI_MODE_RACING;
                amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
            } else if (flags->target_unlocked != 0U) {
                gameType = JFG_MULTI_MODE_TARGET;
                amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
            }
        } else if (gameType == JFG_MULTI_MODE_TARGET) {
            gameType = JFG_MULTI_MODE_BATTLE;
            amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
        } else {
            gameType = (flags->target_unlocked != 0U) ? JFG_MULTI_MODE_TARGET : JFG_MULTI_MODE_BATTLE;
            amSndPlay(JFG_MULTI_MODE_SFX_TYPE, NULL);
        }
    }
}

void frontMultiModeSelect(s32 frame_delta) {
    JfgMultiModePanelObj *panel_obj;
    JfgMultiModeSubState *sub_state;
    JfgMultiFrontSlot *slots;
    f32 target_panel_y;
    f32 panel_y;
    s32 box_half_h;
    s32 box_half_w;
    s32 box_x0;
    s32 box_y0;
    s32 box_x1;
    s32 box_y1;
    s32 label_idx;
    s32 step_idx;

    if (gMod062_frontcleanupmultimodesel_bss_6 < JFG_MULTI_MODE_INIT_WAIT_FRAMES) {
        gMod062_frontcleanupmultimodesel_bss_6 += frame_delta;
    }

    target_panel_y = (f32)jfgMod062GetPanelTargetY(gMod062_frontcleanupmultimodesel_data_5);
    if (frame_delta > 0) {
        panel_y = jfgMod062GetPanelY();
        for (step_idx = 0; step_idx < frame_delta; step_idx++) {
            panel_y += (target_panel_y - panel_y) * 0.25f;
        }
        jfgMod062SetPanelY(panel_y);
    }

    viGetCurrentSize(&gMod062_frontcleanupmultimodesel_bss_7, &gMod062_frontcleanupmultimodesel_bss_8);
    gMod062_frontcleanupmultimodesel_bss_7 = (s32)((u32)gMod062_frontcleanupmultimodesel_bss_7 >> 1);
    gMod062_frontcleanupmultimodesel_bss_8 = (s32)((u32)gMod062_frontcleanupmultimodesel_bss_8 >> 1);

    rcpClearScreen(jfgMultiGfxCursor(), jfgMultiMtxCursorAddr(), 0);
    texDPInit(jfgMultiGfxCursor());
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETFOGCOLOR, JFG_MENU_COLOR_WHITE);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_FOG_MOVEWORD, JFG_MENU_DL_FOG_DATA);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_RDPPIPESYNC, 0U);
    pauseClearScreen();

    camSetNo(0);
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MULTI_MODE_CAM_FOV, 1);
    camSetView(jfgMultiGfxCursor(), NULL);

    box_half_h = (s32)jfgMod062GetPanelY();
    box_half_w = (s32)gMod062_frontcleanupmultimodesel_bss_1;
    box_x0 = gMod062_frontcleanupmultimodesel_bss_7 - box_half_w;
    box_y0 = gMod062_frontcleanupmultimodesel_bss_8 - box_half_h;
    box_x1 = gMod062_frontcleanupmultimodesel_bss_7 + box_half_w;
    box_y1 = gMod062_frontcleanupmultimodesel_bss_8 + box_half_h;

    panel_obj = gMainExtData_209;
    sub_state = *panel_obj->state_6C;
    sub_state->frame_delta = (s8)frame_delta;
    objAnimDframe(panel_obj, JFG_MULTI_MODE_ANIM_STEP, (f32)frame_delta);

    menuMultiModePollInputs(panel_obj);
    menuMultiModeUpdatePanelMesh(sub_state, panel_obj->anim_frame, frame_delta);

    camStandardPersp(jfgMultiGfxCursor(), jfgMultiMtxCursor());
    panel_y = jfgMod062GetPanelY();
    slots = jfgMultiCurrentSlots();
    slots[JFG_MULTI_MODE_OBJ_PANEL_BOT].pos.y = -panel_y;
    slots[JFG_MULTI_MODE_OBJ_PANEL_TOP].pos.y = panel_y;

    frontDrawObj(JFG_MULTI_MODE_OBJ_BG);
    frontDrawObj(JFG_MULTI_MODE_OBJ_GRID);
    frontDrawObj(JFG_MULTI_MODE_OBJ_PANEL_TOP);
    frontDrawObj(JFG_MULTI_MODE_OBJ_PANEL_BOT);

    texDPTextureX(jfgMultiGfxCursor(), NULL, 0, 0);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETENVCOLOR, JFG_MENU_COLOR_MODAL_ENV);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_SETPRIMCOLOR, JFG_MENU_COLOR_MODAL_PRIM);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_DL_MODE, jfgMultiPtrWord(&gMod062_frontcleanupmultimodesel_data_1));
    jfgMultiEmitGfxCmd(
        JFG_MENU_DL_CMD_TEXRECT | (((u32)box_x1 & 0x3FFU) << 14) | (((u32)box_y1 & 0x3FFU) << 2),
        (((u32)box_x0 & 0x3FFU) << 14) | (((u32)box_y0 & 0x3FFU) << 2)
    );
    jfgMultiEmitGfxCmd(
        JFG_MENU_DL_CMD_SETSCISSOR |
        (((u32)(s32)((f32)box_x0 * 4.0f) & 0xFFFU) << 12) |
        ((u32)(s32)((f32)box_y0 * 4.0f) & 0xFFFU),
        (((u32)(s32)((f32)box_x1 * 4.0f) & 0xFFFU) << 12) |
        ((u32)(s32)((f32)box_y1 * 4.0f) & 0xFFFU)
    );

    gMod062_frontcleanupmultimodesel_bss_5 = (gMod062_frontcleanupmultimodesel_bss_8 - (s32)jfgMod062GetPanelY()) + 3;
    fontUseFont(JFG_MULTI_MODE_FONT_ID);
    fontColour(0, (s8)0xFF, (s8)0xFF, (s8)0xFF, 0xFF);
    jfgMultiEmitGfxCmd(JFG_MENU_DL_CMD_RDPPIPESYNC, 0U);

    label_idx = (s32)jfgMod062GetOptionLabelIdx(gameType, gMod062_frontcleanupmultimodesel_bss_3);
    jfgMultiPrintXY(
        jfgMultiGfxCursor(),
        gMod062_frontcleanupmultimodesel_bss_7,
        gMod062_frontcleanupmultimodesel_bss_5,
        front_text[label_idx],
        JFG_MULTI_MODE_TEXT_ALIGN_CENTER
    );
    gMod062_frontcleanupmultimodesel_bss_5 += JFG_MULTI_MODE_LINE_HEIGHT;

    if (gMod062_frontcleanupmultimodesel_data_5 == JFG_MULTI_MODE_PANEL_IDLE) {
        if (gMod062_frontcleanupmultimodesel_bss_9 != 0) {
            gMod062_frontcleanupmultimodesel_data_5 = gMod062_frontcleanupmultimodesel_bss_3;
            amSndPlay(JFG_MULTI_MODE_SFX_CONFIRM, NULL);
            if (gMod062_frontcleanupmultimodesel_bss_3 != 7) {
                gMod062_frontcleanupmultimodesel_bss_9 = 0;
            }
        } else if ((gMod062_frontcleanupmultimodesel_bss_10 != 0) &&
                   (gMod062_frontcleanupmultimodesel_bss_18 == 0) &&
                   (gMod062_frontcleanupmultimodesel_bss_6 >= JFG_MULTI_MODE_INIT_WAIT_FRAMES)) {
            amSndPlay(JFG_MULTI_MODE_SFX_CONFIRM, NULL);
            mainTitlePageInit();
            gMod062_frontcleanupmultimodesel_bss_18 = 1;
        } else {
            menuMultiModeUpdateSelection();
        }
    } else if (gMod062_frontcleanupmultimodesel_data_5 == JFG_MULTI_MODE_PANEL_TOP_ROW) {
        menuMultiModeCycleGameType();
        jfgMultiPrintXY(
            jfgMultiGfxCursor(),
            gMod062_frontcleanupmultimodesel_bss_7,
            gMod062_frontcleanupmultimodesel_bss_5,
            jfgMod062ModeTitleWords()[gameType],
            JFG_MULTI_MODE_TEXT_ALIGN_CENTER
        );
        if (gMod062_frontcleanupmultimodesel_bss_10 != 0) {
            gMod062_frontcleanupmultimodesel_data_5 = JFG_MULTI_MODE_PANEL_IDLE;
        }
    }

    if (gMod062_frontcleanupmultimodesel_data_31 <= panel_obj->anim_frame) {
        jfgMod062RowChars()[0] = (s8)gameType;
    }

    switch ((s32)gameType) {
    case JFG_MULTI_MODE_BATTLE:
        frontcleanupmultimodeselect_step_1(frame_delta, 0U);
        break;
    case JFG_MULTI_MODE_RACING:
        frontcleanupmultimodeselect_step_2(frame_delta, NULL);
        break;
    case JFG_MULTI_MODE_TARGET:
        frontcleanupmultimodeselect_step_3(frame_delta);
        break;
    default:
        break;
    }

    camSetScissor(jfgMultiGfxCursor());
}
