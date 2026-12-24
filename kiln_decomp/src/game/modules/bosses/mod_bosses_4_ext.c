/* Mizar boss phase transitions, aim tracking, defeat sequence, and part fade helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b06.h"

static void mizarRestorePlayerLock(s16 lock_param) {
    JfgMizarPlayerObj *player_obj = jfgMizarPlayerObjFromS32(objGetPlayerNo(0));
    JfgMizarPlayerCtrl *player_ctrl = player_obj->control;

    player_ctrl->lock_flag_18E = 0;
    player_ctrl->lock_param_5C8 = lock_param;
    frontSetInstrumentsHide(0);
}

static void mizarBeginCutsceneLock(OpaquePtr obj_raw, s16 waypoint_idx) {
    JfgMizarPlayerObj *player_obj = jfgMizarPlayerObjFromS32(objGetPlayerNo(0));
    JfgMizarPlayerCtrl *player_ctrl = player_obj->control;
    Vec3f *waypoints = jfgMizarWaypoints();

    player_ctrl->lock_flag_18E = 1;
    player_ctrl->lock_param_5C8 = JFG_MIZAR_LOCK_RANGE_ACTIVE;
    frontSetInstrumentsHide(1);

    gMod068_mizarinit_data_47 = &waypoints[waypoint_idx];
    objEnsureNotTargetted(jfgMizarObjToS32(obj_raw));
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_4, 0);
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_5, 0);
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_6, 0);
}

static void mizarStartRetreatPhase(OpaquePtr obj_raw, Wave6aModsBossesJfgMizarStateV2 *state, s16 waypoint_idx, s16 phase_id, s32 anim_id) {
    mizarBeginCutsceneLock(obj_raw, waypoint_idx);
    state->mode_A8 = JFG_MIZAR_MODE_CUTSCENE;
    state->phase_AA = phase_id;
    mizarinit_step_56(obj_raw, state, anim_id, 0);
    if (state->snd_handle_58 != 0) {
        amSndStopXYZ(state->snd_handle_58);
    }
}

static void mizarStartDefeatPhase(OpaquePtr obj_raw, Wave6aModsBossesJfgMizarStateV2 *state, s16 phase_id, s32 anim_id) {
    gMod068_mizarinit_data_48 = JFG_MIZAR_CAM_DIST_DEFEAT;
    mizarBeginCutsceneLock(obj_raw, gMod068_mizarinit_data_22);
    state->sub_phase_14 = 0;
    state->mode_A8 = JFG_MIZAR_MODE_CUTSCENE;
    state->phase_AA = phase_id;
    state->timer_10 = 0.0f;
    mizarinit_step_56(obj_raw, state, anim_id, 0);
    if (state->snd_handle_58 != 0) {
        amSndStopXYZ(state->snd_handle_58);
    }
    state->state_flags_50 |= JFG_MIZAR_STATE_FLAG_FALLING;
}

static void mizarFinishPartCutscene(OpaquePtr obj_raw, Wave6aModsBossesJfgMizarStateV2 *state, s32 dt_frames, s32 secondary_part, s32 skip_flag) {
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_4, 1);
    if ((state->flags_48 & skip_flag) == 0) {
        mizarinit_step_49(obj_raw, secondary_part, 1);
    }
    state->mode_A8 = JFG_MIZAR_MODE_COMBAT;
    state->phase_AA = JFG_MIZAR_PHASE_COMBAT;
    mizarRestorePlayerLock((s16)dt_frames);
}

static void mizarAdvancePartFade(f32 *fade_val, f32 damp_base, f32 clamp_threshold, s32 dt_frames) {
    f32 cur = *fade_val;
    f32 next = cur + ((1.0f - cur) * (1.0f - Powerf(damp_base, dt_frames)));

    *fade_val = next;
    if (clamp_threshold < next) {
        *fade_val = 1.0f;
    }
}

void mizarinit_step_3(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt_frames, f32 dt_frames_f) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;

    (void)dt_frames_f;

    if ((state->anim_flags_4C & JFG_MIZAR_ANIM_FLAG_DONE) != 0) {
        mizarinit_step_49(obj_raw, JFG_MIZAR_PART_4, 1);
        state->mode_A8 = JFG_MIZAR_MODE_COMBAT;
        state->phase_AA = JFG_MIZAR_PHASE_COMBAT;
        if (state->phase2_flag_0F == 0) {
            mizarinit_step_49(obj_raw, JFG_MIZAR_PART_6, 1);
            mizarinit_step_49(obj_raw, JFG_MIZAR_PART_5, 1);
            mizarRestorePlayerLock((s16)dt_frames);
        }
    }
}

void mizarinit_step_4(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt_frames, f32 dt_frames_f) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;
    JfgMizarPlayerObj *player_obj = jfgMizarPlayerObjFromS32(objGetPlayerNo(0));
    Vec3f *waypoints = jfgMizarWaypoints();
    Vec3f *target_wp = &waypoints[gMod068_mizarinit_data_17];
    f32 dx = player_obj->pos.x - target_wp->x;
    f32 dz = player_obj->pos.z - target_wp->z;
    s16 cur_sub = state->sub_state_B0;
    s16 stage = state->stage_B6;
    s32 ready;

    (void)obj_raw;
    (void)dt_frames;
    (void)dt_frames_f;

    gMod068_mizarinit_bss_41 = gMod068_mizarinit_data_68;

    if ((cur_sub == JFG_MIZAR_SUB_ATTACK_A) || (cur_sub == JFG_MIZAR_SUB_PHASE2_A) || (cur_sub == JFG_MIZAR_SUB_PHASE2_B)) {
        gMod068_mizarinit_bss_31 = 0;
    } else {
        gMod068_mizarinit_bss_31 = (s16)((Arctanf(dx, dz) - (s32)state->yaw_9A) + JFG_MIZAR_HALF_TURN_ANGLE);
    }

    ready = ((state->anim_flags_4C & JFG_MIZAR_ANIM_FLAG_DONE) != 0) || (cur_sub == JFG_MIZAR_SUB_IDLE);
    if (!ready) {
        return;
    }

    if (stage == 0) {
        s32 roll = ((state->flags_48 & JFG_MIZAR_FLAG_PART5_ACTIVE) != 0)
            ? mathRnd(10, 29)
            : mathRnd(0, 29);
        s32 next_sub = roll;

        if (roll < 10) {
            next_sub = JFG_MIZAR_SUB_ATTACK_A;
        } else if (roll < 20) {
            next_sub = JFG_MIZAR_SUB_ATTACK_B;
        } else if (roll < 30) {
            next_sub = JFG_MIZAR_SUB_ATTACK_C;
        }

        state->timer_BC = 0;
        state->timer_BE = 0;
        state->sub_state_B0 = (s16)next_sub;
        state->timer_10 = 0.0f;
    } else if (stage == 1) {
        s16 next_sub = JFG_MIZAR_SUB_PHASE2_A;

        if ((state->flags_48 & JFG_MIZAR_FLAG_PART5_ACTIVE) != 0) {
            if ((state->flags_48 & JFG_MIZAR_FLAG_PART6_ACTIVE) != 0) {
                next_sub = JFG_MIZAR_SUB_PHASE2_B;
            }
        }

        state->timer_BC = 0;
        state->timer_BE = 0;
        state->timer_10 = 0.0f;
        state->sub_state_B0 = next_sub;
    }
}

void mizarinit_step_5(OpaquePtr obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;

    mizarStartRetreatPhase(obj_raw, state, gMod068_mizarinit_data_26, JFG_MIZAR_PHASE_RETREAT_A, JFG_MIZAR_ANIM_RETREAT_A);
}

void mizarinit_step_6(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt_frames, f32 dt_frames_f) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;
    s32 anim_flags;

    (void)dt_frames_f;

    gMod068_mizarinit_bss_31 = 0;
    anim_flags = state->anim_flags_4C;
    if ((anim_flags & JFG_MIZAR_ANIM_FLAG_PART6_HIT) != 0) {
        gMod068_mizarinit_bss_68 = 1;
    } else if ((anim_flags & JFG_MIZAR_ANIM_FLAG_DONE) != 0) {
        mizarFinishPartCutscene(obj_raw, state, dt_frames, JFG_MIZAR_PART_5, JFG_MIZAR_FLAG_PART5_ACTIVE);
    }
}

void mizarinit_step_7(OpaquePtr obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;

    mizarStartRetreatPhase(obj_raw, state, gMod068_mizarinit_data_24, JFG_MIZAR_PHASE_RETREAT_B, JFG_MIZAR_ANIM_RETREAT_B);
}

void mizarinit_step_8(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt_frames, f32 dt_frames_f) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;
    s32 anim_flags;

    (void)dt_frames_f;

    gMod068_mizarinit_bss_31 = 0;
    anim_flags = state->anim_flags_4C;
    if ((anim_flags & JFG_MIZAR_ANIM_FLAG_PART5_HIT) != 0) {
        gMod068_mizarinit_bss_64 = 1;
    } else if ((anim_flags & JFG_MIZAR_ANIM_FLAG_DONE) != 0) {
        mizarFinishPartCutscene(obj_raw, state, dt_frames, JFG_MIZAR_PART_6, JFG_MIZAR_FLAG_PART6_ACTIVE);
    }
}

void mizarinit_step_9(OpaquePtr obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;

    mizarStartDefeatPhase(obj_raw, state, JFG_MIZAR_PHASE_DEFEAT_A, JFG_MIZAR_ANIM_DEFEAT_A);
}

void mizarinit_step_10(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt_frames, f32 dt_frames_f) {
    Wave6aModsBossesJfgMizarObj *obj = obj_raw;
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;
    Vec3f *waypoints = jfgMizarWaypoints();

    gMod068_mizarinit_bss_31 = 0;

    if (obj->light_ptr != NULL) {
        toggleLight(*obj->light_ptr);
    }
    if (state->snd_handle_5C != 0) {
        amSndSetXYZ(jfgMizarOpaqueFromS32(state->snd_handle_5C), obj->pos.x, obj->pos.y, obj->pos.z);
    }

    switch (state->sub_phase_14) {
        case 0: {
            s32 anim_flags = state->anim_flags_4C;

            if ((anim_flags & JFG_MIZAR_ANIM_FLAG_DEATH_READY) != 0) {
                gMod068_mizarinit_bss_61 = 1;
            } else if ((anim_flags & JFG_MIZAR_ANIM_FLAG_DONE) != 0) {
                gMod068_mizarinit_data_47 = &waypoints[jfgMizarPart0WaypointIdx()];
                state->vel_x_2C = Sinf((u32)(s32)state->yaw_9A) * JFG_MIZAR_DEATH_SPIN_VEL;
                state->accel_x_38 = 1.0f;
                state->vel_z_30 = Cosf((s32)state->yaw_9A) * JFG_MIZAR_DEATH_SPIN_VEL;
                state->accel_z_3C = 1.0f;
                state->timer_10 = JFG_MIZAR_DEATH_SPIN_SECS;
            } else if (obj->cur_anim_id == JFG_MIZAR_ANIM_SPIN_DIE) {
                state->collision_mask_60 |= JFG_MIZAR_COLLISION_DEATH_MASK;
                state->spin_angle_98 = (s16)(state->spin_angle_98 + (dt_frames << JFG_MIZAR_SPIN_RATE_SHIFT));
                state->timer_10 -= dt_frames_f / JFG_MIZAR_FRAME_RATE_HZ;
                if (state->timer_10 <= 0.0f) {
                    state->vel_x_2C = 0.0f;
                    state->accel_x_38 = 0.0f;
                    state->vel_z_30 = 0.0f;
                    state->timer_10 = 0.0f;
                    state->sub_phase_14 += 1;
                }
            }
            break;
        }
        case 1: {
            Vec3f *explosion_wp = &waypoints[gMod068_mizarinit_data_17];

            explosionStart(
                JFG_MIZAR_EXPLOSION_TYPE,
                (s16)(s32)explosion_wp->x,
                (s16)(s32)explosion_wp->y,
                (s16)(s32)explosion_wp->z,
                JFG_MIZAR_EXPLOSION_SCALE,
                0
            );
            camStartShake(0, 0.0f, 0.0f, JFG_MIZAR_SHAKE_AMP, JFG_MIZAR_SHAKE_TICKS);
            amSndPlay(JFG_MIZAR_SFX_EXPLODE, NULL);
            setupClearScreen(jfgMizarClearScreenDesc(&gMod068_mizarinit_data_12));
            objFreeObject(gMod068_mizarinit_data_8);
            objFreeObject(gMod068_mizarinit_data_9);
            objFreeObject(gMod068_mizarinit_data_10);
            objFreeObject(gMod068_mizarinit_data_11);
            obj->flags_06 |= JFG_MIZAR_OBJ_FLAG_HIDDEN;
            state->sub_phase_14 += 1;
            state->timer_10 = JFG_MIZAR_POST_EXPLODE_SECS;
            if (state->snd_handle_5C != 0) {
                amSndStopXYZ(state->snd_handle_5C);
            }
            break;
        }
        case 2:
            state->timer_10 -= dt_frames_f / JFG_MIZAR_FRAME_RATE_HZ;
            if (state->timer_10 <= 0.0f) {
                s32 next_char = mainGetNextCharacter();
                mainChangeLevel(JFG_MIZAR_LEVEL_NEXT_ARENA, next_char, 0, (s32)frontGetMode(), 1, 0);
            }
            break;
        default:
            break;
    }
}

void mizarinit_step_11(OpaquePtr obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;

    mizarStartDefeatPhase(obj_raw, state, JFG_MIZAR_PHASE_DEFEAT_B, JFG_MIZAR_ANIM_DEFEAT_B);
}

void mizarinit_step_12(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt_frames, f32 dt_frames_f) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;

    (void)obj_raw;
    (void)dt_frames;
    (void)dt_frames_f;

    gMod068_mizarinit_bss_31 = 0;
    if ((state->anim_flags_4C & JFG_MIZAR_ANIM_FLAG_WARP_EXIT) != 0) {
        s32 next_char = mainGetNextCharacter();
        mainChangeLevel(JFG_MIZAR_LEVEL_ESCAPE, next_char, 0, (s32)frontGetMode(), 1, 0);
    }
}

void mizarinit_step_13(OpaquePtr obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;
    JfgMizarPlayerObj *player_obj = jfgMizarPlayerObjFromS32(objGetPlayerNo(0));
    JfgMizarPlayerCtrl *player_ctrl = player_obj->control;
    Vec3f *waypoints = jfgMizarWaypoints();

    state->phase_AA = JFG_MIZAR_PHASE_ESCAPE;
    state->mode_A8 = JFG_MIZAR_MODE_CUTSCENE;
    state->flags_48 |= JFG_MIZAR_FLAG_CUTSCENE_LOCK;

    objEnsureNotTargetted(jfgMizarObjToS32(obj_raw));
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_4, 0);
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_6, 0);
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_5, 0);
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_2, 0);

    player_ctrl->lock_flag_18E = 1;
    frontSetInstrumentsHide(1);
    gMod068_mizarinit_data_47 = &waypoints[gMod068_mizarinit_data_17];
    mizarinit_step_56(obj_raw, state_raw, JFG_MIZAR_ANIM_ESCAPE, 0);
}

void mizarinit_step_14(OpaquePtr obj_raw, OpaquePtr state_raw, f32 dt_frames_f, f32 unused_dt_f) {
    /* Binary passes s32 frame count in $a2; game_api.h types this slot as f32. */
    s32 dt_frames = (s32)dt_frames_f;

    (void)obj_raw;
    (void)state_raw;
    (void)unused_dt_f;

    gMod068_mizarinit_bss_31 = 0;

    if (gMod068_mizarinit_bss_66 != 1.0f) {
        mizarAdvancePartFade(&gMod068_mizarinit_bss_66, gMod068_mizarinit_data_69, gMod068_mizarinit_data_70, dt_frames);
    }
    if (gMod068_mizarinit_bss_62 != 1.0f) {
        mizarAdvancePartFade(&gMod068_mizarinit_bss_62, gMod068_mizarinit_data_71, gMod068_mizarinit_data_72, dt_frames);
    }
}

void mizarinit_step_15(OpaquePtr obj_raw, OpaquePtr state_raw) {
    Wave6aModsBossesJfgMizarStateV2 *state = state_raw;
    JfgMizarPlayerObj *player_obj = jfgMizarPlayerObjFromS32(objGetPlayerNo(0));
    JfgMizarPlayerCtrl *player_ctrl = player_obj->control;

    state->flags_48 |= JFG_MIZAR_FLAG_CUTSCENE_LOCK;
    player_ctrl->lock_flag_18E = 1;
    frontSetInstrumentsHide(1);
    gMod068_mizarinit_data_47 = state_raw;

    objEnsureNotTargetted(jfgMizarObjToS32(obj_raw));
    mizarinit_step_49(obj_raw, JFG_MIZAR_PART_2, 0);
    mizarinit_step_20(obj_raw);
}
