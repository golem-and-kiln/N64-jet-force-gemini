/* Mizar boss movement, vertical flight, phase transitions, and ground-pound attacks. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b09.h"

static void mizarUpdateMoveTilt(
    Wave6aModsBossesJfgMizarStateV5 *state,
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
    s32 roll_angle = (s32)state->rot_y_9A + JFG_MIZAR_QUARTER_TURN;
    s16 roll_target;

    state->tilt_pitch_98 = mizarinit_step_58(state->tilt_pitch_98, pitch_target, 0x100, delta_ticks);

    sin_yaw = -Sinf((u32)roll_angle);
    cos_yaw = -Cosf(roll_angle);
    roll_target = (s16)(s32)(roll_gain * speed * ((vel_dir_z * cos_yaw) + (sin_yaw * vel_dir_x)));
    state->tilt_roll_96 = mizarinit_step_58(state->tilt_roll_96, roll_target, 0x100, delta_ticks);
}

static void mizarUpdateJawFlapCmds(Wave6aModsBossesJfgMizarStateV5 *state) {
    if (state->jaw_flap_active_82 != 0) {
        if (state->jaw_flap_phase_83 != 0) {
            state->jaw_angle_7E = JFG_MIZAR_JAW_OPEN_ANGLE;
        } else {
            state->jaw_angle_7E = 0;
        }
        state->jaw_flap_phase_83 = (s8)(state->jaw_flap_phase_83 ^ 1);
    }

    if (state->jaw_angle_7E != 0) {
        const Wave6aModsBossesJfgMizarPartDef *part_defs = jfgMizarPartDefs(&gMod068_mizarinit_data_15);
        s16 *cmd_cursor = jfgMizarGetAnimCmdCursor();

        *cmd_cursor++ = (s16)((part_defs[2].waypt_idx * 6) + 2);
        *cmd_cursor++ = state->jaw_angle_7E;
        *cmd_cursor++ = (s16)((part_defs[3].waypt_idx * 6) + 2);
        *cmd_cursor++ = (s16)(-state->jaw_angle_7E);
        jfgMizarSetAnimCmdCursor(cmd_cursor);
    }
}

static Wave6aModsBossesJfgMizarObjV3 *mizarFindObjForState(OpaquePtr state_raw) {
    s32 obj_start = 0;
    s32 obj_end = 0;
    BytePtr *obj_list = objGetObjList(&obj_start, &obj_end);
    s32 i;

    for (i = obj_start; i < obj_end; i += 1) {
        Wave6aModsBossesJfgMizarObjV3 *obj = jfgMizarObjFromBytes(obj_list[i]);

        if ((obj->obj_type == JFG_MIZAR_OBJ_TYPE_BOSS) && (obj->state == state_raw)) {
            return obj;
        }
    }
    return NULL;
}

void mizarinit_step_28(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, OpaquePtr delta_ticks_raw, f32 unused_f3) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    Wave6aModsBossesJfgMizarObjV3 *player_obj;
    Wave6aModsBossesJfgMizarPlayerStateV2 *player_state;
    Vec3f *waypoints = jfgMizarVec3Array(&gMod068_mizarinit_bss_81);
    s16 move_state;

    (void)unused_f3;

    state->flags_60 |= 0xF;
    player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
    player_state = player_obj->state;
    move_state = state->move_state_AC;

    if (move_state == 1) {
        if (state->step_B0 == 0) {
            if ((player_state->action_568 == JFG_MIZAR_PLAYER_ACT_SPECIAL)
                && !(state->flags_48 & JFG_MIZAR_FLAG_CUTSCENE_LOCK)) {
                mizarinit_step_15(mizar_obj, state);
            } else if (state->phase_counter_14 == 3) {
                mizarinit_step_18(mizar_obj, state);
            } else {
                s32 waypt_idx;
                const Vec3f *target;
                f32 dx;
                f32 dz;
                f32 dist;
                f32 dir_x;
                f32 dir_z;

                do {
                    waypt_idx = mathRnd(0, gMod068_mizarinit_data_30 - 1);
                } while (waypt_idx == (s32)state->side_BA);

                target = &waypoints[waypt_idx];
                dx = target->x - mizar_obj->pos.x;
                dz = target->z - mizar_obj->pos.z;
                dist = sqrtf((dx * dx) + (dz * dz));
                dir_x = dx / dist;
                dir_z = dz / dist;

                state->speed_20 = 1.0f;
                state->dir_x_24 = dir_x;
                state->back_dir_x_C0 = -dir_x;
                state->dir_z_28 = dir_z;
                state->back_dir_z_C4 = -dir_z;
                state->move_state_AC = 2;
                state->phase_counter_14 += 1;
                state->side_BA = (s16)waypt_idx;
                state->target_dist_40 = target->y;
            }
        }
        state->state_timer_80 = JFG_MIZAR_BASE_TIMER;
        return;
    }

    if (move_state == 2) {
        Vec3f *target = &waypoints[state->side_BA];
        s16 target_yaw = (s16)(Arctanf(
            player_obj->pos.x - mizar_obj->pos.x,
            player_obj->pos.z - mizar_obj->pos.z
        ) + JFG_MIZAR_HALF_TURN);

        if (mizarinit_step_29(mizar_obj, state, target, target_yaw, delta_ticks_raw) == 0) {
            s16 rnd = (s16)mathRnd(0, 0x1D);
            s16 next_step = rnd;

            state->speed_20 = 0.0f;
            state->vel_x_2C = 0.0f;
            state->vel_z_30 = 0.0f;

            if (rnd < 0xA) {
                next_step = 2;
            } else if (rnd < 0x14) {
                next_step = 3;
            } else if (rnd < 0x1E) {
                next_step = 4;
            }

            state->flags_BC = 0;
            state->shot_count_BE = 0;
            state->timer_10 = 0.0f;
            state->step_B0 = next_step;
            state->move_state_AC = 1;
        }
    }
}

s32 mizarinit_step_29(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    OpaquePtr target_pos_raw,
    s16 target_yaw,
    OpaquePtr delta_ticks_raw
) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    const Vec3f *target_pos = target_pos_raw;
    s32 delta_ticks = jfgMizarTicksFromOpaque(delta_ticks_raw);
    f32 vx = state->vel_x_2C;
    f32 vz = state->vel_z_30;
    f32 speed = sqrtf((vx * vx) + (vz * vz));
    f32 vel_dir_x = 0.0f;
    f32 vel_dir_z = 0.0f;
    f32 dot_back;
    f32 dx;
    f32 dz;
    f32 dist_to_target;
    s32 moving = 0;

    if (speed > 0.0f) {
        vel_dir_x = vx / speed;
        vel_dir_z = vz / speed;
    }

    dot_back = (state->back_dir_z_C4 * vel_dir_z) + (vel_dir_x * state->back_dir_x_C0);
    dx = mizar_obj->pos.x - target_pos->x;
    dz = mizar_obj->pos.z - target_pos->z;
    dist_to_target = sqrtf((dx * dx) + (dz * dz));

    if ((speed * dot_back) < 0.0f) {
        f32 accel_dot = (state->back_dir_z_C4 * state->dir_z_28) + (state->dir_x_24 * state->back_dir_x_C0);

        if (dist_to_target <= (-(speed * speed) / (2.0f * accel_dot))) {
            state->dir_x_24 = -vel_dir_x;
            state->dir_z_28 = -vel_dir_z;
            state->speed_20 = 1.0f;
        }

        state->target_rot_y_9E = target_yaw;
        mizarUpdateMoveTilt(
            state,
            vel_dir_x,
            vel_dir_z,
            speed,
            gMod068_mizarinit_data_77,
            gMod068_mizarinit_data_78,
            delta_ticks
        );
        moving = 1;
    }

    state->state_timer_80 = (s16)((s32)(JFG_MIZAR_SPEED_TIMER_SCALE * speed) + JFG_MIZAR_BASE_TIMER);
    return moving;
}

void mizarinit_step_30(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    s32 anim_events = state->anim_events_4C;

    (void)unused_a2;
    (void)unused_a3;

    if (anim_events & 0x20) {
        state->target_dist_40 = state->pos.y + gMod068_mizarinit_data_79;
        return;
    }

    if (state->hit_flag_B8 != 0) {
        if (state->jaw_flap_active_82 != 0) {
            Wave6aModsBossesJfgMizarObjSetup explosion_setup;
            Vec3f *spawn_points = jfgMizarVec3Array(&gMod068_mizarinit_bss_74);
            s32 i;

            state->jaw_flap_active_82 = 0;
            state->jaw_flap_phase_83 = 0;
            state->sub_state_A8 = 0;
            state->timer_3C = -10.0f;

            camStartShake(0, 0.0f, 0.0f, JFG_MIZAR_SHAKE_AMP_SMALL, JFG_MIZAR_SHAKE_FRAMES_SHORT);
            amSndPlayXYZ(
                JFG_MIZAR_SND_DEATH_BOOM,
                jfgMizarFloatBits(mizar_obj->pos.x),
                mizar_obj->pos.y,
                jfgMizarFloatBits(mizar_obj->pos.z),
                4,
                NULL
            );
            mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_DEATH, 0);

            memset(&explosion_setup, 0, sizeof(explosion_setup));
            explosion_setup.type_id = JFG_MIZAR_OBJ_TYPE_EXPLOSION;
            explosion_setup.rot_x = 0;
            explosion_setup.rot_y = JFG_MIZAR_DEATH_ROT_Y;
            explosion_setup.rot_z = JFG_MIZAR_DEATH_ROT_Z;
            explosion_setup.scale = JFG_MIZAR_DEATH_SCALE;

            for (i = 0; i < JFG_MIZAR_DEATH_SPAWN_COUNT; i += 1) {
                Wave6aModsBossesJfgMizarObjV3 *spawned;

                explosion_setup.pos_x = (s16)(s32)spawn_points[i].x;
                explosion_setup.pos_y = (s16)(s32)spawn_points[i].y;
                explosion_setup.pos_z = (s16)(s32)spawn_points[i].z;
                spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&explosion_setup), 1));
                if (spawned != NULL) {
                    spawned->sub_data = NULL;
                }
            }
        } else if (anim_events & 0x8000) {
            if (state->flags_48 & JFG_MIZAR_FLAG_CUTSCENE_LOCK) {
                state->step_B0 = 0;
                state->timer_3C = 0.0f;
                mizarinit_step_13(mizar_obj, state);
            } else {
                state->main_state_AA = 7;
                state->sub_phase_B4 = 0;
                state->timer_3C = 0.0f;
            }
        }
    }
}

void mizarinit_step_31(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    s16 phase_flag = state->sub_phase_B4;

    (void)unused_a2;
    (void)unused_a3;

    if (phase_flag == 0) {
        state->shot_count_BE = 0;
        state->flags_BC = 0;
        state->step_B0 = 5;
        state->sub_phase_B4 = 1;
        state->timer_10 = 0.0f;
    } else if ((phase_flag == 1) && (state->step_B0 == 0)) {
        Wave6aModsBossesJfgMizarObjV3 *player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
        Wave6aModsBossesJfgMizarPlayerStateV2 *player_state = player_obj->state;

        if ((player_state->action_568 == JFG_MIZAR_PLAYER_ACT_SPECIAL)
            && !(state->flags_48 & JFG_MIZAR_FLAG_CUTSCENE_LOCK)) {
            state->step_B0 = 0;
            mizarinit_step_13(mizar_obj, state);
        } else {
            state->attack_mode_AE = 0;
            state->move_state_AC = 0;
            state->main_state_AA = 1;
        }
    }
}

void mizarinit_step_32(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;

    (void)unused_a2;
    (void)unused_a3;

    if (gMod068_mizarinit_data_31 == 0) {
        return;
    }

    if (state->sub_state_A8 == 0) {
        const Vec3f *spawn_pos = jfgMizarVec3Array(&gMod068_mizarinit_bss_84);

        mizar_obj->pos.x = spawn_pos->x;
        mizar_obj->pos.z = spawn_pos->z;
        state->target_dist_40 = spawn_pos->y;
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_SPAWN, 0);
        state->jaw_flap_active_82 = 1;
        mizar_obj->vis_50->alpha_0C = 0;
        state->rot_y_9A = 0;
        state->sub_state_A8 = 2;
        state->state_timer_80 = JFG_MIZAR_IDLE_TIMER;
    } else {
        Wave6aModsBossesJfgMizarObjV3 *player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));

        state->target_rot_y_9E = player_obj->rot_x;
        mizarinit_step_49(mizar_obj, 2, 1);
    }

    state->flags_60 |= 0x1F;
}

void mizarinit_step_33(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    s16 mode = state->attack_mode_AE;

    (void)unused_a2;
    (void)unused_a3;

    if ((mode == 1) && (state->vel_y_38 <= 0.0f)) {
        state->attack_mode_AE = 3;
        mode = 3;
    } else if ((mode == 2) && (state->vel_y_38 >= 0.0f)) {
        state->attack_mode_AE = 3;
        mode = 3;
    }

    if (mode == 0) {
        if (mizar_obj->anim_id != JFG_MIZAR_ANIM_RISE) {
            mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_RISE, 0);
        } else {
            s32 anim_events = state->anim_events_4C;

            if (anim_events & 4) {
                state->jaw_flap_active_82 = 1;
                anim_events = state->anim_events_4C;
            }
            if (anim_events & 8) {
                state->vel_y_38 = (mizar_obj->vel_y > 0.0f) ? mizar_obj->vel_y : 0.0f;
                state->attack_mode_AE = 1;
            }
        }
    }

    if (state->attack_mode_AE != 0) {
        f32 vel_y = state->vel_y_38;
        f32 accel;
        f32 offset_y;

        if (vel_y >= 0.0f) {
            accel = -1.0f;
            offset_y = 0.0f;
        } else {
            /* 0x810CC264 sits immediately after gMod068_mizarinit_data_79 (0x810CC260) in .rodata. */
            accel = jfgMizarRodataNextF32(&gMod068_mizarinit_data_79);
            offset_y = -state->vel_offset_44;
        }

        if (((state->target_dist_40 + offset_y) - mizar_obj->pos.y) <= (-(vel_y * vel_y) / (2.0f * accel))) {
            state->timer_3C = 0.0f;
        } else {
            state->timer_3C = gMod068_mizarinit_data_80;
        }
    }

    mizarUpdateJawFlapCmds(state);
}

void mizarinit_step_34(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, f32 delta_f) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    f32 cur_y = mizar_obj->pos.y;
    f32 target_y = state->target_dist_40;

    (void)unused_a2;

    if (target_y != cur_y) {
        f32 vel_y = state->vel_y_38;
        /* 0x810CC26C sits immediately after gMod068_mizarinit_data_80 (0x810CC268) in .rodata. */
        f32 decel = (vel_y > 0.0f) ? -1.0f : jfgMizarRodataNextF32(&gMod068_mizarinit_data_80);
        f32 stop_dist = -(vel_y * vel_y) / (2.0f * decel);
        f32 next_y;

        if ((target_y - cur_y) <= stop_dist) {
            state->timer_3C = 0.0f;
        } else {
            state->timer_3C = gMod068_mizarinit_data_81;
        }

        cur_y = mizar_obj->pos.y;
        target_y = state->target_dist_40;
        next_y = cur_y
            + (state->vel_y_38 * delta_f)
            + (((state->timer_3C - 1.0f) * 0.5f) * delta_f * delta_f);

        if (((cur_y <= target_y) && (target_y <= next_y))
            || ((target_y <= cur_y) && (next_y <= target_y))) {
            mizar_obj->pos.y = target_y;
            state->vel_y_38 = 0.0f;
            state->timer_3C = 1.0f;
        }
    } else {
        state->timer_3C = 1.0f;
    }

    mizarUpdateJawFlapCmds(state);
}

void mizarinit_step_35(OpaquePtr state_raw, s32 unused_anim_data, OpaquePtr model_inst_raw) {
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    Wave6aModsBossesJfgMizarAnimObj *model_inst = model_inst_raw;

    (void)unused_anim_data;

    if (state->main_state_AA != 0xA) {
        state->step_B0 = 0;
        return;
    }

    if (state->flags_BC == 0) {
        /* TODO: game_api.h omitted mizar_obj from mizarinit_step_35; recover it by state pointer. */
        Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizarFindObjForState(state_raw);

        state->attack_phase_88 = 1;
        if (mizar_obj != NULL) {
            mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_POUND_INIT, 0);
        }
        state->flags_BC |= 1;
    } else if (state->anim_events_4C & 0x40) {
        const Vec3f *bone_pos = model_inst->anim_mats_6C;
        f32 center_x = bone_pos[4].x;
        f32 ground_y = gMod068_mizarinit_bss_90;
        f32 center_z = bone_pos[4].z;
        f32 fan_radius = (state->variant_0F != 0) ? 60.0f : 30.0f;
        f32 fan_speed = (state->variant_0F != 0) ? 6.0f : 5.0f;

        camStartShake(0, 0.0f, 0.0f, JFG_MIZAR_SHAKE_AMP_SMALL, JFG_MIZAR_SHAKE_FRAMES_SHORT);
        amSndPlayXYZ(
            JFG_MIZAR_SND_DEATH_BOOM,
            jfgMizarFloatBits(center_x),
            ground_y,
            jfgMizarFloatBits(center_z),
            4,
            NULL
        );

        jfgMizarSpawnShockwaveAndFan(
            center_x,
            ground_y,
            center_z,
            state->rot_y_9A,
            2.0f,
            4.0f,
            fan_radius,
            fan_speed,
            gMod068_mizarinit_data_83,
            gMod068_mizarinit_data_82
        );
    }

    if (state->anim_events_4C & 0x80) {
        state->step_B0 = 0;
    }
}
