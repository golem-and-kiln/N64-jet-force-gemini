#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B06_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B06_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/*
 * Typed object, definition header, per-type state structures, constants, and
 * ABI adapters for objects/object_spawn_ops.c (batch wave4b_objects_b06).
 */

#define JFG_B06_FREE_HISTORY_MASK       0x0FU
#define JFG_B06_RUNLINK_MOD_3           3
#define JFG_B06_ARITH_SUM_TRIGGER_MODE  0x4FU

#define JFG_B06_DEF_FLAG_PLAYER_AIM     0x0040U
#define JFG_B06_SHADOW_FLAG_CB_8        0x08U
#define JFG_B06_SHADOW_FLAG_CB_10       0x10U

#define JFG_B06_ASSET_TYPE_MODEL        0
#define JFG_B06_ASSET_TYPE_TEXTURE      4

#define JFG_B06_TRACK_FADE_END_RESET    0xFF
#define JFG_B06_PARENT_MODE_70          0x70U
#define JFG_B06_MODEL_ID_CLEAR_OWNER    0x1B2

#define JFG_B06_PLAYER_CONE_COUNT       4
#define JFG_B06_TYPE82_LIGHT_COUNT      3
#define JFG_B06_TYPE88_LIGHT_COUNT      4

#define JFG_B06_FREE_STATE_BUSY         1
#define JFG_B06_FREE_STATE_BEGIN        2
#define JFG_B06_FREE_STATE_DONE         4

typedef enum JfgB06ObjType {
    JFG_B06_OBJ_PLAYER = 1,
    JFG_B06_OBJ_TYPE_2 = 2,
    JFG_B06_OBJ_TYPE_7 = 7,
    JFG_B06_OBJ_TYPE_12 = 12,
    JFG_B06_OBJ_TYPE_16 = 16,
    JFG_B06_OBJ_TYPE_17 = 17,
    JFG_B06_OBJ_TYPE_18 = 18,
    JFG_B06_OBJ_TYPE_19 = 19,
    JFG_B06_OBJ_TYPE_20 = 20,
    JFG_B06_OBJ_TYPE_22 = 22,
    JFG_B06_OBJ_TYPE_23 = 23,
    JFG_B06_OBJ_TYPE_24 = 24,
    JFG_B06_OBJ_TYPE_30 = 30,
    JFG_B06_OBJ_TYPE_36 = 36,
    JFG_B06_OBJ_TYPE_40 = 40,
    JFG_B06_OBJ_TYPE_41 = 41,
    JFG_B06_OBJ_TYPE_46 = 46,
    JFG_B06_OBJ_TYPE_47 = 47,
    JFG_B06_OBJ_TYPE_48 = 48,
    JFG_B06_OBJ_TYPE_49 = 49,
    JFG_B06_OBJ_TYPE_50 = 50,
    JFG_B06_OBJ_TYPE_51 = 51,
    JFG_B06_OBJ_TYPE_55 = 55,
    JFG_B06_OBJ_TYPE_56 = 56,
    JFG_B06_OBJ_TYPE_64 = 64,
    JFG_B06_OBJ_TYPE_65 = 65,
    JFG_B06_OBJ_TYPE_69 = 69,
    JFG_B06_OBJ_TYPE_70 = 70,
    JFG_B06_OBJ_TYPE_72 = 72,
    JFG_B06_OBJ_TYPE_76 = 76,
    JFG_B06_OBJ_TYPE_77 = 77,
    JFG_B06_OBJ_TYPE_78 = 78,
    JFG_B06_OBJ_TYPE_82 = 82,
    JFG_B06_OBJ_TYPE_83 = 83,
    JFG_B06_OBJ_TYPE_88 = 88,
    JFG_B06_OBJ_TYPE_89 = 89,
    JFG_B06_OBJ_TYPE_90 = 90,
    JFG_B06_OBJ_TYPE_92 = 92,
    JFG_B06_OBJ_TYPE_93 = 93,
    JFG_B06_OBJ_TYPE_95 = 95,
    JFG_B06_OBJ_TYPE_98 = 98,
    JFG_B06_OBJ_TYPE_99 = 99,
    JFG_B06_OBJ_TYPE_100 = 100,
    JFG_B06_OBJ_TYPE_105 = 105,
    JFG_B06_OBJ_TYPE_108 = 108,
    JFG_B06_OBJ_TYPE_114 = 114,
    JFG_B06_OBJ_TYPE_124 = 124,
    JFG_B06_OBJ_TYPE_125 = 125,
    JFG_B06_OBJ_TYPE_127 = 127,
    JFG_B06_OBJ_TYPE_128 = 128,
    JFG_B06_OBJ_TYPE_132 = 132,
    JFG_B06_OBJ_TYPE_133 = 133,
    JFG_B06_OBJ_TYPE_136 = 136,
    JFG_B06_OBJ_TYPE_139 = 139,
    JFG_B06_OBJ_TYPE_147 = 147,
    JFG_B06_OBJ_TYPE_150 = 150,
    JFG_B06_OBJ_TYPE_155 = 155,
    JFG_B06_OBJ_TYPE_157 = 157,
    JFG_B06_OBJ_TYPE_166 = 166,
    JFG_B06_OBJ_TYPE_167 = 167,
    JFG_B06_OBJ_TYPE_169 = 169
} JfgB06ObjType;

typedef struct JfgB06ArithmeticSumsHeader {
    u8 reserved_00[0x05];
    u8 mode_byte_05;
} JfgB06ArithmeticSumsHeader;

STATIC_ASSERT(offsetof(JfgB06ArithmeticSumsHeader, mode_byte_05) == 0x05, "JfgB06ArithmeticSumsHeader.mode_byte_05 offset mismatch");

/* Object definition header pointed to by JfgB06Object::def_header (+0x40). */
typedef struct JfgB06ObjDefHeader {
    s32 header_00;          /* 0x00 */
    s32 info_04[4];         /* 0x04 */
    u16 flags_14;           /* 0x14 */
    u8 reserved_16[0x08];   /* 0x16..0x1D */
    s8 asset_type_1E;       /* 0x1E */
    s8 asset_count_1F;      /* 0x1F */
    u8 reserved_20[0x05];   /* 0x20..0x24 */
    s8 light_count_25;      /* 0x25 */
    u8 camlight_count_26;   /* 0x26 */
    u8 reserved_27[0x3A];   /* 0x27..0x60 */
    u8 shadow_flags_61;     /* 0x61 */
} JfgB06ObjDefHeader;

STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, info_04) == 0x04, "JfgB06ObjDefHeader.info_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, flags_14) == 0x14, "JfgB06ObjDefHeader.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, asset_type_1E) == 0x1E, "JfgB06ObjDefHeader.asset_type_1E offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, asset_count_1F) == 0x1F, "JfgB06ObjDefHeader.asset_count_1F offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, light_count_25) == 0x25, "JfgB06ObjDefHeader.light_count_25 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, camlight_count_26) == 0x26, "JfgB06ObjDefHeader.camlight_count_26 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ObjDefHeader, shadow_flags_61) == 0x61, "JfgB06ObjDefHeader.shadow_flags_61 offset mismatch");

/* Shadow descriptor attached at JfgB06Object::shadow_50 (+0x50). */
typedef struct JfgB06ShadowDesc {
    f32 scale_00;           /* 0x00 */
    OpaquePtr texture_04;   /* 0x04 */
    u8 reserved_08[0x14];   /* 0x08..0x1B */
    OpaquePtr callback_1C;  /* 0x1C */
} JfgB06ShadowDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06ShadowDesc, texture_04) == 0x04, "JfgB06ShadowDesc.texture_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06ShadowDesc, callback_1C) == 0x1C, "JfgB06ShadowDesc.callback_1C offset mismatch");
#endif

/* 20-byte (0x14) sprite entry in JfgB06Object::sprite_list_64 (+0x64). */
typedef struct JfgB06SpriteEntry {
    OpaquePtr sprite_00;    /* 0x00 */
    u8 reserved_04[0x10];   /* 0x04..0x13 */
} JfgB06SpriteEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB06SpriteEntry) == 0x14, "JfgB06SpriteEntry must be 20 bytes");
#endif

/* Auxiliary object descriptor attached at JfgB06Object::aux_7C (+0x7C). */
typedef struct JfgB06Aux7C {
    u8 reserved_00[0x18];   /* 0x00..0x17 */
    OpaquePtr snd_18;       /* 0x18 */
} JfgB06Aux7C;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Aux7C, snd_18) == 0x18, "JfgB06Aux7C.snd_18 offset mismatch");
#endif

struct JfgB06Object;

/* Sub-object array header at JfgB06Object::sub_obj_list_60 (+0x60). */
typedef struct JfgB06SubObjList {
    s32 count;                          /* 0x00 */
    struct JfgB06Object *items[1];      /* 0x04 */
} JfgB06SubObjList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06SubObjList, items) == 0x04, "JfgB06SubObjList.items offset mismatch");
#endif

/* Core object instance layout used during object teardown in objects_helper_12. */
typedef struct JfgB06Object {
    u8 reserved_00[0x2C];               /* 0x00..0x2B */
    s16 def_index_2C;                   /* 0x2C */
    u8 reserved_2E[0x12];               /* 0x2E..0x3F */
    JfgB06ObjDefHeader *def_header;     /* 0x40 */
    u32 reserved_44;                    /* 0x44 */
    s16 obj_type;                       /* 0x48 */
    s16 model_id;                       /* 0x4A */
    u32 reserved_4C;                    /* 0x4C */
    JfgB06ShadowDesc *shadow_50;        /* 0x50 */
    u32 reserved_54;                    /* 0x54 */
    OpaquePtr ripple_58;                /* 0x58 */
    u32 reserved_5C;                    /* 0x5C */
    JfgB06SubObjList *sub_obj_list_60;  /* 0x60 */
    JfgB06SpriteEntry *sprite_list_64;  /* 0x64 */
    OpaquePtr state_ptr;                /* 0x68 */
    OpaquePtr *assets_6C;               /* 0x6C */
    u32 reserved_70;                    /* 0x70 */
    OpaquePtr *lights_74;               /* 0x74 */
    s32 **camlights_78;                 /* 0x78 */
    JfgB06Aux7C *aux_7C;                /* 0x7C */
    u8 reserved_80[0x08];               /* 0x80..0x87 */
    OpaquePtr extra_88;                 /* 0x88 */
    struct JfgB06Object *owner_8C;      /* 0x8C */
    u8 sprite_count_90;                 /* 0x90 */
    u8 reserved_91[0x11];               /* 0x91..0xA1 */
    u8 has_circular_particles_A2;       /* 0xA2 */
} JfgB06Object;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Object, def_index_2C) == 0x2C, "JfgB06Object.def_index_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, def_header) == 0x40, "JfgB06Object.def_header offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, obj_type) == 0x48, "JfgB06Object.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, model_id) == 0x4A, "JfgB06Object.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, shadow_50) == 0x50, "JfgB06Object.shadow_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, ripple_58) == 0x58, "JfgB06Object.ripple_58 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, sub_obj_list_60) == 0x60, "JfgB06Object.sub_obj_list_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, sprite_list_64) == 0x64, "JfgB06Object.sprite_list_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, state_ptr) == 0x68, "JfgB06Object.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, assets_6C) == 0x6C, "JfgB06Object.assets_6C offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, lights_74) == 0x74, "JfgB06Object.lights_74 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, camlights_78) == 0x78, "JfgB06Object.camlights_78 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, aux_7C) == 0x7C, "JfgB06Object.aux_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, extra_88) == 0x88, "JfgB06Object.extra_88 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, owner_8C) == 0x8C, "JfgB06Object.owner_8C offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, sprite_count_90) == 0x90, "JfgB06Object.sprite_count_90 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Object, has_circular_particles_A2) == 0xA2, "JfgB06Object.has_circular_particles_A2 offset mismatch");
#endif

/* State attached to gEngineStateVar_93 holding a tracked target object (+0x50). */
typedef struct JfgB06TargeterState {
    u8 reserved_00[0x50];
    JfgB06Object *tracked_obj_50;
} JfgB06TargeterState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06TargeterState, tracked_obj_50) == 0x50, "JfgB06TargeterState.tracked_obj_50 offset mismatch");
#endif

/* Generic small state block covering slots at +0x00..+0x2C across multiple object types. */
typedef struct JfgB06GenericState {
    OpaquePtr slot_00;      /* 0x00 */
    OpaquePtr slot_04;      /* 0x04 */
    OpaquePtr slot_08;      /* 0x08 */
    OpaquePtr slot_0C;      /* 0x0C */
    OpaquePtr slot_10;      /* 0x10 */
    OpaquePtr slot_14;      /* 0x14 */
    u32 reserved_18;        /* 0x18 */
    OpaquePtr slot_1C;      /* 0x1C */
    OpaquePtr slot_20;      /* 0x20 */
    u32 reserved_24[2];     /* 0x24..0x2B */
    OpaquePtr slot_2C;      /* 0x2C */
} JfgB06GenericState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06GenericState, slot_14) == 0x14, "JfgB06GenericState.slot_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06GenericState, slot_1C) == 0x1C, "JfgB06GenericState.slot_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgB06GenericState, slot_20) == 0x20, "JfgB06GenericState.slot_20 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06GenericState, slot_2C) == 0x2C, "JfgB06GenericState.slot_2C offset mismatch");
#endif

typedef struct JfgB06Type18State {
    u8 jump_index_00;       /* 0x00 */
} JfgB06Type18State;

typedef struct JfgB06PlayerState {
    u8 reserved_00[0xBC];
    OpaquePtr snd_BC;                                   /* 0xBC */
    OpaquePtr snd_C0;                                   /* 0xC0 */
    OpaquePtr snd_C4;                                   /* 0xC4 */
    OpaquePtr snd_C8;                                   /* 0xC8 */
    OpaquePtr snd_CC;                                   /* 0xCC */
    OpaquePtr snd_D0;                                   /* 0xD0 */
    OpaquePtr snd_D4;                                   /* 0xD4 */
    OpaquePtr snd_D8;                                   /* 0xD8 */
    u8 reserved_DC[0x0C];
    OpaquePtr snd_E8;                                   /* 0xE8 */
    OpaquePtr snd_EC;                                   /* 0xEC */
    OpaquePtr snd_F0;                                   /* 0xF0 */
    u8 reserved_F4[0x45C];
    OpaquePtr jetpack_550;                              /* 0x550 */
    s32 *camlight_554;                                  /* 0x554 */
    OpaquePtr light_558;                                /* 0x558 */
    OpaquePtr obj_55C;                                  /* 0x55C */
    OpaquePtr obj_560;                                  /* 0x560 */
    u8 reserved_564[0x34];
    s32 *cones_598[JFG_B06_PLAYER_CONE_COUNT];          /* 0x598..0x5A7 */
    u8 reserved_5A8[0x14];
    OpaquePtr obj_5BC;                                  /* 0x5BC */
    u8 reserved_5C0[0x10];
    OpaquePtr snd_5D0;                                  /* 0x5D0 */
    OpaquePtr snd_5D4;                                  /* 0x5D4 */
    OpaquePtr snd_5D8;                                  /* 0x5D8 */
    OpaquePtr snd_5DC;                                  /* 0x5DC */
    OpaquePtr snd_5E0;                                  /* 0x5E0 */
    OpaquePtr snd_5E4;                                  /* 0x5E4 */
    OpaquePtr snd_5E8;                                  /* 0x5E8 */
} JfgB06PlayerState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06PlayerState, snd_BC) == 0xBC, "JfgB06PlayerState.snd_BC offset mismatch");
STATIC_ASSERT(offsetof(JfgB06PlayerState, snd_E8) == 0xE8, "JfgB06PlayerState.snd_E8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06PlayerState, jetpack_550) == 0x550, "JfgB06PlayerState.jetpack_550 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06PlayerState, cones_598) == 0x598, "JfgB06PlayerState.cones_598 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06PlayerState, obj_5BC) == 0x5BC, "JfgB06PlayerState.obj_5BC offset mismatch");
STATIC_ASSERT(offsetof(JfgB06PlayerState, snd_5D0) == 0x5D0, "JfgB06PlayerState.snd_5D0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06PlayerState, snd_5E8) == 0x5E8, "JfgB06PlayerState.snd_5E8 offset mismatch");
#endif

typedef struct JfgB06Type2State {
    u8 reserved_00[0x24];
    JfgB06Object *owner_24; /* 0x24 */
    u8 reserved_28[0x4C];
    OpaquePtr snd_74;       /* 0x74 */
    OpaquePtr snd_78;       /* 0x78 */
    OpaquePtr snd_7C;       /* 0x7C */
    OpaquePtr snd_80;       /* 0x80 */
} JfgB06Type2State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type2State, owner_24) == 0x24, "JfgB06Type2State.owner_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type2State, snd_74) == 0x74, "JfgB06Type2State.snd_74 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type2State, snd_80) == 0x80, "JfgB06Type2State.snd_80 offset mismatch");
#endif

typedef struct JfgB06Type20State {
    u8 reserved_00[0x08];
    JfgB06Object *target_08; /* 0x08 */
    JfgB06Object *target_0C; /* 0x0C */
    JfgB06Object *target_10; /* 0x10 */
} JfgB06Type20State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type20State, target_08) == 0x08, "JfgB06Type20State.target_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type20State, target_10) == 0x10, "JfgB06Type20State.target_10 offset mismatch");
#endif

typedef struct JfgB06Type22State {
    u8 reserved_00[0xFD];
    s8 active_flag_FD;                 /* 0xFD */
    u8 reserved_FE[0x02];
    JfgB06Object *target_100;   /* 0x100 */
} JfgB06Type22State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type22State, active_flag_FD) == 0xFD, "JfgB06Type22State.active_flag_FD offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type22State, target_100) == 0x100, "JfgB06Type22State.target_100 offset mismatch");
#endif

typedef struct JfgB06Type23State {
    u8 chain_count_00;              /* 0x00 */
    u8 reserved_01[0x57];
    JfgB06Object *chain_head_58;    /* 0x58 */
    u8 reserved_5C[0x28];
    OpaquePtr snd_84;               /* 0x84 */
} JfgB06Type23State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type23State, chain_head_58) == 0x58, "JfgB06Type23State.chain_head_58 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type23State, snd_84) == 0x84, "JfgB06Type23State.snd_84 offset mismatch");
#endif

typedef struct JfgB06ChainNodeState {
    u8 reserved_00[0x28];
    JfgB06Object *next_28;  /* 0x28 */
} JfgB06ChainNodeState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06ChainNodeState, next_28) == 0x28, "JfgB06ChainNodeState.next_28 offset mismatch");
#endif

typedef struct JfgB06Type24State {
    u8 reserved_00[0x24];
    JfgB06Object *parent_24;    /* 0x24 */
    u8 reserved_28[0x80];
    OpaquePtr obj_A8;           /* 0xA8 */
    u32 reserved_AC;
    OpaquePtr mem_B0;           /* 0xB0 */
    OpaquePtr obj_B4;           /* 0xB4 */
    OpaquePtr snd_B8;           /* 0xB8 */
    OpaquePtr snd_BC;           /* 0xBC */
    OpaquePtr track_light_C0;   /* 0xC0 */
    OpaquePtr light_C4;         /* 0xC4 */
} JfgB06Type24State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type24State, parent_24) == 0x24, "JfgB06Type24State.parent_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type24State, obj_A8) == 0xA8, "JfgB06Type24State.obj_A8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type24State, mem_B0) == 0xB0, "JfgB06Type24State.mem_B0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type24State, light_C4) == 0xC4, "JfgB06Type24State.light_C4 offset mismatch");
#endif

typedef struct JfgB06Type24ParentState {
    u8 reserved_00[0x2C];
    u16 mode_2C;            /* 0x2C */
} JfgB06Type24ParentState;

STATIC_ASSERT(offsetof(JfgB06Type24ParentState, mode_2C) == 0x2C, "JfgB06Type24ParentState.mode_2C offset mismatch");

typedef struct JfgB06Type40State {
    u8 reserved_00[0x190];
    OpaquePtr tex_190;      /* 0x190 */
} JfgB06Type40State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type40State, tex_190) == 0x190, "JfgB06Type40State.tex_190 offset mismatch");
#endif

typedef struct JfgB06Type41State {
    u8 reserved_00[0x6E8];
    OpaquePtr tex_6E8;      /* 0x6E8 */
} JfgB06Type41State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type41State, tex_6E8) == 0x6E8, "JfgB06Type41State.tex_6E8 offset mismatch");
#endif

typedef struct JfgB06Type82State {
    u8 reserved_00[0x4F8];
    OpaquePtr lights_4F8[JFG_B06_TYPE82_LIGHT_COUNT]; /* 0x4F8..0x503 */
    OpaquePtr snd_504;                                /* 0x504 */
} JfgB06Type82State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type82State, lights_4F8) == 0x4F8, "JfgB06Type82State.lights_4F8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type82State, snd_504) == 0x504, "JfgB06Type82State.snd_504 offset mismatch");
#endif

typedef struct JfgB06Type88State {
    u8 reserved_00[0xF30];
    OpaquePtr lights_F30[JFG_B06_TYPE88_LIGHT_COUNT]; /* 0xF30..0xF3F */
    u8 reserved_F40[0x84];
    OpaquePtr snd_FC4;                                /* 0xFC4 */
} JfgB06Type88State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type88State, lights_F30) == 0xF30, "JfgB06Type88State.lights_F30 offset mismatch");
STATIC_ASSERT(offsetof(JfgB06Type88State, snd_FC4) == 0xFC4, "JfgB06Type88State.snd_FC4 offset mismatch");
#endif

typedef struct JfgB06Type157State {
    u8 reserved_00[0x90];
    OpaquePtr snd_90;       /* 0x90 */
} JfgB06Type157State;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB06Type157State, snd_90) == 0x90, "JfgB06Type157State.snd_90 offset mismatch");
#endif

/* Typed global accessors and ABI adapters bridging game_api.h signatures without casts in .c files. */

static inline void jfgB06SetFreedObjectRecord(JfgB06Object *obj) {
    gEngineDataVar_246 = (u32)(uintptr_t)obj;
}

static inline s32 *jfgB06GetFreeHistoryRing(void) {
    return &gEngineStateVar_106;
}

static inline JfgB06Object *jfgB06GetStateVar93Obj(void) {
    OpaquePtr raw = gEngineStateVar_93;
    return raw;
}

static inline JfgB06Object *jfgB06GetObjListEntry(s32 index) {
    OpaquePtr raw = ObjList[index];
    return raw;
}

static inline const JfgB06ArithmeticSumsHeader *jfgB06GetArithmeticSums(void) {
    return (const JfgB06ArithmeticSumsHeader *)(const void *)&arithmeticSums;
}

static inline void jfgB06EnsureNotTargetted(JfgB06Object *obj) {
    objEnsureNotTargetted((s32)(intptr_t)obj);
}

static inline void jfgB06ControlPlayerStopAimAndLook(JfgB06Object *obj) {
    controlPlayerStopAimAndLook((s32)(intptr_t)obj);
}

static inline void jfgB06CameraDeleteOverrideObject(JfgB06Object *obj) {
    cameraDeleteOverrideObject((s32)(intptr_t)obj);
}

static inline void jfgB06StaticcamDelete(JfgB06Object *obj) {
    staticcamDelete((s32)(intptr_t)obj);
}

static inline void jfgB06DeleteMine(JfgB06Object *obj) {
    objDeleteMine((s32)(intptr_t)obj);
}

static inline void jfgB06StopSoundXYZ(OpaquePtr handle) {
    amSndStopXYZ((s32)(intptr_t)handle);
}

static inline void jfgB06CallDanglingJumpU8(u8 arg) {
    TrapDanglingJump((OpaquePtr)(uintptr_t)arg, NULL, 0.0f);
}

/* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
static inline void jfgB06StopSound(OpaquePtr handle) {
    (void)handle;
    amSndStop();
}

/* TODO: binary passes pointer in $a0; game_api.h types mmFree(void). */
static inline void jfgB06MmFree(OpaquePtr ptr) {
    (void)ptr;
    mmFree();
}

/* TODO: binary passes state pointer in $a0; game_api.h types lightKillGlowingLight(void). */
static inline void jfgB06KillGlowingLight(OpaquePtr state_ptr) {
    (void)state_ptr;
    lightKillGlowingLight();
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B06_H */
