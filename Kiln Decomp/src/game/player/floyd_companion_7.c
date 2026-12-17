/* Jet Force Gemini player platform & ledge physics: implements controlPlatform, controlAttitude, controlHangOK, and controlGrabOK. */

#include "game_api.h"
#include "subsystems/wave4a_player_b02.h"

void controlPlatform(OpaquePtr obj_raw, OpaquePtr control_raw, s32 unused_arg) {
    JfgPlayerActorObj *obj = obj_raw;
    JfgPlayerCtrlState *control = control_raw;
    JfgPlayerPlatformObj *platform = control->platform_obj_510;
    JfgPlayerPlatformMtxState *mtx_state;

    (void)unused_arg;

    control->prev_platform_pos_524 = control->platform_ref_pos;
    mtx_state = (platform != NULL) ? platform->mtx_state : NULL;

    if ((mtx_state != NULL) && (mtx_state->active_flag != 0)) {
        s16 delta_yaw = (s16)(platform->rot_x - mtx_state->prev_rot_x);
        Vec3f delta;
        Vec3f world_pos;

        if (control->apply_platform_yaw_13E != 0U) {
            control->yaw_13C = (s16)(control->yaw_13C + delta_yaw);
        }

        if ((control->weapon_mode_568 == JFG_PLAYER_STATE_CLIMB_B) ||
            (control->weapon_mode_568 == JFG_PLAYER_STATE_HANG) ||
            (control->weapon_mode_568 == JFG_PLAYER_STATE_CLIMB_A) ||
            (control->weapon_mode_568 == JFG_PLAYER_STATE_GRAB)) {
            level_helper_20(obj, control, &world_pos.x, &world_pos.y, &world_pos.z);
            delta.x = world_pos.x - obj->pos.x;
            delta.y = world_pos.y - obj->pos.y;
            delta.z = world_pos.z - obj->pos.z;
        } else {
            u8 cur_idx = mtx_state->active_mtx_idx;
            Vec3f local_pos;

            mathMtxXFMF(
                &mtx_state->inv_matrices[cur_idx ^ 1U],
                obj->pos.x,
                obj->pos.y,
                obj->pos.z,
                &local_pos.x,
                &local_pos.y,
                &local_pos.z
            );
            mathMtxXFMF(
                &mtx_state->matrices[cur_idx],
                local_pos.x,
                local_pos.y,
                local_pos.z,
                &world_pos.x,
                &world_pos.y,
                &world_pos.z
            );
            delta.x = world_pos.x - obj->pos.x;
            delta.y = world_pos.y - obj->pos.y;
            delta.z = world_pos.z - obj->pos.z;
        }

        if ((control->weapon_mode_568 == JFG_PLAYER_STATE_CLIMB_B) ||
            (control->weapon_mode_568 == JFG_PLAYER_STATE_CLIMB_A)) {
            control->aim_yaw_11C = control->ledge_yaw_182;
        } else {
            control->aim_yaw_11C = (s16)(control->aim_yaw_11C + delta_yaw);
        }

        objMoveXYZ(obj, delta.x, delta.y, delta.z);
        control->platform_ref_pos.x += delta.x;
        control->platform_ref_pos.y += delta.y;
        control->platform_ref_pos.z += delta.z;
    }
}

void controlAttitude(OpaquePtr obj_raw, OpaquePtr control_raw, s32 unused_arg) {
    JfgPlayerActorObj *obj = obj_raw;
    JfgPlayerCtrlState *control = control_raw;
    u8 mode = control->weapon_mode_568;

    (void)unused_arg;

    if ((mode == JFG_PLAYER_STATE_CLIMB_B) ||
        (mode == JFG_PLAYER_STATE_HANG) ||
        (mode == JFG_PLAYER_STATE_CLIMB_A) ||
        (mode == JFG_PLAYER_STATE_GRAB)) {
        s16 pitch = control->ledge_pitch_17E;

        control->attitude_pitch_120 = pitch;
        obj->rot_z = pitch;
    }
}

void controlHangOK(
    OpaquePtr obj_raw,
    OpaquePtr control_raw,
    f32 stick_mag,
    f32 stick_yaw_f,
    OpaquePtr ledge_params_raw
) {
    JfgPlayerActorObj *obj = obj_raw;
    JfgPlayerCtrlState *control = control_raw;
    const JfgPlayerLedgeParams *ledge_params = ledge_params_raw;
    JfgPlayerLedgeSegment *ledge = &control->ledge_14C;
    JfgPlayerPlatformObj *platform;
    JfgPlayerPlatformMtxState *mtx_state = NULL;
    u8 cur_mtx_idx = 0U;
    s32 crossed;
    s32 hit_obj_addr = 0;
    Vec3f p0;
    Vec3f p1;
    Vec3f normal;
    Vec3f diff;
    Vec3f hang_pos;
    f32 horiz_len;
    s16 edge_yaw;
    s16 edge_pitch;
    s16 neg_yaw;
    s16 ledge_roll;
    s16 face_yaw;
    s16 stick_yaw;
    f32 ctrl_vel_x;
    f32 ctrl_vel_z;
    f32 cos_stick;
    f32 cos_face;
    f32 sin_face;
    f32 sin_stick;
    s32 hang_ok = 0;

    if (control->can_hang_184 == 0) {
        return;
    }

    if (control->platform_obj_510 != NULL) {
        crossed = hitGetLedgeCrossed(&control->platform_ref_pos, &obj->pos, ledge, &hit_obj_addr);
    } else {
        crossed = trackGetLedgeCrossed(&control->platform_ref_pos, &obj->pos, ledge);
    }

    if (crossed != -1) {
        return;
    }

    platform = control->platform_obj_510;
    if (platform != NULL) {
        Mtx44 *inv_mtx;
        Mtx44 *fwd_mtx;

        mtx_state = platform->mtx_state;
        cur_mtx_idx = mtx_state->active_mtx_idx;
        inv_mtx = &mtx_state->inv_matrices[cur_mtx_idx];
        fwd_mtx = &mtx_state->matrices[cur_mtx_idx];

        mathMtxXFMF(fwd_mtx, ledge->p0.x, ledge->p0.y, ledge->p0.z, &p0.x, &p0.y, &p0.z);
        mathMtxXFMF(fwd_mtx, ledge->p1.x, ledge->p1.y, ledge->p1.z, &p1.x, &p1.y, &p1.z);
        matrixTransposeVectorMultiply(inv_mtx, ledge->normal_ptr, &normal);
    } else {
        p0 = ledge->p0;
        p1 = ledge->p1;
        normal = *ledge->normal_ptr;
    }

    diff.x = p1.x - p0.x;
    diff.y = p1.y - p0.y;
    diff.z = p1.z - p0.z;

    hang_pos.x = (ledge->t * diff.x) + p0.x;
    hang_pos.y = (ledge->t * diff.y) + p0.y;
    hang_pos.z = (ledge->t * diff.z) + p0.z;

    horiz_len = sqrtf((diff.x * diff.x) + (diff.z * diff.z));
    edge_yaw = (s16)Arctanf(diff.x, diff.z);
    edge_pitch = (s16)Arctanf(diff.y, horiz_len);

    neg_yaw = (s16)(-edge_yaw);
    {
        f32 sin_neg_yaw = Sinf((u32)(s32)neg_yaw);
        f32 cos_neg_yaw = Cosf((s32)neg_yaw);

        ledge_roll = (s16)Arctanf((normal.z * sin_neg_yaw) + (normal.x * cos_neg_yaw), normal.y);
    }

    ctrl_vel_x = control->move_speed_04;
    ctrl_vel_z = control->side_speed_10;
    stick_yaw = (s16)(s32)stick_yaw_f;
    face_yaw = (s16)(edge_yaw - JFG_PLAYER_ANGLE_90);

    cos_stick = Cosf((s32)stick_yaw);
    cos_face = Cosf((s32)face_yaw);
    sin_face = Sinf((u32)(s32)face_yaw);
    sin_stick = Sinf((u32)(s32)stick_yaw);

    if ((-ledge_params->max_vel_x < ctrl_vel_x) &&
        (ctrl_vel_x < ledge_params->max_vel_x) &&
        (-ledge_params->max_vel_z < ctrl_vel_z) &&
        (ctrl_vel_z < ledge_params->max_vel_z)) {
        hang_ok = 1;
    } else if ((stick_mag == 0.0f) && ((ctrl_vel_x != 0.0f) || (ctrl_vel_z != 0.0f))) {
        hang_ok = 1;
    } else if (((sin_stick * sin_face) + (cos_face * cos_stick)) > 0.0f) {
        hang_ok = 1;
    }

    if ((hang_ok != 0) &&
        ((obj->pos.y - JFG_PLAYER_HANG_Y_TOL) < hang_pos.y) &&
        (hang_pos.y < (obj->pos.y + JFG_PLAYER_HANG_Y_TOL))) {
        JfgPlayerAdjacentLedge adj_ledge = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
        s32 adj_found;

        obj->pos = hang_pos;
        control->weapon_mode_568 = JFG_PLAYER_STATE_HANG;
        control->hang_steps_579 = (s8)ledge_params->step_count_14;
        control->aim_yaw_step_17C = (s16)(control->aim_yaw_11C - face_yaw);
        control->hang_frames_578 = (s8)ledge_params->hang_frames_18;

        platform = control->platform_obj_510;
        control->aim_yaw_step_17C = (s16)(control->aim_yaw_step_17C / ledge_params->step_count_14);
        control->turn_anim_state = 0;
        control->apply_platform_yaw_13E = 0U;
        control->hang_platform_16C = platform;
        control->hang_offset_170 = ledge_params->offset_08 / (f32)ledge_params->hang_frames_18;
        control->ledge_pitch_17E = edge_pitch;
        control->ledge_yaw_182 = face_yaw;
        control->ledge_roll_180 = ledge_roll;
        control->target_lock_flag = 0;
        control->hang_y_178 = hang_pos.y;

        if (platform != NULL) {
            adj_found = hitGetAdjacentLedge(obj, &adj_ledge);
        } else {
            adj_found = trackGetAdjacentLedge(obj, &adj_ledge);
        }

        control->hang_slide_vel_174 = 0.0f;
        if (adj_found != 0) {
            s16 adj_yaw;
            s16 yaw_diff;

            if (control->platform_obj_510 != NULL) {
                Mtx44 *fwd_mtx = &mtx_state->matrices[cur_mtx_idx];

                mathMtxXFMF(
                    fwd_mtx,
                    adj_ledge.p0.x,
                    adj_ledge.p0.y,
                    adj_ledge.p0.z,
                    &p0.x,
                    &p0.y,
                    &p0.z
                );
                mathMtxXFMF(
                    fwd_mtx,
                    adj_ledge.p1.x,
                    adj_ledge.p1.y,
                    adj_ledge.p1.z,
                    &p1.x,
                    &p1.y,
                    &p1.z
                );
                adj_yaw = (s16)Arctanf(p1.x - p0.x, p1.z - p0.z);
            } else {
                adj_yaw = (s16)Arctanf(adj_ledge.p1.x - adj_ledge.p0.x, adj_ledge.p1.z - adj_ledge.p0.z);
            }

            yaw_diff = (s16)(adj_yaw - edge_yaw);
            if ((yaw_diff < -JFG_PLAYER_LEDGE_YAW_TOL) || (yaw_diff >= (JFG_PLAYER_LEDGE_YAW_TOL + 1))) {
                f32 edge_len = sqrtf((diff.x * diff.x) + (diff.y * diff.y) + (diff.z * diff.z));

                if (ledge->t < 0.5f) {
                    f32 dist_from_start = edge_len * ledge->t;

                    if (dist_from_start < ledge_params->min_edge_dist_0C) {
                        control->hang_slide_vel_174 =
                            (ledge_params->min_edge_dist_0C - dist_from_start) / (f32)ledge_params->hang_frames_18;
                    }
                } else {
                    f32 dist_from_end = edge_len * (1.0f - ledge->t);

                    if (dist_from_end < ledge_params->min_edge_dist_0C) {
                        control->hang_slide_vel_174 =
                            -(ledge_params->min_edge_dist_0C - dist_from_end) / (f32)ledge_params->hang_frames_18;
                    }
                }
            }
        }
    }
}

void controlGrabOK(
    OpaquePtr obj_raw,
    OpaquePtr control_raw,
    s32 unused_a,
    s32 unused_b,
    OpaquePtr grab_params_raw
) {
    JfgPlayerActorObj *obj = obj_raw;
    JfgPlayerCtrlState *control = control_raw;
    const JfgPlayerLedgeParams *grab_params = grab_params_raw;
    JfgPlayerLedgeSegment *ledge = &control->ledge_14C;
    f32 move_speed;
    f32 probe_dist;
    Vec3f ray_start;
    Vec3f ray_end;
    s32 hit_obj_addr = 0;
    s32 crossed;

    (void)unused_a;
    (void)unused_b;

    if (obj->vel_y >= 0.0f) {
        return;
    }

    move_speed = control->move_speed_04;
    if (move_speed > 0.0f) {
        return;
    }

    probe_dist = (move_speed / JFG_PLAYER_GRAB_SPEED_DIV) * JFG_PLAYER_GRAB_SPEED_SCALE;
    if (probe_dist < JFG_PLAYER_GRAB_PROBE_MIN) {
        probe_dist = JFG_PLAYER_GRAB_PROBE_MIN;
    }

    ray_start.x = obj->pos.x;
    ray_start.y = obj->pos.y + grab_params->height_offset_10;
    ray_start.z = obj->pos.z;

    ray_end.x = ray_start.x - (Sinf((u32)(s32)control->aim_yaw_11C) * probe_dist);
    ray_end.y = ray_start.y;
    ray_end.z = ray_start.z - (Cosf((s32)control->aim_yaw_11C) * probe_dist);

    crossed = trackGetLedgeCrossed(&ray_start, &ray_end, ledge);
    if (crossed == 0) {
        Vec3f box_min;
        Vec3f box_max;

        box_min.x = obj->pos.x - probe_dist;
        box_min.y = obj->pos.y;
        box_min.z = obj->pos.z - probe_dist;
        box_max.x = obj->pos.x + probe_dist;
        box_max.y = obj->pos.y + JFG_PLAYER_GRAB_PROBE_MAX_Y;
        box_max.z = obj->pos.z + probe_dist;
        hitMakePolylist(&box_min, &box_max, -1, 0, 0);
        crossed = hitGetLedgeCrossed(&ray_start, &ray_end, ledge, &hit_obj_addr);
    }

    if (crossed == 1) {
        JfgPlayerPlatformObj *hit_platform = jfgPlayerPlatformFromAddr(hit_obj_addr);
        Vec3f p0;
        Vec3f p1;
        Vec3f diff;
        Vec3f grab_pos;

        if (hit_platform != NULL) {
            JfgPlayerPlatformMtxState *mtx_state = hit_platform->mtx_state;
            Mtx44 *fwd_mtx = &mtx_state->matrices[mtx_state->active_mtx_idx];

            mathMtxXFMF(fwd_mtx, ledge->p0.x, ledge->p0.y, ledge->p0.z, &p0.x, &p0.y, &p0.z);
            mathMtxXFMF(fwd_mtx, ledge->p1.x, ledge->p1.y, ledge->p1.z, &p1.x, &p1.y, &p1.z);
        } else {
            p0 = ledge->p0;
            p1 = ledge->p1;
        }

        diff.x = p1.x - p0.x;
        diff.y = p1.y - p0.y;
        diff.z = p1.z - p0.z;

        grab_pos.x = (ledge->t * diff.x) + p0.x;
        grab_pos.y = (ledge->t * diff.y) + p0.y;
        grab_pos.z = (ledge->t * diff.z) + p0.z;

        if ((obj->pos.y <= grab_pos.y) && (grab_pos.y < ray_start.y)) {
            f32 horiz_len = sqrtf((diff.x * diff.x) + (diff.z * diff.z));
            s16 face_yaw = (s16)(Arctanf(diff.x, diff.z) - JFG_PLAYER_ANGLE_90);
            s16 edge_pitch = (s16)Arctanf(diff.y, horiz_len);
            s16 rpy[3];
            Vec3f offset_vec;
            Vec3f target_pos;
            f32 dx;
            f32 dy;
            f32 dz;
            f32 vel_y;
            f32 accel_y;
            f32 disc;

            grab_pos.x += grab_params->offset_08 * Sinf((u32)(s32)face_yaw);
            grab_pos.z += grab_params->offset_08 * Cosf((s32)face_yaw);

            rpy[0] = face_yaw;
            rpy[1] = 0;
            rpy[2] = edge_pitch;
            offset_vec.x = 0.0f;
            offset_vec.y = -grab_params->height_offset_10;
            offset_vec.z = 0.0f;
            mathOneFloatRPY(rpy, &offset_vec);

            target_pos.x = offset_vec.x + grab_pos.x;
            target_pos.y = offset_vec.y + grab_pos.y;
            target_pos.z = offset_vec.z + grab_pos.z;

            dx = target_pos.x - obj->pos.x;
            dy = target_pos.y - obj->pos.y;
            dz = target_pos.z - obj->pos.z;

            vel_y = obj->vel_y;
            accel_y = -controlchr_gravity;
            disc = (vel_y * vel_y) + (2.0f * accel_y * dy);

            if (disc > 0.0f) {
                f32 frames_f = (-sqrtf(disc) - vel_y) / accel_y;

                if (frames_f >= 1.0f) {
                    s8 frames_i;

                    control->weapon_mode_568 = JFG_PLAYER_STATE_GRAB;
                    control->hang_frames_578 = (s8)(s32)frames_f;
                    control->aim_yaw_step_17C = (s16)(control->aim_yaw_11C - face_yaw);
                    frames_i = control->hang_frames_578;
                    control->hang_slide_vel_174 = dz / (f32)frames_i;
                    control->hang_offset_170 = dx / (f32)frames_i;
                    control->aim_yaw_step_17C = (s16)(control->aim_yaw_step_17C / frames_i);
                    control->ledge_yaw_182 = face_yaw;
                    control->ledge_pitch_17E = edge_pitch;
                    control->hang_y_178 = grab_pos.y;
                    control->hang_platform_16C = hit_platform;
                }
            }
        }
    }
}
