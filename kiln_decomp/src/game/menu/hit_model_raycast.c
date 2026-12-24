/* Ray-vs-hit-model broadphase sorting and narrowphase triangle intersection query. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b08.h"

s32 hitNearestIntersection(OpaquePtr attacker_raw, OpaquePtr ray_start_raw, OpaquePtr ray_end_raw, OpaquePtr out_hit_raw, s32 filter_flags) {
    JfgHitEntity *attacker = attacker_raw;
    const Vec3f *ray_start = ray_start_raw;
    const Vec3f *ray_end = ray_end_raw;
    Wave3bMenuRenderJfgHitResult *out_hit = out_hit_raw;
    JfgHitEntity **hit_models = hitGetModelList();
    JfgHitEntity *cand_objs[JFG_HIT_MAX_CANDIDATES];
    s32 cand_masks[JFG_HIT_MAX_CANDIDATES];
    f32 cand_t[JFG_HIT_MAX_CANDIDATES];
    Vec3f cand_start_pts[JFG_HIT_MAX_CANDIDATES];
    Vec3f *cand_starts[JFG_HIT_MAX_CANDIDATES];
    s32 cand_count = 0;
    s32 model_idx;
    s32 cand_idx;
    s32 hit_found = 0;
    JfgHitEntity *hit_obj = NULL;
    JfgHitModelState *hit_model = NULL;
    Vec3f best_local_hit = {0.0f, 0.0f, 0.0f};
    s32 best_surface_flags = 0;
    Vec4f *best_plane = NULL;

    for (model_idx = 0; model_idx < gEngineStateVar_581; model_idx++) {
        JfgHitEntity *obj = hit_models[model_idx];
        JfgHitModelState *hit_state;
        Vec3f eff_start;
        Vec3f clip_start;
        Vec3f clip_end;
        f32 t_enter = 0.0f;
        f32 t_exit = 0.0f;

        if ((obj->def->flags_0A & JFG_HIT_DEF_FLAG_ACTIVE) == 0U) {
            continue;
        }

        hit_state = obj->hit_state;
        if (obj->obj_type == JFG_HIT_OBJ_TYPE_DYNAMIC) {
            eff_start = *ray_start;
            hitTransformSpecialPoint(obj, &eff_start);
        } else if (hit_state->moved_flag != 0) {
            Vec3f prev_local;

            mathMtxXFMF(
                &hit_state->inv_mtx[hit_state->mtx_parity ^ 1U],
                ray_start->x,
                ray_start->y,
                ray_start->z,
                &prev_local.x,
                &prev_local.y,
                &prev_local.z
            );
            mathMtxXFMF(
                &hit_state->fwd_mtx[hit_state->mtx_parity],
                prev_local.x,
                prev_local.y,
                prev_local.z,
                &eff_start.x,
                &eff_start.y,
                &eff_start.z
            );
        } else {
            eff_start = *ray_start;
        }

        clip_start = eff_start;
        clip_end = *ray_end;
        if (trackClip3D(
                &clip_start.x,
                &clip_start.y,
                &clip_start.z,
                &clip_end.x,
                &clip_end.y,
                &clip_end.z,
                &hit_state->world_bounds_min.x,
                &hit_state->world_bounds_max.x,
                &t_enter,
                &t_exit
            ) != 0) {
            JfgHitModelSlot *model_slot = obj->model_slots[hit_state->active_model_idx];
            Mtx44 *cur_inv_mtx = &hit_state->inv_mtx[hit_state->mtx_parity];
            Vec3f loc_start;
            Vec3f loc_end;
            s32 min_x;
            s32 min_y;
            s32 min_z;
            s32 max_x;
            s32 max_y;
            s32 max_z;
            s32 j;

            mathMtxXFMF(cur_inv_mtx, clip_start.x, clip_start.y, clip_start.z, &loc_start.x, &loc_start.y, &loc_start.z);
            mathMtxXFMF(cur_inv_mtx, clip_end.x, clip_end.y, clip_end.z, &loc_end.x, &loc_end.y, &loc_end.z);

            min_x = (s32)loc_start.x;
            min_y = (s32)loc_start.y;
            min_z = (s32)loc_start.z;
            max_x = (s32)loc_end.x;
            max_y = (s32)loc_end.y;
            max_z = (s32)loc_end.z;
            if (max_x < min_x) {
                s32 swap_x = min_x;
                min_x = max_x;
                max_x = swap_x;
            }
            if (max_y < min_y) {
                s32 swap_y = min_y;
                min_y = max_y;
                max_y = swap_y;
            }
            if (max_z < min_z) {
                s32 swap_z = min_z;
                min_z = max_z;
                max_z = swap_z;
            }

            cand_masks[cand_count] = hitGetModCompareMask(
                &model_slot->local_bounds,
                (s16)min_x,
                (s16)min_y,
                min_z,
                max_x,
                max_y,
                max_z
            );
            cand_t[cand_count] = t_enter;
            cand_objs[cand_count] = obj;
            cand_start_pts[cand_count] = eff_start;
            cand_starts[cand_count] = &cand_start_pts[cand_count];

            for (j = cand_count; (j > 0) && (cand_t[j] < cand_t[j - 1]); j--) {
                f32 swap_t = cand_t[j];
                JfgHitEntity *swap_obj = cand_objs[j];
                s32 swap_mask = cand_masks[j];
                Vec3f *swap_start = cand_starts[j];

                cand_t[j] = cand_t[j - 1];
                cand_t[j - 1] = swap_t;
                cand_objs[j] = cand_objs[j - 1];
                cand_objs[j - 1] = swap_obj;
                cand_masks[j] = cand_masks[j - 1];
                cand_masks[j - 1] = swap_mask;
                cand_starts[j] = cand_starts[j - 1];
                cand_starts[j - 1] = swap_start;
            }

            cand_count++;
            if (cand_count >= JFG_HIT_MAX_CANDIDATES) {
                break;
            }
        }
    }

    if (cand_count == 0) {
        return 0;
    }

    for (cand_idx = 0; (cand_idx < cand_count) && (hit_found == 0); cand_idx++) {
        JfgHitEntity *obj = cand_objs[cand_idx];
        JfgHitModelState *hit_state = obj->hit_state;
        s32 cand_mask = cand_masks[cand_idx];
        const Vec3f *cand_start = cand_starts[cand_idx];
        JfgHitModelSlot *model_slot = obj->model_slots[hit_state->active_model_idx];
        Wave3bMenuRenderJfgHitModelDefV3 *model_def = model_slot->def;
        JfgHitData *hit_data = (model_slot->hit_data != NULL) ? model_slot->hit_data : model_def->hit_data;
        Vec4f *planes = hit_data->planes;
        Mtx44 *cur_inv_mtx = &hit_state->inv_mtx[hit_state->mtx_parity];
        Vec3f loc_start;
        Vec3f loc_end;
        Vec3f ray_dir;
        f32 best_t = 1.0f;
        s32 batch_idx;

        hit_obj = obj;
        hit_model = hit_state;

        mathMtxXFMF(cur_inv_mtx, cand_start->x, cand_start->y, cand_start->z, &loc_start.x, &loc_start.y, &loc_start.z);
        mathMtxXFMF(cur_inv_mtx, ray_end->x, ray_end->y, ray_end->z, &loc_end.x, &loc_end.y, &loc_end.z);
        ray_dir.x = loc_end.x - loc_start.x;
        ray_dir.y = loc_end.y - loc_start.y;
        ray_dir.z = loc_end.z - loc_start.z;

        for (batch_idx = 0; batch_idx < model_def->num_batches; batch_idx++) {
            s16 tri_start = model_def->batches[batch_idx].tri_start;
            s16 tri_end = model_def->batches[batch_idx + 1].tri_start;
            s32 tri_idx;

            if ((model_def->batches[batch_idx].flags & filter_flags) != 0) {
                continue;
            }

            for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                const Wave3bMenuRenderJfgHitTri *tri = &hit_data->tris[tri_idx];
                u32 masked = (u32)hit_data->tri_masks[tri_idx] & (u32)cand_mask;
                s32 test_tri = 0;

                if (obj->obj_type == JFG_HIT_OBJ_TYPE_DYNAMIC) {
                    if (((masked & 0xFFU) != 0U) && ((masked & 0xFF00U) != 0U)) {
                        test_tri = 1;
                    }
                } else {
                    if (((masked & 0xFFU) != 0U) && ((masked & 0xFF00U) != 0U) && ((masked & 0xFF0000U) != 0U)) {
                        test_tri = 1;
                    }
                }

                if (test_tri != 0) {
                    Vec4f *tri_plane = &planes[tri->plane_idx];
                    f32 end_dot = (tri_plane->x * loc_end.x) +
                                  (tri_plane->y * loc_end.y) +
                                  (tri_plane->z * loc_end.z) +
                                  tri_plane->w;

                    if (end_dot < 0.0f) {
                        f32 start_dot = (tri_plane->x * loc_start.x) +
                                        (tri_plane->y * loc_start.y) +
                                        (tri_plane->z * loc_start.z) +
                                        tri_plane->w;

                        if (start_dot >= 0.0f) {
                            f32 hit_t = start_dot / (start_dot - end_dot);
                            Vec3f hit_pt;
                            s32 inside = 1;
                            s32 edge_idx;

                            hit_pt.x = (ray_dir.x * hit_t) + loc_start.x;
                            hit_pt.y = (ray_dir.y * hit_t) + loc_start.y;
                            hit_pt.z = (ray_dir.z * hit_t) + loc_start.z;

                            for (edge_idx = 0; (edge_idx < 3) && (inside != 0); edge_idx++) {
                                u16 edge_word = tri->edge_planes[edge_idx];
                                u16 flip_bit = edge_word & JFG_HIT_EDGE_FLIP_BIT;
                                const Vec4f *edge_plane = &planes[edge_word ^ flip_bit];
                                f32 edge_dot = (edge_plane->x * hit_pt.x) +
                                               (edge_plane->y * hit_pt.y) +
                                               (edge_plane->z * hit_pt.z) +
                                               edge_plane->w;

                                if (flip_bit != 0U) {
                                    edge_dot = -edge_dot;
                                }
                                if (edge_dot > 0.0f) {
                                    inside = 0;
                                }
                            }

                            if ((inside != 0) && (hit_t < best_t)) {
                                best_t = hit_t;
                                best_local_hit = hit_pt;
                                best_surface_flags = model_def->batches[batch_idx].flags;
                                best_plane = tri_plane;
                                hit_found = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    if (hit_found != 0) {
        f32 dx;
        f32 dy;
        f32 dz;

        out_hit->hit_obj = hit_obj;
        mathMtxXFMF(
            &hit_model->fwd_mtx[hit_model->mtx_parity],
            best_local_hit.x,
            best_local_hit.y,
            best_local_hit.z,
            &out_hit->hit_pos.x,
            &out_hit->hit_pos.y,
            &out_hit->hit_pos.z
        );
        matrixTransposeVectorMultiply(
            &hit_model->inv_mtx[hit_model->mtx_parity],
            best_plane,
            &out_hit->hit_plane
        );

        out_hit->hit_plane.x *= hit_obj->xfm.scale;
        out_hit->hit_plane.y *= hit_obj->xfm.scale;
        out_hit->hit_plane.z *= hit_obj->xfm.scale;
        out_hit->hit_plane.w *= hit_obj->xfm.scale;

        dx = out_hit->hit_pos.x - ray_start->x;
        dy = out_hit->hit_pos.y - ray_start->y;
        dz = out_hit->hit_pos.z - ray_start->z;
        out_hit->hit_dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        out_hit->surface_flags = best_surface_flags;
        out_hit->hit_sub_id = JFG_HIT_SUB_ID_DEFAULT;

        if (attacker != NULL) {
            s16 attacker_type = attacker->obj_type;

            hit_model->was_hit = 1U;
            if ((attacker_type == JFG_HIT_OBJ_TYPE_PROJ_A2) ||
                (attacker_type == JFG_HIT_OBJ_TYPE_PROJ_9E) ||
                (attacker_type == JFG_HIT_OBJ_TYPE_PROJ_A3) ||
                (attacker_type == JFG_HIT_OBJ_TYPE_PROJ_A8)) {
                if ((multiPlayerGame != 0U) &&
                    (attacker_type == JFG_HIT_OBJ_TYPE_PROJ_A2) &&
                    (hit_obj->obj_type == JFG_HIT_OBJ_TYPE_TARGET)) {
                    const JfgHitProjState *proj_state = attacker->state_ptr;
                    JfgHitEntity *owner = proj_state->owner_obj;

                    if ((owner != NULL) && (owner->obj_type == JFG_HIT_OBJ_TYPE_OWNER)) {
                        JfgHitOwnerState *owner_state = owner->state_ptr;
                        s32 remaining_hp = (s32)hit_obj->def->damage_06 - (s32)hit_model->accum_damage;

                        if ((remaining_hp > 0) && ((s32)attacker->def->damage_06 >= remaining_hp)) {
                            if (hit_obj->model_id == JFG_HIT_MODEL_ID_SPECIAL) {
                                owner_state->count_a += 1U;
                            } else {
                                owner_state->count_b += 1U;
                            }
                            owner_state->diff = (s32)owner_state->count_b - (s32)owner_state->count_a;
                        }
                    }
                }
                hit_model->accum_damage = (s16)(hit_model->accum_damage + attacker->def->damage_06);
            }
        }
    }

    return hit_found;
}
