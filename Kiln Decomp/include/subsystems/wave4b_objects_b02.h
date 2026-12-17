#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B02_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b08.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/objects/animation.c and src/game/objects/animation_ext.c
 * (batch wave4b_objects_b02).
 */

/* KSEG0 base and Fast3D / Rare microcode display-list commands. */
#define JFG_ANIM_KSEG0_BASE            0x80000000U
#define JFG_ANIM_GFX_MTX_LOAD          0x01010040U
#define JFG_ANIM_GFX_MTX_CONE_LOAD     0x01810040U
#define JFG_ANIM_GFX_SHARD_SETUP       0x02000050U
#define JFG_ANIM_SHARD_SETUP_SEG       0x000A0838U
#define JFG_ANIM_GFX_VTX_OP            0x04000000U
#define JFG_ANIM_GFX_VTX_TRACER        0x04000030U
#define JFG_ANIM_GFX_TRI_OP            0x05000000U
#define JFG_ANIM_GFX_TRI_TRACER        0x05110020U
#define JFG_ANIM_GFX_DL_OP             0x06000000U
#define JFG_ANIM_GFX_MODELDL           0xBF000000U
#define JFG_ANIM_GFX_SETFOGCOLOR       0xF8000000U
#define JFG_ANIM_GFX_SETPRIMCOLOR      0xFA000000U
#define JFG_ANIM_GFX_SETENVCOLOR       0xFB000000U
#define JFG_ANIM_GFX_FOG_POS_CMD       0xBC000008U

/* Color, alpha, and render-flag constants. */
#define JFG_ANIM_ALPHA_OPAQUE          0xFFU
#define JFG_ANIM_WHITE_RGBA            0xFFFFFFFFU
#define JFG_ANIM_WHITE_TRANSP_RGBA     0xFFFFFF00U
#define JFG_ANIM_SIMPLE_SKIP_COL_MASK  0x240
#define JFG_ANIM_SIMPLE_XLU_FLAG       0x4
#define JFG_ANIM_TRACER_TEX_FLAGS      0x6
#define JFG_ANIM_TRACER_NEAR_Z         (-10.0f)
#define JFG_ANIM_LINE_DEFAULT_COLOR    0x13U

/* Effect / flash / cone rendering constants. */
#define JFG_ANIM_OBJ_TYPE_PLAYER       1
#define JFG_ANIM_OBJ_TYPE_RIGGED       0x18
#define JFG_ANIM_OBJ_TYPE_MUZZLE_FX    0x33
#define JFG_ANIM_OBJ_TYPE_SPECIAL_82   0x82
#define JFG_ANIM_PLAYER_CHAR_MASK      3
#define JFG_ANIM_PLAYER_FLAG_DRAW_FX   0x02000000U
#define JFG_ANIM_EFFECT_MAX_PARTS      3
#define JFG_ANIM_EFFECT_TEX_FLAGS      0x16
#define JFG_ANIM_MAX_CONES             4
#define JFG_ANIM_CONE_TEX_MODE         6
#define JFG_ANIM_MUZZLE_ROT_Y          0x4000
#define JFG_ANIM_EFFECT_SCALE_NUM      100.0f
#define JFG_ANIM_FLASH_FOG_DEFAULT     0x05000500U
#define JFG_ANIM_FOG_SCALE_BASE        0x1F400
#define JFG_ANIM_FLASH_RESET_R         0xFFU
#define JFG_ANIM_FLASH_RESET_G         0x32U
#define JFG_ANIM_FLASH_RESET_B         0x32U

/* Shard cluster and severed limb state (obj->state at +0x68). */
typedef struct JfgAnimShardLimbState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u32 dl_primary;             /* 0x0C */
    u32 dl_translucent;         /* 0x10 */
    u8 reserved_14[0x08];       /* 0x14..0x1B */
    u8 use_setup_cmd;           /* 0x1C */
} JfgAnimShardLimbState;

STATIC_ASSERT(offsetof(JfgAnimShardLimbState, dl_primary) == 0x0C, "JfgAnimShardLimbState.dl_primary offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShardLimbState, dl_translucent) == 0x10, "JfgAnimShardLimbState.dl_translucent offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShardLimbState, use_setup_cmd) == 0x1C, "JfgAnimShardLimbState.use_setup_cmd offset mismatch");

/* Shard cluster / severed limb object instance. */
typedef struct JfgAnimShardLimbObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x21];       /* 0x18..0x38 */
    u8 alpha;                   /* 0x39 */
    u8 reserved_3A[0x2E];       /* 0x3A..0x67 */
    JfgAnimShardLimbState *state; /* 0x68 */
} JfgAnimShardLimbObj;

STATIC_ASSERT(offsetof(JfgAnimShardLimbObj, pos) == 0x0C, "JfgAnimShardLimbObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShardLimbObj, alpha) == 0x39, "JfgAnimShardLimbObj.alpha offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimShardLimbObj, state) == 0x68, "JfgAnimShardLimbObj.state offset mismatch");
#endif

/* 10-byte vertex emitted by objDrawTracer. */
typedef struct JfgAnimTracerVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgAnimTracerVertex;

STATIC_ASSERT(sizeof(JfgAnimTracerVertex) == 10, "JfgAnimTracerVertex must be 10 bytes");

/* 3D line object state (obj->state at +0x68 in objects_helper_14). */
typedef struct JfgAnimLineState {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    Vec3f start;                /* 0x04 */
} JfgAnimLineState;

STATIC_ASSERT(offsetof(JfgAnimLineState, start) == 0x04, "JfgAnimLineState.start offset mismatch");

/* 3D line object passed to objects_helper_14. */
typedef struct JfgAnimLineObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgAnimLineState *state;    /* 0x68 */
} JfgAnimLineObj;

STATIC_ASSERT(offsetof(JfgAnimLineObj, pos) == 0x0C, "JfgAnimLineObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimLineObj, state) == 0x68, "JfgAnimLineObj.state offset mismatch");
#endif

/* 6-byte character rotation offset entry in gEngineDataVar_57. */
typedef struct JfgAnimCharRotEntry {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
} JfgAnimCharRotEntry;

STATIC_ASSERT(sizeof(JfgAnimCharRotEntry) == 6, "JfgAnimCharRotEntry must be 6 bytes");

/* Transform block passed to mathRpyXyzMtx. */
typedef struct JfgAnimTransform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 pad_06;                 /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
} JfgAnimTransform;

STATIC_ASSERT(offsetof(JfgAnimTransform, scale) == 0x08, "JfgAnimTransform.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimTransform, pos) == 0x0C, "JfgAnimTransform.pos offset mismatch");

/* 16-byte muzzle/jetpack effect mesh entry in gEngineDataVar_54..56. */
typedef struct JfgAnimEffectsPartEntry {
    u32 vtx_offset;             /* 0x00 */
    u32 tri_offset;             /* 0x04 */
    f32 scale;                  /* 0x08 */
    u8 vtx_count;               /* 0x0C */
    u8 tri_count;               /* 0x0D */
    u8 tex_idx;                 /* 0x0E */
    u8 pad_0F;                  /* 0x0F */
} JfgAnimEffectsPartEntry;

STATIC_ASSERT(sizeof(JfgAnimEffectsPartEntry) == 0x10, "JfgAnimEffectsPartEntry must be 16 bytes");

/* Target sub-object at target_obj->sub_60 (+0x60). */
typedef struct JfgAnimTargetSub60 {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    s32 active_flag;            /* 0x04 */
} JfgAnimTargetSub60;

STATIC_ASSERT(offsetof(JfgAnimTargetSub60, active_flag) == 0x04, "JfgAnimTargetSub60.active_flag offset mismatch");

/* Character profile slice returned by mainGetGameCharacter. */
typedef struct JfgAnimCharProfile {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    u8 char_slot_byte;          /* 0x70 */
} JfgAnimCharProfile;

STATIC_ASSERT(offsetof(JfgAnimCharProfile, char_slot_byte) == 0x70, "JfgAnimCharProfile.char_slot_byte offset mismatch");

/* Auxiliary state referenced by player_ctrl->aux_560->state in effect case 4. */
typedef struct JfgAnimAuxState4 {
    u8 reserved_00[0xA58];      /* 0x000..0xA57 */
    f32 scale_a;                /* 0xA58 */
    f32 scale_b;                /* 0xA5C */
    u8 reserved_A60[0x21];      /* 0xA60..0xA80 */
    u8 alpha;                   /* 0xA81 */
} JfgAnimAuxState4;

STATIC_ASSERT(offsetof(JfgAnimAuxState4, scale_a) == 0xA58, "JfgAnimAuxState4.scale_a offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimAuxState4, scale_b) == 0xA5C, "JfgAnimAuxState4.scale_b offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimAuxState4, alpha) == 0xA81, "JfgAnimAuxState4.alpha offset mismatch");

typedef struct JfgAnimAuxObj4 {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgAnimAuxState4 *state;    /* 0x68 */
} JfgAnimAuxObj4;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimAuxObj4, state) == 0x68, "JfgAnimAuxObj4.state offset mismatch");
#endif

/* Player controller state slice used by objects_helper_17 and objDrawPlayerEffects. */
typedef struct JfgAnimPlayerCtrlState {
    s8 player_idx;              /* 0x000 */
    s8 character_id;            /* 0x001 */
    u8 reserved_002[0x76];      /* 0x002..0x077 */
    Mtx44 model_mtx_78;         /* 0x078..0x0B7 */
    u8 reserved_0B8[0x142];     /* 0x0B8..0x1F9 */
    u8 override_char_flag_1FA;  /* 0x1FA */
    u8 reserved_1FB[0x345];     /* 0x1FB..0x53F */
    u32 flags_540;              /* 0x540 */
    Vec3f muzzle_offset_544;    /* 0x544..0x54F */
    OpaquePtr aux_550;          /* 0x550 */
    u8 reserved_554[0x0C];      /* 0x554..0x55F */
    JfgAnimAuxObj4 *aux_560;    /* 0x560 */
    u8 reserved_564[0x34];      /* 0x564..0x597 */
    OpaquePtr cone_ptrs[JFG_ANIM_MAX_CONES];      /* 0x598..0x5A7 */
    s8 cone_rand_phase[JFG_ANIM_MAX_CONES];       /* 0x5A8..0x5AB */
    u8 cone_timer[JFG_ANIM_MAX_CONES];            /* 0x5AC..0x5AF */
    s8 cone_attach_idx[JFG_ANIM_MAX_CONES];       /* 0x5B0..0x5B3 */
    s8 cone_bone_idx[JFG_ANIM_MAX_CONES];         /* 0x5B4..0x5B7 */
    s8 cone_flags[JFG_ANIM_MAX_CONES];            /* 0x5B8..0x5BB */
} JfgAnimPlayerCtrlState;

STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, character_id) == 0x001, "JfgAnimPlayerCtrlState.character_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, model_mtx_78) == 0x078, "JfgAnimPlayerCtrlState.model_mtx_78 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, override_char_flag_1FA) == 0x1FA, "JfgAnimPlayerCtrlState.override_char_flag_1FA offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, flags_540) == 0x540, "JfgAnimPlayerCtrlState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, muzzle_offset_544) == 0x544, "JfgAnimPlayerCtrlState.muzzle_offset_544 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, aux_550) == 0x550, "JfgAnimPlayerCtrlState.aux_550 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, aux_560) == 0x560, "JfgAnimPlayerCtrlState.aux_560 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, cone_ptrs) == 0x598, "JfgAnimPlayerCtrlState.cone_ptrs offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, cone_timer) == 0x5AC, "JfgAnimPlayerCtrlState.cone_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, cone_attach_idx) == 0x5B0, "JfgAnimPlayerCtrlState.cone_attach_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerCtrlState, cone_bone_idx) == 0x5B4, "JfgAnimPlayerCtrlState.cone_bone_idx offset mismatch");
#endif

/* Model attachment point and model slot layout. */
typedef struct JfgAnimAttachPoint {
    u16 vtx_idx;                /* 0x00 */
    u16 bone_idx;               /* 0x02 */
} JfgAnimAttachPoint;

STATIC_ASSERT(sizeof(JfgAnimAttachPoint) == 4, "JfgAnimAttachPoint must be 4 bytes");

typedef struct JfgAnimModel {
    u8 reserved_00[0x2D];       /* 0x00..0x2C */
    u8 attach_count;            /* 0x2D */
    u8 reserved_2E[0x02];       /* 0x2E..0x2F */
    JfgAnimAttachPoint *attach_points; /* 0x30 */
} JfgAnimModel;

STATIC_ASSERT(offsetof(JfgAnimModel, attach_count) == 0x2D, "JfgAnimModel.attach_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimModel, attach_points) == 0x30, "JfgAnimModel.attach_points offset mismatch");
#endif

typedef struct JfgAnimModelSlot {
    JfgAnimModel *model;        /* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 slot_dirty_0A;                 /* 0x0A */
    s8 mtx_slot_0B;             /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    JfgMtx44Cols *mtx_arrays_10[4]; /* 0x10..0x1F */
    u8 reserved_20[0x48];       /* 0x20..0x67 */
    Vec3f *attach_positions_68; /* 0x68 */
} JfgAnimModelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimModelSlot, slot_dirty_0A) == 0x0A, "JfgAnimModelSlot.slot_dirty_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimModelSlot, mtx_slot_0B) == 0x0B, "JfgAnimModelSlot.mtx_slot_0B offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimModelSlot, mtx_arrays_10) == 0x10, "JfgAnimModelSlot.mtx_arrays_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimModelSlot, attach_positions_68) == 0x68, "JfgAnimModelSlot.attach_positions_68 offset mismatch");
#endif

/* Sub-state chain used when target_obj->obj_type == 0x18. */
typedef struct JfgAnimTargetSub18State {
    u8 reserved_00[0x02];       /* 0x00..0x01 */
    u8 scale_denom;             /* 0x02 */
} JfgAnimTargetSub18State;

typedef struct JfgAnimTargetSub18Obj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgAnimTargetSub18State *state; /* 0x68 */
} JfgAnimTargetSub18Obj;

typedef struct JfgAnimTargetState18 {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    JfgAnimTargetSub18Obj *sub_24; /* 0x24 */
    u8 reserved_28[0x7C];       /* 0x28..0xA3 */
    u16 flash_mask_A4;          /* 0xA4 */
} JfgAnimTargetState18;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimTargetState18, sub_24) == 0x24, "JfgAnimTargetState18.sub_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimTargetState18, flash_mask_A4) == 0xA4, "JfgAnimTargetState18.flash_mask_A4 offset mismatch");
#endif

/* Target object referenced by effects objects (and directly by objects_helper_18). */
typedef struct JfgAnimTargetObj {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x16];       /* 0x4A..0x5F */
    JfgAnimTargetSub60 *sub_60; /* 0x60 */
    u8 reserved_64[0x04];       /* 0x64..0x67 */
    OpaquePtr state_68;         /* 0x68 */
    JfgAnimModelSlot **models;  /* 0x6C */
} JfgAnimTargetObj;

STATIC_ASSERT(offsetof(JfgAnimTargetObj, obj_type) == 0x48, "JfgAnimTargetObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimTargetObj, sub_60) == 0x60, "JfgAnimTargetObj.sub_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimTargetObj, state_68) == 0x68, "JfgAnimTargetObj.state_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimTargetObj, models) == 0x6C, "JfgAnimTargetObj.models offset mismatch");
#endif

/* Effects object state and object layout passed to objects_helper_17. */
typedef struct JfgAnimEffectsObjState {
    u8 attach_idx;              /* 0x00 */
    u8 effect_kind;             /* 0x01 */
} JfgAnimEffectsObjState;

typedef struct JfgAnimEffectsObj {
    u8 reserved_00[0x3A];       /* 0x00..0x39 */
    s8 model_idx;               /* 0x3A */
    u8 reserved_3B[0x2D];       /* 0x3B..0x67 */
    JfgAnimEffectsObjState *state; /* 0x68 */
    OpaquePtr *textures;        /* 0x6C */
    u8 reserved_70[0x18];       /* 0x70..0x87 */
    JfgAnimTargetObj *target_obj; /* 0x88 */
    s32 free_on_draw;           /* 0x8C */
} JfgAnimEffectsObj;

STATIC_ASSERT(offsetof(JfgAnimEffectsObj, model_idx) == 0x3A, "JfgAnimEffectsObj.model_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimEffectsObj, state) == 0x68, "JfgAnimEffectsObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimEffectsObj, textures) == 0x6C, "JfgAnimEffectsObj.textures offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimEffectsObj, target_obj) == 0x88, "JfgAnimEffectsObj.target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimEffectsObj, free_on_draw) == 0x8C, "JfgAnimEffectsObj.free_on_draw offset mismatch");
#endif

/* Player effects object layout passed to objDrawPlayerEffects. */
typedef struct JfgAnimPlayerEffectsObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgAnimPlayerCtrlState *state; /* 0x68 */
    JfgAnimModelSlot **models;  /* 0x6C */
} JfgAnimPlayerEffectsObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimPlayerEffectsObj, state) == 0x68, "JfgAnimPlayerEffectsObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimPlayerEffectsObj, models) == 0x6C, "JfgAnimPlayerEffectsObj.models offset mismatch");
#endif

/* Zero-cast ABI adapters and display-list helpers. */
static inline BytePtr *jfgAnimGlobalGfxCursor(void) {
    return (BytePtr *)(void *)&gEngineStateVar_80;
}

static inline s32 *jfgAnimGlobalMtxCursor(void) {
    return (s32 *)(void *)&gEngineStateVar_81;
}

static inline void jfgAnimEmitGlobalGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)gEngineStateVar_80;
    gEngineStateVar_80 += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgAnimEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgAnimKseg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_ANIM_KSEG0_BASE;
}

static inline u32 jfgAnimKseg0FromU32(u32 addr_word) {
    return addr_word + JFG_ANIM_KSEG0_BASE;
}

static inline s32 jfgAnimOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgAnimWordToOpaque(s32 word) {
    return (OpaquePtr)(uintptr_t)(u32)word;
}

static inline s32 *jfgAnimOpaqueToWordArr(OpaquePtr ptr) {
    return (s32 *)(void *)ptr;
}

static inline s32 *jfgAnimByteCursorToWordArr(BytePtr *cursor) {
    return (s32 *)(void *)cursor;
}

static inline f32 jfgAnimBitsS32ToF32(s32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 jfgAnimF32ToS32Bits(f32 val) {
    s32 out = 0;
    memcpy(&out, &val, sizeof(out));
    return out;
}

static inline f32 jfgAnimOpaqueToF32Bits(OpaquePtr ptr) {
    u32 bits = (u32)(uintptr_t)ptr;
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline const JfgAnimCharRotEntry *jfgAnimCharRotTable(void) {
    return (const JfgAnimCharRotEntry *)(const void *)&gEngineDataVar_57;
}

static inline const JfgAnimEffectsPartEntry *jfgAnimEffectsTable54(void) {
    return (const JfgAnimEffectsPartEntry *)(const void *)&gEngineDataVar_54;
}

static inline const JfgAnimEffectsPartEntry *jfgAnimEffectsTable55(void) {
    return (const JfgAnimEffectsPartEntry *)(const void *)&gEngineDataVar_55;
}

static inline const JfgAnimEffectsPartEntry *jfgAnimEffectsTable56(void) {
    return (const JfgAnimEffectsPartEntry *)(const void *)&gEngineDataVar_56;
}

static inline void jfgAnimTrackGetFogBytes(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
    /* game_api.h types r/g/b out-params as s16*, but callers pass u8* byte slots. */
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

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B02_H */
