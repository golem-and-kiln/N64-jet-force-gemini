/* Squaddie/patrol movement, formation positioning, falling, and mission event step handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b00.h"

void RecceNodeMover(s32 unused_param, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    const JfgPatrolNode *node = &jfgPatrolNodesTable()[runtime->param_50];

    (void)unused_param;

    if (runtime->substate_1B < JFG_SQUADDIE_SUBSTATE_AT_GOAL) {
        *out_x = node->pos.x;
        *out_y = node->pos.y;
        *out_z = node->pos.z;
        return;
    }

    *out_x = runtime->leader_obj_24->state_68->pos.x;
    *out_y = runtime->leader_obj_24->state_68->pos.y;
    *out_z = runtime->leader_obj_24->state_68->pos.z;
}

s32 squadstidyeventlist_step_1(OpaquePtr actor_raw, s16 *out_yaw, s32 target_x_bits, s32 target_z_bits) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    JfgSquaddieObj *leader = jfgSquaddieLeaderObj();
    f32 dist_sq;
    u8 substate;

    if (runtime->substate_1B == JFG_SQUADDIE_SUBSTATE_ACTIVE) {
        s32 wiggle_offset = -JFG_SQUADDIE_WIGGLE_ANGLE_STEP;

        runtime->param_51 = (u8)(runtime->param_51 - 1U);
        if (runtime->param_51 == 0U) {
            runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_FINISH;
        }

        *out_yaw = (s16)Arctanf(
            leader->state_68->pos.x - actor->pos.x,
            leader->state_68->pos.z - actor->pos.z
        );
        if ((((s32)runtime->param_51 / JFG_SQUADDIE_WIGGLE_PERIOD_TICKS) & 1) != 0) {
            wiggle_offset = JFG_SQUADDIE_WIGGLE_ANGLE_STEP;
        }
        *out_yaw = (s16)((s32)*out_yaw + wiggle_offset);
        return 1;
    }

    dist_sq = GetRangeSquared2D(
        actor->pos.x,
        actor->pos.z,
        Jfg_BitwiseF32((u32)target_x_bits),
        Jfg_BitwiseF32((u32)target_z_bits)
    );
    substate = runtime->substate_1B;

    if (substate == JFG_SQUADDIE_SUBSTATE_APPROACH) {
        if (dist_sq < JFG_SQUADDIE_APPROACH_DIST_SQ) {
            runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_ACTIVE;
            runtime->param_51 = JFG_SQUADDIE_DEFAULT_WAIT_TICKS;
            return 0;
        }
    } else if (substate == JFG_SQUADDIE_SUBSTATE_FINISH) {
        if (dist_sq < JFG_SQUADDIE_FINISH_DIST_SQ) {
            ClearMissionFields(1, 0);
            leader->state_68->active_flag_33 = 0;
        }
    }

    return 0;
}

void squadstidyeventlist_step_2(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieObj *actor = actor_raw;

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;
}

s16 squadstidyeventlist_step_3(s16 *actor_raw, s32 unused_1, s32 unused_2, s32 unused_3) {
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();

    (void)unused_1;
    (void)unused_2;
    (void)unused_3;

    if (runtime->substate_1B == JFG_SQUADDIE_SUBSTATE_INIT) {
        runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_ACTIVE;
        runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_ACTION;
        TryToSetAnim(
            JFG_SQUADDIE_ANIM_SLOT_ACTION,
            (s32)runtime->param_50,
            (s32)runtime->param_51,
            (s32)runtime->param_52
        );
    } else if (TryToUpdateAnim(JFG_SQUADDIE_ANIM_SLOT_ACTION, 1.0f) != 0) {
        ClearMissionFields(1, 0);
        runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_NONE;
    }

    return *actor_raw;
}

void squadstidyeventlist_step_4(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    if (runtime->mode_0A != JFG_SQUADDIE_MODE_IDLE_CUTOFF) {
        ClearMissionFields(1, 0);
    }
}

void squadstidyeventlist_step_5(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    JfgSquaddieHitbox *hitbox = actor->hitbox_4C;
    f32 poly_height = 0.0f;
    f32 nearest_height = 0.0f;

    runtime->flags_03 &= JFG_SQUADDIE_FLAG3_CLEAR_80;
    runtime->flags_00 &= JFG_SQUADDIE_FLAG0_CLEAR_02;
    runtime->flags_01 |= JFG_SQUADDIE_FLAG1_SET_04;

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    if (runtime->substate_1B == JFG_SQUADDIE_SUBSTATE_ACTIVE) {
        runtime->param_50 = (u8)(runtime->param_50 - 1U);
        if (runtime->param_50 == 0U) {
            runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_NONE;
            actor->action_state_84 = 0;
            actor->anim_flags_9F = 0;
            ClearMissionFields(1, (s8)JFG_SQUADDIE_MISSION_STATE_ALT);
        }
        return;
    }

    trackPolyHeight(hitbox->pos.x, hitbox->pos.z, &poly_height, JFG_SQUADDIE_POLY_SEARCH_FLAGS);

    if ((hitbox->pos.y < poly_height) ||
        ((runtime->anim_slot_4B == JFG_SQUADDIE_ANIM_SLOT_FALL) &&
         (TryToUpdateAnim(JFG_SQUADDIE_ANIM_SLOT_FALL, 1.0f) != 0))) {
        runtime->flags_00 &= JFG_SQUADDIE_FLAG0_CLEAR_40;
        actor->action_state_84 = 0;

        if (runtime->track_light_C0 != NULL) {
            trackLightDelete(runtime->track_light_C0);
            runtime->track_light_C0 = NULL;
        }
        if (runtime->light_C4 != NULL) {
            killLight(runtime->light_C4);
            runtime->light_C4 = NULL;
        }

        if (runtime->anim_slot_4B == JFG_SQUADDIE_ANIM_SLOT_FALL) {
            runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_ACTIVE;
            runtime->param_50 = JFG_SQUADDIE_FALL_END_WAIT_TICKS;
            actor->action_state_84 = 2;
        } else {
            runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_NONE;
            ClearMissionFields(1, (s8)JFG_SQUADDIE_MISSION_STATE_ALT);
        }
        return;
    }

    if (runtime->mode_0A != JFG_SQUADDIE_MODE_FALLING) {
        f32 fall_dist = hitbox->fall_threshold_28;

        if (((hitbox->pos.y - (fall_dist * gMod003_squadstidyeventlist_data_15)) < poly_height) &&
            (runtime->target_pos.y < fall_dist)) {
            s16 baddy_idx = jfgSquaddieGetBaddyTypeIdx();
            const JfgSquaddieAnimGroup *group = &jfgSquaddieAnimGroups()[baddy_idx];
            const JfgSquaddieAnimRule *rule = &jfgSquaddieAnimRules()[group->start_idx];
            s32 anim_idx = 0;

            if (group->count > 0U) {
                do {
                    if ((rule->flags_04 & JFG_SQUADDIE_ANIM_RULE_FALL_BIT) != 0U) {
                        if (TryToSetAnimByIndex((s32)JFG_SQUADDIE_ANIM_SLOT_FALL, anim_idx) != 0) {
                            runtime->mode_0A = JFG_SQUADDIE_MODE_FALLING;
                        }
                        break;
                    }
                    anim_idx++;
                    rule++;
                } while (anim_idx != (s32)group->count);
            }
        }
    }

    /* flags_06 & 0x10 corresponds to bit 0x1000 of the big-endian word at runtime +0x04. */
    if ((runtime->flags_06 & JFG_SQUADDIE_FLAG6_HAS_LAND_TARGET) != 0U) {
        f32 cand_x = (f32)mathRnd(-0x50, 0x50) + runtime->target_pos.x;
        f32 cand_z = (f32)mathRnd(-0x50, 0x50) + runtime->target_pos.z;

        trackPolyHeight(cand_x, cand_z, &poly_height, JFG_SQUADDIE_POLY_SEARCH_FLAGS);
        trackGetNearestPoly(
            cand_x,
            hitbox->pos.y,
            cand_z,
            &nearest_height,
            NULL,
            JFG_SQUADDIE_POLY_SEARCH_FLAGS
        );
        if (runtime->target_pos.y < (poly_height - nearest_height)) {
            runtime->target_pos.x = cand_x;
            runtime->target_pos.y = poly_height - nearest_height;
            runtime->target_pos.z = cand_z;
        }
        *out_x = runtime->target_pos.x;
        *out_y = nearest_height;
        *out_z = runtime->target_pos.z;
    } else {
        f32 cand_x = (f32)mathRnd(-0x190, 0x190) + actor->pos.x;
        f32 cand_z = (f32)mathRnd(-0x190, 0x190) + actor->pos.z;

        trackPolyHeight(cand_x, cand_z, &poly_height, JFG_SQUADDIE_POLY_SEARCH_FLAGS);
        trackGetNearestPoly(
            cand_x,
            hitbox->pos.y,
            cand_z,
            &nearest_height,
            NULL,
            JFG_SQUADDIE_POLY_SEARCH_FLAGS
        );
        if (nearest_height < poly_height) {
            runtime->target_pos.x = cand_x;
            runtime->target_pos.y = poly_height - nearest_height;
            runtime->target_pos.z = cand_z;
            runtime->flags_06 |= JFG_SQUADDIE_FLAG6_HAS_LAND_TARGET;
        } else {
            s16 angle;
            f32 dist;

            if (runtime->param_50 != 0U) {
                runtime->param_50 = (u8)(runtime->param_50 - 1U);
            } else {
                runtime->param_50 = (u8)mathRnd(0x0A, 0x32);
                runtime->param_52 = (u8)mathRnd(0x64, 0xC8);
                runtime->param_53 = (s8)mathRnd(-0x80, 0x7F);
            }

            angle = (s16)((s32)actor->rot.x + ((s32)runtime->param_53 << 5) - 0x8000);
            dist = (f32)runtime->param_52;
            runtime->target_pos.x = (Sinf((u32)(s32)angle) * dist) + actor->pos.x;
            runtime->target_pos.y = nearest_height;
            runtime->target_pos.z = (Cosf((s32)angle) * dist) + actor->pos.z;
        }

        *out_x = runtime->target_pos.x;
        *out_y = runtime->target_pos.y;
        *out_z = runtime->target_pos.z;
    }
}

void squadstidyeventlist_step_6(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    f32 damping = gMod003_squadstidyeventlist_data_16;

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    actor->vel.x *= damping;
    actor->vel.z *= damping;

    runtime->param_50 = (u8)(runtime->param_50 - 1U);
    if (runtime->param_50 == 0U) {
        SquaddiePassesAway(NULL);
    }
}

void squadstidyeventlist_step_7(s32 unused_param, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();

    (void)unused_param;

    *out_x = runtime->target_pos.x;
    *out_y = runtime->target_pos.y;
    *out_z = runtime->target_pos.z;
}

s32 squadstidyeventlist_step_8(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_1, s32 unused_2) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();

    (void)unused_1;
    (void)unused_2;

    *out_yaw = (s16)Arctanf(
        actor->pos.x - runtime->target_pos.x,
        actor->pos.z - runtime->target_pos.z
    );
    return 1;
}

void squadstidyeventlist_step_9(OpaquePtr actor_raw, s32 *out_x_word, s32 *out_y_word, s32 *out_z_word) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    JfgSquadMissionState *mission = jfgSquadMission();
    s32 bleed_step;
    u8 bleed_timer;

    *out_x_word = Jfg_BitwiseS32(actor->pos.x);
    *out_y_word = Jfg_BitwiseS32(actor->pos.y);
    *out_z_word = Jfg_BitwiseS32(actor->pos.z);

    actor->action_state_84 = 8;
    TryToSetAnim((s32)JFG_SQUADDIE_ANIM_SLOT_IDLE, (s32)JFG_SQUADDIE_ANIM_CRY_ID, 0, 0);

    if ((runtime->flags_01 & JFG_SQUADDIE_FLAG1_HEARD_CRY) == 0U) {
        amSndPlayXYZ(
            (u16)JFG_SQUADDIE_CRY_SOUND_ID,
            Jfg_BitwiseS32(actor->pos.x),
            actor->pos.y,
            Jfg_BitwiseS32(actor->pos.z),
            (u8)JFG_SQUADDIE_CRY_SOUND_VOL,
            NULL
        );
        instShowBearBar();
        runtime->flags_01 |= JFG_SQUADDIE_FLAG1_HEARD_CRY;
    }

    TryToUpdateAnim(JFG_SQUADDIE_ANIM_SLOT_IDLE, 1.0f);

    bleed_timer = runtime->bleed_timer_55;
    bleed_step = iDeltaTime << JFG_SQUADDIE_BLEED_RATE_SHIFT;
    if ((JFG_SQUADDIE_BLEED_MAX - bleed_step) < (s32)bleed_timer) {
        mainSetTribalStatus((s32)mission->tribal_id_64, 1);
        jfgSquadKillActor(actor);
        return;
    }

    runtime->bleed_timer_55 = (u8)((s32)bleed_timer + bleed_step);
}

void squadstidyeventlist_step_10(s32 unused_param, s32 out_x_word, s32 out_y_word, s32 out_z_word) {
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();

    (void)unused_param;

    jfgSquadCallFormationPosition(
        jfgSquaddieLeaderObj(),
        (s32)runtime->formation_slot_15,
        out_x_word,
        out_y_word,
        out_z_word
    );
}

void squadstidyeventlist_step_11(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    switch (runtime->substate_1B) {
    case JFG_SQUADDIE_SUBSTATE_INIT:
        TryToSetAnim((s32)JFG_SQUADDIE_ANIM_SLOT_IDLE, (s32)JFG_SQUADDIE_ANIM_STAND_ID, 0, 0);
        runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_ACTIVE;
        runtime->flags_00 &= JFG_SQUADDIE_FLAG0_CLEAR_20;
        break;
    case JFG_SQUADDIE_SUBSTATE_ACTIVE:
        if (runtime->anim_slot_4B == JFG_SQUADDIE_ANIM_SLOT_NONE) {
            TryToSetAnim((s32)JFG_SQUADDIE_ANIM_SLOT_IDLE, (s32)JFG_SQUADDIE_ANIM_STAND_ID, 0, 0);
        } else {
            TryToUpdateAnim(JFG_SQUADDIE_ANIM_SLOT_IDLE, 1.0f);
        }
        break;
    default:
        break;
    }
}

s32 squadstidyeventlist_step_12(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_1, s32 unused_2) {
    JfgSquaddieObj *actor = actor_raw;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    JfgSquadMissionState *mission = jfgSquadMission();
    JfgSquadCtrlFlags *ctrl_flags = jfgSquadCtrlFlags();
    const JfgSquadTargetEntry *target = &jfgSquaddieTargets()[runtime->target_idx_54];
    s32 look_yaw;

    (void)unused_1;
    (void)unused_2;

    if (mission->state_32 != JFG_SQUADDIE_MISSION_STATE_ALT) {
        UpdateOrSetAnim((s32)JFG_SQUADDIE_ANIM_SLOT_IDLE, 1.0f, JFG_SQUADDIE_ANIM_HOLD_ID);
    }

    if (runtime->anim_slot_4B != JFG_SQUADDIE_ANIM_SLOT_IDLE) {
        TryToUpdateAnim(runtime->anim_slot_4B, 1.0f);
    }

    if (runtime->substate_1B == JFG_SQUADDIE_SUBSTATE_INIT) {
        runtime->param_53 = (s8)objTvTimes(mathRnd(0x32, 0x41));
        runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_ACTIVE;
    } else {
        runtime->param_53 = (s8)((s32)runtime->param_53 - iDeltaTime);
    }

    if ((runtime->target_idx_54 == -1) ||
        (target->active == 0U) ||
        (runtime->param_53 < 0) ||
        ((mission->state_32 == JFG_SQUADDIE_MISSION_STATE_WAIT) &&
         ((mission->substate_30 == 3U) || (mission->substate_30 == 4U)))) {
        ClearMissionFields(1, 0);
        runtime->turn_delta_10 = 0;
        runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_NONE;
        return 0;
    }

    look_yaw = Arctanf(actor->pos.x - (f32)target->pos_x, actor->pos.z - (f32)target->pos_z);
    if ((ctrl_flags->mode_flag_34 == 0U) && (ctrl_flags->mode_flag_35 == 0U) && (ctrl_flags->mode_flag_36 == 0U)) {
        *out_yaw = (s16)look_yaw;
        return 1;
    }

    *out_yaw = actor->rot.x;
    runtime->turn_delta_10 = (s16)(look_yaw - (s32)actor->rot.x);
    runtime->flags_06 |= JFG_SQUADDIE_FLAG6_TURN_DELTA_VALID;
    return 1;
}

s32 squadstidyeventlist_step_13(s16 *actor_raw, s16 *out_yaw, s32 unused_1, s32 unused_2) {
    OpaquePtr actor_opaque = actor_raw;
    JfgSquaddieObj *actor = actor_opaque;
    JfgSquaddieRuntime *runtime = jfgSquaddieRuntime();
    JfgSquadMissionState *mission = jfgSquadMission();
    const JfgSquadTargetEntry *target = &jfgSquaddieTargets()[runtime->target_idx_54];

    (void)unused_1;
    (void)unused_2;

    TryToUpdateAnim(runtime->anim_slot_4B, 1.0f);

    if (runtime->target_idx_54 == -1) {
        ClearMissionFields(1, 0);
        runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_NONE;
        runtime->turn_delta_10 = 0;
        return 0;
    }

    switch (runtime->substate_1B) {
    case JFG_SQUADDIE_SUBSTATE_INIT:
        runtime->param_53 = (s8)objTvTimes(mathRnd(0x1E, 0x28));
        runtime->substate_1B = JFG_SQUADDIE_SUBSTATE_ACTIVE;
        break;
    case JFG_SQUADDIE_SUBSTATE_ACTIVE:
        runtime->param_53 = (s8)((s32)runtime->param_53 - iDeltaTime);
        if (runtime->param_53 < 0) {
            ClearMissionFields(1, 0);
            runtime->anim_slot_4B = JFG_SQUADDIE_ANIM_SLOT_NONE;
            if ((mission->substate_30 == 2U) || (mission->substate_30 == 3U)) {
                mission->substate_30 = 4U;
            }
        }
        break;
    default:
        break;
    }

    *out_yaw = actor->rot.x;
    runtime->turn_delta_10 = (s16)(Arctanf(
        actor->pos.x - (f32)target->pos_x,
        actor->pos.z - (f32)target->pos_z
    ) - (s32)actor->rot.x);
    runtime->flags_06 |= JFG_SQUADDIE_FLAG6_TURN_DELTA_VALID;
    return 1;
}
