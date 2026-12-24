/* Jet Force Gemini smart squadron pathfinding, record selection, and high-level squadron AI controller. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b11.h"

static void jfgSetSmartModeIdle(JfgSmartSquadState *squad_state, JfgSmartNavState *nav) {
    nav->flags_03 &= (u8)~JFG_SMART_NAV_FLAG3_ACTIVE;
    nav->flags_03 |= JFG_SMART_NAV_FLAG3_IDLE;
    squad_state->squad_mode_a = JFG_SMART_MODE_IDLE;
    squad_state->squad_mode_b = JFG_SMART_MODE_IDLE;
}

void FindBestPathInRegion(OpaquePtr obj_raw, s16 start_x, s16 start_z, s16 goal_x, s16 goal_z) {
    JfgSmartObject *obj = obj_raw;
    JfgSmartPathNode *best_path = NULL;
    JfgSmartNavState *nav = NULL;
    s16 hit_x = 0;
    s32 step_count = 0;
    s32 idx = 2;

    memset(jfgGetSmartPathPoolBuf(), 0, JFG_SMART_PATH_POOL_BYTES);
    memset(jfgGetSmartVisitedCacheBuf(), 0, JFG_SMART_VISITED_CACHE_BYTES);
    gMod155_squadroncontrolsmart_bss_5 = jfgGetSmartPathPoolWordAddr();
    gMod155_squadroncontrolsmart_bss_6 = JFG_SMART_SEARCH_GEN_INIT;
    gMod155_squadroncontrolsmart_bss_8 = 0;

    best_path = jfgSmartPathFromS32Ptr(
        squadroncontrolsmart_step_16(start_x, start_z, goal_x, goal_z));
    if (best_path == NULL) {
        JfgSmartMemberState *member_state = jfgGetSmartMemberState();

        member_state->dest_pos.x = (f32)start_x;
        member_state->dest_pos.y = obj->pos.y;
        member_state->dest_pos.z = (f32)start_z;
        return;
    }

    gMod155_squadroncontrolsmart_bss_6--;
    step_count = (s32)best_path->step_count;
    idx = 2;

    if (step_count >= 3) {
        while (idx < step_count) {
            if (DoesLineCrossRegion((f32)start_x, (f32)start_z,
                                    (f32)best_path->x[idx], (f32)best_path->z[idx],
                                    (u32)gMod155_squadroncontrolsmart_bss_18,
                                    &hit_x, -1, 0xFFU) != 0) {
                s32 dz = (s32)hit_x - (s32)best_path->z[idx];
                s32 dx = (s32)hit_x - (s32)best_path->x[idx];
                u32 snap_metric = (u32)(dz * dx) * 2U;

                if (snap_metric >= JFG_SMART_LOS_SNAP_DIST_THRESHOLD) {
                    break;
                }
            }
            idx++;
        }
    }

    if (best_path->edge_ids[idx - 1] != 0xFFU) {
        squadroncontrolsmart_step_13(&best_path->x[idx - 1], &best_path->z[idx - 1],
                                     best_path->edge_ids[idx - 1],
                                     best_path->region_ids[idx - 1]);
    }

    nav = jfgGetSmartNavState();
    nav->dest_x = best_path->x[idx - 1];
    nav->dest_z = best_path->z[idx - 1];
}

void squadroncontrolsmart_step_17(OpaquePtr record_raw, s16 fallback_x, s16 fallback_z,
                                  s16 *out_x, s16 *out_z) {
    Wave7ModsAiJfgSquadSmartRecord *record = record_raw;

    if (record != NULL) {
        JfgSmartNavState *nav = jfgGetSmartNavState();

        record->flags_10 = gMod155_squadroncontrolsmart_bss_20;
        nav->record_id = record->param4;
        *out_x = record->x0;
        *out_z = record->z0;
        return;
    }

    *out_x = fallback_x;
    *out_z = fallback_z;
}

void squadroncontrolsmart_step_18(s16 fallback_x, s16 fallback_z, s16 *out_x, s16 *out_z) {
    JfgSmartObject *squaddie = jfgGetSmartSquaddieObj();
    s32 record_count = gMod155_squadroncontrolsmart_data_1;
    Wave7ModsAiJfgSquadSmartRecord *records = jfgGetSquadSmartRecords();
    Wave7ModsAiJfgSquadSmartRecord *best_record = NULL;
    u32 best_dist_sq = 0xFFFFFFFFU;
    s16 sq_x = (s16)(s32)squaddie->pos.x;
    s16 sq_z = (s16)(s32)squaddie->pos.z;
    s32 i = 0;

    for (i = 0; i < record_count; i++) {
        s32 dx = sq_x - records[i].x0;
        s32 dz = sq_z - records[i].z0;
        u32 dist_sq = (u32)((dx * dx) + (dz * dz));

        if ((dist_sq < best_dist_sq) && (squadroncontrolsmart_step_8(&records[i]) != 0)) {
            best_dist_sq = dist_sq;
            best_record = &records[i];
        }
    }

    squadroncontrolsmart_step_17(best_record, fallback_x, fallback_z, out_x, out_z);
}

OpaquePtr squadroncontrolsmart_step_19(s16 fallback_x, s16 fallback_z, s16 *out_x, s16 *out_z) {
    JfgSmartObject *squaddie = jfgGetSmartSquaddieObj();
    Wave7ModsAiJfgSquadSmartRecord *current_record = jfgGetCurrentSmartRecord();
    Wave7ModsAiJfgSquadSmartRecord *records = jfgGetSquadSmartRecords();
    Wave7ModsAiJfgSquadSmartRecord *best_record = NULL;
    s32 record_count = gMod155_squadroncontrolsmart_data_1;
    s32 sq_x = (s32)squaddie->pos.x;
    s32 sq_z = (s32)squaddie->pos.z;
    u32 best_dist_sq = 0xFFFFFFFFU;
    u32 best_timestamp = 0;
    s16 ref_x = (s16)gMod155_squadroncontrolsmart_bss_11;
    s16 ref_z = (s16)gMod155_squadroncontrolsmart_bss_12;
    s32 i = 0;

    if (current_record != NULL) {
        best_timestamp = current_record->timestamp;
    }

    for (i = 0; i < record_count; i++) {
        if ((&records[i] != current_record) && (records[i].timestamp < best_timestamp)) {
            s32 dx = sq_x - records[i].x0;
            s32 dz = sq_z - records[i].z0;
            u32 dist_sq = (u32)((dx * dx) + (dz * dz));

            if ((dist_sq < best_dist_sq) && (squadroncontrolsmart_step_8(&records[i]) != 0)) {
                s16 sq_angle = (s16)Arctanf((f32)(sq_z - ref_z), (f32)(sq_x - ref_x));
                s16 rec_angle = (s16)Arctanf((f32)(records[i].z0 - ref_z),
                                             (f32)(records[i].x0 - ref_x));
                s16 diff = (s16)mathDiffAngle(sq_angle, rec_angle);

                if ((diff < JFG_SMART_RETREAT_ANGLE_POS) || (diff >= JFG_SMART_RETREAT_ANGLE_NEG)) {
                    best_timestamp = records[i].timestamp;
                    best_dist_sq = dist_sq;
                    best_record = &records[i];
                }
            }
        }
    }

    squadroncontrolsmart_step_17(best_record, fallback_x, fallback_z, out_x, out_z);
    return best_record;
}

OpaquePtr squadroncontrolsmart_step_20(s16 fallback_x, s16 fallback_z, s16 *out_x, s16 *out_z) {
    s32 record_count = gMod155_squadroncontrolsmart_data_1;
    Wave7ModsAiJfgSquadSmartRecord *records = jfgGetSquadSmartRecords();
    Wave7ModsAiJfgSquadSmartRecord *best_record = NULL;
    u32 max_timestamp = 0;
    s32 i = 0;

    for (i = 0; i < record_count; i++) {
        if ((max_timestamp < records[i].timestamp) &&
            (squadroncontrolsmart_step_8(&records[i]) != 0)) {
            max_timestamp = records[i].timestamp;
            best_record = &records[i];
        }
    }

    squadroncontrolsmart_step_17(best_record, fallback_x, fallback_z, out_x, out_z);
    return best_record;
}

void SquadronControlSmart(OpaquePtr squad_obj_raw) {
    JfgSmartObject *squad_obj = squad_obj_raw;
    JfgSmartSquadState *squad_state = jfgGetObjSquadState(squad_obj);
    JfgSmartObject *member = NULL;
    JfgSmartBaddyData *baddy_data = NULL;
    JfgSmartMemberState *cur_member_state = NULL;
    s32 all_ok = 1;

    if (squad_state->update_timer != 0U) {
        squad_state->update_timer--;
        return;
    }

    member = squad_state->member_head;
    if (member != NULL) {
        baddy_data = jfgGetSmartBaddyData(member);
        while (member != NULL) {
            JfgSmartNavState *nav = NULL;

            squadroncontrolsmart_step_7(member, 0);
            nav = jfgGetSmartNavState();
            cur_member_state = jfgGetSmartMemberState();
            if (((nav->flags_03 & JFG_SMART_NAV_FLAG3_IDLE) == 0U) &&
                (cur_member_state->mission_id == 0U)) {
                all_ok = 0;
                break;
            }
            member = cur_member_state->next_member;
        }
    }

    cur_member_state = jfgGetSmartMemberState();
    if ((cur_member_state->flags_00 & JFG_SMART_MEMBER_FLAG0_DEAD_OR_OFF) != 0) {
        if (all_ok != 0) {
            cur_member_state->nav_state->flags_03 |= JFG_SMART_NAV_FLAG3_ACTIVE;
            cur_member_state->nav_state->flags_03 &= (u8)~JFG_SMART_NAV_FLAG3_IDLE;
        }
        if (cur_member_state->target_obj != NULL) {
            if (cur_member_state->target_obj->obj_type == JFG_SMART_OBJ_TYPE_PLAYER) {
                if ((cur_member_state->flags_04 & JFG_SMART_MEMBER_FLAG4_ENGAGED) != 0U) {
                    squad_state->squad_mode_a = JFG_SMART_MODE_ENGAGE;
                    return;
                }
                jfgSetSmartModeIdle(squad_state, cur_member_state->nav_state);
                return;
            }
            squad_state->squad_mode_a = JFG_SMART_MODE_COMBAT_ALT;
            return;
        }
        jfgSetSmartModeIdle(squad_state, cur_member_state->nav_state);
        return;
    }

    if ((baddy_data != NULL) && ((baddy_data->flags_24 & JFG_SMART_BADDY_FLAG24_AGGRO) != 0)) {
        if (all_ok != 0) {
            cur_member_state->nav_state->flags_03 |= JFG_SMART_NAV_FLAG3_ACTIVE;
            cur_member_state->nav_state->flags_03 &= (u8)~JFG_SMART_NAV_FLAG3_IDLE;
        }
        if ((cur_member_state->target_obj != NULL) &&
            ((cur_member_state->flags_04 & JFG_SMART_MEMBER_FLAG4_ENGAGED) != 0U)) {
            squad_state->squad_mode_a = JFG_SMART_MODE_ENGAGE;
            return;
        }
        jfgSetSmartModeIdle(squad_state, cur_member_state->nav_state);
        return;
    }

    if (squad_state->squad_type == JFG_SMART_SQUAD_TYPE_ESCORT) {
        JfgSmartObject *iter_obj = squad_state->member_head;
        s32 found_actor = 0;
        s32 no_targets = 1;

        while (iter_obj != NULL) {
            JfgSmartMemberState *iter_state = jfgGetObjMemberState(iter_obj);
            JfgSmartObject *iter_target = iter_state->target_obj;

            if (iter_target != NULL) {
                no_targets = 0;
                if (iter_target->obj_type == JFG_SMART_OBJ_TYPE_ACTOR) {
                    JfgSmartNavState *iter_nav = iter_state->nav_state;

                    found_actor = 1;
                    if ((iter_nav->flags_03 & JFG_SMART_NAV_FLAG3_IDLE) != 0U) {
                        iter_nav->flags_03 |= JFG_SMART_NAV_FLAG3_ACTIVE;
                        iter_nav->flags_03 &= (u8)~JFG_SMART_NAV_FLAG3_IDLE;
                    }
                }
            }
            iter_obj = iter_state->next_member;
        }

        if (found_actor != 0) {
            squad_state->squad_mode_a = JFG_SMART_MODE_ENGAGE;
            squad_state->squad_mode_b = JFG_SMART_MODE_ENGAGE;
            return;
        }
        if (no_targets != 0) {
            jfgSetSmartModeIdle(squad_state, cur_member_state->nav_state);
            return;
        }
    }

    if (all_ok != 0) {
        JfgSmartObject *iter_obj = squad_state->member_head;
        s32 active_wing = 0;

        squad_state->flags_28 ^= JFG_SMART_SQUAD_FLAG28_ALT_WING;
        if ((squad_state->flags_28 & JFG_SMART_SQUAD_FLAG28_ALT_WING) != 0U) {
            squad_state->squad_mode_a = JFG_SMART_MODE_WING_ATTACK;
            squad_state->squad_mode_b = JFG_SMART_MODE_WING_FOLLOW;
            active_wing = 0;
        } else {
            squad_state->squad_mode_b = JFG_SMART_MODE_WING_ATTACK;
            squad_state->squad_mode_a = JFG_SMART_MODE_WING_FOLLOW;
            active_wing = 1;
        }

        while (iter_obj != NULL) {
            JfgSmartMemberState *iter_state = jfgGetObjMemberState(iter_obj);
            JfgSmartNavState *iter_nav = iter_state->nav_state;

            if (active_wing == ((s32)iter_state->member_idx & 1)) {
                iter_nav->flags_03 |= JFG_SMART_NAV_FLAG3_ACTIVE;
                iter_nav->timer_01 = (s8)objTvTimes(
                    mathRnd(JFG_SMART_RND_TIMER_MIN, JFG_SMART_RND_TIMER_MAX));
            }
            iter_nav->flags_03 &= (u8)~JFG_SMART_NAV_FLAG3_IDLE;
            iter_obj = iter_state->next_member;
        }

        if (baddy_data != NULL) {
            squad_state->update_timer = baddy_data->update_timer_2E;
        } else {
            squad_state->update_timer = JFG_SMART_FALLBACK_TIMER_TICKS;
        }
    }
}
