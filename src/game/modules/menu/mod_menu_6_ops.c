/* Jet Force Gemini options page update, sub-menu navigation, cheat toggles, and display rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b12.h"

static void optUpdateModelVisuals(s32 delta, s32 selected_opt) {
    JfgOptObj *opt_obj = gMainExtData_208;
    JfgOptSubState *substate = *opt_obj->state_6C;
    JfgOptMesh *mesh = substate->mesh;
    JfgOptFrameTables *frame_tables = jfgMod037FrameTables();
    const s8 *slot_tex_ids = jfgMod037SlotTexIds();
    const JfgOptModeTables *mode_tables = jfgMod037ModeTables();
    s32 screen_mode = frontGetScreenMode();
    s32 slot_idx;
    s32 group_idx;

    substate->frame_delta = (s8)delta;
    objAnimDframe(opt_obj, jfgMod037GetAnimRate(), (f32)delta);

    if ((screen_mode & 1) != 0) {
        frame_tables->slot_frames[6] = 1;
        frame_tables->slot_frames[3] = 2;
    } else {
        frame_tables->slot_frames[6] = 0;
        frame_tables->slot_frames[3] = frame_tables->split_frames[frontGet2PlayerSplit()];
    }
    frame_tables->slot_frames[0] = frame_tables->stereo_frames[frontGetStereoMode()];

    for (slot_idx = 0; slot_idx < JFG_OPT_OPTION_COUNT; slot_idx += 1) {
        JfgOptTexAnimState *anim = substate->tex_anims;
        s16 *out = substate->tex_frame_outputs[(s32)substate->buf_idx];
        s32 anim_count = (s32)mesh->num_tex_anims;
        s32 anim_idx;

        for (anim_idx = 0; anim_idx < anim_count; anim_idx += 1, anim += 1) {
            s32 tex_id = (s32)(anim->tex_id_flags & 0xFFU);
            const JfgOptTexHeader *tex_hdr = mesh->tex_slots[tex_id].tex_hdr;

            if (tex_id == (s32)slot_tex_ids[slot_idx]) {
                anim->frame_q8 = (s16)((s32)frame_tables->slot_frames[slot_idx] << 8);
            }

            *out = (s16)((anim->frame_q8 >> 8) * tex_hdr->frame_stride);
            out += 1;
            if (anim->frame2_q8 >= 0) {
                *out = (s16)((anim->frame2_q8 >> 8) * tex_hdr->frame_stride);
                out += 1;
            }
        }
    }

    for (group_idx = 0; group_idx < (s32)mesh->num_groups; group_idx += 1) {
        s32 group_id = (s32)mesh->groups[group_idx].group_id;
        u8 rgb;
        u8 alpha = 0xFFU;

        if (group_id == (s32)mode_tables->opt_group_ids[selected_opt]) {
            s16 pulse_angle = jfgMod037GetPulseAngle();

            rgb = (u8)(s32)((Sinf((u32)(s32)pulse_angle) * 55.0f) + 200.0f);
            jfgMod037SetPulseAngle((s16)(pulse_angle + (delta << 10)));
        } else {
            rgb = 0x60U;
            if (((frontGetScreenMode() & 1) != 0) && (selected_opt == 3)) {
                alpha = 0x70U;
            }
        }

        if ((group_id != 6) && (group_id != 1)) {
            s32 vtx_start = (s32)mesh->groups[group_idx].vtx_start;
            s32 rem = (s32)mesh->groups[group_idx + 1].vtx_start - vtx_start;
            JfgOptVertex *vtx = &substate->vtx_buffers[(s32)substate->buf_idx][vtx_start];

            while (rem != 0) {
                vtx->r = rgb;
                vtx->g = rgb;
                vtx->b = rgb;
                vtx->a = alpha;
                vtx += 1;
                rem -= 1;
            }
        }
    }
}

static s32 optDrawBackdropAndHeader(s32 cx, s32 cy, s32 selected_opt) {
    BytePtr *gfx_dl = jfgOptGfxCursor();
    JfgOptFrontSlot *slots = jfgOptCurrentSlots();
    f32 box_h_f = jfgMod037GetBoxHalfHeight();
    s32 half_w = (s32)gMod037_frontcleanupoptionspage_bss_7;
    s32 half_h = (s32)box_h_f;
    s32 x0 = cx - half_w;
    s32 y0 = cy - half_h;
    s32 x1 = cx + half_w;
    s32 y1 = cy + half_h;
    u32 scissor_x0 = (u32)(s32)((f32)x0 * 4.0f) & 0xFFFU;
    u32 scissor_y0 = (u32)(s32)((f32)y0 * 4.0f) & 0xFFFU;
    u32 scissor_x1 = (u32)(s32)((f32)x1 * 4.0f) & 0xFFFU;
    u32 scissor_y1 = (u32)(s32)((f32)y1 * 4.0f) & 0xFFFU;
    s32 text_y;

    camStandardPersp(gfx_dl, jfgOptMtxCursor());
    frontDrawObj(JFG_OPT_OBJ_PANEL);
    frontDrawObj(JFG_OPT_OBJ_BG_GRID);

    slots[JFG_OPT_OBJ_BORDER_BOTTOM].pos.y = -box_h_f;
    slots[JFG_OPT_OBJ_BORDER_TOP].pos.y = box_h_f;
    frontDrawObj(JFG_OPT_OBJ_BORDER_TOP);
    frontDrawObj(JFG_OPT_OBJ_BORDER_BOTTOM);

    texDPTextureX(gfx_dl, NULL, 0, 0);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_SETENVCOLOR, JFG_OPT_DL_BACKDROP_ENV_ALPHA);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_SETPRIMCOLOR, JFG_OPT_DL_BACKDROP_PRIM);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_DL, jfgOptBackdropDlAddr());
    jfgOptEmitGfxCmd(
        JFG_OPT_DL_CMD_FILLRECT | (((u32)x1 & 0x3FFU) << 14) | (((u32)y1 & 0x3FFU) << 2),
        (((u32)x0 & 0x3FFU) << 14) | (((u32)y0 & 0x3FFU) << 2)
    );
    jfgOptEmitGfxCmd(
        JFG_OPT_DL_CMD_SETSCISSOR | (scissor_x0 << 12) | scissor_y0,
        (scissor_x1 << 12) | scissor_y1
    );

    text_y = (cy - half_h) + 3;
    fontUseFont(2);
    fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_RDPPIPESYNC, 0U);
    jfgOptPrintXY(gfx_dl, cx, text_y, front_text[JFG_OPT_TEXT_HEADER_BASE + selected_opt], JFG_OPT_ALIGN_CENTER);

    return text_y + JFG_OPT_ROW_STEP_Y;
}

static void optHandleTargetControl(
    BytePtr *gfx_dl,
    s32 cx,
    s32 text_y,
    s32 move_up,
    s32 move_down,
    s32 move_left,
    s32 move_right
) {
    const s32 *player_labels = jfgMod037PlayerLabels();
    const s32 *target_labels = jfgMod037TargetLabels();
    s32 row_y = text_y + 4;
    s32 joy_idx;

    if (move_up != 0) {
        if (gMod037_frontcleanupoptionspage_bss_14 > 0) {
            amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
            gMod037_frontcleanupoptionspage_bss_14 -= 1;
        } else {
            amSndPlay(JFG_OPT_SFX_INVALID, NULL);
        }
    }

    if (move_down != 0) {
        if (gMod037_frontcleanupoptionspage_bss_14 < (numberOfJoypads - 1)) {
            amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
            gMod037_frontcleanupoptionspage_bss_14 += 1;
        } else {
            amSndPlay(JFG_OPT_SFX_INVALID, NULL);
        }
    }

    if (gMod037_frontcleanupoptionspage_bss_14 < 0) {
        gMod037_frontcleanupoptionspage_bss_14 = 0;
    }
    if (gMod037_frontcleanupoptionspage_bss_14 >= numberOfJoypads) {
        gMod037_frontcleanupoptionspage_bss_14 = numberOfJoypads - 1;
    }

    if ((move_left != 0) || (move_right != 0)) {
        s32 sel_joy = gMod037_frontcleanupoptionspage_bss_14;

        amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
        frontSetTargetControl(sel_joy, ((s32)frontGetTargetControl(sel_joy) ^ 1) & 1);
    }

    for (joy_idx = 0; joy_idx < JFG_OPT_JOY_SLOTS; joy_idx += 1) {
        if (joy_idx == gMod037_frontcleanupoptionspage_bss_14) {
            fontColour((s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
        }
        if (joy_idx >= numberOfJoypads) {
            fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0x62);
        }

        jfgOptPrintXY(gfx_dl, cx - 0x20, row_y, player_labels[joy_idx], JFG_OPT_ALIGN_RIGHT);
        jfgOptPrintXY(
            gfx_dl,
            cx - 0x20,
            row_y,
            target_labels[frontGetTargetControl(joy_idx)],
            JFG_OPT_ALIGN_LEFT
        );
        fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
        row_y += JFG_OPT_ROW_STEP_Y;
    }
}

static void optHandleCheats(
    BytePtr *gfx_dl,
    s32 cx,
    s32 text_y,
    s32 move_up,
    s32 move_down,
    s32 move_left,
    s32 move_right
) {
    u8 cheat_masks[JFG_OPT_CHEAT_SLOTS];
    s32 cheat_names[JFG_OPT_CHEAT_SLOTS];
    u8 unlocked_mask = gMainExtData_188;
    s32 row = 1;

    jfgMod037LoadCheatData(cheat_masks, cheat_names);
    if ((unlocked_mask == 0U) || (cheat_masks[1] == 0U)) {
        return;
    }

    while (cheat_masks[row] != 0U) {
        if (row == gMod037_frontcleanupoptionspage_bss_15) {
            if (move_up != 0) {
                s32 cand;

                for (cand = row - 1; cheat_masks[cand] != 0U; cand -= 1) {
                    if ((cheat_masks[cand] & unlocked_mask) != 0U) {
                        gMod037_frontcleanupoptionspage_bss_15 = cand;
                        move_up = 0;
                        amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
                        break;
                    }
                }
            } else if (move_down != 0) {
                s32 cand;

                for (cand = row + 1; cheat_masks[cand] != 0U; cand += 1) {
                    if ((cheat_masks[cand] & unlocked_mask) != 0U) {
                        gMod037_frontcleanupoptionspage_bss_15 = cand;
                        move_down = 0;
                        amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
                        break;
                    }
                }
            } else if ((move_left != 0) || (move_right != 0)) {
                if (row == 1) {
                    rainbowblood = (u8)((rainbowblood + 1U) & 1U);
                }
                if (row == 2) {
                    deformedchars = (u8)((deformedchars + 1U) & 1U);
                }
                if (row == 3) {
                    antsasmrpants = (u8)((antsasmrpants + 1U) & 1U);
                }
                amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
            }

            fontColour((s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
        } else {
            fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
        }

        if ((cheat_masks[row] & unlocked_mask) != 0U) {
            s32 status_idx = JFG_OPT_TEXT_CHEAT_OFF;

            if (((row == 1) && (rainbowblood != 0U)) ||
                ((row == 2) && (deformedchars != 0U)) ||
                ((row == 3) && (antsasmrpants != 0U))) {
                status_idx = JFG_OPT_TEXT_CHEAT_ON;
            }

            jfgOptPrintXY(gfx_dl, cx - 0x32, text_y, cheat_names[row], JFG_OPT_ALIGN_LEFT);
            jfgOptPrintXY(gfx_dl, cx + 0x32, text_y, front_text[status_idx], JFG_OPT_ALIGN_RIGHT);
            text_y += JFG_OPT_ROW_STEP_Y;
        }

        row += 1;
    }
}

static void optHandleScreenMode(
    BytePtr *gfx_dl,
    s32 cx,
    s32 text_y,
    s32 btn_c_down,
    s32 btn_c_up,
    s32 move_left,
    s32 move_right
) {
    const s32 *screen_labels = jfgMod037ScreenLabels();
    s32 screen_mode = frontGetScreenMode();
    s32 wide_adjust;
    s32 row_y;

    if ((move_left != 0) || (move_right != 0)) {
        screen_mode ^= 1;
        viNoClear();
        viNoZbufferRealloc = 1;
        viChangeMode(screen_mode);
        amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
    }
    frontSetScreenMode(screen_mode);

    wide_adjust = (s32)frontGetWideAdjust();
    if (btn_c_down != 0) {
        wide_adjust -= 1;
    }
    if (btn_c_up != 0) {
        wide_adjust += 1;
    }
    jfgOptSetWideAdjust(wide_adjust);

    jfgOptPrintXY(
        gfx_dl,
        cx,
        text_y,
        screen_labels[frontGetScreenMode() & 3],
        JFG_OPT_ALIGN_CENTER
    );

    row_y = text_y + JFG_OPT_ROW_STEP_Y;
    fontColour((s8)0xFFU, (s8)0xFFU, 0, (s8)0xFFU, 0xFF);
    jfgOptPrintWideLabelA(gfx_dl, cx - 0x2D, row_y);
    fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
    jfgOptPrintXY(gfx_dl, cx, row_y, front_text[JFG_OPT_TEXT_WIDE_A], JFG_OPT_ALIGN_CENTER);

    row_y += JFG_OPT_ROW_STEP_Y;
    fontColour((s8)0xFFU, (s8)0xFFU, 0, (s8)0xFFU, 0xFF);
    jfgOptPrintWideLabelB(gfx_dl, cx - 0x2D, row_y);
    fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
    jfgOptPrintXY(gfx_dl, cx, row_y, front_text[JFG_OPT_TEXT_WIDE_B], JFG_OPT_ALIGN_CENTER);
}

static void optDrawConfirmPrompt(
    BytePtr *gfx_dl,
    s32 cx,
    s32 text_y,
    s32 prompt_idx,
    s32 highlight_no,
    s32 delta
) {
    s16 step = jfgMod037GetPulseStep();
    s16 pulse_val = (s16)(jfgMod037GetHighlightVal() + (delta * step));
    s32 row_y;

    if (pulse_val >= 0x100) {
        pulse_val = (s16)(0x1FE - pulse_val);
        jfgMod037SetPulseStep((s16)-step);
    } else if (pulse_val < 0) {
        pulse_val = (s16)-pulse_val;
        jfgMod037SetPulseStep((s16)-step);
    }
    jfgMod037SetHighlightVal(pulse_val);

    jfgOptPrintXY(gfx_dl, cx, text_y, front_text[prompt_idx], JFG_OPT_ALIGN_CENTER);
    row_y = text_y + JFG_OPT_ROW_STEP_Y;

    if (highlight_no != 0) {
        fontColour(0, (s8)pulse_val, (s8)0xFFU, (s8)0xFFU, 0xFF);
    }
    jfgOptPrintXY(gfx_dl, cx + 0x19, row_y, front_text[JFG_OPT_TEXT_NO], JFG_OPT_ALIGN_CENTER);

    if (highlight_no == 0) {
        fontColour(0, (s8)pulse_val, (s8)0xFFU, (s8)0xFFU, 0xFF);
    } else {
        fontColour(0, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, 0xFF);
    }
    jfgOptPrintXY(gfx_dl, cx - 0x19, row_y, front_text[JFG_OPT_TEXT_YES], JFG_OPT_ALIGN_CENTER);
}

static void optHandleHubNav(
    s32 btn_confirm,
    s32 btn_back,
    s32 move_up,
    s32 move_down,
    s32 move_left,
    s32 move_right
) {
    s32 selected_opt = jfgMod037GetSelectedOption();
    s32 prev_opt;

    if (btn_confirm != 0) {
        gMod037_frontcleanupoptionspage_data_12 = selected_opt;
        amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
        return;
    }

    if (btn_back != 0) {
        s32 page_mode = gMod037_frontcleanupoptionspage_bss_13;

        if ((page_mode == 0) && (gMod037_frontcleanupoptionspage_bss_16 >= JFG_OPT_WAIT_FRAMES)) {
            amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
            mainTitlePageInit();
            mainSaveGlobalFlags();
            gMod037_frontcleanupoptionspage_bss_18 = 1.0f;
        } else if (page_mode == 1) {
            pauseSetScreen(1);
            mainSaveGlobalFlags();
            gMod037_frontcleanupoptionspage_bss_18 = 1.0f;
        }
        return;
    }

    prev_opt = selected_opt;
    if (move_down != 0) {
        selected_opt = (selected_opt == 6) ? 1 : (selected_opt + 2);
    }
    if (move_up != 0) {
        selected_opt = (selected_opt == 1) ? 6 : (selected_opt - 2);
    }
    if (move_left != 0) {
        selected_opt -= 1;
    }
    if (move_right != 0) {
        selected_opt += 1;
    }
    if (selected_opt < 0) {
        selected_opt = 7;
    }
    if (selected_opt >= JFG_OPT_OPTION_COUNT) {
        selected_opt = 0;
    }

    if (((frontGetScreenMode() & 1) != 0) && (selected_opt == 3)) {
        if (move_down != 0) {
            selected_opt = 5;
        } else if (move_up != 0) {
            selected_opt = 1;
        } else if (move_right != 0) {
            selected_opt = 4;
        } else {
            selected_opt = 2;
        }
    }

    jfgMod037SetSelectedOption(selected_opt);
    if (selected_opt != prev_opt) {
        amSndPlay(JFG_OPT_SFX_CURSOR, NULL);
    }
}

void frontOptionsPage(s32 delta) {
    BytePtr *gfx_dl = jfgOptGfxCursor();
    const JfgOptModeTables *mode_tables = jfgMod037ModeTables();
    s32 mode;
    f32 target_h;
    f32 box_h;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 cx;
    s32 cy;
    s32 btn_confirm = 0;
    s32 btn_back = 0;
    s32 btn_c_down = 0;
    s32 btn_c_up = 0;
    s32 move_down = 0;
    s32 move_up = 0;
    s32 move_right = 0;
    s32 move_left = 0;
    s32 text_y;
    s32 i;

    if (gMod037_frontcleanupoptionspage_bss_12 != 0) {
        return;
    }

    if (gMod037_frontcleanupoptionspage_bss_16 < JFG_OPT_WAIT_FRAMES) {
        gMod037_frontcleanupoptionspage_bss_16 += delta;
    }

    mode = gMod037_frontcleanupoptionspage_data_12;
    if ((mode == JFG_OPT_MODE_SCREEN) && ((frontGetScreenMode() & 1) == 0)) {
        target_h = JFG_OPT_HEIGHT_WIDESCREEN;
    } else if ((mode == JFG_OPT_MODE_QUIT_CONFIRM) || (mode == JFG_OPT_MODE_SAVE_CONFIRM)) {
        target_h = JFG_OPT_HEIGHT_CONFIRM;
    } else {
        target_h = (f32)mode_tables->mode_box_heights[mode];
    }

    box_h = jfgMod037GetBoxHalfHeight();
    for (i = 0; i < delta; i += 1) {
        box_h += (target_h - box_h) * JFG_OPT_HEIGHT_LERP_RATE;
    }
    jfgMod037SetBoxHalfHeight(box_h);

    viGetCurrentSize(&screen_w, &screen_h);
    cx = (s32)((u32)screen_w >> 1);
    cy = (s32)((u32)screen_h >> 1);

    if (gMod037_frontcleanupoptionspage_bss_18 == 0.0f) {
        btn_confirm = ((u32)frontJoyPressed & JFG_OPT_BTN_CONFIRM) != 0U;
        btn_back = ((u32)frontJoyPressed & JFG_OPT_BTN_BACK) != 0U;
        btn_c_down = ((u32)frontJoyHeld & JFG_OPT_BTN_C_DOWN) != 0U;
        btn_c_up = ((u32)frontJoyHeld & JFG_OPT_BTN_C_UP) != 0U;
        move_down = frontJoyDy > 0;
        move_up = frontJoyDy < 0;
        move_right = frontJoyDx > 0;
        move_left = frontJoyDx < 0;
    }

    rcpClearScreen(gfx_dl, jfgOptMtxArg(), 0);
    texDPInit(gfx_dl);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_SETFILLCOLOR, 0xFFFFFFFFU);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_MOVEWORD_FOG, JFG_OPT_DL_FOG_PARAMS);
    jfgOptEmitGfxCmd(JFG_OPT_DL_CMD_RDPPIPESYNC, 0U);
    pauseClearScreen();
    camSetNo(0);
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_OPT_CAM_FOV, 1);
    camSetView(gfx_dl, NULL);

    optUpdateModelVisuals(delta, jfgMod037GetSelectedOption());
    text_y = optDrawBackdropAndHeader(cx, cy, jfgMod037GetSelectedOption());

    switch (gMod037_frontcleanupoptionspage_data_12) {
        case JFG_OPT_MODE_STEREO: {
            const s32 *stereo_labels = jfgMod037StereoLabels();
            s32 stereo = (s32)frontGetStereoMode();

            if (move_left != 0) {
                amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
                stereo -= 1;
                if (stereo < 0) {
                    stereo = JFG_OPT_STEREO_COUNT - 1;
                }
            }
            if (move_right != 0) {
                amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
                stereo += 1;
                if (stereo >= JFG_OPT_STEREO_COUNT) {
                    stereo = 0;
                }
            }
            frontSetStereoMode(stereo);
            jfgOptPrintXY(gfx_dl, cx, text_y, stereo_labels[frontGetStereoMode()], JFG_OPT_ALIGN_CENTER);
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;
        }

        case JFG_OPT_MODE_CONTROL:
            optHandleTargetControl(gfx_dl, cx, text_y, move_up, move_down, move_left, move_right);
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;

        case JFG_OPT_MODE_BGM_VOL:
            frontSetBgmVolume(
                frontcleanupoptionspage_step_1((s32)frontGetBgmVolume(), JFG_OPT_VOL_BAR_X, text_y)
            );
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;

        case JFG_OPT_MODE_2P_SPLIT: {
            const s32 *split_labels = jfgMod037SplitLabels();

            if ((move_left != 0) || (move_right != 0)) {
                amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
                frontSet2PlayerSplit(frontGet2PlayerSplit() != 0U ? 0 : 1);
            }
            jfgOptPrintXY(gfx_dl, cx, text_y, split_labels[frontGet2PlayerSplit()], JFG_OPT_ALIGN_CENTER);
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;
        }

        case JFG_OPT_MODE_SFX_VOL:
            frontSetSfxVolume(
                frontcleanupoptionspage_step_1((s32)frontGetSfxVolume(), JFG_OPT_VOL_BAR_X, text_y)
            );
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;

        case JFG_OPT_MODE_CHEATS:
            optHandleCheats(gfx_dl, cx, text_y, move_up, move_down, move_left, move_right);
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;

        case JFG_OPT_MODE_SCREEN:
            optHandleScreenMode(gfx_dl, cx, text_y, btn_c_down, btn_c_up, move_left, move_right);
            if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            break;

        case JFG_OPT_MODE_QUIT_CONFIRM:
            if (btn_confirm != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                if (gMod037_frontcleanupoptionspage_bss_5 == 0) {
                    gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
                } else if (gMod037_frontcleanupoptionspage_bss_13 == 1) {
                    gMod037_frontcleanupoptionspage_bss_6 = 0;
                    gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_SAVE_CONFIRM;
                } else {
                    gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_EXIT;
                    mainTitlePageInit();
                }
            } else if (btn_back != 0) {
                gMod037_frontcleanupoptionspage_bss_5 = 0;
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            if ((move_left != 0) || (move_right != 0)) {
                gMod037_frontcleanupoptionspage_bss_5 ^= 1;
                amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
            }
            optDrawConfirmPrompt(
                gfx_dl,
                cx,
                text_y,
                JFG_OPT_TEXT_QUIT_PROMPT,
                gMod037_frontcleanupoptionspage_bss_5 == 0,
                delta
            );
            break;

        case JFG_OPT_MODE_HUB:
            optHandleHubNav(btn_confirm, btn_back, move_up, move_down, move_left, move_right);
            break;

        case JFG_OPT_MODE_SAVE_CONFIRM:
            if (btn_confirm != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                if (gMod037_frontcleanupoptionspage_bss_6 == 0) {
                    const JfgOptGameState *game_state = mainGetGame();

                    amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                    amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                    mainSaveGlobalFlags();
                    mainSaveGame((s32)game_state->save_slot);
                }
                pauseSetNewLevel(0, 0, 0, 3);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_EXIT;
            } else if (btn_back != 0) {
                amSndPlay(JFG_OPT_SFX_CONFIRM, NULL);
                gMod037_frontcleanupoptionspage_data_12 = JFG_OPT_MODE_HUB;
            }
            if ((move_left != 0) || (move_right != 0)) {
                gMod037_frontcleanupoptionspage_bss_6 ^= 1;
                amSndPlay(JFG_OPT_SFX_TOGGLE, NULL);
            }
            optDrawConfirmPrompt(
                gfx_dl,
                cx,
                text_y,
                JFG_OPT_TEXT_SAVE_PROMPT,
                gMod037_frontcleanupoptionspage_bss_6 == 1,
                delta
            );
            break;

        default:
            break;
    }

    camSetScissor(gfx_dl);
}
