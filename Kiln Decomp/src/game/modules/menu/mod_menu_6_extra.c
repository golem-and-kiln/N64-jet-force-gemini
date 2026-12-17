/* Jet Force Gemini multiplayer total score bar screen, tilt list getter, and character badge renderer. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b10.h"

void frontmultistatsbargettiltlist_step_5(s32 delta) {
    JfgMultiStatsSpriteInst sprite;
    JfgMultiStatsPlayer **ordered = jfgMenuOrderedPlayers();
    s16 *title_ids = jfgMod040PageTitleIds();
    u16 *bar_counts = jfgMod040BarCounts();
    const u32 *bar_colors = jfgMod040BarGroupColors();
    char num_buf[16];
    s32 is_transitioning;
    s32 played_crown_sfx;
    s32 player_count;
    s32 row_y;
    s32 rank_idx;
    s32 player_idx;

    title_ids[(s32)jfgMod040GetCurrentPage()] = JFG_STATS_TITLE_DEFAULT;

    sprite.rot_x = 0;
    sprite.rot_y = 0;
    sprite.rot_z = 0;
    sprite.pos.z = 0.0f;
    sprite.scale = 0.75f;

    is_transitioning = jfgMod040UpdateSlideTransition(delta, TRUE);
    played_crown_sfx = 0;

    player_count = (s32)numberOfPlayers;
    if ((player_count > 0) &&
        ((s32)bar_counts[0] < (s32)ordered[0]->total_score) &&
        (jfgMod040GetPanelX(0) == JFG_STATS_PANEL_REST_X) &&
        (jfgMod040GetPanelX(1) == JFG_STATS_PANEL_REST_X)) {
        s16 timer = (s16)(jfgMod040GetBarAnimTimer() - delta);

        jfgMod040SetBarAnimTimer(timer);
        if (timer < 0) {
            s32 idx;

            jfgMod040SetBarAnimTimer((s16)(timer + JFG_STATS_BAR_STEP_INTERVAL_FAST));
            for (idx = 0; idx < player_count; idx += 1) {
                u16 target_score = ordered[idx]->total_score;

                if ((s32)bar_counts[idx] < (s32)target_score) {
                    u16 next_count = (u16)(bar_counts[idx] + 1U);

                    bar_counts[idx] = next_count;
                    if ((s32)next_count >= JFG_STATS_CROWN_THRESHOLD) {
                        played_crown_sfx = 1;
                        bar_counts[idx] = target_score;
                    }
                }
            }
            amSndPlay(JFG_STATS_SFX_BAR_TICK, NULL);
        }
        if (played_crown_sfx != 0) {
            amSndPlay(JFG_STATS_SFX_CROWN, NULL);
        }
    }

    jfgMenuTexDPInit();
    jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETPRIMCOLOR, JFG_STATS_DL_PRIM_WHITE);
    fontUseFont(2);

    row_y = JFG_STATS_ROW_START_Y;
    rank_idx = 0;

    for (player_idx = 0; player_idx < player_count; player_idx += 1) {
        JfgMultiStatsPlayer *player = ordered[player_idx];
        s32 player_id = (s32)player->player_id;
        s32 coord_x = (s32)jfgMod040GetPanelX(player_idx) + 0x1E;
        s32 coord_y = row_y;
        s32 total_score = (s32)player->total_score;
        s32 num_groups;
        s32 remaining_ticks;
        s32 group_idx;

        instScreenToSpriteCoord(&coord_x, &coord_y);
        sprite.pos.x = (f32)coord_x;
        sprite.pos.y = (f32)coord_y;
        sprite.sprite_param = (f32)rank_idx;
        sprite.scale = 0.75f;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_RANK_ICONS));

        coord_x += 0x1E;
        sprite.pos.x = (f32)coord_x;
        sprite.sprite_param = (f32)player->player_id;
        jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_CHAR_ICONS));

        instSpriteToScreenCoord(&coord_x, &coord_y);
        coord_x += 0x0F;
        jfgMenuFormatS32(num_buf, &gMod040_frontmultistatsbargettil_data_13, (s32)bar_counts[player_idx]);
        jfgMenuPrintXYStr(coord_x, row_y, num_buf, 0);

        num_groups = total_score / 4;
        if ((total_score % 4) != 0) {
            num_groups += 1;
        }
        if (num_groups > JFG_STATS_MAX_BAR_GROUPS) {
            num_groups = JFG_STATS_MAX_BAR_GROUPS;
            coord_x += 0x23;
        }

        remaining_ticks = (s32)bar_counts[player_idx];
        coord_x += (num_groups * 9) + 0x15;
        coord_y = row_y + JFG_STATS_BAR_TICK_Y_OFFSET;
        instScreenToSpriteCoord(&coord_x, &coord_y);

        sprite.pos.x = (f32)coord_x;
        sprite.pos.y = (f32)coord_y;
        sprite.scale = 1.0f;

        for (group_idx = num_groups; group_idx > 0; group_idx -= 1) {
            s32 slot_in_group;

            jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETPRIMCOLOR, bar_colors[group_idx]);
            sprite.sprite_param = 0.0f;
            sprite.pos.y = (f32)coord_y;

            for (slot_in_group = 0; (slot_in_group < 4) && (remaining_ticks > 0); slot_in_group += 1) {
                if ((slot_in_group == 3) || (remaining_ticks == 1)) {
                    sprite.sprite_param = 1.0f;
                }
                jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_BAR_TICK));
                sprite.pos.y += 4.0f;
                remaining_ticks -= 1;
            }

            sprite.pos.x -= 9.0f;
        }

        if ((s32)bar_counts[player_idx] >= JFG_STATS_CROWN_THRESHOLD) {
            sprite.pos.y -= 10.0f;
            sprite.pos.x -= 4.0f;
            sprite.scale = gMod040_frontmultistatsbargettil_data_14;
            jfgMenuDraw2DSprite(&sprite, jfgMenuFrontendPtrWord(JFG_STATS_FE_PTR_CROWN_ICON));
        }

        if (is_transitioning == 0) {
            if ((joyGetPressed(player_id) & JFG_STATS_BTN_NEXT) != 0U) {
                jfgMod040SetNextPage(JFG_STATS_PAGE_5);
            }
            if ((joyGetPressed(player_id) & JFG_STATS_BTN_BACK) != 0U) {
                jfgMod040SetNextPage(JFG_STATS_PAGE_3);
            }
        }

        if ((player_idx + 1) < player_count) {
            if (player->total_score != ordered[player_idx + 1]->total_score) {
                rank_idx = player_idx + 1;
            }
        }

        row_y += JFG_STATS_ROW_STEP_Y;
    }
}

s32 frontMultiStatsBarGetTiltList(void) {
    return jfgMenuAddrAsS32(&gMod040_frontmultistatsbargettil_bss_8);
}

void frontDrawCharBadge(s32 badge_slot_mode, s32 tex_anim_frame) {
    JfgMultiStatsFrontSlot *slots = jfgMenuCurrentSlots();
    JfgBadgeVertex *vtx_start;
    s32 slot_idx;
    JfgBadgeObj *badge_obj;
    JfgBadgeSubState *sub_state;
    f32 pal_scale;
    s32 draw_overlay;

    vtx_start = jfgBadgeAllocVertices(0);
    slot_idx = (badge_slot_mode == 0) ? JFG_BADGE_SLOT_PRIMARY : JFG_BADGE_SLOT_SECONDARY;
    badge_obj = jfgBadgeGetFrontendObj((s32)slots[slot_idx].def_idx);
    sub_state = badge_obj->sub_states[(s32)badge_obj->tex_frame];

    if ((viGetVideoMode() & JFG_BADGE_PAL_VIDEO_BIT) != 0) {
        pal_scale = gMod041_frontcharbadge_data_13;
    } else {
        pal_scale = 1.0f;
    }

    if (sub_state->frame_delta != 0) {
        jfgBadgeGenAnimAndLight(badge_obj, sub_state, pal_scale);
    }

    draw_overlay = (badge_obj->anim_frame < gMod041_frontcharbadge_data_14) ? 1 : 0;

    if (draw_overlay != 0) {
        const JfgBadgeQuadBox *box = sub_state->quad_box;
        s16 x_left = (s16)(s32)box->top_left.x;
        s16 x_right = (s16)(s32)box->top_right.x;
        s16 y_top = (s16)(s32)box->top_left.y;
        s16 y_bottom = (s16)(s32)box->bottom_left.y;
        s16 z_left = (s16)(s32)box->top_left.z;
        s16 z_right = (s16)(s32)box->top_right.z;
        s16 mid_x = (s16)(s32)(((box->top_right.x - box->top_left.x) / 2.0f) + box->top_left.x);
        s16 mid_y = (s16)(s32)(((box->bottom_left.y - box->top_left.y) / 2.0f) + box->top_left.y);
        s16 mid_z = (s16)(s32)(((box->top_right.z - box->top_left.z) / 2.0f) + box->top_left.z);
        JfgBadgeVertex *vtx = jfgBadgeAllocVertices(JFG_BADGE_VTX_COUNT);
        u32 vtx_seg_addr;
        u32 vtx_cmd_word0;
        s32 i;

        vtx[0].x = x_left;
        vtx[0].y = y_top;
        vtx[0].z = z_left;

        vtx[1].x = mid_x;
        vtx[1].y = y_top;
        vtx[1].z = mid_z;

        vtx[2].x = x_right;
        vtx[2].y = (s16)(s32)box->top_right.y;
        vtx[2].z = z_right;

        vtx[3].x = x_left;
        vtx[3].y = mid_y;
        vtx[3].z = z_left;

        vtx[4].x = mid_x;
        vtx[4].y = mid_y;
        vtx[4].z = mid_z;

        vtx[5].x = x_right;
        vtx[5].y = mid_y;
        vtx[5].z = z_right;

        vtx[6].x = x_left;
        vtx[6].y = y_bottom;
        vtx[6].z = z_left;

        vtx[7].x = mid_x;
        vtx[7].y = y_bottom;
        vtx[7].z = mid_z;

        vtx[8].x = (s16)(s32)box->bottom_right.x;
        vtx[8].y = (s16)(s32)box->bottom_right.y;
        vtx[8].z = (s16)(s32)box->bottom_right.z;

        for (i = 0; i < JFG_BADGE_VTX_COUNT; i += 1) {
            vtx[i].rgba[0] = 0xFFU;
            vtx[i].rgba[1] = 0xFFU;
            vtx[i].rgba[2] = 0xFFU;
            vtx[i].rgba[3] = 0xFFU;
        }

        vtx_seg_addr = jfgMenuKseg0ToSeg0(vtx_start);
        vtx_cmd_word0 = JFG_STATS_DL_CMD_VTX_BASE |
                        ((((vtx_seg_addr & JFG_STATS_DL_VTX_ALIGN_MASK) | JFG_STATS_DL_VTX_LEN_FLAG) & 0xFFU) << 16);
        jfgMenuEmitGfxCmd(vtx_cmd_word0, vtx_seg_addr);

        if (badge_slot_mode == 0) {
            s32 tex_base_idx = (s32)jfgBadgeLookupTexBase(badge_obj->tex_frame);

            for (i = 0; i < JFG_BADGE_QUAD_COUNT; i += 1) {
                jfgMenuTexDPTextureX(jfgMenuFrontendPtrOpaque(tex_base_idx + i), 0, tex_anim_frame << 8);
                jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_TRI_BATCH, jfgMenuKseg0ToSeg0(jfgBadgeTriBatchChunk(i)));
            }
        } else {
            OpaquePtr tex_ptr = jfgMenuFrontendPtrOpaque((s32)slots[JFG_BADGE_SLOT_SECONDARY].def_idx - 3);

            for (i = 0; i < JFG_BADGE_QUAD_COUNT; i += 1) {
                jfgMenuTexDPTextureX(tex_ptr, 0, i << 16);
                jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_TRI_BATCH, jfgMenuKseg0ToSeg0(jfgBadgeTriBatchChunk(i)));
            }
        }

        jfgMenuTexDPInit();
    }

    if (badge_slot_mode == 0) {
        frontDrawObj(JFG_BADGE_SLOT_PRIMARY);
    } else {
        frontDrawObj(JFG_BADGE_SLOT_SECONDARY);
    }

    if (draw_overlay != 0) {
        u32 vtx_seg_addr = jfgMenuKseg0ToSeg0(vtx_start);
        u32 vtx_cmd_word0 = JFG_STATS_DL_CMD_VTX_BASE |
                            ((((vtx_seg_addr & JFG_STATS_DL_VTX_ALIGN_MASK) | JFG_STATS_DL_VTX_LEN_FLAG) & 0xFFU) << 16);
        s32 alpha_val = (s32)jfgBadgeGetGlowAlpha();

        jfgMenuTexDPTextureX(NULL, 0, 0);
        jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETOTHERMODE_H, 0U);
        jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETCOMBINE_HI, JFG_STATS_DL_CMD_SETCOMBINE_LO);
        jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETOTHERMODE_L_HI, JFG_STATS_DL_CMD_SETOTHERMODE_L_LO);
        jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETENVCOLOR, (u32)((alpha_val >> 2) & 0xFF));
        jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_SETPRIMCOLOR, (u32)(alpha_val & 0xFF) | JFG_STATS_DL_PRIM_GLOW_ALPHA_HI);
        jfgMenuEmitGfxCmd(vtx_cmd_word0, vtx_seg_addr);
        jfgMenuEmitGfxCmd(JFG_STATS_DL_CMD_TRI_BATCH, jfgMenuDataWordAddr(&gMod041_frontcharbadge_data_2));
        jfgMenuTexDPInit();
    }
}
