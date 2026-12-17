/* Flamethrower particle emission and per-frame physics, lighting, and ember updates. */

#include "game_api.h"
#include "subsystems/wave7_mods_ai_b05.h"

void flamethrowerFire(
    OpaquePtr state_raw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 pitch,
    s16 yaw,
    s32 emit_ticks
) {
    JfgFlamethrowerState *state = state_raw;
    JfgFlamethrowerOwnerObj *owner = state->owner;
    s32 anim_flags = JFG_FLAME_SPR_ANIM_FLAGS;
    Vec3f ray_start;
    BytePtr sprite_ptr;
    u32 emit_budget;

    ray_start.x = pos_x;
    ray_start.y = pos_y;
    ray_start.z = pos_z;

    if (owner->obj_type == JFG_FLAME_OBJ_PLAYER) {
        JfgFlamePlayerState *player_state = owner->state_ptr;

        if (player_state->flame_sfx_active != 1U) {
            if (player_state->snd_handle != 0) {
                jfgFlameStopSnd(player_state->snd_handle);
            }
            amSndPlay(1, &player_state->snd_handle);
            player_state->flame_sfx_active = 1U;
        }
    }
    sprite_ptr = jfgFlameGetSpritePtr(owner);

    emit_budget = (jfgFlameGetEmitBudget(state) + (u32)emit_ticks) & 0x3FU;
    jfgFlameSetEmitBudget(state, emit_budget);

    while (emit_budget >= 2U) {
        u32 head_idx = jfgFlameGetHeadIdx(state);
        JfgFlamethrowerParticle *particle = &state->particles[head_idx];

        if (particle->life <= 0) {
            s32 sub_steps;
            s16 angles[3];
            f32 scale_decay = gMod095_flamethrowerdraw_data_4;

            particle->life = JFG_FLAME_PARTICLE_LIFE;
            particle->fade_delay = JFG_FLAME_PARTICLE_FADE_DELAY;
            particle->alpha = JFG_FLAME_PARTICLE_ALPHA_INIT;
            particle->alpha_step = JFG_FLAME_PARTICLE_ALPHA_STEP;
            particle->pos.x = pos_x;
            particle->pos.y = pos_y;
            particle->pos.z = pos_z;
            particle->scale = ((f32)mathRnd(0, JFG_FLAME_RND_SCALE_MAX) * gMod095_flamethrowerdraw_data_3) + 1.0f;
            particle->anim_frame = (f32)mathRnd(0, (s32)sprite_ptr[0]);
            particle->owner_vel = owner->vel;

            angles[0] = pitch;
            angles[1] = yaw;
            angles[2] = 0;
            particle->vel.x = 0.0f;
            particle->vel.y = 0.0f;
            particle->vel.z = -2.0f;
            mathOneFloatPY(angles, &particle->vel);

            sub_steps = (s32)jfgFlameGetEmitBudget(state) - 2;
            if (sub_steps != 0) {
                f32 dt = (f32)sub_steps;
                s32 step;
                JfgFlameTrackRayHit ray_hit;

                particle->life = (s16)((s32)particle->life - sub_steps);
                particle->fade_delay = (s16)((s32)particle->fade_delay - sub_steps);

                for (step = 0; step < sub_steps; step++) {
                    particle->scale *= scale_decay;
                }

                particle->pos.x += (particle->vel.x + particle->owner_vel.x) * dt;
                particle->pos.y += (particle->vel.y + particle->owner_vel.y) * dt;
                particle->pos.z += (particle->vel.z + particle->owner_vel.z) * dt;

                if (trackNearestIntersection(0, &ray_start, &particle->pos, &ray_hit, 0, 0) != 0) {
                    particle->pos = ray_hit.hit_pos;
                }
                texAnimateSprite(sprite_ptr, &anim_flags, JFG_FLAME_SPR_ANIM_SPEED, &particle->anim_frame, emit_ticks);
            }

            head_idx = jfgFlameGetHeadIdx(state);
            if (head_idx == (u32)(JFG_FLAME_MAX_PARTICLES - 1)) {
                head_idx = 0U;
            } else {
                head_idx += 1U;
            }
            jfgFlameSetHeadIdx(state, head_idx);
            jfgFlameSetActiveCount(state, (jfgFlameGetActiveCount(state) + 1U) & 0x3FU);
        }

        emit_budget = (jfgFlameGetEmitBudget(state) - 2U) & 0x3FU;
        jfgFlameSetEmitBudget(state, emit_budget);
    }
}

void flamethrowerUpdate(
    OpaquePtr state_raw,
    f32 light_x,
    f32 light_y,
    f32 light_z,
    s32 delta_ticks
) {
    JfgFlamethrowerState *state = state_raw;
    JfgFlamethrowerOwnerObj *owner = state->owner;
    s32 anim_flags = JFG_FLAME_SPR_ANIM_FLAGS;
    u32 active_count = jfgFlameGetActiveCount(state);
    BytePtr sprite_ptr;
    f32 scale_decay;
    s32 idx;

    if (active_count != 0U) {
        runlinkSetDestructTimer(gMod095_flamethrowerdraw_data_2, 2, 2);
        active_count = jfgFlameGetActiveCount(state);
    }

    if (active_count != 0U) {
        JfgFlameLight *light = state->light;

        if (light == NULL) {
            light = addObjectLight(0, jfgFlameLightDesc());
            state->light = light;
            active_count = jfgFlameGetActiveCount(state);
        }
        if (light != NULL) {
            s32 intensity = (s32)(active_count << JFG_FLAME_LIGHT_INTENSITY_SHIFT);

            if (intensity >= 0x100) {
                intensity = JFG_FLAME_LIGHT_MAX_INTENSITY;
            }
            light->intensity = (u8)intensity;
            state->light->intensity_f = (f32)intensity;
            state->light->pos.x = light_x;
            state->light->pos.y = light_y;
            state->light->pos.z = light_z;
            active_count = jfgFlameGetActiveCount(state);
        }
    } else if (state->light != NULL) {
        killLight(state->light);
        state->light = NULL;
        active_count = jfgFlameGetActiveCount(state);
    }

    if (active_count == 0U) {
        return;
    }

    if ((state->control & JFG_FLAME_CTRL_EXTINGUISH) != 0U) {
        for (idx = 0; idx < JFG_FLAME_MAX_PARTICLES; idx++) {
            JfgFlamethrowerParticle *particle = &state->particles[idx];

            if (particle->life > 0) {
                particle->fade_delay = 0;
                particle->alpha_step = (u8)((s32)particle->alpha / (s32)particle->life);
            }
        }
    }

    sprite_ptr = jfgFlameGetSpritePtr(owner);
    scale_decay = gMod095_flamethrowerdraw_data_5;

    for (idx = 0; idx < JFG_FLAME_MAX_PARTICLES; idx++) {
        JfgFlamethrowerParticle *particle = &state->particles[idx];

        if (particle->life <= 0) {
            continue;
        }

        particle->life = (s16)((s32)particle->life - delta_ticks);
        if (particle->life <= 0) {
            jfgFlameSetActiveCount(state, (jfgFlameGetActiveCount(state) - 1U) & 0x3FU);
            continue;
        }

        if (particle->fade_delay <= 0) {
            s32 alpha_drop = (s32)particle->alpha_step * delta_ticks;

            if (alpha_drop < (s32)particle->alpha) {
                particle->alpha = (u8)((s32)particle->alpha - alpha_drop);
            } else {
                particle->alpha = 0U;
            }
        } else {
            particle->fade_delay = (s16)((s32)particle->fade_delay - delta_ticks);
        }

        if (delta_ticks > 0) {
            s32 step;

            for (step = 0; step < delta_ticks; step++) {
                particle->scale *= scale_decay;
            }
        }

        {
            Vec3f prev_pos = particle->pos;
            f32 dt = (f32)delta_ticks;
            JfgFlameTrackRayHit ray_hit;

            particle->pos.x += (particle->vel.x + particle->owner_vel.x) * dt;
            particle->pos.y += (particle->vel.y + particle->owner_vel.y) * dt;
            particle->pos.z += (particle->vel.z + particle->owner_vel.z) * dt;

            if (trackNearestIntersection(0, &prev_pos, &particle->pos, &ray_hit, 0, 0) != 0) {
                particle->pos = ray_hit.hit_pos;
                if (ray_hit.hit_obj_word != 0) {
                    JfgFlamethrowerOwnerObj *hit_obj = jfgFlameObjFromWord(ray_hit.hit_obj_word);

                    if (hit_obj->obj_type == JFG_FLAME_OBJ_BURNABLE) {
                        hit_obj->burn_heat += delta_ticks * JFG_FLAME_HEAT_PER_TICK;
                    } else if ((hit_obj->obj_type == JFG_FLAME_OBJ_ICE_BLOCK) && (hit_obj->ice_state != NULL)) {
                        hit_obj->ice_state->melting = 1;
                        hit_obj->ice_state->heat = (s16)((s32)hit_obj->ice_state->heat + (delta_ticks * JFG_FLAME_HEAT_PER_TICK));
                    }
                }
            }
        }

        texAnimateSprite(sprite_ptr, &anim_flags, JFG_FLAME_SPR_ANIM_SPEED, &particle->anim_frame, delta_ticks);
        scale_decay = gMod095_flamethrowerdraw_data_6;
    }

    if ((multiPlayerGame == 0U) && (mathRnd(0, 3) == 0)) {
        s32 ember_idx = (s32)jfgFlameGetHeadIdx(state) - mathRnd(1, 4);
        JfgFlamethrowerParticle *ember_src;

        if (ember_idx < 0) {
            ember_idx += JFG_FLAME_MAX_PARTICLES;
        }
        ember_src = &state->particles[ember_idx];

        if (ember_src->life >= JFG_FLAME_EMBER_MIN_LIFE) {
            JfgFlameEmberSetup setup;
            JfgFlameSpawnedObj *spawned;

            setup.type_id = JFG_FLAME_SETUP_EMBER_TYPE;
            setup.setup_flags_02 = JFG_FLAME_SETUP_EMBER_FLAGS;
            setup.setup_flags_03 = 0U;
            setup.pos_x = (s16)(s32)ember_src->pos.x;
            setup.pos_y = (s16)(s32)ember_src->pos.y;
            setup.pos_z = (s16)(s32)ember_src->pos.z;
            setup.param_0E = 0;
            setup.param_10 = 0.0f;

            spawned = jfgFlameSpawnEmber(&setup);
            spawned->owner_obj_3C = 0;
        }
    }
}
