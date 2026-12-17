/* Squaddie weapon firing, burst fire dispatch, unlock triggers, and squad list unlinking. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b18.h"

static f32 clampLeadSpeed(f32 value, f32 min_speed, f32 max_speed) {
    if (value < min_speed) {
        return min_speed;
    }
    if (value > max_speed) {
        return max_speed;
    }
    return value;
}

static f32 computeWeaponLeadSpeed(u32 weapon_type, f32 dist) {
    switch (weapon_type) {
    case 0U:
        return 35.0f;
    case 1U:
        return clampLeadSpeed(dist / 60.0f, 4.0f, 12.0f);
    case 6U:
        return clampLeadSpeed(dist / 90.0f, 3.0f, 5.0f);
    case 12U:
        return 10.0f;
    case 13U:
        return 70.0f;
    case 14U:
        return 60.0f;
    case 15U:
        return 40.0f;
    case 16U:
    case 17U:
        return clampLeadSpeed(dist / 60.0f, 9.0f, 12.0f);
    default:
        return 0.0f;
    }
}

static void selectBoltWeaponSfx(u16 baddy_type, u16 *out_sfx_id, s32 *out_slot) {
    switch (baddy_type) {
    case 0x0029U:
    case 0x002AU:
    case 0x0083U:
    case 0x008DU:
    case 0x00BEU:
    case 0x00DFU:
    case 0x00F2U:
    case 0x0153U:
    case 0x0166U:
    case 0x02CEU:
        *out_sfx_id = JFG_WEAPON_SFX_LASER_ALT;
        *out_slot = 0;
        break;
    case 0x002DU:
    case 0x012FU:
    case 0x0150U:
    case 0x0151U:
    case 0x0152U:
    case 0x01E5U:
        *out_sfx_id = JFG_WEAPON_SFX_LASER_HEAVY;
        *out_slot = 1;
        break;
    case 0x0099U:
    case 0x009CU:
    case 0x00BDU:
    case 0x00EEU:
    case 0x00EFU:
    case 0x00F5U:
    case 0x00F6U:
    case 0x0122U:
    case 0x0269U:
        *out_sfx_id = JFG_WEAPON_SFX_PLASMA;
        *out_slot = 2;
        break;
    case 0x0054U:
    case 0x005FU:
    case 0x006DU:
    case 0x008CU:
        *out_sfx_id = JFG_WEAPON_SFX_PULSE;
        *out_slot = 2;
        break;
    default:
        *out_sfx_id = JFG_WEAPON_SFX_DEFAULT;
        *out_slot = 3;
        break;
    }
}

static void configureThrownProjectile(
    JfgSquadActorObj *proj,
    const Vec3f *muzzle_pos,
    const Vec3f *target_pos,
    f32 lead_speed,
    s16 yaw,
    f32 gravity,
    s32 use_alt_flag
) {
    if (use_alt_flag != 0) {
        proj->state.proj->active_0C = 0;
    } else {
        proj->state.proj->active_0D = 0;
    }
    proj->vel.x = 0.0f;
    proj->vel.y = 0.0f;
    proj->vel.z = -lead_speed;
    proj->head_00.rot_x = yaw;
    proj->rot_y = GetThrowElevation(
        muzzle_pos->x,
        muzzle_pos->y,
        muzzle_pos->z,
        target_pos->x,
        target_pos->y,
        target_pos->z,
        lead_speed,
        gravity,
        0
    );
    proj->rot_z = (s16)mathRnd(0, JFG_WEAPON_THROW_ROLL_MAX);
    jfgSquadComputePitchYawVel(proj);
}

static void spawnDirectWeaponShot(
    JfgSquadDirectShotSetup *setup,
    s16 type_id,
    const Vec3f *muzzle_pos,
    const Vec3f *target_pos,
    u8 team_id,
    JfgSquadActorObj *squaddie_obj,
    f32 min_speed
) {
    setup->type_id = type_id;
    setup->size_bytes = (s8)sizeof(*setup);
    setup->flags_03 = 0;
    setup->pos_x = (s16)(s32)muzzle_pos->x;
    setup->pos_y = (s16)(s32)muzzle_pos->y;
    setup->pos_z = (s16)(s32)muzzle_pos->z;
    setup->vel_x = (s16)(s32)((target_pos->x - muzzle_pos->x) / 10.0f);
    setup->vel_y = (s16)(s32)((target_pos->y - muzzle_pos->y) / 10.0f);
    setup->vel_z = (s16)(s32)((target_pos->z - muzzle_pos->z) / 10.0f);
    setup->team_id = team_id;
    setup->speed_scale = 0x64;
    setup->owner = squaddie_obj;

    jfgSquadPlaySfxXYZ(
        JFG_WEAPON_SFX_HOMING,
        (f32)setup->pos_x,
        (f32)setup->pos_y,
        (f32)setup->pos_z,
        JFG_WEAPON_SFX_PRIORITY,
        NULL
    );
    squadstidyeventlist_step_50(&setup->vel_x, &setup->vel_y, &setup->vel_z, min_speed);
}

static void finishSpawnedWeaponObj(
    OpaquePtr setup_desc,
    JfgSquadUnitRuntime *runtime,
    JfgSquadActorObj *squaddie_obj
) {
    JfgSquadActorObj *spawned = jfgSquadSpawnObject(setup_desc);

    if (spawned == NULL) {
        return;
    }

    spawned->link_3C = 0;
    if ((spawned->obj_type == JFG_WEAPON_DEPEND_TYPE_A) ||
        (spawned->obj_type == JFG_WEAPON_DEPEND_TYPE_B)) {
        runtime->held_obj_A8 = spawned;
        jfgSquadRegisterDependency(spawned, squaddie_obj);
    }
}

void squadsFireWeapon(s32 child_idx, u32 weapon_type, s16 pitch_bias) {
    JfgSquadBaddyCtrl *baddy = jfgSquadBaddyCtrl();
    JfgSquadTargetObj *target = jfgSquadTargetObj();
    JfgSquadUnitRuntime *runtime = jfgSquadUnitRuntime();
    JfgSquadActorObj *squaddie_obj = jfgSquadActorObj();
    const u8 *slot_mask_table = NULL;
    s16 spread = (s16)(baddy->spread_0F << JFG_WEAPON_SPREAD_SHIFT);
    u16 baddy_type;
    Vec3f target_pos;
    Vec3f muzzle_pos;
    f32 dist;
    f32 lead_speed;
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;
    s16 yaw;
    s16 pitch_jitter;

    if (target == NULL) {
        return;
    }

    baddy_type = baddy->baddy_type;
    if ((baddy_type == JFG_BADDY_TYPE_STATE_TARGET) &&
        (target->obj_type == JFG_TARGET_OBJ_TYPE_ALT)) {
        target_pos = target->state_ptr->aim_pos;
    } else {
        target_pos = target->mesh_ptr->center_pos;
    }

    if (baddy_type == JFG_BADDY_TYPE_SLOT_MASKED) {
        slot_mask_table = jfgBaddySlotMaskTable();
    }
    if ((slot_mask_table != NULL) &&
        (((1U << slot_mask_table[child_idx]) & runtime->disabled_child_mask_5A) != 0U)) {
        return;
    }

    squadsGetChildPolyPosition(child_idx, &muzzle_pos.x, &muzzle_pos.y, &muzzle_pos.z);
    dist = GetRange(
        muzzle_pos.x,
        muzzle_pos.y,
        muzzle_pos.z,
        target_pos.x,
        target_pos.y,
        target_pos.z
    );

    lead_speed = computeWeaponLeadSpeed(weapon_type, dist);
    if (lead_speed != 0.0f) {
        f32 lead_time = dist / (lead_speed * jfgSquadGetFrameTimeScale());

        target_pos.x += lead_time * target->vel.x;
        target_pos.y += lead_time * target->vel.y;
        target_pos.z += lead_time * target->vel.z;
    }

    delta_x = target_pos.x - muzzle_pos.x;
    delta_y = (target_pos.y - muzzle_pos.y) + (f32)pitch_bias;
    delta_z = target_pos.z - muzzle_pos.z;

    yaw = (s16)(Arctanf(delta_x, delta_z) + JFG_WEAPON_YAW_FLIP);
    yaw = (s16)(yaw + (s16)mathRnd((s32)(-spread), (s32)spread));
    pitch_jitter = (s16)mathRnd((s32)(s16)((-spread) >> 1), (s32)(s16)(spread >> 1));

    switch (weapon_type) {
    case 0U:
    case 13U: {
        JfgSquadBulletSetup bullet = {0};
        u16 sfx_id = 0U;
        s32 sound_slot = 0;
        s8 *active_flags = jfgWeaponSoundActiveFlags();
        s32 *sound_handles = jfgWeaponSoundHandles();

        bullet.type_id = JFG_WEAPON_OBJ_BOLT;
        bullet.size_bytes = (s8)sizeof(bullet);
        bullet.flags_03 = 0;
        bullet.yaw = yaw;
        bullet.pos_x = (s16)(s32)muzzle_pos.x;
        bullet.pos_y = (s16)(s32)muzzle_pos.y;
        bullet.pos_z = (s16)(s32)muzzle_pos.z;
        bullet.pitch = (s16)(
            Arctanf(delta_y, sqrtf((delta_x * delta_x) + (delta_z * delta_z))) + pitch_jitter
        );
        bullet.speed = lead_speed;
        bullet.team_id = (u8)(baddy->team_27 + 1U);
        bullet.life_ticks = 0x3C;
        bullet.param_10 = 0;
        bullet.param_11 = 0;
        bullet.reserved_1C = 0;
        bullet.reserved_20 = 0;
        bullet.damage = 0x64;
        bullet.param_13 = -1;
        bullet.owner = squaddie_obj;

        selectBoltWeaponSfx(baddy->baddy_type, &sfx_id, &sound_slot);
        if (active_flags[sound_slot] == 0) {
            if (sound_handles[sound_slot] != 0) {
                amSndStopXYZ(sound_handles[sound_slot]);
            }
            jfgSquadPlaySfxXYZ(
                sfx_id,
                (f32)bullet.pos_x,
                (f32)bullet.pos_y,
                (f32)bullet.pos_z,
                JFG_WEAPON_SFX_PRIORITY,
                &sound_handles[sound_slot]
            );
            active_flags[sound_slot] = 1;
        }

        if (runtime->muzzle_obj_B4 == NULL) {
            JfgSquadMuzzleSetup muzzle_setup = {0};
            JfgSquadActorObj *muzzle_obj;

            muzzle_setup.type_id = JFG_WEAPON_OBJ_MUZZLE;
            muzzle_setup.size_bytes = (s8)sizeof(muzzle_setup);
            muzzle_setup.pos_x = 0;
            muzzle_setup.pos_y = 0;
            muzzle_setup.pos_z = 0;
            muzzle_setup.child_idx = (s8)child_idx;
            muzzle_setup.param_0B = 0;

            muzzle_obj = jfgSquadSpawnObject(&muzzle_setup);
            runtime->muzzle_obj_B4 = muzzle_obj;
            if (muzzle_obj != NULL) {
                muzzle_obj->owner_88 = squaddie_obj;
                muzzle_obj->link_3C = 0;
                muzzle_obj->pos = squaddie_obj->pos;
                muzzle_obj->field_2E = squaddie_obj->field_2E;
            }
        }

        finishSpawnedWeaponObj(&bullet, runtime, squaddie_obj);
        break;
    }

    case 1U: {
        JfgSquadActorObj *held = runtime->held_obj_A8;

        if (held != NULL) {
            configureThrownProjectile(
                held,
                &muzzle_pos,
                &target_pos,
                lead_speed,
                yaw,
                gMod003_squadstidyeventlist_data_26,
                0
            );
            jfgSquadPlaySfxXYZ(
                JFG_WEAPON_SFX_THROW,
                held->pos.x,
                held->pos.y,
                held->pos.z,
                JFG_WEAPON_SFX_PRIORITY,
                NULL
            );
        }
        break;
    }

    case 2U: {
        JfgSquadMeleeHitSetup melee_setup = {0};
        JfgSquadActorObj *hit_obj;

        squaddie_obj->action_state_84 |= (child_idx + 4);
        melee_setup.type_id = JFG_WEAPON_OBJ_MELEE_HIT;
        melee_setup.size_bytes = (s8)sizeof(melee_setup);
        melee_setup.flags_03 = 0;
        melee_setup.pos_x = (s16)(s32)muzzle_pos.x;
        melee_setup.pos_y = (s16)(s32)muzzle_pos.y;
        melee_setup.pos_z = (s16)(s32)muzzle_pos.z;

        hit_obj = jfgSquadSpawnObject(&melee_setup);
        if (hit_obj != NULL) {
            hit_obj->link_3C = 0;
            hit_obj->flags_06 = (s16)(hit_obj->flags_06 | JFG_WEAPON_HIT_FLAGS_BIT);
            hit_obj->state.proj->owner_00 = squaddie_obj;
            if (runtime->held_obj_A8 != NULL) {
                objFreeObject(runtime->held_obj_A8);
            }
            runtime->held_obj_A8 = hit_obj;
            jfgSquadInitMeleeHit(hit_obj);
        }
        break;
    }

    case 3U:
        if (runtime->held_obj_A8 != NULL) {
            objFreeObject(runtime->held_obj_A8);
            runtime->held_obj_A8 = NULL;
        }
        squaddie_obj->action_state_84 &= ~(child_idx + 4);
        break;

    case 5U:
        if ((runtime->held_obj_A8 == NULL) || (runtime->held_obj_A8->head_00.active_00 == 0U)) {
            break;
        }
        /* fall through */
    case 4U: {
        JfgSquadBurstSetup burst_setup = {0};

        burst_setup.type_id = JFG_WEAPON_OBJ_BURST;
        burst_setup.size_bytes = (s8)sizeof(burst_setup);
        burst_setup.flags_03 = 0;
        burst_setup.pos_x = (s16)(s32)muzzle_pos.x;
        burst_setup.pos_y = (s16)(s32)muzzle_pos.y;
        burst_setup.pos_z = (s16)(s32)muzzle_pos.z;
        burst_setup.owner = squaddie_obj;

        jfgSquadPlaySfxXYZ(
            JFG_WEAPON_SFX_BURST,
            (f32)burst_setup.pos_x,
            (f32)burst_setup.pos_y,
            (f32)burst_setup.pos_z,
            JFG_WEAPON_SFX_PRIORITY,
            NULL
        );
        finishSpawnedWeaponObj(&burst_setup, runtime, squaddie_obj);
        break;
    }

    case 6U: {
        JfgSquadGrenadeSetup grenade_setup = {0};

        grenade_setup.type_id = JFG_WEAPON_OBJ_GRENADE;
        grenade_setup.size_bytes = (s8)sizeof(grenade_setup);
        grenade_setup.flags_03 = 0;
        grenade_setup.yaw = yaw;
        grenade_setup.pos_x = (s16)(s32)muzzle_pos.x;
        grenade_setup.pos_y = (s16)(s32)muzzle_pos.y;
        grenade_setup.pos_z = (s16)(s32)muzzle_pos.z;
        grenade_setup.pitch = GetThrowElevation(
            muzzle_pos.x,
            muzzle_pos.y,
            muzzle_pos.z,
            target_pos.x,
            target_pos.y,
            target_pos.z,
            lead_speed,
            gMod003_squadstidyeventlist_data_27,
            0
        );
        grenade_setup.speed = lead_speed;
        grenade_setup.team_id = (u8)(baddy->team_27 + 1U);
        grenade_setup.life_ticks = 0x1E;
        grenade_setup.owner = squaddie_obj;

        jfgSquadPlaySfxXYZ(
            JFG_WEAPON_SFX_THROW,
            (f32)grenade_setup.pos_x,
            (f32)grenade_setup.pos_y,
            (f32)grenade_setup.pos_z,
            JFG_WEAPON_SFX_PRIORITY,
            NULL
        );
        finishSpawnedWeaponObj(&grenade_setup, runtime, squaddie_obj);
        break;
    }

    case 10U:
        if ((jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) &&
            (runtime->beam_obj_AC == NULL)) {
            JfgSquadBeamSetup beam_setup = {0};
            JfgSquadActorObj *beam_obj;

            beam_setup.type_id = JFG_WEAPON_OBJ_BEAM;
            beam_setup.size_bytes = (s8)sizeof(beam_setup);
            beam_setup.pos_x = (s16)(s32)muzzle_pos.x;
            beam_setup.pos_y = (s16)(s32)muzzle_pos.y;
            beam_setup.pos_z = (s16)(s32)muzzle_pos.z;
            beam_setup.target_pos = target_pos;
            beam_setup.team_id = (u8)(baddy->team_27 + 1U);
            beam_setup.owner = squaddie_obj;
            beam_setup.param_20 = 0;
            beam_setup.param_24 = 0;

            beam_obj = jfgSquadSpawnObject(&beam_setup);
            if (beam_obj != NULL) {
                beam_obj->link_3C = 0;
                runtime->beam_obj_AC = beam_obj;
            }
        }
        break;

    case 12U:
        if (jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) {
            JfgSquadHomingSetup homing_setup = {0};

            homing_setup.type_id = JFG_WEAPON_OBJ_HOMING;
            homing_setup.size_bytes = (s8)sizeof(homing_setup);
            homing_setup.flags_03 = 0;
            homing_setup.pos_x = (s16)(s32)muzzle_pos.x;
            homing_setup.pos_y = (s16)(s32)muzzle_pos.y;
            homing_setup.pos_z = (s16)(s32)muzzle_pos.z;
            homing_setup.team_id = (u8)(baddy->team_27 + 1U);
            homing_setup.speed_scale = 0x64;
            homing_setup.speed = lead_speed;
            homing_setup.owner = squaddie_obj;
            homing_setup.target = target;
            homing_setup.rot_x = squaddie_obj->head_00.rot_x;
            homing_setup.param_20 = 0;
            homing_setup.param_24 = 1U;
            homing_setup.param_25 = 0xFFU;
            homing_setup.param_26 = 1U;

            jfgSquadPlaySfxXYZ(
                JFG_WEAPON_SFX_HOMING,
                (f32)homing_setup.pos_x,
                (f32)homing_setup.pos_y,
                (f32)homing_setup.pos_z,
                JFG_WEAPON_SFX_PRIORITY,
                NULL
            );
            finishSpawnedWeaponObj(&homing_setup, runtime, squaddie_obj);
        }
        break;

    case 14U:
        if (jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) {
            JfgSquadDirectShotSetup direct_setup = {0};

            spawnDirectWeaponShot(
                &direct_setup,
                JFG_WEAPON_OBJ_DIRECT_FAST,
                &muzzle_pos,
                &target_pos,
                (u8)(baddy->team_27 + 1U),
                squaddie_obj,
                60.0f
            );
            finishSpawnedWeaponObj(&direct_setup, runtime, squaddie_obj);
        }
        break;

    case 15U:
        if (jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) {
            JfgSquadDirectShotSetup direct_setup = {0};

            spawnDirectWeaponShot(
                &direct_setup,
                JFG_WEAPON_OBJ_DIRECT_MED,
                &muzzle_pos,
                &target_pos,
                (u8)(baddy->team_27 + 1U),
                squaddie_obj,
                40.0f
            );
            finishSpawnedWeaponObj(&direct_setup, runtime, squaddie_obj);
        }
        break;

    case 16U: {
        JfgSquadActorObj *held = runtime->held_obj_A8;

        if (held != NULL) {
            configureThrownProjectile(
                held,
                &muzzle_pos,
                &target_pos,
                lead_speed,
                yaw,
                gMod003_squadstidyeventlist_data_28,
                1
            );
            jfgSquadPlaySfxXYZ(
                JFG_WEAPON_SFX_THROW,
                held->pos.x,
                held->pos.y,
                held->pos.z,
                JFG_WEAPON_SFX_PRIORITY,
                NULL
            );
        }
        break;
    }

    case 17U:
        if (jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) {
            JfgSquadArcShotSetup arc_setup = {0};
            JfgSquadActorObj *spawned;

            arc_setup.type_id = (weapon_type == 16U) ? JFG_WEAPON_OBJ_ALT_PROJ_A : JFG_WEAPON_OBJ_ALT_PROJ_B;
            arc_setup.size_bytes = (s8)sizeof(arc_setup);
            arc_setup.flags_03 = 0;
            arc_setup.pos_x = (s16)(s32)muzzle_pos.x;
            arc_setup.pos_y = (s16)(s32)muzzle_pos.y;
            arc_setup.pos_z = (s16)(s32)muzzle_pos.z;
            arc_setup.team_id = (u8)(baddy->team_27 + 1U);
            arc_setup.life_ticks = 0x1E;
            arc_setup.yaw = yaw;
            arc_setup.pitch = GetThrowElevation(
                muzzle_pos.x,
                muzzle_pos.y,
                muzzle_pos.z,
                target_pos.x,
                target_pos.y + 20.0f,
                target_pos.z,
                lead_speed,
                gMod003_squadstidyeventlist_data_29,
                0
            );
            arc_setup.speed = lead_speed;
            arc_setup.owner = squaddie_obj;
            arc_setup.param_18 = (s8)child_idx;

            jfgSquadPlaySfxXYZ(
                JFG_WEAPON_SFX_THROW,
                (f32)arc_setup.pos_x,
                (f32)arc_setup.pos_y,
                (f32)arc_setup.pos_z,
                JFG_WEAPON_SFX_PRIORITY,
                NULL
            );
            spawned = jfgSquadSpawnObject(&arc_setup);
            if (spawned != NULL) {
                spawned->link_3C = 0;
                configureThrownProjectile(
                    spawned,
                    &muzzle_pos,
                    &target_pos,
                    lead_speed,
                    yaw,
                    gMod003_squadstidyeventlist_data_30,
                    1
                );
            }
        }
        break;

    case 18U:
        if (jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) {
            JfgSquadArcShotSetup arc_setup = {0};

            arc_setup.type_id = JFG_WEAPON_OBJ_ALT_ARC;
            arc_setup.size_bytes = (s8)sizeof(arc_setup);
            arc_setup.flags_03 = 0;
            arc_setup.pos_x = (s16)(s32)muzzle_pos.x;
            arc_setup.pos_y = (s16)(s32)muzzle_pos.y;
            arc_setup.pos_z = (s16)(s32)muzzle_pos.z;
            arc_setup.yaw = 0;
            arc_setup.pitch = 0;
            arc_setup.speed = 0.0f;
            arc_setup.team_id = (u8)(baddy->team_27 + 0x0AU);
            arc_setup.life_ticks = 0x1E;
            arc_setup.owner = squaddie_obj;
            arc_setup.param_18 = 1;
            arc_setup.param_19 = (s8)child_idx;

            finishSpawnedWeaponObj(&arc_setup, runtime, squaddie_obj);
        }
        break;

    case 19U:
        if (jfgSquadGetFreeRamBytes() >= JFG_FREE_RAM_SPAWN_MIN) {
            JfgSquadArcShotSetup arc_setup = {0};

            arc_setup.type_id = JFG_WEAPON_OBJ_ALT_PROJ_A;
            arc_setup.size_bytes = (s8)sizeof(arc_setup);
            arc_setup.flags_03 = 0;
            arc_setup.pos_x = (s16)(s32)muzzle_pos.x;
            arc_setup.pos_y = (s16)(s32)muzzle_pos.y;
            arc_setup.pos_z = (s16)(s32)muzzle_pos.z;
            arc_setup.yaw = 0;
            arc_setup.pitch = 0;
            arc_setup.speed = 0.0f;
            arc_setup.team_id = (u8)(baddy->team_27 + 0x0AU);
            arc_setup.life_ticks = 0x1E;
            arc_setup.owner = squaddie_obj;
            arc_setup.param_18 = (s8)child_idx;

            finishSpawnedWeaponObj(&arc_setup, runtime, squaddie_obj);
        }
        break;

    default:
        break;
    }
}

void squadstidyeventlist_step_65(void) {
    JfgSquadActorObj *squaddie_obj = jfgSquadActorObj();
    JfgSquadUnitRuntime *runtime = jfgSquadUnitRuntime();
    JfgSquadBaddyCtrl *baddy = jfgSquadBaddyCtrl();
    const JfgSquadAnimInfo *anim_info = jfgSquadGetAnimInfo(squaddie_obj);
    const JfgAnimWeaponEntry *weapon_table = jfgAnimWeaponTable();
    s16 pitch_bias = 0;
    u32 anim_idx;
    s32 pass;

    if (((runtime->flags_00 & JFG_SQUAD_RUNTIME_PITCH_FLAG) == 0U) &&
        ((baddy->flags_28 & JFG_SQUAD_BADDY_FLAG_PITCH_BIAS) != 0U)) {
        pitch_bias = JFG_SQUAD_BADDY_PITCH_BIAS_VAL;
        runtime->flags_00 |= JFG_SQUAD_RUNTIME_PITCH_FLAG;
    }

    anim_idx = (anim_info->flags_04 << 10) >> 25;
    if (anim_idx == JFG_WEAPON_ANIM_INVALID) {
        return;
    }

    for (pass = JFG_WEAPON_PASS_COUNT - 1; pass >= 0; pass--) {
        u32 slot = JFG_WEAPON_SLOT_EMPTY;

        switch (pass) {
        case 0:
            slot = runtime->weapon_bits_04 >> 29;
            break;
        case 1:
            slot = (runtime->weapon_bits_04 << 3) >> 29;
            break;
        case 2:
            slot = (runtime->weapon_bits_04 << 6) >> 29;
            break;
        case 3:
            slot = (runtime->weapon_bits_04 << 9) >> 29;
            break;
        default:
            break;
        }

        if (slot != JFG_WEAPON_SLOT_EMPTY) {
            const JfgAnimWeaponEntry *entry = &weapon_table[anim_idx];

            squadsFireWeapon(
                (s32)entry->fire_params[slot],
                (u32)entry->fire_params[JFG_WEAPON_PASS_COUNT + slot],
                pitch_bias
            );
        }
    }
}

void squadstidyeventlist_step_66(OpaquePtr state_raw, s32 unlock_arg) {
    JfgSquadBaddyCtrl *baddy = state_raw;
    u8 door_id = baddy->door_id_75;

    baddy->status_30 = JFG_SQUAD_BADDY_STATUS_UNLOCKED;
    if ((door_id != 0U) && ((baddy->flags_28 & JFG_SQUAD_BADDY_FLAG_DOOR_UNLOCKED) == 0U)) {
        doorUnlock((s32)door_id, unlock_arg & 0xFFFF);
        baddy->flags_28 = (u16)(baddy->flags_28 | JFG_SQUAD_BADDY_FLAG_DOOR_UNLOCKED);
    }
}

void TidyLinkedList(OpaquePtr actor_raw) {
    JfgSquadActorObj *actor = actor_raw;
    JfgSquadUnitRuntime *runtime = actor->state.runtime;
    JfgSquadActorObj *leader_obj;
    JfgSquadBaddyCtrl *baddy;
    JfgSquadActorObj *cur_obj;
    u32 remaining;

    if ((runtime->flags_00 & (u32)JFG_SQUAD_RUNTIME_REMOVED_FLAG) != 0U) {
        return;
    }

    leader_obj = runtime->leader_obj_24;
    if (leader_obj == NULL) {
        return;
    }

    baddy = leader_obj->state.raw;
    baddy->squad_count_00 = (u8)(baddy->squad_count_00 - 1U);
    if ((baddy->squad_count_00 == 0U) && (baddy->squad_target_01 == baddy->squad_cur_63)) {
        if (((baddy->flags_28 & JFG_SQUAD_BADDY_FLAG_ALT_END) != 0U) ||
            (baddy->status_30 == JFG_SQUAD_BADDY_STATUS_ALT)) {
            baddy->status_30 = JFG_SQUAD_BADDY_STATUS_COMPLETE;
            baddy->timer_2E = JFG_SQUAD_BADDY_COMPLETE_TIMER;
            baddy->squad_cur_63 = 0U;
        } else {
            squadstidyeventlist_step_66(baddy, JFG_SQUAD_UNLOCK_PARAM_DEFAULT);
        }
    }

    if ((baddy->flags_28 & JFG_SQUAD_BADDY_FLAG_TRANSFER) != 0U) {
        JfgSquadActorObj *fallback_obj = jfgSquadFindFallbackMember(leader_obj);

        if (fallback_obj != NULL) {
            fallback_obj->state.runtime->formation_slot_15 = runtime->formation_slot_15;
        }
    }

    cur_obj = baddy->head_obj_58;
    if (cur_obj == actor) {
        baddy->head_obj_58 = cur_obj->state.runtime->next_squaddie_28;
        return;
    }

    remaining = baddy->squad_count_00;
    while (remaining != 0U) {
        JfgSquadUnitRuntime *cur_state = cur_obj->state.runtime;

        cur_obj = cur_state->next_squaddie_28;
        if (cur_obj == actor) {
            cur_state->next_squaddie_28 = cur_obj->state.runtime->next_squaddie_28;
            return;
        }
        remaining--;
    }
}
