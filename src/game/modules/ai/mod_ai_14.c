/* Jet Force Gemini AI module: interactive terminal state machine, hologram control, camera framing, and screen UV animation. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b06.h"

s32 terminalinit_step_1(
    OpaquePtr obj_raw,
    OpaquePtr player_state_raw,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z,
    f32 *out_radius_sq
) {
    JfgTerminalObj *obj = obj_raw;

    (void)player_state_raw;
    *out_x = obj->pos.x;
    *out_y = obj->pos.y;
    *out_z = obj->pos.z;
    *out_radius_sq = gMod127_terminalinit_data_1;
    return 0;
}

void terminalInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgTerminalObj *obj = obj_raw;
    const JfgTerminalSetup *setup = setup_raw;
    JfgTerminalState *state = obj->state;

    obj->rot.x = (s16)(setup->yaw_byte << 8);
    state->mode = JFG_TERM_STATE_IDLE;
    state->timer = 0;
    state->holo_obj = NULL;
    state->holo_orbit_angle = 0;
    state->holo_spin_speed = 0;
    state->snd_handle = 0;
    state->hint_id = setup->hint_id;
    state->holo_vel_z = 0.0f;
    state->holo_accel_z = 0.0f;

    objAnimSetMove(NULL, 0, 0.0f);
    objAnimSetMove(obj, 0, 0.0f);
    jfgTerminalInitHitbox(obj);
}

void terminalControl(OpaquePtr obj_raw, s32 dt) {
    JfgTerminalObj *obj = obj_raw;
    JfgTerminalObj *player = jfgTerminalObjFromPlayerIdx(0);
    JfgTerminalState *state;
    JfgTerminalPlayerState *player_state;
    JfgTerminalObj *holo;
    Vec3f holo_offset;
    f32 holo_lerp_base = 0.0f;
    s32 move_holo = 0;

    if (player == NULL) {
        objFreeObject(obj);
        return;
    }

    state = obj->state;
    player_state = player->state;
    obj->runtime_flags = 0;

    switch (state->mode) {
    case JFG_TERM_STATE_IDLE:
        if (joyGetPressed(0) & JFG_TERM_JOY_ACTIVATE_MASK) {
            Vec3f target_pos;
            f32 dist_sq_limit = 0.0f;
            f32 dx;
            f32 dy;
            f32 dz;
            s16 yaw_diff;

            terminalinit_step_1(
                obj,
                player_state,
                &target_pos.x,
                &target_pos.y,
                &target_pos.z,
                &dist_sq_limit
            );
            dx = target_pos.x - player->pos.x;
            dy = target_pos.y - player->pos.y;
            dz = target_pos.z - player->pos.z;
            yaw_diff = (s16)((player->rot.x - obj->rot.x) - 0x8000);

            if ((((dx * dx) + (dz * dz)) < dist_sq_limit) &&
                (dy >= -8.0f) && (dy <= 8.0f) &&
                (yaw_diff >= JFG_TERM_YAW_RANGE_MIN) && (yaw_diff < JFG_TERM_YAW_RANGE_MAX)) {
                state->mode = JFG_TERM_STATE_OPENING;
                terminalCameraInit(obj);
                mainPauseDisable(JFG_TERM_PAUSE_LOCK_FRAMES);
                player_state->input_lock_1F9 = 2;
                objAnimSetMove(obj, 0, 0.0f);
            }
        }
        break;

    case JFG_TERM_STATE_OPENING:
        mainPauseDisable(JFG_TERM_PAUSE_LOCK_FRAMES);
        objAnimDframe(obj, JFG_TERM_DOOR_OPEN_SPEED, (f32)dt);
        if (obj->anim_frame == 1.0f) {
            state->mode = JFG_TERM_STATE_SPIN_UP;
            state->timer = 0x78;
            state->anim_speed = gMod127_terminalinit_data_2;
            objAnimSetMove(obj, 1, 0.0f);
        }
        break;

    case JFG_TERM_STATE_SPIN_UP: {
        f32 dt_f = (f32)dt;

        mainPauseDisable(JFG_TERM_PAUSE_LOCK_FRAMES);
        objAnimDframe(obj, state->anim_speed, dt_f);
        state->anim_speed += gMod127_terminalinit_data_4 * dt_f;
        if (state->anim_speed > gMod127_terminalinit_data_3) {
            state->anim_speed = gMod127_terminalinit_data_3;
        }
        if (state->anim_speed > gMod127_terminalinit_data_5) {
            obj->runtime_flags = 1;
            if (state->snd_handle == 0) {
                amSndPlay(JFG_TERM_SFX_HUM, &state->snd_handle);
            }
        }
        state->timer = (s16)(state->timer - dt);
        if (state->timer <= 0) {
            state->mode = JFG_TERM_STATE_SPIN_DOWN;
            state->timer = 0x80;
            state->holo_orbit_angle = 0;
            state->holo_spin_speed = 0xFF;
            if (state->snd_handle != 0) {
                amSndStop();
            }
            amSndPlay(JFG_TERM_SFX_CHIME, NULL);
        }
        break;
    }

    case JFG_TERM_STATE_SPIN_DOWN: {
        f32 dt_f = (f32)dt;

        mainPauseDisable(JFG_TERM_PAUSE_LOCK_FRAMES);
        objAnimDframe(obj, state->anim_speed, dt_f);
        state->anim_speed -= gMod127_terminalinit_data_7 * dt_f;
        if (state->anim_speed < gMod127_terminalinit_data_6) {
            state->anim_speed = gMod127_terminalinit_data_6;
        }
        if (state->anim_speed > gMod127_terminalinit_data_8) {
            obj->runtime_flags = 1;
        }
        state->timer = (s16)(state->timer - dt);
        if (state->timer <= 0) {
            state->mode = JFG_TERM_STATE_READING;
            hinttextStart((s32)state->hint_id, 0);
        }
        break;
    }

    case JFG_TERM_STATE_READING:
        mainPauseDisable(JFG_TERM_PAUSE_LOCK_FRAMES);
        objAnimDframe(obj, state->anim_speed, (f32)dt);
        if (joyGetPressed(0) & JFG_TERM_JOY_SKIP_MASK) {
            hinttextStop();
        }
        if (hinttextActive() == 0) {
            state->mode = JFG_TERM_STATE_CLOSING;
            objAnimSetMove(obj, 2, 1.0f);
            gMod127_terminalinit_bss_16 = gMod127_terminalinit_bss_7;
            gMod127_terminalinit_bss_17 = gMod127_terminalinit_bss_8;
            gMod127_terminalinit_bss_18 = jfgTermCamGetSavedYaw();
            gMod127_terminalinit_bss_19 = gMod127_terminalinit_data_9;
            gMod127_terminalinit_bss_20 = gMod127_terminalinit_data_10;
            gMod127_terminalinit_bss_21 = 0;
            state->holo_vel_z = 0.0f;
            state->holo_accel_z = 0.0f;
            amSndPlay(JFG_TERM_SFX_CHIME, NULL);
        }
        break;

    case JFG_TERM_STATE_CLOSING:
        mainPauseDisable(JFG_TERM_PAUSE_LOCK_FRAMES);
        objAnimDframe(obj, JFG_TERM_DOOR_CLOSE_SPEED, (f32)dt);
        if (obj->anim_frame == 0.0f) {
            state->mode = JFG_TERM_STATE_IDLE;
            player_state->input_lock_1F9 = 0;
        }
        break;

    default:
        break;
    }

    partUpdateTriggers(obj, dt);
    holo = state->holo_obj;

    if (holo != NULL) {
        if ((state->mode == JFG_TERM_STATE_SPIN_DOWN) || (state->mode == JFG_TERM_STATE_READING)) {
            holo->rot.y = -0x800;
            holo->rot.z = 0;
            holo->runtime_flags = 0;
            holo->rot.x = obj->rot.x;

            if (state->holo_spin_speed > 0) {
                s32 step;

                for (step = 0; step < (dt * 2); step++) {
                    if (state->holo_orbit_angle < 0xC000) {
                        state->holo_orbit_angle += 0x100;
                        holo->runtime_flags = 1;
                    } else if (state->holo_spin_speed > 0) {
                        state->holo_orbit_angle += state->holo_spin_speed;
                        state->holo_spin_speed -= 2;
                    }
                }

                holo_offset.x = Sinf((u32)state->holo_orbit_angle) * -85.0f;
                holo_offset.y = (Cosf((state->holo_orbit_angle * 3) >> 2) * 55.0f) + 100.0f;
                holo_offset.z = (Cosf(state->holo_orbit_angle) * 85.0f) - 35.0f;
                holo_lerp_base = 0.0f;

                holo->rot.x = (s16)((holo->rot.x - state->holo_orbit_angle) + (state->holo_spin_speed << 6));
                holo->rot.z = (s16)(holo->rot.z - (state->holo_spin_speed * 0x10));
            } else {
                objAnimDframe(holo, JFG_TERM_HOLO_OPEN_ANIM_SPEED, (f32)dt);
                holo_offset.x = 0.0f;
                holo_offset.y = (Sinf((u32)holo->hover_phase) * 8.0f) + 100.0f;
                holo_offset.z = 50.0f;
                holo_lerp_base = gMod127_terminalinit_data_11;
            }

            holo->flags_06 &= (s16)(~JFG_TERM_OBJ_HIDDEN_FLAG);
            holo->hover_phase += dt << 8;
            holo->fade_alpha += dt * 4;
            if (holo->fade_alpha >= 0x100) {
                holo->fade_alpha = 0xFF;
            }
            partUpdateTriggers(holo, dt);
            move_holo = 1;
        } else if (holo->fade_alpha != 0) {
            f32 dt_f = (f32)dt;
            Vec3f holo_delta;
            s32 step;

            for (step = 0; step < dt; step++) {
                state->holo_accel_z += gMod127_terminalinit_data_12;
                state->holo_vel_z += state->holo_accel_z;
                holo->rot.y = (s16)(holo->rot.y + 0x40);
                if (holo->rot.y >= 0x4001) {
                    holo->rot.y = 0x4000;
                }
                if (state->holo_vel_z > 5.0f) {
                    state->holo_vel_z = 5.0f;
                }
            }

            holo_delta.x = 0.0f;
            holo_delta.y = 0.0f;
            holo_delta.z = -state->holo_vel_z * dt_f;
            mathOneFloatPY(&holo->rot.x, &holo_delta);
            objMoveXYZnocheck();
            objMoveXYZ(holo, holo_delta.x, holo_delta.y, holo_delta.z);

            holo->fade_alpha -= dt * 2;
            if (holo->fade_alpha <= 0) {
                holo->fade_alpha = 0;
                holo->flags_06 |= JFG_TERM_OBJ_HIDDEN_FLAG;
            }
            holo->runtime_flags = 1;
            partUpdateTriggers(holo, dt);
            objAnimDframe(holo, JFG_TERM_HOLO_CLOSE_ANIM_SPEED, dt_f);
        } else {
            holo->hover_phase = 0;
            holo->fade_alpha = 0;
            holo->anim_frame = 1.0f;
        }

        if (move_holo != 0) {
            Vec3f target_pos;
            f32 blend;

            pointListRPYTransform(1, &obj->rot, &holo_offset, &holo_offset);
            target_pos.x = holo_offset.x + obj->pos.x;
            target_pos.y = holo_offset.y + obj->pos.y;
            target_pos.z = holo_offset.z + obj->pos.z;
            blend = 1.0f - Powerf(holo_lerp_base, dt);

            objMoveXYZnocheck();
            objMoveXYZ(
                holo,
                (target_pos.x - holo->pos.x) * blend,
                (target_pos.y - holo->pos.y) * blend,
                (target_pos.z - holo->pos.z) * blend
            );
        }
    } else {
        s32 list_idx = 0;
        s32 list_count = 0;
        BytePtr *obj_list = objGetObjList(&list_idx, &list_count);

        while (list_idx < list_count) {
            JfgTerminalObj *cand = jfgTerminalObjFromBytePtr(obj_list[list_idx]);

            list_idx += 1;
            if (cand->obj_type == JFG_TERM_HOLO_OBJ_TYPE) {
                state->holo_obj = cand;
                cand->fade_alpha = 0;
                break;
            }
        }
    }

    terminalinit_step_2(obj, dt);
}

void terminalCameraInit(OpaquePtr obj_raw) {
    JfgTerminalObj *obj = obj_raw;
    JfgTerminalObj *cam = camGetPtr();
    Vec3f local_offset;
    Vec3f pivot;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 horiz_dist;
    s16 saved_yaw;

    local_offset.x = 0.0f;
    local_offset.y = 70.0f;
    local_offset.z = -40.0f;
    pointListRPYTransform(1, &obj->rot, &local_offset, &local_offset);
    gMod127_terminalinit_bss_4 = local_offset.x + obj->pos.x;
    gMod127_terminalinit_bss_5 = local_offset.y + obj->pos.y;
    gMod127_terminalinit_bss_6 = local_offset.z + obj->pos.z;

    local_offset.x = 0.0f;
    local_offset.y = 0.0f;
    local_offset.z = 0.0f;
    pointListRPYTransform(1, &obj->rot, &local_offset, &local_offset);
    pivot.x = local_offset.x + obj->pos.x;
    pivot.y = local_offset.y + obj->pos.y;
    pivot.z = local_offset.z + obj->pos.z;
    jfgTermCamSetPivot(pivot);

    dx = cam->pos.x - pivot.x;
    dy = cam->pos.y - pivot.y;
    dz = cam->pos.z - pivot.z;

    horiz_dist = sqrtf((dx * dx) + (dz * dz));
    saved_yaw = (s16)(0x8000 - Arctanf(dx, dz));

    gMod127_terminalinit_bss_7 = horiz_dist;
    gMod127_terminalinit_bss_8 = dy;
    jfgTermCamSetSavedYaw(saved_yaw);
    gMod127_terminalinit_bss_10 = cam->rot.x;
    gMod127_terminalinit_bss_11 = cam->rot.y;
    gMod127_terminalinit_bss_12 = cam->rot.z;

    jfgTermCamSetCurDist(horiz_dist);
    jfgTermCamSetCurHeight(dy);
    jfgTermCamSetCurYaw(saved_yaw);

    gMod127_terminalinit_bss_16 = 200.0f;
    gMod127_terminalinit_bss_17 = 100.0f;
    gMod127_terminalinit_bss_18 = (s16)(0x2800 - obj->rot.x);
    gMod127_terminalinit_bss_19 = gMod127_terminalinit_data_13;
    gMod127_terminalinit_bss_20 = gMod127_terminalinit_data_14;
    gMod127_terminalinit_bss_21 = 1;
}

void terminalCameraUpdate(OpaquePtr cam_raw, s32 dt) {
    JfgTerminalObj *cam = cam_raw;
    Vec3f pivot = jfgTermCamGetPivot();
    f32 pos_blend = 1.0f - Powerf(gMod127_terminalinit_bss_19, dt);
    f32 cur_dist = jfgTermCamGetCurDist();
    f32 cur_height = jfgTermCamGetCurHeight();
    s16 cur_yaw;
    f32 sin_yaw;
    f32 cos_yaw;
    s16 aim_yaw;
    s16 aim_pitch;
    s16 aim_roll;
    f32 rot_blend;

    cur_dist += (gMod127_terminalinit_bss_16 - cur_dist) * pos_blend;
    cur_height += (gMod127_terminalinit_bss_17 - cur_height) * pos_blend;
    jfgTermCamSetCurDist(cur_dist);
    jfgTermCamSetCurHeight(cur_height);

    cur_yaw = dAngle(jfgTermCamGetCurYaw(), gMod127_terminalinit_bss_18, pos_blend);
    jfgTermCamSetCurYaw(cur_yaw);

    sin_yaw = Sinf((u32)(s32)cur_yaw);
    cos_yaw = Cosf((s32)cur_yaw);
    cam->pos.x = (sin_yaw * cur_dist) + pivot.x;
    cam->pos.y = pivot.y + cur_height;
    cam->pos.z = pivot.z - (cos_yaw * cur_dist);

    if (gMod127_terminalinit_bss_21 != 0) {
        f32 dx = cam->pos.x - gMod127_terminalinit_bss_4;
        f32 dy = cam->pos.y - gMod127_terminalinit_bss_5;
        f32 dz = cam->pos.z - gMod127_terminalinit_bss_6;

        aim_yaw = (s16)(0x8000 - Arctanf(dx, dz));
        aim_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));
        aim_roll = 0;
    } else {
        aim_yaw = gMod127_terminalinit_bss_10;
        aim_pitch = gMod127_terminalinit_bss_11;
        aim_roll = gMod127_terminalinit_bss_12;
    }

    rot_blend = 1.0f - Powerf(gMod127_terminalinit_bss_20, dt);
    cam->rot.x = dAngle(cam->rot.x, aim_yaw, rot_blend);
    cam->rot.y = dAngle(cam->rot.y, aim_pitch, rot_blend);
    cam->rot.z = dAngle(cam->rot.z, aim_roll, rot_blend);
}

void terminalinit_step_2(OpaquePtr obj_raw, s32 dt) {
    JfgTerminalObj *obj = obj_raw;
    JfgTerminalState *state = obj->state;
    JfgTerminalModelInst *model_inst = obj->models[0];
    JfgTerminalModel *model = model_inst->model;
    s32 uv_wrap_mask = ((s32)model->tex_hdr->tex_info->height_log2 << 5) - 1;
    s16 batch_count = model->batch_count;
    JfgTerminalModelBatch *batches = model->batches;
    s32 batch_idx;
    u8 mat_count;
    JfgTerminalVtxAnim *vtx_anims;
    s32 mat_idx;

    for (batch_idx = 0; batch_idx < (s32)batch_count; batch_idx++) {
        if (batches[batch_idx].type == 7U) {
            s16 start_tri = batches[batch_idx].start_tri;
            s16 end_tri = batches[batch_idx + 1].start_tri;
            s32 tri_count = (s32)(end_tri - start_tri);
            JfgTerminalTri *tris = &model->tris[start_tri];
            s32 tri_idx;

            for (tri_idx = 0; tri_idx < tri_count; tri_idx++) {
                JfgTerminalTri *tri = &tris[tri_idx];

                if (state->mode == JFG_TERM_STATE_IDLE) {
                    s16 v0_orig = tri->v0;
                    s16 dv1 = (s16)(tri->v1 - v0_orig);
                    s16 dv2 = (s16)(tri->v2 - v0_orig);
                    s16 v0_wrapped = (s16)((v0_orig + (dt * 0x10)) & uv_wrap_mask);

                    tri->v0 = v0_wrapped;
                    tri->v1 = (s16)(v0_wrapped + dv1);
                    tri->v2 = (s16)(v0_wrapped + dv2);
                } else {
                    s16 v0 = tri->v0;
                    s16 v1 = tri->v1;
                    s16 v2 = tri->v2;
                    s16 min_v = (v1 < v0) ? v1 : v0;

                    tri->v0 = (s16)(v0 - min_v);
                    tri->v1 = (s16)(v1 - min_v);
                    tri->v2 = (s16)(v2 - min_v);
                }
            }
        }
    }

    mat_count = model->mat_count;
    vtx_anims = model_inst->vtx_anims;
    for (mat_idx = 0; mat_idx < (s32)mat_count; mat_idx++) {
        if ((vtx_anims[mat_idx].flags & 0xFF) == 7) {
            vtx_anims[mat_idx].value_00 = (state->mode == JFG_TERM_STATE_IDLE) ? 0 : 0x100;
        }
    }
}
