/* Single-player HUD instruments, targeting/sidekick display region, and weapon wheel tick. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b04.h"

OpaquePtr frontdisplayregion_step_2(OpaquePtr target_obj_raw, s32 is_view_mode) {
    JfgHudActorObj *target_obj = target_obj_raw;
    JfgHudTargetState *target_state = target_obj->state;
    s16 offset_x = (s16)(s32)target_state->reticle_x;
    s16 offset_y = (s16)(s32)target_state->reticle_y;
    u32 screen_w = 0U;
    u32 screen_h = 0U;
    s16 center_x;
    s16 center_y;
    const JfgHudLine *corner_lines = jfgHudReticleCornerLines();
    s32 quadrant;
    s32 i;

    jfgHudViGetCurrentSize(&screen_w, &screen_h);
    center_x = (s16)((s32)(screen_w >> 1) + (s32)offset_x);
    center_y = (s16)((s32)(screen_h >> 1) - (s32)offset_y);

    for (quadrant = 0; quadrant < 4; quadrant++) {
        for (i = 0; i < 2; i++) {
            s16 x0 = ((quadrant & 1) != 0)
                ? (s16)(center_x - corner_lines[i].x0)
                : (s16)(center_x + corner_lines[i].x0);
            s16 x1 = ((quadrant & 1) != 0)
                ? (s16)(center_x - corner_lines[i].x1)
                : (s16)(center_x + corner_lines[i].x1);
            s16 y0 = ((quadrant & 2) != 0)
                ? (s16)(center_y - corner_lines[i].y0)
                : (s16)(center_y + corner_lines[i].y0);
            s16 y1 = ((quadrant & 2) != 0)
                ? (s16)(center_y - corner_lines[i].y1)
                : (s16)(center_y + corner_lines[i].y1);

            fxDrawLine(x0, y0, x1, y1, corner_lines[i].color);
        }
    }

    if (is_view_mode != 0) {
        const JfgHudLine *frame_lines = jfgHudViewFrameLines();
        const JfgHudLine *view_corners = jfgHudViewCornerLines();
        JfgHudObjSlot *view_slot = &jfgHudCurrentObjects()[JFG_HUD_VIEW_OBJ_SLOT];
        s32 conv_x = 0x110;
        s32 conv_y = 0xC0;
        s16 tick_x = 0x34;
        s16 heading_x;
        s16 ammo;
        s32 blink;

        for (i = 0; i < 0x1A; i++) {
            fxDrawLine(
                frame_lines[i].x0,
                frame_lines[i].y0,
                frame_lines[i].x1,
                frame_lines[i].y1,
                frame_lines[i].color
            );
        }

        viConvertXY(&conv_x, &conv_y);
        for (i = 0; i < 0x16; i++) {
            fxDrawLine(
                (s16)(view_corners[i].x0 + (s16)conv_x),
                (s16)(view_corners[i].y0 + (s16)conv_y),
                (s16)(view_corners[i].x1 + (s16)conv_x),
                (s16)(view_corners[i].y1 + (s16)conv_y),
                view_corners[i].color
            );
        }

        fxDrawLine(0x34, 0x1E, 0x10C, 0x1E, 0U);
        for (i = 0; i < 0x25; i++) {
            s16 tick_top = 0x1C;
            if ((i == 0) || (i == 0x12) || (i == 0x24)) {
                tick_top = 0x18;
            } else if ((i == 9) || (i == 0x1B)) {
                tick_top = 0x1A;
            }
            fxDrawLine(tick_x, tick_top, tick_x, 0x1D, 0U);
            tick_x = (s16)(tick_x + 6);
        }

        fxTinyPrint(0x2D, 0x11, jfgHudCompassLabelLeft());
        fxTinyPrint(0x9F, 0x11, jfgHudCompassLabelCenter());
        fxTinyPrint(0x108, 0x11, jfgHudCompassLabelRight());

        heading_x = (s16)(0xA0 - (((s32)target_obj->rot.x * 0x6C) >> 15));
        fxDrawLine(heading_x, 0x1F, heading_x, 0x24, 0U);

        view_slot->pos.x = 114.0f;
        view_slot->pos.y = -72.0f;
        view_slot->rot_z = (s16)(-(target_obj->rot.z * 2));
        frB = 0U;
        frR = 0U;
        objtrans = 0xA0;
        frontDrawObj(JFG_HUD_VIEW_OBJ_SLOT);
        frB = 0xFFU;
        frR = 0xFFU;
        objtrans = 0xFF;

        ammo = target_state->ammo_counter;
        blink = ((ammo < 100) && ((ammo & 4) != 0)) ? 1 : 0;
        return jfgHudS32AsOpaque(fxDrawDigitalNumber(0x20, 0xC0, ammo, 4, blink));
    } else {
        u32 vtx_seg0 = jfgHudSeg0FromWord(frontvtx);
        u32 vtx_cmd = JFG_HUD_DL_VTX_TARGET_RETICLE | ((((vtx_seg0 & 6U) | 0x60U) & 0xFFU) << 16);
        const JfgHudOffsetPair *offsets = jfgHudReticleOffsets();
        JfgHudVtx10 *verts;
        s32 color_r = 0x40;
        s32 color_g = 0xFF;
        s32 color_b = 0x20;
        s32 color_a = 0x80;

        texDPInit(jfgHudGlobalGfxCursor());
        jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, 0xFFFFFFFFU);
        texDPTextureX(jfgHudGlobalGfxCursor(), NULL, 0x15, 0);
        jfgHudEmitGfxCmd(vtx_cmd, vtx_seg0);
        jfgHudEmitGfxCmd(JFG_HUD_DL_TRI2_RETICLE, jfgHudAddrWord(&gMod014_frontdisplayregion_data_28));
        jfgHudEmitGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);

        if (target_state->lock_target != NULL) {
            s32 base_r, base_g, base_b, base_a;
            s32 delta_r, delta_g, delta_b, delta_a;
            s32 interp_q16;

            if (target_state->flash_timer != 0) {
                base_r = 0xFF;
                base_g = 0x20;
                base_b = 0x10;
                base_a = 0xC0;
                delta_r = -0xBF;
                delta_g = 0xDF;
                delta_b = 0x10;
                delta_a = -0x40;
                interp_q16 = ((s32)target_state->flash_timer << 16) / 20;
            } else {
                base_r = 0x40;
                base_g = 0xFF;
                base_b = 0x20;
                base_a = 0x80;
                delta_r = 0xBF;
                delta_g = -0xDF;
                delta_b = -0x10;
                delta_a = 0x40;
                interp_q16 = ((s32)target_state->anim_timer << 16) / 90;
            }
            color_r = ((delta_r * interp_q16) >> 16) + base_r;
            color_g = ((delta_g * interp_q16) >> 16) + base_g;
            color_b = ((delta_b * interp_q16) >> 16) + base_b;
            color_a = ((delta_a * interp_q16) >> 16) + base_a;
        }

        verts = jfgHudAllocVtx10(0x0C);
        for (i = 0; i < 0x0C; i++) {
            verts[i].x = (s16)((s32)offsets[i].dx + (s32)offset_x);
            verts[i].y = (s16)((s32)offsets[i].dy + (s32)offset_y);
            verts[i].z = 0;
            verts[i].r = (u8)color_r;
            verts[i].g = (u8)color_g;
            verts[i].b = (u8)color_b;
            verts[i].a = (u8)color_a;
        }

        if ((target_state->flags_94 & 0x40000000U) != 0U) {
            const JfgHudLine *wing_lines = jfgHudReticleWingLines();
            for (i = 0; i < 5; i++) {
                u8 color = wing_lines[i].color;
                s16 mirror_adj = ((color & 0x0FU) == 0x0DU) ? -1 : 0;

                fxDrawLine(
                    (s16)(center_x + wing_lines[i].x0),
                    (s16)(center_y + wing_lines[i].y0),
                    (s16)(center_x + wing_lines[i].x1),
                    (s16)(center_y + wing_lines[i].y1),
                    color
                );
                fxDrawLine(
                    (s16)((center_x - wing_lines[i].x0) + mirror_adj),
                    (s16)(center_y + wing_lines[i].y0),
                    (s16)((center_x - wing_lines[i].x1) + mirror_adj),
                    (s16)(center_y + wing_lines[i].y1),
                    color
                );
            }
        }

        if ((target_state->lock_target != NULL) && (target_state->lock_active != 0)) {
            JfgHudActorObj *lock_obj = target_state->lock_target;
            Vec3f world_pt;
            f32 screen_x = 0.0f;
            f32 screen_y = 0.0f;

            world_pt.x = (f32)lock_obj->mesh->box_min_x * lock_obj->scale;
            world_pt.y = (f32)lock_obj->mesh->box_min_y * lock_obj->scale;
            world_pt.z = (f32)lock_obj->mesh->box_min_z * lock_obj->scale;
            pointListRPYTransform(1, &lock_obj->rot, &world_pt, &world_pt);
            world_pt.x += lock_obj->pos.x;
            world_pt.y += lock_obj->pos.y;
            world_pt.z += lock_obj->pos.z;

            if (camProjectPoint(world_pt.x, world_pt.y, world_pt.z, &screen_x, &screen_y, 1U) != 0) {
                const JfgHudLockBoxSeg *segs = jfgHudLockBoxSegs();
                s32 base_x = (s32)screen_x;
                s32 base_y = (s32)screen_y;
                s32 box_scale = JFG_HUD_LOCK_BOX_BASE_SCALE - (s32)target_state->lock_timer;

                for (i = 0; i < JFG_HUD_LOCK_BOX_SEG_COUNT; i++) {
                    fxDrawLine(
                        (s16)(((s32)segs[i].x0 * box_scale) + base_x),
                        (s16)(((s32)segs[i].y0 * box_scale) + base_y),
                        (s16)(((s32)segs[i].x1 * box_scale) + base_x),
                        (s16)(((s32)segs[i].y1 * box_scale) + base_y),
                        JFG_HUD_LOCK_BOX_LINE_COLOR
                    );
                }
            }
        }
    }

    return NULL;
}

void frontSingleInstruments(s16 *player_obj_raw, s32 delta_ticks) {
    OpaquePtr player_opaque = player_obj_raw;
    JfgHudActorObj *player_obj = player_opaque;
    JfgHudPlayerState *player_state;
    JfgHudActorObj *cam_target_obj;
    JfgHudCharState *char_state;
    u8 weapon_mode;
    u8 sidekick_mode;

    if (gMod014_frontdisplayregion_bss_3 != 0) {
        frontdisplayregion_step_10(delta_ticks);
        return;
    }

    if (player_obj == NULL) {
        return;
    }
    if (mainGetPauseMode() != 0) {
        return;
    }
    if ((hideinstruments != 0) || (gameInWindow != 0) || (arcadeScreen != NULL)) {
        return;
    }

    player_state = player_obj->state;
    weapon_mode = player_state->weapon_mode_568;
    if ((weapon_mode == JFG_HUD_PLAYER_MODE_AIM_5)
        || (weapon_mode == JFG_HUD_PLAYER_MODE_AIM_11)
        || (player_state->aim_override_fc != 0)) {
        frontPlayerTarget(player_obj_raw, player_state, delta_ticks);
    }

    camStandardOrtho(jfgHudGlobalGfxCursor(), jfgHudGlobalMtxCursor());

    cam_target_obj = player_state->cam_target_obj;
    if (cam_target_obj != NULL) {
        sidekick_mode = player_state->sidekick_mode_10d;
        if (sidekick_mode == 1U) {
            frontdisplayregion_step_2(cam_target_obj, 1);
        } else {
            JfgHudTargetState *cam_target_state = cam_target_obj->state;
            if ((cam_target_state->flags_94 >> 31) != 0U) {
                frontdisplayregion_step_2(cam_target_obj, (s32)(sidekick_mode & 1U));
            }
        }
    }

    if ((player_state->sidekick_mode_10d == 0U) && (player_state->fade_block_1F9 == 0U)) {
        s16 *fade_alpha = jfgHudFadeAlphaPtr();
        s32 health_val;

        if (player_state->weapon_mode_568 != JFG_HUD_PLAYER_MODE_AIM_5) {
            frontdisplayregion_step_1(player_obj_raw, player_state, delta_ticks);
        }
        frontdisplayregion_step_4(delta_ticks);
        frontdisplayregion_step_9(delta_ticks);

        if (player_state->bear_bar_timer_592 > 0) {
            player_state->bear_bar_timer_592 = (s16)(player_state->bear_bar_timer_592 - (s16)delta_ticks);
            *fade_alpha = (s16)(*fade_alpha + (s16)(delta_ticks * 2));
            if (*fade_alpha >= 0x100) {
                *fade_alpha = 0xFF;
            }
        }

        if (*fade_alpha > 0) {
            Mtx44 ortho_mtx;
            u32 vtx_addr = jfgHudAddrWord(&gMod014_frontdisplayregion_data_12);
            u32 vtx_cmd = JFG_HUD_DL_VTX_BEAR_BAR | ((((vtx_addr & 6U) | 0xC0U) & 0xFFU) << 16);
            s32 label_x = -0x32;
            s32 label_y = -0x50;
            s32 fuel_pct;

            if (player_state->bear_bar_timer_592 <= 0) {
                *fade_alpha = (s16)(*fade_alpha - (s16)(delta_ticks * 2));
                if (*fade_alpha < 0) {
                    *fade_alpha = 0;
                }
            }

            texDPInit(jfgHudGlobalGfxCursor());
            camCopyOrthoMatrix(&ortho_mtx);
            matrixTranslate(-50.0f, -80.0f, 0.0f, &ortho_mtx);
            mathMtxF2L(&ortho_mtx, jfgHudWordAsOpaque(frontmtx));
            jfgHudEmitGfxCmd(JFG_HUD_DL_OP_MTX, jfgHudSeg0FromWord(frontmtx));
            frontmtx += 0x40U;

            texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudS32AsOpaque(gMainExtData_191), 0, 0);
            jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, ((u32)(*fade_alpha) & 0xFFU) | ~0xFFU);
            jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, 0xFFU);
            jfgHudEmitGfxCmd(vtx_cmd, vtx_addr);
            jfgHudEmitGfxCmd(JFG_HUD_DL_TRI2_BEAR_BAR_A, jfgHudAddrWord(&gMod014_frontdisplayregion_data_13));

            texDPTextureX(jfgHudGlobalGfxCursor(), jfgHudS32AsOpaque(gMainExtData_192), 0, 0);
            jfgHudEmitGfxCmd(JFG_HUD_DL_TRI2_BEAR_BAR_B, jfgHudAddrWord(&gMod014_frontdisplayregion_data_14));

            texDPInit(jfgHudGlobalGfxCursor());
            texDPTextureX(jfgHudGlobalGfxCursor(), NULL, 4, 0);
            jfgHudEmitGfxCmd(
                JFG_HUD_DL_OP_SETPRIMCOLOR,
                ((u32)(((*fade_alpha) * 0x60) >> 8) & 0xFFU) | 0x283200U
            );
            jfgHudEmitGfxCmd(JFG_HUD_DL_TRI2_BEAR_BG, jfgHudAddrWord(&gMod014_frontdisplayregion_data_15));
            jfgHudEmitGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);
            texDPInit(jfgHudGlobalGfxCursor());

            frontdisplayregion_step_12(
                (s32)player_state->fuel_58c,
                JFG_HUD_BEAR_FUEL_MAX,
                -0x2D,
                -0x56,
                0x42,
                -0x5C,
                (s32)(*fade_alpha)
            );
            camStandardOrtho(jfgHudGlobalGfxCursor(), jfgHudGlobalMtxCursor());
            fontUseFont(2);
            fontColour(0, (s8)0xFF, (s8)0xFF, (s8)0xFF, (s32)(*fade_alpha));

            instSpriteToScreenCoord(&label_x, &label_y);
            label_x += 5;
            label_y -= 0x0A;
            jfgHudFontPrintXY(jfgHudGlobalGfxCursor(), label_x, label_y, front_text[JFG_HUD_FRONT_TEXT_BEAR_IDX]);

            fuel_pct = (s32)(((f32)player_state->fuel_58c * 100.0f) / 3600.0f);
            fxDrawDigitalNumber(label_x + 0x80, label_y + 9, (s16)fuel_pct, 3, (fuel_pct < 0x0A) ? 1 : 0);
        }

        sprSetTextureFilter(0);
        char_state = mainGetGameCharacter((s32)player_state->player_id, (s32)player_state->char_slot);
        health_val = (s32)(player_obj->mesh->anim_param >> 8);
        instDrawHealth(player_obj_raw, health_val, (s32)char_state->max_health, delta_ticks);
        sprSetTextureFilter(1);

        instMsgQueueTick(player_obj->state, delta_ticks);
        frontdisplayregion_step_7(delta_ticks);
    }
}

void frontdisplayregion_step_3(void) {
    gMod014_frontdisplayregion_bss_5 = 0;
    gMod014_frontdisplayregion_bss_1 = 0;
    hideinstruments = 0;
}

void frontdisplayregion_step_4(s32 delta_ticks) {
    s32 player_count = 0;
    JfgHudActorObj **player_list = jfgHudGetPlayerList(&player_count);
    JfgHudPlayerState *player_state;
    JfgHudCharState *char_state;

    if (player_count <= 0) {
        return;
    }

    player_state = player_list[0]->state;
    char_state = mainGetGameCharacter((s32)player_state->player_id, (s32)player_state->char_slot);

    if ((player_state->flags_540 & 0x10U) != 0U) {
        gMainExtData_228 -= JFG_HUD_WHEEL_STEP_PX;
        gMainExtData_237 = (s16)objTvTimes(JFG_HUD_WHEEL_HOLD_FRAMES);
        if (gMod014_frontdisplayregion_bss_1 != 0) {
            jfgHudSndStop(gMod014_frontdisplayregion_bss_1);
        }
        amSndPlay(JFG_HUD_SND_WEAPON_CYCLE, &gMod014_frontdisplayregion_bss_1);
    }

    if ((player_state->flags_540 & 0x20U) != 0U) {
        gMainExtData_228 += JFG_HUD_WHEEL_STEP_PX;
        gMainExtData_237 = (s16)objTvTimes(JFG_HUD_WHEEL_HOLD_FRAMES);
        if (gMod014_frontdisplayregion_bss_1 != 0) {
            jfgHudSndStop(gMod014_frontdisplayregion_bss_1);
        }
        amSndPlay(JFG_HUD_SND_WEAPON_CYCLE, &gMod014_frontdisplayregion_bss_1);
    }

    gMainExtData_228 *= JFG_HUD_WHEEL_DAMP;
    if (gMainExtData_237 != 0) {
        f32 wheel_y = gMainExtData_235;
        if (wheel_y > JFG_HUD_WHEEL_MIN_Y) {
            wheel_y -= (f32)(delta_ticks * JFG_HUD_WHEEL_SLIDE_SPEED);
        }
        gMainExtData_235 = wheel_y;
        if (wheel_y < JFG_HUD_WHEEL_MIN_Y) {
            gMainExtData_235 = JFG_HUD_WHEEL_MIN_Y;
        }
        gMainExtData_237 = (s16)(gMainExtData_237 - (s16)delta_ticks);
        if (gMainExtData_237 < 0) {
            gMainExtData_237 = 0;
        }
    } else if (gMainExtData_235 < JFG_HUD_WHEEL_MAX_Y) {
        f32 wheel_y = gMainExtData_235 + (f32)(delta_ticks * JFG_HUD_WHEEL_SLIDE_SPEED);
        gMainExtData_235 = wheel_y;
        if (wheel_y > JFG_HUD_WHEEL_MAX_Y) {
            gMainExtData_235 = JFG_HUD_WHEEL_MAX_Y;
        }
    }

    gMod014_frontdisplayregion_bss_5 = (s32)char_state->active_weapon;
}
