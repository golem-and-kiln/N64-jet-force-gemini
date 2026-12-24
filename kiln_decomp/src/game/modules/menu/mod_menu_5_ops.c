/* Jet Force Gemini pause menu screen update, character switcher, and background particle effects. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b09.h"

static void menuUpdateCharacterSwitch(
    JfgMenuPlayerState *player_state,
    s32 armor_flag,
    s32 delta,
    s32 *cur_char_io,
    s32 prev_char,
    s32 next_char
) {
    Wave6bModsMenuJfgMenuFrontSlot *slots = jfgMenuCurrentSlots();
    const JfgMod018CharAnimData *anim_data = jfgMod018CharAnimData();
    s8 pending_char = gMod018_frontmenupodiumgettiltli_bss_59;
    s32 fade_step = delta * 8;

    if (pending_char != -1) {
        s16 model_alpha = (s16)(gMod018_frontmenupodiumgettiltli_bss_63 - fade_step);
        gMod018_frontmenupodiumgettiltli_bss_63 = model_alpha;

        if (model_alpha <= 0) {
            gMod018_frontmenupodiumgettiltli_bss_63 = 0;
            if (gMod018_frontmenupodiumgettiltli_bss_60 == 0) {
                freeFrontEndItem((s16)jfgMod018GetCharModelId());
                gMod018_frontmenupodiumgettiltli_bss_60 = 1;
            } else {
                Wave6bModsMenuJfgMenuGameState *game_state = mainGetGame();
                u8 model_id;
                JfgMenuObj *char_obj;

                player_state->char_flags = (s8)((s32)pending_char | armor_flag);
                game_state->active_char_flags = player_state->char_flags;

                if (armor_flag != 0) {
                    model_id = (u8)(pending_char + JFG_MENU_CHAR_ARMOR_MODEL);
                } else {
                    model_id = (u8)(pending_char + JFG_MENU_CHAR_BASE_MODEL);
                }
                jfgMod018SetCharModelId(model_id);
                loadFrontEndItem((s32)model_id);

                model_id = jfgMod018GetCharModelId();
                gMod018_frontmenupodiumgettiltli_bss_60 = 0;
                slots[JFG_MENU_SLOT_CHAR_MODEL].def_idx = (s16)model_id;
                slots[JFG_MENU_SLOT_CHAR_MODEL].scale =
                    anim_data->char_scales[(s32)gMod018_frontmenupodiumgettiltli_bss_59 & 3];

                char_obj = jfgMenuFrontendObj((s32)model_id);
                if (char_obj->light_54 != NULL) {
                    const JfgMenuObjDef *def = char_obj->def_40;

                    lightSetObjectLight(
                        char_obj->light_54->params,
                        (s32)(def->ambient_scale * JFG_MENU_SCALE_FULL),
                        (s32)(def->diffuse_scale * JFG_MENU_SCALE_FULL),
                        def->light_r,
                        def->light_g,
                        (s32)def->light_b
                    );
                    char_obj->menu_flag_A1 = 1;
                }
                char_obj->anim_state_8C = 0;
                gMod018_frontmenupodiumgettiltli_bss_59 = -1;
            }
        }
        return;
    }

    {
        s32 model_alpha = (s32)gMod018_frontmenupodiumgettiltli_bss_63 + fade_step;

        if (model_alpha >= 0x100) {
            model_alpha = 0xFF;
        }
        gMod018_frontmenupodiumgettiltli_bss_63 = (s16)model_alpha;
    }

    if (gMod018_frontmenupodiumgettiltli_data_14 != 0) {
        s8 joy_dx;

        if (armor_flag != 0) {
            *cur_char_io = (s32)jfgMod018GetCharModelId() - JFG_MENU_CHAR_ARMOR_MODEL;
        } else {
            *cur_char_io = (s32)jfgMod018GetCharModelId() - JFG_MENU_CHAR_BASE_MODEL;
        }

        joy_dx = jfgMenuJoyDx(gMod019_pauseupdate_bss_11);
        if (joy_dx < JFG_MENU_JOY_STICK_NEG) {
            *cur_char_io = prev_char;
            gMod018_frontmenupodiumgettiltli_bss_59 = (s8)prev_char;
            amSndPlay(JFG_MENU_SFX_CHAR_SWITCH, NULL);
        } else if (joy_dx >= JFG_MENU_JOY_STICK_POS) {
            *cur_char_io = next_char;
            gMod018_frontmenupodiumgettiltli_bss_59 = (s8)next_char;
            amSndPlay(JFG_MENU_SFX_CHAR_SWITCH, NULL);
        }
    }
}

static void menuUpdateNavigation(void) {
    s32 ctrl_idx = gMod019_pauseupdate_bss_11;
    s8 joy_dy = jfgMenuJoyDy(ctrl_idx);
    s8 joy_dx;
    s8 cur_opt = jfgMod018GetSelectedOpt();
    s8 prev_opt = cur_opt;

    if ((joy_dy < JFG_MENU_JOY_STICK_NEG) && (gMod018_frontmenupodiumgettiltli_data_2 == 0)) {
        if (cur_opt == 6) {
            cur_opt = (mainGetGameFlag(JFG_MENU_FLAG_SPARE_GATE) != 0) ? 3 : 1;
        } else if ((cur_opt == 5) && (mainGetGameFlag(JFG_MENU_FLAG_TRIBAL_GATE) == 0)) {
            cur_opt = 0;
        } else {
            cur_opt = (s8)(cur_opt + 2);
        }
        jfgMod018SetSelectedOpt(cur_opt);
        joy_dy = jfgMenuJoyDy(ctrl_idx);
    }

    if ((joy_dy >= JFG_MENU_JOY_STICK_POS) && (gMod018_frontmenupodiumgettiltli_data_2 == 0)) {
        if (cur_opt == 1) {
            cur_opt = 6;
        } else if ((cur_opt == 3) && (mainGetGameFlag(JFG_MENU_FLAG_SPARE_GATE) != 0)) {
            cur_opt = 6;
        } else if ((cur_opt == 0) && (mainGetGameFlag(JFG_MENU_FLAG_TRIBAL_GATE) == 0)) {
            cur_opt = 5;
        } else {
            cur_opt = (s8)(cur_opt - 2);
        }
        jfgMod018SetSelectedOpt(cur_opt);
    }

    joy_dx = jfgMenuJoyDx(ctrl_idx);
    if ((joy_dx < JFG_MENU_JOY_STICK_NEG) && (gMod018_frontmenupodiumgettiltli_data_2 == 0)) {
        if ((cur_opt == 0) && (mainGetGameFlag(JFG_MENU_FLAG_TRIBAL_GATE) == 0)) {
            cur_opt = 6;
        } else if ((cur_opt == 2) && (mainGetGameFlag(JFG_MENU_FLAG_SPARE_GATE) != 0)) {
            cur_opt = 0;
        } else {
            cur_opt = (s8)(cur_opt - 1);
        }
        jfgMod018SetSelectedOpt(cur_opt);
        joy_dx = jfgMenuJoyDx(ctrl_idx);
    }

    if ((joy_dx >= JFG_MENU_JOY_STICK_POS) && (gMod018_frontmenupodiumgettiltli_data_2 == 0)) {
        if ((cur_opt == 6) && (mainGetGameFlag(JFG_MENU_FLAG_TRIBAL_GATE) == 0)) {
            cur_opt = 0;
        } else if ((cur_opt == 0) && (mainGetGameFlag(JFG_MENU_FLAG_SPARE_GATE) != 0)) {
            cur_opt = 2;
        } else {
            cur_opt = (s8)(cur_opt + 1);
        }
        jfgMod018SetSelectedOpt(cur_opt);
    }

    if (cur_opt < 0) {
        cur_opt = JFG_MENU_OPTION_COUNT - 1;
        jfgMod018SetSelectedOpt(cur_opt);
    }
    if (cur_opt >= JFG_MENU_OPTION_COUNT) {
        cur_opt = 0;
        jfgMod018SetSelectedOpt(cur_opt);
    }

    if (prev_opt != cur_opt) {
        amSndPlay(JFG_MENU_SFX_MOVE, NULL);
        gMod018_frontmenupodiumgettiltli_bss_55 = 0xFF;
        gMod018_frontmenupodiumgettiltli_bss_54 = 0;
    }
}

static void menuUpdateOptionTexturesAndPodium(
    JfgMenuSubState *podium_sub,
    f32 podium_frame,
    s32 fade_step,
    s32 prev_char,
    s32 next_char
) {
    JfgMenuOptionEntry *options = jfgMod018Options();
    const u8 *option_tex_ids = jfgMod018OptionTexIds();
    const s8 *char_arrow_frames = jfgMod018CharArrowFrames();
    const s8 *arrow_tex_ids = jfgMod018ArrowTexIds();
    s16 *tilt_list = jfgMod018PodiumTiltList();
    s32 arrow_frames[JFG_MENU_ARROW_TEX_COUNT];
    s32 left_frame;
    s32 right_frame;
    s32 tilt_idx;
    s32 i;

    for (i = 0; i < JFG_MENU_OPTION_COUNT; i += 1) {
        s16 tex_frame;

        if (i == (s32)jfgMod018GetSelectedOpt()) {
            tex_frame = 0x100;
            if (gMod018_frontmenupodiumgettiltli_data_57 < podium_frame) {
                s16 alpha = (s16)(options[i].fade_alpha + fade_step);
                if (alpha >= 0x100) {
                    alpha = 0xFF;
                }
                options[i].fade_alpha = alpha;
            }
        } else {
            s16 alpha = (s16)(options[i].fade_alpha - fade_step);

            tex_frame = 0;
            if (alpha < 0) {
                alpha = 0;
            }
            options[i].fade_alpha = alpha;
        }
        modSetTextureFrame(podium_sub, (s32)option_tex_ids[i], tex_frame);
    }

    left_frame = (s32)char_arrow_frames[prev_char] << 8;
    right_frame = (s32)char_arrow_frames[next_char] << 8;
    if (gMod018_frontmenupodiumgettiltli_data_14 != 0) {
        arrow_frames[0] = left_frame + 0x100;
        arrow_frames[1] = right_frame + 0x100;
        arrow_frames[2] = 0x100;
    } else {
        arrow_frames[0] = left_frame;
        arrow_frames[1] = right_frame;
        arrow_frames[2] = 0;
    }

    for (i = 0; i < JFG_MENU_ARROW_TEX_COUNT; i += 1) {
        modSetTextureFrame(podium_sub, (s32)arrow_tex_ids[i], (s16)arrow_frames[i]);
    }

    tilt_list[0] = 0x2008;
    tilt_list[1] = gMod018_frontmenupodiumgettiltli_bss_64;
    tilt_list[2] = 0x200E;
    tilt_list[3] = gMod018_frontmenupodiumgettiltli_bss_64;
    tilt_idx = JFG_MENU_TILT_LIST_OFFSET;

    if (mainGetGameFlag(JFG_MENU_FLAG_TRIBAL_GATE) == 0) {
        tilt_list[tilt_idx] = 0x203E;
        tilt_list[tilt_idx + 1] = 0x4000;
        tilt_idx += 2;
    }
    if (mainGetGameFlag(JFG_MENU_FLAG_SPARE_GATE) != 0) {
        tilt_list[tilt_idx] = 0x201A;
        tilt_list[tilt_idx + 1] = 0x4000;
        tilt_idx += 2;
    }
    if (gMod018_frontmenupodiumgettiltli_bss_57 != -1) {
        tilt_list[tilt_idx] = (s16)((((s32)gMod018_frontmenupodiumgettiltli_bss_57 * 6) + 0x14) | 0x2000);
        tilt_list[tilt_idx + 1] = 0;
        tilt_idx += 2;
    }
    tilt_list[tilt_idx] = 0x1000;
    frontDrawObj(JFG_MENU_OBJ_PODIUM);
}

static void menuDrawCharacterAndGun(s32 cur_char, s8 delta) {
    const JfgMod018CharAnimData *anim_data = jfgMod018CharAnimData();
    u8 model_id = jfgMod018GetCharModelId();
    JfgMenuObj *char_obj = jfgMenuFrontendObj((s32)model_id);
    JfgMenuSubState *char_sub = char_obj->state_6C[0];
    JfgMenuMesh *char_mesh = char_sub->mesh;

    char_sub->frame_delta = delta;
    objAnimDframe(
        char_obj,
        anim_data->anim_speeds[cur_char][(s32)char_obj->anim_idx_3B],
        (f32)delta
    );
    if (char_obj->anim_frame == 1.0f) {
        objAnimSetMove(char_obj, (s8)mathRnd(0, 2), 0.0f);
    }

    char_sub->frame_delta = delta;
    modGenAnimMatrices((BytePtr)char_sub, char_mesh, char_obj, 1.0f, 0.0f);
    lightObject(
        char_obj,
        char_sub,
        char_obj->light_54,
        char_sub->mtx_list[(s32)char_sub->mtx_idx]
    );

    model_id = jfgMod018GetCharModelId();
    if ((model_id != JFG_MENU_CHAR_LUPUS_BASE) && (model_id != JFG_MENU_CHAR_LUPUS_ARMOR)) {
        JfgMenuObj *gun_obj = char_obj->extra_60->gun_obj;
        JfgMenuGunMtx *gun_mtx = char_obj->state_68;

        gun_obj->state_6C[0]->frame_delta = delta;
        objMakeGunMtx(
            char_obj,
            char_sub,
            char_mesh,
            0,
            gun_mtx,
            &gun_mtx->aim_target.x,
            &gun_mtx->aim_target.y,
            &gun_mtx->aim_target.z
        );

        model_id = jfgMod018GetCharModelId();
        if (((model_id == JFG_MENU_CHAR_JUNO_BASE) || (model_id == JFG_MENU_CHAR_JUNO_ARMOR)) &&
            (char_mesh->has_gun_pos != 0U)) {
            gun_mtx->muzzle_pos = *char_sub->gun_attach_pos;
        }
    }

    char_sub->frame_delta = 0;
    objtrans = (s32)gMod018_frontmenupodiumgettiltli_bss_63;
    frontDrawObj(JFG_MENU_OBJ_CHAR_MODEL);
    objtrans = 0xFF;
}

static void menuUpdateParticles(s8 delta) {
    JfgMenuParticle *particles = jfgMod018Particles();
    const u32 *palette = jfgMod018ParticleColors();
    JfgMenuSpriteInst spr_obj;
    s32 spawned = 0;
    s32 i;

    spr_obj.rot_x = 0;
    spr_obj.rot_y = 0;
    spr_obj.sprite_param = 0.0f;

    for (i = 0; i < JFG_MENU_PARTICLE_COUNT; i += 1) {
        JfgMenuParticle *p = &particles[i];

        if ((spawned <= 0) && (p->age < 0) && (gMod018_frontmenupodiumgettiltli_bss_63 != 0xFF)) {
            p->age = 0;
            p->rgba = palette[mathRnd(0, JFG_MENU_PARTICLE_COLOR_COUNT - 1)];
            p->x = (s16)mathRnd(-0x1E, 0x1E);
            p->y = 0x4A;
            p->z = (s16)mathRnd(-0x28, 0x14);
            p->vel_y = (s16)mathRnd(-2, -1);
            p->scale = ((f32)mathRnd(0, 0x64) * gMod018_frontmenupodiumgettiltli_data_58) +
                       gMod018_frontmenupodiumgettiltli_data_59;
            p->angle = (s16)mathRnd(-0x8000, 0x8000);
            p->ang_vel = (s16)mathRnd(-0x200, 0x200);
            p->max_age = (s16)(mathRnd(0, 2) + 0x14);
            p->fade_rate = (s8)mathRnd(5, 0xA);
            spawned += 1;
        }

        if (p->age >= 0) {
            u32 rgba;

            p->age = (s16)(p->age + delta);
            p->y = (s16)(p->y + (p->vel_y * delta));
            p->angle = (s16)(p->angle + (p->ang_vel * delta));

            if (p->max_age < p->age) {
                s32 new_alpha = (s32)(p->rgba & 0xFFU) - ((s32)p->fade_rate * (s32)delta);
                u32 rgb = p->rgba & ~0xFFU;

                if (new_alpha < 0) {
                    p->age = -1;
                    new_alpha = 0;
                    rgb = p->rgba & ~0xFFU;
                }
                p->rgba = rgb;
                p->rgba = rgb | (u32)new_alpha;
            }

            spr_obj.pos.x = (f32)p->x;
            spr_obj.pos.y = (f32)p->y;
            spr_obj.pos.z = (f32)p->z;
            spr_obj.rot_z = p->angle;
            spr_obj.scale = p->scale;

            rgba = p->rgba;
            sprSetIA2ColOverride(
                0xFFU,
                0xFFU,
                0xFFU,
                (u8)((rgba >> 24) & 0xFFU),
                (u8)((rgba >> 16) & 0xFFU),
                (u8)((rgba >> 8) & 0xFFU)
            );
            camDoSprite(
                jfgMenuGfxCursor(),
                jfgMenuMtxS32Cursor(),
                jfgMenuVtxCursor(),
                &spr_obj,
                gMainExtData_221,
                6,
                (u8)(p->rgba & 0xFFU)
            );
            sprClearIA2ColOverride();
        }
    }
}

static void menuDrawLabelsAndSavePrompt(s8 delta, s32 label_fade_step, s32 prev_char, s32 next_char) {
    JfgMenuOptionEntry *options = jfgMod018Options();
    BytePtr *gfx_dl = jfgMenuGfxCursor();
    s16 save_notice_timer;
    s16 prompt_alpha;
    s32 i;

    if (mainGetGameFlag(JFG_MENU_FLAG_TRIBAL_GATE) != 0) {
        frontmenupodiumgettiltlist_step_7(7, delta);
    }
    if (mainGetGameFlag(JFG_MENU_FLAG_SPARE_GATE) == 0) {
        frontmenupodiumgettiltlist_step_7(1, delta);
    }
    frontmenupodiumgettiltlist_step_7(0, delta);
    for (i = 2; i < 7; i += 1) {
        frontmenupodiumgettiltlist_step_7(i, delta);
    }

    fontUseFont(2);
    if (gMod018_frontmenupodiumgettiltli_bss_57 == -1) {
        for (i = 0; i < JFG_MENU_OPTION_COUNT; i += 1) {
            if (options[i].fade_alpha > 0) {
                fontColour(0, 0, (s8)0x80U, (s8)0xFFU, (s32)options[i].fade_alpha);
                jfgMenuPrintXY(
                    gfx_dl,
                    0xA0,
                    0xB0,
                    jfgMenuFrontTextWord(options[i].text_idx),
                    4
                );
            }
        }
    }

    if (gMod018_frontmenupodiumgettiltli_bss_62 > 0) {
        s32 x_left;
        s32 x_right;

        fontColour(0, 0, (s8)0x80U, (s8)0xFFU, (s32)gMod018_frontmenupodiumgettiltli_bss_62);
        if ((viGetVideoMode() & 1) != 0) {
            x_left = 0x6D;
            x_right = 0xD3;
        } else {
            x_left = 0x56;
            x_right = 0xEA;
        }
        jfgMenuPrintXY(
            gfx_dl,
            x_left,
            0xBA,
            jfgMenuFrontTextWord(prev_char + JFG_MENU_TEXT_CHAR_NAMES_BASE),
            1
        );
        jfgMenuPrintXY(
            gfx_dl,
            x_right,
            0xBA,
            jfgMenuFrontTextWord(next_char + JFG_MENU_TEXT_CHAR_NAMES_BASE),
            0
        );
    }

    if (gMod018_frontmenupodiumgettiltli_bss_66 == -1) {
        gMod018_frontmenupodiumgettiltli_bss_66 = 0;
    }

    if (((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_BTN_SAVE) != 0U) &&
        (gMod018_frontmenupodiumgettiltli_bss_66 == 0) &&
        (gMod018_frontmenupodiumgettiltli_bss_67 == 0) &&
        (gMod018_frontmenupodiumgettiltli_data_14 == 0)) {
        gMod018_frontmenupodiumgettiltli_bss_66 = 0x14;
        gMod018_frontmenupodiumgettiltli_bss_67 = 0x3C;
    }

    if (gMod018_frontmenupodiumgettiltli_bss_66 > 0) {
        gMod018_frontmenupodiumgettiltli_bss_66 =
            (s16)(gMod018_frontmenupodiumgettiltli_bss_66 - delta);
        if (gMod018_frontmenupodiumgettiltli_bss_66 <= 0) {
            const Wave6bModsMenuJfgMenuGameState *game_state = mainGetGame();

            mainSaveGame((s32)game_state->save_slot);
            gMod018_frontmenupodiumgettiltli_bss_66 = -1;
        }
    }

    save_notice_timer = gMod018_frontmenupodiumgettiltli_bss_67;
    prompt_alpha = jfgMod018GetBackPromptAlpha();
    if (gMod018_frontmenupodiumgettiltli_data_14 != 0) {
        prompt_alpha = (s16)(prompt_alpha - label_fade_step);
        if (prompt_alpha < 0) {
            prompt_alpha = 0;
        }
    } else {
        prompt_alpha = (s16)(prompt_alpha + label_fade_step);
        if (prompt_alpha >= 0x100) {
            prompt_alpha = 0xFF;
        }
    }
    jfgMod018SetBackPromptAlpha(prompt_alpha);

    if (save_notice_timer == 0) {
        JfgMenuTileEntry save_tiles[2];

        fontColour((s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s32)prompt_alpha);
        jfgMenuPrintXY(
            gfx_dl,
            0xAA,
            0xC2,
            jfgMenuFrontTextWord(JFG_MENU_TEXT_SAVE_PROMPT),
            4
        );
        save_tiles[0].tex = jfgMenuTileTexWordAsOpaque();
        save_tiles[0].frame = 0;
        save_tiles[0].offset_x = -8;
        save_tiles[0].offset_y = -8;
        save_tiles[1].tex = NULL;
        jfgMenuDrawTiles(gfx_dl, save_tiles, 0x82, 0xC6, 0xFFU, 0xFFU, 0xFFU, (u8)prompt_alpha);
    } else {
        save_notice_timer = (s16)(save_notice_timer - delta);
        if (save_notice_timer <= 0) {
            save_notice_timer = 1;
        }
        gMod018_frontmenupodiumgettiltli_bss_67 = save_notice_timer;
        fontColour((s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s8)0xFFU, (s32)prompt_alpha);
        jfgMenuPrintXY(
            gfx_dl,
            0xA0,
            0xC2,
            jfgMenuFrontTextWord(JFG_MENU_TEXT_SAVED_NOTICE),
            4
        );
    }
}

static void menuHandleConfirmExit(JfgMenuPlayerState *player_state) {
    s8 selected_char;

    if (((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_BTN_CONFIRM) == 0U) ||
        (gMod018_frontmenupodiumgettiltli_data_2 != 0)) {
        return;
    }

    if (gMod018_frontmenupodiumgettiltli_data_14 != 0) {
        gMod018_frontmenupodiumgettiltli_data_14 = 0;
        return;
    }

    if (gMod018_frontmenupodiumgettiltli_bss_59 != -1) {
        return;
    }

    gMod018_frontmenupodiumgettiltli_data_2 = 1;
    selected_char = player_state->char_flags;
    if (pauseGetPauseCharacter() != (s32)selected_char) {
        JfgMenuGameChar *char_save =
            mainGetGameCharacter((s32)player_state->player_no, (s32)selected_char);
        s32 region;
        s32 sublevel;
        s32 spawn_entry;

        amTuneStop();
        if (levelGetRegionNo((s32)((u32)char_save->level_74 >> 5)) != 0U) {
            char_save->spawn_entry_05 &= 0xE0U;
        }

        region = (s32)((u32)char_save->level_74 >> 5);
        sublevel = (s32)(char_save->level_74 & 0x1FU);
        spawn_entry = (s32)(char_save->spawn_entry_05 & 0x1FU);
        mainValidateRestart(&region, &sublevel, &spawn_entry);

        char_save->level_74 = (u16)(((u32)region << 5) | ((u32)sublevel & 0x1FU));
        char_save->spawn_entry_05 =
            (u8)((char_save->spawn_entry_05 & 0xE0U) | ((u32)spawn_entry & 0x1FU));

        pauseSetNewLevel(
            (s32)((u32)char_save->level_74 >> 5),
            (s32)player_state->char_flags,
            (s32)(char_save->level_74 & 0x1FU),
            0x10
        );
        gMod018_frontmenupodiumgettiltli_bss_61 = 1;
        player_state->char_flags = (s8)pauseGetPauseCharacter();
    } else if (gMod018_frontmenupodiumgettiltli_bss_61 == 0) {
        pauseSetScreen(0x0A);
    }
}

void menuScreen(s8 delta) {
    JfgMenuObj *player_obj = jfgMenuPlayerObj(0);
    JfgMenuPlayerState *player_state = player_obj->state_68;
    Wave6bModsMenuJfgMenuFrontSlot *slots = jfgMenuCurrentSlots();
    JfgMenuObj *podium_obj;
    JfgMenuSubState *podium_sub;
    s32 armor_flag = (s32)player_state->char_flags & JFG_MENU_CHAR_ARMOR_BIT;
    s32 cur_char;
    s32 prev_char;
    s32 next_char;
    s32 label_fade_step;
    u8 model_id;

    if (armor_flag != 0) {
        cur_char = (s32)jfgMod018GetCharModelId() - JFG_MENU_CHAR_ARMOR_MODEL;
    } else {
        cur_char = (s32)jfgMod018GetCharModelId() - JFG_MENU_CHAR_BASE_MODEL;
    }

    prev_char = jfgMenuGetSelectableCharacter(cur_char, -1);
    next_char = jfgMenuGetSelectableCharacter(cur_char, 1);

    menuUpdateCharacterSwitch(player_state, armor_flag, (s32)delta, &cur_char, prev_char, next_char);

    label_fade_step = (s32)delta * 4;
    if (gMod018_frontmenupodiumgettiltli_data_14 != 0) {
        podium_obj = jfgMenuPodiumObj();
        if (gMod018_frontmenupodiumgettiltli_data_56 <= podium_obj->anim_frame) {
            s32 label_alpha = (s32)gMod018_frontmenupodiumgettiltli_bss_62 + label_fade_step;

            if (label_alpha >= 0x100) {
                label_alpha = 0xFF;
            }
            gMod018_frontmenupodiumgettiltli_bss_62 = (s16)label_alpha;
        }
    } else {
        s16 label_alpha = (s16)(gMod018_frontmenupodiumgettiltli_bss_62 - label_fade_step);

        if (label_alpha < 0) {
            label_alpha = 0;
        }
        gMod018_frontmenupodiumgettiltli_bss_62 = label_alpha;

        if ((gMod018_frontmenupodiumgettiltli_bss_57 == -1) &&
            (gMod018_frontmenupodiumgettiltli_bss_66 == 0)) {
            menuUpdateNavigation();
        }
    }

    frontmenupodiumgettiltlist_step_1();
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MENU_CAM_FOV_DEFAULT, 1);
    camStandardPersp(jfgMenuGfxCursor(), jfgMenuMtxCursor());
    frontDrawObj(JFG_MENU_OBJ_BG_GRID);
    camSetFOV(JFG_MENU_CAM_FOV_DEFAULT, 1);
    camStandardPersp(jfgMenuGfxCursor(), jfgMenuMtxCursor());

    model_id = jfgMod018GetCharModelId();
    if ((model_id == JFG_MENU_CHAR_LUPUS_BASE) || (model_id == JFG_MENU_CHAR_LUPUS_ARMOR)) {
        slots[JFG_MENU_SLOT_CHAR_MODEL].rot_x = JFG_MENU_SLOT_ROT_LOCKED;
    } else {
        slots[JFG_MENU_SLOT_CHAR_MODEL].rot_x =
            (s16)(slots[JFG_MENU_SLOT_CHAR_MODEL].rot_x + ((s32)delta << 7));
        gMod018_frontmenupodiumgettiltli_bss_64 = slots[JFG_MENU_SLOT_CHAR_MODEL].rot_x;
    }

    podium_obj = jfgMenuPodiumObj();
    podium_sub = podium_obj->state_6C[0];
    podium_sub->frame_delta = delta;
    objAnimDframe(podium_obj, jfgMod018GetAnimSpeed(), (f32)delta);

    if (gMod018_frontmenupodiumgettiltli_bss_57 != -1) {
        s8 delay;

        if (((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_BTN_SELECT) != 0U) &&
            (gMod018_frontmenupodiumgettiltli_data_2 == 0)) {
            jfgMod018SetTransitionDelay(0);
        }
        delay = jfgMod018GetTransitionDelay();
        if (delta < delay) {
            jfgMod018SetTransitionDelay((s8)(delay - delta));
        } else if (delay != -100) {
            const JfgMenuOptionEntry *options = jfgMod018Options();

            pauseSetScreen((s32)options[(s32)gMod018_frontmenupodiumgettiltli_bss_57].screen_id);
            jfgMod018SetTransitionDelay(-100);
        }
    }

    if (((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_BTN_SELECT) != 0U) &&
        (gMod018_frontmenupodiumgettiltli_bss_57 == -1) &&
        (gMod018_frontmenupodiumgettiltli_bss_66 == 0) &&
        (gMod018_frontmenupodiumgettiltli_data_2 == 0)) {
        s8 selected_opt;

        if (gMod018_frontmenupodiumgettiltli_data_14 == 0) {
            amSndPlay(JFG_MENU_SFX_CONFIRM, NULL);
        }
        selected_opt = jfgMod018GetSelectedOpt();
        if (selected_opt == 0) {
            gMod018_frontmenupodiumgettiltli_data_14 = 1;
        } else {
            jfgMod018SetAnimSpeed(-jfgMod018GetAnimSpeed());
            gMod018_frontmenupodiumgettiltli_bss_57 = selected_opt;
            jfgMod018SetTransitionDelay(0x3C);
        }
    }

    if (gMod018_frontmenupodiumgettiltli_bss_57 != -1) {
        f32 zoom_fov = jfgMod018GetZoomFov();
        s32 step;

        for (step = 0; step < (s32)delta; step += 1) {
            zoom_fov += (JFG_MENU_CAM_FOV_ZOOM_TARGET - zoom_fov) * JFG_MENU_CAM_FOV_ZOOM_RATE;
        }
        jfgMod018SetZoomFov(zoom_fov);
    }

    menuUpdateOptionTexturesAndPodium(
        podium_sub,
        podium_obj->anim_frame,
        (s32)delta * 8,
        prev_char,
        next_char
    );

    if (gMod018_frontmenupodiumgettiltli_bss_60 == 0) {
        menuDrawCharacterAndGun(cur_char, delta);
    }

    menuUpdateParticles(delta);
    menuDrawLabelsAndSavePrompt(delta, label_fade_step, prev_char, next_char);
    menuHandleConfirmExit(player_state);
}
