/* Top-down camera control, camera override object list, and 3-slot vertex cache helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b01.h"

void cameraTopDown(OpaquePtr target_obj_raw, s32 unused_param, f32 dt) {
    JfgObject *target = target_obj_raw;
    JfgCamViewport *cam = jfgControlCamera();
    s32 dt_steps = (s32)dt;
    s32 zoom_units;
    f32 target_y;

    (void)unused_param;

    if ((controlKeys & JFG_CAM_KEY_ZOOM_IN) != 0) {
        cam->zoom_level = (u8)(cam->zoom_level - (u8)dt_steps);
        if (cam->zoom_level >= JFG_CAM_TOP_DOWN_ZOOM_LIMIT) {
            cam->zoom_level = 0U;
        }
    }

    if ((controlKeys & JFG_CAM_KEY_ZOOM_OUT) != 0) {
        cam->zoom_level = (u8)(cam->zoom_level + (u8)dt_steps);
        if (cam->zoom_level >= JFG_CAM_TOP_DOWN_ZOOM_LIMIT) {
            cam->zoom_level = JFG_CAM_TOP_DOWN_ZOOM_MAX;
        }
    }

    zoom_units = (s32)cam->zoom_level + JFG_CAM_TOP_DOWN_HEIGHT_BIAS;
    cam->pos.x = target->pos.x;
    target_y = target->pos.y + (JFG_CAM_TOP_DOWN_HEIGHT_STEP * (f32)zoom_units * gEngineDataVar_703);

    if (dt_steps > 0) {
        s32 rem = dt_steps & 3;
        s32 i;

        for (i = 0; i < rem; i++) {
            cam->pos.y += (target_y - cam->pos.y) * gEngineDataVar_704;
        }
        for (i = dt_steps - rem; i > 0; i -= 4) {
            cam->pos.y += (target_y - cam->pos.y) * gEngineDataVar_705;
            cam->pos.y += (target_y - cam->pos.y) * gEngineDataVar_705;
            cam->pos.y += (target_y - cam->pos.y) * gEngineDataVar_705;
            cam->pos.y += (target_y - cam->pos.y) * gEngineDataVar_705;
        }
    }

    cam->pos.z = target->pos.z;
    cam->rot_x = 0;
    cam->rot_y = 0x4000;
    cam->rot_z = 0;
}

void cameraAddOverrideObject(s32 obj_id) {
    s32 *override_objs = jfgCamOverrideObjects();

    if (gEngineDataVar_149 < JFG_CAM_MAX_OVERRIDE_OBJECTS) {
        override_objs[gEngineDataVar_149] = obj_id;
        gEngineDataVar_149 += 1;
    }
}

void cameraDeleteOverrideObject(s32 obj_id) {
    s32 *override_objs = jfgCamOverrideObjects();
    s32 count = gEngineDataVar_149;
    s32 found_idx = -1;
    s32 i;

    for (i = 0; i < count; i++) {
        if (override_objs[i] == obj_id) {
            found_idx = i;
        }
    }

    if (found_idx != -1) {
        s32 new_count = count - 1;

        for (i = found_idx; i < new_count; i++) {
            override_objs[i] = override_objs[i + 1];
        }
        gEngineDataVar_149 = new_count;
    }
}

void camera_helper_1(void) {
    s8 *cache_ids = jfgCamVtxCacheIds();
    s16 *cache_timers = jfgCamVtxCacheTimers();
    s32 i;

    for (i = 0; i < JFG_CAM_VTX_CACHE_SIZE; i++) {
        cache_ids[i] = -1;
        cache_timers[i] = JFG_CAM_VTX_CACHE_INIT_AGE;
    }
}

void camera_helper_2(
    BytePtr *dl_cursor_ptr,
    BytePtr vtx_indices_raw,
    BytePtr out_slots_raw,
    OpaquePtr model_raw,
    s32 start_tri_idx,
    s32 vtx_base_offset
) {
    OpaquePtr vtx_indices_opaque = vtx_indices_raw;
    OpaquePtr out_slots_opaque = out_slots_raw;
    s8 *vtx_indices = vtx_indices_opaque;
    s8 *out_slots = out_slots_opaque;
    JfgVtxCacheModel *model = model_raw;
    s8 *cache_ids = jfgCamVtxCacheIds();
    s16 *cache_timers = jfgCamVtxCacheTimers();
    s32 slot_idx;
    s32 vtx_idx;

    for (slot_idx = 0; slot_idx < JFG_CAM_VTX_CACHE_SIZE; slot_idx++) {
        s8 cached_id = cache_ids[slot_idx];

        if (cached_id != -1) {
            cache_timers[slot_idx] -= 1;
            if (cache_timers[slot_idx] <= 0) {
                s32 tri_idx;

                cache_timers[slot_idx] = 1;
                for (tri_idx = start_tri_idx + 1; tri_idx < (s32)model->tri_count; tri_idx++) {
                    const JfgVtxCacheModelTri *tri = &model->tris[tri_idx];

                    if ((cached_id == tri->v0) || (cached_id == tri->v1) || (cached_id == tri->v2)) {
                        break;
                    }
                    cache_timers[slot_idx] += 1;
                }
            }
        }
    }

    for (vtx_idx = 0; vtx_idx < JFG_CAM_VTX_CACHE_SIZE; vtx_idx++) {
        s8 target_vtx = vtx_indices[vtx_idx];
        s32 match_idx;
        s32 victim;

        out_slots[vtx_idx] = -1;
        if (target_vtx == -1) {
            continue;
        }

        for (match_idx = 0; match_idx < JFG_CAM_VTX_CACHE_SIZE; match_idx++) {
            if (cache_ids[match_idx] == target_vtx) {
                out_slots[vtx_idx] = (s8)(match_idx + 1);
            }
        }

        if (out_slots[vtx_idx] != -1) {
            continue;
        }

        victim = -1;
        for (match_idx = 0; (match_idx < JFG_CAM_VTX_CACHE_SIZE) && (victim == -1); match_idx++) {
            if (cache_ids[match_idx] == -1) {
                victim = match_idx;
            }
        }

        if (victim == -1) {
            s16 best_age = 0;

            for (match_idx = 0; match_idx < JFG_CAM_VTX_CACHE_SIZE; match_idx++) {
                s8 cid = cache_ids[match_idx];

                if ((cid != vtx_indices[0]) && (cid != vtx_indices[1]) && (cid != vtx_indices[2])) {
                    if (best_age < cache_timers[match_idx]) {
                        best_age = cache_timers[match_idx];
                        victim = match_idx;
                    }
                }
            }
            if (victim < 0) {
                victim = 0;
            }
        }

        cache_ids[victim] = target_vtx;
        cache_timers[victim] = 0;
        out_slots[vtx_idx] = (s8)(victim + 1);

        {
            OpaquePtr cmd_raw = *dl_cursor_ptr;
            JfgGfxCommand *cmd = cmd_raw;

            *dl_cursor_ptr += sizeof(JfgGfxCommand);
            cmd->word0 = JFG_GFX_CMD_VTX_BASE | (((u32)((s32)out_slots[vtx_idx] | 0x80) & 0xFFU) << 16);
            cmd->word1 = (u32)(((s32)target_vtx << 6) + vtx_base_offset) & JFG_GFX_SEG_ADDR_MASK;
        }
    }
}
