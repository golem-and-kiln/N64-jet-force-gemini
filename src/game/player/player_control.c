/* Track geometry ray-cylinder/ray-sphere intersection tests and polygon edge buffering. */

#include "game_api.h"
#include "subsystems/wave4a_player_b05.h"

s32 trackCylinderIntersect(
    OpaquePtr ray_origin_raw,
    OpaquePtr ray_dir_raw,
    OpaquePtr cyl_origin_raw,
    OpaquePtr cyl_axis_raw,
    f32 radius,
    f32 *out_t0,
    f32 *out_t1
) {
    const Vec3f *ray_origin = ray_origin_raw;
    const Vec3f *ray_dir = ray_dir_raw;
    const Vec3f *cyl_origin = cyl_origin_raw;
    const Vec3f *cyl_axis = cyl_axis_raw;
    f32 dx = ray_origin->x - cyl_origin->x;
    f32 dy = ray_origin->y - cyl_origin->y;
    f32 dz = ray_origin->z - cyl_origin->z;
    f32 cross_x = (ray_dir->y * cyl_axis->z) - (cyl_axis->y * ray_dir->z);
    f32 cross_y = (ray_dir->z * cyl_axis->x) - (cyl_axis->z * ray_dir->x);
    f32 cross_z = (ray_dir->x * cyl_axis->y) - (cyl_axis->x * ray_dir->y);
    f32 cross_len_sq = (cross_x * cross_x) + (cross_y * cross_y) + (cross_z * cross_z);
    f32 cross_len;
    f32 norm_x;
    f32 norm_y;
    f32 norm_z;
    f32 signed_dist;
    f32 abs_dist;
    s32 hit;

    if (cross_len_sq == 0.0f) {
        return 0;
    }

    cross_len = sqrtf(cross_len_sq);
    norm_x = cross_x / cross_len;
    norm_y = cross_y / cross_len;
    norm_z = cross_z / cross_len;

    signed_dist = (dx * norm_x) + (dy * norm_y) + (dz * norm_z);
    abs_dist = (signed_dist < 0.0f) ? -signed_dist : signed_dist;
    hit = (abs_dist <= radius) ? 1 : 0;

    if (hit != 0) {
        f32 dc_x = (dy * cyl_axis->z) - (cyl_axis->y * dz);
        f32 dc_y = (dz * cyl_axis->x) - (cyl_axis->z * dx);
        f32 dc_z = (dx * cyl_axis->y) - (cyl_axis->x * dy);
        f32 t_mid = -((dc_x * norm_x) + (dc_y * norm_y) + (dc_z * norm_z)) / cross_len;
        f32 ortho_x = (norm_y * cyl_axis->z) - (cyl_axis->y * norm_z);
        f32 ortho_y = (norm_z * cyl_axis->x) - (cyl_axis->z * norm_x);
        f32 ortho_z = (norm_x * cyl_axis->y) - (cyl_axis->x * norm_y);
        f32 ortho_len = sqrtf((ortho_x * ortho_x) + (ortho_y * ortho_y) + (ortho_z * ortho_z));
        f32 dir_proj;
        f32 half_span;

        ortho_x /= ortho_len;
        ortho_y /= ortho_len;
        ortho_z /= ortho_len;

        dir_proj = (ray_dir->x * ortho_x) + (ray_dir->y * ortho_y) + (ray_dir->z * ortho_z);
        half_span = sqrtf((radius * radius) - (abs_dist * abs_dist)) / dir_proj;
        if (half_span < 0.0f) {
            half_span = -half_span;
        }

        *out_t0 = t_mid - half_span;
        *out_t1 = t_mid + half_span;
    }

    return hit;
}

s32 trackSphereIntersect(
    OpaquePtr ray_origin_raw,
    OpaquePtr ray_dir_raw,
    OpaquePtr sphere_center_raw,
    f32 radius,
    f32 *out_t0,
    f32 *out_t1
) {
    const Vec3f *ray_origin = ray_origin_raw;
    const Vec3f *ray_dir = ray_dir_raw;
    const Vec3f *sphere_center = sphere_center_raw;
    f32 dx = ray_origin->x - sphere_center->x;
    f32 dy = ray_origin->y - sphere_center->y;
    f32 dz = ray_origin->z - sphere_center->z;
    f32 proj = (dx * ray_dir->x) + (dy * ray_dir->y) + (dz * ray_dir->z);
    f32 proj_sq = proj * proj;
    f32 c_term = ((dx * dx) + (dy * dy) + (dz * dz)) - (radius * radius);
    s32 hit = (c_term <= proj_sq) ? 1 : 0;

    if (hit != 0) {
        f32 half_span = sqrtf(proj_sq - c_term);
        f32 neg_proj = -proj;

        *out_t0 = neg_proj - half_span;
        *out_t1 = neg_proj + half_span;
    }

    return hit;
}

void player_helper_1(void) {
    const s32 *pl_list = jfgGetPLlist();
    const s16 *pl_grps = jfgGetPLgrps();
    const s16 *pl_polys = jfgGetPLpolys();
    JfgTrackEdge *edges = jfgGetTrackEdges();
    const JfgTrackLevelHeader *level_hdr = jfgGetGlobalLevel();
    JfgTrackBlock *block = NULL;
    s32 list_idx;

    gEngineStateVar_132 = 0;

    for (list_idx = 0; list_idx < PLno; list_idx++) {
        s32 list_entry = pl_list[list_idx];
        s16 tri_idx;
        s16 group_idx;
        const JfgTrackTri *tri;
        const JfgTrackVertex *vtx_base;
        u8 poly_mask;
        s32 edge_idx;

        if (list_entry > 0) {
            block = jfgDecodeTrackBlock(list_entry);
            continue;
        }

        tri_idx = pl_polys[list_idx];
        group_idx = pl_grps[list_idx];
        tri = &block->tris[tri_idx];
        vtx_base = &block->vertices[block->groups[group_idx].base_vtx];
        poly_mask = block->poly_edge_mask[tri_idx];

        for (edge_idx = 0; edge_idx < 3; edge_idx++) {
            s32 edge_bit = 1 << edge_idx;
            s32 next_edge_idx;
            const JfgTrackVertex *v0;
            const JfgTrackVertex *v1;
            JfgTrackEdge *edge;
            f32 dx;
            f32 dy;
            f32 dz;
            f32 len;

            if ((poly_mask & (u8)edge_bit) == 0U) {
                continue;
            }

            next_edge_idx = (edge_idx + 1 >= 3) ? 0 : (edge_idx + 1);
            v0 = &vtx_base[tri->vtx_idx[edge_idx]];
            v1 = &vtx_base[tri->vtx_idx[next_edge_idx]];
            edge = &edges[gEngineStateVar_132];

            edge->p0.x = (f32)v0->x;
            edge->p0.y = (f32)v0->y;
            edge->p0.z = (f32)v0->z;
            edge->p1.x = (f32)v1->x;
            edge->p1.y = (f32)v1->y;
            edge->p1.z = (f32)v1->z;

            dx = edge->p1.x - edge->p0.x;
            dy = edge->p1.y - edge->p0.y;
            dz = edge->p1.z - edge->p0.z;
            len = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
            edge->length = len;

            if (len > 0.0f) {
                edge->block = block;
                edge->dir.x = dx / len;
                edge->dir.y = dy / len;
                edge->dir.z = dz / len;
                edge->edge_flag = ((tri->flags & (u8)(edge_bit << 2)) != 0U) ? 1 : 0;
                edge->group_idx = group_idx;

                gEngineStateVar_132++;
                if (gEngineStateVar_132 >= (s32)level_hdr->max_track_edges) {
                    return;
                }
            }
        }
    }
}
