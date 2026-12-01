/* Track collision intersection solver for multi-sphere player/object rigs. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b11.h"

static void trackRecordPartSubHit(
    Vec3f *push_accum,
    const JfgTrackHitInfo *hit_info,
    u32 part_mask_bit,
    u32 *pass_hit_mask,
    s32 *hit_this_subiter
) {
    push_accum->x += hit_info->plane_normal.x;
    *pass_hit_mask |= part_mask_bit;
    *hit_this_subiter = 1;
    push_accum->y += hit_info->plane_normal.y;
    push_accum->z += hit_info->plane_normal.z;
}

s32 trackGetPlayerIntersect(
    s32 ignore_obj_addr,
    OpaquePtr player_pos_raw,
    s32 prev_pos_addr,
    f32 *cur_pos_raw,
    f32 *radii,
    OpaquePtr part_deltas_raw,
    u16 *poly_flags,
    s32 hit_info_addr,
    s32 part_count,
    s32 *out_type3_idx,
    OpaquePtr push_accum_raw
) {
    OpaquePtr ignore_obj = jfgTrackIgnoreObjFromWord(ignore_obj_addr);
    Vec3f *player_pos = player_pos_raw;
    Vec3f *prev_pos = jfgTrackVec3ArrayFromWord(prev_pos_addr);
    Vec3f *cur_pos = jfgTrackVec3ArrayFromFloats(cur_pos_raw);
    const Vec3f *part_deltas = part_deltas_raw;
    JfgTrackHitInfo *hit_infos = jfgTrackHitArrayFromWord(hit_info_addr);
    Vec3f *push_accum = push_accum_raw;
    f32 min_dist_limit = 0.0f;
    u32 total_hit_mask = 0U;
    u32 pass_hit_mask = 0U;
    s32 iter_count = 0;
    s32 crush_resolved = 0;
    s32 i;

    push_accum->x = 0.0f;
    push_accum->y = 0.0f;
    push_accum->z = 0.0f;
    *out_type3_idx = -1;

    if (part_count > 0) {
        s32 unroll_rem = part_count & 3;

        for (i = 0; i < part_count; i++) {
            JfgTrackHitInfo *hit = &hit_infos[i];
            f32 init_dist_sq = (i < unroll_rem) ? gEngineDataVar_617 : gEngineDataVar_618;

            hit->hit_obj = NULL;
            hit->hit_flags = 0U;
            hit->hit_normal.x = 0.0f;
            hit->hit_normal.y = 0.0f;
            hit->hit_normal.z = 0.0f;
            hit->plane_normal.x = 0.0f;
            hit->plane_normal.y = 0.0f;
            hit->plane_normal.z = 0.0f;
            hit->dist_sq = init_dist_sq;
            hit->surface_type = 0U;
            hit->surface_flags = 0U;
            hit->ceiling_flag = 0U;
            hit->hit_sub_type = 0;
        }
    }

    min_dist_limit = gEngineDataVar_619;
    player_helper_1();
    hitPolyEdgeBuffer();

    do {
        s32 part_idx = 0;
        u32 part_mask_bit = 1U;

        pass_hit_mask = 0U;

        do {
            u16 cur_flags = poly_flags[part_idx];
            f32 cur_radius = radii[part_idx];

            if ((cur_flags & JFG_TRACK_POLY_SKIP_FLAG) == 0U) {
                Vec3f *part_prev = &prev_pos[part_idx];
                Vec3f *part_cur = &cur_pos[part_idx];
                JfgTrackHitInfo *part_hit = &hit_infos[part_idx];
                s32 sub_hit_count = 0;
                s32 hit_this_subiter = 0;

                do {
                    hit_this_subiter = 0;

                    if (hitPolyPlaneTest(ignore_obj, part_prev, part_cur, part_hit, cur_radius, cur_flags, 0.0f) != 0) {
                        trackRecordPartSubHit(push_accum, part_hit, part_mask_bit, &pass_hit_mask, &hit_this_subiter);
                    }
                    if (objects_helper_44(part_prev, part_cur, part_hit, cur_radius, cur_flags, 0.0f) != 0) {
                        trackRecordPartSubHit(push_accum, part_hit, part_mask_bit, &pass_hit_mask, &hit_this_subiter);
                    }
                    if (hitPolyEdgeTest(part_prev, part_cur, part_hit, cur_radius, cur_flags) != 0) {
                        trackRecordPartSubHit(push_accum, part_hit, part_mask_bit, &pass_hit_mask, &hit_this_subiter);
                    }
                    if (objects_helper_45(part_prev, part_cur, part_hit, cur_radius, cur_flags) != 0) {
                        trackRecordPartSubHit(push_accum, part_hit, part_mask_bit, &pass_hit_mask, &hit_this_subiter);
                    }

                    if (hit_this_subiter != 0) {
                        sub_hit_count += 1;
                        if (part_hit->surface_type == JFG_TRACK_SURFACE_TYPE_SPECIAL) {
                            *out_type3_idx = part_idx;
                        }
                        if (sub_hit_count >= JFG_TRACK_MAX_PART_SUBITERS) {
                            hit_this_subiter = 0;
                            *part_cur = *part_prev;
                            part_hit->dist_sq = 0.0f;
                            part_hit->hit_flags |= JFG_TRACK_HIT_FLAG_STUCK_LIMIT;
                        } else if (((part_hit->hit_flags & JFG_TRACK_HIT_FLAG_FLOOR_MASK) != 0U) &&
                                   ((part_hit->hit_flags & JFG_TRACK_HIT_FLAG_CEIL_MASK) != 0U)) {
                            hit_this_subiter = 0;
                            *part_cur = *part_prev;
                            part_hit->dist_sq = 0.0f;
                        }
                    }
                } while (hit_this_subiter != 0);
            }

            part_idx += 1;
            part_mask_bit <<= 1;
        } while (part_idx < part_count);

        if ((pass_hit_mask != 0U) && (part_deltas != NULL)) {
            s32 best_part_idx = 0;
            f32 best_dist_sq = min_dist_limit;
            u32 check_bit = 1U;

            for (i = 0; i < part_count; i++) {
                if (((pass_hit_mask & check_bit) != 0U) && (hit_infos[i].dist_sq < best_dist_sq)) {
                    best_part_idx = i;
                    best_dist_sq = hit_infos[i].dist_sq;
                }
                check_bit <<= 1;
            }

            hit_infos[best_part_idx].hit_flags |= JFG_TRACK_HIT_FLAG_PRIMARY;
            player_pos->x = cur_pos[best_part_idx].x - part_deltas[best_part_idx].x;
            player_pos->y = cur_pos[best_part_idx].y - part_deltas[best_part_idx].y;
            player_pos->z = cur_pos[best_part_idx].z - part_deltas[best_part_idx].z;

            for (i = 0; i < part_count; i++) {
                cur_pos[i].x = part_deltas[i].x + player_pos->x;
                cur_pos[i].y = part_deltas[i].y + player_pos->y;
                cur_pos[i].z = part_deltas[i].z + player_pos->z;
            }
        }

        total_hit_mask |= pass_hit_mask;
        iter_count += 1;

        if (iter_count >= JFG_TRACK_MAX_PASS_ITERS) {
            for (i = 0; i < part_count; i++) {
                cur_pos[i] = prev_pos[i];
            }
            total_hit_mask |= JFG_TRACK_MASK_PASS_OVERFLOW;
            break;
        }

        if (part_count > 0) {
            s32 has_ceil_hit = 0;
            s32 has_floor_hit = 0;

            for (i = 0; i < part_count; i++) {
                u8 flags = hit_infos[i].hit_flags;

                if ((flags & JFG_TRACK_HIT_FLAG_CEIL_MASK) != 0U) {
                    has_ceil_hit = 1;
                }
                if ((flags & JFG_TRACK_HIT_FLAG_FLOOR_MASK) != 0U) {
                    has_floor_hit = 1;
                }
            }

            if ((has_ceil_hit != 0) && (has_floor_hit != 0)) {
                crush_resolved = 1;
                for (i = 0; i < part_count; i++) {
                    if (hit_infos[i].hit_flags != 0U) {
                        hit_infos[i].hit_flags |= JFG_TRACK_HIT_FLAG_PRIMARY;
                    }
                    cur_pos[i] = prev_pos[i];
                }
                total_hit_mask |= JFG_TRACK_MASK_CRUSH_CONFLICT;
            }
        }
    } while ((pass_hit_mask != 0U) && (crush_resolved == 0));

    return (s32)total_hit_mask;
}
