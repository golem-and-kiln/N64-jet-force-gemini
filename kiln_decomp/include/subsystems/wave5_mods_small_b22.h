#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B22_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B22_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/camera/mod_camera_3_ops.c and
 * src/game/modules/camera/mod_camera_4.c (batch wave5_mods_small_b22).
 */

/* Object type IDs used by the character-select menu camera. */
#define JFG_OBJ_TYPE_MENU_TV         0x23
#define JFG_OBJ_TYPE_MENU_CHAR_SLOT  0x47

/* Maximum character slots indexed in JfgMenuCamState::char_objs. */
#define JFG_MENUCAM_MAX_SLOTS        8

/* Menu camera state flags (JfgMenuCamState::flags). */
#define JFG_MENUCAM_FLAG_TURN_LEFT   0x01
#define JFG_MENUCAM_FLAG_SELECTED    0x02
#define JFG_MENUCAM_FLAG_CONFIRMED   0x04

/* Controller masks and stick thresholds. */
#define JFG_MENUCAM_BTN_A            0x8000U
#define JFG_MENUCAM_BTN_B            0x4000U
#define JFG_MENUCAM_BTN_L            0x0020U
#define JFG_MENUCAM_BTN_R            0x0010U
#define JFG_MENUCAM_STICK_LEFT_TH    (-0x20)
#define JFG_MENUCAM_STICK_RIGHT_TH   0x21
#define JFG_MENUCAM_STICK_DEADZONE   8

/* Timing, interpolation, FOV, and audio constants. */
#define JFG_MENUCAM_COOLDOWN_TICKS   0x14
#define JFG_MENUCAM_TILT_DELAY_TICKS 0x28
#define JFG_MENUCAM_FULL_TURN_UNITS  0x10000
#define JFG_MENUCAM_YAW_SETTLE_TH    0x64
#define JFG_MENUCAM_SELECT_FOV       45.0f
#define JFG_MENUCAM_FOV_LERP_RATE    0.125f
#define JFG_MENUCAM_SND_SETTLE       0x21
#define JFG_MENUCAM_SND_MOVE         0x23
#define JFG_MENUCAM_SND_PITCH_BASE   0.25f

/* Generic Rareware object layout fields needed by the menu camera and arm cleanup. */
typedef struct JfgMenuObject {
    s16 rot_x;                 /* 0x00 */
    s16 rot_y;                 /* 0x02 */
    s16 rot_z;                 /* 0x04 */
    s16 flags_06;              /* 0x06 */
    f32 scale;                 /* 0x08 */
    Vec3f pos;                 /* 0x0C */
    u8 reserved_18[0x23];      /* 0x18..0x3A */
    s8 cur_anim_id;            /* 0x3B */
    OpaquePtr setup;           /* 0x3C */
    u8 reserved_40[0x08];      /* 0x40..0x47 */
    s16 obj_type;              /* 0x48 */
    s16 model_id;              /* 0x4A */
    u8 reserved_4C[0x1C];      /* 0x4C..0x67 */
    OpaquePtr state;           /* 0x68 */
} JfgMenuObject;

STATIC_ASSERT(offsetof(JfgMenuObject, rot_y) == 0x02, "JfgMenuObject.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObject, pos) == 0x0C, "JfgMenuObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObject, cur_anim_id) == 0x3B, "JfgMenuObject.cur_anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuObject, setup) == 0x3C, "JfgMenuObject.setup offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObject, obj_type) == 0x48, "JfgMenuObject.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuObject, state) == 0x68, "JfgMenuObject.state offset mismatch");
#endif

/* Setup descriptor attached to the menu camera object (cam_obj->setup). */
typedef struct JfgMenuCamSetup {
    u8 reserved_00[0x0A];      /* 0x00..0x09 */
    u16 select_dist;           /* 0x0A */
    u16 idle_dist;             /* 0x0C */
    s16 select_height;         /* 0x0E */
    s16 idle_height;           /* 0x10 */
    s16 tilt_dist;             /* 0x12 */
    s16 tilt_height;           /* 0x14 */
    s16 look_y_offset;         /* 0x16 */
    u8 fog_r;                  /* 0x18 */
    u8 fog_g;                  /* 0x19 */
    u8 fog_b;                  /* 0x1A */
    u8 reserved_1B;            /* 0x1B */
    s16 fog_near;              /* 0x1C */
    s16 fog_far;               /* 0x1E */
    s16 tv_group_id;           /* 0x20 */
} JfgMenuCamSetup;

STATIC_ASSERT(offsetof(JfgMenuCamSetup, select_dist) == 0x0A, "JfgMenuCamSetup.select_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamSetup, look_y_offset) == 0x16, "JfgMenuCamSetup.look_y_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamSetup, fog_r) == 0x18, "JfgMenuCamSetup.fog_r offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamSetup, fog_near) == 0x1C, "JfgMenuCamSetup.fog_near offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCamSetup, tv_group_id) == 0x20, "JfgMenuCamSetup.tv_group_id offset mismatch");

/* Setup descriptor attached to each character slot object (slot_obj->setup). */
typedef struct JfgMenuCharSetup {
    u8 reserved_00[0x0A];      /* 0x00..0x09 */
    u8 select_anim;            /* 0x0A */
    u8 select_speed;           /* 0x0B */
    u8 deselect_anim;          /* 0x0C */
    u8 deselect_speed;         /* 0x0D */
    u8 slot_idx;               /* 0x0E */
    u8 reserved_0F;            /* 0x0F */
    s16 yaw_offset;            /* 0x10 */
    s16 pitch_offset;          /* 0x12 */
    s16 cam_yaw_delta;         /* 0x14 */
    u8 reserved_16[0x06];      /* 0x16..0x1B */
    u8 confirm_anim;           /* 0x1C */
    u8 confirm_speed;          /* 0x1D */
} JfgMenuCharSetup;

STATIC_ASSERT(offsetof(JfgMenuCharSetup, select_anim) == 0x0A, "JfgMenuCharSetup.select_anim offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharSetup, slot_idx) == 0x0E, "JfgMenuCharSetup.slot_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharSetup, yaw_offset) == 0x10, "JfgMenuCharSetup.yaw_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharSetup, confirm_anim) == 0x1C, "JfgMenuCharSetup.confirm_anim offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuCharSetup, confirm_speed) == 0x1D, "JfgMenuCharSetup.confirm_speed offset mismatch");

/* Animation sequence path state referenced by JfgMenuSlotState::anim_path. */
typedef struct JfgMenuAnimPath {
    u8 reserved_00[0x0C];      /* 0x00..0x0B */
    f32 anim_speed;            /* 0x0C */
} JfgMenuAnimPath;

STATIC_ASSERT(offsetof(JfgMenuAnimPath, anim_speed) == 0x0C, "JfgMenuAnimPath.anim_speed offset mismatch");

/* Runtime state attached to a character slot object (slot_obj->state). */
typedef struct JfgMenuSlotState {
    JfgMenuObject *target_obj; /* 0x00 */
    JfgMenuAnimPath *anim_path;/* 0x04 */
} JfgMenuSlotState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMenuSlotState, anim_path) == 0x04, "JfgMenuSlotState.anim_path offset mismatch");
#endif

/* Runtime state attached to a menu TV object (obj_type == JFG_OBJ_TYPE_MENU_TV). */
typedef struct Wave5ModsSmallJfgMenuTvState {
    s16 group_id;              /* 0x00 */
    s16 reserved_02;           /* 0x02 */
    s16 frame_a;               /* 0x04 */
    s16 frame_b;               /* 0x06 */
} Wave5ModsSmallJfgMenuTvState;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuTvState, frame_a) == 0x04, "JfgMenuTvState.frame_a offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuTvState, frame_b) == 0x06, "JfgMenuTvState.frame_b offset mismatch");

/* Runtime state attached to the menu camera object (cam_obj->state). */
typedef struct Wave5ModsSmallJfgMenuCamStateV2 {
    s32 flags;                              /* 0x00 */
    JfgMenuObject *char_objs[JFG_MENUCAM_MAX_SLOTS]; /* 0x04..0x23 */
    f32 zoom_blend;                         /* 0x24 */
    f32 tilt_blend;                         /* 0x28 */
    f32 rot_blend;                          /* 0x2C */
    s32 fog_near_q20;                       /* 0x30 */
    s32 fog_far_q20;                        /* 0x34 */
    s32 fog_r_q20;                          /* 0x38 */
    s32 fog_g_q20;                          /* 0x3C */
    s32 fog_b_q20;                          /* 0x40 */
    s32 snd_handle;                         /* 0x44 */
    s16 fog_max_near;                       /* 0x48 */
    s16 cur_yaw;                            /* 0x4A */
    s16 target_yaw;                         /* 0x4C */
    s16 target_pitch;                       /* 0x4E */
    u8 initialized;                         /* 0x50 */
    s8 focus_idx;                           /* 0x51 */
    s8 max_focus_idx;                       /* 0x52 */
    s8 input_cooldown;                      /* 0x53 */
    s8 tilt_timer;                          /* 0x54 */
    u8 fog_wave_speed;                      /* 0x55 */
    u8 snd_moving;                          /* 0x56 */
} Wave5ModsSmallJfgMenuCamStateV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, zoom_blend) == 0x24, "JfgMenuCamState.zoom_blend offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, fog_near_q20) == 0x30, "JfgMenuCamState.fog_near_q20 offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, snd_handle) == 0x44, "JfgMenuCamState.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, fog_max_near) == 0x48, "JfgMenuCamState.fog_max_near offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, initialized) == 0x50, "JfgMenuCamState.initialized offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, fog_wave_speed) == 0x55, "JfgMenuCamState.fog_wave_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMenuCamStateV2, snd_moving) == 0x56, "JfgMenuCamState.snd_moving offset mismatch");
#endif

/* Level header fields read by menuCamControl. */
typedef struct JfgMenuLevel {
    u8 reserved_00[0x5A];      /* 0x00..0x59 */
    s16 fog_near;              /* 0x5A */
    s16 fog_far;               /* 0x5C */
    u8 reserved_5E[0x02];      /* 0x5E..0x5F */
    u8 fog_r;                  /* 0x60 */
    u8 fog_g;                  /* 0x61 */
    u8 fog_b;                  /* 0x62 */
    u8 reserved_63[0x49];      /* 0x63..0xAB */
    s8 fov;                    /* 0xAC */
} JfgMenuLevel;

STATIC_ASSERT(offsetof(JfgMenuLevel, fog_near) == 0x5A, "JfgMenuLevel.fog_near offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuLevel, fog_r) == 0x60, "JfgMenuLevel.fog_r offset mismatch");
STATIC_ASSERT(offsetof(JfgMenuLevel, fov) == 0xAC, "JfgMenuLevel.fov offset mismatch");

/* Runtime state attached to a multi-character arm object (arm_obj->state). */
typedef struct Wave5ModsSmallJfgMultiCharArmState {
    s32 snd_handle;            /* 0x00 */
} Wave5ModsSmallJfgMultiCharArmState;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgMultiCharArmState, snd_handle) == 0x00, "JfgMultiCharArmState.snd_handle offset mismatch");

/* Zero-cast ABI helpers for mod_camera_3_ops.c and mod_camera_4.c. */
static inline JfgMenuLevel *jfgMenuGetLevel(void) {
    return (JfgMenuLevel *)(void *)levelGetLevel();
}

static inline JfgMenuObject **jfgMenuGetObjList(s32 *start_idx, s32 *end_idx) {
    return (JfgMenuObject **)(void *)objGetObjList(start_idx, end_idx);
}

static inline s32 jfgMenuCamGetCharUnlockFlag(s32 slot_idx) {
    const s32 *flags = &gMod135_menucamfacingtvcleanup_data_2;
    return flags[slot_idx];
}

static inline s32 jfgMenuCamGetCharLockFlag(s32 slot_idx) {
    const s32 *flags = &gMod135_menucamfacingtvcleanup_data_3;
    return flags[slot_idx];
}

static inline void jfgMenuTrackGetFog(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
    /*
     * trackGetFog's C signature declares s16* for r/g/b, but its implementation
     * writes a single byte to each output pointer via jfgFogWriteByteOut.
     */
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

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B22_H */
