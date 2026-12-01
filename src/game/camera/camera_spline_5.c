/* Projection Z query, orthographic matrix setup, screen shake, matrix batching, and lobby/static cameras. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b03.h"

f32 camGetProjZ(f32 x, f32 y, f32 z) {
    OpaquePtr proj_raw = &gEngineStateVar_220;
    const Mtx44 *proj = proj_raw;

    return proj->m[3][2] + ((x * proj->m[0][2]) + (y * proj->m[1][2]) + (z * proj->m[2][2]));
}

void camCopyOrthoMatrix(OpaquePtr out_mtx_raw) {
    JfgFlatMtx44 *out_mtx = out_mtx_raw;
    OpaquePtr ortho_raw = &gEngineDataVar_174;
    const f32 *ortho_src = ortho_raw;
    s32 width = 0;
    s32 height = 0;
    s32 i;

    viGetCurrentSize(&width, &height);
    for (i = 0; i < 15; i++) {
        out_mtx->elem[i] = ortho_src[i];
    }
    out_mtx->elem[15] = (f32)((u32)width >> 1);
}

void camStartShake(s32 cam_idx, f32 attack_sec, f32 sustain_sec, f32 decay_sec, s32 amplitude) {
    if ((cam_idx >= 0) && (cam_idx < JFG_CAM_SLOT_COUNT)) {
        OpaquePtr shakes_raw = &gEngineStateVar_203;
        JfgCamShake *shakes = shakes_raw;
        JfgCamShake *shake = &shakes[cam_idx];

        shake->attack_frames = (s16)(s32)(attack_sec * 60.0f);
        shake->elapsed_frames = 0;
        shake->amplitude = amplitude;
        shake->sustain_end_frame = (s16)(shake->attack_frames + (s32)(sustain_sec * 60.0f));
        shake->total_frames = (s16)(shake->sustain_end_frame + (s32)(decay_sec * 60.0f));
    }
}

void camStopShakes(void) {
    OpaquePtr cams_raw = &gEngineStateVar_200;
    OpaquePtr shakes_raw = &gEngineStateVar_203;
    JfgCameraSlot *cams = cams_raw;
    JfgCamShake *shakes = shakes_raw;
    s32 i;

    gEngineStateVar_209 = 0;
    for (i = 0; i < JFG_CAM_SLOT_COUNT; i++) {
        cams[i].shake_offset.x = 0.0f;
        cams[i].shake_offset.y = 0.0f;
        cams[i].shake_offset.z = 0.0f;
        shakes[i].amplitude = 0;
    }
}

void camScreenShake(f32 src_x, f32 src_y, f32 src_z, f32 radius, f32 max_intensity) {
    OpaquePtr cams_raw = &gEngineStateVar_200;
    JfgCameraSlot *cams = cams_raw;
    s32 i;

    for (i = 0; i <= gEngineStateVar_204; i++) {
        f32 dx = src_x - cams[i].pos.x;
        f32 dy = src_y - cams[i].pos.y;
        f32 dz = src_z - cams[i].pos.z;
        f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

        if (dist < radius) {
            f32 intensity = ((radius - dist) * max_intensity) / radius;
            if (cams[i].shake_offset.y < intensity) {
                cams[i].shake_offset.y = intensity;
            }
        }
    }
}

void camSetZoom(s32 cam_idx, f32 zoom_val) {
    if ((cam_idx >= 0) && (cam_idx < JFG_CAM_SLOT_COUNT)) {
        OpaquePtr active_raw = &gEngineDataVar_183;
        OpaquePtr targets_raw = &gEngineDataVar_187;
        u8 *zoom_active = active_raw;
        f32 *zoom_targets = targets_raw;

        zoom_active[cam_idx] = 1U;
        zoom_targets[cam_idx] = zoom_val;
    }
}

void camConvertMatrixList(s32 mtx_ptr, s16 mtx_type) {
    OpaquePtr list_raw = &gEngineStateVar_208;
    JfgCamMatrixListEntry *entries = list_raw;
    s32 idx = gEngineDataVar_168;

    entries[idx].mtx_ptr = mtx_ptr;
    entries[idx].mtx_type = mtx_type;
    gEngineDataVar_168 = idx + 1;
}

s32 camTick(s32 delta_frames) {
    OpaquePtr list_raw = &gEngineStateVar_208;
    OpaquePtr cams_raw = &gEngineStateVar_200;
    OpaquePtr shakes_raw = &gEngineStateVar_203;
    OpaquePtr zoom_active_raw = &gEngineDataVar_183;
    OpaquePtr cam_flag_b_raw = &gEngineDataVar_185;
    JfgCamMatrixListEntry *entries = list_raw;
    JfgCameraSlot *cams = cams_raw;
    JfgCamShake *shakes = shakes_raw;
    u8 *zoom_active = zoom_active_raw;
    u8 *cam_flag_b = cam_flag_b_raw;
    s32 i;

    entries[gEngineDataVar_168].mtx_type = -1;
    conv_mult_matrix(&gEngineStateVar_216, &gEngineStateVar_208);
    gEngineDataVar_168 = 0;
    gEngineStateVar_209 = 0;

    for (i = 0; i < JFG_CAM_SLOT_COUNT; i++) {
        zoom_active[(JFG_CAM_SLOT_COUNT - 1) - i] = 0U;
        cam_flag_b[(JFG_CAM_SLOT_COUNT - 1) - i] = 1U;
        cams[i].shake_offset.x = 0.0f;
        cams[i].shake_offset.y = 0.0f;
        cams[i].shake_offset.z = 0.0f;

        if (shakes[i].amplitude != 0) {
            shakes[i].elapsed_frames = (s16)(shakes[i].elapsed_frames + delta_frames);
            if (shakes[i].elapsed_frames >= shakes[i].total_frames) {
                shakes[i].amplitude = 0;
            } else {
                s16 elapsed = shakes[i].elapsed_frames;
                s16 sustain_end = shakes[i].sustain_end_frame;
                s32 amp = shakes[i].amplitude;

                gEngineStateVar_209 = 1;
                if (sustain_end < elapsed) {
                    s16 total = shakes[i].total_frames;
                    amp = ((total - elapsed) * amp) / (total - sustain_end);
                } else if (elapsed < shakes[i].attack_frames) {
                    amp = (elapsed * amp) / shakes[i].attack_frames;
                }
                cams[i].shake_offset.y = (f32)mathRnd(0, amp);
            }
        }
    }

    return 0;
}

void staticcamFree(void) {
    gEngineStateVar_226 = NULL;
}

void staticcamAdd(OpaquePtr cam_raw) {
    gEngineStateVar_226 = cam_raw;
}

void staticcamDelete(s32 cam_ptr_val) {
    if (jfgS32AsOpaque(cam_ptr_val) == gEngineStateVar_226) {
        gEngineStateVar_226 = NULL;
    }
}

OpaquePtr lobbycamInuse(void) {
    return gEngineStateVar_225;
}

OpaquePtr staticcamInuse(void) {
    return gEngineStateVar_226;
}

void lobbycamGetFocalPoint(OpaquePtr target_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    const JfgLobbyTarget *target = target_raw;
    Vec3f focal_vec;

    focal_vec = target->offset;
    if (target->use_ypr != 0) {
        mathOneFloatYPR(jfgVec3fAsS16Arr(&focal_vec), NULL);
    } else {
        mathOneFloatRPY(jfgVec3fAsS16Arr(&focal_vec), NULL);
    }

    *out_x = focal_vec.x + target->pos.x;
    *out_y = focal_vec.y + target->pos.y;
    *out_z = focal_vec.z + target->pos.z;
}

void camera_helper_5(OpaquePtr target_raw, OpaquePtr cam_raw, s32 delta_frames, s32 smooth) {
    JfgLobbyTarget *target = target_raw;
    JfgCameraSlot *cam = cam_raw;
    JfgLobbyCamera *lobby = gEngineStateVar_225;
    f32 pos_lerp = 1.0f;
    f32 ang_lerp = 1.0f;
    f32 focal_x = 0.0f;
    f32 focal_y = 0.0f;
    f32 focal_z = 0.0f;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;
    f32 scale;
    f32 cam_dx;
    f32 cam_dy;
    f32 cam_dz;
    f32 horiz_dist;
    s16 yaw_target;
    s16 pitch_target;

    if (smooth != 0) {
        pos_lerp = 1.0f - Powerf(0.875f, delta_frames);
        ang_lerp = 1.0f - Powerf(gEngineDataVar_774, delta_frames);
    }

    target->offset = lobby->focal_offset;
    lobbycamGetFocalPoint(target_raw, &focal_x, &focal_y, &focal_z);

    dx = focal_x - lobby->anchor.x;
    dy = focal_y - lobby->anchor.y;
    dz = focal_z - lobby->anchor.z;
    dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    scale = dist_sq;
    if (dist_sq > 0.0f) {
        scale = lobby->dist / sqrtf(dist_sq);
    }

    cam->pos.x += (((dx * scale) + focal_x) - cam->pos.x) * pos_lerp;
    cam->pos.y += (((dy * scale) + focal_y + lobby->height_offset) - cam->pos.y) * pos_lerp;
    cam->pos.z += (((dz * scale) + focal_z) - cam->pos.z) * pos_lerp;

    cam_dx = cam->pos.x - focal_x;
    cam_dy = cam->pos.y - focal_y;
    cam_dz = cam->pos.z - focal_z;
    horiz_dist = sqrtf((cam_dx * cam_dx) + (cam_dz * cam_dz));
    yaw_target = (s16)(0x8000 - Arctanf(cam_dx, cam_dz));
    pitch_target = (s16)Arctanf(cam_dy, horiz_dist);

    cam->rot_x = dAngle(cam->rot_x, yaw_target, ang_lerp);
    cam->rot_y = dAngle(cam->rot_y, pitch_target, ang_lerp);
    cam->rot_z = dAngle(cam->rot_z, 0, ang_lerp);
}

void lobbycamPosition(OpaquePtr target_raw, OpaquePtr cam_raw, s32 delta_frames, s32 smooth) {
    JfgLobbyTarget *target = target_raw;
    JfgCameraSlot *cam = cam_raw;
    JfgLobbyCamera *lobby = gEngineStateVar_225;
    f32 pos_lerp = 1.0f;
    f32 ang_lerp = 1.0f;
    f32 focal_x = 0.0f;
    f32 focal_y = 0.0f;
    f32 focal_z = 0.0f;
    f32 anchor_x;
    f32 anchor_z;
    f32 dx;
    f32 dz;
    f32 dist_sq;
    f32 horiz_dist;
    f32 cand_x;
    f32 cand_y;
    f32 cand_z;
    f32 target_x;
    f32 target_z;
    f32 cam_dx;
    f32 cam_dy;
    f32 cam_dz;
    f32 cam_horiz;
    s16 rel_angle;
    s16 yaw_target;

    if (lobby->fov_angle_limit < 0x100) {
        camera_helper_5(target_raw, cam_raw, delta_frames, smooth);
        return;
    }

    if (smooth != 0) {
        pos_lerp = 1.0f - Powerf(gEngineDataVar_775, delta_frames);
        ang_lerp = 1.0f - Powerf(0.9375f, delta_frames);
    }

    target->offset = lobby->focal_offset;
    lobbycamGetFocalPoint(target_raw, &focal_x, &focal_y, &focal_z);

    anchor_x = lobby->anchor.x;
    anchor_z = lobby->anchor.z;
    if (lobby->lateral_limit != 0.0f) {
        f32 sin_yaw = Sinf((u32)(s32)lobby->base_yaw);
        f32 cos_yaw = Cosf((s32)lobby->base_yaw);
        f32 focal_dx = focal_x - lobby->anchor.x;
        f32 focal_dz = focal_z - lobby->anchor.z;
        f32 lat = (focal_dx * cos_yaw) - (focal_dz * sin_yaw);
        f32 fwd = (focal_dx * sin_yaw) + (focal_dz * cos_yaw);
        f32 abs_fwd = (fwd < 0.0f) ? -fwd : fwd;
        f32 limit = lobby->lateral_limit;

        if (lat < -limit) {
            lat = -limit;
        }
        if (lat > limit) {
            lat = limit;
        }
        if (abs_fwd < lobby->dist) {
            if (lobby->dist < sqrtf((lat * lat) + (fwd * fwd))) {
                f32 chord = sqrtf((lobby->dist * lobby->dist) - (abs_fwd * abs_fwd));
                if (lat < 0.0f) {
                    lat += chord;
                } else {
                    lat -= chord;
                }
            } else {
                lat = 0.0f;
            }
        }
        anchor_z -= lat * sin_yaw;
        anchor_x += lat * cos_yaw;
    }

    dx = anchor_x - focal_x;
    dz = anchor_z - focal_z;
    dist_sq = (dx * dx) + (dz * dz);
    horiz_dist = dist_sq;
    if (dist_sq > 0.0f) {
        f32 inv_dist;
        horiz_dist = sqrtf(dist_sq);
        inv_dist = lobby->dist / horiz_dist;
        dx *= inv_dist;
        dz *= inv_dist;
    }

    cand_x = focal_x + dx;
    cand_y = lobby->height_offset + focal_y;
    cand_z = focal_z + dz;
    target_x = cand_x;
    target_z = cand_z;

    rel_angle = (s16)(Arctanf(lobby->anchor.x - cand_x, lobby->anchor.z - cand_z) - lobby->base_yaw);
    if (((rel_angle != 0x7FFF) &&
         ((rel_angle < -lobby->fov_angle_limit) || (lobby->fov_angle_limit < rel_angle))) ||
        (horiz_dist < lobby->dist)) {
        target_x = anchor_x;
        target_z = anchor_z;
    }

    cam->pos.x += (target_x - cam->pos.x) * pos_lerp;
    cam->pos.y += (cand_y - cam->pos.y) * pos_lerp;
    cam->pos.z += (target_z - cam->pos.z) * pos_lerp;

    cam_dx = cam->pos.x - focal_x;
    cam_dy = cam->pos.y - focal_y;
    cam_dz = cam->pos.z - focal_z;
    cam_horiz = sqrtf((cam_dx * cam_dx) + (cam_dz * cam_dz));
    yaw_target = (s16)(0x8000 - Arctanf(cam_dx, cam_dz));
    (void)Arctanf(cam_dy, cam_horiz);

    cam->rot_x = dAngle(cam->rot_x, yaw_target, ang_lerp);
    cam->rot_y = dAngle(cam->rot_y, 0, ang_lerp);
    cam->rot_z = dAngle(cam->rot_z, 0, ang_lerp);
}

void staticcamPosition(OpaquePtr cam_raw) {
    if (gEngineStateVar_226 != NULL) {
        JfgCameraSlot *cam = cam_raw;
        const JfgCameraSlot *static_cam = gEngineStateVar_226;

        cam->pos = static_cam->pos;
        cam->rot_z = static_cam->rot_z;
        cam->rot_y = (s16)(-static_cam->rot_y);
        cam->rot_x = (s16)(0x8000 - static_cam->rot_x);
    }
}

s32 *joyMessageQ(void) {
    return &gEngineStateVar_227;
}
