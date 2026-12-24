/* Jet Force Gemini objects module (animation_helpers): sprite rendering, gun matrix computation, and gun sub-model rendering. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b03.h"

void objects_helper_15(BytePtr *obj_raw) {
    OpaquePtr obj_opaque = obj_raw;
    Wave4bObjectsJfgAnimObject *obj = obj_opaque;
    s16 obj_type = obj->obj_type;
    s32 col_override = 0;
    s32 has_prim_override = 0;
    s32 has_env_override = 0;
    s32 sprite_flags;
    s32 prim_rgb = 0xFF;
    f32 scale;
    const JfgLightInfo *light;
    u32 alpha;
    OpaquePtr sprite_frame_raw;
    const JfgSpriteFrame *sprite_frame;

    if (obj_type == JFG_OBJ_TYPE_RUNLINK_A3) {
        jfgCallSpriteRunlinkA3(obj);
        return;
    }

    sprite_flags = (s32)obj->flags_06 | JFG_OBJ_FLAG_SPRITE_BASE;
    scale = obj->scale;
    if (scale < 0.0f) {
        sprite_flags |= JFG_OBJ_FLAG_FLIP_SCALE;
        obj_type = obj->obj_type;
        obj->scale = -scale;
    }

    light = obj->light_ptr;
    if (light != NULL) {
        has_prim_override = 1;
        has_env_override = 1;
        prim_rgb = (s32)(light->intensity * 255.0f);
    }

    alpha = (u32)obj->alpha;
    if (alpha < JFG_ALPHA_OPAQUE) {
        sprite_flags |= JFG_OBJ_FLAG_SPRITE_ALPHA;
        has_prim_override = 1;
    }

    sprite_frame_raw = obj->parts[obj->part_index];
    sprite_frame = sprite_frame_raw;

    if (obj_type == JFG_OBJ_TYPE_ENEMY_BUG) {
        JfgBugState *bug_state = obj->state_ptr;

        if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_REFRACT) == 0) {
            return;
        }
        if (refractThisObject == 0) {
            s16 fog_near = 0;
            s16 fog_far = 0;
            s16 fog_max_near = 0;
            u8 fog_r = 0;
            u8 fog_g = 0;
            u8 fog_b = 0;
            u8 fog_wave = 0;

            if (bug_state->refract_flag == 0U) {
                return;
            }
            jfgTrackGetFogBytes(0, &fog_near, &fog_far, &fog_max_near, &fog_r, &fog_g, &fog_b, &fog_wave);
            jfgEmitMainDlCmd(JFG_GFX_CMD_SETFOGCOLOR, JFG_GFX_FOG_LOCKON_RED_PACKED);
            jfgEmitMainDlCmd(JFG_GFX_CMD_MOVEWORD_FOG, JFG_GFX_FOG_DEFAULT_PARAMS);
            jfgCallSpriteRunlinkRefract(obj, sprite_frame_raw, sprite_flags, (s32)alpha, 1);
            jfgEmitMainDlCmd(
                JFG_GFX_CMD_SETFOGCOLOR,
                ((u32)fog_r << 24) | ((u32)fog_g << 16) | ((u32)fog_b << 8) | 0xFFU
            );
            jfgEmitFogMultiplierOffset(fog_near, fog_far);
            bug_state->refract_flag = 0U;
            return;
        }
        obj_type = obj->obj_type;
    }

    if (obj_type == JFG_OBJ_TYPE_SPRITE_COL_91) {
        const JfgSpriteTint91 *tint = obj->state_ptr;
        sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, tint->r, tint->g, tint->b);
        col_override = 1;
    } else if (obj_type == JFG_OBJ_TYPE_SPRITE_GLOW) {
        sprSetIA2ColOverride(0xE0U, 0xFFU, 0xFFU, 0x10U, 0xA0U, 0x40U);
        col_override = 1;
    } else if (obj_type == JFG_OBJ_TYPE_SWITCH_ORB) {
        switch (obj->variant_id) {
        case JFG_SW_1:
            sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, 0x80U, 0x00U, 0xCCU);
            break;
        case JFG_SW_2:
            sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, 0xD0U, 0x00U, 0x00U);
            break;
        default:
            sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, 0x00U, 0x28U, 0xFFU);
            break;
        }
        col_override = 1;
    } else if ((obj_type == JFG_OBJ_TYPE_SPRITE_TINTED) &&
               ((sprite_frame->flags_06 & JFG_SPRITE_FRAME_FLAG_TINT) != 0)) {
        const JfgSpriteTint26 *tint = obj->state_ptr;
        sprSetIA2ColOverride(tint->prim_r, tint->prim_g, tint->prim_b, tint->env_r, tint->env_g, tint->env_b);
        col_override = 1;
    } else if ((obj_type == JFG_OBJ_TYPE_COLOR_CYCLE) &&
               (obj->color_cycle_ptr != NULL) &&
               ((obj->color_cycle_ptr->cycle_flags & JFG_COLOR_CYCLE_ENABLE_BIT) != 0U)) {
        const JfgColorCycleEntry *palette = jfgColorCycleEntries();
        const JfgColorCycleEntry *prim_col = palette;
        const JfgColorCycleEntry *env_col = palette;

        if (obj->color_cycle_ptr != NULL) {
            u8 flags = obj->color_cycle_ptr->cycle_flags;
            prim_col = &palette[flags & JFG_COLOR_CYCLE_IDX_MASK];
            env_col = &palette[(flags >> JFG_COLOR_CYCLE_ENV_SHIFT) & JFG_COLOR_CYCLE_IDX_MASK];
        }
        sprSetIA2ColOverride(prim_col->r, prim_col->g, prim_col->b, env_col->r, env_col->g, env_col->b);
        col_override = 1;
    } else if (obj_type == JFG_OBJ_TYPE_GEM_OR_CRYSTAL) {
        if (obj->model_id == JFG_MODEL_ID_CRYSTAL_ALT) {
            sprSetIA2ColOverride(0xFFU, 0xFFU, 0x00U, 0xE5U, 0x00U, 0x00U);
        } else {
            sprSetIA2ColOverride(0x28U, 0xFFU, 0x3CU, 0x05U, 0x46U, 0x0BU);
        }
        col_override = 1;
    } else {
        if ((has_prim_override != 0) || (alpha < JFG_ALPHA_OPAQUE)) {
            u32 rgb = (u32)prim_rgb & 0xFFU;
            jfgEmitMainDlCmd(
                JFG_GFX_CMD_SETPRIMCOLOR,
                (rgb << 24) | (rgb << 16) | (rgb << 8) | (alpha & 0xFFU)
            );
        } else {
            jfgEmitMainDlCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_COLOR_WHITE_RGBA);
        }

        if (has_env_override != 0) {
            jfgEmitMainDlCmd(
                JFG_GFX_CMD_SETENVCOLOR,
                ((u32)light->env_r << 24) | ((u32)light->env_g << 16) | ((u32)light->env_b << 8) | (u32)light->env_a
            );
        } else {
            jfgEmitMainDlCmd(JFG_GFX_CMD_SETENVCOLOR, JFG_GFX_COLOR_WHITE_RGB0);
        }
    }

    camDoSprite(
        jfgMainDlCursorPtr(),
        jfgMainMtxCursorPtr(),
        jfgMainVtxCursorPtr(),
        obj_raw,
        (s32)(intptr_t)sprite_frame_raw,
        sprite_flags,
        (u8)alpha
    );

    if (obj->obj_type == JFG_OBJ_TYPE_ENEMY_BUG) {
        const JfgBugState *bug_state = obj->state_ptr;
        const JfgSquadMemberState *squad_state = bug_state->squad_obj->state_ptr;

        if (squad_state->tribal_id == JFG_TRIBAL_ID_SPECIAL) {
            jfgCallSpriteRunlinkRefract(obj, sprite_frame_raw, sprite_flags, (s32)(u8)alpha, 0);
        }
    }

    if (col_override != 0) {
        sprClearIA2ColOverride();
    }
    if (has_prim_override != 0) {
        jfgEmitMainDlCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_COLOR_WHITE_RGBA);
    }
    if (has_env_override != 0) {
        jfgEmitMainDlCmd(JFG_GFX_CMD_SETENVCOLOR, JFG_GFX_COLOR_WHITE_RGB0);
    }
}

static s32 objResolveGunPartIndex(const Wave4bObjectsJfgAnimObject *obj, s32 gun_part_idx) {
    if (obj->obj_type == JFG_OBJ_TYPE_PLAYER) {
        OpaquePtr pstate_raw = obj->state_ptr;
        const JfgPlayerAnimState *pstate = pstate_raw;

        if ((pstate->is_opening_chest != 0U) && (controlPlayerOpeningChest(pstate_raw, NULL) < 2)) {
            return JFG_GUN_PART_CHEST_OVERRIDE;
        }
        if ((gun_part_idx >= JFG_GUN_PART_LIMIT) || (pstate->gun_override > 0)) {
            return JFG_GUN_PART_DEFAULT_CAP;
        }
    }
    return gun_part_idx;
}

s32 objMakeGunMtx(
    OpaquePtr obj_raw,
    OpaquePtr inst_raw,
    OpaquePtr model_raw,
    s32 gun_part_idx,
    OpaquePtr out_mtx_raw,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z
) {
    const Wave4bObjectsJfgAnimObject *obj = obj_raw;
    const Wave4bObjectsJfgModelInstance *inst = inst_raw;
    const Wave4bObjectsJfgModelHeader *model = model_raw;
    f32 *out_mtx = out_mtx_raw;
    const Wave4bObjectsJfgAnimObject *gun_obj;
    const Wave4bObjectsJfgAnimObject *gun_part;
    const f32 *src_mtx;
    s32 i;

    gun_part_idx = objResolveGunPartIndex(obj, gun_part_idx);

    if (obj->attach_ptr == NULL) {
        return 0;
    }

    gun_obj = obj->attach_ptr->gun_obj;
    if (gun_obj == NULL) {
        return 0;
    }

    {
        const Mtx44 *mtx_table = inst->matrices[inst->buf_idx];
        const void *src_opaque = &mtx_table[model->gun_cfg->mtx_idx];
        src_mtx = src_opaque;
    }

    for (i = 0; i < 15; i++) {
        out_mtx[i] = src_mtx[i];
    }
    out_mtx[3] = 0.0f;
    out_mtx[7] = 0.0f;
    out_mtx[11] = 0.0f;
    out_mtx[15] = 1.0f;

    if ((obj->obj_type == JFG_OBJ_TYPE_VEHICLE_OR_MECH) &&
        (model->gun_cfg != NULL) &&
        (gEngineDataVar_53 != -1)) {
        const s16 *model_ids = &gEngineDataVar_53;
        s16 target_id = obj->model_id;

        while (*model_ids != -1) {
            if (target_id == *model_ids) {
                const Vec3f *offset = inst->gun_offset;
                out_mtx[12] = offset->x;
                out_mtx[13] = offset->y;
                out_mtx[14] = offset->z;
                break;
            }
            model_ids++;
        }
    }

    gun_part = gun_obj->parts[gun_part_idx];
    if (gun_part == NULL) {
        return 0;
    }

    {
        const Vec3f *muzzle = gun_part->state_ptr;
        if (muzzle == NULL) {
            return 0;
        }
        mathMtxXFMF(out_mtx_raw, muzzle->x, muzzle->y, muzzle->z, out_x, out_y, out_z);
    }
    return 1;
}

OpaquePtr objects_helper_16(
    BytePtr *obj_raw,
    BytePtr *inst_raw,
    OpaquePtr model_raw,
    s32 gun_part_idx,
    f32 *gun_mtx
) {
    OpaquePtr obj_opaque = obj_raw;
    const Wave4bObjectsJfgAnimObject *obj = obj_opaque;
    Wave4bObjectsJfgAnimObject *gun_obj;
    Wave4bObjectsJfgModelInstance *gun_inst;
    const Wave4bObjectsJfgModelHeader *gun_model;
    OpaquePtr selected_dl;
    OpaquePtr tex_offsets;

    (void)inst_raw;
    (void)model_raw;

    if (gEngineDataVar_52 != 0U) {
        return NULL;
    }

    gun_part_idx = objResolveGunPartIndex(obj, gun_part_idx);

    if (obj->attach_ptr == NULL) {
        return NULL;
    }

    gun_obj = obj->attach_ptr->gun_obj;
    if (gun_obj == NULL) {
        return NULL;
    }

    gun_inst = gun_obj->parts[gun_part_idx];
    if (gun_inst == NULL) {
        return NULL;
    }

    if (gun_inst->needs_update != 0) {
        OpaquePtr gun_mtx_opaque = gun_mtx;
        lightObject(gun_obj, gun_inst, obj->light_ptr, gun_mtx_opaque);
        gun_model = gun_inst->model;
        if (gun_model->has_tex_anim != 0U) {
            objAnimTextures(gun_obj, gun_inst->model, gun_inst, (s32)gun_inst->needs_update);
        }
        gun_inst->needs_update = 0;
    }

    gun_model = gun_inst->model;
    selected_dl = (obj->alpha < JFG_ALPHA_OPAQUE) ? gun_model->translucent_dl : gun_model->opaque_dl;
    if (gun_model->has_tex_anim != 0U) {
        tex_offsets = gun_inst->tex_offsets[gun_inst->buf_idx];
    } else {
        tex_offsets = &NullTextureOffsets;
    }

    {
        OpaquePtr gun_mtx_opaque = gun_mtx;
        camPushFloatModelMtx(jfgMainDlCursorPtr(), jfgMainMtxCursorPtr(), gun_mtx_opaque);
    }

    jfgEmitMainDlCmd(
        (jfgToSeg0Addr(gun_inst->matrices[gun_inst->buf_idx]) & 0x00FFFFFFU) | JFG_GFX_CMD_MODELDL,
        jfgToSeg0Addr(gun_inst->vtx_data)
    );
    jfgEmitMainDlCmd(JFG_GFX_CMD_SEGMENT_TEX, jfgToSeg0Addr(tex_offsets));
    jfgEmitMainDlCmd(JFG_GFX_CMD_DL, jfgToSeg0Addr(selected_dl));
    jfgEmitMainDlCmd(JFG_GFX_CMD_MODELDL, 0U);
    camRestoreModelMtx(jfgMainDlCursorPtr());
    return jfgTexDPInitMainDl();
}
