#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B00_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B00_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "types/jfg_helpers.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/menu/mod_menu_1.c and
 * src/game/modules/menu/mod_menu_1_ops.c (batch wave6b_mods_menu_b00).
 */

/* KSEG0 -> Segment-0 wrap base and RDP/Fast3D command encodings. */
#define JFG_INST_KSEG0_WRAP_BASE         0x80000000U
#define JFG_INST_DL_OP_MTX               0x01000040U
#define JFG_INST_DL_OP_VTX_BASE          0x04000094U
#define JFG_INST_DL_VTX_MODE_MASK        0x06U
#define JFG_INST_DL_VTX_BASE_FLAGS       0x70U
#define JFG_INST_DL_OP_TRI_SEGMENT       0x05110020U
#define JFG_INST_DL_OP_RDPPIPESYNC       0xE7000000U
#define JFG_INST_DL_OP_SETPRIMCOLOR      0xFA000000U
#define JFG_INST_DL_OP_SETENVCOLOR       0xFB000000U
#define JFG_INST_PRIM_RGB_WHITE          0xFFFFFF00U

/* Health meter geometry, vertex buffer, and timing constants. */
#define JFG_INST_HEALTH_VTX_BUF_BYTES    0x118
#define JFG_INST_HEALTH_VTX_HALF_BYTES   0x8CU
#define JFG_INST_HEALTH_VTX_BATCH_COUNT  12
#define JFG_INST_HEALTH_SEG_STRIDE_BYTES 0x20U
#define JFG_INST_HEALTH_RING_STEPS       14
#define JFG_INST_HEALTH_ANGLE_HOLD_IDX   6
#define JFG_INST_HEALTH_ANGLE_STEP       0x1555
#define JFG_INST_HEALTH_OUTER_RADIUS     38.0f
#define JFG_INST_HEALTH_INNER_RADIUS_1P  20.0f
#define JFG_INST_HEALTH_INNER_RADIUS_MP  14.0f
#define JFG_INST_HEALTH_SHOW_TICKS       0x384
#define JFG_INST_HEALTH_FADEIN_THRESH    0x2BD
#define JFG_INST_HEALTH_FADEOUT_THRESH   0xC8
#define JFG_INST_HEALTH_INIT_HP          0x3C
#define JFG_INST_HEALTH_MAX_PLAYERS      4
#define JFG_INST_HEALTH_MAX_SEGMENTS     12
#define JFG_INST_HEALTH_SEG_HP           5
#define JFG_INST_HEALTH_TEX_ID           5
#define JFG_INST_HEALTH_OBJ_SLOT         2
#define JFG_INST_HEALTH_BAR_SCALE_SENT   (-1000.0f)
#define JFG_INST_HEALTH_BAR_LERP         0.125f

/* Instrument message queue constants. */
#define JFG_INST_MSG_QUEUE_COUNT         4
#define JFG_INST_MSG_QUEUE_CAP           5
#define JFG_INST_MSG_SHOW_TICKS          120
#define JFG_INST_MSG_BAR_Y_HIDDEN        0x4B
#define JFG_INST_MSG_BAR_Y_SHOWN         0x1E
#define JFG_INST_MSG_BAR_WIDTH_MAX       0x56
#define JFG_INST_MSG_SLOT_1P             5
#define JFG_INST_MSG_1P_X_SHOWN          122.0f
#define JFG_INST_MSG_1P_X_HIDDEN         (-78.0f)

/* Time formatting and PAL framerate threshold. */
#define JFG_INST_PAL_FPS                 50
#define JFG_INST_FRAMES_PER_MINUTE       3600
#define JFG_INST_FRAMES_PER_SECOND       60
#define JFG_INST_MINUTES_PER_HOUR        60

/* World map initialization and icon table constants. */
#define JFG_MAP_RUNLINK_MOD_ID           5
#define JFG_MAP_WORLD_ENTRY_COUNT        11
#define JFG_MAP_WORLD_ENTRY_STRIDE       0x30U
#define JFG_MAP_ICON_MODE_2D             0U
#define JFG_MAP_ICON_END                 0xFFU
#define JFG_MAP_STARFIELD_PARAM_0        0x320
#define JFG_MAP_STARFIELD_PARAM_1        0x190
#define JFG_MAP_STARFIELD_PARAM_2        0x190
#define JFG_MAP_STARFIELD_PARAM_3        0x12C
#define JFG_MAP_STARFIELD_COLOR          0xFFFFFFFFU
#define JFG_MAP_STARFIELD_ALPHA          0xFFU
#define JFG_MAP_CAM_Y_OFFSET             120.0f
#define JFG_MAP_FIXED_POINT_SCALE        256.0f
#define JFG_MAP_GAME_FLAG_0              0
#define JFG_MAP_GAME_FLAG_2              2
#define JFG_MAP_CHAR_MASK                3U
#define JFG_MAP_FLAG_1C0_BIT             0x40U
#define JFG_MAP_FLAG_2AC_BIT             0x200U

/* Controller prefix passed in JfgInstActorObj->ctrl (+0x68). */
typedef struct JfgInstPlayerCtrl {
    s8 player_id;               /* 0x00 */
} JfgInstPlayerCtrl;

/* Minimal object header passed to instDrawHealth. */
typedef struct JfgInstActorObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgInstPlayerCtrl *ctrl;    /* 0x68 */
} JfgInstActorObj;

STATIC_ASSERT(offsetof(JfgInstActorObj, ctrl) == 0x68, "JfgInstActorObj.ctrl offset mismatch");

/* 10-byte compact health meter ring vertex written by instInitHealthMeter. */
typedef struct JfgInstHealthVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgInstHealthVtx;

STATIC_ASSERT(sizeof(JfgInstHealthVtx) == 0x0A, "JfgInstHealthVtx must be 10 bytes");
STATIC_ASSERT(offsetof(JfgInstHealthVtx, r) == 0x06, "JfgInstHealthVtx.r offset mismatch");

/* 4-byte 2D coordinate pair used in instrument layout tables. */
typedef struct JfgInstCoordPair {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
} JfgInstCoordPair;

STATIC_ASSERT(sizeof(JfgInstCoordPair) == 4, "JfgInstCoordPair must be 4 bytes");

/* 80-byte instrument message queue entry in msgQueues[4]. */
typedef struct JfgInstMsgQueue {
    s16 timer;                              /* 0x00 */
    s16 current_msg;                        /* 0x02 */
    u8 count;                               /* 0x04 */
    u8 write_idx;                           /* 0x05 */
    u8 read_idx;                            /* 0x06 */
    u8 locked;                              /* 0x07 */
    s16 msgs[JFG_INST_MSG_QUEUE_CAP];       /* 0x08..0x11 */
    u8 reserved_12[0x3C];                   /* 0x12..0x4D */
    s16 scroll_offset;                           /* 0x4E */
} JfgInstMsgQueue;

STATIC_ASSERT(sizeof(JfgInstMsgQueue) == 0x50, "JfgInstMsgQueue must be 80 bytes");
STATIC_ASSERT(offsetof(JfgInstMsgQueue, locked) == 0x07, "JfgInstMsgQueue.locked offset mismatch");
STATIC_ASSERT(offsetof(JfgInstMsgQueue, msgs) == 0x08, "JfgInstMsgQueue.msgs offset mismatch");
STATIC_ASSERT(offsetof(JfgInstMsgQueue, scroll_offset) == 0x4E, "JfgInstMsgQueue.scroll_offset offset mismatch");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgInstFrontObjSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
} JfgInstFrontObjSlot;

STATIC_ASSERT(sizeof(JfgInstFrontObjSlot) == 0x20, "JfgInstFrontObjSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgInstFrontObjSlot, pos) == 0x0C, "JfgInstFrontObjSlot.pos offset mismatch");

/* Map world icon table entry starting at gMod009_frontcleanupmap_data_15 (12 bytes). */
typedef struct JfgMapWorldIconDesc {
    u8 mode;                    /* 0x00 (0 = 2D sprite, 0xFF = end sentinel) */
    u8 slot_idx;                /* 0x01 */
    u8 world_id;                /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    f32 param_04;               /* 0x04 */
    s16 param_08;               /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
} JfgMapWorldIconDesc;

STATIC_ASSERT(sizeof(JfgMapWorldIconDesc) == 0x0C, "JfgMapWorldIconDesc must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMapWorldIconDesc, param_04) == 0x04, "JfgMapWorldIconDesc.param_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgMapWorldIconDesc, param_08) == 0x08, "JfgMapWorldIconDesc.param_08 offset mismatch");

/* 2D map world icon block at gMod009_frontcleanupmap_bss_1 (0x4E0 bytes per slot). */
typedef struct JfgMapWorldIcon2D {
    u8 reserved_00[0x4CC];      /* 0x000..0x4CB */
    s16 x;                      /* 0x4CC */
    s16 y;                      /* 0x4CE */
    u8 reserved_4D0[0x10];      /* 0x4D0..0x4DF */
} JfgMapWorldIcon2D;

STATIC_ASSERT(sizeof(JfgMapWorldIcon2D) == 0x4E0, "JfgMapWorldIcon2D must be 1248 bytes");
STATIC_ASSERT(offsetof(JfgMapWorldIcon2D, x) == 0x4CC, "JfgMapWorldIcon2D.x offset mismatch");
STATIC_ASSERT(offsetof(JfgMapWorldIcon2D, y) == 0x4CE, "JfgMapWorldIcon2D.y offset mismatch");

/* Frontend sub-state block pointed to by gMainExtData_206. */
typedef struct JfgMapFrontState {
    u8 reserved_00[0x3A];       /* 0x00..0x39 */
    s8 map_flag_3A;                /* 0x3A */
} JfgMapFrontState;

STATIC_ASSERT(offsetof(JfgMapFrontState, map_flag_3A) == 0x3A, "JfgMapFrontState.map_flag_3A offset mismatch");

/* Per-character save slice starting at offset 0x1D0 in mainGetGame(). */
typedef struct JfgMapCharSave {
    u16 level_word_00;          /* 0x00 (+0x1D0 in game save) */
    u8 reserved_02[0x64];       /* 0x02..0x65 */
    u16 flags_66;               /* 0x66 (+0x2AC when char_idx == 1) */
    u8 reserved_68[0x0E];       /* 0x68..0x75 */
} JfgMapCharSave;

STATIC_ASSERT(sizeof(JfgMapCharSave) == 0x76, "JfgMapCharSave must be 118 bytes");

/* Game save block returned by mainGetGame(). */
typedef struct JfgMapGameSave {
    u8 current_char;            /* 0x000 */
    u8 reserved_01[0x1BF];      /* 0x001..0x1BF */
    u16 flags_1c0;              /* 0x1C0 */
    u8 reserved_1C2[0x0E];      /* 0x1C2..0x1CF */
    JfgMapCharSave chars[3];    /* 0x1D0..0x331 */
} JfgMapGameSave;

STATIC_ASSERT(offsetof(JfgMapGameSave, flags_1c0) == 0x1C0, "JfgMapGameSave.flags_1c0 offset mismatch");
STATIC_ASSERT(offsetof(JfgMapGameSave, chars) == 0x1D0, "JfgMapGameSave.chars offset mismatch");
STATIC_ASSERT(offsetof(JfgMapGameSave, chars[1].flags_66) == 0x2AC, "JfgMapGameSave.chars[1].flags_66 offset mismatch");

/* Inline ABI and typed-array accessors (keeps .c files free of pointer casts). */
static inline BytePtr *jfgInstGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgInstMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline OpaquePtr jfgInstFrontMtxOpaque(void) {
    return (OpaquePtr)(uintptr_t)frontmtx;
}

static inline void jfgInstEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgInstMeterVtxSegAddr(u32 byte_offset) {
    return (u32)(uintptr_t)gMod006_instlockmsg_data_2 + JFG_INST_KSEG0_WRAP_BASE + byte_offset;
}

static inline u32 jfgInstTriBlockSegAddr(s32 block_index) {
    const u8 *base = (const u8 *)(const void *)&gMod006_instlockmsg_data_1;
    return (u32)(uintptr_t)(base + ((u32)block_index * JFG_INST_HEALTH_SEG_STRIDE_BYTES)) + JFG_INST_KSEG0_WRAP_BASE;
}

static inline OpaquePtr jfgInstGetMeterTexture(void) {
    return (OpaquePtr)(intptr_t)gMainExtData_189;
}

static inline s32 (*jfgInstHealthSegOffsets(void))[JFG_INST_HEALTH_MAX_SEGMENTS] {
    return (s32 (*)[JFG_INST_HEALTH_MAX_SEGMENTS])(void *)&gMod006_instlockmsg_bss_3;
}

static inline s16 *jfgInstHealthTimers(void) {
    return (s16 *)(void *)&gMod006_instlockmsg_bss_4;
}

static inline s16 *jfgInstHealthPrevHp(void) {
    return (s16 *)(void *)&gMod006_instlockmsg_bss_5;
}

static inline u8 *jfgInstHealthAlphas(void) {
    return (u8 *)(void *)&gMod006_instlockmsg_bss_6;
}

static inline const JfgInstCoordPair *jfgInstOffsetTable(s32 table_idx) {
    switch (table_idx) {
    case 0:
        return (const JfgInstCoordPair *)(const void *)&gMod006_instlockmsg_data_3;
    case 1:
        return (const JfgInstCoordPair *)(const void *)&gMod006_instlockmsg_data_4;
    default:
        return (const JfgInstCoordPair *)(const void *)&gMod006_instlockmsg_data_5;
    }
}

static inline const JfgInstCoordPair *jfgInstBasePosTable(void) {
    return (const JfgInstCoordPair *)(const void *)&gMod006_instlockmsg_data_6;
}

static inline JfgInstMsgQueue *jfgInstMsgQueues(void) {
    return (JfgInstMsgQueue *)(void *)&msgQueues;
}

static inline s8 *jfgInstMsgBarY(void) {
    return (s8 *)(void *)&gMod006_instlockmsg_bss_1;
}

static inline s16 *jfgInstMsgBarWidth(void) {
    return (s16 *)(void *)&gMod006_instlockmsg_bss_2;
}

static inline s32 jfgInstGetBarYAddr(void) {
    return (s32)(intptr_t)&gMod006_instlockmsg_bss_1;
}

static inline s32 jfgInstGetBarWidthAddr(void) {
    return (s32)(intptr_t)&gMod006_instlockmsg_bss_2;
}

static inline OpaquePtr jfgInstS32ToOpaque(s32 addr) {
    return (OpaquePtr)(intptr_t)addr;
}

static inline JfgInstFrontObjSlot *jfgInstCurrentObjects(void) {
    return (JfgInstFrontObjSlot *)(void *)&currentobjects;
}

static inline f64 jfgInstPalScaleFactorA(void) {
    const f64 *val = (const f64 *)(const void *)&gMod006_instlockmsg_data_21;
    return *val;
}

static inline f64 jfgInstPalScaleFactorB(void) {
    const f64 *val = (const f64 *)(const void *)&gMod006_instlockmsg_data_23;
    return *val;
}

static inline s16 *jfgMapDataList8(void) {
    return (s16 *)(void *)&gMod009_frontcleanupmap_data_8;
}

static inline s16 *jfgMapDataList9(void) {
    return (s16 *)(void *)&gMod009_frontcleanupmap_data_9;
}

static inline s16 *jfgMapDataList10(void) {
    return (s16 *)(void *)&gMod009_frontcleanupmap_data_10;
}

static inline s16 *jfgMapDataList11(void) {
    return (s16 *)(void *)&gMod009_frontcleanupmap_data_11;
}

static inline OpaquePtr jfgMapWorldEntryPtr(s32 index) {
    u8 *base = (u8 *)(void *)&gMod009_frontcleanupmap_data_14;
    return base + ((u32)index * JFG_MAP_WORLD_ENTRY_STRIDE);
}

static inline const JfgMapWorldIconDesc *jfgMapWorldIconTable(void) {
    return (const JfgMapWorldIconDesc *)(const void *)&gMod009_frontcleanupmap_data_15;
}

static inline JfgMapWorldIcon2D *jfgMapWorldIcons2D(void) {
    return (JfgMapWorldIcon2D *)(void *)&gMod009_frontcleanupmap_bss_1;
}

static inline JfgMapFrontState *jfgMapGetFrontState(void) {
    return gMainExtData_206;
}

static inline OpaquePtr jfgMapGetStep6Context(void) {
    return gMainExtData_204;
}

static inline u16 *jfgMapGameFlags2AC(JfgMapGameSave *save) {
    return &save->chars[1].flags_66;
}

static inline void jfgMapSetBss17Float(f32 val) {
    f32 *dst = (f32 *)(void *)&gMod009_frontcleanupmap_bss_17;
    *dst = val;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B00_H */
