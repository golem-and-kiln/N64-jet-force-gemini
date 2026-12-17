/* Firework particle controller and fish target-scanning and initialization helpers. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b06.h"

void fireworkControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgFireworkObj *obj = obj_raw;
    JfgFireworkState *state = obj->state;
    OpaquePtr light_obj = (obj->light_slot != NULL) ? *obj->light_slot : NULL;

    obj->trigger_active = 0;
    obj->scale = obj->def->base_scale;
    obj->fuse_timer -= delta_frames;

    if (obj->launch_delay > 0) {
        obj->flags_06 = (s16)(obj->flags_06 | JFG_FIREWORK_FLAG_HIDDEN);
        obj->launch_delay -= delta_frames;
        if (obj->launch_delay <= 0) {
            obj->fuse_timer = (s32)state->fuse_ticks + obj->launch_delay;
        }
        partUpdateTriggers(obj, delta_frames);
        return;
    }

    if (state->phase == JFG_FIREWORK_PHASE_ASCEND) {
        s32 step;

        obj->flags_06 = (s16)(obj->flags_06 & JFG_FIREWORK_FLAG_VISIBLE_MASK);
        for (step = 0; step < delta_frames; step++) {
            obj->pos.x += obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->vel.x *= gMod090_fireworkinit_data_4;
            obj->vel.z *= gMod090_fireworkinit_data_4;
            obj->vel.y -= gMod090_fireworkinit_data_3;
            obj->pos.z += obj->vel.z;
        }
        obj->block_id = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);
        if (obj->vel.y < 0.0f) {
            state->phase = 1U;
        }
        if (light_obj != NULL) {
            changeLightIntensity(light_obj, JFG_FIREWORK_ASCEND_LIGHT_LEVEL);
        }
        obj->trigger_active = 1;
        partUpdateTriggers(obj, delta_frames);
        return;
    }

    if (state->phase < JFG_FIREWORK_PHASE_BURST_END) {
        JfgFireworkSparkDesc spark;
        s32 spark_count = (s32)state->spark_count >> 1;
        s32 i;

        obj->scale *= state->burst_scale;
        spark.pos = obj->pos;
        spark.scale = JFG_FIREWORK_SPARK_SCALE;
        spark.type_id = JFG_FIREWORK_SPARK_TYPE;
        spark.alpha_byte = 0xFFU;
        spark.param_1C = -1;
        spark.rgba = ((u32)state->color_r << 24) |
                     ((u32)state->color_g << 16) |
                     ((u32)state->color_b << 8) |
                     0xFFU;

        sparkSetGravity(gMod090_fireworkinit_data_5);
        for (i = 0; i < spark_count; i++) {
            spark.yaw = (s16)mathRnd(JFG_FIREWORK_SPARK_YAW_MIN, JFG_FIREWORK_SPARK_YAW_MAX);
            spark.pitch = (s16)mathRnd(JFG_FIREWORK_SPARK_PITCH_MIN, JFG_FIREWORK_SPARK_PITCH_MAX);
            spark.speed = (f32)mathRnd((s32)state->min_speed, (s32)state->max_speed) * gMod090_fireworkinit_data_6;
            spark.life = (u8)mathRnd((s32)state->min_life, (s32)state->max_life);
            sparkAdd(&spark);
        }

        state->phase++;
        if (light_obj != NULL) {
            changeLightIntensity(light_obj, JFG_FIREWORK_BURST_LIGHT_LEVEL);
        }
        partUpdateTriggers(obj, delta_frames);
        return;
    }

    obj->flags_06 = (s16)(obj->flags_06 | JFG_FIREWORK_FLAG_HIDDEN);
    state->phase = (u8)(state->phase + delta_frames);
    if (state->phase >= JFG_FIREWORK_PHASE_EXPIRE) {
        if (state->fuse_ticks == 0) {
            objFreeObject(obj);
            return;
        }
        fireworkinit_step_1(obj, state);
    } else if (light_obj != NULL) {
        s32 intensity = (s32)(255.0f * (1.0f - ((f32)(state->phase - 2) / JFG_FIREWORK_FADE_DENOM))) & 0xFF;

        changeLightIntensity(light_obj, intensity);
    }

    partUpdateTriggers(obj, delta_frames);
}

void fishinit_step_1(OpaquePtr obj_raw, OpaquePtr state_raw) {
    const JfgFishObj *obj = obj_raw;
    JfgFishState *state = state_raw;
    f32 best_player_dist_sq;
    f32 best_food_dist_sq;
    f32 best_predator_dist_sq;
    f32 max_range_sq;
    BytePtr *obj_list;
    s32 obj_idx = 0;
    s32 obj_count = 0;

    if (state->ignore_targets != 0) {
        return;
    }

    best_player_dist_sq = gMod091_fishinit_data_2;
    best_food_dist_sq = best_player_dist_sq;
    best_predator_dist_sq = best_player_dist_sq;
    obj_list = objGetObjList(&obj_idx, &obj_count);
    max_range_sq = gMod091_fishinit_data_3;

    while (obj_idx < obj_count) {
        OpaquePtr cand_raw = obj_list[obj_idx];
        JfgFishCandidateObj *cand = cand_raw;
        s16 cand_type = cand->obj_type;
        s32 want_player = (cand_type == JFG_FISH_OBJ_TYPE_PLAYER) && (state->player_target == NULL);
        s32 want_food = (cand_type == JFG_FISH_OBJ_TYPE_FOOD) && (state->food_target == NULL);
        s32 want_predator = ((cand_type == JFG_FISH_OBJ_TYPE_PREDATOR_A) ||
                             (cand_type == JFG_FISH_OBJ_TYPE_PREDATOR_B)) &&
                            (state->predator_target == NULL);

        obj_idx++;
        if (want_player || want_food || want_predator) {
            f32 dx = cand->pos.x - obj->pos.x;
            f32 dy = cand->pos.y - obj->pos.y;
            f32 dz = cand->pos.z - obj->pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if (cand_type == JFG_FISH_OBJ_TYPE_PLAYER) {
                if ((dist_sq < JFG_FISH_PLAYER_DETECT_DIST_SQ) && (dist_sq < best_player_dist_sq)) {
                    state->player_target = cand;
                    best_player_dist_sq = dist_sq;
                }
            }

            if ((cand->obj_type == JFG_FISH_OBJ_TYPE_FOOD) &&
                (cand->active_88 > 0) &&
                (cand->food_state->active_0E != 0)) {
                if ((dist_sq < max_range_sq) && (dist_sq < best_food_dist_sq)) {
                    state->food_target = cand;
                    best_food_dist_sq = dist_sq;
                }
            }

            if ((cand->obj_type == JFG_FISH_OBJ_TYPE_PREDATOR_A) ||
                (cand->obj_type == JFG_FISH_OBJ_TYPE_PREDATOR_B)) {
                if ((dist_sq < max_range_sq) && (dist_sq < best_predator_dist_sq)) {
                    state->predator_target = cand;
                    state->flee_timer = JFG_FISH_FLEE_TICKS;
                    best_predator_dist_sq = dist_sq;
                }
            }
        }
    }

    if (state->player_target != NULL) {
        const JfgFishCandidateObj *player = state->player_target;

        state->food_target = NULL;
        state->predator_target = NULL;
        state->bound_flags = 0;
        if (player->pos.x < state->home_pos.x) {
            state->bound_flags = (s16)(state->bound_flags | 1);
        }
        if (player->pos.y < state->home_pos.y) {
            state->bound_flags = (s16)(state->bound_flags | 2);
        }
        if (player->pos.z < state->home_pos.z) {
            state->bound_flags = (s16)(state->bound_flags | 4);
        }
    }

    if (state->food_target != NULL) {
        state->predator_target = NULL;
    }
}

void fishInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 reinit) {
    JfgFishObj *obj = obj_raw;
    const JfgFishSetup *setup = setup_raw;
    JfgFishState *state = obj->state;
    const JfgFishModelData *model_data = obj->part_slots[0];
    s16 max_extent = 0;
    s32 i;

    (void)reinit;

    obj->scale = (f32)setup->scale_byte * gMod091_fishinit_data_4;
    state->bound_flags = (s16)mathRnd(0, 7);
    state->yaw_speed = (s16)(setup->yaw_byte << 8);

    for (i = 0; i < JFG_FISH_BBOX_EXTENT_COUNT; i++) {
        s16 extent = model_data->bbox_extents[i];

        if (extent < 0) {
            extent = (s16)(-extent);
        }
        if (max_extent < extent) {
            max_extent = extent;
        }
    }

    state->player_target = NULL;
    state->food_target = NULL;
    state->predator_target = NULL;
    state->radius = obj->scale * (f32)max_extent;
    state->home_pos.x = (f32)setup->pos_x;
    state->home_pos.y = (f32)setup->pos_y;
    state->home_pos.z = (f32)setup->pos_z;
    state->range_x = (f32)setup->range_x;
    state->range_y = (f32)setup->range_y;
    state->range_z = (f32)setup->range_z;
    state->speed = 0.0f;
    state->wander_state_30 = 0;
    state->phase_x = (s16)mathRnd(0, JFG_FISH_PHASE_RAND_MAX);
    state->freq_x = (s16)(setup->freq_x_byte << JFG_FISH_FREQ_SHIFT);
    state->phase_y = (s16)mathRnd(0, JFG_FISH_PHASE_RAND_MAX);
    state->freq_y = (s16)(setup->freq_y_byte << JFG_FISH_FREQ_SHIFT);
    state->phase_z = (s16)mathRnd(0, JFG_FISH_PHASE_RAND_MAX);
    state->freq_z = (s16)(setup->freq_z_byte << JFG_FISH_FREQ_SHIFT);
    state->ignore_targets = (u8)(setup->flags_03 & 1U);

    if (((trackPolyHeight(obj->pos.x, obj->pos.z, &state->water_y, JFG_FISH_POLY_WATER_FLAG) &
          JFG_FISH_POLY_WATER_FLAG) != 0) &&
        (obj->pos.y < state->water_y)) {
        state->in_water = 1;
    } else {
        state->in_water = 1;
        state->water_y = obj->pos.y;
    }

    state->bite_cooldown_44 = (s16)(setup->param_14 << 8);
    state->swim_phase_48 = 0;
    state->timer_46 = (s16)(setup->param_15 * JFG_FISH_TICKS_PER_SEC);
    state->flee_timer = 0;
}
