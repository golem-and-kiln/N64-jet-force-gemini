/* Tail execution of squaddie AI control: hit-part matching, death/impact handling, steering, animation, and post-move tilt. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b28.h"

static void jfgSquaddieMatchHitPart(JfgB28SquaddieObj *actor_obj, JfgSquaddieControlState *st) {
    s32 part_idx = jfgB28GetPartLoopIndex(st);
    s32 part_count = jfgB28GetPartCount(st);
    u8 target_part_id = actor_obj->hitbox->part_id_31;
    const JfgB28BaddyData *baddy_data = jfgB28GetBaddyDataCursor(st);

    while (part_idx < part_count) {
        if (target_part_id == baddy_data->parts_40[part_idx].part_id_01) {
            gMod003_squadstidyeventlist_bss_12 = part_idx;
            gMod003_squadstidyeventlist_bss_13 = 1;
            break;
        }
        part_idx++;
    }

    jfgB28SetFlowStep(st, JFG_B28_FLOW_RETURN_TO_PART66);
}

static void jfgSquaddieUpdateLaunchDeath(JfgB28SquaddieObj *actor_obj) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    f32 damp = gMod003_squadstidyeventlist_data_50;
    f32 probe_radius;
    JfgB28TrackHit hit_info;

    squaddie->vel.x *= damp;
    squaddie->vel.y -= 1.0f;
    squaddie->vel.z *= damp;
    squaddie->rot_x = (s16)(squaddie->rot_x + state->spin_vel_x_44);
    squaddie->rot_y = (s16)(squaddie->rot_y + state->spin_vel_y_46);
    squaddie->rot_z = (s16)(squaddie->rot_z + state->spin_vel_z_48);
    squaddie->runtime_flags_84 |= 2;
    squadstidyeventlist_step_96(squaddie);

    probe_radius = actor_obj->def_40->sub_50->radius_0C;
    trackMakePolylist(
        1.0f,
        &state->prev_pos_2C,
        &squaddie->pos,
        &probe_radius,
        (s32)JFG_B28_DEATH_POLY_EXCLUDE_MASK,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (trackGetIntersect(
            jfgB28ObjToWord(actor_obj),
            &state->prev_pos_2C,
            &squaddie->pos,
            probe_radius,
            (u16)actor_obj->def_40->sub_50->poly_mask_10,
            &hit_info
        ) != 0) {
        JfgB28BlastObjSetup setup;
        JfgB28SquaddieObj *blast_obj;

        setup.type_id = (gMod003_squadstidyeventlist_data_51 < hit_info.normal.y)
            ? JFG_B28_BLAST_NORMAL_OBJ_HIGH
            : JFG_B28_BLAST_NORMAL_OBJ_LOW;
        setup.size_flags = 0x0E;
        setup.flags_03 = 0;
        setup.pos_x = (s16)(s32)squaddie->pos.x;
        setup.pos_y = (s16)(s32)squaddie->pos.y;
        setup.pos_z = (s16)(s32)squaddie->pos.z;
        setup.param_0A = 0x0F;
        setup.param_0B = (s8)-128;
        setup.param_0C = 0;

        blast_obj = jfgB28ObjFromWordPtr(objSetupObject(jfgB28BlastSetupAsS16(&setup), 1));
        if (blast_obj != NULL) {
            blast_obj->link_3C = 0;
        }

        /* TODO: game_api.h types explosionAddBlast arg 6 (blast_type) as f32; binary passes s32 100 in 0x18($sp). */
        explosionAddBlast(
            actor_obj->pos.x,
            actor_obj->pos.y,
            actor_obj->pos.z,
            60.0f,
            80.0f,
            0.5f,
            100.0f,
            0
        );
        squadsKillSquaddie(jfgB28ObjToBytes(squaddie));
        jfgB28PlaySfxXYZ(
            JFG_B28_DEATH_BLAST_SFX_ID,
            squaddie->pos.x,
            squaddie->pos.y,
            squaddie->pos.z,
            4U,
            NULL
        );
    }
}

static void jfgSquaddieUpdateDissolveDeath(void) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();

    if ((state->health_A6 <= 0) &&
        (state->dissolve_timer_55 == 0U) &&
        (jfgB28GetAnimData(squaddie)->anim_kind_02 == JFG_B28_DISSOLVE_ANIM_ID)) {
        state->dissolve_timer_55 = 1U;
    }

    if (state->dissolve_timer_55 != 0U) {
        s32 step = iDeltaTime * 2;

        if ((0xFF - step) < (s32)state->dissolve_timer_55) {
            squadsKillSquaddie(jfgB28ObjToBytes(squaddie));
        } else {
            state->dissolve_timer_55 = (u8)((s32)state->dissolve_timer_55 + step);
        }
    }

    if ((((squad_state->hit_flags_34 & 3U) != 0U) ||
         ((state->flags_00.word & JFG_B28_FLAG00_KNOCKDOWN) != 0U)) &&
        ((state->flags_00.word & JFG_B28_FLAG00_NO_DISSOLVE_MOVE) == 0U)) {
        squadstidyeventlist_step_96(squaddie);
    }
}

static void jfgSquaddieUpdateDeath(JfgB28SquaddieObj *actor_obj) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();

    TryToUpdateAnim(0x0CU, 1.0f);

    switch ((s32)baddy_data->death_mode_2A) {
    case JFG_B28_DEATH_MODE_KILL:
        squadsKillSquaddie(jfgB28ObjToBytes(squaddie));
        break;

    case JFG_B28_DEATH_MODE_LAUNCH:
        jfgSquaddieUpdateLaunchDeath(actor_obj);
        break;

    case JFG_B28_DEATH_MODE_DISSOLVE:
        jfgSquaddieUpdateDissolveDeath();
        break;

    case JFG_B28_DEATH_MODE_ELECTROCUTE:
        if ((s32)state->electro_timer_52 < iDeltaTime) {
            squaddie->hitbox->health_06 = JFG_B28_ELECTROCUTE_KILL_HP;
            explosionStart(
                2,
                (s16)(s32)squaddie->pos.x,
                (s16)(s32)squaddie->pos.y,
                (s16)(s32)squaddie->pos.z,
                100,
                0
            );
        } else {
            state->electro_timer_52 = (u8)((s32)state->electro_timer_52 - iDeltaTime);
        }
        break;

    default:
        break;
    }

    squadstidyeventlist_step_98();
}

static s32 jfgSquaddieShouldIdleExit(void) {
    JfgB28SquadronState *squad_state = jfgB28SquadronState();

    if (squad_state->status_30 == JFG_B28_SQUAD_STATUS_STOP) {
        return 1;
    }

    if (squad_state->max_range_92 != 0U) {
        JfgB28SquaddieObj *closest_player = jfgB28ClosestPlayerObj();
        JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
        f32 dist = GetRange2D(
            closest_player->pos.x,
            closest_player->pos.z,
            squaddie->pos.x,
            squaddie->pos.z
        );

        if ((f32)squad_state->max_range_92 < dist) {
            return 1;
        }
    }

    return 0;
}

static void jfgSquaddieComputeGoalAndHeading(void) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();
    OpaquePtr squadron_obj = jfgB28SquadronObj();
    JfgB28SquaddieObj *target_obj;
    s16 desired_yaw;

    if (squad_state->behaviour_33 == JFG_B28_SQUAD_BEHAVIOUR_HOLD) {
        jfgB28SetGoalPos(squaddie->pos.x, squaddie->pos.y, squaddie->pos.z);
    } else {
        u8 mission_id = state->mission_id_1A;
        JfgB28MissionMoveFn mission_fn = NULL;

        if (mission_id != 0U) {
            mission_fn = jfgB28SquadData12()->mission_move_handlers[mission_id];
        }

        if (mission_fn != NULL) {
            mission_fn(squaddie, jfgB28GoalPosXPtr(), jfgB28GoalPosYPtr(), jfgB28GoalPosZPtr());
            jfgB28GetFormationInfo(squadron_obj);
        } else {
            squadsGetFormationPosition(
                squadron_obj,
                (s32)state->formation_slot_15,
                jfgB28GoalPosXPtr(),
                jfgB28GoalPosYPtr(),
                jfgB28GoalPosZPtr()
            );
        }
    }

    state->flags_00.bytes.b3 &= 0xFBU;
    if (squad_state->mode_32 == JFG_B28_SQUAD_MODE_REGION_LOCK) {
        JfgB28SquaddieObj *lock_target = jfgB28TargetObj();

        if (jfgB28IsPointInRegionIdx(
                lock_target->pos.x,
                lock_target->pos.z,
                (s32)squad_state->region_idx_7A
            ) == 0) {
            jfgB28SetGoalPos(squaddie->pos.x, squaddie->pos.y, squaddie->pos.z);
            state->flags_00.bytes.b3 |= 0x04U;
        }
    }

    gMod003_squadstidyeventlist_bss_24 = GetRangeSquared2D(
        jfgB28GetGoalPosX(),
        jfgB28GetGoalPosZ(),
        squaddie->pos.x,
        squaddie->pos.z
    );

    if ((gMod003_squadstidyeventlist_bss_24 >= JFG_B28_GOAL_RANGE_SQ_MIN) ||
        ((state->flags_04.word & JFG_B28_FLAG04_FACE_GOAL) != 0U)) {
        desired_yaw = (s16)(Arctanf(
            jfgB28GetGoalPosX() - squaddie->pos.x,
            jfgB28GetGoalPosZ() - squaddie->pos.z
        ) - 0x8000);
    } else {
        desired_yaw = squaddie->rot_x;
    }

    jfgB28SetDesiredYaw(desired_yaw);
    jfgB28SetTargetYaw(desired_yaw);

    target_obj = jfgB28TargetObj();
    if (target_obj != NULL) {
        gMod003_squadstidyeventlist_bss_25 = GetRange2D(
            target_obj->pos.x,
            target_obj->pos.z,
            squaddie->pos.x,
            squaddie->pos.z
        );
    } else {
        gMod003_squadstidyeventlist_bss_25 = 0.0f;
    }
}

static void jfgSquaddieUpdateSteering(void) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();

    if (state->mission_id_1A == JFG_B28_MISSION_FIXED_YAW) {
        s16 fixed_yaw = (s16)(state->mission_yaw_1C - 0x8000);

        jfgB28SetTargetYaw(fixed_yaw);
        squaddie->rot_x = fixed_yaw;
        return;
    }

    state->flags_04.bytes.b6 &= 0xBFU;
    jfgB28SetTargetYaw(squadstidyeventlist_step_79(
        gMod003_squadstidyeventlist_bss_24 * gMod003_squadstidyeventlist_data_52,
        jfgB28GetGoalPosX(),
        jfgB28F32Bits(jfgB28GetGoalPosZ())
    ));

    if ((state->flags_04.word & JFG_B28_FLAG04_SKIP_STEER) == 0U) {
        s16 aim_yaw = jfgB28GetTargetYaw();
        s32 use_target_aim = 0;

        if ((squad_state->status_30 == JFG_B28_SQUAD_STATUS_ALERT) &&
            (CheckLineOfSight(squaddie) != 0)) {
            use_target_aim = 1;
        } else if ((squad_state->mode_32 == JFG_B28_SQUAD_MODE_TRACK_LOS) &&
                   ((state->flags_00.word & JFG_B28_FLAG00_SIGHT_ENGAGE) == 0U)) {
            use_target_aim = 1;
        } else if ((state->flags_08.bytes.mode_0A >= 5U) && (state->flags_08.bytes.mode_0A < 8U)) {
            use_target_aim = 1;
        }

        if (use_target_aim != 0) {
            squadstidyeventlist_step_91(
                squaddie,
                state->target_obj_64,
                &aim_yaw,
                NULL,
                NULL,
                NULL,
                NULL,
                NULL
            );
        }

        state->turn_target_10 = (s16)mathDiffAngle(squaddie->rot_x, aim_yaw);
    }
}

static void jfgSquaddieRunControlDispatch(s16 baddy_type_idx) {
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();
    u32 flags_00 = state->flags_00.word;

    if ((flags_00 & JFG_B28_FLAG00_AIR_STOP) != 0U) {
        squadstidyeventlist_step_69();
        squadstidyeventlist_step_82();
        return;
    }

    if ((flags_00 & JFG_B28_FLAG00_KNOCKDOWN) != 0U) {
        if (((baddy_data->flags_24 & JFG_B28_BADDY_FLAG24_KEEP_ALIVE) == 0U) ||
            (state->health_A6 <= 0)) {
            squadstidyeventlist_step_82();
            return;
        }
    }

    if ((flags_00 & JFG_B28_FLAG00_STUCK_ACTIVE) != 0U) {
        squadstidyeventlist_step_82();
        return;
    }

    switch ((s32)baddy_data->control_mode_2B) {
    case 0:
        squadstidyeventlist_step_83();
        break;
    case 1:
        squadstidyeventlist_step_89();
        break;
    case 4:
        squadstidyeventlist_step_84();
        break;
    case 5:
        squadstidyeventlist_step_86();
        break;
    case 6:
        switch ((s32)baddy_type_idx) {
        case JFG_B28_BADDY_TYPE_50:
            squadstidyeventlist_step_85();
            break;
        case JFG_B28_BADDY_TYPE_23:
            squadstidyeventlist_step_90();
            break;
        case JFG_B28_BADDY_TYPE_38:
            squadstidyeventlist_step_88();
            break;
        case JFG_B28_BADDY_TYPE_53:
            squadstidyeventlist_step_87();
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

static void jfgSquaddieTryTriggerTurnAnim(s16 aim_diff) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();
    s32 should_turn = 0;

    if (((squad_state->flags_28 & JFG_B28_SQUAD_FLAG28_NO_TURN) != 0U) ||
        (state->target_obj_64 == NULL) ||
        ((state->flags_04.parts.low_half_04 & 1U) == 0U)) {
        return;
    }

    if (squad_state->mode_32 != JFG_B28_SQUAD_MODE_TRACK_LOS) {
        if ((baddy_data->flags_24 & JFG_B28_BADDY_FLAG24_TURN_FLAGS) != 0U) {
            u32 w4 = state->flags_04.word;

            if ((((w4 & JFG_B28_FLAG04_TURN_BIT2) != 0U) &&
                 ((w4 & JFG_B28_FLAG04_TURN_BIT4) == 0U) &&
                 ((w4 & JFG_B28_FLAG04_TURN_BIT3) == 0U)) ||
                ((state->flags_08.word & JFG_B28_FLAG08_TURN_ANIM) != 0U)) {
                should_turn = 1;
            }
        } else if ((aim_diff < -0x1900) || (aim_diff >= 0x1901)) {
            should_turn = 1;
        }
    }

    if ((should_turn != 0) &&
        ((jfgB28GetAnimData(squaddie)->flags_04 & JFG_B28_ANIM_FLAG04_ALLOW_TURN) != 0U)) {
        s32 turn_anim = (aim_diff > 0) ? 9 : 10;

        TryToSetAnim(1, turn_anim, 0x0B, 0x0D);
        state->flags_08.bytes.b8 &= 0xF7U;
    }
}

static void jfgSquaddieSelectIdleOrMoveAnim(s16 aim_diff, f32 *anim_speed_out, s32 *anim_id_out) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();
    u32 flags_00 = state->flags_00.word;
    u8 mode_32 = squad_state->mode_32;
    f32 speed = state->speed_20;

    if (speed < 1.0f) {
        s32 anim_id;

        if (squad_state->baddy_type_2C == JFG_B28_BADDY_TYPE_IDLE_B_97) {
            anim_id = 0x0B;
        } else if (((flags_00 & JFG_B28_FLAG00_SIGHT_ENGAGE) != 0U) &&
                   (squad_state->sight_flags_91 == 2U) &&
                   (CheckLineOfSight(squaddie) != 0)) {
            if (squad_state->baddy_type_2C != JFG_B28_BADDY_TYPE_NO_DROP_70) {
                squadstidyeventlist_step_53(squaddie);
            }
            anim_id = 8;
        } else {
            anim_id = 1;
        }

        if ((squad_state->status_30 == JFG_B28_SQUAD_STATUS_ALERT) &&
            (squadstidyeventlist_step_54(0x2A, 1) != JFG_B28_ANIM_NONE_U8) &&
            (squad_state->mode_32 == JFG_B28_SQUAD_MODE_TRACK_LOS) &&
            (state->mission_id_1A != JFG_B28_MISSION_SKIP_SPECIAL)) {
            anim_id = 0x2A;
            squaddie->vel.x = 0.0f;
            squaddie->vel.z = 0.0f;
            squadstidyeventlist_step_48(squaddie);
        }

        *anim_id_out = anim_id;
        jfgSquaddieTryTriggerTurnAnim(aim_diff);
        return;
    }

    *anim_speed_out = speed;
    if ((squad_state->status_30 == JFG_B28_SQUAD_STATUS_ALERT) ||
        (squad_state->status_30 == JFG_B28_SQUAD_STATUS_ENGAGE) ||
        ((squad_state->status_30 == JFG_B28_SQUAD_STATUS_PATROL) &&
         ((squad_state->flags_28 & JFG_B28_SQUAD_FLAG28_RUN_ALT) != 0U))) {
        if (squad_state->baddy_type_2C == JFG_B28_BADDY_TYPE_IDLE_B_121) {
            *anim_id_out = 0x0B;
            *anim_speed_out = 1.0f;
        } else if (squadstidyeventlist_step_54(0x0E, 1) == JFG_B28_ANIM_NONE_U8) {
            *anim_id_out = 0x0D;
        } else {
            *anim_id_out = 0x0E;
        }
    } else if (((flags_00 & JFG_B28_FLAG00_DEAD_OR_FROZEN) != 0U) ||
               (mode_32 == 8U)) {
        *anim_id_out = 0x0F;
    } else {
        *anim_id_out = 0x0B;
    }
}

static void jfgSquaddieChooseDefaultAnim(s16 aim_diff) {
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();
    f32 anim_speed = 1.0f;
    u32 flags_00 = state->flags_00.word;
    s32 anim_id = 0;

    if (((flags_00 & JFG_B28_FLAG00_KNOCKDOWN) != 0U) &&
        ((baddy_data->flags_24 & JFG_B28_BADDY_FLAG24_KEEP_ALIVE) == 0U)) {
        u32 cnt = (u32)(state->anim_counter_13 & 0x0FU);

        if ((s32)cnt < 0x0A) {
            state->anim_counter_13 = (u8)(((cnt + 1U) & 0x0FU) | (state->anim_counter_13 & 0xF0U));
            flags_00 = state->flags_00.word;
        }
    } else {
        state->anim_counter_13 &= 0xF0U;
        flags_00 = state->flags_00.word;
    }

    if ((flags_00 & JFG_B28_FLAG00_ANIM_11) != 0U) {
        anim_id = 0x11;
    } else if (((flags_00 & JFG_B28_FLAG00_KNOCKDOWN) != 0U) &&
               ((state->anim_counter_13 & 0x0FU) == 0x0AU) &&
               ((baddy_data->flags_24 & JFG_B28_BADDY_FLAG24_KEEP_ALIVE) == 0U)) {
        anim_id = 0x14;
    } else if (((flags_00 & JFG_B28_FLAG00_TILT_SKIP) != 0U) &&
               ((flags_00 & JFG_B28_FLAG00_NO_TILT_RESTORE) == 0U)) {
        anim_id = 1;
    } else if ((flags_00 & JFG_B28_FLAG00_STOP_B2_MASK) != 0U) {
        anim_id = 0x26;
    } else {
        u8 mode_32 = squad_state->mode_32;

        if (mode_32 == JFG_B28_SQUAD_MODE_WAIT_A) {
            anim_id = 0x22;
        } else if (mode_32 == JFG_B28_SQUAD_MODE_WAIT_E) {
            anim_id = 0x28;
        } else if (mode_32 == JFG_B28_SQUAD_MODE_WAIT_F) {
            anim_id = 0x27;
        } else if (state->mission_id_1A == JFG_B28_MISSION_ANIM_3) {
            anim_id = 3;
        } else if (mode_32 == JFG_B28_SQUAD_MODE_NO_CALLBACK) {
            anim_id = 0x20;
        } else {
            jfgSquaddieSelectIdleOrMoveAnim(aim_diff, &anim_speed, &anim_id);
        }
    }

    UpdateOrSetAnim(0, anim_speed, anim_id);
}

static void jfgSquaddieUpdateTurnAndAnim(s16 initial_yaw) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();
    s16 turn_target;
    s16 aim_diff = 0;

    if ((state->health_A6 <= 0) || (state->mission_id_1A == JFG_B28_MISSION_ZERO_TURN)) {
        state->turn_target_10 = 0;
    }

    turn_target = state->turn_target_10;
    if (turn_target >= (JFG_B28_TURN_CLAMP_MAX + 1)) {
        state->turn_target_10 = JFG_B28_TURN_CLAMP_MAX;
        turn_target = JFG_B28_TURN_CLAMP_MAX;
    } else if (turn_target < JFG_B28_TURN_CLAMP_MIN) {
        state->turn_target_10 = JFG_B28_TURN_CLAMP_MIN;
        turn_target = JFG_B28_TURN_CLAMP_MIN;
    }

    if (turn_target != state->turn_curr_0C) {
        f32 accel = GetSmoothAcceleration(
            (s32)turn_target - (s32)state->turn_curr_0C,
            (2.0f * (f32)state->turn_accel_0E) + (f32)state->turn_vel_4C,
            (f32)((s32)baddy_data->turn_accel_28 << state->flags_08.bytes.turn_shift_09)
        );

        state->turn_accel_0E = (s16)(s32)((f32)state->turn_accel_0E + accel);
        state->turn_curr_0C = (s16)(s32)(
            (f32)state->turn_curr_0C + ((f32)state->turn_accel_0E * jfgB28GetDeltaTimeF32() * 0.5f)
        );
    }

    if (state->target_obj_64 != NULL) {
        JfgB28SquaddieObj *aim_target = state->target_obj_64;

        aim_diff = (s16)mathDiffAngle(
            squaddie->rot_x,
            Arctanf(squaddie->pos.x - aim_target->pos.x, squaddie->pos.z - aim_target->pos.z)
        );
    }

    switch ((s32)state->anim_slot_4B) {
    case 1:
    case 8:
        {
            f32 turn_speed = (f32)mathDiffAngle(squaddie->rot_x, initial_yaw) *
                             gMod003_squadstidyeventlist_data_53;

            if (turn_speed < 7.0f) {
                turn_speed = 7.0f;
            }
            if ((TryToUpdateAnim(1U, turn_speed) != 0) &&
                (aim_diff >= -0x18FF) &&
                (aim_diff < 0x1900)) {
                state->anim_slot_4B = 0U;
                state->flags_08.bytes.b8 &= 0xF7U;
            }
        }
        break;

    case 15:
        TryToUpdateAnim(8U, (state->speed_20 > 1.0f) ? state->speed_20 : 1.0f);
        break;

    case 11:
    case 18:
        TryToUpdateAnim(0x0BU, (f32)mathRnd(0, 0xC8) * gMod003_squadstidyeventlist_data_54);
        break;

    case 10:
    case 17:
        if (TryToUpdateAnim(0x0AU, 1.0f) != 0) {
            state->anim_slot_4B = 0U;
            if (((state->flags_00.word & JFG_B28_FLAG00_DEAD_OR_FROZEN) == 0U) &&
                ((baddy_data->flags_24 & JFG_B28_BADDY_FLAG24_CLEAR_MISS) != 0U)) {
                ClearMissionFields(1, 0);
                state->flags_00.bytes.b0 &= 0xDFU;
                state->flags_04.bytes.b5 |= 0x01U;
            }
        }
        break;

    case 13:
    case 20:
        TryToUpdateAnim(0x0DU, 1.0f);
        break;

    case 5:
    case 12:
        if (TryToUpdateAnim(5U, 1.0f) != 0) {
            state->anim_slot_4B = 0U;
        }
        break;

    case 6:
        if (TryToUpdateAnim(6U, 1.0f) != 0) {
            state->anim_slot_4B = 0U;
            if (state->mission_id_1A == JFG_B28_MISSION_RND_ANIM) {
                ClearMissionFields(
                    1,
                    (s8)mathRnd((s32)squad_state->rnd_anim_min_60, (s32)squad_state->rnd_anim_max_61)
                );
                if (((squad_state->flags_28 & JFG_B28_SQUAD_FLAG28_NO_TURN) == 0U) &&
                    (mathRnd(1, 3) == 1) &&
                    ((aim_diff < -0x1900) || (aim_diff >= 0x1901))) {
                    state->flags_08.bytes.b8 |= 0x08U;
                }
            }
        }
        break;

    case 0:
    case 7:
        jfgSquaddieChooseDefaultAnim(aim_diff);
        break;

    default:
        break;
    }
}

static f32 jfgSquaddieComputeAxisTiltAccel(f32 init_vel, f32 cur_vel, f32 accel_scale, f32 clamp) {
    f32 dv = init_vel - cur_vel;
    f32 accel = dv * dv * accel_scale;

    if (init_vel < cur_vel) {
        accel = -accel;
    }
    if (clamp < accel) {
        return clamp;
    }
    if (accel < -clamp) {
        return -clamp;
    }
    return accel;
}

static void jfgSquaddieApplyVelocityTilt(f32 init_vel_x, f32 init_vel_z) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();
    s16 saved_rot_z = squaddie->rot_z;
    u32 flags_00 = state->flags_00.word;

    if (((flags_00 & JFG_B28_FLAG00_TILT_SKIP) == 0U) ||
        ((flags_00 & JFG_B28_FLAG00_NO_TILT_RESTORE) != 0U)) {
        switch ((s32)baddy_data->tilt_mode_2C) {
        case 0:
            {
                f32 accel_x = jfgSquaddieComputeAxisTiltAccel(
                    init_vel_x,
                    squaddie->vel.x,
                    baddy_data->accel_scale_18,
                    baddy_data->accel_clamp_1C
                );
                f32 accel_z = jfgSquaddieComputeAxisTiltAccel(
                    init_vel_z,
                    squaddie->vel.z,
                    baddy_data->accel_scale_18,
                    baddy_data->accel_clamp_1C
                );
                f32 sin_rx = Sinf((u32)(s32)squaddie->rot_x);
                f32 cos_rx = Cosf((s32)squaddie->rot_x);
                s16 target_ry = (s16)(s32)(
                    ((-sin_rx * accel_x) - (cos_rx * accel_z)) * baddy_data->tilt_scale_20
                );
                s16 target_rz = (s16)(s32)(
                    ((cos_rx * accel_x) - (sin_rx * accel_z)) * baddy_data->tilt_scale_20
                );

                squaddie->rot_y = (s16)(squaddie->rot_y + (((s32)target_ry - (s32)squaddie->rot_y) >> 3));
                squaddie->rot_z = (s16)(squaddie->rot_z + (((s32)target_rz - (s32)squaddie->rot_z) >> 3));
                flags_00 = state->flags_00.word;
            }
            break;

        case 1:
            if (state->health_A6 != 0) {
                squaddie->rot_y = (s16)(s32)(state->speed_20 * baddy_data->tilt_scale_20);
                squaddie->rot_z = 0;
                flags_00 = state->flags_00.word;
            }
            break;

        default:
            break;
        }
    }

    if ((flags_00 & JFG_B28_FLAG00_KEEP_ROT_Z) != 0U) {
        squaddie->rot_z = saved_rot_z;
    }
}

static void jfgSquaddieApplyPostMoveEffects(f32 init_vel_x, f32 init_vel_z) {
    JfgB28SquaddieObj *squaddie = jfgB28SquaddieObj();
    JfgB28SquaddieState *state = jfgB28SquaddieState();
    JfgB28SquadronState *squad_state = jfgB28SquadronState();
    const JfgB28BaddyData *baddy_data = jfgB28BaddyData();
    f32 prev_x;
    f32 prev_y;
    f32 prev_z;
    f32 dx;
    f32 dy;
    f32 dz;
    u32 flags_00;
    s32 stuck_active;

    squadstidyeventlist_step_97();

    prev_x = squaddie->pos.x;
    prev_y = squaddie->pos.y;
    prev_z = squaddie->pos.z;
    squadstidyeventlist_step_96(squaddie);
    dx = prev_x - squaddie->pos.x;
    dy = prev_y - squaddie->pos.y;
    dz = prev_z - squaddie->pos.z;

    if (squadsBehaviour == JFG_B28_SQUAD_BEHAVIOUR_STUCK_CHK) {
        f32 hi = gMod003_squadstidyeventlist_data_55;
        f32 lo = gMod003_squadstidyeventlist_data_56;

        if ((dx < hi) && (lo < dx) &&
            (dy < 1.0f) && (dy > -1.0f) &&
            (dz < hi) && (lo < dz)) {
            state->stuck_timer_17 = (u8)(state->stuck_timer_17 + 1U);
            if (state->stuck_timer_17 == JFG_B28_STUCK_LIMIT) {
                state->flags_00.bytes.b1 |= 0x40U;
            }
        } else {
            state->stuck_timer_17 = 0U;
        }
    }

    jfgSquaddieApplyVelocityTilt(init_vel_x, init_vel_z);

    flags_00 = state->flags_00.word;
    stuck_active = (flags_00 & JFG_B28_FLAG00_STUCK_ACTIVE) != 0U;
    if ((stuck_active && (state->stuck_timer_17 != 0U)) ||
        ((flags_00 & JFG_B28_FLAG00_AIR_STOP) != 0U)) {
        if (stuck_active) {
            state->stuck_timer_17 = (u8)(state->stuck_timer_17 - 1U);
            if (state->stuck_timer_17 == 0U) {
                state->flags_00.bytes.b0 &= 0xEFU;
            }
        }

        if (baddy_data->tilt_mode_2C != 1U) {
            f32 vx = squaddie->vel.x;
            f32 vz = squaddie->vel.z;

            squaddie->rot_y = (s16)Arctanf(squaddie->vel.y, sqrtf((vx * vx) + (vz * vz)));
        }
    }

    if ((gMod003_squadstidyeventlist_bss_12 != -1) &&
        ((state->flags_00.word & JFG_B28_FLAG00_DEAD_OR_FROZEN) == 0U) &&
        ((state->flags_08.bytes.b8 & 0x03U) == 0U)) {
        squadstidyeventlist_step_102(
            gMod003_squadstidyeventlist_bss_12,
            gMod003_squadstidyeventlist_bss_13
        );
    }

    if ((state->flags_08.word & JFG_B28_FLAG08_HOLD_TURN) == 0U) {
        u8 b8 = state->flags_08.bytes.b8;
        u32 low_bits = (u32)(b8 & 0x03U);

        if (low_bits != 0U) {
            state->flags_08.bytes.b8 = (u8)(((low_bits - 1U) & 0x03U) | (b8 & 0xFCU));
        }
    }

    squadstidyeventlist_step_98();

    if ((squad_state->baddy_type_2C == JFG_B28_BADDY_TYPE_CHILD_POLY_BD) &&
        (state->child_obj_A8 != NULL)) {
        f32 child_x = 0.0f;
        f32 child_y = 0.0f;
        f32 child_z = 0.0f;

        squadsGetChildPolyPosition(0, &child_x, &child_y, &child_z);
        state->child_obj_A8->pos.x = child_x;
        state->child_obj_A8->pos.y = child_y;
        state->child_obj_A8->pos.z = child_z;
    }

    if ((state->flags_00.word & JFG_B28_FLAG00_POST_ANIM_STEP65) != 0U) {
        squadstidyeventlist_step_65();
        state->flags_00.bytes.b2 &= 0xFBU;
    }
}

void SquaddieControlStepTail(OpaquePtr actor_obj_raw, s32 control_arg, JfgSquaddieControlState *st) {
    JfgB28SquaddieObj *actor_obj = actor_obj_raw;
    s32 step = jfgB28GetFlowStep(st);

    (void)control_arg;

    if (step == JFG_B28_FLOW_MATCH_HIT_PART) {
        jfgSquaddieMatchHitPart(actor_obj, st);
        return;
    }

    if (step == JFG_B28_FLOW_DEATH_STEP) {
        jfgSquaddieUpdateDeath(actor_obj);
        jfgB28SetFlowStep(st, JFG_B28_FLOW_EXIT_CONTROL);
        return;
    }

    if (step == JFG_B28_FLOW_ACTIVE_STEP) {
        if (jfgSquaddieShouldIdleExit() != 0) {
            UpdateOrSetAnim(0, 1.0f, 1);
            jfgB28SetFlowStep(st, JFG_B28_FLOW_EXIT_CONTROL);
            return;
        }

        jfgSquaddieComputeGoalAndHeading();
        jfgSquaddieUpdateSteering();

        gMod003_squadstidyeventlist_bss_24 = sqrtf(gMod003_squadstidyeventlist_bss_24);
        {
            s16 baddy_type_idx = jfgB28GetBaddyTypeIdx();

            jfgB28RunBaddyCallback(
                baddy_type_idx,
                jfgB28SquadronState()->mode_32,
                jfgB28SquaddieObj()
            );
            jfgSquaddieRunControlDispatch(baddy_type_idx);
        }

        jfgSquaddieUpdateTurnAndAnim(jfgB28GetInitialYaw(st));
        jfgSquaddieApplyPostMoveEffects(jfgB28GetInitialVelX(st), jfgB28GetInitialVelZ(st));
    }

    jfgB28SetFlowStep(st, JFG_B28_FLOW_EXIT_CONTROL);
}
