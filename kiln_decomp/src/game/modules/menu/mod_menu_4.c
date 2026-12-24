/* HUD instrument panel display-list rendering, tribal bear bar animation, weapon charge/ammo readout, and cleanup. */

#include <stdio.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b05.h"

void frontdisplayregion_step_7(s32 delta_frames) {
    s16 *bear_bar_timer = jfgHudBearBarTimerPtr();
    Wave6bModsMenuJfgHudObjSlot *slots = jfgHudObjSlots();
    s16 timer = *bear_bar_timer;

    if (timer != 0) {
        if (slots[6].pos.x < JFG_HUD_BEAR_BAR_MAX_X) {
            slots[6].pos.x += (f32)(delta_frames * JFG_HUD_BEAR_BAR_STEP_SPEED);
            if (slots[6].pos.x > JFG_HUD_BEAR_BAR_MAX_X) {
                slots[6].pos.x = JFG_HUD_BEAR_BAR_MAX_X;
            }
        }
        timer = (s16)(timer - delta_frames);
        *bear_bar_timer = timer;
        if (timer < 0) {
            *bear_bar_timer = 0;
        }
    } else if (slots[6].pos.x > JFG_HUD_BEAR_BAR_MIN_X) {
        slots[6].pos.x -= (f32)(delta_frames * JFG_HUD_BEAR_BAR_STEP_SPEED);
        if (slots[6].pos.x < JFG_HUD_BEAR_BAR_MIN_X) {
            slots[6].pos.x = JFG_HUD_BEAR_BAR_MIN_X;
        }
    }
}

void frontdisplayregion_step_8(BytePtr player_state_raw, s32 delta_frames) {
    Wave6bModsMenuJfgHudPlayerState *player_state = jfgHudPlayerStateFromBytes(player_state_raw);
    const JfgHudGameState *game_state = jfgHudGetGame();
    Wave6bModsMenuJfgHudObjSlot *slots = jfgHudObjSlots();
    Mtx44 mtx;
    f32 slide_offset = slots[5].pos.x - JFG_HUD_MSG_HIDDEN_X;
    u32 bear_vtx_hdr_addr = jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_7);
    u32 top_vtx_hdr_addr = jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_2);

    camCopyOrthoMatrix(&mtx);
    matrixTranslate(JFG_HUD_MSG_POS_X, slots[5].pos.y, slots[5].pos.z, &mtx);
    matrixScale(slide_offset, 1.0f, 1.0f, &mtx);
    mathMtxF2L(&mtx, jfgHudWordAsOpaque((s32)frontmtx));

    texDPInit(jfgHudGlobalGfxCursor());
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_WHITE);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_BLACK_OPAQUE);
    texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudWordAsOpaque(gMainExtData_192), 0, 0);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_MTX, frontmtx + JFG_MENU_KSEG0_WRAP_BASE);
    frontmtx += 0x40U;

    jfgHudEmitGlobalGfxCmd(
        ((((bear_vtx_hdr_addr & 6U) | 0x40U) & 0xFFU) << 16) | JFG_HUD_DL_OP_VTX_BEAR_BAR_HDR,
        bear_vtx_hdr_addr
    );
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_TRI_BEAR_BAR,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_8)
    );
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);

    texDPTextureX(jfgHudGlobalGfxCursor(), NULL, 0, 0);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_SHADOW_ENV);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_SHADOW_PRIM);
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_VTX_SHADOW_SETUP,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_1)
    );
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_TRI_SHADOW_BAR,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_9)
    );

    if (slots[5].pos.x > JFG_HUD_MSG_HIDDEN_X) {
        const JfgHudMsgQueue *msg_queues = jfgHudMsgQueues();
        const char *msg_text = jfgHudFrontTextStr((s32)msg_queues[player_state->player_idx].text_id);
        f32 text_x = (slots[5].pos.x - 122.0f) + 90.0f;
        f32 text_y = JFG_HUD_SCREEN_HALF_H - slots[5].pos.y;
        u32 uly = (u32)(s32)((JFG_HUD_SCREEN_HALF_H - (slots[5].pos.y + 8.0f)) * 4.0f) & 0xFFFU;
        u32 lrx = (u32)(s32)((slots[5].pos.x + JFG_HUD_SCREEN_HALF_W) * 4.0f) & 0xFFFU;
        u32 lry = (u32)(s32)((JFG_HUD_SCREEN_HALF_H - (slots[5].pos.y - 8.0f)) * 4.0f) & 0xFFFU;

        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);
        fontUseFont(JFG_HUD_FONT_DEFAULT);
        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_SETSCISSOR_MSG_UL | uly, (lrx << 12) | lry);

        fontColour(0, 0, 0, (s8)JFG_HUD_ALPHA_MAX, JFG_HUD_ALPHA_MAX);
        jfgHudPrintXY(jfgHudGlobalGfxCursor(), (s32)text_x, (s32)text_y, msg_text, JFG_HUD_MSG_FONT_FLAGS);

        fontColour(0, (s8)JFG_HUD_ALPHA_MAX, (s8)JFG_HUD_ALPHA_MAX, (s8)JFG_HUD_ALPHA_MAX, JFG_HUD_ALPHA_MAX);
        jfgHudPrintXY(
            jfgHudGlobalGfxCursor(),
            (s32)(text_x + 1.0f),
            (s32)(text_y + 1.0f),
            msg_text,
            JFG_HUD_MSG_FONT_FLAGS
        );
        camSetScissor(jfgHudGlobalGfxCursor());
    }

    if (slots[6].pos.x > JFG_HUD_BEAR_BAR_MIN_X) {
        const JfgHudStreamVtx *src_vtx = jfgHudBearBarSrcVtx();
        const s32 *src_x = jfgHudBearBarXTable();
        JfgHudStreamVtx *dst_vtx = jfgHudFrontVtxCursor();
        u32 vtx_seg0 = frontvtx + JFG_MENU_KSEG0_WRAP_BASE;
        s32 scissor_x1;
        s32 scissor_y0;
        u32 scissor_ulx;
        u32 scissor_uly;
        u32 scissor_lrx;
        u32 scissor_lry;
        f32 tribal_x;
        s32 num_x;
        s32 num_y;
        char count_buf[32];
        s32 i;

        camCopyOrthoMatrix(&mtx);
        slide_offset = slots[6].pos.x - JFG_HUD_BEAR_BAR_MIN_X;
        matrixTranslate(JFG_HUD_BEAR_BAR_MIN_X, slots[6].pos.y, slots[6].pos.z, &mtx);
        mathMtxF2L(&mtx, jfgHudWordAsOpaque((s32)frontmtx));

        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_WHITE);
        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_BLACK_OPAQUE);
        texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudWordAsOpaque(gMainExtData_192), 0, 0);
        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_MTX, frontmtx + JFG_MENU_KSEG0_WRAP_BASE);
        frontmtx += 0x40U;

        jfgHudEmitGlobalGfxCmd(
            ((((vtx_seg0 & 6U) | 0x40U) & 0xFFU) << 16) | JFG_HUD_DL_OP_VTX_BEAR_BAR_HDR,
            vtx_seg0
        );

        for (i = 0; i < JFG_HUD_BEAR_BAR_VTX_COUNT; i++) {
            if (i < JFG_HUD_BEAR_BAR_FIXED_VERTS) {
                dst_vtx[i].x = (s16)src_x[i];
            } else {
                dst_vtx[i].x = (s16)(s32)((f32)src_x[i] + slide_offset);
            }
            dst_vtx[i].y = src_vtx[i].y;
            dst_vtx[i].z = src_vtx[i].z;
            dst_vtx[i].r = src_vtx[i].r;
            dst_vtx[i].g = src_vtx[i].g;
            dst_vtx[i].b = src_vtx[i].b;
            dst_vtx[i].a = src_vtx[i].a;
        }
        frontvtx += (u32)(JFG_HUD_BEAR_BAR_VTX_COUNT * sizeof(JfgHudStreamVtx));

        scissor_x1 = (s32)((slots[6].pos.x - 5.0f) + JFG_HUD_SCREEN_HALF_W);
        jfgHudEmitGlobalGfxCmd(
            JFG_HUD_DL_CMD_TRI_BEAR_BAR,
            jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_8)
        );
        scissor_y0 = (s32)((JFG_HUD_SCREEN_HALF_H - slots[6].pos.y) - 8.0f);
        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);

        texDPTextureX(jfgHudGlobalGfxCursor(), NULL, 0, 0);
        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_SHADOW_ENV);
        jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_SHADOW_PRIM);
        jfgHudEmitGlobalGfxCmd(
            JFG_HUD_DL_CMD_VTX_SHADOW_SETUP,
            jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_1)
        );
        jfgHudEmitGlobalGfxCmd(
            JFG_HUD_DL_CMD_TRI_SHADOW_BAR,
            jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_9)
        );

        scissor_ulx = (u32)(s32)((f32)JFG_HUD_BEAR_BAR_SCISSOR_ULX * 4.0f) & 0xFFFU;
        scissor_uly = (u32)(s32)((f32)scissor_y0 * 4.0f) & 0xFFFU;
        scissor_lrx = (u32)(s32)((f32)scissor_x1 * 4.0f) & 0xFFFU;
        scissor_lry = (u32)(s32)((f32)(scissor_y0 + JFG_HUD_BEAR_BAR_SCISSOR_H) * 4.0f) & 0xFFFU;
        jfgHudEmitGlobalGfxCmd(
            JFG_HUD_DL_OP_SETSCISSOR | (scissor_ulx << 12) | scissor_uly,
            (scissor_lrx << 12) | scissor_lry
        );

        camStandardOrtho(jfgHudGlobalGfxCursor(), jfgHudGlobalMtxCursor());

        tribal_x = ((slots[6].pos.x - JFG_HUD_BEAR_BAR_MIN_X) + (-251.0f)) + 20.0f;
        slots[JFG_HUD_TRIBAL_OBJ_SLOT].pos.x = tribal_x;
        slots[JFG_HUD_TRIBAL_OBJ_SLOT].pos.y = JFG_HUD_TRIBAL_ROW_Y;
        num_x = (s32)(tribal_x + JFG_HUD_TRIBAL_TEXT_OFFSET_X);
        slots[JFG_HUD_TRIBAL_OBJ_SLOT].extra = 1.0f;
        frontDrawObj(JFG_HUD_TRIBAL_OBJ_SLOT);

        slots[JFG_HUD_TRIBAL_OBJ_SLOT].pos.x += JFG_HUD_TRIBAL_COL_STEP;
        slots[JFG_HUD_TRIBAL_OBJ_SLOT].extra = 2.0f;
        frontDrawObj(JFG_HUD_TRIBAL_OBJ_SLOT);

        slots[JFG_HUD_TRIBAL_OBJ_SLOT].pos.x += JFG_HUD_TRIBAL_COL_STEP;
        slots[JFG_HUD_TRIBAL_OBJ_SLOT].extra = 0.0f;
        frontDrawObj(JFG_HUD_TRIBAL_OBJ_SLOT);

        fontUseFont(JFG_HUD_FONT_DEFAULT);
        fontColour(
            (s8)JFG_HUD_ALPHA_MAX,
            (s8)JFG_HUD_ALPHA_MAX,
            (s8)JFG_HUD_ALPHA_MAX,
            (s8)JFG_HUD_ALPHA_MAX,
            JFG_HUD_ALPHA_MAX
        );
        fontBackground(0, 0, 0, 0);

        num_y = (s32)(JFG_HUD_TRIBAL_TEXT_BASE_Y - JFG_HUD_TRIBAL_ROW_Y);
        sprintf(count_buf, jfgHudStr(&gMod014_frontdisplayregion_data_40), (s32)game_state->tribals[0]);
        jfgHudPrintXY(jfgHudGlobalGfxCursor(), num_x, num_y, count_buf, 0);

        num_x += JFG_HUD_TRIBAL_TEXT_STEP_X;
        sprintf(count_buf, jfgHudStr(&gMod014_frontdisplayregion_data_41), (s32)game_state->tribals[1]);
        jfgHudPrintXY(jfgHudGlobalGfxCursor(), num_x, num_y, count_buf, 0);

        num_x += JFG_HUD_TRIBAL_TEXT_STEP_X;
        sprintf(count_buf, jfgHudStr(&gMod014_frontdisplayregion_data_42), (s32)game_state->tribals[2]);
        jfgHudPrintXY(jfgHudGlobalGfxCursor(), num_x, num_y, count_buf, 0);

        objtrans = JFG_HUD_ALPHA_MAX;
        camSetScissor(jfgHudGlobalGfxCursor());
    }

    camCopyOrthoMatrix(&mtx);
    matrixTranslate(-141.0f, 107.0f, 0.0f, &mtx);
    mathMtxF2L(&mtx, jfgHudWordAsOpaque((s32)frontmtx));

    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_MTX, frontmtx + JFG_MENU_KSEG0_WRAP_BASE);
    frontmtx += 0x40U;

    texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudWordAsOpaque(gMainExtData_191), 0, 0);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_WHITE);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_BLACK_OPAQUE);
    jfgHudEmitGlobalGfxCmd(
        ((((top_vtx_hdr_addr & 6U) | 0xA0U) & 0xFFU) << 16) | JFG_HUD_DL_OP_VTX | 0xD0U,
        top_vtx_hdr_addr
    );
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_TRI_HUD_A,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_3)
    );

    texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudWordAsOpaque(gMainExtData_192), 0, 0);
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_TRI_HUD_B,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_4)
    );

    texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudWordAsOpaque(gMainExtData_193), 0, 0);
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_TRI_BEAR_BAR,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_5)
    );

    texDPTextureX(jfgHudGlobalGfxCursor(), NULL, 0, 0);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_SHADOW_ENV);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_SHADOW_PRIM);
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_VTX_SHADOW_SETUP,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_1)
    );
    jfgHudEmitGlobalGfxCmd(
        JFG_HUD_DL_CMD_TRI_HUD_C,
        jfgHudDataWordAddr(&gMod014_frontdisplayregion_data_6)
    );

    frontdisplayregion_step_5(delta_frames);
    camStandardOrtho(jfgHudGlobalGfxCursor(), jfgHudGlobalMtxCursor());

    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, JFG_HUD_COLOR_BLACK_OPAQUE);
    jfgHudEmitGlobalGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, JFG_HUD_COLOR_WHITE);
    sprSetTextureFilter(1);
    frontDrawObj(4);
    frontDrawObj(5);
    frontDrawObj(6);
}

void frontdisplayregion_step_9(s32 delta_frames) {
    s32 player_count = 0;
    JfgHudPlayerObj **player_list = jfgHudGetPlayerList(&player_count);
    Wave6bModsMenuJfgHudPlayerState *player_state = player_list[0]->state;
    JfgHudSaveChar *save_char = jfgHudSaveCharFromOpaque(
        mainGetGameCharacter((s32)player_state->player_idx, (s32)player_state->character_id)
    );
    Wave6bModsMenuJfgHudObjSlot *slots = jfgHudObjSlots();
    OpaquePtr *frontend_ptrs = jfgHudFrontendPtrs();
    u8 weapon_id = save_char->selected_weapon;
    s32 weapon_item_id = (s32)weapon_id + JFG_HUD_WEAPON_ITEM_BASE;
    u8 cur_weapon;
    u32 bar_alpha;
    s32 heat_level = 0;
    JfgHudRect *bar_segs;
    s32 seg_idx;

    if (gMod014_frontdisplayregion_data_33 != (s32)weapon_id) {
        gMod014_frontdisplayregion_data_33 = (s32)weapon_id;
        if ((s32)weapon_id != JFG_HUD_WEAPON_SENTINEL) {
            freeFrontEndItem((s16)weapon_item_id);
        }
    }

    gMainExtData_229 = (s16)weapon_item_id;
    frontdisplayregion_step_8(jfgHudPlayerStateAsBytes(player_state), delta_frames);

    if (frontend_ptrs[weapon_item_id] == NULL) {
        loadFrontEndItem(weapon_item_id);
    }

    sprSetTextureFilter(0);
    frontDrawObj(1);

    cur_weapon = save_char->selected_weapon;
    if (cur_weapon == JFG_HUD_WEAPON_ID_MACHINE_GUN) {
        bar_alpha = JFG_HUD_BAR_ALPHA_ACTIVE;
        heat_level = (s32)player_state->weapon_heat_542;
    } else if ((cur_weapon == JFG_HUD_WEAPON_ID_SHOTGUN) ||
               (cur_weapon == JFG_HUD_WEAPON_ID_TRIROCKET) ||
               (cur_weapon == JFG_HUD_WEAPON_ID_FLAMETHROWER)) {
        s32 max_charge = controlGetMaxCharge(save_char, cur_weapon);
        s32 cur_charge = (s32)player_state->weapon_charge_53E;

        if (save_char->selected_weapon == JFG_HUD_WEAPON_ID_SHOTGUN) {
            max_charge -= JFG_HUD_CHARGE_OFFSET_SHOTGUN;
            cur_charge -= JFG_HUD_CHARGE_OFFSET_SHOTGUN;
        }
        bar_alpha = JFG_HUD_BAR_ALPHA_ACTIVE;
        heat_level = JFG_HUD_HEAT_BAR_MAX - ((cur_charge * JFG_HUD_HEAT_BAR_MAX) / max_charge);
    } else {
        bar_alpha = JFG_HUD_BAR_ALPHA_INACTIVE;
    }

    bar_segs = jfgHudChargeBarSegs();
    for (seg_idx = 0; seg_idx < JFG_HUD_CHARGE_BAR_SEGMENTS; seg_idx++) {
        s32 red;
        s32 green;

        if (heat_level >= JFG_HUD_HEAT_SEG_STEP) {
            red = JFG_HUD_COLOR_CHANNEL_MAX;
            green = 0;
            heat_level -= JFG_HUD_HEAT_SEG_STEP;
        } else {
            red = heat_level * 6;
            green = JFG_HUD_COLOR_CHANNEL_MAX - red;
            heat_level = 0;
        }
        bar_segs[seg_idx].color = ((u32)red << 24) | ((u32)green << 16) | bar_alpha;
    }

    frontDrawRectangles(
        jfgHudGlobalGfxCursor(),
        jfgHudCountAsS16Ptr(JFG_HUD_CHARGE_BAR_RECT_TOTAL),
        &gMod014_frontdisplayregion_data_18,
        0
    );

    if (slots[4].pos.y < JFG_HUD_BG_TRANS_Y_THRESHOLD) {
        slots[7].extra -= slots[7].extra * JFG_HUD_BG_TRANS_LERP;
    } else {
        slots[7].extra += (1.0f - slots[7].extra) * JFG_HUD_BG_TRANS_LERP;
    }

    frontDrawObj(7);
    sprSetTextureFilter(1);

    frontPrintNum(
        (s32)save_char->ammo[save_char->selected_weapon],
        (s32)slots[9].pos.x,
        (s32)slots[9].pos.y,
        JFG_HUD_NUM_TEX_LARGE,
        JFG_HUD_NUM_MIN_DIGITS,
        (s32)JFG_HUD_AMMO_COLOR_ACTIVE,
        (s32)JFG_HUD_AMMO_COLOR_PAD
    );
    frontPrintNum(
        (s32)save_char->max_ammo[save_char->selected_weapon],
        (s32)slots[10].pos.x,
        (s32)slots[10].pos.y,
        JFG_HUD_NUM_TEX_SMALL,
        JFG_HUD_NUM_MIN_DIGITS,
        (s32)JFG_HUD_MAX_AMMO_COLOR_ACTIVE,
        (s32)JFG_HUD_MAX_AMMO_COLOR_PAD
    );
}

void frontCleanupInstruments(void) {
    freeFrontEndList(jfgHudDataAsS16Ptr(&gMod014_frontdisplayregion_data_16));
    frontdisplayregion_step_6();
    instFreeHealthMeter();
}
