/* Jet Force Gemini animation cache loading, reference counting, and skeletal matrix generation. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b12.h"

OpaquePtr level_helper_45(s16 anim_id) {
    OpaquePtr cache_raw = gEngineStateVar_184;
    JfgAnimCacheEntry *anim_cache = cache_raw;
    OpaquePtr tbl_raw = gEngineStateVar_185;
    const u32 *rom_offsets = tbl_raw;
    s32 free_slot = -1;
    s32 slot_idx;
    s32 pair_idx;
    u32 rom_offset;
    u32 data_size;
    JfgAnimFile *anim;

    for (slot_idx = 0; slot_idx < gEngineStateVar_188; slot_idx++) {
        if (anim_cache[slot_idx].anim_id == (s32)anim_id) {
            anim_cache[slot_idx].anim->ref_count += 1;
            return anim_cache[slot_idx].anim;
        }
        if (anim_cache[slot_idx].anim_id == -1) {
            free_slot = slot_idx;
        }
    }

    if (free_slot == -1) {
        free_slot = gEngineStateVar_188;
        if (gEngineStateVar_188 >= JFG_ANIM_CACHE_MAX) {
            return NULL;
        }
        gEngineStateVar_188 += 1;
    }

    jfgRomLoadSection(JFG_ANIM_ROM_TABLE_SEC, gEngineStateVar_185, (u32)(((s32)anim_id & ~1) * 4), 0x10U);
    pair_idx = (s32)anim_id & 1;
    rom_offset = rom_offsets[pair_idx];
    data_size = rom_offsets[pair_idx + 1] - rom_offset;

    anim = mmAlloc2((s32)data_size, JFG_MM_COLOR_ANIM);
    if (anim == NULL) {
        return NULL;
    }

    jfgRomLoadSection(JFG_ANIM_ROM_DATA_SEC, anim, rom_offset, data_size);
    anim->ref_count = 1;
    anim_cache[free_slot].anim_id = (s32)anim_id;
    anim_cache[free_slot].anim = anim;
    return anim;
}

void modFreeAnim(BytePtr anim_raw) {
    OpaquePtr anim_opaque = anim_raw;
    JfgAnimFile *anim = anim_opaque;
    OpaquePtr cache_raw = gEngineStateVar_184;
    JfgAnimCacheEntry *anim_cache = cache_raw;
    s32 found_slot = -1;
    s32 slot_idx;

    if (anim == NULL) {
        return;
    }

    anim->ref_count -= 1;
    if (anim->ref_count > 0) {
        return;
    }

    for (slot_idx = 0; slot_idx < gEngineStateVar_188; slot_idx++) {
        if (anim_cache[slot_idx].anim == anim) {
            found_slot = slot_idx;
        }
    }

    if (found_slot != -1) {
        /* TODO: binary passes anim in $a0; game_api.h types mmFree(void). */
        mmFree();
        anim_cache[found_slot].anim_id = -1;
        anim_cache[found_slot].anim = jfgInvalidCachePtr();
    }
}

void modGenAnimMatrices(BytePtr inst_raw, OpaquePtr model_raw, OpaquePtr obj_raw, f32 squash_y, f32 trans_y) {
    OpaquePtr inst_opaque = inst_raw;
    Wave3aCamLvlJfgModelInstance *inst = inst_opaque;
    JfgModelDef *model = model_raw;
    JfgObject *obj = obj_raw;
    const JfgTransform *obj_transform = obj_raw;
    JfgObjectState *obj_state = obj->state_ptr;
    JfgObject *sub_obj = NULL;
    Mtx44 root_mtx;
    s32 used_actor_rot = 0;
    s32 slot_count = 1;
    s32 slot_idx;
    s32 attach_idx;
    s32 *tilt_list;
    OpaquePtr mtx_opaque;
    BytePtr mtx_list_raw;
    Mtx44 *bone_matrices;

    if (obj->obj_type == JFG_OBJ_TYPE_ACTOR) {
        sub_obj = obj_state->sub_obj;
        if (sub_obj != NULL) {
            JfgSubObjState *sub_state = sub_obj->state_ptr;
            JfgHeadRot *rot_list = sub_state->rot_list;

            if ((rot_list != NULL) && ((obj_state->flags & JFG_OBJ_STATE_ROT_FLAG) != 0)) {
                mathTranslateMtx(&root_mtx,
                                 jfgFloatToBits(obj->pos.x),
                                 jfgFloatToBits(obj->pos.y),
                                 jfgFloatToBits(obj->pos.z));
                matrixYawMtx(rot_list->rot_x, &root_mtx);
                matrixRollMtx(rot_list->rot_z, &root_mtx);
                matrixPitchMtx(rot_list->rot_y, &root_mtx);
                matrixYawMtx((s16)(obj->rot_x - rot_list->rot_x), &root_mtx);
                matrixScale(obj->scale, obj->scale, obj->scale, &root_mtx);
                used_actor_rot = 1;
            }
        }
    }

    if (used_actor_rot == 0) {
        if (obj->obj_type == JFG_OBJ_TYPE_DIRECT_MTX) {
            root_mtx = obj_state->ext.mtx_48;
        } else {
            matrixScaleRpyXyzBuild(obj_transform, &root_mtx);
            if (trans_y != 0.0f) {
                mathTransY(&root_mtx, trans_y);
            }
            if (squash_y != 1.0f) {
                mathSquashY(&root_mtx, squash_y);
            }
        }
    }

    inst->buf_idx ^= 1;
    mtx_opaque = inst->matrices[inst->buf_idx];
    mtx_list_raw = mtx_opaque;
    inst->active_vertices = inst->vertices_buf[inst->buf_idx];
    inst->anim_frame[0] = inst->anim_duration[0] * obj->vel_z;

    if (inst->blend_weight != 0) {
        slot_count = 2;
    }

    if (model->anim_on_demand != 0) {
        for (slot_idx = 0; slot_idx < slot_count; slot_idx++) {
            JfgAnimFile *cur_anim = inst->anim_slots[slot_idx];

            if ((cur_anim != NULL) && ((s32)inst->loaded_anim_ids[slot_idx] != (s32)inst->anim_id[slot_idx])) {
                OpaquePtr cur_anim_opaque = cur_anim;
                modFreeAnim(cur_anim_opaque);
                cur_anim = NULL;
                inst->anim_slots[slot_idx] = NULL;
            }

            if (cur_anim == NULL) {
                s16 global_anim_id = model->anim_ids[inst->anim_id[slot_idx]];
                s32 blend_div;

                cur_anim = level_helper_45(global_anim_id);
                inst->anim_slots[slot_idx] = cur_anim;
                inst->loaded_anim_ids[slot_idx] = (s16)inst->anim_id[slot_idx];
                inst->anim_headers[slot_idx] = &cur_anim->header;
                inst->anim_flags[slot_idx] = (s8)((u8)cur_anim->flags_01 & 0xF0U);
                inst->anim_duration[slot_idx] = (f32)inst->anim_headers[slot_idx]->frame_count;
                if (inst->anim_flags[slot_idx] == 0) {
                    inst->anim_duration[slot_idx] -= 1.0f;
                }

                blend_div = (s32)cur_anim->flags_01 & 0x0F;
                if (blend_div != 0) {
                    inst->blend_weight = JFG_BLEND_MAX_WEIGHT;
                    slot_count = 2;
                    inst->blend_step = (s16)(JFG_BLEND_MAX_WEIGHT / blend_div);
                }
            }
        }
    }

    for (slot_idx = 0; slot_idx < slot_count; slot_idx++) {
        s8 bone_count = model->bone_count;
        const s8 *src_map = &model->anim_bone_map[(s32)inst->anim_id[slot_idx] * (s32)bone_count];
        s32 bone_idx;
        JfgAnimFile *anim;
        OpaquePtr anim_opaque;
        BytePtr anim_bytes;
        f32 frame;
        s32 frame_idx;
        f32 trunc_frame;
        u8 frame_stride;

        for (bone_idx = 0; bone_idx < (s32)bone_count; bone_idx++) {
            model->bone_data[bone_idx].track_idx[slot_idx] = src_map[bone_idx];
        }

        if (model->anim_on_demand != 0) {
            anim = inst->anim_slots[slot_idx];
        } else {
            anim = model->anims[inst->anim_id[slot_idx]];
        }
        anim_opaque = anim;
        anim_bytes = anim_opaque;

        frame = inst->anim_frame[slot_idx];
        frame_idx = (s32)frame;
        frame_stride = inst->anim_headers[slot_idx]->frame_stride;
        trunc_frame = (f32)frame_idx;

        if (trunc_frame != frame) {
            inst->anim_frame_step[slot_idx] = (s16)frame_stride;
        } else {
            inst->anim_frame_step[slot_idx] = 0;
        }

        if ((inst->anim_flags[slot_idx] != 0) && (trunc_frame == (inst->anim_duration[slot_idx] - 1.0f))) {
            inst->anim_frame_step[slot_idx] = (s16)(-(s32)frame_stride * frame_idx);
        }

        inst->anim_frame_ptrs[slot_idx] = anim_bytes + anim->keyframe_data_offset + ((s32)frame_stride * frame_idx);
    }

    if (inst->blend_weight != 0) {
        if (obj->obj_type != JFG_SW_1) {
            if (gEngineStateVar_193 != 0) {
                inst->blend_weight = (s16)(inst->blend_weight - inst->blend_step);
            }
        } else {
            if (mainGetPauseMode() == 0) {
                inst->blend_weight = (s16)(inst->blend_weight - inst->blend_step);
            }
        }
        if (inst->blend_weight < 0) {
            inst->blend_weight = 0;
        }
    }

    switch ((s32)obj->obj_type) {
    case JFG_SW_1:
        tilt_list = jfgWordToS32Ptr(controlPlayerTiltList(obj_raw));
        break;
    case JFG_SW_51: {
        OpaquePtr tilt_raw = &obj_state->ext.anim_48.tilt_4E[0];
        tilt_list = tilt_raw;
        break;
    }
    case JFG_SW_147:
        tilt_list = &obj_state->state_04.tilt_04;
        break;
    case JFG_SW_2:
        tilt_list = jfgWordToS32Ptr(controlSidekickTiltList(obj_raw));
        break;
    case JFG_SW_24:
    case JFG_SW_108:
    case JFG_SW_92:
        tilt_list = jfgWordToS32Ptr(TrapDanglingJump(obj_raw, NULL, 0.0f));
        break;
    case JFG_SW_101:
    case JFG_SW_131:
    case JFG_SW_144:
        tilt_list = jfgWordToS32Ptr(TrapDanglingJump(NULL, NULL, 0.0f));
        break;
    case JFG_SW_130: {
        OpaquePtr tilt_raw = &obj_state->tilt_42[0];
        tilt_list = tilt_raw;
        break;
    }
    default:
        tilt_list = &gEngineDataVar_165;
        break;
    }

    jfgGenAnimData(&mtx_list_raw, &root_mtx, &inst->anim_ctx_20, model->bone_data, (s32)model->bone_count, tilt_list);

    bone_matrices = inst->matrices[inst->buf_idx];

    for (attach_idx = 0; attach_idx < (s32)model->attach_count_0; attach_idx++) {
        const JfgModelAttachShort *att = &model->attach_list_0[attach_idx];
        const JfgModelVtx *vtx = &model->vertices[att->vtx_idx];
        mathMtxXFMF(&bone_matrices[att->bone_idx],
                    (f32)vtx->x, (f32)vtx->y, (f32)vtx->z,
                    &inst->attach_pts_0[attach_idx].x,
                    &inst->attach_pts_0[attach_idx].y,
                    &inst->attach_pts_0[attach_idx].z);
    }

    for (attach_idx = 0; attach_idx < (s32)model->attach_count_1; attach_idx++) {
        const JfgModelAttachByte *att = &model->attach_list_1[attach_idx];
        const JfgModelVtx *vtx = &model->vertices[att->vtx_idx];
        mathMtxXFMF(&bone_matrices[att->bone_idx],
                    (f32)vtx->x, (f32)vtx->y, (f32)vtx->z,
                    &inst->attach_pts_1[attach_idx].x,
                    &inst->attach_pts_1[attach_idx].y,
                    &inst->attach_pts_1[attach_idx].z);
    }

    for (attach_idx = 0; attach_idx < (s32)model->attach_count_2; attach_idx++) {
        const JfgModelAttachByte *att = &model->attach_list_2[attach_idx];
        const JfgModelVtx *vtx = &model->vertices[att->vtx_idx];
        mathMtxXFMF(&bone_matrices[att->bone_idx],
                    (f32)vtx->x, (f32)vtx->y, (f32)vtx->z,
                    &inst->attach_pts_2[attach_idx].x,
                    &inst->attach_pts_2[attach_idx].y,
                    &inst->attach_pts_2[attach_idx].z);
    }

    if ((obj->obj_type == JFG_OBJ_TYPE_ACTOR) && (sub_obj != NULL)) {
        u8 step_bits = obj_state->state_04.bits.flags_06 & 3U;
        JfgAttachInfo *attach_info;

        obj_state->ext.anim_48.pos_74 = obj->pos;
        obj_state->ext.anim_48.pos_80 = obj->pos;
        if (step_bits < 2U) {
            obj_state->state_04.bits.flags_06 =
                (u8)(((step_bits + 1U) & 3U) | (obj_state->state_04.bits.flags_06 & 0xFCU));
        }

        attach_info = jfgWordToAttachInfo(TrapDanglingJump(obj_raw, NULL, 0.0f));
        if (attach_info != NULL) {
            Mtx44 *head_mtx = &bone_matrices[attach_info->head_bone_idx];
            Vec3f forward_pt;

            mathMtxXFMF(head_mtx,
                        (f32)attach_info->head_offset_x,
                        (f32)attach_info->head_offset_y,
                        (f32)attach_info->head_offset_z,
                        &obj_state->ext.anim_48.pos_68.x,
                        &obj_state->ext.anim_48.pos_68.y,
                        &obj_state->ext.anim_48.pos_68.z);
            mathMtxXFMF(head_mtx,
                        (f32)attach_info->head_offset_x,
                        (f32)attach_info->head_offset_y,
                        (f32)attach_info->head_offset_z - 64.0f,
                        &forward_pt.x,
                        &forward_pt.y,
                        &forward_pt.z);
            obj_state->ext.anim_48.yaw_9C = (s16)Arctanf(
                obj_state->ext.anim_48.pos_68.x - forward_pt.x,
                obj_state->ext.anim_48.pos_68.z - forward_pt.z);

            if (attach_info->left_bone_idx != 0U) {
                const Mtx44 *left_mtx = &bone_matrices[attach_info->left_bone_idx];
                obj_state->ext.anim_48.pos_74.x = left_mtx->m[3][0];
                obj_state->ext.anim_48.pos_74.y = left_mtx->m[3][1];
                obj_state->ext.anim_48.pos_74.z = left_mtx->m[3][2];
            }
            if (attach_info->right_bone_idx != 0U) {
                const Mtx44 *right_mtx = &bone_matrices[attach_info->right_bone_idx];
                obj_state->ext.anim_48.pos_80.x = right_mtx->m[3][0];
                obj_state->ext.anim_48.pos_80.y = right_mtx->m[3][1];
                obj_state->ext.anim_48.pos_80.z = right_mtx->m[3][2];
            }
        } else {
            obj_state->ext.anim_48.pos_68 = obj->pos;
            obj_state->ext.anim_48.yaw_9C = obj->rot_x;
        }
    }

    jfgCamConvertMatrixList(inst->matrices[inst->buf_idx], (s16)model->bone_count);
}
