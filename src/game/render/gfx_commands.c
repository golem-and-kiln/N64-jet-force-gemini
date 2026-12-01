/* Dynamic shadow buffer management, shadow projection dispatch, and polygon overlap/height helpers. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b10.h"

void shadowInitBuffers(s32 shadow_cfg, s32 shadow_flags, s32 max_verts, s32 max_tris, s32 max_batches) {
    JfgShadowBufferTables *tables = shadowGetBufferTables();
    s32 vtx_buf_bytes = max_verts * JFG_SHADOW_VTX_STRIDE;
    s32 tri_buf_bytes = max_tris * JFG_SHADOW_TRI_STRIDE;
    s32 batch_buf_bytes = max_batches * JFG_SHADOW_BATCH_STRIDE;
    s32 buf_idx;

    gEngineStateVar_148 = shadowWordToOpaque(shadow_cfg);
    gEngineStateVar_149 = shadow_flags;
    gEngineStateVar_145 = max_verts;
    gEngineStateVar_146 = max_tris;
    gEngineStateVar_147 = max_batches;

    tables->vtx_bufs[0] = shadowOpaqueToWord(mmAlloc(vtx_buf_bytes * JFG_SHADOW_BUF_COUNT, JFG_SHADOW_ALLOC_TAG));
    tables->tri_bufs[0] = shadowOpaqueToWord(mmAlloc(tri_buf_bytes * JFG_SHADOW_BUF_COUNT, JFG_SHADOW_ALLOC_TAG));
    tables->batch_bufs[0] = shadowOpaqueToWord(mmAlloc(batch_buf_bytes * JFG_SHADOW_BUF_COUNT, JFG_SHADOW_ALLOC_TAG));

    for (buf_idx = 1; buf_idx < JFG_SHADOW_BUF_COUNT; buf_idx++) {
        tables->vtx_bufs[buf_idx] = tables->vtx_bufs[buf_idx - 1] + vtx_buf_bytes;
        tables->tri_bufs[buf_idx] = tables->tri_bufs[buf_idx - 1] + tri_buf_bytes;
        tables->batch_bufs[buf_idx] = tables->batch_bufs[buf_idx - 1] + batch_buf_bytes;
    }

    tables->cur_buf_parity = 0;
}

void shadowFreeBuffers(void) {
    if (gEngineDataVar_77 != 0) {
        /* TODO: binary passes gEngineDataVar_77 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_77 = 0;
    }
    if (gEngineDataVar_79 != 0) {
        /* TODO: binary passes gEngineDataVar_79 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_79 = 0;
    }
    if (gEngineDataVar_81 != 0) {
        /* TODO: binary passes gEngineDataVar_81 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_81 = 0;
    }
}

void shadowChangeBuffer(void) {
    gEngineDataVar_89 ^= 1;
}

void shadowGetBuffers(s32 flags, s32 *out_vtx_buf, s32 *out_tri_buf, s32 *out_batch_buf) {
    const JfgShadowBufferTables *tables = shadowGetBufferTables();
    s32 buf_idx = tables->cur_buf_parity;

    if ((flags & JFG_SHADOW_BUF_ALT_BIT) != 0) {
        buf_idx += JFG_SHADOW_BUF_ALT_BIT;
    }

    *out_vtx_buf = tables->vtx_bufs[buf_idx];
    *out_tri_buf = tables->tri_bufs[buf_idx];
    *out_batch_buf = tables->batch_bufs[buf_idx];
}

static void shadowProcessObject(JfgShadowEntity *obj, s32 mode_flags, s32 frame_delta, JfgShadowDir *level_dir) {
    JfgShadowInfo *shadow = obj->shadow;
    JfgShadowObjDef *obj_def;
    JfgShadowInfo *alt_shadow = NULL;
    JfgObjLightState *light_state;
    JfgShadowDir *shadow_dirs[JFG_SHADOW_MAX_LOCAL_DIRS];
    JfgShadowDir local_dirs[JFG_SHADOW_MAX_LOCAL_DIRS];
    u32 active_mask;
    f32 cam_dist = 0.0f;
    f32 far_dist;
    s16 near_dist;
    s32 dir_count;
    s32 dir_idx;

    if (shadow == NULL) {
        return;
    }

    active_mask = shadow->flags_0C & (u32)mode_flags;
    if (active_mask == 0U) {
        return;
    }

    obj_def = obj->obj_def;
    if (active_mask == JFG_SHADOW_MODE_CAM_CHECK) {
        if (camGetMode() == 0) {
            cam_dist = camDistance(obj->xfm.pos.x, obj->xfm.pos.y, obj->xfm.pos.z);
        } else if ((obj->obj_type != JFG_SHADOW_OBJ_TYPE_PLAYER) &&
                   (obj->model_id != JFG_SHADOW_MODEL_ID_SPECIAL)) {
            cam_dist = JFG_SHADOW_FALLBACK_DIST;
        }
    }

    if ((shadow->flags_0C & JFG_SHADOW_FLAG_HAS_ALT) != 0U) {
        if (shadow->alt_shadow != NULL) {
            alt_shadow = shadow->alt_shadow;
            alt_shadow->active_shadows = 0U;
        }
    }
    shadow->active_shadows = 0U;

    if ((shadow->alpha > 0.0f) &&
        ((obj->xfm.flags & JFG_SHADOW_OBJ_FLAG_HIDDEN) == 0) &&
        ((obj_def->flags_14 & JFG_SHADOW_DEF_FLAG_SKIP) == 0)) {
        far_dist = (f32)obj_def->shadow_far_dist;
        if (cam_dist < far_dist) {
            near_dist = obj_def->shadow_near_dist;
            if ((f32)near_dist < cam_dist) {
                gEngineStateVar_141 = (far_dist - cam_dist) / (f32)(obj_def->shadow_far_dist - near_dist);
            } else {
                gEngineStateVar_141 = 1.0f;
            }

            if ((shadow->flags_0C & JFG_SHADOW_FLAG_OVERLAY_FORCE) != 0U) {
                s32 use_alt = 0;

                if (alt_shadow != NULL) {
                    if ((alt_shadow->flags_0C & JFG_SHADOW_FLAG_OVERLAY_TIMED) != 0U) {
                        use_alt = TrapDanglingJump(obj, NULL, (f32)frame_delta);
                    } else if ((alt_shadow->flags_0C & JFG_SHADOW_FLAG_OVERLAY_STATIC) != 0U) {
                        use_alt = TrapDanglingJump(obj, NULL, 0.0f);
                    }
                }
                shadowEmitShadow(obj, NULL, (use_alt != 0) ? alt_shadow : shadow);
            } else if ((alt_shadow != NULL) && ((alt_shadow->flags_0C & JFG_SHADOW_FLAG_OVERLAY_TIMED) != 0U)) {
                if (shadowInvokeOverlayCheck(obj, 1, (f32)frame_delta) != 0) {
                    shadowEmitShadow(obj, NULL, alt_shadow);
                } else {
                    shadowEmitShadow(obj, NULL, shadow);
                }
            } else {
                dir_count = 0;
                if ((alt_shadow != NULL) && ((alt_shadow->flags_0C & JFG_SHADOW_FLAG_OVERLAY_STATIC) != 0U)) {
                    if (TrapDanglingJump(obj, NULL, 0.0f) != 0) {
                        shadowEmitShadow(obj, NULL, alt_shadow);
                    } else {
                        shadowEmitShadow(obj, NULL, shadow);
                    }
                } else if (level_dir->intensity > 0) {
                    shadow_dirs[0] = level_dir;
                    dir_count = 1;
                }

                light_state = obj->light_state;
                if (light_state != NULL) {
                    s32 entry_idx;

                    for (entry_idx = 1; entry_idx < light_state->light_count; entry_idx++) {
                        const JfgObjLightEntry *entry = &light_state->entries[entry_idx];

                        if (entry->dir.y > 0.0f) {
                            f32 lx = entry->dir.x;
                            f32 ly = entry->dir.y;
                            f32 lz = entry->dir.z;
                            JfgShadowDir *dir = &local_dirs[dir_count];

                            shadow_dirs[dir_count] = dir;
                            dir->yaw = (s16)Arctanf(-lx, -lz);
                            dir->pitch = (s16)Arctanf(ly, sqrtf((lx * lx) + (lz * lz)));
                            dir->intensity = (s16)entry->max_intensity;
                            dir_count++;
                        }
                    }
                }

                if (((s32)shadow->max_shadows < dir_count) && ((dir_count - 1) > 0)) {
                    s32 pass_end;

                    for (pass_end = dir_count - 1; pass_end > 0; pass_end--) {
                        s32 sort_idx;

                        for (sort_idx = 0; sort_idx < pass_end; sort_idx++) {
                            if (shadow_dirs[sort_idx]->intensity < shadow_dirs[sort_idx + 1]->intensity) {
                                JfgShadowDir *swap = shadow_dirs[sort_idx];
                                shadow_dirs[sort_idx] = shadow_dirs[sort_idx + 1];
                                shadow_dirs[sort_idx + 1] = swap;
                            }
                        }
                    }
                }

                dir_idx = 0;
                while ((shadow->active_shadows < shadow->max_shadows) && (dir_idx < dir_count)) {
                    shadowEmitShadow(obj, shadow_dirs[dir_idx], shadow);
                    dir_idx++;
                }
            }
        }
    }

    if (obj->light_state != NULL) {
        player_helper_15(obj);
    }
}

void shadowGenerate(s32 mode_flags, s32 frame_delta) {
    JfgShadowBufferTables *tables = shadowGetBufferTables();
    s32 buf_slot = (mode_flags & JFG_SHADOW_BUF_ALT_BIT) | tables->cur_buf_parity;
    JfgShadowLevel *level;
    JfgShadowDir *level_dir;
    JfgShadowEntity **obj_list;
    JfgShadowBatch *batch_buf;
    s32 obj_idx = 0;
    s32 obj_end = 0;

    tables->cur_vtx_buf = tables->vtx_bufs[buf_slot];
    tables->cur_vtx_count = 0;
    tables->cur_tri_buf = tables->tri_bufs[buf_slot];
    tables->cur_tri_count = 0;
    tables->cur_batch_buf = tables->batch_bufs[buf_slot];
    tables->cur_batch_count = 0;

    gEngineStateVar_150 = 1.0f - Powerf(gEngineDataVar_637, frame_delta);

    level = shadowGetLevel();
    level_dir = shadowGetLevelDir();
    level_dir->yaw = level->shadow_yaw;
    level_dir->pitch = level->shadow_pitch;
    level_dir->intensity = (s16)level->shadow_intensity;

    obj_list = shadowGetObjList(&obj_idx, &obj_end);
    while (obj_idx < obj_end) {
        JfgShadowEntity *obj = obj_list[obj_idx];
        obj_idx++;
        shadowProcessObject(obj, mode_flags, frame_delta, level_dir);
    }

    batch_buf = shadowBatchBufFromWord(tables->cur_batch_buf);
    batch_buf[tables->cur_batch_count].tri_offset = (s16)tables->cur_tri_count;
    batch_buf[tables->cur_batch_count].vtx_offset = (s16)tables->cur_vtx_count;
}

s32 shadowBoxPolyOverlap(f32 min_x, f32 min_z, f32 max_x, f32 max_z, s32 vtx_count, OpaquePtr verts_raw) {
    const JfgShadowPolyVtx *verts = verts_raw;
    f32 poly_min_x = verts[0].x;
    f32 poly_max_x = poly_min_x;
    f32 poly_min_z = verts[0].z;
    f32 poly_max_z = poly_min_z;
    s32 vtx_idx;

    for (vtx_idx = 1; vtx_idx < vtx_count; vtx_idx++) {
        f32 vx = verts[vtx_idx].x;
        f32 vz = verts[vtx_idx].z;

        if (vx < poly_min_x) {
            poly_min_x = vx;
        } else if (vx > poly_max_x) {
            poly_max_x = vx;
        }

        if (vz < poly_min_z) {
            poly_min_z = vz;
        } else if (vz > poly_max_z) {
            poly_max_z = vz;
        }
    }

    if ((min_x <= poly_max_x) && (min_z <= poly_max_z) && !(max_x < poly_min_x) && !(max_z < poly_min_z)) {
        return 1;
    }
    return 0;
}

void shadowBoundingBox(s32 vtx_count, OpaquePtr verts_raw, f32 *out_min_x, f32 *out_min_z, f32 *out_max_x, f32 *out_max_z) {
    const JfgShadowVert2D *verts = verts_raw;
    f32 min_x = verts[0].x;
    f32 max_x = min_x;
    f32 min_z = verts[0].z;
    f32 max_z = min_z;
    s32 vtx_idx;

    for (vtx_idx = 1; vtx_idx < vtx_count; vtx_idx++) {
        f32 vx = verts[vtx_idx].x;
        f32 vz = verts[vtx_idx].z;

        if (vx < min_x) {
            min_x = vx;
        } else if (vx > max_x) {
            max_x = vx;
        }

        if (vz < min_z) {
            min_z = vz;
        } else if (vz > max_z) {
            max_z = vz;
        }
    }

    *out_min_x = min_x;
    *out_min_z = min_z;
    *out_max_x = max_x;
    *out_max_z = max_z;
}

void shadowYHeight(OpaquePtr query_raw, OpaquePtr tri_verts_raw) {
    JfgShadowHeightQuery *query = query_raw;
    const JfgShadowPolyVtx *tri = tri_verts_raw;
    const JfgShadowEntity *obj = shadowEntityFromWord(query->obj_word);
    f32 px = obj->xfm.pos.x;
    f32 pz = obj->xfm.pos.z;
    f32 x0 = tri[0].x;
    f32 z0 = tri[0].z;
    f32 x1 = tri[1].x;
    f32 z1 = tri[1].z;
    f32 x2 = tri[2].x;
    f32 z2 = tri[2].z;
    s32 side0 = (((px - x0) * (z1 - z0)) - ((x1 - x0) * (pz - z0))) >= 0.0f;
    s32 side1 = (((px - x1) * (z2 - z1)) - ((x2 - x1) * (pz - z1))) >= 0.0f;

    if (side0 == side1) {
        s32 side2 = (((px - x2) * (z0 - z2)) - ((x0 - x2) * (pz - z2))) >= 0.0f;

        if (side2 == side1) {
            const JfgShadowPlane *plane = shadowPlaneFromWord(query->plane_word);
            f32 height_y = -((plane->a * px) + (plane->c * pz) + plane->d) / plane->b;

            if (!(height_y < query->max_y)) {
                query->max_y = height_y;
            }
        }
    }
}
