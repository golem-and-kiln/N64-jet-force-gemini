#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B07_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B07_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/ai/mod_ai_14_ops.c
 *   - src/game/modules/ai/mod_ai_15.c
 *   - src/game/modules/ai/mod_ai_15_helpers.c
 */

/* Common scale/hit/loop constants. */
#define JFG_B07_MIN_SCALE_BYTE          10.0f
#define JFG_B07_SCALE_DIVISOR           64.0f
#define JFG_B07_SCALE_INV               0.015625f
#define JFG_B07_BOUND_INIT_MIN          0x7D00
#define JFG_B07_BOUND_INIT_MAX          (-0x7D00)
#define JFG_B07_MODEL_BOUND_COUNT       6
#define JFG_B07_HIT_DEFAULT_RADIUS      32.0f
#define JFG_B07_HIT_FLAGS_DEFAULT       1U

/* Exit / setup / fog constants. */
#define JFG_EXIT_MIN_SIZE_PARAM         5
#define JFG_SETUP_DESTRUCT_TIMER_ARG    2
#define JFG_FOG_RADIUS_SCALE            8.0f

/* Door initialization constants. */
#define JFG_DOOR_MODE_ROTATE_Y_ONEWAY   4U
#define JFG_DOOR_MODE_ANIMATED          5U
#define JFG_DOOR_MODE_FAST_ROTATE       6U
#define JFG_DOOR_FAST_DIST_MULT         10U
#define JFG_DOOR_ROT_SPEED_ONEWAY       0x80
#define JFG_DOOR_ROT_SPEED_DEFAULT      0x100
#define JFG_DOOR_FLAG_LOCKED            8
#define JFG_DOOR_ANIM_NONE              0xFFU
#define JFG_DOOR_PARAM_28_DEFAULT       0xFF
#define JFG_DOOR_ROT_SNAP_MASK          0xFFF0U

/* Audio point / line flags. */
#define JFG_AUDIOPOINT_FLAG_LOOPED      9U
#define JFG_AUDIOPOINT_FLAG_ONESHOT     10U

/* Squadron / junction / patrol node constants. */
#define JFG_SQUAD_TYPE_SKIP_EXIT        4U
#define JFG_SQUAD_SUBTYPE_PATROL        6U
#define JFG_SQUAD_BEHAVIOUR_PATROL_ALT  0x1F
#define JFG_SQUAD_BASE_ROT_X            0xC000
#define JFG_OBJ_TYPE_AI_JUNCTION        0x1B

/* Spider spit particle pool constants. */
#define JFG_SPIDERSPIT_PARTICLE_COUNT   16U
#define JFG_SPIDERSPIT_ANGLE_MAX        0x10000
#define JFG_SPIDERSPIT_SPEED_MIN        0x96
#define JFG_SPIDERSPIT_SPEED_MAX        0xFF
#define JFG_SPIDERSPIT_POS_SHIFT        7
#define JFG_SPIDERSPIT_DEAD_FLAG        2U

/* 10-byte model vertex record. */
typedef struct JfgB07ModelVert {
    s16 x;                          /* 0x00 */
    s16 y;                          /* 0x02 */
    s16 z;                          /* 0x04 */
    u8 tail_06[4];                  /* 0x06..0x09 */
} JfgB07ModelVert;

STATIC_ASSERT(sizeof(JfgB07ModelVert) == 0x0A, "JfgB07ModelVert must be 10 bytes");
STATIC_ASSERT(offsetof(JfgB07ModelVert, y) == 0x02, "JfgB07ModelVert.y offset mismatch");

/* Model geometry header referenced by JfgB07ModelInst::model_data_00. */
typedef struct JfgB07ModelData {
    u8 reserved_00[0x12];           /* 0x00..0x11 */
    s16 vertex_count_12;            /* 0x12 */
    u8 reserved_14[0x08];           /* 0x14..0x1B */
    JfgB07ModelVert *src_verts_1C;  /* 0x1C */
    u8 reserved_20[0x2E];           /* 0x20..0x4D */
    s8 skip_scale_4E;               /* 0x4E */
} JfgB07ModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB07ModelData, vertex_count_12) == 0x12, "JfgB07ModelData.vertex_count_12 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ModelData, src_verts_1C) == 0x1C, "JfgB07ModelData.src_verts_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ModelData, skip_scale_4E) == 0x4E, "JfgB07ModelData.skip_scale_4E offset mismatch");
#endif

/* Per-instance model geometry and bounding box (0x8C..0x97). */
typedef struct JfgB07ModelInst {
    JfgB07ModelData *model_data_00; /* 0x00 */
    JfgB07ModelVert *dst_verts_04;  /* 0x04 */
    u8 reserved_08[0x84];           /* 0x08..0x8B */
    s16 bounds_8C[JFG_B07_MODEL_BOUND_COUNT]; /* 0x8C..0x97 */
} JfgB07ModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB07ModelInst, dst_verts_04) == 0x04, "JfgB07ModelInst.dst_verts_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ModelInst, bounds_8C) == 0x8C, "JfgB07ModelInst.bounds_8C offset mismatch");
#endif

/* Object definition header referenced by JfgB07Obj::def_ptr_40. */
typedef struct JfgB07ObjDef {
    f32 base_scale_00;              /* 0x00 */
    u8 reserved_04[0x1B];           /* 0x04..0x1E */
    s8 model_count_1F;              /* 0x1F */
    u8 reserved_20[0x34];           /* 0x20..0x53 */
    f32 extra_scale_54;             /* 0x54 */
} JfgB07ObjDef;

STATIC_ASSERT(offsetof(JfgB07ObjDef, model_count_1F) == 0x1F, "JfgB07ObjDef.model_count_1F offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ObjDef, extra_scale_54) == 0x54, "JfgB07ObjDef.extra_scale_54 offset mismatch");

/* Shared object instance layout for modules/ai init and control functions. */
typedef struct JfgB07Obj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x1C];           /* 0x18..0x33 */
    f32 radius_34;                  /* 0x34 */
    u8 reserved_38[0x02];           /* 0x38..0x39 */
    u8 subpart_idx_3A;              /* 0x3A */
    s8 anim_move_3B;                /* 0x3B */
    OpaquePtr rom_def_3C;           /* 0x3C */
    JfgB07ObjDef *def_ptr_40;       /* 0x40 */
    u8 reserved_44[0x04];           /* 0x44..0x47 */
    s16 obj_type;                   /* 0x48 */
    s16 model_id;                   /* 0x4A */
    OpaquePtr hit_state_4C;         /* 0x4C */
    f32 *extra_scale_50;            /* 0x50 */
    u8 reserved_54[0x14];           /* 0x54..0x67 */
    OpaquePtr state_ptr;            /* 0x68 */
    JfgB07ModelInst **model_insts;  /* 0x6C */
    u8 reserved_70[0x0C];           /* 0x70..0x7B */
    u8 *spit_flags_7C;              /* 0x7C */
    u8 reserved_80[0x08];           /* 0x80..0x87 */
    union {
        s32 param_s32;
        f32 fog_radius_sq;
    } field_88;                     /* 0x88 */
    s32 param_8C;                   /* 0x8C */
} JfgB07Obj;

STATIC_ASSERT(offsetof(JfgB07Obj, scale) == 0x08, "JfgB07Obj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, pos) == 0x0C, "JfgB07Obj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, radius_34) == 0x34, "JfgB07Obj.radius_34 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, subpart_idx_3A) == 0x3A, "JfgB07Obj.subpart_idx_3A offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB07Obj, def_ptr_40) == 0x40, "JfgB07Obj.def_ptr_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, obj_type) == 0x48, "JfgB07Obj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, extra_scale_50) == 0x50, "JfgB07Obj.extra_scale_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, state_ptr) == 0x68, "JfgB07Obj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, model_insts) == 0x6C, "JfgB07Obj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, spit_flags_7C) == 0x7C, "JfgB07Obj.spit_flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, field_88) == 0x88, "JfgB07Obj.field_88 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07Obj, param_8C) == 0x8C, "JfgB07Obj.param_8C offset mismatch");
#endif

/* Exit object setup descriptor and runtime state. */
typedef struct JfgB07ExitSetup {
    u8 reserved_00[0x12];           /* 0x00..0x11 */
    u8 size_12;                     /* 0x12 */
    u8 rot_x_13;                    /* 0x13 */
    u8 reserved_14;                 /* 0x14 */
    s8 param_15;                    /* 0x15 */
    u8 reserved_16[0x02];           /* 0x16..0x17 */
    s8 param_18;                    /* 0x18 */
    u8 reserved_19[0x02];           /* 0x19..0x1A */
    u8 rot_y_1B;                    /* 0x1B */
} JfgB07ExitSetup;

STATIC_ASSERT(offsetof(JfgB07ExitSetup, size_12) == 0x12, "JfgB07ExitSetup.size_12 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ExitSetup, param_18) == 0x18, "JfgB07ExitSetup.param_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ExitSetup, rot_y_1B) == 0x1B, "JfgB07ExitSetup.rot_y_1B offset mismatch");

typedef struct JfgB07ExitState {
    Vec3f normal;                   /* 0x00..0x0B */
    f32 plane_dist;                 /* 0x0C */
    s32 size_param;                 /* 0x10 */
    s16 param_14;                   /* 0x14 */
    s16 param_16;                   /* 0x16 */
} JfgB07ExitState;

STATIC_ASSERT(offsetof(JfgB07ExitState, plane_dist) == 0x0C, "JfgB07ExitState.plane_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ExitState, size_param) == 0x10, "JfgB07ExitState.size_param offset mismatch");
STATIC_ASSERT(offsetof(JfgB07ExitState, param_16) == 0x16, "JfgB07ExitState.param_16 offset mismatch");

/* Static camera setup descriptor. */
typedef struct JfgB07StaticCamSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    s16 rot_z_0A;                   /* 0x0A */
    s16 rot_y_0C;                   /* 0x0C */
    s16 rot_x_0E;                   /* 0x0E */
} JfgB07StaticCamSetup;

STATIC_ASSERT(offsetof(JfgB07StaticCamSetup, rot_x_0E) == 0x0E, "JfgB07StaticCamSetup.rot_x_0E offset mismatch");

/* Level setup marker descriptor. */
typedef struct JfgB07SetupObjSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 param_0A;                    /* 0x0A */
    u8 param_0B;                    /* 0x0B */
    u8 rot_x_0C;                    /* 0x0C */
} JfgB07SetupObjSetup;

STATIC_ASSERT(offsetof(JfgB07SetupObjSetup, rot_x_0C) == 0x0C, "JfgB07SetupObjSetup.rot_x_0C offset mismatch");

/* Door setup descriptor, runtime state, and audio preset lookup table entry. */
typedef struct JfgB07DoorSetup {
    s16 obj_id_00;                  /* 0x00 */
    u8 reserved_02[0x08];           /* 0x02..0x09 */
    s16 rot_x_0A;                   /* 0x0A */
    s16 rot_limit_0C;               /* 0x0C */
    u8 slide_limit_0E;              /* 0x0E */
    u8 subpart_0F;                  /* 0x0F */
    u8 open_dist_10;                /* 0x10 */
    u8 door_mode_11;                /* 0x11 */
    u8 key_level_12;                /* 0x12 */
    u8 scale_13;                    /* 0x13 */
    u8 door_id_14;                  /* 0x14 */
    u8 slide_speed_15;              /* 0x15 */
    u8 scale_override_16;           /* 0x16 */
    u8 init_param_17;               /* 0x17 */
    s16 rot_y_18;                   /* 0x18 */
    u8 open_anim_speed_1A;          /* 0x1A */
    u8 close_anim_speed_1B;         /* 0x1B */
    u8 idle_open_speed_1C;          /* 0x1C */
    u8 idle_close_speed_1D;         /* 0x1D */
    u8 open_anim_idx_1E;            /* 0x1E */
    u8 close_anim_idx_1F;           /* 0x1F */
    u8 idle_open_anim_20;           /* 0x20 */
    u8 idle_close_anim_21;          /* 0x21 */
    u8 char_lock_mask_22;           /* 0x22 */
} JfgB07DoorSetup;

STATIC_ASSERT(offsetof(JfgB07DoorSetup, rot_y_18) == 0x18, "JfgB07DoorSetup.rot_y_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07DoorSetup, char_lock_mask_22) == 0x22, "JfgB07DoorSetup.char_lock_mask_22 offset mismatch");

typedef struct JfgB07DoorState {
    f32 base_y_00;                  /* 0x00 */
    f32 scale_override_04;          /* 0x04 */
    s32 sfx_handle_08;              /* 0x08 */
    s32 move_sfx_handle_0C;         /* 0x0C */
    s32 rot_offset_10;              /* 0x10 */
    f32 open_anim_speed_14;         /* 0x14 */
    f32 close_anim_speed_18;        /* 0x18 */
    f32 idle_open_speed_1C;         /* 0x1C */
    f32 idle_close_speed_20;        /* 0x20 */
    f32 cur_anim_speed_24;          /* 0x24 */
    s32 param_28;                   /* 0x28 */
    s16 rot_limit_2C;               /* 0x2C */
    s16 base_rot_x_2E;              /* 0x2E */
    s16 base_rot_y_30;              /* 0x30 */
    s16 rot_speed_32;               /* 0x32 */
    s16 open_offset_34;             /* 0x34 */
    s16 slide_limit_36;             /* 0x36 */
    s16 open_sfx_38;                /* 0x38 */
    s16 move_sfx_3A;                /* 0x3A */
    s16 stop_sfx_3C;                /* 0x3C */
    s16 flags_3E;                   /* 0x3E */
    u16 open_dist_40;               /* 0x40 */
    u8 door_mode_42;                /* 0x42 */
    u8 key_level_43;                /* 0x43 */
    u8 door_id_44;                  /* 0x44 */
    u8 slide_speed_45;              /* 0x45 */
    u8 open_anim_idx_46;            /* 0x46 */
    u8 close_anim_idx_47;           /* 0x47 */
    u8 idle_open_anim_48;           /* 0x48 */
    u8 idle_close_anim_49;          /* 0x49 */
    s8 lock_count_4A;               /* 0x4A */
    u8 char_lock_mask_4B;           /* 0x4B */
} JfgB07DoorState;

STATIC_ASSERT(offsetof(JfgB07DoorState, param_28) == 0x28, "JfgB07DoorState.param_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07DoorState, rot_speed_32) == 0x32, "JfgB07DoorState.rot_speed_32 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07DoorState, open_sfx_38) == 0x38, "JfgB07DoorState.open_sfx_38 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07DoorState, char_lock_mask_4B) == 0x4B, "JfgB07DoorState.char_lock_mask_4B offset mismatch");

typedef struct JfgB07DoorAudioPreset {
    s16 open_sfx;                   /* 0x00 */
    s16 move_sfx;                   /* 0x02 */
    s16 stop_sfx;                   /* 0x04 */
    s16 obj_ids[1];                 /* 0x06.. (-1 terminated) */
} JfgB07DoorAudioPreset;

STATIC_ASSERT(offsetof(JfgB07DoorAudioPreset, obj_ids) == 0x06, "JfgB07DoorAudioPreset.obj_ids offset mismatch");

/* Door switch setup descriptor and runtime state. */
typedef struct JfgB07DoorSwitchSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 rot_x_0A;                    /* 0x0A */
    u8 rot_y_0B;                    /* 0x0B */
    u8 rot_z_0C;                    /* 0x0C */
    u8 scale_0D;                    /* 0x0D */
    u8 pending_flag_0E;             /* 0x0E */
    u8 switch_mode_0F;                     /* 0x0F */
} JfgB07DoorSwitchSetup;

STATIC_ASSERT(offsetof(JfgB07DoorSwitchSetup, switch_mode_0F) == 0x0F, "JfgB07DoorSwitchSetup.switch_mode_0F offset mismatch");

typedef struct JfgB07DoorSwitchState {
    f32 anim_rate_00;               /* 0x00 */
    OpaquePtr linked_door_04;       /* 0x04 */
    s8 frame_state_08;              /* 0x08 */
    u8 pending_flag_09;             /* 0x09 */
    u8 delay_timer_0A;              /* 0x0A */
    s8 ditty_pending_0B;            /* 0x0B */
    u8 switch_mode_0C;                     /* 0x0C */
} JfgB07DoorSwitchState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB07DoorSwitchState, switch_mode_0C) == 0x0C, "JfgB07DoorSwitchState.switch_mode_0C offset mismatch");
#endif

/* Fog and sky setup descriptors. */
typedef struct JfgB07FogSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 radius_0A;                   /* 0x0A */
} JfgB07FogSetup;

typedef struct JfgB07SkySetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 param_0A;                    /* 0x0A */
    u8 param_0B;                    /* 0x0B */
} JfgB07SkySetup;

/* Audio point setup descriptor and runtime state. */
typedef struct JfgB07AudioPointSetup {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    s16 pos_x_04;                   /* 0x04 */
    s16 pos_y_06;                   /* 0x06 */
    s16 pos_z_08;                   /* 0x08 */
    u16 sound_id_0A;                /* 0x0A */
    u16 range_0C;                   /* 0x0C */
    u8 max_vol_0E;                  /* 0x0E */
    u8 min_vol_0F;                  /* 0x0F */
    u8 pitch_10;                    /* 0x10 */
    u8 falloff_type_11;             /* 0x11 */
    u8 owner_param_12;              /* 0x12 */
} JfgB07AudioPointSetup;

STATIC_ASSERT(offsetof(JfgB07AudioPointSetup, owner_param_12) == 0x12, "JfgB07AudioPointSetup.owner_param_12 offset mismatch");

typedef struct JfgB07AudioPointState {
    u16 sound_id_00;                /* 0x00 */
    u16 range_02;                   /* 0x02 */
    u8 max_vol_04;                  /* 0x04 */
    u8 min_vol_05;                  /* 0x05 */
    u8 pitch_06;                    /* 0x06 */
    u8 reserved_07;                 /* 0x07 */
    BytePtr handle_08;              /* 0x08 */
    u8 falloff_type_0C;             /* 0x0C */
    u8 owner_param_0D;              /* 0x0D */
} JfgB07AudioPointState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB07AudioPointState, handle_08) == 0x08, "JfgB07AudioPointState.handle_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07AudioPointState, owner_param_0D) == 0x0D, "JfgB07AudioPointState.owner_param_0D offset mismatch");
#endif

/* Audio line setup descriptor and runtime state. */
typedef struct JfgB07AudioLineSetup {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    s16 pos_x_04;                   /* 0x04 */
    s16 pos_y_06;                   /* 0x06 */
    s16 pos_z_08;                   /* 0x08 */
    u8 line_id_0A;                  /* 0x0A */
    u8 max_vol_0B;                  /* 0x0B */
    u16 sound_id_0C;                /* 0x0C */
    u8 falloff_type_0E;             /* 0x0E */
    u8 owner_param_0F;              /* 0x0F */
    u16 range_10;                   /* 0x10 */
    u8 min_vol_12;                  /* 0x12 */
    u8 pitch_13;                    /* 0x13 */
    u8 unused_14;                   /* 0x14 */
    u8 vertex_idx_15;               /* 0x15 */
} JfgB07AudioLineSetup;

STATIC_ASSERT(offsetof(JfgB07AudioLineSetup, vertex_idx_15) == 0x15, "JfgB07AudioLineSetup.vertex_idx_15 offset mismatch");

typedef struct JfgB07AudioLineState {
    u8 line_id_00;                  /* 0x00 */
    u8 reserved_01;                 /* 0x01 */
    u16 sound_id_02;                /* 0x02 */
    u16 range_04;                   /* 0x04 */
    u8 reserved_06[0x02];           /* 0x06..0x07 */
    s32 handle_08;                  /* 0x08 */
    u8 falloff_type_0C;             /* 0x0C */
    u8 owner_param_0D;              /* 0x0D */
    u8 max_vol_0E;                  /* 0x0E */
    u8 min_vol_0F;                  /* 0x0F */
    u8 pitch_10;                    /* 0x10 */
    u8 unused_11;                   /* 0x11 */
    u8 vertex_idx_12;               /* 0x12 */
} JfgB07AudioLineState;

STATIC_ASSERT(offsetof(JfgB07AudioLineState, vertex_idx_12) == 0x12, "JfgB07AudioLineState.vertex_idx_12 offset mismatch");

/* Texture scroll setup descriptor, runtime state, and track header slice. */
typedef struct JfgB07TexScrollSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    s16 tex_idx_0A;                 /* 0x0A */
    s8 speed_u_0C;                  /* 0x0C */
    s8 speed_v_0D;                  /* 0x0D */
} JfgB07TexScrollSetup;

STATIC_ASSERT(offsetof(JfgB07TexScrollSetup, speed_v_0D) == 0x0D, "JfgB07TexScrollSetup.speed_v_0D offset mismatch");

typedef struct JfgB07TexScrollState {
    s16 tex_idx_00;                 /* 0x00 */
    s16 reserved_02;                /* 0x02 */
    s16 speed_u_04;                 /* 0x04 */
    s16 speed_v_06;                 /* 0x06 */
    s16 accum_u_08;                 /* 0x08 */
    s16 accum_v_0A;                 /* 0x0A */
} JfgB07TexScrollState;

STATIC_ASSERT(offsetof(JfgB07TexScrollState, accum_v_0A) == 0x0A, "JfgB07TexScrollState.accum_v_0A offset mismatch");

typedef struct JfgB07TrackHeader {
    u8 reserved_00[0x18];           /* 0x00..0x17 */
    s16 tex_count_18;               /* 0x18 */
} JfgB07TrackHeader;

STATIC_ASSERT(offsetof(JfgB07TrackHeader, tex_count_18) == 0x18, "JfgB07TrackHeader.tex_count_18 offset mismatch");

/* Spline camera node setup descriptor and runtime state. */
typedef struct JfgB07SplineCamNodeSetup {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    s16 pos_x_04;                   /* 0x04 */
    s16 pos_y_06;                   /* 0x06 */
    s16 pos_z_08;                   /* 0x08 */
    u8 spline_id_0A;                /* 0x0A */
    u8 node_idx_0B;                 /* 0x0B */
    u8 duration_0C;                 /* 0x0C */
    u8 flags_0D;                    /* 0x0D */
    u8 flags_0E;                    /* 0x0E */
    u8 ch0_val_0F;                  /* 0x0F */
    u8 reserved_10[0x02];           /* 0x10..0x11 */
    u8 ch1_val_12;                  /* 0x12 */
    u8 reserved_13[0x02];           /* 0x13..0x14 */
    u8 ch2_val_15;                  /* 0x15 */
    u8 reserved_16[0x02];           /* 0x16..0x17 */
    s16 target_x_18;                /* 0x18 */
    s16 target_y_1A;                /* 0x1A */
    s16 target_z_1C;                /* 0x1C */
    u16 val_1E;                     /* 0x1E */
    u16 val_20;                     /* 0x20 */
    u16 val_22;                     /* 0x22 */
    u8 speed_24;                    /* 0x24 */
} JfgB07SplineCamNodeSetup;

STATIC_ASSERT(offsetof(JfgB07SplineCamNodeSetup, target_x_18) == 0x18, "JfgB07SplineCamNodeSetup.target_x_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SplineCamNodeSetup, speed_24) == 0x24, "JfgB07SplineCamNodeSetup.speed_24 offset mismatch");

typedef struct JfgB07SplineCamNodeState {
    u8 spline_id_00;                /* 0x00 */
    u8 node_idx_01;                 /* 0x01 */
    s16 duration_02;                /* 0x02 */
    f32 speed_04;                   /* 0x04 */
    Vec3f pos_08;                   /* 0x08..0x13 */
    Vec3f target_14;                /* 0x14..0x1F */
    Vec3f values_20;                /* 0x20..0x2B */
    u8 ch0_val_2C;                  /* 0x2C */
    s8 ch0_flag_d_2D;               /* 0x2D */
    s8 ch0_flag_e_2E;               /* 0x2E */
    u8 reserved_2F[0x09];           /* 0x2F..0x37 */
    u8 ch1_val_38;                  /* 0x38 */
    s8 ch1_flag_d_39;               /* 0x39 */
    s8 ch1_flag_e_3A;               /* 0x3A */
    u8 reserved_3B[0x09];           /* 0x3B..0x43 */
    u8 ch2_val_44;                  /* 0x44 */
    s8 ch2_flag_d_45;               /* 0x45 */
    s8 ch2_flag_e_46;               /* 0x46 */
} JfgB07SplineCamNodeState;

STATIC_ASSERT(offsetof(JfgB07SplineCamNodeState, values_20) == 0x20, "JfgB07SplineCamNodeState.values_20 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SplineCamNodeState, ch1_val_38) == 0x38, "JfgB07SplineCamNodeState.ch1_val_38 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SplineCamNodeState, ch2_flag_e_46) == 0x46, "JfgB07SplineCamNodeState.ch2_flag_e_46 offset mismatch");

/* Hit-static setup descriptor. */
typedef struct JfgB07HitStaticSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 subpart_0A;                  /* 0x0A */
    u8 scale_0B;                    /* 0x0B */
    u8 rot_x_0C;                    /* 0x0C */
} JfgB07HitStaticSetup;

STATIC_ASSERT(offsetof(JfgB07HitStaticSetup, rot_x_0C) == 0x0C, "JfgB07HitStaticSetup.rot_x_0C offset mismatch");

/* Camera override setup descriptor and runtime state. */
typedef struct JfgB07OverrideCamSetup {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 base_y_06;                  /* 0x06 */
    u8 reserved_08[0x02];           /* 0x08..0x09 */
    u16 param_0A;                   /* 0x0A */
    u16 param_0C;                   /* 0x0C */
    u16 param_0E;                   /* 0x0E */
    s16 look_x_10;                  /* 0x10 */
    s16 look_y_12;                  /* 0x12 */
    s16 off_x_14;                   /* 0x14 */
    s16 off_y_16;                   /* 0x16 */
    s16 off_z_18;                   /* 0x18 */
    s16 range_y_a_1A;               /* 0x1A */
    s16 range_y_b_1C;               /* 0x1C */
} JfgB07OverrideCamSetup;

STATIC_ASSERT(offsetof(JfgB07OverrideCamSetup, range_y_b_1C) == 0x1C, "JfgB07OverrideCamSetup.range_y_b_1C offset mismatch");

typedef struct JfgB07OverrideCamState {
    f32 param_00;                   /* 0x00 */
    f32 max_y_a_04;                 /* 0x04 */
    f32 min_y_a_08;                 /* 0x08 */
    f32 param_0C;                   /* 0x0C */
    f32 max_y_b_10;                 /* 0x10 */
    f32 min_y_b_14;                 /* 0x14 */
    s32 param_18;                   /* 0x18 */
    f32 look_x_1C;                  /* 0x1C */
    f32 look_y_20;                  /* 0x20 */
    Vec3f world_pos_24;             /* 0x24..0x2F */
} JfgB07OverrideCamState;

STATIC_ASSERT(offsetof(JfgB07OverrideCamState, world_pos_24) == 0x24, "JfgB07OverrideCamState.world_pos_24 offset mismatch");

/* AI point setup descriptor and runtime state. */
typedef struct JfgB07AIPointSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 param_0A;                    /* 0x0A */
    u8 param_0B;                    /* 0x0B */
    u8 param_0C;                    /* 0x0C */
    u8 param_0D;                    /* 0x0D */
    u8 param_0E;                    /* 0x0E */
    u8 param_0F;                    /* 0x0F */
    u8 param_10;                    /* 0x10 */
    u8 param_11;                    /* 0x11 */
    u8 param_12;                    /* 0x12 */
} JfgB07AIPointSetup;

typedef struct JfgB07AIPointState {
    u8 param_00;                    /* 0x00 */
    u8 param_01;                    /* 0x01 */
    u8 param_02;                    /* 0x02 */
    u8 param_03;                    /* 0x03 */
    u8 param_04;                    /* 0x04 */
    s8 param_05;                    /* 0x05 */
    u8 param_06;                    /* 0x06 */
    u8 reserved_07;                 /* 0x07 */
    u8 param_08;                    /* 0x08 */
    u8 param_09;                    /* 0x09 */
    u8 param_0A;                    /* 0x0A */
} JfgB07AIPointState;

STATIC_ASSERT(offsetof(JfgB07AIPointState, param_0A) == 0x0A, "JfgB07AIPointState.param_0A offset mismatch");

/* Squadron setup descriptor, runtime state, and patrol node slice. */
typedef struct JfgB07SquadronSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 squad_flags_0A;              /* 0x0A */
    u8 group_id_0B;                 /* 0x0B */
    u8 param_0C;                    /* 0x0C */
    u8 param_0D;                    /* 0x0D */
    u8 param_0E;                    /* 0x0E */
    u8 param_0F;                    /* 0x0F */
    u8 param_10;                    /* 0x10 */
    u8 param_11;                    /* 0x11 */
    u8 param_12;                    /* 0x12 */
    u8 param_13;                    /* 0x13 */
    u8 param_14;                    /* 0x14 */
    u8 param_15;                    /* 0x15 */
    u8 param_16;                    /* 0x16 */
    u8 param_17;                    /* 0x17 */
    u8 param_18;                    /* 0x18 */
    u8 param_19;                    /* 0x19 */
    s8 param_1A;                    /* 0x1A */
    s8 param_1B;                    /* 0x1B */
    s8 param_1C;                    /* 0x1C */
    u8 param_1D;                    /* 0x1D */
    u8 param_1E;                    /* 0x1E */
    s8 param_1F;                    /* 0x1F */
    s8 param_20;                    /* 0x20 */
    s8 param_21;                    /* 0x21 */
    u8 param_22;                    /* 0x22 */
    u8 param_23;                    /* 0x23 */
    u8 param_24;                    /* 0x24 */
    s8 param_25;                    /* 0x25 */
    s8 param_26;                    /* 0x26 */
    s8 param_27;                    /* 0x27 */
    u8 param_28;                    /* 0x28 */
    u8 param_29;                    /* 0x29 */
    u8 param_2A;                    /* 0x2A */
    u8 param_2B;                    /* 0x2B */
    u8 param_2C;                    /* 0x2C */
    u8 squad_id_2D;                 /* 0x2D */
    u8 param_2E;                    /* 0x2E */
    u8 param_2F;                    /* 0x2F */
    u8 param_30;                    /* 0x30 */
    u8 door_id_31;                  /* 0x31 */
    u8 param_32;                    /* 0x32 */
    u8 param_33;                    /* 0x33 */
    u8 param_34;                    /* 0x34 */
    u8 param_35;                    /* 0x35 */
    u16 subtype_36;                 /* 0x36 */
    s8 param_38;                    /* 0x38 */
    s8 param_39;                    /* 0x39 */
    u16 flags_3A;                   /* 0x3A */
    u8 param_3C;                    /* 0x3C */
    u8 param_3D;                    /* 0x3D */
    u8 param_3E;                    /* 0x3E */
    s8 param_3F;                    /* 0x3F */
    u16 param_40;                   /* 0x40 */
} JfgB07SquadronSetup;

STATIC_ASSERT(offsetof(JfgB07SquadronSetup, subtype_36) == 0x36, "JfgB07SquadronSetup.subtype_36 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SquadronSetup, param_40) == 0x40, "JfgB07SquadronSetup.param_40 offset mismatch");

typedef struct JfgB07SquadronState {
    s8 active_level_00;             /* 0x00 */
    u8 group_id_01;                 /* 0x01 */
    u8 param_02;                    /* 0x02 */
    u8 param_03;                    /* 0x03 */
    u8 param_04;                    /* 0x04 */
    u8 param_05;                    /* 0x05 */
    u8 param_06;                    /* 0x06 */
    u8 param_07;                    /* 0x07 */
    u8 param_08;                    /* 0x08 */
    u8 param_09;                    /* 0x09 */
    u8 param_0A;                    /* 0x0A */
    u8 param_0B;                    /* 0x0B */
    u8 param_0C;                    /* 0x0C */
    u8 param_0D;                    /* 0x0D */
    u8 param_0E;                    /* 0x0E */
    u8 param_0F;                    /* 0x0F */
    s8 param_10;                    /* 0x10 */
    s8 param_11;                    /* 0x11 */
    s8 param_12;                    /* 0x12 */
    u8 param_13;                    /* 0x13 */
    u8 param_14;                    /* 0x14 */
    s8 param_15;                    /* 0x15 */
    s8 param_16;                    /* 0x16 */
    s8 param_17;                    /* 0x17 */
    u8 param_18;                    /* 0x18 */
    u8 param_19;                    /* 0x19 */
    u8 behavior_flags_1A;           /* 0x1A */
    s8 param_1B;                    /* 0x1B */
    s8 param_1C;                    /* 0x1C */
    s8 param_1D;                    /* 0x1D */
    u8 param_1E;                    /* 0x1E */
    u8 param_1F;                    /* 0x1F */
    u8 param_20;                    /* 0x20 */
    u8 param_21;                    /* 0x21 */
    u8 param_22;                    /* 0x22 */
    u8 param_23;                    /* 0x23 */
    s8 param_24;                    /* 0x24 */
    s8 param_25;                    /* 0x25 */
    u8 param_26;                    /* 0x26 */
    u8 param_27;                    /* 0x27 */
    s16 flags_28;                   /* 0x28 */
    s16 param_2A;                   /* 0x2A */
    u16 subtype_2C;                 /* 0x2C */
    s16 turn_steps_2E;              /* 0x2E */
    u8 reserved_30[0x03];           /* 0x30..0x32 */
    s8 behaviour_33;                /* 0x33 */
    u8 sub_flags_34;                /* 0x34 */
    s8 param_35;                    /* 0x35 */
    s8 param_36;                    /* 0x36 */
    s8 param_37;                    /* 0x37 */
    s8 param_38;                    /* 0x38 */
    s8 param_39;                    /* 0x39 */
    s16 param_3A;                   /* 0x3A */
    s16 param_3C;                   /* 0x3C */
    u8 reserved_3E[0x02];           /* 0x3E..0x3F */
    s16 target_x_40;                /* 0x40 */
    s16 target_y_42;                /* 0x42 */
    s16 target_z_44;                /* 0x44 */
    u8 reserved_46[0x02];           /* 0x46..0x47 */
    Vec3f home_pos_48;              /* 0x48..0x53 */
    s32 param_54;                   /* 0x54 */
    OpaquePtr parent_obj_58;        /* 0x58 */
    OpaquePtr partner_squad_5C;     /* 0x5C */
    u8 param_60;                    /* 0x60 */
    u8 param_61;                    /* 0x61 */
    u8 param_62;                    /* 0x62 */
    s8 count_63;                    /* 0x63 */
    u8 squad_id_64;                 /* 0x64 */
    s8 param_65;                    /* 0x65 */
    s16 start_x_66;                 /* 0x66 */
    s16 start_y_68;                 /* 0x68 */
    s16 start_z_6A;                 /* 0x6A */
    f32 lerp_t_6C;                  /* 0x6C */
    f32 lerp_step_70;               /* 0x70 */
    s8 param_74;                    /* 0x74 */
    u8 door_id_75;                  /* 0x75 */
    u8 param_76;                    /* 0x76 */
    s8 param_77;                    /* 0x77 */
    s8 param_78;                    /* 0x78 */
    u8 reserved_79;                 /* 0x79 */
    s8 param_7A;                    /* 0x7A */
    u8 param_7B;                    /* 0x7B */
    u8 reserved_7C[0x16];           /* 0x7C..0x91 */
    u16 param_92;                   /* 0x92 */
} JfgB07SquadronState;

STATIC_ASSERT(offsetof(JfgB07SquadronState, behavior_flags_1A) == 0x1A, "JfgB07SquadronState.behavior_flags_1A offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SquadronState, subtype_2C) == 0x2C, "JfgB07SquadronState.subtype_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SquadronState, home_pos_48) == 0x48, "JfgB07SquadronState.home_pos_48 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB07SquadronState, partner_squad_5C) == 0x5C, "JfgB07SquadronState.partner_squad_5C offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SquadronState, squad_id_64) == 0x64, "JfgB07SquadronState.squad_id_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgB07SquadronState, param_92) == 0x92, "JfgB07SquadronState.param_92 offset mismatch");
#endif

/* 52-byte patrol node entry in PatrolNodes. */
typedef struct JfgB07PatrolNode {
    u8 reserved_00[0x17];           /* 0x00..0x16 */
    u8 flags_17;                    /* 0x17 */
    u8 reserved_18[0x1C];           /* 0x18..0x33 */
} JfgB07PatrolNode;

STATIC_ASSERT(sizeof(JfgB07PatrolNode) == 0x34, "JfgB07PatrolNode must be 52 bytes");
STATIC_ASSERT(offsetof(JfgB07PatrolNode, flags_17) == 0x17, "JfgB07PatrolNode.flags_17 offset mismatch");

/* AI junction setup descriptor and runtime state. */
typedef struct JfgB07AIJunctionSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 link_tag_0A;                 /* 0x0A */
} JfgB07AIJunctionSetup;

typedef struct JfgB07AIJunctionState {
    u8 reserved_00[0x10];           /* 0x00..0x0F */
    u8 flags_10;                    /* 0x10 */
    u8 link_tag_11;                 /* 0x11 */
} JfgB07AIJunctionState;

STATIC_ASSERT(offsetof(JfgB07AIJunctionState, link_tag_11) == 0x11, "JfgB07AIJunctionState.link_tag_11 offset mismatch");

/* Spider spit runtime state and 12-byte particle pool entry. */
typedef struct JfgB07SpiderSpitState {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    s16 timer_04;                   /* 0x04 */
} JfgB07SpiderSpitState;

STATIC_ASSERT(offsetof(JfgB07SpiderSpitState, timer_04) == 0x04, "JfgB07SpiderSpitState.timer_04 offset mismatch");

typedef struct JfgB07SpiderSpitParticle {
    s16 x;                          /* 0x00 */
    s16 y;                          /* 0x02 */
    s16 vx;                         /* 0x04 */
    s16 vy;                         /* 0x06 */
    u16 reserved_08;                /* 0x08 */
    s16 lifetime;                   /* 0x0A */
} JfgB07SpiderSpitParticle;

STATIC_ASSERT(sizeof(JfgB07SpiderSpitParticle) == 0x0C, "JfgB07SpiderSpitParticle must be 12 bytes");
STATIC_ASSERT(offsetof(JfgB07SpiderSpitParticle, lifetime) == 0x0A, "JfgB07SpiderSpitParticle.lifetime offset mismatch");

/* Zero-cast ABI adapters for game_api.h signatures and overlay globals. */
static inline void jfgB07HitInitObjectHit(
    JfgB07Obj *obj,
    s16 param_1,
    s8 param_2,
    s8 param_3,
    s16 rot_x,
    s16 rot_y,
    s16 rot_z,
    f32 radius_x,
    f32 radius_y,
    f32 scale_x,
    f32 scale_y,
    u16 flags
) {
    /* TODO: game_api.h types hitInitObjectHit arg 0 as f32 * instead of OpaquePtr. */
    hitInitObjectHit(
        (f32 *)(void *)obj,
        param_1,
        param_2,
        param_3,
        rot_x,
        rot_y,
        rot_z,
        radius_x,
        radius_y,
        scale_x,
        scale_y,
        flags
    );
}

static inline void jfgB07CreateAudioPoint(
    s32 sound_id,
    f32 x,
    f32 y,
    f32 z,
    u8 flags,
    u8 min_vol,
    u8 max_vol,
    u16 range,
    u8 falloff_type,
    u8 pitch,
    u8 owner_param,
    s32 extra_param,
    BytePtr *handle_out
) {
    s32 z_bits = 0;
    memcpy(&z_bits, &z, sizeof(z_bits));
    amCreateAudioPoint(
        sound_id,
        x,
        y,
        z_bits,
        flags,
        min_vol,
        max_vol,
        range,
        falloff_type,
        pitch,
        owner_param,
        extra_param,
        handle_out
    );
}

static inline JfgB07TrackHeader *jfgB07GetTrackHeader(void) {
    /* TODO: game_api.h types trackGetTrack() return as s32 * instead of struct ptr. */
    return (JfgB07TrackHeader *)(void *)trackGetTrack();
}

static inline const JfgB07DoorAudioPreset *const *jfgB07GetDoorAudioTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod136_exitinit_data_2 as OpaquePtr instead of OpaquePtr[]. */
    return (const JfgB07DoorAudioPreset *const *)(const void *)&gMod136_exitinit_data_2;
}

static inline void jfgB07CameraAddOverrideObject(OpaquePtr obj_raw) {
    /* TODO: game_api.h types cameraAddOverrideObject(s32) instead of OpaquePtr. */
    cameraAddOverrideObject((s32)(intptr_t)obj_raw);
}

static inline JfgB07Obj **jfgB07GetSquadronList(s32 *count_out) {
    return (JfgB07Obj **)(void *)squadsGetSquadronList(count_out);
}

static inline JfgB07Obj **jfgB07GetObjList(s32 *start_out, s32 *end_out) {
    return (JfgB07Obj **)(void *)objGetObjList(start_out, end_out);
}

static inline s16 jfgB07GetClosestPatrolNode(f32 x, f32 y, f32 z, s32 filter_group) {
    /* TODO: game_api.h types GetClosestPatrolNode arg 3 as u8 instead of f32. */
    u32 z_bits = 0;
    memcpy(&z_bits, &z, sizeof(z_bits));
    return GetClosestPatrolNode(x, y, (u8)z_bits, filter_group);
}

static inline const JfgB07PatrolNode *jfgB07GetPatrolNode(s16 node_idx) {
    const JfgB07PatrolNode *nodes = (const JfgB07PatrolNode *)(const void *)PatrolNodes;
    if (nodes == NULL) {
        return NULL;
    }
    return &nodes[node_idx];
}

static inline JfgB07SpiderSpitParticle *jfgB07GetSpiderSpitPool(void) {
    /* TODO: jfg_overlay_globals.h types gMod151_spiderspitinit_bss_1 as s32 instead of struct array. */
    return (JfgB07SpiderSpitParticle *)(void *)&gMod151_spiderspitinit_bss_1;
}

static inline u8 *jfgB07GetSpiderSpitCountPtr(void) {
    /* TODO: jfg_overlay_globals.h types gMod151_spiderspitinit_bss_3 as s32 instead of u8. */
    return (u8 *)(void *)&gMod151_spiderspitinit_bss_3;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B07_H */
