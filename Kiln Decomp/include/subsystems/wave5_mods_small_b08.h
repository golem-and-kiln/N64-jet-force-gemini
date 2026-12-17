#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B08_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B08_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed refraction, underwater lighting, and shrink-beam structures,
 * constants, and zero-cast ABI adapters for mod_render_1_helpers.c and
 * mod_render_1_ops.c (batch wave5_mods_small_b08).
 */

/* Refraction display-list GBI opcodes, geometry flags, and buffer strides. */
#define JFG_REFRACT_DL_BUF_STRIDE        0x0C00
#define JFG_REFRACT_MTX_BUF_STRIDE       0x0C00
#define JFG_REFRACT_VTX_BUF_STRIDE       0x03C0
#define JFG_REFRACT_DL_END_OFFSET        0x0780
#define JFG_REFRACT_KSEG0_WRAP_OFFSET    0x80000000U
#define JFG_REFRACT_FAST3D_TASK_TYPE     4
#define JFG_REFRACT_ACTOR_OBJ_TYPE       0x0018
#define JFG_REFRACT_TRIBAL_ID            0x00E6U

#define JFG_REFRACT_CMD_CLEAR_GEOM       0xB6000000U
#define JFG_REFRACT_CMD_ENDDL            0xB8000000U
#define JFG_REFRACT_CMD_SETOTHERMODE_H   0xBA001402U
#define JFG_REFRACT_CMD_MOVEWORD_CLIP    0xBC000002U
#define JFG_REFRACT_CMD_MOVEWORD_FOG     0xBC000008U
#define JFG_REFRACT_CMD_MOVEWORD_LIGHT   0xBC00000AU
#define JFG_REFRACT_CMD_RDPFULLSYNC      0xE9000000U
#define JFG_REFRACT_CMD_SETSCISSOR       0xED000000U
#define JFG_REFRACT_CMD_FILLRECT         0xF6000000U
#define JFG_REFRACT_CMD_SETFILLCOLOR     0xF7000000U
#define JFG_REFRACT_CMD_SETFOGCOLOR      0xF8000000U
#define JFG_REFRACT_CMD_SETBLENDCOLOR    0xF9000000U
#define JFG_REFRACT_CMD_SETPRIMCOLOR     0xFA000000U
#define JFG_REFRACT_CMD_SETENVCOLOR      0xFB000000U
#define JFG_REFRACT_CMD_SETCIMG_RGBA16   0xFF100000U

#define JFG_REFRACT_GEOM_ZBUFFER         0x00000001U
#define JFG_REFRACT_GEOM_CULL_OR_FOG     0x00001000U
#define JFG_REFRACT_CYCLE_FILL           0x00300000U
#define JFG_REFRACT_BLEND_ALPHA_64       0x00000064U
#define JFG_REFRACT_COLOR_WHITE          0xFFFFFFFFU
#define JFG_REFRACT_COLOR_ENV_MASK       0xFFFFFF00U
#define JFG_REFRACT_FOG_SCALE_NUM        0x0001F400

/* Underwater lighting lookup table constants. */
#define JFG_UW_LIGHT_ALLOC_BYTES         0x0300
#define JFG_UW_LIGHT_RAMP_ENTRIES        64
#define JFG_UW_LIGHT_LUT_MASK            0xFFU
#define JFG_UW_LIGHT_MODE_MULTIPLY       1

/* Shrink-beam geometry, pulse, and trigger constants. */
#define JFG_BEAM_LAYER_COUNT             3
#define JFG_BEAM_HALF_COUNT              2
#define JFG_BEAM_QUAD_COUNT_PER_HALF     8
#define JFG_BEAM_TRI_COUNT               96
#define JFG_BEAM_SEG_COUNT               9
#define JFG_BEAM_VTX_PER_RIBBON          18
#define JFG_BEAM_VTX_TOTAL               108
#define JFG_BEAM_TRI_CMD_BYTE            0x40U
#define JFG_BEAM_TEX_S_MAX               0x01E0
#define JFG_BEAM_TEX_T_WRAP              0x1000
#define JFG_BEAM_TEX_T_MIN               (-0x0800)
#define JFG_BEAM_HITBOX_FLAGS            0x0011U
#define JFG_BEAM_MAX_WIDTH               3.0f
#define JFG_BEAM_PULSE_UPPER             1.5f
#define JFG_BEAM_WAVE_AMP_SCALE          20.0f
#define JFG_BEAM_RIBBON_HALF_WIDTH       18.0f
#define JFG_BEAM_STEP_ANGLE_NORMAL       0x0E00
#define JFG_BEAM_STEP_ANGLE_ALT          0x1000
#define JFG_BEAM_ALPHA_FADE_THRESHOLD    0x65
#define JFG_BEAM_LEN_STOP_THRESHOLD      10
#define JFG_BEAM_TRIG_FIRING             2
#define JFG_BEAM_TRIG_IMPACT             3

/* 3-byte RGB color entry used by underwater light lookup tables. */
typedef struct JfgColorRGB8 {
    u8 r;
    u8 g;
    u8 b;
} JfgColorRGB8;
STATIC_ASSERT(sizeof(JfgColorRGB8) == 3, "JfgColorRGB8 must be 3 bytes");

/* Level underwater lighting descriptor slice at offsets 0xF7..0x100. */
typedef struct JfgUwLightLevelDesc {
    u8 reserved_00[0xF7];
    u8 uw_light_mode;
    JfgColorRGB8 color_a;
    JfgColorRGB8 color_b;
    JfgColorRGB8 color_c;
} JfgUwLightLevelDesc;
STATIC_ASSERT(offsetof(JfgUwLightLevelDesc, uw_light_mode) == 0xF7, "JfgUwLightLevelDesc.uw_light_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgUwLightLevelDesc, color_a) == 0xF8, "JfgUwLightLevelDesc.color_a offset mismatch");
STATIC_ASSERT(offsetof(JfgUwLightLevelDesc, color_b) == 0xFB, "JfgUwLightLevelDesc.color_b offset mismatch");
STATIC_ASSERT(offsetof(JfgUwLightLevelDesc, color_c) == 0xFE, "JfgUwLightLevelDesc.color_c offset mismatch");

/* 10-byte track vertex record updated by underwater lighting. */
typedef struct JfgUwTrackVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgUwTrackVertex;
STATIC_ASSERT(sizeof(JfgUwTrackVertex) == 0x0A, "JfgUwTrackVertex must be 10 bytes");

/* Cached base RGB colors and dirty flag words for a track block (+0x34). */
typedef struct JfgUwTrackLightCache {
    JfgColorRGB8 *base_rgb;
    s16 *chunk_flags;
} JfgUwTrackLightCache;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgUwTrackLightCache, chunk_flags) == 0x04, "JfgUwTrackLightCache.chunk_flags offset mismatch");
#endif

/* 0x48-byte track block record iterated by underWaterLightsUpdate. */
typedef struct JfgUwTrackBlock {
    JfgUwTrackVertex *vertices;
    u8 reserved_04[0x20];
    s16 num_vertices;
    u8 reserved_26[0x0C];
    u8 dirty_flag;
    u8 reserved_33;
    JfgUwTrackLightCache *light_cache;
    u8 reserved_38[0x10];
} JfgUwTrackBlock;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgUwTrackBlock, num_vertices) == 0x24, "JfgUwTrackBlock.num_vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgUwTrackBlock, dirty_flag) == 0x32, "JfgUwTrackBlock.dirty_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgUwTrackBlock, light_cache) == 0x34, "JfgUwTrackBlock.light_cache offset mismatch");
STATIC_ASSERT(sizeof(JfgUwTrackBlock) == 0x48, "JfgUwTrackBlock must be 72 bytes");
#endif

/* Track header passed to underWaterLightsUpdate. */
typedef struct JfgUwTrackHeader {
    u8 reserved_00[4];
    JfgUwTrackBlock *blocks;
    u8 reserved_08[0x12];
    s16 num_blocks;
} JfgUwTrackHeader;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgUwTrackHeader, blocks) == 0x04, "JfgUwTrackHeader.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgUwTrackHeader, num_blocks) == 0x1A, "JfgUwTrackHeader.num_blocks offset mismatch");
#endif

/* Refracted object actor/target state slices read in CreateRefractTask. */
typedef struct JfgRefractTargetState {
    u8 reserved_00[0x2C];
    u16 tribal_id;
} JfgRefractTargetState;
STATIC_ASSERT(offsetof(JfgRefractTargetState, tribal_id) == 0x2C, "JfgRefractTargetState.tribal_id offset mismatch");

struct JfgRefractObject;

typedef struct JfgRefractActorState {
    u8 reserved_00[0x24];
    struct JfgRefractObject *target_obj;
} JfgRefractActorState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRefractActorState, target_obj) == 0x24, "JfgRefractActorState.target_obj offset mismatch");
#endif

typedef struct JfgRefractObject {
    u8 reserved_00[0x48];
    s16 obj_type;
    u8 reserved_4A[0x1E];
    OpaquePtr state_ptr;
} JfgRefractObject;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgRefractObject, obj_type) == 0x48, "JfgRefractObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgRefractObject, state_ptr) == 0x68, "JfgRefractObject.state_ptr offset mismatch");
#endif

/* 16-byte F3DEX-style beam triangle record with inline texture coordinates. */
typedef struct JfgBeamTri {
    u8 cmd;
    u8 v0;
    u8 v1;
    u8 v2;
    s16 s0;
    s16 t0;
    s16 s1;
    s16 t1;
    s16 s2;
    s16 t2;
} JfgBeamTri;
STATIC_ASSERT(sizeof(JfgBeamTri) == 0x10, "JfgBeamTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgBeamTri, s0) == 0x04, "JfgBeamTri.s0 offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamTri, t0) == 0x06, "JfgBeamTri.t0 offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamTri, t1) == 0x0A, "JfgBeamTri.t1 offset mismatch");
STATIC_ASSERT(offsetof(JfgBeamTri, t2) == 0x0E, "JfgBeamTri.t2 offset mismatch");

/* 10-byte shrink-beam vertex record. */
typedef struct JfgBeamVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgBeamVtx;
STATIC_ASSERT(sizeof(JfgBeamVtx) == 0x0A, "JfgBeamVtx must be 10 bytes");

/* Per-layer dual-ribbon vertex buffers (18 horizontal + 18 vertical vertices = 0x168 bytes). */
typedef struct JfgBeamLayerVerts {
    JfgBeamVtx horiz[JFG_BEAM_VTX_PER_RIBBON];
    JfgBeamVtx vert[JFG_BEAM_VTX_PER_RIBBON];
} JfgBeamLayerVerts;
STATIC_ASSERT(sizeof(JfgBeamLayerVerts) == 0x0168, "JfgBeamLayerVerts must be 360 bytes");

typedef union JfgBeamVertStorage {
    JfgBeamVtx all[JFG_BEAM_VTX_TOTAL];
    JfgBeamLayerVerts layers[JFG_BEAM_LAYER_COUNT];
} JfgBeamVertStorage;
STATIC_ASSERT(sizeof(JfgBeamVertStorage) == 0x0438, "JfgBeamVertStorage must be 1080 bytes");

/* 0xA84-byte shrink-beam state block pointed to by obj->state. */
typedef struct JfgShrinkBeamState {
    JfgBeamTri tris[JFG_BEAM_TRI_COUNT];       /* 0x000..0x5FF */
    JfgBeamVertStorage verts;                  /* 0x600..0xA37 */
    OpaquePtr owner;                           /* 0xA38 */
    s32 reserved_A3C[3];                       /* 0xA3C..0xA47 */
    Vec3f end_pos;                             /* 0xA48..0xA53 */
    f32 rand_scale;                            /* 0xA54 */
    f32 width_scale;                           /* 0xA58 */
    f32 pulse_scale;                           /* 0xA5C */
    f32 pulse_vel;                             /* 0xA60 */
    s16 ring_angles[JFG_BEAM_LAYER_COUNT];     /* 0xA64..0xA69 */
    s16 ring_speeds[JFG_BEAM_LAYER_COUNT];     /* 0xA6A..0xA6F */
    s16 ring_step_angles[JFG_BEAM_LAYER_COUNT];/* 0xA70..0xA75 */
    s16 wave_phase;                            /* 0xA76 */
    s16 length;                                /* 0xA78 */
    s16 max_length;                            /* 0xA7A */
    u8 damage;                                 /* 0xA7C */
    u8 active;                                 /* 0xA7D */
    u8 firing;                                 /* 0xA7E */
    u8 flicker_timer;                          /* 0xA7F */
    u8 reserved_A80;                           /* 0xA80 */
    u8 alpha;                                  /* 0xA81 */
    u8 mode_flag;                              /* 0xA82 */
    u8 color_idx;                              /* 0xA83 */
} JfgShrinkBeamState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShrinkBeamState, verts) == 0x0600, "JfgShrinkBeamState.verts offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, owner) == 0x0A38, "JfgShrinkBeamState.owner offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, end_pos) == 0x0A48, "JfgShrinkBeamState.end_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, rand_scale) == 0x0A54, "JfgShrinkBeamState.rand_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, width_scale) == 0x0A58, "JfgShrinkBeamState.width_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, pulse_scale) == 0x0A5C, "JfgShrinkBeamState.pulse_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, pulse_vel) == 0x0A60, "JfgShrinkBeamState.pulse_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, ring_angles) == 0x0A64, "JfgShrinkBeamState.ring_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, ring_speeds) == 0x0A6A, "JfgShrinkBeamState.ring_speeds offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, ring_step_angles) == 0x0A70, "JfgShrinkBeamState.ring_step_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, wave_phase) == 0x0A76, "JfgShrinkBeamState.wave_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, length) == 0x0A78, "JfgShrinkBeamState.length offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, max_length) == 0x0A7A, "JfgShrinkBeamState.max_length offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, damage) == 0x0A7C, "JfgShrinkBeamState.damage offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, active) == 0x0A7D, "JfgShrinkBeamState.active offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, firing) == 0x0A7E, "JfgShrinkBeamState.firing offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, flicker_timer) == 0x0A7F, "JfgShrinkBeamState.flicker_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, alpha) == 0x0A81, "JfgShrinkBeamState.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, mode_flag) == 0x0A82, "JfgShrinkBeamState.mode_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamState, color_idx) == 0x0A83, "JfgShrinkBeamState.color_idx offset mismatch");
STATIC_ASSERT(sizeof(JfgShrinkBeamState) == 0x0A84, "JfgShrinkBeamState must be 2692 bytes");
#endif

/* Dynamic light block referenced via (*obj->light_slot). */
typedef struct JfgBeamDynamicLight {
    u8 reserved_00[0x10];
    f32 radius;
} JfgBeamDynamicLight;
STATIC_ASSERT(offsetof(JfgBeamDynamicLight, radius) == 0x10, "JfgBeamDynamicLight.radius offset mismatch");

/* Color-cycle block referenced via (*obj->color_cycle_slot). */
typedef struct JfgBeamColorCycle {
    u8 reserved_00[0x3B];
    u8 alpha;
} JfgBeamColorCycle;
STATIC_ASSERT(offsetof(JfgBeamColorCycle, alpha) == 0x3B, "JfgBeamColorCycle.alpha offset mismatch");

/* Hitbox / object def block referenced via obj->obj_def (+0x4C). */
typedef struct JfgShrinkBeamDef {
    u8 reserved_00[0x06];
    s16 damage;
} JfgShrinkBeamDef;
STATIC_ASSERT(offsetof(JfgShrinkBeamDef, damage) == 0x06, "JfgShrinkBeamDef.damage offset mismatch");

/* Shrink-beam object instance view. */
typedef struct JfgShrinkBeamObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[4];
    Vec3f vel;
    u8 reserved_28[0x20];
    s16 obj_type;
    s16 model_id;
    JfgShrinkBeamDef *obj_def;
    u8 reserved_50[0x18];
    JfgShrinkBeamState *state;
    u8 reserved_6C[8];
    JfgBeamDynamicLight **light_slot;
    JfgBeamColorCycle **color_cycle_slot;
    u8 reserved_7C[8];
    s32 trigger_state;
} JfgShrinkBeamObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, pos) == 0x0C, "JfgShrinkBeamObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, vel) == 0x1C, "JfgShrinkBeamObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, obj_def) == 0x4C, "JfgShrinkBeamObj.obj_def offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, state) == 0x68, "JfgShrinkBeamObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, light_slot) == 0x74, "JfgShrinkBeamObj.light_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, color_cycle_slot) == 0x78, "JfgShrinkBeamObj.color_cycle_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamObj, trigger_state) == 0x84, "JfgShrinkBeamObj.trigger_state offset mismatch");
#endif

/* Setup descriptor passed to shrinkbeamInit. */
typedef struct JfgShrinkBeamSetup {
    u8 reserved_00[0x10];
    JfgShrinkBeamObj *owner;
    s16 init_angles[JFG_BEAM_LAYER_COUNT];
    s16 angle_speeds[JFG_BEAM_LAYER_COUNT];
    s16 step_angles[JFG_BEAM_LAYER_COUNT];
    s16 max_length;
    u8 damage;
    u8 mode_flag;
    u8 color_idx;
} JfgShrinkBeamSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, owner) == 0x10, "JfgShrinkBeamSetup.owner offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, init_angles) == 0x14, "JfgShrinkBeamSetup.init_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, angle_speeds) == 0x1A, "JfgShrinkBeamSetup.angle_speeds offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, step_angles) == 0x20, "JfgShrinkBeamSetup.step_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, max_length) == 0x26, "JfgShrinkBeamSetup.max_length offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, damage) == 0x28, "JfgShrinkBeamSetup.damage offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, mode_flag) == 0x29, "JfgShrinkBeamSetup.mode_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgShrinkBeamSetup, color_idx) == 0x2A, "JfgShrinkBeamSetup.color_idx offset mismatch");
#endif

/* Raycast result populated by trackNearestIntersection. */
typedef struct JfgBeamRayHit {
    OpaquePtr hit_obj;
    Vec3f hit_pos;
} JfgBeamRayHit;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgBeamRayHit) == 0x10, "JfgBeamRayHit must be 16 bytes");
#endif

/* Zero-cast ABI adapters for refraction buffers, display lists, lighting, and raycasts. */

static inline BytePtr jfgRefractGetDlBuffer(s32 buf_idx) {
    return ((BytePtr)(void *)&gMod001_dropletupdateall_bss_3) + (buf_idx * JFG_REFRACT_DL_BUF_STRIDE);
}

static inline BytePtr jfgRefractGetMtxBuffer(s32 buf_idx) {
    return ((BytePtr)(void *)&gMod002_refractinit_bss_1) + (buf_idx * JFG_REFRACT_MTX_BUF_STRIDE);
}

static inline BytePtr jfgRefractGetVtxBuffer(s32 buf_idx) {
    return ((BytePtr)(uintptr_t)squadstidyeventlist_step_36) + (buf_idx * JFG_REFRACT_VTX_BUF_STRIDE);
}

static inline s32 *jfgRefractGetDlEndSlot(s32 buf_idx) {
    BytePtr base = (BytePtr)(uintptr_t)squadstidyeventlist_step_36;
    s32 *slots = (s32 *)(void *)(base + JFG_REFRACT_DL_END_OFFSET);
    return &slots[buf_idx];
}

static inline s32 jfgRefractGetFramebufferWord(s32 buf_idx) {
    const s32 *buffers = &refractBuffers;
    return buffers[buf_idx];
}

static inline s32 jfgRefractGetOtherZbufWord(void) {
    return (s32)(intptr_t)otherZbuf;
}

static inline void jfgRefractStoreDlEnd(s32 buf_idx, BytePtr dl_end) {
    *jfgRefractGetDlEndSlot(buf_idx) = (s32)(intptr_t)dl_end;
}

static inline void jfgRefractSubmitFast3d(s32 buf_idx) {
    s32 dl_start_word = (s32)(intptr_t)jfgRefractGetDlBuffer(buf_idx);
    s32 dl_end_word = *jfgRefractGetDlEndSlot(buf_idx);

    rcpFast3d(
        dl_start_word,
        dl_end_word,
        JFG_REFRACT_FAST3D_TASK_TYPE,
        jfgRefractGetFramebufferWord(buf_idx)
    );
}

static inline void jfgRefractEmitCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)*dl_cursor;

    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor = (BytePtr)(cmd + 1);
}

static inline void jfgRefractTrackGetFog(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
    /* TODO: binary writes u8 RGB into args 4..6; game_api.h types them as s16 *. */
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

static inline JfgRefractObject *jfgRefractGetObject(BytePtr obj_entry) {
    OpaquePtr raw = obj_entry;
    return raw;
}

static inline JfgColorRGB8 *jfgGetUwLightLut(void) {
    return (JfgColorRGB8 *)(intptr_t)gMod027_underwaterlightsupdate_data_1;
}

static inline void jfgSetUwLightLut(OpaquePtr ptr) {
    gMod027_underwaterlightsupdate_data_1 = (s32)(intptr_t)ptr;
}

static inline void jfgFreeUwLightLut(void) {
    /* TODO: binary passes gMod027_underwaterlightsupdate_data_1 in $a0; game_api.h types mmFree(void). */
    mmFree();
}

static inline const f32 *jfgGetShrinkbeamRadii(void) {
    return (const f32 *)(const void *)&gMod028_shrinkbeamsoundupdate_data_1;
}

static inline s16 jfgGetShrinkbeamLightColorCycleId(u8 color_idx) {
    const s16 *table = (const s16 *)(const void *)((const u8 *)&gMod028_shrinkbeamsoundupdate_data_2 + 4);
    return table[color_idx];
}

static inline void jfgShrinkbeamInitHitBox(JfgShrinkBeamObj *obj, u8 damage) {
    hitInitObjectHit(
        (f32 *)(void *)obj,
        (s16)damage,
        1,
        4,
        0,
        0,
        0,
        20.0f,
        20.0f,
        -1.0f,
        1.0f,
        JFG_BEAM_HITBOX_FLAGS
    );
}

static inline void jfgShrinkbeamChangeLightColourCycle(OpaquePtr light, s16 cycle_id) {
    /* TODO: binary passes (light, cycle_id) in ($a0, $a1); game_api.h types changeLightColourCycle(s32). */
    (void)cycle_id;
    changeLightColourCycle((s32)(intptr_t)light);
}

static inline void jfgShrinkbeamBuildTransform(JfgShrinkBeamObj *obj, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)obj->rot_x);
    f32 cos_r = Cosf((s32)obj->rot_x);
    f32 sin_p = Sinf((u32)(s32)obj->rot_y);
    f32 cos_p = Cosf((s32)obj->rot_y);
    f32 sin_y = Sinf((u32)(s32)obj->rot_z);
    f32 cos_y = Cosf((s32)obj->rot_z);
    f32 scale = obj->scale;

    /* TODO: binary passes (obj, out_mtx) to matrix_SCL_RPY_XYZ; game_api.h omits out_mtx. */
    matrix_SCL_RPY_XYZ(&obj->rot_x);

    out_mtx->m[0][0] = (((sin_y * sin_r) * sin_p) + (cos_y * cos_r)) * scale;
    out_mtx->m[0][1] = (sin_y * cos_p) * scale;
    out_mtx->m[0][2] = (((sin_y * cos_r) * sin_p) - (sin_r * cos_y)) * scale;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = (((sin_r * cos_y) * sin_p) - (sin_y * cos_r)) * scale;
    out_mtx->m[1][1] = (cos_y * cos_p) * scale;
    out_mtx->m[1][2] = (((cos_y * cos_r) * sin_p) + (sin_y * sin_r)) * scale;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = (sin_r * cos_p) * scale;
    out_mtx->m[2][1] = (-sin_p) * scale;
    out_mtx->m[2][2] = (cos_p * cos_r) * scale;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = obj->pos.x;
    out_mtx->m[3][1] = obj->pos.y;
    out_mtx->m[3][2] = obj->pos.z;
    out_mtx->m[3][3] = 1.0f;
}

static inline s32 jfgShrinkbeamRaycast(JfgShrinkBeamObj *obj, Vec3f *end_pos, JfgBeamRayHit *out_hit) {
    return trackNearestIntersection((s32)(intptr_t)obj, &obj->pos, end_pos, out_hit, 0, 0);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B08_H */
