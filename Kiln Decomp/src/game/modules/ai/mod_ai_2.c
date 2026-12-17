/* Squadron targeting, patrol event dispatch, and animpath ring-buffer trail updates. */

#include "game_api.h"
#include "subsystems/wave7_mods_ai_b13.h"

static void jfgCopyAnimNodeData(JfgSquadAnimNode *dst, const JfgSquadAnimNode *src) {
    dst->rot_x = src->rot_x;
    dst->rot_y = src->rot_y;
    dst->rot_z = src->rot_z;
    dst->flags_07 = src->flags_07;
    dst->speed_08 = src->speed_08;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->aux_rot_x_18 = src->aux_rot_x_18;
    dst->aux_rot_y_1A = src->aux_rot_y_1A;
    dst->aux_rot_z_1C = src->aux_rot_z_1C;
    dst->branch_tag_1E = src->branch_tag_1E;
    dst->aux_speed_20 = src->aux_speed_20;
}

s32 squadstidyeventlist_step_20(s32 unused_0, s32 unused_1, s32 unused_2, s32 unused_3) {
    (void)unused_0;
    (void)unused_1;
    (void)unused_2;
    (void)unused_3;
    return 0;
}

s32 squadstidyeventlist_step_21(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_2, s32 unused_3) {
    JfgAiActorObj *actor = actor_raw;
    JfgAiActorObj *target = jfgSquadGetTargetObj();

    (void)unused_2;
    (void)unused_3;

    if (target != NULL) {
        *out_yaw = (s16)Arctanf(actor->pos.x - target->pos.x, actor->pos.z - target->pos.z);
    } else {
        *out_yaw = actor->rot.x;
    }

    return 1;
}

s32 squadstidyeventlist_step_22(s32 unused_0, s16 *out_yaw, s32 unused_2, s32 unused_3) {
    JfgSquaddieStateB13 *state = jfgSquadGetCurState();

    (void)unused_0;
    (void)unused_2;
    (void)unused_3;

    *out_yaw = state->yaw_1C;
    return 1;
}

s32 squadstidyeventlist_step_23(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_2, s32 unused_3) {
    JfgAiActorObj *actor = actor_raw;
    JfgAiActorObj *tracked = jfgSquadGetTrackedObj();

    (void)unused_2;
    (void)unused_3;

    *out_yaw = (s16)Arctanf(actor->pos.x - tracked->pos.x, actor->pos.z - tracked->pos.z);
    return 1;
}

s32 squadstidyeventlist_step_24(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_2, s32 unused_3) {
    JfgAiActorObj *actor = actor_raw;
    JfgAiActorObj *target = jfgSquadGetTargetObj();
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    s16 yaw_diff;
    s16 abs_diff;

    (void)unused_2;
    (void)unused_3;

    if (target == NULL) {
        s32 delay = mathRnd((s32)mission->fire_delay_min_60, (s32)mission->fire_delay_max_61);

        ClearMissionFields(1, (s8)delay);
        return 0;
    }

    *out_yaw = (s16)Arctanf(actor->pos.x - target->pos.x, actor->pos.z - target->pos.z);
    yaw_diff = (s16)mathDiffAngle((s32)*out_yaw, (s32)actor->rot.x);
    abs_diff = (yaw_diff < 0) ? (s16)(-yaw_diff) : yaw_diff;

    if (abs_diff < JFG_SQUAD_FIRE_ANGLE_THRESH) {
        s32 delay;

        squadsFireWeapon(0, 0U, 0);
        mission = jfgSquadGetMission();
        delay = mathRnd((s32)mission->fire_delay_min_60, (s32)mission->fire_delay_max_61);
        ClearMissionFields(1, (s8)delay);
    }

    return 1;
}

s32 squadstidyeventlist_step_25(OpaquePtr node_raw, s32 on_arrive) {
    JfgPatrolNodeB13 *node = node_raw;
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *leader = jfgSquadGetLeaderObj();
    u8 cmd_type = node->cmd_type_18;
    s32 is_post_change = ((1U << (cmd_type & 31U)) & JFG_PATROL_CMD_POST_CHANGE_MASK) != 0U;

    if ((is_post_change && (on_arrive != 0)) || (!is_post_change && (on_arrive == 0))) {
        return 0;
    }

    if ((cmd_type != JFG_PATROL_CMD_TYPE_NONE) && (mission->cmd_active_35 == 0U)) {
        u8 updated_cmd;

        mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_NODE_WAIT;
        mission->cmd_active_35 = 1U;
        mission->wait_timer_2E = (s16)node->cmd_wait_1C;
        PerformNodeCommand(&leader->rot.x, node_raw);

        updated_cmd = node->cmd_type_18;
        return (updated_cmd != JFG_PATROL_CMD_MISSION_13_A) &&
               (updated_cmd != JFG_PATROL_CMD_MISSION_13_B);
    }

    mission->cmd_active_35 = 0U;
    return 0;
}

OpaquePtr squadstidyeventlist_step_26(OpaquePtr node_raw) {
    JfgSquadAnimNode *cur_node = node_raw;
    JfgSquadAnimNode *next_node = cur_node->next;
    u8 branch_tag = next_node->branch_tag_1E;
    s32 obj_start = 0;
    s32 obj_end = 0;
    JfgAiActorObj **obj_list = jfgSquadGetObjList(&obj_start, &obj_end);
    JfgBranchNodeState *branch = NULL;
    s32 weight_sum = 0;
    s32 chosen_idx = 0;
    JfgSquadAnimPath *target_path;
    JfgSquadAnimNode *target_node;
    u8 node_step;
    s32 idx;

    if (branch_tag == 0U) {
        return next_node;
    }

    for (idx = obj_start; idx < obj_end; idx++) {
        JfgAiActorObj *obj = obj_list[idx];

        if ((obj->queued_for_removal == 0U) && (obj->obj_type == JFG_SQUAD_OBJ_TYPE_BRANCH)) {
            JfgBranchNodeState *candidate = obj->state_ptr;

            branch = candidate;
            if (candidate->tag_11 == branch_tag) {
                break;
            }
        }
    }

    if (branch == NULL) {
        return next_node;
    }

    for (idx = JFG_SQUAD_BRANCH_COUNT - 1; idx >= 0; idx--) {
        weight_sum += (s32)branch->weights[idx];
    }

    if (weight_sum > 0) {
        s32 roll = mathRnd(1, (s32)(u8)weight_sum);

        while (roll > 0) {
            roll -= (s32)branch->weights[chosen_idx];
            if (roll <= 0) {
                break;
            }
            chosen_idx++;
        }
    }

    target_path = jfgSquadGetAnimPath((s32)branch->path_ids[chosen_idx]);
    target_node = target_path->nodes;
    node_step = branch->node_indices[chosen_idx];

    while (node_step != 0U) {
        target_node = target_node->next;
        node_step--;
    }

    return target_node;
}

void squadstidyeventlist_step_27(void) {
    s32 path_idx = animseqGetFirstFreeIndex();
    s32 squad_slot = squadstidyeventlist_step_60();
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgSquadAnimPath *src_path;
    JfgSquadAnimPath *dst_path;
    JfgSquadAnimNode *ring_nodes;
    JfgSquadAnimNode *src_node;
    s32 i;

    mission->squad_slot_78 = (s8)squad_slot;
    if ((mission->squad_slot_78 == -1) || (path_idx == -1)) {
        return;
    }

    dst_path = jfgSquadAllocAnimPath(path_idx);
    jfgSquadGetAnimPathNumbers()[(s32)mission->squad_slot_78] = path_idx;

    src_path = jfgSquadWhichPathHasObject(mission->path_obj_54);
    if (src_path == NULL) {
        return;
    }

    squad_slot = (s32)mission->squad_slot_78;
    ring_nodes = jfgSquadGetAnimRing(squad_slot);

    dst_path->param_00 = src_path->param_00;
    dst_path->param_02 = JFG_SQUAD_ANIMPATH_TYPE_53;
    dst_path->remaining_nodes = src_path->remaining_nodes;
    dst_path->param_04 = src_path->param_04;
    dst_path->param_06 = src_path->param_06;
    dst_path->obj = NULL;
    dst_path->param_07 = src_path->param_07;
    dst_path->rate_0C = src_path->rate_0C;
    dst_path->progress_10 = src_path->progress_10;
    dst_path->cur_06 = src_path->cur_06;
    dst_path->flags_16 = JFG_SQUAD_ANIMPATH_FLAG_LOOP;
    dst_path->node_count = JFG_SQUAD_ANIM_RING_LEN;
    dst_path->cur_node = ring_nodes;
    dst_path->nodes = ring_nodes;
    dst_path->cur_07 = src_path->cur_07;
    dst_path->timer_1C = 0.0f;

    animseqInitPath(path_idx & 0xFF);

    src_node = src_path->cur_node;
    for (i = 0; i < JFG_SQUAD_ANIM_RING_LEN; i++) {
        JfgSquadAnimNode *dst_node = &ring_nodes[i];
        s32 prev_idx = (i == 0) ? (JFG_SQUAD_ANIM_RING_LEN - 1) : (i - 1);
        s32 next_idx = (i == (JFG_SQUAD_ANIM_RING_LEN - 1)) ? 0 : (i + 1);

        jfgCopyAnimNodeData(dst_node, src_node);
        dst_node->path_id_06 = (s8)path_idx;
        dst_node->prev = &ring_nodes[prev_idx];
        dst_node->next = &ring_nodes[next_idx];

        src_node = squadstidyeventlist_step_26(src_node);
    }

    dst_path->obj->flags_06 = (s16)(dst_path->obj->flags_06 | JFG_SQUAD_OBJ_FLAG_ACTIVE);
    jfgSquadSetNextSourceNode((s32)mission->squad_slot_78, src_node);
    animseqStartPath(path_idx & 0xFF);

    mission = jfgSquadGetMission();
    mission->path_obj_54 = dst_path->obj;
    mission->ring_phase_79 = 1U;
    dst_path->cur_node = dst_path->nodes->next;
}

void squadstidyeventlist_step_28(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    s32 squad_slot = (s32)mission->squad_slot_78;
    s32 path_idx = jfgSquadGetAnimPathNumbers()[squad_slot];
    JfgSquadAnimPath *path = jfgSquadGetAnimPath(path_idx);
    JfgSquadAnimNode *cursor = path->nodes;
    JfgSquadAnimNode *cur_node = path->cur_node;
    s32 ring_idx = 0;

    while (cursor != cur_node) {
        cursor = cursor->next;
        ring_idx++;
    }

    if (ring_idx != (s32)mission->ring_phase_79) {
        JfgSquadAnimNode *src_node = jfgSquadGetNextSourceNode(squad_slot);
        JfgSquadAnimNode *write_node = cur_node->prev->prev;
        JfgSquadAnimNode *next_src = squadstidyeventlist_step_26(src_node);

        mission = jfgSquadGetMission();
        jfgSquadSetNextSourceNode((s32)mission->squad_slot_78, next_src);
        jfgCopyAnimNodeData(write_node, src_node);

        mission = jfgSquadGetMission();
        mission->ring_phase_79++;
        if ((s32)mission->ring_phase_79 >= JFG_SQUAD_ANIM_RING_LEN) {
            mission->ring_phase_79 = 0U;
        }
    }

    path->obj->flags_06 = (s16)(path->obj->flags_06 | JFG_SQUAD_OBJ_FLAG_ACTIVE);
}

void squadstidyeventlist_step_29(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *path_obj = mission->path_obj_54;
    JfgTrailSample **path_lists = jfgSquadGetPathLists();
    JfgTrailSample *leader_sample;
    JfgAiActorObj *member;
    s32 trail_len;
    u8 path_list_idx;

    if (path_obj == NULL) {
        return;
    }

    if (mission->follow_path_31 != 1U) {
        mission->node_pos_x = (s16)(s32)path_obj->pos.x;
        mission = jfgSquadGetMission();
        mission->node_pos_y = (s16)(s32)mission->path_obj_54->pos.y;
        mission = jfgSquadGetMission();
        mission->node_pos_z = (s16)(s32)mission->path_obj_54->pos.z;
        return;
    }

    trail_len = (s32)mission->trail_spacing_1E * 2 * (s32)mission->squad_count_01;
    if (mission->squad_slot_78 == -1) {
        squadstidyeventlist_step_27();
    } else {
        squadstidyeventlist_step_28();
    }

    mission = jfgSquadGetMission();
    path_list_idx = mission->path_list_idx_77;
    if (path_list_idx == JFG_SQUAD_PATH_LIST_NONE) {
        s32 free_slot = JFG_SQUAD_PATH_LIST_MAX - 1;

        while ((free_slot >= 0) && (path_lists[free_slot] != NULL)) {
            free_slot--;
        }

        mission->path_list_idx_77 = (u8)free_slot;
        mission = jfgSquadGetMission();
        mission->trail_cursor_36 = 0U;
        if (free_slot >= 0) {
            path_lists[free_slot] = mmAlloc(trail_len * (s32)sizeof(JfgTrailSample), JFG_SQUAD_ALLOC_TAG);
        }

        mission = jfgSquadGetMission();
        path_list_idx = mission->path_list_idx_77;
    }

    path_obj = mission->path_obj_54;
    leader_sample = &path_lists[path_list_idx][mission->trail_cursor_36];
    leader_sample->pos.x = path_obj->pos.x;
    leader_sample->pos.y = path_obj->pos.y;
    leader_sample->pos.z = path_obj->pos.z;
    leader_sample->rot.x = path_obj->rot.x;
    leader_sample->rot.y = path_obj->rot.y;
    leader_sample->rot.z = path_obj->rot.z;

    member = mission->member_head_58;
    jfgSquadSetCurActor(member);

    while (member != NULL) {
        JfgSquaddieStateB13 *member_state = member->state_ptr;

        jfgSquadSetCurState(member_state);
        if (member_state->health_A6 > 0) {
            s32 sample_idx = (s32)mission->trail_cursor_36 -
                             ((s32)member_state->formation_slot_15 * ((s32)mission->trail_spacing_1E * 2));
            JfgAiActorObj *cur_actor;
            JfgTrailSample *sample;

            if (sample_idx < 0) {
                sample_idx += trail_len;
            }

            member->vel.x = 0.0f;
            cur_actor = jfgSquadGetCurActor();
            cur_actor->vel.y = 0.0f;
            cur_actor = jfgSquadGetCurActor();
            cur_actor->vel.z = 0.0f;

            sample = &path_lists[mission->path_list_idx_77][sample_idx];
            cur_actor = jfgSquadGetCurActor();
            squadstidyeventlist_step_48(cur_actor);

            cur_actor = jfgSquadGetCurActor();
            cur_actor->pos.x = sample->pos.x;
            cur_actor->pos.y = sample->pos.y;
            cur_actor->pos.z = sample->pos.z;
            cur_actor->rot.x = sample->rot.x;
            cur_actor->rot.y = sample->rot.y;
            cur_actor->rot.z = sample->rot.z;

            member_state = jfgSquadGetCurState();
        }

        member = member_state->next_member;
        jfgSquadSetCurActor(member);
    }

    mission = jfgSquadGetMission();
    mission->trail_cursor_36++;
    if ((s32)mission->trail_cursor_36 >= trail_len) {
        mission->trail_cursor_36 = 0U;
    }
}

u8 squadstidyeventlist_step_30(OpaquePtr node_raw) {
    JfgPatrolNodeB13 *node = node_raw;
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();

    if (mission->speed_scale_6C == 1.0f) {
        return (u8)(node->radius_31 + JFG_SQUAD_PATROL_RANGE_BONUS);
    }
    return node->radius_31;
}
