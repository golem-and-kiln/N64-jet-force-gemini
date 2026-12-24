#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B08_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B08_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * modules/menu/mod_menu_5_helpers.c (batch wave6b_mods_menu_b08).
 */

#define JFG_MENU_CHAR_COUNT               3
#define JFG_MENU_FLAG_CHAR_DISABLED_BASE  0x5A

#define JFG_MENU_PODIUM_TARGET_B_ELEV     15.0f
#define JFG_MENU_PODIUM_TARGET_A_ELEV     30.0f
#define JFG_MENU_PODIUM_ELEV_LERP         0.125f
#define JFG_MENU_PODIUM_SLIDE_SPEED       10.0f
#define JFG_MENU_PODIUM_FRAME_SLOT_COUNT  4

#define JFG_MENU_TEX_FLAGS_ACTIVE_BIT     0x8000U
#define JFG_MENU_TEX_FRAME_STEP           0x0100
#define JFG_MENU_TEX_FRAME_2X             0x0200
#define JFG_MENU_VTX_HIGHLIGHT_RGB        0xFFU
#define JFG_MENU_VTX_DIM_RGB              0x62U

#define JFG_MENU_KSEG0_TO_SEG0_OFFSET     0x80000000U
#define JFG_MENU_SEG0_ADDR_MASK           0x00FFFFFFU
#define JFG_MENU_DL_CMD_VTX               0xBF000000U
#define JFG_MENU_DL_CMD_TEX_OFFSETS       0x02000050U
#define JFG_MENU_DL_CMD_CALL_DL           0x06000000U
#define JFG_MENU_DL_CMD_END_VTX           0xBF000000U

#define JFG_MENU_HEALTH_ANIM_LIMIT        0x168
#define JFG_MENU_HEALTH_ANIM_BADGE_THRESH 0x169
#define JFG_MENU_HEALTH_PHASE2_START      0xF0
#define JFG_MENU_HEALTH_PHASE2_MIN        0xF1
#define JFG_MENU_HEALTH_ANIM_DONE         0x1E0
#define JFG_MENU_HEALTH_STEP_FRAMES       12
#define JFG_MENU_HEALTH_BASE_PIPS         6
#define JFG_MENU_HEALTH_GEMINI_SLOTS      4
#define JFG_MENU_HEALTH_FOV               52.0f
#define JFG_MENU_HEALTH_TEXT_X            0x2C
#define JFG_MENU_HEALTH_TEXT_Y            0xA0
#define JFG_MENU_HEALTH_STAT_X            0x3E
#define JFG_MENU_HEALTH_STAT_Y            0xAF
#define JFG_MENU_HEALTH_TIER_DIV          8
#define JFG_MENU_HEALTH_TIER_MAX          7

#define JFG_MENU_OBJ_SLOT_HEALTH_BG       0x1F
#define JFG_MENU_OBJ_SLOT_SHIP_ITEM       0x25
#define JFG_MENU_OBJ_SLOT_SHIP_BASE       0x26
#define JFG_MENU_OBJ_SLOT_HEALTH_ICON     0x2F
#define JFG_MENU_OBJ_SLOT_HEALTH_FRAME    0x30
#define JFG_MENU_OBJ_SLOT_HEALTH_BADGE    0x31

#define JFG_MENU_ASSET_PODIUM_ROOT        93
#define JFG_MENU_ASSET_SHIP_MODEL         123
#define JFG_MENU_ASSET_HEALTH_BAR         135
#define JFG_MENU_ASSET_GEMINI_ICON        136

#define JFG_MENU_SHIP_ITEM_ID             0x6F
#define JFG_MENU_SHIP_RUNLINK_MOD_A       0x14
#define JFG_MENU_SHIP_RUNLINK_MOD_B       0x2B
#define JFG_MENU_SHIP_INIT_TIMER_A        0x78
#define JFG_MENU_SHIP_INIT_SCALE          0x100
#define JFG_MENU_SHIP_INIT_TIMER_B        0x1E

#define JFG_MENU_SFX_HEALTH_PIP           0x16B
#define JFG_MENU_SFX_HEALTH_BAR           0x16C
#define JFG_MENU_PAD_BACK_MASK            0x4000U

#define JFG_MENU_FRONT_TEXT_CHAR_BASE     0x18D
#define JFG_MENU_FRONT_TEXT_TIER_BASE     0x190

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMenuFrontSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    f32 extra;                  /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
} JfgMenuFrontSlot;

STATIC_ASSERT(sizeof(JfgMenuFrontSlot) == 0x20, "JfgMenuFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMenuFrontSlot, def_idx) == 0x06, "JfgMenuFrontSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuFrontSlot, pos) == 0x0C, "JfgMenuFrontSlot.pos offset mismatch");

/* 10-byte Rareware N64 vertex entry in model instance vertex buffer. */
typedef struct JfgMenuVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgMenuVertex;

STATIC_ASSERT(sizeof(JfgMenuVertex) == 0x0A, "JfgMenuVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgMenuVertex, r) == 0x06, "JfgMenuVertex.r offset mismatch");

/* Texture descriptor referenced by model definition texture table. */
typedef struct JfgMenuTexHeader {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    u8 reserved_08[0x0A];       /* 0x08..0x11 */
    u16 anim_limit;             /* 0x12 */
    u16 reserved_14;            /* 0x14 */
    s16 frame_stride;           /* 0x16 */
} JfgMenuTexHeader;

STATIC_ASSERT(offsetof(JfgMenuTexHeader, flags_06) == 0x06, "JfgMenuTexHeader.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTexHeader, anim_limit) == 0x12, "JfgMenuTexHeader.anim_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTexHeader, frame_stride) == 0x16, "JfgMenuTexHeader.frame_stride offset mismatch");

/* 8-byte texture table entry inside model definition. */
typedef struct JfgMenuModelTexEntry {
    JfgMenuTexHeader *tex;      /* 0x00 */
    s32 reserved_04;            /* 0x04 */
} JfgMenuModelTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMenuModelTexEntry) == 0x08, "JfgMenuModelTexEntry must be 8 bytes");
#endif

/* 4-byte part transform index entry in model definition parts table. */
typedef struct JfgMenuModelPartEntry {
    u16 reserved_00;            /* 0x00 */
    u16 mtx_idx;                /* 0x02 */
} JfgMenuModelPartEntry;

STATIC_ASSERT(sizeof(JfgMenuModelPartEntry) == 0x04, "JfgMenuModelPartEntry must be 4 bytes");
STATIC_ASSERT(offsetof(JfgMenuModelPartEntry, mtx_idx) == 0x02, "JfgMenuModelPartEntry.mtx_idx offset mismatch");

/* Model definition header referenced by JfgMenuModelInst->model_data. */
typedef struct JfgMenuModelData {
    u8 reserved_00[0x11];               /* 0x00..0x10 */
    u8 has_anim_textures;               /* 0x11 */
    s16 vertex_count;                   /* 0x12 */
    u32 reserved_14;                    /* 0x14 */
    JfgMenuModelTexEntry *tex_entries;  /* 0x18 */
    u8 reserved_1C[0x10];               /* 0x1C..0x2B */
    u8 tex_anim_count;                  /* 0x2C */
    u8 reserved_2D[0x03];               /* 0x2D..0x2F */
    JfgMenuModelPartEntry *parts;       /* 0x30 */
    u8 reserved_34[0x40];               /* 0x34..0x73 */
    u32 dl_addr;                        /* 0x74 */
} JfgMenuModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuModelData, has_anim_textures) == 0x11, "JfgMenuModelData.has_anim_textures offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelData, vertex_count) == 0x12, "JfgMenuModelData.vertex_count offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelData, tex_entries) == 0x18, "JfgMenuModelData.tex_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelData, tex_anim_count) == 0x2C, "JfgMenuModelData.tex_anim_count offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelData, parts) == 0x30, "JfgMenuModelData.parts offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelData, dl_addr) == 0x74, "JfgMenuModelData.dl_addr offset mismatch");
#endif

/* Per-instance animated texture slot (8 bytes). */
typedef struct JfgMenuTexSlotAnim {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    s32 flags_and_tex_idx;      /* 0x04 */
} JfgMenuTexSlotAnim;

STATIC_ASSERT(sizeof(JfgMenuTexSlotAnim) == 0x08, "JfgMenuTexSlotAnim must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMenuTexSlotAnim, frame_b) == 0x02, "JfgMenuTexSlotAnim.frame_b offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTexSlotAnim, flags_and_tex_idx) == 0x04, "JfgMenuTexSlotAnim.flags_and_tex_idx offset mismatch");

/* Model instance header inside frontend object models[]. */
typedef struct Wave6bModsMenuJfgMenuModelInst {
    JfgMenuModelData *model_data;   /* 0x00 */
    JfgMenuVertex *vertices;        /* 0x04 */
    u8 reserved_08[2];              /* 0x08..0x09 */
    s8 anim_reset_flag;             /* 0x0A */
    s8 active_buf_idx;              /* 0x0B */
    u32 reserved_0C;                /* 0x0C */
    Mtx44 *mtx_bufs[2];             /* 0x10..0x17 */
    u8 reserved_18[0x50];           /* 0x18..0x67 */
    Vec3f *part_offsets;            /* 0x68 */
    u8 reserved_6C[0x08];           /* 0x6C..0x73 */
    JfgMenuTexSlotAnim *tex_slots;  /* 0x74 */
    s16 *tex_frame_ptrs[2];         /* 0x78..0x7F */
} Wave6bModsMenuJfgMenuModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, vertices) == 0x04, "JfgMenuModelInst.vertices offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, anim_reset_flag) == 0x0A, "JfgMenuModelInst.anim_reset_flag offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, active_buf_idx) == 0x0B, "JfgMenuModelInst.active_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, mtx_bufs) == 0x10, "JfgMenuModelInst.mtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, part_offsets) == 0x68, "JfgMenuModelInst.part_offsets offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, tex_slots) == 0x74, "JfgMenuModelInst.tex_slots offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuModelInst, tex_frame_ptrs) == 0x78, "JfgMenuModelInst.tex_frame_ptrs offset mismatch");
#endif

/* Frontend object instance slice referenced by frontendptrs[] and podium slots. */
typedef struct Wave6bModsMenuJfgMenuObjectV2 {
    u8 reserved_00[0x3A];           /* 0x00..0x39 */
    s8 model_idx;                   /* 0x3A */
    u8 reserved_3B[0x19];           /* 0x3B..0x53 */
    OpaquePtr light_data;           /* 0x54 */
    u8 reserved_58[0x10];           /* 0x58..0x67 */
    BytePtr char_data;              /* 0x68 */
    Wave6bModsMenuJfgMenuModelInst **models;      /* 0x6C */
} Wave6bModsMenuJfgMenuObjectV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObjectV2, model_idx) == 0x3A, "JfgMenuObject.model_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObjectV2, light_data) == 0x54, "JfgMenuObject.light_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObjectV2, char_data) == 0x68, "JfgMenuObject.char_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObjectV2, models) == 0x6C, "JfgMenuObject.models offset mismatch");
#endif

/* Game character health slice returned by mainGetGameCharacter(). */
typedef struct JfgMenuCharProfile {
    s16 health_q8;                  /* 0x00 */
    s16 max_health_units;           /* 0x02 */
} JfgMenuCharProfile;

STATIC_ASSERT(offsetof(JfgMenuCharProfile, health_q8) == 0x00, "JfgMenuCharProfile.health_q8 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharProfile, max_health_units) == 0x02, "JfgMenuCharProfile.max_health_units offset mismatch");

/* 8-byte podium slot descriptor entry in gMod018_frontmenupodiumgettiltli_data_13. */
typedef struct JfgMenuPodiumSlotDesc {
    u8 reserved_00[5];              /* 0x00..0x04 */
    u8 tex_frame;                   /* 0x05 */
    u8 reserved_06[2];              /* 0x06..0x07 */
} JfgMenuPodiumSlotDesc;

STATIC_ASSERT(sizeof(JfgMenuPodiumSlotDesc) == 0x08, "JfgMenuPodiumSlotDesc must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMenuPodiumSlotDesc, tex_frame) == 0x05, "JfgMenuPodiumSlotDesc.tex_frame offset mismatch");

/* 6-byte per-character health frontend list entry in gMod018_frontmenupodiumgettiltli_data_21. */
typedef struct JfgMenuHealthCharListEntry {
    s16 list_item;                  /* 0x00 */
    s16 badge_def_idx;              /* 0x02 */
    s16 list_end;                   /* 0x04 */
} JfgMenuHealthCharListEntry;

STATIC_ASSERT(sizeof(JfgMenuHealthCharListEntry) == 0x06, "JfgMenuHealthCharListEntry must be 6 bytes");

/* 6-byte ship rotation entry at +0x10 inside gMod018_frontmenupodiumgettiltli_data_25. */
typedef struct Wave6bModsMenuJfgMenuShipRotEntry {
    s16 rot_x;                      /* 0x00 */
    s16 reserved_02;                /* 0x02 */
    s16 reserved_04;                /* 0x04 */
} Wave6bModsMenuJfgMenuShipRotEntry;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMenuShipRotEntry) == 0x06, "JfgMenuShipRotEntry must be 6 bytes");

/* Packed ship screen config tables overlaid on gMod018_frontmenupodiumgettiltli_data_25 (260 bytes). */
typedef struct JfgMenuShipDataBlock {
    s16 setup_list[8];              /* 0x00..0x0F (0x810626D4) */
    Wave6bModsMenuJfgMenuShipRotEntry rot_table[11]; /* 0x10..0x51 (0x810626E4) */
    u8 reserved_52[6];              /* 0x52..0x57 */
    s8 ship_order[36];              /* 0x58..0x7B (0x8106272C) */
    s8 anim_ids[36][2];             /* 0x7C..0xC3 (0x81062750) */
    f32 anim_speeds[16];            /* 0xC4..0x103 (0x81062798) */
} JfgMenuShipDataBlock;

STATIC_ASSERT(sizeof(JfgMenuShipDataBlock) == 0x104, "JfgMenuShipDataBlock must be 260 bytes");
STATIC_ASSERT(offsetof(JfgMenuShipDataBlock, rot_table) == 0x10, "JfgMenuShipDataBlock.rot_table offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuShipDataBlock, ship_order) == 0x58, "JfgMenuShipDataBlock.ship_order offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuShipDataBlock, anim_ids) == 0x7C, "JfgMenuShipDataBlock.anim_ids offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuShipDataBlock, anim_speeds) == 0xC4, "JfgMenuShipDataBlock.anim_speeds offset mismatch");

/* Zero-cast ABI and global accessors for mod_menu_5_helpers.c. */
static inline OpaquePtr jfgMenuCharIdAsOpaque(s32 char_id) {
    return (OpaquePtr)(intptr_t)char_id;
}

static inline s32 jfgMenuAddrAsS32(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline JfgMenuFrontSlot *jfgMenuCurrentObjects(void) {
    return (JfgMenuFrontSlot *)(void *)&currentobjects;
}

static inline Wave6bModsMenuJfgMenuObjectV2 *jfgMenuFrontAssetObj(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return (Wave6bModsMenuJfgMenuObjectV2 *)table[index];
}

static inline Wave6bModsMenuJfgMenuObjectV2 *jfgMenuPlayerObj(s32 player_no) {
    return (Wave6bModsMenuJfgMenuObjectV2 *)(uintptr_t)(u32)objGetPlayerNo(player_no);
}

static inline Wave6bModsMenuJfgMenuObjectV2 **jfgMenuPodiumObjects(void) {
    return (Wave6bModsMenuJfgMenuObjectV2 **)(void *)&gMod018_frontmenupodiumgettiltli_bss_49;
}

static inline f32 *jfgMenuPodiumElevs(void) {
    return (f32 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_50;
}

static inline f32 jfgMenuGetPodiumWobbleX(void) {
    return *(const f32 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_52;
}

static inline s8 jfgMenuGetPodiumSelectedA(void) {
    return *(const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_56;
}

static inline s8 jfgMenuGetPodiumSelectedB(void) {
    return gMod018_frontmenupodiumgettiltli_bss_57;
}

static inline const JfgMenuPodiumSlotDesc *jfgMenuPodiumSlotDescs(void) {
    return (const JfgMenuPodiumSlotDesc *)(const void *)&gMod018_frontmenupodiumgettiltli_data_13;
}

static inline f32 jfgMenuGetPodiumScale(void) {
    return *(const f32 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_60;
}

static inline f32 jfgMenuGetShipInitZoom(void) {
    return *(const f32 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_61;
}

static inline s16 *jfgMenuFrontEndList(s32 *sym) {
    return (s16 *)(void *)sym;
}

static inline JfgMenuHealthCharListEntry *jfgMenuHealthCharLists(void) {
    return (JfgMenuHealthCharListEntry *)(void *)&gMod018_frontmenupodiumgettiltli_data_21;
}

static inline const s8 *jfgMenuGeminiTexSlots(void) {
    return (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_22;
}

static inline const JfgMenuShipDataBlock *jfgMenuShipData(void) {
    return (const JfgMenuShipDataBlock *)(const void *)&gMod018_frontmenupodiumgettiltli_data_25;
}

static inline const s8 *jfgMenuShipPartIndices(void) {
    return (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_26;
}

static inline s16 *jfgMenuHealthAnimTimer(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_68;
}

static inline s8 *jfgMenuHealthShownPips(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_69;
}

static inline s8 *jfgMenuShipCurrentIdx(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_5;
}

static inline s8 *jfgMenuShipSelectedIdx(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_6;
}

static inline s8 *jfgMenuShipCursorIdx(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_8;
}

static inline s8 *jfgMenuShipTimerB(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_10;
}

static inline s8 *jfgMenuShipState11(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_11;
}

static inline s16 *jfgMenuShipInitRotX(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_12;
}

static inline s16 *jfgMenuShipAnimId(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_14;
}

static inline s16 *jfgMenuShipScale(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_16;
}

static inline f32 *jfgMenuShipZoom(void) {
    return (f32 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_17;
}

static inline f32 *jfgMenuShipAnimSpeed(void) {
    return (f32 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_18;
}

static inline s8 *jfgMenuShipState19(void) {
    return (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_19;
}

static inline const char *jfgMenuHealthFmtStr(void) {
    return (const char *)(const void *)&gMod018_frontmenupodiumgettiltli_data_49;
}

static inline const char *jfgMenuFrontTextStr(s32 index) {
    return (const char *)(intptr_t)front_text[index];
}

static inline void jfgMenuFrontPrintXY(s32 x, s32 y, s32 text_val) {
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, text_val);
}

static inline void jfgMenuFrontPrintStr(s32 x, s32 y, const char *str) {
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, (s32)(intptr_t)str);
}

static inline void jfgMenuLightObject(Wave6bModsMenuJfgMenuObjectV2 *podium_obj, Wave6bModsMenuJfgMenuModelInst *model_inst, OpaquePtr light_data, Mtx44 *mtx) {
    lightObject(podium_obj, model_inst, light_data, (s32 *)(void *)mtx);
}

static inline void jfgMenuPushFloatModelMtx(Mtx44 *mtx) {
    camPushFloatModelMtx((BytePtr *)(void *)&frontgfx, (s32 *)(void *)&frontmtx, (s32 *)(void *)mtx);
}

static inline void jfgMenuRestoreModelMtx(void) {
    camRestoreModelMtx((BytePtr *)(void *)&frontgfx);
}

static inline void jfgMenuTexDPInit(void) {
    texDPInit((BytePtr *)(void *)&frontgfx);
}

static inline void jfgMenuStandardPersp(void) {
    camStandardPersp((BytePtr *)(void *)&frontgfx, (BytePtr *)(void *)&frontmtx);
}

static inline u32 jfgMenuKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_MENU_KSEG0_TO_SEG0_OFFSET;
}

static inline u32 jfgMenuWordKseg0ToSeg0(u32 addr) {
    return addr + JFG_MENU_KSEG0_TO_SEG0_OFFSET;
}

static inline void jfgMenuEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B08_H */
