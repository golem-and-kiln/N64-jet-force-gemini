/* Weapon firing dispatch and projectile/missile/rocket setup for player character weapons. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b06.h"

static s16 jfgResolveAimPitch(const JfgPlayerControl *control, s16 fallback_pitch) {
    if ((control->weapon_mode_568 == 5U) ||
        (control->weapon_mode_568 == 0x0BU) ||
        (control->aim_override_FC != 0)) {
        return control->aim_pitch_1CC;
    }
    return fallback_pitch;
}

static void jfgStopControlSound(const JfgPlayerControl *control) {
    if (control->sound_handle_C0 != 0) {
        /* TODO: binary passes control->sound_handle_C0 in $a0; game_api.h types amSndStop(void). */
        amSndStop();
    }
}

s32 level_helper_24(OpaquePtr obj_raw, s16 *control_raw_s16, OpaquePtr weapon_def_raw, f32 target_arg) {
    JfgLevelActorObj *obj = obj_raw;
    OpaquePtr control_opaque = control_raw_s16;
    JfgPlayerControl *control = control_opaque;
    const JfgWeaponShotDef *weapon_def = weapon_def_raw;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    Wave3aCamLvlJfgCharWeaponState *char_state = char_raw;
    f32 barrel_x = 0.0f;
    f32 barrel_y = 0.0f;
    f32 barrel_z = 0.0f;
    s32 ret_empty = 0;
    u8 weapon_idx;

    if (gEngineDataVar_334 != 0U) {
        u8 active_weapon = char_state->weapon_id;

        if (char_state->weapon_ammo[active_weapon] == 0U) {
            char_state->weapon_ammo[active_weapon] = JFG_WEAPON_INF_AMMO_REFILL;
        }
    }

    if (level_helper_23(control_raw_s16, char_raw) == 0) {
        return 1;
    }

    control->aim_yaw_1CA = (s16)(control->aim_yaw_1CA + mathRnd((s32)(-weapon_def->spread_x), (s32)weapon_def->spread_x));
    control->aim_pitch_1CC = (s16)(control->aim_pitch_1CC + mathRnd((s32)(-weapon_def->spread_y), (s32)weapon_def->spread_y));

    if ((obj->link_6C != NULL) && (obj->link_6C->target != NULL)) {
        JfgWeaponTargetObj *target_obj = obj->link_6C->target;

        if ((target_obj->trigger_pos != NULL) &&
            (char_state->weapon_id == JFG_WEAPON_PLASMA_OR_MG) &&
            ((char_state->weapon_ammo[JFG_WEAPON_PLASMA_OR_MG] & 3U) == 0U)) {
            Vec3f saved_pos = obj->pos;
            s32 saved_flags = obj->runtime_flags;

            obj->runtime_flags = 1;
            obj->pos.x = target_obj->trigger_pos->x;
            obj->pos.y = target_obj->trigger_pos->y + 3.0f;
            obj->pos.z = target_obj->trigger_pos->z;
            partUpdateTriggers(obj, 2);
            obj->runtime_flags = saved_flags;
            obj->pos = saved_pos;
        }
    }

    controlGetGunBarrelPos(obj, control_opaque, &barrel_x, &barrel_y, &barrel_z);
    control->weapon_fire_delay = weapon_def->fire_delay;
    weapon_idx = char_state->weapon_id;

    switch (weapon_idx) {
        case JFG_WEAPON_SHURIKEN_13: {
            s16 pitch_arg = jfgResolveAimPitch(control, 0x2000);
            /* TODO: game_api.h types arg0 as s32 and arg7 (range) as s32 instead of (OpaquePtr, ..., f32). */
            s32 shot_res = level_helper_34(
                jfgOpaqueToS32Addr(obj_raw),
                control_opaque,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                pitch_arg,
                jfgF32ToS32Bits(weapon_def->range),
                (s32)weapon_def->damage,
                (s32)weapon_def->burst_or_flag_b
            );

            if (shot_res != 0) {
                if ((control->char_slot != 2) && (control->char_slot != 6)) {
                    return 0;
                }
            } else {
                ret_empty = 1;
            }
            break;
        }

        case JFG_WEAPON_BEAM_11: {
            s32 beam_param = (s32)(control->charge_53E - 0x20) >> 4;
            u8 beam_mode = (beam_param != 0) ? 1U : 0U;
            s16 pitch_arg = jfgResolveAimPitch(control, 0x1000);

            level_helper_33(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                pitch_arg,
                weapon_def->range,
                (s32)weapon_def->damage,
                (s32)weapon_def->burst_or_flag_b,
                beam_mode,
                (u8)beam_param
            );
            break;
        }

        case JFG_WEAPON_BEAM_12: {
            s16 pitch_arg = jfgResolveAimPitch(control, 0x1000);

            level_helper_33(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                pitch_arg,
                weapon_def->range,
                (s32)weapon_def->damage,
                (s32)weapon_def->burst_or_flag_b,
                2U,
                0U
            );
            break;
        }

        case JFG_WEAPON_ALT_10: {
            s16 pitch_arg = jfgResolveAimPitch(control, 0x1800);

            /* TODO: binary also passes weapon_def->damage and weapon_def->burst_or_flag_b on stack; game_api.h takes 8 args. */
            level_helper_30(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                pitch_arg,
                weapon_def->range
            );
            break;
        }

        case JFG_WEAPON_ALT_9:
            /* TODO: binary also passes weapon_def->damage and weapon_def->burst_or_flag_b on stack; game_api.h takes 8 args. */
            level_helper_32(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                control->aim_pitch_1CC,
                weapon_def->range
            );
            break;

        case JFG_WEAPON_ALT_8: {
            s16 pitch_arg;

            controlAlterMood(obj_raw, 4);
            pitch_arg = jfgResolveAimPitch(control, 0x1800);
            level_helper_31(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                pitch_arg,
                weapon_def->range,
                (s32)weapon_def->damage,
                (s32)weapon_def->burst_or_flag_b
            );
            break;
        }

        case JFG_WEAPON_FLAMETHROWER: {
            if (control->overlay_weapon_state_564 == NULL) {
                OpaquePtr flame_state = mmAlloc(JFG_WEAPON_FLAMETHROWER_ALLOC, 0xFFFF);

                control->overlay_weapon_state_564 = flame_state;
                /* TODO: Runlink trampoline initializes flame_state with (obj_raw, flame_state). */
                TrapDanglingJump(obj_raw, flame_state, 0.0f);
            }
            /* TODO: Runlink trampoline fires with (flame_state, barrel_x, barrel_y, barrel_z, aim_yaw, aim_pitch, (s32)target_arg). */
            TrapDanglingJump(control->overlay_weapon_state_564, NULL, barrel_y);
            break;
        }

        case JFG_WEAPON_TRI_ROCKET:
            level_helper_27(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                control->aim_pitch_1CC,
                weapon_def->range,
                (s32)weapon_def->damage,
                (s32)weapon_def->burst_or_flag_b
            );
            break;

        case JFG_WEAPON_HOMING_MISSILE:
            level_helper_28(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                control->aim_pitch_1CC,
                weapon_def->range,
                (s32)weapon_def->damage,
                (s32)weapon_def->burst_or_flag_b
            );
            break;

        case JFG_WEAPON_ALT_4:
            level_helper_29(obj_raw, control_raw_s16, (s32)target_arg);
            break;

        case JFG_WEAPON_CLUSTER_BOMB:
            level_helper_25(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                control->aim_pitch_1CC,
                weapon_def->range,
                (s32)control->charge_53E >> 5,
                (s32)weapon_def->burst_or_flag_b
            );
            break;

        case JFG_WEAPON_SPECIAL_14: {
            s16 pitch_arg = jfgResolveAimPitch(control, 0x1800);

            /* TODO: game_api.h types arg0 and arg1 of level_helper_35 as s32 instead of OpaquePtr / s16 *. */
            level_helper_35(
                jfgOpaqueToS32Addr(obj_raw),
                jfgOpaqueToS32Addr(control_opaque),
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                pitch_arg,
                weapon_def->range,
                (s32)weapon_def->burst_or_flag_b
            );
            break;
        }

        default: {
            s32 damage_arg;

            controlAlterMood(obj_raw, 3);
            if (weapon_def->charge_mode < 0) {
                damage_arg = (s32)control->charge_53E >> 5;
            } else if ((char_state->weapon_id == 0U) && (char_state->weapon_ammo[0] == 0U)) {
                damage_arg = 0;
            } else {
                damage_arg = (s32)weapon_def->damage;
            }

            level_helper_26(
                obj_raw,
                control_raw_s16,
                barrel_x,
                barrel_y,
                barrel_z,
                control->aim_yaw_1CA,
                control->aim_pitch_1CC,
                weapon_def->range,
                damage_arg,
                (s32)weapon_def->burst_or_flag_b,
                (s32)weapon_def->shot_flag_c
            );
            break;
        }
    }

    weapon_idx = char_state->weapon_id;
    if (char_state->weapon_ammo[weapon_idx] > 0U) {
        char_state->weapon_ammo[weapon_idx] -= 1U;
    }

    return (ret_empty != 0) ? 1 : 0;
}

void level_helper_25(
    OpaquePtr obj_raw,
    s16 *control_raw_s16,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed,
    s32 shot_flag_a,
    s32 shot_flag_b
) {
    OpaquePtr control_opaque = control_raw_s16;
    JfgPlayerControl *control = control_opaque;
    JfgProjSetup25 setup = {0};
    OpaquePtr spawned_raw;

    setup.type_id = 0x13E;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.shot_flag_a = (s8)shot_flag_a;
    setup.shot_flag_b = (s8)shot_flag_b;
    setup.rot_x = rot_x;
    setup.rot_y = rot_y;
    setup.speed = speed;
    setup.owner = obj_raw;

    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }

    mainIncreaseWeaponShots(3U);
    jfgStopControlSound(control);
    amSndPlay(0xE1, &control->sound_handle_C0);
    control->sound_id_53A = 0xE1U;
}

void level_helper_26(
    OpaquePtr obj_raw,
    s16 *control_raw_s16,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed,
    s32 shot_flag_a,
    s32 shot_flag_b,
    s32 shot_flag_c
) {
    OpaquePtr control_opaque = control_raw_s16;
    JfgPlayerControl *control = control_opaque;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    const Wave3aCamLvlJfgCharWeaponState *char_state = char_raw;
    u8 weapon_idx = char_state->weapon_id;
    JfgProjSetup26 setup = {0};
    OpaquePtr spawned_raw;

    setup.type_id = 0x50;
    setup.sub_type = 0x24;
    setup.setup_flags_03 = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.shot_flag_a = (s8)shot_flag_a;
    setup.shot_flag_b = (s8)shot_flag_b;
    setup.rot_x = rot_x;
    setup.rot_y = rot_y;
    setup.shot_flag_c = (s8)shot_flag_c;
    setup.spawn_flag_11 = 0;
    setup.weapon_id = weapon_idx;
    setup.owner_flag_13 = -1;
    setup.speed = speed;
    setup.owner = obj_raw;
    setup.table_113_entry = jfgGetWeaponTable113Entry(weapon_idx);
    setup.table_114_entry = jfgGetWeaponTable114Entry(weapon_idx);

    mainIncreaseWeaponShots((s32)weapon_idx);

    if (weapon_idx == JFG_WEAPON_PLASMA_OR_MG) {
        if ((control->sound_handle_C0 == 0) || (control->sound_id_53A != 8U)) {
            jfgStopControlSound(control);
            amSndPlay(8, &control->sound_handle_C0);
            control->sound_id_53A = 8U;
        }
    } else {
        jfgStopControlSound(control);
        weapon_idx = char_state->weapon_id;

        if ((weapon_idx == JFG_WEAPON_SNIPER_OR_PISTOL) && (control->weapon_mode_568 == 0x0BU)) {
            control->sound_id_53A = 3U;
            amSndPlay(3, &control->sound_handle_C0);
        } else if (shot_flag_a != 0) {
            control->sound_id_53A = 3U;
            amSndPlay(3, &control->sound_handle_C0);
            control->flags_540 |= 2U;
        } else {
            control->sound_id_53A = 0x0EU;
            amSndPlay(0x0E, &control->sound_handle_C0);
        }
    }

    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }
}

void level_helper_27(
    OpaquePtr obj_raw,
    s16 *control_raw_s16,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed,
    s32 shot_flag_a,
    s32 burst_count
) {
    OpaquePtr control_opaque = control_raw_s16;
    JfgPlayerControl *control = control_opaque;
    JfgProjSetup27 setup = {0};
    OpaquePtr spawned_raw;

    mainIncreaseWeaponShots(5U);

    setup.type_id = 0xA4;
    setup.sub_type = 0x28;
    setup.setup_flags_03 = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.shot_flag_a = (s8)shot_flag_a;
    setup.burst_count = (u8)burst_count;
    setup.speed = speed;
    setup.owner = obj_raw;
    setup.rot_x = rot_x;
    setup.rot_y = rot_y;
    setup.spawn_flag_24 = 0;
    setup.weapon_id = 5;

    jfgStopControlSound(control);

    setup.offset_angle_a = 0;
    setup.offset_angle_b = (s16)mathRnd(0x40, 0x300);
    if (mathRnd(0, 1) == 1) {
        setup.offset_angle_b = (s16)(-setup.offset_angle_b);
    }
    setup.offset_angle_c = (s16)mathRnd(0, 0x0A);
    setup.delay_frames = (s16)mathRnd(1, 5);
    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }

    setup.offset_angle_a = (s16)(-0x8000);
    setup.burst_count = (u8)(setup.burst_count - 1U);
    setup.offset_angle_b = (s16)mathRnd(0x40, 0x300);
    setup.offset_angle_c = (s16)mathRnd(0, 0x0A);
    setup.delay_frames = (s16)mathRnd(1, 5);
    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }

    setup.offset_angle_a = (s16)(-0x8000);
    setup.burst_count = (u8)(setup.burst_count - 1U);
    setup.offset_angle_b = 0;
    setup.offset_angle_c = 0;
    setup.delay_frames = 0;
    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }

    jfgStopControlSound(control);
    amSndPlay(0x95, &control->sound_handle_C0);
    control->sound_id_53A = 0x95U;
}

void level_helper_28(
    OpaquePtr obj_raw,
    s16 *control_raw_s16,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed,
    s32 shot_flag_a,
    s32 shot_flag_b
) {
    OpaquePtr control_opaque = control_raw_s16;
    JfgPlayerControl *control = control_opaque;
    u8 target_part = 0U;
    OpaquePtr auto_target;
    JfgProjSetup28 setup = {0};
    OpaquePtr spawned_raw;

    mainIncreaseWeaponShots(1U);

    auto_target = GetAutoAimTarget(obj_raw, &target_part);

    setup.type_id = 0xA4;
    setup.sub_type = 0x28;
    setup.setup_flags_03 = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.shot_flag_a = (s8)shot_flag_a;
    setup.shot_flag_b = (auto_target != NULL) ? (s8)shot_flag_b : (s8)((u32)(shot_flag_b & 0xFF) >> 2);
    setup.speed = speed;
    setup.owner = obj_raw;
    setup.target_obj = auto_target;
    setup.rot_x = rot_x;
    setup.rot_y = rot_y;
    setup.weapon_id = 1;
    setup.target_part = target_part;
    setup.homing_flag = 1;

    jfgStopControlSound(control);
    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }

    jfgStopControlSound(control);
    amSndPlay(0x95, &control->sound_handle_C0);
    control->sound_id_53A = 0x95U;
}
