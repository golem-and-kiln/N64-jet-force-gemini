/* Arcade cabinet interaction, high-score screen rendering, time formatting, and race pickup initialization. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b15.h"

void arcadeInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgArcadeCabinetObj *obj = obj_raw;
    const JfgArcadeSetup *setup = setup_raw;
    JfgArcadeState *state = obj->state;
    u8 radius = setup->radius;

    obj->rot_x = (s16)((u32)setup->rot_x_hi << 8);
    state->activate_range_sq = (f32)((u32)radius * (u32)radius);
    state->min_y = obj->pos.y + (f32)setup->min_y_off;
    state->max_y = obj->pos.y + (f32)setup->max_y_off;
    state->range_x_0C = (f32)((u32)setup->param_0D * 4U);
    state->range_z_10 = (f32)((s32)setup->param_0E * 4);
    state->speed_q8_14 = (s32)setup->param_0F << 8;
    state->cam_pos.x = obj->pos.x + (f32)((s32)setup->cam_off_x * 4);
    state->cam_pos.y = obj->pos.y + (f32)((s32)setup->cam_off_y * 4);
    state->cam_pos.z = obj->pos.z + (f32)((s32)setup->cam_off_z * 4);
    state->token_inserted = 0U;
    state->target_level = setup->target_level;
    state->screen_fade = 0U;
    state->launching = 0U;
    state->active_player = NULL;
    state->return_setup = setup->return_setup;

    if ((state->target_level == JFG_ARCADE_LEVEL_MIZAR_RACE) && (mainPlayerHas(0) == 0)) {
        state->target_level = 0;
    }
}

void arcadeControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgArcadeCabinetObj *obj = obj_raw;
    JfgArcadeState *state = obj->state;
    JfgArcadePlayerObj *player = jfgArcadeGetPlayer(0);
    JfgArcadePlayerState *pstate;
    u16 pressed;

    if (player == NULL) {
        return;
    }

    pstate = player->state;
    pressed = joyGetPressed(0);
    if (state->launching != 0U) {
        pressed = 0U;
    }

    state->timer = (s16)(state->timer + delta_frames);

    if (state->active_player == NULL) {
        s32 fade_step = delta_frames * 4;

        if (((pressed & JFG_ARCADE_JOY_A_MASK) != 0U) &&
            (pstate->busy_flag_568 == 0U) &&
            (player->mesh->flags_06 >= JFG_ARCADE_PLAYER_READY_FLAGS)) {
            s16 yaw_diff = (s16)(obj->rot_x - player->rot_x);

            if ((yaw_diff >= JFG_ARCADE_YAW_DIFF_MIN) && (yaw_diff < JFG_ARCADE_YAW_DIFF_LIMIT)) {
                f32 dx = player->pos.x - obj->pos.x;
                f32 dz = player->pos.z - obj->pos.z;

                if (((dx * dx) + (dz * dz)) < state->activate_range_sq) {
                    f32 py = player->pos.y;

                    if ((state->min_y <= py) && (py <= state->max_y)) {
                        pstate->arcade_mode = JFG_ARCADE_MODE_ENTER;
                        state->active_player = player;
                        state->timer = 0;
                        arcadecameraInit(obj_raw);
                        mainPauseDisable(JFG_ARCADE_PAUSE_DISABLE_TICKS);
                    }
                }
            }
        }

        if (fade_step < (s32)state->screen_fade) {
            state->screen_fade = (u8)((s32)state->screen_fade - fade_step);
        } else {
            state->screen_fade = 0U;
        }
    } else {
        JfgArcadePlayerState *active_pstate = state->active_player->state;

        if (state->screen_fade >= JFG_ARCADE_FADE_ACTIVE_MIN) {
            if (state->target_level == 0) {
                if ((pressed & JFG_ARCADE_JOY_CANCEL_MASK) != 0U) {
                    active_pstate->arcade_mode = JFG_ARCADE_MODE_EXIT;
                    state->active_player = NULL;
                }
            } else if ((pressed & JFG_ARCADE_JOY_B_MASK) != 0U) {
                active_pstate->arcade_mode = JFG_ARCADE_MODE_EXIT;
                state->active_player = NULL;
            } else if ((state->token_inserted == 0U) && ((pressed & JFG_ARCADE_JOY_A_MASK) != 0U)) {
                JfgArcadeSaveChar *save_char = mainGetGameCharacter((s32)active_pstate->player_idx, (s32)active_pstate->character_id);

                if (save_char->tokens > 0) {
                    amDittyPlay(JFG_ARCADE_DITTY_TOKEN);
                    save_char->tokens--;
                    state->token_inserted = 1U;
                } else {
                    amSndPlay(JFG_ARCADE_SND_NO_TOKEN, NULL);
                }
            } else if ((state->token_inserted != 0U) && ((pressed & JFG_ARCADE_JOY_CONFIRM_MASK) != 0U)) {
                amSndPlay(JFG_ARCADE_SND_START_GAME, NULL);
                state->launching = 1U;
                racingReturnSetup = state->return_setup;
                mainChangeLevel((s32)state->target_level, 3, 0, (s32)frontGetMode(), 1, 0);
            }
        }

        {
            s32 next_fade = (s32)state->screen_fade + delta_frames;

            if ((next_fade & 0xFF) >= (s32)JFG_ARCADE_FADE_MAX + 1) {
                state->screen_fade = JFG_ARCADE_FADE_MAX;
            } else {
                state->screen_fade = (u8)next_fade;
            }
        }
    }

    if (state->active_player != NULL) {
        JfgArcadePlayerState *active_pstate = state->active_player->state;

        if (active_pstate->pause_timer_5C8 < JFG_ARCADE_PAUSE_DISABLE_TICKS) {
            active_pstate->pause_timer_5C8 = JFG_ARCADE_PAUSE_DISABLE_TICKS;
        }
    }

    if (state->screen_fade < JFG_ARCADE_FADE_VISIBLE_MIN) {
        if (obj_raw == arcadeScreen) {
            arcadeScreen = NULL;
        }
    } else {
        arcadeScreen = obj_raw;
    }
}

void arcadeinit_step_1(BytePtr *dl_cursor, s32 alpha) {
    JfgArcadeRect *rects = jfgArcadeRects();
    u32 alpha_byte = (u32)alpha & 0xFFU;
    u32 orig_color0;
    u32 orig_color1;
    s32 i;

    for (i = 0; i < JFG_ARCADE_RECT_COUNT; i++) {
        rects[i].color = (rects[i].color & ~0xFFU) | alpha_byte;
    }

    orig_color0 = rects[0].color;
    orig_color1 = rects[1].color;
    for (i = 0; i < JFG_ARCADE_RECT_COUNT - 2; i++) {
        rects[i].color = rects[i + 2].color;
    }
    rects[JFG_ARCADE_RECT_COUNT - 2].color = orig_color0;
    rects[JFG_ARCADE_RECT_COUNT - 1].color = orig_color1;

    frontDrawRectangles(dl_cursor, jfgArcadeCountAsS16Ptr(JFG_ARCADE_RECT_COUNT), rects, 0);
}

void arcadeDrawScreen(BytePtr *dl_cursor, s32 cam_a, s32 cam_b, OpaquePtr obj_raw) {
    JfgArcadeCabinetObj *obj = obj_raw;
    JfgArcadeState *state = obj->state;
    s32 open_scale;
    s32 half_h;
    s32 half_w;
    JfgArcadeRect bg_rect;
    s32 text_alpha;

    mainPauseDisable(JFG_ARCADE_PAUSE_DISABLE_TICKS);

    if (state->screen_fade < JFG_ARCADE_FADE_VISIBLE_MIN) {
        return;
    }

    fontBackground(0, 0, 0, 0);
    open_scale = ((s32)state->screen_fade - JFG_ARCADE_FADE_BASE) * 4;
    if (open_scale > 0x100) {
        open_scale = 0x100;
    }

    half_h = (open_scale * JFG_ARCADE_INNER_HALF_H) >> 8;
    half_w = (open_scale * JFG_ARCADE_INNER_HALF_W) >> 8;
    bg_rect.x0 = (s16)(JFG_ARCADE_SCREEN_CENTER_X - half_w);
    bg_rect.y0 = (s16)(JFG_ARCADE_SCREEN_CENTER_Y - half_h);
    bg_rect.x1 = (s16)(JFG_ARCADE_SCREEN_CENTER_X + half_w);
    bg_rect.y1 = (s16)(JFG_ARCADE_SCREEN_CENTER_Y + half_h);
    bg_rect.color = JFG_ARCADE_BG_COLOR;

    frontDrawRectangles(dl_cursor, jfgArcadeCountAsS16Ptr(1), &bg_rect, 0);

    text_alpha = ((s32)state->screen_fade - JFG_ARCADE_TEXT_FADE_BASE) * 4;
    if (text_alpha > 0) {
        u32 *records = arcadeinit_step_2(state->target_level);
        char prompt_buf[64];
        char credits_buf[64];
        char header_buf[64];

        if (text_alpha >= 0x100) {
            text_alpha = JFG_ARCADE_ALPHA_MAX;
        }

        if ((state->target_level != 0) &&
            (state->token_inserted == 0U) &&
            ((state->timer & JFG_ARCADE_TABLE_TIMER_MASK) != 0)) {
            arcadeinit_step_4(dl_cursor, records, text_alpha);
        } else if ((obj->def != NULL) && (obj->def->sprite_table != NULL)) {
            s32 sprite_id = obj->def->sprite_table[0];
            s16 cur_target = state->target_level;

            if (sprite_id != 0) {
                JfgArcadeSpriteObj spr;
                u32 prim_alpha = ((u32)(text_alpha * 0xE0) >> 8) & 0xFFU;

                spr.rot_x = 0;
                spr.rot_y = 0;
                spr.rot_z = 0;
                spr.flags_06 = 0;
                spr.scale = 1.0f;
                spr.pos.x = 0.0f;
                spr.pos.y = 0.0f;
                spr.pos.z = 1.0f;
                spr.sprite_param = 0.0f;

                camStandardOrtho(dl_cursor, jfgArcadeS32AsBytePtrPtr(cam_a));
                sprSetTextureFilter(0);
                jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_SETPRIMCOLOR, prim_alpha | 0xFFFFFF00U);
                jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_SETENVCOLOR, 0xFFFFFFFFU);
                camDo2DSprite(
                    dl_cursor,
                    jfgArcadeS32AsS32Ptr(cam_a),
                    jfgArcadeS32AsBytePtrPtr(cam_b),
                    &spr,
                    sprite_id,
                    4,
                    (u8)text_alpha
                );
                sprSetTextureFilter(1);
                camSetView(dl_cursor, jfgArcadeS32AsBytePtrPtr(cam_a));
                jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_SETPRIMCOLOR, 0xFFFFFFFFU);
                cur_target = state->target_level;
            }

            if (cur_target == JFG_ARCADE_LEVEL_MIZAR_RACE) {
                arcadeinit_step_1(dl_cursor, text_alpha);
            }
        }

        if (state->token_inserted != 0U) {
            sprintf(prompt_buf, "%s", jfgArcadeStr(&gMod075_arcadeinit_data_9));
        } else {
            sprintf(prompt_buf, "%s", jfgArcadeStr(&gMod075_arcadeinit_data_10));
        }
        sprintf(credits_buf, jfgArcadeStr(&gMod075_arcadeinit_data_11), (s32)state->token_inserted);
        sprintf(header_buf, "%s", jfgArcadeStr(&gMod075_arcadeinit_data_12));

        fontUseFont(JFG_ARCADE_FONT_ID);
        fontColour(0x20, (s8)0xFF, 0x20, (s8)0xFF, text_alpha);
        jfgArcadePrintXY(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0x28, jfgArcadeStr(&gMod075_arcadeinit_data_13), 1);

        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, text_alpha);
        arcadeinit_step_3(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0x28, (s32)(records[0] >> JFG_RACE_TIME_SHIFT));

        if ((state->target_level != 0) &&
            (((state->timer & JFG_ARCADE_PROMPT_BLINK_MASK) != 0) || (state->token_inserted != 0U))) {
            fontColour((s8)0xFF, (s8)0xFF, 0x40, (s8)0xFF, text_alpha);
            jfgArcadePrintXY(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0x9E, prompt_buf, 4);
        }

        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, text_alpha);
        jfgArcadePrintXY(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0xB2, credits_buf, 4);
        fontColour((s8)0xFF, (s8)0x80, 0x20, (s8)0xFF, text_alpha);
        jfgArcadePrintXY(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0xC2, header_buf, 4);
    }

    if (state->target_level == 0) {
        s32 out_order_alpha;
        u32 rect_w0 = JFG_ARCADE_DL_FILLRECT | (((u32)bg_rect.x1 & 0x3FFU) << 14) | (((u32)bg_rect.y1 & 0x3FFU) << 2);
        u32 rect_w1 = (((u32)bg_rect.x0 & 0x3FFU) << 14) | (((u32)bg_rect.y0 & 0x3FFU) << 2);

        jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_SETPRIMCOLOR, JFG_ARCADE_OUT_ORDER_BG_COLOR);
        jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_SETENVCOLOR, 0xFFFFFFFFU);
        jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_DISPLAYLIST, jfgArcadeGfxTableAddr(&gMod075_arcadeinit_data_7));
        jfgArcadeEmitGfxCmd(dl_cursor, rect_w0, rect_w1);
        texDPInit(dl_cursor);

        out_order_alpha = ((s32)state->screen_fade - JFG_ARCADE_TEXT_FADE_BASE) * 4;
        if (out_order_alpha > 0) {
            if (out_order_alpha >= 0x100) {
                out_order_alpha = JFG_ARCADE_ALPHA_MAX;
            }

            fontUseFont(JFG_ARCADE_FONT_ID);
            fontColour(0, 0, 0, (s8)0xFF, out_order_alpha);
            jfgArcadePrintXY(dl_cursor, 0xA1, 0x9F, jfgArcadeStr(&gMod075_arcadeinit_data_14), 0x0C);
            fontColour((s8)0xFF, (s8)0xE0, 0x10, (s8)0xFF, out_order_alpha);
            jfgArcadePrintXY(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0x9E, jfgArcadeStr(&gMod075_arcadeinit_data_15), 0x0C);
        }

        jfgArcadeEmitGfxCmd(dl_cursor, JFG_ARCADE_DL_SETPRIMCOLOR, 0xFFFFFFFFU);
    }
}

u32 * arcadeinit_step_2(s16 level_id) {
    return jfgArcadeTimeTableU32(level_id);
}

void arcadeinit_step_3(BytePtr *dl_cursor, s32 x, s32 y, s32 time_ms) {
    s32 mins_tens = time_ms / 60000;
    s32 rem = time_ms % 60000;
    s32 mins_ones = rem / 6000;
    s32 secs_tens;
    s32 secs_ones;
    s32 hundredths_tens;
    char digit_str[2];

    rem %= 6000;
    secs_tens = rem / 1000;
    rem %= 1000;
    secs_ones = rem / 100;
    rem %= 100;
    hundredths_tens = rem / 10;
    rem %= 10;

    fontUseFont(JFG_ARCADE_FONT_ID);
    digit_str[1] = '\0';

    digit_str[0] = (char)(mins_tens + '0');
    jfgArcadePrintXY(dl_cursor, x + 0x04, y, digit_str, 4);

    digit_str[0] = (char)(mins_ones + '0');
    jfgArcadePrintXY(dl_cursor, x + 0x0C, y, digit_str, 4);

    jfgArcadePrintXY(dl_cursor, x + 0x12, y, jfgArcadeStr(&gMod075_arcadeinit_data_16), 4);

    digit_str[0] = (char)(secs_tens + '0');
    jfgArcadePrintXY(dl_cursor, x + 0x18, y, digit_str, 4);

    digit_str[0] = (char)(secs_ones + '0');
    jfgArcadePrintXY(dl_cursor, x + 0x20, y, digit_str, 4);

    jfgArcadePrintXY(dl_cursor, x + 0x26, y, jfgArcadeStr(&gMod075_arcadeinit_data_17), 4);

    digit_str[0] = (char)(hundredths_tens + '0');
    jfgArcadePrintXY(dl_cursor, x + 0x2C, y, digit_str, 4);

    digit_str[0] = (char)(rem + '0');
    jfgArcadePrintXY(dl_cursor, x + 0x34, y, digit_str, 4);
}

s32 arcadeinit_step_4(BytePtr *dl_cursor, u32 *records, s32 alpha) {
    const char *charset = jfgArcadeStr(&gMod075_arcadeinit_data_8);
    char initial_str[2];
    s32 y = 0x54;
    s32 rem = JFG_RACE_RECORD_COUNT - 1;
    s32 ret;

    fontUseFont(JFG_ARCADE_FONT_ID);
    fontBackground(0, 0, 0, 0);
    fontColour((s8)0xFF, (s8)0xE0, 0x20, (s8)0xFF, alpha);
    jfgArcadePrintXY(dl_cursor, JFG_ARCADE_SCREEN_CENTER_X, 0x44, jfgArcadeStr(&gMod075_arcadeinit_data_18), 4);

    initial_str[1] = '\0';

    for (;;) {
        u32 entry = *records;

        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, alpha);
        arcadeinit_step_3(dl_cursor, 0x74, y, (s32)(entry >> JFG_RACE_TIME_SHIFT));

        fontColour(0x20, (s8)0x80, (s8)0xFF, (s8)0xFF, alpha);
        initial_str[0] = charset[(entry >> 12) & 0x3FU];
        jfgArcadePrintXY(dl_cursor, 0xB8, y, initial_str, 4);

        initial_str[0] = charset[(entry >> 6) & 0x3FU];
        jfgArcadePrintXY(dl_cursor, 0xC0, y, initial_str, 4);

        initial_str[0] = charset[entry & 0x3FU];
        jfgArcadePrintXY(dl_cursor, 0xC8, y, initial_str, 4);

        ret = rem;
        records++;
        y += 0x0C;
        if (rem == 0) {
            break;
        }
        rem--;
    }

    return ret;
}

void racepickupInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgRacePickupObj *obj = obj_raw;
    const JfgRacePickupSetup *setup = setup_raw;
    s16 respawn_seconds = setup->respawn_seconds;

    if (respawn_seconds == 0) {
        obj->respawn_timer = 0;
        obj->alpha = JFG_RACE_PICKUP_ALPHA_INIT;
        return;
    }

    obj->respawn_timer = (s32)respawn_seconds * JFG_RACE_PICKUP_FRAMES_PER_SEC;
    obj->alpha = JFG_RACE_PICKUP_ALPHA_ACTIVE;
}
