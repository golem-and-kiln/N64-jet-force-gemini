/* Hovership chase camera controller and character transformer pad initialization/fog helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b19.h"

void hovershipCamera(OpaquePtr cam_raw, s16 *ship_raw, f32 dt) {
    Wave5ModsSmallJfgHovershipCamObj *cam = cam_raw;
    Wave5ModsSmallJfgHovershipObj *ship = jfgHovershipFromS16(ship_raw);
    JfgHovershipPlayerCtrl *ctrl = ship->ctrl;
    f32 *dist_blend = jfgHovershipDistBlendArray();
    f32 *angle_blend = jfgHovershipAngleBlendArray();
    Wave5ModsSmallJfgHovershipCamObj *active_cam;
    Vec3f desired_pos;
    Vec3f look_offset;
    f32 blend_pos = 1.0f;
    f32 blend_rot = 1.0f;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_xz;
    f32 dist_sq;
    f32 yaw_blend;
    f32 delta_far;
    f32 abs_far;
    f32 delta_near;
    f32 abs_near;
    f32 chosen_delta;
    f32 target_dist;
    s16 yaw_diff;
    s16 target_yaw;
    s16 target_pitch;
    s32 player_idx;

    ctrl->state_10A = 0;
    camSetFOV(JFG_HOVERSHIP_FOV_DEG, 0);

    dx = cam->pos.x - ship->pos.x;
    dz = cam->pos.z - ship->pos.z;
    dist_xz = sqrtf((dx * dx) + (dz * dz));

    if ((dist_xz > JFG_HOVERSHIP_CAM_DIST_FAR) || (dist_xz < JFG_HOVERSHIP_CAM_DIST_NEAR)) {
        if (ctrl->smooth_cam != 0U) {
            blend_pos = 1.0f - Powerf(gMod053_hovershipcamera_data_46, (s32)dt);
        }
        player_idx = (s32)ctrl->player_id;
        dist_blend[player_idx] += (1.0f - dist_blend[player_idx]) * blend_pos;
    } else {
        if (ctrl->smooth_cam != 0U) {
            blend_pos = 1.0f - Powerf(gMod053_hovershipcamera_data_47, (s32)dt);
        }
        player_idx = (s32)ctrl->player_id;
        dist_blend[player_idx] += (0.0f - dist_blend[player_idx]) * blend_pos;
        if (dist_blend[player_idx] < gMod053_hovershipcamera_data_48) {
            dist_blend[player_idx] = 0.0f;
        }
    }

    yaw_diff = (s16)((Arctanf(dx, dz) - (s32)ship->rot.x) - JFG_HOVERSHIP_CAM_YAW_FLIP);
    if ((dist_xz > JFG_HOVERSHIP_CAM_DIST_FAR) &&
        ((yaw_diff >= JFG_HOVERSHIP_CAM_REAR_MIN) || (yaw_diff < JFG_HOVERSHIP_CAM_REAR_MAX))) {
        if (ctrl->smooth_cam != 0U) {
            blend_rot = 1.0f - Powerf(gMod053_hovershipcamera_data_49, (s32)dt);
        }
        player_idx = (s32)ctrl->player_id;
        angle_blend[player_idx] += (1.0f - angle_blend[player_idx]) * blend_rot;
        yaw_blend = angle_blend[(s32)ctrl->player_id];
    } else {
        if (ctrl->smooth_cam != 0U) {
            blend_rot = 1.0f - Powerf(gMod053_hovershipcamera_data_50, (s32)dt);
        }
        player_idx = (s32)ctrl->player_id;
        angle_blend[player_idx] += (0.0f - angle_blend[player_idx]) * blend_rot;
        yaw_blend = angle_blend[(s32)ctrl->player_id];
        if (yaw_blend < gMod053_hovershipcamera_data_51) {
            angle_blend[(s32)ctrl->player_id] = 0.0f;
            yaw_blend = angle_blend[(s32)ctrl->player_id];
        }
    }

    if (yaw_blend > 0.0f) {
        target_yaw = (s16)(JFG_HOVERSHIP_CAM_YAW_FLIP - (s32)ctrl->yaw);
        if (ctrl->smooth_cam != 0U) {
            blend_pos = 1.0f - Powerf(1.0f - (yaw_blend * JFG_HOVERSHIP_CAM_YAW_SMOOTH_W), (s32)dt);
        }
        ctrl->cam_yaw = dAngle(ctrl->cam_yaw, target_yaw, blend_pos);
    } else if (ctrl->smooth_cam != 0U) {
        ctrl->cam_yaw = (s16)(JFG_HOVERSHIP_CAM_YAW_FLIP - Arctanf(dx, dz));
    }

    delta_far = JFG_HOVERSHIP_CAM_TARGET_FAR - dist_xz;
    abs_far = (dist_xz > JFG_HOVERSHIP_CAM_TARGET_FAR) ? -delta_far : delta_far;
    delta_near = JFG_HOVERSHIP_CAM_TARGET_NEAR - dist_xz;
    abs_near = (dist_xz > JFG_HOVERSHIP_CAM_TARGET_NEAR) ? -delta_near : delta_near;
    chosen_delta = (abs_near < abs_far) ? delta_near : delta_far;

    player_idx = (s32)ctrl->player_id;
    target_dist = (dist_blend[player_idx] * chosen_delta) + dist_xz;

    desired_pos.x = (Sinf((u32)(s32)ctrl->cam_yaw) * target_dist) + ship->pos.x;
    desired_pos.y = ship->pos.y + JFG_HOVERSHIP_CAM_HEIGHT;
    desired_pos.z = ship->pos.z - (Cosf((s32)ctrl->cam_yaw) * target_dist);
    hovershipcamera_step_12(&ship->pos, &desired_pos.x, 0x42700000);

    if (ctrl->smooth_cam != 0U) {
        blend_pos = 1.0f - Powerf(JFG_HOVERSHIP_CAM_POS_SMOOTH, (s32)dt);
    }

    active_cam = jfgGetControlCamObj();
    cam->pos.x = ((desired_pos.x - active_cam->pos.x) * blend_pos) + active_cam->pos.x;
    cam->pos.y = ((desired_pos.y - active_cam->pos.y) * blend_pos) + active_cam->pos.y;
    cam->pos.z = ((desired_pos.z - active_cam->pos.z) * blend_pos) + active_cam->pos.z;
    cam->prev_pos.x = cam->pos.x;
    cam->prev_pos.y = cam->pos.y;
    cam->prev_pos.z = cam->pos.z;

    look_offset.x = 0.0f;
    look_offset.y = JFG_HOVERSHIP_CAM_LOOK_HEIGHT;
    look_offset.z = 0.0f;
    pointListRPYTransform(1, &ship->rot, &look_offset, &look_offset);

    dx = cam->pos.x - (look_offset.x + ship->pos.x);
    dy = cam->pos.y - (look_offset.y + ship->pos.y);
    dz = cam->pos.z - (look_offset.z + ship->pos.z);
    target_yaw = (s16)(JFG_HOVERSHIP_CAM_YAW_FLIP - Arctanf(dx, dz));
    target_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    if (ctrl->smooth_cam != 0U) {
        blend_rot = 1.0f - Powerf(JFG_HOVERSHIP_CAM_ROT_SMOOTH, (s32)dt);
    }
    cam->rot.x = dAngle(cam->rot.x, target_yaw, blend_rot);
    cam->rot.y = dAngle(cam->rot.y, target_pitch, blend_rot);
    cam->rot.z = dAngle(cam->rot.z, 0, blend_rot);

    dx = ship->pos.x - cam->pos.x;
    dz = ship->pos.z - cam->pos.z;
    dist_sq = (dx * dx) + (dz * dz);
    (void)sqrtf(dist_sq);
    if (dist_sq < JFG_HOVERSHIP_CAM_PUSH_DIST_SQ) {
        if (dist_sq != 0.0f) {
            f32 push_scale = (JFG_HOVERSHIP_CAM_PUSH_DIST / sqrtf(dist_sq)) - 1.0f;
            dx *= push_scale;
            dz *= push_scale;
        }
        objMoveXYZ(ship, dx, 0.0f, dz);
    }
}

void transformerinit_step_1(s32 state_raw, s32 duration_bits) {
    JfgTransformerState *state = jfgTransformerStateFromS32(state_raw);
    f32 duration_sec = jfgTransformerF32FromBits(duration_bits);
    s16 fog_max_near = 0;
    u8 fog_wave_speed = 0;

    jfgTransformerTrackGetFog(
        0,
        &state->fog_near,
        &state->fog_far,
        &fog_max_near,
        &state->fog_r,
        &state->fog_g,
        &state->fog_b,
        &fog_wave_speed
    );
    trackFadeFog(0, 0, 0, 0, JFG_TRANSFORMER_FOG_NEAR, JFG_TRANSFORMER_FOG_FAR, duration_sec);
}

void transformerinit_step_2(OpaquePtr state_raw, f32 duration_sec) {
    JfgTransformerState *state = state_raw;

    trackFadeFog(
        0,
        (s32)state->fog_r,
        (s32)state->fog_g,
        (s8)state->fog_b,
        (s32)state->fog_near,
        (s32)state->fog_far,
        duration_sec
    );
}

void transformerinit_step_3(OpaquePtr obj_raw, OpaquePtr state_raw, s32 delta_frames) {
    JfgTransformerObj *obj = obj_raw;
    JfgTransformerState *state = state_raw;
    JfgTransformerObj *beam_obj;

    if (state->spawn_pending != 0U) {
        JfgObjectSetup *beam_setup = jfgTransformerBeamSetup();

        beam_setup->pos_x = (s16)obj->pos.x;
        beam_setup->pos_y = (s16)(obj->pos.y + JFG_TRANSFORMER_BEAM_OFFSET_Y);
        beam_setup->pos_z = (s16)obj->pos.z;
        state->spawn_pending = 0U;
        state->beam_obj = jfgTransformerSpawnBeam(beam_setup);
    }

    beam_obj = state->beam_obj;
    if (beam_obj != NULL) {
        JfgTransformerBeamState *beam_state = beam_obj->state_ptr;

        if (obj->effect_active != 0) {
            beam_state->alpha = (s16)(beam_state->alpha + (delta_frames * 2));
            if (beam_state->alpha >= (JFG_TRANSFORMER_BEAM_ALPHA_MAX + 1)) {
                beam_state->alpha = JFG_TRANSFORMER_BEAM_ALPHA_MAX;
            }
        } else {
            beam_state->alpha = (s16)(beam_state->alpha - (delta_frames * 16));
            if (beam_state->alpha < 0) {
                beam_state->alpha = 0;
            }
        }
    }
}

s32 transformerinit_step_4(OpaquePtr ctrl_raw) {
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;

    switch (ctrl->char_slot) {
        case JFG_CHAR_SLOT_JUNO:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_3);
        case JFG_CHAR_SLOT_JUNO_JET:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_5);
        case JFG_CHAR_SLOT_VELA:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_7);
        case JFG_CHAR_SLOT_VELA_JET:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_9);
        default:
            return 0;
    }
}

s32 transformerinit_step_5(OpaquePtr ctrl_raw) {
    JfgHovershipPlayerCtrl *ctrl = ctrl_raw;

    switch (ctrl->char_slot) {
        case JFG_CHAR_SLOT_JUNO:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_4);
        case JFG_CHAR_SLOT_JUNO_JET:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_6);
        case JFG_CHAR_SLOT_VELA:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_8);
        case JFG_CHAR_SLOT_VELA_JET:
            return jfgTransformerTableAddr(&gMod129_transformerinit_data_10);
        default:
            return 0;
    }
}

void transformerInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgTransformerObj *obj = obj_raw;
    JfgTransformerSetup *setup = setup_raw;
    JfgTransformerState *state = obj->state_ptr;
    f32 radius = (f32)setup->radius;
    u8 target_char;

    state->radius_sq = radius * radius;
    state->min_y = obj->pos.y + (f32)setup->min_y_offset;
    state->max_y = obj->pos.y + (f32)setup->max_y_offset;
    state->phase = 0U;

    target_char = setup->flags_0D & 0x0FU;
    state->target_char = target_char;
    state->next_phase = 0U;
    state->timer = 0U;
    state->beam_obj = NULL;
    state->spawn_pending = 1U;
    obj->model_lod_idx = jfgTransformerGetModelLod(target_char);

    jfgTransformerInitHitBox(obj);
}
