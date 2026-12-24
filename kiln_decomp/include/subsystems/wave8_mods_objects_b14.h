#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B14_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B14_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_18_helpers.c,
 * src/game/modules/objects/mod_objects_18_ops.c, and
 * src/game/modules/objects/mod_objects_19.c (batch wave8_mods_objects_b14).
 */

/* N64 KSEG0 -> Segment-0 wrap offset (0x80xxxxxx + 0x80000000 == 0x00xxxxxx on 32-bit N64). */
#define JFG_B14_KSEG0_WRAP_BASE         0x80000000U

/* F3D / Rareware Gfx display-list command opcodes and bitfields. */
#define JFG_B14_GFX_CMD_MTX_NOPUSH      0x01000040U
#define JFG_B14_GFX_CMD_MTX_PUSH        0x01010040U
#define JFG_B14_GFX_CMD_MTX_WEAPON      0x01810040U
#define JFG_B14_GFX_CMD_TEXTURE_NULL    0x02000050U
#define JFG_B14_GFX_CMD_VTX             0x04000000U
#define JFG_B14_GFX_CMD_TRI_4           0x05310040U
#define JFG_B14_GFX_CMD_TRI_10          0x059100A0U
#define JFG_B14_GFX_CMD_TRI_12          0x05B100C0U
#define JFG_B14_GFX_CMD_TRI_16          0x05F10100U
#define JFG_B14_GFX_CMD_DL              0x06000000U
#define JFG_B14_GFX_CMD_CLRGEOMETRYMODE 0xB6000000U
#define JFG_B14_GFX_CMD_SETGEOMETRYMODE 0xB7000000U
#define JFG_B14_GFX_CMD_MOVEWORD_LIGHT  0xBC00000AU
#define JFG_B14_GFX_CMD_MODELDL         0xBF000000U
#define JFG_B14_GFX_CMD_RDPPIPESYNC     0xE7000000U
#define JFG_B14_GFX_CMD_SETENVCOLOR     0xFA000000U
#define JFG_B14_GFX_CMD_SETPRIMCOLOR    0xFB000000U

#define JFG_B14_GEOM_CULL_FRONT         0x00001000U
#define JFG_B14_COLOR_WHITE             0xFFFFFFFFU
#define JFG_B14_COLOR_WHITE_NO_ALPHA    0xFFFFFF00U

/* Reflection subsystem constants. */
#define JFG_B14_TRACK_REFLECT_MASK      0x20000000
#define JFG_B14_REFLECT_HEIGHT_SLOP     5.0f
#define JFG_B14_OBJ_FLAG_HIDDEN         0x0400
#define JFG_B14_RENDER_KIND_MODEL       0
#define JFG_B14_RENDER_KIND_SIMPLE      1
#define JFG_B14_RENDER_KIND_FX          4
#define JFG_B14_OBJ_TYPE_PLAYER         1
#define JFG_B14_OBJ_TYPE_SHOCKWAVE      0x28
#define JFG_B14_OBJ_TYPE_SQUADDIE       0x33
#define JFG_B14_OBJ_TYPE_LASER          0x40
#define JFG_B14_OBJ_TYPE_FLAME          0x98
#define JFG_B14_OBJ_TYPE_SHIRUKEN       0x99
#define JFG_B14_OBJ_TYPE_TRACER         0xA2
#define JFG_B14_ROT_FLIP_X              0x8000
#define JFG_B14_WEAPON_SLOT_MAX         8
#define JFG_B14_TEX_MODE_ALPHA          0x206
#define JFG_B14_TEX_MODE_DEFAULT        0x20E
#define JFG_B14_TRACER_FLAGS            0x200
#define JFG_B14_FLAME_PASS_COUNT        3
#define JFG_B14_FLAME_SPR_FLAGS         0x20000006
#define JFG_B14_FLAME_SPR_ALPHA         0xC0U

/* Dragonfly AI / wing tilt constants. */
#define JFG_B14_DRAGONFLY_MISSION_IDLE  0x14U
#define JFG_B14_DRAGONFLY_MISSION_FIRE  5U
#define JFG_B14_DRAGONFLY_FIRE_FOV      0x7FFF
#define JFG_B14_DRAGONFLY_ANIM_DOWN     0x10
#define JFG_B14_DRAGONFLY_ANIM_UP       0x11
#define JFG_B14_DRAGONFLY_FLAG_WING_OSC 0x04000000
#define JFG_B14_DRAGONFLY_JOINT_L       0x28
#define JFG_B14_DRAGONFLY_JOINT_R       0x2E
#define JFG_B14_DRAGONFLY_TILT_RAND_MAX 0x2BC
#define JFG_B14_DRAGONFLY_WING_SPEED    0x450D

/* FatBob boss & shockwave constants. */
#define JFG_B14_FATBOB_TRAIL_LAST_IDX   0x28
#define JFG_B14_FATBOB_SHOCKWAVE_TRIS   48
#define JFG_B14_FATBOB_SHOCKWAVE_VERTS  100
#define JFG_B14_FATBOB_RING_VTX_STRIDE  48
#define JFG_B14_FATBOB_RING_ANGLE_STEP  0xAAA
#define JFG_B14_FATBOB_RING_ANGLE_END   0x10A9A
#define JFG_B14_FATBOB_TEX_SLOT         2
#define JFG_B14_FATBOB_SHOCKWAVE_MAX_R  0x515
#define JFG_B14_FATBOB_SHOCKWAVE_SFX    0x20F
#define JFG_B14_FATBOB_SFX_MIN_R        0x1B2
#define JFG_B14_FATBOB_SFX_MAX_R        0x1D9
#define JFG_B14_FATBOB_VOL_BASE         0x2F
#define JFG_B14_FATBOB_VOL_MAX          0x7F
#define JFG_B14_FATBOB_VOL_SCALE        0x50
#define JFG_B14_FATBOB_VOL_DIV          1300
#define JFG_B14_FATBOB_PLAYER_DAMAGE    0x500

/* Transform layout matching matrixScaleRpyXyzBuild / matrixXyzYprSclBuild. */
typedef struct JfgB14Transform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgB14Transform;

STATIC_ASSERT(sizeof(JfgB14Transform) == 0x18, "JfgB14Transform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgB14Transform, scale) == 0x08, "JfgB14Transform.scale mismatch");
STATIC_ASSERT(offsetof(JfgB14Transform, pos) == 0x0C, "JfgB14Transform.pos mismatch");

/* Camera position slice used by realreflectcreatelist_step_1. */
typedef struct JfgB14CameraPosSlice {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgB14CameraPosSlice;

STATIC_ASSERT(offsetof(JfgB14CameraPosSlice, pos) == 0x0C, "JfgB14CameraPosSlice.pos mismatch");

/* 44-byte track intersection output populated by trackNearestIntersection. */
typedef struct JfgB14RayHit {
    s32 hit_obj_word;           /* 0x00 */
    Vec3f hit_pos;              /* 0x04..0x0F */
    Vec3f normal;               /* 0x10..0x1B */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgB14RayHit;

STATIC_ASSERT(sizeof(JfgB14RayHit) == 0x2C, "JfgB14RayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgB14RayHit, hit_pos) == 0x04, "JfgB14RayHit.hit_pos mismatch");

/* Texture descriptor header slice. */
typedef struct JfgB14TextureDesc {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
    u8 reserved_02[0x04];       /* 0x02..0x05 */
    s16 flags_06;               /* 0x06 */
} JfgB14TextureDesc;

STATIC_ASSERT(offsetof(JfgB14TextureDesc, flags_06) == 0x06, "JfgB14TextureDesc.flags_06 mismatch");

/* Reflection list entry stored at gMod137_realreflectcreatelist_bss_4. */
typedef struct JfgB14ReflectEntry {
    OpaquePtr obj;              /* 0x00 */
    f32 plane_y;                /* 0x04 */
} JfgB14ReflectEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB14ReflectEntry) == 8, "JfgB14ReflectEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgB14ReflectEntry, plane_y) == 0x04, "JfgB14ReflectEntry.plane_y mismatch");
#endif

/* Flame primitive color pair table at &gMod137_realreflectcreatelist_data_1 + 1. */
typedef struct JfgB14FlameColorPair {
    u32 prim_a;                 /* 0x00 */
    u32 prim_b;                 /* 0x04 */
} JfgB14FlameColorPair;

STATIC_ASSERT(sizeof(JfgB14FlameColorPair) == 8, "JfgB14FlameColorPair must be 8 bytes");

/* Model data & instance slices for reflected object rendering. */
typedef struct JfgB14ModelData {
    u8 reserved_00[0x11];       /* 0x00..0x10 */
    u8 tex_anim_flag;           /* 0x11 */
    u8 reserved_12[0x3C];       /* 0x12..0x4D */
    s8 has_bones;               /* 0x4E */
    u8 reserved_4F[0x25];       /* 0x4F..0x73 */
    u32 opaque_dl;              /* 0x74 */
    u32 trans_dl;               /* 0x78 */
} JfgB14ModelData;

STATIC_ASSERT(offsetof(JfgB14ModelData, tex_anim_flag) == 0x11, "JfgB14ModelData.tex_anim_flag mismatch");
STATIC_ASSERT(offsetof(JfgB14ModelData, has_bones) == 0x4E, "JfgB14ModelData.has_bones mismatch");
STATIC_ASSERT(offsetof(JfgB14ModelData, opaque_dl) == 0x74, "JfgB14ModelData.opaque_dl mismatch");
STATIC_ASSERT(offsetof(JfgB14ModelData, trans_dl) == 0x78, "JfgB14ModelData.trans_dl mismatch");

typedef struct Wave8ModsObjectsJfgB14ModelInst {
    JfgB14ModelData *model;     /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u32 vtx_buf;                /* 0x04 */
#else
    u8 reserved_04_ptr_pad[0x00];
    u32 vtx_buf;
#endif
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    s8 dirty;                   /* 0x0A */
    s8 mtx_buf_idx;             /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    u32 vtx_dl[2];              /* 0x10..0x17 */
    u8 reserved_18[0x60];       /* 0x18..0x77 */
    u32 tex_table[2];           /* 0x78..0x7F */
    u8 reserved_80[0x14];       /* 0x80..0x93 */
    s16 height_offset_94;       /* 0x94 */
} Wave8ModsObjectsJfgB14ModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14ModelInst, vtx_buf) == 0x04, "JfgB14ModelInst.vtx_buf mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14ModelInst, dirty) == 0x0A, "JfgB14ModelInst.dirty mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14ModelInst, mtx_buf_idx) == 0x0B, "JfgB14ModelInst.mtx_buf_idx mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14ModelInst, vtx_dl) == 0x10, "JfgB14ModelInst.vtx_dl mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14ModelInst, tex_table) == 0x78, "JfgB14ModelInst.tex_table mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14ModelInst, height_offset_94) == 0x94, "JfgB14ModelInst.height_offset_94 mismatch");
#endif

/* Object definition slice referenced via obj->def (+0x40). */
typedef struct JfgB14ObjDef {
    u8 reserved_00[0x1E];       /* 0x00..0x1D */
    s8 render_kind;             /* 0x1E */
    s8 num_lods;                /* 0x1F */
    u8 reserved_20[0x8C];       /* 0x20..0xAB */
    OpaquePtr *sprites_AC;      /* 0xAC */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_B0[0x1C];       /* 0xB0..0xCB */
#else
    u8 reserved_B0[0x18];
#endif
    f32 lod_dist;               /* 0xCC */
} JfgB14ObjDef;

STATIC_ASSERT(offsetof(JfgB14ObjDef, render_kind) == 0x1E, "JfgB14ObjDef.render_kind mismatch");
STATIC_ASSERT(offsetof(JfgB14ObjDef, num_lods) == 0x1F, "JfgB14ObjDef.num_lods mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14ObjDef, sprites_AC) == 0xAC, "JfgB14ObjDef.sprites_AC mismatch");
STATIC_ASSERT(offsetof(JfgB14ObjDef, lod_dist) == 0xCC, "JfgB14ObjDef.lod_dist mismatch");
#endif

struct JfgB14ReflectObj;

typedef struct JfgB14ObjExtra {
    u8 reserved_00[0x04];               /* 0x00..0x03 */
    struct JfgB14ReflectObj *weapon_obj; /* 0x04 */
} JfgB14ObjExtra;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14ObjExtra, weapon_obj) == 0x04, "JfgB14ObjExtra.weapon_obj mismatch");
#endif

/* Shared world object layout used across reflection helpers. */
typedef struct JfgB14ReflectObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x21];       /* 0x18..0x38 */
    u8 alpha;                   /* 0x39 */
    s8 lod_idx;                 /* 0x3A */
    u8 reserved_3B[0x05];       /* 0x3B..0x3F */
    JfgB14ObjDef *def;          /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x04];       /* 0x44..0x47 */
#endif
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x02];       /* 0x4A..0x4B */
    OpaquePtr hitbox;           /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x10];       /* 0x50..0x5F */
#else
    u8 reserved_50[0x0C];
#endif
    JfgB14ObjExtra *extra;      /* 0x60 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_64[0x04];       /* 0x64..0x67 */
#endif
    OpaquePtr state;            /* 0x68 */
    Wave8ModsObjectsJfgB14ModelInst **model_insts; /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x1C];       /* 0x70..0x8B */
#else
    u8 reserved_70[0x10];
#endif
    s32 color_or_slot;          /* 0x8C */
} JfgB14ReflectObj;

STATIC_ASSERT(offsetof(JfgB14ReflectObj, pos) == 0x0C, "JfgB14ReflectObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, alpha) == 0x39, "JfgB14ReflectObj.alpha mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, lod_idx) == 0x3A, "JfgB14ReflectObj.lod_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14ReflectObj, def) == 0x40, "JfgB14ReflectObj.def mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, obj_type) == 0x48, "JfgB14ReflectObj.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, hitbox) == 0x4C, "JfgB14ReflectObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, extra) == 0x60, "JfgB14ReflectObj.extra mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, state) == 0x68, "JfgB14ReflectObj.state mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, model_insts) == 0x6C, "JfgB14ReflectObj.model_insts mismatch");
STATIC_ASSERT(offsetof(JfgB14ReflectObj, color_or_slot) == 0x8C, "JfgB14ReflectObj.color_or_slot mismatch");
#endif

/* Specialized object state blocks inspected by realReflectPrint. */
typedef struct JfgB14CharRecord {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    u8 weapon_idx;              /* 0x70 */
} JfgB14CharRecord;

STATIC_ASSERT(offsetof(JfgB14CharRecord, weapon_idx) == 0x70, "JfgB14CharRecord.weapon_idx mismatch");

typedef struct JfgB14FlamethrowerState {
    u8 reserved_00[0x620];      /* 0x000..0x61F */
    s32 flags_620;              /* 0x620 */
} JfgB14FlamethrowerState;

STATIC_ASSERT(offsetof(JfgB14FlamethrowerState, flags_620) == 0x620, "JfgB14FlamethrowerState.flags_620 mismatch");

typedef struct Wave8ModsObjectsJfgB14PlayerState {
    s8 player_idx;              /* 0x00 */
    s8 char_slot;               /* 0x01 */
    u8 reserved_02[0x76];       /* 0x02..0x77 */
    Mtx44 weapon_mtx;           /* 0x78..0xB7 */
    u8 reserved_B8[0x4AC];      /* 0xB8..0x563 */
    JfgB14FlamethrowerState *flamethrower; /* 0x564 */
} Wave8ModsObjectsJfgB14PlayerState;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14PlayerState, weapon_mtx) == 0x78, "JfgB14PlayerState.weapon_mtx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgB14PlayerState, flamethrower) == 0x564, "JfgB14PlayerState.flamethrower mismatch");
#endif

typedef struct JfgB14ShirukenState {
    u8 reserved_00[0x78];       /* 0x00..0x77 */
    s16 spin_yaw;               /* 0x78 */
} JfgB14ShirukenState;

STATIC_ASSERT(offsetof(JfgB14ShirukenState, spin_yaw) == 0x78, "JfgB14ShirukenState.spin_yaw mismatch");

typedef struct JfgB14LaserState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u32 opaque_dl;              /* 0x0C */
    u32 trans_dl;               /* 0x10 */
} JfgB14LaserState;

STATIC_ASSERT(offsetof(JfgB14LaserState, opaque_dl) == 0x0C, "JfgB14LaserState.opaque_dl mismatch");
STATIC_ASSERT(offsetof(JfgB14LaserState, trans_dl) == 0x10, "JfgB14LaserState.trans_dl mismatch");

typedef struct JfgB14TracerHitbox {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos_a;                /* 0x0C..0x17 */
    Vec3f pos_b;                /* 0x18..0x23 */
} JfgB14TracerHitbox;

STATIC_ASSERT(offsetof(JfgB14TracerHitbox, pos_a) == 0x0C, "JfgB14TracerHitbox.pos_a mismatch");
STATIC_ASSERT(offsetof(JfgB14TracerHitbox, pos_b) == 0x18, "JfgB14TracerHitbox.pos_b mismatch");

typedef struct JfgB14TracerState {
    u8 reserved_00[0x63];       /* 0x00..0x62 */
    u8 mode;                    /* 0x63 */
    u8 reserved_64[0x08];       /* 0x64..0x6B */
    f32 width;                  /* 0x6C */
} JfgB14TracerState;

STATIC_ASSERT(offsetof(JfgB14TracerState, mode) == 0x63, "JfgB14TracerState.mode mismatch");
STATIC_ASSERT(offsetof(JfgB14TracerState, width) == 0x6C, "JfgB14TracerState.width mismatch");

typedef struct JfgB14FlameObjState {
    u8 tris[0x600];             /* 0x000..0x5FF (3 passes * 2 * 0x100) */
    u8 verts[0x454];            /* 0x600..0xA53 (3 passes * 2 * 0xB4 + slack) */
    f32 sprite_scale;           /* 0xA54 */
    u8 reserved_A58[0x1E];      /* 0xA58..0xA75 */
    s16 sprite_rot;             /* 0xA76 */
    s16 active;                 /* 0xA78 */
    u8 reserved_A7A[0x05];      /* 0xA7A..0xA7E */
    u8 draw_sprite;             /* 0xA7F */
    u8 reserved_A80[0x03];      /* 0xA80..0xA82 */
    u8 color_idx;               /* 0xA83 */
} JfgB14FlameObjState;

STATIC_ASSERT(offsetof(JfgB14FlameObjState, verts) == 0x600, "JfgB14FlameObjState.verts mismatch");
STATIC_ASSERT(offsetof(JfgB14FlameObjState, sprite_scale) == 0xA54, "JfgB14FlameObjState.sprite_scale mismatch");
STATIC_ASSERT(offsetof(JfgB14FlameObjState, sprite_rot) == 0xA76, "JfgB14FlameObjState.sprite_rot mismatch");
STATIC_ASSERT(offsetof(JfgB14FlameObjState, active) == 0xA78, "JfgB14FlameObjState.active mismatch");
STATIC_ASSERT(offsetof(JfgB14FlameObjState, draw_sprite) == 0xA7F, "JfgB14FlameObjState.draw_sprite mismatch");
STATIC_ASSERT(offsetof(JfgB14FlameObjState, color_idx) == 0xA83, "JfgB14FlameObjState.color_idx mismatch");

typedef struct JfgB14SwObjState {
    u8 verts[0x190];            /* 0x000..0x18F (2 * 200 bytes) */
    JfgB14TextureDesc *tex;     /* 0x190 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_194[0x20];      /* 0x194..0x1B3 */
#else
    u8 reserved_194[0x1C];
#endif
    u8 prim_rgb[3];             /* 0x1B4..0x1B6 */
    u8 reserved_1B7[0x0D];      /* 0x1B7..0x1C3 */
    u8 env_rgb[3];              /* 0x1C4..0x1C6 */
    u8 reserved_1C7[0x09];      /* 0x1C7..0x1CF */
    s32 alpha;                  /* 0x1D0 */
    u16 env_alpha;              /* 0x1D4 */
    u8 reserved_1D6[0x04];      /* 0x1D6..0x1D9 */
    u8 ring_idx;                /* 0x1DA */
} JfgB14SwObjState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14SwObjState, tex) == 0x190, "JfgB14SwObjState.tex mismatch");
STATIC_ASSERT(offsetof(JfgB14SwObjState, prim_rgb) == 0x1B4, "JfgB14SwObjState.prim_rgb mismatch");
STATIC_ASSERT(offsetof(JfgB14SwObjState, env_rgb) == 0x1C4, "JfgB14SwObjState.env_rgb mismatch");
STATIC_ASSERT(offsetof(JfgB14SwObjState, alpha) == 0x1D0, "JfgB14SwObjState.alpha mismatch");
STATIC_ASSERT(offsetof(JfgB14SwObjState, env_alpha) == 0x1D4, "JfgB14SwObjState.env_alpha mismatch");
STATIC_ASSERT(offsetof(JfgB14SwObjState, ring_idx) == 0x1DA, "JfgB14SwObjState.ring_idx mismatch");
#endif

/* Dragonfly AI & home patrol configuration structs. */
typedef struct JfgB14DragonflyHomeCfg {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    s8 offset_x;                /* 0x10 */
    s8 offset_y;                /* 0x11 */
    s8 offset_z;                /* 0x12 */
    u8 range_xz;                /* 0x13 */
    u8 range_y;                 /* 0x14 */
} JfgB14DragonflyHomeCfg;

STATIC_ASSERT(offsetof(JfgB14DragonflyHomeCfg, offset_x) == 0x10, "JfgB14DragonflyHomeCfg.offset_x mismatch");
STATIC_ASSERT(offsetof(JfgB14DragonflyHomeCfg, range_y) == 0x14, "JfgB14DragonflyHomeCfg.range_y mismatch");

typedef struct JfgB14DragonflyHomeObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgB14DragonflyHomeCfg *cfg; /* 0x68 */
} JfgB14DragonflyHomeObj;

STATIC_ASSERT(offsetof(JfgB14DragonflyHomeObj, pos) == 0x0C, "JfgB14DragonflyHomeObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB14DragonflyHomeObj, cfg) == 0x68, "JfgB14DragonflyHomeObj.cfg mismatch");

typedef struct JfgB14DragonflyState {
    s32 flags_00;               /* 0x00 */
    u8 reserved_04[0x16];       /* 0x04..0x19 */
    u8 mission_id;              /* 0x1A */
    u8 reserved_1B[0x09];       /* 0x1B..0x23 */
    JfgB14DragonflyHomeObj *home_obj; /* 0x24 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_28[0x10];       /* 0x28..0x37 */
#else
    u8 reserved_28[0x0C];
#endif
    Vec3f target_pos;           /* 0x38..0x43 */
    u8 reserved_44[0x64];       /* 0x44..0xA7 */
    s16 wing_tilt_or_flags;     /* 0xA8 */
    s16 wing_phase;             /* 0xAA */
} JfgB14DragonflyState;

STATIC_ASSERT(offsetof(JfgB14DragonflyState, mission_id) == 0x1A, "JfgB14DragonflyState.mission_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14DragonflyState, home_obj) == 0x24, "JfgB14DragonflyState.home_obj mismatch");
STATIC_ASSERT(offsetof(JfgB14DragonflyState, target_pos) == 0x38, "JfgB14DragonflyState.target_pos mismatch");
STATIC_ASSERT(offsetof(JfgB14DragonflyState, wing_tilt_or_flags) == 0xA8, "JfgB14DragonflyState.wing_tilt_or_flags mismatch");
STATIC_ASSERT(offsetof(JfgB14DragonflyState, wing_phase) == 0xAA, "JfgB14DragonflyState.wing_phase mismatch");
#endif

typedef struct JfgB14DragonflyObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgB14DragonflyState *state; /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
#else
    u8 reserved_6C[0x14];
#endif
    s32 anim_mode;              /* 0x84 */
} JfgB14DragonflyObj;

STATIC_ASSERT(offsetof(JfgB14DragonflyObj, pos) == 0x0C, "JfgB14DragonflyObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14DragonflyObj, state) == 0x68, "JfgB14DragonflyObj.state mismatch");
STATIC_ASSERT(offsetof(JfgB14DragonflyObj, anim_mode) == 0x84, "JfgB14DragonflyObj.anim_mode mismatch");
#endif

/* FatBob boss trail ring buffer sample (16 bytes) and shockwave geometry structs. */
typedef struct JfgB14BossTrailSample {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 age_delta;               /* 0x0C */
    u8 reserved_0D[0x03];       /* 0x0D..0x0F */
} JfgB14BossTrailSample;

STATIC_ASSERT(sizeof(JfgB14BossTrailSample) == 0x10, "JfgB14BossTrailSample must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB14BossTrailSample, age_delta) == 0x0C, "JfgB14BossTrailSample.age_delta mismatch");

typedef struct JfgB14ShockwaveTri {
    u8 flags;                   /* 0x00 */
    u8 v_idx[3];                /* 0x01..0x03 */
    s16 u0;                     /* 0x04 */
    s16 v0;                     /* 0x06 */
    s16 u1;                     /* 0x08 */
    s16 v1;                     /* 0x0A */
    s16 u2;                     /* 0x0C */
    s16 v2;                     /* 0x0E */
} JfgB14ShockwaveTri;

STATIC_ASSERT(sizeof(JfgB14ShockwaveTri) == 0x10, "JfgB14ShockwaveTri must be 16 bytes");

typedef struct JfgB14ShockwaveVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgB14ShockwaveVtx;

STATIC_ASSERT(sizeof(JfgB14ShockwaveVtx) == 0x0A, "JfgB14ShockwaveVtx must be 10 bytes");

typedef struct JfgB14ShockwaveState {
    JfgB14ShockwaveTri tris[JFG_B14_FATBOB_SHOCKWAVE_TRIS];     /* 0x000..0x2FF */
    JfgB14ShockwaveVtx verts[JFG_B14_FATBOB_SHOCKWAVE_VERTS];   /* 0x300..0x6E7 */
    u8 reserved_6E8[0x04];      /* 0x6E8..0x6EB */
    s32 radius;                 /* 0x6EC */
    u8 reserved_6F0[0x08];      /* 0x6F0..0x6F7 */
    u8 buf_idx;                 /* 0x6F8 */
    u8 hit_player;              /* 0x6F9 */
} JfgB14ShockwaveState;

STATIC_ASSERT(offsetof(JfgB14ShockwaveState, verts) == 0x300, "JfgB14ShockwaveState.verts mismatch");
STATIC_ASSERT(offsetof(JfgB14ShockwaveState, radius) == 0x6EC, "JfgB14ShockwaveState.radius mismatch");
STATIC_ASSERT(offsetof(JfgB14ShockwaveState, buf_idx) == 0x6F8, "JfgB14ShockwaveState.buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgB14ShockwaveState, hit_player) == 0x6F9, "JfgB14ShockwaveState.hit_player mismatch");

typedef struct JfgB14ShockwaveObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgB14ShockwaveState *state; /* 0x68 */
} JfgB14ShockwaveObj;

STATIC_ASSERT(offsetof(JfgB14ShockwaveObj, pos) == 0x0C, "JfgB14ShockwaveObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB14ShockwaveObj, state) == 0x68, "JfgB14ShockwaveObj.state mismatch");

typedef struct JfgB14ShockwavePlayerHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
} JfgB14ShockwavePlayerHitbox;

STATIC_ASSERT(offsetof(JfgB14ShockwavePlayerHitbox, health) == 0x06, "JfgB14ShockwavePlayerHitbox.health mismatch");

typedef struct JfgB14ShockwavePlayer {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    JfgB14ShockwavePlayerHitbox *hitbox; /* 0x4C */
} JfgB14ShockwavePlayer;

STATIC_ASSERT(offsetof(JfgB14ShockwavePlayer, pos) == 0x0C, "JfgB14ShockwavePlayer.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14ShockwavePlayer, hitbox) == 0x4C, "JfgB14ShockwavePlayer.hitbox mismatch");
#endif

/* Zero-cast ABI helpers for game_api.h signatures and global workspaces. */
static inline void jfgB14EmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    cmd++;
    raw = cmd;
    *dl_cursor = raw;
}

static inline u32 jfgB14Seg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_B14_KSEG0_WRAP_BASE;
}

static inline u32 jfgB14Seg0Word(u32 addr_word) {
    return addr_word + JFG_B14_KSEG0_WRAP_BASE;
}

static inline s32 jfgB14ObjAddrWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgB14MtxFromWord(s32 addr_word) {
    return (OpaquePtr)(uintptr_t)(u32)addr_word;
}

static inline s32 *jfgB14WordToS32Ptr(s32 word) {
    return (s32 *)(uintptr_t)(u32)word;
}

static inline BytePtr *jfgB14WordToBytePtrPtr(s32 word) {
    return (BytePtr *)(uintptr_t)(u32)word;
}

static inline OpaquePtr jfgB14CamPosFromWord(s32 cam_word) {
    JfgB14CameraPosSlice *cam = (JfgB14CameraPosSlice *)(uintptr_t)(u32)cam_word;
    return &cam->pos;
}

static inline const s16 *jfgB14GetReflectPlaneHeights(void) {
    const void *raw = &gMod137_realreflectcreatelist_bss_5;
    return raw;
}

static inline JfgB14ReflectEntry *jfgB14GetReflectEntries(void) {
    void *raw = &gMod137_realreflectcreatelist_bss_4;
    return raw;
}

static inline JfgMtxFixed44 *jfgB14GetReflectProjMtx(s32 buf_idx) {
    void *raw = &gMod137_realreflectcreatelist_bss_1;
    JfgMtxFixed44 *mtxs = raw;
    return &mtxs[buf_idx];
}

static inline Mtx44 *jfgB14Mtx44FromS32Ptr(s32 *words) {
    void *raw = words;
    return raw;
}

static inline const JfgB14FlameColorPair *jfgB14GetFlameColorEntry(u8 idx) {
    /*
     * TODO: gMod137_realreflectcreatelist_data_1 (0x81102F70) is followed at 0x81102F74
     * by a table of { u32 prim_a; u32 prim_b; } pairs for reflected flame color presets.
     */
    const void *raw = &gMod137_realreflectcreatelist_data_1 + 1;
    const JfgB14FlameColorPair *table = raw;
    return &table[idx];
}

static inline u32 jfgB14GetNullTexAddr(void) {
    return (u32)(uintptr_t)&NullTextureOffsets;
}

static inline u32 jfgB14GetNullTexSeg0(void) {
    return jfgB14Seg0Addr(&NullTextureOffsets);
}

static inline u32 jfgB14GetSwPolygonsAddr(void) {
    return (u32)(uintptr_t)&swpolygons;
}

static inline u32 jfgB14GetSwPolygonsExtAddr(void) {
    return (u32)(uintptr_t)&gMainExtData_160;
}

static inline JfgB14TextureDesc *jfgB14GetFatBobTexDesc(void) {
    void *raw = gMod143_fatbobdrawshockwave_bss_13;
    return raw;
}

static inline const JfgB14BossTrailSample *jfgB14GetFatBobTrailSamples(void) {
    const void *raw = &gMod143_fatbobdrawshockwave_bss_1;
    return raw;
}

static inline JfgB14ShockwavePlayer *jfgB14PlayerFromWord(s32 player_word) {
    return (JfgB14ShockwavePlayer *)(uintptr_t)(u32)player_word;
}

static inline s16 **jfgB14BytePtrPtrToS16PtrPtr(BytePtr *cursor) {
    void *raw = cursor;
    return raw;
}

static inline void jfgB14BuildScaleRpyXyzMtx(const JfgB14Transform *src, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)src->rot_x);
    f32 cos_r = Cosf((s32)src->rot_x);
    f32 sin_p = Sinf((u32)(s32)src->rot_y);
    f32 cos_p = Cosf((s32)src->rot_y);
    f32 sin_y = Sinf((u32)(s32)src->rot_z);
    f32 cos_y = Cosf((s32)src->rot_z);
    f32 scale = src->scale;

    out_mtx->m[0][0] = (((sin_y * sin_r) * sin_p) + (cos_y * cos_r)) * scale;
    out_mtx->m[0][1] = (sin_y * cos_p) * scale;
    out_mtx->m[0][2] = (((sin_y * cos_r) * sin_p) - (sin_r * cos_y)) * scale;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = (((sin_r * cos_y) * sin_p) - (sin_y * cos_r)) * scale;
    out_mtx->m[1][1] = (cos_y * cos_p) * scale;
    out_mtx->m[1][2] = (((cos_y * cos_r) * sin_p) + (sin_y * sin_r)) * scale;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = (sin_r * cos_p) * scale;
    out_mtx->m[2][1] = (-sin_p) * scale;
    out_mtx->m[2][2] = (cos_p * cos_r) * scale;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = src->pos.x;
    out_mtx->m[3][1] = src->pos.y;
    out_mtx->m[3][2] = src->pos.z;
    out_mtx->m[3][3] = 1.0f;
}

static inline void jfgB14BuildXyzYprSclMtx(const JfgB14Transform *src, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)src->rot_x);
    f32 cos_r = Cosf((s32)src->rot_x);
    f32 sin_p = Sinf((u32)(s32)src->rot_y);
    f32 cos_p = Cosf((s32)src->rot_y);
    f32 sin_y = Sinf((u32)(s32)src->rot_z);
    f32 cos_y = Cosf((s32)src->rot_z);
    f32 neg_cp = -cos_p;
    f32 scale = src->scale;

    out_mtx->m[0][0] = ((cos_r * cos_y) - ((sin_r * sin_p) * sin_y)) * scale;
    out_mtx->m[0][1] = ((cos_r * sin_y) + ((sin_r * sin_p) * cos_y)) * scale;
    out_mtx->m[0][2] = (sin_r * neg_cp) * scale;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = (neg_cp * sin_y) * scale;
    out_mtx->m[1][1] = (cos_p * cos_y) * scale;
    out_mtx->m[1][2] = sin_p * scale;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = ((sin_r * cos_y) + ((cos_r * sin_p) * sin_y)) * scale;
    out_mtx->m[2][1] = ((sin_r * sin_y) - ((cos_r * sin_p) * cos_y)) * scale;
    out_mtx->m[2][2] = (cos_r * cos_p) * scale;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] =
        ((src->pos.x * out_mtx->m[0][0]) + (src->pos.y * out_mtx->m[1][0])) +
        (src->pos.z * out_mtx->m[2][0]);
    out_mtx->m[3][1] =
        ((src->pos.x * out_mtx->m[0][1]) + (src->pos.y * out_mtx->m[1][1])) +
        (src->pos.z * out_mtx->m[2][1]);
    out_mtx->m[3][2] =
        ((src->pos.x * out_mtx->m[0][2]) + (src->pos.y * out_mtx->m[1][2])) +
        (src->pos.z * out_mtx->m[2][2]);
    out_mtx->m[3][3] = 1.0f;
}

static inline void jfgB14YawMtx(s32 angle, Mtx44 *mtx) {
    f32 sin_val = Sinf((u32)angle);
    f32 cos_val = Cosf(angle);
    f32 r0_x = mtx->m[0][0];
    f32 r0_y = mtx->m[0][1];
    f32 r0_z = mtx->m[0][2];
    f32 r2_x = mtx->m[2][0];
    f32 r2_y = mtx->m[2][1];
    f32 r2_z = mtx->m[2][2];

    mtx->m[0][0] = (r0_x * cos_val) - (r2_x * sin_val);
    mtx->m[0][1] = (r0_y * cos_val) - (r2_y * sin_val);
    mtx->m[0][2] = (r0_z * cos_val) - (r2_z * sin_val);

    mtx->m[2][0] = (r2_x * cos_val) + (r0_x * sin_val);
    mtx->m[2][1] = (r2_y * cos_val) + (r0_y * sin_val);
    mtx->m[2][2] = (r2_z * cos_val) + (r0_z * sin_val);
}

static inline void jfgB14PrintObject(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 vtx_cursor_word,
    OpaquePtr obj_raw
) {
    OpaquePtr mtx_opaque = mtx_cursor;
    BytePtr *mtx_ptr = mtx_opaque;

    objPrintObject(dl_cursor, mtx_ptr, jfgB14WordToBytePtrPtr(vtx_cursor_word), obj_raw);
}

static inline void jfgB14DrawTracer(
    BytePtr *dl_cursor,
    s32 vtx_cursor_word,
    Wave8ModsObjectsJfgB14ModelInst *model_inst,
    JfgB14TracerState *tracer_state,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 width,
    s32 color_word
) {
    OpaquePtr start_opaque = start_pos;
    OpaquePtr end_opaque = end_pos;
    OpaquePtr state_opaque = tracer_state;

    (void)objDrawTracer(
        dl_cursor,
        jfgB14WordToBytePtrPtr(vtx_cursor_word),
        (s32)(intptr_t)model_inst,
        state_opaque,
        start_opaque,
        end_opaque,
        width,
        -1,
        color_word,
        JFG_B14_TRACER_FLAGS
    );
}

static inline void jfgB14DrawSpriteDirect(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 vtx_cursor_word,
    OpaquePtr sprite_raw,
    s16 pos_x,
    s16 pos_y,
    s16 pos_z,
    s16 rot_z,
    f32 scale
) {
    camDoSpriteDirect(
        dl_cursor,
        mtx_cursor,
        jfgB14WordToBytePtrPtr(vtx_cursor_word),
        (s32)(intptr_t)sprite_raw,
        pos_x,
        pos_y,
        pos_z,
        rot_z,
        scale,
        0,
        JFG_B14_FLAME_SPR_FLAGS,
        JFG_B14_FLAME_SPR_ALPHA
    );
}

static inline void jfgB14DrawFlamethrower(
    OpaquePtr obj_raw,
    JfgB14FlamethrowerState *flame_state,
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 vtx_cursor_word
) {
    flamethrowerDraw(
        obj_raw,
        flame_state,
        dl_cursor,
        mtx_cursor,
        jfgB14WordToS32Ptr(vtx_cursor_word)
    );
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B14_H */
