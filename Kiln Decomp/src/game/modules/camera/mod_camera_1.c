/* Implements spline-camera setup, table lookup, graph construction, nearest-node search, and segment bisection helpers. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b17.h"

static s32 jfgSplineCamNodeHasSpline(const JfgSplineCamNode *node, u8 spline_id) {
    s32 link_idx;

    if (node == NULL) {
        return FALSE;
    }
    for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
        if (node->links[link_idx].spline_id == spline_id) {
            return TRUE;
        }
    }
    return FALSE;
}

static f32 jfgSplineCamSampleDistSq(
    JfgSplineCamNode *node,
    s32 spline_id,
    f32 t,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    Vec3f *out_pos
) {
    f32 dx;
    f32 dy;
    f32 dz;

    (void)spline_id;
    (void)t;
    out_pos->x = 0.0f;
    out_pos->y = 0.0f;
    out_pos->z = 0.0f;
    /* TODO: binary passes (node, spline_id, t, &x, &y, &z); game_api.h types 4 args. */
    splinecamPlayerPos(jfgSplineCamNodeToHandle(node), &out_pos->x, &out_pos->y, &out_pos->z);
    dx = out_pos->x - target_x;
    dy = out_pos->y - target_y;
    dz = out_pos->z - target_z;
    return (dx * dx) + (dy * dy) + (dz * dz);
}

void splinecamSetup(void) {
    splinecamFree();
}

void splinecamFree(void) {
    s32 *head_table = jfgSplineCamHeadTable();
    s32 total_slots = JFG_SPLINECAM_GROUP_COUNT * JFG_SPLINECAM_SLOTS_PER_GROUP;
    s32 idx;

    for (idx = 0; idx < total_slots; idx++) {
        head_table[idx] = 0;
    }
}

s32 splinecamSplineHead(s32 group_id, s32 spline_id) {
    s32 *head_table = jfgSplineCamHeadTable();

    if ((group_id < 0) || (group_id >= JFG_SPLINECAM_GROUP_COUNT)) {
        return 0;
    }
    if ((spline_id < 0) || (spline_id >= JFG_SPLINECAM_SLOTS_PER_GROUP)) {
        return 0;
    }
    return head_table[(group_id * JFG_SPLINECAM_SLOTS_PER_GROUP) + spline_id];
}

void splinecamMakeSpline(s32 group_id) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 scan_idx;
    s32 max_node_id = -1;
    BytePtr node_raw = NULL;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 obj_list_word = jfgSplineCamObjListToWord(obj_list);
    JfgSplineCamNode **node_table = jfgSplineCamAllocNodeTable();
    s32 *group_heads;
    s32 idx;

    for (idx = 0; idx < JFG_SPLINECAM_NODE_TABLE_CAP; idx++) {
        node_table[idx] = NULL;
    }

    scan_idx = start_idx;
    while (splinecammakespline_step_11(group_id, &scan_idx, end_idx, obj_list_word, &node_raw) != NULL) {
        JfgSplineCamNode *node = jfgSplineCamNodeFromBytes(node_raw);
        u8 node_id = node->node_id;

        if ((node_id != JFG_SPLINECAM_NODE_NONE) && (node_table[node_id] == NULL)) {
            JfgSplineCamObject *obj = jfgSplineCamObjFromBytes(obj_list[scan_idx - 1]);
            JfgSplineCamNodeRomDef *romdef = obj->romdef;
            s32 link_idx;

            for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
                node->links[link_idx].prev.node_idx = (s32)romdef->links[link_idx].prev_id;
                node->links[link_idx].next.node_idx = (s32)romdef->links[link_idx].next_id;
            }
            node_table[node->node_id] = node;
            if ((s32)node->node_id > max_node_id) {
                max_node_id = (s32)node->node_id;
            }
        } else {
            s32 link_idx;

            for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
                node->links[link_idx].spline_id = JFG_SPLINECAM_SPLINE_NONE;
            }
        }
    }

    group_heads = &jfgSplineCamHeadTable()[group_id * JFG_SPLINECAM_SLOTS_PER_GROUP];
    for (idx = 0; idx < JFG_SPLINECAM_SLOTS_PER_GROUP; idx++) {
        group_heads[idx] = 0;
    }

    for (idx = 0; idx <= max_node_id; idx++) {
        JfgSplineCamNode *node = node_table[idx];
        s32 link_idx;

        if (node == NULL) {
            continue;
        }
        for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
            JfgSplineCamLink *link = &node->links[link_idx];
            u8 spline_id = link->spline_id;
            JfgSplineCamNode *prev_node;
            JfgSplineCamNode *next_node;

            if (spline_id == JFG_SPLINECAM_SPLINE_NONE) {
                continue;
            }

            prev_node = node_table[link->prev.node_idx];
            link->prev.node = prev_node;
            if (!jfgSplineCamNodeHasSpline(prev_node, spline_id)) {
                link->prev.node = node;
            }

            next_node = node_table[link->next.node_idx];
            link->next.node = next_node;
            if (!jfgSplineCamNodeHasSpline(next_node, spline_id)) {
                link->next.node = node;
            }

            if (group_heads[spline_id] == 0) {
                group_heads[spline_id] = jfgSplineCamNodeToHeadWord(node);
            }
            if ((link->stop_at_prev != 0U) && (link->prev.node != NULL)) {
                group_heads[spline_id] = jfgSplineCamNodeToHeadWord(link->prev.node);
            }
        }
    }

    /* TODO: binary passes node_table in $a0; game_api.h types mmFree(void). */
    mmFree();
}

u8 splinecamGetNearestNode(
    f32 target_x,
    f32 target_y,
    f32 target_z,
    BytePtr *out_node_ptr,
    f32 *out_t
) {
    u8 best_spline_id = JFG_SPLINECAM_SPLINE_NONE;
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list;
    JfgSplineCamNode *nearest_node = NULL;
    f32 best_dist_sq = 0.0f;
    s32 idx;
    s32 slot;

    /* TODO: binary passes group_id in $a0; game_api.h omits first s32 arg. */
    if (splinecamSplineHead(0, 0) == 0) {
        *out_node_ptr = NULL;
        *out_t = 0.0f;
        return best_spline_id;
    }

    obj_list = objGetObjList(&start_idx, &end_idx);
    for (idx = start_idx; idx < end_idx; idx++) {
        JfgSplineCamObject *obj = jfgSplineCamObjFromBytes(obj_list[idx]);

        if (obj->obj_type == JFG_OBJ_TYPE_SPLINECAM_NODE) {
            JfgSplineCamNode *node = obj->state_ptr;
            f32 dx = target_x - node->player_pos.x;
            f32 dy = target_y - node->player_pos.y;
            f32 dz = target_z - node->player_pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if ((nearest_node == NULL) || (dist_sq < best_dist_sq)) {
                nearest_node = node;
                best_dist_sq = dist_sq;
            }
        }
    }

    *out_t = -1.0f;
    if (nearest_node == NULL) {
        return best_spline_id;
    }

    for (slot = 0; slot < (JFG_SPLINECAM_LINK_COUNT * 2); slot++) {
        s32 link_idx = slot >> 1;
        u8 spline_id = nearest_node->links[link_idx].spline_id;
        JfgSplineCamNode *seg_start;
        JfgSplineCamNode *seg_end;
        s32 step;

        if ((slot & 1) != 0) {
            seg_start = nearest_node->links[link_idx].prev.node;
            seg_end = nearest_node;
        } else {
            seg_start = nearest_node;
            seg_end = nearest_node->links[link_idx].next.node;
        }

        if ((spline_id == JFG_SPLINECAM_SPLINE_NONE) || (seg_start == NULL) || (seg_start == seg_end)) {
            continue;
        }

        for (step = 0; step < JFG_SPLINECAM_SAMPLE_STEPS; step++) {
            f32 sample_t = (f32)step / (f32)JFG_SPLINECAM_SAMPLE_STEPS;
            Vec3f sample_pos = {0.0f, 0.0f, 0.0f};
            f32 dist_sq;

            /* TODO: binary passes (seg_start, spline_id, sample_t, &x, &y, &z); game_api.h types 4 args. */
            splinecamPlayerPos(
                jfgSplineCamNodeToHandle(seg_start),
                &sample_pos.x,
                &sample_pos.y,
                &sample_pos.z
            );
            {
                f32 dx = sample_pos.x - target_x;
                f32 dy = sample_pos.y - target_y;
                f32 dz = sample_pos.z - target_z;

                dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
            }

            if ((*out_t < 0.0f) || (dist_sq < best_dist_sq)) {
                *out_node_ptr = jfgSplineCamNodeToBytes(seg_start);
                best_dist_sq = dist_sq;
                best_spline_id = spline_id;
                *out_t = sample_t;
            }
        }
    }

    return best_spline_id;
}

BytePtr *splinecammakespline_step_1(OpaquePtr node_raw, BytePtr *spline_id_raw) {
    JfgSplineCamNode *node = jfgSplineCamNodeFromOpaque(node_raw);
    s32 spline_id = jfgSplineCamHandleToWord(spline_id_raw);
    s32 link_idx;

    for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
        if ((s32)node->links[link_idx].spline_id == spline_id) {
            return jfgSplineCamNodeToHandle(node->links[link_idx].prev.node);
        }
    }
    return NULL;
}

BytePtr *splinecammakespline_step_2(BytePtr *node_raw, BytePtr *spline_id_raw) {
    JfgSplineCamNode *node = jfgSplineCamNodeFromHandle(node_raw);
    s32 spline_id = jfgSplineCamHandleToWord(spline_id_raw);
    s32 link_idx;

    for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
        if ((s32)node->links[link_idx].spline_id == spline_id) {
            return jfgSplineCamNodeToHandle(node->links[link_idx].next.node);
        }
    }
    return NULL;
}

u8 splinecammakespline_step_3(BytePtr *node_raw, BytePtr *spline_id_raw) {
    JfgSplineCamNode *node = jfgSplineCamNodeFromHandle(node_raw);
    s32 spline_id = jfgSplineCamHandleToWord(spline_id_raw);
    s32 link_idx;

    for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
        if ((s32)node->links[link_idx].spline_id == spline_id) {
            return node->links[link_idx].stop_at_prev;
        }
    }
    return 0U;
}

u8 splinecammakespline_step_4(BytePtr *node_raw, BytePtr *spline_id_raw) {
    JfgSplineCamNode *node = jfgSplineCamNodeFromHandle(node_raw);
    s32 spline_id = jfgSplineCamHandleToWord(spline_id_raw);
    s32 link_idx;

    for (link_idx = 0; link_idx < JFG_SPLINECAM_LINK_COUNT; link_idx++) {
        if ((s32)node->links[link_idx].spline_id == spline_id) {
            return node->links[link_idx].stop_at_next;
        }
    }
    return 0U;
}

BytePtr *splinecammakespline_step_5(
    BytePtr *start_node_raw,
    BytePtr *spline_id_raw,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    f32 *out_norm_dist
) {
    JfgSplineCamNode *cur_node = jfgSplineCamNodeFromHandle(start_node_raw);
    JfgSplineCamNode *best_node = NULL;
    f32 best_dist_sq = -1.0f;
    f32 best_radius = 0.0f;
    s32 step_count = 0;

    while ((cur_node != NULL) && (step_count < 2)) {
        s16 radius_s16 = cur_node->radius;

        if (radius_s16 != 0) {
            f32 dx = target_x - cur_node->player_pos.x;
            f32 dy = target_y - cur_node->player_pos.y;
            f32 dz = target_z - cur_node->player_pos.z;
            f32 radius_f = (f32)radius_s16;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if ((dist_sq < (radius_f * radius_f)) && ((best_node == NULL) || (dist_sq < best_dist_sq))) {
                best_node = cur_node;
                best_dist_sq = dist_sq;
                best_radius = radius_f;
            }
        }

        cur_node = jfgSplineCamNodeFromHandle(
            splinecammakespline_step_2(jfgSplineCamNodeToHandle(cur_node), spline_id_raw)
        );
        step_count++;
    }

    if (best_node != NULL) {
        *out_norm_dist = sqrtf(best_dist_sq) / best_radius;
    }
    return jfgSplineCamNodeToHandle(best_node);
}

void splinecammakespline_step_6(
    BytePtr *node_cursor_raw,
    BytePtr *spline_id_raw,
    f32 *t_cursor,
    f32 delta_t
) {
    JfgSplineCamNode **node_cursor = jfgSplineCamNodeCursorFromHandle(node_cursor_raw);
    JfgSplineCamNode *cur_node = *node_cursor;
    f32 next_t;

    *t_cursor += delta_t;
    next_t = *t_cursor;

    if (next_t > 1.0f) {
        JfgSplineCamNode *next_node = jfgSplineCamNodeFromHandle(
            splinecammakespline_step_2(jfgSplineCamNodeToHandle(cur_node), spline_id_raw)
        );
        JfgSplineCamNode *next_next_node = jfgSplineCamNodeFromHandle(
            splinecammakespline_step_2(jfgSplineCamNodeToHandle(next_node), spline_id_raw)
        );

        if ((next_node == next_next_node) ||
            (splinecammakespline_step_4(jfgSplineCamNodeToHandle(next_node), spline_id_raw) != 0U)) {
            *t_cursor = 1.0f;
        } else {
            *t_cursor -= 1.0f;
            *node_cursor = next_node;
        }
    } else if (next_t < 0.0f) {
        JfgSplineCamNode *prev_node = jfgSplineCamNodeFromHandle(
            splinecammakespline_step_1(jfgSplineCamNodeToOpaque(cur_node), spline_id_raw)
        );

        if ((prev_node == cur_node) ||
            (splinecammakespline_step_3(jfgSplineCamNodeToHandle(cur_node), spline_id_raw) != 0U)) {
            *t_cursor = 0.0f;
        } else {
            *t_cursor += 1.0f;
            *node_cursor = prev_node;
        }
    }
}

f32 splinecammakespline_step_7(
    BytePtr *node_raw,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    f32 t,
    f32 *out_x,
    f32 *out_y
) {
    JfgSplineCamNode *node = jfgSplineCamNodeFromHandle(node_raw);
    Vec3f sample_pos;
    f32 dist_sq;

    /* TODO: binary takes 9 args (node, spline_id, t, target_x/y/z, out_x/y/z); game_api.h omits spline_id and out_z. */
    dist_sq = jfgSplineCamSampleDistSq(node, 0, t, target_x, target_y, target_z, &sample_pos);
    *out_x = sample_pos.x;
    *out_y = sample_pos.y;
    return dist_sq;
}

void splinecammakespline_step_8(
    BytePtr *bracket_raw,
    f32 target_x,
    f32 target_y,
    f32 *target_z_raw
) {
    JfgSplineCamBracket *bracket = jfgSplineCamBracketFromHandle(bracket_raw);
    /* TODO: binary passes f32 target_z in $a3; game_api.h types f32 *. */
    f32 target_z = jfgSplineCamBitsFromF32Ptr(target_z_raw);
    f32 min_step;

    bracket->lo.dist_sq = jfgSplineCamSampleDistSq(
        bracket->lo.node,
        bracket->spline_id,
        bracket->lo.t,
        target_x,
        target_y,
        target_z,
        &bracket->lo.pos
    );
    min_step = gMod009_frontcleanupmap_bss_6;
    bracket->hi.dist_sq = jfgSplineCamSampleDistSq(
        bracket->hi.node,
        bracket->spline_id,
        bracket->hi.t,
        target_x,
        target_y,
        target_z,
        &bracket->hi.pos
    );

    while (bracket->step_size > min_step) {
        JfgSplineCamEndpoint mid;

        bracket->step_size *= 0.5f;
        mid.node = bracket->lo.node;
        mid.t = bracket->lo.t;
        mid.pos.x = 0.0f;
        mid.pos.y = 0.0f;
        mid.pos.z = 0.0f;

        splinecammakespline_step_6(
            jfgSplineCamNodeCursorToHandle(&mid.node),
            jfgSplineCamWordToHandle(bracket->spline_id),
            &mid.t,
            bracket->step_size
        );
        mid.dist_sq = jfgSplineCamSampleDistSq(
            mid.node,
            bracket->spline_id,
            mid.t,
            target_x,
            target_y,
            target_z,
            &mid.pos
        );

        if (bracket->lo.dist_sq < bracket->hi.dist_sq) {
            bracket->hi = mid;
        } else {
            bracket->lo = mid;
        }
    }
}
