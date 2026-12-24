#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B03_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, display-list constants, and zero-cast ABI adapters for
 * src/game/objects/animation_extra.c and src/game/objects/animation_helpers.c
 * (batch wave4b_objects_b03).
 */

/* Object type IDs handled by model and sprite rendering. */
#define JFG_OBJ_TYPE_PLAYER              0x0001
#define JFG_OBJ_TYPE_DOOR                0x0007
#define JFG_OBJ_TYPE_ENEMY_BUG           0x0018
#define JFG_OBJ_TYPE_SPRITE_TINTED       0x0026
#define JFG_OBJ_TYPE_VEHICLE_OR_MECH     0x0033
#define JFG_OBJ_TYPE_COLOR_CYCLE         0x0039
#define JFG_OBJ_TYPE_GEM_OR_CRYSTAL      0x003A
#define JFG_OBJ_TYPE_SWITCH_ORB          0x003D
#define JFG_OBJ_TYPE_SPECIAL_6C          0x006C
#define JFG_OBJ_TYPE_SPECIAL_82          0x0082
#define JFG_OBJ_TYPE_SPRITE_GLOW         0x0086
#define JFG_OBJ_TYPE_SPECIAL_8A          0x008A
#define JFG_OBJ_TYPE_SPRITE_COL_91       0x0091
#define JFG_OBJ_TYPE_SPECIAL_99          0x0099
#define JFG_OBJ_TYPE_RUNLINK_A3          0x00A3
#define JFG_OBJ_TYPE_SPECIAL_A6          0x00A6

/* Model IDs and object flags. */
#define JFG_MODEL_ID_CRYSTAL_ALT         0x032B
#define JFG_OBJ_FLAG_FLIP_SCALE          0x20000000
#define JFG_OBJ_FLAG_SPRITE_BASE         0x0008
#define JFG_OBJ_FLAG_SPRITE_ALPHA        0x0004
#define JFG_OBJ_FLAG_HIDDEN_MASK         0x0C00
#define JFG_SPRITE_FRAME_FLAG_TINT       0x0200

/* Lock-on reticle modes and timing constants. */
#define JFG_LOCKON_NONE                  0U
#define JFG_LOCKON_NO_RETICLE            1U
#define JFG_LOCKON_BOX                   2U
#define JFG_LOCKON_CROSSHAIR             3U
#define JFG_LOCKON_OCTAGON               4U
#define JFG_LOCKON_SKIP                  5U
#define JFG_LOCKON_TINT_FOG              6U
#define JFG_LOCKON_TIMER_MAX             8U
#define JFG_LOCKON_PART_NONE             0xFFU
#define JFG_ALPHA_OPAQUE                 0xFFU
#define JFG_TRIBAL_ID_SPECIAL            0xE6U

/* Gun matrix and runlink constants. */
#define JFG_GUN_PART_CHEST_OVERRIDE      0
#define JFG_GUN_PART_DEFAULT_CAP         8
#define JFG_GUN_PART_LIMIT               9
#define JFG_RUNLINK_MOD_REFRACT          2
#define JFG_COLOR_CYCLE_ENABLE_BIT       0x80U
#define JFG_COLOR_CYCLE_IDX_MASK         0x07U
#define JFG_COLOR_CYCLE_ENV_SHIFT        3

/* N64 KSEG0 -> Segment-0 wrap constant (0x80xxxxxx + 0x80000000 == 0x00xxxxxx). */
#define JFG_KSEG0_WRAP_OFFSET            0x80000000U

/* Display-list GBI opcodes and fog constants. */
#define JFG_GFX_CMD_SEGMENT_TEX          0x02000050U
#define JFG_GFX_CMD_DL                   0x06000000U
#define JFG_GFX_CMD_MOVEWORD_FOG         0xBC000008U
#define JFG_GFX_CMD_MODELDL              0xBF000000U
#define JFG_GFX_CMD_SETFOGCOLOR          0xF8000000U
#define JFG_GFX_CMD_SETPRIMCOLOR         0xFA000000U
#define JFG_GFX_CMD_SETENVCOLOR          0xFB000000U
#define JFG_GFX_FOG_DEFAULT_PARAMS       0x05000500U
#define JFG_GFX_FOG_SCALE_NUMERATOR      0x0001F400
#define JFG_GFX_COLOR_WHITE_RGBA         0xFFFFFFFFU
#define JFG_GFX_COLOR_WHITE_RGB0         0xFFFFFF00U
#define JFG_GFX_FOG_LOCKON_RED_PACKED    0xFF3232FFU

/* Gun bone attachment config referenced by model header (+0x30). */
typedef struct JfgGunMtxConfig {
    u8 reserved_00[2];          /* 0x00..0x01 */
    u16 mtx_idx;                /* 0x02 */
} JfgGunMtxConfig;

STATIC_ASSERT(offsetof(JfgGunMtxConfig, mtx_idx) == 0x02, "JfgGunMtxConfig.mtx_idx offset mismatch");

/* Model geometry and animation header (instance->model). */
typedef struct Wave4bObjectsJfgModelHeader {
    u8 reserved_00[0x11];       /* 0x00..0x10 */
    u8 has_tex_anim;            /* 0x11 */
    u8 reserved_12[0x1E];       /* 0x12..0x2F */
    JfgGunMtxConfig *gun_cfg;   /* 0x30 */
    u8 reserved_34[0x1A];       /* 0x34..0x4D */
    s8 has_bones;               /* 0x4E */
    u8 reserved_4F[0x25];       /* 0x4F..0x73 */
    OpaquePtr opaque_dl;        /* 0x74 */
    OpaquePtr translucent_dl;   /* 0x78 */
    s32 dl_count;               /* 0x7C */
    u8 reserved_80[4];          /* 0x80..0x83 */
    OpaquePtr *dl_list;         /* 0x84 */
} Wave4bObjectsJfgModelHeader;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, has_tex_anim) == 0x11, "JfgModelHeader.has_tex_anim offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, gun_cfg) == 0x30, "JfgModelHeader.gun_cfg offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, has_bones) == 0x4E, "JfgModelHeader.has_bones offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, opaque_dl) == 0x74, "JfgModelHeader.opaque_dl offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, translucent_dl) == 0x78, "JfgModelHeader.translucent_dl offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, dl_count) == 0x7C, "JfgModelHeader.dl_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelHeader, dl_list) == 0x84, "JfgModelHeader.dl_list offset mismatch");
#endif

/* Per-object model instance holding double-buffered bone matrices and texture offsets. */
typedef struct Wave4bObjectsJfgModelInstance {
    Wave4bObjectsJfgModelHeader *model;      /* 0x00 */
    OpaquePtr vtx_data;         /* 0x04 */
    u8 reserved_08[2];          /* 0x08..0x09 */
    s8 needs_update;            /* 0x0A */
    s8 buf_idx;                 /* 0x0B */
    u8 reserved_0C[4];          /* 0x0C..0x0F */
    OpaquePtr matrices[2];      /* 0x10..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    Vec3f *gun_offset;          /* 0x68 */
    u8 reserved_6C[0x0C];       /* 0x6C..0x77 */
    OpaquePtr tex_offsets[2];   /* 0x78..0x7F */
} Wave4bObjectsJfgModelInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelInstance, vtx_data) == 0x04, "JfgModelInstance.vtx_data offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelInstance, needs_update) == 0x0A, "JfgModelInstance.needs_update offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelInstance, buf_idx) == 0x0B, "JfgModelInstance.buf_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelInstance, matrices) == 0x10, "JfgModelInstance.matrices offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelInstance, gun_offset) == 0x68, "JfgModelInstance.gun_offset offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelInstance, tex_offsets) == 0x78, "JfgModelInstance.tex_offsets offset mismatch");
#endif

/* Sprite frame record read by sprite rendering. */
typedef struct JfgSpriteFrame {
    u8 reserved_00[6];          /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
} JfgSpriteFrame;

STATIC_ASSERT(offsetof(JfgSpriteFrame, flags_06) == 0x06, "JfgSpriteFrame.flags_06 offset mismatch");

/* Object archetype header (obj->obj_header). */
typedef struct JfgObjHeader {
    u8 reserved_00[0x1F];       /* 0x00..0x1E */
    s8 lod_count;               /* 0x1F */
    u8 reserved_20[0xAC];       /* 0x20..0xCB */
    f32 lod_dist;               /* 0xCC */
} JfgObjHeader;

STATIC_ASSERT(offsetof(JfgObjHeader, lod_count) == 0x1F, "JfgObjHeader.lod_count offset mismatch");
STATIC_ASSERT(offsetof(JfgObjHeader, lod_dist) == 0xCC, "JfgObjHeader.lod_dist offset mismatch");

/* Object definition sub-part target entry (stride 0x34 bytes). */
typedef struct JfgObjDefPart {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x1C];       /* 0x18..0x33 */
} JfgObjDefPart;

STATIC_ASSERT(sizeof(JfgObjDefPart) == 0x34, "JfgObjDefPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgObjDefPart, pos) == 0x0C, "JfgObjDefPart.pos offset mismatch");

/* Object definition block (obj->obj_def). */
typedef struct JfgObjDef {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x1A];       /* 0x18..0x31 */
    s16 part_count;             /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgObjDefPart *parts;       /* 0x40 */
} JfgObjDef;

STATIC_ASSERT(offsetof(JfgObjDef, pos) == 0x0C, "JfgObjDef.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgObjDef, part_count) == 0x32, "JfgObjDef.part_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjDef, parts) == 0x40, "JfgObjDef.parts offset mismatch");
#endif

/* Dynamic lighting tint info (obj->light_ptr). */
typedef struct JfgLightInfo {
    f32 intensity;              /* 0x00 */
    u8 env_r;                   /* 0x04 */
    u8 env_g;                   /* 0x05 */
    u8 env_b;                   /* 0x06 */
    u8 env_a;                   /* 0x07 */
} JfgLightInfo;

STATIC_ASSERT(sizeof(JfgLightInfo) == 8, "JfgLightInfo must be 8 bytes");

/* Color cycling trigger parameter (obj->color_cycle_ptr). */
typedef struct JfgColorCycleParam {
    u8 reserved_00[0x0D];       /* 0x00..0x0C */
    u8 cycle_flags;             /* 0x0D */
} JfgColorCycleParam;

STATIC_ASSERT(offsetof(JfgColorCycleParam, cycle_flags) == 0x0D, "JfgColorCycleParam.cycle_flags offset mismatch");

/* Color cycling palette entry returned by levelGetColourCycling(). */
typedef struct JfgColorCycleEntry {
    u8 reserved_00[8];          /* 0x00..0x07 */
    u8 r;                       /* 0x08 */
    u8 g;                       /* 0x09 */
    u8 b;                       /* 0x0A */
    u8 reserved_0B[5];          /* 0x0B..0x0F */
} JfgColorCycleEntry;

STATIC_ASSERT(sizeof(JfgColorCycleEntry) == 0x10, "JfgColorCycleEntry must be 16 bytes");

/* Forward declaration for attachment link. */
struct Wave4bObjectsJfgAnimObject;

/* Weapon/attachment link block (obj->attach_ptr). */
typedef struct JfgObjAttach {
    u8 reserved_00[4];          /* 0x00..0x03 */
    struct Wave4bObjectsJfgAnimObject *gun_obj; /* 0x04 */
} JfgObjAttach;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjAttach, gun_obj) == 0x04, "JfgObjAttach.gun_obj offset mismatch");
#endif

/* Core object instance view used by model and sprite rendering helpers. */
typedef struct Wave4bObjectsJfgAnimObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x21];       /* 0x18..0x38 */
    u8 alpha;                   /* 0x39 */
    s8 part_index;              /* 0x3A */
    u8 reserved_3B;             /* 0x3B */
    JfgColorCycleParam *color_cycle_ptr; /* 0x3C */
    JfgObjHeader *obj_header;   /* 0x40 */
    OpaquePtr active_vtx_data;  /* 0x44 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgObjDef *obj_def;         /* 0x4C */
    u8 def_index;               /* 0x50 */
    s8 owner_id;                /* 0x51 */
    u8 reserved_52[2];          /* 0x52..0x53 */
    JfgLightInfo *light_ptr;    /* 0x54 */
    u8 reserved_58[8];          /* 0x58..0x5F */
    JfgObjAttach *attach_ptr;   /* 0x60 */
    u8 reserved_64[4];          /* 0x64..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
    OpaquePtr *parts;           /* 0x6C */
    u8 reserved_70[0x18];       /* 0x70..0x87 */
    s32 variant_id;             /* 0x88 */
    s32 gun_part_index;         /* 0x8C */
    u8 reserved_90[3];          /* 0x90..0x92 */
    u8 lockon_mode[4];          /* 0x93..0x96 */
    u8 lockon_part[4];          /* 0x97..0x9A */
    u8 lockon_timer[4];         /* 0x9B..0x9E */
} Wave4bObjectsJfgAnimObject;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, flags_06) == 0x06, "JfgAnimObject.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, scale) == 0x08, "JfgAnimObject.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, pos) == 0x0C, "JfgAnimObject.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, alpha) == 0x39, "JfgAnimObject.alpha offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, part_index) == 0x3A, "JfgAnimObject.part_index offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, color_cycle_ptr) == 0x3C, "JfgAnimObject.color_cycle_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, obj_header) == 0x40, "JfgAnimObject.obj_header offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, obj_type) == 0x48, "JfgAnimObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, model_id) == 0x4A, "JfgAnimObject.model_id offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, obj_def) == 0x4C, "JfgAnimObject.obj_def offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, light_ptr) == 0x54, "JfgAnimObject.light_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, attach_ptr) == 0x60, "JfgAnimObject.attach_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, state_ptr) == 0x68, "JfgAnimObject.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, parts) == 0x6C, "JfgAnimObject.parts offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, variant_id) == 0x88, "JfgAnimObject.variant_id offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, gun_part_index) == 0x8C, "JfgAnimObject.gun_part_index offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, lockon_mode) == 0x93, "JfgAnimObject.lockon_mode offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, lockon_part) == 0x97, "JfgAnimObject.lockon_part offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgAnimObject, lockon_timer) == 0x9B, "JfgAnimObject.lockon_timer offset mismatch");
#endif

/* Player state slice read during model and gun matrix rendering. */
typedef struct JfgPlayerAnimState {
    s8 cam_idx;                 /* 0x00 */
    s8 skin_idx;                /* 0x01 */
    u8 reserved_02[0x76];       /* 0x02..0x77 */
    f32 gun_mtx[16];            /* 0x78..0xB7 */
    u8 reserved_B8[0x56];       /* 0xB8..0x10D */
    s16 hide_timer;             /* 0x10E */
    u8 reserved_110[0xEA];      /* 0x110..0x1F9 */
    u8 is_opening_chest;        /* 0x1FA */
    u8 reserved_1FB[0x341];     /* 0x1FB..0x53B */
    s8 gun_override;            /* 0x53C */
} JfgPlayerAnimState;

STATIC_ASSERT(offsetof(JfgPlayerAnimState, gun_mtx) == 0x78, "JfgPlayerAnimState.gun_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerAnimState, hide_timer) == 0x10E, "JfgPlayerAnimState.hide_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerAnimState, is_opening_chest) == 0x1FA, "JfgPlayerAnimState.is_opening_chest offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerAnimState, gun_override) == 0x53C, "JfgPlayerAnimState.gun_override offset mismatch");

/* Game character profile returned by mainGetGameCharacter(). */
typedef struct Wave4bObjectsJfgGameCharProfile {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    u8 gun_part_index;          /* 0x70 */
} Wave4bObjectsJfgGameCharProfile;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgGameCharProfile, gun_part_index) == 0x70, "JfgGameCharProfile.gun_part_index offset mismatch");

/* Squad member state used by bug/tribal lock-on checks. */
typedef struct JfgSquadMemberState {
    u8 reserved_00[0x2C];       /* 0x00..0x2B */
    u16 tribal_id;              /* 0x2C */
} JfgSquadMemberState;

STATIC_ASSERT(offsetof(JfgSquadMemberState, tribal_id) == 0x2C, "JfgSquadMemberState.tribal_id offset mismatch");

/* Enemy/bug object state (obj_type == 0x18). */
typedef struct JfgBugState {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    Wave4bObjectsJfgAnimObject *squad_obj;   /* 0x24 */
    u8 reserved_28[0x7C];       /* 0x28..0xA3 */
    u16 refract_flag;           /* 0xA4 */
    s16 hp;                     /* 0xA6 */
} JfgBugState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBugState, squad_obj) == 0x24, "JfgBugState.squad_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgBugState, refract_flag) == 0xA4, "JfgBugState.refract_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgBugState, hp) == 0xA6, "JfgBugState.hp offset mismatch");
#endif

/* Door state (obj_type == 7) light level. */
typedef struct JfgDoorState {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    u32 light_level;            /* 0x28 */
} JfgDoorState;

STATIC_ASSERT(offsetof(JfgDoorState, light_level) == 0x28, "JfgDoorState.light_level offset mismatch");

/* Lock-on fog color override (lockon_mode == 6) state bytes. */
typedef struct JfgLockonFogColor {
    u8 r;                       /* 0x00 */
    u8 g;                       /* 0x01 */
    u8 b;                       /* 0x02 */
} JfgLockonFogColor;

/* Sprite tint state for obj_type == 0x91. */
typedef struct JfgSpriteTint91 {
    u8 reserved_00;             /* 0x00 */
    u8 r;                       /* 0x01 */
    u8 g;                       /* 0x02 */
    u8 b;                       /* 0x03 */
} JfgSpriteTint91;

/* Sprite tint state for obj_type == 0x26. */
typedef struct JfgSpriteTint26 {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    u8 env_r;                   /* 0x18 */
    u8 env_g;                   /* 0x19 */
    u8 env_b;                   /* 0x1A */
    u8 reserved_1B[0x0D];       /* 0x1B..0x27 */
    u8 prim_r;                  /* 0x28 */
    u8 prim_g;                  /* 0x29 */
    u8 prim_b;                  /* 0x2A */
} JfgSpriteTint26;

STATIC_ASSERT(offsetof(JfgSpriteTint26, env_b) == 0x1A, "JfgSpriteTint26.env_b offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteTint26, prim_b) == 0x2A, "JfgSpriteTint26.prim_b offset mismatch");

/* Zero-cast ABI and display-list helpers. */

static inline u32 jfgToSeg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_KSEG0_WRAP_OFFSET;
}

static inline u32 jfgPtrToWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline BytePtr jfgWordToBytePtr(u32 addr_word) {
    return (BytePtr)(uintptr_t)addr_word;
}

static inline BytePtr *jfgMainDlCursorPtr(void) {
    return (BytePtr *)(void *)&gEngineStateVar_80;
}

static inline s32 *jfgMainMtxCursorPtr(void) {
    return (s32 *)(void *)&gEngineStateVar_81;
}

static inline BytePtr *jfgMainVtxCursorPtr(void) {
    return (BytePtr *)(void *)&gEngineStateVar_82;
}

static inline void jfgEmitMainDlCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)gEngineStateVar_80;
    gEngineStateVar_80 += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgEmitFogMultiplierOffset(s16 near_dist, s16 far_dist) {
    s32 range = (s32)far_dist - (s32)near_dist;
    u32 mult = (u32)(JFG_GFX_FOG_SCALE_NUMERATOR / range);
    u32 offset = (u32)((JFG_GFX_FOG_SCALE_NUMERATOR - ((s32)near_dist * 0x100)) / range);
    jfgEmitMainDlCmd(JFG_GFX_CMD_MOVEWORD_FOG, (mult << 16) | (offset & 0xFFFFU));
}

static inline void jfgTrackGetFogBytes(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
    trackGetFog(
        cam_idx,
        out_near,
        out_far,
        out_max_near,
        (s16 *)(void *)out_r,
        (s16 *)(void *)out_g,
        (s16 *)(void *)out_b,
        out_wave_speed
    );
}

static inline void jfgCamPushModelMtxObj(const Wave4bObjectsJfgAnimObject *obj, f32 squash_y, f32 trans_y) {
    camPushModelMtx(
        jfgMainDlCursorPtr(),
        jfgMainMtxCursorPtr(),
        (s32)(intptr_t)obj,
        squash_y,
        trans_y
    );
}

static inline const JfgColorCycleEntry *jfgColorCycleEntries(void) {
    return (const JfgColorCycleEntry *)(void *)levelGetColourCycling();
}

static inline OpaquePtr jfgTexDPInitMainDl(void) {
    return (OpaquePtr)(intptr_t)texDPInit(jfgMainDlCursorPtr());
}

static inline void jfgCallModelRunlinkObj(const Wave4bObjectsJfgAnimObject *obj) {
    /* TODO: binary passes (&gEngineStateVar_80, &gEngineStateVar_81, obj) to runlink stub 0x80054530;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 obj_bits = (u32)(uintptr_t)obj;
    f32 obj_arg = 0.0f;
    memcpy(&obj_arg, &obj_bits, sizeof(obj_arg));
    TrapDanglingJump(&gEngineStateVar_80, (s32 *)(void *)&gEngineStateVar_81, obj_arg);
}

static inline void jfgCallSpriteRunlinkA3(const Wave4bObjectsJfgAnimObject *obj) {
    /* TODO: binary passes (&gEngineStateVar_80, &gEngineStateVar_81, &gEngineStateVar_82, obj)
       to runlink stub 0x80054530; game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 vtx_bits = (u32)(uintptr_t)&gEngineStateVar_82;
    f32 vtx_arg = 0.0f;
    (void)obj;
    memcpy(&vtx_arg, &vtx_bits, sizeof(vtx_arg));
    TrapDanglingJump(&gEngineStateVar_80, (s32 *)(void *)&gEngineStateVar_81, vtx_arg);
}

static inline void jfgCallSpriteRunlinkRefract(
    const Wave4bObjectsJfgAnimObject *obj,
    OpaquePtr sprite_frame,
    s32 sprite_flags,
    s32 alpha,
    s32 is_refract
) {
    /* TODO: binary passes (obj, &gEngineStateVar_80, &gEngineStateVar_81, &gEngineStateVar_82,
       sprite_frame, sprite_flags, alpha, is_refract) to runlink stub 0x80054530;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 mtx_bits = (u32)(uintptr_t)&gEngineStateVar_81;
    f32 mtx_arg = 0.0f;
    (void)sprite_frame;
    (void)sprite_flags;
    (void)alpha;
    (void)is_refract;
    memcpy(&mtx_arg, &mtx_bits, sizeof(mtx_arg));
    TrapDanglingJump((OpaquePtr)(uintptr_t)obj, (s32 *)(void *)&gEngineStateVar_80, mtx_arg);
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B03_H */
