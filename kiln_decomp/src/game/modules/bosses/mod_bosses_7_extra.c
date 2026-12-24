/* Jet Force Gemini modules/bosses module (mod_bosses_7_extra): rockstorm projectile flight, steering, collision, and shatter effects. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b13.h"

static void rockstormAdvanceWaypoint(JfgMizarCommonObj *rock, JfgRockstormState *state) {
    s32 waypoint_count = gMod068_mizarinit_data_33;

    state->waypoint_idx = (s16)(state->waypoint_idx + 1);
    if (waypoint_count == (s32)state->waypoint_idx) {
        rock->hitbox->flags_0A |= 1U;
    } else if (waypoint_count < (s32)state->waypoint_idx) {
        state->waypoint_idx = -1;
    }
}

static void rockstormSpawnShatterEffects(
    JfgMizarCommonObj *rock,
    JfgRockstormState *state,
    s32 ticks,
    s32 effect_flags,
    s32 spark_yaw_min,
    s32 spark_yaw_max,
    s32 spark_pitch_min,
    s32 spark_pitch_max,
    s32 debris_yaw_min,
    s32 debris_yaw_max,
    s32 debris_pitch_min,
    s32 debris_pitch_max
) {
    s32 i;

    if ((effect_flags & JFG_ROCK_FX_SPARKS) != 0) {
        JfgRockSparkDesc spark = {0};

        spark.pos = rock->pos;
        spark.tex_id = JFG_ROCK_SPARK_TEX_ID;
        spark.lifetime = JFG_ROCK_SPARK_LIFE;
        spark.alpha = (u8)JFG_ROCK_SPARK_ALPHA;

        if (state->variant == 0) {
            spark.color_a = JFG_ROCK_SPARK_COL_A;
            spark.color_b = JFG_ROCK_SPARK_COL_B_DEFAULT;
        } else if (state->variant == 1) {
            spark.color_a = JFG_ROCK_SPARK_COL_A;
            spark.color_b = JFG_ROCK_SPARK_COL_B_RED;
        } else if (state->variant == 2) {
            spark.color_a = JFG_ROCK_SPARK_COL_A;
            spark.color_b = JFG_ROCK_SPARK_COL_B_GREEN;
        }

        for (i = 0; i < JFG_ROCK_SPARK_COUNT; i++) {
            spark.yaw = (s16)mathRnd(spark_yaw_min, spark_yaw_max);
            spark.pitch = (s16)mathRnd(spark_pitch_min, spark_pitch_max);
            spark.speed = state->speed;
            spark.scale = (f32)mathRnd(0x19, 0x32) * gMod068_mizarinit_data_140;
            sparkAdd(&spark);
        }
    }

    if ((effect_flags & JFG_ROCK_FX_DEBRIS) != 0) {
        JfgRockDebrisSetup debris_setup = {0};

        debris_setup.type_id = JFG_ROCK_OBJ_DEBRIS;
        debris_setup.lifetime = JFG_ROCK_DEBRIS_LIFETIME;
        debris_setup.alpha = JFG_ROCK_DEBRIS_ALPHA;
        debris_setup.param_20 = 0;
        debris_setup.gravity = gMod068_mizarinit_data_141;

        for (i = 0; i < JFG_ROCK_DEBRIS_COUNT; i++) {
            JfgMizarCommonObj *spawned;

            debris_setup.pos_x = (s16)(mathRnd(-0x0F, 0x0F) + (s32)rock->pos.x);
            debris_setup.pos_y = (s16)(mathRnd(-0x0F, 0x0F) + (s32)rock->pos.y);
            debris_setup.pos_z = (s16)(mathRnd(-0x0F, 0x0F) + (s32)rock->pos.z);
            debris_setup.yaw = (s16)mathRnd(debris_yaw_min, debris_yaw_max);
            debris_setup.pitch = (s16)mathRnd(debris_pitch_min, debris_pitch_max);
            debris_setup.speed = state->speed;
            debris_setup.scale = rock->scale * 0.75f;

            spawned = jfgMizarSetupObject(&debris_setup, 1);
            if (spawned != NULL) {
                spawned->sub_data = NULL;
            }
        }
    }

    if ((effect_flags & JFG_ROCK_FX_IMPACT) != 0) {
        Wave6aModsBossesJfgMizarImpactSetup impact_setup = {0};
        JfgMizarCommonObj *spawned;

        impact_setup.type_id = JFG_ROCK_OBJ_IMPACT;
        impact_setup.pos_x = (s16)(s32)rock->pos.x;
        impact_setup.pos_y = (s16)(s32)rock->pos.y;
        impact_setup.pos_z = (s16)(s32)rock->pos.z;
        impact_setup.damage = (s16)Arctanf(rock->vel.x, rock->vel.z);
        impact_setup.start_time = state->speed / 10.0f;
        impact_setup.end_time = rock->scale;

        spawned = jfgMizarSetupObject(&impact_setup, 1);
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }
    }

    if ((effect_flags & JFG_ROCK_FX_SHAKE) != 0) {
        camStartShake(0, 0.0f, 0.0f, JFG_ROCK_SHAKE_DECAY_SEC, (s32)(state->speed * rock->scale));
    }

    if ((effect_flags & JFG_ROCK_FX_SND_SHATTER) != 0) {
        jfgMizarPlaySndXYZ(JFG_ROCK_SND_SHATTER, rock->pos, 4U, NULL);
    }

    if ((effect_flags & JFG_ROCK_FX_SND_EXPLODE) != 0) {
        jfgMizarPlaySndXYZ(JFG_ROCK_SND_EXPLODE, rock->pos, 4U, NULL);
    }

    if (((OpaquePtr)rock == gMod068_mizarinit_data_41) && (gMod068_mizarinit_data_40 != 0)) {
        amSndStopXYZ(gMod068_mizarinit_data_40);
        gMod068_mizarinit_data_41 = NULL;
    }

    rock->trigger_mask = 2;
    partAdjustScaling(rock->scale);
    partUpdateTriggers(rock, ticks);
    gMod068_mizarinit_data_39 -= 1;
    objFreeObject(rock);
}

static void rockstormUpdateFlight(JfgMizarCommonObj *rock, JfgRockstormState *state, s32 ticks, f32 dt) {
    Vec3f target_pos;
    Vec3f delta;
    f32 dist;

    if ((state->waypoint_idx >= 0) && ((s32)state->waypoint_idx < gMod068_mizarinit_data_33)) {
        target_pos = state->waypoints[state->waypoint_idx];
    } else if (gMod068_mizarinit_data_33 == (s32)state->waypoint_idx) {
        JfgMizarCommonObj *player = jfgMizarGetPlayerObj(0);

        target_pos.x = player->pos.x;
        target_pos.y = player->pos.y + JFG_ROCK_PLAYER_TARGET_Y;
        target_pos.z = player->pos.z;
    } else {
        target_pos.x = rock->pos.x + (rock->vel.x * dt);
        target_pos.y = rock->pos.y + (rock->vel.y * dt);
        target_pos.z = rock->pos.z + (rock->vel.z * dt);
    }

    delta.x = target_pos.x - rock->pos.x;
    delta.y = target_pos.y - rock->pos.y;
    delta.z = target_pos.z - rock->pos.z;
    dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));

    if (dist > 0.0f) {
        f32 steer_blend = 1.0f - Powerf(gMod068_mizarinit_data_142, ticks);
        f32 dir_len;
        Vec3f prev_pos;
        Vec3f next_pos;
        JfgRockTrackHit hit_info;

        delta.x /= dist;
        delta.y /= dist;
        delta.z /= dist;

        state->dir.x += (delta.x - state->dir.x) * steer_blend;
        state->dir.y += (delta.y - state->dir.y) * steer_blend;
        state->dir.z += (delta.z - state->dir.z) * steer_blend;

        dir_len = sqrtf((state->dir.x * state->dir.x) + (state->dir.y * state->dir.y) + (state->dir.z * state->dir.z));
        state->dir.x /= dir_len;
        state->dir.y /= dir_len;
        state->dir.z /= dir_len;

        rock->vel.x = state->dir.x * state->speed;
        rock->vel.y = state->dir.y * state->speed;
        rock->vel.z = state->dir.z * state->speed;

        prev_pos = rock->pos;
        next_pos.x = rock->pos.x + (rock->vel.x * dt);
        next_pos.y = rock->pos.y + (rock->vel.y * dt);
        next_pos.z = rock->pos.z + (rock->vel.z * dt);

        trackMakePolylist(
            1.0f,
            &prev_pos,
            &next_pos,
            &state->poly_radius,
            (s32)JFG_ROCK_POLY_EXCLUDE,
            0,
            NULL,
            0,
            0,
            0,
            0,
            0,
            0
        );

        if (trackGetIntersect(jfgMizarObjWord(rock), &prev_pos, &next_pos, state->poly_radius, 1U, &hit_info) != 0) {
            state->mode = JFG_ROCK_MODE_IMPACT;
            state->impact_normal = hit_info.normal;
            rock->pos.x = 0.0f;
            rock->pos.y = 0.0f;
            rock->pos.z = 0.0f;
            rock->rot_y = (s16)(rock->rot_y + (state->rot_speed * ticks));
            objMoveXYZ(rock, next_pos.x, next_pos.y, next_pos.z);
        } else {
            Vec3f step;
            f32 step_dot;
            f32 proj;

            step.x = next_pos.x - prev_pos.x;
            step.y = next_pos.y - prev_pos.y;
            step.z = next_pos.z - prev_pos.z;

            rock->rot_y = (s16)(rock->rot_y + (state->rot_speed * ticks));
            objMoveXYZ(rock, step.x, step.y, step.z);

            step_dot = (step.x * step.x) + (step.y * step.y) + (step.z * step.z);
            proj = (((target_pos.x - prev_pos.x) * step.x) + ((target_pos.y - prev_pos.y) * step.y) + ((target_pos.z - prev_pos.z) * step.z)) / step_dot;
            if ((state->waypoint_idx != -1) && (proj >= 0.0f) && (proj <= 1.0f)) {
                rockstormAdvanceWaypoint(rock, state);
            }

            if ((state->variant != 0) && (gMod068_mizarinit_data_33 == (s32)state->waypoint_idx)) {
                partAdjustScaling(rock->scale);
                rock->trigger_mask = 1;
                partUpdateTriggers(rock, ticks);
            }
        }
    } else {
        rockstormAdvanceWaypoint(rock, state);
    }

    if (((OpaquePtr)rock == gMod068_mizarinit_data_41) && (gMod068_mizarinit_data_40 != 0)) {
        f32 pitch_val = mizarinit_step_59(rock, state, dt);

        amSndSetXYZ(jfgMizarOpaqueFromWord(gMod068_mizarinit_data_40), rock->pos.x, rock->pos.y, rock->pos.z);
        amSndSetPitchXYZ(jfgMizarOpaqueFromWord(gMod068_mizarinit_data_40), ((s32)pitch_val) & 0xFF);
    }

    if (state->waypoint_idx == -1) {
        state->timeout_timer += dt / 60.0f;
        if (state->timeout_timer > 1.0f) {
            state->mode = JFG_ROCK_MODE_EXPLODE;
        }
    }
}

void rockstormControl(OpaquePtr obj_raw, s32 ticks) {
    JfgMizarCommonObj *rock = jfgMizarObjFromOpaque(obj_raw);
    JfgRockstormState *state = rock->state;
    f32 dt = (f32)ticks;
    s32 effect_flags = 0;
    s32 spark_yaw_min = 0;
    s32 spark_yaw_max = 0;
    s32 spark_pitch_min = 0;
    s32 spark_pitch_max = 0;
    s32 debris_yaw_min = 0;
    s32 debris_yaw_max = 0;
    s32 debris_pitch_min = 0;
    s32 debris_pitch_max = 0;

    if ((state->mode == JFG_ROCK_MODE_FLY) && (rock->hitbox->health_06 <= 0)) {
        state->mode = JFG_ROCK_MODE_EXPLODE;
    }

    if (gMod068_mizarinit_data_40 == 0) {
        jfgMizarPlaySndXYZ(JFG_ROCK_SND_LOOP, rock->pos, 1U, &gMod068_mizarinit_data_40);
        gMod068_mizarinit_data_41 = rock;
    }

    if (state->params != NULL) {
        f32 intensity_norm = (f32)state->params->intensity / 255.0f;

        state->color_r = (s8)(s32)((f32)state->params->r * intensity_norm);
        state->color_g = (s8)(s32)((f32)state->params->g * intensity_norm);
        state->color_b = (s8)(s32)((f32)state->params->b * intensity_norm);
    }

    switch (state->mode) {
        case JFG_ROCK_MODE_FLY:
            rockstormUpdateFlight(rock, state, ticks, dt);
            return;

        case JFG_ROCK_MODE_SHATTER:
            effect_flags = JFG_ROCK_FX_SPARKS | JFG_ROCK_FX_SND_SHATTER;
            spark_yaw_min = -JFG_ROCK_HALF_TURN;
            spark_yaw_max = JFG_ROCK_HALF_TURN - 1;
            spark_pitch_min = -0x3000;
            spark_pitch_max = 0x3000;
            break;

        case JFG_ROCK_MODE_EXPLODE: {
            s16 vel_yaw = (s16)(Arctanf(rock->vel.x, rock->vel.z) + JFG_ROCK_HALF_TURN);
            f32 horiz_speed = sqrtf((rock->vel.x * rock->vel.x) + (rock->vel.z * rock->vel.z));
            s16 vel_pitch = (s16)Arctanf(rock->vel.y, horiz_speed);

            effect_flags = JFG_ROCK_FX_SPARKS | JFG_ROCK_FX_DEBRIS | JFG_ROCK_FX_SND_EXPLODE;
            spark_yaw_min = -JFG_ROCK_HALF_TURN;
            spark_yaw_max = JFG_ROCK_HALF_TURN - 1;
            spark_pitch_min = -0x3000;
            spark_pitch_max = 0x3000;
            debris_yaw_min = (s32)vel_yaw - JFG_ROCK_SPREAD_ANGLE;
            debris_yaw_max = (s32)vel_yaw + JFG_ROCK_SPREAD_ANGLE;
            debris_pitch_min = (s32)vel_pitch - JFG_ROCK_SPREAD_ANGLE;
            debris_pitch_max = (s32)vel_pitch + JFG_ROCK_SPREAD_ANGLE;
            break;
        }

        case JFG_ROCK_MODE_IMPACT: {
            s16 norm_yaw;
            f32 norm_horiz;
            s16 norm_pitch;

            effect_flags = JFG_ROCK_FX_SPARKS | JFG_ROCK_FX_DEBRIS | JFG_ROCK_FX_SND_SHATTER;
            if ((state->waypoint_idx != -1) && (gMod068_mizarinit_data_33 == (s32)state->waypoint_idx)) {
                effect_flags |= JFG_ROCK_FX_SHAKE;
            }
            if (gMod068_mizarinit_data_139 <= state->impact_normal.y) {
                effect_flags |= JFG_ROCK_FX_IMPACT;
            }

            norm_yaw = (s16)(Arctanf(state->impact_normal.x, state->impact_normal.z) + JFG_ROCK_HALF_TURN);
            norm_horiz = sqrtf((state->impact_normal.z * state->impact_normal.z) + (state->impact_normal.x * state->impact_normal.x));
            norm_pitch = (s16)Arctanf(state->impact_normal.y, norm_horiz);

            spark_yaw_min = (s32)norm_yaw - JFG_ROCK_SPREAD_ANGLE;
            spark_yaw_max = (s32)norm_yaw + JFG_ROCK_SPREAD_ANGLE;
            debris_yaw_min = spark_yaw_min;
            debris_yaw_max = spark_yaw_max;
            spark_pitch_min = (s32)norm_pitch - JFG_ROCK_SPREAD_ANGLE;
            spark_pitch_max = (s32)norm_pitch + JFG_ROCK_SPREAD_ANGLE;
            debris_pitch_min = spark_pitch_min;
            debris_pitch_max = spark_pitch_max;
            break;
        }

        default:
            effect_flags = 0;
            break;
    }

    rockstormSpawnShatterEffects(
        rock,
        state,
        ticks,
        effect_flags,
        spark_yaw_min,
        spark_yaw_max,
        spark_pitch_min,
        spark_pitch_max,
        debris_yaw_min,
        debris_yaw_max,
        debris_pitch_min,
        debris_pitch_max
    );
}
