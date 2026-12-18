/* Butterfly object AI state machine and wing-flapping animation controller. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b06.h"

static void butterflyTurnTowards(JfgButterflyObj *obj, f32 dx, f32 dz, s16 turn_step) {
    s16 yaw_delta = (s16)(Arctanf(dx, dz) - obj->yaw);

    if (yaw_delta < 0) {
        if (-turn_step < yaw_delta) {
            obj->yaw = (s16)(obj->yaw + yaw_delta);
        } else {
            obj->yaw = (s16)(obj->yaw - turn_step);
        }
    } else if (yaw_delta > 0) {
        if (yaw_delta < turn_step) {
            obj->yaw = (s16)(obj->yaw + yaw_delta);
        } else {
            obj->yaw = (s16)(obj->yaw + turn_step);
        }
    }
}

static void butterflyAdvancePhase(JfgButterflyObj *obj, f32 step) {
    obj->anim_phase += step;
    if (obj->anim_phase >= 1.0f) {
        obj->anim_phase -= 1.0f;
    }
}

static void butterflyRampTurnRate(JfgButterflyState *state, s32 delta_frames) {
    if (state->turn_speed < JFG_BUTTERFLY_TURN_RATE_MAX) {
        state->turn_speed = (s16)(state->turn_speed + (delta_frames * JFG_BUTTERFLY_TURN_RATE_STEP));
        if (state->turn_speed >= (JFG_BUTTERFLY_TURN_RATE_MAX + 1)) {
            state->turn_speed = JFG_BUTTERFLY_TURN_RATE_MAX;
        }
    }
}

static void butterflyTryAcquireTarget(
    JfgButterflyState *state,
    const JfgButterflyHomeParams *home_params,
    u16 player_lock_ticks,
    JfgButterflyTargetObj **hit_players
) {
    f32 radius = (f32)home_params->radius;
    f32 origin_x = (f32)home_params->origin_x;
    f32 origin_z = (f32)home_params->origin_z;
    s16 hit_count = (s16)hitPlayer(
        origin_x,
        0.0f,
        origin_z,
        radius,
        1,
        jfgButterflyTargetsWord(hit_players)
    );

    if (hit_count > 0) {
        state->timer_104 = player_lock_ticks;
        state->ai_state = JFG_BUTTERFLY_STATE_CHASE;
        state->target_obj = hit_players[0];
    } else {
        OpaquePtr target_raw = butterflyinit_step_1(origin_x, 0.0f, origin_z, radius, 1);

        state->target_obj = target_raw;
        if (target_raw != NULL) {
            state->timer_104 = JFG_BUTTERFLY_TARGET_LOCK_TICKS;
            state->ai_state = JFG_BUTTERFLY_STATE_CHASE;
        }
    }
}

void butterflyControl(BytePtr obj_raw_bytes, s32 delta_frames) {
    OpaquePtr obj_raw = obj_raw_bytes;
    JfgButterflyObj *obj = obj_raw;
    const JfgButterflyHomeParams *home_params = obj->home_params;
    JfgButterflyState *state = obj->state;
    JfgButterflyTargetObj *hit_players[JFG_BUTTERFLY_CIRCLE_MAX_PLAYERS] = {0};
    s32 is_moth = (home_params->subtype == JFG_BUTTERFLY_SUBTYPE_MOTH);
    s16 initial_turn_speed = state->turn_speed;
    s16 abs_turn_speed = (initial_turn_speed < 0) ? (s16)(-initial_turn_speed) : initial_turn_speed;
    s16 turn_step = (s16)(abs_turn_speed * delta_frames);
    f32 accel_y = gMod080_butterflyinit_data_4;
    f32 max_speed = JFG_BUTTERFLY_BASE_MAX_SPEED;
    f32 delta_f = (f32)delta_frames;
    JfgButterflyWingVtx *verts;
    f32 phase_scale;
    s32 wing_angle;
    s32 sin_val;
    s32 cos_val;
    u8 buf_idx;

    if (is_moth) {
        accel_y *= gMod080_butterflyinit_data_5;
        max_speed *= gMod080_butterflyinit_data_6;
    }

    switch (state->ai_state) {
    case JFG_BUTTERFLY_STATE_IDLE:
        state->speed = 0.0f;
        butterflyTryAcquireTarget(state, home_params, JFG_BUTTERFLY_TARGET_LOCK_TICKS, hit_players);
        butterflyAdvancePhase(obj, delta_f * gMod080_butterflyinit_data_7);
        if (is_moth) {
            obj->anim_phase = gMod080_butterflyinit_data_8;
        }
        break;

    case JFG_BUTTERFLY_STATE_RETURN:
    case JFG_BUTTERFLY_STATE_RECALL: {
        f32 dx = obj->pos.x - (f32)home_params->origin_x;
        f32 dz = obj->pos.z - (f32)home_params->origin_z;
        f32 dy_target = (f32)home_params->origin_y - obj->pos.y;

        butterflyRampTurnRate(state, delta_frames);
        butterflyTurnTowards(obj, dx, dz, turn_step);

        if (dy_target < 0.0f) {
            obj->vel.y -= accel_y * delta_f;
            if (obj->vel.y < dy_target) {
                obj->vel.y = dy_target;
            }
        } else if (dy_target > 0.0f) {
            obj->vel.y += accel_y * delta_f;
            if (obj->vel.y > dy_target) {
                obj->vel.y = dy_target;
            }
        } else {
            obj->vel.y = 0.0f;
        }

        if (state->ai_state == JFG_BUTTERFLY_STATE_RETURN) {
            butterflyTryAcquireTarget(state, home_params, JFG_BUTTERFLY_TARGET_SHORT_TICKS, hit_players);
        }

        if (state->ai_state != JFG_BUTTERFLY_STATE_CHASE) {
            f32 dy = obj->pos.y - (f32)home_params->origin_y;

            if (sqrtf((dx * dx) + (dy * dy) + (dz * dz)) < JFG_BUTTERFLY_ARRIVE_DIST) {
                objMoveXYZnocheck();
                objMoveXYZ(obj, -dx, -dy, -dz);
                obj->vel.y = 0.0f;
                state->ai_state = JFG_BUTTERFLY_STATE_IDLE;
                state->speed = 0.0f;
            }
        }

        butterflyAdvancePhase(obj, gMod080_butterflyinit_data_9 * delta_f);
        break;
    }

    case JFG_BUTTERFLY_STATE_CHASE: {
        const Vec3f *target_pos = &state->target_obj->hitbox->pos;
        f32 tdx = target_pos->x - (f32)home_params->origin_x;
        f32 tdz = target_pos->z - (f32)home_params->origin_z;
        f32 max_home_dist = (f32)(home_params->radius * 2);

        butterflyRampTurnRate(state, delta_frames);

        if ((max_home_dist * max_home_dist) < ((tdx * tdx) + (tdz * tdz))) {
            state->target_obj = NULL;
            butterflyTryAcquireTarget(state, home_params, JFG_BUTTERFLY_TARGET_LOCK_TICKS, hit_players);
        }

        if (state->target_obj != NULL) {
            const Vec3f *chase_pos = &state->target_obj->hitbox->pos;
            f32 dx = obj->pos.x - chase_pos->x;
            f32 dz = obj->pos.z - chase_pos->z;
            f32 dy_target = chase_pos->y - obj->pos.y;

            butterflyTurnTowards(obj, dx, dz, turn_step);

            if (dy_target < 0.0f) {
                obj->vel.y -= accel_y * delta_f;
                if (obj->vel.y < dy_target) {
                    obj->vel.y = dy_target;
                }
            } else if (dy_target > 0.0f) {
                obj->vel.y += accel_y * delta_f;
                if (obj->vel.y > dy_target) {
                    obj->vel.y = dy_target;
                }
            }

            if (((dx * dx) + (dz * dz)) < JFG_BUTTERFLY_CIRCLE_ENTER_DIST_SQ) {
                state->ai_state = JFG_BUTTERFLY_STATE_CIRCLE;
            }
        } else {
            state->ai_state = JFG_BUTTERFLY_STATE_RETURN;
        }

        butterflyAdvancePhase(obj, gMod080_butterflyinit_data_10 * delta_f);
        break;
    }

    case JFG_BUTTERFLY_STATE_CIRCLE: {
        f32 hdx = obj->pos.x - (f32)home_params->origin_x;
        f32 hdz = obj->pos.z - (f32)home_params->origin_z;
        f32 max_home_dist = (f32)(home_params->radius * 2);

        if (initial_turn_speed >= (JFG_BUTTERFLY_TURN_RATE_MIN + 1)) {
            state->turn_speed = (s16)(initial_turn_speed - (delta_frames * JFG_BUTTERFLY_TURN_RATE_STEP));
            if (state->turn_speed < JFG_BUTTERFLY_TURN_RATE_MIN) {
                state->turn_speed = JFG_BUTTERFLY_TURN_RATE_MIN;
            }
        }

        if ((max_home_dist * max_home_dist) < ((hdx * hdx) + (hdz * hdz))) {
            state->ai_state = JFG_BUTTERFLY_STATE_RECALL;
        } else {
            if (delta_frames < (s32)state->timer_104) {
                state->timer_104 = (u16)(state->timer_104 - delta_frames);
            } else {
                s16 hit_count;

                state->timer_104 = 0;
                hit_count = (s16)hitPlayer(
                    obj->pos.x,
                    0.0f,
                    obj->pos.z,
                    JFG_BUTTERFLY_CIRCLE_SEARCH_RADIUS,
                    1,
                    jfgButterflyTargetsWord(hit_players)
                );
                if (hit_count == 0) {
                    state->target_obj = NULL;
                    state->ai_state = JFG_BUTTERFLY_STATE_RETURN;
                } else {
                    s16 chosen = hit_count;

                    if (chosen >= 2) {
                        chosen = (s16)mathRnd(1, hit_count);
                    }
                    state->timer_104 = JFG_BUTTERFLY_TARGET_LOCK_TICKS;
                    state->target_obj = hit_players[(s16)(chosen - 1)];
                }
            }

            if (state->ai_state == JFG_BUTTERFLY_STATE_CIRCLE) {
                const Vec3f *target_pos = &state->target_obj->hitbox->pos;
                f32 dx = obj->pos.x - target_pos->x;
                f32 dz = obj->pos.z - target_pos->z;

                if (gMod080_butterflyinit_data_11 < ((dx * dx) + (dz * dz))) {
                    state->ai_state = JFG_BUTTERFLY_STATE_CHASE;
                } else {
                    f32 target_y;

                    if (mathRnd(0, JFG_BUTTERFLY_CIRCLE_FLIP_ROLL_MAX) >= JFG_BUTTERFLY_CIRCLE_FLIP_THRESHOLD) {
                        state->turn_speed = (s16)(-state->turn_speed);
                    }
                    obj->yaw = (s16)(obj->yaw + (delta_frames * state->turn_speed));

                    target_y = target_pos->y;
                    if ((target_y + JFG_BUTTERFLY_CIRCLE_HEIGHT_PAD) < obj->pos.y) {
                        state->bob_dir = 0;
                    } else if (obj->pos.y < target_y) {
                        state->bob_dir = 1;
                    }

                    if (state->bob_dir != 0) {
                        obj->vel.y += accel_y * delta_f;
                    } else {
                        obj->vel.y -= accel_y * delta_f;
                    }
                    obj->yaw = (s16)(obj->yaw + state->turn_speed);
                }
            }
        }

        butterflyAdvancePhase(obj, gMod080_butterflyinit_data_12 * delta_f);
        break;
    }

    case JFG_BUTTERFLY_STATE_DYING:
        obj->trigger_active = 1;
        partUpdateTriggers(obj, delta_frames);
        state->fade_scale += gMod080_butterflyinit_data_13 * delta_f;
        state->alpha_primary -= delta_frames * JFG_BUTTERFLY_ALPHA_STEP_PRIMARY;
        if (state->alpha_primary < JFG_BUTTERFLY_ALPHA_FADE_FLOOR) {
            state->alpha_primary = JFG_BUTTERFLY_ALPHA_FADE_FLOOR;
            state->alpha_secondary -= delta_frames * JFG_BUTTERFLY_ALPHA_STEP_SECONDARY;
            if (state->alpha_secondary <= 0) {
                state->alpha_secondary = 0;
                objFreeObject(obj);
            }
        }
        break;

    default:
        break;
    }

    if (state->ai_state != JFG_BUTTERFLY_STATE_IDLE) {
        if (state->speed < max_speed) {
            state->speed += JFG_BUTTERFLY_SPEED_ACCEL * delta_f;
            if (state->speed > max_speed) {
                state->speed = max_speed;
            }
        }
    }

    if (state->speed != 0.0f) {
        u8 cur_state = state->ai_state;

        if (cur_state != JFG_BUTTERFLY_STATE_DYING) {
            f32 max_vel_y = (cur_state != JFG_BUTTERFLY_STATE_CIRCLE)
                ? gMod080_butterflyinit_data_14
                : gMod080_butterflyinit_data_15;

            if (is_moth) {
                max_vel_y *= gMod080_butterflyinit_data_16;
            }
            if (obj->vel.y < -max_vel_y) {
                obj->vel.y = -max_vel_y;
            }
            if (obj->vel.y > max_vel_y) {
                obj->vel.y = max_vel_y;
            }
            if (state->speed != 0.0f) {
                obj->vel.x = Sinf((u32)(s32)obj->yaw) * -state->speed;
                obj->vel.z = Cosf((s32)obj->yaw) * -state->speed;
                objMoveXYZ(obj, obj->vel.x, obj->vel.y, obj->vel.z);
            }
        }
    }

    buf_idx = (u8)(1U - state->wing_buf_idx);
    state->wing_buf_idx = buf_idx;
    verts = state->wing_verts[buf_idx];
    phase_scale = is_moth ? JFG_BUTTERFLY_PHASE_SCALE_MOTH : JFG_BUTTERFLY_PHASE_SCALE_NORMAL;
    wing_angle = (s32)(obj->anim_phase * phase_scale);

    sin_val = (s32)(Sinf((u32)wing_angle) * JFG_BUTTERFLY_WING_SCALE);
    cos_val = (s32)(Cosf(wing_angle) * JFG_BUTTERFLY_WING_SCALE);
    if (sin_val < 0) {
        sin_val = -sin_val;
    }
    if (!is_moth && (cos_val < 0)) {
        cos_val = -cos_val;
    }

    verts[0].x = (s16)(-sin_val);
    verts[0].y = (s16)cos_val;
    verts[1].x = (s16)(-sin_val);
    verts[1].y = (s16)cos_val;
    verts[4].x = (s16)sin_val;
    verts[4].y = (s16)cos_val;
    verts[5].x = (s16)sin_val;
    verts[5].y = (s16)cos_val;
}
