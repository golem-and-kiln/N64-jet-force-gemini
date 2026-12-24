/* Jet Force Gemini inventory screen, border rectangle helper, and options page initialization/cleanup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b09.h"

void frontmenupodiumgettiltlist_step_13(s16 x, s16 y, s32 width, s32 height, s32 color) {
    JfgMenuBorderRect rects[8];
    s16 x_end = (s16)(x + width);
    s16 y_end = (s16)(y + height);
    s16 x_inner_l = (s16)(x - 2);
    s16 y_inner_t = (s16)(y - 2);
    s16 x_outer_r = (s16)(x_end + 2);
    s16 x_step_r = (s16)(x_end + 1);
    s16 y_step_b = (s16)(y_end + 1);
    s16 y_next = (s16)(y + 1);
    u32 ucolor = (u32)color;

    /* Outer top shadow */
    rects[0].x0 = x_inner_l;
    rects[0].y0 = y_inner_t;
    rects[0].x1 = x_outer_r;
    rects[0].y1 = (s16)(y + 3);
    rects[0].color = 0U;

    /* Inner top edge */
    rects[1].x0 = x;
    rects[1].y0 = y;
    rects[1].x1 = x_step_r;
    rects[1].y1 = y_next;
    rects[1].color = ucolor;

    /* Outer left shadow */
    rects[2].x0 = x_inner_l;
    rects[2].y0 = y_inner_t;
    rects[2].x1 = (s16)(x + 3);
    rects[2].y1 = (s16)(y_end + 2);
    rects[2].color = 0U;

    /* Inner left edge */
    rects[3].x0 = x;
    rects[3].y0 = y_next;
    rects[3].x1 = (s16)(x + 1);
    rects[3].y1 = y_end;
    rects[3].color = ucolor;

    /* Outer right shadow */
    rects[4].x0 = (s16)(x_end - 2);
    rects[4].y0 = y_inner_t;
    rects[4].x1 = (s16)(x_end + 3);
    rects[4].y1 = (s16)(y_end + 2);
    rects[4].color = 0U;

    /* Inner right edge */
    rects[5].x0 = x_end;
    rects[5].y0 = y_next;
    rects[5].x1 = x_step_r;
    rects[5].y1 = y_end;
    rects[5].color = ucolor;

    /* Outer bottom shadow */
    rects[6].x0 = x_inner_l;
    rects[6].y0 = (s16)(y_end - 2);
    rects[6].x1 = x_outer_r;
    rects[6].y1 = (s16)(y_end + 3);
    rects[6].color = 0U;

    /* Inner bottom edge */
    rects[7].x0 = x;
    rects[7].y0 = y_end;
    rects[7].x1 = x_step_r;
    rects[7].y1 = y_step_b;
    rects[7].color = ucolor;

    jfgMenuDrawBorderRects(jfgMenuGfxCursor(), 8, rects, 0);
}

void inventoryScreenInit(void) {
    loadFrontEndList(jfgMod018InvInitList());
    loadFrontEndItem(JFG_MENU_INV_MODEL_WEAPONS);
    gMod018_frontmenupodiumgettiltli_bss_33 = JFG_MENU_INV_MODEL_WEAPONS;
    setupFrontEndList(jfgMod018InvSetupList());
    gMainExtData_258 = 0x92;
    gMod018_frontmenupodiumgettiltli_bss_28 = 0;
    gMod018_frontmenupodiumgettiltli_bss_32 = 0;
    gMod018_frontmenupodiumgettiltli_bss_30 = 0xFF;
    gMod018_frontmenupodiumgettiltli_bss_29 = 0;
    gMod018_frontmenupodiumgettiltli_bss_31 = 0;
    gMod018_frontmenupodiumgettiltli_bss_34 = 0;
    gMod018_frontmenupodiumgettiltli_bss_36 = 0;
    gMod018_frontmenupodiumgettiltli_bss_35 = 0;
    gMod018_frontmenupodiumgettiltli_bss_37 = 0;
}

void inventoryScreenCleanup(void) {
    freeFrontEndList(jfgMod018InvInitList());
    freeFrontEndItem((s16)gMod018_frontmenupodiumgettiltli_bss_33);
}

static void invDrawWeaponsAndTotalsPage(
    const JfgMenuPlayerState *player_state,
    s32 char_id,
    const JfgMenuGameChar *char_save
) {
    BytePtr *gfx_dl = jfgMenuGfxCursor();
    Wave6bModsMenuJfgMenuFrontSlot *slots = jfgMenuCurrentSlots();
    JfgMenuObj *icon_obj = jfgMenuInvIconObj0();
    const s16 *cursor = jfgMod018InvLayoutStream();
    JfgInvItemCoord *coords = jfgMod018InvItemCoords();
    char num_buf[8];
    s16 saved_rot_x;
    s16 model_frame;
    s32 coord_idx = 0;

    jfgMenuPrintXY(gfx_dl, 0xA0, 0x21, jfgMenuFrontTextWord(JFG_MENU_TEXT_INV_ROW_0), 4);
    jfgMenuPrintXY(gfx_dl, 0xA0, 0x5D, jfgMenuFrontTextWord(JFG_MENU_TEXT_INV_ROW_1), 4);
    jfgMenuPrintXY(gfx_dl, 0xA0, 0x98, jfgMenuFrontTextWord(JFG_MENU_TEXT_INV_ROW_2), 4);

    slots[JFG_MENU_SLOT_INV_ITEM].def_idx = JFG_MENU_INV_MODEL_WEAPONS;
    model_frame = *cursor;

    while (model_frame != -1) {
        s16 step_x;
        s16 item_id;
        f32 icon_scale;

        if (model_frame == 0) {
            slots[JFG_MENU_SLOT_INV_ITEM].pos.x = (f32)cursor[2];
            slots[JFG_MENU_SLOT_INV_ITEM].pos.y = (f32)cursor[3];
            cursor += 4;
            model_frame = *cursor;
        }

        icon_scale = (f32)cursor[1] * JFG_MENU_INV_SCALE_STEP;
        step_x = cursor[2];
        item_id = cursor[3];
        cursor += 5;

        jfgMod018SetInvItemScale(icon_scale);
        coords[coord_idx].x = (s16)(s32)slots[JFG_MENU_SLOT_INV_ITEM].pos.x;
        coords[coord_idx].y = (s16)(s32)slots[JFG_MENU_SLOT_INV_ITEM].pos.y;
        coord_idx += 1;

        if (item_id == JFG_MENU_INV_ITEM_SPECIAL_23) {
            s32 count = jfgMenuPlayerHas((s32)player_state->player_no, char_id, JFG_MENU_INV_ITEM_SPECIAL_24) +
                        jfgMenuPlayerHas((s32)player_state->player_no, char_id, JFG_MENU_INV_ITEM_SPECIAL_23) +
                        jfgMenuPlayerHas((s32)player_state->player_no, char_id, JFG_MENU_INV_ITEM_SPECIAL_25);

            if (count != 0) {
                icon_obj->tex_frame_3A = (s8)((s32)model_frame + count - 1);
                slots[JFG_MENU_SLOT_INV_ITEM].scale = jfgMod018GetInvItemScale();
                frontDrawObj(JFG_MENU_OBJ_INV_ICON);
            }
            slots[JFG_MENU_SLOT_INV_ITEM].pos.x += (f32)step_x;
        } else if (jfgMenuPlayerHas((s32)player_state->player_no, char_id, (s32)item_id) != 0) {
            icon_obj->tex_frame_3A = (s8)model_frame;
            slots[JFG_MENU_SLOT_INV_ITEM].scale = jfgMod018GetInvItemScale();
            frontDrawObj(JFG_MENU_OBJ_INV_ICON);
            slots[JFG_MENU_SLOT_INV_ITEM].pos.x += (f32)step_x;
        }

        model_frame = *cursor;
    }

    saved_rot_x = slots[JFG_MENU_SLOT_INV_ITEM].rot_x;
    slots[JFG_MENU_SLOT_INV_ITEM].rot_x = JFG_MENU_SLOT_ROT_LOCKED;
    icon_obj->tex_frame_3A = 0x0F;
    slots[JFG_MENU_SLOT_INV_ITEM].scale = gMod018_frontmenupodiumgettiltli_data_63;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = -30.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = -75.0f;
    frontDrawObj(JFG_MENU_OBJ_INV_ICON);

    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = 90.0f;
    frontDrawObj(JFG_MENU_OBJ_INV_ICON);
    slots[JFG_MENU_SLOT_INV_ITEM].rot_x = saved_rot_x;

    icon_obj->tex_frame_3A = 0x0D;
    slots[JFG_MENU_SLOT_INV_ITEM].scale = gMod018_frontmenupodiumgettiltli_data_64;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = -101.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = -82.0f;
    frontDrawObj(JFG_MENU_OBJ_INV_ICON);

    jfgMenuFormatS32(num_buf, &gMod018_frontmenupodiumgettiltli_data_50, (s32)char_save->stat_08);
    jfgMenuPrintXYStr(gfx_dl, 0x86, 0xB7, num_buf, 4);

    icon_obj->tex_frame_3A = 0x0C;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = 35.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = -82.0f;
    frontDrawObj(JFG_MENU_OBJ_INV_ICON);

    jfgMenuFormatS32(num_buf, &gMod018_frontmenupodiumgettiltli_data_51, (s32)char_save->stat_06);
    jfgMenuPrintXYStr(gfx_dl, 0xF2, 0xB7, num_buf, 4);
}

static void invDrawCollectiblesPage(
    const JfgMenuGameChar *char_save,
    const Wave6bModsMenuJfgMenuGameState *game_state
) {
    BytePtr *gfx_dl = jfgMenuGfxCursor();
    Wave6bModsMenuJfgMenuFrontSlot *slots = jfgMenuCurrentSlots();
    JfgMenuObj *icon_obj = jfgMenuInvIconObj1();
    const JfgMod018PageModelData *page_data = jfgMod018PageModelData();
    char num_buf[8];
    s16 saved_rot_x;
    s32 cap_a;
    s32 cap_b;
    s32 cap_c;
    s32 has_any_cap;
    s32 i;

    jfgMenuPrintXY(gfx_dl, 0xA0, 0x21, jfgMenuFrontTextWord(JFG_MENU_TEXT_INV_ROW_3), 4);
    jfgMenuPrintXY(gfx_dl, 0xA0, 0x5D, jfgMenuFrontTextWord(JFG_MENU_TEXT_INV_ROW_4), 4);
    jfgMenuPrintXY(gfx_dl, 0xA0, 0x98, jfgMenuFrontTextWord(JFG_MENU_TEXT_INV_ROW_5), 4);

    slots[JFG_MENU_SLOT_INV_ITEM].def_idx = JFG_MENU_INV_MODEL_COLLECTIBLES;
    icon_obj->tex_frame_3A = 0x0A;

    saved_rot_x = slots[JFG_MENU_SLOT_INV_ITEM].rot_x;
    slots[JFG_MENU_SLOT_INV_ITEM].rot_x = JFG_MENU_SLOT_ROT_LOCKED;
    slots[JFG_MENU_SLOT_INV_ITEM].scale = gMod018_frontmenupodiumgettiltli_data_65;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = 0.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = 61.0f;
    frontDrawObj(JFG_MENU_OBJ_INV_ICON);
    slots[JFG_MENU_SLOT_INV_ITEM].rot_x = saved_rot_x;

    jfgMenuFormatS32(num_buf, &gMod018_frontmenupodiumgettiltli_data_52, (s32)char_save->stat_12);
    jfgMenuPrintXYStr(gfx_dl, 0xA0, 0x3C, num_buf, 4);

    icon_obj->tex_frame_3A = 0;
    slots[JFG_MENU_SLOT_INV_ITEM].scale = 0.25f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = -70.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = 58.0f;
    frontDrawObj(JFG_MENU_OBJ_INV_ICON);

    slots[JFG_MENU_SLOT_INV_ITEM].scale = gMod018_frontmenupodiumgettiltli_data_66;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = -100.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = -6.0f;
    for (i = 0; i < JFG_MENU_INV_SLOT_COUNT; i += 1) {
        u8 part_id = game_state->ship_parts[i];

        if (part_id != 0U) {
            icon_obj->tex_frame_3A = (s8)page_data->icon_frames[(s32)part_id];
            frontDrawObj(JFG_MENU_OBJ_INV_ICON);
        }
        slots[JFG_MENU_SLOT_INV_ITEM].pos.x += 48.0f;
    }

    slots[JFG_MENU_SLOT_INV_ITEM].scale = gMod018_frontmenupodiumgettiltli_data_67;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.x = 0.0f;
    slots[JFG_MENU_SLOT_INV_ITEM].pos.y = -83.0f;

    cap_a = mainGetGameFlag(JFG_MENU_FLAG_CAPACITOR_A);
    cap_c = mainGetGameFlag(JFG_MENU_FLAG_CAPACITOR_C);
    cap_b = mainGetGameFlag(JFG_MENU_FLAG_CAPACITOR_B);
    has_any_cap = ((s32)(game_state->progress_flags_09 & 0x10U)) | cap_b | cap_c | cap_a;

    if (mainGetGameFlag(JFG_MENU_FLAG_CAPACITOR_B) != 0) {
        icon_obj->tex_frame_3A = 2;
        frontDrawObj(JFG_MENU_OBJ_INV_ICON);
    }
    if (mainGetGameFlag(JFG_MENU_FLAG_CAPACITOR_C) != 0) {
        icon_obj->tex_frame_3A = 3;
        frontDrawObj(JFG_MENU_OBJ_INV_ICON);
    }
    if (has_any_cap != 0) {
        icon_obj->tex_frame_3A = 1;
        frontDrawObj(JFG_MENU_OBJ_INV_ICON);
    }
    if (mainGetGameFlag(JFG_MENU_FLAG_CAPACITOR_A) != 0) {
        icon_obj->tex_frame_3A = 4;
        frontDrawObj(JFG_MENU_OBJ_INV_ICON);
    }
}

void inventoryScreen(s32 delta) {
    JfgMenuObj *player_obj = jfgMenuPlayerObj(0);
    const JfgMenuPlayerState *player_state = player_obj->state_68;
    s32 char_id = (s32)frontmenupodiumgettiltlist_step_6((BytePtr)player_state);
    const JfgMenuGameChar *char_save =
        mainGetGameCharacter((s32)player_state->player_no, char_id);
    const Wave6bModsMenuJfgMenuGameState *game_state = mainGetGame();
    Wave6bModsMenuJfgMenuFrontSlot *slots = jfgMenuCurrentSlots();

    frontmenupodiumgettiltlist_step_1();
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MENU_CAM_FOV_DEFAULT, 1);
    camStandardPersp(jfgMenuGfxCursor(), jfgMenuMtxCursor());
    frontDrawObj(JFG_MENU_OBJ_BG_GRID);
    fontUseFont(2);
    fontColour(0, 0, (s8)0xFFU, (s8)0xFFU, gMod018_frontmenupodiumgettiltli_bss_30);

    objtrans = gMod018_frontmenupodiumgettiltli_bss_30;
    slots[JFG_MENU_SLOT_INV_ITEM].rot_x =
        (s16)(slots[JFG_MENU_SLOT_INV_ITEM].rot_x + (delta << 8));

    if (gMod018_frontmenupodiumgettiltli_bss_34 != 0) {
        const JfgMod018PageModelData *page_data = jfgMod018PageModelData();
        s16 new_model;

        mmSetDelay(0);
        freeFrontEndItem((s16)gMod018_frontmenupodiumgettiltli_bss_33);
        mmSetDelay(2);
        new_model = page_data->page_model_ids[gMod018_frontmenupodiumgettiltli_bss_28];
        gMod018_frontmenupodiumgettiltli_bss_33 = (s32)new_model;
        loadFrontEndItem((s32)new_model);
        gMod018_frontmenupodiumgettiltli_bss_34 = 0;
    }

    if (gMod018_frontmenupodiumgettiltli_bss_30 > 0) {
        gMod018_frontmenupodiumgettiltli_bss_35 = 0;
        switch (gMod018_frontmenupodiumgettiltli_bss_28) {
        case 0:
            invDrawWeaponsAndTotalsPage(player_state, char_id, char_save);
            break;
        case 1:
            invDrawCollectiblesPage(char_save, game_state);
            break;
        default:
            break;
        }
    } else if (gMod018_frontmenupodiumgettiltli_bss_35 < 3) {
        gMod018_frontmenupodiumgettiltli_bss_35 += 1;
    }

    switch (gMod018_frontmenupodiumgettiltli_bss_29) {
    case 1:
        gMod018_frontmenupodiumgettiltli_bss_30 += delta * 16;
        gMod018_frontmenupodiumgettiltli_bss_35 = 0;
        if (gMod018_frontmenupodiumgettiltli_bss_30 >= 0xFF) {
            gMod018_frontmenupodiumgettiltli_bss_30 = 0xFF;
            gMod018_frontmenupodiumgettiltli_bss_29 = 0;
        }
        break;

    case 2:
        gMod018_frontmenupodiumgettiltli_bss_30 -= delta * 16;
        if (gMod018_frontmenupodiumgettiltli_bss_35 == 2) {
            gMod018_frontmenupodiumgettiltli_bss_30 = 0;
            gMod018_frontmenupodiumgettiltli_bss_28 ^= 1;
            gMod018_frontmenupodiumgettiltli_bss_34 = 1;
            gMod018_frontmenupodiumgettiltli_bss_29 = 1;
        }
        gMod018_frontmenupodiumgettiltli_bss_31 = 0;
        break;

    default: {
        s32 ctrl_idx = gMod019_pauseupdate_bss_11;

        gMod018_frontmenupodiumgettiltli_bss_31 += delta;
        if ((gMod018_frontmenupodiumgettiltli_bss_31 & 0x20) != 0) {
            u32 vtx_seg0 = jfgMenuKseg0ToSeg0(
                jfgMod018InvTabVtxBytes(gMod018_frontmenupodiumgettiltli_bss_28)
            );
            u32 vtx_cmd = (((vtx_seg0 & 6U) | 0x18U) << 16) | JFG_MENU_DL_CMD_VTX_BASE;

            camStandardOrtho(jfgMenuGfxCursor(), jfgMenuMtxCursor());
            texDPTextureX(jfgMenuGfxCursor(), NULL, 0, 0);
            jfgMenuEmitGfxCmd(vtx_cmd, vtx_seg0);
            jfgMenuEmitGfxCmd(JFG_MENU_DL_CMD_TRI_TAB, jfgMenuDataWordAddr(jfgMod018InvTabDl()));
            jfgMenuEmitGfxCmd(JFG_MENU_DL_CMD_RDPPIPESYNC, 0U);
        }

        if ((joyGetPressed(ctrl_idx) & JFG_MENU_BTN_BACK) != 0U) {
            pauseSetScreen(1);
            gMod018_frontmenupodiumgettiltli_bss_37 = 1;
        } else {
            s32 page = gMod018_frontmenupodiumgettiltli_bss_28;
            s8 joy_dx = jfgMenuJoyDx(ctrl_idx);

            if ((page == 0) &&
                (joy_dx >= JFG_MENU_JOY_STICK_POS) &&
                (gMod018_frontmenupodiumgettiltli_bss_37 == 0)) {
                amSndPlay(JFG_MENU_SFX_MOVE, NULL);
                gMod018_frontmenupodiumgettiltli_bss_29 = 2;
            } else if ((page == 1) &&
                       (joy_dx < JFG_MENU_JOY_STICK_NEG) &&
                       (gMod018_frontmenupodiumgettiltli_bss_37 == 0)) {
                amSndPlay(JFG_MENU_SFX_MOVE, NULL);
                gMod018_frontmenupodiumgettiltli_bss_29 = 2;
            }
        }
        break;
    }
    }

    objtrans = 0xFF;
}

void frontInitOptionsPage(s32 page_mode) {
    s32 *group1 = jfgMod037OptTextGroup1();
    s32 *group2 = jfgMod037OptTextGroup2();
    s32 *group3 = jfgMod037OptTextGroup3();
    s32 *group4 = jfgMod037OptTextGroup4();

    loadFrontEndList(jfgMod037OptInitListA());
    setupFrontEndList(jfgMod037OptSetupList());
    if (page_mode == 0) {
        loadFrontEndList(jfgMod037OptInitListB());
    }

    jfgMod037SetOptCursorF32(gMod037_frontcleanupoptionspage_data_18);
    gMod037_frontcleanupoptionspage_bss_10 = NULL;
    gMod037_frontcleanupoptionspage_bss_15 = 1;
    gMod037_frontcleanupoptionspage_bss_14 = 0;
    gMod037_frontcleanupoptionspage_bss_11 = -1;
    gMod037_frontcleanupoptionspage_bss_7 = 0x36;
    jfgMod037SetOptScale(7.0f);
    gMod037_frontcleanupoptionspage_bss_12 = 0;

    group1[0] = front_text[0];
    group1[1] = front_text[1];
    group1[2] = front_text[2];
    group1[3] = front_text[3];

    group2[0] = front_text[JFG_OPT_TEXT_HDR_0];
    group2[1] = front_text[JFG_OPT_TEXT_HDR_1];

    group3[0] = front_text[JFG_OPT_TEXT_SUB_0];
    group3[1] = front_text[JFG_OPT_TEXT_SUB_1];
    group3[2] = front_text[JFG_OPT_TEXT_SUB_0];
    group3[3] = front_text[JFG_OPT_TEXT_SUB_1];

    group4[0] = front_text[JFG_OPT_TEXT_ALT_0];
    group4[1] = front_text[JFG_OPT_TEXT_ALT_1];

    gMod037_frontcleanupoptionspage_bss_13 = page_mode;
    gMod037_frontcleanupoptionspage_bss_5 = 0;
    jfgMod037SetOptDelay16(0x0A);
    gMod037_frontcleanupoptionspage_bss_18 = 0.0f;
    gMod037_frontcleanupoptionspage_bss_16 = 0;
}

void frontCleanupOptionsPage(void) {
    freeFrontEndList(jfgMod037OptInitListA());
    if (gMod037_frontcleanupoptionspage_bss_13 == 0) {
        freeFrontEndList(jfgMod037OptInitListB());
    }
}
