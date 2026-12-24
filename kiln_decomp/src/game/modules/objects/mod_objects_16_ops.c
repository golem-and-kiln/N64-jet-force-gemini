/* Mine projectile flight, attachment, proximity/timer detonation, and animation updates. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b11.h"

static void mineUpdateAttachedPosition(Wave8ModsObjectsJfgMineObj *obj, Wave8ModsObjectsJfgMineState *state) {
    JfgMineAttachedObj *attached = state->attached_obj;
    s16 attached_type;
    JfgMineMtxState *attached_mtx;

    if (attached == NULL) {
        return;
    }

    attached_type = attached->obj_type;
    attached_mtx = attached->mtx_state;

    if (attached_type == JFG_MINE_OBJ_BRIDGE) {
        jfgMineBridgeMoveWith(obj, attached, &state->rel_mtx.m[3][0]);
    } else if (attached_type == JFG_MINE_OBJ_SWITCH) {
        JfgMineAttachedState *attached_state = attached->state_ptr;

        if ((attached_state->status_flags & JFG_MINE_SWITCH_DESTROYED_MASK) != 0U) {
            state->mode = JFG_MINE_STATE_DETONATE;
        }
    } else if (attached_type == JFG_MINE_OBJ_BREAKABLE) {
        if (attached->health_or_state <= 0) {
            state->mode = JFG_MINE_STATE_DETONATE;
        }
    } else if (attached_mtx->active_flag != 0) {
        Vec3f world_pos;

        mathMtxXFMF(
            &attached_mtx->fwd_matrices[attached_mtx->mtx_idx],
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

static void mineStepFlight(Wave8ModsObjectsJfgMineObj *obj, Wave8ModsObjectsJfgMineState *state, s32 dt) {
    Vec3f prev_pos = obj->xfm.pos;
    s32 step_dt = dt;
    f32 step_dt_f;
    f32 move_y;
    JfgMineRayHit hit_info;

    if (dt < (s32)state->flight_timer) {
        state->flight_timer = (s16)(state->flight_timer - dt);
    } else {
        step_dt = (s32)state->flight_timer;
        state->flight_timer = 0;
    }

    if (obj->water_flag == 0) {
        obj->xfm.rot_y = (s16)(obj->xfm.rot_y + (dt << 10));
        obj->xfm.rot_x = (s16)(obj->xfm.rot_x + (dt << 11));
    }

    step_dt_f = (f32)step_dt;
    if (obj->water_flag != 0) {
        f32 drag_xz = Powerf(gMod112_minepushmtx_data_2, step_dt);
        f32 drag_y = Powerf(gMod112_minepushmtx_data_3, step_dt);
        f32 cur_vy = obj->vel.y;

        obj->vel.x *= drag_xz;
        obj->vel.y = cur_vy + ((gMod112_minepushmtx_data_4 - cur_vy) * drag_y);
        obj->vel.z *= drag_xz;
        move_y = obj->vel.y * step_dt_f;
    } else {
        move_y = (obj->vel.y * step_dt_f) + ((gMod112_minepushmtx_data_5 * step_dt_f) * step_dt_f);
        obj->vel.y += gMod112_minepushmtx_data_6 * step_dt_f;
    }

    objMoveXYZ(obj, obj->vel.x * step_dt_f, move_y, obj->vel.z * step_dt_f);

    if (obj->water_flag == 0) {
        f32 water_y = 0.0f;

        if ((trackPolyHeight(obj->xfm.pos.x, obj->xfm.pos.z, &water_y, JFG_MINE_TRACK_WATER_MASK) &
             JFG_MINE_TRACK_WATER_MASK) != 0) {
            if (obj->xfm.pos.y < water_y) {
                f32 saved_y = obj->xfm.pos.y;
                s16 saved_rot_y = obj->xfm.rot_y;

                obj->water_flag = 8;
                obj->xfm.rot_y = 0;
                obj->part_trigger_flags = 6;
                obj->xfm.pos.y = water_y;
                partUpdateTriggers(obj, 2);
                jfgMinePlaySndXYZ(
                    JFG_MINE_SFX_WATER_SPLASH,
                    obj->xfm.pos.x,
                    water_y,
                    obj->xfm.pos.z,
                    JFG_MINE_SFX_PRIORITY,
                    NULL
                );
                obj->xfm.pos.y = saved_y;
                obj->xfm.rot_y = saved_rot_y;
            }
        }
    }

    if (trackNearestIntersection(
            jfgMinePtrToWord(obj),
            &prev_pos,
            &obj->xfm.pos,
            &hit_info,
            JFG_MINE_TRACK_WATER_MASK,
            0
        ) != 0) {
        objMoveXYZ(
            obj,
            hit_info.hit_pos.x - obj->xfm.pos.x,
            hit_info.hit_pos.y - obj->xfm.pos.y,
            hit_info.hit_pos.z - obj->xfm.pos.z
        );

        if (hit_info.surface_attr == JFG_MINE_ATTR_BOUNCE) {
            obj->vel.x = hit_info.normal.x * JFG_MINE_BOUNCE_XZ_SCALE;
            obj->vel.y = hit_info.normal.y;
            obj->vel.z = hit_info.normal.z * JFG_MINE_BOUNCE_XZ_SCALE;
        } else {
            JfgMineAttachedObj *hit_obj;

            if (state->mine_type == JFG_MINE_TYPE_PROXIMITY) {
                state->mode = JFG_MINE_STATE_PROXIMITY_ARM;
            } else if (state->mine_type == JFG_MINE_TYPE_TIMED) {
                state->mode = (state->beep_count != 0) ? JFG_MINE_STATE_TIMED_BEEP : JFG_MINE_STATE_DETONATE;
            } else {
                state->mode = JFG_MINE_STATE_ATTACHED_BEEP;
            }

            hit_obj = jfgMineAttachedFromWord(hit_info.hit_obj_word);
            state->attached_obj = hit_obj;
            if (hit_obj != NULL) {
                JfgMineMtxState *attached_mtx = hit_obj->mtx_state;
                Mtx44 local_mtx;

                matrixScaleRpyXyzBuild(&obj->xfm, &local_mtx);
                mathMtxCatF(
                    &local_mtx,
                    &attached_mtx->inv_matrices[attached_mtx->mtx_idx],
                    &state->rel_mtx
                );
                matrixTransposeVectorMultiply(
                    &attached_mtx->fwd_matrices[attached_mtx->mtx_idx],
                    &hit_info.normal,
                    &state->hit_plane
                );
            } else {
                state->hit_plane.x = hit_info.normal.x;
                state->hit_plane.y = hit_info.normal.y;
                state->hit_plane.z = hit_info.normal.z;
                state->hit_plane.w = hit_info.plane_w;
            }
            state->stuck_flag = 1;
        }
    } else if (state->flight_timer == 0) {
        state->mode = JFG_MINE_STATE_DETONATE;
    }

    obj->part_trigger_flags = obj->water_flag | 1;
    partUpdateTriggers(obj, dt);
}

static void mineStepProximity(Wave8ModsObjectsJfgMineObj *obj, Wave8ModsObjectsJfgMineState *state, s32 dt) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 target_near = 0;
    s32 idx;

    state->pulse_phase = (u8)(state->pulse_phase + (dt * 4));

    for (idx = start_idx; (idx < end_idx) && (target_near == 0); idx++) {
        Wave8ModsObjectsJfgMineObj *other = jfgMineObjFromBytes(obj_list[idx]);
        s16 other_type = other->obj_type;

        if ((other_type == JFG_MINE_OBJ_PLAYER) ||
            (other_type == JFG_MINE_OBJ_SQUADDIE) ||
            (other_type == JFG_MINE_OBJ_TARGET_ALT)) {
            f32 dx = other->xfm.pos.x - obj->xfm.pos.x;
            f32 dy = other->xfm.pos.y - obj->xfm.pos.y;
            f32 dz = other->xfm.pos.z - obj->xfm.pos.z;

            if (((dx * dx) + (dy * dy) + (dz * dz)) < JFG_MINE_PROX_DIST_SQ) {
                target_near = 1;
            }
        }
    }

    if ((state->mode == JFG_MINE_STATE_PROXIMITY_ARM) && (target_near == 0)) {
        jfgMinePlaySndXYZ(
            JFG_MINE_SFX_PROX_ARM,
            obj->xfm.pos.x,
            obj->xfm.pos.y,
            obj->xfm.pos.z,
            JFG_MINE_SFX_PRIORITY,
            NULL
        );
        state->mode = JFG_MINE_STATE_PROXIMITY_ACTIVE;
    } else if (state->mode == JFG_MINE_STATE_PROXIMITY_ACTIVE) {
        objAnimDframe(obj, JFG_MINE_ANIM_RATE, (f32)dt);
        if (target_near != 0) {
            state->mode = JFG_MINE_STATE_DETONATE;
        } else if (state->snd_handle == 0) {
            state->snd_pending = 1;
        } else {
            amSndSetXYZ(
                jfgMineWordToOpaque(state->snd_handle),
                obj->xfm.pos.x,
                obj->xfm.pos.y,
                obj->xfm.pos.z
            );
        }
    }
}

static void mineDetonate(Wave8ModsObjectsJfgMineObj *obj, Wave8ModsObjectsJfgMineState *state) {
    f32 water_y = 0.0f;
    s32 poly_flags;
    JfgMineAttachedObj *blast_owner;
    u8 blast_type;

    if (state->mine_type == JFG_MINE_TYPE_REMOTE) {
        JfgMineAttachedObj *owner = state->owner_obj;

        if ((owner != NULL) && (owner->obj_type == JFG_MINE_OBJ_PLAYER)) {
            JfgMinePlayerState *pstate = owner->state_ptr;

            if (pstate->attached_mine == obj) {
                pstate->attached_mine = NULL;
            }
        }
    }

    if (state->snd_handle != 0) {
        amSndStopXYZ(state->snd_handle);
    }
    state->snd_pending = 0;

    poly_flags = trackPolyHeight(
        obj->xfm.pos.x,
        obj->xfm.pos.z,
        &water_y,
        JFG_MINE_TRACK_WATER_MASK
    );
    if ((poly_flags & JFG_MINE_TRACK_WATER_MASK) != 0) {
        if (obj->xfm.pos.y < water_y) {
            if ((water_y - obj->xfm.pos.y) < JFG_MINE_WATER_DEPTH_MIN) {
                poly_flags = 0;
            }
        } else {
            poly_flags = 0;
        }
    } else {
        poly_flags = 0;
    }

    blast_owner = state->blast_owner;
    if ((blast_owner != NULL) && (blast_owner->obj_type != JFG_MINE_OBJ_PLAYER)) {
        blast_owner = NULL;
    }

    blast_type = jfgMineGetBlastType(state->mine_type);

    if ((poly_flags & JFG_MINE_TRACK_WATER_MASK) != 0) {
        explosionStart(
            JFG_MINE_EXPLOSION_WATER,
            (s16)obj->xfm.pos.x,
            (s16)obj->xfm.pos.y,
            (s16)obj->xfm.pos.z,
            (s32)blast_type,
            jfgMinePtrToWord(blast_owner)
        );
    } else {
        Vec3f blast_dir;
        JfgMineExplosionSetup exp_setup = { 0 };
        Wave8ModsObjectsJfgMineObj *spawned;

        if (state->attached_obj != NULL) {
            JfgMineMtxState *attached_mtx = state->attached_obj->mtx_state;

            matrixTransposeVectorMultiply(
                &attached_mtx->inv_matrices[attached_mtx->mtx_idx],
                &state->hit_plane,
                &blast_dir
            );
        } else {
            blast_dir.x = state->hit_plane.x;
            blast_dir.y = state->hit_plane.y;
            blast_dir.z = state->hit_plane.z;
        }

        exp_setup.type_id = JFG_MINE_OBJ_SETUP_BLAST_FX;
        exp_setup.pos_x = (s16)obj->xfm.pos.x;
        exp_setup.pos_y = (s16)obj->xfm.pos.y;
        exp_setup.pos_z = (s16)obj->xfm.pos.z;
        exp_setup.rot_x = (s16)(Arctanf(blast_dir.x, blast_dir.z) + JFG_MINE_ANGLE_HALF_TURN);
        exp_setup.rot_y = (s16)Arctanf(
            blast_dir.y,
            sqrtf((blast_dir.x * blast_dir.x) + (blast_dir.z * blast_dir.z))
        );
        exp_setup.param_10 = 2;
        exp_setup.blast_type = blast_type;
        exp_setup.param_12 = 0;
        exp_setup.stuck_flag = (s8)state->stuck_flag;
        exp_setup.owner_word = jfgMinePtrToWord(blast_owner);

        spawned = jfgMineObjFromSetup(objSetupObject(&exp_setup.type_id, 1));
        if (spawned != NULL) {
            spawned->parent_def = NULL;
        }

        jfgMineExplosionAddBlast(
            obj->xfm.pos.x,
            obj->xfm.pos.y,
            obj->xfm.pos.z,
            JFG_MINE_BLAST_RADIUS,
            JFG_MINE_BLAST_DAMAGE,
            JFG_MINE_BLAST_DURATION,
            blast_type,
            blast_owner
        );
    }

    jfgMinePlaySndXYZ(
        JFG_MINE_SFX_EXPLOSION,
        obj->xfm.pos.x,
        obj->xfm.pos.y,
        obj->xfm.pos.z,
        JFG_MINE_SFX_PRIORITY,
        NULL
    );
    squadsAddInterestingEvent(
        0,
        (s16)obj->xfm.pos.x,
        (s16)obj->xfm.pos.y,
        (s16)obj->xfm.pos.z,
        5,
        1,
        JFG_MINE_EVENT_RADIUS
    );
    objFreeObject(obj);
}

void mineControl(OpaquePtr obj_raw, s32 dt) {
    Wave8ModsObjectsJfgMineObj *obj = obj_raw;
    Wave8ModsObjectsJfgMineState *state = obj->state;
    JfgMineHitbox *hitbox;
    u8 mode;
    JfgMineAttachedObj *attached;
    JfgMineModelInst *inst;
    JfgMineModelData *model;

    runlinkSetDestructTimer(gMod112_minepushmtx_data_1, 2, 2);

    mineUpdateAttachedPosition(obj, state);

    hitbox = obj->hitbox;
    if (hitbox != NULL) {
        if (state->damaged_flag != 0) {
            hitbox->health = (s16)(hitbox->health - (dt * 16));
        }
        if (obj->hitbox->health <= 0) {
            state->mode = JFG_MINE_STATE_DETONATE;
        }
    }

    mode = state->mode;
    state->damaged_flag = 0;

    switch (mode) {
    case JFG_MINE_STATE_FLYING:
        mineStepFlight(obj, state, dt);
        break;
    case JFG_MINE_STATE_PROXIMITY_ARM:
    case JFG_MINE_STATE_PROXIMITY_ACTIVE:
        mineStepProximity(obj, state, dt);
        break;
    case JFG_MINE_STATE_TIMED_BEEP:
        state->beep_timer = (s8)(state->beep_timer - dt);
        if (state->beep_timer <= 0) {
            state->beep_count = (s8)(state->beep_count - 1);
            if (state->beep_count != 0) {
                jfgMinePlaySndXYZ(
                    JFG_MINE_SFX_TIMED_BEEP,
                    obj->xfm.pos.x,
                    obj->xfm.pos.y,
                    obj->xfm.pos.z,
                    JFG_MINE_SFX_PRIORITY,
                    NULL
                );
                state->beep_timer = (s8)(state->beep_timer + JFG_MINE_BEEP_INTERVAL);
            } else {
                state->mode = JFG_MINE_STATE_DETONATE;
            }
        }
        break;
    case JFG_MINE_STATE_ATTACHED_BEEP:
        if (state->owner_obj == NULL) {
            state->mode = JFG_MINE_STATE_DETONATE;
        } else {
            state->beep_timer = (s8)(state->beep_timer - dt);
            if (state->beep_timer <= 0) {
                jfgMinePlaySndXYZ(
                    JFG_MINE_SFX_ATTACHED_BEEP,
                    obj->xfm.pos.x,
                    obj->xfm.pos.y,
                    obj->xfm.pos.z,
                    JFG_MINE_SFX_PRIORITY,
                    NULL
                );
                state->beep_timer = (s8)(state->beep_timer + JFG_MINE_BEEP_INTERVAL);
            }
        }
        break;
    case JFG_MINE_STATE_DETONATE:
        mineDetonate(obj, state);
        break;
    case JFG_MINE_STATE_FADE_OUT:
        state->pulse_phase = (u8)(state->pulse_phase + (dt * 4));
        obj->fade_alpha -= dt * 16;
        if (obj->fade_alpha <= 0) {
            obj->fade_alpha = 0;
            objFreeObject(obj);
        }
        break;
    default:
        break;
    }

    attached = state->attached_obj;
    if ((attached != NULL) && (attached->obj_type != JFG_MINE_OBJ_BRIDGE)) {
        JfgMineMtxState *attached_mtx = attached->mtx_state;

        mathMtxCatF(
            &state->rel_mtx,
            &attached_mtx->fwd_matrices[attached_mtx->mtx_idx],
            &state->world_mtx
        );
    } else {
        matrixScaleRpyXyzBuild(&obj->xfm, &state->world_mtx);
    }

    inst = obj->model_insts[(s32)obj->lod_idx];
    model = inst->model_data;
    if (model->has_bones != 0) {
        modGenAnimMatrices(jfgMineModelInstAsBytes(inst), model, obj, 1.0f, 0.0f);
        lightObject(obj, inst, obj->light_state, inst->mtx_bufs[(s32)inst->mtx_buf_idx]);
    } else {
        if (model->tex_anim_flag != 0U) {
            inst->mtx_buf_idx = (s8)(inst->mtx_buf_idx ^ 1);
        }
        lightObject(obj, inst, obj->light_state, jfgMineMtxAsS32Ptr(&state->world_mtx));
    }

    if (model->tex_anim_flag != 0U) {
        objAnimTextures(obj, model, inst, (s32)inst->dirty);
    }
    inst->dirty = 0;
}
