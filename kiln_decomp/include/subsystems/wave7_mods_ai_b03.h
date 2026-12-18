#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B03_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_enums.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_12.c and
 * src/game/modules/ai/mod_ai_12_helpers.c (batch wave7_mods_ai_b03).
 */

/* Girl magic fog and track fade constants. */
#define JFG_GIRL_FOG_TARGET_NEAR            0x3D9
#define JFG_GIRL_FOG_TARGET_FAR             0x3FC
#define JFG_GIRL_TRACK_FADE_TARGET          0x40

/* Runlink module IDs freed during mainInitRlo. */
#define JFG_RLO_MOD_AUDIO_INIT              0x19
#define JFG_RLO_MOD_PART_LIB                0x1A
#define JFG_RLO_MOD_OBJ_INIT                0x22
#define JFG_RLO_MOD_FONT_INIT               0x23
#define JFG_RLO_MOD_ARITHMETIC              0x2D

/* Display list, memory tag, and initialization constants. */
#define JFG_GFX_RDPFULLSYNC                 0xE9000000U
#define JFG_GFX_ENDDL                       0xB8000000U
#define JFG_RLO_GAMEPLAY_BYTES              0x538
#define JFG_RLO_DEFAULT_ALLOC_MODE          3
#define JFG_RLO_TAG_BUF0                    ((s32)0xFF0000FFU)
#define JFG_RLO_TAG_BUF1                    ((s32)0xFFFF00FFU)
#define JFG_RLO_TRIBAL_TABLE_ID             0x34
#define JFG_RLO_RESET_CLIENT_PRIO           3
#define JFG_RLO_RESET_LOAD_SAVE_FLAG        0x04000000
#define JFG_RLO_DEFAULT_MATH_SEED           0xD43E

/* Display-list buffer stride multipliers (bytes per entry). */
#define JFG_RLO_GFX_CMD_BYTES               8U
#define JFG_RLO_MTX_BYTES                   64U
#define JFG_RLO_REALLOC_POL_BYTES           16U
#define JFG_RLO_INIT_VTX_BYTES              10U

/* Chest camera and initialization constants. */
#define JFG_CHEST_CAM_HEIGHT_SCALE          480.0f
#define JFG_CHEST_CAM_HEIGHT_BIAS           8.0f
#define JFG_CHEST_CAM_YAW_FLIP              0x8000
#define JFG_CHEST_CAM_YAW_STEP_MAX          0x200
#define JFG_CHEST_CHAR_FORWARD_SCALE        (-210.0f)
#define JFG_CHEST_DEFAULT_RADIUS            8.0f
#define JFG_CHEST_DEFAULT_MAX_Y             4.0f
#define JFG_CHEST_STATE_CLOSED              0
#define JFG_CHEST_STATE_COLLECTED           5
#define JFG_CHEST_HIT_RADIUS_XZ             4.0f
#define JFG_CHEST_HIT_RADIUS_Y_MIN          (-1.0f)
#define JFG_CHEST_HIT_RADIUS_Y_MAX          1.0f
#define JFG_CHEST_HIT_GROUP                 8
#define JFG_CHEST_HIT_FLAGS                 1U
#define JFG_CHEST_POPUP_SIZE_HI             0x10

/* Main/small cluster projectile constants. */
#define JFG_CLUSTER_DESTRUCT_TIMER          2
#define JFG_CLUSTER_INIT_RAY_DIST           16.0f
#define JFG_CLUSTER_INIT_RAY_RADIUS         8.0f
#define JFG_CLUSTER_POLYLIST_EXCLUDE        ((s32)0xCE002000U)
#define JFG_CLUSTER_WATER_POLY_FLAG         0x2000
#define JFG_CLUSTER_WATER_DRAG              0.875f
#define JFG_CLUSTER_DEEP_WATER_DEPTH        16.0f
#define JFG_CLUSTER_FLAG_IN_WATER           1
#define JFG_CLUSTER_TRIG_ENTER_WATER        1
#define JFG_CLUSTER_TRIG_DEEP_WATER         2
#define JFG_CLUSTER_PART_TRIGGER_SLOT       2

#define JFG_CLUSTER_RIPPLE_TYPE_ID          0xC0
#define JFG_CLUSTER_RIPPLE_PARAM_0A         0x100
#define JFG_CLUSTER_RIPPLE_SCALE            7.5f

#define JFG_CLUSTER_MAIN_HEALTH             0x1800
#define JFG_CLUSTER_SMALL_HEALTH            0x800
#define JFG_CLUSTER_HIT_MASK                0x11U
#define JFG_CLUSTER_HIT_TYPE                1
#define JFG_CLUSTER_HIT_GROUP               4
#define JFG_CLUSTER_HIT_RADIUS_XZ           8.0f
#define JFG_CLUSTER_HIT_RADIUS_Y_MIN        (-1.0f)
#define JFG_CLUSTER_HIT_RADIUS_Y_MAX        1.0f

#define JFG_CLUSTER_DETONATE_NONE           0
#define JFG_CLUSTER_DETONATE_TIMER          1
#define JFG_CLUSTER_DETONATE_HIT            2

#define JFG_CLUSTER_EXP_UNDERWATER          6
#define JFG_CLUSTER_EXP_AIR                 7
#define JFG_CLUSTER_EXP_RADIUS              0x0E
#define JFG_CLUSTER_PLAYER_OBJ_TYPE         1
#define JFG_CLUSTER_SFX_SPLASH              0x0DU
#define JFG_CLUSTER_SFX_DETONATE            0x96U
#define JFG_CLUSTER_SFX_FLAGS               4U

#define JFG_CLUSTER_SUB_COUNT               3
#define JFG_CLUSTER_SUB_TYPE_ID             0x136
#define JFG_CLUSTER_SUB_TIMER               0x12C
#define JFG_CLUSTER_SUB_YAW_STEP            0x5555
#define JFG_CLUSTER_SUB_UP_PITCH_MIN        0x3400
#define JFG_CLUSTER_SUB_UP_PITCH_MAX        0x3800
#define JFG_CLUSTER_SUB_UP_SPEED_MIN        0x41
#define JFG_CLUSTER_SUB_UP_SPEED_MAX        0x4B
#define JFG_CLUSTER_SUB_CEIL_PITCH_MIN      (-0x3800)
#define JFG_CLUSTER_SUB_CEIL_PITCH_MAX      (-0x3400)
#define JFG_CLUSTER_SUB_CEIL_SPEED_MIN      0x14
#define JFG_CLUSTER_SUB_CEIL_SPEED_MAX      0x1E
#define JFG_CLUSTER_SUB_WALL_ANGLE_SPREAD   0x2000
#define JFG_CLUSTER_SUB_WALL_SPEED_MIN      0x1E
#define JFG_CLUSTER_SUB_WALL_SPEED_MAX      0x32

/* Character IDs handled by chestinit_step_1. */
typedef enum JfgChestCharId {
    JFG_CHEST_CHAR_JUNO = 0,
    JFG_CHEST_CHAR_VELA = 1,
    JFG_CHEST_CHAR_LUPUS = 2,
    JFG_CHEST_CHAR_4 = 4,
    JFG_CHEST_CHAR_5 = 5,
    JFG_CHEST_CHAR_6 = 6
} JfgChestCharId;

/* 12-byte per-character chest interaction offset table entry (0x810DA9FC..0x810DAA38). */
typedef struct JfgChestCharOffset {
    f32 forward_dist;           /* 0x00 */
    f32 interact_radius;        /* 0x04 */
    f32 interact_max_y;         /* 0x08 */
} JfgChestCharOffset;

STATIC_ASSERT(sizeof(JfgChestCharOffset) == 0x0C, "JfgChestCharOffset must be 12 bytes");

/* Chest runtime state block pointed to by obj->state (+0x68). */
typedef struct JfgChestState {
    s32 flags_00;               /* 0x00 */
    u8 state;                   /* 0x04 */
    u8 item_type;               /* 0x05 */
    s16 cam_yaw_offset;         /* 0x06 */
    f32 cam_dist;               /* 0x08 */
    f32 cam_height;             /* 0x0C */
    Vec3f interact_offset;      /* 0x10..0x1B */
    f32 interact_radius;        /* 0x1C */
    f32 interact_max_y;         /* 0x20 */
} JfgChestState;

STATIC_ASSERT(offsetof(JfgChestState, state) == 0x04, "JfgChestState.state offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, item_type) == 0x05, "JfgChestState.item_type offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, cam_yaw_offset) == 0x06, "JfgChestState.cam_yaw_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, cam_dist) == 0x08, "JfgChestState.cam_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, cam_height) == 0x0C, "JfgChestState.cam_height offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, interact_offset) == 0x10, "JfgChestState.interact_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, interact_radius) == 0x1C, "JfgChestState.interact_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgChestState, interact_max_y) == 0x20, "JfgChestState.interact_max_y offset mismatch");

/* Object type definition slice read by chestInit (obj->type_info +0x40). */
typedef struct JfgChestTypeInfo {
    f32 base_scale;             /* 0x00 */
} JfgChestTypeInfo;

/* Chest object header slice. */
typedef struct JfgChestObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x28];       /* 0x18..0x3F */
    JfgChestTypeInfo *type_info;/* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    JfgChestState *state;       /* 0x68 */
} JfgChestObj;

STATIC_ASSERT(offsetof(JfgChestObj, scale) == 0x08, "JfgChestObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObj, pos) == 0x0C, "JfgChestObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgChestObj, type_info) == 0x40, "JfgChestObj.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgChestObj, state) == 0x68, "JfgChestObj.state offset mismatch");
#endif

/* Level placement definition passed to chestInit. */
typedef struct JfgChestDef {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 item_type;               /* 0x0A */
    u8 scale_param;             /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 cam_height;             /* 0x0E */
    u16 cam_dist;               /* 0x10 */
    s16 cam_yaw_offset;         /* 0x12 */
} JfgChestDef;

STATIC_ASSERT(offsetof(JfgChestDef, item_type) == 0x0A, "JfgChestDef.item_type offset mismatch");
STATIC_ASSERT(offsetof(JfgChestDef, scale_param) == 0x0B, "JfgChestDef.scale_param offset mismatch");
STATIC_ASSERT(offsetof(JfgChestDef, rot_x) == 0x0C, "JfgChestDef.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgChestDef, cam_height) == 0x0E, "JfgChestDef.cam_height offset mismatch");
STATIC_ASSERT(offsetof(JfgChestDef, cam_dist) == 0x10, "JfgChestDef.cam_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgChestDef, cam_yaw_offset) == 0x12, "JfgChestDef.cam_yaw_offset offset mismatch");

/* Camera view struct passed to chestcameraUpdate and returned by camGetPtr. */
typedef struct JfgChestCamView {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale_08;               /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgChestCamView;

STATIC_ASSERT(offsetof(JfgChestCamView, pos) == 0x0C, "JfgChestCamView.pos offset mismatch");

/* 16-byte setup descriptor passed to objSetupObject by chestinit_step_5. */
typedef struct JfgChestPopupSetup {
    s16 type_id;                /* 0x00 */
    s8 size_flags_hi;           /* 0x02 */
    s8 size_flags_lo;           /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 param_0A;                /* 0x0A */
    s8 param_0B;                /* 0x0B */
    f32 scale;                  /* 0x0C */
} JfgChestPopupSetup;

STATIC_ASSERT(sizeof(JfgChestPopupSetup) == 0x10, "JfgChestPopupSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgChestPopupSetup, param_0A) == 0x0A, "JfgChestPopupSetup.param_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgChestPopupSetup, scale) == 0x0C, "JfgChestPopupSetup.scale offset mismatch");

/* Spawned chest item popup / ripple object header slice. */
typedef struct JfgChestPopupObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    s32 timer_3C;               /* 0x3C */
    u8 reserved_40[0x48];       /* 0x40..0x87 */
    s32 active_flag;            /* 0x88 */
} JfgChestPopupObj;

STATIC_ASSERT(offsetof(JfgChestPopupObj, timer_3C) == 0x3C, "JfgChestPopupObj.timer_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgChestPopupObj, active_flag) == 0x88, "JfgChestPopupObj.active_flag offset mismatch");

/* Hitbox slice attached to cluster object (+0x4C). */
typedef struct JfgClusterHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
} JfgClusterHitbox;

STATIC_ASSERT(offsetof(JfgClusterHitbox, health_06) == 0x06, "JfgClusterHitbox.health_06 offset mismatch");

/* Cluster projectile owner object slice. */
typedef struct JfgClusterOwner {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    s16 obj_type;               /* 0x48 */
} JfgClusterOwner;

STATIC_ASSERT(offsetof(JfgClusterOwner, obj_type) == 0x48, "JfgClusterOwner.obj_type offset mismatch");

/* Inline cluster projectile state block at obj+0x88. */
typedef struct JfgClusterState {
    s16 flags;                  /* 0x00 */
    s16 timer;                  /* 0x02 */
    JfgClusterOwner *owner;     /* 0x04 */
} JfgClusterState;

STATIC_ASSERT(offsetof(JfgClusterState, timer) == 0x02, "JfgClusterState.timer offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgClusterState, owner) == 0x04, "JfgClusterState.owner offset mismatch");
#endif

/* Main and small cluster projectile object layout. */
typedef struct JfgClusterObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x24];       /* 0x28..0x4B */
    JfgClusterHitbox *hitbox;   /* 0x4C */
    u8 reserved_50[0x34];       /* 0x50..0x83 */
    s32 trigger_mask;           /* 0x84 */
    JfgClusterState cluster;    /* 0x88 */
} JfgClusterObj;

STATIC_ASSERT(offsetof(JfgClusterObj, pos) == 0x0C, "JfgClusterObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgClusterObj, vel) == 0x1C, "JfgClusterObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgClusterObj, hitbox) == 0x4C, "JfgClusterObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgClusterObj, trigger_mask) == 0x84, "JfgClusterObj.trigger_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgClusterObj, cluster) == 0x88, "JfgClusterObj.cluster offset mismatch");
#endif

/* Cluster projectile spawn definition passed to mainclusterInit. */
typedef struct JfgClusterDef {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 timer;                  /* 0x0A */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    f32 speed;                  /* 0x10 */
    JfgClusterOwner *owner;     /* 0x14 */
} JfgClusterDef;

STATIC_ASSERT(offsetof(JfgClusterDef, timer) == 0x0A, "JfgClusterDef.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgClusterDef, speed) == 0x10, "JfgClusterDef.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgClusterDef, owner) == 0x14, "JfgClusterDef.owner offset mismatch");
#endif

/* 16-byte water ripple setup descriptor spawned when a cluster hits water. */
typedef struct JfgClusterWaterRippleSetup {
    s16 type_id;                /* 0x00 */
    s16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0A;               /* 0x0A */
    f32 scale;                  /* 0x0C */
} JfgClusterWaterRippleSetup;

STATIC_ASSERT(sizeof(JfgClusterWaterRippleSetup) == 0x10, "JfgClusterWaterRippleSetup must be 16 bytes");

/* 24-byte small cluster spawn descriptor passed to objSetupObject / smallclusterInit. */
typedef struct JfgSmallClusterSetup {
    s16 type_id;                /* 0x00 */
    s16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 timer;                  /* 0x0A */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    f32 speed;                  /* 0x10 */
    JfgClusterOwner *owner;     /* 0x14 */
} JfgSmallClusterSetup;

STATIC_ASSERT(offsetof(JfgSmallClusterSetup, timer) == 0x0A, "JfgSmallClusterSetup.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSmallClusterSetup, speed) == 0x10, "JfgSmallClusterSetup.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmallClusterSetup, owner) == 0x14, "JfgSmallClusterSetup.owner offset mismatch");
#endif

/* 40-byte track intersection output struct populated by trackGetIntersect. */
typedef struct JfgClusterIntersectHit {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    u8 reserved_10[0x18];       /* 0x10..0x27 */
} JfgClusterIntersectHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgClusterIntersectHit) == 0x28, "JfgClusterIntersectHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgClusterIntersectHit, normal) == 0x04, "JfgClusterIntersectHit.normal offset mismatch");
#endif

/* Clean zero-cast ABI adapters for game_api.h and jfg_overlay_globals.h. */
static inline f32 jfgB03ReadFogLevel(void) {
    union {
        s32 i;
        f32 f;
    } u;
    u.i = gMod029_girlmagicfog_data_3;
    return u.f;
}

static inline void jfgB03WriteFogLevel(f32 level) {
    union {
        s32 i;
        f32 f;
    } u;
    u.f = level;
    gMod029_girlmagicfog_data_3 = u.i;
}

static inline s32 jfgB03F32ToBits(f32 val) {
    union {
        f32 f;
        s32 i;
    } u;
    u.f = val;
    return u.i;
}

static inline OpaquePtr jfgB03S32ToOpaque(s32 addr) {
    return (OpaquePtr)(uintptr_t)(u32)addr;
}

static inline OpaquePtr jfgB03U32ToOpaque(u32 addr) {
    return (OpaquePtr)(uintptr_t)addr;
}

static inline u32 jfgB03OpaqueToU32(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgB03OpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void jfgB03AmInit(s32 *sc_ptr) {
    amInit((s32)(intptr_t)sc_ptr);
}

static inline void jfgB03OsSetTime(s32 hi, s32 lo, u32 *gfx_ptr) {
    osSetTime(hi, lo, (BytePtr *)(OpaquePtr)gfx_ptr);
}

static inline void jfgB03EmitDisplayListEnd(void) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)gfx;
    gfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = JFG_GFX_RDPFULLSYNC;
    cmd->word1 = 0U;

    cmd = (JfgGfxCommand *)(uintptr_t)gfx;
    gfx += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = JFG_GFX_ENDDL;
    cmd->word1 = 0U;
}

static inline void jfgB03InitObjectHit(
    OpaquePtr obj_raw,
    s16 health,
    s8 hit_type,
    s8 hit_group,
    s16 p4,
    s16 p5,
    s16 p6,
    f32 radius_x,
    f32 radius_z,
    f32 radius_y_min,
    f32 radius_y_max,
    u16 hit_flags
) {
    f32 *obj_words = obj_raw;
    hitInitObjectHit(
        obj_words,
        health,
        hit_type,
        hit_group,
        p4,
        p5,
        p6,
        radius_x,
        radius_z,
        radius_y_min,
        radius_y_max,
        hit_flags
    );
}

static inline void jfgB03PlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(sfx_id, jfgB03F32ToBits(pos.x), pos.y, jfgB03F32ToBits(pos.z), flags, handle_out);
}

static inline s32 jfgB03ClusterGetIntersect(
    OpaquePtr obj_raw,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 radius,
    u16 flags,
    JfgClusterIntersectHit *hit_out
) {
    return trackGetIntersect((s32)(intptr_t)obj_raw, start_pos, end_pos, radius, flags, hit_out);
}

static inline void jfgB03ExplosionStart(s16 type_id, Vec3f pos, s32 radius_param, OpaquePtr owner_raw) {
    explosionStart(
        type_id,
        (s16)(s32)pos.x,
        (s16)(s32)pos.y,
        (s16)(s32)pos.z,
        radius_param,
        (s32)(intptr_t)owner_raw
    );
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B03_H */
