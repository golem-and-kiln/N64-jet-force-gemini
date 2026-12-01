#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B12_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI/global accessors for
 * src/game/modules/menu/mod_menu_6_ops.c (batch wave6b_mods_menu_b12).
 */

#define JFG_OPT_MODE_STEREO              0
#define JFG_OPT_MODE_CONTROL             1
#define JFG_OPT_MODE_BGM_VOL             2
#define JFG_OPT_MODE_2P_SPLIT            3
#define JFG_OPT_MODE_SFX_VOL             4
#define JFG_OPT_MODE_CHEATS              5
#define JFG_OPT_MODE_SCREEN              6
#define JFG_OPT_MODE_QUIT_CONFIRM        7
#define JFG_OPT_MODE_HUB                 8
#define JFG_OPT_MODE_SAVE_CONFIRM        9
#define JFG_OPT_MODE_EXIT                10

#define JFG_OPT_OPTION_COUNT             8
#define JFG_OPT_JOY_SLOTS                4
#define JFG_OPT_STEREO_COUNT             4
#define JFG_OPT_CHEAT_SLOTS              5
#define JFG_OPT_WAIT_FRAMES              0x1E
#define JFG_OPT_ROW_STEP_Y               0x0F
#define JFG_OPT_VOL_BAR_X                0xA0

#define JFG_OPT_CAM_FOV                  52.0f
#define JFG_OPT_HEIGHT_WIDESCREEN        16.0f
#define JFG_OPT_HEIGHT_CONFIRM           26.0f
#define JFG_OPT_HEIGHT_LERP_RATE         0.25f

#define JFG_OPT_OBJ_BORDER_TOP           0x27
#define JFG_OPT_OBJ_BORDER_BOTTOM        0x28
#define JFG_OPT_OBJ_PANEL                0x29
#define JFG_OPT_OBJ_BG_GRID              0x1F

#define JFG_OPT_BTN_CONFIRM              0x9000U
#define JFG_OPT_BTN_BACK                 0x4000U
#define JFG_OPT_BTN_C_DOWN               0x0008U
#define JFG_OPT_BTN_C_UP                 0x0004U

#define JFG_OPT_SFX_CURSOR               0x16B
#define JFG_OPT_SFX_TOGGLE               0x16C
#define JFG_OPT_SFX_CONFIRM              0x16D
#define JFG_OPT_SFX_INVALID              0x16E

#define JFG_OPT_ALIGN_LEFT               0
#define JFG_OPT_ALIGN_RIGHT              1
#define JFG_OPT_ALIGN_CENTER             4

/* front_text[] pointer-table word indices (byte_offset / 4). */
#define JFG_OPT_TEXT_CHEAT_ON            0x13D
#define JFG_OPT_TEXT_CHEAT_OFF           0x13E
#define JFG_OPT_TEXT_WIDE_A              (0x4C8 / 4)
#define JFG_OPT_TEXT_WIDE_B              (0x4CC / 4)
#define JFG_OPT_TEXT_HEADER_BASE         (0x4D0 / 4)
#define JFG_OPT_TEXT_QUIT_PROMPT         (0x4F0 / 4)
#define JFG_OPT_TEXT_YES                 (0x4F4 / 4)
#define JFG_OPT_TEXT_NO                  (0x4F8 / 4)
#define JFG_OPT_TEXT_SAVE_PROMPT         (0x844 / 4)

/* N64 RDP / GBI display-list opcodes emitted directly onto frontgfx. */
#define JFG_OPT_DL_CMD_DL                0x07020010U
#define JFG_OPT_DL_CMD_RDPPIPESYNC       0xE7000000U
#define JFG_OPT_DL_CMD_SETSCISSOR        0xED000000U
#define JFG_OPT_DL_CMD_FILLRECT          0xF6000000U
#define JFG_OPT_DL_CMD_SETFILLCOLOR      0xF8000000U
#define JFG_OPT_DL_CMD_SETPRIMCOLOR      0xFA000000U
#define JFG_OPT_DL_CMD_SETENVCOLOR       0xFB000000U
#define JFG_OPT_DL_CMD_MOVEWORD_FOG      0xBC000008U
#define JFG_OPT_DL_FOG_PARAMS            0x64009867U
#define JFG_OPT_DL_BACKDROP_PRIM         0x28282800U
#define JFG_OPT_DL_BACKDROP_ENV_ALPHA    0x000000A0U

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgOptFrontSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    u32 reserved_1C;
} JfgOptFrontSlot;

STATIC_ASSERT(sizeof(JfgOptFrontSlot) == 0x20, "JfgOptFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgOptFrontSlot, pos) == 0x0C, "JfgOptFrontSlot.pos offset mismatch");

/* 10-byte Rareware N64 vertex entry in model instance vertex buffer. */
typedef struct JfgOptVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgOptVertex;

STATIC_ASSERT(sizeof(JfgOptVertex) == 0x0A, "JfgOptVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgOptVertex, r) == 0x06, "JfgOptVertex.r offset mismatch");

/* Texture descriptor referenced by model definition texture table. */
typedef struct JfgOptTexHeader {
    u8 reserved_00[0x16];
    s16 frame_stride;
} JfgOptTexHeader;

STATIC_ASSERT(offsetof(JfgOptTexHeader, frame_stride) == 0x16, "JfgOptTexHeader.frame_stride offset mismatch");

/* 8-byte texture slot entry in mesh->tex_slots[]. */
typedef struct JfgOptTexSlot {
    JfgOptTexHeader *tex_hdr;
    u32 flags_04;
} JfgOptTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgOptTexSlot) == 0x08, "JfgOptTexSlot must be 8 bytes");
#endif

/* 16-byte mesh group record in mesh->groups[]. */
typedef struct JfgOptMeshGroup {
    u8 flags_00;
    s8 group_id;
    u8 reserved_02[4];
    s16 vtx_start;
    u8 reserved_08[8];
} JfgOptMeshGroup;

STATIC_ASSERT(sizeof(JfgOptMeshGroup) == 0x10, "JfgOptMeshGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgOptMeshGroup, group_id) == 0x01, "JfgOptMeshGroup.group_id offset mismatch");
STATIC_ASSERT(offsetof(JfgOptMeshGroup, vtx_start) == 0x06, "JfgOptMeshGroup.vtx_start offset mismatch");

/* Mesh header slice for the options wheel model. */
typedef struct JfgOptMesh {
    u8 reserved_00[0x16];
    s16 num_groups;
    JfgOptTexSlot *tex_slots;
    u8 reserved_1C[8];
    JfgOptMeshGroup *groups;
    u8 reserved_28[4];
    u8 num_tex_anims;
} JfgOptMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgOptMesh, num_groups) == 0x16, "JfgOptMesh.num_groups offset mismatch");
STATIC_ASSERT(offsetof(JfgOptMesh, tex_slots) == 0x18, "JfgOptMesh.tex_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgOptMesh, groups) == 0x24, "JfgOptMesh.groups offset mismatch");
STATIC_ASSERT(offsetof(JfgOptMesh, num_tex_anims) == 0x2C, "JfgOptMesh.num_tex_anims offset mismatch");
#endif

/* 8-byte per-texture animation entry in substate->tex_anims[]. */
typedef struct JfgOptTexAnimState {
    s16 frame_q8;
    s16 frame2_q8;
    u32 tex_id_flags;
} JfgOptTexAnimState;

STATIC_ASSERT(sizeof(JfgOptTexAnimState) == 0x08, "JfgOptTexAnimState must be 8 bytes");

/* Animation/vertex sub-state pointed to by *(obj->state_6C). */
typedef struct JfgOptSubState {
    JfgOptMesh *mesh;
    u8 reserved_04[6];
    s8 frame_delta;
    s8 buf_idx;
    u8 reserved_0C[0x0C];
    JfgOptVertex *vtx_buffers[22];
    u8 reserved_70[4];
    JfgOptTexAnimState *tex_anims;
    s16 *tex_frame_outputs[2];
} JfgOptSubState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgOptSubState, frame_delta) == 0x0A, "JfgOptSubState.frame_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgOptSubState, buf_idx) == 0x0B, "JfgOptSubState.buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgOptSubState, vtx_buffers) == 0x18, "JfgOptSubState.vtx_buffers offset mismatch");
STATIC_ASSERT(offsetof(JfgOptSubState, tex_anims) == 0x74, "JfgOptSubState.tex_anims offset mismatch");
STATIC_ASSERT(offsetof(JfgOptSubState, tex_frame_outputs) == 0x78, "JfgOptSubState.tex_frame_outputs offset mismatch");
#endif

/* Options wheel object slice (gMainExtData_208). */
typedef struct JfgOptObj {
    u8 reserved_00[0x6C];
    JfgOptSubState **state_6C;
} JfgOptObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgOptObj, state_6C) == 0x6C, "JfgOptObj.state_6C offset mismatch");
#endif

/* Game state header returned by mainGetGame(). */
typedef struct JfgOptGameState {
    u8 reserved_00[3];
    s8 save_slot;
} JfgOptGameState;

STATIC_ASSERT(offsetof(JfgOptGameState, save_slot) == 0x03, "JfgOptGameState.save_slot offset mismatch");

/* mod_037 data tables for slot frame indices and mode heights. */
typedef struct JfgOptFrameTables {
    s8 slot_frames[JFG_OPT_OPTION_COUNT];
    s8 stereo_frames[JFG_OPT_STEREO_COUNT];
    s8 split_frames[4];
} JfgOptFrameTables;

STATIC_ASSERT(sizeof(JfgOptFrameTables) == 16, "JfgOptFrameTables must be 16 bytes");

typedef struct JfgOptModeTables {
    s8 opt_group_ids[JFG_OPT_OPTION_COUNT];
    s8 mode_box_heights[12];
} JfgOptModeTables;

STATIC_ASSERT(sizeof(JfgOptModeTables) == 20, "JfgOptModeTables must be 20 bytes");

/* Display-list and ABI inline adapters (keeps .c files free of pointer casts). */
static inline BytePtr *jfgOptGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgOptMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 jfgOptMtxArg(void) {
    return (s32)(intptr_t)&frontmtx;
}

static inline JfgOptFrontSlot *jfgOptCurrentSlots(void) {
    return (JfgOptFrontSlot *)(void *)&currentobjects;
}

static inline void jfgOptEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)(u32)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgOptBackdropDlAddr(void) {
    return (u32)(uintptr_t)&gMod037_frontcleanupoptionspage_data_1;
}

static inline void jfgOptPrintXY(BytePtr *dl_cursor, s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_word);
}

static inline void jfgOptPrintWideLabelA(BytePtr *dl_cursor, s32 x, s32 y) {
    jfgOptPrintXY(
        dl_cursor,
        x,
        y,
        (s32)(intptr_t)&gMod037_frontcleanupoptionspage_data_7,
        JFG_OPT_ALIGN_CENTER
    );
}

static inline void jfgOptPrintWideLabelB(BytePtr *dl_cursor, s32 x, s32 y) {
    jfgOptPrintXY(
        dl_cursor,
        x,
        y,
        (s32)(intptr_t)&gMod037_frontcleanupoptionspage_data_8,
        JFG_OPT_ALIGN_CENTER
    );
}

static inline void jfgOptSetWideAdjust(s32 wide_adjust) {
    /* TODO: binary passes wide_adjust in $a0 to viSetWideAdjust; game_api.h types frontSetWideAdjust(void). */
    (void)wide_adjust;
    frontSetWideAdjust();
}

/* mod_037 data and bss accessors. */
static inline const s32 *jfgMod037PlayerLabels(void) {
    return &gMod037_frontcleanupoptionspage_data_3;
}

static inline const s8 *jfgMod037SlotTexIds(void) {
    return (const s8 *)(const void *)&gMod037_frontcleanupoptionspage_data_9;
}

static inline JfgOptFrameTables *jfgMod037FrameTables(void) {
    return (JfgOptFrameTables *)(void *)&gMod037_frontcleanupoptionspage_data_10;
}

static inline const JfgOptModeTables *jfgMod037ModeTables(void) {
    return (const JfgOptModeTables *)(const void *)&gMod037_frontcleanupoptionspage_data_11;
}

static inline s16 jfgMod037GetPulseAngle(void) {
    s16 val = 0;
    memcpy(&val, &gMod037_frontcleanupoptionspage_data_13, sizeof(val));
    return val;
}

static inline void jfgMod037SetPulseAngle(s16 val) {
    memcpy(&gMod037_frontcleanupoptionspage_data_13, &val, sizeof(val));
}

static inline s16 jfgMod037GetHighlightVal(void) {
    s16 val = 0;
    memcpy(&val, &gMod037_frontcleanupoptionspage_data_14, sizeof(val));
    return val;
}

static inline void jfgMod037SetHighlightVal(s16 val) {
    memcpy(&gMod037_frontcleanupoptionspage_data_14, &val, sizeof(val));
}

static inline void jfgMod037LoadCheatData(u8 cheat_masks[JFG_OPT_CHEAT_SLOTS], s32 cheat_names[JFG_OPT_CHEAT_SLOTS]) {
    memcpy(cheat_masks, &gMod037_frontcleanupoptionspage_data_16, JFG_OPT_CHEAT_SLOTS * sizeof(u8));
    memcpy(cheat_names, &gMod037_frontcleanupoptionspage_data_17, JFG_OPT_CHEAT_SLOTS * sizeof(s32));
}

static inline const s32 *jfgMod037StereoLabels(void) {
    return &gMod037_frontcleanupoptionspage_bss_1;
}

static inline const s32 *jfgMod037TargetLabels(void) {
    return &gMod037_frontcleanupoptionspage_bss_2;
}

static inline const s32 *jfgMod037ScreenLabels(void) {
    return &gMod037_frontcleanupoptionspage_bss_3;
}

static inline const s32 *jfgMod037SplitLabels(void) {
    return &gMod037_frontcleanupoptionspage_bss_4;
}

static inline s16 jfgMod037GetPulseStep(void) {
    s16 val = 0;
    memcpy(&val, &gMod037_frontcleanupoptionspage_bss_8, sizeof(val));
    return val;
}

static inline void jfgMod037SetPulseStep(s16 val) {
    memcpy(&gMod037_frontcleanupoptionspage_bss_8, &val, sizeof(val));
}

static inline f32 jfgMod037GetBoxHalfHeight(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod037_frontcleanupoptionspage_bss_9, sizeof(val));
    return val;
}

static inline void jfgMod037SetBoxHalfHeight(f32 val) {
    memcpy(&gMod037_frontcleanupoptionspage_bss_9, &val, sizeof(val));
}

static inline s32 jfgMod037GetSelectedOption(void) {
    return (s32)(intptr_t)gMod037_frontcleanupoptionspage_bss_10;
}

static inline void jfgMod037SetSelectedOption(s32 val) {
    gMod037_frontcleanupoptionspage_bss_10 = (OpaquePtr)(intptr_t)val;
}

static inline f32 jfgMod037GetAnimRate(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod037_frontcleanupoptionspage_bss_17, sizeof(val));
    return val;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B12_H */
