#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B08_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B08_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/* Camera override slot limits and flag masks. */
#define JFG_MAX_CAM_PLAYERS        4
#define JFG_CAM_OVERRIDE_FLAG_YAW  0x01
#define JFG_CAM_OVERRIDE_FLAG_PIT  0x02
#define JFG_CAM_OVERRIDE_FLAG_POS  0x04
#define JFG_CAM_OVERRIDE_FLAG_HOLD 0x08
#define JFG_CAM_OVERRIDE_Y_ENTER   0x4000
#define JFG_CAM_OVERRIDE_Y_EXIT    0x8000

/* Sidekick targeting, input, and rendering constants. */
#define JFG_JOY_CLAMP_LIMIT        65
#define JFG_CURSOR_MAX_OFFSET      80.0f
#define JFG_SIDEKICK_FAR_Z         -2048.0f
#define JFG_SIDEKICK_NEAR_HALF     16.0f
#define JFG_SIDEKICK_PITCH_LIMIT   0x2000
#define JFG_SIDEKICK_SHOT_TYPE     0x50
#define JFG_SIDEKICK_SHOT_SPEED    35.0f
#define JFG_SIDEKICK_SHOT_SFX      0xDA
#define JFG_SIDEKICK_LOCK_BIT      0x40U
#define JFG_SIDEKICK_COOP_BIT      0x80U
#define JFG_SIDEKICK_LOCK_MAX_PROG 0x20U
#define JFG_SIDEKICK_LOCK_TIMER    0x14
#define JFG_SIDEKICK_LOCK_HOLD     0x5A
#define JFG_SIDEKICK_PROBE_COUNT   5
#define JFG_SIDEKICK_PROBE_HEIGHT  48.0f
#define JFG_SIDEKICK_PROBE_RADIUS  10.0f
#define JFG_SIDEKICK_HIT_RADIUS    125.0f
#define JFG_SIDEKICK_HIT_FLAGS     0x11U
#define JFG_PLAYER_AIM_MODE_MASK   0x0FU
#define JFG_PLAYER_MODE_FLIGHT     0x0AU
#define JFG_PART_TYPE_TARGET       0x03
#define JFG_OBJ_FLAG_HITTABLE      0x40U
#define JFG_DKEY_SIDEKICK_FIRE     0x2000

/* Active camera instance returned by camGetPtr() and cached in controlcam. */
typedef struct JfgCamControl {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 flags_06;           /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C */
    Vec3f prev_pos;         /* 0x18 */
    f32 follow_dist;        /* 0x24 */
    f32 follow_height;      /* 0x28 */
    u8 reserved_2C[0x11];   /* 0x2C..0x3C */
    u8 zoom_step;           /* 0x3D */
    u8 pad_3E[2];           /* 0x3E..0x3F */
    f32 blend_alpha;        /* 0x40 */
    u8 tint_rgba[4];        /* 0x44..0x47 */
    u8 pad_48;              /* 0x48 */
    u8 active_flag;         /* 0x49 */
} JfgCamControl;

STATIC_ASSERT(offsetof(JfgCamControl, pos) == 0x0C, "JfgCamControl.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, prev_pos) == 0x18, "JfgCamControl.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, follow_dist) == 0x24, "JfgCamControl.follow_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, follow_height) == 0x28, "JfgCamControl.follow_height offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, zoom_step) == 0x3D, "JfgCamControl.zoom_step offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, blend_alpha) == 0x40, "JfgCamControl.blend_alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, tint_rgba) == 0x44, "JfgCamControl.tint_rgba offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControl, active_flag) == 0x49, "JfgCamControl.active_flag offset mismatch");

/* Camera override trigger zone stored in override_obj->state_ptr. */
typedef struct JfgCamOverrideZone {
    f32 enter_radius;       /* 0x00 */
    f32 enter_max_y;        /* 0x04 */
    f32 enter_min_y;        /* 0x08 */
    f32 exit_radius;        /* 0x0C */
    f32 exit_max_y;         /* 0x10 */
    f32 exit_min_y;         /* 0x14 */
    s32 flags;              /* 0x18 */
    f32 yaw_offset;         /* 0x1C */
    f32 pitch_offset;       /* 0x20 */
    Vec3f target_pos;       /* 0x24 */
} JfgCamOverrideZone;

STATIC_ASSERT(offsetof(JfgCamOverrideZone, flags) == 0x18, "JfgCamOverrideZone.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgCamOverrideZone, target_pos) == 0x24, "JfgCamOverrideZone.target_pos offset mismatch");

/* Per-player camera override tracking slot at gEngineStateVar_174 (stride 0x2C). */
typedef struct JfgCamOverrideSlot {
    OpaquePtr override_obj;         /* 0x00 */
    JfgCamOverrideZone *zone;       /* 0x04 */
    f32 yaw_offset;                 /* 0x08 */
    f32 pitch_offset;               /* 0x0C */
    f32 param_10;                   /* 0x10 */
    f32 param_14;                   /* 0x14 */
    f32 param_18;                   /* 0x18 */
    f32 param_1C;                   /* 0x1C */
    f32 param_20;                   /* 0x20 */
    f32 param_24;                   /* 0x24 */
    f32 param_28;                   /* 0x28 */
} JfgCamOverrideSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgCamOverrideSlot) == 0x2C, "JfgCamOverrideSlot must be 44 bytes");
STATIC_ASSERT(offsetof(JfgCamOverrideSlot, yaw_offset) == 0x08, "JfgCamOverrideSlot.yaw_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgCamOverrideSlot, param_28) == 0x28, "JfgCamOverrideSlot.param_28 offset mismatch");
#endif

/* Object hitbox metadata block pointed to by obj->mesh_ptr (+0x4C). */
typedef struct JfgObjHitbox {
    u8 reserved_00[0x30];   /* 0x00..0x2F */
    u8 group_id;            /* 0x30 */
} JfgObjHitbox;

STATIC_ASSERT(offsetof(JfgObjHitbox, group_id) == 0x30, "JfgObjHitbox.group_id offset mismatch");

/* Surface mask entry pointed to by type_info->surface_info (+0x50). */
typedef struct JfgObjSurfaceInfo {
    u8 reserved_00[0x10];   /* 0x00..0x0F */
    u8 surface_mask;        /* 0x10 */
} JfgObjSurfaceInfo;

STATIC_ASSERT(offsetof(JfgObjSurfaceInfo, surface_mask) == 0x10, "JfgObjSurfaceInfo.surface_mask offset mismatch");

/* Object type definition header pointed to by obj->type_info (+0x40). */
typedef struct JfgObjTypeInfo {
    u8 reserved_00[0x14];               /* 0x00..0x13 */
    u16 flags_14;                       /* 0x14 */
    u8 reserved_16[0x3A];               /* 0x16..0x4F */
    JfgObjSurfaceInfo *surface_info;    /* 0x50 */
} JfgObjTypeInfo;

STATIC_ASSERT(offsetof(JfgObjTypeInfo, flags_14) == 0x14, "JfgObjTypeInfo.flags_14 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjTypeInfo, surface_info) == 0x50, "JfgObjTypeInfo.surface_info offset mismatch");
#endif

/* Model part descriptor in model_instance->parts (+0x74). */
typedef struct JfgModelPart {
    s16 value;              /* 0x00 */
    s16 pad_02;             /* 0x02 */
    s32 flags;              /* 0x04 */
} JfgModelPart;

STATIC_ASSERT(sizeof(JfgModelPart) == 0x08, "JfgModelPart must be 8 bytes");

/* Model header pointed to by model_instance->header (+0x00). */
typedef struct JfgModelHeader {
    u8 reserved_00[0x2C];   /* 0x00..0x2B */
    u8 part_count;          /* 0x2C */
} JfgModelHeader;

STATIC_ASSERT(offsetof(JfgModelHeader, part_count) == 0x2C, "JfgModelHeader.part_count offset mismatch");

/* Model instance block pointed to by *obj->link_6C. */
typedef struct JfgModelInstance {
    JfgModelHeader *header;     /* 0x00 */
    u8 reserved_04[0x70];       /* 0x04..0x73 */
    JfgModelPart *parts;        /* 0x74 */
} JfgModelInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModelInstance, parts) == 0x74, "JfgModelInstance.parts offset mismatch");
#endif

/* Generic actor/sidekick/target object layout matching Rareware's object struct. */
typedef struct JfgActorObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 reserved_18[0x28];               /* 0x18..0x3F */
    JfgObjTypeInfo *type_info;          /* 0x40 */
    u8 reserved_44[0x04];               /* 0x44..0x47 */
    s16 obj_type;                       /* 0x48 */
    s16 model_id;                       /* 0x4A */
    JfgObjHitbox *hitbox;               /* 0x4C */
    u8 reserved_50[0x04];               /* 0x50..0x53 */
    f32 *health_ptr;                    /* 0x54 */
    u8 reserved_58[0x10];               /* 0x58..0x67 */
    OpaquePtr state_ptr;                /* 0x68 */
    JfgModelInstance **model_link;      /* 0x6C */
    u8 reserved_70[0x18];               /* 0x70..0x87 */
    s32 probe_index;                    /* 0x88 */
} JfgActorObj;

STATIC_ASSERT(offsetof(JfgActorObj, pos) == 0x0C, "JfgActorObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgActorObj, type_info) == 0x40, "JfgActorObj.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgActorObj, obj_type) == 0x48, "JfgActorObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgActorObj, hitbox) == 0x4C, "JfgActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgActorObj, health_ptr) == 0x54, "JfgActorObj.health_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgActorObj, state_ptr) == 0x68, "JfgActorObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgActorObj, model_link) == 0x6C, "JfgActorObj.model_link offset mismatch");
STATIC_ASSERT(offsetof(JfgActorObj, probe_index) == 0x88, "JfgActorObj.probe_index offset mismatch");
#endif

/* Player state block referenced by player_obj->state_ptr (+0x68). */
typedef struct JfgCamPlayerState {
    s8 player_idx;          /* 0x00 */
    s8 sub_mode;            /* 0x01 */
    u8 reserved_02[0x53E];  /* 0x02..0x53F */
    u16 state_flags_540;    /* 0x540 */
    u8 reserved_542[0x26];  /* 0x542..0x567 */
    u8 char_mode;           /* 0x568 */
    u8 reserved_569[0x0B];  /* 0x569..0x573 */
    u8 snap_cam_flag;       /* 0x574 */
} JfgCamPlayerState;

STATIC_ASSERT(offsetof(JfgCamPlayerState, state_flags_540) == 0x540, "JfgCamPlayerState.state_flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamPlayerState, char_mode) == 0x568, "JfgCamPlayerState.char_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgCamPlayerState, snap_cam_flag) == 0x574, "JfgCamPlayerState.snap_cam_flag offset mismatch");

/* Sidekick (Floyd) runtime state block referenced by sidekick->state_ptr (+0x68). */
typedef struct Wave3aCamLvlJfgSidekickState {
    Vec3f target_pos;               /* 0x00 */
    Vec3f pos;                      /* 0x0C */
    s16 rot_x;                      /* 0x18 */
    s16 rot_y;                      /* 0x1A */
    u8 reserved_1C[0x08];           /* 0x1C..0x23 */
    JfgActorObj *target_obj;        /* 0x24 */
    u8 reserved_28[0x20];           /* 0x28..0x47 */
    f32 cursor_x;                   /* 0x48 */
    f32 cursor_y;                   /* 0x4C */
    JfgActorObj *locked_target;     /* 0x50 */
    JfgActorObj *locked_part_obj;   /* 0x54 */
    JfgActorObj *locked_sub_obj;    /* 0x58 */
    u8 lock_progress;               /* 0x5C */
    s8 lock_timer;                  /* 0x5D */
    s16 lock_hold_timer;            /* 0x5E */
    u8 reserved_60[0x32];           /* 0x60..0x91 */
    s16 blink_timer;                /* 0x92 */
    u8 flags_94;                    /* 0x94 */
} Wave3aCamLvlJfgSidekickState;

STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, target_pos) == 0x00, "JfgSidekickState.target_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, pos) == 0x0C, "JfgSidekickState.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, rot_x) == 0x18, "JfgSidekickState.rot_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, target_obj) == 0x24, "JfgSidekickState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, cursor_x) == 0x48, "JfgSidekickState.cursor_x offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, locked_target) == 0x50, "JfgSidekickState.locked_target offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, lock_progress) == 0x5C, "JfgSidekickState.lock_progress offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, blink_timer) == 0x92, "JfgSidekickState.blink_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgSidekickState, flags_94) == 0x94, "JfgSidekickState.flags_94 offset mismatch");
#endif

/* Sidekick init parameter block passed in setup_raw to sidekickInit. */
typedef struct JfgSidekickInitDesc {
    u8 reserved_00[0x0C];   /* 0x00..0x0B */
    JfgActorObj *target_obj;/* 0x0C */
} JfgSidekickInitDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickInitDesc, target_obj) == 0x0C, "JfgSidekickInitDesc.target_obj offset mismatch");
#endif

/* Projectile setup descriptor passed by level_helper_12 to objSetupObject. */
typedef struct JfgSidekickShotSetup {
    s16 type_id;            /* 0x00 */
    u16 size_flags;         /* 0x02 */
    s16 pos_x;              /* 0x04 */
    s16 pos_y;              /* 0x06 */
    s16 pos_z;              /* 0x08 */
    s8 param_0A;            /* 0x0A */
    s8 param_0B;            /* 0x0B */
    s16 rot_y;              /* 0x0C */
    s16 rot_x;              /* 0x0E */
    u8 param_10;            /* 0x10 */
    u8 param_11;            /* 0x11 */
    u8 pad_12;              /* 0x12 */
    s8 param_13;            /* 0x13 */
    f32 speed;              /* 0x14 */
    JfgActorObj *owner;     /* 0x18 */
    s32 *data_1C;           /* 0x1C */
    s32 *data_20;           /* 0x20 */
} JfgSidekickShotSetup;

STATIC_ASSERT(offsetof(JfgSidekickShotSetup, pos_x) == 0x04, "JfgSidekickShotSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickShotSetup, param_0A) == 0x0A, "JfgSidekickShotSetup.param_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickShotSetup, rot_y) == 0x0C, "JfgSidekickShotSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickShotSetup, speed) == 0x14, "JfgSidekickShotSetup.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSidekickShotSetup) == 0x24, "JfgSidekickShotSetup must be 36 bytes");
#endif

/* Projectile instance header returned by objSetupObject. */
typedef struct JfgProjectileObj {
    u8 reserved_00[0x3C];   /* 0x00..0x3B */
    s32 link_3C;            /* 0x3C */
} JfgProjectileObj;

STATIC_ASSERT(offsetof(JfgProjectileObj, link_3C) == 0x3C, "JfgProjectileObj.link_3C offset mismatch");

/* Raycast result struct populated by trackNearestIntersection (44 bytes). */
typedef struct Wave3aCamLvlJfgTrackHitResult {
    s32 hit_flags;          /* 0x00 */
    Vec3f hit_pos;          /* 0x04 */
    Vec3f normal;           /* 0x10 */
    f32 param_1C;           /* 0x1C */
    f32 hit_dist;           /* 0x20 */
    s32 tri_id;             /* 0x24 */
    s32 surface_flags;      /* 0x28 */
} Wave3aCamLvlJfgTrackHitResult;

STATIC_ASSERT(offsetof(Wave3aCamLvlJfgTrackHitResult, hit_dist) == 0x20, "JfgTrackHitResult.hit_dist offset mismatch");
STATIC_ASSERT(sizeof(Wave3aCamLvlJfgTrackHitResult) == 0x2C, "JfgTrackHitResult must be 44 bytes");

/* Raycast query struct passed to hitVectorCheck. */
typedef struct JfgHitRayQuery {
    u8 reserved_00[0x0C];   /* 0x00..0x0B */
    Vec3f end;              /* 0x0C */
    Vec3f start;            /* 0x18 */
    f32 scale_24;           /* 0x24 */
    f32 scale_28;           /* 0x28 */
} JfgHitRayQuery;

STATIC_ASSERT(offsetof(JfgHitRayQuery, end) == 0x0C, "JfgHitRayQuery.end offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRayQuery, start) == 0x18, "JfgHitRayQuery.start offset mismatch");
STATIC_ASSERT(offsetof(JfgHitRayQuery, scale_24) == 0x24, "JfgHitRayQuery.scale_24 offset mismatch");
STATIC_ASSERT(sizeof(JfgHitRayQuery) == 0x2C, "JfgHitRayQuery must be 44 bytes");

/* Hit entry returned via out_hit from hitVectorCheck. */
typedef struct JfgHitVectorResult {
    JfgActorObj *hit_obj;   /* 0x00 */
    JfgActorObj *part_obj;  /* 0x04 */
    JfgActorObj *sub_obj;   /* 0x08 */
    f32 t;                  /* 0x0C */
    Vec3f hit_pos;          /* 0x10 */
} JfgHitVectorResult;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitVectorResult, hit_pos) == 0x10, "JfgHitVectorResult.hit_pos offset mismatch");
#endif

/* 36-byte Vec3f triplet updated by level_helper_10. */
typedef struct JfgAimOffsetTriplet {
    Vec3f points[3];
} JfgAimOffsetTriplet;

STATIC_ASSERT(sizeof(JfgAimOffsetTriplet) == 0x24, "JfgAimOffsetTriplet must be 36 bytes");

/* Inline ABI adapters bridging game_api.h types without casts in .c files. */
static inline void jfgSetControlCam(JfgCamControl *cam) {
    controlcam = (u32)(uintptr_t)cam;
}

static inline JfgCamOverrideSlot *jfgGetCamOverrideSlots(void) {
    OpaquePtr raw = &gEngineStateVar_174;
    return raw;
}

static inline JfgActorObj **jfgGetCamOverrideObjects(void) {
    OpaquePtr raw = &gEngineStateVar_173;
    return raw;
}

static inline Vec3f *jfgS32ToVec3f(s32 addr_word) {
    return (Vec3f *)(uintptr_t)(u32)addr_word;
}

static inline f32 jfgReadCharFloatParam(const void *table_raw, s32 idx) {
    const f32 *table = table_raw;
    return table[idx];
}

static inline JfgAimOffsetTriplet *jfgGetAimTriplet(void *slot_raw) {
    return (JfgAimOffsetTriplet *)slot_raw;
}

static inline Vec3f *jfgGetSidekickSoloMuzzleOffsets(void) {
    OpaquePtr raw = &gEngineDataVar_151;
    return raw;
}

static inline Vec3f *jfgGetSidekickCoopMuzzleOffsets(void) {
    OpaquePtr raw = &gEngineDataVar_152;
    return raw;
}

static inline Vec3f *jfgGetSidekickProbeOffsets(void) {
    OpaquePtr raw = &gEngineDataVar_153;
    return raw;
}

/*
 * pointListRPY in the binary takes 4 args (count, rpy, src, dst) to rotate
 * `count` Vec3f entries by Euler angles `rpy[0..2]`; game_api.h omits src/dst.
 */
static inline void jfgPointListRPY(s32 count, const s16 *rpy, const Vec3f *src, Vec3f *dst) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
    s32 i;

    if (count <= 0) {
        return;
    }

    sx = Sinf((u32)(s32)rpy[0]);
    cx = Cosf((s32)rpy[0]);
    sy = Sinf((u32)(s32)rpy[1]);
    cy = Cosf((s32)rpy[1]);
    sz = Sinf((u32)(s32)rpy[2]);
    cz = Cosf((s32)rpy[2]);

    for (i = 0; i < count; i++) {
        f32 x = src[i].x;
        f32 y = src[i].y;
        f32 z = src[i].z;

        f32 x1 = (x * cz) - (y * sz);
        f32 y1 = (y * cz) + (x * sz);

        f32 y2 = (y1 * cy) - (z * sy);
        f32 z2 = (z * cy) + (y1 * sy);

        dst[i].x = (x1 * cx) + (z2 * sx);
        dst[i].y = y2;
        dst[i].z = (z2 * cx) - (x1 * sx);
    }
}

static inline void jfgHitInitObjectHit(
    JfgActorObj *obj,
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

static inline s32 jfgHitVectorCheck(
    JfgHitRayQuery *query,
    s32 count,
    BytePtr *candidates,
    JfgHitVectorResult **out_hit,
    JfgActorObj *caller_obj
) {
    BytePtr hit_bytes = NULL;
    s32 hits = hitVectorCheck(
        NULL,
        (s32 *)(void *)query,
        count,
        candidates,
        &hit_bytes,
        (f32 *)(void *)caller_obj
    );
    *out_hit = (JfgHitVectorResult *)(void *)hit_bytes;
    return hits;
}

static inline JfgProjectileObj *jfgSetupShotObject(JfgSidekickShotSetup *setup) {
    OpaquePtr obj_raw = objSetupObject((s16 *)(void *)setup, 1);
    return obj_raw;
}

/* TODO: game_api.h types trackMakePolylist arg 0 as f32 instead of s32 count and appends 6 unused args. */
static inline s32 jfgTrackMakePolylist(
    s32 count,
    Vec3f *pts_start,
    Vec3f *pts_end,
    Vec3f *margin,
    s32 flags
) {
    return trackMakePolylist(
        (f32)count,
        pts_start,
        pts_end,
        &margin->x,
        flags,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );
}

static inline s32 jfgTrackGetIntersect(
    JfgActorObj *obj,
    Vec3f *start_pt,
    Vec3f *end_pt,
    f32 radius,
    u16 surface_mask,
    s32 *out_hit_word
) {
    return trackGetIntersect(
        (s32)(intptr_t)obj,
        start_pt,
        end_pt,
        radius,
        surface_mask,
        out_hit_word
    );
}

static inline void jfgZeroMemoryRange(u32 start_addr, u32 end_addr) {
    if (start_addr < end_addr) {
        u8 *dst = (u8 *)(uintptr_t)start_addr;
        memset(dst, 0, end_addr - start_addr);
    }
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B08_H */
