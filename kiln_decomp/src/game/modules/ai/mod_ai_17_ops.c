/* Smart squadron navigation context setup, path pool allocation, and region pathfinding helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b12.h"

s32 squadroncontrolsmart_step_7(OpaquePtr obj_raw, s32 check_path) {
    s32 record_count = gMod155_squadroncontrolsmart_data_1;
    JfgSmartRecord *records = jfgGetSmartRecords();
    JfgSmartObj *obj = obj_raw;
    JfgSmartCtrlState *ctrl_state = obj->state_ptr;
    JfgSmartObj *leader_obj = ctrl_state->leader_obj;
    JfgSmartLeaderState *leader_state = leader_obj->state_ptr;
    JfgSmartObj *target_obj = NULL;
    Wave7ModsAiJfgSmartNavState *nav_state = NULL;
    s32 baddy_word = 0;
    s32 i = 0;

    gMod155_squadroncontrolsmart_bss_13 = obj;
    gMod155_squadroncontrolsmart_bss_14 = ctrl_state;
    gMod155_squadroncontrolsmart_bss_15 = leader_obj;
    gMod155_squadroncontrolsmart_bss_16 = leader_state;

    gMod155_squadroncontrolsmart_bss_20 =
        ((s32)leader_state->squad_id_64 << 16) + (s32)ctrl_state->formation_slot_15 + 1;
    gMod155_squadroncontrolsmart_bss_18 = GetRegion((s32)leader_state->region_id_7A);

    baddy_word = GetBaddyData(obj_raw);
    jfgSetSmartBaddyDataFromWord(baddy_word);
    if (baddy_word == 0) {
        return 0;
    }

    target_obj = ctrl_state->target_obj;
    if (target_obj != NULL) {
        s16 yaw = (s16)(Arctanf(obj->pos.z - target_obj->pos.z,
                                obj->pos.x - target_obj->pos.x) - JFG_SMART_ANGLE_HALF_TURN);
        jfgWriteSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_22, yaw);
    }

    gMod155_squadroncontrolsmart_bss_23 = 0;
    gMod155_squadroncontrolsmart_bss_19 = NULL;

    nav_state = ctrl_state->nav_state_B0;
    gMod155_squadroncontrolsmart_bss_17 = nav_state;
    if (nav_state == NULL) {
        s16 init_x;
        s16 init_z;

        nav_state = mmAlloc((s32)sizeof(Wave7ModsAiJfgSmartNavState), JFG_SMART_NAV_ALLOC_TAG);
        gMod155_squadroncontrolsmart_bss_17 = nav_state;
        ctrl_state->nav_state_B0 = nav_state;

        init_x = (s16)(s32)obj->pos.x;
        nav_state->goal_x_0C = init_x;
        nav_state->step_x_10 = init_x;
        nav_state->wp_x_14 = init_x;
        nav_state->safe_x_08 = init_x;

        init_z = (s16)(s32)obj->pos.z;
        nav_state->goal_z_0E = init_z;
        nav_state->step_z_12 = init_z;
        nav_state->wp_z_16 = init_z;
        nav_state->safe_z_0A = init_z;

        nav_state->flags_03 = (u8)((nav_state->flags_03 | JFG_SMART_FLAG_OPEN) & (u8)~JFG_SMART_FLAG_ARRIVED);
        nav_state->wait_timer_01 = 0U;
        nav_state->best_dist_sq_18 = JFG_SMART_DIST_INFINITE;
        nav_state->record_id_04 = 0;
    }

    if (check_path == 0) {
        return 1;
    }

    target_obj = ctrl_state->target_obj;
    if (target_obj == NULL) {
        gMod155_squadroncontrolsmart_bss_19 = NULL;
        return 1;
    }

    jfgCallSmartStep6(target_obj);

    if (WhichRegionIsPointIn(gMod155_squadroncontrolsmart_bss_9,
                             gMod155_squadroncontrolsmart_bss_10) != 0) {
        jfgWriteSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_11, gMod155_squadroncontrolsmart_bss_9);
        jfgWriteSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_12, gMod155_squadroncontrolsmart_bss_10);
    }

    for (i = 0; i < record_count; i++) {
        if (nav_state->record_id_04 == records[i].param4) {
            jfgSetSmartActiveRecord(&records[i]);
            break;
        }
    }

    if (gMod155_squadroncontrolsmart_bss_19 == NULL) {
        nav_state->flags_03 |= JFG_SMART_FLAG_OPEN;
    }

    return 1;
}

s32 squadroncontrolsmart_step_8(OpaquePtr candidate_raw) {
    JfgSmartMemberTag *candidate = candidate_raw;
    s32 member_id = candidate->squad_member_id_10;

    if (member_id == gMod155_squadroncontrolsmart_bss_20) {
        return 2;
    }
    if (member_id == 0) {
        return 1;
    }
    return 0;
}

u32 squadroncontrolsmart_step_9(void) {
    Wave7ModsAiJfgSmartPathNode *pool = jfgGetSmartPathPool();
    Wave7ModsAiJfgSmartPathNode *pool_end = &pool[JFG_SMART_PATH_POOL_CAP];
    Wave7ModsAiJfgSmartPathNode *alloc_slot = jfgGetSmartPathCursor();
    Wave7ModsAiJfgSmartPathNode *probe = alloc_slot + 1;
    s32 search_gen = gMod155_squadroncontrolsmart_bss_6;

    for (;;) {
        jfgSetSmartPathCursor(probe);
        if (probe >= pool_end) {
            probe = pool;
            jfgSetSmartPathCursor(pool);
        }
        if (probe == alloc_slot) {
            gMod155_squadroncontrolsmart_bss_8 = 1;
            return 0U;
        }
        if (((s32)(probe->flags_79 >> JFG_SMART_GEN_SHIFT) != search_gen) ||
            ((probe->flags_79 & JFG_SMART_FLAG_ACTIVE) != 0U)) {
            break;
        }
        probe++;
    }

    alloc_slot->flags_79 = (u8)((search_gen << JFG_SMART_GEN_SHIFT) |
                                (alloc_slot->flags_79 & JFG_SMART_FLAG_STATE_MASK));
    return jfgSmartPathNodeToU32(alloc_slot);
}

u32 squadroncontrolsmart_step_10(s32 *src_raw) {
    u32 dst_addr = squadroncontrolsmart_step_9();
    Wave7ModsAiJfgSmartPathNode *src = jfgS32PtrToSmartPathNode(src_raw);
    Wave7ModsAiJfgSmartPathNode *dst;

    if (dst_addr == 0U) {
        return 0U;
    }

    dst = jfgU32ToSmartPathNode(dst_addr);
    *dst = *src;
    return dst_addr;
}

s32 squadroncontrolsmart_step_11(s16 x, s16 z, f32 dist) {
    JfgSmartVisitedCell *table = jfgGetSmartVisitedTable();
    s32 i = 0;

    for (i = 0; i < JFG_SMART_VISITED_CAP; i++) {
        if ((table[i].best_dist != 0U) && (table[i].x == x) && (table[i].z == z)) {
            if (dist < (f32)table[i].best_dist) {
                table[i].best_dist = jfgClampFloatToU32(dist);
                return 1;
            }
            return 0;
        }
    }

    for (i = 0; i < JFG_SMART_VISITED_CAP; i++) {
        if (table[i].best_dist == 0U) {
            table[i].x = x;
            table[i].z = z;
            table[i].best_dist = jfgClampFloatToU32(dist);
            return 1;
        }
    }

    return 0;
}

void squadroncontrolsmart_step_12(s32 *path_raw, s16 x, s16 z, u8 edge_idx, u8 region_idx) {
    Wave7ModsAiJfgSmartPathNode *path = jfgS32PtrToSmartPathNode(path_raw);
    u8 prev_idx = path->count_78;
    u8 next_idx = (u8)(prev_idx + 1U);
    s32 dx = (s32)(s16)(x - path->x[prev_idx]);
    s32 dz = (s32)(s16)(z - path->z[prev_idx]);
    s16 goal_x;
    s16 goal_z;
    s32 gx_diff;
    s32 gz_diff;

    path->count_78 = next_idx;
    path->x[next_idx] = x;
    path->z[next_idx] = z;
    path->edge_idx[next_idx] = edge_idx;
    path->region_idx[next_idx] = region_idx;
    path->path_len_7C += sqrtf((f32)((dx * dx) + (dz * dz)));
    path->flags_79 = (u8)((path->flags_79 & (u8)~JFG_SMART_FLAG_STATE_MASK) | JFG_SMART_FLAG_ACTIVE);

    if (((s32)path->count_78 >= 2) && (squadroncontrolsmart_step_11(x, z, path->path_len_7C) == 0)) {
        path->flags_79 &= (u8)~JFG_SMART_FLAG_STATE_MASK;
        return;
    }

    goal_x = jfgReadSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_3);
    goal_z = jfgReadSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_4);
    if ((x == goal_x) && (z == goal_z)) {
        path->dist_to_goal_80 = 0U;
        return;
    }

    gx_diff = (s32)(s16)(x - goal_x);
    gz_diff = (s32)(s16)(z - goal_z);
    path->dist_to_goal_80 = (u32)((gx_diff * gx_diff) + (gz_diff * gz_diff));
}

void squadroncontrolsmart_step_13(s16 *out_x, s16 *out_z, u8 vert_idx, u8 region_id) {
    JfgSmartAiRegion *region = jfgGetSmartRegionById((s32)region_id);
    Wave7ModsAiJfgRegionVertexV2 *verts = region->verts;
    Wave7ModsAiJfgRegionVertexV2 *cur = &verts[vert_idx];
    s32 prev_idx = (vert_idx != 0U) ? ((s32)vert_idx - 1) : ((s32)region->vert_count - 1);
    s32 next_idx = ((u32)vert_idx >= region->vert_count) ? 0 : ((s32)vert_idx + 1);
    Wave7ModsAiJfgRegionVertexV2 *prev = &verts[prev_idx];
    Wave7ModsAiJfgRegionVertexV2 *next = &verts[next_idx];
    s16 angle_prev = (s16)(Arctanf((f32)(cur->z - prev->z), (f32)(cur->x - prev->x)) - JFG_SMART_ANGLE_HALF_TURN);
    s16 angle_next = (s16)(Arctanf((f32)(cur->z - next->z), (f32)(cur->x - next->x)) - JFG_SMART_ANGLE_HALF_TURN);
    s16 bisector = (s16)((mathDiffAngle((s32)angle_prev, (s32)angle_next) >> 1) + (s32)angle_prev);
    JfgSmartObj *obj = jfgGetCurrentSmartObj();
    f32 inset_dist = obj->hitbox_4C->radius_24 + JFG_SMART_VERTEX_INSET_PAD;

    *out_x = (s16)(s32)((f32)*out_x - (Cosf((s32)bisector) * inset_dist));
    *out_z = (s16)(s32)((f32)*out_z - (Sinf((u32)(s32)bisector) * inset_dist));
}

s32 squadroncontrolsmart_step_14(s32 *path_raw) {
    Wave7ModsAiJfgSmartPathNode *path = jfgS32PtrToSmartPathNode(path_raw);
    u8 step_count = path->count_78;
    s16 cur_x = path->x[step_count];
    s16 cur_z = path->z[step_count];
    s16 goal_x;
    s16 goal_z;
    JfgRegionCrossResult cross;
    JfgSmartAiRegion *hit_region;

    path->flags_79 &= (u8)~JFG_SMART_FLAG_OPEN;

    if ((gMod155_squadroncontrolsmart_bss_8 != 0) || ((s32)step_count >= JFG_SMART_PATH_MAX_STEPS)) {
        return 0;
    }

    goal_x = jfgReadSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_3);
    goal_z = jfgReadSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_4);

    if ((DoesLineCrossRegion((f32)cur_x,
                             (f32)cur_z,
                             (f32)goal_x,
                             (f32)goal_z,
                             (u32)gMod155_squadroncontrolsmart_bss_18,
                             &cross,
                             (s32)path->edge_idx[step_count],
                             path->region_idx[step_count]) == 0) ||
        ((cross.hit_x == goal_x) && (cross.hit_z == goal_z))) {
        squadroncontrolsmart_step_12(path_raw, goal_x, goal_z, JFG_SMART_EDGE_NONE, JFG_SMART_REGION_NONE);
        return 1;
    }

    hit_region = jfgGetSmartRegionById((s32)cross.region_idx);

    if ((cur_x != cross.hit_x) || (cur_z != cross.hit_z)) {
        squadroncontrolsmart_step_12(path_raw, cross.hit_x, cross.hit_z, cross.edge_idx, cross.region_idx);
        if (cross.extra_flag != 0U) {
            path->flags_79 |= JFG_SMART_FLAG_OPEN;
        }
    }

    if ((cross.adj_edge_a != cross.edge_idx) && (gMod155_squadroncontrolsmart_bss_8 == 0)) {
        u32 child_addr = squadroncontrolsmart_step_10(path_raw);
        if (child_addr != 0U) {
            Wave7ModsAiJfgSmartPathNode *child = jfgU32ToSmartPathNode(child_addr);
            Wave7ModsAiJfgRegionVertexV2 *vert = &hit_region->verts[cross.adj_edge_a];

            squadroncontrolsmart_step_12(jfgSmartPathNodeToS32Ptr(child),
                                         vert->x,
                                         vert->z,
                                         cross.adj_edge_a,
                                         cross.region_idx);
            child->flags_79 |= JFG_SMART_FLAG_OPEN;
        }
    }

    if ((cross.adj_edge_b != cross.edge_idx) && (gMod155_squadroncontrolsmart_bss_8 == 0)) {
        u32 child_addr = squadroncontrolsmart_step_10(path_raw);
        if (child_addr != 0U) {
            Wave7ModsAiJfgSmartPathNode *child = jfgU32ToSmartPathNode(child_addr);
            Wave7ModsAiJfgRegionVertexV2 *vert = &hit_region->verts[cross.adj_edge_b];

            squadroncontrolsmart_step_12(jfgSmartPathNodeToS32Ptr(child),
                                         vert->x,
                                         vert->z,
                                         cross.adj_edge_b,
                                         cross.region_idx);
            child->flags_79 |= JFG_SMART_FLAG_OPEN;
        }
    }

    return 1;
}

s32 * squadroncontrolsmart_step_15(void) {
    Wave7ModsAiJfgSmartPathNode *pool = jfgGetSmartPathPool();
    Wave7ModsAiJfgSmartPathNode *best_node = NULL;
    u32 best_dist = JFG_SMART_DIST_INFINITE;
    s32 search_gen = gMod155_squadroncontrolsmart_bss_6;
    s32 i = 0;

    for (i = 0; i < JFG_SMART_PATH_POOL_CAP; i++) {
        if ((s32)(pool[i].flags_79 >> JFG_SMART_GEN_SHIFT) == search_gen) {
            u32 dist = pool[i].dist_to_goal_80;
            if ((dist == 0U) ||
                (((pool[i].flags_79 & JFG_SMART_FLAG_STATE_MASK) == JFG_SMART_FLAG_STATE_MASK) &&
                 (dist < best_dist))) {
                best_dist = dist;
                best_node = &pool[i];
            }
        }
    }

    return jfgSmartPathNodeToS32Ptr(best_node);
}

s32 * squadroncontrolsmart_step_16(s16 start_x, s16 start_z, s16 goal_x, s16 goal_z) {
    u32 root_addr = squadroncontrolsmart_step_9();
    Wave7ModsAiJfgSmartPathNode *node;
    s32 dx;
    s32 dz;

    if (root_addr == 0U) {
        return squadroncontrolsmart_step_15();
    }

    node = jfgU32ToSmartPathNode(root_addr);
    node->x[0] = start_x;
    node->z[0] = start_z;
    node->edge_idx[0] = JFG_SMART_EDGE_NONE;
    node->region_idx[0] = JFG_SMART_REGION_NONE;

    dx = (s32)goal_x - (s32)start_x;
    dz = (s32)goal_z - (s32)start_z;
    node->dist_to_goal_80 = jfgClampFloatToU32(sqrtf((f32)((dx * dx) + (dz * dz))));
    node->flags_79 |= JFG_SMART_FLAG_STATE_MASK;

    jfgWriteSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_3, goal_x);
    jfgWriteSmartHalfGlobal(&gMod155_squadroncontrolsmart_bss_4, goal_z);

    if (squadroncontrolsmart_step_14(jfgSmartPathNodeToS32Ptr(node)) != 0) {
        for (;;) {
            s32 *best_raw = squadroncontrolsmart_step_15();
            if (best_raw == NULL) {
                return NULL;
            }
            node = jfgS32PtrToSmartPathNode(best_raw);
            if (node->dist_to_goal_80 == 0U) {
                break;
            }
            if (squadroncontrolsmart_step_14(best_raw) == 0) {
                break;
            }
        }
    }

    return jfgSmartPathNodeToS32Ptr(node);
}
