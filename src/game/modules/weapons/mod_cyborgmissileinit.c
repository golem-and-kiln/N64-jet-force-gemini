/* Cyborg missile, flare, and grenade weapon lifecycle, physics, and destruction handlers. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b01.h"

void CyborgMissileInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgWeaponObj *obj = obj_raw;
    const JfgCyborgMissileInitParams *params = params_raw;
    JfgCyborgMissileState *state = obj->state_ptr;

    obj->vel.x = (f32)params->vel_x;
    obj->vel.y = (f32)params->vel_y;
    obj->vel.z = (f32)params->vel_z;
    obj->rot_x = (s16)mathRnd(-0x8000, 0x7FFF);
    obj->rot_y = (s16)mathRnd(-0x8000, 0x7FFF);
    obj->rot_z = 0;

    state->hit_state = 0;
    state->hit_surface_flags = 0;
    state->hit_pos = obj->pos;
    state->lifetime = (s16)objTvTimes((s32)params->lifetime_param * 6);
    state->owner_data_10 = params->owner_data_14;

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
}

void CyborgMissileControl(OpaquePtr obj_raw, s32 delta_ticks) {
    JfgWeaponObj *obj = obj_raw;
    JfgCyborgMissileState *state = obj->state_ptr;
    JfgWeaponTrackNearestHit hit;
    s16 link_tag;

    runlinkSetDestructTimer(gMod086_cyborgmissileinit_data_1, 2, 2);
    state->lifetime = (s16)(state->lifetime - delta_ticks);

    link_tag = obj->link_4C->tag_06;
    if ((state->lifetime > 0) && (link_tag > 0) && (state->hit_state == 0) &&
        (obj->extra.missile.tag == (s32)link_tag)) {
        u8 hit_res;

        objMoveXYZ(obj, obj->vel.x, obj->vel.y, obj->vel.z);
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
            state->hit_pos = hit.hit_pos;
            state->hit_surface_flags = hit.surface_flags;
            objMoveXYZ(
                obj,
                state->hit_pos.x - obj->pos.x,
                state->hit_pos.y - obj->pos.y,
                state->hit_pos.z - obj->pos.z
            );
            if (state->hit_state == 1U) {
                f32 horiz_len = sqrtf((hit.normal.z * hit.normal.z) + (hit.normal.x * hit.normal.x));
                if ((s16)Arctanf(hit.normal.y, horiz_len) < 0x2000) {
                    state->hit_state = 2U;
                }
            }
        }

        if (obj->extra.missile.light_ptr != NULL) {
            trackLightMove(obj->extra.missile.light_ptr, obj->pos.x, obj->pos.y, obj->pos.z);
        }

        obj->trigger_state = 3;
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
        s16 exp_x = (s16)(s32)obj->pos.x;
        s16 exp_y = (s16)(s32)obj->pos.y;
        s16 exp_z = (s16)(s32)obj->pos.z;

        jfgAmSndPlayXYZ(JFG_WPN_SFX_MISSILE_EXPLODE, obj->pos, 4U, NULL);
        explosionStart(2, exp_x, exp_y, exp_z, 0x64, 0);
        squadsAddInterestingEvent(0, exp_x, exp_y, exp_z, 5U, 1U, JFG_WPN_SFX_MISSILE_EXPLODE);
    }

    if (obj->extra.missile.light_ptr != NULL) {
        trackLightDelete(obj->extra.missile.light_ptr);
    }
    objFreeObject(obj);
}

void flareInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgWeaponObj *obj = obj_raw;
    const JfgFlareInitParams *params = params_raw;
    JfgFlareState *state = obj->state_ptr;

    obj->vel.z = -params->speed;
    obj->rot_x = params->yaw;
    obj->rot_z = 0;
    obj->rot_y = params->pitch;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    state->light_ptr = NULL;
    state->reserved_08 = 0;
    state->hit_state = 0;
    state->lifetime = (s16)((s32)params->lifetime_param * 6);
    state->owner_obj = params->owner_obj;
}

void flareControl(OpaquePtr obj_raw, s32 delta_ticks) {
    JfgWeaponObj *obj = obj_raw;
    JfgFlareState *state = obj->state_ptr;
    f32 dt;

    runlinkSetDestructTimer(gMod096_flareinit_data_1, 2, 2);

    if (state->lifetime == 0) {
        if (state->owner_obj != NULL) {
            controlEmptyPlayersHand(state->owner_obj);
        }
        objFreeObject(obj);
        return;
    }

    if (delta_ticks >= state->lifetime) {
        dt = (f32)state->lifetime;
        state->lifetime = 0;
    } else {
        state->lifetime = (s16)(state->lifetime - delta_ticks);
        dt = (f32)delta_ticks;
    }

    if (state->owner_obj != NULL) {
        return;
    }

    if (state->hit_state == 0) {
        Vec3f prev_pos = obj->pos;
        JfgWeaponTrackNearestHit hit;
        s16 hit_res;

        obj->rot_y = (s16)(obj->rot_y + (delta_ticks << 10));
        obj->rot_x = (s16)(obj->rot_x + (delta_ticks << 11));

        objMoveXYZ(
            obj,
            obj->vel.x * dt,
            (obj->vel.y * dt) + (gMod096_flareinit_data_2 * dt * dt),
            obj->vel.z * dt
        );
        obj->vel.y += gMod096_flareinit_data_3 * dt;

        hit_res = (s16)trackNearestIntersection(
            jfgObjToS32Addr(obj),
            &prev_pos,
            &obj->pos,
            &hit,
            0,
            0
        );
        state->hit_state = hit_res;

        if (hit_res != 0) {
            f32 speed_sq = (obj->vel.x * obj->vel.x) + (obj->vel.y * obj->vel.y) + (obj->vel.z * obj->vel.z);
            f32 inv_speed = (speed_sq > 0.0f) ? (1.0f / sqrtf(speed_sq)) : speed_sq;

            objMoveXYZ(
                obj,
                (hit.hit_pos.x - (obj->vel.x * inv_speed)) - obj->pos.x,
                (hit.hit_pos.y - (obj->vel.y * inv_speed)) - obj->pos.y,
                (hit.hit_pos.z - (obj->vel.z * inv_speed)) - obj->pos.z
            );
            state->attached_obj = hit.hit_obj;

            if (hit.hit_obj != NULL) {
                if (hit.hit_obj->obj_type == JFG_WPN_OBJ_TYPE_DOOR) {
                    state->attached_obj = NULL;
                    state->lifetime = 10;
                } else {
                    JfgWeaponPlatformMtxState *mtx_state = hit.hit_obj->mtx_state;
                    mathMtxXFMF(
                        &mtx_state->inv_mtx[mtx_state->active_idx],
                        obj->pos.x,
                        obj->pos.y,
                        obj->pos.z,
                        &state->local_pos.x,
                        &state->local_pos.y,
                        &state->local_pos.z
                    );
                }
            } else if (hit.surface_flags & JFG_WPN_SURFACE_WATER_MASK) {
                obj->rot_y = 0;
                obj->rot_z = 0;
                obj->trigger_state = 6;
                partUpdateTriggers(obj, delta_ticks);
                objFreeObject(obj);
                jfgAmSndPlayXYZ(JFG_WPN_SFX_FLARE_EXTINGUISH, obj->pos, 4U, NULL);
                return;
            } else if (hit.surface_type == JFG_WPN_SURFACE_STEEP_SLOPE) {
                obj->vel.x = hit.normal.x * 8.0f;
                obj->vel.y = hit.normal.y;
                obj->vel.z = hit.normal.z * 8.0f;
                state->hit_state = 0;
            }
        }

        if (state->light_ptr != NULL) {
            trackLightMove(state->light_ptr, obj->pos.x, obj->pos.y, obj->pos.z);
        }
        obj->trigger_state = 1;
        partUpdateTriggers(obj, delta_ticks);
    } else {
        JfgWeaponObj *attached = state->attached_obj;

        if (attached == NULL) {
            return;
        }

        if (attached->obj_type == JFG_WPN_OBJ_TYPE_BRIDGE) {
            jfgHitBridgeMoveWith(attached, &state->local_pos, &obj->pos);
        } else if (attached->obj_type == JFG_WPN_OBJ_TYPE_SHOT_4E) {
            if (attached->extra.missile.tag <= 0) {
                state->attached_obj = NULL;
                state->hit_state = 0;
                obj->vel.x = 0.0f;
                obj->vel.y = 0.0f;
                obj->vel.z = 0.0f;
            }
        } else {
            JfgWeaponPlatformMtxState *mtx_state = attached->mtx_state;
            if (mtx_state->active_flag != 0) {
                Vec3f world_pos;

                mathMtxXFMF(
                    &mtx_state->cur_mtx[mtx_state->active_idx],
                    state->local_pos.x,
                    state->local_pos.y,
                    state->local_pos.z,
                    &world_pos.x,
                    &world_pos.y,
                    &world_pos.z
                );
                obj->rot_x = (s16)(obj->rot_x + attached->rot_x - mtx_state->prev_rot_x);
                obj->rot_y = (s16)(obj->rot_y + attached->rot_y - mtx_state->prev_rot_y);
                obj->rot_z = (s16)(obj->rot_z + attached->rot_z - mtx_state->prev_rot_z);
                objMoveXYZ(
                    obj,
                    world_pos.x - obj->pos.x,
                    world_pos.y - obj->pos.y,
                    world_pos.z - obj->pos.z
                );
            }
        }

        if (state->light_ptr != NULL) {
            trackLightMove(state->light_ptr, obj->pos.x, obj->pos.y, obj->pos.z);
        }
    }
}

void flareThrow(OpaquePtr obj_raw, s16 yaw, s16 pitch, f32 speed) {
    JfgWeaponObj *obj = obj_raw;
    JfgFlareState *state = obj->state_ptr;

    state->owner_obj = NULL;
    obj->rot_y = pitch;
    obj->vel.z = -speed;
    obj->rot_x = yaw;
    mathOneFloatPY(&obj->rot_x, &obj->vel);
}

void grenadeInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgWeaponObj *obj = obj_raw;
    const JfgGrenadeInitParams *params = params_raw;
    JfgGrenadeState *state = obj->state_ptr;

    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;

    if (params->is_attached != 0U) {
        obj->vel.z = 0.0f;
        obj->rot_x = 0;
        obj->rot_y = 0;
        obj->rot_z = 0;
    } else {
        Vec3f seg_start;
        Vec3f seg_end;
        Vec3f hit_normal;
        f32 poly_radius = 16.0f;
        u8 frame_count;

        obj->vel.z = -1.0f;
        obj->rot_x = params->yaw;
        obj->rot_y = params->pitch;
        obj->rot_z = (s16)mathRnd(0, 0xFFFF);

        frame_count = obj->part_slots[0]->frame_count;
        obj->anim_frame = (f32)mathRnd(0, (s32)frame_count - 1);
        mathOneFloatPY(&obj->rot_x, &obj->vel);

        seg_start.x = obj->pos.x - (obj->vel.x * 32.0f);
        seg_start.y = obj->pos.y - (obj->vel.y * 32.0f);
        seg_start.z = obj->pos.z - (obj->vel.z * 32.0f);
        seg_end.x = obj->pos.x + (obj->vel.x * 32.0f);
        seg_end.y = obj->pos.y + (obj->vel.y * 32.0f);
        seg_end.z = obj->pos.z + (obj->vel.z * 32.0f);

        trackMakePolylist(1.0f, &seg_start, &seg_end, &poly_radius, 0, 0, NULL, 0, 0, 0, 0, 0, 0);
        if (trackGetIntersect(0, &seg_start, &seg_end, poly_radius, 1U, &hit_normal) != 0) {
            obj->pos = seg_end;
        }

        obj->vel.x *= params->speed;
        obj->vel.y *= params->speed;
        obj->vel.z *= params->speed;
    }

    hitInitObjectHit(
        jfgObjAsHitTarget(obj),
        (s16)(((s32)params->team_id + 1) << 8),
        1,
        2,
        0,
        0,
        0,
        16.0f,
        16.0f,
        1.0f,
        0.75f,
        0x11U
    );

    state->lifetime = (s16)objTvTimes((s32)params->lifetime_param * 6);
    state->team_id = params->team_id;
    state->anim_flags = 0xD;
    state->owner_obj = params->owner_obj;
    state->is_attached = params->is_attached;
    state->attach_part = params->attach_part;

    obj->phys_state->flags &= (u8)~JFG_WPN_PHYS_FLAG_RESTING;
}

void grenadeDestroy(OpaquePtr obj_raw) {
    JfgWeaponObj *obj = obj_raw;
    JfgWeaponPhysState *phys = obj->phys_state;
    JfgGrenadeState *state = obj->state_ptr;
    JfgWeaponObj *owner = state->owner_obj;
    s16 exp_type = 0;
    s16 exp_x;
    s16 exp_y;
    s16 exp_z;

    if ((phys != NULL) && (phys->flags & JFG_WPN_PHYS_FLAG_LIQUID) &&
        ((phys->ground_y - obj->pos.y) > 10.0f)) {
        exp_type = 4;
    }

    if ((owner != NULL) && (owner->obj_type != JFG_WPN_OBJ_TYPE_PLAYER)) {
        owner = NULL;
    }

    exp_x = (s16)(s32)obj->pos.x;
    exp_y = (s16)(s32)obj->pos.y;
    exp_z = (s16)(s32)obj->pos.z;

    explosionStart(exp_type, exp_x, exp_y, exp_z, 8, jfgObjToS32Addr(owner));
    jfgAmSndPlayXYZ(JFG_WPN_SFX_GRENADE_EXPLODE, obj->pos, 4U, NULL);
    squadsAddInterestingEvent(0, exp_x, exp_y, exp_z, 5U, 1U, JFG_WPN_SFX_GRENADE_EXPLODE);
    objFreeObject(obj);
}
