#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B01_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B01_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/render.h"

/* N64 RDP/RSP display-list command opcodes and constants used by RCP helpers. */
#define JFG_GFX_CMD_OP_DL            0x06000000U
#define JFG_GFX_CMD_OP_LOAD_TILE_DL  0x07000000U
#define JFG_GFX_CMD_OP_TILE_MODE     0x07020010U
#define JFG_GFX_CMD_OP_TEXRECT_FLIP  0xB2000000U
#define JFG_GFX_CMD_OP_TEXRECT_COEFF 0xB3000000U
#define JFG_GFX_CMD_OP_SETOTHERMODE_L 0xB900031DU
#define JFG_GFX_CMD_OP_SETOTHERMODE_H_CLEAR 0xBA001402U
#define JFG_GFX_CMD_OP_TEXRECT       0xE4000000U
#define JFG_GFX_CMD_OP_RDPLOAD_MODE  0xEF30000FU
#define JFG_GFX_CMD_OP_SETSCISSOR    0xED000000U
#define JFG_GFX_CMD_OP_FILLRECT      0xF6000000U
#define JFG_GFX_CMD_OP_SETFILLCOLOR  0xF7000000U
#define JFG_GFX_CMD_OP_SETPRIMCOLOR  0xFA000000U
#define JFG_GFX_CMD_OP_SETCOMBINE    0xFCFFFFFFU
#define JFG_GFX_CMD_OP_SETZIMG       0xFE000000U
#define JFG_GFX_CMD_OP_SETCIMG       0xFF100000U

#define JFG_GFX_COMBINE_PRIM_LOW     0xFFFDF6FBU
#define JFG_GFX_OTHERMODE_L_XLU      0x0F0A4000U
#define JFG_GFX_ZBUF_FILL_VALUE      0xFFFCFFFCU
#define JFG_GFX_TEXRECT_UNIT_STEP    0x04000400U
#define JFG_GFX_SEG_COLOR_FB         0x01000000U
#define JFG_GFX_SEG_ZBUFFER          0x02000000U
#define JFG_GFX_SEG0_ADDR_OFFSET     0x80000000U

#define JFG_ROM_COPY_CHUNK_SIZE      0x5000

#define JFG_RCP_TASK_MODE_MAIN       0
#define JFG_RCP_TASK_MODE_CLONE      3
#define JFG_RCP_TASK_MODE_REFRACT    4
#define JFG_RCP_TASK_MODE_BLUR       5

#define JFG_RCP_FLAG_SP_TASK         0x00000003U
#define JFG_RCP_FLAG_DP_SP_TASK      0x00000023U
#define JFG_RCP_TASK_ID_MAIN         2
#define JFG_RCP_TASK_ID_CLONE        5
#define JFG_RCP_TASK_ID_REFRACT      6
#define JFG_RCP_TASK_ID_BLUR         7

#define JFG_RCP_COLOR_MAIN           0xFF0000FFU
#define JFG_RCP_COLOR_CLONE          0xFF00FFFFU
#define JFG_RCP_COLOR_REFRACT        0xFFFF00FFU
#define JFG_RCP_COLOR_BLUR           0x00FF00FFU

#define JFG_TILE_FLAG_FLIP_X         0x1000
#define JFG_TILE_FLAG_FLIP_Y         0x2000

/* Two-command RDP mode block indexed by rcpTileWriteX. */
typedef struct JfgTileRenderMode {
    JfgGfxCommand cmds[2];
} JfgTileRenderMode;
STATIC_ASSERT(sizeof(JfgTileRenderMode) == 0x10, "JfgTileRenderMode must be 16 bytes");

/* Texture descriptor header used by rcpMosaicClear, rcpTileWrite, and rcpTileWriteX. */
typedef struct JfgTextureHeader {
    u8 width;
    u8 height;
    u8 reserved_02[8];
    s16 cmd_count;
    JfgGfxCommand *dl_cmds;
} JfgTextureHeader;

/* Sprite/tile draw list entry terminated by tex == NULL. */
typedef struct JfgTileSpriteEntry {
    JfgTextureHeader *tex;
    s32 frame;
    s16 offset_x;
    s16 offset_y;
} JfgTileSpriteEntry;

/* Scheduler task reply payload returned via osRecvMesg in rcpWaitDP. */
typedef struct JfgRcpTaskReply {
    s32 reserved_00;
    s32 status;
} JfgRcpTaskReply;
STATIC_ASSERT(sizeof(JfgRcpTaskReply) == 8, "JfgRcpTaskReply must be 8 bytes");

/* Rareware-customized OSScTask layout populated by rcpFast3d. */
typedef struct JfgRcpScTask {
    struct JfgRcpScTask *next;
    u32 state;
    u32 flags;
    s32 framebuffer;
    s32 task_type;
    u32 task_flags;
    OpaquePtr ucode_boot;
    u32 ucode_boot_size;
    OpaquePtr ucode;
    u32 ucode_size;
    OpaquePtr ucode_data;
    u32 ucode_data_size;
    OpaquePtr dram_stack;
    u32 dram_stack_size;
    OpaquePtr output_buff;
    OpaquePtr output_buff_size;
    s32 data_ptr;
    s32 data_size;
    OpaquePtr yield_data_ptr;
    u32 yield_data_size;
    OpaquePtr msg_q;
    OpaquePtr msg;
    u32 debug_color_0;
    u32 debug_color_1;
    u32 priority_a;
    u32 priority_b;
    s32 msg_mode;
    s32 task_id;
} JfgRcpScTask;

typedef void (*JfgClearScreenCallback)(BytePtr *dl_cursor, s32 mtx_arg);

static inline JfgGfxCommand *rcpGetDlCursor(BytePtr *dl_cursor) {
    OpaquePtr raw = *dl_cursor;
    return raw;
}

static inline void rcpSetDlCursor(BytePtr *dl_cursor, JfgGfxCommand *dl) {
    OpaquePtr raw = dl;
    *dl_cursor = raw;
}

static inline void rcpEmitCmd(JfgGfxCommand **dl, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = *dl;
    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl = cmd + 1;
}

static inline u32 rcpPtrWord(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 rcpSegZeroAddr(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr + JFG_GFX_SEG0_ADDR_OFFSET;
}

static inline JfgRcpScTask *rcpGetTaskSlot(OpaquePtr base_raw, s32 toggle_idx) {
    JfgRcpScTask *tasks = base_raw;
    return &tasks[toggle_idx];
}

static inline JfgRcpTaskReply *rcpDecodeTaskReply(s32 msg_word) {
    return (JfgRcpTaskReply *)(intptr_t)msg_word;
}

static inline JfgTileRenderMode *rcpGetTileModeEntry(OpaquePtr table_raw, u32 mode_idx) {
    JfgTileRenderMode *modes = table_raw;
    return &modes[mode_idx];
}

static inline u32 rcpPackRgba5551Pair(s32 r, s32 g, s32 b) {
    u32 c16 = (u32)(((r << 8) & 0xF800) | ((g << 3) & 0x07C0) | ((b >> 2) & 0x003E) | 1);
    return c16 | (c16 << 16);
}

static inline u32 rcpBuildTexDlCmdWord(s32 cmd_count) {
    u32 count = (u32)cmd_count;
    return JFG_GFX_CMD_OP_LOAD_TILE_DL | ((count & 0xFFU) << 16) | ((count * 8U) & 0xFFFFU);
}

static inline void rcpInvokeClearCallback(u32 fn_addr, BytePtr *dl_cursor, s32 mtx_arg) {
    uintptr_t raw_addr = (uintptr_t)fn_addr;
    JfgClearScreenCallback fn = NULL;
    STATIC_ASSERT(sizeof(raw_addr) == sizeof(fn), "uintptr_t and function pointer must match size");
    memcpy(&fn, &raw_addr, sizeof(fn));
    fn(dl_cursor, mtx_arg);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B01_H */
