/* Frontend viewport bounds, 2D/3D frontend object rendering, multiplayer pickups, and world name lookup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b00.h"

void frontPlayerScreenLimits(s32 player_idx, s32 *x0, s32 *y0, s32 *x1, s32 *y1) {
    const JfgFrontScreenRect *rects = jfgFrontScreenRectTable();
    s32 video_mode = viGetVideoMode();
    s32 cam_count = (s32)numberOfCameras;
    s32 slot_idx = ((cam_count - 1) * JFG_FRONT_CAM_SPLIT_STRIDE) + player_idx;
    const JfgFrontScreenRect *rect;

    if (((video_mode & JFG_FRONT_VIDEO_PAL_BIT) != 0)
        || ((cam_count == 2) && (frontGet2PlayerSplit() != 0U))) {
        slot_idx += JFG_FRONT_SCREEN_PAL_OFFSET;
    }

    rect = &rects[slot_idx];
    *x0 = (s32)rect->x0;
    *y0 = (s32)rect->y0;
    viConvertXY(x0, y0);
    *x1 = (s32)rect->x1;
    *y1 = (s32)rect->y1;
    viConvertXY(x1, y1);
}

void frontDrawObj(s32 obj_index) {
    JfgFrontObjectSlot *slot = &jfgFrontCurrentObjects()[obj_index];
    s16 def_idx = slot->def_idx;
    OpaquePtr entry_raw = jfgFrontGetAssetPtr((s32)def_idx);
    u16 flags;
    JfgFrontSpriteObj sprite_obj = {0};

    if (entry_raw == NULL) {
        return;
    }

    flags = jfgFrontGetObjFlags(def_idx);
    if ((flags & JFG_FRONT_OBJ_FLAG_HIDDEN) == JFG_FRONT_OBJ_FLAG_HIDDEN) {
        return;
    }

    sprite_obj.rot_x = slot->rot_x;
    sprite_obj.rot_y = slot->rot_y;
    sprite_obj.rot_z = slot->rot_z;
    sprite_obj.pos = slot->pos;
    sprite_obj.scale = slot->scale;

    if ((flags & JFG_FRONT_OBJ_FLAG_JFGOBJ) != 0U) {
        JfgFrontMenuObject *menu_obj = entry_raw;

        menu_obj->rot_x = slot->rot_x;
        menu_obj->rot_y = slot->rot_y;
        menu_obj->rot_z = slot->rot_z;
        menu_obj->pos = slot->pos;
        menu_obj->scale = slot->scale;
        menu_obj->alpha_39 = (s8)objtrans;

        objPrintObject(
            jfgFrontGlobalGfxCursor(),
            jfgFrontGlobalMtxCursor(),
            jfgFrontGlobalVtxCursor(),
            menu_obj
        );
    } else if ((flags & JFG_FRONT_OBJ_FLAG_2DSPRITE) != 0U) {
        u32 prim_color = ((u32)frR << 24)
            | ((u32)gEngineDataVar_343 << 16)
            | ((u32)frB << 8)
            | ((u32)objtrans & 0xFFU);

        sprite_obj.sprite_param = slot->extra;
        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_RDPPIPESYNC, 0U);
        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETPRIMCOLOR, prim_color);
        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETENVCOLOR, JFG_FRONT_ENV_WHITE_TRANSP);

        camDo2DSprite(
            jfgFrontGlobalGfxCursor(),
            jfgFrontU32CursorAsS32Ptr(&frontmtx),
            jfgFrontGlobalVtxCursor(),
            &sprite_obj,
            jfgFrontOpaqueWord(entry_raw),
            gEngineDataVar_344,
            (u8)objtrans
        );

        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_RDPPIPESYNC, 0U);
        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETPRIMCOLOR, JFG_FRONT_COLOR_WHITE);
    } else {
        JfgFrontModelInst *model_inst = entry_raw;

        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_RDPPIPESYNC, 0U);
        if (objtrans < JFG_FRONT_ALPHA_MAX) {
            jfgFrontEmitGlobalGfxCmd(
                JFG_FRONT_DL_OP_SETPRIMCOLOR,
                ((u32)objtrans & 0xFFU) | JFG_FRONT_ENV_WHITE_TRANSP
            );
        } else {
            jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETPRIMCOLOR, JFG_FRONT_COLOR_WHITE);
        }
        jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETENVCOLOR, JFG_FRONT_ENV_WHITE_TRANSP);

        sprite_obj.sprite_param = slot->extra * JFG_FRONT_MODEL_SCALE_INV;
        if (model_inst->def->hidden == 0) {
            u32 seg_dl = jfgFrontWordKseg0ToSeg0(model_inst->dl_addrs[model_inst->dl_slot_idx]);

            camPushModelMtx(
                jfgFrontGlobalGfxCursor(),
                jfgFrontU32CursorAsS32Ptr(&frontmtx),
                jfgFrontAddrWord(&sprite_obj),
                1.0f,
                0.0f
            );

            jfgFrontEmitGlobalGfxCmd(
                JFG_FRONT_DL_OP_MODELDL | (seg_dl & 0x00FFFFFFU),
                jfgFrontWordKseg0ToSeg0(model_inst->vtx_addr)
            );
            jfgFrontEmitGlobalGfxCmd(
                JFG_FRONT_DL_OP_DL,
                jfgFrontWordKseg0ToSeg0(model_inst->def->dl_addr)
            );
            jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_MODELDL, 0U);
            camPopModelMtx(jfgFrontGlobalGfxCursor());
        }

        if (objtrans < JFG_FRONT_ALPHA_MAX) {
            jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_RDPPIPESYNC, 0U);
            jfgFrontEmitGlobalGfxCmd(JFG_FRONT_DL_OP_SETPRIMCOLOR, JFG_FRONT_COLOR_WHITE);
        }
    }
}

void frontSetupMultiPickup(BytePtr obj_desc_raw) {
    OpaquePtr obj_desc_opaque = obj_desc_raw;
    const JfgMultiPickupObjDesc *obj_desc = obj_desc_opaque;
    OpaquePtr table_raw = NULL;
    const JfgMultiPickupLevelEntry *table;
    const JfgMultiPickupDef *pickup;
    JfgMultiPickupSetup setup;
    OpaquePtr spawned_raw;
    s32 current_level;
    s32 idx;
    u8 size_flags;
    s8 mode_0A;
    s8 subtype_0B;

    if ((multiGameType & 0xFU) == 0U) {
        table_raw = jfgFrontWordAsOpaque(TrapDanglingJump(NULL, NULL, 0.0f));
    }
    if (table_raw == NULL) {
        return;
    }

    table = table_raw;
    current_level = (s32)mainGetCurrentLevel();
    idx = 0;
    while ((table[idx].level_id >= 0) && (current_level != table[idx].level_id)) {
        idx += 1;
    }
    if (current_level != table[idx].level_id) {
        return;
    }

    pickup = &table[idx].lists[multiObjectList][obj_desc->slot_idx];
    switch ((JfgMultiPickupObjType)pickup->obj_type) {
    case JFG_PICKUP_OBJ_207:
    case JFG_PICKUP_OBJ_231:
    case JFG_PICKUP_OBJ_232:
        size_flags = JFG_FRONT_PICKUP_FLAG_16;
        subtype_0B = (s8)pickup->param_a;
        mode_0A = (s8)pickup->param_b;
        break;
    case JFG_PICKUP_OBJ_169:
    case JFG_PICKUP_OBJ_233:
    case JFG_PICKUP_OBJ_298:
    case JFG_PICKUP_OBJ_828:
        size_flags = JFG_FRONT_PICKUP_FLAG_12;
        mode_0A = (s8)pickup->param_a;
        subtype_0B = (s8)pickup->param_b;
        break;
    case JFG_PICKUP_OBJ_250:
    case JFG_PICKUP_OBJ_251:
    case JFG_PICKUP_OBJ_252:
    case JFG_PICKUP_OBJ_253:
    case JFG_PICKUP_OBJ_254:
    case JFG_PICKUP_OBJ_255:
    case JFG_PICKUP_OBJ_256:
    case JFG_PICKUP_OBJ_257:
    case JFG_PICKUP_OBJ_258:
    case JFG_PICKUP_OBJ_259:
    case JFG_PICKUP_OBJ_260:
    case JFG_PICKUP_OBJ_261:
    case JFG_PICKUP_OBJ_291:
    case JFG_PICKUP_OBJ_292:
    case JFG_PICKUP_OBJ_293:
        size_flags = JFG_FRONT_PICKUP_FLAG_12;
        mode_0A = 0;
        subtype_0B = (s8)pickup->param_a;
        break;
    default:
        return;
    }

    memcpy(&setup, obj_desc, JFG_FRONT_PICKUP_COPY_BYTES);
    setup.type_id = pickup->obj_type;
    setup.size_flags = size_flags;
    setup.mode_0A = mode_0A;
    setup.subtype_0B = subtype_0B;

    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedFrontObj *spawned = spawned_raw;

        spawned->link_3C = 0;
    }
}

s32 frontGameSelected(void) {
    return 0;
}

s32 frontGetWorldLevel(void) {
    return 0;
}

s32 frontGetWorldName(s32 world_idx) {
    u16 text_idx = jfgFrontWorldNameTextIds()[world_idx];

    return front_text[text_idx];
}
