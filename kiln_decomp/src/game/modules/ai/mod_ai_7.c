/* Squaddie death handling, body-part hit processing, line-of-sight checks, and standard weapon firing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b21.h"

static void jfgUpdateDisguiseAwareness(Wave7ModsAiJfgSquadBaddyCtrl *ctrl, const Wave7ModsAiJfgSquadUnitRuntime *runtime) {
    if (PlayersDisguise == 0) {
        ctrl->disguise_seen_90 = 1U;
        if ((ctrl->alert_state_91 & JFG_SQUADRON_ALERT_BIT) == 0U) {
            if ((runtime->flags_03 & JFG_SQUAD_FLAG03_ALERT_BIT) != 0U) {
                ctrl->alert_state_91 = JFG_SQUADRON_ALERT_MEDIUM;
            } else {
                ctrl->alert_state_91 = JFG_SQUADRON_ALERT_HIGH;
            }
        }
    } else if (ctrl->disguise_seen_90 == 0U) {
        if (PlayersDisguise == 1) {
            ctrl->disguise_seen_90 = 2U;
            if ((runtime->flags_03 & JFG_SQUAD_FLAG03_ALERT_BIT) != 0U) {
                ctrl->alert_state_91 = 1U;
            } else {
                ctrl->alert_state_91 = JFG_SQUADRON_ALERT_MEDIUM;
            }
        } else {
            ctrl->disguise_seen_90 = 3U;
            ctrl->alert_state_91 = JFG_SQUADRON_ALERT_MEDIUM;
        }
    }
}

static void jfgApplySightTargetOverride(
    Wave7ModsAiJfgSquadUnitRuntime *runtime,
    Wave7ModsAiJfgSquadBaddyCtrl *ctrl,
    JfgSquadActorObj *candidate_target
) {
    u8 override_mode;

    if ((jfgSquadGetSightOverrideActive() == 0U) || (ctrl->alert_state_91 == JFG_SQUADRON_ALERT_HIGH)) {
        return;
    }

    override_mode = gMod003_squadstidyeventlist_bss_7;
    if ((runtime->flags_03 & JFG_SQUAD_FLAG03_ALERT_BIT) != 0U) {
        if (override_mode == 1U) {
            runtime->target_obj_64 = candidate_target;
            ctrl->alert_state_91 = JFG_SQUADRON_ALERT_HIGH;
        } else if (override_mode == 2U) {
            runtime->target_obj_64 = candidate_target;
            ctrl->alert_state_91 = JFG_SQUADRON_ALERT_MEDIUM;
        }
    } else if ((override_mode == 2U) || (override_mode == 3U)) {
        runtime->target_obj_64 = candidate_target;
        ctrl->alert_state_91 = JFG_SQUADRON_ALERT_HIGH;
    }
}

static s32 jfgCheckWeaponHasFireParam(s32 fire_anim_idx) {
    s16 baddy_type_idx = jfgSquadGetBaddyTypeIdx();
    const JfgSquadAnimGroup *groups = jfgSquadAnimGroups();
    const JfgSquadAnimRule *rules = jfgSquadAnimRules();
    const JfgSquadWeaponEntry *weapon_table = jfgSquadWeaponTable();
    u16 start_idx = groups[baddy_type_idx].start_idx;
    const JfgSquadAnimRule *rule = &rules[(s32)start_idx + fire_anim_idx];
    u32 weapon_idx = (rule->flags_04 >> JFG_SQUAD_ANIM_RULE_WEAPON_SHIFT) & JFG_SQUAD_ANIM_RULE_WEAPON_MASK;
    const JfgSquadWeaponEntry *entry = &weapon_table[weapon_idx];
    s32 i;

    for (i = JFG_SQUAD_WEAPON_PARAM_COUNT - 1; i >= 0; i--) {
        if (entry->weapon_type[i] == 1U) {
            return 1;
        }
    }

    return 0;
}

void squadstidyeventlist_step_90(void) {
    JfgSquadActorObj *squaddie;

    squadstidyeventlist_step_69();
    squadstidyeventlist_step_71();
    squadstidyeventlist_step_78();
    squadstidyeventlist_step_72(0);

    squaddie = jfgSquadCurrentActor();
    if (squaddie->vel.y < 0.0f) {
        squaddie->vel.y *= gMod003_squadstidyeventlist_data_42;
    }

    squadstidyeventlist_step_75();
}

void SquaddiePassesAway(OpaquePtr squaddie_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    JfgSquadActorHitbox *hitbox = squaddie->hitbox_4C;
    u32 killer_flag;

    if (hitbox->health_06 > 0) {
        hitbox->health_06 = 0;
    }

    killer_flag = ((u32)hitbox->state_08 >> 4) & 1U;
    if (killer_flag != 0xFU) {
        mainIncreaseWeaponKills((s32)(hitbox->state_08 & JFG_SQUAD_HITBOX_WEAPON_MASK));
    }
}

void SquaddieBodyPartHit(OpaquePtr squaddie_raw, u8 part_id) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    JfgSquadActorHitbox *hitbox = squaddie->hitbox_4C;
    Wave7ModsAiJfgSquadUnitRuntime *runtime = squaddie->state_68;
    const JfgSquadBaddyData *baddy_data;
    const JfgSquadBaddyPartDef *matched_part = NULL;
    s32 part_count;
    u8 hit_part_id;
    s32 i;

    (void)part_id;

    if (hitbox == NULL) {
        return;
    }

    baddy_data = jfgSquadCurrentBaddyData();
    part_count = (s32)baddy_data->part_count_29;
    if (part_count > 0) {
        hit_part_id = hitbox->hit_part_id_31;
        for (i = 0; i < part_count; i++) {
            if (hit_part_id == baddy_data->parts[i].part_id) {
                matched_part = &baddy_data->parts[i];
                break;
            }
        }
    }

    if (matched_part != NULL) {
        u16 part_bit = (u16)((1U << matched_part->bit_idx) & 0xFFFFU);

        if ((runtime->disabled_child_mask_5A & part_bit) == 0U) {
            if (matched_part->detach_slot == JFG_SQUAD_PART_SLOT_ALT) {
                runtime->detached_parts_A0 |= part_bit;
            } else {
                runtime->detached_parts_A2 |= part_bit;
            }
        }

        if ((matched_part->hit_action == JFG_SQUAD_PART_ACTION_KILL) && (squaddie->hitbox_4C->health_06 > 0)) {
            SquaddiePassesAway(squaddie_raw);
        }
    }
}

s32 squadstidyeventlist_step_91(
    OpaquePtr actor_raw,
    OpaquePtr target_raw,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 *out_range,
    f32 *out_target_x,
    s32 *out_target_y,
    f32 *out_target_z
) {
    JfgSquadActorObj *actor = actor_raw;
    JfgSquadActorObj *target = target_raw;
    Wave7ModsAiJfgSquadUnitRuntime *runtime = actor->state_68;
    Vec3f aim_pos = runtime->aim_pos_68;
    Vec3f target_pos;

    if (out_yaw != NULL) {
        *out_yaw = actor->rot_x;
    }
    if (out_pitch != NULL) {
        *out_pitch = 0;
    }
    if (out_range != NULL) {
        *out_range = 0.0f;
    }
    if (target == NULL) {
        return 0;
    }

    if (target->def_40->has_direct_pos_1E != 0) {
        target_pos = target->pos;
    } else {
        target_pos = target->hitbox_4C->pos;
    }

    if (out_yaw != NULL) {
        *out_yaw = (s16)Arctanf(aim_pos.x - target_pos.x, aim_pos.z - target_pos.z);
    }
    if (out_range != NULL) {
        *out_range = GetRange(
            aim_pos.x,
            aim_pos.y,
            aim_pos.z,
            target_pos.x,
            target_pos.y,
            target_pos.z
        );
    }
    if (out_target_x != NULL) {
        *out_target_x = target_pos.x;
        memcpy(out_target_y, &target_pos.y, sizeof(*out_target_y));
        *out_target_z = target_pos.z;
    }

    return 1;
}

s32 CheckLineOfSight(OpaquePtr squaddie_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquadUnitRuntime *runtime = squaddie->state_68;
    JfgSquadActorObj *target = runtime->target_obj_64;
    Wave7ModsAiJfgSquadBaddyCtrl *ctrl = runtime->leader_obj_24->state_68;
    JfgSquadBaddyData *baddy_data = jfgSquadCurrentBaddyData();
    const u8 *vis_flags = &gEngineStateVar_128;
    Vec3f aim_pos = runtime->aim_pos_68;
    s16 target_yaw = 0;
    s16 yaw_diff;
    f32 target_range = 0.0f;
    f32 target_x = 0.0f;
    s32 target_y_bits = 0;
    f32 target_z = 0.0f;
    s16 target_type;

    if (jfgSquadGetDisableSightCheck() != 0U) {
        return 0;
    }

    if ((runtime->flags_03 & JFG_SQUAD_FLAG03_LOS_CACHED) != 0U) {
        return (s32)(runtime->flags_03 & JFG_SQUAD_FLAG03_LOS_RESULT);
    }

    runtime->flags_03 = (u8)((runtime->flags_03 & (u8)~JFG_SQUAD_FLAG03_LOS_RESULT) | JFG_SQUAD_FLAG03_LOS_CACHED);

    if (vis_flags[squaddie->block_id] == 0U) {
        return 0;
    }

    if (target == NULL) {
        target = squadstidyeventlist_step_56(squaddie->pos.x, squaddie->pos.y, squaddie->pos.z);
    }
    if (target == NULL) {
        return 0;
    }

    if (squadstidyeventlist_step_91(
            squaddie_raw,
            target,
            &target_yaw,
            NULL,
            &target_range,
            &target_x,
            &target_y_bits,
            &target_z
        ) == 0) {
        return 0;
    }

    yaw_diff = (s16)(target_yaw - runtime->look_yaw_9C);
    if (yaw_diff < 0) {
        yaw_diff = (s16)(-yaw_diff);
    }

    if (((f32)((s32)ctrl->sight_range_1F << JFG_SQUAD_LOS_RANGE_SHIFT) < target_range) ||
        (((s32)ctrl->fov_20 * JFG_SQUAD_LOS_FOV_SCALE) < (s32)yaw_diff)) {
        return 0;
    }

    if (jfgSquadCheckHitsLOS(
            squaddie,
            target,
            target_x,
            jfgSquadBitsToF32(target_y_bits),
            target_z,
            &aim_pos
        ) != 0) {
        return 0;
    }

    jfgUpdateDisguiseAwareness(ctrl, runtime);
    jfgApplySightTargetOverride(runtime, ctrl, target);

    if (runtime->target_obj_64 == NULL) {
        return 0;
    }

    runtime->flags_03 |= JFG_SQUAD_FLAG03_LOS_RESULT;

    if ((baddy_data->behaviour_mode_2B == JFG_BADDY_MODE_SUPPRESS_ALERT) &&
        (ctrl->status_30 == JFG_SQUADRON_STATUS_ALERT)) {
        ctrl->status_30 = JFG_SQUADRON_STATUS_ENGAGED;
    }

    target_type = runtime->target_obj_64->obj_type;
    if ((target_type != JFG_SQUAD_OBJ_TYPE_PLAYER_1) && (target_type != JFG_SQUAD_OBJ_TYPE_PLAYER_2)) {
        ctrl->status_30 = JFG_SQUADRON_STATUS_ENGAGED;
        return 1;
    }

    if (ctrl->status_30 == JFG_SQUADRON_STATUS_IDLE) {
        ctrl->flags_28 |= JFG_SQUADRON_FLAG28_PLAYER_SPOTTED;
    }

    smartPlayerSeen(
        (s16)(s32)runtime->target_obj_64->pos.x,
        (s16)(s32)runtime->target_obj_64->pos.z
    );

    if (((runtime->flags_05 & JFG_SQUAD_FLAG05_SPOTTED) != 0U) ||
        (baddy_data->behaviour_mode_2B == JFG_BADDY_MODE_SUPPRESS_ALERT)) {
        return 1;
    }

    if (((runtime->flags_03 & JFG_SQUAD_FLAG03_ALERT_BIT) != 0U) &&
        (ctrl->status_30 == JFG_SQUADRON_STATUS_ALERT)) {
        ctrl->status_30 = JFG_SQUADRON_STATUS_ENGAGED;
    }

    if (ctrl->baddy_type_2C == JFG_BADDY_TYPE_FLOPSY_DOG) {
        FlopsyDogSpotPlayer(squaddie_raw);
    } else {
        s32 set_close_mission = 0;

        if (gMod003_squadstidyeventlist_bss_25 < JFG_SQUAD_LOS_CLOSE_RANGE) {
            s32 rnd_roll = mathRnd(0, 0x32) + mathRnd(0, 0x32);

            if ((((s32)ctrl->alert_chance_0D - 10) < rnd_roll) &&
                ((ctrl->alert_state_91 & JFG_SQUADRON_ALERT_BIT) != 0U) &&
                (squadstidyeventlist_step_54(0x20, 1) != JFG_SQUAD_ANIM_NONE_U8)) {
                TryToSetMission(JFG_SQUAD_MISSION_REQ_LOS, 0x17, 0U, 0U, 0U);
                runtime->flags_00 |= JFG_SQUAD_FLAG00_MISSION_SET;
                set_close_mission = 1;
            }
        }

        if (set_close_mission == 0) {
            s32 set_mid_mission = 0;

            if ((gMod003_squadstidyeventlist_data_43 < gMod003_squadstidyeventlist_bss_25) &&
                ((runtime->flags_08 >> JFG_SQUAD_FLAG08_MISSION_SHIFT) == 0U)) {
                s32 rnd_roll = mathRnd(0, 0x32) + mathRnd(0, 0x32);

                if (((s32)ctrl->aggro_chance_0C < rnd_roll) &&
                    (squaddie->vel.x == 0.0f) &&
                    (squaddie->vel.z == 0.0f)) {
                    TryToSetMission(JFG_SQUAD_MISSION_REQ_LOS, 0x15, 0x2DU, 0U, 0U);
                    runtime->flags_00 |= JFG_SQUAD_FLAG00_MISSION_SET;
                    set_mid_mission = 1;
                }
            }

            if ((set_mid_mission == 0) && (JFG_SQUAD_LOS_FAR_RANGE < gMod003_squadstidyeventlist_bss_25)) {
                TryToSetMission(JFG_SQUAD_MISSION_REQ_LOS, 0x10, 0U, 0U, 0U);
                runtime->flags_00 |= JFG_SQUAD_FLAG00_MISSION_SET;
            }
        }
    }

    if (ctrl->status_30 == JFG_SQUADRON_STATUS_ALERT) {
        ctrl->status_30 = JFG_SQUADRON_STATUS_ENGAGED;
    }

    runtime->flags_05 |= JFG_SQUAD_FLAG05_SPOTTED;

    {
        JfgSquadActorObj *member = ctrl->head_obj_58;

        while (member != NULL) {
            Wave7ModsAiJfgSquadUnitRuntime *member_rt = member->state_68;

            if (member != squaddie) {
                member_rt->flags_05 |= JFG_SQUAD_FLAG05_SPOTTED;
            }
            member = member_rt->next_squaddie_28;
        }
    }

    if (((squaddie->def_40->flags_14 & JFG_SQUAD_DEF_FLAG14_ESCAPE) != 0U) &&
        (ctrl->status_30 == JFG_SQUADRON_STATUS_PATROL)) {
        ctrl->status_30 = JFG_SQUADRON_STATUS_ENGAGED;
    }

    return 1;
}

s32 DoesSquaddieWantToFire(f32 min_range, f32 max_range, s16 max_angle) {
    Wave7ModsAiJfgSquadUnitRuntime *runtime = jfgSquadCurrentRuntime();
    JfgSquadActorObj *target = runtime->target_obj_64;
    JfgSquadActorObj *squaddie;
    JfgSquadBaddyData *baddy_data;
    Wave7ModsAiJfgSquadBaddyCtrl *ctrl;
    s16 yaw_diff;
    f32 target_dist;

    if (target == NULL) {
        return 0;
    }

    squaddie = jfgSquadCurrentActor();
    yaw_diff = (s16)mathDiffAngle(
        squaddie->rot_x,
        Arctanf(squaddie->pos.x - target->pos.x, squaddie->pos.z - target->pos.z)
    );
    if (yaw_diff < 0) {
        yaw_diff = (s16)(-yaw_diff);
    }

    baddy_data = jfgSquadCurrentBaddyData();
    if (((baddy_data->flags_26 & JFG_BADDY_FLAG26_AIM_OVERRIDE) != 0U) &&
        ((runtime->flags_07 & JFG_SQUAD_FLAG07_AIM_CHECK) != 0U) &&
        ((runtime->flags_08 & JFG_SQUAD_FLAG08_AIM_BLOCK) == 0U)) {
        if (((runtime->flags_07 & JFG_SQUAD_FLAG07_AIM_OVERRIDE_B) == 0U) &&
            ((runtime->flags_07 & JFG_SQUAD_FLAG07_AIM_OVERRIDE_A) == 0U)) {
            return 0;
        }
    } else if (max_angle < yaw_diff) {
        return 0;
    }

    if (CheckLineOfSight(squaddie) == 0) {
        return 0;
    }

    ctrl = jfgSquadCurrentCtrl();
    if (ctrl->status_30 == JFG_SQUADRON_STATUS_ALERT) {
        return 0;
    }

    target_dist = gMod003_squadstidyeventlist_bss_25;
    if (target_dist <= min_range) {
        return 0;
    }
    if ((max_range > 0.0f) && (max_range < target_dist)) {
        return 0;
    }

    runtime = jfgSquadCurrentRuntime();
    if (runtime->fire_inhibit_4A != 0U) {
        return 0;
    }
    if ((ctrl->flags_28 & JFG_SQUADRON_FLAG28_NO_FIRE) != 0U) {
        return 0;
    }
    if (((runtime->flags_00 & JFG_SQUAD_FLAG00_FIRE_INHIBIT) != 0U) ||
        ((runtime->flags_01 & JFG_SQUAD_FLAG01_FIRE_INHIBIT) != 0U)) {
        return 0;
    }

    if ((runtime->nav_state_B0 != NULL) && ((runtime->nav_state_B0->flags_03 & JFG_SQUAD_NAV_FLAG03_ARRIVED) == 0U)) {
        if (squadsIsTribal(runtime->target_obj_64->model_id) == 0) {
            return 0;
        }
        runtime = jfgSquadCurrentRuntime();
    }

    if ((runtime->flags_00 & JFG_SQUAD_FLAG00_MISSION_SET) != 0U) {
        return 0;
    }

    ctrl = jfgSquadCurrentCtrl();
    if (ctrl->status_30 == JFG_SQUADRON_STATUS_ENGAGED) {
        return 1;
    }
    if ((squadsBehaviour == 7) || (squadsBehaviour == 0x0C) || (squadsBehaviour == 9)) {
        return 1;
    }

    return 0;
}

void BTSBStandardFire(OpaquePtr squaddie_raw) {
    u8 fire_anim_idx = squadstidyeventlist_step_54(5, 1);
    Wave7ModsAiJfgSquadUnitRuntime *runtime = jfgSquadCurrentRuntime();
    s32 has_fire_weapon = 0;
    f32 min_range = 0.0f;
    f32 max_range = 0.0f;

    if ((runtime->flags_05 & JFG_SQUAD_FLAG05_SPOTTED) == 0U) {
        JfgSquadActorObj *saved_target = runtime->target_obj_64;
        JfgSquadActorObj *new_target;

        runtime->target_obj_64 = jfgSquadClosestPlayer();
        CheckLineOfSight(squaddie_raw);

        runtime = jfgSquadCurrentRuntime();
        new_target = runtime->target_obj_64;
        if ((new_target == NULL) ||
            ((new_target->obj_type == JFG_SQUAD_OBJ_TYPE_PLAYER_1) &&
             ((jfgSquadCurrentCtrl()->alert_state_91 & JFG_SQUADRON_ALERT_BIT) == 0U))) {
            runtime->target_obj_64 = saved_target;
        }
    }

    if (fire_anim_idx != JFG_SQUAD_ANIM_NONE_U8) {
        has_fire_weapon = jfgCheckWeaponHasFireParam((s32)fire_anim_idx);
    }

    if (has_fire_weapon != 0) {
        min_range = gMod003_squadstidyeventlist_data_44;
        max_range = JFG_SQUAD_FIRE_MAX_RANGE;
    }

    if (DoesSquaddieWantToFire(min_range, max_range, JFG_SQUAD_FIRE_DEFAULT_FOV) != 0) {
        if (fire_anim_idx == JFG_SQUAD_ANIM_NONE_U8) {
            TryToSetMission(JFG_SQUAD_MISSION_REQ_FIRE, 0x11, 0U, 0U, 0U);
            return;
        }

        runtime = jfgSquadCurrentRuntime();
        if (runtime->mission_id_1A != JFG_SQUAD_MISSION_STATE_MELEE) {
            if (TryToSetMission(JFG_SQUAD_MISSION_REQ_FIRE, (s32)JFG_SQUAD_MISSION_STATE_MELEE, 0U, 0U, 0U) != 0) {
                gMod003_squadstidyeventlist_data_8 = (s32)fire_anim_idx;
                UpdateOrSetAnim(6, 1.0f, (s32)JFG_SQUAD_MISSION_STATE_MELEE);
                gMod003_squadstidyeventlist_data_8 = -1;
            }
        }
    }
}
