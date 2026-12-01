/* Jet Force Gemini object spawning, sub-component initialization, and deferred deletion. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b04.h"

s32 objects_helper_5(OpaquePtr obj_raw, s32 trigger_buf_word) {
    JfgObjInstance *obj = obj_raw;
    JfgSpawnObjDef *def = obj->def_ptr;
    s32 count;
    s32 i;

    obj->trigger_buf_word = trigger_buf_word;
    count = def->trigger_count_22;

    if (count > 0) {
        JfgTriggerDesc *descs = def->trigger_descs_40;

        for (i = 0; i < count; i++) {
            s32 word0 = descs[i].word0;
            u32 tag = (u32)word0 & JFG_TRIGGER_TAG_MASK;
            s32 slot_word = obj->trigger_buf_word + (i * JFG_TRIGGER_SLOT_STRIDE);

            if (tag == JFG_TRIGGER_TAG_INIT) {
                partInitTrigger(slot_word);
            } else if (tag == JFG_TRIGGER_TAG_SP_POS) {
                partInitTriggerSPPos(
                    jfgOpaqueFromWord(slot_word),
                    (word0 >> 8) & 0xFF,
                    word0 & 0xFF
                );
            } else {
                s32 word1 = descs[i].word1;

                partInitTriggerPos(
                    jfgOpaqueFromWord(slot_word),
                    (word0 >> 24) & 0xFF,
                    (s16)((word0 >> 16) & 0xFF),
                    (s16)word0,
                    (s16)((word1 >> 16) & 0xFFFF),
                    (s16)(word1 & 0xFFFF)
                );
            }

            count = obj->def_ptr->trigger_count_22;
        }
    }

    return ((count * JFG_TRIGGER_SLOT_STRIDE) + 3) & ~3;
}

s32 objects_helper_6(OpaquePtr obj_raw, BytePtr mode_cfg_buf) {
    JfgObjInstance *obj = obj_raw;

    obj->mode_cfg_7C = mode_cfg_buf;
    *mode_cfg_buf = JFG_MODE_CFG_INIT_STATE;
    return JFG_MODE_CFG_BYTE_SIZE;
}

s32 objects_helper_7(OpaquePtr obj_raw, OpaquePtr shadow_raw) {
    JfgObjInstance *obj = obj_raw;
    JfgObjShadowState *shadow = shadow_raw;
    JfgSpawnObjDef *def = obj->def_ptr;
    u8 shadow_flags = def->shadow_flags_61;
    s32 alloc_size = JFG_SHADOW_BASE_SIZE;
    OpaquePtr tex;

    obj->shadow_state = shadow;
    shadow->height_00 = def->shadow_height_54;
    shadow->flags_0C = shadow_flags;
    shadow->mode_0D = def->shadow_param_62;
    shadow->active_0F = 0;
    shadow->state_08 = 0;
    shadow->param_0E = def->shadow_param_63;
    shadow->proj_buf_1C = NULL;
    shadow->param_0A = def->shadow_param_66;

    if (multiPlayerGame == 0) {
        if ((shadow_flags & JFG_SHADOW_FLAG_PROJ_LARGE) != 0U) {
            OpaquePtr aligned_buf = jfgAlignShadowProjBuf(shadow);

            shadow->proj_buf_1C = aligned_buf;
            alloc_size = jfgPtrByteDiff(aligned_buf, shadow) + JFG_SHADOW_PROJ_LARGE_EXTRA;
        } else if ((shadow_flags & JFG_SHADOW_FLAG_PROJ_SMALL) != 0U) {
            OpaquePtr aligned_buf = jfgAlignShadowProjBuf(shadow);

            shadow->proj_buf_1C = aligned_buf;
            alloc_size = jfgPtrByteDiff(aligned_buf, shadow) + JFG_SHADOW_PROJ_SMALL_EXTRA;
        }
    } else {
        shadow->flags_0C = JFG_SHADOW_MP_FLAGS;
        shadow->mode_0D = JFG_SHADOW_MP_MODE;
    }

    tex = texLoadTexture((s32)def->shadow_tex_id_64);
    shadow->tex_04 = tex;
    if (tex == NULL) {
        return 0;
    }

    gEngineStateVar_72 = jfgWordFromOpaque(tex);
    return (alloc_size & ~3) + 4;
}

s32 objects_helper_8(OpaquePtr obj_raw, OpaquePtr hit_raw, s32 obj_type) {
    JfgObjInstance *obj = obj_raw;
    JfgObjHitState *hit_state = hit_raw;
    s32 total_size = JFG_HIT_HEADER_SIZE;
    s32 i;

    obj->hit_state = hit_state;

    if (obj->def_ptr->is_sprite_1E == 0) {
        JfgModelInstSlice *model_inst = jfgModelInstFromOpaque(obj->model_insts[0]);
        JfgModelHeaderSlice *model = model_inst->model;
        s32 def_count = (s32)model->hit_subpart_count_2F;

        if (def_count > 0) {
            JfgHitSubpart *subparts = hit_state->inline_subparts_44;
            JfgModelHitDef *hit_defs = model->hit_defs_38;

            hit_state->subpart_count_32 = (s16)def_count;
            hit_state->subparts_40 = subparts;
            total_size = ((s32)hit_state->subpart_count_32 * JFG_HIT_SUBPART_STRIDE) + JFG_HIT_HEADER_SIZE;

            for (i = 0; i < (s32)hit_state->subpart_count_32; i++) {
                f32 scaled_radius = hit_defs[i].radius_08 * obj->scale;
                u8 flags;

                subparts[i].state_00 = 0;
                subparts[i].state_02 = 0;
                subparts[i].state_04 = 0;
                subparts[i].health_06 = hit_defs[i].health_00;
                subparts[i].node_idx_08 = hit_defs[i].node_idx_02;
                subparts[i].timer_0A = 0;
                subparts[i].part_idx_09 = hit_defs[i].part_idx_03;
                subparts[i].radius_24 = scaled_radius;
                subparts[i].radius_28 = scaled_radius;
                subparts[i].hit_flags_2E = (s8)hit_defs[i].flags_04;
                flags = subparts[i].runtime_flags_30 | JFG_HIT_SUBPART_FLAG_ACTIVE;
                subparts[i].damage_accum_2C = 0;
                subparts[i].runtime_flags_30 = flags & JFG_HIT_SUBPART_FLAG_CLEAR_MASK;
                subparts[i].armor_pct_2F = (s8)hit_defs[i].armor_06;
            }
        }
    }

    if (obj_type == JFG_OBJ_TYPE_HIT_E6) {
        JfgObjHitState *active_hit = obj->hit_state;
        JfgHitSubpart *extra_subparts = jfgHitSubpartsAfterHeader(hit_raw, total_size);

        active_hit->subpart_count_32 = JFG_HIT_E6_SUBPART_COUNT;
        total_size += JFG_HIT_E6_SUBPART_COUNT * JFG_HIT_SUBPART_STRIDE;
        active_hit->subparts_40 = extra_subparts;

        for (i = 0; i < (s32)active_hit->subpart_count_32; i++) {
            u8 flags = extra_subparts[i].runtime_flags_30 | JFG_HIT_SUBPART_FLAG_ACTIVE;

            extra_subparts[i].state_00 = 0;
            extra_subparts[i].state_02 = 0;
            extra_subparts[i].state_04 = 0;
            extra_subparts[i].health_06 = 0;
            extra_subparts[i].node_idx_08 = -1;
            extra_subparts[i].part_idx_09 = (u8)i;
            extra_subparts[i].timer_0A = 0;
            extra_subparts[i].radius_24 = JFG_HIT_E6_RADIUS;
            extra_subparts[i].radius_28 = JFG_HIT_E6_RADIUS;
            extra_subparts[i].hit_flags_2E = JFG_HIT_E6_PARAM_2E;
            extra_subparts[i].armor_pct_2F = 0;
            extra_subparts[i].damage_accum_2C = 0;
            extra_subparts[i].runtime_flags_30 = flags & JFG_HIT_SUBPART_FLAG_CLEAR_MASK;
        }
    }

    return total_size;
}

s32 objects_helper_9(OpaquePtr obj_raw, s32 anim_state_word) {
    JfgObjInstance *obj = obj_raw;

    obj->anim_state_word = anim_state_word;
    return JFG_ANIM_STATE_INIT_SIZE;
}

s32 objects_helper_10(OpaquePtr obj_raw, s32 param_word) {
    JfgObjInstance *obj = obj_raw;
    JfgObjAnimState *anim_state = jfgAnimStateFromWord(obj->anim_state_word);

    anim_state->extra_param_134 = param_word;
    return JFG_ANIM_STATE_PARAM_SIZE;
}

OpaquePtr objects_helper_11(s32 obj_type) {
    JfgSpawnObjDef *def;
    JfgObjInstance *staging_obj;
    OpaquePtr out_raw = NULL;
    s32 clear_words;
    s32 model_count;
    s32 is_sprite;
    s32 load_flags;
    s32 failed = 0;
    s32 i;

    if (obj_type >= MaxTypes) {
        obj_type = 0;
    }

    def = jfgDefFromS32Ptr(objGetObjdef((s16)obj_type));
    if (def == NULL) {
        return NULL;
    }

    clear_words = objTempBufSize >> 2;
    if (clear_words > 0) {
        memset(objTempBuf, 0, (size_t)clear_words * sizeof(s32));
    }

    staging_obj = jfgObjFromS32Ptr(objTempBuf);
    staging_obj->def_ptr = def;
    staging_obj->flags_06 = JFG_OBJ_FLAG_ACTIVE;
    staging_obj->obj_type_2C = (s16)obj_type;
    staging_obj->model_id = (s16)obj_type;
    staging_obj->scale = def->base_scale;
    staging_obj->flags_06 = (s16)((u16)staging_obj->flags_06 | (def->flags_14 & JFG_OBJ_FLAGS_DEF_MASK));

    model_count = staging_obj->def_ptr->model_count_1F;
    is_sprite = staging_obj->def_ptr->is_sprite_1E;
    load_flags = objects_helper_22((s32)def->load_class_1C) & JFG_OBJ_LOAD_FLAGS_MASK;
    staging_obj->model_insts = jfgObjInlineModelInstsPtr(staging_obj);

    for (i = 0; i < model_count; i++) {
        s32 asset_id = staging_obj->def_ptr->model_ids_30[i];
        OpaquePtr loaded_inst;

        if (is_sprite == 0) {
            loaded_inst = modLoadModel(asset_id, load_flags);
        } else {
            loaded_inst = texLoadSprite(asset_id, JFG_OBJ_SPRITE_LOAD_FLAGS);
        }

        staging_obj->model_insts[i] = loaded_inst;
        if (loaded_inst == NULL) {
            failed = 1;
        }
    }

    if (failed == 0) {
        s32 alloc_size = JFG_OBJ_HEADER_SIZE + (model_count * (s32)sizeof(OpaquePtr));

        if ((alloc_size & 0xF) != 0) {
            alloc_size = (alloc_size + 0xF) & ~0xF;
        }

        out_raw = mmAlloc2(alloc_size, JFG_OBJ_ALLOC_COLOR_TAG);
        if (out_raw != NULL) {
            JfgObjInstance *out_obj = out_raw;

            memcpy(out_raw, staging_obj, (size_t)alloc_size);
            out_obj->model_insts = jfgObjInlineModelInstsPtr(out_obj);
        } else {
            failed = 1;
        }
    }

    if (failed != 0) {
        jfgFreeTempModelArray(staging_obj, model_count, is_sprite);
        objFreeObjdef((s16)obj_type);
        out_raw = NULL;
    }

    return out_raw;
}

s32 objFreeObject(OpaquePtr obj_raw) {
    JfgObjInstance *obj = obj_raw;

    if (obj->queued_for_removal == 0) {
        OpaquePtr *delete_arr = jfgOpaqueArrayFromOpaque(deletelist);
        s32 *freed_ring = jfgFreedTagRing();
        u8 next_ring_idx;

        delete_arr[gEngineStateVar_91] = obj_raw;
        gEngineStateVar_91 += 1;
        obj->queued_for_removal = 1;

        jfgEnsureNotTargettedObj(obj_raw);

        next_ring_idx = (u8)(gEngineDataVar_46 + 1U);
        freed_ring[gEngineDataVar_46] = (s32)(((u32)(s32)obj->obj_type << 16) | (u32)(s32)obj->model_id);
        gEngineDataVar_46 = next_ring_idx & JFG_FREED_RING_MASK;
    }

    return 0;
}

static s32 objRemoveFromList(OpaquePtr *list, s32 *count_ptr, OpaquePtr target, s32 update_cursor) {
    s32 count = *count_ptr;
    s32 i;

    for (i = 0; i < count; i++) {
        if (list[i] == target) {
            s32 new_count = count - 1;
            s32 shift_idx;

            if ((update_cursor != 0) && (i < (s32)gEngineStateVar_78)) {
                gEngineStateVar_78 = (s16)(gEngineStateVar_78 - 1);
            }

            *count_ptr = new_count;
            for (shift_idx = i; shift_idx < new_count; shift_idx++) {
                list[shift_idx] = list[shift_idx + 1];
            }

            objects_helper_12(target, 0);
            return 1;
        }
    }

    return 0;
}

void objDoFrees(void) {
    OpaquePtr *delete_arr = jfgOpaqueArrayFromOpaque(deletelist);
    OpaquePtr *obj_list = jfgOpaqueArrayFromBytePtrs(ObjList);
    OpaquePtr *no_add_list = jfgOpaqueArrayFromOpaque(NoAddObjList);
    s32 i;

    gEngineStateVar_79 = 0;

    for (i = 0; i < gEngineStateVar_91; i++) {
        OpaquePtr target = delete_arr[i];

        if (objRemoveFromList(obj_list, &gEngineStateVar_73, target, 1) == 0) {
            (void)objRemoveFromList(no_add_list, &gEngineStateVar_75, target, 0);
        }
    }

    gEngineStateVar_91 = 0;
}
