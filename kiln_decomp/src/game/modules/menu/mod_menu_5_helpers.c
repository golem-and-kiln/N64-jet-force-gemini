/* Jet Force Gemini modules/menu module (mod_menu_5_helpers): podium rendering, character cycling, health screen, and ship screen initialization. */

#include <stdio.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b08.h"

OpaquePtr frontGetSelectableCharacter(s32 current_char, s32 step) {
    s32 char_idx = current_char;

    for (;;) {
        char_idx += step;
        if (char_idx < 0) {
            char_idx = JFG_MENU_CHAR_COUNT - 1;
        } else if (char_idx >= JFG_MENU_CHAR_COUNT) {
            char_idx = 0;
        }

        if (mainGetGameFlag(char_idx) == 0) {
            continue;
        }
        if (mainGetGameFlag(char_idx + JFG_MENU_FLAG_CHAR_DISABLED_BASE) != 0) {
            continue;
        }

        return jfgMenuCharIdAsOpaque(char_idx);
    }
}

void frontmenupodiumgettiltlist_step_7(s32 slot_idx, s8 step_count) {
    Wave6bModsMenuJfgMenuObjectV2 *podium_root = jfgMenuFrontAssetObj(JFG_MENU_ASSET_PODIUM_ROOT);
    Wave6bModsMenuJfgMenuModelInst *root_model = podium_root->models[0];
    const Mtx44 *src_mtx_buf = root_model->mtx_bufs[root_model->active_buf_idx];
    u16 mtx_idx = root_model->model_data->parts[slot_idx].mtx_idx;
    const f32 *src_mtx = &src_mtx_buf[mtx_idx].m[0][0];
    f32 *podium_elevs = jfgMenuPodiumElevs();
    f32 target_elev = 0.0f;
    Mtx44 mtx;
    f32 *dst_mtx = &mtx.m[0][0];
    Wave6bModsMenuJfgMenuObjectV2 *podium_obj;
    Wave6bModsMenuJfgMenuModelInst *model_inst;
    s32 i;

    if (slot_idx == (s32)jfgMenuGetPodiumSelectedB()) {
        target_elev = JFG_MENU_PODIUM_TARGET_B_ELEV;
    } else if (slot_idx == (s32)jfgMenuGetPodiumSelectedA()) {
        target_elev = JFG_MENU_PODIUM_TARGET_A_ELEV;
    }

    if (step_count > 0) {
        for (i = 0; i < (s32)step_count; i++) {
            podium_elevs[slot_idx] += (target_elev - podium_elevs[slot_idx]) * JFG_MENU_PODIUM_ELEV_LERP;
        }
    }

    for (i = 0; i < 16; i++) {
        if (i == 15) {
            dst_mtx[i] = 1.0f;
        } else if ((i & 3) == 3) {
            dst_mtx[i] = 0.0f;
        } else {
            dst_mtx[i] = src_mtx[i];
        }
    }

    podium_obj = jfgMenuPodiumObjects()[slot_idx];
    model_inst = podium_obj->models[podium_obj->model_idx];
    if (model_inst != NULL) {
        JfgMenuModelData *model_data = model_inst->model_data;
        u8 tex_frame = jfgMenuPodiumSlotDescs()[slot_idx].tex_frame;
        u8 vtx_rgb = JFG_MENU_VTX_DIM_RGB;
        JfgMenuVertex *vertices = model_inst->vertices;
        s32 vtx_count = (s32)model_data->vertex_count;
        OpaquePtr tex_offsets;
        f32 scale;
        u32 mtx_seg0;

        modSetTextureFrame(model_inst, 0, (s16)((s32)tex_frame << 8));

        if (slot_idx == (s32)jfgMenuGetPodiumSelectedA()) {
            vtx_rgb = JFG_MENU_VTX_HIGHLIGHT_RGB;
        }

        for (i = 0; i < vtx_count; i++) {
            vertices[i].r = vtx_rgb;
            vertices[i].g = vtx_rgb;
            vertices[i].b = vtx_rgb;
        }

        model_inst->anim_reset_flag = step_count;
        if (model_inst->anim_reset_flag != 0) {
            jfgMenuLightObject(podium_obj, model_inst, podium_root->light_data, &mtx);
            model_data = model_inst->model_data;
            if (model_data->has_anim_textures != 0) {
                objAnimTextures(podium_root, model_data, model_inst, (s32)model_inst->anim_reset_flag);
            }
            model_inst->anim_reset_flag = 0;
        }

        if (model_inst->model_data->has_anim_textures != 0) {
            tex_offsets = model_inst->tex_frame_ptrs[model_inst->active_buf_idx];
        } else {
            tex_offsets = &NullTextureOffsets;
        }

        mtx.m[3][0] = root_model->part_offsets[slot_idx].x;
        mtx.m[3][1] = root_model->part_offsets[slot_idx].y;
        mtx.m[3][2] = podium_elevs[slot_idx] + root_model->part_offsets[slot_idx].z;
        if (slot_idx == (s32)jfgMenuGetPodiumSelectedB()) {
            if ((slot_idx & 1) != 0) {
                mtx.m[3][0] -= jfgMenuGetPodiumWobbleX();
            } else {
                mtx.m[3][0] += jfgMenuGetPodiumWobbleX();
            }
        }

        scale = jfgMenuGetPodiumScale();
        matrixScale(scale, scale, scale, &mtx);
        jfgMenuPushFloatModelMtx(&mtx);

        mtx_seg0 = jfgMenuKseg0ToSeg0(model_inst->mtx_bufs[model_inst->active_buf_idx]);
        jfgMenuEmitGfxCmd((mtx_seg0 & JFG_MENU_SEG0_ADDR_MASK) | JFG_MENU_DL_CMD_VTX,
                          jfgMenuKseg0ToSeg0(model_inst->vertices));
        jfgMenuEmitGfxCmd(JFG_MENU_DL_CMD_TEX_OFFSETS, jfgMenuKseg0ToSeg0(tex_offsets));
        jfgMenuEmitGfxCmd(JFG_MENU_DL_CMD_CALL_DL, jfgMenuWordKseg0ToSeg0(model_inst->model_data->dl_addr));
        jfgMenuEmitGfxCmd(JFG_MENU_DL_CMD_END_VTX, 0U);

        jfgMenuRestoreModelMtx();
        jfgMenuTexDPInit();
    }
}

s32 frontMenuPodiumGetTiltList(void) {
    return jfgMenuAddrAsS32(&gMod018_frontmenupodiumgettiltli_bss_1);
}

void frontmenupodiumgettiltlist_step_8(f32 delta_time, s32 start_slot_idx) {
    JfgMenuFrontSlot *slots = jfgMenuCurrentObjects();

    if (gMod018_frontmenupodiumgettiltli_bss_4 == 0) {
        f32 slide_step = delta_time * JFG_MENU_PODIUM_SLIDE_SPEED;
        JfgMenuFrontSlot *left_slot = &slots[start_slot_idx];
        JfgMenuFrontSlot *right_slot = &slots[start_slot_idx + 1];
        JfgMenuFrontSlot *bottom_slot = &slots[start_slot_idx + 2];
        JfgMenuFrontSlot *top_slot = &slots[start_slot_idx + 3];

        left_slot->pos.x += slide_step;
        if (left_slot->pos.x > 0.0f) {
            left_slot->pos.x = 0.0f;
        }

        right_slot->pos.x -= slide_step;
        if (right_slot->pos.x < 0.0f) {
            right_slot->pos.x = 0.0f;

            bottom_slot->pos.y += slide_step;
            if (bottom_slot->pos.y > 0.0f) {
                bottom_slot->pos.y = 0.0f;
            }

            top_slot->pos.y -= slide_step;
            if (top_slot->pos.y < 0.0f) {
                top_slot->pos.y = 0.0f;
                gMod018_frontmenupodiumgettiltli_bss_4 = 1;
            }
        }
    }

    if (gMod018_frontmenupodiumgettiltli_bss_4 != 0) {
        s32 slot_offset;

        for (slot_offset = 0; slot_offset < JFG_MENU_PODIUM_FRAME_SLOT_COUNT; slot_offset++) {
            s16 def_idx = slots[start_slot_idx + slot_offset].def_idx;
            Wave6bModsMenuJfgMenuObjectV2 *obj = jfgMenuFrontAssetObj((s32)def_idx);
            Wave6bModsMenuJfgMenuModelInst *model_inst = obj->models[0];
            JfgMenuModelData *model_data = model_inst->model_data;
            s16 *tex_frames = model_inst->tex_frame_ptrs[model_inst->active_buf_idx];
            JfgMenuTexSlotAnim *tex_slot = model_inst->tex_slots;
            s32 tex_count = (s32)model_data->tex_anim_count;
            s32 tex_i;

            for (tex_i = 0; tex_i < tex_count; tex_i++) {
                JfgMenuTexHeader *tex_hdr = model_data->tex_entries[tex_slot->flags_and_tex_idx & 0xFF].tex;

                if (((u16)tex_hdr->flags_06 & JFG_MENU_TEX_FLAGS_ACTIVE_BIT) != 0U) {
                    tex_slot->frame_a = JFG_MENU_TEX_FRAME_STEP;
                    if (tex_slot->frame_b >= 0) {
                        s16 next_frame = JFG_MENU_TEX_FRAME_2X;
                        if ((s32)tex_hdr->anim_limit <= JFG_MENU_TEX_FRAME_2X) {
                            next_frame = JFG_MENU_TEX_FRAME_STEP;
                        }
                        tex_slot->frame_b = next_frame;
                    }
                }

                *tex_frames++ = (s16)((tex_slot->frame_a >> 8) * tex_hdr->frame_stride);
                if (tex_slot->frame_b >= 0) {
                    *tex_frames++ = (s16)((tex_slot->frame_b >> 8) * tex_hdr->frame_stride);
                }
                tex_slot++;
            }
        }
    }
}

void healthScreenInit(void) {
    JfgMenuFrontSlot *slots = jfgMenuCurrentObjects();
    Wave6bModsMenuJfgMenuObjectV2 *player_obj;
    s32 char_idx;

    loadFrontEndList(jfgMenuFrontEndList(&gMod018_frontmenupodiumgettiltli_data_19));
    setupFrontEndList(jfgMenuFrontEndList(&gMod018_frontmenupodiumgettiltli_data_20));
    gMod018_frontmenupodiumgettiltli_bss_4 = 0;

    objAnimSetMove(jfgMenuFrontAssetObj(JFG_MENU_ASSET_HEALTH_BAR), 0, 0.0f);
    objAnimSetMove(jfgMenuFrontAssetObj(JFG_MENU_ASSET_GEMINI_ICON), 0, 0.0f);

    player_obj = jfgMenuPlayerObj(0);
    char_idx = (s32)frontmenupodiumgettiltlist_step_6(player_obj->char_data);
    loadFrontEndList(&jfgMenuHealthCharLists()[char_idx].list_item);

    slots[JFG_MENU_OBJ_SLOT_HEALTH_BG].def_idx = JFG_MENU_OBJ_SLOT_HEALTH_BG + 0x70;
    slots[JFG_MENU_OBJ_SLOT_HEALTH_BADGE].def_idx = jfgMenuHealthCharLists()[char_idx].badge_def_idx;

    *jfgMenuHealthAnimTimer() = 0;
    *jfgMenuHealthShownPips() = 0;
    gMod018_frontmenupodiumgettiltli_bss_70 = 0;
}

void healthScreenCleanup(void) {
    Wave6bModsMenuJfgMenuObjectV2 *player_obj = jfgMenuPlayerObj(0);
    s32 char_idx = (s32)frontmenupodiumgettiltlist_step_6(player_obj->char_data);

    freeFrontEndList(jfgMenuFrontEndList(&gMod018_frontmenupodiumgettiltli_data_19));
    freeFrontEndList(&jfgMenuHealthCharLists()[char_idx].list_item);
}

void healthScreen(s32 frame_delta) {
    JfgMenuFrontSlot *slots = jfgMenuCurrentObjects();
    Wave6bModsMenuJfgMenuObjectV2 *player_obj;
    BytePtr char_data;
    s32 char_idx;
    JfgMenuCharProfile *char_profile;
    s32 cur_health;
    s32 max_health_units;
    s32 bar_capacity;
    s32 rem_pips;
    s32 full_bars;
    s32 display_pips;
    s32 display_bars;
    s16 *anim_timer_ptr = jfgMenuHealthAnimTimer();
    s8 *shown_pips_ptr = jfgMenuHealthShownPips();
    s16 anim_timer;
    s8 prev_pips;
    Wave6bModsMenuJfgMenuObjectV2 *gemini_obj;
    Wave6bModsMenuJfgMenuModelInst *gemini_model;
    Wave6bModsMenuJfgMenuObjectV2 *health_obj;
    Wave6bModsMenuJfgMenuModelInst *health_model;
    const s8 *gemini_tex_slots = jfgMenuGeminiTexSlots();
    s16 rot_delta;
    s32 tier;
    s32 i;
    char text_buf[64];

    frontmenupodiumgettiltlist_step_1();

    player_obj = jfgMenuPlayerObj(0);
    char_data = player_obj->char_data;
    char_idx = (s32)frontmenupodiumgettiltlist_step_6(char_data);
    char_profile = mainGetGameCharacter((s32)(s8)char_data[0], char_idx);

    cur_health = (s32)(char_profile->health_q8 >> 8);
    max_health_units = (s32)char_profile->max_health_units;

    rot_delta = (s16)(frame_delta << 8);
    slots[JFG_MENU_OBJ_SLOT_HEALTH_ICON].rot_x += rot_delta;
    slots[JFG_MENU_OBJ_SLOT_HEALTH_FRAME].rot_x -= rot_delta;

    gemini_obj = jfgMenuFrontAssetObj(JFG_MENU_ASSET_GEMINI_ICON);
    gemini_model = gemini_obj->models[0];
    gemini_model->anim_reset_flag = (s8)frame_delta;

    bar_capacity = max_health_units + 1;
    rem_pips = cur_health % bar_capacity;
    full_bars = cur_health / bar_capacity;
    display_pips = rem_pips;
    display_bars = full_bars;

    anim_timer = *anim_timer_ptr;
    if (anim_timer < JFG_MENU_HEALTH_ANIM_LIMIT) {
        if (rem_pips == 0 && anim_timer < JFG_MENU_HEALTH_PHASE2_START) {
            *anim_timer_ptr = JFG_MENU_HEALTH_PHASE2_START;
        } else {
            *anim_timer_ptr = (s16)(anim_timer + frame_delta);
        }
    }

    prev_pips = *shown_pips_ptr;
    if (rem_pips != (s32)prev_pips) {
        s32 timer_pips = (s32)*anim_timer_ptr / JFG_MENU_HEALTH_STEP_FRAMES;
        if (timer_pips < rem_pips) {
            display_pips = timer_pips;
        } else {
            *anim_timer_ptr = JFG_MENU_HEALTH_PHASE2_START;
        }
    }

    if ((s32)prev_pips < display_pips) {
        amSndPlay(JFG_MENU_SFX_HEALTH_PIP, NULL);
    }

    anim_timer = *anim_timer_ptr;
    *shown_pips_ptr = (s8)display_pips;

    if (anim_timer >= JFG_MENU_HEALTH_PHASE2_MIN) {
        if (full_bars != (s32)gMod018_frontmenupodiumgettiltli_bss_70) {
            s32 timer_bars = ((s32)anim_timer - JFG_MENU_HEALTH_PHASE2_START) / JFG_MENU_HEALTH_STEP_FRAMES;
            if (timer_bars < full_bars) {
                display_bars = timer_bars;
            }
        }
        if (display_bars == full_bars) {
            *anim_timer_ptr = JFG_MENU_HEALTH_ANIM_DONE;
        }
    } else {
        display_bars = 0;
    }

    if ((s32)gMod018_frontmenupodiumgettiltli_bss_70 < display_bars) {
        amSndPlay(JFG_MENU_SFX_HEALTH_BAR, NULL);
    }

    gMod018_frontmenupodiumgettiltli_bss_70 = (s8)display_bars;
    modSetTextureFrame(gemini_model, 0, (s16)((4 - display_bars) << 8));

    for (i = 0; i < JFG_MENU_HEALTH_GEMINI_SLOTS; i++) {
        if (display_bars != 0) {
            modSetTextureFrame(gemini_model, (s32)gemini_tex_slots[i], 0);
            display_bars--;
        } else {
            modSetTextureFrame(gemini_model, (s32)gemini_tex_slots[i], JFG_MENU_TEX_FRAME_STEP);
        }
    }

    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MENU_HEALTH_FOV, 1);
    jfgMenuStandardPersp();
    frontDrawObj(JFG_MENU_OBJ_SLOT_HEALTH_ICON);

    health_obj = jfgMenuFrontAssetObj(JFG_MENU_ASSET_HEALTH_BAR);
    health_model = health_obj->models[0];
    health_model->anim_reset_flag = (s8)frame_delta;

    for (i = 0; i < JFG_MENU_HEALTH_BASE_PIPS; i++) {
        if (display_pips != 0) {
            display_pips--;
            modSetTextureFrame(health_model, i, 0);
        } else {
            modSetTextureFrame(health_model, i, JFG_MENU_TEX_FRAME_STEP);
        }
    }

    if (max_health_units >= JFG_MENU_HEALTH_BASE_PIPS + 1) {
        for (i = JFG_MENU_HEALTH_BASE_PIPS; i != max_health_units; i++) {
            Wave6bModsMenuJfgMenuModelInst *cell_model;

            health_obj->model_idx++;
            cell_model = health_obj->models[health_obj->model_idx];
            if (display_pips != 0) {
                display_pips--;
                modSetTextureFrame(cell_model, 0, 0);
            } else {
                modSetTextureFrame(cell_model, 0, JFG_MENU_TEX_FRAME_STEP);
            }
            frontDrawObj(JFG_MENU_OBJ_SLOT_HEALTH_ICON);
        }
    }

    health_obj->model_idx = 0;
    frontDrawObj(JFG_MENU_OBJ_SLOT_HEALTH_FRAME);
    frontDrawObj(JFG_MENU_OBJ_SLOT_HEALTH_BG);
    frontCharBadge(1, (*anim_timer_ptr >= JFG_MENU_HEALTH_ANIM_BADGE_THRESH) ? 1 : 0, frame_delta);

    fontUseFont(2);
    fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, 0xFF);
    jfgMenuFrontPrintXY(JFG_MENU_HEALTH_TEXT_X, JFG_MENU_HEALTH_TEXT_Y,
                        front_text[JFG_MENU_FRONT_TEXT_CHAR_BASE + char_idx]);
    fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, 0xFF);

    tier = cur_health / JFG_MENU_HEALTH_TIER_DIV;
    if (tier >= JFG_MENU_HEALTH_TIER_DIV) {
        tier = JFG_MENU_HEALTH_TIER_MAX;
    }

    sprintf(text_buf, jfgMenuHealthFmtStr(), jfgMenuFrontTextStr(JFG_MENU_FRONT_TEXT_TIER_BASE + tier),
            cur_health, (max_health_units * 5) + 4);
    jfgMenuFrontPrintStr(JFG_MENU_HEALTH_STAT_X, JFG_MENU_HEALTH_STAT_Y, text_buf);

    if ((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_PAD_BACK_MASK) != 0U) {
        pauseSetScreen(1);
    }
}

void shipScreenInit(void) {
    JfgMenuFrontSlot *slots = jfgMenuCurrentObjects();
    const JfgMenuShipDataBlock *ship_data = jfgMenuShipData();
    s32 was_mod_loaded = runlinkIsModuleLoaded(JFG_MENU_SHIP_RUNLINK_MOD_A);
    Wave6bModsMenuJfgMenuObjectV2 *ship_obj;
    Wave6bModsMenuJfgMenuModelInst *ship_model;
    s8 ship_idx;
    s8 part_idx;
    s16 rot_x;
    s16 anim_id;

    gMod018_frontmenupodiumgettiltli_bss_20 = (u8)runlinkIsModuleLoaded(JFG_MENU_SHIP_RUNLINK_MOD_B);
    loadFrontEndList(jfgMenuFrontEndList(&gMod018_frontmenupodiumgettiltli_data_24));
    setupFrontEndList(jfgMenuFrontEndList(&gMod018_frontmenupodiumgettiltli_data_25));
    gMod018_frontmenupodiumgettiltli_bss_4 = 0;

    if (was_mod_loaded == 0) {
        runlinkFreeCode(JFG_MENU_SHIP_RUNLINK_MOD_A);
    }

    frontmenupodiumgettiltlist_step_9();

    *jfgMenuShipCursorIdx() = 0;
    ship_idx = ship_data->ship_order[*jfgMenuShipCursorIdx()];
    ship_obj = jfgMenuFrontAssetObj(JFG_MENU_ASSET_SHIP_MODEL);
    ship_model = ship_obj->models[0];

    *jfgMenuShipSelectedIdx() = ship_idx;
    *jfgMenuShipCurrentIdx() = ship_idx;
    loadFrontEndItem(JFG_MENU_SHIP_ITEM_ID);

    slots[JFG_MENU_OBJ_SLOT_SHIP_ITEM].def_idx = JFG_MENU_SHIP_ITEM_ID;
    part_idx = jfgMenuShipPartIndices()[*jfgMenuShipCurrentIdx()];
    frontmenupodiumgettiltlist_step_10(jfgMenuAddrAsS32(&ship_model->part_offsets[part_idx]));

    slots[JFG_MENU_OBJ_SLOT_SHIP_ITEM].pos.x = 0.0f;
    slots[JFG_MENU_OBJ_SLOT_SHIP_ITEM].pos.y = 0.0f;

    rot_x = ship_data->rot_table[*jfgMenuShipSelectedIdx()].rot_x;
    *jfgMenuShipInitRotX() = rot_x;
    slots[JFG_MENU_OBJ_SLOT_SHIP_BASE].rot_x = rot_x;

    gMod018_frontmenupodiumgettiltli_bss_7 = 0;
    *jfgMenuShipZoom() = jfgMenuGetShipInitZoom();

    anim_id = (s16)ship_data->anim_ids[*jfgMenuShipCurrentIdx()][0];
    *jfgMenuShipAnimId() = anim_id;
    if (anim_id == -1) {
        *jfgMenuShipAnimId() = 0;
        *jfgMenuShipAnimSpeed() = 0.0f;
    } else {
        *jfgMenuShipAnimSpeed() = ship_data->anim_speeds[anim_id];
    }

    objAnimSetMove(ship_obj, (s8)*jfgMenuShipAnimId(), 0.0f);

    gMod018_frontmenupodiumgettiltli_bss_9 = JFG_MENU_SHIP_INIT_TIMER_A;
    *jfgMenuShipScale() = JFG_MENU_SHIP_INIT_SCALE;
    *jfgMenuShipTimerB() = JFG_MENU_SHIP_INIT_TIMER_B;
    *jfgMenuShipState11() = 0;
    *jfgMenuShipState19() = 0;
    gMod018_frontmenupodiumgettiltli_bss_21 = 0;
}
