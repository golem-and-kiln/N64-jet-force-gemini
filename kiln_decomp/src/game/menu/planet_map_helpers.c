/* Builds the spatial collision polylist from nearby objects and model triangle masks. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b07.h"

static s32 hitAabbAxisOverlaps(f32 query_min, f32 query_max, f32 obj_min, f32 obj_max) {
    if ((query_min < obj_min) && (query_max < obj_min)) {
        return 0;
    }
    if ((obj_max < query_min) && (obj_max < query_max)) {
        return 0;
    }
    return 1;
}

static s32 hitAabbOverlaps(const Vec3f *query_min, const Vec3f *query_max, const Vec3f *obj_min, const Vec3f *obj_max) {
    if (!hitAabbAxisOverlaps(query_min->x, query_max->x, obj_min->x, obj_max->x)) {
        return 0;
    }
    if (!hitAabbAxisOverlaps(query_min->y, query_max->y, obj_min->y, obj_max->y)) {
        return 0;
    }
    if (!hitAabbAxisOverlaps(query_min->z, query_max->z, obj_min->z, obj_max->z)) {
        return 0;
    }
    return 1;
}

void hitMakePolylist(OpaquePtr box_min_raw, OpaquePtr box_max_raw, s32 exclude_flags, s32 include_flags, s32 ignore_obj_id) {
    const Vec3f *box_min = box_min_raw;
    const Vec3f *box_max = box_max_raw;
    JfgHitLevelLimits *level_limits = hitGetLevelLimits();
    JfgHitObj **candidate_objs = hitGetCandidateObjects();
    OpaquePtr *polylist = hitGetPolylist();
    s16 *polylist_groups = hitGetPolylistGroupIndices();
    s16 *polylist_tris = hitGetPolylistTriIndices();
    JfgHitObj *matched_objs[JFG_HIT_MAX_MATCHED_OBJS];
    f32 matched_dists[JFG_HIT_MAX_MATCHED_OBJS];
    s32 compare_masks[JFG_HIT_MAX_MATCHED_OBJS];
    s32 matched_count = 0;
    s32 all_mode;
    s32 obj_idx;
    s32 match_idx;

    for (obj_idx = 0; obj_idx < gEngineStateVar_581; obj_idx++) {
        JfgHitObj *obj = candidate_objs[obj_idx];
        JfgHitRenderState *render_state;

        if (hitObjMatchesRawId(obj, ignore_obj_id)) {
            continue;
        }
        if ((obj->physics->hit_enabled_flags & JFG_HIT_PHYS_ENABLED_BIT) == 0U) {
            continue;
        }

        render_state = obj->render_state;
        if (hitAabbOverlaps(box_min, box_max, &render_state->bbox_min, &render_state->bbox_max) &&
            (matched_count < JFG_HIT_MAX_MATCHED_OBJS)) {
            f32 dx = render_state->bbox_min.x - box_min->x;
            f32 dy = render_state->bbox_min.y - box_min->y;
            f32 dz = render_state->bbox_min.z - box_min->z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
            s32 insert_idx = matched_count;

            matched_objs[insert_idx] = obj;
            matched_dists[insert_idx] = dist_sq;
            while ((insert_idx > 0) && (matched_dists[insert_idx] < matched_dists[insert_idx - 1])) {
                f32 swap_dist = matched_dists[insert_idx];
                JfgHitObj *swap_obj = matched_objs[insert_idx];

                matched_dists[insert_idx] = matched_dists[insert_idx - 1];
                matched_objs[insert_idx] = matched_objs[insert_idx - 1];
                matched_dists[insert_idx - 1] = swap_dist;
                matched_objs[insert_idx - 1] = swap_obj;
                insert_idx--;
            }

            matched_count++;
            if (matched_count >= JFG_HIT_MAX_MATCHED_OBJS) {
                break;
            }
        }
    }

    for (match_idx = 0; match_idx < matched_count; match_idx++) {
        JfgHitObj *obj = matched_objs[match_idx];
        JfgHitRenderState *render_state = obj->render_state;
        Wave3bMenuRenderJfgHitModelInstV2 *model_inst = obj->model_insts[render_state->cur_lod];
        f32 tx_min[4];
        f32 tx_max[4];

        tx_min[0] = box_min->x;
        tx_min[1] = box_min->y;
        tx_min[2] = box_min->z;
        tx_min[3] = 1.0f;
        tx_max[0] = box_max->x;
        tx_max[1] = box_max->y;
        tx_max[2] = box_max->z;
        tx_max[3] = 1.0f;

        hitTransformBox(&render_state->inv_matrices[render_state->active_mtx_idx], tx_min, tx_max);
        compare_masks[match_idx] = hitGetModCompareMask(
            &model_inst->bounds,
            (s16)(s32)tx_min[0],
            (s16)(s32)tx_min[1],
            (s32)tx_min[2],
            (s32)tx_max[0],
            (s32)tx_max[1],
            (s32)tx_max[2]
        );
    }

    all_mode = (exclude_flags == -1) ? 1 : 0;
    gEngineStateVar_585 = 0;

    for (match_idx = 0; match_idx < matched_count; match_idx++) {
        JfgHitObj *obj = matched_objs[match_idx];
        JfgHitRenderState *render_state = obj->render_state;
        Wave3bMenuRenderJfgHitModelInstV2 *model_inst = obj->model_insts[render_state->cur_lod];
        Wave3bMenuRenderJfgHitModelDefV2 *model_def = model_inst->model_def;
        JfgHitMeshData *col_mesh = (model_inst->col_mesh != NULL) ? model_inst->col_mesh : model_def->col_mesh;
        s32 obj_mask = compare_masks[match_idx];
        s16 group_idx;

        polylist[gEngineStateVar_585] = hitEncodePolylistObj(obj);
        gEngineStateVar_585++;

        for (group_idx = 0; group_idx < model_def->group_count; group_idx++) {
            JfgHitGroup *group = &model_def->groups[group_idx];
            s32 hit_flags = group->hit_flags;
            s16 tri_start = group->tri_start;
            s16 tri_end = model_def->groups[group_idx + 1].tri_start;
            s16 tri_idx;

            if (((hit_flags & include_flags) == 0) && (all_mode == 0) && ((hit_flags & exclude_flags) != 0)) {
                tri_start = tri_end;
            }

            for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                u32 tri_mask = (u32)(col_mesh->tri_spatial_masks[tri_idx] & obj_mask);
                s32 tri_passes = 0;

                if (all_mode != 0) {
                    if (((col_mesh->tri_edge_flags[tri_idx] & JFG_HIT_TRI_EDGE_MASK_ALL) != 0U) &&
                        ((tri_mask & JFG_HIT_MASK_X_BITS) != 0U) &&
                        ((tri_mask & JFG_HIT_MASK_Z_BITS) != 0U)) {
                        tri_passes = 1;
                    }
                } else if (obj->obj_type == JFG_HIT_OBJ_TYPE_SPECIAL) {
                    if (((tri_mask & JFG_HIT_MASK_X_BITS) != 0U) &&
                        ((tri_mask & JFG_HIT_MASK_Z_BITS) != 0U)) {
                        tri_passes = 1;
                    }
                } else if (((tri_mask & JFG_HIT_MASK_X_BITS) != 0U) &&
                           ((tri_mask & JFG_HIT_MASK_Z_BITS) != 0U) &&
                           ((tri_mask & JFG_HIT_MASK_Y_BITS) != 0U)) {
                    tri_passes = 1;
                }

                if (tri_passes != 0) {
                    polylist[gEngineStateVar_585] = &col_mesh->tri_refs[tri_idx];
                    polylist_groups[gEngineStateVar_585] = group_idx;
                    polylist_tris[gEngineStateVar_585] = tri_idx;
                    gEngineStateVar_585++;
                }

                if (gEngineStateVar_585 >= level_limits->max_hit_polys) {
                    return;
                }
            }
        }
    }
}
