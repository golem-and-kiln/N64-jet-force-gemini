/* Squadron AI controller update: state transitions, formation facing, offset interpolation, and member target/retreat checks. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b24.h"

static void jfgUpdatePatrolBoundaryState(const JfgB24SquadObj *squadron, JfgB24SquadronState *squad_state) {
    if ((squad_state->flags_1A >> JFG_B24_SQUAD_MODE_SHIFT) != JFG_B24_SQUAD_MODE_PATROL_BOUNDS) {
        squad_state->status_30 = JFG_B24_SQUAD_STATUS_OUT_OF_BOUNDS;
        return;
    }

    JfgB24SquadObj *target_obj = jfgB24TargetObj();
    f32 check_x = squadron->pos.x + (f32)(squad_state->anchor_x_15 * JFG_B24_BOUNDARY_COORD_SCALE);
    f32 check_z = squadron->pos.z + (f32)(squad_state->anchor_z_17 * JFG_B24_BOUNDARY_COORD_SCALE);
    f32 dist_sq = GetRangeSquared2D(target_obj->pos.x, target_obj->pos.z, check_x, check_z);

    squad_state = jfgB24SquadronState();
    f32 max_xz = (f32)(squad_state->radius_xz_18 * JFG_B24_BOUNDARY_COORD_SCALE);
    f32 max_y = (f32)(squad_state->radius_y_19 * JFG_B24_BOUNDARY_COORD_SCALE);
    f32 center_y = squadron->pos.y + (f32)(squad_state->anchor_y_16 * JFG_B24_BOUNDARY_COORD_SCALE);
    f32 target_y = jfgB24TargetObj()->pos.y;

    if (((max_xz * max_xz) < dist_sq) || (target_y < (center_y - max_y)) || ((center_y + max_y) < target_y)) {
        squad_state->status_30 = JFG_B24_SQUAD_STATUS_OUT_OF_BOUNDS;
    }
}

static s32 jfgUpdateSquadSpawnState(JfgB24SquadronState *squad_state) {
    squad_state->timer_3E--;
    squad_state = jfgB24SquadronState();

    if (squad_state->timer_3E >= 0) {
        return ((squad_state->flags_1A >> JFG_B24_SQUAD_MODE_SHIFT) == JFG_B24_SQUAD_MODE_SPAWN_CONTINUE);
    }

    if ((s32)squad_state->spawned_count_63 < (s32)squad_state->member_count_01) {
        squadstidyeventlist_step_103();
        squad_state = jfgB24SquadronState();
        squad_state->timer_3E = (s16)(squad_state->spawn_delay_1E * 2);
        return ((squad_state->flags_1A >> JFG_B24_SQUAD_MODE_SHIFT) == JFG_B24_SQUAD_MODE_SPAWN_CONTINUE);
    }

    if (squad_state->squad_count_00 == 0U) {
        squadstidyeventlist_step_66(squad_state, 0);
    } else if ((squad_state->flags_28 & JFG_B24_SQUAD_FLAG_CALL_STEP99) != 0U) {
        squadstidyeventlist_step_99(objGetPlayerNo(0));
    } else if ((squad_state->flags_1A >> JFG_B24_SQUAD_MODE_SHIFT) == JFG_B24_SQUAD_MODE_ALT_STANDBY) {
        squad_state->status_30 = JFG_B24_SQUAD_STATUS_STANDBY;
    } else {
        squad_state->status_30 = JFG_B24_SQUAD_STATUS_ACTIVE;
    }

    return 1;
}

static JfgB24SquadObj *jfgFindFirstAliveMember(JfgB24SquadronState *squad_state) {
    JfgB24SquadObj *head_member = squad_state->leader_obj_58;
    JfgB24SquadObj *member = head_member;

    while (member != NULL) {
        JfgB24SquaddieState *member_state = member->state_68;
        if (member_state->header.half.health_02 >= 0) {
            return head_member;
        }
        member = member_state->next_member_28;
    }

    squad_state->status_30 = JFG_B24_SQUAD_STATUS_RESPAWN_WAIT;
    squad_state->timer_2E = JFG_B24_SQUAD_RESPAWN_TICKS;
    return NULL;
}

static void jfgUpdateSquadronFacing(JfgB24SquadObj *squadron, const JfgB24SquadronState *squad_state, u8 behaviour) {
    JfgB24SquadObj *target_obj;

    switch ((s32)behaviour) {
    case 1:
        if (squad_state->lock_rot_54 != NULL) {
            squadron->rot_x = *squad_state->lock_rot_54;
        }
        break;
    case 2:
    case 12:
    case 19:
        squadron->rot_x = (s16)Arctanf(
            squad_state->offset_pos_48.x - (f32)squad_state->anchor_pos_40.x,
            squad_state->offset_pos_48.z - (f32)squad_state->anchor_pos_40.z
        );
        break;
    case 3:
    case 8:
        squadron->rot_x = (s16)Arctanf(-squadron->vel.x, -squadron->vel.z);
        break;
    case 5:
        if ((squad_state->flags_28 & JFG_B24_SQUAD_FLAG_NO_TARGET_FACE) != 0U) {
            break;
        }
        /* fall through */
    case 4:
    case 7:
    case 9:
    case 24:
    case 28:
        target_obj = jfgB24TargetObj();
        squadron->rot_x = (s16)Arctanf(
            squad_state->offset_pos_48.x - target_obj->pos.x,
            squad_state->offset_pos_48.z - target_obj->pos.z
        );
        break;
    default:
        break;
    }
}

static void jfgUpdateSquadronOffsetPos(const JfgB24SquadObj *squadron, JfgB24SquadronState *squad_state, u8 behaviour) {
    switch ((s32)behaviour) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
        squad_state->offset_pos_48.x = (f32)squad_state->anchor_pos_40.x;
        squad_state->offset_pos_48.y = (f32)squad_state->anchor_pos_40.y;
        squad_state->offset_pos_48.z = (f32)squad_state->anchor_pos_40.z;
        break;
    case 2:
    case 12:
    case 19: {
        JfgB24SquadObj *leader = squad_state->leader_obj_58;
        JfgB24SquaddieState *leader_state = leader->state_68;

        if ((leader_state->header.flags_word_00 & JFG_B24_SQUADDIE_FLAG_SNAP_LERP) != 0U) {
            squad_state->lerp_t_6C = 1.0f;
        }

        if ((squad_state->start_pos_66.x == 0) && (squad_state->start_pos_66.z == 0)) {
            squad_state->offset_pos_48.x = (f32)squad_state->anchor_pos_40.x;
            squad_state->offset_pos_48.y = (f32)squad_state->anchor_pos_40.y;
            squad_state->offset_pos_48.z = (f32)squad_state->anchor_pos_40.z;
        } else {
            f32 t = squad_state->lerp_t_6C;

            squad_state->offset_pos_48.x =
                (f32)squad_state->start_pos_66.x + ((f32)(squad_state->anchor_pos_40.x - squad_state->start_pos_66.x) * t);
            squad_state->offset_pos_48.y =
                (f32)squad_state->start_pos_66.y + ((f32)(squad_state->anchor_pos_40.y - squad_state->start_pos_66.y) * t);
            squad_state->offset_pos_48.z =
                (f32)squad_state->start_pos_66.z + ((f32)(squad_state->anchor_pos_40.z - squad_state->start_pos_66.z) * t);
        }

        squad_state->lerp_t_6C += squad_state->lerp_step_70;
        if (squad_state->lerp_t_6C >= 1.0f) {
            squad_state->lerp_t_6C = 1.0f;
            squad_state->lerp_step_70 = 0.0f;
        }
        break;
    }
    case 3:
        squad_state->offset_pos_48.x += squadron->vel.x;
        squad_state->offset_pos_48.y += squadron->vel.y;
        squad_state->offset_pos_48.z += squadron->vel.z;
        break;
    case 28: {
        const JfgB24PatrolNode *node = &jfgB24PatrolNodes()[squad_state->patrol_node_pair_3C & 0xFF];

        squad_state->offset_pos_48.x = node->pos.x;
        squad_state->offset_pos_48.y = node->pos.y;
        squad_state->offset_pos_48.z = node->pos.z;
        break;
    }
    default:
        break;
    }
}

static void jfgApplyArcHeightOffset(JfgB24SquadronState *squad_state) {
    f32 total_dist = GetRange2D(
        (f32)squad_state->start_pos_66.x,
        (f32)squad_state->start_pos_66.z,
        (f32)squad_state->anchor_pos_40.x,
        (f32)squad_state->anchor_pos_40.z
    );

    squad_state = jfgB24SquadronState();
    f32 cur_dist = GetRange2D(
        (f32)squad_state->start_pos_66.x,
        (f32)squad_state->start_pos_66.z,
        squad_state->offset_pos_48.x,
        squad_state->offset_pos_48.z
    );

    if ((total_dist >= JFG_B24_ARC_MIN_DIST) && (total_dist >= cur_dist)) {
        f32 t = cur_dist / total_dist;
        f32 sin_half = Sinf((u32)(s32)(t * JFG_B24_ARC_HALF_TURN_SCALE));
        f32 sin_three_halves = Sinf((u32)(s32)(t * JFG_B24_ARC_THREE_HALF_TURN_SCALE));

        squad_state = jfgB24SquadronState();
        squad_state->offset_pos_48.y = (f32)(
            (f64)squad_state->offset_pos_48.y +
            (((f64)sin_three_halves + ((f64)sin_half * JFG_B24_ARC_HALF_WEIGHT)) * JFG_B24_ARC_HEIGHT_SCALE)
        );
    }
}

static void jfgCheckTribalRetreat(JfgB24SquadronState *squad_state) {
    JfgB24SquadObj *member = squad_state->leader_obj_58;
    s16 min_health = squad_state->tribal_health_threshold_2A;

    while (member != NULL) {
        JfgB24SquaddieState *member_state = member->state_68;
        JfgB24SquadObj *attached_obj;

        if (member_state->health_A6 < min_health) {
            squad_state->status_30 = JFG_B24_SQUAD_STATUS_RETREAT;
            return;
        }

        attached_obj = member_state->attached_obj_64;
        if ((attached_obj != NULL) &&
            ((attached_obj->type_48 != JFG_B24_ATTACH_TYPE_PLAYER) ||
             (squad_state->mission_type_91 == JFG_B24_MISSION_TYPE_ONE) ||
             (squad_state->mission_type_91 == JFG_B24_MISSION_TYPE_THREE))) {
            squad_state->status_30 = JFG_B24_SQUAD_STATUS_RETREAT;
            return;
        }

        member = member_state->next_member_28;
    }
}

void SquadronControl(OpaquePtr squadron_raw, s32 delta_time) {
    JfgB24SquadObj *squadron = squadron_raw;
    JfgB24SquadronState *squad_state;
    JfgB24SquadObj *head_member;
    u8 status;
    u8 behaviour;
    JfgB24BehaviourFn behaviour_fn;

    squadstidyeventlist_step_58(squadron_raw);
    squad_state = jfgB24SquadronState();
    jfgB24SetFrameTimeScale((f32)delta_time);
    iDeltaTime = delta_time;

    if (squad_state->baddy_type_2C == JFG_B24_SQUAD_TYPE_GALAXIAN_BATS) {
        GalaxianBatsSoundsHandler(squad_state);
    } else {
        squadstidyeventlist_step_100();
    }

    squad_state = jfgB24SquadronState();
    if ((squad_state->flags_1A >> JFG_B24_SQUAD_MODE_SHIFT) == JFG_B24_SQUAD_MODE_DISABLED) {
        return;
    }

    status = squad_state->status_30;
    if (status == JFG_B24_SQUAD_STATUS_LOCKED) {
        return;
    }

    if (status == JFG_B24_SQUAD_STATUS_RESPAWN_WAIT) {
        squad_state->timer_2E--;
        squad_state = jfgB24SquadronState();
        if (squad_state->timer_2E == 0) {
            squad_state->status_30 = JFG_B24_SQUAD_STATUS_IDLE;
            squad_state->spawned_count_63 = 0U;
        }
    }

    if (squad_state->active_33 != 0U) {
        squad_state->flags_34 = (u8)((squad_state->active_33 << 2) | (squad_state->flags_34 & 0x03U));
    }

    status = squad_state->status_30;
    if (status == JFG_B24_SQUAD_STATUS_CHECK_BOUNDS) {
        jfgUpdatePatrolBoundaryState(squadron, squad_state);
        squad_state = jfgB24SquadronState();
        status = squad_state->status_30;
    }

    if (status == JFG_B24_SQUAD_STATUS_OUT_OF_BOUNDS) {
        squad_state->timer_2E--;
        squad_state = jfgB24SquadronState();
        if (squad_state->timer_2E <= 0) {
            squad_state->status_30 = JFG_B24_SQUAD_STATUS_IDLE;
            squad_state->spawned_count_63 = 0U;
        }
        return;
    }

    if (((status == JFG_B24_SQUAD_STATUS_IDLE) || (status == JFG_B24_SQUAD_STATUS_STANDBY)) &&
        ((squadstidyeventlist_step_104(jfgB24LeaderObj(), 1) & JFG_B24_EVENT_SENSE_MASK_ABORT) != 0)) {
        return;
    }

    squad_state = jfgB24SquadronState();
    if ((squad_state->status_30 == JFG_B24_SQUAD_STATUS_SPAWNING) && (jfgUpdateSquadSpawnState(squad_state) == 0)) {
        return;
    }

    squad_state = jfgB24SquadronState();
    if (squad_state->active_33 == JFG_B24_SQUAD_ACTIVE_RESET_TIMER) {
        squad_state->timer_2E--;
        squad_state = jfgB24SquadronState();
        if (squad_state->timer_2E == 0) {
            squad_state->active_33 = 0U;
        }
    }

    head_member = jfgFindFirstAliveMember(squad_state);
    if (head_member == NULL) {
        return;
    }

    GetBaddyData(head_member);
    GetFormationInfo(
        squadron_raw,
        jfgB24FormationShapePtr(),
        jfgB24FormationSpacingPtr(),
        jfgB24SquadsBehaviourBytePtr()
    );

    behaviour = (u8)squadsBehaviour;
    behaviour_fn = jfgB24Data12()->behaviour_handlers[behaviour];
    if (behaviour_fn != NULL) {
        behaviour_fn();
    }

    if (*jfgB24FormationShapePtr() == JFG_B24_FORMATION_FOLLOW_TARGET) {
        JfgB24SquadObj *target_obj = jfgB24TargetObj();
        JfgB24SquadCtrlData *ctrl_data = jfgB24SquadCtrlData();
        JfgB24SquadronState *cur_squad = jfgB24SquadronState();

        cur_squad->anchor_pos_40.x = (s16)(s32)target_obj->pos.x;
        cur_squad->anchor_pos_40.y = (s16)(s32)(target_obj->pos.y + (f32)ctrl_data->height_offset_24);
        cur_squad->anchor_pos_40.z = (s16)(s32)target_obj->pos.z;
    }

    behaviour = (u8)squadsBehaviour;
    squad_state = jfgB24SquadronState();
    if ((u32)(behaviour - 1U) < JFG_B24_SQUAD_BEHAVIOUR_MAX) {
        jfgUpdateSquadronFacing(squadron, squad_state, behaviour);
        behaviour = (u8)squadsBehaviour;
        squad_state = jfgB24SquadronState();
        if ((u32)(behaviour - 1U) < JFG_B24_SQUAD_BEHAVIOUR_MAX) {
            jfgUpdateSquadronOffsetPos(squadron, squad_state, behaviour);
        }
    }

    squad_state = jfgB24SquadronState();
    if ((squad_state->flags_28 & JFG_B24_SQUAD_FLAG_ARC_MOTION) != 0U) {
        jfgApplyArcHeightOffset(squad_state);
    }

    squad_state = jfgB24SquadronState();
    if (squad_state->leader_obj_58 == NULL) {
        return;
    }

    status = squad_state->status_30;
    if ((status == JFG_B24_SQUAD_STATUS_ENGAGING_A) || (status == JFG_B24_SQUAD_STATUS_RETREAT)) {
        JfgB24SquadObj *member = squad_state->leader_obj_58;

        jfgB24SetCurrentMemberObj(member);
        while (member != NULL) {
            JfgB24SquaddieState *member_state = member->state_68;

            jfgB24SetCurrentSquaddieState(member_state);
            squadstidyeventlist_step_57(member);
            member_state = jfgB24CurrentSquaddieState();
            if (member_state->attached_obj_64 != NULL) {
                break;
            }
            member = member_state->next_member_28;
            jfgB24SetCurrentMemberObj(member);
        }

        squad_state = jfgB24SquadronState();
        if (member == NULL) {
            squad_state->status_30 = JFG_B24_SQUAD_STATUS_ACTIVE;
            if (squad_state->mission_type_91 != JFG_B24_MISSION_TYPE_THREE) {
                JfgB24SquaddieState *last_state = jfgB24CurrentSquaddieState();
                last_state->flags_05 &= (u8)~JFG_B24_SQUADDIE_FLAG05_ACTIVE;
            }
            return;
        }

        status = squad_state->status_30;
    }

    if (status == JFG_B24_SQUAD_STATUS_ACTIVE) {
        JfgB24SquadObj *los_member = squad_state->leader_obj_58;

        jfgB24SetCurrentMemberObj(los_member);
        while (los_member != NULL) {
            JfgB24SquaddieState *los_state = los_member->state_68;

            jfgB24SetCurrentSquaddieState(los_state);
            CheckLineOfSight(los_member);
            los_state = jfgB24CurrentSquaddieState();
            los_member = los_state->next_member_28;
            jfgB24SetCurrentMemberObj(los_member);
        }
        squad_state = jfgB24SquadronState();
    }

    if (squad_state->status_30 == JFG_B24_SQUAD_STATUS_RETREAT) {
        return;
    }

    if ((squad_state->baddy_type_2C == JFG_B24_SQUAD_TYPE_SPIDER) &&
        (squadsIsFoodAvailable(squad_state->food_id_7A) == 0)) {
        squad_state = jfgB24SquadronState();
        squad_state->status_30 = JFG_B24_SQUAD_STATUS_RETREAT;
    }

    squad_state = jfgB24SquadronState();
    if ((((f32)squad_state->squad_count_00 / (f32)squad_state->member_count_01) * JFG_B24_PERCENT_SCALE) <
        (f32)(JFG_B24_PERCENT_BASE - (s32)squad_state->retreat_pct_0D)) {
        squad_state->status_30 = JFG_B24_SQUAD_STATUS_RETREAT;
        squad_state->flags_28 |= JFG_B24_SQUAD_FLAG_RETREAT_LOW_HP;
    }

    if (squadsIsTribal((s32)squad_state->baddy_type_2C) != 0) {
        jfgCheckTribalRetreat(jfgB24SquadronState());
    }
}
