/* Dynamic track point lighting pool allocation, color ramps, and vertex lighting updates. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b16.h"

OpaquePtr trackLightAllocate(s32 max_lights, s32 save_base_colors) {
    JfgB16TrackHeader *track_hdr = jfgB16GetTrackHeader();
    OpaquePtr lights_raw = NULL;
    JfgB16TrackLight *lights = NULL;
    OpaquePtr result_ptr = NULL;
    s32 alloc_failed = 1;
    s32 i;

    gEngineDataVar_68 = 0;
    gEngineDataVar_67 = max_lights;
    lights_raw = mmAlloc(max_lights * (s32)sizeof(JfgB16TrackLight), JFG_MM_ALLOC_TAG_DEFAULT);
    gEngineDataVar_69 = lights_raw;
    lights = lights_raw;
    result_ptr = lights_raw;

    if (lights != NULL) {
        for (i = 0; i < gEngineDataVar_67; i++) {
            lights[i].radius = 0.0f;
        }

        alloc_failed = save_base_colors;
        if (save_base_colors != 0) {
            s32 block_count = track_hdr->block_count;
            OpaquePtr backup_raw = mmAlloc(
                block_count * (s32)sizeof(JfgB16TrackVertexPair),
                JFG_MM_ALLOC_TAG_DEFAULT
            );
            JfgB16TrackVertexPair *backup_table = backup_raw;
            result_ptr = backup_raw;

            if (backup_table != NULL) {
                JfgB16TrackBlock *blocks = track_hdr->blocks;
                s32 block_idx;

                gEngineDataVar_70 = 1;
                gEngineDataVar_71 = backup_raw;
                alloc_failed = 0;

                for (block_idx = 0; block_idx < block_count; block_idx++) {
                    JfgB16TrackVertex *orig_verts = blocks[block_idx].vertices;
                    s32 vtx_bytes = blocks[block_idx].vtx_count * JFG_TRACK_VTX_STRIDE_BYTES;
                    OpaquePtr copy_raw;

                    backup_table[block_idx].buffers[0] = orig_verts;
                    copy_raw = mmAlloc(vtx_bytes, JFG_MM_ALLOC_TAG_DEFAULT);
                    backup_table[block_idx].buffers[1] = copy_raw;
                    result_ptr = copy_raw;

                    if (copy_raw != NULL) {
                        if (vtx_bytes > 0) {
                            memcpy(copy_raw, orig_verts, (size_t)vtx_bytes);
                        }
                    } else {
                        alloc_failed = 1;
                    }
                }
            }
        }
    }

    if (alloc_failed != 0) {
        (void)trackLightFreeMem();
        return NULL;
    }

    return result_ptr;
}

s32 trackLightFreeMem(void) {
    JfgB16TrackVertexPair *backup_table = jfgB16GetTrackLightBackupTable();

    if (backup_table != NULL) {
        JfgB16TrackHeader *track_hdr = jfgB16GetTrackHeader();
        s32 block_count = track_hdr->block_count;
        s32 block_idx;

        for (block_idx = block_count - 1; block_idx >= 0; block_idx--) {
            if (backup_table[block_idx].buffers[1] != NULL) {
                jfgB16MmFree(backup_table[block_idx].buffers[1]);
            }
        }
        jfgB16MmFree(backup_table);
        gEngineDataVar_71 = NULL;
    }

    if (gEngineDataVar_69 != NULL) {
        jfgB16MmFree(gEngineDataVar_69);
        gEngineDataVar_69 = NULL;
    }

    gEngineDataVar_68 = 0;
    gEngineDataVar_67 = 0;
    return 0;
}

OpaquePtr trackLightAdd(
    f32 x,
    f32 y,
    f32 z,
    f32 radius,
    f32 inner_radius,
    s32 r,
    s32 g,
    s32 b
) {
    JfgB16TrackLight *lights;
    s32 slot_count;
    s32 i;

    if (radius <= 0.0f) {
        return NULL;
    }

    lights = jfgB16GetTrackLightPool();
    slot_count = gEngineDataVar_67;

    for (i = 0; i < slot_count; i++) {
        JfgB16TrackLight *light = &lights[i];

        if (light->radius == 0.0f) {
            light->pos.x = x;
            light->pos.y = y;
            light->pos.z = z;
            light->radius = radius;
            light->radius_sq = radius * radius;
            light->inner_radius = inner_radius;
            light->inner_radius_sq = inner_radius * inner_radius;
            light->falloff_scale = gEngineDataVar_612 / (radius - inner_radius);
            trackLightColour(light, r, g, b, JFG_TRACK_LIGHT_INTENSITY_MAX);
            gEngineDataVar_68 += 1;
            return light;
        }
    }

    return NULL;
}

void trackLightDelete(OpaquePtr light_raw) {
    JfgB16TrackLight *light = light_raw;

    if ((light != NULL) && (light->radius != 0.0f)) {
        light->radius = 0.0f;
        gEngineDataVar_68 -= 1;
    }
}

void trackLightColour(OpaquePtr light_raw, s32 r, s32 g, s32 b, s32 intensity) {
    JfgB16TrackLight *light = light_raw;
    s32 step_r;
    s32 step_g;
    s32 step_b;
    s32 step_idx;

    if (light == NULL) {
        return;
    }

    if (intensity < JFG_TRACK_LIGHT_INTENSITY_MAX) {
        r = (r * intensity) >> 8;
        g = (g * intensity) >> 8;
        b = (b * intensity) >> 8;
    }

    step_r = r;
    step_g = g;
    step_b = b;
    for (step_idx = 0; step_idx < JFG_TRACK_LIGHT_RAMP_COUNT; step_idx++) {
        light->color_ramp[step_idx][0] = (u8)(step_r >> 5);
        light->color_ramp[step_idx][1] = (u8)(step_g >> 5);
        light->color_ramp[step_idx][2] = (u8)(step_b >> 5);
        step_r += r;
        step_g += g;
        step_b += b;
    }
}

void trackLightMove(OpaquePtr light_raw, f32 x, f32 y, f32 z) {
    JfgB16TrackLight *light = light_raw;

    if (light != NULL) {
        light->pos.x = x;
        light->pos.y = y;
        light->pos.z = z;
    }
}

void objects_helper_34(void) {
    JfgB16TrackHeader *track_hdr = jfgB16GetTrackHeader();
    JfgB16TrackBlock *blocks = track_hdr->blocks;
    s32 block_count = track_hdr->block_count;
    const u8 *vis_flags = &gEngineStateVar_128;
    s32 mode_flag = (gEngineDataVar_71 != NULL) ? 1 : -1;
    s32 block_idx;

    for (block_idx = 0; block_idx < block_count; block_idx++) {
        JfgB16TrackBlock *block = &blocks[block_idx];
        s8 lit_flags = (s8)block->lit_flags;

        if ((vis_flags[block_idx] != 0U) && ((lit_flags & mode_flag) != 0)) {
            JfgB16TrackLightBuf *light_buf = block->light_buf;

            if (light_buf != NULL) {
                s32 vtx_count = block->vtx_count;
                const u8 *base_rgb = light_buf->base_colors;
                JfgB16TrackVertex *verts = block->vertices;

                if (mode_flag > 0) {
                    s32 v;

                    for (v = 0; v < vtx_count; v++) {
                        verts[v].r = base_rgb[0];
                        verts[v].g = base_rgb[1];
                        verts[v].b = base_rgb[2];
                        base_rgb += 3;
                    }
                    block->lit_flags ^= 1U;
                } else {
                    s32 word_count = (vtx_count + (JFG_TRACK_VTX_GROUP_SIZE - 1)) >> JFG_TRACK_VTX_BLOCK_GROUP_SHIFT;
                    u16 *mask_words = light_buf->lit_mask_words;
                    s32 w;

                    for (w = 0; w < word_count; w++) {
                        u32 mask = mask_words[w];
                        JfgB16TrackVertex *group_verts = &verts[w * JFG_TRACK_VTX_GROUP_SIZE];
                        const u8 *group_rgb = &base_rgb[w * (JFG_TRACK_VTX_GROUP_SIZE * 3)];

                        mask_words[w] = 0U;
                        while (mask != 0U) {
                            if ((mask & 1U) != 0U) {
                                group_verts->r = group_rgb[0];
                                group_verts->g = group_rgb[1];
                                group_verts->b = group_rgb[2];
                            }
                            group_verts++;
                            group_rgb += 3;
                            mask >>= 1;
                        }
                    }
                    block->lit_flags = 0U;
                }
            }
        }
    }
}

void trackUpdateLighting(s32 force_update, s32 fade_param, s32 *unused_ptr) {
    JfgB16TrackHeader *track_hdr = jfgB16GetTrackHeader();
    JfgB16TrackVertexPair *backup_table;
    JfgB16TrackLight *lights;
    s32 max_lights;
    s32 i;

    (void)unused_ptr;

    if (track_hdr == NULL) {
        return;
    }

    if (numberOfCameras >= JFG_TRACK_LIGHT_MAX_CAMERAS) {
        return;
    }

    if ((force_update != 0) && (gEngineDataVar_71 != NULL)) {
        return;
    }

    if ((force_update == 0) && (gEngineDataVar_71 == NULL)) {
        return;
    }

    backup_table = jfgB16GetTrackLightBackupTable();
    if (backup_table != NULL) {
        s32 block_count = track_hdr->block_count;
        JfgB16TrackBlock *blocks = track_hdr->blocks;
        s32 buf_idx;

        gEngineDataVar_70 ^= 1;
        buf_idx = gEngineDataVar_70;
        for (i = 0; i < block_count; i++) {
            s8 lit = (s8)blocks[i].lit_flags;
            blocks[i].lit_flags = (u8)(((lit << 1) & 2) | ((lit >> 1) & 1));
            blocks[i].vertices = backup_table[i].buffers[buf_idx];
        }
    }

    if (runlinkIsModuleLoaded(JFG_TRACK_LIGHT_MODULE_1B) != 0) {
        jfgB16TrapUpdateTrackLighting(&gEngineStateVar_128, track_hdr, fade_param);
    } else if ((trackFade == JFG_TRACK_LIGHT_FADE_NONE) &&
               (trackFadeCount == 0) &&
               (runlinkIsModuleLoaded(JFG_TRACK_LIGHT_MODULE_17) == 0) &&
               (runlinkIsModuleLoaded(JFG_TRACK_LIGHT_MODULE_1D) == 0)) {
        objects_helper_34();
    } else {
        jfgB16TrapUpdateTrackLighting(&gEngineStateVar_128, track_hdr, fade_param);
    }

    lights = jfgB16GetTrackLightPool();
    max_lights = gEngineDataVar_67;
    for (i = 0; i < max_lights; i++) {
        if (lights[i].radius != 0.0f) {
            trackLightAsm(track_hdr, &lights[i], &gEngineStateVar_128, 0, 0, 0, 0, 0, NULL);
        }
    }
}
