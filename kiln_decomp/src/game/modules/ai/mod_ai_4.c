/* Squaddie animation selection, rule evaluation, frame stepping, and drop spawn triggers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b15.h"

f32 squadstidyeventlist_step_52(void) {
    const Wave7ModsAiJfgSquaddieAnimRule *rule = jfgGetAnimRuleForActor(gMod003_squadstidyeventlist_bss_16);

    return (f32)rule->duration_00 * gMod003_squadstidyeventlist_data_21;
}

void squadstidyeventlist_step_53(OpaquePtr actor_raw) {
    JfgSquaddieAnimActor *actor = actor_raw;
    JfgSquaddieCtrlSlice *ctrl = jfgAnimCtrlSlice();
    u8 drop_slot = ctrl->drop_slot_2F;
    const JfgSquadDropEntry *entry = &ctrl->drop_entries_40[drop_slot];
    JfgSquaddieAnimState *state = actor->state_68;
    u16 drop_mask = (u16)(1U << entry->flag_bit_00);
    JfgSquaddieDropSetup drop_setup;
    JfgSpawnedDropObj *spawned_obj;

    if (drop_slot == JFG_SQUADDIE_DROP_MAX_SLOT) {
        return;
    }

    if (((state->drop_mask_5A & drop_mask) != 0U) || (state->bleed_timer_55 != 0U)) {
        return;
    }

    state->drop_mask_5A = (u16)(state->drop_mask_5A | drop_mask);
    state->flags_06 = (u8)(state->flags_06 | JFG_SQUADDIE_FLAG6_DROPPED);
    SquaddieLightAndAnimate(actor_raw);

    if (jfgGetFreeRamBytes() < JFG_SQUADDIE_FREE_RAM_MIN_DROP) {
        return;
    }

    drop_setup.type_id = JFG_SQUADDIE_DROP_OBJ_TYPE;
    drop_setup.size_flags_02 = JFG_SQUADDIE_DROP_SIZE_FLAGS;
    drop_setup.reserved_03 = 0;
    drop_setup.pos_x = 0;
    drop_setup.pos_y = 0;
    drop_setup.pos_z = 0;
    drop_setup.reserved_0A = 0;
    drop_setup.owner_actor_0C = gMod003_squadstidyeventlist_bss_16;
    drop_setup.extra_10 = entry->extra_04;
    drop_setup.extra_11 = entry->extra_05;
    drop_setup.extra_12 = entry->extra_02;
    drop_setup.reserved_13 = 0;

    spawned_obj = jfgSpawnDropObject(&drop_setup);
    if (spawned_obj != NULL) {
        spawned_obj->vel.x += 0.0f;
        spawned_obj->vel.y += 0.0f;
        spawned_obj->vel.z += 0.0f;
    }
}

u8 squadstidyeventlist_step_54(s8 anim_state, s32 check_only) {
    s16 baddy_type = jfgAnimBaddyTypeIdx();
    const Wave7ModsAiJfgSquaddieAnimGroup *group = &jfgAnimGroupsTable()[baddy_type];
    const Wave7ModsAiJfgSquaddieAnimRule *group_rules = &jfgAnimRulesTable()[group->start_idx];
    JfgSquaddieMissionSlice *mission = jfgAnimActiveMission();
    JfgSquaddieAnimState *runtime = jfgAnimActiveRuntime();
    JfgSquaddieAnimActor *actor = jfgAnimActiveActor();
    s32 group_count = (s32)group->count;
    s8 cur_state = anim_state;
    s32 force_primary_only = 0;
    u8 candidates[JFG_SQUADDIE_ANIM_CANDIDATE_CAP];
    s32 candidate_count = 0;
    s32 total_weight = 0;
    s32 roll;
    s32 idx;

    if (mission == NULL) {
        return JFG_SQUADDIE_ANIM_NONE_U8;
    }

    if ((cur_state == JFG_SQUADDIE_STATE_ALT_BASE) || (cur_state == JFG_SQUADDIE_STATE_ALT_SWAP)) {
        u16 mission_flags = mission->flags_28;
        u16 has_swap_flag = (u16)(mission_flags & JFG_SQUADDIE_MISSION_FLAG_BIT1);
        u16 has_alt_flag = (u16)(mission_flags & JFG_SQUADDIE_MISSION_FLAG_ALT);

        if ((has_swap_flag != 0U) && (has_alt_flag != 0U)) {
            return JFG_SQUADDIE_ANIM_NONE_U8;
        }
        if (has_swap_flag != 0U) {
            cur_state = JFG_SQUADDIE_STATE_ALT_SWAP;
            force_primary_only = 1;
        }
        if (has_alt_flag != 0U) {
            cur_state = JFG_SQUADDIE_STATE_ALT_BASE;
            force_primary_only = 1;
        }
    }

    if ((cur_state == JFG_SQUADDIE_STATE_ALT_BASE) && (check_only == 0)) {
        u8 rt_flags7 = runtime->flags_07;

        if (((rt_flags7 & JFG_SQUADDIE_FLAG7_ALT_B) != 0U) &&
            ((rt_flags7 & JFG_SQUADDIE_FLAG7_ALT_A) == 0U)) {
            cur_state = JFG_SQUADDIE_STATE_ALT_C;
        } else if (((rt_flags7 & JFG_SQUADDIE_FLAG7_ALT_B) == 0U) &&
                   ((rt_flags7 & JFG_SQUADDIE_FLAG7_ALT_A) != 0U)) {
            cur_state = JFG_SQUADDIE_STATE_ALT_34;
        }
    }

    for (idx = 0; idx < group_count; idx++) {
        const Wave7ModsAiJfgSquaddieAnimRule *rule = &group_rules[idx];
        u8 rt_mode_bit = (u8)(runtime->flags_06 & JFG_SQUADDIE_FLAG6_DROPPED);
        u32 rule_mode = (rule->flags_04 >> 22) & 7U;
        u8 sec_state = rule->secondary_state_03;

        if (((s32)cur_state != (s32)rule->primary_state_02) &&
            ((force_primary_only != 0) || ((s32)cur_state != (s32)sec_state))) {
            continue;
        }

        if (((rt_mode_bit == 0U) && (rule_mode == 2U)) ||
            ((rt_mode_bit != 0U) && (rule_mode == 1U))) {
            continue;
        }

        if ((sec_state == JFG_SQUADDIE_STATE_REQ_NO_HIT29) &&
            ((actor->hitbox_4C->flags_08 & JFG_SQUADDIE_HITBOX_FLAG_BIT29) != 0U)) {
            continue;
        }

        if ((sec_state == JFG_SQUADDIE_STATE_REQ_HIT29) &&
            ((actor->hitbox_4C->flags_08 & JFG_SQUADDIE_HITBOX_FLAG_BIT29) == 0U)) {
            continue;
        }

        candidates[candidate_count] = (u8)idx;
        candidate_count += 1;
        total_weight += (s32)(rule->flags_04 >> 27);
    }

    if (candidate_count == 0) {
        return JFG_SQUADDIE_ANIM_NONE_U8;
    }

    if (check_only == 0) {
        runtime->mode_0A = (u8)cur_state;
    }

    if (candidate_count == 1) {
        return candidates[0];
    }

    roll = mathRnd(1, total_weight);
    for (idx = candidate_count - 1; idx >= 0; idx--) {
        u8 picked = candidates[idx];

        roll -= (s32)(group_rules[picked].flags_04 >> 27);
        if (roll <= 0) {
            return picked;
        }
    }

    return candidates[mathRnd(0, candidate_count - 1)];
}

s32 squadstidyeventlist_step_55(s32 anim_idx, s32 anim_state, s32 check_override) {
    s16 baddy_type = jfgAnimBaddyTypeIdx();
    const Wave7ModsAiJfgSquaddieAnimGroup *group = &jfgAnimGroupsTable()[baddy_type];
    const Wave7ModsAiJfgSquaddieAnimRule *anim_rules = jfgAnimRulesTable();
    JfgSquaddieAnimActor *actor = jfgAnimActiveActor();
    JfgSquaddieAnimState *runtime = jfgAnimActiveRuntime();
    JfgSquaddieMissionSlice *mission = jfgAnimActiveMission();
    s32 selected_idx = anim_idx;
    const Wave7ModsAiJfgSquaddieAnimRule *rule;
    u32 rule_mode;

    if (baddy_type == 0x13) {
        return anim_idx;
    }

    if (check_override != 0) {
        if (((anim_state == (s32)JFG_SQUADDIE_STATE_LOCK_A) ||
             (anim_state == (s32)JFG_SQUADDIE_STATE_LOCK_B)) &&
            ((baddy_type == 1) || (baddy_type == 5) || (baddy_type == 0x0D) ||
             (baddy_type == 0x0E) || (baddy_type == 0x0F) || (baddy_type == 0x16))) {
            JfgSquaddieAnimHitbox *hitbox = actor->hitbox_4C;
            u8 variant = hitbox->variant_31;

            if (((hitbox->flags_08 & JFG_SQUADDIE_HITBOX_FLAG_BIT29) != 0U) || (variant == 0U)) {
                selected_idx = 8;
            } else {
                selected_idx = ((s32)variant - 1) * 2;
            }
        } else if (((anim_state == 0x16) || (anim_state == 0x19)) &&
                   ((baddy_type == 1) || (baddy_type == 5) ||
                    (baddy_type == 0x0D) || (baddy_type == 0x16))) {
            if ((actor->hitbox_4C->flags_08 & JFG_SQUADDIE_HITBOX_FLAG_BIT29) != 0U) {
                selected_idx = 0x17;
            } else {
                selected_idx = 0x1A;
            }
        } else if (baddy_type == 6) {
            if (anim_state == (s32)JFG_SQUADDIE_STATE_LOCK_A) {
                u8 mode_bits = (u8)(mission->flags_34 & 3U);

                selected_idx = 2;
                if ((mode_bits == 2U) ||
                    ((mode_bits == 3U) &&
                     ((actor->hitbox_4C->flags_08 & JFG_SQUADDIE_HITBOX_FLAG_BIT29) == 0U))) {
                    selected_idx = 0;
                }
            } else if ((anim_state == 0x16) || (anim_state == 0x19)) {
                selected_idx = 0x12;
                if ((actor->hitbox_4C->flags_08 & JFG_SQUADDIE_HITBOX_FLAG_BIT29) != 0U) {
                    selected_idx = 0x0F;
                }
            }
        }
    }

    if ((anim_state == 1) && (mission->substate_30 == JFG_SQUADDIE_MISSION_SUBSTATE_HOLD)) {
        u8 hold_idx = squadstidyeventlist_step_54(JFG_SQUADDIE_STATE_HOLD, 1);

        if (hold_idx != JFG_SQUADDIE_ANIM_NONE_U8) {
            selected_idx = (s32)hold_idx;
        }
    }

    rule = &anim_rules[(s32)group->start_idx + selected_idx];
    runtime->loop_counter_56 = (s8)((rule->flags_04 >> 11) & 0x0FU);

    if (baddy_type == 0x20) {
        if (runtime->aux_obj_AC != NULL) {
            objFreeObject(runtime->aux_obj_AC);
            runtime->aux_obj_AC = NULL;
        }
    }

    actor->action_state_84 = 0;
    rule_mode = (rule->flags_04 >> 22) & 7U;
    if (rule_mode == 3U) {
        squadstidyeventlist_step_53(actor);
    }

    if (((mission->flags_28 & JFG_SQUADDIE_MISSION_FLAG_ALT) == 0U) &&
        (rule_mode == 4U) &&
        (mathRnd(1, 3) == 1)) {
        squadstidyeventlist_step_53(actor);
    }

    if (selected_idx == -1) {
        return -1;
    }

    objAnimSetMove(actor, (s8)selected_idx, 0.0f);
    runtime->anim_frame_60 = 0.0f;
    runtime->anim_idx_19 = (u8)selected_idx;
    return selected_idx;
}

s32 TryToSetAnim(s32 anim_slot, s32 anim_1, s32 anim_2, s32 anim_3) {
    JfgSquaddieCtrlSlice *ctrl = jfgAnimCtrlSlice();
    JfgSquaddieAnimState *runtime = jfgAnimActiveRuntime();
    s32 candidates[3];
    s32 selected_idx = -1;
    s32 chosen_state = 0;
    s32 idx;
    s32 result;

    if (squadstidyeventlist_step_51(0) == 0) {
        return -1;
    }

    candidates[0] = anim_3;
    candidates[1] = anim_2;
    candidates[2] = anim_1;

    if (anim_1 != 0) {
        for (idx = 2; idx >= 0; idx--) {
            s32 req_state = candidates[idx];
            u8 cur_mode;
            u8 rule_idx;

            if (req_state == 0) {
                break;
            }

            cur_mode = runtime->mode_0A;
            if (((ctrl->flags_24 & JFG_SQUADDIE_CTRL_FLAG_NO_REENTER) != 0U) &&
                (req_state >= JFG_SQUADDIE_STATE_RANGE_LO) &&
                (req_state < JFG_SQUADDIE_STATE_RANGE_HI) &&
                ((s32)cur_mode >= JFG_SQUADDIE_STATE_RANGE_LO) &&
                ((s32)cur_mode < JFG_SQUADDIE_STATE_RANGE_HI)) {
                return -1;
            }

            if ((req_state == (s32)cur_mode) ||
                (cur_mode == JFG_SQUADDIE_STATE_LOCK_A) ||
                (cur_mode == JFG_SQUADDIE_STATE_LOCK_B)) {
                return -1;
            }

            rule_idx = squadstidyeventlist_step_54((s8)req_state, 0);
            selected_idx = (rule_idx == JFG_SQUADDIE_ANIM_NONE_U8) ? -1 : (s32)rule_idx;
            chosen_state = req_state;
            if (selected_idx != -1) {
                break;
            }
        }
    }

    result = squadstidyeventlist_step_55(selected_idx, chosen_state, 1);
    if (result != -1) {
        runtime->anim_slot_4B = (u8)anim_slot;
    }

    return result;
}

s32 TryToSetAnimByIndex(s32 anim_slot, s32 anim_idx) {
    s16 baddy_type = jfgAnimBaddyTypeIdx();
    const Wave7ModsAiJfgSquaddieAnimGroup *group = &jfgAnimGroupsTable()[baddy_type];
    const Wave7ModsAiJfgSquaddieAnimRule *anim_rules = jfgAnimRulesTable();
    JfgSquaddieAnimState *runtime = jfgAnimActiveRuntime();
    s32 primary_state = (s32)anim_rules[(s32)group->start_idx + anim_idx].primary_state_02;
    u8 cur_mode;
    s32 result;

    if (squadstidyeventlist_step_51(0) == 0) {
        return -1;
    }

    cur_mode = runtime->mode_0A;
    if ((cur_mode == JFG_SQUADDIE_STATE_LOCK_A) || (cur_mode == JFG_SQUADDIE_STATE_LOCK_B)) {
        return -1;
    }

    result = squadstidyeventlist_step_55(anim_idx, primary_state, 0);
    if (result != -1) {
        runtime->anim_slot_4B = (u8)anim_slot;
    }

    return result;
}

s32 TryToUpdateAnim(u8 anim_slot, f32 rate_scale) {
    JfgSquaddieAnimState *runtime = jfgAnimActiveRuntime();
    JfgSquaddieAnimActor *actor = jfgAnimActiveActor();
    JfgSquaddieMissionSlice *mission = jfgAnimActiveMission();
    const Wave7ModsAiJfgSquaddieAnimRule *rule;
    s32 anim_done;

    if (anim_slot != runtime->anim_slot_4B) {
        return 0;
    }

    rule = jfgGetAnimRuleForActor(actor);
    runtime->anim_frame_60 = actor->anim_frame_28;
    anim_done = objAnimDframe(actor, squadstidyeventlist_step_52() * rate_scale, jfgAnimFrameDt());
    if (anim_done == 0) {
        return 0;
    }

    if (mission->squad_id_2C == JFG_SQUADDIE_MISSION_SQUAD_SPECIAL) {
        actor->action_state_84 = 0;
        if (runtime->aux_obj_A8 != NULL) {
            objFreeObject(runtime->aux_obj_A8);
            runtime->aux_obj_A8 = NULL;
        }
    }

    if (runtime->health_A6 > 0) {
        if (((rule->flags_04 >> 11) & 0x0FU) != 0U) {
            s8 loop_count = runtime->loop_counter_56;

            if (loop_count != 0) {
                if (loop_count != JFG_SQUADDIE_LOOP_INFINITE) {
                    runtime->loop_counter_56 = (s8)(loop_count - 1);
                }
                return 0;
            }
        }

        if ((rule[1].primary_state_02 == JFG_SQUADDIE_STATE_CHAIN) &&
            (runtime->anim_slot_4B != JFG_SQUADDIE_ANIM_SLOT_LOCK_CHAIN)) {
            runtime->anim_idx_19 = (u8)(runtime->anim_idx_19 + 1U);
            squadstidyeventlist_step_55((s32)runtime->anim_idx_19, (s32)JFG_SQUADDIE_STATE_CHAIN, 1);
            return 0;
        }

        return anim_done;
    }

    if (runtime->bleed_timer_55 == 0U) {
        runtime->bleed_timer_55 = 1U;
    }

    return anim_done;
}

s32 UpdateOrSetAnim(s32 anim_slot, f32 rate_scale, s32 anim_state) {
    JfgSquaddieAnimState *runtime = jfgAnimActiveRuntime();
    const Wave7ModsAiJfgSquaddieAnimRule *anim_rules = jfgAnimRulesTable();
    s32 selected_idx;

    if (squadstidyeventlist_step_51(0) == 0) {
        return 0;
    }

    if ((anim_slot == (s32)runtime->anim_slot_4B) && (anim_state == (s32)runtime->mode_0A)) {
        if (TryToUpdateAnim(runtime->anim_slot_4B, rate_scale) == 0) {
            return 0;
        }
    }

    if (gMod003_squadstidyeventlist_data_8 != -1) {
        runtime->mode_0A = (u8)anim_state;
        selected_idx = gMod003_squadstidyeventlist_data_8;
    } else {
        u8 rule_idx = squadstidyeventlist_step_54((s8)anim_state, 0);

        selected_idx = (rule_idx == JFG_SQUADDIE_ANIM_NONE_U8) ? -1 : (s32)rule_idx;
    }

    if (selected_idx == -1) {
        return 0;
    }

    {
        const Wave7ModsAiJfgSquaddieAnimRule *rule = &anim_rules[selected_idx];

        if (((rule->flags_04 >> 11) & 0x0FU) != 0U) {
            runtime->loop_counter_56 = (s8)(rule->secondary_state_03 & 0x7FU);
        }
    }

    if (selected_idx != (s32)runtime->anim_idx_19) {
        squadstidyeventlist_step_55(selected_idx, anim_state, 1);
    }

    runtime->anim_slot_4B = (u8)anim_slot;
    return 0;
}
