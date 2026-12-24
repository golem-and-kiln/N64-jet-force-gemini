#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B08_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B08_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_4_ops.c and
 * src/game/modules/bosses/mod_bosses_5.c (batch wave6a_mods_bosses_b08).
 */

/* Mizar boss object IDs, animation IDs, sound IDs, and tuning constants. */
#define JFG_MIZAR_OBJ_TYPE_BOSS        0x1A3
#define JFG_MIZAR_OBJ_TYPE_MARKER      0x6B
#define JFG_MIZAR_OBJ_TYPE_TRIGGER     0x61
#define JFG_MIZAR_OBJ_TYPE_MONOLITH    0x8E
#define JFG_MIZAR_OBJ_TYPE_EXPLOSION   0x13B
#define JFG_MIZAR_SUBOBJ_WING_A        0x305
#define JFG_MIZAR_SUBOBJ_WING_B        0x306
#define JFG_MIZAR_SUBOBJ_HAND_BIT      0x339
#define JFG_MIZAR_SUBOBJ_ELECTRO       0x7A
#define JFG_MIZAR_SUBOBJ_SHIELD        0x59
#define JFG_MIZAR_SUBOBJ_FIREBALL      0x65

#define JFG_MIZAR_WING_A_COUNT         6
#define JFG_MIZAR_WING_B_COUNT         6
#define JFG_MIZAR_HAND_BIT_COUNT       9
#define JFG_MIZAR_ELECTRO_COUNT        3
#define JFG_MIZAR_FIREBALL_COUNT       6
#define JFG_MIZAR_DEATH_SPAWN_COUNT    4
#define JFG_MIZAR_JOINT_GROUP_COUNT    2
#define JFG_MIZAR_JOINT_GROUP_SIZE     4

#define JFG_MIZAR_SETUP_FLAGS_BOSS     0x0C
#define JFG_MIZAR_SETUP_FLAGS_SUBOBJ   0x30
#define JFG_MIZAR_HIT_RADIUS_ID        0x7D00
#define JFG_MIZAR_COLOR_OPAQUE_ALPHA   0xFF
#define JFG_MIZAR_SUBMODEL_MAIN        0x1F
#define JFG_MIZAR_PLAYER_ACT_SPECIAL   0x2A
#define JFG_MIZAR_ANIM_INIT            6
#define JFG_MIZAR_ANIM_IDLE            0x0D
#define JFG_MIZAR_ANIM_RETURN          0x12
#define JFG_MIZAR_ANIM_LAND            0x22
#define JFG_MIZAR_ANIM_CHARGE          0x23
#define JFG_MIZAR_SND_DEATH_BOOM       0x1CC
#define JFG_MIZAR_SHAKE_AMP            4.0f
#define JFG_MIZAR_SHAKE_FRAMES         0x19
#define JFG_MIZAR_DEATH_ROT_Y          (-0x4000)
#define JFG_MIZAR_DEATH_ROT_Z          0x1E
#define JFG_MIZAR_DEATH_SCALE          0.5f

#define JFG_MIZAR_EVENT_ANIM_DONE      0x80
#define JFG_MIZAR_EVENT_HIDE_PARTS     0x400
#define JFG_MIZAR_EVENT_FINISH_PHASE   0x8000
#define JFG_MIZAR_FLAG_PHASE_A         0x1
#define JFG_MIZAR_FLAG_TARGET_CENTER   0x8
#define JFG_MIZAR_FLAG_VARIANT_ALT     0x20
#define JFG_MIZAR_FLAG_CUTSCENE_LOCK   0x200
#define JFG_MIZAR_TILT_STEP            0x100
#define JFG_MIZAR_HALF_TURN            0x8000
#define JFG_MIZAR_QUARTER_TURN         0x4000
#define JFG_MIZAR_BASE_TIMER           0x64
#define JFG_MIZAR_IDLE_TIMER           0xFF
#define JFG_MIZAR_SPEED_TIMER_SCALE    7.75f

typedef enum JfgMizarMarkerKind {
    JFG_MIZAR_MARKER_POS_A   = 0,
    JFG_MIZAR_MARKER_PLANE   = 1,
    JFG_MIZAR_MARKER_POS_B   = 2,
    JFG_MIZAR_MARKER_CENTER  = 3,
    JFG_MIZAR_MARKER_POS_C   = 4
} JfgMizarMarkerKind;

/* 20-byte object setup descriptor passed to objSetupObject. */
typedef struct JfgMizarObjSetup {
    s16 type_id;                /* 0x00 */
    s8 flags_02;                /* 0x02 */
    s8 flags_03;                /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    f32 scale;                  /* 0x10 */
} JfgMizarObjSetup;

STATIC_ASSERT(sizeof(JfgMizarObjSetup) == 0x14, "JfgMizarObjSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgMizarObjSetup, pos_x) == 0x04, "JfgMizarObjSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObjSetup, scale) == 0x10, "JfgMizarObjSetup.scale offset mismatch");

/* Mizar init/marker/trigger sub-data attached at obj->sub_data (0x3C). */
typedef struct JfgMizarInitSubData {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 val_0A;                 /* 0x0A */
    u16 val_0C;                 /* 0x0C */
    u8 kind_0E;                 /* 0x0E */
    u8 index_0F;                /* 0x0F */
} JfgMizarInitSubData;

STATIC_ASSERT(offsetof(JfgMizarInitSubData, val_0A) == 0x0A, "JfgMizarInitSubData.val_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarInitSubData, val_0C) == 0x0C, "JfgMizarInitSubData.val_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarInitSubData, kind_0E) == 0x0E, "JfgMizarInitSubData.kind_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarInitSubData, index_0F) == 0x0F, "JfgMizarInitSubData.index_0F offset mismatch");

/* Mizar spawn argument sub-data read at 0x0B. */
typedef struct JfgMizarSpawnParams {
    u8 reserved_00[0x0B];       /* 0x00..0x0A */
    u8 variant_flag;            /* 0x0B */
} JfgMizarSpawnParams;

STATIC_ASSERT(offsetof(JfgMizarSpawnParams, variant_flag) == 0x0B, "JfgMizarSpawnParams.variant_flag offset mismatch");

/* Object definition hitbox parameters at obj->def_40. */
typedef struct JfgMizarObjDef {
    u8 reserved_00[0xB4];       /* 0x00..0xB3 */
    s16 hit_x;                  /* 0xB4 */
    s16 hit_y;                  /* 0xB6 */
    s16 hit_z;                  /* 0xB8 */
    u8 reserved_BA[0x02];       /* 0xBA..0xBB */
    f32 hit_radius;             /* 0xBC */
    f32 hit_height;             /* 0xC0 */
} JfgMizarObjDef;

STATIC_ASSERT(offsetof(JfgMizarObjDef, hit_x) == 0xB4, "JfgMizarObjDef.hit_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObjDef, hit_radius) == 0xBC, "JfgMizarObjDef.hit_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObjDef, hit_height) == 0xC0, "JfgMizarObjDef.hit_height offset mismatch");

/* Visibility / alpha state record at obj->vis_50. */
typedef struct JfgMizarVisState {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 alpha_0C;                /* 0x0C */
} JfgMizarVisState;

STATIC_ASSERT(offsetof(JfgMizarVisState, alpha_0C) == 0x0C, "JfgMizarVisState.alpha_0C offset mismatch");

/* 52-byte mesh part entry inside obj->mesh_ptr->parts_40. */
typedef struct Wave6aModsBossesJfgMizarMeshPart {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    f32 scale_24;               /* 0x24 */
    u8 reserved_28[0x07];       /* 0x28..0x2E */
    s8 alpha_2F;                /* 0x2F */
    u8 flags_30;                /* 0x30 */
    u8 reserved_31[0x03];       /* 0x31..0x33 */
} Wave6aModsBossesJfgMizarMeshPart;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarMeshPart) == 0x34, "JfgMizarMeshPart must be 52 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMeshPart, scale_24) == 0x24, "JfgMizarMeshPart.scale_24 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMeshPart, alpha_2F) == 0x2F, "JfgMizarMeshPart.alpha_2F offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarMeshPart, flags_30) == 0x30, "JfgMizarMeshPart.flags_30 offset mismatch");

/* Mesh header at obj->mesh_ptr. */
typedef struct JfgMizarMesh {
    u8 reserved_00[0x32];       /* 0x00..0x31 */
    s16 part_count_32;          /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    Wave6aModsBossesJfgMizarMeshPart *parts_40; /* 0x40 */
} JfgMizarMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarMesh, part_count_32) == 0x32, "JfgMizarMesh.part_count_32 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarMesh, parts_40) == 0x40, "JfgMizarMesh.parts_40 offset mismatch");
#endif

/* 16-byte model sub-section entry. */
typedef struct JfgMizarModelSub {
    u8 type_00;                 /* 0x00 */
    u8 reserved_01[0x05];       /* 0x01..0x05 */
    s16 start_06;               /* 0x06 */
    u8 reserved_08[0x08];       /* 0x08..0x0F */
} JfgMizarModelSub;

STATIC_ASSERT(sizeof(JfgMizarModelSub) == 0x10, "JfgMizarModelSub must be 16 bytes");
STATIC_ASSERT(offsetof(JfgMizarModelSub, start_06) == 0x06, "JfgMizarModelSub.start_06 offset mismatch");

/* Model header at anim_obj->model_00. */
typedef struct JfgMizarModelHeader {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 sub_count_16;           /* 0x16 */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    JfgMizarModelSub *subs_24;  /* 0x24 */
} JfgMizarModelHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarModelHeader, sub_count_16) == 0x16, "JfgMizarModelHeader.sub_count_16 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarModelHeader, subs_24) == 0x24, "JfgMizarModelHeader.subs_24 offset mismatch");
#endif

/* 10-byte vertex/material color entry in anim_obj->colors_04. */
typedef struct JfgMizarColorEntry {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgMizarColorEntry;

STATIC_ASSERT(sizeof(JfgMizarColorEntry) == 0x0A, "JfgMizarColorEntry must be 10 bytes");
STATIC_ASSERT(offsetof(JfgMizarColorEntry, r) == 0x06, "JfgMizarColorEntry.r offset mismatch");

/* Animation controller block referenced through obj->child_list_6C[obj->owner_id]. */
typedef struct JfgMizarAnimObj {
    JfgMizarModelHeader *model_00; /* 0x00 */
    JfgMizarColorEntry *colors_04; /* 0x04 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    s8 anim_active_0A;                 /* 0x0A */
    u8 reserved_0B[0x5D];       /* 0x0B..0x67 */
    BytePtr anim_base_68;       /* 0x68 */
    Vec3f *anim_mats_6C;        /* 0x6C */
} JfgMizarAnimObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarAnimObj, anim_active_0A) == 0x0A, "JfgMizarAnimObj.anim_active_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarAnimObj, anim_base_68) == 0x68, "JfgMizarAnimObj.anim_base_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarAnimObj, anim_mats_6C) == 0x6C, "JfgMizarAnimObj.anim_mats_6C offset mismatch");
#endif

/* Player state fields read/written by Mizar boss logic. */
typedef struct Wave6aModsBossesJfgMizarPlayerState {
    u8 reserved_00[0x18E];      /* 0x00..0x18D */
    s8 cutscene_flag_18E;       /* 0x18E */
    u8 reserved_18F[0x3D9];     /* 0x18F..0x567 */
    u8 action_568;              /* 0x568 */
    u8 reserved_569[0x5F];      /* 0x569..0x5C7 */
    s16 timer_5C8;              /* 0x5C8 */
} Wave6aModsBossesJfgMizarPlayerState;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarPlayerState, cutscene_flag_18E) == 0x18E, "JfgMizarPlayerState.cutscene_flag_18E offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarPlayerState, action_568) == 0x568, "JfgMizarPlayerState.action_568 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarPlayerState, timer_5C8) == 0x5C8, "JfgMizarPlayerState.timer_5C8 offset mismatch");

/* Main Mizar boss state structure (at mizar_obj->state_ptr). */
typedef struct Wave6aModsBossesJfgMizarStateV4 {
    Vec3f pos;                  /* 0x00..0x0B */
    s16 yaw_0C;                 /* 0x0C */
    u8 alpha_0E;                /* 0x0E */
    u8 variant_0F;              /* 0x0F */
    f32 timer_10;               /* 0x10 */
    s32 phase_counter_14;       /* 0x14 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
    f32 speed_20;               /* 0x20 */
    f32 dir_x_24;               /* 0x24 */
    f32 dir_z_28;               /* 0x28 */
    f32 vel_x_2C;               /* 0x2C */
    f32 vel_z_30;               /* 0x30 */
    f32 move_speed_34;          /* 0x34 */
    u8 reserved_38[0x04];       /* 0x38..0x3B */
    f32 timer_3C;               /* 0x3C */
    f32 target_dist_40;         /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s32 flags_48;               /* 0x48 */
    s32 anim_events_4C;         /* 0x4C */
    u8 reserved_50[0x08];       /* 0x50..0x57 */
    s32 snd_handle_58;          /* 0x58 */
    s32 snd_handle_5C;          /* 0x5C */
    u16 flags_60;               /* 0x60 */
    u8 reserved_62[0x0A];       /* 0x62..0x6B */
    s32 snd_handle_6C;          /* 0x6C */
    s32 snd_handle_70;          /* 0x70 */
    u8 reserved_74[0x04];       /* 0x74..0x77 */
    s16 phase_flag_78;                /* 0x78 */
    u8 reserved_7A[0x06];       /* 0x7A..0x7F */
    s16 state_timer_80;         /* 0x80 */
    u8 reserved_82[0x06];       /* 0x82..0x87 */
    s16 attack_phase_88;                /* 0x88 */
    u8 reserved_8A[0x02];       /* 0x8A..0x8B */
    s16 mat_start_8C;           /* 0x8C */
    s16 mat_end_8E;             /* 0x8E */
    u8 reserved_90[0x06];       /* 0x90..0x95 */
    s16 tilt_roll_96;           /* 0x96 */
    s16 tilt_pitch_98;          /* 0x98 */
    s16 rot_y_9A;               /* 0x9A */
    u8 reserved_9C[0x02];       /* 0x9C..0x9D */
    s16 target_rot_y_9E;        /* 0x9E */
    u8 reserved_A0[0x08];       /* 0xA0..0xA7 */
    s16 sub_state_A8;           /* 0xA8 */
    s16 main_state_AA;          /* 0xAA */
    s16 move_state_AC;          /* 0xAC */
    s16 attack_mode_AE;         /* 0xAE */
    s16 step_B0;                /* 0xB0 */
    u8 reserved_B2[0x02];       /* 0xB2..0xB3 */
    s16 sub_phase_B4;                /* 0xB4 */
    s16 reserved_B6;            /* 0xB6 */
    s16 hit_flag_B8;            /* 0xB8 */
    s16 side_BA;                /* 0xBA */
    s16 flags_BC;               /* 0xBC */
    s16 shot_count_BE;                /* 0xBE */
    f32 back_dir_x_C0;          /* 0xC0 */
    f32 back_dir_z_C4;          /* 0xC4 */
} Wave6aModsBossesJfgMizarStateV4;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, yaw_0C) == 0x0C, "JfgMizarState.yaw_0C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, phase_counter_14) == 0x14, "JfgMizarState.phase_counter_14 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, flags_48) == 0x48, "JfgMizarState.flags_48 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, flags_60) == 0x60, "JfgMizarState.flags_60 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, rot_y_9A) == 0x9A, "JfgMizarState.rot_y_9A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, move_state_AC) == 0xAC, "JfgMizarState.move_state_AC offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV4, back_dir_z_C4) == 0xC4, "JfgMizarState.back_dir_z_C4 offset mismatch");

/* Mizar/level object layout matching JfgObject with typed subsystem pointers. */
typedef struct Wave6aModsBossesJfgMizarObjV2 {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 owner_id;                /* 0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr sub_data;         /* 0x3C */
    JfgMizarObjDef *def_40;     /* 0x40 */
    u8 reserved_44[0x04];       /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgMizarMesh *mesh_ptr;     /* 0x4C */
    JfgMizarVisState *vis_50;   /* 0x50 */
    u8 reserved_54[0x14];       /* 0x54..0x67 */
    OpaquePtr state;            /* 0x68 */
    JfgMizarAnimObj **child_list_6C; /* 0x6C */
} Wave6aModsBossesJfgMizarObjV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, owner_id) == 0x3A, "JfgMizarObj.owner_id offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, anim_id) == 0x3B, "JfgMizarObj.anim_id offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, sub_data) == 0x3C, "JfgMizarObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, def_40) == 0x40, "JfgMizarObj.def_40 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, obj_type) == 0x48, "JfgMizarObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, state) == 0x68, "JfgMizarObj.state offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV2, child_list_6C) == 0x6C, "JfgMizarObj.child_list_6C offset mismatch");
#endif

/* 12-byte part definition entry in gMod068_mizarinit_data_15..data_28. */
typedef struct JfgMizarPartDef {
    s16 waypt_idx;              /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 start_bone;             /* 0x04 */
    s16 end_bone;               /* 0x06 */
    s16 init_param;             /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
} JfgMizarPartDef;

STATIC_ASSERT(sizeof(JfgMizarPartDef) == 0x0C, "JfgMizarPartDef must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMizarPartDef, init_param) == 0x08, "JfgMizarPartDef.init_param offset mismatch");

/* 32-byte joint / body-part slot in gMod068_mizarinit_bss_18..bss_68. */
typedef struct JfgMizarJointSlot {
    s16 rot_00[6];              /* 0x00..0x0B */
    f32 scale_0C;               /* 0x0C */
    s16 param_10;               /* 0x10 */
    s8 joint_active_12;                 /* 0x12 */
    s8 active_13;               /* 0x13 */
    f32 vec_14[3];              /* 0x14..0x1F */
} JfgMizarJointSlot;

STATIC_ASSERT(sizeof(JfgMizarJointSlot) == 0x20, "JfgMizarJointSlot must be 32 bytes");
STATIC_ASSERT(offsetof(JfgMizarJointSlot, scale_0C) == 0x0C, "JfgMizarJointSlot.scale_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarJointSlot, param_10) == 0x10, "JfgMizarJointSlot.param_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarJointSlot, vec_14) == 0x14, "JfgMizarJointSlot.vec_14 offset mismatch");

/* Zero-cast ABI helpers for mod_bosses_4_ops.c and mod_bosses_5.c. */
static inline Wave6aModsBossesJfgMizarObjV2 *jfgMizarObjFromOpaque(OpaquePtr raw) {
    return (Wave6aModsBossesJfgMizarObjV2 *)raw;
}

static inline Wave6aModsBossesJfgMizarObjV2 *jfgMizarObjFromBytes(BytePtr raw) {
    return (Wave6aModsBossesJfgMizarObjV2 *)(void *)raw;
}

static inline Wave6aModsBossesJfgMizarObjV2 *jfgMizarObjFromWord(s32 raw_word) {
    return (Wave6aModsBossesJfgMizarObjV2 *)(uintptr_t)(u32)raw_word;
}

static inline s32 jfgMizarWordFromObj(Wave6aModsBossesJfgMizarObjV2 *obj) {
    return (s32)(intptr_t)obj;
}

static inline s32 jfgMizarWordFromBytes(BytePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s16 *jfgMizarSetupAsS16(JfgMizarObjSetup *setup) {
    return (s16 *)(void *)setup;
}

static inline f32 *jfgMizarObjAsF32(Wave6aModsBossesJfgMizarObjV2 *obj) {
    return (f32 *)(void *)obj;
}

static inline JfgMizarJointSlot *jfgMizarJointSlots(s32 *base) {
    return (JfgMizarJointSlot *)(void *)base;
}

static inline JfgMizarPartDef *jfgMizarPartDefs(s32 *base) {
    return (JfgMizarPartDef *)(void *)base;
}

static inline Vec3f *jfgMizarVec3Array(s32 *base) {
    return (Vec3f *)(void *)base;
}

static inline Vec4f *jfgMizarPlanes(s32 *base) {
    return (Vec4f *)(void *)base;
}

static inline OpaquePtr *jfgMizarOpaqueArray(s32 *base) {
    return (OpaquePtr *)(void *)base;
}

static inline s32 *jfgMizarS32Array(s32 *base) {
    return base;
}

static inline f32 *jfgMizarF32Array(s32 *base) {
    return (f32 *)(void *)base;
}

static inline s32 jfgMizarFloatBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgMizarOpaqueFromTicks(s32 ticks) {
    return (OpaquePtr)(intptr_t)ticks;
}

static inline s32 jfgMizarTicksFromOpaque(OpaquePtr raw) {
    return (s32)(intptr_t)raw;
}

static inline void jfgMizarSetS16Slot(s32 *slot, s16 val) {
    s16 *half = (s16 *)(void *)slot;
    *half = val;
}

static inline s32 *jfgMizarMonolithFlagWord(OpaquePtr state_raw) {
    return (s32 *)state_raw;
}

static inline OpaquePtr jfgMizarObjPosOpaque(Wave6aModsBossesJfgMizarObjV2 *obj) {
    return (OpaquePtr)&obj->pos;
}

static inline BytePtr jfgMizarAnimAsBytes(JfgMizarAnimObj *anim) {
    return (BytePtr)(void *)anim;
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B08_H */
