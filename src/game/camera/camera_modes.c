/* Model texture frame/suspend helpers, boot thread setup, and camera mode/FOV/waterline state. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b01.h"

void modSetTextureFrame(OpaquePtr model_inst_raw, s32 target_tex_idx, s16 frame) {
    JfgModelInst *inst = model_inst_raw;
    JfgModelData *model = inst->model_data;
    JfgModelTexSlot *slot = inst->tex_slots;
    s16 *frame_out = inst->tex_frame_ptrs[inst->active_buf_idx];
    s32 anim_count = (s32)model->anim_tex_count;
    s32 i;

    for (i = 0; i < anim_count; i++) {
        s32 tex_idx = slot->flags_and_tex_idx & 0xFF;
        JfgTextureObj *tex = model->tex_entries[tex_idx].tex;

        if (tex_idx == target_tex_idx) {
            slot->frame_a = frame;
        }
        *frame_out++ = (s16)((slot->frame_a >> 8) * tex->frame_stride);
        if (slot->frame_b >= 0) {
            *frame_out++ = (s16)((slot->frame_b >> 8) * tex->frame_stride);
        }
        slot++;
    }
}

void modSuspendModelTextures(s16 *exclude_model_ids) {
    JfgLoadedModelEntry *loaded_models = jfgLoadedModelEntries();
    JfgSuspendedTexEntry *backup_list;
    s32 model_idx;

    gEngineDataVar_167 = 0;
    backup_list = mmAlloc(JFG_MOD_SUSPEND_ALLOC_BYTES, JFG_MOD_SUSPEND_ALLOC_TAG);
    gEngineDataVar_166 = backup_list;

    for (model_idx = 0; (model_idx < gEngineStateVar_179) && (gEngineDataVar_167 < JFG_MOD_MAX_SUSPENDED_TEX); model_idx++) {
        s32 model_id = loaded_models[model_idx].model_id;
        JfgModelData *model;
        s32 is_excluded = 0;
        s32 tex_idx;

        if (model_id == -1) {
            continue;
        }

        model = loaded_models[model_idx].model_data;
        if (exclude_model_ids[0] != -1) {
            s16 *cursor = exclude_model_ids;

            while (*cursor != -1) {
                if (*cursor == model_id) {
                    is_excluded = 1;
                    break;
                }
                cursor++;
            }
        }

        if (is_excluded != 0) {
            continue;
        }

        for (tex_idx = 0; (tex_idx < (s32)model->tex_count) && (gEngineDataVar_167 < JFG_MOD_MAX_SUSPENDED_TEX); tex_idx++) {
            JfgTextureObj *tex_ptr = model->tex_entries[tex_idx].tex;

            backup_list->tex_ptr = tex_ptr;
            backup_list->tex_num = texGetTextureNum(jfgCamOpaqueToS32(tex_ptr));
            texFreeTexture(tex_ptr);
            gEngineDataVar_167 += 1;
            backup_list++;
        }
    }
}

void modResumeModelTextures(void) {
    JfgSuspendedTexEntry *backup_list = gEngineDataVar_166;
    s32 i;

    if (backup_list == NULL) {
        return;
    }

    for (i = 0; i < gEngineDataVar_167; i++) {
        if (backup_list[i].tex_ptr != NULL) {
            texLoadTextureAddr(backup_list[i].tex_num);
        }
    }

    /* TODO: game_api.h types mmFree(void); binary passes gEngineDataVar_166 in $a0. */
    mmFree();
    gEngineDataVar_167 = 0;
}

void camera_helper_3(s32 unused_param) {
    JfgBootThreadStack *boot_stack = jfgBootThreadStack();
    OpaquePtr thread_entry = mainThread;

    (void)unused_param;

    diCpuTraceInit();
    osCreateThread(
        &gEngineStateVar_199,
        JFG_CAM_MAIN_THREAD_ID,
        thread_entry,
        0,
        &gEngineStateVar_197,
        JFG_CAM_MAIN_THREAD_PRI
    );
    boot_stack->canary_high_lo = 0U;
    boot_stack->canary_high_hi = 0U;
    boot_stack->canary_low_lo = 0U;
    boot_stack->canary_low_hi = 0U;
    osStartThread(&gEngineStateVar_199);
    osSetThreadPri(0, 0);

    while (1) {
    }
}

void camInit(s32 reset_override_flag) {
    JfgCamViewport *cameras = jfgCameraSlots();
    JfgCamProjFloatMtx *proj_mtx = jfgCamProjFloatMtx();
    JfgMtxFixed44 *proj_ring = jfgCamProjFixedRing();
    s32 i;

    gEngineStateVar_205 = 0;
    gEngineStateVar_204 = 0;
    gEngineStateVar_207 = 0;

    for (i = 0; i < JFG_CAM_SLOT_COUNT; i++) {
        gEngineStateVar_205 = i;
        camera_helper_4(200, 200, 200, 0, 0, 180);
        cameras[gEngineStateVar_205].fov = JFG_CAM_DEFAULT_FOV;
    }

    camStopShakes();
    if (reset_override_flag != 0) {
        gEngineDataVar_168 = 0;
    }

    gEngineStateVar_224 = JFG_CAM_DEFAULT_FOV;
    /* TODO: game_api.h declares 8 args for guPerspectiveF; libultra takes 7 args. */
    guPerspectiveF(
        &gEngineStateVar_214,
        &gEngineStateVar_213,
        gEngineStateVar_224,
        JFG_CAM_ASPECT_4_3,
        JFG_CAM_NEAR_CLIP,
        gEngineDataVar_768,
        JFG_CAM_PROJ_SCALE,
        0.0f
    );
    gEngineDataVar_181 = (u8)((gEngineDataVar_181 + 1U) & JFG_CAM_PROJ_RING_MASK);
    mathMtxF2L(proj_mtx, &proj_ring[gEngineDataVar_181]);
}

void camUseShake(void) {
    gEngineStateVar_209 = 1;
}

void camIgnoreShake(void) {
    gEngineStateVar_209 = 0;
}

f32 camGetFOV(void) {
    return gEngineStateVar_224;
}

void camOverrideProjScales(f32 scale_x, f32 scale_y) {
    gEngineStateVar_211 = scale_x;
    gEngineStateVar_212 = scale_y;
    gEngineStateVar_210 = 1;
}

void camSetFOV(f32 fov, s32 force_update) {
    JfgCamViewport *cameras = jfgCameraSlots();
    JfgCamProjFloatMtx *proj_mtx = jfgCamProjFloatMtx();
    JfgMtxFixed44 *proj_ring = jfgCamProjFixedRing();
    u8 *zoom_flags = jfgCamZoomFlags();
    f32 *zoom_scales = jfgCamZoomScales();
    s32 cam_no = gEngineStateVar_205;
    f32 effective_fov = fov;
    s32 video_mode;

    cameras[cam_no].fov = fov;
    if (zoom_flags[cam_no] != 0U) {
        effective_fov *= 1.0f / ((0.25f * (zoom_scales[cam_no] - 1.0f)) + 1.0f);
    }

    if ((effective_fov <= 0.0f) || (effective_fov >= JFG_CAM_MAX_FOV)) {
        return;
    }
    if ((force_update == 0) && (effective_fov == gEngineStateVar_224)) {
        return;
    }

    gEngineStateVar_224 = effective_fov;
    /* TODO: game_api.h declares 8 args for guPerspectiveF; libultra takes 7 args. */
    guPerspectiveF(
        &gEngineStateVar_214,
        &gEngineStateVar_213,
        gEngineStateVar_224,
        JFG_CAM_ASPECT_4_3,
        JFG_CAM_NEAR_CLIP,
        gEngineDataVar_769,
        JFG_CAM_PROJ_SCALE,
        0.0f
    );
    gEngineDataVar_180 = proj_mtx->m[0][0] / gEngineDataVar_770;
    video_mode = viGetVideoMode();

    if (gEngineStateVar_210 != 0) {
        proj_mtx->m[0][0] *= gEngineStateVar_211;
        gEngineStateVar_210 = 0;
        proj_mtx->m[1][1] *= gEngineStateVar_212;
    } else if ((video_mode & JFG_VIDEO_MODE_PAL_BIT) != 0) {
        u8 level_type = levelGetType();

        if ((level_type == JFG_LEVEL_TYPE_ALT_1) || (level_type == JFG_LEVEL_TYPE_ALT_2)) {
            proj_mtx->m[1][1] *= gEngineDataVar_771;
        } else {
            proj_mtx->m[0][0] *= JFG_CAM_WIDESCREEN_SCALE_X;
        }
    } else if ((gEngineStateVar_204 == 1) && (frontGet2PlayerSplit() != 0U)) {
        proj_mtx->m[0][0] *= JFG_CAM_WIDESCREEN_SCALE_X;
        proj_mtx->m[1][1] *= JFG_CAM_WIDESCREEN_SCALE_X;
    }

    gEngineDataVar_181 = (u8)((gEngineDataVar_181 + 1U) & JFG_CAM_PROJ_RING_MASK);
    mathMtxF2L(proj_mtx, &proj_ring[gEngineDataVar_181]);
}

f32 camDistance(f32 x, f32 y, f32 z) {
    JfgCamViewport *cam = &jfgCameraSlots()[gEngineStateVar_205];
    f32 dx = x - cam->pos.x;
    f32 dy = y - cam->pos.y;
    f32 dz = z - cam->pos.z;

    return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}

void camera_helper_4(s32 pos_x, s32 pos_y, s32 pos_z, s32 rot_z_deg, s32 rot_y_deg, s32 rot_x_deg) {
    JfgCamViewport *cam = &jfgCameraSlots()[gEngineStateVar_205];
    f32 fx = (f32)pos_x;
    f32 fy = (f32)pos_y;
    f32 fz = (f32)pos_z;

    cam->rot_z = (s16)(rot_z_deg * JFG_CAM_DEG_TO_BINANGLE);
    cam->rot_y = (s16)(rot_y_deg * JFG_CAM_DEG_TO_BINANGLE);
    cam->flags_4A = 0;
    cam->pos.x = fx;
    cam->pos.y = fy;
    cam->pos.z = fz;
    cam->target_pos.x = fx;
    cam->target_pos.y = fy;
    cam->target_pos.z = fz;
    cam->flags_3C = 0;
    cam->vel.x = 0.0f;
    cam->vel.y = 0.0f;
    cam->vel.z = 0.0f;
    cam->dist_24 = 128.0f;
    cam->rot_x = (s16)(rot_x_deg * JFG_CAM_DEG_TO_BINANGLE);
    cam->dist_28 = 32.0f;
    cam->obj_id_3E = -1;
    cam->timer_40 = 0.0f;
    cam->zoom_level = jfgCamDefaultZoomLevels()[gEngineStateVar_205];
}

s32 camGetMode(void) {
    return gEngineStateVar_204;
}

s32 camSetMode(s32 mode) {
    if ((mode < 0) || (mode >= JFG_CAM_SLOT_COUNT)) {
        mode = 0;
    }
    gEngineStateVar_204 = mode;
    if (mode < gEngineStateVar_205) {
        gEngineStateVar_205 = 0;
    }
    return mode + 1;
}

s32 camGetNo(void) {
    return gEngineStateVar_205;
}

void camSetNo(s32 cam_no) {
    if ((cam_no < 0) || (cam_no >= JFG_CAM_SLOT_COUNT)) {
        cam_no = 0;
    }
    gEngineStateVar_205 = cam_no;
}

u8 camGetWaterLine(s32 cam_no) {
    return jfgCamWaterLines()[cam_no];
}

void camSetWaterLine(s32 cam_no, s8 waterline) {
    if ((cam_no >= 0) && (cam_no < JFG_CAM_SLOT_COUNT)) {
        jfgCamWaterLines()[cam_no] = (u8)waterline;
    }
}
