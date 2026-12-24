/* Jet Force Gemini AI module: damage-crate destruction/physics, flying debris, and flamethrower registration. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b06.h"

void damagecrateControl(OpaquePtr obj_raw, s32 dt) {
    JfgDamageCrateObj *obj = obj_raw;
    Wave7ModsAiJfgDamageCrateState *state = obj->state;

    runlinkSetDestructTimer(gMod087_damagecrateinit_data_1, 2, 2);

    if ((obj->hitbox->flags & JFG_CRATE_HITBOX_ACTIVE) || (state->hit_flag != 0)) {
        JfgDamageCrateStage *stage_table = jfgDamageCrateGetStageTable(obj->model_id);
        Vec3f spawn_points[JFG_CRATE_POINT_SLOTS];
        JfgDamageCrateStage *cur_stage;
        s16 incoming_damage;

        memset(spawn_points, 0, sizeof(spawn_points));
        if (stage_table == jfgDamageCrateMultiPointTable()) {
            jfgDamageCrateComputePoints(obj, 1, jfgDamageCratePointListData(), &spawn_points[1]);
        }

        cur_stage = &stage_table[obj->stage_idx];
        incoming_damage = obj->damage_src->damage;
        if (incoming_damage < cur_stage->hits_min) {
            obj->damage_src->damage = 0;
            incoming_damage = obj->damage_src->damage;
        }

        state->hp = (s16)((state->hp - incoming_damage) - obj->extra_damage);
        obj->extra_damage = 0;
        state->hit_flag = 0;

        if (obj->hitbox->hp <= 0) {
            f32 blast_radius = 0.0f;
            f32 blast_damage = 0.0f;
            f32 blast_force = 0.0f;
            s32 trigger_mask = 0;
            s32 sfx_id = -1;
            s32 stage_flags = 0;
            s32 debris_count = 0;
            s32 point_mask = 0;
            s32 debris_kind = 0;
            s16 debris_model_id = 0;
            s8 explosion_type = -1;
            s32 explosion_pt_idx = 0;
            s32 max_stages = obj->obj_def->stage_count;

            spawn_points[0] = obj->pos;

            while ((state->hp <= 0) && (obj->stage_idx < (max_stages - 1))) {
                JfgDamageCrateStage *next_stage;

                obj->stage_idx = (s8)(obj->stage_idx + 1);
                next_stage = &stage_table[obj->stage_idx];
                state->hp = (s16)(state->hp + next_stage->hp_add);

                stage_flags |= next_stage->flags;
                if (debris_count < (s32)next_stage->debris_count) {
                    debris_count = (s32)next_stage->debris_count;
                    debris_kind = (s32)next_stage->debris_kind;
                    debris_model_id = next_stage->debris_model_id;
                }

                point_mask |= next_stage->point_mask;
                if (next_stage->explosion_type != -1) {
                    explosion_type = next_stage->explosion_type;
                    explosion_pt_idx = (s32)next_stage->explosion_pt_idx;
                }

                trigger_mask |= next_stage->trigger_mask;
                if ((s16)state->trigger_timer < next_stage->trigger_timer) {
                    state->trigger_timer = (s8)next_stage->trigger_timer;
                }
                state->trigger_bits |= (s32)next_stage->trigger_bits;

                if (blast_radius < next_stage->blast_radius) {
                    blast_radius = next_stage->blast_radius;
                }
                if (blast_damage < next_stage->blast_damage) {
                    blast_damage = next_stage->blast_damage;
                }
                if (blast_force < next_stage->blast_force) {
                    blast_force = next_stage->blast_force;
                }
            }

            if (stage_flags & JFG_CRATE_FLAG_DISABLE_HITBOX) {
                obj->hitbox->flags &= (u16)(~JFG_CRATE_HITBOX_ACTIVE);
                levelSetObjectFlag(state->level_flag_id);
                sfx_id = -1;
            }
            if ((stage_flags & JFG_CRATE_FLAG_RESET_SHAKE) && (state->shake_timer == JFG_CRATE_SHAKE_DONE)) {
                state->shake_timer = 0;
            }
            if (stage_flags & JFG_CRATE_FLAG_SFX_WOOD) {
                sfx_id = (s32)JFG_CRATE_SFX_WOOD;
            }
            if (stage_flags & JFG_CRATE_FLAG_SFX_METAL) {
                sfx_id = (s32)JFG_CRATE_SFX_METAL;
            }

            if (sfx_id != -1) {
                jfgDamageCratePlaySfxXYZ((u16)sfx_id, obj->pos, 4U, NULL);
                squadsAddInterestingEvent(
                    0,
                    (s16)obj->pos.x,
                    (s16)obj->pos.y,
                    (s16)obj->pos.z,
                    5U,
                    1U,
                    (u8)JFG_CRATE_SFX_WOOD
                );
            }

            if (explosion_type >= 0) {
                const Vec3f *exp_pt = &spawn_points[explosion_pt_idx];
                explosionStart(
                    (s16)explosion_type,
                    (s16)exp_pt->x,
                    (s16)exp_pt->y,
                    (s16)exp_pt->z,
                    JFG_CRATE_BLAST_DAMAGE_FLAGS,
                    0
                );
            }

            if (trigger_mask != 0) {
                if ((state->grounded & 0xF0) && (obj->y_out_ptr != NULL)) {
                    *obj->y_out_ptr = state->share_y;
                }
                obj->runtime_flags = trigger_mask;
                partUpdateTriggers(obj, 2);
            }

            if (debris_count > 0) {
                JfgFlyingDebrisSetup debris_setup;
                s32 pt_idx = 0;
                s32 has_pt_mask = point_mask & 7;
                s32 remaining;

                memset(&debris_setup, 0, sizeof(debris_setup));
                debris_setup.model_id = debris_model_id;
                if (debris_kind == 0) {
                    debris_setup.life_frames = 0x3C;
                    debris_setup.trigger_flag = 1U;
                    debris_setup.gravity = gMod087_damagecrateinit_data_13;
                    debris_setup.rot_x = (s16)mathRnd(0, 0x10000);
                }

                if ((has_pt_mask != 0) && ((point_mask & 1) == 0)) {
                    do {
                        pt_idx = (pt_idx + 1) & 7;
                    } while (((1 << pt_idx) & point_mask) == 0);
                }

                for (remaining = debris_count; remaining > 0; remaining--) {
                    const Vec3f *pt = &spawn_points[pt_idx];

                    if (debris_kind == JFG_CRATE_DEBRIS_BLOOD) {
                        Vec3s angles;
                        Vec3f blood_vel;

                        angles.x = (s16)mathRnd(0, 0x10000);
                        angles.y = (s16)mathRnd(0x1000, 0x3000);
                        angles.z = 0;
                        blood_vel.x = 0.0f;
                        blood_vel.y = 0.0f;
                        blood_vel.z = (f32)mathRnd(0x1C2, 0x258) * gMod087_damagecrateinit_data_14;
                        mathOneFloatPY(&angles.x, &blood_vel);
                        bloodSpurtAdd(
                            pt->x,
                            pt->y,
                            pt->z,
                            blood_vel.x,
                            blood_vel.y,
                            blood_vel.z,
                            (s32)(*obj->blood_alpha_ptr * 255.0f),
                            1,
                            1.0f
                        );
                    } else {
                        JfgFlyingDebrisObj *debris_obj;

                        debris_setup.pos_x = (s16)pt->x;
                        debris_setup.pos_y = (s16)pt->y;
                        debris_setup.pos_z = (s16)pt->z;
                        debris_setup.rot_y = (s16)mathRnd(0x2800, 0x3800);
                        debris_setup.speed = (f32)mathRnd(0x2EE, 0x384) * gMod087_damagecrateinit_data_15;
                        debris_obj = jfgDamageCrateSpawnDebris(&debris_setup);
                        if (debris_obj != NULL) {
                            debris_obj->setup_ptr = NULL;
                        }
                    }

                    debris_setup.rot_x = (s16)(debris_setup.rot_x + mathRnd(0x2000, 0x6000));
                    if (has_pt_mask != 0) {
                        do {
                            pt_idx = (pt_idx + 1) & 7;
                        } while (((1 << pt_idx) & point_mask) == 0);
                    }
                }
            }

            if (blast_radius > 0.0f) {
                explosionAddBlast(
                    obj->pos.x,
                    obj->pos.y,
                    obj->pos.z,
                    blast_damage,
                    blast_radius,
                    blast_force,
                    100.0f,
                    0
                );
            }
        }
    }

    if (state->trigger_timer != 0) {
        state->trigger_timer = (s8)(state->trigger_timer - dt);
        obj->runtime_flags = state->trigger_bits;
        partUpdateTriggers(obj, dt);
        if (state->trigger_timer < 0) {
            state->trigger_timer = 0;
            state->trigger_bits = 0;
        }
    }

    if (state->shake_timer < JFG_CRATE_SHAKE_DONE) {
        s32 next_shake = (s32)state->shake_timer + dt;
        if (next_shake >= (JFG_CRATE_SHAKE_DONE + 1)) {
            next_shake = JFG_CRATE_SHAKE_DONE;
        }
        state->shake_timer = (s8)next_shake;
        obj->rot_z = (s16)((s32)(Sinf((u32)(state->shake_timer << 11)) * 2048.0f) & 0xFFF0);
        obj->pos.y = (Sinf((u32)(state->shake_timer << 10)) * 16.0f) + state->base_y;
        state->is_shaking = 1;
    } else {
        obj->pos.y = state->base_y;
        state->is_shaking = 0;
    }

    if (state->ground_obj != NULL) {
        JfgDamageCrateObj *ground_obj = state->ground_obj;
        Wave7ModsAiJfgDamageCrateState *ground_state = ground_obj->state;

        if ((ground_state->fall_state & 3) || (ground_state->is_shaking != 0)) {
            state->fall_check = 1;
        } else if (state->fall_state & 3) {
            state->fall_check = 1;
        } else {
            state->fall_check = 0;
        }
    } else {
        state->fall_check = 1;
    }

    if ((state->grounded == 0) && (state->fall_check != 0)) {
        f32 dt_f = (f32)dt;
        f32 half_height = obj->scale * 20.0f;
        Vec3f ray_start;
        Vec3f ray_end;
        JfgDamageCrateTrackHit hit;

        obj->vel.y -= 0.5f * dt_f;
        ray_start.x = obj->pos.x;
        ray_start.y = state->base_y + half_height;
        ray_start.z = obj->pos.z;

        ray_end.x = obj->pos.x;
        ray_end.y = state->base_y + half_height + (obj->vel.y * dt_f);
        ray_end.z = obj->pos.z;

        jfgDamageCrateMakePolylist(&ray_start, &ray_end, &half_height, JFG_CRATE_TRACK_POLY_MASK);
        memset(&hit, 0, sizeof(hit));
        if (jfgDamageCrateGetIntersect(obj, &ray_start, &ray_end, half_height, JFG_CRATE_INTERSECT_MASK, &hit) != 0) {
            if (hit.hit_flags & JFG_CRATE_HIT_GROUND) {
                state->grounded = 1;
                state->fall_state = 0;
                obj->vel.y = 0.0f;
            } else if (hit.hit_flags & JFG_CRATE_HIT_SUPPORT) {
                state->ground_obj = hit.hit_obj;
                obj->vel.y = (ray_end.y - ray_start.y) / dt_f;
            }
        } else {
            state->ground_obj = NULL;
            obj->vel.y = (ray_end.y - ray_start.y) / dt_f;
        }

        if (obj->vel.y > 0.0f) {
            state->fall_state = JFG_CRATE_FALL_UP;
        } else if (obj->vel.y < 0.0f) {
            state->fall_state = JFG_CRATE_FALL_DOWN;
        } else if (obj->vel.y == 0.0f) {
            if (state->fall_state & JFG_CRATE_FALL_UP) {
                state->fall_state = JFG_CRATE_FALL_DOWN;
            } else if (state->fall_state & JFG_CRATE_FALL_DOWN) {
                state->fall_state = 0;
            }
        }

        obj->pos.x = ray_end.x;
        state->base_y = ray_end.y - half_height;
        obj->pos.z = ray_end.z;
    }
}

void flyingdebrisInit(OpaquePtr obj_raw, s32 *setup_raw) {
    JfgFlyingDebrisObj *obj = obj_raw;
    OpaquePtr setup_opaque = setup_raw;
    const JfgFlyingDebrisSetup *setup = setup_opaque;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->vel.z = -setup->speed;
    mathOneFloatPY(&obj->rot_x, &obj->vel);
    obj->trigger_flag = (s32)setup->trigger_flag;
    obj->gravity = setup->gravity;
    obj->life_timer = (s32)setup->life_frames * 8;
}

void flyingdebrisControl(OpaquePtr obj_raw, s32 dt) {
    JfgFlyingDebrisObj *obj = obj_raw;
    s32 step;
    s32 spin;

    obj->life_timer -= dt * 8;
    if (obj->life_timer <= 0) {
        objFreeObject(obj);
        return;
    }

    for (step = 0; step < dt; step++) {
        f32 cur_vel_y = obj->vel.y;

        obj->pos.x += obj->vel.x;
        obj->vel.y = cur_vel_y + obj->gravity;
        obj->pos.y += cur_vel_y;
        obj->pos.z += obj->vel.z;
    }

    spin = dt << 11;
    obj->block_id = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);
    obj->rot_y = (s16)(obj->rot_y + spin);
    obj->rot_z = (s16)(obj->rot_z + spin);
    partUpdateTriggers(obj, dt);
}

void damagecrateChangeHitsmin(s16 hits_min) {
    JfgDamageCrateStage *stage = jfgDamageCrateGetStageTable(0);
    stage->hits_min = hits_min;
}

void damagecrateRepair(OpaquePtr obj_raw) {
    JfgDamageCrateObj *obj = obj_raw;
    Wave7ModsAiJfgDamageCrateState *state = obj->state;
    const JfgDamageCrateStage *stage = jfgDamageCrateGetStageTable(obj->repair_model_id);

    state->hp = stage->hp_add;
}

void flamethrowerInit(s32 owner_obj, s32 *state_raw) {
    s32 slot_idx;

    memset(state_raw, 0, 0x624U);
    *state_raw = owner_obj;
    slot_idx = gMod095_flamethrowerdraw_bss_2;
    jfgFlamethrowerRegisterSlot(slot_idx, state_raw);
    gMod095_flamethrowerdraw_bss_2 = slot_idx + 1;
}
