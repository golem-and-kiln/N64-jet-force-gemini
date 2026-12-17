/* Clone shadow texture/buffer setup, starfield & rain particle systems, and sidekick pad init/marker helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b00.h"

/* TODO: 0x81025024..0x81025038 (starfield) and 0x81025074..0x81025078 (rain) omitted from jfg_overlay_globals.h. */
static JfgParticleAuxState sStarfieldAux;
static JfgParticleAuxState sRainAux;

s32 clonesetupshadow_step_3(OpaquePtr owner_raw, OpaquePtr state_raw) {
    JfgCloneShadowOwner *owner = owner_raw;
    JfgCloneShadowState *state = state_raw;
    OpaquePtr tex_alloc;
    OpaquePtr vtx_buf;
    OpaquePtr dl_buf;
    s32 vtx_count;
    s32 dl_count;

    tex_alloc = mmAlloc(JFG_CLONE_SHADOW_TEX_ALLOC_SIZE, JFG_CLONE_SHADOW_ALLOC_TAG);
    state->tex_alloc_24 = tex_alloc;
    if (tex_alloc == NULL) {
        return 0;
    }

    state->tex_buf_aligned_20 = jfgCloneShadowAlignTex(tex_alloc);

    if (owner->mode_48 == JFG_CLONE_SHADOW_SIMPLE_MODE) {
        vtx_count = JFG_CLONE_SHADOW_SIMPLE_VTX_COUNT;
        dl_count = JFG_CLONE_SHADOW_SIMPLE_DL_COUNT;
    } else {
        vtx_count = JFG_CLONE_SHADOW_FULL_VTX_COUNT;
        dl_count = JFG_CLONE_SHADOW_FULL_DL_COUNT;
    }

    vtx_buf = mmAlloc(vtx_count * 8, JFG_CLONE_SHADOW_ALLOC_TAG);
    state->vtx_buf_28 = vtx_buf;
    if (vtx_buf == NULL) {
        jfgAiMmFree(state->tex_alloc_24);
        return 0;
    }

    dl_buf = mmAlloc(dl_count << 6, JFG_CLONE_SHADOW_ALLOC_TAG);
    state->dl_buf_2C = dl_buf;
    if (dl_buf == NULL) {
        jfgAiMmFree(state->tex_alloc_24);
        jfgAiMmFree(state->vtx_buf_28);
        return 0;
    }

    return 1;
}

void clonesetupshadow_step_4(OpaquePtr owner_raw, OpaquePtr state_raw, s32 gfx_flags, s32 gfx_alpha) {
    JfgCloneShadowOwner *owner = owner_raw;
    JfgCloneShadowState *state = state_raw;

    makeModelGfx(&state->main_gfx_34, *state->model_data_64, 0, 0xFF, 1, 0, 0);

    if ((owner->mode_48 != JFG_CLONE_SHADOW_SIMPLE_MODE) && (owner->cfg_40->shadow_mode_20 > 0)) {
        JfgCloneShadowSubObj *sub_obj = owner->child_list_60->sub_obj_04;
        s8 extra_count = sub_obj->cfg_40->extra_gfx_count_1F;

        state->extra_gfx_count_B8 = extra_count;
        if (((s32)extra_count & 0xFF) > 0) {
            s32 idx = 0;

            do {
                makeModelGfx(
                    &state->extra_gfx_38[idx],
                    *sub_obj->gfx_sources_6C[idx],
                    gfx_flags,
                    gfx_alpha,
                    0,
                    0xFF,
                    1
                );
                idx++;
            } while (idx < (s32)(u8)state->extra_gfx_count_B8);
        }
    }
}

void clonesetupshadow_step_5(OpaquePtr state_raw) {
    JfgCloneShadowState *state = state_raw;
    u8 *tex = state->tex_buf_aligned_20;
    u32 *word_ptr;
    s32 row;
    s32 col;
    s32 word_idx;

    for (row = 0; row < JFG_CLONE_SHADOW_BLUR_SPAN; row++) {
        for (col = 0; col < JFG_CLONE_SHADOW_BLUR_SPAN; col++) {
            s32 sum = (s32)tex[0x00] + (s32)tex[0x01] + (s32)tex[0x02] +
                      (s32)tex[0x40] +                  (s32)tex[0x42] +
                      (s32)tex[0x80] + (s32)tex[0x81] + (s32)tex[0x82];

            tex[0x41] = (u8)(sum >> 3);
            tex++;
        }
        tex += 2;
    }

    word_ptr = state->tex_buf_aligned_20;
    for (word_idx = 0; word_idx < JFG_CLONE_SHADOW_TEX_WORDS; word_idx++) {
        word_ptr[word_idx] = (word_ptr[word_idx] & 0xF0F0F0F0U) >> 4;
    }
}

s32 starfieldActive(void) {
    return jfgOpaqueToWord(gMod005_rainactive_data_2);
}

void starfieldFree(void) {
    if (gMod005_rainactive_data_2 != NULL) {
        jfgAiMmFree(gMod005_rainactive_data_2);
        gMod005_rainactive_data_2 = NULL;
        gMod005_rainactive_bss_10 = NULL;
    }
}

void starfieldInit(
    s32 count,
    s32 width,
    s32 height,
    s32 depth,
    u32 color_start,
    u32 color_end,
    s32 max_dist
) {
    s32 points_bytes = count * (s32)sizeof(Vec3f);
    OpaquePtr alloc_buf = mmAlloc(points_bytes + JFG_STARFIELD_PALETTE_BYTES, -1);
    f32 width_f = (f32)width;
    f32 height_f = (f32)height;
    f32 depth_f = (f32)depth;
    s32 half_w_q8 = width << 7;
    s32 half_h_q8 = height << 7;
    s32 max_z_q8 = (depth + 1) << 8;
    s32 r0;
    s32 g0;
    s32 b0;
    s32 dr;
    s32 dg;
    s32 db;
    u16 *palette;
    s32 idx;

    gMod005_rainactive_data_2 = alloc_buf;
    gMod005_rainactive_bss_10 = jfgAdvanceBytes(alloc_buf, points_bytes);

    gMod005_rainactive_data_1 = count;
    jfgStarfieldSetMinX(width_f * -0.5f);
    gMod005_rainactive_bss_2 = width_f * 0.5f;
    gMod005_rainactive_bss_3 = width_f;
    gMod005_rainactive_bss_4 = height_f * -0.5f;
    gMod005_rainactive_bss_5 = height_f * 0.5f;
    gMod005_rainactive_bss_6 = height_f;
    gMod005_rainactive_bss_7 = 1.0f;
    gMod005_rainactive_bss_8 = depth_f + 1.0f;
    gMod005_rainactive_bss_9 = depth_f;
    sStarfieldAux.max_dist = (f32)max_dist;
    sStarfieldAux.fade_step = 255.0f / sStarfieldAux.max_dist;
    sStarfieldAux.reserved_2C = 0;

    if (count > 0) {
        Vec3f *star = alloc_buf;

        for (idx = 0; idx < gMod005_rainactive_data_1; idx++) {
            star->x = (f32)mathRnd(-half_w_q8, half_w_q8) * JFG_FIXED_Q8_INV;
            star->y = (f32)mathRnd(-half_h_q8, half_h_q8) * JFG_FIXED_Q8_INV;
            star->z = (f32)mathRnd(0x100, max_z_q8) * JFG_FIXED_Q8_INV;
            star++;
        }
    }

    r0 = (s32)((color_start >> 24) & 0xFFU);
    g0 = (s32)((color_start >> 16) & 0xFFU);
    b0 = (s32)((color_start >> 8) & 0xFFU);
    dr = (s32)((color_end >> 24) & 0xFFU) - r0;
    dg = (s32)((color_end >> 16) & 0xFFU) - g0;
    db = (s32)((color_end >> 8) & 0xFFU) - b0;

    palette = gMod005_rainactive_bss_10;
    for (idx = 0; idx < JFG_STARFIELD_PALETTE_ENTRIES; idx++) {
        u32 r5 = (u32)(((dr * idx) >> 8) + r0) & 0xF8U;
        u32 g5 = (u32)(((dg * idx) >> 8) + g0) & 0xF8U;
        u32 b5 = (u32)(((db * idx) >> 8) + b0) & 0xF8U;

        palette[idx] = (u16)((r5 << 8) | (g5 << 3) | (b5 >> 2) | 1U);
    }
}

void starfieldMove(f32 vel_x, f32 vel_y, f32 vel_z, s32 delta_ticks) {
    sStarfieldAux.vel_x = vel_x;
    sStarfieldAux.vel_y = vel_y;
    sStarfieldAux.vel_z = vel_z;

    if (gMod005_rainactive_data_2 != NULL) {
        f32 dt = (f32)delta_ticks;

        starfieldFastMove(
            gMod005_rainactive_data_1,
            gMod005_rainactive_data_2,
            vel_x * dt,
            vel_y * dt,
            vel_z * dt,
            jfgStarfieldGetMinX(),
            gMod005_rainactive_bss_2,
            gMod005_rainactive_bss_3,
            gMod005_rainactive_bss_4,
            gMod005_rainactive_bss_5,
            gMod005_rainactive_bss_6,
            gMod005_rainactive_bss_7,
            gMod005_rainactive_bss_8,
            gMod005_rainactive_bss_9
        );
    }
}

void starfieldDrawSP(BytePtr *dl_cursor, f32 proj_scale) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 count;
    const Vec3f *star;
    u32 *dl;
    OpaquePtr dl_opaque;

    viGetCurrentSize(&screen_w, &screen_h);

    count = gMod005_rainactive_data_1;
    star = gMod005_rainactive_data_2;
    dl_opaque = *dl_cursor;
    dl = dl_opaque;

    dl[0] = JFG_STARFIELD_G_DL_CMD;
    dl[1] = jfgStarfieldSetupDlAddr();
    dl += 2;

    while (count != 0) {
        f32 z = star->z;

        if ((z >= JFG_STARFIELD_MIN_Z) && (z < JFG_STARFIELD_MAX_Z)) {
            f32 inv_z = proj_scale / z;
            s32 sx = (s32)(star->x * inv_z) + (screen_w >> 1);
            s32 sy = (screen_h >> 1) - (s32)(star->y * inv_z);

            if ((sx >= 0) && (sy >= 0) && (sx < screen_w) && (sy < screen_h)) {
                u32 lum = (u32)(0xFF - (s32)((z - JFG_STARFIELD_MIN_Z) * gMod005_rainactive_data_7));

                dl[0] = JFG_STARFIELD_G_SETPRIMCOLOR_CMD;
                dl[1] = (lum << 24) | (lum << 16) | (lum << 8) | 0xFFU;
                dl[2] = JFG_STARFIELD_G_FILLRECT_CMD | ((u32)(sx + 1) << 14) | ((u32)(sy + 1) << 2);
                dl[3] = ((u32)sx << 14) | ((u32)sy << 2);
                dl += 4;
            }
        }

        star++;
        count--;
    }

    dl_opaque = dl;
    *dl_cursor = dl_opaque;
    texDPInit(dl_cursor);
}

s32 rainActive(void) {
    return jfgOpaqueToWord(gMod005_rainactive_data_5);
}

void rainFree(void) {
    if (gMod005_rainactive_data_5 != NULL) {
        jfgAiMmFree(gMod005_rainactive_data_5);
        gMod005_rainactive_data_5 = NULL;
    }
}

void rainInit(
    s32 count,
    s32 width,
    s32 height,
    s32 depth,
    u32 color_start,
    u32 color_end,
    s32 max_dist
) {
    OpaquePtr alloc_buf = mmAlloc(count * 0x10, -1);
    f32 width_f = (f32)width;
    f32 height_f = (f32)height;
    f32 depth_f = (f32)depth;
    s32 half_w_q8 = width << 7;
    s32 half_h_q8 = height << 7;
    s32 half_d_q8 = depth << 7;
    OpaquePtr color_buf = jfgAdvanceBytes(alloc_buf, count * (s32)sizeof(Vec3f));

    jfgRainSetMinX(width_f * -0.5f);
    gMod005_rainactive_bss_12 = width_f * 0.5f;
    gMod005_rainactive_bss_13 = width_f;
    gMod005_rainactive_bss_14 = height_f * -0.5f;
    gMod005_rainactive_bss_15 = height_f * 0.5f;
    gMod005_rainactive_bss_16 = height_f;
    gMod005_rainactive_bss_17 = depth_f * -0.5f;
    gMod005_rainactive_bss_18 = depth_f * 0.5f;
    gMod005_rainactive_bss_19 = depth_f;
    sRainAux.max_dist = (f32)max_dist;
    sRainAux.fade_step = 255.0f / sRainAux.max_dist;

    gMod005_rainactive_data_5 = alloc_buf;
    gMod005_rainactive_bss_27 = color_buf;
    gMod005_rainactive_data_3 = count;
    gMod005_rainactive_bss_20 = 0;

    if (count > 0) {
        Vec3f *drop = alloc_buf;
        u32 *color_out = color_buf;
        s32 r0 = (s32)((color_start >> 24) & 0xFFU);
        s32 g0 = (s32)((color_start >> 16) & 0xFFU);
        s32 b0 = (s32)((color_start >> 8) & 0xFFU);
        s32 a0 = (s32)(color_start & 0xFFU);
        s32 dr = (s32)((color_end >> 24) & 0xFFU) - r0;
        s32 dg = (s32)((color_end >> 16) & 0xFFU) - g0;
        s32 db = (s32)((color_end >> 8) & 0xFFU) - b0;
        s32 da = (s32)(color_end & 0xFFU) - a0;
        s32 idx;

        for (idx = 0; idx < gMod005_rainactive_data_3; idx++) {
            s32 blend;
            u32 r;
            u32 g;
            u32 b;
            u32 a;

            drop->x = (f32)mathRnd(-half_w_q8, half_w_q8) * JFG_FIXED_Q8_INV;
            drop->y = (f32)mathRnd(-half_h_q8, half_h_q8) * JFG_FIXED_Q8_INV;
            drop->z = (f32)mathRnd(-half_d_q8, half_d_q8) * JFG_FIXED_Q8_INV;
            drop++;

            blend = mathRnd(0, 0xFF);
            r = (u32)(((dr * blend) >> 8) + r0);
            g = (u32)(((dg * blend) >> 8) + g0);
            b = (u32)(((db * blend) >> 8) + b0);
            a = (u32)(((da * blend) >> 8) + a0);
            *color_out = (r << 24) | (g << 16) | (b << 8) | a;
            color_out++;
        }
    }
}

void rainMove(f32 vel_x, f32 vel_y, f32 vel_z, s32 delta_ticks) {
    JfgRainCamera *cam = camGetPtr();
    f32 cam_vx;
    f32 cam_vy;
    f32 cam_vz;
    f32 total_vx;
    f32 total_vy;
    f32 total_vz;

    if ((gMod005_rainactive_bss_20 != 0) && (delta_ticks != 0)) {
        f32 inv_dt = 1.0f / (f32)delta_ticks;

        cam_vx = (gMod005_rainactive_bss_24 - cam->pos.x) * inv_dt;
        cam_vy = (gMod005_rainactive_bss_25 - cam->pos.y) * inv_dt;
        cam_vz = (gMod005_rainactive_bss_26 - cam->pos.z) * inv_dt;
    } else {
        cam_vx = 0.0f;
        cam_vy = 0.0f;
        cam_vz = 0.0f;
    }

    gMod005_rainactive_bss_24 = cam->pos.x;
    gMod005_rainactive_bss_25 = cam->pos.y;
    gMod005_rainactive_bss_26 = cam->pos.z;
    gMod005_rainactive_bss_20 = 1;

    total_vx = vel_x + cam_vx;
    total_vy = vel_y + cam_vy;
    total_vz = vel_z + cam_vz;
    gMod005_rainactive_bss_21 = total_vx;
    gMod005_rainactive_bss_22 = total_vy;
    gMod005_rainactive_bss_23 = total_vz;

    if (gMod005_rainactive_data_5 != NULL) {
        f32 dt = (f32)delta_ticks;

        starfieldFastMove(
            gMod005_rainactive_data_3,
            gMod005_rainactive_data_5,
            total_vx * dt,
            total_vy * dt,
            total_vz * dt,
            jfgRainGetMinX(),
            gMod005_rainactive_bss_12,
            gMod005_rainactive_bss_13,
            gMod005_rainactive_bss_14,
            gMod005_rainactive_bss_15,
            gMod005_rainactive_bss_16,
            gMod005_rainactive_bss_17,
            gMod005_rainactive_bss_18,
            gMod005_rainactive_bss_19
        );
    }
}

void rainSetDraw(s32 enabled) {
    gMod005_rainactive_data_4 = enabled;
}

void rainResetCamera(void) {
    gMod005_rainactive_bss_20 = 0;
}

void rainDraw(s32 framebuf, s32 width, s32 height, f32 proj_scale, f32 density) {
    if (gMod005_rainactive_data_4 != 0) {
        s32 draw_count = (s32)((f32)gMod005_rainactive_data_3 * density);

        if ((gMod005_rainactive_data_5 != NULL) && (draw_count > 0)) {
            JfgRainCamera *cam = camGetPtr();

            rainFastDraw(
                framebuf,
                width,
                height,
                draw_count,
                gMod005_rainactive_data_5,
                jfgRainColorsPtr(),
                (s32)cam->rot_x + JFG_RAIN_CAM_ANGLE_OFFSET,
                gMod005_rainactive_bss_21,
                gMod005_rainactive_bss_22,
                gMod005_rainactive_bss_23,
                proj_scale
            );
        }
    }
}

void sidekickpadfree_step_1(OpaquePtr obj_raw, OpaquePtr pad_raw, s32 delta_ticks) {
    JfgSidekickPadObj *obj = obj_raw;
    JfgSidekickPadState *pad = pad_raw;

    if (pad->needs_spawn_1B != 0U) {
        JfgObjectSetup *setup = jfgSidekickPadSpawnSetup();

        setup->pos_x = (s16)(s32)obj->pos.x;
        setup->pos_y = (s16)(s32)(obj->pos.y + JFG_SIDEKICK_PAD_SPAWN_HEIGHT_OFF);
        setup->pos_z = (s16)(s32)obj->pos.z;
        pad->needs_spawn_1B = 0U;
        pad->marker_obj_1C = jfgSidekickSetupSpawnObject(setup, 1);
    }

    if (pad->marker_obj_1C != NULL) {
        JfgSidekickMarkerState *marker_state = pad->marker_obj_1C->state_68;

        if (pad->active_flag_17 != 0U) {
            marker_state->alpha_02 = (s16)(marker_state->alpha_02 + (delta_ticks * 4));
            if (marker_state->alpha_02 > JFG_SIDEKICK_PAD_MARKER_ALPHA_MAX) {
                marker_state->alpha_02 = JFG_SIDEKICK_PAD_MARKER_ALPHA_MAX;
            }
        } else {
            marker_state->alpha_02 = (s16)(marker_state->alpha_02 - (delta_ticks * 0x10));
            if (marker_state->alpha_02 < 0) {
                marker_state->alpha_02 = 0;
            }
        }
    }
}

void sidekickpadInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgSidekickPadObj *obj = obj_raw;
    JfgSidekickPadInitDef *def = def_raw;
    JfgSidekickPadState *state = obj->state_68;
    JfgSidekickRobotConfig *robot_cfg = obj->def_40->robot_cfg_AC;
    s32 *robot_buttons = jfgRobotButtonSlots();

    state->activate_radius_00 = (f32)def->range_0A;
    state->min_y_04 = obj->pos.y + (f32)def->min_y_off_0B;
    state->player_ctrl_0C = NULL;
    state->pad_timer_10 = 0;
    state->pad_state_14 = 0;
    state->max_y_08 = obj->pos.y + (f32)def->max_y_off_0C;
    state->in_range_16 = 0;
    state->active_flag_17 = 0U;
    state->pad_step_19 = 0;
    state->pad_slot_1A = -1;
    state->needs_spawn_1B = 1U;
    state->marker_obj_1C = NULL;
    state->pad_id_15 = def->pad_id_0D;

    robotBorder = robot_cfg->robot_border_00;
    robot_buttons[0] = robot_cfg->robot_button_04[0];
    robot_buttons[1] = robot_cfg->robot_button_04[1];
    robot_buttons[2] = robot_cfg->robot_button_04[2];

    hitInitObjectHit(
        jfgSidekickObjAsF32Handle(obj),
        -1,
        JFG_SIDEKICK_PAD_HIT_SHAPE,
        JFG_SIDEKICK_PAD_HIT_GROUP,
        0,
        0,
        0,
        JFG_SIDEKICK_PAD_HIT_RADIUS,
        JFG_SIDEKICK_PAD_HIT_RADIUS,
        JFG_SIDEKICK_PAD_HIT_MASS,
        JFG_SIDEKICK_PAD_HIT_IMPULSE,
        JFG_SIDEKICK_PAD_HIT_FLAGS
    );

    obj->pad_runtime_88 = 0;
}
