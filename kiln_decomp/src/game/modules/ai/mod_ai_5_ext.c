/* Squaddie removal, death blood/debris bursts, AI point triggers, and yaw-turn smoothing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b17.h"

static s32 aiPointIsMemberInRange(
    const Wave7ModsAiJfgAiObject *ai_point,
    const JfgAiPointState *point_state,
    Wave7ModsAiJfgAiObject *member
) {
    f32 dist_xz = GetRange2D(ai_point->pos.x, ai_point->pos.z, member->pos.x, member->pos.z);
    f32 dy = ai_point->pos.y - member->pos.y;
    f32 max_xz = (f32)((s32)point_state->radius_xz * 8);
    f32 max_y = (f32)((s32)point_state->radius_y * 4);

    if (dy < 0.0f) {
        dy = -dy;
    }
    if ((dist_xz < max_xz) && (dy < max_y)) {
        return squadsPrepareToProcessSquaddie(member) != 0;
    }
    return 0;
}

void RemoveSquaddie(BytePtr squaddie_raw) {
    s32 obj_start = 0;
    s32 obj_end = 0;
    s32 squad_count = 0;
    Wave7ModsAiJfgAiObject **obj_list = jfgAiGetObjList(&obj_start, &obj_end);
    Wave7ModsAiJfgAiObject **squad_list = jfgAiGetSquadronList(&squad_count);
    Wave7ModsAiJfgAiObject *squaddie = jfgAiObjFromBytes(squaddie_raw);
    JfgSquaddieState *squaddie_state = squaddie->state;
    Wave7ModsAiJfgAiObject *owner_obj = squaddie_state->owner_obj;
    s32 i;

    squaddie_state->flags_07 |= JFG_SQUADDIE_FLAG07_REMOVED;

    if (owner_obj != NULL) {
        Wave7ModsAiJfgSquadronStateV2 *owner_squad = owner_obj->state;

        if ((owner_squad->active_level == 1U) && (owner_squad->group_id == owner_squad->count_63)) {
            if (owner_squad->path_idx != JFG_AI_PATH_INDEX_NONE) {
                jfgAiFreePathSlot(owner_squad->path_idx);
            }
            owner_squad->path_idx = JFG_AI_PATH_INDEX_NONE;
        }
    }

    if (squaddie_state->snd_handle != 0) {
        amSndUnlinkHandleXYZ(squaddie_state->snd_handle);
    }

    for (i = obj_start; i < obj_end; i++) {
        Wave7ModsAiJfgAiObject *obj = obj_list[i];

        if (obj->obj_type == JFG_AI_OBJ_TYPE_ACTOR) {
            JfgSquaddieState *actor_state = obj->state;

            if (actor_state->target_obj == squaddie) {
                actor_state->target_obj = NULL;
            }
        }
    }

    for (i = squad_count - 1; i >= 0; i--) {
        Wave7ModsAiJfgAiObject *squad_obj = squad_list[i];
        Wave7ModsAiJfgSquadronStateV2 *squad = squad_obj->state;

        if (squad->leader_obj == squaddie) {
            Wave7ModsAiJfgAiObject *member = squad->member_head;

            squad->leader_obj = NULL;
            squad->behaviour = 0;
            while (member != NULL) {
                JfgSquaddieState *member_state = member->state;

                member = member_state->next_member;
                member_state->flags.bytes.flags_02 &= (u8)~JFG_SQUADDIE_FLAG02_GROUPED;
            }
        }
    }

    objFreeObject(squaddie_raw);
}

OpaquePtr squadstidyeventlist_step_67(OpaquePtr squaddie_raw) {
    Wave7ModsAiJfgAiObject *squaddie = squaddie_raw;
    JfgSquaddieState *squaddie_state = squaddie->state;
    f32 impact_vx = 0.0f;
    f32 impact_vy = 0.0f;
    f32 impact_vz = 0.0f;
    OpaquePtr hit_result;
    s32 blood_alpha;
    f32 vel_scale;
    const JfgBaddyData *baddy_data;
    s32 i;

    hit_result = hitGetInelasticVelocity(
        squaddie->hitbox->vel_data,
        &impact_vx,
        &impact_vy,
        &impact_vz,
        NULL
    );

    if (squaddie_state->no_blood != 0U) {
        return hit_result;
    }

    blood_alpha = (squaddie->blood_color_ptr != NULL)
        ? (s32)(*squaddie->blood_color_ptr * 255.0f)
        : 0xFF;
    vel_scale = gMod003_squadstidyeventlist_data_31;

    for (i = 0; i < JFG_AI_BLOOD_PARTICLE_COUNT; i++) {
        s32 off_x = mathRnd(-JFG_AI_BLOOD_POS_SPREAD, JFG_AI_BLOOD_POS_SPREAD);
        s32 off_y = mathRnd(-JFG_AI_BLOOD_POS_SPREAD, JFG_AI_BLOOD_POS_SPREAD);
        s32 off_z = mathRnd(-JFG_AI_BLOOD_POS_SPREAD, JFG_AI_BLOOD_POS_SPREAD);
        s32 vel_x = mathRnd(-JFG_AI_BLOOD_VEL_SPREAD, JFG_AI_BLOOD_VEL_SPREAD);
        s32 vel_y = mathRnd(0, JFG_AI_BLOOD_VEL_SPREAD);
        s32 vel_z = mathRnd(-JFG_AI_BLOOD_VEL_SPREAD, JFG_AI_BLOOD_VEL_SPREAD);

        bloodSpurtAdd(
            squaddie->pos.x + (f32)off_x,
            squaddie->pos.y + (f32)off_y,
            squaddie->pos.z + (f32)off_z,
            (f32)vel_x * vel_scale,
            (f32)vel_y * vel_scale,
            (f32)vel_z * vel_scale,
            blood_alpha,
            (s32)squaddie->def_40->blood_type,
            1.0f
        );
    }

    baddy_data = jfgAiGetCurrentBaddyData();
    for (i = 0; i < (s32)baddy_data->part_count; i++) {
        const JfgBaddyPartDef *part = &baddy_data->parts[i];
        u16 part_bit = (u16)(1U << (part->bit_idx & 31U));

        if ((squaddie_state->detached_parts_mask & part_bit) == 0U) {
            squaddie_state->detached_parts_mask |= part_bit;

            if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_DEBRIS_MIN) {
                JfgDebrisSetup setup = {0};
                Wave7ModsAiJfgAiObject *debris;

                setup.type_id = 0x89;
                setup.size_flags = 0x14;
                setup.owner_obj = jfgAiGetCurrentSquaddie();
                setup.part_param_04 = part->param_04;
                setup.part_param_05 = part->param_05;
                setup.part_param_02 = part->param_02;

                debris = jfgAiObjFromWordPtr(objSetupObject(jfgAiDebrisSetupAsS16(&setup), 1));
                if (debris != NULL) {
                    debris->vel.x += impact_vx;
                    debris->vel.y += impact_vy;
                    debris->vel.z += impact_vz;
                }
            }
        }

        baddy_data = jfgAiGetCurrentBaddyData();
    }

    return NULL;
}

void squadsKillSquaddie(BytePtr squaddie_raw) {
    Wave7ModsAiJfgAiObject *squaddie = jfgAiObjFromBytes(squaddie_raw);
    const Wave7ModsAiJfgSquadronStateV2 *squad = jfgAiGetCurrentSquadronState();

    if ((squad->active_level == 1U) && (squad->group_id == squad->count_63)) {
        objCreateBonusItem(
            squaddie->pos.x,
            squaddie->pos.y + 10.0f,
            squaddie->pos.z,
            (s32)squad->bonus_item_type
        );
        squad = jfgAiGetCurrentSquadronState();
    }

    if (squad->squad_type == JFG_AI_SQUAD_TYPE_EXPLODE_DEATH) {
        const Wave7ModsAiJfgAiHitboxV3 *hitbox = jfgAiGetCurrentSquaddie()->hitbox;

        explosionStart(
            0x10,
            (s16)(s32)hitbox->prev_pos.x,
            (s16)(s32)hitbox->prev_pos.y,
            (s16)(s32)hitbox->prev_pos.z,
            0x64,
            0
        );
    }

    RemoveSquaddie(squaddie_raw);
}

void AIPointControl(OpaquePtr ai_point_raw, s32 unused_delta) {
    Wave7ModsAiJfgAiObject *ai_point = ai_point_raw;
    const JfgAiPointState *point_state = ai_point->state;
    s32 squad_count = 0;
    Wave7ModsAiJfgAiObject **squad_list = jfgAiGetSquadronList(&squad_count);
    s32 i;

    (void)unused_delta;

    for (i = squad_count - 1; i >= 0; i--) {
        const Wave7ModsAiJfgSquadronStateV2 *squad = squad_list[i]->state;
        Wave7ModsAiJfgAiObject *member;

        if ((point_state->squad_id != JFG_AI_SQUAD_ID_ANY) &&
            (squad->squad_id != point_state->squad_id)) {
            continue;
        }

        switch ((s32)point_state->mode) {
        case JFG_AI_POINT_MODE_PATROL_MISSION:
            for (member = squad->member_head; member != NULL;) {
                const JfgSquaddieState *member_state = member->state;

                if (aiPointIsMemberInRange(ai_point, point_state, member) != 0) {
                    JfgSquaddieState *cur_state = jfgAiGetCurrentSquaddieState();

                    if ((cur_state->flags.word & JFG_SQUADDIE_WORD00_NO_POINT_MOVE) == 0U) {
                        s32 same_target = (cur_state->mission_id == JFG_AI_MISSION_PATROL_POINT) &&
                            (ai_point->pos.x == cur_state->target_pos.x) &&
                            (ai_point->pos.y == cur_state->target_pos.y) &&
                            (ai_point->pos.z == cur_state->target_pos.z);

                        if ((same_target == 0) &&
                            (TryToSetMission(0x0B, (s32)JFG_AI_MISSION_PATROL_POINT, 0U, 0U, 0U) != 0)) {
                            cur_state = jfgAiGetCurrentSquaddieState();
                            cur_state->target_pos = ai_point->pos;
                        }
                    }
                }
                member = member_state->next_member;
            }
            break;

        case JFG_AI_POINT_MODE_MISSION_13:
            for (member = squad->member_head; member != NULL;) {
                const JfgSquaddieState *member_state = member->state;

                if ((aiPointIsMemberInRange(ai_point, point_state, member) != 0) &&
                    (jfgAiGetCurrentSquaddieState()->mission_id != JFG_AI_MISSION_WAYPOINT_ACTION)) {
                    TryToSetMission(
                        2,
                        (s32)JFG_AI_MISSION_WAYPOINT_ACTION,
                        point_state->mission_arg0,
                        point_state->mission_arg1,
                        point_state->mission_arg2
                    );
                }
                member = member_state->next_member;
            }
            break;

        case JFG_AI_POINT_MODE_REMOVE:
            for (member = squad->member_head; member != NULL;) {
                const JfgSquaddieState *member_state = member->state;

                if (aiPointIsMemberInRange(ai_point, point_state, member) != 0) {
                    RemoveSquaddie(jfgAiObjToBytes(member));
                }
                member = member_state->next_member;
            }
            break;

        default:
            break;
        }
    }
}

void squadstidyeventlist_step_68(void) {
    Wave7ModsAiJfgAiObject *squaddie = jfgAiGetCurrentSquaddie();
    s16 yaw_diff = (s16)mathDiffAngle((s32)squaddie->rot_x, (s32)jfgAiGetTargetYaw());

    if (yaw_diff < -JFG_AI_TURN_STEP_MAX) {
        yaw_diff = -JFG_AI_TURN_STEP_MAX;
    } else if (yaw_diff >= (JFG_AI_TURN_STEP_MAX + 1)) {
        yaw_diff = JFG_AI_TURN_STEP_MAX;
    }

    squaddie = jfgAiGetCurrentSquaddie();
    squaddie->rot_x = (s16)(squaddie->rot_x + yaw_diff);
}

void squadstidyeventlist_step_69(void) {
    Wave7ModsAiJfgAiObject *squaddie = jfgAiGetCurrentSquaddie();
    s16 yaw_diff = (s16)mathDiffAngle((s32)squaddie->rot_x, (s32)jfgAiGetTargetYaw());
    s16 turn_accel = (s16)jfgAiGetCurrentBaddyData()->turn_accel;
    const JfgAiAnimData *anim_data = jfgAiGetAnimData(squaddie);
    s16 decel_dist = 0;
    s16 ramp_vel = 0;
    JfgSquaddieState *squaddie_state;
    s16 cur_vel;
    s32 can_snap;

    if (((anim_data->flags & JFG_AI_ANIM_FLAG_ROT_LOCKED) != 0U) &&
        (jfgAiGetCurrentSpeed() == 0.0f)) {
        jfgAiGetCurrentSquaddieState()->turn_vel = 0;
        jfgAiSetTargetYaw(jfgAiGetCurrentSquaddie()->rot_x);
        return;
    }

    if (yaw_diff >= 0) {
        do {
            ramp_vel = (s16)(ramp_vel + turn_accel);
            decel_dist = (s16)(decel_dist + ramp_vel);
        } while (((s32)decel_dist + (s32)ramp_vel) < (s32)yaw_diff);
    } else {
        do {
            ramp_vel = (s16)(ramp_vel - turn_accel);
            decel_dist = (s16)(decel_dist + ramp_vel);
        } while ((s32)yaw_diff < ((s32)decel_dist + (s32)ramp_vel));
    }

    squaddie_state = jfgAiGetCurrentSquaddieState();
    cur_vel = squaddie_state->turn_vel;
    can_snap = ((s32)yaw_diff <= (s32)turn_accel) &&
               ((s32)yaw_diff >= -(s32)turn_accel) &&
               ((s32)cur_vel <= (s32)turn_accel) &&
               ((s32)cur_vel >= -(s32)turn_accel) &&
               (((yaw_diff >= 0) && (cur_vel >= 0)) || ((yaw_diff <= 0) && (cur_vel <= 0)));

    if (can_snap != 0) {
        squaddie_state->turn_vel = (s16)(jfgAiGetTargetYaw() - jfgAiGetCurrentSquaddie()->rot_x);
    } else {
        s16 target_vel = (s16)(ramp_vel - turn_accel);
        s32 accel_up = (s32)cur_vel + (s32)turn_accel;
        s32 accel_down = (s32)cur_vel - (s32)turn_accel;

        if ((s32)target_vel >= accel_up) {
            squaddie_state->turn_vel = (s16)accel_up;
        } else if (accel_down < (s32)ramp_vel) {
            squaddie_state->turn_vel = target_vel;
        } else {
            squaddie_state->turn_vel = (s16)accel_down;
        }
    }

    squaddie_state = jfgAiGetCurrentSquaddieState();
    cur_vel = squaddie_state->turn_vel;
    if (cur_vel == 0) {
        if ((s32)turn_accel < (s32)yaw_diff) {
            squaddie_state->turn_vel = turn_accel;
            cur_vel = jfgAiGetCurrentSquaddieState()->turn_vel;
        } else if ((s32)yaw_diff < -(s32)turn_accel) {
            squaddie_state->turn_vel = (s16)-turn_accel;
            cur_vel = jfgAiGetCurrentSquaddieState()->turn_vel;
        }
    }

    squaddie = jfgAiGetCurrentSquaddie();
    squaddie->rot_x = (s16)(squaddie->rot_x + cur_vel);
}
