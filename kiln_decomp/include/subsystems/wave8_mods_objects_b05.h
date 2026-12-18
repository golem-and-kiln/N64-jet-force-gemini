#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B05_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B05_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_13.c and
 * src/game/modules/objects/mod_objects_13_ext.c (batch wave8_mods_objects_b05).
 */

/* Torch fire procedural IA88 texture constants. */
#define JFG_TORCH_FIRE_SEED_MARGIN_ROWS     6
#define JFG_TORCH_FIRE_SEED_MARGIN_COLS     6
#define JFG_TORCH_FIRE_SEED_EDGE_PAD        3
#define JFG_TORCH_FIRE_EDGE_FALLOFF_SHIFT   4
#define JFG_TORCH_FIRE_MAX_INTENSITY        0xFF
#define JFG_TORCH_FIRE_PERTURB_RANGE        0x60
#define JFG_TORCH_FIRE_DECAY_THRESHOLD      0xAA
#define JFG_TORCH_FIRE_LOWER_ROWS           5
#define JFG_TORCH_FIRE_ALPHA_NIBBLE_SHIFT   4
#define JFG_TORCH_FIRE_INTENSITY_BIAS       0x34
#define JFG_TORCH_FIRE_BYTE_MAX             0xFF
#define JFG_TORCH_FIRE_TMEM_SWAP_OFFSET     2

/* Butterfly search constants. */
#define JFG_BUTTERFLY_TARGET_OBJ_TYPE       0x32

/* Doppler point audio constants. */
#define JFG_DOPPLER_SPEED_SCALE             3.0f
#define JFG_DOPPLER_SPEED_CLAMP             15.0f
#define JFG_DOPPLER_SOUND_SPEED             70.0f
#define JFG_DOPPLER_SMOOTH_FACTOR           0.5f
#define JFG_DOPPLER_MIN_PITCH_OFFSET        (-0.8f)
#define JFG_DOPPLER_PITCH_PCT_OFFSET        1.0f
#define JFG_DOPPLER_PITCH_PCT_SCALE         100.0f
#define JFG_DOPPLER_PITCH_OVERFLOW_BYTE     0xFFU
#define JFG_DOPPLER_PITCH_BYTE_MASK         0xFFU
#define JFG_DOPPLER_SFX_PRIORITY            1U

/* Vertex lookup & electrocution constants. */
#define JFG_VTX_BATCH_FLAG_SKIP             0x400
#define JFG_VTX_TRI_CORNERS                 3
#define JFG_ELECTRO_SKIP_OBJ_TYPE           0x18
#define JFG_ELECTRO_DESTRUCT_TICKS          2
#define JFG_ELECTRO_ARC_COUNT               6
#define JFG_ELECTRO_REFRESH_MIN_TICKS       5
#define JFG_ELECTRO_REFRESH_MAX_TICKS       0x12

/* Firework initialization constants. */
#define JFG_FIREWORK_PHASE_ASCENT           0U
#define JFG_FIREWORK_TIME_NUMERATOR         60
#define JFG_FIREWORK_TIME_DENOMINATOR       100
#define JFG_FIREWORK_PRESET_MASK            3U

/* Procedural fire texture header followed by IA88 texels at +0x20. */
typedef struct JfgB05TorchTexHeader {
    u8 width;                       /* 0x00 */
    u8 height;                      /* 0x01 */
    u8 pad_02[0x1E];                /* 0x02..0x1F */
    s16 pixels[1];                  /* 0x20 */
} JfgB05TorchTexHeader;

STATIC_ASSERT(offsetof(JfgB05TorchTexHeader, width) == 0x00, "JfgB05TorchTexHeader.width mismatch");
STATIC_ASSERT(offsetof(JfgB05TorchTexHeader, height) == 0x01, "JfgB05TorchTexHeader.height mismatch");
STATIC_ASSERT(offsetof(JfgB05TorchTexHeader, pixels) == 0x20, "JfgB05TorchTexHeader.pixels mismatch");

/* Camera header slice returned by camGetPtr(). */
typedef struct JfgB05Camera {
    u8 pad_00[0x0C];                /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
} JfgB05Camera;

STATIC_ASSERT(offsetof(JfgB05Camera, pos) == 0x0C, "JfgB05Camera.pos mismatch");

/* Model vertex record (stride 0x0A bytes). */
typedef struct JfgB05ModelVtx {
    s16 x;                          /* 0x00 */
    s16 y;                          /* 0x02 */
    s16 z;                          /* 0x04 */
    u8 attr_06[0x04];               /* 0x06..0x09 */
} JfgB05ModelVtx;

STATIC_ASSERT(sizeof(JfgB05ModelVtx) == 0x0A, "JfgB05ModelVtx must be 10 bytes");

/* Model triangle record (stride 0x10 bytes). */
typedef struct JfgB05ModelTri {
    u8 flags_00;                    /* 0x00 */
    u8 vtx_indices[3];              /* 0x01..0x03 */
    s16 uv[6];                      /* 0x04..0x0F */
} JfgB05ModelTri;

STATIC_ASSERT(sizeof(JfgB05ModelTri) == 0x10, "JfgB05ModelTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB05ModelTri, vtx_indices) == 0x01, "JfgB05ModelTri.vtx_indices mismatch");

/* Model batch record (stride 0x10 bytes; next batch's tri_start marks end). */
typedef struct JfgB05ModelBatch {
    u8 tex_idx;                     /* 0x00 */
    s8 bone_idx[3];                 /* 0x01..0x03 */
    s8 vtx_thresh0;                 /* 0x04 */
    s8 vtx_thresh1;                 /* 0x05 */
    s16 base_vtx_idx;               /* 0x06 */
    s16 tri_start;                  /* 0x08 */
    u16 pad_0A;                     /* 0x0A..0x0B */
    s32 flags;                      /* 0x0C */
} JfgB05ModelBatch;

STATIC_ASSERT(sizeof(JfgB05ModelBatch) == 0x10, "JfgB05ModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB05ModelBatch, bone_idx) == 0x01, "JfgB05ModelBatch.bone_idx mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelBatch, vtx_thresh0) == 0x04, "JfgB05ModelBatch.vtx_thresh0 mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelBatch, base_vtx_idx) == 0x06, "JfgB05ModelBatch.base_vtx_idx mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelBatch, tri_start) == 0x08, "JfgB05ModelBatch.tri_start mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelBatch, flags) == 0x0C, "JfgB05ModelBatch.flags mismatch");

/* Model geometry definition pointed to by JfgB05ModelPart::model. */
typedef struct JfgB05ModelData {
    u8 pad_00[0x11];                /* 0x00..0x10 */
    u8 num_tex_anims;               /* 0x11 */
    s16 num_verts;                  /* 0x12 */
    u8 pad_14[0x02];                /* 0x14..0x15 */
    s16 num_batches;                /* 0x16 */
    u8 pad_18[0x08];                /* 0x18..0x1F */
    JfgB05ModelTri *tris;           /* 0x20 */
    JfgB05ModelBatch *batches;      /* 0x24 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_28[0x26];                /* 0x28..0x4D */
#else
    u8 pad_30[0x1E];                /* 0x30..0x4D */
#endif
    s8 has_bones;                   /* 0x4E */
} JfgB05ModelData;

STATIC_ASSERT(offsetof(JfgB05ModelData, num_tex_anims) == 0x11, "JfgB05ModelData.num_tex_anims mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelData, num_verts) == 0x12, "JfgB05ModelData.num_verts mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelData, num_batches) == 0x16, "JfgB05ModelData.num_batches mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB05ModelData, tris) == 0x20, "JfgB05ModelData.tris mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelData, batches) == 0x24, "JfgB05ModelData.batches mismatch");
#endif
STATIC_ASSERT(offsetof(JfgB05ModelData, has_bones) == 0x4E, "JfgB05ModelData.has_bones mismatch");

/* Model part instance in obj->parts[obj->part_idx]. */
typedef struct JfgB05ModelPart {
    JfgB05ModelData *model;         /* 0x00 */
    JfgB05ModelVtx *verts;          /* 0x04 */
    u8 pad_08[0x02];                /* 0x08..0x09 */
    s8 anim_dirty;                  /* 0x0A */
    s8 mtx_buf_idx;                 /* 0x0B */
    u8 pad_0C[0x04];                /* 0x0C..0x0F */
    JfgMtx44Cols *mtx_bufs[4];      /* 0x10 */
} JfgB05ModelPart;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB05ModelPart, verts) == 0x04, "JfgB05ModelPart.verts mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelPart, anim_dirty) == 0x0A, "JfgB05ModelPart.anim_dirty mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelPart, mtx_buf_idx) == 0x0B, "JfgB05ModelPart.mtx_buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgB05ModelPart, mtx_bufs) == 0x10, "JfgB05ModelPart.mtx_bufs mismatch");
#endif

/* Doppler point runtime state at obj->state.doppler. */
typedef struct JfgB05DopplerState {
    u16 sfx_id;                     /* 0x00 */
    u16 pad_02;                     /* 0x02..0x03 */
    f32 prev_dist;                  /* 0x04 */
    f32 pitch_offset;               /* 0x08 */
    s32 snd_handle;                 /* 0x0C */
} JfgB05DopplerState;

STATIC_ASSERT(offsetof(JfgB05DopplerState, sfx_id) == 0x00, "JfgB05DopplerState.sfx_id mismatch");
STATIC_ASSERT(offsetof(JfgB05DopplerState, prev_dist) == 0x04, "JfgB05DopplerState.prev_dist mismatch");
STATIC_ASSERT(offsetof(JfgB05DopplerState, pitch_offset) == 0x08, "JfgB05DopplerState.pitch_offset mismatch");
STATIC_ASSERT(offsetof(JfgB05DopplerState, snd_handle) == 0x0C, "JfgB05DopplerState.snd_handle mismatch");

/* Doppler point spawn setup descriptor. */
typedef struct JfgB05DopplerSetup {
    u8 pad_00[0x0A];                /* 0x00..0x09 */
    u16 sfx_id;                     /* 0x0A */
} JfgB05DopplerSetup;

STATIC_ASSERT(offsetof(JfgB05DopplerSetup, sfx_id) == 0x0A, "JfgB05DopplerSetup.sfx_id mismatch");

/* Electrocution effect runtime state at obj->state.electrocution. */
typedef struct JfgB05ElectrocutionState {
    OpaquePtr target_obj;           /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_04[0x0C];                /* 0x04..0x0F */
#else
    u8 pad_08[0x08];                /* 0x08..0x0F */
#endif
    s16 vtx_indices[JFG_ELECTRO_ARC_COUNT]; /* 0x10..0x1B */
    s8 vtx_dirs[JFG_ELECTRO_ARC_COUNT];     /* 0x1C..0x21 */
    u8 timer;                       /* 0x22 */
    u8 done_flag;                   /* 0x23 */
} JfgB05ElectrocutionState;

STATIC_ASSERT(offsetof(JfgB05ElectrocutionState, vtx_indices) == 0x10, "JfgB05ElectrocutionState.vtx_indices mismatch");
STATIC_ASSERT(offsetof(JfgB05ElectrocutionState, vtx_dirs) == 0x1C, "JfgB05ElectrocutionState.vtx_dirs mismatch");
STATIC_ASSERT(offsetof(JfgB05ElectrocutionState, timer) == 0x22, "JfgB05ElectrocutionState.timer mismatch");
STATIC_ASSERT(offsetof(JfgB05ElectrocutionState, done_flag) == 0x23, "JfgB05ElectrocutionState.done_flag mismatch");

/* Electrocution spawn setup descriptor. */
typedef struct JfgB05ElectrocutionSetup {
    u8 pad_00[0x0C];                /* 0x00..0x0B */
    OpaquePtr target_obj;           /* 0x0C */
} JfgB05ElectrocutionSetup;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB05ElectrocutionSetup, target_obj) == 0x0C, "JfgB05ElectrocutionSetup.target_obj mismatch");
#endif

/* Firework runtime state at obj->state.firework. */
typedef struct JfgB05FireworkState {
    u8 phase;                       /* 0x00 */
    u8 r;                           /* 0x01 */
    u8 g;                           /* 0x02 */
    u8 b;                           /* 0x03 */
    u8 pad_04;                      /* 0x04 */
    u8 spark_count;                 /* 0x05 */
    u8 spark_life_min;              /* 0x06 */
    u8 spark_life_max;              /* 0x07 */
    s16 spark_speed_min;            /* 0x08 */
    s16 spark_speed_max;            /* 0x0A */
    f32 burst_scale;                /* 0x0C */
    Vec3f origin;                   /* 0x10..0x1B */
    s16 launch_speed_z;             /* 0x1C */
    s16 period_ticks;               /* 0x1E */
} JfgB05FireworkState;

STATIC_ASSERT(sizeof(JfgB05FireworkState) == 0x20, "JfgB05FireworkState must be 32 bytes");
STATIC_ASSERT(offsetof(JfgB05FireworkState, spark_count) == 0x05, "JfgB05FireworkState.spark_count mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkState, burst_scale) == 0x0C, "JfgB05FireworkState.burst_scale mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkState, origin) == 0x10, "JfgB05FireworkState.origin mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkState, launch_speed_z) == 0x1C, "JfgB05FireworkState.launch_speed_z mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkState, period_ticks) == 0x1E, "JfgB05FireworkState.period_ticks mismatch");

/* Firework spawn setup descriptor. */
typedef struct JfgB05FireworkSetup {
    u8 pad_00[0x0A];                /* 0x00..0x09 */
    s16 rot_x;                      /* 0x0A */
    s16 rot_y;                      /* 0x0C */
    s16 launch_speed_z;             /* 0x0E */
    u8 r;                           /* 0x10 */
    u8 g;                           /* 0x11 */
    u8 b;                           /* 0x12 */
    u8 preset_idx;                  /* 0x13 */
    s16 delay_pct;                  /* 0x14 */
    s16 period_pct;                 /* 0x16 */
} JfgB05FireworkSetup;

STATIC_ASSERT(offsetof(JfgB05FireworkSetup, rot_x) == 0x0A, "JfgB05FireworkSetup.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkSetup, launch_speed_z) == 0x0E, "JfgB05FireworkSetup.launch_speed_z mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkSetup, preset_idx) == 0x13, "JfgB05FireworkSetup.preset_idx mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkSetup, delay_pct) == 0x14, "JfgB05FireworkSetup.delay_pct mismatch");
STATIC_ASSERT(offsetof(JfgB05FireworkSetup, period_pct) == 0x16, "JfgB05FireworkSetup.period_pct mismatch");

/* Shared object instance layout across mod_objects_13_ext.c. */
typedef struct JfgB05Object {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 pad_18[0x04];                /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    u8 pad_28[0x06];                /* 0x28..0x2D */
    s16 block_id;                   /* 0x2E */
    u8 pad_30[0x0A];                /* 0x30..0x39 */
    s8 part_idx;                    /* 0x3A */
    u8 pad_3B[0x0D];                /* 0x3B..0x47 */
    s16 obj_type;                   /* 0x48 */
    u8 pad_4A[0x0A];                /* 0x4A..0x53 */
    OpaquePtr light_data;           /* 0x54 */
    u8 pad_58[0x10];                /* 0x58..0x67 */
    union {
        JfgB05DopplerState *doppler;
        JfgB05ElectrocutionState *electrocution;
        JfgB05FireworkState *firework;
        OpaquePtr raw;
    } state;                        /* 0x68 */
    JfgB05ModelPart **parts;        /* 0x6C */
    u8 pad_70[0x04];                /* 0x70..0x73 */
    OpaquePtr *lights;              /* 0x74 */
    u8 pad_78[0x10];                /* 0x78..0x87 */
    s32 launch_delay;               /* 0x88 */
    s32 reset_timer;                /* 0x8C */
    u8 pad_90[0x10];                /* 0x90..0x9F */
    u8 flags_A0;                    /* 0xA0 */
} JfgB05Object;

STATIC_ASSERT(offsetof(JfgB05Object, pos) == 0x0C, "JfgB05Object.pos mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, vel) == 0x1C, "JfgB05Object.vel mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, block_id) == 0x2E, "JfgB05Object.block_id mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, part_idx) == 0x3A, "JfgB05Object.part_idx mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, obj_type) == 0x48, "JfgB05Object.obj_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB05Object, light_data) == 0x54, "JfgB05Object.light_data mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, state) == 0x68, "JfgB05Object.state mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, parts) == 0x6C, "JfgB05Object.parts mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, lights) == 0x74, "JfgB05Object.lights mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, launch_delay) == 0x88, "JfgB05Object.launch_delay mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, reset_timer) == 0x8C, "JfgB05Object.reset_timer mismatch");
STATIC_ASSERT(offsetof(JfgB05Object, flags_A0) == 0xA0, "JfgB05Object.flags_A0 mismatch");
#endif

/* Firework preset tables from mod_090_fireworkinit .data (0x810DF870..0x810DF8CC). */
static const s32 sFireworkSparkCounts[4] = { 16, 24, 32, 48 };
static const s32 sFireworkSparkLifeMin[4] = { 8, 9, 10, 10 };
static const s32 sFireworkSparkLifeMax[4] = { 10, 11, 12, 12 };
static const s32 sFireworkSparkSpeedMin[4] = { 450, 500, 550, 600 };
static const s32 sFireworkSparkSpeedMax[4] = { 475, 550, 625, 700 };
static const f32 sFireworkBurstScales[4] = { 8.0f, 9.5f, 11.0f, 12.5f };

/* Zero-cast ABI helpers. */
static inline u8 *jfgB05GetCpuTexBufA(s32 slot_idx) {
    s32 *slots = &CpuTexSpaceA;
    return (u8 *)(uintptr_t)(u32)slots[slot_idx];
}

static inline u8 *jfgB05GetCpuTexBufB(s32 slot_idx) {
    s32 *slots = &CpuTexSpaceB;
    return (u8 *)(uintptr_t)(u32)slots[slot_idx];
}

static inline JfgB05Object *jfgB05ObjFromBytes(BytePtr obj_raw) {
    OpaquePtr raw = obj_raw;
    return raw;
}

static inline BytePtr *jfgB05ObjAsBytePtrArr(OpaquePtr obj_raw) {
    return obj_raw;
}

static inline BytePtr jfgB05PartAsBytes(JfgB05ModelPart *part) {
    OpaquePtr raw = part;
    return raw;
}

static inline s32 *jfgB05MtxAsS32Ptr(JfgMtx44Cols *mtx) {
    OpaquePtr raw = mtx;
    return raw;
}

static inline OpaquePtr jfgB05SndHandleToOpaque(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline s32 jfgB05SndPlayXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ x/z args as s32 bit patterns instead of f32. */
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    return amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, priority, handle_out);
}

static inline f32 jfgB05AlCents2Ratio(s32 cents) {
    /* TODO: game_api.h declares alCents2Ratio as (f32, s32, s32) instead of (s32). */
    return alCents2Ratio((f32)cents, cents, 0);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B05_H */
