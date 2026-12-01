/* Video buffer swapping, texture cache management, and RDP texture state initialization. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b11.h"

s32 viChangeBuffers(void) {
    return gEngineStateVar_359 != gEngineStateVar_358;
}

void viNoClear(void) {
    gEngineStateVar_360 = 0;
}

s32 viDisplayingScreen0(void) {
    if (otherScreen == jfgScreenPtrFromWord(gEngineDataVar_314)) {
        return 1;
    }
    return 0;
}

void render_helper_1(s32 *buffer, s32 size_bytes) {
    s32 word_count = size_bytes >> 2;
    s32 fill_val = (gEngineDataVar_225 != 0U) ? 0 : -1;
    s32 i;

    for (i = 0; i < word_count; i++) {
        buffer[i] = fill_val;
    }

    osWritebackDCacheAll(0, NULL);
}

s32 * render_helper_2(u32 slot_idx) {
    switch (slot_idx) {
    case 0:
        return &gEngineDataVar_547;
    case 1:
        return &gEngineDataVar_548;
    case 2:
        return &gEngineDataVar_549;
    case 3:
        return &gEngineDataVar_550;
    case 4:
        return &gEngineDataVar_546;
    case 5:
        return &gEngineDataVar_551;
    case 6:
        return &gEngineDataVar_552;
    case 7:
        return &gEngineDataVar_553;
    case 8:
        return &gEngineDataVar_545;
    case 9:
        return &gEngineDataVar_554;
    case 10:
        return &gEngineDataVar_555;
    case 11:
        return &gEngineDataVar_556;
    default:
        return NULL;
    }
}

void render_helper_3(void) {
    s32 **screen_bufs = jfgGetScreenBufferArray();

    otherScreen = screen_bufs[(s32)gEngineStateVar_357];
    gEngineStateVar_357++;

    if (gEngineStateVar_358 != 0) {
        if (gEngineStateVar_357 >= 3) {
            gEngineStateVar_357 = 0;
        }
        extraScreen = jfgScreenWordFromPtr(screen_bufs[(s32)gEngineStateVar_357]);
        if (gEngineStateVar_357 < 2) {
            currentScreen = screen_bufs[(s32)gEngineStateVar_357 + 1];
        } else {
            currentScreen = screen_bufs[0];
        }
        return;
    }

    if (gEngineStateVar_357 >= 2) {
        gEngineStateVar_357 = 0;
    }
    currentScreen = screen_bufs[(s32)gEngineStateVar_357];
    extraScreen = jfgScreenWordFromPtr(currentScreen);
}

s32 render_helper_4(BytePtr src, OpaquePtr dst_raw, s32 len) {
    BytePtr dst = dst_raw;
    s32 i;

    for (i = 0; i < len; i++) {
        dst[i] = src[i];
    }
    return 0;
}

void texInitTextures(void) {
    u32 **tex_tables = jfgGetTexTables();
    s32 *tex_counts = jfgGetTexTableCounts();
    u32 *anim_table;
    s32 count;

    gEngineStateVar_370 = mmAlloc(0x15E0, JFG_TEX_ALLOC_TAG);
    gEngineStateVar_371 = mmAlloc(0x280, JFG_TEX_ALLOC_TAG);
    gEngineStateVar_372 = 0;
    gEngineStateVar_374 = 0;

    tex_tables[0] = piRomLoad(JFG_TEX_ROM_TABLE_MAIN);
    tex_tables[1] = piRomLoad(JFG_TEX_ROM_TABLE_ALT);

    for (count = 0; (s32)tex_tables[0][count] != -1; count++) {
    }
    tex_counts[0] = count - 1;

    for (count = 0; (s32)tex_tables[1][count] != -1; count++) {
    }
    tex_counts[1] = count - 1;

    gEngineStateVar_377 = mmAlloc(0x320, JFG_TEX_ALLOC_TAG);
    gEngineStateVar_378 = mmAlloc(0x200, JFG_TEX_ALLOC_TAG);
    gEngineStateVar_380 = 0;

    anim_table = piRomLoad(JFG_TEX_ROM_ANIM_TABLE);
    gEngineStateVar_376 = jfgScreenPtrFromWord(jfgOpaqueToWord(anim_table));

    for (count = 0; (s32)anim_table[count] != -1; count++) {
    }
    gEngineStateVar_379 = count - 1;

    gEngineStateVar_385 = mmAlloc(JFG_TEX_HEADER_SIZE, JFG_TEX_ALLOC_TAG);
    gEngineStateVar_375 = 0;
}

void texDisableModes(s32 mode_flags) {
    gEngineDataVar_325 |= mode_flags;
}

void texEnableModes(s32 mode_flags) {
    gEngineDataVar_325 &= ~mode_flags;
}

void texModelTextureLoad(s8 flag) {
    gEngineDataVar_326 = flag;
}

OpaquePtr texLoadTexture(s32 tex_id) {
    u32 **tex_tables = jfgGetTexTables();
    s32 *tex_counts = jfgGetTexTableCounts();
    JfgTexCacheEntry *cache = jfgGetTexCache();
    u32 norm_id = (u32)tex_id & 0xFFFFU;
    s32 entry_idx = (s32)norm_id;
    u32 rom_file = JFG_TEX_ROM_FILE_MAIN;
    s32 table_idx = 0;
    u32 rom_offset;
    s32 rom_size;
    s32 payload_size;
    JfgTexHeader *hdr_buf;
    BytePtr tex_buf;
    s32 free_slot;
    s32 i;

    if ((norm_id & JFG_TEX_ALT_BANK_BIT) != 0U) {
        table_idx = 1;
        entry_idx = (s32)(norm_id & JFG_TEX_INDEX_MASK);
        rom_file = JFG_TEX_ROM_FILE_ALT;
    }

    if ((entry_idx >= tex_counts[table_idx]) || (entry_idx < 0)) {
        norm_id = 0U;
    }

    for (i = 0; i < gEngineStateVar_372; i++) {
        if (cache[i].tex_id == (s32)norm_id) {
            JfgTexHeader *cached_tex = cache[i].tex_ptr;
            cached_tex->ref_count++;
            return cached_tex;
        }
    }

    rom_offset = tex_tables[table_idx][entry_idx];
    rom_size = (s32)(tex_tables[table_idx][entry_idx + 1] - rom_offset);
    gEngineDataVar_260 = (s32)norm_id;

    jfgTexRomLoadSection(rom_file, gEngineStateVar_385, rom_offset, JFG_TEX_HEADER_SIZE);
    hdr_buf = gEngineStateVar_385;

    if (hdr_buf->is_compressed == 0U) {
        tex_buf = jfgTexAlloc(rom_size + JFG_TEX_EXTRA_ALLOC, (u32)gEngineDataVar_329, gEngineDataVar_323);
        gEngineDataVar_260 = -1;
        if (tex_buf == NULL) {
            return NULL;
        }
        jfgTexRomLoadSection(rom_file, tex_buf, rom_offset, rom_size);
        payload_size = rom_size;
    } else {
        s32 uncomp_size = rzipUncompressSize(hdr_buf->data);
        s32 alloc_size = ((uncomp_size < rom_size) ? rom_size : uncomp_size) + JFG_TEX_COMP_SLACK;
        BytePtr comp_buf;

        tex_buf = jfgTexAlloc(alloc_size + JFG_TEX_EXTRA_ALLOC, (u32)gEngineDataVar_329, gEngineDataVar_323);
        gEngineDataVar_260 = -1;
        if (tex_buf == NULL) {
            return NULL;
        }
        comp_buf = jfgTexAlignStagingBuf(tex_buf, alloc_size, rom_size);
        jfgTexRomLoadSection(rom_file, comp_buf, rom_offset, rom_size);
        jfgTexRzipUncompress(comp_buf + JFG_TEX_COMP_SLACK, tex_buf);
        payload_size = uncomp_size;
    }

    free_slot = -1;
    for (i = 0; i < gEngineStateVar_372; i++) {
        if (cache[i].tex_id == -1) {
            free_slot = i;
        }
    }
    if (free_slot == -1) {
        free_slot = gEngineStateVar_372;
        gEngineStateVar_372++;
    }

    cache[free_slot].tex_id = (s32)norm_id;
    cache[free_slot].tex_ptr = tex_buf;

    render_helper_6(tex_buf, jfgTexAlign16Ptr(tex_buf + payload_size));

    if ((gEngineStateVar_374 >= JFG_TEX_MAX_STATE_COUNT) || (gEngineStateVar_372 >= JFG_TEX_MAX_ACTIVE_COUNT)) {
        return NULL;
    }
    return tex_buf;
}

void texFreeTexture(OpaquePtr tex_ptr) {
    JfgTexHeader *tex = tex_ptr;
    JfgTexCacheEntry *cache = jfgGetTexCache();
    u16 new_refs;
    s32 i;

    if (tex == NULL) {
        return;
    }

    new_refs = tex->ref_count - 1U;
    tex->ref_count = new_refs;
    if (new_refs > 0U) {
        return;
    }

    for (i = 0; i < gEngineStateVar_372; i++) {
        if (cache[i].tex_ptr == tex_ptr) {
            /* TODO: binary passes tex_ptr in $a0; game_api.h types mmFree(void). */
            mmFree();
            cache[i].tex_id = -1;
            cache[i].tex_ptr = jfgTexInvalidSlotPtr();
            return;
        }
    }
}

s32 texGetTextureNum(s32 tex_ptr_word) {
    OpaquePtr target = jfgTexPtrFromWord(tex_ptr_word);
    JfgTexCacheEntry *cache = jfgGetTexCache();
    s32 i;

    for (i = 0; i < gEngineStateVar_372; i++) {
        if (cache[i].tex_ptr == target) {
            return cache[i].tex_id;
        }
    }
    return -1;
}

void texLoadTextureAddr(s32 target_addr) {
    /* TODO: binary passes (tex_id, target_addr); game_api.h types texLoadTextureAddr(s32). */
    gEngineDataVar_329 = target_addr;
    texLoadTexture(0);
    gEngineDataVar_329 = 0;
}

void setTexMemColour(s32 color_tag) {
    gEngineDataVar_323 = color_tag;
}

OpaquePtr texFrame(OpaquePtr tex_ptr, s32 frame_fixed) {
    JfgTexHeader *tex = tex_ptr;
    BytePtr pixels = tex->data;

    if ((frame_fixed > 0) && (frame_fixed < ((s32)tex->frame_count << 8))) {
        pixels += (frame_fixed >> 16) * (s32)tex->frame_size;
    }
    return pixels;
}

s32 texDPInit(BytePtr *dl_cursor) {
    gEngineDataVar_325 = 0;
    gEngineStateVar_387 = NULL;
    gEngineStateVar_388 = NULL;
    gEngineStateVar_386 = NULL;
    gEngineStateVar_389 = 0;
    gEngineStateVar_390 = 1;
    gEngineStateVar_391 = 1;

    if (dl_cursor != NULL) {
        JfgGfxCommand *dl = jfgGfxCursorFromBytePtr(*dl_cursor);

        dl[0].word0 = JFG_GFX_RDPPIPESYNC;
        dl[0].word1 = 0U;
        dl[1].word0 = JFG_GFX_SETGEOMETRYMODE;
        dl[1].word1 = JFG_GFX_GEOM_DEFAULT_FLAGS;
        *dl_cursor = jfgBytePtrFromGfxCursor(&dl[2]);
    }
    return 0;
}
