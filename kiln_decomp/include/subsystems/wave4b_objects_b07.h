#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B07_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B07_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed object table, object definition (objdef), attached sub-object/sprite
 * layouts, constants, and zero-cast ABI adapters for object_table.c,
 * object_table_ext.c, and object_table_helpers.c (batch wave4b_objects_b07).
 */

#define JFG_OBJDEF_ROM_FILE_ID         0x2FU
#define JFG_OBJDEF_MAX_SUB_OBJECTS     0x0A
#define JFG_OBJDEF_MAX_SPRITES         0x0A
#define JFG_OBJDEF_ASSET_TEX_MASK      0xC000U
#define JFG_OBJDEF_ASSET_SPRITE_MASK   0x8000U
#define JFG_OBJDEF_ASSET_ID_MASK       0x3FFFU

#define JFG_OBJ_TYPE_VEHICLE_24        0x18
#define JFG_OBJ_TYPE_EXPLOSION         0x27
#define JFG_OBJ_SKIP_TYPE_5            5
#define JFG_OBJ_SKIP_TYPE_96           0x60
#define JFG_OBJ_SKIP_TYPE_97           0x61
#define JFG_OBJ_SKIP_TYPE_105          0x69

#define JFG_OBJ_VEHICLE_SKIP_FLAG      0x08000000
#define JFG_OBJ_FLAG_INIT_ACTIVE       2
#define JFG_OBJ_DEF_FLAG_COPY_MASK     0x020CU

#define JFG_OBJ_ASSET_KIND_MODEL       0
#define JFG_OBJ_ASSET_KIND_SPRITE      1
#define JFG_OBJ_ASSET_KIND_TEXTURE     4

#define JFG_OBJ_MODEL_FLAGS_DEFAULT    8
#define JFG_OBJ_MODEL_FLAGS_MASK       7
#define JFG_OBJ_MODEL_ALT_CLEAR_MASK   (~3)
#define JFG_OBJ_SPRITE_LOAD_MODE       0x0A

#define JFG_OBJ_SETUP_FLAG_LIGHTING    0x0100
#define JFG_OBJ_SETUP_FLAG_RUNLINK     0x0200
#define JFG_OBJ_SETUP_FLAG_WAKE        0x0400
#define JFG_OBJ_SETUP_FLAG_HELPER8     0x0800
#define JFG_OBJ_SETUP_FLAG_HELPER9     0x1000
#define JFG_OBJ_SETUP_FLAG_HELPER10    0x2000

#define JFG_OBJ_RUNLINK_FLAG_8         0x08U
#define JFG_OBJ_RUNLINK_FLAG_16        0x10U

#define JFG_OBJ_SPRITE_RAND_FRAME_BIT  0x80000000U
#define JFG_OBJ_SPRITE_ADD_FRAME_BIT   0x40000000U
#define JFG_OBJ_SPRITE_SUB_FRAME_BIT   0x20000000U
#define JFG_OBJ_SPRITE_REF_SHIFT       22U
#define JFG_OBJ_SPRITE_OFF_SHIFT       16U
#define JFG_OBJ_SPRITE_FIELD_MASK      0x3FU
#define JFG_OBJ_SPRITE_SCALE_DIVISOR   500.0f

#define JFG_OBJ_HIT_DEFAULT_HEALTH     0x64
#define JFG_OBJ_ANIM_EVENT_STRIDE      0x24
#define JFG_OBJ_SPRITE_STRIDE          0x14
#define JFG_OBJ_SUBOBJ_STRIDE_SHIFT    6
#define JFG_OBJ_SUBOBJ_HDR_BYTES       0x34

#define JFG_OBJ_STAGE_SETUP            1
#define JFG_OBJ_STAGE_ALLOC_FAIL       2
#define JFG_OBJ_STAGE_BAD_TYPE         3
#define JFG_OBJ_STAGE_COMPLETE         4

#define JFG_OBJ_RECENT_RING_MASK       0x0FU
#define JFG_OBJ_ALLOC_FALLBACK_TAG     0xFFFF
#define JFG_OBJ_TV_PAL_NUM             5
#define JFG_OBJ_TV_PAL_DEN             6

/* Minimal sprite header giving frame count at byte 0. */
typedef struct JfgSpriteHeader {
    u8 frame_count;             /* 0x00 */
} JfgSpriteHeader;

STATIC_ASSERT(offsetof(JfgSpriteHeader, frame_count) == 0x00, "JfgSpriteHeader.frame_count offset mismatch");

/* Attached sprite ROM descriptor (12 bytes) inside obj_def->sprite_defs. */
typedef struct JfgObjSpriteDef {
    u16 sprite_id;              /* 0x00 */
    s8 param_02;                /* 0x02 */
    u8 param_03;                /* 0x03 */
    s16 scale_raw;              /* 0x04 */
    u16 reserved_06;            /* 0x06 */
    u32 flags;                  /* 0x08 */
} JfgObjSpriteDef;

STATIC_ASSERT(sizeof(JfgObjSpriteDef) == 0x0C, "JfgObjSpriteDef must be 12 bytes");
STATIC_ASSERT(offsetof(JfgObjSpriteDef, sprite_id) == 0x00, "JfgObjSpriteDef.sprite_id offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSpriteDef, param_02) == 0x02, "JfgObjSpriteDef.param_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSpriteDef, param_03) == 0x03, "JfgObjSpriteDef.param_03 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSpriteDef, scale_raw) == 0x04, "JfgObjSpriteDef.scale_raw offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSpriteDef, flags) == 0x08, "JfgObjSpriteDef.flags offset mismatch");

/* Per-instance attached sprite entry (20 bytes) at obj->sprites (+0x64). */
typedef struct JfgObjSprite {
    JfgSpriteHeader *sprite;    /* 0x00 */
    s8 param_04;                /* 0x04 */
    u8 param_05;                /* 0x05 */
    u8 reserved_06[2];          /* 0x06..0x07 */
    f32 scale;                  /* 0x08 */
    u32 flags;                  /* 0x0C */
    f32 frame;                  /* 0x10 */
} JfgObjSprite;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgObjSprite) == 0x14, "JfgObjSprite must be 20 bytes");
STATIC_ASSERT(offsetof(JfgObjSprite, param_04) == 0x04, "JfgObjSprite.param_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSprite, param_05) == 0x05, "JfgObjSprite.param_05 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSprite, scale) == 0x08, "JfgObjSprite.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSprite, flags) == 0x0C, "JfgObjSprite.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSprite, frame) == 0x10, "JfgObjSprite.frame offset mismatch");
#endif

/* Per-object lighting runtime block at obj->light_state (+0x54). */
typedef struct Wave4bObjectsJfgObjLightState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 cur_param_0C;                 /* 0x0C */
    u8 cur_param_0D;                 /* 0x0D */
    u8 reserved_0E[0x17];       /* 0x0E..0x24 */
    u8 init_param_25;                 /* 0x25 */
    u8 reserved_26;             /* 0x26 */
    u8 init_param_27;                 /* 0x27 */
} Wave4bObjectsJfgObjLightState;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjLightState, cur_param_0C) == 0x0C, "JfgObjLightState.cur_param_0C offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjLightState, cur_param_0D) == 0x0D, "JfgObjLightState.cur_param_0D offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjLightState, init_param_25) == 0x25, "JfgObjLightState.init_param_25 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjLightState, init_param_27) == 0x27, "JfgObjLightState.init_param_27 offset mismatch");

/* Runlink/auxiliary block at obj->field_50 (+0x50). */
typedef struct JfgObjField50 {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 flags_0C;                /* 0x0C */
    u8 reserved_0D[0x0F];       /* 0x0D..0x1B */
    OpaquePtr init_callback_1C;         /* 0x1C */
} JfgObjField50;

STATIC_ASSERT(offsetof(JfgObjField50, flags_0C) == 0x0C, "JfgObjField50.flags_0C offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjField50, init_callback_1C) == 0x1C, "JfgObjField50.init_callback_1C offset mismatch");
#endif

/* Physics/collision block at obj->physics_4C (+0x4C). */
typedef struct JfgObjPhysics4C {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    OpaquePtr sub_data_40;         /* 0x40 */
} JfgObjPhysics4C;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjPhysics4C, sub_data_40) == 0x40, "JfgObjPhysics4C.sub_data_40 offset mismatch");
#endif

/* Subpart/rig block at obj->subpart_5C (+0x5C). */
typedef struct JfgObjSubpart5C {
    u8 reserved_00[0x134];      /* 0x00..0x133 */
    OpaquePtr sub_data_134;        /* 0x134 */
} JfgObjSubpart5C;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjSubpart5C, sub_data_134) == 0x134, "JfgObjSubpart5C.sub_data_134 offset mismatch");
#endif

/* Level/spawn setup descriptor passed to objSetupObject. */
typedef struct JfgObjSetupDesc {
    s16 type_id;                /* 0x00 */
    u16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgObjSetupDesc;

STATIC_ASSERT(offsetof(JfgObjSetupDesc, type_id) == 0x00, "JfgObjSetupDesc.type_id offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSetupDesc, pos_x) == 0x04, "JfgObjSetupDesc.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSetupDesc, pos_y) == 0x06, "JfgObjSetupDesc.pos_y offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSetupDesc, pos_z) == 0x08, "JfgObjSetupDesc.pos_z offset mismatch");

/* Object definition loaded from ROM file 0x2F and cached in objdeflist. */
typedef struct Wave4bObjectsJfgObjDef {
    f32 scale;                  /* 0x00 */
    s32 info_04[4];             /* 0x04..0x13 */
    u16 flags_14;               /* 0x14 */
    u8 reserved_16[2];          /* 0x16..0x17 */
    s16 radius_raw;             /* 0x18 */
    s8 instance_count;          /* 0x1A */
    u8 obj_class;               /* 0x1B */
    s16 control_type;           /* 0x1C */
    s8 asset_kind;              /* 0x1E */
    s8 asset_count;             /* 0x1F */
    s8 sub_obj_count;           /* 0x20 */
    s8 sprite_count;            /* 0x21 */
    s8 child_spawn_count;       /* 0x22 */
    u8 reserved_23[2];          /* 0x23..0x24 */
    s8 light_count;             /* 0x25 */
    u8 flare_count;             /* 0x26 */
    u8 reserved_27[7];          /* 0x27..0x2D */
    u8 no_model_flags;          /* 0x2E */
    u8 reserved_2F;             /* 0x2F */
    s32 *model_ids;             /* 0x30 */
    s32 *sub_obj_ids;           /* 0x34 */
    OpaquePtr reloc_38;         /* 0x38 */
    JfgObjSpriteDef *sprite_defs; /* 0x3C */
    OpaquePtr reloc_40;         /* 0x40 */
    u32 reserved_44;            /* 0x44 */
    OpaquePtr reloc_48;         /* 0x48 */
    OpaquePtr reloc_4C;         /* 0x4C */
    OpaquePtr reloc_50;         /* 0x50 */
    u8 reserved_54[0x0C];       /* 0x54..0x5F */
    s8 alt_flag_idx;            /* 0x60 */
    u8 runlink_flag_61;         /* 0x61 */
    u8 reserved_62[0x10];       /* 0x62..0x71 */
    s8 wake_mode;               /* 0x72 */
    u8 reserved_73[0x33];       /* 0x73..0xA5 */
    u8 extra_asset_count;       /* 0xA6 */
    u8 anim_flag_A7;            /* 0xA7 */
    u16 *extra_asset_ids;       /* 0xA8 */
    OpaquePtr *extra_asset_ptrs;/* 0xAC */
    OpaquePtr reloc_B0;         /* 0xB0 */
    s16 hit_rx;                 /* 0xB4 */
    s16 hit_ry;                 /* 0xB6 */
    s16 hit_rz;                 /* 0xB8 */
    u8 hit_shape;               /* 0xBA */
    u8 hit_group;               /* 0xBB */
    f32 hit_f1;                 /* 0xBC */
    f32 hit_f2;                 /* 0xC0 */
    f32 hit_f3;                 /* 0xC4 */
    f32 hit_f4;                 /* 0xC8 */
    u32 reserved_CC;            /* 0xCC */
    OpaquePtr extra_D0;         /* 0xD0 */
    s16 *anim_events;           /* 0xD4 */
    s16 anim_event_id;          /* 0xD8 */
    s16 reserved_DA;            /* 0xDA */
} Wave4bObjectsJfgObjDef;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, info_04) == 0x04, "JfgObjDef.info_04 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, flags_14) == 0x14, "JfgObjDef.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, radius_raw) == 0x18, "JfgObjDef.radius_raw offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, obj_class) == 0x1B, "JfgObjDef.obj_class offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, control_type) == 0x1C, "JfgObjDef.control_type offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, flare_count) == 0x26, "JfgObjDef.flare_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, no_model_flags) == 0x2E, "JfgObjDef.no_model_flags offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, model_ids) == 0x30, "JfgObjDef.model_ids offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, reloc_50) == 0x50, "JfgObjDef.reloc_50 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, alt_flag_idx) == 0x60, "JfgObjDef.alt_flag_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, wake_mode) == 0x72, "JfgObjDef.wake_mode offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, extra_asset_count) == 0xA6, "JfgObjDef.extra_asset_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, extra_asset_ids) == 0xA8, "JfgObjDef.extra_asset_ids offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, hit_rx) == 0xB4, "JfgObjDef.hit_rx offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, hit_f1) == 0xBC, "JfgObjDef.hit_f1 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, extra_D0) == 0xD0, "JfgObjDef.extra_D0 offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, anim_events) == 0xD4, "JfgObjDef.anim_events offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjDef, anim_event_id) == 0xD8, "JfgObjDef.anim_event_id offset mismatch");
#endif

typedef struct JfgTableObject JfgTableObject;

/* Sub-object container at obj->sub_obj_group (+0x60). */
typedef struct JfgSubObjGroup {
    s32 count;                  /* 0x00 */
    JfgTableObject *entries[JFG_OBJDEF_MAX_SUB_OBJECTS]; /* 0x04..0x2B */
    OpaquePtr param_2C;         /* 0x2C */
    OpaquePtr aligned_30;       /* 0x30 */
} JfgSubObjGroup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSubObjGroup, entries) == 0x04, "JfgSubObjGroup.entries offset mismatch");
STATIC_ASSERT(offsetof(JfgSubObjGroup, param_2C) == 0x2C, "JfgSubObjGroup.param_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgSubObjGroup, aligned_30) == 0x30, "JfgSubObjGroup.aligned_30 offset mismatch");
#endif

/* Object instance layout used by object table, setup, and lookup routines. */
struct JfgTableObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x14];       /* 0x18..0x2B */
    s16 def_id;                 /* 0x2C */
    s16 block_id;               /* 0x2E */
    u32 reserved_30;            /* 0x30 */
    f32 radius;                 /* 0x34 */
    u8 reserved_38;             /* 0x38 */
    u8 alpha;                   /* 0x39 */
    u8 reserved_3A[2];          /* 0x3A..0x3B */
    JfgObjSetupDesc *setup_ptr; /* 0x3C */
    Wave4bObjectsJfgObjDef *obj_def;         /* 0x40 */
    u32 reserved_44;            /* 0x44 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgObjPhysics4C *physics_4C;/* 0x4C */
    JfgObjField50 *runlink_state_50;    /* 0x50 */
    Wave4bObjectsJfgObjLightState *light_state; /* 0x54 */
    OpaquePtr extra_58;         /* 0x58 */
    JfgObjSubpart5C *subpart_5C;/* 0x5C */
    JfgSubObjGroup *sub_obj_group; /* 0x60 */
    JfgObjSprite *sprites;      /* 0x64 */
    s32 *state_ptr;             /* 0x68 */
    OpaquePtr *models;          /* 0x6C */
    OpaquePtr extra_70;         /* 0x70 */
    OpaquePtr lights;           /* 0x74 */
    OpaquePtr flares;           /* 0x78 */
    OpaquePtr extra_def_7C;         /* 0x7C */
    OpaquePtr anim_events_80;   /* 0x80 */
    u8 reserved_84[0x0C];       /* 0x84..0x8F */
    s8 sprite_count;            /* 0x90 */
    u8 anim_flag_91;            /* 0x91 */
    u8 reserved_92[5];          /* 0x92..0x96 */
    u8 rgba_97;                 /* 0x97 */
    u8 rgba_98;                 /* 0x98 */
    u8 rgba_99;                 /* 0x99 */
    u8 rgba_9A;                 /* 0x9A */
    u8 reserved_9B[5];          /* 0x9B..0x9F */
    u8 queued_for_removal;      /* 0xA0 */
    u8 reserved_A1[3];          /* 0xA1..0xA3 */
    s32 runtime_word_A4;               /* 0xA4 */
    s32 runtime_word_A8;               /* 0xA8 */
    u8 reserved_AC[8];          /* 0xAC..0xB3 */
    OpaquePtr inline_models[1]; /* 0xB4 */
};

STATIC_ASSERT(offsetof(JfgTableObject, scale) == 0x08, "JfgTableObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, pos) == 0x0C, "JfgTableObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, def_id) == 0x2C, "JfgTableObject.def_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, block_id) == 0x2E, "JfgTableObject.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, radius) == 0x34, "JfgTableObject.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, alpha) == 0x39, "JfgTableObject.alpha offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTableObject, setup_ptr) == 0x3C, "JfgTableObject.setup_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, obj_def) == 0x40, "JfgTableObject.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, obj_type) == 0x48, "JfgTableObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, model_id) == 0x4A, "JfgTableObject.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, physics_4C) == 0x4C, "JfgTableObject.physics_4C offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, runlink_state_50) == 0x50, "JfgTableObject.runlink_state_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, light_state) == 0x54, "JfgTableObject.light_state offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, subpart_5C) == 0x5C, "JfgTableObject.subpart_5C offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, sub_obj_group) == 0x60, "JfgTableObject.sub_obj_group offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, sprites) == 0x64, "JfgTableObject.sprites offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, state_ptr) == 0x68, "JfgTableObject.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, models) == 0x6C, "JfgTableObject.models offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, anim_events_80) == 0x80, "JfgTableObject.anim_events_80 offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, sprite_count) == 0x90, "JfgTableObject.sprite_count offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, anim_flag_91) == 0x91, "JfgTableObject.anim_flag_91 offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, rgba_97) == 0x97, "JfgTableObject.rgba_97 offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, queued_for_removal) == 0xA0, "JfgTableObject.queued_for_removal offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, runtime_word_A4) == 0xA4, "JfgTableObject.runtime_word_A4 offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, runtime_word_A8) == 0xA8, "JfgTableObject.runtime_word_A8 offset mismatch");
STATIC_ASSERT(offsetof(JfgTableObject, inline_models) == 0xB4, "JfgTableObject.inline_models offset mismatch");
#endif

/* Zero-cast ABI adapters for engine globals and mistyped game_api.h signatures. */
static inline JfgTableObject **jfgGetNoAddObjList(void) {
    return NoAddObjList;
}

static inline Wave4bObjectsJfgObjDef **jfgGetObjDefList(void) {
    return objdeflist;
}

static inline u16 *jfgGetObjDefRefCounts(void) {
    return objdefno;
}

static inline const s32 *jfgGetRomTab(void) {
    return RomTab;
}

static inline const s16 *jfgGetObjIndexTable(void) {
    return objindex;
}

static inline s32 *jfgGetRecentObjHistory(void) {
    return &gEngineStateVar_105;
}

static inline s32 *jfgObjAsS32Handle(JfgTableObject *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline BytePtr jfgObjAsByteHandle(JfgTableObject *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline f32 *jfgObjAsF32Handle(JfgTableObject *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline s32 *jfgObjDefAsS32Handle(Wave4bObjectsJfgObjDef *def) {
    OpaquePtr raw = def;
    return raw;
}

static inline JfgTableObject *jfgObjFromTempBuf(void) {
    OpaquePtr raw = objTempBuf;
    return raw;
}

static inline u32 jfgActiveObjToken(JfgTableObject *obj) {
    return (u32)(uintptr_t)obj;
}

static inline OpaquePtr jfgAddrTokenToOpaque(s32 token) {
    return (OpaquePtr)(uintptr_t)(u32)token;
}

static inline s32 *jfgSubpartTrapFlags(s32 model_flags) {
    return (s32 *)(intptr_t)model_flags;
}

static inline OpaquePtr jfgAllocObjRegion(s32 size_bytes) {
    /* TODO: binary passes (objregion, size_bytes) in $a0/$a1; game_api.h types mmAllocR(s32). */
    (void)size_bytes;
    return (OpaquePtr)(uintptr_t)(u32)mmAllocR(objregion);
}

static inline void jfgRomLoadObjDef(OpaquePtr dst_buf, s32 rom_offset, s32 rom_size) {
    /* TODO: binary passes (0x2F, dst_buf, rom_offset, rom_size); game_api.h omits 4th arg. */
    (void)rom_size;
    piRomLoadSection(JFG_OBJDEF_ROM_FILE_ID, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)(u32)rom_offset);
}

static inline OpaquePtr jfgRelocateDefOffset(OpaquePtr base, OpaquePtr raw_offset) {
    return (u8 *)base + (u32)(uintptr_t)raw_offset;
}

static inline OpaquePtr jfgRelocTempPtr(OpaquePtr dst_base, const void *src_base, OpaquePtr ptr) {
    ptrdiff_t delta = (const u8 *)dst_base - (const u8 *)src_base;
    return (u8 *)ptr + delta;
}

static inline BytePtr jfgObjModelsEndCursor(JfgTableObject *obj, s32 asset_count) {
    OpaquePtr raw = &obj->inline_models[asset_count];
    return raw;
}

static inline s32 jfgCursorDiffBytes(const void *end_ptr, const void *start_ptr) {
    return (s32)((const u8 *)end_ptr - (const u8 *)start_ptr);
}

static inline BytePtr jfgAlignCursor4(BytePtr cursor) {
    return (BytePtr)(uintptr_t)(u32)mmAlign4((s32)(intptr_t)cursor);
}

static inline BytePtr jfgAdvanceSubObjCursor(JfgTableObject *obj, BytePtr cursor) {
    OpaquePtr raw = cursor;
    BytePtr hdr_end;
    obj->sub_obj_group = raw;
    hdr_end = cursor + JFG_OBJ_SUBOBJ_HDR_BYTES;
    obj->sub_obj_group->aligned_30 = jfgAlignCursor4(hdr_end);
    return (u8 *)obj->sub_obj_group->aligned_30 + ((s32)obj->obj_def->sub_obj_count << JFG_OBJ_SUBOBJ_STRIDE_SHIFT);
}

static inline BytePtr jfgAdvanceSpriteCursor(JfgTableObject *obj, BytePtr cursor) {
    BytePtr aligned = jfgAlignCursor4(cursor);
    OpaquePtr raw = aligned;
    obj->sprites = raw;
    return aligned + ((s32)obj->obj_def->sprite_count * JFG_OBJ_SPRITE_STRIDE);
}

static inline BytePtr jfgAdvanceAnimEventsCursor(JfgTableObject *obj, BytePtr cursor) {
    BytePtr aligned = jfgAlignCursor4(cursor);
    obj->anim_events_80 = aligned;
    return aligned + ((s32)obj->obj_def->anim_flag_A7 * JFG_OBJ_ANIM_EVENT_STRIDE);
}

static inline s32 jfgCallObjectsHelper21(JfgTableObject *obj, BytePtr cursor) {
    return objects_helper_21(obj, (s32)(intptr_t)cursor);
}

static inline s32 jfgCallWakeSetupRipple(JfgTableObject *obj, BytePtr cursor) {
    return wakeSetupRipple(obj, (s32)(intptr_t)cursor);
}

static inline s32 jfgCallObjectsHelper9(JfgTableObject *obj, BytePtr cursor) {
    return objects_helper_9(obj, (s32)(intptr_t)cursor);
}

static inline s32 jfgCallObjectsHelper10(JfgTableObject *obj, BytePtr cursor) {
    return objects_helper_10(obj, (s32)(intptr_t)cursor);
}

static inline s32 jfgCallExplosionSetupTriggers(JfgTableObject *obj, BytePtr cursor, JfgObjSetupDesc *setup) {
    return objExplosionSetupTriggers(obj, (s32)(intptr_t)cursor, setup);
}

static inline s32 jfgCallObjectsHelper5(JfgTableObject *obj, BytePtr cursor) {
    return objects_helper_5(obj, (s32)(intptr_t)cursor);
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B07_H */
