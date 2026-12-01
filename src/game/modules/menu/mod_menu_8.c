/* Multiplayer scoreboard sorting, instrument message bar rendering, and radar blip updates. */

#include <stdio.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b17.h"

void sortByKills(void) {
    JfgMenuMultiPlayer *players = jfgMenuMultiPlayers();
    JfgMenuMultiPlayer **ordered = jfgMenuOrderedPlayers();
    s32 player_count = (s32)numberOfPlayers;
    JfgMenuMultiPlayer *prev_player;
    s32 sorted;
    s32 rank;
    s32 i;

    for (i = 0; i < player_count; i++) {
        ordered[i] = &players[i];
    }

    if (player_count > 1) {
        do {
            sorted = 1;
            for (i = player_count - 2; i >= 0; i--) {
                JfgMenuMultiPlayer *cur = ordered[i];
                JfgMenuMultiPlayer *next = ordered[i + 1];
                u16 cur_suicides = cur->kills_against[cur->player_index];
                u16 next_suicides = next->kills_against[next->player_index];

                if ((cur->score < next->score) ||
                    ((cur->score == next->score) && (next_suicides < cur_suicides))) {
                    ordered[i] = next;
                    ordered[i + 1] = cur;
                    sorted = 0;
                }
            }
        } while (sorted == 0);
    }

    prev_player = NULL;
    rank = 0;
    for (i = 0; i < (s32)numberOfPlayers; ) {
        JfgMenuMultiPlayer *cur = ordered[i];
        u16 cur_suicides = cur->kills_against[cur->player_index];

        i += 1;
        if ((prev_player == NULL) ||
            (cur->score != prev_player->score) ||
            (cur_suicides != prev_player->kills_against[prev_player->player_index])) {
            rank = i;
        }
        cur->rank = (u8)rank;
        prev_player = cur;
    }
}

void sortPlayers(s32 sort_mode) {
    JfgMenuMultiPlayer *players = jfgMenuMultiPlayers();
    JfgMenuMultiPlayer **ordered = jfgMenuOrderedPlayers();
    s32 player_count = (s32)numberOfPlayers;
    s32 pair_limit;
    s32 sorted;
    s32 i;

    for (i = 0; i < player_count; i++) {
        ordered[i] = &players[i];
    }

    pair_limit = player_count - 1;
    do {
        sorted = 1;
        for (i = 0; i < pair_limit; i++) {
            JfgMenuMultiPlayer *cur = ordered[i];
            JfgMenuMultiPlayer *next = ordered[i + 1];
            s32 should_swap = 0;

            switch (sort_mode) {
            case JFG_MULTI_SORT_BY_SCORE:
                if (cur->score < next->score) {
                    should_swap = 1;
                }
                break;
            case JFG_MULTI_SORT_BY_TIME_ASC:
                if (cur->time_score < next->time_score) {
                    should_swap = 1;
                }
                break;
            case JFG_MULTI_SORT_BY_TIME_DESC:
                if (next->time_score < cur->time_score) {
                    should_swap = 1;
                }
                break;
            case JFG_MULTI_SORT_BY_POINTS:
                if (cur->gold_points < next->gold_points) {
                    should_swap = 1;
                }
                break;
            case JFG_MULTI_SORT_BY_RANK:
                if (next->rank < cur->rank) {
                    should_swap = 1;
                }
                break;
            default:
                break;
            }

            if (should_swap != 0) {
                ordered[i] = next;
                ordered[i + 1] = cur;
                sorted = 0;
            }
        }
    } while (sorted == 0);
}

void frontcleanupmultiinstruments_step_1(BytePtr player_state_raw, s32 scroll_speed) {
    const JfgMenuMultiPlayerState *player_state = jfgMenuPlayerStateFromBytes(player_state_raw);
    const JfgMenuMultiPlayer *players = jfgMenuMultiPlayers();
    s8 *bar_y = jfgMenuInstBarY();
    s16 *bar_width = jfgMenuInstBarWidth();
    s32 player_idx = (s32)player_state->player_idx;
    JfgMenuInstMsgQueue *queue = &jfgMenuInstMsgQueues()[player_idx];
    Mtx44 ortho_mtx;
    JfgMenuInstSpriteObj sprite_obj;
    s32 bar_center_x = 0;
    s32 bar_center_y = 0;
    s32 use_quadrant_layout = 0;
    s32 width;
    s32 win_x0;
    s32 win_y0;
    s32 win_x1;
    s32 win_y1;
    s16 scroll_x;
    s32 text_x;
    char *msg_buf;

    if ((queue->timer == 0) && ((s32)bar_y[player_idx] == JFG_MULTI_INST_BAR_HIDDEN_Y)) {
        return;
    }

    camCopyOrthoMatrix(&ortho_mtx);

    switch ((s32)numberOfCameras) {
    case 2:
        if (((viGetVideoMode() & 1) == 0) && (frontGet2PlayerSplit() == 0U)) {
            bar_center_x = 0;
            if (player_idx == 0) {
                bar_center_y = (s32)bar_y[player_idx] + JFG_MULTI_INST_BAR_Y_OFFSET;
            } else {
                bar_center_y = (s32)bar_y[player_idx] - JFG_MULTI_INST_BAR_Y_OFFSET;
            }
        } else {
            use_quadrant_layout = 1;
        }
        break;
    case 3:
    case 4:
        use_quadrant_layout = 1;
        break;
    default:
        break;
    }

    if (use_quadrant_layout != 0) {
        if ((player_idx == 0) || (player_idx == 2)) {
            bar_center_x = JFG_MULTI_INST_QUAD_X_LEFT;
        } else {
            bar_center_x = JFG_MULTI_INST_QUAD_X_RIGHT;
        }
        if ((player_idx == 0) || (player_idx == 1)) {
            bar_center_y = (s32)bar_y[player_idx] + JFG_MULTI_INST_BAR_Y_OFFSET;
        } else {
            bar_center_y = (s32)bar_y[player_idx] - JFG_MULTI_INST_BAR_Y_OFFSET;
        }
    }

    msg_buf = queue->text_buf;
    if (queue->current_msg != JFG_MULTI_INST_MSG_NONE) {
        if (queue->current_msg == JFG_MULTI_INST_MSG_SCORE) {
            sprintf(
                msg_buf,
                jfgMenuConstStr(&gMod061_frontcleanupmultiinstrum_data_21),
                jfgMenuFrontTextStr(JFG_MULTI_INST_TEXT_SCORE_IDX),
                (s32)players[player_idx].score
            );
        } else {
            sprintf(
                msg_buf,
                jfgMenuConstStr(&gMod061_frontcleanupmultiinstrum_data_22),
                jfgMenuFrontTextStr((s32)queue->current_msg)
            );
        }
    }

    camSetMode((s32)numberOfCameras - 1);
    camSetNo(player_idx);
    camSetScissor(jfgMenuFrontGfxCursor());
    camStandardOrtho(jfgMenuFrontGfxCursor(), jfgMenuFrontMtxCursor());

    width = (s32)bar_width[player_idx];
    if (width >= JFG_MULTI_INST_BAR_MIN_WIDTH) {
        JfgMenuInstVtx *vtx = jfgMenuFrontVtxStream();
        u32 vtx_seg0 = frontvtx + JFG_MULTI_KSEG0_WRAP_BASE;
        s32 half_w = width >> 1;
        s16 top_y = (s16)(bar_center_y + 6);
        s16 bot_y = (s16)(bar_center_y - 7);
        s32 vtx_idx;

        jfgMenuEmitGfxCmd(
            ((((vtx_seg0 & JFG_MULTI_DL_VTX_MODE_MASK) | JFG_MULTI_DL_VTX_BASE_FLAGS) & 0xFFU) << 16) |
                JFG_MULTI_DL_OP_VTX_BAR_BASE,
            vtx_seg0
        );

        vtx[0].x = (s16)(bar_center_x - half_w);
        vtx[0].y = top_y;
        vtx[1].x = (s16)(bar_center_x + half_w);
        vtx[1].y = top_y;
        vtx[2].x = (s16)(bar_center_x - half_w);
        vtx[2].y = bot_y;
        vtx[3].x = (s16)(bar_center_x + half_w);
        vtx[3].y = bot_y;

        for (vtx_idx = 0; vtx_idx < JFG_MULTI_DL_VTX_BAR_COUNT; vtx_idx++) {
            vtx[vtx_idx].z = 0;
            vtx[vtx_idx].r = 0xFFU;
            vtx[vtx_idx].g = 0xFFU;
            vtx[vtx_idx].b = 0xFFU;
            vtx[vtx_idx].a = 0xFFU;
        }
        frontvtx += (u32)(JFG_MULTI_DL_VTX_BAR_COUNT * sizeof(JfgMenuInstVtx));

        texDPTextureX(jfgMenuFrontGfxCursor(), NULL, 0, 0);
        jfgMenuEmitGfxCmd(JFG_MULTI_DL_OP_RDPPIPESYNC, 0U);
        jfgMenuEmitGfxCmd(JFG_MULTI_DL_OP_SETENVCOLOR, JFG_MULTI_COLOR_SHADOW_ENV);
        jfgMenuEmitGfxCmd(JFG_MULTI_DL_OP_SETPRIMCOLOR, JFG_MULTI_COLOR_SHADOW_PRIM);
        jfgMenuEmitGfxCmd(
            JFG_MULTI_DL_CMD_VTX_SHADOW,
            jfgMenuDataAddr(&gMod061_frontcleanupmultiinstrum_data_11)
        );
        jfgMenuEmitGfxCmd(
            JFG_MULTI_DL_CMD_TRI_SHADOW,
            jfgMenuDataAddr(&gMod061_frontcleanupmultiinstrum_data_1)
        );
        width = (s32)bar_width[player_idx];
    }

    sprite_obj.rot_x = 0;
    sprite_obj.rot_y = 0;
    sprite_obj.rot_z = 0;
    sprite_obj.scale = JFG_MULTI_INST_SPRITE_SCALE;
    sprite_obj.pos.x = (f32)((width >> 1) + bar_center_x + 2);
    sprite_obj.pos.y = (f32)bar_center_y;
    sprite_obj.pos.z = 0.0f;
    sprite_obj.sprite_param = 0.0f;

    texDPInit(jfgMenuFrontGfxCursor());
    jfgMenuEmitGfxCmd(JFG_MULTI_DL_OP_SETPRIMCOLOR, JFG_MULTI_COLOR_WHITE);
    camDo2DSprite(
        jfgMenuFrontGfxCursor(),
        jfgMenuFrontMtxS32Cursor(),
        jfgMenuFrontVtxCursor(),
        &sprite_obj,
        gMainExtData_190,
        0,
        0xFFU
    );

    sprite_obj.rot_x = JFG_MULTI_INST_SPRITE_FLIP_X;
    sprite_obj.pos.x = (f32)((bar_center_x - ((s32)bar_width[player_idx] >> 1)) - 2);
    camDo2DSprite(
        jfgMenuFrontGfxCursor(),
        jfgMenuFrontMtxS32Cursor(),
        jfgMenuFrontVtxCursor(),
        &sprite_obj,
        gMainExtData_190,
        0,
        0xFFU
    );

    width = (s32)bar_width[player_idx];
    win_x0 = bar_center_x - (width >> 1);
    win_x1 = width + win_x0;
    win_y0 = bar_center_y + 5;
    win_y1 = bar_center_y - 6;
    instSpriteToScreenCoord(&win_x0, &win_y0);
    instSpriteToScreenCoord(&win_x1, &win_y1);

    fontWindowUseFont(JFG_MULTI_INST_FONT_WIN_ID, JFG_MULTI_INST_FONT_ID);
    fontWindowFlushStrings(JFG_MULTI_INST_FONT_WIN_ID);
    fontWindowSize(
        JFG_MULTI_INST_FONT_WIN_ID,
        (s16)win_x0,
        (s16)win_y0,
        (s16)win_x1,
        win_y1
    );
    fontWindowColour(JFG_MULTI_INST_FONT_WIN_ID, 0, 0, 0, 0);
    fontWindowFontBackground(JFG_MULTI_INST_FONT_WIN_ID, 0, 0, 0, 0);

    scroll_x = queue->scroll_offset;
    if ((s32)scroll_x < jfgMenuFontStringWidth(msg_buf, JFG_MULTI_INST_FONT_ID, 1)) {
        scroll_x = (s16)((s32)scroll_x + scroll_speed);
        queue->scroll_offset = scroll_x;
    }

    text_x = ((win_x1 - win_x0) - (s32)scroll_x) - 5;
    fontWindowFlushStrings(JFG_MULTI_INST_FONT_WIN_ID);
    fontWindowFontColour(
        JFG_MULTI_INST_FONT_WIN_ID,
        0,
        (s8)0xFF,
        (s8)0xFF,
        0xFF,
        0xFF
    );
    jfgMenuFontWindowAddStringXY(JFG_MULTI_INST_FONT_WIN_ID, text_x, 1, msg_buf, 1, 0);
    fontWindowFontColour(
        JFG_MULTI_INST_FONT_WIN_ID,
        0,
        0,
        (s8)0x80,
        0xFF,
        0xFF
    );
    jfgMenuFontWindowAddStringXY(JFG_MULTI_INST_FONT_WIN_ID, text_x + 1, 2, msg_buf, 1, 0);
    fontWindowDraw(
        jfgMenuFrontGfxCursor(),
        jfgMenuFrontMtxPtrWord(),
        jfgMenuFrontVtxPtrWord(),
        JFG_MULTI_INST_FONT_WIN_ID
    );
    fontWindowFlushStrings(JFG_MULTI_INST_FONT_WIN_ID);

    camSetMode(0);
    camSetNo(0);
    camSetScissor(jfgMenuFrontGfxCursor());
}

void frontcleanupmultiinstruments_step_2(BytePtr *player_objs_raw, s32 delta_frames) {
    JfgMenuMultiPlayerObj **player_objs = jfgMenuPlayerObjsFromBytes(player_objs_raw);
    const JfgMenuMultiCamEntry *cam_list = jfgMenuCamList();
    JfgMenuRadarBlip (*radar_blips)[JFG_MULTI_MAX_PLAYERS] = jfgMenuRadarBlips();
    s16 *sweep_angle_ptr = jfgMenuRadarSweepAnglePtr();
    s16 prev_sweep_s16 = *sweep_angle_ptr;
    s16 cur_sweep_s16 = (s16)((s32)prev_sweep_s16 - (delta_frames << 10));
    s32 sweep_start;
    s32 sweep_end;
    s32 prev_sweep;
    s32 alpha = 0;
    s32 src_idx;

    *sweep_angle_ptr = cur_sweep_s16;
    gMod061_frontcleanupmultiinstrum_data_10 = (s32)prev_sweep_s16;
    cur_sweep_s16 = *sweep_angle_ptr;

    if ((s32)cur_sweep_s16 >= JFG_MULTI_RADAR_SWEEP_WRAP_THRESH) {
        if (gMod061_frontcleanupmultiinstrum_data_10 < JFG_MULTI_RADAR_SWEEP_PREV_THRESH) {
            gMod061_frontcleanupmultiinstrum_data_10 += JFG_MULTI_RADAR_FULL_CIRCLE;
        }
    }

    prev_sweep = gMod061_frontcleanupmultiinstrum_data_10;
    if ((s32)cur_sweep_s16 < 0) {
        sweep_start = -((s32)cur_sweep_s16);
    } else {
        sweep_start = JFG_MULTI_RADAR_FULL_CIRCLE - (s32)cur_sweep_s16;
    }

    if (prev_sweep < 0) {
        sweep_end = -prev_sweep;
    } else {
        sweep_end = JFG_MULTI_RADAR_FULL_CIRCLE - prev_sweep;
    }

    if (sweep_start < sweep_end) {
        sweep_end -= JFG_MULTI_RADAR_FULL_CIRCLE;
    }

    *sweep_angle_ptr = (s16)((s32)cur_sweep_s16 + (delta_frames << 9));

    for (src_idx = 0; src_idx < (s32)numberOfPlayers; src_idx++) {
        const JfgMenuMultiPlayerObj *src_obj = player_objs[src_idx];
        const JfgMenuMultiPlayerState *src_state = src_obj->state;
        s32 src_player_no = (s32)src_state->player_idx;
        s32 dst_idx;

        for (dst_idx = 0; dst_idx < (s32)numberOfPlayers; dst_idx++) {
            const JfgMenuMultiPlayerObj *dst_obj = player_objs[dst_idx];
            const JfgMenuMultiPlayerState *dst_state = dst_obj->state;
            JfgMenuRadarBlip *blip = &radar_blips[src_player_no][dst_idx];
            f32 dx = (dst_obj->pos.x - src_obj->pos.x) / JFG_MULTI_RADAR_POS_SCALE;
            f32 dy = dst_obj->pos.y - src_obj->pos.y;
            f32 dz = (dst_obj->pos.z - src_obj->pos.z) / JFG_MULTI_RADAR_POS_SCALE;
            f32 dist = sqrtf((dx * dx) + (dz * dz));
            f32 dist_scale = dist;
            f32 neg_dz;
            f32 rot_x;
            f32 rot_y;
            s32 cam_angle;
            s32 should_update_pos;
            u8 elev_tier;

            if (dist > JFG_MULTI_RADAR_MAX_DIST) {
                dist_scale = JFG_MULTI_RADAR_MAX_DIST / dist;
                dx *= dist_scale;
                dz *= dist_scale;
            }

            if (dist_scale == 0.0f) {
                blip->rel_x = 0;
                blip->rel_y = 0;
                continue;
            }

            should_update_pos = 0;
            if (dy < -JFG_MULTI_RADAR_ELEV_THRESH) {
                elev_tier = JFG_MULTI_RADAR_ELEV_BELOW;
            } else if (dy > JFG_MULTI_RADAR_ELEV_THRESH) {
                elev_tier = JFG_MULTI_RADAR_ELEV_ABOVE;
            } else {
                elev_tier = JFG_MULTI_RADAR_ELEV_LEVEL;
            }

            neg_dz = -dz;
            cam_angle = JFG_MULTI_RADAR_HALF_CIRCLE - (s32)cam_list[src_player_no].yaw;
            rot_x = (Sinf((u32)cam_angle) * neg_dz) + (dx * Cosf(cam_angle));
            rot_y = (neg_dz * Cosf(cam_angle)) - (Sinf((u32)cam_angle) * dx);

            if (radarMode == JFG_MULTI_RADAR_MODE_ALL) {
                should_update_pos = 1;
                alpha = JFG_MULTI_RADAR_ALPHA_MAX;
            } else if (radarMode == JFG_MULTI_RADAR_MODE_SWEEP) {
                s32 prev_alpha = (s32)blip->alpha;
                s32 blip_angle = Arctanf(rot_x, rot_y);

                if ((sweep_start >= blip_angle) && (blip_angle >= sweep_end)) {
                    alpha = JFG_MULTI_RADAR_ALPHA_MAX;
                    should_update_pos = 1;
                } else {
                    s32 fade_step = delta_frames * 8;

                    if (fade_step < prev_alpha) {
                        alpha = prev_alpha - fade_step;
                    } else {
                        alpha = 0;
                    }
                }
            }

            if (should_update_pos != 0) {
                blip->rel_x = (s8)(s32)rot_x;
                blip->rel_y = (s8)(s32)rot_y;
                blip->elev_tier = elev_tier;
            }

            if ((dst_state->hidden_flag != 0) ||
                (dst_obj->mesh->alpha_06 < JFG_MULTI_RADAR_MIN_MESH_ALPHA)) {
                blip->alpha = 0U;
            } else {
                blip->alpha = (u8)alpha;
            }
        }
    }
}
