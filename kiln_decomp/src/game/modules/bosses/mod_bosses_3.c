/* Mantis boss initialization and timed death/phase particle event script playback. */

#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b03.h"

static void mantisSpawnBloodBursts(const Vec3f *origin, u8 count, f32 speed_scale) {
    s16 angles[2];
    Vec3f velocity;
    s32 i;

    for (i = (s32)count; i > 0; i--) {
        angles[0] = (s16)mathRnd(JFG_MANTIS_BLOOD_ANGLE_MIN, JFG_MANTIS_BLOOD_ANGLE_MAX);
        angles[1] = (s16)mathRnd(0, JFG_MANTIS_BLOOD_PITCH_MAX);
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = (f32)mathRnd(JFG_MANTIS_BLOOD_SPEED_MIN, JFG_MANTIS_BLOOD_SPEED_MAX) * speed_scale;
        mathOneFloatPY(angles, &velocity);
        bloodSpurtAdd(
            origin->x,
            origin->y,
            origin->z,
            velocity.x,
            velocity.y,
            velocity.z,
            0xFF,
            1,
            1.0f
        );
    }
}

static void mantisSpawnSparks(const Vec3f *origin, const JfgMantisEventStep *step, f32 speed_scale) {
    JfgMantisSparkDesc desc;
    s32 i;

    desc.pos = *origin;
    desc.tex_id = JFG_MANTIS_SPARK_TEX_ID;
    desc.life = JFG_MANTIS_SPARK_LIFE;
    desc.alpha = JFG_MANTIS_SPARK_ALPHA;
    desc.color_a = step->spark_color_a;
    desc.color_b = step->spark_color_b;

    for (i = (s32)step->spark_count; i > 0; i--) {
        desc.yaw = (s16)mathRnd(JFG_MANTIS_BLOOD_ANGLE_MIN, JFG_MANTIS_BLOOD_ANGLE_MAX);
        desc.pitch = (s16)mathRnd(0, JFG_MANTIS_BLOOD_PITCH_MAX);
        desc.speed = (f32)mathRnd(JFG_MANTIS_SPARK_SPEED_MIN, JFG_MANTIS_SPARK_SPEED_MAX) * speed_scale;
        desc.scale = (f32)mathRnd(JFG_MANTIS_SPARK_SCALE_MIN, JFG_MANTIS_SPARK_SCALE_MAX) * speed_scale;
        sparkAdd(&desc);
    }
}

static void mantisSpawnDebris(const Vec3f *origin, const JfgMantisEventStep *step) {
    JfgMantisDebrisSetup setup;
    s32 i;

    setup.type_id = step->debris_type;
    setup.size_flags = 0U;
    setup.pos_x = (s16)(s32)origin->x;
    setup.pos_y = (s16)(s32)origin->y;
    setup.pos_z = (s16)(s32)origin->z;
    setup.param_0E = JFG_MANTIS_DEBRIS_PARAM_0E;
    setup.param_0F = JFG_MANTIS_DEBRIS_PARAM_0F;
    setup.gravity = gMod067_mantismissilefree_data_14;

    for (i = (s32)step->debris_count; i > 0; i--) {
        JfgBossObject *debris_obj;

        setup.yaw = (s16)mathRnd(JFG_MANTIS_BLOOD_ANGLE_MIN, JFG_MANTIS_BLOOD_ANGLE_MAX);
        setup.pitch = (s16)mathRnd(0, JFG_MANTIS_BLOOD_PITCH_MAX);
        setup.speed = (f32)mathRnd(JFG_MANTIS_DEBRIS_SPEED_MIN, JFG_MANTIS_DEBRIS_SPEED_MAX) *
                      gMod067_mantismissilefree_data_15;
        debris_obj = jfgBossSetupDebrisObj(&setup.type_id);
        if (debris_obj != NULL) {
            debris_obj->setup_ptr = NULL;
        }
    }
}

void mantismissilefree_step_5(s16 *obj_rot_raw, OpaquePtr state_raw, s32 dt) {
    JfgBossObject *mantis_obj = jfgBossObjFromS16(obj_rot_raw);
    Wave6aModsBossesJfgMantisStateV2 *state = state_raw;
    JfgMantisEventStep *step = state->cur_event;
    JfgBossModelInst *model_inst;
    f32 blood_speed_scale;
    f32 spark_speed_scale;
    s32 timer;

    if (step == NULL) {
        return;
    }

    model_inst = mantis_obj->models[0];
    timer = state->event_timer + dt;
    state->event_timer = timer;

    if (timer < step->wait_ticks) {
        state->cur_event = step;
        return;
    }

    blood_speed_scale = gMod067_mantismissilefree_data_12;
    spark_speed_scale = gMod067_mantismissilefree_data_13;

    while (timer >= step->wait_ticks) {
        state->event_timer = timer - step->wait_ticks;
        step++;

        if (step->wait_ticks == 0) {
            step = NULL;
            break;
        }

        {
            const Vec3f *joint_pos = &model_inst->model_def->joint_positions[step->joint_idx];

            if (step->part_slot != JFG_MANTIS_PART_NONE) {
                state->part_states[step->part_slot] = step->part_alpha;
            }

            if (step->blood_count != 0U) {
                mantisSpawnBloodBursts(joint_pos, step->blood_count, blood_speed_scale);
            }

            if (step->spark_count != 0U) {
                mantisSpawnSparks(joint_pos, step, spark_speed_scale);
            }

            if (step->debris_count != 0U) {
                mantisSpawnDebris(joint_pos, step);
            }

            if (step->explosion_type != JFG_MANTIS_EXPLOSION_NONE) {
                explosionStart(
                    step->explosion_type,
                    (s16)(s32)joint_pos->x,
                    (s16)(s32)joint_pos->y,
                    (s16)(s32)joint_pos->z,
                    0x64,
                    0
                );
            }

            if (step->sfx_id != JFG_MANTIS_SFX_NONE) {
                jfgBossPlaySfxXYZ((u16)step->sfx_id, *joint_pos, 4U);
            }
        }

        timer = state->event_timer;
    }

    state->cur_event = step;
}

void mantisInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgBossObject *mantis_obj = obj_raw;
    const JfgMantisSetup *setup = setup_raw;
    Wave6aModsBossesJfgMantisStateV2 *state = mantis_obj->state;
    OpaquePtr *twin_objs = jfgMantisGetTwinObjs();
    JfgBossObjDef *obj_def;
    s32 slot_idx;

    mantis_obj->rot_x = (s16)(((s32)setup->rot_x_hi) << 8);
    state->mantis_id = setup->mantis_id;
    twin_objs[state->mantis_id & 1] = mantis_obj;

    state->phase = 0;
    state->prev_phase = -1;
    state->sub_state = 0;

    if ((twin_objs[0] != NULL) && (twin_objs[1] != NULL)) {
        gMod067_mantismissilefree_data_2 = 0;
        mantismissilefree_step_2();
    }

    state->timer_0F = 0x3C;
    state->flags_09 = 0;
    state->flags_0A = 0;
    state->flags_0B = 0;
    state->flags_0C = 0;
    state->flags_0D = 0;
    state->flags_0E = 0;

    objAnimSetMove(mantis_obj, jfgMantisAnimIdForPhase((s32)state->phase), 0.0f);

    state->cur_event = NULL;
    state->event_timer = 0;
    for (slot_idx = 0; slot_idx < JFG_MANTIS_PART_SLOT_COUNT; slot_idx++) {
        state->part_states[slot_idx] = 0xFFU;
    }

    obj_def = mantis_obj->obj_def;
    jfgBossInitHit(
        mantis_obj,
        JFG_MANTIS_HIT_HEALTH,
        JFG_MANTIS_HIT_SHAPE,
        JFG_MANTIS_HIT_GROUP,
        obj_def->hit_rx,
        obj_def->hit_ry,
        obj_def->hit_rz,
        obj_def->hit_f1,
        obj_def->hit_f2,
        JFG_MANTIS_HIT_MASS,
        JFG_MANTIS_HIT_IMPULSE,
        JFG_MANTIS_HIT_FLAGS
    );

    mantis_obj->hitbox->physics_flag_31 = JFG_MANTIS_PHYSICS_FLAG_INIT;

    if (runlinkIsModuleLoaded(JFG_MANTIS_LIGHTING_MODULE_ID) == 0) {
        mantisLightingInit();
    }
}
