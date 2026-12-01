#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B09_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B09_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed camera rig, preset table, and player camera controller structs
 * for level/level_loader_ops.c (batch wave3a_cam_lvl_b09).
 */

#define JFG_CAM_KEY_ROT_RIGHT        0x01U
#define JFG_CAM_KEY_ROT_LEFT         0x02U
#define JFG_CAM_KEY_CENTER           0x10U

#define JFG_CAM_ACTION_MASK          0x0FU
#define JFG_CAM_CHAR_ID_MASK         0x03

#define JFG_CAM_YAW_OFFSET_MAX       0x2000
#define JFG_CAM_YAW_OFFSET_MIN       (-0x2000)
#define JFG_CAM_YAW_DEADZONE_MIN     (-0x1FF)
#define JFG_CAM_YAW_DEADZONE_MAX     0x200
#define JFG_CAM_YAW_STEP_SHIFT       8
#define JFG_CAM_ANGLE_180            0x8000U

#define JFG_CAM_SIDE_TIMER_RESET     5U
#define JFG_CAM_SIDE_UNLOCK_DELTA    0x500
#define JFG_CAM_SIDE_LOCK_DELTA      0x681

#define JFG_CAM_CYL_QUERY_MASK       0x0C00
#define JFG_CAM_CYL_Y_MIN            (-32000.0f)
#define JFG_CAM_CYL_Y_MAX            32000.0f
#define JFG_CAM_CYL_RADIUS           16.0f
#define JFG_CAM_CYL_STEP_THRESH      128.0f

#define JFG_CAM_FOV_BASE             52.0f
#define JFG_CAM_FOV_SCALE            8.0f
#define JFG_CAM_LOOK_BASE_Y          40.0f
#define JFG_CAM_LOOK_TALL_BONUS_Y    60.0f
#define JFG_CAM_SIDE_LEAD_OFFSET     50.0f
#define JFG_CAM_GROUND_MAX_DROP      108.0f
#define JFG_CAM_MIN_PUSH_DIST_SQ     1024.0f
#define JFG_CAM_MIN_PUSH_RADIUS      32.0f

#define JFG_CAM_PRESET_BASE_IDX      0
#define JFG_CAM_PRESET_BLEND1_IDX    1
#define JFG_CAM_PRESET_BLEND3_IDX    3
#define JFG_CAM_PRESET_BLEND4_IDX    4
#define JFG_CAM_PRESET_BLEND5_IDX    5

/* Active camera transform and mode state pointed to by controlcam / camGetPtr(). */
typedef struct JfgControlCam {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_06[6];
    Vec3f pos;
    Vec3f prev_pos;
    u8 reserved_24[8];
    f32 fov;
    u8 reserved_30[0x19];
    u8 cam_mode_plus1;
} JfgControlCam;

STATIC_ASSERT(offsetof(JfgControlCam, rot_z) == 0x04, "JfgControlCam.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgControlCam, pos) == 0x0C, "JfgControlCam.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgControlCam, prev_pos) == 0x18, "JfgControlCam.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgControlCam, fov) == 0x2C, "JfgControlCam.fov offset mismatch");
STATIC_ASSERT(offsetof(JfgControlCam, cam_mode_plus1) == 0x49, "JfgControlCam.cam_mode_plus1 offset mismatch");

/* 44-byte per-player camera blend and zone state slot in gEngineStateVar_174[4]. */
typedef struct JfgCamSlot {
    u32 cam_zone_obj_addr;
    u32 cam_zone_data_addr;
    f32 zone_height_offset;
    f32 zone_dist_offset;
    f32 ceiling_blend;
    f32 mode_zoom_blend;
    f32 preset_blend_1;
    f32 preset_blend_3;
    f32 preset_blend_4;
    f32 ground_follow_blend;
    f32 preset_blend_5;
} JfgCamSlot;

STATIC_ASSERT(sizeof(JfgCamSlot) == 0x2C, "JfgCamSlot must be 44 bytes");
STATIC_ASSERT(offsetof(JfgCamSlot, ceiling_blend) == 0x10, "JfgCamSlot.ceiling_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSlot, mode_zoom_blend) == 0x14, "JfgCamSlot.mode_zoom_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSlot, preset_blend_1) == 0x18, "JfgCamSlot.preset_blend_1 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSlot, preset_blend_3) == 0x1C, "JfgCamSlot.preset_blend_3 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSlot, preset_blend_4) == 0x20, "JfgCamSlot.preset_blend_4 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSlot, ground_follow_blend) == 0x24, "JfgCamSlot.ground_follow_blend offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSlot, preset_blend_5) == 0x28, "JfgCamSlot.preset_blend_5 offset mismatch");

/* 36-byte camera preset parameter block starting at gEngineDataVar_137. */
typedef struct JfgCamPreset {
    f32 look_offset_x;
    f32 look_offset_y;
    f32 look_offset_z;
    f32 dist;
    f32 height;
    f32 yaw_rate;
    f32 angle_yaw_rate;
    f32 angle_pitch_rate;
    f32 pos_lerp_rate;
} JfgCamPreset;

STATIC_ASSERT(sizeof(JfgCamPreset) == 0x24, "JfgCamPreset must be 36 bytes");

/* Surface contact descriptor referenced by JfgPlayerCamState.surface_info_addr. */
typedef struct JfgCamSurfaceInfo {
    u8 reserved_00[0x05];
    u8 material_flags;
} JfgCamSurfaceInfo;

STATIC_ASSERT(offsetof(JfgCamSurfaceInfo, material_flags) == 0x05, "JfgCamSurfaceInfo.material_flags offset mismatch");

/* Player/camera controller state passed to level_helper_6. */
typedef struct JfgPlayerCamState {
    s8 player_index;
    s8 char_id;
    u8 reserved_02[2];
    f32 move_speed;
    u8 reserved_08[0xFC];
    s16 cam_yaw;
    s16 prev_aim_yaw;
    u8 cam_side_locked;
    u8 cam_side_timer;
    s16 cam_yaw_offset;
    u8 cam_yaw_decaying;
    u8 reserved_10D[3];
    f32 dist_blend_inner;
    f32 dist_blend_outer;
    f32 cam_lead_z;
    s16 aim_yaw;
    u8 reserved_11E[0x0A];
    s16 alt_yaw;
    u8 reserved_12A[0x20];
    s8 crouch_aim_flag;
    u8 reserved_14B[0x3B];
    s8 lock_cam_pos_flag;
    u8 reserved_187[0x17];
    u8 preset_4_flag;
    u8 reserved_19F[0x5C];
    u8 preset_5_flag;
    u8 reserved_1FC[0x164];
    u32 surface_info_addr;
    u8 reserved_364[0x1CE];
    u8 surface_mask;
    u8 reserved_533[0x0D];
    u16 action_state;
    u8 reserved_542[0x26];
    u8 move_mode;
    u8 side_bias_dir;
    u8 reserved_56A[0x0A];
    u8 smooth_cam;
    u8 reserved_575[7];
    f32 ground_y;
} JfgPlayerCamState;

STATIC_ASSERT(offsetof(JfgPlayerCamState, move_speed) == 0x04, "JfgPlayerCamState.move_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, cam_yaw) == 0x104, "JfgPlayerCamState.cam_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, prev_aim_yaw) == 0x106, "JfgPlayerCamState.prev_aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, cam_side_locked) == 0x108, "JfgPlayerCamState.cam_side_locked offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, cam_side_timer) == 0x109, "JfgPlayerCamState.cam_side_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, cam_yaw_offset) == 0x10A, "JfgPlayerCamState.cam_yaw_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, cam_yaw_decaying) == 0x10C, "JfgPlayerCamState.cam_yaw_decaying offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, dist_blend_inner) == 0x110, "JfgPlayerCamState.dist_blend_inner offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, dist_blend_outer) == 0x114, "JfgPlayerCamState.dist_blend_outer offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, cam_lead_z) == 0x118, "JfgPlayerCamState.cam_lead_z offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, aim_yaw) == 0x11C, "JfgPlayerCamState.aim_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, alt_yaw) == 0x128, "JfgPlayerCamState.alt_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, crouch_aim_flag) == 0x14A, "JfgPlayerCamState.crouch_aim_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, lock_cam_pos_flag) == 0x186, "JfgPlayerCamState.lock_cam_pos_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, preset_4_flag) == 0x19E, "JfgPlayerCamState.preset_4_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, preset_5_flag) == 0x1FB, "JfgPlayerCamState.preset_5_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, surface_info_addr) == 0x360, "JfgPlayerCamState.surface_info_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, surface_mask) == 0x532, "JfgPlayerCamState.surface_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, action_state) == 0x540, "JfgPlayerCamState.action_state offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, move_mode) == 0x568, "JfgPlayerCamState.move_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, side_bias_dir) == 0x569, "JfgPlayerCamState.side_bias_dir offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, smooth_cam) == 0x574, "JfgPlayerCamState.smooth_cam offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamState, ground_y) == 0x57C, "JfgPlayerCamState.ground_y offset mismatch");

static inline JfgCamSlot *lvlCamSlot(s32 player_idx) {
    JfgCamSlot *slots = (JfgCamSlot *)(void *)&gEngineStateVar_174;
    return &slots[player_idx & JFG_CAM_CHAR_ID_MASK];
}

static inline const JfgCamPreset *lvlCamPresets(void) {
    return (const JfgCamPreset *)(const void *)&gEngineDataVar_137;
}

static inline const JfgObject *lvlCamTargetObject(const s16 *target_obj_raw) {
    return (const JfgObject *)(const void *)target_obj_raw;
}

static inline const JfgCamSurfaceInfo *lvlCamSurfaceInfo(const JfgPlayerCamState *player) {
    return (const JfgCamSurfaceInfo *)(uintptr_t)player->surface_info_addr;
}

static inline s32 lvlCamVec3fArg(Vec3f *vec) {
    return (s32)(uintptr_t)vec;
}

static inline u32 lvlCamAngleU32(s16 angle) {
    return (u32)(s32)angle;
}

static inline s32 lvlTrackCamCylinderHeights(
    f32 x,
    f32 z,
    f32 y_min,
    f32 y_max,
    f32 radius,
    s32 mask,
    s32 flags,
    f32 ***out_hits
) {
    BytePtr raw_hits = NULL;
    s32 count = trackCylinderHeights(x, z, y_min, y_max, radius, mask, flags, &raw_hits);
    *out_hits = (f32 **)(void *)raw_hits;
    return count;
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B09_H */
