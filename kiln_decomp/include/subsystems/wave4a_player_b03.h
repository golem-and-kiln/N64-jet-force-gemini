#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B03_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and ABI adapters for
 * player/floyd_companion_7_ext.c and player/floyd_companion_7_helpers.c
 * (batch wave4a_player_b03).
 */

#define JFG_B03_NUM_WEAPONS             16
#define JFG_B03_UPGRADE_ITEM_ID         0x12

#define JFG_B03_FLAG540_MUZZLE          0x02U
#define JFG_B03_FLAG540_SPIN_PREV       0x10U
#define JFG_B03_FLAG540_SPIN_NEXT       0x20U
#define JFG_B03_FLAG540_SPIN_MASK       0x30U
#define JFG_B03_FLAG540_RAPID           0x40U
#define JFG_B03_FLAG540_CHARGING        0x80U

#define JFG_B03_FLAG543_LOCKED_FIRE     0x80U

#define JFG_B03_FLASH_NIBBLE_MASK       0x0FU
#define JFG_B03_FLASH_RESET_VAL         0x0AU

#define JFG_B03_OBJ_TYPE_ALT_TARGET     0x18
#define JFG_B03_OBJ_TYPE_HELD_SPECIAL   0x59
#define JFG_B03_OBJ_TYPE_PLAYER_TARGET  0x9B

#define JFG_B03_ALT_SUBTYPE_EXCLUDED    0x0CU
#define JFG_B03_TYPE_FLAG_TARGETABLE    0x40U
#define JFG_B03_TYPE_FLAG_IGNORED       0x1000U
#define JFG_B03_PART_FLAG_DISABLED      0x40000000

#define JFG_B03_MODE_STOP_HOLD          4U
#define JFG_B03_MODE_AIM_LOCK_5         5U
#define JFG_B03_MODE_CLEAR_WEAPON_MASK  0x0FU
#define JFG_B03_MODE_CLEAR_WEAPON_VAL   0x0AU
#define JFG_B03_MODE_AIM_LOCK_B         0x0BU
#define JFG_B03_MODE_CHARGING_MASK      0x20U

#define JFG_B03_SND_DUMMY_SHOT          3
#define JFG_B03_SND_FLAME_STOP_ID       1U
#define JFG_B03_SND_MG_WINDUP_ID        8U
#define JFG_B03_SND_MG_STOP_ID          0x0E
#define JFG_B03_SND_COMPANION_STOP_ID   0x97U
#define JFG_B03_SND_CHARGE_START_ID     0xFAU
#define JFG_B03_SND_WATER_BLOCK_ID      0x1C8
#define JFG_B03_SND_MG_TAIL_ID          0x1E1
#define JFG_B03_SND_LOCK_ON_BASE        0x1E4

#define JFG_B03_CHECKSUM_MAGIC          0xE773U

#define JFG_B03_AIM_INIT_SCORE          (-32768.0f)
#define JFG_B03_AIM_PRIORITY_BONUS      32768.0f
#define JFG_B03_AIM_9B_PREV_YAW         0x2AAA
#define JFG_B03_AIM_9B_PREV_PITCH       0x3800
#define JFG_B03_AIM_9B_SCAN_YAW         0x2000
#define JFG_B03_AIM_9B_SCAN_PITCH       0x3000

typedef enum JfgB03WeaponSlot {
    JFG_B03_WEAPON_PISTOL = 0,
    JFG_B03_WEAPON_HOMING = 1,
    JFG_B03_WEAPON_MACHINE_GUN = 2,
    JFG_B03_WEAPON_GRENADE = 3,
    JFG_B03_WEAPON_COMPANION = 4,
    JFG_B03_WEAPON_TRI_ROCKET = 5,
    JFG_B03_WEAPON_FLAMETHROWER = 6,
    JFG_B03_WEAPON_SNIPER = 7,
    JFG_B03_WEAPON_REMOTE_11 = 11,
    JFG_B03_WEAPON_MINE_12 = 12,
    JFG_B03_WEAPON_SHURIKEN = 13
} JfgB03WeaponSlot;

/* Character weapon unlock mask, ammo counts, and currently selected slot. */
typedef struct JfgB03CharWeaponState {
    u8 reserved_00[0x0A];
    u16 weapon_mask;
    u8 reserved_0C[0x08];
    u16 weapon_ammo[JFG_B03_NUM_WEAPONS];
    u8 reserved_34[0x3C];
    u8 current_weapon;
    u8 reserved_71[5];
} JfgB03CharWeaponState;

STATIC_ASSERT(offsetof(JfgB03CharWeaponState, weapon_mask) == 0x0A, "JfgB03CharWeaponState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgB03CharWeaponState, weapon_ammo) == 0x14, "JfgB03CharWeaponState.weapon_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgB03CharWeaponState, current_weapon) == 0x70, "JfgB03CharWeaponState.current_weapon offset mismatch");

/* 3-byte RGB muzzle light color entry in gEngineDataVar_160. */
typedef struct JfgB03WeaponLightColor {
    u8 r;
    u8 g;
    u8 b;
} JfgB03WeaponLightColor;

STATIC_ASSERT(sizeof(JfgB03WeaponLightColor) == 3, "JfgB03WeaponLightColor must be 3 bytes");

/* 48-byte weapon table entry at weaponTable (0x800A1490). */
typedef struct JfgB03WeaponShotDef {
    u8 reserved_00[2];
    u8 recoil_02;
    u8 reserved_03[2];
    u8 fire_delay;
    s8 burst_delay;
    u8 reserved_07;
    s16 spread_x;
    s16 spread_y;
    s32 reserved_0C;
    f32 range;
    u8 reserved_14[0x1C];
} JfgB03WeaponShotDef;

STATIC_ASSERT(sizeof(JfgB03WeaponShotDef) == 0x30, "JfgB03WeaponShotDef must be 48 bytes");
STATIC_ASSERT(offsetof(JfgB03WeaponShotDef, recoil_02) == 0x02, "JfgB03WeaponShotDef.recoil_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03WeaponShotDef, fire_delay) == 0x05, "JfgB03WeaponShotDef.fire_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgB03WeaponShotDef, burst_delay) == 0x06, "JfgB03WeaponShotDef.burst_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgB03WeaponShotDef, range) == 0x10, "JfgB03WeaponShotDef.range offset mismatch");

/* 52-byte target hitbox sub-part entry. */
typedef struct JfgB03TargetPart {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x16];
    u8 weight;
    u8 reserved_2F;
    s32 flags;
} JfgB03TargetPart;

STATIC_ASSERT(sizeof(JfgB03TargetPart) == 0x34, "JfgB03TargetPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgB03TargetPart, pos) == 0x0C, "JfgB03TargetPart.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB03TargetPart, weight) == 0x2E, "JfgB03TargetPart.weight offset mismatch");
STATIC_ASSERT(offsetof(JfgB03TargetPart, flags) == 0x30, "JfgB03TargetPart.flags offset mismatch");

/* Target hitbox/aim record referenced at actor->hitbox (+0x4C). */
typedef struct JfgB03TargetHitbox {
    u8 reserved_00[0x06];
    s16 hp;
    u8 reserved_08[0x04];
    Vec3f center;
    u8 reserved_18[0x1A];
    s16 part_count;
    u8 reserved_34[0x0C];
    JfgB03TargetPart *parts;
} JfgB03TargetHitbox;

STATIC_ASSERT(offsetof(JfgB03TargetHitbox, hp) == 0x06, "JfgB03TargetHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgB03TargetHitbox, center) == 0x0C, "JfgB03TargetHitbox.center offset mismatch");
STATIC_ASSERT(offsetof(JfgB03TargetHitbox, part_count) == 0x32, "JfgB03TargetHitbox.part_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB03TargetHitbox, parts) == 0x40, "JfgB03TargetHitbox.parts offset mismatch");
#endif

/* Object type metadata referenced at actor->type_info (+0x40). */
typedef struct JfgB03ObjTypeInfo {
    u8 reserved_00[0x14];
    u16 flags_14;
} JfgB03ObjTypeInfo;

STATIC_ASSERT(offsetof(JfgB03ObjTypeInfo, flags_14) == 0x14, "JfgB03ObjTypeInfo.flags_14 offset mismatch");

/* Sub-state layout shared by held/target/weapon objects at actor->state_ptr (+0x68). */
typedef struct JfgB03TargetSubState {
    OpaquePtr owner_obj;
    u8 reserved_04[0x16];
    u8 sub_type_1a;
    u8 reserved_1b[0x03];
    s16 timer_1e;
    u8 reserved_20[0x7C];
    s32 active_flag_9c;
} JfgB03TargetSubState;

STATIC_ASSERT(offsetof(JfgB03TargetSubState, owner_obj) == 0x00, "JfgB03TargetSubState.owner_obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB03TargetSubState, sub_type_1a) == 0x1A, "JfgB03TargetSubState.sub_type_1a offset mismatch");
STATIC_ASSERT(offsetof(JfgB03TargetSubState, timer_1e) == 0x1E, "JfgB03TargetSubState.timer_1e offset mismatch");
STATIC_ASSERT(offsetof(JfgB03TargetSubState, active_flag_9c) == 0x9C, "JfgB03TargetSubState.active_flag_9c offset mismatch");
#endif

/* Floyd companion state slice referenced at companion_obj->state_ptr (+0x68). */
typedef struct JfgB03CompanionState {
    u8 reserved_00[0xA58];
    f32 charge_metric_a58;
    u8 reserved_a5c[0x21];
    s8 active_flag;
} JfgB03CompanionState;

STATIC_ASSERT(offsetof(JfgB03CompanionState, charge_metric_a58) == 0xA58, "JfgB03CompanionState.charge_metric_a58 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03CompanionState, active_flag) == 0xA7D, "JfgB03CompanionState.active_flag offset mismatch");

/* Actor/object instance header used by player weapon and aim routines. */
typedef struct JfgB03ActorObj {
    s16 rot_x;
    s16 rot_z;
    s16 rot_y;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x28];
    JfgB03ObjTypeInfo *type_info;
    u32 reserved_44;
    s16 obj_type;
    s16 model_id;
    JfgB03TargetHitbox *hitbox;
    u8 reserved_50[0x18];
    OpaquePtr state_ptr;
} JfgB03ActorObj;

STATIC_ASSERT(offsetof(JfgB03ActorObj, rot_x) == 0x00, "JfgB03ActorObj.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgB03ActorObj, rot_z) == 0x02, "JfgB03ActorObj.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgB03ActorObj, pos) == 0x0C, "JfgB03ActorObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB03ActorObj, type_info) == 0x40, "JfgB03ActorObj.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgB03ActorObj, obj_type) == 0x48, "JfgB03ActorObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB03ActorObj, hitbox) == 0x4C, "JfgB03ActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgB03ActorObj, state_ptr) == 0x68, "JfgB03ActorObj.state_ptr offset mismatch");
#endif

/* Player controller state block passed to weapon and aim functions. */
typedef struct JfgB03PlayerControl {
    s8 player_id;
    s8 char_slot;
    u8 alive_flag_02;
    u8 reserved_03[0x59];
    f32 water_level_5c;
    u8 reserved_60[0x60];
    s32 sound_handle_c0;
    u8 reserved_C4[0x2C];
    s32 sound_handle_f0;
    u8 reserved_F4[0xAC];
    JfgB03ActorObj *weapon_obj;
    JfgB03ActorObj *aim_target;
    u8 reserved_1A8[0x1E];
    s16 target_yaw_1c6;
    s16 target_pitch_1c8;
    s16 aim_yaw_1ca;
    s16 aim_pitch_1cc;
    u8 reserved_1CE[0x0A];
    s16 aim_yaw_delta_1d8;
    s16 aim_pitch_delta_1da;
    u8 reserved_1DC[0x18];
    s8 aim_timer_1f4;
    s8 aim_timer_1f5;
    s8 recoil_timer_1f6;
    u8 recoil_amount_1f7;
    s8 aim_timer_1f8;
    u8 reserved_1F9[0x313];
    OpaquePtr cam_target_obj;
    u8 reserved_510[0x28];
    s8 weapon_fire_delay;
    u8 reserved_539;
    u16 sound_id_53a;
    u8 reserved_53C;
    s8 burst_delay_53d;
    s16 charge_53e;
    u8 flags_540;
    u8 aim_flash_541;
    u8 fire_heat_542;
    u8 flags_543;
    u8 reserved_544[0x14];
    OpaquePtr light_558;
    u8 reserved_55C[0x04];
    JfgB03ActorObj *companion_obj;
    OpaquePtr overlay_weapon_state_564;
    u8 weapon_mode_568;
    u8 reserved_569[0x1C];
    s8 selected_weapon_585;
    u8 reserved_586[0x46];
    JfgB03ActorObj *held_obj_5cc;
    s32 lock_sound_handle_5d0;
    s32 mg_tail_sound_handle_5d4;
} JfgB03PlayerControl;

STATIC_ASSERT(offsetof(JfgB03PlayerControl, alive_flag_02) == 0x02, "JfgB03PlayerControl.alive_flag_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, water_level_5c) == 0x5C, "JfgB03PlayerControl.water_level_5c offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, sound_handle_c0) == 0xC0, "JfgB03PlayerControl.sound_handle_c0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, sound_handle_f0) == 0xF0, "JfgB03PlayerControl.sound_handle_f0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, weapon_obj) == 0x1A0, "JfgB03PlayerControl.weapon_obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_target) == 0x1A4, "JfgB03PlayerControl.aim_target offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, target_yaw_1c6) == 0x1C6, "JfgB03PlayerControl.target_yaw_1c6 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, target_pitch_1c8) == 0x1C8, "JfgB03PlayerControl.target_pitch_1c8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_yaw_1ca) == 0x1CA, "JfgB03PlayerControl.aim_yaw_1ca offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_pitch_1cc) == 0x1CC, "JfgB03PlayerControl.aim_pitch_1cc offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_yaw_delta_1d8) == 0x1D8, "JfgB03PlayerControl.aim_yaw_delta_1d8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_pitch_delta_1da) == 0x1DA, "JfgB03PlayerControl.aim_pitch_delta_1da offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_timer_1f4) == 0x1F4, "JfgB03PlayerControl.aim_timer_1f4 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_timer_1f8) == 0x1F8, "JfgB03PlayerControl.aim_timer_1f8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, cam_target_obj) == 0x50C, "JfgB03PlayerControl.cam_target_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, weapon_fire_delay) == 0x538, "JfgB03PlayerControl.weapon_fire_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, sound_id_53a) == 0x53A, "JfgB03PlayerControl.sound_id_53a offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, burst_delay_53d) == 0x53D, "JfgB03PlayerControl.burst_delay_53d offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, charge_53e) == 0x53E, "JfgB03PlayerControl.charge_53e offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, flags_540) == 0x540, "JfgB03PlayerControl.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, aim_flash_541) == 0x541, "JfgB03PlayerControl.aim_flash_541 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, fire_heat_542) == 0x542, "JfgB03PlayerControl.fire_heat_542 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, flags_543) == 0x543, "JfgB03PlayerControl.flags_543 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, light_558) == 0x558, "JfgB03PlayerControl.light_558 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, companion_obj) == 0x560, "JfgB03PlayerControl.companion_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, overlay_weapon_state_564) == 0x564, "JfgB03PlayerControl.overlay_weapon_state_564 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, weapon_mode_568) == 0x568, "JfgB03PlayerControl.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, selected_weapon_585) == 0x585, "JfgB03PlayerControl.selected_weapon_585 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, held_obj_5cc) == 0x5CC, "JfgB03PlayerControl.held_obj_5cc offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, lock_sound_handle_5d0) == 0x5D0, "JfgB03PlayerControl.lock_sound_handle_5d0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB03PlayerControl, mg_tail_sound_handle_5d4) == 0x5D4, "JfgB03PlayerControl.mg_tail_sound_handle_5d4 offset mismatch");
#endif

/* Typed ABI adapters bridging game_api.h placeholder signatures without casts in .c files. */
static inline OpaquePtr jfgB03S32ToOpaque(s32 addr_val) {
    return (OpaquePtr)(uintptr_t)(u32)addr_val;
}

static inline JfgB03ActorObj **jfgB03GetPlayerList(s32 *out_count) {
    return (JfgB03ActorObj **)(intptr_t)objGetPlayerlist(out_count);
}

static inline const JfgB03WeaponLightColor *jfgB03GetWeaponLightColors(void) {
    return (const JfgB03WeaponLightColor *)(const void *)&gEngineDataVar_160;
}

static inline const s16 *jfgB03GetWeaponFallbackTable(void) {
    return (const s16 *)(const void *)&gEngineDataVar_161;
}

static inline const JfgB03WeaponShotDef *jfgB03GetWeaponTable(void) {
    return (const JfgB03WeaponShotDef *)(const void *)&weaponTable;
}

static inline const u32 *jfgB03GetControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline const u16 *jfgB03GetArithmeticSumsU16(void) {
    return (const u16 *)(const void *)&arithmeticSums;
}

/* TODO: binary passes sound handle in $a0; game_api.h types amSndStop(void). */
static inline void jfgB03StopSound(s32 handle) {
    (void)handle;
    amSndStop();
}

/* TODO: binary passes pointer in $a0; game_api.h types mmFree(void). */
static inline void jfgB03MmFree(OpaquePtr ptr) {
    (void)ptr;
    mmFree();
}

/* TODO: game_api.h truncates mainPlayerHas(player_id, char_slot, item_id) to (item_id). */
static inline s32 jfgB03PlayerHasItem(s32 player_id, s32 char_slot, s32 item_id) {
    (void)player_id;
    (void)char_slot;
    return mainPlayerHas(item_id);
}

/* TODO: game_api.h retains a 1-arg signature for level_helper_17; binary also passes control in $a1. */
static inline s32 jfgB03CheckCanFire(OpaquePtr player_obj, JfgB03PlayerControl *control) {
    (void)control;
    return level_helper_17(player_obj);
}

static inline s32 jfgB03ControlHasAmmo(JfgB03PlayerControl *control, JfgB03CharWeaponState *char_state) {
    OpaquePtr control_opaque = control;
    return level_helper_23((s16 *)control_opaque, char_state);
}

static inline s32 jfgB03FireWeaponShot(
    OpaquePtr player_obj,
    JfgB03PlayerControl *control,
    const JfgB03WeaponShotDef *weapon_def,
    f32 dt
) {
    OpaquePtr control_opaque = control;
    OpaquePtr def_opaque = (OpaquePtr)(uintptr_t)weapon_def;
    return level_helper_24(player_obj, (s16 *)control_opaque, def_opaque, dt);
}

static inline void jfgB03SndPlayXYZPos(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, flags, handle_out);
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B03_H */
