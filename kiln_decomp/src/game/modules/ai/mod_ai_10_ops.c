/* Sidekick pad control loop, cleanup, and mission-window viewport scissor display list. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b01.h"

void sidekickpadControl(OpaquePtr pad_obj_raw, s32 frame_delta) {
    Wave7ModsAiJfgSidekickPadObj *pad_obj = pad_obj_raw;
    Wave7ModsAiJfgSidekickPadState *pad_state = jfgAiPadState(pad_obj);
    Wave7ModsAiJfgSidekickPadObj *player_obj = jfgAiGetPlayerObj(0);
    Wave7ModsAiJfgSidekickPlayerState *player_state = jfgAiPadPlayerState(player_obj);
    JfgSidekickGameChar *game_char = jfgAiGetGameCharacter(player_state->player_no, player_state->char_slot);
    u16 pressed = joyGetPressed((s32)player_state->player_no);
    u8 cur_menu_state;

    if (cooperativeGame != 0U) {
        pressed = (u16)(pressed | joyGetPressed(1));
    }

    pad_state->near_pad_flag = 0;
    pad_obj->runtime_flags = 0;
    sidekickpadfree_step_1(pad_obj, pad_state, frame_delta);

    cur_menu_state = pad_state->menu_state;
    if ((u32)cur_menu_state < JFG_SIDEKICK_STATE_COUNT) {
        switch (cur_menu_state) {
        case JFG_SIDEKICK_STATE_IDLE: {
            f32 dx = player_obj->pos.x - pad_obj->pos.x;
            f32 dz = player_obj->pos.z - pad_obj->pos.z;
            f32 player_y = player_obj->pos.y;
            f32 dist_sq = (dx * dx) + (dz * dz);

            if (dist_sq < gMod022_sidekickpadfree_data_24) {
                pad_state->near_pad_flag = 1;
                if ((pressed & JFG_ROBOT_JOY_START_MASK) != 0U &&
                    player_state->partner_obj != NULL &&
                    player_state->busy_flag == 0U &&
                    player_obj->hitbox->hp >= JFG_ROBOT_FREE_PAD_MIN_HP &&
                    (game_char->sidekick_energy > 0 || pad_state->mission_id == JFG_ROBOT_MISSION_FREE_PLAY)) {
                    f32 activate_radius = pad_state->activate_radius;

                    if (dist_sq < (activate_radius * activate_radius) &&
                        player_y < pad_state->max_y &&
                        pad_state->min_y < player_y) {
                        pad_state->active_player = player_state;
                        pad_state->menu_state = JFG_SIDEKICK_STATE_OPEN_DELAY;
                        player_state->robot_mode = JFG_ROBOT_MODE_PAD_MENU;
                        jfgAiCameraInit(pad_obj, 0, 1);
                        mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
                        sidekickpadfree_step_4((s32)pad_state->mission_id);
                    }
                }
            }
            break;
        }
        case JFG_SIDEKICK_STATE_OPEN_DELAY: {
            s16 delay;

            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            delay = (s16)(jfgAiGetOpenDelayTimer() - (s16)frame_delta);
            jfgAiSetOpenDelayTimer(delay);
            if (delay <= 0) {
                gMod022_sidekickpadfree_data_14 = 0;
                jfgAiSetPanelAlpha(1);
                gMod022_sidekickpadfree_data_17 = 0;
                mainSetGameWindow(
                    0, 0, JFG_ROBOT_WINDOW_FULL_W, JFG_ROBOT_WINDOW_FULL_H,
                    JFG_ROBOT_WINDOW_X0, JFG_ROBOT_WINDOW_Y0,
                    JFG_ROBOT_WINDOW_X1, JFG_ROBOT_WINDOW_Y1,
                    JFG_ROBOT_WINDOW_STEPS
                );
                pad_state->menu_state = JFG_SIDEKICK_STATE_WINDOW_OPEN;
            }
            break;
        }
        case JFG_SIDEKICK_STATE_WINDOW_OPEN:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            if (mainGameWindowChanging() == 0) {
                gMod022_sidekickpadfree_data_14 = 1;
                gMod022_sidekickpadfree_data_16 = 0;
                gMod022_sidekickpadfree_data_17 = 2;
                gMod022_sidekickpadfree_data_18 = 0;
                pad_state->menu_state = JFG_SIDEKICK_STATE_FADE_IN;
                animseqStartNoisyFade(0, 0x40, 0xFF, 0xFF, 0x14);
            }
            break;
        case JFG_SIDEKICK_STATE_FADE_IN:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            if (fadeA == JFG_ROBOT_FADE_ALPHA_DONE) {
                animseqSetupGroup(1);
                fadeA = JFG_ROBOT_FADE_ALPHA_DONE;
                pad_state->menu_state = JFG_SIDEKICK_STATE_READY;
            }
            break;
        case JFG_SIDEKICK_STATE_READY:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            gMod022_sidekickpadfree_data_11 = (u8)animTemp;
            if ((pressed & JFG_ROBOT_JOY_CONFIRM_MASK) != 0U) {
                amSndPlay(JFG_ROBOT_SFX_SELECT, NULL);
                if (amTuneGetSeqNo() != JFG_ROBOT_TUNE_MISSION) {
                    jfgAiTuneFadeScaled(0.25f, 0);
                    pad_state->fade_timer = JFG_ROBOT_DELAY_FADE_FRAMES;
                    pad_state->pending_tune = (s8)JFG_ROBOT_TUNE_MISSION;
                } else {
                    pad_state->fade_timer = 0;
                    pad_state->pending_tune = -1;
                }
                pad_state->menu_state = JFG_SIDEKICK_STATE_START_DELAY;
            } else if ((pressed & JFG_ROBOT_JOY_CANCEL_MASK) != 0U) {
                u8 cur_seq;
                u8 level_tune;

                amSndPlay(JFG_ROBOT_SFX_SELECT, NULL);
                cur_seq = amTuneGetSeqNo();
                level_tune = jfgAiGetLevel()->tune_id;
                if (cur_seq != level_tune) {
                    jfgAiTuneFadeScaled(0.25f, 0);
                    pad_state->fade_timer = JFG_ROBOT_DELAY_FADE_FRAMES;
                    pad_state->pending_tune = (s8)jfgAiGetLevel()->tune_id;
                } else {
                    pad_state->fade_timer = 0;
                    pad_state->pending_tune = -1;
                }
                pad_state->menu_state = JFG_SIDEKICK_STATE_CANCEL_DELAY;
            }
            break;
        case JFG_SIDEKICK_STATE_START_DELAY:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            pad_state->fade_timer = (s8)(pad_state->fade_timer - frame_delta);
            if (pad_state->fade_timer <= 0) {
                sidekickpadfree_step_5(pad_state->active_player);
                animseqSetupGroup(0);
                setupClearScreen(jfgAiClearScreenParams());
                mainSetGameWindow(
                    JFG_ROBOT_WINDOW_X0, JFG_ROBOT_WINDOW_Y0,
                    JFG_ROBOT_WINDOW_X1, JFG_ROBOT_WINDOW_Y1,
                    0, 0, JFG_ROBOT_WINDOW_FULL_W, JFG_ROBOT_WINDOW_FULL_H, -1
                );
                gMod022_sidekickpadfree_data_14 = 0;
                jfgAiSetPanelAlpha(0);
                pad_state->menu_state = JFG_SIDEKICK_STATE_IN_MISSION;
                if (pad_state->mission_id != JFG_ROBOT_MISSION_FREE_PLAY) {
                    game_char->sidekick_energy = (s16)(game_char->sidekick_energy - 1);
                }
                if (pad_state->pending_tune != -1) {
                    amTunePlay((u8)pad_state->pending_tune);
                    amTuneSetVolume(JFG_ROBOT_TUNE_FULL_VOL);
                    pad_state->pending_tune = -1;
                }
            }
            break;
        case JFG_SIDEKICK_STATE_CANCEL_DELAY:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            pad_state->fade_timer = (s8)(pad_state->fade_timer - frame_delta);
            if (pad_state->fade_timer <= 0) {
                Wave7ModsAiJfgSidekickPlayerState *active_player = pad_state->active_player;

                active_player->robot_mode = JFG_ROBOT_MODE_EXIT;
                player_state = active_player;
                jfgAiCameraInit(pad_obj, (s32)active_player->saved_cam_angle, 0);
                sidekickpadCamera(camGetPtr(), 2);
                animseqSetupGroup(0);
                setupClearScreen(jfgAiClearScreenParams());
                mainSetGameWindow(
                    JFG_ROBOT_WINDOW_X0, JFG_ROBOT_WINDOW_Y0,
                    JFG_ROBOT_WINDOW_X1, JFG_ROBOT_WINDOW_Y1,
                    0, 0, JFG_ROBOT_WINDOW_FULL_W, JFG_ROBOT_WINDOW_FULL_H, -1
                );
                gMod022_sidekickpadfree_data_14 = 0;
                jfgAiSetPanelAlpha(0);
                pad_state->menu_state = JFG_SIDEKICK_STATE_IDLE;
                if (pad_state->pending_tune != -1) {
                    amTunePlay((u8)pad_state->pending_tune);
                    amTuneSetVolume(JFG_ROBOT_TUNE_FULL_VOL);
                    pad_state->pending_tune = -1;
                }
            }
            break;
        case JFG_SIDEKICK_STATE_IN_MISSION: {
            Wave7ModsAiJfgSidekickPlayerState *active_player = pad_state->active_player;
            u8 robot_mode = active_player->robot_mode;

            if (robot_mode == JFG_ROBOT_MODE_NONE) {
                pad_state->menu_state = JFG_SIDEKICK_STATE_IDLE;
            } else if (robot_mode == JFG_ROBOT_MODE_ABORTED) {
                gMod022_sidekickpadfree_data_17 = 0;
                pad_state->menu_state = JFG_SIDEKICK_STATE_RESULTS;
                gMod022_sidekickpadfree_data_7 = 0;
                gMod022_sidekickpadfree_data_15 = (s32)JFG_ROBOT_PAGE_SUMMARY;
            } else if (robot_mode == JFG_ROBOT_MODE_FINISHED) {
                s32 mission_idx;
                s8 rank;

                sidekickpadfree_step_8(jfgAiPlayerStateAsBytes(active_player), NULL, NULL);
                mission_idx = gMod022_sidekickpadfree_data_5;
                rank = (s8)gMod022_sidekickpadfree_data_7;
                if (mission_idx == (s32)JFG_ROBOT_MISSION_FREE_PLAY && rank != 0) {
                    pad_state->menu_state = JFG_SIDEKICK_STATE_LEVEL_EXIT;
                    mainChangeLevel(
                        JFG_ROBOT_MISSION_LEVEL_5_OUT,
                        (s32)mainGetNextCharacter(), 0, (s32)frontGetMode(), 0, 0
                    );
                } else if (mission_idx == 4 && rank != 0) {
                    pad_state->menu_state = JFG_SIDEKICK_STATE_LEVEL_EXIT;
                    mainChangeLevel(
                        JFG_ROBOT_MISSION_LEVEL_4_OUT,
                        (s32)mainGetNextCharacter(), 0, (s32)frontGetMode(), 0, 0
                    );
                } else {
                    gMod022_sidekickpadfree_data_17 = 0;
                    jfgAiSetPanelAlpha(1);
                    gMod022_sidekickpadfree_data_14 = 0;
                    pad_state->menu_state = JFG_SIDEKICK_STATE_RESULTS;
                    gMod022_sidekickpadfree_data_15 = (s32)JFG_ROBOT_PAGE_SUMMARY;
                    if (rank != 0) {
                        animseqStartNoisyFade(0, 0x40, 0xFF, 0xFF, 0x3C);
                        jfgAiTuneFadeScaled(0.5f, 0x28);
                        if (gMod022_sidekickpadfree_data_9 == 2) {
                            amDittyPlay(JFG_ROBOT_DITTY_RECORD);
                        } else {
                            amDittyPlay(JFG_ROBOT_DITTY_CLEAR);
                        }
                    }
                    mainSetGameWindow(
                        0, 0, JFG_ROBOT_WINDOW_FULL_W, JFG_ROBOT_WINDOW_FULL_H,
                        JFG_ROBOT_WINDOW_X0, JFG_ROBOT_WINDOW_Y0,
                        JFG_ROBOT_WINDOW_X1, JFG_ROBOT_WINDOW_Y1,
                        JFG_ROBOT_WINDOW_STEPS
                    );
                }
            }
            pad_state->near_pad_flag = 1;
            break;
        }
        case JFG_SIDEKICK_STATE_RESULTS:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            if (mainGameWindowChanging() == 0) {
                gMod022_sidekickpadfree_data_14 = 1;
                if (game_char->sidekick_energy > 0 || pad_state->mission_id == JFG_ROBOT_MISSION_FREE_PLAY) {
                    gMod022_sidekickpadfree_data_16 = 7;
                    gMod022_sidekickpadfree_data_17 = 3;
                    gMod022_sidekickpadfree_data_18 = 0;
                } else {
                    gMod022_sidekickpadfree_data_16 = 8;
                    gMod022_sidekickpadfree_data_17 = 2;
                    gMod022_sidekickpadfree_data_18 = 1;
                }
                gMod022_sidekickpadfree_data_11 = 0;
                if ((pressed & JFG_ROBOT_JOY_CONFIRM_MASK) != 0U && gMod022_sidekickpadfree_data_16 == 7) {
                    amSndPlay(JFG_ROBOT_SFX_SELECT, NULL);
                    pad_state->menu_state = JFG_SIDEKICK_STATE_RETRY_FADE;
                    if (gMod022_sidekickpadfree_data_7 == 0) {
                        animseqStartNoisyFade(0, 0x40, 0xFF, 0xFF, 0x14);
                    }
                    if (gMod022_sidekickpadfree_data_8 != NULL) {
                        objFreeObject(gMod022_sidekickpadfree_data_8);
                        gMod022_sidekickpadfree_data_8 = NULL;
                    }
                    jfgAiTuneFadeScaled(1.0f, JFG_ROBOT_TUNE_FULL_VOL);
                } else if ((pressed & JFG_ROBOT_JOY_CANCEL_MASK) != 0U) {
                    amSndPlay(JFG_ROBOT_SFX_SELECT, NULL);
                    jfgAiTuneFadeScaled(0.25f, 0);
                    pad_state->fade_timer = JFG_ROBOT_DELAY_FADE_FRAMES;
                    pad_state->menu_state = JFG_SIDEKICK_STATE_EXIT_DELAY;
                } else if ((pressed & JFG_ROBOT_JOY_PAGE_MASK) != 0U) {
                    s32 next_page;

                    amSndPlay(JFG_ROBOT_SFX_PAGE, NULL);
                    next_page = (gMod022_sidekickpadfree_data_15 + 1) & 0xFF;
                    gMod022_sidekickpadfree_data_15 = next_page;
                    if (next_page >= (s32)JFG_ROBOT_PAGE_COUNT) {
                        gMod022_sidekickpadfree_data_15 = (s32)JFG_ROBOT_PAGE_PRIMARY;
                    }
                }
            }
            break;
        case JFG_SIDEKICK_STATE_RETRY_FADE:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            if (fadeA == JFG_ROBOT_FADE_ALPHA_DONE) {
                gMod022_sidekickpadfree_data_16 = 0;
                gMod022_sidekickpadfree_data_17 = 2;
                gMod022_sidekickpadfree_data_18 = 0;
                animseqSetupGroup(1);
                fadeA = JFG_ROBOT_FADE_ALPHA_DONE;
                pad_state->menu_state = JFG_SIDEKICK_STATE_READY;
                sidekickpadfree_step_7(player_state);
                player_state->robot_mode = JFG_ROBOT_MODE_PAD_MENU;
                sidekickpadfree_step_4((s32)pad_state->mission_id);
            }
            break;
        case JFG_SIDEKICK_STATE_EXIT_DELAY:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            pad_state->fade_timer = (s8)(pad_state->fade_timer - frame_delta);
            if (pad_state->fade_timer <= 0) {
                jfgAiCameraInit(pad_obj, (s32)player_state->saved_cam_angle, 0);
                sidekickpadCamera(camGetPtr(), 2);
                sidekickpadfree_step_7(player_state);
                setupClearScreen(jfgAiClearScreenParams());
                mainSetGameWindow(
                    JFG_ROBOT_WINDOW_X0, JFG_ROBOT_WINDOW_Y0,
                    JFG_ROBOT_WINDOW_X1, JFG_ROBOT_WINDOW_Y1,
                    0, 0, JFG_ROBOT_WINDOW_FULL_W, JFG_ROBOT_WINDOW_FULL_H, -1
                );
                gMod022_sidekickpadfree_data_14 = 0;
                jfgAiSetPanelAlpha(0);
                fadeCount = 0;
                fadeA = 0;
                pad_state->menu_state = JFG_SIDEKICK_STATE_IDLE;
                if (gMod022_sidekickpadfree_data_8 != NULL) {
                    objFreeObject(gMod022_sidekickpadfree_data_8);
                    gMod022_sidekickpadfree_data_8 = NULL;
                }
                amTunePlay(jfgAiGetLevel()->tune_id);
                amTuneSetVolume(JFG_ROBOT_TUNE_FULL_VOL);
            }
            break;
        case JFG_SIDEKICK_STATE_LEVEL_EXIT:
            mainPauseDisable(JFG_ROBOT_PAUSE_DISABLE_FRAMES);
            break;
        }
        cur_menu_state = pad_state->menu_state;
    }

    if (cur_menu_state != JFG_SIDEKICK_STATE_IDLE &&
        player_state->end_guard_timer < JFG_ROBOT_PLAYER_END_GUARD) {
        player_state->end_guard_timer = JFG_ROBOT_PLAYER_END_GUARD;
    }

    if (pad_state->menu_state != JFG_SIDEKICK_STATE_IDLE) {
        jfgAiSndPlayXYZ(JFG_ROBOT_SFX_PAD_HUM, pad_obj->pos, 1U, &pad_state->snd_handle);
    } else if (pad_state->snd_handle != 0) {
        amSndStopXYZ(pad_state->snd_handle);
    }

    partUpdateTriggers(pad_obj, frame_delta);
}

void sidekickpadFree(OpaquePtr pad_obj_raw) {
    Wave7ModsAiJfgSidekickPadObj *pad_obj = pad_obj_raw;
    Wave7ModsAiJfgSidekickPadState *pad_state = jfgAiPadState(pad_obj);

    if (gMod022_sidekickpadfree_data_8 != NULL) {
        objFreeObject(gMod022_sidekickpadfree_data_8);
        gMod022_sidekickpadfree_data_8 = NULL;
    }
    robotBorder = NULL;
    jfgAiClearRobotButtons();
    if (pad_state->snd_handle != 0) {
        amSndStopXYZ(pad_state->snd_handle);
    }
}

void sidekickpadfree_step_2(BytePtr *gfx_cursor, s32 unused_arg) {
    s32 win_x0 = 0;
    s32 win_y0 = 0;
    s32 win_x1 = 0;
    s32 win_y1 = 0;
    s32 vi_w = 0;
    s32 vi_h = 0;
    u32 scissor_w;
    u32 scissor_h;

    (void)unused_arg;

    viGetCurrentSize(&vi_w, &vi_h);
    mainGameWindowSize(&win_x0, &win_y0, &win_x1, &win_y1);

    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_DL, jfgAiPtrWord(&gMod022_sidekickpadfree_data_20));

    scissor_w = (u32)(s32)((f32)(u32)(vi_w - 1) * 4.0f) & 0xFFFU;
    scissor_h = (u32)(s32)((f32)(u32)(vi_h - 1) * 4.0f) & 0xFFFU;
    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_SETSCISSOR, (scissor_w << 12) | scissor_h);

    if (win_x1 < vi_w) {
        jfgAiEmitGfxCmd(
            gfx_cursor,
            JFG_ROBOT_DL_CMD_TEXRECT | (((u32)vi_w & 0x3FFU) << 14) | (((u32)win_y1 & 0x3FFU) * 4U),
            ((u32)win_x1 & 0x3FFU) << 14
        );
    }
    if (win_y1 < vi_h) {
        jfgAiEmitGfxCmd(
            gfx_cursor,
            JFG_ROBOT_DL_CMD_TEXRECT | (((u32)vi_w & 0x3FFU) << 14) | (((u32)vi_h & 0x3FFU) * 4U),
            ((u32)win_y1 & 0x3FFU) * 4U
        );
    }

    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_RDPPIPESYNC, 0U);
    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_SETPRIMCOLOR, JFG_ROBOT_COLOR_WHITE);
    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_SETENVCOLOR, JFG_ROBOT_COLOR_WHITE);
    camSetScissor(gfx_cursor);
}
