/* Homing Shiruken update/matrix/bounce behavior and spinning light initialization. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b13.h"

void ShirukenControl(OpaquePtr obj_raw, s32 dt) {
    JfgShirukenCtrlObj *obj = obj_raw;
    JfgShirukenCtrlState *state = obj->state;
    f32 dt_f = (f32)dt;
    JfgShirukenTrackHit hit_out;
    Vec3f target_pos;

    runlinkSetDestructTimer(gMod122_shirukenpushmtx_data_1, 2, 2);
    state->age += 1;

    if (obj->hitbox->health != JFG_SHIRUKEN_CTRL_HEALTH) {
        obj->hitbox->health = JFG_SHIRUKEN_CTRL_HEALTH;
        state->flags_82 = (u8)((state->flags_82 & (u8)~JFG_SHIRUKEN_FLAG_STUCK) | JFG_SHIRUKEN_FLAG_TUMBLING);
    }

    if ((state->flags_82 & JFG_SHIRUKEN_FLAG_STUCK) != 0U) {
        JfgShirukenAttachedObj *attached = state->attached_obj;

        if (attached != NULL) {
            if (attached->obj_type == JFG_SHIRUKEN_OBJ_BRIDGE) {
                jfgShirukenBridgeMoveWith(obj, attached, &state->rel_mtx.m[3][0]);
            } else {
                JfgShirukenMtxState *mtx_state = attached->mtx_state;

                if (mtx_state->active_flag != 0) {
                    Vec3f world_pos = { 0.0f, 0.0f, 0.0f };

                    mathMtxXFMF(
                        &mtx_state->fwd_matrices[mtx_state->mtx_idx],
                        state->rel_mtx.m[3][0],
                        state->rel_mtx.m[3][1],
                        state->rel_mtx.m[3][2],
                        &world_pos.x,
                        &world_pos.y,
                        &world_pos.z
                    );
                    objMoveXYZ(
                        obj,
                        world_pos.x - obj->xfm.pos.x,
                        world_pos.y - obj->xfm.pos.y,
                        world_pos.z - obj->xfm.pos.z
                    );
                }
            }
        }
        return;
    }

    if ((state->flags_82 & JFG_SHIRUKEN_FLAG_TUMBLING) != 0U) {
        if ((obj->hit_flags->flags_00 & JFG_SHIRUKEN_HIT_FLAG_ACTIVE) == 0U) {
            obj->xfm.rot_x = (s16)(obj->xfm.rot_x + state->spin_vx);
            obj->xfm.rot_y = (s16)(obj->xfm.rot_y + state->spin_vy);
            obj->xfm.rot_z = (s16)(obj->xfm.rot_z + state->spin_vz);
        }
        return;
    }

    state->spin_yaw = (s16)(state->spin_yaw + JFG_SHIRUKEN_SPIN_STEP);
    state->prev_pos = obj->xfm.pos;
    objMoveXYZ(obj, obj->vel.x * dt_f, obj->vel.y * dt_f, obj->vel.z * dt_f);

    trackMakePolylist(
        1.0f,
        &state->prev_pos,
        &obj->xfm.pos,
        &obj->model_def->coll_info->radius,
        JFG_SHIRUKEN_POLY_EXCLUDE_FLAGS,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (trackGetIntersect(
            jfgMod13PtrToWord(obj),
            &state->prev_pos,
            &obj->xfm.pos,
            obj->model_def->coll_info->radius,
            (u16)obj->model_def->coll_info->flags_10,
            &hit_out
        ) != 0) {
        JfgShirukenAttachedObj *hit_obj = hit_out.hit_obj;

        if ((hit_obj != NULL) && ((hit_obj->model_def->flags_14 & JFG_SHIRUKEN_DEF_NO_STICK_MASK) != 0U)) {
            ShirukenBounce(obj, state);
        } else if ((hit_obj != NULL) && (hit_obj->obj_type == JFG_SHIRUKEN_OBJ_BREAKABLE)) {
            hit_obj->health_or_state = 1;
            hit_obj->mtx_state->break_timer = 0x0A;
            hit_obj->mtx_state->break_flag = 1;
        } else if ((hit_obj != NULL) && (hit_obj->obj_type == JFG_SHIRUKEN_OBJ_TARGET_57)) {
            hit_obj->hitbox->health = 0;
            objRemoveDependancy(obj);
            state->flags_82 |= JFG_SHIRUKEN_FLAG_RETURN_OWNER;
            state->target_obj = state->owner_obj;
        } else if ((hit_out.surface_flags & JFG_SHIRUKEN_SURF_BOUNCE_MASK) != 0U) {
            ShirukenBounce(obj, state);
            obj->vel.x = 0.0f;
            obj->vel.y = 0.0f;
            obj->vel.z = 0.0f;
        } else if ((hit_out.surface_flags & JFG_SHIRUKEN_SURF_WATER_MASK) != 0U) {
            state->target_obj = NULL;
            state->flags_82 |= JFG_SHIRUKEN_FLAG_TUMBLING;
            obj->hit_flags->flags_00 &= (u8)~JFG_SHIRUKEN_HIT_FLAG_ACTIVE;
            state->spin_vx = (s16)mathRnd(-JFG_SHIRUKEN_WATER_SPIN_MAX, JFG_SHIRUKEN_WATER_SPIN_MAX);
            state->spin_vy = (s16)mathRnd(-JFG_SHIRUKEN_WATER_SPIN_MAX, JFG_SHIRUKEN_WATER_SPIN_MAX);
            state->spin_vz = (s16)mathRnd(-JFG_SHIRUKEN_WATER_SPIN_MAX, JFG_SHIRUKEN_WATER_SPIN_MAX);
        } else if (hit_out.surface_type == JFG_SHIRUKEN_SURF_TYPE_BOUNCE) {
            state->target_obj = NULL;
            state->flags_82 |= JFG_SHIRUKEN_FLAG_TUMBLING;
            obj->hit_flags->flags_00 &= (u8)~JFG_SHIRUKEN_HIT_FLAG_ACTIVE;
            state->spin_vx = (s16)mathRnd(-JFG_SHIRUKEN_BOUNCE_SPIN_MAX, JFG_SHIRUKEN_BOUNCE_SPIN_MAX);
            state->spin_vy = (s16)mathRnd(-JFG_SHIRUKEN_BOUNCE_SPIN_MAX, JFG_SHIRUKEN_BOUNCE_SPIN_MAX);
            state->spin_vz = (s16)mathRnd(-JFG_SHIRUKEN_BOUNCE_SPIN_MAX, JFG_SHIRUKEN_BOUNCE_SPIN_MAX);
            obj->vel.x = hit_out.normal.x * JFG_SHIRUKEN_REBOUND_VEL_SCALE;
            obj->vel.y = hit_out.normal.y * JFG_SHIRUKEN_REBOUND_VEL_SCALE;
            obj->vel.z = hit_out.normal.z * JFG_SHIRUKEN_REBOUND_VEL_SCALE;
        } else {
            obj->vel.x = 0.0f;
            obj->vel.y = 0.0f;
            obj->vel.z = 0.0f;
            state->attached_obj = hit_obj;
            if (hit_obj != NULL) {
                JfgShirukenMtxState *attached_mtx = hit_obj->mtx_state;
                Mtx44 local_mtx;

                matrixScaleRpyXyzBuild(&obj->xfm, &local_mtx);
                matrixYawMtx((s32)state->spin_yaw, &local_mtx);
                mathMtxCatF(
                    &local_mtx,
                    &attached_mtx->inv_matrices[attached_mtx->mtx_idx],
                    &state->rel_mtx
                );
            }
            if ((state->flags_82 & JFG_SHIRUKEN_FLAG_STUCK) == 0U) {
                jfgMod13PlaySndXYZ(
                    JFG_SHIRUKEN_SFX_STICK,
                    obj->xfm.pos.x,
                    obj->xfm.pos.y,
                    obj->xfm.pos.z,
                    JFG_SHIRUKEN_SFX_PRIORITY,
                    NULL
                );
            }
            state->flags_82 = (u8)((state->flags_82 | JFG_SHIRUKEN_FLAG_STUCK) & (u8)~JFG_SHIRUKEN_FLAG_NO_HOMING);
        }
    }

    if (state->target_obj == NULL) {
        obj->part_trigger_flags = 1;
        partUpdateTriggers(obj, dt);
        if ((state->flags_82 & JFG_SHIRUKEN_FLAG_STUCK) == 0U) {
            f32 speed_xz = sqrtf((obj->vel.x * obj->vel.x) + (obj->vel.z * obj->vel.z));

            obj->xfm.rot_x = (s16)Arctanf(obj->vel.x, obj->vel.z);
            obj->xfm.rot_y = (s16)(-Arctanf(obj->vel.y, speed_xz));
        }
        return;
    }

    if (shirukenpushmtx_step_1(state->target_obj, &target_pos.x, &target_pos.y, &target_pos.z) == 0) {
        JfgShirukenAttachedObj *owner;

        objRemoveDependancy(obj);
        state->flags_82 |= JFG_SHIRUKEN_FLAG_RETURN_OWNER;
        state->target_obj = state->owner_obj;
        owner = state->target_obj;
        target_pos.x = owner->xfm.pos.x;
        target_pos.y = owner->xfm.pos.y + (owner->hitbox->radius_y * JFG_SHIRUKEN_OWNER_Y_SCALE);
        target_pos.z = owner->xfm.pos.z;
    }

    {
        f32 range = GetRange(
            obj->xfm.pos.x,
            obj->xfm.pos.y,
            obj->xfm.pos.z,
            target_pos.x,
            target_pos.y,
            target_pos.z
        );

        if ((state->flags_82 & JFG_SHIRUKEN_FLAG_NO_HOMING) == 0U) {
            f32 dx = target_pos.x - obj->xfm.pos.x;
            f32 dy = target_pos.y - obj->xfm.pos.y;
            f32 dz = target_pos.z - obj->xfm.pos.z;
            f32 desired_vy;
            f32 accel_x;
            f32 accel_z;
            s16 cur_yaw;
            f32 cand_vx;
            f32 cand_vz;
            s16 cand_yaw;
            f32 speed_xz;
            s16 yaw_diff;
            s16 new_yaw;
            s16 turn_delta;

            if (range != 0.0f) {
                dx /= range;
                dy /= range;
                dz /= range;
            }

            desired_vy = dy * JFG_SHIRUKEN_HOMING_SPEED;
            accel_x = ((dx * JFG_SHIRUKEN_HOMING_SPEED) - obj->vel.x) * gMod122_shirukenpushmtx_data_2;
            accel_z = ((dz * JFG_SHIRUKEN_HOMING_SPEED) - obj->vel.z) * gMod122_shirukenpushmtx_data_3;
            state->steer_x += (accel_x - state->steer_x) * gMod122_shirukenpushmtx_data_4;
            state->steer_z += (accel_z - state->steer_z) * gMod122_shirukenpushmtx_data_5;

            cur_yaw = (s16)Arctanf(obj->vel.x, obj->vel.z);
            cand_vx = obj->vel.x + state->steer_x;
            cand_vz = obj->vel.z + state->steer_z;
            cand_yaw = (s16)Arctanf(cand_vx, cand_vz);
            speed_xz = sqrtf((cand_vx * cand_vx) + (cand_vz * cand_vz));

            yaw_diff = (s16)mathDiffAngle((s32)cur_yaw, (s32)cand_yaw);
            if (yaw_diff > JFG_SHIRUKEN_MAX_YAW_STEP) {
                yaw_diff = JFG_SHIRUKEN_MAX_YAW_STEP;
            } else if (yaw_diff < -JFG_SHIRUKEN_MAX_YAW_STEP) {
                yaw_diff = -JFG_SHIRUKEN_MAX_YAW_STEP;
            }

            new_yaw = (s16)(cur_yaw + yaw_diff);
            if (speed_xz < JFG_SHIRUKEN_MIN_SPEED_XZ) {
                speed_xz = JFG_SHIRUKEN_MIN_SPEED_XZ;
            }

            obj->vel.x = Sinf((u32)(s32)new_yaw) * speed_xz;
            obj->vel.z = Cosf((s32)new_yaw) * speed_xz;

            if ((state->flags_82 & JFG_SHIRUKEN_FLAG_FIRST_HOMING) != 0U) {
                turn_delta = 0;
            } else {
                turn_delta = (s16)mathDiffAngle((s32)new_yaw, (s32)state->prev_yaw);
            }

            obj->xfm.rot_x = (s16)Arctanf(obj->vel.x, obj->vel.z);
            obj->xfm.rot_z = (s16)(turn_delta * JFG_SHIRUKEN_ROLL_SCALE);
            obj->xfm.rot_y = (s16)(-Arctanf(
                obj->vel.y,
                sqrtf((obj->vel.x * obj->vel.x) + (obj->vel.z * obj->vel.z))
            ));

            state->bank_abs = (turn_delta < 0) ? (f32)(-turn_delta) : (f32)turn_delta;

            if ((state->flags_82 & JFG_SHIRUKEN_FLAG_FIRST_HOMING) != 0U) {
                state->steer_y = 0.0f;
            } else {
                f32 prev_bank = state->bank_prev;

                state->bank_abs = prev_bank + ((state->bank_abs - prev_bank) * 0.5f);
                state->steer_y = (desired_vy - obj->vel.y) +
                    ((f32)mathDiffAngle((s32)prev_bank, (s32)state->bank_abs) * gMod122_shirukenpushmtx_data_6);
            }

            if (state->steer_y >= 0.0f) {
                state->steer_y = sqrtf(state->steer_y);
            } else {
                state->steer_y = -sqrtf(-state->steer_y);
            }

            obj->vel.y += state->steer_y;
            state->flags_82 &= (u8)~JFG_SHIRUKEN_FLAG_FIRST_HOMING;
            state->prev_yaw = new_yaw;
            state->bank_prev = state->bank_abs;

            if (dt >= (s32)state->lifetime) {
                objRemoveDependancy(obj);
                state->flags_82 |= JFG_SHIRUKEN_FLAG_RETURN_OWNER;
                state->target_obj = state->owner_obj;
            } else {
                state->lifetime = (u16)((s32)state->lifetime - dt);
            }
        }
    }

    obj->part_trigger_flags = 1;
    partUpdateTriggers(obj, dt);
}

void ShirukenPushMtx(BytePtr *dl_cursor, s32 *mtx_count, OpaquePtr obj_raw) {
    JfgShirukenCtrlObj *obj = obj_raw;
    JfgShirukenCtrlState *state = obj->state;
    JfgShirukenAttachedObj *attached = state->attached_obj;
    Mtx44 model_mtx;

    if ((attached != NULL) && (attached->obj_type != JFG_SHIRUKEN_OBJ_BRIDGE)) {
        JfgShirukenMtxState *mtx_state = attached->mtx_state;

        mathMtxCatF(
            &state->rel_mtx,
            &mtx_state->fwd_matrices[mtx_state->mtx_idx],
            &model_mtx
        );
        camPushFloatModelMtx(dl_cursor, mtx_count, jfgMod13MtxAsS32Ptr(&model_mtx));
        return;
    }

    matrixScaleRpyXyzBuild(&obj->xfm, &model_mtx);
    matrixYawMtx((s32)state->spin_yaw, &model_mtx);
    camPushFloatModelMtx(dl_cursor, mtx_count, jfgMod13MtxAsS32Ptr(&model_mtx));
}

void ShirukenBounce(OpaquePtr obj_raw, OpaquePtr state_raw) {
    JfgShirukenCtrlObj *obj = obj_raw;
    JfgShirukenCtrlState *state = state_raw;

    state->flags_82 |= JFG_SHIRUKEN_FLAG_TUMBLING;
    state->target_obj = state->owner_obj;
    obj->hit_flags->flags_00 &= (u8)~JFG_SHIRUKEN_HIT_FLAG_ACTIVE;

    obj->vel.x *= JFG_SHIRUKEN_BOUNCE_XZ_SCALE;
    obj->vel.y = (f32)mathRnd(0, 5);
    obj->vel.z *= JFG_SHIRUKEN_BOUNCE_XZ_SCALE;

    state->spin_vx = (s16)mathRnd(-JFG_SHIRUKEN_BOUNCE_SPIN_MAX, JFG_SHIRUKEN_BOUNCE_SPIN_MAX);
    state->spin_vy = (s16)mathRnd(-JFG_SHIRUKEN_BOUNCE_SPIN_MAX, JFG_SHIRUKEN_BOUNCE_SPIN_MAX);
    state->spin_vz = (s16)mathRnd(-JFG_SHIRUKEN_BOUNCE_SPIN_MAX, JFG_SHIRUKEN_BOUNCE_SPIN_MAX);
}

void spinlightInit(OpaquePtr obj_raw, BytePtr params_raw) {
    Wave8ModsObjectsJfgSpinlightObj *obj = obj_raw;
    OpaquePtr params_opaque = params_raw;
    const JfgSpinlightInitParams *params = params_opaque;
    Wave8ModsObjectsJfgSpinlightState *state = obj->state;
    s8 max_lod = obj->model_def->max_lod;

    if ((s32)params->lod_param < (s32)max_lod) {
        obj->lod_idx = params->lod_param;
    } else {
        obj->lod_idx = (u8)((s32)max_lod - 1);
    }

    obj->xfm.rot_x = (s16)((u32)params->rot_x_hi << 8);
    obj->xfm.rot_y = (s16)((u32)params->rot_y_hi << 8);
    state->base_rot_x = (s8)(obj->xfm.rot_x >> 8);
    state->base_rot_y = (s8)(obj->xfm.rot_y >> 8);
    state->obj_light = NULL;
    state->base_rot_z = (s8)(obj->xfm.rot_z >> 8);
    state->cam_light = NULL;

    if (params->obj_light_radius != 0U) {
        JfgSpinlightObjLightDesc light_desc;
        u16 radius = (u16)((u32)params->obj_light_radius * 4U);

        light_desc.type = JFG_SPINLIGHT_OBJ_LIGHT_TYPE;
        light_desc.falloff_mode = params->falloff_mode;
        light_desc.flags = JFG_SPINLIGHT_LIGHT_FLAGS;
        light_desc.joint_idx = -1;
        light_desc.id = 0U;
        light_desc.offset_x = 0;
        light_desc.offset_y = 0;
        light_desc.offset_z = 0;
        light_desc.radius = radius;
        light_desc.cylinder_height = radius;
        light_desc.r = params->r;
        light_desc.g = params->g;
        light_desc.b = params->b;
        light_desc.intensity = params->intensity;
        light_desc.colour_cycle_id = -1;
        light_desc.spread_x = params->spread_x;
        light_desc.spread_y = params->spread_y;

        state->obj_light = addObjectLight(jfgMod13PtrToWord(&light_desc), params_opaque);
    }

    if (params->cam_light_dist != 0U) {
        JfgSpinlightCamLightDesc cam_desc;
        s16 dist = (s16)((u32)params->cam_light_dist * 4U);

        cam_desc.flags = JFG_SPINLIGHT_CAM_LIGHT_FLAGS;
        cam_desc.size_byte = JFG_SPINLIGHT_CAM_LIGHT_SIZE;
        cam_desc.rot_x = (s16)((u32)params->spread_x << 8);
        cam_desc.rot_y = (s16)((u32)params->spread_y << 8);
        cam_desc.rot_z = 0;
        cam_desc.offset.x = 0.0f;
        cam_desc.offset.y = 0.0f;
        cam_desc.offset.z = 0.0f;
        cam_desc.r = params->r;
        cam_desc.g = params->g;
        cam_desc.b = params->b;
        cam_desc.a = params->cam_light_alpha;
        cam_desc.sprite_id = JFG_SPINLIGHT_CAM_SPRITE_ID;
        cam_desc.vis_dist = dist;
        cam_desc.flash_dist = dist;
        cam_desc.joint_idx = -1;
        cam_desc.init_visible = 0U;

        state->cam_light = camlightAdd(jfgMod13PtrToWord(obj), &cam_desc);
    }

    state->timer = 0;
    state->spin_mode = params->spin_mode;
    state->spin_period = params->spin_period;
}
