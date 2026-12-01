/* Scene rendering dispatch, block visibility culling, and player held-item draw hooks. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b10.h"

void objects_helper_35(BytePtr *dl_ptr_out, s32 *mtx_ptr_out, s32 *vtx_ptr_out) {
    BytePtr dl_cursor = *dl_ptr_out;
    s32 mtx_cursor = *mtx_ptr_out;
    s32 vtx_cursor = *vtx_ptr_out;
    s32 player_count = 0;
    JfgRenderObject **players = jfgGetPlayerObjList(&player_count);
    s32 idx;

    for (idx = player_count - 1; idx >= 0; idx--) {
        JfgRenderObject *player_obj = players[idx];
        JfgPlayerWeaponState *weapon_state = player_obj->player_state->weapon_state;

        if (weapon_state != NULL) {
            if (((weapon_state->flags_620 << JFG_WEAPON_DRAW_BIT_SHIFT) >> JFG_WEAPON_DRAW_MASK_SHIFT) != 0U) {
                jfgTrapDrawWeapon(player_obj, weapon_state, &dl_cursor, &mtx_cursor, &vtx_cursor);
            }
        }
    }

    *dl_ptr_out = dl_cursor;
    *mtx_ptr_out = mtx_cursor;
    *vtx_ptr_out = vtx_cursor;
}

void objects_helper_36(s32 unused_arg, s32 lighting_arg) {
    s32 total_obj_count = 0;
    s32 visible_block_count = 0;
    u8 block_order[JFG_MAX_VISIBLE_BLOCKS];
    s32 part_inv_start;
    JfgRenderObject **render_list;
    JfgRenderTrackHeader *track_hdr;
    JfgRenderLevelHeader *level_hdr;
    u8 *visible_blocks;
    s32 obj_idx;
    s32 render_count;
    s32 last_idx;
    s32 i;

    (void)unused_arg;

    part_inv_start = objPartInv(&total_obj_count);
    render_list = jfgGetRenderObjectListBuffer();
    track_hdr = jfgGetRenderTrack();

    if (track_hdr->block_count >= 2) {
        visible_block_count = 0;
        objects_helper_38(0, 0U, (u8)(track_hdr->block_count - 1), block_order, &visible_block_count);
    } else {
        visible_block_count = 1;
        block_order[0] = 0U;
    }

    objZsortGroup(part_inv_start, total_obj_count - 1);
    jfgInitMainTexDP();
    jfgRcpTraceMarker(&gEngineDataVar_598, JFG_RCP_TRACE_LINE_START);

    visible_blocks = jfgGetTrackVisibleBlocks();
    visible_blocks[0] = 1U;
    for (i = 1; i <= track_hdr->block_count; i++) {
        visible_blocks[i] = 0U;
    }

    if ((gEngineDataVar_63 != 0) || (gEngineDataVar_64 != 0)) {
        for (i = visible_block_count - 1; i >= 0; i--) {
            u8 blk_idx = block_order[i];

            objects_helper_37(blk_idx, JFG_BLOCK_RENDER_MODE_OPAQUE);
            visible_blocks[blk_idx + 1] = 1U;
        }
    }

    if (track_hdr->block_count < 2) {
        visible_blocks[1] = 1U;
    }

    trackUpdateLighting(0, lighting_arg, NULL);
    jfgRcpTraceMarker(&gEngineDataVar_599, JFG_RCP_TRACE_LINE_LIGHT);

    if (gEngineDataVar_63 != 0) {
        for (i = 0; i < visible_block_count; i++) {
            objects_helper_37(block_order[i], 0);
        }
    }

    obj_idx = (gEngineDataVar_65 != 0) ? part_inv_start : total_obj_count;
    render_count = 0;
    while (obj_idx < total_obj_count) {
        JfgRenderObject *obj = jfgGetRenderObjectByIndex(obj_idx);

        obj_idx++;
        if (obj != NULL) {
            s32 is_visible = (visible_blocks[obj->block_id + 1] != 0U) && (jfgIsObjVisibleInBlock(obj) != 0);

            if (is_visible || (obj->obj_type == JFG_OBJ_TYPE_SPECIAL_24) || (obj->obj_type == JFG_OBJ_TYPE_SPECIAL_8E)) {
                render_list[render_count++] = obj;
            }
        }
    }

    level_hdr = jfgGetRenderLevel();
    if (level_hdr->has_water_pass != 0) {
        jfgTrapLevelPassInit(render_count, render_list);
    }

    if ((racingInGame != 0U) || (multiPlayerGame != 0U)) {
        s32 idx = 0;

        while (idx < render_count) {
            JfgRenderObject *obj = render_list[idx];

            if (obj->model_id == JFG_MODEL_ID_RACING_FIRST) {
                s32 shift_idx;

                jfgPrintRenderObject(obj);
                render_count--;
                for (shift_idx = idx; shift_idx < render_count; shift_idx++) {
                    render_list[shift_idx] = render_list[shift_idx + 1];
                }
            } else {
                idx++;
            }
        }
    }

    jfgRcpTraceMarker(&gEngineDataVar_600, JFG_RCP_TRACE_LINE_OPAQUE_1);
    for (i = 0; i < render_count; i++) {
        JfgRenderObject *obj = render_list[i];

        if ((obj->subpart_ptr != NULL) && ((obj->flags_06 & JFG_OBJ_FLAG_OPAQUE_MASK) == 0) && (obj->alpha == JFG_ALPHA_OPAQUE)) {
            jfgPrintRenderObject(obj);
        }
    }

    jfgRcpTraceMarker(&gEngineDataVar_601, JFG_RCP_TRACE_LINE_SHADOWS);
    last_idx = render_count - 1;
    for (i = last_idx; i >= 0; i--) {
        JfgRenderObject *obj = render_list[i];
        JfgObjShadowInfo *shadow = obj->shadow_info;

        if ((shadow != NULL) && (obj->defer_shadow == 0U)) {
            if (((shadow->flags_0C & JFG_SHADOW_FLAG_HAS_PARENT) != 0U) && (shadow->secondary_shadow != NULL)) {
                player_helper_4(obj, shadow->secondary_shadow);
                shadow = obj->shadow_info;
            }
            player_helper_4(obj, shadow);
        }
    }

    jfgRcpTraceMarker(&gEngineDataVar_602, JFG_RCP_TRACE_LINE_OPAQUE_2);
    for (i = 0; i < render_count; i++) {
        JfgRenderObject *obj = render_list[i];

        if (((obj->flags_06 & JFG_OBJ_FLAG_OPAQUE_MASK) == 0) && (obj->alpha == JFG_ALPHA_OPAQUE) && (obj->subpart_ptr == NULL)) {
            jfgPrintRenderObject(obj);
        }
    }

    jfgRcpTraceMarker(&gEngineDataVar_603, JFG_RCP_TRACE_LINE_OVERLAY);
    for (i = last_idx; i >= 0; i--) {
        JfgRenderObject *obj = render_list[i];

        if ((obj->flags_06 & JFG_OBJ_FLAG_OVERLAY_PASS) != 0) {
            jfgPrintRenderObject(obj);
        }
    }

    if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_EFFECTS_8) != 0) {
        jfgTrapDrawModulePass3();
    }

    jfgRcpTraceMarker(&gEngineDataVar_604, JFG_RCP_TRACE_LINE_BLOCKS_TRANS);
    if (gEngineDataVar_63 != 0) {
        for (i = visible_block_count - 1; i >= 0; i--) {
            objects_helper_37(block_order[i], JFG_BLOCK_RENDER_MODE_TRANS);
        }
    }

    if (level_hdr->has_water_pass != 0) {
        jfgRcpTraceMarker(&gEngineDataVar_605, JFG_RCP_TRACE_LINE_WATER_PASS);
        jfgTrapDrawModulePass3();

        if (gEngineDataVar_63 != 0) {
            for (i = visible_block_count - 1; i >= 0; i--) {
                objects_helper_37(block_order[i], JFG_BLOCK_RENDER_MODE_WATER);
            }

            for (i = last_idx; i >= 0; i--) {
                JfgRenderObject *obj = render_list[i];
                JfgObjShadowInfo *shadow = obj->shadow_info;

                if ((shadow != NULL) && (obj->defer_shadow != 0U)) {
                    if (((shadow->flags_0C & JFG_SHADOW_FLAG_HAS_PARENT) != 0U) && (shadow->secondary_shadow != NULL)) {
                        player_helper_4(obj, shadow->secondary_shadow);
                        shadow = obj->shadow_info;
                    }
                    player_helper_4(obj, shadow);
                }
            }
        }
    }

    jfgRcpTraceMarker(&gEngineDataVar_606, JFG_RCP_TRACE_LINE_POST_WATER);
    jfgRcpTraceMarker(&gEngineDataVar_607, JFG_RCP_TRACE_LINE_RIPPLES);
    for (i = last_idx; i >= 0; i--) {
        JfgRenderObject *obj = render_list[i];

        if (obj->ripple_ptr != NULL) {
            jfgDrawObjWakeRipple(obj->ripple_ptr);
        }
    }

    if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_WATER) != 0) {
        jfgTrapDrawModulePass3();
    }
    if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_EFFECTS_10) != 0) {
        jfgTrapDrawModule10Pass();
    }

    jfgDrawLevelFx();
    jfgRcpTraceMarker(&gEngineDataVar_608, JFG_RCP_TRACE_LINE_TRANS_OBJ);

    for (i = last_idx; i >= 0; i--) {
        JfgRenderObject *obj = render_list[i];
        s16 flags_06 = obj->flags_06;

        if (((flags_06 & JFG_OBJ_FLAG_TRANSPARENT) != 0) || (obj->alpha < JFG_ALPHA_OPAQUE)) {
            jfgPrintRenderObject(obj);
            flags_06 = obj->flags_06;
        }

        if ((flags_06 & JFG_OBJ_FLAG_SPECIAL_DRAW) != 0) {
            s16 obj_type = obj->obj_type;

            if (obj_type < 2) {
                if (obj_type == JFG_OBJ_TYPE_PLAYER) {
                    jfgDrawPlayerEffectsObj(obj);
                }
            } else {
                switch (obj_type) {
                    case JFG_SW_95:
                    case JFG_SW_133:
                    case JFG_SW_150:
                    case JFG_SW_167:
                    case JFG_SW_169:
                        jfgTrapDrawSpecialObj3(obj);
                        break;
                    case JFG_SW_108:
                    case JFG_SW_136:
                        jfgTrapDrawSpecialObj4(obj);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    jfgRcpTraceMarker(&gEngineDataVar_609, JFG_RCP_TRACE_LINE_PARTICLES);
    if ((gEngineDataVar_244 == 0) && (camGetMode() == 0)) {
        jfgDrawParticlePass();
    }

    jfgRcpTraceMarker(&gEngineDataVar_610, JFG_RCP_TRACE_LINE_PLAYER_FX);
    jfgDrawPlayerHeldItems();
    globflags = 0;
    jfgRcpTraceMarker(&gEngineDataVar_611, JFG_RCP_TRACE_LINE_END);
}
