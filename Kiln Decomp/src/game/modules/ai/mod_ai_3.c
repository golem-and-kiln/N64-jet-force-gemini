/* Squadron patrol node progression, animated object placement, velocity-to-RPY helpers, and 2D geometry utilities. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b14.h"

void squadstidyeventlist_step_40(void) {
    JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();

    squadron->timer_2E = (s16)(squadron->timer_2E - 1);
    if (squadron->timer_2E == 0) {
        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_IDLE;
    }
}

void squadstidyeventlist_step_41(void) {
    JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();
    JfgB14PatrolNode *nodes = jfgB14PatrolNodes();
    JfgB14SquadObj *member = squadron->leader_obj_58;
    s32 all_ready = 1;

    squadron->flags_28 = (u16)(squadron->flags_28 & JFG_B14_SQUADRON_FLAG28_CLEAR_1000);

    while (member != NULL) {
        JfgB14SquaddieState *member_state = jfgB14SquaddieStateOf(member);

        if (((member_state->flags_02 & JFG_B14_SQUAD_FLAG2_BUSY) != 0U) ||
            (member_state->mission_id_1A == JFG_B14_MISSION_ALT_BUSY)) {
            all_ready = 0;
            break;
        }
        member = member_state->next_squaddie_28;
    }

    if (all_ready != 0) {
        s32 cur_node_idx = squadron->patrol_node_pair_3C & 0xFF;

        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_READY;
        squadron->timer_2E = (s16)nodes[cur_node_idx].extra_tag_1C;
    }
}

void squadstidyeventlist_step_42(void) {
    JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();
    JfgB14PatrolNode *nodes = jfgB14PatrolNodes();
    JfgB14SquadObj *leader = squadron->leader_obj_58;
    JfgB14PatrolNode *cur_node = &nodes[squadron->patrol_node_pair_3C & 0xFF];
    f32 dist_to_node = GetRange2D(leader->pos.x, leader->pos.z, cur_node->pos.x, cur_node->pos.z);

    if (dist_to_node < (f32)cur_node->group_tags_18[1]) {
        f32 vel_scale = gMod003_squadstidyeventlist_data_19;

        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_APPROACH;
        squadron->timer_3E = JFG_B14_SQUADRON_APPROACH_TICKS;
        leader->vel.x = (cur_node->pos.x - leader->pos.x) * vel_scale;
        leader->vel.y = (cur_node->pos.y - leader->pos.y) * vel_scale;
        leader->vel.z = (cur_node->pos.z - leader->pos.z) * vel_scale;
        squadstidyeventlist_step_48(leader);
    }
}

void squadstidyeventlist_step_43(void) {
    JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();

    squadron->timer_3E = (s16)(squadron->timer_3E - 1);
    if (squadron->timer_3E <= 0) {
        s16 node_pair = squadron->patrol_node_pair_3C;
        u8 next_node = GetNextNodeNumber(
            (s32)squadron->region_30,
            (u8)(node_pair & 0xFF),
            (node_pair >> 8) & 0xFF
        );

        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_ADVANCE;
        ProcessNodeChange((s32)next_node);
    }
}

void squadsSetupFirstNodes(void) {
    JfgB14SquadObj *saved_squaddie = jfgB14CurrentSquaddieObj();
    JfgB14PatrolNode *nodes = jfgB14PatrolNodes();

    if (squadsPrepareToProcessSquaddie(NULL) != 0) {
        JfgB14SquadObj *leader = jfgB14CurrentLeaderObj();
        JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();
        s16 closest_idx = jfgB14GetClosestPatrolNode(leader->pos.x, leader->pos.y, leader->pos.z, 0);
        u8 next_node = 0U;

        squadron->patrol_node_pair_3C = (s16)nodes[closest_idx].node_id_16;
        next_node = GetNextNodeNumber(
            (s32)squadron->region_30,
            (u8)(squadron->patrol_node_pair_3C & 0xFF),
            0
        );
        ProcessNodeChange((s32)next_node);
        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_ADVANCE;
    }

    squadsPrepareToProcessSquaddie(saved_squaddie);
}

void squadsPlaceOnAnimObject(OpaquePtr member_raw) {
    JfgB14SquadObj *member = member_raw;
    JfgB14SquaddieState *member_state = jfgB14SquaddieStateOf(member);
    JfgB14SquadObj *leader = member_state->leader_obj_24;
    JfgB14PatrolNode *nodes = jfgB14PatrolNodes();
    JfgB14SquadronState *leader_state = NULL;
    JfgB14PatrolNode *dest_node = NULL;
    JfgB14SquadObj *lock_obj = NULL;
    s16 node_pair = 0;
    s32 dest_node_idx = 0;
    Vec3f anim_offset;

    if (leader == NULL) {
        return;
    }

    leader_state = jfgB14SquadronStateOf(leader);
    node_pair = leader_state->patrol_node_pair_3C;
    if ((node_pair & 0xFF) == 0) {
        squadsSetupFirstNodes();
        node_pair = leader_state->patrol_node_pair_3C;
    }

    dest_node_idx = (s32)((u16)node_pair) >> 8;
    if (dest_node_idx == 0) {
        member->pos.x = leader->pos.x + (f32)((s32)member_state->formation_slot_15 * JFG_B14_ANIM_OBJ_SLOT_OFFSET);
        member->pos.y = leader->pos.y;
        member->pos.z = leader->pos.z;
        return;
    }

    dest_node = &nodes[dest_node_idx];
    lock_obj = jfgB14WordToSquadObj(dest_node->lock_obj_word_10);
    if (lock_obj == NULL) {
        lock_obj = jfgB14GetLockObjectForNode(dest_node);
        if (lock_obj == NULL) {
            return;
        }
        dest_node->lock_obj_word_10 = jfgB14SquadObjToWord(lock_obj);
    }

    anim_offset = member_state->anim_offset_38;
    mathOneFloatRPY(&lock_obj->rot.x, &anim_offset);
    member->pos.x = anim_offset.x + lock_obj->pos.x;
    member->pos.y = anim_offset.y + lock_obj->pos.y;
    member->pos.z = anim_offset.z + lock_obj->pos.z;
    member->rot.x = lock_obj->rot.x;
}

u8 squadstidyeventlist_step_44(void) {
    JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();
    JfgB14PatrolNode *nodes = jfgB14PatrolNodes();
    JfgB14SquadObj *member = squadron->leader_obj_58;
    u8 squad_count = squadron->squad_count;
    s32 dest_node_idx = (s32)((u16)squadron->patrol_node_pair_3C) >> 8;
    JfgB14PatrolNode *dest_node = NULL;
    JfgB14PatrolNode *cur_node = NULL;
    JfgB14SquadObj *lock_obj = NULL;
    JfgB14SquadObj *leader = NULL;
    u8 remaining = 0U;

    if (dest_node_idx == 0) {
        squadsSetupFirstNodes();
        dest_node_idx = (s32)((u16)jfgB14CurrentSquadronState()->patrol_node_pair_3C) >> 8;
    }

    if (dest_node_idx == 0) {
        return 0U;
    }

    dest_node = &nodes[dest_node_idx];
    if (dest_node->lock_obj_word_10 == 0) {
        JfgB14SquadObj *found_lock = jfgB14GetLockObjectForNode(dest_node);

        if (found_lock != NULL) {
            dest_node->lock_obj_word_10 = jfgB14SquadObjToWord(found_lock);
        }
    }

    lock_obj = jfgB14WordToSquadObj(dest_node->lock_obj_word_10);
    if (lock_obj == NULL) {
        return 0U;
    }

    jfgB14CurrentSquadronState()->lock_obj_word_54 = dest_node->lock_obj_word_10;

    for (remaining = squad_count; remaining != 0U; remaining--) {
        JfgB14SquaddieState *member_state = jfgB14SquaddieStateOf(member);

        if ((member_state->flags_03 & JFG_B14_SQUAD_FLAG3_SKIP_ANIM_SYNC) == 0U) {
            member_state->flags_02 = (u8)(member_state->flags_02 | JFG_B14_SQUAD_FLAG2_ON_ANIM_OBJ);
            if ((dest_node->group_tags_18[0] == JFG_B14_NODE_CMD_LOCK_MISSION) &&
                (TryToSetMission(
                    JFG_B14_MISSION_OWNER_ANIM_OBJ,
                    JFG_B14_MISSION_HOLD_ON_ANIM,
                    dest_node->group_tags_18[1],
                    dest_node->group_tags_18[2],
                    dest_node->group_tags_18[3]
                ) != 0)) {
                member_state->dest_extra_tag_4A = (s8)dest_node->extra_tag_1C;
            }
            squadsPlaceOnAnimObject(member);
            member->vel = lock_obj->vel;
            squadstidyeventlist_step_48(member);
        }
        member = member_state->next_squaddie_28;
    }

    squadron = jfgB14CurrentSquadronState();
    leader = squadron->leader_obj_58;
    cur_node = &nodes[squadron->patrol_node_pair_3C & 0xFF];
    if (GetRange2D(leader->pos.x, leader->pos.z, cur_node->pos.x, cur_node->pos.z) <= (f32)cur_node->group_tags_18[1]) {
        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_IDLE;
        squad_count = squadron->squad_count;
        member = squadron->leader_obj_58;

        for (remaining = squad_count; remaining != 0U; remaining--) {
            JfgB14SquaddieState *member_state = jfgB14SquaddieStateOf(member);

            member_state->flags_02 = (u8)(member_state->flags_02 & (u8)(~JFG_B14_SQUAD_FLAG2_ON_ANIM_OBJ));
            if (member_state->mission_owner_0B == JFG_B14_MISSION_OWNER_ANIM_OBJ) {
                ClearMissionFields(JFG_B14_MISSION_OWNER_ANIM_OBJ, 0);
                member_state->anim_slot_4B = 0U;
            }
            member = member_state->next_squaddie_28;
        }
    }

    return 0U;
}

void squadstidyeventlist_step_45(void) {
    JfgB14SquadronState *squadron = jfgB14CurrentSquadronState();
    JfgB14PatrolNode *nodes = jfgB14PatrolNodes();
    s32 dest_node_idx = (s32)((u16)squadron->patrol_node_pair_3C) >> 8;
    JfgB14SquadObj *leader = NULL;
    JfgB14PatrolNode *dest_node = NULL;
    JfgB14PatrolNode *cur_node = NULL;

    if (dest_node_idx == 0) {
        return;
    }

    leader = squadron->leader_obj_58;
    dest_node = &nodes[dest_node_idx];
    (void)GetRange2D(leader->pos.x, leader->pos.z, dest_node->pos.x, dest_node->pos.z);

    leader->pos.x = dest_node->pos.x;
    leader->pos.y = dest_node->pos.y;
    leader->vel.x = 0.0f;
    leader->vel.y = 0.0f;
    leader->vel.z = 0.0f;
    leader->pos.z = dest_node->pos.z;
    squadstidyeventlist_step_48(leader);

    squadron = jfgB14CurrentSquadronState();
    cur_node = &nodes[squadron->patrol_node_pair_3C & 0xFF];
    if (GetRange2D(leader->pos.x, leader->pos.z, cur_node->pos.x, cur_node->pos.z) <= (f32)cur_node->group_tags_18[1]) {
        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_IDLE;
    }

    if (GetRange2D(leader->pos.x, leader->pos.z, cur_node->pos.x, cur_node->pos.z) < (f32)cur_node->group_tags_18[1]) {
        f32 vel_scale = gMod003_squadstidyeventlist_data_20;

        squadron->active_flag_33 = JFG_B14_SQUADRON_STATE_APPROACH;
        squadron->timer_3E = JFG_B14_SQUADRON_APPROACH_TICKS;
        leader->vel.x = (cur_node->pos.x - leader->pos.x) * vel_scale;
        leader->vel.y = (cur_node->pos.y - leader->pos.y) * vel_scale;
        leader->vel.z = (cur_node->pos.z - leader->pos.z) * vel_scale;
        squadstidyeventlist_step_48(leader);
    }
}

void squadstidyeventlist_step_46(void) {
    JfgB14SquadronState *squadron = NULL;
    JfgB14PatrolNode *nodes = NULL;
    JfgB14PatrolNode *cur_node = NULL;
    JfgB14SquadObj *leader = NULL;
    JfgB14SquadObj *player = NULL;
    s32 cur_node_idx = 0;

    if (EnsureValidNode() == 0) {
        return;
    }

    squadron = jfgB14CurrentSquadronState();
    nodes = jfgB14PatrolNodes();
    cur_node_idx = squadron->patrol_node_pair_3C & 0xFF;
    cur_node = &nodes[cur_node_idx];
    leader = squadron->leader_obj_58;

    if ((cur_node->flags_17 & JFG_B14_PATROL_FLAG_SNIPER) != 0U) {
        squadron->last_sniper_node_74 = (s8)cur_node_idx;
    }

    if (squadron->aggro_scale_6C != 1.0f) {
        return;
    }

    if ((GetRange(leader->pos.x, leader->pos.y, leader->pos.z,
                  cur_node->pos.x, cur_node->pos.y, cur_node->pos.z) < (f32)squadstidyeventlist_step_30(cur_node)) &&
        (squadstidyeventlist_step_25(cur_node, 1) == 0)) {
        player = jfgB14ClosestPlayerObj();
        if ((GetRange(leader->pos.x, leader->pos.y, leader->pos.z,
                      player->pos.x, player->pos.y, player->pos.z) < JFG_B14_SNIPER_RETREAT_DIST) ||
            ((cur_node->flags_17 & JFG_B14_PATROL_FLAG_SNIPER) == 0U)) {
            s32 fallback_node = FallBackToSniperPoint(squadron->patrol_node_pair_3C & 0xFF);

            if (fallback_node != (jfgB14CurrentSquadronState()->patrol_node_pair_3C & 0xFF)) {
                ProcessNodeChange(fallback_node & 0xFF);
                jfgB14CurrentSquaddieState()->flags_01 |= JFG_B14_SQUAD_FLAG1_SNIPER_FALLBACK;
                return;
            }
        } else {
            jfgB14CurrentSquaddieState()->flags_01 &= (u8)(~JFG_B14_SQUAD_FLAG1_SNIPER_FALLBACK);
        }

        squadstidyeventlist_step_25(cur_node, 0);
    }
}

void squadstidyeventlist_step_47(void) {
    SquadronControlSmart(jfgB14CurrentLeaderObj());
}

void squadstidyeventlist_step_48(OpaquePtr actor_raw) {
    JfgB14SquadObj *actor = actor_raw;
    JfgB14SquaddieState *state = jfgB14SquaddieStateOf(actor);
    f32 horiz_dist_sq = (actor->vel.x * actor->vel.x) + (actor->vel.z * actor->vel.z);

    state->yaw_1C = (s16)Arctanf(actor->vel.x, actor->vel.z);
    state->pitch_1E = (s16)Arctanf(actor->vel.y, sqrtf(horiz_dist_sq));
    state->speed_20 = sqrtf((actor->vel.y * actor->vel.y) + horiz_dist_sq);
}

void squadstidyeventlist_step_49(s16 yaw_angle, f32 accel) {
    JfgB14SquadObj *squaddie = jfgB14CurrentSquaddieObj();
    JfgB14SquaddieState *runtime = jfgB14CurrentSquaddieState();

    squaddie->vel.x -= Sinf((u32)(s32)yaw_angle) * accel;
    squaddie->vel.z -= Cosf((s32)yaw_angle) * accel;
    runtime->yaw_1C = (s16)Arctanf(squaddie->vel.x, squaddie->vel.z);
    runtime->speed_20 = sqrtf((squaddie->vel.x * squaddie->vel.x) + (squaddie->vel.z * squaddie->vel.z));
}

f32 GetRange2D(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 dx = x0 - x1;
    f32 dz = z0 - z1;

    return sqrtf((dx * dx) + (dz * dz));
}

f32 GetRangeSquared2D(f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 dx = x0 - x1;
    f32 dz = z0 - z1;

    return (dx * dx) + (dz * dz);
}

s32 DoLinesIntersect(
    s32 x1, s32 y1, s32 x2, s32 y2,
    s32 x3, s32 y3, s32 x4, s32 y4,
    s16 *out_x, s16 *out_y
) {
    s32 a1 = y2 - y1;
    s32 b1 = x1 - x2;
    s32 c1 = (x2 * y1) - (x1 * y2);
    s32 side1_p3 = (a1 * x3) + (b1 * y3) + c1;
    s32 side1_p4 = (a1 * x4) + (b1 * y4) + c1;
    s32 a2 = 0;
    s32 b2 = 0;
    s32 c2 = 0;
    s32 side2_p1 = 0;
    s32 side2_p2 = 0;
    s32 denom = 0;

    if ((side1_p3 != 0) && (side1_p4 != 0) && ((side1_p3 ^ side1_p4) >= 0)) {
        return JFG_B14_LINE_NONE;
    }

    b2 = x3 - x4;
    a2 = y4 - y3;
    c2 = (x4 * y3) - (x3 * y4);
    side2_p1 = (a2 * x1) + (b2 * y1) + c2;
    side2_p2 = (a2 * x2) + (b2 * y2) + c2;
    if ((side2_p1 != 0) && (side2_p2 != 0) && ((side2_p1 ^ side2_p2) >= 0)) {
        return JFG_B14_LINE_NONE;
    }

    denom = (a1 * b2) - (a2 * b1);
    if (denom == 0) {
        return JFG_B14_LINE_PARALLEL;
    }

    if (out_x != NULL) {
        s32 half_denom = (denom < 0) ? (-denom / 2) : (denom / 2);
        s32 num_x = (b1 * c2) - (b2 * c1);
        s32 num_y = (a2 * c1) - (a1 * c2);
        s32 rounded_x = (num_x < 0) ? (num_x - half_denom) : (num_x + half_denom);
        s32 rounded_y = (num_y < 0) ? (num_y - half_denom) : (num_y + half_denom);

        *out_x = (s16)(rounded_x / denom);
        *out_y = (s16)(rounded_y / denom);
    }

    return JFG_B14_LINE_INTERSECT;
}

void squadstidyeventlist_step_50(s16 *vx, s16 *vy, s16 *vz, f32 min_speed) {
    s16 x = *vx;
    s16 y = *vy;
    s16 z = *vz;
    f32 mag = sqrtf((f32)((z * z) + (x * x) + (y * y)));

    if ((mag != 0.0f) && (mag < min_speed)) {
        *vx = (s16)(s32)(((f32)(*vx) / mag) * min_speed);
        *vy = (s16)(s32)(((f32)(*vy) / mag) * min_speed);
        *vz = (s16)(s32)(((f32)(*vz) / mag) * min_speed);
    }
}
