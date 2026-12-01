/* Screen decompression/drawing, frontend language/asset/input setup, and weather init/free. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b16.h"

s32 *screenLoad(s32 screen_id) {
    const s32 *offsets = jfgSpriteU32AsConstS32Ptr(piRomLoad(JFG_SCREEN_ROM_INDEX_FILE));
    s32 entry_count = 0;
    s32 screen_count;
    s32 offset_start;
    s32 compressed_size;
    OpaquePtr hdr_buf;
    OpaquePtr out_buf = NULL;

    while (offsets[entry_count] != -1) {
        entry_count += 1;
    }

    screen_count = entry_count - 1;
    if (screen_count == 0) {
        /* TODO: binary passes offsets in $a0; game_api.h types mmFree(void). */
        mmFree();
        return jfgSpriteMainExtFallback();
    }

    if ((screen_id < 0) || (screen_id >= screen_count)) {
        screen_id = 0;
    }

    offset_start = offsets[screen_id];
    compressed_size = offsets[screen_id + 1] - offset_start;

    hdr_buf = mmAlloc(JFG_SCREEN_TEMP_HDR_BYTES, JFG_SCREEN_MM_TAG_DEFAULT);
    if (hdr_buf != NULL) {
        s32 uncomp_size;

        /* TODO: game_api.h omits 4th arg (JFG_SCREEN_TEMP_HDR_BYTES) on piRomLoadSection. */
        piRomLoadSection(
            JFG_SCREEN_ROM_DATA_FILE,
            jfgSpriteAddrWord(hdr_buf),
            jfgSpriteWordAsU32Ptr((u32)offset_start)
        );
        uncomp_size = rzipUncompressSize(hdr_buf) + JFG_SCREEN_RZIP_PAD_BYTES;
        /* TODO: binary passes hdr_buf in $a0; game_api.h types mmFree(void). */
        mmFree();

        out_buf = mmAlloc(uncomp_size, JFG_SCREEN_MM_TAG_DEFAULT);
        if (out_buf != NULL) {
            BytePtr raw_tail = (jfgSpriteOpaqueAsBytes(out_buf) + uncomp_size) - compressed_size;
            BytePtr aligned_dst = jfgSpriteAlignDown16(raw_tail);

            /* TODO: game_api.h omits 4th arg (compressed_size) on piRomLoadSection. */
            piRomLoadSection(
                JFG_SCREEN_ROM_DATA_FILE,
                jfgSpriteAddrWord(aligned_dst),
                jfgSpriteWordAsU32Ptr((u32)offset_start)
            );
            rzipUncompress(jfgSpriteAddrWord(aligned_dst), jfgSpriteAddrWord(out_buf));
        }
    }

    /* TODO: binary passes offsets in $a0; game_api.h types mmFree(void). */
    mmFree();
    return jfgSpriteOpaqueAsS32Ptr(out_buf);
}

void screenDraw(BytePtr *dl_cursor, s32 screen_ptr, s32 stretch_mode) {
    BytePtr tex_data = jfgScreenPixelStart(screen_ptr);
    u32 screen_w = 0U;
    u32 screen_h = 0U;
    s32 y_cur;
    s32 dy_fixed;
    s32 x0_q2;
    s32 x1_q2;
    u32 dsdx;
    u32 dtdy;
    s32 row_y;
    u32 strip_dl_addr;

    jfgSpriteViGetCurrentSize(&screen_w, &screen_h);

    if (((screen_w != JFG_SCREEN_STD_WIDTH) || (screen_h != JFG_SCREEN_STD_HEIGHT)) && (stretch_mode != 0)) {
        dy_fixed = (s32)((screen_h << 16) / JFG_SCREEN_STRIP_COUNT);
        x1_q2 = (s32)(screen_w * 4U);
        y_cur = 0;
        x0_q2 = 0;
        dsdx = JFG_SCREEN_STRIDE_FP_X / screen_w;
        dtdy = JFG_SCREEN_STRIDE_FP_Y / screen_h;
        jfgSpriteEmitGfxCmd(dl_cursor, JFG_SCREEN_DL_OP_DL, jfgSpriteDataWordAddr(&gEngineDataVar_331));
    } else {
        y_cur = (s32)((u32)(screen_h - JFG_SCREEN_STD_HEIGHT) << 15);
        x0_q2 = (s32)(screen_w - JFG_SCREEN_STD_WIDTH) * 2;
        dy_fixed = (s32)(JFG_SCREEN_STRIP_ROWS << 16);
        x1_q2 = x0_q2 + (s32)(JFG_SCREEN_STD_WIDTH * 4U);
        dsdx = JFG_SCREEN_UNIT_SCALE;
        dtdy = JFG_SCREEN_UNIT_SCALE;
        jfgSpriteEmitGfxCmd(dl_cursor, JFG_SCREEN_DL_OP_DL, jfgSpriteDataWordAddr(&gEngineDataVar_330));
    }

    strip_dl_addr = jfgSpriteKseg0ToSeg0(&gEngineDataVar_332) + JFG_SCREEN_STRIP_DL_OFFSET;

    for (row_y = 0; row_y != (s32)JFG_SCREEN_STD_HEIGHT; row_y += JFG_SCREEN_STRIP_ROWS) {
        s32 y_next = y_cur + dy_fixed;
        u32 rect_word0 = JFG_SCREEN_DL_OP_TEXRECT
            | (((u32)x1_q2 & 0xFFFU) << 12)
            | ((u32)(y_next >> 14) & 0xFFFU);
        u32 rect_word1 = (((u32)x0_q2 & 0xFFFU) << 12)
            | ((u32)(y_cur >> 14) & 0xFFFU);

        jfgSpriteEmitGfxCmd(dl_cursor, (u32)gEngineDataVar_332, jfgSpriteBytesWord(tex_data));
        tex_data += JFG_SCREEN_STRIP_BYTES;

        jfgSpriteEmitGfxCmd(dl_cursor, JFG_SCREEN_DL_CMD_STRIP_SETUP, strip_dl_addr);
        jfgSpriteEmitGfxCmd(dl_cursor, rect_word0, rect_word1);
        jfgSpriteEmitGfxCmd(dl_cursor, JFG_SCREEN_DL_OP_TEXRECT_COORD, 0U);
        jfgSpriteEmitGfxCmd(dl_cursor, JFG_SCREEN_DL_OP_TEXRECT_FLIP, (dsdx << 16) | (dtdy & 0xFFFFU));

        y_cur = y_next;
    }

    texDPInit(dl_cursor);
}

void setLanguage(s32 lang_id) {
    s32 table_idx;
    s32 offset_start;
    s32 section_size;

    if (gEngineDataVar_341 == NULL) {
        gEngineDataVar_341 = jfgSpriteU32AsS32Ptr(piRomLoad(JFG_LANG_ROM_INDEX_FILE));
    }

    switch ((JfgLanguageCode)lang_id) {
    case JFG_LANG_CODE_1:
        table_idx = 2;
        break;
    case JFG_LANG_CODE_2:
        table_idx = 3;
        break;
    case JFG_LANG_CODE_3:
        table_idx = 4;
        break;
    case JFG_LANG_CODE_4:
        table_idx = 5;
        break;
    default:
        table_idx = 1;
        break;
    }

    offset_start = gEngineDataVar_341[table_idx];
    section_size = gEngineDataVar_341[table_idx + 1] - offset_start;
    (void)section_size;

    if (front_text != NULL) {
        s32 idx;

        /* TODO: game_api.h omits 4th arg (section_size) on piRomLoadSection. */
        piRomLoadSection(
            JFG_LANG_ROM_DATA_FILE,
            jfgSpriteAddrWord(front_text),
            jfgSpriteWordAsU32Ptr((u32)offset_start)
        );

        for (idx = 0; idx < *gEngineDataVar_341; idx += 1) {
            s32 entry = front_text[idx];

            if (entry == -1) {
                front_text[idx] = 0;
            } else {
                front_text[idx] = entry + jfgSpriteAddrWord(front_text);
            }
        }
    }
}

void initFront(void) {
    s32 *poly_slots = jfgFrontPolySlotArray();
    OpaquePtr *asset_ptrs = jfgFrontAssetPtrs();
    u8 *loaded_flags = jfgFrontAssetLoadedFlags();
    const s16 *asset_defs;
    s32 poly_base;
    s32 idx;

    /* TODO: binary stores mmAlloc result to gEngineStateVar_434, then overwrites slots[0..2] from frontpol. */
    poly_slots[0] = jfgSpriteAddrWord(mmAlloc(JFG_FRONT_POLY_ALLOC_BYTES, -1));
    poly_base = (s32)frontpol;
    for (idx = 0; idx < JFG_FRONT_POLY_SLOT_COUNT; idx += 1) {
        poly_base += JFG_FRONT_POLY_SLOT_STRIDE;
        poly_slots[idx] = poly_base;
    }

    front_text = jfgSpriteOpaqueAsS32Ptr(mmAlloc(JFG_FRONT_TEXT_ALLOC_BYTES, -1));
    setLanguage(0);

    for (idx = 0; idx < JFG_FRONT_ASSET_PTR_COUNT; idx += 1) {
        asset_ptrs[idx] = NULL;
    }

    gEngineDataVar_338 = 0U;
    gEngineDataVar_345 = jfgSpriteU32AsS32Ptr(piRomLoad(JFG_FRONT_ASSET_ROM_FILE));
    asset_defs = jfgFrontAssetDefTable();

    gEngineDataVar_346 = 0;
    while (asset_defs[gEngineDataVar_346] != -1) {
        gEngineDataVar_346 += 1;
    }

    gEngineDataVar_347 = 0;
    for (idx = 0; idx < (s32)gEngineDataVar_346; idx += 1) {
        loaded_flags[idx] = 0U;
    }

    playChoice = JFG_FRONT_PLAY_CHOICE_DEFAULT;
    jfgSpriteWriteS8Global(&gEngineStateVar_422, JFG_FRONT_PLAY_CHOICE_DEFAULT);
    jfgSpriteWriteS8Global(&gEngineStateVar_423, JFG_FRONT_PLAY_CHOICE_DEFAULT);
    jfgSpriteWriteS8Global(&gEngineStateVar_424, JFG_FRONT_PLAY_CHOICE_DEFAULT);
}

void render_helper_8(void) {
    s32 player_idx;

    for (player_idx = 0; player_idx < JFG_FRONT_JOY_PLAYERS; player_idx += 1) {
        *jfgFrontJoyPrevSlot(player_idx) = -1;
        *jfgFrontJoyDxRepeatSlot(player_idx) = JFG_FRONT_JOY_REPEAT_INIT;
        *jfgFrontJoyDyRepeatSlot(player_idx) = JFG_FRONT_JOY_REPEAT_NEXT;
    }
}

static void updateFrontStickAxis(s8 raw_val, s8 *axis_out, s8 *repeat_timer, s32 repeat_step) {
    *axis_out = raw_val;
    if (raw_val < JFG_FRONT_JOY_STICK_NEG_THRESH) {
        if (*repeat_timer < 0) {
            *repeat_timer = (s8)(*repeat_timer + repeat_step);
            if (*repeat_timer >= 0) {
                *repeat_timer = -JFG_FRONT_JOY_REPEAT_NEXT;
            } else {
                *axis_out = 0;
            }
        } else {
            *repeat_timer = -JFG_FRONT_JOY_REPEAT_INIT;
        }
    } else if (raw_val >= JFG_FRONT_JOY_STICK_POS_THRESH) {
        if (*repeat_timer > 0) {
            *repeat_timer = (s8)(*repeat_timer - repeat_step);
            if (*repeat_timer <= 0) {
                *repeat_timer = JFG_FRONT_JOY_REPEAT_NEXT;
            } else {
                *axis_out = 0;
            }
        } else {
            *repeat_timer = JFG_FRONT_JOY_REPEAT_INIT;
        }
    } else {
        *axis_out = 0;
        *repeat_timer = 0;
    }
}

void render_helper_9(s32 repeat_step) {
    s32 *held_tbl = jfgFrontJoyHeldTable();
    s32 *pressed_tbl = jfgFrontJoyPressedTable();
    s8 *dx_tbl = jfgFrontJoyDxTable();
    s8 *dy_tbl = jfgFrontJoyDyTable();
    s32 player_idx;

    for (player_idx = 0; player_idx < JFG_FRONT_JOY_PLAYERS; player_idx += 1) {
        s32 *prev_slot = jfgFrontJoyPrevSlot(player_idx);
        s32 buttons = (s32)joyGetButtons(player_idx);

        held_tbl[player_idx] = buttons;
        pressed_tbl[player_idx] = (~(*prev_slot)) & buttons;
        *prev_slot = buttons;

        updateFrontStickAxis(
            (s8)joyGetStickX(player_idx),
            &dx_tbl[player_idx],
            jfgFrontJoyDxRepeatSlot(player_idx),
            repeat_step
        );
        updateFrontStickAxis(
            (s8)joyGetStickY(player_idx),
            &dy_tbl[player_idx],
            jfgFrontJoyDyRepeatSlot(player_idx),
            repeat_step
        );
    }
}

void freeFrontEndList(s16 *item_list) {
    while (*item_list != -1) {
        freeFrontEndItem(*item_list);
        item_list += 1;
    }
}

void freeFrontEndItem(s16 item_id) {
    u8 *loaded_flags = jfgFrontAssetLoadedFlags();

    if (loaded_flags[item_id] != 0U) {
        OpaquePtr *asset_ptrs = jfgFrontAssetPtrs();
        OpaquePtr asset = asset_ptrs[item_id];

        if (asset != NULL) {
            u16 entry = (u16)jfgFrontAssetDefTable()[item_id];

            if ((entry & JFG_FRONT_ASSET_MASK_TYPE) == JFG_FRONT_ASSET_FLAG_TEX) {
                texFreeTexture(asset);
            } else if ((entry & JFG_FRONT_ASSET_FLAG_SPRITE) != 0U) {
                texFreeSprite(asset);
            } else if ((entry & JFG_FRONT_ASSET_FLAG_OBJ) != 0U) {
                objFreeObject(asset);
            } else {
                modFreeModel(jfgSpriteOpaqueAsBytes(asset));
            }
        }

        asset_ptrs[item_id] = NULL;
        loaded_flags[item_id] = 0U;
        gEngineDataVar_347 -= 1;
        objDoFrees();
    }
}

void loadFrontEndList(s16 *item_list) {
    while (*item_list != -1) {
        loadFrontEndItem((s32)*item_list);
        item_list += 1;
    }
}

void loadFrontEndItem(s32 item_id) {
    u8 *loaded_flags = jfgFrontAssetLoadedFlags();

    if (loaded_flags[item_id] == 0U) {
        OpaquePtr *asset_ptrs = jfgFrontAssetPtrs();
        u16 entry = (u16)jfgFrontAssetDefTable()[item_id];
        s32 raw_id = (s32)(entry & JFG_FRONT_ASSET_ID_MASK);
        OpaquePtr loaded_asset;

        if ((entry & JFG_FRONT_ASSET_MASK_TYPE) == JFG_FRONT_ASSET_FLAG_TEX) {
            loaded_asset = texLoadTexture(raw_id);
        } else if ((entry & JFG_FRONT_ASSET_FLAG_SPRITE) != 0U) {
            loaded_asset = texLoadSprite(raw_id, 0);
        } else if ((entry & JFG_FRONT_ASSET_FLAG_OBJ) != 0U) {
            JfgFrontObjSetup setup = {0};
            JfgFrontObjInstance *obj;

            setup.type_id = (s16)raw_id;
            setup.size_flags = JFG_FRONT_OBJ_SETUP_FLAG;
            setup.pos_x = 0;
            setup.pos_y = 0;
            setup.pos_z = 0;
            setup.rot_z = 0;
            setup.rot_y = JFG_FRONT_OBJ_SETUP_ROT_Y;
            setup.rot_x = 0;

            obj = jfgFrontObjFromSetupResult(objSetupObject(&setup.type_id, 0));
            if (obj->def_40->anim_flag_1F > 0) {
                obj->state_6C[0]->mode_0A = JFG_FRONT_OBJ_SUBSTATE_MODE;
            }
            loaded_asset = obj;
        } else {
            loaded_asset = modLoadModel(raw_id, 0);
        }

        asset_ptrs[item_id] = loaded_asset;
        loaded_flags[item_id] = 1U;
        gEngineDataVar_347 += 1;
    }
}

void setupFrontEndList(s16 *item_list) {
    while (*item_list != -1) {
        setupFrontEndObject(*item_list);
        item_list += 1;
    }
}

void setupFrontEndObject(s16 obj_idx) {
    const JfgFrontSlot *src = &jfgFrontDefaultSlots()[obj_idx];
    JfgFrontSlot *dst = &jfgFrontCurrentSlots()[obj_idx];

    dst->rot_x = src->rot_x;
    dst->rot_y = src->rot_y;
    dst->rot_z = src->rot_z;
    dst->def_idx = src->def_idx;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->scale = src->scale;
    dst->extra = src->extra;
    dst->flags_1C = src->flags_1C;
    dst->flags_1D = src->flags_1D;
    dst->flags_1E = src->flags_1E;
    dst->flags_1F = src->flags_1F;
}

void initWeather(void) {
    JfgWeatherConfig *cfg = jfgWeatherConfig();
    JfgWeatherLimits *limits = jfgWeatherLimits();
    u32 *vtx_bufs = jfgWeatherVtxBufWords();
    s32 grid_stride;

    cfg->particle_data_word = 0U;
    cfg->variant_count = 0;
    gEngineDataVar_354 = NULL;
    gEngineStateVar_449 = 0;

    grid_stride = JFG_WEATHER_DEFAULT_GRID * 4;
    gEngineStateVar_453 = JFG_WEATHER_DEFAULT_GRID;
    gEngineStateVar_453 = grid_stride;
    gEngineStateVar_454 = grid_stride >> 1;

    vtx_bufs[0] = 0U;
    vtx_bufs[1] = 0U;
    gEngineDataVar_359 = NULL;
    limits->min_z = JFG_WEATHER_LIMIT_MIN_INIT;
    limits->max_z = JFG_WEATHER_LIMIT_MAX_INIT;

    if (gEngineDataVar_362 == 0U) {
        const s32 *tex_table = jfgSpriteU32AsConstS32Ptr(piRomLoad(JFG_WEATHER_ROM_FILE));

        gEngineDataVar_363 = 0;
        gEngineDataVar_362 = jfgSpriteDataWordAddr(tex_table);
        while (tex_table[gEngineDataVar_363] != -1) {
            gEngineDataVar_363 += 1;
        }
    }

    gEngineStateVar_455 = 0;
}

void setWeatherLimits(s16 limit_a, s16 limit_b) {
    JfgWeatherLimits *limits = jfgWeatherLimits();

    if (limits->max_z < limits->min_z) {
        limits->min_z = limit_a;
        limits->max_z = limit_b;
    } else {
        limits->min_z = limit_b;
        limits->max_z = limit_a;
    }
}

void freeWeather(void) {
    JfgWeatherConfig *cfg = jfgWeatherConfig();
    u32 *vtx_bufs = jfgWeatherVtxBufWords();

    if (gEngineDataVar_359 != NULL) {
        /* TODO: binary passes gEngineDataVar_359 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_359 = NULL;
    }
    if (vtx_bufs[0] != 0U) {
        /* TODO: binary passes vtx_bufs[0] in $a0; game_api.h types mmFree(void). */
        mmFree();
        vtx_bufs[0] = 0U;
    }
    if (vtx_bufs[1] != 0U) {
        /* TODO: binary passes vtx_bufs[1] in $a0; game_api.h types mmFree(void). */
        mmFree();
        vtx_bufs[1] = 0U;
    }
    if (gEngineDataVar_354 != NULL) {
        /* TODO: binary passes gEngineDataVar_354 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_354 = NULL;
    }
    if (cfg->particle_data_word != 0U) {
        /* TODO: binary passes cfg->particle_data_word in $a0; game_api.h types mmFree(void). */
        mmFree();
        cfg->particle_data_word = 0U;
    }
    if (cfg->mode_or_tex_word != 0U) {
        texFreeTexture(jfgSpriteWordAsOpaque(cfg->mode_or_tex_word));
        cfg->mode_or_tex_word = 0U;
    }
    if (gEngineDataVar_360 != NULL) {
        /* TODO: binary passes gEngineDataVar_360 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_360 = NULL;
    }
    if (gEngineDataVar_373 != 0) {
        render_helper_13();
    }
}
