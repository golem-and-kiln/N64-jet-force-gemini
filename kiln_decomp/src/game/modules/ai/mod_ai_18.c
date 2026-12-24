/* Smart squadron AI movement steering, facing control, and player visibility tracking. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b12.h"

s32 SmartMover(OpaquePtr obj_raw, s32 mode) {
    JfgSmartObj *obj = obj_raw;
    f32 cur_x = obj->pos.x;
    f32 cur_z = obj->pos.z;
    JfgSmartCtrlState *ctrl_state;
    Wave7ModsAiJfgSmartBaddyData *baddy_data;
    JfgSmartLeaderState *leader_state;
    Wave7ModsAiJfgSmartNavState *nav_state;
    JfgSmartAiRegion *region;
    JfgSmartAiRegion *sub_region;
    OpaquePtr region_opaque;
    s16 target_x;
    s16 target_z;
    u32 dist_to_wp_sq;
    u32 state_flags;

    if (squadroncontrolsmart_step_7(obj_raw, 1) == 0) {
        return 0;
    }

    ctrl_state = jfgGetSmartCtrlState();
    baddy_data = jfgGetSmartBaddyData();
    state_flags = (u32)ctrl_state->flags_00;

    if (((state_flags & JFG_SMART_CTRL_STATE_MASK) != 0U) &&
        ((baddy_data->flags_24 & JFG_SMART_CTRL_BADDY_OVERRIDE) == 0U) &&
        ((state_flags & JFG_SMART_CTRL_FORCE_BIT) == 0U)) {
        return 0;
    }

    if (ctrl_state->target_obj != NULL) {
        target_x = (s16)(s32)ctrl_state->target_obj->pos.x;
        target_z = (s16)(s32)ctrl_state->target_obj->pos.z;
    } else {
        target_x = (s16)(s32)obj->pos.x;
        target_z = (s16)(s32)obj->pos.z;
    }

    if (mode == 0) {
        leader_state = jfgGetSmartLeaderState();
        if ((ctrl_state->formation_slot_15 & 1U) == 0U) {
            mode = (s32)leader_state->mode_even_38;
        } else {
            mode = (s32)leader_state->mode_odd_39;
        }
    }

    nav_state = jfgGetSmartNavState();
    nav_state->mode_00 = (s8)mode;
    region_opaque = jfgGetSmartCurrentRegionOpaque();

    if (squadroncontrolsmart_step_2(cur_x, cur_z, region_opaque) != 0) {
        nav_state->safe_x_08 = (s16)(s32)cur_x;
        nav_state->safe_z_0A = (s16)(s32)cur_z;
    } else {
        cur_x = (f32)nav_state->safe_x_08;
        cur_z = (f32)nav_state->safe_z_0A;
    }

    squadroncontrolsmart_step_2(cur_x, cur_z, region_opaque);

    switch (mode) {
    case JFG_SW_2:
        if (jfgGetSmartActiveRecord() != NULL) {
            JfgSmartRecord *rec = jfgGetSmartActiveRecord();
            target_x = rec->x1;
            target_z = rec->z1;
        } else {
            target_x = (s16)(s32)obj->pos.x;
            target_z = (s16)(s32)obj->pos.z;
        }
        nav_state->best_dist_sq_18 = 0U;
        break;

    case JFG_SW_3:
        if (((nav_state->flags_03 & JFG_SMART_FLAG_OPEN) != 0U) &&
            (squadroncontrolsmart_step_19((s16)(s32)cur_x,
                                         (s16)(s32)cur_z,
                                         &nav_state->step_x_10,
                                         &nav_state->step_z_12) != NULL)) {
            nav_state->best_dist_sq_18 = JFG_SMART_DIST_INFINITE;
            target_x = nav_state->step_x_10;
            target_z = nav_state->step_z_12;
            break;
        }
        /* fall through to step_18 formation/evade calculation */
    case JFG_SW_1:
        if ((nav_state->flags_03 & JFG_SMART_FLAG_OPEN) != 0U) {
            squadroncontrolsmart_step_18((s16)(s32)cur_x,
                                         (s16)(s32)cur_z,
                                         &nav_state->step_x_10,
                                         &nav_state->step_z_12);
            nav_state->best_dist_sq_18 = JFG_SMART_DIST_INFINITE;
        }
        target_x = nav_state->step_x_10;
        target_z = nav_state->step_z_12;
        break;

    case JFG_SW_4:
        if ((nav_state->flags_03 & JFG_SMART_FLAG_OPEN) != 0U) {
            squadroncontrolsmart_step_20((s16)(s32)cur_x,
                                         (s16)(s32)cur_z,
                                         &nav_state->step_x_10,
                                         &nav_state->step_z_12);
            nav_state->best_dist_sq_18 = JFG_SMART_DIST_INFINITE;
        }
        target_x = nav_state->step_x_10;
        target_z = nav_state->step_z_12;
        break;

    case JFG_SW_5:
        if (ctrl_state->target_obj != NULL) {
            if (DoesSquaddieWantToFire(0.0f, 0.0f, (s16)mode) != 0) {
                target_x = (s16)(s32)obj->pos.x;
                target_z = (s16)(s32)obj->pos.z;
            } else {
                JfgSmartObj *target_obj = ctrl_state->target_obj;
                f32 range_sq = GetRangeSquared2D(obj->pos.x,
                                                 obj->pos.z,
                                                 target_obj->pos.x,
                                                 target_obj->pos.z);
                if (gMod155_squadroncontrolsmart_data_2 < range_sq) {
                    target_x = (s16)(s32)target_obj->pos.x;
                    target_z = (s16)(s32)target_obj->pos.z;
                } else {
                    target_x = (s16)(s32)obj->pos.x;
                    target_z = (s16)(s32)obj->pos.z;
                }
            }
        } else {
            target_x = (s16)(s32)obj->pos.x;
            target_z = (s16)(s32)obj->pos.z;
            ctrl_state->flags_07 |= JFG_SMART_FLAGS7_HOLD;
        }
        break;

    case JFG_SW_8:
        target_x = (s16)(s32)obj->pos.x;
        target_z = (s16)(s32)obj->pos.z;
        ctrl_state->flags_07 |= JFG_SMART_FLAGS7_HOLD;
        break;

    default:
        break;
    }

    region = jfgGetSmartCurrentRegion();
    sub_region = region->next;
    while (sub_region != NULL) {
        if (((sub_region->flags & JFG_SMART_REGION_MISSION_FLAG) != 0) &&
            (IsPointInRegion(obj->pos.x, obj->pos.z, sub_region) != 0) &&
            (ctrl_state->mission_type_1A != JFG_SMART_MISSION_ATTACK)) {
            TryToSetMission(2,
                            JFG_SMART_MISSION_ATTACK,
                            sub_region->mission_a_28,
                            sub_region->mission_b_29,
                            sub_region->mission_c_2A);
        }
        sub_region = sub_region->next;
    }

    if ((ctrl_state->status_18 & JFG_SMART_STATUS_BLOCKED) != 0U) {
        nav_state->stuck_ticks_02 = (u8)(nav_state->stuck_ticks_02 + 1U);
        if ((s32)nav_state->stuck_ticks_02 >= JFG_SMART_STUCK_THRESHOLD) {
            target_x = (s16)(s32)obj->pos.x;
            target_z = (s16)(s32)obj->pos.z;
            nav_state->flags_03 |= JFG_SMART_FLAG_ARRIVED;
        }
    } else {
        nav_state->stuck_ticks_02 = 0U;
    }

    if (squadroncontrolsmart_step_2((f32)target_x, (f32)target_z, region_opaque) != 0) {
        nav_state->goal_x_0C = target_x;
        nav_state->goal_z_0E = target_z;
    } else {
        target_x = nav_state->goal_x_0C;
        target_z = nav_state->goal_z_0E;
    }

    dist_to_wp_sq = jfgClampFloatToU32(
        GetRangeSquared2D(cur_x, cur_z, (f32)nav_state->wp_x_14, (f32)nav_state->wp_z_16));

    if (mode != JFG_SW_8) {
        if (((nav_state->flags_03 & JFG_SMART_FLAG_OPEN) != 0U) ||
            (dist_to_wp_sq >= nav_state->best_dist_sq_18) ||
            ((ctrl_state->status_18 & JFG_SMART_STATUS_BLOCKED) != 0U)) {
            nav_state->wp_x_14 = target_x;
            nav_state->wp_z_16 = target_z;
            FindBestPathInRegion(obj_raw, (s16)(s32)cur_x, (s16)(s32)cur_z, nav_state->wp_x_14, nav_state->wp_z_16);
            dist_to_wp_sq = JFG_SMART_DIST_INFINITE;
            nav_state->flags_03 &= (u8)~JFG_SMART_FLAG_OPEN;
        }
    }

    nav_state->best_dist_sq_18 = dist_to_wp_sq;

    if (nav_state->wait_timer_01 != 0U) {
        if ((s32)nav_state->wait_timer_01 < iDeltaTime) {
            nav_state->wait_timer_01 = 0U;
        } else {
            nav_state->wait_timer_01 = (u8)((s32)nav_state->wait_timer_01 - iDeltaTime);
        }
        ctrl_state->dest_pos.x = cur_x;
        ctrl_state->dest_pos.z = cur_z;
        nav_state->best_dist_sq_18 = JFG_SMART_DIST_INFINITE;
    } else if ((nav_state->flags_03 & JFG_SMART_FLAG_ARRIVED) != 0U) {
        ctrl_state->dest_pos.x = cur_x;
        ctrl_state->dest_pos.z = cur_z;
    } else if (GetRangeSquared2D(cur_x, cur_z, (f32)target_x, (f32)target_z) < JFG_SMART_ARRIVAL_DIST_SQ) {
        nav_state->flags_03 |= JFG_SMART_FLAG_ARRIVED;
        ctrl_state->dest_pos.x = cur_x;
        ctrl_state->dest_pos.z = cur_z;
    } else {
        ctrl_state->dest_pos.x = (f32)nav_state->wp_x_14;
        ctrl_state->dest_pos.z = (f32)nav_state->wp_z_16;
    }

    return 0;
}

s16 SmartFacer(OpaquePtr obj_raw, s16 cur_yaw) {
    JfgSmartObj *obj = obj_raw;
    Wave7ModsAiJfgSmartNavState *nav_state;

    squadroncontrolsmart_step_7(obj_raw, 0);
    nav_state = jfgGetSmartNavState();

    if (((nav_state->flags_03 & JFG_SMART_FLAG_ARRIVED) != 0U) || (nav_state->wait_timer_01 != 0U)) {
        JfgSmartCtrlState *ctrl_state = jfgGetSmartCtrlState();
        JfgSmartObj *target_obj = ctrl_state->target_obj;

        if ((target_obj != NULL) && (ctrl_state->mission_type_1A != JFG_SMART_MISSION_HOLD_FACE)) {
            return (s16)(-JFG_SMART_ANGLE_QUARTER_TURN -
                         Arctanf(target_obj->pos.z - obj->pos.z,
                                 target_obj->pos.x - obj->pos.x));
        }
    }

    return cur_yaw;
}

void smartPlayerSeen(s16 seen_x, s16 seen_z) {
    gMod155_squadroncontrolsmart_bss_9 = seen_x;
    gMod155_squadroncontrolsmart_bss_10 = seen_z;
}
