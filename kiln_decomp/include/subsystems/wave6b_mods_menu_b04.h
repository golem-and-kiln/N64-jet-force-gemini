#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B04_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B04_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI helpers for
 * src/game/modules/menu/mod_menu_3_helpers.c and
 * src/game/modules/menu/mod_menu_3_ops.c (batch wave6b_mods_menu_b04).
 */

/* Fast3D / RDP display-list opcodes and pre-encoded commands. */
#define JFG_HUD_DL_OP_MTX              0x01000040U
#define JFG_HUD_DL_OP_VTX              0x04000000U
#define JFG_HUD_DL_VTX_TARGET_RETICLE  0x04000080U
#define JFG_HUD_DL_VTX_ARROW_IND       0x04000026U
#define JFG_HUD_DL_VTX_BEAR_BAR        0x040000F8U
#define JFG_HUD_DL_TRI_ARROW_IND       0x05000010U
#define JFG_HUD_DL_TRI2_RETICLE        0x05300040U
#define JFG_HUD_DL_TRI2_BEAR_BG        0x05310040U
#define JFG_HUD_DL_TRI2_BEAR_BAR_A     0x059100A0U
#define JFG_HUD_DL_TRI2_BEAR_BAR_B     0x05B100C0U
#define JFG_HUD_DL_OP_RDPPIPESYNC      0xE7000000U
#define JFG_HUD_DL_OP_SETPRIMCOLOR     0xFA000000U
#define JFG_HUD_DL_OP_SETENVCOLOR      0xFB000000U
#define JFG_HUD_KSEG0_TO_SEG0_OFFSET   0x80000000U

/* Screen dimensions and HUD geometry/timing constants. */
#define JFG_HUD_SCREEN_WIDTH           320
#define JFG_HUD_SCREEN_HEIGHT          240
#define JFG_HUD_TARGET_COLOR_LOCK_BIT  0x20U
#define JFG_HUD_TARGET_ALPHA_LOCK_ADD  0x10U
#define JFG_HUD_TARGET_MIRROR_COLOR    0x40U
#define JFG_HUD_TARGET_FLAG_REQ_LOCK   0x02U
#define JFG_HUD_TARGET_FLAG_HIDE_LOCK  0x01U
#define JFG_HUD_TARGET_FLAG_ALT_ALPHA  0x04U
#define JFG_HUD_TARGET_ROT_Z_STEP      0x2000

#define JFG_HUD_LOCK_BOX_BASE_SCALE    0x21
#define JFG_HUD_LOCK_BOX_SEG_COUNT     16
#define JFG_HUD_LOCK_BOX_LINE_COLOR    0x10U
#define JFG_HUD_VIEW_OBJ_SLOT          12
#define JFG_HUD_BEAR_FUEL_MAX          3600
#define JFG_HUD_FRONT_TEXT_BEAR_IDX    (0x724 / 4)
#define JFG_HUD_SND_WEAPON_CYCLE       0x8B
#define JFG_HUD_WHEEL_STEP_PX          27.0f
#define JFG_HUD_WHEEL_DAMP             0.875f
#define JFG_HUD_WHEEL_MIN_Y            (-30.0f)
#define JFG_HUD_WHEEL_MAX_Y            46.0f
#define JFG_HUD_WHEEL_SLIDE_SPEED      4
#define JFG_HUD_WHEEL_HOLD_FRAMES      0xF0

/* Weapon IDs handled by frontDrawTarget charge/distance overlays. */
typedef enum JfgTargetWeaponId {
    JFG_HUD_WEAPON_1  = 1,
    JFG_HUD_WEAPON_3  = 3,
    JFG_HUD_WEAPON_4  = 4,
    JFG_HUD_WEAPON_5  = 5,
    JFG_HUD_WEAPON_6  = 6,
    JFG_HUD_WEAPON_7  = 7,
    JFG_HUD_WEAPON_11 = 11
} JfgTargetWeaponId;

/* Line-mirroring modes encoded in upper 5 bits of JfgHudLine.flags. */
typedef enum JfgTargetSymmetryMode {
    JFG_TARGET_SYM_NONE        = 0,
    JFG_TARGET_SYM_MIRROR_X    = 1,
    JFG_TARGET_SYM_MIRROR_Y    = 2,
    JFG_TARGET_SYM_QUAD_ROTATE = 3,
    JFG_TARGET_SYM_MIRROR_XY   = 4,
    JFG_TARGET_SYM_SCREEN_X    = 5,
    JFG_TARGET_SYM_SCREEN_Y    = 6
} JfgTargetSymmetryMode;

/* 3D reticle model draw modes in JfgTargetWeaponConfig.model_mode. */
typedef enum JfgTargetModelMode {
    JFG_TARGET_MODEL_NONE     = 0,
    JFG_TARGET_MODEL_NORMAL   = 1,
    JFG_TARGET_MODEL_ROTATE_Z = 2
} JfgTargetModelMode;

/* Player weapon/camera modes checked in frontSingleInstruments. */
typedef enum JfgHudPlayerMode {
    JFG_HUD_PLAYER_MODE_AIM_5  = 5,
    JFG_HUD_PLAYER_MODE_AIM_11 = 11
} JfgHudPlayerMode;

/* 8-byte Fast3D display-list command. */
typedef struct JfgHudGfxCmd {
    u32 word0;
    u32 word1;
} JfgHudGfxCmd;

STATIC_ASSERT(sizeof(JfgHudGfxCmd) == 8, "JfgHudGfxCmd must be 8 bytes");

/* 10-byte 2D vertex emitted into frontvtx by frontdisplayregion_step_2. */
typedef struct JfgHudVtx10 {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgHudVtx10;

STATIC_ASSERT(sizeof(JfgHudVtx10) == 10, "JfgHudVtx10 must be 10 bytes");

/* 10-byte 2D HUD/reticle line entry. */
typedef struct JfgHudLine {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u8 flags;
    u8 color;
} JfgHudLine;

STATIC_ASSERT(sizeof(JfgHudLine) == 10, "JfgHudLine must be 10 bytes");

/* 4-byte lock-on box line segment (signed byte offsets from projected center). */
typedef struct JfgHudLockBoxSeg {
    s8 x0;
    s8 y0;
    s8 x1;
    s8 y1;
} JfgHudLockBoxSeg;

STATIC_ASSERT(sizeof(JfgHudLockBoxSeg) == 4, "JfgHudLockBoxSeg must be 4 bytes");

/* 2-byte reticle vertex XY offset pair. */
typedef struct JfgHudOffsetPair {
    s8 dx;
    s8 dy;
} JfgHudOffsetPair;

STATIC_ASSERT(sizeof(JfgHudOffsetPair) == 2, "JfgHudOffsetPair must be 2 bytes");

/* 16-byte per-weapon reticle configuration entry in gMod013_frontinittarget_data_9. */
typedef struct JfgTargetWeaponConfig {
    s32 lines_word;         /* 0x00: 32-bit N64 pointer to JfgHudLine[] */
    u16 line_count;         /* 0x04 */
    u16 model_mode;         /* 0x06 */
    u32 prim_color_normal;  /* 0x08 */
    u32 prim_color_locked;  /* 0x0C */
} JfgTargetWeaponConfig;

STATIC_ASSERT(sizeof(JfgTargetWeaponConfig) == 16, "JfgTargetWeaponConfig must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTargetWeaponConfig, line_count) == 0x04, "JfgTargetWeaponConfig.line_count offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetWeaponConfig, model_mode) == 0x06, "JfgTargetWeaponConfig.model_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetWeaponConfig, prim_color_normal) == 0x08, "JfgTargetWeaponConfig.prim_color_normal offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetWeaponConfig, prim_color_locked) == 0x0C, "JfgTargetWeaponConfig.prim_color_locked offset mismatch");

/* 32-byte frontend object slot inside currentobjects[]. */
typedef struct JfgHudObjSlot {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 def_idx;            /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    f32 extra;              /* 0x18 */
    u32 reserved_1C;        /* 0x1C */
} JfgHudObjSlot;

STATIC_ASSERT(sizeof(JfgHudObjSlot) == 0x20, "JfgHudObjSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgHudObjSlot, rot_z) == 0x04, "JfgHudObjSlot.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHudObjSlot, pos) == 0x0C, "JfgHudObjSlot.pos offset mismatch");

/* Object mesh header slice read for bounding offsets and health anim parameter. */
typedef struct JfgHudObjMesh {
    s16 box_min_x;          /* 0x00 */
    s16 box_min_y;          /* 0x02 */
    s16 box_min_z;          /* 0x04 */
    s16 anim_param;         /* 0x06 */
} JfgHudObjMesh;

STATIC_ASSERT(offsetof(JfgHudObjMesh, box_min_z) == 0x04, "JfgHudObjMesh.box_min_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHudObjMesh, anim_param) == 0x06, "JfgHudObjMesh.anim_param offset mismatch");

/* Target / sidekick HUD display region state block (target_obj->state). */
typedef struct JfgHudTargetState {
    u8 reserved_00[0x1C];   /* 0x00..0x1B */
    s16 ammo_counter;       /* 0x1C */
    u8 reserved_1E[0x2A];   /* 0x1E..0x47 */
    f32 reticle_x;          /* 0x48 */
    f32 reticle_y;          /* 0x4C */
    OpaquePtr lock_target;  /* 0x50 */
    s32 lock_active;        /* 0x54 */
    u8 reserved_58[0x04];   /* 0x58..0x5B */
    u8 lock_timer;          /* 0x5C */
    s8 flash_timer;         /* 0x5D */
    s16 anim_timer;         /* 0x5E */
    u8 reserved_60[0x34];   /* 0x60..0x93 */
    u32 flags_94;           /* 0x94 */
} JfgHudTargetState;

STATIC_ASSERT(offsetof(JfgHudTargetState, ammo_counter) == 0x1C, "JfgHudTargetState.ammo_counter offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, reticle_x) == 0x48, "JfgHudTargetState.reticle_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, reticle_y) == 0x4C, "JfgHudTargetState.reticle_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, lock_target) == 0x50, "JfgHudTargetState.lock_target offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHudTargetState, lock_active) == 0x54, "JfgHudTargetState.lock_active offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, lock_timer) == 0x5C, "JfgHudTargetState.lock_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, flash_timer) == 0x5D, "JfgHudTargetState.flash_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, anim_timer) == 0x5E, "JfgHudTargetState.anim_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHudTargetState, flags_94) == 0x94, "JfgHudTargetState.flags_94 offset mismatch");
#endif

/* Player controller state slice accessed by HUD and target functions. */
typedef struct JfgHudPlayerState {
    s8 player_id;           /* 0x00 */
    s8 char_slot;           /* 0x01 */
    u8 reserved_02[0xFA];   /* 0x02..0xFB */
    s32 aim_override_fc;    /* 0xFC */
    u8 reserved_100[0x0D];  /* 0x100..0x10C */
    u8 sidekick_mode_10d;   /* 0x10D */
    u8 reserved_10E[0xBC];  /* 0x10E..0x1C9 */
    s16 aim_yaw_1ca;        /* 0x1CA */
    u8 reserved_1CC[0x04];  /* 0x1CC..0x1CF */
    s16 range_1d0;          /* 0x1D0 */
    u8 reserved_1D2[0x1A];  /* 0x1D2..0x1EB */
    f32 zoom_factor;        /* 0x1EC */
    u8 reserved_1F0[0x09];  /* 0x1F0..0x1F8 */
    u8 fade_block_1F9;            /* 0x1F9 */
    u8 reserved_1FA[0x312]; /* 0x1FA..0x50B */
    OpaquePtr cam_target_obj; /* 0x50C */
    u8 reserved_510[0x2E];  /* 0x510..0x53D */
    s16 charge_53e;         /* 0x53E */
    u8 flags_540;           /* 0x540 */
    u8 aim_flash_541;       /* 0x541 */
    u8 reserved_542[0x26];  /* 0x542..0x567 */
    u8 weapon_mode_568;     /* 0x568 */
    u8 reserved_569[0x23];  /* 0x569..0x58B */
    s16 fuel_58c;           /* 0x58C */
    u8 reserved_58E[0x04];  /* 0x58E..0x591 */
    s16 bear_bar_timer_592; /* 0x592 */
} JfgHudPlayerState;

STATIC_ASSERT(offsetof(JfgHudPlayerState, aim_override_fc) == 0xFC, "JfgHudPlayerState.aim_override_fc offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, sidekick_mode_10d) == 0x10D, "JfgHudPlayerState.sidekick_mode_10d offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, aim_yaw_1ca) == 0x1CA, "JfgHudPlayerState.aim_yaw_1ca offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, range_1d0) == 0x1D0, "JfgHudPlayerState.range_1d0 offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, zoom_factor) == 0x1EC, "JfgHudPlayerState.zoom_factor offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, fade_block_1F9) == 0x1F9, "JfgHudPlayerState.fade_block_1F9 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHudPlayerState, cam_target_obj) == 0x50C, "JfgHudPlayerState.cam_target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, charge_53e) == 0x53E, "JfgHudPlayerState.charge_53e offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, flags_540) == 0x540, "JfgHudPlayerState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, aim_flash_541) == 0x541, "JfgHudPlayerState.aim_flash_541 offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, weapon_mode_568) == 0x568, "JfgHudPlayerState.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, fuel_58c) == 0x58C, "JfgHudPlayerState.fuel_58c offset mismatch");
STATIC_ASSERT(offsetof(JfgHudPlayerState, bear_bar_timer_592) == 0x592, "JfgHudPlayerState.bear_bar_timer_592 offset mismatch");
#endif

/* Actor / player / target object header matching JfgObject. */
typedef struct JfgHudActorObj {
    Vec3s rot;              /* 0x00..0x05 */
    s16 flags_06;           /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x34];   /* 0x18..0x4B */
    JfgHudObjMesh *mesh;    /* 0x4C */
    u8 reserved_50[0x18];   /* 0x50..0x67 */
    OpaquePtr state;        /* 0x68 */
} JfgHudActorObj;

STATIC_ASSERT(offsetof(JfgHudActorObj, scale) == 0x08, "JfgHudActorObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgHudActorObj, pos) == 0x0C, "JfgHudActorObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHudActorObj, mesh) == 0x4C, "JfgHudActorObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgHudActorObj, state) == 0x68, "JfgHudActorObj.state offset mismatch");
#endif

/* Game character state returned by mainGetGameCharacter. */
typedef struct JfgHudCharState {
    u8 reserved_00[0x02];   /* 0x00..0x01 */
    s16 max_health;         /* 0x02 */
    u8 reserved_04[0x6C];   /* 0x04..0x6F */
    u8 active_weapon;       /* 0x70 */
} JfgHudCharState;

STATIC_ASSERT(offsetof(JfgHudCharState, max_health) == 0x02, "JfgHudCharState.max_health offset mismatch");
STATIC_ASSERT(offsetof(JfgHudCharState, active_weapon) == 0x70, "JfgHudCharState.active_weapon offset mismatch");

/* Real 4-argument pointListRPY implementation from camera_spline_7_ops.c (omitted in game_api.h). */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Zero-cast ABI and display-list helpers (keeps .c files free of pointer casts). */
static inline BytePtr *jfgHudGlobalGfxCursor(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgHudGlobalMtxCursor(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline OpaquePtr jfgHudEmitGfxCmd(u32 word0, u32 word1) {
    JfgHudGfxCmd *cmd = (JfgHudGfxCmd *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgHudGfxCmd);
    cmd->word0 = word0;
    cmd->word1 = word1;
    return cmd;
}

static inline u32 jfgHudAddrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgHudAddrS32(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgHudWordAsOpaque(u32 word) {
    return (OpaquePtr)(uintptr_t)word;
}

static inline OpaquePtr jfgHudS32AsOpaque(s32 word) {
    return (OpaquePtr)(uintptr_t)(u32)word;
}

static inline u32 jfgHudSeg0FromWord(u32 kseg0_word) {
    return kseg0_word + JFG_HUD_KSEG0_TO_SEG0_OFFSET;
}

static inline JfgHudVtx10 *jfgHudAllocVtx10(s32 count) {
    JfgHudVtx10 *vtx = (JfgHudVtx10 *)(uintptr_t)frontvtx;
    frontvtx += (u32)(count * (s32)sizeof(JfgHudVtx10));
    return vtx;
}

static inline JfgHudObjSlot *jfgHudCurrentObjects(void) {
    return (JfgHudObjSlot *)(void *)&currentobjects;
}

static inline JfgHudActorObj **jfgHudGetPlayerList(s32 *out_count) {
    return (JfgHudActorObj **)(intptr_t)objGetPlayerlist(out_count);
}

static inline void jfgHudViGetCurrentSize(u32 *out_w, u32 *out_h) {
    viGetCurrentSize((s32 *)(void *)out_w, (s32 *)(void *)out_h);
}

static inline void jfgHudCamPushModelMtx(s16 *mtx_rot, f32 scale, f32 extra) {
    camPushModelMtx(
        (BytePtr *)(void *)&frontgfx,
        (s32 *)(void *)&frontmtx,
        (s32)(intptr_t)mtx_rot,
        scale,
        extra
    );
}

static inline void jfgHudFontPrintXY(BytePtr *dl_cursor, s32 x, s32 y, s32 text_id) {
    /* TODO: binary passes (&frontgfx, x, y, text_id, 0); game_api.h types fontPrintXY(s16, s32, s32, s32). */
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, text_id);
}

static inline void jfgHudSndStop(s32 handle) {
    /* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
    (void)handle;
    amSndStop();
}

static inline s16 *jfgHudBearBarTimerPtr(void) {
    return (s16 *)(void *)&gMod014_frontdisplayregion_bss_2;
}

static inline s16 *jfgHudFadeAlphaPtr(void) {
    return (s16 *)(void *)&gMod014_frontdisplayregion_bss_4;
}

static inline JfgTargetWeaponConfig *jfgHudTargetWeaponConfigs(void) {
    return (JfgTargetWeaponConfig *)(void *)&gMod013_frontinittarget_data_9;
}

static inline JfgHudLine *jfgHudTargetWeaponLines(const JfgTargetWeaponConfig *cfg) {
    return (JfgHudLine *)(uintptr_t)(u32)cfg->lines_word;
}

static inline JfgHudLine *jfgHudTargetChargeLinesWpn3(void) {
    return (JfgHudLine *)(void *)&gMod013_frontinittarget_data_3;
}

static inline JfgHudLine *jfgHudTargetChargeLinesWpn6(void) {
    return (JfgHudLine *)(void *)&gMod013_frontinittarget_data_5;
}

static inline JfgHudLine *jfgHudTargetChargeLinesWpn4(void) {
    return (JfgHudLine *)(void *)&gMod013_frontinittarget_data_7;
}

static inline BytePtr jfgHudTargetLockedStrLine1(void) {
    return (BytePtr)(void *)&gMod013_frontinittarget_data_10;
}

static inline BytePtr jfgHudTargetLockedStrLine2(void) {
    return (BytePtr)(void *)&gMod013_frontinittarget_data_11;
}

static inline s16 *jfgHudFrontEndListLoad(void) {
    return (s16 *)(void *)&gMod014_frontdisplayregion_data_16;
}

static inline s16 *jfgHudFrontEndListSetup(void) {
    return (s16 *)(void *)&gMod014_frontdisplayregion_data_17;
}

static inline JfgHudLine *jfgHudViewFrameLines(void) {
    return (JfgHudLine *)(void *)&gMod014_frontdisplayregion_data_24;
}

static inline JfgHudLine *jfgHudReticleCornerLines(void) {
    return (JfgHudLine *)(void *)&gMod014_frontdisplayregion_data_25;
}

static inline JfgHudLine *jfgHudReticleWingLines(void) {
    return (JfgHudLine *)(void *)&gMod014_frontdisplayregion_data_26;
}

static inline JfgHudLine *jfgHudViewCornerLines(void) {
    return (JfgHudLine *)(void *)&gMod014_frontdisplayregion_data_27;
}

static inline const JfgHudOffsetPair *jfgHudReticleOffsets(void) {
    return (const JfgHudOffsetPair *)(const void *)&gMod014_frontdisplayregion_data_29;
}

static inline const JfgHudLockBoxSeg *jfgHudLockBoxSegs(void) {
    return (const JfgHudLockBoxSeg *)(const void *)&gMod014_frontdisplayregion_data_30;
}

static inline BytePtr jfgHudCompassLabelLeft(void) {
    return (BytePtr)(void *)&gMod014_frontdisplayregion_data_37;
}

static inline BytePtr jfgHudCompassLabelCenter(void) {
    return (BytePtr)(void *)&gMod014_frontdisplayregion_data_38;
}

static inline BytePtr jfgHudCompassLabelRight(void) {
    return (BytePtr)(void *)&gMod014_frontdisplayregion_data_39;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B04_H */
