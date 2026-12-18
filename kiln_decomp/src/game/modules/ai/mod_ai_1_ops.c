/* Squaddie event handlers for escape/crouch animations, jump launch, waiting, bleeding, and target facing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b12.h"

void squadstidyeventlist_step_14(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieActor *actor = actor_raw;
    JfgSquaddieCtrlRuntime *runtime = jfgGetSquaddieCtrlRuntime();
    JfgSquaddieMission *mission = jfgGetSquaddieMission();

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    switch (runtime->substate_1B) {
    case JFG_SW_1:
        if ((mission->substate_30 == JFG_SQUAD_MISSION_STATE_READY) &&
            ((actor->def_40->flags_14 & JFG_SQUAD_DEF_FLAG_NO_ESCAPE) == 0U)) {
            mission->substate_30 = JFG_SQUAD_MISSION_STATE_DONE;
        }
        if ((s32)mission->count_00 < JFG_SQUAD_MIN_ALIVE_COUNT) {
            runtime->flags_00 &= (u8)~JFG_SQUAD_FLAG0_ACTIVE;
            runtime->anim_slot_4B = 0U;
            ClearMissionFields(1, 0);
            return;
        }
        runtime->substate_1B = JFG_SQUAD_SUBSTATE_ACTIVE;
        TryToSetAnim(JFG_SQUAD_ANIM_SLOT_ACTION, 2, 0, 0);
        return;

    case JFG_SW_4:
        if ((runtime->anim_slot_4B != JFG_SQUAD_ANIM_GROUP_ACTION) ||
            (TryToUpdateAnim(JFG_SQUAD_ANIM_GROUP_ACTION, 1.0f) != 0)) {
            runtime->flags_00 &= (u8)~JFG_SQUAD_FLAG0_ACTIVE;
            runtime->anim_slot_4B = 0U;
            ClearMissionFields(1, 0);
            TryToSetAnim(JFG_SQUAD_ANIM_SLOT_IDLE, 5, 6, 1);
        }
        return;

    default:
        return;
    }
}

s32 squadstidyeventlist_step_15(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_a, s32 unused_b) {
    JfgSquaddieActor *actor = actor_raw;
    JfgSquaddieActor *focus_obj = jfgGetSquaddieFocusObj();
    JfgSquaddieCtrlRuntime *runtime = jfgGetSquaddieCtrlRuntime();

    (void)unused_a;
    (void)unused_b;

    *out_yaw = actor->rot.x;
    runtime->turn_delta_10 = (s16)(Arctanf(actor->pos.x - focus_obj->pos.x,
                                           actor->pos.z - focus_obj->pos.z) -
                                   (s32)actor->rot.x);
    runtime->flags_06 |= JFG_SQUAD_FLAG6_TURN_VALID;
    return 1;
}

void squadstidyeventlist_step_16(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieActor *actor = actor_raw;
    JfgSquaddieCtrlRuntime *runtime = jfgGetSquaddieCtrlRuntime();
    JfgSquaddieMission *mission = jfgGetSquaddieMission();
    s32 yaw_angle = (s32)runtime->param_50 << JFG_SQUAD_BYTE_ANGLE_SHIFT;
    s32 pitch_angle = (s32)runtime->param_51 << JFG_SQUAD_BYTE_ANGLE_SHIFT;
    f32 speed = (f32)runtime->param_52;
    f32 cos_pitch = Cosf(pitch_angle);

    actor->rot.x = (s16)(JFG_SQUAD_ANGLE_OFFSET_BASE - yaw_angle);
    actor->vel.x = (Cosf(yaw_angle) * cos_pitch) * speed;
    cos_pitch = Cosf(pitch_angle);
    actor->vel.z = (Sinf((u32)yaw_angle) * cos_pitch) * speed;

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    switch (runtime->substate_1B) {
    case JFG_SW_1:
        actor->vel.y = Sinf((u32)pitch_angle) * speed;
        runtime->flags_02 &= (u8)~JFG_SQUAD_FLAG2_AIRBORNE_LOCK;
        runtime->substate_1B = JFG_SQUAD_SUBSTATE_ACTIVE;
        runtime->timer_30 += 1.0f;
        actor->pos.y += 1.0f;
        actor->hitbox_4C->vel_y_1C += 1.0f;
        actor->hitbox_4C->pos_y_10 += 1.0f;
        TryToSetAnim(JFG_SQUAD_ANIM_SLOT_ACTION, 0x14, 0, 0);
        break;

    case JFG_SW_4:
        mission->mission_flag_35 = 0;
        if (actor->hitbox_4C->fall_threshold_28 < JFG_SQUAD_FALL_ANIM_THRESHOLD) {
            TryToUpdateAnim(JFG_SQUAD_ANIM_GROUP_ACTION, 1.0f);
        }
        break;

    default:
        break;
    }

    squadstidyeventlist_step_48(actor_raw);
}

void squadstidyeventlist_step_17(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieActor *actor = actor_raw;
    JfgSquaddieCtrlRuntime *runtime = jfgGetSquaddieCtrlRuntime();

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    switch (runtime->substate_1B) {
    case JFG_SW_1:
        runtime->flags_09 = 0;
        if (iDeltaTime >= (s32)runtime->param_50) {
            runtime->substate_1B = JFG_SQUAD_SUBSTATE_ACTIVE;
            runtime->param_50 = JFG_SQUAD_ACTION_TIMER_A;
        } else {
            runtime->param_50 = (u8)((s32)runtime->param_50 - iDeltaTime);
        }
        UpdateOrSetAnim(JFG_SQUAD_ANIM_SLOT_ACTION, 1.0f, JFG_SQUAD_HOLD_ANIM_ID);
        return;

    case JFG_SW_4:
        if (iDeltaTime >= (s32)runtime->param_50) {
            runtime->substate_1B = JFG_SQUAD_SUBSTATE_FINISH;
            runtime->param_50 = JFG_SQUAD_ACTION_TIMER_B;
        } else {
            runtime->param_50 = (u8)((s32)runtime->param_50 - iDeltaTime);
        }
        TryToUpdateAnim(JFG_SQUAD_ANIM_GROUP_ACTION, 1.0f);
        return;

    case JFG_SW_5:
        runtime->flags_09 = 3;
        if (iDeltaTime >= (s32)runtime->param_50) {
            runtime->mission_type_1A = JFG_SQUAD_MISSION_RECOVER;
            runtime->substate_1B = JFG_SQUAD_SUBSTATE_INIT;
            runtime->flags_09 = 1;
        } else {
            runtime->param_50 = (u8)((s32)runtime->param_50 - iDeltaTime);
        }
        TryToUpdateAnim(JFG_SQUAD_ANIM_GROUP_ACTION, 1.0f);
        return;

    default:
        return;
    }
}

void squadstidyeventlist_step_18(OpaquePtr actor_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgSquaddieActor *actor = actor_raw;
    JfgSquaddieCtrlRuntime *runtime = jfgGetSquaddieCtrlRuntime();
    JfgSquaddieMission *mission = jfgGetSquaddieMission();
    JfgSquaddieActorHitbox *hitbox = actor->hitbox_4C;
    f32 min_drain = gMod003_squadstidyeventlist_data_17;
    f32 drain_rate;
    s16 prev_health;

    *out_x = actor->pos.x;
    *out_y = actor->pos.y;
    *out_z = actor->pos.z;

    drain_rate = (f32)mission->drain_factor_2A * gMod003_squadstidyeventlist_data_18;
    if (drain_rate < min_drain) {
        drain_rate = min_drain;
    }

    prev_health = hitbox->health_06;
    hitbox->health_06 = (s16)(s32)((f32)prev_health - (drain_rate * jfgGetSquadBleedDt()));

    if ((hitbox->health_06 <= 0) && (prev_health > 0)) {
        hitbox->state_08 = (u8)((hitbox->state_08 & JFG_SQUAD_HITBOX_STATE_MASK) |
                                JFG_SQUAD_HITBOX_DEAD_BIT);
        SquaddiePassesAway(actor_raw);
    }

    if ((s32)runtime->param_50 < iDeltaTime) {
        ClearMissionFields(1, 0);
        if (mission->baddy_type_2C == JFG_SQUAD_BADDY_FLOPSY) {
            runtime->anim_slot_4B = JFG_SQUAD_ANIM_GROUP_ACTION;
            NewFlopsyFunction(actor_raw, 1);
        } else {
            runtime->anim_slot_4B = 0U;
        }
        runtime->flags_08 &= (u8)~JFG_SQUAD_FLAG8_EFFECT_ACTIVE;
        if (runtime->effect_obj_C8 != NULL) {
            objFreeObject(runtime->effect_obj_C8);
            runtime->effect_obj_C8 = NULL;
            if (runtime->light_C4 != NULL) {
                killLight(runtime->light_C4);
                runtime->light_C4 = NULL;
            }
            if (runtime->track_light_C0 != NULL) {
                trackLightDelete(runtime->track_light_C0);
                runtime->track_light_C0 = NULL;
            }
        }
    } else {
        runtime->param_50 = (u8)((s32)runtime->param_50 - iDeltaTime);
    }
}

s32 squadstidyeventlist_step_19(OpaquePtr actor_raw, s16 *out_yaw, s32 unused_a, s32 unused_b) {
    JfgSquaddieActor *actor = actor_raw;
    JfgSquaddieActor *target = jfgGetSquaddieTargetObj();
    JfgSquaddieCtrlRuntime *runtime;
    s16 target_yaw;

    (void)unused_a;
    (void)unused_b;

    if (target == NULL) {
        ClearMissionFields(1, 0);
        return 0;
    }

    target_yaw = (s16)Arctanf(actor->pos.x - target->pos.x, actor->pos.z - target->pos.z);
    *out_yaw = actor->rot.x;

    runtime = jfgGetSquaddieCtrlRuntime();
    if (runtime->substate_1B != JFG_SQUAD_SUBSTATE_ACTIVE) {
        runtime->turn_delta_10 = (s16)mathDiffAngle((s32)actor->rot.x, (s32)target_yaw);
    } else {
        runtime->turn_delta_10 = 0;
    }

    runtime->flags_06 |= JFG_SQUAD_FLAG6_TURN_VALID;
    return 1;
}
