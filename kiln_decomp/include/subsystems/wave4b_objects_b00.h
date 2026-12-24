#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B00_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B00_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/objects/anim_events.c, anim_events_ext.c, and anim_events_extra.c
 * (batch wave4b_objects_b00).
 */

/* Object type IDs referenced in anim_events, anim_events_ext, and anim_events_extra. */
#define JFG_OBJ_TYPE_PLAYER         1
#define JFG_OBJ_TYPE_SIDEKICK       2
#define JFG_OBJ_TYPE_DOOR           7
#define JFG_OBJ_TYPE_EXIT           8
#define JFG_OBJ_TYPE_FOG_TRIGGER    9
#define JFG_OBJ_TYPE_SKY            10
#define JFG_OBJ_TYPE_EFFECTBOX      31
#define JFG_OBJ_TYPE_RANGETRIGGER   33
#define JFG_OBJ_TYPE_ANIM           34
#define JFG_OBJ_TYPE_TEXSCROLL      35
#define JFG_OBJ_TYPE_EXPSPRITE      38
#define JFG_OBJ_TYPE_EXPLOSION      39
#define JFG_OBJ_TYPE_SHOCKWAVE      40
#define JFG_OBJ_TYPE_ANIMOBJ_A      46
#define JFG_OBJ_TYPE_ANIMOBJ_B      47
#define JFG_OBJ_TYPE_ANIMOBJ_C      50
#define JFG_OBJ_TYPE_ANIMPLAYER     51
#define JFG_OBJ_TYPE_ANIMTRIGGER    52
#define JFG_OBJ_TYPE_SPRANIM        57
#define JFG_OBJ_TYPE_SPRANIM_ONCE   62
#define JFG_OBJ_TYPE_SEVERED_LIMB   64
#define JFG_OBJ_TYPE_DOOR_SWITCH    67
#define JFG_OBJ_TYPE_DROPLET        73
#define JFG_OBJ_TYPE_SPLASH         74
#define JFG_OBJ_TYPE_WATERBUBBLE    75
#define JFG_OBJ_TYPE_SHOT_4E        0x4E
#define JFG_OBJ_TYPE_INVISIBILITY   80
#define JFG_OBJ_TYPE_SHOT_72        0x72
#define JFG_OBJ_TYPE_ELEVATED_7A    0x7A
#define JFG_OBJ_TYPE_OVERLAY_81     0x81
#define JFG_OBJ_TYPE_ANIMDROID      147

/* Render dispatch modes in JfgAnimObjectDef::render_mode. */
typedef enum JfgObjRenderMode {
    JFG_OBJ_RENDER_MODEL    = 0,
    JFG_OBJ_RENDER_HELPER15 = 1,
    JFG_OBJ_RENDER_CUSTOM   = 4
} JfgObjRenderMode;

/* Object definition flags & texture scroll constants. */
#define JFG_OBJ_DEF_FLAG_TRANSLUCENT 0x0001U
#define JFG_OBJ_TEXSCROLL_ALL_PARTS  0xFFU
#define JFG_OBJ_TEX_FIXED_SHIFT      5
#define JFG_OBJ_PLAYER_TIMER_RESET   0x1E
#define JFG_OBJ_ELEVATED_Y_OFFSET    40.0f
#define JFG_OBJ_VIEW_NORMAL_SCALE    (-8192.0f)

/* Engine debug state phases stored in gEngineDataVar_245 / gEngineDataVar_248. */
#define JFG_ENGINE_PHASE_OBJ_UPDATE  3
#define JFG_ENGINE_STATE_ACTIVE      1
#define JFG_ENGINE_STATE_DONE        4

/* Player state block accessed when obj->obj_type == JFG_OBJ_TYPE_PLAYER (at obj->player_state). */
typedef struct JfgAnimPlayerState {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    f32 scale_factor;           /* 0x48 */
    u8 reserved_4C[0xF4];       /* 0x4C..0x13F */
    s16 tumble_rot_x;           /* 0x140 */
    s16 tumble_rot_z;           /* 0x142 */
    s16 tumble_rot_y;           /* 0x144 */
    u8 reserved_146[0x51];      /* 0x146..0x196 */
    s8 render_timer_197;        /* 0x197 */
} JfgAnimPlayerState;

STATIC_ASSERT(offsetof(JfgAnimPlayerState, scale_factor) == 0x48, "JfgAnimPlayerState.scale_factor offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerState, tumble_rot_x) == 0x140, "JfgAnimPlayerState.tumble_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerState, tumble_rot_z) == 0x142, "JfgAnimPlayerState.tumble_rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerState, tumble_rot_y) == 0x144, "JfgAnimPlayerState.tumble_rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerState, render_timer_197) == 0x197, "JfgAnimPlayerState.render_timer_197 offset mismatch");

/* Texture descriptor header used for S10.5 UV wrap bounds in objScrollTexture. */
typedef struct JfgTexScrollHeader {
    u8 width_units;             /* 0x00 */
    u8 height_units;            /* 0x01 */
    u8 reserved_02[6];          /* 0x02..0x07 */
} JfgTexScrollHeader;

STATIC_ASSERT(sizeof(JfgTexScrollHeader) == 8, "JfgTexScrollHeader must be 8 bytes");

/* Texture table slot inside JfgModelData::textures (8 bytes per entry on N64). */
typedef struct JfgTexSlot {
    JfgTexScrollHeader *tex;    /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTexSlot) == 8, "JfgTexSlot must be 8 bytes");
#endif

/* Model triangle UV record (16 bytes per triangle in JfgModelData::tris). */
typedef struct Wave4bObjectsJfgModelTri {
    u8 reserved_00[4];          /* 0x00..0x03 */
    s16 u0;                     /* 0x04 */
    s16 v0;                     /* 0x06 */
    s16 u1;                     /* 0x08 */
    s16 v1;                     /* 0x0A */
    s16 u2;                     /* 0x0C */
    s16 v2;                     /* 0x0E */
} Wave4bObjectsJfgModelTri;

STATIC_ASSERT(sizeof(Wave4bObjectsJfgModelTri) == 0x10, "JfgModelTri must be 16 bytes");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelTri, u0) == 0x04, "JfgModelTri.u0 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelTri, v0) == 0x06, "JfgModelTri.v0 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelTri, u1) == 0x08, "JfgModelTri.u1 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelTri, v1) == 0x0A, "JfgModelTri.v1 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelTri, u2) == 0x0C, "JfgModelTri.u2 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelTri, v2) == 0x0E, "JfgModelTri.v2 offset mismatch");

/* Model texture batch entry (16 bytes per batch; batches[i + 1].tri_start is end index). */
typedef struct Wave4bObjectsJfgModelBatch {
    u8 tex_idx;                 /* 0x00 */
    u8 reserved_01[7];          /* 0x01..0x07 */
    s16 tri_start;              /* 0x08 */
    u8 reserved_0A[6];          /* 0x0A..0x0F */
} Wave4bObjectsJfgModelBatch;

STATIC_ASSERT(sizeof(Wave4bObjectsJfgModelBatch) == 0x10, "JfgModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelBatch, tri_start) == 0x08, "JfgModelBatch.tri_start offset mismatch");

/* Model geometry header pointed to by JfgModelRef::model. */
typedef struct Wave4bObjectsJfgModelData {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    u8 num_textures;            /* 0x10 */
    u8 reserved_11[0x05];       /* 0x11..0x15 */
    s16 num_batches;            /* 0x16 */
    JfgTexSlot *textures;       /* 0x18 */
    u32 reserved_1C;            /* 0x1C */
    Wave4bObjectsJfgModelTri *tris;          /* 0x20 */
    Wave4bObjectsJfgModelBatch *batches;     /* 0x24 */
} Wave4bObjectsJfgModelData;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelData, num_textures) == 0x10, "JfgModelData.num_textures offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelData, num_batches) == 0x16, "JfgModelData.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelData, textures) == 0x18, "JfgModelData.textures offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelData, tris) == 0x20, "JfgModelData.tris offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgModelData, batches) == 0x24, "JfgModelData.batches offset mismatch");
#endif

/* Wrapper node in JfgAnimObject::part_slots[i]. */
typedef struct JfgModelRef {
    Wave4bObjectsJfgModelData *model;        /* 0x00 */
} JfgModelRef;

/* Object definition header pointed to by JfgAnimObject::def (at +0x40). */
typedef struct JfgAnimObjectDef {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    s32 debug_info_04;          /* 0x04 */
    u8 reserved_08[0x0C];       /* 0x08..0x13 */
    u16 flags_14;               /* 0x14 */
    u8 reserved_16[0x08];       /* 0x16..0x1D */
    s8 render_mode;             /* 0x1E */
    s8 part_count;              /* 0x1F */
    u8 reserved_20[0x82];       /* 0x20..0xA1 */
    u8 scroll_tex_idx;          /* 0xA2 */
    u8 scroll_part_idx;         /* 0xA3 */
    s8 scroll_u_speed;          /* 0xA4 */
    s8 scroll_v_speed;          /* 0xA5 */
    u8 reserved_A6[0x2E];       /* 0xA6..0xD3 */
    OpaquePtr anim_events_D4;   /* 0xD4 */
} JfgAnimObjectDef;

STATIC_ASSERT(offsetof(JfgAnimObjectDef, debug_info_04) == 0x04, "JfgAnimObjectDef.debug_info_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, flags_14) == 0x14, "JfgAnimObjectDef.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, render_mode) == 0x1E, "JfgAnimObjectDef.render_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, part_count) == 0x1F, "JfgAnimObjectDef.part_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, scroll_tex_idx) == 0xA2, "JfgAnimObjectDef.scroll_tex_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, scroll_part_idx) == 0xA3, "JfgAnimObjectDef.scroll_part_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, scroll_u_speed) == 0xA4, "JfgAnimObjectDef.scroll_u_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObjectDef, scroll_v_speed) == 0xA5, "JfgAnimObjectDef.scroll_v_speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimObjectDef, anim_events_D4) == 0xD4, "JfgAnimObjectDef.anim_events_D4 offset mismatch");
#endif

/* Object instance layout shared across anim_events.c and anim_events_extra.c. */
typedef struct JfgAnimObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x18];       /* 0x18..0x2F */
    f32 sort_z;                 /* 0x30 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgAnimObjectDef *def;      /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    u8 reserved_4C[0x1C];       /* 0x4C..0x67 */
    JfgAnimPlayerState *player_state; /* 0x68 */
    JfgModelRef **part_slots;   /* 0x6C */
    u8 reserved_70[0x0C];       /* 0x70..0x7B */
    OpaquePtr link_7C;          /* 0x7C */
} JfgAnimObject;

STATIC_ASSERT(offsetof(JfgAnimObject, pos) == 0x0C, "JfgAnimObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObject, sort_z) == 0x30, "JfgAnimObject.sort_z offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObject, def) == 0x40, "JfgAnimObject.def offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimObject, obj_type) == 0x48, "JfgAnimObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObject, player_state) == 0x68, "JfgAnimObject.player_state offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObject, part_slots) == 0x6C, "JfgAnimObject.part_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimObject, link_7C) == 0x7C, "JfgAnimObject.link_7C offset mismatch");
#endif

/* Clean ABI adapters for game_api.h signatures and global arrays. */
static inline JfgAnimObject *jfgAnimObjFromWordPtr(s32 *obj_raw) {
    return (JfgAnimObject *)(OpaquePtr)obj_raw;
}

static inline JfgAnimObject **jfgAnimGetObjList(void) {
    return (JfgAnimObject **)(OpaquePtr)ObjList;
}

static inline Vec3s *jfgAnimGetViewNormalVec(void) {
    return (Vec3s *)(OpaquePtr)&gEngineStateVar_100;
}

static inline BytePtr *jfgAnimObjAsBytePtrArr(OpaquePtr obj) {
    return (BytePtr *)obj;
}

static inline s32 *jfgAnimU32AsS32WordPtr(u32 *val) {
    return (s32 *)(OpaquePtr)val;
}

static inline f32 jfgAnimOpaqueAsF32Bits(OpaquePtr ptr) {
    return (f32)(uintptr_t)ptr;
}

static inline f32 jfgAnimU32VarAsF32Bits(u32 *val) {
    return (f32)(uintptr_t)val;
}

static inline s32 jfgAnimBytePtrArrAsS32(BytePtr *list) {
    return (s32)(intptr_t)list;
}

static inline s32 jfgAnimBytePtrAsS32(BytePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 jfgAnimOpaqueAsS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 jfgAnimS32ArrElemAsS32(const s32 *elem) {
    return (s32)(intptr_t)elem;
}

static inline u32 jfgAnimWordPtrAsU32(s32 *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgAnimWordPtrAsS32(s32 *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s16 jfgAnimWordPtrAsS16(s32 *ptr) {
    return (s16)(intptr_t)ptr;
}

static inline s16 *jfgAnimWordPtrAsS16Arr(s32 *ptr) {
    return (s16 *)(OpaquePtr)ptr;
}

static inline BytePtr jfgAnimWordPtrAsBytes(s32 *ptr) {
    return (BytePtr)(OpaquePtr)ptr;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B00_H */
