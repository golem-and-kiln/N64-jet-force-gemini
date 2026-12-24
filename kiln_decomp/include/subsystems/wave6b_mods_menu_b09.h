#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B09_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B09_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and inline ABI/global accessors for
 * src/game/modules/menu/mod_menu_5_ops.c and src/game/modules/menu/mod_menu_6.c
 * (batch wave6b_mods_menu_b09).
 */

/* Shared frontend/menu constants. */
#define JFG_MENU_CAM_FOV_DEFAULT         52.0f
#define JFG_MENU_CAM_FOV_ZOOM_TARGET     22.0f
#define JFG_MENU_CAM_FOV_ZOOM_RATE       0.125f
#define JFG_MENU_SCALE_FULL              255.0f
#define JFG_MENU_INV_SCALE_STEP          0.0078125f

#define JFG_MENU_OBJ_PODIUM              0x19
#define JFG_MENU_OBJ_CHAR_MODEL          0x1A
#define JFG_MENU_OBJ_BG_GRID             0x1F
#define JFG_MENU_OBJ_INV_ICON            0x32

#define JFG_MENU_CHAR_BASE_MODEL         0x5E
#define JFG_MENU_CHAR_ARMOR_MODEL        0x9A
#define JFG_MENU_CHAR_ARMOR_BIT          0x04
#define JFG_MENU_CHAR_JUNO_BASE          0x5F
#define JFG_MENU_CHAR_LUPUS_BASE         0x60
#define JFG_MENU_CHAR_JUNO_ARMOR         0x9B
#define JFG_MENU_CHAR_LUPUS_ARMOR        0x9C
#define JFG_MENU_SLOT_CHAR_MODEL         0x1A
#define JFG_MENU_SLOT_INV_ITEM           0x32
#define JFG_MENU_SLOT_ROT_LOCKED         ((s16)-0x8000)

#define JFG_MENU_OPTION_COUNT            8
#define JFG_MENU_ARROW_TEX_COUNT         3
#define JFG_MENU_PARTICLE_COUNT          40
#define JFG_MENU_PARTICLE_COLOR_COUNT    6
#define JFG_MENU_TILT_LIST_OFFSET        4

#define JFG_MENU_FLAG_TRIBAL_GATE        0x5F
#define JFG_MENU_FLAG_SPARE_GATE         0x64
#define JFG_MENU_FLAG_CAPACITOR_A        0x2C
#define JFG_MENU_FLAG_CAPACITOR_B        0x2D
#define JFG_MENU_FLAG_CAPACITOR_C        0x2E

#define JFG_MENU_INV_ITEM_SPECIAL_23     0x17
#define JFG_MENU_INV_ITEM_SPECIAL_24     0x18
#define JFG_MENU_INV_ITEM_SPECIAL_25     0x19
#define JFG_MENU_INV_MODEL_WEAPONS       0x91
#define JFG_MENU_INV_MODEL_COLLECTIBLES  0xA0
#define JFG_MENU_INV_SLOT_COUNT          5

#define JFG_MENU_KSEG0_WRAP_BASE         0x80000000U
#define JFG_MENU_DL_CMD_VTX_BASE         0x04000026U
#define JFG_MENU_DL_CMD_TRI_TAB          0x05000010U
#define JFG_MENU_DL_CMD_RDPPIPESYNC      0xE7000000U

#define JFG_MENU_JOY_STICK_NEG           (-32)
#define JFG_MENU_JOY_STICK_POS           33
#define JFG_MENU_BTN_CONFIRM             0x5000U
#define JFG_MENU_BTN_BACK                0x4000U
#define JFG_MENU_BTN_SAVE                0x2000U
#define JFG_MENU_BTN_SELECT              0x8000U

#define JFG_MENU_SFX_MOVE                0x16B
#define JFG_MENU_SFX_CONFIRM             0x16D
#define JFG_MENU_SFX_CHAR_SWITCH         0x221

/* front_text[] pointer-table indices (byte_offset / 4). */
#define JFG_MENU_TEXT_CHAR_NAMES_BASE    (0x628 / 4)
#define JFG_MENU_TEXT_INV_ROW_0          (0x6D8 / 4)
#define JFG_MENU_TEXT_INV_ROW_1          (0x6DC / 4)
#define JFG_MENU_TEXT_INV_ROW_2          (0x6E0 / 4)
#define JFG_MENU_TEXT_INV_ROW_3          (0x6E4 / 4)
#define JFG_MENU_TEXT_INV_ROW_4          (0x6E8 / 4)
#define JFG_MENU_TEXT_INV_ROW_5          (0x6EC / 4)
#define JFG_MENU_TEXT_SAVE_PROMPT        (0x848 / 4)
#define JFG_MENU_TEXT_SAVED_NOTICE       (0x84C / 4)

#define JFG_OPT_TEXT_SUB_0               (0x264 / 4)
#define JFG_OPT_TEXT_SUB_1               (0x268 / 4)
#define JFG_OPT_TEXT_ALT_0               (0x274 / 4)
#define JFG_OPT_TEXT_ALT_1               (0x278 / 4)
#define JFG_OPT_TEXT_HDR_0               (0x4BC / 4)
#define JFG_OPT_TEXT_HDR_1               (0x4C0 / 4)

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct Wave6bModsMenuJfgMenuFrontSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 def_idx;
    f32 scale;
    Vec3f pos;
    f32 extra;
    s8 flags_1C;
    s8 flags_1D;
    s8 flags_1E;
    s8 flags_1F;
} Wave6bModsMenuJfgMenuFrontSlot;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMenuFrontSlot) == 0x20, "JfgMenuFrontSlot must be 32 bytes");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuFrontSlot, def_idx) == 0x06, "JfgMenuFrontSlot.def_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuFrontSlot, scale) == 0x08, "JfgMenuFrontSlot.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuFrontSlot, pos) == 0x0C, "JfgMenuFrontSlot.pos offset mismatch");

/* Player state slice pointed to by player_obj->state_ptr (+0x68). */
typedef struct JfgMenuPlayerState {
    s8 player_no;
    s8 char_flags;
} JfgMenuPlayerState;

/* Game state header returned by mainGetGame(). */
typedef struct Wave6bModsMenuJfgMenuGameState {
    s8 active_char_flags;
    u8 reserved_01[2];
    s8 save_slot;
    u8 reserved_04[5];
    u8 progress_flags_09;
    u8 reserved_0A[0x1E];
    u8 ship_parts[JFG_MENU_INV_SLOT_COUNT];
} Wave6bModsMenuJfgMenuGameState;

STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuGameState, save_slot) == 0x03, "JfgMenuGameState.save_slot offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuGameState, progress_flags_09) == 0x09, "JfgMenuGameState.progress_flags_09 offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuGameState, ship_parts) == 0x28, "JfgMenuGameState.ship_parts offset mismatch");

/* Per-character save stats returned by mainGetGameCharacter(). */
typedef struct JfgMenuGameChar {
    u8 reserved_00[4];
    u8 reserved_04;
    u8 spawn_entry_05;
    u16 stat_06;
    u16 stat_08;
    u8 reserved_0A[8];
    s16 stat_12;
    u8 reserved_14[0x60];
    u16 level_74;
} JfgMenuGameChar;

STATIC_ASSERT(offsetof(JfgMenuGameChar, spawn_entry_05) == 0x05, "JfgMenuGameChar.spawn_entry_05 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameChar, stat_06) == 0x06, "JfgMenuGameChar.stat_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameChar, stat_08) == 0x08, "JfgMenuGameChar.stat_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameChar, stat_12) == 0x12, "JfgMenuGameChar.stat_12 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameChar, level_74) == 0x74, "JfgMenuGameChar.level_74 offset mismatch");

/* Frontend object definition lighting fields (+0x40 of JfgMenuObj). */
typedef struct JfgMenuObjDef {
    u8 reserved_00[0x90];
    f32 diffuse_scale;
    f32 ambient_scale;
    u8 reserved_98[4];
    s16 light_r;
    s16 light_g;
    s16 light_b;
} JfgMenuObjDef;

STATIC_ASSERT(offsetof(JfgMenuObjDef, diffuse_scale) == 0x90, "JfgMenuObjDef.diffuse_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObjDef, ambient_scale) == 0x94, "JfgMenuObjDef.ambient_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObjDef, light_r) == 0x9C, "JfgMenuObjDef.light_r offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObjDef, light_b) == 0xA0, "JfgMenuObjDef.light_b offset mismatch");

/* Object light descriptor (+0x54 of JfgMenuObj). */
typedef struct JfgMenuLightData {
    u8 reserved_00[0x10];
    s32 params[1];
} JfgMenuLightData;

STATIC_ASSERT(offsetof(JfgMenuLightData, params) == 0x10, "JfgMenuLightData.params offset mismatch");

/* Mesh header slice inspected for gun attachment flags. */
typedef struct JfgMenuMesh {
    u8 reserved_00[0x2D];
    u8 has_gun_pos;
} JfgMenuMesh;

STATIC_ASSERT(offsetof(JfgMenuMesh, has_gun_pos) == 0x2D, "JfgMenuMesh.has_gun_pos offset mismatch");

/* Animation/matrix sub-state pointed to by *(obj->state_6C). */
typedef struct JfgMenuSubState {
    JfgMenuMesh *mesh;
    u8 reserved_04[6];
    s8 frame_delta;
    s8 mtx_idx;
    u8 reserved_0C[4];
    s32 *mtx_list[22];
    Vec3f *gun_attach_pos;
} JfgMenuSubState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuSubState, frame_delta) == 0x0A, "JfgMenuSubState.frame_delta offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuSubState, mtx_list) == 0x10, "JfgMenuSubState.mtx_list offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuSubState, gun_attach_pos) == 0x68, "JfgMenuSubState.gun_attach_pos offset mismatch");
#endif

/* Gun matrix and aim attachment buffer (+0x68 of JfgMenuObj). */
typedef struct JfgMenuGunMtx {
    u8 reserved_00[0x30];
    Vec3f muzzle_pos;
    u8 reserved_3C[4];
    Vec3f aim_target;
} JfgMenuGunMtx;

STATIC_ASSERT(offsetof(JfgMenuGunMtx, muzzle_pos) == 0x30, "JfgMenuGunMtx.muzzle_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuGunMtx, aim_target) == 0x40, "JfgMenuGunMtx.aim_target offset mismatch");

struct JfgMenuObj;

typedef struct JfgMenuObjExtra {
    u8 reserved_00[4];
    struct JfgMenuObj *gun_obj;
} JfgMenuObjExtra;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuObjExtra, gun_obj) == 0x04, "JfgMenuObjExtra.gun_obj offset mismatch");
#endif

/* Frontend/player object instance header slice. */
typedef struct JfgMenuObj {
    u8 reserved_00[0x28];
    f32 anim_frame;
    u8 reserved_2C[0x0E];
    s8 tex_frame_3A;
    s8 anim_idx_3B;
    u8 reserved_3C[4];
    JfgMenuObjDef *def_40;
    u8 reserved_44[0x10];
    JfgMenuLightData *light_54;
    u8 reserved_58[8];
    JfgMenuObjExtra *extra_60;
    u8 reserved_64[4];
    OpaquePtr state_68;
    JfgMenuSubState **state_6C;
    u8 reserved_70[0x1C];
    s32 anim_state_8C;
    u8 reserved_90[0x11];
    s8 menu_flag_A1;
} JfgMenuObj;

STATIC_ASSERT(offsetof(JfgMenuObj, anim_frame) == 0x28, "JfgMenuObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, tex_frame_3A) == 0x3A, "JfgMenuObj.tex_frame_3A offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, anim_idx_3B) == 0x3B, "JfgMenuObj.anim_idx_3B offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuObj, def_40) == 0x40, "JfgMenuObj.def_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, light_54) == 0x54, "JfgMenuObj.light_54 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, extra_60) == 0x60, "JfgMenuObj.extra_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, state_68) == 0x68, "JfgMenuObj.state_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, state_6C) == 0x6C, "JfgMenuObj.state_6C offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, anim_state_8C) == 0x8C, "JfgMenuObj.anim_state_8C offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObj, menu_flag_A1) == 0xA1, "JfgMenuObj.menu_flag_A1 offset mismatch");
#endif

/* 8-byte menu option descriptor in gMod018_frontmenupodiumgettiltli_data_13. */
typedef struct JfgMenuOptionEntry {
    s32 text_idx;
    u8 screen_id;
    u8 pad_05;
    s16 fade_alpha;
} JfgMenuOptionEntry;

STATIC_ASSERT(sizeof(JfgMenuOptionEntry) == 8, "JfgMenuOptionEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMenuOptionEntry, screen_id) == 0x04, "JfgMenuOptionEntry.screen_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuOptionEntry, fade_alpha) == 0x06, "JfgMenuOptionEntry.fade_alpha offset mismatch");

/* 28-byte menu background particle in gMod018_frontmenupodiumgettiltli_bss_65. */
typedef struct JfgMenuParticle {
    s16 x;
    s16 y;
    s16 z;
    s16 vel_y;
    u32 rgba;
    f32 scale;
    s16 age;
    s16 max_age;
    s16 angle;
    s16 ang_vel;
    s8 fade_rate;
    u8 pad_19[3];
} JfgMenuParticle;

STATIC_ASSERT(sizeof(JfgMenuParticle) == 0x1C, "JfgMenuParticle must be 28 bytes");
STATIC_ASSERT(offsetof(JfgMenuParticle, rgba) == 0x08, "JfgMenuParticle.rgba offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuParticle, scale) == 0x0C, "JfgMenuParticle.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuParticle, age) == 0x10, "JfgMenuParticle.age offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuParticle, angle) == 0x14, "JfgMenuParticle.angle offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuParticle, fade_rate) == 0x18, "JfgMenuParticle.fade_rate offset mismatch");

/* 44-byte sprite object passed to camDoSprite. */
typedef struct JfgMenuSpriteInst {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[16];
    f32 sprite_param;
} JfgMenuSpriteInst;

STATIC_ASSERT(sizeof(JfgMenuSpriteInst) == 0x2C, "JfgMenuSpriteInst must be 44 bytes");
STATIC_ASSERT(offsetof(JfgMenuSpriteInst, rot_z) == 0x04, "JfgMenuSpriteInst.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuSpriteInst, scale) == 0x08, "JfgMenuSpriteInst.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuSpriteInst, pos) == 0x0C, "JfgMenuSpriteInst.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuSpriteInst, sprite_param) == 0x28, "JfgMenuSpriteInst.sprite_param offset mismatch");

/* Tile descriptor entry passed to rcpTileWrite (terminated by tex == NULL). */
typedef struct JfgMenuTileEntry {
    OpaquePtr tex;
    s32 frame;
    s16 offset_x;
    s16 offset_y;
} JfgMenuTileEntry;

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgMenuBorderRect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} JfgMenuBorderRect;

STATIC_ASSERT(sizeof(JfgMenuBorderRect) == 0x0C, "JfgMenuBorderRect must be 12 bytes");

/* 4-byte screen coordinate entry in gMod018_frontmenupodiumgettiltli_bss_27. */
typedef struct JfgInvItemCoord {
    s16 x;
    s16 y;
} JfgInvItemCoord;

STATIC_ASSERT(sizeof(JfgInvItemCoord) == 4, "JfgInvItemCoord must be 4 bytes");

/* 10-byte inventory item descriptor in gMod018_frontmenupodiumgettiltli_data_29. */
typedef struct JfgInvItemEntry {
    s16 model_frame;
    s16 scale_q7;
    s16 step_x;
    s16 item_id;
    s16 reserved_08;
} JfgInvItemEntry;

STATIC_ASSERT(sizeof(JfgInvItemEntry) == 0x0A, "JfgInvItemEntry must be 10 bytes");

/* Layout of gMod018_frontmenupodiumgettiltli_data_11 (anim speeds + character scales). */
typedef struct JfgMod018CharAnimData {
    u8 header_00[8];
    f32 anim_speeds[4][3];
    f32 char_scales[4];
} JfgMod018CharAnimData;

STATIC_ASSERT(offsetof(JfgMod018CharAnimData, anim_speeds) == 0x08, "JfgMod018CharAnimData.anim_speeds offset mismatch");
STATIC_ASSERT(offsetof(JfgMod018CharAnimData, char_scales) == 0x38, "JfgMod018CharAnimData.char_scales offset mismatch");

/* Layout of gMod018_frontmenupodiumgettiltli_data_30 (collectible icons + page models). */
typedef struct JfgMod018PageModelData {
    s32 icon_frames[7];
    s16 page_model_ids[2];
} JfgMod018PageModelData;

STATIC_ASSERT(offsetof(JfgMod018PageModelData, page_model_ids) == 0x1C, "JfgMod018PageModelData.page_model_ids offset mismatch");

/* Display-list / ABI inline adapters (keeps .c files free of pointer casts). */
static inline BytePtr *jfgMenuGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenuMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgMenuMtxS32Cursor(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline BytePtr *jfgMenuVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline Wave6bModsMenuJfgMenuFrontSlot *jfgMenuCurrentSlots(void) {
    return (Wave6bModsMenuJfgMenuFrontSlot *)(void *)&currentobjects;
}

static inline JfgMenuObj *jfgMenuFrontendObj(s32 index) {
    OpaquePtr *table = (OpaquePtr *)(void *)&frontendptrs;
    return (JfgMenuObj *)table[index];
}

static inline JfgMenuObj *jfgMenuPlayerObj(s32 player_idx) {
    return (JfgMenuObj *)(intptr_t)objGetPlayerNo(player_idx);
}

static inline JfgMenuObj *jfgMenuPodiumObj(void) {
    return (JfgMenuObj *)gMainExtData_205;
}

static inline JfgMenuObj *jfgMenuInvIconObj0(void) {
    return (JfgMenuObj *)gMainExtData_215;
}

static inline JfgMenuObj *jfgMenuInvIconObj1(void) {
    return (JfgMenuObj *)gMainExtData_223;
}

static inline OpaquePtr jfgMenuTileTexWordAsOpaque(void) {
    return (OpaquePtr)(intptr_t)gMainExtData_222;
}

static inline void jfgMenuDrawTiles(
    BytePtr *dl_cursor,
    JfgMenuTileEntry *tiles,
    s32 x,
    s32 y,
    u8 r,
    u8 g,
    u8 b,
    u8 a
) {
    rcpTileWrite(dl_cursor, (BytePtr *)(void *)tiles, x, y, r, g, b, a);
}

static inline s32 jfgMenuFrontTextWord(s32 index) {
    return front_text[index];
}

static inline void jfgMenuPrintXY(BytePtr *dl_cursor, s32 x, s32 y, s32 text_word, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, text_ptr, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_word);
}

static inline void jfgMenuPrintXYStr(BytePtr *dl_cursor, s32 x, s32 y, const char *str, s32 align) {
    /* TODO: binary passes (dl_cursor, x, y, str, align); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)str);
}

static inline void jfgMenuFormatS32(char *dst, const void *fmt_sym, s32 val) {
    /* TODO: binary calls sprintf(dst, fmt, val) with format string stored in .data symbol. */
    sprintf(dst, (const char *)fmt_sym, val);
}

static inline s32 jfgMenuGetSelectableCharacter(s32 cur_char, s32 dir) {
    return (s32)(intptr_t)frontGetSelectableCharacter(cur_char, dir);
}

static inline s32 jfgMenuPlayerHas(s32 player_no, s32 char_id, s32 item_id) {
    /* TODO: game_api.h truncates mainPlayerHas to 1 arg; binary passes (player_no, char_id, item_id). */
    (void)char_id;
    (void)item_id;
    return mainPlayerHas(player_no);
}

static inline s8 jfgMenuJoyDx(s32 ctrl_idx) {
    return (&frontJoyDx)[ctrl_idx];
}

static inline s8 jfgMenuJoyDy(s32 ctrl_idx) {
    return (&frontJoyDy)[ctrl_idx];
}

static inline void jfgMenuDrawBorderRects(BytePtr *dl_cursor, s32 count, JfgMenuBorderRect *rects, s32 use_alpha) {
    /* TODO: binary passes rect count as s32 in arg 2; game_api.h types it s16 *. */
    frontDrawRectangles(dl_cursor, (s16 *)(intptr_t)count, rects, use_alpha);
}

static inline void jfgMenuEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)(u32)frontgfx;
    frontgfx += (s32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgMenuKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_MENU_KSEG0_WRAP_BASE;
}

static inline u32 jfgMenuDataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

/* mod_018 global accessors (matches binary RDRAM types). */
static inline const JfgMod018CharAnimData *jfgMod018CharAnimData(void) {
    return (const JfgMod018CharAnimData *)(const void *)&gMod018_frontmenupodiumgettiltli_data_11;
}

static inline const u8 *jfgMod018OptionTexIds(void) {
    return (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_12;
}

static inline JfgMenuOptionEntry *jfgMod018Options(void) {
    return (JfgMenuOptionEntry *)(void *)&gMod018_frontmenupodiumgettiltli_data_13;
}

static inline const s8 *jfgMod018CharArrowFrames(void) {
    return (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_16;
}

static inline const s8 *jfgMod018ArrowTexIds(void) {
    return (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_17;
}

static inline f32 jfgMod018GetInvItemScale(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_data_15, sizeof(val));
    return val;
}

static inline void jfgMod018SetInvItemScale(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_data_15, &val, sizeof(val));
}

static inline s16 jfgMod018GetBackPromptAlpha(void) {
    s16 val = 0;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_data_18, sizeof(val));
    return val;
}

static inline void jfgMod018SetBackPromptAlpha(s16 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_data_18, &val, sizeof(val));
}

static inline const u32 *jfgMod018ParticleColors(void) {
    return (const u32 *)(const void *)((const u8 *)&gMod018_frontmenupodiumgettiltli_data_18 + 4);
}

static inline s16 *jfgMod018InvInitList(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_data_27;
}

static inline s16 *jfgMod018InvSetupList(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_data_28;
}

static inline const s16 *jfgMod018InvLayoutStream(void) {
    return (const s16 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_29;
}

static inline const JfgMod018PageModelData *jfgMod018PageModelData(void) {
    return (const JfgMod018PageModelData *)(const void *)&gMod018_frontmenupodiumgettiltli_data_30;
}

static inline const u8 *jfgMod018InvTabVtxBytes(s32 page_idx) {
    return (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_31 + (page_idx * 0x1E);
}

static inline const void *jfgMod018InvTabDl(void) {
    return (const void *)&gMod018_frontmenupodiumgettiltli_data_32;
}

static inline s16 *jfgMod018PodiumTiltList(void) {
    return (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_1;
}

static inline JfgInvItemCoord *jfgMod018InvItemCoords(void) {
    return (JfgInvItemCoord *)(void *)&gMod018_frontmenupodiumgettiltli_bss_27;
}

static inline f32 jfgMod018GetAnimSpeed(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_51, sizeof(val));
    return val;
}

static inline void jfgMod018SetAnimSpeed(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_51, &val, sizeof(val));
}

static inline f32 jfgMod018GetZoomFov(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_52, sizeof(val));
    return val;
}

static inline void jfgMod018SetZoomFov(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_52, &val, sizeof(val));
}

static inline u8 jfgMod018GetCharModelId(void) {
    u8 val = 0U;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_53, sizeof(val));
    return val;
}

static inline void jfgMod018SetCharModelId(u8 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_53, &val, sizeof(val));
}

static inline s8 jfgMod018GetSelectedOpt(void) {
    s8 val = 0;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_56, sizeof(val));
    return val;
}

static inline void jfgMod018SetSelectedOpt(s8 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_56, &val, sizeof(val));
}

static inline s8 jfgMod018GetTransitionDelay(void) {
    s8 val = 0;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_58, sizeof(val));
    return val;
}

static inline void jfgMod018SetTransitionDelay(s8 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_58, &val, sizeof(val));
}

static inline JfgMenuParticle *jfgMod018Particles(void) {
    return (JfgMenuParticle *)gMod018_frontmenupodiumgettiltli_bss_65;
}

/* mod_037 options page accessors (matches binary RDRAM types). */
static inline s16 *jfgMod037OptInitListA(void) {
    return (s16 *)(void *)&gMod037_frontcleanupoptionspage_data_4;
}

static inline s16 *jfgMod037OptInitListB(void) {
    return (s16 *)(void *)&gMod037_frontcleanupoptionspage_data_5;
}

static inline s16 *jfgMod037OptSetupList(void) {
    return (s16 *)(void *)&gMod037_frontcleanupoptionspage_data_6;
}

static inline s32 *jfgMod037OptTextGroup1(void) {
    return &gMod037_frontcleanupoptionspage_bss_1;
}

static inline s32 *jfgMod037OptTextGroup2(void) {
    return &gMod037_frontcleanupoptionspage_bss_2;
}

static inline s32 *jfgMod037OptTextGroup3(void) {
    return &gMod037_frontcleanupoptionspage_bss_3;
}

static inline s32 *jfgMod037OptTextGroup4(void) {
    return &gMod037_frontcleanupoptionspage_bss_4;
}

static inline void jfgMod037SetOptDelay16(s16 val) {
    memcpy(&gMod037_frontcleanupoptionspage_bss_8, &val, sizeof(val));
}

static inline void jfgMod037SetOptScale(f32 val) {
    memcpy(&gMod037_frontcleanupoptionspage_bss_9, &val, sizeof(val));
}

static inline void jfgMod037SetOptCursorF32(f32 val) {
    memcpy(&gMod037_frontcleanupoptionspage_bss_17, &val, sizeof(val));
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B09_H */
