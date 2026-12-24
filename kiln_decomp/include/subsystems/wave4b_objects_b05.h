#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B05_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B05_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/objects/object_spawn_helpers.c (batch wave4b_objects_b05).
 */

/* Object type identifiers referenced in tick and movement bounds handling. */
#define JFG_OBJ_TYPE_PLAYER              1
#define JFG_OBJ_TYPE_DEFER_9             9
#define JFG_OBJ_TYPE_SKIP_30             30
#define JFG_OBJ_TYPE_DEFER_37            37
#define JFG_OBJ_TYPE_DOOR_SWITCH         67
#define JFG_OBJ_TYPE_CUT_CAM_100         100
#define JFG_OBJ_TYPE_CUT_CAM_DEFER_128   128
#define JFG_OBJ_TYPE_CUT_CAM_129         129

/* Out-of-bounds auto-free object types in objMoveXYZ. */
#define JFG_OBJ_TYPE_OOB_FREE_18         0x18
#define JFG_OBJ_TYPE_OOB_FREE_3D         0x3D
#define JFG_OBJ_TYPE_OOB_FREE_59         0x59
#define JFG_OBJ_TYPE_OOB_FREE_86         0x86
#define JFG_OBJ_TYPE_OOB_FREE_97         0x97
#define JFG_OBJ_TYPE_OOB_FREE_99         0x99
#define JFG_OBJ_TYPE_OOB_FREE_9B         0x9B
#define JFG_OBJ_TYPE_OOB_FREE_A6         0xA6
#define JFG_OBJ_TYPE_OOB_FREE_A7         0xA7
#define JFG_OBJ_TYPE_OOB_FREE_AB         0xAB
#define JFG_OBJ_TYPE_OOB_FREE_AD         0xAD

/* Object tick and texture animation constants. */
#define JFG_OBJ_HIT_FLAG_SKIP_TICK       0x08U
#define JFG_OBJ_SCROLL_TEX_NONE          0xFFU
#define JFG_OBJ_RUNLINK_TICK_MOD_ID      0x1C
#define JFG_OBJ_MULTI_GAME_RACE          4U
#define JFG_OBJ_MULTI_GAME_MODE_6        6U
#define JFG_OBJ_RING_BUF_MASK            0x0FU

#define JFG_OBJ_TEX_ANIM_ACTIVE          0x00010000
#define JFG_OBJ_TEX_ANIM_BLINK           0x00020000
#define JFG_OBJ_TEX_FRAME_STEP           0x0100
#define JFG_OBJ_BLINK_TRIGGERED          1U
#define JFG_OBJ_BLINK_COOLDOWN           2U

#define JFG_OBJ_TRACK_BOUNDS_MARGIN      1000.0f

/* Texture header slice accessed by objObjectsTick and objAnimTextures. */
typedef struct JfgObjTexHeader {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    u16 anim_limit;             /* 0x12 */
    u16 reserved_14;            /* 0x14..0x15 */
    s16 frame_stride;           /* 0x16 */
    u8 loop_flag;               /* 0x18 */
    u8 reserved_19[0x07];       /* 0x19..0x1F */
} JfgObjTexHeader;

STATIC_ASSERT(sizeof(JfgObjTexHeader) == 0x20, "JfgObjTexHeader must be 32 bytes");
STATIC_ASSERT(offsetof(JfgObjTexHeader, anim_limit) == 0x12, "JfgObjTexHeader.anim_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTexHeader, frame_stride) == 0x16, "JfgObjTexHeader.frame_stride offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTexHeader, loop_flag) == 0x18, "JfgObjTexHeader.loop_flag offset mismatch");

/* Entry in JfgObjModelData.tex_entries (8 bytes on 32-bit N64). */
typedef struct JfgObjModelTexEntry {
    JfgObjTexHeader *tex;       /* 0x00 */
    s32 reserved_04;            /* 0x04 */
} JfgObjModelTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgObjModelTexEntry) == 0x08, "JfgObjModelTexEntry must be 8 bytes");
#endif

/* Model definition header referenced by objAnimTextures. */
typedef struct JfgObjModelData {
    u8 reserved_00[0x18];               /* 0x00..0x17 */
    JfgObjModelTexEntry *tex_entries;   /* 0x18 */
    u8 reserved_1C[0x10];               /* 0x1C..0x2B */
    u8 tex_anim_count;                  /* 0x2C */
} JfgObjModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjModelData, tex_entries) == 0x18, "JfgObjModelData.tex_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelData, tex_anim_count) == 0x2C, "JfgObjModelData.tex_anim_count offset mismatch");
#endif

/* Per-instance animated texture slot (8 bytes). */
typedef struct JfgObjTexSlotAnim {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    s32 flags_and_tex_idx;      /* 0x04 */
} JfgObjTexSlotAnim;

STATIC_ASSERT(sizeof(JfgObjTexSlotAnim) == 0x08, "JfgObjTexSlotAnim must be 8 bytes");
STATIC_ASSERT(offsetof(JfgObjTexSlotAnim, frame_b) == 0x02, "JfgObjTexSlotAnim.frame_b offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTexSlotAnim, flags_and_tex_idx) == 0x04, "JfgObjTexSlotAnim.flags_and_tex_idx offset mismatch");

/* Model instance header accessed by objAnimTextures and objResetAnimModels. */
typedef struct JfgObjModelInst {
    JfgObjModelData *model_data;/* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 anim_reset_flag;         /* 0x0A */
    s8 active_buf_idx;          /* 0x0B */
    u8 reserved_0C[0x68];       /* 0x0C..0x73 */
    JfgObjTexSlotAnim *tex_slots; /* 0x74 */
    s16 *tex_frame_ptrs[2];     /* 0x78 */
} JfgObjModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjModelInst, anim_reset_flag) == 0x0A, "JfgObjModelInst.anim_reset_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelInst, active_buf_idx) == 0x0B, "JfgObjModelInst.active_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelInst, tex_slots) == 0x74, "JfgObjModelInst.tex_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgObjModelInst, tex_frame_ptrs) == 0x78, "JfgObjModelInst.tex_frame_ptrs offset mismatch");
#endif

/* Object definition header referenced at obj->def_header (+0x40). */
typedef struct JfgObjDefHeader {
    u8 reserved_00[0x1E];       /* 0x00..0x1D */
    s8 is_flat_sprite;          /* 0x1E */
    s8 model_count;             /* 0x1F */
    u8 reserved_20[0x82];       /* 0x20..0xA1 */
    u8 scroll_tex_idx;          /* 0xA2 */
} JfgObjDefHeader;

STATIC_ASSERT(offsetof(JfgObjDefHeader, is_flat_sprite) == 0x1E, "JfgObjDefHeader.is_flat_sprite offset mismatch");
STATIC_ASSERT(offsetof(JfgObjDefHeader, model_count) == 0x1F, "JfgObjDefHeader.model_count offset mismatch");
STATIC_ASSERT(offsetof(JfgObjDefHeader, scroll_tex_idx) == 0xA2, "JfgObjDefHeader.scroll_tex_idx offset mismatch");

/* Object hit-state block referenced at obj->hit_state (+0x4C). */
typedef struct Wave4bObjectsJfgObjHitState {
    u8 reserved_00[0x09];       /* 0x00..0x08 */
    u8 flags_09;                /* 0x09 */
} Wave4bObjectsJfgObjHitState;

STATIC_ASSERT(offsetof(Wave4bObjectsJfgObjHitState, flags_09) == 0x09, "JfgObjHitState.flags_09 offset mismatch");

/* Object animated-texture controller referenced at obj->anim_tex_ctrl (+0x50). */
typedef struct JfgObjAnimTexCtrl {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    JfgObjTexHeader *texture;   /* 0x04 */
    u16 frame_accum;            /* 0x08 */
    u16 anim_speed;             /* 0x0A */
} JfgObjAnimTexCtrl;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgObjAnimTexCtrl, texture) == 0x04, "JfgObjAnimTexCtrl.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgObjAnimTexCtrl, frame_accum) == 0x08, "JfgObjAnimTexCtrl.frame_accum offset mismatch");
STATIC_ASSERT(offsetof(JfgObjAnimTexCtrl, anim_speed) == 0x0A, "JfgObjAnimTexCtrl.anim_speed offset mismatch");
#endif

/* Per-object sprite animation entry (20 bytes) in obj->sprite_anims (+0x64). */
typedef struct JfgObjSpriteAnimEntry {
    BytePtr sprite_data;        /* 0x00 */
    u8 reserved_04;             /* 0x04 */
    u8 anim_flags;              /* 0x05 */
    u8 reserved_06[0x06];       /* 0x06..0x0B */
    s32 frame_state;            /* 0x0C */
    f32 timer;                  /* 0x10 */
} JfgObjSpriteAnimEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgObjSpriteAnimEntry) == 0x14, "JfgObjSpriteAnimEntry must be 20 bytes");
STATIC_ASSERT(offsetof(JfgObjSpriteAnimEntry, anim_flags) == 0x05, "JfgObjSpriteAnimEntry.anim_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSpriteAnimEntry, frame_state) == 0x0C, "JfgObjSpriteAnimEntry.frame_state offset mismatch");
STATIC_ASSERT(offsetof(JfgObjSpriteAnimEntry, timer) == 0x10, "JfgObjSpriteAnimEntry.timer offset mismatch");
#endif

/* Player controller state slice updated by objObjectsTick via obj->state (+0x68). */
typedef struct JfgObjPlayerState {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    Vec3f pos_copy;             /* 0x3C..0x47 */
    u8 reserved_48[0xDA];       /* 0x48..0x121 */
    s16 rot_copy_x;             /* 0x122 */
    s16 rot_copy_y;             /* 0x124 */
    s16 rot_copy_z;             /* 0x126 */
} JfgObjPlayerState;

STATIC_ASSERT(offsetof(JfgObjPlayerState, pos_copy) == 0x3C, "JfgObjPlayerState.pos_copy offset mismatch");
STATIC_ASSERT(offsetof(JfgObjPlayerState, rot_copy_x) == 0x122, "JfgObjPlayerState.rot_copy_x offset mismatch");
STATIC_ASSERT(offsetof(JfgObjPlayerState, rot_copy_y) == 0x124, "JfgObjPlayerState.rot_copy_y offset mismatch");
STATIC_ASSERT(offsetof(JfgObjPlayerState, rot_copy_z) == 0x126, "JfgObjPlayerState.rot_copy_z offset mismatch");

/* Object instance layout accessed across objects/object_spawn_helpers.c. */
typedef struct JfgTickObject {
    s16 rot_x;                              /* 0x00 */
    s16 rot_y;                              /* 0x02 */
    s16 rot_z;                              /* 0x04 */
    s16 flags_06;                           /* 0x06 */
    f32 scale;                              /* 0x08 */
    Vec3f pos;                              /* 0x0C..0x17 */
    u8 reserved_18[0x16];                   /* 0x18..0x2D */
    s16 block_id;                           /* 0x2E */
    u8 reserved_30[0x10];                   /* 0x30..0x3F */
    JfgObjDefHeader *def_header;            /* 0x40 */
    u8 reserved_44[0x04];                   /* 0x44..0x47 */
    s16 obj_type;                           /* 0x48 */
    s16 model_id;                           /* 0x4A */
    Wave4bObjectsJfgObjHitState *hit_state;              /* 0x4C */
    JfgObjAnimTexCtrl *anim_tex_ctrl;       /* 0x50 */
    u8 reserved_54[0x04];                   /* 0x54..0x57 */
    OpaquePtr wake_ripple;                  /* 0x58 */
    u8 reserved_5C[0x08];                   /* 0x5C..0x63 */
    JfgObjSpriteAnimEntry *sprite_anims;    /* 0x64 */
    JfgObjPlayerState *state;               /* 0x68 */
    JfgObjModelInst **models;               /* 0x6C */
    u8 reserved_70[0x20];                   /* 0x70..0x8F */
    u8 sprite_anim_count;                   /* 0x90 */
    u8 reserved_91[0x0E];                   /* 0x91..0x9E */
    u8 blink_state;                         /* 0x9F */
} JfgTickObject;

STATIC_ASSERT(offsetof(JfgTickObject, pos) == 0x0C, "JfgTickObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, block_id) == 0x2E, "JfgTickObject.block_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTickObject, def_header) == 0x40, "JfgTickObject.def_header offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, obj_type) == 0x48, "JfgTickObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, hit_state) == 0x4C, "JfgTickObject.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, anim_tex_ctrl) == 0x50, "JfgTickObject.anim_tex_ctrl offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, wake_ripple) == 0x58, "JfgTickObject.wake_ripple offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, sprite_anims) == 0x64, "JfgTickObject.sprite_anims offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, state) == 0x68, "JfgTickObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, models) == 0x6C, "JfgTickObject.models offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, sprite_anim_count) == 0x90, "JfgTickObject.sprite_anim_count offset mismatch");
STATIC_ASSERT(offsetof(JfgTickObject, blink_state) == 0x9F, "JfgTickObject.blink_state offset mismatch");
#endif

/* Track header world-bounds slice returned by trackGetTrack(). */
typedef struct JfgObjTrackHeader {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    s16 min_x;                  /* 0x20 */
    s16 max_x;                  /* 0x22 */
    s16 min_y;                  /* 0x24 */
    s16 max_y;                  /* 0x26 */
    s16 min_z;                  /* 0x28 */
    s16 max_z;                  /* 0x2A */
} JfgObjTrackHeader;

STATIC_ASSERT(offsetof(JfgObjTrackHeader, min_x) == 0x20, "JfgObjTrackHeader.min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTrackHeader, max_x) == 0x22, "JfgObjTrackHeader.max_x offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTrackHeader, min_y) == 0x24, "JfgObjTrackHeader.min_y offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTrackHeader, max_y) == 0x26, "JfgObjTrackHeader.max_y offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTrackHeader, min_z) == 0x28, "JfgObjTrackHeader.min_z offset mismatch");
STATIC_ASSERT(offsetof(JfgObjTrackHeader, max_z) == 0x2A, "JfgObjTrackHeader.max_z offset mismatch");

/* 12-byte 16-bit track block bounding box returned by trackBlockDim(). */
typedef struct JfgObjBlockBounds16 {
    s16 min_x;                  /* 0x00 */
    s16 min_y;                  /* 0x02 */
    s16 min_z;                  /* 0x04 */
    s16 max_x;                  /* 0x06 */
    s16 max_y;                  /* 0x08 */
    s16 max_z;                  /* 0x0A */
} JfgObjBlockBounds16;

STATIC_ASSERT(sizeof(JfgObjBlockBounds16) == 0x0C, "JfgObjBlockBounds16 must be 12 bytes");

/* Zero-cast ABI adapters for mistyped game_api.h signatures and ring buffers. */
static inline s32 jfgObjOpaqueToS32(OpaquePtr raw) {
    return (s32)(intptr_t)raw;
}

static inline JfgTickObject *jfgObjFromBytePtr(BytePtr ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline OpaquePtr *jfgObjGetHitModels(s32 *count_out) {
    return (OpaquePtr *)(uintptr_t)(u32)hitGetHitModels(count_out);
}

static inline void jfgObjTickObject(OpaquePtr obj, s32 delta_frames) {
    objects_helper_23(obj, (s32 *)(intptr_t)delta_frames);
}

static inline void jfgObjControlPlayer(OpaquePtr player_obj, s32 delta_frames) {
    controlPlayer(player_obj, (OpaquePtr)(intptr_t)delta_frames);
}

static inline void jfgObjRestartPlayer(OpaquePtr player_obj, JfgObjPlayerState *player_state) {
    OpaquePtr raw_state = player_state;
    BytePtr state_bytes = raw_state;
    controlRestartPlayer(player_obj, state_bytes);
}

static inline void jfgObjPlayAudioMap(BytePtr *players, s32 player_count, s32 delta_frames) {
    amPlayAudioMap((s32)(intptr_t)players, player_count, delta_frames);
}

static inline void jfgObjTrapMultiGame6(u8 num_players, s32 delta_frames) {
    /* TODO: overlay call passes (num_players, delta_frames); game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(uintptr_t)num_players, (s32 *)(intptr_t)delta_frames, 0.0f);
}

static inline void jfgObjTrapRaceTick(s32 delta_frames) {
    /* TODO: overlay call passes (delta_frames); game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(intptr_t)delta_frames, NULL, 0.0f);
}

static inline void jfgObjTrapCutCamObj(OpaquePtr obj, s32 delta_frames) {
    /* TODO: overlay call passes (obj, delta_frames); game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
    TrapDanglingJump(obj, (s32 *)(intptr_t)delta_frames, 0.0f);
}

static inline JfgObjTrackHeader *jfgObjGetTrackHeader(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline const JfgObjBlockBounds16 *jfgObjGetBlockBounds(s16 block_id) {
    return (const JfgObjBlockBounds16 *)(uintptr_t)(u32)trackBlockDim((s32)block_id);
}

static inline s32 *jfgObjGetRingBuf105(void) {
    return &gEngineStateVar_105;
}

static inline s32 *jfgObjGetRingBuf106(void) {
    return &gEngineStateVar_106;
}

static inline s32 *jfgObjGetRingBuf107(void) {
    return &gEngineStateVar_107;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B05_H */
