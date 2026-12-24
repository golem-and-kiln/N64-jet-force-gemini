/* Squadron formation positioning, smooth acceleration, target locking, and throw elevation utilities. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b19.h"

static void jfgWriteVec3Outputs(f32 *out_x, f32 *out_y, f32 *out_z, const Vec3f *src) {
    *out_x = src->x;
    *out_y = src->y;
    *out_z = src->z;
}

static s32 jfgAlternatingSlotOffset(s32 index) {
    s32 sign = ((index & 1) != 0) ? 1 : -1;

    return sign * ((index + 1) >> 1);
}

static void jfgComputeRingPosition(s32 count, u8 spacing, f32 divisor, s32 slot_index, f32 *out_x, f32 *out_z) {
    f32 radius = (f32)(count * (s32)spacing) / divisor;
    s32 angle = (0x10000 / count) * slot_index;

    if (radius < JFG_CIRCLE_MIN_RADIUS) {
        radius = JFG_CIRCLE_MIN_RADIUS;
    }

    *out_x = Sinf((u32)angle) * radius;
    *out_z = Cosf(angle) * radius;
}

static JfgSquadMemberObj *jfgFindFormationLeader(
    const Wave7ModsAiJfgSquadronStateV3 *squad_state,
    s32 slot_index,
    JfgSquadMemberObj *member_obj
) {
    Wave7ModsAiJfgSquadMemberStateV2 *member_state = member_obj->state_68;
    s32 remaining = (s32)squad_state->squad_count - 1;

    if (remaining == 0) {
        return member_obj;
    }

    remaining--;
    for (;;) {
        if (slot_index == (s32)member_state->formation_slot) {
            return member_obj;
        }
        member_obj = member_state->next_member;
        if (member_obj == NULL) {
            return NULL;
        }
        member_state = member_obj->state_68;
        if (remaining == 0) {
            return member_obj;
        }
        remaining--;
    }
}

static u16 jfgApplyFormationBehaviour(
    const Wave7ModsAiJfgSquadronStateV3 *squad_state,
    JfgSquadMemberObj *leader_obj,
    u8 behaviour,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z,
    s32 *handled
) {
    Wave7ModsAiJfgSquadMemberStateV2 *leader_state = leader_obj->state_68;
    JfgSquadMemberObj *target_obj = jfgSquadTargetObj();

    *handled = 1;
    leader_state->flags_03 &= (u8)~JFG_SQUAD_FLAG3_AT_FORMATION;

    if ((s32)leader_state->anim_slot >= JFG_SQUAD_ANIM_HOLD_THRESHOLD) {
        JfgSquadMemberObj *active_squaddie = jfgActiveSquaddieObj();

        jfgWriteVec3Outputs(out_x, out_y, out_z, &leader_obj->pos);
        leader_state->flags_03 |= JFG_SQUAD_FLAG3_AT_FORMATION;
        active_squaddie->vel.x = 0.0f;
        active_squaddie->vel.z = 0.0f;
        return 0;
    }

    switch ((s32)behaviour) {
    case JFG_BEHAVIOUR_HOLD_POS_9:
    case JFG_BEHAVIOUR_HOLD_POS_10:
    case JFG_BEHAVIOUR_HOLD_POS_11:
    case JFG_BEHAVIOUR_HOLD_POS_14:
    case JFG_BEHAVIOUR_HOLD_POS_15:
    case JFG_BEHAVIOUR_HOLD_POS_33:
        jfgWriteVec3Outputs(out_x, out_y, out_z, &leader_obj->pos);
        leader_state->flags_03 |= JFG_SQUAD_FLAG3_AT_FORMATION;
        return 0;

    case JFG_BEHAVIOUR_FOLLOW_TARGET_A:
    case JFG_BEHAVIOUR_FOLLOW_TARGET_B:
        jfgWriteVec3Outputs(out_x, out_y, out_z, &target_obj->pos);
        return 0;

    case JFG_BEHAVIOUR_MIRROR_TARGET:
        *out_x = leader_obj->pos.x - (target_obj->pos.x - leader_obj->pos.x);
        *out_y = leader_obj->pos.y - (target_obj->pos.y - leader_obj->pos.y);
        *out_z = leader_obj->pos.z - (target_obj->pos.z - leader_obj->pos.z);
        if ((leader_state->flags_01 & JFG_SQUAD_FLAG1_LOCKED) == 0U) {
            u8 next_flags = (u8)(leader_state->flags_01 | JFG_SQUAD_FLAG1_BIT04);

            leader_state->flags_01 = next_flags;
            leader_state->flags_01 = (u8)(next_flags | JFG_SQUAD_FLAG1_LOCKED);
            leader_state->member_flag_17 = 0;
        }
        return 0;

    case JFG_BEHAVIOUR_SPIDER_PATROL:
        squadstidyeventlist_step_62();
        jfgWriteVec3Outputs(out_x, out_y, out_z, &leader_state->target_pos);
        return 0;

    case JFG_BEHAVIOUR_CUSTOM_MOVER: {
        u16 mover_ret = squad_state->squad_type;

        switch (mover_ret) {
        case JFG_SQUAD_TYPE_SPIDER:
            mover_ret = (u16)SpiderMover(leader_obj);
            break;
        case JFG_SQUAD_TYPE_DRAGONFLY:
            mover_ret = (u16)DragonflyMover(leader_obj);
            break;
        case JFG_SQUAD_TYPE_FLOPSY_DOG:
            mover_ret = (u16)FlopsyDogMover(leader_obj);
            break;
        case JFG_SQUAD_TYPE_ANT_SHIP:
            mover_ret = (u16)AntShipMover(leader_obj);
            break;
        case JFG_SQUAD_TYPE_GALAXIAN_BATS:
            mover_ret = (u16)GalaxianBatsMover(leader_obj);
            break;
        default:
            break;
        }
        jfgWriteVec3Outputs(out_x, out_y, out_z, &leader_state->target_pos);
        return mover_ret;
    }

    case JFG_BEHAVIOUR_FLOATER_MOVER: {
        u16 floater_ret = (u16)FloaterMover(leader_obj);

        jfgWriteVec3Outputs(out_x, out_y, out_z, &leader_state->target_pos);
        return floater_ret;
    }

    case JFG_BEHAVIOUR_SMART_MOVER: {
        u16 smart_ret = (u16)SmartMover(leader_obj, 0);

        jfgWriteVec3Outputs(out_x, out_y, out_z, &leader_state->target_pos);
        return smart_ret;
    }

    default:
        *handled = 0;
        return 0;
    }
}

u16 squadsGetFormationPosition(
    OpaquePtr squadron_raw,
    s32 slot_index,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z
) {
    JfgSquadronObj *squadron = squadron_raw;
    Wave7ModsAiJfgSquadronStateV3 *squad_state = squadron->state_68;
    JfgSquadMemberObj *leader_obj = squad_state->leader_obj;
    s32 sin_yaw = mathSin((u32)(s32)squadron->rot_x) >> 8;
    /* TODO: game_api.h types mathCos return as f32; binary returns Q16 s32. */
    s32 cos_yaw = ((s32)mathCos((s32)squadron->rot_x)) >> 8;
    u8 formation_type = 0;
    u8 spacing = 0;
    u8 behaviour = 0;

    GetFormationInfo(squadron, &formation_type, &spacing, &behaviour);

    if ((leader_obj != NULL) && ((leader_obj->state_68->flags_00 & JFG_SQUAD_FLAG0_INACTIVE) == 0U)) {
        JfgSquadMemberObj *member = jfgFindFormationLeader(squad_state, slot_index, leader_obj);
        s32 handled = 0;
        u16 behaviour_ret;

        if (member == NULL) {
            return 0;
        }

        behaviour_ret = jfgApplyFormationBehaviour(
            squad_state,
            member,
            behaviour,
            out_x,
            out_y,
            out_z,
            &handled
        );
        if (handled != 0) {
            return behaviour_ret;
        }
    }

    *out_x = 0.0f;
    *out_y = 0.0f;
    *out_z = 0.0f;

    switch ((s32)formation_type) {
    case JFG_FORMATION_COLUMN:
        *out_x = (f32)(((s32)spacing * sin_yaw * slot_index) >> 8);
        *out_z = (f32)(((s32)spacing * cos_yaw * slot_index) >> 8);
        break;

    case JFG_FORMATION_GRID: {
        s32 grid_cols = (s32)sqrtf((f32)squad_state->member_count);

        if (grid_cols != 0) {
            s32 row = slot_index / grid_cols;
            s32 col = slot_index % grid_cols;
            s32 lateral_idx = jfgAlternatingSlotOffset(row);
            s32 step = (s32)spacing;

            *out_x = (f32)(((step * cos_yaw * lateral_idx) >> 8) + ((sin_yaw * step * col) >> 7));
            *out_z = (f32)((((-sin_yaw) * step * lateral_idx) >> 8) + ((cos_yaw * step * col) >> 7));
        }
        break;
    }

    case JFG_FORMATION_LINE: {
        s32 lateral_idx = jfgAlternatingSlotOffset(slot_index);
        s32 step = (s32)spacing;

        *out_x = (f32)((step * cos_yaw * lateral_idx) >> 8);
        *out_z = (f32)(((-sin_yaw) * step * lateral_idx) >> 8);
        break;
    }

    case JFG_FORMATION_WEDGE: {
        s32 lateral_idx = jfgAlternatingSlotOffset(slot_index);
        s32 step = (s32)spacing;

        *out_x = (f32)(((step * cos_yaw * lateral_idx) >> 8) + ((sin_yaw * step * slot_index) >> 10));
        *out_z = (f32)((((-sin_yaw) * step * lateral_idx) >> 8) + ((cos_yaw * step * slot_index) >> 10));
        break;
    }

    case JFG_FORMATION_RING: {
        s32 angle = (0xFFFF / (s32)squad_state->member_count) * slot_index;
        f32 radius = (f32)((s32)spacing * 4);

        *out_x = Sinf((u32)angle) * radius;
        *out_z = Cosf(angle) * radius;
        break;
    }

    case JFG_FORMATION_CIRCLE_A:
    case JFG_FORMATION_CIRCLE_B:
        jfgComputeRingPosition(
            (s32)squad_state->squad_count,
            spacing,
            gMod003_squadstidyeventlist_data_23,
            slot_index,
            out_x,
            out_z
        );
        break;

    case JFG_FORMATION_RING_OFFSET:
        jfgComputeRingPosition(
            (s32)squad_state->squad_count - 1,
            spacing,
            gMod003_squadstidyeventlist_data_24,
            slot_index,
            out_x,
            out_z
        );
        break;

    case JFG_FORMATION_STACK_GRID: {
        s32 grid_cols = (s32)sqrtf((f32)squad_state->member_count);

        if (grid_cols != 0) {
            s32 row = slot_index / grid_cols;
            s32 col = slot_index % grid_cols;
            s32 lateral_idx = jfgAlternatingSlotOffset(row);
            s32 step = (s32)spacing;

            *out_x = (f32)((step * cos_yaw * lateral_idx) >> 8);
            *out_y = (f32)(step * col);
            *out_z = (f32)(((-sin_yaw) * step * lateral_idx) >> 8);
        }
        break;
    }

    case JFG_FORMATION_VERTICAL:
        *out_y = (f32)((s32)spacing * slot_index);
        break;

    default:
        break;
    }

    *out_x += squad_state->offset_pos.x;
    *out_y += squad_state->offset_pos.y;
    *out_z += squad_state->offset_pos.z;
    return 0;
}

f32 squadstidyeventlist_step_63(f32 current, f32 target, f32 velocity, f32 max_accel) {
    f32 delta = ((target - current) * gMod003_squadstidyeventlist_data_25) - velocity;
    f32 neg_max = -max_accel;

    if (delta > max_accel) {
        delta = max_accel;
    }
    if (delta < neg_max) {
        delta = neg_max;
    }
    return delta;
}

f32 GetSmoothAcceleration(s32 dist, f32 vel, f32 accel) {
    s32 is_neg = (dist < 0);
    f32 stop_dist = 0.0f;
    f32 stop_vel = 0.0f;
    f32 dist_f;
    f32 next_vel;

    if (is_neg != 0) {
        dist = -dist;
        vel = -vel;
    }

    if (vel < 0.0f) {
        return (is_neg != 0) ? -accel : accel;
    }

    dist_f = (f32)dist;
    do {
        stop_vel += accel;
        stop_dist += stop_vel;
    } while ((stop_dist + stop_vel) < dist_f);

    if ((dist_f <= accel) && (vel <= accel) &&
        (((dist >= 0) && (vel >= 0.0f)) || ((dist <= 0) && (vel <= 0.0f)))) {
        next_vel = 0.0f;
    } else {
        f32 prev_stop_vel = stop_vel - accel;
        f32 vel_up = vel + accel;

        if (vel_up <= prev_stop_vel) {
            next_vel = vel_up;
        } else {
            f32 vel_down = vel - accel;

            if (vel_down < stop_vel) {
                next_vel = (stop_vel == accel) ? accel : prev_stop_vel;
            } else {
                next_vel = (vel_down == 0.0f) ? accel : vel_down;
            }
        }
    }

    if (is_neg != 0) {
        next_vel = -next_vel;
        vel = -vel;
    }

    return next_vel - vel;
}

OpaquePtr squadstidyeventlist_step_64(OpaquePtr squadron_raw) {
    JfgSquadronObj *squadron = squadron_raw;
    Wave7ModsAiJfgSquadronStateV3 *squad_state = squadron->state_68;
    u8 target_slot = squad_state->squad_count;
    JfgSquadMemberObj *member_obj = squad_state->leader_obj;
    s32 remaining;

    if (member_obj == NULL) {
        return NULL;
    }

    if (target_slot == 0U) {
        return member_obj;
    }

    remaining = (s32)target_slot - 1;
    for (;;) {
        Wave7ModsAiJfgSquadMemberStateV2 *member_state = member_obj->state_68;
        JfgSquadMemberObj *next_obj;

        if (target_slot == member_state->formation_slot) {
            return member_obj;
        }

        next_obj = member_state->next_member;
        if (next_obj == NULL) {
            return member_obj;
        }

        member_obj = next_obj;
        if (remaining == 0) {
            return member_obj;
        }
        remaining--;
    }
}

s32 GetLockObject(s32 pos_z_bits, s32 lock_mode, u8 squad_id, u8 member_id) {
    /*
     * TODO: binary passes (f32 x, f32 y) in $f12/$f14 through to objGetClosestClass;
     * game_api.h omits those two leading float parameters from GetLockObject.
     */
    switch (lock_mode) {
    case JFG_LOCK_MODE_CLOSEST_CLASS:
        return jfgObjHandleToWord(
            objGetClosestClass(0.0f, 0.0f, Jfg_BitwiseF32((u32)pos_z_bits), JFG_LOCK_TARGET_CLASS)
        );
    case JFG_LOCK_MODE_SQUADDIE:
        return jfgObjHandleToWord(
            GetSquaddieFromIdentifiers((s16)(squad_id + 1U), (s16)member_id)
        );
    default:
        return 0;
    }
}

s16 GetThrowElevation(
    f32 src_x,
    f32 src_y,
    f32 src_z,
    f32 dst_x,
    f32 dst_y,
    f32 dst_z,
    f32 speed,
    f32 gravity,
    s32 use_high_arc
) {
    f32 dx = src_x - dst_x;
    f32 dz = src_z - dst_z;
    f32 horiz_dist = sqrtf((dx * dx) + (dz * dz));
    f32 dy = (dst_y - src_y) - JFG_THROW_HEIGHT_OFFSET;
    f32 term_b = (dy * gravity) + (speed * speed);
    f32 b_sq = term_b * term_b;
    f32 dy_sq = dy * dy;
    f32 disc_sub = gravity * gravity * ((horiz_dist * horiz_dist) + dy_sq);
    s16 angles[2] = {0, 0};
    s32 solution_count = 0;

    if (disc_sub <= b_sq) {
        f32 disc_sqrt = sqrtf(b_sq - disc_sub);
        f32 denom = 2.0f * ((dy_sq / (horiz_dist * horiz_dist)) + 1.0f);
        s32 sign_idx;

        for (sign_idx = 1; sign_idx >= 0; sign_idx--) {
            f32 signed_disc = (sign_idx != 0) ? disc_sqrt : -disc_sqrt;
            f32 vx_sq = (signed_disc + term_b) / denom;

            if (vx_sq >= 0.0f) {
                f32 vx = sqrtf(vx_sq);

                if (horiz_dist < 0.0f) {
                    vx = -vx;
                }
                angles[solution_count] = (s16)Arctanf(
                    ((dy / horiz_dist) * vx) - ((gravity * horiz_dist) / (2.0f * vx)),
                    vx
                );
                solution_count++;
            }
        }
    }

    if (solution_count == 1) {
        return angles[0];
    }

    if (solution_count == 2) {
        if (angles[0] < angles[1]) {
            return (use_high_arc != 0) ? angles[1] : angles[0];
        }
        return (use_high_arc != 0) ? angles[0] : angles[1];
    }

    return JFG_THROW_DEFAULT_ELEVATION;
}
