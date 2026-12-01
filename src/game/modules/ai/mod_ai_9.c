/* Squadron target scanning, per-frame AI module tick, tribal rescue, junction path setup, and region BSP queries. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b29.h"

void squadsMakeTargetList(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    JfgSquadActorB29 **obj_list = jfgSquadObjList(&start_idx, &end_idx);
    JfgSquadActorB29 **target_list = jfgSquadTargetList();
    s32 idx;

    gMod003_squadstidyeventlist_bss_33 = 0;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgSquadActorB29 *obj = obj_list[idx];

        if ((obj->queued_for_removal == 0U) && (obj->obj_type == JFG_SQUAD_TARGET_OBJ_TYPE)) {
            target_list[gMod003_squadstidyeventlist_bss_33] = obj;
            gMod003_squadstidyeventlist_bss_33 += 1;
            if (gMod003_squadstidyeventlist_bss_33 >= JFG_SQUAD_TARGET_MAX_COUNT) {
                break;
            }
        }
    }
}

void squadsModuleTick(s32 tick_arg) {
    JfgSquadActorB29 *player = jfgSquadGetPlayer(0);
    JfgSquadEventEntryB29 *events = jfgSquadGetEventList();
    u8 *zero_bytes = jfgSquadGetTickZeroBytes();
    u8 *disguise_timer = jfgSquadDisguiseTimerPtr();
    u8 *low_mem_cooldown = jfgSquadLowMemCooldownPtr();
    u8 *alert_timer = jfgSquadAlertTimerPtr();
    s32 max_nodes;
    s32 i;

    for (i = 0; i < 4; i++) {
        zero_bytes[i] = 0U;
    }

    if (gMod003_squadstidyeventlist_bss_31 != 0) {
        if (iDeltaTime < gMod003_squadstidyeventlist_bss_29) {
            gMod003_squadstidyeventlist_bss_29 -= iDeltaTime;
        } else {
            JfgSquadActorB29 *level_actor = gMod003_squadstidyeventlist_bss_23;
            JfgSquadPlayerStateB29 *level_state = level_actor->state_ptr;

            mainChangeLevel(
                gMod003_squadstidyeventlist_bss_30,
                (s32)level_state->level_entry_01,
                0,
                JFG_SQUAD_CHANGE_LVL_FLAGS,
                1,
                0
            );
            gMod003_squadstidyeventlist_bss_31 = 0;
        }
    }

    gMod003_squadstidyeventlist_data_11 ^= 1;
    if (*disguise_timer != 0U) {
        *disguise_timer -= 1U;
        if (*disguise_timer == 0U) {
            gMod003_squadstidyeventlist_bss_7 = 0U;
        }
    }

    if (player != NULL) {
        JfgSquadPlayerStateB29 *player_state = player->state_ptr;
        s32 disguise = (s32)player_state->disguise_189;

        if (PlayersDisguise != disguise) {
            PlayersDisguise = disguise;
        }
    }

    for (i = 0; i < JFG_SQUAD_EVENT_COUNT; i++) {
        if (events[i].active != 0U) {
            events[i].active -= 1U;
        }
    }

    if (*low_mem_cooldown < JFG_SQUAD_PANIC_COOLDOWN_MAX) {
        *low_mem_cooldown += 1U;
    }

    if (*alert_timer != 0U) {
        *alert_timer -= 1U;
    }

    if (MaxPatrolNodes != 0) {
        SetBlockedNodes();
    }

    max_nodes = MaxPatrolNodes;
    if (max_nodes > 1) {
        JfgPatrolNodeB29 *nodes = jfgSquadGetPatrolNodes();

        for (i = 1; i < max_nodes; i++) {
            JfgPatrolNodeB29 *node = &nodes[i];

            if ((node != NULL) && (node->attach_obj_word != 0U)) {
                JfgSquadActorB29 *attach_obj = jfgSquadActorFromWord(node->attach_obj_word);

                node->pos.x = attach_obj->pos.x;
                node->pos.y = attach_obj->pos.y;
                node->pos.z = attach_obj->pos.z;
            }
        }
    }

    if ((SquadsModuleFlags & JFG_SQUAD_MODULE_FLAG_FOOD) != 0) {
        squadsMakeFoodList();
    }
    if ((SquadsModuleFlags & JFG_SQUAD_MODULE_FLAG_TARGETS) != 0) {
        squadsMakeTargetList();
    }

    squadstidyeventlist_step_101(tick_arg);
}

void squadsSaveTribal(void) {
    OpaquePtr saved_squaddie = gMod003_squadstidyeventlist_bss_16;

    if (squadsPrepareToProcessSquaddie(NULL) != 0) {
        JfgSquadMemberStateB29 *squaddie_state = gMod003_squadstidyeventlist_bss_17;

        if (squaddie_state->mission_id_1A != JFG_SQUAD_SAVE_MISSION_ID) {
            TryToSetMission(
                JFG_SQUAD_SAVE_MISSION_TYPE,
                JFG_SQUAD_SAVE_MISSION_ID,
                0U,
                0U,
                0U
            );
            squaddie_state = gMod003_squadstidyeventlist_bss_17;
            squaddie_state->flags_00.bytes.b1 &= (u8)~JFG_SQUAD_SAVE_FLAG_MASK;
        }
    }

    if (PlayersDisguise != 0) {
        u8 *disguise_timer = jfgSquadDisguiseTimerPtr();

        gMod003_squadstidyeventlist_bss_7 = JFG_SQUAD_DISGUISE_ALERT_MODE;
        *disguise_timer = JFG_SQUAD_DISGUISE_ALERT_TICKS;
    }

    squadsPrepareToProcessSquaddie(saved_squaddie);
}

void AIJunctionControl(OpaquePtr obj_raw, s32 unused_arg) {
    JfgSquadActorB29 *obj = obj_raw;
    JfgJunctionState *state = obj->state_ptr;
    JfgJunctionSetup *setup = obj->setup_3C;
    s16 path_ids[JFG_JUNCTION_SLOT_COUNT];
    s16 path_nodes[JFG_JUNCTION_SLOT_COUNT];
    s32 slot;

    (void)unused_arg;

    if ((state->flags_10 & JFG_JUNCTION_FLAG_INIT) != 0U) {
        return;
    }

    animseqGetPathNumbers(obj->pos.x, obj->pos.y, obj->pos.z, path_ids, path_nodes);

    for (slot = JFG_JUNCTION_SLOT_COUNT - 1; slot >= 0; slot--) {
        state->junction_ids[slot] = setup->junction_ids[slot];
        state->path_ids[slot] = path_ids[slot];
        state->path_nodes[slot] = (u8)path_nodes[slot];
    }

    state->flags_10 |= JFG_JUNCTION_FLAG_INIT;
}

void squadsLowMemoryPanic(void) {
    s32 squadron_count = 0;
    JfgSquadActorB29 **squadron_list = jfgSquadGetSquadronList(&squadron_count);
    u8 *cooldown = jfgSquadLowMemCooldownPtr();
    u8 *track_vis = jfgSquadTrackVisibleArray();
    s32 idx;

    if (*cooldown < JFG_SQUAD_PANIC_COOLDOWN_MAX) {
        return;
    }

    for (idx = squadron_count - 1; idx >= 0; idx--) {
        JfgSquadActorB29 *squad_obj = squadron_list[idx];
        JfgSquadronStateB29 *squad_state = squad_obj->state_ptr;
        u8 status = squad_state->status_30;
        JfgSquadActorB29 *member;
        s32 can_despawn;

        if ((status < JFG_SQUAD_LOW_MEM_MIN_STATUS) || (status >= JFG_SQUAD_LOW_MEM_MAX_STATUS)) {
            continue;
        }

        member = squad_state->member_head_58;
        can_despawn = 1;
        while (member != NULL) {
            JfgSquadMemberStateB29 *member_state = member->state_ptr;

            if (member->queued_for_removal == 0U) {
                u32 flags = member_state->flags_00.word;

                if ((squad_state->door_id_75 != 0U) ||
                    (track_vis[member->block_id_2E + 1] != 0U) ||
                    ((flags & JFG_SQUAD_LOW_MEM_STATE_MASK) == JFG_SQUAD_LOW_MEM_STATE_MASK) ||
                    ((flags & JFG_SQUAD_LOW_MEM_STATE_BUSY) != 0U)) {
                    can_despawn = 0;
                    break;
                }
            }
            member = member_state->next_member_28;
        }

        if ((can_despawn != 0) && ((squadstidyeventlist_step_104(squad_obj, 0) & 1) == 0)) {
            squad_state->status_30 = JFG_SQUAD_LOW_MEM_NEW_STATUS;
            squad_state->timer_2E = JFG_SQUAD_LOW_MEM_NEW_TIMER;
        }
    }
}

void CopyStaticsToSquads(OpaquePtr squaddie_raw, OpaquePtr squadron_raw) {
    JfgSquadActorB29 *squaddie = squaddie_raw;
    JfgSquadActorB29 *squadron = squadron_raw;

    gMod003_squadstidyeventlist_bss_16 = squaddie;
    gMod003_squadstidyeventlist_bss_17 = (squaddie != NULL) ? squaddie->state_ptr : NULL;
    gMod003_squadstidyeventlist_bss_18 = squadron;
    gMod003_squadstidyeventlist_bss_19 = (squadron != NULL) ? squadron->state_ptr : NULL;
}

s32 IsPointInRegion(f32 x, f32 z, OpaquePtr region_raw) {
    JfgRegionB29 *region = region_raw;
    JfgRegionBspNode *node;
    JfgRegionEdgeB29 *edges;
    s32 edge_count;
    s32 edge_idx;

    if (jfgSquadIsValidRegion(region) == 0) {
        return 0;
    }

    node = jfgSquadRegionBspRoot(region);
    while (node->is_leaf == 0U) {
        if (z < ((node->slope * x) + node->intercept)) {
            node = node->data.branch.left;
        } else {
            node = node->data.branch.right;
        }
    }

    edge_count = (s32)node->data.leaf.edge_count;
    edges = jfgSquadRegionEdges(region);

    for (edge_idx = 0; edge_idx < edge_count; edge_idx++) {
        JfgRegionEdgeB29 *edge = &edges[node->data.leaf.start_edge + edge_idx];
        s16 angle0 = (s16)Arctanf(edge->z0 - z, edge->x0 - x);
        s16 angle1 = (s16)Arctanf(edge->z1 - z, edge->x1 - x);

        if (mathDiffAngle((s32)angle0, (s32)angle1) < 0) {
            return 0;
        }
    }

    return 1;
}

void squadstidyeventlist_step_105(f32 x1, f32 z1, f32 x2, f32 z2, f32 *out_x, f32 *out_z) {
    f32 seg_slope;
    f32 seg_intercept;
    f32 hit_x;

    if (x1 == x2) {
        *out_x = x1;
        *out_z = (gMod003_squadstidyeventlist_bss_45 * x1) + gMod003_squadstidyeventlist_bss_46;
        return;
    }

    seg_slope = (z2 - z1) / (x2 - x1);
    seg_intercept = z1 - (seg_slope * x1);
    hit_x = (gMod003_squadstidyeventlist_bss_46 - seg_intercept) /
            (seg_slope - gMod003_squadstidyeventlist_bss_45);

    *out_x = hit_x;
    *out_z = (hit_x * seg_slope) + seg_intercept;
}

s32 squadstidyeventlist_step_106(f32 x1, f32 z1, f32 x2, f32 z2, OpaquePtr node_raw) {
    JfgRegionBspNode *node = node_raw;
    f32 *split_x_ptr = jfgSquadBspSplitXPtr();
    f32 *split_z_ptr = jfgSquadBspSplitZPtr();
    s32 side1;
    s32 side2;

    if (node->is_leaf == 1U) {
        JfgRegionEdgeB29 *edges = jfgSquadCrossRegionEdges();
        JfgRegionEdgeB29 *edge = &edges[node->data.leaf.start_edge];
        u8 *hit_region_ptr = jfgSquadHitRegionIdxPtr();
        s32 edge_count = (s32)node->data.leaf.edge_count;
        s32 hit_found = 0;
        s32 i;

        for (i = 0; i < edge_count; i++) {
            s16 hit_x = 0;
            s16 hit_z = 0;

            if (DoLinesIntersect(
                    gMod003_squadstidyeventlist_bss_37,
                    gMod003_squadstidyeventlist_bss_38,
                    gMod003_squadstidyeventlist_bss_39,
                    gMod003_squadstidyeventlist_bss_40,
                    (s32)edge->x0,
                    (s32)edge->z0,
                    (s32)edge->x1,
                    (s32)edge->z1,
                    &hit_x,
                    &hit_z
                ) != 0) {
                s32 dx = gMod003_squadstidyeventlist_bss_37 - (s32)hit_x;
                s32 dz = gMod003_squadstidyeventlist_bss_38 - (s32)hit_z;
                u32 dist_sq = (u32)(dx * dx) + (u32)(dz * dz);

                if ((dist_sq != 0U) && (dist_sq < (u32)gMod003_squadstidyeventlist_bss_50)) {
                    gMod003_squadstidyeventlist_bss_50 = (s32)dist_sq;
                    gMod003_squadstidyeventlist_bss_48 = (s32)hit_x;
                    gMod003_squadstidyeventlist_bss_49 = (s32)hit_z;
                    gMod003_squadstidyeventlist_bss_51 = edge->edge_idx;
                    *hit_region_ptr = edge->region_idx;
                }

                if (gMod003_squadstidyeventlist_bss_47 == NULL) {
                    return 1;
                }
                hit_found = 1;
            }
            edge++;
        }

        if (gMod003_squadstidyeventlist_bss_47 != NULL) {
            return hit_found;
        }
        return 0;
    }

    side1 = (z1 < ((node->slope * x1) + node->intercept)) ? 1 : 0;
    gMod003_squadstidyeventlist_bss_41 = side1;
    side2 = (z2 < ((node->slope * x2) + node->intercept)) ? 1 : 0;
    gMod003_squadstidyeventlist_bss_42 = side2;

    if (side1 == side2) {
        JfgRegionBspNode *child = (side1 != 0) ? node->data.branch.left : node->data.branch.right;

        return squadstidyeventlist_step_106(x1, z1, x2, z2, child);
    }

    gMod003_squadstidyeventlist_bss_45 = node->slope;
    gMod003_squadstidyeventlist_bss_46 = node->intercept;
    squadstidyeventlist_step_105(x1, z1, x2, z2, split_x_ptr, split_z_ptr);

    {
        JfgRegionBspNode *first_child = (side1 != 0) ? node->data.branch.left : node->data.branch.right;
        JfgRegionBspNode *second_child = (side1 != 0) ? node->data.branch.right : node->data.branch.left;

        if (gMod003_squadstidyeventlist_bss_47 != NULL) {
            s32 hit_a = squadstidyeventlist_step_106(x1, z1, *split_x_ptr, *split_z_ptr, first_child);
            s32 hit_b = squadstidyeventlist_step_106(*split_x_ptr, *split_z_ptr, x2, z2, second_child);

            return hit_a | hit_b;
        }

        if (squadstidyeventlist_step_106(x1, z1, *split_x_ptr, *split_z_ptr, first_child) != 0) {
            return 1;
        }
        return (squadstidyeventlist_step_106(*split_x_ptr, *split_z_ptr, x2, z2, second_child) != 0) ? 1 : 0;
    }
}
