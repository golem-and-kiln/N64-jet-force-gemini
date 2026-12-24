/* Jet Force Gemini fish, fish-food, flag-target, flag-trigger, and hit-fragment object handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b08.h"

static s16 fishStepAngle(s16 current, s16 diff, s32 dt, s32 shift, s16 max_turn) {
    s16 step = (s16)(((s32)diff * dt) >> shift);

    if (step == 0) {
        step = diff;
    }
    if (step < -max_turn) {
        return (s16)(current - max_turn);
    }
    if (step > max_turn) {
        return (s16)(current + max_turn);
    }
    return (s16)(current + step);
}

void fishControl(OpaquePtr fish_obj_raw, s32 dt) {
    Wave8ModsObjectsJfgFishObj *fish_obj = fish_obj_raw;
    Wave8ModsObjectsJfgFishState *state;
    f32 dt_f;

    runlinkSetDestructTimer(gMod091_fishinit_data_1, 2, 2);
    if ((s32)mainGetNumberOfPlayers() >= JFG_FISH_MIN_MP_FREE_PLAYERS) {
        objFreeObject(fish_obj);
        return;
    }

    state = fish_obj->state;
    dt_f = (f32)dt;
    if (state->in_water == 0U) {
        return;
    }

    if ((state->motionless_flag == 0) && (state->swim_mode_flag == 0U)) {
        f32 damping = Powerf(gMod091_fishinit_data_5, dt);
        f32 inv_damping = 1.0f - damping;
        s16 roll_target;

        fish_obj->vel.x *= damping;
        fish_obj->vel.z *= damping;
        state->bite_timer = (s16)(state->bite_timer + (dt << 8));
        roll_target = (s16)((s32)(Sinf((u32)(s32)state->bite_timer) * JFG_FISH_ROLL_IDLE_AMP) + JFG_FISH_ROLL_IDLE_OFFSET);
        fish_obj->rot_z = dAngle(roll_target, fish_obj->rot_z, inv_damping);
        fish_obj->rot_x = dAngle(0, fish_obj->rot_x, inv_damping);
        state->swim_speed *= Powerf(gMod091_fishinit_data_6, dt);

        if (state->in_water != 0U) {
            f32 target_vy = (state->water_surface_y - fish_obj->pos.y) * gMod091_fishinit_data_7;
            f32 vy_blend = 1.0f - Powerf(gMod091_fishinit_data_8, dt);

            if (target_vy > JFG_FISH_COAST_MAX_VY) {
                target_vy = JFG_FISH_COAST_MAX_VY;
            }
            fish_obj->vel.y += (target_vy - fish_obj->vel.y) * vy_blend;
        }
    } else {
        JfgFishTargetObj *player_target = state->player_target;
        f32 target_x = 0.0f;
        f32 target_y = 0.0f;
        f32 target_z = 0.0f;
        f32 target_speed = 0.0f;
        f32 delta_y = 0.0f;
        f32 dx;
        f32 dz;
        f32 dist_xz;
        s16 desired_yaw;
        s16 yaw_diff;
        s16 desired_pitch;
        s16 pitch_diff;
        f32 accel_base;
        s16 max_turn;
        s32 turn_shift;
        s16 abs_yaw_err;
        s16 abs_pitch_err;
        s32 i;

        if (player_target != NULL) {
            f32 pdx = player_target->pos.x - fish_obj->pos.x;
            f32 pdy = player_target->pos.y - fish_obj->pos.y;
            f32 pdz = player_target->pos.z - fish_obj->pos.z;

            if (gMod091_fishinit_data_9 < ((pdx * pdx) + (pdy * pdy) + (pdz * pdz))) {
                state->player_target = NULL;
                player_target = NULL;
            }

            target_x = state->home_pos.x - state->wander_range.x;
            target_y = state->home_pos.y - state->wander_range.y;
            target_z = state->home_pos.z - state->wander_range.z;
            if ((state->wander_dir_flags & JFG_FISH_WANDER_FLAG_X) != 0) {
                target_x += 2.0f * state->wander_range.x;
            }
            if ((state->wander_dir_flags & JFG_FISH_WANDER_FLAG_Y) != 0) {
                target_y += 2.0f * state->wander_range.y;
            }
            if ((state->wander_dir_flags & JFG_FISH_WANDER_FLAG_Z) != 0) {
                target_z += 2.0f * state->wander_range.z;
            }

            if (player_target != NULL) {
                f32 wdx = target_x - fish_obj->pos.x;
                f32 wdy = target_y - fish_obj->pos.y;
                f32 wdz = target_z - fish_obj->pos.z;

                if (((wdx * wdx) + (wdy * wdy) + (wdz * wdz)) < JFG_FISH_DIST_ARRIVE_SQ) {
                    state->wander_dir_flags = (s16)mathRnd(0, JFG_FISH_WANDER_RND_MAX);
                }
            }

            target_speed = JFG_FISH_SPEED_CHASE_PLAYER - (fish_obj->scale * gMod091_fishinit_data_10);
            delta_y = target_y - fish_obj->pos.y;
        } else if (state->food_target != NULL) {
            JfgFishFoodObj *food_target = state->food_target;

            fishinit_step_1(fish_obj, state);
            if (state->bite_timer > 0) {
                state->bite_timer = (s16)(state->bite_timer - dt);
            } else {
                f32 fdx = food_target->pos.x - fish_obj->pos.x;
                f32 fdy = food_target->pos.y - fish_obj->pos.y;
                f32 fdz = food_target->pos.z - fish_obj->pos.z;

                if (((fdx * fdx) + (fdy * fdy) + (fdz * fdz)) < JFG_FISH_DIST_ARRIVE_SQ) {
                    food_target->health -= (s32)state->bite_damage;
                    state->bite_timer = state->bite_cooldown_init;
                    if (food_target->health <= 0) {
                        state->food_target = NULL;
                    } else if (food_target->underwater_flag == 0) {
                        food_target->vel.z = JFG_FISH_FOOD_BITE_VY;
                        mathOneFloatPY(&fish_obj->rot_x, &food_target->vel);
                    }
                }
            }

            target_x = food_target->pos.x;
            target_z = food_target->pos.z;
            target_speed = JFG_FISH_SPEED_CHASE_FOOD - (fish_obj->scale * gMod091_fishinit_data_11);
            delta_y = food_target->pos.y - fish_obj->pos.y;
        } else if (state->interest_target != NULL) {
            JfgFishTargetObj *interest_target = state->interest_target;

            fishinit_step_1(fish_obj, state);
            state->interest_timer = (s16)(state->interest_timer - dt);
            if (state->interest_timer < 0) {
                state->interest_target = NULL;
            }

            target_x = interest_target->pos.x;
            target_z = interest_target->pos.z;
            target_speed = JFG_FISH_SPEED_CHASE_INTEREST - (fish_obj->scale * gMod091_fishinit_data_12);
            delta_y = interest_target->pos.y - fish_obj->pos.y;
        } else {
            fishinit_step_1(fish_obj, state);
            target_x = (Sinf((u32)(s32)state->wave_phase[0]) * state->wander_range.x) + state->home_pos.x;
            target_y = (Sinf((u32)(s32)state->wave_phase[1]) * state->wander_range.y) + state->home_pos.y;
            target_z = (Sinf((u32)(s32)state->wave_phase[2]) * state->wander_range.z) + state->home_pos.z;
            target_speed = JFG_FISH_SPEED_WANDER - (fish_obj->scale * gMod091_fishinit_data_13);
            delta_y = target_y - fish_obj->pos.y;
        }

        dx = fish_obj->pos.x - target_x;
        dz = fish_obj->pos.z - target_z;
        dist_xz = sqrtf((dx * dx) + (dz * dz));
        desired_yaw = (s16)Arctanf(dx, dz);
        yaw_diff = (s16)(desired_yaw - fish_obj->rot_y);
        desired_pitch = (s16)Arctanf(delta_y, dist_xz);
        pitch_diff = (s16)(desired_pitch - fish_obj->rot_x);

        if (state->player_target != NULL) {
            accel_base = JFG_FISH_ACCEL_CHASE_PLAYER;
            max_turn = (s16)(dt * JFG_FISH_TURN_RATE_CHASE);
            turn_shift = JFG_FISH_TURN_SHIFT_CHASE;
        } else {
            accel_base = gMod091_fishinit_data_14;
            max_turn = (s16)(dt * JFG_FISH_TURN_RATE_IDLE);
            turn_shift = JFG_FISH_TURN_SHIFT_IDLE;
        }

        fish_obj->rot_y = fishStepAngle(fish_obj->rot_y, yaw_diff, dt, turn_shift, max_turn);
        fish_obj->rot_x = fishStepAngle(fish_obj->rot_x, pitch_diff, dt, turn_shift, max_turn);

        abs_yaw_err = (s16)(desired_yaw - fish_obj->rot_y);
        if (abs_yaw_err < 0) {
            abs_yaw_err = (s16)(-abs_yaw_err);
        }
        abs_pitch_err = (s16)(desired_pitch - fish_obj->rot_x);
        if (abs_pitch_err < 0) {
            abs_pitch_err = (s16)(-abs_pitch_err);
        }

        if ((abs_yaw_err >= JFG_FISH_ALIGN_THRESHOLD) || (abs_pitch_err >= JFG_FISH_ALIGN_THRESHOLD)) {
            target_speed = JFG_FISH_SPEED_TURN_SLOW;
        }

        state->swim_speed += (target_speed - state->swim_speed) * (1.0f - Powerf(accel_base, dt));
        for (i = 0; i < JFG_FISH_WAVE_COUNT; i++) {
            state->wave_phase[i] = (s16)(state->wave_phase[i] + (state->wave_rate[i] * dt));
        }
        fish_obj->vel.z = -state->swim_speed;
        mathOneFloatPY(&fish_obj->rot_x, &fish_obj->vel);
    }

    objMoveXYZ(fish_obj, fish_obj->vel.x * dt_f, fish_obj->vel.y * dt_f, fish_obj->vel.z * dt_f);
    objAnimDframe(fish_obj, state->swim_speed * JFG_FISH_ANIM_SPEED_SCALE, dt_f);
}

void fishfoodInit(OpaquePtr food_obj_raw, OpaquePtr setup_raw) {
    JfgFishFoodObj *food_obj = food_obj_raw;
    JfgFishFoodSetup *setup = setup_raw;
    Wave8ModsObjectsJfgFishFoodState *state = food_obj->state;
    Vec3f ray_start;
    Vec3f ray_end;
    f32 ray_radius = JFG_FISH_FOOD_RAY_RADIUS;
    s32 hit_info = 0;

    state->lifetime = (s16)(setup->lifetime_sec << 8);
    food_obj->vel.z = -1.0f;
    food_obj->scale = (f32)setup->lifetime_sec * gMod092_fishfoodinit_data_2;
    mathOneFloatPY(&setup->rot_x, &food_obj->vel);

    ray_start.x = food_obj->pos.x - (food_obj->vel.x * JFG_FISH_FOOD_RAY_HALF_LEN);
    ray_start.y = food_obj->pos.y - (food_obj->vel.y * JFG_FISH_FOOD_RAY_HALF_LEN);
    ray_start.z = food_obj->pos.z - (food_obj->vel.z * JFG_FISH_FOOD_RAY_HALF_LEN);
    ray_end.x = food_obj->pos.x + (food_obj->vel.x * JFG_FISH_FOOD_RAY_HALF_LEN);
    ray_end.y = food_obj->pos.y + (food_obj->vel.y * JFG_FISH_FOOD_RAY_HALF_LEN);
    ray_end.z = food_obj->pos.z + (food_obj->vel.z * JFG_FISH_FOOD_RAY_HALF_LEN);

    trackMakePolylist(1.0f, &ray_start, &ray_end, &ray_radius, 0, 0, NULL, 0, 0, 0, 0, 0, 0);
    if (trackGetIntersect(0, &ray_start, &ray_end, ray_radius, 1U, &hit_info) != 0) {
        food_obj->pos = ray_end;
    }

    food_obj->vel.x *= setup->speed;
    food_obj->vel.y *= setup->speed;
    food_obj->vel.z *= setup->speed;

    state->spawn_pos = food_obj->pos;
    state->submerged_flag = 0U;
    state->reserved_0F = 0U;
    food_obj->underwater_flag = 0;
    food_obj->health = (s32)state->lifetime;
    *food_obj->flags_7C &= (u8)~JFG_FISH_FOOD_FLAG_SUNK;
}

void fishfoodControl(OpaquePtr food_obj_raw, s32 dt) {
    JfgFishFoodObj *food_obj = food_obj_raw;
    Wave8ModsObjectsJfgFishFoodState *state;
    u8 *flags_7C;

    runlinkSetDestructTimer(gMod092_fishfoodinit_data_1, 2, 2);
    state = food_obj->state;
    flags_7C = food_obj->flags_7C;
    state->lifetime = (s16)(food_obj->health - dt);

    if (state->lifetime <= 0) {
        food_obj->health = 0;
        food_obj->scale = 0.0f;
        objFreeObject(food_obj);
        return;
    }

    food_obj->scale = (f32)state->lifetime * gMod092_fishfoodinit_data_3;
    food_obj->health = (s32)state->lifetime;

    if ((*flags_7C & JFG_FISH_FOOD_FLAG_SUNK) != 0U) {
        food_obj->underwater_flag = 1;
    } else {
        food_obj->underwater_flag = 0;
    }

    if ((*flags_7C & JFG_FISH_FOOD_FLAG_WATER) != 0U) {
        food_obj->flags_06 = (s16)((food_obj->flags_06 & ~JFG_FISH_FOOD_ROT_MASK_A) | JFG_FISH_FOOD_ROT_MASK_B);
        state->submerged_flag = 1U;
    } else {
        food_obj->flags_06 = (s16)((food_obj->flags_06 & ~JFG_FISH_FOOD_ROT_MASK_B) | JFG_FISH_FOOD_ROT_MASK_A);
        state->submerged_flag = 0U;
    }
}

void flagtargetInit(OpaquePtr target_obj_raw, OpaquePtr setup_raw) {
    JfgFlagTargetObj *target_obj = target_obj_raw;
    JfgFlagTargetSetup *setup = setup_raw;

    target_obj->rot_x = setup->rot_x;
    target_obj->rot_y = setup->rot_y;
    target_obj->game_flag_id = (s32)setup->flag_id;

    if (mainGetGameFlag((s32)setup->flag_id) != 0) {
        target_obj->triggered = 1;
    } else {
        target_obj->triggered = 0;
    }

    hitInitObjectHit(
        jfgW8ObjAsF32(target_obj),
        (s16)((s32)setup->hit_hp << 8),
        0,
        8,
        0,
        0,
        0,
        JFG_FLAG_TARGET_HIT_SIZE,
        JFG_FLAG_TARGET_HIT_SIZE,
        -1.0f,
        1.0f,
        JFG_FLAG_TARGET_HIT_FLAGS
    );
}

void flagtargetControl(OpaquePtr target_obj_raw, s32 dt) {
    JfgFlagTargetObj *target_obj = target_obj_raw;
    JfgPickupHitbox *hitbox;
    JfgPickupAttackerObj *attacker;
    JfgTargetSparkDesc spark;
    const s16 *msg_table;
    s16 msg_id;
    s32 i;

    (void)dt;
    if (target_obj->triggered != 0) {
        return;
    }

    hitbox = target_obj->hitbox;
    if (hitbox == NULL) {
        return;
    }

    attacker = target_obj->attacker;
    if (attacker == NULL) {
        return;
    }

    hitbox->hp = (s16)(hitbox->hp - attacker->damage);
    if (hitbox->hp > 0) {
        return;
    }

    target_obj->triggered = 1;
    target_obj->runtime_flags = 1;
    partUpdateTriggers(target_obj, 2);

    spark.pos = target_obj->pos;
    spark.tex_id = JFG_FLAG_TARGET_SPARK_TEX_ID;
    spark.lifetime = JFG_FLAG_TARGET_SPARK_LIFE;
    spark.alpha = JFG_FLAG_TARGET_SPARK_ALPHA;
    spark.color_a = JFG_FLAG_TARGET_SPARK_COLOR_A;
    spark.color_b = JFG_FLAG_TARGET_SPARK_COLOR_B;

    for (i = 0; i < JFG_FLAG_TARGET_SPARK_COUNT; i++) {
        spark.yaw = (s16)mathRnd(-0x8000, 0x7FFF);
        spark.pitch = (s16)mathRnd(-0x3000, 0x3C00);
        spark.speed = (f32)mathRnd(0x46, 0x5A) * gMod093_flagtargetinit_data_2;
        spark.scale = (f32)mathRnd(0x19, 0x32) * gMod093_flagtargetinit_data_2;
        sparkAdd(&spark);
    }

    hitbox->hp = 0;
    jfgW8PlaySfxXYZ(JFG_FLAG_TARGET_SFX_ID, target_obj->pos, 4U, NULL);
    mainSetGameFlag(target_obj->game_flag_id, 1);

    msg_table = jfgW8FlagTargetMsgTable();
    msg_id = msg_table[target_obj->game_flag_id];
    if (msg_id != JFG_FLAG_TARGET_MSG_NONE) {
        JfgPickupPlayerObj *player = jfgW8PlayerFromWord(objGetPlayerNo(0));

        if (player != NULL) {
            instQueueMsg(player->state, msg_id);
        }
    }
}

void flagtriggerInit(OpaquePtr trigger_obj_raw, OpaquePtr setup_raw) {
    JfgFlagTriggerObj *trigger_obj = trigger_obj_raw;
    JfgFlagTriggerSetup *setup = setup_raw;

    trigger_obj->trigger.flag_id = (s16)setup->flag_id;
    trigger_obj->trigger.anim_group = (s16)setup->anim_group;
    trigger_obj->trigger.path_or_group = (s16)setup->path_or_group;
    trigger_obj->trigger.action = (u16)setup->action;
}

void flagtriggerControl(OpaquePtr trigger_obj_raw, s32 dt) {
    JfgFlagTriggerObj *trigger_obj = trigger_obj_raw;
    JfgFlagTriggerState *trigger = &trigger_obj->trigger;

    (void)dt;
    if (trigger->flag_id < 0) {
        return;
    }

    if ((mainGetAnimGroup() == trigger->anim_group) &&
        (mainGetGameFlag((s32)trigger->flag_id) != 0)) {
        switch ((JfgFlagTriggerAction)trigger->action) {
        case JFG_FLAG_TRIG_PAUSE:
            animseqPause();
            break;
        case JFG_FLAG_TRIG_PLAY:
            animseqPlay();
            break;
        case JFG_FLAG_TRIG_START_PATH:
            animseqStartPath((s32)(u8)trigger->path_or_group);
            break;
        case JFG_FLAG_TRIG_STOP_PATH:
            animseqStopPath((s32)(u8)trigger->path_or_group);
            break;
        case JFG_FLAG_TRIG_HOLD_PATH:
            animseqHoldPath((s32)(u8)trigger->path_or_group);
            break;
        case JFG_FLAG_TRIG_SETUP_GROUP:
            animseqSetupGroup((s32)trigger->path_or_group);
            break;
        default:
            break;
        }
        trigger->flag_id = -1;
    }
}

void hitfragmentInit(OpaquePtr frag_obj_raw, OpaquePtr setup_raw) {
    Wave8ModsObjectsJfgHitFragObj *frag_obj = frag_obj_raw;
    JfgHitFragSetup *setup = setup_raw;
    Wave8ModsObjectsJfgHitFragState *state = frag_obj->state;

    frag_obj->vel.z = -setup->speed;
    mathOneFloatPY(&setup->rot_x, &frag_obj->vel);
    frag_obj->scale = frag_obj->def_ptr->base_scale * setup->scale_mult;

    state->gravity = setup->gravity;
    state->life_timer = setup->life_timer;
    state->spin_rate = (u8)mathRnd(JFG_HITFRAG_SPIN_MIN, JFG_HITFRAG_SPIN_MAX);
    state->alpha = 0xFFU;
    state->frag_type = setup->frag_type;
    state->extra_param = setup->extra_param;

    if (frag_obj->hitbox != NULL) {
        hitInitObjectHit(
            jfgW8ObjAsF32(frag_obj),
            JFG_HITFRAG_HIT_HP,
            1,
            4,
            0,
            0,
            0,
            JFG_HITFRAG_HIT_SIZE,
            JFG_HITFRAG_HIT_SIZE,
            -1.0f,
            1.0f,
            JFG_HITFRAG_HIT_FLAGS
        );
    }
}
