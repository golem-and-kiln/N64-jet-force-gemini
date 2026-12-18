/* Motion-blur display list construction/task submission and clone blob shadow setup/rasterization. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b03.h"

void blurUpdate(s32 unused_param) {
    s32 width = 0;
    s32 height = 0;
    s32 dl_buf_word = 0;
    BytePtr dl_cursor = NULL;
    f32 width_f = 0.0f;
    f32 height_f = 0.0f;
    u32 scissor_lr = 0U;
    s32 src_screen_addr = 0;

    (void)unused_param;

    gMod048_blurinit_bss_1 = NULL;
    if (viGetTrippleBuffer() == 0) {
        return;
    }

    dl_buf_word = (gMod048_blurinit_data_3 != 0) ? gMod048_blurinit_data_2 : gMod048_blurinit_data_1;
    dl_cursor = jfgB03WordToBytePtr(dl_buf_word);
    viGetCurrentSize(&width, &height);

    gMod048_blurinit_bss_1 = dl_cursor;
    gMod048_blurinit_bss_3 = extraScreen;

    segSetBase(&dl_cursor, JFG_BLUR_SEG_NONE, 0);
    segSetBase(&dl_cursor, JFG_BLUR_SEG_EXTRA_SCREEN, extraScreen);
    segSetBase(&dl_cursor, JFG_BLUR_SEG_OTHER_ZBUF, jfgB03S32PtrToWord(otherZbuf));
    rcpInitSp(&dl_cursor);
    rcpInitDpNoSize(&dl_cursor);

    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_CLEARGEOMMODE, JFG_BLUR_ARG_CLEARGEOM_INIT);
    jfgB03EmitGfx(
        &dl_cursor,
        JFG_BLUR_CMD_SETCIMG_RGBA16 | ((u32)(width - 1) & 0xFFFU),
        (u32)extraScreen + JFG_N64_KSEG0_BASE
    );

    width_f = (f32)(u32)width;
    height_f = (f32)(u32)height;
    scissor_lr = (((u32)(s32)(width_f * 4.0f) & 0xFFFU) << 12) |
                 ((u32)(s32)(height_f * 4.0f) & 0xFFFU);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETSCISSOR, scissor_lr);

    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_MOVEWORD_NUMLIGHT, 0U);
    jfgB03EmitGfx(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_CLEARGEOMMODE, JFG_BLUR_ARG_CLEARGEOM_BLEND);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETBLENDCOLOR, JFG_BLUR_ARG_BLENDCOLOR);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETPRIMCOLOR, JFG_BLUR_ARG_PRIMCOLOR_WHITE);
    jfgB03EmitGfx(
        &dl_cursor,
        JFG_BLUR_CMD_SETENVCOLOR,
        (u32)gMod048_blurinit_data_4 | ~JFG_BLUR_ENV_ALPHA_MASK
    );

    camSetNo(0);
    camSetView(&dl_cursor, NULL);

    jfgB03EmitGfx(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_CLEARGEOMMODE, JFG_BLUR_ARG_CLEARGEOM_INIT);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETGEOMMODE, JFG_BLUR_ARG_SETGEOM_TEX);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETCOMBINE, JFG_BLUR_ARG_COMBINE_LO);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETOTHERMODE, JFG_BLUR_ARG_OTHERMODE_LO);

    src_screen_addr = jfgB03S32PtrToWord(currentScreen);
    if (height != 0) {
        u32 y = 0U;

        do {
            s32 strip_h = height - (s32)y;
            u32 tile_words_per_row = ((u32)width * 2U) >> 3;
            u32 lrs = 0U;
            u32 dxt_div = 0U;
            u32 dxt = 0U;
            u32 next_y = 0U;
            u32 tile_line = 0U;
            u32 tile_lr = 0U;
            u32 rect_hi = 0U;

            if (strip_h >= (JFG_BLUR_STRIP_MAX_HEIGHT + 1)) {
                strip_h = JFG_BLUR_STRIP_MAX_HEIGHT;
            }
            lrs = ((u32)strip_h * (u32)width) - 1U;
            if (lrs >= JFG_BLUR_TILE_LRS_MAX) {
                lrs = JFG_BLUR_TILE_LRS_MAX;
            }
            dxt_div = (tile_words_per_row == 0U) ? 1U : tile_words_per_row;
            dxt = (dxt_div + JFG_BLUR_TILE_LRS_MAX) / dxt_div;
            next_y = y + (u32)strip_h;

            jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETTIMG_RGBA16, (u32)src_screen_addr);
            jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETTILE_RGBA16, JFG_BLUR_ARG_TILE_LOAD_LO);
            jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_RDPLOADSYNC, 0U);
            jfgB03EmitGfx(
                &dl_cursor,
                JFG_BLUR_CMD_LOADBLOCK,
                JFG_BLUR_ARG_LOADBLOCK_TILE7 | ((lrs & 0xFFFU) << 12) | (dxt & 0xFFFU)
            );
            jfgB03EmitGfx(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);

            tile_line = (((u32)((width * 2) + 7)) >> 3) & 0x1FFU;
            jfgB03EmitGfx(
                &dl_cursor,
                JFG_BLUR_CMD_SETTILE_RGBA16 | (tile_line << 9),
                JFG_BLUR_ARG_TILE_DRAW_LO
            );

            tile_lr = ((((u32)(width - 1) << 2) & 0xFFFU) << 12) |
                      (((u32)(strip_h - 1) << 2) & 0xFFFU);
            jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_SETTILESIZE, tile_lr);

            rect_hi = JFG_BLUR_CMD_TEXRECT |
                      ((((u32)width << 2) & 0xFFFU) << 12) |
                      ((next_y << 2) & 0xFFFU);
            jfgB03EmitGfx(&dl_cursor, rect_hi, (y << 2) & 0xFFFU);
            jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_TEXRECT_WRAP, 0U);
            jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_TEXRECT_STEP, JFG_BLUR_ARG_TEXRECT_STEP_LO);

            y = next_y;
            src_screen_addr += (s32)((u32)width * (u32)strip_h * 2U);
        } while (y < (u32)height);
    }

    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_RDPFULLSYNC, 0U);
    jfgB03EmitGfx(&dl_cursor, JFG_BLUR_CMD_ENDDL, 0U);
    gMod048_blurinit_bss_2 = dl_cursor;
}

void blurTask(void) {
    OpaquePtr dl_start = gMod048_blurinit_bss_1;

    if (dl_start != NULL) {
        rcpFast3d(
            jfgB03OpaqueToWord(dl_start),
            jfgB03OpaqueToWord(gMod048_blurinit_bss_2),
            JFG_BLUR_RCP_TASK_TYPE,
            gMod048_blurinit_bss_3
        );
        blurTaskActive = 1;
        gMod048_blurinit_data_3 ^= 1;
    }
}

s32 cloneBlobSetup(OpaquePtr obj_raw) {
    JfgCloneBlobOwner *owner = obj_raw;
    JfgCloneBlobLink *shadow_link = owner->shadow_link_50;
    JfgCloneBlob *blob = shadow_link->blob_1C;
    s32 buf_size = 0;
    s32 i = 0;

    blob->tex_width_34 = JFG_BLOB_TEX_WIDTH;
    blob->tex_height_35 = JFG_BLOB_TEX_HEIGHT;
    blob->active_buf_36 = 0;

    buf_size = ((s32)(JFG_BLOB_TEX_WIDTH * JFG_BLOB_TEX_HEIGHT) >> 1) + JFG_BLOB_TEX_ALLOC_PAD;
    blob->alloc_bufs[0] = mmAlloc2(buf_size, JFG_BLOB_ALLOC_COLOR_TAG);
    if (blob->alloc_bufs[0] == NULL) {
        return 0;
    }

    buf_size = ((s32)((u32)blob->tex_width_34 * (u32)blob->tex_height_35) >> 1) + JFG_BLOB_TEX_ALLOC_PAD;
    blob->alloc_bufs[1] = mmAlloc2(buf_size, JFG_BLOB_ALLOC_COLOR_TAG);
    if (blob->alloc_bufs[1] == NULL) {
        return 0;
    }

    blob->tex_bufs[0] = jfgB03AlignUp8Plus(blob->alloc_bufs[0]);
    blob->tex_bufs[1] = jfgB03AlignUp8Plus(blob->alloc_bufs[1]);

    for (i = 0; i < 2; i++) {
        JfgBlobTexHeader *hdr = blob->tex_bufs[i];

        hdr->width_00 = blob->tex_width_34;
        hdr->height_01 = blob->tex_height_35;
        hdr->format_02 = JFG_BLOB_TEX_FORMAT_I4;
        hdr->tex_flags_03 = 0U;
        hdr->mipmap_count_04 = 0U;
        hdr->tex_param_05 = 0U;
        hdr->flags_06 = 0;
        hdr->ref_count = 1;
        hdr->tile_words_0A = 0x38;
        hdr->palette_addr_0C = jfgB03BlobPaletteAddr();
        hdr->anim_timer_10 = 0;
        hdr->frame_count = 0;
        hdr->frame_step = 0;
        hdr->loop_flag = 0U;
        hdr->is_compressed = 0U;
        hdr->palette_fmt_1A = 0U;
        hdr->tex_param_1B = 0U;
        hdr->clamp_s_mode = 2U;
        hdr->mask_s_1D = 0U;
        hdr->clamp_t_mode = 2U;
        hdr->mask_t_1F = 0U;
        hdr->data_size_16 = (s16)(((s32)((u32)blob->tex_width_34 * (u32)blob->tex_height_35)) >> 1);
    }

    blob->scale_00 = shadow_link->scale_00;
    blob->max_lights_0D = 1;
    blob->flags_0C = (u8)(shadow_link->flags_0C | JFG_BLOB_FLAG_ENABLED);
    blob->active_flag_0F = 0;
    blob->rot_x_08 = 0;
    blob->rot_y_0A = 0;
    blob->tex_header_04 = blob->tex_bufs[0];
    blob->blob_layer_0E = shadow_link->blob_layer_0E;

    return 1;
}

void cloneBlobDelete(OpaquePtr blob_raw) {
    JfgCloneBlob *blob = blob_raw;

    /* TODO: game_api.h types mmFree(void); binary passes blob->alloc_bufs[0]
     * and blob->alloc_bufs[1] in $a0. */
    (void)blob;
    mmFree();
    mmFree();
}

s32 cloneBlobCreate(OpaquePtr obj_raw) {
    JfgCloneBlobOwner *owner = obj_raw;
    JfgBlobModelInst *model_inst = owner->model_insts_6C[owner->model_idx_3A];
    JfgBlobModelData *model_data = NULL;
    JfgCloneBlob *blob = NULL;
    u32 tex_w = 0U;
    u32 tex_h = 0U;
    u32 word_count = 0U;
    u32 *pixel_words = NULL;
    u32 i = 0U;
    u8 sphere_count = 0U;
    f32 obj_x = 0.0f;
    f32 obj_z = 0.0f;
    f32 texels_per_unit = 0.0f;
    s32 sph_idx = 0;

    if (model_inst->skip_shadow_0A != 0) {
        return 0;
    }

    model_data = model_inst->model_data_00;
    blob = owner->shadow_link_50->blob_1C;

    blob->active_buf_36 = (s8)(blob->active_buf_36 ^ 1);
    blob->tex_header_04 = blob->tex_bufs[blob->active_buf_36];

    tex_w = blob->tex_width_34;
    tex_h = blob->tex_height_35;
    gMod049_cloneblobsetup_bss_1 = (s32)tex_w;
    gMod049_cloneblobsetup_bss_3 = (s32)tex_h;

    word_count = (u32)((s32)tex_w >> 3) * tex_h;
    pixel_words = jfgB03BlobPixelWords(blob->tex_header_04);
    for (i = 0U; i < word_count; i++) {
        pixel_words[i] = 0U;
    }

    sphere_count = model_data->sphere_count_2F;
    obj_x = owner->pos_0C.x;
    obj_z = owner->pos_0C.z;

    if (sphere_count != 0U) {
        f32 min_x = JFG_BLOB_BOUNDS_INIT_MIN;
        f32 max_x = JFG_BLOB_BOUNDS_INIT_MAX;
        f32 min_z = JFG_BLOB_BOUNDS_INIT_MIN;
        f32 max_z = JFG_BLOB_BOUNDS_INIT_MAX;
        f32 abs_min_x = 0.0f;
        f32 abs_min_z = 0.0f;
        f32 half_extent = 0.0f;
        f32 diam = 0.0f;
        f32 prev_diam = 0.0f;
        f32 pct_diff = 0.0f;

        if ((s32)sphere_count > 0) {
            f32 obj_scale = owner->scale_08;

            for (sph_idx = 0; sph_idx < (s32)sphere_count; sph_idx++) {
                const Vec3f *center = &model_inst->sphere_centers_70[sph_idx];
                f32 radius = model_data->spheres_38[sph_idx].radius_08 * obj_scale;
                f32 dx = center->x - obj_x;
                f32 dz = center->z - obj_z;

                if (max_x < (dx + radius)) {
                    max_x = dx + radius;
                }
                if ((dx - radius) < min_x) {
                    min_x = dx - radius;
                }
                if (max_z < (dz + radius)) {
                    max_z = dz + radius;
                }
                if ((dz - radius) < min_z) {
                    min_z = dz - radius;
                }
            }
        }

        abs_min_x = (min_x < 0.0f) ? -min_x : min_x;
        abs_min_z = (min_z < 0.0f) ? -min_z : min_z;
        if (max_x < abs_min_x) {
            max_x = abs_min_x;
        }
        if (max_z < abs_min_z) {
            max_z = abs_min_z;
        }

        half_extent = ((max_z < max_x) ? max_x : max_z) + JFG_BLOB_BOUNDS_PAD;
        diam = half_extent + half_extent;
        prev_diam = blob->cached_diam_30;
        pct_diff = ((100.0f / prev_diam) * diam) - 100.0f;
        if ((pct_diff > -JFG_BLOB_DIAM_PCT_TOLERANCE) && (pct_diff < JFG_BLOB_DIAM_PCT_TOLERANCE)) {
            diam = prev_diam;
        } else {
            blob->cached_diam_30 = diam;
        }

        blob->scale_00 = gMod049_cloneblobsetup_data_2 * diam;
        texels_per_unit = JFG_BLOB_TEX_WORLD_SIZE / diam;
    }

    gMod049_cloneblobsetup_bss_2 = gMod049_cloneblobsetup_bss_1 >> 1;
    gMod049_cloneblobsetup_bss_4 = gMod049_cloneblobsetup_bss_3 >> 1;
    gMod049_cloneblobsetup_bss_5 = pixel_words;

    sphere_count = model_data->sphere_count_2F;
    for (sph_idx = 0; sph_idx < (s32)sphere_count; sph_idx++) {
        const Vec3f *center = &model_inst->sphere_centers_70[sph_idx];
        s32 pix_r = (s32)(model_data->spheres_38[sph_idx].radius_08 * owner->scale_08 * texels_per_unit);
        s32 pix_x = (s32)((center->x - obj_x) * texels_per_unit);
        s32 half_w = gMod049_cloneblobsetup_bss_2;

        if (((-half_w - pix_r) < pix_x) && (pix_x < (half_w + pix_r))) {
            s32 half_h = gMod049_cloneblobsetup_bss_4;
            s32 pix_z = (s32)((center->z - obj_z) * texels_per_unit);

            if (((-half_h - pix_r) < pix_z) && (pix_z < (half_h + pix_r))) {
                cloneblobsetup_step_2(pix_x, pix_z, pix_r);
                sphere_count = model_data->sphere_count_2F;
            }
        }
    }

    cloneblobsetup_step_6();
    return 1;
}
