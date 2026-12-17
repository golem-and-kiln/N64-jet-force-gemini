#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B04_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B04_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for level modules in:
 *   - src/game/modules/level/mod_level_1.c
 *   - src/game/modules/level/mod_level_1_ext.c
 *   - src/game/modules/level/mod_level_1_extra.c
 */

/* Object type and state constants for animswitch, blastdoor, crater, and targetswitch. */
#define JFG_OBJ_TYPE_BLASTDOOR              0x81
#define JFG_HIT_FLAG_SOLID                  0x0001U
#define JFG_HIT_VALUE_RESET                 0x0100
#define JFG_SWITCH_MODE_TIMED               1U

#define JFG_ANIMSWITCH_TICKS_PER_UNIT       6
#define JFG_ANIMSWITCH_HIT_RADIUS_SCALE     8.0f

#define JFG_BLASTDOOR_DIST_SCALE            4
#define JFG_BLASTDOOR_TICKS_PER_UNIT        6
#define JFG_BLASTDOOR_HIT_RADIUS_SCALE      32.0f

#define JFG_CRATER_FADE_RATE                2
#define JFG_CRATER_FRAME_RATE               60.0f

#define JFG_CHAR_ID_MASK                    0x1FU
#define JFG_CHAR_ID_JUNO                    0U
#define JFG_CHAR_ID_VELA                    1U
#define JFG_CHAR_ID_LUPUS                   2U

#define JFG_GFX_CMD_DL                      0x06000000U
#define JFG_GFX_CMD_MODELDL                 0xBF000000U
#define JFG_GFX_CMD_SETPRIMCOLOR            0xFA000000U
#define JFG_GFX_COLOR_WHITE_RGBA            0xFFFFFFFFU
#define JFG_KSEG0_WRAP_OFFSET               0x80000000U

#define JFG_BRIDGE_BATCH_SKIP_MASK          0x880U
#define JFG_BRIDGE_EDGE_SHARED_BIT          0x8000U
#define JFG_BRIDGE_TRI_EDGE_MASK            0xF8U
#define JFG_BRIDGE_EXT_SCALE                10.0f
#define JFG_BRIDGE_CONCAVE_TEST_SCALE       5.0f

#define JFG_TARGETSWITCH_HIT_RADIUS_SCALE   10.0f
#define JFG_TARGETSWITCH_STAGE_COUNT        4
#define JFG_TARGETSWITCH_PART_BASE          4U
#define JFG_TARGETSWITCH_ANIM_RATE          0.01f
#define JFG_TARGETSWITCH_SFX_HIT            0x193
#define JFG_TARGETSWITCH_SFX_RESET          0x194
#define JFG_TARGETSWITCH_DITTY_CLEAR        0x0F
#define JFG_TARGETSWITCH_OPENER_TYPE        0x40
#define JFG_TARGETSWITCH_UNLOCK_FLAGS       0x10
#define JFG_TARGETSWITCH_TEX_ON             0x100
#define JFG_TARGETSWITCH_HIT_SHAPE          1
#define JFG_TARGETSWITCH_HIT_GROUP          0x18
#define JFG_TARGETSWITCH_HIT_RY             5
#define JFG_TARGETSWITCH_HIT_RZ             (-8)

#define JFG_BSP_REGION_MAX_EDGES            0xC00

/* Blast door movement state (JfgBlastDoorState.status). */
typedef enum JfgBlastDoorStatus {
    JFG_BLASTDOOR_CLOSED    = 0,
    JFG_BLASTDOOR_OPEN      = 1,
    JFG_BLASTDOOR_CLOSING   = 2,
    JFG_BLASTDOOR_OPENING   = 3
} JfgBlastDoorStatus;

/* Blast door initial open condition mode (JfgBlastDoorSetup.open_rule). */
typedef enum JfgBlastDoorOpenRule {
    JFG_BLASTDOOR_RULE_ALWAYS_OPEN      = 1,
    JFG_BLASTDOOR_RULE_NIGHT_VISION_ON  = 2,
    JFG_BLASTDOOR_RULE_NIGHT_VISION_OFF = 3,
    JFG_BLASTDOOR_RULE_CHAR_JUNO        = 4,
    JFG_BLASTDOOR_RULE_CHAR_VELA        = 5,
    JFG_BLASTDOOR_RULE_CHAR_LUPUS       = 6
} JfgBlastDoorOpenRule;

/* Object archetype slice pointed to by obj->def (+0x40). */
typedef struct JfgLevelObjDef {
    u8 reserved_00[0x1F];           /* 0x00..0x1E */
    s8 model_slot_count;            /* 0x1F */
} JfgLevelObjDef;

STATIC_ASSERT(offsetof(JfgLevelObjDef, model_slot_count) == 0x1F, "JfgLevelObjDef.model_slot_count offset mismatch");

/* Object hitbox slice pointed to by obj->hitbox (+0x4C). */
typedef struct JfgLevelObjHitbox {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 hit_value;                  /* 0x06 */
    u8 reserved_08[0x02];           /* 0x08..0x09 */
    u16 flags;                      /* 0x0A */
} JfgLevelObjHitbox;

STATIC_ASSERT(offsetof(JfgLevelObjHitbox, hit_value) == 0x06, "JfgLevelObjHitbox.hit_value offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObjHitbox, flags) == 0x0A, "JfgLevelObjHitbox.flags offset mismatch");

/* Model display-list header referenced by blastdoorDraw. */
typedef struct JfgBlastdoorModelData {
    u8 reserved_00[0x74];           /* 0x00..0x73 */
    u32 opaque_dl;                  /* 0x74 */
    u32 translucent_dl;             /* 0x78 */
} JfgBlastdoorModelData;

STATIC_ASSERT(offsetof(JfgBlastdoorModelData, opaque_dl) == 0x74, "JfgBlastdoorModelData.opaque_dl offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastdoorModelData, translucent_dl) == 0x78, "JfgBlastdoorModelData.translucent_dl offset mismatch");

/* Per-panel model instance referenced by obj->models[1..2] in blastdoorDraw. */
typedef struct JfgBlastdoorModelInst {
    JfgBlastdoorModelData *model;   /* 0x00 */
    u32 vtx_seg_offset;             /* 0x04 */
} JfgBlastdoorModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBlastdoorModelInst, vtx_seg_offset) == 0x04, "JfgBlastdoorModelInst.vtx_seg_offset offset mismatch");
#endif

/* Setup record passed to animswitchInit. */
typedef struct JfgAnimSwitchSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 init_active;                 /* 0x0A */
    u8 path_id;                     /* 0x0B */
    u8 mode;                        /* 0x0C */
    u8 scale_byte;                  /* 0x0D */
    s16 rot_x;                      /* 0x0E */
    s16 rot_y;                      /* 0x10 */
    u16 duration_units;             /* 0x12 */
} JfgAnimSwitchSetup;

STATIC_ASSERT(offsetof(JfgAnimSwitchSetup, init_active) == 0x0A, "JfgAnimSwitchSetup.init_active offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchSetup, scale_byte) == 0x0D, "JfgAnimSwitchSetup.scale_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchSetup, rot_x) == 0x0E, "JfgAnimSwitchSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchSetup, duration_units) == 0x12, "JfgAnimSwitchSetup.duration_units offset mismatch");

/* Animated switch object instance with inline state at 0x88..0x8F. */
typedef struct JfgAnimSwitchObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x22];           /* 0x18..0x39 */
    s8 model_slot;                  /* 0x3A */
    u8 reserved_3B[0x05];           /* 0x3B..0x3F */
    JfgLevelObjDef *def;            /* 0x40 */
    u8 reserved_44[0x08];           /* 0x44..0x4B */
    JfgLevelObjHitbox *hitbox;      /* 0x4C */
    u8 reserved_50[0x38];           /* 0x50..0x87 */
    u8 active;                      /* 0x88 */
    u8 path_id;                     /* 0x89 */
    u8 mode;                        /* 0x8A */
    u8 pad_8B;                      /* 0x8B */
    s16 duration;                   /* 0x8C */
    s16 timer;                      /* 0x8E */
} JfgAnimSwitchObj;

STATIC_ASSERT(offsetof(JfgAnimSwitchObj, scale) == 0x08, "JfgAnimSwitchObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchObj, model_slot) == 0x3A, "JfgAnimSwitchObj.model_slot offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimSwitchObj, def) == 0x40, "JfgAnimSwitchObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchObj, hitbox) == 0x4C, "JfgAnimSwitchObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchObj, active) == 0x88, "JfgAnimSwitchObj.active offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchObj, duration) == 0x8C, "JfgAnimSwitchObj.duration offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSwitchObj, timer) == 0x8E, "JfgAnimSwitchObj.timer offset mismatch");
#endif

/* Setup record passed to blastdoorInit. */
typedef struct JfgBlastDoorSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 door_id;                     /* 0x0A */
    u8 rot_x_hi;                    /* 0x0B */
    s16 scale_raw;                  /* 0x0C */
    u8 color_tint;                  /* 0x0E */
    u8 door_mode_0F;                     /* 0x0F */
    u8 open_rule;                   /* 0x10 */
    u8 max_offset_units;            /* 0x11 */
    u8 open_time_units;             /* 0x12 */
    u8 close_time_units;            /* 0x13 */
} JfgBlastDoorSetup;

STATIC_ASSERT(offsetof(JfgBlastDoorSetup, door_id) == 0x0A, "JfgBlastDoorSetup.door_id offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastDoorSetup, scale_raw) == 0x0C, "JfgBlastDoorSetup.scale_raw offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastDoorSetup, open_rule) == 0x10, "JfgBlastDoorSetup.open_rule offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastDoorSetup, close_time_units) == 0x13, "JfgBlastDoorSetup.close_time_units offset mismatch");

/* Blast door runtime state stored in obj->state_ptr (+0x68). */
typedef struct JfgBlastDoorState {
    u8 door_id;                     /* 0x00 */
    u8 status;                      /* 0x01 */
    u8 color_tint;                  /* 0x02 */
    u8 door_mode_03;                     /* 0x03 */
    f32 max_offset;                 /* 0x04 */
    f32 open_speed;                 /* 0x08 */
    f32 close_speed;                /* 0x0C */
    f32 cur_offset;                 /* 0x10 */
    f32 cur_vel;                    /* 0x14 */
} JfgBlastDoorState;

STATIC_ASSERT(offsetof(JfgBlastDoorState, max_offset) == 0x04, "JfgBlastDoorState.max_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastDoorState, close_speed) == 0x0C, "JfgBlastDoorState.close_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastDoorState, cur_offset) == 0x10, "JfgBlastDoorState.cur_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgBlastDoorState, cur_vel) == 0x14, "JfgBlastDoorState.cur_vel offset mismatch");

/* Setup record passed to craterInit. */
typedef struct JfgCraterSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    s16 rot_x;                      /* 0x0A */
    f32 lifetime;                   /* 0x0C */
    f32 scale_mult;                 /* 0x10 */
} JfgCraterSetup;

STATIC_ASSERT(offsetof(JfgCraterSetup, rot_x) == 0x0A, "JfgCraterSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCraterSetup, lifetime) == 0x0C, "JfgCraterSetup.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgCraterSetup, scale_mult) == 0x10, "JfgCraterSetup.scale_mult offset mismatch");

/* Crater runtime state stored in obj->state_ptr (+0x68). */
typedef struct JfgCraterState {
    f32 lifetime;                   /* 0x00 */
} JfgCraterState;

/* Level descriptor slice returned by levelGetLevel(). */
typedef struct JfgLevelHeaderSlice {
    u8 reserved_00[0x107];          /* 0x000..0x106 */
    u8 night_vision;                /* 0x107 */
} JfgLevelHeaderSlice;

STATIC_ASSERT(offsetof(JfgLevelHeaderSlice, night_vision) == 0x107, "JfgLevelHeaderSlice.night_vision offset mismatch");

/* Character descriptor slice returned by mainGetGameCharacter(). */
typedef struct JfgGameCharSlice {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    u16 char_flags;                 /* 0x04 */
} JfgGameCharSlice;

STATIC_ASSERT(offsetof(JfgGameCharSlice, char_flags) == 0x04, "JfgGameCharSlice.char_flags offset mismatch");

/* Shared level object header for blastdoor, crater, and targetswitch. */
typedef struct JfgLevelObject {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x10];           /* 0x18..0x27 */
    f32 anim_frame;                 /* 0x28 */
    u8 reserved_2C[0x0D];           /* 0x2C..0x38 */
    u8 alpha;                       /* 0x39 */
    s8 model_slot;                  /* 0x3A */
    u8 reserved_3B[0x0D];           /* 0x3B..0x47 */
    s16 obj_type;                   /* 0x48 */
    s16 model_id;                   /* 0x4A */
    JfgLevelObjHitbox *hitbox;      /* 0x4C */
    f32 *shadow_scale;              /* 0x50 */
    u8 reserved_54[0x14];           /* 0x54..0x67 */
    OpaquePtr state_ptr;            /* 0x68 */
    OpaquePtr *models;              /* 0x6C */
} JfgLevelObject;

STATIC_ASSERT(offsetof(JfgLevelObject, scale) == 0x08, "JfgLevelObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, pos) == 0x0C, "JfgLevelObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, anim_frame) == 0x28, "JfgLevelObject.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, alpha) == 0x39, "JfgLevelObject.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, model_slot) == 0x3A, "JfgLevelObject.model_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, obj_type) == 0x48, "JfgLevelObject.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLevelObject, hitbox) == 0x4C, "JfgLevelObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, shadow_scale) == 0x50, "JfgLevelObject.shadow_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, state_ptr) == 0x68, "JfgLevelObject.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelObject, models) == 0x6C, "JfgLevelObject.models offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Bridge collision plane builder structs (mod_level_1_ext.c)                 */
/* -------------------------------------------------------------------------- */

/* 10-byte compressed model vertex. */
typedef struct JfgBridgeVtx {
    s16 x;                          /* 0x00 */
    s16 y;                          /* 0x02 */
    s16 z;                          /* 0x04 */
    u8 r;                           /* 0x06 */
    u8 g;                           /* 0x07 */
    u8 b;                           /* 0x08 */
    u8 a;                           /* 0x09 */
} JfgBridgeVtx;

STATIC_ASSERT(sizeof(JfgBridgeVtx) == 0x0A, "JfgBridgeVtx must be 10 bytes");

/* 16-byte model triangle record. */
typedef struct JfgBridgeTri {
    u8 flags;                       /* 0x00 */
    u8 v_idx[3];                    /* 0x01..0x03 */
    u8 payload[0x0C];               /* 0x04..0x0F */
} JfgBridgeTri;

STATIC_ASSERT(sizeof(JfgBridgeTri) == 0x10, "JfgBridgeTri must be 16 bytes");

/* 16-byte model draw batch descriptor. */
typedef struct JfgBridgeBatch {
    u8 reserved_00[0x06];           /* 0x00..0x05 */
    s16 vtx_start;                  /* 0x06 */
    s16 tri_start;                  /* 0x08 */
    u8 reserved_0A[0x02];           /* 0x0A..0x0B */
    u32 flags;                      /* 0x0C */
} JfgBridgeBatch;

STATIC_ASSERT(sizeof(JfgBridgeBatch) == 0x10, "JfgBridgeBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgBridgeBatch, vtx_start) == 0x06, "JfgBridgeBatch.vtx_start offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeBatch, tri_start) == 0x08, "JfgBridgeBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeBatch, flags) == 0x0C, "JfgBridgeBatch.flags offset mismatch");

/* Bridge model instance slice (+0x04 vertex pointer). */
typedef struct JfgBridgeModelInst {
    u8 reserved_00[0x04];           /* 0x00..0x03 */
    JfgBridgeVtx *verts;            /* 0x04 */
} JfgBridgeModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBridgeModelInst, verts) == 0x04, "JfgBridgeModelInst.verts offset mismatch");
#endif

/* Bridge model definition slice (+0x16 batch_count, +0x20 tris, +0x24 batches). */
typedef struct JfgBridgeModelDef {
    u8 reserved_00[0x16];           /* 0x00..0x15 */
    s16 batch_count;                /* 0x16 */
    u8 reserved_18[0x08];           /* 0x18..0x1F */
    JfgBridgeTri *tris;             /* 0x20 */
    JfgBridgeBatch *batches;        /* 0x24 */
} JfgBridgeModelDef;

STATIC_ASSERT(offsetof(JfgBridgeModelDef, batch_count) == 0x16, "JfgBridgeModelDef.batch_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBridgeModelDef, tris) == 0x20, "JfgBridgeModelDef.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeModelDef, batches) == 0x24, "JfgBridgeModelDef.batches offset mismatch");
#endif

/* 14-byte per-triangle collision plane and edge-bevel record. */
typedef struct JfgBridgeTriPlane {
    u16 face_plane_idx;             /* 0x00 */
    u16 edge_plane_idx[3];          /* 0x02..0x07 */
    u16 adj_tri[3];                 /* 0x08..0x0D */
} JfgBridgeTriPlane;

STATIC_ASSERT(sizeof(JfgBridgeTriPlane) == 0x0E, "JfgBridgeTriPlane must be 14 bytes");
STATIC_ASSERT(offsetof(JfgBridgeTriPlane, edge_plane_idx) == 0x02, "JfgBridgeTriPlane.edge_plane_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgeTriPlane, adj_tri) == 0x08, "JfgBridgeTriPlane.adj_tri offset mismatch");

/* Collision plane source populated by hitbridgeinit_step_1. */
typedef struct JfgBridgePlaneSource {
    JfgBridgeTriPlane *tri_planes;  /* 0x00 */
    u32 reserved_04;                /* 0x04 */
    u8 *tri_flags;                  /* 0x08 */
    Vec4f *planes;                  /* 0x0C */
} JfgBridgePlaneSource;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBridgePlaneSource, tri_flags) == 0x08, "JfgBridgePlaneSource.tri_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgBridgePlaneSource, planes) == 0x0C, "JfgBridgePlaneSource.planes offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Target switch structs (mod_level_1_ext.c)                                  */
/* -------------------------------------------------------------------------- */

/* Setup record passed to targetswitchInit. */
typedef struct JfgTargetSwitchSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 door_id;                     /* 0x0A */
    u8 scale_byte;                  /* 0x0B */
    s16 rot_x;                      /* 0x0C */
    s16 rot_y;                      /* 0x0E */
    u8 cutcamera_id;                /* 0x10 */
    u8 timer_idx;                   /* 0x11 */
    u8 hit_count;                   /* 0x12 */
    u8 pad_13;                      /* 0x13 */
    s16 game_flag;                  /* 0x14 */
} JfgTargetSwitchSetup;

STATIC_ASSERT(offsetof(JfgTargetSwitchSetup, door_id) == 0x0A, "JfgTargetSwitchSetup.door_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSwitchSetup, rot_x) == 0x0C, "JfgTargetSwitchSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSwitchSetup, cutcamera_id) == 0x10, "JfgTargetSwitchSetup.cutcamera_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSwitchSetup, game_flag) == 0x14, "JfgTargetSwitchSetup.game_flag offset mismatch");

/* Target switch runtime state stored in obj->state_ptr (+0x68). */
typedef struct JfgTargetSwitchState {
    s16 cur_timer;                  /* 0x00 */
    s16 reset_timer;                /* 0x02 */
    s16 game_flag;                  /* 0x04 */
    u16 hit_threshold;              /* 0x06 */
    u8 door_id;                     /* 0x08 */
    u8 cutcamera_id;                /* 0x09 */
    u8 activated;                   /* 0x0A */
    u8 stage;                       /* 0x0B */
    u8 door_opener_slot;            /* 0x0C */
} JfgTargetSwitchState;

STATIC_ASSERT(offsetof(JfgTargetSwitchState, game_flag) == 0x04, "JfgTargetSwitchState.game_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSwitchState, hit_threshold) == 0x06, "JfgTargetSwitchState.hit_threshold offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSwitchState, door_id) == 0x08, "JfgTargetSwitchState.door_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSwitchState, door_opener_slot) == 0x0C, "JfgTargetSwitchState.door_opener_slot offset mismatch");

/* Texture descriptor header (frame_stride at 0x16). */
typedef struct JfgTargetTexObj {
    u8 reserved_00[0x16];           /* 0x00..0x15 */
    s16 frame_stride;               /* 0x16 */
} JfgTargetTexObj;

STATIC_ASSERT(offsetof(JfgTargetTexObj, frame_stride) == 0x16, "JfgTargetTexObj.frame_stride offset mismatch");

/* Entry in JfgTargetModelData.tex_entries (0x08 bytes). */
typedef struct JfgTargetModelTexEntry {
    JfgTargetTexObj *tex;           /* 0x00 */
    s32 reserved_04;                /* 0x04 */
} JfgTargetModelTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTargetModelTexEntry) == 0x08, "JfgTargetModelTexEntry must be 8 bytes");
#endif

/* Model asset header for animated texture frame updates in targetswitchControl. */
typedef struct JfgTargetModelData {
    u8 reserved_00[0x18];           /* 0x00..0x17 */
    JfgTargetModelTexEntry *tex_entries; /* 0x18 */
    u8 reserved_1C[0x10];           /* 0x1C..0x2B */
    u8 anim_tex_count;              /* 0x2C */
} JfgTargetModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTargetModelData, tex_entries) == 0x18, "JfgTargetModelData.tex_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetModelData, anim_tex_count) == 0x2C, "JfgTargetModelData.anim_tex_count offset mismatch");
#endif

/* Per-instance animated texture slot (0x08 bytes). */
typedef struct JfgTargetModelTexSlot {
    s16 frame_a;                    /* 0x00 */
    s16 frame_b;                    /* 0x02 */
    s32 flags_and_tex_idx;          /* 0x04 */
} JfgTargetModelTexSlot;

STATIC_ASSERT(sizeof(JfgTargetModelTexSlot) == 0x08, "JfgTargetModelTexSlot must be 8 bytes");

/* Model instance header referenced by obj->models[obj->model_slot]. */
typedef struct JfgTargetModelInst {
    JfgTargetModelData *model_data; /* 0x00 */
    u8 reserved_04[0x07];           /* 0x04..0x0A */
    s8 active_buf_idx;              /* 0x0B */
    u8 reserved_0C[0x68];           /* 0x0C..0x73 */
    JfgTargetModelTexSlot *tex_slots; /* 0x74 */
    s16 *tex_frame_ptrs[2];         /* 0x78 */
} JfgTargetModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTargetModelInst, active_buf_idx) == 0x0B, "JfgTargetModelInst.active_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetModelInst, tex_slots) == 0x74, "JfgTargetModelInst.tex_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetModelInst, tex_frame_ptrs) == 0x78, "JfgTargetModelInst.tex_frame_ptrs offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* BSP region builder structs (mod_level_1_extra.c)                           */
/* -------------------------------------------------------------------------- */

/* Region header passed to createbspfromregion_step_1. */
typedef struct JfgBspRegion {
    u8 reserved_00[0x10];           /* 0x00..0x0F */
    u16 first_edge_idx;             /* 0x10 */
    u16 edge_count;                 /* 0x12 */
} JfgBspRegion;

STATIC_ASSERT(offsetof(JfgBspRegion, first_edge_idx) == 0x10, "JfgBspRegion.first_edge_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBspRegion, edge_count) == 0x12, "JfgBspRegion.edge_count offset mismatch");

/* 20-byte directed 2D edge in gMod142_createbspfromregion_bss_1. */
typedef struct JfgBspRegionEdge {
    f32 x0;                         /* 0x00 */
    f32 z0;                         /* 0x04 */
    f32 x1;                         /* 0x08 */
    f32 z1;                         /* 0x0C */
    u8 edge_flag_10;                     /* 0x10 */
    u8 edge_flag_11;                     /* 0x11 */
    u8 pad_12[2];                   /* 0x12..0x13 */
} JfgBspRegionEdge;

STATIC_ASSERT(sizeof(JfgBspRegionEdge) == 0x14, "JfgBspRegionEdge must be 20 bytes");
STATIC_ASSERT(offsetof(JfgBspRegionEdge, edge_flag_10) == 0x10, "JfgBspRegionEdge.edge_flag_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgBspRegionEdge, edge_flag_11) == 0x11, "JfgBspRegionEdge.edge_flag_11 offset mismatch");

/* -------------------------------------------------------------------------- */
/* Zero-cast ABI and display-list helpers                                     */
/* -------------------------------------------------------------------------- */

static inline void jfgHitInitObjectHit(
    OpaquePtr obj,
    s16 health,
    s8 shape,
    s8 group,
    s16 rx,
    s16 ry,
    s16 rz,
    f32 rad_x,
    f32 rad_y,
    f32 scale_x,
    f32 scale_y,
    u16 flags
) {
    hitInitObjectHit(
        (f32 *)obj,
        health,
        shape,
        group,
        rx,
        ry,
        rz,
        rad_x,
        rad_y,
        scale_x,
        scale_y,
        flags
    );
}

static inline void jfgEmitGfxCmd(BytePtr *dlist_ptr, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dlist_ptr);
    *dlist_ptr += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline s32 *jfgBlastdoorMtxPtr(s32 mtx_word) {
    return (s32 *)(intptr_t)mtx_word;
}

static inline s32 jfgObjToS32(OpaquePtr obj) {
    return (s32)(intptr_t)obj;
}

static inline JfgBlastdoorModelInst *jfgGetBlastdoorModelInst(OpaquePtr raw) {
    return (JfgBlastdoorModelInst *)raw;
}

static inline JfgTargetModelInst *jfgGetTargetModelInst(OpaquePtr raw) {
    return (JfgTargetModelInst *)raw;
}

static inline f32 jfgGetTargetSwitchAnimTarget(s32 stage_idx) {
    /* TODO: jfg_overlay_globals.h types gMod125_targetswitchinit_data_1..3 as scalar s32 instead of f32[5]. */
    const f32 *targets = (const f32 *)(const void *)&gMod125_targetswitchinit_data_1;
    return targets[stage_idx];
}

static inline JfgBspRegionEdge *jfgGetBspRegionEdges(void) {
    return (JfgBspRegionEdge *)gMod142_createbspfromregion_bss_1;
}

static inline JfgLevelObject *jfgLevelObjFromBytes(BytePtr raw) {
    return (JfgLevelObject *)(void *)raw;
}

static inline const JfgLevelHeaderSlice *jfgGetLevelHeaderSlice(void) {
    return (const JfgLevelHeaderSlice *)(const void *)levelGetLevel();
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B04_H */
