/* Clone shadow projection matrix setup, multi-light sorting, and bounding-sphere extent calculation. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b30.h"

static void jfgComputeLightAngles(const JfgCloneSceneLight *light, s16 *out_yaw, s16 *out_pitch) {
    f32 dx = light->dir.x;
    f32 dy = light->dir.y;
    f32 dz = light->dir.z;

    *out_yaw = (s16)Arctanf(-dx, -dz);
    *out_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));
}

static void jfgSortLightSlotsByIntensity(JfgCloneShadowSlot **slot_ptrs, s32 slot_count) {
    s32 pass = 0;

    for (pass = 0; pass < (slot_count - 1); pass++) {
        s32 idx = 0;
        s32 limit = slot_count - 1 - pass;

        for (idx = 0; idx < limit; idx++) {
            u8 inten_cur = slot_ptrs[idx]->light_40->intensity_15;
            u8 inten_next = slot_ptrs[idx + 1]->light_40->intensity_15;

            if (inten_cur < inten_next) {
                JfgCloneShadowSlot *swap = slot_ptrs[idx];

                slot_ptrs[idx] = slot_ptrs[idx + 1];
                slot_ptrs[idx + 1] = swap;
            }
        }
    }
}

static f32 jfgComputeProjectedShadowExtent(
    JfgCloneOwnerObj *owner,
    JfgCloneShadow *shadow,
    JfgCloneModelInst *model_inst,
    JfgCloneModelData *model_data,
    JfgCloneShadowSlot **slot_ptrs,
    s32 slot_count
) {
    f32 min_x = JFG_CLONE_BOUNDS_INIT_MIN;
    f32 max_x = JFG_CLONE_BOUNDS_INIT_MAX;
    f32 min_z = JFG_CLONE_BOUNDS_INIT_MIN;
    f32 max_z = JFG_CLONE_BOUNDS_INIT_MAX;
    s32 slot_idx = 0;
    f32 abs_min_x = 0.0f;
    f32 abs_min_z = 0.0f;

    for (slot_idx = 0; slot_idx < slot_count; slot_idx++) {
        Mtx44 cat_mtx;
        s32 sph_idx = 0;

        mathMtxCatF(&shadow->shadow_mtx_6C, &slot_ptrs[slot_idx]->mtx, &cat_mtx);
        for (sph_idx = 0; sph_idx < (s32)model_data->sphere_count_2F; sph_idx++) {
            const Vec3f *center = &model_inst->sphere_centers_70[sph_idx];
            f32 radius = model_data->spheres_38[sph_idx].radius_08 * owner->scale_08;
            f32 xfm_x = 0.0f;
            f32 xfm_y = 0.0f;
            f32 xfm_z = 0.0f;

            mathMtxXFMF(&cat_mtx, center->x, center->y, center->z, &xfm_x, &xfm_y, &xfm_z);

            if ((xfm_x + radius) > max_x) {
                max_x = xfm_x + radius;
            }
            if ((xfm_x - radius) < min_x) {
                min_x = xfm_x - radius;
            }
            if ((xfm_z + radius) > max_z) {
                max_z = xfm_z + radius;
            }
            if ((xfm_z - radius) < min_z) {
                min_z = xfm_z - radius;
            }
        }
    }

    abs_min_x = (min_x < 0.0f) ? -min_x : min_x;
    abs_min_z = (min_z < 0.0f) ? -min_z : min_z;
    if (max_x < abs_min_x) {
        max_x = abs_min_x;
    }
    if (max_z < abs_min_z) {
        max_z = abs_min_z;
    }

    return ((max_z < max_x) ? max_x : max_z) + JFG_CLONE_BOUNDS_PAD;
}

static s32 jfgSetupLitShadowSlots(
    JfgCloneOwnerObj *owner,
    JfgCloneShadow *shadow,
    const JfgShadowLevelInfo *level,
    JfgCloneShadowSlot *slots,
    JfgCloneShadowSlot **slot_ptrs
) {
    JfgCloneLightList *light_list = owner->light_list_54;
    s16 angles[2] = { 0, 0 };
    s32 slot_count = 0;

    if ((light_list != NULL) && (light_list->light_count_0E >= 2)) {
        s32 idx = 0;
        s32 max_lights = 0;

        for (idx = 1; idx < (s32)light_list->light_count_0E; idx++) {
            slots[slot_count].light_40 = &light_list->lights_30[slot_count];
            slot_ptrs[slot_count] = &slots[slot_count];
            slot_count++;
        }

        if (slot_count > 1) {
            jfgSortLightSlotsByIntensity(slot_ptrs, slot_count);
        }

        max_lights = (s32)shadow->max_lights_0D;
        if (max_lights < slot_count) {
            slot_count = max_lights;
        }

        if (slot_count != 0) {
            const JfgCloneSceneLight *primary_light = slot_ptrs[0]->light_40;
            s16 light_yaw = 0;
            s16 light_pitch = 0;
            u8 primary_intensity = primary_light->intensity_15;
            u8 ambient = level->ambient_level_DE;
            s32 pass_intensity = 0;

            jfgComputeLightAngles(primary_light, &light_yaw, &light_pitch);
            if (primary_intensity < ambient) {
                f32 blend = (1.0f / (f32)ambient) * (f32)primary_intensity;

                angles[0] = dAngle(level->default_light_yaw_D4, light_yaw, blend);
                angles[1] = dAngle(level->default_light_pitch_D6, light_pitch, blend);
                angles[0] = dAngle(angles[0], shadow->yaw_B4, blend);
                angles[1] = dAngle(angles[1], shadow->pitch_B6, blend);
                shadow->yaw_B4 = angles[0];
                shadow->pitch_B6 = angles[1];
                pass_intensity = (s32)level->ambient_level_DE;
            } else {
                angles[0] = light_yaw;
                angles[1] = light_pitch;
                shadow->yaw_B4 = light_yaw;
                shadow->pitch_B6 = light_pitch;
                pass_intensity = (s32)primary_intensity;
            }
            jfgCloneShadowStep2(angles, pass_intensity, slot_ptrs[0]);

            for (idx = 1; idx < slot_count; idx++) {
                const JfgCloneSceneLight *extra_light = slot_ptrs[idx]->light_40;

                jfgComputeLightAngles(extra_light, &angles[0], &angles[1]);
                jfgCloneShadowStep2(angles, (s32)extra_light->intensity_15, slot_ptrs[idx]);
            }
        }
    } else if (level->ambient_level_DE > 0U) {
        angles[0] = level->default_light_yaw_D4;
        angles[1] = level->default_light_pitch_D6;
        shadow->yaw_B4 = angles[0];
        shadow->pitch_B6 = angles[1];
        slot_ptrs[0] = &slots[0];
        slot_count = 1;
        jfgCloneShadowStep2(angles, (s32)level->ambient_level_DE, &slots[0]);
    }

    return slot_count;
}

s32 cloneShadowCreate(OpaquePtr obj_raw, s32 use_lights, s32 unused_param) {
    JfgCloneOwnerObj *owner = obj_raw;
    JfgCloneShadow *shadow = owner->shadow_link_50->shadow_1C;
    JfgCloneModelInst *model_inst = shadow->model_inst_60;
    JfgCloneModelData *model_data = NULL;
    JfgShadowLevelInfo *level = NULL;
    JfgCloneShadowSlot *slots = jfgGetCloneShadowSlots();
    JfgCloneShadowSlot *slot_ptrs[JFG_CLONE_SHADOW_MAX_SLOTS] = { NULL };
    s32 slot_count = 0;
    JfgTransform shadow_xfm;
    Mtx44 scale_mtx;
    f32 shadow_scale = 0.0f;

    (void)unused_param;

    if (model_inst->skip_shadow_0A != 0) {
        s8 task_idx = 0;
        JfgCloneShadow **task_queue = jfgGetCloneTaskQueue();

        if (shadow->dl_end_30 == NULL) {
            return 0;
        }
        shadow->task_state_B9 = JFG_CLONE_SHADOW_TASK_PENDING;
        cloneTaskActive = 1;
        task_idx = jfgGetCloneTaskCount();
        task_queue[task_idx] = shadow;
        jfgSetCloneTaskCount((s8)(task_idx + 1));
        return 1;
    }

    model_data = model_inst->model_data_00;
    level = jfgGetShadowLevelInfo();

    if (use_lights != 0) {
        slot_count = jfgSetupLitShadowSlots(owner, shadow, level, slots, slot_ptrs);
    } else {
        if (level->ambient_level_DE == 0U) {
            return 0;
        }
        slot_ptrs[0] = &slots[0];
        slot_count = 1;
        gMod004_clonesetupshadow_bss_2 = (s32)level->ambient_level_DE;
        slots[0].intensity_44 = (s32)level->ambient_level_DE;
        matrixID(&slots[0].mtx);
        slots[0].mtx.m[1][1] = 0.0f;
    }

    memset(&shadow_xfm, 0, sizeof(shadow_xfm));
    shadow_xfm.pos.x = -owner->pos_0C.x;
    shadow_xfm.pos.y = -owner->pos_0C.y;
    shadow_xfm.pos.z = -owner->pos_0C.z;
    matrixXyzYprBuild(&shadow_xfm, &shadow->shadow_mtx_6C);

    if (shadow->size_mode_BA == JFG_CLONE_SIZE_MODE_RADIUS) {
        shadow_scale = owner->obj_def_40->shadow_radius_5C * owner->scale_08;
    } else if (shadow->size_mode_BA == JFG_CLONE_SIZE_MODE_SPHERES) {
        f32 half_extent = jfgComputeProjectedShadowExtent(
            owner,
            shadow,
            model_inst,
            model_data,
            slot_ptrs,
            slot_count
        );
        f32 prev_diam = shadow->cached_diam_B0;
        f32 new_diam = 2.0f * half_extent;
        f32 pct_diff = ((100.0f / prev_diam) * new_diam) - 100.0f;

        if ((pct_diff > -JFG_CLONE_DIAM_PCT_TOLERANCE) &&
            (pct_diff < JFG_CLONE_DIAM_PCT_TOLERANCE)) {
            new_diam = prev_diam;
        } else {
            shadow->cached_diam_B0 = new_diam;
        }
        shadow_scale = JFG_CLONE_TEX_WORLD_SIZE / new_diam;
        shadow->scale_00 = gMod004_clonesetupshadow_data_8 * new_diam;
    } else if (shadow->size_mode_BA == JFG_CLONE_SIZE_MODE_FIXED) {
        shadow_scale = shadow->fixed_scale_AC;
    }

    matrixID(&scale_mtx);
    scale_mtx.m[0][0] = shadow_scale;
    scale_mtx.m[1][1] = shadow_scale;
    scale_mtx.m[2][2] = shadow_scale;
    mathMtxCatF(&shadow->shadow_mtx_6C, &scale_mtx, &shadow->shadow_mtx_6C);

    jfgCloneShadowStep1(owner, slot_ptrs, slot_count);
    return 1;
}
