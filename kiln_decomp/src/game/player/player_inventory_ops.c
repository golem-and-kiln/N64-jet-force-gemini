/* Severed limb pickups/physics, water droplets, splash emitters, and water bubble initialization. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b08.h"

void severedLimbInit(OpaquePtr limb_obj_raw, OpaquePtr spawn_desc_raw) {
    JfgPlayerObj *limb_obj = limb_obj_raw;
    const JfgSeveredLimbSpawnDesc *desc = spawn_desc_raw;
    JfgPlayerObj *owner = desc->owner;
    const JfgPlayerModelDef *model_def = owner->model_slots[owner->model_slot_idx]->def;
    JfgSeveredLimbState *state = limb_obj->state_ptr;
    const JfgPlayerLimbBatch *batches = model_def->batches;
    s16 num_batches = model_def->num_batches;
    s32 tri_count = 0;
    s32 i;

    limb_obj->hitbox->flags_00 &= JFG_LIMB_HITBOX_CLEAR_MASK;
    state->vtx_buf = NULL;
    state->tri_buf = NULL;
    state->dl_buf_a = NULL;
    state->dl_buf_b = NULL;
    state->owner = owner;
    state->lifetime = JFG_LIMB_LIFETIME_INIT;
    state->pickup_type = desc->pickup_type;

    for (i = 0; i < (s32)num_batches; i++) {
        s8 joint_idx = batches[i].joint_idx;

        if (((s32)joint_idx >= (s32)desc->limb_start) &&
            ((s32)joint_idx <= (s32)desc->limb_end) &&
            ((batches[i].flags & JFG_LIMB_BATCH_SKIP_FLAG) == 0)) {
            tri_count += (s32)batches[i + 1].tri_start - (s32)batches[i].tri_start;
        }
    }

    if (tri_count != 0) {
        state->vtx_buf = mmAlloc2(tri_count * JFG_LIMB_VTX_STRIDE_BYTES, JFG_LIMB_ALLOC_TAG);
        if (state->vtx_buf != NULL) {
            state->tri_buf = mmAlloc2(tri_count * JFG_LIMB_TRI_STRIDE_BYTES, JFG_LIMB_ALLOC_TAG);
            if (state->tri_buf != NULL) {
                modMakeLimbModel(
                    &state->dl_buf_a,
                    limb_obj,
                    state->owner,
                    2,
                    0,
                    (s32)desc->limb_start,
                    (s32)desc->limb_end
                );
                modMakeLimbModel(
                    &state->dl_buf_b,
                    limb_obj,
                    state->owner,
                    6,
                    0,
                    (s32)desc->limb_start,
                    (s32)desc->limb_end
                );
                if (state->dl_buf_b != NULL) {
                    limb_obj->def_ptr = NULL;
                    limb_obj->vel.x = (f32)mathRnd(-JFG_LIMB_VEL_RND_RANGE, JFG_LIMB_VEL_RND_RANGE);
                    limb_obj->vel.y = (f32)mathRnd(-JFG_LIMB_VEL_RND_RANGE, JFG_LIMB_VEL_RND_RANGE);
                    limb_obj->vel.z = (f32)mathRnd(-JFG_LIMB_VEL_RND_RANGE, JFG_LIMB_VEL_RND_RANGE);
                    state->ang_vel_x = (s16)mathRnd(-JFG_LIMB_SPIN_RND_RANGE, JFG_LIMB_SPIN_RND_RANGE);
                    state->ang_vel_y = (s16)mathRnd(-JFG_LIMB_SPIN_RND_RANGE, JFG_LIMB_SPIN_RND_RANGE);
                    state->ang_vel_z = (s16)mathRnd(-JFG_LIMB_SPIN_RND_RANGE, JFG_LIMB_SPIN_RND_RANGE);
                    state->is_not_tribal = (squadsIsTribal((s32)state->owner->model_id) != 0) ? 0 : 1;
                    return;
                }
            }
        }
    }

    objFreeObject(limb_obj);
}

void severedLimbControl(OpaquePtr limb_obj_raw, s32 dt) {
    JfgPlayerObj *limb_obj = limb_obj_raw;
    JfgSeveredLimbState *state = limb_obj->state_ptr;
    const JfgLimbHitbox *hitbox = limb_obj->hitbox;
    JfgPlayerObj *hit_players[8];
    s32 hit_count;

    hit_count = hitPlayer(
        limb_obj->pos.x,
        limb_obj->pos.y,
        limb_obj->pos.z,
        JFG_LIMB_PICKUP_RADIUS,
        0,
        jfgPlayerHitListWord(hit_players)
    );

    if ((hitbox->flags_00 & JFG_LIMB_HITBOX_LOCK_BIT) != 0U) {
        state->ang_vel_x = 0;
        state->ang_vel_y = 0;
        state->ang_vel_z = 0;
    } else if (hitbox->flags_02 != 0U) {
        s32 max_spin = (s32)(hitbox->speed_14 * gEngineDataVar_653);
        s32 min_spin = -max_spin;

        state->ang_vel_x = (s16)mathRnd(min_spin, max_spin);
        state->ang_vel_y = (s16)mathRnd(min_spin, max_spin);
        state->ang_vel_z = (s16)mathRnd(min_spin, max_spin);
    }

    limb_obj->rot_x = (s16)(limb_obj->rot_x + state->ang_vel_x);
    limb_obj->rot_y = (s16)(limb_obj->rot_y + state->ang_vel_y);
    limb_obj->rot_z = (s16)(limb_obj->rot_z + state->ang_vel_z);

    if (dt >= (s32)state->lifetime) {
        s32 fade_step = dt * 2;

        state->lifetime = 0;
        if (fade_step >= (s32)limb_obj->alpha_39) {
            objFreeObject(limb_obj);
        } else {
            limb_obj->alpha_39 = (u8)((s32)limb_obj->alpha_39 - fade_step);
        }
    } else {
        state->lifetime = (s16)((s32)state->lifetime - (dt * 2));
    }

    if ((state->pickup_type >= JFG_LIMB_PICKUP_HEAD) && (hit_count > 0)) {
        JfgPlayerObj *player = hit_players[0];
        JfgPlayerStateBlock *pstate = player->state_ptr;
        JfgGameCharData *gchar = mainGetGameCharacter((s32)pstate->char_id, (s32)pstate->slot_id);
        s32 weapon_idx = -1;

        if (state->pickup_type == JFG_LIMB_PICKUP_AMMO) {
            s32 priority[3];
            u16 owned_mask = gchar->owned_weapons;
            s32 k;

            switch (gchar->held_weapon) {
                case 0:
                    priority[0] = 0;
                    priority[1] = 2;
                    priority[2] = 3;
                    break;
                case 2:
                    priority[0] = 2;
                    priority[1] = 0;
                    priority[2] = 3;
                    break;
                case 3:
                    priority[0] = 3;
                    priority[1] = 2;
                    priority[2] = 0;
                    break;
                default:
                    priority[0] = 2;
                    priority[1] = 3;
                    priority[2] = 0;
                    break;
            }

            for (k = 0; k < 3; k++) {
                s32 slot = priority[k];

                if (((owned_mask & (1U << slot)) != 0U) &&
                    ((s32)gchar->ammo[slot] < (s32)gchar->max_ammo[slot])) {
                    weapon_idx = slot;
                    break;
                }
            }
            if (weapon_idx == -1) {
                weapon_idx = ((owned_mask & (1U << priority[0])) != 0U) ? priority[0] : 0;
            }
        } else if (state->pickup_type == JFG_LIMB_PICKUP_SPECIAL) {
            if ((gchar->owned_weapons & 0x40U) != 0U) {
                weapon_idx = 6;
            }
        } else if (state->pickup_type == JFG_LIMB_PICKUP_HEAD) {
            if (state->is_not_tribal == 0) {
                u16 count = (u16)(gchar->ant_heads + 1U);

                if (count > JFG_LIMB_MAX_HEAD_COUNT) {
                    count = JFG_LIMB_MAX_HEAD_COUNT;
                }
                gchar->ant_heads = count;
            } else {
                JfgGlobalFlagsData *gflags = jfgGetGlobalFlagsData();
                u16 count = (u16)(gchar->drone_heads + 1U);

                if (count > JFG_LIMB_MAX_HEAD_COUNT) {
                    count = JFG_LIMB_MAX_HEAD_COUNT;
                }
                gchar->drone_heads = count;

                if ((count == JFG_LIMB_HEAD_MILESTONE_1) && ((gflags->head_unlocks_7A & 0x01U) == 0U)) {
                    gflags->head_unlocks_7A |= 0x01U;
                    mainSaveGlobalFlags();
                } else if ((count == JFG_LIMB_HEAD_MILESTONE_2) && ((gflags->head_unlocks_7A & 0x02U) == 0U)) {
                    gflags->head_unlocks_7A |= 0x02U;
                    mainSaveGlobalFlags();
                } else if ((count == JFG_LIMB_HEAD_MILESTONE_3) && ((gflags->head_unlocks_7A & 0x04U) == 0U)) {
                    gflags->head_unlocks_7A |= 0x04U;
                    mainSaveGlobalFlags();
                }
            }
            amDittyPlay(JFG_LIMB_DITTY_HEAD_PICKUP);
        }

        if (weapon_idx != -1) {
            const Wave4aPlayerJfgWeaponDef *wdef = controlGetWeaponDef(weapon_idx);
            u16 max_ammo = gchar->max_ammo[weapon_idx];
            u16 new_ammo = (u16)(gchar->ammo[weapon_idx] + (u16)wdef->pickup_ammo);

            if ((s32)max_ammo < (s32)new_ammo) {
                new_ammo = max_ammo;
            }
            gchar->ammo[weapon_idx] = new_ammo;
            jfgNotifyLimbPickup(pstate, weapon_idx + JFG_LIMB_HUD_NOTIFY_OFFSET);
            amSndPlay(JFG_LIMB_SFX_AMMO_PICKUP, NULL);
        }

        objFreeObject(limb_obj);
    }
}

void severedLimbDestroy(OpaquePtr limb_obj_raw) {
    JfgPlayerObj *limb_obj = limb_obj_raw;
    JfgSeveredLimbState *state = limb_obj->state_ptr;

    if (state->vtx_buf != NULL) {
        /* TODO: binary passes state->vtx_buf in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (state->tri_buf != NULL) {
        /* TODO: binary passes state->tri_buf in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (state->dl_buf_a != NULL) {
        /* TODO: binary passes state->dl_buf_a in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (state->dl_buf_b != NULL) {
        /* TODO: binary passes state->dl_buf_b in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
}

void dropletInit(OpaquePtr droplet_obj_raw, OpaquePtr spawn_desc_raw) {
    JfgPlayerObj *droplet_obj = droplet_obj_raw;
    JfgDropletSpawnDesc *desc = spawn_desc_raw;
    JfgDropletState *state = droplet_obj->state_ptr;

    state->prev_pos = droplet_obj->pos;
    droplet_obj->vel.z = -desc->speed;
    mathOneFloatPY(desc->angles, &droplet_obj->vel);
    state->tick_count = 0;
    state->check_interval = (s16)desc->check_interval;
}

void dropletControl(OpaquePtr droplet_obj_raw, s32 dt) {
    JfgPlayerObj *droplet_obj = droplet_obj_raw;
    JfgDropletState *state = droplet_obj->state_ptr;
    f32 dt_f = (f32)dt;

    objMoveXYZ(
        droplet_obj,
        droplet_obj->vel.x * dt_f,
        droplet_obj->vel.y * dt_f,
        droplet_obj->vel.z * dt_f
    );
    droplet_obj->vel.y -= gEngineDataVar_654 * dt_f;
    state->tick_count = (s16)(state->tick_count + 1);

    if (state->tick_count >= state->check_interval) {
        JfgTrackIntersectResult hit;

        if (trackNearestIntersection(0, &state->prev_pos, &droplet_obj->pos, &hit, 0, 0) != 0) {
            if ((hit.surface_flags & JFG_DROPLET_SURFACE_WATER) != 0U) {
                droplet_obj->runtime_flags = JFG_DROPLET_FLAG_WATER;
            } else if ((hit.surface_flags & JFG_DROPLET_SURFACE_LAVA) != 0U) {
                droplet_obj->runtime_flags = JFG_DROPLET_FLAG_LAVA;
            } else {
                droplet_obj->runtime_flags = JFG_DROPLET_FLAG_DEFAULT;
            }

            droplet_obj->pos = hit.pos;
            droplet_obj->block_id = trackGetBlock(droplet_obj->pos.x, droplet_obj->pos.y, droplet_obj->pos.z);
            partUpdateTriggers(droplet_obj, JFG_DROPLET_TRIGGER_DT);
            objFreeObject(droplet_obj);
        }

        state->tick_count = 0;
        state->prev_pos = droplet_obj->pos;
    }
}

void splashInit(OpaquePtr splash_obj_raw, OpaquePtr spawn_desc_raw) {
    JfgPlayerObj *splash_obj = splash_obj_raw;
    const JfgSplashSpawnDesc *desc = spawn_desc_raw;
    f32 speed = desc->impact_vel;

    if (speed < 0.0f) {
        speed = -speed;
    }

    splash_obj->timer = JFG_SPLASH_LIFETIME_INIT;
    splash_obj->burst_count = (s32)(speed * gEngineDataVar_655) + 2;
    splash_obj->runtime_flags = 1;
    splash_obj->scale *= (JFG_SPLASH_BASE_SPEED + speed) * gEngineDataVar_656;
    splash_obj->vel.y = (speed * JFG_SPLASH_VEL_Y_SCALE) + JFG_SPLASH_VEL_Y_BIAS;
}

void splashControl(OpaquePtr splash_obj_raw, s32 dt) {
    JfgPlayerObj *splash_obj = splash_obj_raw;

    if (splash_obj->burst_count != 0) {
        s32 i;

        splash_obj->burst_count -= 1;
        for (i = 0; i < JFG_SPLASH_DROPLET_BURST; i++) {
            f32 droplet_scale = (f32)mathRnd(JFG_SPLASH_SCALE_RND_MIN, JFG_SPLASH_SCALE_RND_MAX) * gEngineDataVar_658;
            s16 angles[2];
            Vec3f vel;

            angles[0] = (s16)mathRnd(JFG_SPLASH_YAW_RND_MIN, JFG_SPLASH_YAW_RND_MAX);
            angles[1] = (s16)mathRnd(JFG_SPLASH_PITCH_RND_MIN, JFG_SPLASH_PITCH_RND_MAX);
            vel.z = (f32)mathRnd(JFG_SPLASH_SPEED_RND_MIN, JFG_SPLASH_SPEED_RND_MAX) * gEngineDataVar_657;
            mathOneFloatPY(angles, &vel);
            jfgSpawnSplashDroplet(droplet_scale, splash_obj->pos.x, splash_obj->pos.y, splash_obj->pos.z, &vel);
        }

        if (splash_obj->burst_count == 0) {
            partUpdateTriggers(splash_obj, dt);
        }
    }

    splash_obj->timer -= dt;
    if (splash_obj->timer <= 0) {
        objFreeObject(splash_obj);
    }
}

void waterbubbleInit(OpaquePtr bubble_obj_raw, OpaquePtr spawn_desc_raw) {
    JfgPlayerObj *bubble_obj = bubble_obj_raw;
    const JfgWaterBubbleSpawnDesc *desc = spawn_desc_raw;
    Wave4aPlayerJfgWaterBubbleState *state = bubble_obj->state_ptr;
    f32 rnd_scale;

    bubble_obj->vel.y = 0.0f;
    bubble_obj->vel.x = Sinf((u32)(s32)desc->yaw) * desc->speed;
    bubble_obj->vel.z = Cosf((s32)desc->yaw) * desc->speed;

    rnd_scale = (f32)mathRnd(JFG_SPLASH_SCALE_RND_MIN, JFG_SPLASH_SCALE_RND_MAX) * gEngineDataVar_660;
    state->scale_mul = gEngineDataVar_659;
    state->rnd_scale = rnd_scale;
    state->base_scale = bubble_obj->scale * rnd_scale;
    state->param_0C = desc->param_10;
    bubble_obj->scale = state->base_scale * gEngineDataVar_659;
}
