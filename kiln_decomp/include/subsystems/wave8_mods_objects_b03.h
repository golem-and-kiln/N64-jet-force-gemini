#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B03_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B03_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_11_helpers.c and
 * src/game/modules/objects/mod_objects_11_ops.c (batch wave8_mods_objects_b03).
 */

/* N64 KSEG0 address offset for RDP/RSP command encoding. */
#define JFG_N64_KSEG0_BASE              0x80000000U

/* Motion-blur display list and RCP task constants (mod_048_blurinit). */
#define JFG_BLUR_DL_BUF_SIZE            0x2000
#define JFG_BLUR_SEG_NONE               0
#define JFG_BLUR_SEG_EXTRA_SCREEN       1
#define JFG_BLUR_SEG_OTHER_ZBUF         2
#define JFG_BLUR_RCP_TASK_TYPE          5
#define JFG_BLUR_STRIP_MAX_HEIGHT       4
#define JFG_BLUR_TILE_LRS_MAX           0x7FFU
#define JFG_BLUR_ENV_ALPHA_MASK         0xFFU

#define JFG_BLUR_CMD_CLEARGEOMMODE      0xB6000000U
#define JFG_BLUR_ARG_CLEARGEOM_INIT     0x00010001U
#define JFG_BLUR_ARG_CLEARGEOM_BLEND    0x00001000U
#define JFG_BLUR_CMD_SETGEOMMODE        0xB7000000U
#define JFG_BLUR_ARG_SETGEOM_TEX        0x00000204U
#define JFG_BLUR_CMD_SETCIMG_RGBA16     0xFF100000U
#define JFG_BLUR_CMD_SETSCISSOR         0xED000000U
#define JFG_BLUR_CMD_MOVEWORD_NUMLIGHT  0xBC000002U
#define JFG_BLUR_CMD_SETBLENDCOLOR      0xF9000000U
#define JFG_BLUR_ARG_BLENDCOLOR         0x00000064U
#define JFG_BLUR_CMD_SETPRIMCOLOR       0xFA000000U
#define JFG_BLUR_ARG_PRIMCOLOR_WHITE    0xFFFFFFFFU
#define JFG_BLUR_CMD_SETENVCOLOR        0xFB000000U
#define JFG_BLUR_CMD_SETCOMBINE         0xFCFFFFFFU
#define JFG_BLUR_ARG_COMBINE_LO         0xFFFCF67DU
#define JFG_BLUR_CMD_SETOTHERMODE       0xEF000CCFU
#define JFG_BLUR_ARG_OTHERMODE_LO       0x00504240U
#define JFG_BLUR_CMD_SETTIMG_RGBA16     0xFD100000U
#define JFG_BLUR_CMD_SETTILE_RGBA16     0xF5100000U
#define JFG_BLUR_ARG_TILE_LOAD_LO       0x07080200U
#define JFG_BLUR_ARG_TILE_DRAW_LO       0x00080200U
#define JFG_BLUR_CMD_RDPLOADSYNC        0xE6000000U
#define JFG_BLUR_CMD_LOADBLOCK          0xF3000000U
#define JFG_BLUR_ARG_LOADBLOCK_TILE7    0x07000000U
#define JFG_BLUR_CMD_SETTILESIZE        0xF2000000U
#define JFG_BLUR_CMD_TEXRECT            0xE4000000U
#define JFG_BLUR_CMD_TEXRECT_WRAP       0xB3000000U
#define JFG_BLUR_CMD_TEXRECT_STEP       0xB2000000U
#define JFG_BLUR_ARG_TEXRECT_STEP_LO    0x04000400U
#define JFG_BLUR_CMD_RDPFULLSYNC        0xE9000000U
#define JFG_BLUR_CMD_ENDDL              0xB8000000U

/* Clone blob shadow constants (mod_049_cloneblobsetup). */
#define JFG_BLOB_TEX_WIDTH              0x40U
#define JFG_BLOB_TEX_HEIGHT             0x40U
#define JFG_BLOB_TEX_FORMAT_I4          3U
#define JFG_BLOB_TEX_ALLOC_PAD          0x28
#define JFG_BLOB_TEX_HDR_BYTES          0x20
#define JFG_BLOB_ALLOC_COLOR_TAG        ((s32)0xFF7F7FFFU)
#define JFG_BLOB_FLAG_ENABLED           0x20U
#define JFG_BLOB_BOUNDS_INIT_MIN        32000.0f
#define JFG_BLOB_BOUNDS_INIT_MAX        (-32000.0f)
#define JFG_BLOB_BOUNDS_PAD             2.0f
#define JFG_BLOB_DIAM_PCT_TOLERANCE     5.0f
#define JFG_BLOB_TEX_WORLD_SIZE         64.0f

/* Animated sequence projectile, muzzle-flash, and caption constants (mod_047_animseqmuzzleflash). */
#define JFG_ANIMSEQ_ACTOR_SPECIAL_TYPE  0x33
#define JFG_ANIMSEQ_BULLET_TYPE_ID      0x50
#define JFG_ANIMSEQ_BULLET_SUBTYPE      0x24
#define JFG_ANIMSEQ_MUZZLE_TYPE_ID      0xAC
#define JFG_ANIMSEQ_MUZZLE_SUBTYPE      0x0C
#define JFG_ANIMSEQ_MUZZLE_MODE_NONE    0
#define JFG_ANIMSEQ_MUZZLE_MODE_ALT     2

#define JFG_ANIMSEQ_BITS_HOOVERGEM      0xFFU
#define JFG_ANIMSEQ_GAMEFLAG_SMALL_GEMS 0x59
#define JFG_ANIMSEQ_GEM_SCALE_SMALL     5.0f
#define JFG_ANIMSEQ_GEM_SCALE_LARGE     40.0f

#define JFG_ANIMSEQ_CAPTION_COUNT       5
#define JFG_ANIMSEQ_CAPTION_FONT_ID     2
#define JFG_ANIMSEQ_CAPTION_WIN_HEIGHT  0x18
#define JFG_ANIMSEQ_CAPTION_WIN_PAD_W   0x28
#define JFG_ANIMSEQ_CAPTION_WIN_Y_OFF   0x0C
#define JFG_ANIMSEQ_CAPTION_FADE_RATE   8

/* 32-byte I4 blob shadow texture header placed before pixel data. */
typedef struct JfgBlobTexHeader {
    u8 width_00;                /* 0x00 */
    u8 height_01;               /* 0x01 */
    u8 format_02;               /* 0x02 */
    u8 tex_flags_03;                /* 0x03 */
    u8 mipmap_count_04;                /* 0x04 */
    u8 tex_param_05;                /* 0x05 */
    s16 flags_06;               /* 0x06 */
    s16 ref_count;               /* 0x08 */
    s16 tile_words_0A;               /* 0x0A */
    u32 palette_addr_0C;        /* 0x0C */
    s16 anim_timer_10;               /* 0x10 */
    s16 frame_count;               /* 0x12 */
    s16 frame_step;               /* 0x14 */
    s16 data_size_16;           /* 0x16 */
    u8 loop_flag;                /* 0x18 */
    u8 is_compressed;                /* 0x19 */
    u8 palette_fmt_1A;                /* 0x1A */
    u8 tex_param_1B;                /* 0x1B */
    u8 clamp_s_mode;                /* 0x1C */
    u8 mask_s_1D;                /* 0x1D */
    u8 clamp_t_mode;                /* 0x1E */
    u8 mask_t_1F;                /* 0x1F */
} JfgBlobTexHeader;

STATIC_ASSERT(sizeof(JfgBlobTexHeader) == 0x20, "JfgBlobTexHeader must be 32 bytes");
STATIC_ASSERT(offsetof(JfgBlobTexHeader, palette_addr_0C) == 0x0C, "JfgBlobTexHeader.palette_addr_0C mismatch");
STATIC_ASSERT(offsetof(JfgBlobTexHeader, data_size_16) == 0x16, "JfgBlobTexHeader.data_size_16 mismatch");

/* 12-byte bounding sphere entry in blob model_data->spheres_38. */
typedef struct JfgBlobSphereBound {
    f32 reserved_00;            /* 0x00 */
    f32 reserved_04;            /* 0x04 */
    f32 radius_08;              /* 0x08 */
} JfgBlobSphereBound;

STATIC_ASSERT(sizeof(JfgBlobSphereBound) == 0x0C, "JfgBlobSphereBound must be 12 bytes");
STATIC_ASSERT(offsetof(JfgBlobSphereBound, radius_08) == 0x08, "JfgBlobSphereBound.radius_08 mismatch");

/* Model geometry definition slice for clone blob shadow generation. */
typedef struct JfgBlobModelData {
    u8 reserved_00[0x2F];       /* 0x00..0x2E */
    u8 sphere_count_2F;         /* 0x2F */
    u8 reserved_30[0x08];       /* 0x30..0x37 */
    JfgBlobSphereBound *spheres_38; /* 0x38 */
} JfgBlobModelData;

STATIC_ASSERT(offsetof(JfgBlobModelData, sphere_count_2F) == 0x2F, "JfgBlobModelData.sphere_count_2F mismatch");
STATIC_ASSERT(offsetof(JfgBlobModelData, spheres_38) == 0x38, "JfgBlobModelData.spheres_38 mismatch");

/* Model instance slice in owner->model_insts_6C[]. */
typedef struct JfgBlobModelInst {
    JfgBlobModelData *model_data_00; /* 0x00 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 skip_shadow_0A;          /* 0x0A */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_0B[0x65];       /* 0x0B..0x6F */
#else
    u8 reserved_0B[0x61];
#endif
    Vec3f *sphere_centers_70;   /* 0x70 */
} JfgBlobModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBlobModelInst, skip_shadow_0A) == 0x0A, "JfgBlobModelInst.skip_shadow_0A mismatch");
STATIC_ASSERT(offsetof(JfgBlobModelInst, sphere_centers_70) == 0x70, "JfgBlobModelInst.sphere_centers_70 mismatch");
#endif

/* Clone blob shadow state pointed to by owner->shadow_link_50->blob_1C. */
typedef struct JfgCloneBlob {
    f32 scale_00;               /* 0x00 */
#if UINTPTR_MAX > 0xFFFFFFFFU
    u32 pad_04;
#endif
    JfgBlobTexHeader *tex_header_04; /* 0x04 */
    s16 rot_x_08;               /* 0x08 */
    s16 rot_y_0A;               /* 0x0A */
    u8 flags_0C;                /* 0x0C */
    s8 max_lights_0D;                /* 0x0D */
    u8 blob_layer_0E;                /* 0x0E */
    s8 active_flag_0F;                /* 0x0F */
    u8 reserved_10[0x10];       /* 0x10..0x1F */
    OpaquePtr tex_bufs[2];      /* 0x20..0x27 */
    OpaquePtr alloc_bufs[2];    /* 0x28..0x2F */
    f32 cached_diam_30;         /* 0x30 */
    u8 tex_width_34;            /* 0x34 */
    u8 tex_height_35;           /* 0x35 */
    s8 active_buf_36;           /* 0x36 */
    u8 reserved_37;             /* 0x37 */
} JfgCloneBlob;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneBlob, tex_header_04) == 0x04, "JfgCloneBlob.tex_header_04 mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlob, flags_0C) == 0x0C, "JfgCloneBlob.flags_0C mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlob, tex_bufs) == 0x20, "JfgCloneBlob.tex_bufs mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlob, alloc_bufs) == 0x28, "JfgCloneBlob.alloc_bufs mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlob, cached_diam_30) == 0x30, "JfgCloneBlob.cached_diam_30 mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlob, tex_width_34) == 0x34, "JfgCloneBlob.tex_width_34 mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlob, active_buf_36) == 0x36, "JfgCloneBlob.active_buf_36 mismatch");
#endif

/* Clone blob shadow link at owner->shadow_link_50. */
typedef struct JfgCloneBlobLink {
    f32 scale_00;               /* 0x00 */
    u8 reserved_04[0x08];       /* 0x04..0x0B */
    u8 flags_0C;                /* 0x0C */
    u8 reserved_0D;             /* 0x0D */
    u8 blob_layer_0E;                /* 0x0E */
    u8 reserved_0F[0x0D];       /* 0x0F..0x1B */
    JfgCloneBlob *blob_1C;      /* 0x1C */
} JfgCloneBlobLink;

STATIC_ASSERT(offsetof(JfgCloneBlobLink, flags_0C) == 0x0C, "JfgCloneBlobLink.flags_0C mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlobLink, blob_layer_0E) == 0x0E, "JfgCloneBlobLink.blob_layer_0E mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneBlobLink, blob_1C) == 0x1C, "JfgCloneBlobLink.blob_1C mismatch");
#endif

/* Object instance passed to cloneBlobSetup / cloneBlobCreate. */
typedef struct JfgCloneBlobOwner {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 scale_08;               /* 0x08 */
    Vec3f pos_0C;               /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 model_idx_3A;            /* 0x3A */
    u8 reserved_3B[0x15];       /* 0x3B..0x4F */
    JfgCloneBlobLink *shadow_link_50; /* 0x50 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_54[0x18];       /* 0x54..0x6B */
#else
    u8 reserved_54[0x14];
#endif
    JfgBlobModelInst **model_insts_6C; /* 0x6C */
} JfgCloneBlobOwner;

STATIC_ASSERT(offsetof(JfgCloneBlobOwner, scale_08) == 0x08, "JfgCloneBlobOwner.scale_08 mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlobOwner, pos_0C) == 0x0C, "JfgCloneBlobOwner.pos_0C mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlobOwner, model_idx_3A) == 0x3A, "JfgCloneBlobOwner.model_idx_3A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneBlobOwner, shadow_link_50) == 0x50, "JfgCloneBlobOwner.shadow_link_50 mismatch");
STATIC_ASSERT(offsetof(JfgCloneBlobOwner, model_insts_6C) == 0x6C, "JfgCloneBlobOwner.model_insts_6C mismatch");
#endif

/* Animseq model definition slice for attachment points. */
typedef struct JfgAnimseqModelData {
    u8 reserved_00[0x2D];       /* 0x00..0x2C */
    u8 attach_count_2D;         /* 0x2D */
} JfgAnimseqModelData;

STATIC_ASSERT(offsetof(JfgAnimseqModelData, attach_count_2D) == 0x2D, "JfgAnimseqModelData.attach_count_2D mismatch");

/* Animseq model instance slice. */
typedef struct Wave8ModsObjectsJfgAnimseqModelInst {
    JfgAnimseqModelData *model_data_00; /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x64];       /* 0x04..0x67 */
#else
    u8 reserved_04[0x60];
#endif
    Vec3f *attach_points_68;    /* 0x68 */
} Wave8ModsObjectsJfgAnimseqModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgAnimseqModelInst, attach_points_68) == 0x68, "JfgAnimseqModelInst.attach_points_68 mismatch");
#endif

/* Special actor extra attachment transform at actor->extra_68. */
typedef struct JfgAnimseqExtraBonePos {
    u8 reserved_00[0x40];       /* 0x00..0x3F */
    Vec3f bone_pos_40;          /* 0x40..0x4B */
} JfgAnimseqExtraBonePos;

STATIC_ASSERT(offsetof(JfgAnimseqExtraBonePos, bone_pos_40) == 0x40, "JfgAnimseqExtraBonePos.bone_pos_40 mismatch");

/* Animseq actor object slice used by animseqFireBullet / animseqReleaseBits. */
typedef struct JfgAnimseqActor {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 model_idx_3A;            /* 0x3A */
    u8 reserved_3B[0x0D];       /* 0x3B..0x47 */
    s16 obj_type_48;            /* 0x48 */
    s16 model_id_4A;            /* 0x4A */
    u8 reserved_4C[0x08];       /* 0x4C..0x53 */
    f32 *alpha_ptr_54;          /* 0x54 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_58[0x10];       /* 0x58..0x67 */
#else
    u8 reserved_58[0x0C];
#endif
    JfgAnimseqExtraBonePos *extra_68; /* 0x68 */
    Wave8ModsObjectsJfgAnimseqModelInst **model_insts_6C; /* 0x6C */
} JfgAnimseqActor;

STATIC_ASSERT(offsetof(JfgAnimseqActor, pos) == 0x0C, "JfgAnimseqActor.pos mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqActor, model_idx_3A) == 0x3A, "JfgAnimseqActor.model_idx_3A mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqActor, obj_type_48) == 0x48, "JfgAnimseqActor.obj_type_48 mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqActor, model_id_4A) == 0x4A, "JfgAnimseqActor.model_id_4A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimseqActor, alpha_ptr_54) == 0x54, "JfgAnimseqActor.alpha_ptr_54 mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqActor, extra_68) == 0x68, "JfgAnimseqActor.extra_68 mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqActor, model_insts_6C) == 0x6C, "JfgAnimseqActor.model_insts_6C mismatch");
#endif

/* Setup record passed to objSetupObject for fired bullets (36 bytes). */
typedef struct JfgAnimseqBulletSetup {
    s16 type_id;                /* 0x00 */
    s8 sub_type;                /* 0x02 */
    s8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 bullet_type;             /* 0x0A */
    s8 flags_byte;              /* 0x0B */
    s16 yaw;                    /* 0x0C */
    s16 pitch;                  /* 0x0E */
    s8 zero_10;                 /* 0x10 */
    s8 zero_11;                 /* 0x11 */
    s8 zero_12;                 /* 0x12 */
    s8 owner_flag_13;                 /* 0x13 */
    f32 speed;                  /* 0x14 */
    OpaquePtr owner;            /* 0x18 */
    s32 zero_1C;                /* 0x1C */
    s32 zero_20;                /* 0x20 */
} JfgAnimseqBulletSetup;

STATIC_ASSERT(offsetof(JfgAnimseqBulletSetup, pos_x) == 0x04, "JfgAnimseqBulletSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqBulletSetup, bullet_type) == 0x0A, "JfgAnimseqBulletSetup.bullet_type mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqBulletSetup, speed) == 0x14, "JfgAnimseqBulletSetup.speed mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqBulletSetup, owner) == 0x18, "JfgAnimseqBulletSetup.owner mismatch");

/* Setup record passed to objSetupObject for muzzle flashes (12 bytes). */
typedef struct JfgAnimseqMuzzleSetup {
    s16 type_id;                /* 0x00 */
    s8 sub_type;                /* 0x02 */
    s8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s8 bone_idx;                /* 0x0A */
    s8 flash_mode;              /* 0x0B */
} JfgAnimseqMuzzleSetup;

STATIC_ASSERT(sizeof(JfgAnimseqMuzzleSetup) == 0x0C, "JfgAnimseqMuzzleSetup must be 12 bytes");
STATIC_ASSERT(offsetof(JfgAnimseqMuzzleSetup, bone_idx) == 0x0A, "JfgAnimseqMuzzleSetup.bone_idx mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqMuzzleSetup, flash_mode) == 0x0B, "JfgAnimseqMuzzleSetup.flash_mode mismatch");

/* Spawned projectile/muzzle object returned by objSetupObject. */
typedef struct JfgAnimseqSpawnedObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    s32 state_3C;               /* 0x3C */
    u8 reserved_40[0x48];       /* 0x40..0x87 */
    OpaquePtr owner_88;         /* 0x88 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    s32 active_8C;              /* 0x8C */
#else
    s32 active_8C;
#endif
} JfgAnimseqSpawnedObj;

STATIC_ASSERT(offsetof(JfgAnimseqSpawnedObj, state_3C) == 0x3C, "JfgAnimseqSpawnedObj.state_3C mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqSpawnedObj, owner_88) == 0x88, "JfgAnimseqSpawnedObj.owner_88 mismatch");

/* Object slice passed to animseqMuzzleFlash. */
typedef struct JfgAnimseqMuzzleObj {
    u8 reserved_00[0x4A];       /* 0x00..0x49 */
    s16 model_id_4A;            /* 0x4A */
    u8 reserved_4C[0x1C];       /* 0x4C..0x67 */
    s32 *model_inst_68;         /* 0x68 */
} JfgAnimseqMuzzleObj;

STATIC_ASSERT(offsetof(JfgAnimseqMuzzleObj, model_id_4A) == 0x4A, "JfgAnimseqMuzzleObj.model_id_4A mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqMuzzleObj, model_inst_68) == 0x68, "JfgAnimseqMuzzleObj.model_inst_68 mismatch");

/* 8-byte muzzle orientation preset in gMod047_animseqmuzzleflash_data_1..6. */
typedef struct JfgMuzzleAngles {
    s16 rx;                     /* 0x00 */
    s16 ry;                     /* 0x02 */
    s16 rz;                     /* 0x04 */
    s16 reserved_06;            /* 0x06 */
} JfgMuzzleAngles;

STATIC_ASSERT(sizeof(JfgMuzzleAngles) == 8, "JfgMuzzleAngles must be 8 bytes");

/* 24-byte transform input passed to mathRpyXyzMtx. */
typedef struct JfgAnimseqTransform {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 reserved_06;            /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgAnimseqTransform;

STATIC_ASSERT(sizeof(JfgAnimseqTransform) == 0x18, "JfgAnimseqTransform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgAnimseqTransform, scale) == 0x08, "JfgAnimseqTransform.scale mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqTransform, pos) == 0x0C, "JfgAnimseqTransform.pos mismatch");

/* Animation path entry referenced by animpath[path_idx]. */
typedef struct Wave8ModsObjectsJfgAnimPathEntry {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    JfgAnimseqActor *actor_08;  /* 0x08 */
} Wave8ModsObjectsJfgAnimPathEntry;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgAnimPathEntry, actor_08) == 0x08, "JfgAnimPathEntry.actor_08 mismatch");

/* 12-byte caption overlay slot in gMod047_animseqmuzzleflash_bss_1..9. */
typedef struct JfgAnimseqCaption {
    s16 timer;                  /* 0x00 */
    u16 text_id;                /* 0x02 */
    u16 x;                      /* 0x04 */
    u16 y;                      /* 0x06 */
    u8 r;                       /* 0x08 */
    u8 g;                       /* 0x09 */
    u8 b;                       /* 0x0A */
    u8 alpha;                   /* 0x0B */
} JfgAnimseqCaption;

STATIC_ASSERT(sizeof(JfgAnimseqCaption) == 0x0C, "JfgAnimseqCaption must be 12 bytes");
STATIC_ASSERT(offsetof(JfgAnimseqCaption, text_id) == 0x02, "JfgAnimseqCaption.text_id mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqCaption, r) == 0x08, "JfgAnimseqCaption.r mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqCaption, alpha) == 0x0B, "JfgAnimseqCaption.alpha mismatch");

/* Zero-cast ABI helpers for blur and clone blob operations. */
static inline BytePtr jfgB03WordToBytePtr(s32 addr_word) {
    return (BytePtr)(uintptr_t)(u32)addr_word;
}

static inline s32 jfgB03OpaqueToWord(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline s32 jfgB03S32PtrToWord(s32 *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline void jfgB03EmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline OpaquePtr jfgB03AlignUp8Plus(OpaquePtr alloc_ptr) {
    uintptr_t aligned = ((uintptr_t)alloc_ptr & ~(uintptr_t)7U) + 8U;
    return (OpaquePtr)aligned;
}

static inline u32 jfgB03BlobPaletteAddr(void) {
    return (u32)(uintptr_t)&gMod049_cloneblobsetup_data_1;
}

static inline u32 *jfgB03BlobPixelWords(JfgBlobTexHeader *hdr) {
    OpaquePtr hdr_raw = hdr;
    BytePtr bytes = hdr_raw;
    OpaquePtr pixels_raw = bytes + JFG_BLOB_TEX_HDR_BYTES;
    return pixels_raw;
}

/* Zero-cast ABI helpers for animseq operations. */
static inline Wave8ModsObjectsJfgAnimPathEntry *jfgB03GetAnimPathEntry(s32 path_idx) {
    return (Wave8ModsObjectsJfgAnimPathEntry *)(uintptr_t)animpath[path_idx];
}

static inline JfgAnimseqSpawnedObj *jfgB03SetupObject(OpaquePtr setup_raw) {
    s16 *setup_words = setup_raw;
    OpaquePtr obj_raw = objSetupObject(setup_words, 1);
    return obj_raw;
}

static inline BytePtr *jfgB03WordToBytePtrPtr(s32 addr_word) {
    return (BytePtr *)(uintptr_t)(u32)addr_word;
}

static inline s32 *jfgB03WordToS32Ptr(s32 addr_word) {
    return (s32 *)(uintptr_t)(u32)addr_word;
}

static inline OpaquePtr jfgB03OffsetBytes(OpaquePtr base, s32 byte_offset) {
    BytePtr bytes = base;
    return bytes + byte_offset;
}

static inline s32 *jfgB03MtxAsS32Ptr(Mtx44 *mtx) {
    OpaquePtr raw = mtx;
    return raw;
}

static inline const JfgMuzzleAngles *jfgB03MuzzleAnglesFromGlobal(const s32 *global_sym) {
    const void *raw = global_sym;
    return raw;
}

/* TODO: jfg_overlay_globals.h splits the 5-slot caption array into
 * gMod047_animseqmuzzleflash_bss_1..9 across s32/s16/s8/u8 declarations. */
static inline JfgAnimseqCaption *jfgB03CaptionSlots(void) {
    OpaquePtr raw = &gMod047_animseqmuzzleflash_bss_1;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B03_H */
