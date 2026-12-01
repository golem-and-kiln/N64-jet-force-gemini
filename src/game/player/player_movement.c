/* Jet Force Gemini fog state management, view-normal calculation, and water texture display-list helpers. */

#include "game_api.h"
#include "subsystems/wave4a_player_b10.h"

static void fogClampNearFar(s32 *near_dist, s32 *far_dist) {
    s32 near_val = *near_dist;
    s32 far_val = *far_dist;
    s32 max_near;

    if (far_val < near_val) {
        s32 swap_tmp = near_val;
        near_val = far_val;
        far_val = swap_tmp;
    }
    if (far_val >= JFG_FOG_DIST_MAX_LIMIT) {
        far_val = JFG_FOG_DIST_MAX_DEFAULT;
    }
    max_near = far_val - JFG_FOG_NEAR_MARGIN;
    if (near_val >= max_near) {
        near_val = max_near;
    }

    *near_dist = near_val;
    *far_dist = far_val;
}

static void fogSetFadeTargets(
    JfgFogState *slot,
    u8 r,
    u8 g,
    u8 b,
    s32 near_dist,
    s32 far_dist,
    s32 fade_frames,
    s32 source_obj_word
) {
    slot->target_r = r;
    slot->target_g = g;
    slot->target_b = b;
    slot->target_near = (s16)near_dist;
    slot->target_far = (s16)far_dist;
    slot->fade_frames = fade_frames;
    slot->source_obj_word = source_obj_word;
    slot->dr_q16 = ((s32)((u32)r << 16) - slot->r_q16) / fade_frames;
    slot->dg_q16 = ((s32)((u32)g << 16) - slot->g_q16) / fade_frames;
    slot->db_q16 = ((s32)((u32)b << 16) - slot->b_q16) / fade_frames;
    slot->dnear_q16 = ((s32)((u32)near_dist << 16) - slot->near_q16) / fade_frames;
    slot->dfar_q16 = ((s32)((u32)far_dist << 16) - slot->far_q16) / fade_frames;
}

void trackGetFog(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    s16 *out_r,
    s16 *out_g,
    s16 *out_b,
    BytePtr out_wave_speed
) {
    if (runlinkIsModuleLoaded(JFG_FOG_RUNLINK_MOD_27) != 0) {
        jfgFogCallOverlayGet(out_near, out_far, out_r, out_g, out_b);
        *out_max_near = 0;
        *out_wave_speed = 0;
    } else if (runlinkIsModuleLoaded(JFG_FOG_RUNLINK_MOD_17) != 0) {
        jfgFogCallOverlayGet(out_near, out_far, out_r, out_g, out_b);
        *out_max_near = 0;
        *out_wave_speed = 0;
    } else {
        const JfgFogState *slot = &jfgFogGetSlots()[cam_idx];
        *out_near = (s16)(slot->near_q16 >> 16);
        *out_far = (s16)(slot->far_q16 >> 16);
        *out_max_near = (s16)(slot->wave_max_near_q16 >> 16);
        jfgFogWriteByteOut(out_r, (u8)(slot->r_q16 >> 16));
        jfgFogWriteByteOut(out_g, (u8)(slot->g_q16 >> 16));
        jfgFogWriteByteOut(out_b, (u8)(slot->b_q16 >> 16));
        *out_wave_speed = (u8)slot->wave_speed & JFG_FOG_WAVE_SPEED_MASK;
    }

    if (runlinkIsModuleLoaded(JFG_FOG_RUNLINK_MOD_1D) != 0) {
        jfgFogCallOverlayPost(out_r, out_g, out_b, out_near, out_far, out_wave_speed);
    }
}

void trackSetFogOff(s32 cam_idx) {
    JfgFogState *slot = &jfgFogGetSlots()[cam_idx];

    slot->dnear_q16 = 0;
    slot->dfar_q16 = 0;
    slot->dr_q16 = 0;
    slot->dg_q16 = 0;
    slot->db_q16 = 0;
    slot->near_q16 = (s32)((u32)JFG_FOG_DIST_MIN_DEFAULT << 16);
    slot->far_q16 = (s32)((u32)JFG_FOG_DIST_MAX_DEFAULT << 16);
    slot->target_r = (u8)(slot->r_q16 >> 16);
    slot->target_g = (u8)(slot->g_q16 >> 16);
    slot->target_b = (u8)(slot->b_q16 >> 16);
    slot->target_near = JFG_FOG_DIST_MIN_DEFAULT;
    slot->target_far = JFG_FOG_DIST_MAX_DEFAULT;
    slot->fade_frames = 0;
    slot->source_obj_word = 0;
}

void player_helper_5(s32 cam_count, s32 delta_frames) {
    JfgFogState *slots = jfgFogGetSlots();
    s32 cam_idx;

    for (cam_idx = 0; cam_idx < cam_count; cam_idx++) {
        JfgFogState *slot = &slots[cam_idx];
        s8 wave = slot->wave_speed;

        if (wave > 0) {
            s32 max_near = slot->wave_max_near_q16;
            s32 next_near = slot->near_q16 + ((delta_frames * (s32)((u8)wave & JFG_FOG_WAVE_SPEED_MASK)) << 11);

            slot->near_q16 = next_near;
            if (next_near > max_near) {
                slot->near_q16 = (max_near - next_near) + max_near;
                slot->wave_speed = (s8)((u8)wave | JFG_FOG_WAVE_DIR_BIT);
            }
        } else if (wave < 0) {
            s32 min_near = slot->wave_min_near_q16;
            s32 next_near = slot->near_q16 - ((delta_frames * (s32)((u8)wave & JFG_FOG_WAVE_SPEED_MASK)) << 11);

            slot->near_q16 = next_near;
            if (next_near < min_near) {
                slot->near_q16 = (min_near - next_near) + min_near;
                slot->wave_speed = (s8)((u8)wave ^ JFG_FOG_WAVE_DIR_BIT);
            }
        } else if (slot->fade_frames > 0) {
            if (delta_frames < slot->fade_frames) {
                slot->r_q16 += slot->dr_q16 * delta_frames;
                slot->g_q16 += slot->dg_q16 * delta_frames;
                slot->b_q16 += slot->db_q16 * delta_frames;
                slot->fade_frames -= delta_frames;
                slot->near_q16 += slot->dnear_q16 * delta_frames;
                slot->far_q16 += slot->dfar_q16 * delta_frames;
            } else {
                slot->r_q16 = (s32)((u32)slot->target_r << 16);
                slot->g_q16 = (s32)((u32)slot->target_g << 16);
                slot->b_q16 = (s32)((u32)slot->target_b << 16);
                slot->near_q16 = (s32)((u32)(s32)slot->target_near << 16);
                slot->far_q16 = (s32)((u32)(s32)slot->target_far << 16);
                slot->fade_frames = 0;
            }
        }
    }
}

void player_helper_6(void) {
    s16 fog_near = 0;
    s16 fog_far = 0;
    s16 fog_max_near = 0;
    u8 fog_r = 0;
    u8 fog_g = 0;
    u8 fog_b = 0;
    u8 fog_wave = 0;
    s32 fog_range;
    u32 fog_mul;
    u32 fog_off;

    jfgTrackGetFogBytes(0, &fog_near, &fog_far, &fog_max_near, &fog_r, &fog_g, &fog_b, &fog_wave);
    jfgPlayerEmitGfxCmd(
        JFG_GFX_CMD_SETFOGCOLOR,
        ((u32)fog_r << 24) | ((u32)fog_g << 16) | ((u32)fog_b << 8) | 0xFFU
    );

    fog_range = (s32)fog_far - (s32)fog_near;
    fog_mul = (u32)(JFG_FOG_POS_NUMERATOR / fog_range) & 0xFFFFU;
    fog_off = (u32)((JFG_FOG_POS_NUMERATOR - ((s32)fog_near * 256)) / fog_range) & 0xFFFFU;
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_MOVEWORD_FOG, (fog_mul << 16) | fog_off);
}

void trackChangeFog(OpaquePtr trigger_raw) {
    const JfgFogTriggerObj *trigger = trigger_raw;
    const JfgFogTriggerSetup *setup = jfgFogTriggerGetSetup(trigger);
    JfgFogState *fog_slots = jfgFogGetSlots();
    s32 trigger_word = jfgPlayerOpaqueToWord(trigger_raw);
    s32 player_count = 0;
    const s32 *player_list = jfgFogGetPlayerList(&player_count);
    f32 player_x = 0.0f;
    f32 player_z = 0.0f;
    s32 idx;

    for (idx = 0; idx < player_count; idx++) {
        s32 target_cam = -1;

        if (player_list != NULL) {
            const JfgPlayerFogEntity *player = jfgPlayerFogEntityFromWord(player_list[idx]);
            const JfgPlayerStateHeader *pstate = jfgPlayerFogState(player);
            s32 cam_slot = (s32)pstate->player_idx;

            if ((cam_slot >= 0) &&
                (cam_slot < JFG_FOG_MAX_CAMERAS) &&
                (trigger_word != fog_slots[cam_slot].source_obj_word)) {
                player_x = player->pos.x;
                player_z = player->pos.z;
                target_cam = cam_slot;
            }
        }
        /* Binary has an unreachable 0x4C-stride NULL-based fallback when player_list == NULL; skipped on host. */

        if (target_cam != -1) {
            f32 dx = player_x - trigger->pos.x;
            f32 dz = player_z - trigger->pos.z;

            if (((dx * dx) + (dz * dz)) < trigger->radius_sq) {
                s32 near_dist = (s32)setup->near_dist;
                s32 far_dist = (s32)setup->far_dist;
                s32 fade_frames = (s32)setup->fade_frames;

                fogClampNearFar(&near_dist, &far_dist);
                fogSetFadeTargets(
                    &fog_slots[target_cam],
                    setup->r,
                    setup->g,
                    setup->b,
                    near_dist,
                    far_dist,
                    fade_frames,
                    trigger_word
                );
            }
        }
    }
}

void trackFadeFog(s32 cam_idx, s32 r, s32 g, s8 b, s32 near_dist, s32 far_dist, f32 duration_sec) {
    JfgFogState *slot = &jfgFogGetSlots()[cam_idx];
    f32 fps = (gOsTvType == 0U) ? JFG_FOG_PAL_FPS : JFG_FOG_NTSC_FPS;
    s32 fade_frames = (s32)(duration_sec * fps);
    u8 r_u8 = (u8)r;
    u8 g_u8 = (u8)g;
    u8 b_u8 = (u8)b;

    fogClampNearFar(&near_dist, &far_dist);

    if (fade_frames > 0) {
        fogSetFadeTargets(slot, r_u8, g_u8, b_u8, near_dist, far_dist, fade_frames, 0);
    } else {
        slot->target_r = r_u8;
        slot->target_g = g_u8;
        slot->target_b = b_u8;
        slot->target_near = (s16)near_dist;
        slot->target_far = (s16)far_dist;
        slot->fade_frames = 0;
        slot->r_q16 = (s32)((u32)r_u8 << 16);
        slot->g_q16 = (s32)((u32)g_u8 << 16);
        slot->b_q16 = (s32)((u32)b_u8 << 16);
        slot->near_q16 = (s32)((u32)near_dist << 16);
        slot->far_q16 = (s32)((u32)far_dist << 16);
        slot->source_obj_word = 0;
    }
}

void player_helper_7(void) {
    const Vec3s *cam_rot = gEngineStateVar_113;
    JfgViewNormalFixed *view_normal = jfgGetViewNormalFixed();
    JfgTransform xfm;
    Mtx44 mtx;
    Vec3f dir;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = JFG_VIEW_NORMAL_INIT_Z;

    xfm.rot_x = cam_rot->x;
    xfm.rot_y = cam_rot->y;
    xfm.rot_z = cam_rot->z;
    xfm.flags = 0;
    xfm.scale = 1.0f;
    xfm.pos.x = 0.0f;
    xfm.pos.y = 0.0f;
    xfm.pos.z = 0.0f;

    matrixRpyXyzBuild(&xfm, &mtx);
    mathMtxXFMF(&mtx, dir.x, dir.y, dir.z, &dir.x, &dir.y, &dir.z);

    view_normal->x = (s32)dir.x;
    view_normal->y = (s32)dir.y;
    view_normal->z = (s32)dir.z;
}

s32 player_helper_8(u32 value) {
    s32 bit_index = -1;

    if (value != 0U) {
        do {
            value >>= 1;
            bit_index++;
        } while (value != 0U);
    }

    return bit_index;
}

void player_helper_9(OpaquePtr tex_raw, s32 tex_frame, s32 flags) {
    const JfgWaterTex *tex = tex_raw;
    const JfgWaterTex *effect_tex;
    OpaquePtr base_frame_ptr = texFrame(tex_raw, tex_frame);
    OpaquePtr effect_frame_ptr;
    s32 base_log_w;
    s32 base_log_h;
    s32 eff_log_w;
    s32 eff_log_h;
    s32 effect_frame;
    s32 use_self_alt;
    u32 eff_tile_geom;
    u32 base_tile_geom;
    s32 load_count;

    if ((s32)tex->mode_1B >= JFG_TEX_MODE_PREBUILT_DL) {
        const JfgGfxCommand *prebuilt_dl = jfgWaterTexGetDlCmds(tex);

        jfgPlayerEmitGfxCmd(prebuilt_dl[0].word0, jfgPlayerAddrWord(base_frame_ptr));
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_DL, (u32)(tex->dl_words_word + 8));
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_DL, jfgPlayerAddrWord(&gEngineDataVar_76));
        return;
    }

    base_log_w = player_helper_8((u32)tex->width);
    base_log_h = player_helper_8((u32)tex->height);

    effect_tex = watereffecttexture;
    if (effect_tex != NULL) {
        effect_frame = watereffectframe;
        use_self_alt = 0;
    } else {
        s32 next_frame = (tex_frame >> 8) + JFG_TEX_FRAME_STEP_ONE;

        if (next_frame >= (s32)tex->frame_count) {
            next_frame -= (s32)tex->frame_count;
        }
        effect_tex = tex;
        effect_frame = next_frame << 8;
        use_self_alt = 1;
    }

    effect_frame_ptr = texFrame(watereffecttexture != NULL ? watereffecttexture : tex_raw, effect_frame);
    eff_log_w = player_helper_8((u32)effect_tex->width);
    eff_log_h = player_helper_8((u32)effect_tex->height);

    eff_tile_geom = (((u32)eff_log_h & 0xFU) << 14) |
                    (((u32)(base_log_h - eff_log_h) & 0xFU) << 10) |
                    (((u32)eff_log_w & 0xFU) << 4) |
                    ((u32)(base_log_w - eff_log_w) & 0xFU);

    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_SETTIMG_4B, jfgPlayerAddrWord(effect_frame_ptr));
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_SETTILE_LOAD_B, 0x07000000U | eff_tile_geom);
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_RDPLOADSYNC, 0U);

    load_count = ((((s32)effect_tex->width * (s32)effect_tex->height) + 1) >> 1) - 1;
    if (load_count >= JFG_TEX_LOADBLOCK_MAX) {
        load_count = JFG_TEX_LOADBLOCK_MAX;
    }
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_LOADBLOCK, 0x07000000U | (((u32)load_count & 0xFFFU) << 12));
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_RDPPIPESYNC, 0U);
    jfgPlayerEmitGfxCmd(
        JFG_GFX_CMD_SETTILE_IA8_B | 0x100U | ((((u32)((s32)effect_tex->width + 7) >> 3) & 0x1FFU) << 9),
        0x01000000U | eff_tile_geom
    );
    jfgPlayerEmitGfxCmd(
        JFG_GFX_CMD_SETTILESIZE,
        0x01000000U |
        ((((u32)(effect_tex->width - 1U) * 4U) & 0xFFFU) << 12) |
        (((u32)(effect_tex->height - 1U) * 4U) & 0xFFFU)
    );

    base_tile_geom = (((u32)base_log_h & 0xFU) << 14) | (((u32)base_log_w & 0xFU) << 4);

    if (use_self_alt == 0) {
        load_count = ((s32)tex->width * (s32)tex->height) - 1;
        if (load_count >= JFG_TEX_LOADBLOCK_MAX) {
            load_count = JFG_TEX_LOADBLOCK_MAX;
        }

        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_SETTIMG_16B, jfgPlayerAddrWord(base_frame_ptr));
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_SETTILE_CI4_A, 0x07000000U | base_tile_geom);
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_RDPLOADSYNC, 0U);
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_LOADBLOCK, 0x07000000U | (((u32)load_count & 0xFFFU) << 12));
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_RDPPIPESYNC, 0U);
        jfgPlayerEmitGfxCmd(
            JFG_GFX_CMD_SETTILE_CI4_A | ((((u32)(((s32)tex->width * 2) + 7) >> 3) & 0x1FFU) << 9),
            base_tile_geom
        );
        jfgPlayerEmitGfxCmd(
            JFG_GFX_CMD_SETTILESIZE,
            ((((u32)(tex->width - 1U) * 4U) & 0xFFFU) << 12) |
            (((u32)(tex->height - 1U) * 4U) & 0xFFFU)
        );
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_DL, jfgPlayerAddrWord(&gEngineDataVar_73));
        return;
    }

    load_count = ((((s32)tex->width * (s32)tex->height) + 1) >> 1) - 1;
    if (load_count >= JFG_TEX_LOADBLOCK_MAX) {
        load_count = JFG_TEX_LOADBLOCK_MAX;
    }

    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_SETTIMG_4B, jfgPlayerAddrWord(base_frame_ptr));
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_SETTILE_LOAD_A, 0x07000000U | base_tile_geom);
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_RDPLOADSYNC, 0U);
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_LOADBLOCK, 0x07000000U | (((u32)load_count & 0xFFFU) << 12));
    jfgPlayerEmitGfxCmd(JFG_GFX_CMD_RDPPIPESYNC, 0U);
    jfgPlayerEmitGfxCmd(
        JFG_GFX_CMD_SETTILE_IA8_B | ((((u32)((s32)tex->width + 7) >> 3) & 0x1FFU) << 9),
        base_tile_geom
    );
    jfgPlayerEmitGfxCmd(
        JFG_GFX_CMD_SETTILESIZE,
        ((((u32)(tex->width - 1U) * 4U) & 0xFFFU) << 12) |
        (((u32)(tex->height - 1U) * 4U) & 0xFFFU)
    );

    if ((flags & JFG_TEX_WATER_FLAG_MASK) == JFG_TEX_WATER_FLAG_ALT) {
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_DL, jfgPlayerAddrWord(&gEngineDataVar_75));
    } else {
        jfgPlayerEmitGfxCmd(JFG_GFX_CMD_DL, jfgPlayerAddrWord(&gEngineDataVar_74));
    }

    {
        u32 env_alpha = (u32)(tex_frame >> 8) & 0xFFU;
        jfgPlayerEmitGfxCmd(
            JFG_GFX_CMD_SETENVCOLOR,
            (env_alpha << 24) | (env_alpha << 16) | (env_alpha << 8) | env_alpha
        );
    }
}
