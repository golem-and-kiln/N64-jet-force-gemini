/* Weapon selection wheel bar rendering, icon asset streaming, and bear bar timer. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b03.h"

void frontdisplayregion_step_5(s32 unused_arg) {
    s32 player_count = 0;
    JfgMenu3HitObject **player_list;
    JfgMenu3HitObject *player_obj;
    const JfgMenu3PlayerState *player_state;
    const JfgMenu3CharWeaponState *char_state;
    Mtx44 ortho_mtx;
    f32 bar_height;
    u32 vtx_addr;
    s32 scissor_x0;
    s32 scissor_y0;
    s32 scissor_x1;
    s32 base_row_y;
    f32 cur_y;
    f32 cur_y_up;
    u16 needed_mask;
    u8 cur_weapon;
    s32 scan_slot;
    s32 up_slot;
    s32 item_count = 0;
    s16 icon_y[JFG_MENU3_ICON_SLOT_COUNT] = {0};
    s16 icon_slot[JFG_MENU3_ICON_SLOT_COUNT] = {0};
    OpaquePtr *front_ptrs;
    s32 slot_idx;
    s32 draw_idx;

    (void)unused_arg;

    player_list = jfgMenu3GetPlayerList(&player_count);
    if (player_count != 1) {
        return;
    }
    if (gMainExtData_235 >= JFG_MENU3_BAR_TOP_Y) {
        return;
    }

    player_obj = player_list[0];
    player_state = player_obj->state_ptr;
    char_state = mainGetGameCharacter((s32)player_state->player_id, (s32)player_state->char_slot);

    bar_height = JFG_MENU3_BAR_TOP_Y - gMainExtData_235;
    camCopyOrthoMatrix(&ortho_mtx);
    matrixTranslate(
        JFG_MENU3_BAR_X,
        gMainExtData_235 + JFG_MENU3_BAR_Y_OFFSET,
        jfgMenu3S32BitsAsF32(gMainExtData_236),
        &ortho_mtx
    );
    matrixScale(1.0f, bar_height, 1.0f, &ortho_mtx);
    mathMtxF2L(&ortho_mtx, jfgMenu3U32ToOpaque(frontmtx));

    texDPInit(jfgMenu3GlobalGfxSlot());
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETPRIMCOLOR, JFG_MENU3_DL_COLOR_WHITE);
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETENVCOLOR, JFG_MENU3_ALPHA_OPAQUE);
    texDPTextureX(jfgMenu3GlobalGfxSlot(), NULL, 0, 0);
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETENVCOLOR, JFG_MENU3_DL_ENV_BAR_BG);
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETPRIMCOLOR, JFG_MENU3_DL_PRIM_BAR_BG);
    jfgMenu3EmitGlobalGfxCmd(
        JFG_MENU3_DL_CMD_LOAD_PAL,
        jfgMenu3DataAddr(&gMod014_frontdisplayregion_data_1)
    );
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_CMD_MTX, jfgMenu3WordKseg0ToSeg0(frontmtx));
    frontmtx += (u32)sizeof(Mtx44);

    vtx_addr = jfgMenu3DataAddr(&gMod014_frontdisplayregion_data_10);
    jfgMenu3EmitGlobalGfxCmd(
        JFG_MENU3_DL_OP_VTX | (((vtx_addr & 6U) | 0x20U) << 16) | 0x30U,
        vtx_addr
    );
    jfgMenu3EmitGlobalGfxCmd(
        JFG_MENU3_DL_CMD_TRI_20,
        jfgMenu3DataAddr(&gMod014_frontdisplayregion_data_11)
    );
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_RDPPIPESYNC, 0U);

    camStandardOrtho(jfgMenu3GlobalGfxSlot(), jfgMenu3GlobalMtxByteSlot());

    scissor_x0 = (s32)(((gMainExtData_234 + JFG_MENU3_SCISSOR_CENTER_X) - JFG_MENU3_SCISSOR_HALF_W) * 4.0f);
    scissor_y0 = (s32)((JFG_MENU3_SCISSOR_CENTER_Y - gMainExtData_235) * 4.0f);
    scissor_x1 = (s32)((gMainExtData_234 + JFG_MENU3_SCISSOR_CENTER_X + JFG_MENU3_SCISSOR_HALF_W) * 4.0f);
    jfgMenu3EmitGlobalGfxCmd(
        JFG_MENU3_DL_OP_SETSCISSOR | (((u32)scissor_x0 & 0xFFFU) << 12) | JFG_MENU3_SCISSOR_MAX_Y,
        (((u32)scissor_x1 & 0xFFFU) << 12) | ((u32)scissor_y0 & 0xFFFU)
    );

    cur_weapon = char_state->current_weapon;
    base_row_y = (s32)((gMainExtData_235 - JFG_MENU3_BAR_ROW_BASE_OFF) +
                       (gMainExtData_228 + JFG_MENU3_BAR_ICON_Y_OFF));
    cur_y = (f32)base_row_y;
    needed_mask = (u16)(1U << cur_weapon);

    scan_slot = (s32)cur_weapon;
    while (cur_y > JFG_MENU3_ICON_MIN_Y) {
        u16 bit = (u16)(1U << scan_slot);

        if ((char_state->weapon_mask & bit) != 0U) {
            icon_y[item_count] = (s16)(s32)cur_y;
            needed_mask |= bit;
            icon_slot[item_count] = (s16)scan_slot;
            item_count += 1;
            cur_y -= JFG_MENU3_ICON_STEP_Y;
        }
        if (scan_slot == 0) {
            scan_slot = JFG_MENU3_ICON_WRAP_LIMIT;
        } else {
            scan_slot -= 1;
        }
    }

    up_slot = (s32)cur_weapon + 1;
    if (up_slot >= JFG_MENU3_ICON_WRAP_LIMIT) {
        up_slot = 0;
    }
    cur_y_up = (f32)(base_row_y + JFG_MENU3_ICON_STEP_Y_INT);
    while (cur_y_up < JFG_MENU3_ICON_MAX_Y) {
        u16 bit = (u16)(1U << up_slot);

        if ((char_state->weapon_mask & bit) != 0U) {
            icon_y[item_count] = (s16)(s32)cur_y_up;
            needed_mask |= bit;
            icon_slot[item_count] = (s16)up_slot;
            item_count += 1;
            cur_y_up += JFG_MENU3_ICON_STEP_Y;
        }
        if (up_slot == JFG_MENU3_ICON_WRAP_LIMIT) {
            up_slot = 0;
        } else {
            up_slot += 1;
        }
    }

    front_ptrs = jfgMenu3FrontendPtrs();
    for (slot_idx = 0; slot_idx < JFG_MENU3_ICON_SLOT_COUNT; slot_idx++) {
        if ((needed_mask & (1U << slot_idx)) != 0U) {
            if (front_ptrs[JFG_MENU3_ICON_SLOT_BASE + slot_idx] == NULL) {
                loadFrontEndItem(slot_idx + JFG_MENU3_ICON_SLOT_BASE);
            }
        } else if (front_ptrs[JFG_MENU3_ICON_SLOT_BASE + slot_idx] != NULL) {
            freeFrontEndItem((s16)(slot_idx + JFG_MENU3_ICON_SLOT_BASE));
        }
    }

    gMainExtData_225 = JFG_MENU3_BAR_SELECTED_SCALE;
    sprSetTextureFilter(0);
    objtrans = JFG_MENU3_ALPHA_OPAQUE;

    if (item_count > 0) {
        for (draw_idx = 0; draw_idx < item_count; draw_idx++) {
            gMainExtData_227 = (f32)icon_y[draw_idx];
            gMainExtData_224 = (s16)(icon_slot[draw_idx] + JFG_MENU3_ICON_SLOT_BASE);
            frontDrawObj(0);
            gMainExtData_225 = JFG_MENU3_BAR_UNSELECTED_SCALE;
            objtrans = JFG_MENU3_ALPHA_FADED;
            sprSetTextureFilter(1);
        }
        objtrans = JFG_MENU3_ALPHA_OPAQUE;
    }

    sprSetTextureFilter(0);
    camSetScissor(jfgMenu3GlobalGfxSlot());
}

void frontdisplayregion_step_6(void) {
    OpaquePtr *front_ptrs = jfgMenu3FrontendPtrs();
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < JFG_MENU3_ICON_SLOT_COUNT; slot_idx++) {
        if (front_ptrs[JFG_MENU3_ICON_SLOT_BASE + slot_idx] != NULL) {
            freeFrontEndItem((s16)(slot_idx + JFG_MENU3_ICON_SLOT_BASE));
        }
    }
}

void instShowBearBar(void) {
    jfgMenu3SetBearBarTimer(JFG_MENU3_BEAR_BAR_TIMER_TICKS);
}
