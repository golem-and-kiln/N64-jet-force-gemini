/* Controller Pak file operations, character charset conversion, and PI ROM table/asset loaders. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b00.h"

static s32 packGetGameCode(void) {
    if (frontGetLanguage() == 4U) {
        return JFG_PFS_GAME_CODE_JP;
    }
    if (gOsTvType == 0U) {
        return JFG_PFS_GAME_CODE_PAL;
    }
    return JFG_PFS_GAME_CODE_US;
}

static s32 packMapPfsError(s32 pfs_err, s32 map_invalid) {
    switch (pfs_err) {
        case JFG_PFS_OK:
            return JFG_PACK_OK;
        case JFG_PFS_ERR_NOPACK:
        case JFG_PFS_ERR_NEW_PACK:
            return JFG_PACK_ERR_NO_PACK;
        case JFG_PFS_ERR_CONTRFAIL:
            return JFG_PACK_ERR_CONTRFAIL;
        case JFG_PFS_ERR_DEVICE:
            return JFG_PACK_ERR_DEVICE;
        case JFG_PFS_ERR_INVALID:
            return (map_invalid != 0) ? JFG_PACK_ERR_ID_FATAL : JFG_PACK_ERR_INCONSISTENT;
        default:
            return JFG_PACK_ERR_INCONSISTENT;
    }
}

s32 packFreeSpace(s32 channel, s32 *out_free_bytes, s32 *out_free_slots) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    JfgOsPfs *pfs = &pfs_array[channel];
    s32 free_bytes = 0;
    s32 max_files = 0;
    s32 files_used = 0;
    s32 status = packOpen(channel);

    if (status != JFG_PACK_OK) {
        packClose(channel);
        return status;
    }

    if (out_free_bytes != NULL) {
        if (osPfsFreeBlocks(pfs, &free_bytes) != JFG_PFS_OK) {
            packClose(channel);
            return JFG_PACK_ERR_INCONSISTENT;
        }
        *out_free_bytes = free_bytes;
    }

    if (out_free_slots != NULL) {
        if (osPfsNumFiles(pfs, &max_files, &files_used) != JFG_PFS_OK) {
            packClose(channel);
            return JFG_PACK_ERR_INCONSISTENT;
        }
        *out_free_slots = (files_used >= JFG_PFS_MAX_FILES) ? 0 : (JFG_PFS_MAX_FILES - files_used);
    }

    packClose(channel);
    return JFG_PACK_OK;
}

s32 packDeleteFile(s32 channel, s32 file_no) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    JfgOsPfs *pfs = &pfs_array[channel];
    JfgOsPfsState state = {0};
    OpaquePtr state_raw = &state;
    s32 status = packOpen(channel);
    s32 result;

    if (status != JFG_PACK_OK) {
        packClose(channel);
        return status;
    }

    result = JFG_PACK_ERR_INCONSISTENT;
    if (osPfsFileState(pfs, file_no, state_raw) == JFG_PFS_OK) {
        OpaquePtr game_name_raw = state.game_name;
        OpaquePtr ext_name_raw = state.ext_name;

        if (osPfsDeleteFile(pfs, state.company_code, (s32)state.game_code, game_name_raw, ext_name_raw) == JFG_PFS_OK) {
            result = JFG_PACK_OK;
        }
    }

    packClose(channel);
    return result;
}

s32 packCopyFile(s32 src_channel, s32 src_file_no, s32 dst_channel) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    JfgOsPfs *src_pfs = &pfs_array[src_channel];
    JfgOsPfsState state = {0};
    OpaquePtr state_raw = &state;
    u8 game_name_ascii[JFG_PFS_GAME_NAME_LEN + 4];
    u8 ext_name_ascii[JFG_PFS_EXT_NAME_LEN + 4];
    OpaquePtr data_raw;
    u32 *data_buf;
    s32 status = packOpen(src_channel);

    if (status != JFG_PACK_OK) {
        packClose(src_channel);
        return status;
    }

    if (osPfsFileState(src_pfs, src_file_no, state_raw) != JFG_PFS_OK) {
        packClose(src_channel);
        return JFG_PACK_ERR_INCONSISTENT;
    }

    data_raw = mmAlloc((s32)state.file_size, 0xFF);
    data_buf = data_raw;
    /* TODO: binary passes (src_channel, src_file_no, data_buf, state.file_size); game_api.h types packReadFile(s32, s32, u32 *). */
    status = packReadFile(src_channel, src_file_no, data_buf);
    packClose(src_channel);

    if (status == JFG_PACK_OK) {
        memory_helper_13(state.game_name, game_name_ascii, JFG_PFS_GAME_NAME_LEN);
        memory_helper_13(state.ext_name, ext_name_ascii, JFG_PFS_EXT_NAME_LEN);
        status = packWriteFile(dst_channel, -1, game_name_ascii, ext_name_ascii, data_buf, (s32)state.file_size);
    }

    /* TODO: binary passes data_raw; game_api.h types mmFree(void). */
    mmFree();
    return status;
}

s32 packOpenFile(s32 channel, BytePtr game_name_ascii, BytePtr ext_name_ascii, s32 *out_file_no) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    u8 game_name_pfs[JFG_PFS_GAME_NAME_LEN + 4];
    u8 ext_name_pfs[JFG_PFS_EXT_NAME_LEN + 4];
    s32 game_code;
    s32 err;

    memory_helper_14(game_name_ascii, game_name_pfs, JFG_PFS_GAME_NAME_LEN);
    memory_helper_14(ext_name_ascii, ext_name_pfs, JFG_PFS_EXT_NAME_LEN);
    game_code = packGetGameCode();

    err = osPfsFindFile(
        &pfs_array[channel],
        JFG_PFS_COMPANY_CODE,
        game_code,
        game_name_pfs,
        ext_name_pfs,
        out_file_no
    );
    return packMapPfsError(err, 1);
}

s32 packReadFile(s32 channel, s32 size_or_file, u32 *buf) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    s32 err;

    /* TODO: binary passes (channel, file_no, buf, size) to osPfsReadWriteFile(pfs, file_no, 0, 0, size, buf); game_api.h omits file_no/size. */
    err = osPfsReadWriteFile(&pfs_array[channel], 0, JFG_PFS_READ, NULL, size_or_file, buf);
    return packMapPfsError(err, 1);
}

s32 packWriteFile(s32 channel, s32 expected_file_no, BytePtr game_name_ascii, BytePtr ext_name_ascii, u32 *data_buf, s32 size) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    JfgOsPfs *pfs = &pfs_array[channel];
    u8 game_name_pfs[JFG_PFS_GAME_NAME_LEN + 4];
    u8 ext_name_pfs[JFG_PFS_EXT_NAME_LEN + 4];
    s32 file_no = 0;
    s32 aligned_size;
    s32 rem;
    s32 game_code;
    s32 status = packOpen(channel);

    if (status != JFG_PACK_OK) {
        packClose(channel);
        return status;
    }

    rem = size & (JFG_PFS_BLOCK_ALIGN - 1);
    aligned_size = (rem != 0) ? ((size - rem) + JFG_PFS_BLOCK_ALIGN) : size;

    memory_helper_14(game_name_ascii, game_name_pfs, JFG_PFS_GAME_NAME_LEN);
    memory_helper_14(ext_name_ascii, ext_name_pfs, JFG_PFS_EXT_NAME_LEN);
    game_code = packGetGameCode();

    status = packOpenFile(channel, game_name_ascii, ext_name_ascii, &file_no);
    if (status == JFG_PACK_OK) {
        if ((expected_file_no != -1) && (expected_file_no != file_no)) {
            status = JFG_PACK_ERR_INCONSISTENT;
        }
    } else if (status == JFG_PACK_ERR_ID_FATAL) {
        if (expected_file_no != -1) {
            status = JFG_PACK_ERR_INCONSISTENT;
        } else {
            s32 alloc_err = osPfsAllocateFile(
                pfs,
                JFG_PFS_COMPANY_CODE,
                game_code,
                game_name_pfs,
                ext_name_pfs,
                aligned_size,
                &file_no
            );

            if (alloc_err == JFG_PFS_OK) {
                status = JFG_PACK_OK;
            } else if ((alloc_err == JFG_PFS_ERR_DATA_FULL) || (alloc_err == JFG_PFS_ERR_DIR_FULL)) {
                status = JFG_PACK_ERR_FULL;
            } else {
                status = JFG_PACK_ERR_INCONSISTENT;
            }
        }
    }

    if (status == JFG_PACK_OK) {
        s32 rw_err = osPfsReadWriteFile(pfs, file_no, JFG_PFS_WRITE, NULL, aligned_size, data_buf);
        status = packMapPfsError(rw_err, 0);
    }

    packClose(channel);
    return status;
}

s32 packFileSize(s32 channel, s32 *out_size) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    JfgOsPfsState state = {0};
    OpaquePtr state_raw = &state;

    *out_size = 0;
    /* TODO: binary passes (channel, file_no, out_size); game_api.h omits file_no. */
    if (osPfsFileState(&pfs_array[channel], 0, state_raw) == JFG_PFS_OK) {
        *out_size = (s32)state.file_size;
        return JFG_PACK_OK;
    }
    return JFG_PACK_ERR_INCONSISTENT;
}

OpaquePtr memory_helper_13(BytePtr src, BytePtr dst, s32 max_len) {
    const u8 *charset = &gEngineDataVar_263;
    BytePtr start = dst;
    s32 rem = max_len;

    while ((*src != 0U) && (rem != 0)) {
        u8 code = *src;

        *dst = (code < JFG_PFS_CHARSET_LIMIT) ? charset[code] : (u8)'-';
        src += 1;
        dst += 1;
        rem -= 1;
    }

    while (rem > 0) {
        *dst = 0U;
        dst += 1;
        rem -= 1;
    }

    *dst = 0U;
    return start;
}

OpaquePtr memory_helper_14(BytePtr src, BytePtr dst, s32 max_len) {
    const u8 *charset = &gEngineDataVar_263;
    BytePtr start = dst;
    s32 rem = max_len;

    while ((*src != 0U) && (rem != 0)) {
        u8 ascii_ch = *src;
        s32 idx;

        *dst = 0U;
        for (idx = 0; idx < JFG_PFS_CHARSET_LEN; idx++) {
            if (ascii_ch == charset[idx]) {
                *dst = (u8)idx;
                dst += 1;
                break;
            }
        }

        src += 1;
        rem -= 1;
    }

    while (rem > 0) {
        *dst = 0U;
        dst += 1;
        rem -= 1;
    }

    *dst = 0U;
    return start;
}

s32 memory_helper_15(s32 channel, s32 file_no) {
    OpaquePtr buf_raw = mmAlloc(0x100, 0xFF);
    u32 *buf = buf_raw;
    s32 result = 1;

    /* TODO: binary passes (channel, file_no, buf, 0x100); game_api.h types packReadFile(s32, s32, u32 *). */
    if (packReadFile(channel, file_no, buf) == JFG_PACK_OK) {
        if (*buf == JFG_PFS_CHAR_HEADER_MAGIC) {
            result = 0;
        }
    }

    /* TODO: binary passes buf_raw; game_api.h types mmFree(void). */
    mmFree();
    return result;
}

void piInit(void) {
    s32 table_size = JFG_ROM_TABLE_END - JFG_ROM_TABLE_START;
    OpaquePtr table_raw;

    osCreateMesgQueue(&gEngineStateVar_294, &gEngineStateVar_293, JFG_PI_MANAGER_MSG_COUNT);
    osCreateMesgQueue(&gEngineStateVar_292, &gEngineStateVar_291, 1);
    osCreatePiManager(JFG_PI_MANAGER_PRIORITY, &gEngineStateVar_294, &gEngineStateVar_293, JFG_PI_MANAGER_MSG_COUNT);

    table_raw = mmAlloc(table_size, JFG_MEM_PRIORITY_PERM);
    gEngineStateVar_295 = table_raw;
    romCopy(JFG_ROM_TABLE_START, gEngineStateVar_295, table_size);
}

u32 * piRomLoad(u32 file_id) {
    const u32 *rom_table = gEngineStateVar_295;
    u32 start_off;
    s32 size;
    OpaquePtr buf_raw;

    if (rom_table[0] < file_id) {
        return NULL;
    }

    start_off = rom_table[file_id + 1U];
    size = (s32)(rom_table[file_id + 2U] - start_off);
    if (size == 0) {
        return NULL;
    }

    buf_raw = mmAlloc(size, JFG_MEM_PRIORITY_PERM);
    if (buf_raw == NULL) {
        return NULL;
    }

    romCopy((s32)(start_off + JFG_ROM_ASSETS_BASE), buf_raw, size);
    return buf_raw;
}

u32 * piRomLoadCompressed(u32 file_id, s32 extra_bytes) {
    const u32 *rom_table = gEngineStateVar_295;
    u32 start_off;
    s32 comp_size;
    u32 rom_addr;
    OpaquePtr hdr_raw;
    s32 uncomp_buf_size;
    OpaquePtr dst_raw;
    BytePtr dst_bytes;
    BytePtr comp_dst;
    OpaquePtr comp_dst_raw;

    if (rom_table[0] < file_id) {
        return NULL;
    }

    start_off = rom_table[file_id + 1U];
    comp_size = (s32)(rom_table[file_id + 2U] - start_off);
    rom_addr = start_off + JFG_ROM_ASSETS_BASE;

    hdr_raw = mmAlloc(8, -1);
    romCopy((s32)rom_addr, hdr_raw, 8);
    uncomp_buf_size = rzipUncompressSize(hdr_raw) + extra_bytes;

    /* TODO: binary passes hdr_raw; game_api.h types mmFree(void). */
    mmFree();

    dst_raw = mmAlloc(uncomp_buf_size + extra_bytes, JFG_MEM_PRIORITY_PERM);
    if (dst_raw == NULL) {
        return NULL;
    }

    dst_bytes = dst_raw;
    comp_dst = (dst_bytes + uncomp_buf_size) - comp_size;
    comp_dst_raw = comp_dst;

    romCopy((s32)rom_addr, comp_dst_raw, comp_size);
    rzipUncompress((s32)(intptr_t)comp_dst, (s32)(intptr_t)dst_bytes);
    return dst_raw;
}

u32 * piRomLoadSection(u32 file_id, s32 section_offset, u32 *dst_buf) {
    const u32 *rom_table = gEngineStateVar_295;

    if ((dst_buf == NULL) || (rom_table[0] < file_id)) {
        return NULL;
    }

    /* TODO: binary passes (file_id, dst_buf, section_offset, size); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    romCopy((s32)(rom_table[file_id + 1U] + (u32)section_offset + JFG_ROM_ASSETS_BASE), dst_buf, 0);
    return dst_buf;
}

s32 piRomGetSectionPtr(u32 file_id, s32 section_offset) {
    const u32 *rom_table = gEngineStateVar_295;

    if (rom_table[0] < file_id) {
        return 0;
    }
    return (s32)(rom_table[file_id + 1U] + (u32)section_offset + JFG_ROM_ASSETS_BASE);
}

s32 piRomGetFileSize(u32 file_id) {
    const u32 *rom_table = gEngineStateVar_295;

    if (rom_table[0] < file_id) {
        return 0;
    }
    return (s32)(rom_table[file_id + 2U] - rom_table[file_id + 1U]);
}
