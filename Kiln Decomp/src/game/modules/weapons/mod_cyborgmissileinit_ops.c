/* Grenade control tick, homing/spiral missile init and control, and weapon pickup init. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b01.h"

void grenadeControl(OpaquePtr obj_raw, s32 delta_ticks) {
    JfgWeaponObj *obj = obj_raw;
    JfgGrenadeState *state = obj->state_ptr;
    JfgWeaponPhysState *phys = obj->phys_state;

    runlinkSetDestructTimer(gMod102_grenadeinit_data_1, 2, 2);
    state->lifetime = (s16)(state->lifetime - delta_ticks);

    if (state->lifetime <= 0) {
        grenadeDestroy(obj);
        return;
    }

    if (state->is_attached != 0U) {
        JfgWeaponObj *owner = state->owner_obj;
        JfgWeaponSpriteSlot *slot = owner->part_slots[owner->part_index];

        obj->trigger_state = 0;
        if (slot != NULL) {
            if ((slot->active_flag != 0) && (owner->obj_type == JFG_WPN_OBJ_TYPE_SQUADDIE)) {
                SquaddieLightAndAnimate(owner);
            }
            obj->pos = slot->attach_points[state->attach_part];
        }
        return;
    }

    if (phys->flags & JFG_WPN_PHYS_FLAG_RESTING) {
        squadsAddInterestingEvent(
            jfgObjToS32Addr(obj),
            (s16)(s32)obj->pos.x,
            (s16)(s32)obj->pos.y,
            (s16)(s32)obj->pos.z,
            1U,
            2U,
            0U
        );
    } else {
        f32 speed_factor = phys->speed * 0.25f;

        if (speed_factor > 1.0f) {
            speed_factor = 1.0f;
        }
        state->spin_angle = (s16)(s32)((f32)state->spin_angle + (256.0f * speed_factor * (f32)delta_ticks));
        texAnimateSprite(
            jfgSpriteSlotAsBytes(obj->part_slots[0]),
            &state->anim_flags,
            (s32)(10.0f * speed_factor),
            &obj->anim_frame,
            delta_ticks
        );
    }

    obj->rot_z = state->spin_angle;
    if (state->anim_flags & 2) {
        obj->rot_z = (s16)(obj->rot_z + 0x8000);
    }

    if (((phys->flags & JFG_WPN_PHYS_FLAG_LIQUID) == 0U) && (phys->speed > 2.0f)) {
        obj->trigger_state = 1;
        partUpdateTriggers(obj, delta_ticks);
    } else if (((phys->flags & JFG_WPN_PHYS_FLAG_LIQUID) != 0U) &&
               ((phys->ground_y - obj->pos.y) > 10.0f)) {
        obj->trigger_state = 8;
        partUpdateTriggers(obj, delta_ticks);
    } else {
        obj->trigger_state = 0;
    }
}

void missileInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgWeaponObj *obj = obj_raw;
    const JfgMissileInitParams *params = params_raw;
    JfgMissileState *state = obj->state_ptr;
    u8 missile_type;

    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = -params->speed;
    obj->rot_x = params->yaw;
    obj->rot_z = 0;
    obj->rot_y = params->pitch;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    state->hit_state = 0;
    state->hit_surface_flags = 0;
    state->speed = -params->speed;
    missile_type = params->missile_type;
    state->missile_type = missile_type;
    state->target_obj = params->target_obj;
    state->target_part = params->target_part;
    state->base_pos = obj->pos;
    state->param_39 = params->param_26;

    if (missile_type != JFG_WPN_MISSILE_TYPE_HOMING) {
        Vec3f offset;

        state->spiral_radius = params->spiral_radius;
        state->spiral_radius_step = params->spiral_radius_step;
        state->spiral_angle = params->spiral_angle;
        state->spiral_angle_step = params->spiral_angle_step;

        offset.x = Sinf((u32)(s32)state->spiral_angle) * (f32)state->spiral_radius;
        offset.y = Cosf((s32)state->spiral_angle) * (f32)state->spiral_radius;
        offset.z = 0.0f;
        jfgPointListRPY(1, &obj->rot_x, &offset, &offset);

        obj->pos.x += offset.x;
        obj->pos.y += offset.y;
        obj->pos.z += offset.z;
    } else {
        state->spiral_radius = 0;
        state->spiral_radius_step = 0;
        state->spiral_angle = 0;
        state->spiral_angle_step = 0;
        objRegisterDependancy(jfgObjAsBytePtrArr(obj), state->target_obj);
    }

    state->hit_pos = obj->pos;
    state->lifetime = (s16)objTvTimes((s32)params->lifetime_param * 6);
    state->owner_obj = params->owner_obj;

    hitInitObjectHit(
        jfgObjAsHitTarget(obj),
        (s16)(((s32)params->team_id + 1) << 8),
        1,
        4,
        0,
        0,
        0,
        2.0f,
        2.0f,
        -1.0f,
        1.0f,
        0x11U
    );

    obj->extra.missile.tag = (s32)obj->link_4C->tag_06;
    if ((f32)state->spiral_radius == 0.0f) {
        obj->extra.missile.light_ptr = trackLightAdd(
            obj->pos.x,
            obj->pos.y,
            obj->pos.z,
            500.0f,
            300.0f,
            0xFF,
            0xE0,
            0
        );
    } else {
        obj->extra.missile.light_ptr = NULL;
    }
}

static s16 missileClampTurnStep(s32 angle_diff) {
    s16 step = (s16)(angle_diff >> 3);

    if (step > JFG_WPN_HOMING_TURN_LIMIT) {
        step = JFG_WPN_HOMING_TURN_LIMIT;
    }
    if (step < -JFG_WPN_HOMING_TURN_LIMIT) {
        step = -JFG_WPN_HOMING_TURN_LIMIT;
    }
    return step;
}

void missileControl(OpaquePtr obj_raw, s32 delta_ticks) {
    JfgWeaponObj *obj = obj_raw;
    JfgMissileState *state = obj->state_ptr;
    f32 dt = (f32)delta_ticks;
    s16 link_tag;

    runlinkSetDestructTimer(gMod113_missileinit_data_1, 2, 2);
    state->lifetime = (s16)(state->lifetime - delta_ticks);

    link_tag = obj->link_4C->tag_06;
    if ((state->lifetime > 0) && (link_tag > 0) && (state->hit_state == 0) &&
        (obj->extra.missile.tag == (s32)link_tag)) {
        JfgWeaponTrackNearestHit hit;
        u8 hit_res;

        if (state->missile_type == JFG_WPN_MISSILE_TYPE_HOMING) {
            JfgWeaponObj *target = state->target_obj;

            if ((target != NULL) && (target->link_4C == NULL)) {
                state->target_obj = NULL;
                target = NULL;
            }

            if (target != NULL) {
                s32 step;

                if ((state->target_part != JFG_WPN_TARGET_CENTER_PART) &&
                    ((s32)state->target_part >= (s32)target->link_4C->part_count)) {
                    state->target_part = JFG_WPN_TARGET_CENTER_PART;
                }

                for (step = 0; step < delta_ticks; step++) {
                    JfgWeaponTrackLink4C *tlink = state->target_obj->link_4C;
                    Vec3f target_pos;
                    f32 dx;
                    f32 dy;
                    f32 dz;
                    f32 horiz_dist;
                    s16 desired_yaw;
                    s16 desired_pitch;

                    if (state->target_part == JFG_WPN_TARGET_CENTER_PART) {
                        target_pos = tlink->center_pos;
                    } else {
                        target_pos = tlink->parts[state->target_part].pos;
                    }

                    dx = obj->pos.x - target_pos.x;
                    dy = obj->pos.y - target_pos.y;
                    dz = obj->pos.z - target_pos.z;
                    horiz_dist = sqrtf((dx * dx) + (dz * dz));

                    desired_yaw = (dz == 0.0f) ? 0 : (s16)Arctanf(dx, dz);
                    desired_pitch = (horiz_dist == 0.0f) ? 0 : (s16)(-Arctanf(dy, horiz_dist));

                    obj->rot_x = (s16)(obj->rot_x + missileClampTurnStep(mathDiffAngle((s32)obj->rot_x, (s32)desired_yaw)));
                    obj->rot_y = (s16)(obj->rot_y + missileClampTurnStep(mathDiffAngle((s32)obj->rot_y, (s32)desired_pitch)));
                }
            }

            obj->vel.x = 0.0f;
            obj->vel.y = 0.0f;
            obj->vel.z = state->speed;
            mathOneFloatPY(&obj->rot_x, &obj->vel);
            objMoveXYZ(obj, obj->vel.x * dt, obj->vel.y * dt, obj->vel.z * dt);
        } else {
            Vec3f offset;

            state->base_pos.x += obj->vel.x * dt;
            state->base_pos.y += obj->vel.y * dt;
            state->base_pos.z += obj->vel.z * dt;
            state->spiral_radius = (s16)(state->spiral_radius + (state->spiral_radius_step * delta_ticks));

            if (state->spiral_radius == 0) {
                obj->rot_z = (s16)(obj->rot_z + (delta_ticks << 10));
                offset.x = 0.0f;
                offset.y = 0.0f;
                offset.z = 0.0f;
            } else {
                state->spiral_angle = (s16)(state->spiral_angle + (state->spiral_angle_step * delta_ticks));
                if (state->spiral_radius >= 0x33) {
                    state->spiral_radius = 0x32;
                }
                offset.x = Sinf((u32)(s32)state->spiral_angle) * (f32)state->spiral_radius;
                offset.y = Cosf((s32)state->spiral_angle) * (f32)state->spiral_radius;
                offset.z = 0.0f;
                mathOneFloatRPY(&obj->rot_x, &offset);
            }

            objMoveXYZ(
                obj,
                (offset.x + state->base_pos.x) - obj->pos.x,
                (offset.y + state->base_pos.y) - obj->pos.y,
                (offset.z + state->base_pos.z) - obj->pos.z
            );
        }

        hit_res = (u8)trackNearestIntersection(
            jfgObjToS32Addr(obj),
            &obj->link_4C->center_pos,
            &obj->pos,
            &hit,
            0,
            0
        );
        state->hit_state = hit_res;

        if (hit_res != 0U) {
            f32 horiz_normal;

            if (hit.hit_obj == NULL) {
                state->hit_state = (u8)(hit_res | 2U);
            }
            state->hit_pos = hit.hit_pos;
            state->hit_surface_flags = hit.surface_flags;
            objMoveXYZ(
                obj,
                state->hit_pos.x - obj->pos.x,
                state->hit_pos.y - obj->pos.y,
                state->hit_pos.z - obj->pos.z
            );

            state->impact_yaw = (s16)(Arctanf(hit.normal.x, hit.normal.z) + 0x8000);
            horiz_normal = sqrtf((hit.normal.x * hit.normal.x) + (hit.normal.z * hit.normal.z));
            state->impact_pitch = (s16)Arctanf(hit.normal.y, horiz_normal);
        }

        if (obj->extra.missile.light_ptr != NULL) {
            trackLightMove(obj->extra.missile.light_ptr, obj->pos.x, obj->pos.y, obj->pos.z);
        }

        obj->trigger_state = (state->spiral_radius == 0) ? 1 : 3;
        partUpdateTriggers(obj, delta_ticks);
        return;
    }

    if ((state->hit_surface_flags & JFG_WPN_SURFACE_WATER_MASK) &&
        !(state->hit_surface_flags & JFG_WPN_SURFACE_NO_SPLASH_MASK)) {
        JfgSplashSetup setup = {0};
        JfgWeaponObj *splash_obj;

        jfgAmSndPlayXYZ(JFG_WPN_SFX_WATER_SPLASH, obj->pos, 4U, NULL);
        setup.type_id = JFG_WPN_OBJ_TYPE_SPLASH_SETUP;
        setup.param_02 = 0x10;
        setup.pos_x = (s16)(s32)state->hit_pos.x;
        setup.pos_y = (s16)(s32)state->hit_pos.y;
        setup.pos_z = (s16)(s32)state->hit_pos.z;
        setup.param_0A = 0x100;
        setup.scale = 20.0f;

        splash_obj = jfgSetupSplashObj(&setup);
        if (splash_obj != NULL) {
            splash_obj->spawn_3C = NULL;
        }
    } else {
        JfgWeaponObj *owner = state->owner_obj;
        s16 exp_x = (s16)(s32)obj->pos.x;
        s16 exp_y = (s16)(s32)obj->pos.y;
        s16 exp_z = (s16)(s32)obj->pos.z;

        jfgAmSndPlayXYZ(JFG_WPN_SFX_MISSILE_EXPLODE, obj->pos, 4U, NULL);
        if ((owner != NULL) && (owner->obj_type != JFG_WPN_OBJ_TYPE_PLAYER)) {
            owner = NULL;
        }

        if (state->missile_type == JFG_WPN_MISSILE_TYPE_HOMING) {
            JfgMissileBlastSetup blast_setup = {0};
            JfgWeaponObj *blast_obj;

            blast_setup.type_id = JFG_WPN_OBJ_TYPE_MISSILE_BLAST;
            blast_setup.pos_x = exp_x;
            blast_setup.pos_y = exp_y;
            blast_setup.pos_z = exp_z;
            blast_setup.rot_x = state->impact_yaw;
            blast_setup.rot_y = state->impact_pitch;
            blast_setup.hit_bit0 = (u8)(state->hit_state & 1U);
            blast_setup.blast_mode_11 = 1;
            blast_setup.level_byte = jfgGetLevelDesc()->level_blast_byte_E2;
            blast_setup.hit_bit1 = (u8)(state->hit_state & 2U);
            blast_setup.owner_obj = owner;

            blast_obj = jfgSetupMissileBlastObj(&blast_setup);
            if (blast_obj != NULL) {
                blast_obj->spawn_3C = NULL;
            }

            /* TODO: game_api.h types explosionAddBlast arg 6 (weapon_type) as f32; binary passes u8 in 0x18($sp). */
            explosionAddBlast(
                obj->pos.x,
                obj->pos.y,
                obj->pos.z,
                120.0f,
                120.0f,
                gMod113_missileinit_data_2,
                (f32)jfgMissileBlastWeaponType(state->missile_type),
                jfgObjToS32Addr(owner)
            );
        } else {
            explosionStart(
                2,
                exp_x,
                exp_y,
                exp_z,
                (s32)jfgMissileBlastWeaponType(state->missile_type),
                jfgObjToS32Addr(owner)
            );
        }

        squadsAddInterestingEvent(0, exp_x, exp_y, exp_z, 5U, 1U, JFG_WPN_SFX_MISSILE_EXPLODE);
    }

    if (obj->extra.missile.light_ptr != NULL) {
        trackLightDelete(obj->extra.missile.light_ptr);
    }
    objFreeObject(obj);
}

void weaponPickupInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgWeaponObj *obj = obj_raw;
    const JfgWeaponPickupInitParams *params = params_raw;
    s8 max_part = (s8)(obj->def->part_count - 1);
    s8 part_idx = (params->part_idx < max_part) ? params->part_idx : max_part;
    s16 obj_type = params->obj_type;
    s8 weapon_idx;

    if (part_idx < 0) {
        part_idx = 0;
    }
    obj->part_index = part_idx;
    weapon_idx = part_idx;

    if (obj_type != JFG_WPN_OBJ_TYPE_WEAPON_PICKUP) {
        const s16 *powerup_table = jfgWeaponPowerUpTable();

        for (weapon_idx = 0; weapon_idx < JFG_WPN_POWERUP_TABLE_COUNT; weapon_idx++) {
            if (obj_type == powerup_table[weapon_idx]) {
                break;
            }
        }
    }

    obj->extra.pickup.weapon_id = (s16)weapon_idx;
    if (params->obj_type == JFG_WPN_OBJ_TYPE_WEAPON_PICKUP) {
        if (obj->extra.pickup.weapon_id >= 8) {
            obj->scale = 1.5f;
        } else {
            obj->scale = gMod132_weaponpickupinit_data_2;
        }
    }

    obj->extra.pickup.timer = 0;
    obj->extra.pickup.respawn_time = (s16)((s32)params->respawn_secs * 60);
    obj->extra.pickup.fade_alpha = JFG_WPN_PICKUP_MAX_ALPHA;
}
