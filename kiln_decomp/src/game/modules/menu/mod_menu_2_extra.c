/* World map planet sorting/drawing, grid and edge rendering, node markers, and HUD text tail. */

#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b01.h"

static void frontMapUpdateAndSortPlanets(
    s32 delta_frames,
    const Wave6bModsMenuJfgMapCharSave *char_save,
    JfgMapPlanet *sorted_planets[JFG_MAP_PLANET_COUNT]
) {
    JfgMapPlanet *planets = jfgMapPlanets();
    const JfgMapNode *nodes = jfgMapNodes();
    s32 swapped;
    s32 i;

    for (i = 0; i < JFG_MAP_PLANET_COUNT; i++) {
        JfgMapPlanet *planet = &planets[i];
        const JfgMapOrbitDef *orbit = planet->orbit_def;
        s32 match_idx;
        u8 unlocked = 0U;
        s32 j;

        if (orbit->parent_idx != -1) {
            const JfgMapPlanet *parent = &planets[(s32)orbit->parent_idx];
            Vec3s rpy;
            Vec3f offset;

            offset.x = Sinf((u32)(s32)planet->orbit_angle) * (f32)orbit->orbit_radius;
            offset.y = 0.0f;
            offset.z = Cosf((s32)planet->orbit_angle) * (f32)orbit->orbit_radius * orbit->z_scale;
            rpy.x = orbit->base_rpy_x;
            rpy.y = planet->rot_y;
            rpy.z = planet->rot_z;
            pointListRPYTransform(1, &rpy, &offset, &offset);

            planet->pos_x = (s16)((f32)parent->pos_x + offset.x);
            planet->pos_y = (s16)((f32)parent->pos_y + offset.y);
            planet->pos_z = (s16)((f32)parent->pos_z + offset.z);
            planet->orbit_angle = (s16)(planet->orbit_angle + (orbit->orbit_speed * delta_frames));
            planet->rot_y = (s16)(planet->rot_y + orbit->rot_y_speed);
            planet->rot_z = (s16)(planet->rot_z + orbit->rot_z_speed);
        }

        sorted_planets[i] = planet;
        match_idx = (orbit->parent_idx != -1) ? (s32)orbit->parent_idx : i;

        for (j = 0; nodes[j].node_type != JFG_MAP_SENTINEL_U8; j++) {
            if ((nodes[j].node_type == 0U) &&
                ((s32)nodes[j].target_idx == match_idx) &&
                ((char_save->unlock_mask_64 & (u16)(1U << nodes[j].world_id)) != 0U)) {
                unlocked = 1U;
                break;
            }
        }

        if (allLevelCheat != 0U) {
            unlocked = 1U;
        }
        planet->unlocked = unlocked;
    }

    do {
        swapped = 0;
        for (i = 0; i < (JFG_MAP_PLANET_COUNT - 1); i++) {
            if (sorted_planets[i]->pos_z < sorted_planets[i + 1]->pos_z) {
                JfgMapPlanet *tmp = sorted_planets[i];

                sorted_planets[i] = sorted_planets[i + 1];
                sorted_planets[i + 1] = tmp;
                swapped = 1;
            }
        }
    } while (swapped != 0);
}

static void frontMapDrawGridAndEdges(void) {
    const JfgMapNode *nodes = jfgMapNodes();
    const JfgMapEdge *edges = jfgMapEdges();
    f32 aspect_scale;
    s32 gx;
    s32 i;

    jfgMapEmitGfxCmd(0xE7000000U, 0U);
    jfgMapEmitGfxCmd(0xBA001402U, 0U);
    jfgMapEmitGfxCmd(0xFCFFFFFFU, 0xFFFDF6FBU);
    jfgMapEmitGfxCmd(0xFA000000U, 0x00400080U);

    for (gx = JFG_MAP_GRID_X_MIN; gx < JFG_MAP_GRID_X_MAX; gx += JFG_MAP_GRID_STEP) {
        s32 sx0 = gx - (s32)(gMod009_frontcleanupmap_bss_10 * 1.5f);
        s32 sx1 = sx0 + JFG_MAP_GRID_STEP;

        if ((sx0 < JFG_MAP_SCREEN_W) && (sx1 > 0)) {
            s32 gy;

            for (gy = JFG_MAP_GRID_Y_MIN; gy != JFG_MAP_GRID_Y_MAX; gy += JFG_MAP_GRID_STEP) {
                s32 sy0 = gy - (s32)(gMod009_frontcleanupmap_bss_11 * 1.5f);
                s32 sy1 = sy0 + JFG_MAP_GRID_STEP;

                if ((sy0 < JFG_MAP_SCREEN_H) && (sy1 > 0)) {
                    frontcleanupmap_step_3((s16)sx0, (s16)sy0, (s16)sx1, (s16)sy0);
                    frontcleanupmap_step_3((s16)sx0, (s16)sy0, (s16)sx0, (s16)sy1);
                }
            }
        }
    }

    texDPInit(jfgMapGfxCursor());
    jfgMapEmitGfxCmd(0xBA001402U, 0U);
    jfgMapEmitGfxCmd(0xFCFFFFFFU, 0xFFFDF6FBU);
    jfgMapEmitGfxCmd(0xFA000000U, 0x00FF0080U);

    aspect_scale = ((viGetVideoMode() & 1) != 0) ? 0.75f : 1.0f;

    for (i = 0; edges[i].from_node != JFG_MAP_SENTINEL_U8; i++) {
        const JfgMapEdge *edge = &edges[i];

        if ((nodes[edge->from_node].unlocked != 0U) &&
            (nodes[edge->to_node].unlocked != 0U)) {
            s32 cam_sx = (s32)(gMod009_frontcleanupmap_bss_10 * aspect_scale);
            s32 cam_sy = (s32)gMod009_frontcleanupmap_bss_11;
            s16 x0 = (s16)(((s32)((f32)edge->x0 * aspect_scale) - cam_sx) + JFG_MAP_HALF_W);
            s16 y0 = (s16)((s32)edge->y0 - cam_sy);
            s16 x1 = (s16)(((s32)((f32)edge->x1 * aspect_scale) - cam_sx) + JFG_MAP_HALF_W);
            s16 y1 = (s16)((s32)edge->y1 - cam_sy);

            frontcleanupmap_step_3(x0, y0, x1, y1);
            if (edge->x2 != JFG_MAP_SENTINEL_S16) {
                s16 x2 = (s16)(((s32)((f32)edge->x2 * aspect_scale) - cam_sx) + JFG_MAP_HALF_W);
                s16 y2 = (s16)((s32)edge->y2 - cam_sy);

                frontcleanupmap_step_3(x1, y1, x2, y2);
                if (edge->x3 != JFG_MAP_SENTINEL_S16) {
                    s16 x3 = (s16)(((s32)((f32)edge->x3 * aspect_scale) - cam_sx) + JFG_MAP_HALF_W);
                    s16 y3 = (s16)((s32)edge->y3 - cam_sy);

                    frontcleanupmap_step_3(x2, y2, x3, y3);
                }
            }
        }
    }
}

static void frontMapDrawNodeMarkers(void) {
    const JfgMapNode *nodes = jfgMapNodes();
    const JfgMapPlanet *planets = jfgMapPlanets();
    const JfgMapFrontObjectSlot *cur_objs = jfgMapCurrentObjects();
    const JfgMapMarkerOffset *marker_offsets = jfgMapMarkerOffsets();
    s32 i;

    texDPTextureX(jfgMapGfxCursor(), NULL, 0, 0);
    camStandardOrtho(jfgMapGfxCursor(), jfgMapMtxCursor());
    jfgMapEmitGfxCmd(0xFA000000U, 0xFFFFFFFFU);

    for (i = 0; nodes[i].node_type != JFG_MAP_SENTINEL_U8; i++) {
        const JfgMapNode *node = &nodes[i];
        s32 base_x;
        s32 base_y;
        s32 depth_diff;
        s32 marker_scale;
        u32 vtx_seg;
        s32 k;

        if (node->unlocked == 0U) {
            continue;
        }

        if (node->node_type == 0U) {
            const JfgMapPlanet *planet = &planets[node->target_idx];

            base_x = (s32)planet->pos_x - (s32)gMod009_frontcleanupmap_bss_10;
            base_y = (JFG_MAP_HALF_H - (s32)planet->pos_y) + (s32)gMod009_frontcleanupmap_bss_11;
        } else {
            const JfgMapFrontObjectSlot *obj_slot = &cur_objs[node->target_idx];

            base_x = (s32)(obj_slot->pos.x - (f32)(s32)gMod009_frontcleanupmap_bss_10);
            base_y = (s32)(JFG_MAP_HALF_H_F - (obj_slot->pos.y - (f32)(s32)gMod009_frontcleanupmap_bss_11));
        }

        base_x -= 0x1E;
        depth_diff = (s32)node->depth_z - gMod009_frontcleanupmap_bss_21;
        if (depth_diff > JFG_MAP_DEPTH_CLAMP) {
            depth_diff = JFG_MAP_DEPTH_CLAMP;
        }
        if (depth_diff < -JFG_MAP_DEPTH_CLAMP) {
            depth_diff = -JFG_MAP_DEPTH_CLAMP;
        }

        marker_scale = depth_diff >> 8;
        if ((marker_scale < 2) && (marker_scale > 0)) {
            marker_scale = 2;
        } else if ((marker_scale >= -1) && (marker_scale < 0)) {
            marker_scale = -2;
        }

        vtx_seg = frontvtx + JFG_MAP_KSEG0_WRAP_BASE;
        jfgMapEmitGfxCmd(
            (((((vtx_seg & 6U) | 0x20U) & 0xFFU) << 16) | 0x04000030U),
            vtx_seg
        );

        for (k = 0; k < 4; k++) {
            JfgMapMarkerVtx *vtx = jfgMapAllocMarkerVtx();

            vtx->x = (s16)(base_x - (s32)marker_offsets[k].dx);
            vtx->y = (s16)(((s32)marker_offsets[k].dy_scale * marker_scale) + base_y);
            vtx->z = 0;
            vtx->r = 0U;
            vtx->g = 0xA0U;
            vtx->b = 0U;
            vtx->a = 0xFFU;
        }

        jfgMapEmitGfxCmd(0x05110020U, jfgMapAddrWordU32(&gMod009_frontcleanupmap_data_1));
    }
}

static void frontMapDrawLabels(void) {
    const JfgMapNode *nodes = jfgMapNodes();
    const JfgMapPlanet *planets = jfgMapPlanets();
    const JfgMapFrontObjectSlot *cur_objs = jfgMapCurrentObjects();
    u8 text_buf[32];
    s32 i;

    for (i = 0; nodes[i].node_type != JFG_MAP_SENTINEL_U8; i++) {
        const JfgMapNode *node = &nodes[i];
        s32 world_x;
        s32 world_y;
        s32 text_x;
        s32 text_y;

        if (node->node_type == 0U) {
            const JfgMapPlanet *planet = &planets[node->target_idx];

            world_x = (s32)planet->pos_x;
            world_y = (s32)planet->pos_y;
        } else {
            const JfgMapFrontObjectSlot *obj_slot = &cur_objs[node->target_idx];

            world_x = (s32)obj_slot->pos.x;
            world_y = (s32)obj_slot->pos.y;
        }

        text_x = (world_x - (s32)gMod009_frontcleanupmap_bss_10) + JFG_MAP_HALF_W;
        text_y = (s32)((f32)world_y - gMod009_frontcleanupmap_bss_11);

        fontUseFont(2);
        if (i == gMod009_frontcleanupmap_data_19) {
            fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, 0xFF);
        } else {
            fontColour(0, (s8)0xFF, 0, (s8)0xFF, 0xFF);
        }

        if (node->unlocked != 0U) {
            s32 sub_x = text_x + 0x1B;
            s32 depth_delta;

            jfgMapFontPrintXY(jfgMapGfxCursor(), text_x + 0x1E, text_y - 0x0F, jfgMapGetWorldName(node->world_id));
            fontUseFont(3);
            if (i == gMod009_frontcleanupmap_data_19) {
                fontColour(0x62, 0x62, 0, (s8)0xFF, 0xFF);
            } else {
                fontColour(0, 0x62, 0, (s8)0xFF, 0xFF);
            }

            jfgMapSprintf(
                text_buf,
                &gMod009_frontcleanupmap_data_23,
                text_x - JFG_MAP_HALF_W,
                text_y - JFG_MAP_HALF_H
            );
            jfgMapFontPrintXY(jfgMapGfxCursor(), sub_x, text_y + 6, text_buf);

            depth_delta = (s32)node->depth_z - (s32)nodes[gMod009_frontcleanupmap_data_19].depth_z;
            jfgMapSprintf(text_buf, &gMod009_frontcleanupmap_data_24, depth_delta);
            jfgMapFontPrintXY(jfgMapGfxCursor(), sub_x, text_y + 0x0F, text_buf);
        }
    }
}

void frontMapStepTail(s32 delta_frames, JfgFrontMapState *st) {
    JfgMapSaveGame *game;
    const Wave6bModsMenuJfgMapCharSave *char_save;
    JfgMapPlanet *sorted_planets[JFG_MAP_PLANET_COUNT];
    JfgMapFrontObjectSlot *cur_objs = jfgMapCurrentObjects();
    f32 prev_cam_x;
    f32 prev_cam_y;
    s32 i;

    if (st == NULL) {
        return;
    }

    game = jfgMapStateGetGame(st);
    prev_cam_x = jfgMapStateGetPrevCamX(st);
    prev_cam_y = jfgMapStateGetPrevCamY(st);
    char_save = &game->chars[gMod009_frontcleanupmap_data_21];

    frontMapUpdateAndSortPlanets(delta_frames, char_save, sorted_planets);

    for (i = 0; i < JFG_MAP_PLANET_COUNT; i++) {
        JfgMapPlanet *planet = sorted_planets[i];

        frontcleanupmap_step_2(planet, delta_frames);
        if (planet->unlocked != 0U) {
            camStandardOrtho(jfgMapGfxCursor(), jfgMapMtxCursor());
            frontcleanupmap_step_4(planet);
        }
    }

    frontMapDrawGridAndEdges();
    frontMapDrawNodeMarkers();
    frontMapDrawLabels();

    frontcleanupmap_step_8();
    camSetView(jfgMapGfxCursor(), NULL);
    camStandardPersp(jfgMapGfxCursor(), jfgMapMtxCursor());
    frontcleanupmap_step_5(delta_frames);
    rcpClearZBuffer(
        jfgMapGfxCursor(),
        JFG_MAP_SCREEN_W,
        JFG_MAP_SCREEN_H,
        0,
        0,
        JFG_MAP_SCREEN_W - 1,
        JFG_MAP_SCREEN_H - 1
    );
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MAP_FOV_DEG, 1);
    camStandardPersp(jfgMapGfxCursor(), jfgMapMtxCursor());
    frontDrawObj(0x13);
    frontDrawObj(0x20);
    camSetFOV(JFG_MAP_FOV_DEG, 1);
    starfieldMove(
        0.5f - (gMod009_frontcleanupmap_bss_10 - prev_cam_x),
        gMod009_frontcleanupmap_bss_11 - prev_cam_y,
        0.0f,
        delta_frames
    );

    cur_objs[0x10].rot_x = (s16)(cur_objs[0x10].rot_x + (delta_frames << 8));
    cur_objs[0x11].rot_x = (s16)(cur_objs[0x11].rot_x + (delta_frames << 7));
    cur_objs[0x12].rot_x = (s16)(cur_objs[0x12].rot_x - (delta_frames * 0xA0));
    cur_objs[0x0E].rot_x = (s16)(cur_objs[0x0E].rot_x + (delta_frames << 8));
    cur_objs[0x2C].rot_x = (s16)(cur_objs[0x2C].rot_x + (delta_frames << 7));
    cur_objs[0x0F].rot_x = (s16)(cur_objs[0x0F].rot_x + (delta_frames << 8));
    cur_objs[0x14].rot_x = (s16)(cur_objs[0x14].rot_x + (delta_frames << 8));
    cur_objs[0x2B].rot_x = (s16)(cur_objs[0x2B].rot_x + (delta_frames << 8));
    cur_objs[0x2B].rot_y = (s16)(cur_objs[0x2B].rot_y + (delta_frames << 5));

    if (gMod009_frontcleanupmap_bss_22 == 1) {
        if ((joyGetPressed(gMod009_frontcleanupmap_bss_23) & JFG_MAP_BTN_PAUSE) != 0U) {
            pauseSetScreen(1);
            gMod009_frontcleanupmap_bss_24 = 1;
        }
    }
}
