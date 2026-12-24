/* Track collision polylist builder, spatial cell mask queries, and dynamic vertex lighting. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b12.h"

s32 trackMakePolylist(
    f32 seg_count_raw,
    OpaquePtr start_pts_raw,
    OpaquePtr end_pts_raw,
    f32 *radii,
    s32 exclude_flags,
    s32 include_flags,
    OpaquePtr ignore_obj,
    s8 unused_slot_byte,
    s32 unused_min_vec,
    s32 unused_max_vec,
    s32 unused_flags_copy,
    s32 unused_include_copy,
    s32 unused_ignore_copy
) {
    const Vec3f *start_pts = start_pts_raw;
    const Vec3f *end_pts = end_pts_raw;
    s32 seg_count = trackDecodeSegCount(seg_count_raw);
    s32 combined_exclude = exclude_flags | JFG_TRACK_POLY_EXCLUDE_DEFAULT;
    s32 min_x = JFG_TRACK_POLY_MARGIN_INIT;
    s32 max_x = -JFG_TRACK_POLY_MARGIN_INIT;
    s32 min_y = JFG_TRACK_POLY_MARGIN_INIT;
    s32 max_y = -JFG_TRACK_POLY_MARGIN_INIT;
    s32 min_z = JFG_TRACK_POLY_MARGIN_INIT;
    s32 max_z = -JFG_TRACK_POLY_MARGIN_INIT;
    Vec3f box_min;
    Vec3f box_max;
    JfgTrackHeader *track_hdr;
    JfgTrackBounds16 *block_bounds;
    Wave4aPlayerJfgTrackBlockV3 *blocks;
    Wave4aPlayerJfgTrackBlockV3 *matched_blocks[JFG_TRACK_MAX_MATCHED_BLOCKS];
    u32 xz_masks[JFG_TRACK_MAX_MATCHED_BLOCKS];
    u8 y_masks[JFG_TRACK_MAX_MATCHED_BLOCKS];
    s32 matched_count = 0;
    s32 block_idx;
    s32 pl_count = 0;
    s32 max_polys;
    BytePtr *pl_list;
    s16 *pl_grps;
    u16 *pl_polys;
    s32 match_idx;

    (void)unused_slot_byte;
    (void)unused_min_vec;
    (void)unused_max_vec;
    (void)unused_flags_copy;
    (void)unused_include_copy;
    (void)unused_ignore_copy;

    if (seg_count > 0) {
        s32 seg_idx;

        for (seg_idx = 0; seg_idx < seg_count; seg_idx++) {
            s32 sx = (s32)start_pts[seg_idx].x;
            s32 sy = (s32)start_pts[seg_idx].y;
            s32 sz = (s32)start_pts[seg_idx].z;
            s32 ex = (s32)end_pts[seg_idx].x;
            s32 ey = (s32)end_pts[seg_idx].y;
            s32 ez = (s32)end_pts[seg_idx].z;
            s32 radius = (s32)radii[seg_idx];

            if (max_x < (sx + radius)) {
                max_x = sx + radius;
            }
            if ((sx - radius) < min_x) {
                min_x = sx - radius;
            }
            if (max_y < (sy + radius)) {
                max_y = sy + radius;
            }
            if ((sy - radius) < min_y) {
                min_y = sy - radius;
            }
            if (max_z < (sz + radius)) {
                max_z = sz + radius;
            }
            if ((sz - radius) < min_z) {
                min_z = sz - radius;
            }
            if (max_x < (ex + radius)) {
                max_x = ex + radius;
            }
            if ((ex - radius) < min_x) {
                min_x = ex - radius;
            }
            if (max_y < (ey + radius)) {
                max_y = ey + radius;
            }
            if ((ey - radius) < min_y) {
                min_y = ey - radius;
            }
            if (max_z < (ez + radius)) {
                max_z = ez + radius;
            }
            if ((ez - radius) < min_z) {
                min_z = ez - radius;
            }
        }

        if (max_x < min_x) {
            s32 swap_val = min_x;
            min_x = max_x;
            max_x = swap_val;
        }
        if (max_y < min_y) {
            s32 swap_val = min_y;
            min_y = max_y;
            max_y = swap_val;
        }
        if (max_z < min_z) {
            s32 swap_val = min_z;
            min_z = max_z;
            max_z = swap_val;
        }

        min_x -= JFG_TRACK_POLY_BOX_PAD;
        min_y -= JFG_TRACK_POLY_BOX_PAD;
        min_z -= JFG_TRACK_POLY_BOX_PAD;
        max_x += JFG_TRACK_POLY_BOX_PAD;
        max_y += JFG_TRACK_POLY_BOX_PAD;
        max_z += JFG_TRACK_POLY_BOX_PAD;
    }

    box_min.x = (f32)min_x;
    box_min.y = (f32)min_y;
    box_min.z = (f32)min_z;
    box_max.x = (f32)max_x;
    box_max.y = (f32)max_y;
    box_max.z = (f32)max_z;
    trackCallHitMakePolylist(&box_min, &box_max, combined_exclude, include_flags, ignore_obj);

    track_hdr = trackGetCurrentTrack();
    block_bounds = track_hdr->block_bounds;
    blocks = track_hdr->blocks;

    for (block_idx = 0; block_idx < track_hdr->block_count; block_idx++) {
        JfgTrackBounds16 *bounds = &block_bounds[block_idx];

        if (((bounds->max_x + JFG_TRACK_POLY_BOX_PAD) < min_x) ||
            (max_x < (bounds->min_x - JFG_TRACK_POLY_BOX_PAD)) ||
            ((bounds->max_y + JFG_TRACK_POLY_BOX_PAD) < min_y) ||
            (max_y < (bounds->min_y - JFG_TRACK_POLY_BOX_PAD)) ||
            ((bounds->max_z + JFG_TRACK_POLY_BOX_PAD) < min_z) ||
            (max_z < (bounds->min_z - JFG_TRACK_POLY_BOX_PAD))) {
            continue;
        }

        xz_masks[matched_count] = trackQueryXZCompareMask(
            bounds,
            (s16)min_x,
            (s16)min_z,
            (s16)max_x,
            max_z
        );
        y_masks[matched_count] = (u8)getYCompareMask(bounds, (s16)min_y, (s16)max_y);
        matched_blocks[matched_count] = &blocks[block_idx];
        matched_count++;
        if (matched_count == JFG_TRACK_MAX_MATCHED_BLOCKS) {
            break;
        }
    }

    if (matched_count == 0) {
        PLno = 0;
        return 0;
    }

    max_polys = trackGetLevelLimits()->max_track_polys;
    pl_list = PLlist;
    pl_grps = trackGetPolylistGroups();
    pl_polys = trackGetPolylistTris();

    for (match_idx = 0; match_idx < matched_count; match_idx++) {
        Wave4aPlayerJfgTrackBlockV3 *block = matched_blocks[match_idx];
        u32 xz_mask = xz_masks[match_idx];
        u8 y_mask = y_masks[match_idx];
        u16 grp_idx;

        pl_list[pl_count] = trackEncodePolylistBlock(block);
        pl_count++;

        for (grp_idx = 0; grp_idx < block->group_count; grp_idx++) {
            Wave4aPlayerJfgTrackGroup *group = &block->groups[grp_idx];
            s32 grp_flags = group->flags;
            u16 tri_start;
            u16 tri_end;
            u16 tri_idx;

            if (((grp_flags & include_flags) == 0) && ((grp_flags & combined_exclude) != 0)) {
                continue;
            }

            tri_start = group->tri_start;
            tri_end = block->groups[grp_idx + 1U].tri_start;

            for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                u32 mask_overlap = block->tri_xz_masks[tri_idx] & xz_mask;

                if (((mask_overlap & JFG_TRACK_MASK_LOW16) == 0U) ||
                    ((mask_overlap & JFG_TRACK_MASK_HIGH16) == 0U) ||
                    ((block->tri_y_masks[tri_idx] & y_mask & JFG_TRACK_Y_MASK_BITS) == 0U)) {
                    continue;
                }

                pl_list[pl_count] = trackEncodePolylistTri(&block->tris[tri_idx]);
                pl_grps[pl_count] = (s16)grp_idx;
                pl_polys[pl_count] = tri_idx;
                pl_count++;

                if (pl_count >= max_polys) {
                    PLno = pl_count;
                    return 1;
                }
            }
        }
    }

    PLno = pl_count;
    return 0;
}

f32 getXZCompareMask(OpaquePtr bounds_raw, s16 min_x, s16 min_z, s16 max_x, s32 max_z) {
    const JfgTrackBounds16 *bounds = bounds_raw;
    s32 q_min_x = min_x;
    s32 q_min_z = min_z;
    s32 q_max_x = max_x;
    s32 q_max_z = max_z;
    u32 mask = 0U;
    s32 step_x;
    s32 step_z;
    s32 cell_min;
    s32 cell_max;
    u32 bit;

    if (bounds == NULL) {
        return 0.0f;
    }

    if (q_max_x < bounds->min_x) {
        q_max_x = bounds->min_x;
    }
    if (q_min_x < bounds->min_x) {
        q_min_x = bounds->min_x;
    }
    if (q_max_z < bounds->min_z) {
        q_max_z = bounds->min_z;
    }
    if (q_min_z < bounds->min_z) {
        q_min_z = bounds->min_z;
    }
    if (bounds->max_x < q_max_x) {
        q_max_x = bounds->max_x;
    }
    if (bounds->max_x < q_min_x) {
        q_min_x = bounds->max_x;
    }
    if (bounds->max_z < q_max_z) {
        q_max_z = bounds->max_z;
    }
    if (bounds->max_z < q_min_z) {
        q_min_z = bounds->max_z;
    }

    step_x = ((s32)(bounds->max_x - bounds->min_x) >> 4) + 1;
    cell_min = bounds->min_x;
    cell_max = cell_min + step_x;
    bit = 1U;

    while (bit < JFG_TRACK_XZ_MASK_BIT_LIMIT) {
        if ((cell_max >= q_min_x) && (q_max_x >= cell_min)) {
            mask |= bit;
        }
        bit <<= 1;
        cell_max += step_x;
        cell_min += step_x;
    }

    step_z = ((s32)(bounds->max_z - bounds->min_z) >> 4) + 1;
    cell_min = bounds->min_z;
    cell_max = cell_min + step_z;

    while (bit != 0U) {
        if ((cell_max >= q_min_z) && (q_max_z >= cell_min)) {
            mask |= bit;
        }
        bit <<= 1;
        cell_max += step_z;
        cell_min += step_z;
    }

    return trackPackCompareMaskF32(mask);
}

s32 getYCompareMask(OpaquePtr bounds_raw, s16 min_y, s16 max_y) {
    const JfgTrackBounds16 *bounds = bounds_raw;
    s32 q_min_y = min_y;
    s32 q_max_y = max_y;
    u32 mask = 0U;
    s32 step_y;
    s32 cell_min;
    s32 cell_max;
    u32 bit;

    if (bounds == NULL) {
        return 0;
    }

    if (q_max_y < bounds->min_y) {
        q_max_y = bounds->min_y;
    }
    if (q_min_y < bounds->min_y) {
        q_min_y = bounds->min_y;
    }
    if (bounds->max_y < q_max_y) {
        q_max_y = bounds->max_y;
    }
    if (bounds->max_y < q_min_y) {
        q_min_y = bounds->max_y;
    }

    step_y = ((s32)(bounds->max_y - bounds->min_y) >> 3) + 1;
    cell_min = bounds->min_y;
    cell_max = cell_min + step_y;
    bit = 1U;

    while (bit < JFG_TRACK_Y_MASK_BIT_LIMIT) {
        if ((cell_max >= q_min_y) && (q_max_y >= cell_min)) {
            mask |= bit;
        }
        bit <<= 1;
        cell_max += step_y;
        cell_min += step_y;
    }

    return (s32)mask;
}

void trackLightAsm(
    OpaquePtr track_raw,
    OpaquePtr light_raw,
    BytePtr vis_flags,
    s32 unused_reg_a,
    s32 unused_reg_b,
    s32 unused_reg_c,
    s32 unused_reg_d,
    s32 unused_reg_e,
    OpaquePtr unused_stack_buf
) {
    JfgTrackHeader *track_hdr = track_raw;
    const JfgTrackLight *light = light_raw;
    const u8 *block_visible = vis_flags;
    const u8 *peak_rgb = light->color_ramp[JFG_TRACK_LIGHT_PEAK_IDX];
    Wave4aPlayerJfgTrackBlockV3 *matched_blocks[JFG_TRACK_LIGHT_MAX_BLOCKS];
    s32 matched_count = 0;
    s32 rad_i;
    s32 lx_i;
    s32 ly_i;
    s32 lz_i;
    s32 min_x;
    s32 min_y;
    s32 min_z;
    s32 max_x;
    s32 max_y;
    s32 max_z;
    u32 diameter;
    s32 block_idx;
    s32 match_idx;

    (void)unused_reg_a;
    (void)unused_reg_b;
    (void)unused_reg_c;
    (void)unused_reg_d;
    (void)unused_reg_e;
    (void)unused_stack_buf;

    if ((peak_rgb[0] == 0U) && (peak_rgb[1] == 0U) && (peak_rgb[2] == 0U)) {
        return;
    }

    rad_i = (s32)light->radius;
    lx_i = (s32)light->pos.x;
    ly_i = (s32)light->pos.y;
    lz_i = (s32)light->pos.z;
    min_x = lx_i - rad_i;
    min_y = ly_i - rad_i;
    min_z = lz_i - rad_i;
    max_x = lx_i + rad_i;
    max_y = ly_i + rad_i;
    max_z = lz_i + rad_i;

    for (block_idx = 0; block_idx < track_hdr->block_count; block_idx++) {
        const JfgTrackBounds16 *bounds = &track_hdr->block_bounds[block_idx];

        if ((block_visible[block_idx] != 0U) &&
            (bounds->max_x >= min_x) &&
            (bounds->max_y >= min_y) &&
            (bounds->max_z >= min_z) &&
            (max_x >= bounds->min_x) &&
            (max_y >= bounds->min_y) &&
            (max_z >= bounds->min_z) &&
            (matched_count < JFG_TRACK_LIGHT_MAX_BLOCKS)) {
            matched_blocks[matched_count] = &track_hdr->blocks[block_idx];
            matched_count++;
        }
    }

    if (matched_count == 0) {
        return;
    }

    diameter = (u32)(rad_i << 1);

    for (match_idx = 0; match_idx < matched_count; match_idx++) {
        Wave4aPlayerJfgTrackBlockV3 *block = matched_blocks[match_idx];
        s32 vtx_count = block->vtx_count;
        u16 *mask_ptr = block->light_buf->lit_mask_words;
        Wave4aPlayerJfgTrackVertexV4 *verts = block->vertices;
        u32 cur_word = *mask_ptr;
        u32 bit = 1U;
        u8 lit_any = 0U;
        s32 vtx_idx;

        if (vtx_count <= 0) {
            continue;
        }

        for (vtx_idx = 0; vtx_idx < vtx_count; vtx_idx++) {
            Wave4aPlayerJfgTrackVertexV4 *vtx = &verts[vtx_idx];
            s32 vx = vtx->x;
            s32 vy = vtx->y;
            s32 vz = vtx->z;

            if (((u32)(vx - min_x) <= diameter) &&
                ((u32)(vy - min_y) <= diameter) &&
                ((u32)(vz - min_z) <= diameter)) {
                f32 dx = (f32)vx - light->pos.x;
                f32 dy = (f32)vy - light->pos.y;
                f32 dz = (f32)vz - light->pos.z;
                f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

                if (dist_sq < light->radius_sq) {
                    const u8 *src_rgb;

                    lit_any = 1U;
                    cur_word |= bit;

                    if (dist_sq < light->inner_radius_sq) {
                        src_rgb = peak_rgb;
                    } else {
                        s32 ramp_idx = (s32)((light->radius - sqrtf(dist_sq)) * light->falloff_scale);
                        src_rgb = light->color_ramp[ramp_idx];
                    }

                    if (vtx->r < src_rgb[0]) {
                        vtx->r = src_rgb[0];
                    }
                    if (vtx->g < src_rgb[1]) {
                        vtx->g = src_rgb[1];
                    }
                    if (vtx->b < src_rgb[2]) {
                        vtx->b = src_rgb[2];
                    }
                }
            }

            bit = (bit << 1) & JFG_TRACK_MASK_LOW16;
            if (bit == 0U) {
                *mask_ptr = (u16)cur_word;
                mask_ptr++;
                cur_word = *mask_ptr;
                bit = 1U;
            }
        }

        *mask_ptr = (u16)cur_word;
        block->lit_flags |= lit_any;
    }
}
