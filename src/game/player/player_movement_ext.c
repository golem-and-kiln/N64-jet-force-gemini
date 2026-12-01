/* Jet Force Gemini hit-model shadow polygon collection, clipping, and shared-vertex emission. */

#include "game_api.h"
#include "subsystems/wave4a_player_b10.h"

void player_helper_12(BytePtr *shadow_ctx_raw, f32 *clip_quad) {
    JfgShadowQueryState *shadow_ctx = jfgShadowQueryFromRaw(shadow_ctx_raw);
    const JfgHitModelObj *caster_obj = jfgShadowEntityAsHitObj(shadow_ctx->obj_word);
    f32 query_min_x = caster_obj->pos.x - JFG_SHADOW_QUERY_BOX_HALF;
    f32 query_min_z = caster_obj->pos.z - JFG_SHADOW_QUERY_BOX_HALF;
    f32 query_max_x = caster_obj->pos.x + JFG_SHADOW_QUERY_BOX_HALF;
    f32 query_max_z = caster_obj->pos.z + JFG_SHADOW_QUERY_BOX_HALF;
    s32 hit_model_count = 0;
    const s32 *hit_models = jfgShadowGetHitModels(&hit_model_count);
    s32 cand_indices[JFG_SHADOW_MAX_CANDIDATES];
    f32 cand_dist_sq[JFG_SHADOW_MAX_CANDIDATES];
    s32 cand_count = 0;
    s32 hit_idx;
    s32 cand_idx;

    for (hit_idx = 0; hit_idx < hit_model_count; hit_idx++) {
        const JfgHitModelObj *hit_obj = jfgShadowEntityAsHitObj(hit_models[hit_idx]);
        const JfgHitModelHeader *hit_hdr = jfgShadowHitObjHeader(hit_obj);
        const JfgHitModelBounds *bounds;
        s32 overlaps = 1;

        if ((hit_hdr->flags & JFG_SHADOW_HIT_FLAG_ACTIVE) == 0U) {
            continue;
        }

        bounds = jfgShadowHitObjBounds(hit_obj);
        if (bounds == NULL) {
            continue;
        }

        if (((query_min_x < bounds->min_x) && (query_max_x < bounds->min_x)) ||
            ((bounds->max_x < query_min_x) && (bounds->max_x < query_max_x))) {
            overlaps = 0;
        }
        if (((query_min_z < bounds->min_z) && (query_max_z < bounds->min_z)) ||
            ((bounds->max_z < query_min_z) && (bounds->max_z < query_max_z))) {
            overlaps = 0;
        }

        if (overlaps != 0) {
            f32 dx = ((bounds->max_x - bounds->min_x) * 0.5f) - caster_obj->pos.x;
            f32 dz = ((bounds->max_z - bounds->min_z) * 0.5f) - caster_obj->pos.z;
            s32 insert_idx = cand_count;

            cand_indices[cand_count] = hit_idx;
            cand_dist_sq[cand_count] = (dx * dx) + (dz * dz);

            while ((insert_idx > 0) && (cand_dist_sq[insert_idx] < cand_dist_sq[insert_idx - 1])) {
                f32 swap_dist = cand_dist_sq[insert_idx];
                s32 swap_idx = cand_indices[insert_idx];

                cand_dist_sq[insert_idx] = cand_dist_sq[insert_idx - 1];
                cand_dist_sq[insert_idx - 1] = swap_dist;
                cand_indices[insert_idx] = cand_indices[insert_idx - 1];
                cand_indices[insert_idx - 1] = swap_idx;
                insert_idx--;
            }

            cand_count++;
            if (cand_count >= JFG_SHADOW_MAX_CANDIDATES) {
                break;
            }
        }
    }

    for (cand_idx = 0; cand_idx < cand_count; cand_idx++) {
        s32 hit_obj_word = hit_models[cand_indices[cand_idx]];
        JfgShadowHitTri *hit_tris = jfgShadowGetHitTris();
        JfgShadowPlaneEq *hit_planes = jfgShadowGetHitPlanes();
        JfgShadowSharedVert *shared_verts = jfgShadowGetSharedVerts();
        JfgShadowPolyRecord *poly_records = jfgShadowGetPolyRecords();
        s32 tri_count;
        s32 tri_idx;

        if (hit_obj_word == shadow_ctx->obj_word) {
            continue;
        }

        tri_count = jfgShadowQueryHitModel(
            hit_obj_word,
            hit_tris,
            &hit_planes[gEngineStateVar_142],
            shadow_ctx->box_min_x,
            shadow_ctx->box_min_z,
            shadow_ctx->box_max_x,
            shadow_ctx->box_max_z
        );

        for (tri_idx = 0; tri_idx < tri_count; tri_idx++) {
            const JfgShadowHitTri *tri = &hit_tris[tri_idx];
            JfgShadowPlaneEq *plane = &hit_planes[gEngineStateVar_142 + tri_idx];
            s16 min_y = tri->y0;
            s16 max_y = tri->y0;
            JfgShadowClipVtx poly_verts[JFG_SHADOW_CLIP_VTX_CAP] = {0};
            s8 clipped_count;

            if (tri->y1 < min_y) {
                min_y = tri->y1;
            } else if (max_y < tri->y1) {
                max_y = tri->y1;
            }
            if (tri->y2 < min_y) {
                min_y = tri->y2;
            } else if (max_y < tri->y2) {
                max_y = tri->y2;
            }

            if ((shadow_ctx->max_y < min_y) || (max_y < shadow_ctx->min_y)) {
                continue;
            }

            poly_verts[0].x = (f32)tri->x0;
            poly_verts[0].z = (f32)tri->z0;
            poly_verts[0].shared_idx = -1;
            poly_verts[1].x = (f32)tri->x1;
            poly_verts[1].z = (f32)tri->z1;
            poly_verts[1].shared_idx = -1;
            poly_verts[2].x = (f32)tri->x2;
            poly_verts[2].z = (f32)tri->z2;
            poly_verts[2].shared_idx = -1;

            shadow_ctx->plane_word = jfgPlayerOpaqueToWord(plane);
            if (plane->b <= JFG_SHADOW_PLANE_MIN_NY) {
                continue;
            }

            if (shadow_ctx->ground_check_height > 0.0f) {
                shadowYHeight(shadow_ctx, poly_verts);
            }

            clipped_count = player_helper_13(
                shadow_ctx_raw,
                JFG_SHADOW_CLIP_INIT_VERTS,
                jfgShadowClipVertsAsF32(poly_verts),
                JFG_SHADOW_CLIP_EDGE_COUNT,
                clip_quad
            );

            if (clipped_count >= 3) {
                JfgShadowPolyRecord *rec = &poly_records[gEngineStateVar_137];
                s32 vert_idx;

                rec->interp_mask = 0U;
                for (vert_idx = 0; vert_idx < (s32)clipped_count; vert_idx++) {
                    s16 shared_idx = poly_verts[vert_idx].shared_idx;

                    if (shared_idx >= 0) {
                        rec->vtx_indices[vert_idx] = (u8)shared_idx;
                        rec->interp_mask = (u8)(rec->interp_mask | (1U << vert_idx));
                    } else {
                        s32 shared_count = gEngineStateVar_133;
                        s32 match_idx = -1;
                        s32 search_idx;

                        for (search_idx = 0; search_idx < shared_count; search_idx++) {
                            if ((shared_verts[search_idx].x == poly_verts[vert_idx].x) &&
                                (shared_verts[search_idx].z == poly_verts[vert_idx].z)) {
                                match_idx = search_idx;
                                break;
                            }
                        }

                        if (match_idx == -1) {
                            if (shared_count >= JFG_SHADOW_SHARED_VERT_CAP) {
                                shared_count = JFG_SHADOW_SHARED_VERT_CAP - 1;
                                gEngineStateVar_133 = shared_count;
                            }
                            shared_verts[shared_count].x = poly_verts[vert_idx].x;
                            shared_verts[shared_count].z = poly_verts[vert_idx].z;
                            shared_verts[shared_count].plane_word = shadow_ctx->plane_word;
                            gEngineStateVar_133 = shared_count + 1;
                            rec->vtx_indices[vert_idx] = (u8)shared_count;
                        } else {
                            rec->vtx_indices[vert_idx] = (u8)match_idx;
                        }
                    }
                }

                rec->vtx_count = (u8)clipped_count;
                rec->poly_flags = 0;
                gEngineStateVar_137 += 1;
            }
        }

        gEngineStateVar_142 += tri_count;
    }
}
