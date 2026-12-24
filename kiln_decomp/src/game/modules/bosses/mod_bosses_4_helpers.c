/* Jet Force Gemini modules/bosses module (mod_bosses_4_helpers): implements mizarControl. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b07.h"

static void mizarUpdateGroundHeight(const Wave6aModsBossesJfgMizarStateV3 *state) {
    s16 *ground_dirty = mizarGetGroundHeightDirtyPtr();
    const Vec3f *arena_center = mizarGetArenaCenter();
    BytePtr track_hits = NULL;
    BytePtr hit_hits = NULL;
    s32 track_found = 0;
    s32 hit_found = 0;
    f32 track_y = MIZAR_HEIGHT_INVALID;
    f32 hit_y = MIZAR_HEIGHT_INVALID;

    if (*ground_dirty == 0) {
        return;
    }

    if ((state->state_flags & MIZAR_FLAG_PHASE2) != 0) {
        trackGetHeights(arena_center->x, arena_center->z, MIZAR_HEIGHT_QUERY_MASK, &track_hits);
        gMod068_mizarinit_bss_90 = mizarReadFirstHeight(track_hits);
        *ground_dirty = 0;
        return;
    }

    hit_found = hitGetHeights(arena_center->x, arena_center->z, MIZAR_HEIGHT_QUERY_MASK, &hit_hits);
    track_found = trackGetHeights(arena_center->x, arena_center->z, MIZAR_HEIGHT_QUERY_MASK, &track_hits);
    if (track_found != 0) {
        track_y = mizarReadFirstHeight(track_hits);
    }
    if (hit_found != 0) {
        hit_y = mizarReadFirstHeight(hit_hits);
    }

    gMod068_mizarinit_bss_90 = (track_y < hit_y) ? hit_y : track_y;
    *ground_dirty = 0;
}

static void mizarUpdatePhase2(
    JfgMizarObject *mizar_obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    const JfgMizarPlayerState *player_state,
    s32 delta_ticks,
    f32 delta_f
) {
    state->control_flags |= MIZAR_CTRL_FLAG_ACTIVE;
    if ((player_state->char_id == MIZAR_PLAYER_SPECIAL_CHAR_ID) &&
        ((state->state_flags & MIZAR_FLAG_CUTSCENE) == 0)) {
        mizarinit_step_13(mizar_obj, state);
    }

    switch (state->phase) {
    case MIZAR_PHASE_INTRO:
        mizarinit_step_3(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P2_STAGE11:
        mizarinit_step_6(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P2_STAGE12:
        mizarinit_step_8(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P2_STAGE13:
        mizarinit_step_10(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P2_STAGE14:
        mizarinit_step_12(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_COMMON_STEP14:
        mizarCallStep14(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_END:
    default:
        break;
    }

    if (state->subphase == MIZAR_SUBPHASE_P2_STEP4) {
        mizarinit_step_4(mizar_obj, state, delta_ticks, delta_f);
    }

    switch (state->attack_mode) {
    case MIZAR_ATK_MODE_1:
        mizarCallStep35(state, anim_data, model_inst);
        break;
    case MIZAR_ATK_MODE_2:
        mizarCallStep37(mizar_obj, state, anim_data, model_inst, delta_ticks, delta_f);
        break;
    case MIZAR_ATK_MODE_3:
        mizarCallStep39(mizar_obj, state, anim_data, model_inst, delta_f);
        break;
    case MIZAR_ATK_MODE_6:
        mizarCallStep43(state, anim_data, model_inst, delta_f);
        break;
    case MIZAR_ATK_MODE_7:
        mizarCallStep44(state, anim_data, model_inst, delta_f);
        break;
    default:
        break;
    }
}

static void mizarUpdatePhase1(
    JfgMizarObject *mizar_obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    const JfgMizarPlayerState *player_state,
    s32 delta_ticks,
    f32 delta_f
) {
    state->control_flags |= MIZAR_CTRL_FLAG_ACTIVE;
    if (player_state->char_id == MIZAR_PLAYER_SPECIAL_CHAR_ID) {
        mizarinit_step_49(mizar_obj, 2, 0);
    }

    switch (state->phase) {
    case MIZAR_PHASE_INTRO:
        mizarCallStep16(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE1:
        mizarCallStep17(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE2:
        mizarCallStep21(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE3:
        mizarCallStep23(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE4:
        mizarCallStep28(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE5:
        mizarCallStep19(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE6:
        mizarCallStep30(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE7:
        mizarCallStep31(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE8:
        mizarCallStep25(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_P1_STAGE9:
        mizarCallStep26(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_COMMON_STEP14:
        mizarCallStep14(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_PHASE_END:
        mizarCallStep32(mizar_obj, state, delta_ticks, delta_f);
        break;
    default:
        break;
    }

    switch (state->subphase) {
    case MIZAR_SUBPHASE_P1_STEP33:
        mizarCallStep33(mizar_obj, state, delta_ticks, delta_f);
        break;
    case MIZAR_SUBPHASE_P1_STEP34:
        mizarCallStep34(mizar_obj, state, delta_ticks, delta_f);
        break;
    default:
        break;
    }

    switch (state->attack_mode) {
    case MIZAR_ATK_MODE_1:
        mizarCallStep36(mizar_obj, state, anim_data, model_inst);
        break;
    case MIZAR_ATK_MODE_2:
        mizarCallStep38(mizar_obj, state, anim_data, model_inst, delta_ticks, delta_f);
        break;
    case MIZAR_ATK_MODE_3:
        mizarCallStep40(mizar_obj, state, anim_data, model_inst, delta_ticks, delta_f);
        break;
    case MIZAR_ATK_MODE_4:
        mizarCallStep41(mizar_obj, state, anim_data, model_inst, delta_ticks, delta_f);
        break;
    case MIZAR_ATK_MODE_5:
        mizarCallStep42(mizar_obj, state, anim_data, model_inst, delta_f);
        break;
    default:
        break;
    }

    mizarCallStep45(mizar_obj, state, delta_ticks, delta_f);
}

static void mizarCollectLimbDamage(JfgMizarObject *mizar_obj, Wave6aModsBossesJfgMizarStateV3 *state) {
    JfgMizarMeshHit *mesh_hit = mizar_obj->mesh_hit;
    const JfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();
    JfgMizarLimbState *limb_states = mizarGetLimbStates();
    s32 limb_idx = 0;

    if (mesh_hit->hit_state == MIZAR_HIT_CLEARED_MARKER) {
        return;
    }

    for (limb_idx = 0; limb_idx < MIZAR_LIMB_COUNT; limb_idx++) {
        const JfgMizarLimbConfig *cfg = &limb_configs[limb_idx];
        JfgMizarLimbState *limb = &limb_states[limb_idx];
        s16 total_dmg = 0;
        s32 part_idx = 0;

        if ((cfg->hit_part_start < 0) || (limb->hit_enabled == 0)) {
            continue;
        }

        for (part_idx = cfg->hit_part_start; part_idx <= cfg->hit_part_end; part_idx++) {
            JfgMizarMeshPart *part = &mesh_hit->parts[part_idx];
            total_dmg = (s16)(total_dmg + part->pending_damage);
            part->pending_damage = 0;
        }

        if (total_dmg != 0) {
            limb->hit_flash_flag = 1;
            limb->hp = (s16)(limb->hp - total_dmg);
            state->frame_damage += total_dmg;
        }
    }

    mesh_hit->hit_state = MIZAR_HIT_CLEARED_MARKER;
}

static s16 *mizarEmitLimbAnimCmds(const Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks) {
    const JfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();
    JfgMizarLimbState *limb_states = mizarGetLimbStates();
    s16 *cursor = mizarGetAnimCmdCursor();
    s16 root_cmd_base = (s16)(limb_configs[0].bone_idx * 6);
    s32 limb_idx = 0;

    *cursor++ = root_cmd_base;
    *cursor++ = state->body_rot_y;
    *cursor++ = (s16)(root_cmd_base + 4);
    *cursor++ = state->body_rot_x;

    for (limb_idx = 0; limb_idx < MIZAR_LIMB_COUNT; limb_idx++) {
        JfgMizarLimbState *limb = &limb_states[limb_idx];
        s16 bone_cmd_base = (s16)(limb_configs[limb_idx].bone_idx * 6);

        if (limb->target_rot_x != limb->cur_rot_x) {
            limb->cur_rot_x = dAngle(
                limb->cur_rot_x,
                limb->target_rot_x,
                1.0f - Powerf(limb->rot_x_decay, delta_ticks)
            );
        }
        if (limb->target_rot_y != limb->cur_rot_y) {
            limb->cur_rot_y = dAngle(
                limb->cur_rot_y,
                limb->target_rot_y,
                1.0f - Powerf(limb->rot_y_decay, delta_ticks)
            );
        }
        if (limb->target_rot_z != limb->cur_rot_z) {
            limb->cur_rot_z = dAngle(
                limb->cur_rot_z,
                limb->target_rot_z,
                1.0f - Powerf(limb->rot_z_decay, delta_ticks)
            );
        }

        if (limb->cur_rot_x != 0) {
            *cursor++ = (s16)(bone_cmd_base + 2);
            *cursor++ = limb->cur_rot_x;
        }
        if (limb->cur_rot_y != 0) {
            *cursor++ = bone_cmd_base;
            *cursor++ = limb->cur_rot_y;
        }
        if (limb->cur_rot_z != 0) {
            *cursor++ = (s16)(bone_cmd_base + 4);
            *cursor++ = limb->cur_rot_z;
        }

        if (limb->scale != 1.0f) {
            s16 q15_scale = mizarFloatScaleToQ15(limb->scale);
            *cursor++ = (s16)(bone_cmd_base | MIZAR_ANIM_CMD_SCALE_BIT);
            *cursor++ = q15_scale;
            *cursor++ = (s16)((bone_cmd_base + 2) | MIZAR_ANIM_CMD_SCALE_BIT);
            *cursor++ = q15_scale;
            *cursor++ = (s16)((bone_cmd_base + 4) | MIZAR_ANIM_CMD_SCALE_BIT);
            *cursor++ = q15_scale;
        }
    }

    mizarSetAnimCmdCursor(cursor);
    return cursor;
}

static void mizarSyncBoneOutputs(const Wave6aModsBossesJfgMizarStateV3 *state, const JfgMtx44Cols *bone_matrices) {
    const JfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();
    const JfgMizarLimbState *limb_states = mizarGetLimbStates();
    Vec3f *bone_positions = mizarGetBonePositions();
    f32 active_scale = gMod068_mizarinit_data_67;
    s32 phase2 = (state->state_flags & MIZAR_FLAG_PHASE2) != 0;
    s32 i = 0;

    for (i = 0; i < MIZAR_BONE_POS_COUNT; i++) {
        bone_positions[i].x = bone_matrices[i].col3.x;
        bone_positions[i].y = bone_matrices[i].col3.y;
        bone_positions[i].z = bone_matrices[i].col3.z;
    }

    if ((limb_states[2].scale != active_scale) && !phase2) {
        mizarCopyMtxRotCols(mizarGetLimb2Mtx(), &bone_matrices[limb_configs[2].bone_idx]);
    }
    if ((limb_states[3].scale != active_scale) && !phase2) {
        mizarCopyMtxRotCols(mizarGetLimb3Mtx(), &bone_matrices[limb_configs[3].bone_idx]);
    }
    if ((limb_states[6].scale != active_scale) && phase2) {
        JfgMtx44Cols *dst_array = mizarGetLimb6MtxArray();
        s16 base_bone = limb_configs[6].bone_idx;
        for (i = 0; i < MIZAR_LIMB6_MTX_COUNT; i++) {
            mizarCopyMtxRotCols(&dst_array[i], &bone_matrices[base_bone + i]);
        }
    }
    if ((limb_states[5].scale != active_scale) && phase2) {
        JfgMtx44Cols *dst_array = mizarGetLimb5MtxArray();
        s16 base_bone = limb_configs[5].bone_idx;
        for (i = 0; i < MIZAR_LIMB5_MTX_COUNT; i++) {
            mizarCopyMtxRotCols(&dst_array[i], &bone_matrices[base_bone + i]);
        }
    }
    if ((limb_states[4].scale != active_scale) && phase2) {
        mizarCopyMtxRotCols(mizarGetLimb4Mtx(), &bone_matrices[limb_configs[4].bone_idx]);
    }
}

void mizarControl(OpaquePtr obj_raw, s32 delta_ticks) {
    JfgMizarObject *mizar_obj = mizarObjFromOpaque(obj_raw);
    JfgMizarModelInst *model_inst = mizar_obj->model_insts[(s32)mizar_obj->model_idx];
    OpaquePtr anim_data = model_inst->anim_data;
    Wave6aModsBossesJfgMizarStateV3 *state = mizar_obj->state;
    const Wave6aModsBossesJfgMizarPlayerObj *player_obj = NULL;
    JfgMizarLimbState *limb_states = mizarGetLimbStates();
    s16 *anim_cmd_cursor = NULL;
    const JfgMtx44Cols *bone_matrices = NULL;
    f32 delta_f = (f32)delta_ticks;
    s32 limb_idx = 0;

    mizarSetAnimCmdCursor(mizarGetAnimCmdBuf());
    gMod068_mizarinit_bss_3 = 0;
    state->trigger_mask = 0;
    state->control_flags = 0U;
    state->action_flags = 0;
    state->reserved_54 = 0;
    state->frame_damage = 0;
    state->prev_rot_x = state->body_rot_x;
    state->prev_rot_y = state->body_rot_y;
    state->prev_rot_z = state->body_rot_z;

    mizarUpdateGroundHeight(state);

    player_obj = mizarGetPlayerObject(0);
    if ((state->state_flags & MIZAR_FLAG_PHASE2) != 0) {
        mizarUpdatePhase2(mizar_obj, state, anim_data, model_inst, player_obj->state, delta_ticks, delta_f);
    } else {
        mizarUpdatePhase1(mizar_obj, state, anim_data, model_inst, player_obj->state, delta_ticks, delta_f);
    }

    mizarCallStep46(mizar_obj, state, anim_data, model_inst, delta_f);
    mizarCollectLimbDamage(mizar_obj, state);

    if ((state->state_flags & MIZAR_FLAG_CUTSCENE) == 0) {
        if ((state->state_flags & MIZAR_FLAG_PHASE2) != 0) {
            mizarCallStep52(mizar_obj, state, anim_data, model_inst);
            mizarCallStep53(mizar_obj, state, anim_data, model_inst);
            mizarCallStep54(mizar_obj, state, anim_data, model_inst);
            if (state->frame_damage >= MIZAR_HEAVY_DAMAGE_THRESHOLD) {
                state->action_flags |= MIZAR_ACTION_FLAG_HEAVY_DAMAGE;
            }
        } else {
            mizarCallStep50(mizar_obj, state, anim_data, model_inst, delta_ticks);
        }
    }
    mizarCallStep51(mizar_obj, state, anim_data, model_inst, delta_f);

    if ((mizar_obj->flags_06 & MIZAR_OBJ_FLAG_DISABLE_TIMER) == 0) {
        state->timer -= delta_f / MIZAR_FRAME_RATE_HZ;
        if (state->timer > 0.0f) {
            state->trigger_mask |= 1;
        } else {
            state->timer = 0.0f;
        }
        mizar_obj->trigger_mask = state->trigger_mask;
        partUpdateTriggers(mizar_obj, delta_ticks);
        mizar_obj->rot_y = 0;
        mizar_obj->rot_z = 0;
    }
    mizar_obj->rot_x = state->body_rot_z;

    mizarEmitLimbAnimCmds(state, delta_ticks);
    mizarCallStep57(mizar_obj, state, delta_ticks, delta_f);

    anim_cmd_cursor = mizarGetAnimCmdCursor();
    *anim_cmd_cursor++ = MIZAR_ANIM_CMD_END;
    mizarSetAnimCmdCursor(anim_cmd_cursor);

    mizarCallStep47(mizar_obj, state, anim_data, model_inst, delta_ticks);
    mizarCallStep55(mizar_obj, state, anim_data, model_inst);
    mizarGenAnimMatrices(model_inst, anim_data, mizar_obj, 1.0f, 0.0f);

    bone_matrices = model_inst->mtx_arrays[(s32)model_inst->mtx_array_idx];
    mizarLightObject(mizar_obj, model_inst, bone_matrices);
    objAnimTextures(mizar_obj, anim_data, model_inst, (s32)model_inst->tex_anim_flag);
    model_inst->tex_anim_flag = 0;

    for (limb_idx = 0; limb_idx < MIZAR_LIMB_COUNT; limb_idx++) {
        limb_states[limb_idx].hit_flash_flag = 0;
    }

    mizarSyncBoneOutputs(state, bone_matrices);
}
