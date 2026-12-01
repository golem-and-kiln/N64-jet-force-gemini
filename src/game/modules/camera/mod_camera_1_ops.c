/* Spline camera path evaluation, angle unwrapping, node lookup, and hovership speed state initialization. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b18.h"

static f32 jfgSplinePairMinDistSq(const JfgSplineEvalPair *pair) {
    return (pair->neg.dist_sq < pair->pos.dist_sq) ? pair->neg.dist_sq : pair->pos.dist_sq;
}

void splinecamMovementCheck(
    OpaquePtr tracker_a_raw,
    OpaquePtr tracker_b_raw,
    f32 target_x,
    f32 target_y,
    f32 *target_z_raw
) {
    JfgSplineCamTracker *tracker_a = tracker_a_raw;
    JfgSplineCamTracker *tracker_b = tracker_b_raw;
    JfgSplineEvalPair candidates[JFG_SPLINE_MAX_CANDIDATES];
    JfgSplineEvalPair *ranked[JFG_SPLINE_MAX_CANDIDATES];
    JfgSplineNode *near_node;
    f32 step_size;
    s32 count;
    s32 limit;
    s32 i;

    for (i = 0; i < JFG_SPLINE_MAX_CANDIDATES; i++) {
        ranked[i] = &candidates[i];
    }

    candidates[0].neg.node = tracker_a->node;
    candidates[0].neg.t = tracker_a->t;
    jfgSplineStep6(&candidates[0].neg.node, (s32)tracker_a->spline_id, &candidates[0].neg.t, JFG_SPLINE_CHECK_STEP_BACK);

    step_size = gMod009_frontcleanupmap_bss_7;
    candidates[0].pos.node = candidates[0].neg.node;
    candidates[0].pos.t = candidates[0].neg.t;
    jfgSplineStep6(&candidates[0].pos.node, (s32)tracker_a->spline_id, &candidates[0].pos.t, step_size);

    candidates[0].step_size = step_size;
    candidates[0].spline_id = (s32)tracker_a->spline_id;
    jfgSplineStep8(&candidates[0], target_x, target_y, target_z_raw);

    count = 1;
    near_node = jfgSplineStep5(
        tracker_a->node,
        tracker_a->spline_id,
        tracker_a->pos.x,
        tracker_a->pos.y,
        tracker_a->pos.z,
        &tracker_a->blend_weight
    );

    if (near_node != NULL) {
        for (i = 0; i < JFG_SPLINE_LINK_SLOTS; i++) {
            u8 link_id = near_node->links[i].link_id;

            if ((link_id != JFG_SPLINE_LINK_NONE) && ((s32)tracker_a->spline_id != (s32)link_id)) {
                JfgSplineEvalPair *pair = &candidates[count];

                pair->neg.node = near_node;
                pair->neg.t = 0.0f;
                jfgSplineStep6(&pair->neg.node, (s32)link_id, &pair->neg.t, -JFG_SPLINE_BRANCH_STEP);

                pair->pos.node = near_node;
                pair->pos.t = 0.0f;
                jfgSplineStep6(&pair->pos.node, (s32)link_id, &pair->pos.t, JFG_SPLINE_BRANCH_STEP);

                pair->step_size = JFG_SPLINE_BRANCH_SPAN;
                pair->spline_id = (s32)link_id;
                jfgSplineStep8(pair, target_x, target_y, target_z_raw);
                count += 1;
            }
        }

        for (limit = count - 1; limit > 0; limit--) {
            s32 j;

            for (j = 0; j < limit; j++) {
                if (jfgSplinePairMinDistSq(ranked[j + 1]) < jfgSplinePairMinDistSq(ranked[j])) {
                    JfgSplineEvalPair *swap = ranked[j];

                    ranked[j] = ranked[j + 1];
                    ranked[j + 1] = swap;
                }
            }
        }
    }

    tracker_b->spline_id = (s16)JFG_SPLINE_LINK_NONE;

    if (count > 0) {
        s32 out_count = (count < JFG_SPLINE_MAX_TRACKERS) ? count : JFG_SPLINE_MAX_TRACKERS;

        for (i = 0; i < out_count; i++) {
            JfgSplineCamTracker *dst = (i == 0) ? tracker_a : tracker_b;
            JfgSplineEvalPair *pair = ranked[i];
            JfgSplineEvalSample *best = (pair->pos.dist_sq < pair->neg.dist_sq) ? &pair->pos : &pair->neg;

            dst->spline_id = (s16)pair->spline_id;
            dst->node = best->node;
            dst->t = best->t;
            dst->pos = best->pos;
            dst->dist_sq = best->dist_sq;
        }
    }
}

void splinecammakespline_step_9(f32 a0, f32 a1, s32 a2_bits, s32 a3_bits, f32 *out_angles) {
    s32 i;

    out_angles[0] = a0;
    out_angles[1] = a1;
    out_angles[2] = Jfg_BitwiseF32((u32)a2_bits);
    out_angles[3] = Jfg_BitwiseF32((u32)a3_bits);

    for (i = 0; i < 3; i++) {
        f32 delta = out_angles[i + 1] - out_angles[i];
        s32 j;

        if (delta >= JFG_SPLINE_ANGLE_HALF) {
            for (j = i + 1; j < 4; j++) {
                out_angles[j] -= JFG_SPLINE_ANGLE_FULL;
            }
        } else if (delta < -JFG_SPLINE_ANGLE_HALF) {
            for (j = i + 1; j < 4; j++) {
                out_angles[j] += JFG_SPLINE_ANGLE_FULL;
            }
        }
    }
}

s32 splinecammakespline_step_10(
    BytePtr *node_raw,
    BytePtr *spline_id_raw,
    BytePtr *out_prev_raw,
    BytePtr *out_curr_raw,
    BytePtr *out_next_raw,
    BytePtr *out_next2_raw
) {
    JfgSplineNode *node = jfgSplineRawToNode(node_raw);
    s32 spline_id = jfgSplineRawToId(spline_id_raw);
    JfgSplineNode **out_prev = jfgSplineRawToNodePtr(out_prev_raw);
    JfgSplineNode **out_curr = jfgSplineRawToNodePtr(out_curr_raw);
    JfgSplineNode **out_next = jfgSplineRawToNodePtr(out_next_raw);
    JfgSplineNode **out_next2 = jfgSplineRawToNodePtr(out_next2_raw);
    s32 i;

    *out_prev = NULL;
    *out_curr = node;
    *out_next = NULL;
    *out_next2 = NULL;

    if (node == NULL) {
        return 0;
    }

    for (i = 0; i < JFG_SPLINE_LINK_SLOTS; i++) {
        if ((s32)node->links[i].link_id == spline_id) {
            *out_prev = node->links[i].prev_node;
            *out_next = node->links[i].next_node;
        }
    }

    if (*out_next != NULL) {
        JfgSplineNode *next_node = *out_next;

        for (i = 0; i < JFG_SPLINE_LINK_SLOTS; i++) {
            if ((s32)next_node->links[i].link_id == spline_id) {
                *out_next2 = next_node->links[i].next_node;
            }
        }
    }

    return ((*out_prev != NULL) && (*out_curr != NULL) && (*out_next != NULL) && (*out_next2 != NULL)) ? 1 : 0;
}

void splinecamPlayerPos(BytePtr *t_or_node_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    /*
     * TODO: game_api.h omits (JfgSplineNode *node, s32 spline_id) in $a0/$a1 and
     * types (f32 t) in $a2 as BytePtr *; use jfgSplinecamEvalPlayerPos once updated.
     */
    (void)t_or_node_raw;
    (void)out_x;
    (void)out_y;
    (void)out_z;
}

void splinecamCameraPos(
    OpaquePtr tracker_a_raw,
    OpaquePtr tracker_b_raw,
    OpaquePtr target_raw,
    f32 *out_cam_x,
    f32 *out_cam_y,
    f32 *out_cam_z,
    s16 *out_rot_x,
    s16 *out_rot_y,
    s16 *out_rot_z
) {
    JfgSplineCamTracker *tracker_a = tracker_a_raw;
    JfgSplineCamTracker *tracker_b = tracker_b_raw;
    const JfgSplineTarget *target = target_raw;
    f32 cam_x[JFG_SPLINE_MAX_TRACKERS];
    f32 cam_y[JFG_SPLINE_MAX_TRACKERS];
    f32 cam_z[JFG_SPLINE_MAX_TRACKERS];
    f32 rot_x[JFG_SPLINE_MAX_TRACKERS];
    f32 rot_y[JFG_SPLINE_MAX_TRACKERS];
    f32 rot_z[JFG_SPLINE_MAX_TRACKERS];
    f32 unwrapped[4];
    s32 pos_count = 0;
    s32 rot_count = 0;
    s32 i;

    for (i = 0; i < JFG_SPLINE_MAX_TRACKERS; i++) {
        JfgSplineCamTracker *tracker = (i == 0) ? tracker_a : tracker_b;
        JfgSplineNode *prev = NULL;
        JfgSplineNode *curr = NULL;
        JfgSplineNode *next = NULL;
        JfgSplineNode *next2 = NULL;

        if (((u32)(s32)tracker->spline_id != JFG_SPLINE_LINK_NONE) &&
            (jfgSplineStep10(tracker->node, (s32)tracker->spline_id, &prev, &curr, &next, &next2) != 0)) {
            JfgSplineNode *next_link;
            f32 cam_offset;

            cam_x[pos_count] = splinePos(prev->cam_pos.x, curr->cam_pos.x, next->cam_pos.x, next2->cam_pos.x, tracker->t);
            cam_y[pos_count] = splinePos(prev->cam_pos.y, curr->cam_pos.y, next->cam_pos.y, next2->cam_pos.y, tracker->t);
            cam_z[pos_count] = splinePos(prev->cam_pos.z, curr->cam_pos.z, next->cam_pos.z, next2->cam_pos.z, tracker->t);

            cam_offset = tracker->node->cam_offset;
            next_link = jfgSplineStep2(tracker->node, tracker->spline_id);
            if (next_link != NULL) {
                cam_offset += (next_link->cam_offset - cam_offset) * tracker->t;
            }

            if (cam_offset > 0.0f) {
                f32 dx = target->pos.x - tracker->pos.x;
                f32 dy = target->pos.y - tracker->pos.y;
                f32 dz = target->pos.z - tracker->pos.z;

                if ((cam_offset * cam_offset) < tracker->dist_sq) {
                    f32 scale = cam_offset / sqrtf(tracker->dist_sq);

                    dx *= scale;
                    dy *= scale;
                    dz *= scale;
                }

                cam_x[pos_count] += dx;
                cam_y[pos_count] += dy;
                cam_z[pos_count] += dz;
            }

            pos_count += 1;

            if (target->use_ypr >= 2) {
                jfgSplineStep9(prev->cam_rot.x, curr->cam_rot.x, next->cam_rot.x, next2->cam_rot.x, unwrapped);
                rot_x[rot_count] = splinePos(unwrapped[0], unwrapped[1], unwrapped[2], unwrapped[3], tracker->t);

                jfgSplineStep9(prev->cam_rot.y, curr->cam_rot.y, next->cam_rot.y, next2->cam_rot.y, unwrapped);
                rot_y[rot_count] = splinePos(unwrapped[0], unwrapped[1], unwrapped[2], unwrapped[3], tracker->t);

                jfgSplineStep9(prev->cam_rot.z, curr->cam_rot.z, next->cam_rot.z, next2->cam_rot.z, unwrapped);
                rot_z[rot_count] = splinePos(unwrapped[0], unwrapped[1], unwrapped[2], unwrapped[3], tracker->t);

                rot_count += 1;
            }
        }
    }

    if (pos_count > 0) {
        f32 blend_b = 0.0f;
        f32 inv_weight_sum = 0.0f;

        if (pos_count >= 2) {
            blend_b = 1.0f - tracker_a->blend_weight;
            inv_weight_sum = 1.0f / (1.0f + blend_b);
            cam_x[0] = ((cam_x[1] * blend_b) + cam_x[0]) * inv_weight_sum;
            cam_y[0] = ((cam_y[1] * blend_b) + cam_y[0]) * inv_weight_sum;
            cam_z[0] = ((cam_z[1] * blend_b) + cam_z[0]) * inv_weight_sum;
        }

        *out_cam_x = cam_x[0];
        *out_cam_y = cam_y[0];
        *out_cam_z = cam_z[0];

        if (rot_count > 0) {
            if (rot_count >= 2) {
                rot_x[0] = ((rot_x[1] * blend_b) + rot_x[0]) * inv_weight_sum;
                rot_y[0] = ((rot_y[1] * blend_b) + rot_y[0]) * inv_weight_sum;
                rot_z[0] = ((rot_z[1] * blend_b) + rot_z[0]) * inv_weight_sum;
            }
            *out_rot_x = (s16)(s32)rot_x[0];
            *out_rot_y = (s16)(s32)rot_y[0];
            *out_rot_z = (s16)(s32)rot_z[0];
        } else {
            f32 focal_x = 0.0f;
            f32 focal_y = 0.0f;
            f32 focal_z = 0.0f;
            f32 dx;
            f32 dy;
            f32 dz;
            f32 xz_dist;

            lobbycamGetFocalPoint(target_raw, &focal_x, &focal_y, &focal_z);
            dx = *out_cam_x - focal_x;
            dy = *out_cam_y - focal_y;
            dz = *out_cam_z - focal_z;
            xz_dist = sqrtf((dx * dx) + (dz * dz));

            *out_rot_x = (s16)(JFG_SPLINE_YAW_FLIP - Arctanf(dx, dz));
            *out_rot_y = (s16)Arctanf(dy, xz_dist);
            *out_rot_z = 0;
        }
    }
}

OpaquePtr splinecammakespline_step_11(
    s32 spline_id,
    s32 *cursor_idx,
    s32 obj_count,
    s32 obj_list_addr,
    BytePtr *out_node
) {
    JfgSplineObjEntry **obj_list = jfgSplineObjListFromAddr(obj_list_addr);
    JfgSplineObjEntry *found = NULL;
    s32 idx = *cursor_idx;

    while (idx < obj_count) {
        JfgSplineObjEntry *obj = obj_list[idx];
        s32 next_idx = idx + 1;

        if (obj->obj_type == JFG_OBJ_TYPE_SPLINE_CAM_NODE) {
            JfgSplineNode *node = obj->node;

            if (spline_id == (s32)node->spline_id) {
                *out_node = jfgSplineNodeToBytePtr(node);
                found = obj;
                next_idx = *cursor_idx + 1;
            }
        }

        *cursor_idx = next_idx;
        if (found != NULL) {
            break;
        }
        idx = next_idx;
    }

    return found;
}

void hovershipInit(s32 player_idx) {
    jfgHovershipSpeedMulTable()[player_idx] = gMod053_hovershipcamera_data_1;
    jfgHovershipBss5Table()[player_idx] = 0.0f;
    jfgHovershipBss6Table()[player_idx] = 0.0f;
}
