/* Collision ledge-crossing, adjacent-ledge lookup, and crate AABB impact checks. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b09.h"

s32 hitGetLedgeCrossed(OpaquePtr start_pos_raw, OpaquePtr end_pos_raw, OpaquePtr out_ledge_raw, s32 *out_obj) {
    const Vec3f *start_pos = start_pos_raw;
    const Vec3f *end_pos = end_pos_raw;
    JfgHitLedgeInfo *out_ledge = out_ledge_raw;
    const s32 *polylist_objs = hitGetPolylistObjs();
    const s16 *polylist_batches = hitGetPolylistBatches();
    const s16 *polylist_tris = hitGetPolylistTris();
    s32 active_obj_word = 0;
    JfgHitModel *model = NULL;
    Wave3bMenuRenderJfgHitModelInstV3 *model_inst = NULL;
    Wave3bMenuRenderJfgHitCollisionData *hit_data = NULL;
    Vec3f local_start = {0.0f, 0.0f, 0.0f};
    Vec3f local_delta = {0.0f, 0.0f, 0.0f};
    s32 crossing_side = 0;
    s32 poly_idx;

    for (poly_idx = 0; (poly_idx < gEngineStateVar_585) && (crossing_side == 0); poly_idx++) {
        s32 entry_word = polylist_objs[poly_idx];

        if (entry_word > 0) {
            Wave3bMenuRenderJfgHitObjectV2 *obj = hitDecodePolylistObj(entry_word, &active_obj_word);
            Wave3bMenuRenderJfgHitObjState *obj_state = obj->hit_state;
            Vec3f local_end = {0.0f, 0.0f, 0.0f};
            Mtx44 *inv_mtx;

            model_inst = obj->models[obj_state->model_slot];
            model = model_inst->model;
            hit_data = (model_inst->hit_data != NULL) ? model_inst->hit_data : model->default_hit_data;
            inv_mtx = &obj_state->inv_matrices[obj_state->active_mtx_idx];

            mathMtxXFMF(inv_mtx, start_pos->x, start_pos->y, start_pos->z, &local_start.x, &local_start.y, &local_start.z);
            mathMtxXFMF(inv_mtx, end_pos->x, end_pos->y, end_pos->z, &local_end.x, &local_end.y, &local_end.z);

            local_delta.x = local_end.x - local_start.x;
            local_delta.y = local_end.y - local_start.y;
            local_delta.z = local_end.z - local_start.z;
        } else if ((model != NULL) && (model_inst != NULL) && (hit_data != NULL)) {
            s16 tri_idx = polylist_tris[poly_idx];
            s16 batch_idx = polylist_batches[poly_idx];
            const Wave3bMenuRenderJfgHitTriV2 *tri = &model->triangles[tri_idx];
            const Wave3bMenuRenderJfgHitBatch *batch = &model->batches[batch_idx];
            const Wave3bMenuRenderJfgHitVertexV2 *vtx_base = &model_inst->vertices[batch->vtx_start];
            u8 ledge_mask = (u8)(hit_data->tri_flags[tri_idx] >> JFG_HIT_LEDGE_SHIFT);

            if ((ledge_mask & JFG_HIT_LEDGE_EDGE_MASK) != 0U) {
                s32 edge_idx;

                for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                    s32 next_edge;
                    const Wave3bMenuRenderJfgHitVertexV2 *v0_raw;
                    const Wave3bMenuRenderJfgHitVertexV2 *v1_raw;
                    f32 v0_x;
                    f32 v0_y;
                    f32 v0_z;
                    f32 v1_x;
                    f32 v1_y;
                    f32 v1_z;
                    f32 edge_x;
                    f32 edge_y;
                    f32 edge_z;
                    f32 up_x = 0.0f;
                    f32 up_y = JFG_HIT_LEDGE_UP_SCALE;
                    f32 up_z = 0.0f;
                    f32 plane_nx;
                    f32 plane_ny;
                    f32 plane_nz;
                    f32 denom;

                    if ((ledge_mask & (u8)(1U << edge_idx)) == 0U) {
                        continue;
                    }

                    next_edge = edge_idx + 1;
                    if (next_edge >= 3) {
                        next_edge = 0;
                    }

                    v0_raw = &vtx_base[tri->vtx_indices[edge_idx]];
                    v1_raw = &vtx_base[tri->vtx_indices[next_edge]];

                    v0_x = (f32)v0_raw->x;
                    v0_y = (f32)v0_raw->y;
                    v0_z = (f32)v0_raw->z;
                    v1_x = (f32)v1_raw->x;
                    v1_y = (f32)v1_raw->y;
                    v1_z = (f32)v1_raw->z;

                    edge_x = v1_x - v0_x;
                    edge_y = v1_y - v0_y;
                    edge_z = v1_z - v0_z;

                    plane_nx = (up_y * edge_z) - (edge_y * up_z);
                    plane_ny = (up_z * edge_x) - (edge_z * up_x);
                    plane_nz = (up_x * edge_y) - (edge_x * up_y);

                    denom = (plane_nz * local_delta.z) + ((local_delta.x * plane_nx) + (local_delta.y * plane_ny));
                    if (denom != 0.0f) {
                        s32 side = (denom < 0.0f) ? -1 : 1;
                        f32 num = (plane_nz * (v0_z - local_start.z)) +
                                  ((plane_nx * (v0_x - local_start.x)) + (plane_ny * (v0_y - local_start.y)));
                        f32 t_plane = num / denom;

                        if ((t_plane >= 0.0f) && (t_plane <= 1.0f)) {
                            f32 hit_x = (local_delta.x * t_plane) + local_start.x;
                            f32 hit_y = (local_delta.y * t_plane) + local_start.y;
                            f32 hit_z = (local_delta.z * t_plane) + local_start.z;
                            f32 edge_len_sq = (edge_z * edge_z) + ((edge_x * edge_x) + (edge_y * edge_y));
                            f32 proj_dot = (edge_z * (hit_z - v0_z)) +
                                           ((edge_x * (hit_x - v0_x)) + (edge_y * (hit_y - v0_y)));
                            f32 t_edge = proj_dot / edge_len_sq;

                            if ((t_edge >= 0.0f) && (t_edge <= 1.0f)) {
                                u16 surface_idx = hit_data->tri_meta[tri_idx].surface_idx;

                                out_ledge->v0.x = v0_x;
                                out_ledge->v0.y = v0_y;
                                out_ledge->v0.z = v0_z;
                                out_ledge->v1.x = v1_x;
                                out_ledge->v1.y = v1_y;
                                out_ledge->v1.z = v1_z;
                                out_ledge->surface_ptr = hitSurfaceEntryWord(&hit_data->surface_table[surface_idx]);
                                out_ledge->edge_t = t_edge;
                                *out_obj = active_obj_word;
                                crossing_side = side;
                            }
                        }
                    }
                }
            }
        }
    }

    return crossing_side;
}

s32 hitGetAdjacentLedge(OpaquePtr ledge_raw, OpaquePtr out_ledge_raw) {
    const JfgHitLedgeInfo *ledge = ledge_raw;
    JfgHitLedgeInfo *out_ledge = out_ledge_raw;
    const s32 *polylist_objs = hitGetPolylistObjs();
    const s16 *polylist_batches = hitGetPolylistBatches();
    const s16 *polylist_tris = hitGetPolylistTris();
    s32 target_v0_x = (s32)ledge->v0.x;
    s32 target_v0_y = (s32)ledge->v0.y;
    s32 target_v0_z = (s32)ledge->v0.z;
    s32 target_v1_x = (s32)ledge->v1.x;
    s32 target_v1_y = (s32)ledge->v1.y;
    s32 target_v1_z = (s32)ledge->v1.z;
    JfgHitModel *model = NULL;
    Wave3bMenuRenderJfgHitModelInstV3 *model_inst = NULL;
    Wave3bMenuRenderJfgHitCollisionData *hit_data = NULL;
    s32 found = 0;
    s32 poly_idx;

    for (poly_idx = 0; (poly_idx < gEngineStateVar_585) && (found == 0); poly_idx++) {
        s32 entry_word = polylist_objs[poly_idx];

        if (entry_word > 0) {
            Wave3bMenuRenderJfgHitObjectV2 *obj = hitDecodePolylistObj(entry_word, NULL);
            Wave3bMenuRenderJfgHitObjState *obj_state = obj->hit_state;

            model_inst = obj->models[obj_state->model_slot];
            model = model_inst->model;
            hit_data = (model_inst->hit_data != NULL) ? model_inst->hit_data : model->default_hit_data;
        } else if ((model != NULL) && (model_inst != NULL) && (hit_data != NULL)) {
            s16 tri_idx = polylist_tris[poly_idx];
            s16 batch_idx = polylist_batches[poly_idx];
            const Wave3bMenuRenderJfgHitTriV2 *tri = &model->triangles[tri_idx];
            const Wave3bMenuRenderJfgHitBatch *batch = &model->batches[batch_idx];
            const Wave3bMenuRenderJfgHitVertexV2 *vtx_base = &model_inst->vertices[batch->vtx_start];
            u8 ledge_mask = (u8)(hit_data->tri_flags[tri_idx] >> JFG_HIT_LEDGE_SHIFT);

            if ((ledge_mask & JFG_HIT_LEDGE_EDGE_MASK) != 0U) {
                s32 edge_idx;

                for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                    s32 next_edge;
                    const Wave3bMenuRenderJfgHitVertexV2 *v0_raw;
                    const Wave3bMenuRenderJfgHitVertexV2 *v1_raw;
                    s32 matched = 0;

                    if ((ledge_mask & (u8)(1U << edge_idx)) == 0U) {
                        continue;
                    }

                    next_edge = edge_idx + 1;
                    if (next_edge >= 3) {
                        next_edge = 0;
                    }

                    v0_raw = &vtx_base[tri->vtx_indices[edge_idx]];
                    v1_raw = &vtx_base[tri->vtx_indices[next_edge]];

                    if (ledge->edge_t < JFG_HIT_LEDGE_MIDPOINT_T) {
                        if ((target_v0_x == v1_raw->x) &&
                            (target_v0_y == v1_raw->y) &&
                            (target_v0_z == v1_raw->z)) {
                            matched = 1;
                        }
                    } else {
                        if ((target_v1_x == v0_raw->x) &&
                            (target_v1_y == v0_raw->y) &&
                            (target_v1_z == v0_raw->z)) {
                            matched = 1;
                        }
                    }

                    if (matched != 0) {
                        found = 1;
                        out_ledge->v0.x = (f32)v0_raw->x;
                        out_ledge->v0.y = (f32)v0_raw->y;
                        out_ledge->v0.z = (f32)v0_raw->z;
                        out_ledge->v1.x = (f32)v1_raw->x;
                        out_ledge->v1.y = (f32)v1_raw->y;
                        out_ledge->v1.z = (f32)v1_raw->z;
                    }
                }
            }
        }
    }

    return found;
}

void hitCrateCheck(f32 *seg_start, s32 seg_end_word, s32 ignore_obj_word) {
    const f32 *seg_end = hitWordToConstF32Ptr(seg_end_word);
    const Wave3bMenuRenderJfgHitObjectV2 *ignore_obj = hitWordToObjPtr(ignore_obj_word);
    Wave3bMenuRenderJfgHitObjectV2 *const *candidates = hitGetCrateCandidates();
    s32 obj_idx;

    for (obj_idx = 0; obj_idx < gEngineStateVar_581; obj_idx++) {
        Wave3bMenuRenderJfgHitObjectV2 *obj = candidates[obj_idx];
        const Wave3bMenuRenderJfgHitObjState *obj_state = obj->hit_state;

        if (obj->obj_type != JFG_HIT_OBJ_TYPE_CRATE) {
            continue;
        }
        if (obj == ignore_obj) {
            continue;
        }
        if (obj_state->crate_active == 0) {
            continue;
        }
        if ((obj->hitbox->flags_0A & JFG_HIT_HITBOX_ACTIVE_BIT) == 0U) {
            continue;
        }

        if ((obj->pos_y - obj_state->y_threshold) < 0.0f) {
            s32 overlaps = 1;
            s32 axis;

            for (axis = 0; (axis < 3) && (overlaps != 0); axis++) {
                f32 a = seg_start[axis];
                f32 b = seg_end[axis];
                f32 box_min = obj_state->aabb_min[axis];
                f32 box_max = obj_state->aabb_max[axis];

                if ((a < box_min) && (b < box_min)) {
                    overlaps = 0;
                } else if ((box_max < a) && (box_max < b)) {
                    overlaps = 0;
                }
            }

            if (overlaps != 0) {
                JfgCrateState *crate_state = obj->crate_state;

                crate_state->triggered = 1;
                crate_state->timer = JFG_HIT_CRATE_TIMER_RESET;
                obj->hitbox->flags_0A &= (u16)~JFG_HIT_HITBOX_ACTIVE_BIT;
            }
        }
    }
}
