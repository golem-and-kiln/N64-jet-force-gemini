/* Fire explosion spawner, smoking fire, fire ring, and shard cluster object lifecycle functions. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b09.h"

void fireExplosionControl(OpaquePtr obj_raw, s32 delta_time) {
    Wave5ModsSmallJfgRenderObject *obj = obj_raw;
    JfgFireExplosionState *state = obj->state_ptr;
    BytePtr *sprite_slot = obj->link_6C;
    s32 anim_dir = 1;

    runlinkSetDestructTimer(
        gMod120_fireexplosioninit_data_1,
        JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS,
        JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS
    );

    if (texAnimateSprite(*sprite_slot, &anim_dir, JFG_FIRE_EXP_ANIM_PARAM, &obj->anim_frame, delta_time) != 0) {
        objFreeObject(obj);
        return;
    }

    if ((obj->shadow_slot != NULL) && (*obj->shadow_slot != NULL)) {
        Wave5ModsSmallJfgRenderObject *shadow = *obj->shadow_slot;
        s32 alpha = (s32)shadow->shadow_alpha_3B - (delta_time * JFG_FIRE_EXP_SHADOW_ALPHA_DECAY);

        if (alpha < 0) {
            alpha = 0;
        }
        shadow->shadow_alpha_3B = (u8)alpha;
    }

    if (state->burst_count != 0) {
        JfgFireballSetup fb_setup = {0};
        s32 yaw_min = 0;
        s32 yaw_max = 0;
        s32 pitch_min = 0;
        s32 pitch_max = 0;
        s32 speed_min = 0;
        s32 speed_max = 0;
        s32 dist_min = 0;
        s32 dist_max = 0;
        u8 is_single_player = (multiPlayerGame == 0U) ? 1U : 0U;

        state->burst_count = (s8)(state->burst_count - 1);

        if (state->mode == JFG_FIRE_EXP_MODE_SPARK) {
            JfgSparkSpawnDesc spark = {0};
            s32 spark_count = (multiPlayerGame != 0U) ? JFG_FIRE_EXP_SPARK_COUNT_MP : JFG_FIRE_EXP_SPARK_COUNT_SP;
            s32 i;

            spark.pos.x = obj->pos.x;
            spark.pos.y = obj->pos.y;
            spark.pos.z = obj->pos.z;
            spark.tex_id = JFG_FIRE_EXP_SPARK_TEX_ID;
            spark.lifetime = JFG_FIRE_EXP_SPARK_LIFETIME;
            spark.alpha = JFG_FIRE_EXP_SPARK_ALPHA;
            spark.color_a = JFG_FIRE_EXP_SPARK_COLOR_A;
            spark.color_b = JFG_FIRE_EXP_SPARK_COLOR_B;

            for (i = 0; i < spark_count; i++) {
                spark.yaw = (s16)mathRnd(JFG_FIRE_EXP_SPARK_YAW_MIN, JFG_FIRE_EXP_SPARK_YAW_MAX);
                spark.pitch = (s16)mathRnd(JFG_FIRE_EXP_SPARK_PITCH_MIN, JFG_FIRE_EXP_SPARK_PITCH_MAX);
                spark.speed = (f32)mathRnd(JFG_FIRE_EXP_SPARK_SPEED_MIN, JFG_FIRE_EXP_SPARK_SPEED_MAX) *
                              gMod120_fireexplosioninit_data_2;
                spark.scale = (f32)mathRnd(JFG_FIRE_EXP_SPARK_SCALE_MIN, JFG_FIRE_EXP_SPARK_SCALE_MAX) *
                              gMod120_fireexplosioninit_data_2;
                sparkAdd(&spark);
            }
        }

        if (state->mode == JFG_FIRE_EXP_MODE_SPARK) {
            fb_setup.type_id = JFG_FIRE_EXP_CHILD_TYPE_SPARK;
        } else if (state->sub_type == 0U) {
            fb_setup.type_id = JFG_FIRE_EXP_CHILD_TYPE_ALT;
        } else {
            fb_setup.type_id = JFG_FIRE_EXP_CHILD_TYPE_BASE;
        }

        fb_setup.pos_x = (s16)obj->pos.x;
        fb_setup.pos_y = (s16)obj->pos.y;
        fb_setup.pos_z = (s16)obj->pos.z;
        fb_setup.param_1C = state->param_0C;
        fb_setup.param_20 = state->param_10;

        switch ((JfgFireExplosionMode)state->mode) {
        case JFG_FIRE_EXP_MODE_OMNI:
            yaw_min = JFG_FIRE_EXP_YAW_FULL_MIN;
            yaw_max = JFG_FIRE_EXP_YAW_FULL_MAX;
            pitch_min = JFG_FIRE_EXP_PITCH_OMNI_MIN;
            pitch_max = JFG_FIRE_EXP_PITCH_OMNI_MAX;
            speed_min = JFG_FIRE_EXP_SPEED_STD_MIN;
            speed_max = JFG_FIRE_EXP_SPEED_STD_MAX;
            dist_min = JFG_FIRE_EXP_DIST_STD_MIN;
            dist_max = JFG_FIRE_EXP_DIST_STD_MAX;
            fb_setup.param_0E = JFG_FIRE_EXP_PARAM_STD;
            fb_setup.param_18 = JFG_FIRE_EXP_SCALE_B4_LARGE;
            break;

        case JFG_FIRE_EXP_MODE_DIR:
            yaw_min = (s32)state->rot_x - JFG_FIRE_EXP_YAW_SPREAD;
            yaw_max = (s32)state->rot_x + JFG_FIRE_EXP_YAW_SPREAD;
            pitch_min = (s32)state->rot_y - JFG_FIRE_EXP_PITCH_SPREAD;
            pitch_max = (s32)state->rot_y + JFG_FIRE_EXP_PITCH_SPREAD;
            speed_min = JFG_FIRE_EXP_SPEED_STD_MIN;
            speed_max = JFG_FIRE_EXP_SPEED_STD_MAX;
            dist_min = JFG_FIRE_EXP_DIST_STD_MIN;
            dist_max = JFG_FIRE_EXP_DIST_STD_MAX;
            fb_setup.param_0E = JFG_FIRE_EXP_PARAM_STD;
            fb_setup.param_18 = gMod120_fireexplosioninit_data_4;
            break;

        case JFG_FIRE_EXP_MODE_SPARK:
            if (state->has_dir != 0) {
                yaw_min = (s32)state->rot_x - JFG_FIRE_EXP_YAW_SPREAD;
                yaw_max = (s32)state->rot_x + JFG_FIRE_EXP_YAW_SPREAD;
                pitch_min = (s32)state->rot_y - JFG_FIRE_EXP_PITCH_SPREAD;
                pitch_max = (s32)state->rot_y + JFG_FIRE_EXP_PITCH_SPREAD;
            } else {
                yaw_min = JFG_FIRE_EXP_YAW_FULL_MIN;
                yaw_max = JFG_FIRE_EXP_YAW_FULL_MAX;
                pitch_min = JFG_FIRE_EXP_PITCH_SPARK_MIN;
                pitch_max = JFG_FIRE_EXP_PITCH_SPARK_MAX;
            }
            speed_min = JFG_FIRE_EXP_SPEED_SPARK_MIN;
            speed_max = JFG_FIRE_EXP_SPEED_SPARK_MAX;
            dist_min = JFG_FIRE_EXP_DIST_SPARK_MIN;
            dist_max = JFG_FIRE_EXP_DIST_SPARK_MAX;
            fb_setup.param_0E = JFG_FIRE_EXP_PARAM_SPARK;
            fb_setup.param_18 = gMod120_fireexplosioninit_data_5;
            break;
        }

        if ((state->mode != JFG_FIRE_EXP_MODE_OMNI) && (is_single_player != 0U)) {
            s32 child_count = 3;
            s32 i;

            if (delta_time >= 4) {
                child_count = 2;
            }
            if (delta_time >= 5) {
                child_count = 1;
            }

            for (i = 0; i < child_count; i++) {
                OpaquePtr child_raw;

                fb_setup.yaw = (s16)mathRnd(yaw_min, yaw_max);
                fb_setup.pitch = (s16)mathRnd(pitch_min, pitch_max);
                fb_setup.scale_10 = (f32)mathRnd(speed_min, speed_max) * gMod120_fireexplosioninit_data_6;
                fb_setup.speed_14 = (f32)mathRnd(dist_min, dist_max) * gMod120_fireexplosioninit_data_3;

                child_raw = objSetupObject(&fb_setup.type_id, 1);
                if (child_raw != NULL) {
                    Wave5ModsSmallJfgRenderObject *child = child_raw;
                    child->timer_3C = 0;
                }
            }
        }

        if ((is_single_player != 0U) &&
            (state->mode == JFG_FIRE_EXP_MODE_DIR) &&
            (state->has_dir != 0) &&
            (state->burst_count == 0)) {
            if ((state->rot_y >= JFG_FIRE_EXP_DIR_PITCH_MIN) &&
                (state->rot_y < JFG_FIRE_EXP_DIR_PITCH_MAX) &&
                (delta_time < 5)) {
                JfgSmokeSetup smoke_setup = {0};
                OpaquePtr smoke_raw;

                smoke_setup.type_id = JFG_FIRE_EXP_SMOKE_TYPE;
                smoke_setup.pos_x = (s16)obj->pos.x;
                smoke_setup.pos_y = (s16)obj->pos.y;
                smoke_setup.pos_z = (s16)obj->pos.z;
                smoke_setup.scale_byte = (s8)(s32)(fb_setup.scale_10 * JFG_FIRE_EXP_SMOKE_SCALE_MULT);
                smoke_setup.pitch_byte = (s8)(fb_setup.pitch >> 7);

                smoke_raw = objSetupObject(&smoke_setup.type_id, 1);
                if (smoke_raw != NULL) {
                    Wave5ModsSmallJfgRenderObject *smoke = smoke_raw;
                    smoke->timer_3C = 0;
                }
            }
        }
    }

    if (state->ring_timer == 0) {
        if ((obj->shadow_slot != NULL) && (*obj->shadow_slot != NULL)) {
            (*obj->shadow_slot)->shadow_alpha_3B = JFG_FIRE_EXP_SHADOW_MAX_ALPHA;
        }
    }

    if ((state->ring_timer >= 0) && ((s32)state->mode < JFG_FIRE_EXP_MODE_SPARK)) {
        if ((state->ring_timer == 0) || (state->ring_timer >= JFG_FIRE_EXP_RING_TRIGGER_FRAME)) {
            JfgFireRingSetup ring_setup = {0};
            OpaquePtr ring_raw;

            ring_setup.type_id = JFG_FIRE_EXP_RING_TYPE;
            ring_setup.pos_x = (s16)obj->pos.x;
            ring_setup.pos_y = (s16)(obj->pos.y + JFG_FIRE_EXP_SMOKE_Y_OFFSET);
            ring_setup.pos_z = (s16)obj->pos.z;
            ring_setup.rot_x = 0;
            ring_setup.rot_y = JFG_FIRE_EXP_RING_ROT_Y;

            if (state->ring_timer == 0) {
                ring_setup.duration = JFG_FIRE_EXP_RING_DUR_PRIMARY;
                ring_setup.target_scale = JFG_FIRE_EXP_RING_SCALE_PRIMARY;
            } else {
                ring_setup.duration = JFG_FIRE_EXP_RING_DUR_SECONDARY;
                ring_setup.target_scale = JFG_FIRE_EXP_RING_SCALE_SEC;
            }

            ring_raw = objSetupObject(&ring_setup.type_id, 1);
            if (ring_raw != NULL) {
                Wave5ModsSmallJfgRenderObject *ring = ring_raw;
                ring->timer_3C = 0;
            }
        }

        if (state->ring_timer >= JFG_FIRE_EXP_RING_TRIGGER_FRAME) {
            state->ring_timer = -1;
        } else {
            state->ring_timer = (s8)(state->ring_timer + delta_time);
        }
    }
}

void smokingfireInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgSmokingFireObj *obj = obj_raw;
    const JfgSmokeSetup *def = def_raw;
    JfgSmokingFireLightDesc light_desc = {0};

    obj->base.scale = (f32)def->scale_byte * gMod120_fireexplosioninit_data_7;
    obj->alpha = JFG_SMOKINGFIRE_ALPHA_INIT;
    obj->timer = (s16)(def->pitch_byte * JFG_SMOKINGFIRE_DURATION_MULT);

    light_desc.type = JFG_SMOKINGFIRE_LIGHT_TYPE;
    light_desc.flags = JFG_SMOKINGFIRE_LIGHT_FLAGS;
    light_desc.mode = JFG_SMOKINGFIRE_LIGHT_MODE;
    light_desc.param_03 = JFG_SMOKINGFIRE_LIGHT_PARAM_03;
    light_desc.radius = JFG_SMOKINGFIRE_LIGHT_RADIUS;
    light_desc.cylinder_height = JFG_SMOKINGFIRE_LIGHT_RADIUS;
    light_desc.intensity = JFG_SMOKINGFIRE_LIGHT_INTENSITY;
    light_desc.colour_cycle_id = JFG_SMOKINGFIRE_LIGHT_CYCLE_ID;

    obj->obj_light = jfgB09AddObjectLight(NULL, &light_desc);
}

void smokingfireControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgSmokingFireObj *obj = obj_raw;

    runlinkSetDestructTimer(
        gMod120_fireexplosioninit_data_1,
        JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS,
        JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS
    );

    obj->timer = (s16)(obj->timer - delta_time);
    if (obj->timer > 0) {
        BytePtr *sprite_slot = obj->base.link_6C;
        s32 anim_dir = JFG_SMOKINGFIRE_ANIM_DIR_INIT;

        obj->base.runtime_flags = 1;
        partUpdateTriggers(obj, delta_time);
        texAnimateSprite(*sprite_slot, &anim_dir, JFG_SMOKINGFIRE_ANIM_PARAM, &obj->base.anim_frame, delta_time);

        if (obj->timer < JFG_SMOKINGFIRE_FADE_THRESHOLD) {
            obj->base.scale *= Powerf(gMod120_fireexplosioninit_data_8, delta_time);
            obj->alpha = (s16)(obj->timer * 4);
            if (obj->obj_light != NULL) {
                changeLightIntensity(obj->obj_light, (s32)(obj->alpha & 0xFF));
            }
        }
    } else {
        if (obj->obj_light != NULL) {
            killLight(obj->obj_light);
        }
        objFreeObject(obj);
    }
}

void fireringInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgFireRingObj *obj = obj_raw;
    const JfgFireRingSetup *def = def_raw;

    obj->base.rot_x = def->rot_x;
    obj->base.rot_y = def->rot_y;
    obj->base.scale = gMod120_fireexplosioninit_data_9;
    obj->scale_rate = def->target_scale / (f32)def->duration;
    obj->alpha = JFG_FIRERING_ALPHA_INIT;
    obj->timer = def->duration;
}

void fireringControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgFireRingObj *obj = obj_raw;

    runlinkSetDestructTimer(
        gMod120_fireexplosioninit_data_1,
        JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS,
        JFG_FIRE_EXP_DESTRUCT_MOD_FLAGS
    );

    obj->timer = (s16)(obj->timer - delta_time);
    if (obj->timer > 0) {
        obj->base.scale += obj->scale_rate * (f32)delta_time;
        if (obj->timer < JFG_FIRERING_FADE_THRESHOLD) {
            obj->alpha = (s16)(obj->timer * 8);
        }
    } else {
        objFreeObject(obj);
    }
}

u16 shardClusterInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    Wave5ModsSmallJfgRenderObject *obj = obj_raw;
    const JfgShardClusterDef *def = def_raw;
    Wave5ModsSmallJfgRenderObject *src_obj = def->src_obj;
    JfgShardClusterState *state = obj->state_ptr;
    JfgShardModelRef **models = src_obj->link_6C;
    JfgShardModel *model = models[src_obj->model_idx]->model;
    s16 num_batches = model->num_batches;
    JfgShardModelBatch *batches = model->batches;
    s32 i;
    s32 sum_x;
    s32 sum_y;
    s32 sum_z;
    f32 tri_count_f;

    state->shards = NULL;
    state->tris = NULL;
    state->verts = NULL;
    state->shard_count = 0;
    state->src_obj = src_obj;
    state->total_tris = 0U;
    state->timer = JFG_SHARD_DEFAULT_TIMER;
    state->param_14 = (s32)(def->param_0C * JFG_SHARD_FIXED_SCALE);

    for (i = 0; i < (s32)num_batches; i++) {
        s32 part_id = (s32)batches[i].part_id;

        if ((part_id >= (s32)def->part_min) &&
            (part_id <= (s32)def->part_max) &&
            ((batches[i].flags & JFG_SHARD_BATCH_SKIP_FLAG) == 0)) {
            s32 batch_tris = (s32)batches[i + 1].tri_start - (s32)batches[i].tri_start;

            state->total_tris = (u16)((s32)state->total_tris + batch_tris);
        }
    }

    state->shards = mmAlloc2((s32)state->total_tris * JFG_SHARD_STRIDE_BYTES, JFG_SHARD_MM_TAG);
    if (state->shards == NULL) {
        return (u16)objFreeObject(obj);
    }

    state->tris = mmAlloc2((s32)state->total_tris * JFG_SHARD_TRI_STRIDE_BYTES, JFG_SHARD_MM_TAG);
    if (state->tris == NULL) {
        return (u16)objFreeObject(obj);
    }

    state->verts = mmAlloc2((s32)state->total_tris * JFG_SHARD_VTX_STRIDE_BYTES, JFG_SHARD_MM_TAG);
    if (state->verts == NULL) {
        return (u16)objFreeObject(obj);
    }

    jfgB09ShardClusterStep1(
        &state->shard_count,
        obj,
        def->src_obj,
        JFG_SHARD_STEP_MODE,
        0,
        (s32)def->part_min,
        (s32)def->part_max
    );

    if (state->shard_count == 0) {
        return (u16)objFreeObject(obj);
    }

    sum_x = 0;
    sum_y = 0;
    sum_z = 0;
    for (i = 0; i < (s32)state->total_tris; i++) {
        sum_x += state->shards[0].x;
        sum_y += state->shards[0].y;
        sum_z += state->shards[0].z;
    }

    tri_count_f = (f32)state->total_tris;
    state->center_x = (f32)sum_x / tri_count_f;
    state->center_y = (f32)sum_y / tri_count_f;
    state->center_z = (f32)sum_z / tri_count_f;

    return 0U;
}
