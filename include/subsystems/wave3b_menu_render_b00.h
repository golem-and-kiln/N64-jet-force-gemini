#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B00_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B00_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and inline ABI adapters for
 * menu/frontend_flow.c and menu/frontend_flow_ops.c (batch wave3b_menu_render_b00).
 */

/* Runlink overlay module IDs referenced by frontend mode transitions. */
#define JFG_FRONT_RUNLINK_BOOT_MOD       0x0C
#define JFG_FRONT_RUNLINK_HUD_MOD        6
#define JFG_FRONT_RUNLINK_CREDITS_MOD    9

/* Demo message layout and font/text table indices. */
#define JFG_FRONT_DEMO_BLINK_MASK        0x10U
#define JFG_FRONT_DEMO_MSG_X             160
#define JFG_FRONT_DEMO_MSG_Y             208
#define JFG_FRONT_DEMO_TEXT_IDX          0x31
#define JFG_FRONT_FONT_DEMO              2
#define JFG_FRONT_FONT_ALPHA_OPAQUE      0xFF

/* RCP trace line numbers from the original frontend.c source. */
#define JFG_FRONT_TRACE_UPDATE_START     0x256
#define JFG_FRONT_TRACE_UPDATE_END       0x27A

/* Numeric print font slot IDs and glyph geometry. */
#define JFG_FRONT_NUM_TEX_LARGE          8
#define JFG_FRONT_NUM_TEX_SMALL          9
#define JFG_FRONT_GLYPH_W_LARGE          11
#define JFG_FRONT_GLYPH_ADV_LARGE        12
#define JFG_FRONT_GLYPH_W_SMALL          8
#define JFG_FRONT_GLYPH_ADV_SMALL        8
#define JFG_FRONT_DIGIT_ZERO_IDX         9

/* Frontend object slot and model/sprite flags. */
#define JFG_FRONT_OBJ_FLAG_JFGOBJ        0x4000U
#define JFG_FRONT_OBJ_FLAG_2DSPRITE      0x8000U
#define JFG_FRONT_OBJ_FLAG_HIDDEN        0xC000U
#define JFG_FRONT_MODEL_SCALE_INV        0.0625f
#define JFG_FRONT_ALPHA_MAX              0xFF
#define JFG_FRONT_COLOR_WHITE            0xFFFFFFFFU
#define JFG_FRONT_ENV_WHITE_TRANSP       0xFFFFFF00U

/* Split-screen lookup table constants. */
#define JFG_FRONT_VIDEO_PAL_BIT          1
#define JFG_FRONT_CAM_SPLIT_STRIDE       4
#define JFG_FRONT_SCREEN_PAL_OFFSET      16

/* Multi-pickup setup constants. */
#define JFG_FRONT_PICKUP_FLAG_16         0x10U
#define JFG_FRONT_PICKUP_FLAG_12         0x0CU
#define JFG_FRONT_PICKUP_COPY_BYTES      10U

/* KSEG0 -> Segment-0 wrap constant (0x80xxxxxx + 0x80000000 == 0x00xxxxxx on 32-bit N64). */
#define JFG_FRONT_KSEG0_WRAP_BASE        0x80000000U
#define JFG_FRONT_VAR349_SETUP_OFFSET    0x48

/* Fast3D / RDP display-list commands and render-mode flags. */
#define JFG_FRONT_DL_OP_DL               0x06000000U
#define JFG_FRONT_DL_OP_VTX              0x07000000U
#define JFG_FRONT_DL_CMD_VTX_NUM_SETUP   0x07020010U
#define JFG_FRONT_DL_OP_TEXRECT_FLIP     0xB2000000U
#define JFG_FRONT_DL_OP_TEXRECT_COORD    0xB3000000U
#define JFG_FRONT_DL_TEXRECT_SCALE_DEF   0x0400FC00U
#define JFG_FRONT_DL_OP_MODELDL          0xBF000000U
#define JFG_FRONT_DL_OP_TEXRECT          0xE4000000U
#define JFG_FRONT_DL_OP_RDPPIPESYNC      0xE7000000U
#define JFG_FRONT_DL_OP_SETOTHERMODE_L   0xEF082C0FU
#define JFG_FRONT_DL_RM_RECT_OPA         0x00504240U
#define JFG_FRONT_DL_RM_RECT_XLU         0x00504340U
#define JFG_FRONT_DL_OP_FILLRECT         0xF6000000U
#define JFG_FRONT_DL_OP_SETPRIMCOLOR     0xFA000000U
#define JFG_FRONT_DL_OP_SETENVCOLOR      0xFB000000U

typedef enum JfgFrontMode {
    JFG_FRONT_MODE_NONE       = 0,
    JFG_FRONT_MODE_2          = 2,
    JFG_FRONT_MODE_3          = 3,
    JFG_FRONT_MODE_4          = 4,
    JFG_FRONT_MODE_5          = 5,
    JFG_FRONT_MODE_6          = 6,
    JFG_FRONT_MODE_8          = 8,
    JFG_FRONT_MODE_INGAME_HUD = 16,
    JFG_FRONT_MODE_17         = 17,
    JFG_FRONT_MODE_18         = 18,
    JFG_FRONT_MODE_19         = 19,
    JFG_FRONT_MODE_20         = 20,
    JFG_FRONT_MODE_21         = 21,
    JFG_FRONT_MODE_22         = 22,
    JFG_FRONT_MODE_23         = 23,
    JFG_FRONT_MODE_24         = 24
} JfgFrontMode;

typedef enum JfgMultiInstrumentMode {
    JFG_MULTI_INST_MODE_0 = 0,
    JFG_MULTI_INST_MODE_4 = 4,
    JFG_MULTI_INST_MODE_6 = 6
} JfgMultiInstrumentMode;

typedef enum JfgMultiPickupObjType {
    JFG_PICKUP_OBJ_169 = 169,
    JFG_PICKUP_OBJ_207 = 207,
    JFG_PICKUP_OBJ_231 = 231,
    JFG_PICKUP_OBJ_232 = 232,
    JFG_PICKUP_OBJ_233 = 233,
    JFG_PICKUP_OBJ_250 = 250,
    JFG_PICKUP_OBJ_251 = 251,
    JFG_PICKUP_OBJ_252 = 252,
    JFG_PICKUP_OBJ_253 = 253,
    JFG_PICKUP_OBJ_254 = 254,
    JFG_PICKUP_OBJ_255 = 255,
    JFG_PICKUP_OBJ_256 = 256,
    JFG_PICKUP_OBJ_257 = 257,
    JFG_PICKUP_OBJ_258 = 258,
    JFG_PICKUP_OBJ_259 = 259,
    JFG_PICKUP_OBJ_260 = 260,
    JFG_PICKUP_OBJ_261 = 261,
    JFG_PICKUP_OBJ_291 = 291,
    JFG_PICKUP_OBJ_292 = 292,
    JFG_PICKUP_OBJ_293 = 293,
    JFG_PICKUP_OBJ_298 = 298,
    JFG_PICKUP_OBJ_828 = 828
} JfgMultiPickupObjType;

/* Frontend sprite/number texture descriptor referenced via frontendptrs[]. */
typedef struct JfgFrontTexHeader {
    u8 reserved_00;
    u8 height;
    u8 reserved_02[8];
    s16 pal_count;
    s32 *data;
} JfgFrontTexHeader;

STATIC_ASSERT(offsetof(JfgFrontTexHeader, height) == 0x01, "JfgFrontTexHeader.height offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontTexHeader, pal_count) == 0x0A, "JfgFrontTexHeader.pal_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFrontTexHeader, data) == 0x0C, "JfgFrontTexHeader.data offset mismatch");
#endif

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgFrontRect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} JfgFrontRect;

STATIC_ASSERT(sizeof(JfgFrontRect) == 0x0C, "JfgFrontRect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgFrontRect, x1) == 0x04, "JfgFrontRect.x1 offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontRect, y1) == 0x06, "JfgFrontRect.y1 offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontRect, color) == 0x08, "JfgFrontRect.color offset mismatch");

/* 8-byte split-screen viewport bounds entry in gEngineDataVar_336. */
typedef struct JfgFrontScreenRect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} JfgFrontScreenRect;

STATIC_ASSERT(sizeof(JfgFrontScreenRect) == 8, "JfgFrontScreenRect must be 8 bytes");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgFrontObjectSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    u32 reserved_1C;
} JfgFrontObjectSlot;

STATIC_ASSERT(sizeof(JfgFrontObjectSlot) == 0x20, "JfgFrontObjectSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgFrontObjectSlot, def_idx) == 0x06, "JfgFrontObjectSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjectSlot, scale) == 0x08, "JfgFrontObjectSlot.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjectSlot, pos) == 0x0C, "JfgFrontObjectSlot.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontObjectSlot, extra) == 0x18, "JfgFrontObjectSlot.extra offset mismatch");

/* Transform/sprite object block passed on stack to camDo2DSprite and camPushModelMtx. */
typedef struct JfgFrontSpriteObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x10];
    f32 sprite_param;
} JfgFrontSpriteObj;

STATIC_ASSERT(offsetof(JfgFrontSpriteObj, scale) == 0x08, "JfgFrontSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontSpriteObj, pos) == 0x0C, "JfgFrontSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontSpriteObj, sprite_param) == 0x28, "JfgFrontSpriteObj.sprite_param offset mismatch");

/* Full JfgObject prefix with alpha byte at +0x39 used by frontDrawObj. */
typedef struct JfgFrontMenuObject {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x21];
    s8 alpha_39;
} JfgFrontMenuObject;

STATIC_ASSERT(offsetof(JfgFrontMenuObject, scale) == 0x08, "JfgFrontMenuObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontMenuObject, pos) == 0x0C, "JfgFrontMenuObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontMenuObject, alpha_39) == 0x39, "JfgFrontMenuObject.alpha_39 offset mismatch");

/* Frontend 3D model definition header referenced by JfgFrontModelInst->def. */
typedef struct JfgFrontModelDef {
    u8 reserved_00[0x4E];
    s8 hidden;
    u8 reserved_4F[0x25];
    u32 dl_addr;
} JfgFrontModelDef;

STATIC_ASSERT(offsetof(JfgFrontModelDef, hidden) == 0x4E, "JfgFrontModelDef.hidden offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontModelDef, dl_addr) == 0x74, "JfgFrontModelDef.dl_addr offset mismatch");

/* Frontend 3D model instance header stored in frontendptrs[]. */
typedef struct JfgFrontModelInst {
    JfgFrontModelDef *def;
    u32 vtx_addr;
    u8 reserved_08[3];
    s8 dl_slot_idx;
    u32 reserved_0C;
    u32 dl_addrs[4];
} JfgFrontModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFrontModelInst, vtx_addr) == 0x04, "JfgFrontModelInst.vtx_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontModelInst, dl_slot_idx) == 0x0B, "JfgFrontModelInst.dl_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgFrontModelInst, dl_addrs) == 0x10, "JfgFrontModelInst.dl_addrs offset mismatch");
#endif

/* 8-byte multiplayer pickup definition entry. */
typedef struct JfgMultiPickupDef {
    s16 obj_type;
    s16 param_a;
    s16 param_b;
    s16 reserved_06;
} JfgMultiPickupDef;

STATIC_ASSERT(sizeof(JfgMultiPickupDef) == 8, "JfgMultiPickupDef must be 8 bytes");

/* 16-byte per-level multiplayer pickup list directory entry. */
typedef struct JfgMultiPickupLevelEntry {
    s32 level_id;
    JfgMultiPickupDef *lists[3];
} JfgMultiPickupLevelEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMultiPickupLevelEntry) == 0x10, "JfgMultiPickupLevelEntry must be 16 bytes");
#endif

/* Source placement descriptor passed to frontSetupMultiPickup. */
typedef struct JfgMultiPickupObjDesc {
    u8 prefix_00[JFG_FRONT_PICKUP_COPY_BYTES];
    s8 slot_idx;
} JfgMultiPickupObjDesc;

STATIC_ASSERT(offsetof(JfgMultiPickupObjDesc, slot_idx) == 0x0A, "JfgMultiPickupObjDesc.slot_idx offset mismatch");

/* Setup struct passed to objSetupObject from frontSetupMultiPickup. */
typedef struct JfgMultiPickupSetup {
    s16 type_id;
    u8 size_flags;
    u8 body_03[7];
    s8 mode_0A;
    s8 subtype_0B;
} JfgMultiPickupSetup;

STATIC_ASSERT(sizeof(JfgMultiPickupSetup) == 0x0C, "JfgMultiPickupSetup must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMultiPickupSetup, size_flags) == 0x02, "JfgMultiPickupSetup.size_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiPickupSetup, mode_0A) == 0x0A, "JfgMultiPickupSetup.mode_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiPickupSetup, subtype_0B) == 0x0B, "JfgMultiPickupSetup.subtype_0B offset mismatch");

/* Spawned object header slice with link word at +0x3C cleared by frontSetupMultiPickup. */
typedef struct JfgSpawnedFrontObj {
    u8 reserved_00[0x3C];
    s32 link_3C;
} JfgSpawnedFrontObj;

STATIC_ASSERT(offsetof(JfgSpawnedFrontObj, link_3C) == 0x3C, "JfgSpawnedFrontObj.link_3C offset mismatch");

/* Inline ABI and display-list helpers (keeps .c files free of pointer casts). */
static inline u32 jfgFrontBytesWord(BytePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline BytePtr jfgFrontWordAsBytes(u32 addr) {
    return (BytePtr)(uintptr_t)addr;
}

static inline s32 jfgFrontAddrWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgFrontDataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgFrontKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_FRONT_KSEG0_WRAP_BASE;
}

static inline u32 jfgFrontWordKseg0ToSeg0(u32 addr) {
    return addr + JFG_FRONT_KSEG0_WRAP_BASE;
}

static inline OpaquePtr jfgFrontWordAsOpaque(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline s32 jfgFrontOpaqueWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 *jfgFrontWordAsS32Array(s32 addr) {
    return (s32 *)(uintptr_t)(u32)addr;
}

static inline BytePtr *jfgFrontWordAsByteCursor(s32 addr) {
    return (BytePtr *)(uintptr_t)(u32)addr;
}

static inline s32 *jfgFrontU32CursorAsS32Ptr(u32 *ptr) {
    return (s32 *)(void *)ptr;
}

static inline s32 *jfgFrontByteCursorAsS32Ptr(BytePtr *ptr) {
    return (s32 *)(void *)ptr;
}

static inline f32 jfgFrontAddrAsF32(const void *ptr) {
    u32 bits = (u32)(uintptr_t)ptr;
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 jfgFrontS16CountAsS32(s16 *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s16 *jfgFrontCountAsS16Ptr(s32 val) {
    return (s16 *)(intptr_t)val;
}

static inline BytePtr *jfgFrontGlobalGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgFrontGlobalMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline BytePtr *jfgFrontGlobalVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline void jfgFrontViGetCurrentSize(u32 *out_w, u32 *out_h) {
    viGetCurrentSize((s32 *)(void *)out_w, (s32 *)(void *)out_h);
}

static inline OpaquePtr jfgFrontEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
    return cmd;
}

static inline OpaquePtr jfgFrontEmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
    return cmd;
}

static inline OpaquePtr jfgFrontGetAssetPtr(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return table[index];
}

static inline const JfgFrontScreenRect *jfgFrontScreenRectTable(void) {
    return (const JfgFrontScreenRect *)(const void *)&gEngineDataVar_336;
}

static inline JfgFrontObjectSlot *jfgFrontCurrentObjects(void) {
    return (JfgFrontObjectSlot *)(void *)&currentobjects;
}

static inline u16 jfgFrontGetObjFlags(s16 def_idx) {
    const u16 *flags_table = (const u16 *)(const void *)gEngineDataVar_345;
    return flags_table[def_idx];
}

static inline const u16 *jfgFrontWorldNameTextIds(void) {
    return (const u16 *)(const void *)&gEngineDataVar_351;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B00_H */
