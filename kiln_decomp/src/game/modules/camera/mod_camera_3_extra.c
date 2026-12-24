/* Tail interpolation, fog/FOV blending, look-at aiming, and servo audio update for menuCamControl. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b21.h"

void menuCamControlStepTail(OpaquePtr obj_raw, s32 delta_frames, JfgMenuCamControlState *st) {
    Wave5ModsSmallJfgMenuCamObj *cam_obj = obj_raw;
    Wave5ModsSmallJfgMenuCamState *cam_state = jfgMenuCamGetState(st);
    const JfgMenuCamDef *cam_def = jfgMenuCamGetDef(st);
    const JfgCamLevelHeader *level = jfgMenuCamGetLevel(st);
    s32 step = jfgMenuCamGetStep(st);
    Wave5ModsSmallJfgMenuCamObj *active_cam;
    JfgMenuCharObj *char_obj;
    const JfgMenuCharDef *char_def;
    Wave5ModsSmallJfgMenuCamObj *look_target;
    f32 cam_dist;
    f32 base_x_off;
    f32 base_y_off;
    f32 base_z_off;
    f32 char_yaw;
    f32 char_x_off;
    f32 char_y_off;
    f32 char_z_off;
    f32 cur_fov;
    f32 target_fov;
    s32 target_fog_near;
    s32 target_fog_far;
    s32 target_fog_r;
    s32 target_fog_g;
    s32 target_fog_b;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 look_yaw;
    s16 look_pitch;
    s16 obj_yaw;
    s16 obj_pitch;
    s16 blend_yaw;
    s16 blend_pitch;
    s32 cur_yaw;
    s32 target_yaw;
    s32 yaw_diff;
    s32 abs_diff;
    s32 i;

    if ((step == JFG_CAM_STEP_TAIL_BLEND_OUT) && (delta_frames > 0)) {
        s32 rem = delta_frames & 3;

        for (i = 0; i < rem; i++) {
            cam_state->cam_blend += (0.0f - cam_state->cam_blend) * gMod135_menucamfacingtvcleanup_data_8;
        }
        for (; i < delta_frames; i++) {
            cam_state->cam_blend += (0.0f - cam_state->cam_blend) * gMod135_menucamfacingtvcleanup_data_9;
        }
    }

    if (((cam_state->flags & JFG_CAM_FLAG_SELECTED) != 0) && (delta_frames > 0)) {
        for (i = 0; i < delta_frames; i++) {
            cam_state->char_blend += (1.0f - cam_state->char_blend) * gMod135_menucamfacingtvcleanup_data_10;
        }
    }

    camSetNo(0);
    active_cam = jfgCamGetActiveObj();

    if (cam_state->idle_timer > 0) {
        cam_state->idle_timer = (s8)((s32)cam_state->idle_timer - delta_frames);
        for (i = 0; i < delta_frames; i++) {
            cam_state->fov_blend += (0.0f - cam_state->fov_blend) * gMod135_menucamfacingtvcleanup_data_11;
        }
    } else if (delta_frames > 0) {
        s32 rem = delta_frames & 3;

        for (i = 0; i < rem; i++) {
            cam_state->fov_blend += (1.0f - cam_state->fov_blend) * gMod135_menucamfacingtvcleanup_data_12;
        }
        for (; i < delta_frames; i++) {
            cam_state->fov_blend += (1.0f - cam_state->fov_blend) * gMod135_menucamfacingtvcleanup_data_13;
        }
    }

    cam_dist = (f32)cam_def->dist_min +
               ((f32)((s32)cam_def->dist_max - (s32)cam_def->dist_min) * cam_state->fov_blend);
    base_x_off = Sinf((u32)(s32)cam_state->cur_yaw) * cam_dist;
    base_y_off = (f32)cam_def->height_min +
                 ((f32)((s32)cam_def->height_max - (s32)cam_def->height_min) * cam_state->fov_blend);
    base_z_off = Cosf((s32)cam_state->cur_yaw) * cam_dist;

    char_obj = cam_state->char_objs[cam_state->active_char_idx];
    char_def = char_obj->def;
    char_yaw = (f32)cam_state->cur_yaw + ((1.0f - cam_state->char_blend) * (f32)char_def->cam_yaw_off);
    char_x_off = Sinf((u32)(s32)char_yaw) * (f32)cam_def->char_radius;
    char_y_off = (f32)cam_def->char_height;
    char_z_off = Cosf((s32)char_yaw) * (f32)cam_def->char_radius;

    active_cam->pos.x = (cam_state->cam_blend * (char_x_off - base_x_off)) + base_x_off + cam_obj->pos.x;
    active_cam->pos.y = (cam_state->cam_blend * (char_y_off - base_y_off)) + base_y_off + cam_obj->pos.y;
    active_cam->pos.z = (cam_state->cam_blend * (char_z_off - base_z_off)) + base_z_off + cam_obj->pos.z;

    cur_fov = camGetFOV();
    if ((cam_state->flags & JFG_CAM_FLAG_FOCUSED) != 0) {
        target_fog_r = (s32)cam_def->fog_r << 20;
        target_fog_g = (s32)cam_def->fog_g << 20;
        target_fog_b = (s32)cam_def->fog_b << 20;
        target_fog_near = (s32)cam_def->fog_near << 20;
        target_fog_far = (s32)cam_def->fog_far << 20;
        target_fov = JFG_CAM_FOCUSED_FOV;
    } else {
        target_fog_r = (s32)level->fog_r << 20;
        target_fog_g = (s32)level->fog_g << 20;
        target_fog_b = (s32)level->fog_b << 20;
        target_fog_near = (s32)level->fog_near << 20;
        target_fog_far = (s32)level->fog_far << 20;
        target_fov = (f32)level->fov;
    }

    for (i = 0; i < delta_frames; i++) {
        cam_state->fog_near_fp20 += (target_fog_near - cam_state->fog_near_fp20) >> 5;
        cam_state->fog_far_fp20 += (target_fog_far - cam_state->fog_far_fp20) >> 5;
        cam_state->fog_r_fp20 += (target_fog_r - cam_state->fog_r_fp20) >> 5;
        cam_state->fog_g_fp20 += (target_fog_g - cam_state->fog_g_fp20) >> 5;
        cam_state->fog_b_fp20 += (target_fog_b - cam_state->fog_b_fp20) >> 5;
        cur_fov += (target_fov - cur_fov) * JFG_CAM_FOV_LERP_RATE;
    }

    trackSetFog(
        0,
        (s16)(cam_state->fog_near_fp20 >> 20),
        (s16)(cam_state->fog_far_fp20 >> 20),
        cam_state->fog_depth,
        (u8)(cam_state->fog_r_fp20 >> 20),
        (u8)(cam_state->fog_g_fp20 >> 20),
        (u8)(cam_state->fog_b_fp20 >> 20),
        cam_state->fog_flags
    );
    camSetFOV(cur_fov, 1);

    look_target = (char_obj->state != NULL) ? char_obj->state->look_target_obj : NULL;
    if (look_target == NULL) {
        OpaquePtr fallback_raw = char_obj;
        look_target = fallback_raw;
    }

    dx = look_target->pos.x - active_cam->pos.x;
    dy = look_target->pos.y - active_cam->pos.y;
    dz = look_target->pos.z - active_cam->pos.z;
    look_yaw = (s16)((s32)char_def->look_yaw_off - Arctanf(dx, dz));
    look_pitch = (s16)((s32)char_def->look_pitch_off - Arctanf(dy, sqrtf((dx * dx) + (dy * dy) + (dz * dz))));

    dx = cam_obj->pos.x - active_cam->pos.x;
    dy = (cam_obj->pos.y + (f32)cam_def->focus_y_off) - active_cam->pos.y;
    dz = cam_obj->pos.z - active_cam->pos.z;
    obj_yaw = (s16)(-Arctanf(dx, dz));
    obj_pitch = (s16)(-Arctanf(dy, sqrtf((dx * dx) + (dy * dy) + (dz * dz))));

    blend_yaw = dAngle(obj_yaw, look_yaw, cam_state->cam_blend);
    blend_pitch = dAngle(obj_pitch, look_pitch, cam_state->cam_blend);
    active_cam->rot_x = dAngle(blend_yaw, obj_yaw, cam_state->char_blend);
    active_cam->rot_y = blend_pitch;

    cur_yaw = (s32)cam_state->cur_yaw;
    target_yaw = (s32)cam_state->target_yaw;
    if ((cam_state->flags & JFG_CAM_FLAG_YAW_DIR) != 0) {
        if (cur_yaw < target_yaw) {
            target_yaw -= JFG_CAM_YAW_FULL_TURN;
        }
    } else if (target_yaw < cur_yaw) {
        target_yaw += JFG_CAM_YAW_FULL_TURN;
    }

    for (i = 0; i < delta_frames; i++) {
        cur_yaw += (target_yaw - cur_yaw) >> 5;
    }

    cam_state->cur_yaw = (s16)cur_yaw;
    yaw_diff = target_yaw - cur_yaw;
    abs_diff = (yaw_diff < 0) ? -yaw_diff : yaw_diff;

    if (abs_diff < JFG_CAM_YAW_THRESHOLD) {
        if (cam_state->pan_snd_active != 0U) {
            if (cam_state->pan_snd_handle != 0) {
                jfgCamAmSndStop(cam_state->pan_snd_handle);
            }
            amSndPlay(JFG_CAM_SND_SERVO_STOP, NULL);
            cam_state->pan_snd_active = 0U;
        }
    } else {
        cam_state->pan_snd_active = 1U;
        if (cam_state->pan_snd_handle == 0) {
            amSndPlay(JFG_CAM_SND_SERVO_LOOP, &cam_state->pan_snd_handle);
        }
        if (cam_state->pan_snd_handle != 0) {
            f32 pitch = (f32)abs_diff / gMod135_menucamfacingtvcleanup_data_14;

            if (pitch > 1.0f) {
                pitch = 1.0f;
            }
            amSndSetPitchDirect(
                cam_state->pan_snd_handle,
                jfgCamF32ToBits(pitch + JFG_CAM_SERVO_PITCH_BASE)
            );
        }
    }

    jfgMenuCamMarkDone(st);
}
