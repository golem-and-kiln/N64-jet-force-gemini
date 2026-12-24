/* Sidekick robot mission HUD, 3D trophy/border display, mission setup, and objective tracking. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b01.h"

void sidekickpadfree_step_3(BytePtr *gfx_cursor, s32 mtx_cursor_addr, s32 frame_delta) {
    JfgRobotAnimInst *border_inst = jfgAiGetRobotBorderInst();
    JfgRobotModelData *border_model;
    JfgRobotModelTransform model_xform;
    s32 win_x0 = 0;
    s32 win_y0 = 0;
    s32 win_x1 = 0;
    s32 win_y1 = 0;
    s32 vi_w = 0;
    s32 vi_h = 0;
    f32 saved_fov;
    f32 scale_ratio;

    if (border_inst == NULL) {
        return;
    }
    border_model = border_inst->model;
    if (border_model == NULL) {
        return;
    }

    saved_fov = camGetFOV();
    viGetCurrentSize(&vi_w, &vi_h);
    mainGameWindowSize(&win_x0, &win_y0, &win_x1, &win_y1);

    scale_ratio = (f32)((win_x1 - win_x0) - 0x90) / (f32)(vi_w - 0x90);
    model_xform.rot_x = (s16)(-0x8000);
    model_xform.rot_y = 0;
    model_xform.rot_z = 0;
    model_xform.pad_06 = 0;
    model_xform.scale = (gMod022_sidekickpadfree_data_25 * scale_ratio) + 1.0f;
    model_xform.pos.x = 360.0f * scale_ratio;
    model_xform.pos.y = -240.0f * scale_ratio;
    model_xform.pos.z = -520.0f;

    camSetNo(0);
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(45.0f, 1);
    camSetView(gfx_cursor, NULL);
    camResetView(gfx_cursor);
    jfgAiCamStandardPersp(gfx_cursor, mtx_cursor_addr);
    rcpClearZBuffer(gfx_cursor, vi_w, vi_h, win_x0, win_y0, win_x1, win_y1);

    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_SETPRIMCOLOR, JFG_ROBOT_COLOR_WHITE);
    jfgAiPushModelMtx(gfx_cursor, mtx_cursor_addr, &model_xform, 1.0f, 0.0f);

    jfgAiEmitGfxCmd(
        gfx_cursor,
        JFG_ROBOT_DL_CMD_MOVEMEM |
            ((border_inst->seg0_bufs[border_inst->cur_buf_idx] + JFG_ROBOT_KSEG0_WRAP_BASE) &
             JFG_ROBOT_SEG0_ADDR_MASK),
        border_inst->seg0_base_04 + JFG_ROBOT_KSEG0_WRAP_BASE
    );
    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_TEX_SETUP, jfgAiPtrWord(&NullTextureOffsets));
    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_DL, border_model->dl_primary + JFG_ROBOT_KSEG0_WRAP_BASE);

    if ((s8)gMod022_sidekickpadfree_data_7 >= 0) {
        JfgRobotTrophyObj *trophy = jfgAiGetTrophyObj();

        if (trophy != NULL) {
            JfgRobotAnimInst *trophy_inst = trophy->subobj_list[0];
            JfgRobotModelData *trophy_model = trophy_inst->model;
            s8 rank = (s8)gMod022_sidekickpadfree_data_7;
            s32 pass_count = 1;
            s32 pass;

            trophy->prev_rot_x_32 = trophy->cur_rot_x_32;
            trophy->cur_rot_x_32 = (s32)trophy->rot_x;

            if (rank == JFG_ROBOT_RANK_TEN) {
                f32 max_scale = gMod022_sidekickpadfree_data_26;
                f32 delta_f = (f32)frame_delta;

                trophy->scale += delta_f * gMod022_sidekickpadfree_data_27;
                if (trophy->scale > max_scale) {
                    trophy->scale = max_scale;
                }
                objAnimDframe(trophy, 0.01f, delta_f);
                trophy->pos.x = -80.0f;
                trophy->pos.y = 10.0f;
                trophy->pos.z = -106.0f;
                jfgAiGenAnimMatrices(trophy_inst, trophy_model, trophy);
            } else if (rank == JFG_ROBOT_RANK_EIGHT) {
                f32 max_scale = gMod022_sidekickpadfree_data_28;

                trophy->scale += (f32)frame_delta * gMod022_sidekickpadfree_data_29;
                if (trophy->scale > max_scale) {
                    trophy->scale = max_scale;
                }
                model_xform.scale = trophy->scale;
                model_xform.pos.x = -168.0f;
                model_xform.pos.y = 102.0f;
                model_xform.pos.z = -500.0f;
            } else if (rank == JFG_ROBOT_RANK_SEVEN) {
                f32 max_scale = gMod022_sidekickpadfree_data_30;
                f32 delta_f = (f32)frame_delta;

                trophy->scale += delta_f * gMod022_sidekickpadfree_data_31;
                if (trophy->scale > max_scale) {
                    trophy->scale = max_scale;
                }
                objAnimDframe(trophy, 0.01f, delta_f);
                trophy->pos.x = -132.0f;
                trophy->pos.y = 34.0f;
                trophy->pos.z = -350.0f;
                jfgAiGenAnimMatrices(trophy_inst, trophy_model, trophy);
            } else if (rank == JFG_ROBOT_RANK_SIX || rank == JFG_ROBOT_RANK_NINE) {
                f32 max_scale = gMod022_sidekickpadfree_data_32;

                trophy->scale += (f32)frame_delta * gMod022_sidekickpadfree_data_33;
                if (trophy->scale > max_scale) {
                    trophy->scale = max_scale;
                }
                model_xform.scale = trophy->scale;
                model_xform.pos.x = -42.0f;
                model_xform.pos.y = 6.0f;
                model_xform.pos.z = 88.0f;
            } else {
                trophy->scale += (f32)frame_delta * gMod022_sidekickpadfree_data_34;
                if (trophy->scale > 1.25f) {
                    trophy->scale = 1.25f;
                }
                model_xform.scale = trophy->scale;
                model_xform.pos.x = -168.0f;
                model_xform.pos.y = 102.0f;
                model_xform.pos.z = -500.0f;
            }

            lightObject(trophy, trophy_inst, trophy->light_data, NULL);

            if (rank == JFG_ROBOT_RANK_GHOST) {
                pass_count = 3;
                trophy->rot_x = (s16)(trophy->rot_x + (frame_delta << 9));
            } else {
                trophy->rot_x = (s16)(trophy->rot_x + (frame_delta << 8));
            }

            jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_RDPPIPESYNC, 0U);
            jfgAiEmitGfxCmd(
                gfx_cursor,
                JFG_ROBOT_DL_CMD_MOVEMEM |
                    ((trophy_inst->seg0_bufs[trophy_inst->cur_buf_idx] + JFG_ROBOT_KSEG0_WRAP_BASE) &
                     JFG_ROBOT_SEG0_ADDR_MASK),
                trophy_inst->seg0_base_04 + JFG_ROBOT_KSEG0_WRAP_BASE
            );

            for (pass = pass_count - 1; pass >= 0; pass--) {
                u32 dl_offset;
                u32 prim_color;

                if (pass == 2) {
                    dl_offset = trophy_model->dl_ghost;
                    model_xform.rot_x = (s16)trophy->prev_rot_x_32;
                    prim_color = JFG_ROBOT_COLOR_GHOST_A;
                } else if (pass == 1) {
                    dl_offset = trophy_model->dl_ghost;
                    model_xform.rot_x = (s16)trophy->cur_rot_x_32;
                    prim_color = JFG_ROBOT_COLOR_GHOST_B;
                } else {
                    dl_offset = trophy_model->dl_primary;
                    model_xform.rot_x = trophy->rot_x;
                    prim_color = JFG_ROBOT_COLOR_WHITE;
                }

                jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_SETPRIMCOLOR, prim_color);
                if (trophy_model->skip_mtx_flag == 0) {
                    jfgAiPushModelMtx(gfx_cursor, mtx_cursor_addr, &model_xform, 1.0f, 0.0f);
                }
                jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_DL, dl_offset + JFG_ROBOT_KSEG0_WRAP_BASE);
            }
        }
    }

    jfgAiEmitGfxCmd(gfx_cursor, JFG_ROBOT_DL_CMD_ENDDL, 0U);
    camRestoreModelMtx(gfx_cursor);
    texDPInit(gfx_cursor);
    camSetFOV(saved_fov, 1);
}

void robotDisplay(BytePtr *gfx_cursor, s32 mtx_cursor_addr, s32 frame_delta) {
    s16 fade_dir = gMod022_sidekickpadfree_data_14;
    s16 alpha = jfgAiGetPanelAlpha();
    const JfgRobotMissionDef *mission;
    u8 bonus_flags;
    u8 page_mode;
    s32 bonus_bit_start;
    s8 rank;
    char count_buf[44];
    char timer_buf[24];

    if (fade_dir < 0) {
        alpha = (s16)(alpha - (frame_delta * JFG_ROBOT_FADE_STEP));
        if (alpha < 0) {
            alpha = 0;
        }
        jfgAiSetPanelAlpha(alpha);
    } else if (fade_dir > 0) {
        alpha = (s16)(alpha + (frame_delta * JFG_ROBOT_FADE_STEP));
        if (alpha >= 0x100) {
            alpha = JFG_ROBOT_FADE_ALPHA_DONE;
        }
        jfgAiSetPanelAlpha(alpha);
    }

    if (alpha == 0) {
        return;
    }

    fontBackground(0, 0, 0, 0);
    sidekickpadfree_step_2(gfx_cursor, frame_delta);

    if (gMod022_sidekickpadfree_data_17 > 0) {
        const s16 *btn_labels = jfgAiGetButtonLabelIds();
        s32 btn_count = (s32)gMod022_sidekickpadfree_data_17;
        s32 btn_base = (s32)gMod022_sidekickpadfree_data_16;
        s32 y = 0x5C - (btn_count * 10);
        s32 btn_idx;

        fontUseFont(JFG_ROBOT_UI_FONT_ID);
        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, (s32)alpha);

        for (btn_idx = 0; btn_idx < btn_count; btn_idx++) {
            BytePtr tile_ptr = jfgAiGetRobotButtonTile(btn_idx + (s32)gMod022_sidekickpadfree_data_18);

            rcpTileWrite(gfx_cursor, &tile_ptr, 0xC8, y, 0xFFU, 0xFFU, 0xFFU, (u8)alpha);
            jfgAiPrintXY(gfx_cursor, 0xD4, y, front_text[btn_labels[btn_base + btn_idx]], JFG_ROBOT_UI_ALIGN_BUTTON);
            y += 0x14;
        }
    }

    mission = jfgAiGetCurrentMission();
    bonus_flags = gMod022_sidekickpadfree_data_11;
    bonus_bit_start = 1 << mission->primary_count;
    page_mode = (u8)gMod022_sidekickpadfree_data_15;
    if (bonus_flags != 0U) {
        page_mode = ((s32)bonus_flags < bonus_bit_start) ? JFG_ROBOT_PAGE_PRIMARY : JFG_ROBOT_PAGE_BONUS;
    }

    if (page_mode == JFG_ROBOT_PAGE_SUMMARY) {
        fontUseFont(JFG_ROBOT_UI_FONT_ID);
        fontColour((s8)0xFF, (s8)0xFF, 0x20, (s8)0xFF, (s32)alpha);
        jfgAiPrintXY(gfx_cursor, 0xA0, 0x9E, front_text[JFG_ROBOT_TEXT_COLLECTED_IDX], JFG_ROBOT_UI_ALIGN_CENTER);
        jfgAiPrintXY(gfx_cursor, 0xA0, 0xB7, front_text[JFG_ROBOT_TEXT_DESTROYED_IDX], JFG_ROBOT_UI_ALIGN_CENTER);

        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, (s32)alpha);
        jfgAiFormatInt(count_buf, jfgAiGetStr(&gMod022_sidekickpadfree_data_22), (s32)robotCollected);
        jfgAiPrintXY(gfx_cursor, 0xA0, 0xA8, (s32)(intptr_t)count_buf, JFG_ROBOT_UI_ALIGN_CENTER);
        jfgAiFormatInt(count_buf, jfgAiGetStr(&gMod022_sidekickpadfree_data_23), (s32)robotDestroyed);
        jfgAiPrintXY(gfx_cursor, 0xA0, 0xC1, (s32)(intptr_t)count_buf, JFG_ROBOT_UI_ALIGN_CENTER);
    } else {
        const JfgRobotObjectiveDef *obj_list;
        s32 header_text_idx;
        u8 obj_count;
        s32 bit_mask;
        s32 y;

        if (page_mode == JFG_ROBOT_PAGE_PRIMARY) {
            header_text_idx = JFG_ROBOT_TEXT_PRIMARY_IDX;
            obj_count = mission->primary_count;
            obj_list = mission->primary_objs;
            bit_mask = 1;
        } else {
            header_text_idx = JFG_ROBOT_TEXT_BONUS_IDX;
            obj_count = mission->bonus_count;
            obj_list = mission->bonus_objs;
            bit_mask = bonus_bit_start;
        }

        fontUseFont(JFG_ROBOT_UI_FONT_ID);
        fontColour((s8)0xFF, (s8)0xFF, 0x20, (s8)0xFF, (s32)alpha);
        jfgAiPrintXY(gfx_cursor, 0xA0, 0x9E, front_text[header_text_idx], JFG_ROBOT_UI_ALIGN_CENTER);

        y = 0xAA;
        if (obj_count == 0U) {
            fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, (s32)alpha);
            jfgAiPrintXY(gfx_cursor, 0xA0, 0xAA, front_text[JFG_ROBOT_TEXT_NONE_IDX], JFG_ROBOT_UI_ALIGN_CENTER);
        } else {
            u8 obj_idx;

            for (obj_idx = 0; obj_idx < obj_count; obj_idx++) {
                if (((u32)gMod022_sidekickpadfree_data_11 & (u32)bit_mask) != 0U) {
                    fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, (s32)alpha);
                } else if (((u32)gMod022_sidekickpadfree_data_10 & (u32)bit_mask) != 0U) {
                    fontColour(0x40, (s8)0xFF, 0, (s8)0xFF, (s32)alpha);
                } else {
                    fontColour((s8)0xFF, 0x40, 0, (s8)0xFF, (s32)alpha);
                }

                jfgAiPrintXY(
                    gfx_cursor,
                    0xA0,
                    y,
                    front_text[sRobotObjectiveTextIds[obj_list[obj_idx].text_idx]],
                    JFG_ROBOT_UI_ALIGN_CENTER
                );
                y += 0x0A;
                bit_mask <<= 1;
            }
        }
    }

    rank = (s8)gMod022_sidekickpadfree_data_7;
    if (rank >= 0) {
        const s16 *rank_labels = jfgAiGetRankLabelIds();
        s16 rank_text_id = rank_labels[rank];
        s32 y = (rank == 0) ? 0x54 : 0x7A;

        fontUseFont(JFG_ROBOT_UI_FONT_ID);
        fontColour(0, 0, 0, (s8)0xFF, (s32)alpha);
        jfgAiPrintXY(gfx_cursor, 0x61, y + 1, front_text[rank_text_id], JFG_ROBOT_UI_ALIGN_RANK);

        fontColour(
            (s8)sRobotRankColorR[rank],
            (s8)sRobotRankColorG[rank],
            (s8)sRobotRankColorB[rank],
            (s8)0xFF,
            (s32)alpha
        );
        jfgAiPrintXY(gfx_cursor, 0x60, y, front_text[rank_text_id], JFG_ROBOT_UI_ALIGN_RANK);
    }

    sidekickpadfree_step_3(gfx_cursor, mtx_cursor_addr, frame_delta);

    fontUseFont(JFG_ROBOT_UI_FONT_ID);
    fontColour(0, 0, 0x40, (s8)0xFF, (s32)alpha);
    jfgAiPrintXY(
        gfx_cursor,
        0xA0,
        0x1A,
        front_text[sRobotMissionTitleIds[gMod022_sidekickpadfree_data_5]],
        JFG_ROBOT_UI_ALIGN_CENTER
    );
    fontColour(0, 0, 0x40, (s8)0xFF, (s32)alpha);
    jfgAiPrintXY(gfx_cursor, 0xA0, 0x86, front_text[JFG_ROBOT_TEXT_OBJECTIVES_IDX], JFG_ROBOT_UI_ALIGN_CENTER);

    if (robotMission != 0U) {
        const s32 *divisors = jfgAiGetTimerDivisors();
        s32 centiseconds = (robotTime * 100) / 60;
        s32 out_pos = 0;
        s32 div_idx = 0;

        for (;;) {
            s32 divisor = divisors[div_idx++];

            if (divisor == -1) {
                timer_buf[out_pos++] = ':';
            } else if (divisor == -2) {
                timer_buf[out_pos++] = '.';
            } else if (divisor > 0) {
                timer_buf[out_pos++] = (char)((centiseconds / divisor) + '0');
                centiseconds %= divisor;
            } else {
                break;
            }
        }
        timer_buf[out_pos] = '\0';

        fontUseFont(JFG_ROBOT_UI_FONT_ID);
        fontColour(0, 0, 0, (s8)0xFF, (s32)alpha);
        jfgAiPrintXY(gfx_cursor, 0x62, 0x2C, (s32)(intptr_t)timer_buf, JFG_ROBOT_UI_ALIGN_CENTER);
        fontColour((s8)0xE0, (s8)0xE0, (s8)0xFF, (s8)0xFF, (s32)alpha);
        jfgAiPrintXY(gfx_cursor, 0x60, 0x2A, (s32)(intptr_t)timer_buf, JFG_ROBOT_UI_ALIGN_CENTER);
    }
}

void sidekickpadfree_step_4(s32 mission_id) {
    s32 obj_idx = 0;
    s32 obj_count = 0;
    Wave7ModsAiJfgSidekickPadObj **obj_list;

    robotCollected = 0U;
    robotDestroyed = 0U;
    robotFlags = 0U;
    robotTime = 0;
    gMod022_sidekickpadfree_data_10 = 0;
    gMod022_sidekickpadfree_data_11 = 0U;
    gMod022_sidekickpadfree_data_15 = 0;
    gMod022_sidekickpadfree_data_5 = mission_id;
    gMod022_sidekickpadfree_data_6 = jfgAiGetMissionOpaque(mission_id);
    gMod022_sidekickpadfree_data_7 = JFG_ROBOT_RANK_NONE;

    obj_list = jfgAiGetObjList(&obj_idx, &obj_count);
    while (obj_idx < obj_count) {
        Wave7ModsAiJfgSidekickPadObj *obj = obj_list[obj_idx++];

        if (obj->obj_type == JFG_ROBOT_OBJ_TARGET) {
            if (obj->setup_ptr != NULL) {
                robottargetInit(obj, obj->setup_ptr);
            }
        } else if (obj->obj_type == JFG_ROBOT_OBJ_COLLECTABLE) {
            if (obj->setup_ptr != NULL) {
                robotcollectableInit(obj, obj->setup_ptr);
            }
        } else if (obj->obj_type == JFG_ROBOT_OBJ_ANIM_SWITCH) {
            if (obj->setup_ptr != NULL) {
                animswitchInit(obj, obj->setup_ptr);
            }
        } else if (obj->obj_type == JFG_ROBOT_OBJ_GLASS && obj->runtime_state_88 <= 0) {
            if (obj->setup_ptr != NULL) {
                glassInit(obj, obj->setup_ptr);
                obj->flags_06 = (s16)(obj->flags_06 & ~JFG_ROBOT_FLAG_GLASS_HIDDEN);
            }
        }
    }
}

void sidekickpadfree_step_5(OpaquePtr player_state_raw) {
    Wave7ModsAiJfgSidekickPlayerState *player_state = player_state_raw;
    JfgSidekickRobotState *robot_state = player_state->partner_obj->state;

    robotMission = 1U;
    player_state->robot_mode = JFG_ROBOT_MODE_ACTIVE;
    robot_state->timer_1E = 6;
    robot_state->time_limit_1C = jfgAiGetCurrentMission()->time_limit_param;
    sidekickpadfree_step_6(robot_state);
}

void sidekickpadfree_step_6(OpaquePtr robot_state_raw) {
    JfgSidekickRobotState *robot_state = robot_state_raw;
    s32 obj_idx = 0;
    s32 obj_count = 0;
    Wave7ModsAiJfgSidekickPadObj **obj_list = jfgAiGetObjList(&obj_idx, &obj_count);

    while (obj_idx < obj_count) {
        Wave7ModsAiJfgSidekickPadObj *obj = obj_list[obj_idx++];

        if (obj->obj_type == JFG_ROBOT_OBJ_START_NODE && jfgAiNodeState(obj)->node_id == 0) {
            robot_state->pos = obj->pos;
            robot_state->rot_x = (s16)(obj->rot_x + 0x8000);
            robot_state->rot_z = 0;
            robot_state->rot_y = (s16)(-obj->rot_y);
        }
    }
    robot_state->robot_state_90 = 0;
}

void robotFinished(OpaquePtr player_state_raw) {
    Wave7ModsAiJfgSidekickPlayerState *player_state = player_state_raw;

    player_state->robot_mode = JFG_ROBOT_MODE_FINISHED;
    gMod022_sidekickpadfree_data_11 = 0U;
}

void sidekickpadfree_step_7(OpaquePtr player_state_raw) {
    Wave7ModsAiJfgSidekickPlayerState *player_state = player_state_raw;

    robotMission = 0U;
    player_state->robot_mode = JFG_ROBOT_MODE_EXIT;
    player_state->partner_obj->state->robot_state_90 = 0;
}

s32 robotUpdateObjectives(s32 flag_bit, s32 update_kind) {
    const JfgRobotMissionDef *mission;
    u32 bit_mask = 1U;
    u8 obj_count;
    const JfgRobotObjectiveDef *obj_list;
    s32 pass;

    switch (update_kind) {
    case JFG_ROBOT_UPDATE_COLLECTED:
        robotCollected++;
        break;
    case JFG_ROBOT_UPDATE_DESTROYED:
        robotDestroyed++;
        break;
    default:
        break;
    }

    if (flag_bit >= 0) {
        robotFlags = (u16)(robotFlags | (u16)(1U << flag_bit));
    }

    gMod022_sidekickpadfree_data_10 = 0;
    mission = jfgAiGetCurrentMission();

    for (pass = 0; pass < 2; pass++) {
        u8 obj_idx;

        if (pass == 0) {
            obj_count = mission->primary_count;
            obj_list = mission->primary_objs;
        } else {
            obj_count = mission->bonus_count;
            obj_list = mission->bonus_objs;
        }

        for (obj_idx = 0; obj_idx < obj_count; obj_idx++) {
            switch (obj_list[obj_idx].kind) {
            case JFG_ROBOT_OBJ_KIND_COLLECTED:
                if ((s32)robotCollected >= (s32)obj_list[obj_idx].target) {
                    gMod022_sidekickpadfree_data_10 |= (s32)bit_mask;
                }
                break;
            case JFG_ROBOT_OBJ_KIND_DESTROYED:
                if ((s32)robotDestroyed >= (s32)obj_list[obj_idx].target) {
                    gMod022_sidekickpadfree_data_10 |= (s32)bit_mask;
                }
                break;
            default:
                if ((robotFlags & obj_list[obj_idx].target) == obj_list[obj_idx].target) {
                    gMod022_sidekickpadfree_data_10 |= (s32)bit_mask;
                }
                break;
            }
            bit_mask <<= 1;
        }
    }

    return 0;
}
