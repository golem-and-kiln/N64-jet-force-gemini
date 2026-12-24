/* Mizar boss movement, arena boundary steering, phase transitions, and defeat handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b08.h"

static void mizarUpdateMoveTilt(
    Wave6aModsBossesJfgMizarStateV4 *state,
    f32 vel_dir_x,
    f32 vel_dir_z,
    f32 speed,
    f32 pitch_gain,
    f32 roll_gain,
    s32 delta_ticks
) {
    f32 sin_yaw = -Sinf((u32)(s32)state->rot_y_9A);
    f32 cos_yaw = -Cosf((s32)state->rot_y_9A);
    s16 pitch_target = (s16)(s32)(pitch_gain * speed * ((vel_dir_z * cos_yaw) + (sin_yaw * vel_dir_x)));
    s32 roll_angle;
    s16 roll_target;

    state->tilt_pitch_98 = mizarinit_step_58(state->tilt_pitch_98, pitch_target, JFG_MIZAR_TILT_STEP, delta_ticks);

    roll_angle = (s32)state->rot_y_9A + JFG_MIZAR_QUARTER_TURN;
    sin_yaw = -Sinf((u32)roll_angle);
    cos_yaw = -Cosf(roll_angle);
    roll_target = (s16)(s32)(roll_gain * speed * ((vel_dir_z * cos_yaw) + (sin_yaw * vel_dir_x)));
    state->tilt_roll_96 = mizarinit_step_58(state->tilt_roll_96, roll_target, JFG_MIZAR_TILT_STEP, delta_ticks);
}

void mizarinit_step_16(s32 unused_obj, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;

    (void)unused_obj;
    (void)unused_a2;
    (void)unused_a3;

    if (state->anim_events_4C & JFG_MIZAR_EVENT_FINISH_PHASE) {
        state->shot_count_BE = 0;
        state->flags_BC = 0;
        state->step_B0 = 5;
        state->sub_phase_B4 = 1;
        state->main_state_AA = 7;
        state->timer_10 = 0.0f;
    }
}

void mizarinit_step_17(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    s16 mode = state->attack_mode_AE;

    (void)unused_a2;
    (void)unused_a3;

    if (mode == 0) {
        state->sub_state_A8 = 1;
        state->target_dist_40 = 500.0f;
    } else if (mode == 3) {
        mizarinit_step_18(mizar_obj, state);
        mizar_obj->vis_50->alpha_0C = 0;
    }
    state->state_timer_80 = JFG_MIZAR_IDLE_TIMER;
}

void mizarinit_step_18(OpaquePtr mizar_obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    Vec4f *planes = jfgMizarPlanes(&gMod068_mizarinit_bss_79);
    Vec4f *chosen_plane = &planes[0];
    f32 pos_x = mizar_obj->pos.x;
    f32 pos_z = mizar_obj->pos.z;
    f32 dist_a = (pos_x * planes[0].x) + (pos_z * planes[0].z) + planes[0].w;
    f32 dist_b = (pos_x * planes[1].x) + (pos_z * planes[1].z) + planes[1].w;

    if (dist_a < dist_b) {
        chosen_plane = &planes[1];
        state->side_BA = 1;
        state->sub_state_A8 = 1;
        state->flags_BC = 0;
        state->move_speed_34 = 10.0f;
    } else {
        state->side_BA = 0;
        state->sub_state_A8 = 2;
        state->flags_BC = 1;
        state->move_speed_34 = 20.0f;
    }

    state->dir_x_24 = -chosen_plane->x;
    state->dir_z_28 = -chosen_plane->z;
    state->speed_20 = 1.0f;
    mizarinit_step_49(mizar_obj, 2, 1);

    state->phase_counter_14 = 0;
    state->move_state_AC = 2;
    state->main_state_AA = 5;
    state->step_B0 = 1;
    state->timer_10 = 0.0f;
    state->target_dist_40 = 310.0f;
}

void mizarinit_step_19(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, OpaquePtr delta_ticks_raw, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    s32 delta_ticks = jfgMizarTicksFromOpaque(delta_ticks_raw);
    Vec4f *planes = jfgMizarPlanes(&gMod068_mizarinit_bss_79);
    Wave6aModsBossesJfgMizarObjV2 *player_obj;
    Wave6aModsBossesJfgMizarPlayerState *player_state;
    s16 move_state;

    (void)unused_a3;

    state->flags_60 |= 0xF;
    player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
    player_state = player_obj->state;
    move_state = state->move_state_AC;

    if (move_state == 1) {
        if (state->anim_events_4C & JFG_MIZAR_EVENT_ANIM_DONE) {
            if ((player_state->action_568 == JFG_MIZAR_PLAYER_ACT_SPECIAL)
                && !(state->flags_48 & JFG_MIZAR_FLAG_CUTSCENE_LOCK)) {
                mizarinit_step_15(mizar_obj, state);
            } else if (state->phase_counter_14 == 2) {
                mizarinit_step_27(mizar_obj, state);
            } else {
                state->move_state_AC = 2;
                state->sub_state_A8 = 1;
                state->phase_counter_14 += 1;
                state->dir_x_24 = planes[0].x;
                state->dir_z_28 = planes[0].z;
                state->speed_20 = 1.0f;
                state->move_speed_34 = 10.0f;
            }
        }
        state->state_timer_80 = JFG_MIZAR_BASE_TIMER;
    } else if (move_state == 2) {
        f32 vx = state->vel_x_2C;
        f32 vz = state->vel_z_30;
        f32 speed = sqrtf((vx * vx) + (vz * vz));
        f32 vel_dir_x = 0.0f;
        f32 vel_dir_z = 0.0f;
        s16 side = state->side_BA;
        Vec4f *plane = &planes[side];
        f32 proj_vel;

        if (speed > 0.0f) {
            vel_dir_x = vx / speed;
            vel_dir_z = vz / speed;
        }

        proj_vel = speed * ((plane->z * vel_dir_z) + (vel_dir_x * plane->x));
        if (proj_vel < 0.0f) {
            f32 accel = (plane->z * state->dir_z_28) + (state->dir_x_24 * plane->x);
            f32 proj_sq = proj_vel * proj_vel;
            f32 signed_dist = plane->w + (
                (plane->x * mizar_obj->pos.x)
                + (plane->y * mizar_obj->pos.y)
                + (plane->z * mizar_obj->pos.z)
            );
            s32 base_yaw;

            if ((signed_dist <= (-proj_sq / (2.0f * accel))) && (accel < 0.0f)) {
                state->dir_x_24 = plane->x;
                state->dir_z_28 = plane->z;
                if (side == 0) {
                    state->speed_20 = proj_sq / (2.0f * signed_dist);
                } else {
                    state->speed_20 = 1.0f;
                }
            } else if ((side == 0) && (accel < 0.0f)) {
                f32 dx = player_obj->pos.x - mizar_obj->pos.x;
                f32 dz = player_obj->pos.z - mizar_obj->pos.z;
                f32 dist_to_player = sqrtf((dx * dx) + (dz * dz));

                state->dir_x_24 = dx / dist_to_player;
                state->dir_z_28 = dz / dist_to_player;
            }

            base_yaw = Arctanf(planes[0].x, planes[0].z);
            if ((state->side_BA == 0) || ((state->side_BA == 1) && (accel > 0.0f))) {
                state->target_rot_y_9E = (s16)base_yaw;
            } else {
                state->target_rot_y_9E = (s16)(base_yaw + JFG_MIZAR_HALF_TURN);
            }

            mizarUpdateMoveTilt(
                state,
                vel_dir_x,
                vel_dir_z,
                speed,
                gMod068_mizarinit_data_73,
                gMod068_mizarinit_data_74,
                delta_ticks
            );
        } else {
            state->side_BA = (s16)(side ^ 1);
            if (state->side_BA == 1) {
                state->tilt_pitch_98 = 0;
                state->tilt_roll_96 = 0;
                state->move_state_AC = 1;
                state->attack_phase_88 = 1;
                state->flags_BC |= 2;
                state->speed_20 = 0.0f;
                state->vel_x_2C = 0.0f;
                state->vel_z_30 = 0.0f;
            } else {
                f32 dx = player_obj->pos.x - mizar_obj->pos.x;
                f32 dz = player_obj->pos.z - mizar_obj->pos.z;
                f32 dist_to_player = sqrtf((dx * dx) + (dz * dz));

                state->sub_state_A8 = 2;
                state->flags_BC |= 1;
                state->move_speed_34 = 20.0f;
                state->target_dist_40 = 310.0f;
                state->dir_x_24 = dx / dist_to_player;
                state->dir_z_28 = dz / dist_to_player;
            }
        }
        state->state_timer_80 = (s16)((s32)(JFG_MIZAR_SPEED_TIMER_SCALE * speed) + JFG_MIZAR_BASE_TIMER);
    }
}

void mizarinit_step_20(OpaquePtr mizar_obj_raw) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = mizar_obj->state;

    state->target_dist_40 = 500.0f;
    mizarinit_step_49(mizar_obj, 2, 0);

    state->flags_BC = 0;
    state->move_state_AC = 2;
    state->step_B0 = 0;
    state->sub_state_A8 = 1;
    state->main_state_AA = 2;
    state->move_speed_34 = 20.0f;

    if (state->flags_48 & JFG_MIZAR_FLAG_TARGET_CENTER) {
        Wave6aModsBossesJfgMizarObjV2 *player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
        Wave6aModsBossesJfgMizarPlayerState *player_state = player_obj->state;
        Vec3f *waypoints = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);

        state->target_rot_y_9E = gMod068_mizarinit_data_32;
        player_state->cutscene_flag_18E = 1;
        player_state->timer_5C8 = JFG_MIZAR_HIT_RADIUS_ID;
        frontSetInstrumentsHide(1);
        gMod068_mizarinit_data_47 = &waypoints[gMod068_mizarinit_data_19];
        return;
    }
    state->target_rot_y_9E = state->yaw_0C;
}

void mizarinit_step_21(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, OpaquePtr delta_ticks_raw, f32 stop_threshold) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    s32 delta_ticks = jfgMizarTicksFromOpaque(delta_ticks_raw);
    f32 vx = state->vel_x_2C;
    f32 vz = state->vel_z_30;
    f32 speed = sqrtf((vx * vx) + (vz * vz));

    if (speed > 0.0f) {
        f32 vel_dir_x = vx / speed;
        f32 vel_dir_z = vz / speed;

        state->speed_20 = 1.0f;
        state->dir_x_24 = -vel_dir_x;
        state->dir_z_28 = -vel_dir_z;
        if (speed <= stop_threshold) {
            state->speed_20 = 0.0f;
            state->vel_x_2C = 0.0f;
            state->vel_z_30 = 0.0f;
            speed = 0.0f;
        }

        mizarUpdateMoveTilt(
            state,
            vel_dir_x,
            vel_dir_z,
            speed,
            gMod068_mizarinit_data_75,
            gMod068_mizarinit_data_76,
            delta_ticks
        );
        state->state_timer_80 = (s16)((s32)(JFG_MIZAR_SPEED_TIMER_SCALE * speed) + JFG_MIZAR_BASE_TIMER);
        return;
    }

    if (state->flags_48 & JFG_MIZAR_FLAG_TARGET_CENTER) {
        if (state->target_rot_y_9E == state->rot_y_9A) {
            mizarinit_step_24(mizar_obj, state);
        }
    } else if ((state->target_rot_y_9E == state->rot_y_9A) && (mizar_obj->anim_id == JFG_MIZAR_ANIM_IDLE)) {
        mizarinit_step_22(mizar_obj, state);
    }
    state->state_timer_80 = JFG_MIZAR_BASE_TIMER;
}

void mizarinit_step_22(OpaquePtr mizar_obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    f32 dx = state->pos.x - mizar_obj->pos.x;
    f32 dz = state->pos.z - mizar_obj->pos.z;
    f32 dist = sqrtf((dx * dx) + (dz * dz));

    if (dist > 0.0f) {
        f32 dir_x = dx / dist;
        f32 dir_z = dz / dist;

        state->move_state_AC = 2;
        state->speed_20 = 1.0f;
        state->dir_x_24 = dir_x;
        state->back_dir_x_C0 = -dir_x;
        state->dir_z_28 = dir_z;
        state->back_dir_z_C4 = -dir_z;
    } else {
        state->move_state_AC = 1;
    }

    mizarinit_step_49(mizar_obj, 2, 0);
    state->flags_BC = 0;
    state->step_B0 = 0;
    state->sub_state_A8 = 1;
    state->main_state_AA = 3;
    state->target_dist_40 = 500.0f;
    state->move_speed_34 = 20.0f;
}

void mizarinit_step_23(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 delta_ticks, OpaquePtr unused_a3) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    s16 move_state = state->move_state_AC;

    (void)unused_a3;

    state->flags_60 |= 0xF;
    if (move_state == 1) {
        mizar_obj->vis_50->alpha_0C = state->alpha_0E;
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_RETURN, 0);
        state->main_state_AA = 6;
        state->state_timer_80 = JFG_MIZAR_BASE_TIMER;
    } else if (move_state == 2) {
        if (mizarinit_step_29(mizar_obj, state, &state->pos, state->yaw_0C, jfgMizarOpaqueFromTicks(delta_ticks)) == 0) {
            mizar_obj->pos.x = state->pos.x;
            mizar_obj->pos.z = state->pos.z;
            state->move_state_AC = 1;
            state->speed_20 = 0.0f;
            state->vel_x_2C = 0.0f;
            state->vel_z_30 = 0.0f;
        }
    }
}

void mizarinit_step_24(OpaquePtr mizar_obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    Vec3f *center_pos = jfgMizarVec3Array(&gMod068_mizarinit_bss_82);
    f32 dir_x = center_pos->x - mizar_obj->pos.x;
    f32 dir_z = center_pos->z - mizar_obj->pos.z;
    f32 dist = sqrtf((dir_x * dir_x) + (dir_z * dir_z));

    if (dist > 0.0f) {
        dir_x /= dist;
        dir_z /= dist;
    }

    state->dir_x_24 = dir_x;
    state->dir_z_28 = dir_z;
    state->back_dir_x_C0 = -dir_x;
    state->back_dir_z_C4 = -dir_z;
    state->speed_20 = 1.0f;
    state->target_dist_40 = gMod068_mizarinit_bss_83;

    objEnsureNotTargetted(jfgMizarWordFromObj(mizar_obj));
    mizarinit_step_49(mizar_obj, 2, 0);

    state->flags_BC = 0;
    state->move_state_AC = 2;
    state->step_B0 = 0;
    state->sub_state_A8 = 2;
    state->main_state_AA = 8;
    state->move_speed_34 = 5.0f;
}

void mizarinit_step_25(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 delta_ticks, OpaquePtr unused_a3) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    s16 move_state = state->move_state_AC;

    (void)unused_a3;

    if (move_state == 1) {
        if (state->anim_events_4C & JFG_MIZAR_EVENT_HIDE_PARTS) {
            gMod068_mizarinit_bss_52 = 1;
            return;
        }
        if (mizar_obj->anim_id == JFG_MIZAR_ANIM_CHARGE) {
            mizar_obj->vis_50->alpha_0C = state->alpha_0E;
            state->main_state_AA = 9;
            state->attack_mode_AE = 0;
            state->sub_state_A8 = 0;
            state->move_state_AC = 0;
            state->state_timer_80 = JFG_MIZAR_BASE_TIMER;
            state->timer_3C = 0.0f;
            gMod068_mizarinit_data_47 = jfgMizarObjPosOpaque(jfgMizarObjFromOpaque(gMod068_mizarinit_data_13));
        }
    } else if (move_state == 2) {
        Vec3f *center_pos = jfgMizarVec3Array(&gMod068_mizarinit_bss_82);

        if (mizarinit_step_29(
                mizar_obj,
                state,
                center_pos,
                gMod068_mizarinit_data_32,
                jfgMizarOpaqueFromTicks(delta_ticks)
            ) == 0) {
            mizar_obj->pos.x = center_pos->x;
            mizar_obj->pos.z = center_pos->z;
            state->move_state_AC = 1;
            state->speed_20 = 0.0f;
            state->vel_x_2C = 0.0f;
            state->vel_z_30 = 0.0f;
            mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_LAND, 0);
        }
    }
}

void mizarinit_step_26(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;
    JfgMizarObjSetup explosion_setup;
    Vec3f *spawn_points;
    Vec3f *waypoints;
    s32 i;

    (void)unused_a2;
    (void)unused_a3;

    if (state->hit_flag_B8 == 0) {
        return;
    }

    if (gMod068_mizarinit_data_13 != NULL) {
        Wave6aModsBossesJfgMizarObjV2 *monolith = jfgMizarObjFromOpaque(gMod068_mizarinit_data_13);

        *jfgMizarMonolithFlagWord(monolith->state) = 1;
        gMod068_mizarinit_data_13 = NULL;
        jfgMizarSetS16Slot(&gMod068_mizarinit_data_44, 1);
    }

    camStartShake(0, 0.0f, 0.0f, JFG_MIZAR_SHAKE_AMP, JFG_MIZAR_SHAKE_FRAMES);
    amSndPlayXYZ(
        JFG_MIZAR_SND_DEATH_BOOM,
        jfgMizarFloatBits(mizar_obj->pos.x),
        mizar_obj->pos.y,
        jfgMizarFloatBits(mizar_obj->pos.z),
        4,
        NULL
    );

    explosion_setup.type_id = JFG_MIZAR_OBJ_TYPE_EXPLOSION;
    explosion_setup.rot_x = 0;
    explosion_setup.rot_y = JFG_MIZAR_DEATH_ROT_Y;
    explosion_setup.rot_z = JFG_MIZAR_DEATH_ROT_Z;
    explosion_setup.scale = JFG_MIZAR_DEATH_SCALE;

    spawn_points = jfgMizarVec3Array(&gMod068_mizarinit_bss_74);
    for (i = 0; i < JFG_MIZAR_DEATH_SPAWN_COUNT; i += 1) {
        Wave6aModsBossesJfgMizarObjV2 *spawned;

        explosion_setup.pos_x = (s16)(s32)spawn_points[i].x;
        explosion_setup.pos_y = (s16)(s32)spawn_points[i].y;
        explosion_setup.pos_z = (s16)(s32)spawn_points[i].z;
        spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&explosion_setup), 1));
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }
    }

    state->phase_counter_14 = 0;
    state->shot_count_BE = 0;
    state->flags_BC = 0;
    state->sub_state_A8 = 0;
    state->step_B0 = 0;
    state->main_state_AA = 0;
    state->flags_48 |= JFG_MIZAR_FLAG_VARIANT_ALT;
    state->timer_10 = 0.0f;

    waypoints = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);
    gMod068_mizarinit_data_47 = &waypoints[gMod068_mizarinit_data_22];
}

void mizarinit_step_27(OpaquePtr mizar_obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = state_raw;

    mizarinit_step_49(mizar_obj, 2, 0);
    state->side_BA = -1;
    state->phase_counter_14 = 0;
    state->flags_BC = 0;
    state->step_B0 = 0;
    state->move_state_AC = 1;
    state->sub_state_A8 = 1;
    state->main_state_AA = 4;
    state->timer_10 = 0.0f;
    state->move_speed_34 = 20.0f;
    if (mizar_obj->anim_id != JFG_MIZAR_ANIM_IDLE) {
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_IDLE, 0);
    }
}
