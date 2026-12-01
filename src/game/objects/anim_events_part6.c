/* Advances projectile/debris physics, track collision bounce/slide response, and water/impact events. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b01.h"

static u8 objPhysPlayImpactSound(
    const JfgPhysObj *obj,
    JfgPhysState *phys_state,
    const JfgPhysParams *phys_params,
    u16 sfx_id
) {
    amSndPlayXYZ(
        sfx_id,
        jfgF32ToS32Bits(obj->pos.x),
        obj->pos.y,
        jfgF32ToS32Bits(obj->pos.z),
        JFG_PHYS_SND_PRIORITY,
        &phys_state->snd_handle
    );

    if (phys_state->snd_handle != 0) {
        f32 vol_ratio = phys_state->speed / phys_params->air_max_speed;
        s32 vol;

        if (vol_ratio > 1.0f) {
            vol_ratio = 1.0f;
        }

        vol = (s32)(JFG_PHYS_SND_VOL_MAX * vol_ratio);
        if (vol < 0) {
            vol = -1;
        }

        amSndSetVolXYZ(jfgSndHandleToOpaque(phys_state->snd_handle), vol & 0xFF);
    }

    return JFG_PHYS_EVENT_SOUND;
}

static void objPhysFollowAttachedPlatform(OpaquePtr obj_raw, JfgPhysObj *obj, const JfgPhysState *phys_state) {
    JfgPhysParentObj *parent = phys_state->parent_obj;
    JfgPlatformMtxState *mtx_state = parent->mtx_state;
    Vec3f local_pos;
    Vec3f world_pos;
    u8 active_idx;

    if (mtx_state->active_flag == 0) {
        return;
    }

    active_idx = mtx_state->active_idx;
    mathMtxXFMF(
        &mtx_state->inv_mtx[active_idx ^ 1U],
        obj->pos.x,
        obj->pos.y,
        obj->pos.z,
        &local_pos.x,
        &local_pos.y,
        &local_pos.z
    );
    mathMtxXFMF(
        &mtx_state->cur_mtx[active_idx],
        local_pos.x,
        local_pos.y,
        local_pos.z,
        &world_pos.x,
        &world_pos.y,
        &world_pos.z
    );

    obj->rot_x = (s16)((obj->rot_x + parent->rot_x) - mtx_state->prev_rot_x);
    objMoveXYZ(obj_raw, world_pos.x - obj->pos.x, world_pos.y - obj->pos.y, world_pos.z - obj->pos.z);
}

static void objPhysHandleLiquidSurface(
    OpaquePtr obj_raw,
    JfgPhysObj *obj,
    JfgPhysState *phys_state,
    const JfgPhysParams *phys_params,
    s32 dt_ticks,
    f32 end_y,
    f32 radius,
    f32 *max_speed_out
) {
    f32 bottom_y = end_y - radius;
    s32 poly_flags = trackPolyHeight(obj->pos.x, obj->pos.z, &phys_state->ground_y, JFG_PHYS_HEIGHT_FLAGS);

    if (((poly_flags & JFG_PHYS_HEIGHT_FLAGS) != 0) && (bottom_y < phys_state->ground_y)) {
        *max_speed_out = phys_params->ground_max_speed;

        if ((phys_state->flags & JFG_PHYS_FLAG_IN_LIQUID) == 0U) {
            u8 event_flags = 0U;

            phys_state->flags = (u8)(phys_state->flags | JFG_PHYS_FLAG_IN_LIQUID);

            if ((phys_params->land_sfx_id != 0U) && (phys_state->snd_handle == 0)) {
                event_flags = objPhysPlayImpactSound(obj, phys_state, phys_params, phys_params->land_sfx_id);
            }

            if (phys_params->trigger_flags != 0) {
                s16 saved_rot_y = obj->rot_y;
                s16 saved_rot_z = obj->rot_z;
                s32 saved_runtime_flags = obj->runtime_flags;
                f32 saved_pos_y = obj->pos.y;

                obj->rot_y = 0;
                obj->rot_z = 0;
                obj->runtime_flags = phys_params->trigger_flags;
                obj->pos.y = phys_state->ground_y;
                partUpdateTriggers(obj_raw, dt_ticks);

                obj->pos.y = saved_pos_y;
                obj->rot_y = saved_rot_y;
                obj->rot_z = saved_rot_z;
                obj->runtime_flags = saved_runtime_flags;
                event_flags = (u8)(event_flags | JFG_PHYS_EVENT_LAND);
            }

            squadsAddInterestingEvent(
                jfgObjToS32Addr(obj_raw),
                (s16)obj->pos.x,
                (s16)obj->pos.y,
                (s16)obj->pos.z,
                event_flags,
                JFG_PHYS_EVENT_PARAM_B,
                JFG_PHYS_EVENT_TYPE_ID
            );
        }
    } else {
        phys_state->flags = (u8)(phys_state->flags & (u8)(~JFG_PHYS_FLAG_IN_LIQUID));
    }
}

static void objPhysApplySlopeSlide(JfgPhysObj *obj, JfgPhysState *phys_state, Vec3f normal) {
    Vec3f tangent;
    Vec3f downslope;
    f32 len;

    tangent.x = normal.y * normal.z;
    tangent.y = 0.0f;
    tangent.z = -(normal.x * normal.y);

    downslope.x = (tangent.y * normal.z) - (normal.y * tangent.z);
    downslope.y = (tangent.z * normal.x) - (normal.z * tangent.x);
    downslope.z = (tangent.x * normal.y) - (normal.x * tangent.y);

    len = sqrtf((downslope.x * downslope.x) + (downslope.y * downslope.y) + (downslope.z * downslope.z));

    obj->vel.x = (downslope.x / len) * JFG_PHYS_SLOPE_SLIDE_SPEED;
    obj->vel.y = (downslope.y / len) * JFG_PHYS_SLOPE_SLIDE_SPEED;
    obj->vel.z = (downslope.z / len) * JFG_PHYS_SLOPE_SLIDE_SPEED;
    phys_state->flags = (u8)(phys_state->flags | JFG_PHYS_FLAG_SLIDING);
}

void objects_helper_24(OpaquePtr obj_raw, s32 dt_ticks) {
    JfgPhysObj *obj = obj_raw;
    JfgPhysState *phys_state = obj->phys_state;
    u8 flags = phys_state->flags;
    u8 cleared_flags = (u8)(flags & (u8)(~JFG_PHYS_FLAG_ATTACHED));
    f32 dt_f;
    const JfgPhysParams *phys_params;
    const JfgPhysColBounds *col_bounds;
    f32 gravity;
    f32 max_speed;
    Vec3f start_pos;
    Vec3f end_pos;
    u16 poly_mask;
    f32 radius;
    JfgPhysTrackHit hit_info;
    s32 intersected;

    phys_state->hit_flag = 0;

    if ((flags & JFG_PHYS_FLAG_RESTING) != 0U) {
        if ((flags & JFG_PHYS_FLAG_ATTACHED) != 0U) {
            objPhysFollowAttachedPlatform(obj_raw, obj, phys_state);
        }
        return;
    }

    dt_f = (f32)dt_ticks;
    phys_params = obj->def->phys_params;
    phys_state->flags = cleared_flags;
    phys_state->parent_obj = NULL;

    if ((cleared_flags & JFG_PHYS_FLAG_SLIDING) != 0U) {
        gravity = 0.0f;
        max_speed = phys_params->air_max_speed;
    } else if ((cleared_flags & JFG_PHYS_FLAG_IN_LIQUID) != 0U) {
        gravity = -phys_params->ground_gravity;
        max_speed = phys_params->ground_max_speed;
    } else {
        gravity = -phys_params->air_gravity;
        max_speed = phys_params->air_max_speed;
    }

    col_bounds = obj->def->col_bounds;
    start_pos.x = col_bounds->offset.x + obj->pos.x;
    start_pos.y = col_bounds->offset.y + obj->pos.y;
    start_pos.z = col_bounds->offset.z + obj->pos.z;

    end_pos.x = start_pos.x + (obj->vel.x * dt_f);
    end_pos.y = start_pos.y + ((obj->vel.y * dt_f) + (0.5f * gravity * dt_f * dt_f));
    end_pos.z = start_pos.z + (obj->vel.z * dt_f);

    poly_mask = (u16)col_bounds->poly_mask;
    radius = col_bounds->radius;

    trackMakePolylist(
        1.0f,
        &start_pos,
        &end_pos,
        &radius,
        (s32)JFG_PHYS_POLY_EXCLUDE_MASK,
        0,
        phys_state->ignore_obj,
        0,
        0,
        0,
        0,
        0,
        0
    );
    intersected = trackGetIntersect(jfgObjToS32Addr(obj_raw), &start_pos, &end_pos, radius, poly_mask, &hit_info);
    objMoveXYZ(obj_raw, end_pos.x - start_pos.x, end_pos.y - start_pos.y, end_pos.z - start_pos.z);

    if ((phys_state->flags & JFG_PHYS_FLAG_SLIDING) == 0U) {
        obj->vel.y += gravity * dt_f;
    }

    phys_state->speed = sqrtf((obj->vel.x * obj->vel.x) + (obj->vel.y * obj->vel.y) + (obj->vel.z * obj->vel.z));

    objPhysHandleLiquidSurface(obj_raw, obj, phys_state, phys_params, dt_ticks, end_pos.y, radius, &max_speed);

    if (max_speed < phys_state->speed) {
        f32 damp = Powerf(gEngineDataVar_591, dt_ticks);

        obj->vel.x *= damp;
        obj->vel.y *= damp;
        obj->vel.z *= damp;
        phys_state->speed = sqrtf((obj->vel.x * obj->vel.x) + (obj->vel.y * obj->vel.y) + (obj->vel.z * obj->vel.z));
    }

    if (intersected != 0) {
        s32 play_bounce_sfx = 0;

        phys_state->hit_normal = hit_info.normal;
        phys_state->hit_flag = 1;

        if ((phys_params->restitution == 0.0f) || ((hit_info.hit_flags & JFG_PHYS_HIT_NO_BOUNCE) != 0U) ||
            (phys_state->speed == 0.0f)) {
            obj->vel.x = 0.0f;
            obj->vel.y = 0.0f;
            obj->vel.z = 0.0f;
            phys_state->flags = (u8)(phys_state->flags | JFG_PHYS_FLAG_RESTING);
            play_bounce_sfx = 1;
        } else {
            f32 dot;
            f32 reflect_scale;
            f32 reflected_speed;

            obj->vel.x /= phys_state->speed;
            obj->vel.y /= phys_state->speed;
            obj->vel.z /= phys_state->speed;
            phys_state->speed *= phys_params->restitution;

            dot = (hit_info.normal.x * obj->vel.x) + (hit_info.normal.y * obj->vel.y) +
                  (hit_info.normal.z * obj->vel.z);
            reflect_scale = 2.0f * (-dot);

            obj->vel.x = ((hit_info.normal.x * reflect_scale) + obj->vel.x) * phys_state->speed;
            obj->vel.y = ((hit_info.normal.y * reflect_scale) + obj->vel.y) * phys_state->speed;
            obj->vel.z = ((hit_info.normal.z * reflect_scale) + obj->vel.z) * phys_state->speed;

            reflected_speed =
                sqrtf((obj->vel.x * obj->vel.x) + (obj->vel.y * obj->vel.y) + (obj->vel.z * obj->vel.z));

            if (reflected_speed < JFG_PHYS_BOUNCE_MIN_SPEED) {
                if (hit_info.surface_type == JFG_PHYS_SURFACE_STEEP_SLOPE) {
                    objPhysApplySlopeSlide(obj, phys_state, hit_info.normal);
                } else if (hit_info.normal.y < gEngineDataVar_592) {
                    obj->vel.x = hit_info.normal.x;
                    obj->vel.y = hit_info.normal.y;
                    obj->vel.z = hit_info.normal.z;
                } else {
                    obj->vel.x = 0.0f;
                    obj->vel.y = 0.0f;
                    obj->vel.z = 0.0f;
                    phys_state->speed = 0.0f;
                    phys_state->flags = (u8)(phys_state->flags & (u8)(~JFG_PHYS_FLAG_SLIDING));

                    if ((poly_mask & JFG_PHYS_POLY_NO_REST) == 0U) {
                        phys_state->flags = (u8)(phys_state->flags | JFG_PHYS_FLAG_RESTING);

                        if (hit_info.hit_obj != NULL) {
                            phys_state->flags = (u8)(phys_state->flags | JFG_PHYS_FLAG_ATTACHED);
                            phys_state->parent_obj = hit_info.hit_obj;
                        }
                    }
                }
            } else {
                play_bounce_sfx = 1;
                phys_state->flags = (u8)(phys_state->flags & (u8)(~JFG_PHYS_FLAG_SLIDING));
            }
        }

        if (play_bounce_sfx != 0) {
            u8 event_flags = 0U;

            if ((phys_params->bounce_sfx_id != 0U) && ((phys_state->flags & JFG_PHYS_FLAG_IN_LIQUID) == 0U) &&
                (phys_state->snd_handle == 0)) {
                event_flags = objPhysPlayImpactSound(obj, phys_state, phys_params, phys_params->bounce_sfx_id);
            }

            squadsAddInterestingEvent(
                jfgObjToS32Addr(obj_raw),
                (s16)obj->pos.x,
                (s16)obj->pos.y,
                (s16)obj->pos.z,
                event_flags,
                JFG_PHYS_EVENT_PARAM_B,
                JFG_PHYS_EVENT_TYPE_ID
            );
        }
    }
}
