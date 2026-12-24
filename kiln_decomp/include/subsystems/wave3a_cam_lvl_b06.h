#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B06_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B06_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures and inline adapters for level/bsp_traversal_ops.c
 * and level/level_loader.c (batch wave3a_cam_lvl_b06).
 */

#define JFG_WEAPON_INF_AMMO_REFILL 0x64U
#define JFG_WEAPON_FLAMETHROWER_ALLOC 0x624
#define JFG_CAM_AIM_PRESET_FLOATS 9
#define JFG_CAM_FOV_BASE 52.0f
#define JFG_CAM_FOV_ZOOM_SCALE 8.0f
#define JFG_CAM_SMOOTH_DAMP 0.875f
#define JFG_CAM_HIT_DIST_SQ_MIN 1024.0f
#define JFG_CAM_FALLBACK_DIST 32.0f
#define JFG_CYL_HEIGHT_MIN (-32000.0f)
#define JFG_CYL_HEIGHT_MAX 32000.0f
#define JFG_CYL_HEIGHT_PAD 16.0f

typedef enum JfgWeaponId {
    JFG_WEAPON_HOMING_MISSILE = 1,
    JFG_WEAPON_PLASMA_OR_MG = 2,
    JFG_WEAPON_CLUSTER_BOMB = 3,
    JFG_WEAPON_ALT_4 = 4,
    JFG_WEAPON_TRI_ROCKET = 5,
    JFG_WEAPON_FLAMETHROWER = 6,
    JFG_WEAPON_SNIPER_OR_PISTOL = 7,
    JFG_WEAPON_ALT_8 = 8,
    JFG_WEAPON_ALT_9 = 9,
    JFG_WEAPON_ALT_10 = 10,
    JFG_WEAPON_BEAM_11 = 11,
    JFG_WEAPON_BEAM_12 = 12,
    JFG_WEAPON_SHURIKEN_13 = 13,
    JFG_WEAPON_SPECIAL_14 = 14
} JfgWeaponId;

/* Camera target sub-data referenced via target_obj->cam_sub_data (+0x68). */
typedef struct JfgCamTargetSubData {
    u8 reserved_00[0x60];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
} JfgCamTargetSubData;
STATIC_ASSERT(offsetof(JfgCamTargetSubData, rot_x) == 0x60, "JfgCamTargetSubData.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCamTargetSubData, rot_y) == 0x62, "JfgCamTargetSubData.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgCamTargetSubData, rot_z) == 0x64, "JfgCamTargetSubData.rot_z offset mismatch");

/* Weapon target object referenced via actor->link_6C->target. */
typedef struct JfgWeaponTargetObj {
    u8 reserved_00[0x68];
    Vec3f *trigger_pos;
} JfgWeaponTargetObj;
STATIC_ASSERT(offsetof(JfgWeaponTargetObj, trigger_pos) == 0x68, "JfgWeaponTargetObj.trigger_pos offset mismatch");

typedef struct JfgWeaponObjLink {
    JfgWeaponTargetObj *target;
} JfgWeaponObjLink;

/* Actor/player object layout used by level camera and weapon helpers. */
typedef struct JfgLevelActorObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 body_18[0x30];
    s16 obj_type;
    u8 body_4A[0x1E];
    JfgCamTargetSubData *cam_sub_data;
    JfgWeaponObjLink *link_6C;
    u8 body_70[0x14];
    s32 runtime_flags;
} JfgLevelActorObj;
STATIC_ASSERT(offsetof(JfgLevelActorObj, pos) == 0x0C, "JfgLevelActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelActorObj, obj_type) == 0x48, "JfgLevelActorObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgLevelActorObj, cam_sub_data) == 0x68, "JfgLevelActorObj.cam_sub_data offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgLevelActorObj, link_6C) == 0x6C, "JfgLevelActorObj.link_6C offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgLevelActorObj, runtime_flags) == 0x84, "JfgLevelActorObj.runtime_flags offset mismatch");

/* Player control / weapon state block passed to camera and firing helpers. */
typedef struct JfgPlayerControl {
    s8 player_id;
    s8 char_slot;
    u8 reserved_02[0xBE];
    s32 sound_handle_C0;
    u8 reserved_C4[0x38];
    s32 aim_override_FC;
    u8 reserved_100[0x0A];
    s16 state_10A;
    u8 reserved_10C[0xBE];
    s16 aim_yaw_1CA;
    s16 aim_pitch_1CC;
    u8 reserved_1CE[0x14];
    s16 cam_pitch_1E2;
    u8 reserved_1E4[0x18];
    s32 cam_spring_a[8];
    s32 cam_spring_b[8];
    u8 reserved_23C[0x2D0];
    JfgLevelActorObj *cam_target_obj;
    u8 reserved_510[0x28];
    u8 weapon_fire_delay;
    u8 reserved_539;
    u16 sound_id_53A;
    u8 reserved_53C[2];
    s16 charge_53E;
    u8 flags_540;
    u8 reserved_541[3];
    Vec3f turret_cam_pos;
    u8 reserved_550[0x14];
    OpaquePtr overlay_weapon_state_564;
    u8 weapon_mode_568;
    u8 reserved_569[0x0B];
    u8 smooth_cam;
} JfgPlayerControl;
STATIC_ASSERT(offsetof(JfgPlayerControl, sound_handle_C0) == 0xC0, "JfgPlayerControl.sound_handle_C0 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, aim_override_FC) == 0xFC, "JfgPlayerControl.aim_override_FC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, state_10A) == 0x10A, "JfgPlayerControl.state_10A offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, aim_yaw_1CA) == 0x1CA, "JfgPlayerControl.aim_yaw_1CA offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, aim_pitch_1CC) == 0x1CC, "JfgPlayerControl.aim_pitch_1CC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, cam_pitch_1E2) == 0x1E2, "JfgPlayerControl.cam_pitch_1E2 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, cam_spring_a) == 0x1FC, "JfgPlayerControl.cam_spring_a offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerControl, cam_spring_b) == 0x21C, "JfgPlayerControl.cam_spring_b offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, cam_target_obj) == 0x50C, "JfgPlayerControl.cam_target_obj offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, weapon_fire_delay) == 0x538, "JfgPlayerControl.weapon_fire_delay offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, sound_id_53A) == 0x53A, "JfgPlayerControl.sound_id_53A offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, charge_53E) == 0x53E, "JfgPlayerControl.charge_53E offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, flags_540) == 0x540, "JfgPlayerControl.flags_540 offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, turret_cam_pos) == 0x544, "JfgPlayerControl.turret_cam_pos offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, overlay_weapon_state_564) == 0x564, "JfgPlayerControl.overlay_weapon_state_564 offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, weapon_mode_568) == 0x568, "JfgPlayerControl.weapon_mode_568 offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerControl, smooth_cam) == 0x574, "JfgPlayerControl.smooth_cam offset mismatch");

/* Character weapon state returned by mainGetGameCharacter(). */
typedef struct Wave3aCamLvlJfgCharWeaponState {
    u8 reserved_00[0x14];
    u16 weapon_ammo[16];
    u8 reserved_34[0x3C];
    u8 weapon_id;
} Wave3aCamLvlJfgCharWeaponState;
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgCharWeaponState, weapon_ammo) == 0x14, "JfgCharWeaponState.weapon_ammo offset mismatch");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgCharWeaponState, weapon_id) == 0x70, "JfgCharWeaponState.weapon_id offset mismatch");

/* Weapon shot definition passed to level_helper_24. */
typedef struct JfgWeaponShotDef {
    u8 pad_00;
    u8 shot_flag_c;
    u8 pad_02;
    u8 damage;
    u8 pad_04;
    u8 fire_delay;
    s8 charge_mode;
    u8 burst_or_flag_b;
    s16 spread_x;
    s16 spread_y;
    s32 reserved_0C;
    f32 range;
} JfgWeaponShotDef;
STATIC_ASSERT(offsetof(JfgWeaponShotDef, fire_delay) == 0x05, "JfgWeaponShotDef.fire_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponShotDef, spread_x) == 0x08, "JfgWeaponShotDef.spread_x offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponShotDef, spread_y) == 0x0A, "JfgWeaponShotDef.spread_y offset mismatch");
STATIC_ASSERT(offsetof(JfgWeaponShotDef, range) == 0x10, "JfgWeaponShotDef.range offset mismatch");

/* Spawned object header returned by objSetupObject(). */
typedef struct JfgSpawnedObj {
    u8 reserved_00[0x3C];
    s32 link_3C;
} JfgSpawnedObj;
STATIC_ASSERT(offsetof(JfgSpawnedObj, link_3C) == 0x3C, "JfgSpawnedObj.link_3C offset mismatch");

/* Active camera object pointed to by controlcam. */
typedef struct JfgCameraObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_06[6];
    Vec3f pos;
    u8 reserved_18[0x25];
    u8 cam_toggle_3D;
} JfgCameraObj;
STATIC_ASSERT(offsetof(JfgCameraObj, pos) == 0x0C, "JfgCameraObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCameraObj, cam_toggle_3D) == 0x3D, "JfgCameraObj.cam_toggle_3D offset mismatch");

/* Camera properties object returned by camGetPtr(). */
typedef struct JfgCamPtrObj {
    u8 reserved_00[0x2C];
    f32 fov;
} JfgCamPtrObj;
STATIC_ASSERT(offsetof(JfgCamPtrObj, fov) == 0x2C, "JfgCamPtrObj.fov offset mismatch");

/* 32-byte lobby/target camera state starting at gEngineStateVar_164 (0x800F6DC8). */
typedef struct JfgLobbyCamTarget {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags;
    Vec3f pos;
    Vec3f offset;
} JfgLobbyCamTarget;
STATIC_ASSERT(sizeof(JfgLobbyCamTarget) == 0x20, "JfgLobbyCamTarget must be 32 bytes");
STATIC_ASSERT(offsetof(JfgLobbyCamTarget, flags) == 0x06, "JfgLobbyCamTarget.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamTarget, pos) == 0x08, "JfgLobbyCamTarget.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamTarget, offset) == 0x14, "JfgLobbyCamTarget.offset offset mismatch");

/* Per-player 44-byte camera aim blend state at gEngineStateVar_174 (0x800F6E58). */
typedef struct JfgCamAimBlendState {
    u8 reserved_00[0x18];
    f32 zoom_factor;
    f32 blend_vel;
    u8 reserved_20[0x0C];
} JfgCamAimBlendState;
STATIC_ASSERT(sizeof(JfgCamAimBlendState) == 0x2C, "JfgCamAimBlendState must be 44 bytes");
STATIC_ASSERT(offsetof(JfgCamAimBlendState, zoom_factor) == 0x18, "JfgCamAimBlendState.zoom_factor offset mismatch");
STATIC_ASSERT(offsetof(JfgCamAimBlendState, blend_vel) == 0x1C, "JfgCamAimBlendState.blend_vel offset mismatch");

/* 9-float camera aim offset preset starting at gEngineDataVar_137 (0x800A2C60). */
typedef struct JfgCamAimPreset {
    f32 vals[JFG_CAM_AIM_PRESET_FLOATS];
} JfgCamAimPreset;
STATIC_ASSERT(sizeof(JfgCamAimPreset) == 0x24, "JfgCamAimPreset must be 36 bytes");

/* Result block written by trackNearestIntersection(). */
typedef struct JfgTrackHitResult {
    JfgLevelActorObj *hit_obj;
    Vec3f hit_pos;
} JfgTrackHitResult;
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgTrackHitResult) == 0x10, "JfgTrackHitResult must be 16 bytes");

/* 12-byte and 6-byte weapon projectile table entries (gEngineDataVar_113 / gEngineDataVar_114). */
typedef struct JfgWeaponTable113Entry {
    u8 bytes[0x0C];
} JfgWeaponTable113Entry;
STATIC_ASSERT(sizeof(JfgWeaponTable113Entry) == 0x0C, "JfgWeaponTable113Entry must be 12 bytes");

typedef struct JfgWeaponTable114Entry {
    u8 bytes[0x06];
} JfgWeaponTable114Entry;
STATIC_ASSERT(sizeof(JfgWeaponTable114Entry) == 0x06, "JfgWeaponTable114Entry must be 6 bytes");

/* Projectile setup descriptors passed to objSetupObject(). */
typedef struct JfgProjSetup25 {
    s16 type_id;
    u16 reserved_02;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s8 shot_flag_a;
    s8 shot_flag_b;
    s16 rot_x;
    s16 rot_y;
    f32 speed;
    OpaquePtr owner;
} JfgProjSetup25;
STATIC_ASSERT(offsetof(JfgProjSetup25, pos_x) == 0x04, "JfgProjSetup25.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup25, shot_flag_a) == 0x0A, "JfgProjSetup25.shot_flag_a offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup25, rot_x) == 0x0C, "JfgProjSetup25.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup25, speed) == 0x10, "JfgProjSetup25.speed offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup25, owner) == 0x14, "JfgProjSetup25.owner offset mismatch");

typedef struct JfgProjSetup26 {
    s16 type_id;
    s8 sub_type;
    s8 setup_flags_03;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s8 shot_flag_a;
    s8 shot_flag_b;
    s16 rot_x;
    s16 rot_y;
    s8 shot_flag_c;
    s8 spawn_flag_11;
    u8 weapon_id;
    s8 owner_flag_13;
    f32 speed;
    OpaquePtr owner;
    OpaquePtr table_113_entry;
    OpaquePtr table_114_entry;
} JfgProjSetup26;
STATIC_ASSERT(offsetof(JfgProjSetup26, pos_x) == 0x04, "JfgProjSetup26.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup26, shot_flag_a) == 0x0A, "JfgProjSetup26.shot_flag_a offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup26, rot_x) == 0x0C, "JfgProjSetup26.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup26, shot_flag_c) == 0x10, "JfgProjSetup26.shot_flag_c offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup26, weapon_id) == 0x12, "JfgProjSetup26.weapon_id offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup26, speed) == 0x14, "JfgProjSetup26.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup26, owner) == 0x18, "JfgProjSetup26.owner offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup26, table_113_entry) == 0x1C, "JfgProjSetup26.table_113_entry offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup26, table_114_entry) == 0x20, "JfgProjSetup26.table_114_entry offset mismatch");

typedef struct JfgProjSetup27 {
    s16 type_id;
    s8 sub_type;
    s8 setup_flags_03;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s8 shot_flag_a;
    u8 burst_count;
    f32 speed;
    OpaquePtr owner;
    u32 reserved_14;
    s16 offset_angle_a;
    s16 offset_angle_b;
    s16 offset_angle_c;
    s16 rot_x;
    s16 rot_y;
    s16 delay_frames;
    s8 spawn_flag_24;
    s8 reserved_25;
    s8 weapon_id;
} JfgProjSetup27;
STATIC_ASSERT(offsetof(JfgProjSetup27, burst_count) == 0x0B, "JfgProjSetup27.burst_count offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup27, speed) == 0x0C, "JfgProjSetup27.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup27, owner) == 0x10, "JfgProjSetup27.owner offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup27, offset_angle_a) == 0x18, "JfgProjSetup27.offset_angle_a offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup27, rot_x) == 0x1E, "JfgProjSetup27.rot_x offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup27, delay_frames) == 0x22, "JfgProjSetup27.delay_frames offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup27, weapon_id) == 0x26, "JfgProjSetup27.weapon_id offset mismatch");

typedef struct JfgProjSetup28 {
    s16 type_id;
    s8 sub_type;
    s8 setup_flags_03;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s8 shot_flag_a;
    s8 shot_flag_b;
    f32 speed;
    OpaquePtr owner;
    OpaquePtr target_obj;
    u8 reserved_18[6];
    s16 rot_x;
    s16 rot_y;
    u8 reserved_22[2];
    s8 weapon_id;
    u8 target_part;
    s8 homing_flag;
} JfgProjSetup28;
STATIC_ASSERT(offsetof(JfgProjSetup28, shot_flag_b) == 0x0B, "JfgProjSetup28.shot_flag_b offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup28, speed) == 0x0C, "JfgProjSetup28.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgProjSetup28, owner) == 0x10, "JfgProjSetup28.owner offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup28, target_obj) == 0x14, "JfgProjSetup28.target_obj offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup28, rot_x) == 0x1E, "JfgProjSetup28.rot_x offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup28, weapon_id) == 0x24, "JfgProjSetup28.weapon_id offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup28, target_part) == 0x25, "JfgProjSetup28.target_part offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgProjSetup28, homing_flag) == 0x26, "JfgProjSetup28.homing_flag offset mismatch");

static inline JfgCameraObj *jfgGetControlCam(void) {
    return (JfgCameraObj *)(uintptr_t)controlcam;
}

static inline OpaquePtr jfgGetControlCamOpaque(void) {
    return (OpaquePtr)(uintptr_t)controlcam;
}

static inline JfgLobbyCamTarget *jfgGetLobbyCamTarget(void) {
    return (JfgLobbyCamTarget *)(void *)&gEngineStateVar_164;
}

static inline JfgCamAimBlendState *jfgGetCamAimBlendState(s32 player_slot) {
    return &((JfgCamAimBlendState *)(void *)&gEngineStateVar_174)[player_slot];
}

static inline const JfgCamAimPreset *jfgGetCamAimPresets(void) {
    return (const JfgCamAimPreset *)(const void *)&gEngineDataVar_137;
}

static inline OpaquePtr jfgGetWeaponTable113Entry(u8 weapon_idx) {
    JfgWeaponTable113Entry *entries = (JfgWeaponTable113Entry *)(void *)&gEngineDataVar_113;
    return &entries[weapon_idx];
}

static inline OpaquePtr jfgGetWeaponTable114Entry(u8 weapon_idx) {
    JfgWeaponTable114Entry *entries = (JfgWeaponTable114Entry *)(void *)&gEngineDataVar_114;
    return &entries[weapon_idx];
}

static inline s32 jfgF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgOpaqueToS32Addr(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B06_H */
