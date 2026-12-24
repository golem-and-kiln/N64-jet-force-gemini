/* Jet Force Gemini collision squash query module: tests a sphere against active downward-facing model triangles to find crushing ceiling contacts. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b05.h"

OpaquePtr hitSquashCheck(OpaquePtr pos_raw, f32 radius, s32 ignore_obj_word, f32 *out_y) {
    const Vec3f *pos = pos_raw;
    JfgCollObj *ignore_obj = jfgS32AsCollObj(ignore_obj_word);
    f32 box_min[3];
    f32 box_max[3];
    OpaquePtr hit_obj = NULL;
    s32 found_hit = 0;
    s32 obj_idx;

    box_min[0] = pos->x - radius;
    box_min[1] = pos->y - radius;
    box_min[2] = pos->z - radius;
    box_max[0] = pos->x + radius;
    box_max[1] = pos->y + radius;
    box_max[2] = pos->z + radius;
    *out_y = pos->y + radius;

    for (obj_idx = 0; (obj_idx < gEngineStateVar_581) && (found_hit == 0); obj_idx++) {
        JfgCollObj *cand_obj = jfgBytePtrAsCollObj(gEngineStateVar_582[obj_idx]);
        JfgCollRenderState *render_state = cand_obj->render_state;
        s32 axis;
        s32 overlaps;
        JfgCollModelInst *model_inst;
        Wave3bMenuRenderJfgModelData *model_data;
        JfgHitMesh *hit_mesh;
        JfgHitPlane *planes;
        Mtx44 *inv_mtx;
        Mtx44 *fwd_mtx;
        Vec3f local_pos;
        f32 obj_scale;
        f32 local_radius;
        f32 local_radius_sq;
        s16 lx;
        s16 ly;
        s16 lz;
        s16 lr;
        s32 compare_mask;
        s16 batch_count;
        s32 batch_idx;

        if (cand_obj == ignore_obj) {
            continue;
        }
        if ((cand_obj->hitbox->flags_0A & JFG_COLL_HITBOX_FLAG_ACTIVE) == 0U) {
            continue;
        }
        if ((cand_obj->obj_type != JFG_COLL_OBJ_TYPE_TERRAIN_SOLID) && (render_state->coll_enabled == 0)) {
            continue;
        }

        overlaps = 1;
        for (axis = 0; (axis < 3) && (overlaps != 0); axis++) {
            f32 bmin = box_min[axis];
            f32 bmax = box_max[axis];

            if ((bmin < render_state->bbox_min[axis]) && (bmax < render_state->bbox_min[axis])) {
                overlaps = 0;
            } else if ((render_state->bbox_max[axis] < bmin) && (render_state->bbox_max[axis] < bmax)) {
                overlaps = 0;
            }
        }
        if (overlaps == 0) {
            continue;
        }

        model_inst = cand_obj->model_links[render_state->model_idx];
        model_data = model_inst->model_data;
        hit_mesh = model_inst->hit_mesh;
        if (hit_mesh == NULL) {
            hit_mesh = model_data->hit_mesh;
        }
        planes = hit_mesh->planes;
        obj_scale = cand_obj->scale;
        inv_mtx = &render_state->inv_matrices[render_state->active_mtx_idx];
        fwd_mtx = &render_state->fwd_matrices[render_state->active_mtx_idx];

        mathMtxXFMF(inv_mtx, pos->x, pos->y, pos->z, &local_pos.x, &local_pos.y, &local_pos.z);
        local_radius = obj_scale * radius;
        local_radius_sq = local_radius * local_radius;

        lx = (s16)(s32)local_pos.x;
        ly = (s16)(s32)local_pos.y;
        lz = (s16)(s32)local_pos.z;
        lr = (s16)(s32)local_radius;
        compare_mask = hitGetModCompareMask(
            &model_inst->mod_bounds,
            (s16)(lx - lr),
            (s16)(ly - lr),
            (s32)(s16)(lz - lr),
            (s32)(s16)(lx + lr),
            (s32)(s16)(ly + lr),
            (s32)(s16)(lz + lr)
        );

        batch_count = model_data->batch_count;
        for (batch_idx = 0; batch_idx < batch_count; batch_idx++) {
            Wave3bMenuRenderJfgModelBatch *batch = &model_data->batches[batch_idx];
            s16 tri_start = batch->tri_start;
            s16 tri_end = model_data->batches[batch_idx + 1].tri_start;
            s32 tri_idx;

            if ((batch->flags & JFG_COLL_BATCH_SKIP_FLAGS) != 0) {
                tri_start = tri_end;
            }
            for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                s32 tri_mask = hit_mesh->tri_masks[tri_idx] & compare_mask;
                JfgHitTriEdges *tri_edges = &hit_mesh->tris[tri_idx];
                s32 tri_active;
                JfgHitPlane plane_nrm;
                f32 nx;
                f32 ny;
                f32 nz;
                f32 nd;
                f32 plane_dist;
                JfgModelTri *tri_verts;
                JfgModelVertex *verts_base;
                s32 edge_i;

                if (cand_obj->obj_type == JFG_COLL_OBJ_TYPE_TERRAIN_SOLID) {
                    tri_active = ((tri_mask & JFG_COLL_TRI_MASK_BYTE0) != 0) &&
                                 ((tri_mask & JFG_COLL_TRI_MASK_BYTE1) != 0);
                } else {
                    tri_active = ((tri_mask & JFG_COLL_TRI_MASK_BYTE0) != 0) &&
                                 ((tri_mask & JFG_COLL_TRI_MASK_BYTE1) != 0) &&
                                 ((tri_mask & JFG_COLL_TRI_MASK_BYTE2) != 0);
                }
                if (tri_active == 0) {
                    continue;
                }

                matrixTransposeVectorMultiply(inv_mtx, &planes[tri_edges->plane_idx], &plane_nrm);
                nx = plane_nrm.nx * obj_scale;
                ny = plane_nrm.ny * obj_scale;
                nz = plane_nrm.nz * obj_scale;
                nd = plane_nrm.d * obj_scale;
                if (ny >= gEngineDataVar_1034) {
                    continue;
                }

                plane_dist = (nx * pos->x) + (ny * pos->y) + (nz * pos->z) + nd;
                if ((-radius < plane_dist) && (plane_dist < radius)) {
                    f32 proj_world_y = pos->y - (plane_dist * ny);
                    Vec3f proj_local;
                    s32 inside = 1;

                    mathMtxXFMF(
                        inv_mtx,
                        pos->x - (plane_dist * nx),
                        proj_world_y,
                        pos->z - (plane_dist * nz),
                        &proj_local.x,
                        &proj_local.y,
                        &proj_local.z
                    );

                    for (edge_i = 0; (edge_i < 3) && (inside != 0); edge_i++) {
                        u16 raw_edge = tri_edges->edge_planes[edge_i];
                        u16 flip_sign = raw_edge & JFG_COLL_EDGE_PLANE_SIGN_BIT;
                        JfgHitPlane *ep = &planes[raw_edge ^ flip_sign];
                        f32 edge_dist = (ep->nx * proj_local.x) +
                                        (ep->ny * proj_local.y) +
                                        (ep->nz * proj_local.z) +
                                        ep->d;

                        if (flip_sign != 0U) {
                            edge_dist = -edge_dist;
                        }
                        if (edge_dist > 0.0f) {
                            inside = 0;
                        }
                    }

                    if ((inside != 0) && (proj_world_y < *out_y)) {
                        *out_y = proj_world_y;
                        hit_obj = cand_obj;
                        found_hit = 1;
                    }
                }

                tri_verts = &model_data->tris[tri_idx];
                verts_base = &model_inst->verts[batch->vert_base];
                for (edge_i = 0; edge_i < 3; edge_i++) {
                    s32 next_i = (edge_i + 1 >= 3) ? 0 : (edge_i + 1);
                    JfgModelVertex *v0 = &verts_base[tri_verts->vert_idx[edge_i]];
                    JfgModelVertex *v1 = &verts_base[tri_verts->vert_idx[next_i]];
                    f32 v0_x = (f32)v0->x;
                    f32 v0_y = (f32)v0->y;
                    f32 v0_z = (f32)v0->z;
                    f32 ex = (f32)v1->x - v0_x;
                    f32 ey = (f32)v1->y - v0_y;
                    f32 ez = (f32)v1->z - v0_z;
                    f32 edge_len_sq = (ex * ex) + (ey * ey) + (ez * ez);
                    f32 dx = local_pos.x - v0_x;
                    f32 dy = local_pos.y - v0_y;
                    f32 dz = local_pos.z - v0_z;
                    f32 t = ((ex * dx) + (ey * dy) + (ez * dz)) / edge_len_sq;
                    Vec3f hit_world;

                    if ((t >= 0.0f) && (t <= 1.0f)) {
                        f32 cx = (ex * t) + v0_x;
                        f32 cy = (ey * t) + v0_y;
                        f32 cz = (ez * t) + v0_z;
                        f32 rx = local_pos.x - cx;
                        f32 ry = local_pos.y - cy;
                        f32 rz = local_pos.z - cz;

                        if (((rx * rx) + (ry * ry) + (rz * rz)) < local_radius_sq) {
                            mathMtxXFMF(fwd_mtx, cx, cy, cz, &hit_world.x, &hit_world.y, &hit_world.z);
                            if (hit_world.y < *out_y) {
                                *out_y = hit_world.y;
                                hit_obj = cand_obj;
                                found_hit = 1;
                            }
                        }
                    } else if (((dx * dx) + (dy * dy) + (dz * dz)) < local_radius_sq) {
                        mathMtxXFMF(fwd_mtx, v0_x, v0_y, v0_z, &hit_world.x, &hit_world.y, &hit_world.z);
                        if (hit_world.y < *out_y) {
                            *out_y = hit_world.y;
                            hit_obj = cand_obj;
                            found_hit = 1;
                        }
                    }
                }
            }
        }
    }

    return hit_obj;
}
