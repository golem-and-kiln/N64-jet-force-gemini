#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B07_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B07_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/menu/mod_menu_5.c and
 * src/game/modules/menu/mod_menu_5_ext.c (batch wave6b_mods_menu_b07).
 */

/* Weapon and ship screen constants. */
#define JFG_MENU_WEAPON_COUNT           0x0F
#define JFG_MENU_WEAPON_LAST_IDX        0x0E
#define JFG_MENU_WEAPON_SPECIAL_ID      0x0A
#define JFG_MENU_WEAPON_ROT_Z_TARGET    0x3000
#define JFG_MENU_WEAPON_DESC_LINES      5
#define JFG_MENU_WEAPON_DESC_BASE_IDX   (0x2CC / 4)
#define JFG_MENU_WEAPON_NAME_BASE_IDX   (0xE4 / 4)
#define JFG_MENU_TEXT_AMMO_LABEL_IDX    (0x2BC / 4)
#define JFG_MENU_TEXT_MAX_LABEL_IDX     (0x2C0 / 4)
#define JFG_MENU_TEXT_KILLS_LABEL_IDX   (0x2C4 / 4)
#define JFG_MENU_TEXT_ACC_LABEL_IDX     (0x2C8 / 4)

#define JFG_MENU_QUICK_WEAPON_SLOTS     4
#define JFG_MENU_DPAD_UP                0x0800U
#define JFG_MENU_DPAD_RIGHT             0x0100U
#define JFG_MENU_DPAD_DOWN              0x0400U
#define JFG_MENU_DPAD_LEFT              0x0200U
#define JFG_MENU_BTN_B                  0x4000U
#define JFG_MENU_BTN_Z_TRIG             0x2000U

#define JFG_MENU_JOY_THRESH_LEFT        (-0x20)
#define JFG_MENU_JOY_THRESH_RIGHT       0x21

#define JFG_MENU_FOV_DEG                52.0f
#define JFG_MENU_SCALE_ONE              1.0f
#define JFG_MENU_ALPHA_MAX              0xFF
#define JFG_MENU_FADE_MAX               0x60
#define JFG_MENU_DPAD_SHOW_FRAMES       0x12C
#define JFG_MENU_DPAD_PEEK_FRAMES       0x3C

#define JFG_MENU_SFX_CURSOR_MOVE        0x16B
#define JFG_MENU_SFX_DPAD_ASSIGN        0x16D

#define JFG_MENU_RUNLINK_PAUSE_MOD      0x14
#define JFG_MENU_RUNLINK_SHIP_MOD       0x2B

#define JFG_MENU_OBJ_PODIUM_0           0x21
#define JFG_MENU_OBJ_PODIUM_1           0x22
#define JFG_MENU_OBJ_PODIUM_2           0x23
#define JFG_MENU_OBJ_PODIUM_3           0x24
#define JFG_MENU_OBJ_WEAPON_SLOT        0x18
#define JFG_MENU_OBJ_SHIP_PREVIEW       0x25
#define JFG_MENU_OBJ_SHIP_WORLD         0x26

#define JFG_MENU_SHIP_COUNT             12
#define JFG_MENU_SHIP_LAST_IDX          11
#define JFG_MENU_SHIP_ITEM_BASE         0x6F
#define JFG_MENU_SHIP_FLAG_BASE         0x20
#define JFG_MENU_SHIP_BEACON_SLOTS      3
#define JFG_MENU_SHIP_BEACON_INIT_R     0x1E
#define JFG_MENU_SHIP_TILT_HOLD_FRAMES  0x78
#define JFG_MENU_SHIP_TURN_RATE         0.0325f
#define JFG_MENU_SHIP_LOCKED_FLAG       0x25
#define JFG_MENU_SHIP_BLINK_PERIOD      0x1E
#define JFG_MENU_SHIP_BLINK_BIT         0x100

#define JFG_MENU_INIT_PARTICLE_COUNT    8
#define JFG_MENU_INIT_ROW_COUNT         10
#define JFG_MENU_INIT_CELLS_PER_ROW     4
#define JFG_MENU_INIT_ALLOC_BYTES       0x460
#define JFG_MENU_INIT_PARTICLE_TYPE     0x1B0
#define JFG_MENU_INIT_PARTICLE_SIZE     0x0A
#define JFG_MENU_CHAR_ITEM_BASE_STD     0x5E
#define JFG_MENU_CHAR_ITEM_BASE_ALT     0x9A
#define JFG_MENU_CHAR_ALT_FLAG          0x04
#define JFG_MENU_CHAR_SLOT_MASK         0x03
#define JFG_MENU_FRONT_BG_SLOT          0x65

/* Fast3D / RDP commands emitted directly to frontgfx. */
#define JFG_MENU_DL_SETPRIMCOLOR        0xFA000000U
#define JFG_MENU_DL_SETENVCOLOR         0xFB000000U
#define JFG_MENU_DL_SETCOMBINE          0xF8000000U
#define JFG_MENU_DL_FILLRECT            0xF61EC214U
#define JFG_MENU_DL_SCISSOR_SHIP        0xED0A0050U
#define JFG_MENU_DL_VTX_SHIP            0x07020010U
#define JFG_MENU_DL_MOVEMEM_FOG         0xBC000008U
#define JFG_MENU_DL_COLOR_WHITE         0xFFFFFFFFU
#define JFG_MENU_DL_ENV_WHITE_MASK      0xFFFFFF00U

/* Global game state slice used by weaponScreen and frontmenupodiumgettiltlist_step_6. */
typedef struct JfgMenuGameState {
    u8 reserved_00[0x2C2];      /* 0x000..0x2C1 */
    u16 char_slot_2c2;          /* 0x2C2 */
    u8 reserved_2C4[0x1B0];     /* 0x2C4..0x473 */
    s32 weapon_shots[16];       /* 0x474..0x4B3 */
    u32 weapon_hits[16];        /* 0x4B4..0x4F3 */
    u16 weapon_kills[16];       /* 0x4F4..0x513 */
    u8 reserved_514[0x20];      /* 0x514..0x533 */
    u8 quick_weapons[4];        /* 0x534..0x537 */
} JfgMenuGameState;

STATIC_ASSERT(offsetof(JfgMenuGameState, char_slot_2c2) == 0x2C2, "JfgMenuGameState.char_slot_2c2 mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameState, weapon_shots) == 0x474, "JfgMenuGameState.weapon_shots mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameState, weapon_hits) == 0x4B4, "JfgMenuGameState.weapon_hits mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameState, weapon_kills) == 0x4F4, "JfgMenuGameState.weapon_kills mismatch");
STATIC_ASSERT(offsetof(JfgMenuGameState, quick_weapons) == 0x534, "JfgMenuGameState.quick_weapons mismatch");

/* Per-character weapon stats returned by mainGetGameCharacter(). */
typedef struct Wave6bModsMenuJfgMenuCharState {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u16 weapon_mask;            /* 0x0A */
    u8 reserved_0C[0x08];       /* 0x0C..0x13 */
    u16 ammo_count[16];         /* 0x14..0x33 */
    u16 ammo_max[16];           /* 0x34..0x53 */
} Wave6bModsMenuJfgMenuCharState;

STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuCharState, weapon_mask) == 0x0A, "JfgMenuCharState.weapon_mask mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuCharState, ammo_count) == 0x14, "JfgMenuCharState.ammo_count mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuCharState, ammo_max) == 0x34, "JfgMenuCharState.ammo_max mismatch");

/* Player controller prefix stored at player->ctrl (+0x68). */
typedef struct JfgMenuPlayerCtrl {
    s8 player_id;               /* 0x00 */
    s8 char_slot;               /* 0x01 */
} JfgMenuPlayerCtrl;

STATIC_ASSERT(offsetof(JfgMenuPlayerCtrl, char_slot) == 0x01, "JfgMenuPlayerCtrl.char_slot mismatch");

/* 12-byte 3D ship marker entry in model_inst->markers_68. */
typedef struct JfgMenuShipMarker {
    f32 x;                      /* 0x00 */
    f32 y;                      /* 0x04 */
    f32 z;                      /* 0x08 */
} JfgMenuShipMarker;

STATIC_ASSERT(sizeof(JfgMenuShipMarker) == 0x0C, "JfgMenuShipMarker must be 12 bytes");

/* 8-byte animated texture descriptor in model_inst->anim_tex_entries_74. */
typedef struct JfgMenuAnimTexEntry {
    s16 value_00;               /* 0x00 */
    s16 value_02;               /* 0x02 */
    s32 tag_04;                 /* 0x04 */
} JfgMenuAnimTexEntry;

STATIC_ASSERT(sizeof(JfgMenuAnimTexEntry) == 0x08, "JfgMenuAnimTexEntry must be 8 bytes");

/* Texture scale header referenced by model_hdr->tex_table_18[tag]. */
typedef struct JfgMenuTexInfo {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 scale_16;               /* 0x16 */
} JfgMenuTexInfo;

STATIC_ASSERT(offsetof(JfgMenuTexInfo, scale_16) == 0x16, "JfgMenuTexInfo.scale_16 mismatch");

typedef struct JfgMenuTexSlot {
    JfgMenuTexInfo *info;       /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgMenuTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMenuTexSlot) == 0x08, "JfgMenuTexSlot must be 8 bytes");
#endif

/* Model definition header referenced by model_inst->model (+0x00). */
typedef struct JfgMenuModelHeader {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    JfgMenuTexSlot *tex_slots;  /* 0x18 */
    u8 reserved_1C[0x10];       /* 0x1C..0x2B */
    u8 anim_tex_count;          /* 0x2C */
} JfgMenuModelHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuModelHeader, anim_tex_count) == 0x2C, "JfgMenuModelHeader.anim_tex_count mismatch");
#endif

/* Model instance state referenced via obj->model_slots[0]. */
typedef struct JfgMenuModelInst {
    JfgMenuModelHeader *model;          /* 0x00 */
    u8 reserved_04[0x06];               /* 0x04..0x09 */
    s8 needs_update;                    /* 0x0A */
    s8 dl_slot_idx;                     /* 0x0B */
    u8 reserved_0C[0x04];               /* 0x0C..0x0F */
    s32 *matrices[2];                   /* 0x10..0x17 */
    u8 reserved_18[0x50];               /* 0x18..0x67 */
    JfgMenuShipMarker *markers_68;      /* 0x68 */
    u8 reserved_6C[0x08];               /* 0x6C..0x73 */
    JfgMenuAnimTexEntry *tex_entries;   /* 0x74 */
    s16 *tex_vtx_lists[2];              /* 0x78..0x7F */
} JfgMenuModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuModelInst, needs_update) == 0x0A, "JfgMenuModelInst.needs_update mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelInst, dl_slot_idx) == 0x0B, "JfgMenuModelInst.dl_slot_idx mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelInst, matrices) == 0x10, "JfgMenuModelInst.matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelInst, markers_68) == 0x68, "JfgMenuModelInst.markers_68 mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelInst, tex_entries) == 0x74, "JfgMenuModelInst.tex_entries mismatch");
STATIC_ASSERT(offsetof(JfgMenuModelInst, tex_vtx_lists) == 0x78, "JfgMenuModelInst.tex_vtx_lists mismatch");
#endif

/* Light configuration slice at obj->data_40 (+0x40). */
typedef struct JfgMenuLightConfig {
    u8 reserved_00[0x90];       /* 0x00..0x8F */
    f32 intensity_scale_90;     /* 0x90 */
    f32 color_scale_94;         /* 0x94 */
    u8 reserved_98[0x04];       /* 0x98..0x9B */
    s16 angle_9c;               /* 0x9C */
    s16 angle_9e;               /* 0x9E */
    s16 angle_a0;               /* 0xA0 */
} JfgMenuLightConfig;

STATIC_ASSERT(offsetof(JfgMenuLightConfig, intensity_scale_90) == 0x90, "JfgMenuLightConfig.intensity_scale_90 mismatch");
STATIC_ASSERT(offsetof(JfgMenuLightConfig, color_scale_94) == 0x94, "JfgMenuLightConfig.color_scale_94 mismatch");
STATIC_ASSERT(offsetof(JfgMenuLightConfig, angle_9c) == 0x9C, "JfgMenuLightConfig.angle_9c mismatch");
STATIC_ASSERT(offsetof(JfgMenuLightConfig, angle_a0) == 0xA0, "JfgMenuLightConfig.angle_a0 mismatch");

/* Object light state block at obj->light_state (+0x54). */
typedef struct JfgMenuLightState {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s32 target_10;              /* 0x10 */
} JfgMenuLightState;

STATIC_ASSERT(offsetof(JfgMenuLightState, target_10) == 0x10, "JfgMenuLightState.target_10 mismatch");

/* Frontend/menu actor object layout. */
typedef struct Wave6bModsMenuJfgMenuObject {
    u8 reserved_00[0x28];               /* 0x00..0x27 */
    f32 anim_time;                      /* 0x28 */
    u8 reserved_2C[0x0E];               /* 0x2C..0x39 */
    s8 model_idx;                       /* 0x3A */
    u8 reserved_3B[0x05];               /* 0x3B..0x3F */
    JfgMenuLightConfig *light_cfg_40;   /* 0x40 */
    u8 reserved_44[0x10];               /* 0x44..0x53 */
    JfgMenuLightState *light_state;     /* 0x54 */
    u8 reserved_58[0x10];               /* 0x58..0x67 */
    JfgMenuPlayerCtrl *ctrl;            /* 0x68 */
    JfgMenuModelInst **model_slots;     /* 0x6C */
    u8 reserved_70[0x14];               /* 0x70..0x83 */
    s32 active_flag_84;                 /* 0x84 */
    u8 reserved_88[0x04];               /* 0x88..0x8B */
    s32 state_8c;                       /* 0x8C */
    u8 reserved_90[0x11];               /* 0x90..0xA0 */
    s8 light_enabled_a1;                /* 0xA1 */
} Wave6bModsMenuJfgMenuObject;

STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, anim_time) == 0x28, "JfgMenuObject.anim_time mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, model_idx) == 0x3A, "JfgMenuObject.model_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, light_cfg_40) == 0x40, "JfgMenuObject.light_cfg_40 mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, light_state) == 0x54, "JfgMenuObject.light_state mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, ctrl) == 0x68, "JfgMenuObject.ctrl mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, model_slots) == 0x6C, "JfgMenuObject.model_slots mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, active_flag_84) == 0x84, "JfgMenuObject.active_flag_84 mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, state_8c) == 0x8C, "JfgMenuObject.state_8c mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMenuObject, light_enabled_a1) == 0xA1, "JfgMenuObject.light_enabled_a1 mismatch");
#endif

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMenuFrontObjSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    f32 extra;                  /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
} JfgMenuFrontObjSlot;

STATIC_ASSERT(sizeof(JfgMenuFrontObjSlot) == 0x20, "JfgMenuFrontObjSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMenuFrontObjSlot, rot_z) == 0x04, "JfgMenuFrontObjSlot.rot_z mismatch");
STATIC_ASSERT(offsetof(JfgMenuFrontObjSlot, def_idx) == 0x06, "JfgMenuFrontObjSlot.def_idx mismatch");
STATIC_ASSERT(offsetof(JfgMenuFrontObjSlot, pos) == 0x0C, "JfgMenuFrontObjSlot.pos mismatch");

/* Sprite descriptor passed to camDo2DSprite in weaponScreen. */
typedef struct JfgMenuSpriteObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} JfgMenuSpriteObj;

STATIC_ASSERT(offsetof(JfgMenuSpriteObj, scale) == 0x08, "JfgMenuSpriteObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgMenuSpriteObj, pos) == 0x0C, "JfgMenuSpriteObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgMenuSpriteObj, sprite_param) == 0x28, "JfgMenuSpriteObj.sprite_param mismatch");

/* Camera transform state returned by camGetPtr(). */
typedef struct JfgMenuCamera {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 pad_06;                 /* 0x06 */
    u32 reserved_08;            /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgMenuCamera;

STATIC_ASSERT(offsetof(JfgMenuCamera, pos) == 0x0C, "JfgMenuCamera.pos mismatch");

/* Setup descriptor passed to objSetupObject in menuScreenInit. */
typedef struct JfgMenuObjSetup {
    s16 type_id;                /* 0x00 */
    u8 size_flags;              /* 0x02 */
    u8 pad_03;                  /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgMenuObjSetup;

STATIC_ASSERT(sizeof(JfgMenuObjSetup) == 0x0A, "JfgMenuObjSetup must be 10 bytes");

/* 8-byte menu entry cleared during menuScreenInit. */
typedef struct JfgMenuInitEntry {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 state_06;               /* 0x06 */
} JfgMenuInitEntry;

STATIC_ASSERT(sizeof(JfgMenuInitEntry) == 0x08, "JfgMenuInitEntry must be 8 bytes");

/* 28-byte cell and 112-byte row allocated by menuScreenInit. */
typedef struct JfgMenuGridCell {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s16 item_id;                /* 0x10 */
    u8 reserved_12[0x0A];       /* 0x12..0x1B */
} JfgMenuGridCell;

STATIC_ASSERT(sizeof(JfgMenuGridCell) == 0x1C, "JfgMenuGridCell must be 28 bytes");

typedef struct JfgMenuGridRow {
    JfgMenuGridCell cells[JFG_MENU_INIT_CELLS_PER_ROW];
} JfgMenuGridRow;

STATIC_ASSERT(sizeof(JfgMenuGridRow) == 0x70, "JfgMenuGridRow must be 112 bytes");
STATIC_ASSERT(offsetof(JfgMenuGridRow, cells[0].item_id) == 0x10, "cell[0].item_id mismatch");
STATIC_ASSERT(offsetof(JfgMenuGridRow, cells[1].item_id) == 0x2C, "cell[1].item_id mismatch");
STATIC_ASSERT(offsetof(JfgMenuGridRow, cells[2].item_id) == 0x48, "cell[2].item_id mismatch");
STATIC_ASSERT(offsetof(JfgMenuGridRow, cells[3].item_id) == 0x64, "cell[3].item_id mismatch");

/* 6-byte target rotation table entry at 0x810626E4 (data_25 + 0x10). */
typedef struct JfgMenuShipRotEntry {
    s16 target_yaw;             /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
} JfgMenuShipRotEntry;

STATIC_ASSERT(sizeof(JfgMenuShipRotEntry) == 0x06, "JfgMenuShipRotEntry must be 6 bytes");

/* 2-byte ship anim entry at 0x81062750 (data_25 + 0x7C). */
typedef struct JfgMenuShipAnimEntry {
    s8 anim_id;                 /* 0x00 */
    s8 pad_01;                  /* 0x01 */
} JfgMenuShipAnimEntry;

STATIC_ASSERT(sizeof(JfgMenuShipAnimEntry) == 0x02, "JfgMenuShipAnimEntry must be 2 bytes");

/* 4-byte ship description text range at 0x81062768 (data_25 + 0x94). */
typedef struct JfgMenuShipTextEntry {
    s16 start_idx;              /* 0x00 */
    s16 line_count;             /* 0x02 */
} JfgMenuShipTextEntry;

STATIC_ASSERT(sizeof(JfgMenuShipTextEntry) == 0x04, "JfgMenuShipTextEntry must be 4 bytes");

/* 8-byte expanding target beacon state at gMod018_frontmenupodiumgettiltli_bss_22. */
typedef struct JfgMenuShipBeacon {
    s8 active;                  /* 0x00 */
    s8 radii[3];                /* 0x01..0x03 */
    s32 marker_addr;            /* 0x04 */
} JfgMenuShipBeacon;

STATIC_ASSERT(sizeof(JfgMenuShipBeacon) == 0x08, "JfgMenuShipBeacon must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMenuShipBeacon, marker_addr) == 0x04, "JfgMenuShipBeacon.marker_addr mismatch");

/* Zero-cast ABI and global accessors. */
static inline BytePtr *jfgMenuGlobalGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenuGlobalMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgMenuGlobalMtxS32Ptr(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline BytePtr *jfgMenuGlobalVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline void jfgMenuEmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline OpaquePtr *jfgMenuFrontendPtrs(void) {
    return (OpaquePtr *)(void *)&frontendptrs;
}

static inline s32 jfgMenuFrontendPtrWord(s32 idx) {
    const s32 *table = &frontendptrs;
    return table[idx];
}

static inline JfgMenuFrontObjSlot *jfgMenuCurrentObjects(void) {
    return (JfgMenuFrontObjSlot *)(void *)&currentobjects;
}

static inline s8 jfgMenuFrontJoyDx(s32 player_idx) {
    const s8 *dx_table = &frontJoyDx;
    return dx_table[player_idx];
}

static inline Wave6bModsMenuJfgMenuObject *jfgMenuPlayerObj(s32 idx) {
    return (Wave6bModsMenuJfgMenuObject *)(uintptr_t)(u32)objGetPlayerNo(idx);
}

static inline Wave6bModsMenuJfgMenuObject *jfgMenuShipWorldObj(void) {
    return gMainExtData_207;
}

static inline s8 jfgMenuCallStep6(JfgMenuPlayerCtrl *ctrl) {
    return frontmenupodiumgettiltlist_step_6((BytePtr)(void *)ctrl);
}

static inline void jfgMenuPrintXY(s32 x, s32 y, s32 text_val) {
    /* TODO: binary passes (&frontgfx, x, y, text_val, 4 or 0); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    fontPrintXY((s16)(intptr_t)&frontgfx, x, y, text_val);
}

static inline s32 jfgMenuTextBufWord(const char *buf) {
    return (s32)(intptr_t)buf;
}

static inline const char *jfgMenuFmtStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline const u16 *jfgMenuWeaponUnlockFlags(void) {
    return (const u16 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_9;
}

static inline u8 jfgMenuGetWeaponObjSlot(void) {
    const u8 *p = (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_7;
    return *p;
}

static inline const f32 *jfgMenuWeaponAnimSpeeds(void) {
    const u8 *base = (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_8;
    return (const f32 *)(const void *)(base + 4);
}

static inline s16 jfgMenuGetWeaponAnimTimer(void) {
    const s16 *p = (const s16 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_48;
    return *p;
}

static inline void jfgMenuSetWeaponAnimTimer(s16 val) {
    s16 *p = (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_48;
    *p = val;
}

static inline f32 jfgMenuGetWeaponAnimDir(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_46, sizeof(val));
    return val;
}

static inline void jfgMenuSetWeaponAnimDir(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_46, &val, sizeof(val));
}

static inline const s16 *jfgMenuGetDpadSpriteIds(void) {
    return (const s16 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_42;
}

static inline s16 *jfgMenuS16Ptr(s32 *sym) {
    return (s16 *)(void *)sym;
}

static inline const f32 *jfgMenuCharScaleTable(void) {
    const u8 *base = (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_11;
    return (const f32 *)(const void *)(base + 0x38);
}

static inline s32 *jfgMenuLightTarget(JfgMenuLightState *light_state) {
    return &light_state->target_10;
}

static inline OpaquePtr jfgMenuSetupObject(JfgMenuObjSetup *setup) {
    return objSetupObject((s16 *)(void *)setup, 0);
}

static inline JfgMenuInitEntry *jfgMenuInitEntries(void) {
    return (JfgMenuInitEntry *)(void *)&gMod018_frontmenupodiumgettiltli_data_13;
}

static inline OpaquePtr *jfgMenuInitObjPtrs(void) {
    return (OpaquePtr *)(void *)&gMod018_frontmenupodiumgettiltli_bss_49;
}

static inline f32 *jfgMenuInitFloatSlots(void) {
    return (f32 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_50;
}

static inline f32 jfgMenuGetBss51(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_51, sizeof(val));
    return val;
}

static inline void jfgMenuSetBss51(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_51, &val, sizeof(val));
}

static inline void jfgMenuSetBss52(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_52, &val, sizeof(val));
}

static inline u8 jfgMenuGetScreenItemId(void) {
    const u8 *p = (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_53;
    return *p;
}

static inline void jfgMenuSetScreenItemId(u8 val) {
    u8 *p = (u8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_53;
    *p = val;
}

static inline void jfgMenuSetBss56(s8 val) {
    s8 *p = (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_56;
    *p = val;
}

static inline void jfgMenuSetBss62(s16 val) {
    s16 *p = (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_62;
    *p = val;
}

static inline void jfgMenuSetBss67(s16 val) {
    s16 *p = (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_67;
    *p = val;
}

/* Ship screen helpers. */
static inline const u8 *jfgMenuShipData25Bytes(void) {
    return (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_25;
}

static inline const JfgMenuShipRotEntry *jfgMenuShipRotTable(void) {
    return (const JfgMenuShipRotEntry *)(const void *)(jfgMenuShipData25Bytes() + 0x10);
}

static inline const s8 *jfgMenuShipOrderTable(void) {
    return (const s8 *)(const void *)(jfgMenuShipData25Bytes() + 0x58);
}

static inline const s16 *jfgMenuShipZoomTable(void) {
    return (const s16 *)(const void *)(jfgMenuShipData25Bytes() + 0x64);
}

static inline const JfgMenuShipAnimEntry *jfgMenuShipAnimTable(void) {
    return (const JfgMenuShipAnimEntry *)(const void *)(jfgMenuShipData25Bytes() + 0x7C);
}

static inline const JfgMenuShipTextEntry *jfgMenuShipTextTable(void) {
    return (const JfgMenuShipTextEntry *)(const void *)(jfgMenuShipData25Bytes() + 0x94);
}

static inline const f32 *jfgMenuShipAnimSpeeds(void) {
    return (const f32 *)(const void *)(jfgMenuShipData25Bytes() + 0xC4);
}

static inline const s8 *jfgMenuShipFovTable(void) {
    return (const s8 *)(const void *)(jfgMenuShipData25Bytes() + 0xF8);
}

static inline const s8 *jfgMenuShipMarkerMap(void) {
    return (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_data_26;
}

static inline u32 jfgMenuShipQuadVtxAddr(void) {
    return (u32)(uintptr_t)&gMod018_frontmenupodiumgettiltli_data_1;
}

static inline s8 jfgMenuGetCurShipIdx(void) {
    const s8 *p = (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_5;
    return *p;
}

static inline void jfgMenuSetCurShipIdx(s8 val) {
    s8 *p = (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_5;
    *p = val;
}

static inline s8 jfgMenuGetPrevShipIdx(void) {
    const s8 *p = (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_6;
    return *p;
}

static inline void jfgMenuSetPrevShipIdx(s8 val) {
    s8 *p = (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_6;
    *p = val;
}

static inline s8 jfgMenuGetShipOrderPos(void) {
    const s8 *p = (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_8;
    return *p;
}

static inline void jfgMenuSetShipOrderPos(s8 val) {
    s8 *p = (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_8;
    *p = val;
}

static inline s8 jfgMenuGetShipBlinkTimer(void) {
    const s8 *p = (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_10;
    return *p;
}

static inline void jfgMenuSetShipBlinkTimer(s8 val) {
    s8 *p = (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_10;
    *p = val;
}

static inline s8 jfgMenuGetShipFadeIn(void) {
    const s8 *p = (const s8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_11;
    return *p;
}

static inline void jfgMenuSetShipFadeIn(s8 val) {
    s8 *p = (s8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_11;
    *p = val;
}

static inline s16 jfgMenuGetShipTargetYaw(void) {
    const s16 *p = (const s16 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_12;
    return *p;
}

static inline void jfgMenuSetShipTargetYaw(s16 val) {
    s16 *p = (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_12;
    *p = val;
}

static inline s16 jfgMenuGetShipAnimId(void) {
    const s16 *p = (const s16 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_14;
    return *p;
}

static inline void jfgMenuSetShipAnimId(s16 val) {
    s16 *p = (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_14;
    *p = val;
}

static inline s16 jfgMenuGetShipBlinkState(void) {
    const s16 *p = (const s16 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_16;
    return *p;
}

static inline void jfgMenuSetShipBlinkState(s16 val) {
    s16 *p = (s16 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_16;
    *p = val;
}

static inline f32 jfgMenuGetShipZoom(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_17, sizeof(val));
    return val;
}

static inline void jfgMenuSetShipZoom(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_17, &val, sizeof(val));
}

static inline f32 jfgMenuGetShipAnimSpeed(void) {
    f32 val = 0.0f;
    memcpy(&val, &gMod018_frontmenupodiumgettiltli_bss_18, sizeof(val));
    return val;
}

static inline void jfgMenuSetShipAnimSpeed(f32 val) {
    memcpy(&gMod018_frontmenupodiumgettiltli_bss_18, &val, sizeof(val));
}

static inline u8 jfgMenuGetShipPreviewAlpha(void) {
    const u8 *p = (const u8 *)(const void *)&gMod018_frontmenupodiumgettiltli_bss_19;
    return *p;
}

static inline void jfgMenuSetShipPreviewAlpha(u8 val) {
    u8 *p = (u8 *)(void *)&gMod018_frontmenupodiumgettiltli_bss_19;
    *p = val;
}

static inline JfgMenuShipBeacon *jfgMenuShipBeacons(void) {
    return (JfgMenuShipBeacon *)(void *)&gMod018_frontmenupodiumgettiltli_bss_22;
}

static inline s32 jfgMenuMarkerAddrWord(const JfgMenuShipMarker *marker) {
    return (s32)(intptr_t)marker;
}

static inline const JfgMenuShipMarker *jfgMenuMarkerFromWord(s32 addr) {
    return (const JfgMenuShipMarker *)(uintptr_t)(u32)addr;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B07_H */
