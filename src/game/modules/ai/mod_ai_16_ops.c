/* Patrol pathfinding expansion, sniper fallback selection, and next patrol node routing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b10.h"

static u16 jfgSelectNextPatrolNode(void) {
    f32 best_score = gMod154_getclosestpatrolnode_data_3;
    u8 target_node = gMod154_getclosestpatrolnode_bss_6;
    JfgPatrolQueueSlot *queue = jfgGetPatrolQueue();
    JfgPatrolQueueSlot *best_slot = NULL;
    s32 i = 0;

    for (i = 0; i < JFG_PATROL_QUEUE_CAP; i++) {
        JfgPatrolQueueSlot *slot = &queue[i];

        if ((slot->path_nodes[slot->depth] == target_node) &&
            (slot->state != JFG_PATROL_QUEUE_CLOSED)) {
            return (u16)(slot->path_nodes[1] | JFG_PATROL_PATH_FOUND_BIT);
        }
    }

    for (i = 0; i < JFG_PATROL_QUEUE_CAP; i++) {
        JfgPatrolQueueSlot *slot = &queue[i];

        if (slot->state == JFG_PATROL_QUEUE_EMPTY) {
            break;
        }
        if ((slot->state == JFG_PATROL_QUEUE_VISITED) && (slot->score < best_score)) {
            best_score = slot->score;
            best_slot = slot;
        }
    }

    if (best_slot == NULL) {
        return 0U;
    }
    if (best_slot->path_nodes[1] != 0U) {
        return (u16)best_slot->path_nodes[1];
    }
    return (u16)best_slot->path_nodes[0];
}

static u16 jfgFindNextPatrolNode(u8 start_node, u8 target_node) {
    JfgPatrolWaypoint *waypoints = jfgGetPatrolWaypoints();
    OpaquePtr entry_raw = NULL;

    if (target_node == start_node) {
        return (u16)start_node;
    }

    jfgSetPatrolTargetX(waypoints[target_node].pos.x);
    jfgSetPatrolTargetZ(waypoints[target_node].pos.z);
    gMod154_getclosestpatrolnode_bss_6 = target_node;

    getclosestpatrolnode_step_4(start_node);
    entry_raw = getclosestpatrolnode_step_2(jfgGetPatrolQueueCursor());

    while (1) {
        if (entry_raw == NULL) {
            entry_raw = getclosestpatrolnode_step_1();
        }
        if (entry_raw == NULL) {
            return jfgSelectNextPatrolNode();
        }

        entry_raw = getclosestpatrolnode_step_2(entry_raw);
        if (entry_raw == jfgQueueFullSentinel()) {
            return jfgSelectNextPatrolNode();
        }
    }
}

static s32 jfgCheckPatrolNeighborStatus(u8 candidate_node, s32 avoid_node_raw) {
    u8 avoid_node = (u8)(avoid_node_raw & 0xFF);
    JfgPatrolWaypoint *waypoints = jfgGetPatrolWaypoints();
    JfgPatrolWaypoint *node = NULL;

    if (avoid_node == candidate_node) {
        return JFG_PATROL_STATUS_SAME_NODE;
    }
    if (candidate_node == 0U) {
        return JFG_PATROL_STATUS_ZERO_NODE;
    }

    node = &waypoints[candidate_node];
    if ((node->flags_17 & JFG_PATROL_NODE_FLAG_RESTRICTED) != 0U) {
        JfgPatrolBaddyDef *baddy_def = jfgGetPatrolBaddyDef();

        if ((baddy_def->flags_24 & JFG_PATROL_BADDY_ALLOW_RESTRICTED) == 0) {
            return JFG_PATROL_STATUS_RESTRICTED;
        }
    }

    return (s32)node->blocked_by;
}

OpaquePtr getclosestpatrolnode_step_2(OpaquePtr entry_raw) {
    JfgPatrolQueueSlot *entry = entry_raw;
    JfgPatrolQueueSlot *queue = jfgGetPatrolQueue();
    JfgPatrolWaypoint *waypoints = jfgGetPatrolWaypoints();
    JfgPatrolSquadState *squad_state = jfgGetPatrolSquadState();
    JfgPatrolWaypoint *current_node = &waypoints[entry->path_nodes[entry->depth]];
    s32 neighbor_idx = 0;

    entry->state = JFG_PATROL_QUEUE_VISITED;

    for (neighbor_idx = 0; neighbor_idx < JFG_PATROL_MAX_NEIGHBORS; neighbor_idx++) {
        u8 neighbor_id = current_node->neighbors[neighbor_idx];
        JfgPatrolWaypoint *neighbor_node = NULL;
        u32 new_cost = 0;
        s32 probe_count = 0;
        JfgPatrolQueueSlot *cursor = NULL;
        u8 depth_idx = 0;

        if (neighbor_id == 0U) {
            break;
        }

        neighbor_node = &waypoints[neighbor_id];
        if ((neighbor_node->blocked_by != 0U) &&
            (squad_state->squad_id_64 != neighbor_node->blocked_by)) {
            continue;
        }

        new_cost = (u32)current_node->neighbor_costs[neighbor_idx] + (u32)entry->cost;
        if (new_cost >= (u32)neighbor_node->path_cost) {
            continue;
        }

        neighbor_node->path_cost = (u16)new_cost;

        for (probe_count = 0; probe_count < JFG_PATROL_QUEUE_CAP; probe_count++) {
            cursor = jfgGetPatrolQueueCursor() + 1;
            if (cursor >= &queue[JFG_PATROL_QUEUE_CAP]) {
                cursor = &queue[0];
            }
            jfgSetPatrolQueueCursor(cursor);

            if ((cursor->state == JFG_PATROL_QUEUE_EMPTY) ||
                (cursor->state == JFG_PATROL_QUEUE_CLOSED)) {
                break;
            }
        }
        if (probe_count >= JFG_PATROL_QUEUE_CAP) {
            return jfgQueueFullSentinel();
        }

        cursor = jfgGetPatrolQueueCursor();
        for (depth_idx = 0U; depth_idx <= entry->depth; depth_idx++) {
            cursor->path_nodes[depth_idx] = entry->path_nodes[depth_idx];
        }
        cursor->path_nodes[entry->depth + 1U] = neighbor_id;
        cursor->cost = (u16)new_cost;
        cursor->depth = (u8)(entry->depth + 1U);
        cursor->state = JFG_PATROL_QUEUE_OPEN;
        cursor->score = GetRange2D(
            neighbor_node->pos.x,
            neighbor_node->pos.z,
            jfgGetPatrolTargetX(),
            jfgGetPatrolTargetZ()
        );

        if (gMod154_getclosestpatrolnode_bss_6 == cursor->path_nodes[cursor->depth]) {
            gMod154_getclosestpatrolnode_bss_7 = (s32)cursor->cost;
        }
    }

    return NULL;
}

u8 getclosestpatrolnode_step_3(void) {
    return (u8)(jfgSelectNextPatrolNode() & 0xFFU);
}

void getclosestpatrolnode_step_4(u8 start_node) {
    JfgPatrolQueueSlot *queue = jfgGetPatrolQueue();
    JfgPatrolWaypoint *waypoints = jfgGetPatrolWaypoints();
    JfgPatrolQueueSlot *cursor = &queue[0];
    s32 i = 0;

    memset(queue, 0, sizeof(JfgPatrolQueueSlot) * JFG_PATROL_QUEUE_CAP);
    jfgSetPatrolQueueCursor(cursor);

    for (i = 0; i < MaxPatrolNodes; i++) {
        waypoints[i].path_cost = JFG_PATROL_INITIAL_COST;
    }

    gMod154_getclosestpatrolnode_bss_7 = -1;
    waypoints[start_node].path_cost = 0U;
    cursor->path_nodes[0] = start_node;
    cursor->state = JFG_PATROL_QUEUE_OPEN;
    cursor->score = GetRange2D(
        waypoints[start_node].pos.x,
        waypoints[start_node].pos.z,
        jfgGetPatrolTargetX(),
        jfgGetPatrolTargetZ()
    );
}

u8 getclosestpatrolnode_step_5(u8 start_node, u8 target_node) {
    return (u8)(jfgFindNextPatrolNode(start_node, target_node) & 0xFFU);
}

s32 FallBackToSniperPoint(s32 start_node_raw) {
    JfgPatrolSquadState *squad_state = jfgGetPatrolSquadState();
    JfgObject *leader_obj = squad_state->leader_obj;
    JfgObject *player_obj = jfgGetPatrolTrackedPlayer();
    JfgPatrolWaypoint *waypoints = jfgGetPatrolWaypoints();
    u8 start_node = (u8)(start_node_raw & 0xFF);
    f32 candidate_dists[JFG_SNIPER_CANDIDATE_COUNT];
    u16 candidate_nodes[JFG_SNIPER_CANDIDATE_COUNT];
    u16 worst_slot = 0U;
    s32 swapped = 0;
    s32 i = 0;

    for (i = 0; i < JFG_SNIPER_CANDIDATE_COUNT; i++) {
        candidate_nodes[i] = 0U;
        candidate_dists[i] = gMod154_getclosestpatrolnode_data_4;
    }

    for (i = MaxPatrolNodes - 1; i >= 0; i--) {
        JfgPatrolWaypoint *node = &waypoints[i];

        if ((node->node_id != squad_state->current_node_74) &&
            (node->node_id != 0U) &&
            ((node->flags_17 & JFG_PATROL_NODE_FLAG_SNIPER) != 0U)) {
            f32 player_dist = GetRange(
                player_obj->pos.x,
                player_obj->pos.y,
                player_obj->pos.z,
                node->pos.x,
                node->pos.y,
                node->pos.z
            );

            if (player_dist > JFG_SNIPER_MIN_PLAYER_DIST) {
                f32 leader_dist = GetRange(
                    leader_obj->pos.x,
                    leader_obj->pos.y,
                    leader_obj->pos.z,
                    node->pos.x,
                    node->pos.y,
                    node->pos.z
                );
                f32 max_dist = 0.0f;
                s32 slot_idx = 0;

                for (slot_idx = JFG_SNIPER_CANDIDATE_COUNT - 1; slot_idx >= 0; slot_idx--) {
                    if (max_dist < candidate_dists[slot_idx]) {
                        max_dist = candidate_dists[slot_idx];
                        worst_slot = (u16)slot_idx;
                    }
                }

                if (leader_dist < candidate_dists[worst_slot]) {
                    candidate_nodes[worst_slot] = (u16)i;
                    candidate_dists[worst_slot] = leader_dist;
                }
            }
        }
    }

    do {
        swapped = 0;
        for (i = JFG_SNIPER_CANDIDATE_COUNT - 2; i >= 0; i--) {
            if (candidate_dists[i] < candidate_dists[i + 1]) {
                f32 swap_dist = candidate_dists[i];
                u16 swap_node = candidate_nodes[i];

                candidate_dists[i] = candidate_dists[i + 1];
                candidate_dists[i + 1] = swap_dist;
                candidate_nodes[i] = candidate_nodes[i + 1];
                candidate_nodes[i + 1] = swap_node;
                swapped = 1;
            }
        }
    } while (swapped != 0);

    for (i = JFG_SNIPER_CANDIDATE_COUNT - 1; i >= 0; i--) {
        u16 target_node = candidate_nodes[i];
        u16 path_result = 0U;

        if (target_node == 0U) {
            break;
        }
        path_result = jfgFindNextPatrolNode(start_node, (u8)(target_node & 0xFFU));
        if ((path_result & JFG_PATROL_PATH_FOUND_BIT) != 0U) {
            return (s32)(path_result & 0xFFU);
        }
    }

    return (s32)(jfgFindNextPatrolNode(start_node, (u8)(candidate_nodes[JFG_SNIPER_CANDIDATE_COUNT - 1] & 0xFFU)) & 0xFFU);
}

u8 getclosestpatrolnode_step_6(u8 candidate_node, s32 avoid_node_raw) {
    return (u8)jfgCheckPatrolNeighborStatus(candidate_node, avoid_node_raw);
}

u8 GetNextNodeNumber(s32 mode, u8 current_node, s32 avoid_node_raw) {
    JfgObject *player_obj = jfgGetPatrolTrackedPlayer();
    JfgPatrolSquadState *squad_state = jfgGetPatrolSquadState();
    JfgPatrolWaypoint *waypoints = jfgGetPatrolWaypoints();
    JfgPatrolWaypoint *curr_waypoint = &waypoints[current_node];
    u8 mode_byte = (u8)(mode & 0xFF);
    u8 avoid_node = (u8)(avoid_node_raw & 0xFF);
    u8 region_group = 0U;
    s32 valid_count = 0;
    s32 total_weight = 0;
    s32 has_blocked_neighbor = 0;
    u8 rand_pick = 0U;
    s32 accum_weight = 0;
    s32 i = 0;

    if (player_obj == NULL) {
        return 0U;
    }

    squad_state->flags_28 &= (u16)(~JFG_SQUAD_BADDY_FLAG28_AT_GOAL);

    if (current_node != 0U) {
        region_group = curr_waypoint->region_group;
    }

    if (squad_state->mode_32 == JFG_SQUAD_MODE_FLEE_FURTHEST) {
        u8 target_node = (u8)(jfgGetFurthestPatrolNodePos(
            player_obj->pos.x,
            player_obj->pos.y,
            player_obj->pos.z,
            (s32)region_group
        ) & 0xFF);
        u8 next_node = (u8)(jfgFindNextPatrolNode(current_node, target_node) & 0xFFU);

        if (next_node == current_node) {
            squad_state->flags_28 |= JFG_SQUAD_BADDY_FLAG28_AT_GOAL;
        }
        return next_node;
    }

    if (mode_byte == JFG_PATHFIND_MODE_CLOSEST) {
        u8 target_node = (u8)(jfgGetClosestPatrolNodePos(
            player_obj->pos.x,
            player_obj->pos.y,
            player_obj->pos.z,
            (s32)region_group
        ) & 0xFF);
        u8 next_node = (u8)(jfgFindNextPatrolNode(current_node, target_node) & 0xFFU);

        if (next_node == current_node) {
            squad_state->flags_28 |= JFG_SQUAD_BADDY_FLAG28_AT_GOAL;
        }
        return next_node;
    }

    for (i = JFG_PATROL_MAX_NEIGHBORS - 1; i >= 0; i--) {
        s32 status = jfgCheckPatrolNeighborStatus(curr_waypoint->neighbors[i], (s32)avoid_node);

        if (status == 0) {
            valid_count++;
            total_weight += (s32)(curr_waypoint->neighbor_flags[i] & JFG_PATROL_LINK_WEIGHT_MASK);
        } else if (status >= JFG_PATROL_STATUS_SQUAD_BLOCK_MIN) {
            has_blocked_neighbor = 1;
        }
    }

    if (valid_count == 0) {
        if (has_blocked_neighbor != 0) {
            return current_node;
        }
        if (avoid_node != 0U) {
            return avoid_node;
        }
        return current_node;
    }

    rand_pick = (u8)(mathRnd(1, total_weight) & 0xFF);
    for (i = JFG_PATROL_MAX_NEIGHBORS - 1; i >= 0; i--) {
        if (jfgCheckPatrolNeighborStatus(curr_waypoint->neighbors[i], (s32)avoid_node) == 0) {
            u8 flags = curr_waypoint->neighbor_flags[i];

            accum_weight += (s32)(flags & JFG_PATROL_LINK_WEIGHT_MASK);
            if (accum_weight >= (s32)rand_pick) {
                if ((flags & JFG_PATROL_LINK_FLAG_20) != 0U) {
                    squad_state->flags_28 |= JFG_SQUAD_BADDY_FLAG28_LINK_20;
                } else {
                    squad_state->flags_28 &= (u16)(~JFG_SQUAD_BADDY_FLAG28_LINK_20);
                }
                return curr_waypoint->neighbors[i];
            }
        }
    }

    return avoid_node;
}
