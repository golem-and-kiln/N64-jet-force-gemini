#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B11_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B11_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/jfg_engine_structs.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for model loading,
 * model cache management, display-list generation, and player hand/spawn helpers
 * (src/game/level/world_collision.c and src/game/level/world_collision_ext.c).
 */

#define JFG_MOD_MM_TAG_PERM          0xFF00FF
#define JFG_MOD_MM_TAG_TEMP          ((s32)0xFF0000FFU)
#define JFG_MOD_MM_TAG_INST          0xFFFF

#define JFG_MOD_ROM_FILE_TABLE       0x26U
#define JFG_MOD_ROM_FILE_MODELS      0x27U

#define JFG_MOD_CACHE_CAPACITY       0x55
#define JFG_MOD_CACHE_ALLOC_BYTES    0x2A8
#define JFG_MOD_FREE_STACK_BYTES     0x190
#define JFG_MOD_DL_SCRATCH_BYTES     0x2000
#define JFG_MOD_ANIM_BUF_BYTES       0xA0
#define JFG_MOD_ANIM_SCRATCH_BYTES   0x800
#define JFG_MOD_ANIM_CACHE_BYTES     0x100
#define JFG_MOD_ANIM_HDR_OFFSET      0x80
#define JFG_MOD_ANIM_ENTRY_OFFSET    0x90
#define JFG_MOD_UNCOMP_PADDING       0x80

#define JFG_MOD_INSTANCE_FLAG        0x8000
#define JFG_MOD_MR_PANTS_SRC_A       0x1BD
#define JFG_MOD_MR_PANTS_DST_A       0x383
#define JFG_MOD_MR_PANTS_SRC_B       0x1BE
#define JFG_MOD_MR_PANTS_DST_B       0x384

#define JFG_MOD_VTX_STRIDE           0x0A
#define JFG_MOD_TRI_STRIDE           0x10
#define JFG_MOD_INST_HEADER_BYTES    0x10
#define JFG_MOD_NO_TEX               0xFFU
#define JFG_MOD_BATCH_SKIP_FLAG      0x400U
#define JFG_MOD_TEX_ANIM_FLAG        0x40
#define JFG_MOD_TEX_ANIM_STEP        0x100
#define JFG_MOD_TEX_SHIFT_BITS       14
#define JFG_MOD_LIGHTCOL_SHIFT       6

#define JFG_MOD_GFX_CMD_VTX          0x04000000U
#define JFG_MOD_GFX_CMD_TRI          0x05000000U
#define JFG_MOD_GFX_CMD_ENDDL        0xB8000000U
#define JFG_MOD_GFX_GEOM_NOTEX       0x00010001U
#define JFG_MOD_PHYS_ADDR_MASK       0x0FFFFFFFU
#define JFG_MOD_FLAG_XLU_PASS        0x04

#define JFG_MOOD_RETURN_MASK         0xC000U
#define JFG_MOOD_RETURN_BIT          0x8000U
#define JFG_MOOD_STEP_MASK           0x3FFF
#define JFG_MOOD_MIN                 (-0x8000)
#define JFG_MOOD_MAX                 0x7FFF

#define JFG_OBJ_TYPE_HELD_THROWABLE  0x59
#define JFG_OBJ_TYPE_SPAWN_BOMB      0xF7
#define JFG_OBJ_TYPE_SPAWN_SHOT      0x13A
#define JFG_PLAYER_MODE_LUPUS        2
#define JFG_PLAYER_MODE_FLOYD        6
#define JFG_SND_THROW_LAUNCH         0xF1
#define JFG_SND_SHOT_FIRE            0x2F
#define JFG_WEAPON_SHOT_STAT_ID      0x0E

/* Player state slice accessed by level_helper_34. */
typedef struct JfgPlayerStateSlice {
    u8 reserved_00;             /* 0x00 */
    s8 mode_01;                 /* 0x01 */
    u8 reserved_02[0xBE];       /* 0x02..0xBF */
    s32 snd_handle;             /* 0xC0 */
    u8 reserved_C4[0x476];      /* 0xC4..0x539 */
    s16 active_snd_id;          /* 0x53A */
    u8 reserved_53C[0x90];      /* 0x53C..0x5CB */
    OpaquePtr held_obj;         /* 0x5CC */
} JfgPlayerStateSlice;

STATIC_ASSERT(offsetof(JfgPlayerStateSlice, mode_01) == 0x01, "JfgPlayerStateSlice.mode_01 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateSlice, snd_handle) == 0xC0, "JfgPlayerStateSlice.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateSlice, active_snd_id) == 0x53A, "JfgPlayerStateSlice.active_snd_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerStateSlice, held_obj) == 0x5CC, "JfgPlayerStateSlice.held_obj offset mismatch");
#endif

/* Minimal object header slice for spawned objects and held-object type check. */
typedef struct JfgSpawnedObjHeader {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    s32 link_3C;                /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
} JfgSpawnedObjHeader;

STATIC_ASSERT(offsetof(JfgSpawnedObjHeader, link_3C) == 0x3C, "JfgSpawnedObjHeader.link_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnedObjHeader, obj_type) == 0x48, "JfgSpawnedObjHeader.obj_type offset mismatch");

/* Stack descriptor passed to objSetupObject by level_helper_34 and level_helper_35. */
typedef struct JfgSpawnObjSetup {
    s16 type_id;                /* 0x00 */
    s16 flags_02;               /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0A;               /* 0x0A */
    s16 param_0C;               /* 0x0C */
    union {
        s16 s16_val;
        struct {
            s8 b0;
            s8 b1;
        } bytes;
    } param_0E;                 /* 0x0E..0x0F */
    union {
        s32 i;
        f32 f;
    } param_10;                 /* 0x10..0x13 */
    s32 owner_obj;              /* 0x14 */
} JfgSpawnObjSetup;

STATIC_ASSERT(sizeof(JfgSpawnObjSetup) == 0x18, "JfgSpawnObjSetup must be 24 bytes");
STATIC_ASSERT(offsetof(JfgSpawnObjSetup, pos_x) == 0x04, "JfgSpawnObjSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjSetup, param_0A) == 0x0A, "JfgSpawnObjSetup.param_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjSetup, param_0C) == 0x0C, "JfgSpawnObjSetup.param_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjSetup, param_0E) == 0x0E, "JfgSpawnObjSetup.param_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjSetup, param_10) == 0x10, "JfgSpawnObjSetup.param_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObjSetup, owner_obj) == 0x14, "JfgSpawnObjSetup.owner_obj offset mismatch");

/* Texture header fields read by makeModelGfx for animated textures. */
typedef struct JfgModelTextureHeader {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags;                  /* 0x06 */
    u8 reserved_08[0x0A];       /* 0x08..0x11 */
    u16 anim_limit;             /* 0x12 */
    u8 reserved_14[0x04];       /* 0x14..0x17 */
    u8 loop_flag;               /* 0x18 */
    u8 reserved_19[0x03];       /* 0x19..0x1B */
} JfgModelTextureHeader;

STATIC_ASSERT(offsetof(JfgModelTextureHeader, flags) == 0x06, "JfgModelTextureHeader.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgModelTextureHeader, anim_limit) == 0x12, "JfgModelTextureHeader.anim_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgModelTextureHeader, loop_flag) == 0x18, "JfgModelTextureHeader.loop_flag offset mismatch");

/* 8-byte model texture entry (ROM tex_id at 0x06, runtime texture ptr at 0x00). */
typedef struct Wave3aCamLvlJfgModelTexEntry {
    OpaquePtr tex_ptr;          /* 0x00 */
    u16 reserved_04;            /* 0x04 */
    s16 tex_id;                 /* 0x06 */
} Wave3aCamLvlJfgModelTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3aCamLvlJfgModelTexEntry) == 0x08, "JfgModelTexEntry must be 8 bytes");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgModelTexEntry, tex_id) == 0x06, "JfgModelTexEntry.tex_id offset mismatch");
#endif

/* 16-byte model draw batch descriptor. */
typedef struct JfgModelBatch {
    u8 tex_idx;                 /* 0x00 */
    s8 group_id;                /* 0x01 */
    u8 reserved_02[2];          /* 0x02..0x03 */
    s8 joint_splits[2];         /* 0x04..0x05 */
    s16 vtx_start;              /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u8 reserved_0A;             /* 0x0A */
    u8 tex_frame_shift;         /* 0x0B */
    u32 flags;                  /* 0x0C */
} JfgModelBatch;

STATIC_ASSERT(sizeof(JfgModelBatch) == 0x10, "JfgModelBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgModelBatch, group_id) == 0x01, "JfgModelBatch.group_id offset mismatch");
STATIC_ASSERT(offsetof(JfgModelBatch, joint_splits) == 0x04, "JfgModelBatch.joint_splits offset mismatch");
STATIC_ASSERT(offsetof(JfgModelBatch, vtx_start) == 0x06, "JfgModelBatch.vtx_start offset mismatch");
STATIC_ASSERT(offsetof(JfgModelBatch, tri_start) == 0x08, "JfgModelBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgModelBatch, tex_frame_shift) == 0x0B, "JfgModelBatch.tex_frame_shift offset mismatch");
STATIC_ASSERT(offsetof(JfgModelBatch, flags) == 0x0C, "JfgModelBatch.flags offset mismatch");

/* 8-byte per-model animated texture state entry emitted by makeModelGfx. */
typedef struct JfgModelTexAnim {
    s16 base_frame;             /* 0x00 */
    s16 anim_frame;             /* 0x02 */
    s32 flags_and_tex;          /* 0x04 */
} JfgModelTexAnim;

STATIC_ASSERT(sizeof(JfgModelTexAnim) == 0x08, "JfgModelTexAnim must be 8 bytes");
STATIC_ASSERT(offsetof(JfgModelTexAnim, anim_frame) == 0x02, "JfgModelTexAnim.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgModelTexAnim, flags_and_tex) == 0x04, "JfgModelTexAnim.flags_and_tex offset mismatch");

/* Core Rareware 3D model header loaded from ROM file 0x27. */
typedef struct JfgModel {
    u8 reserved_00[0x10];       /* 0x00..0x0F */
    u8 num_textures;            /* 0x10 */
    u8 has_tex_anim;            /* 0x11 */
    s16 num_vertices;           /* 0x12 */
    s16 reserved_14;            /* 0x14 */
    s16 num_batches;            /* 0x16 */
    Wave3aCamLvlJfgModelTexEntry *textures; /* 0x18 */
    u16 *vertices;              /* 0x1C */
    BytePtr triangles;          /* 0x20 */
    JfgModelBatch *batches;     /* 0x24 */
    JfgModelTexAnim *tex_anims; /* 0x28 */
    s8 gfx_tex_anim_count;      /* 0x2C */
    u8 counts_2D[3];            /* 0x2D..0x2F */
    OpaquePtr attach_list_0;           /* 0x30 */
    OpaquePtr attach_list_1;           /* 0x34 */
    OpaquePtr attach_list_2;           /* 0x38 */
    u8 reserved_3C[0x10];       /* 0x3C..0x4B */
    s16 ref_count;              /* 0x4C */
    s8 num_anims;               /* 0x4E */
    s8 num_joints;              /* 0x4F */
    OpaquePtr anims;            /* 0x50 */
    OpaquePtr bone_data;           /* 0x54 */
    OpaquePtr anim_data;        /* 0x58 */
    OpaquePtr anim_ids;         /* 0x5C */
    OpaquePtr gfx_buf_60;           /* 0x60 */
    u8 flags_64;                /* 0x64 */
    u8 reserved_65[3];          /* 0x65..0x67 */
    OpaquePtr block_68;           /* 0x68 */
    OpaquePtr block_6C;           /* 0x6C */
    OpaquePtr block_70;           /* 0x70 */
    BytePtr dl_opaque;          /* 0x74 */
    BytePtr dl_xlu;             /* 0x78 */
    s32 num_lods;               /* 0x7C */
    u8 *lod_thresholds;         /* 0x80 */
    BytePtr *lod_dls;           /* 0x84 */
} JfgModel;

STATIC_ASSERT(offsetof(JfgModel, num_textures) == 0x10, "JfgModel.num_textures offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, has_tex_anim) == 0x11, "JfgModel.has_tex_anim offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, num_vertices) == 0x12, "JfgModel.num_vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, num_batches) == 0x16, "JfgModel.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModel, textures) == 0x18, "JfgModel.textures offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, batches) == 0x24, "JfgModel.batches offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, ref_count) == 0x4C, "JfgModel.ref_count offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, num_anims) == 0x4E, "JfgModel.num_anims offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, dl_opaque) == 0x74, "JfgModel.dl_opaque offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, dl_xlu) == 0x78, "JfgModel.dl_xlu offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, num_lods) == 0x7C, "JfgModel.num_lods offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, lod_thresholds) == 0x80, "JfgModel.lod_thresholds offset mismatch");
STATIC_ASSERT(offsetof(JfgModel, lod_dls) == 0x84, "JfgModel.lod_dls offset mismatch");
#endif

/* Static model instance header allocated by level_helper_39 (followed by inline vertex copy). */
typedef struct JfgStaticModelInst {
    JfgModel *model;            /* 0x00 */
    BytePtr vertices;           /* 0x04 */
    u8 reserved_08[2];          /* 0x08..0x09 */
    s8 mode_0A;                 /* 0x0A */
    s8 flags_0B;                /* 0x0B */
    s32 state_0C;               /* 0x0C */
} JfgStaticModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgStaticModelInst) == 0x10, "JfgStaticModelInst must be 16 bytes");
STATIC_ASSERT(offsetof(JfgStaticModelInst, vertices) == 0x04, "JfgStaticModelInst.vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgStaticModelInst, mode_0A) == 0x0A, "JfgStaticModelInst.mode_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgStaticModelInst, flags_0B) == 0x0B, "JfgStaticModelInst.flags_0B offset mismatch");
STATIC_ASSERT(offsetof(JfgStaticModelInst, state_0C) == 0x0C, "JfgStaticModelInst.state_0C offset mismatch");
#endif

/* 8-byte entry in the active model cache table (gEngineStateVar_177). */
typedef struct JfgModelCacheEntry {
    s32 model_id;
    JfgModel *model;
} JfgModelCacheEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgModelCacheEntry) == 0x08, "JfgModelCacheEntry must be 8 bytes");
#endif

/* Zero-cast ABI adapters for game_api.h signatures and typed global access. */
static inline OpaquePtr modS32ToOpaque(s32 raw_addr) {
    return (OpaquePtr)(intptr_t)raw_addr;
}

static inline s32 modOpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr modConstToOpaque(const void *ptr) {
    return (OpaquePtr)(uintptr_t)ptr;
}

static inline u16 *modBytesAsU16Ptr(OpaquePtr ptr) {
    return ptr;
}

static inline Mtx44 *modBytesAsMtx44(OpaquePtr ptr) {
    return ptr;
}

static inline JfgGfxCommand *modAsGfxCmds(OpaquePtr ptr) {
    return ptr;
}

static inline const JfgGfxCommand *modAsGfxCmdsConst(OpaquePtr ptr) {
    return ptr;
}

static inline void modEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = modAsGfxCmds(*dl_cursor);

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline u32 modPhysAddr(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr & JFG_MOD_PHYS_ADDR_MASK;
}

/* ABI adapter: binary passes (held_obj, param5, param6, param7); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void modInvokeHeldObjCallback(OpaquePtr held_obj, s16 rot_x, s16 rot_y, s32 launch_param) {
    (void)launch_param;
    TrapDanglingJump(held_obj, (s32 *)(intptr_t)rot_x, (f32)rot_y);
}

/* ABI adapter: game_api.h omits section_id (0x27) on rzipUncompressSizeROM and types rom_offset as s32 *. */
static inline s32 modModelUncompressSizeROM(u32 rom_offset) {
    return rzipUncompressSizeROM((s32 *)(uintptr_t)rom_offset);
}

/* ABI adapter: binary passes (section, dst_buf, rom_offset, size); game_api.h types piRomLoadSection(u32, s32, u32 *). */
static inline void modRomLoadModelSection(BytePtr dst_buf, u32 rom_offset) {
    piRomLoadSection(JFG_MOD_ROM_FILE_MODELS, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

/* ABI adapter: game_api.h types rzipUncompress(s32, s32) instead of pointers. */
static inline void modRzipUncompress(BytePtr src_buf, BytePtr dst_buf) {
    rzipUncompress((s32)(intptr_t)src_buf, (s32)(intptr_t)dst_buf);
}

static inline OpaquePtr modRelocateOffset(BytePtr base, OpaquePtr raw_offset) {
    u32 rel_off = (u32)(uintptr_t)raw_offset;
    return base + rel_off;
}

static inline JfgModelCacheEntry *modGetModelCache(void) {
    OpaquePtr raw = gEngineStateVar_177;
    return raw;
}

static inline void modSetModelCache(OpaquePtr cache_buf) {
    OpaquePtr raw = cache_buf;
    gEngineStateVar_177 = raw;
}

static inline s32 *modGetFreeSlotStack(void) {
    return gEngineStateVar_178;
}

static inline const s32 *modGetRomOffsetTable(void) {
    return (const s32 *)(intptr_t)gEngineStateVar_176;
}

static inline void modSetRomOffsetTable(const u32 *table) {
    gEngineStateVar_176 = (s32)(intptr_t)table;
}

static inline void modSetAnimWorkBuffers(BytePtr buf) {
    OpaquePtr base_raw = buf;
    OpaquePtr hdr_raw = buf + JFG_MOD_ANIM_HDR_OFFSET;
    OpaquePtr entry_raw = buf + JFG_MOD_ANIM_ENTRY_OFFSET;

    gEngineStateVar_182 = base_raw;
    gEngineStateVar_183 = hdr_raw;
    gEngineStateVar_186 = hdr_raw;
    gEngineStateVar_185 = entry_raw;
}

static inline void modSetAnimScratchBuffer(OpaquePtr buf) {
    gEngineStateVar_184 = buf;
}

static inline BytePtr modGetDlScratchBuffer(void) {
    OpaquePtr raw = gEngineStateVar_194;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B11_H */
