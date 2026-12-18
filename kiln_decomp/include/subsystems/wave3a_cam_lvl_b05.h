#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B05_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B05_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/entity.h"

/*
 * Typed structures and constants for level/bsp_traversal.c and
 * level/bsp_traversal_helpers.c (batch wave3a_cam_lvl_b05).
 */

#define JFG_PLAYER_MAX_PARTS            8
#define JFG_PLAYER_MAX_WEAPONS          16
#define JFG_WEAPON_MASK_WRAP_BIT        0x10000
#define JFG_ANGLE_90_DEG                0x4000
#define JFG_ANGLE_ALIGN_MASK            0xFFF0
#define JFG_CAM_BLEND_RATE              0.125f
#define JFG_SND_COMPANION_STOP_ID       0x97U
#define JFG_SND_WEAPON_FIRE             0x2F

#define JFG_OBJ_TYPE_COMPANION          0xB6
#define JFG_OBJ_TYPE_BURST_DEBRIS       0xF0
#define JFG_OBJ_TYPE_SHOT_A             0x72
#define JFG_OBJ_TYPE_SHOT_B             0x39
#define JFG_OBJ_TYPE_SHOT_C0            0x127
#define JFG_OBJ_TYPE_SHOT_C1            0x147
#define JFG_OBJ_TYPE_SHOT_C2            0x148

#define JFG_WEAPON_STAT_SHOT_A          8
#define JFG_WEAPON_STAT_SHOT_B          9
#define JFG_WEAPON_STAT_SHOT_C01        0x0B
#define JFG_WEAPON_STAT_SHOT_C2         0x0C

#define JFG_WEAPON_SLOT_SPECIAL         0x0D
#define JFG_HELD_ENTITY_TAG_SPECIAL     0x59

/* Camera/transform rig state passed to level_helper_18..21. */
typedef struct JfgCamRig {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad_06[6];
    Vec3f pos;
    u8 pad_18[0x30];
    f32 blend_cur;
    f32 blend_target;
} JfgCamRig;

STATIC_ASSERT(sizeof(JfgCamRig) == 0x50, "JfgCamRig must be 0x50 bytes");
STATIC_ASSERT(offsetof(JfgCamRig, rot_x) == 0x00, "JfgCamRig.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCamRig, rot_y) == 0x02, "JfgCamRig.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgCamRig, rot_z) == 0x04, "JfgCamRig.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgCamRig, pos) == 0x0C, "JfgCamRig.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamRig, blend_cur) == 0x48, "JfgCamRig.blend_cur offset mismatch");
STATIC_ASSERT(offsetof(JfgCamRig, blend_target) == 0x4C, "JfgCamRig.blend_target offset mismatch");

/* Character weapon unlock mask, ammo counts, and selected weapon index. */
typedef struct JfgCharWeaponState {
    u8 pad_00[0x0A];
    u16 weapon_mask;
    u8 pad_0C[0x08];
    u16 weapon_ammo[JFG_PLAYER_MAX_WEAPONS];
    u8 pad_34[0x3C];
    u8 current_weapon;
    u8 pad_71[5];
} JfgCharWeaponState;

STATIC_ASSERT(sizeof(JfgCharWeaponState) == 0x76, "JfgCharWeaponState must be 0x76 bytes");
STATIC_ASSERT(offsetof(JfgCharWeaponState, weapon_mask) == 0x0A, "JfgCharWeaponState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgCharWeaponState, weapon_ammo) == 0x14, "JfgCharWeaponState.weapon_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgCharWeaponState, current_weapon) == 0x70, "JfgCharWeaponState.current_weapon offset mismatch");

/* Per-part entry in player rig descriptor table. */
typedef struct JfgPlayerRigPart {
    u8 pad_00[0x11];
    u8 active_flag;
} JfgPlayerRigPart;

STATIC_ASSERT(offsetof(JfgPlayerRigPart, active_flag) == 0x11, "JfgPlayerRigPart.active_flag offset mismatch");

typedef struct JfgPlayerRig {
    JfgPlayerRigPart **parts;
    u8 pad_04;
    u8 active_mask;
} JfgPlayerRig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerRig, active_mask) == 0x05, "JfgPlayerRig.active_mask offset mismatch");
#endif

/* Double-buffered 4x4 transform matrices on player render state. */
typedef struct JfgPlayerMtxState {
    u8 pad_00[0x80];
    Mtx44 matrices[2];
    u8 pad_100[0x2B];
    u8 active_mtx_idx;
} JfgPlayerMtxState;

STATIC_ASSERT(offsetof(JfgPlayerMtxState, matrices) == 0x80, "JfgPlayerMtxState.matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerMtxState, active_mtx_idx) == 0x12B, "JfgPlayerMtxState.active_mtx_idx offset mismatch");

typedef struct JfgPlayerRenderSlot {
    u8 pad_00[0x5C];
    JfgPlayerMtxState *mtx_state;
} JfgPlayerRenderSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerRenderSlot, mtx_state) == 0x5C, "JfgPlayerRenderSlot.mtx_state offset mismatch");
#endif

typedef struct JfgCompanionSubState {
    u8 pad_00[0xA7D];
    s8 active_flag;
} JfgCompanionSubState;

STATIC_ASSERT(offsetof(JfgCompanionSubState, active_flag) == 0xA7D, "JfgCompanionSubState.active_flag offset mismatch");

/* Spawned projectile / companion object header returned by objSetupObject. */
typedef struct JfgSpawnObj {
    u8 pad_00[0x1C];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u8 pad_28[0x14];
    s32 init_word_3C;
    u8 pad_40[0x28];
    OpaquePtr state_ptr;
} JfgSpawnObj;

STATIC_ASSERT(offsetof(JfgSpawnObj, vel_x) == 0x1C, "JfgSpawnObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObj, vel_y) == 0x20, "JfgSpawnObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObj, vel_z) == 0x24, "JfgSpawnObj.vel_z offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObj, init_word_3C) == 0x3C, "JfgSpawnObj.init_word_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgSpawnObj, state_ptr) == 0x68, "JfgSpawnObj.state_ptr offset mismatch");

/* Player/character runtime state accessed by level_helper_17..33. */
typedef struct JfgCharRigState {
    s8 char_id;
    u8 mode;
    u8 pad_02[0xBE];
    s32 sound_handle;
    u8 pad_C4[0x5A];
    s16 angle_off_11E;
    s16 angle_off_120;
    s16 angle_122;
    s16 pad_124;
    s16 angle_126;
    s16 pad_128;
    s16 aim_rot_y;
    s16 aim_rot_z;
    u8 pad_12E[0x1E];
    Vec3f interp_start;
    Vec3f interp_end;
    f32 interp_t;
    u8 pad_168[0x10];
    f32 height_178;
    s16 pad_17C;
    s16 angle_17E;
    s16 pad_180;
    s16 angle_182;
    u8 pad_184[0x1C];
    OpaquePtr weapon_obj;
    u8 pad_1A4[0x1BC];
    JfgPlayerRig *rig;
    Vec3f part_base_pos[JFG_PLAYER_MAX_PARTS];
    Vec3f part_world_pos[JFG_PLAYER_MAX_PARTS];
    Vec3f part_vel[JFG_PLAYER_MAX_PARTS];
    u8 pad_484[0x8C];
    JfgPlayerRenderSlot *render_slot;
    u8 pad_514[0x1C];
    s8 part_count;
    u8 pad_531;
    u8 active_part_mask;
    u8 pad_533[2];
    s8 part_timer;
    u8 pad_536[4];
    u16 sound_id;
    u8 pad_53C[0x24];
    JfgSpawnObj *companion_obj;
    u8 pad_564[4];
    u8 state_568;
    u8 pad_569[0x63];
    JfgEntityRecord *held_obj;
} JfgCharRigState;

STATIC_ASSERT(offsetof(JfgCharRigState, sound_handle) == 0xC0, "JfgCharRigState.sound_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, angle_off_11E) == 0x11E, "JfgCharRigState.angle_off_11E offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, aim_rot_y) == 0x12A, "JfgCharRigState.aim_rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, interp_start) == 0x14C, "JfgCharRigState.interp_start offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, interp_t) == 0x164, "JfgCharRigState.interp_t offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, height_178) == 0x178, "JfgCharRigState.height_178 offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, weapon_obj) == 0x1A0, "JfgCharRigState.weapon_obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCharRigState, rig) == 0x360, "JfgCharRigState.rig offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, part_base_pos) == 0x364, "JfgCharRigState.part_base_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, part_world_pos) == 0x3C4, "JfgCharRigState.part_world_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, part_vel) == 0x424, "JfgCharRigState.part_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, render_slot) == 0x510, "JfgCharRigState.render_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, part_count) == 0x530, "JfgCharRigState.part_count offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, sound_id) == 0x53A, "JfgCharRigState.sound_id offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, companion_obj) == 0x560, "JfgCharRigState.companion_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, state_568) == 0x568, "JfgCharRigState.state_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgCharRigState, held_obj) == 0x5CC, "JfgCharRigState.held_obj offset mismatch");
#endif

/* Setup descriptors passed to objSetupObject in level_helper_29..33. */
typedef struct JfgSetupTypeB6 {
    s16 type_id;
    s8 def_size;
    u8 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad_0A[6];
    OpaquePtr owner;
    s16 val_14;
    s16 val_16;
    s16 val_18;
    s16 val_1A;
    s16 val_1C;
    s16 val_1E;
    s16 val_20;
    s16 val_22;
    s16 val_24;
    s16 val_26;
    u8 val_28;
    s8 val_29;
    s8 val_2A;
    u8 pad_2B;
} JfgSetupTypeB6;

STATIC_ASSERT(offsetof(JfgSetupTypeB6, pos_x) == 0x04, "JfgSetupTypeB6.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSetupTypeB6, owner) == 0x10, "JfgSetupTypeB6.owner offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSetupTypeB6) == 0x2C, "JfgSetupTypeB6 must be 0x2C bytes");
STATIC_ASSERT(offsetof(JfgSetupTypeB6, val_28) == 0x28, "JfgSetupTypeB6.val_28 offset mismatch");
#endif

typedef struct JfgSetupTypeF0 {
    s16 type_id;
    s8 def_size;
    s8 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rand_val;
    f32 speed;
} JfgSetupTypeF0;

STATIC_ASSERT(sizeof(JfgSetupTypeF0) == 0x14, "JfgSetupTypeF0 must be 0x14 bytes");
STATIC_ASSERT(offsetof(JfgSetupTypeF0, rot_x) == 0x0A, "JfgSetupTypeF0.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSetupTypeF0, speed) == 0x10, "JfgSetupTypeF0.speed offset mismatch");

typedef struct JfgSetupType72 {
    s16 type_id;
    s8 def_size;
    s8 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s8 extra_a;
    s8 extra_b;
    s16 rot_x;
    s16 rot_y;
    f32 speed;
    OpaquePtr owner;
    s8 setup_flag_18;
    u8 pad_19[3];
} JfgSetupType72;

STATIC_ASSERT(offsetof(JfgSetupType72, speed) == 0x10, "JfgSetupType72.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSetupType72) == 0x1C, "JfgSetupType72 must be 0x1C bytes");
STATIC_ASSERT(offsetof(JfgSetupType72, owner) == 0x14, "JfgSetupType72.owner offset mismatch");
STATIC_ASSERT(offsetof(JfgSetupType72, setup_flag_18) == 0x18, "JfgSetupType72.setup_flag_18 offset mismatch");
#endif

typedef struct JfgSetupType39 {
    s16 type_id;
    s8 def_size;
    s8 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} JfgSetupType39;

STATIC_ASSERT(sizeof(JfgSetupType39) == 0x0A, "JfgSetupType39 must be 0x0A bytes");
STATIC_ASSERT(offsetof(JfgSetupType39, pos_x) == 0x04, "JfgSetupType39.pos_x offset mismatch");

typedef struct JfgSetupType127 {
    s16 type_id;
    s8 def_size;
    s8 flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 mode_a;
    u8 mode_b;
    s16 rot_x;
    s16 rot_y;
    f32 speed;
    OpaquePtr owner;
    s8 extra_a;
    s8 extra_b;
    u8 pad_1A[2];
} JfgSetupType127;

STATIC_ASSERT(offsetof(JfgSetupType127, speed) == 0x10, "JfgSetupType127.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSetupType127) == 0x1C, "JfgSetupType127 must be 0x1C bytes");
STATIC_ASSERT(offsetof(JfgSetupType127, owner) == 0x14, "JfgSetupType127.owner offset mismatch");
STATIC_ASSERT(offsetof(JfgSetupType127, extra_a) == 0x18, "JfgSetupType127.extra_a offset mismatch");
#endif

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B05_H */
