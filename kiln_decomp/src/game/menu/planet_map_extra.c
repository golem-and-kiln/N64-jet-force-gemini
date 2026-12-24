/* Collision polygon-edge buffering and cylinder/sphere edge intersection tests. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b07.h"

s32 hitPolyEdgeTest(OpaquePtr ray_start_raw, OpaquePtr ray_end_raw, OpaquePtr hit_out_raw, f32 radius, u16 flags) {
    const Vec3f *ray_start = ray_start_raw;
    Vec3f *ray_end = ray_end_raw;
    JfgPolyHitInfo *hit_out = hit_out_raw;
    JfgPolyEdge *edge_buf = hitGetPolyEdgeBuffer();
    JfgHitObj *prev_obj = NULL;
    Wave3bMenuRenderJfgHitModelDefV2 *model_def = NULL;
    Vec3f xform_start = {0.0f, 0.0f, 0.0f};
    Vec3f ray_dir = {0.0f, 0.0f, 0.0f};
    Vec3f hit_pt = {0.0f, 0.0f, 0.0f};
    f32 ray_len = 0.0f;
    f32 hit_t = 0.0f;
    f32 hit_unused = 0.0f;
    f32 disp_x = 0.0f;
    f32 disp_y = 0.0f;
    f32 disp_z = 0.0f;
    s32 hit = 0;
    s32 edge_idx;

    for (edge_idx = 0; edge_idx < gEngineStateVar_590; edge_idx++) {
        JfgPolyEdge *edge = &edge_buf[edge_idx];
        JfgHitObj *obj = edge->obj;

        if (prev_obj != obj) {
            JfgHitRenderState *render_state = obj->render_state;
            Wave3bMenuRenderJfgHitModelInstV2 *model_inst = obj->model_insts[render_state->cur_lod];
            u8 active_mtx_idx = render_state->active_mtx_idx;
            Vec3f ray_delta;
            f32 len_sq;

            prev_obj = obj;
            model_def = model_inst->model_def;

            if (obj->obj_type == JFG_HIT_OBJ_TYPE_SPECIAL) {
                xform_start = *ray_start;
                hitTransformSpecialObjPoint(obj, &xform_start.x, &xform_start.y, &xform_start.z);
            } else if (render_state->use_mtx_xform != 0) {
                Vec3f local_pt;
                mathMtxXFMF(
                    &render_state->inv_matrices[active_mtx_idx ^ 1U],
                    ray_start->x,
                    ray_start->y,
                    ray_start->z,
                    &local_pt.x,
                    &local_pt.y,
                    &local_pt.z
                );
                mathMtxXFMF(
                    &render_state->matrices[active_mtx_idx],
                    local_pt.x,
                    local_pt.y,
                    local_pt.z,
                    &xform_start.x,
                    &xform_start.y,
                    &xform_start.z
                );
            } else {
                xform_start = *ray_start;
            }

            ray_delta.x = ray_end->x - xform_start.x;
            ray_delta.y = ray_end->y - xform_start.y;
            ray_delta.z = ray_end->z - xform_start.z;
            len_sq = (ray_delta.x * ray_delta.x) + (ray_delta.y * ray_delta.y) + (ray_delta.z * ray_delta.z);
            ray_len = len_sq;
            if (len_sq > 0.0f) {
                ray_len = sqrtf(len_sq);
                ray_dir.x = ray_delta.x / ray_len;
                ray_dir.y = ray_delta.y / ray_len;
                ray_dir.z = ray_delta.z / ray_len;
            }
        }

        if (ray_len <= 0.0f) {
            continue;
        }

        if ((trackCylinderIntersect(&xform_start, &ray_dir, &edge->p0, &edge->dir, radius, &hit_t, &hit_unused) != 0) &&
            (hit_t >= 0.0f) &&
            (hit_t <= ray_len)) {
            f32 px = (ray_dir.x * hit_t) + xform_start.x;
            f32 py = (ray_dir.y * hit_t) + xform_start.y;
            f32 pz = (ray_dir.z * hit_t) + xform_start.z;
            f32 rel_x = px - edge->p0.x;
            f32 rel_y = py - edge->p0.y;
            f32 rel_z = pz - edge->p0.z;
            f32 dir_x = edge->dir.x;
            f32 dir_y = edge->dir.y;
            f32 dir_z = edge->dir.z;
            f32 proj = ((rel_x * dir_x) + (rel_y * dir_y) + (rel_z * dir_z)) /
                       ((dir_x * dir_x) + (dir_y * dir_y) + (dir_z * dir_z));

            hit_pt.x = px;
            hit_pt.y = py;
            hit_pt.z = pz;
            if ((proj >= 0.0f) && (proj <= edge->length)) {
                f32 cx = (dir_x * proj) + edge->p0.x;
                f32 cy = (dir_y * proj) + edge->p0.y;
                f32 cz = (dir_z * proj) + edge->p0.z;

                hit = 1;
                disp_x = px - cx;
                disp_y = py - cy;
                disp_z = pz - cz;
            }
        }

        if ((hit == 0) &&
            (trackSphereIntersect(&xform_start, &ray_dir, &edge->p0, radius, &hit_t, &hit_unused) != 0) &&
            (hit_t >= 0.0f) &&
            (hit_t <= ray_len)) {
            hit = 1;
            hit_pt.x = (ray_dir.x * hit_t) + xform_start.x;
            hit_pt.y = (ray_dir.y * hit_t) + xform_start.y;
            hit_pt.z = (ray_dir.z * hit_t) + xform_start.z;
            disp_x = hit_pt.x - edge->p0.x;
            disp_y = hit_pt.y - edge->p0.y;
            disp_z = hit_pt.z - edge->p0.z;
        }

        if ((hit == 0) &&
            (trackSphereIntersect(&xform_start, &ray_dir, &edge->p1, radius, &hit_t, &hit_unused) != 0) &&
            (hit_t >= 0.0f) &&
            (hit_t <= ray_len)) {
            hit = 1;
            hit_pt.x = (ray_dir.x * hit_t) + xform_start.x;
            hit_pt.y = (ray_dir.y * hit_t) + xform_start.y;
            hit_pt.z = (ray_dir.z * hit_t) + xform_start.z;
            disp_x = hit_pt.x - edge->p1.x;
            disp_y = hit_pt.y - edge->p1.y;
            disp_z = hit_pt.z - edge->p1.z;
        }

        if (hit != 0) {
            f32 nx = disp_x / radius;
            f32 ny = disp_y / radius;
            f32 nz = disp_z / radius;
            f32 end_x = ray_end->x;
            f32 end_y = ray_end->y;
            f32 end_z = ray_end->z;
            f32 plane_d = -((hit_pt.x * nx) + (hit_pt.y * ny) + (hit_pt.z * nz));
            f32 dot_xz_x = end_x * nx;
            f32 dot_xz_z = end_z * nz;
            f32 signed_dist = dot_xz_z + (dot_xz_x + (ny * end_y)) + plane_d;

            if ((flags & JFG_HIT_TEST_SLIDE_MASK) != 0U) {
                if ((flags & JFG_HIT_TEST_SNAP_FLAG) != 0U) {
                    ray_end->x = hit_pt.x;
                    ray_end->y = hit_pt.y;
                    ray_end->z = hit_pt.z;
                } else {
                    f32 push = gEngineDataVar_1026 - signed_dist;

                    ray_end->x = end_x + (push * nx);
                    ray_end->y = end_y + (push * ny);
                    ray_end->z = end_z + (push * nz);
                }

                hit_out->push_normal.x = nx;
                hit_out->push_normal.y = ny;
                hit_out->push_normal.z = nz;

                if (gEngineDataVar_1027 <= ny) {
                    hit_out->surface_flags |= JFG_HIT_SURF_FLOOR;
                } else if (ny <= hitBitsToF32(gEngineDataVar_1028)) {
                    hit_out->surface_flags |= JFG_HIT_SURF_CEILING;
                } else {
                    hit_out->surface_flags |= JFG_HIT_SURF_WALL;
                }
            } else if (gEngineDataVar_1029 <= ny) {
                f32 floor_bias = hitBitsToF32(gEngineDataVar_1030);

                ray_end->y = (-(dot_xz_z + dot_xz_x + plane_d) / ny) + floor_bias;
                hit_out->push_normal.x = nx;
                hit_out->push_normal.y = ny;
                hit_out->push_normal.z = nz;
                hit_out->surface_flags |= JFG_HIT_SURF_FLOOR;
            } else if (ny <= gEngineDataVar_1031) {
                f32 push = gEngineDataVar_1032 - signed_dist;

                ray_end->x = end_x + (push * nx);
                ray_end->y = end_y + (push * ny);
                ray_end->z = end_z + (push * nz);
                hit_out->surface_flags |= JFG_HIT_SURF_CEILING;
            } else {
                f32 neg_dist = -signed_dist;
                f32 proj_x = end_x + (neg_dist * nx);
                f32 proj_y = end_y + (neg_dist * ny);
                f32 proj_z = end_z + (neg_dist * nz);
                f32 diff_x = end_x - proj_x;
                f32 diff_y = ray_end->y - proj_y;
                f32 diff_z = ray_end->z - proj_z;
                f32 cos_slope = Cosf((s16)Arctanf(diff_y, sqrtf((diff_x * diff_x) + (diff_z * diff_z))));

                if (cos_slope != 0.0f) {
                    f32 horiz_push = (neg_dist + gEngineDataVar_1033) / cos_slope;
                    f32 horiz_len = sqrtf((nx * nx) + (nz * nz));

                    ray_end->x += horiz_push * (nx / horiz_len);
                    ray_end->z += horiz_push * (nz / horiz_len);
                } else {
                    ray_end->x = proj_x;
                    ray_end->y = proj_y;
                    ray_end->z = proj_z;
                }
                hit_out->surface_flags |= JFG_HIT_SURF_WALL;
            }

            hit_out->dist_sq = hit_t * hit_t;
            hit_out->normal.x = nx;
            hit_out->normal.y = ny;
            hit_out->normal.z = nz;
            hit_out->hit_flag_24 = 0;
            hit_out->group_flags = model_def->groups[edge->group_idx].hit_flags;
            hit_out->edge_flag = (s8)edge->edge_flag;

            if (prev_obj != hit_out->hit_obj) {
                hit_out->hit_obj = prev_obj;
                hit_out->obj_change_count++;
            }
            break;
        }
    }

    return hit;
}

void hitPolyEdgeBuffer(void) {
    JfgHitLevelLimits *level_limits = hitGetLevelLimits();
    OpaquePtr *polylist = hitGetPolylist();
    s16 *polylist_groups = hitGetPolylistGroupIndices();
    s16 *polylist_tris = hitGetPolylistTriIndices();
    JfgPolyEdge *edge_buf = hitGetPolyEdgeBuffer();
    JfgHitObj *cur_obj = NULL;
    Wave3bMenuRenderJfgHitModelInstV2 *model_inst = NULL;
    Wave3bMenuRenderJfgHitModelDefV2 *model_def = NULL;
    JfgHitMeshData *col_mesh = NULL;
    Mtx44 *cur_mtx = NULL;
    s32 poly_idx;

    gEngineStateVar_590 = 0;

    for (poly_idx = 0; poly_idx < gEngineStateVar_585; poly_idx++) {
        OpaquePtr entry = polylist[poly_idx];

        if (hitIsPolylistObjEntry(entry)) {
            JfgHitRenderState *render_state;

            cur_obj = hitDecodePolylistObj(entry);
            render_state = cur_obj->render_state;
            model_inst = cur_obj->model_insts[render_state->cur_lod];
            model_def = model_inst->model_def;
            col_mesh = (model_inst->col_mesh != NULL) ? model_inst->col_mesh : model_def->col_mesh;
            cur_mtx = &render_state->matrices[render_state->active_mtx_idx];
        } else {
            s16 group_idx = polylist_groups[poly_idx];
            s16 tri_idx = polylist_tris[poly_idx];
            JfgHitTri *tri = &model_def->tris[tri_idx];
            s16 base_vert = model_def->groups[group_idx].base_vertex;
            Wave3bMenuRenderJfgHitVertex *verts = &model_inst->vertices[base_vert];
            s32 edge_idx;

            for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                u32 edge_bit = 1U << (u32)edge_idx;

                if ((col_mesh->tri_edge_flags[tri_idx] & edge_bit) != 0U) {
                    s32 next_idx = ((edge_idx + 1) < 3) ? (edge_idx + 1) : 0;
                    JfgPolyEdge *edge = &edge_buf[gEngineStateVar_590];
                    Wave3bMenuRenderJfgHitVertex *v0 = &verts[tri->vert_indices[edge_idx]];
                    Wave3bMenuRenderJfgHitVertex *v1 = &verts[tri->vert_indices[next_idx]];
                    f32 dx;
                    f32 dy;
                    f32 dz;
                    f32 edge_len;

                    mathMtxXFMF(cur_mtx, (f32)v0->x, (f32)v0->y, (f32)v0->z, &edge->p0.x, &edge->p0.y, &edge->p0.z);
                    mathMtxXFMF(cur_mtx, (f32)v1->x, (f32)v1->y, (f32)v1->z, &edge->p1.x, &edge->p1.y, &edge->p1.z);

                    dx = edge->p1.x - edge->p0.x;
                    dy = edge->p1.y - edge->p0.y;
                    dz = edge->p1.z - edge->p0.z;
                    edge_len = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
                    edge->length = edge_len;

                    if (edge_len > 0.0f) {
                        edge->dir.x = dx / edge->length;
                        edge->dir.y = dy / edge->length;
                        edge->dir.z = dz / edge->length;
                        edge->obj = cur_obj;
                        edge->edge_flag = 0;
                        edge->group_idx = polylist_groups[poly_idx];

                        if ((tri->flags & (edge_bit << 2)) != 0U) {
                            edge->edge_flag = 1;
                        }

                        gEngineStateVar_590++;
                        if (gEngineStateVar_590 >= level_limits->max_hit_edges) {
                            return;
                        }
                    }
                }
            }
        }
    }
}
