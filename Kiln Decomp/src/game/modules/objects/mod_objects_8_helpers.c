/* Computes face normals, edge boundary planes, and edge flags for model collision hulls. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b34.h"

static Vec3f phitComputeCrossNormal(Vec3f edge_a, Vec3f edge_b) {
    Vec3f normal;
    f32 length;

    normal.x = (edge_a.y * edge_b.z) - (edge_a.z * edge_b.y);
    normal.y = (edge_a.z * edge_b.x) - (edge_a.x * edge_b.z);
    normal.z = (edge_a.x * edge_b.y) - (edge_a.y * edge_b.x);
    length = sqrtf((normal.x * normal.x) + (normal.y * normal.y) + (normal.z * normal.z));

    if (length > 0.0f) {
        normal.x /= length;
        normal.y /= length;
        normal.z /= length;
    }

    return normal;
}

static void phitStorePlane(JfgPhitPlane *plane, Vec3f normal, Vec3f origin) {
    plane->nx = normal.x;
    plane->ny = normal.y;
    plane->nz = normal.z;
    plane->d = -((origin.x * normal.x) + (origin.y * normal.y) + (origin.z * normal.z));
}

static Vec3f phitLoadVtxPos(const JfgPhitModelVtx *vtx) {
    Vec3f pos;

    pos.x = (f32)vtx->x;
    pos.y = (f32)vtx->y;
    pos.z = (f32)vtx->z;
    return pos;
}

void modphitinit_step_2(BytePtr *model_part_raw, OpaquePtr model_raw, s16 *phit_raw) {
    JfgPhitModelPart *model_part = jfgB34PhitModelPartFromRaw(model_part_raw);
    JfgPhitModelData *model = model_raw;
    JfgPhitHeader *phit = jfgB34PhitHeaderFromS16(phit_raw);
    s32 plane_idx = 0;
    s32 num_face_planes;
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < model->num_batches; batch_idx++) {
        JfgPhitModelBatch *batch = &model->batches[batch_idx];
        s16 tri_start = batch->tri_start;
        s16 tri_end = model->batches[batch_idx + 1].tri_start;
        s16 base_vtx = batch->base_vtx_idx;
        s32 tri_idx;

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            JfgPhitModelTri *tri = &model->tris[tri_idx];

            if ((tri->flags & JFG_PHIT_TRI_FLAG_SKIP) == 0) {
                JfgPhitTri *phit_tri = &phit->tris[tri_idx];
                Vec3f p0 = phitLoadVtxPos(&model_part->verts[tri->vtx_indices[0] + base_vtx]);
                Vec3f p1 = phitLoadVtxPos(&model_part->verts[tri->vtx_indices[1] + base_vtx]);
                Vec3f p2 = phitLoadVtxPos(&model_part->verts[tri->vtx_indices[2] + base_vtx]);
                Vec3f edge01;
                Vec3f edge12;
                Vec3f face_normal;

                edge01.x = p1.x - p0.x;
                edge01.y = p1.y - p0.y;
                edge01.z = p1.z - p0.z;
                edge12.x = p2.x - p1.x;
                edge12.y = p2.y - p1.y;
                edge12.z = p2.z - p1.z;

                face_normal = phitComputeCrossNormal(edge01, edge12);
                phitStorePlane(&phit->planes[plane_idx], face_normal, p0);
                plane_idx += 1;

                phit_tri->edge_plane_idx[0] = phit_tri->adj_tri_idx[0];
                phit_tri->edge_plane_idx[1] = phit_tri->adj_tri_idx[1];
                phit_tri->edge_plane_idx[2] = phit_tri->adj_tri_idx[2];
                phit->tri_flags[tri_idx] &= JFG_PHIT_TRI_FLAGS_CLEAR_MASK;
            }
        }
    }

    num_face_planes = plane_idx;

    for (batch_idx = 0; batch_idx < model->num_batches; batch_idx++) {
        JfgPhitModelBatch *batch = &model->batches[batch_idx];
        s16 tri_start = batch->tri_start;
        s16 base_vtx = batch->base_vtx_idx;
        s32 tri_end = model->batches[batch_idx + 1].tri_start;
        s32 tri_idx;

        if ((batch->flags & JFG_PHIT_BATCH_SKIP_MASK) != 0) {
            tri_end = tri_start - 1;
        }

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            JfgPhitModelTri *tri = &model->tris[tri_idx];

            if ((tri->flags & JFG_PHIT_TRI_FLAG_SKIP) == 0) {
                JfgPhitTri *phit_tri = &phit->tris[tri_idx];
                u16 face_plane_idx = phit_tri->face_plane_idx;
                JfgPhitPlane *face_plane = &phit->planes[face_plane_idx];
                s32 edge_idx;

                for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                    s32 next_slot = ((edge_idx + 1) < 3) ? (edge_idx + 1) : 0;
                    s32 opp_slot = ((next_slot + 1) < 3) ? (next_slot + 1) : 0;
                    u16 adj_plane_idx = phit_tri->edge_plane_idx[edge_idx];
                    s32 v0_idx = tri->vtx_indices[edge_idx] + base_vtx;
                    s32 v1_idx = tri->vtx_indices[next_slot] + base_vtx;
                    s32 v2_idx = tri->vtx_indices[opp_slot] + base_vtx;

                    if ((s32)adj_plane_idx < num_face_planes) {
                        JfgPhitPlane *adj_plane = &phit->planes[adj_plane_idx];
                        Vec3f p0 = phitLoadVtxPos(&model_part->verts[v0_idx]);
                        Vec3f p1 = phitLoadVtxPos(&model_part->verts[v1_idx]);
                        Vec3f p_ext;
                        Vec3f edge_dir;
                        Vec3f ext_dir;
                        Vec3f edge_normal;

                        p_ext.x = p0.x + ((adj_plane->nx + face_plane->nx) * JFG_PHIT_EXTRUDE_DIST);
                        p_ext.y = p0.y + ((adj_plane->ny + face_plane->ny) * JFG_PHIT_EXTRUDE_DIST);
                        p_ext.z = p0.z + ((adj_plane->nz + face_plane->nz) * JFG_PHIT_EXTRUDE_DIST);

                        edge_dir.x = p1.x - p0.x;
                        edge_dir.y = p1.y - p0.y;
                        edge_dir.z = p1.z - p0.z;
                        ext_dir.x = p_ext.x - p1.x;
                        ext_dir.y = p_ext.y - p1.y;
                        ext_dir.z = p_ext.z - p1.z;

                        edge_normal = phitComputeCrossNormal(edge_dir, ext_dir);

                        if (adj_plane_idx != face_plane_idx) {
                            JfgPhitTri *adj_tri = &phit->tris[adj_plane_idx];
                            Vec3f p2 = phitLoadVtxPos(&model_part->verts[v2_idx]);
                            f32 opp_dist;
                            f32 normal_dot;
                            s32 adj_edge;

                            for (adj_edge = 0; adj_edge < 3; adj_edge++) {
                                if (adj_tri->edge_plane_idx[adj_edge] == face_plane_idx) {
                                    adj_tri->edge_plane_idx[adj_edge] = (u16)((u32)plane_idx | JFG_PHIT_EDGE_SHARED_MASK);
                                }
                            }

                            opp_dist = adj_plane->d +
                                       (p2.x * adj_plane->nx) +
                                       (p2.y * adj_plane->ny) +
                                       (p2.z * adj_plane->nz);
                            if (opp_dist < 0.0f) {
                                phit->tri_flags[tri_idx] |= (u8)(1U << edge_idx);
                            }

                            normal_dot = (face_plane->nx * adj_plane->nx) +
                                         (face_plane->ny * adj_plane->ny) +
                                         (face_plane->nz * adj_plane->nz);
                            if (normal_dot < 0.0f) {
                                f32 abs_dy = (p1.y < p0.y) ? -edge_dir.y : edge_dir.y;
                                f32 xz_len = sqrtf((edge_dir.x * edge_dir.x) + (edge_dir.z * edge_dir.z));

                                if (abs_dy <= xz_len) {
                                    tri->flags |= (u8)((1U << edge_idx) << JFG_PHIT_EDGE_CONCAVE_SHIFT);
                                }
                            }
                        } else {
                            phit->tri_flags[tri_idx] |= (u8)(1U << edge_idx);
                        }

                        phit_tri->edge_plane_idx[edge_idx] = (u16)plane_idx;
                        phitStorePlane(&phit->planes[plane_idx], edge_normal, p0);
                        plane_idx += 1;
                    }
                }
            }
        }
    }
}
