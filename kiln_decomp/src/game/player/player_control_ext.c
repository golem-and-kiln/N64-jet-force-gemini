/* Track cylinder height queries and 2D XZ point-to-segment distance checks. */

#include "game_api.h"
#include "subsystems/wave4a_player_b06.h"

s32 trackCylinderHeights(
    f32 x,
    f32 z,
    f32 y_min,
    f32 y_max,
    f32 radius,
    s32 exclude_flags,
    s32 ceiling_mode,
    BytePtr *out_hits
) {
    JfgTrack *trk = jfgGetTrackData();
    s32 block_indices[JFG_TRACK_MAX_CUBE_BLOCKS];
    s32 x_i = (s32)x;
    s32 z_i = (s32)z;
    s32 y_min_i = (s32)y_min;
    s32 y_max_i = (s32)y_max;
    s32 rad_i = (s32)radius;
    s16 box_min_x = (s16)(x_i - rad_i);
    s16 box_min_y = (s16)y_min_i;
    s16 box_min_z = (s16)(z_i - rad_i);
    s16 box_max_x = (s16)(x_i + rad_i);
    s16 box_max_y = (s16)y_max_i;
    s16 box_max_z = (s16)(z_i + rad_i);
    s32 block_count;
    s32 hit_count = 0;
    s32 stop_search = 0;
    s32 block_pos;

    if (out_hits != NULL) {
        *out_hits = NULL;
    }

    block_count = trackGetCubeBlockList(
        block_indices,
        (s32)box_min_x,
        (s32)box_min_y,
        (s32)box_min_z,
        box_max_x,
        box_max_y,
        box_max_z
    );
    if ((block_count == 0) || (block_count >= JFG_TRACK_MAX_CUBE_BLOCKS)) {
        return 0;
    }

    for (block_pos = 0; (block_pos < block_count) && (stop_search == 0); block_pos++) {
        s32 block_idx = block_indices[block_pos];
        Wave4aPlayerJfgTrackBlock *block = &trk->blocks[block_idx];
        u32 xz_mask = jfgTrackXZCompareMask(
            &trk->block_boxes[block_idx],
            box_min_x,
            box_min_z,
            box_max_x,
            (s32)box_max_z
        );
        s32 batch_idx;

        for (batch_idx = 0; (batch_idx < block->num_batches) && (stop_search == 0); batch_idx++) {
            JfgTrackBatch *batch = &block->batches[batch_idx];
            Wave4aPlayerJfgTrackVertex *vtx_base = &block->vertices[batch->vtx_base];
            s16 tri_idx = batch->tri_start;
            s16 tri_end = block->batches[batch_idx + 1].tri_start;
            s8 surface_type;

            if ((batch->flags & JFG_TRACK_BATCH_FLAG_SURFACE) != 0) {
                surface_type = JFG_TRACK_DEFAULT_SURFACE;
            } else {
                surface_type = trk->textures[batch->tex_idx].surface_type;
            }

            if ((batch->flags & exclude_flags) != 0) {
                continue;
            }

            for (; (tri_idx < tri_end) && (stop_search == 0); tri_idx++) {
                u32 tri_xz = block->tri_xz_masks[tri_idx] & xz_mask;
                Vec4f *plane = &block->planes[block->tri_plane_refs[tri_idx].plane_idx];
                Wave4aPlayerJfgTrackTri *tri;
                Wave4aPlayerJfgTrackVertex *v0;
                Wave4aPlayerJfgTrackVertex *v1;
                Wave4aPlayerJfgTrackVertex *v2;
                s32 in_tri;

                if (((tri_xz >> 16) == 0U) || ((tri_xz & 0xFFFFU) == 0U)) {
                    continue;
                }
                if ((ceiling_mode == 0) ? (plane->y <= 0.0f) : (plane->y >= 0.0f)) {
                    continue;
                }

                tri = &block->tris[tri_idx];
                v0 = &vtx_base[tri->v0];
                v1 = &vtx_base[tri->v1];
                v2 = &vtx_base[tri->v2];

                if ((v0->y < box_min_y) && (v1->y < box_min_y) && (v2->y < box_min_y)) {
                    continue;
                }
                if ((v0->y > box_max_y) && (v1->y > box_max_y) && (v2->y > box_max_y)) {
                    continue;
                }

                if (ceiling_mode != 0) {
                    in_tri = mathXZInTri(x_i, z_i, v2, v1, v0);
                } else {
                    in_tri = mathXZInTri(x_i, z_i, v0, v1, v2);
                }

                if (in_tri == 0) {
                    f32 radius_sq = radius * radius;
                    if ((player_helper_3(x, z, (f32)v0->x, (f32)v0->z, (f32)v1->x, (f32)v1->z, radius_sq) != 0) ||
                        (player_helper_3(x, z, (f32)v1->x, (f32)v1->z, (f32)v2->x, (f32)v2->z, radius_sq) != 0) ||
                        (player_helper_3(x, z, (f32)v2->x, (f32)v2->z, (f32)v0->x, (f32)v0->z, radius_sq) != 0)) {
                        in_tri = 1;
                    }
                }

                if (in_tri != 0) {
                    f32 hit_y = -(((plane->x * x) + (plane->z * z) + plane->w) / plane->y);

                    if (out_hits != NULL) {
                        jfgRecordTrackHeightHit(hit_count, hit_y, plane, batch->flags, surface_type);
                        hit_count++;
                        if (hit_count >= JFG_TRACK_MAX_HEIGHT_HITS) {
                            stop_search = 1;
                        }
                    } else if ((y_min <= hit_y) && (hit_y <= y_max)) {
                        return 1;
                    }
                }
            }
        }
    }

    if (out_hits != NULL) {
        jfgSortTrackHeightHits(hit_count, out_hits);
    }
    return hit_count;
}

s32 player_helper_3(f32 px, f32 pz, f32 ax, f32 az, f32 bx, f32 bz, f32 radius_sq) {
    f32 dx = bx - ax;
    f32 dz = bz - az;
    f32 len_sq = (dx * dx) + (dz * dz);
    s32 hit = 0;

    if (len_sq > 0.0f) {
        f32 t = (((px - ax) * dx) + ((pz - az) * dz)) / len_sq;
        if ((t >= 0.0f) && (t <= 1.0f)) {
            f32 proj_dx = px - ((t * dx) + ax);
            f32 proj_dz = pz - ((t * dz) + az);
            if (((proj_dx * proj_dx) + (proj_dz * proj_dz)) <= radius_sq) {
                hit = 1;
            }
        }
    }

    if (hit == 0) {
        f32 end_dx = px - ax;
        f32 end_dz = pz - az;
        if (((end_dx * end_dx) + (end_dz * end_dz)) <= radius_sq) {
            hit = 1;
        }
    }

    return hit;
}
