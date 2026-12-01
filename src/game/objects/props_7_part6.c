/* Track polygon/edge collision queries (objects_helper_44, objects_helper_45) and track texture animation init (animInit). */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b13.h"

static void applyTrackSlideResponse(
    Vec3f *next_pos,
    JfgB13TrackHit *hit,
    const Vec3f *normal,
    f32 plane_d,
    f32 next_dist,
    u16 flags,
    const JfgB13SlideThresholds *thresh,
    s32 snapped_to_surface
) {
    if ((flags & JFG_TRACK_QUERY_SLIDE_MASK) != 0U) {
        if (!snapped_to_surface) {
            f32 push = thresh->snap_push_offset - next_dist;

            next_pos->x += push * normal->x;
            next_pos->y += push * normal->y;
            next_pos->z += push * normal->z;
        }
        hit->normal = *normal;
        if (thresh->snap_floor_ny <= normal->y) {
            hit->hit_flags |= JFG_TRACK_HIT_FLOOR;
        } else if (normal->y <= thresh->snap_ceil_ny) {
            hit->hit_flags |= JFG_TRACK_HIT_CEILING;
        } else {
            hit->hit_flags |= JFG_TRACK_HIT_WALL;
        }
    } else if (thresh->free_floor_ny <= normal->y) {
        next_pos->y = (-((next_pos->z * normal->z) + (normal->x * next_pos->x) + plane_d) / normal->y) +
                      thresh->free_floor_y_offset;
        hit->normal = *normal;
        hit->hit_flags |= JFG_TRACK_HIT_FLOOR;
    } else if (normal->y <= thresh->free_ceil_ny) {
        f32 push = thresh->free_ceil_push_offset - next_dist;

        next_pos->x += push * normal->x;
        next_pos->y += push * normal->y;
        next_pos->z += push * normal->z;
        hit->hit_flags |= JFG_TRACK_HIT_CEILING;
    } else {
        f32 neg_dist = -next_dist;
        Vec3f projected;
        Vec3f diff;
        f32 horiz_dist;
        f32 slope_cos;

        projected.x = next_pos->x + (neg_dist * normal->x);
        projected.y = next_pos->y + (neg_dist * normal->y);
        projected.z = next_pos->z + (neg_dist * normal->z);
        diff.x = next_pos->x - projected.x;
        diff.y = next_pos->y - projected.y;
        diff.z = next_pos->z - projected.z;
        horiz_dist = sqrtf((diff.x * diff.x) + (diff.z * diff.z));
        slope_cos = Cosf((s16)Arctanf(diff.y, horiz_dist));
        if (slope_cos != 0.0f) {
            f32 horiz_push = (neg_dist + thresh->free_wall_push_offset) / slope_cos;
            f32 horiz_len = sqrtf((normal->x * normal->x) + (normal->z * normal->z));

            next_pos->x += horiz_push * (normal->x / horiz_len);
            next_pos->z += horiz_push * (normal->z / horiz_len);
        } else {
            *next_pos = projected;
        }
        hit->hit_flags |= JFG_TRACK_HIT_WALL;
    }

    hit->hit_normal = *normal;
}

s32 objects_helper_44(
    OpaquePtr prev_pos_raw,
    OpaquePtr next_pos_raw,
    OpaquePtr hit_raw,
    f32 radius,
    u16 flags,
    f32 edge_margin
) {
    const Vec3f *prev_pos = prev_pos_raw;
    Vec3f *next_pos = next_pos_raw;
    JfgB13TrackHit *hit = hit_raw;
    const s32 *poly_entries = jfgB13GetPolylistWords();
    const s16 *poly_groups = jfgB13GetPolylistGroups();
    const JfgB13TrackHeader *track_hdr = jfgB13GetGlobalTrack();
    const JfgB13TrackBlock *cur_block = NULL;
    s32 hit_found = 0;
    s32 poly_idx;

    if (PLno <= 0) {
        return 0;
    }

    for (poly_idx = 0; poly_idx < PLno; poly_idx++) {
        s32 entry_word = poly_entries[poly_idx];
        const JfgB13TrackTri *tri;
        const Vec4f *plane;
        Vec3f normal;
        f32 plane_d;
        f32 next_dist;
        f32 prev_dist;
        f32 frac;
        Vec3f delta;
        Vec3f contact;
        s32 inside;
        s32 edge_idx;
        JfgB13SlideThresholds thresh;
        const JfgB13TrackGroup *group;
        s32 snapped = FALSE;

        if (entry_word > 0) {
            cur_block = jfgB13DecodeTrackBlock(entry_word);
            continue;
        }
        if (cur_block == NULL) {
            continue;
        }

        tri = jfgB13PolylistWordAsTri(entry_word);
        plane = &cur_block->planes[tri->plane_idx];
        normal.x = plane->x;
        normal.y = plane->y;
        normal.z = plane->z;
        plane_d = plane->w - radius;

        next_dist = (normal.x * next_pos->x) + (normal.y * next_pos->y) + (normal.z * next_pos->z) + plane_d;
        if (next_dist >= 0.0f) {
            continue;
        }

        prev_dist = (normal.x * prev_pos->x) + (normal.y * prev_pos->y) + (normal.z * prev_pos->z) + plane_d;
        if (prev_dist < 0.0f) {
            continue;
        }

        frac = prev_dist / (prev_dist - next_dist);
        delta.x = (next_pos->x - prev_pos->x) * frac;
        delta.y = (next_pos->y - prev_pos->y) * frac;
        delta.z = (next_pos->z - prev_pos->z) * frac;
        contact.x = (prev_pos->x + delta.x) - (radius * normal.x);
        contact.y = (prev_pos->y + delta.y) - (radius * normal.y);
        contact.z = (prev_pos->z + delta.z) - (radius * normal.z);

        inside = 1;
        for (edge_idx = 0; (edge_idx < JFG_TRACK_TRI_EDGE_COUNT) && (inside != 0); edge_idx++) {
            u16 raw_edge = tri->edge_planes[edge_idx];
            u16 flip_bit = raw_edge & JFG_TRACK_EDGE_FLIP_BIT;
            const Vec4f *edge_plane = &cur_block->planes[raw_edge ^ flip_bit];
            f32 edge_dist = (edge_plane->x * contact.x) + (edge_plane->y * contact.y) +
                            (edge_plane->z * contact.z) + edge_plane->w;

            if (flip_bit != 0U) {
                edge_dist = -edge_dist;
            }
            if (edge_margin < edge_dist) {
                inside = 0;
            }
        }

        if (inside == 0) {
            continue;
        }

        hit_found = 1;
        hit->dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);

        if ((flags & JFG_TRACK_QUERY_SLIDE_MASK) != 0U && (flags & JFG_TRACK_QUERY_SNAP_SURFACE) != 0U) {
            f32 pushed_radius = radius + jfgB13ReadF32FromU32(gEngineDataVar_620);

            next_pos->x = (pushed_radius * normal.x) + contact.x;
            next_pos->y = (pushed_radius * normal.y) + contact.y;
            next_pos->z = (pushed_radius * normal.z) + contact.z;
            snapped = TRUE;
        }

        thresh.snap_push_offset = gEngineDataVar_621;
        thresh.snap_floor_ny = gEngineDataVar_622;
        thresh.snap_ceil_ny = jfgB13ReadF32FromU32(gEngineDataVar_623);
        thresh.free_floor_ny = gEngineDataVar_624;
        thresh.free_floor_y_offset = jfgB13ReadF32FromU32(gEngineDataVar_625);
        thresh.free_ceil_ny = gEngineDataVar_626;
        thresh.free_ceil_push_offset = gEngineDataVar_627;
        thresh.free_wall_push_offset = gEngineDataVar_628;
        applyTrackSlideResponse(next_pos, hit, &normal, plane_d, next_dist, flags, &thresh, snapped);

        group = &cur_block->groups[poly_groups[poly_idx]];
        hit->surface_type = track_hdr->textures[group->tex_idx].surface_type;
        hit->surface_flags = group->flags;
        break;
    }

    return hit_found;
}

s32 objects_helper_45(
    OpaquePtr prev_pos_raw,
    OpaquePtr next_pos_raw,
    OpaquePtr hit_raw,
    f32 radius,
    u16 flags
) {
    const Vec3f *prev_pos = prev_pos_raw;
    Vec3f *next_pos = next_pos_raw;
    JfgB13TrackHit *hit = hit_raw;
    f32 dx = next_pos->x - prev_pos->x;
    f32 dy = next_pos->y - prev_pos->y;
    f32 dz = next_pos->z - prev_pos->z;
    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    f32 move_len;
    Vec3f ray_dir;
    JfgB13TrackEdge *edges;
    const JfgB13TrackHeader *track_hdr;
    s32 hit_found = 0;
    s32 edge_idx;

    if (dist_sq <= 0.0f) {
        return 0;
    }

    move_len = sqrtf(dist_sq);
    ray_dir.x = dx / move_len;
    ray_dir.y = dy / move_len;
    ray_dir.z = dz / move_len;

    if (gEngineStateVar_132 <= 0) {
        return 0;
    }

    edges = jfgB13GetTrackEdges();
    track_hdr = jfgB13GetGlobalTrack();

    for (edge_idx = 0; edge_idx < gEngineStateVar_132; edge_idx++) {
        JfgB13TrackEdge *edge = &edges[edge_idx];
        f32 hit_t = 0.0f;
        f32 unused_out = 0.0f;
        Vec3f contact = { 0.0f, 0.0f, 0.0f };
        Vec3f offset = { 0.0f, 0.0f, 0.0f };
        Vec3f normal;
        f32 plane_d;
        f32 next_dist;
        JfgB13SlideThresholds thresh;
        const JfgB13TrackGroup *group;
        s32 snapped = FALSE;

        if ((trackCylinderIntersect(prev_pos_raw, &ray_dir, &edge->p0, &edge->dir, radius, &hit_t, &unused_out) != 0) &&
            (hit_t >= 0.0f) && (hit_t <= move_len)) {
            f32 cand_x = (ray_dir.x * hit_t) + prev_pos->x;
            f32 cand_y = (ray_dir.y * hit_t) + prev_pos->y;
            f32 cand_z = (ray_dir.z * hit_t) + prev_pos->z;
            f32 dir_len_sq = (edge->dir.x * edge->dir.x) + (edge->dir.y * edge->dir.y) + (edge->dir.z * edge->dir.z);
            f32 proj_t = (((cand_x - edge->p0.x) * edge->dir.x) +
                          ((cand_y - edge->p0.y) * edge->dir.y) +
                          ((cand_z - edge->p0.z) * edge->dir.z)) / dir_len_sq;

            if ((proj_t >= 0.0f) && (proj_t <= edge->length)) {
                hit_found = 1;
                contact.x = cand_x;
                contact.y = cand_y;
                contact.z = cand_z;
                offset.x = cand_x - ((edge->dir.x * proj_t) + edge->p0.x);
                offset.y = cand_y - ((edge->dir.y * proj_t) + edge->p0.y);
                offset.z = cand_z - ((edge->dir.z * proj_t) + edge->p0.z);
            }
        }

        if ((hit_found == 0) &&
            (trackSphereIntersect(prev_pos_raw, &ray_dir, &edge->p0, radius, &hit_t, &unused_out) != 0) &&
            (hit_t >= 0.0f) && (hit_t <= move_len)) {
            hit_found = 1;
            contact.x = (ray_dir.x * hit_t) + prev_pos->x;
            contact.y = (ray_dir.y * hit_t) + prev_pos->y;
            contact.z = (ray_dir.z * hit_t) + prev_pos->z;
            offset.x = contact.x - edge->p0.x;
            offset.y = contact.y - edge->p0.y;
            offset.z = contact.z - edge->p0.z;
        }

        if ((hit_found == 0) &&
            (trackSphereIntersect(prev_pos_raw, &ray_dir, &edge->p1, radius, &hit_t, &unused_out) != 0) &&
            (hit_t >= 0.0f) && (hit_t <= move_len)) {
            hit_found = 1;
            contact.x = (ray_dir.x * hit_t) + prev_pos->x;
            contact.y = (ray_dir.y * hit_t) + prev_pos->y;
            contact.z = (ray_dir.z * hit_t) + prev_pos->z;
            offset.x = contact.x - edge->p1.x;
            offset.y = contact.y - edge->p1.y;
            offset.z = contact.z - edge->p1.z;
        }

        if (hit_found == 0) {
            continue;
        }

        normal.x = offset.x / radius;
        normal.y = offset.y / radius;
        normal.z = offset.z / radius;
        plane_d = -((contact.x * normal.x) + (contact.y * normal.y) + (contact.z * normal.z));
        next_dist = (next_pos->z * normal.z) + (normal.x * next_pos->x) + (normal.y * next_pos->y) + plane_d;

        if ((flags & JFG_TRACK_QUERY_SLIDE_MASK) != 0U && (flags & JFG_TRACK_QUERY_SNAP_SURFACE) != 0U) {
            *next_pos = contact;
            snapped = TRUE;
        }

        thresh.snap_push_offset = gEngineDataVar_629;
        thresh.snap_floor_ny = gEngineDataVar_630;
        thresh.snap_ceil_ny = jfgB13ReadF32FromU32(gEngineDataVar_631);
        thresh.free_floor_ny = gEngineDataVar_632;
        thresh.free_floor_y_offset = jfgB13ReadF32FromU32(gEngineDataVar_633);
        thresh.free_ceil_ny = gEngineDataVar_634;
        thresh.free_ceil_push_offset = gEngineDataVar_635;
        thresh.free_wall_push_offset = gEngineDataVar_636;
        applyTrackSlideResponse(next_pos, hit, &normal, plane_d, next_dist, flags, &thresh, snapped);

        hit->dist_sq = hit_t * hit_t;
        group = &edge->block->groups[edge->group_idx];
        hit->surface_type = track_hdr->textures[group->tex_idx].surface_type;
        hit->surface_flags = group->flags;
        hit->edge_flag = (s8)edge->edge_flag;
        break;
    }

    return hit_found;
}

void animInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 keep_frac) {
    JfgB13Object *obj = obj_raw;
    const JfgB13TexAnimSetup *setup = setup_raw;
    JfgB13TexAnimState *anim = obj->state_ptr;
    const JfgB13TrackHeader *track_hdr = jfgB13GetTrack();

    anim->batch_idx = setup->batch_idx;
    anim->u_speed = setup->u_speed;
    anim->v_speed = setup->v_speed;
    anim->block_idx = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);

    if (keep_frac == 0) {
        anim->u_accum = 0;
        anim->v_accum = 0;
    }

    if (anim->block_idx != JFG_TEXANIM_INVALID_BLOCK) {
        s16 group_count = track_hdr->blocks[anim->block_idx].group_count;

        if (anim->batch_idx < 0) {
            anim->batch_idx = 0;
        }
        if (anim->batch_idx >= group_count) {
            anim->batch_idx = (s16)(group_count - 1);
        }
    }

    animControl(obj_raw, JFG_TEXANIM_INIT_RATE);
}
