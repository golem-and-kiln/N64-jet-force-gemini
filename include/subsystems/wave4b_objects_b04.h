#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B04_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B04_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed object instance, definition, hit/shadow/tether/laser/door state structs,
 * constants, and zero-cast ABI adapters for:
 *   - src/game/objects/animation_ops.c
 *   - src/game/objects/animation_part6.c
 *   - src/game/objects/object_spawn.c
 */

/* Common object type IDs and rendering constants. */
#define JFG_OBJ_TYPE_PLAYER              1
#define JFG_OBJ_TYPE_ACTOR               0x18
#define JFG_OBJ_TYPE_HIT_E6              0xE6
#define JFG_OBJ_MODEL_SPECIAL_1FB        0x1FB

#define JFG_DOOR_MODE_DOUBLE_SLIDE       3
#define JFG_DOOR_MODE_SCALE_OVERRIDE     5
#define JFG_DOOR_SUBPART_CENTER          0
#define JFG_DOOR_SUBPART_LEFT            1
#define JFG_DOOR_SUBPART_RIGHT           2

#define JFG_TUMBLE_LIFT_HEIGHT           24.0f

#define JFG_FLOAT_ONE_BITS               0x3F800000
#define JFG_GFX_KSEG0_WRAP_BASE          0x80000000U
#define JFG_GFX_CMD_VTX_LASER_BASE       0x040000BCU
#define JFG_GFX_CMD_VTX_LASER_FLAG_MASK  0x90U
#define JFG_GFX_CMD_VTX_LASER_ALIGN_MASK 0x6U
#define JFG_GFX_CMD_TRI_LASER_VTX        0x05F10100U
#define JFG_GFX_CMD_RDPPIPESYNC          0xE7000000U
#define JFG_GFX_CMD_SETPRIMCOLOR         0xFA000000U
#define JFG_GFX_CMD_SETENVCOLOR          0xFB000000U
#define JFG_GFX_PRIM_COLOR_LASER         0xFFFFFFC0U

#define JFG_LASER_TEX_MODE               0x206
#define JFG_LASER_BATCH_COUNT            3
#define JFG_LASER_VTX_BUF_COUNT          6
#define JFG_LASER_VTX_BUF_STRIDE         0x100
#define JFG_LASER_DL_BUF_COUNT           6
#define JFG_LASER_DL_BUF_STRIDE          0xB4
#define JFG_LASER_SPRITE_STYLE           6
#define JFG_LASER_SPRITE_ALPHA           0xC0U

#define JFG_TETHER_JOINT_COUNT           6
#define JFG_TETHER_SEGMENT_COUNT         5
#define JFG_TRACER_DEFAULT_WIDTH         8.0f
#define JFG_TRACER_DEFAULT_FLAGS         0x200
#define JFG_TRACER_ALPHA_MASK            0xFF

#define JFG_SIMPLE_OBJ_MODE_SCALED_ALPHA 5
#define JFG_SIMPLE_OBJ_FRAME_COUNT       2
#define JFG_SIMPLE_OBJ_FRAME_STRIDE      0x3C

#define JFG_OBJ_HEADER_SIZE              0xB4
#define JFG_OBJ_FLAG_ACTIVE              2
#define JFG_OBJ_FLAGS_DEF_MASK           0x20CU
#define JFG_OBJ_SPRITE_LOAD_FLAGS        0xA
#define JFG_OBJ_LOAD_FLAGS_MASK          0x7
#define JFG_OBJ_ALLOC_COLOR_TAG          0xFFFF

#define JFG_SHADOW_BASE_SIZE             0x20
#define JFG_SHADOW_PROJ_LARGE_EXTRA      0xBC
#define JFG_SHADOW_PROJ_SMALL_EXTRA      0x38
#define JFG_SHADOW_FLAG_PROJ_LARGE       0x08U
#define JFG_SHADOW_FLAG_PROJ_SMALL       0x10U
#define JFG_SHADOW_MP_FLAGS              5U
#define JFG_SHADOW_MP_MODE               1U

#define JFG_TRIGGER_TAG_MASK             0xFFFF0000U
#define JFG_TRIGGER_TAG_INIT             0xFFFF0000U
#define JFG_TRIGGER_TAG_SP_POS           0xFFFE0000U
#define JFG_TRIGGER_SLOT_STRIDE          0x24

#define JFG_HIT_HEADER_SIZE              0x44
#define JFG_HIT_SUBPART_STRIDE           0x34
#define JFG_HIT_SUBPART_FLAG_ACTIVE      0x80U
#define JFG_HIT_SUBPART_FLAG_CLEAR_MASK  0xBFU
#define JFG_HIT_E6_SUBPART_COUNT         0x28
#define JFG_HIT_E6_RADIUS                40.0f
#define JFG_HIT_E6_PARAM_2E              0x64

#define JFG_MODE_CFG_BYTE_SIZE           0x28
#define JFG_MODE_CFG_INIT_STATE          2
#define JFG_ANIM_STATE_INIT_SIZE         0x13C
#define JFG_ANIM_STATE_PARAM_SIZE        0x11C
#define JFG_FREED_RING_MASK              0xFU

/* Object type IDs handled by objPrintCustomObject. */
typedef enum JfgCustomObjType {
    JFG_CUSTOM_OBJ_SIMPLE_16    = 0x16,
    JFG_CUSTOM_OBJ_SHARD_CLUSTER = 0x24,
    JFG_CUSTOM_OBJ_TETHER_BEAM  = 0x25,
    JFG_CUSTOM_OBJ_SHOCKWAVE    = 0x28,
    JFG_CUSTOM_OBJ_OVERLAY_29   = 0x29,
    JFG_CUSTOM_OBJ_OVERLAY_3F   = 0x3F,
    JFG_CUSTOM_OBJ_SEVERED_LIMB = 0x40,
    JFG_CUSTOM_OBJ_OVERLAY_44   = 0x44,
    JFG_CUSTOM_OBJ_OVERLAY_52   = 0x52,
    JFG_CUSTOM_OBJ_OVERLAY_58   = 0x58,
    JFG_CUSTOM_OBJ_MODEL_7B     = 0x7B,
    JFG_CUSTOM_OBJ_OVERLAY_7F   = 0x7F,
    JFG_CUSTOM_OBJ_OVERLAY_8B   = 0x8B,
    JFG_CUSTOM_OBJ_OVERLAY_92   = 0x92,
    JFG_CUSTOM_OBJ_OVERLAY_97   = 0x97,
    JFG_CUSTOM_OBJ_LASER_MESH   = 0x98,
    JFG_CUSTOM_OBJ_CUSTOM_9D    = 0x9D,
    JFG_CUSTOM_OBJ_TRACER       = 0xA2,
    JFG_CUSTOM_OBJ_OVERLAY_AA   = 0xAA,
    JFG_CUSTOM_OBJ_OVERLAY_AB   = 0xAB,
    JFG_CUSTOM_OBJ_OVERLAY_AD   = 0xAD,
    JFG_CUSTOM_OBJ_OVERLAY_AE   = 0xAE
} JfgCustomObjType;

/* 8-byte trigger descriptor stored in JfgSpawnObjDef.trigger_descs_40. */
typedef struct JfgTriggerDesc {
    s32 word0; /* 0x00 */
    s32 word1; /* 0x04 */
} JfgTriggerDesc;

STATIC_ASSERT(sizeof(JfgTriggerDesc) == 8, "JfgTriggerDesc must be 8 bytes");

/* Object definition header referenced at obj->def_ptr (+0x40). */
typedef struct JfgSpawnObjDef {
    f32 base_scale;                 /* 0x00 */
    u8 reserved_04[0x10];           /* 0x04..0x13: TODO verify def header fields */
    u16 flags_14;                   /* 0x14 */
    u8 reserved_16[0x06];           /* 0x16..0x1B */
    s16 load_class_1C;              /* 0x1C */
    s8 is_sprite_1E;                /* 0x1E */
    s8 model_count_1F;              /* 0x1F */
    u8 reserved_20[0x02];           /* 0x20..0x21 */
    s8 trigger_count_22;            /* 0x22 */
    u8 reserved_23[0x0D];           /* 0x23..0x2F */
    s32 *model_ids_30;              /* 0x30 */
    u8 reserved_34[0x0C];           /* 0x34..0x3F */
    JfgTriggerDesc *trigger_descs_40; /* 0x40 */
    u8 reserved_44[0x10];           /* 0x44..0x53 */
    f32 shadow_height_54;           /* 0x54 */
    u8 reserved_58[0x09];           /* 0x58..0x60 */
    u8 shadow_flags_61;             /* 0x61 */
    u8 shadow_param_62;             /* 0x62 */
    u8 shadow_param_63;             /* 0x63 */
    s16 shadow_tex_id_64;           /* 0x64 */
    u16 shadow_param_66;            /* 0x66 */
    u8 reserved_68[0x44];           /* 0x68..0xAB: TODO verify def fields 0x68..0xAB */
    s32 *tex_list_AC;               /* 0xAC */
} JfgSpawnObjDef;

STATIC_ASSERT(offsetof(JfgSpawnObjDef, flags_14) == 0x14, "JfgSpawnObjDef.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, load_class_1C) == 0x1C, "JfgSpawnObjDef.load_class_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, is_sprite_1E) == 0x1E, "JfgSpawnObjDef.is_sprite_1E offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, model_count_1F) == 0x1F, "JfgSpawnObjDef.model_count_1F offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, trigger_count_22) == 0x22, "JfgSpawnObjDef.trigger_count_22 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpawnObjDef, model_ids_30) == 0x30, "JfgSpawnObjDef.model_ids_30 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, trigger_descs_40) == 0x40, "JfgSpawnObjDef.trigger_descs_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, shadow_height_54) == 0x54, "JfgSpawnObjDef.shadow_height_54 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, shadow_flags_61) == 0x61, "JfgSpawnObjDef.shadow_flags_61 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, shadow_tex_id_64) == 0x64, "JfgSpawnObjDef.shadow_tex_id_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjDef, tex_list_AC) == 0xAC, "JfgSpawnObjDef.tex_list_AC offset mismatch");
#endif

/* 12-byte hit subpart descriptor in JfgModelHeaderSlice.hit_defs_38. */
typedef struct JfgModelHitDef {
    u16 health_00;  /* 0x00 */
    s8 node_idx_02; /* 0x02 */
    u8 part_idx_03; /* 0x03 */
    u16 flags_04;   /* 0x04 */
    u16 armor_06;   /* 0x06 */
    f32 radius_08;  /* 0x08 */
} JfgModelHitDef;

STATIC_ASSERT(sizeof(JfgModelHitDef) == 0x0C, "JfgModelHitDef must be 12 bytes");
STATIC_ASSERT(offsetof(JfgModelHitDef, radius_08) == 0x08, "JfgModelHitDef.radius_08 offset mismatch");

/* Model header slice referenced by JfgModelInstSlice.model. */
typedef struct JfgModelHeaderSlice {
    u8 reserved_00[0x2F];       /* 0x00..0x2E: TODO verify model header fields */
    u8 hit_subpart_count_2F;    /* 0x2F */
    u8 reserved_30[0x08];       /* 0x30..0x37 */
    JfgModelHitDef *hit_defs_38; /* 0x38 */
} JfgModelHeaderSlice;

STATIC_ASSERT(offsetof(JfgModelHeaderSlice, hit_subpart_count_2F) == 0x2F, "JfgModelHeaderSlice.hit_subpart_count_2F offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModelHeaderSlice, hit_defs_38) == 0x38, "JfgModelHeaderSlice.hit_defs_38 offset mismatch");
#endif

/* Model instance slice storing the model header pointer at +0x00. */
typedef struct JfgModelInstSlice {
    JfgModelHeaderSlice *model; /* 0x00 */
} JfgModelInstSlice;

/* 52-byte runtime hit subpart entry initialized by objects_helper_8. */
typedef struct JfgHitSubpart {
    s16 state_00;          /* 0x00 */
    s16 state_02;          /* 0x02 */
    s16 state_04;          /* 0x04 */
    u16 health_06;         /* 0x06 */
    s8 node_idx_08;        /* 0x08 */
    u8 part_idx_09;        /* 0x09 */
    s16 timer_0A;          /* 0x0A */
    u8 reserved_0C[0x18];  /* 0x0C..0x23: TODO verify hit subpart fields */
    f32 radius_24;         /* 0x24 */
    f32 radius_28;         /* 0x28 */
    s16 damage_accum_2C;   /* 0x2C */
    s8 hit_flags_2E;       /* 0x2E */
    s8 armor_pct_2F;       /* 0x2F */
    u8 runtime_flags_30;   /* 0x30 */
    u8 reserved_31[0x03];  /* 0x31..0x33 */
} JfgHitSubpart;

STATIC_ASSERT(sizeof(JfgHitSubpart) == 0x34, "JfgHitSubpart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgHitSubpart, health_06) == 0x06, "JfgHitSubpart.health_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubpart, node_idx_08) == 0x08, "JfgHitSubpart.node_idx_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubpart, radius_24) == 0x24, "JfgHitSubpart.radius_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubpart, damage_accum_2C) == 0x2C, "JfgHitSubpart.damage_accum_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubpart, runtime_flags_30) == 0x30, "JfgHitSubpart.runtime_flags_30 offset mismatch");

/* Object hit state referenced at obj->hit_state (+0x4C). */
typedef struct JfgObjHitState {
    u8 reserved_00[0x0C];     /* 0x00..0x0B: TODO verify hit state header */
    Vec3f alt_pos_0C;         /* 0x0C */
    Vec3f default_pos_18;     /* 0x18 */
    u8 reserved_24[0x0E];     /* 0x24..0x31 */
    s16 subpart_count_32;     /* 0x32 */
    u8 reserved_34[0x0C];     /* 0x34..0x3F */
    JfgHitSubpart *subparts_40; /* 0x40 */
    JfgHitSubpart inline_subparts_44[1]; /* 0x44 */
} JfgObjHitState;

STATIC_ASSERT(offsetof(JfgObjHitState, alt_pos_0C) == 0x0C, "JfgObjHitState.alt_pos_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgObjHitState, default_pos_18) == 0x18, "JfgObjHitState.default_pos_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjHitState, subpart_count_32) == 0x32, "JfgObjHitState.subpart_count_32 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjHitState, subparts_40) == 0x40, "JfgObjHitState.subparts_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjHitState, inline_subparts_44) == 0x44, "JfgObjHitState.inline_subparts_44 offset mismatch");
#endif

/* Object shadow state referenced at obj->shadow_state (+0x50). */
typedef struct JfgObjShadowState {
    f32 height_00;        /* 0x00 */
    OpaquePtr tex_04;     /* 0x04 */
    s16 state_08;         /* 0x08 */
    u16 param_0A;         /* 0x0A */
    u8 flags_0C;          /* 0x0C */
    u8 mode_0D;           /* 0x0D */
    u8 param_0E;          /* 0x0E */
    s8 active_0F;         /* 0x0F */
    u8 reserved_10[0x0C]; /* 0x10..0x1B: TODO verify shadow state fields */
    OpaquePtr proj_buf_1C;/* 0x1C */
    u8 inline_buf_20[4];  /* 0x20 */
} JfgObjShadowState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjShadowState, flags_0C) == 0x0C, "JfgObjShadowState.flags_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgObjShadowState, proj_buf_1C) == 0x1C, "JfgObjShadowState.proj_buf_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgObjShadowState, inline_buf_20) == 0x20, "JfgObjShadowState.inline_buf_20 offset mismatch");
#endif

/* Animation state slice referenced at obj->anim_state_word (+0x5C). */
typedef struct JfgObjAnimState {
    u8 reserved_00[0x134]; /* 0x00..0x133: TODO verify anim state fields */
    s32 extra_param_134;   /* 0x134 */
} JfgObjAnimState;

STATIC_ASSERT(offsetof(JfgObjAnimState, extra_param_134) == 0x134, "JfgObjAnimState.extra_param_134 offset mismatch");

/* Tracer custom object state (obj_type == JFG_CUSTOM_OBJ_TRACER). */
typedef struct JfgTracerA2State {
    u8 reserved_00[0x63]; /* 0x00..0x62: TODO verify tracer state fields */
    u8 use_alt_pos_63;    /* 0x63 */
    u8 reserved_64[0x08]; /* 0x64..0x6B */
    f32 tracer_width_6C;  /* 0x6C */
} JfgTracerA2State;

STATIC_ASSERT(offsetof(JfgTracerA2State, use_alt_pos_63) == 0x63, "JfgTracerA2State.use_alt_pos_63 offset mismatch");
STATIC_ASSERT(offsetof(JfgTracerA2State, tracer_width_6C) == 0x6C, "JfgTracerA2State.tracer_width_6C offset mismatch");

/* Laser mesh custom object state (obj_type == JFG_CUSTOM_OBJ_LASER_MESH). */
typedef struct JfgLaserMeshState {
    u8 tri_bufs_000[JFG_LASER_VTX_BUF_COUNT][JFG_LASER_VTX_BUF_STRIDE]; /* 0x000..0x5FF */
    u8 vtx_bufs_600[JFG_LASER_DL_BUF_COUNT][JFG_LASER_DL_BUF_STRIDE];   /* 0x600..0xA37 */
    u8 reserved_A38[0x1C]; /* 0xA38..0xA53: TODO verify laser mesh fields */
    f32 sprite_scale_A54;  /* 0xA54 */
    u8 reserved_A58[0x1E]; /* 0xA58..0xA75 */
    s16 sprite_frame_A76;  /* 0xA76 */
    s16 active_flag_A78;   /* 0xA78 */
    u8 reserved_A7A[0x05]; /* 0xA7A..0xA7E */
    u8 has_sprite_A7F;     /* 0xA7F */
    u8 reserved_A80[0x03]; /* 0xA80..0xA82 */
    u8 color_idx_A83;      /* 0xA83 */
} JfgLaserMeshState;

STATIC_ASSERT(offsetof(JfgLaserMeshState, vtx_bufs_600) == 0x600, "JfgLaserMeshState.vtx_bufs_600 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserMeshState, sprite_scale_A54) == 0xA54, "JfgLaserMeshState.sprite_scale_A54 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserMeshState, sprite_frame_A76) == 0xA76, "JfgLaserMeshState.sprite_frame_A76 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserMeshState, active_flag_A78) == 0xA78, "JfgLaserMeshState.active_flag_A78 offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserMeshState, has_sprite_A7F) == 0xA7F, "JfgLaserMeshState.has_sprite_A7F offset mismatch");
STATIC_ASSERT(offsetof(JfgLaserMeshState, color_idx_A83) == 0xA83, "JfgLaserMeshState.color_idx_A83 offset mismatch");

/* 8-byte environment color pair table entry at gEngineDataVar_51. */
typedef struct JfgLaserColorPair {
    u32 env_color_0; /* 0x00 */
    u32 env_color_1; /* 0x04 */
} JfgLaserColorPair;

STATIC_ASSERT(sizeof(JfgLaserColorPair) == 8, "JfgLaserColorPair must be 8 bytes");

/* Tether beam custom object state (obj_type == JFG_CUSTOM_OBJ_TETHER_BEAM). */
typedef struct JfgTetherBeamState {
    OpaquePtr target_obj_00;             /* 0x00 */
    u8 reserved_04[0x0C];                /* 0x04..0x0F: TODO verify tether fields */
    s16 joint_ids_10[JFG_TETHER_JOINT_COUNT]; /* 0x10..0x1B */
    u8 reserved_1C[0x07];                /* 0x1C..0x22 */
    u8 skip_flag_23;                     /* 0x23 */
} JfgTetherBeamState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTetherBeamState, joint_ids_10) == 0x10, "JfgTetherBeamState.joint_ids_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgTetherBeamState, skip_flag_23) == 0x23, "JfgTetherBeamState.skip_flag_23 offset mismatch");
#endif

/* Simple custom object state (obj_type == JFG_CUSTOM_OBJ_SIMPLE_16). */
typedef struct JfgSimpleCustomObjState {
    u8 reserved_00[0x80];                                                  /* 0x00..0x7F */
    u8 frame_data_80[JFG_SIMPLE_OBJ_FRAME_COUNT][JFG_SIMPLE_OBJ_FRAME_STRIDE]; /* 0x80..0xF7 */
    s32 frame_param_F8;                                                    /* 0xF8 */
    u8 frame_idx_FC;                                                       /* 0xFC */
    u8 mode_FD;                                                            /* 0xFD */
    u8 reserved_FE[0x0E];                                                  /* 0xFE..0x10B */
    f32 scale_mul_10C;                                                     /* 0x10C */
    u32 alpha_num_110;                                                     /* 0x110 */
    u32 alpha_num_114;                                                     /* 0x114 */
} JfgSimpleCustomObjState;

STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, frame_data_80) == 0x80, "JfgSimpleCustomObjState.frame_data_80 offset mismatch");
STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, frame_param_F8) == 0xF8, "JfgSimpleCustomObjState.frame_param_F8 offset mismatch");
STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, frame_idx_FC) == 0xFC, "JfgSimpleCustomObjState.frame_idx_FC offset mismatch");
STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, mode_FD) == 0xFD, "JfgSimpleCustomObjState.mode_FD offset mismatch");
STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, scale_mul_10C) == 0x10C, "JfgSimpleCustomObjState.scale_mul_10C offset mismatch");
STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, alpha_num_110) == 0x110, "JfgSimpleCustomObjState.alpha_num_110 offset mismatch");
STATIC_ASSERT(offsetof(JfgSimpleCustomObjState, alpha_num_114) == 0x114, "JfgSimpleCustomObjState.alpha_num_114 offset mismatch");

/* Door state slice referenced at obj->state_ptr (+0x68) by objDrawDoor. */
typedef struct JfgDoorState {
    u8 reserved_00[0x04];  /* 0x00..0x03 */
    f32 scale_override_04; /* 0x04 */
    u8 reserved_08[0x2C];  /* 0x08..0x33: TODO verify door state fields */
    s16 open_offset_34;    /* 0x34 */
    u8 reserved_36[0x0C];  /* 0x36..0x41 */
    u8 door_mode_42;       /* 0x42 */
} JfgDoorState;

STATIC_ASSERT(offsetof(JfgDoorState, scale_override_04) == 0x04, "JfgDoorState.scale_override_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgDoorState, open_offset_34) == 0x34, "JfgDoorState.open_offset_34 offset mismatch");
STATIC_ASSERT(offsetof(JfgDoorState, door_mode_42) == 0x42, "JfgDoorState.door_mode_42 offset mismatch");

/* Player tumble state slice referenced at obj->state_ptr (+0x68) by objDoPlayerTumble. */
typedef struct JfgPlayerTumbleState {
    u8 reserved_00[0x64];  /* 0x00..0x63 */
    f32 base_y_offset_64;  /* 0x64 */
    u8 reserved_68[0xD8];  /* 0x68..0x13F: TODO verify player state fields */
    s16 tumble_rot_x_140;  /* 0x140 */
    s16 tumble_rot_z_142;  /* 0x142 */
    s16 tumble_rot_y_144;  /* 0x144 */
    s16 tumble_ref_y_146;  /* 0x146 */
} JfgPlayerTumbleState;

STATIC_ASSERT(offsetof(JfgPlayerTumbleState, base_y_offset_64) == 0x64, "JfgPlayerTumbleState.base_y_offset_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerTumbleState, tumble_rot_x_140) == 0x140, "JfgPlayerTumbleState.tumble_rot_x_140 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerTumbleState, tumble_rot_z_142) == 0x142, "JfgPlayerTumbleState.tumble_rot_z_142 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerTumbleState, tumble_rot_y_144) == 0x144, "JfgPlayerTumbleState.tumble_rot_y_144 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerTumbleState, tumble_ref_y_146) == 0x146, "JfgPlayerTumbleState.tumble_ref_y_146 offset mismatch");

/* Common object instance layout shared across animation_ops, animation_part6, and object_spawn. */
typedef struct JfgObjInstance {
    s16 rot_x;                        /* 0x00 */
    s16 rot_y;                        /* 0x02 */
    s16 rot_z;                        /* 0x04 */
    s16 flags_06;                     /* 0x06 */
    f32 scale;                        /* 0x08 */
    Vec3f pos;                        /* 0x0C */
    u8 reserved_18[0x14];             /* 0x18..0x2B */
    s16 obj_type_2C;                  /* 0x2C */
    u8 reserved_2E[0x0B];             /* 0x2E..0x38 */
    u8 alpha_39;                      /* 0x39 */
    s8 subpart_idx_3A;                /* 0x3A */
    u8 reserved_3B[0x05];             /* 0x3B..0x3F */
    JfgSpawnObjDef *def_ptr;          /* 0x40 */
    u8 reserved_44[0x04];             /* 0x44..0x47 */
    s16 obj_type;                     /* 0x48 */
    s16 model_id;                     /* 0x4A */
    JfgObjHitState *hit_state;        /* 0x4C */
    JfgObjShadowState *shadow_state;  /* 0x50 */
    u8 reserved_54[0x08];             /* 0x54..0x5B */
    s32 anim_state_word;              /* 0x5C */
    u8 reserved_60[0x08];             /* 0x60..0x67 */
    OpaquePtr state_ptr;              /* 0x68 */
    OpaquePtr *model_insts;           /* 0x6C */
    s32 trigger_buf_word;             /* 0x70 */
    u8 reserved_74[0x08];             /* 0x74..0x7B */
    BytePtr mode_cfg_7C;              /* 0x7C */
    u8 reserved_80[0x0C];             /* 0x80..0x8B */
    s32 runtime_flags;                /* 0x8C */
    u8 reserved_90[0x10];             /* 0x90..0x9F */
    u8 queued_for_removal;            /* 0xA0 */
    u8 reserved_A1[0x13];             /* 0xA1..0xB3 */
    OpaquePtr inline_model_insts[1];  /* 0xB4 */
} JfgObjInstance;

STATIC_ASSERT(offsetof(JfgObjInstance, flags_06) == 0x06, "JfgObjInstance.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, scale) == 0x08, "JfgObjInstance.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, pos) == 0x0C, "JfgObjInstance.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, obj_type_2C) == 0x2C, "JfgObjInstance.obj_type_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, alpha_39) == 0x39, "JfgObjInstance.alpha_39 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, subpart_idx_3A) == 0x3A, "JfgObjInstance.subpart_idx_3A offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, def_ptr) == 0x40, "JfgObjInstance.def_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjInstance, obj_type) == 0x48, "JfgObjInstance.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, model_id) == 0x4A, "JfgObjInstance.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, hit_state) == 0x4C, "JfgObjInstance.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, shadow_state) == 0x50, "JfgObjInstance.shadow_state offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, anim_state_word) == 0x5C, "JfgObjInstance.anim_state_word offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, state_ptr) == 0x68, "JfgObjInstance.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, model_insts) == 0x6C, "JfgObjInstance.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, trigger_buf_word) == 0x70, "JfgObjInstance.trigger_buf_word offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, mode_cfg_7C) == 0x7C, "JfgObjInstance.mode_cfg_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, runtime_flags) == 0x8C, "JfgObjInstance.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, queued_for_removal) == 0xA0, "JfgObjInstance.queued_for_removal offset mismatch");
STATIC_ASSERT(offsetof(JfgObjInstance, inline_model_insts) == 0xB4, "JfgObjInstance.inline_model_insts offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h signatures and global buffers. */
static inline JfgObjInstance *jfgObjFromRaw(BytePtr *raw) {
    return (JfgObjInstance *)(void *)raw;
}

static inline JfgObjInstance *jfgObjFromS32Ptr(s32 *raw) {
    return (JfgObjInstance *)(void *)raw;
}

static inline JfgSpawnObjDef *jfgDefFromS32Ptr(s32 *raw) {
    return (JfgSpawnObjDef *)(void *)raw;
}

static inline JfgObjAnimState *jfgAnimStateFromWord(s32 word) {
    return (JfgObjAnimState *)(intptr_t)word;
}

static inline JfgModelInstSlice *jfgModelInstFromOpaque(OpaquePtr raw) {
    return (JfgModelInstSlice *)raw;
}

static inline OpaquePtr jfgOpaqueFromWord(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline s32 jfgWordFromOpaque(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s16 jfgOpaqueToS16(OpaquePtr ptr) {
    return (s16)(intptr_t)ptr;
}

static inline OpaquePtr *jfgObjInlineModelInstsPtr(JfgObjInstance *obj) {
    return (OpaquePtr *)(void *)((u8 *)obj + JFG_OBJ_HEADER_SIZE);
}

static inline OpaquePtr jfgAlignShadowProjBuf(JfgObjShadowState *shadow) {
    uintptr_t aligned = ((uintptr_t)&shadow->inline_buf_20[0]) & ~(uintptr_t)3U;
    return (OpaquePtr)(aligned + 4U);
}

static inline s32 jfgPtrByteDiff(OpaquePtr end_ptr, OpaquePtr start_ptr) {
    return (s32)((const u8 *)end_ptr - (const u8 *)start_ptr);
}

static inline JfgHitSubpart *jfgHitSubpartsAfterHeader(OpaquePtr hit_raw, s32 byte_offset) {
    return (JfgHitSubpart *)(void *)((u8 *)hit_raw + byte_offset);
}

static inline OpaquePtr *jfgOpaqueArrayFromOpaque(OpaquePtr raw) {
    return (OpaquePtr *)raw;
}

static inline OpaquePtr *jfgOpaqueArrayFromBytePtrs(BytePtr *raw) {
    return (OpaquePtr *)(void *)raw;
}

static inline s32 *jfgFreedTagRing(void) {
    return &gEngineStateVar_107;
}

static inline void jfgEnsureNotTargettedObj(OpaquePtr obj_raw) {
    objEnsureNotTargetted((s32)(intptr_t)obj_raw);
}

static inline void jfgFreeTempModelArray(JfgObjInstance *temp_obj, s32 model_count, s32 is_sprite) {
    objects_helper_3((s32 *)(void *)temp_obj, model_count, is_sprite);
}

static inline const JfgLaserColorPair *jfgLaserColorTable(void) {
    return (const JfgLaserColorPair *)(const void *)&gEngineDataVar_51;
}

static inline u32 jfgKseg0ToSeg0(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_GFX_KSEG0_WRAP_BASE;
}

static inline void jfgObjEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)gEngineStateVar_80;
    gEngineStateVar_80 += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline s32 *jfgSimpleObjWordPtr(OpaquePtr raw) {
    return (s32 *)raw;
}

static inline s32 *jfgSimpleObjFramePtr(JfgSimpleCustomObjState *state, u8 frame_idx) {
    return (s32 *)(void *)&state->frame_data_80[frame_idx][0];
}

static inline s16 jfgDrawCustomSimpleObj(
    BytePtr *obj_raw,
    s32 *frame_data,
    s32 arg2,
    s32 *state_words,
    s32 arg4,
    s32 param_f8,
    s32 arg6,
    s32 arg7,
    s32 scale_bits,
    s32 alpha0,
    s32 alpha1
) {
    OpaquePtr res = objDrawSimpleObject(
        obj_raw, frame_data, arg2, state_words, arg4, param_f8, arg6, arg7, scale_bits, alpha0, alpha1
    );
    return (s16)(intptr_t)res;
}

static inline s16 jfgDrawCustomModel7B(BytePtr *obj_raw, s32 model_inst_word, s32 alpha) {
    OpaquePtr res = objDrawSimpleObject(
        obj_raw,
        &gEngineDataVar_49,
        4,
        &gEngineDataVar_50,
        2,
        model_inst_word,
        4,
        0,
        JFG_FLOAT_ONE_BITS,
        0,
        alpha
    );
    return (s16)(intptr_t)res;
}

static inline s16 jfgDrawCustomTracer(
    s32 model_inst_word,
    JfgTracerA2State *state,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 width,
    s32 color_word
) {
    OpaquePtr res = objDrawTracer(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (BytePtr *)(void *)&gEngineStateVar_82,
        model_inst_word,
        (s32 *)(void *)state,
        (BytePtr *)(void *)start_pos,
        (BytePtr *)(void *)end_pos,
        width,
        -1,
        color_word,
        JFG_TRACER_DEFAULT_FLAGS
    );
    return (s16)(intptr_t)res;
}

static inline void jfgDrawTetherTracer(
    s32 tex_word,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 width,
    s32 color_word
) {
    (void)objDrawTracer(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (BytePtr *)(void *)&gEngineStateVar_82,
        tex_word,
        &gEngineDataVar_48,
        (BytePtr *)(void *)start_pos,
        (BytePtr *)(void *)end_pos,
        width,
        -1,
        color_word,
        JFG_TRACER_DEFAULT_FLAGS
    );
}

static inline s16 jfgDrawCustomShockWave(OpaquePtr obj_raw) {
    return (s16)objDrawShockWave(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (s32 *)(void *)&gEngineStateVar_81,
        obj_raw
    );
}

static inline s16 jfgDrawCustomHelper17(BytePtr *obj_raw) {
    return (s16)objects_helper_17(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (BytePtr *)(void *)&gEngineStateVar_81,
        obj_raw
    );
}

static inline void jfgPushCustomModelMtx(BytePtr *obj_raw) {
    camPushModelMtx(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (s32 *)(void *)&gEngineStateVar_81,
        (s32)(intptr_t)obj_raw,
        1.0f,
        0.0f
    );
}

static inline void jfgPopCustomModelMtx(void) {
    camPopModelMtx((BytePtr *)(void *)&gEngineStateVar_80);
}

static inline void jfgSetCustomTex(s32 tex_word) {
    texDPTextureX(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (OpaquePtr)(intptr_t)tex_word,
        JFG_LASER_TEX_MODE,
        0
    );
}

static inline s16 jfgInitCustomTexDP(void) {
    return (s16)texDPInit((BytePtr *)(void *)&gEngineStateVar_80);
}

static inline void jfgDrawCustomSpriteDirect(
    s32 tex_word,
    s16 pos_x,
    s16 pos_y,
    s16 pos_z,
    s16 frame,
    f32 scale
) {
    camDoSpriteDirect(
        (BytePtr *)(void *)&gEngineStateVar_80,
        (s32 *)(void *)&gEngineStateVar_81,
        (BytePtr *)(void *)&gEngineStateVar_82,
        tex_word,
        pos_x,
        pos_y,
        pos_z,
        frame,
        scale,
        0,
        JFG_LASER_SPRITE_STYLE,
        JFG_LASER_SPRITE_ALPHA
    );
}

static inline s16 jfgCallCustomObjOverlay3(BytePtr *obj_raw) {
    /* TODO: overlay runlink callback takes (dl_ptr, mtx_ptr, obj);
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 obj_bits = (u32)(uintptr_t)obj_raw;
    f32 obj_arg = 0.0f;
    memcpy(&obj_arg, &obj_bits, sizeof(obj_arg));
    return (s16)TrapDanglingJump(&gEngineStateVar_80, (s32 *)(void *)&gEngineStateVar_81, obj_arg);
}

static inline s16 jfgCallCustomObjOverlay4(BytePtr *obj_raw) {
    /* TODO: overlay runlink callback takes (dl_ptr, mtx_ptr, vtx_ptr, obj);
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 vtx_bits = (u32)(uintptr_t)&gEngineStateVar_82;
    f32 vtx_arg = 0.0f;
    (void)obj_raw;
    memcpy(&vtx_arg, &vtx_bits, sizeof(vtx_arg));
    return (s16)TrapDanglingJump(&gEngineStateVar_80, (s32 *)(void *)&gEngineStateVar_81, vtx_arg);
}

static inline void jfgNotifyActorTargetBeforeTracer(OpaquePtr target_obj) {
    /* TODO: overlay runlink callback takes (target_obj);
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)TrapDanglingJump(target_obj, NULL, 0.0f);
}

static inline s32 jfgQueryTargetJointPos(OpaquePtr target_obj, s16 joint_id, Vec3f *out_pos) {
    /* TODO: overlay runlink callback takes (target_obj, joint_id, &x, &y, &z);
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 x_bits = (u32)(uintptr_t)&out_pos->x;
    f32 x_arg = 0.0f;
    memcpy(&x_arg, &x_bits, sizeof(x_arg));
    return TrapDanglingJump(target_obj, (s32 *)(intptr_t)joint_id, x_arg);
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B04_H */
