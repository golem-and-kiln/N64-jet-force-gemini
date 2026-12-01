#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B17_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B17_H

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/menu/mod_menu_8.c (batch wave6b_mods_menu_b17).
 */

/* KSEG0 -> Segment-0 wrap base and Fast3D / RDP display-list encodings. */
#define JFG_MULTI_KSEG0_WRAP_BASE         0x80000000U
#define JFG_MULTI_DL_OP_VTX_BAR_BASE      0x04000030U
#define JFG_MULTI_DL_VTX_BAR_COUNT        4
#define JFG_MULTI_DL_VTX_MODE_MASK        0x06U
#define JFG_MULTI_DL_VTX_BASE_FLAGS       0x20U
#define JFG_MULTI_DL_CMD_VTX_SHADOW       0x07020010U
#define JFG_MULTI_DL_CMD_TRI_SHADOW       0x05110020U
#define JFG_MULTI_DL_OP_RDPPIPESYNC       0xE7000000U
#define JFG_MULTI_DL_OP_SETPRIMCOLOR      0xFA000000U
#define JFG_MULTI_DL_OP_SETENVCOLOR       0xFB000000U
#define JFG_MULTI_COLOR_SHADOW_ENV        0x00283260U
#define JFG_MULTI_COLOR_SHADOW_PRIM       0x001E5A00U
#define JFG_MULTI_COLOR_WHITE             0xFFFFFFFFU

/* Multiplayer scoreboard, instrument message bar, and radar constants. */
#define JFG_MULTI_MAX_PLAYERS             4
#define JFG_MULTI_SORT_BY_SCORE           0
#define JFG_MULTI_SORT_BY_TIME_ASC        1
#define JFG_MULTI_SORT_BY_TIME_DESC       2
#define JFG_MULTI_SORT_BY_POINTS          3
#define JFG_MULTI_SORT_BY_RANK            4

#define JFG_MULTI_INST_BAR_HIDDEN_Y       0x4B
#define JFG_MULTI_INST_BAR_MIN_WIDTH      2
#define JFG_MULTI_INST_MSG_NONE           (-1)
#define JFG_MULTI_INST_MSG_SCORE          0x9F
#define JFG_MULTI_INST_TEXT_SCORE_IDX     (0x27C / 4)
#define JFG_MULTI_INST_FONT_WIN_ID        1
#define JFG_MULTI_INST_FONT_ID            2
#define JFG_MULTI_INST_BAR_Y_OFFSET       0x3C
#define JFG_MULTI_INST_QUAD_X_LEFT        (-0x5E)
#define JFG_MULTI_INST_QUAD_X_RIGHT       0x42
#define JFG_MULTI_INST_SPRITE_SCALE       0.5f
#define JFG_MULTI_INST_SPRITE_FLIP_X      ((s16)-0x8000)

#define JFG_MULTI_RADAR_MODE_ALL          0U
#define JFG_MULTI_RADAR_MODE_SWEEP        1U
#define JFG_MULTI_RADAR_SWEEP_WRAP_THRESH 0x4E21
#define JFG_MULTI_RADAR_SWEEP_PREV_THRESH 0x4E20
#define JFG_MULTI_RADAR_FULL_CIRCLE       0x10000
#define JFG_MULTI_RADAR_HALF_CIRCLE       0x8000
#define JFG_MULTI_RADAR_POS_SCALE         100.0f
#define JFG_MULTI_RADAR_MAX_DIST          15.0f
#define JFG_MULTI_RADAR_ELEV_THRESH       30.0f
#define JFG_MULTI_RADAR_ELEV_BELOW        0U
#define JFG_MULTI_RADAR_ELEV_LEVEL        1U
#define JFG_MULTI_RADAR_ELEV_ABOVE        2U
#define JFG_MULTI_RADAR_ALPHA_MAX         0xFF
#define JFG_MULTI_RADAR_MIN_MESH_ALPHA    0x100

/* Multiplayer scoreboard slot (0xA0 bytes per player at &multiPlayer). */
typedef struct JfgMenuMultiPlayer {
    u16 kills_against[JFG_MULTI_MAX_PLAYERS]; /* 0x00..0x07 (self index = suicides) */
    u16 deaths_from[JFG_MULTI_MAX_PLAYERS];   /* 0x08..0x0F */
    s16 score;                                /* 0x10 */
    u8 character_type;                        /* 0x12 */
    u8 lives;                                 /* 0x13 */
    u8 rank;                                  /* 0x14 */
    s8 field_15;                              /* 0x15 */
    u8 char_state[0x76];                      /* 0x16..0x8B */
    u8 player_index;                          /* 0x8C */
    u8 reserved_8D[3];                        /* 0x8D..0x8F */
    u32 time_score;                           /* 0x90 */
    u16 points[4];                            /* 0x94..0x9B */
    u16 gold_points;                          /* 0x9C */
    u8 reserved_9E[2];                        /* 0x9E..0x9F */
} JfgMenuMultiPlayer;

STATIC_ASSERT(sizeof(JfgMenuMultiPlayer) == 0xA0, "JfgMenuMultiPlayer must be 160 bytes");
STATIC_ASSERT(offsetof(JfgMenuMultiPlayer, score) == 0x10, "JfgMenuMultiPlayer.score offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuMultiPlayer, rank) == 0x14, "JfgMenuMultiPlayer.rank offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuMultiPlayer, player_index) == 0x8C, "JfgMenuMultiPlayer.player_index offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuMultiPlayer, time_score) == 0x90, "JfgMenuMultiPlayer.time_score offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuMultiPlayer, gold_points) == 0x9C, "JfgMenuMultiPlayer.gold_points offset mismatch");

/* 80-byte instrument message queue entry in msgQueues[4]. */
typedef struct JfgMenuInstMsgQueue {
    s16 timer;                                /* 0x00 */
    s16 current_msg;                          /* 0x02 */
    u8 count;                                 /* 0x04 */
    u8 write_idx;                             /* 0x05 */
    u8 read_idx;                              /* 0x06 */
    u8 locked;                                /* 0x07 */
    s16 msgs[5];                              /* 0x08..0x11 */
    char text_buf[0x3C];                      /* 0x12..0x4D */
    s16 scroll_offset;                        /* 0x4E */
} JfgMenuInstMsgQueue;

STATIC_ASSERT(sizeof(JfgMenuInstMsgQueue) == 0x50, "JfgMenuInstMsgQueue must be 80 bytes");
STATIC_ASSERT(offsetof(JfgMenuInstMsgQueue, current_msg) == 0x02, "JfgMenuInstMsgQueue.current_msg offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuInstMsgQueue, text_buf) == 0x12, "JfgMenuInstMsgQueue.text_buf offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuInstMsgQueue, scroll_offset) == 0x4E, "JfgMenuInstMsgQueue.scroll_offset offset mismatch");

/* 10-byte vertex emitted to frontvtx for the instrument message bar background. */
typedef struct JfgMenuInstVtx {
    s16 x;                                    /* 0x00 */
    s16 y;                                    /* 0x02 */
    s16 z;                                    /* 0x04 */
    u8 r;                                     /* 0x06 */
    u8 g;                                     /* 0x07 */
    u8 b;                                     /* 0x08 */
    u8 a;                                     /* 0x09 */
} JfgMenuInstVtx;

STATIC_ASSERT(sizeof(JfgMenuInstVtx) == 0x0A, "JfgMenuInstVtx must be 10 bytes");

/* 44-byte 2D sprite descriptor passed on stack to camDo2DSprite. */
typedef struct JfgMenuInstSpriteObj {
    s16 rot_x;                                /* 0x00 */
    s16 rot_y;                                /* 0x02 */
    s16 rot_z;                                /* 0x04 */
    s16 flags_06;                             /* 0x06 */
    f32 scale;                                /* 0x08 */
    Vec3f pos;                                /* 0x0C..0x17 */
    u8 reserved_18[0x10];                     /* 0x18..0x27 */
    f32 sprite_param;                         /* 0x28 */
} JfgMenuInstSpriteObj;

STATIC_ASSERT(sizeof(JfgMenuInstSpriteObj) == 0x2C, "JfgMenuInstSpriteObj must be 44 bytes");
STATIC_ASSERT(offsetof(JfgMenuInstSpriteObj, scale) == 0x08, "JfgMenuInstSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuInstSpriteObj, pos) == 0x0C, "JfgMenuInstSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuInstSpriteObj, sprite_param) == 0x28, "JfgMenuInstSpriteObj.sprite_param offset mismatch");

/* Player runtime state slice at player_obj->state (+0x68). */
typedef struct JfgMenuMultiPlayerState {
    s8 player_idx;                            /* 0x00 */
    u8 reserved_01[0x10D];                    /* 0x01..0x10D */
    s16 hidden_flag;                          /* 0x10E */
} JfgMenuMultiPlayerState;

STATIC_ASSERT(offsetof(JfgMenuMultiPlayerState, hidden_flag) == 0x10E, "JfgMenuMultiPlayerState.hidden_flag offset mismatch");

/* Player object mesh slice inspected for transparency on multiplayer radar. */
typedef struct JfgMenuMultiMesh {
    u8 reserved_00[6];                        /* 0x00..0x05 */
    s16 alpha_06;                             /* 0x06 */
} JfgMenuMultiMesh;

STATIC_ASSERT(offsetof(JfgMenuMultiMesh, alpha_06) == 0x06, "JfgMenuMultiMesh.alpha_06 offset mismatch");

/* Player object prefix inspected by frontcleanupmultiinstruments_step_2. */
typedef struct JfgMenuMultiPlayerObj {
    u8 reserved_00[0x0C];                     /* 0x00..0x0B */
    Vec3f pos;                                /* 0x0C..0x17 */
    u8 reserved_18[0x34];                     /* 0x18..0x4B */
    JfgMenuMultiMesh *mesh;                   /* 0x4C */
    u8 reserved_50[0x18];                     /* 0x50..0x67 */
    JfgMenuMultiPlayerState *state;           /* 0x68 */
} JfgMenuMultiPlayerObj;

STATIC_ASSERT(offsetof(JfgMenuMultiPlayerObj, pos) == 0x0C, "JfgMenuMultiPlayerObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuMultiPlayerObj, mesh) == 0x4C, "JfgMenuMultiPlayerObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuMultiPlayerObj, state) == 0x68, "JfgMenuMultiPlayerObj.state offset mismatch");
#endif

/* 76-byte camera descriptor in the list returned by camGetListPtr. */
typedef struct JfgMenuMultiCamEntry {
    s16 yaw;                                  /* 0x00 */
    u8 reserved_02[0x4A];                     /* 0x02..0x4B */
} JfgMenuMultiCamEntry;

STATIC_ASSERT(sizeof(JfgMenuMultiCamEntry) == 0x4C, "JfgMenuMultiCamEntry must be 76 bytes");

/* 4-byte radar blip record in 4x4 grid at gMod061_frontcleanupmultiinstrum_bss_8. */
typedef struct JfgMenuRadarBlip {
    s8 rel_x;                                 /* 0x00 */
    s8 rel_y;                                 /* 0x01 */
    u8 alpha;                                 /* 0x02 */
    u8 elev_tier;                             /* 0x03 */
} JfgMenuRadarBlip;

STATIC_ASSERT(sizeof(JfgMenuRadarBlip) == 4, "JfgMenuRadarBlip must be 4 bytes");

/* Zero-cast ABI and global adapters (keeps .c files free of pointer casts). */
static inline JfgMenuMultiPlayer *jfgMenuMultiPlayers(void) {
    return (JfgMenuMultiPlayer *)(void *)&multiPlayer;
}

static inline JfgMenuMultiPlayer **jfgMenuOrderedPlayers(void) {
    return (JfgMenuMultiPlayer **)(void *)&orderedPlayers;
}

static inline JfgMenuInstMsgQueue *jfgMenuInstMsgQueues(void) {
    return (JfgMenuInstMsgQueue *)(void *)&msgQueues;
}

static inline const JfgMenuMultiPlayerState *jfgMenuPlayerStateFromBytes(BytePtr raw) {
    return (const JfgMenuMultiPlayerState *)(const void *)raw;
}

static inline JfgMenuMultiPlayerObj **jfgMenuPlayerObjsFromBytes(BytePtr *raw) {
    return (JfgMenuMultiPlayerObj **)(void *)raw;
}

static inline s8 *jfgMenuInstBarY(void) {
    return (s8 *)(intptr_t)instGetBarY();
}

static inline s16 *jfgMenuInstBarWidth(void) {
    return (s16 *)(intptr_t)instGetBarWidth();
}

static inline BytePtr *jfgMenuFrontGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenuFrontMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgMenuFrontMtxS32Cursor(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline BytePtr *jfgMenuFrontVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline s32 jfgMenuFrontMtxPtrWord(void) {
    return (s32)(intptr_t)&frontmtx;
}

static inline s32 jfgMenuFrontVtxPtrWord(void) {
    return (s32)(intptr_t)&frontvtx;
}

static inline JfgMenuInstVtx *jfgMenuFrontVtxStream(void) {
    return (JfgMenuInstVtx *)(uintptr_t)frontvtx;
}

static inline void jfgMenuEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;

    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgMenuDataAddr(const void *sym) {
    return (u32)(uintptr_t)sym;
}

static inline const char *jfgMenuConstStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline const char *jfgMenuFrontTextStr(s32 text_id) {
    return (const char *)(uintptr_t)(u32)front_text[text_id];
}

static inline s32 jfgMenuFontStringWidth(char *str, s32 font_id, s32 scale) {
    return fontStringWidth((BytePtr)str, font_id, scale);
}

static inline void jfgMenuFontWindowAddStringXY(
    s32 window_id,
    s32 x,
    s32 y,
    const char *str,
    s32 flag_a,
    s32 flag_b
) {
    fontWindowAddStringXY(window_id, x, y, (s32)(intptr_t)str, flag_a, flag_b);
}

static inline const JfgMenuMultiCamEntry *jfgMenuCamList(void) {
    return (const JfgMenuMultiCamEntry *)(const void *)camGetListPtr();
}

/* TODO: jfg_overlay_globals.h types gMod061_frontcleanupmultiinstrum_data_9 as s32 instead of s16. */
static inline s16 *jfgMenuRadarSweepAnglePtr(void) {
    return (s16 *)(void *)&gMod061_frontcleanupmultiinstrum_data_9;
}

static inline JfgMenuRadarBlip (*jfgMenuRadarBlips(void))[JFG_MULTI_MAX_PLAYERS] {
    return (JfgMenuRadarBlip (*)[JFG_MULTI_MAX_PLAYERS])(void *)&gMod061_frontcleanupmultiinstrum_bss_8;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B17_H */
