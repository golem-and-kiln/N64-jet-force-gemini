#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B02_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B02_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_10_ops.c and
 * src/game/modules/objects/mod_objects_11.c (batch wave8_mods_objects_b02).
 */

/* Lock-on, scroller, light-changer, and path update constants. */
#define JFG_ANIMSEQ_LOCKON_SLOTS         8
#define JFG_ANIMSEQ_LOCKON_RINGS         3
#define JFG_ANIMSEQ_LOCKON_RECTS         8
#define JFG_ANIMSEQ_LOCKON_BASE_ALPHA    0xA0
#define JFG_ANIMSEQ_LOCKON_ALPHA_STEP    0x34
#define JFG_ANIMSEQ_SCROLL_SLOTS         8
#define JFG_ANIMSEQ_SCROLL_EMPTY         0xFFU
#define JFG_ANIMSEQ_LIGHT_SLOTS          12

/* Runlink module IDs checked during track fade updates. */
#define JFG_ANIMSEQ_MOD_MANTIS_LIGHTING  0x27
#define JFG_ANIMSEQ_MOD_DAY              0x17
#define JFG_ANIMSEQ_MOD_GIRL_MAGIC       0x1D

/* Fast3D / RDP opcodes used by noisy fade rendering. */
#define JFG_ANIMSEQ_GFX_OP_DL            0x06000000U
#define JFG_ANIMSEQ_GFX_OP_SETPRIMCOLOR  0xFA000000U
#define JFG_ANIMSEQ_GFX_OP_FILLRECT      0xF6000000U
#define JFG_ANIMSEQ_COLOR_WHITE          0xFFFFFFFFU

/* Path, object, and sprite flags for path stepping. */
#define JFG_ANIMSEQ_PATH_FLAG_CAMERA     0x02U
#define JFG_ANIMSEQ_PATH_FLAG_HOLD       0x04U
#define JFG_ANIMSEQ_OBJ_FLAG_XLU         0x0004
#define JFG_ANIMSEQ_OBJ_DEF_FLAG_XLU     0x0004U
#define JFG_ANIMSEQ_OBJ_TYPE_GUN_HOLDER  0x33
#define JFG_ANIMSEQ_MAX_BISECT_ITERS     9
#define JFG_ANIMSEQ_FRAMES_PER_SEC       60.0f
#define JFG_ANIMSEQ_SPRITE_MODE_FWD      9
#define JFG_ANIMSEQ_SPRITE_MODE_REV      0xB

/* Rotation modes stored in JfgB02AnimPath.rot_mode_15. */
typedef enum JfgB02AnimRotMode {
    JFG_ANIMSEQ_ROT_CURVE = 0,
    JFG_ANIMSEQ_ROT_LINEAR_RATE = 1,
    JFG_ANIMSEQ_ROT_TANGENT = 2,
    JFG_ANIMSEQ_ROT_LOOKAT = 3
} JfgB02AnimRotMode;

/* Spline channel selectors passed to animseqSampleCurve. */
typedef enum JfgB02CurveChannel {
    JFG_ANIMSEQ_CURVE_POS_X = 0,
    JFG_ANIMSEQ_CURVE_POS_Y = 1,
    JFG_ANIMSEQ_CURVE_POS_Z = 2,
    JFG_ANIMSEQ_CURVE_ROT_X = 3,
    JFG_ANIMSEQ_CURVE_ROT_Y = 4,
    JFG_ANIMSEQ_CURVE_ROT_Z = 5,
    JFG_ANIMSEQ_CURVE_SCALE = 6
} JfgB02CurveChannel;

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgB02Rect {
    s16 x0;                        /* 0x00 */
    s16 y0;                        /* 0x02 */
    s16 x1;                        /* 0x04 */
    s16 y1;                        /* 0x06 */
    u32 color;                     /* 0x08 */
} JfgB02Rect;

STATIC_ASSERT(sizeof(JfgB02Rect) == 0x0C, "JfgB02Rect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgB02Rect, x1) == 0x04, "JfgB02Rect.x1 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02Rect, y1) == 0x06, "JfgB02Rect.y1 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02Rect, color) == 0x08, "JfgB02Rect.color offset mismatch");

/* Lock-on reticle slot stored in animlockon[8] (8 bytes each). */
typedef struct JfgB02LockonSlot {
    s8 state_00;                   /* 0x00 */
    s8 ring_radii[3];              /* 0x01..0x03 */
    u8 red;                        /* 0x04 */
    u8 green;                      /* 0x05 */
    u8 blue;                       /* 0x06 */
    u8 path_id;                    /* 0x07 */
} JfgB02LockonSlot;

STATIC_ASSERT(sizeof(JfgB02LockonSlot) == 0x08, "JfgB02LockonSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgB02LockonSlot, red) == 0x04, "JfgB02LockonSlot.red offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LockonSlot, path_id) == 0x07, "JfgB02LockonSlot.path_id offset mismatch");

/* Texture scroller slot stored in animscroll[8] (20 bytes each). */
typedef struct JfgB02ScrollSlot {
    u8 tex_idx;                    /* 0x00 */
    u8 frac_uv;                    /* 0x01 */
    s16 timer;                     /* 0x02 */
    s32 u_speed;                   /* 0x04 */
    s32 u_accel;                   /* 0x08 */
    s32 v_speed;                   /* 0x0C */
    s32 v_accel;                   /* 0x10 */
} JfgB02ScrollSlot;

STATIC_ASSERT(sizeof(JfgB02ScrollSlot) == 0x14, "JfgB02ScrollSlot must be 20 bytes");
STATIC_ASSERT(offsetof(JfgB02ScrollSlot, timer) == 0x02, "JfgB02ScrollSlot.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ScrollSlot, u_speed) == 0x04, "JfgB02ScrollSlot.u_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ScrollSlot, v_speed) == 0x0C, "JfgB02ScrollSlot.v_speed offset mismatch");

/* Light changer slot stored in animlight[12] (16 bytes each). */
typedef struct JfgB02LightChanger {
    s32 target_word;               /* 0x00 */
    u8 start_r;                    /* 0x04 */
    u8 end_r;                      /* 0x05 */
    u8 start_g;                    /* 0x06 */
    u8 end_g;                      /* 0x07 */
    u8 start_b;                    /* 0x08 */
    u8 end_b;                      /* 0x09 */
    u8 start_intensity;            /* 0x0A */
    u8 end_intensity;              /* 0x0B */
    s16 remaining_time;            /* 0x0C */
    s16 total_time;                /* 0x0E */
} JfgB02LightChanger;

STATIC_ASSERT(sizeof(JfgB02LightChanger) == 0x10, "JfgB02LightChanger must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB02LightChanger, start_r) == 0x04, "JfgB02LightChanger.start_r offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LightChanger, end_intensity) == 0x0B, "JfgB02LightChanger.end_intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LightChanger, remaining_time) == 0x0C, "JfgB02LightChanger.remaining_time offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LightChanger, total_time) == 0x0E, "JfgB02LightChanger.total_time offset mismatch");

/* Target light block updated by animseqAddChangeLight / animseqUpdateLightChangers. */
typedef struct JfgB02LightTarget {
    u8 reserved_00[0x38];          /* 0x00..0x37 */
    u8 r_38;                       /* 0x38 */
    u8 g_39;                       /* 0x39 */
    u8 b_3A;                       /* 0x3A */
    u8 intensity_3B;               /* 0x3B */
    u8 reserved_3C[0x04];          /* 0x3C..0x3F */
    u8 dyn_r_40;                   /* 0x40 */
    u8 dyn_g_41;                   /* 0x41 */
    u8 dyn_b_42;                   /* 0x42 */
    u8 dyn_intensity_43;           /* 0x43 */
} JfgB02LightTarget;

STATIC_ASSERT(offsetof(JfgB02LightTarget, r_38) == 0x38, "JfgB02LightTarget.r_38 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LightTarget, intensity_3B) == 0x3B, "JfgB02LightTarget.intensity_3B offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LightTarget, dyn_r_40) == 0x40, "JfgB02LightTarget.dyn_r_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02LightTarget, dyn_intensity_43) == 0x43, "JfgB02LightTarget.dyn_intensity_43 offset mismatch");

/* 10-byte track vertex record updated during track fade. */
typedef struct JfgB02TrackVertex {
    u8 reserved_00[0x06];          /* 0x00..0x05 */
    u8 r;                          /* 0x06 */
    u8 g;                          /* 0x07 */
    u8 b;                          /* 0x08 */
    u8 a;                          /* 0x09 */
} JfgB02TrackVertex;

STATIC_ASSERT(sizeof(JfgB02TrackVertex) == 0x0A, "JfgB02TrackVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgB02TrackVertex, r) == 0x06, "JfgB02TrackVertex.r offset mismatch");

/* Per-block base RGB and word-clear table for track fade. */
typedef struct JfgB02TrackBlockFade {
    u8 *base_rgb;                  /* 0x00 */
    u16 *clear_words;              /* 0x04 */
} JfgB02TrackBlockFade;

/* 72-byte track block record (0x48 bytes per entry). */
typedef struct JfgB02TrackBlock {
    JfgB02TrackVertex *vertices;   /* 0x00 */
    u8 reserved_04[0x20];          /* 0x04..0x23 */
    s16 vtx_count;                 /* 0x24 */
    u8 reserved_26[0x0C];          /* 0x26..0x31 */
    u8 dirty_32;                   /* 0x32 */
    u8 reserved_33;                /* 0x33 */
    JfgB02TrackBlockFade *fade_data; /* 0x34 */
    u8 reserved_38[0x10];          /* 0x38..0x47 */
} JfgB02TrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB02TrackBlock) == 0x48, "JfgB02TrackBlock must be 72 bytes");
STATIC_ASSERT(offsetof(JfgB02TrackBlock, vtx_count) == 0x24, "JfgB02TrackBlock.vtx_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB02TrackBlock, dirty_32) == 0x32, "JfgB02TrackBlock.dirty_32 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02TrackBlock, fade_data) == 0x34, "JfgB02TrackBlock.fade_data offset mismatch");
#endif

/* Track header slice passed to animseqUpdateTrackFade. */
typedef struct JfgB02TrackHeader {
    u8 reserved_00[0x04];          /* 0x00..0x03 */
    JfgB02TrackBlock *blocks;      /* 0x04 */
    u8 reserved_08[0x12];          /* 0x08..0x19 */
    s16 block_count;               /* 0x1A */
} JfgB02TrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB02TrackHeader, blocks) == 0x04, "JfgB02TrackHeader.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgB02TrackHeader, block_count) == 0x1A, "JfgB02TrackHeader.block_count offset mismatch");
#endif

/* 44-byte doubly-linked animation path node. */
typedef struct JfgB02AnimNode {
    Vec3s rot_00;                  /* 0x00..0x05 */
    u8 reserved_06[0x02];          /* 0x06..0x07 */
    f32 scale_08;                  /* 0x08 */
    Vec3f pos;                     /* 0x0C..0x17 */
    Vec3s ang_vel_18;              /* 0x18..0x1D */
    u8 reserved_1E[0x02];          /* 0x1E..0x1F */
    f32 speed_20;                  /* 0x20 */
    struct JfgB02AnimNode *prev;   /* 0x24 */
    struct JfgB02AnimNode *next;   /* 0x28 */
} JfgB02AnimNode;

STATIC_ASSERT(offsetof(JfgB02AnimNode, pos) == 0x0C, "JfgB02AnimNode.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimNode, ang_vel_18) == 0x18, "JfgB02AnimNode.ang_vel_18 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimNode, speed_20) == 0x20, "JfgB02AnimNode.speed_20 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB02AnimNode) == 0x2C, "JfgB02AnimNode must be 44 bytes");
STATIC_ASSERT(offsetof(JfgB02AnimNode, prev) == 0x24, "JfgB02AnimNode.prev offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimNode, next) == 0x28, "JfgB02AnimNode.next offset mismatch");
#endif

/* Object definition slice referenced via JfgB02AnimObj.def. */
typedef struct JfgB02ObjDef {
    f32 scale_00;                  /* 0x00 */
    u8 reserved_04[0x10];          /* 0x04..0x13 */
    u16 flags_14;                  /* 0x14 */
    u8 reserved_16[0x08];          /* 0x16..0x1D */
    s8 model_type_1E;              /* 0x1E */
    u8 reserved_1F[0x35];          /* 0x1F..0x53 */
    f32 extra_scale_54;            /* 0x54 */
} JfgB02ObjDef;

STATIC_ASSERT(offsetof(JfgB02ObjDef, flags_14) == 0x14, "JfgB02ObjDef.flags_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ObjDef, model_type_1E) == 0x1E, "JfgB02ObjDef.model_type_1E offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ObjDef, extra_scale_54) == 0x54, "JfgB02ObjDef.extra_scale_54 offset mismatch");

/* Model definition slice referenced by JfgB02ModelInst.model_def. */
typedef struct JfgB02ModelDef {
    u8 reserved_00[0x11];          /* 0x00..0x10 */
    u8 tex_anim_count_11;          /* 0x11 */
    u8 reserved_12[0x3C];          /* 0x12..0x4D */
    s8 has_bones_4E;               /* 0x4E */
} JfgB02ModelDef;

STATIC_ASSERT(offsetof(JfgB02ModelDef, tex_anim_count_11) == 0x11, "JfgB02ModelDef.tex_anim_count_11 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ModelDef, has_bones_4E) == 0x4E, "JfgB02ModelDef.has_bones_4E offset mismatch");

/* Model instance slice stored in JfgB02AnimObj.model_slots_6C[slot]. */
typedef struct JfgB02ModelInst {
    JfgB02ModelDef *model_def;     /* 0x00 */
    u8 reserved_04[0x06];          /* 0x04..0x09 */
    s8 needs_update_0A;            /* 0x0A */
    s8 mtx_buf_idx_0B;             /* 0x0B */
    u8 reserved_0C[0x04];          /* 0x0C..0x0F */
    s32 *mtx_bufs_10[4];           /* 0x10..0x1F */
} JfgB02ModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB02ModelInst, needs_update_0A) == 0x0A, "JfgB02ModelInst.needs_update_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ModelInst, mtx_buf_idx_0B) == 0x0B, "JfgB02ModelInst.mtx_buf_idx_0B offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ModelInst, mtx_bufs_10) == 0x10, "JfgB02ModelInst.mtx_bufs_10 offset mismatch");
#endif

/* Secondary transform snapshot slice stored in JfgB02AnimObj.state_5C. */
typedef struct JfgB02ObjExtra5C {
    u8 reserved_00[0x118];         /* 0x000..0x117 */
    Vec3f saved_pos_118;           /* 0x118..0x123 */
    s16 saved_rot_z_124;           /* 0x124 */
    s16 saved_rot_y_126;           /* 0x126 */
    s16 saved_rot_x_128;           /* 0x128 */
    u8 reserved_12A[0x04];         /* 0x12A..0x12D */
    s16 initialized_12E;           /* 0x12E */
} JfgB02ObjExtra5C;

STATIC_ASSERT(offsetof(JfgB02ObjExtra5C, saved_pos_118) == 0x118, "JfgB02ObjExtra5C.saved_pos_118 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ObjExtra5C, saved_rot_z_124) == 0x124, "JfgB02ObjExtra5C.saved_rot_z_124 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ObjExtra5C, saved_rot_x_128) == 0x128, "JfgB02ObjExtra5C.saved_rot_x_128 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02ObjExtra5C, initialized_12E) == 0x12E, "JfgB02ObjExtra5C.initialized_12E offset mismatch");

/* Gun transform/muzzle output buffer stored in JfgB02AnimObj.gun_state_68. */
typedef struct JfgB02GunState {
    u8 reserved_00[0x40];          /* 0x00..0x3F */
    Vec3f muzzle_pos_40;           /* 0x40..0x4B */
} JfgB02GunState;

STATIC_ASSERT(offsetof(JfgB02GunState, muzzle_pos_40) == 0x40, "JfgB02GunState.muzzle_pos_40 offset mismatch");

typedef struct JfgB02ObjAttach JfgB02ObjAttach;

/* Object instance slice controlled by animation path updates. */
typedef struct JfgB02AnimObj {
    s16 rot_x;                     /* 0x00 */
    s16 rot_y;                     /* 0x02 */
    s16 rot_z;                     /* 0x04 */
    s16 flags_06;                  /* 0x06 */
    f32 scale;                     /* 0x08 */
    Vec3f pos;                     /* 0x0C..0x17 */
    u8 reserved_18[0x04];          /* 0x18..0x1B */
    Vec3f vel;                     /* 0x1C..0x27 */
    f32 sprite_param_28;           /* 0x28 */
    u8 reserved_2C[0x02];          /* 0x2C..0x2D */
    s16 block_id_2E;               /* 0x2E */
    u8 reserved_30[0x09];          /* 0x30..0x38 */
    u8 alpha_39;                   /* 0x39 */
    s8 active_model_slot_3A;       /* 0x3A */
    u8 reserved_3B[0x05];          /* 0x3B..0x3F */
    JfgB02ObjDef *def;             /* 0x40 */
    u8 reserved_44[0x04];          /* 0x44..0x47 */
    s16 obj_type;                  /* 0x48 */
    u8 reserved_4A[0x06];          /* 0x4A..0x4F */
    f32 *extra_scale_50;           /* 0x50 */
    OpaquePtr light_54;            /* 0x54 */
    u8 reserved_58[0x04];          /* 0x58..0x5B */
    JfgB02ObjExtra5C *state_5C;    /* 0x5C */
    JfgB02ObjAttach *attach_60;    /* 0x60 */
    u8 reserved_64[0x04];          /* 0x64..0x67 */
    JfgB02GunState *gun_state_68;  /* 0x68 */
    OpaquePtr *model_slots_6C;     /* 0x6C */
    u8 reserved_70[0x1C];          /* 0x70..0x8B */
    s32 gun_part_idx_8C;           /* 0x8C */
} JfgB02AnimObj;

STATIC_ASSERT(offsetof(JfgB02AnimObj, pos) == 0x0C, "JfgB02AnimObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, vel) == 0x1C, "JfgB02AnimObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, sprite_param_28) == 0x28, "JfgB02AnimObj.sprite_param_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, block_id_2E) == 0x2E, "JfgB02AnimObj.block_id_2E offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, alpha_39) == 0x39, "JfgB02AnimObj.alpha_39 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, active_model_slot_3A) == 0x3A, "JfgB02AnimObj.active_model_slot_3A offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB02AnimObj, def) == 0x40, "JfgB02AnimObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, obj_type) == 0x48, "JfgB02AnimObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, extra_scale_50) == 0x50, "JfgB02AnimObj.extra_scale_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, light_54) == 0x54, "JfgB02AnimObj.light_54 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, state_5C) == 0x5C, "JfgB02AnimObj.state_5C offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, attach_60) == 0x60, "JfgB02AnimObj.attach_60 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, gun_state_68) == 0x68, "JfgB02AnimObj.gun_state_68 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, model_slots_6C) == 0x6C, "JfgB02AnimObj.model_slots_6C offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimObj, gun_part_idx_8C) == 0x8C, "JfgB02AnimObj.gun_part_idx_8C offset mismatch");
#endif

/* Attachment record referenced by JfgB02AnimObj.attach_60. */
struct JfgB02ObjAttach {
    u8 reserved_00[0x04];          /* 0x00..0x03 */
    JfgB02AnimObj *gun_obj_04;     /* 0x04 */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB02ObjAttach, gun_obj_04) == 0x04, "JfgB02ObjAttach.gun_obj_04 offset mismatch");
#endif

/* 52-byte animation path header stored in animpath[id]. */
typedef struct JfgB02AnimPath {
    u8 reserved_00;                /* 0x00 */
    u8 lookat_path_01;             /* 0x01 */
    u8 reserved_02[0x06];          /* 0x02..0x07 */
    JfgB02AnimObj *obj;            /* 0x08 */
    f32 rate_0C;                   /* 0x0C */
    f32 rot_blend_10;              /* 0x10 */
    u8 reverse_14;                 /* 0x14 */
    u8 rot_mode_15;                /* 0x15 */
    u8 flags_16;                   /* 0x16 */
    u8 reserved_17;                /* 0x17 */
    JfgB02AnimNode *cur_node;      /* 0x18 */
    f32 timer_1C;                  /* 0x1C */
    u8 reserved_20[0x04];          /* 0x20..0x23 */
    u8 fade_start_24;              /* 0x24 */
    u8 fade_end_25;                /* 0x25 */
    u8 fade_dur_26;                /* 0x26 */
    u8 fade_cur_27;                /* 0x27 */
    u8 reserved_28[0x02];          /* 0x28..0x29 */
    s16 scale_timer_2A;            /* 0x2A */
    f32 scale_cur_2C;              /* 0x2C */
    f32 scale_step_30;             /* 0x30 */
} JfgB02AnimPath;

STATIC_ASSERT(offsetof(JfgB02AnimPath, lookat_path_01) == 0x01, "JfgB02AnimPath.lookat_path_01 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB02AnimPath) == 0x34, "JfgB02AnimPath must be 52 bytes");
STATIC_ASSERT(offsetof(JfgB02AnimPath, obj) == 0x08, "JfgB02AnimPath.obj offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, rate_0C) == 0x0C, "JfgB02AnimPath.rate_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, rot_blend_10) == 0x10, "JfgB02AnimPath.rot_blend_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, rot_mode_15) == 0x15, "JfgB02AnimPath.rot_mode_15 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, flags_16) == 0x16, "JfgB02AnimPath.flags_16 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, cur_node) == 0x18, "JfgB02AnimPath.cur_node offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, timer_1C) == 0x1C, "JfgB02AnimPath.timer_1C offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, fade_start_24) == 0x24, "JfgB02AnimPath.fade_start_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, scale_timer_2A) == 0x2A, "JfgB02AnimPath.scale_timer_2A offset mismatch");
STATIC_ASSERT(offsetof(JfgB02AnimPath, scale_step_30) == 0x30, "JfgB02AnimPath.scale_step_30 offset mismatch");
#endif

/* Zero-cast ABI adapters for globals, display-list writes, and game_api.h interop. */

static inline BytePtr *jfgB02MainDlCursorPtr(void) {
    return (BytePtr *)(void *)&gEngineStateVar_80;
}

static inline s16 *jfgB02RectCountAsS16Ptr(s32 count) {
    return (s16 *)(intptr_t)count;
}

static inline JfgB02LockonSlot *jfgB02GetLockonSlots(void) {
    OpaquePtr raw = &animlockon;
    return raw;
}

static inline JfgB02ScrollSlot *jfgB02GetScrollSlots(void) {
    OpaquePtr raw = &animscroll;
    return raw;
}

static inline JfgB02LightChanger *jfgB02GetLightChangers(void) {
    OpaquePtr raw = &animlight;
    return raw;
}

static inline JfgB02AnimPath *jfgB02GetAnimPath(u8 path_id) {
    return (JfgB02AnimPath *)(uintptr_t)animpath[path_id];
}

static inline u32 jfgB02PtrToWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgB02EmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline OpaquePtr jfgB02S32AsOpaque(s32 val) {
    return (OpaquePtr)(intptr_t)val;
}

static inline s32 jfgB02OpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgB02OpaqueToU32(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgB02PackStaticLight(OpaquePtr ptr) {
    return (s32)((uintptr_t)ptr & 0x7FFFFFFFU);
}

static inline JfgB02LightTarget *jfgB02UnpackStaticLight(s32 packed_word) {
    return (JfgB02LightTarget *)(uintptr_t)((u32)packed_word | 0x80000000U);
}

static inline BytePtr jfgB02ModelInstBytes(JfgB02ModelInst *inst) {
    OpaquePtr raw = inst;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B02_H */
