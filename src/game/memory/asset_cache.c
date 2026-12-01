/* Flash EPROM save/load/erase routines and Controller Pak initialization, open/close, repair, and formatting. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b00.h"

s32 packSaveCharacter(s32 channel, s32 slot, s32 character) {
    (void)channel;
    (void)slot;
    (void)character;
    return 1;
}

s32 packLoadGameEprom(s32 slot, BytePtr out_data) {
    OpaquePtr slot_table_raw = &gEngineDataVar_270;
    const u32 *slot_pages = slot_table_raw;
    u32 page = slot_pages[slot];
    u32 checksum_page = page + JFG_EPROM_CHECKSUM_PAGE_OFF;
    s32 total_bytes = JFG_EPROM_SLOT_PAGES * JFG_EPROM_FLASH_PAGE_BYTES;
    OpaquePtr buf_raw = mmAlloc(total_bytes, -1);
    JfgFlashPage *pages_buf = buf_raw;
    s32 *buf_words = buf_raw;
    BytePtr buf_bytes = buf_raw;
    OpaquePtr out_raw = out_data;
    JfgEpromSaveBuffer *save_out = out_raw;
    s32 computed_sum;
    s32 page_idx;

    for (page_idx = 0; page_idx < JFG_EPROM_SLOT_PAGES; page_idx++) {
        memory_helper_12(page, pages_buf[page_idx].words);
        page += 1U;
    }

    memcpy(out_data, buf_bytes, JFG_EPROM_SLOT_DATA_BYTES);
    computed_sum = memory_helper_9(buf_bytes, JFG_EPROM_SLOT_DATA_BYTES);
    memory_helper_12(checksum_page, buf_words);

    if (computed_sum != buf_words[0]) {
        save_out->slot_index = (u8)0xFFU;
    } else {
        save_out->slot_index = (u8)slot;
    }

    /* TODO: binary passes buf_raw; game_api.h types mmFree(void). */
    mmFree();
    return 0;
}

s32 packSaveGameEprom(s8 slot, s32 *save_data) {
    OpaquePtr slot_table_raw = &gEngineDataVar_270;
    const u32 *slot_pages = slot_table_raw;
    u32 page = slot_pages[slot];
    u32 checksum_page = page + JFG_EPROM_CHECKSUM_PAGE_OFF;
    OpaquePtr data_raw = save_data;
    JfgEpromSaveBuffer *save_buf = data_raw;
    BytePtr save_bytes = data_raw;
    JfgFlashPage *page_cursor = data_raw;
    s32 checksum;
    s32 page_idx;

    save_buf->slot_index = (u8)slot;
    checksum = memory_helper_9(save_bytes, JFG_EPROM_SLOT_DATA_BYTES);

    if (mainResetPressed() == 0) {
        osFlashSectorErase(page);
        for (page_idx = 0; page_idx < JFG_EPROM_SLOT_PAGES; page_idx++) {
            memory_helper_11(page, page_cursor->words);
            page += 1U;
            page_cursor += 1;
        }
        memory_helper_11(checksum_page, &checksum);
    }

    return 0;
}

void packClearGameEprom(s32 slot, s32 unused_arg) {
    OpaquePtr slot_table_raw = &gEngineDataVar_270;
    const u32 *slot_pages = slot_table_raw;
    u32 page = slot_pages[slot];
    OpaquePtr fill_raw = mmAlloc(JFG_EPROM_FLASH_PAGE_BYTES, -1);
    s32 *fill_words = fill_raw;
    s32 page_idx;

    (void)unused_arg;
    memset(fill_raw, 0xFF, JFG_EPROM_FLASH_PAGE_BYTES);

    if (mainResetPressed() == 0) {
        osFlashSectorErase(page);
        for (page_idx = 0; page_idx < JFG_EPROM_SECTOR_PAGES; page_idx++) {
            memory_helper_11(page, fill_words);
            page += 1U;
        }
    }

    /* TODO: binary passes fill_raw; game_api.h types mmFree(void). */
    mmFree();
}

void packEraseEprom(void) {
    OpaquePtr fill_raw = mmAlloc(JFG_EPROM_FLASH_PAGE_BYTES, -1);
    s32 *fill_words = fill_raw;

    memset(fill_raw, 0xFF, JFG_EPROM_FLASH_PAGE_BYTES);

    if (mainResetPressed() == 0) {
        u32 page = 0U;
        s32 sector;

        for (sector = 0; sector < JFG_EPROM_SECTOR_COUNT; sector++) {
            s32 page_idx;

            osFlashSectorErase(page);
            for (page_idx = 0; page_idx < JFG_EPROM_SECTOR_PAGES; page_idx++) {
                memory_helper_11(page, fill_words);
                page += 1U;
            }
        }
    }

    /* TODO: binary passes fill_raw; game_api.h types mmFree(void). */
    mmFree();
}

u16 memory_helper_10(BytePtr data) {
    u16 sum = 5U;
    s32 i;

    for (i = 0; i < JFG_EPROM_GLOBAL_FLAGS_BYTES; i++) {
        sum = (u16)(sum + data[i]);
    }
    return sum;
}

s32 packLoadGlobalFlagsEprom(s32 *flags_raw) {
    OpaquePtr raw = flags_raw;
    JfgGlobalFlagsEprom *eprom = raw;

    memory_helper_12(JFG_EPROM_GLOBAL_FLAGS_PAGE, flags_raw);
    if (memory_helper_10(eprom->flags) != eprom->checksum) {
        memcpy(eprom->flags, &gEngineDataVar_271, JFG_EPROM_GLOBAL_FLAGS_BYTES);
        eprom->checksum = memory_helper_10(eprom->flags);
    }
    return 1;
}

s32 packSaveGlobalFlagsEprom(s32 *flags_raw) {
    OpaquePtr raw = flags_raw;
    JfgGlobalFlagsEprom *eprom = raw;

    eprom->checksum = memory_helper_10(eprom->flags);
    if (mainResetPressed() == 0) {
        osFlashSectorErase(JFG_EPROM_GLOBAL_FLAGS_PAGE);
        memory_helper_11(JFG_EPROM_GLOBAL_FLAGS_PAGE, flags_raw);
    }
    return 1;
}

void memory_helper_11(u32 page, s32 *src_buf) {
    if (page < JFG_EPROM_MAX_PAGE) {
        osWritebackDCache(src_buf, JFG_EPROM_FLASH_PAGE_BYTES);
        osFlashWriteBuffer(&gEngineStateVar_287, 0, src_buf, &gEngineStateVar_285);
        osRecvMesg(&gEngineStateVar_285, NULL, 1);
        osFlashWriteArray(page);
    }
}

void memory_helper_12(u32 page, s32 *dst_buf) {
    if (page < JFG_EPROM_MAX_PAGE) {
        osInvalDCache(dst_buf, JFG_EPROM_FLASH_PAGE_BYTES);
        osFlashReadArray(&gEngineStateVar_287, 0, page, dst_buf, 1, &gEngineStateVar_285);
        osRecvMesg(&gEngineStateVar_285, NULL, 1);
    }
}

s32 packOpen(s32 channel) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    JfgOsPfs *pfs = &pfs_array[channel];
    OpaquePtr joy_mq_raw = gEngineStateVar_281;
    const JfgOsMesgQueue *joy_mq = joy_mq_raw;
    s32 msg = 0;
    s32 free_blocks = 0;
    s32 drain_count;
    s32 retries;

    if (joy_mq->valid_count == 0) {
        if (osMotorInit(gEngineStateVar_281, pfs, channel) == 0) {
            return JFG_PACK_ERR_RUMBLE;
        }
    }

    joy_mq_raw = gEngineStateVar_281;
    joy_mq = joy_mq_raw;
    for (drain_count = 0; (joy_mq->valid_count != 0) && (drain_count < 10); drain_count++) {
        osRecvMesg(gEngineStateVar_281, &msg, 0);
        joy_mq_raw = gEngineStateVar_281;
        joy_mq = joy_mq_raw;
    }

    for (retries = 0; retries < 5; retries++) {
        s32 pfs_err = osPfsFreeBlocks(pfs, &free_blocks);

        if (pfs_err == JFG_PFS_ERR_INVALID) {
            pfs_err = osPfsInit(gEngineStateVar_281, pfs, channel);
        }
        if (pfs_err == JFG_PFS_ERR_DEVICE) {
            if (osMotorInit(gEngineStateVar_281, pfs, channel) == 0) {
                return JFG_PACK_ERR_RUMBLE;
            }
        }

        switch (pfs_err) {
            case JFG_PFS_OK:
                return JFG_PACK_OK;
            case JFG_PFS_ERR_NOPACK:
            case JFG_PFS_ERR_NEW_PACK:
                return JFG_PACK_ERR_NO_PACK;
            case JFG_PFS_ERR_ID_FATAL:
                if ((osPfsInit(gEngineStateVar_281, pfs, channel) == JFG_PFS_ERR_DEVICE) &&
                    (osMotorInit(gEngineStateVar_281, pfs, channel) == 0)) {
                    return JFG_PACK_ERR_RUMBLE;
                }
                return JFG_PACK_ERR_ID_FATAL;
            case JFG_PFS_ERR_CONTRFAIL:
                return JFG_PACK_ERR_CONTRFAIL;
            case JFG_PFS_ERR_INCONSISTENT:
                return JFG_PACK_ERR_INCONSISTENT;
            case JFG_PFS_ERR_DEVICE:
                return JFG_PACK_ERR_DEVICE;
            default:
                break;
        }
    }

    return JFG_PACK_ERR_NO_PACK;
}

s32 packClose(s32 channel) {
    (void)channel;
    osContStartReadData(gEngineStateVar_281);
    return 0;
}

void packInit(void) {
    OpaquePtr rumble_base_raw = &gEngineStateVar_283;
    JfgRumbleState *rumble_slots = rumble_base_raw;
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    u8 plug_mask = 0U;
    u32 ch_bit = 1U;
    s32 slot_idx;
    s32 channel;

    gEngineStateVar_281 = joyMessageQ();

    for (slot_idx = 0; slot_idx < JFG_PFS_MAX_CHANNELS; slot_idx++) {
        rumble_slots[slot_idx].flags &= (u8)~(JFG_RUMBLE_MODE_MASK | JFG_RUMBLE_FLAG_PRESENT | JFG_RUMBLE_FLAG_ACTIVE);
        rumble_slots[slot_idx].stop_flag = 0U;
        rumble_slots[slot_idx].intensity = 0;
        rumble_slots[slot_idx].timer = 0;
        rumble_slots[slot_idx].step = 0;
    }

    gEngineDataVar_267 = 0U;
    gEngineDataVar_264 = 0U;
    osPfsIsPlug(gEngineStateVar_281, &plug_mask);

    for (channel = 0; channel < JFG_PFS_MAX_CHANNELS; channel++) {
        if ((plug_mask & ch_bit) != 0U) {
            JfgOsPfs *pfs = &pfs_array[channel];
            s32 status = osPfsInit(gEngineStateVar_281, pfs, channel);

            if (status == JFG_PFS_ERR_ID_FATAL) {
                status = osPfsInit(gEngineStateVar_281, pfs, channel);
            }

            if (status == JFG_PFS_OK) {
                gEngineDataVar_264 |= (u8)ch_bit;
            } else if (status == JFG_PFS_ERR_DEVICE) {
                if (osMotorInit(gEngineStateVar_281, pfs, channel) == 0) {
                    gEngineDataVar_267 |= (u8)ch_bit;
                    rumble_slots[channel].flags |= JFG_RUMBLE_FLAG_PRESENT;
                }
            }
        }
        ch_bit = (ch_bit << 1) & 0xFFU;
    }

    osContStartReadData(gEngineStateVar_281);
    flashROMInit();
}

s32 packIsPresent(s32 channel) {
    s32 status = packOpen(channel);

    packClose(channel);
    if (status == JFG_PACK_ERR_RUMBLE) {
        gEngineDataVar_267 |= (u8)(1U << channel);
    }
    return status;
}

s32 packRepair(s32 channel) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    s32 status = packOpen(channel);
    s32 result = JFG_PACK_OK;

    if ((status == JFG_PACK_OK) || (status == JFG_PACK_ERR_CONTRFAIL)) {
        s32 chk = osPfsChecker(&pfs_array[channel]);

        if (chk == JFG_PFS_OK) {
            result = JFG_PACK_OK;
        } else if (chk == JFG_PFS_ERR_ID_FATAL) {
            result = JFG_PACK_ERR_ID_FATAL;
        } else {
            result = JFG_PACK_ERR_CONTRFAIL;
        }
    }

    packClose(channel);
    return result;
}

s32 packFormat(s32 channel) {
    OpaquePtr pfs_base_raw = &gEngineStateVar_282;
    JfgOsPfs *pfs_array = pfs_base_raw;
    s32 status = packOpen(channel);
    s32 result = JFG_PACK_OK;

    if ((status == JFG_PACK_OK) || (status == JFG_PACK_ERR_CONTRFAIL) || (status == JFG_PACK_ERR_DEVICE)) {
        s32 fmt = osPfsReFormat(&pfs_array[channel], gEngineStateVar_281, channel);

        if (fmt == JFG_PFS_OK) {
            result = JFG_PACK_OK;
        } else if (fmt == JFG_PFS_ERR_ID_FATAL) {
            result = JFG_PACK_ERR_ID_FATAL;
        } else {
            result = JFG_PACK_ERR_CONTRFAIL;
        }
    }

    packClose(channel);
    return result;
}
