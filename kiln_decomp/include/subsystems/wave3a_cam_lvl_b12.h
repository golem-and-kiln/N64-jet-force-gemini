#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B12_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_enums.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed model, animation, and attachment structures for:
 *   - src/game/level/world_collision_helpers.c
 *   - src/game/level/world_collision_ops.c
 */

#define JFG_ANIM_CACHE_MAX        0x100
#define JFG_ANIM_ROM_TABLE_SEC    0x2AU
#define JFG_ANIM_ROM_DATA_SEC     0x2BU
#define JFG_MODEL_ROM_ANIM_SEC    0x28U
#define JFG_MODEL_ROM_ANIMID_SEC  0x29U
#define JFG_MODEL_ROM_BONE_SEC    0x2CU
#define JFG_MODEL_ROM_BONEMAP_SEC 0x2DU

#define JFG_MM_COLOR_ANIM         0x00FF00FF
#define JFG_MM_COLOR_MODEL        ((s32)0xFF0000FFU)
#define JFG_MM_COLOR_INSTANCE     0xFFFF

#define JFG_MODEL_EXTRA_SLOTS     10
#define JFG_OBJ_TYPE_ACTOR        0x18
#define JFG_OBJ_TYPE_DIRECT_MTX   0xA7
#define JFG_OBJ_STATE_ROT_FLAG    0x200
#define JFG_BLEND_MAX_WEIGHT      0x3FF

typedef struct JfgModelVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgModelVtx;
STATIC_ASSERT(sizeof(JfgModelVtx) == 0x0A, "JfgModelVtx must be 10 bytes");

typedef struct Wave3aCamLvlJfgModelTexSlot {
    OpaquePtr tex_ptr;
    u16 flags;
    s16 tex_id;
} Wave3aCamLvlJfgModelTexSlot;

typedef struct JfgModelTexData {
    s16 pad_00;
    s16 pad_02;
    s32 pad_04;
} JfgModelTexData;
STATIC_ASSERT(sizeof(JfgModelTexData) == 0x08, "JfgModelTexData must be 8 bytes");

typedef struct JfgModelExtraEntry {
    s16 val0;
    s16 val1;
    s16 val2;
    s16 val3;
} JfgModelExtraEntry;
STATIC_ASSERT(sizeof(JfgModelExtraEntry) == 0x08, "JfgModelExtraEntry must be 8 bytes");

typedef struct JfgModelAttachShort {
    u16 vtx_idx;
    u16 bone_idx;
} JfgModelAttachShort;
STATIC_ASSERT(sizeof(JfgModelAttachShort) == 0x04, "JfgModelAttachShort must be 4 bytes");

typedef struct JfgModelAttachByte {
    u16 vtx_idx;
    s8 bone_idx;
    u8 tail_bytes[9];
} JfgModelAttachByte;
STATIC_ASSERT(sizeof(JfgModelAttachByte) == 0x0C, "JfgModelAttachByte must be 12 bytes");

typedef struct JfgModelBoneTrack {
    u8 head_bytes[2];
    s8 track_idx[2];
    u8 tail_bytes[12];
} JfgModelBoneTrack;
STATIC_ASSERT(sizeof(JfgModelBoneTrack) == 0x10, "JfgModelBoneTrack must be 16 bytes");

typedef struct JfgAnimDataHeader {
    u8 header_bytes[3];
    u8 frame_count;
    u8 flags_04;
    u8 frame_stride;
} JfgAnimDataHeader;
STATIC_ASSERT(offsetof(JfgAnimDataHeader, frame_count) == 0x03, "JfgAnimDataHeader.frame_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimDataHeader, frame_stride) == 0x05, "JfgAnimDataHeader.frame_stride offset mismatch");

typedef struct JfgAnimFile {
    s8 ref_count;
    s8 flags_01;
    s16 keyframe_data_offset;
    u8 reserved_04[4];
    JfgAnimDataHeader header;
} JfgAnimFile;
STATIC_ASSERT(offsetof(JfgAnimFile, keyframe_data_offset) == 0x02, "JfgAnimFile.keyframe_data_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimFile, header) == 0x08, "JfgAnimFile.header offset mismatch");

typedef struct JfgAnimCacheEntry {
    s32 anim_id;
    JfgAnimFile *anim;
} JfgAnimCacheEntry;
STATIC_ASSERT(offsetof(JfgAnimCacheEntry, anim_id) == 0x00, "JfgAnimCacheEntry.anim_id offset mismatch");

/* Model definition header (N64 32-bit offsets documented in comments). */
typedef struct JfgModelDef {
    u8 header_bytes[0x10];            /* 0x00 */
    u8 tex_count;                     /* 0x10 */
    u8 has_extra_table;               /* 0x11 */
    s16 vtx_count;                    /* 0x12 */
    s16 reserved_14;                  /* 0x14 */
    s16 tri_count;                    /* 0x16 */
    Wave3aCamLvlJfgModelTexSlot *textures;        /* 0x18 */
    JfgModelVtx *vertices;            /* 0x1C */
    OpaquePtr triangles;              /* 0x20 */
    OpaquePtr batches;                /* 0x24 */
    JfgModelTexData *tex_data_src;    /* 0x28 */
    u8 gfx_result;                    /* 0x2C */
    u8 attach_count_0;                /* 0x2D */
    u8 attach_count_1;                /* 0x2E */
    u8 attach_count_2;                /* 0x2F */
    JfgModelAttachShort *attach_list_0; /* 0x30 */
    JfgModelAttachByte *attach_list_1;  /* 0x34 */
    JfgModelAttachByte *attach_list_2;  /* 0x38 */
    u16 init_params_3C[6];            /* 0x3C */
    u8 body_48[4];                    /* 0x48 */
    s16 ref_count;                    /* 0x4C */
    s8 anim_count;                    /* 0x4E */
    s8 bone_count;                    /* 0x4F */
    JfgAnimFile **anims;              /* 0x50 */
    JfgModelBoneTrack *bone_data;     /* 0x54 */
    s8 *anim_bone_map;                /* 0x58 */
    s16 *anim_ids;                    /* 0x5C */
    OpaquePtr gfx_buf_60;             /* 0x60 */
    u8 anim_on_demand;                /* 0x64 */
    u8 align_65[3];                   /* 0x65 */
    OpaquePtr block_68;               /* 0x68 */
    OpaquePtr block_6C;               /* 0x6C */
    OpaquePtr block_70;               /* 0x70 */
    OpaquePtr dl_primary;             /* 0x74 */
    OpaquePtr dl_secondary;           /* 0x78 */
    s32 extra_gfx_count;              /* 0x7C */
    OpaquePtr block_80;               /* 0x80 */
    OpaquePtr *extra_gfx_list;        /* 0x84 */
} JfgModelDef;
STATIC_ASSERT(offsetof(JfgModelDef, tex_count) == 0x10, "JfgModelDef.tex_count offset mismatch");
STATIC_ASSERT(offsetof(JfgModelDef, vtx_count) == 0x12, "JfgModelDef.vtx_count offset mismatch");

typedef struct Wave3aCamLvlJfgModelCacheEntry {
    s32 model_id;
    JfgModelDef *model;
} Wave3aCamLvlJfgModelCacheEntry;
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgModelCacheEntry, model_id) == 0x00, "JfgModelCacheEntry.model_id offset mismatch");

/* Per-instance runtime model state (N64 32-bit size: 0x98 bytes). */
typedef struct Wave3aCamLvlJfgModelInstance {
    JfgModelDef *model;               /* 0x00 */
    JfgModelVtx *active_vertices;     /* 0x04 */
    s8 anim_flags[2];                 /* 0x08 */
    s8 active_slot_mode;              /* 0x0A */
    s8 buf_idx;                       /* 0x0B */
    OpaquePtr dynamic_alloc;          /* 0x0C */
    Mtx44 *matrices[2];               /* 0x10 */
    JfgModelVtx *vertices_buf[2];     /* 0x18 */
    u32 anim_ctx_20;                  /* 0x20 */
    u16 anim_id[2];                   /* 0x24 */
    f32 anim_frame[2];                /* 0x28 */
    f32 anim_prev_frame[2];           /* 0x30 */
    f32 anim_duration[2];             /* 0x38 */
    f32 anim_rate[2];                 /* 0x40 */
    u8 body_48[8];                    /* 0x48 */
    BytePtr anim_frame_ptrs[2];       /* 0x50 */
    s16 anim_frame_step[2];           /* 0x58 */
    s16 blend_step;                   /* 0x5C */
    s16 blend_weight;                 /* 0x5E */
    JfgAnimDataHeader *anim_headers[2]; /* 0x60 */
    Vec3f *attach_pts_0;              /* 0x68 */
    Vec3f *attach_pts_1;              /* 0x6C */
    Vec3f *attach_pts_2;              /* 0x70 */
    JfgModelTexData *tex_data;        /* 0x74 */
    JfgModelExtraEntry *extra_entries[2]; /* 0x78 */
    JfgAnimFile *anim_slots[2];       /* 0x80 */
    s16 loaded_anim_ids[2];           /* 0x88 */
    u16 init_params_8C[6];            /* 0x8C */
} Wave3aCamLvlJfgModelInstance;

typedef struct JfgHeadRot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} JfgHeadRot;
STATIC_ASSERT(sizeof(JfgHeadRot) == 6, "JfgHeadRot must be 6 bytes");

typedef struct JfgSubObjState {
    u8 header_bytes[0x54];
    JfgHeadRot *rot_list;
} JfgSubObjState;

typedef struct JfgObjectAnimExtra {
    u8 reserved_48[0x06];
    s16 tilt_4E[4];
    u8 reserved_56[0x12];
    Vec3f pos_68;
    Vec3f pos_74;
    Vec3f pos_80;
    u8 reserved_8C[0x10];
    s16 yaw_9C;
} JfgObjectAnimExtra;
STATIC_ASSERT(offsetof(JfgObjectAnimExtra, tilt_4E) == 0x06, "JfgObjectAnimExtra.tilt_4E offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectAnimExtra, pos_68) == 0x20, "JfgObjectAnimExtra.pos_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectAnimExtra, pos_74) == 0x2C, "JfgObjectAnimExtra.pos_74 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectAnimExtra, pos_80) == 0x38, "JfgObjectAnimExtra.pos_80 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectAnimExtra, yaw_9C) == 0x54, "JfgObjectAnimExtra.yaw_9C offset mismatch");

typedef struct JfgObjectState {
    s32 flags;                        /* 0x00 */
    union {
        s32 tilt_04;
        struct {
            u16 reserved_04;
            u8 flags_06;
            u8 reserved_07;
        } bits;
    } state_04;                       /* 0x04 */
    u8 body_08[0x1C];                 /* 0x08 */
    JfgObject *sub_obj;               /* 0x24 */
    u8 body_28[0x1A];                 /* 0x28 */
    s16 tilt_42[3];                   /* 0x42 */
    union {
        Mtx44 mtx_48;
        JfgObjectAnimExtra anim_48;
    } ext;                            /* 0x48 */
} JfgObjectState;
STATIC_ASSERT(offsetof(JfgObjectState, flags) == 0x00, "JfgObjectState.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectState, state_04) == 0x04, "JfgObjectState.state_04 offset mismatch");

typedef struct JfgAttachInfo {
    u8 reserved_00[0x30];
    u8 head_bone_idx;
    s8 head_offset_x;
    s8 head_offset_y;
    s8 head_offset_z;
    u8 reserved_34[6];
    u8 left_bone_idx;
    u8 reserved_3B[2];
    u8 right_bone_idx;
} JfgAttachInfo;
STATIC_ASSERT(offsetof(JfgAttachInfo, head_bone_idx) == 0x30, "JfgAttachInfo.head_bone_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAttachInfo, left_bone_idx) == 0x3A, "JfgAttachInfo.left_bone_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAttachInfo, right_bone_idx) == 0x3D, "JfgAttachInfo.right_bone_idx offset mismatch");

static inline s32 jfgFloatToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgInvalidCachePtr(void) {
    return (OpaquePtr)(intptr_t)-1;
}

static inline BytePtr jfgAlign8Ptr(BytePtr ptr) {
    uintptr_t addr = (uintptr_t)ptr;
    uintptr_t rem = addr & (uintptr_t)7U;
    if (rem != 0U) {
        addr = (addr - rem) + 8U;
    }
    return (BytePtr)addr;
}

static inline s32 *jfgWordToS32Ptr(s32 addr_word) {
    return (s32 *)(intptr_t)addr_word;
}

static inline JfgAttachInfo *jfgWordToAttachInfo(s32 addr_word) {
    return (JfgAttachInfo *)(intptr_t)addr_word;
}

static inline void jfgRomLoadSection(u32 section_id, OpaquePtr dst_buf, u32 rom_offset, u32 size_bytes) {
    /* TODO: binary passes (section_id, dst_buf, rom_offset, size_bytes); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    s32 dst_word = (s32)(intptr_t)dst_buf;
    u32 *offset_word = (u32 *)(uintptr_t)rom_offset;
    (void)size_bytes;
    piRomLoadSection(section_id, dst_word, offset_word);
}

static inline void jfgGenAnimData(BytePtr *mtx_list_raw, Mtx44 *root_mtx, OpaquePtr anim_ctx, OpaquePtr bone_data, s32 bone_count, s32 *tilt_list) {
    OpaquePtr mtx_raw = root_mtx;
    s32 *mtx_words = mtx_raw;
    gen_anim_data(mtx_list_raw, mtx_words, anim_ctx, (s32)(intptr_t)bone_data, bone_count, tilt_list);
}

static inline void jfgCamConvertMatrixList(OpaquePtr mtx_list, s16 bone_count) {
    camConvertMatrixList((s32)(intptr_t)mtx_list, bone_count);
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B12_H */
