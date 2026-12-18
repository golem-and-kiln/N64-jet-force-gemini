/* Squadron patrol arrival, orbit/anchor waypoint positioning, and turn/move steps. */

#include "game_api.h"
#include "subsystems/wave7_mods_ai_b13.h"

static s16 jfgClampTurnStep(s32 angle_diff) {
    if (angle_diff >= (JFG_SQUAD_TURN_STEP_MAX + 1)) {
        return (s16)JFG_SQUAD_TURN_STEP_MAX;
    }
    if (angle_diff < -JFG_SQUAD_TURN_STEP_MAX) {
        return (s16)(-JFG_SQUAD_TURN_STEP_MAX);
    }
    return (s16)angle_diff;
}

static f32 jfgCalcAxisStepVel(s16 target_coord, f32 cur_coord, f32 inv_steps) {
    f32 target_f = (f32)target_coord;

    if (cur_coord != target_f) {
        return (target_f - cur_coord) * inv_steps;
    }
    return 0.0f;
}

void squadstidyeventlist_step_31(void) {
    JfgSquadMissionStateB13 *mission;
    JfgSquaddieStateB13 *state;
    JfgAiActorObj *leader;
    JfgPatrolNodeB13 *node;
    f32 dist;
    u8 threshold;

    if (EnsureValidNode() == 0) {
        return;
    }

    mission = jfgSquadGetMission();
    leader = mission->member_head_58;
    state = jfgSquadGetCurState();
    node = &jfgSquadGetPatrolNodes()[mission->patrol_node_pair_3C & 0xFF];

    if (((state->flags_02 & JFG_SQUADDIE_FLAG02_BIT3) != 0U) || (mission->speed_scale_6C != 1.0f)) {
        return;
    }

    dist = GetRange(
        leader->pos.x,
        leader->pos.y,
        leader->pos.z,
        node->pos.x,
        node->pos.y,
        node->pos.z
    );
    threshold = squadstidyeventlist_step_30(node);

    if ((dist < (f32)threshold) && (squadstidyeventlist_step_25(node, 1) == 0)) {
        s16 node_pair = mission->patrol_node_pair_3C;
        u8 next_node = GetNextNodeNumber(
            (s32)mission->region_30,
            (u8)(node_pair & 0xFF),
            (node_pair >> 8) & 0xFF
        );

        if (ProcessNodeChange((s32)next_node) != 0) {
            squadstidyeventlist_step_25(node, 0);
        }
    }
}

void squadstidyeventlist_step_32(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();

    mission->wait_timer_2E--;
    if (mission->wait_timer_2E == 0) {
        f32 radius;
        s32 offset_x;
        s32 offset_z;
        s32 y_span;
        s32 offset_y;
        JfgAiActorObj *leader;

        mission->patrol_node_pair_3C = (s16)((u16)mission->patrol_node_pair_3C + JFG_SQUAD_ORBIT_ANGLE_STEP);
        radius = (f32)((s32)mission->orbit_radius_13 * JFG_SQUAD_ANCHOR_SCALE);
        offset_x = (s32)(Sinf((u32)(s32)mission->patrol_node_pair_3C) * radius);
        offset_z = (s32)(Cosf((s32)mission->patrol_node_pair_3C) * radius);

        y_span = (s32)mission->orbit_height_14 * JFG_SQUAD_ORBIT_Y_SCALE;
        offset_y = mathRnd(-y_span, y_span);

        mission->node_pos_x = (s16)(((s32)mission->anchor_x_10 * JFG_SQUAD_ANCHOR_SCALE) + offset_x);
        mission->node_pos_y = (s16)(((s32)mission->anchor_y_11 * JFG_SQUAD_ANCHOR_SCALE) + offset_y);
        mission->node_pos_z = (s16)(((s32)mission->anchor_z_12 * JFG_SQUAD_ANCHOR_SCALE) + offset_z);

        leader = jfgSquadGetLeaderObj();
        leader->vel.x = 0.0f;
        leader->vel.y = 0.0f;
        leader->vel.z = 0.0f;

        mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_ORBIT;
        squadsBehaviour = JFG_SQUAD_BEHAVIOUR_ORBIT;
    }
}

void squadstidyeventlist_step_33(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *tracked = jfgSquadGetTrackedObj();
    const JfgSquadCtrlStateB13 *ctrl = jfgSquadGetCtrlState();
    s32 sin_off = mathSin((u32)(s32)tracked->rot.x) >> 7;
    s32 cos_off = (s32)mathCos((s32)tracked->rot.x) >> 7;

    mission->node_pos_x = (s16)(s32)(tracked->pos.x - (f32)sin_off);
    mission->node_pos_y = (s16)(s32)(tracked->pos.y + (f32)ctrl->offset_y_24);
    mission->node_pos_z = (s16)(s32)(tracked->pos.z - (f32)cos_off);
}

void squadstidyeventlist_step_34(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *leader = jfgSquadGetLeaderObj();

    mission->node_pos_x = (s16)(s32)(leader->pos.x + (f32)((s32)mission->anchor_x_10 * JFG_SQUAD_ANCHOR_SCALE));
    mission->node_pos_y = (s16)(s32)(leader->pos.y + (f32)((s32)mission->anchor_y_11 * JFG_SQUAD_ANCHOR_SCALE));
    mission->node_pos_z = (s16)(s32)(leader->pos.z + (f32)((s32)mission->anchor_z_12 * JFG_SQUAD_ANCHOR_SCALE));
}

void squadstidyeventlist_step_35(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *tracked = jfgSquadGetTrackedObj();
    const JfgSquadCtrlStateB13 *ctrl = jfgSquadGetCtrlState();

    mission->node_pos_x = (s16)(s32)tracked->pos.x;
    mission->node_pos_y = (s16)(s32)(tracked->pos.y + (f32)ctrl->offset_y_24);
    mission->node_pos_z = (s16)(s32)tracked->pos.z;
}

void squadstidyeventlist_step_36(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();

    if (mission->wait_timer_2E != 0) {
        mission->wait_timer_2E--;
        if (mission->wait_timer_2E == 0) {
            mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_IDLE;
        }
    }
}

void squadstidyeventlist_step_37(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *leader = jfgSquadGetLeaderObj();
    s16 target_yaw = (s16)Arctanf(
        (f32)mission->node_pos_x - mission->target_pos.x,
        (f32)mission->node_pos_z - mission->target_pos.z
    );
    s16 yaw_step = jfgClampTurnStep(mathDiffAngle((s32)leader->rot.x, (s32)target_yaw));

    leader->rot.x = (s16)(leader->rot.x + yaw_step);

    if (target_yaw == leader->rot.x) {
        f32 dist = GetRange(
            (f32)mission->node_pos_x,
            (f32)mission->node_pos_y,
            (f32)mission->node_pos_z,
            mission->target_pos.x,
            mission->target_pos.y,
            mission->target_pos.z
        );
        f32 step_count = dist / (f32)((s32)mission->move_speed_24 >> 1);
        f32 inv_steps = 1.0f / step_count;

        mission->wait_timer_2E = (s16)(s32)step_count;
        leader->vel.x = jfgCalcAxisStepVel(mission->node_pos_x, mission->target_pos.x, inv_steps);
        leader->vel.y = jfgCalcAxisStepVel(mission->node_pos_y, mission->target_pos.y, inv_steps);
        leader->vel.z = jfgCalcAxisStepVel(mission->node_pos_z, mission->target_pos.z, inv_steps);
        mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_IDLE;
    }
}

void squadstidyeventlist_step_38(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();
    JfgAiActorObj *leader = jfgSquadGetLeaderObj();
    s16 yaw_step = jfgClampTurnStep(mathDiffAngle((s32)leader->rot.x, (s32)mission->target_yaw_3E));

    leader->rot.x = (s16)(leader->rot.x + yaw_step);

    if (mission->target_yaw_3E == leader->rot.x) {
        mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_FACED;
    }
}

void squadstidyeventlist_step_39(void) {
    JfgSquadMissionStateB13 *mission = jfgSquadGetMission();

    if (mission->squad_count_00 == 1U) {
        mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_IDLE;
    }

    mission->wait_timer_2E--;
    if (mission->wait_timer_2E == 0) {
        mission->behaviour_33 = JFG_SQUAD_BEHAVIOUR_IDLE;
    }
}
