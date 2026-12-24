/* Weapon pause screen update, character podium menu initialization, and cleanup routines. */

#include <stdio.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b07.h"

void frontmenupodiumgettiltlist_step_5(OpaquePtr char_state_raw) {
    Wave6bModsMenuJfgMenuCharState *char_state = char_state_raw;
    const u16 *weapon_flags = jfgMenuWeaponUnlockFlags();
    u8 start_idx = gMod018_frontmenupodiumgettiltli_data_8;
    s32 idx = (s32)start_idx;

    do {
        idx--;
        if (idx < 0) {
            idx = JFG_MENU_WEAPON_LAST_IDX;
        }
    } while ((weapon_flags[idx] & char_state->weapon_mask) == 0U);

    if (idx != (s32)start_idx) {
        frontmenupodiumgettiltlist_step_3();
        frontmenupodiumgettiltlist_step_2((u8)idx);
    }
}

void weaponScreen(s32 delta_frames) {
    JfgMenuGameState *game = mainGetGame();
    u16 joy_pressed = joyGetPressed(gMod019_pauseupdate_bss_11);
    u8 weapon_obj_slot;
    s32 dpad_slot;

    frontmenupodiumgettiltlist_step_1();
    frontmenupodiumgettiltlist_step_8((f32)delta_frames, JFG_MENU_OBJ_PODIUM_0);

    weapon_obj_slot = jfgMenuGetWeaponObjSlot();
    if ((weapon_obj_slot != 0U) && (gMod018_frontmenupodiumgettiltli_bss_4 != 0)) {
        Wave6bModsMenuJfgMenuObject *player_obj = jfgMenuPlayerObj(0);
        JfgMenuPlayerCtrl *player_ctrl = player_obj->ctrl;
        s8 char_idx = jfgMenuCallStep6(player_ctrl);
        Wave6bModsMenuJfgMenuCharState *char_state = mainGetGameCharacter((s32)player_ctrl->player_id, (s32)char_idx);
        s8 joy_dx = jfgMenuFrontJoyDx(gMod019_pauseupdate_bss_11);
        u8 prev_weapon = gMod018_frontmenupodiumgettiltli_data_8;
        u8 cur_weapon;
        JfgMenuFrontObjSlot *weapon_podium_slot;
        Wave6bModsMenuJfgMenuObject *weapon_obj;
        JfgMenuModelInst *model_inst;
        s16 anim_timer;
        s32 dpad_timer;
        char text_buf[16];
        f32 accuracy;
        s32 line_idx;

        if ((joy_dx < JFG_MENU_JOY_THRESH_LEFT) && (gMod018_frontmenupodiumgettiltli_bss_41 == 0)) {
            frontmenupodiumgettiltlist_step_5(char_state);
            joy_dx = jfgMenuFrontJoyDx(gMod019_pauseupdate_bss_11);
        }
        if ((joy_dx >= JFG_MENU_JOY_THRESH_RIGHT) && (gMod018_frontmenupodiumgettiltli_bss_41 == 0)) {
            frontmenupodiumgettiltlist_step_4(char_state);
        }

        cur_weapon = gMod018_frontmenupodiumgettiltli_data_8;
        if (prev_weapon != cur_weapon) {
            amSndPlay(JFG_MENU_SFX_CURSOR_MOVE, NULL);
            gMod018_frontmenupodiumgettiltli_bss_38 = JFG_MENU_ALPHA_MAX;
            gMod018_frontmenupodiumgettiltli_bss_39 = 0;
            gMod018_frontmenupodiumgettiltli_bss_40 = 0;
        }

        weapon_podium_slot = &jfgMenuCurrentObjects()[JFG_MENU_OBJ_WEAPON_SLOT];
        weapon_podium_slot->rot_x = (s16)(weapon_podium_slot->rot_x + (delta_frames << 8));

        weapon_obj = jfgMenuFrontendPtrs()[weapon_obj_slot];
        model_inst = weapon_obj->model_slots[0];

        if (cur_weapon == JFG_MENU_WEAPON_SPECIAL_ID) {
            if (gMod018_frontmenupodiumgettiltli_data_54 < weapon_obj->anim_time) {
                weapon_podium_slot->rot_z = (s16)(
                    weapon_podium_slot->rot_z
                    + ((JFG_MENU_WEAPON_ROT_Z_TARGET - (s32)weapon_podium_slot->rot_z) >> 2)
                );
            } else {
                weapon_podium_slot->rot_z = (s16)(
                    weapon_podium_slot->rot_z + ((-((s32)weapon_podium_slot->rot_z)) >> 2)
                );
            }
        } else {
            weapon_obj->active_flag_84 = 0;
            partUpdateTriggers(weapon_obj, delta_frames);
            weapon_podium_slot->rot_z = (s16)(
                weapon_podium_slot->rot_z + ((-((s32)weapon_podium_slot->rot_z)) >> 2)
            );
        }

        anim_timer = jfgMenuGetWeaponAnimTimer();
        if (anim_timer > 0) {
            if (delta_frames < (s32)anim_timer) {
                jfgMenuSetWeaponAnimTimer((s16)(anim_timer - delta_frames));
            } else {
                jfgMenuSetWeaponAnimTimer(0);
                jfgMenuSetWeaponAnimDir(gMod018_frontmenupodiumgettiltli_bss_47);
            }
        } else {
            f32 cur_dir = jfgMenuGetWeaponAnimDir();
            const f32 *anim_speeds = jfgMenuWeaponAnimSpeeds();

            if ((weapon_obj->anim_time == 0.0f) && (cur_dir < 0.0f)) {
                jfgMenuSetWeaponAnimTimer((s16)mathRnd(0x78, 0x12C));
                gMod018_frontmenupodiumgettiltli_bss_47 = anim_speeds[cur_weapon];
            } else if ((weapon_obj->anim_time == 1.0f) && (cur_dir > 0.0f)) {
                jfgMenuSetWeaponAnimTimer((s16)mathRnd(0x78, 0x12C));
                gMod018_frontmenupodiumgettiltli_bss_47 = -anim_speeds[cur_weapon];
            }
        }

        dpad_timer = gMod018_frontmenupodiumgettiltli_bss_40;
        if (dpad_timer > 0) {
            s32 fade_step = delta_frames << 5;
            s32 next_text_alpha = gMod018_frontmenupodiumgettiltli_bss_38 - fade_step;
            s32 next_dpad_alpha = gMod018_frontmenupodiumgettiltli_bss_39 + fade_step;

            if (next_text_alpha < 0) {
                next_text_alpha = 0;
            }
            if (next_dpad_alpha >= 0x100) {
                next_dpad_alpha = JFG_MENU_ALPHA_MAX;
            }
            gMod018_frontmenupodiumgettiltli_bss_38 = next_text_alpha;
            gMod018_frontmenupodiumgettiltli_bss_39 = next_dpad_alpha;
            gMod018_frontmenupodiumgettiltli_bss_40 = dpad_timer - delta_frames;
        } else if (gMod018_frontmenupodiumgettiltli_bss_38 != JFG_MENU_ALPHA_MAX) {
            s32 fade_step = delta_frames << 5;
            s32 next_text_alpha = gMod018_frontmenupodiumgettiltli_bss_38 + fade_step;
            s32 next_dpad_alpha = gMod018_frontmenupodiumgettiltli_bss_39 - fade_step;

            if (next_text_alpha >= 0x100) {
                next_text_alpha = JFG_MENU_ALPHA_MAX;
            }
            if (next_dpad_alpha < 0) {
                next_dpad_alpha = 0;
            }
            gMod018_frontmenupodiumgettiltli_bss_38 = next_text_alpha;
            gMod018_frontmenupodiumgettiltli_bss_39 = next_dpad_alpha;
        }

        objAnimDframe(weapon_obj, jfgMenuGetWeaponAnimDir(), (f32)delta_frames);
        model_inst->needs_update = (s8)delta_frames;

        if (gMod018_frontmenupodiumgettiltli_bss_38 > 0) {
            objtrans = gMod018_frontmenupodiumgettiltli_bss_38;
            frontDrawObj(JFG_MENU_OBJ_WEAPON_SLOT);
            objtrans = JFG_MENU_ALPHA_MAX;
        }

        fontUseFont(2);
        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, JFG_MENU_ALPHA_MAX);
        jfgMenuPrintXY(0x52, 0x2D, front_text[JFG_MENU_TEXT_AMMO_LABEL_IDX]);
        jfgMenuPrintXY(0x52, 0x4B, front_text[JFG_MENU_TEXT_MAX_LABEL_IDX]);

        fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, JFG_MENU_ALPHA_MAX);
        sprintf(
            text_buf,
            jfgMenuFmtStr(&gMod018_frontmenupodiumgettiltli_data_45),
            (u32)char_state->ammo_count[cur_weapon]
        );
        jfgMenuPrintXY(0x52, 0x3A, jfgMenuTextBufWord(text_buf));

        sprintf(
            text_buf,
            jfgMenuFmtStr(&gMod018_frontmenupodiumgettiltli_data_46),
            (u32)char_state->ammo_max[cur_weapon]
        );
        jfgMenuPrintXY(0x52, 0x58, jfgMenuTextBufWord(text_buf));

        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, JFG_MENU_ALPHA_MAX);

        if ((cur_weapon == 0U) || (cur_weapon == 1U) || (cur_weapon == 5U)
            || (cur_weapon == 2U) || (cur_weapon == 3U) || (cur_weapon == 7U)) {
            u32 hits = game->weapon_hits[cur_weapon];

            fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, JFG_MENU_ALPHA_MAX);
            jfgMenuPrintXY(0x52, 0x69, front_text[JFG_MENU_TEXT_ACC_LABEL_IDX]);
            fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, JFG_MENU_ALPHA_MAX);

            if (hits == 0U) {
                accuracy = 0.0f;
            } else {
                u32 shots = (u32)game->weapon_shots[cur_weapon];
                accuracy = (100.0f * (f32)hits) / (f32)shots;
            }
            sprintf(text_buf, jfgMenuFmtStr(&gMod018_frontmenupodiumgettiltli_data_47), &accuracy);
            jfgMenuPrintXY(0x52, 0x76, jfgMenuTextBufWord(text_buf));
        } else {
            fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, JFG_MENU_ALPHA_MAX);
            jfgMenuPrintXY(0x52, 0x69, front_text[JFG_MENU_TEXT_KILLS_LABEL_IDX]);
            fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, JFG_MENU_ALPHA_MAX);
            sprintf(
                text_buf,
                jfgMenuFmtStr(&gMod018_frontmenupodiumgettiltli_data_48),
                (u32)game->weapon_kills[cur_weapon]
            );
            jfgMenuPrintXY(0x52, 0x76, jfgMenuTextBufWord(text_buf));
        }

        for (line_idx = 0; line_idx < JFG_MENU_WEAPON_DESC_LINES; line_idx++) {
            s32 text_idx = JFG_MENU_WEAPON_DESC_BASE_IDX
                + ((s32)cur_weapon * JFG_MENU_WEAPON_DESC_LINES)
                + line_idx;
            jfgMenuPrintXY(0x37, 0x96 + (line_idx * 10), front_text[text_idx]);
        }

        fontColour(
            (s8)0xFF,
            (s8)0xFF,
            (s8)0xFF,
            (s8)0xFF,
            gMod018_frontmenupodiumgettiltli_bss_38
        );
        jfgMenuPrintXY(0xD2, 0x26, front_text[JFG_MENU_WEAPON_NAME_BASE_IDX + (s32)cur_weapon]);
    }

    dpad_slot = -1;
    if (gMod018_frontmenupodiumgettiltli_bss_41 == 0) {
        if ((joy_pressed & JFG_MENU_BTN_B) != 0U) {
            pauseSetScreen(1);
            gMod018_frontmenupodiumgettiltli_bss_41 = 1;
        } else if ((joy_pressed & JFG_MENU_DPAD_UP) != 0U) {
            dpad_slot = 0;
        } else if ((joy_pressed & JFG_MENU_DPAD_RIGHT) != 0U) {
            dpad_slot = 1;
        } else if ((joy_pressed & JFG_MENU_DPAD_DOWN) != 0U) {
            dpad_slot = 2;
        } else if ((joy_pressed & JFG_MENU_DPAD_LEFT) != 0U) {
            dpad_slot = 3;
        }
    }

    if ((dpad_slot >= 0) && (dpad_slot < JFG_MENU_QUICK_WEAPON_SLOTS)) {
        game->quick_weapons[dpad_slot] = gMod018_frontmenupodiumgettiltli_data_8;
        amSndPlay(JFG_MENU_SFX_DPAD_ASSIGN, NULL);
        gMod018_frontmenupodiumgettiltli_bss_40 = JFG_MENU_DPAD_SHOW_FRAMES;
        weaponScreenSetupDpad();
    }

    if (((joyGetButtons(gMod019_pauseupdate_bss_11) & JFG_MENU_BTN_Z_TRIG) != 0U)
        && (gMod018_frontmenupodiumgettiltli_bss_41 == 0)) {
        if (gMod018_frontmenupodiumgettiltli_bss_40 == 0) {
            weaponScreenSetupDpad();
        }
        gMod018_frontmenupodiumgettiltli_bss_40 = JFG_MENU_DPAD_PEEK_FRAMES;
    }

    camOverrideProjScales(JFG_MENU_SCALE_ONE, JFG_MENU_SCALE_ONE);
    camSetFOV(JFG_MENU_FOV_DEG, 1);
    camStandardPersp(jfgMenuGlobalGfxCursor(), jfgMenuGlobalMtxCursor());
    frontDrawObj(JFG_MENU_OBJ_PODIUM_0);
    frontDrawObj(JFG_MENU_OBJ_PODIUM_1);
    frontDrawObj(JFG_MENU_OBJ_PODIUM_2);
    frontDrawObj(JFG_MENU_OBJ_PODIUM_3);
    camSetFOV(JFG_MENU_FOV_DEG, 1);

    if ((gMod018_frontmenupodiumgettiltli_bss_4 != 0)
        && (gMod018_frontmenupodiumgettiltli_bss_39 > 0)) {
        static const f32 dpad_x[JFG_MENU_QUICK_WEAPON_SLOTS] = { 46.0f, 80.0f, 46.0f, 12.0f };
        static const f32 dpad_y[JFG_MENU_QUICK_WEAPON_SLOTS] = { 70.0f, 40.0f, 10.0f, 40.0f };
        const s16 *sprite_ids = jfgMenuGetDpadSpriteIds();
        JfgMenuSpriteObj sprite_obj = {0};
        s32 slot_idx;

        camStandardOrtho(jfgMenuGlobalGfxCursor(), jfgMenuGlobalMtxCursor());
        sprSetTextureFilter(0);
        jfgMenuEmitGlobalGfxCmd(
            JFG_MENU_DL_SETPRIMCOLOR,
            ((u32)gMod018_frontmenupodiumgettiltli_bss_39 & 0xFFU) | JFG_MENU_DL_ENV_WHITE_MASK
        );

        sprite_obj.scale = JFG_MENU_SCALE_ONE;
        sprite_obj.pos.x = 46.0f;
        sprite_obj.pos.y = 40.0f;
        sprite_obj.pos.z = 1.0f;
        sprite_obj.sprite_param = 0.0f;

        camDo2DSprite(
            jfgMenuGlobalGfxCursor(),
            jfgMenuGlobalMtxS32Ptr(),
            jfgMenuGlobalVtxCursor(),
            &sprite_obj,
            gMainExtData_220,
            0,
            (u8)JFG_MENU_ALPHA_MAX
        );

        for (slot_idx = 0; slot_idx < JFG_MENU_QUICK_WEAPON_SLOTS; slot_idx++) {
            sprite_obj.pos.x = dpad_x[slot_idx];
            sprite_obj.pos.y = dpad_y[slot_idx];
            camDo2DSprite(
                jfgMenuGlobalGfxCursor(),
                jfgMenuGlobalMtxS32Ptr(),
                jfgMenuGlobalVtxCursor(),
                &sprite_obj,
                jfgMenuFrontendPtrWord((s32)sprite_ids[slot_idx]),
                0,
                (u8)JFG_MENU_ALPHA_MAX
            );
        }

        sprSetTextureFilter(0);
        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_SETPRIMCOLOR, JFG_MENU_DL_COLOR_WHITE);
    }
}

s8 frontmenupodiumgettiltlist_step_6(BytePtr player_ctrl_raw) {
    OpaquePtr ctrl_opaque = player_ctrl_raw;
    JfgMenuPlayerCtrl *player_ctrl = ctrl_opaque;
    s8 char_slot = (s8)(player_ctrl->char_slot & JFG_MENU_CHAR_SLOT_MASK);

    if (char_slot == JFG_MENU_CHAR_SLOT_MASK) {
        JfgMenuGameState *game = mainGetGame();

        return (s8)(game->char_slot_2c2 & (u16)JFG_MENU_CHAR_SLOT_MASK);
    }
    return char_slot;
}

void menuScreenInit(void) {
    s32 mod_was_loaded = runlinkIsModuleLoaded(JFG_MENU_RUNLINK_PAUSE_MOD);
    Wave6bModsMenuJfgMenuObject *player_obj = jfgMenuPlayerObj(0);
    JfgMenuPlayerCtrl *player_ctrl = player_obj->ctrl;
    s8 char_idx = jfgMenuCallStep6(player_ctrl);
    u8 item_id;
    Wave6bModsMenuJfgMenuObject *bg_obj;
    Wave6bModsMenuJfgMenuObject *char_obj;
    JfgMenuObjSetup setup = {0};
    JfgMenuInitEntry *entries = jfgMenuInitEntries();
    OpaquePtr *obj_ptrs = jfgMenuInitObjPtrs();
    f32 *float_slots = jfgMenuInitFloatSlots();
    JfgMenuGridRow *grid_rows;
    s32 i;

    if ((player_ctrl->char_slot & JFG_MENU_CHAR_ALT_FLAG) != 0) {
        item_id = (u8)(char_idx + JFG_MENU_CHAR_ITEM_BASE_ALT);
    } else {
        item_id = (u8)(char_idx + JFG_MENU_CHAR_ITEM_BASE_STD);
    }

    jfgMenuSetScreenItemId(item_id);
    gMod018_frontmenupodiumgettiltli_bss_54 = 0;
    gMod018_frontmenupodiumgettiltli_bss_55 = 0;

    loadFrontEndItem((s32)item_id);
    loadFrontEndList(jfgMenuS16Ptr(&gMod018_frontmenupodiumgettiltli_data_10));
    setupFrontEndList(jfgMenuS16Ptr(&gMod018_frontmenupodiumgettiltli_data_11));

    bg_obj = jfgMenuFrontendPtrs()[JFG_MENU_FRONT_BG_SLOT];
    bg_obj->model_idx = 0;

    gMainExtData_256 = (s16)item_id;
    gMainExtData_257 = jfgMenuCharScaleTable()[char_idx];

    char_obj = jfgMenuFrontendPtrs()[item_id];
    if (char_obj->light_state != NULL) {
        JfgMenuLightConfig *light_cfg = char_obj->light_cfg_40;

        lightSetObjectLight(
            jfgMenuLightTarget(char_obj->light_state),
            (s32)(light_cfg->color_scale_94 * 255.0f),
            (s32)(light_cfg->intensity_scale_90 * 255.0f),
            light_cfg->angle_9c,
            light_cfg->angle_9e,
            (s32)light_cfg->angle_a0
        );
        char_obj->light_enabled_a1 = 1;
    }
    char_obj->state_8c = 0;

    setup.type_id = JFG_MENU_INIT_PARTICLE_TYPE;
    setup.size_flags = JFG_MENU_INIT_PARTICLE_SIZE;
    setup.pos_x = 0;
    setup.pos_y = 0;
    setup.pos_z = 0;

    for (i = 0; i < JFG_MENU_INIT_PARTICLE_COUNT; i++) {
        OpaquePtr spawned_raw = jfgMenuSetupObject(&setup);
        Wave6bModsMenuJfgMenuObject *spawned = spawned_raw;

        obj_ptrs[i] = spawned_raw;
        spawned->model_idx = (s8)(i & 1);
        float_slots[i] = 0.0f;
        entries[i].state_06 = 0;
    }

    if (mod_was_loaded == 0) {
        runlinkFreeCode(JFG_MENU_RUNLINK_PAUSE_MOD);
    }

    jfgMenuSetBss56(0);
    gMod018_frontmenupodiumgettiltli_bss_57 = -1;
    jfgMenuSetBss51(gMod018_frontmenupodiumgettiltli_data_55);
    jfgMenuSetBss52(0.0f);
    gMod018_frontmenupodiumgettiltli_bss_59 = -1;
    jfgMenuSetBss62(0);
    gMod018_frontmenupodiumgettiltli_bss_63 = JFG_MENU_ALPHA_MAX;
    gMod018_frontmenupodiumgettiltli_bss_60 = 0;
    gMod018_frontmenupodiumgettiltli_bss_61 = 0;
    gMod018_frontmenupodiumgettiltli_bss_64 = gMainExtData_255;

    gMod018_frontmenupodiumgettiltli_bss_65 = mmAlloc(JFG_MENU_INIT_ALLOC_BYTES, -1);
    grid_rows = gMod018_frontmenupodiumgettiltli_bss_65;
    for (i = 0; i < JFG_MENU_INIT_ROW_COUNT; i++) {
        s32 cell_idx;

        for (cell_idx = 0; cell_idx < JFG_MENU_INIT_CELLS_PER_ROW; cell_idx++) {
            grid_rows[i].cells[cell_idx].item_id = -1;
        }
    }

    gMod018_frontmenupodiumgettiltli_bss_66 = 0;
    jfgMenuSetBss67(0);
    gMod018_frontmenupodiumgettiltli_data_2 = 0;
}

void menuScreenCleanup(void) {
    OpaquePtr *obj_ptrs = jfgMenuInitObjPtrs();
    s32 i;

    freeFrontEndItem((s16)jfgMenuGetScreenItemId());
    freeFrontEndList(jfgMenuS16Ptr(&gMod018_frontmenupodiumgettiltli_data_10));

    for (i = 0; i < JFG_MENU_INIT_PARTICLE_COUNT; i++) {
        objFreeObject(obj_ptrs[i]);
    }

    objDoFrees();
    /* TODO: binary passes gMod018_frontmenupodiumgettiltli_bss_65 in $a0; game_api.h types mmFree(void). */
    mmFree();
}
