/* Track ray-vs-triangle nearest intersection query and 3D Liang-Barsky AABB segment clipper. */

#include "game_api.h"
#include "subsystems/wave4a_player_b07.h"

s32 trackNearestIntersection(
    s32 attacker_addr,
    OpaquePtr ray_start_raw,
    OpaquePtr ray_end_raw,
    OpaquePtr out_hit_raw,
    s32 filter_flags,
    s32 require_flags
) {
    const Vec3f *ray_start = ray_start_raw;
    const Vec3f *ray_end = ray_end_raw;
    JfgTrackRayHit *out_hit = out_hit_raw;
    Wave4aPlayerJfgTrack *cur_track = trackGetGlobalTrack();
    Wave4aPlayerJfgTrackBlockV2 *cand_blocks[JFG_TRACK_MAX_CANDIDATES];
    u32 cand_xz_masks[JFG_TRACK_MAX_CANDIDATES];
    u8 cand_y_masks[JFG_TRACK_MAX_CANDIDATES];
    f32 cand_t[JFG_TRACK_MAX_CANDIDATES];
    s32 cand_count = 0;
    s32 block_idx;
    Vec3f ray_dir;
    s32 hit_found = 0;
    f32 best_t = 1.0f;
    Vec3f best_hit_pos;
    const Vec4f *best_plane = NULL;
    s32 best_surface_flags = 0;
    u8 best_surface_attr = 0;
    s32 eff_filter_flags;
    s32 cand_idx;

    for (block_idx = 0; block_idx < cur_track->num_blocks; block_idx++) {
        const JfgTrackBox16 *bounds = &cur_track->block_bounds[block_idx];
        Vec3f box_min;
        Vec3f box_max;
        Vec3f clip_start;
        Vec3f clip_end;
        f32 t_enter = 0.0f;
        f32 t_exit = 0.0f;

        box_min.x = (f32)bounds->min_x;
        box_min.y = (f32)bounds->min_y;
        box_min.z = (f32)bounds->min_z;
        box_max.x = (f32)bounds->max_x;
        box_max.y = (f32)bounds->max_y;
        box_max.z = (f32)bounds->max_z;

        clip_start = *ray_start;
        clip_end = *ray_end;

        if (trackClip3D(
                &clip_start.x,
                &clip_start.y,
                &clip_start.z,
                &clip_end.x,
                &clip_end.y,
                &clip_end.z,
                &box_min.x,
                &box_max.x,
                &t_enter,
                &t_exit
            ) != 0) {
            s32 min_x = (s32)clip_start.x;
            s32 min_y = (s32)clip_start.y;
            s32 min_z = (s32)clip_start.z;
            s32 max_x = (s32)clip_end.x;
            s32 max_y = (s32)clip_end.y;
            s32 max_z = (s32)clip_end.z;
            s32 j;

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

            cand_xz_masks[cand_count] = trackGetXZCompareMask(bounds, (s16)min_x, (s16)min_z, (s16)max_x, max_z);
            cand_y_masks[cand_count] = trackGetYCompareMask(bounds, (s16)min_y, (s16)max_y);
            cand_t[cand_count] = t_enter;
            cand_blocks[cand_count] = &cur_track->blocks[block_idx];

            for (j = cand_count; (j > 0) && (cand_t[j] < cand_t[j - 1]); j--) {
                f32 swap_t = cand_t[j];
                Wave4aPlayerJfgTrackBlockV2 *swap_block = cand_blocks[j];
                u32 swap_xz = cand_xz_masks[j];
                u8 swap_y = cand_y_masks[j];

                cand_t[j] = cand_t[j - 1];
                cand_t[j - 1] = swap_t;
                cand_blocks[j] = cand_blocks[j - 1];
                cand_blocks[j - 1] = swap_block;
                cand_xz_masks[j] = cand_xz_masks[j - 1];
                cand_xz_masks[j - 1] = swap_xz;
                cand_y_masks[j] = cand_y_masks[j - 1];
                cand_y_masks[j - 1] = swap_y;
            }

            cand_count++;
            if (cand_count >= JFG_TRACK_MAX_CANDIDATES) {
                break;
            }
        }
    }

    ray_dir.x = ray_end->x - ray_start->x;
    ray_dir.y = ray_end->y - ray_start->y;
    ray_dir.z = ray_end->z - ray_start->z;
    best_hit_pos = *ray_end;
    eff_filter_flags = (s32)((u32)filter_flags | JFG_TRACK_RAY_FILTER_MASK);

    for (cand_idx = 0; (cand_idx < cand_count) && (hit_found == 0); cand_idx++) {
        const Wave4aPlayerJfgTrackBlockV2 *block = cand_blocks[cand_idx];
        u32 cand_xz = cand_xz_masks[cand_idx];
        u8 cand_y = cand_y_masks[cand_idx];
        const Vec4f *planes = block->planes;
        s32 batch_idx;

        for (batch_idx = 0; batch_idx < block->num_batches; batch_idx++) {
            const Wave4aPlayerJfgTrackBatch *batch = &block->batches[batch_idx];
            s32 batch_flags = batch->flags;
            s16 tri_start = batch->tri_start;
            s16 tri_end = block->batches[batch_idx + 1].tri_start;
            s32 tri_idx;

            if ((batch_flags & eff_filter_flags) != 0) {
                continue;
            }
            if ((require_flags != 0) && ((batch_flags & require_flags) == 0)) {
                continue;
            }

            for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                u32 xz_hit = (u32)block->tri_xz_masks[tri_idx] & cand_xz;
                u8 y_hit = block->tri_y_masks[tri_idx] & cand_y;

                if (((xz_hit & JFG_TRACK_XZ_LO_MASK) != 0U) &&
                    ((xz_hit & JFG_TRACK_XZ_HI_MASK) != 0U) &&
                    (y_hit != 0U)) {
                    const JfgTrackTriPlanes *tp = &block->tri_planes[tri_idx];
                    const Vec4f *tri_plane = &planes[tp->plane_idx];
                    f32 end_dot = (tri_plane->x * ray_end->x) +
                                  (tri_plane->y * ray_end->y) +
                                  (tri_plane->z * ray_end->z) +
                                  tri_plane->w;

                    if (end_dot < 0.0f) {
                        f32 start_dot = (tri_plane->x * ray_start->x) +
                                        (tri_plane->y * ray_start->y) +
                                        (tri_plane->z * ray_start->z) +
                                        tri_plane->w;

                        if (start_dot >= 0.0f) {
                            f32 hit_t = start_dot / (start_dot - end_dot);
                            Vec3f hit_pt;
                            s32 inside = 1;
                            s32 edge_idx;

                            hit_pt.x = ray_start->x + (ray_dir.x * hit_t);
                            hit_pt.y = ray_start->y + (ray_dir.y * hit_t);
                            hit_pt.z = ray_start->z + (ray_dir.z * hit_t);

                            for (edge_idx = 0; (edge_idx < 3) && (inside != 0); edge_idx++) {
                                u16 edge_word = tp->edge_planes[edge_idx];
                                u16 flip_bit = edge_word & JFG_TRACK_EDGE_FLIP_BIT;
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
                                best_hit_pos = hit_pt;
                                best_surface_attr = cur_track->surfaces[batch->surface_idx].attr_07;
                                best_surface_flags = batch_flags;
                                best_plane = tri_plane;
                                hit_found = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    if ((require_flags == 0) &&
        (hitNearestIntersection(
             trackWordToOpaque(attacker_addr),
             ray_start_raw,
             &best_hit_pos,
             out_hit_raw,
             eff_filter_flags
         ) != 0)) {
        hit_found = 1;
    } else if (hit_found != 0) {
        f32 hx = ray_dir.x * best_t;
        f32 hy = ray_dir.y * best_t;
        f32 hz = ray_dir.z * best_t;

        out_hit->hit_flags = 0;
        out_hit->hit_pos = best_hit_pos;
        out_hit->normal.x = best_plane->x;
        out_hit->normal.y = best_plane->y;
        out_hit->normal.z = best_plane->z;
        out_hit->plane_w = best_plane->w;
        out_hit->hit_dist = sqrtf((hx * hx) + (hy * hy) + (hz * hz));
        out_hit->surface_flags = best_surface_flags;
        out_hit->surface_attr = (s32)best_surface_attr;
    } else {
        out_hit->hit_dist = sqrtf((ray_dir.x * ray_dir.x) + (ray_dir.y * ray_dir.y) + (ray_dir.z * ray_dir.z));
    }

    return hit_found;
}

s32 trackClip3D(
    f32 *x0,
    f32 *y0,
    f32 *z0,
    f32 *x1,
    f32 *y1,
    f32 *z1,
    f32 *box_min,
    f32 *box_max,
    f32 *out_t_enter,
    f32 *out_t_exit
) {
    f32 sx = *x0;
    f32 sy = *y0;
    f32 sz = *z0;
    f32 dx = *x1 - sx;
    f32 dy = *y1 - sy;
    f32 dz = *z1 - sz;
    f32 t_enter = 0.0f;
    f32 t_exit = 1.0f;

    if ((dx == 0.0f) &&
        (dy == 0.0f) &&
        (dz == 0.0f) &&
        (box_min[0] <= sx) && (sx <= box_max[0]) &&
        (box_min[1] <= sy) && (sy <= box_max[1]) &&
        (box_min[2] <= sz) && (sz <= box_max[2])) {
        *out_t_enter = 0.0f;
        *out_t_exit = 0.0f;
        return 1;
    }

    if ((player_helper_2(dx, box_min[0] - *x0, &t_enter, &t_exit) != 0) &&
        (player_helper_2(-dx, *x0 - box_max[0], &t_enter, &t_exit) != 0) &&
        (player_helper_2(dy, box_min[1] - *y0, &t_enter, &t_exit) != 0) &&
        (player_helper_2(-dy, *y0 - box_max[1], &t_enter, &t_exit) != 0) &&
        (player_helper_2(dz, box_min[2] - *z0, &t_enter, &t_exit) != 0) &&
        (player_helper_2(-dz, *z0 - box_max[2], &t_enter, &t_exit) != 0)) {
        if (t_exit < 1.0f) {
            *x1 = *x0 + (t_exit * dx);
            *y1 = *y0 + (t_exit * dy);
            *z1 = *z0 + (t_exit * dz);
        }
        *out_t_exit = t_exit;
        if (t_enter > 0.0f) {
            *x0 += t_enter * dx;
            *y0 += t_enter * dy;
            *z0 += t_enter * dz;
        }
        *out_t_enter = t_enter;
        return 1;
    }

    return 0;
}

s32 player_helper_2(f32 denom, f32 num, f32 *t_enter, f32 *t_exit) {
    if (denom > 0.0f) {
        f32 t = num / denom;

        if (*t_exit < t) {
            return 0;
        }
        if (*t_enter < t) {
            *t_enter = t;
        }
        return 1;
    }

    if (denom < 0.0f) {
        f32 t = num / denom;

        if (t < *t_enter) {
            return 0;
        }
        if (t < *t_exit) {
            *t_exit = t;
        }
        return 1;
    }

    if (num > 0.0f) {
        return 0;
    }

    return 1;
}
