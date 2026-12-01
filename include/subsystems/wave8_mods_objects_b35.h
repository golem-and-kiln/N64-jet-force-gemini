#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B35_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B35_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "types/jfg_state_ctx.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_9.c,
 * src/game/modules/objects/mod_objects_9_ext.c, and
 * src/game/modules/objects/mod_objects_9_extra.c (batch wave8_mods_objects_b35).
 */

/* Modphit collision mesh constants. */
#define JFG_MODPHIT_GROUP_SKIP_MASK     0x880
#define JFG_MODPHIT_TRI_VERT_COUNT      3

/* Mr. Hints state machine modes, flags, and constants. */
typedef enum JfgMrhintsMode {
    JFG_MRHINTS_MODE_IDLE               = 0,
    JFG_MRHINTS_MODE_TURN               = 1,
    JFG_MRHINTS_MODE_WAIT_TALK          = 2,
    JFG_MRHINTS_MODE_APPROACH           = 3,
    JFG_MRHINTS_MODE_WALK_TO_PLAYER     = 4,
    JFG_MRHINTS_MODE_FACE_PLAYER        = 5,
    JFG_MRHINTS_MODE_TALK_START         = 6,
    JFG_MRHINTS_MODE_TALK_ALERTED       = 7,
    JFG_MRHINTS_MODE_TALKING            = 8,
    JFG_MRHINTS_MODE_ALT_TALKING        = 9,
    JFG_MRHINTS_MODE_LOOK_DONE          = 10,
    JFG_MRHINTS_MODE_REACT_11           = 11,
    JFG_MRHINTS_MODE_REACT_12           = 12,
    JFG_MRHINTS_MODE_MAGIC_START        = 13,
    JFG_MRHINTS_MODE_MAGIC_END          = 14,
    JFG_MRHINTS_MODE_RETURN_HOME        = 15,
    JFG_MRHINTS_MODE_HIT_16             = 16,
    JFG_MRHINTS_MODE_HIT_17             = 17,
    JFG_MRHINTS_MODE_EMOTE              = 18
} JfgMrhintsMode;

typedef enum JfgMrhintsControlStep {
    JFG_MRHINTS_STEP_EXIT               = -1,
    JFG_MRHINTS_STEP_POST_ANIM          = 15,
    JFG_MRHINTS_STEP_IDLE_DONE          = 17,
    JFG_MRHINTS_STEP_MODE_7             = 24,
    JFG_MRHINTS_STEP_MODE_8             = 25,
    JFG_MRHINTS_STEP_MODE_9             = 26,
    JFG_MRHINTS_STEP_MODE_10            = 27,
    JFG_MRHINTS_STEP_MODE_11            = 28,
    JFG_MRHINTS_STEP_MODE_12            = 29,
    JFG_MRHINTS_STEP_MODE_13            = 30,
    JFG_MRHINTS_STEP_MODE_14            = 31,
    JFG_MRHINTS_STEP_MODE_15            = 32,
    JFG_MRHINTS_STEP_MODE_16_17         = 33,
    JFG_MRHINTS_STEP_MODE_18            = 34,
    JFG_MRHINTS_STEP_IDLE_REMOVING      = 35,
    JFG_MRHINTS_STEP_IDLE_ACTIVE        = 37,
    JFG_MRHINTS_STEP_TALK_CHECK         = 61,
    JFG_MRHINTS_STEP_TALK_NONE          = 62
} JfgMrhintsControlStep;

#define JFG_MRHINTS_HIT_HEALTH          0x100
#define JFG_MRHINTS_HIT_FLAGS           0x11U
#define JFG_MRHINTS_MODEL_ALT_TALK      0x304
#define JFG_MRHINTS_MODEL_KIOSK         0x264
#define JFG_MRHINTS_PAUSE_DISABLE_TICKS 0xA
#define JFG_MRHINTS_HINT_TEXT_A         0x2B
#define JFG_MRHINTS_HINT_TEXT_B         0x2C
#define JFG_MRHINTS_MAGIC_TUNE          0x46U
#define JFG_MRHINTS_SFX_MAGIC_START     0xFA
#define JFG_MRHINTS_SFX_OBJECT_LOAD     6
#define JFG_MRHINTS_SPAWN_Y_OFFSET      30.0f
#define JFG_MRHINTS_SPAWN_SCALE         8.0f
#define JFG_MRHINTS_SPAWN_PARAM         1.0f
#define JFG_MRHINTS_HOME_ARRIVE_DIST_SQ 144.0f
#define JFG_MRHINTS_RETURN_TIMER_TICKS  0xF0U
#define JFG_MRHINTS_WAIT_TIMER_HOME     0x3C
#define JFG_MRHINTS_WAIT_TIMER_IDLE     0xF
#define JFG_MRHINTS_WANDER_JITTER       0x720
#define JFG_MRHINTS_LOOK_RND_MAX        1000
#define JFG_MRHINTS_LOOK_RND_THRESH     0x3E3
#define JFG_MRHINTS_LOOK_RND_REACT      0x3E7
#define JFG_MRHINTS_LOOK_RND_EMOTE      0x3E8
#define JFG_MRHINTS_JOY_TALK_BTN        0x8000U
#define JFG_MRHINTS_PLAYER_BUSY_STATE   0xBU
#define JFG_MRHINTS_YAW_CONVERGE_LIM    0x1555
#define JFG_MRHINTS_BACK_ANGLE_LIM      0x6AAB

/* Pause screen clear Fast3D display list constants. */
#define JFG_PAUSE_CLEAR_DL_SETPRIMCOLOR 0xFA000000U
#define JFG_PAUSE_CLEAR_PRIM_WHITE      0xFFFFFFFFU
#define JFG_PAUSE_CLEAR_DL_SETENVCOLOR  0xFB000000U
#define JFG_PAUSE_CLEAR_ENV_ALPHA       0x000000FFU
#define JFG_PAUSE_CLEAR_DL_VTX_BASE     0x04000030U
#define JFG_PAUSE_CLEAR_DL_VTX_ALIGN_M  0x6U
#define JFG_PAUSE_CLEAR_DL_VTX_MODE     0x20U
#define JFG_PAUSE_CLEAR_DL_TRI          0x05110020U

/* Collectable item check/grant modes and constants. */
typedef enum JfgCollectableCheckType {
    JFG_COLLECT_TYPE_GAME_FLAG          = 0,
    JFG_COLLECT_TYPE_PLAYER_ITEM        = 1,
    JFG_COLLECT_TYPE_PLAYER_WEAPON      = 2,
    JFG_COLLECT_TYPE_ANYONE_ITEM        = 3
} JfgCollectableCheckType;

#define JFG_COLLECT_SFX_FLAG            0x1000
#define JFG_COLLECT_SFX_MASK            0xEFFF
#define JFG_COLLECT_DITTY_MASK          0xFF
#define JFG_COLLECT_SPECIAL_MODEL_MIN   0x265
#define JFG_COLLECT_SPECIAL_MODEL_MAX   0x268
#define JFG_COLLECT_FLAG_GEM_A          0x2C
#define JFG_COLLECT_FLAG_GEM_B          0x2D
#define JFG_COLLECT_FLAG_GEM_C          0x2E
#define JFG_COLLECT_GEM_DITTY_BASE      0x46

/* Modphit 10-byte vertex record. */
typedef struct JfgModpHitVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 reserved_06[4];          /* 0x06..0x09 */
} JfgModpHitVertex;

STATIC_ASSERT(sizeof(JfgModpHitVertex) == 0x0A, "JfgModpHitVertex must be 10 bytes");

/* Modphit 16-byte triangle entry. */
typedef struct JfgModpHitTri {
    u8 flags;                   /* 0x00 */
    u8 vert_indices[3];         /* 0x01..0x03 */
    u8 reserved_04[0x0C];       /* 0x04..0x0F */
} JfgModpHitTri;

STATIC_ASSERT(sizeof(JfgModpHitTri) == 0x10, "JfgModpHitTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgModpHitTri, vert_indices) == 0x01, "JfgModpHitTri.vert_indices offset mismatch");

/* Modphit 16-byte group descriptor. */
typedef struct JfgModpHitGroup {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 vtx_base;               /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u8 reserved_0A[0x02];       /* 0x0A..0x0B */
    s32 flags;                  /* 0x0C */
} JfgModpHitGroup;

STATIC_ASSERT(sizeof(JfgModpHitGroup) == 0x10, "JfgModpHitGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgModpHitGroup, vtx_base) == 0x06, "JfgModpHitGroup.vtx_base offset mismatch");
STATIC_ASSERT(offsetof(JfgModpHitGroup, tri_start) == 0x08, "JfgModpHitGroup.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgModpHitGroup, flags) == 0x0C, "JfgModpHitGroup.flags offset mismatch");

/* Modphit model data header holding vertex array pointer. */
typedef struct JfgModpHitData {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    JfgModpHitVertex *vertices; /* 0x04 */
} JfgModpHitData;

/* Modphit collision mesh header. */
typedef struct JfgModpHitMesh {
    u8 reserved_00[0x16];       /* 0x00..0x15 */
    s16 num_groups;             /* 0x16 */
    u8 reserved_18[0x08];       /* 0x18..0x1F */
    JfgModpHitTri *tris;        /* 0x20 */
    JfgModpHitGroup *groups;    /* 0x24 */
} JfgModpHitMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModpHitData, vertices) == 0x04, "JfgModpHitData.vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgModpHitMesh, num_groups) == 0x16, "JfgModpHitMesh.num_groups offset mismatch");
STATIC_ASSERT(offsetof(JfgModpHitMesh, tris) == 0x20, "JfgModpHitMesh.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgModpHitMesh, groups) == 0x24, "JfgModpHitMesh.groups offset mismatch");
#endif

/* Mr. Hints level setup parameter block passed to mrhintsInit. */
typedef struct JfgMrhintsInitParams {
    s16 model_id;               /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 home_x;                 /* 0x04 */
    s16 home_y;                 /* 0x06 */
    s16 home_z;                 /* 0x08 */
    s16 wander_radius;          /* 0x0A */
    u8 scale_byte;              /* 0x0C */
    u8 talk_radius;             /* 0x0D */
    u8 text_id;                 /* 0x0E */
    u8 hint_bit;                /* 0x0F */
    s16 yaw;                    /* 0x10 */
    s8 talk_max_dy_half;        /* 0x12 */
    s8 talk_min_dy_half;        /* 0x13 */
} JfgMrhintsInitParams;

STATIC_ASSERT(sizeof(JfgMrhintsInitParams) == 0x14, "JfgMrhintsInitParams must be 20 bytes");
STATIC_ASSERT(offsetof(JfgMrhintsInitParams, yaw) == 0x10, "JfgMrhintsInitParams.yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsInitParams, talk_min_dy_half) == 0x13, "JfgMrhintsInitParams.talk_min_dy_half offset mismatch");

/* Mr. Hints 12-byte animation entry referenced by type config. */
typedef struct JfgMrhintsAnimEntry {
    s16 flags_00;               /* 0x00 */
    s16 anim_id;                /* 0x02 */
    f32 anim_rate;              /* 0x04 */
    f32 target_speed;           /* 0x08 */
} JfgMrhintsAnimEntry;

STATIC_ASSERT(sizeof(JfgMrhintsAnimEntry) == 0x0C, "JfgMrhintsAnimEntry must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMrhintsAnimEntry, anim_id) == 0x02, "JfgMrhintsAnimEntry.anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsAnimEntry, anim_rate) == 0x04, "JfgMrhintsAnimEntry.anim_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsAnimEntry, target_speed) == 0x08, "JfgMrhintsAnimEntry.target_speed offset mismatch");

/* Mr. Hints 56-byte type configuration table entry at gMod032_mrhintsinit_data_1. */
typedef struct JfgMrhintsTypeCfg {
    s16 model_id;               /* 0x00 */
    s16 yaw_offset;             /* 0x02 */
    JfgMrhintsAnimEntry *anims; /* 0x04 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    s8 *hit_reaction_table;     /* 0x0C */
    f32 sfx_frame;              /* 0x10 */
    f32 spawn_obj_frame;        /* 0x14 */
    f32 trigger_min_frame;      /* 0x18 */
    f32 trigger_max_frame;      /* 0x1C */
    u16 trigger_val;            /* 0x20 */
    s16 spawn_dist;             /* 0x22 */
    f32 level_start_frame;      /* 0x24 */
    f32 exit_min_frame;         /* 0x28 */
    f32 exit_max_frame;         /* 0x2C */
    s32 exit_val;               /* 0x30 */
    s32 default_draw_flag;      /* 0x34 */
} JfgMrhintsTypeCfg;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMrhintsTypeCfg) == 0x38, "JfgMrhintsTypeCfg must be 56 bytes");
STATIC_ASSERT(offsetof(JfgMrhintsTypeCfg, sfx_frame) == 0x10, "JfgMrhintsTypeCfg.sfx_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsTypeCfg, spawn_dist) == 0x22, "JfgMrhintsTypeCfg.spawn_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsTypeCfg, exit_val) == 0x30, "JfgMrhintsTypeCfg.exit_val offset mismatch");
#endif

/* Mr. Hints object private state block at obj->state (+0x68). */
typedef struct JfgMrhintsState {
    u8 mode;                    /* 0x00 */
    s8 hint_unread;             /* 0x01 */
    s16 target_yaw;             /* 0x02 */
    f32 home_x;                 /* 0x04 */
    f32 home_y;                 /* 0x08 */
    f32 home_z;                 /* 0x0C */
    f32 wander_radius;          /* 0x10 */
    f32 wander_radius_sq;       /* 0x14 */
    f32 talk_radius;            /* 0x18 */
    f32 talk_max_dy;            /* 0x1C */
    f32 talk_min_dy;            /* 0x20 */
    f32 cur_speed;              /* 0x24 */
    f32 target_speed;           /* 0x28 */
    s32 sound_handle;           /* 0x2C */
    s8 wait_timer;              /* 0x30 */
    u8 text_id;                 /* 0x31 */
    u8 hint_bit;                /* 0x32 */
    u8 next_mode;               /* 0x33 */
    u8 alerted;                 /* 0x34 */
    u8 talk_count;              /* 0x35 */
    u8 return_home;             /* 0x36 */
    u8 return_timer;            /* 0x37 */
} JfgMrhintsState;

STATIC_ASSERT(sizeof(JfgMrhintsState) == 0x38, "JfgMrhintsState must be 56 bytes");
STATIC_ASSERT(offsetof(JfgMrhintsState, wait_timer) == 0x30, "JfgMrhintsState.wait_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsState, return_timer) == 0x37, "JfgMrhintsState.return_timer offset mismatch");

/* Mr. Hints model definition header at obj->model_def (+0x40). */
typedef struct JfgMrhintsModelDef {
    f32 base_scale;             /* 0x00 */
    u8 reserved_04[0xB0];       /* 0x04..0xB3 */
    s16 hit_x;                  /* 0xB4 */
    s16 hit_y;                  /* 0xB6 */
    s16 hit_z;                  /* 0xB8 */
    u8 hit_shape;               /* 0xBA */
    u8 reserved_BB;             /* 0xBB */
    f32 hit_radius;             /* 0xBC */
    f32 hit_height;             /* 0xC0 */
} JfgMrhintsModelDef;

STATIC_ASSERT(offsetof(JfgMrhintsModelDef, hit_x) == 0xB4, "JfgMrhintsModelDef.hit_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsModelDef, hit_height) == 0xC0, "JfgMrhintsModelDef.hit_height offset mismatch");

/* Mr. Hints hitbox slice at obj->hitbox (+0x4C). */
typedef struct JfgMrhintsHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
} JfgMrhintsHitbox;

STATIC_ASSERT(offsetof(JfgMrhintsHitbox, health) == 0x06, "JfgMrhintsHitbox.health offset mismatch");

/* Mr. Hints model data header slice at model_inst->model_data (+0x00). */
typedef struct JfgMrhintsModelData {
    u8 reserved_00[0x4E];       /* 0x00..0x4D */
    s8 has_bones;               /* 0x4E */
} JfgMrhintsModelData;

STATIC_ASSERT(offsetof(JfgMrhintsModelData, has_bones) == 0x4E, "JfgMrhintsModelData.has_bones offset mismatch");

/* Mr. Hints model instance slice in obj->model_insts[0]. */
typedef struct JfgMrhintsModelInst {
    JfgMrhintsModelData *model_data; /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x06];       /* 0x04..0x09 */
#else
    u8 reserved_04[0x02];
#endif
    s8 dirty;                   /* 0x0A */
} JfgMrhintsModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMrhintsModelInst, dirty) == 0x0A, "JfgMrhintsModelInst.dirty offset mismatch");
#endif

/* Player private state slice used during Mr. Hints conversation initiation. */
typedef struct JfgMrhintsPlayerState {
    u8 reserved_00[0x1F9];      /* 0x00..0x1F8 */
    s8 talking_flag;            /* 0x1F9 */
    u8 reserved_1FA[0x36E];     /* 0x1FA..0x567 */
    u8 action_state;            /* 0x568 */
    u8 reserved_569[0x5F];      /* 0x569..0x5C7 */
    s16 lock_timer;             /* 0x5C8 */
} JfgMrhintsPlayerState;

STATIC_ASSERT(offsetof(JfgMrhintsPlayerState, talking_flag) == 0x1F9, "JfgMrhintsPlayerState.talking_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsPlayerState, action_state) == 0x568, "JfgMrhintsPlayerState.action_state offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsPlayerState, lock_timer) == 0x5C8, "JfgMrhintsPlayerState.lock_timer offset mismatch");

/* Mr. Hints and player world object header. */
typedef struct JfgMrhintsObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    Vec3f vel;                          /* 0x1C..0x27 */
    f32 anim_t;                         /* 0x28 */
    u8 reserved_2C[0x0F];               /* 0x2C..0x3A */
    s8 cur_anim_id;                     /* 0x3B */
    u8 reserved_3C[0x04];               /* 0x3C..0x3F */
    JfgMrhintsModelDef *model_def;      /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x06];               /* 0x44..0x49 */
#else
    u8 reserved_44[0x02];
#endif
    s16 model_id;                       /* 0x4A */
    JfgMrhintsHitbox *hitbox;           /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x18];               /* 0x50..0x67 */
#else
    u8 reserved_50[0x10];
#endif
    OpaquePtr state_raw;                /* 0x68 */
    JfgMrhintsModelInst **model_insts;  /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];               /* 0x70..0x83 */
#else
    u8 reserved_70[0x0C];
#endif
    s32 part_flags;                     /* 0x84 */
    s32 reserved_88;                    /* 0x88 */
    s32 hint_active;                    /* 0x8C */
    u8 reserved_90[0x03];               /* 0x90..0x92 */
    u8 queued_for_removal;              /* 0x93 */
} JfgMrhintsObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMrhintsObj, anim_t) == 0x28, "JfgMrhintsObj.anim_t offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, cur_anim_id) == 0x3B, "JfgMrhintsObj.cur_anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, model_def) == 0x40, "JfgMrhintsObj.model_def offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, model_id) == 0x4A, "JfgMrhintsObj.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, hitbox) == 0x4C, "JfgMrhintsObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, state_raw) == 0x68, "JfgMrhintsObj.state_raw offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, model_insts) == 0x6C, "JfgMrhintsObj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, part_flags) == 0x84, "JfgMrhintsObj.part_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, hint_active) == 0x8C, "JfgMrhintsObj.hint_active offset mismatch");
STATIC_ASSERT(offsetof(JfgMrhintsObj, queued_for_removal) == 0x93, "JfgMrhintsObj.queued_for_removal offset mismatch");
#endif

/* Collectable descriptor table entry at gMod042_frontkeyboardgettiltlist_bss_23. */
typedef struct JfgCollectableDef {
    s16 model_id;               /* 0x00 (-1 terminates table) */
    s16 keep_flag;              /* 0x02 */
    u8 check_types[2];          /* 0x04..0x05 */
    u8 check_ids[2];            /* 0x06..0x07 */
    s16 msg_id;                 /* 0x08 */
    s16 sfx_or_ditty;           /* 0x0A */
    f32 collect_radius_sq;      /* 0x0C */
    f32 min_dy;                 /* 0x10 */
    f32 max_dy;                 /* 0x14 */
    f32 part_radius_sq;         /* 0x18 */
    u16 part_trigger;           /* 0x1C */
    s16 rot_speed;              /* 0x1E */
} JfgCollectableDef;

STATIC_ASSERT(sizeof(JfgCollectableDef) == 0x20, "JfgCollectableDef must be 32 bytes");
STATIC_ASSERT(offsetof(JfgCollectableDef, check_ids) == 0x06, "JfgCollectableDef.check_ids offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableDef, collect_radius_sq) == 0x0C, "JfgCollectableDef.collect_radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableDef, rot_speed) == 0x1E, "JfgCollectableDef.rot_speed offset mismatch");

/* Player private state header read by collectableControl. */
typedef struct JfgCollectablePlayerState {
    s8 player_idx;              /* 0x00 */
    s8 char_id;                 /* 0x01 */
} JfgCollectablePlayerState;

/* Collectable and player world object header. */
typedef struct JfgCollectableObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 reserved_18[0x22];               /* 0x18..0x39 */
    s8 collected;                       /* 0x3A */
    u8 reserved_3B[0x0F];               /* 0x3B..0x49 */
    s16 model_id;                       /* 0x4A */
    u8 reserved_4C[0x1C];               /* 0x4C..0x67 */
    JfgCollectablePlayerState *state;   /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x18];               /* 0x6C..0x83 */
#else
    u8 reserved_6C[0x14];
#endif
    s32 part_flag;                      /* 0x84 */
    s32 check_initial_owned;            /* 0x88 */
} JfgCollectableObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCollectableObj, pos) == 0x0C, "JfgCollectableObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableObj, collected) == 0x3A, "JfgCollectableObj.collected offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableObj, model_id) == 0x4A, "JfgCollectableObj.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableObj, state) == 0x68, "JfgCollectableObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableObj, part_flag) == 0x84, "JfgCollectableObj.part_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgCollectableObj, check_initial_owned) == 0x88, "JfgCollectableObj.check_initial_owned offset mismatch");
#endif

/* Zero-cast ABI helpers for Mr. Hints functions. */
static inline JfgMrhintsObj *jfgMrhintsObjFromS16(s16 *raw) {
    void *ptr = raw;
    return ptr;
}

static inline JfgMrhintsObj *jfgMrhintsObjFromWord(s32 word) {
    return (JfgMrhintsObj *)(uintptr_t)(u32)word;
}

static inline s16 *jfgMrhintsObjAsS16(JfgMrhintsObj *obj) {
    void *ptr = obj;
    return ptr;
}

static inline f32 *jfgMrhintsObjAsF32Ptr(JfgMrhintsObj *obj) {
    /* TODO: game_api.h types hitInitObjectHit arg 0 as f32 * instead of OpaquePtr. */
    void *ptr = obj;
    return ptr;
}

static inline JfgMrhintsState *jfgMrhintsObjState(JfgMrhintsObj *obj) {
    return obj->state_raw;
}

static inline JfgMrhintsPlayerState *jfgMrhintsPlayerState(JfgMrhintsObj *player) {
    return player->state_raw;
}

static inline BytePtr jfgMrhintsModelInstAsBytes(JfgMrhintsModelInst *inst) {
    void *ptr = inst;
    return ptr;
}

static inline const JfgMrhintsTypeCfg *jfgMrhintsTypeTable(void) {
    const void *ptr = &gMod032_mrhintsinit_data_1;
    return ptr;
}

static inline BytePtr jfgMrhintsClearScreenPtr(void) {
    /* TODO: jfg_overlay_globals.h types gMod032_mrhintsinit_data_28 as s32 instead of u8[]. */
    void *ptr = &gMod032_mrhintsinit_data_28;
    return ptr;
}

static inline s16 *jfgMrhintsAnimsAsS16(JfgMrhintsAnimEntry *anims) {
    void *ptr = anims;
    return ptr;
}

static inline s32 jfgMrhintsGetStep(const JfgMrhintsControlState *st) {
    return st->flow_block;
}

static inline void jfgMrhintsSetStep(JfgMrhintsControlState *st, s32 step) {
    st->flow_block = step;
}

static inline JfgMrhintsState *jfgMrhintsGetState(const JfgMrhintsControlState *st) {
    void *ptr = st->tmp_s0;
    return ptr;
}

static inline JfgMrhintsAnimEntry *jfgMrhintsGetAnims(const JfgMrhintsControlState *st) {
    void *ptr = st->tmp_s2;
    return ptr;
}

static inline const JfgMrhintsTypeCfg *jfgMrhintsGetTypeCfg(const JfgMrhintsControlState *st) {
    const void *ptr = st->stk_3C;
    return ptr;
}

static inline f32 jfgMrhintsGetDtFloat(const JfgMrhintsControlState *st) {
    return st->stk_34;
}

static inline u8 jfgMrhintsGetModeByte(const JfgMrhintsControlState *st) {
    return st->tmp_a3;
}

static inline f32 jfgMrhintsGetDeltaHomeX(const JfgMrhintsControlState *st) {
    return st->tmp_f12_2;
}

static inline f32 jfgMrhintsGetDeltaHomeZ(const JfgMrhintsControlState *st) {
    return st->tmp_f14_2;
}

static inline JfgMrhintsObj *jfgMrhintsGetPlayerObj(const JfgMrhintsControlState *st) {
    void *ptr = st->stk_48;
    return ptr;
}

static inline void jfgMrhintsSetPlayerObj(JfgMrhintsControlState *st, JfgMrhintsObj *player) {
    st->stk_48 = jfgMrhintsObjAsS16(player);
}

static inline JfgMrhintsObj *jfgMrhintsGetTalkCandidatePlayer(const JfgMrhintsControlState *st) {
    void *ptr = st->tmp_v0_11;
    return ptr;
}

static inline void jfgMrhintsSetEndRequested(JfgMrhintsControlState *st, s16 flag) {
    st->stk_5A = flag;
}

/* Zero-cast ABI helpers for pauseClearScreen. */
static inline BytePtr *jfgPauseClearGfxSlot(void) {
    void *ptr = &frontgfx;
    return ptr;
}

static inline BytePtr *jfgPauseClearMtxSlot(void) {
    void *ptr = &frontmtx;
    return ptr;
}

static inline void jfgPauseClearEmitGfx(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)frontgfx;
    frontgfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 jfgPauseClearDataAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 jfgPauseClearVtxCmdWord(const void *vtx_ptr) {
    u32 addr = (u32)(uintptr_t)vtx_ptr;
    u32 hdr = ((addr & JFG_PAUSE_CLEAR_DL_VTX_ALIGN_M) | JFG_PAUSE_CLEAR_DL_VTX_MODE) & 0xFFU;
    return (hdr << 16) | JFG_PAUSE_CLEAR_DL_VTX_BASE;
}

/* Zero-cast ABI helpers for collectableInit and collectableControl. */
static inline JfgCollectableObj *jfgCollectableObjFromOpaque(OpaquePtr raw) {
    return raw;
}

static inline JfgCollectableObj *jfgCollectableObjFromS16(s16 *raw) {
    void *ptr = raw;
    return ptr;
}

static inline JfgCollectableObj *jfgCollectableObjFromWord(s32 word) {
    return (JfgCollectableObj *)(uintptr_t)(u32)word;
}

static inline const JfgCollectableDef *jfgCollectableTable(void) {
    const void *ptr = &gMod042_frontkeyboardgettiltlist_bss_23;
    return ptr;
}

static inline BytePtr jfgCollectablePlayerStateAsBytes(JfgCollectablePlayerState *pstate) {
    void *ptr = pstate;
    return ptr;
}

static inline s32 jfgCollectablePlayerHas(s32 player_idx, s32 char_id, s32 item_id) {
    /* TODO: game_api.h truncates mainPlayerHas(player_idx, char_id, item_id) to (item_id). */
    (void)player_idx;
    (void)char_id;
    return mainPlayerHas(item_id);
}

static inline s32 jfgCollectablePlayerHasWeapon(s32 player_idx, s32 char_id, s32 weapon_id) {
    /* TODO: game_api.h truncates mainPlayerHasWeapon(player_idx, char_id, weapon_id) to (weapon_id). */
    (void)player_idx;
    (void)char_id;
    return mainPlayerHasWeapon(weapon_id);
}

static inline void jfgCollectablePlayerCollected(s32 player_idx, s32 char_id, s32 item_id) {
    /* TODO: game_api.h truncates mainPlayerCollected(player_idx, char_id, item_id) to (char_id, item_id). */
    (void)player_idx;
    mainPlayerCollected(char_id, item_id);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B35_H */
