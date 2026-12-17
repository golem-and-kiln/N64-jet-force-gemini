#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B16_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B16_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed track lighting, animation sequence command list, and ABI adapter
 * definitions for src/game/objects/props_ops.c and
 * src/game/objects/props_9_ops.c (batch wave4b_objects_b16).
 */

/* Dynamic track lighting constants. */
#define JFG_MM_ALLOC_TAG_DEFAULT        ((s32)0xFF0000FFU)
#define JFG_TRACK_LIGHT_RAMP_COUNT      32
#define JFG_TRACK_LIGHT_INTENSITY_MAX   0xFF
#define JFG_TRACK_LIGHT_MAX_CAMERAS     2
#define JFG_TRACK_LIGHT_MODULE_17       0x17
#define JFG_TRACK_LIGHT_MODULE_1B       0x1B
#define JFG_TRACK_LIGHT_MODULE_1D       0x1D
#define JFG_TRACK_LIGHT_FADE_NONE       0xFF
#define JFG_TRACK_VTX_STRIDE_BYTES      10
#define JFG_TRACK_VTX_BLOCK_GROUP_SHIFT 4
#define JFG_TRACK_VTX_GROUP_SIZE        16

/* Animation sequence command stream constants. */
#define JFG_ANIMSEQ_END_SENTINEL        0x7F00U
#define JFG_ANIMSEQ_TIME_SCALE_CS       100.0f
#define JFG_ANIMSEQ_FRAME_RATE_HZ       60.0f
#define JFG_ANIMSEQ_FIXED_SCALE_14      16384.0f
#define JFG_ANIMSEQ_FIXED_SCALE_8       0.00390625f
#define JFG_ANIMSEQ_WEATHER_MAX         255.0f
#define JFG_ANIMSEQ_TEX_RATE_DIVISOR    6000
#define JFG_ANIMSEQ_SCROLL_SLOT_COUNT   8
#define JFG_ANIMSEQ_SCROLL_SLOT_MASK    7

#define JFG_ANIMSEQ_PATH_FLAG_ACTIVE    0x01U
#define JFG_ANIMSEQ_PATH_FLAG_CAMERA    0x02U
#define JFG_ANIMSEQ_PATH_FLAG_MASK_STOP 0x05U
#define JFG_ANIMSEQ_PATH_FLAG_CLEAR_CAM 0xFDU

#define JFG_ANIMSEQ_OBJ_TYPE_LUPUS      0x5F
#define JFG_ANIMSEQ_OBJ_TYPE_VELA       0x96
#define JFG_ANIMSEQ_OBJ_FLAG_BIT2       0x0004
#define JFG_ANIMSEQ_OBJ_FLAG_MASK_BIT2  0xFFFB
#define JFG_ANIMSEQ_OBJ_FLAG_HIDDEN     0x0400

#define JFG_ANIMSEQ_TEX_CLEAR_FLAGS     0xFFF1FFFFU
#define JFG_ANIMSEQ_TEX_FLAG_MODE1      0x00080000U
#define JFG_ANIMSEQ_TEX_FLAG_MODE2      0x00040000U

#define JFG_ANIMSEQ_SUB1C_FLAG_ACTIVE   0x08U
#define JFG_ANIMSEQ_FADE_SUBMODE_ALT    7
#define JFG_ANIMSEQ_CLEAR_HOLD_FOREVER  ((s16)-1)
#define JFG_ANIMSEQ_CLEAR_FLAG_HOLD     0x80U

#define JFG_ANIMSEQ_LEVEL_USE_SAVED     0xFFFU
#define JFG_ANIMSEQ_LEVEL_SPECIAL       0x168U
#define JFG_ANIMSEQ_LEVEL_ENDGAME       0xD4
#define JFG_ANIMSEQ_FRONT_END_MODE      5
#define JFG_ANIMSEQ_FRONT_END_PARAM     0x7F
#define JFG_ANIMSEQ_SPECIAL_MODE        0x17
#define JFG_ANIMSEQ_GAME_FLAG_A         0x5A
#define JFG_ANIMSEQ_GAME_FLAG_B         0x5B
#define JFG_ANIMSEQ_GAME_FLAG_C         0x5C
#define JFG_ANIMSEQ_CHAR_SPECIAL_3      3
#define JFG_ANIMSEQ_JOY_MASK            3U

/* Named opcodes for animseqProcessCommandList command words ((word >> 8) & 0xFF). */
typedef enum JfgAnimSeqOpcode {
    JFG_ANIMSEQ_CMD_START_PATH          = 0,
    JFG_ANIMSEQ_CMD_STOP_PATH           = 1,
    JFG_ANIMSEQ_CMD_RESET_PATH          = 2,
    JFG_ANIMSEQ_CMD_SET_CAMERA          = 3,
    JFG_ANIMSEQ_CMD_CLEAR_CAMERA        = 4,
    JFG_ANIMSEQ_CMD_HOLD_PATH           = 5,
    JFG_ANIMSEQ_CMD_SET_PATH_NODE       = 6,
    JFG_ANIMSEQ_CMD_SET_PATH_PROGRESS   = 7,
    JFG_ANIMSEQ_CMD_FADE_PATH_RATE      = 8,
    JFG_ANIMSEQ_CMD_LOCK_PATH           = 9,
    JFG_ANIMSEQ_CMD_UNLOCK_PATH         = 10,

    JFG_ANIMSEQ_CMD_SND_PLAY            = 32,
    JFG_ANIMSEQ_CMD_TUNE_PLAY           = 33,
    JFG_ANIMSEQ_CMD_TUNE_FADE           = 34,
    JFG_ANIMSEQ_CMD_TUNE_VOLUME         = 35,
    JFG_ANIMSEQ_CMD_AMBIENT_PLAY        = 36,
    JFG_ANIMSEQ_CMD_AMBIENT_FADE        = 37,
    JFG_ANIMSEQ_CMD_AMBIENT_VOLUME      = 38,
    JFG_ANIMSEQ_CMD_SLOT_SND_PLAY       = 39,
    JFG_ANIMSEQ_CMD_SLOT_SND_STOP       = 40,
    JFG_ANIMSEQ_CMD_OBJ_SND_PLAY        = 41,
    JFG_ANIMSEQ_CMD_OBJ_SND_STOP        = 42,
    JFG_ANIMSEQ_CMD_SET_PATH_PARAM28    = 43,

    JFG_ANIMSEQ_CMD_SCREEN_FADE         = 64,
    JFG_ANIMSEQ_CMD_SUBTITLE_START      = 65,
    JFG_ANIMSEQ_CMD_SUBTITLE_FREE       = 66,
    JFG_ANIMSEQ_CMD_WEATHER_INTENSITY   = 67,
    JFG_ANIMSEQ_CMD_WEATHER_WIND        = 68,
    JFG_ANIMSEQ_CMD_TRACK_FADE_FOG      = 69,
    JFG_ANIMSEQ_CMD_EXPLOSION           = 70,
    JFG_ANIMSEQ_CMD_CAM_SHAKE           = 71,
    JFG_ANIMSEQ_CMD_TRACK_TEX_RATE      = 72,
    JFG_ANIMSEQ_CMD_SCROLL_UV           = 73,
    JFG_ANIMSEQ_CMD_OVERLAY_EVT_74      = 74,
    JFG_ANIMSEQ_CMD_TRACK_FADE          = 75,
    JFG_ANIMSEQ_CMD_OVERLAY_EVT_76      = 76,
    JFG_ANIMSEQ_CMD_OVERLAY_EVT_77      = 77,

    JFG_ANIMSEQ_CMD_OBJ_ANIM_MOVE       = 96,
    JFG_ANIMSEQ_CMD_OBJ_SET_ANIM_IDX    = 97,
    JFG_ANIMSEQ_CMD_OBJ_SET_RUNTIME     = 98,
    JFG_ANIMSEQ_CMD_OBJ_CLEAR_RUNTIME   = 99,
    JFG_ANIMSEQ_CMD_OBJ_SHOW            = 100,
    JFG_ANIMSEQ_CMD_OBJ_HIDE            = 101,
    JFG_ANIMSEQ_CMD_OBJ_SET_TEMP        = 102,
    JFG_ANIMSEQ_CMD_OBJ_SET_BIT2        = 103,
    JFG_ANIMSEQ_CMD_PATH_BLEND_STEP     = 104,
    JFG_ANIMSEQ_CMD_ATTACH_BLEND_STEP   = 105,
    JFG_ANIMSEQ_CMD_PART_EVENT_106      = 106,
    JFG_ANIMSEQ_CMD_PART_EVENT_107      = 107,
    JFG_ANIMSEQ_CMD_OBJ_SET_BYTE9F      = 108,
    JFG_ANIMSEQ_CMD_OBJ_SUB50_MODE      = 109,
    JFG_ANIMSEQ_CMD_OBJ_OVERLAY_110     = 110,
    JFG_ANIMSEQ_CMD_MODEL_TEX_RATE      = 111,

    JFG_ANIMSEQ_CMD_TRAP_FLAG_1         = 116,
    JFG_ANIMSEQ_CMD_TRAP_FLAG_0         = 117,
    JFG_ANIMSEQ_CMD_SYNC_NEXT_LEVEL     = 118,
    JFG_ANIMSEQ_CMD_ENDGAME_CHECK       = 119,
    JFG_ANIMSEQ_CMD_SET_GAME_FLAG       = 120,
    JFG_ANIMSEQ_CMD_FADE_ENGINE_VAL     = 121,
    JFG_ANIMSEQ_CMD_CHANGE_LEVEL        = 122,
    JFG_ANIMSEQ_CMD_SET_PLAYING_STATE   = 123,
    JFG_ANIMSEQ_CMD_JOY_DISABLE         = 124,
    JFG_ANIMSEQ_CMD_JOY_ENABLE          = 125,
    JFG_ANIMSEQ_CMD_LOOP_SEQ            = 126
} JfgAnimSeqOpcode;

/* Sub-commands for JFG_ANIMSEQ_CMD_OBJ_SUB50_MODE (opcode 109). */
typedef enum JfgAnimSeqSub50Mode {
    JFG_ANIMSEQ_SUB50_CMD_0             = 0,
    JFG_ANIMSEQ_SUB50_CMD_1             = 1,
    JFG_ANIMSEQ_SUB50_CMD_2             = 2,
    JFG_ANIMSEQ_SUB50_CMD_3             = 3,
    JFG_ANIMSEQ_SUB50_CMD_4             = 4,
    JFG_ANIMSEQ_SUB50_CMD_5             = 5,
    JFG_ANIMSEQ_SUB50_CMD_6             = 6,
    JFG_ANIMSEQ_SUB50_CMD_7             = 7,
    JFG_ANIMSEQ_SUB50_CMD_8             = 8,
    JFG_ANIMSEQ_SUB50_COUNT             = 9
} JfgAnimSeqSub50Mode;

/* Sub-modes for JFG_ANIMSEQ_CMD_MODEL_TEX_RATE (opcode 111). */
typedef enum JfgAnimSeqTexFlagMode {
    JFG_ANIMSEQ_TEX_MODE_SET_BIT19      = 1,
    JFG_ANIMSEQ_TEX_MODE_SET_BIT18      = 2
} JfgAnimSeqTexFlagMode;

/* -------------------------------------------------------------------------- */
/* Track lighting structs (props_ops.c)                                        */
/* -------------------------------------------------------------------------- */

/* 10-byte track vertex with 16-bit position and RGBA8 vertex color. */
typedef struct JfgB16TrackVertex {
    s16 x;                              /* 0x00 */
    s16 y;                              /* 0x02 */
    s16 z;                              /* 0x04 */
    u8 r;                               /* 0x06 */
    u8 g;                               /* 0x07 */
    u8 b;                               /* 0x08 */
    u8 a;                               /* 0x09 */
} JfgB16TrackVertex;

STATIC_ASSERT(sizeof(JfgB16TrackVertex) == JFG_TRACK_VTX_STRIDE_BYTES, "JfgB16TrackVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgB16TrackVertex, r) == 0x06, "JfgB16TrackVertex.r offset mismatch");

/* Dynamic lighting backing store allocated per track block at block->light_buf. */
typedef struct JfgB16TrackLightBuf {
    u8 *base_colors;                    /* 0x00 */
    u16 *lit_mask_words;                /* 0x04 */
} JfgB16TrackLightBuf;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB16TrackLightBuf, lit_mask_words) == 0x04, "JfgB16TrackLightBuf.lit_mask_words offset mismatch");
#endif

/* Double-buffered vertex copy pair per track block stored in gEngineDataVar_71. */
typedef struct JfgB16TrackVertexPair {
    JfgB16TrackVertex *buffers[2];      /* 0x00, 0x04 */
} JfgB16TrackVertexPair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB16TrackVertexPair) == 0x08, "JfgB16TrackVertexPair must be 8 bytes");
#endif

/* 72-byte (0x48) track block record stored in track->blocks. */
typedef struct JfgB16TrackBlock {
    JfgB16TrackVertex *vertices;        /* 0x00 */
    u8 reserved_04[0x20];               /* 0x04..0x23 */
    s16 vtx_count;                      /* 0x24 */
    u8 reserved_26[0x0C];               /* 0x26..0x31 */
    u8 lit_flags;                       /* 0x32 */
    u8 reserved_33;                     /* 0x33 */
    JfgB16TrackLightBuf *light_buf;     /* 0x34 */
    u8 reserved_38[0x10];               /* 0x38..0x47 */
} JfgB16TrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB16TrackBlock, vtx_count) == 0x24, "JfgB16TrackBlock.vtx_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackBlock, lit_flags) == 0x32, "JfgB16TrackBlock.lit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackBlock, light_buf) == 0x34, "JfgB16TrackBlock.light_buf offset mismatch");
STATIC_ASSERT(sizeof(JfgB16TrackBlock) == 0x48, "JfgB16TrackBlock must be 72 bytes");
#endif

/* Track texture descriptor referenced by track->textures[idx] and model->textures[idx]. */
typedef struct JfgB16TrackTex {
    u8 reserved_00[0x06];               /* 0x00..0x05 */
    s16 flags_06;                       /* 0x06 */
    u8 reserved_08[0x0C];               /* 0x08..0x13 */
    s16 anim_rate_14;                   /* 0x14 */
} JfgB16TrackTex;

STATIC_ASSERT(offsetof(JfgB16TrackTex, flags_06) == 0x06, "JfgB16TrackTex.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackTex, anim_rate_14) == 0x14, "JfgB16TrackTex.anim_rate_14 offset mismatch");

/* 8-byte track texture slot entry. */
typedef struct JfgB16TrackTexSlot {
    JfgB16TrackTex *tex;                /* 0x00 */
    u32 flags;                          /* 0x04 */
} JfgB16TrackTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB16TrackTexSlot) == 0x08, "JfgB16TrackTexSlot must be 8 bytes");
#endif

/* Loaded level track geometry header pointed to by global `track` / trackGetTrack(). */
typedef struct JfgB16TrackHeader {
    JfgB16TrackTexSlot *textures;       /* 0x00 */
    JfgB16TrackBlock *blocks;           /* 0x04 */
    u8 reserved_08[0x10];               /* 0x08..0x17 */
    s16 tex_count;                      /* 0x18 */
    s16 block_count;                    /* 0x1A */
} JfgB16TrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB16TrackHeader, blocks) == 0x04, "JfgB16TrackHeader.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackHeader, tex_count) == 0x18, "JfgB16TrackHeader.tex_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackHeader, block_count) == 0x1A, "JfgB16TrackHeader.block_count offset mismatch");
#endif

/* 128-byte (0x80) dynamic point light descriptor. */
typedef struct JfgB16TrackLight {
    Vec3f pos;                                          /* 0x00 */
    f32 radius;                                         /* 0x0C */
    f32 inner_radius;                                   /* 0x10 */
    f32 radius_sq;                                      /* 0x14 */
    f32 inner_radius_sq;                                /* 0x18 */
    f32 falloff_scale;                                  /* 0x1C */
    u8 color_ramp[JFG_TRACK_LIGHT_RAMP_COUNT][3];       /* 0x20..0x7F */
} JfgB16TrackLight;

STATIC_ASSERT(offsetof(JfgB16TrackLight, radius) == 0x0C, "JfgB16TrackLight.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackLight, inner_radius) == 0x10, "JfgB16TrackLight.inner_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackLight, radius_sq) == 0x14, "JfgB16TrackLight.radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackLight, inner_radius_sq) == 0x18, "JfgB16TrackLight.inner_radius_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackLight, falloff_scale) == 0x1C, "JfgB16TrackLight.falloff_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgB16TrackLight, color_ramp) == 0x20, "JfgB16TrackLight.color_ramp offset mismatch");
STATIC_ASSERT(sizeof(JfgB16TrackLight) == 0x80, "JfgB16TrackLight must be 128 bytes");

/* -------------------------------------------------------------------------- */
/* Animation sequence structs (props_9_ops.c)                                  */
/* -------------------------------------------------------------------------- */

/* 8-byte screen clear/fade descriptor passed to setupClearScreen. */
typedef struct JfgAnimSeqClearScreenDesc {
    u8 flags;                           /* 0x00 */
    u8 r;                               /* 0x01 */
    u8 g;                               /* 0x02 */
    u8 b;                               /* 0x03 */
    s16 fade_in_frames;                 /* 0x04 */
    s16 hold_frames;                    /* 0x06 */
} JfgAnimSeqClearScreenDesc;

STATIC_ASSERT(sizeof(JfgAnimSeqClearScreenDesc) == 0x08, "JfgAnimSeqClearScreenDesc must be 8 bytes");
STATIC_ASSERT(offsetof(JfgAnimSeqClearScreenDesc, fade_in_frames) == 0x04, "JfgAnimSeqClearScreenDesc.fade_in_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqClearScreenDesc, hold_frames) == 0x06, "JfgAnimSeqClearScreenDesc.hold_frames offset mismatch");

/* 20-byte (0x14) texture UV scroll entry stored in animscroll[0..7]. */
typedef struct JfgAnimSeqScrollEntry {
    s8 mode;                            /* 0x00 */
    u8 reserved_01;                     /* 0x01 */
    s16 frames;                         /* 0x02 */
    s32 u_cur;                          /* 0x04 */
    s32 u_step;                         /* 0x08 */
    s32 v_cur;                          /* 0x0C */
    s32 v_step;                         /* 0x10 */
} JfgAnimSeqScrollEntry;

STATIC_ASSERT(sizeof(JfgAnimSeqScrollEntry) == 0x14, "JfgAnimSeqScrollEntry must be 20 bytes");
STATIC_ASSERT(offsetof(JfgAnimSeqScrollEntry, frames) == 0x02, "JfgAnimSeqScrollEntry.frames offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqScrollEntry, u_step) == 0x08, "JfgAnimSeqScrollEntry.u_step offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqScrollEntry, v_step) == 0x10, "JfgAnimSeqScrollEntry.v_step offset mismatch");

/* 12-byte attachment blend entry referenced by obj->attach_list[slot]. */
typedef struct JfgAnimSeqAttachEntry {
    OpaquePtr attach_obj_00;                   /* 0x00 */
    u8 cur_anim_id;                        /* 0x04 */
    u8 prev_anim_id;                        /* 0x05 */
    s8 target_anim_id;                        /* 0x06 */
    s8 blend_timer;                        /* 0x07 */
    s8 blend_duration;                        /* 0x08 */
    u8 reserved_09[3];                  /* 0x09..0x0B */
} JfgAnimSeqAttachEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimSeqAttachEntry) == 0x0C, "JfgAnimSeqAttachEntry must be 12 bytes");
STATIC_ASSERT(offsetof(JfgAnimSeqAttachEntry, blend_duration) == 0x08, "JfgAnimSeqAttachEntry.blend_duration offset mismatch");
#endif

/* Sub-object slice referenced by sub50->sub_1C (+0x1C). */
typedef struct JfgAnimSeqSub1C {
    f32 val_00;                         /* 0x00 */
    u8 reserved_04[0x08];               /* 0x04..0x0B */
    u8 flags_0C;                        /* 0x0C */
    s8 param_0D;                        /* 0x0D */
    u8 reserved_0E[0x9E];               /* 0x0E..0xAB */
    f32 val_AC;                         /* 0xAC */
    u8 reserved_B0[0x0A];               /* 0xB0..0xB9 */
    s8 blend_mode_BA;                        /* 0xBA */
} JfgAnimSeqSub1C;

STATIC_ASSERT(offsetof(JfgAnimSeqSub1C, flags_0C) == 0x0C, "JfgAnimSeqSub1C.flags_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqSub1C, val_AC) == 0xAC, "JfgAnimSeqSub1C.val_AC offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqSub1C, blend_mode_BA) == 0xBA, "JfgAnimSeqSub1C.blend_mode_BA offset mismatch");

/* Sub-object slice referenced by obj->sub_50 (+0x50). */
typedef struct JfgAnimSeqSub50 {
    f32 val_00;                         /* 0x00 */
    u8 reserved_04[0x08];               /* 0x04..0x0B */
    s8 mode_0C;                         /* 0x0C */
    s8 param_0D;                        /* 0x0D */
    u8 reserved_0E[0x0E];               /* 0x0E..0x1B */
    JfgAnimSeqSub1C *sub_1C;            /* 0x1C */
} JfgAnimSeqSub50;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimSeqSub50, mode_0C) == 0x0C, "JfgAnimSeqSub50.mode_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqSub50, sub_1C) == 0x1C, "JfgAnimSeqSub50.sub_1C offset mismatch");
#endif

/* Model header slice referenced by model_slot->model (+0x00). */
typedef struct JfgAnimSeqModelHeader {
    u8 reserved_00[0x10];               /* 0x00..0x0F */
    u8 tex_slot_count;                  /* 0x10 */
    u8 reserved_11[0x07];               /* 0x11..0x17 */
    JfgB16TrackTexSlot *textures;       /* 0x18 */
} JfgAnimSeqModelHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimSeqModelHeader, tex_slot_count) == 0x10, "JfgAnimSeqModelHeader.tex_slot_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqModelHeader, textures) == 0x18, "JfgAnimSeqModelHeader.textures offset mismatch");
#endif

/* Model slot entry referenced by obj->model_slots[idx]. */
typedef struct JfgAnimSeqModelSlot {
    JfgAnimSeqModelHeader *model;       /* 0x00 */
    u8 reserved_04[0x70];               /* 0x04..0x73 */
    JfgB16TrackTexSlot *tex_refs;       /* 0x74 */
} JfgAnimSeqModelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimSeqModelSlot, tex_refs) == 0x74, "JfgAnimSeqModelSlot.tex_refs offset mismatch");
#endif

/* Object definition header slice referenced by obj->def (+0x40). */
typedef struct JfgAnimSeqObjDef {
    u8 reserved_00[0x1F];               /* 0x00..0x1E */
    s8 part_count;                      /* 0x1F */
    u8 reserved_20[0x05];               /* 0x20..0x24 */
    s8 count_25;                        /* 0x25 */
    u8 count_26;                        /* 0x26 */
    u8 reserved_27[0x35];               /* 0x27..0x5B */
    f32 val_5C;                         /* 0x5C */
} JfgAnimSeqObjDef;

STATIC_ASSERT(offsetof(JfgAnimSeqObjDef, part_count) == 0x1F, "JfgAnimSeqObjDef.part_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObjDef, count_25) == 0x25, "JfgAnimSeqObjDef.count_25 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObjDef, count_26) == 0x26, "JfgAnimSeqObjDef.count_26 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObjDef, val_5C) == 0x5C, "JfgAnimSeqObjDef.val_5C offset mismatch");

/* Object instance slice controlled by animation sequences. */
typedef struct JfgAnimSeqObj {
    u8 reserved_00[0x06];               /* 0x00..0x05 */
    s16 flags_06;                       /* 0x06 */
    u8 reserved_08[0x04];               /* 0x08..0x0B */
    Vec3f pos;                          /* 0x0C */
    u8 reserved_18[0x21];               /* 0x18..0x38 */
    s8 prev_anim_id;                        /* 0x39 */
    s8 anim_idx_3A;                     /* 0x3A */
    u8 reserved_3B[0x05];               /* 0x3B..0x3F */
    JfgAnimSeqObjDef *def;              /* 0x40 */
    u8 reserved_44[0x04];               /* 0x44..0x47 */
    s16 obj_type;                       /* 0x48 */
    u8 reserved_4A[0x06];               /* 0x4A..0x4F */
    JfgAnimSeqSub50 *sub_50;            /* 0x50 */
    u8 reserved_54[0x14];               /* 0x54..0x67 */
    JfgAnimSeqAttachEntry *attach_list; /* 0x68 */
    JfgAnimSeqModelSlot **model_slots;  /* 0x6C */
    u8 reserved_70[0x04];               /* 0x70..0x73 */
    OpaquePtr *part_ptrs_74;            /* 0x74 */
    OpaquePtr *part_ptrs_78;            /* 0x78 */
    u8 reserved_7C[0x08];               /* 0x7C..0x83 */
    s32 runtime_flags;                  /* 0x84 */
    s32 snd_handle_88;                  /* 0x88 */
    s32 anim_temp_val;                       /* 0x8C */
    u8 reserved_90[0x0F];               /* 0x90..0x9E */
    u8 anim_flags_9F;                        /* 0x9F */
} JfgAnimSeqObj;

STATIC_ASSERT(offsetof(JfgAnimSeqObj, flags_06) == 0x06, "JfgAnimSeqObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, pos) == 0x0C, "JfgAnimSeqObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, prev_anim_id) == 0x39, "JfgAnimSeqObj.prev_anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, anim_idx_3A) == 0x3A, "JfgAnimSeqObj.anim_idx_3A offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimSeqObj, def) == 0x40, "JfgAnimSeqObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, obj_type) == 0x48, "JfgAnimSeqObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, sub_50) == 0x50, "JfgAnimSeqObj.sub_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, attach_list) == 0x68, "JfgAnimSeqObj.attach_list offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, model_slots) == 0x6C, "JfgAnimSeqObj.model_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, part_ptrs_74) == 0x74, "JfgAnimSeqObj.part_ptrs_74 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, part_ptrs_78) == 0x78, "JfgAnimSeqObj.part_ptrs_78 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, runtime_flags) == 0x84, "JfgAnimSeqObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, snd_handle_88) == 0x88, "JfgAnimSeqObj.snd_handle_88 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, anim_temp_val) == 0x8C, "JfgAnimSeqObj.anim_temp_val offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqObj, anim_flags_9F) == 0x9F, "JfgAnimSeqObj.anim_flags_9F offset mismatch");
#endif

/* Animation path entry stored in animpath[id]. */
typedef struct JfgAnimSeqPath {
    u8 reserved_00;                     /* 0x00 */
    u8 remaining_nodes;                 /* 0x01 */
    u8 reserved_02[0x0A];               /* 0x02..0x0B */
    f32 rate_0C;                        /* 0x0C */
    f32 progress_10;                    /* 0x10 */
    u8 cur_06;                          /* 0x14 */
    u8 cur_07;                          /* 0x15 */
    u8 flags_16;                        /* 0x16 */
    u8 reserved_17[0x0D];               /* 0x17..0x23 */
    u8 prev_anim_id;                        /* 0x24 */
    u8 cur_anim_id;                        /* 0x25 */
    s8 blend_duration;                        /* 0x26 */
    s8 blend_timer;                        /* 0x27 */
    s8 path_byte_28;                        /* 0x28 */
    s8 path_byte_29;                        /* 0x29 */
    s16 fade_frames_2A;                 /* 0x2A */
    f32 rate_cur_2C;                    /* 0x2C */
    f32 rate_step_30;                   /* 0x30 */
} JfgAnimSeqPath;

/* Separate 32-bit pointer-aligned view for JfgAnimSeqPath::obj at +0x08. */
typedef struct JfgAnimSeqPathHdr {
    u8 reserved_00[0x08];               /* 0x00..0x07 */
    JfgAnimSeqObj *obj;                 /* 0x08 */
} JfgAnimSeqPathHdr;

STATIC_ASSERT(offsetof(JfgAnimSeqPath, remaining_nodes) == 0x01, "JfgAnimSeqPath.remaining_nodes offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, rate_0C) == 0x0C, "JfgAnimSeqPath.rate_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, progress_10) == 0x10, "JfgAnimSeqPath.progress_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, cur_06) == 0x14, "JfgAnimSeqPath.cur_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, cur_07) == 0x15, "JfgAnimSeqPath.cur_07 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, flags_16) == 0x16, "JfgAnimSeqPath.flags_16 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, prev_anim_id) == 0x24, "JfgAnimSeqPath.prev_anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, cur_anim_id) == 0x25, "JfgAnimSeqPath.cur_anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, blend_duration) == 0x26, "JfgAnimSeqPath.blend_duration offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, blend_timer) == 0x27, "JfgAnimSeqPath.blend_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, path_byte_28) == 0x28, "JfgAnimSeqPath.path_byte_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, path_byte_29) == 0x29, "JfgAnimSeqPath.path_byte_29 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, fade_frames_2A) == 0x2A, "JfgAnimSeqPath.fade_frames_2A offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, rate_cur_2C) == 0x2C, "JfgAnimSeqPath.rate_cur_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimSeqPath, rate_step_30) == 0x30, "JfgAnimSeqPath.rate_step_30 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimSeqPathHdr, obj) == 0x08, "JfgAnimSeqPathHdr.obj offset mismatch");
#endif

/* -------------------------------------------------------------------------- */
/* Typed global accessors & ABI adapters (zero casts in .c files)              */
/* -------------------------------------------------------------------------- */

static inline JfgB16TrackHeader *jfgB16GetTrackHeader(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline JfgB16TrackHeader *jfgB16GetAnimSeqTrack(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline JfgB16TrackLight *jfgB16GetTrackLightPool(void) {
    return gEngineDataVar_69;
}

static inline JfgB16TrackVertexPair *jfgB16GetTrackLightBackupTable(void) {
    return gEngineDataVar_71;
}

static inline OpaquePtr jfgB16GetAnimPathSlot(u32 idx) {
    OpaquePtr raw = animpath;
    OpaquePtr *table = raw;
    return table[idx];
}

static inline JfgAnimSeqPath *jfgB16PathFromOpaque(OpaquePtr raw) {
    return raw;
}

static inline JfgAnimSeqObj *jfgB16PathGetObj(OpaquePtr path_raw) {
    JfgAnimSeqPathHdr *hdr = path_raw;
    return hdr->obj;
}

static inline s32 *jfgB16GetAnimSndSlots(void) {
    OpaquePtr raw = &gEngineStateVar_577;
    return raw;
}

static inline JfgAnimSeqScrollEntry *jfgB16GetAnimScrollTable(void) {
    OpaquePtr raw = &animscroll;
    return raw;
}

static inline u16 *jfgB16GetAnimSeqStartCmdPtr(void) {
    return (u16 *)(uintptr_t)gEngineDataVar_501;
}

static inline void jfgB16SetAnimCameraFromObj(JfgAnimSeqObj *obj) {
    animcamera = (u32)(uintptr_t)obj;
}

/* TODO: binary passes pointer in $a0; game_api.h types mmFree(void). */
static inline void jfgB16MmFree(OpaquePtr ptr) {
    (void)ptr;
    mmFree();
}

/* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
static inline void jfgB16AmSndStop(s32 handle) {
    (void)handle;
    amSndStop();
}

static inline void jfgB16AmSndPlayXYZ(
    u16 sound_id,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    u8 flags,
    s32 *handle_out
) {
    u32 x_bits = 0U;
    u32 z_bits = 0U;
    memcpy(&x_bits, &pos_x, sizeof(x_bits));
    memcpy(&z_bits, &pos_z, sizeof(z_bits));
    (void)amSndPlayXYZ(sound_id, (s32)x_bits, pos_y, (s32)z_bits, flags, handle_out);
}

static inline void jfgB16SetupClearScreen(JfgAnimSeqClearScreenDesc *desc) {
    OpaquePtr raw = desc;
    BytePtr byte_ptr = raw;
    (void)setupClearScreen(byte_ptr);
}

/* TODO: overlay runlink call passes (&gEngineStateVar_128, track, param);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapUpdateTrackLighting(BytePtr vis_flags, OpaquePtr track_raw, s32 param) {
    (void)TrapDanglingJump(vis_flags, track_raw, (f32)param);
}

/* TODO: overlay runlink call passes (gOsRomBase);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline s32 jfgB16TrapCheckAnimSeqActive(void) {
    return TrapDanglingJump((OpaquePtr)(uintptr_t)gOsRomBase, NULL, 0.0f);
}

/* TODO: overlay runlink call passes (path, f32_bits(time_delta));
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqPathStart(OpaquePtr path_raw, f32 time_delta) {
    u32 delta_bits = 0U;
    memcpy(&delta_bits, &time_delta, sizeof(delta_bits));
    (void)TrapDanglingJump(path_raw, (s32 *)(uintptr_t)delta_bits, 0.0f);
}

/* TODO: overlay runlink call passes (r, g, b, alpha, dur_frames);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqFade(u8 r, u8 g, u8 b, s32 alpha, s32 dur_frames) {
    (void)alpha;
    (void)dur_frames;
    (void)TrapDanglingJump((OpaquePtr)(uintptr_t)r, (s32 *)(uintptr_t)g, (f32)b);
}

/* TODO: overlay runlink call passes (arg, p1, p2, p3, p4);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqOverlay74Ext(u32 arg, s32 p1, s32 p2, s32 p3, s32 p4) {
    (void)p3;
    (void)p4;
    (void)TrapDanglingJump((OpaquePtr)(uintptr_t)arg, (s32 *)(intptr_t)p1, (f32)p2);
}

/* TODO: overlay runlink call passes (arg);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqOverlay74Simple(u32 arg) {
    (void)TrapDanglingJump((OpaquePtr)(uintptr_t)arg, NULL, 0.0f);
}

/* TODO: overlay runlink call passes (arg, p1, p2, p3, p4, p5, p6, p7, p8);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqOverlay76(
    u32 arg,
    s32 p1,
    s32 p2,
    s32 p3,
    s32 p4,
    s32 p5,
    s32 p6,
    u16 p7,
    u16 p8
) {
    (void)p3;
    (void)p4;
    (void)p5;
    (void)p6;
    (void)p7;
    (void)p8;
    (void)TrapDanglingJump((OpaquePtr)(uintptr_t)arg, (s32 *)(intptr_t)p1, (f32)p2);
}

/* TODO: overlay runlink call passes (w4, dur_cs_int, w8, wA, wC_hi, wC_lo, arg);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqOverlay77(
    u16 w4,
    s32 dur_cs_int,
    u16 w8,
    u16 wA,
    s32 wC_hi,
    s32 wC_lo,
    u32 arg
) {
    (void)wA;
    (void)wC_hi;
    (void)wC_lo;
    (void)arg;
    (void)TrapDanglingJump((OpaquePtr)(uintptr_t)w4, (s32 *)(intptr_t)dur_cs_int, (f32)w8);
}

/* TODO: overlay runlink call passes (part_ptr, p1, p2, p3, w8, f_val, mode);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqPartEvent(
    OpaquePtr part_ptr,
    s32 p1,
    s32 p2,
    s32 p3,
    u16 w8,
    f32 f_val,
    s32 mode
) {
    (void)p3;
    (void)w8;
    (void)f_val;
    (void)mode;
    (void)TrapDanglingJump(part_ptr, (s32 *)(intptr_t)p1, (f32)p2);
}

/* TODO: overlay runlink call passes (obj, p1, p2, w6, w8, wA, frames);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqObjCmd110(
    JfgAnimSeqObj *obj,
    s32 p1,
    s32 p2,
    u16 w6,
    u16 w8,
    u16 wA,
    s32 frames
) {
    (void)w6;
    (void)w8;
    (void)wA;
    (void)frames;
    (void)TrapDanglingJump(obj, (s32 *)(intptr_t)p1, (f32)p2);
}

/* TODO: overlay runlink call passes (flag);
 * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
static inline void jfgB16TrapAnimSeqFlag(s32 flag) {
    (void)TrapDanglingJump((OpaquePtr)(intptr_t)flag, NULL, 0.0f);
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B16_H */
