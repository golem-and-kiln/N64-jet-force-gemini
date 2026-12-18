#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B10_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B10_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and inline ABI/global accessors for
 * src/game/modules/menu/mod_menu_6_ext.c and src/game/modules/menu/mod_menu_6_extra.c
 * (batch wave6b_mods_menu_b10).
 */

/* Display list / RCP constants. */
#define JFG_STATS_KSEG0_WRAP_BASE            0x80000000U
#define JFG_STATS_DL_CMD_SETPRIMCOLOR        0xFA000000U
#define JFG_STATS_DL_CMD_SETENVCOLOR         0xFB000000U
#define JFG_STATS_DL_CMD_SETCOMBINE_HI       0xFC767EECU
#define JFG_STATS_DL_CMD_SETCOMBINE_LO       0xFFFDF6FBU
#define JFG_STATS_DL_CMD_SETOTHERMODE_H      0xBA001402U
#define JFG_STATS_DL_CMD_SETOTHERMODE_L_HI   0xEF082C0FU
#define JFG_STATS_DL_CMD_SETOTHERMODE_L_LO   0x00504240U
#define JFG_STATS_DL_CMD_TRI_BATCH           0x05110020U
#define JFG_STATS_DL_CMD_VTX_BASE            0x04000062U
#define JFG_STATS_DL_PRIM_WHITE              0xFFFFFFFFU
#define JFG_STATS_DL_PRIM_GLOW_ALPHA_HI      0x001A0000U
#define JFG_STATS_DL_VTX_LEN_FLAG            0x48U
#define JFG_STATS_DL_VTX_ALIGN_MASK          0x06U

/* Multiplayer stats screen layout & state constants. */
#define JFG_STATS_MAX_PLAYERS                4
#define JFG_STATS_SLIDE_SPEED_SHIFT          4
#define JFG_STATS_SLIDE_OFFSCREEN_X          (-0xDC)
#define JFG_STATS_PANEL_REST_X               0x50
#define JFG_STATS_HEADER_Y                   0x54
#define JFG_STATS_ROW_START_Y                0x64
#define JFG_STATS_GRID_ROW_START_Y           0x6E
#define JFG_STATS_ROW_STEP_Y                 0x1A
#define JFG_STATS_BAR_TICK_Y_OFFSET          5
#define JFG_STATS_BAR_STEP_INTERVAL_SLOW     0x0C
#define JFG_STATS_BAR_STEP_INTERVAL_FAST     7
#define JFG_STATS_CROWN_THRESHOLD            0x15
#define JFG_STATS_MAX_BAR_GROUPS             5

#define JFG_STATS_MODE_TIME_LIMIT            0x14
#define JFG_STATS_MODE_TIME_SUB              0x15
#define JFG_STATS_MODE_ALT                   0x16

#define JFG_STATS_PAGE_1                     1
#define JFG_STATS_PAGE_2                     2
#define JFG_STATS_PAGE_3                     3
#define JFG_STATS_PAGE_4                     4
#define JFG_STATS_PAGE_5                     5

#define JFG_STATS_TITLE_TIME                 0x17C
#define JFG_STATS_TITLE_ALT                  0x17D
#define JFG_STATS_TITLE_KILLS                0x181
#define JFG_STATS_TITLE_DEFAULT              0x17

#define JFG_STATS_TEXT_VS_COLON              (0x538 / 4)

#define JFG_STATS_FE_PTR_RANK_ICONS          (0x208 / 4)
#define JFG_STATS_FE_PTR_CHAR_ICONS          (0x20C / 4)
#define JFG_STATS_FE_PTR_BAR_TICK            (0x214 / 4)
#define JFG_STATS_FE_PTR_CROWN_ICON          (0x218 / 4)

#define JFG_STATS_BTN_NEXT                   0x8000U
#define JFG_STATS_BTN_BACK                   0x4000U

#define JFG_STATS_SFX_BAR_TICK               0x1C3
#define JFG_STATS_SFX_CROWN                  0x47

/* Character badge constants. */
#define JFG_BADGE_SLOT_PRIMARY               0x0B
#define JFG_BADGE_SLOT_SECONDARY             0x31
#define JFG_BADGE_QUAD_COUNT                 4
#define JFG_BADGE_VTX_COUNT                  9
#define JFG_BADGE_TEX_MAP_OFFSET             0x20
#define JFG_BADGE_TRI_CHUNK_STRIDE           0x20
#define JFG_BADGE_PAL_VIDEO_BIT              1

/* 160-byte multiplayer scoreboard entry at &multiPlayer. */
typedef struct JfgMultiStatsPlayer {
    u16 kills_against[JFG_STATS_MAX_PLAYERS];  /* 0x00..0x07 */
    u16 deaths_from[JFG_STATS_MAX_PLAYERS];    /* 0x08..0x0F */
    s16 score;                                 /* 0x10..0x11 */
    u8 reserved_12[2];                         /* 0x12..0x13 */
    u8 rank;                                   /* 0x14 */
    u8 reserved_15[0x77];                      /* 0x15..0x8B */
    u8 player_id;                              /* 0x8C */
    u8 reserved_8D[3];                         /* 0x8D..0x8F */
    s32 time_ticks;                            /* 0x90..0x93 */
    u16 hits_against[JFG_STATS_MAX_PLAYERS];   /* 0x94..0x9B */
    u16 total_score;                           /* 0x9C..0x9D */
    u8 reserved_9E[2];                         /* 0x9E..0x9F */
} JfgMultiStatsPlayer;

STATIC_ASSERT(offsetof(JfgMultiStatsPlayer, kills_against) == 0x00, "JfgMultiStatsPlayer.kills_against mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsPlayer, player_id) == 0x8C, "JfgMultiStatsPlayer.player_id mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsPlayer, time_ticks) == 0x90, "JfgMultiStatsPlayer.time_ticks mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsPlayer, hits_against) == 0x94, "JfgMultiStatsPlayer.hits_against mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsPlayer, total_score) == 0x9C, "JfgMultiStatsPlayer.total_score mismatch");
STATIC_ASSERT(sizeof(JfgMultiStatsPlayer) == 0xA0, "JfgMultiStatsPlayer must be 160 bytes");

/* 44-byte 2D sprite descriptor passed on stack to camDo2DSprite. */
typedef struct JfgMultiStatsSpriteInst {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} JfgMultiStatsSpriteInst;

STATIC_ASSERT(offsetof(JfgMultiStatsSpriteInst, scale) == 0x08, "JfgMultiStatsSpriteInst.scale mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsSpriteInst, pos) == 0x0C, "JfgMultiStatsSpriteInst.pos mismatch");
STATIC_ASSERT(offsetof(JfgMultiStatsSpriteInst, sprite_param) == 0x28, "JfgMultiStatsSpriteInst.sprite_param mismatch");
STATIC_ASSERT(sizeof(JfgMultiStatsSpriteInst) == 0x2C, "JfgMultiStatsSpriteInst must be 44 bytes");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMultiStatsFrontSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    f32 extra;                  /* 0x18 */
    u8 flags_1C[4];             /* 0x1C..0x1F */
} JfgMultiStatsFrontSlot;

STATIC_ASSERT(offsetof(JfgMultiStatsFrontSlot, def_idx) == 0x06, "JfgMultiStatsFrontSlot.def_idx mismatch");
STATIC_ASSERT(sizeof(JfgMultiStatsFrontSlot) == 0x20, "JfgMultiStatsFrontSlot must be 32 bytes");

/* 48-byte quad corner positions used to build the 3x3 badge glow vertex grid. */
typedef struct JfgBadgeQuadBox {
    Vec3f top_left;             /* 0x00..0x0B */
    Vec3f top_right;            /* 0x0C..0x17 */
    Vec3f bottom_left;          /* 0x18..0x23 */
    Vec3f bottom_right;         /* 0x24..0x2F */
} JfgBadgeQuadBox;

STATIC_ASSERT(offsetof(JfgBadgeQuadBox, top_right) == 0x0C, "JfgBadgeQuadBox.top_right mismatch");
STATIC_ASSERT(offsetof(JfgBadgeQuadBox, bottom_left) == 0x18, "JfgBadgeQuadBox.bottom_left mismatch");
STATIC_ASSERT(offsetof(JfgBadgeQuadBox, bottom_right) == 0x24, "JfgBadgeQuadBox.bottom_right mismatch");
STATIC_ASSERT(sizeof(JfgBadgeQuadBox) == 0x30, "JfgBadgeQuadBox must be 48 bytes");

/* Animation/matrix sub-state pointed to by *(badge_obj->sub_states). */
typedef struct JfgBadgeSubState {
    OpaquePtr mesh;             /* 0x00 */
    u8 reserved_04[6];          /* 0x04..0x09 */
    s8 frame_delta;             /* 0x0A */
    s8 mtx_idx;                 /* 0x0B */
    u8 reserved_0C[4];          /* 0x0C..0x0F */
    s32 *mtx_list[22];          /* 0x10..0x67 */
    JfgBadgeQuadBox *quad_box;  /* 0x68 */
} JfgBadgeSubState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBadgeSubState, frame_delta) == 0x0A, "JfgBadgeSubState.frame_delta mismatch");
STATIC_ASSERT(offsetof(JfgBadgeSubState, mtx_list) == 0x10, "JfgBadgeSubState.mtx_list mismatch");
STATIC_ASSERT(offsetof(JfgBadgeSubState, quad_box) == 0x68, "JfgBadgeSubState.quad_box mismatch");
#endif

/* Frontend badge object instance slice. */
typedef struct JfgBadgeObj {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x0E];       /* 0x2C..0x39 */
    s8 tex_frame;               /* 0x3A */
    u8 reserved_3B[0x19];       /* 0x3B..0x53 */
    OpaquePtr light_data;       /* 0x54 */
    u8 reserved_58[0x14];       /* 0x58..0x6B */
    JfgBadgeSubState **sub_states; /* 0x6C */
} JfgBadgeObj;

STATIC_ASSERT(offsetof(JfgBadgeObj, anim_frame) == 0x28, "JfgBadgeObj.anim_frame mismatch");
STATIC_ASSERT(offsetof(JfgBadgeObj, tex_frame) == 0x3A, "JfgBadgeObj.tex_frame mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBadgeObj, light_data) == 0x54, "JfgBadgeObj.light_data mismatch");
STATIC_ASSERT(offsetof(JfgBadgeObj, sub_states) == 0x6C, "JfgBadgeObj.sub_states mismatch");
#endif

/* 10-byte compact vertex used for the 3x3 badge overlay grid. */
typedef struct JfgBadgeVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 rgba[4];                 /* 0x06..0x09 */
} JfgBadgeVertex;

STATIC_ASSERT(sizeof(JfgBadgeVertex) == 0x0A, "JfgBadgeVertex must be 10 bytes");

/* Display-list / ABI inline adapters (keeps .c files free of pointer casts). */
static inline void jfgMenuTexDPInit(void) {
    texDPInit((BytePtr *)(void *)&frontgfx);
}

static inline void jfgMenuTexDPTextureX(OpaquePtr tex_ptr, s32 flag, s32 tmem_or_frame) {
    texDPTextureX((BytePtr *)(void *)&frontgfx, tex_ptr, flag, tmem_or_frame);
}

static inline void jfgMenuEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgMenuKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_STATS_KSEG0_WRAP_BASE;
}

static inline u32 jfgMenuDataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgMenuAddrAsS32(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void jfgMenuDraw2DSprite(JfgMultiStatsSpriteInst *sprite, s32 tex_word) {
    camDo2DSprite(
        (BytePtr *)(void *)&frontgfx,
        (s32 *)(void *)&frontmtx,
        (BytePtr *)(void *)&frontvtx,
        sprite,
        tex_word,
        0,
        0xFFU
    );
}

static inline s32 jfgMenuFrontendPtrWord(s32 index) {
    const s32 *table = (const s32 *)(const void *)&frontendptrs;
    return table[index];
}

static inline OpaquePtr jfgMenuFrontendPtrOpaque(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return table[index];
}

static inline s32 jfgMenuFrontTextWord(s32 index) {
    return front_text[index];
}

static inline void jfgMenuPrintXYWord(s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (&frontgfx, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, text_word);
}

static inline void jfgMenuPrintXYStr(s32 x, s32 y, const char *str, s32 align) {
    /* TODO: binary passes (&frontgfx, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, (s32)(intptr_t)str);
}

static inline void jfgMenuPrintXYPtr(s32 x, s32 y, const void *str_sym, s32 align) {
    /* TODO: binary passes (&frontgfx, x, y, str_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, (s32)(intptr_t)str_sym);
}

static inline void jfgMenuFormatS32(char *dst, const void *fmt_sym, s32 val) {
    sprintf(dst, (const char *)fmt_sym, val);
}

static inline void jfgMenuGetTime(s32 frames, char *min_buf, char *sec_buf, char *cs_buf) {
    /* TODO: binary passes (frames, min_buf, sec_buf, cs_buf); game_api.h types buffer args as s32. */
    frontGetTime(frames, (s32)(intptr_t)min_buf, (s32)(intptr_t)sec_buf, (s32)(intptr_t)cs_buf);
}

static inline JfgMultiStatsPlayer *jfgMenuMultiPlayers(void) {
    OpaquePtr raw = &multiPlayer;
    return raw;
}

static inline JfgMultiStatsPlayer **jfgMenuOrderedPlayers(void) {
    OpaquePtr raw = &orderedPlayers;
    return raw;
}

static inline JfgMultiStatsFrontSlot *jfgMenuCurrentSlots(void) {
    OpaquePtr raw = &currentobjects;
    return raw;
}

/* mod_040 global accessors (matches binary RDRAM types). */
static inline s16 jfgMod040GetPanelX(s32 idx) {
    s16 val = 0;

    if ((idx & 1) == 0) {
        memcpy(&val, &gMod040_frontmultistatsbargettil_bss_1, sizeof(val));
        return val;
    }
    return gMod040_frontmultistatsbargettil_bss_2;
}

static inline void jfgMod040SetPanelX(s32 idx, s16 val) {
    if ((idx & 1) == 0) {
        memcpy(&gMod040_frontmultistatsbargettil_bss_1, &val, sizeof(val));
    } else {
        gMod040_frontmultistatsbargettil_bss_2 = val;
    }
}

static inline s8 jfgMod040GetCurrentPage(void) {
    s8 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_3, sizeof(val));
    return val;
}

static inline void jfgMod040SetCurrentPage(s8 val) {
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

static inline s16 *jfgMod040PageTitleIds(void) {
    return (s16 *)(void *)&gMod040_frontmultistatsbargettil_bss_5;
}

static inline s16 jfgMod040GetBarAnimTimer(void) {
    s16 val = 0;
    memcpy(&val, &gMod040_frontmultistatsbargettil_bss_13, sizeof(val));
    return val;
}

static inline void jfgMod040SetBarAnimTimer(s16 val) {
    memcpy(&gMod040_frontmultistatsbargettil_bss_13, &val, sizeof(val));
}

static inline u16 *jfgMod040BarCounts(void) {
    return (u16 *)(void *)&gMod040_frontmultistatsbargettil_bss_14;
}

static inline const s8 *jfgMod040BarTargets(void) {
    return (const s8 *)(const void *)&gMod040_frontmultistatsbargettil_data_5;
}

static inline const u32 *jfgMod040BarGroupColors(void) {
    return (const u32 *)(const void *)&gMod040_frontmultistatsbargettil_data_4;
}

/* Shared slide-in / slide-out transition helper for stats pages. */
static inline s32 jfgMod040UpdateSlideTransition(s32 delta, s32 reset_bars_while_sliding) {
    s8 next_page = jfgMod040GetNextPage();
    s32 step_px = delta << JFG_STATS_SLIDE_SPEED_SHIFT;
    s32 is_transitioning = 0;

    if (next_page != 0) {
        s16 left_x = (s16)(jfgMod040GetPanelX(0) - step_px);
        s16 right_x = (s16)(jfgMod040GetPanelX(1) + step_px);

        jfgMod040SetPanelX(0, left_x);
        jfgMod040SetPanelX(1, right_x);
        if (left_x < JFG_STATS_SLIDE_OFFSCREEN_X) {
            jfgMod040SetCurrentPage(next_page);
            is_transitioning = 1;
            jfgMod040SetNextPage(0);
        }
    } else {
        s16 left_x = (s16)(jfgMod040GetPanelX(0) + step_px);
        s16 right_x;

        if (left_x >= (JFG_STATS_PANEL_REST_X + 1)) {
            left_x = JFG_STATS_PANEL_REST_X;
        }
        jfgMod040SetPanelX(0, left_x);

        right_x = (s16)(jfgMod040GetPanelX(1) - step_px);
        if (right_x < JFG_STATS_PANEL_REST_X) {
            jfgMod040SetPanelX(1, JFG_STATS_PANEL_REST_X);
        } else {
            jfgMod040SetPanelX(1, right_x);
            if (reset_bars_while_sliding != 0) {
                u16 *bar_counts = jfgMod040BarCounts();
                bar_counts[0] = 0U;
                bar_counts[1] = 0U;
                bar_counts[2] = 0U;
                bar_counts[3] = 0U;
            }
        }
    }
    return is_transitioning;
}

/* mod_041 character badge accessors (matches binary RDRAM types). */
static inline JfgBadgeObj *jfgBadgeGetFrontendObj(s32 index) {
    OpaquePtr raw = jfgMenuFrontendPtrOpaque(index);
    return raw;
}

static inline JfgBadgeVertex *jfgBadgeAllocVertices(s32 count) {
    JfgBadgeVertex *base = (JfgBadgeVertex *)(uintptr_t)frontvtx;
    frontvtx += (u32)count * (u32)sizeof(JfgBadgeVertex);
    return base;
}

static inline void jfgBadgeGenAnimAndLight(JfgBadgeObj *badge_obj, JfgBadgeSubState *sub_state, f32 pal_scale) {
    modGenAnimMatrices((BytePtr)sub_state, sub_state->mesh, badge_obj, pal_scale, 0.0f);
    lightObject(badge_obj, sub_state, badge_obj->light_data, sub_state->mtx_list[(s32)sub_state->mtx_idx]);
    sub_state->frame_delta = 0;
}

static inline u8 jfgBadgeLookupTexBase(s8 tex_frame) {
    const u8 *data2_bytes = (const u8 *)(const void *)&gMod041_frontcharbadge_data_2;
    return data2_bytes[JFG_BADGE_TEX_MAP_OFFSET + (s32)tex_frame];
}

static inline const u8 *jfgBadgeTriBatchChunk(s32 chunk_idx) {
    const u8 *base = (const u8 *)(const void *)&gMod041_frontcharbadge_data_1;
    return base + (chunk_idx * JFG_BADGE_TRI_CHUNK_STRIDE);
}

static inline s16 jfgBadgeGetGlowAlpha(void) {
    s16 val = 0;
    memcpy(&val, &gMod041_frontcharbadge_bss_7, sizeof(val));
    return val;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B10_H */
