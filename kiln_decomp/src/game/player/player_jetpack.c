/* Jet Force Gemini player module: shadow surface probing, shadow polygon projection, and dynamic light pool management. */

#include "game_api.h"
#include "subsystems/wave4a_player_b09.h"

static void setLightRadiusAndColor(
    JfgDynamicLight *light,
    f32 radius,
    f32 cylinder_height,
    u8 r,
    u8 g,
    u8 b,
    u8 intensity
) {
    light->radius = radius;
    light->y_range = (light->type == JFG_LIGHT_TYPE_CYLINDER) ? cylinder_height : radius;
    light->base_radius = radius;
    light->radius_sq = radius * radius;
    light->inv_radius = 1.0f / radius;
    light->r = r;
    light->g = g;
    light->b = b;
    light->intensity = intensity;
    light->intensity_f = (f32)intensity;
}

void player_helper_15(OpaquePtr obj_raw) {
    JfgJetpackObj *obj = obj_raw;
    const JfgJetpackTypeInfo *type_info = obj->type_info;
    s32 pos_y_int = (s32)obj->pos.y;
    s32 box_y_max = pos_y_int + (s32)type_info->y_max_offset;
    s32 box_y_min = pos_y_int + (s32)type_info->y_min_offset;
    s16 cube_id = obj->cube_id;
    JfgTrackData *track;
    JfgTrackCube *cube;
    u32 compare_mask;
    const f32 *surface_blend_table;
    s32 found = 0;
    s32 batch_idx;

    if (cube_id == -1) {
        return;
    }

    track = gEngineStateVar_148;
    compare_mask = jfgGetXZCompareMask(
        &track->cube_bounds[cube_id],
        (s16)(s32)(obj->pos.x - JFG_SHADOW_PROBE_HALF_EXTENT),
        (s16)(s32)(obj->pos.z - JFG_SHADOW_PROBE_HALF_EXTENT),
        (s16)(s32)(obj->pos.x + JFG_SHADOW_PROBE_HALF_EXTENT),
        (s32)(obj->pos.z + JFG_SHADOW_PROBE_HALF_EXTENT)
    );
    cube = &track->cubes[cube_id];
    if (cube->batch_count <= 0) {
        return;
    }

    surface_blend_table = jfgSurfaceBlendTable();
    for (batch_idx = 0; (batch_idx < (s32)cube->batch_count) && (found == 0); batch_idx++) {
        const Wave4aPlayerJfgTrackBatchV2 *batch = &cube->batches[batch_idx];
        u32 batch_flags = batch->flags;
        s32 tri_idx;
        s32 tri_end;
        Wave4aPlayerJfgTrackVertexV3 *base_verts;

        if ((batch_flags & JFG_TRACK_BATCH_SKIP_MASK) != 0U) {
            continue;
        }

        tri_idx = (s32)batch->tri_start;
        tri_end = (s32)cube->batches[batch_idx + 1].tri_start;
        base_verts = &cube->verts[batch->vtx_base];

        for (; (tri_idx < tri_end) && (found == 0); tri_idx++) {
            u32 overlap_mask = cube->tri_masks[tri_idx] & compare_mask;
            const Wave4aPlayerJfgTrackTriV3 *tri;
            s16 min_y;
            s16 max_y;
            s32 k;

            if (((overlap_mask & 0xFFFFU) == 0U) || ((overlap_mask >> 16) == 0U)) {
                continue;
            }

            tri = &cube->tris[tri_idx];
            min_y = base_verts[tri->v_idx[0]].y;
            max_y = min_y;
            for (k = 1; k < 3; k++) {
                s16 vtx_y = base_verts[tri->v_idx[k]].y;

                if (vtx_y < min_y) {
                    min_y = vtx_y;
                } else if (max_y < vtx_y) {
                    max_y = vtx_y;
                }
            }

            if (((s32)max_y >= box_y_min) && (box_y_max >= (s32)min_y)) {
                if (mathXZInTri(
                        (s32)obj->pos.x,
                        (s32)obj->pos.z,
                        &base_verts[tri->v_idx[0]],
                        &base_verts[tri->v_idx[1]],
                        &base_verts[tri->v_idx[2]]
                    ) != 0) {
                    u32 surface_type = (batch_flags >> 22) & 7U;
                    f32 target_blend = 1.0f - surface_blend_table[surface_type];
                    f32 cur_blend = obj->light_state->blend_scale;

                    obj->light_state->blend_scale = cur_blend + ((target_blend - cur_blend) * gEngineStateVar_150);
                    found = 1;
                }
            }
        }
    }
}

s32 player_helper_16(
    OpaquePtr obj_raw,
    s16 *out_verts_raw,
    OpaquePtr out_normals_raw,
    s32 min_x_bits,
    f32 min_z,
    f32 max_x,
    f32 max_z
) {
    JfgJetpackObj *obj = obj_raw;
    JfgJetpackAnimState *anim_state = obj->anim_state;
    JfgJetpackModelInst *model_inst = obj->model_slots[anim_state->model_idx];
    JfgJetpackModelDef *model_def = model_inst->model_def;
    JfgModelPlaneSource *plane_src = (model_inst->plane_src != NULL)
        ? model_inst->plane_src
        : model_def->default_plane_src;
    OpaquePtr out_verts_opaque = out_verts_raw;
    JfgShadowOutTri *out_tris = out_verts_opaque;
    Vec4f *out_normals = out_normals_raw;
    Mtx44 *inv_mtx = jfgAnimMtxSlot(anim_state, 0U);
    Mtx44 *fwd_mtx = jfgAnimMtxSlot(anim_state, (u32)(2U * sizeof(Mtx44)));
    f32 min_x = jfgBitsToF32((u32)min_x_bits);
    s32 hit_count = 0;
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < (s32)model_def->batch_count; batch_idx++) {
        const Wave4aPlayerJfgTrackBatchV2 *batch = &model_def->batches[batch_idx];
        s32 tri_idx;
        s32 tri_end;
        s32 vtx_base;

        if ((batch->flags & JFG_SHADOW_BATCH_SKIP_MASK) != 0U) {
            continue;
        }

        tri_idx = (s32)batch->tri_start;
        tri_end = (s32)model_def->batches[batch_idx + 1].tri_start;
        vtx_base = (s32)batch->vtx_base;

        for (; tri_idx < tri_end; tri_idx++) {
            u16 plane_idx = plane_src->tri_planes[tri_idx].plane_idx;
            Vec4f plane_nrm;

            matrixTransposeVectorMultiply(inv_mtx, &plane_src->planes[plane_idx], &plane_nrm);
            if ((plane_nrm.y * obj->scale) > JFG_SHADOW_NORMAL_THRESHOLD) {
                Vec4f tri_verts[3];
                s32 k;

                for (k = 0; k < 3; k++) {
                    const Wave4aPlayerJfgTrackVertexV3 *vtx = &model_inst->verts[vtx_base + (s32)model_def->tris[tri_idx].v_idx[k]];

                    mathMtxXFMF(
                        fwd_mtx,
                        (f32)vtx->x,
                        (f32)vtx->y,
                        (f32)vtx->z,
                        &tri_verts[k].x,
                        &tri_verts[k].y,
                        &tri_verts[k].z
                    );
                }

                if (shadowBoxPolyOverlap(min_x, min_z, max_x, max_z, 3, tri_verts) != 0) {
                    for (k = 0; k < 3; k++) {
                        out_tris[hit_count].v[k].x = (s16)(s32)tri_verts[k].x;
                        out_tris[hit_count].v[k].y = (s16)(s32)tri_verts[k].y;
                        out_tris[hit_count].v[k].z = (s16)(s32)tri_verts[k].z;
                    }
                    out_normals[hit_count].x = plane_nrm.x * obj->scale;
                    out_normals[hit_count].y = plane_nrm.y * obj->scale;
                    out_normals[hit_count].z = plane_nrm.z * obj->scale;
                    out_normals[hit_count].w = plane_nrm.w * obj->scale;
                    hit_count++;
                }
            }
        }
    }

    return hit_count;
}

void freeLights(void) {
    if (gEngineDataVar_96 != 0) {
        /* TODO: game_api.h types mmFree(void); binary passes gEngineDataVar_96 in $a0. */
        mmFree();
        gEngineDataVar_96 = 0;
        gEngineDataVar_97 = 0;
    }
    if (gEngineStateVar_151 != 0) {
        /* TODO: game_api.h types mmFree(void); binary passes gEngineStateVar_151 in $a0. */
        mmFree();
        gEngineStateVar_151 = 0;
    }
    if (gEngineDataVar_98 != 0) {
        /* TODO: game_api.h types mmFree(void); binary passes gEngineDataVar_98 in $a0. */
        mmFree();
        gEngineDataVar_98 = 0;
    }
    gEngineDataVar_95 = 0;
    gEngineDataVar_94 = 0;
}

void setupLights(s32 max_lights, s32 unused1, s32 unused2) {
    OpaquePtr light_mem;
    OpaquePtr table_mem;
    OpaquePtr aux_mem;
    OpaquePtr pool_mem;
    JfgDynamicLight **ptrs;
    JfgDynamicLight *pool;
    s32 i;

    (void)unused1;
    (void)unused2;

    freeLights();
    gEngineDataVar_94 = max_lights;
    light_mem = mmAlloc(max_lights * JFG_LIGHT_SLOT_STRIDE_N64, JFG_LIGHT_ALLOC_TAG);
    table_mem = mmAlloc((gEngineDataVar_94 << 9) + JFG_LIGHT_TABLE_STRIDE, JFG_LIGHT_ALLOC_TAG);
    jfgSetLightTablePool(table_mem);
    aux_mem = mmAlloc(JFG_LIGHT_AUX_BUF_SIZE, JFG_LIGHT_ALLOC_TAG);
    jfgSetLightAuxBuffer(aux_mem);

    pool_mem = jfgLightPoolByteOffset(light_mem, gEngineDataVar_94 * JFG_LIGHT_PTR_STRIDE_N64);
    jfgSetLightPtrTable(light_mem);
    jfgSetLightPoolBase(pool_mem);

    ptrs = jfgLightPtrTable();
    pool = jfgLightPoolBase();
    for (i = 0; i < gEngineDataVar_94; i++) {
        ptrs[i] = &pool[i];
        pool[i].light_table = jfgLightTableSlot(table_mem, i);
    }

    lightCreateLightTable(0xFF, 0xFF, 0xFF, jfgLightTablePool());
}

void player_helper_17(OpaquePtr light_raw) {
    JfgDynamicLight *light = light_raw;

    if ((light->flags & JFG_LIGHT_FLAG_NO_TRACK) == 0U) {
        f32 radius = light->radius;
        s32 intensity = (s32)light->intensity;

        light->track_light = trackLightAdd(
            light->pos.x,
            light->pos.y,
            light->pos.z,
            radius * JFG_TRACK_LIGHT_INNER_SCALE,
            radius * gEngineDataVar_639,
            ((s32)light->r * intensity) >> 8,
            ((s32)light->g * intensity) >> 8,
            ((s32)light->b * intensity) >> 8
        );
    } else {
        light->track_light = NULL;
    }
}

OpaquePtr addRomdefLight(s32 unused_param, OpaquePtr romdef_raw) {
    const JfgRomdefLightDesc *romdef = romdef_raw;
    JfgDynamicLight *light = NULL;

    (void)unused_param;

    if (gEngineDataVar_95 < gEngineDataVar_94) {
        JfgDynamicLight **ptrs = jfgLightPtrTable();

        light = ptrs[gEngineDataVar_95];
        gEngineDataVar_95++;

        light->type = (u8)((romdef->type_and_falloff >> 4) & 0x0FU);
        light->falloff_mode = (u8)(romdef->type_and_falloff & 0x0FU);
        if ((romdef->flags_0B & JFG_LIGHT_ROMDEF_TYPE_MASK) == JFG_LIGHT_ROMDEF_TYPE_SPOT) {
            light->type = JFG_LIGHT_TYPE_SPOT;
        }
        light->dirty_flags = JFG_LIGHT_DIRTY_ALL;
        light->id = 0U;
        light->flags = (u8)(~romdef->inactive_mask & JFG_LIGHT_ROMDEF_ACTIVE_MASK);
        light->joint_idx = -1;
        light->offset.x = 0.0f;
        light->offset.y = 0.0f;
        light->offset.z = 0.0f;
        light->parent_obj = NULL;
        light->pos.x = (f32)romdef->pos_x;
        light->pos.y = (f32)romdef->pos_y;
        light->pos.z = (f32)romdef->pos_z;

        setLightRadiusAndColor(
            light,
            (f32)romdef->radius,
            (f32)romdef->cylinder_height,
            romdef->r,
            romdef->g,
            romdef->b,
            romdef->intensity
        );

        light->colour_cycle.table = NULL;
        if ((s32)romdef->cycle_slot < JFG_LIGHT_LEVEL_CYCLE_SLOTS) {
            const JfgLightLevelHeader *level_hdr = jfgGetLightLevelHeader();
            s16 cycle_id = level_hdr->light_cycle_ids[romdef->cycle_slot];

            if (cycle_id != -1) {
                initColourCycle(&light->colour_cycle, (s32)cycle_id);
            }
        }

        light->rot_x = romdef->rot_x;
        light->rot_vel_x = romdef->rot_vel_x;
        light->rot_y = romdef->rot_y;
        light->rot_vel_y = romdef->rot_vel_y;
        player_helper_17(light);
        player_helper_18(light, 0);
    }

    return light;
}

OpaquePtr addObjectLight(s32 obj_addr, OpaquePtr desc_raw) {
    JfgJetpackObj *parent_obj = jfgObjFromWord(obj_addr);
    const JfgObjectLightDesc *desc = desc_raw;
    JfgDynamicLight *light = NULL;

    if (gEngineDataVar_95 < gEngineDataVar_94) {
        JfgDynamicLight **ptrs = jfgLightPtrTable();

        light = ptrs[gEngineDataVar_95];
        gEngineDataVar_95++;

        light->type = desc->type;
        light->dirty_flags = JFG_LIGHT_DIRTY_ALL;
        light->falloff_mode = desc->falloff_mode;
        light->flags = desc->flags;
        light->id = desc->id;
        light->joint_idx = (s16)desc->joint_idx;
        light->offset.x = (f32)desc->offset_x;
        light->offset.y = (f32)desc->offset_y;
        light->parent_obj = parent_obj;
        light->pos.x = light->offset.x;
        light->pos.y = light->offset.y;
        light->offset.z = (f32)desc->offset_z;
        light->pos.z = light->offset.z;

        setLightRadiusAndColor(
            light,
            (f32)desc->radius,
            (f32)desc->cylinder_height,
            desc->r,
            desc->g,
            desc->b,
            desc->intensity
        );

        if (desc->colour_cycle_id != -1) {
            initColourCycle(&light->colour_cycle, (s32)desc->colour_cycle_id);
        } else {
            light->colour_cycle.table = NULL;
        }

        light->rot_vel_x = 0;
        light->rot_x = (s16)((u32)desc->rot_x_hi << 8);
        light->rot_vel_y = 0;
        light->rot_y = (s16)((u32)desc->rot_y_hi << 8);
        player_helper_17(light);
        player_helper_18(light, 0);
    }

    return light;
}

void turnLightOff(OpaquePtr light_raw) {
    JfgDynamicLight *light = light_raw;

    light->flags &= (u8)(~JFG_LIGHT_FLAG_ENABLED);
}

void turnLightOn(OpaquePtr light_raw) {
    JfgDynamicLight *light = light_raw;

    light->flags |= JFG_LIGHT_FLAG_ENABLED;
}

void toggleLight(OpaquePtr light_raw) {
    JfgDynamicLight *light = light_raw;

    light->flags ^= JFG_LIGHT_FLAG_ENABLED;
}

void changeLightColour(OpaquePtr light_raw, s8 r, s8 g, s8 b) {
    JfgDynamicLight *light = light_raw;

    light->r = (u8)r;
    light->g = (u8)g;
    light->b = (u8)b;
    light->dirty_flags |= JFG_LIGHT_DIRTY_COLOR;
    light->colour_cycle.table = NULL;
}

void changeLightColourCycle(s32 light_addr) {
    /* TODO: game_api.h types arg0 as s32 instead of OpaquePtr. */
    JfgDynamicLight *light = jfgLightFromWord(light_addr);

    initColourCycle(&light->colour_cycle, 0);
}

s32 changeLightIntensity(OpaquePtr light_raw, s32 intensity) {
    JfgDynamicLight *light = light_raw;
    u8 clamped = (u8)((u32)intensity & 0xFFU);

    light->intensity = clamped;
    light->intensity_f = (f32)clamped;
    if (light->track_light != NULL) {
        light->dirty_flags |= JFG_LIGHT_DIRTY_COLOR;
    }
    return 0;
}
