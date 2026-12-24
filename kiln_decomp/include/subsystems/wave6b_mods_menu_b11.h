#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B11_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B11_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global adapters for
 * src/game/modules/menu/mod_menu_6_helpers.c (batch wave6b_mods_menu_b11).
 */

/* Options slider bar constants (mod_037). */
#define JFG_OPT_SLIDER_STEP             8
#define JFG_OPT_SLIDER_MAX              0x100
#define JFG_OPT_SLIDER_BASE_X           0xA0
#define JFG_OPT_SLIDER_Y_OFFSET         0x17
#define JFG_OPT_SLIDER_X_OFFSET         0x12
#define JFG_OPT_SLIDER_SPRITE_Y_OFF     0x19
#define JFG_OPT_SLIDER_TICK_START_X     0xB2
#define JFG_OPT_SLIDER_TICK_Y_OFF       0x10
#define JFG_OPT_SLIDER_OBJ_ID           0x2A
#define JFG_OPT_SLIDER_FULL_WIDTH       38.0f
#define JFG_OPT_SLIDER_TICK_WIDTH       21.0f
#define JFG_OPT_SLIDER_INV_MAX          0.00390625f
#define JFG_OPT_COLOUR_CYCLE_ID         0x39
#define JFG_OPT_COLOUR_CYCLE_PERIOD     0x3C
#define JFG_OPT_COLOUR_CYCLE_SCALE      38
#define JFG_OPT_SLIDER_BAR_STEP_PX      3
#define JFG_OPT_SLIDER_TICK_STEP_PX     4
#define JFG_OPT_SLIDER_TICK_SLICE       7
#define JFG_OPT_SLIDER_TICK_SEGMENTS    3
#define JFG_OPT_DL_CALL_CMD             0x07020010U
#define JFG_OPT_DL_SETPRIMCOLOR         0xFA000000U
#define JFG_OPT_DL_FILLRECT_OP          0xF6000000U

/* Multiplayer post-match stats constants (mod_040). */
#define JFG_MSTATS_PANEL_SLIDE_LEFT     (-0xDC)
#define JFG_MSTATS_PANEL_SLIDE_RIGHT    0x17C
#define JFG_MSTATS_PANEL_TARGET_X       0x50
#define JFG_MSTATS_PANEL_SLIDE_SPEED    16
#define JFG_MSTATS_INTRO_DELAY_INIT     0x1E
#define JFG_MSTATS_SCORE_CAP            0xC350
#define JFG_MSTATS_TILT_TARGET          0x10000
#define JFG_MSTATS_TILT_FLIP_THRESHOLD  0xB700
#define JFG_MSTATS_TILT_FLAGS           0x2006
#define JFG_MSTATS_TILT_SCALE           0x1000
#define JFG_MSTATS_CAM_FOV              52.0f
#define JFG_MSTATS_CUBE_ANIM_STEP       (-0.02f)
#define JFG_MSTATS_OBJ_CUBE             0x2E
#define JFG_MSTATS_OBJ_BG_GRID          0x1F
#define JFG_MSTATS_TITLE_COUNT          8
#define JFG_MSTATS_TITLE_X              0x7D
#define JFG_MSTATS_TITLE_Y              0x31
#define JFG_MSTATS_FADE_SPEED           8
#define JFG_MSTATS_ALPHA_MAX            0xFF
#define JFG_MSTATS_BAR_TICK_FRAMES      0x0C
#define JFG_MSTATS_ROW_START_Y          0x64
#define JFG_MSTATS_ROW_STEP_Y           0x1A
#define JFG_MSTATS_SCORE_X_OFFSET       0x58
#define JFG_MSTATS_COUNT_X_OFFSET       0x2A
#define JFG_MSTATS_PIP_X_OFFSET         0x1C
#define JFG_MSTATS_PIP_Y_OFFSET         5
#define JFG_MSTATS_PIP_STEP_Y           4.0f
#define JFG_MSTATS_CHAR_ICON_OFFSET_X   40.0f
#define JFG_MSTATS_BADGE_SCALE          0.75f
#define JFG_MSTATS_SFX_TICK             0x1C3
#define JFG_MSTATS_SFX_PAGE             0x1C4
#define JFG_MSTATS_BTN_CONFIRM          0x8000U
#define JFG_MSTATS_MODE_14              0x14
#define JFG_MSTATS_MODE_16              0x16
#define JFG_MSTATS_TEXT_COLON_WORD      (0x538 / 4)
#define JFG_MSTATS_PTR_RANK_BADGE       (0x208 / 4)
#define JFG_MSTATS_PTR_CHAR_ICON        (0x20C / 4)
#define JFG_MSTATS_PTR_BAR_PIP          (0x214 / 4)
#define JFG_MSTATS_TITLE_KILL_DEATH     0x17B
#define JFG_MSTATS_TITLE_MODE_14        0x17C
#define JFG_MSTATS_TITLE_MODE_16        0x17E
#define JFG_MSTATS_CUBE_FACE_SLOT_TAG   4U
#define JFG_MSTATS_PAGE_MAIN            1
#define JFG_MSTATS_PAGE_SUB_A           2
#define JFG_MSTATS_PAGE_SUB_B           3
#define JFG_MSTATS_PAGE_PODIUM          4
#define JFG_MSTATS_PAGE_EXIT            5

/* 16-byte colour-cycle runtime state passed to initColourCycle / updateColourCycle. */
typedef struct JfgB11ColourCycle {
    s32 step_idx;               /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 rgba[4];                 /* 0x08 */
    OpaquePtr table;            /* 0x0C */
} JfgB11ColourCycle;

STATIC_ASSERT(offsetof(JfgB11ColourCycle, rgba) == 0x08, "JfgB11ColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB11ColourCycle) == 0x10, "JfgB11ColourCycle must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB11ColourCycle, table) == 0x0C, "JfgB11ColourCycle.table offset mismatch");
#endif

/* 44-byte 2D sprite descriptor passed to camDo2DSprite. */
typedef struct Wave6bModsMenuJfgMultiStatsSpriteInst {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[16];         /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} Wave6bModsMenuJfgMultiStatsSpriteInst;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMultiStatsSpriteInst) == 0x2C, "JfgMultiStatsSpriteInst must be 44 bytes");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsSpriteInst, scale) == 0x08, "JfgMultiStatsSpriteInst.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsSpriteInst, pos) == 0x0C, "JfgMultiStatsSpriteInst.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsSpriteInst, sprite_param) == 0x28, "JfgMultiStatsSpriteInst.sprite_param offset mismatch");

/* Cube tilt-list entry stored at gMod040_frontmultistatsbargettil_bss_8. */
typedef struct JfgMultiStatsTilt {
    s16 flags;                  /* 0x00 */
    s16 angle;                  /* 0x02 */
    s16 scale;                  /* 0x04 */
} JfgMultiStatsTilt;

STATIC_ASSERT(sizeof(JfgMultiStatsTilt) == 0x06, "JfgMultiStatsTilt must be 6 bytes");
STATIC_ASSERT(offsetof(JfgMultiStatsTilt, angle) == 0x02, "JfgMultiStatsTilt.angle offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsTilt, scale) == 0x04, "JfgMultiStatsTilt.scale offset mismatch");

/* Multiplayer scoreboard entry referenced by orderedPlayers[]. */
typedef struct Wave6bModsMenuJfgMultiStatsPlayer {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s16 net_score;              /* 0x10 */
    u8 reserved_12[0x02];       /* 0x12..0x13 */
    u8 rank;                    /* 0x14 */
    u8 reserved_15[0x77];       /* 0x15..0x8B */
    u8 player_id;               /* 0x8C */
    u8 reserved_8D[0x03];       /* 0x8D..0x8F */
    s32 time_or_acc;            /* 0x90 */
    u16 place_counts[4];        /* 0x94..0x9B */
    u16 total_points;           /* 0x9C */
    u8 reserved_9E[0x02];       /* 0x9E..0x9F */
} Wave6bModsMenuJfgMultiStatsPlayer;

STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsPlayer, net_score) == 0x10, "JfgMultiStatsPlayer.net_score offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsPlayer, rank) == 0x14, "JfgMultiStatsPlayer.rank offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsPlayer, player_id) == 0x8C, "JfgMultiStatsPlayer.player_id offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsPlayer, place_counts) == 0x94, "JfgMultiStatsPlayer.place_counts offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMultiStatsPlayer, total_points) == 0x9C, "JfgMultiStatsPlayer.total_points offset mismatch");
STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMultiStatsPlayer) == 0xA0, "JfgMultiStatsPlayer must be 160 bytes");

/* Animated cube mesh sub-part descriptor referenced by JfgMultiStatsMesh. */
typedef struct JfgMultiStatsMeshPart {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 uv_scale;               /* 0x16 */
} JfgMultiStatsMeshPart;

STATIC_ASSERT(offsetof(JfgMultiStatsMeshPart, uv_scale) == 0x16, "JfgMultiStatsMeshPart.uv_scale offset mismatch");

/* 8-byte part table entry inside JfgMultiStatsMesh.parts[]. */
typedef struct JfgMultiStatsMeshPartSlot {
    JfgMultiStatsMeshPart *part;/* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgMultiStatsMeshPartSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMultiStatsMeshPartSlot) == 0x08, "JfgMultiStatsMeshPartSlot must be 8 bytes");
#endif

/* Mesh header slice for the rotating stats cube object. */
typedef struct JfgMultiStatsMesh {
    u8 reserved_00[0x18];               /* 0x00..0x17 */
    JfgMultiStatsMeshPartSlot *parts;   /* 0x18 */
    u8 reserved_1C[0x10];               /* 0x1C..0x2B */
    u8 slot_count;                      /* 0x2C */
} JfgMultiStatsMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiStatsMesh, parts) == 0x18, "JfgMultiStatsMesh.parts offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsMesh, slot_count) == 0x2C, "JfgMultiStatsMesh.slot_count offset mismatch");
#endif

/* 8-byte animated texture slot inside JfgMultiStatsSubState.anim_slots[]. */
typedef struct JfgMultiStatsAnimSlot {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    u32 tag_04;                 /* 0x04 */
} JfgMultiStatsAnimSlot;

STATIC_ASSERT(sizeof(JfgMultiStatsAnimSlot) == 0x08, "JfgMultiStatsAnimSlot must be 8 bytes");

/* Cube animation sub-state referenced by *(cube_obj->state_6C). */
typedef struct JfgMultiStatsSubState {
    JfgMultiStatsMesh *mesh;            /* 0x00 */
    u8 reserved_04[0x06];               /* 0x04..0x09 */
    s8 frame_delta;                     /* 0x0A */
    s8 slot_idx;                        /* 0x0B */
    u8 reserved_0C[0x68];               /* 0x0C..0x73 */
    JfgMultiStatsAnimSlot *anim_slots;  /* 0x74 */
    s16 *uv_out_ptrs[4];                /* 0x78..0x87 */
} JfgMultiStatsSubState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiStatsSubState, frame_delta) == 0x0A, "JfgMultiStatsSubState.frame_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsSubState, slot_idx) == 0x0B, "JfgMultiStatsSubState.slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsSubState, anim_slots) == 0x74, "JfgMultiStatsSubState.anim_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsSubState, uv_out_ptrs) == 0x78, "JfgMultiStatsSubState.uv_out_ptrs offset mismatch");
#endif

/* Animated 3D cube object header slice (gMainExtData_212). */
typedef struct JfgMultiStatsObj {
    u8 reserved_00[0x6C];               /* 0x00..0x6B */
    JfgMultiStatsSubState **state_6C;   /* 0x6C */
} JfgMultiStatsObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiStatsObj, state_6C) == 0x6C, "JfgMultiStatsObj.state_6C offset mismatch");
#endif

/* Display-list / ABI inline adapters (keeps .c files free of pointer casts). */
static inline BytePtr *jfgB11GfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgB11MtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgB11MtxS32Cursor(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline BytePtr *jfgB11VtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline void jfgB11EmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)(u32)frontgfx;
    frontgfx += (s32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgB11DataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgB11PrintXY(BytePtr *dl_cursor, s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_word);
}

static inline void jfgB11PrintXYStr(BytePtr *dl_cursor, s32 x, s32 y, const char *str, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)str);
}

static inline void jfgB11FormatS32(char *dst, const void *fmt_sym, s32 val) {
    /* TODO: binary calls sprintf(dst, fmt, val) with format string stored in .data symbol. */
    sprintf(dst, (const char *)fmt_sym, val);
}

/* mod_037 options slider data accessor. */
static inline const u32 *jfgMod037BarColors(void) {
    return (const u32 *)(const void *)&gMod037_frontcleanupoptionspage_data_15;
}

/* mod_040 global and table accessors (matches binary RDRAM types). */
static inline s16 *jfgMod040ListA(void) {
    return (s16 *)(void *)&gMod040_frontmultistatsbargettil_data_1;
}

static inline s16 *jfgMod040ListB(void) {
    return (s16 *)(void *)&gMod040_frontmultistatsbargettil_data_2;
}

static inline s16 *jfgMod040ListC(void) {
    return (s16 *)(void *)&gMod040_frontmultistatsbargettil_data_3;
}

static inline const s8 *jfgMod040RankPoints(void) {
    return (const s8 *)(const void *)&gMod040_frontmultistatsbargettil_data_5;
}

static inline Wave6bModsMenuJfgMultiStatsPlayer **jfgMod040OrderedPlayers(void) {
    return (Wave6bModsMenuJfgMultiStatsPlayer **)(void *)&orderedPlayers;
}

static inline JfgMultiStatsObj *jfgMod040CubeObj(void) {
    return (JfgMultiStatsObj *)gMainExtData_212;
}

static inline s32 jfgMod040FrontendPtrWord(s32 word_index) {
    const s32 *ptrs = (const s32 *)(const void *)&frontendptrs;
    return ptrs[word_index];
}

static inline s16 jfgMod040GetPanelInX(void) {
    s16 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_1, sizeof(val));
    return val;
}

static inline void jfgMod040SetPanelInX(s16 val) {
    memcpy(&gMod040_frontmultistatsbargettil_bss_1, &val, sizeof(val));
}

static inline s16 jfgMod040GetPanelX(s32 row_parity) {
    return ((row_parity & 1) == 0) ? jfgMod040GetPanelInX() : gMod040_frontmultistatsbargettil_bss_2;
}

static inline s8 jfgMod040GetCurPage(void) {
    s8 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_3, sizeof(val));
    return val;
}

static inline void jfgMod040SetCurPage(s8 val) {
    memcpy(&gMod040_frontmultistatsbargettil_bss_3, &val, sizeof(val));
}

static inline s8 jfgMod040GetNextPage(void) {
    s8 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_4, sizeof(val));
    return val;
}

static inline void jfgMod040SetNextPage(s8 val) {
    memcpy(&gMod040_frontmultistatsbargettil_bss_4, &val, sizeof(val));
}

static inline s16 *jfgMod040PageTitles(void) {
    return (s16 *)(void *)&gMod040_frontmultistatsbargettil_bss_5;
}

static inline u8 *jfgMod040PageTitleAlphas(void) {
    return (u8 *)(void *)&gMod040_frontmultistatsbargettil_bss_6;
}

static inline JfgMultiStatsTilt *jfgMod040TiltList(void) {
    return (JfgMultiStatsTilt *)(void *)&gMod040_frontmultistatsbargettil_bss_8;
}

static inline s8 jfgMod040GetActiveFace(void) {
    s8 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_11, sizeof(val));
    return val;
}

static inline void jfgMod040SetActiveFace(s8 val) {
    memcpy(&gMod040_frontmultistatsbargettil_bss_11, &val, sizeof(val));
}

static inline s16 jfgMod040GetBarTickTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_13, sizeof(val));
    return val;
}

static inline void jfgMod040SetBarTickTimer(s16 val) {
    memcpy(&gMod040_frontmultistatsbargettil_bss_13, &val, sizeof(val));
}

static inline u16 *jfgMod040BarCounts(void) {
    return (u16 *)(void *)&gMod040_frontmultistatsbargettil_bss_14;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B11_H */
