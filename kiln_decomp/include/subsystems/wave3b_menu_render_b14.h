#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B14_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B14_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/render/rdp_state_ops.c
 *   - src/game/render/shadows.c
 *   - src/game/render/shadows_ext.c
 */

/* KSEG0 -> Segment-0 wrap constant (0x80xxxxxx + 0x80000000 == 0x00xxxxxx on 32-bit N64). */
#define JFG_RENDER_KSEG0_WRAP_BASE      0x80000000U

/* Fast3D / Rareware display-list opcodes and vertex-buffer constants. */
#define JFG_DL_CMD_VTX                  0x04000000U
#define JFG_DL_CMD_TRI                  0x05000000U
#define JFG_DL_CMD_RDPPIPESYNC          0xE7000000U
#define JFG_TEX_DP_DEFAULT_FLAGS        0x12

/* Environment-mapping and sprite-animation constants. */
#define JFG_ENVIRO_FLAG_USE_X_FOR_S     0x8000U
#define JFG_ENVIRO_FLAG_USE_Z_FOR_T     0x4000U
#define JFG_ENVIRO_SHIFT_MASK           0x7FU
#define JFG_ENVIRO_SHIFT_BASE           0x10U
#define JFG_ENVIRO_BIAS_BASE            0x20U
#define JFG_ENVIRO_DIR_FIXED_SHIFT      13
#define JFG_ENVIRO_VTX_MORE_BIT         0x01

#define JFG_SPRANIM_MIN_SPEED_BYTE      10.0f
#define JFG_SPRANIM_SPEED_DIVISOR       64.0f
#define JFG_SPRANIM_DEFAULT_MODE        9

/* Particle system list IDs, capacity limits, and bitflags. */
#define JFG_PART_LIST_MAX_TYPES         5
#define JFG_PART_LIST_NONE              5
#define JFG_PART_LIST_TEX_0             0
#define JFG_PART_LIST_TEX_1             1
#define JFG_PART_LIST_SPRITE            2
#define JFG_PART_LIST_MODEL             3
#define JFG_PART_LIST_NO_ASSET          4
#define JFG_PART_TYPE_STREAM            4
#define JFG_PART_STREAM_MAX_POINTS      15
#define JFG_PART_MAX_RING_POINTS        8

#define JFG_PART_TYPE_FLAG_ALPHA_PTR    0x00000800U
#define JFG_PART_TYPE_FLAG_PALETTE      0x00000400U
#define JFG_PART_TYPE_FLAG_TEX_EXTRA    0x00040000U
#define JFG_PART_TYPE_FLAG_NEG_GRAV     0x00000080U
#define JFG_PART_TYPE_FLAG_FLIP_1000    0x00001000U
#define JFG_PART_TYPE_FLAG_TEX_BIT0     0x00000001U

#define JFG_PART_DEF_FLAG_STEP_A        0x00000002U
#define JFG_PART_DEF_FLAG_STEP_B        0x00000008U
#define JFG_PART_DEF_FLAG_ABS_POS       0x00000080U
#define JFG_PART_DEF_FLAG_RND_FRAME     0x00000800U
#define JFG_PART_DEF_FLAG_VEL_SCALE     0x00001000U
#define JFG_PART_DEF_FLAG_EXTRA_200000  0x00010000U

#define JFG_PART_JITTER_POS_X           0x00000800U
#define JFG_PART_JITTER_POS_Y           0x00001000U
#define JFG_PART_JITTER_POS_Z           0x00002000U
#define JFG_PART_JITTER_POS_MASK        0x00003800U
#define JFG_PART_JITTER_ROT_X           0x00004000U
#define JFG_PART_JITTER_ROT_Y           0x00008000U
#define JFG_PART_JITTER_ROT_Z           0x00010000U
#define JFG_PART_JITTER_ROT_MASK        0x0001C000U
#define JFG_PART_JITTER_SCALE_X         0x00020000U
#define JFG_PART_JITTER_SCALE_Y         0x00040000U
#define JFG_PART_JITTER_COL_R           0x00100000U
#define JFG_PART_JITTER_COL_G           0x00200000U
#define JFG_PART_JITTER_COL_B           0x00400000U
#define JFG_PART_JITTER_COL_MASK        0x00F00000U

#define JFG_PART_FIXED16_INV            0.000015258789f
#define JFG_PART_TEX_FLAG_ALPHA_MOD     0x0004
#define JFG_PART_OBJ_FLAG_BIT2          0x0004U
#define JFG_PART_OBJ_FLAG_BIT3          0x0008U
#define JFG_PART_INIT_STATE_VAL         8

/* Signed-byte 3D direction/normal vector used by environment mapping. */
typedef struct JfgVec3s8 {
    s8 x;
    s8 y;
    s8 z;
} JfgVec3s8;
STATIC_ASSERT(sizeof(JfgVec3s8) == 3, "JfgVec3s8 must be 3 bytes");

/* Sprite animation init parameter slice (obj setup record). */
typedef struct JfgSpriteAnimDef {
    u8 pad_00[0x0A];
    u8 anim_param_byte;
    u8 speed_scale_byte;
    u8 initial_frame;
} JfgSpriteAnimDef;
STATIC_ASSERT(offsetof(JfgSpriteAnimDef, anim_param_byte) == 0x0A, "JfgSpriteAnimDef.anim_param_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimDef, speed_scale_byte) == 0x0B, "JfgSpriteAnimDef.speed_scale_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimDef, initial_frame) == 0x0C, "JfgSpriteAnimDef.initial_frame offset mismatch");

/* Texture-scroll runtime accumulator state at obj->texscroll_state (+0x68). */
typedef struct JfgTexScrollState {
    s16 tex_id;
    s16 pad_02;
    s16 step_u;
    s16 step_v;
    s16 accum_u;
    s16 accum_v;
} JfgTexScrollState;
STATIC_ASSERT(sizeof(JfgTexScrollState) == 0x0C, "JfgTexScrollState must be 12 bytes");
STATIC_ASSERT(offsetof(JfgTexScrollState, step_u) == 0x04, "JfgTexScrollState.step_u offset mismatch");
STATIC_ASSERT(offsetof(JfgTexScrollState, accum_u) == 0x08, "JfgTexScrollState.accum_u offset mismatch");
STATIC_ASSERT(offsetof(JfgTexScrollState, accum_v) == 0x0A, "JfgTexScrollState.accum_v offset mismatch");

/* Object slice used by spranim*, sprasji*, skyControl, and texscrollControl. */
typedef struct JfgSpriteAnimObj {
    Vec3s rot;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 pad_18[0x10];
    f32 anim_frame;
    u8 pad_2C[0x14];
    const f32 *base_scale_ptr;
    u8 pad_44[0x24];
    JfgTexScrollState *texscroll_state;
    BytePtr *sprite_slot;
    u8 pad_70[0x18];
    s32 anim_param_or_sky_id;
    s32 trigger_radius;
} JfgSpriteAnimObj;
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, scale) == 0x08, "JfgSpriteAnimObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, pos) == 0x0C, "JfgSpriteAnimObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, anim_frame) == 0x28, "JfgSpriteAnimObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, base_scale_ptr) == 0x40, "JfgSpriteAnimObj.base_scale_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, texscroll_state) == 0x68, "JfgSpriteAnimObj.texscroll_state offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, sprite_slot) == 0x6C, "JfgSpriteAnimObj.sprite_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, anim_param_or_sky_id) == 0x88, "JfgSpriteAnimObj.anim_param_or_sky_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSpriteAnimObj, trigger_radius) == 0x8C, "JfgSpriteAnimObj.trigger_radius offset mismatch");
#endif

/* Particle texture and sprite header slices. */
typedef struct JfgParticleTexture {
    u8 pad_00[0x06];
    s16 flags_06;
} JfgParticleTexture;
STATIC_ASSERT(offsetof(JfgParticleTexture, flags_06) == 0x06, "JfgParticleTexture.flags_06 offset mismatch");

typedef struct JfgParticleSprite {
    u8 frame_count;
    u8 pad_01[0x0F];
    JfgParticleTexture **frames;
} JfgParticleSprite;
STATIC_ASSERT(offsetof(JfgParticleSprite, frame_count) == 0x00, "JfgParticleSprite.frame_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgParticleSprite, frames) == 0x10, "JfgParticleSprite.frames offset mismatch");
#endif

/* Particle type definition entry stored in PartTab[]. */
typedef struct JfgPartTypeEntry {
    u32 flags_00;
    u8 type_and_subtype;
    u8 pad_05;
    s16 default_tex_id;
    s16 byte_val_08;
    s16 base_life;
    s16 life_jitter;
    u8 alpha_start;
    u8 alpha_end;
    s16 color_delay;
    s16 color_rate;
    f32 base_scale;
    u8 blend_mode;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 end_r;
    u8 end_g;
    u8 end_b;
    u8 priority;
    s32 *palette_ptr;
    u8 pad_24[2];
    u8 aux_param_b;
    u8 aux_param_a;
} JfgPartTypeEntry;
STATIC_ASSERT(offsetof(JfgPartTypeEntry, type_and_subtype) == 0x04, "JfgPartTypeEntry.type_and_subtype offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTypeEntry, default_tex_id) == 0x06, "JfgPartTypeEntry.default_tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTypeEntry, base_scale) == 0x14, "JfgPartTypeEntry.base_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTypeEntry, palette_ptr) == 0x20, "JfgPartTypeEntry.palette_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPartTypeEntry) == 0x28, "JfgPartTypeEntry must be 40 bytes");
#endif

/* Particle owner object slice passed to render_helper_36 / render_helper_47 / render_helper_48. */
typedef struct JfgParticleOwnerObj {
    Vec3s rot;
    u8 pad_06[6];
    Vec3f pos;
    u8 pad_18[4];
    Vec3f vel;
    u8 pad_28[0x2C];
    const f32 *alpha_ptr;
    u8 pad_58[0x4A];
    s8 emit_flag_A2;
} JfgParticleOwnerObj;
STATIC_ASSERT(offsetof(JfgParticleOwnerObj, pos) == 0x0C, "JfgParticleOwnerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgParticleOwnerObj, vel) == 0x1C, "JfgParticleOwnerObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgParticleOwnerObj, alpha_ptr) == 0x54, "JfgParticleOwnerObj.alpha_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgParticleOwnerObj, emit_flag_A2) == 0xA2, "JfgParticleOwnerObj.emit_flag_A2 offset mismatch");
#endif

/* Particle emitter template definition at emitter->def (+0x00). */
typedef struct JfgPartEmitterDef {
    u32 flags_00;
    u8 pad_04[0x14];
    s16 step_delta_z_a;
    s16 step_period_a;
    s16 step_delta_x_a;
    s16 step_delta_y_a;
    u8 pad_20[8];
    s16 step_period_b;
    s16 step_delta_x_b;
    s16 step_delta_y_b;
    s16 step_delta_z_b;
    u8 pad_30[0x14];
    Vec3s spawn_pos;
    Vec3s spawn_rot;
    f32 scale_x;
    f32 scale_y;
    u32 pad_58;
    u32 jitter_flags;
    u8 pad_60[0x20];
    Vec3s pos_jitter;
    Vec3s rot_jitter;
    s32 scale_x_jitter;
    s32 scale_y_jitter;
    u32 pad_94;
    u8 color_r_jitter;
    u8 color_g_jitter;
    u8 color_b_jitter;
    u8 pad_9B;
} JfgPartEmitterDef;
STATIC_ASSERT(offsetof(JfgPartEmitterDef, step_period_a) == 0x1A, "JfgPartEmitterDef.step_period_a offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitterDef, step_period_b) == 0x28, "JfgPartEmitterDef.step_period_b offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitterDef, spawn_pos) == 0x44, "JfgPartEmitterDef.spawn_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitterDef, scale_x) == 0x50, "JfgPartEmitterDef.scale_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitterDef, jitter_flags) == 0x5C, "JfgPartEmitterDef.jitter_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitterDef, pos_jitter) == 0x80, "JfgPartEmitterDef.pos_jitter offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitterDef, color_r_jitter) == 0x98, "JfgPartEmitterDef.color_r_jitter offset mismatch");

/* Active particle emitter instance. */
typedef struct JfgPartEmitter {
    JfgPartEmitterDef *def;
    u8 pad_04[4];
    u8 step_counter_a;
    u8 step_counter_b;
    s16 part_id;
    u16 pad_0C;
    Vec3s offset_a;
    Vec3s offset_b;
    u8 pad_1A[8];
    u8 stream_idx;
    u8 pad_23;
} JfgPartEmitter;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartEmitter, step_counter_a) == 0x08, "JfgPartEmitter.step_counter_a offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitter, part_id) == 0x0A, "JfgPartEmitter.part_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitter, offset_a) == 0x0E, "JfgPartEmitter.offset_a offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitter, offset_b) == 0x14, "JfgPartEmitter.offset_b offset mismatch");
STATIC_ASSERT(offsetof(JfgPartEmitter, stream_idx) == 0x22, "JfgPartEmitter.stream_idx offset mismatch");
#endif

/* Live particle instance (0x78 bytes on 32-bit N64). */
typedef struct Wave3bMenuRenderJfgParticle {
    Vec3s rot;
    u16 flags_06;
    f32 scale_x;
    Vec3f pos;
    f32 scale_rate;
    Vec3f vel;
    f32 anim_frame;
    s16 list_type;
    u8 sub_type;
    u8 part_state_2F;
    Vec3f local_pos;
    f32 speed_or_dist;
    f32 gravity;
    s32 *palette_ptr;
    JfgParticleOwnerObj *owner;
    OpaquePtr asset_ptr;
    u32 flags_50;
    s32 state_54;
    OpaquePtr extra_58;
    s16 life;
    Vec3s rot_vel;
    s16 alpha_fp8;
    s16 alpha_step;
    s16 color_delay;
    s16 color_idx;
    s16 color_rate;
    u8 priority;
    s8 alpha_scale;
    u8 blend_mode;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 end_r;
    u8 end_g;
    u8 end_b;
    s8 part_param_77;
} Wave3bMenuRenderJfgParticle;
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, scale_x) == 0x08, "JfgParticle.scale_x offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, pos) == 0x0C, "JfgParticle.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, vel) == 0x1C, "JfgParticle.vel offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, anim_frame) == 0x28, "JfgParticle.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, list_type) == 0x2C, "JfgParticle.list_type offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, local_pos) == 0x30, "JfgParticle.local_pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, owner) == 0x48, "JfgParticle.owner offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, flags_50) == 0x50, "JfgParticle.flags_50 offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, life) == 0x5C, "JfgParticle.life offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticle, color_r) == 0x71, "JfgParticle.color_r offset mismatch");
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgParticle) == 0x78, "JfgParticle must be 120 bytes");
#endif

/* Particle free-list pool descriptor stored in partlists[0..4]. */
typedef struct Wave3bMenuRenderJfgParticleListV2 {
    u8 pad_00[0x14];
    Wave3bMenuRenderJfgParticle *items;
    s32 max_count;
    s32 active_count;
    s32 *free_bitmap;
    s32 last_word_idx;
    s32 overflow_logged;
} Wave3bMenuRenderJfgParticleListV2;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleListV2, items) == 0x14, "JfgParticleList.items offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleListV2, max_count) == 0x18, "JfgParticleList.max_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleListV2, active_count) == 0x1C, "JfgParticleList.active_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleListV2, free_bitmap) == 0x20, "JfgParticleList.free_bitmap offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleListV2, last_word_idx) == 0x24, "JfgParticleList.last_word_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleListV2, overflow_logged) == 0x28, "JfgParticleList.overflow_logged offset mismatch");
#endif

/* 10-byte Rareware stream vertex (3x s16 position + 4x u8 RGBA). */
typedef struct JfgStreamVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgStreamVtx;
STATIC_ASSERT(sizeof(JfgStreamVtx) == 10, "JfgStreamVtx must be 10 bytes");

/* Double-buffered polygon strip address pair stored in pointpolys[]. */
typedef struct JfgPointPolyPair {
    u32 even_tris;
    u32 odd_tris;
} JfgPointPolyPair;
STATIC_ASSERT(sizeof(JfgPointPolyPair) == 8, "JfgPointPolyPair must be 8 bytes");

/* Active ribbon / point-stream descriptor (0xC0 bytes on 32-bit N64). */
typedef struct Wave3bMenuRenderJfgPointStream {
    Wave3bMenuRenderJfgParticle *particles[JFG_PART_STREAM_MAX_POINTS];
    s32 active_count;
    s32 point_count;
    Vec3f ring_offsets[JFG_PART_MAX_RING_POINTS];
    u8 active;
    u8 pad_A5[0x0B];
    f32 tex_scale;
    s32 pad_B4;
    OpaquePtr tex_ptr;
    s32 pad_BC;
} Wave3bMenuRenderJfgPointStream;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPointStream, active_count) == 0x3C, "JfgPointStream.active_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPointStream, point_count) == 0x40, "JfgPointStream.point_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPointStream, ring_offsets) == 0x44, "JfgPointStream.ring_offsets offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPointStream, active) == 0xA4, "JfgPointStream.active offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPointStream, tex_scale) == 0xB0, "JfgPointStream.tex_scale offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPointStream, tex_ptr) == 0xB8, "JfgPointStream.tex_ptr offset mismatch");
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgPointStream) == 0xC0, "JfgPointStream must be 192 bytes");
#endif

/* Line-trail particle node referenced by JfgLineStream. */
typedef struct JfgLineNode {
    Vec3s start_pos;
    Vec3s end_pos;
    u16 pad_0C;
    u8 alpha;
    u8 pad_0F[9];
    u8 r;
    u8 g;
    u8 b;
    u8 pad_1B;
} JfgLineNode;
STATIC_ASSERT(offsetof(JfgLineNode, start_pos) == 0x00, "JfgLineNode.start_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLineNode, end_pos) == 0x06, "JfgLineNode.end_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLineNode, alpha) == 0x0E, "JfgLineNode.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgLineNode, r) == 0x18, "JfgLineNode.r offset mismatch");

/* Active line-trail stream descriptor (0x148 bytes on 32-bit N64). */
typedef struct JfgLineStream {
    s32 particle_count;
    JfgLineNode *nodes[72];
    u8 active;
    u8 pad_125[3];
    OpaquePtr tex_ptr;
    u8 pad_12C[0x14];
    f32 tex_scale;
    s32 pad_144;
} JfgLineStream;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLineStream, nodes) == 0x04, "JfgLineStream.nodes offset mismatch");
STATIC_ASSERT(offsetof(JfgLineStream, active) == 0x124, "JfgLineStream.active offset mismatch");
STATIC_ASSERT(offsetof(JfgLineStream, tex_ptr) == 0x128, "JfgLineStream.tex_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgLineStream, tex_scale) == 0x140, "JfgLineStream.tex_scale offset mismatch");
STATIC_ASSERT(sizeof(JfgLineStream) == 0x148, "JfgLineStream must be 328 bytes");
#endif

/* 4-argument point-list RPY transform defined in src/game/camera/camera_spline_7_ops.c. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Zero-cast ABI adapters for environment mapping, sprite control, and particles. */
static inline u16 jfgReadEnviroU16(const u8 *ptr, s32 byte_offset) {
    u16 value = 0;
    memcpy(&value, ptr + byte_offset, sizeof(value));
    return value;
}

static inline s16 jfgReadEnviroS16(const u8 *ptr, s32 byte_offset) {
    s16 value = 0;
    memcpy(&value, ptr + byte_offset, sizeof(value));
    return value;
}

static inline const JfgVec3s8 *jfgAddrToVec3s8(s32 addr) {
    return (const JfgVec3s8 *)(uintptr_t)(u32)addr;
}

static inline void jfgWritePackedTexCoord(s32 base_addr, s32 offset, u32 packed_st) {
    u32 *target = (u32 *)(uintptr_t)(u32)(base_addr + offset);
    *target = packed_st;
}

static inline s32 jfgHitPlayerAtPos(f32 x, f32 y, f32 z, f32 radius, s32 *out_hit) {
    return hitPlayer(x, y, z, radius, 0, (s32)(uintptr_t)out_hit);
}

static inline JfgPartTypeEntry *jfgGetPartTypeEntry(s16 part_id) {
    OpaquePtr raw = PartTab;
    JfgPartTypeEntry *const *table = raw;
    return table[part_id];
}

static inline Wave3bMenuRenderJfgParticleListV2 *jfgGetParticleList(s16 list_idx) {
    OpaquePtr raw = &partlists;
    Wave3bMenuRenderJfgParticleListV2 *const *lists = raw;
    return lists[list_idx];
}

static inline f32 jfgGetParticleGravity(u32 flags) {
    OpaquePtr raw = &gEngineDataVar_390;
    const f32 *gravity_table = raw;
    return gravity_table[(flags >> 4) & 7U];
}

static inline const JfgPointPolyPair *jfgGetPointPolyPair(s32 point_count) {
    OpaquePtr raw = &pointpolys;
    const JfgPointPolyPair *pairs = raw;
    return &pairs[point_count - 2];
}

static inline Wave3bMenuRenderJfgPointStream *jfgGetPointStreamsBase(void) {
    OpaquePtr raw = pointstreams;
    return raw;
}

static inline JfgLineStream *jfgGetLineStreamsBase(void) {
    OpaquePtr raw = lines;
    return raw;
}

static inline BytePtr *jfgPointStreamToArg(Wave3bMenuRenderJfgPointStream *stream) {
    OpaquePtr raw = stream;
    return raw;
}

static inline JfgGfxCommand *jfgBytePtrToGfxCmd(BytePtr ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline BytePtr jfgGfxCmdToBytePtr(JfgGfxCommand *cmd) {
    OpaquePtr raw = cmd;
    return raw;
}

static inline JfgStreamVtx *jfgBytePtrToStreamVtx(BytePtr ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline BytePtr jfgStreamVtxToBytePtr(JfgStreamVtx *vtx) {
    OpaquePtr raw = vtx;
    return raw;
}

static inline u32 jfgRenderToSegment0Addr(const void *ptr) {
    return ((u32)(uintptr_t)ptr) + JFG_RENDER_KSEG0_WRAP_BASE;
}

static inline u32 jfgGetLineTriListSeg0Addr(void) {
    /* Static line triangle-strip table immediately follows gEngineDataVar_393. */
    const u8 *table_addr = &gEngineDataVar_393 + 8;
    return jfgRenderToSegment0Addr(table_addr);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B14_H */
