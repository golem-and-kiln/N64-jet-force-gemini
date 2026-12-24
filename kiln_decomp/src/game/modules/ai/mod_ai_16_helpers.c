/* Jet Force Gemini patrol path initialization, squadron node command dispatch, and region queries. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b09.h"

static void jfgPopulatePatrolNodeLinks(Wave7ModsAiJfgPatrolNode *node, const u8 *level_items, s32 data_size) {
    s32 link_count = 0;
    s32 offset = 0;

    while (offset < data_size) {
        const JfgLevelItemHeader *hdr = jfgLevelItemHeaderAt(level_items + offset);

        if (hdr->type == JFG_PATROL_ITEM_TYPE_LINK) {
            const JfgLevelPatrolLinkDef *link_def = jfgLevelPatrolLinkAt(level_items + offset);

            if ((node->node_id == link_def->node_a) || (node->node_id == link_def->node_b)) {
                s32 target_id = -1;

                if (node->node_id == link_def->node_a) {
                    if ((link_def->dir_flags & JFG_PATROL_LINK_DIR_FWD) != 0) {
                        target_id = (s32)link_def->node_b;
                    }
                } else if ((link_def->dir_flags & JFG_PATROL_LINK_DIR_REV) != 0) {
                    target_id = (s32)link_def->node_a;
                }

                if ((target_id != -1) && (link_count < JFG_PATROL_MAX_NEIGHBORS)) {
                    node->neighbors[link_count] = (u8)target_id;
                    node->neighbor_flags[link_count] = (s8)((link_def->link_flags & JFG_PATROL_LINK_FLAGS_MASK) |
                                                            (link_def->dir_flags & ~JFG_PATROL_LINK_FLAGS_MASK));
                    node->neighbor_costs[link_count] = link_def->edge_cost;
                    link_count++;
                }
            }
        }
        offset += (s32)hdr->size;
    }

    while (link_count < JFG_PATROL_MAX_NEIGHBORS) {
        node->neighbors[link_count] = 0;
        node->neighbor_flags[link_count] = 0;
        node->neighbor_costs[link_count] = 0;
        link_count++;
    }
}

static void jfgAssignPatrolRegionGroups(Wave7ModsAiJfgPatrolNode *nodes, s32 node_count) {
    u8 group_id = 1;

    while (1) {
        s32 seeded = 0;
        s32 changed = 0;
        s32 i = 0;

        for (i = 1; i < node_count; i++) {
            if (nodes[i].region_group == 0) {
                nodes[i].region_group = group_id;
                seeded = 1;
                break;
            }
        }
        if (seeded == 0) {
            break;
        }

        do {
            changed = 0;
            for (i = 1; i < node_count; i++) {
                if (nodes[i].region_group == group_id) {
                    s32 k = 0;

                    for (k = 0; k < JFG_PATROL_MAX_NEIGHBORS; k++) {
                        u8 neighbor_id = nodes[i].neighbors[k];

                        if (neighbor_id == 0) {
                            break;
                        }
                        if (nodes[neighbor_id].region_group == 0) {
                            nodes[neighbor_id].region_group = group_id;
                            changed = 1;
                        }
                    }
                }
            }
        } while (changed != 0);

        group_id++;
    }
}

void PerformNodeCommand(s16 *out_cmd_param, OpaquePtr cmd_node_raw) {
    JfgSquadBaddyState *baddy_state = jfgGetCurrentBaddyState();
    JfgNodeCommand *cmd = cmd_node_raw;
    JfgObject *leader_obj = baddy_state->leader_obj;
    Wave7ModsAiJfgSquadMemberState *leader_state = leader_obj->state_ptr;

    switch (cmd->cmd_type) {
        case JFG_NODE_CMD_SET_BEHAVIOUR: {
            u8 behaviour = cmd->arg1;

            squadsBehaviour = (s8)behaviour;
            baddy_state->behaviour_07 = behaviour;
            baddy_state->mode_04 = behaviour;
            baddy_state->patrol_node_pair = 0;
            baddy_state->cmd_timer_3E = 0;
            break;
        }
        case JFG_NODE_CMD_MISSION_13_A:
        case JFG_NODE_CMD_MISSION_13_B:
            TryToSetMission(JFG_NODE_CMD_MISSION_TYPE, JFG_NODE_CMD_MISSION_SUB_13,
                            cmd->arg1, cmd->arg2, cmd->arg3);
            break;
        case JFG_NODE_CMD_MISSION_2:
            if (TryToSetMission(JFG_NODE_CMD_MISSION_TYPE, JFG_NODE_CMD_MISSION_SUB_2,
                                cmd->arg1, cmd->arg2, cmd->arg3) != 0) {
                leader_state->mission_param_4A = cmd->arg4;
            }
            break;
        case JFG_NODE_CMD_DISBAND: {
            JfgObject *curr_obj = leader_obj;
            Wave7ModsAiJfgSquadMemberState *curr_state = leader_state;
            s32 i = 0;

            for (i = 0; i < (s32)baddy_state->squad_count; i++) {
                JfgObject *next_obj = curr_state->next_squaddie;

                jfgRemoveSquaddieObj(curr_obj);
                if (next_obj == NULL) {
                    break;
                }
                curr_obj = next_obj;
                curr_state = curr_obj->state_ptr;
            }
            break;
        }
        case JFG_NODE_CMD_INVULN_STATE:
            baddy_state->cmd_state_33 = JFG_NODE_CMD_STATE_33_VAL;
            *out_cmd_param = (s16)((s32)cmd->arg2 << 8);
            baddy_state->cmd_timer_3E = 0;
            break;
        default:
            break;
    }
}

s32 EnsureValidNode(void) {
    JfgSquadBaddyState *baddy_state = jfgGetCurrentBaddyState();
    Wave7ModsAiJfgPatrolNode *nodes = jfgGetPatrolNodes();
    Wave7ModsAiJfgPatrolNode *node = NULL;

    if ((baddy_state->patrol_node_pair & 0xFF) != 0) {
        return 1;
    }

    baddy_state->patrol_node_pair = GetClosestPatrolNode(
        baddy_state->target_pos.x,
        baddy_state->target_pos.y,
        (u8)(s32)baddy_state->target_pos.z,
        0);
    node = &nodes[baddy_state->patrol_node_pair & 0xFF];
    baddy_state->node_pos_x = (s16)node->pos.x;
    baddy_state->node_pos_y = (s16)node->pos.y;
    baddy_state->node_pos_z = (s16)node->pos.z;

    if (baddy_state->patrol_node_pair == 0) {
        squadsBehaviour = JFG_SQUAD_FALLBACK_BEHAVIOUR;
        return 0;
    }
    return 1;
}

s32 PatrolPathsInit(OpaquePtr level_items_raw, s32 data_size) {
    const u8 *level_items = level_items_raw;
    Wave7ModsAiJfgPatrolNode *nodes = NULL;
    s32 offset = 0;

    MaxPatrolNodes = 1;
    while (offset < data_size) {
        const JfgLevelItemHeader *hdr = jfgLevelItemHeaderAt(level_items + offset);

        if (hdr->type == JFG_PATROL_ITEM_TYPE_NODE) {
            MaxPatrolNodes++;
        }
        offset += (s32)hdr->size;
    }

    if (MaxPatrolNodes >= 2) {
        PatrolNodes = mmAlloc(MaxPatrolNodes * (s32)sizeof(Wave7ModsAiJfgPatrolNode), JFG_PATROL_ALLOC_TAG);
    } else {
        MaxPatrolNodes = 0;
        PatrolNodes = NULL;
    }

    if (MaxPatrolNodes == 0) {
        return 0;
    }

    nodes = jfgGetPatrolNodes();
    offset = 0;
    while (offset < data_size) {
        const JfgLevelItemHeader *hdr = jfgLevelItemHeaderAt(level_items + offset);

        if (hdr->type == JFG_PATROL_ITEM_TYPE_NODE) {
            const JfgLevelPatrolNodeDef *node_def = jfgLevelPatrolNodeAt(level_items + offset);
            Wave7ModsAiJfgPatrolNode *node = &nodes[node_def->node_id];
            u8 flags_hi = (u8)((u8)(node_def->flags_15 << JFG_PATROL_NODE_HI_SHIFT) & JFG_PATROL_NODE_HI_MASK);
            s32 tag_idx = 0;

            node->pos.x = (f32)node_def->pos_x;
            node->pos.y = (f32)node_def->pos_y;
            node->pos.z = (f32)node_def->pos_z;
            node->node_id = node_def->node_id;
            node->flags_17 = (u8)((node_def->flags_10 & JFG_PATROL_NODE_FLAGS_MASK) | flags_hi);
            for (tag_idx = 0; tag_idx < 4; tag_idx++) {
                node->group_tags[tag_idx] = node_def->group_tags[tag_idx];
            }
            node->region_group = 0;
            node->extra_tag = node_def->extra_tag;
            node->runtime_10 = 0;
            node->param_31 = node_def->param_14;
            node->param_32 = node_def->param_11;
            node->param_33 = node_def->param_12;
            jfgPopulatePatrolNodeLinks(node, level_items, data_size);
        }
        offset += (s32)hdr->size;
    }

    jfgAssignPatrolRegionGroups(nodes, MaxPatrolNodes);
    return MaxPatrolNodes;
}

void CopyStaticsToPatrolNodes(OpaquePtr obj_raw) {
    JfgObject *obj = obj_raw;
    JfgSquadBaddyState *baddy_state = obj->state_ptr;
    s32 baddy_idx = 0;

    jfgSetCurrentBaddyState(baddy_state);
    baddy_idx = BaddyTypeToIndex((s32)baddy_state->baddy_type);
    gMod154_getclosestpatrolnode_bss_10 = jfgGetClosestPlayerObj();
    if (baddy_idx != -1) {
        gMod154_getclosestpatrolnode_bss_9 = jfgGetBaddyDataEntry(baddy_idx);
    } else {
        gMod154_getclosestpatrolnode_bss_9 = NULL;
    }
}

void _AutoInit00155(void) {
    JfgObject *player = jfgGetPlayerObject(0);

    gMod155_squadroncontrolsmart_bss_9 = (s16)player->pos.x;
    gMod155_squadroncontrolsmart_bss_10 = (s16)player->pos.z;
}

s32 _AutoExit00155(void) {
    JfgSquadExitSlot *slots = jfgGetSquadExitSlots();
    s32 i = 0;

    for (i = 0; i < JFG_SQUAD_EXIT_SLOT_COUNT; i++) {
        if (slots[i].alloc_ptr != NULL) {
            /* TODO: binary passes slots[i].alloc_ptr in $a0; game_api.h types mmFree(void). */
            mmFree();
        }
    }
    return 0;
}

s32 squadroncontrolsmart_step_1(s16 x0, s16 z0, s16 x1, s16 z1, s32 param4, s32 timestamp) {
    JfgSquadSmartRecord *records = jfgGetSquadSmartRecords();
    JfgSquadSmartRecord *target = NULL;
    s32 count = gMod155_squadroncontrolsmart_data_1;

    if (count < JFG_SQUAD_SMART_RECORD_CAP) {
        target = &records[count];
        gMod155_squadroncontrolsmart_data_1 = count + 1;
    } else {
        u32 max_timestamp = 0;
        s32 i = 0;

        target = &records[0];
        for (i = 0; i < JFG_SQUAD_SMART_RECORD_CAP; i++) {
            if (max_timestamp < records[i].timestamp) {
                max_timestamp = records[i].timestamp;
                target = &records[i];
            }
        }
    }

    target->x0 = x0;
    target->z0 = z0;
    target->x1 = x1;
    target->z1 = z1;
    target->timestamp = (u32)timestamp;
    target->flags_10 = 0;
    target->param4 = param4;
    return 0;
}

s32 squadroncontrolsmart_step_2(f32 x, f32 z, OpaquePtr region_raw) {
    JfgAiRegion *region = region_raw;
    JfgAiRegion *sub = NULL;

    if (IsPointInRegion(x, z, region) == 0) {
        return 0;
    }

    sub = region->next;
    while (sub != NULL) {
        if (((sub->flags & JFG_AI_REGION_EXCLUSION_FLAG) != 0) &&
            (IsPointInRegion(x, z, sub) != 0)) {
            return 0;
        }
        sub = sub->next;
    }

    return 1;
}
