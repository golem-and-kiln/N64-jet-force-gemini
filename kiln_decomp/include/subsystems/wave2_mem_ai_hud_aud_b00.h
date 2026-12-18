#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B00_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B00_H

#include <stddef.h>
#include "common.h"

/*
 * Typed structures and constants for memory/asset_cache.c and memory/asset_cache_4.c
 * (batch wave2_mem_ai_hud_aud_b00).
 */

#define JFG_EPROM_SLOT_DATA_BYTES    0x538
#define JFG_EPROM_SLOT_PAGES         0x0B
#define JFG_EPROM_FLASH_PAGE_BYTES   0x80
#define JFG_EPROM_CHECKSUM_PAGE_OFF  0x7F
#define JFG_EPROM_SECTOR_PAGES       0x80
#define JFG_EPROM_SECTOR_COUNT       8
#define JFG_EPROM_MAX_PAGE           0x3FEU
#define JFG_EPROM_GLOBAL_FLAGS_PAGE  0x380U
#define JFG_EPROM_GLOBAL_FLAGS_BYTES 0x7E

#define JFG_PFS_MAX_CHANNELS         4
#define JFG_PFS_MAX_FILES            16
#define JFG_PFS_COMPANY_CODE         0x3459
#define JFG_PFS_GAME_CODE_US         0x4E445945 /* 'NDYE' */
#define JFG_PFS_GAME_CODE_PAL        0x4E445950 /* 'NDYP' */
#define JFG_PFS_GAME_CODE_JP         0x4E44594A /* 'NDYJ' */
#define JFG_PFS_CHARSET_LEN          0x41
#define JFG_PFS_CHARSET_LIMIT        0x42
#define JFG_PFS_GAME_NAME_LEN        0x10
#define JFG_PFS_EXT_NAME_LEN         4
#define JFG_PFS_CHAR_HEADER_MAGIC    0x43484152U /* 'CHAR' */
#define JFG_PFS_BLOCK_ALIGN          0x100

#define JFG_RUMBLE_MODE_MASK         0xF0U
#define JFG_RUMBLE_FLAG_PRESENT      0x04U
#define JFG_RUMBLE_FLAG_ACTIVE       0x08U

#define JFG_PI_MANAGER_MSG_COUNT     0x10
#define JFG_PI_MANAGER_PRIORITY      0x96
#define JFG_ROM_TABLE_START          0xB1750
#define JFG_ROM_TABLE_END            0xB1880
#define JFG_ROM_ASSETS_BASE          0xB1880U
#define JFG_MEM_PRIORITY_PERM        0x7F7F7FFF

typedef enum JfgOsPfsErr {
    JFG_PFS_OK               = 0,
    JFG_PFS_ERR_NOPACK       = 1,
    JFG_PFS_ERR_ID_FATAL     = 2,
    JFG_PFS_ERR_CONTRFAIL    = 3,
    JFG_PFS_ERR_INVALID      = 5,
    JFG_PFS_ERR_INCONSISTENT = 6,
    JFG_PFS_ERR_DATA_FULL    = 7,
    JFG_PFS_ERR_DIR_FULL     = 8,
    JFG_PFS_ERR_DEVICE       = 10,
    JFG_PFS_ERR_NEW_PACK     = 11
} JfgOsPfsErr;

typedef enum JfgPackStatus {
    JFG_PACK_OK               = 0,
    JFG_PACK_ERR_NO_PACK      = 1,
    JFG_PACK_ERR_CONTRFAIL    = 2,
    JFG_PACK_ERR_DEVICE       = 3,
    JFG_PACK_ERR_FULL         = 4,
    JFG_PACK_ERR_ID_FATAL     = 5,
    JFG_PACK_ERR_INCONSISTENT = 6,
    JFG_PACK_ERR_RUMBLE       = 8
} JfgPackStatus;

typedef enum JfgPfsRwFlag {
    JFG_PFS_READ  = 0,
    JFG_PFS_WRITE = 1
} JfgPfsRwFlag;

/* N64 libultra OSMesgQueue layout (N64 32-bit offsets: valid_count at 0x08, size 0x18). */
typedef struct JfgOsMesgQueue {
    OpaquePtr mtqueue;
    OpaquePtr fullqueue;
    s32 valid_count;
    s32 first;
    s32 msg_count;
    OpaquePtr msg;
} JfgOsMesgQueue;

/* N64 libultra OSPfs handle storage (104 bytes per controller channel). */
typedef struct JfgOsPfs {
    u8 raw_bytes[0x68];
} JfgOsPfs;
STATIC_ASSERT(sizeof(JfgOsPfs) == 0x68, "JfgOsPfs must be 104 bytes");

/* N64 libultra OSPfsState file directory entry. */
typedef struct JfgOsPfsState {
    u32 file_size;
    u32 game_code;
    u16 company_code;
    u8 ext_name[4];
    u8 game_name[16];
} JfgOsPfsState;
STATIC_ASSERT(sizeof(JfgOsPfsState) == 0x20, "JfgOsPfsState size mismatch");
STATIC_ASSERT(offsetof(JfgOsPfsState, file_size) == 0x00, "JfgOsPfsState.file_size offset mismatch");
STATIC_ASSERT(offsetof(JfgOsPfsState, game_code) == 0x04, "JfgOsPfsState.game_code offset mismatch");
STATIC_ASSERT(offsetof(JfgOsPfsState, company_code) == 0x08, "JfgOsPfsState.company_code offset mismatch");
STATIC_ASSERT(offsetof(JfgOsPfsState, ext_name) == 0x0A, "JfgOsPfsState.ext_name offset mismatch");
STATIC_ASSERT(offsetof(JfgOsPfsState, game_name) == 0x0E, "JfgOsPfsState.game_name offset mismatch");

/* Per-controller rumble state entry at gEngineStateVar_283 (10 bytes per channel). */
typedef struct JfgRumbleState {
    u8 flags;
    u8 stop_flag;
    s16 intensity;
    s16 target_intensity;
    s16 timer;
    s16 step;
} JfgRumbleState;
STATIC_ASSERT(sizeof(JfgRumbleState) == 0x0A, "JfgRumbleState must be 10 bytes");
STATIC_ASSERT(offsetof(JfgRumbleState, flags) == 0x00, "JfgRumbleState.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleState, stop_flag) == 0x01, "JfgRumbleState.stop_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleState, intensity) == 0x02, "JfgRumbleState.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleState, target_intensity) == 0x04, "JfgRumbleState.target_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleState, timer) == 0x06, "JfgRumbleState.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgRumbleState, step) == 0x08, "JfgRumbleState.step offset mismatch");

/* 128-byte Flash EPROM page block used for buffered page reads/writes. */
typedef struct JfgFlashPage {
    s32 words[JFG_EPROM_FLASH_PAGE_BYTES / sizeof(s32)];
} JfgFlashPage;
STATIC_ASSERT(sizeof(JfgFlashPage) == JFG_EPROM_FLASH_PAGE_BYTES, "JfgFlashPage must be 128 bytes");

/* Game save buffer header slice (slot index stored at byte offset 3). */
typedef struct JfgEpromSaveBuffer {
    u8 reserved_00[3];
    u8 slot_index;
    u8 payload[JFG_EPROM_SLOT_DATA_BYTES - 4];
} JfgEpromSaveBuffer;
STATIC_ASSERT(sizeof(JfgEpromSaveBuffer) == JFG_EPROM_SLOT_DATA_BYTES, "JfgEpromSaveBuffer size mismatch");
STATIC_ASSERT(offsetof(JfgEpromSaveBuffer, slot_index) == 3, "JfgEpromSaveBuffer.slot_index offset mismatch");

/* 128-byte Global Flags Flash EPROM block with trailing 16-bit additive checksum. */
typedef struct JfgGlobalFlagsEprom {
    u8 flags[JFG_EPROM_GLOBAL_FLAGS_BYTES];
    u16 checksum;
} JfgGlobalFlagsEprom;
STATIC_ASSERT(sizeof(JfgGlobalFlagsEprom) == JFG_EPROM_FLASH_PAGE_BYTES, "JfgGlobalFlagsEprom must be 128 bytes");
STATIC_ASSERT(offsetof(JfgGlobalFlagsEprom, checksum) == JFG_EPROM_GLOBAL_FLAGS_BYTES, "JfgGlobalFlagsEprom.checksum offset mismatch");

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B00_H */
