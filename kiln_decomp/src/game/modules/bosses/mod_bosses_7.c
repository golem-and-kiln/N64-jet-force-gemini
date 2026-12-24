/* Mizar boss animation event dispatcher, angle-step helper, fireball, and eye-beam handlers. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b12.h"

static void mizarFireBallTriggerImpact(Wave6aModsBossesJfgMizarObjV6 *fireball_obj, JfgMizarFireballState *state) {
    s32 *sfx_handles = jfgMizarFireballSfxHandles();

    if (gMod068_mizarinit_data_51 == 0) {
        gMod068_mizarinit_data_51 = 1;
        state->phase_17 = 1;
        fireball_obj->anim_frame = 0.0f;
    } else {
        state->phase_17 = 2;
    }

    if (sfx_handles[gMod068_mizarinit_data_50] == 0) {
        jfgMizarPlaySfxXYZ(
            JFG_MIZAR_FIREBALL_SFX_EXPLODE,
            &fireball_obj->pos,
            4U,
            &sfx_handles[gMod068_mizarinit_data_50]
        );
        gMod068_mizarinit_data_50 ^= 1;
    }
}

void mizarinit_step_56(OpaquePtr obj_raw, OpaquePtr state_raw, s32 anim_id, s32 blend_bits) {
    Wave6aModsBossesJfgMizarObjV6 *mizar_obj = obj_raw;

    (void)state_raw;

    if (anim_id != (s32)mizar_obj->anim_id_3B) {
        objAnimSetMove(mizar_obj, (s8)anim_id, jfgMizarBitsToF32(blend_bits));
        gMod068_mizarinit_bss_3 += 1;
    }
}

void mizarinit_step_57(f32 obj_raw_f32, OpaquePtr state_raw, s32 unused_a2, f32 dt) {
    Wave6aModsBossesJfgMizarObjV6 *mizar_obj = jfgMizarObjFromStep57Arg(obj_raw_f32);
    Wave6aModsBossesJfgMizarStateV8 *state = state_raw;
    s8 anim_id = mizar_obj->anim_id_3B;
    f32 anim_rate = ((anim_id >= 0) && (anim_id < JFG_MIZAR_ANIM_RATE_COUNT)) ? kMizarAnimRates[anim_id] : 0.0f;
    f32 prev_frame = mizar_obj->anim_frame;
    f32 next_frame = prev_frame + (anim_rate * dt);
    s32 next_anim = JFG_MIZAR_ANIM_NONE;
    f32 trigger_frame;

    (void)unused_a2;

    state->anim_events_4C = 0;

    switch ((s32)anim_id) {
    case 6:
        trigger_frame = gMod068_mizarinit_data_114;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            if (state->variant_0F != 0U) {
                state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_40;
            } else {
                state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_80;
            }
        }
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 7:
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_8;
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_0;
        }
        break;

    case 12:
        trigger_frame = gMod068_mizarinit_data_115;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_1;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_13;
        }
        break;

    case 14:
        trigger_frame = gMod068_mizarinit_data_116;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_2;
        }
        trigger_frame = gMod068_mizarinit_data_117;
        if ((mizar_obj->anim_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_3;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_13;
        }
        break;

    case 15:
        trigger_frame = gMod068_mizarinit_data_118;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_4;
            state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_10;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_16;
        }
        break;

    case 17:
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_13;
        }
        break;

    case 18:
        trigger_frame = gMod068_mizarinit_data_119;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_5;
        }
        break;

    case 19:
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 20:
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_21;
        }
        break;

    case 22:
        trigger_frame = gMod068_mizarinit_data_120;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_6;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_13;
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_7;
        }
        break;

    case 23:
        trigger_frame = gMod068_mizarinit_data_121;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_20;
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_8;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_24;
        }
        break;

    case 25:
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_13;
        }
        break;

    case 26:
        if ((prev_frame <= 0.5f) && (next_frame >= 0.5f)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_9;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_27;
        }
        break;

    case 28:
    case 29:
    case 30:
    case 31:
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_13;
        }
        break;

    case 32:
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_2;
        }
        break;

    case 34:
        trigger_frame = gMod068_mizarinit_data_122;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_10;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_35;
        }
        break;

    case 35:
        trigger_frame = gMod068_mizarinit_data_123;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_2000;
        }
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 37:
        trigger_frame = gMod068_mizarinit_data_124;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_200;
        } else {
            trigger_frame = gMod068_mizarinit_data_125;
            if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
                state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_11;
            }
        }
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 38:
        trigger_frame = gMod068_mizarinit_data_126;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_200;
        } else if ((prev_frame <= 0.5f) && (next_frame >= 0.5f)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_12;
        }
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 39:
        if ((prev_frame <= 0.5f) && (next_frame >= 0.5f)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_6;
        } else {
            trigger_frame = gMod068_mizarinit_data_127;
            if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
                state->anim_events_4C |= (JFG_MIZAR_ANIM_EVT_BIT_6 | JFG_MIZAR_ANIM_EVT_BIT_7);
            }
        }
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 40:
        trigger_frame = gMod068_mizarinit_data_128;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_4;
            state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_10;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_41;
        }
        break;

    case 42:
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 43:
        trigger_frame = gMod068_mizarinit_data_129;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_9;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_44;
        }
        break;

    case 45:
        if (next_frame >= 1.0f) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 47:
        trigger_frame = gMod068_mizarinit_data_130;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_13;
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_48;
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_DONE;
        }
        break;

    case 49:
        trigger_frame = gMod068_mizarinit_data_131;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            if (state->variant_0F != 0U) {
                state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_40;
            } else {
                state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_80;
            }
        }
        if (next_frame >= 1.0f) {
            next_anim = JFG_MIZAR_ANIM_NEXT_2;
        }
        break;

    case 50:
        trigger_frame = gMod068_mizarinit_data_132;
        if ((prev_frame <= trigger_frame) && (trigger_frame <= next_frame)) {
            state->anim_events_4C |= JFG_MIZAR_ANIM_EVT_BIT_14;
        }
        break;

    default:
        break;
    }

    objAnimDframe(mizar_obj, anim_rate, dt);
    if (next_anim >= 0) {
        mizarinit_step_56(mizar_obj, state, next_anim, 0);
    }
}

s16 mizarinit_step_58(s16 current, s16 target, s16 step_rate, s32 dt_ticks) {
    s16 step = (s16)(step_rate * dt_ticks);
    s32 cw_diff = ((s32)target - (s32)current) & 0xFFFF;
    s32 ccw_diff = ((s32)current - (s32)target) & 0xFFFF;

    if (ccw_diff >= cw_diff) {
        if (cw_diff < (s32)step) {
            return target;
        }
        return (s16)(current + step);
    }

    if (ccw_diff < (s32)step) {
        return target;
    }
    return (s16)(current - step);
}

void mizarFireBallInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    Wave6aModsBossesJfgMizarObjV6 *fireball_obj = obj_raw;
    const JfgMizarFireballSetup *setup = setup_raw;
    JfgMizarFireballState *state = fireball_obj->state_68;
    f32 base_radius = fireball_obj->def_40->model_info_50->radius_0C;

    fireball_obj->vel = setup->vel_10;
    state->speed_00 = setup->speed_0C;
    state->duration_0C = setup->dist_1C / setup->speed_0C;
    state->rot_speed_14 = setup->rot_speed_0A;
    fireball_obj->alpha_39 = JFG_MIZAR_FIREBALL_INIT_ALPHA;
    state->param_10 = setup->param_20;
    state->radius_04 = base_radius * fireball_obj->scale;

    jfgMizarInitObjectHit(
        fireball_obj,
        JFG_MIZAR_FIREBALL_HIT_HEALTH,
        1,
        JFG_MIZAR_FIREBALL_HIT_GROUP,
        0,
        0,
        0,
        base_radius,
        base_radius,
        -1.0f,
        1.0f,
        JFG_MIZAR_FIREBALL_HIT_FLAGS
    );
}

void mizarFireBallControl(OpaquePtr obj_raw, s32 dt) {
    Wave6aModsBossesJfgMizarObjV6 *fireball_obj = obj_raw;
    JfgMizarFireballState *state = fireball_obj->state_68;
    f32 dt_f = (f32)dt;
    s8 phase;

    if (gMod068_mizarinit_data_42 != 0) {
        state->fading_16 = 1;
    }

    phase = state->phase_17;
    if (phase == 0) {
        if (fireball_obj->hitbox_4C->health_06 <= 0) {
            mizarFireBallTriggerImpact(fireball_obj, state);
            phase = state->phase_17;
        } else {
            f32 speed = state->speed_00;
            f32 dx = speed * fireball_obj->vel.x * dt_f;
            f32 dy = speed * fireball_obj->vel.y * dt_f;
            f32 dz = speed * fireball_obj->vel.z * dt_f;
            Vec3f next_pos;
            Wave6aModsBossesJfgMizarIntersectHit intersect_hit;

            next_pos.x = fireball_obj->pos.x + dx;
            next_pos.y = fireball_obj->pos.y + dy;
            next_pos.z = fireball_obj->pos.z + dz;

            jfgMizarTrackMakePolylistSingle(&fireball_obj->pos, &next_pos, &state->radius_04);
            if (trackGetIntersect(
                    jfgMizarObjToWord(fireball_obj),
                    &fireball_obj->pos,
                    &next_pos,
                    state->radius_04,
                    1U,
                    &intersect_hit
                ) != 0) {
                fireball_obj->pos.x = 0.0f;
                fireball_obj->pos.y = 0.0f;
                fireball_obj->pos.z = 0.0f;
                objMoveXYZ(fireball_obj, next_pos.x, next_pos.y, next_pos.z);
                mizarFireBallTriggerImpact(fireball_obj, state);
                phase = state->phase_17;
            } else {
                f32 duration = state->duration_0C;
                f32 progress;
                s32 anim_flags;

                objMoveXYZ(fireball_obj, dx, dy, dz);
                state->timer_08 += dt_f;
                if (state->timer_08 >= duration) {
                    progress = 1.0f;
                } else {
                    progress = state->timer_08 / duration;
                }

                if (state->fading_16 != 0) {
                    s16 next_alpha;

                    state->speed_00 *= Powerf(gMod068_mizarinit_data_133, dt);
                    next_alpha = (s16)((s32)fireball_obj->alpha_39 - (dt * 4));
                    if (next_alpha <= 0) {
                        fireball_obj->alpha_39 = 0U;
                        state->phase_17 = 2;
                    } else {
                        fireball_obj->alpha_39 = (u8)next_alpha;
                    }
                    fireball_obj->scale = (5.0f * progress) + 1.0f;
                } else {
                    fireball_obj->scale = (5.0f * progress) + 1.0f;
                    fireball_obj->rot_z = (s16)(fireball_obj->rot_z + (state->rot_speed_14 * dt));
                    fireball_obj->alpha_39 = (u8)((s32)(200.0f * progress) + (s32)JFG_MIZAR_FIREBALL_INIT_ALPHA);
                    if (progress == 1.0f) {
                        state->phase_17 = 2;
                    }
                }

                anim_flags = 9;
                texAnimateSprite(
                    fireball_obj->def_40->assets_AC[0],
                    &anim_flags,
                    JFG_MIZAR_FIREBALL_FLY_ANIM_SPEED,
                    &fireball_obj->anim_frame,
                    dt
                );
                phase = state->phase_17;
            }
        }
    }

    if (phase == 1) {
        s32 anim_flags = 1;

        fireball_obj->sprite_idx_3A = 1;
        fireball_obj->rot_z = 0;
        fireball_obj->alpha_39 = JFG_MIZAR_FIREBALL_EXPLODE_ALPHA;
        if (texAnimateSprite(
                fireball_obj->def_40->assets_AC[1],
                &anim_flags,
                JFG_MIZAR_FIREBALL_EXP_ANIM_SPEED,
                &fireball_obj->anim_frame,
                dt
            ) != 0) {
            state->phase_17 = 2;
            gMod068_mizarinit_data_51 = 0;
        }
    } else if (phase == 2) {
        objFreeObject(fireball_obj);
    }
}

void mizarFireBallDraw(BytePtr *dl_ptr, BytePtr *mtx_ptr_raw, s32 vtx_ptr_raw, OpaquePtr obj_raw) {
    Wave6aModsBossesJfgMizarObjV6 *fireball_obj = obj_raw;
    s8 sprite_idx = fireball_obj->sprite_idx_3A;
    BytePtr sprite_asset = fireball_obj->def_40->assets_AC[sprite_idx];
    f32 draw_scale;

    if (sprite_idx == 0) {
        sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, 0U, 0xFFU, 0x28U);
        draw_scale = fireball_obj->scale;
    } else {
        sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, 0x96U, 0xFFU, 0x96U);
        draw_scale = fireball_obj->scale * gMod068_mizarinit_data_134;
    }

    jfgMizarDrawSprite(
        dl_ptr,
        mtx_ptr_raw,
        vtx_ptr_raw,
        sprite_asset,
        &fireball_obj->pos,
        0,
        draw_scale,
        fireball_obj->anim_frame,
        JFG_MIZAR_FIREBALL_SPR_FLAGS,
        fireball_obj->alpha_39
    );
    sprClearIA2ColOverride();
}

void mizarEyeBeamInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    Wave6aModsBossesJfgMizarObjV6 *beam_obj = obj_raw;
    const JfgMizarEyeBeamSetup *setup = setup_raw;
    JfgMizarEyeBeamState *state = beam_obj->state_68;
    f32 dx = (f32)setup->target_x_0A - beam_obj->pos.x;
    f32 dy = (f32)setup->target_y_0C - beam_obj->pos.y;
    f32 dz = (f32)setup->target_z_0E - beam_obj->pos.z;
    f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

    state->param_00 = setup->param_14;
    beam_obj->vel.x = setup->speed_10 * (dx / dist);
    beam_obj->vel.y = setup->speed_10 * (dy / dist);
    beam_obj->vel.z = setup->speed_10 * (dz / dist);

    jfgMizarInitObjectHit(
        beam_obj,
        JFG_MIZAR_EYEBEAM_HIT_HEALTH,
        1,
        JFG_MIZAR_EYEBEAM_HIT_GROUP,
        0,
        0,
        0,
        JFG_MIZAR_EYEBEAM_HIT_RADIUS,
        JFG_MIZAR_EYEBEAM_HIT_RADIUS,
        -1.0f,
        1.0f,
        JFG_MIZAR_EYEBEAM_HIT_FLAGS
    );
}

void mizarEyeBeamControl(OpaquePtr obj_raw, s32 dt) {
    Wave6aModsBossesJfgMizarObjV6 *beam_obj = obj_raw;
    JfgMizarEyeBeamState *state = beam_obj->state_68;

    if (state->phase_06 == 0) {
        if (beam_obj->hitbox_4C->health_06 <= 0) {
            state->hit_state_04 = 2;
        }

        if (state->hit_state_04 == 0) {
            Vec3f prev_pos = beam_obj->pos;
            f32 dt_f = (f32)dt;
            JfgMizarRayHit ray_hit;

            objMoveXYZ(
                beam_obj,
                beam_obj->vel.x * dt_f,
                beam_obj->vel.y * dt_f,
                beam_obj->vel.z * dt_f
            );
            state->hit_state_04 = (s16)trackNearestIntersection(
                jfgMizarObjToWord(beam_obj),
                &prev_pos,
                &beam_obj->pos,
                &ray_hit,
                0,
                0
            );
            if (state->hit_state_04 != 0) {
                objMoveXYZ(
                    beam_obj,
                    ray_hit.hit_pos.x - beam_obj->pos.x,
                    ray_hit.hit_pos.y - beam_obj->pos.y,
                    ray_hit.hit_pos.z - beam_obj->pos.z
                );
            }
            beam_obj->runtime_flags_84 = 1;
            partUpdateTriggers(beam_obj, dt);
            return;
        }

        {
            Wave6aModsBossesJfgMizarSparkDesc spark;
            s16 yaw = (s16)(beam_obj->rot_x - JFG_MIZAR_EYEBEAM_SPARK_YAW_OFFSET);
            f32 spark_scale = gMod068_mizarinit_data_135;
            s32 i;

            spark.pitch = JFG_MIZAR_EYEBEAM_SPARK_PITCH;
            spark.pos = beam_obj->pos;
            spark.tex_id = JFG_MIZAR_EYEBEAM_SPARK_TEX_ID;
            spark.life = JFG_MIZAR_EYEBEAM_SPARK_LIFE;
            spark.alpha = JFG_MIZAR_EYEBEAM_SPARK_ALPHA;
            spark.color_a = -1;
            spark.color_b = JFG_MIZAR_EYEBEAM_SPARK_COLOR_B;

            for (i = 0; i < JFG_MIZAR_EYEBEAM_SPARK_COUNT; i++) {
                spark.yaw = yaw;
                spark.speed = (f32)mathRnd(0x0A, 0x32) * spark_scale;
                spark.scale = (f32)mathRnd(0x0A, 0x32) * spark_scale;
                sparkAdd(&spark);
                yaw = (s16)(yaw + JFG_MIZAR_EYEBEAM_SPARK_PITCH);
            }
        }

        if (state->hit_state_04 == 1) {
            JfgMizarImpactSetup impact_setup;
            Wave6aModsBossesJfgMizarObjV6 *impact_obj;

            impact_setup.type_id = JFG_MIZAR_EYEBEAM_IMPACT_OBJ_TYPE;
            impact_setup.reserved_02 = 0;
            impact_setup.pos_x = (s16)(s32)beam_obj->pos.x;
            impact_setup.pos_y = (s16)(s32)beam_obj->pos.y;
            impact_setup.pos_z = (s16)(s32)beam_obj->pos.z;
            impact_setup.damage = 0;
            impact_setup.fade_delay = 2.0f;
            impact_setup.duration = 1.5f;

            impact_obj = jfgMizarSetupImpactObject(&impact_setup);
            if (impact_obj != NULL) {
                impact_obj->sub_data_3C = NULL;
            }
        }

        jfgMizarPlaySfxXYZ(JFG_MIZAR_EYEBEAM_SFX_IMPACT, &beam_obj->pos, 4U, NULL);
        camlightDelete(*beam_obj->light_ptr_78);
        state->hit_state_04 = 0;
        state->phase_06 = 1;
        return;
    }

    if (state->hit_state_04 == 0) {
        s32 anim_flags = 1;

        beam_obj->rot_z = 0;
        beam_obj->scale = 1.0f;
        if (texAnimateSprite(
                beam_obj->def_40->assets_AC[1],
                &anim_flags,
                JFG_MIZAR_EYEBEAM_EXP_ANIM_SPEED,
                &beam_obj->anim_frame,
                dt
            ) != 0) {
            state->hit_state_04 = 1;
        }
    } else {
        objFreeObject(beam_obj);
    }
}
