/* Shadow vertex height projection and dynamic object/scene lighting calculation functions. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b10.h"

void shadowMakeYs(s32 count_a, OpaquePtr verts_a_raw, s32 *counts_b, OpaquePtr verts_b_raw) {
    JfgShadowVertPlane *verts_a = verts_a_raw;
    JfgShadowSlab *slabs = verts_b_raw;
    s32 idx;
    s32 slab_idx;

    for (idx = 0; idx < count_a; idx++) {
        const JfgShadowPlane *plane = shadowPlaneFromWord(verts_a[idx].plane_word);
        verts_a[idx].y = -((verts_a[idx].x * plane->a) + plane->d + (verts_a[idx].z * plane->c)) / plane->b;
    }

    for (slab_idx = 0; slab_idx < JFG_SHADOW_SLAB_COUNT; slab_idx++) {
        s32 count = counts_b[slab_idx];
        JfgShadowVertPlaneExt *verts_b = slabs[slab_idx].verts;

        for (idx = 0; idx < count; idx++) {
            const JfgShadowPlane *plane = shadowPlaneFromWord(verts_b[idx].plane_word);
            verts_b[idx].y = -((verts_b[idx].x * plane->a) + plane->d + (verts_b[idx].z * plane->c)) / plane->b;
        }
    }
}

void lightUpdateLights(s32 frame_delta) {
    s32 light_idx;

    for (light_idx = 0; light_idx < gEngineDataVar_95; light_idx++) {
        OpaquePtr *lights = lightGetArray();
        player_helper_18(lights[light_idx], frame_delta);
    }
}

s32 lightGetLights(s32 *out_count) {
    *out_count = gEngineDataVar_95;
    return gEngineDataVar_96;
}

OpaquePtr lightGetStrongestEffect(f32 x, f32 y, f32 z) {
    OpaquePtr *lights = lightGetArray();
    f32 best_effect = 0.0f;
    JfgLightSource *best_light = NULL;
    s32 light_idx;

    for (light_idx = gEngineDataVar_95 - 1; light_idx >= 0; light_idx--) {
        JfgLightSource *light = lights[light_idx];

        if (light != NULL) {
            f32 dx = x - light->pos.x;
            f32 dy = y - light->pos.y;
            f32 dz = z - light->pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if (dist_sq < light->radius_sq) {
                f32 effect = (1.0f - (sqrtf(dist_sq) * light->inv_radius)) * light->intensity;

                if (best_effect < effect) {
                    best_effect = effect;
                    best_light = light;
                }
            }
        }
    }

    return best_light;
}

void lightUpdateObjects(void) {
    s32 obj_idx = 0;
    s32 obj_end = 0;
    JfgShadowEntity **obj_list = shadowGetObjList(&obj_idx, &obj_end);
    JfgShadowLevel *level = shadowGetLevel();
    s32 use_overlay_light = (level->light_mode_6B != 0);

    while (obj_idx < obj_end) {
        JfgShadowEntity *obj = obj_list[obj_idx];
        JfgObjLightState *light_state = obj->light_state;

        obj_idx++;
        if ((light_state != NULL) && (obj->obj_def->skip_lighting == 0) && (obj->queued_for_removal == 0U)) {
            if (use_overlay_light != 0) {
                lightInvokeObjectCallback(obj, light_state);
            } else {
                player_helper_19(obj, light_state);
            }
        }
    }
}

f32 lightDistanceCalc(f32 intensity, f32 dist, f32 inv_radius, s32 falloff_mode) {
    f32 norm_dist = dist * inv_radius;
    f32 factor = norm_dist;
    f32 cos_val;
    f32 inv_dist;

    switch ((JfgLightFalloffMode)falloff_mode) {
    case JFG_LIGHT_FALLOFF_LINEAR:
        factor = 1.0f - norm_dist;
        break;
    case JFG_LIGHT_FALLOFF_SQRT:
        factor = 1.0f - sqrtf(norm_dist);
        break;
    case JFG_LIGHT_FALLOFF_COS:
        factor = Cosf((s32)(norm_dist * JFG_LIGHT_COS_ANGLE_SCALE));
        break;
    case JFG_LIGHT_FALLOFF_COS_SQ:
        cos_val = Cosf((s32)(norm_dist * JFG_LIGHT_COS_ANGLE_SCALE));
        factor = cos_val * cos_val;
        break;
    case JFG_LIGHT_FALLOFF_INV_SQ:
        inv_dist = 1.0f - norm_dist;
        factor = inv_dist * inv_dist;
        break;
    }

    return intensity * factor;
}

f32 lightDirectionCalc(f32 nx, f32 ny, f32 nz, f32 lx, f32 ly, f32 lz, f32 dist) {
    if (dist > 0.0f) {
        f32 inv_dist = 1.0f / dist;
        f32 dot = (lx * inv_dist * nx) + (ly * inv_dist * ny) + (lz * inv_dist * nz);

        if (dot < 0.0f) {
            return 0.0f;
        }
        return dot;
    }
    return 1.0f;
}

void lightObject(OpaquePtr obj_raw, OpaquePtr inst_raw, OpaquePtr light_state_raw, s32 *mtx_raw) {
    JfgShadowEntity *obj = obj_raw;
    JfgLightModelInst *inst = inst_raw;
    JfgLightModelDef *model_def = inst->model_def;
    JfgObjLightState *light_state = light_state_raw;
    Mtx44 local_mtx;
    s32 bone_count;

    if ((light_state == NULL) && (model_def->enviro_map == NULL)) {
        return;
    }

    bone_count = (s32)model_def->bone_count;
    if (bone_count <= 0) {
        if (mtx_raw == NULL) {
            matrixScaleRpyXyzBuild(&obj->xfm, &local_mtx);
            mtx_raw = lightMtxToS32Ptr(&local_mtx);
        }
        bone_count = 1;
    }

    if (light_state != NULL) {
        JfgObjLightEntry *primary = &light_state->entries[0];
        f32 scale = light_state->intensity_scale;
        u8 saved_max = 0;
        u8 saved_min = 0;
        u8 saved_diff = 0;
        s32 saved_shift_val = 0;
        s32 light_count;

        if (scale != 1.0f) {
            s32 scaled_max;
            s32 scaled_min;
            u8 scaled_diff;

            saved_max = primary->max_intensity;
            saved_min = primary->min_intensity;
            saved_diff = primary->diff_intensity;
            saved_shift_val = primary->diffuse_shift_val;

            scaled_max = (s32)((f32)saved_max * scale);
            primary->max_intensity = (u8)scaled_max;
            scaled_min = (s32)((f32)saved_min * light_state->intensity_scale);
            scaled_diff = (u8)(scaled_max - scaled_min);
            primary->diff_intensity = scaled_diff;
            primary->diffuse_shift_val = ((s32)scaled_diff & JFG_LIGHT_BYTE_MASK) << primary->shift;
            primary->min_intensity = (u8)scaled_min;
        }

        light_count = (s32)light_state->light_count;
        if (light_count > 0) {
            lightMakeJointPositions(light_count, primary, bone_count, mtx_raw, lightGetJointPosBuf());
            light_count = (s32)light_state->light_count;

            if (light_count == 1) {
                lightSingleLight(inst->vtx_ptr, model_def->light_cmds, primary, gEngineDataVar_98, model_def->color_table);
            } else if (light_count == 2) {
                /* TODO: binary passes primary, secondary, and color_table in stack args 4..6; game_api.h types lightTwoLights(s32, s32 *, s32, s32). */
                lightTwoLights(inst->vtx_ptr, model_def->light_cmds, gEngineDataVar_98, bone_count);
            } else {
                lightMultiLight(inst->vtx_ptr, model_def->light_cmds, primary, model_def->color_table, gEngineDataVar_98, bone_count, light_count);
            }
        }

        if (light_state->intensity_scale != 1.0f) {
            primary->max_intensity = saved_max;
            primary->min_intensity = saved_min;
            primary->diff_intensity = saved_diff;
            primary->diffuse_shift_val = saved_shift_val;
        }
    }

    if (model_def->enviro_map != NULL) {
        const JfgLightCamera *cam = lightGetCamera();
        Vec3f cam_delta;

        cam_delta.x = cam->pos.x - obj->xfm.pos.x;
        cam_delta.y = cam->pos.y - obj->xfm.pos.y;
        cam_delta.z = cam->pos.z - obj->xfm.pos.z;
        lightMakeJointPositions(1, &cam_delta, bone_count, mtx_raw, lightGetJointPosBuf());
        lightEnviroMap(model_def->geom_20, model_def->enviro_map, model_def->color_table, gEngineDataVar_98);
    }
}

void lightDefaultObjectLight(s32 intensity_a, s32 intensity_b, s16 pitch, s16 yaw, s32 shift) {
    lightSetObjectLight(&gEngineStateVar_152, intensity_a, intensity_b, pitch, yaw, shift);
}

void lightSetObjectLight(s32 *light_entry_raw, s32 intensity_a, s32 intensity_b, s16 pitch, s16 yaw, s32 shift) {
    OpaquePtr entry_opaque = light_entry_raw;
    JfgObjLightEntry *entry = entry_opaque;
    u8 low_val = (u8)(intensity_a & JFG_LIGHT_BYTE_MASK);
    u8 high_val = (u8)(intensity_b & JFG_LIGHT_BYTE_MASK);
    u8 min_val = low_val;
    u8 diff_val;
    Vec3s angles;
    Vec3f dir;

    shift &= JFG_LIGHT_SHIFT_MASK;
    if (high_val < low_val) {
        min_val = high_val;
    }

    entry->min_intensity = min_val;
    entry->max_intensity = high_val;
    diff_val = (u8)(high_val - min_val);
    entry->diff_intensity = diff_val;
    entry->diffuse_shift_val = ((s32)diff_val & JFG_LIGHT_BYTE_MASK) << shift;
    entry->shift = (u8)shift;
    entry->max_dot_threshold = (1 << (8 - shift)) << 6;
    entry->pitch = pitch;
    entry->yaw = yaw;

    angles.x = yaw;
    angles.y = pitch;
    angles.z = 0;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    mathOneFloatRPY(&angles.x, &dir);

    entry->dir = dir;
    entry->light_ptr_or_id = gEngineStateVar_151;
}
