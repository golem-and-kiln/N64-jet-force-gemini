#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B10_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B10_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed fog, water-effect texture, view-normal, and hit-model shadow projection
 * structures, constants, and zero-cast ABI adapters for:
 *   - src/game/player/player_movement.c
 *   - src/game/player/player_movement_ext.c
 */

/* Fog controller constants (rooted at gEngineStateVar_129). */
#define JFG_FOG_MAX_CAMERAS        4
#define JFG_FOG_DIST_MIN_DEFAULT   0x03FA
#define JFG_FOG_DIST_MAX_DEFAULT   0x03FF
#define JFG_FOG_DIST_MAX_LIMIT     0x0400
#define JFG_FOG_NEAR_MARGIN        5
#define JFG_FOG_WAVE_SPEED_MASK    0x7FU
#define JFG_FOG_WAVE_DIR_BIT       0x80U
#define JFG_FOG_PAL_FPS            50.0f
#define JFG_FOG_NTSC_FPS           60.0f
#define JFG_FOG_POS_NUMERATOR      0x1F400
#define JFG_FOG_RUNLINK_MOD_27     0x27
#define JFG_FOG_RUNLINK_MOD_17     0x17
#define JFG_FOG_RUNLINK_MOD_1D     0x1D

/* View-normal and water/texture display-list constants. */
#define JFG_VIEW_NORMAL_INIT_Z     (-65536.0f)
#define JFG_TEX_MODE_PREBUILT_DL   2
#define JFG_TEX_FRAME_STEP_ONE     0x100
#define JFG_TEX_LOADBLOCK_MAX      0x7FF
#define JFG_TEX_WATER_FLAG_MASK    0x70
#define JFG_TEX_WATER_FLAG_ALT     0x10

#define JFG_GFX_CMD_DL             0x06000000U
#define JFG_GFX_CMD_MOVEWORD_FOG   0xBC000008U
#define JFG_GFX_CMD_RDPLOADSYNC    0xE6000000U
#define JFG_GFX_CMD_RDPPIPESYNC    0xE7000000U
#define JFG_GFX_CMD_SETTILESIZE    0xF2000000U
#define JFG_GFX_CMD_LOADBLOCK      0xF3000000U
#define JFG_GFX_CMD_SETTILE_CI4_A  0xF5100000U
#define JFG_GFX_CMD_SETTILE_IA8_B  0xF5680000U
#define JFG_GFX_CMD_SETTILE_LOAD_A 0xF5700000U
#define JFG_GFX_CMD_SETTILE_LOAD_B 0xF5700100U
#define JFG_GFX_CMD_SETFOGCOLOR    0xF8000000U
#define JFG_GFX_CMD_SETENVCOLOR    0xFB000000U
#define JFG_GFX_CMD_SETTIMG_16B    0xFD100000U
#define JFG_GFX_CMD_SETTIMG_4B     0xFD700000U

/* Hit-model shadow projection constants (player_helper_12). */
#define JFG_SHADOW_QUERY_BOX_HALF  20.0f
#define JFG_SHADOW_HIT_FLAG_ACTIVE 0x0001U
#define JFG_SHADOW_MAX_CANDIDATES  15
#define JFG_SHADOW_PLANE_MIN_NY    0.5f
#define JFG_SHADOW_CLIP_VTX_CAP    8
#define JFG_SHADOW_SHARED_VERT_CAP 32
#define JFG_SHADOW_CLIP_INIT_VERTS 3
#define JFG_SHADOW_CLIP_EDGE_COUNT 4

/* Per-camera fog interpolation & wave state (64 bytes, 4 slots at gEngineStateVar_129). */
typedef struct JfgFogState {
    s32 r_q16;
    s32 g_q16;
    s32 b_q16;
    s32 near_q16;
    s32 far_q16;
    s32 wave_min_near_q16;
    s32 wave_max_near_q16;
    s32 dr_q16;
    s32 dg_q16;
    s32 db_q16;
    s32 dnear_q16;
    s32 dfar_q16;
    u8 target_r;
    u8 target_g;
    u8 target_b;
    s8 wave_speed;
    s16 target_near;
    s16 target_far;
    s32 fade_frames;
    s32 source_obj_word;
} JfgFogState;

STATIC_ASSERT(offsetof(JfgFogState, near_q16) == 0x0C, "JfgFogState.near_q16 offset mismatch");
STATIC_ASSERT(offsetof(JfgFogState, dr_q16) == 0x1C, "JfgFogState.dr_q16 offset mismatch");
STATIC_ASSERT(offsetof(JfgFogState, target_r) == 0x30, "JfgFogState.target_r offset mismatch");
STATIC_ASSERT(offsetof(JfgFogState, wave_speed) == 0x33, "JfgFogState.wave_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgFogState, target_near) == 0x34, "JfgFogState.target_near offset mismatch");
STATIC_ASSERT(offsetof(JfgFogState, fade_frames) == 0x38, "JfgFogState.fade_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgFogState, source_obj_word) == 0x3C, "JfgFogState.source_obj_word offset mismatch");
STATIC_ASSERT(sizeof(JfgFogState) == 0x40, "JfgFogState must be 64 bytes");

/* Fog volume setup payload referenced at trigger->setup_word (+0x3C). */
typedef struct JfgFogTriggerSetup {
    u8 reserved_00[0x0B];
    u8 r;
    u8 g;
    u8 b;
    s16 near_dist;
    s16 far_dist;
    s16 fade_frames;
} JfgFogTriggerSetup;

STATIC_ASSERT(offsetof(JfgFogTriggerSetup, r) == 0x0B, "JfgFogTriggerSetup.r offset mismatch");
STATIC_ASSERT(offsetof(JfgFogTriggerSetup, near_dist) == 0x0E, "JfgFogTriggerSetup.near_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgFogTriggerSetup, far_dist) == 0x10, "JfgFogTriggerSetup.far_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgFogTriggerSetup, fade_frames) == 0x12, "JfgFogTriggerSetup.fade_frames offset mismatch");

/* Fog trigger object header passed to trackChangeFog. */
typedef struct JfgFogTriggerObj {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x24];
    s32 setup_word;
    u8 reserved_40[0x48];
    f32 radius_sq;
} JfgFogTriggerObj;

STATIC_ASSERT(offsetof(JfgFogTriggerObj, pos) == 0x0C, "JfgFogTriggerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFogTriggerObj, setup_word) == 0x3C, "JfgFogTriggerObj.setup_word offset mismatch");
STATIC_ASSERT(offsetof(JfgFogTriggerObj, radius_sq) == 0x88, "JfgFogTriggerObj.radius_sq offset mismatch");

/* Player state prefix holding the player/camera slot index at +0x00. */
typedef struct JfgPlayerStateHeader {
    s8 player_idx;
} JfgPlayerStateHeader;

/* Object entity slice for playerlist entries read by trackChangeFog. */
typedef struct JfgPlayerFogEntity {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x50];
    s32 state_word;
} JfgPlayerFogEntity;

STATIC_ASSERT(offsetof(JfgPlayerFogEntity, pos) == 0x0C, "JfgPlayerFogEntity.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerFogEntity, state_word) == 0x68, "JfgPlayerFogEntity.state_word offset mismatch");

/* Fixed-point 16.16 view normal vector rooted at gEngineStateVar_130. */
typedef struct JfgViewNormalFixed {
    s32 x;
    s32 y;
    s32 z;
} JfgViewNormalFixed;

STATIC_ASSERT(sizeof(JfgViewNormalFixed) == 0x0C, "JfgViewNormalFixed must be 12 bytes");

/* Texture / water-effect header passed to player_helper_9. */
typedef struct JfgWaterTex {
    u8 width;
    u8 height;
    u8 reserved_02[0x0A];
    s32 dl_words_word;
    s16 reserved_10;
    u16 frame_count;
    u8 reserved_14[0x07];
    u8 mode_1B;
} JfgWaterTex;

STATIC_ASSERT(offsetof(JfgWaterTex, dl_words_word) == 0x0C, "JfgWaterTex.dl_words_word offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterTex, frame_count) == 0x12, "JfgWaterTex.frame_count offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterTex, mode_1B) == 0x1B, "JfgWaterTex.mode_1B offset mismatch");

/* Hit-model object definition header at hit_obj->hit_hdr_word (+0x4C). */
typedef struct JfgHitModelHeader {
    u8 reserved_00[0x0A];
    u16 flags;
} JfgHitModelHeader;

STATIC_ASSERT(offsetof(JfgHitModelHeader, flags) == 0x0A, "JfgHitModelHeader.flags offset mismatch");

/* Hit-model bounding box block at hit_obj->bounds_word (+0x5C). */
typedef struct JfgHitModelBounds {
    u8 reserved_00[0x100];
    f32 min_x;
    f32 min_y;
    f32 min_z;
    f32 max_x;
    f32 max_y;
    f32 max_z;
} JfgHitModelBounds;

STATIC_ASSERT(offsetof(JfgHitModelBounds, min_x) == 0x100, "JfgHitModelBounds.min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelBounds, min_z) == 0x108, "JfgHitModelBounds.min_z offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelBounds, max_x) == 0x10C, "JfgHitModelBounds.max_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelBounds, max_z) == 0x114, "JfgHitModelBounds.max_z offset mismatch");

/* Hit-model object instance returned by hitGetHitModels(). */
typedef struct JfgHitModelObj {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x34];
    s32 hit_hdr_word;
    u8 reserved_50[0x0C];
    s32 bounds_word;
} JfgHitModelObj;

STATIC_ASSERT(offsetof(JfgHitModelObj, pos) == 0x0C, "JfgHitModelObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelObj, hit_hdr_word) == 0x4C, "JfgHitModelObj.hit_hdr_word offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelObj, bounds_word) == 0x5C, "JfgHitModelObj.bounds_word offset mismatch");

/* Shadow query context passed to player_helper_12 / shadowYHeight / player_helper_13. */
typedef struct JfgShadowQueryState {
    s32 obj_word;
    s32 texture_word;
    s32 plane_word;
    s16 min_y;
    s16 max_y;
    u8 reserved_10[0x08];
    f32 shadow_max_y;
    f32 ground_check_height;
    u8 reserved_20[0x18];
    f32 box_min_x;
    f32 box_min_z;
    f32 box_max_x;
    f32 box_max_z;
} JfgShadowQueryState;

STATIC_ASSERT(offsetof(JfgShadowQueryState, plane_word) == 0x08, "JfgShadowQueryState.plane_word offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, min_y) == 0x0C, "JfgShadowQueryState.min_y offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, max_y) == 0x0E, "JfgShadowQueryState.max_y offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, shadow_max_y) == 0x18, "JfgShadowQueryState.shadow_max_y offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, ground_check_height) == 0x1C, "JfgShadowQueryState.ground_check_height offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, box_min_x) == 0x38, "JfgShadowQueryState.box_min_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, box_min_z) == 0x3C, "JfgShadowQueryState.box_min_z offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, box_max_x) == 0x40, "JfgShadowQueryState.box_max_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowQueryState, box_max_z) == 0x44, "JfgShadowQueryState.box_max_z offset mismatch");

/* 20-byte triangle output entry populated by player_helper_16 at gEngineStateVar_139. */
typedef struct JfgShadowHitTri {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
    s16 x2;
    s16 y2;
    s16 z2;
    s16 pad_12;
} JfgShadowHitTri;

STATIC_ASSERT(sizeof(JfgShadowHitTri) == 0x14, "JfgShadowHitTri must be 20 bytes");

/* 16-byte plane equation entry at gEngineStateVar_140. */
typedef struct JfgShadowPlaneEq {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} JfgShadowPlaneEq;

STATIC_ASSERT(sizeof(JfgShadowPlaneEq) == 0x10, "JfgShadowPlaneEq must be 16 bytes");

/* 16-byte shadow polygon clip vertex passed to shadowYHeight / player_helper_13. */
typedef struct JfgShadowClipVtx {
    f32 x;
    f32 y;
    f32 z;
    s16 flags_0C;
    s16 shared_idx;
} JfgShadowClipVtx;

STATIC_ASSERT(offsetof(JfgShadowClipVtx, shared_idx) == 0x0E, "JfgShadowClipVtx.shared_idx offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowClipVtx) == 0x10, "JfgShadowClipVtx must be 16 bytes");

/* 16-byte shared shadow vertex entry at gEngineStateVar_134. */
typedef struct JfgShadowSharedVert {
    f32 x;
    f32 y;
    f32 z;
    s32 plane_word;
} JfgShadowSharedVert;

STATIC_ASSERT(offsetof(JfgShadowSharedVert, plane_word) == 0x0C, "JfgShadowSharedVert.plane_word offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowSharedVert) == 0x10, "JfgShadowSharedVert must be 16 bytes");

/* 12-byte shadow polygon record at gEngineStateVar_138. */
typedef struct JfgShadowPolyRecord {
    u8 vtx_count;
    u8 interp_mask;
    u8 vtx_indices[8];
    s16 poly_flags;
} JfgShadowPolyRecord;

STATIC_ASSERT(offsetof(JfgShadowPolyRecord, vtx_indices) == 0x02, "JfgShadowPolyRecord.vtx_indices offset mismatch");
STATIC_ASSERT(offsetof(JfgShadowPolyRecord, poly_flags) == 0x0A, "JfgShadowPolyRecord.poly_flags offset mismatch");
STATIC_ASSERT(sizeof(JfgShadowPolyRecord) == 0x0C, "JfgShadowPolyRecord must be 12 bytes");

/* Zero-cast ABI adapters bridging game_api.h placeholder types and N64 word slots. */
static inline JfgFogState *jfgFogGetSlots(void) {
    return (JfgFogState *)(void *)&gEngineStateVar_129;
}

static inline JfgViewNormalFixed *jfgGetViewNormalFixed(void) {
    return (JfgViewNormalFixed *)(void *)&gEngineStateVar_130;
}

static inline s32 jfgPlayerOpaqueToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgPlayerAddrWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline OpaquePtr jfgPlayerWordToOpaque(s32 word) {
    return (OpaquePtr)(intptr_t)word;
}

static inline const JfgFogTriggerSetup *jfgFogTriggerGetSetup(const JfgFogTriggerObj *trigger) {
    return (const JfgFogTriggerSetup *)(intptr_t)trigger->setup_word;
}

static inline const JfgPlayerFogEntity *jfgPlayerFogEntityFromWord(s32 word) {
    return (const JfgPlayerFogEntity *)(intptr_t)word;
}

static inline const JfgPlayerStateHeader *jfgPlayerFogState(const JfgPlayerFogEntity *player) {
    return (const JfgPlayerStateHeader *)(intptr_t)player->state_word;
}

static inline const s32 *jfgFogGetPlayerList(s32 *out_count) {
    return (const s32 *)(intptr_t)objGetPlayerlist(out_count);
}

static inline void jfgFogWriteByteOut(s16 *out_ptr, u8 val) {
    /* game_api.h types r/g/b out-params as s16*, but callers pass u8* byte slots. */
    *((u8 *)(void *)out_ptr) = val;
}

static inline void jfgTrackGetFogBytes(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
    trackGetFog(
        cam_idx,
        out_near,
        out_far,
        out_max_near,
        (s16 *)(void *)out_r,
        (s16 *)(void *)out_g,
        (s16 *)(void *)out_b,
        out_wave_speed
    );
}

static inline void jfgFogCallOverlayGet(
    s16 *out_near,
    s16 *out_far,
    s16 *out_r,
    s16 *out_g,
    s16 *out_b
) {
    /* TODO: binary passes 5 pointers ($a0..$a3 + stack) to runlink module 0x27/0x17 stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 b_bits = (u32)(uintptr_t)out_b;
    f32 b_arg = 0.0f;
    (void)out_r;
    (void)out_g;
    memcpy(&b_arg, &b_bits, sizeof(b_arg));
    TrapDanglingJump(out_near, (s32 *)(void *)out_far, b_arg);
}

static inline void jfgFogCallOverlayPost(
    s16 *out_r,
    s16 *out_g,
    s16 *out_b,
    s16 *out_near,
    s16 *out_far,
    BytePtr out_wave_speed
) {
    /* TODO: binary passes 6 pointers ($a0..$a3 + 2 stack args) to runlink module 0x1D stub;
       game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 b_bits = (u32)(uintptr_t)out_b;
    f32 b_arg = 0.0f;
    (void)out_near;
    (void)out_far;
    (void)out_wave_speed;
    memcpy(&b_arg, &b_bits, sizeof(b_arg));
    TrapDanglingJump(out_r, (s32 *)(void *)out_g, b_arg);
}

static inline void jfgPlayerEmitGfxCmd(u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(uintptr_t)gEngineStateVar_109;
    gEngineStateVar_109 += (u32)sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline const JfgGfxCommand *jfgWaterTexGetDlCmds(const JfgWaterTex *tex) {
    return (const JfgGfxCommand *)(intptr_t)tex->dl_words_word;
}

static inline JfgShadowQueryState *jfgShadowQueryFromRaw(BytePtr *raw) {
    return (JfgShadowQueryState *)(void *)raw;
}

static inline const JfgHitModelObj *jfgShadowEntityAsHitObj(s32 word) {
    return (const JfgHitModelObj *)(intptr_t)word;
}

static inline const JfgHitModelHeader *jfgShadowHitObjHeader(const JfgHitModelObj *obj) {
    return (const JfgHitModelHeader *)(intptr_t)obj->hit_hdr_word;
}

static inline const JfgHitModelBounds *jfgShadowHitObjBounds(const JfgHitModelObj *obj) {
    return (const JfgHitModelBounds *)(intptr_t)obj->bounds_word;
}

static inline const s32 *jfgShadowGetHitModels(s32 *out_count) {
    return (const s32 *)(intptr_t)hitGetHitModels(out_count);
}

static inline JfgShadowHitTri *jfgShadowGetHitTris(void) {
    return (JfgShadowHitTri *)(void *)&gEngineStateVar_139;
}

static inline JfgShadowPlaneEq *jfgShadowGetHitPlanes(void) {
    return (JfgShadowPlaneEq *)(void *)&gEngineStateVar_140;
}

static inline JfgShadowSharedVert *jfgShadowGetSharedVerts(void) {
    return (JfgShadowSharedVert *)(void *)&gEngineStateVar_134;
}

static inline JfgShadowPolyRecord *jfgShadowGetPolyRecords(void) {
    return (JfgShadowPolyRecord *)(void *)&gEngineStateVar_138;
}

static inline f32 *jfgShadowClipVertsAsF32(JfgShadowClipVtx *verts) {
    return (f32 *)(void *)verts;
}

static inline s32 jfgShadowQueryHitModel(
    s32 hit_model_word,
    JfgShadowHitTri *out_tris,
    JfgShadowPlaneEq *out_planes,
    f32 box_min_x,
    f32 box_min_z,
    f32 box_max_x,
    f32 box_max_z
) {
    /* game_api.h types arg3 ($a3) as s32, while binary passes f32 bit-pattern in $a3. */
    s32 min_x_bits = 0;
    memcpy(&min_x_bits, &box_min_x, sizeof(min_x_bits));
    return player_helper_16(
        jfgPlayerWordToOpaque(hit_model_word),
        (s16 *)(void *)out_tris,
        out_planes,
        min_x_bits,
        box_min_z,
        box_max_x,
        box_max_z
    );
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B10_H */
