/* World map controller, input navigation, camera smoothing, and node selection. */

#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b01.h"

void frontMapCleanupWorldIcons(void) {
    freeFrontEndList(jfgMapWorldIconListPtr());
}

static void frontMapHandleConfirm(JfgMapSaveGame *game) {
    Wave6bModsMenuJfgMapCharSave *char_save = &game->chars[gMod009_frontcleanupmap_data_21];
    const JfgMapNode *nodes = jfgMapNodes();
    const JfgMapNode *selected = &nodes[gMod009_frontcleanupmap_data_19];
    u8 world_id = selected->world_id;
    s32 level_id = JFG_MAP_SENTINEL_S16;
    s32 entrance_id = 0;

    if (((char_save->unlock_mask_64 & (u16)(1U << world_id)) == 0U) && (allLevelCheat == 0U)) {
        return;
    }

    amSndPlay((s32)JFG_MAP_SFX_CONFIRM, NULL);
    if (char_save->status_71 == world_id) {
        amTuneStop();
        mainResetRegion();
        world_id = selected->world_id;
    }

    if ((char_save->status_71 == world_id) && (gMod009_frontcleanupmap_bss_22 == 1)) {
        level_id = (s32)(char_save->level_packed_74 >> 5);
        entrance_id = (s32)(char_save->level_packed_74 & 0x1FU);
    } else {
        const JfgMapLevelEntry *level_table = jfgMapLevelTable();
        s32 i;

        for (i = 0; level_table[i].world_id != JFG_MAP_SENTINEL_S16; i++) {
            if ((s32)level_table[i].world_id == (s32)world_id) {
                level_id = (s32)level_table[i].level_ids[gMod009_frontcleanupmap_data_21];
                entrance_id = 0;
                break;
            }
        }
    }

    if (level_id != JFG_MAP_SENTINEL_S16) {
        s32 restart_pt;

        if ((levelGetRegionNo(level_id) != 0U) ||
            (level_id != (s32)(char_save->level_packed_74 >> 5))) {
            char_save->level_packed_04 &= (u16)~0x1FU;
        }

        restart_pt = (s32)(char_save->level_packed_04 & 0x1FU);
        mainValidateRestart(&level_id, &entrance_id, &restart_pt);
        char_save->level_packed_04 = (u16)((char_save->level_packed_04 & (u16)~0x1FU) |
            (u16)(restart_pt & 0x1F));

        if (gMod009_frontcleanupmap_bss_22 == 1) {
            s32 char_id = gMod009_frontcleanupmap_data_21;

            if ((char_id & 3) == 3) {
                char_id = (s32)(u8)racingCharacter;
                gMod009_frontcleanupmap_data_21 = char_id;
            }
            pauseSetNewLevel(level_id, char_id, entrance_id, JFG_MAP_EXIT_TRANSITION);
        } else {
            mainChangeLevel(level_id, gMod009_frontcleanupmap_data_21, 0, JFG_MAP_EXIT_TRANSITION, 1, 0);
        }
    }
}

static void frontMapHandleNavigation(s32 move_left, s32 move_right, s32 move_down, s32 move_up) {
    const JfgMapNode *nodes = jfgMapNodes();
    const JfgMapEdge *edges = jfgMapEdges();
    u32 cur_node = (u32)gMod009_frontcleanupmap_data_19;
    s32 target_node = 0;
    s32 found = 0;
    s32 i;

    for (i = 0; (edges[i].from_node != JFG_MAP_SENTINEL_U8) && (found == 0); i++) {
        const JfgMapEdge *edge = &edges[i];

        if ((u32)edge->from_node == cur_node) {
            if ((nodes[edge->to_node].unlocked != 0U) &&
                (nodes[edge->from_node].unlocked != 0U) &&
                (((move_left != 0) && (edge->dir_fwd == 0U)) ||
                 ((move_right != 0) && (edge->dir_fwd == 1U)) ||
                 ((move_up != 0) && (edge->dir_fwd == 3U)) ||
                 ((move_down != 0) && (edge->dir_fwd == 2U)))) {
                target_node = (s32)edge->to_node;
                found = 1;
            }
        }

        if ((found == 0) && ((u32)edge->to_node == cur_node)) {
            if ((nodes[edge->to_node].unlocked != 0U) &&
                (nodes[edge->from_node].unlocked != 0U) &&
                (((move_left != 0) && (edge->dir_rev == 0U)) ||
                 ((move_right != 0) && (edge->dir_rev == 1U)) ||
                 ((move_up != 0) && (edge->dir_rev == 3U)) ||
                 ((move_down != 0) && (edge->dir_rev == 2U)))) {
                target_node = (s32)edge->from_node;
                found = 1;
            }
        }
    }

    if (found != 0) {
        amSndPlay((s32)JFG_MAP_SFX_SELECT, NULL);
        frontcleanupmap_step_1(target_node);
    } else if ((move_left != 0) || (move_right != 0) || (move_down != 0) || (move_up != 0)) {
        amSndPlay((s32)JFG_MAP_SFX_BLOCKED, NULL);
    }
}

static void frontMapUpdateCamera(s32 delta_frames) {
    const JfgMapNode *nodes = jfgMapNodes();
    s32 selected_idx = gMod009_frontcleanupmap_data_19;

    if (gMod009_frontcleanupmap_bss_16 != 0) {
        gMod009_frontcleanupmap_bss_16 -= delta_frames;
        if (gMod009_frontcleanupmap_bss_16 < 0) {
            gMod009_frontcleanupmap_bss_16 = 0;
        }
    } else if (delta_frames > 0) {
        f32 target_x = gMod009_frontcleanupmap_bss_12;
        f32 target_y = gMod009_frontcleanupmap_bss_13 - JFG_MAP_HALF_H_F;
        f32 target_z = nodes[selected_idx].focus_x_off;
        s32 rem = delta_frames & 3;
        s32 i = 0;

        if (rem != 0) {
            do {
                i += 1;
                gMod009_frontcleanupmap_bss_10 +=
                    (target_x - gMod009_frontcleanupmap_bss_10) * JFG_MAP_LERP_RATE;
                gMod009_frontcleanupmap_bss_11 +=
                    (target_y - gMod009_frontcleanupmap_bss_11) * JFG_MAP_LERP_RATE;
                gMod009_frontcleanupmap_bss_17 +=
                    (target_z - gMod009_frontcleanupmap_bss_17) * gMod009_frontcleanupmap_data_25;
            } while (i != rem);
        }

        for (; i < delta_frames; i += 4) {
            gMod009_frontcleanupmap_bss_10 +=
                (target_x - gMod009_frontcleanupmap_bss_10) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_11 +=
                (target_y - gMod009_frontcleanupmap_bss_11) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_17 +=
                (target_z - gMod009_frontcleanupmap_bss_17) * gMod009_frontcleanupmap_data_26;

            gMod009_frontcleanupmap_bss_10 +=
                (target_x - gMod009_frontcleanupmap_bss_10) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_11 +=
                (target_y - gMod009_frontcleanupmap_bss_11) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_17 +=
                (target_z - gMod009_frontcleanupmap_bss_17) * gMod009_frontcleanupmap_data_27;

            gMod009_frontcleanupmap_bss_10 +=
                (target_x - gMod009_frontcleanupmap_bss_10) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_11 +=
                (target_y - gMod009_frontcleanupmap_bss_11) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_17 +=
                (target_z - gMod009_frontcleanupmap_bss_17) * gMod009_frontcleanupmap_data_28;

            gMod009_frontcleanupmap_bss_10 +=
                (target_x - gMod009_frontcleanupmap_bss_10) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_11 +=
                (target_y - gMod009_frontcleanupmap_bss_11) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_17 +=
                (target_z - gMod009_frontcleanupmap_bss_17) * gMod009_frontcleanupmap_data_29;
        }
    }

    if (delta_frames > 0) {
        f32 dest_x = gMod009_frontcleanupmap_bss_14;
        f32 dest_y = gMod009_frontcleanupmap_bss_15;
        s32 dest_depth = (s32)nodes[selected_idx].depth_z;
        s32 i;

        for (i = 0; i < delta_frames; i++) {
            gMod009_frontcleanupmap_bss_21 +=
                (dest_depth - gMod009_frontcleanupmap_bss_21) >> 3;
            gMod009_frontcleanupmap_bss_12 +=
                (dest_x - gMod009_frontcleanupmap_bss_12) * JFG_MAP_LERP_RATE;
            gMod009_frontcleanupmap_bss_13 +=
                (dest_y - gMod009_frontcleanupmap_bss_13) * JFG_MAP_LERP_RATE;
        }
    }
}

void frontMap(s32 delta_frames) {
    JfgMapSaveGame *game;
    Wave6bModsMenuJfgMapCharSave *char_save;
    JfgMapNode *nodes = jfgMapNodes();
    const JfgMapDotCoord *dots = jfgMapDotCoords();
    JfgMapSpriteObj dot_sprite;
    JfgFrontMapState tail_state;
    f32 prev_cam_x;
    f32 prev_cam_y;
    s32 move_left = 0;
    s32 move_right = 0;
    s32 move_down = 0;
    s32 move_up = 0;
    s32 i;

    if (gMod009_frontcleanupmap_data_18 == 0) {
        return;
    }

    game = jfgMapGetSaveGame();
    objGetPlayerNo(0);

    if (((joyGetPressed(gMod009_frontcleanupmap_bss_23) & JFG_MAP_BTN_CONFIRM) != 0U) &&
        (gMod009_frontcleanupmap_bss_24 == 0)) {
        frontMapHandleConfirm(game);
    }

    prev_cam_x = gMod009_frontcleanupmap_bss_10;
    prev_cam_y = gMod009_frontcleanupmap_bss_11;

    rcpClearScreen(jfgMapGfxCursor(), jfgMapAddrWord(&frontmtx), 0);
    pauseClearScreen();
    texDPInit(jfgMapGfxCursor());
    jfgMapEmitGfxCmd(0xBC000002U, 0U);
    jfgMapEmitGfxCmd(0xB6000000U, 0x00001001U);
    jfgMapEmitGfxCmd(0xF8000000U, 0xFFFFFFFFU);
    jfgMapEmitGfxCmd(0xBC000008U, 0x64009867U);
    jfgMapEmitGfxCmd(0xE7000000U, 0U);
    camSetNo(0);
    camSetView(jfgMapGfxCursor(), NULL);
    camSetFOV(JFG_MAP_FOV_DEG, 1);

    if (gMod009_frontcleanupmap_bss_24 == 0) {
        s32 port = gMod009_frontcleanupmap_bss_23;
        s32 joy_x = (s32)jfgMapJoyDx(port);
        s32 joy_y = (s32)jfgMapJoyDy(port);

        if (joy_x < -JFG_MAP_JOY_THRESHOLD) {
            move_left = 1;
        } else if (joy_x > JFG_MAP_JOY_THRESHOLD) {
            move_right = 1;
        }

        if (joy_y < -JFG_MAP_JOY_THRESHOLD) {
            move_up = 1;
        } else if (joy_y > JFG_MAP_JOY_THRESHOLD) {
            move_down = 1;
        }
    }

    if (gMod009_frontcleanupmap_bss_16 == 0) {
        frontMapHandleNavigation(move_left, move_right, move_down, move_up);
    }

    frontMapUpdateCamera(delta_frames);

    camStandardPersp(jfgMapGfxCursor(), jfgMapMtxCursor());
    dot_sprite.rot_x = 0;
    dot_sprite.rot_y = 0;
    dot_sprite.rot_z = 0;
    dot_sprite.pos.z = 0.0f;
    dot_sprite.sprite_param = 0.0f;
    dot_sprite.scale = 0.5f;

    texDPInit(jfgMapGfxCursor());
    jfgMapEmitGfxCmd(0xE7000000U, 0U);
    jfgMapEmitGfxCmd(0xFA000000U, 0xFFFFFFFFU);

    for (i = 0; dots[i].x != JFG_MAP_SENTINEL_S16; i++) {
        dot_sprite.pos.x = (f32)dots[i].x - (gMod009_frontcleanupmap_bss_10 * 0.75f);
        dot_sprite.pos.y = JFG_MAP_HALF_H_F - ((f32)dots[i].y - (gMod009_frontcleanupmap_bss_11 * 0.75f));
        camDo2DSprite(
            jfgMapGfxCursor(),
            jfgMapMtxCursorS32(),
            jfgMapVtxCursor(),
            &dot_sprite,
            jfgMapGetFrontendAsset(JFG_MAP_DOT_SPRITE_INDEX),
            5,
            0xFFU
        );
    }

    starfieldDrawSP(jfgMapGfxCursor(), JFG_MAP_STARFIELD_RADIUS);
    camStandardPersp(jfgMapGfxCursor(), jfgMapMtxCursor());

    char_save = &game->chars[gMod009_frontcleanupmap_data_21];
    for (i = 0; nodes[i].node_type != JFG_MAP_SENTINEL_U8; i++) {
        if (((char_save->unlock_mask_64 & (u16)(1U << nodes[i].world_id)) != 0U) ||
            (allLevelCheat != 0U)) {
            nodes[i].unlocked = 1U;
        } else {
            nodes[i].unlocked = 0U;
        }

        if ((nodes[i].world_id == 1U) && (mainGetGameFlag(JFG_MAP_FLAG_HIDE_PLANET1) != 0)) {
            nodes[i].unlocked = 0U;
        }

        if ((nodes[i].node_type == 1U) && (nodes[i].unlocked != 0U)) {
            frontcleanupmap_step_7(nodes[i].target_idx);
        }
    }

    texDPInit(jfgMapGfxCursor());
    jfgMapStateSetHandoff(&tail_state, game, prev_cam_x, prev_cam_y);
    frontMapStepTail(delta_frames, &tail_state);
}

void frontcleanupmap_step_1(s32 node_idx) {
    const JfgMapNode *nodes = jfgMapNodes();
    const JfgMapNode *node = &nodes[node_idx];

    gMod009_frontcleanupmap_data_19 = node_idx;
    if (node->node_type == 0U) {
        const JfgMapPlanet *planets = jfgMapPlanets();
        const JfgMapPlanet *planet = &planets[node->target_idx];

        gMod009_frontcleanupmap_bss_14 = (f32)planet->pos_x;
        gMod009_frontcleanupmap_bss_15 = (f32)planet->pos_y;
    } else {
        const JfgMapFrontObjectSlot *cur_objs = jfgMapCurrentObjects();
        const JfgMapFrontObjectSlot *obj_slot = &cur_objs[node->target_idx];

        gMod009_frontcleanupmap_bss_14 = obj_slot->pos.x;
        gMod009_frontcleanupmap_bss_15 = obj_slot->pos.y;
    }

    if (gMod009_frontcleanupmap_bss_16 == 0) {
        gMod009_frontcleanupmap_bss_16 = JFG_MAP_CONFIRM_DELAY_FRAMES;
    }
}
