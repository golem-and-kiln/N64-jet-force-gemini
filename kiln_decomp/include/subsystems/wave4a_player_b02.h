#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B02_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and inline adapters for player/floyd_companion_6_ops.c
 * and player/floyd_companion_7.c (batch wave4a_player_b02).
 */

#define JFG_PLAYER_SAVE_VALID_LIMIT     0xF0000000U
#define JFG_PLAYER_FLAG_CLEAR_BIT       0x04000000U
#define JFG_PLAYER_FLAG_LIGHT_ON        0x02000000U
#define JFG_PLAYER_FLAG_JETPACK_ON      0x80000000U
#define JFG_PLAYER_HIT_PART_IMMUNE      0x40000000U
#define JFG_PLAYER_OVERLAY_KEY_BIT      0x20U

#define JFG_PLAYER_HP_ALIVE_MIN         0x100
#define JFG_PLAYER_RANDOM_DAMAGE        0x40
#define JFG_PLAYER_POISON_DAMAGE_STEP   0x10
#define JFG_PLAYER_INVULN_PORTAL_FRAMES 0x3C
#define JFG_PLAYER_INVULN_MIN_FRAMES    0x0A
#define JFG_PLAYER_CAM_STRIDE           0x4C

#define JFG_PLAYER_CIC_VALID            0x17D9U
#define JFG_PLAYER_MULTI_GAME_RACE      4U
#define JFG_PLAYER_PORTAL_DEFAULT_WORLD 0x11

#define JFG_PLAYER_SLOT_MASK            3
#define JFG_PLAYER_CHAR_COUNT           4
#define JFG_PLAYER_MAX_WEAPONS          16
#define JFG_PLAYER_WEAPON_JETPACK       3U
#define JFG_PLAYER_GUN_PART_FALLBACK    8U
#define JFG_PLAYER_GUN_PART_COUNT_MAX   9U

#define JFG_PLAYER_MODE_HOVER_A         3
#define JFG_PLAYER_MODE_HOVER_B         7
#define JFG_PLAYER_MODE_AIM_ALT         4U
#define JFG_PLAYER_STATE_HANG           6U
#define JFG_PLAYER_STATE_CLIMB_A        7U
#define JFG_PLAYER_STATE_CLIMB_B        8U
#define JFG_PLAYER_STATE_GRAB           0x0CU

#define JFG_PLAYER_ANGLE_90             0x4000
#define JFG_PLAYER_LEDGE_YAW_TOL        0xBB8
#define JFG_PLAYER_HANG_Y_TOL           10.0f
#define JFG_PLAYER_GRAB_PROBE_MIN       20.0f
#define JFG_PLAYER_GRAB_PROBE_MAX_Y     80.0f
#define JFG_PLAYER_GRAB_SPEED_SCALE     70.0f
#define JFG_PLAYER_GRAB_SPEED_DIV       (-5.0f)

/* Per-character save progress slot inside mainGetGame() (0x76 bytes). */
typedef struct JfgPlayerSaveChar {
    s16 health;
    u8 reserved_02[2];
    u16 level_packed_04;
    u8 reserved_06[6];
    s16 head_rot_x;
    s16 head_rot_y;
    s16 head_rot_z;
    s16 reserved_12;
    u16 weapon_ammo[JFG_PLAYER_MAX_WEAPONS];
    u8 reserved_34[0x20];
    u8 weapon_flags[JFG_PLAYER_MAX_WEAPONS];
    u16 unlocked_worlds;
    u8 reserved_66[0x0A];
    u8 current_weapon;
    u8 reserved_71[5];
} JfgPlayerSaveChar;

STATIC_ASSERT(sizeof(JfgPlayerSaveChar) == 0x76, "JfgPlayerSaveChar must be 0x76 bytes");
STATIC_ASSERT(offsetof(JfgPlayerSaveChar, level_packed_04) == 0x04, "JfgPlayerSaveChar.level_packed_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveChar, head_rot_x) == 0x0C, "JfgPlayerSaveChar.head_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveChar, weapon_ammo) == 0x14, "JfgPlayerSaveChar.weapon_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveChar, weapon_flags) == 0x54, "JfgPlayerSaveChar.weapon_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveChar, unlocked_worlds) == 0x64, "JfgPlayerSaveChar.unlocked_worlds offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveChar, current_weapon) == 0x70, "JfgPlayerSaveChar.current_weapon offset mismatch");

/* Active game save state returned by mainGetGame(). */
typedef struct JfgPlayerSaveGame {
    u8 current_char_idx;
    u8 reserved_01[0x15B];
    JfgPlayerSaveChar chars[JFG_PLAYER_CHAR_COUNT];
    u8 reserved_334[0x1E0];
    u32 timer_514;
    u32 timer_518;
} JfgPlayerSaveGame;

STATIC_ASSERT(offsetof(JfgPlayerSaveGame, chars) == 0x15C, "JfgPlayerSaveGame.chars offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveGame, timer_514) == 0x514, "JfgPlayerSaveGame.timer_514 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerSaveGame, timer_518) == 0x518, "JfgPlayerSaveGame.timer_518 offset mismatch");

/* Level portal trigger parameters pointed to by portal_obj->portal_data (+0x3C). */
typedef struct JfgPlayerPortalData {
    u8 reserved_00[0x0A];
    u8 level_lo;
    u8 level_hi;
    s8 entry_id;
    u8 reserved_0D[0x07];
    s8 world_flag;
    u8 reserved_15;
    s8 anim_group;
    u8 reserved_17[3];
    s8 param_1A;
} JfgPlayerPortalData;

STATIC_ASSERT(offsetof(JfgPlayerPortalData, level_lo) == 0x0A, "JfgPlayerPortalData.level_lo offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPortalData, level_hi) == 0x0B, "JfgPlayerPortalData.level_hi offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPortalData, entry_id) == 0x0C, "JfgPlayerPortalData.entry_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPortalData, world_flag) == 0x14, "JfgPlayerPortalData.world_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPortalData, anim_group) == 0x16, "JfgPlayerPortalData.anim_group offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPortalData, param_1A) == 0x1A, "JfgPlayerPortalData.param_1A offset mismatch");

/* Portal object referenced by control->portal_obj_F4. */
typedef struct JfgPlayerPortalObj {
    u8 reserved_00[0x3C];
    JfgPlayerPortalData *portal_data;
} JfgPlayerPortalObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerPortalObj, portal_data) == 0x3C, "JfgPlayerPortalObj.portal_data offset mismatch");
#endif

/* Sub-hitbox part entry (52 bytes) in hitbox->parts (+0x40). */
typedef struct JfgPlayerHitPart {
    u8 reserved_00[0x30];
    u32 flags;
} JfgPlayerHitPart;

STATIC_ASSERT(sizeof(JfgPlayerHitPart) == 0x34, "JfgPlayerHitPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgPlayerHitPart, flags) == 0x30, "JfgPlayerHitPart.flags offset mismatch");

/* Player hitbox block pointed to by obj->hitbox (+0x4C). */
typedef struct JfgPlayerHitbox {
    u8 reserved_00[6];
    s16 hp;
    u8 reserved_08[0x2A];
    s16 part_count;
    u8 reserved_34[0x0C];
    JfgPlayerHitPart *parts;
} JfgPlayerHitbox;

STATIC_ASSERT(offsetof(JfgPlayerHitbox, hp) == 0x06, "JfgPlayerHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerHitbox, part_count) == 0x32, "JfgPlayerHitbox.part_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerHitbox, parts) == 0x40, "JfgPlayerHitbox.parts offset mismatch");
#endif

/* Gun model type info pointed to by gun_obj->type_info (+0x40). */
typedef struct JfgPlayerGunTypeInfo {
    u8 reserved_00[0x1F];
    s8 part_count;
} JfgPlayerGunTypeInfo;

STATIC_ASSERT(offsetof(JfgPlayerGunTypeInfo, part_count) == 0x1F, "JfgPlayerGunTypeInfo.part_count offset mismatch");

/* Gun model part animation slot pointed to by gun_obj->part_anims[idx]. */
typedef struct JfgPlayerGunPartAnim {
    u8 reserved_00[0x0A];
    s8 anim_step;
} JfgPlayerGunPartAnim;

STATIC_ASSERT(offsetof(JfgPlayerGunPartAnim, anim_step) == 0x0A, "JfgPlayerGunPartAnim.anim_step offset mismatch");

/* Player weapon/gun object pointed to by obj->gun_link->gun_obj. */
typedef struct JfgPlayerGunObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_06[6];
    Vec3f pos;
    u8 reserved_18[0x28];
    JfgPlayerGunTypeInfo *type_info;
    u8 reserved_44[0x28];
    JfgPlayerGunPartAnim **part_anims;
} JfgPlayerGunObj;

STATIC_ASSERT(offsetof(JfgPlayerGunObj, pos) == 0x0C, "JfgPlayerGunObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerGunObj, type_info) == 0x40, "JfgPlayerGunObj.type_info offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerGunObj, part_anims) == 0x6C, "JfgPlayerGunObj.part_anims offset mismatch");
#endif

/* Link block pointed to by obj->gun_link (+0x60). */
typedef struct JfgPlayerGunLink {
    u32 reserved_00;
    JfgPlayerGunObj *gun_obj;
} JfgPlayerGunLink;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerGunLink, gun_obj) == 0x04, "JfgPlayerGunLink.gun_obj offset mismatch");
#endif

/* Overlay weapon state block pointed to by control->overlay_weapon_state_564. */
typedef struct JfgPlayerOverlayWeaponState {
    u8 reserved_00[0x622];
    u8 flags_622;
} JfgPlayerOverlayWeaponState;

STATIC_ASSERT(offsetof(JfgPlayerOverlayWeaponState, flags_622) == 0x622, "JfgPlayerOverlayWeaponState.flags_622 offset mismatch");

/* Jetpack exhaust/reticle FX object pointed to by control->jetpack_fx_554. */
typedef struct JfgPlayerJetpackFx {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x23];
    s8 alpha_3B;
} JfgPlayerJetpackFx;

STATIC_ASSERT(offsetof(JfgPlayerJetpackFx, pos) == 0x0C, "JfgPlayerJetpackFx.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerJetpackFx, alpha_3B) == 0x3B, "JfgPlayerJetpackFx.alpha_3B offset mismatch");

/* Dynamic light object pointed to by control->light_558. */
typedef struct JfgPlayerLightObj {
    u8 reserved_00[0x18];
    Vec3f pos;
} JfgPlayerLightObj;

STATIC_ASSERT(offsetof(JfgPlayerLightObj, pos) == 0x18, "JfgPlayerLightObj.pos offset mismatch");

/* Double-buffered platform transform matrices pointed to by platform->mtx_state (+0x5C). */
typedef struct JfgPlayerPlatformMtxState {
    Mtx44 inv_matrices[2];
    Mtx44 matrices[2];
    u8 reserved_100[0x28];
    s16 prev_rot_x;
    u8 reserved_12A;
    u8 active_mtx_idx;
    s16 active_flag;
} JfgPlayerPlatformMtxState;

STATIC_ASSERT(offsetof(JfgPlayerPlatformMtxState, inv_matrices) == 0x00, "JfgPlayerPlatformMtxState.inv_matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPlatformMtxState, matrices) == 0x80, "JfgPlayerPlatformMtxState.matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPlatformMtxState, prev_rot_x) == 0x128, "JfgPlayerPlatformMtxState.prev_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPlatformMtxState, active_mtx_idx) == 0x12B, "JfgPlayerPlatformMtxState.active_mtx_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerPlatformMtxState, active_flag) == 0x12C, "JfgPlayerPlatformMtxState.active_flag offset mismatch");

/* Moving platform object referenced by control->platform_obj_510 and hang_platform_16C. */
typedef struct JfgPlayerPlatformObj {
    s16 rot_x;
    u8 reserved_02[0x5A];
    JfgPlayerPlatformMtxState *mtx_state;
} JfgPlayerPlatformObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerPlatformObj, mtx_state) == 0x5C, "JfgPlayerPlatformObj.mtx_state offset mismatch");
#endif

/* Ledge crossing segment embedded at control->ledge_14C (+0x14C). */
typedef struct JfgPlayerLedgeSegment {
    Vec3f p0;
    Vec3f p1;
    f32 t;
    Vec3f *normal_ptr;
} JfgPlayerLedgeSegment;

STATIC_ASSERT(offsetof(JfgPlayerLedgeSegment, p0) == 0x00, "JfgPlayerLedgeSegment.p0 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLedgeSegment, p1) == 0x0C, "JfgPlayerLedgeSegment.p1 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLedgeSegment, t) == 0x18, "JfgPlayerLedgeSegment.t offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerLedgeSegment, normal_ptr) == 0x1C, "JfgPlayerLedgeSegment.normal_ptr offset mismatch");
#endif

/* Adjacent ledge endpoints written by hitGetAdjacentLedge / trackGetAdjacentLedge. */
typedef struct JfgPlayerAdjacentLedge {
    Vec3f p0;
    Vec3f p1;
} JfgPlayerAdjacentLedge;

STATIC_ASSERT(sizeof(JfgPlayerAdjacentLedge) == 0x18, "JfgPlayerAdjacentLedge must be 24 bytes");

/* Ledge hang/grab threshold parameters passed to controlHangOK and controlGrabOK. */
typedef struct JfgPlayerLedgeParams {
    f32 max_vel_x;
    f32 max_vel_z;
    f32 offset_08;
    f32 min_edge_dist_0C;
    f32 height_offset_10;
    s32 step_count_14;
    s32 hang_frames_18;
} JfgPlayerLedgeParams;

STATIC_ASSERT(offsetof(JfgPlayerLedgeParams, offset_08) == 0x08, "JfgPlayerLedgeParams.offset_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLedgeParams, min_edge_dist_0C) == 0x0C, "JfgPlayerLedgeParams.min_edge_dist_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLedgeParams, height_offset_10) == 0x10, "JfgPlayerLedgeParams.height_offset_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLedgeParams, step_count_14) == 0x14, "JfgPlayerLedgeParams.step_count_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLedgeParams, hang_frames_18) == 0x18, "JfgPlayerLedgeParams.hang_frames_18 offset mismatch");

typedef struct Wave4aPlayerJfgPlayerCtrlState JfgPlayerCtrlState;

/* Player actor object instance passed as arg0 to controlPlayer/controlPlatform/etc. */
typedef struct JfgPlayerActorObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 flags_18[4];
    f32 vel_x;
    f32 vel_y;
    u8 reserved_24[0x0A];
    s16 block_id;
    u8 reserved_30[0x1C];
    JfgPlayerHitbox *hitbox;
    u8 reserved_50[0x10];
    JfgPlayerGunLink *gun_link;
    u32 reserved_64;
    JfgPlayerCtrlState *control;
} JfgPlayerActorObj;

STATIC_ASSERT(offsetof(JfgPlayerActorObj, pos) == 0x0C, "JfgPlayerActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerActorObj, vel_y) == 0x20, "JfgPlayerActorObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerActorObj, block_id) == 0x2E, "JfgPlayerActorObj.block_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerActorObj, hitbox) == 0x4C, "JfgPlayerActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerActorObj, gun_link) == 0x60, "JfgPlayerActorObj.gun_link offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerActorObj, control) == 0x68, "JfgPlayerActorObj.control offset mismatch");
#endif

/* Player controller runtime state block stored at obj->control (+0x68). */
struct Wave4aPlayerJfgPlayerCtrlState {
    s8 player_id;
    s8 char_slot;
    u8 mode_02;
    u8 prev_mode_03;
    f32 move_speed_04;
    u8 reserved_08[8];
    f32 side_speed_10;
    u8 reserved_14[0x28];
    Vec3f platform_ref_pos;
    f32 cam_blend_target_48;
    f32 cam_blend_cur_4C;
    u8 reserved_50[0x1C];
    f32 vel_x_6C;
    f32 vel_z_70;
    u8 reserved_74[0x7C];
    s32 jetpack_snd_F0;
    JfgPlayerPortalObj *portal_obj_F4;
    u8 reserved_F8[4];
    s32 aim_override_FC;
    u8 reserved_100[0x0D];
    u8 sidekick_mode_10D;
    s16 event_cooldown_10E;
    u8 reserved_110[0x0C];
    s16 aim_yaw_11C;
    s16 angle_11E;
    s16 attitude_pitch_120;
    u8 reserved_122[0x1A];
    s16 yaw_13C;
    u8 apply_platform_yaw_13E;
    u8 reserved_13F[0x0A];
    s8 damp_vel_149;
    u8 reserved_14A[2];
    JfgPlayerLedgeSegment ledge_14C;
    JfgPlayerPlatformObj *hang_platform_16C;
    f32 hang_offset_170;
    f32 hang_slide_vel_174;
    f32 hang_y_178;
    s16 aim_yaw_step_17C;
    s16 ledge_pitch_17E;
    s16 ledge_roll_180;
    s16 ledge_yaw_182;
    s8 can_hang_184;
    u8 reserved_185[0x11];
    s8 aim_state_196;
    u8 reserved_197[0x33];
    s16 aim_yaw_1CA;
    s16 aim_pitch_1CC;
    u8 reserved_1CE[0x26];
    s8 target_lock_flag;
    u8 reserved_1F5[4];
    u8 fade_block_1F9;
    u8 fade_block_1FA;
    u8 reserved_1FB;
    s16 state_1FC;
    s16 water_timer_1FE;
    s32 surface_state_200;
    s32 surface_val_204;
    u8 reserved_208[0x14C];
    f32 hover_vel_x_354;
    f32 hover_vel_y_358;
    f32 hover_vel_z_35C;
    u8 reserved_360[0x1B0];
    JfgPlayerPlatformObj *platform_obj_510;
    u8 reserved_514[0x10];
    Vec3f prev_platform_pos_524;
    u8 reserved_530[6];
    s16 rumble_strength;
    u8 reserved_538[6];
    s16 charge_53E;
    u32 flags_540;
    Vec3f turret_cam_pos;
    OpaquePtr jetpack_obj_550;
    JfgPlayerJetpackFx *jetpack_fx_554;
    JfgPlayerLightObj *light_558;
    JfgPlayerActorObj *shadow_obj_55C;
    JfgPlayerActorObj *companion_obj_560;
    JfgPlayerOverlayWeaponState *overlay_weapon_state_564;
    u8 weapon_mode_568;
    u8 reserved_569[6];
    s8 poison_ticks_56F;
    OpaquePtr attacker_obj_570;
    u8 reserved_574[2];
    s8 turn_anim_state;
    u8 reserved_577;
    s8 hang_frames_578;
    s8 hang_steps_579;
    u8 reserved_57A[0x0C];
    s16 head_rot_586;
    s16 head_rot_588;
    s16 head_rot_58A;
    u8 reserved_58C[0x3C];
    s16 invuln_timer_5C8;
    u8 reserved_5CA[2];
    JfgPlayerActorObj *held_obj_5CC;
};

STATIC_ASSERT(offsetof(JfgPlayerCtrlState, move_speed_04) == 0x04, "JfgPlayerCtrlState.move_speed_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, side_speed_10) == 0x10, "JfgPlayerCtrlState.side_speed_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, platform_ref_pos) == 0x3C, "JfgPlayerCtrlState.platform_ref_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, cam_blend_target_48) == 0x48, "JfgPlayerCtrlState.cam_blend_target_48 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, cam_blend_cur_4C) == 0x4C, "JfgPlayerCtrlState.cam_blend_cur_4C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, vel_x_6C) == 0x6C, "JfgPlayerCtrlState.vel_x_6C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, vel_z_70) == 0x70, "JfgPlayerCtrlState.vel_z_70 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, jetpack_snd_F0) == 0xF0, "JfgPlayerCtrlState.jetpack_snd_F0 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, portal_obj_F4) == 0xF4, "JfgPlayerCtrlState.portal_obj_F4 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_override_FC) == 0xFC, "JfgPlayerCtrlState.aim_override_FC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, sidekick_mode_10D) == 0x10D, "JfgPlayerCtrlState.sidekick_mode_10D offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, event_cooldown_10E) == 0x10E, "JfgPlayerCtrlState.event_cooldown_10E offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_yaw_11C) == 0x11C, "JfgPlayerCtrlState.aim_yaw_11C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, attitude_pitch_120) == 0x120, "JfgPlayerCtrlState.attitude_pitch_120 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, yaw_13C) == 0x13C, "JfgPlayerCtrlState.yaw_13C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, apply_platform_yaw_13E) == 0x13E, "JfgPlayerCtrlState.apply_platform_yaw_13E offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, damp_vel_149) == 0x149, "JfgPlayerCtrlState.damp_vel_149 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, ledge_14C) == 0x14C, "JfgPlayerCtrlState.ledge_14C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hang_platform_16C) == 0x16C, "JfgPlayerCtrlState.hang_platform_16C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hang_offset_170) == 0x170, "JfgPlayerCtrlState.hang_offset_170 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hang_slide_vel_174) == 0x174, "JfgPlayerCtrlState.hang_slide_vel_174 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hang_y_178) == 0x178, "JfgPlayerCtrlState.hang_y_178 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_yaw_step_17C) == 0x17C, "JfgPlayerCtrlState.aim_yaw_step_17C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, ledge_pitch_17E) == 0x17E, "JfgPlayerCtrlState.ledge_pitch_17E offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, ledge_roll_180) == 0x180, "JfgPlayerCtrlState.ledge_roll_180 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, ledge_yaw_182) == 0x182, "JfgPlayerCtrlState.ledge_yaw_182 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, can_hang_184) == 0x184, "JfgPlayerCtrlState.can_hang_184 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_state_196) == 0x196, "JfgPlayerCtrlState.aim_state_196 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_yaw_1CA) == 0x1CA, "JfgPlayerCtrlState.aim_yaw_1CA offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, aim_pitch_1CC) == 0x1CC, "JfgPlayerCtrlState.aim_pitch_1CC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, target_lock_flag) == 0x1F4, "JfgPlayerCtrlState.target_lock_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, fade_block_1F9) == 0x1F9, "JfgPlayerCtrlState.fade_block_1F9 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, fade_block_1FA) == 0x1FA, "JfgPlayerCtrlState.fade_block_1FA offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, state_1FC) == 0x1FC, "JfgPlayerCtrlState.state_1FC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, water_timer_1FE) == 0x1FE, "JfgPlayerCtrlState.water_timer_1FE offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hover_vel_x_354) == 0x354, "JfgPlayerCtrlState.hover_vel_x_354 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hover_vel_y_358) == 0x358, "JfgPlayerCtrlState.hover_vel_y_358 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hover_vel_z_35C) == 0x35C, "JfgPlayerCtrlState.hover_vel_z_35C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, platform_obj_510) == 0x510, "JfgPlayerCtrlState.platform_obj_510 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, prev_platform_pos_524) == 0x524, "JfgPlayerCtrlState.prev_platform_pos_524 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, rumble_strength) == 0x536, "JfgPlayerCtrlState.rumble_strength offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, charge_53E) == 0x53E, "JfgPlayerCtrlState.charge_53E offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, flags_540) == 0x540, "JfgPlayerCtrlState.flags_540 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, turret_cam_pos) == 0x544, "JfgPlayerCtrlState.turret_cam_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, jetpack_obj_550) == 0x550, "JfgPlayerCtrlState.jetpack_obj_550 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, jetpack_fx_554) == 0x554, "JfgPlayerCtrlState.jetpack_fx_554 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, light_558) == 0x558, "JfgPlayerCtrlState.light_558 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, shadow_obj_55C) == 0x55C, "JfgPlayerCtrlState.shadow_obj_55C offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, companion_obj_560) == 0x560, "JfgPlayerCtrlState.companion_obj_560 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, overlay_weapon_state_564) == 0x564, "JfgPlayerCtrlState.overlay_weapon_state_564 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, weapon_mode_568) == 0x568, "JfgPlayerCtrlState.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, poison_ticks_56F) == 0x56F, "JfgPlayerCtrlState.poison_ticks_56F offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, attacker_obj_570) == 0x570, "JfgPlayerCtrlState.attacker_obj_570 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, turn_anim_state) == 0x576, "JfgPlayerCtrlState.turn_anim_state offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hang_frames_578) == 0x578, "JfgPlayerCtrlState.hang_frames_578 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, hang_steps_579) == 0x579, "JfgPlayerCtrlState.hang_steps_579 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, head_rot_586) == 0x586, "JfgPlayerCtrlState.head_rot_586 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, head_rot_588) == 0x588, "JfgPlayerCtrlState.head_rot_588 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, head_rot_58A) == 0x58A, "JfgPlayerCtrlState.head_rot_58A offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, invuln_timer_5C8) == 0x5C8, "JfgPlayerCtrlState.invuln_timer_5C8 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCtrlState, held_obj_5CC) == 0x5CC, "JfgPlayerCtrlState.held_obj_5CC offset mismatch");
#endif

static inline s32 jfgPlayerAsS32(OpaquePtr val) {
    return (s32)(intptr_t)val;
}

static inline s32 *jfgPlayerAsS32Handle(s32 val) {
    return (s32 *)(intptr_t)val;
}

static inline s32 *jfgPlayerF32AsHandle(f32 val) {
    u32 bits = 0U;
    memcpy(&bits, &val, sizeof(bits));
    return (s32 *)(uintptr_t)bits;
}

static inline s32 jfgPlayerObjToHandle(const void *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline u32 jfgPlayerAddrFromPtr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline const u32 *jfgPlayerKeysPtrFromAddr(u32 addr) {
    return (const u32 *)(uintptr_t)addr;
}

static inline JfgPlayerPlatformObj *jfgPlayerPlatformFromAddr(s32 addr) {
    return (JfgPlayerPlatformObj *)(intptr_t)addr;
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B02_H */
