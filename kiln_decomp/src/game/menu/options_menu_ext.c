/* Swept-volume raycast hit detection and sphere/cylinder actor separation helpers. */

#include <math.h>
#include <stddef.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b01.h"

static s32 hitBoxesOverlap(
    const Vec3f *min_a,
    const Vec3f *max_a,
    const Vec3f *min_b,
    const Vec3f *max_b
) {
    if ((max_a->x < min_b->x) || (max_b->x < min_a->x)) {
        return 0;
    }
    if ((max_a->y < min_b->y) || (max_b->y < min_a->y)) {
        return 0;
    }
    if ((max_a->z < min_b->z) || (max_b->z < min_a->z)) {
        return 0;
    }
    return 1;
}

static s32 hitTestSweptCylinder(
    JfgHitbox *ray,
    Vec3f *dir,
    f32 seg_len,
    const JfgHitbox *target,
    f32 combined_r_xz,
    f32 *out_t,
    Vec3f *out_pos
) {
    Vec3f cyl_base;
    Vec3f cyl_axis;
    f32 cyl_top_y = (target->pos.y + target->radius_y) + ray->radius_y;
    f32 start_y = ray->prev_pos.y;
    f32 radius_sq = combined_r_xz * combined_r_xz;
    f32 hit_t = 0.0f;
    f32 hit_t2 = 0.0f;
    s32 hit = 0;

    cyl_base.x = target->pos.x;
    cyl_base.y = (target->pos.y - target->radius_y) - ray->radius_y;
    cyl_base.z = target->pos.z;
    cyl_axis.x = 0.0f;
    cyl_axis.y = 1.0f;
    cyl_axis.z = 0.0f;

    if ((cyl_base.y <= start_y) && (start_y <= cyl_top_y)) {
        f32 dx = ray->prev_pos.x - cyl_base.x;
        f32 dz = ray->prev_pos.z - cyl_base.z;

        if (((dx * dx) + (dz * dz)) <= radius_sq) {
            *out_pos = ray->prev_pos;
            *out_t = 0.0f;
            hit = 1;
        }
    } else {
        f32 plane_d = 0.0f;
        f32 plane_sign = 0.0f;
        s32 cap_hit = 0;

        if ((start_y <= cyl_base.y) && (cyl_base.y < ray->pos.y)) {
            plane_d = cyl_base.y;
            plane_sign = -1.0f;
            cap_hit = 1;
        } else if ((cyl_top_y <= start_y) && (ray->pos.y < cyl_top_y)) {
            plane_d = -cyl_top_y;
            plane_sign = 1.0f;
            cap_hit = 1;
        }

        if (cap_hit != 0) {
            f32 start_dist = (start_y * plane_sign) + plane_d;
            f32 end_dist = (ray->pos.y * plane_sign) + plane_d;
            f32 cap_t = (start_dist / (start_dist - end_dist)) * seg_len;
            Vec3f cap_pos;
            f32 dx;
            f32 dz;

            cap_pos.x = (dir->x * cap_t) + ray->prev_pos.x;
            cap_pos.y = (dir->y * cap_t) + ray->prev_pos.y;
            cap_pos.z = (dir->z * cap_t) + ray->prev_pos.z;
            dx = cap_pos.x - target->pos.x;
            dz = cap_pos.z - target->pos.z;

            if (((dx * dx) + (dz * dz)) <= radius_sq) {
                *out_t = cap_t;
                *out_pos = cap_pos;
                hit = 1;
            }
        }
    }

    if ((hit == 0) &&
        (trackCylinderIntersect(&ray->prev_pos, dir, &cyl_base, &cyl_axis, combined_r_xz, &hit_t, &hit_t2) != 0)) {
        Vec3f side_pos;

        side_pos.x = (dir->x * hit_t) + ray->prev_pos.x;
        side_pos.y = (dir->y * hit_t) + ray->prev_pos.y;
        side_pos.z = (dir->z * hit_t) + ray->prev_pos.z;

        if ((cyl_base.y <= side_pos.y) && (side_pos.y <= cyl_top_y) && (hit_t >= 0.0f) && (hit_t <= seg_len)) {
            *out_t = hit_t;
            *out_pos = side_pos;
            hit = 1;
        }
    }

    return hit;
}

static void hitSortVectorResults(JfgHitVectorEntry *hits, s32 hit_count) {
    s32 pair_limit = hit_count - 1;
    s32 sorted;

    do {
        s32 i;

        sorted = 1;
        for (i = 0; i < pair_limit; i++) {
            if (hits[i + 1].dist_sq < hits[i].dist_sq) {
                JfgHitVectorEntry swap_tmp = hits[i + 1];

                hits[i + 1] = hits[i];
                hits[i] = swap_tmp;
                sorted = 0;
            }
        }
    } while (sorted == 0);
}

s32 hitVectorCheck(
    f32 *attacker_raw,
    s32 *ray_raw,
    s32 obj_count,
    BytePtr *obj_list,
    BytePtr *out_hits,
    f32 *ignore_obj_raw
) {
    OpaquePtr attacker_opaque = attacker_raw;
    OpaquePtr ray_opaque = ray_raw;
    OpaquePtr ignore_opaque = ignore_obj_raw;
    JfgHitActorObj *attacker = attacker_opaque;
    JfgHitbox *ray = ray_opaque;
    JfgHitActorObj *ignore_obj = ignore_opaque;
    Vec3f dir;
    f32 seg_len_sq;
    f32 seg_len;
    Vec3f ray_min;
    Vec3f ray_max;
    s32 excluded_type;
    JfgHitVectorEntry *hits;
    s32 hit_count = 0;
    Vec3f hit_pos = {0.0f, 0.0f, 0.0f};
    s32 cand_idx = 0;

    if (obj_count <= 0) {
        return 0;
    }

    dir.x = ray->pos.x - ray->prev_pos.x;
    dir.y = ray->pos.y - ray->prev_pos.y;
    dir.z = ray->pos.z - ray->prev_pos.z;
    seg_len_sq = (dir.x * dir.x) + (dir.y * dir.y) + (dir.z * dir.z);
    if (seg_len_sq <= 0.0f) {
        return 0;
    }

    seg_len = sqrtf(seg_len_sq);
    dir.x /= seg_len;
    dir.y /= seg_len;
    dir.z /= seg_len;

    ray_min = ray->prev_pos;
    ray_max = ray->pos;
    if (ray_max.x < ray_min.x) {
        f32 swap_x = ray_min.x;

        ray_min.x = ray_max.x;
        ray_max.x = swap_x;
    }
    if (ray_max.y < ray_min.y) {
        f32 swap_y = ray_min.y;

        ray_min.y = ray_max.y;
        ray_max.y = swap_y;
    }
    if (ray_max.z < ray_min.z) {
        f32 swap_z = ray_min.z;

        ray_min.z = ray_max.z;
        ray_max.z = swap_z;
    }

    ray_min.x -= ray->radius_xz;
    ray_min.y -= ray->radius_y;
    ray_min.z -= ray->radius_xz;
    ray_max.x += ray->radius_xz;
    ray_max.y += ray->radius_y;
    ray_max.z += ray->radius_xz;

    excluded_type = -1;
    if ((ignore_obj != NULL) && (ignore_obj->obj_type == JFG_HIT_OBJ_TYPE_ALT)) {
        excluded_type = JFG_HIT_OBJ_TYPE_PLAYER;
    }

    hits = jfgGetHitVectorBuffer();
    *out_hits = jfgGetHitVectorBufferBytes();

    while ((cand_idx < obj_count) && (hit_count < JFG_HIT_VECTOR_MAX_RESULTS)) {
        OpaquePtr cand_raw = obj_list[cand_idx++];
        JfgHitActorObj *cand_obj = cand_raw;
        JfgHitbox *cand_hb = cand_obj->hitbox;
        Vec3f cand_min;
        Vec3f cand_max;
        f32 combined_r_xz;
        f32 hit_t = 0.0f;
        f32 hit_t2 = 0.0f;
        s32 hit_detected = 0;

        if ((cand_obj == ignore_obj) || (cand_obj->obj_type == excluded_type)) {
            continue;
        }

        cand_min.x = cand_hb->pos.x - cand_hb->radius_xz;
        cand_min.y = cand_hb->pos.y - cand_hb->radius_y;
        cand_min.z = cand_hb->pos.z - cand_hb->radius_xz;
        cand_max.x = cand_hb->pos.x + cand_hb->radius_xz;
        cand_max.y = cand_hb->pos.y + cand_hb->radius_y;
        cand_max.z = cand_hb->pos.z + cand_hb->radius_xz;

        if (hitBoxesOverlap(&ray_min, &ray_max, &cand_min, &cand_max) == 0) {
            continue;
        }

        combined_r_xz = ray->radius_xz + cand_hb->radius_xz;

        if (cand_hb->shape_flags == JFG_HIT_SHAPE_CYLINDER) {
            hit_detected = hitTestSweptCylinder(ray, &dir, seg_len, cand_hb, combined_r_xz, &hit_t, &hit_pos);
        } else if ((cand_hb->shape_flags == JFG_HIT_SHAPE_SPHERE) &&
                   (trackSphereIntersect(&ray->prev_pos, &dir, &cand_hb->pos, combined_r_xz, &hit_t, &hit_t2) != 0)) {
            hit_pos.x = (dir.x * hit_t) + ray->prev_pos.x;
            hit_pos.y = (dir.y * hit_t) + ray->prev_pos.y;
            hit_pos.z = (dir.z * hit_t) + ray->prev_pos.z;
            if (((hit_t >= 0.0f) && (hit_t <= seg_len)) || ((hit_t < 0.0f) && (hit_t2 > 0.0f))) {
                hit_detected = 1;
            }
        }

        if (hit_detected == 0) {
            continue;
        }

        if (cand_hb->sub_count == 0) {
            JfgHitVectorEntry *entry = &hits[hit_count];

            entry->hit_obj = cand_obj;
            entry->hitbox = cand_hb;
            entry->hit_part = cand_hb;
            entry->dist_sq = hit_t * hit_t;
            entry->hit_pos = hit_pos;
            hit_count++;
            if (attacker != NULL) {
                cand_hb->hit_by = attacker;
                cand_hb->flags_0A |= JFG_HIT_FLAG_0A_HIT;
            }
        } else {
            JfgHitSubSphere *sub = cand_hb->sub_hits;
            s32 sub_idx;

            for (sub_idx = 0; (sub_idx < cand_hb->sub_count) && (hit_count < JFG_HIT_VECTOR_MAX_RESULTS); sub_idx++, sub++) {
                f32 sub_r = ray->radius_xz + sub->radius_xz;

                if ((sub->shape_flags & JFG_HIT_SUB_FLAG_DISABLED) != 0U) {
                    continue;
                }
                if (trackSphereIntersect(&ray->prev_pos, &dir, &sub->pos, sub_r, &hit_t, &hit_t2) == 0) {
                    continue;
                }
                if (((hit_t >= 0.0f) && (hit_t <= seg_len)) || ((hit_t < 0.0f) && (hit_t2 > 0.0f))) {
                    JfgHitVectorEntry *entry = &hits[hit_count];

                    hit_pos.x = (dir.x * hit_t) + ray->prev_pos.x;
                    hit_pos.y = (dir.y * hit_t) + ray->prev_pos.y;
                    hit_pos.z = (dir.z * hit_t) + ray->prev_pos.z;
                    entry->hit_obj = cand_obj;
                    entry->hitbox = cand_hb;
                    entry->hit_part = sub;
                    entry->dist_sq = hit_t * hit_t;
                    entry->hit_pos = hit_pos;
                    hit_count++;
                    if (attacker != NULL) {
                        sub->flags_0A |= JFG_HIT_FLAG_0A_HIT;
                        cand_hb->hit_by = attacker;
                        cand_hb->flags_0A |= JFG_HIT_FLAG_0A_SUB_HIT;
                    }
                }
            }
        }
    }

    hitSortVectorResults(hits, hit_count);
    return hit_count;
}

void menu_helper_17(
    OpaquePtr obj_a_raw,
    OpaquePtr hitbox_a_raw,
    OpaquePtr obj_b_raw,
    OpaquePtr hitbox_b_raw
) {
    JfgHitActorObj *obj_a = obj_a_raw;
    JfgHitbox *hitbox_a = hitbox_a_raw;
    JfgHitActorObj *obj_b = obj_b_raw;
    JfgHitbox *hitbox_b = hitbox_b_raw;
    JfgHitActorState *state_a = obj_a->state_ptr;
    s16 obj_b_type = obj_b->obj_type;
    u8 push_flag = 0U;
    JfgHitSubSphere *sub_a;
    s32 i;

    if (obj_b_type == JFG_HIT_OBJ_TYPE_ACTOR) {
        const u8 *state_b_bytes = obj_b->state_ptr;

        if ((state_b_bytes[2] & 1U) == 0U) {
            push_flag = JFG_HIT_ACTOR_STATE_PUSH_BIT;
        }
    } else if ((obj_b_type == JFG_HIT_OBJ_TYPE_PROP) && (state_a->interact_flag_1F9 != 0U)) {
        return;
    }

    sub_a = hitbox_a->sub_hits;
    for (i = 0; i < hitbox_a->sub_count; i++, sub_a++) {
        JfgHitSubSphere *sub_b = hitbox_b->sub_hits;
        s32 j;

        for (j = 0; j < hitbox_b->sub_count; j++, sub_b++) {
            f32 dx = (sub_a->pos.x + state_a->push_x) - sub_b->pos.x;
            f32 dz = (sub_a->pos.z + state_a->push_z) - sub_b->pos.z;
            f32 dy = sub_a->pos.y - sub_b->pos.y;
            f32 sum_r = sub_a->radius_xz + sub_b->radius_xz;
            f32 dist_xz = sqrtf((dx * dx) + (dz * dz));

            if ((-sum_r < dy) && (dy < sum_r) && (dist_xz < sum_r)) {
                if (dist_xz != 0.0f) {
                    f32 push_scale = (sum_r - dist_xz) / dist_xz;

                    state_a->push_x += dx * push_scale;
                    state_a->push_z += dz * push_scale;
                } else {
                    state_a->push_z -= dist_xz;
                }
                state_a->hit_flags_190 |= push_flag;
            }
        }
    }
}

s16 menu_helper_18(f32 *pos_x, f32 *pos_y, f32 *pos_z, f32 radius, OpaquePtr hitbox_raw) {
    JfgHitbox *hitbox = hitbox_raw;
    s16 sub_count = hitbox->sub_count;
    f32 px = *pos_x;
    f32 py = *pos_y;
    f32 pz = *pos_z;
    JfgHitSubSphere *sub = hitbox->sub_hits;
    s16 ret = sub_count;

    if (sub_count != 0) {
        s16 remaining = (s16)(sub_count - 1);

        do {
            f32 dx = px - sub->pos.x;
            f32 dy = py - sub->pos.y;
            f32 dz = pz - sub->pos.z;
            f32 sum_r = sub->radius_xz + radius;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            ret = remaining;
            if ((dist_sq < (sum_r * sum_r)) && (dist_sq != 0.0f)) {
                f32 dist = sqrtf(dist_sq);
                f32 push_scale = (sum_r - dist) / dist;

                px += dx * push_scale;
                py += dy * push_scale;
                pz += dz * push_scale;
            }
            sub++;
        } while (remaining-- != 0);
    }

    *pos_x = px;
    *pos_y = py;
    *pos_z = pz;
    return ret;
}

s32 menu_helper_19(OpaquePtr hitbox_a_raw, OpaquePtr hitbox_b_raw) {
    JfgHitbox *hitbox_a = hitbox_a_raw;
    JfgHitbox *hitbox_b = hitbox_b_raw;
    s16 sub_count = hitbox_b->sub_count;
    JfgHitSubSphere *sub = hitbox_b->sub_hits;

    if (sub_count != 0) {
        s32 remaining = (s32)sub_count - 1;

        do {
            f32 sum_r = sub->radius_xz + hitbox_a->radius_xz;
            f32 dx = sub->pos.x - hitbox_a->pos.x;
            f32 dy = sub->pos.y - hitbox_a->pos.y;
            f32 dz = sub->pos.z - hitbox_a->pos.z;

            sub++;
            if (((dx * dx) + (dy * dy) + (dz * dz)) < (sum_r * sum_r)) {
                return 1;
            }
        } while (remaining-- != 0);
    }

    return 0;
}
