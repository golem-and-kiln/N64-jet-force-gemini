/* Hovership physics, damage feedback, thruster emitters, skeletal aiming pose, and camera collision helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b19.h"

void hovershipcamera_step_5(s16 *ship_raw, OpaquePtr ctrl_raw, f32 dt) {
    Wave5ModsSmallJfgHovershipObj *ship = jfgHovershipFromS16(ship_raw);
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;
    s32 dt_frames = (s32)dt;
    f32 throttle;
    f32 brake_factor;
    f32 vel_x;
    f32 vel_z;
    f32 inv_dt;
    f32 actual_vx;
    f32 actual_vz;
    s32 ground_hit_flags;
    Vec3s local_angles;
    Vec3f local_vel;
    s16 yaw;

    ship->vel_y -= (1.0f - ctrl->gravity_damp) * (controlchr_gravity * dt);
    if (ship->vel_y > JFG_HOVERSHIP_RISE_CAP) {
        f32 blend = 1.0f - Powerf(gMod053_hovershipcamera_data_30, dt_frames);
        ship->vel_y += (JFG_HOVERSHIP_RISE_CAP - ship->vel_y) * blend;
    }

    throttle = ctrl->throttle;
    if (throttle < 0.0f) {
        f32 brake = -throttle - gMod053_hovershipcamera_data_31;
        if (brake < 0.0f) {
            brake = 0.0f;
        }
        if (gMod053_hovershipcamera_data_32 < brake) {
            brake = gMod053_hovershipcamera_data_32;
        }
        brake_factor = brake * JFG_HOVERSHIP_BRAKE_SCALE;
    } else {
        brake_factor = 0.0f;
    }

    ctrl->vel_side = 0.0f;
    ctrl->vel_fwd += controlchr_gravity * (throttle / (JFG_HOVERSHIP_THROTTLE_DIV_BASE - brake_factor)) * dt;
    ship->rot.x = ctrl->hover_pitch;

    yaw = ctrl->yaw;
    ship->vel_x = Sinf(0U) * ctrl->vel_fwd;
    ship->vel_z = Cosf((s32)yaw) * ctrl->vel_fwd;

    yaw = ctrl->yaw;
    vel_x = ship->vel_x + (ctrl->strafe_vel * Cosf((s32)yaw));
    ship->vel_x = vel_x;
    vel_z = ship->vel_z - (ctrl->strafe_vel * Sinf((u32)(s32)yaw));
    ship->vel_z = vel_z;

    if (ctrl->knockback_timer != 0) {
        vel_x += ctrl->knockback_vel_x;
        vel_z += ctrl->knockback_vel_z;
    }

    if (disablejoy == 1) {
        f32 damp = gMod053_hovershipcamera_data_33;

        vel_x *= damp;
        vel_z *= damp;
        if ((ctrl->vel_fwd < -JFG_HOVERSHIP_DISABLEJOY_THRESH) ||
            (ctrl->vel_fwd > JFG_HOVERSHIP_DISABLEJOY_THRESH)) {
            ctrl->vel_fwd *= damp;
        } else {
            ctrl->vel_fwd = 0.0f;
        }
        if ((ctrl->vel_side < -JFG_HOVERSHIP_DISABLEJOY_THRESH) ||
            (ctrl->vel_side > JFG_HOVERSHIP_DISABLEJOY_THRESH)) {
            ctrl->vel_side *= damp;
        } else {
            ctrl->vel_side = 0.0f;
        }
    }

    objMoveXYZ(ship, (vel_x * dt) + ctrl->platform_dx, ship->vel_y * dt, (vel_z * dt) + ctrl->platform_dz);
    inv_dt = 1.0f / dt;
    actual_vx = (ship->pos.x - ctrl->prev_pos.x) * inv_dt;
    actual_vz = (ship->pos.z - ctrl->prev_pos.z) * inv_dt;
    ground_hit_flags = controlGroundHits(ship, ctrl, dt);
    ship->vel_y = (ship->pos.y - ctrl->prev_pos.y) * inv_dt;

    local_angles.x = (s16)(-ctrl->yaw);
    local_angles.y = (s16)(-ship->rot.y);
    local_angles.z = (s16)(-ship->rot.z);
    local_vel.x = actual_vx;
    local_vel.y = 0.0f;
    local_vel.z = actual_vz;
    mathOneFloatYPR(&local_angles.x, &local_vel);

    if (ctrl->knockback_timer != 0) {
        ctrl->knockback_timer = (s8)(ctrl->knockback_timer - dt_frames);
        if (ctrl->knockback_timer < 0) {
            ctrl->knockback_timer = 0;
        }
    } else {
        f32 diff_z = ctrl->vel_fwd - local_vel.z;
        f32 diff_x;

        if (diff_z > JFG_HOVERSHIP_VEL_MATCH_LIMIT) {
            ctrl->vel_fwd -= diff_z - JFG_HOVERSHIP_VEL_MATCH_LIMIT;
        }
        if (diff_z < -JFG_HOVERSHIP_VEL_MATCH_LIMIT) {
            ctrl->vel_fwd -= diff_z + JFG_HOVERSHIP_VEL_MATCH_LIMIT;
        }

        diff_x = ctrl->vel_side - local_vel.x;
        if (diff_x > JFG_HOVERSHIP_VEL_MATCH_LIMIT) {
            ctrl->vel_side -= diff_x - JFG_HOVERSHIP_VEL_MATCH_LIMIT;
        }
        if (diff_x < -JFG_HOVERSHIP_VEL_MATCH_LIMIT) {
            ctrl->vel_side -= diff_x + JFG_HOVERSHIP_VEL_MATCH_LIMIT;
        }
    }

    if ((ground_hit_flags & 3) != 0) {
        f32 blend = 1.0f - Powerf(gMod053_hovershipcamera_data_34, dt_frames);
        f32 vel_limit;

        ctrl->vel_limit += (JFG_HOVERSHIP_GROUND_VEL_LIMIT - ctrl->vel_limit) * blend;
        vel_limit = ctrl->vel_limit;
        if (ctrl->vel_fwd < -vel_limit) {
            ctrl->vel_fwd = -vel_limit;
        }
        if (vel_limit < ctrl->vel_fwd) {
            ctrl->vel_fwd = vel_limit;
        }
        if (ctrl->vel_side < -vel_limit) {
            ctrl->vel_side = -vel_limit;
        }
        if (vel_limit < ctrl->vel_side) {
            ctrl->vel_side = vel_limit;
        }

        if (((multiPlayerGame == 0U) && (racingInGame == 0U)) ||
            (sprintAIPlayer(ctrl->player_id) == 0)) {
            if ((ctrl->vel_fwd < -JFG_HOVERSHIP_RUMBLE_THRESH) ||
                (ctrl->vel_fwd > JFG_HOVERSHIP_RUMBLE_THRESH)) {
                rumbleMax(
                    (s32)ctrl->player_id,
                    JFG_HOVERSHIP_RUMBLE_DURATION,
                    JFG_HOVERSHIP_RUMBLE_INTENSITY
                );
            }
        }
    } else {
        f32 blend = 1.0f - Powerf(JFG_HOVERSHIP_AIR_DAMP, dt_frames);
        ctrl->vel_limit += (JFG_HOVERSHIP_AIR_VEL_LIMIT - ctrl->vel_limit) * blend;
    }
}

void hovershipcamera_step_6(s16 *ship_raw, OpaquePtr ctrl_raw, s32 delta_frames) {
    Wave5ModsSmallJfgHovershipObj *ship = jfgHovershipFromS16(ship_raw);
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;
    JfgHovershipMesh *mesh = ship->mesh_ptr;
    s16 part_remaining = mesh->part_count_32;
    JfgHovershipPart *part = mesh->parts_40;
    s32 hit_triggered = 0;
    u8 hit_timer;
    u8 masked_timer;

    while (part_remaining != 0) {
        part_remaining--;
        if ((part->flags_0A & JFG_HOVERSHIP_PART_HIT_FLAG) != 0U) {
            hit_triggered = 1;
        }
        part++;
    }

    hit_timer = ctrl->hit_flash_timer;
    masked_timer = hit_timer & 0x7FU;
    if (hit_timer == JFG_HOVERSHIP_HIT_TRIGGER) {
        ctrl->hit_flash_timer = JFG_HOVERSHIP_HIT_COOLDOWN;
        hit_triggered = 1;
        ship->mesh_ptr->alpha_06 = (s16)(ship->mesh_ptr->alpha_06 - JFG_HOVERSHIP_DAMAGE_ALPHA_STEP);
    } else {
        ctrl->hit_flash_timer = masked_timer;
        if (delta_frames < (s32)masked_timer) {
            ctrl->hit_flash_timer = (u8)((s32)masked_timer - delta_frames);
        } else {
            ctrl->hit_flash_timer = 0U;
        }
    }

    if (hit_triggered != 0) {
        charSpeak(ship_raw, JFG_HOVERSHIP_DAMAGE_SPEAK_ID);
        ctrl->damage_flash_timer = JFG_HOVERSHIP_DAMAGE_FLASH_TICKS;
    } else {
        ctrl->damage_flash_timer = (s8)(ctrl->damage_flash_timer - delta_frames);
        if (ctrl->damage_flash_timer < 0) {
            ctrl->damage_flash_timer = 0;
        }
    }

    if (ctrl->damage_flash_timer != 0) {
        frontFlashScreen(0, (s32)ctrl->player_id, JFG_HOVERSHIP_DAMAGE_FLASH_RGBA);
    }
}

void hovershipcamera_step_7(s16 *ship_raw, OpaquePtr ctrl_raw, s32 delta_frames) {
    Wave5ModsSmallJfgHovershipObj *ship = jfgHovershipFromS16(ship_raw);
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;
    JfgHovershipEmitter *emitter = ship->emitter_58;
    u8 *flags_ptr = emitter->flags_84;

    emitter->active_75 = 0;
    if (flags_ptr != NULL) {
        *flags_ptr &= (u8)~JFG_HOVERSHIP_THRUST_FLAG_FAST;
    }

    if (ctrl->thruster_power > 0.0f) {
        ship->emitter_58->level_80 = ctrl->thruster_level;
        ship->emitter_58->active_75 = 1;
        if ((flags_ptr != NULL) &&
            ((ctrl->vel_fwd < gMod053_hovershipcamera_data_35) ||
             (gMod053_hovershipcamera_data_36 < ctrl->vel_fwd))) {
            *flags_ptr |= JFG_HOVERSHIP_THRUST_FLAG_FAST;
        }
    }

    wakeUpdateRipple(ship_raw, delta_frames);
}

void hovershipcamera_step_8(s16 *ship_raw, OpaquePtr ctrl_raw, s32 delta_frames) {
    Wave5ModsSmallJfgHovershipObj *ship = jfgHovershipFromS16(ship_raw);
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;
    s16 aim_pitch_diff = (s16)(ctrl->aim_pitch - ship->rot.y);
    s16 aim_yaw_diff = (s16)(ctrl->aim_yaw - ship->rot.x);
    s16 torso_pitch = 0;
    s16 torso_yaw = 0;
    f32 torso_pitch_f;
    f32 torso_yaw_f;
    s16 step_idx;

    if (aim_pitch_diff < JFG_HOVERSHIP_AIM_PITCH_MIN) {
        aim_pitch_diff = JFG_HOVERSHIP_AIM_PITCH_MIN;
    } else if (aim_pitch_diff > JFG_HOVERSHIP_AIM_PITCH_MAX) {
        aim_pitch_diff = JFG_HOVERSHIP_AIM_PITCH_MAX;
    }

    if (aim_yaw_diff < -JFG_HOVERSHIP_AIM_YAW_LIMIT) {
        aim_yaw_diff = -JFG_HOVERSHIP_AIM_YAW_LIMIT;
    } else if (aim_yaw_diff > JFG_HOVERSHIP_AIM_YAW_LIMIT) {
        aim_yaw_diff = JFG_HOVERSHIP_AIM_YAW_LIMIT;
    }

    for (step_idx = 0; step_idx < delta_frames; step_idx++) {
        ctrl->smooth_aim_pitch = (s16)(ctrl->smooth_aim_pitch + ((aim_pitch_diff - ctrl->smooth_aim_pitch) >> 2));
        ctrl->smooth_aim_yaw = (s16)(ctrl->smooth_aim_yaw + ((aim_yaw_diff - ctrl->smooth_aim_yaw) >> 2));
    }

    if (ctrl->torso_aim_timer > 0) {
        torso_pitch = ctrl->torso_target_pitch;
        torso_yaw = ctrl->torso_target_yaw;
        ctrl->torso_aim_timer = (s8)(ctrl->torso_aim_timer - delta_frames);
    }

    torso_pitch_f = (f32)torso_pitch;
    if (torso_pitch_f < gMod053_hovershipcamera_data_37) {
        torso_pitch = -JFG_HOVERSHIP_TORSO_PITCH_LIMIT;
        torso_pitch_f = (f32)(-JFG_HOVERSHIP_TORSO_PITCH_LIMIT);
    }
    if (gMod053_hovershipcamera_data_38 < torso_pitch_f) {
        torso_pitch = JFG_HOVERSHIP_TORSO_PITCH_LIMIT;
    }

    torso_yaw_f = (f32)torso_yaw;
    if (torso_yaw_f < gMod053_hovershipcamera_data_39) {
        torso_yaw = -JFG_HOVERSHIP_TORSO_YAW_LIMIT;
        torso_yaw_f = (f32)(-JFG_HOVERSHIP_TORSO_YAW_LIMIT);
    }
    if (gMod053_hovershipcamera_data_40 < torso_yaw_f) {
        torso_yaw = JFG_HOVERSHIP_TORSO_YAW_LIMIT;
    }

    for (step_idx = 0; step_idx < delta_frames; step_idx++) {
        ctrl->smooth_torso_pitch = (s16)(ctrl->smooth_torso_pitch + ((torso_pitch - ctrl->smooth_torso_pitch) >> 4));
        ctrl->smooth_torso_yaw = (s16)(ctrl->smooth_torso_yaw + ((torso_yaw - ctrl->smooth_torso_yaw) >> 4));
    }

    if (ctrl->pose_write_enabled != 0) {
        s16 head_pitch = ctrl->smooth_aim_pitch;
        s8 bob_phase = ctrl->bob_phase;
        s16 *pose_cmds;

        if (bob_phase != 0) {
            s16 bob_angle = (s16)((u32)(u8)bob_phase << 12);
            s32 sin_val = mathSin((u32)(s32)bob_angle);
            head_pitch = (s16)(head_pitch + (((s32)ctrl->bob_amp * sin_val) >> 8));
        }

        pose_cmds = gMod053_hovershipcamera_bss_1;
        pose_cmds[0] = JFG_POSE_CMD_TORSO_PITCH;
        pose_cmds[1] = ctrl->smooth_torso_pitch;
        pose_cmds[2] = JFG_POSE_CMD_TORSO_YAW;
        pose_cmds[3] = ctrl->smooth_torso_yaw;
        pose_cmds[4] = JFG_POSE_CMD_HEAD_PITCH;
        pose_cmds[5] = head_pitch;
        pose_cmds[6] = JFG_POSE_CMD_HEAD_YAW;
        pose_cmds[7] = torso_yaw;
        pose_cmds[8] = JFG_POSE_CMD_NECK_PITCH;
        pose_cmds[9] = head_pitch;
        pose_cmds[10] = JFG_POSE_CMD_NECK_YAW;
        pose_cmds[11] = torso_yaw;
        gMod053_hovershipcamera_bss_1 = &pose_cmds[12];
    }
}

void hovershipcamera_step_9(s32 unused_id, OpaquePtr unused_obj, OpaquePtr unused_ctx, s8 unused_flag) {
    (void)unused_id;
    (void)unused_obj;
    (void)unused_ctx;
    (void)unused_flag;
}

void hovershipcamera_step_10(s16 *ship_raw, OpaquePtr ctrl_raw, f32 unused_f, f32 dt) {
    Wave5ModsSmallJfgHovershipObj *ship = jfgHovershipFromS16(ship_raw);
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;
    f32 blend;

    (void)unused_f;
    blend = 1.0f - Powerf(gMod053_hovershipcamera_data_41, (s32)dt);

    switch (ship->anim_id) {
        case 0:
            objAnimDframe(ship, JFG_HOVERSHIP_ANIM_IDLE_RATE, dt);
            if ((ctrl->vel_fwd < gMod053_hovershipcamera_data_42) ||
                (gMod053_hovershipcamera_data_43 < ctrl->vel_fwd)) {
                objAnimSetMove(ship, 1, ship->anim_phase);
            }
            ctrl->anim_blend += (0.0f - ctrl->anim_blend) * blend;
            break;

        case 1:
            objAnimDframe(ship, JFG_HOVERSHIP_ANIM_MOVE_RATE, dt);
            if ((gMod053_hovershipcamera_data_44 < ctrl->vel_fwd) &&
                (ctrl->vel_fwd < gMod053_hovershipcamera_data_45)) {
                objAnimSetMove(ship, 0, ship->anim_phase);
            }
            if (ctrl->boost_timer >= JFG_HOVERSHIP_BOOST_MIN_TICKS) {
                ctrl->anim_blend += (2.0f - ctrl->anim_blend) * blend;
            } else {
                ctrl->anim_blend += (1.0f - ctrl->anim_blend) * blend;
            }
            break;

        default:
            break;
    }
}

void hovershipcamera_step_11(s16 *ship_raw, OpaquePtr ctrl_raw, s32 delta_frames) {
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;

    (void)ship_raw;
    (void)delta_frames;
    ctrl->weapon_fire_delay = 0;
}

s32 hovershipcamera_step_12(OpaquePtr start_pos_raw, f32 *target_pos_raw, s32 unused_arg) {
    const Vec3f *start_pos = start_pos_raw;
    Vec3f *target_pos = jfgHovershipVec3fFromF32(target_pos_raw);
    Vec3f ray_start = *start_pos;
    f32 orig_target_y = target_pos->y;
    BytePtr heights_raw = NULL;
    s32 pass_state = 1;
    s32 done = 0;
    s32 hit_count;
    s32 ret_val = 0;
    s32 idx;

    (void)unused_arg;

    do {
        JfgHovershipTrackHit hit = {0};

        if (trackNearestIntersection(0, &ray_start, target_pos, &hit, 0, 0) == 0) {
            done = 1;
        } else if ((pass_state != 2) && (hit.hit_obj != NULL) &&
                   ((pass_state = 2, hit.hit_obj->obj_type == JFG_HOVERSHIP_PASSTHROUGH_A) ||
                    (hit.hit_obj->obj_type == JFG_HOVERSHIP_PASSTHROUGH_B))) {
            ray_start = hit.hit_pos;
            target_pos->y = hit.hit_pos.y;
        } else {
            pass_state = 3;
            *target_pos = hit.hit_pos;
            done = 1;
        }
    } while (done == 0);

    hit_count = trackGetHeights(target_pos->x, target_pos->z, JFG_HOVERSHIP_TRACK_EXCLUDE, &heights_raw);
    if (hit_count != 0) {
        f32 *const *heights = jfgHovershipHeightPtrsFromBytePtr(heights_raw);

        for (idx = hit_count - 1; idx >= 0; idx--) {
            f32 floor_y = *heights[idx];
            f32 cur_y = target_pos->y;

            if ((floor_y < cur_y) && (cur_y < (floor_y + 1.0f))) {
                target_pos->y = floor_y;
            }
        }
    }

    hit_count = trackGetHeights(target_pos->x, target_pos->z, JFG_HOVERSHIP_TRACK_EXCLUDE, &heights_raw);
    ret_val = hit_count;
    if (hit_count != 0) {
        f32 *const *heights = jfgHovershipHeightPtrsFromBytePtr(heights_raw);

        for (idx = hit_count - 1; idx >= 0; idx--) {
            f32 ceil_y = *heights[idx];
            f32 cur_y = target_pos->y;

            if (((ceil_y - 1.0f) < cur_y) && (cur_y < ceil_y)) {
                target_pos->y = ceil_y;
            }
            ret_val = idx;
        }
    }

    if (pass_state == 1) {
        ret_val = trackGetHeights(target_pos->x, target_pos->z, JFG_HOVERSHIP_TRACK_EXCLUDE, &heights_raw);
        if (target_pos->y < orig_target_y) {
            target_pos->y = orig_target_y;
        }
    }

    return ret_val;
}
