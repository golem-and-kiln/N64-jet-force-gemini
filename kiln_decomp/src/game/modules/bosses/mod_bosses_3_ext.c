/* Mantis rock projectile lifecycle and Mizar boss setup, tilt list, and dynamic lighting. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b03.h"

static void mantisRockShatter(JfgBossObject *rock_obj, s32 fragment_count) {
    JfgMantisRockFragSetup frag_setup;
    s32 yaw_step = 0;
    s32 yaw_base;
    s32 i;

    if (fragment_count > 0) {
        yaw_step = 0x10000 / fragment_count;
    }

    frag_setup.type_id = JFG_MANTIS_ROCK_FRAG_TYPE;
    frag_setup.size_flags = 0U;
    frag_setup.pos_x = (s16)(s32)rock_obj->pos.x;
    frag_setup.pos_y = (s16)(s32)rock_obj->pos.y;
    frag_setup.pos_z = (s16)(s32)rock_obj->pos.z;
    frag_setup.life_ticks = JFG_MANTIS_ROCK_FRAG_LIFE;
    frag_setup.scale = JFG_MANTIS_ROCK_FRAG_SCALE;
    frag_setup.param_1C = JFG_MANTIS_ROCK_FRAG_PARAM;
    frag_setup.reserved_1D[0] = 0U;
    frag_setup.reserved_1D[1] = 0U;
    frag_setup.reserved_1D[2] = 0U;
    frag_setup.owner_arg = 0;

    yaw_base = yaw_step * (fragment_count - 1);
    for (i = fragment_count - 1; i >= 0; i--) {
        JfgBossObject *frag_obj;

        frag_setup.yaw = (s16)(mathRnd(-JFG_MANTIS_ROCK_FRAG_YAW_RANGE, JFG_MANTIS_ROCK_FRAG_YAW_RANGE) + yaw_base);
        frag_setup.pitch = (s16)mathRnd(JFG_MANTIS_ROCK_FRAG_PITCH_MIN, JFG_MANTIS_ROCK_FRAG_PITCH_MAX);
        frag_setup.speed_a = (f32)mathRnd(JFG_MANTIS_ROCK_FRAG_SPEED_MIN, JFG_MANTIS_ROCK_FRAG_SPEED_MAX) *
                             gMod067_mantismissilefree_data_44;
        frag_setup.speed_b = (f32)mathRnd(JFG_MANTIS_ROCK_FRAG_SPEED_MIN, JFG_MANTIS_ROCK_FRAG_SPEED_MAX) *
                             gMod067_mantismissilefree_data_43;

        frag_obj = jfgBossSetupDebrisObj(&frag_setup.type_id);
        if (frag_obj != NULL) {
            frag_obj->setup_ptr = NULL;
        }
        yaw_base -= yaw_step;
    }

    jfgBossPlaySfxXYZ(JFG_MANTIS_ROCK_SFX_SHATTER, rock_obj->pos, 4U);
    objFreeObject(rock_obj);
}

static JfgMizarLightEntry *mizarSelectLightSlot(JfgMizarLightState *light_state, s32 intensity) {
    s16 cur_count = light_state->light_count;

    if (cur_count < JFG_MIZAR_LIGHT_MAX_SLOTS) {
        light_state->light_count = (s16)(cur_count + 1);
        return &light_state->entries[cur_count];
    }

    {
        JfgMizarLightEntry *weakest = &light_state->entries[1];
        u8 min_intensity = weakest->max_intensity;
        s32 slot_idx;

        for (slot_idx = 2; slot_idx < JFG_MIZAR_LIGHT_MAX_SLOTS; slot_idx++) {
            u8 slot_intensity = light_state->entries[slot_idx].max_intensity;

            if (slot_intensity < min_intensity) {
                weakest = &light_state->entries[slot_idx];
                min_intensity = slot_intensity;
            }
        }

        if ((s32)weakest->max_intensity >= intensity) {
            return NULL;
        }
        return weakest;
    }
}

static void mizarFindClosestBBoxCorner(
    const JfgBossObject *obj,
    const JfgBossModelDef *model_def,
    const Vec3f *light_pos,
    Vec3f *out_pt
) {
    f32 scale = obj->scale;
    f32 min_x = obj->pos.x + ((f32)model_def->bbox_min_x * scale);
    f32 min_y = obj->pos.y + ((f32)model_def->bbox_min_y * scale);
    f32 min_z = obj->pos.z + ((f32)model_def->bbox_min_z * scale);
    f32 max_x = obj->pos.x + ((f32)model_def->bbox_max_x * scale);
    f32 max_y = obj->pos.y + ((f32)model_def->bbox_max_y * scale);
    f32 max_z = obj->pos.z + ((f32)model_def->bbox_max_z * scale);
    Vec3f corners[JFG_MIZAR_BBOX_CORNER_COUNT];
    Vec3f best_pt;
    f32 best_dist_sq = JFG_MIZAR_LIGHT_DIST_INIT;
    s32 i;

    corners[0].x = min_x;
    corners[0].y = min_y;
    corners[0].z = min_z;
    corners[1].x = max_x;
    corners[1].y = min_y;
    corners[1].z = min_z;
    corners[2].x = max_x;
    corners[2].y = min_y;
    corners[2].z = max_z;
    corners[3].x = min_x;
    corners[3].y = min_y;
    corners[3].z = max_z;
    corners[4].x = min_x;
    corners[4].y = max_y;
    corners[4].z = min_z;
    corners[5].x = max_x;
    corners[5].y = max_y;
    corners[5].z = min_z;
    corners[6].x = max_x;
    corners[6].y = max_y;
    corners[6].z = max_z;
    corners[7].x = min_x;
    corners[7].y = max_y;
    corners[7].z = max_z;

    best_pt = corners[0];
    for (i = 0; i < JFG_MIZAR_BBOX_CORNER_COUNT; i++) {
        f32 dx = light_pos->x - corners[i].x;
        f32 dy = light_pos->y - corners[i].y;
        f32 dz = light_pos->z - corners[i].z;
        f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

        if (dist_sq < best_dist_sq) {
            best_pt = corners[i];
            best_dist_sq = dist_sq;
        }
    }

    *out_pt = best_pt;
}

void mantisrockInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgBossObject *rock_obj = obj_raw;
    const JfgMantisRockSetup *setup = setup_raw;
    JfgMantisRockState *state = rock_obj->state;
    u8 size_param;

    rock_obj->rot_x = setup->rot_x;
    rock_obj->rot_z = 0;
    rock_obj->rot_y = setup->rot_y;
    rock_obj->scale *= setup->scale;
    rock_obj->vel.z = -setup->speed;

    mathOneFloatPY(&rock_obj->rot_x, &rock_obj->vel);

    state->param_00 = setup->param_18;
    state->lifetime = (s16)(setup->life_param * 6);
    size_param = setup->size_param;
    state->hit_wall = 0U;
    state->size_param = size_param;

    jfgBossInitHit(
        rock_obj,
        (s16)(((s32)size_param & 0xFF) << 8),
        JFG_MANTIS_ROCK_HIT_SHAPE,
        JFG_MANTIS_ROCK_HIT_GROUP,
        0,
        0,
        0,
        JFG_MANTIS_ROCK_HIT_SCALE_XZ,
        JFG_MANTIS_ROCK_HIT_SCALE_Y,
        JFG_MANTIS_ROCK_HIT_MASS,
        JFG_MANTIS_ROCK_HIT_IMPULSE,
        JFG_MANTIS_ROCK_HIT_FLAGS
    );
}

void mantisrockControl(s16 *obj_rot_raw, s32 dt) {
    JfgBossObject *rock_obj = jfgBossObjFromS16(obj_rot_raw);
    Wave6aModsBossesJfgBossHitboxV2 *hitbox = rock_obj->hitbox;
    JfgMantisRockState *state = rock_obj->state;
    f32 dt_f = (f32)dt;
    s16 health = hitbox->health_06;
    Vec3f prev_pos;
    f32 poly_radius;
    JfgMizarIntersectHit intersect_hit;

    if (health <= 0) {
        explosionStart(
            JFG_MANTIS_ROCK_EXPLOSION_ID,
            (s16)(s32)rock_obj->pos.x,
            (s16)(s32)rock_obj->pos.y,
            (s16)(s32)rock_obj->pos.z,
            0x64,
            0
        );
        jfgBossPlaySfxXYZ(JFG_MANTIS_ROCK_SFX_EXPLODE, rock_obj->pos, 4U);
        objFreeObject(rock_obj);
        return;
    }

    if (state->hit_wall != 0U) {
        mantisRockShatter(rock_obj, (s32)health >> 8);
        return;
    }

    state->lifetime = (s16)(state->lifetime - dt);
    if ((state->lifetime < 0) || (hitbox->health_06 <= 0)) {
        objFreeObject(rock_obj);
        return;
    }

    rock_obj->rot_z = (s16)(rock_obj->rot_z + (dt << 10));
    prev_pos = rock_obj->pos;

    objMoveXYZ(rock_obj, rock_obj->vel.x * dt_f, rock_obj->vel.y * dt_f, rock_obj->vel.z * dt_f);

    poly_radius = hitbox->radius_24;
    trackMakePolylist(
        1.0f,
        &prev_pos,
        &rock_obj->pos,
        &poly_radius,
        JFG_MANTIS_ROCK_POLY_EXCLUDE,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (trackGetIntersect(jfgBossObjToS32(rock_obj), &prev_pos, &rock_obj->pos, poly_radius, 1U, &intersect_hit) != 0) {
        state->hit_wall = 1U;
    }

    rock_obj->runtime_flags = 1;
    partAdjustScaling(rock_obj->scale / rock_obj->obj_def->scale);
    partUpdateTriggers(rock_obj, dt);
}

void mizarSetup(s16 *obj_rot_raw, OpaquePtr setup_raw) {
    const JfgMizarSetup *setup = setup_raw;

    *obj_rot_raw = (s16)(((s32)setup->rot_x_u8) << 10);
}

void mizarAISetup(OpaquePtr ai_raw, OpaquePtr setup_raw) {
    JfgMizarAIState *ai_state = ai_raw;
    const JfgMizarAISetup *setup = setup_raw;

    ai_state->ai_param_00 = setup->param_0C;
    ai_state->ai_param_02 = setup->param_0A;
}

s32 mizarTiltList(s32 unused_arg) {
    (void)unused_arg;
    return jfgBossAddrToS32(&gMod068_mizarinit_bss_2);
}

void mizarLightUp(OpaquePtr obj_raw, OpaquePtr light_state_raw) {
    JfgMizarLightState *light_state = light_state_raw;
    JfgMizarLevelAmbient *level_hdr;
    JfgMizarLightSource **lights;
    s32 num_lights = 0;
    s32 best_ambient_boost = 0;
    s32 light_idx;
    u8 base_amb;
    s32 diff_amb;

    light_state->light_count = 1;
    level_hdr = jfgMizarGetLevel();
    lights = jfgMizarGetLights(&num_lights);

    for (light_idx = 0; light_idx < num_lights; light_idx++) {
        JfgMizarLightSource *light = lights[light_idx];
        f32 dx;
        f32 dy;
        f32 dz;
        s32 intensity;

        if (((light->flags & JFG_MIZAR_LIGHT_FLAG_ACTIVE) == 0U) || (light->intensity_byte == 0U)) {
            continue;
        }

        if (light->type != JFG_MIZAR_LIGHT_TYPE_DIR) {
            Vec3f target_pos;
            f32 dist_xz_sq;

            intensity = 0;
            mizarinit_step_1(obj_raw, light, &target_pos.x, &target_pos.y, &target_pos.z);

            dx = light->pos.x - target_pos.x;
            dy = light->pos.y - target_pos.y;
            dz = light->pos.z - target_pos.z;
            dist_xz_sq = (dx * dx) + (dz * dz);

            switch ((s32)light->type) {
            case JFG_MIZAR_LIGHT_TYPE_CYLINDER:
                if ((dist_xz_sq < light->radius_sq) &&
                    (light->min_y < target_pos.y) &&
                    (target_pos.y <= light->max_y)) {
                    intensity = (s32)lightDistanceCalc(
                        light->intensity,
                        sqrtf(dist_xz_sq),
                        light->inv_radius,
                        (s32)light->falloff_mode
                    );
                }
                break;

            case JFG_MIZAR_LIGHT_TYPE_SPOT:
            {
                f32 dist_sq = dist_xz_sq + (dy * dy);

                if (dist_sq < light->radius_sq) {
                    f32 dist = sqrtf(dist_sq);
                    f32 dir_dot = lightDirectionCalc(
                        light->dir.x,
                        light->dir.y,
                        light->dir.z,
                        dx,
                        dy,
                        dz,
                        dist
                    );

                    if (dir_dot > 0.0f) {
                        intensity = (s32)(lightDistanceCalc(
                            light->intensity,
                            dist,
                            light->inv_radius,
                            (s32)light->falloff_mode
                        ) * dir_dot);
                    }
                }
                break;
            }

            default:
            {
                f32 dist_sq = dist_xz_sq + (dy * dy);

                if (dist_sq < light->radius_sq) {
                    intensity = (s32)lightDistanceCalc(
                        light->intensity,
                        sqrtf(dist_sq),
                        light->inv_radius,
                        (s32)light->falloff_mode
                    );
                }
                break;
            }
            }
        } else {
            dx = light->dir.x;
            dy = light->dir.y;
            dz = light->dir.z;
            intensity = (s32)light->intensity_byte;
        }

        if (intensity != 0) {
            JfgMizarLightEntry *entry;

            if (((light->flags & JFG_MIZAR_LIGHT_FLAG_AMBIENT) != 0U) && (best_ambient_boost < intensity)) {
                best_ambient_boost = intensity;
            }

            entry = mizarSelectLightSlot(light_state, intensity);
            if (entry != NULL) {
                entry->dir.x = dx;
                entry->dir.y = dy;
                entry->dir.z = dz;
                entry->shift = 0U;
                entry->max_dot_threshold = (1 << (8 - (s32)light_state->entries[0].shift)) << 6;
                entry->max_intensity = (u8)intensity;
                entry->min_intensity = 0U;
                entry->diff_intensity = (u8)intensity;
                entry->diffuse_shift_val = intensity << light_state->entries[0].shift;
                entry->color_or_id = light->color_or_id;
            }
        }
    }

    if (level_hdr->use_level_ambient != 0U) {
        base_amb = level_hdr->ambient_min;
        diff_amb = (s32)level_hdr->ambient_max - (s32)base_amb;
    } else {
        base_amb = light_state->default_min;
        diff_amb = (s32)light_state->default_max - (s32)base_amb;
    }

    if (best_ambient_boost >= 0x40) {
        s32 scale = 0x13F - best_ambient_boost;

        base_amb = (u8)((scale * (s32)base_amb) >> 8);
        diff_amb = (scale * diff_amb) >> 8;
    }

    light_state->entries[0].max_intensity = (u8)((s32)base_amb + diff_amb);
    light_state->entries[0].diff_intensity = (u8)diff_amb;
    light_state->entries[0].min_intensity = base_amb;
    light_state->entries[0].diffuse_shift_val = diff_amb << light_state->entries[0].shift;
}

void mizarinit_step_1(OpaquePtr obj_raw, OpaquePtr light_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    const JfgBossObject *obj = obj_raw;
    const JfgMizarLightSource *light = light_raw;
    const JfgBossModelInst *model_inst = obj->models[obj->active_model_idx];
    const JfgBossModelDef *model_def = model_inst->model_def;
    s8 bone_count = model_def->bone_count;

    if ((bone_count != 0) && (model_inst->hidden_0A == 0)) {
        const JfgMtx44Cols *bone_matrices = model_inst->mtx_or_vtx[model_inst->buf_idx];
        const JfgMtx44Cols *closest_mtx = bone_matrices;
        f32 best_dist_sq = gMod068_mizarinit_data_59;
        s32 i;

        for (i = 0; i < (s32)bone_count; i++) {
            const JfgMtx44Cols *mtx = &bone_matrices[i];
            f32 dx = light->pos.x - mtx->col3.x;
            f32 dy = light->pos.y - mtx->col3.y;
            f32 dz = light->pos.z - mtx->col3.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if (dist_sq < best_dist_sq) {
                closest_mtx = mtx;
                best_dist_sq = dist_sq;
            }
        }

        *out_x = closest_mtx->col3.x;
        *out_y = closest_mtx->col3.y;
        *out_z = closest_mtx->col3.z;
        return;
    }

    {
        Vec3f best_pt;

        mizarFindClosestBBoxCorner(obj, model_def, &light->pos, &best_pt);
        *out_x = best_pt.x;
        *out_y = best_pt.y;
        *out_z = best_pt.z;
    }
}
