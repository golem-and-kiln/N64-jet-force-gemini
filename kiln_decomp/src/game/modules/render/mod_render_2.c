/* Trackbeam, shrinkbeam spatial audio, explosion table initialization, and window light beam effects. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b09.h"

void trackbeamInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgTrackbeamObj *obj = obj_raw;
    const JfgTrackbeamDef *def = def_raw;
    JfgTrackbeamState *state = obj->base.state_ptr;
    JfgTrackbeamBeamSetup beam_setup = {0};
    OpaquePtr beam_obj_raw;
    Wave5ModsSmallJfgRenderObject *beam_obj;

    beam_setup.type_id = JFG_OBJ_TYPE_SHRINKBEAM_CHILD;
    beam_setup.size_flags_hi = JFG_TRACKBEAM_CHILD_SIZE_HI;
    beam_setup.pos_x = def->pos_x;
    beam_setup.pos_y = def->pos_y;
    beam_setup.pos_z = def->pos_z;
    beam_setup.is_alt_type = (def->type_id == JFG_TRACKBEAM_TYPE_ALT) ? 1 : 0;

    if (def->subtype == JFG_TRACKBEAM_SUBTYPE_SELF) {
        beam_setup.param_28 = 1U;
        beam_setup.beam_length = JFG_TRACKBEAM_DEFAULT_LEN;
        beam_setup.owner_obj = obj;
    } else {
        beam_setup.param_28 = def->param_10;
        beam_setup.beam_length = def->beam_length;
        beam_setup.owner_obj = def->owner_obj;
    }

    beam_setup.param_14 = 0;
    beam_setup.param_1A = JFG_TRACKBEAM_PARAM_1A;
    beam_setup.param_20 = JFG_TRACKBEAM_PARAM_20;
    beam_setup.param_16 = JFG_TRACKBEAM_PARAM_16;
    beam_setup.param_1C = JFG_TRACKBEAM_PARAM_1C;
    beam_setup.param_22 = JFG_TRACKBEAM_PARAM_22;
    beam_setup.param_18 = 0;
    beam_setup.param_1E = JFG_TRACKBEAM_PARAM_1E;
    beam_setup.param_24 = JFG_TRACKBEAM_PARAM_24;
    beam_setup.param_29 = 1;

    beam_obj_raw = objSetupObject(&beam_setup.type_id, 1);
    beam_obj = beam_obj_raw;
    state->beam_obj = beam_obj;
    beam_obj->timer_3C = 0;

    obj->base.rot_x = def->rot_x;
    obj->base.rot_y = def->rot_y;
    beam_obj->rot_x = def->rot_x;
    beam_obj->rot_y = def->rot_y;
    obj->beam_length = (s32)beam_setup.beam_length;

    shrinkbeamControl(state->beam_obj, 2);
}

void trackbeamControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgTrackbeamObj *obj = obj_raw;
    JfgTrackbeamState *state = obj->base.state_ptr;
    Wave5ModsSmallJfgRenderObject *beam_obj = state->beam_obj;
    JfgShrinkbeamState *beam_state = beam_obj->state_ptr;

    (void)delta_time;

    if ((obj->base.flags_06 & JFG_TRACKBEAM_FLAG_HIDDEN) != 0) {
        beam_state->length_a78 = 0;
        beam_state->active_a7d = 0;
    } else {
        beam_state->length_a78 = (s16)obj->beam_length;
        beam_state->target_length_a7a = (s16)obj->beam_length;
        beam_state->active_a7d = 1;
    }

    beam_obj->pos.x = obj->base.pos.x;
    beam_obj->pos.y = obj->base.pos.y;
    beam_obj->pos.z = obj->base.pos.z;
    beam_obj->rot_x = obj->base.rot_x;
    beam_obj->rot_y = obj->base.rot_y;
    beam_obj->rot_z = obj->base.rot_z;
}

void shrinkbeamSoundUpdate(void) {
    f32 min_dist_sq = gMod028_shrinkbeamsoundupdate_data_16;
    Wave5ModsSmallJfgRenderObject *closest_beam = NULL;
    s32 num_cams;
    OpaquePtr cam_list_raw;
    JfgShrinkbeamCamEntry *cams;
    s32 obj_start = 0;
    s32 obj_end = 0;
    OpaquePtr obj_list_raw;
    Wave5ModsSmallJfgRenderObject **obj_list;
    s32 cam_idx;

    if (levelGetNumber() == JFG_SHRINKBEAM_SKIP_LEVEL) {
        return;
    }

    num_cams = (s32)mainGetNumberOfCameras();
    cam_list_raw = camGetListPtr();
    cams = cam_list_raw;
    obj_list_raw = objGetObjList(&obj_start, &obj_end);
    obj_list = obj_list_raw;

    for (cam_idx = 0; cam_idx < num_cams; cam_idx++) {
        s32 obj_idx;

        for (obj_idx = obj_start; obj_idx < obj_end; obj_idx++) {
            Wave5ModsSmallJfgRenderObject *obj = obj_list[obj_idx];

            if (obj->obj_type == JFG_OBJ_TYPE_SHRINKBEAM) {
                JfgShrinkbeamState *beam_state = obj->state_ptr;

                if (beam_state->length_a78 > 0) {
                    f32 dx = cams[cam_idx].pos.x - obj->pos.x;
                    f32 dy = cams[cam_idx].pos.y - obj->pos.y;
                    f32 dz = cams[cam_idx].pos.z - obj->pos.z;
                    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

                    if (dist_sq < min_dist_sq) {
                        closest_beam = obj;
                        min_dist_sq = dist_sq;
                    }
                }
            }
        }
    }

    if (closest_beam != NULL) {
        if (gMod028_shrinkbeamsoundupdate_data_2 == 0) {
            jfgB09PlaySfxXYZ(
                JFG_SHRINKBEAM_SFX_ID,
                closest_beam->pos,
                JFG_SHRINKBEAM_SFX_FLAGS,
                &gMod028_shrinkbeamsoundupdate_data_2
            );
        } else {
            jfgB09SetSfxXYZ(gMod028_shrinkbeamsoundupdate_data_2, closest_beam->pos);
        }
    } else if (gMod028_shrinkbeamsoundupdate_data_2 != 0) {
        amSndStopXYZ(gMod028_shrinkbeamsoundupdate_data_2);
    }
}

void _AutoExit00028(void) {
    if (gMod028_shrinkbeamsoundupdate_data_2 != 0) {
        amSndStopXYZ(gMod028_shrinkbeamsoundupdate_data_2);
    }
}

OpaquePtr objInitExplosions(void) {
    OpaquePtr index_raw = piRomLoad(JFG_EXP_ROM_INDEX_FILE);
    s32 *index_table = index_raw;
    OpaquePtr type_data_raw;
    JfgExpRomDef **type_table;
    JfgShockwaveTriEntry *tris;
    s32 count = 0;
    s32 i;
    s32 seg;

    explosionNoTypes = 0;
    if (index_table[0] != -1) {
        do {
            count++;
            explosionNoTypes = count;
        } while (index_table[count] != -1);
    }
    explosionNoTypes = count - 1;

    type_data_raw = piRomLoad(JFG_EXP_ROM_DATA_FILE);
    explosionTypeData = type_data_raw;
    explosionTypes = mmAlloc(explosionNoTypes * 4, JFG_EXP_ALLOC_TAG);
    type_table = explosionTypes;

    for (i = 0; i < explosionNoTypes; i++) {
        JfgExpRomDef *def = jfgB09GetExpDefAt(explosionTypeData, index_table[i]);
        JfgExpPeriodicRomEntry *periodic_entries = NULL;
        JfgExpTimedRomEntry *timed_entries = NULL;
        u32 j;

        type_table[i] = def;
        jfgB09RelocateExpDef(def, &periodic_entries, &timed_entries);

        def->type_id = JFG_EXP_DEF_TYPE_ID;
        def->size_flags_hi = JFG_EXP_DEF_SIZE_HI;
        def->size_flags_lo = 0;

        for (j = 0U; j < (u32)def->periodic_spawn_count; j++) {
            periodic_entries[j].type_id = JFG_EXP_PERIODIC_TYPE_ID;
            periodic_entries[j].size_flags_hi = JFG_EXP_PERIODIC_SIZE_HI;
            periodic_entries[j].size_flags_lo = 0;
        }

        for (j = 0U; j < (u32)def->timed_spawn_count; j++) {
            timed_entries[j].type_id = JFG_EXP_TIMED_TYPE_ID;
            timed_entries[j].size_flags_hi = JFG_EXP_TIMED_SIZE_HI;
            timed_entries[j].size_flags_lo = 0;
        }
    }

    /* TODO: binary passes index_table in $a0; game_api.h types mmFree(void). */
    mmFree();

    tris = jfgB09GetShockwaveTris();

    tris[0].flags = JFG_SHOCKWAVE_TRI_FLAGS;
    tris[0].v_indices[0] = 0U;
    tris[0].v_indices[1] = 3U;
    tris[0].v_indices[2] = 1U;
    tris[0].u0 = 0;
    tris[0].v0 = JFG_SHOCKWAVE_UV_HALF;
    tris[0].v1 = 0;
    tris[0].v2 = 0;

    tris[1].flags = JFG_SHOCKWAVE_TRI_FLAGS;
    tris[1].v_indices[0] = 0U;
    tris[1].v_indices[1] = 2U;
    tris[1].v_indices[2] = 3U;
    tris[1].u0 = 0;
    tris[1].v0 = JFG_SHOCKWAVE_UV_HALF;
    tris[1].u1 = JFG_SHOCKWAVE_UV_FULL;
    tris[1].v1 = JFG_SHOCKWAVE_UV_HALF;
    tris[1].v2 = 0;

    for (seg = 1; seg <= 8; seg++) {
        u8 v_base = (u8)(seg * 2);
        s16 u_start = ((seg & 1) != 0) ? JFG_SHOCKWAVE_UV_FULL : 0;
        s16 u_end = ((seg & 1) != 0) ? 0 : JFG_SHOCKWAVE_UV_FULL;
        s32 tri_idx = seg * 2;

        tris[tri_idx].flags = JFG_SHOCKWAVE_TRI_FLAGS;
        tris[tri_idx].v_indices[0] = v_base;
        tris[tri_idx].v_indices[1] = (u8)(v_base + 3U);
        tris[tri_idx].v_indices[2] = (u8)(v_base + 1U);
        tris[tri_idx].u0 = u_start;
        tris[tri_idx].v0 = JFG_SHOCKWAVE_UV_HALF;
        tris[tri_idx].v1 = 0;
        tris[tri_idx].v2 = 0;

        tris[tri_idx + 1].flags = JFG_SHOCKWAVE_TRI_FLAGS;
        tris[tri_idx + 1].v_indices[0] = v_base;
        tris[tri_idx + 1].v_indices[1] = (u8)(v_base + 2U);
        tris[tri_idx + 1].v_indices[2] = (u8)(v_base + 3U);
        tris[tri_idx + 1].u0 = u_start;
        tris[tri_idx + 1].v0 = JFG_SHOCKWAVE_UV_HALF;
        tris[tri_idx + 1].u1 = u_end;
        tris[tri_idx + 1].v1 = JFG_SHOCKWAVE_UV_HALF;
        tris[tri_idx + 1].v2 = 0;
    }

    tris[18].flags = JFG_SHOCKWAVE_TRI_FLAGS;
    tris[18].v_indices[0] = 18U;
    tris[18].v_indices[1] = 1U;
    tris[18].v_indices[2] = 19U;
    tris[18].u0 = 0;
    tris[18].v0 = JFG_SHOCKWAVE_UV_HALF;
    tris[18].v1 = 0;
    tris[18].v2 = 0;

    tris[19].flags = JFG_SHOCKWAVE_TRI_FLAGS;
    tris[19].v_indices[0] = 18U;
    tris[19].v_indices[1] = 0U;
    tris[19].v_indices[2] = 1U;
    tris[19].u0 = 0;
    tris[19].v0 = JFG_SHOCKWAVE_UV_HALF;
    tris[19].u1 = JFG_SHOCKWAVE_UV_FULL;
    tris[19].v1 = JFG_SHOCKWAVE_UV_HALF;
    tris[19].v2 = 0;

    return &tris[19];
}

void windowfxInit(OpaquePtr obj_raw, OpaquePtr def_raw, s32 reload_flag) {
    Wave5ModsSmallJfgRenderObject *obj = obj_raw;
    const JfgWindowfxDef *def = def_raw;
    JfgWindowfxState *state = obj->state_ptr;

    obj->rot_x = def->rot_x;
    obj->rot_y = def->rot_y;
    obj->rot_z = def->rot_z;

    if (reload_flag == 0) {
        JfgWindowfxModelRef **models = obj->link_6C;
        JfgWindowfxModelRef *model_ref = models[obj->model_idx];

        if (model_ref != NULL) {
            s32 buf_bytes = (s32)model_ref->model->num_verts * JFG_WINDOWFX_VTX_STRIDE;
            s32 buf_idx;

            for (buf_idx = 1; buf_idx >= 0; buf_idx--) {
                s16 *dst = mmAlloc(buf_bytes, -1);

                state->vtx_bufs[buf_idx] = dst;
                if (dst != NULL) {
                    s32 half_count = (buf_bytes + 1) >> 1;
                    s16 *src = model_ref->model->verts;
                    s32 i;

                    for (i = 0; i < half_count; i++) {
                        dst[i] = src[i];
                    }
                }
            }
        }
        state->initialized = 1;
    }

    state->path_id = def->path_id;
    state->param_0A = def->param_11;
}

void windowfxControl(OpaquePtr obj_raw, s32 delta_time) {
    Wave5ModsSmallJfgRenderObject *obj = obj_raw;
    JfgWindowfxState *state = obj->state_ptr;

    (void)delta_time;

    if (state->path_id != JFG_WINDOWFX_NO_PATH) {
        OpaquePtr animpath_raw = animpath;
        JfgWindowfxAnimPath **paths = animpath_raw;
        JfgWindowfxAnimPath *path = paths[state->path_id];

        obj->flags_06 |= JFG_WINDOWFX_FLAG_HIDDEN;
        if ((path != NULL) && ((path->flags_16 & JFG_WINDOWFX_PATH_ACTIVE) != 0U)) {
            Wave5ModsSmallJfgRenderObject *target = path->target_obj;

            if (target != NULL) {
                obj->rot_x = target->rot_x;
                obj->rot_y = target->rot_y;
                obj->rot_z = target->rot_z;
                obj->scale = ((*obj->base_scale_ptr) * target->scale) / (*target->base_scale_ptr);
                obj->pos.x = target->pos.x;
                obj->pos.y = target->pos.y;
                obj->pos.z = target->pos.z;
                obj->flags_06 &= (s16)~JFG_WINDOWFX_FLAG_HIDDEN;
                obj->param_2E = target->param_2E;
            }
        }
    }

    if ((obj->flags_06 & JFG_WINDOWFX_FLAG_HIDDEN) == 0) {
        JfgWindowfxLight *light = lightGetStrongestEffect(obj->pos.x, obj->pos.y, obj->pos.z);

        if (light != NULL) {
            f32 strength = light->strength;

            windowMakeBeams(
                obj,
                light->pos.x,
                light->pos.y,
                light->pos.z,
                strength,
                strength * JFG_WINDOWFX_LIGHT_QUARTER_SCALE,
                light->intensity
            );
        } else {
            windowMakeBeams(
                obj,
                obj->pos.x,
                obj->pos.y,
                obj->pos.z,
                0.0f,
                0.0f,
                0.0f
            );
        }
    }
}
