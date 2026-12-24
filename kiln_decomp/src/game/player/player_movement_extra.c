/* 2D shadow polygon clipping against the projected shadow quad and shadow mesh vertex/triangle emission. */

#include "game_api.h"
#include "subsystems/wave4a_player_b11.h"

s8 player_helper_13(
    BytePtr *proj_ctx_raw,
    s8 poly_vtx_count,
    f32 *poly_verts_raw,
    s32 clip_vtx_count,
    f32 *clip_verts_raw
) {
    JfgShadowProjCtx *proj_ctx = shadowProjCtxFromBytesPtr(proj_ctx_raw);
    JfgShadowPolyClipVtx *poly_verts = shadowClipVertsFromF32Ptr(poly_verts_raw);
    const Wave4aPlayerJfgShadowVert2D *clip_verts = shadowVerts2DFromF32Ptr(clip_verts_raw);
    JfgShadowPolyClipVtx scratch_verts[JFG_SHADOW_MAX_POLY_CLIP_VERTS];
    JfgShadowPolyClipVtx *src_verts = poly_verts;
    JfgShadowPolyClipVtx *dst_verts = scratch_verts;
    s32 *slab_counts = shadowGetSlabCounts();
    s32 cur_count = (s32)poly_vtx_count;
    s32 edge_idx;

    for (edge_idx = 0; (edge_idx < clip_vtx_count) && (cur_count >= 3); edge_idx++) {
        s32 next_edge_idx = (edge_idx + 1 < clip_vtx_count) ? (edge_idx + 1) : 0;
        f32 x0 = clip_verts[edge_idx].x;
        f32 z0 = clip_verts[edge_idx].z;
        f32 x1 = clip_verts[next_edge_idx].x;
        f32 z1 = clip_verts[next_edge_idx].z;
        f32 nx = -(x1 - x0);
        f32 nz = z1 - z0;
        f32 edge_d = (x0 < x1) ? -((z0 * nx) + (nz * x0)) : -((z1 * nx) + (nz * x1));
        JfgShadowClipVert *slab_verts = shadowGetSlabVerts(edge_idx);
        s32 out_count = 0;
        s32 v_idx;

        for (v_idx = 0; v_idx < cur_count; v_idx++) {
            s32 next_v_idx = (v_idx + 1 < cur_count) ? (v_idx + 1) : 0;
            const JfgShadowPolyClipVtx *va = &src_verts[v_idx];
            const JfgShadowPolyClipVtx *vb = &src_verts[next_v_idx];
            f32 dist_a = (va->z * nx) + (nz * va->x) + edge_d;
            f32 dist_b = (vb->z * nx) + (nz * vb->x) + edge_d;

            if (((dist_a >= 0.0f) && (dist_b < 0.0f)) ||
                ((dist_a < 0.0f) && (dist_b >= 0.0f))) {
                s32 slab_count = slab_counts[edge_idx];
                s16 found_idx = -1;
                const JfgShadowClipVert *matched_vert = NULL;
                s32 k;

                for (k = 0; k < slab_count; k++) {
                    const JfgShadowClipVert *cv = &slab_verts[k];
                    if (((cv->edge_x0 == va->x) && (cv->edge_z0 == va->z) &&
                         (cv->edge_x1 == vb->x) && (cv->edge_z1 == vb->z)) ||
                        ((cv->edge_x0 == vb->x) && (cv->edge_z0 == vb->z) &&
                         (cv->edge_x1 == va->x) && (cv->edge_z1 == vb->z))) {
                        found_idx = (s16)((edge_idx << 5) + k);
                        matched_vert = cv;
                        break;
                    }
                }

                if (found_idx >= 0) {
                    dst_verts[out_count].clip_vert_idx = found_idx;
                    dst_verts[out_count].x = matched_vert->x;
                    dst_verts[out_count].z = matched_vert->z;
                    out_count++;
                    if (out_count >= JFG_SHADOW_MAX_POLY_CLIP_VERTS) {
                        return 0;
                    }
                } else {
                    f32 t = dist_a / (dist_a - dist_b);
                    f32 ix = ((vb->x - va->x) * t) + va->x;
                    f32 iz = ((vb->z - va->z) * t) + va->z;
                    JfgShadowClipVert *new_cv = &slab_verts[slab_count];

                    dst_verts[out_count].x = ix;
                    dst_verts[out_count].z = iz;
                    dst_verts[out_count].clip_vert_idx = (s16)((edge_idx << 5) + slab_count);

                    new_cv->edge_x0 = va->x;
                    new_cv->edge_z0 = va->z;
                    new_cv->edge_x1 = vb->x;
                    new_cv->edge_z1 = vb->z;
                    new_cv->x = ix;
                    new_cv->z = iz;
                    new_cv->plane_word = proj_ctx->plane_word;

                    out_count++;
                    if (out_count >= JFG_SHADOW_MAX_POLY_CLIP_VERTS) {
                        return 0;
                    }
                    slab_counts[edge_idx]++;
                }
            }

            if (dist_b <= 0.0f) {
                dst_verts[out_count].clip_vert_idx = vb->clip_vert_idx;
                dst_verts[out_count].x = vb->x;
                dst_verts[out_count].z = vb->z;
                out_count++;
                if (out_count >= JFG_SHADOW_MAX_POLY_CLIP_VERTS) {
                    return 0;
                }
            }
        }

        {
            JfgShadowPolyClipVtx *prev_src = src_verts;
            src_verts = dst_verts;
            dst_verts = prev_src;
            cur_count = out_count;
        }
    }

    if (cur_count < 3) {
        return 0;
    }

    if (src_verts != poly_verts) {
        s32 idx;
        for (idx = 0; idx < cur_count; idx++) {
            poly_verts[idx].x = src_verts[idx].x;
            poly_verts[idx].z = src_verts[idx].z;
            poly_verts[idx].clip_vert_idx = src_verts[idx].clip_vert_idx;
        }
    }

    return (s8)cur_count;
}

s32 player_helper_14(BytePtr *proj_ctx_raw, OpaquePtr dir_raw, f32 *shadow_raw) {
    JfgShadowProjCtx *proj_ctx = shadowProjCtxFromBytesPtr(proj_ctx_raw);
    const JfgPlayerShadowDir *dir = dir_raw;
    const JfgPlayerShadowInfo *shadow = shadowInfoFromF32Ptr(shadow_raw);
    const JfgPlayerShadowObj *obj = proj_ctx->obj;
    const JfgPlayerShadowTex *tex = proj_ctx->texture;
    const Wave4aPlayerJfgShadowVertPlane *base_verts = shadowGetBaseVerts();
    const JfgShadowClipVert *clip_verts = shadowGetClipVertsFlat();
    const JfgShadowPoly *polys = shadowGetPolys();
    JfgShadowOutVtx *vtx_buf = shadowGetOutVtxBuf();
    Wave4aPlayerJfgShadowOutTri *tri_buf = shadowGetOutTriBuf();
    JfgShadowOutBatch *batch_buf = shadowGetOutBatchBuf();
    f32 sin_yaw;
    f32 cos_yaw;
    f32 half_width;
    f32 half_height;
    f32 fade_start_dist;
    f32 u_scale;
    f32 v_scale;
    f32 alpha_f = 255.0f;
    s32 alpha;
    s32 vtx_count;
    s32 tri_count;
    s32 batch_count;
    s32 batch_vtx_base = JFG_SHADOW_INITIAL_VTX_COUNT;
    s32 poly_idx;
    u32 uv_coords[64];

    if ((shadow->flags_0C & JFG_SHADOW_FLAG_NO_ROTATE) != 0U) {
        cos_yaw = 1.0f;
        sin_yaw = 0.0f;
    } else if (dir != NULL) {
        sin_yaw = Sinf((u32)(s32)dir->yaw);
        cos_yaw = Cosf((s32)dir->yaw);
    } else {
        sin_yaw = Sinf((u32)(s32)obj->rot.x);
        cos_yaw = Cosf((s32)obj->rot.x);
    }

    half_width = proj_ctx->half_width;
    half_height = proj_ctx->half_height;
    fade_start_dist = proj_ctx->fade_start_dist;
    u_scale = (f32)(tex->width << 4) / half_width;
    v_scale = (f32)(tex->height << 5) / (half_height + proj_ctx->proj_height);

    if (fade_start_dist > 0.0f) {
        f32 height_above = obj->pos.y - proj_ctx->ground_y_offset;

        if (fade_start_dist < height_above) {
            alpha_f = 255.0f * (1.0f - ((height_above - fade_start_dist) / proj_ctx->fade_range));
            if (alpha_f < 0.0f) {
                alpha_f = 0.0f;
            }
        }

        if (height_above > 0.0f) {
            f32 scale_adj = (height_above / obj->obj_def->height_fade_scale) + 1.0f;
            u_scale *= scale_adj;
            half_width /= scale_adj;
            v_scale *= scale_adj;
            half_height /= scale_adj;
        }
    }

    alpha = (s32)(alpha_f * gEngineStateVar_141);
    if (dir != NULL) {
        alpha = (dir->intensity * alpha) >> 8;
    }

    vtx_count = gEngineDataVar_86;
    tri_count = gEngineDataVar_87;
    batch_count = gEngineDataVar_88;

    for (poly_idx = 0; poly_idx < gEngineStateVar_137; poly_idx++) {
        const JfgShadowPoly *poly = &polys[poly_idx];
        s32 vtx_in_poly = (s32)poly->vtx_count;
        u32 clipped_mask = poly->clipped_mask;
        s32 v_idx;

        if ((vtx_in_poly + batch_vtx_base) >= JFG_SHADOW_BATCH_MAX_VERTS) {
            JfgShadowOutBatch *batch = &batch_buf[batch_count];
            batch->texture = shadowTexToWord(proj_ctx->texture);
            batch->tri_offset = (s16)tri_count;
            batch->vtx_offset = (s16)vtx_count;
            batch_count++;
            batch_vtx_base = 0;
        }

        if (batch_count >= gEngineStateVar_147) {
            return 0;
        }

        for (v_idx = 0; v_idx < vtx_in_poly; v_idx++) {
            f32 vx;
            f32 vy;
            f32 vz;
            f32 dx;
            f32 dz;
            f32 local_x;
            f32 local_z;
            s32 u_fixed;
            s32 v_fixed;
            JfgShadowOutVtx *out_vtx = &vtx_buf[vtx_count];

            if ((clipped_mask & 1U) != 0U) {
                const JfgShadowClipVert *cv = &clip_verts[poly->vert_indices[v_idx]];
                vx = cv->x;
                vy = cv->y;
                vz = cv->z;
            } else {
                const Wave4aPlayerJfgShadowVertPlane *bv = &base_verts[poly->vert_indices[v_idx]];
                vx = bv->x;
                vy = bv->y;
                vz = bv->z;
            }
            clipped_mask >>= 1;

            out_vtx->x = (s16)(s32)vx;
            out_vtx->y = (s16)(s32)(proj_ctx->y_offset + vy);
            out_vtx->z = (s16)(s32)vz;
            out_vtx->r = 0xFFU;
            out_vtx->g = 0xFFU;
            out_vtx->b = 0xFFU;
            out_vtx->a = (u8)alpha;
            vtx_count++;

            if (vtx_count >= gEngineStateVar_145) {
                return 0;
            }

            dx = vx - obj->pos.x;
            dz = vz - obj->pos.z;
            local_x = (dx * cos_yaw) - (dz * sin_yaw);
            local_z = (dz * cos_yaw) + (dx * sin_yaw);
            u_fixed = (s32)((local_x + half_width) * u_scale);
            v_fixed = (s32)((local_z + half_height) * v_scale);
            uv_coords[v_idx] = ((u32)v_fixed & 0xFFFFU) | ((u32)u_fixed << 16);
        }

        if ((vtx_in_poly - 1) >= 2) {
            s32 tri_idx;
            s32 v1_idx = batch_vtx_base + 1;
            s32 v2_idx = v1_idx + 1;

            for (tri_idx = 1; tri_idx < (vtx_in_poly - 1); tri_idx++) {
                Wave4aPlayerJfgShadowOutTri *out_tri = &tri_buf[tri_count];

                out_tri->flags = 0U;
                out_tri->v0 = (u8)v1_idx;
                out_tri->v1 = (u8)v2_idx;
                out_tri->v2 = (u8)batch_vtx_base;
                out_tri->uv0 = uv_coords[tri_idx];
                out_tri->uv1 = uv_coords[tri_idx + 1];
                out_tri->uv2 = uv_coords[0];
                tri_count++;

                if (tri_count >= gEngineStateVar_146) {
                    return 0;
                }

                v1_idx++;
                v2_idx++;
            }
        }

        batch_vtx_base += vtx_in_poly;
    }

    gEngineDataVar_86 = vtx_count;
    gEngineDataVar_87 = tri_count;
    gEngineDataVar_88 = batch_count;
    return 1;
}
