/* Object instantiation: allocates, populates, relocates, and registers object instances. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b07.h"

s32 * objSetupObject(s16 * setup_raw, s32 flags) {
    OpaquePtr setup_opaque = setup_raw;
    JfgObjSetupDesc *setup = setup_opaque;
    s16 raw_type = setup->type_id;
    s16 def_id;
    s32 scratch_words;
    JfgTableObject *staging_obj;
    OpaquePtr def_raw;
    Wave4bObjectsJfgObjDef *def;
    s32 setup_flags;
    s32 model_flags;
    s32 asset_count;
    s32 asset_kind;
    s32 load_failed;
    BytePtr cursor;
    s32 has_runlink_init;
    s32 total_size;
    OpaquePtr obj_alloc;
    JfgTableObject *obj;
    s32 add_to_obj_list;
    s32 *recent_ring;
    u8 ring_idx;
    s32 i;

    if ((raw_type == JFG_OBJ_SKIP_TYPE_5) || (raw_type == JFG_OBJ_SKIP_TYPE_105)) {
        return NULL;
    }
    if ((raw_type == JFG_OBJ_SKIP_TYPE_96) || (raw_type == JFG_OBJ_SKIP_TYPE_97)) {
        return NULL;
    }

    gEngineDataVar_245 = JFG_OBJ_STAGE_SETUP;
    gEngineDataVar_246 = 0U;
    gEngineDataVar_247 = NULL;
    gEngineDataVar_248 = JFG_OBJ_STAGE_SETUP;

    if ((flags & 2) != 0) {
        def_id = raw_type;
    } else {
        const s16 *obj_index_table = jfgGetObjIndexTable();
        def_id = obj_index_table[raw_type];
    }

    if ((def_id < 0) || (def_id >= MaxTypes)) {
        gEngineDataVar_248 = JFG_OBJ_STAGE_BAD_TYPE;
        return NULL;
    }

    scratch_words = objTempBufSize >> 2;
    for (i = 0; i < scratch_words; i++) {
        objTempBuf[i] = 0;
    }

    staging_obj = jfgObjFromTempBuf();
    gEngineDataVar_246 = jfgActiveObjToken(staging_obj);
    staging_obj->flags_06 = JFG_OBJ_FLAG_INIT_ACTIVE;

    def_raw = objGetObjdef(def_id);
    def = def_raw;
    staging_obj->obj_def = def;
    if (def == NULL) {
        gEngineDataVar_248 = JFG_OBJ_STAGE_ALLOC_FAIL;
        return NULL;
    }

    gEngineDataVar_247 = def->info_04;
    staging_obj->flags_06 |= (s16)(def->flags_14 & JFG_OBJ_DEF_FLAG_COPY_MASK);
    staging_obj->pos.x = (f32)setup->pos_x;
    staging_obj->pos.y = (f32)setup->pos_y;
    staging_obj->pos.z = (f32)setup->pos_z;
    staging_obj->block_id = trackGetBlock(staging_obj->pos.x, staging_obj->pos.y, staging_obj->pos.z);

    def = staging_obj->obj_def;
    staging_obj->def_id = def_id;
    staging_obj->setup_ptr = setup;
    staging_obj->model_id = raw_type;
    staging_obj->scale = def->scale;
    staging_obj->alpha = 0xFFU;
    staging_obj->radius = (f32)def->radius_raw * staging_obj->scale;
    staging_obj->rgba_97 = 0xFFU;
    staging_obj->rgba_98 = 0xFFU;
    staging_obj->rgba_99 = 0xFFU;
    staging_obj->rgba_9A = 0xFFU;
    staging_obj->runtime_word_A4 = 0;
    staging_obj->runtime_word_A8 = 0;
    staging_obj->queued_for_removal = 0U;
    staging_obj->anim_flag_91 = def->anim_flag_A7;

    setup_flags = objects_helper_22((s32)def->control_type);
    model_flags = setup_flags & JFG_OBJ_MODEL_FLAGS_MASK;

    def = staging_obj->obj_def;
    def->instance_count += 1;

    def = staging_obj->obj_def;
    asset_count = (s32)def->asset_count;
    asset_kind = (s32)def->asset_kind;
    staging_obj->models = staging_obj->inline_models;
    load_failed = 0;

    switch (asset_kind) {
    case JFG_OBJ_ASSET_KIND_TEXTURE:
        for (i = 0; i < asset_count; i++) {
            staging_obj->models[i] = texLoadTexture(staging_obj->obj_def->model_ids[i]);
            if (staging_obj->models[i] == NULL) {
                load_failed = 1;
            }
        }
        break;
    case JFG_OBJ_ASSET_KIND_MODEL:
        if (def->no_model_flags != 0U) {
            modelSetModelFlags(0);
        }
        for (i = 0; i < asset_count; i++) {
            Wave4bObjectsJfgObjDef *cur_def = staging_obj->obj_def;
            s32 load_flags = (i == (s32)cur_def->alt_flag_idx)
                ? (model_flags & JFG_OBJ_MODEL_ALT_CLEAR_MASK)
                : model_flags;

            staging_obj->models[i] = modLoadModel(cur_def->model_ids[i], load_flags);
            if (staging_obj->models[i] == NULL) {
                load_failed = 1;
            }
        }
        modelSetModelFlags(JFG_OBJ_MODEL_FLAGS_DEFAULT);
        break;
    case JFG_OBJ_ASSET_KIND_SPRITE:
        for (i = 0; i < asset_count; i++) {
            staging_obj->models[i] = texLoadSprite(staging_obj->obj_def->model_ids[i], JFG_OBJ_SPRITE_LOAD_MODE);
            if (staging_obj->models[i] == NULL) {
                load_failed = 1;
            }
        }
        break;
    default:
        staging_obj->models = NULL;
        break;
    }

    if (load_failed != 0) {
        objects_helper_3(jfgObjAsS32Handle(staging_obj), asset_count, asset_kind);
        objFreeObjdef(def_id);
        gEngineDataVar_248 = JFG_OBJ_STAGE_ALLOC_FAIL;
        return NULL;
    }

    cursor = jfgObjModelsEndCursor(staging_obj, (s32)staging_obj->obj_def->asset_count);
    cursor += jfgCallObjectsHelper21(staging_obj, cursor);

    gEngineStateVar_72 = 0;
    if ((setup_flags & JFG_OBJ_SETUP_FLAG_LIGHTING) != 0) {
        Wave4bObjectsJfgObjLightState *light_state;

        cursor += lightInitObjectLighting(staging_obj, cursor);
        light_state = staging_obj->light_state;
        light_state->cur_param_0C = light_state->init_param_25;
        light_state->cur_param_0D = light_state->init_param_27;
    }

    has_runlink_init = setup_flags & JFG_OBJ_SETUP_FLAG_RUNLINK;
    if ((has_runlink_init != 0) && (staging_obj->obj_def->runlink_flag_61 != 0U)) {
        s32 used = objects_helper_7(staging_obj, cursor);

        cursor += used;
        if (used == 0) {
            objects_helper_3(jfgObjAsS32Handle(staging_obj), asset_count, asset_kind);
            objFreeObjdef(def_id);
            gEngineDataVar_248 = JFG_OBJ_STAGE_ALLOC_FAIL;
            return NULL;
        }
    }

    if (((setup_flags & JFG_OBJ_SETUP_FLAG_WAKE) != 0) && (staging_obj->obj_def->wake_mode != -1)) {
        s32 used = jfgCallWakeSetupRipple(staging_obj, cursor);

        cursor += used;
        if (used == 0) {
            if (gEngineStateVar_72 != 0) {
                texFreeTexture(jfgAddrTokenToOpaque(gEngineStateVar_72));
            }
            objects_helper_3(jfgObjAsS32Handle(staging_obj), asset_count, asset_kind);
            objFreeObjdef(def_id);
            gEngineDataVar_248 = JFG_OBJ_STAGE_ALLOC_FAIL;
            return NULL;
        }
    }

    if ((setup_flags & JFG_OBJ_SETUP_FLAG_HELPER8) != 0) {
        cursor += objects_helper_8(staging_obj, cursor, (s32)setup->type_id);
    }
    if ((setup_flags & JFG_OBJ_SETUP_FLAG_HELPER9) != 0) {
        cursor += jfgCallObjectsHelper9(staging_obj, cursor);
    }
    if ((setup_flags & JFG_OBJ_SETUP_FLAG_HELPER10) != 0) {
        cursor += jfgCallObjectsHelper10(staging_obj, cursor);
    }

    def = staging_obj->obj_def;
    if ((def->sub_obj_count > 0) && (def->sub_obj_count < JFG_OBJDEF_MAX_SUB_OBJECTS)) {
        cursor = jfgAdvanceSubObjCursor(staging_obj, cursor);
        def = staging_obj->obj_def;
    }
    if ((def->sprite_count > 0) && (def->sprite_count < JFG_OBJDEF_MAX_SPRITES)) {
        cursor = jfgAdvanceSpriteCursor(staging_obj, cursor);
        def = staging_obj->obj_def;
    }

    if (def->control_type == JFG_OBJ_TYPE_EXPLOSION) {
        cursor += jfgCallExplosionSetupTriggers(staging_obj, cursor, setup);
    } else if (def->child_spawn_count > 0) {
        cursor += jfgCallObjectsHelper5(staging_obj, cursor);
    }

    def = staging_obj->obj_def;
    if (def->light_count > 0) {
        staging_obj->lights = cursor;
        cursor += (s32)def->light_count * 4;
    }
    if (def->flare_count > 0U) {
        staging_obj->flares = cursor;
        cursor += (s32)def->flare_count * 4;
    }
    if (def->extra_D0 != NULL) {
        cursor += objects_helper_6(staging_obj, cursor);
    }

    total_size = jfgCursorDiffBytes(cursor, staging_obj);
    if (staging_obj->anim_flag_91 != 0U) {
        cursor = jfgAdvanceAnimEventsCursor(staging_obj, cursor);
        total_size = jfgCursorDiffBytes(cursor, staging_obj);
    }
    if ((total_size & 0xF) != 0) {
        total_size = (total_size & ~0xF) + 0x10;
    }

    obj_alloc = jfgAllocObjRegion(total_size);
    if ((obj_alloc == NULL) && (gEngineDataVar_39 != 0)) {
        obj_alloc = mmAlloc(total_size, JFG_OBJ_ALLOC_FALLBACK_TAG);
    }
    if (obj_alloc == NULL) {
        if (gEngineStateVar_72 != 0) {
            texFreeTexture(jfgAddrTokenToOpaque(gEngineStateVar_72));
        }
        objects_helper_3(jfgObjAsS32Handle(staging_obj), asset_count, asset_kind);
        objFreeObjdef(def_id);
        gEngineDataVar_248 = JFG_OBJ_STAGE_ALLOC_FAIL;
        return NULL;
    }

    obj = obj_alloc;
    if (total_size > 0) {
        memcpy(obj, staging_obj, (size_t)total_size);
    }

    if (obj->extra_58 != NULL) {
        obj->extra_58 = jfgRelocTempPtr(obj, staging_obj, obj->extra_58);
    }
    if (obj->runlink_state_50 != NULL) {
        obj->runlink_state_50 = jfgRelocTempPtr(obj, staging_obj, obj->runlink_state_50);
        if (obj->runlink_state_50->init_callback_1C != NULL) {
            obj->runlink_state_50->init_callback_1C = jfgRelocTempPtr(obj, staging_obj, obj->runlink_state_50->init_callback_1C);
        }
    }
    if (obj->light_state != NULL) {
        obj->light_state = jfgRelocTempPtr(obj, staging_obj, obj->light_state);
    }
    if (obj->state_ptr != NULL) {
        obj->state_ptr = jfgRelocTempPtr(obj, staging_obj, obj->state_ptr);
    }
    if (obj->physics_4C != NULL) {
        obj->physics_4C = jfgRelocTempPtr(obj, staging_obj, obj->physics_4C);
        if (obj->physics_4C->sub_data_40 != NULL) {
            obj->physics_4C->sub_data_40 = jfgRelocTempPtr(obj, staging_obj, obj->physics_4C->sub_data_40);
        }
    }
    if (obj->subpart_5C != NULL) {
        obj->subpart_5C = jfgRelocTempPtr(obj, staging_obj, obj->subpart_5C);
        if (obj->subpart_5C->sub_data_134 != NULL) {
            obj->subpart_5C->sub_data_134 = jfgRelocTempPtr(obj, staging_obj, obj->subpart_5C->sub_data_134);
        }
    }
    if (obj->sub_obj_group != NULL) {
        obj->sub_obj_group = jfgRelocTempPtr(obj, staging_obj, obj->sub_obj_group);
    }
    if (obj->sprites != NULL) {
        obj->sprites = jfgRelocTempPtr(obj, staging_obj, obj->sprites);
    }
    if (obj->anim_events_80 != NULL) {
        obj->anim_events_80 = jfgRelocTempPtr(obj, staging_obj, obj->anim_events_80);
    }
    if (obj->extra_70 != NULL) {
        obj->extra_70 = jfgRelocTempPtr(obj, staging_obj, obj->extra_70);
    }

    def = obj->obj_def;
    if (def->light_count > 0) {
        obj->lights = jfgRelocTempPtr(obj, staging_obj, obj->lights);
    }
    if (def->flare_count > 0U) {
        obj->flares = jfgRelocTempPtr(obj, staging_obj, obj->flares);
    }
    if (def->extra_D0 != NULL) {
        obj->extra_def_7C = jfgRelocTempPtr(obj, staging_obj, obj->extra_def_7C);
    }
    obj->models = obj->inline_models;

    add_to_obj_list = flags & 1;
    if (add_to_obj_list != 0) {
        ObjList[gEngineStateVar_73] = jfgObjAsByteHandle(obj);
        gEngineStateVar_73 += 1;
    } else {
        JfgTableObject **noadd_list = jfgGetNoAddObjList();

        noadd_list[gEngineStateVar_75] = obj;
        gEngineStateVar_75 += 1;
    }

    if (obj->physics_4C != NULL) {
        def = obj->obj_def;
        hitInitObjectHit(
            jfgObjAsF32Handle(obj),
            JFG_OBJ_HIT_DEFAULT_HEALTH,
            (s8)def->hit_shape,
            (s8)def->hit_group,
            def->hit_rx,
            def->hit_ry,
            def->hit_rz,
            def->hit_f1,
            def->hit_f2,
            def->hit_f3,
            def->hit_f4,
            1U
        );
    }

    if (obj->obj_def->light_count > 0) {
        lightSetupLightSources(obj);
    }
    if (obj->obj_def->flare_count > 0U) {
        lightSetupFlareSources(obj);
    }

    objSetup(jfgObjAsS32Handle(obj));

    if (obj->subpart_5C != NULL) {
        TrapDanglingJump(obj, jfgSubpartTrapFlags(model_flags), 0.0f);
    }

    if (objects_helper_4(jfgObjAsS32Handle(obj)) != 0) {
        if (gEngineStateVar_72 != 0) {
            texFreeTexture(jfgAddrTokenToOpaque(gEngineStateVar_72));
        }
        objects_helper_3(jfgObjAsS32Handle(obj), asset_count, asset_kind);
        objFreeObjdef(def_id);
        /* TODO: binary passes obj in $a0; game_api.h types mmFree(void). */
        mmFree();
        if (add_to_obj_list != 0) {
            gEngineStateVar_73 -= 1;
        } else {
            gEngineStateVar_75 -= 1;
        }
        gEngineDataVar_248 = JFG_OBJ_STAGE_ALLOC_FAIL;
        return NULL;
    }

    if ((has_runlink_init != 0) && (obj->obj_def->runlink_flag_61 != 0U)) {
        JfgObjField50 *state_50 = obj->runlink_state_50;

        if (state_50->init_callback_1C != NULL) {
            u8 flags_0C = state_50->flags_0C;

            if ((flags_0C & JFG_OBJ_RUNLINK_FLAG_8) != 0U) {
                TrapDanglingJump(obj, NULL, 0.0f);
            } else if ((flags_0C & JFG_OBJ_RUNLINK_FLAG_16) != 0U) {
                TrapDanglingJump(obj, NULL, 0.0f);
            }
        }
    }

    recent_ring = jfgGetRecentObjHistory();
    ring_idx = gEngineDataVar_44;
    recent_ring[ring_idx] = ((s32)obj->obj_type << 16) | (s32)obj->model_id;
    gEngineDataVar_44 = (u8)((ring_idx + 1U) & JFG_OBJ_RECENT_RING_MASK);
    gEngineDataVar_248 = JFG_OBJ_STAGE_COMPLETE;
    return jfgObjAsS32Handle(obj);
}
