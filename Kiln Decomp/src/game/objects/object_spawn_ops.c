/* Jet Force Gemini objects module (object_spawn_ops): implements object teardown and resource cleanup in objects_helper_12. */

#include <stddef.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b06.h"

static void objStopSoundIfPresent(OpaquePtr handle) {
    if (handle != NULL) {
        jfgB06StopSound(handle);
    }
}

static void objStopSoundXYZIfPresent(OpaquePtr handle) {
    if (handle != NULL) {
        jfgB06StopSoundXYZ(handle);
    }
}

static void objFreeObjectIfPresent(OpaquePtr target_obj) {
    if (target_obj != NULL) {
        objFreeObject(target_obj);
    }
}

static void objKillLightIfPresent(OpaquePtr light) {
    if (light != NULL) {
        killLight(light);
    }
}

static void objDeleteTrackLightIfPresent(OpaquePtr track_light) {
    if (track_light != NULL) {
        trackLightDelete(track_light);
    }
}

static void objDeleteCamlightIfPresent(s32 *camlight) {
    if (camlight != NULL) {
        camlightDelete(camlight);
    }
}

static void objMmFreeIfPresent(OpaquePtr ptr) {
    if (ptr != NULL) {
        jfgB06MmFree(ptr);
    }
}

static void objFreeSubObjectList(JfgB06Object *obj) {
    s32 sub_idx;

    if (obj->sub_obj_list_60 == NULL) {
        return;
    }

    for (sub_idx = 0; sub_idx < obj->sub_obj_list_60->count; sub_idx++) {
        JfgB06Object *sub_obj = obj->sub_obj_list_60->items[sub_idx];
        JfgB06ObjDefHeader *sub_def = sub_obj->def_header;
        s8 asset_type = sub_def->asset_type_1E;
        s8 asset_count = sub_def->asset_count_1F;
        s32 asset_idx;

        if (asset_type == JFG_B06_ASSET_TYPE_MODEL) {
            for (asset_idx = 0; asset_idx < (s32)asset_count; asset_idx++) {
                modFreeModel(sub_obj->assets_6C[asset_idx]);
            }
        } else {
            for (asset_idx = 0; asset_idx < (s32)asset_count; asset_idx++) {
                texFreeSprite(sub_obj->assets_6C[asset_idx]);
            }
        }

        objFreeObjdef(sub_obj->def_index_2C);
        jfgB06MmFree(sub_obj);
    }
}

static void objFreeCommonAttachments(JfgB06Object *obj) {
    s32 idx;

    if (obj->sprite_list_64 != NULL) {
        for (idx = 0; idx < (s32)obj->sprite_count_90; idx++) {
            texFreeSprite(obj->sprite_list_64[idx].sprite_00);
        }
    }

    partObjFreeTriggers(obj);

    if (obj->lights_74 != NULL) {
        for (idx = 0; idx < (s32)obj->def_header->light_count_25; idx++) {
            killLight(obj->lights_74[idx]);
        }
    }

    if (obj->camlights_78 != NULL) {
        for (idx = 0; idx < (s32)obj->def_header->camlight_count_26; idx++) {
            camlightDelete(obj->camlights_78[idx]);
        }
    }

    if ((obj->def_header->flags_14 & JFG_B06_DEF_FLAG_PLAYER_AIM) != 0U) {
        jfgB06ControlPlayerStopAimAndLook(obj);
    }
}

static void objClearPlayerAndPartnerRefs(JfgB06Object *obj) {
    s32 count = gEngineStateVar_73;
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        JfgB06Object *other = jfgB06GetObjListEntry(idx);

        if (other->obj_type == JFG_B06_OBJ_TYPE_22) {
            JfgB06Type22State *type22_state = other->state_ptr;
            if (type22_state->target_100 == obj) {
                type22_state->target_100 = NULL;
                type22_state->active_flag_FD = 1;
            }
        } else if (other->obj_type == JFG_B06_OBJ_TYPE_20) {
            JfgB06Type20State *type20_state = other->state_ptr;
            if (type20_state->target_08 == obj) {
                type20_state->target_08 = NULL;
            }
        }
    }
}

static void objClearType20TargetSlot(JfgB06Object *obj, s32 slot_kind) {
    s32 count = gEngineStateVar_73;
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        JfgB06Object *other = jfgB06GetObjListEntry(idx);

        if (other->obj_type == JFG_B06_OBJ_TYPE_20) {
            JfgB06Type20State *type20_state = other->state_ptr;
            if ((slot_kind == 1) && (type20_state->target_0C == obj)) {
                type20_state->target_0C = NULL;
            } else if ((slot_kind == 2) && (type20_state->target_10 == obj)) {
                type20_state->target_10 = NULL;
            }
        }
    }
}

static void objCleanupType23(JfgB06Object *obj) {
    JfgB06Type23State *state = obj->state_ptr;
    JfgB06Object *chain_node = state->chain_head_58;
    u8 remaining = state->chain_count_00;

    if ((chain_node != NULL) && (remaining > 0U)) {
        while ((remaining > 0U) && (chain_node != NULL)) {
            JfgB06ChainNodeState *node_state = chain_node->state_ptr;
            JfgB06Object *next_node = node_state->next_28;

            objFreeObject(chain_node);
            chain_node = next_node;
            remaining--;
        }
    }

    objStopSoundXYZIfPresent(state->snd_84);
}

static void objCleanupType24(JfgB06Object *obj) {
    JfgB06Type24State *state = obj->state_ptr;
    JfgB06Object *parent_obj;
    s32 count;
    s32 idx;

    objFreeObjectIfPresent(state->obj_B4);
    TrapDanglingJump(obj, NULL, 0.0f);
    objStopSoundXYZIfPresent(state->snd_B8);
    objStopSoundXYZIfPresent(state->snd_BC);

    if (state->track_light_C0 != NULL) {
        trackLightDelete(state->track_light_C0);
        state->track_light_C0 = NULL;
    }

    if (state->light_C4 != NULL) {
        killLight(state->light_C4);
        state->light_C4 = NULL;
    }

    objMmFreeIfPresent(state->mem_B0);

    parent_obj = state->parent_24;
    if (parent_obj != NULL) {
        JfgB06Type24ParentState *parent_state = parent_obj->state_ptr;
        if (parent_state->mode_2C == JFG_B06_PARENT_MODE_70) {
            objFreeObjectIfPresent(state->obj_A8);
        }
    }

    count = gEngineStateVar_73;
    for (idx = 0; idx < count; idx++) {
        JfgB06Object *other = jfgB06GetObjListEntry(idx);
        if ((other->model_id == JFG_B06_MODEL_ID_CLEAR_OWNER) && (obj->owner_8C == obj)) {
            obj->owner_8C = NULL;
        }
    }
}

static void objCleanupByTypePrimary(JfgB06Object *obj) {
    s16 obj_type = obj->obj_type;
    s32 idx;

    if ((u32)((s32)obj_type - 1) >= 0xA9U) {
        return;
    }

    switch (obj_type) {
        case JFG_B06_OBJ_PLAYER:
        case JFG_B06_OBJ_TYPE_50:
            objClearPlayerAndPartnerRefs(obj);
            break;

        case JFG_B06_OBJ_TYPE_12:
            objDeleteCamlightIfPresent(obj->extra_88);
            break;

        case JFG_B06_OBJ_TYPE_16:
            objMmFreeIfPresent(obj->state_ptr);
            break;

        case JFG_B06_OBJ_TYPE_17:
            jfgB06StaticcamDelete(obj);
            break;

        case JFG_B06_OBJ_TYPE_18: {
            JfgB06Type18State *state = obj->state_ptr;
            jfgB06CallDanglingJumpU8(state->jump_index_00);
            break;
        }

        case JFG_B06_OBJ_TYPE_19:
            jfgB06CameraDeleteOverrideObject(obj);
            break;

        case JFG_B06_OBJ_TYPE_23:
            objCleanupType23(obj);
            break;

        case JFG_B06_OBJ_TYPE_24:
            objCleanupType24(obj);
            break;

        case JFG_B06_OBJ_TYPE_30:
            killLight(obj->state_ptr);
            break;

        case JFG_B06_OBJ_TYPE_36:
        case JFG_B06_OBJ_TYPE_95:
        case JFG_B06_OBJ_TYPE_108:
        case JFG_B06_OBJ_TYPE_133:
        case JFG_B06_OBJ_TYPE_150:
        case JFG_B06_OBJ_TYPE_169:
            TrapDanglingJump(obj, NULL, 0.0f);
            break;

        case JFG_B06_OBJ_TYPE_40: {
            JfgB06Type40State *state = obj->state_ptr;
            if (state->tex_190 != NULL) {
                texFreeTexture(state->tex_190);
            }
            break;
        }

        case JFG_B06_OBJ_TYPE_41: {
            JfgB06Type41State *state = obj->state_ptr;
            if (state->tex_6E8 != NULL) {
                texFreeTexture(state->tex_6E8);
            }
            break;
        }

        case JFG_B06_OBJ_TYPE_51:
            objects_helper_13(obj);
            break;

        case JFG_B06_OBJ_TYPE_56: {
            JfgB06GenericState *state = obj->state_ptr;
            objKillLightIfPresent(state->slot_00);
            objDeleteCamlightIfPresent(state->slot_04);
            break;
        }

        case JFG_B06_OBJ_TYPE_64:
            severedLimbDestroy(obj);
            break;

        case JFG_B06_OBJ_TYPE_65:
            jfgB06KillGlowingLight(obj->state_ptr);
            break;

        case JFG_B06_OBJ_TYPE_69: {
            JfgB06GenericState *state = obj->state_ptr;
            objFreeObjectIfPresent(state->slot_00);
            break;
        }

        case JFG_B06_OBJ_TYPE_76: {
            JfgB06GenericState *state = obj->state_ptr;
            objFreeObjectIfPresent(state->slot_14);
            break;
        }

        case JFG_B06_OBJ_TYPE_77:
            objClearType20TargetSlot(obj, 1);
            break;

        case JFG_B06_OBJ_TYPE_78: {
            JfgB06GenericState *state = obj->state_ptr;
            objMmFreeIfPresent(state->slot_14);
            break;
        }

        case JFG_B06_OBJ_TYPE_82: {
            JfgB06Type82State *state = obj->state_ptr;
            for (idx = 0; idx < JFG_B06_TYPE82_LIGHT_COUNT; idx++) {
                killLight(state->lights_4F8[idx]);
            }
            objStopSoundXYZIfPresent(state->snd_504);
            break;
        }

        case JFG_B06_OBJ_TYPE_83: {
            JfgB06GenericState *state = obj->state_ptr;
            objKillLightIfPresent(state->slot_08);
            break;
        }

        case JFG_B06_OBJ_TYPE_88: {
            JfgB06Type88State *state = obj->state_ptr;
            for (idx = 0; idx < JFG_B06_TYPE88_LIGHT_COUNT; idx++) {
                killLight(state->lights_F30[idx]);
            }
            objStopSoundIfPresent(state->snd_FC4);
            break;
        }

        case JFG_B06_OBJ_TYPE_89: {
            JfgB06GenericState *state = obj->state_ptr;
            objKillLightIfPresent(state->slot_08);
            objDeleteTrackLightIfPresent(state->slot_04);
            break;
        }

        case JFG_B06_OBJ_TYPE_98:
            objFreeObjectIfPresent(obj->extra_88);
            break;

        case JFG_B06_OBJ_TYPE_99: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_00);
            break;
        }

        case JFG_B06_OBJ_TYPE_100:
            joyEnable(0);
            break;

        case JFG_B06_OBJ_TYPE_114: {
            JfgB06GenericState *state = obj->state_ptr;
            objMmFreeIfPresent(state->slot_00);
            objMmFreeIfPresent(state->slot_04);
            break;
        }

        case JFG_B06_OBJ_TYPE_127: {
            JfgB06GenericState *state = obj->state_ptr;
            objMmFreeIfPresent(state->slot_04);
            break;
        }

        case JFG_B06_OBJ_TYPE_128:
            trackFadeEnd = JFG_B06_TRACK_FADE_END_RESET;
            trackFade = trackFadeEnd;
            trackFadeCount = 0;
            break;

        case JFG_B06_OBJ_TYPE_132: {
            JfgB06GenericState *state = obj->state_ptr;
            objKillLightIfPresent(state->slot_20);
            objDeleteTrackLightIfPresent(state->slot_2C);
            break;
        }

        case JFG_B06_OBJ_TYPE_136: {
            JfgB06GenericState *state = obj->state_ptr;
            objFreeObjectIfPresent(state->slot_10);
            break;
        }

        case JFG_B06_OBJ_TYPE_155:
            objClearType20TargetSlot(obj, 2);
            break;

        case JFG_B06_OBJ_TYPE_157: {
            JfgB06Type157State *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->snd_90);
            break;
        }

        case JFG_B06_OBJ_TYPE_166:
        case JFG_B06_OBJ_TYPE_167:
            jfgB06DeleteMine(obj);
            objClearType20TargetSlot(obj, 2);
            break;

        default:
            break;
    }
}

static void objCleanupByTypeSecondary(JfgB06Object *obj) {
    s16 obj_type = obj->obj_type;

    if (obj_type < 8) {
        if (obj_type == JFG_B06_OBJ_TYPE_2) {
            JfgB06Type2State *state = obj->state_ptr;
            objStopSoundIfPresent(state->snd_78);
            objStopSoundIfPresent(state->snd_74);
            objStopSoundIfPresent(state->snd_7C);
            objStopSoundIfPresent(state->snd_80);
        } else if (obj_type == JFG_B06_OBJ_TYPE_7) {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_08);
            objStopSoundXYZIfPresent(state->slot_0C);
        }
        return;
    }

    if ((u32)((s32)obj_type - JFG_B06_OBJ_TYPE_46) >= 0x66U) {
        return;
    }

    switch (obj_type) {
        case JFG_B06_OBJ_TYPE_46:
        case JFG_B06_OBJ_TYPE_47:
        case JFG_B06_OBJ_TYPE_48:
        case JFG_B06_OBJ_TYPE_49:
        case JFG_B06_OBJ_TYPE_50:
        case JFG_B06_OBJ_TYPE_51:
        case JFG_B06_OBJ_TYPE_147:
            objStopSoundXYZIfPresent(obj->extra_88);
            break;

        case JFG_B06_OBJ_TYPE_55: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_04);
            break;
        }

        case JFG_B06_OBJ_TYPE_70:
        case JFG_B06_OBJ_TYPE_72:
        case JFG_B06_OBJ_TYPE_92:
        case JFG_B06_OBJ_TYPE_93:
            TrapDanglingJump(obj, NULL, 0.0f);
            break;

        case JFG_B06_OBJ_TYPE_90: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_2C);
            break;
        }

        case JFG_B06_OBJ_TYPE_105: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_0C);
            break;
        }

        case JFG_B06_OBJ_TYPE_124: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_10);
            break;
        }

        case JFG_B06_OBJ_TYPE_125: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundIfPresent(state->slot_1C);
            break;
        }

        case JFG_B06_OBJ_TYPE_139: {
            JfgB06GenericState *state = obj->state_ptr;
            objStopSoundXYZIfPresent(state->slot_00);
            break;
        }

        default:
            break;
    }
}

static void objCleanupPlayerState(JfgB06Object *obj) {
    JfgB06PlayerState *state = obj->state_ptr;
    s32 idx;

    objStopSoundIfPresent(state->snd_C4);
    objStopSoundIfPresent(state->snd_D0);
    objStopSoundIfPresent(state->snd_C8);
    objStopSoundIfPresent(state->snd_CC);
    objStopSoundIfPresent(state->snd_D4);
    objStopSoundIfPresent(state->snd_D8);

    objStopSoundXYZIfPresent(state->snd_BC);
    objStopSoundXYZIfPresent(state->snd_F0);
    objStopSoundXYZIfPresent(state->snd_E8);
    objStopSoundXYZIfPresent(state->snd_EC);

    objStopSoundIfPresent(state->snd_C0);
    objStopSoundIfPresent(state->snd_5D4);
    objStopSoundIfPresent(state->snd_5D0);
    objStopSoundIfPresent(state->snd_5D8);
    objStopSoundIfPresent(state->snd_5DC);

    objStopSoundXYZIfPresent(state->snd_5E0);
    objStopSoundXYZIfPresent(state->snd_5E4);
    objStopSoundXYZIfPresent(state->snd_5E8);

    if (state->jetpack_550 != NULL) {
        TrapDanglingJump(state->jetpack_550, NULL, 0.0f);
    }

    objDeleteCamlightIfPresent(state->camlight_554);
    objKillLightIfPresent(state->light_558);
    objFreeObjectIfPresent(state->obj_55C);
    objFreeObjectIfPresent(state->obj_560);
    objFreeObjectIfPresent(state->obj_5BC);

    for (idx = 0; idx < JFG_B06_PLAYER_CONE_COUNT; idx++) {
        if (state->cones_598[idx] != NULL) {
            fxFreeCone(state->cones_598[idx]);
        }
    }

    for (idx = 0; idx < gEngineStateVar_73; idx++) {
        JfgB06Object *other = jfgB06GetObjListEntry(idx);
        if (other->obj_type == JFG_B06_OBJ_TYPE_2) {
            JfgB06Type2State *type2_state = other->state_ptr;
            if (type2_state->owner_24 == obj) {
                type2_state->owner_24 = NULL;
            }
        }
    }
}

static void objFreeShadowAndAssets(JfgB06Object *obj) {
    JfgB06ObjDefHeader *def;
    s8 asset_type;
    s8 asset_count;
    s32 idx;

    if (obj->shadow_50 != NULL) {
        if (obj->shadow_50->callback_1C != NULL) {
            u8 shadow_flags = obj->def_header->shadow_flags_61;
            if (((shadow_flags & JFG_B06_SHADOW_FLAG_CB_8) != 0U) ||
                ((shadow_flags & JFG_B06_SHADOW_FLAG_CB_10) != 0U)) {
                TrapDanglingJump(obj->shadow_50->callback_1C, NULL, 0.0f);
            }
        }

        if (obj->shadow_50->texture_04 != NULL) {
            texFreeTexture(obj->shadow_50->texture_04);
        }
    }

    if (obj->ripple_58 != NULL) {
        wakeFreeRipple(obj->ripple_58);
    }

    if (obj->aux_7C != NULL) {
        objStopSoundXYZIfPresent(obj->aux_7C->snd_18);
    }

    if (obj->has_circular_particles_A2 != 0U) {
        partNullifyCircularParticleParents(obj);
    }

    def = obj->def_header;
    asset_type = def->asset_type_1E;
    asset_count = def->asset_count_1F;

    if (asset_type == JFG_B06_ASSET_TYPE_MODEL) {
        for (idx = 0; idx < (s32)asset_count; idx++) {
            if (obj->assets_6C[idx] != NULL) {
                modFreeModel(obj->assets_6C[idx]);
            }
        }
    } else if (asset_type == JFG_B06_ASSET_TYPE_TEXTURE) {
        for (idx = 0; idx < (s32)asset_count; idx++) {
            texFreeTexture(obj->assets_6C[idx]);
        }
    } else {
        for (idx = 0; idx < (s32)asset_count; idx++) {
            texFreeSprite(obj->assets_6C[idx]);
        }
    }

    objFreeObjdef(obj->def_index_2C);
    jfgB06MmFree(obj);
}

void objects_helper_12(OpaquePtr obj_raw, s32 unused_flags) {
    JfgB06Object *obj = obj_raw;
    JfgB06Object *targeter;
    s32 *free_history;
    u8 history_idx;

    (void)unused_flags;

    gEngineDataVar_245 = JFG_B06_FREE_STATE_BEGIN;
    gEngineDataVar_248 = JFG_B06_FREE_STATE_BUSY;
    jfgB06SetFreedObjectRecord(obj);
    gEngineDataVar_247 = obj->def_header->info_04;

    history_idx = gEngineDataVar_45;
    free_history = jfgB06GetFreeHistoryRing();
    free_history[history_idx] = (s32)(((u32)(u16)obj->obj_type << 16) | (u32)(s32)obj->model_id);
    gEngineDataVar_45 = (u8)((history_idx + 1U) & JFG_B06_FREE_HISTORY_MASK);

    targeter = jfgB06GetStateVar93Obj();
    if (targeter != NULL) {
        JfgB06TargeterState *targeter_state = targeter->state_ptr;
        if ((targeter_state != NULL) && (targeter_state->tracked_obj_50 == obj)) {
            targeter_state->tracked_obj_50 = NULL;
        }
    }

    jfgB06EnsureNotTargetted(obj);

    if (jfgB06GetArithmeticSums()->mode_byte_05 == JFG_B06_ARITH_SUM_TRIGGER_MODE) {
        objects_helper_26(obj);
    }

    if (runlinkIsModuleLoaded(JFG_B06_RUNLINK_MOD_3) != 0) {
        TrapDanglingJump(obj, NULL, 0.0f);
    }

    objFreeSubObjectList(obj);
    objFreeCommonAttachments(obj);
    objCleanupByTypePrimary(obj);
    objCleanupByTypeSecondary(obj);

    if (obj->obj_type == JFG_B06_OBJ_PLAYER) {
        objCleanupPlayerState(obj);
    }

    objFreeShadowAndAssets(obj);
    gEngineDataVar_248 = JFG_B06_FREE_STATE_DONE;
}
