/* Squaddie movement, speed smoothing, ground-height tracking, yaw targeting, and locomotion step pipelines. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b20.h"

static void jfgUpdateHorizontalVelocityFromMoveYaw(
    JfgB20SquadObj *squaddie,
    const JfgB20SquaddieState *state
) {
    squaddie->vel.x = Sinf((u32)(s32)state->move_yaw_1C) * state->speed_20;
    squaddie->vel.z = Cosf((s32)state->move_yaw_1C) * state->speed_20;
}

static f32 jfgGetMemberStopDistance(
    const JfgB20SquadObj *squaddie,
    const JfgB20SquadronState *squadron_state
) {
    if (squaddie == squadron_state->member_head_58) {
        return 0.0f;
    }
    return jfgB20BaddyData()->stop_dist_10;
}

static s16 jfgAimAtTargetObj(
    const JfgB20SquadObj *squaddie,
    const JfgB20SquaddieState *state
) {
    const JfgB20SquadObj *target_obj = state->target_obj_64;

    if (target_obj != NULL) {
        return (s16)Arctanf(
            squaddie->pos.x - target_obj->pos.x,
            squaddie->pos.z - target_obj->pos.z
        );
    }
    return squaddie->rot.x;
}

static void jfgLandSquaddieOnGround(JfgB20SquaddieState *state) {
    state->flags_00 &= (u8)~JFG_B20_SQUADDIE_FLAG0_AIRBORNE;
    state->flags_02 &= (u8)~JFG_B20_SQUADDIE_FLAG2_HOVER_BRAKE;

    if ((state->mission_id_1A == JFG_B20_MISSION_WAYPOINT_ACTION) &&
        (state->substate_1B == JFG_B20_SQUAD_SUBSTATE_4)) {
        state->anim_slot_4B = 0;
        ClearMissionFields(2, 0);
    }
}

void squadstidyeventlist_step_70(void) {
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    f32 target_dist;
    f32 accel_by_dist;
    f32 max_speed;
    f32 desired_speed;

    if (squaddie_state->mode_0A == JFG_B20_SQUADDIE_MODE_INACTIVE) {
        jfgB20SetDesiredSpeed(0.0f);
        return;
    }

    target_dist = jfgB20GetTargetDist();
    accel_by_dist = (target_dist * target_dist) * gMod003_squadstidyeventlist_data_32;
    max_speed = (f32)squadron_state->max_accel_26 * gMod003_squadstidyeventlist_data_33;
    desired_speed = (max_speed < accel_by_dist) ? max_speed : accel_by_dist;

    if ((squaddie_state->flags_02 & JFG_B20_SQUADDIE_FLAG2_SPEED_2X) != 0U) {
        jfgB20SetDesiredSpeed(desired_speed * 2.0f);
        return;
    }

    if (((squaddie_state->flags_00 & JFG_B20_SQUADDIE_FLAG0_SPEED_5X) != 0U) ||
        ((squaddie_state->flags_01 & JFG_B20_SQUADDIE_FLAG1_SPEED_5X_ALT) != 0U)) {
        jfgB20SetDesiredSpeed(desired_speed * 5.0f);
        return;
    }

    jfgB20SetDesiredSpeed(desired_speed);
}

void squadstidyeventlist_step_71(void) {
    const JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    f32 smooth_accel = GetSmoothAcceleration(
        (s32)(jfgB20GetTargetDist() * JFG_B20_ACCEL_SCALE_10),
        squaddie_state->speed_20 * JFG_B20_ACCEL_SCALE_10,
        (f32)squadron_state->max_accel_26
    );

    jfgB20SetDesiredSpeed(smooth_accel * gMod003_squadstidyeventlist_data_34);
}

void squadstidyeventlist_step_72(s32 target_y_offset) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    f32 target_y = (f32)target_y_offset + jfgB20GetGoalPosY();
    f32 delta_y = target_y - squaddie->pos.y;
    f32 accel_y = GetSmoothAcceleration(
        (s32)(delta_y * JFG_B20_ACCEL_SCALE_10),
        squaddie->vel.y * JFG_B20_ACCEL_SCALE_10,
        (f32)squadron_state->max_accel_26
    );

    squaddie->vel.y += accel_y * gMod003_squadstidyeventlist_data_35;
}

void squadstidyeventlist_step_73(f32 lat_scale, f32 fwd_scale) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    s16 rel_yaw = (s16)(squaddie_state->move_yaw_1C - squaddie->rot.x);
    f32 lat_vel = Sinf((u32)(s32)rel_yaw) * squaddie_state->speed_20 * lat_scale;
    f32 fwd_vel = Cosf((s32)rel_yaw) * squaddie_state->speed_20 * fwd_scale;

    squaddie_state->move_yaw_1C = (s16)(Arctanf(lat_vel, fwd_vel) + (s32)squaddie->rot.x);
    squaddie_state->speed_20 = sqrtf((lat_vel * lat_vel) + (fwd_vel * fwd_vel));
    jfgUpdateHorizontalVelocityFromMoveYaw(squaddie, squaddie_state);
}

void squadstidyeventlist_step_74(void) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    s16 diff = (s16)mathDiffAngle((s32)squaddie->rot.x, (s32)jfgB20GetDesiredYaw());
    s16 abs_diff = (diff < 0) ? (s16)-diff : diff;
    s16 excess = (s16)(abs_diff - JFG_B20_TURN_ANGLE_MIN);
    f32 speed_scale;

    if (excess < 0) {
        excess = 0;
    }

    speed_scale = (f32)(JFG_B20_TURN_ANGLE_SPAN - (s32)excess) * JFG_B20_TURN_ANGLE_INV_SCALE;
    if (speed_scale > 1.0f) {
        speed_scale = 1.0f;
    }
    if (speed_scale < 0.0f) {
        speed_scale = 0.0f;
    }

    squaddie_state->speed_20 *= speed_scale;
    jfgUpdateHorizontalVelocityFromMoveYaw(squaddie, squaddie_state);
}

void squadstidyeventlist_step_75(void) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    f32 max_fwd_speed = (f32)squadron_state->max_fwd_speed_24;
    f32 min_speed = (f32)squadron_state->min_speed_25;

    if ((jfgB20BaddyData()->stop_dist_10 > 0.0f) ||
        (jfgB20GetTargetDist() > JFG_B20_BRAKE_RANGE_THRESHOLD)) {
        squaddie_state->speed_20 *= gMod003_squadstidyeventlist_data_36;
    }

    if (max_fwd_speed < squaddie_state->speed_20) {
        squaddie_state->speed_20 = max_fwd_speed;
    }
    if (squaddie_state->speed_20 < min_speed) {
        squaddie_state->speed_20 = min_speed;
    }

    jfgUpdateHorizontalVelocityFromMoveYaw(squaddie, squaddie_state);
}

void squadstidyeventlist_step_76(f32 vel_scale) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();

    squaddie->vel.x *= vel_scale;
    squaddie->vel.z *= vel_scale;
    squaddie_state->move_yaw_1C = (s16)Arctanf(squaddie->vel.x, squaddie->vel.z);
    squaddie_state->speed_20 = sqrtf(
        (squaddie->vel.x * squaddie->vel.x) + (squaddie->vel.z * squaddie->vel.z)
    );
}

void squadstidyeventlist_step_77(void) {
    const JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    f32 stop_dist = jfgGetMemberStopDistance(squaddie, jfgB20SquadronState());

    if (jfgB20GetTargetDist() < stop_dist) {
        squadstidyeventlist_step_76(gMod003_squadstidyeventlist_data_37);
        return;
    }

    squadstidyeventlist_step_49(squaddie->rot.x, jfgB20GetDesiredSpeed());
}

void squadstidyeventlist_step_78(void) {
    f32 stop_dist = jfgGetMemberStopDistance(jfgB20SquaddieObj(), jfgB20SquadronState());

    if (stop_dist < jfgB20GetTargetDist()) {
        squadstidyeventlist_step_49(jfgB20GetDesiredYaw(), jfgB20GetDesiredSpeed());
    }
}

s16 squadstidyeventlist_step_79(f32 dist_to_goal, f32 target_x, s32 target_z_bits) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    u8 behaviour;
    u8 mode;
    u8 substate_30;
    u8 substate_31;
    u16 squad_flags_28;

    if ((s32)squaddie_state->anim_slot_4B >= JFG_B20_ANIM_HOLD_THRESHOLD) {
        return squaddie->rot.x;
    }

    if (squaddie_state->mission_id_1A != 0U) {
        s16 mission_yaw = 0;
        JfgB20MissionYawHandlerFn handler =
            jfgB20SquadData12()->mission_yaw_handlers[squaddie_state->mission_id_1A];
        s32 status = handler(
            squaddie,
            &mission_yaw,
            jfgB20F32Bits(target_x),
            target_z_bits
        );

        if (status != 0) {
            if (status == 1) {
                return mission_yaw;
            }
            return jfgAimAtTargetObj(squaddie, squaddie_state);
        }
    }

    behaviour = squadron_state->behaviour_33;
    mode = squadron_state->mode_32;

    if ((behaviour == JFG_B20_SQUAD_BEHAVIOUR_TARGET_19) ||
        ((squaddie_state->flags_01 & JFG_B20_SQUADDIE_FLAG1_AIM_TARGET) != 0U) ||
        (mode == JFG_B20_SQUAD_MODE_FOLLOW_B) ||
        (mode == JFG_B20_SQUAD_MODE_FOLLOW_12)) {
        return jfgAimAtTargetObj(squaddie, squaddie_state);
    }

    if ((mode == JFG_B20_SQUAD_MODE_FOLLOW_C) &&
        ((squaddie_state->flags_01 & JFG_B20_SQUADDIE_FLAG1_MODE_0C_OVR) == 0U) &&
        ((squadron_state->flags_28 & JFG_B20_SQUAD_FLAG28_FORCE_HEADING) == 0U)) {
        return jfgAimAtTargetObj(squaddie, squaddie_state);
    }

    if (behaviour == JFG_B20_SQUAD_BEHAVIOUR_EVENT_21) {
        const JfgB20SquadEventEntry *event = &jfgB20SquadEvents()[squadron_state->event_idx_65];

        return (s16)Arctanf(
            squaddie->pos.x - (f32)event->pos_x,
            squaddie->pos.z - (f32)event->pos_z
        );
    }

    if (((squaddie_state->flags_00 & JFG_B20_SQUADDIE_FLAG0_FIXED_YAW) != 0U) &&
        (squaddie_state->squaddie_flag_17 != 0U)) {
        if ((squaddie_state->flags_01 & JFG_B20_SQUADDIE_FLAG1_YAW_LOCKED) == 0U) {
            s16 fixed_yaw = (s16)(JFG_B20_FIXED_YAW_BASE - ((s32)squadron_state->fixed_yaw_1B << 8));

            squaddie_state->move_yaw_1C = fixed_yaw;
            squaddie->rot.x = fixed_yaw;
        }
        return squaddie->rot.x;
    }

    squad_flags_28 = squadron_state->flags_28;
    substate_30 = squadron_state->substate_30;

    if (((squad_flags_28 & JFG_B20_SQUAD_FLAG28_AIM_TARGET) != 0U) ||
        ((substate_30 == JFG_B20_SQUAD_SUBSTATE_3) && (squaddie_state->flags_03 < 0))) {
        return jfgAimAtTargetObj(squaddie, squaddie_state);
    }

    if (mode == JFG_B20_SQUAD_MODE_SMART_FACER) {
        return SmartFacer(squaddie, jfgB20GetTargetYaw());
    }

    if ((squaddie_state->flags_03 & JFG_B20_SQUADDIE_FLAG3_NO_MOVE) != 0) {
        return jfgAimAtTargetObj(squaddie, squaddie_state);
    }

    if (squadron_state->baddy_type_2C == JFG_B20_SQUAD_TYPE_FLOPSY_DOG) {
        return FlopsyDogFacer(squaddie, jfgB20GetGoalPosX(), jfgB20GetGoalPosZ());
    }

    if ((dist_to_goal < jfgB20BaddyData()->engage_dist_14) &&
        ((squad_flags_28 & JFG_B20_SQUAD_FLAG28_FORCE_HEADING) == 0U)) {
        if ((mode == JFG_B20_SQUAD_MODE_HOLD_9) &&
            (substate_30 != JFG_B20_SQUAD_SUBSTATE_3) &&
            (substate_30 != JFG_B20_SQUAD_SUBSTATE_4)) {
            if (((squaddie_state->flags_01 & JFG_B20_SQUADDIE_FLAG1_YAW_LOCKED) != 0U) &&
                (squaddie->setup_ptr_3C != NULL)) {
                return (s16)((u32)squaddie->setup_ptr_3C->yaw_byte_0D << 8);
            }
            return (s16)(JFG_B20_FIXED_YAW_BASE - ((s32)squadron_state->fixed_yaw_1B << 8));
        }

        substate_31 = squadron_state->substate_31;
        if (substate_31 == JFG_B20_SQUAD_SUBSTATE31_TARGET) {
            return jfgAimAtTargetObj(squaddie, squaddie_state);
        }
        if ((substate_31 == JFG_B20_SQUAD_SUBSTATE31_RETREAT_7) ||
            (substate_31 == JFG_B20_SQUAD_SUBSTATE31_RETREAT_A)) {
            return (s16)(Arctanf(
                squaddie->pos.x - squadron_state->offset_pos_48.x,
                squaddie->pos.z - squadron_state->offset_pos_48.z
            ) - JFG_B20_YAW_HALF_TURN);
        }
        return jfgB20SquadronObj()->rot.x;
    }

    if (behaviour == JFG_B20_SQUAD_BEHAVIOUR_PATROL_1D) {
        u32 node_idx = (u32)(u16)squadron_state->patrol_nodes_3C & 0xFFU;

        if (node_idx != 0U) {
            const JfgB20PatrolNode *node = &jfgB20PatrolNodes()[node_idx];

            return (s16)Arctanf(
                squaddie->pos.x - node->pos.x,
                squaddie->pos.z - node->pos.z
            );
        }
        return 0;
    }

    return jfgB20GetDesiredYaw();
}

void squadstidyeventlist_step_80(void) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    const JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    f32 max_accel = (f32)squadron_state->max_accel_26 * gMod003_squadstidyeventlist_data_38;

    if ((squaddie_state->flags_02 & JFG_B20_SQUADDIE_FLAG2_SPEED_2X) != 0U) {
        max_accel += max_accel;
    }

    squaddie->vel.y += squadstidyeventlist_step_63(
        squaddie->pos.y,
        jfgB20GetGoalPosY(),
        squaddie->vel.y,
        max_accel
    );
}

f32 squadstidyeventlist_step_81(void) {
    const JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    const JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    const JfgB20PatrolNode *nodes = jfgB20PatrolNodes();
    u8 mode = squadron_state->mode_32;
    u16 node_pair;
    u32 curr_idx;
    u32 prev_idx;
    const JfgB20PatrolNode *curr_node;
    const JfgB20PatrolNode *prev_node;
    f32 dx_seg;
    f32 dz_seg;
    f32 dx_actor;
    f32 dz_actor;
    f32 seg_len;
    f32 actor_dist;
    f32 cos_diff;
    f32 proj;
    f32 denom;

    if ((mode != JFG_B20_SQUAD_MODE_PATROL_2) &&
        (mode != JFG_B20_SQUAD_MODE_PATROL_13) &&
        (mode != JFG_B20_SQUAD_MODE_FOLLOW_C)) {
        return squadron_state->offset_pos_48.y;
    }

    node_pair = (u16)squadron_state->patrol_nodes_3C;
    curr_idx = (u32)node_pair & 0xFFU;
    if (curr_idx == 0U) {
        return squadron_state->offset_pos_48.y;
    }

    curr_node = &nodes[curr_idx];
    if ((curr_node->node_type_18 == JFG_B20_PATROL_NODE_TYPE_FIXED_Y) ||
        ((squaddie_state->mission_id_1A == JFG_B20_MISSION_WAYPOINT_ACTION) &&
         (squaddie_state->substate_1B == JFG_B20_SQUAD_SUBSTATE_4))) {
        return curr_node->pos.y;
    }

    prev_idx = (u32)node_pair >> 8;
    if (prev_idx == 0U) {
        return curr_node->pos.y;
    }

    prev_node = &nodes[prev_idx];
    if (curr_node->pos.y == prev_node->pos.y) {
        return curr_node->pos.y;
    }

    dx_seg = prev_node->pos.x - curr_node->pos.x;
    dz_seg = prev_node->pos.z - curr_node->pos.z;
    dx_actor = squaddie->pos.x - prev_node->pos.x;
    dz_actor = squaddie->pos.z - prev_node->pos.z;

    seg_len = sqrtf((dx_seg * dx_seg) + (dz_seg * dz_seg));
    cos_diff = Cosf(Arctanf(dx_actor, dz_actor) - Arctanf(dx_seg, dz_seg));
    actor_dist = sqrtf((dx_actor * dx_actor) + (dz_actor * dz_actor));
    proj = actor_dist * cos_diff;
    denom = (proj + seg_len) - proj;

    return (-(proj / denom) * (curr_node->pos.y - prev_node->pos.y)) + prev_node->pos.y;
}

void squadstidyeventlist_step_82(void) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    f32 ground_y;
    f32 next_y;

    if (((squadron_state->flags_28 & JFG_B20_SQUAD_FLAG28_NO_GROUND) != 0U) ||
        ((squaddie_state->flags_01 & JFG_B20_SQUADDIE_FLAG1_FALL_CHECK) != 0U) ||
        ((jfgB20BaddyData()->flags_24 & JFG_B20_BADDY_FLAG_GRAVITY) == 0U)) {
        return;
    }

    ground_y = squadstidyeventlist_step_81();

    if (((squaddie_state->flags_02 & JFG_B20_SQUADDIE_FLAG2_HOVER_BRAKE) != 0U) &&
        (squaddie->vel.y > 0.0f)) {
        squaddie->vel.y -= 1.0f;
        return;
    }

    if (ground_y < squaddie->pos.y) {
        squaddie->vel.y -= 1.0f;
        squaddie_state->flags_00 |= JFG_B20_SQUADDIE_FLAG0_AIRBORNE;
    } else {
        squaddie->vel.y = 0.0f;
        squaddie_state->turn_timer_1E = 0;
        jfgLandSquaddieOnGround(squaddie_state);
    }

    next_y = squaddie->pos.y + squaddie->vel.y;
    if (next_y < ground_y) {
        if ((ground_y - JFG_B20_GROUND_SNAP_MARGIN) < next_y) {
            squaddie->vel.y = 0.0f;
            squaddie_state->turn_timer_1E = 0;
        } else {
            squaddie->vel.y *= gMod003_squadstidyeventlist_data_39;
        }
        squaddie->pos.y = ground_y;
        jfgLandSquaddieOnGround(squaddie_state);
    }
}

void squadstidyeventlist_step_83(void) {
    squadstidyeventlist_step_68();
    squadstidyeventlist_step_70();
    squadstidyeventlist_step_78();
    squadstidyeventlist_step_80();
    squadstidyeventlist_step_75();
}

void squadstidyeventlist_step_84(void) {
    squadstidyeventlist_step_69();
    squadstidyeventlist_step_70();
    squadstidyeventlist_step_78();
    squadstidyeventlist_step_80();
    squadstidyeventlist_step_75();
}

void squadstidyeventlist_step_85(void) {
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();

    squadstidyeventlist_step_68();
    jfgB20SetDesiredSpeed((f32)((u32)squadron_state->max_accel_26 * 5U));
    squadstidyeventlist_step_77();
    squadstidyeventlist_step_80();
    squadstidyeventlist_step_73(0.0f, 1.0f);
    squadstidyeventlist_step_75();
}

void squadstidyeventlist_step_86(void) {
    squadstidyeventlist_step_68();
    squadstidyeventlist_step_71();
    squadstidyeventlist_step_78();
    squadstidyeventlist_step_72(0);
    squadstidyeventlist_step_75();
}

void squadstidyeventlist_step_87(void) {
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();

    squadstidyeventlist_step_69();
    jfgB20SetDesiredSpeed((f32)squadron_state->max_accel_26);
    squadstidyeventlist_step_77();
    squadstidyeventlist_step_72(0);
    squadstidyeventlist_step_73(0.0f, 1.0f);
    squadstidyeventlist_step_75();
}

void squadstidyeventlist_step_88(void) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();

    squadstidyeventlist_step_69();
    squadstidyeventlist_step_71();
    squadstidyeventlist_step_78();
    squadstidyeventlist_step_72(0);

    if (squaddie->vel.y < 0.0f) {
        squaddie->vel.y *= gMod003_squadstidyeventlist_data_40;
    }

    squadstidyeventlist_step_75();
}
