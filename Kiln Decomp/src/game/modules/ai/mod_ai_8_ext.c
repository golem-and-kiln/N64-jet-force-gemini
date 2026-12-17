/* Squadron trigger-volume evaluation and initial member spawning. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b23.h"

static s32 jfgIsTargetInTriggerVolume(
    const JfgB23AiActor *squadron,
    const JfgB23SquadronState *squadron_state,
    const JfgB23AiActor *target_obj
) {
    f32 center_x = squadron->pos.x + (f32)((s32)squadron_state->trigger_offset_x_15 * JFG_SQUAD_VOLUME_UNIT_SCALE);
    f32 center_z = squadron->pos.z + (f32)((s32)squadron_state->trigger_offset_z_17 * JFG_SQUAD_VOLUME_UNIT_SCALE);
    f32 dist_sq = GetRangeSquared2D(target_obj->pos.x, target_obj->pos.z, center_x, center_z);
    s32 radius_xz = (s32)squadron_state->trigger_radius_xz_18 * JFG_SQUAD_VOLUME_UNIT_SCALE;
    f32 center_y = squadron->pos.y + (f32)((s32)squadron_state->trigger_offset_y_16 * JFG_SQUAD_VOLUME_UNIT_SCALE);
    f32 half_height = (f32)((s32)squadron_state->trigger_radius_y_19 * JFG_SQUAD_VOLUME_UNIT_SCALE);

    if (((s32)dist_sq < (radius_xz * radius_xz)) &&
        ((center_y - half_height) < target_obj->pos.y) &&
        (target_obj->pos.y < (center_y + half_height))) {
        return 1;
    }

    return 0;
}

static void jfgFinishImmediateSpawn(JfgB23SquadronState *squadron_state, u32 trigger_mode) {
    if (squadron_state->squad_count_00 == 0U) {
        squadstidyeventlist_step_66(squadron_state, 0);
    } else if ((squadron_state->flags_28 & JFG_SQUAD_FLAG28_ALERT_ALL) != 0U) {
        squadstidyeventlist_step_99(objGetPlayerNo(0));
    } else if (trigger_mode == JFG_SQUAD_TRIGGER_WATCH) {
        squadron_state->status_30 = JFG_SQUAD_STATUS_WATCHING;
    } else {
        squadron_state->status_30 = JFG_SQUAD_STATUS_ACTIVE;
    }
}

s32 squadstidyeventlist_step_104(OpaquePtr squadron_raw, s32 apply_activation) {
    JfgB23AiActor *squadron = squadron_raw;
    JfgB23SquadronState *squadron_state = squadron->state;
    u32 trigger_mode = 0U;
    JfgB23AiActor *target_obj = NULL;
    s32 in_range = 0;

    if ((squadsIsTribal((s32)squadron_state->baddy_type_2C) != 0) &&
        (mainGetTribalStatus((s32)squadron_state->squad_id_64) != 0)) {
        return JFG_SQUAD_STEP_NOT_READY;
    }

    trigger_mode = (u32)(squadron_state->trigger_cfg_1A >> JFG_SQUAD_TRIGGER_MODE_SHIFT);
    switch (trigger_mode) {
    case JFG_SQUAD_TRIGGER_CLOSEST_PLAYER:
        target_obj = jfgB23ClosestPlayer();
        break;
    case JFG_SQUAD_TRIGGER_CLOSEST_CLASS:
        target_obj = jfgB23ClosestClassObj(
            squadron->pos.x,
            squadron->pos.y,
            squadron->pos.z,
            JFG_SQUAD_CLOSEST_TARGET_CLASS
        );
        break;
    case JFG_SQUAD_TRIGGER_FOOD:
        in_range = squadsIsFoodAvailable(squadron_state->region_idx_7A);
        break;
    default:
        break;
    }

    if (target_obj != NULL) {
        in_range = jfgIsTargetInTriggerVolume(squadron, squadron_state, target_obj);
    }

    if (squadron_state->status_30 == JFG_SQUAD_STATUS_WATCHING) {
        if (in_range == 0) {
            return JFG_SQUAD_STEP_NOT_READY;
        }
        if (apply_activation != 0) {
            if ((squadron_state->flags_28 & JFG_SQUAD_FLAG28_ALERT_ALL) != 0U) {
                squadstidyeventlist_step_99(objGetPlayerNo(0));
                return JFG_SQUAD_STEP_ACTIVATED;
            }
            squadron_state->status_30 = JFG_SQUAD_STATUS_ACTIVE;
        }
        return JFG_SQUAD_STEP_ACTIVATED;
    }

    if ((trigger_mode != JFG_SQUAD_TRIGGER_IMMEDIATE) && (in_range == 0)) {
        return JFG_SQUAD_STEP_NOT_READY;
    }

    if (apply_activation == 0) {
        return JFG_SQUAD_STEP_ACTIVATED;
    }

    if (trigger_mode == JFG_SQUAD_TRIGGER_CLOSEST_CLASS) {
        squadron_state->leader_obj = target_obj;
    }

    squadron_state->spawn_pos.x =
        squadron->pos.x + (f32)((s32)squadron_state->spawn_offset_x_10 * JFG_SQUAD_VOLUME_UNIT_SCALE);
    squadron_state->spawn_pos.y =
        squadron->pos.y + (f32)((s32)squadron_state->spawn_offset_y_11 * JFG_SQUAD_VOLUME_UNIT_SCALE);
    squadron_state->spawn_pos.z =
        squadron->pos.z + (f32)((s32)squadron_state->spawn_offset_z_12 * JFG_SQUAD_VOLUME_UNIT_SCALE);
    squadron_state->behavior_32 = JFG_SQUAD_DEFAULT_BEHAVIOR;
    squadron_state->active_mode_31 = squadron_state->init_mode_03;
    squadron->rot_x = (s16)(JFG_SQUAD_YAW_BASE - ((s32)squadron_state->yaw_1B << JFG_SQUAD_YAW_SHIFT));

    if (squadron_state->member_head == NULL) {
        squadron_state->member_head = squadstidyeventlist_step_103();
    }

    if (squadron_state->spawn_delay_1E != 0U) {
        if ((s32)squadron_state->spawned_count_63 < (s32)squadron_state->member_count_01) {
            squadron_state->remaining_spawns_3C =
                (s16)((s32)squadron_state->member_count_01 - (s32)squadron_state->spawned_count_63);
            squadron_state->spawn_timer_3E = (s16)((s32)squadron_state->spawn_delay_1E * 2);
            squadron_state->status_30 = JFG_SQUAD_STATUS_SPAWNING;
            return JFG_SQUAD_STEP_NOT_READY;
        }
        if (squadron_state->squad_count_00 == 0U) {
            squadstidyeventlist_step_66(squadron_state, 0);
            return JFG_SQUAD_STEP_NOT_READY;
        }
        if ((squadron_state->flags_28 & JFG_SQUAD_FLAG28_ALERT_ALL) != 0U) {
            squadstidyeventlist_step_99(objGetPlayerNo(0));
            return JFG_SQUAD_STEP_NOT_READY;
        }
        squadron_state->status_30 = JFG_SQUAD_STATUS_ACTIVE;
        return JFG_SQUAD_STEP_NOT_READY;
    }

    while ((s32)squadron_state->spawned_count_63 < (s32)squadron_state->member_count_01) {
        squadstidyeventlist_step_103();
    }
    jfgFinishImmediateSpawn(squadron_state, trigger_mode);
    return JFG_SQUAD_STEP_NOT_READY;
}
