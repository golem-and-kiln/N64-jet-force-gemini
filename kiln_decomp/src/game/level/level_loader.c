/* Player camera tracking, lobby camera targeting, and floor/ceiling cylinder height clamping. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b06.h"

void level_helper_1(s32 unused_a, OpaquePtr control_raw, s32 unused_b) {
    JfgPlayerControl *control = control_raw;
    JfgLevelActorObj *target_obj = control->cam_target_obj;

    (void)unused_a;
    (void)unused_b;

    if (target_obj != NULL) {
        const JfgCamTargetSubData *sub_data = target_obj->cam_sub_data;
        JfgCameraObj *cam = jfgGetControlCam();

        cam->pos.x = target_obj->pos.x;
        cam->pos.y = target_obj->pos.y;
        cam->pos.z = target_obj->pos.z;
        cam->rot_z = sub_data->rot_z;
        cam->rot_y = sub_data->rot_y;
        cam->rot_x = (s16)(-sub_data->rot_x);
        camSetWaterLine(camGetNo(), 0);
    }
}

void level_helper_2(s16 *obj_raw_s16, OpaquePtr control_raw, f32 dt_f) {
    OpaquePtr obj_opaque = obj_raw_s16;
    JfgLevelActorObj *obj = obj_opaque;
    JfgPlayerControl *control = control_raw;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    const Wave3aCamLvlJfgCharWeaponState *char_state = char_raw;
    JfgCamAimBlendState *aim_blend = jfgGetCamAimBlendState(control->player_id & 3);
    const JfgCamAimPreset *presets = jfgGetCamAimPresets();
    const JfgCamAimPreset *target_preset;
    JfgCamAimPreset blended_preset;
    JfgCamPtrObj *cam_ptr;
    JfgCameraObj *cam;
    s32 dt_ticks;
    f32 zoom;
    Vec3s aim_angles;
    Vec3f ray_origin = {0.0f, 0.0f, 0.0f};
    Vec3f ray_dir = {0.0f, 0.0f, 0.0f};
    Vec3f ray_end;
    JfgTrackHitResult hit_res = {0};
    f32 rot_lerp;
    f32 pos_lerp;
    s32 i;

    control->state_10A = 0;
    level_helper_10(control->char_slot, 1.0f);

    dt_ticks = (s32)dt_f;
    zoom = aim_blend->zoom_factor;
    aim_blend->blend_vel = 0.0f;
    aim_blend->zoom_factor = zoom + ((1.0f - zoom) * (1.0f - Powerf(gEngineDataVar_679, dt_ticks)));
    zoom = aim_blend->zoom_factor;

    target_preset = (control->weapon_mode_568 == 5U) ? &presets[2] : &presets[1];
    for (i = 0; i < JFG_CAM_AIM_PRESET_FLOATS; i++) {
        blended_preset.vals[i] = presets[0].vals[i] + ((target_preset->vals[i] - presets[0].vals[i]) * zoom);
    }

    cam_ptr = camGetPtr();
    cam_ptr->fov = (zoom * JFG_CAM_FOV_ZOOM_SCALE) + JFG_CAM_FOV_BASE;

    if (((control->char_slot & 3) == 2) && (char_state->weapon_id == JFG_WEAPON_SNIPER_OR_PISTOL)) {
        s16 neg_pitch = (s16)(-obj->rot_y - control->cam_pitch_1E2);

        aim_angles.x = obj->rot_x;
        aim_angles.y = (s16)(-neg_pitch);
        aim_angles.z = 0;

        ray_dir.x = 0.0f;
        ray_dir.y = 6.0f;
        ray_dir.z = 16.0f;
        /* TODO: binary passes (1, &aim_angles.x, &ray_dir, &ray_dir); game_api.h types pointListRPY(s32, s16 *). */
        pointListRPY(1, &aim_angles.x);

        ray_origin = control->turret_cam_pos;
    } else {
        aim_angles.x = obj->rot_x;
        aim_angles.z = 0;
        aim_angles.y = (s16)(-obj->rot_y);

        if (char_state->weapon_id != JFG_WEAPON_SNIPER_OR_PISTOL) {
            aim_angles.y = (s16)(aim_angles.y - ((s32)(control->cam_pitch_1E2 * 0x120) >> 8));
        } else {
            aim_angles.y = (s16)(aim_angles.y - control->cam_pitch_1E2);
        }

        ray_dir.x = 0.0f;
        ray_dir.y = 0.0f;
        ray_dir.z = blended_preset.vals[3];
        aim_angles.y = (s16)(-aim_angles.y);

        /* TODO: binary passes (1, &aim_angles.x, &ray_dir, &ray_dir); game_api.h types pointListRPY(s32, s16 *). */
        pointListRPY(1, &aim_angles.x);
        /* TODO: binary passes (1, obj_raw_s16, &blended_preset.vals[0], &ray_origin); game_api.h types pointListRPY(s32, s16 *). */
        pointListRPY(1, obj_raw_s16);

        ray_origin.x += obj->pos.x;
        ray_origin.y += obj->pos.y;
        ray_origin.z += obj->pos.z;
    }

    ray_end.x = ray_origin.x + ray_dir.x;
    ray_end.y = ray_origin.y + ray_dir.y;
    ray_end.z = ray_origin.z + ray_dir.z;

    if (trackNearestIntersection(jfgOpaqueToS32Addr(obj_opaque), &ray_origin, &ray_end, &hit_res, 0x2000, 0) != 0) {
        f32 dx = ray_origin.x - hit_res.hit_pos.x;
        f32 dy = ray_origin.y - hit_res.hit_pos.y;
        f32 dz = ray_origin.z - hit_res.hit_pos.z;

        if (((dx * dx) + (dy * dy) + (dz * dz)) > JFG_CAM_HIT_DIST_SQ_MIN) {
            ray_end = hit_res.hit_pos;
        } else {
            ray_end.x = 0.0f;
            ray_end.y = 0.0f;
            ray_end.z = JFG_CAM_FALLBACK_DIST;
            /* TODO: binary passes (1, &aim_angles.x, &ray_end, &ray_end); game_api.h types pointListRPY(s32, s16 *). */
            pointListRPY(1, &aim_angles.x);
            ray_end.x += ray_origin.x;
            ray_end.y += ray_origin.y;
            ray_end.z += ray_origin.z;
        }
    }

    rot_lerp = 1.0f;
    if (control->smooth_cam != 0U) {
        rot_lerp = 1.0f - Powerf(JFG_CAM_SMOOTH_DAMP, dt_ticks);
    }

    cam = jfgGetControlCam();
    cam->rot_x = dAngle(cam->rot_x, (s16)(0x8000 - aim_angles.x), rot_lerp);
    cam->rot_y = dAngle(cam->rot_y, (s16)(-aim_angles.y), rot_lerp);
    cam->rot_z = dAngle(cam->rot_z, aim_angles.z, rot_lerp);

    pos_lerp = 1.0f;
    if (control->smooth_cam != 0U) {
        pos_lerp = 1.0f - Powerf(JFG_CAM_SMOOTH_DAMP, dt_ticks);
    }

    cam->pos.x += (ray_end.x - cam->pos.x) * pos_lerp;
    cam->pos.y += (ray_end.y - cam->pos.y) * pos_lerp;
    cam->pos.z += (ray_end.z - cam->pos.z) * pos_lerp;
}

void level_helper_3(OpaquePtr obj_raw, OpaquePtr control_raw, f32 dt_f) {
    const JfgLevelActorObj *obj = obj_raw;
    const JfgPlayerControl *control = control_raw;
    JfgLobbyCamTarget *cam_target = jfgGetLobbyCamTarget();

    cam_target->pos = obj->pos;
    cam_target->rot_x = obj->rot_x;
    cam_target->rot_y = obj->rot_y;
    cam_target->rot_z = obj->rot_z;
    cam_target->flags = 0;

    lobbycamPosition(cam_target, jfgGetControlCamOpaque(), (s32)dt_f, (s32)control->smooth_cam);
}

void level_helper_4(OpaquePtr obj_raw, OpaquePtr control_raw, f32 dt_f) {
    const JfgLevelActorObj *obj = obj_raw;
    JfgPlayerControl *control = control_raw;
    JfgCameraObj *cam = jfgGetControlCam();
    JfgLobbyCamTarget *cam_target = jfgGetLobbyCamTarget();
    Vec3f target_pos = {0.0f, 0.0f, 0.0f};
    Vec3s target_rot = {0, 0, 0};
    f32 rot_lerp = 1.0f;
    f32 pos_lerp = 1.0f;
    s32 dt_ticks;

    if ((controlDkeys & 0xF00) != 0) {
        cam->cam_toggle_3D = (u8)((cam->cam_toggle_3D + 1U) & 1U);
    }

    cam_target->pos = obj->pos;
    cam_target->offset.x = 0.0f;
    cam_target->offset.y = 0.0f;
    cam_target->offset.z = -48.0f;

    if (cam->cam_toggle_3D != 0U) {
        cam_target->rot_x = obj->rot_x;
        cam_target->rot_y = obj->rot_y;
        cam_target->rot_z = obj->rot_z;
        cam_target->flags = 0;
    } else {
        cam_target->flags = 2;
    }

    /* TODO: Runlink trampoline call takes (&control->cam_spring_a, &control->cam_spring_b, obj->pos.x, obj->pos.y, obj->pos.z);
     * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump(control->cam_spring_a, control->cam_spring_b, obj->pos.x);

    /* TODO: Runlink trampoline call takes (&control->cam_spring_a, &control->cam_spring_b, cam_target, &target_pos.x, &target_pos.y, &target_pos.z, &target_rot.x, &target_rot.y, &target_rot.z);
     * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump(control->cam_spring_a, control->cam_spring_b, 0.0f);

    dt_ticks = (s32)dt_f;
    if (control->smooth_cam != 0U) {
        rot_lerp = 1.0f - Powerf(JFG_CAM_SMOOTH_DAMP, dt_ticks);
    }

    cam->rot_x = dAngle(cam->rot_x, target_rot.x, rot_lerp);
    cam->rot_y = dAngle(cam->rot_y, target_rot.y, rot_lerp);
    cam->rot_z = dAngle(cam->rot_z, target_rot.z, rot_lerp);

    if (control->smooth_cam != 0U) {
        pos_lerp = 1.0f - Powerf(JFG_CAM_SMOOTH_DAMP, dt_ticks);
    }

    cam->pos.x += (target_pos.x - cam->pos.x) * pos_lerp;
    cam->pos.y += (target_pos.y - cam->pos.y) * pos_lerp;
    cam->pos.z += (target_pos.z - cam->pos.z) * pos_lerp;
}

s32 level_helper_5(f32 *start_pos, f32 *end_pos, f32 unused_f) {
    Vec3f ray_start;
    f32 orig_end_y;
    s32 pass_state = 1;
    s32 done = 0;
    BytePtr heights_raw = NULL;
    s32 hit_count;
    s32 ret_val = 0;
    s32 idx;

    (void)unused_f;

    ray_start.x = start_pos[0];
    ray_start.y = start_pos[1];
    ray_start.z = start_pos[2];
    orig_end_y = end_pos[1];

    do {
        JfgTrackHitResult hit = {0};

        if (trackNearestIntersection(0, &ray_start, end_pos, &hit, 0, 0) == 0) {
            done = 1;
        } else if ((pass_state != 2) && (hit.hit_obj != NULL) &&
                   ((pass_state = 2, hit.hit_obj->obj_type == 0x30) || (hit.hit_obj->obj_type == 0x31))) {
            ray_start = hit.hit_pos;
            end_pos[1] = hit.hit_pos.y;
        } else {
            pass_state = 3;
            end_pos[0] = hit.hit_pos.x;
            end_pos[1] = hit.hit_pos.y;
            end_pos[2] = hit.hit_pos.z;
            done = 1;
        }
    } while (done == 0);

    hit_count = trackCylinderHeights(
        end_pos[0],
        end_pos[2],
        JFG_CYL_HEIGHT_MIN,
        JFG_CYL_HEIGHT_MAX,
        JFG_CYL_HEIGHT_PAD,
        0xC00,
        1,
        &heights_raw
    );
    if (hit_count != 0) {
        OpaquePtr heights_opaque = heights_raw;
        f32 *const *heights = heights_opaque;

        for (idx = hit_count - 1; idx >= 0; idx--) {
            f32 cyl_y = *heights[idx];
            f32 cur_y = end_pos[1];
            f32 clamped_y = cyl_y - JFG_CYL_HEIGHT_PAD;

            if ((clamped_y < cur_y) && (cur_y < (cyl_y + 1.0f))) {
                end_pos[1] = clamped_y;
            }
        }
    }

    hit_count = trackCylinderHeights(
        end_pos[0],
        end_pos[2],
        JFG_CYL_HEIGHT_MIN,
        JFG_CYL_HEIGHT_MAX,
        JFG_CYL_HEIGHT_PAD,
        0xC00,
        0,
        &heights_raw
    );
    ret_val = hit_count;
    if (hit_count != 0) {
        OpaquePtr heights_opaque = heights_raw;
        f32 *const *heights = heights_opaque;

        for (idx = hit_count - 1; idx >= 0; idx--) {
            f32 cyl_y = *heights[idx];
            f32 cur_y = end_pos[1];
            f32 clamped_y = cyl_y + JFG_CYL_HEIGHT_PAD;

            if (((cyl_y - 1.0f) < cur_y) && (cur_y < clamped_y)) {
                end_pos[1] = clamped_y;
            }
            ret_val = idx;
        }
    }

    if (pass_state == 1) {
        ret_val = trackCylinderHeights(
            end_pos[0],
            end_pos[2],
            JFG_CYL_HEIGHT_MIN,
            JFG_CYL_HEIGHT_MAX,
            JFG_CYL_HEIGHT_PAD,
            0xC00,
            0,
            &heights_raw
        );
        if (end_pos[1] < orig_end_y) {
            end_pos[1] = orig_end_y;
        }
    }

    return ret_val;
}
