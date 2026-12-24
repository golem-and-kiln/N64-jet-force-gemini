#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B08_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B08_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_enums.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/objects/object_table_ops.c and src/game/objects/pickups.c
 * (batch wave4b_objects_b08).
 */

/* ROM list loading and table management constants. */
#define JFG_ROMLIST_BUF_BYTES          0x3000
#define JFG_ROMLIST_HEADER_BYTES       0x10
#define JFG_ROMLIST_ALLOC_TAG          0xFFFF
#define JFG_ROMLIST_TABLE_FILE         0x1CU
#define JFG_ROMLIST_DATA_FILE          0x1DU
#define JFG_ROMLIST_SLOT_COUNT         2
#define JFG_ROMLIST_END_SENTINEL       0xFFFFFFFFU

#define JFG_OBJ_DEF_TABLE_FILE         0x2FU
#define JFG_OBJ_DEF_LOAD_BYTES         0xC0
#define JFG_MULTI_PICKUP_OBJ_TYPE      0x12E

/* Player setup constants. */
#define JFG_LEVEL_TYPE_NONE_1          1
#define JFG_LEVEL_TYPE_NONE_2          2
#define JFG_MULTIGAME_RACE             4
#define JFG_MULTIGAME_BATTLE_6         6
#define JFG_GAME_FLAG_COMPANION_FLOYD  3
#define JFG_GAME_FLAG_ALT_COSTUME      0x5F
#define JFG_CHAR_ALT_BIT               4
#define JFG_CHAR_SLOT_MASK             7
#define JFG_CHAR_MODE_MASK             3
#define JFG_ARMOR_TIER_MASK            0x1F
#define JFG_ARMOR_TABLE_COUNT          9
#define JFG_PLAYER_SPAWN_OBJ_TYPE      6
#define JFG_PLAYER_ANCHOR_OBJ_TYPE     0x61
#define JFG_PLAYER_AUX_SCAN_OBJ_TYPE   0x6A
#define JFG_PLAYER_FLOYD_OBJ_TYPE      0x81
#define JFG_PLAYER_FLOYD_DESC_SIZE     0x0A
#define JFG_PLAYER_SETUP_DESC_SIZE     0x12
#define JFG_PLAYER_MAX_COUNT           4
#define JFG_PLAYER_TEMP_BUF_LARGE      0x4000
#define JFG_PLAYER_TEMP_BUF_DEFAULT    0x2000

/* Animation, bonus pickup, dependency, and mine constants. */
#define JFG_ANIM_BLEND_STEP_MAX        0x3FF
#define JFG_ANIM_LOOP_FLAG_MASK        0xF0
#define JFG_ANIM_RATE_DIV_MASK         0x0F

#define JFG_BONUS_TYPE_LIMIT           0x28
#define JFG_BONUS_EXT_BASE             0x14
#define JFG_BONUS_EXT_SPECIAL          0x17
#define JFG_BONUS_OBJ_TYPE_SPECIAL     0xE9
#define JFG_BONUS_OBJ_TYPE_DEFAULT     0xA9
#define JFG_BONUS_SIZE_FLAGS           0x0C
#define JFG_BONUS_MAX_POWERUP_IDX      0x0F
#define JFG_BONUS_FLAG_CLEAR_BIT1      0xFD

#define JFG_OBJ_CLOSEST_TARGET_TYPE    0x18
#define JFG_MINE_MAX_COUNT             8

/* Header of a placement entry inside the level/dynamic ROM object lists. */
typedef struct JfgRomDefEntry {
    s16 type_id;                /* 0x00 */
    u8 entry_size;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_y;                  /* 0x0A */
    u8 reserved_0C[5];          /* 0x0C..0x10 */
    u8 spawn_variant_11;                 /* 0x11 */
} JfgRomDefEntry;

STATIC_ASSERT(offsetof(JfgRomDefEntry, entry_size) == 0x02, "JfgRomDefEntry.entry_size offset mismatch");
STATIC_ASSERT(offsetof(JfgRomDefEntry, pos_x) == 0x04, "JfgRomDefEntry.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgRomDefEntry, rot_y) == 0x0A, "JfgRomDefEntry.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgRomDefEntry, spawn_variant_11) == 0x11, "JfgRomDefEntry.spawn_variant_11 offset mismatch");

/* 18-byte player spawn descriptor constructed on the stack by objSetupPlayers. */
typedef struct JfgPlayerSetupDesc {
    s16 type_id;                /* 0x00 */
    s8 entry_size;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 spawn_yaw_0A;               /* 0x0A */
    s16 spawn_param_0C;               /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    s8 player_idx;              /* 0x10 */
    u8 char_flags;              /* 0x11 */
} JfgPlayerSetupDesc;

STATIC_ASSERT(sizeof(JfgPlayerSetupDesc) == 0x12, "JfgPlayerSetupDesc must be 18 bytes");
STATIC_ASSERT(offsetof(JfgPlayerSetupDesc, pos_x) == 0x04, "JfgPlayerSetupDesc.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSetupDesc, rot_y) == 0x0E, "JfgPlayerSetupDesc.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSetupDesc, player_idx) == 0x10, "JfgPlayerSetupDesc.player_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSetupDesc, char_flags) == 0x11, "JfgPlayerSetupDesc.char_flags offset mismatch");

/* Companion Floyd spawn descriptor passed to objSetupObject. */
typedef struct JfgFloydSetupDesc {
    s16 type_id;                /* 0x00 */
    s8 entry_size;              /* 0x02 */
    s8 setup_flags_03;                 /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
    OpaquePtr parent_player;    /* 0x0C */
} JfgFloydSetupDesc;

STATIC_ASSERT(offsetof(JfgFloydSetupDesc, pos_x) == 0x04, "JfgFloydSetupDesc.pos_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFloydSetupDesc, parent_player) == 0x0C, "JfgFloydSetupDesc.parent_player offset mismatch");
#endif

/* Level header slice read by objSetupPlayers. */
typedef struct Wave4bObjectsJfgLevelHeader {
    u8 reserved_00[0x6C];       /* 0x00..0x6B */
    s8 level_type;              /* 0x6C */
} Wave4bObjectsJfgLevelHeader;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgLevelHeader, level_type) == 0x6C, "JfgLevelHeader.level_type offset mismatch");

/* Per-character game save entry read by objSetupPlayers. */
typedef struct Wave4bObjectsJfgGameCharData {
    u8 reserved_00[4];          /* 0x00..0x03 */
    u16 flags_04;               /* 0x04 */
} Wave4bObjectsJfgGameCharData;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgGameCharData, flags_04) == 0x04, "JfgGameCharData.flags_04 offset mismatch");

/* 0xC0-byte object ROM definition header loaded by objGetControlNo. */
typedef struct JfgObjControlRomHeader {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    s16 control_no;             /* 0x1C */
    u8 reserved_1E[0xA2];       /* 0x1E..0xBF */
} JfgObjControlRomHeader;

STATIC_ASSERT(sizeof(JfgObjControlRomHeader) == 0xC0, "JfgObjControlRomHeader must be 192 bytes");
STATIC_ASSERT(offsetof(JfgObjControlRomHeader, control_no) == 0x1C, "JfgObjControlRomHeader.control_no offset mismatch");

/* Player control state slice accessed by objSetupPlayers. */
typedef struct JfgPlayerCtrlBlock {
    u8 reserved_00;             /* 0x00 */
    s8 char_id;                 /* 0x01 */
    u8 reserved_02[0xFA];       /* 0x02..0xFB */
    OpaquePtr anchor_obj;       /* 0xFC */
    u8 reserved_100[0x40C];     /* 0x100..0x50B */
    OpaquePtr floyd_obj;        /* 0x50C */
} JfgPlayerCtrlBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerCtrlBlock, anchor_obj) == 0xFC, "JfgPlayerCtrlBlock.anchor_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlBlock, floyd_obj) == 0x50C, "JfgPlayerCtrlBlock.floyd_obj offset mismatch");
#endif

/* Object instance layout for object_table_ops.c. */
typedef struct Wave4bObjectsJfgTableObject {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    JfgRomDefEntry *romdef;     /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    u8 reserved_4C[0x1C];       /* 0x4C..0x67 */
    JfgPlayerCtrlBlock *player_state; /* 0x68 */
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
    s32 spawn_player_idx;       /* 0x88 */
    s32 spawn_entrance;         /* 0x8C */
} Wave4bObjectsJfgTableObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTableObject, romdef) == 0x3C, "JfgTableObject.romdef offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTableObject, obj_type) == 0x48, "JfgTableObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTableObject, player_state) == 0x68, "JfgTableObject.player_state offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTableObject, spawn_player_idx) == 0x88, "JfgTableObject.spawn_player_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave4bObjectsJfgTableObject, spawn_entrance) == 0x8C, "JfgTableObject.spawn_entrance offset mismatch");
#endif

/* Animation event entry (6 bytes) and event table on object mesh data. */
typedef struct JfgAnimEventEntry {
    u16 anim_id;                /* 0x00 */
    u16 time_ticks;             /* 0x02 */
    u16 event_arg;              /* 0x04 */
} JfgAnimEventEntry;

STATIC_ASSERT(sizeof(JfgAnimEventEntry) == 6, "JfgAnimEventEntry must be 6 bytes");

typedef struct JfgAnimEventTable {
    u8 reserved_00[2];          /* 0x00..0x01 */
    s16 count;                  /* 0x02 */
    JfgAnimEventEntry events[1]; /* 0x04 */
} JfgAnimEventTable;

STATIC_ASSERT(offsetof(JfgAnimEventTable, count) == 0x02, "JfgAnimEventTable.count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimEventTable, events) == 0x04, "JfgAnimEventTable.events offset mismatch");

typedef struct JfgObjMeshData {
    u8 reserved_00[0xD4];       /* 0x00..0xD3 */
    JfgAnimEventTable *anim_events; /* 0xD4 */
} JfgObjMeshData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjMeshData, anim_events) == 0xD4, "JfgObjMeshData.anim_events offset mismatch");
#endif

/* Animation sequence header and model definition structures. */
typedef struct JfgAnimSeqData {
    u8 reserved_00[3];          /* 0x00..0x02 */
    u8 frame_count;             /* 0x03 */
} JfgAnimSeqData;

STATIC_ASSERT(offsetof(JfgAnimSeqData, frame_count) == 0x03, "JfgAnimSeqData.frame_count offset mismatch");

typedef struct JfgAnimHeader {
    u8 reserved_00;             /* 0x00 */
    s8 flags_01;                /* 0x01 */
    u8 reserved_02[6];          /* 0x02..0x07 */
    JfgAnimSeqData seq;         /* 0x08 */
} JfgAnimHeader;

STATIC_ASSERT(offsetof(JfgAnimHeader, flags_01) == 0x01, "JfgAnimHeader.flags_01 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimHeader, seq) == 0x08, "JfgAnimHeader.seq offset mismatch");

typedef struct JfgObjModelDef {
    u8 reserved_00[0x4E];       /* 0x00..0x4D */
    s8 anim_count;              /* 0x4E */
    u8 reserved_4F;             /* 0x4F */
    JfgAnimHeader **anims;      /* 0x50 */
    u8 reserved_54[0x08];       /* 0x54..0x5B */
    s16 *anim_ids;              /* 0x5C */
    u8 reserved_60[0x04];       /* 0x60..0x63 */
    u8 use_dynamic_anim;        /* 0x64 */
} JfgObjModelDef;

STATIC_ASSERT(offsetof(JfgObjModelDef, anim_count) == 0x4E, "JfgObjModelDef.anim_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjModelDef, anims) == 0x50, "JfgObjModelDef.anims offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelDef, anim_ids) == 0x5C, "JfgObjModelDef.anim_ids offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelDef, use_dynamic_anim) == 0x64, "JfgObjModelDef.use_dynamic_anim offset mismatch");
#endif

typedef struct JfgObjModelSlot {
    JfgObjModelDef *model;      /* 0x00 */
    u8 reserved_04[4];          /* 0x04..0x07 */
    s8 loop_flag;               /* 0x08 */
    s8 prev_loop_flag;          /* 0x09 */
    u8 reserved_0A[0x1A];       /* 0x0A..0x23 */
    u16 cur_anim_idx;           /* 0x24 */
    u16 prev_anim_idx;          /* 0x26 */
    f32 cur_anim_time;          /* 0x28 */
    f32 prev_anim_time;         /* 0x2C */
    f32 cur_anim_blend;         /* 0x30 */
    f32 prev_anim_blend;        /* 0x34 */
    f32 cur_anim_duration;      /* 0x38 */
    f32 prev_anim_duration;     /* 0x3C */
    f32 cur_anim_speed;         /* 0x40 */
    f32 prev_anim_speed;        /* 0x44 */
    u8 reserved_48[0x14];       /* 0x48..0x5B */
    s16 blend_rate_5C;          /* 0x5C */
    s16 blend_step_5E;          /* 0x5E */
    OpaquePtr cur_anim_data;    /* 0x60 */
    OpaquePtr prev_anim_data;   /* 0x64 */
    u8 reserved_68[0x18];       /* 0x68..0x7F */
    BytePtr dyn_anim_next;      /* 0x80 */
    BytePtr dyn_anim_cur;       /* 0x84 */
    s16 dyn_id_next;            /* 0x88 */
    s16 dyn_id_cur;             /* 0x8A */
} JfgObjModelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjModelSlot, loop_flag) == 0x08, "JfgObjModelSlot.loop_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, cur_anim_idx) == 0x24, "JfgObjModelSlot.cur_anim_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, cur_anim_time) == 0x28, "JfgObjModelSlot.cur_anim_time offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, cur_anim_duration) == 0x38, "JfgObjModelSlot.cur_anim_duration offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, blend_rate_5C) == 0x5C, "JfgObjModelSlot.blend_rate_5C offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, cur_anim_data) == 0x60, "JfgObjModelSlot.cur_anim_data offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, dyn_anim_next) == 0x80, "JfgObjModelSlot.dyn_anim_next offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, dyn_anim_cur) == 0x84, "JfgObjModelSlot.dyn_anim_cur offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, dyn_id_next) == 0x88, "JfgObjModelSlot.dyn_id_next offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelSlot, dyn_id_cur) == 0x8A, "JfgObjModelSlot.dyn_id_cur offset mismatch");
#endif

/* 12-byte bonus pickup spawn descriptor constructed on the stack by objCreateBonusItem. */
typedef struct JfgBonusSetupDesc {
    s16 type_id;                /* 0x00 */
    s8 size_flags_02;           /* 0x02 */
    s8 setup_flags_03;                 /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 param_0A;                /* 0x0A */
    s8 param_0B;                /* 0x0B */
} JfgBonusSetupDesc;

STATIC_ASSERT(sizeof(JfgBonusSetupDesc) == 0x0C, "JfgBonusSetupDesc must be 12 bytes");
STATIC_ASSERT(offsetof(JfgBonusSetupDesc, pos_x) == 0x04, "JfgBonusSetupDesc.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBonusSetupDesc, param_0A) == 0x0A, "JfgBonusSetupDesc.param_0A offset mismatch");

struct JfgPickupObj;

/* Combined object state slice accessed by pickups.c functions. */
typedef struct JfgPickupState {
    u8 reserved_00[4];          /* 0x00..0x03 */
    OpaquePtr target_04;        /* 0x04 */
    s16 bob_phase_08;               /* 0x08 */
    u8 reserved_0A[3];          /* 0x0A..0x0C */
    s8 collect_state_0D;                /* 0x0D */
    u8 reserved_0E[0x0C];       /* 0x0E..0x19 */
    u8 state_1A;                /* 0x1A */
    s8 state_1B;                /* 0x1B */
    u8 reserved_1C[7];          /* 0x1C..0x22 */
    s8 active_flag_23;                 /* 0x23 */
    struct JfgPickupObj *target_24; /* 0x24 */
    u8 reserved_28[4];          /* 0x28..0x2B */
    u16 sub_id_2C;              /* 0x2C */
    u8 reserved_2E[0x1E];       /* 0x2E..0x4B */
    s16 anim_handler_id;        /* 0x4C */
    u8 reserved_4E[0x572];      /* 0x4E..0x5BF */
    s32 cut_camera_active;      /* 0x5C0 */
} JfgPickupState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPickupState, target_04) == 0x04, "JfgPickupState.target_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, bob_phase_08) == 0x08, "JfgPickupState.bob_phase_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, collect_state_0D) == 0x0D, "JfgPickupState.collect_state_0D offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, state_1A) == 0x1A, "JfgPickupState.state_1A offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, state_1B) == 0x1B, "JfgPickupState.state_1B offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, active_flag_23) == 0x23, "JfgPickupState.active_flag_23 offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, target_24) == 0x24, "JfgPickupState.target_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, sub_id_2C) == 0x2C, "JfgPickupState.sub_id_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, anim_handler_id) == 0x4C, "JfgPickupState.anim_handler_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupState, cut_camera_active) == 0x5C0, "JfgPickupState.cut_camera_active offset mismatch");
#endif

/* Object instance layout for pickups.c. */
typedef struct JfgPickupObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[8];          /* 0x18..0x1F */
    f32 vel_y;                  /* 0x20 */
    u8 reserved_24[4];          /* 0x24..0x27 */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x0E];       /* 0x2C..0x39 */
    s8 model_idx;               /* 0x3A */
    s8 anim_idx;                /* 0x3B */
    OpaquePtr romdef;           /* 0x3C */
    JfgObjMeshData *mesh;       /* 0x40 */
    u8 reserved_44[4];          /* 0x44..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    JfgPickupState *state;      /* 0x68 */
    JfgObjModelSlot **models;   /* 0x6C */
    u8 reserved_70[0x0C];       /* 0x70..0x7B */
    u8 *flags_7C;               /* 0x7C */
    u8 reserved_80[0x24];       /* 0x80..0xA3 */
    struct JfgPickupObj *dep_prev; /* 0xA4 */
    struct JfgPickupObj *dep_next; /* 0xA8 */
    f32 prev_anim_frame;        /* 0xAC */
    f32 anim_dir;               /* 0xB0 */
} JfgPickupObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPickupObj, vel_y) == 0x20, "JfgPickupObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, anim_frame) == 0x28, "JfgPickupObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, model_idx) == 0x3A, "JfgPickupObj.model_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, anim_idx) == 0x3B, "JfgPickupObj.anim_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, romdef) == 0x3C, "JfgPickupObj.romdef offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, mesh) == 0x40, "JfgPickupObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, obj_type) == 0x48, "JfgPickupObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, state) == 0x68, "JfgPickupObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, models) == 0x6C, "JfgPickupObj.models offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, flags_7C) == 0x7C, "JfgPickupObj.flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, dep_prev) == 0xA4, "JfgPickupObj.dep_prev offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, dep_next) == 0xA8, "JfgPickupObj.dep_next offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, prev_anim_frame) == 0xAC, "JfgPickupObj.prev_anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupObj, anim_dir) == 0xB0, "JfgPickupObj.anim_dir offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h signatures and contiguous global arrays. */

static inline void jfgObjMmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

static inline void jfgObjPiRomLoadSection(u32 file_id, OpaquePtr dst_buf, u32 rom_offset, s32 size) {
    /* TODO: binary passes (file_id, dst_buf, rom_offset, size); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    (void)size;
    piRomLoadSection(file_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline void jfgTrapSetupMultiMode6(s32 num_players) {
    /* TODO: runlink overlay call passes (num_players); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(intptr_t)num_players, NULL, 0.0f);
}

static inline void jfgTrapAnimEvent(OpaquePtr obj, u16 event_arg) {
    /* TODO: runlink overlay call passes (obj, event_arg); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump(obj, (s32 *)(uintptr_t)event_arg, 0.0f);
}

static inline s32 jfgObjOpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgObjAddrToOpaque(s32 addr_word) {
    return (OpaquePtr)(intptr_t)addr_word;
}

static inline s32 *jfgObjListEntryAsS32Ptr(BytePtr entry) {
    OpaquePtr raw = entry;
    return raw;
}

static inline BytePtr jfgGetRomListDataPtr(s32 slot_idx) {
    uintptr_t word = (slot_idx == 0) ? (uintptr_t)(u32)gEngineStateVar_83
                                     : (uintptr_t)gEngineStateVar_84;
    return (BytePtr)word;
}

static inline s32 jfgGetRomListDataWord(s32 slot_idx) {
    return (slot_idx == 0) ? gEngineStateVar_83 : (s32)gEngineStateVar_84;
}

static inline void jfgSetRomListDataPtr(s32 slot_idx, BytePtr ptr) {
    if (slot_idx == 0) {
        gEngineStateVar_83 = (s32)(intptr_t)ptr;
    } else {
        gEngineStateVar_84 = (u32)(uintptr_t)ptr;
    }
}

static inline s32 jfgGetRomListSize(s32 slot_idx) {
    return (slot_idx == 0) ? gEngineStateVar_85 : gEngineStateVar_86;
}

static inline void jfgSetRomListSize(s32 slot_idx, s32 size) {
    if (slot_idx == 0) {
        gEngineStateVar_85 = size;
    } else {
        gEngineStateVar_86 = size;
    }
}

static inline void jfgSetRomListId(s32 slot_idx, s32 list_id) {
    if (slot_idx == 0) {
        gEngineStateVar_87 = list_id;
    } else {
        gEngineStateVar_88 = list_id;
    }
}

static inline s32 jfgIsSquadsRomListSlot(s32 slot_idx) {
    /* TODO: gEngineStateVar_87..88 form a 2-slot array; slot 1 matches &gEngineStateVar_88. */
    return (&gEngineStateVar_87 + slot_idx) == &gEngineStateVar_88;
}

static inline BytePtr jfgGetRomListAllocBuf(s32 slot_idx) {
    /* TODO: gEngineStateVar_89 is slot 0 of a 2-slot BytePtr array (0x800F2CF0..0x800F2CF4). */
    s32 *slots = &gEngineStateVar_89;
    return (BytePtr)(uintptr_t)(u32)slots[slot_idx];
}

static inline void jfgSetRomListAllocBuf(s32 slot_idx, BytePtr buf) {
    /* TODO: gEngineStateVar_89 is slot 0 of a 2-slot BytePtr array (0x800F2CF0..0x800F2CF4). */
    s32 *slots = &gEngineStateVar_89;
    slots[slot_idx] = (s32)(intptr_t)buf;
}

static inline const s16 *jfgGetPlayerArmorCharTable(s32 armor_idx) {
    /* TODO: gEngineDataVar_41 is the first of 9 s16 * pointers at 0x800A0930..0x800A0950. */
    s32 *tables = &gEngineDataVar_41;
    return (const s16 *)(uintptr_t)(u32)tables[armor_idx];
}

static inline s16 jfgGetRaceCharObjType(s32 idx) {
    /* TODO: gEngineDataVar_42 is an s16[8] table at 0x800A0954..0x800A0962. */
    const s16 *table = (const s16 *)&gEngineDataVar_42;
    return table[idx];
}

static inline s16 jfgGetMultiCharObjType(s32 idx) {
    /* TODO: gEngineDataVar_43 is an s16 table at 0x800A0964. */
    const s16 *table = (const s16 *)&gEngineDataVar_43;
    return table[idx];
}

static inline s16 jfgGetWeaponPowerUpObjType(s32 idx) {
    /* TODO: game_api.h types weaponPowerUpObjects as s32 instead of s16[]. */
    const s16 *table = (const s16 *)&weaponPowerUpObjects;
    return table[idx];
}

static inline u32 jfgGetRomTabEntry(s32 rom_idx) {
    const u32 *rom_tab = RomTab;
    return rom_tab[rom_idx];
}

static inline s16 jfgGetObjIndexEntry(s32 obj_id) {
    const s16 *obj_idx = objindex;
    return obj_idx[obj_id];
}

static inline OpaquePtr jfgGetMineSlot(s32 idx) {
    /* TODO: gEngineStateVar_95..98 root an 8-element mine pointer array at 0x800F2D20..0x800F2D3C. */
    u32 *slots = &gEngineStateVar_95;
    return (OpaquePtr)(uintptr_t)slots[idx];
}

static inline void jfgSetMineSlot(s32 idx, OpaquePtr mine) {
    /* TODO: gEngineStateVar_95..98 root an 8-element mine pointer array at 0x800F2D20..0x800F2D3C. */
    u32 *slots = &gEngineStateVar_95;
    slots[idx] = (u32)(uintptr_t)mine;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B08_H */
