/* Jet Force Gemini multiplayer deathmatch HUD, placement banners, and match-end flow. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b15.h"

void frontDeathMatchScores(s32 player_count, BytePtr *player_objs, s32 delta_ticks) {
    JfgDmScoreSlot *slots = jfgDmScoreSlots();
    JfgMenu7ObjSlot *front_slots = jfgMenu7CurrentSlots();
    u16 *fade_arr = jfgDmGameoverFade();
    s32 *joy_pressed = jfgDmJoyPressed();
    s32 low_health_alarm = 0;
    s32 video_mode;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 saved_cam_mode;
    s32 saved_cam_no;
    s32 player_idx;

    frontcleanupmultiinstruments_step_2(player_objs, delta_ticks);

    video_mode = viGetVideoMode();
    viGetCurrentSize(&screen_w, &screen_h);
    saved_cam_mode = camGetMode();
    saved_cam_no = camGetNo();

    camSetMode(0);
    camSetNo(0);
    camSetScissor(jfgMenu7GfxCursor());
    camStandardOrtho(jfgMenu7GfxCursor(), jfgMenu7MtxCursor());
    fontBackground(0, 0, 0, 0);

    if (multiFinished == 0U) {
        u32 mode_bits = (u32)multiGameType & JFG_DM_MODE_MASK;

        if (mode_bits == JFG_DM_MODE_TIMED) {
            if (frontcleanupmultiinstruments_step_4(player_count, multiGameTime, delta_ticks) != 0) {
                sortByKills();
                jfgDmEndDeathMatch(player_count, player_objs, 0);
            }
        } else if (mode_bits == JFG_DM_MODE_SURVIVOR) {
            s32 alive_count = 0;

            for (player_idx = 0; player_idx < player_count; player_idx++) {
                if (slots[player_idx].lives_13 != 0) {
                    alive_count += 1;
                }
            }

            for (player_idx = 0; player_idx < player_count; player_idx++) {
                if (slots[player_idx].lives_13 == 0) {
                    if (slots[player_idx].finished_15 == 0U) {
                        slots[player_idx].place_14 = (u8)(alive_count + 1);
                        slots[player_idx].finished_15 = 1U;
                    }
                } else {
                    u32 survival = slots[player_idx].survival_time_90 + (u32)delta_ticks;

                    if (survival >= JFG_DM_SURVIVAL_TIME_CAP) {
                        survival = JFG_DM_SURVIVAL_TIME_MAX;
                    }
                    slots[player_idx].survival_time_90 = survival;
                    slots[player_idx].place_14 = 1U;
                }
            }

            if (alive_count < 2) {
                sortPlayers(4);
                jfgDmEndDeathMatch(player_count, player_objs, 0);
            }
        } else {
            s32 reached_target = 0;

            for (player_idx = 0; player_idx < player_count; player_idx++) {
                if ((s32)slots[player_idx].kills_10 >= (s32)multiGameTarget) {
                    reached_target += 1;
                }
            }

            if (reached_target != 0) {
                for (player_idx = 0; player_idx < player_count; player_idx++) {
                    slots[player_idx].finished_15 = 1U;
                }
                sortByKills();
                jfgDmEndDeathMatch(player_count, player_objs, 0);
            }
        }
    }

    if (multiFinished != 0U) {
        mainPauseDisable(0xA);
    }

    for (player_idx = 0; player_idx < player_count; player_idx++) {
        JfgDmPlayerObj *player_obj = jfgDmPlayerObjAt(player_objs, player_idx);

        if (player_obj != NULL) {
            JfgDmPlayerState *player_state = player_obj->state;
            JfgDmScoreSlot *slot = &slots[player_idx];
            JfgDmCharData *char_data;
            s32 pos_x = 0;
            s32 pos_y = 0;

            instMsgQueueTick((BytePtr)player_state, delta_ticks);
            frontcleanupmultiinstruments_step_1((BytePtr)player_state, delta_ticks);
            char_data = jfgDmGetCharData((s32)player_state->player_id, (s32)player_state->char_id);

            if (((video_mode & 1) == 0) && (numberOfPlayers == 2U)) {
                frontGet2PlayerSplit();
            }

            fontUseFont(2);
            fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, 0xFF);
            camStandardOrtho(jfgMenu7GfxCursor(), jfgMenu7MtxCursor());
            texDPInit(jfgMenu7GfxCursor());

            front_slots[0].def_idx = (s16)((s32)char_data->weapon_idx_70 + 0xA);
            if ((player_state->flags_540 & JFG_DM_ALARM_FLAG_MASK) != 0U) {
                low_health_alarm = 1;
            }

            instGetPos(1, (s32)player_state->player_id, &pos_x, &pos_y);
            front_slots[0].pos.x = (f32)pos_x;
            front_slots[0].pos.y = (f32)pos_y;
            frontDrawObj(JFG_DM_OBJ_WEAPON_ICON);

            frontPrintNum(
                (s32)char_data->ammo_counts_14[char_data->weapon_idx_70],
                pos_x + 0xC,
                pos_y - 9,
                9,
                3,
                (s32)0xFFFF00FFU,
                (s32)0xFFFF0080U
            );
            instDrawHealth(player_obj, (s32)(player_obj->mesh->hp_06 >> 8), 0xC, delta_ticks);

            if (((u32)multiGameType & JFG_DM_MODE_MASK) == JFG_DM_MODE_SURVIVOR) {
                instGetPos(0, (s32)player_state->player_id, &pos_x, &pos_y);
                frontPrintNum(
                    (s32)slot->lives_13,
                    pos_x + 5,
                    pos_y + 3,
                    9,
                    1,
                    (s32)0xFFFF00FFU,
                    (s32)0xFFFF0080U
                );
            }

            jfgDmStep3(player_obj, player_objs, delta_ticks);

            if ((((s32)multiFinished > 0) && ((s32)multiFinished < JFG_DM_FINISH_CUTOFF))
                || (slot->finished_15 != 0U)) {
                u16 fade = (u16)(fade_arr[player_idx] + (delta_ticks * 2));
                s32 inv_fade;
                u32 flash_rgba;
                s32 lim_left = 0;
                s32 lim_top = 0;
                s32 lim_right = 0;
                s32 lim_bottom = 0;
                s32 center_x;
                s32 center_y;
                u16 tile_alpha;
                BytePtr *rank_tile;
                s32 rank_text;

                if ((u32)fade >= 0x100U) {
                    fade = JFG_DM_FADE_MAX;
                }
                fade_arr[player_idx] = fade;

                inv_fade = (s32)JFG_DM_FADE_MAX - (s32)fade;
                flash_rgba = ((u32)inv_fade << 24)
                    | ((u32)inv_fade << 16)
                    | ((u32)inv_fade << 8)
                    | jfgDmPlaceFlashRgb(slot->place_14);
                jfgDmFlashScreen(jfgMenu7GfxCursor(), player_idx, (s32)flash_rgba);

                frontPlayerScreenLimits(player_idx, &lim_left, &lim_top, &lim_right, &lim_bottom);
                center_x = ((lim_left + lim_right) >> 1) + 0xA;
                center_y = ((lim_top + lim_bottom) >> 1) - 0xD;

                rank_text = jfgDmPlaceTextWord(slot->place_14);
                fontUseFont(2);
                fontColour(0, 0, 0, (s8)0xFF, (s32)fade);
                jfgMenu7PrintXYWord(jfgMenu7GfxCursor(), (s16)center_x, (s16)center_y, rank_text, 0xC);
                fontColour(0, (s8)0xFF, (s8)0x80, (s8)0xFF, (s32)fade);
                jfgMenu7PrintXYWord(jfgMenu7GfxCursor(), center_x - 1, center_y - 1, rank_text, 0xC);

                tile_alpha = (fade == JFG_DM_FADE_MAX) ? JFG_DM_TILE_ALPHA_CAP : fade;
                rank_tile = jfgDmPlaceTile(slot->place_14);
                rcpTileWriteX(
                    jfgMenu7GfxCursor(),
                    rank_tile,
                    (f32)(center_x - 0x14),
                    (f32)(center_y + 7),
                    1.5f,
                    1.5f,
                    (s32)tile_alpha,
                    1
                );
                rcpTileWriteX(
                    jfgMenu7GfxCursor(),
                    rank_tile,
                    (f32)(center_x - 0x13),
                    (f32)(center_y + 6),
                    1.5f,
                    1.5f,
                    (s32)((u32)tile_alpha | 0xFF8000U),
                    1
                );
            }
        }
    }

    if (low_health_alarm != 0) {
        if (gMod061_frontcleanupmultiinstrum_bss_9 != 0) {
            jfgDmSndStop(gMod061_frontcleanupmultiinstrum_bss_9);
        }
        amSndPlay(JFG_DM_SFX_LOW_HEALTH, &gMod061_frontcleanupmultiinstrum_bss_9);
    }

    switch ((JfgDmFinishState)multiFinished) {
    case JFG_DM_FINISH_FADE_IN: {
        s32 done_count = 0;

        for (player_idx = 0; player_idx < player_count; player_idx++) {
            if (fade_arr[player_idx] >= JFG_DM_FADE_MAX) {
                done_count += 1;
            }
        }
        if (done_count == player_count) {
            multiFinished = JFG_DM_FINISH_WAIT_INPUT;
            mainSetPauseMode(2);
        }
        break;
    }
    case JFG_DM_FINISH_WAIT_INPUT:
        for (player_idx = 0; (player_idx < player_count) && (multiFinished == JFG_DM_FINISH_WAIT_INPUT); player_idx++) {
            if (((u32)joy_pressed[player_idx] & JFG_DM_BTN_SKIP) != 0U) {
                s32 init_mode;

                mainChangeCameras(1);
                switch ((u32)multiGameType & JFG_DM_MODE_MASK) {
                case JFG_DM_MODE_TIMED:
                    init_mode = 0x13;
                    break;
                case JFG_DM_MODE_SPECIAL:
                    init_mode = 0x12;
                    break;
                default:
                    init_mode = 0x14;
                    break;
                }
                mainFrontInit(init_mode, 0, 0);
                multiFinished = JFG_DM_FINISH_EXITING;
            }
        }
        break;
    default:
        break;
    }

    camSetMode(saved_cam_mode);
    camSetNo(saved_cam_no);

    for (player_idx = 0; player_idx < player_count; player_idx++) {
        JfgDmPlayerObj *player_obj = jfgDmPlayerObjAt(player_objs, player_idx);

        if (player_obj != NULL) {
            JfgDmPlayerState *player_state = player_obj->state;
            u8 weapon_mode = player_state->weapon_mode_568;

            if ((weapon_mode == JFG_DM_WEAPON_MODE_5) || (weapon_mode == JFG_DM_WEAPON_MODE_11)) {
                frontPlayerTarget(jfgDmObjAsS16Ptr(player_obj), player_state, delta_ticks);
            }
        }
    }

    if (multiFinished == 3U) {
        camSetMode(0);
        camSetNo(0);
        camSetScissor(jfgMenu7GfxCursor());
        camSetMode(saved_cam_mode);
        camSetNo(saved_cam_no);
    }
}
