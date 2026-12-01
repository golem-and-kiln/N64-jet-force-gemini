/* Jet Force Gemini hit fragment physics, 6105 cart DMA check, frog AI, and jetpack refuel pad. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b07.h"

void hitfragmentControl(OpaquePtr frag_raw, s32 step_frames) {
    JfgHitFragObj *frag = frag_raw;
    JfgHitFragState *state = frag->state;
    s32 spin_step;
    s32 outcome;
    s32 sfx_id;

    runlinkSetDestructTimer(gMod097_hitfragmentinit_data_1, 2, 2);
    state->lifetime = (s16)(state->lifetime - step_frames);
    spin_step = (s32)state->spin_rate * step_frames;
    frag->rot_x = (s16)(frag->rot_x + (spin_step << 6));
    frag->rot_y = (s16)(frag->rot_y + (spin_step << 7));
    frag->rot_z = (s16)(frag->rot_z + (spin_step << 5));

    if ((frag->hitbox != NULL) && (frag->hitbox->health_06 <= 0)) {
        outcome = JFG_HITFRAG_HIT_DAMAGED;
    } else if (state->lifetime <= 0) {
        outcome = JFG_HITFRAG_EXPIRED;
    } else {
        outcome = JFG_HITFRAG_FLYING;
    }

    if (outcome == JFG_HITFRAG_FLYING) {
        f32 dt = (f32)step_frames;
        Vec3f prev_pos;
        JfgHitFragRayHit ray_hit;

        if (state->lifetime < 0x10) {
            state->alpha = (u8)(state->lifetime << 4);
        }

        prev_pos = frag->pos;
        objMoveXYZ(frag, frag->vel.x * dt, frag->vel.y * dt, frag->vel.z * dt);
        frag->trigger_state = 1;
        frag->vel.y -= dt * state->gravity;
        partUpdateTriggers(frag, step_frames);

        if (jfgFragTrackNearestIntersection(frag, &prev_pos, &frag->pos, &ray_hit) != 0) {
            objMoveXYZ(
                frag,
                ray_hit.hit_pos.x - frag->pos.x,
                ray_hit.hit_pos.y - frag->pos.y,
                ray_hit.hit_pos.z - frag->pos.z
            );
            frag->rot_x = 0;
            frag->rot_y = 0;
            frag->rot_z = 0;
            outcome = JFG_HITFRAG_HIT_SURFACE;
            if (((ray_hit.surface_flags & JFG_HITFRAG_SURF_WATER_MASK) != 0) &&
                ((ray_hit.surface_flags & JFG_HITFRAG_SURF_IGNORE_MASK) == 0)) {
                outcome = JFG_HITFRAG_HIT_WATER;
            }
        }
    }

    switch (outcome) {
    case JFG_HITFRAG_FLYING:
        return;

    case JFG_HITFRAG_HIT_SURFACE:
        frag->trigger_state = 2;
        if (jfgFragGetLevel()->env_sound_type == 0U) {
            sfx_id = JFG_HITFRAG_SFX_IMPACT_SOLID;
        } else {
            sfx_id = JFG_HITFRAG_SFX_IMPACT_DEFAULT;
        }
        break;

    case JFG_HITFRAG_HIT_WATER:
        frag->trigger_state = 0x0C;
        sfx_id = JFG_HITFRAG_SFX_SPLASH;
        break;

    case JFG_HITFRAG_HIT_DAMAGED:
        frag->trigger_state = 2;
        sfx_id = JFG_HITFRAG_SFX_IMPACT_DEFAULT;
        break;

    default:
        frag->trigger_state = 2;
        sfx_id = -1;
        break;
    }

    if (sfx_id >= 0) {
        jfgFragPlaySndXYZ((u16)((u32)sfx_id & 0xFFFFU), frag->pos, 4U, NULL);
    }
    partUpdateTriggers(frag, step_frames);
    objFreeObject(frag);
}

s32 osCartDmaTest4_6105(void) {
    u32 *sec_words = securitybuffer;

    if (sec_words != NULL) {
        romCopy(JFG_CART_DMA_TEST_ROM_OFFSET, sec_words, JFG_CART_DMA_TEST_SIZE);
        if ((sec_words[0] == JFG_CART_DMA_MAGIC_HI) && (sec_words[1] == JFG_CART_DMA_MAGIC_LO)) {
            return 1;
        }
    }
    return 0;
}

void frogInit(OpaquePtr frog_raw, OpaquePtr setup_raw) {
    JfgFrogObj *frog = frog_raw;
    const JfgFrogSetup *setup = setup_raw;
    JfgFrogState *state = frog->state;
    f32 roam_radius = (f32)setup->roam_radius;

    state->despawn_on_hit = setup->despawn_on_hit;
    state->home_pos = frog->pos;
    state->mode = JFG_FROG_MODE_IDLE;
    state->roam_radius = roam_radius;
    state->roam_radius_sq = roam_radius * roam_radius;
    state->hop_start_x = frog->pos.x;
    state->cooldown_timer = 0;
    state->alpha_3C = 0x100;
    state->scale_vec.x = 1.0f;
    state->scale_vec.y = 1.0f;
    state->scale_vec.z = 1.0f;
    state->hop_start_z = frog->pos.z;
    frog->part_index = 0;
}

void frogControl(OpaquePtr frog_raw, s32 step_frames) {
    JfgFrogObj *frog = frog_raw;
    JfgFrogState *state = frog->state;
    f32 dt = (f32)step_frames;
    /* Original binary checks an always-nonzero code word before scaling dt by gMod099_froginit_data_1. */
    f32 scaled_dt = dt;
    JfgFrogObj *hit_players[16];

    switch (state->mode) {
    case JFG_FROG_MODE_IDLE: {
        s32 start_hop = 0;

        objAnimSetFrame(frog, 0.0f);
        if (state->cooldown_timer > 0) {
            state->cooldown_timer = (s8)(state->cooldown_timer - step_frames);
        }

        if (jfgFrogHitPlayer(&frog->pos, JFG_FROG_PLAYER_DETECT_RADIUS, 1, hit_players) > 0) {
            JfgFrogObj *player = hit_players[0];
            f32 dx = frog->pos.x - player->pos.x;
            f32 dy = frog->pos.y - player->pos.y;
            f32 dz = frog->pos.z - player->pos.z;

            if ((state->cooldown_timer <= 0) &&
                (((dx * dx) + (dy * dy) + (dz * dz)) < JFG_FROG_STOMP_DIST_SQ)) {
                if (state->despawn_on_hit != 0U) {
                    objFreeObject(frog);
                    return;
                }
                state->mode = JFG_FROG_MODE_SQUASH;
            } else {
                state->hop_dist = JFG_FROG_FLEE_HOP_DIST;
                if (state->despawn_on_hit != 0U) {
                    state->hop_dist *= gMod099_froginit_data_2;
                }
                state->hop_yaw = (s16)(Arctanf(-dx, -dz) + 0x8000);
                start_hop = 1;
            }
        } else {
            state->idle_timer = (s16)(state->idle_timer - step_frames);
            if (state->idle_timer < 0) {
                start_hop = 1;
                state->hop_dist = (f32)mathRnd(0x28, 0x48);
                state->hop_yaw = (s16)(mathRnd(-0x4000, 0x4000) + frog->rot_x);
            }
        }

        if (start_hop != 0) {
            s32 attempt = 0;
            s32 found_dir = 0;

            do {
                f32 test_dx;
                f32 test_dz;

                state->hop_dx = Sinf((u32)(s32)state->hop_yaw) * state->hop_dist;
                state->hop_dz = Cosf((s32)state->hop_yaw) * (-state->hop_dist);
                test_dx = (frog->pos.x + state->hop_dx) - state->home_pos.x;
                test_dz = (frog->pos.z + state->hop_dz) - state->home_pos.z;
                attempt++;
                if (((test_dx * test_dx) + (test_dz * test_dz)) < state->roam_radius_sq) {
                    found_dir = 1;
                } else {
                    state->hop_yaw = (s16)(state->hop_yaw + 0x4000);
                }
            } while ((attempt < 4) && (found_dir == 0));

            if (found_dir == 0) {
                state->hop_yaw = (s16)Arctanf(
                    state->home_pos.x - frog->pos.x,
                    state->home_pos.z - frog->pos.z
                );
            }

            state->mode = JFG_FROG_MODE_HOPPING;
            state->hop_start_x = frog->pos.x;
            state->hop_timer = JFG_FROG_HOP_DURATION;
            state->hop_start_z = frog->pos.z;
            frog->rot_x = (s16)(-state->hop_yaw);
        }
        break;
    }

    case JFG_FROG_MODE_HOPPING: {
        f32 hop_progress;
        f32 **heights = NULL;

        state->hop_timer = (s8)(state->hop_timer - step_frames);
        if (state->cooldown_timer > 0) {
            state->cooldown_timer = (s8)(state->cooldown_timer - step_frames);
        }
        if (state->hop_timer < 0) {
            state->mode = JFG_FROG_MODE_IDLE;
            state->idle_timer = (s16)mathRnd(0, 0x12C);
            state->hop_timer = 0;
        }

        objAnimSetFrame(frog, (32.0f - (f32)state->hop_timer) * 0.03125f);
        hop_progress = (Cosf((s32)state->hop_timer << 10) + 1.0f) * 0.5f;
        frog->pos.x = state->hop_start_x;
        frog->pos.z = state->hop_start_z;
        frog->vel.x = state->hop_dx * hop_progress;
        frog->vel.z = state->hop_dz * hop_progress;
        objMoveXYZnocheck();
        objMoveXYZ(frog, frog->vel.x, 0.0f, frog->vel.z);

        if (jfgFrogTrackGetHeights(frog->pos.x, frog->pos.z, JFG_FROG_GROUND_MASK, &heights) != 0) {
            frog->pos.y = 0.0f;
            objMoveXYZnocheck();
            objMoveXYZ(frog, 0.0f, **heights, 0.0f);
        }

        if ((state->cooldown_timer <= 0) &&
            ((state->hop_timer < 6) || (state->hop_timer >= 0x1B)) &&
            (jfgFrogHitPlayer(&frog->pos, JFG_FROG_PLAYER_STOMP_RADIUS, 0, hit_players) != 0)) {
            if (state->despawn_on_hit != 0U) {
                objFreeObject(frog);
            } else {
                state->mode = JFG_FROG_MODE_SQUASH;
            }
        }
        break;
    }

    case JFG_FROG_MODE_SQUASH: {
        f32 min_scale = gMod099_froginit_data_3;

        state->scale_vec.x -= gMod099_froginit_data_4 * scaled_dt;
        if (state->scale_vec.x < min_scale) {
            state->scale_vec.x = min_scale;
            state->mode = JFG_FROG_MODE_SQUASH_WAIT;
            state->idle_timer = JFG_FROG_SQUASH_WAIT_FRAMES;
        }
        break;
    }

    case JFG_FROG_MODE_SQUASH_WAIT:
        state->idle_timer = (s16)(state->idle_timer - step_frames);
        if (state->idle_timer < 0) {
            state->mode = JFG_FROG_MODE_UNSQUASH;
        }
        break;

    case JFG_FROG_MODE_UNSQUASH:
        if (state->scale_vec.x > 1.0f) {
            state->scale_vec.x = 1.0f;
            state->mode = JFG_FROG_MODE_IDLE;
            state->idle_timer = 0;
            state->cooldown_timer = JFG_FROG_COOLDOWN_FRAMES;
        } else {
            state->scale_vec.x += gMod099_froginit_data_5 * scaled_dt;
        }
        break;

    case JFG_FROG_MODE_FADE_OUT: {
        f32 min_z = gMod099_froginit_data_6;

        frog->trigger_state = 1;
        partUpdateTriggers(frog, step_frames);
        state->scale_vec.y += min_z * dt;
        state->scale_vec.z -= gMod099_froginit_data_7 * dt;
        if (state->scale_vec.z < min_z) {
            state->scale_vec.z = min_z;
            state->alpha_3C -= step_frames << 5;
            if (state->alpha_3C <= 0) {
                state->alpha_3C = 0;
                objFreeObject(frog);
            }
        }
        break;
    }

    default:
        break;
    }
}

void refuelInit(OpaquePtr refuel_raw, OpaquePtr setup_raw) {
    JfgRefuelObj *refuel = refuel_raw;
    const JfgRefuelSetup *setup = setup_raw;
    JfgRefuelState *state = refuel->state;

    state->radius = (f32)setup->radius;
    state->min_y = refuel->pos.y + (f32)setup->min_y_offset;
    state->last_player = NULL;
    state->max_y = refuel->pos.y + (f32)setup->max_y_offset;
    state->charges = (s16)setup->charges;
    if (state->charges == 0) {
        state->charges = -1;
    }
    state->reserved_14 = 0;
    state->max_fuel = (s16)((s32)setup->max_fuel_seconds * 60);
    state->reserved_18 = 0;
    state->reserved_1C = 0;

    jfgRefuelInitHitbox(
        refuel,
        -1,
        0,
        8,
        JFG_REFUEL_HITBOX_RADIUS,
        JFG_REFUEL_HITBOX_RADIUS,
        -1.0f,
        1.0f,
        1U
    );
    refuel->active_88 = 0;
}

void refuelControl(OpaquePtr refuel_raw, s32 step_frames) {
    JfgRefuelObj *refuel = refuel_raw;
    JfgRefuelState *state = refuel->state;
    JfgRefuelPlayerObj *prev_player;
    s32 fuel_step;
    s32 hit_count;
    JfgRefuelPlayerObj *hit_players[16];
    s32 idx;

    runlinkSetDestructTimer(gMod100_refuelinit_data_1, 2, 2);
    prev_player = state->last_player;
    state->last_player = NULL;
    fuel_step = objTvTimes(step_frames * 6);

    if (state->charges == 0) {
        return;
    }

    hit_count = jfgRefuelHitPlayer(&refuel->pos, JFG_REFUEL_DETECT_RADIUS, 1, hit_players);
    for (idx = 0; idx < hit_count; idx++) {
        JfgRefuelPlayerObj *player = hit_players[idx];

        if ((state->charges < 0) || (prev_player != player)) {
            f32 dx = player->pos.x - refuel->pos.x;
            f32 dz = player->pos.z - refuel->pos.z;
            f32 player_y = player->pos.y;

            if ((((dx * dx) + (dz * dz)) < (state->radius * state->radius)) &&
                (player_y < state->max_y) &&
                (state->min_y < player_y)) {
                JfgRefuelPlayerState *player_state = player->state;
                s16 cur_fuel = player_state->jetpack_fuel;

                if ((cur_fuel < state->max_fuel) &&
                    ((player_state->ability_flags_01 & JFG_REFUEL_JETPACK_FLAG) != 0)) {
                    player_state->jetpack_fuel = (s16)(cur_fuel + fuel_step);
                    player_state->jetpack_hud_timer = JFG_REFUEL_HUD_TIMER_FRAMES;
                    if (state->max_fuel < player_state->jetpack_fuel) {
                        player_state->jetpack_fuel = state->max_fuel;
                    }
                }
                state->last_player = player;
                if (state->charges > 0) {
                    state->charges = (s16)(state->charges - 1);
                }
            }
        }
    }
}
