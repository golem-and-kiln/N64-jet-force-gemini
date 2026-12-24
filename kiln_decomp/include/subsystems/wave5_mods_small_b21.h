#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B21_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B21_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_state_ctx.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/camera/mod_camera_3_ext.c
 *   - src/game/modules/camera/mod_camera_3_extra.c
 *   - src/game/modules/camera/mod_camera_3_helpers.c
 * (batch wave5_mods_small_b21).
 */

/* Object type IDs and screen dimensions. */
#define JFG_OBJ_TYPE_MENU_CAM           0x46
#define JFG_CAM_SCREEN_WIDTH            320

/* Menu camera flags (JfgMenuCamState::flags). */
#define JFG_CAM_FLAG_YAW_DIR            0x01
#define JFG_CAM_FLAG_FOCUSED            0x02
#define JFG_CAM_FLAG_SELECTED           0x04

/* Menu camera control flow step where blend-out begins. */
#define JFG_CAM_STEP_TAIL_BLEND_OUT     42

/* Menu camera FOV, yaw, and audio constants. */
#define JFG_CAM_FOCUSED_FOV             45.0f
#define JFG_CAM_FOV_LERP_RATE           0.125f
#define JFG_CAM_YAW_THRESHOLD           0x64
#define JFG_CAM_YAW_HALF_TURN           0x8000
#define JFG_CAM_YAW_FULL_TURN           0x10000
#define JFG_CAM_SERVO_PITCH_BASE        0.25f

/* Sound effect IDs used by the menu camera, TV monitor, and character arm. */
#define JFG_CAM_SND_SERVO_STOP          0x21
#define JFG_CAM_SND_SERVO_LOOP          0x23
#define JFG_CAM_SND_TV_STATIC           0xCF
#define JFG_CAM_SND_ARM_UP              0xFD
#define JFG_CAM_SND_ARM_DOWN            0xFE

/* TV monitor static/cooldown timer bounds (frames) and max volume. */
#define JFG_TV_COOLDOWN_INIT_MIN        0x3C
#define JFG_TV_COOLDOWN_INIT_MAX        0x5A
#define JFG_TV_COOLDOWN_MIN             0x1E
#define JFG_TV_COOLDOWN_MAX             0x5A
#define JFG_TV_STATIC_MIN               0x14
#define JFG_TV_STATIC_MAX               0x4B
#define JFG_TV_SND_MAX_VOL              0x7F

/* Multi-character arm modes, directions, and texture animation constants. */
#define JFG_ARM_MODE_IDLE               0
#define JFG_ARM_MODE_RAISED             1
#define JFG_ARM_MODE_ACTIVE             2
#define JFG_ARM_DIR_LEFT                1
#define JFG_ARM_DIR_RIGHT               2
#define JFG_ARM_TEX_TARGET_LIMIT        0x0E
#define JFG_ARM_TEX_ANIM_ENABLED        0x10000
#define JFG_ARM_TILT_LIST_LEN           7
#define JFG_ARM_POSE_ENTRY_COUNT        19
#define JFG_ARM_ALT_FRAME_COUNT         8

/* Forward declarations for mutually referencing menu camera structs. */
struct Wave5ModsSmallJfgMenuCamObj;
struct JfgMenuCharObj;

/* Menu camera definition record (obj->def at +0x3C). */
typedef struct JfgMenuCamDef {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 char_radius;        /* 0x0A */
    u16 dist_min;           /* 0x0C */
    s16 char_height;        /* 0x0E */
    s16 height_min;         /* 0x10 */
    s16 dist_max;           /* 0x12 */
    s16 height_max;         /* 0x14 */
    s16 focus_y_off;        /* 0x16 */
    u8 fog_r;               /* 0x18 */
    u8 fog_g;               /* 0x19 */
    u8 fog_b;               /* 0x1A */
    u8 reserved_1B;         /* 0x1B */
    s16 fog_near;           /* 0x1C */
    s16 fog_far;            /* 0x1E */
} JfgMenuCamDef;

STATIC_ASSERT(offsetof(JfgMenuCamDef, char_radius) == 0x0A, "JfgMenuCamDef.char_radius offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, dist_min) == 0x0C, "JfgMenuCamDef.dist_min offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, char_height) == 0x0E, "JfgMenuCamDef.char_height offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, height_min) == 0x10, "JfgMenuCamDef.height_min offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, dist_max) == 0x12, "JfgMenuCamDef.dist_max offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, height_max) == 0x14, "JfgMenuCamDef.height_max offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, focus_y_off) == 0x16, "JfgMenuCamDef.focus_y_off offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, fog_r) == 0x18, "JfgMenuCamDef.fog_r offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, fog_near) == 0x1C, "JfgMenuCamDef.fog_near offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamDef, fog_far) == 0x1E, "JfgMenuCamDef.fog_far offset mismatch");

/* Selectable menu character definition (char_obj->def at +0x3C). */
typedef struct JfgMenuCharDef {
    u8 reserved_00[0x10];   /* 0x00..0x0F */
    s16 look_yaw_off;       /* 0x10 */
    s16 look_pitch_off;     /* 0x12 */
    s16 cam_yaw_off;        /* 0x14 */
    s16 tv_rect_x;          /* 0x16 */
    s16 tv_rect_y;          /* 0x18 */
    s16 tv_rect_h;          /* 0x1A */
} JfgMenuCharDef;

STATIC_ASSERT(offsetof(JfgMenuCharDef, look_yaw_off) == 0x10, "JfgMenuCharDef.look_yaw_off offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharDef, cam_yaw_off) == 0x14, "JfgMenuCharDef.cam_yaw_off offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharDef, tv_rect_x) == 0x16, "JfgMenuCharDef.tv_rect_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharDef, tv_rect_h) == 0x1A, "JfgMenuCharDef.tv_rect_h offset mismatch");

/* Selectable menu character runtime state (char_obj->state at +0x68). */
typedef struct JfgMenuCharState {
    struct Wave5ModsSmallJfgMenuCamObj *look_target_obj; /* 0x00 */
} JfgMenuCharState;

/* Menu character object instance layout. */
typedef struct JfgMenuCharObj {
    s16 rot_x;              /* 0x00 */
    s16 rot_y;              /* 0x02 */
    s16 rot_z;              /* 0x04 */
    s16 flags_06;           /* 0x06 */
    f32 scale;              /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x24];   /* 0x18..0x3B */
    JfgMenuCharDef *def;    /* 0x3C */
    u8 reserved_40[0x28];   /* 0x40..0x67 */
    JfgMenuCharState *state;/* 0x68 */
} JfgMenuCharObj;

STATIC_ASSERT(offsetof(JfgMenuCharObj, pos) == 0x0C, "JfgMenuCharObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuCharObj, def) == 0x3C, "JfgMenuCharObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharObj, state) == 0x68, "JfgMenuCharObj.state offset mismatch");
#endif

/* Menu camera runtime state (cam_obj->state at +0x68). */
typedef struct Wave5ModsSmallJfgMenuCamState {
    s32 flags;                  /* 0x00 */
    JfgMenuCharObj *char_objs[8]; /* 0x04..0x23 */
    f32 cam_blend;              /* 0x24 */
    f32 fov_blend;              /* 0x28 */
    f32 char_blend;             /* 0x2C */
    s32 fog_near_fp20;          /* 0x30 */
    s32 fog_far_fp20;           /* 0x34 */
    s32 fog_r_fp20;             /* 0x38 */
    s32 fog_g_fp20;             /* 0x3C */
    s32 fog_b_fp20;             /* 0x40 */
    s32 pan_snd_handle;         /* 0x44 */
    s16 fog_depth;              /* 0x48 */
    s16 cur_yaw;                /* 0x4A */
    s16 target_yaw;             /* 0x4C */
    s16 target_pitch;           /* 0x4E */
    u8 initialized;             /* 0x50 */
    s8 active_char_idx;         /* 0x51 */
    s8 max_char_idx;            /* 0x52 */
    s8 input_cooldown;          /* 0x53 */
    s8 idle_timer;              /* 0x54 */
    s8 fog_flags;               /* 0x55 */
    u8 pan_snd_active;          /* 0x56 */
    u8 reserved_57;             /* 0x57 */
} Wave5ModsSmallJfgMenuCamState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, cam_blend) == 0x24, "JfgMenuCamState.cam_blend offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, fov_blend) == 0x28, "JfgMenuCamState.fov_blend offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, char_blend) == 0x2C, "JfgMenuCamState.char_blend offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, fog_near_fp20) == 0x30, "JfgMenuCamState.fog_near_fp20 offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, pan_snd_handle) == 0x44, "JfgMenuCamState.pan_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, fog_depth) == 0x48, "JfgMenuCamState.fog_depth offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, cur_yaw) == 0x4A, "JfgMenuCamState.cur_yaw offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, target_yaw) == 0x4C, "JfgMenuCamState.target_yaw offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, active_char_idx) == 0x51, "JfgMenuCamState.active_char_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, idle_timer) == 0x54, "JfgMenuCamState.idle_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, fog_flags) == 0x55, "JfgMenuCamState.fog_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamState, pan_snd_active) == 0x56, "JfgMenuCamState.pan_snd_active offset mismatch");
#endif

/* Generic menu camera / active camera object instance layout. */
typedef struct Wave5ModsSmallJfgMenuCamObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    JfgMenuCamDef *def;         /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    Wave5ModsSmallJfgMenuCamState *state;     /* 0x68 */
} Wave5ModsSmallJfgMenuCamObj;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamObj, pos) == 0x0C, "JfgMenuCamObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamObj, def) == 0x3C, "JfgMenuCamObj.def offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamObj, obj_type) == 0x48, "JfgMenuCamObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamObj, state) == 0x68, "JfgMenuCamObj.state offset mismatch");
#endif

/* Level header slice accessed by menuCamControlStepTail for fog/FOV restore. */
typedef struct JfgCamLevelHeader {
    u8 reserved_00[0x5A];       /* 0x00..0x59 */
    s16 fog_near;               /* 0x5A */
    s16 fog_far;                /* 0x5C */
    u8 reserved_5E[0x02];       /* 0x5E..0x5F */
    u8 fog_r;                   /* 0x60 */
    u8 fog_g;                   /* 0x61 */
    u8 fog_b;                   /* 0x62 */
    u8 reserved_63[0x49];       /* 0x63..0xAB */
    s8 fov;                     /* 0xAC */
} JfgCamLevelHeader;

STATIC_ASSERT(offsetof(JfgCamLevelHeader, fog_near) == 0x5A, "JfgCamLevelHeader.fog_near offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLevelHeader, fog_far) == 0x5C, "JfgCamLevelHeader.fog_far offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLevelHeader, fog_r) == 0x60, "JfgCamLevelHeader.fog_r offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLevelHeader, fov) == 0xAC, "JfgCamLevelHeader.fov offset mismatch");

/* Dynamic RGBA5551 texture buffer updated by menuCamFacingTVControl. */
typedef struct JfgTvTexture {
    u8 width;                   /* 0x00 */
    u8 height;                  /* 0x01 */
    u8 header_02[0x1E];         /* 0x02..0x1F */
    u16 pixels[1];              /* 0x20.. */
} JfgTvTexture;

STATIC_ASSERT(offsetof(JfgTvTexture, width) == 0x00, "JfgTvTexture.width offset mismatch");
STATIC_ASSERT(offsetof(JfgTvTexture, height) == 0x01, "JfgTvTexture.height offset mismatch");
STATIC_ASSERT(offsetof(JfgTvTexture, pixels) == 0x20, "JfgTvTexture.pixels offset mismatch");

/* Model texture header slice used by menucamfacingtvcleanup_step_1. */
typedef struct JfgCamTexHeader {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    u16 anim_frame_limit;       /* 0x12 */
    u16 reserved_14;            /* 0x14 */
    s16 entry_stride;           /* 0x16 */
} JfgCamTexHeader;

STATIC_ASSERT(offsetof(JfgCamTexHeader, anim_frame_limit) == 0x12, "JfgCamTexHeader.anim_frame_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgCamTexHeader, entry_stride) == 0x16, "JfgCamTexHeader.entry_stride offset mismatch");

/* Texture table slot inside JfgCamModelDef::textures. */
typedef struct JfgCamTexSlot {
    OpaquePtr tex;              /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgCamTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgCamTexSlot) == 8, "JfgCamTexSlot must be 8 bytes");
#endif

/* Model definition header referenced by JfgCamModelInst::model_def. */
typedef struct JfgCamModelDef {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    JfgCamTexSlot *textures;    /* 0x18 */
    u8 reserved_1C[0x10];       /* 0x1C..0x2B */
    u8 tex_anim_count;          /* 0x2C */
} JfgCamModelDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCamModelDef, textures) == 0x18, "JfgCamModelDef.textures offset mismatch");
STATIC_ASSERT(offsetof(JfgCamModelDef, tex_anim_count) == 0x2C, "JfgCamModelDef.tex_anim_count offset mismatch");
#endif

/* 8-byte texture animation slot in JfgCamModelInst::tex_anims. */
typedef struct JfgCamTexAnim {
    s16 base_frame;             /* 0x00 */
    s16 next_frame;             /* 0x02 */
    s32 flags_and_tex;          /* 0x04 */
} JfgCamTexAnim;

STATIC_ASSERT(sizeof(JfgCamTexAnim) == 8, "JfgCamTexAnim must be 8 bytes");

/* Model instance slice accessed by menuCamFacingTVControl and menucamfacingtvcleanup_step_1. */
typedef struct JfgCamModelInst {
    JfgCamModelDef *model_def;  /* 0x00 */
    u8 reserved_04[0x07];       /* 0x04..0x0A */
    s8 active_scroll_bank;      /* 0x0B */
    u8 reserved_0C[0x68];       /* 0x0C..0x73 */
    JfgCamTexAnim *tex_anims;   /* 0x74 */
    s16 *tex_scroll_banks[2];   /* 0x78..0x7F */
} JfgCamModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCamModelInst, active_scroll_bank) == 0x0B, "JfgCamModelInst.active_scroll_bank offset mismatch");
STATIC_ASSERT(offsetof(JfgCamModelInst, tex_anims) == 0x74, "JfgCamModelInst.tex_anims offset mismatch");
STATIC_ASSERT(offsetof(JfgCamModelInst, tex_scroll_banks) == 0x78, "JfgCamModelInst.tex_scroll_banks offset mismatch");
#endif

/* Menu TV monitor runtime state (tv_obj->state at +0x68). */
typedef struct JfgMenuTvState {
    Wave5ModsSmallJfgMenuCamObj *cam_obj;     /* 0x00 */
    s16 rect_x;                 /* 0x04 */
    s16 rect_y;                 /* 0x06 */
    s16 rect_h;                 /* 0x08 */
    s16 cooldown_timer;         /* 0x0A */
    s16 static_timer;           /* 0x0C */
    s16 reserved_0E;            /* 0x0E */
    s32 snd_handle;             /* 0x10 */
} JfgMenuTvState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuTvState, rect_x) == 0x04, "JfgMenuTvState.rect_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTvState, rect_h) == 0x08, "JfgMenuTvState.rect_h offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTvState, static_timer) == 0x0C, "JfgMenuTvState.static_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTvState, snd_handle) == 0x10, "JfgMenuTvState.snd_handle offset mismatch");
#endif

/* Menu TV monitor object instance layout. */
typedef struct JfgMenuTvObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x66];       /* 0x02..0x67 */
    JfgMenuTvState *state;      /* 0x68 */
    JfgCamModelInst **model_insts; /* 0x6C */
} JfgMenuTvObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuTvObj, state) == 0x68, "JfgMenuTvObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuTvObj, model_insts) == 0x6C, "JfgMenuTvObj.model_insts offset mismatch");
#endif

/* Setup descriptor passed to multiCharArmInit. */
typedef struct JfgMultiCharArmSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 base_rot_x;             /* 0x0A */
    s16 active_rot_x;           /* 0x0C */
    u8 initial_mesh_idx;        /* 0x0E */
    u8 param_12;                /* 0x0F */
    s16 trigger_tilt;           /* 0x10 */
    s16 target_tilt;            /* 0x12 */
} JfgMultiCharArmSetup;

STATIC_ASSERT(offsetof(JfgMultiCharArmSetup, base_rot_x) == 0x0A, "JfgMultiCharArmSetup.base_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmSetup, initial_mesh_idx) == 0x0E, "JfgMultiCharArmSetup.initial_mesh_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmSetup, trigger_tilt) == 0x10, "JfgMultiCharArmSetup.trigger_tilt offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmSetup, target_tilt) == 0x12, "JfgMultiCharArmSetup.target_tilt offset mismatch");

/* Multi-character arm runtime state (arm_obj->state at +0x68). */
typedef struct JfgMultiCharArmState {
    s32 snd_handle;             /* 0x00 */
    s16 base_rot_x;             /* 0x04 */
    s16 active_rot_x;           /* 0x06 */
    s16 tilt_angle;             /* 0x08 */
    s16 target_tilt;            /* 0x0A */
    s16 trigger_tilt;           /* 0x0C */
    s16 prev_tilt_angle;        /* 0x0E */
    u8 cur_mesh_idx;                /* 0x10 */
    u8 reserved_11;             /* 0x11 */
    u8 target_mesh_idx;                /* 0x12 */
    u8 mode;                    /* 0x13 */
    s8 pose_idx;                /* 0x14 */
    u8 reserved_15;             /* 0x15 */
    s8 rot_dir;                 /* 0x16 */
    u8 force_update;            /* 0x17 */
    u8 snd_active;              /* 0x18 */
    u8 alt_pose_flag;           /* 0x19 */
    u8 init_phase;              /* 0x1A */
    u8 reserved_1B;             /* 0x1B */
} JfgMultiCharArmState;

STATIC_ASSERT(offsetof(JfgMultiCharArmState, base_rot_x) == 0x04, "JfgMultiCharArmState.base_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, tilt_angle) == 0x08, "JfgMultiCharArmState.tilt_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, trigger_tilt) == 0x0C, "JfgMultiCharArmState.trigger_tilt offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, mode) == 0x13, "JfgMultiCharArmState.mode offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, pose_idx) == 0x14, "JfgMultiCharArmState.pose_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, rot_dir) == 0x16, "JfgMultiCharArmState.rot_dir offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, snd_active) == 0x18, "JfgMultiCharArmState.snd_active offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmState, init_phase) == 0x1A, "JfgMultiCharArmState.init_phase offset mismatch");

/* Multi-character arm object instance layout. */
typedef struct JfgMultiCharArmObj {
    s16 rot_x;                      /* 0x00 */
    u8 reserved_02[0x38];           /* 0x02..0x39 */
    s8 mesh_idx;                    /* 0x3A */
    u8 reserved_3B[0x2D];           /* 0x3B..0x67 */
    JfgMultiCharArmState *state;    /* 0x68 */
    JfgCamModelInst **model_insts;  /* 0x6C */
} JfgMultiCharArmObj;

STATIC_ASSERT(offsetof(JfgMultiCharArmObj, mesh_idx) == 0x3A, "JfgMultiCharArmObj.mesh_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMultiCharArmObj, state) == 0x68, "JfgMultiCharArmObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMultiCharArmObj, model_insts) == 0x6C, "JfgMultiCharArmObj.model_insts offset mismatch");
#endif

/* 8-byte character-arm pose entry at gMod135_menucamfacingtvcleanup_data_1 (0x810FF338). */
typedef struct JfgMultiCharArmPoseEntry {
    u8 reserved_00[2];          /* 0x00..0x01 */
    u8 mesh_offset;             /* 0x02 */
    u8 frame_idx;               /* 0x03 */
    u32 reserved_04;            /* 0x04..0x07 */
} JfgMultiCharArmPoseEntry;

STATIC_ASSERT(sizeof(JfgMultiCharArmPoseEntry) == 8, "JfgMultiCharArmPoseEntry must be 8 bytes");

/* Combined pose table and alternate frame array spanning 0x810FF338..0x810FF3DF. */
typedef struct JfgMultiCharArmPoseTable {
    JfgMultiCharArmPoseEntry entries[JFG_ARM_POSE_ENTRY_COUNT]; /* 0x00..0x97 */
    s16 alt_frames[JFG_ARM_ALT_FRAME_COUNT];                    /* 0x98..0xA7 */
} JfgMultiCharArmPoseTable;

STATIC_ASSERT(offsetof(JfgMultiCharArmPoseTable, alt_frames) == 0x98, "JfgMultiCharArmPoseTable.alt_frames offset mismatch");
STATIC_ASSERT(sizeof(JfgMultiCharArmPoseTable) == 0xA8, "JfgMultiCharArmPoseTable must be 168 bytes");

/* Zero-cast ABI and global access helpers. */

static inline Wave5ModsSmallJfgMenuCamObj **jfgCamGetObjList(s32 *start_idx, s32 *end_idx) {
    OpaquePtr raw = objGetObjList(start_idx, end_idx);
    return raw;
}

static inline Wave5ModsSmallJfgMenuCamObj *jfgCamGetActiveObj(void) {
    return camGetPtr();
}

static inline const u16 *jfgCamGetOtherScreenPixels(void) {
    OpaquePtr raw = otherScreen;
    return raw;
}

static inline s32 jfgCamF32ToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

/* ABI adapter: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
static inline void jfgCamAmSndStop(s32 snd_handle) {
    (void)snd_handle;
    amSndStop();
}

static inline const JfgMultiCharArmPoseTable *jfgArmGetPoseTable(void) {
    OpaquePtr raw = &gMod135_menucamfacingtvcleanup_data_1;
    return raw;
}

static inline s16 *jfgArmGetTiltListBuf(void) {
    OpaquePtr raw = &gMod135_menucamfacingtvcleanup_bss_1;
    return raw;
}

static inline s32 jfgMenuCamGetStep(const JfgMenuCamControlState *st) {
    return st->flow_block;
}

static inline void jfgMenuCamMarkDone(JfgMenuCamControlState *st) {
    st->flow_block = -1;
}

static inline Wave5ModsSmallJfgMenuCamState *jfgMenuCamGetState(const JfgMenuCamControlState *st) {
    OpaquePtr raw = st->loc_t1;
    return raw;
}

static inline const JfgMenuCamDef *jfgMenuCamGetDef(const JfgMenuCamControlState *st) {
    OpaquePtr raw = st->tmp_s2;
    return raw;
}

static inline const JfgCamLevelHeader *jfgMenuCamGetLevel(const JfgMenuCamControlState *st) {
    OpaquePtr raw = st->stk_6C;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B21_H */
