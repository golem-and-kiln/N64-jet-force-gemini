/* Squaddie procedural head/torso aiming and detached-part tilt command list builder. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b22.h"

static void jfgEmitTiltPair(s16 **cursor, s16 cmd, s16 value) {
    **cursor = cmd;
    (*cursor)++;
    **cursor = value;
    (*cursor)++;
}

static void jfgStepTiltChannel(s16 *angle, s16 *vel, s16 target, f32 turn_rate) {
    s16 angle_err = (s16)mathDiffAngle((s32)(*angle), (s32)target);
    f32 accel = GetSmoothAcceleration((s32)angle_err, (f32)(*vel), turn_rate);

    *vel = (s16)(s32)((f32)(*vel) + accel);
    *angle = (s16)(s32)((f32)(*angle) + ((f32)((*vel) * iDeltaTime) * 0.5f));
}

static void jfgResetAimChannel(
    s16 *yaw_angle,
    s16 *yaw_vel,
    s16 *pitch_angle,
    s16 *pitch_vel,
    f32 turn_rate,
    u8 joint_idx,
    s16 **tilt_cursor
) {
    s16 cmd = (s16)(((u32)joint_idx * 6U) + JFG_TILT_CMD_YAW_OFFSET);

    jfgStepTiltChannel(yaw_angle, yaw_vel, 0, turn_rate);
    jfgEmitTiltPair(tilt_cursor, cmd, *yaw_angle);

    jfgStepTiltChannel(pitch_angle, pitch_vel, 0, turn_rate);
    /* Binary re-emits yaw command and yaw angle for the pitch slot when resetting. */
    jfgEmitTiltPair(tilt_cursor, cmd, *yaw_angle);
}

static void jfgUpdateAimChannel(
    JfgSquaddieState *squaddie_state,
    const JfgSquadActorObj *squaddie,
    const Vec3f *target_pos,
    const Vec3f *aim_pos,
    s16 *yaw_angle,
    s16 *yaw_vel,
    s16 *pitch_angle,
    s16 *pitch_vel,
    s16 yaw_max,
    s16 yaw_min,
    u8 in_bounds_flag,
    u8 aligned_flag,
    f32 tilt_product,
    f32 turn_rate,
    u8 joint_idx,
    u32 emit_pitch_offset,
    s32 emit_yaw_for_pitch,
    s16 **tilt_cursor
) {
    f32 dx = aim_pos->x - target_pos->x;
    f32 dz = aim_pos->z - target_pos->z;
    f32 xz_dist = sqrtf((dx * dx) + (dz * dz));
    s16 ref_yaw = (s16)(s32)((tilt_product + (f32)squaddie->rot.x) - JFG_TILT_QUARTER_TURN);
    s16 target_yaw = (s16)mathDiffAngle((s32)ref_yaw, (s32)(s16)(-Arctanf(dz, dx)));
    s16 yaw_diff = 0;
    s16 clamped_yaw = target_yaw;
    s16 target_pitch = 0;
    s16 pitch_diff = 0;

    if ((target_yaw < yaw_max) && (yaw_min < target_yaw)) {
        squaddie_state->flags_07 |= in_bounds_flag;
    }

    yaw_diff = (s16)mathDiffAngle((s32)(*yaw_angle), (s32)target_yaw);
    if ((yaw_diff < JFG_TILT_ANGLE_DEADZONE_MAX) && (yaw_diff >= JFG_TILT_ANGLE_DEADZONE_MIN)) {
        squaddie_state->flags_07 |= aligned_flag;
    }

    if (clamped_yaw > yaw_max) {
        clamped_yaw = yaw_max;
    }
    if (clamped_yaw < yaw_min) {
        clamped_yaw = yaw_min;
    }

    jfgStepTiltChannel(yaw_angle, yaw_vel, clamped_yaw, turn_rate);
    jfgEmitTiltPair(
        tilt_cursor,
        (s16)(((u32)joint_idx * 6U) + JFG_TILT_CMD_YAW_OFFSET),
        *yaw_angle
    );

    target_pitch = (s16)(-Arctanf(aim_pos->y - target_pos->y, xz_dist));
    pitch_diff = (s16)mathDiffAngle((s32)(*pitch_angle), (s32)target_pitch);
    if ((pitch_diff >= JFG_TILT_ANGLE_DEADZONE_MAX) || (pitch_diff < JFG_TILT_ANGLE_DEADZONE_MIN)) {
        squaddie_state->flags_07 &= (u8)~aligned_flag;
    }

    if (target_pitch > JFG_TILT_PITCH_MAX) {
        target_pitch = JFG_TILT_PITCH_MAX;
    }
    if (target_pitch < JFG_TILT_PITCH_MIN) {
        target_pitch = JFG_TILT_PITCH_MIN;
    }

    jfgStepTiltChannel(pitch_angle, pitch_vel, target_pitch, turn_rate);
    jfgEmitTiltPair(
        tilt_cursor,
        (s16)(((u32)joint_idx * 6U) + emit_pitch_offset),
        (emit_yaw_for_pitch != 0) ? *yaw_angle : *pitch_angle
    );
}

static void jfgAppendDetachedPartTilts(
    const JfgSquaddieState *squaddie_state,
    const Wave7ModsAiJfgBaddyData *baddy_data,
    s16 **tilt_cursor
) {
    s32 part_bit = 0;

    if (squaddie_state->disabled_parts_mask_5A == 0U) {
        return;
    }

    for (part_bit = 0; part_bit != JFG_TILT_PART_BIT_COUNT; part_bit++) {
        if ((squaddie_state->disabled_parts_mask_5A & (1U << (u32)part_bit)) != 0U) {
            s32 joint_id = -1;
            s32 idx = 0;

            for (idx = (s32)baddy_data->part_count - 1; idx >= 0; idx--) {
                if (part_bit == (s32)baddy_data->parts[idx].bit_idx) {
                    joint_id = (s32)baddy_data->parts[idx].joint_idx;
                }
            }

            if (joint_id != -1) {
                s16 cmd_base = (s16)(joint_id * 6);

                jfgEmitTiltPair(tilt_cursor, (s16)(cmd_base | JFG_TILT_CMD_PART_FLAG), JFG_TILT_CMD_PART_VALUE);
                jfgEmitTiltPair(tilt_cursor, (s16)((cmd_base + 2) | JFG_TILT_CMD_PART_FLAG), JFG_TILT_CMD_PART_VALUE);
                jfgEmitTiltPair(tilt_cursor, (s16)((cmd_base + 4) | JFG_TILT_CMD_PART_FLAG), JFG_TILT_CMD_PART_VALUE);
            }
        }
    }
}

s32 SquaddieGetTiltList(s16 *squaddie_raw) {
    OpaquePtr raw_obj = squaddie_raw;
    JfgSquadActorObj *squaddie = raw_obj;
    JfgSquaddieState *squaddie_state = squaddie->state_68;
    Wave7ModsAiJfgBaddyData *baddy_data = NULL;
    const JfgSquaddieAnimInfo *anim_data = NULL;
    s16 *tilt_list = jfgTiltListBuffer();
    s16 *tilt_cursor = tilt_list;
    f32 tilt_total = 0.0f;
    f32 tilt_weight_a = 0.0f;
    f32 tilt_weight_extra = 0.0f;
    f32 turn_rate = 0.0f;
    s32 extra_tilt = 0;
    s32 max_tilt_sum = 0;
    u32 can_aim = 0U;
    u32 anim_tilt_bits = 0U;

    gMod003_squadstidyeventlist_bss_16 = squaddie;
    gMod003_squadstidyeventlist_bss_17 = squaddie_state;

    if ((squaddie_state->flags_06 & JFG_SQUADDIE_FLAG06_TILT_MODE_MASK) < 2U) {
        *tilt_cursor = JFG_TILT_CMD_END;
        return jfgTiltListToWord(tilt_list);
    }

    if (GetBaddyData(squaddie) == 0) {
        *tilt_cursor = JFG_TILT_CMD_END;
        return jfgTiltListToWord(tilt_list);
    }

    anim_data = jfgGetAnimData(squaddie);
    if (anim_data == NULL) {
        *tilt_cursor = JFG_TILT_CMD_END;
        return jfgTiltListToWord(tilt_list);
    }

    baddy_data = jfgActiveBaddyData();
    squaddie_state = jfgActiveSquaddieState();
    turn_rate = (f32)((s32)baddy_data->turn_accel << (squaddie_state->turn_shift_09 & 31U));

    switch ((s32)jfgGetBaddyTypeIdx()) {
    case JFG_TILT_BADDY_TYPE_ALT_A:
        jfgEmitTiltPair(&tilt_cursor, 0x22, squaddie_state->slot_A8.tilt_val);
        jfgEmitTiltPair(&tilt_cursor, 2, (s16)(-squaddie->rot.x));
        jfgEmitTiltPair(&tilt_cursor, 8, squaddie->rot.x);
        break;

    case JFG_TILT_BADDY_TYPE_ALT_B:
        jfgEmitTiltPair(&tilt_cursor, 2, (s16)(-squaddie->rot.x));
        jfgEmitTiltPair(&tilt_cursor, 8, squaddie->rot.x);
        break;

    case JFG_TILT_BADDY_TYPE_DRAGONFLY:
        jfgDragonflyTilt(squaddie, &tilt_cursor);
        break;

    default:
        break;
    }

    extra_tilt = (anim_data->anim_type == JFG_ANIM_TYPE_TILT_EXTRA_A) ? 1 : 0;
    if (extra_tilt == 0) {
        extra_tilt = (squaddie_state->field_19 == JFG_SQUADDIE_VAR_19_EXTRA) ? 1 : 0;
    }
    if (anim_data->anim_type == JFG_ANIM_TYPE_TILT_EXTRA_B) {
        squaddie_state->field_10 = 0;
    }

    max_tilt_sum = (s32)((
        (u32)baddy_data->tilt_weight_a +
        (u32)baddy_data->tilt_weight_b +
        (u32)baddy_data->tilt_weight_c
    ) << 7);

    if ((max_tilt_sum != 0) && (squaddie_state->tilt_angle_0C != 0)) {
        f32 tilt_val = (f32)squaddie_state->tilt_angle_0C;
        s32 clamped_sum = (extra_tilt != 0) ? (max_tilt_sum + JFG_TILT_EXTRA_LIMIT_ADD) : max_tilt_sum;
        f32 pos_limit = (f32)clamped_sum;
        f32 neg_limit = (f32)(-clamped_sum);
        f32 inv_divisor = 1.0f / (f32)(clamped_sum >> 7);
        f32 tilt_weight_b = (f32)baddy_data->tilt_weight_b * inv_divisor;
        f32 tilt_weight_c = (f32)baddy_data->tilt_weight_c * inv_divisor;

        tilt_weight_a = (f32)baddy_data->tilt_weight_a * inv_divisor;
        if (tilt_val > pos_limit) {
            tilt_val = pos_limit;
        } else if (tilt_val < neg_limit) {
            tilt_val = neg_limit;
        }

        if (extra_tilt != 0) {
            tilt_weight_extra = JFG_TILT_EXTRA_WEIGHT_NUM * inv_divisor;
        }

        jfgEmitTiltPair(
            &tilt_cursor,
            (s16)(((u32)baddy_data->tilt_joint_a * 6U) + JFG_TILT_CMD_YAW_OFFSET),
            (s16)(s32)(tilt_val * tilt_weight_a)
        );
        jfgEmitTiltPair(
            &tilt_cursor,
            (s16)(((u32)baddy_data->tilt_joint_b * 6U) + JFG_TILT_CMD_YAW_OFFSET),
            (s16)(s32)(tilt_val * tilt_weight_b)
        );
        jfgEmitTiltPair(
            &tilt_cursor,
            (s16)(((u32)baddy_data->tilt_joint_c * 6U) + JFG_TILT_CMD_YAW_OFFSET),
            (s16)(s32)(tilt_val * tilt_weight_c)
        );
        tilt_total = tilt_val;

        if (extra_tilt != 0) {
            jfgEmitTiltPair(
                &tilt_cursor,
                JFG_TILT_CMD_EXTRA_JOINT,
                (s16)(s32)(tilt_val * tilt_weight_extra)
            );
            tilt_total = tilt_val;
        }
    }

    can_aim = (baddy_data->flags_24 & JFG_BADDY_FLAG24_AIM_ENABLED) != 0U ? 1U : 0U;
    anim_tilt_bits = (anim_data->flags >> 9) & 3U;

    if (can_aim != 0U) {
        squaddie_state->flags_07 &= (u8)~(
            JFG_SQUADDIE_FLAG07_HEAD_ALIGNED |
            JFG_SQUADDIE_FLAG07_UPPER_ALIGNED |
            JFG_SQUADDIE_FLAG07_HEAD_IN_BOUNDS |
            JFG_SQUADDIE_FLAG07_UPPER_IN_BOUNDS
        );
        if (anim_tilt_bits == 0U) {
            squaddie_state->flags_07 &= (u8)~JFG_SQUADDIE_FLAG07_AIM_BIT02;
        } else {
            squaddie_state->flags_07 |= JFG_SQUADDIE_FLAG07_AIM_BIT02;
        }
    }

    if ((can_aim != 0U) &&
        (squaddie_state->target_obj_64 != NULL) &&
        ((squaddie_state->flags_04 & JFG_SQUADDIE_FLAG04_AIM_ACTIVE) != 0U) &&
        (anim_tilt_bits != 0U)) {
        f32 tilt_product = tilt_total * tilt_weight_a;

        if (((anim_tilt_bits & JFG_ANIM_FLAG_TILT_HEAD) != 0U) && (baddy_data->head_joint != 0U)) {
            jfgUpdateAimChannel(
                squaddie_state,
                squaddie,
                &squaddie_state->target_obj_64->hitbox_4C->pos,
                &squaddie_state->head_aim_pos_74,
                &squaddie_state->head_yaw_8C,
                &squaddie_state->head_yaw_vel_8E,
                &squaddie_state->head_pitch_90,
                &squaddie_state->head_pitch_vel_92,
                (s16)((s32)baddy_data->head_yaw_max << 7),
                (s16)(-(s32)baddy_data->head_yaw_min << 7),
                JFG_SQUADDIE_FLAG07_HEAD_IN_BOUNDS,
                JFG_SQUADDIE_FLAG07_HEAD_ALIGNED,
                tilt_product,
                turn_rate,
                baddy_data->head_joint,
                0U,
                0,
                &tilt_cursor
            );
            anim_tilt_bits = (anim_data->flags >> 9) & 3U;
        }

        if (((anim_tilt_bits & JFG_ANIM_FLAG_TILT_UPPER) != 0U) && (baddy_data->upper_joint != 0U)) {
            /* Binary emits yaw command/angle for the upper pitch slot here as well. */
            jfgUpdateAimChannel(
                squaddie_state,
                squaddie,
                &squaddie_state->target_obj_64->hitbox_4C->pos,
                &squaddie_state->upper_aim_pos_80,
                &squaddie_state->upper_yaw_94,
                &squaddie_state->upper_yaw_vel_96,
                &squaddie_state->upper_pitch_98,
                &squaddie_state->upper_pitch_vel_9A,
                (s16)((s32)baddy_data->upper_yaw_max << 7),
                (s16)(-(s32)baddy_data->upper_yaw_min << 7),
                JFG_SQUADDIE_FLAG07_UPPER_IN_BOUNDS,
                JFG_SQUADDIE_FLAG07_UPPER_ALIGNED,
                tilt_product,
                turn_rate,
                baddy_data->upper_joint,
                JFG_TILT_CMD_YAW_OFFSET,
                1,
                &tilt_cursor
            );
        }
    } else {
        if (baddy_data->head_joint != 0U) {
            jfgResetAimChannel(
                &squaddie_state->head_yaw_8C,
                &squaddie_state->head_yaw_vel_8E,
                &squaddie_state->head_pitch_90,
                &squaddie_state->head_pitch_vel_92,
                turn_rate,
                baddy_data->head_joint,
                &tilt_cursor
            );
        }
        if (baddy_data->upper_joint != 0U) {
            jfgResetAimChannel(
                &squaddie_state->upper_yaw_94,
                &squaddie_state->upper_yaw_vel_96,
                &squaddie_state->upper_pitch_98,
                &squaddie_state->upper_pitch_vel_9A,
                turn_rate,
                baddy_data->upper_joint,
                &tilt_cursor
            );
        }
    }

    jfgAppendDetachedPartTilts(squaddie_state, baddy_data, &tilt_cursor);
    *tilt_cursor = JFG_TILT_CMD_END;
    return jfgTiltListToWord(tilt_list);
}
