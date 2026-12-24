#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B12_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed particle, trigger, line, pointstream, and model-emission structures
 * and zero-cast ABI adapters for:
 *   - src/game/render/particles.c
 *   - src/game/render/particles_ext.c
 *   - src/game/render/particles_helpers.c
 */

#define JFG_PART_KSEG0_WRAP_BASE         0x80000000U
#define JFG_PART_GFX_SETPRIMCOLOR        0xFA000000U
#define JFG_PART_GFX_SETENVCOLOR         0xFB000000U
#define JFG_PART_GFX_MODELDL             0xBF000000U
#define JFG_PART_GFX_DL                  0x06000000U
#define JFG_PART_DL_OFFSET_MASK          0x00FFFFFFU
#define JFG_PART_COLOR_WHITE             0xFFFFFFFFU

#define JFG_PART_FIXED16_INV             (1.0f / 65536.0f)

#define JFG_PART_KIND_SPRITE             2
#define JFG_PART_KIND_MODEL              3
#define JFG_PART_SUBKIND_ROT_POS         4

#define JFG_PART_FLAG_BRIGHTNESS_SCALE   0x00000800
#define JFG_PART_FLAG_EMITTED_STEP       0x00080000

#define JFG_PART_TEX_FLAG_IA2            0x0200
#define JFG_PART_SPR_MODE_DEFAULT        2
#define JFG_PART_SPR_MODE_ALPHA          6
#define JFG_PART_COL_MODE_SWAPPED        2
#define JFG_PART_ALPHA_OPAQUE            0xFF

#define JFG_PART_OBJ_KIND_SPECIAL        0x27
#define JFG_PART_NO_SLOT                 0xFFU
#define JFG_PART_NO_BONE                 (-1)

#define JFG_TRIG_DEF_SPAWN_OFFSET        0x00000001
#define JFG_TRIG_DEF_VEL_DIR             0x00000004
#define JFG_TRIG_DEF_POS_MODE_MASK       0x00000070
#define JFG_TRIG_DEF_POS_ADD_OWNER       0x00000010
#define JFG_TRIG_DEF_POS_MUL_OWNER       0x00000040
#define JFG_TRIG_DEF_FLAG_POINTSTREAM    0x00000400
#define JFG_TRIG_DEF_FLAG_RAND_FRAME     0x00000800
#define JFG_TRIG_DEF_FLAG_LINE           0x00004000

#define JFG_TRIG_RAND_SPAWN_DIST         0x00000001
#define JFG_TRIG_RAND_SPAWN_PITCH        0x00000002
#define JFG_TRIG_RAND_SPAWN_YAW          0x00000004
#define JFG_TRIG_RAND_SPAWN_PY_MASK      0x00000006
#define JFG_TRIG_RAND_SPEED              0x00000010
#define JFG_TRIG_RAND_VEL_PITCH          0x00000020
#define JFG_TRIG_RAND_VEL_YAW            0x00000040
#define JFG_TRIG_RAND_VEL_PY_MASK        0x00000060
#define JFG_TRIG_RAND_VEL_X              0x00000100
#define JFG_TRIG_RAND_VEL_Y              0x00000200
#define JFG_TRIG_RAND_VEL_Z              0x00000400
#define JFG_TRIG_RAND_VEL_AXIS_MASK      0x00000700
#define JFG_TRIG_RAND_PARAM_58           0x00080000

#define JFG_TRIG_INST_FLAG_POINTSTREAM   0x00000400
#define JFG_TRIG_INST_FLAG_LINE          0x00004000
#define JFG_TRIG_INST_FLAG_ACTIVE        0x00008000

#define JFG_STREAM_STATE_FREE            0U
#define JFG_STREAM_STATE_RELEASING       1U
#define JFG_STREAM_STATE_ACTIVE          2U
#define JFG_STREAM_MAX_SAMPLES           8

/* 0x18-byte transform header passed on stack to camPushModelMtx. */
typedef struct JfgPartTransform {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 pad_06;
    f32 scale;
    Vec3f pos;
} JfgPartTransform;

STATIC_ASSERT(sizeof(JfgPartTransform) == 0x18, "JfgPartTransform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgPartTransform, scale) == 0x08, "JfgPartTransform.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTransform, pos) == 0x0C, "JfgPartTransform.pos offset mismatch");

/* Texture descriptor header accessed for sprites and animated particle frames. */
typedef struct JfgPartTexture {
    u8 reserved_00[0x06];
    s16 flags_06;
    u8 ia2_r1;
    u8 ia2_g1;
    u8 ia2_b1;
    u8 ia2_r2;
    u8 ia2_g2;
    u8 ia2_b2;
    u8 reserved_0E[0x04];
    u16 frame_count_packed;
} JfgPartTexture;

STATIC_ASSERT(offsetof(JfgPartTexture, flags_06) == 0x06, "JfgPartTexture.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTexture, ia2_r1) == 0x08, "JfgPartTexture.ia2_r1 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTexture, ia2_b2) == 0x0D, "JfgPartTexture.ia2_b2 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTexture, frame_count_packed) == 0x12, "JfgPartTexture.frame_count_packed offset mismatch");

/* 4-byte bone matrix lookup entry in JfgPartModelDef->bone_mtx_entries. */
typedef struct JfgPartBoneMtxEntry {
    u16 reserved_00;
    u16 mtx_idx;
} JfgPartBoneMtxEntry;

STATIC_ASSERT(sizeof(JfgPartBoneMtxEntry) == 4, "JfgPartBoneMtxEntry must be 4 bytes");

/* Model definition header referenced by JfgPartModelInst->def. */
typedef struct JfgPartModelDef {
    u8 reserved_00[0x30];
    const JfgPartBoneMtxEntry *bone_mtx_entries;
    u8 reserved_34[0x1A];
    s8 has_world_mtx;
    u8 reserved_4F[0x25];
    u32 dl_addr;
} JfgPartModelDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartModelDef, bone_mtx_entries) == 0x30, "JfgPartModelDef.bone_mtx_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgPartModelDef, has_world_mtx) == 0x4E, "JfgPartModelDef.has_world_mtx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartModelDef, dl_addr) == 0x74, "JfgPartModelDef.dl_addr offset mismatch");
#endif

/* Model instance header stored in owner->models[] or particle->resource_ptr. */
typedef struct JfgPartModelInst {
    const JfgPartModelDef *def;
    u32 vtx_addr;
    u8 reserved_08[2];
    s8 hide_or_flag_0A;
    s8 dl_slot_idx;
    u32 reserved_0C;
    u32 slot_addrs[4];
    u8 reserved_20[0x48];
    const Vec3f *bone_positions;
} JfgPartModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartModelInst, vtx_addr) == 0x04, "JfgPartModelInst.vtx_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgPartModelInst, hide_or_flag_0A) == 0x0A, "JfgPartModelInst.hide_or_flag_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgPartModelInst, dl_slot_idx) == 0x0B, "JfgPartModelInst.dl_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartModelInst, slot_addrs) == 0x10, "JfgPartModelInst.slot_addrs offset mismatch");
STATIC_ASSERT(offsetof(JfgPartModelInst, bone_positions) == 0x68, "JfgPartModelInst.bone_positions offset mismatch");
#endif

/* 0x78-byte runtime particle record stored in JfgParticleList->particles. */
typedef struct JfgParticle {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 pad_06;
    f32 scale;
    Vec3f pos;
    u32 pad_18;
    Vec3f vel;
    u32 pad_28;
    s16 kind;
    u8 subkind_2E;
    u8 pad_2F;
    Vec3f spawn_offset;
    f32 param_3C;
    u8 pad_40[0x08];
    OpaquePtr parent_obj;
    OpaquePtr resource_ptr;
    s32 flags_50;
    u8 pad_54[0x10];
    s16 alpha_fixed;
    u8 pad_66[0x09];
    u8 brightness;
    u8 color_mode;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 pad_77;
} JfgParticle;

STATIC_ASSERT(offsetof(JfgParticle, scale) == 0x08, "JfgParticle.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, pos) == 0x0C, "JfgParticle.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, vel) == 0x1C, "JfgParticle.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, kind) == 0x2C, "JfgParticle.kind offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, subkind_2E) == 0x2E, "JfgParticle.subkind_2E offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, spawn_offset) == 0x30, "JfgParticle.spawn_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, param_3C) == 0x3C, "JfgParticle.param_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, parent_obj) == 0x48, "JfgParticle.parent_obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgParticle, resource_ptr) == 0x4C, "JfgParticle.resource_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, flags_50) == 0x50, "JfgParticle.flags_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, alpha_fixed) == 0x64, "JfgParticle.alpha_fixed offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, brightness) == 0x6F, "JfgParticle.brightness offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, color_mode) == 0x70, "JfgParticle.color_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgParticle, b2) == 0x76, "JfgParticle.b2 offset mismatch");
STATIC_ASSERT(sizeof(JfgParticle) == 0x78, "JfgParticle must be 120 bytes");
#endif

/* Particle list container passed to render_helper_25 and render_helper_26. */
typedef struct Wave3bMenuRenderJfgParticleList {
    u8 reserved_00[0x14];
    JfgParticle *particles;
    s32 count;
} Wave3bMenuRenderJfgParticleList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleList, particles) == 0x14, "JfgParticleList.particles offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleList, count) == 0x18, "JfgParticleList.count offset mismatch");
#endif

/* Particle trigger definition table entry pointed to by PartTrigTab[]. */
typedef struct JfgPartTriggerDef {
    s32 flags_00;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    f32 spawn_dist;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 reserved_1A[0x08];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_28[0x08];
    Vec3f base_vel;
    f32 speed;
    s16 emit_interval;
    s16 emit_count;
    u8 reserved_44[0x14];
    f32 param_58;
    s32 rand_flags;
    s32 rand_spawn_dist;
    s16 rand_spawn_pitch;
    s16 rand_spawn_yaw;
    s16 reserved_68;
    s16 rand_vel_pitch;
    s16 rand_vel_yaw;
    s16 reserved_6E;
    s32 rand_speed;
    s32 rand_vel_x;
    s32 rand_vel_y;
    s32 rand_vel_z;
    u8 reserved_80[0x14];
    s32 rand_param_58;
} JfgPartTriggerDef;

STATIC_ASSERT(offsetof(JfgPartTriggerDef, offset_x) == 0x04, "JfgPartTriggerDef.offset_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, spawn_dist) == 0x10, "JfgPartTriggerDef.spawn_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, pos_x) == 0x14, "JfgPartTriggerDef.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rot_x) == 0x22, "JfgPartTriggerDef.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, base_vel) == 0x30, "JfgPartTriggerDef.base_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, speed) == 0x3C, "JfgPartTriggerDef.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, emit_interval) == 0x40, "JfgPartTriggerDef.emit_interval offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, emit_count) == 0x42, "JfgPartTriggerDef.emit_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, param_58) == 0x58, "JfgPartTriggerDef.param_58 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_flags) == 0x5C, "JfgPartTriggerDef.rand_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_spawn_dist) == 0x60, "JfgPartTriggerDef.rand_spawn_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_spawn_pitch) == 0x64, "JfgPartTriggerDef.rand_spawn_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_vel_pitch) == 0x6A, "JfgPartTriggerDef.rand_vel_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_speed) == 0x70, "JfgPartTriggerDef.rand_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_vel_x) == 0x74, "JfgPartTriggerDef.rand_vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerDef, rand_param_58) == 0x94, "JfgPartTriggerDef.rand_param_58 offset mismatch");

/* 0x24-byte per-object trigger slot. */
typedef struct JfgPartTriggerInst {
    const JfgPartTriggerDef *def;
    s32 flags_04;
    s8 state_08;
    s8 state_09;
    s16 part_id;
    s16 timer;
    Vec3s emit_angles;
    Vec3s rot;
    s16 origin_x;
    s16 origin_y;
    s16 origin_z;
    s16 reserved_20;
    u8 sub_slot_idx;
    s8 bone_idx;
} JfgPartTriggerInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartTriggerInst, flags_04) == 0x04, "JfgPartTriggerInst.flags_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, part_id) == 0x0A, "JfgPartTriggerInst.part_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, timer) == 0x0C, "JfgPartTriggerInst.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, emit_angles) == 0x0E, "JfgPartTriggerInst.emit_angles offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, rot) == 0x14, "JfgPartTriggerInst.rot offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, origin_x) == 0x1A, "JfgPartTriggerInst.origin_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, sub_slot_idx) == 0x22, "JfgPartTriggerInst.sub_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTriggerInst, bone_idx) == 0x23, "JfgPartTriggerInst.bone_idx offset mismatch");
STATIC_ASSERT(sizeof(JfgPartTriggerInst) == 0x24, "JfgPartTriggerInst must be 36 bytes");
#endif

/* 0x28-byte child trigger slot in trigdatbuffers[]. */
typedef struct JfgChildTriggerInst {
    JfgPartTriggerInst base;
    u8 in_use;
    u8 reserved_25[3];
} JfgChildTriggerInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgChildTriggerInst, in_use) == 0x24, "JfgChildTriggerInst.in_use offset mismatch");
STATIC_ASSERT(sizeof(JfgChildTriggerInst) == 0x28, "JfgChildTriggerInst must be 40 bytes");
#endif

/* Particle definition header pointed to by PartTab[]. */
typedef struct JfgParticleDef {
    s32 flags_00;
    u8 reserved_04;
    u8 packed_count_05;
    s16 tex_id;
    s16 tex_param_08;
} JfgParticleDef;

STATIC_ASSERT(offsetof(JfgParticleDef, packed_count_05) == 0x05, "JfgParticleDef.packed_count_05 offset mismatch");
STATIC_ASSERT(offsetof(JfgParticleDef, tex_id) == 0x06, "JfgParticleDef.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgParticleDef, tex_param_08) == 0x08, "JfgParticleDef.tex_param_08 offset mismatch");

/* 8-byte pointstream initialization template entry referenced via gEngineDataVar_394[]. */
typedef struct JfgPointStreamInitEntry {
    s32 sample_flags_00;
    f32 param_04;
} JfgPointStreamInitEntry;

STATIC_ASSERT(sizeof(JfgPointStreamInitEntry) == 8, "JfgPointStreamInitEntry must be 8 bytes");

/* 0x0C-byte runtime pointstream sample entry inside JfgPointStream. */
typedef struct JfgPointStreamSample {
    s32 sample_flags_00;
    f32 param_04;
    f32 param_08;
} JfgPointStreamSample;

STATIC_ASSERT(sizeof(JfgPointStreamSample) == 0x0C, "JfgPointStreamSample must be 12 bytes");

/* 0xC0-byte pointstream effect instance in pointstreams[]. */
typedef struct JfgPointStream {
    u8 reserved_00[0x40];
    u32 sample_count;
    JfgPointStreamSample samples[JFG_STREAM_MAX_SAMPLES];
    u8 state;
    u8 reserved_A5[3];
    s32 part_flags;
    s32 trig_flags;
    f32 tex_frame;
    s16 tex_param;
    s16 reserved_B6;
    OpaquePtr tex_ptr;
    OpaquePtr trigger_inst;
} JfgPointStream;

STATIC_ASSERT(offsetof(JfgPointStream, sample_count) == 0x40, "JfgPointStream.sample_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPointStream, samples) == 0x44, "JfgPointStream.samples offset mismatch");
STATIC_ASSERT(offsetof(JfgPointStream, state) == 0xA4, "JfgPointStream.state offset mismatch");
STATIC_ASSERT(offsetof(JfgPointStream, part_flags) == 0xA8, "JfgPointStream.part_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPointStream, tex_frame) == 0xB0, "JfgPointStream.tex_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgPointStream, tex_param) == 0xB4, "JfgPointStream.tex_param offset mismatch");
STATIC_ASSERT(offsetof(JfgPointStream, tex_ptr) == 0xB8, "JfgPointStream.tex_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPointStream, trigger_inst) == 0xBC, "JfgPointStream.trigger_inst offset mismatch");
STATIC_ASSERT(sizeof(JfgPointStream) == 0xC0, "JfgPointStream must be 192 bytes");
#endif

/* 0x148-byte line effect instance in lines[]. */
typedef struct JfgLineEffect {
    u8 reserved_00[0x124];
    u8 state;
    u8 reserved_125[3];
    OpaquePtr tex_ptr;
    const JfgPartTriggerDef *trig_def;
    s32 line_state_130;
    s32 reserved_134;
    s32 part_flags;
    s32 trig_flags;
    f32 tex_frame;
    s16 tex_param;
    s16 reserved_146;
} JfgLineEffect;

STATIC_ASSERT(offsetof(JfgLineEffect, state) == 0x124, "JfgLineEffect.state offset mismatch");
STATIC_ASSERT(offsetof(JfgLineEffect, tex_ptr) == 0x128, "JfgLineEffect.tex_ptr offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLineEffect, trig_def) == 0x12C, "JfgLineEffect.trig_def offset mismatch");
STATIC_ASSERT(offsetof(JfgLineEffect, line_state_130) == 0x130, "JfgLineEffect.line_state_130 offset mismatch");
STATIC_ASSERT(offsetof(JfgLineEffect, part_flags) == 0x138, "JfgLineEffect.part_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgLineEffect, tex_frame) == 0x140, "JfgLineEffect.tex_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgLineEffect, tex_param) == 0x144, "JfgLineEffect.tex_param offset mismatch");
STATIC_ASSERT(sizeof(JfgLineEffect) == 0x148, "JfgLineEffect must be 328 bytes");
#endif

/* 6-byte model-part particle emission descriptor in type_info->model_emits. */
typedef struct JfgPartModelEmitEntry {
    s16 trig_type;
    s16 part_id;
    s16 tex_id;
} JfgPartModelEmitEntry;

STATIC_ASSERT(sizeof(JfgPartModelEmitEntry) == 6, "JfgPartModelEmitEntry must be 6 bytes");

/* Object type definition header referenced by JfgPartObject->type_info (+0x40). */
typedef struct JfgPartObjTypeInfo {
    u8 reserved_00[0x1C];
    s16 kind_1C;
    s8 has_models_1E;
    u8 reserved_1F[0x03];
    s8 trigger_count;
    u8 reserved_23[0x8D];
    const JfgPartModelEmitEntry *model_emits;
} JfgPartObjTypeInfo;

STATIC_ASSERT(offsetof(JfgPartObjTypeInfo, kind_1C) == 0x1C, "JfgPartObjTypeInfo.kind_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObjTypeInfo, has_models_1E) == 0x1E, "JfgPartObjTypeInfo.has_models_1E offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObjTypeInfo, trigger_count) == 0x22, "JfgPartObjTypeInfo.trigger_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObjTypeInfo, model_emits) == 0xB0, "JfgPartObjTypeInfo.model_emits offset mismatch");

/* Alternate sub-info descriptor pointed to by state_68->alt_info (+0x20). */
typedef struct JfgPartObjAltInfo {
    u8 reserved_00[0x30];
    u8 trigger_count_30;
} JfgPartObjAltInfo;

STATIC_ASSERT(offsetof(JfgPartObjAltInfo, trigger_count_30) == 0x30, "JfgPartObjAltInfo.trigger_count_30 offset mismatch");

/* Special object state block pointed to by JfgPartObject->state_68 (+0x68). */
typedef struct JfgPartObjAltState {
    u8 reserved_00[0x20];
    const JfgPartObjAltInfo *alt_info;
} JfgPartObjAltState;

STATIC_ASSERT(offsetof(JfgPartObjAltState, alt_info) == 0x20, "JfgPartObjAltState.alt_info offset mismatch");

/* Full-featured object layout used by particle triggers and emitters. */
typedef struct JfgPartObject {
    Vec3s rot;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 status_18;
    u8 flags_19;
    s16 active_trigger_count;
    Vec3f vel;
    u8 reserved_28[0x12];
    s8 model_slot_idx;
    u8 reserved_3B[0x05];
    const JfgPartObjTypeInfo *type_info;
    u8 reserved_44[0x04];
    s16 obj_type;
    u8 reserved_4A[0x1E];
    const JfgPartObjAltState *state_68;
    JfgPartModelInst *const *models;
    JfgPartTriggerInst *triggers;
    u8 reserved_74[0x0C];
    JfgPartTriggerInst *model_triggers;
    u32 active_trigger_mask;
    u8 reserved_88[0x09];
    u8 model_trigger_count;
} JfgPartObject;

STATIC_ASSERT(offsetof(JfgPartObject, scale) == 0x08, "JfgPartObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, pos) == 0x0C, "JfgPartObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, active_trigger_count) == 0x1A, "JfgPartObject.active_trigger_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, vel) == 0x1C, "JfgPartObject.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, model_slot_idx) == 0x3A, "JfgPartObject.model_slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, type_info) == 0x40, "JfgPartObject.type_info offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartObject, obj_type) == 0x48, "JfgPartObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, state_68) == 0x68, "JfgPartObject.state_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, models) == 0x6C, "JfgPartObject.models offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, triggers) == 0x70, "JfgPartObject.triggers offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, model_triggers) == 0x80, "JfgPartObject.model_triggers offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, active_trigger_mask) == 0x84, "JfgPartObject.active_trigger_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgPartObject, model_trigger_count) == 0x91, "JfgPartObject.model_trigger_count offset mismatch");
#endif

/* Real 4-argument pointListRPY implementation from camera_spline_7_ops.c (omitted in game_api.h). */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Inline ABI adapters (keeps .c files completely free of pointer casts). */
static inline void jfgPartEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline s32 jfgPartPtrAsS32(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 *jfgPartS32AsS32Ptr(s32 addr) {
    return (s32 *)(uintptr_t)(u32)addr;
}

static inline BytePtr *jfgPartS32AsBytePtrPtr(s32 addr) {
    return (BytePtr *)(uintptr_t)(u32)addr;
}

static inline f32 jfgPartOpaqueBitsAsF32(OpaquePtr raw) {
    u32 bits = (u32)(uintptr_t)raw;
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline const JfgMtx44Cols *jfgPartWordAsMtxArray(u32 addr) {
    return (const JfgMtx44Cols *)(uintptr_t)addr;
}

static inline const Vec3s *jfgPartObjRotAngles(OpaquePtr obj_raw) {
    const JfgPartObject *obj = obj_raw;
    return &obj->rot;
}

static inline const JfgPartTriggerDef *const *jfgPartTriggerDefTable(void) {
    OpaquePtr raw = PartTrigTab;
    return (const JfgPartTriggerDef *const *)raw;
}

static inline JfgParticleDef *const *jfgPartDefTable(void) {
    OpaquePtr raw = PartTab;
    return (JfgParticleDef *const *)raw;
}

static inline JfgChildTriggerInst *jfgPartChildTriggerSlots(void) {
    OpaquePtr raw = trigdatbuffers;
    return (JfgChildTriggerInst *)raw;
}

static inline JfgPointStream *jfgPartPointStreams(void) {
    OpaquePtr raw = pointstreams;
    return (JfgPointStream *)raw;
}

static inline JfgLineEffect *jfgPartLines(void) {
    OpaquePtr raw = lines;
    return (JfgLineEffect *)raw;
}

static inline const JfgPointStreamInitEntry *const *jfgPartPointStreamInitTable(void) {
    const void *raw = &gEngineDataVar_394;
    return (const JfgPointStreamInitEntry *const *)raw;
}

static inline s32 *jfgPartDefAsS32Ptr(JfgParticleDef *def) {
    return (s32 *)(void *)def;
}

static inline s32 *jfgPartTrigDefAsS32Ptr(const JfgPartTriggerDef *def) {
    return (s32 *)(void *)def;
}

static inline JfgParticleDef *jfgPartS32PtrAsPartDef(s32 *raw) {
    return (JfgParticleDef *)(void *)raw;
}

static inline const JfgPartTriggerDef *jfgPartS32PtrAsTrigDef(const s32 *raw) {
    return (const JfgPartTriggerDef *)(const void *)raw;
}

static inline OpaquePtr jfgPartMtxElemOpaque(const JfgMtx44Cols *mtx) {
    return (OpaquePtr)(void *)mtx;
}

static inline s32 jfgPartIsStreamReverseMode(s32 part_flags) {
    /* Binary checks (part_flags & 1) == 2 (always false); preserve exact runtime behavior. */
    (void)part_flags;
    return 0;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B12_H */
