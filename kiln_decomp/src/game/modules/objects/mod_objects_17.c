/* Robot mission collectables, checkpoints, tokens, and homing Shiruken setup/targeting. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b11.h"

void robotcollectableControl(OpaquePtr obj_raw, s32 dt) {
    JfgRobotCollectableObj *obj = obj_raw;

    if (obj->fade_timer == JFG_ROBOT_COLLECT_ACTIVE) {
        JfgRobotPlayerObj *player;
        JfgRobotTargetObj *robot_target = NULL;

        if (obj->model_id == JFG_ROBOT_COLLECT_MODEL_ANIM) {
            objAnimDframe(obj, JFG_ROBOT_COLLECT_ANIM_RATE, (f32)dt);
        } else {
            obj->xfm.rot_x = (s16)(obj->xfm.rot_x + (dt << 8));
        }

        player = jfgRobotPlayerFromWord(objGetPlayerNo(0));
        if (player != NULL) {
            Wave8ModsObjectsJfgRobotPlayerState *pstate = player->state;

            if ((pstate != NULL) && (pstate->robot_active == 1U)) {
                robot_target = robottargetinit_step_1();
            }
        }

        if (robot_target != NULL) {
            JfgRobotTargetState *tstate = robot_target->state;
            f32 dx = obj->xfm.pos.x - tstate->pos.x;
            f32 dy = obj->xfm.pos.y - tstate->pos.y;
            f32 dz = obj->xfm.pos.z - tstate->pos.z;
            f32 radius = obj->collect_radius;

            if (((dx * dx) + (dy * dy) + (dz * dz)) < (radius * radius)) {
                if (fxFadeOn() == 0) {
                    setupClearScreen(jfgRobotCollectClearScreenPtr());
                }
                amSndPlay(JFG_ROBOT_SFX_COLLECT, NULL);
                robotUpdateObjectives((s32)obj->objective_id, JFG_ROBOT_UPDATE_COLLECTED);
                obj->fade_timer = (s16)(obj->fade_timer - (dt * 16));
            }
        }
    } else if (obj->fade_timer > 0) {
        if (obj->model_id == JFG_ROBOT_COLLECT_MODEL_ANIM) {
            objAnimDframe(obj, JFG_ROBOT_COLLECT_ANIM_RATE, (f32)dt);
        } else {
            obj->xfm.rot_x = (s16)(obj->xfm.rot_x + (dt << 8));
        }
        obj->fade_timer = (s16)(obj->fade_timer - (dt * 16));
        if (obj->fade_timer < 0) {
            obj->fade_timer = 0;
        }
    }
}

void robotcheckInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgRobotCheckObj *obj = obj_raw;
    const JfgRobotCheckInitParams *params = params_raw;
    JfgRobotCheckState *state = obj->state;
    f32 sin_yaw;
    f32 cos_yaw;
    f32 plane_c;

    obj->xfm.scale = (f32)params->radius * gMod118_robottargetinit_data_3;
    obj->xfm.rot_x = (s16)(params->yaw << 10);
    obj->xfm.rot_y = (s16)(params->pitch << 10);
    obj->xfm.rot_z = 0;

    sin_yaw = Sinf((u32)(s32)obj->xfm.rot_x);
    state->plane_a = Cosf((s32)obj->xfm.rot_y) * sin_yaw;
    state->plane_b = -Sinf((u32)(s32)obj->xfm.rot_y);
    cos_yaw = Cosf((s32)obj->xfm.rot_x);
    plane_c = Cosf((s32)obj->xfm.rot_y) * cos_yaw;
    state->plane_c = plane_c;
    state->plane_d = -(
        (state->plane_a * obj->xfm.pos.x) +
        (state->plane_b * obj->xfm.pos.y) +
        (plane_c * obj->xfm.pos.z)
    );
    state->radius = (f32)(params->radius * 4);
    state->objective_id = (s16)params->objective_id;
    state->checkpoint_id = (s16)params->checkpoint_id;
}

void robotcheckControl(OpaquePtr obj_raw, s32 dt) {
    JfgRobotCheckObj *obj = obj_raw;
    JfgRobotCheckState *state = obj->state;
    JfgRobotPlayerObj *player;
    Wave8ModsObjectsJfgRobotPlayerState *pstate;
    JfgRobotSimpleObj *partner;
    f32 px;
    f32 py;
    f32 pz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;

    (void)dt;

    if ((robotMission == 0U) || (state->checkpoint_id == 0)) {
        return;
    }

    player = jfgRobotPlayerFromWord(objGetPlayerNo(0));
    if (player == NULL) {
        return;
    }

    pstate = player->state;
    partner = pstate->partner_obj;
    if (partner == NULL) {
        return;
    }

    px = partner->xfm.pos.x;
    py = partner->xfm.pos.y;
    pz = partner->xfm.pos.z;
    dx = px - obj->xfm.pos.x;
    dy = py - obj->xfm.pos.y;
    dz = pz - obj->xfm.pos.z;
    radius = state->radius;

    if ((((dx * dx) + (dy * dy) + (dz * dz)) < (radius * radius)) &&
        (((state->plane_a * px) + (state->plane_b * py) + (state->plane_c * pz) + state->plane_d) < 0.0f)) {
        robotUpdateObjectives((s32)state->objective_id, JFG_ROBOT_UPDATE_CHECKPOINT);
        if ((state->checkpoint_id == JFG_ROBOT_CHECK_FINAL_ID) && (pstate->robot_active == 1U)) {
            robotFinished(pstate);
        }
    }
}

void robotTokenControl(OpaquePtr obj_raw, s32 dt) {
    JfgRobotSimpleObj *obj = obj_raw;
    JfgRobotPlayerObj *player;

    runlinkSetDestructTimer(gMod119_robottokencontrol_data_1, 2, 2);
    obj->xfm.rot_x = (s16)(obj->xfm.rot_x + (dt << 8));

    player = jfgRobotPlayerFromWord(objGetPlayerNo(0));
    if (player != NULL) {
        Wave8ModsObjectsJfgRobotPlayerState *pstate = player->state;

        if (pstate != NULL) {
            f32 dx = obj->xfm.pos.x - player->xfm.pos.x;
            f32 dy = obj->xfm.pos.y - player->xfm.pos.y;
            f32 dz = obj->xfm.pos.z - player->xfm.pos.z;

            if (((dx * dx) + (dy * dy) + (dz * dz)) < JFG_ROBOT_TOKEN_RANGE_SQ) {
                JfgRobotCharStats *char_stats = mainGetGameCharacter(
                    (s32)pstate->player_idx,
                    (s32)pstate->char_slot
                );

                if (char_stats->tokens < JFG_ROBOT_TOKEN_MAX) {
                    char_stats->tokens = (s16)(char_stats->tokens + 1);
                }
                amSndPlay(JFG_ROBOT_SFX_TOKEN, NULL);
                objFreeObject(obj);
            }
        }
    }
}

void ShirukenInit(BytePtr obj_raw, OpaquePtr params_raw) {
    void *obj_void = obj_raw;
    JfgShirukenObj *obj = obj_void;
    const JfgShirukenInitParams *params = params_raw;
    JfgShirukenState *state = obj->state;
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 active_count = 0;
    u32 oldest_age = 0U;
    JfgShirukenObj *oldest_obj = NULL;
    s32 idx;
    u8 target_part = 0U;
    OpaquePtr target;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgShirukenObj *cand = jfgShirukenObjFromBytes(obj_list[idx]);

        if ((cand->obj_type == JFG_SHIRUKEN_OBJ_TYPE) && (cand->queued_for_removal == 0U)) {
            u32 age = cand->state->age;

            active_count++;
            if (oldest_age < age) {
                oldest_obj = cand;
                oldest_age = age;
            }
        }
    }

    if (active_count >= JFG_SHIRUKEN_MAX_ACTIVE) {
        objFreeObject(oldest_obj);
    }

    state->flags_82 = 2U;
    state->prev_pos.x = obj->xfm.pos.x;
    state->prev_pos.y = obj->xfm.pos.y;
    state->prev_pos.z = obj->xfm.pos.z;
    state->spin_angle_74 = 0;
    state->vel_14 = 0.0f;
    state->vel_y_18 = 0.0f;
    state->vel_1C = 0.0f;
    state->accel_x_24 = 0.0f;
    state->accel_y_28 = 0.0f;
    state->owner_obj = params->owner_obj;
    state->lifetime = (s16)objTvTimes(JFG_SHIRUKEN_LIFETIME_FRAMES);
    state->age = 0U;

    hitInitObjectHit(
        jfgShirukenObjAsF32Ptr(obj),
        JFG_SHIRUKEN_HIT_HEALTH,
        1,
        2,
        0,
        0,
        0,
        JFG_SHIRUKEN_HIT_SIZE,
        JFG_SHIRUKEN_HIT_SIZE,
        JFG_SHIRUKEN_HIT_MASS,
        JFG_SHIRUKEN_HIT_IMPULSE,
        JFG_SHIRUKEN_HIT_FLAGS
    );

    obj->hit_flags->flags_00 |= 2U;

    target = GetAutoAimTarget(state->owner_obj, &target_part);
    state->target_obj = target;
    if (target != NULL) {
        objRegisterDependancy(jfgShirukenObjAsBytePtrPtr(obj), target);
        return;
    }

    state->flags_82 |= 8U;
}

s32 shirukenpushmtx_step_1(OpaquePtr target_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgShirukenTargetObj *target = target_raw;
    s16 obj_type;

    if ((target == NULL) || (target->queued_for_removal != 0U)) {
        return 0;
    }

    obj_type = target->obj_type;
    if (obj_type == JFG_SHIRUKEN_OBJ_SQUADDIE) {
        JfgShirukenBaddyData *baddy = jfgShirukenBaddyFromWord(GetBaddyData(target));

        if (baddy != NULL) {
            JfgShirukenModelInst *inst;
            Mtx44 *mtx_buf;

            SquaddieLightAndAnimate(target);
            inst = target->model_insts[(s32)target->lod_idx];
            mtx_buf = inst->mtx_bufs[(s32)inst->mtx_buf_idx];
            mathMtxXFMF(
                &mtx_buf[baddy->aim_bone],
                0.0f,
                0.0f,
                0.0f,
                out_x,
                out_y,
                out_z
            );
        } else {
            *out_x = target->xfm.pos.x;
            *out_y = target->xfm.pos.y + JFG_SHIRUKEN_SQUADDIE_FALLBACK_Y;
            *out_z = target->xfm.pos.z;
        }
    } else if ((obj_type == JFG_SHIRUKEN_OBJ_PLAYER) || (obj_type == JFG_SHIRUKEN_OBJ_TARGET_ALT)) {
        *out_x = target->xfm.pos.x;
        *out_y = target->xfm.pos.y + (target->hitbox->radius_y * JFG_SHIRUKEN_PLAYER_Y_SCALE);
        *out_z = target->xfm.pos.z;
    } else {
        *out_x = target->xfm.pos.x;
        *out_y = target->xfm.pos.y;
        *out_z = target->xfm.pos.z;
    }

    return 1;
}
