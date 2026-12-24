#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B01_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B01_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_state_ctx.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/menu/mod_menu_2.c
 *   - src/game/modules/menu/mod_menu_2_ext.c
 *   - src/game/modules/menu/mod_menu_2_extra.c
 * (batch wave6b_mods_menu_b01).
 */

/* World map screen, node, planet, and rendering constants. */
#define JFG_MAP_PLANET_COUNT          11
#define JFG_MAP_CHAR_SLOT_COUNT       4
#define JFG_MAP_SENTINEL_U8           0xFFU
#define JFG_MAP_SENTINEL_S16          (-1)
#define JFG_MAP_CONFIRM_DELAY_FRAMES  0x0F
#define JFG_MAP_KSEG0_WRAP_BASE       0x80000000U

#define JFG_MAP_SCREEN_W              0x140
#define JFG_MAP_SCREEN_H              0xF0
#define JFG_MAP_HALF_W                0xA0
#define JFG_MAP_HALF_H                0x78
#define JFG_MAP_HALF_H_F              120.0f
#define JFG_MAP_FOV_DEG               52.0f
#define JFG_MAP_STARFIELD_RADIUS      256.0f
#define JFG_MAP_LERP_RATE             0.125f

#define JFG_MAP_JOY_THRESHOLD         0x20
#define JFG_MAP_DEPTH_CLAMP           0x1388
#define JFG_MAP_GRID_STEP             0x32
#define JFG_MAP_GRID_X_MIN            (-0x96)
#define JFG_MAP_GRID_X_MAX            0x44C
#define JFG_MAP_GRID_Y_MIN            (-0x64)
#define JFG_MAP_GRID_Y_MAX            0x47E

#define JFG_MAP_BTN_CONFIRM           0x8000U
#define JFG_MAP_BTN_PAUSE             0x4000U

#define JFG_MAP_SFX_SELECT            0x16BU
#define JFG_MAP_SFX_CONFIRM           0x16DU
#define JFG_MAP_SFX_BLOCKED           0x16EU
#define JFG_MAP_FLAG_HIDE_PLANET1     0x5D
#define JFG_MAP_EXIT_TRANSITION       0x10
#define JFG_MAP_DOT_SPRITE_INDEX      (0x108 / 4)

/* Menu frame animation flags and constants (mod_012_frontmenuframetrackdrawingon). */
#define JFG_MENU_FRAME_FLAG_OPEN      0x01
#define JFG_MENU_FRAME_FLAG_FADED     0x02
#define JFG_MENU_FRAME_FLAG_ACTIVE    0x04

#define JFG_MENU_FRAME_MAX_WIDTH_S16  0xA0
#define JFG_MENU_FRAME_MIN_WIDTH      0x0A
#define JFG_MENU_FRAME_CLOSE_THRESH   8.0f
#define JFG_MENU_FRAME_FULL_OPEN_F    230.0f
#define JFG_MENU_FRAME_DONE_EPS       3.0f
#define JFG_MENU_FRAME_SPIN_RATE      0x320
#define JFG_MENU_FRAME_HALF_TURN      0x8000
#define JFG_MENU_FRAME_SFX_OPEN       0x171
#define JFG_MENU_FRAME_RUNLINK_RAIN   5
#define JFG_MENU_FRAME_RUNLINK_PAUSE  0x13
#define JFG_MENU_FRAME_TITLE_MODE     3
#define JFG_MENU_FRAME_MAX_VOL        0x7F

/* Full-signature prototype defined in src/game/camera/camera_spline_7_ops.c. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Display list command pair (8 bytes). */
typedef struct JfgMapGfxCmd {
    u32 word0;
    u32 word1;
} JfgMapGfxCmd;

STATIC_ASSERT(sizeof(JfgMapGfxCmd) == 8, "JfgMapGfxCmd must be 8 bytes");

/* Per-character save slot inside mainGetGame() (0x76 bytes). */
typedef struct Wave6bModsMenuJfgMapCharSave {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    u16 level_packed_04;        /* 0x04..0x05 */
    u8 reserved_06[0x5E];       /* 0x06..0x63 */
    u16 unlock_mask_64;         /* 0x64..0x65 */
    u8 reserved_66[0x0B];       /* 0x66..0x70 */
    u8 status_71;               /* 0x71 */
    u8 reserved_72[0x02];       /* 0x72..0x73 */
    u16 level_packed_74;        /* 0x74..0x75 */
} Wave6bModsMenuJfgMapCharSave;

STATIC_ASSERT(sizeof(Wave6bModsMenuJfgMapCharSave) == 0x76, "JfgMapCharSave must be 0x76 bytes");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMapCharSave, level_packed_04) == 0x04, "JfgMapCharSave.level_packed_04 offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMapCharSave, unlock_mask_64) == 0x64, "JfgMapCharSave.unlock_mask_64 offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMapCharSave, status_71) == 0x71, "JfgMapCharSave.status_71 offset mismatch");
STATIC_ASSERT(offsetof(Wave6bModsMenuJfgMapCharSave, level_packed_74) == 0x74, "JfgMapCharSave.level_packed_74 offset mismatch");

/* Savegame block returned by mainGetGame(). */
typedef struct JfgMapSaveGame {
    u8 reserved_00[0x15C];                          /* 0x000..0x15B */
    Wave6bModsMenuJfgMapCharSave chars[JFG_MAP_CHAR_SLOT_COUNT];  /* 0x15C..0x333 */
} JfgMapSaveGame;

STATIC_ASSERT(offsetof(JfgMapSaveGame, chars) == 0x15C, "JfgMapSaveGame.chars offset mismatch");

/* 12-byte world map node descriptor at gMod009_frontcleanupmap_data_15. */
typedef struct JfgMapNode {
    u8 node_type;               /* 0x00 (0 = planet, 1 = object, 0xFF = end) */
    u8 target_idx;              /* 0x01 */
    u8 world_id;                /* 0x02 */
    u8 unlocked;                /* 0x03 */
    f32 focus_x_off;            /* 0x04 */
    s16 depth_z;                /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
} JfgMapNode;

STATIC_ASSERT(sizeof(JfgMapNode) == 0x0C, "JfgMapNode must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMapNode, focus_x_off) == 0x04, "JfgMapNode.focus_x_off offset mismatch");
STATIC_ASSERT(offsetof(JfgMapNode, depth_z) == 0x08, "JfgMapNode.depth_z offset mismatch");

/* 8-byte world-to-level lookup entry at gMod009_frontcleanupmap_data_16. */
typedef struct JfgMapLevelEntry {
    s16 world_id;               /* 0x00 (-1 = end) */
    s16 level_ids[3];           /* 0x02..0x07 */
} JfgMapLevelEntry;

STATIC_ASSERT(sizeof(JfgMapLevelEntry) == 8, "JfgMapLevelEntry must be 8 bytes");

/* 20-byte connection edge between map nodes at gMod009_frontcleanupmap_data_17. */
typedef struct JfgMapEdge {
    u8 from_node;               /* 0x00 (0xFF = end) */
    u8 to_node;                 /* 0x01 */
    u8 dir_fwd;                 /* 0x02 */
    u8 dir_rev;                 /* 0x03 */
    s16 x0;                     /* 0x04 */
    s16 y0;                     /* 0x06 */
    s16 x1;                     /* 0x08 */
    s16 y1;                     /* 0x0A */
    s16 x2;                     /* 0x0C (-1 = unused) */
    s16 y2;                     /* 0x0E */
    s16 x3;                     /* 0x10 (-1 = unused) */
    s16 y3;                     /* 0x12 */
} JfgMapEdge;

STATIC_ASSERT(sizeof(JfgMapEdge) == 0x14, "JfgMapEdge must be 20 bytes");
STATIC_ASSERT(offsetof(JfgMapEdge, x0) == 0x04, "JfgMapEdge.x0 offset mismatch");
STATIC_ASSERT(offsetof(JfgMapEdge, x2) == 0x0C, "JfgMapEdge.x2 offset mismatch");
STATIC_ASSERT(offsetof(JfgMapEdge, x3) == 0x10, "JfgMapEdge.x3 offset mismatch");

/* Planet orbit definition referenced by JfgMapPlanet.orbit_def. */
typedef struct JfgMapOrbitDef {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    s8 parent_idx;              /* 0x18 (-1 = static/root) */
    u8 reserved_19[0x03];       /* 0x19..0x1B */
    f32 z_scale;                /* 0x1C */
    s16 base_rpy_x;             /* 0x20 */
    u8 reserved_22[0x04];       /* 0x22..0x25 */
    s16 orbit_speed;            /* 0x26 */
    s16 orbit_radius;           /* 0x28 */
    s16 rot_y_speed;            /* 0x2A */
    s16 rot_z_speed;            /* 0x2C */
} JfgMapOrbitDef;

STATIC_ASSERT(offsetof(JfgMapOrbitDef, parent_idx) == 0x18, "JfgMapOrbitDef.parent_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMapOrbitDef, z_scale) == 0x1C, "JfgMapOrbitDef.z_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMapOrbitDef, base_rpy_x) == 0x20, "JfgMapOrbitDef.base_rpy_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMapOrbitDef, orbit_speed) == 0x26, "JfgMapOrbitDef.orbit_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMapOrbitDef, orbit_radius) == 0x28, "JfgMapOrbitDef.orbit_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgMapOrbitDef, rot_y_speed) == 0x2A, "JfgMapOrbitDef.rot_y_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMapOrbitDef, rot_z_speed) == 0x2C, "JfgMapOrbitDef.rot_z_speed offset mismatch");

/* 1248-byte (0x4E0) planet entry in gMod009_frontcleanupmap_bss_1[11]. */
typedef struct JfgMapPlanet {
    u8 body_00[0x4C8];          /* 0x000..0x4C7 */
    JfgMapOrbitDef *orbit_def;  /* 0x4C8 */
    s16 pos_x;                  /* 0x4CC */
    s16 pos_y;                  /* 0x4CE */
    s16 pos_z;                  /* 0x4D0 */
    u8 reserved_4D2[0x02];      /* 0x4D2..0x4D3 */
    s16 orbit_angle;            /* 0x4D4 */
    s16 rot_y;                  /* 0x4D6 */
    s16 rot_z;                  /* 0x4D8 */
    u8 unlocked;                /* 0x4DA */
    u8 reserved_4DB[0x05];      /* 0x4DB..0x4DF */
} JfgMapPlanet;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMapPlanet) == 0x4E0, "JfgMapPlanet must be 1248 bytes");
STATIC_ASSERT(offsetof(JfgMapPlanet, orbit_def) == 0x4C8, "JfgMapPlanet.orbit_def offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, pos_x) == 0x4CC, "JfgMapPlanet.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, pos_y) == 0x4CE, "JfgMapPlanet.pos_y offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, pos_z) == 0x4D0, "JfgMapPlanet.pos_z offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, orbit_angle) == 0x4D4, "JfgMapPlanet.orbit_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, rot_y) == 0x4D6, "JfgMapPlanet.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, rot_z) == 0x4D8, "JfgMapPlanet.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgMapPlanet, unlocked) == 0x4DA, "JfgMapPlanet.unlocked offset mismatch");
#endif

/* 4-byte star/dot screen coordinate entry at gMod009_frontcleanupmap_data_12. */
typedef struct JfgMapDotCoord {
    s16 x;                      /* 0x00 (-1 = end) */
    s16 y;                      /* 0x02 */
} JfgMapDotCoord;

STATIC_ASSERT(sizeof(JfgMapDotCoord) == 4, "JfgMapDotCoord must be 4 bytes");

/* 2-byte vertex offset pair in gMod009_frontcleanupmap_data_2. */
typedef struct JfgMapMarkerOffset {
    s8 dx;
    s8 dy_scale;
} JfgMapMarkerOffset;

STATIC_ASSERT(sizeof(JfgMapMarkerOffset) == 2, "JfgMapMarkerOffset must be 2 bytes");

/* 10-byte vertex emitted into frontvtx for map node diamond markers. */
typedef struct JfgMapMarkerVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgMapMarkerVtx;

STATIC_ASSERT(sizeof(JfgMapMarkerVtx) == 0x0A, "JfgMapMarkerVtx must be 10 bytes");

/* 32-byte frontend object slot in currentobjects[]. */
typedef struct JfgMapFrontObjectSlot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 def_idx;                /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    f32 extra;                  /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
} JfgMapFrontObjectSlot;

STATIC_ASSERT(sizeof(JfgMapFrontObjectSlot) == 0x20, "JfgMapFrontObjectSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMapFrontObjectSlot, pos) == 0x0C, "JfgMapFrontObjectSlot.pos offset mismatch");

/* Sprite descriptor passed on stack to camDo2DSprite. */
typedef struct JfgMapSpriteObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} JfgMapSpriteObj;

STATIC_ASSERT(offsetof(JfgMapSpriteObj, scale) == 0x08, "JfgMapSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMapSpriteObj, pos) == 0x0C, "JfgMapSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMapSpriteObj, sprite_param) == 0x28, "JfgMapSpriteObj.sprite_param offset mismatch");

/* Track texture slot and header slice returned by trackGetTrack(). */
typedef struct JfgMenuTrackTexSlot {
    OpaquePtr tex_ptr;          /* 0x00 */
    u32 flags_04;               /* 0x04 */
} JfgMenuTrackTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMenuTrackTexSlot) == 8, "JfgMenuTrackTexSlot must be 8 bytes");
#endif

typedef struct JfgMenuTrackHeader {
    JfgMenuTrackTexSlot *textures;  /* 0x00 */
    u8 reserved_04[0x14];           /* 0x04..0x17 */
    s16 tex_count;                  /* 0x18 */
} JfgMenuTrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuTrackHeader, tex_count) == 0x18, "JfgMenuTrackHeader.tex_count offset mismatch");
#endif

/* 8-byte suspended track texture backup record allocated in frontmenuframetrackdrawingon_step_1. */
typedef struct JfgSuspendedTrackTex {
    s32 tex_num;                /* 0x00 */
    OpaquePtr tex_addr;         /* 0x04 */
} JfgSuspendedTrackTex;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSuspendedTrackTex) == 8, "JfgSuspendedTrackTex must be 8 bytes");
#endif

/* Zero-cast global, state, and ABI helpers. */
static inline s16 *jfgMapWorldIconListPtr(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_data_9;
    return raw;
}

static inline JfgMapSaveGame *jfgMapGetSaveGame(void) {
    OpaquePtr raw = mainGetGame();
    return raw;
}

static inline JfgMapNode *jfgMapNodes(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_data_15;
    return raw;
}

static inline const JfgMapLevelEntry *jfgMapLevelTable(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_data_16;
    return raw;
}

static inline const JfgMapEdge *jfgMapEdges(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_data_17;
    return raw;
}

static inline JfgMapPlanet *jfgMapPlanets(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_bss_1;
    return raw;
}

static inline const JfgMapDotCoord *jfgMapDotCoords(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_data_12;
    return raw;
}

static inline const JfgMapMarkerOffset *jfgMapMarkerOffsets(void) {
    OpaquePtr raw = &gMod009_frontcleanupmap_data_2;
    return raw;
}

static inline JfgMapFrontObjectSlot *jfgMapCurrentObjects(void) {
    OpaquePtr raw = &currentobjects;
    return raw;
}

static inline s32 jfgMapGetFrontendAsset(s32 index) {
    const s32 *ptrs = (const s32 *)(const void *)&frontendptrs;
    return ptrs[index];
}

static inline s8 jfgMapJoyDx(s32 port) {
    const s8 *dx_arr = &frontJoyDx;
    return dx_arr[port];
}

static inline s8 jfgMapJoyDy(s32 port) {
    const s8 *dy_arr = &frontJoyDy;
    return dy_arr[port];
}

static inline BytePtr *jfgMapGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMapMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgMapMtxCursorS32(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline BytePtr *jfgMapVtxCursor(void) {
    return (BytePtr *)(void *)&frontvtx;
}

static inline s32 jfgMapAddrWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgMapAddrWordU32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgMapEmitGfxCmd(u32 word0, u32 word1) {
    JfgMapGfxCmd *cmd = (JfgMapGfxCmd *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgMapGfxCmd);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline JfgMapMarkerVtx *jfgMapAllocMarkerVtx(void) {
    JfgMapMarkerVtx *vtx = (JfgMapMarkerVtx *)(uintptr_t)frontvtx;
    frontvtx += (u32)sizeof(JfgMapMarkerVtx);
    return vtx;
}

static inline void jfgMapFontPrintXY(BytePtr *dl_cursor, s32 x, s32 y, const u8 *text) {
    /* TODO: game_api.h mistypes fontPrintXY as (s16, s32, s32, s32) instead of (BytePtr *, s32, s32, const u8 *, s32). */
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)text);
}

static inline const u8 *jfgMapGetWorldName(u8 world_id) {
    return (const u8 *)(intptr_t)frontGetWorldName((s32)world_id);
}

static inline s32 jfgMapSprintf(u8 *dst, const void *fmt, ...) {
    va_list ap;
    s32 written;
    va_start(ap, fmt);
    written = vsprintf((char *)dst, (const char *)fmt, ap);
    va_end(ap);
    return written;
}

static inline void jfgMapStateSetHandoff(
    JfgFrontMapState *st,
    JfgMapSaveGame *game,
    f32 prev_cam_x,
    f32 prev_cam_y
) {
    st->stk_E8 = (BytePtr)(void *)game;
    st->stk_178 = prev_cam_x;
    st->stk_174 = prev_cam_y;
}

static inline JfgMapSaveGame *jfgMapStateGetGame(const JfgFrontMapState *st) {
    return (JfgMapSaveGame *)(void *)st->stk_E8;
}

static inline f32 jfgMapStateGetPrevCamX(const JfgFrontMapState *st) {
    return st->stk_178;
}

static inline f32 jfgMapStateGetPrevCamY(const JfgFrontMapState *st) {
    return st->stk_174;
}

static inline JfgMenuTrackHeader *jfgMenuGetTrack(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline JfgSuspendedTrackTex *jfgMenuGetBackupArray(void) {
    return gMod012_frontmenuframetrackdrawi_bss_22;
}

static inline s16 *jfgMenuExcludedModels(void) {
    OpaquePtr raw = &gMod012_frontmenuframetrackdrawi_data_14;
    return raw;
}

static inline s32 jfgMenuOpaqueAsS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B01_H */
