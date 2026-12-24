/* Object shadow quad construction, track block traversal, and triangle projection staging. */

#include "game_api.h"
#include "subsystems/wave4a_player_b11.h"

void player_helper_10(OpaquePtr obj_raw, OpaquePtr dir_raw, f32 *shadow_raw) {
    JfgPlayerShadowObj *obj = obj_raw;
    const JfgPlayerShadowDir *dir = dir_raw;
    JfgPlayerShadowInfo *shadow = shadowInfoFromF32Ptr(shadow_raw);
    JfgShadowProjCtx proj_ctx;
    Wave4aPlayerJfgShadowVert2D shadow_quad[4];
    s32 block_indices[64];
    s32 *slab_counts = shadowGetSlabCounts();
    JfgShadowTrack *track;
    f32 alpha;
    f32 half_ext;
    f32 proj_len_scale;
    f32 fade_dist;
    s32 pos_y_int;
    s32 block_count;
    s32 emitted_ok;
    s32 i;
    s16 model_id;

    proj_ctx.obj = obj;
    proj_ctx.y_offset = JFG_SHADOW_BASE_Y_OFFSET;
    shadow->batch_indices[shadow->active_shadows] = (s16)gEngineDataVar_88;

    pos_y_int = (s32)obj->pos.y;
    proj_ctx.texture = shadowTexFromWord(shadow->texture);
    proj_ctx.min_y = (s16)(obj->obj_def->shadow_min_y + pos_y_int);
    proj_ctx.max_y = (s16)(obj->obj_def->shadow_max_y + pos_y_int);

    if (obj->obj_type != JFG_SHADOW_OBJ_TYPE_PLAYER) {
        f32 abs_speed = obj->speed_30;
        f32 excess_speed;

        if (abs_speed < 0.0f) {
            abs_speed = -abs_speed;
        }
        excess_speed = abs_speed - 250.0f;
        if (excess_speed < 0.0f) {
            excess_speed = 0.0f;
        }
        if (excess_speed > 1024.0f) {
            excess_speed = 1024.0f;
        }
        proj_ctx.y_offset += excess_speed * gEngineDataVar_638;
    }

    alpha = shadow->alpha;
    half_ext = alpha * 10.0f;
    proj_ctx.half_width = half_ext;
    proj_ctx.half_height = half_ext;
    proj_len_scale = 1.0f;

    if (dir != NULL) {
        f32 cos_pitch = Cosf((s32)dir->pitch);

        if (cos_pitch > 0.0f) {
            f32 sin_pitch = Sinf((u32)(s32)dir->pitch);
            f32 pitch_ratio;

            if (sin_pitch != 0.0f) {
                pitch_ratio = cos_pitch / sin_pitch;
                if (pitch_ratio > 2.0f) {
                    pitch_ratio = 2.0f;
                }
            } else {
                pitch_ratio = 2.0f;
            }
            proj_len_scale += (0.25f * pitch_ratio * (f32)(u32)shadow->height_0E) / proj_ctx.half_height;
        }
    }

    proj_ctx.proj_height = proj_len_scale * proj_ctx.half_height;
    proj_ctx.area_extent = 2.0f * proj_ctx.half_width * (proj_ctx.half_height + proj_ctx.proj_height);

    fade_dist = (f32)obj->obj_def->shadow_min_y * 0.125f;
    if (fade_dist < 0.0f) {
        fade_dist = -fade_dist;
    }
    proj_ctx.fade_start_dist = fade_dist;
    proj_ctx.fade_range = 7.0f * fade_dist;
    proj_ctx.ground_y_offset = JFG_SHADOW_DEFAULT_GROUND_Y;
    proj_ctx.inv_scale_factor = 144.0f / alpha;

    for (i = 0; i < 4; i++) {
        shadow_quad[i].x = obj->pos.x;
        shadow_quad[i].z = obj->pos.z;
    }

    if (dir != NULL) {
        f32 sin_yaw = Sinf((u32)(s32)dir->yaw);
        f32 cos_yaw = Cosf((s32)dir->yaw);
        f32 dx_w = proj_ctx.half_width * cos_yaw;
        f32 dz_w = proj_ctx.half_width * sin_yaw;
        f32 dx_h = proj_ctx.half_height * cos_yaw;
        f32 dz_h = proj_ctx.half_height * sin_yaw;
        f32 dx_p = proj_ctx.proj_height * cos_yaw;
        f32 dz_p = proj_ctx.proj_height * sin_yaw;

        shadow_quad[0].x += -dx_w - dz_h;
        shadow_quad[0].z += dz_w - dx_h;
        shadow_quad[1].x += dx_w - dz_h;
        shadow_quad[1].z += -dx_h - dz_w;
        shadow_quad[2].x += dx_w + dz_p;
        shadow_quad[2].z += dx_p - dz_w;
        shadow_quad[3].x += -dx_w + dz_p;
        shadow_quad[3].z += dx_p + dz_w;
    } else {
        shadow_quad[0].x += proj_ctx.half_width;
        shadow_quad[0].z += proj_ctx.half_height;
        shadow_quad[1].x -= proj_ctx.half_width;
        shadow_quad[1].z += proj_ctx.half_height;
        shadow_quad[2].x -= proj_ctx.half_width;
        shadow_quad[2].z -= proj_ctx.half_height;
        shadow_quad[3].x += proj_ctx.half_width;
        shadow_quad[3].z -= proj_ctx.half_height;
    }

    shadowBoundingBox(
        4,
        shadow_quad,
        &proj_ctx.min_x,
        &proj_ctx.min_z,
        &proj_ctx.max_x,
        &proj_ctx.max_z
    );

    block_count = trackGetCubeBlockList(
        block_indices,
        (s16)(s32)proj_ctx.min_x,
        (s32)proj_ctx.min_y,
        (s16)(s32)proj_ctx.min_z,
        (s16)(s32)proj_ctx.max_x,
        proj_ctx.max_y,
        (s16)(s32)proj_ctx.max_z
    );

    gEngineStateVar_137 = 0;
    gEngineStateVar_133 = 0;
    for (i = 0; i < JFG_SHADOW_SLAB_COUNT; i++) {
        slab_counts[i] = 0;
    }
    gEngineStateVar_143 = -1;
    gEngineStateVar_144 = -1;
    gEngineStateVar_142 = 0;

    model_id = obj->model_id;
    gEngineDataVar_93 = ((model_id >= JFG_SHADOW_MODEL_SPECIAL_MIN) &&
                         (model_id <= JFG_SHADOW_MODEL_SPECIAL_MAX)) ? 1 : 0;

    track = shadowGetTrack();
    for (i = 0; i < block_count; i++) {
        s32 block_idx = block_indices[i];

        if (block_idx >= 0) {
            s32 xz_mask = shadowGetXZCompareMask(
                &track->block_dims[block_idx],
                (s16)(s32)proj_ctx.min_x,
                (s16)(s32)proj_ctx.min_z,
                (s16)(s32)proj_ctx.max_x,
                (s32)proj_ctx.max_z
            );

            player_helper_11(
                shadowProjCtxAsBytesPtr(&proj_ctx),
                shadowVerts2DAsF32Ptr(shadow_quad),
                &track->blocks[block_idx],
                xz_mask
            );
        }
    }

    player_helper_12(shadowProjCtxAsBytesPtr(&proj_ctx), shadowVerts2DAsF32Ptr(shadow_quad));

    emitted_ok = 1;
    if (gEngineStateVar_137 > 0) {
        shadowMakeYs(
            gEngineStateVar_133,
            shadowGetBaseVerts(),
            slab_counts,
            shadowGetClipVertsFlat()
        );
        if (player_helper_14(shadowProjCtxAsBytesPtr(&proj_ctx), dir_raw, shadow_raw) == 0) {
            emitted_ok = 0;
        }
    }

    shadow->batch_indices[shadow->active_shadows + 3] = (s16)gEngineDataVar_88;
    if (emitted_ok != 0) {
        shadow->active_shadows++;
    }
}

void player_helper_11(
    BytePtr *proj_ctx_raw,
    f32 *quad_verts_raw,
    OpaquePtr block_raw,
    s32 xz_mask
) {
    JfgShadowProjCtx *proj_ctx = shadowProjCtxFromBytesPtr(proj_ctx_raw);
    const JfgShadowTrackBlock *block = block_raw;
    Wave4aPlayerJfgShadowVertPlane *base_verts = shadowGetBaseVerts();
    JfgShadowPoly *polys = shadowGetPolys();
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < (s32)block->batch_count; batch_idx++) {
        const JfgShadowTrackBatch *batch = &block->batches[batch_idx];
        u32 batch_flags = batch->flags;
        const JfgShadowTrackVtx *batch_verts;
        s32 tri_start;
        s32 tri_end;
        s32 poly_group;
        s32 tri_idx;

        if (gEngineDataVar_93 != 0) {
            if ((batch_flags & JFG_SHADOW_BATCH_MASK_SPECIAL) == 0U) {
                continue;
            }
        } else if ((batch_flags & JFG_SHADOW_BATCH_MASK_NORMAL) != 0U) {
            continue;
        }

        tri_start = (s32)batch->tri_start;
        tri_end = (s32)block->batches[batch_idx + 1].tri_start;
        poly_group = (s32)((batch_flags >> 22) & 7U);
        batch_verts = &block->verts[batch->vtx_base];

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            u32 tri_mask = block->tri_xz_masks[tri_idx] & (u32)xz_mask;
            s32 plane_idx;
            const Wave4aPlayerJfgShadowPlane *plane;
            const JfgShadowTrackTri *tri;
            s16 min_tri_y;
            s16 max_tri_y;
            JfgShadowPolyClipVtx tri_poly[3];
            s8 clipped_count;
            JfgShadowPoly *out_poly;
            s32 v_idx;
            s32 k;

            if (((tri_mask & 0xFFFFU) == 0U) || ((tri_mask >> 16) == 0U)) {
                continue;
            }

            plane_idx = (s32)block->tri_plane_refs[tri_idx].plane_idx;
            plane = &block->planes[plane_idx];
            if (!(plane->b > JFG_SHADOW_FLOOR_NORMAL_MIN_Y)) {
                continue;
            }

            tri = &block->tris[tri_idx];
            min_tri_y = batch_verts[tri->v_idx[0]].y;
            max_tri_y = min_tri_y;
            for (k = 1; k < 3; k++) {
                s16 vy = batch_verts[tri->v_idx[k]].y;

                if (vy < min_tri_y) {
                    min_tri_y = vy;
                } else if (vy > max_tri_y) {
                    max_tri_y = vy;
                }
            }

            if ((proj_ctx->max_y < min_tri_y) || (max_tri_y < proj_ctx->min_y)) {
                continue;
            }

            for (k = 0; k < 3; k++) {
                const JfgShadowTrackVtx *tv = &batch_verts[tri->v_idx[k]];

                tri_poly[k].x = (f32)tv->x;
                tri_poly[k].y = 0.0f;
                tri_poly[k].z = (f32)tv->z;
                tri_poly[k].pad_0C = 0;
                tri_poly[k].clip_vert_idx = -1;
            }

            if (shadowBoxPolyOverlap(
                    proj_ctx->min_x,
                    proj_ctx->min_z,
                    proj_ctx->max_x,
                    proj_ctx->max_z,
                    3,
                    tri_poly
                ) == 0) {
                continue;
            }

            proj_ctx->plane_word = shadowPlaneToWord(plane);
            if (proj_ctx->fade_start_dist > 0.0f) {
                shadowYHeight(proj_ctx, tri_poly);
            }

            clipped_count = player_helper_13(
                proj_ctx_raw,
                3,
                shadowClipVertsAsF32Ptr(tri_poly),
                4,
                quad_verts_raw
            );
            if (clipped_count < 3) {
                continue;
            }

            out_poly = &polys[gEngineStateVar_137];
            out_poly->clipped_mask = 0U;

            for (v_idx = 0; v_idx < (s32)clipped_count; v_idx++) {
                s16 clip_idx = tri_poly[v_idx].clip_vert_idx;

                if (clip_idx >= 0) {
                    out_poly->vert_indices[v_idx] = (u8)clip_idx;
                    out_poly->clipped_mask |= (u8)(1U << v_idx);
                } else {
                    s32 base_count = gEngineStateVar_133;
                    s32 found_base = -1;

                    for (k = 0; (k < base_count) && (found_base == -1); k++) {
                        if ((base_verts[k].x == tri_poly[v_idx].x) &&
                            (base_verts[k].z == tri_poly[v_idx].z)) {
                            found_base = k;
                        }
                    }

                    if (found_base == -1) {
                        if (base_count >= JFG_SHADOW_MAX_BASE_VERTS) {
                            gEngineStateVar_133 = JFG_SHADOW_MAX_BASE_VERTS - 1;
                            base_count = JFG_SHADOW_MAX_BASE_VERTS - 1;
                        }
                        base_verts[base_count].x = tri_poly[v_idx].x;
                        base_verts[base_count].z = tri_poly[v_idx].z;
                        base_verts[base_count].plane_word = proj_ctx->plane_word;
                        gEngineStateVar_133 = base_count + 1;
                        out_poly->vert_indices[v_idx] = (u8)base_count;
                    } else {
                        out_poly->vert_indices[v_idx] = (u8)found_base;
                    }
                }
            }

            out_poly->vtx_count = (u8)clipped_count;
            out_poly->group_idx = (s16)poly_group;
            gEngineStateVar_137++;

            if ((gEngineStateVar_143 >= 0) && (poly_group != gEngineStateVar_143)) {
                gEngineStateVar_144 = 0;
            }
            gEngineStateVar_143 = poly_group;
        }
    }
}
