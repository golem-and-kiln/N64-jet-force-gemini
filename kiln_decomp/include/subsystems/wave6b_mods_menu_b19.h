#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B19_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B19_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global adapters for
 * src/game/modules/menu/mod_menu_8_helpers.c and
 * src/game/modules/menu/mod_menu_8_ops.c (batch wave6b_mods_menu_b19).
 */

/* Segment / address translation base for N64 KSEG0 -> Segment-0 offsets. */
#define JFG_MENU_KSEG0_WRAP_BASE         0x80000000U

/* Fast3D / RDP display-list command opcodes and colour constants. */
#define JFG_MENU_DL_CMD_MTX              0x01000040U
#define JFG_MENU_DL_CMD_VTX              0x04000000U
#define JFG_MENU_DL_CMD_TRI              0x05000000U
#define JFG_MENU_DL_CMD_TRI_1            0x05010010U
#define JFG_MENU_DL_CMD_TRI_2            0x05110020U
#define JFG_MENU_DL_CMD_TRI_8            0x05710080U
#define JFG_MENU_DL_CMD_DL_MODE          0x07020010U
#define JFG_MENU_DL_CMD_DL_SPRITE        0x07070038U
#define JFG_MENU_DL_CMD_SETSCISSOR       0xED000000U
#define JFG_MENU_DL_CMD_TEXRECT          0xF6000000U
#define JFG_MENU_DL_CMD_RDPPIPESYNC      0xE7000000U
#define JFG_MENU_DL_CMD_SETFOGCOLOR      0xF8000000U
#define JFG_MENU_DL_CMD_SETPRIMCOLOR     0xFA000000U
#define JFG_MENU_DL_CMD_SETENVCOLOR      0xFB000000U
#define JFG_MENU_DL_CMD_FOG_MOVEWORD     0xBC000008U
#define JFG_MENU_DL_FOG_DATA             0x64009867U

#define JFG_MENU_COLOR_WHITE             0xFFFFFFFFU
#define JFG_MENU_COLOR_RADAR_BG_ENV      0x00283260U
#define JFG_MENU_COLOR_RADAR_BG_PRIM     0x001E5A00U
#define JFG_MENU_COLOR_RADAR_ARROW_PRIM  0x00FFFFFFU
#define JFG_MENU_COLOR_TIMER_PIE_PRIM    0xFFFFFFC0U
#define JFG_MENU_COLOR_MODAL_ENV         0x000000A0U
#define JFG_MENU_COLOR_MODAL_PRIM        0x28282800U

/* Multiplayer instrument / radar / timer constants. */
#define JFG_MULTI_INST_RADAR_ID          3
#define JFG_MULTI_RADAR_MAX_PLAYERS      4
#define JFG_MULTI_RADAR_MODE_ROTATE      1
#define JFG_MULTI_TIMER_TWO_PLAYERS      2
#define JFG_MULTI_TIMER_SPLIT_OFF_X      100.0f
#define JFG_MULTI_TIMER_SPLIT_OFF_Y      (-85.0f)
#define JFG_MULTI_TIMER_WARN_TICKS       0x4B1
#define JFG_MULTI_TIMER_CYCLE_STEPS      0x3C
#define JFG_MULTI_TIMER_ANGLE_SCALE      65536.0f
#define JFG_MULTI_TIMER_SECTOR_ANGLE     4096
#define JFG_MULTI_TIMER_SECTOR_SHIFT     12
#define JFG_MULTI_TIMER_PIE_RADIUS       15.0f
#define JFG_MULTI_TIMER_TEX_CENTER       544.0f
#define JFG_MULTI_TIMER_TEX_RADIUS       512.0f
#define JFG_MULTI_TIMER_ALPHA_BASE       45.0f
#define JFG_MULTI_TIMER_ALPHA_RANGE      100.0f
#define JFG_MULTI_END_DELAY_FRAMES       0xF0
#define JFG_MULTI_END_TUNE_FADE_SEC      2.0f

/* Multiplayer mode select constants. */
#define JFG_MULTI_MODE_BATTLE            0
#define JFG_MULTI_MODE_RACING            1
#define JFG_MULTI_MODE_TARGET            2
#define JFG_MULTI_MODE_COUNT             3
#define JFG_MULTI_MODE_OPT_COUNT         8
#define JFG_MULTI_MODE_PANEL_TOP_ROW     0
#define JFG_MULTI_MODE_PANEL_IDLE        8
#define JFG_MULTI_MODE_INIT_WAIT_FRAMES  0x1E
#define JFG_MULTI_MODE_INIT_HALF_W       0x36
#define JFG_MULTI_MODE_INIT_HALF_H       7.0f
#define JFG_MULTI_MODE_TUNE_ID           0x10U
#define JFG_MULTI_MODE_CAM_FOV           52.0f
#define JFG_MULTI_MODE_ANIM_STEP         0.01f
#define JFG_MULTI_MODE_DEFAULT_SHADE     0x60
#define JFG_MULTI_MODE_PULSE_BASE        200.0f
#define JFG_MULTI_MODE_PULSE_AMP         55.0f
#define JFG_MULTI_MODE_LINE_HEIGHT       0x0F
#define JFG_MULTI_MODE_FONT_ID           2
#define JFG_MULTI_MODE_TEXT_ALIGN_CENTER 4

#define JFG_MULTI_MODE_OBJ_BG            0x2D
#define JFG_MULTI_MODE_OBJ_GRID          0x1F
#define JFG_MULTI_MODE_OBJ_PANEL_TOP     0x27
#define JFG_MULTI_MODE_OBJ_PANEL_BOT     0x28

#define JFG_MULTI_MODE_SFX_MOVE          0x16B
#define JFG_MULTI_MODE_SFX_TYPE          0x16C
#define JFG_MULTI_MODE_SFX_CONFIRM       0x16D

#define JFG_MULTI_JOY_CONFIRM_MASK       0x9000U
#define JFG_MULTI_JOY_CANCEL_MASK        0x4000U
#define JFG_MULTI_JOY_DPAD_UP            0x08
#define JFG_MULTI_JOY_DPAD_DOWN          0x04

/* front_text[] pointer-table byte offsets divided by 4. */
#define JFG_MULTI_TEXT_280               (0x280 / 4)
#define JFG_MULTI_TEXT_504               (0x504 / 4)
#define JFG_MULTI_TEXT_508               (0x508 / 4)
#define JFG_MULTI_TEXT_50C               (0x50C / 4)
#define JFG_MULTI_TEXT_518               (0x518 / 4)
#define JFG_MULTI_TEXT_51C               (0x51C / 4)
#define JFG_MULTI_TEXT_520               (0x520 / 4)
#define JFG_MULTI_TEXT_544               (0x544 / 4)
#define JFG_MULTI_TEXT_548               (0x548 / 4)
#define JFG_MULTI_TEXT_54C               (0x54C / 4)
#define JFG_MULTI_TEXT_550               (0x550 / 4)
#define JFG_MULTI_TEXT_554               (0x554 / 4)
#define JFG_MULTI_TEXT_598               (0x598 / 4)
#define JFG_MULTI_TEXT_59C               (0x59C / 4)
#define JFG_MULTI_TEXT_5A0               (0x5A0 / 4)
#define JFG_MULTI_TEXT_5A4               (0x5A4 / 4)
#define JFG_MULTI_TEXT_5A8               (0x5A8 / 4)
#define JFG_MULTI_TEXT_5AC               (0x5AC / 4)
#define JFG_MULTI_TEXT_5B0               (0x5B0 / 4)
#define JFG_MULTI_TEXT_5B4               (0x5B4 / 4)
#define JFG_MULTI_TEXT_5B8               (0x5B8 / 4)
#define JFG_MULTI_TEXT_5BC               (0x5BC / 4)
#define JFG_MULTI_TEXT_6F4               (0x6F4 / 4)
#define JFG_MULTI_TEXT_6F8               (0x6F8 / 4)
#define JFG_MULTI_TEXT_6FC               (0x6FC / 4)
#define JFG_MULTI_TEXT_82C               (0x82C / 4)
#define JFG_MULTI_TEXT_830               (0x830 / 4)

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMultiFrontSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    f32 extra;                  /* 0x18 */
    u32 flags_1C;               /* 0x1C */
} JfgMultiFrontSlot;

STATIC_ASSERT(sizeof(JfgMultiFrontSlot) == 0x20, "JfgMultiFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMultiFrontSlot, pos) == 0x0C, "JfgMultiFrontSlot.pos offset mismatch");

/* Texture header prefix containing the tile display-list pointer at +0x0C. */
typedef struct JfgMultiTexHeader {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    OpaquePtr tile_dl;          /* 0x0C */
} JfgMultiTexHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiTexHeader, tile_dl) == 0x0C, "JfgMultiTexHeader.tile_dl offset mismatch");
#endif

/* 16-byte colour-cycle state block used by the multiplayer countdown timer. */
typedef struct JfgMultiColourCycle {
    s32 step_idx;               /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 rgba[4];                 /* 0x08..0x0B */
    OpaquePtr table;            /* 0x0C */
} JfgMultiColourCycle;

STATIC_ASSERT(offsetof(JfgMultiColourCycle, rgba) == 0x08, "JfgMultiColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMultiColourCycle) == 0x10, "JfgMultiColourCycle must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMultiColourCycle, table) == 0x0C, "JfgMultiColourCycle.table offset mismatch");
#endif

/* 4-byte radar blip entry in gMod061_frontcleanupmultiinstrum_bss_8 (4 entries per player). */
typedef struct JfgMultiRadarBlip {
    s8 dx;                      /* 0x00 */
    s8 dy;                      /* 0x01 */
    u8 visible_flag;            /* 0x02 */
    u8 color_idx;               /* 0x03 */
} JfgMultiRadarBlip;

STATIC_ASSERT(sizeof(JfgMultiRadarBlip) == 4, "JfgMultiRadarBlip must be 4 bytes");

/* 10-byte dynamic vertex entry written into frontvtx. */
typedef struct JfgMultiTimerVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgMultiTimerVtx;

STATIC_ASSERT(sizeof(JfgMultiTimerVtx) == 0x0A, "JfgMultiTimerVtx must be 10 bytes");

/* 16-byte dynamic triangle/polygon entry written into frontpol. */
typedef struct JfgMultiTimerPoly {
    u8 cmd;                     /* 0x00 */
    u8 flags;                   /* 0x01 */
    u8 v0;                      /* 0x02 */
    u8 v1;                      /* 0x03 */
    s16 s0;                     /* 0x04 */
    s16 t0;                     /* 0x06 */
    s16 s1;                     /* 0x08 */
    s16 t1;                     /* 0x0A */
    s16 s2;                     /* 0x0C */
    s16 t2;                     /* 0x0E */
} JfgMultiTimerPoly;

STATIC_ASSERT(sizeof(JfgMultiTimerPoly) == 0x10, "JfgMultiTimerPoly must be 16 bytes");

/* Player state slice pointed to by player_obj->state_ptr (+0x68). */
typedef struct JfgMultiPlayerState {
    s8 player_no;               /* 0x00 */
    u8 reserved_01[0x5C7];      /* 0x01..0x5C7 */
    s16 end_match_timer;        /* 0x5C8 */
} JfgMultiPlayerState;

STATIC_ASSERT(offsetof(JfgMultiPlayerState, end_match_timer) == 0x5C8, "JfgMultiPlayerState.end_match_timer offset mismatch");

/* Player object header slice with state_ptr at +0x68. */
typedef struct JfgMultiPlayerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgMultiPlayerState *state_ptr; /* 0x68 */
} JfgMultiPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiPlayerObj, state_ptr) == 0x68, "JfgMultiPlayerObj.state_ptr offset mismatch");
#endif

/* Animated panel part header (+0x16 scale factor). */
typedef struct JfgMultiModePartHdr {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 scale_16;               /* 0x16 */
} JfgMultiModePartHdr;

STATIC_ASSERT(offsetof(JfgMultiModePartHdr, scale_16) == 0x16, "JfgMultiModePartHdr.scale_16 offset mismatch");

/* 8-byte part table entry in mesh->parts[]. */
typedef struct JfgMultiModePartSlot {
    JfgMultiModePartHdr *header;/* 0x00 */
    s32 reserved_04;            /* 0x04 */
} JfgMultiModePartSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMultiModePartSlot) == 8, "JfgMultiModePartSlot must be 8 bytes");
#endif

/* 8-byte animated vertex slot in sub_state->vtx_anims[]. */
typedef struct JfgMultiModeVtxAnim {
    s16 value_00;               /* 0x00 */
    s16 value_02;               /* 0x02 */
    s32 part_flags_04;          /* 0x04 */
} JfgMultiModeVtxAnim;

STATIC_ASSERT(sizeof(JfgMultiModeVtxAnim) == 8, "JfgMultiModeVtxAnim must be 8 bytes");

/* 16-byte mesh group descriptor in mesh->groups[]. */
typedef struct JfgMultiModeGroup {
    u8 reserved_00;             /* 0x00 */
    s8 group_id;                /* 0x01 */
    u8 reserved_02[4];          /* 0x02..0x05 */
    s16 vtx_start;              /* 0x06 */
    u8 reserved_08[8];          /* 0x08..0x0F */
} JfgMultiModeGroup;

STATIC_ASSERT(sizeof(JfgMultiModeGroup) == 0x10, "JfgMultiModeGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMultiModeGroup, group_id) == 0x01, "JfgMultiModeGroup.group_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeGroup, vtx_start) == 0x06, "JfgMultiModeGroup.vtx_start offset mismatch");

/* 10-byte shaded panel vertex in sub_state->vtx_bufs[]. */
typedef struct JfgMultiModeVtx {
    u8 geom_00[6];              /* 0x00..0x05 */
    s8 r;                       /* 0x06 */
    s8 g;                       /* 0x07 */
    s8 b;                       /* 0x08 */
    s8 a;                       /* 0x09 */
} JfgMultiModeVtx;

STATIC_ASSERT(sizeof(JfgMultiModeVtx) == 0x0A, "JfgMultiModeVtx must be 10 bytes");

/* Mesh header slice used by frontMultiModeSelect. */
typedef struct JfgMultiModeMesh {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 group_count;            /* 0x16 */
    JfgMultiModePartSlot *parts;/* 0x18 */
    u8 reserved_1C[8];          /* 0x1C..0x23 */
    JfgMultiModeGroup *groups;  /* 0x24 */
    u8 reserved_28[4];          /* 0x28..0x2B */
    u8 anim_count;              /* 0x2C */
} JfgMultiModeMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiModeMesh, group_count) == 0x16, "JfgMultiModeMesh.group_count offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeMesh, parts) == 0x18, "JfgMultiModeMesh.parts offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeMesh, groups) == 0x24, "JfgMultiModeMesh.groups offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeMesh, anim_count) == 0x2C, "JfgMultiModeMesh.anim_count offset mismatch");
#endif

/* Animation sub-state slice pointed to by *(panel_obj->state_6C). */
typedef struct JfgMultiModeSubState {
    JfgMultiModeMesh *mesh;     /* 0x00 */
    u8 reserved_04[6];          /* 0x04..0x09 */
    s8 frame_delta;             /* 0x0A */
    s8 cur_buf_idx;             /* 0x0B */
    u8 reserved_0C[0x0C];       /* 0x0C..0x17 */
    JfgMultiModeVtx *vtx_bufs[2]; /* 0x18..0x1F */
    u8 reserved_20[0x54];       /* 0x20..0x73 */
    JfgMultiModeVtxAnim *vtx_anims; /* 0x74 */
    s16 *out_buffers[2];        /* 0x78..0x7F */
} JfgMultiModeSubState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiModeSubState, frame_delta) == 0x0A, "JfgMultiModeSubState.frame_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeSubState, cur_buf_idx) == 0x0B, "JfgMultiModeSubState.cur_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeSubState, vtx_bufs) == 0x18, "JfgMultiModeSubState.vtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeSubState, vtx_anims) == 0x74, "JfgMultiModeSubState.vtx_anims offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiModeSubState, out_buffers) == 0x78, "JfgMultiModeSubState.out_buffers offset mismatch");
#endif

/* Frontend panel object header slice (gMainExtData_209). */
typedef struct JfgMultiModePanelObj {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x40];       /* 0x2C..0x6B */
    JfgMultiModeSubState **state_6C; /* 0x6C */
} JfgMultiModePanelObj;

STATIC_ASSERT(offsetof(JfgMultiModePanelObj, anim_frame) == 0x28, "JfgMultiModePanelObj.anim_frame offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiModePanelObj, state_6C) == 0x6C, "JfgMultiModePanelObj.state_6C offset mismatch");
#endif

/* Persistent globalflags slice for multiplayer mode unlocks (+0x6A, +0x6B). */
typedef struct JfgMultiGlobalFlags {
    u8 reserved_00[0x6A];       /* 0x00..0x69 */
    u8 racing_unlocked;         /* 0x6A */
    u8 target_unlocked;         /* 0x6B */
} JfgMultiGlobalFlags;

STATIC_ASSERT(offsetof(JfgMultiGlobalFlags, racing_unlocked) == 0x6A, "JfgMultiGlobalFlags.racing_unlocked offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiGlobalFlags, target_unlocked) == 0x6B, "JfgMultiGlobalFlags.target_unlocked offset mismatch");

/* Display-list and ABI inline helpers (keeps .c files free of pointer casts). */
static inline BytePtr *jfgMultiGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMultiMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 jfgMultiMtxCursorAddr(void) {
    return (s32)(intptr_t)&frontmtx;
}

static inline OpaquePtr jfgMultiFrontMtxOpaque(void) {
    return (OpaquePtr)(uintptr_t)frontmtx;
}

static inline void jfgMultiEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgMultiKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_MENU_KSEG0_WRAP_BASE;
}

static inline u32 jfgMultiKseg0ValToSeg0(u32 addr) {
    return addr + JFG_MENU_KSEG0_WRAP_BASE;
}

static inline u32 jfgMultiPtrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgMultiMakeVtxCmd(u32 addr, u32 vtx_flags, u32 vtx_len) {
    return JFG_MENU_DL_CMD_VTX | ((((addr & 6U) | vtx_flags) & 0xFFU) << 16) | (vtx_len & 0xFFFFU);
}

static inline u32 jfgMultiMakeTriNibbleCmd(s32 tri_count) {
    return JFG_MENU_DL_CMD_TRI |
           (((((u32)(tri_count - 1) << 4) | 1U) & 0xFFU) << 16) |
           (((u32)tri_count << 4) & 0xFFFFU);
}

static inline JfgMultiTimerVtx *jfgMultiAllocTimerVtx(void) {
    JfgMultiTimerVtx *vtx = (JfgMultiTimerVtx *)(uintptr_t)frontvtx;
    frontvtx += (u32)sizeof(JfgMultiTimerVtx);
    return vtx;
}

static inline JfgMultiTimerPoly *jfgMultiAllocTimerPoly(void) {
    JfgMultiTimerPoly *poly = (JfgMultiTimerPoly *)(uintptr_t)frontpol;
    frontpol += (u32)sizeof(JfgMultiTimerPoly);
    return poly;
}

static inline void jfgMultiMatrixRoll(s16 angle, Mtx44 *mtx) {
    /* TODO: binary passes (s16 angle, Mtx44 *mtx) in $a0/$a1; game_api.h types matrixRoll(void). */
    (void)angle;
    (void)mtx;
    matrixRoll();
}

static inline void jfgMultiDrawRect(BytePtr *dl_cursor, s16 x0, s16 y0, s32 x1, s32 y1, u32 rgba) {
    /* TODO: binary passes (BytePtr *dl_cursor, x0, y0, x1, y1, u32 rgba); game_api.h types frontDrawRectangle(s16, s16, s16, s32, s32). */
    (void)rgba;
    frontDrawRectangle((s16)(intptr_t)dl_cursor, x0, y0, x1, y1);
}

static inline void jfgMultiPrintXY(BytePtr *dl_cursor, s32 x, s32 y, s32 text_ptr_word, s32 align) {
    /* TODO: binary passes (BytePtr *dl_cursor, x, y, text_ptr_word, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_ptr_word);
}

static inline JfgMultiFrontSlot *jfgMultiCurrentSlots(void) {
    return (JfgMultiFrontSlot *)(void *)&currentobjects;
}

static inline const JfgMultiGlobalFlags *jfgMultiGlobalFlags(void) {
    return (const JfgMultiGlobalFlags *)(const void *)&globalflags;
}

static inline const JfgMultiTexHeader *jfgMultiGetTex197(void) {
    return (const JfgMultiTexHeader *)(const void *)(uintptr_t)gMainExtData_197;
}

static inline const JfgMultiTexHeader *jfgMultiGetTex198(void) {
    return (const JfgMultiTexHeader *)(const void *)(uintptr_t)gMainExtData_198;
}

static inline OpaquePtr jfgMultiGetTex194Opaque(void) {
    return (OpaquePtr)(intptr_t)gMainExtData_194;
}

static inline OpaquePtr jfgMultiGetTex195Opaque(void) {
    return (OpaquePtr)(intptr_t)gMainExtData_195;
}

static inline OpaquePtr jfgMultiGetTex196Opaque(void) {
    return (OpaquePtr)(intptr_t)gMainExtData_196;
}

static inline JfgMultiPlayerObj * const *jfgMultiPlayerObjArray(s32 raw_addr) {
    return (JfgMultiPlayerObj * const *)(intptr_t)raw_addr;
}

static inline s32 jfgMultiJoyPressedAt(s32 player_idx) {
    return (&frontJoyPressed)[player_idx];
}

static inline s32 jfgMultiJoyHeldAt(s32 player_idx) {
    return (&frontJoyHeld)[player_idx];
}

static inline s8 jfgMultiJoyDxAt(s32 player_idx) {
    return (&frontJoyDx)[player_idx];
}

static inline s8 jfgMultiJoyDyAt(s32 player_idx) {
    return (&frontJoyDy)[player_idx];
}

/* mod_061 (frontcleanupmultiinstruments) accessors. */
static inline const u32 *jfgMod061RadarColors(void) {
    return (const u32 *)(const void *)&gMod061_frontcleanupmultiinstrum_data_20;
}

static inline const JfgMultiRadarBlip *jfgMod061RadarBlipsForPlayer(s8 player_no) {
    const JfgMultiRadarBlip *table = (const JfgMultiRadarBlip *)(const void *)&gMod061_frontcleanupmultiinstrum_bss_8;
    return &table[(s32)player_no * JFG_MULTI_RADAR_MAX_PLAYERS];
}

static inline s16 jfgMod061GetRadarAngle(void) {
    s16 angle = 0;
    memcpy(&angle, &gMod061_frontcleanupmultiinstrum_data_9, sizeof(angle));
    return angle;
}

static inline JfgMultiColourCycle *jfgMod061TimerCycleA(void) {
    return (JfgMultiColourCycle *)(void *)&gMod061_frontcleanupmultiinstrum_bss_5;
}

static inline JfgMultiColourCycle *jfgMod061TimerCycleB(void) {
    return (JfgMultiColourCycle *)(void *)&gMod061_frontcleanupmultiinstrum_bss_6;
}

static inline f32 jfgMod061GetTimerBlend(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod061_frontcleanupmultiinstrum_bss_7, sizeof(val));
    return val;
}

static inline void jfgMod061SetTimerBlend(f32 val) {
    memcpy(&gMod061_frontcleanupmultiinstrum_bss_7, &val, sizeof(val));
}

/* mod_062 (frontcleanupmultimodeselect) accessors. */
static inline s16 *jfgMod062ListA(void) {
    return (s16 *)(void *)&gMod062_frontcleanupmultimodesel_data_4;
}

static inline s16 *jfgMod062SetupList(void) {
    return (s16 *)(void *)&gMod062_frontcleanupmultimodesel_data_3;
}

static inline s16 *jfgMod062ListB(void) {
    return (s16 *)(void *)&gMod062_frontcleanupmultimodesel_data_2;
}

static inline s8 jfgMod062GetPanelTargetY(s32 panel_idx) {
    const s8 *table = (const s8 *)(const void *)&gMod062_frontcleanupmultimodesel_data_4 + 8;
    return table[panel_idx];
}

static inline const s8 *jfgMod062SlotPartIds(void) {
    return (const s8 *)(const void *)&gMod062_frontcleanupmultimodesel_data_6;
}

static inline s8 *jfgMod062RowChars(void) {
    return (s8 *)(void *)&gMod062_frontcleanupmultimodesel_data_7;
}

static inline s8 jfgMod062GetActiveGroupId(s32 sel_idx) {
    const s8 *table = (const s8 *)(const void *)&gMod062_frontcleanupmultimodesel_data_7 + 0x10;
    return table[sel_idx];
}

static inline s16 jfgMod062GetOptionLabelIdx(u8 game_type, s32 opt_idx) {
    const s16 (*table)[JFG_MULTI_MODE_OPT_COUNT] =
        (const s16 (*)[JFG_MULTI_MODE_OPT_COUNT])(const void *)&gMod062_frontcleanupmultimodesel_data_11;
    return table[(s32)game_type][opt_idx];
}

static inline s16 jfgMod062GetPulseAngle(void) {
    s16 angle = 0;
    memcpy(&angle, &gMod062_frontcleanupmultimodesel_data_14, sizeof(angle));
    return angle;
}

static inline void jfgMod062SetPulseAngle(s16 angle) {
    memcpy(&gMod062_frontcleanupmultimodesel_data_14, &angle, sizeof(angle));
}

static inline f32 jfgMod062GetPanelY(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod062_frontcleanupmultimodesel_bss_2, sizeof(val));
    return val;
}

static inline void jfgMod062SetPanelY(f32 val) {
    memcpy(&gMod062_frontcleanupmultimodesel_bss_2, &val, sizeof(val));
}

static inline s32 *jfgMod062ModeTitleWords(void) {
    return &gMod062_frontcleanupmultimodesel_bss_19;
}

static inline s32 *jfgMod062TextTable20(void) {
    return &gMod062_frontcleanupmultimodesel_bss_20;
}

static inline s32 *jfgMod062TextTable21(void) {
    return &gMod062_frontcleanupmultimodesel_bss_21;
}

static inline s32 *jfgMod062TextTable22(void) {
    return &gMod062_frontcleanupmultimodesel_bss_22;
}

static inline s32 *jfgMod062TextTable23(void) {
    return &gMod062_frontcleanupmultimodesel_bss_23;
}

static inline s32 *jfgMod062TextTable24(void) {
    return &gMod062_frontcleanupmultimodesel_bss_24;
}

static inline s32 *jfgMod062TextTable25(void) {
    return &gMod062_frontcleanupmultimodesel_bss_25;
}

static inline s32 *jfgMod062TextTable26(void) {
    return &gMod062_frontcleanupmultimodesel_bss_26;
}

static inline s32 *jfgMod062TextTable27(void) {
    return &gMod062_frontcleanupmultimodesel_bss_27;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B19_H */
