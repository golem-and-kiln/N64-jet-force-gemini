/* Player/weapon attachment effects, exhaust cones, flash-part colors, and per-part fog state. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b02.h"

s32 objects_helper_17(BytePtr *dl_cursor, BytePtr *mtx_cursor, BytePtr *obj_raw) {
    OpaquePtr raw = obj_raw;
    JfgAnimEffectsObj *obj = raw;
    JfgAnimTargetObj *target_obj = obj->target_obj;
    JfgAnimEffectsObjState *obj_state = obj->state;
    BytePtr dl = *dl_cursor;
    BytePtr mtx = *mtx_cursor;
    s16 target_type = target_obj->obj_type;
    JfgAnimPlayerCtrlState *player_ctrl = NULL;
    s32 draw_ready = 0;
    s32 effect_kind = 0;

    if (target_type == JFG_ANIM_OBJ_TYPE_PLAYER) {
        JfgAnimPlayerCtrlState *ctrl;
        JfgAnimCharProfile *profile;
        u8 char_slot_byte;

        if (target_obj->sub_60 == NULL) {
            return 0;
        }

        ctrl = target_obj->state_68;
        if ((ctrl->character_id & JFG_ANIM_PLAYER_CHAR_MASK) == JFG_ANIM_PLAYER_CHAR_MASK) {
            return 0;
        }

        profile = mainGetGameCharacter((s32)ctrl->player_idx, (s32)ctrl->character_id);
        char_slot_byte = profile->char_slot_byte;
        if (ctrl->override_char_flag_1FA != 0U) {
            char_slot_byte = 0U;
        }

        if (((ctrl->flags_540 & JFG_ANIM_PLAYER_FLAG_DRAW_FX) != 0U)
            && (target_obj->sub_60->active_flag != 0)
            && ((char_slot_byte == 2U)
                || (char_slot_byte == 0U)
                || (char_slot_byte == 4U)
                || (char_slot_byte == 7U))) {
            draw_ready = 1;
        }

        if (draw_ready != 0) {
            const JfgAnimCharRotEntry *rot_entry = &jfgAnimCharRotTable()[(s32)ctrl->character_id];
            JfgAnimTransform xf;
            Mtx44 muzzle_mtx;

            camPushFloatModelMtx(&dl, jfgAnimByteCursorToWordArr(&mtx), jfgAnimOpaqueToWordArr(&ctrl->model_mtx_78));

            xf.rot_x = rot_entry->rot_x;
            xf.rot_y = rot_entry->rot_y;
            xf.rot_z = rot_entry->rot_z;
            xf.pad_06 = 0;
            xf.scale = 1.0f;
            xf.pos.x = 0.0f;
            xf.pos.y = 0.0f;
            xf.pos.z = 0.0f;

            mathRpyXyzMtx(jfgAnimOpaqueToWord(&muzzle_mtx), &xf.rot_x);
            camPushMuzzleMtx(
                &dl,
                jfgAnimByteCursorToWordArr(&mtx),
                &ctrl->muzzle_offset_544,
                jfgAnimOpaqueToWordArr(&muzzle_mtx)
            );
        }

        player_ctrl = ctrl;
        effect_kind = (s32)char_slot_byte;
    } else if (target_type == JFG_ANIM_OBJ_TYPE_MUZZLE_FX) {
        if (obj->free_on_draw != 0) {
            TrapDanglingJump(&dl, jfgAnimByteCursorToWordArr(&mtx), jfgAnimOpaqueToF32Bits(target_obj));
            effect_kind = (s32)obj_state->effect_kind;
            draw_ready = 1;
            objFreeObject(obj);
        }
    } else if ((target_type == JFG_ANIM_OBJ_TYPE_RIGGED) || (obj->free_on_draw != 0)) {
        f32 scale_factor = 1.0f;
        JfgAnimModelSlot *model_slot;
        JfgAnimModel *model;
        u8 attach_idx;

        if (target_type == JFG_ANIM_OBJ_TYPE_RIGGED) {
            JfgAnimTargetState18 *target_state = target_obj->state_68;
            u8 denom_byte = target_state->sub_24->state->scale_denom;
            scale_factor = JFG_ANIM_EFFECT_SCALE_NUM / (f32)(u32)denom_byte;
        }

        model_slot = target_obj->models[(s32)obj->model_idx];
        model = model_slot->model;
        attach_idx = obj_state->attach_idx;

        if (((s32)attach_idx < (s32)model->attach_count) && (model_slot->slot_dirty_0A == 0)) {
            u16 bone_idx = model->attach_points[(s32)attach_idx].bone_idx;
            JfgMtx44Cols *bone_mtx = &model_slot->mtx_arrays_10[(s32)model_slot->mtx_slot_0B][(s32)bone_idx];
            JfgAnimTransform xf;
            Mtx44 muzzle_mtx;
            Mtx44 scale_mtx;
            s32 scale_bits = jfgAnimF32ToS32Bits(scale_factor);

            bone_mtx->col0.w = 0.0f;
            bone_mtx->col1.w = 0.0f;
            bone_mtx->col2.w = 0.0f;
            bone_mtx->col3.w = 1.0f;

            camPushFloatModelMtx(&dl, jfgAnimByteCursorToWordArr(&mtx), jfgAnimOpaqueToWordArr(bone_mtx));

            xf.rot_x = 0;
            xf.rot_y = JFG_ANIM_MUZZLE_ROT_Y;
            xf.rot_z = 0;
            xf.pad_06 = 0;
            xf.scale = 1.0f;
            xf.pos.x = 0.0f;
            xf.pos.y = 0.0f;
            xf.pos.z = 0.0f;

            mathRpyXyzMtx(jfgAnimOpaqueToWord(&muzzle_mtx), &xf.rot_x);
            mathScaleMtx(&scale_mtx, scale_bits, scale_bits, scale_bits);
            mathMtxCatF(&muzzle_mtx, &scale_mtx, &muzzle_mtx);

            camPushMuzzleMtx(
                &dl,
                jfgAnimByteCursorToWordArr(&mtx),
                &model_slot->attach_positions_68[(s32)attach_idx],
                jfgAnimOpaqueToWordArr(&muzzle_mtx)
            );
            draw_ready = 1;
            effect_kind = (s32)obj_state->effect_kind;
        }

        if (obj->free_on_draw != 0) {
            objFreeObject(obj);
        }
    }

    if (draw_ready != 0) {
        f32 part_scales[JFG_ANIM_EFFECT_MAX_PARTS];
        u8 part_alphas[JFG_ANIM_EFFECT_MAX_PARTS];
        const JfgAnimEffectsPartEntry *entries = NULL;
        s32 part_count = 0;
        s32 i;

        for (i = 0; i < JFG_ANIM_EFFECT_MAX_PARTS; i++) {
            part_alphas[i] = (u8)JFG_ANIM_ALPHA_OPAQUE;
            part_scales[i] = 1.0f;
        }

        switch (effect_kind) {
        case JFG_SW_2:
        case JFG_SW_7:
            part_count = 2;
            entries = jfgAnimEffectsTable54();
            break;
        case JFG_SW_0:
            part_count = 1;
            entries = jfgAnimEffectsTable55();
            break;
        case JFG_SW_4: {
            JfgAnimAuxState4 *aux_state = player_ctrl->aux_560->state;
            entries = jfgAnimEffectsTable56();
            part_count = 1;
            part_scales[0] = aux_state->scale_a + aux_state->scale_b;
            part_alphas[0] = aux_state->alpha;
            break;
        }
        default:
            break;
        }

        for (i = 0; i < part_count; i++) {
            const JfgAnimEffectsPartEntry *entry = &entries[i];
            u32 vtx_addr = jfgAnimKseg0FromU32(entry->vtx_offset);
            u32 tri_addr = jfgAnimKseg0FromU32(entry->tri_offset);
            u32 vtx_cnt = (u32)entry->vtx_count;
            u32 tri_cnt = (u32)entry->tri_count;
            u32 vtx_cmd0;
            u32 tri_cmd0;

            camScaleModelMtx(&dl, jfgAnimByteCursorToWordArr(&mtx), part_scales[i] * entry->scale);
            jfgAnimEmitGfxCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
            jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_SETPRIMCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA | (u32)part_alphas[i]);

            texDPTextureX(&dl, obj->textures[(s32)entry->tex_idx], JFG_ANIM_EFFECT_TEX_FLAGS, 0);

            vtx_cmd0 = ((((vtx_cnt * 8U) | (vtx_addr & 6U)) & 0xFFU) << 16)
                | JFG_ANIM_GFX_VTX_OP
                | (((vtx_cnt * 10U) + 8U) & 0xFFFFU);
            jfgAnimEmitGfxCmd(&dl, vtx_cmd0, vtx_addr);

            tri_cmd0 = (((((tri_cnt - 1U) * 16U) | 1U) & 0xFFU) << 16)
                | JFG_ANIM_GFX_TRI_OP
                | ((tri_cnt * 16U) & 0xFFFFU);
            jfgAnimEmitGfxCmd(&dl, tri_cmd0, tri_addr);
        }

        camRestoreModelMtx(&dl);
        *dl_cursor = dl;
        *mtx_cursor = mtx;
    }

    return 0;
}

void objDrawPlayerEffects(BytePtr *dl_cursor, BytePtr *mtx_cursor, OpaquePtr obj_raw) {
    JfgAnimPlayerEffectsObj *obj = obj_raw;
    JfgAnimPlayerCtrlState *state = obj->state;
    JfgAnimModelSlot *model_slot = obj->models[0];
    s16 order[JFG_ANIM_MAX_CONES];
    f32 cone_proj_z[JFG_ANIM_MAX_CONES];
    OpaquePtr cone_ptrs[JFG_ANIM_MAX_CONES];
    JfgMtx44Cols *cone_mtxs[JFG_ANIM_MAX_CONES];
    s16 cone_alphas[JFG_ANIM_MAX_CONES];
    s16 count = 0;
    s16 i;

    for (i = 0; i < JFG_ANIM_MAX_CONES; i++) {
        u8 timer = state->cone_timer[i];
        if (timer != 0U) {
            OpaquePtr cone = state->cone_ptrs[i];
            if (cone != NULL) {
                Vec3f *attach_pos = &model_slot->attach_positions_68[(s32)state->cone_attach_idx[i]];
                s8 mtx_slot = model_slot->mtx_slot_0B;
                s8 bone_idx = state->cone_bone_idx[i];

                order[count] = count;
                cone_proj_z[count] = camGetProjZ(attach_pos->x, attach_pos->y, attach_pos->z);
                cone_ptrs[count] = cone;
                cone_mtxs[count] = &model_slot->mtx_arrays_10[(s32)mtx_slot][(s32)bone_idx];
                cone_alphas[count] = (s16)timer;
                count++;
            }
        }
    }

    if (count > 0) {
        s16 limit;

        for (limit = (s16)(count - 1); limit > 0; limit--) {
            s16 j;
            for (j = 0; j < limit; j++) {
                s16 idx_a = order[j];
                s16 idx_b = order[j + 1];

                if (cone_proj_z[idx_b] < cone_proj_z[idx_a]) {
                    order[j] = idx_b;
                    order[j + 1] = idx_a;
                }
            }
        }

        for (i = 0; i < count; i++) {
            s16 idx = order[i];

            jfgAnimEmitGfxCmd(dl_cursor, JFG_ANIM_GFX_MTX_CONE_LOAD, jfgAnimKseg0Addr(cone_mtxs[idx]));
            fxDrawCone(dl_cursor, cone_ptrs[idx], JFG_ANIM_CONE_TEX_MODE, (s32)cone_alphas[idx] & 0xFF);
        }

        jfgAnimEmitGfxCmd(dl_cursor, JFG_GFX_MOVEWORD_LIGHTCOL, 0U);
    }

    if (state->aux_550 != NULL) {
        /* TODO: overlay call also passes (&rot_table[state->character_id], &state->muzzle_offset_544, &state->model_mtx_78);
         * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
        TrapDanglingJump(
            dl_cursor,
            jfgAnimByteCursorToWordArr(mtx_cursor),
            jfgAnimOpaqueToF32Bits(state->aux_550)
        );
    }
}

void objSetFlashPartColour(u8 r, u8 g, u8 b, u8 duration) {
    gEngineDataVar_58 = r;
    gEngineDataVar_59 = g;
    gEngineDataVar_60 = b;
    gEngineDataVar_61 = duration;
}

void objClearFlashes(u8 clear_flag) {
    gEngineDataVar_62 = clear_flag;
}

void objects_helper_18(BytePtr *obj_raw, s32 part_idx) {
    OpaquePtr raw = obj_raw;
    JfgAnimTargetObj *obj = raw;
    s16 fog_near = 0;
    s16 fog_far = 0;
    s16 fog_max_near = 0;
    u8 fog_r = 0U;
    u8 fog_g = 0U;
    u8 fog_b = 0U;
    u8 fog_wave_speed = 0U;

    jfgAnimTrackGetFogBytes(0, &fog_near, &fog_far, &fog_max_near, &fog_r, &fog_g, &fog_b, &fog_wave_speed);

    if (obj->obj_type == JFG_ANIM_OBJ_TYPE_RIGGED) {
        JfgAnimTargetState18 *state = obj->state_68;
        u16 part_mask = (u16)(1U << ((u32)part_idx & 31U));

        if ((state->flash_mask_A4 & part_mask) != 0U) {
            u32 flash_rgba = ((u32)gEngineDataVar_58 << 24)
                | ((u32)gEngineDataVar_59 << 16)
                | ((u32)gEngineDataVar_60 << 8)
                | JFG_ANIM_ALPHA_OPAQUE;

            jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETFOGCOLOR, flash_rgba);
            jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_FOG_POS_CMD, JFG_ANIM_FLASH_FOG_DEFAULT);

            if (gEngineDataVar_62 != 0U) {
                state->flash_mask_A4 &= (u16)(~part_mask);
                if (gEngineDataVar_61 != 0U) {
                    gEngineDataVar_61--;
                    if (gEngineDataVar_61 == 0U) {
                        gEngineDataVar_58 = (u8)JFG_ANIM_FLASH_RESET_R;
                        gEngineDataVar_59 = (u8)JFG_ANIM_FLASH_RESET_G;
                        gEngineDataVar_60 = (u8)JFG_ANIM_FLASH_RESET_B;
                    }
                }
            }
        } else {
            u32 fog_rgba = ((u32)fog_r << 24)
                | ((u32)fog_g << 16)
                | ((u32)fog_b << 8)
                | JFG_ANIM_ALPHA_OPAQUE;
            s32 fog_range = (s32)fog_far - (s32)fog_near;
            s32 fog_mult = JFG_ANIM_FOG_SCALE_BASE / fog_range;
            s32 fog_offset = (JFG_ANIM_FOG_SCALE_BASE - ((s32)fog_near * 0x100)) / fog_range;
            u32 fog_param = (((u32)fog_mult) << 16) | ((u32)fog_offset & 0xFFFFU);

            jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETFOGCOLOR, fog_rgba);
            jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_FOG_POS_CMD, fog_param);
        }
    } else if (obj->obj_type == JFG_ANIM_OBJ_TYPE_SPECIAL_82) {
        /* TODO: overlay call passes (&gEngineStateVar_80, obj, part_idx);
         * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
        TrapDanglingJump(
            jfgAnimGlobalGfxCursor(),
            jfgAnimOpaqueToWordArr(obj_raw),
            jfgAnimBitsS32ToF32(part_idx)
        );
    }
}
