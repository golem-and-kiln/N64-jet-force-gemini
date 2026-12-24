/* Star-map ship selection pause screen, target beacon markers, and ship screen cleanup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b07.h"

void shipScreen(s32 delta_frames) {
    Wave6bModsMenuJfgMenuObject *ship_obj;
    JfgMenuModelInst *model_inst;
    JfgMenuModelHeader *model_hdr;
    const JfgMenuShipMarker *markers;
    const s8 *marker_map;
    const s8 *order_table;
    s8 cur_ship;
    s8 prev_ship;
    s8 cur_unlocked;
    s8 prev_unlocked;
    s8 joy_dx;

    frontmenupodiumgettiltlist_step_8((f32)delta_frames, JFG_MENU_OBJ_PODIUM_0);
    frontmenupodiumgettiltlist_step_1();

    ship_obj = jfgMenuShipWorldObj();
    model_inst = ship_obj->model_slots[0];
    model_hdr = model_inst->model;
    model_inst->needs_update = (s8)delta_frames;
    objAnimDframe(ship_obj, jfgMenuGetShipAnimSpeed(), (f32)delta_frames);

    cur_ship = jfgMenuGetCurShipIdx();
    cur_unlocked = (s8)mainGetGameFlag((s32)cur_ship + JFG_MENU_SHIP_FLAG_BASE);
    joy_dx = jfgMenuFrontJoyDx(gMod019_pauseupdate_bss_11);
    prev_ship = jfgMenuGetPrevShipIdx();
    prev_unlocked = (s8)mainGetGameFlag((s32)prev_ship + JFG_MENU_SHIP_FLAG_BASE);

    markers = model_inst->markers_68;
    marker_map = jfgMenuShipMarkerMap();
    order_table = jfgMenuShipOrderTable();

    if ((joy_dx < JFG_MENU_JOY_THRESH_LEFT) && (gMod018_frontmenupodiumgettiltli_bss_21 == 0U)) {
        s8 order_pos;

        frontmenupodiumgettiltlist_step_11(jfgMenuMarkerAddrWord(&markers[marker_map[cur_ship]]));
        order_pos = (s8)(jfgMenuGetShipOrderPos() - 1);
        if (order_pos < 0) {
            order_pos = JFG_MENU_SHIP_LAST_IDX;
        }
        jfgMenuSetShipOrderPos(order_pos);
        cur_ship = order_table[order_pos];
        jfgMenuSetCurShipIdx(cur_ship);
        frontmenupodiumgettiltlist_step_10(jfgMenuMarkerAddrWord(&markers[marker_map[cur_ship]]));
        gMod018_frontmenupodiumgettiltli_bss_7 = 1;
        gMod018_frontmenupodiumgettiltli_bss_9 = JFG_MENU_SHIP_TILT_HOLD_FRAMES;
        amSndPlay(JFG_MENU_SFX_CURSOR_MOVE, NULL);
    } else if ((joy_dx >= JFG_MENU_JOY_THRESH_RIGHT) && (gMod018_frontmenupodiumgettiltli_bss_21 == 0U)) {
        s8 order_pos;

        frontmenupodiumgettiltlist_step_11(jfgMenuMarkerAddrWord(&markers[marker_map[cur_ship]]));
        order_pos = (s8)(jfgMenuGetShipOrderPos() + 1);
        if (order_pos >= JFG_MENU_SHIP_COUNT) {
            order_pos = 0;
        }
        jfgMenuSetShipOrderPos(order_pos);
        cur_ship = order_table[order_pos];
        jfgMenuSetCurShipIdx(cur_ship);
        frontmenupodiumgettiltlist_step_10(jfgMenuMarkerAddrWord(&markers[marker_map[cur_ship]]));
        gMod018_frontmenupodiumgettiltli_bss_7 = 2;
        gMod018_frontmenupodiumgettiltli_bss_9 = JFG_MENU_SHIP_TILT_HOLD_FRAMES;
        amSndPlay(JFG_MENU_SFX_CURSOR_MOVE, NULL);
    }

    if (gMod018_frontmenupodiumgettiltli_bss_4 != 0) {
        s32 fade_in = (s32)jfgMenuGetShipFadeIn() + delta_frames;
        JfgMenuCamera *cam;
        Vec3f saved_cam_pos;
        f32 saved_rot_x;
        f32 saved_rot_y;
        f32 saved_rot_z;
        JfgMenuAnimTexEntry *tex_entries;
        s16 *vtx_out;
        s32 tex_idx;
        s32 anim_tex_count;
        JfgMenuFrontObjSlot *front_objs;
        Wave6bModsMenuJfgMenuObject *preview_obj;
        JfgMenuModelInst *preview_model;
        f32 target_zoom;
        s32 step_rem;
        const JfgMenuShipTextEntry *text_entries;
        s16 text_start;
        s16 line_count;
        s32 line_idx;

        if (fade_in >= 0x61) {
            fade_in = JFG_MENU_FADE_MAX;
        }
        jfgMenuSetShipFadeIn((s8)fade_in);

        texDPTextureX(jfgMenuGlobalGfxCursor(), NULL, 0, 0);
        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_SETENVCOLOR, ((u32)fade_in & 0xFFU) | 0x00283200U);
        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_SETPRIMCOLOR, 0x001E5A00U);
        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_VTX_SHIP, jfgMenuShipQuadVtxAddr());
        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_FILLRECT, 0x0009C07CU);

        camSetNo(0);
        camSetUserView(0, 0x88, 0x20, 0x116, 0x84);
        camEnableUserView(0, 1);
        camUserViewTick();

        cam = camGetPtr();
        saved_cam_pos = cam->pos;
        saved_rot_z = (f32)cam->rot_z;
        saved_rot_y = (f32)cam->rot_y;
        saved_rot_x = (f32)cam->rot_x;

        cam->rot_z = 0;
        cam->rot_y = 0;
        cam->rot_x = 0;
        cam->pos.x = 0.0f;
        cam->pos.y = 30.0f;
        cam->pos.z = jfgMenuGetShipZoom();
        camSetView(jfgMenuGlobalGfxCursor(), jfgMenuGlobalMtxCursor());

        modGenAnimMatrices((BytePtr)(OpaquePtr)model_inst, model_hdr, ship_obj, JFG_MENU_SCALE_ONE, 0.0f);
        lightObject(
            ship_obj,
            model_inst,
            ship_obj->light_state,
            model_inst->matrices[model_inst->dl_slot_idx]
        );
        model_inst->needs_update = 0;

        if (mainGetGameFlag(JFG_MENU_SHIP_LOCKED_FLAG) != 0) {
            s8 blink_timer = jfgMenuGetShipBlinkTimer();

            if (delta_frames < (s32)blink_timer) {
                jfgMenuSetShipBlinkTimer((s8)(blink_timer - delta_frames));
            } else {
                jfgMenuSetShipBlinkTimer((s8)(blink_timer + JFG_MENU_SHIP_BLINK_PERIOD));
                jfgMenuSetShipBlinkState((s16)(jfgMenuGetShipBlinkState() ^ JFG_MENU_SHIP_BLINK_BIT));
            }
        } else {
            jfgMenuSetShipBlinkState(JFG_MENU_SHIP_BLINK_BIT);
        }

        tex_entries = model_inst->tex_entries;
        vtx_out = model_inst->tex_vtx_lists[model_inst->dl_slot_idx];
        anim_tex_count = (s32)model_hdr->anim_tex_count;
        for (tex_idx = 0; tex_idx < anim_tex_count; tex_idx++) {
            u32 tag = (u32)tex_entries[tex_idx].tag_04 & 0xFFU;
            JfgMenuTexInfo *tex_info = model_hdr->tex_slots[tag].info;

            if ((tag == 2U) || (tag == 0x0CU) || (tag == 0x0DU)) {
                tex_entries[tex_idx].value_00 = jfgMenuGetShipBlinkState();
            }
            *vtx_out++ = (s16)((tex_entries[tex_idx].value_00 >> 8) * tex_info->scale_16);
            if (tex_entries[tex_idx].value_02 >= 0) {
                *vtx_out++ = (s16)((tex_entries[tex_idx].value_02 >> 8) * tex_info->scale_16);
            }
        }

        frontDrawObj(JFG_MENU_OBJ_SHIP_WORLD);
        frontmenupodiumgettiltlist_step_12(delta_frames);

        front_objs = jfgMenuCurrentObjects();
        prev_ship = jfgMenuGetPrevShipIdx();
        if (jfgMenuFrontendPtrs()[JFG_MENU_SHIP_ITEM_BASE + (s32)prev_ship] == NULL) {
            front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].def_idx =
                (s16)((s32)prev_ship + JFG_MENU_SHIP_ITEM_BASE);
            front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].pos.y = 0.0f;
            loadFrontEndItem((s32)front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].def_idx);
        }

        cam->pos = saved_cam_pos;
        cam->rot_x = (s16)(s32)saved_rot_x;
        cam->rot_y = (s16)(s32)saved_rot_y;
        cam->rot_z = (s16)(s32)saved_rot_z;

        camSetNo(1);
        cam = camGetPtr();
        camSetUserViewSpecial(
            1,
            0x51,
            (s32)jfgMenuShipFovTable()[jfgMenuGetPrevShipIdx()],
            0x8000,
            0x8000
        );
        camEnableUserView(1, 1);
        camUserViewTick();

        cam->pos.x = 0.0f;
        cam->pos.y = 0.0f;
        cam->rot_z = 0;
        cam->rot_y = 0;
        cam->rot_x = 0;
        cam->pos.z = gMod018_frontmenupodiumgettiltli_data_62;
        camSetView(jfgMenuGlobalGfxCursor(), jfgMenuGlobalMtxCursor());

        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_SCISSOR_SHIP, 0x001E8210U);

        preview_obj = jfgMenuFrontendPtrs()[front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].def_idx];
        preview_model = preview_obj->model_slots[0];
        preview_model->needs_update = (s8)delta_frames;
        lightObject(preview_obj, preview_model, preview_obj->light_state, NULL);
        preview_model->needs_update = 0;

        if (prev_unlocked == 0) {
            jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_SETCOMBINE, 0x006000FFU);
            jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_MOVEMEM_FOG, 0x05000500U);
        }

        objtrans = (s32)jfgMenuGetShipPreviewAlpha();
        frontDrawObj(JFG_MENU_OBJ_SHIP_PREVIEW);
        objtrans = JFG_MENU_ALPHA_MAX;

        jfgMenuEmitGlobalGfxCmd(JFG_MENU_DL_MOVEMEM_FOG, 0x00040004U);

        camDisableUserView(0, 1);
        camDisableUserView(1, 1);
        camStandardPersp(jfgMenuGlobalGfxCursor(), jfgMenuGlobalMtxCursor());
        camSetView(jfgMenuGlobalGfxCursor(), NULL);

        prev_ship = jfgMenuGetPrevShipIdx();
        cur_ship = jfgMenuGetCurShipIdx();
        if (cur_ship != prev_ship) {
            s32 alpha = (s32)jfgMenuGetShipPreviewAlpha();
            s32 fade_step = delta_frames * 8;
            s16 anim_id;

            if (fade_step < alpha) {
                jfgMenuSetShipPreviewAlpha((u8)(alpha - fade_step));
            } else {
                jfgMenuSetShipPreviewAlpha(0U);
                freeFrontEndItem((s16)((s32)prev_ship + JFG_MENU_SHIP_ITEM_BASE));
                prev_ship = cur_ship;
                jfgMenuSetPrevShipIdx(prev_ship);
            }

            jfgMenuSetShipTargetYaw(jfgMenuShipRotTable()[prev_ship].target_yaw);
            anim_id = (s16)jfgMenuShipAnimTable()[cur_ship].anim_id;
            jfgMenuSetShipAnimId(anim_id);

            if ((anim_id == -1) || (cur_unlocked == 0)) {
                jfgMenuSetShipAnimId(0);
                jfgMenuSetShipAnimSpeed(0.0f);
            } else {
                jfgMenuSetShipAnimSpeed(jfgMenuShipAnimSpeeds()[anim_id]);
            }
            objAnimSetMove(ship_obj, (s8)jfgMenuGetShipAnimId(), 0.0f);
        } else {
            s32 alpha = (s32)jfgMenuGetShipPreviewAlpha();
            s32 fade_step = delta_frames * 4;

            if (alpha < (JFG_MENU_ALPHA_MAX - fade_step)) {
                jfgMenuSetShipPreviewAlpha((u8)(alpha + fade_step));
            } else {
                jfgMenuSetShipPreviewAlpha((u8)JFG_MENU_ALPHA_MAX);
            }
        }

        cur_ship = jfgMenuGetCurShipIdx();
        target_zoom = (f32)jfgMenuShipZoomTable()[cur_ship];
        if (gMod018_frontmenupodiumgettiltli_bss_9 > 0) {
            gMod018_frontmenupodiumgettiltli_bss_9 =
                (s8)(gMod018_frontmenupodiumgettiltli_bss_9 - delta_frames);
        }

        if (delta_frames != 0) {
            step_rem = delta_frames;
            do {
                f32 cur_zoom;

                front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].pos.x +=
                    (0.0f - front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].pos.x) * 0.25f;
                if (gMod018_frontmenupodiumgettiltli_bss_9 > 0) {
                    front_objs[JFG_MENU_OBJ_SHIP_WORLD].rot_x = dAngle(
                        front_objs[JFG_MENU_OBJ_SHIP_WORLD].rot_x,
                        jfgMenuGetShipTargetYaw(),
                        JFG_MENU_SHIP_TURN_RATE
                    );
                }
                cur_zoom = jfgMenuGetShipZoom();
                jfgMenuSetShipZoom(cur_zoom + ((target_zoom - cur_zoom) * 0.125f));
                step_rem--;
            } while (step_rem != 0);
        }

        if (gMod018_frontmenupodiumgettiltli_bss_9 <= 0) {
            front_objs[JFG_MENU_OBJ_SHIP_WORLD].rot_x =
                (s16)(front_objs[JFG_MENU_OBJ_SHIP_WORLD].rot_x + (delta_frames * 0x70));
        }
        front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].rot_x =
            (s16)(front_objs[JFG_MENU_OBJ_SHIP_PREVIEW].rot_x + (delta_frames * 0xC0));

        camSetScissor(jfgMenuGlobalGfxCursor());
        fontUseFont(2);

        text_entries = jfgMenuShipTextTable();
        cur_ship = jfgMenuGetCurShipIdx();
        text_start = text_entries[cur_ship].start_idx;
        line_count = text_entries[cur_ship].line_count;

        fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, JFG_MENU_ALPHA_MAX);
        jfgMenuPrintXY(0x3C, 0x96, front_text[text_start]);

        fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, JFG_MENU_ALPHA_MAX);
        for (line_idx = 1; line_idx < (s32)line_count; line_idx++) {
            jfgMenuPrintXY(0x3C, 0x96 + (line_idx * 10), front_text[text_start + line_idx]);
        }
    }

    camOverrideProjScales(JFG_MENU_SCALE_ONE, JFG_MENU_SCALE_ONE);
    camSetFOV(JFG_MENU_FOV_DEG, 1);
    camStandardPersp(jfgMenuGlobalGfxCursor(), jfgMenuGlobalMtxCursor());
    frontDrawObj(JFG_MENU_OBJ_PODIUM_0);
    frontDrawObj(JFG_MENU_OBJ_PODIUM_1);
    frontDrawObj(JFG_MENU_OBJ_PODIUM_2);
    frontDrawObj(JFG_MENU_OBJ_PODIUM_3);
    camSetFOV(JFG_MENU_FOV_DEG, 1);

    if ((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_BTN_B) != 0U) {
        pauseSetScreen(1);
        gMod018_frontmenupodiumgettiltli_bss_21 = 1U;
    }
}

void shipScreenCleanup(void) {
    freeFrontEndList(jfgMenuS16Ptr(&gMod018_frontmenupodiumgettiltli_data_24));
    freeFrontEndItem((s16)((s32)jfgMenuGetPrevShipIdx() + JFG_MENU_SHIP_ITEM_BASE));
    if (gMod018_frontmenupodiumgettiltli_bss_20 == 0U) {
        runlinkFreeCode(JFG_MENU_RUNLINK_SHIP_MOD);
    }
}

void frontmenupodiumgettiltlist_step_9(void) {
    JfgMenuShipBeacon *beacons = jfgMenuShipBeacons();
    s32 i;

    for (i = 0; i < JFG_MENU_SHIP_BEACON_SLOTS; i++) {
        beacons[i].active = 0;
    }
}

void frontmenupodiumgettiltlist_step_10(s32 marker_addr) {
    JfgMenuShipBeacon *beacons = jfgMenuShipBeacons();
    s32 i;

    for (i = 0; i < JFG_MENU_SHIP_BEACON_SLOTS; i++) {
        if (beacons[i].active == 0) {
            beacons[i].active = 1;
            beacons[i].radii[0] = JFG_MENU_SHIP_BEACON_INIT_R;
            beacons[i].radii[1] = JFG_MENU_SHIP_BEACON_INIT_R;
            beacons[i].radii[2] = JFG_MENU_SHIP_BEACON_INIT_R;
            beacons[i].marker_addr = marker_addr;
            return;
        }
    }
}

s32 frontmenupodiumgettiltlist_step_11(s32 marker_addr) {
    JfgMenuShipBeacon *beacons = jfgMenuShipBeacons();
    s32 slot_rem;

    for (slot_rem = 2; slot_rem >= 0; slot_rem--) {
        if (marker_addr == beacons[0].marker_addr) {
            beacons[0].active = 0;
            return slot_rem;
        }
    }
    return 0;
}

s32 frontmenupodiumgettiltlist_step_12(s32 delta_frames) {
    JfgMenuShipBeacon *beacons = jfgMenuShipBeacons();
    f32 proj_x = 0.0f;
    f32 proj_y = 0.0f;
    s32 pass;

    for (pass = 0; pass < JFG_MENU_SHIP_BEACON_SLOTS; pass++) {
        const JfgMenuShipMarker *marker;

        if (beacons[0].active != 0) {
            s8 r0 = beacons[0].radii[0];
            s8 r1 = beacons[0].radii[1];

            beacons[0].radii[0] = (s8)(r0 - delta_frames);
            beacons[0].radii[1] = r0;
            beacons[0].radii[2] = r1;
        }
        if (beacons[0].radii[0] < 0) {
            beacons[0].radii[0] = 0;
        }

        marker = jfgMenuMarkerFromWord(beacons[0].marker_addr);
        if (camProjectPoint(marker->x, marker->y, marker->z, &proj_x, &proj_y, 1U) != 0) {
            s32 alpha = 0xA0;
            s32 prev_radius = -1;
            s32 ring_idx;

            for (ring_idx = 0; ring_idx < JFG_MENU_SHIP_BEACON_SLOTS; ring_idx++) {
                if (beacons[0].active != 0) {
                    s32 radius = ((s32)beacons[0].radii[ring_idx] * 2) + 8;

                    if (radius != prev_radius) {
                        s32 size = radius * 2;

                        frontmenupodiumgettiltlist_step_13(
                            (s16)((s32)proj_x - radius),
                            (s16)((s32)proj_y - radius),
                            size,
                            size,
                            0x00FF0000 | alpha
                        );
                        prev_radius = radius;
                    }
                }
                alpha -= 0x34;
            }
        }
    }

    return 0;
}
