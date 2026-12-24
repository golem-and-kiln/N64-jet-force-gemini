/* Jet Force Gemini render module (particles_ops): batches and transforms particle geometry into F3DJFG vertex and display-list commands. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b13.h"

static void partEmitBatch(
    BytePtr *dl_cursor,
    BytePtr vtx_batch_start,
    s32 batch_vtx_count,
    s32 batch_tri_count,
    s16 batch_alpha,
    s16 *prev_alpha,
    Wave3bMenuRenderJfgPartTexture *batch_tex,
    Wave3bMenuRenderJfgPartTexture **prev_tex,
    f32 batch_anim_frame,
    f32 *prev_anim_frame,
    const JfgPartBatchCtx *batch_ctx,
    s32 *dl_mode,
    s32 update_state
) {
    u32 vtx_addr = partPtrToKseg0(vtx_batch_start);
    u32 vtx_cmd_word0;
    u32 tri_cmd_word0;

    if (batch_alpha != *prev_alpha) {
        partEmitGfxCmd(dl_cursor, JFG_PART_DL_OP_RDPPIPESYNC, 0U);
        partEmitGfxCmd(dl_cursor, JFG_PART_DL_OP_SETPRIMCOLOR, ((u32)(batch_alpha & 0xFF)) | ~0xFFU);
        if (update_state != 0) {
            *prev_alpha = batch_alpha;
        }
    }

    if ((batch_tex != *prev_tex) || (batch_anim_frame != *prev_anim_frame)) {
        if (update_state != 0) {
            *prev_anim_frame = batch_anim_frame;
            *prev_tex = batch_tex;
        }
        texDPTextureX(dl_cursor, batch_tex, JFG_PART_TEX_FMT_MODE, (s32)(batch_anim_frame * JFG_PART_Q16_SCALE));
    }

    if (batch_tex != NULL) {
        u8 tex_fmt = batch_tex->format;
        if (tex_fmt == JFG_PART_TEX_FMT_20) {
            *dl_mode = batch_ctx->dl_mode_20;
        } else if (tex_fmt == JFG_PART_TEX_FMT_40) {
            *dl_mode = batch_ctx->dl_mode_40;
        } else {
            *dl_mode = batch_ctx->dl_mode_other;
        }
    }

    vtx_cmd_word0 = ((((u32)(batch_vtx_count * 8) | (vtx_addr & 6U)) & 0xFFU) << 16)
        | JFG_PART_DL_OP_VTX
        | ((u32)((batch_vtx_count * 10) + 8) & 0xFFFFU);
    partEmitGfxCmd(dl_cursor, vtx_cmd_word0, vtx_addr);

    tri_cmd_word0 = ((((u32)((batch_tri_count - 1) * 16) | 1U) & 0xFFU) << 16)
        | JFG_PART_DL_OP_TRI
        | ((u32)(batch_tri_count * 16) & 0xFFFFU);
    partEmitGfxCmd(dl_cursor, tri_cmd_word0, partWordToKseg0(*dl_mode));
}

static void partTransformItemVerts(
    JfgPartVertex *dst_verts,
    const JfgPartVec2s *src_verts,
    s32 verts_per_item,
    const JfgPartItem *item,
    u8 color_r,
    u8 color_g,
    u8 color_b,
    u8 color_a
) {
    s32 rot_mode = item->rot_mode_flags;
    s32 i;

    if (verts_per_item <= 0) {
        return;
    }

    if ((rot_mode & JFG_PART_ROT_MODE_Z_X) != 0) {
        f32 cos_z = Cosf((s32)item->rot.z);
        f32 sin_z = Sinf((u32)(s32)item->rot.z);
        f32 cos_x = Cosf((s32)item->rot.x);
        f32 sin_x = Sinf((u32)(s32)item->rot.x);

        for (i = 0; i < verts_per_item; i++) {
            f32 sx = (f32)src_verts[i].x * item->scale;
            f32 sy = (f32)src_verts[i].y * item->scale;
            f32 sx_cosx = sx * cos_x;

            dst_verts[i].x = (s16)(s32)(((sx_cosx * cos_z) - (sy * sin_z)) + item->pos.x);
            dst_verts[i].y = (s16)(s32)(((sy * cos_z) + (sx_cosx * sin_z)) + item->pos.y);
            dst_verts[i].z = (s16)(s32)(item->pos.z + (-sx * sin_x));
            dst_verts[i].r = color_r;
            dst_verts[i].g = color_g;
            dst_verts[i].b = color_b;
            dst_verts[i].a = color_a;
        }
    } else if ((rot_mode & JFG_PART_ROT_MODE_Y_X) != 0) {
        f32 cos_y = Cosf((s32)item->rot.y);
        f32 sin_y = Sinf((u32)(s32)item->rot.y);
        f32 cos_x = Cosf((s32)item->rot.x);
        f32 sin_x = Sinf((u32)(s32)item->rot.x);

        for (i = 0; i < verts_per_item; i++) {
            f32 sx = (f32)src_verts[i].x * item->scale;
            f32 sy = (f32)src_verts[i].y * item->scale;
            f32 neg_sx_sinx = -sx * sin_x;

            dst_verts[i].x = (s16)(s32)(item->pos.x + (sx * cos_x));
            dst_verts[i].y = (s16)(s32)(((sy * cos_y) - (neg_sx_sinx * sin_y)) + item->pos.y);
            dst_verts[i].z = (s16)(s32)(((neg_sx_sinx * cos_y) + (sy * sin_y)) + item->pos.z);
            dst_verts[i].r = color_r;
            dst_verts[i].g = color_g;
            dst_verts[i].b = color_b;
            dst_verts[i].a = color_a;
        }
    } else if ((rot_mode & JFG_PART_ROT_MODE_X) != 0) {
        f32 cos_x = Cosf((s32)item->rot.x);
        f32 sin_x = Sinf((u32)(s32)item->rot.x);

        for (i = 0; i < verts_per_item; i++) {
            f32 sx = (f32)src_verts[i].x * item->scale;
            f32 sy = (f32)src_verts[i].y * item->scale;

            dst_verts[i].x = (s16)(s32)((sx * cos_x) + item->pos.x);
            dst_verts[i].y = (s16)(s32)(sy + item->pos.y);
            dst_verts[i].z = (s16)(s32)((-sx * sin_x) + item->pos.z);
            dst_verts[i].r = color_r;
            dst_verts[i].g = color_g;
            dst_verts[i].b = color_b;
            dst_verts[i].a = color_a;
        }
    } else {
        for (i = 0; i < verts_per_item; i++) {
            Vec3f local_pt;

            local_pt.x = (f32)src_verts[i].x * item->scale;
            local_pt.y = (f32)src_verts[i].y * item->scale;
            local_pt.z = 0.0f;
            pointListRPYTransform(1, &item->rot, &local_pt, &local_pt);

            dst_verts[i].x = (s16)(s32)(local_pt.x + item->pos.x);
            dst_verts[i].y = (s16)(s32)(local_pt.y + item->pos.y);
            dst_verts[i].z = (s16)(s32)(local_pt.z + item->pos.z);
            dst_verts[i].r = color_r;
            dst_verts[i].g = color_g;
            dst_verts[i].b = color_b;
            dst_verts[i].a = color_a;
        }
    }
}

void render_helper_27(BytePtr *dl_ptr, BytePtr *vtx_ptr, OpaquePtr batch_ctx_raw) {
    const JfgPartBatchCtx *batch_ctx = batch_ctx_raw;
    BytePtr dl_cursor;
    BytePtr vtx_cursor;
    BytePtr vtx_batch_start;
    const JfgPartItem *item;
    Wave3bMenuRenderJfgPartTexture *prev_tex = NULL;
    Wave3bMenuRenderJfgPartTexture *batch_tex;
    f32 prev_anim_frame = 0.0f;
    f32 batch_anim_frame;
    s16 prev_alpha = JFG_PART_ALPHA_DEFAULT;
    s16 batch_alpha;
    s32 tris_per_item;
    s32 verts_per_item;
    s32 dl_mode;
    s32 batch_vtx_count;
    s32 batch_tri_count;
    s32 idx;

    if ((batch_ctx == NULL) || (batch_ctx->active_count == 0)) {
        return;
    }

    dl_cursor = *dl_ptr;
    vtx_cursor = *vtx_ptr;
    item = batch_ctx->items;
    idx = 0;
    while ((idx < batch_ctx->num_items) && (item->kind == JFG_PART_KIND_INACTIVE)) {
        idx++;
        item++;
    }

    tris_per_item = batch_ctx->tris_per_item;
    verts_per_item = batch_ctx->verts_per_item;
    texDPTextureX(&dl_cursor, NULL, JFG_PART_TEX_FMT_MODE, 0);
    dl_mode = batch_ctx->dl_mode_40;
    partEmitGfxCmd(&dl_cursor, JFG_PART_DL_OP_SETPRIMCOLOR, 0xFFFFFFFFU);

    if (idx < batch_ctx->num_items) {
        batch_tex = item->tex;
        batch_anim_frame = item->anim_frame;
        batch_alpha = (s16)((item->alpha_packed >> 8) & 0xFF);
        vtx_batch_start = vtx_cursor;
        batch_vtx_count = 0;
        batch_tri_count = 0;

        while (idx < batch_ctx->num_items) {
            s16 item_alpha = (s16)(item->alpha_packed >> 8);
            s32 next_vtx_count = batch_vtx_count + verts_per_item;

            if ((item->kind != JFG_PART_KIND_INACTIVE)
                && (item->tex == batch_tex)
                && (item->anim_frame == batch_anim_frame)
                && (next_vtx_count < JFG_PART_VTX_BATCH_LIMIT)
                && ((item_alpha & 0xFF) == batch_alpha)) {
                u8 color_r;
                u8 color_g;
                u8 color_b;

                if ((item->flags_50 & JFG_PART_FLAG_MODULATE_RGB) != 0) {
                    u8 scale_rgb = item->color_scale;
                    color_r = (u8)((s32)(item->r * scale_rgb) >> 8);
                    color_g = (u8)((s32)(item->g * scale_rgb) >> 8);
                    color_b = (u8)((s32)(item->b * scale_rgb) >> 8);
                } else {
                    color_r = item->r;
                    color_g = item->g;
                    color_b = item->b;
                }

                batch_vtx_count = next_vtx_count;
                partTransformItemVerts(
                    partCursorAsVerts(vtx_cursor),
                    batch_ctx->template_verts,
                    verts_per_item,
                    item,
                    color_r,
                    color_g,
                    color_b,
                    (u8)item_alpha
                );
                if (verts_per_item > 0) {
                    vtx_cursor += (u32)verts_per_item * sizeof(JfgPartVertex);
                }

                item++;
                batch_tri_count += tris_per_item;
                idx++;
            } else {
                partEmitBatch(
                    &dl_cursor,
                    vtx_batch_start,
                    batch_vtx_count,
                    batch_tri_count,
                    batch_alpha,
                    &prev_alpha,
                    batch_tex,
                    &prev_tex,
                    batch_anim_frame,
                    &prev_anim_frame,
                    batch_ctx,
                    &dl_mode,
                    1
                );

                batch_vtx_count = 0;
                batch_tri_count = 0;
                while ((idx < batch_ctx->num_items) && (item->kind == JFG_PART_KIND_INACTIVE)) {
                    idx++;
                    item++;
                }

                if (idx < batch_ctx->num_items) {
                    batch_tex = item->tex;
                    batch_anim_frame = item->anim_frame;
                    batch_alpha = (s16)((item->alpha_packed >> 8) & 0xFF);
                    vtx_batch_start = vtx_cursor;
                }
            }
        }

        if (batch_tri_count != 0) {
            partEmitBatch(
                &dl_cursor,
                vtx_batch_start,
                batch_vtx_count,
                batch_tri_count,
                batch_alpha,
                &prev_alpha,
                batch_tex,
                &prev_tex,
                batch_anim_frame,
                &prev_anim_frame,
                batch_ctx,
                &dl_mode,
                0
            );
        }

        partEmitGfxCmd(&dl_cursor, JFG_PART_DL_OP_RDPPIPESYNC, 0U);
    }

    *dl_ptr = dl_cursor;
    *vtx_ptr = vtx_cursor;
}
