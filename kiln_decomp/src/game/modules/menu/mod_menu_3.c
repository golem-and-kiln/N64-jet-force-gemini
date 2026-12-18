/* Menu frame rendering, level transition setup, and player target reticle logic. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b03.h"

void frontMenuFrameDraw(void) {
    f32 prev_fov;
    s32 half_w;
    s32 half_h;
    s32 left_x;
    s32 right_x;
    s32 top_y;
    s32 bottom_y;
    s32 frame_w;
    s16 rot_x;
    s16 rot_opp;
    s32 z_offset_int;

    if (gMod012_frontmenuframetrackdrawi_bss_20 == 0) {
        return;
    }
    if ((gMod012_frontmenuframetrackdrawi_bss_1 & JFG_MENU3_FRAME_VISIBLE_FLAG) == 0) {
        return;
    }

    camSetNo(0);
    prev_fov = camGetFOV();
    camSetFOV(JFG_MENU3_FRAME_PERSP_FOV, 1);
    camSetView(jfgMenu3GlobalGfxSlot(), NULL);
    camResetView(jfgMenu3GlobalGfxSlot());
    camStandardPersp(jfgMenu3GlobalGfxSlot(), jfgMenu3GlobalMtxByteSlot());

    gMod012_frontmenuframetrackdrawi_bss_14 = jfgMenu3U32ToOpaque(frontvtx);
    frontmenuframetrackdrawingon_step_3();

    z_offset_int = (s32)gMod012_frontmenuframetrackdrawi_bss_7;
    half_h = gMod012_frontmenuframetrackdrawi_bss_3 >> 1;
    rot_x = gMod012_frontmenuframetrackdrawi_bss_6;
    rot_opp = (s16)((u32)(s32)rot_x + JFG_MENU3_FRAME_HALF_ROT);

    frontmenuframetrackdrawingon_step_4(z_offset_int, half_h, rot_x, 1);
    frontmenuframetrackdrawingon_step_4(z_offset_int, half_h, rot_opp, 1);
    frontmenuframetrackdrawingon_step_4(z_offset_int, -half_h, rot_x, 0);
    frontmenuframetrackdrawingon_step_4(z_offset_int, -half_h, rot_opp, 0);

    half_w = gMod012_frontmenuframetrackdrawi_bss_2 >> 1;
    half_h = gMod012_frontmenuframetrackdrawi_bss_3 >> 1;
    left_x = -half_w;
    right_x = half_w;
    top_y = -half_h;
    bottom_y = half_h;

    instSpriteToScreenCoord(&left_x, &bottom_y);
    instSpriteToScreenCoord(&right_x, &top_y);

    top_y += 1;
    bottom_y -= 1;
    if (left_x < 0) {
        left_x = 0;
    }
    if (right_x >= JFG_MENU3_SCREEN_W) {
        right_x = JFG_MENU3_SCREEN_W - 1;
    }
    if (bottom_y < 0) {
        bottom_y = 0;
    }
    if (bottom_y >= JFG_MENU3_SCREEN_H) {
        bottom_y = JFG_MENU3_SCREEN_H - 1;
    }

    if (gMod012_frontmenuframetrackdrawi_bss_3 > 0) {
        if (gMod012_frontmenuframetrackdrawi_bss_9 > 0U) {
            texDPTextureX(jfgMenu3GlobalGfxSlot(), NULL, 0, 0);
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_OP_SETENVCOLOR,
                JFG_MENU3_DL_ENV_FRAME_BG | (u32)gMod012_frontmenuframetrackdrawi_bss_9
            );
            jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETPRIMCOLOR, JFG_MENU3_DL_PRIM_FRAME_BG);
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_CMD_LOAD_PAL,
                jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_10)
            );
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_OP_FILLRECT | (((u32)right_x & 0x3FFU) << 14) | (((u32)top_y & 0x3FFU) << 2),
                (((u32)left_x & 0x3FFU) << 14) | (((u32)bottom_y & 0x3FFU) << 2)
            );
        }

        frame_w = gMod012_frontmenuframetrackdrawi_bss_2;
        if (frame_w < JFG_MENU3_FRAME_MAX_ALPHA_W) {
            OpaquePtr tex_raw = gMainExtData_199;
            const JfgMenu3TexHeader *tex = tex_raw;
            u32 alpha = (0xFFU - (u32)((s32)(((u32)frame_w * 0xFFU) / (u32)JFG_MENU3_FRAME_ALPHA_DENOM))) & 0xFFU;
            u32 frame_addr;
            s32 pal_last_idx;
            s32 tex_dsdx;

            bottom_y *= 4;
            left_x *= 4;
            right_x *= 4;
            top_y *= 4;

            jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_RDPPIPESYNC, 0U);
            jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETPRIMCOLOR, JFG_MENU3_DL_COLOR_WHITE_TRANSP | alpha);
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_OP_DL,
                jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_8)
            );
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_CMD_LOAD_PAL,
                jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_9)
            );

            frame_addr = jfgMenu3Kseg0ToSeg0(texFrame(tex_raw, 0));
            jfgMenu3EmitGlobalGfxCmd((u32)tex->data[0], frame_addr);

            pal_last_idx = (s32)tex->pal_count - 1;
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_OP_LOADVTX | (((u32)pal_last_idx & 0xFFU) << 16) | (((u32)(pal_last_idx * 8)) & 0xFFFFU),
                jfgMenu3Kseg0ToSeg0(&tex->data[2])
            );

            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_OP_TEXRECT_FLIP | (((u32)right_x & 0xFFFU) << 12) | ((u32)top_y & 0xFFFU),
                (((u32)left_x & 0xFFFU) << 12) | ((u32)bottom_y & 0xFFFU)
            );
            jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_RDPHALF_1, 0U);
            tex_dsdx = (s32)((JFG_MENU3_FRAME_TEX_SCALE_NUM / (f32)gMod012_frontmenuframetrackdrawi_bss_2) *
                             JFG_MENU3_FRAME_TEX_SCALE_MUL);
            jfgMenu3EmitGlobalGfxCmd(
                JFG_MENU3_DL_OP_RDPHALF_2,
                JFG_MENU3_DL_OP_DSDX_PREFIX | ((u32)tex_dsdx & 0xFFFFU)
            );
        }
    }

    texDPInit(jfgMenu3GlobalGfxSlot());
    camSetFOV(prev_fov, 1);
}

void frontmenuframetrackdrawingon_step_3(void) {
    const Vec3s *src_verts = jfgMenu3FrameVertTable();
    JfgMenu3Vtx *dst_verts = jfgMenu3GetFrontVtxCursor();
    s32 extra_width;
    s32 half_shift;
    s32 idx;
    s32 apply_wide_scale = 0;

    extra_width = gMod012_frontmenuframetrackdrawi_bss_2 - JFG_MENU3_FRAME_HINGE_OFFSET;
    if (extra_width < 0) {
        extra_width = 0;
        half_shift = 0;
    } else {
        half_shift = (gMod012_frontmenuframetrackdrawi_bss_2 >> 1) - JFG_MENU3_FRAME_HINGE_HALF;
    }

    gMod012_frontmenuframetrackdrawi_bss_14 = dst_verts;

    for (idx = 0; idx < JFG_MENU3_FRAME_VTX_COUNT; idx++) {
        if (idx == 10) {
            half_shift -= extra_width;
        } else if (idx == 16) {
            half_shift += extra_width;
        } else if (idx == 19) {
            half_shift -= extra_width;
        }

        dst_verts[idx].x = (s16)(src_verts[idx].x - half_shift);
        dst_verts[idx].y = src_verts[idx].y;
        dst_verts[idx].z = src_verts[idx].z;
        dst_verts[idx].r = JFG_MENU3_ALPHA_OPAQUE;
        dst_verts[idx].g = JFG_MENU3_ALPHA_OPAQUE;
        dst_verts[idx].b = JFG_MENU3_ALPHA_OPAQUE;
        dst_verts[idx].a = JFG_MENU3_ALPHA_OPAQUE;
    }
    jfgMenu3SetFrontVtxCursor(&dst_verts[JFG_MENU3_FRAME_VTX_COUNT]);

    if ((viGetVideoMode() & JFG_MENU3_PAL_VIDEO_MODE_BIT) != 0) {
        u8 level_type = levelGetType();

        if ((level_type != JFG_MENU3_LEVEL_TYPE_1) && (level_type != JFG_MENU3_LEVEL_TYPE_2)) {
            apply_wide_scale = 1;
        }
    } else if ((camGetMode() == JFG_MENU3_CAM_MODE_SPLIT) && (frontGet2PlayerSplit() != 0U)) {
        apply_wide_scale = 1;
    }

    if (apply_wide_scale != 0) {
        JfgMenu3Vtx *base_verts = jfgMenu3OpaqueToVtx(gMod012_frontmenuframetrackdrawi_bss_14);

        for (idx = 0; idx < JFG_MENU3_FRAME_VTX_COUNT; idx++) {
            base_verts[idx].x = (s16)(base_verts[idx].x + (base_verts[idx].x / 3));
        }
        jfgMenu3SetFrontVtxCursor(&base_verts[JFG_MENU3_FRAME_VTX_COUNT]);
    }
}

void frontmenuframetrackdrawingon_step_4(s32 offset_x, s32 offset_y, s16 rot_x, s16 is_top) {
    JfgMenu3Transform xform = {0};
    s32 adj_y = offset_y;
    s32 tex_variant = 0;
    u32 vtx_seg0;

    if ((viGetVideoMode() & JFG_MENU3_PAL_VIDEO_MODE_BIT) != 0) {
        u8 level_type = levelGetType();

        if ((level_type == JFG_MENU3_LEVEL_TYPE_1) || (level_type == JFG_MENU3_LEVEL_TYPE_2)) {
            adj_y -= adj_y >> 2;
        }
    } else if ((camGetMode() == JFG_MENU3_CAM_MODE_SPLIT) && (frontGet2PlayerSplit() != 0U)) {
        adj_y += adj_y / 3;
    }

    xform.rot_x = rot_x;
    xform.rot_y = 0;
    xform.rot_z = 0;
    xform.scale = 1.0f;
    xform.pos.x = (f32)offset_x;
    xform.pos.y = (f32)adj_y;
    xform.pos.z = 0.0f;

    if (gMod012_frontmenuframetrackdrawi_bss_11 != 0U) {
        tex_variant = 1;
    }

    if (is_top != 0) {
        camPushModelMtx(
            jfgMenu3GlobalGfxSlot(),
            jfgMenu3GlobalMtxWordPtr(),
            jfgMenu3PtrWord(&xform),
            1.0f,
            0.0f
        );
    } else {
        camPushModelMtx(
            jfgMenu3GlobalGfxSlot(),
            jfgMenu3GlobalMtxWordPtr(),
            jfgMenu3PtrWord(&xform),
            -1.0f,
            0.0f
        );
        jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_CLEARGEOM, JFG_MENU3_DL_GEOM_BIT_2000);
        jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETGEOM, JFG_MENU3_DL_GEOM_BIT_1000);
    }

    texDPInit(jfgMenu3GlobalGfxSlot());
    jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETPRIMCOLOR, JFG_MENU3_DL_COLOR_WHITE);

    vtx_seg0 = jfgMenu3Kseg0ToSeg0(gMod012_frontmenuframetrackdrawi_bss_14);
    jfgMenu3EmitGlobalGfxCmd(
        JFG_MENU3_DL_OP_VTX | (((vtx_seg0 & 6U) | 0xA0U) << 16) | 0xD0U,
        vtx_seg0
    );

    texDPTextureX(
        jfgMenu3GlobalGfxSlot(),
        jfgMenu3WordToOpaque(gMainExtData_200),
        tex_variant,
        0
    );
    jfgMenu3EmitGlobalGfxCmd(
        (rot_x == 0) ? JFG_MENU3_DL_CMD_TRI_A0 : JFG_MENU3_DL_CMD_TRI_80,
        jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_2)
    );

    if (is_top != 0) {
        texDPTextureX(jfgMenu3GlobalGfxSlot(), jfgMenu3WordToOpaque(gMainExtData_202), tex_variant, 0);
        jfgMenu3EmitGlobalGfxCmd(
            JFG_MENU3_DL_CMD_TRI_20,
            jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_3)
        );
        texDPTextureX(jfgMenu3GlobalGfxSlot(), jfgMenu3WordToOpaque(gMainExtData_201), tex_variant, 0);
        jfgMenu3EmitGlobalGfxCmd(
            JFG_MENU3_DL_CMD_TRI_40,
            jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_4)
        );
        texDPTextureX(jfgMenu3GlobalGfxSlot(), jfgMenu3WordToOpaque(gMainExtData_203), tex_variant, 0);
        jfgMenu3EmitGlobalGfxCmd(
            JFG_MENU3_DL_CMD_TRI_20,
            jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_5)
        );
    } else {
        texDPTextureX(jfgMenu3GlobalGfxSlot(), jfgMenu3WordToOpaque(gMainExtData_201), tex_variant, 0);
        jfgMenu3EmitGlobalGfxCmd(
            JFG_MENU3_DL_CMD_TRI_40,
            jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_6)
        );
        texDPTextureX(jfgMenu3GlobalGfxSlot(), jfgMenu3WordToOpaque(gMainExtData_203), tex_variant, 0);
        jfgMenu3EmitGlobalGfxCmd(
            JFG_MENU3_DL_CMD_TRI_20,
            jfgMenu3DataAddr(&gMod012_frontmenuframetrackdrawi_data_7)
        );
        jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_CLEARGEOM, JFG_MENU3_DL_GEOM_BIT_1000);
        jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETGEOM, JFG_MENU3_DL_GEOM_BIT_2000);
    }
}

u8 frontGetMenuFrameAlpha(void) {
    return gMod012_frontmenuframetrackdrawi_bss_9;
}

s32 frontGetMenuFullyOpen(void) {
    return (gMod012_frontmenuframetrackdrawi_bss_2 == gMod012_frontmenuframetrackdrawi_bss_4) &&
           (gMod012_frontmenuframetrackdrawi_bss_3 == gMod012_frontmenuframetrackdrawi_bss_5);
}

u8 frontMenuFrameTrackDrawingOn(void) {
    return gMod012_frontmenuframetrackdrawi_bss_11;
}

void frontmenuframetrackdrawingon_step_5(void) {
    const u8 *mod_ids = jfgMenu3SuspendModuleList();

    while (*mod_ids != JFG_MENU3_MOD_LIST_END) {
        s32 mod_id = (s32)(*mod_ids);

        if (runlinkIsModuleLoaded(mod_id) != 0) {
            runlinkSuspendCode(mod_id);
        }
        mod_ids++;
    }
}

void menuFrameChangeLevel(s32 level_id, s32 entrance_id, s32 transition_mode, s32 param) {
    gMod012_frontmenuframetrackdrawi_bss_15 = level_id;
    gMod012_frontmenuframetrackdrawi_bss_16 = entrance_id;
    gMod012_frontmenuframetrackdrawi_bss_17 = transition_mode;
    gMod012_frontmenuframetrackdrawi_bss_18 = param;
}

s32 frontInitTarget(void) {
    return 1;
}

void frontPlayerTarget(s16 *player_obj_raw, OpaquePtr player_state_raw, s32 unused_arg) {
    JfgMenu3PlayerState *player_state = player_state_raw;
    const JfgMenu3Camera *cam;
    const JfgMenu3CharWeaponState *char_state;
    const JfgMenu3WeaponDef *weapon_def;
    JfgMenu3TrackRayHit ray_hit = {0};
    Vec3f barrel_pos = {0.0f, 0.0f, 0.0f};
    Vec3f ray_offset = {0.0f, 0.0f, 0.0f};
    Vec3f ray_end = {0.0f, 0.0f, 0.0f};
    s16 aim_angles[2];
    s16 target_rot[3];
    s16 prev_cam_no;
    s16 has_target_obj = 0;
    u8 weapon_id;
    f32 target_pulse;
    f32 max_range;
    f32 ray_dist;
    f32 dist_ratio;
    s32 aim_hit;

    (void)unused_arg;

    prev_cam_no = (s16)camGetNo();
    camSetNo((s32)player_state->player_id);
    cam = camGetPtr();
    char_state = mainGetGameCharacter((s32)player_state->player_id, (s32)player_state->char_slot);
    weapon_id = char_state->current_weapon;

    target_pulse = gMod013_frontinittarget_data_12;
    target_rot[0] = (s16)(JFG_MENU3_FRAME_HALF_ROT - (u32)(s32)cam->rot_x);
    target_rot[1] = (s16)(-cam->rot_y);
    target_rot[2] = 0;

    controlGetGunBarrelPos(
        player_obj_raw,
        player_state_raw,
        &barrel_pos.x,
        &barrel_pos.y,
        &barrel_pos.z
    );

    weapon_def = &jfgMenu3WeaponTable()[weapon_id];
    max_range = (f32)((s32)weapon_def->range_mult * JFG_MENU3_WEAPON_RAY_MULT) * weapon_def->range;
    if (gMod013_frontinittarget_data_13 < max_range) {
        max_range = gMod013_frontinittarget_data_13;
    }

    ray_offset.z = -max_range;
    aim_angles[0] = player_state->aim_yaw;
    aim_angles[1] = player_state->aim_pitch;
    mathOneFloatPY(aim_angles, &ray_offset);

    ray_end.x = barrel_pos.x + ray_offset.x;
    ray_end.y = barrel_pos.y + ray_offset.y;
    ray_end.z = barrel_pos.z + ray_offset.z;

    ray_dist = max_range;
    if (trackNearestIntersection(
            0,
            &barrel_pos,
            &ray_end,
            &ray_hit,
            JFG_MENU3_TARGET_RAY_FILTER,
            0
        ) != 0) {
        const JfgMenu3HitObject *hit_obj = jfgMenu3WordToHitObj(ray_hit.hit_obj_word);

        if ((hit_obj != NULL) && (hit_obj->obj_type == JFG_MENU3_TARGET_HIT_OBJ_TYPE)) {
            has_target_obj = 1;
        }
        ray_dist = ray_hit.hit_dist;
    }

    aim_hit = hitPlayerAimCheck(jfgMenu3S16ToF32Ptr(player_obj_raw), ray_dist, &ray_dist);
    player_state->flags_540 = (u8)(((u32)player_state->flags_540 & ~JFG_MENU3_TARGET_LOCK_BIT) |
                                   ((u32)aim_hit & JFG_MENU3_TARGET_LOCK_BIT));
    if (has_target_obj != 0) {
        player_state->flags_540 |= JFG_MENU3_TARGET_LOCK_BIT;
    }

    dist_ratio = ray_dist / max_range;
    if ((player_state->flags_540 & JFG_MENU3_TARGET_LOCK_BIT) != 0U) {
        u8 locked_flash = (u8)((player_state->aim_flash_541 & JFG_MENU3_TARGET_FLASH_LOW_MASK) |
                               JFG_MENU3_TARGET_LOCK_FLASH_VAL);

        player_state->aim_flash_541 = locked_flash;
        target_pulse += gMod013_frontinittarget_data_14 * Sinf(((u32)locked_flash >> 4) << 11);
    } else if ((weapon_id != JFG_MENU3_WEAPON_ALT_9) && (weapon_id != JFG_MENU3_WEAPON_HOMING)) {
        u8 flash_hi = (u8)(player_state->aim_flash_541 >> 4);

        if (flash_hi == 0U) {
            if (player_state->lock_slot_group != NULL) {
                player_state->lock_slot_group->active_flags[player_state->player_id] = 0U;
                player_state->lock_slot_group = NULL;
            }
        } else {
            player_state->aim_flash_541 = (u8)(((flash_hi - 1U) << 4) |
                                               (player_state->aim_flash_541 & JFG_MENU3_TARGET_FLASH_LOW_MASK));
        }
    }

    if (dist_ratio > 0.0f) {
        f32 proj_z_scale;
        f32 screen_x = 0.0f;
        f32 screen_y = 0.0f;

        camSetView(jfgMenu3GlobalGfxSlot(), jfgMenu3GlobalMtxByteSlot());
        texDPInit(jfgMenu3GlobalGfxSlot());
        texDPTextureX(jfgMenu3GlobalGfxSlot(), NULL, JFG_MENU3_TARGET_TEX_SLOT, 0);

        barrel_pos.x += ray_offset.x * dist_ratio;
        barrel_pos.y += ray_offset.y * dist_ratio;
        barrel_pos.z += ray_offset.z * dist_ratio;

        proj_z_scale = -camGetProjZ(barrel_pos.x, barrel_pos.y, barrel_pos.z) / gMod013_frontinittarget_data_15;
        target_pulse *= 1.0f + (JFG_MENU3_TARGET_PULSE_SCALE * proj_z_scale);
        (void)target_pulse;

        jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_RDPPIPESYNC, 0U);
        jfgMenu3EmitGlobalGfxCmd(JFG_MENU3_DL_OP_SETENVCOLOR, JFG_MENU3_DL_COLOR_WHITE_TRANSP);

        if (camProjectPoint(barrel_pos.x, barrel_pos.y, barrel_pos.z, &screen_x, &screen_y, 1U) != 0) {
            frontDrawTarget(
                player_state_raw,
                (s16)(s32)screen_x,
                (s16)(s32)screen_y,
                target_rot,
                proj_z_scale
            );
        }
    }

    if ((s32)prev_cam_no != (s32)player_state->player_id) {
        camSetNo((s32)prev_cam_no);
        if (dist_ratio > 0.0f) {
            camSetView(jfgMenu3GlobalGfxSlot(), jfgMenu3GlobalMtxByteSlot());
        }
    }
}
