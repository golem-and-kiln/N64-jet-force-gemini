/* Mizar boss shockwave slam, laser beam barrages, and homing orb attacks. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b09.h"

static void mizarAimAndBeginAttack(
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj,
    Wave6aModsBossesJfgMizarStateV5 *state,
    const Vec3f *aim_origin,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    s32 delta_ticks,
    s32 aim_anim_id
) {
    f32 dx = target_x - aim_origin->x;
    f32 dy = target_y - aim_origin->y;
    f32 dz = target_z - aim_origin->z;
    s16 desired_yaw = (s16)(Arctanf(dx, dz) + JFG_MIZAR_HALF_TURN);
    s16 desired_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    state->rot_y_9A = mizarinit_step_58(state->rot_y_9A, desired_yaw, 0x200, delta_ticks);
    state->target_rot_y_9E = state->rot_y_9A;
    state->tilt_pitch_98 = mizarinit_step_58(state->tilt_pitch_98, desired_pitch, 0x100, delta_ticks);

    if ((desired_yaw == state->rot_y_9A) && (desired_pitch == state->tilt_pitch_98)) {
        state->flags_BC |= 1;
    }
    if ((state->flags_BC & 1) && !(state->flags_BC & 2)) {
        state->flags_BC |= 2;
        mizarinit_step_56(mizar_obj, state, aim_anim_id, 0);
    }
}

static void mizarUpdateBeamBarrage(
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj,
    Wave6aModsBossesJfgMizarStateV5 *state,
    const Wave6aModsBossesJfgMizarAnimObj *model_inst,
    const Wave6aModsBossesJfgMizarObjV3 *player_obj,
    s32 beam_count,
    f32 delta_f,
    s32 end_anim_id
) {
    const Vec3f *origin = &model_inst->anim_base_68[4];
    f32 dx = player_obj->pos.x - origin->x;
    f32 dy = (gMod068_mizarinit_bss_90 + 30.0f) - origin->y;
    f32 dz = player_obj->pos.z - origin->z;
    f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    f32 dir_x = dx / dist;
    f32 dir_y = dy / dist;
    f32 dir_z = dz / dist;
    JfgMizarBeamSetup beam_setup;
    s32 i;

    memset(&beam_setup, 0, sizeof(beam_setup));
    beam_setup.type_id = JFG_MIZAR_OBJ_TYPE_BEAM;
    beam_setup.flags_02 = 0x24;
    beam_setup.flags_03 = 0;
    beam_setup.param_0A = 0x200;
    beam_setup.step_dist = 20.0f;
    beam_setup.dir_x = dir_x;
    beam_setup.dir_y = dir_y;
    beam_setup.dir_z = dir_z;
    beam_setup.owner_obj = mizar_obj;

    for (i = 0; i < beam_count; i += 1) {
        f32 offset = (f32)i * beam_setup.step_dist;
        Wave6aModsBossesJfgMizarObjV3 *spawned;

        beam_setup.pos_x = (s16)(s32)(origin->x + (dir_x * offset));
        beam_setup.pos_y = (s16)(s32)(origin->y + (dir_y * offset));
        beam_setup.pos_z = (s16)(s32)(origin->z + (dir_z * offset));
        beam_setup.remaining_dist = dist - offset;
        spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&beam_setup), 1));
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }
    }

    state->timer_10 -= delta_f / JFG_MIZAR_FRAME_RATE_HZ;
    if (state->timer_10 <= 0.0f) {
        state->trigger_mask_1C |= 1;
        state->timer_18 = 0.5f;
        gMod068_mizarinit_data_42 = 1;
        state->step_B0 = 0;
        state->phase_flag_54 = 1;
        state->timer_10 = 0.0f;
        mizarinit_step_56(mizar_obj, state, end_anim_id, 0);
    }
}

static void mizarUpdateOrbBarrage(
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj,
    Wave6aModsBossesJfgMizarStateV5 *state,
    const Wave6aModsBossesJfgMizarAnimObj *model_inst,
    const Wave6aModsBossesJfgMizarObjV3 *player_obj,
    s32 use_player_y,
    f32 cooldown_secs,
    s16 max_shots,
    s32 end_anim_id,
    f32 delta_f
) {
    if (!(state->flags_BC & 0x30) && (state->attack_phase_88 == 0)) {
        state->attack_phase_88 = 4;
    }
    if ((state->charge_state_84 != NULL)
        && (state->charge_state_84->level_0B >= JFG_MIZAR_CHARGE_READY_LEVEL)) {
        state->flags_BC |= 8;
    }

    if ((state->timer_10 == 0.0f) && (state->flags_BC & 8)) {
        Vec3f *hand_origins = model_inst->anim_base_68;
        Vec3f *fire_origin;
        JfgMizarOrbSetup orb_setup;
        Wave6aModsBossesJfgMizarObjV3 *spawned;
        f32 target_y;

        if (player_obj == NULL) {
            player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
        }

        if (state->shot_count_BE & 1) {
            state->flags_BC |= 0x20;
            fire_origin = &hand_origins[1];
        } else {
            fire_origin = &hand_origins[0];
            state->flags_BC |= 0x10;
        }

        target_y = (use_player_y != 0)
            ? ((f32)(s16)(s32)player_obj->pos.y + 30.0f)
            : (gMod068_mizarinit_bss_90 + 30.0f);

        memset(&orb_setup, 0, sizeof(orb_setup));
        orb_setup.type_id = JFG_MIZAR_OBJ_TYPE_ORB;
        orb_setup.flags_02 = 0x18;
        orb_setup.flags_03 = 0;
        orb_setup.src_x = (s16)(s32)fire_origin->x;
        orb_setup.src_y = (s16)(s32)fire_origin->y;
        orb_setup.src_z = (s16)(s32)fire_origin->z;
        orb_setup.dst_x = (s16)(s32)player_obj->pos.x;
        orb_setup.dst_y = (s16)(s32)target_y;
        orb_setup.dst_z = (s16)(s32)player_obj->pos.z;
        orb_setup.speed = 30.0f;
        orb_setup.owner_obj = mizar_obj;
        orb_setup.origin_ptr = fire_origin;

        spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&orb_setup), 1));
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }

        amSndPlayXYZ(
            JFG_MIZAR_SND_ORB_FIRE,
            jfgMizarFloatBits(fire_origin->x),
            fire_origin->y,
            jfgMizarFloatBits(fire_origin->z),
            4,
            NULL
        );

        state->shot_count_BE += 1;
        state->timer_10 = cooldown_secs;
        if ((state->flags_BC & 0x30) == 0x30) {
            state->flags_BC = (s16)(state->flags_BC & 0xFFC7);
        }
    } else {
        state->timer_10 -= delta_f / JFG_MIZAR_FRAME_RATE_HZ;
        if (state->timer_10 <= 0.0f) {
            state->timer_10 = 0.0f;
            if (state->shot_count_BE == max_shots) {
                state->step_B0 = 0;
                mizarinit_step_56(mizar_obj, state, end_anim_id, 0);
            }
        }
    }
}

void mizarinit_step_36(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, OpaquePtr anim_data_raw, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    JfgMizarAnimData *anim_data = anim_data_raw;
    s16 flags_bc;

    (void)unused_a3;

    if (state->main_state_AA != 5) {
        state->step_B0 = 0;
        return;
    }

    flags_bc = state->flags_BC;
    state->flags_60 &= 0xFFEF;

    if (flags_bc & 1) {
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_SLAM_A, 0);
        state->flags_BC = (s16)(flags_bc & 0xFFFE);
    } else if (flags_bc & 2) {
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_SLAM_B, 0);
        state->action_flags_50 |= 0x100;
        state->flags_BC = (s16)(flags_bc & 0xFFFD);
    }

    if (state->anim_events_4C & 0x40) {
        const Vec3f *spawn_points = jfgMizarVec3Array(&gMod068_mizarinit_bss_74);
        f32 impact_x = spawn_points[4].x;
        f32 impact_z = spawn_points[4].z;
        f32 impact_y = spawn_points[4].y - (anim_data->bounds_34->offset_y_38 * mizar_obj->scale);

        camStartShake(0, 0.0f, 0.0f, JFG_MIZAR_SHAKE_AMP_SMALL, JFG_MIZAR_SHAKE_FRAMES_SHORT);
        amSndPlayXYZ(
            JFG_MIZAR_SND_DEATH_BOOM,
            jfgMizarFloatBits(impact_x),
            impact_y,
            jfgMizarFloatBits(impact_z),
            4,
            NULL
        );

        jfgMizarSpawnShockwaveAndFan(
            impact_x,
            impact_y,
            impact_z,
            state->rot_y_9A,
            1.0f,
            2.0f,
            30.0f,
            5.0f,
            gMod068_mizarinit_data_85,
            gMod068_mizarinit_data_84
        );
    }
}

void mizarinit_step_37(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    OpaquePtr model_inst_raw,
    s32 beam_count,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    Wave6aModsBossesJfgMizarAnimObj *model_inst = model_inst_raw;

    (void)unused_anim_data;

    if (state->main_state_AA != 0xA) {
        gMod068_mizarinit_data_42 = 1;
        state->step_B0 = 0;
        state->phase_flag_54 = 1;
        state->timer_10 = 0.0f;
        return;
    }

    if (state->flags_BC == 0) {
        state->flags_BC |= 1;
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_BEAM_P2_START, 0);
    }
    if (state->anim_events_4C & 0x10) {
        gMod068_mizarinit_data_42 = 0;
        state->attack_phase_88 = 2;
        state->timer_10 = 1.0f;
    }
    if (state->timer_10 > 0.0f) {
        const Wave6aModsBossesJfgMizarObjV3 *player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));

        mizarUpdateBeamBarrage(
            mizar_obj,
            state,
            model_inst,
            player_obj,
            beam_count,
            delta_f,
            JFG_MIZAR_ANIM_BEAM_P2_END
        );
    }
}

void mizarinit_step_38(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    OpaquePtr model_inst_raw,
    s32 delta_ticks,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    Wave6aModsBossesJfgMizarAnimObj *model_inst = model_inst_raw;
    const Wave6aModsBossesJfgMizarObjV3 *player_obj;
    const Wave6aModsBossesJfgMizarPartDef *part_defs;
    const Vec3f *bone_positions;
    const Vec3f *aim_origin;
    f32 aim_y;

    (void)unused_anim_data;

    if (state->main_state_AA != 4) {
        gMod068_mizarinit_data_42 = 1;
        state->step_B0 = 0;
        state->phase_flag_54 = 1;
        state->timer_10 = 0.0f;
        return;
    }

    player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
    part_defs = jfgMizarPartDefs(&gMod068_mizarinit_data_15);
    bone_positions = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);
    aim_origin = &bone_positions[part_defs[0].waypt_idx];
    aim_y = gMod068_mizarinit_bss_90 + 30.0f;

    mizarAimAndBeginAttack(
        mizar_obj,
        state,
        aim_origin,
        player_obj->pos.x,
        aim_y,
        player_obj->pos.z,
        delta_ticks,
        JFG_MIZAR_ANIM_BEAM_AIM
    );

    if (state->anim_events_4C & 0x10) {
        gMod068_mizarinit_data_42 = 0;
        state->attack_phase_88 = 2;
        state->timer_10 = 2.0f;
    }
    if (state->timer_10 > 0.0f) {
        mizarUpdateBeamBarrage(
            mizar_obj,
            state,
            model_inst,
            player_obj,
            delta_ticks,
            delta_f,
            JFG_MIZAR_ANIM_BEAM_END
        );
    }
}

void mizarinit_step_39(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    OpaquePtr model_inst_raw,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    Wave6aModsBossesJfgMizarAnimObj *model_inst = model_inst_raw;

    (void)unused_anim_data;

    if (state->main_state_AA != 0xA) {
        state->step_B0 = 0;
        state->timer_10 = 0.0f;
        return;
    }

    state->flags_BC |= 1;
    if ((state->flags_BC & 1) && !(state->flags_BC & 2)) {
        state->flags_BC |= 2;
        mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_ORB_P2_START, 0);
    }
    if (state->anim_events_4C & 0x200) {
        state->flags_BC |= 4;
    }
    if (state->flags_BC & 4) {
        mizarUpdateOrbBarrage(
            mizar_obj,
            state,
            model_inst,
            NULL,
            0,
            gMod068_mizarinit_data_86,
            4,
            JFG_MIZAR_ANIM_ORB_P2_END,
            delta_f
        );
    }
}

void mizarinit_step_40(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    OpaquePtr model_inst_raw,
    s32 delta_ticks,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarObjV3 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV5 *state = state_raw;
    Wave6aModsBossesJfgMizarAnimObj *model_inst = model_inst_raw;
    const Wave6aModsBossesJfgMizarObjV3 *player_obj;
    const Vec3f *bone_positions;
    const Vec3f *aim_origin;

    (void)unused_anim_data;

    if (state->main_state_AA != 4) {
        state->step_B0 = 0;
        state->timer_10 = 0.0f;
        return;
    }

    player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
    bone_positions = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);
    aim_origin = &bone_positions[gMod068_mizarinit_data_22];

    mizarAimAndBeginAttack(
        mizar_obj,
        state,
        aim_origin,
        player_obj->pos.x,
        player_obj->pos.y,
        player_obj->pos.z,
        delta_ticks,
        JFG_MIZAR_ANIM_ORB_AIM_P1
    );

    if (state->anim_events_4C & 0x200) {
        state->flags_BC |= 4;
    }
    if (state->flags_BC & 4) {
        mizarUpdateOrbBarrage(
            mizar_obj,
            state,
            model_inst,
            player_obj,
            1,
            gMod068_mizarinit_data_87,
            6,
            JFG_MIZAR_ANIM_ORB_END_P1,
            delta_f
        );
    }
}
