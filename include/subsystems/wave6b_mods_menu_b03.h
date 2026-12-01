#ifndef SUBSYSTEMS_WAVE6B_MODS_MENU_B03_H
#define SUBSYSTEMS_WAVE6B_MODS_MENU_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/menu/mod_menu_3.c and
 * src/game/modules/menu/mod_menu_3_ext.c (batch wave6b_mods_menu_b03).
 */

/* Screen and menu frame geometry constants. */
#define JFG_MENU3_SCREEN_W               0x140
#define JFG_MENU3_SCREEN_H               0xF0
#define JFG_MENU3_FRAME_PERSP_FOV        45.0f
#define JFG_MENU3_FRAME_VISIBLE_FLAG     4
#define JFG_MENU3_FRAME_HALF_ROT         0x8000U
#define JFG_MENU3_FRAME_MAX_ALPHA_W      0x97
#define JFG_MENU3_FRAME_ALPHA_DENOM      150
#define JFG_MENU3_FRAME_VTX_COUNT        20
#define JFG_MENU3_FRAME_HINGE_OFFSET     0x58
#define JFG_MENU3_FRAME_HINGE_HALF       0x2C
#define JFG_MENU3_FRAME_TEX_SCALE_NUM    16.0f
#define JFG_MENU3_FRAME_TEX_SCALE_MUL    1024.0f
#define JFG_MENU3_PAL_VIDEO_MODE_BIT     1
#define JFG_MENU3_LEVEL_TYPE_1           1U
#define JFG_MENU3_LEVEL_TYPE_2           2U
#define JFG_MENU3_CAM_MODE_SPLIT         1
#define JFG_MENU3_MOD_LIST_END           0xFFU

/* Target reticle and aim raycast constants. */
#define JFG_MENU3_TARGET_RAY_FILTER      0x2000
#define JFG_MENU3_TARGET_HIT_OBJ_TYPE    0x74
#define JFG_MENU3_TARGET_LOCK_BIT        1U
#define JFG_MENU3_TARGET_LOCK_FLASH_VAL  0xA0U
#define JFG_MENU3_TARGET_FLASH_LOW_MASK  0x0FU
#define JFG_MENU3_TARGET_PULSE_SCALE     3.0f
#define JFG_MENU3_TARGET_TEX_SLOT        5
#define JFG_MENU3_WEAPON_RAY_MULT        6
#define JFG_MENU3_WEAPON_HOMING          1U
#define JFG_MENU3_WEAPON_ALT_9           9U
#define JFG_MENU3_ALPHA_OPAQUE           0xFF
#define JFG_MENU3_ALPHA_FADED            0xA0

/* Weapon icon bar (bear bar / display region) constants. */
#define JFG_MENU3_ICON_SLOT_BASE         10
#define JFG_MENU3_ICON_SLOT_COUNT        16
#define JFG_MENU3_ICON_WRAP_LIMIT        15
#define JFG_MENU3_ICON_STEP_Y            27.0f
#define JFG_MENU3_ICON_STEP_Y_INT        27
#define JFG_MENU3_ICON_MIN_Y             (-46.0f)
#define JFG_MENU3_ICON_MAX_Y             62.0f
#define JFG_MENU3_BAR_TOP_Y              46.0f
#define JFG_MENU3_BAR_X                  (-121.0f)
#define JFG_MENU3_BAR_Y_OFFSET           2.0f
#define JFG_MENU3_BAR_ROW_BASE_OFF       (-30.0f)
#define JFG_MENU3_BAR_ICON_Y_OFF         12.0f
#define JFG_MENU3_BAR_SELECTED_SCALE     1.0f
#define JFG_MENU3_BAR_UNSELECTED_SCALE   0.75f
#define JFG_MENU3_SCISSOR_CENTER_X       160.0f
#define JFG_MENU3_SCISSOR_CENTER_Y       120.0f
#define JFG_MENU3_SCISSOR_HALF_W         16.0f
#define JFG_MENU3_SCISSOR_MAX_Y          0x120U
#define JFG_MENU3_BEAR_BAR_TIMER_TICKS   0xF0

/* KSEG0 -> Segment-0 wrap offset and Fast3D/RDP display list opcodes. */
#define JFG_MENU3_KSEG0_WRAP_BASE        0x80000000U
#define JFG_MENU3_DL_CMD_MTX             0x01000040U
#define JFG_MENU3_DL_OP_VTX              0x04000000U
#define JFG_MENU3_DL_OP_DL               0x06000000U
#define JFG_MENU3_DL_OP_LOADVTX          0x07000000U
#define JFG_MENU3_DL_CMD_LOAD_PAL        0x07020010U
#define JFG_MENU3_DL_CMD_TRI_A0          0x059100A0U
#define JFG_MENU3_DL_CMD_TRI_80          0x05710080U
#define JFG_MENU3_DL_CMD_TRI_40          0x05310040U
#define JFG_MENU3_DL_CMD_TRI_20          0x05110020U
#define JFG_MENU3_DL_OP_RDPHALF_2        0xB2000000U
#define JFG_MENU3_DL_OP_RDPHALF_1        0xB3000000U
#define JFG_MENU3_DL_OP_CLEARGEOM        0xB6000000U
#define JFG_MENU3_DL_OP_SETGEOM          0xB7000000U
#define JFG_MENU3_DL_GEOM_BIT_1000       0x1000U
#define JFG_MENU3_DL_GEOM_BIT_2000       0x2000U
#define JFG_MENU3_DL_OP_TEXRECT_FLIP     0xE5000000U
#define JFG_MENU3_DL_OP_RDPPIPESYNC      0xE7000000U
#define JFG_MENU3_DL_OP_SETSCISSOR       0xED000000U
#define JFG_MENU3_DL_OP_FILLRECT         0xF6000000U
#define JFG_MENU3_DL_OP_SETPRIMCOLOR     0xFA000000U
#define JFG_MENU3_DL_OP_SETENVCOLOR      0xFB000000U
#define JFG_MENU3_DL_OP_DSDX_PREFIX      0xFC000000U
#define JFG_MENU3_DL_ENV_FRAME_BG        0x00283200U
#define JFG_MENU3_DL_PRIM_FRAME_BG       0x00051400U
#define JFG_MENU3_DL_ENV_BAR_BG          0x00283260U
#define JFG_MENU3_DL_PRIM_BAR_BG         0x001E5A00U
#define JFG_MENU3_DL_COLOR_WHITE         0xFFFFFFFFU
#define JFG_MENU3_DL_COLOR_WHITE_TRANSP  0xFFFFFF00U

/* 10-byte menu frame vertex entry stored in frontvtx. */
typedef struct JfgMenu3Vtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgMenu3Vtx;

STATIC_ASSERT(sizeof(JfgMenu3Vtx) == 0x0A, "JfgMenu3Vtx must be 10 bytes");
STATIC_ASSERT(offsetof(JfgMenu3Vtx, r) == 0x06, "JfgMenu3Vtx.r offset mismatch");

/* Transform descriptor passed to camPushModelMtx for menu frame corners. */
typedef struct JfgMenu3Transform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 reserved_06;            /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
} JfgMenu3Transform;

STATIC_ASSERT(sizeof(JfgMenu3Transform) == 0x18, "JfgMenu3Transform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgMenu3Transform, scale) == 0x08, "JfgMenu3Transform.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3Transform, pos) == 0x0C, "JfgMenu3Transform.pos offset mismatch");

/* Texture header referenced by gMainExtData_199 for menu frame backdrop. */
typedef struct JfgMenu3TexHeader {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 pal_count;              /* 0x0A */
    s32 *data;                  /* 0x0C */
} JfgMenu3TexHeader;

STATIC_ASSERT(offsetof(JfgMenu3TexHeader, pal_count) == 0x0A, "JfgMenu3TexHeader.pal_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenu3TexHeader, data) == 0x0C, "JfgMenu3TexHeader.data offset mismatch");
#endif

/* 48-byte weapon definition entry in weaponTable. */
typedef struct JfgMenu3WeaponDef {
    u8 reserved_00[7];          /* 0x00..0x06 */
    u8 range_mult;              /* 0x07 */
    u8 reserved_08[8];          /* 0x08..0x0F */
    f32 range;                  /* 0x10 */
    u8 reserved_14[0x1C];       /* 0x14..0x2F */
} JfgMenu3WeaponDef;

STATIC_ASSERT(sizeof(JfgMenu3WeaponDef) == 0x30, "JfgMenu3WeaponDef must be 48 bytes");
STATIC_ASSERT(offsetof(JfgMenu3WeaponDef, range_mult) == 0x07, "JfgMenu3WeaponDef.range_mult offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3WeaponDef, range) == 0x10, "JfgMenu3WeaponDef.range offset mismatch");

/* Camera orientation prefix returned by camGetPtr. */
typedef struct JfgMenu3Camera {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
} JfgMenu3Camera;

/* Character weapon state block returned by mainGetGameCharacter. */
typedef struct JfgMenu3CharWeaponState {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u16 weapon_mask;            /* 0x0A */
    u8 reserved_0C[0x64];       /* 0x0C..0x6F */
    u8 current_weapon;          /* 0x70 */
} JfgMenu3CharWeaponState;

STATIC_ASSERT(offsetof(JfgMenu3CharWeaponState, weapon_mask) == 0x0A, "JfgMenu3CharWeaponState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3CharWeaponState, current_weapon) == 0x70, "JfgMenu3CharWeaponState.current_weapon offset mismatch");

/* Hit object layout with obj_type (+0x48) and state_ptr (+0x68). */
typedef struct JfgMenu3HitObject {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
} JfgMenu3HitObject;

STATIC_ASSERT(offsetof(JfgMenu3HitObject, obj_type) == 0x48, "JfgMenu3HitObject.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenu3HitObject, state_ptr) == 0x68, "JfgMenu3HitObject.state_ptr offset mismatch");
#endif

/* 44-byte raycast hit result populated by trackNearestIntersection. */
typedef struct JfgMenu3TrackRayHit {
    s32 hit_obj_word;           /* 0x00 */
    Vec3f hit_pos;              /* 0x04 */
    Vec3f normal;               /* 0x10 */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgMenu3TrackRayHit;

STATIC_ASSERT(sizeof(JfgMenu3TrackRayHit) == 0x2C, "JfgMenu3TrackRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgMenu3TrackRayHit, hit_dist) == 0x20, "JfgMenu3TrackRayHit.hit_dist offset mismatch");

/* Player controller state block passed to frontPlayerTarget and weapon bar. */
typedef struct JfgMenu3PlayerState {
    s8 player_id;               /* 0x00 */
    s8 char_slot;               /* 0x01 */
    u8 reserved_02[0x1BA];      /* 0x02..0x1BB */
    JfgSlotEntry *lock_slot_group; /* 0x1BC */
    u8 reserved_1C0[0x0A];      /* 0x1C0..0x1C9 */
    s16 aim_yaw;                /* 0x1CA */
    s16 aim_pitch;              /* 0x1CC */
    u8 reserved_1CE[0x372];      /* 0x1CE..0x53F */
    u8 flags_540;               /* 0x540 */
    u8 aim_flash_541;           /* 0x541 */
} JfgMenu3PlayerState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenu3PlayerState, lock_slot_group) == 0x1BC, "JfgMenu3PlayerState.lock_slot_group offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3PlayerState, aim_yaw) == 0x1CA, "JfgMenu3PlayerState.aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3PlayerState, aim_pitch) == 0x1CC, "JfgMenu3PlayerState.aim_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3PlayerState, flags_540) == 0x540, "JfgMenu3PlayerState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgMenu3PlayerState, aim_flash_541) == 0x541, "JfgMenu3PlayerState.aim_flash_541 offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h and overlay globals. */
static inline BytePtr *jfgMenu3GlobalGfxSlot(void) {
    return (BytePtr *)(void *)&frontgfx;
}

static inline BytePtr *jfgMenu3GlobalMtxByteSlot(void) {
    return (BytePtr *)(void *)&frontmtx;
}

static inline s32 *jfgMenu3GlobalMtxWordPtr(void) {
    return (s32 *)(void *)&frontmtx;
}

static inline OpaquePtr jfgMenu3U32ToOpaque(u32 addr) {
    return (OpaquePtr)(uintptr_t)addr;
}

static inline JfgMenu3Vtx *jfgMenu3GetFrontVtxCursor(void) {
    return (JfgMenu3Vtx *)(uintptr_t)frontvtx;
}

static inline JfgMenu3Vtx *jfgMenu3OpaqueToVtx(OpaquePtr ptr) {
    return (JfgMenu3Vtx *)ptr;
}

static inline void jfgMenu3SetFrontVtxCursor(const JfgMenu3Vtx *vtx) {
    frontvtx = (u32)(uintptr_t)vtx;
}

static inline u32 jfgMenu3DataAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgMenu3Kseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_MENU3_KSEG0_WRAP_BASE;
}

static inline u32 jfgMenu3WordKseg0ToSeg0(u32 addr) {
    return addr + JFG_MENU3_KSEG0_WRAP_BASE;
}

static inline s32 jfgMenu3PtrWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgMenu3WordToOpaque(s32 word) {
    return (OpaquePtr)(uintptr_t)(u32)word;
}

static inline void jfgMenu3EmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;

    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline const Vec3s *jfgMenu3FrameVertTable(void) {
    return (const Vec3s *)(const void *)&gMod012_frontmenuframetrackdrawi_data_1;
}

static inline const u8 *jfgMenu3SuspendModuleList(void) {
    return (const u8 *)(const void *)&gMod012_frontmenuframetrackdrawi_data_12;
}

static inline const JfgMenu3WeaponDef *jfgMenu3WeaponTable(void) {
    return (const JfgMenu3WeaponDef *)(const void *)&weaponTable;
}

static inline JfgMenu3HitObject *jfgMenu3WordToHitObj(s32 word) {
    return (JfgMenu3HitObject *)(uintptr_t)(u32)word;
}

static inline f32 *jfgMenu3S16ToF32Ptr(s16 *ptr) {
    return (f32 *)(void *)ptr;
}

static inline JfgMenu3HitObject **jfgMenu3GetPlayerList(s32 *out_count) {
    return (JfgMenu3HitObject **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline OpaquePtr *jfgMenu3FrontendPtrs(void) {
    return (OpaquePtr *)(void *)&frontendptrs;
}

static inline f32 jfgMenu3S32BitsAsF32(s32 raw_bits) {
    f32 out = 0.0f;

    memcpy(&out, &raw_bits, sizeof(out));
    return out;
}

static inline void jfgMenu3SetBearBarTimer(s16 ticks) {
    s16 *timer = (s16 *)(void *)&gMod014_frontdisplayregion_bss_2;

    *timer = ticks;
}

#endif /* SUBSYSTEMS_WAVE6B_MODS_MENU_B03_H */
