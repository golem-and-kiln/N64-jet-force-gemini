/* Squaddie mission priority arbitration, mission reset, anim flag lookup, and anim rule lookup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b14.h"

s32 TryToSetMission(s32 owner_id, s32 mission_id, u8 mission_arg_a, u8 mission_arg_b, u8 mission_arg_c) {
    const JfgB14SquadData12Block *data12 = jfgB14SquadData12();
    s32 allowed_mask = data12->mission_override_masks[mission_id];
    JfgB14SquaddieState *runtime = jfgB14CurrentSquaddieState();
    u8 cur_mission = 0U;

    if ((((1 << (mission_id & 31)) & JFG_B14_MISSION_HIGH_MASK) != 0) &&
        ((s32)jfgB14SquadCtrlFlags()->ctrl_level_2B >= JFG_B14_CTRL_HIGH_LIMIT)) {
        return 0;
    }

    if ((jfgB14GetBaddyTypeIdx() == JFG_B14_FLOPSY_DOG_BADDY_IDX) &&
        (FlopsyDogCheckPriority(mission_id) == 0)) {
        return 0;
    }

    cur_mission = runtime->mission_id_1A;
    if ((mission_id != (s32)cur_mission) && (((1 << (cur_mission & 31)) & allowed_mask) != 0)) {
        runtime->mission_owner_0B = (u8)owner_id;
        runtime->mission_id_1A = (u8)mission_id;
        runtime->substate_1B = 1U;
        runtime->param_50 = mission_arg_a;
        runtime->param_51 = mission_arg_b;
        runtime->param_52 = mission_arg_c;
        return 1;
    }

    return 0;
}

void ClearMissionFields(s32 owner_id, s8 param_flag) {
    JfgB14SquaddieState *runtime = jfgB14CurrentSquaddieState();

    if ((owner_id == JFG_B14_MISSION_OWNER_FORCE_CLEAR) ||
        (owner_id == (s32)runtime->mission_owner_0B)) {
        runtime->mission_id_1A = 0U;
        runtime->substate_1B = 0U;
        runtime->mission_owner_0B = 0U;
        runtime->dest_extra_tag_4A = param_flag;
    }
}

s32 squadstidyeventlist_step_51(s32 anim_flag_idx) {
    JfgB14SquaddieState *runtime = jfgB14CurrentSquaddieState();
    const JfgB14SquadData12Block *data12 = jfgB14SquadData12();

    return (1 << (runtime->anim_slot_4B & 31)) & (s32)data12->mission_anim_masks[anim_flag_idx];
}

s32 GetAnimData(OpaquePtr actor_raw) {
    JfgB14SquadObj *actor = actor_raw;
    JfgB14SquaddieState *state = jfgB14SquaddieStateOf(actor);
    JfgB14SquadObj *leader = NULL;
    const JfgB14AnimRule *rules = NULL;
    const JfgB14AnimRule *selected_rule = NULL;

    if (state == NULL) {
        return 0;
    }

    leader = state->leader_obj_24;
    rules = jfgB14AnimRules();
    selected_rule = rules;

    if (leader != NULL) {
        JfgB14SquadronState *leader_state = jfgB14SquadronStateOf(leader);
        s32 baddy_idx = BaddyTypeToIndex((s32)leader_state->baddy_type_2C);
        const JfgB14AnimGroup *groups = jfgB14AnimGroups();
        u16 start_idx = groups[baddy_idx].start_idx;

        selected_rule = &rules[(u32)start_idx + (u32)state->anim_id_19];
    }

    return jfgB14AnimRuleToWord(selected_rule);
}
