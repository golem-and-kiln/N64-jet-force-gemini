#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B19_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B19_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/camera/mod_camera_2_ext.c and mod_camera_2_helpers.c
 * (batch wave5_mods_small_b19).
 */

/* Hovership camera & physics constants. */
#define JFG_HOVERSHIP_FOV_DEG            60.0f
#define JFG_HOVERSHIP_CAM_DIST_FAR       225.0f
#define JFG_HOVERSHIP_CAM_DIST_NEAR      105.0f
#define JFG_HOVERSHIP_CAM_TARGET_FAR     205.0f
#define JFG_HOVERSHIP_CAM_TARGET_NEAR    125.0f
#define JFG_HOVERSHIP_CAM_HEIGHT         60.0f
#define JFG_HOVERSHIP_CAM_LOOK_HEIGHT    40.0f
#define JFG_HOVERSHIP_CAM_POS_SMOOTH     0.875f
#define JFG_HOVERSHIP_CAM_ROT_SMOOTH     0.125f
#define JFG_HOVERSHIP_CAM_YAW_SMOOTH_W   0.125f
#define JFG_HOVERSHIP_CAM_PUSH_DIST      32.0f
#define JFG_HOVERSHIP_CAM_PUSH_DIST_SQ   1024.0f
#define JFG_HOVERSHIP_CAM_YAW_FLIP       0x8000
#define JFG_HOVERSHIP_CAM_REAR_MIN       0x4001
#define JFG_HOVERSHIP_CAM_REAR_MAX       (-0x4000)

#define JFG_HOVERSHIP_RISE_CAP           2.5f
#define JFG_HOVERSHIP_BRAKE_SCALE        35.0f
#define JFG_HOVERSHIP_THROTTLE_DIV_BASE  4.0f
#define JFG_HOVERSHIP_DISABLEJOY_THRESH  0.5f
#define JFG_HOVERSHIP_VEL_MATCH_LIMIT    0.5f
#define JFG_HOVERSHIP_GROUND_VEL_LIMIT   0.5f
#define JFG_HOVERSHIP_AIR_VEL_LIMIT      25.0f
#define JFG_HOVERSHIP_AIR_DAMP           0.875f
#define JFG_HOVERSHIP_RUMBLE_THRESH      5.0f
#define JFG_HOVERSHIP_RUMBLE_DURATION    50
#define JFG_HOVERSHIP_RUMBLE_INTENSITY   0.2f

#define JFG_HOVERSHIP_HIT_TRIGGER        0x80U
#define JFG_HOVERSHIP_HIT_COOLDOWN       0x3CU
#define JFG_HOVERSHIP_PART_HIT_FLAG      0x40U
#define JFG_HOVERSHIP_DAMAGE_ALPHA_STEP  0x100
#define JFG_HOVERSHIP_DAMAGE_FLASH_TICKS 8
#define JFG_HOVERSHIP_DAMAGE_SPEAK_ID    3U
#define JFG_HOVERSHIP_DAMAGE_FLASH_RGBA  ((s32)0xFF0000FFU)

#define JFG_HOVERSHIP_THRUST_FLAG_FAST   0x02U
#define JFG_HOVERSHIP_ANIM_IDLE_RATE     0.005f
#define JFG_HOVERSHIP_ANIM_MOVE_RATE     0.01f
#define JFG_HOVERSHIP_BOOST_MIN_TICKS    0x12D
#define JFG_HOVERSHIP_TRACK_EXCLUDE      0xC00
#define JFG_HOVERSHIP_PASSTHROUGH_A      0x30
#define JFG_HOVERSHIP_PASSTHROUGH_B      0x31

#define JFG_HOVERSHIP_AIM_PITCH_MIN      (-0x1800)
#define JFG_HOVERSHIP_AIM_PITCH_MAX      0x3000
#define JFG_HOVERSHIP_AIM_YAW_LIMIT      0x1000
#define JFG_HOVERSHIP_TORSO_PITCH_LIMIT  0x38E3
#define JFG_HOVERSHIP_TORSO_YAW_LIMIT    0xE38

/* Skeletal pose command IDs written by hovershipcamera_step_8. */
#define JFG_POSE_CMD_TORSO_PITCH         0x24
#define JFG_POSE_CMD_TORSO_YAW           0x26
#define JFG_POSE_CMD_HEAD_PITCH          0x18
#define JFG_POSE_CMD_HEAD_YAW            0x1A
#define JFG_POSE_CMD_NECK_PITCH          0x12
#define JFG_POSE_CMD_NECK_YAW            0x14

/* Transformer pad constants. */
#define JFG_TRANSFORMER_FOG_NEAR         0x3C0
#define JFG_TRANSFORMER_FOG_FAR          0x3DE
#define JFG_TRANSFORMER_BEAM_OFFSET_Y    62.5f
#define JFG_TRANSFORMER_BEAM_ALPHA_MAX   0xFF
#define JFG_TRANSFORMER_HIT_RADIUS_XZ    32.0f
#define JFG_TRANSFORMER_HIT_HEIGHT_Y     32.0f
#define JFG_TRANSFORMER_HIT_MASS         (-1.0f)
#define JFG_TRANSFORMER_HIT_IMPULSE      1.0f
#define JFG_TRANSFORMER_HIT_GROUP        ((s8)8)
#define JFG_TRANSFORMER_HIT_FLAGS        1U

/* Character slot IDs handled by transformerinit_step_4 / step_5. */
#define JFG_CHAR_SLOT_JUNO               0
#define JFG_CHAR_SLOT_VELA               1
#define JFG_CHAR_SLOT_JUNO_JET           4
#define JFG_CHAR_SLOT_VELA_JET           5

/* External function declared with full transform parameters in camera_spline_7_ops.c. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* 52-byte hovership mesh part entry (flags tested for hit reactions). */
typedef struct JfgHovershipPart {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u16 flags_0A;           /* 0x0A */
    u8 reserved_0C[0x28];   /* 0x0C..0x33 */
} JfgHovershipPart;

STATIC_ASSERT(sizeof(JfgHovershipPart) == 0x34, "JfgHovershipPart must be 0x34 bytes");
STATIC_ASSERT(offsetof(JfgHovershipPart, flags_0A) == 0x0A, "JfgHovershipPart.flags_0A offset mismatch");

/* Hovership mesh/model header referenced at JfgHovershipObj.mesh_ptr (0x4C). */
typedef struct JfgHovershipMesh {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 alpha_06;               /* 0x06 */
    u8 reserved_08[0x2A];       /* 0x08..0x31 */
    s16 part_count_32;          /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgHovershipPart *parts_40; /* 0x40 */
} JfgHovershipMesh;

STATIC_ASSERT(offsetof(JfgHovershipMesh, alpha_06) == 0x06, "JfgHovershipMesh.alpha_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipMesh, part_count_32) == 0x32, "JfgHovershipMesh.part_count_32 offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipMesh, parts_40) == 0x40, "JfgHovershipMesh.parts_40 offset mismatch");

/* Thruster emitter state referenced at JfgHovershipObj.emitter_58 (0x58). */
typedef struct JfgHovershipEmitter {
    u8 reserved_00[0x75];   /* 0x00..0x74 */
    s8 active_75;           /* 0x75 */
    u8 reserved_76[0x0A];   /* 0x76..0x7F */
    f32 level_80;           /* 0x80 */
    u8 *flags_84;           /* 0x84 */
} JfgHovershipEmitter;

STATIC_ASSERT(offsetof(JfgHovershipEmitter, active_75) == 0x75, "JfgHovershipEmitter.active_75 offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipEmitter, level_80) == 0x80, "JfgHovershipEmitter.level_80 offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgHovershipEmitter, flags_84) == 0x84, "JfgHovershipEmitter.flags_84 offset mismatch");

/* Player/hovership control state stored at JfgHovershipObj.ctrl (0x68). */
typedef struct JfgHovershipPlayerCtrl {
    s8 player_id;               /* 0x00 */
    s8 char_slot;               /* 0x01 */
    u8 reserved_02[2];          /* 0x02..0x03 */
    f32 vel_fwd;                /* 0x04 */
    f32 vel_side;               /* 0x08 */
    f32 vel_limit;              /* 0x0C */
    f32 strafe_vel;             /* 0x10 */
    f32 anim_blend;             /* 0x14 */
    u8 pad_18[0x24];       /* 0x18..0x3B: unreferenced padding */
    Vec3f prev_pos;             /* 0x3C..0x47 */
    u8 reserved_48[8];          /* 0x48..0x4F */
    f32 throttle;               /* 0x50 */
    u8 reserved_54[8];          /* 0x54..0x5B */
    f32 thruster_level;         /* 0x5C */
    f32 thruster_power;         /* 0x60 */
    u8 reserved_64[8];          /* 0x64..0x6B */
    f32 knockback_vel_x;        /* 0x6C */
    f32 knockback_vel_z;        /* 0x70 */
    u8 pad_74[0x90];       /* 0x74..0x103: unreferenced padding */
    s16 cam_yaw;                /* 0x104 */
    u8 reserved_106[4];         /* 0x106..0x109 */
    s16 state_10A;              /* 0x10A */
    u8 reserved_10C[0x10];      /* 0x10C..0x11B */
    s16 hover_pitch;            /* 0x11C */
    u8 reserved_11E[0x0A];      /* 0x11E..0x127 */
    s16 yaw;                    /* 0x128 */
    u8 reserved_12A[0x1E];      /* 0x12A..0x147 */
    s8 damage_flash_timer;      /* 0x148 */
    s8 knockback_timer;         /* 0x149 */
    u8 reserved_14A[0x46];      /* 0x14A..0x18F */
    u8 hit_flash_timer;         /* 0x190 */
    u8 reserved_191[0x35];      /* 0x191..0x1C5 */
    s16 aim_yaw;                /* 0x1C6 */
    s16 aim_pitch;              /* 0x1C8 */
    u8 reserved_1CA[4];         /* 0x1CA..0x1CD */
    s16 smooth_aim_yaw;         /* 0x1CE */
    s16 smooth_aim_pitch;       /* 0x1D0 */
    u8 reserved_1D2[6];         /* 0x1D2..0x1D7 */
    s16 torso_target_yaw;       /* 0x1D8 */
    s16 torso_target_pitch;     /* 0x1DA */
    s16 smooth_torso_yaw;       /* 0x1DC */
    s16 smooth_torso_pitch;     /* 0x1DE */
    u8 reserved_1E0[0x14];      /* 0x1E0..0x1F3 */
    s8 pose_write_enabled;      /* 0x1F4 */
    s8 torso_aim_timer;         /* 0x1F5 */
    s8 bob_phase;               /* 0x1F6 */
    s8 bob_amp;                 /* 0x1F7 */
    u8 pad_1F8[0x15C];     /* 0x1F8..0x353: unreferenced padding */
    f32 platform_dx;            /* 0x354 */
    u8 reserved_358[4];         /* 0x358..0x35B */
    f32 platform_dz;            /* 0x35C */
    u8 pad_360[0x1D8];     /* 0x360..0x537: unreferenced padding */
    s8 weapon_fire_delay;       /* 0x538 */
    u8 reserved_539[0x3B];      /* 0x539..0x573 */
    u8 smooth_cam;              /* 0x574 */
    u8 reserved_575[0x17];      /* 0x575..0x58B */
    s16 boost_timer;            /* 0x58C */
    u8 reserved_58E[6];         /* 0x58E..0x593 */
    f32 gravity_damp;           /* 0x594 */
} JfgHovershipPlayerCtrl;

STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, vel_fwd) == 0x04, "vel_fwd offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, anim_blend) == 0x14, "anim_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, prev_pos) == 0x3C, "prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, throttle) == 0x50, "throttle offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, thruster_level) == 0x5C, "thruster_level offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, knockback_vel_x) == 0x6C, "knockback_vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, cam_yaw) == 0x104, "cam_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, state_10A) == 0x10A, "state_10A offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, hover_pitch) == 0x11C, "hover_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, yaw) == 0x128, "yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, damage_flash_timer) == 0x148, "damage_flash_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, hit_flash_timer) == 0x190, "hit_flash_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, aim_yaw) == 0x1C6, "aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, smooth_torso_pitch) == 0x1DE, "smooth_torso_pitch offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, pose_write_enabled) == 0x1F4, "pose_write_enabled offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, platform_dx) == 0x354, "platform_dx offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, platform_dz) == 0x35C, "platform_dz offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, weapon_fire_delay) == 0x538, "weapon_fire_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, smooth_cam) == 0x574, "smooth_cam offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, boost_timer) == 0x58C, "boost_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHovershipPlayerCtrl, gravity_damp) == 0x594, "gravity_damp offset mismatch");

/* Hovership object layout (extends JfgObject up to ctrl at 0x68). */
typedef struct Wave5ModsSmallJfgHovershipObj {
    Vec3s rot;                        /* 0x00..0x05 */
    s16 flags_06;                     /* 0x06 */
    f32 scale;                        /* 0x08 */
    Vec3f pos;                        /* 0x0C..0x17 */
    u8 reserved_18[4];                /* 0x18..0x1B */
    f32 vel_x;                        /* 0x1C */
    f32 vel_y;                        /* 0x20 */
    f32 vel_z;                        /* 0x24 */
    f32 anim_phase;                   /* 0x28 */
    u8 reserved_2C[0x0F];             /* 0x2C..0x3A */
    s8 anim_id;                       /* 0x3B */
    u8 reserved_3C[0x10];             /* 0x3C..0x4B */
    JfgHovershipMesh *mesh_ptr;       /* 0x4C */
    u8 reserved_50[8];                /* 0x50..0x57 */
    JfgHovershipEmitter *emitter_58;  /* 0x58 */
    u8 reserved_5C[0x0C];             /* 0x5C..0x67 */
    JfgHovershipPlayerCtrl *ctrl;     /* 0x68 */
} Wave5ModsSmallJfgHovershipObj;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHovershipObj, pos) == 0x0C, "JfgHovershipObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHovershipObj, vel_x) == 0x1C, "JfgHovershipObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHovershipObj, anim_phase) == 0x28, "JfgHovershipObj.anim_phase offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHovershipObj, anim_id) == 0x3B, "JfgHovershipObj.anim_id offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(Wave5ModsSmallJfgHovershipObj, mesh_ptr) == 0x4C, "JfgHovershipObj.mesh_ptr offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(Wave5ModsSmallJfgHovershipObj, emitter_58) == 0x58, "JfgHovershipObj.emitter_58 offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(Wave5ModsSmallJfgHovershipObj, ctrl) == 0x68, "JfgHovershipObj.ctrl offset mismatch");

/* Camera object controlled by hovershipCamera / controlcam. */
typedef struct Wave5ModsSmallJfgHovershipCamObj {
    Vec3s rot;          /* 0x00..0x05 */
    u8 reserved_06[6];  /* 0x06..0x0B */
    Vec3f pos;          /* 0x0C..0x17 */
    Vec3f prev_pos;     /* 0x18..0x23 */
} Wave5ModsSmallJfgHovershipCamObj;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHovershipCamObj, pos) == 0x0C, "JfgHovershipCamObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHovershipCamObj, prev_pos) == 0x18, "JfgHovershipCamObj.prev_pos offset mismatch");

/* Raycast result struct populated by trackNearestIntersection. */
typedef struct JfgHovershipTrackHit {
    JfgObject *hit_obj; /* 0x00 */
    Vec3f hit_pos;      /* 0x04..0x0F */
} JfgHovershipTrackHit;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgHovershipTrackHit, hit_pos) == 0x04, "JfgHovershipTrackHit.hit_pos offset mismatch");

/* Transformer pad runtime state (0x68 on transformer object). */
typedef struct JfgTransformerState {
    f32 radius_sq;      /* 0x00 */
    f32 min_y;          /* 0x04 */
    f32 max_y;          /* 0x08 */
    u8 target_char;     /* 0x0C */
    u8 phase;           /* 0x0D */
    u8 next_phase;      /* 0x0E */
    u8 timer;           /* 0x0F */
    s32 sfx_handle;     /* 0x10 */
    OpaquePtr beam_obj; /* 0x14 */
    u8 spawn_pending;   /* 0x18 */
    u8 fog_r;           /* 0x19 */
    u8 fog_g;           /* 0x1A */
    u8 fog_b;           /* 0x1B */
    s16 fog_near;       /* 0x1C */
    s16 fog_far;        /* 0x1E */
} JfgTransformerState;

STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTransformerState, beam_obj) == 0x14, "JfgTransformerState.beam_obj offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTransformerState, spawn_pending) == 0x18, "JfgTransformerState.spawn_pending offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTransformerState, fog_near) == 0x1C, "JfgTransformerState.fog_near offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTransformerState, fog_far) == 0x1E, "JfgTransformerState.fog_far offset mismatch");

/* Transformer pad ROM setup descriptor passed to transformerInit. */
typedef struct JfgTransformerSetup {
    u8 reserved_00[0x0A];   /* 0x00..0x09 */
    u8 radius;              /* 0x0A */
    s8 min_y_offset;        /* 0x0B */
    s8 max_y_offset;        /* 0x0C */
    u8 flags_0D;            /* 0x0D */
} JfgTransformerSetup;

STATIC_ASSERT(offsetof(JfgTransformerSetup, radius) == 0x0A, "JfgTransformerSetup.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerSetup, flags_0D) == 0x0D, "JfgTransformerSetup.flags_0D offset mismatch");

/* Transformer pad object instance. */
typedef struct JfgTransformerObj {
    u8 reserved_00[0x0C];   /* 0x00..0x0B */
    Vec3f pos;              /* 0x0C..0x17 */
    u8 reserved_18[0x22];   /* 0x18..0x39 */
    u8 model_lod_idx;       /* 0x3A */
    u8 reserved_3B[0x2D];   /* 0x3B..0x67 */
    OpaquePtr state_ptr;    /* 0x68 */
    u8 reserved_6C[0x20];   /* 0x6C..0x8B */
    s32 effect_active;      /* 0x8C */
} JfgTransformerObj;

STATIC_ASSERT(offsetof(JfgTransformerObj, pos) == 0x0C, "JfgTransformerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerObj, model_lod_idx) == 0x3A, "JfgTransformerObj.model_lod_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgTransformerObj, state_ptr) == 0x68, "JfgTransformerObj.state_ptr offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTransformerObj, effect_active) == 0x8C, "JfgTransformerObj.effect_active offset mismatch");

/* Transformer beam effect object state (0x68 on beam object). */
typedef struct JfgTransformerBeamState {
    u8 reserved_00[2];      /* 0x00..0x01 */
    s16 alpha;              /* 0x02 */
} JfgTransformerBeamState;

STATIC_ASSERT(offsetof(JfgTransformerBeamState, alpha) == 0x02, "JfgTransformerBeamState.alpha offset mismatch");

/* Zero-cast inline adapters for engine ABI mismatches and overlay data tables. */
static inline Wave5ModsSmallJfgHovershipObj *jfgHovershipFromS16(s16 *raw) {
    OpaquePtr opaque = raw;
    return opaque;
}

static inline Wave5ModsSmallJfgHovershipCamObj *jfgGetControlCamObj(void) {
    return (Wave5ModsSmallJfgHovershipCamObj *)(uintptr_t)controlcam;
}

static inline f32 *jfgHovershipDistBlendArray(void) {
    OpaquePtr raw = &gMod053_hovershipcamera_bss_6;
    return raw;
}

static inline f32 *jfgHovershipAngleBlendArray(void) {
    OpaquePtr raw = &gMod053_hovershipcamera_bss_5;
    return raw;
}

static inline Vec3f *jfgHovershipVec3fFromF32(f32 *raw) {
    OpaquePtr opaque = raw;
    return opaque;
}

static inline f32 *const *jfgHovershipHeightPtrsFromBytePtr(BytePtr raw) {
    OpaquePtr opaque = raw;
    return opaque;
}

static inline JfgTransformerState *jfgTransformerStateFromS32(s32 raw) {
    return (JfgTransformerState *)(intptr_t)raw;
}

static inline f32 jfgTransformerF32FromBits(s32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline void jfgTransformerTrackGetFog(
    s32 cam_idx,
    s16 *out_near,
    s16 *out_far,
    s16 *out_max_near,
    u8 *out_r,
    u8 *out_g,
    u8 *out_b,
    u8 *out_wave_speed
) {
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

static inline JfgObjectSetup *jfgTransformerBeamSetup(void) {
    OpaquePtr raw = &gMod129_transformerinit_data_11;
    return raw;
}

static inline OpaquePtr jfgTransformerSpawnBeam(JfgObjectSetup *setup) {
    s32 *obj = objSetupObject((s16 *)(void *)&setup->type_id, 1);
    return obj;
}

static inline s32 jfgTransformerTableAddr(const s32 *table) {
    return (s32)(intptr_t)table;
}

/*
 * gMod129_transformerinit_data_10 (0x810FAE00) is followed at 0x810FAE20
 * (16 bytes before gMod129_transformerinit_data_11 at 0x810FAE30) by a
 * 16-entry u8 model-variant lookup table indexed by (flags_0D & 0xF).
 */
static inline u8 jfgTransformerGetModelLod(u8 char_index) {
    const u8 *table = ((const u8 *)(const void *)&gMod129_transformerinit_data_10) + 0x20;
    return table[char_index];
}

static inline void jfgTransformerInitHitBox(JfgTransformerObj *obj) {
    hitInitObjectHit(
        (f32 *)(void *)obj,
        -1,
        0,
        JFG_TRANSFORMER_HIT_GROUP,
        0,
        0,
        0,
        JFG_TRANSFORMER_HIT_RADIUS_XZ,
        JFG_TRANSFORMER_HIT_HEIGHT_Y,
        JFG_TRANSFORMER_HIT_MASS,
        JFG_TRANSFORMER_HIT_IMPULSE,
        JFG_TRANSFORMER_HIT_FLAGS
    );
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B19_H */
