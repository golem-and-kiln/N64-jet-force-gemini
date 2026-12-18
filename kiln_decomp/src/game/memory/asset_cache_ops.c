/* Controller Pak directory enumeration and directory buffer cleanup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b02.h"

s32 packDirectory(
    s32 port,
    s32 max_entries,
    BytePtr *out_game_names,
    BytePtr *out_ext_names,
    s32 *out_file_sizes,
    BytePtr out_entry_types
) {
    JfgPfsState *pfs_states = packGetPfsStates();
    JfgPfsState *pfs;
    JfgPackDirEntry *entries;
    OpaquePtr dir_buf;
    s32 slot_count = 0;
    s32 files_used = 0;
    s32 alloc_size;
    u32 target_game_code;
    s32 err;
    s32 idx;

    err = packOpen(port);
    if (err != 0) {
        packClose(port);
        return err;
    }

    pfs = &pfs_states[port];
    if (osPfsNumFiles(pfs, &slot_count, &files_used) != 0) {
        packClose(port);
        return JFG_PACK_ERR_IO;
    }

    if (frontGetLanguage() == JFG_PACK_LANG_JAPANESE) {
        target_game_code = JFG_PACK_GAME_CODE_JP;
    } else {
        target_game_code = (gOsTvType != 0U) ? JFG_PACK_GAME_CODE_US : JFG_PACK_GAME_CODE_PAL;
    }

    if (max_entries < slot_count) {
        slot_count = max_entries;
    }

    if (gEngineDataVar_262 != NULL) {
        /* TODO: binary passes gEngineDataVar_262; game_api.h types mmFree(void). */
        mmFree();
    }

    alloc_size = slot_count * (s32)sizeof(JfgPackDirEntry);
    dir_buf = mmAlloc(alloc_size, JFG_PACK_DIR_ALLOC_TAG);
    gEngineDataVar_262 = dir_buf;
    memset(dir_buf, 0, (size_t)alloc_size);

    entries = dir_buf;
    for (idx = 0; idx < slot_count; idx++) {
        out_game_names[idx] = entries[idx].game_name;
        out_ext_names[idx] = entries[idx].ext_name;
        out_file_sizes[idx] = 0;
        out_entry_types[idx] = JFG_PACK_ENTRY_EMPTY;
    }
    for (; idx < max_entries; idx++) {
        out_ext_names[idx] = NULL;
        out_game_names[idx] = NULL;
        out_file_sizes[idx] = 0;
        out_entry_types[idx] = JFG_PACK_ENTRY_EMPTY;
    }

    for (idx = 0; idx < slot_count; idx++) {
        JfgPfsFileState file_state = {0};
        s32 state_err = packOsPfsFileState(pfs, idx, &file_state);

        if (state_err == JFG_PACK_ERR_FILE_EMPTY) {
            out_game_names[idx] = NULL;
            continue;
        }
        if (state_err != 0) {
            packClose(port);
            return JFG_PACK_ERR_IO;
        }

        memory_helper_13(file_state.game_name, out_game_names[idx], JFG_PACK_GAME_NAME_LEN);
        memory_helper_13(file_state.ext_name, out_ext_names[idx], JFG_PACK_EXT_NAME_LEN);
        out_file_sizes[idx] = (s32)file_state.file_size;
        out_entry_types[idx] = JFG_PACK_ENTRY_USED;

        if ((file_state.game_code == target_game_code) &&
            (file_state.company_code == JFG_PACK_COMPANY_CODE_RARE)) {
            out_entry_types[idx] = (u8)memory_helper_15(port, idx);
        }
    }

    packClose(port);
    return 0;
}

void packDirectoryFree(void) {
    if (gEngineDataVar_262 != NULL) {
        /* TODO: binary passes gEngineDataVar_262; game_api.h types mmFree(void). */
        mmFree();
    }
    gEngineDataVar_262 = NULL;
}
