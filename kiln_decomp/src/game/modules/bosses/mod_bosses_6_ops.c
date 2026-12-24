/* Jet Force Gemini Mizar boss eye-beam, minion-spawn, shield, turn, and collision ops. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b11.h"

static void mizarSpawnEyeBeam(
    Wave6aModsBossesJfgMizarBeamSetup *setup,
    s16 type_id,
    Vec3f *bone_pos,
    s16 angle_0C,
    s16 angle_0E,
    s16 angle_10,
    s16 angle_12,
    s16 angle_14,
    s16 angle_16
) {
    Wave6aModsBossesJfgMizarObjV5 *spawned;

    setup->type_id = type_id;
    setup->pos_x = (s16)(s32)bone_pos->x;
    setup->pos_y = (s16)(s32)bone_pos->y;
    setup->pos_z = (s16)(s32)bone_pos->z;
    setup->bone_pos = bone_pos;
    setup->angle_0C = angle_0C;
    setup->angle_0E = angle_0E;
    setup->angle_10 = angle_10;
    setup->angle_12 = angle_12;
    setup->angle_14 = angle_14;
    setup->angle_16 = angle_16;

    spawned = mizarSetupBeamObj(setup);
    if (spawned != NULL) {
        spawned->sub_data = NULL;
    }
}

void mizarinit_step_41(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    OpaquePtr model_inst_raw,
    s32 delta_ticks,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;
    Wave6aModsBossesJfgMizarModelInstV2 *model_inst = model_inst_raw;
    const Wave6aModsBossesJfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();
    const Vec3f *bone_positions = mizarGetBonePositions();
    Vec3f *orbit_pos = mizarGetBeamOrbitPos();
    Vec3f *origin_pos = mizarGetBeamOriginPos();
    s16 *orbit_angle = mizarWordAsS16Ptr(&gMod068_mizarinit_bss_87);

    (void)unused_anim_data;

    if (state->flags_BC == 0) {
        const Vec3f *root_pt = &bone_positions[limb_configs[0].bone_idx];
        s16 target_yaw = (s16)(Arctanf(origin_pos->x - root_pt->x, origin_pos->z - root_pt->z)
            + JFG_MIZAR_HALF_TURN_ANGLE);
        s16 new_yaw = mizarinit_step_58(state->rot_y_9A, target_yaw, JFG_MIZAR_TURN_SPEED_FAST, delta_ticks);

        state->rot_y_9A = new_yaw;
        state->target_rot_y_9E = new_yaw;
        if (target_yaw == new_yaw) {
            state->flags_BC |= 1;
        }
    }

    if (state->flags_BC & 1) {
        if (state->timer_10 == 0.0f) {
            if (!(state->flags_BC & 2)) {
                mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_BEAM_CHARGE, 0);
                state->flags_BC |= 2;
                state->colour_cycle_id_88 = 3;
            }

            if (state->anim_events_4C & JFG_MIZAR_ANIM_EVT_BEAM_FIRE) {
                f32 rand_dur = (f32)mathRnd(5, 15);
                f32 base_dur = gMod068_mizarinit_data_88;
                f32 total_dur = rand_dur + base_dur;
                Vec3f *bone_pts = model_inst->anim_base_68;
                Wave6aModsBossesJfgMizarBeamSetup beam_setup;
                const Wave6aModsBossesJfgMizarObjV5 *player_obj;
                s16 player_yaw;

                memset(&beam_setup, 0, sizeof(beam_setup));
                beam_setup.flags_02 = 0x2CU;
                beam_setup.flags_03 = 0U;
                beam_setup.base_duration = base_dur;
                beam_setup.rand_duration = rand_dur;
                beam_setup.total_duration = total_dur;
                beam_setup.owner_obj = mizar_obj;

                mizarSpawnEyeBeam(
                    &beam_setup,
                    JFG_MIZAR_SUBOBJ_BEAM_SIDE,
                    &bone_pts[32],
                    0,
                    -0x8000,
                    0x800,
                    -0x800,
                    0x1000,
                    -0x1000
                );
                mizarSpawnEyeBeam(
                    &beam_setup,
                    JFG_MIZAR_SUBOBJ_BEAM_CENTER,
                    &bone_pts[33],
                    0x4000,
                    -0x4000,
                    0x400,
                    -0x400,
                    0x1000,
                    -0x1000
                );
                mizarSpawnEyeBeam(
                    &beam_setup,
                    JFG_MIZAR_SUBOBJ_BEAM_SIDE,
                    &bone_pts[34],
                    0,
                    -0x8000,
                    -0x800,
                    0x800,
                    0x1000,
                    0x1000
                );

                state->timer_10 = total_dur;
                player_obj = mizarGetPlayerObj(0);
                player_yaw = (s16)Arctanf(
                    player_obj->pos.x - origin_pos->x,
                    player_obj->pos.z - origin_pos->z
                );
                state->rot_speed_9C = (s16)mathRnd(0x50, 0x200);
                if (player_yaw < gMod068_mizarinit_data_43) {
                    state->rot_speed_9C = (s16)(-state->rot_speed_9C);
                }

                orbit_pos->x = origin_pos->x;
                *orbit_angle = 0;
                orbit_pos->y = gMod068_mizarinit_bss_90 + 15.0f;
                orbit_pos->z = origin_pos->z;
            }
        } else {
            f32 sweep_radius;
            const Vec3f *aim_pt = &bone_positions[limb_configs[JFG_MIZAR_LIMB_TAIL_OR_HEAD].bone_idx];
            s32 perp_angle = (s32)gMod068_mizarinit_data_43 + JFG_MIZAR_QUARTER_TURN_ANGLE;
            s16 aim_yaw;
            f32 dx;
            f32 dy;
            f32 dz;

            *orbit_angle = (s16)(*orbit_angle + (state->rot_speed_9C * delta_ticks));
            sweep_radius = Sinf((u32)(s32)(*orbit_angle)) * gMod068_mizarinit_bss_91;
            orbit_pos->x = (Sinf((u32)perp_angle) * sweep_radius) + origin_pos->x;
            orbit_pos->z = (Cosf(perp_angle) * sweep_radius) + gMod068_mizarinit_bss_89;

            aim_yaw = (s16)(Arctanf(orbit_pos->x - aim_pt->x, orbit_pos->z - aim_pt->z)
                + JFG_MIZAR_HALF_TURN_ANGLE);
            state->rot_y_9A = mizarinit_step_58(state->rot_y_9A, aim_yaw, JFG_MIZAR_TURN_SPEED_FAST, delta_ticks);
            state->target_rot_y_9E = state->rot_y_9A;

            dx = orbit_pos->x - aim_pt->x;
            dy = orbit_pos->y - aim_pt->y;
            dz = orbit_pos->z - aim_pt->z;
            gMod068_mizarinit_bss_65 = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

            state->timer_10 -= delta_f / JFG_MIZAR_FRAME_RATE_HZ;
            if (state->timer_10 <= 0.0f) {
                state->timer_10 = 0.0f;
                state->step_B0 = 0;
                state->phase_flag_54 = 1;
                gMod068_mizarinit_bss_65 = 0;
                mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_BEAM_END, 0);
            }
        }
    }
}

void mizarinit_step_42(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    s32 unused_model_inst,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;

    (void)unused_anim_data;
    (void)unused_model_inst;

    if (state->flags_BC == 0) {
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_SPAWN_MINIONS, 0);
        state->flags_BC |= 1;
    }

    if (state->anim_events_4C & JFG_MIZAR_ANIM_EVT_SPAWN_MINIONS) {
        s32 flags = state->flags_48;

        if (flags & JFG_MIZAR_FLAG_PHASE_3) {
            state->timer_10 = 20.0f;
        } else if (flags & JFG_MIZAR_FLAG_PHASE_2) {
            state->timer_10 = 15.0f;
        } else if (flags & JFG_MIZAR_FLAG_PHASE_1) {
            state->timer_10 = 10.0f;
        }
        state->flags_BC |= 2;
    }

    if (state->flags_BC & 2) {
        if (state->timer_10 > 0.0f) {
            f32 spawn_interval = mizarReadWordAsF32(&gMod068_mizarinit_data_34);
            f32 dt = delta_f / JFG_MIZAR_FRAME_RATE_HZ;

            if (spawn_interval <= gMod068_mizarinit_data_35) {
                JfgMizarMinionSetup setup;
                const Vec3f *spawn_pos = mizarGetMinionSpawnPos();
                s16 roll = (s16)mathRnd(1, gMod068_mizarinit_data_38);
                Wave6aModsBossesJfgMizarObjV5 *spawned;

                memset(&setup, 0, sizeof(setup));
                if (roll <= gMod068_mizarinit_data_36) {
                    setup.type_id = JFG_MIZAR_MINION_TYPE_A;
                    setup.variant_03 = 0U;
                } else if (roll <= gMod068_mizarinit_data_37) {
                    setup.type_id = JFG_MIZAR_MINION_TYPE_B;
                    setup.variant_03 = 1U;
                } else if (roll <= gMod068_mizarinit_data_38) {
                    setup.type_id = JFG_MIZAR_MINION_TYPE_C;
                    setup.variant_03 = 2U;
                }

                setup.flags_02 = 0x0AU;
                setup.pos_x = (s16)(s32)spawn_pos->x;
                setup.pos_y = (s16)(s32)spawn_pos->y;
                setup.pos_z = (s16)(s32)spawn_pos->z;

                spawned = mizarSetupMinionObj(&setup);
                if (spawned != NULL) {
                    spawned->sub_data = NULL;
                }
                gMod068_mizarinit_data_35 = 0.0f;
            } else {
                gMod068_mizarinit_data_35 += dt;
            }

            state->timer_10 -= dt;
            if (state->timer_10 <= 0.0f) {
                state->timer_10 = 0.0f;
                mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_MINIONS_END, 0);
            }
        } else if (gMod068_mizarinit_data_39 == 0) {
            state->step_B0 = 0;
        }
    }
}

void mizarinit_step_43(
    OpaquePtr state_raw,
    s32 unused_anim_data,
    s32 unused_model_inst,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;

    (void)unused_anim_data;
    (void)unused_model_inst;

    if (state->main_state_AA != JFG_MIZAR_PHASE_SHIELD) {
        state->step_B0 = 0;
        state->reserved_B6 = 0;
        state->timer_10 = 0.0f;
    } else {
        if (state->flags_BC == 0) {
            mizarCallStep56WithoutObj(state, JFG_MIZAR_ANIM_SHIELD_A);
            state->flags_BC |= 1;
            state->timer_10 = 5.0f;
        }

        if (state->flags_BC != 0) {
            state->timer_10 -= delta_f / JFG_MIZAR_FRAME_RATE_HZ;
            if (state->timer_10 <= 0.0f) {
                state->step_B0 = 0;
                state->reserved_B6 = 0;
                state->timer_10 = 0.0f;
            }
        }
    }
}

void mizarinit_step_44(
    OpaquePtr state_raw,
    s32 unused_anim_data,
    s32 unused_model_inst,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;

    (void)unused_anim_data;
    (void)unused_model_inst;

    if (state->flags_BC == 0) {
        mizarCallStep56WithoutObj(state, JFG_MIZAR_ANIM_SHIELD_B);
        state->flags_BC |= 1;
        state->timer_10 = 5.0f;
    }

    if (state->flags_BC != 0) {
        state->timer_10 -= delta_f / JFG_MIZAR_FRAME_RATE_HZ;
        if (state->timer_10 <= 0.0f) {
            state->step_B0 = 0;
            state->reserved_B6 = 0;
            state->timer_10 = 0.0f;
        }
    }
}

void mizarinit_step_45(s32 unused_obj, OpaquePtr state_raw, s32 delta_ticks, s32 unused_a3) {
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;

    (void)unused_obj;
    (void)unused_a3;

    if (state->target_rot_y_9E != state->rot_y_9A) {
        s16 cur_yaw;
        s16 target_yaw;
        s32 diff_fwd;
        s32 diff_rev;
        f32 signed_diff;

        state->rot_y_9A = dAngle(
            state->rot_y_9A,
            state->target_rot_y_9E,
            1.0f - Powerf(gMod068_mizarinit_data_89, delta_ticks)
        );
        cur_yaw = state->rot_y_9A;
        target_yaw = state->target_rot_y_9E;
        diff_fwd = (target_yaw - cur_yaw) & 0xFFFF;
        diff_rev = (cur_yaw - target_yaw) & 0xFFFF;
        signed_diff = (diff_rev < diff_fwd) ? -(f32)diff_rev : (f32)diff_fwd;

        if ((signed_diff >= -JFG_MIZAR_TURN_SNAP_EPS) && (signed_diff <= JFG_MIZAR_TURN_SNAP_EPS)) {
            state->rot_y_9A = target_yaw;
        }
    }
}

void mizarinit_step_46(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    OpaquePtr anim_data_raw,
    BytePtr *model_inst_raw,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;
    Wave6aModsBossesJfgMizarModelInstV2 *model_inst = mizar_obj->model_insts[(s32)mizar_obj->model_idx];
    const JfgMizarModelDef *model_def = model_inst->model_00;
    Vec3f *prev_positions = mizarGetCollPrevPositions();
    Vec3f part_positions[JFG_MIZAR_COLL_PART_COUNT];
    Vec3f part_deltas[JFG_MIZAR_COLL_PART_COUNT];
    f32 part_radii[JFG_MIZAR_COLL_PART_COUNT];
    u16 poly_masks[JFG_MIZAR_COLL_PART_COUNT];
    JfgMizarTrackHitInfo hit_infos[JFG_MIZAR_COLL_PART_COUNT];
    Vec3f push_accum = {0.0f, 0.0f, 0.0f};
    s32 hit_type_idx = 0;
    f32 accel_y = state->accel_y_3C - 1.0f;
    f32 vel_y = state->vel_y_38;
    f32 next_vel_y = vel_y + (accel_y * delta_f);
    f32 eff_accel_y = 0.0f;
    f32 speed_20 = state->speed_20;
    f32 accel_x = state->dir_x_24 * speed_20;
    f32 accel_z = state->dir_z_28 * speed_20;
    f32 cur_xz_speed;
    f32 next_vel_x;
    f32 next_vel_z;
    f32 next_xz_speed;
    f32 eff_xz_accel;
    f32 max_speed;
    f32 half_dt2;
    Vec3f next_pos;
    s16 inv_rot[3];
    s16 fwd_rot[3];
    u16 active_mask;
    u32 intersect_mask;
    f32 move_dy;
    u16 bit_mask;
    s32 i;

    (void)anim_data_raw;
    (void)model_inst_raw;

    if (accel_y > 0.0f) {
        if ((vel_y < JFG_MIZAR_MAX_VERT_SPEED) && (next_vel_y < JFG_MIZAR_MAX_VERT_SPEED)) {
            eff_accel_y = accel_y;
        } else if ((vel_y < JFG_MIZAR_MAX_VERT_SPEED) && (next_vel_y >= JFG_MIZAR_MAX_VERT_SPEED)) {
            eff_accel_y = (JFG_MIZAR_MAX_VERT_SPEED - vel_y) / delta_f;
        }
    } else if (accel_y < 0.0f) {
        if ((vel_y > -JFG_MIZAR_MAX_VERT_SPEED) && (next_vel_y > -JFG_MIZAR_MAX_VERT_SPEED)) {
            eff_accel_y = accel_y;
        } else if ((vel_y > -JFG_MIZAR_MAX_VERT_SPEED) && (next_vel_y <= -JFG_MIZAR_MAX_VERT_SPEED)) {
            eff_accel_y = (-JFG_MIZAR_MAX_VERT_SPEED - vel_y) / delta_f;
        }
    }

    cur_xz_speed = sqrtf((state->vel_x_2C * state->vel_x_2C) + (state->vel_z_30 * state->vel_z_30));
    next_vel_x = state->vel_x_2C + (accel_x * delta_f);
    next_vel_z = state->vel_z_30 + (accel_z * delta_f);
    next_xz_speed = sqrtf((next_vel_x * next_vel_x) + (next_vel_z * next_vel_z));
    eff_xz_accel = state->speed_20;
    max_speed = state->move_speed_34;

    if ((cur_xz_speed < next_xz_speed)
        && (!(cur_xz_speed < max_speed) || !(next_xz_speed < max_speed))) {
        if ((cur_xz_speed < max_speed) && (max_speed <= next_xz_speed)) {
            eff_xz_accel = (max_speed - cur_xz_speed) / delta_f;
        } else if (max_speed <= cur_xz_speed) {
            eff_xz_accel = 0.0f;
        }
    }

    half_dt2 = 0.5f * delta_f * delta_f;
    next_pos.x = mizar_obj->pos.x + (state->vel_x_2C * delta_f) + (state->dir_x_24 * eff_xz_accel * half_dt2);
    next_pos.y = mizar_obj->pos.y + (state->vel_y_38 * delta_f) + (eff_accel_y * half_dt2);
    next_pos.z = mizar_obj->pos.z + (state->vel_z_30 * delta_f) + (state->dir_z_28 * eff_xz_accel * half_dt2);

    if (max_speed <= next_xz_speed) {
        state->vel_x_2C = max_speed * (next_vel_x / next_xz_speed);
        state->vel_z_30 = max_speed * (next_vel_z / next_xz_speed);
    } else {
        state->vel_x_2C = next_vel_x;
        state->vel_z_30 = next_vel_z;
    }

    mizar_obj->vel_x = state->vel_x_2C;
    mizar_obj->vel_z = state->vel_z_30;
    state->vel_y_38 += eff_accel_y * delta_f;

    inv_rot[0] = (s16)(-state->prev_rot_z_94);
    inv_rot[1] = (s16)(-state->prev_rot_y_92);
    inv_rot[2] = (s16)(-state->prev_rot_x_90);
    fwd_rot[0] = state->rot_y_9A;
    fwd_rot[1] = state->tilt_pitch_98;
    fwd_rot[2] = state->tilt_roll_96;

    active_mask = state->flags_60;
    for (i = 0; i < JFG_MIZAR_COLL_PART_COUNT; i += 1) {
        const JfgMizarModelSphere *sphere = &model_def->spheres_34[i];
        Vec3f local_offset;

        part_radii[i] = sphere->radius * mizar_obj->scale;
        poly_masks[i] = ((active_mask & 1U) != 0U)
            ? (u16)(sphere->poly_flags | JFG_MIZAR_POLY_FLAG_ACTIVE)
            : (u16)sphere->poly_flags;

        local_offset.x = model_inst->anim_mats_6C[i].x - mizar_obj->pos.x;
        local_offset.y = model_inst->anim_mats_6C[i].y - mizar_obj->pos.y;
        local_offset.z = model_inst->anim_mats_6C[i].z - mizar_obj->pos.z;
        mathOneFloatYPR(inv_rot, &local_offset);
        mathOneFloatRPY(fwd_rot, &local_offset);

        part_positions[i].x = next_pos.x + local_offset.x;
        part_positions[i].y = next_pos.y + local_offset.y;
        part_positions[i].z = next_pos.z + local_offset.z;

        part_deltas[i].x = part_positions[i].x - next_pos.x;
        part_deltas[i].y = part_positions[i].y - next_pos.y;
        part_deltas[i].z = part_positions[i].z - next_pos.z;

        active_mask >>= 1;
    }

    trackMakePolylist(
        (f32)JFG_MIZAR_COLL_PART_COUNT,
        prev_positions,
        part_positions,
        part_radii,
        0,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    intersect_mask = mizarQueryTrackIntersect(
        mizar_obj,
        &next_pos,
        prev_positions,
        part_positions,
        part_radii,
        part_deltas,
        poly_masks,
        hit_infos,
        JFG_MIZAR_COLL_PART_COUNT,
        &hit_type_idx,
        &push_accum
    );

    move_dy = next_pos.y - mizar_obj->pos.y;
    objMoveXYZ(
        mizar_obj,
        next_pos.x - mizar_obj->pos.x,
        move_dy,
        next_pos.z - mizar_obj->pos.z
    );
    mizar_obj->vel_y = move_dy / delta_f;

    state->hit_flag_B8 = 0;
    state->hit_mask_62 = 0U;
    bit_mask = 1U;
    for (i = 0; i < JFG_MIZAR_COLL_PART_COUNT; i += 1) {
        if (((intersect_mask & 1U) != 0U) && ((hit_infos[i].hit_flags & JFG_MIZAR_HIT_MASK_SOLID) != 0U)) {
            state->hit_mask_62 |= bit_mask;
        }
        bit_mask = (u16)(bit_mask << 1);
        intersect_mask >>= 1;
    }

    if ((state->hit_mask_62 & mizarReadWordLowByte(&gMod068_mizarinit_data_28)) != 0U) {
        state->hit_flag_B8 = 1;
        state->vel_y_38 = 0.0f;
    }

    for (i = 0; i < JFG_MIZAR_COLL_PART_COUNT; i += 1) {
        prev_positions[i] = part_positions[i];
    }
}
