#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B07_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B07_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"

/*
 * Typed structures and constants for level/level_loader_ext.c
 * (batch wave3a_cam_lvl_b07: sidekickControl).
 */

#define JFG_SIDEKICK_COOP_TOGGLE_BTN    0x1000
#define JFG_SIDEKICK_FLAG_ACTIVE_FLIGHT 0x0400
#define JFG_SIDEKICK_COOP_FLAG_BIT      0x80U
#define JFG_SIDEKICK_MODE_ACTIVE_BIT    0x01U
#define JFG_SIDEKICK_MODE_BOOST         2
#define JFG_SIDEKICK_MODE_EXPIRED       3

#define JFG_SIDEKICK_KEY_ACCEL          0x8000
#define JFG_SIDEKICK_KEY_BRAKE          0x4000
#define JFG_SIDEKICK_PITCH_LIMIT        0x4000
#define JFG_SIDEKICK_POLY_FLAG_MASK     0x8E002000U

#define JFG_SIDEKICK_SND_ENGINE_A       0xF6
#define JFG_SIDEKICK_SND_ENGINE_B       0xF5
#define JFG_SIDEKICK_SND_BOUNCE         0x137
#define JFG_SIDEKICK_SND_SCRAPE         0x138
#define JFG_SIDEKICK_SND_EXPIRED        0x15F

#define JFG_SIDEKICK_MAX_SPEED          8.0f
#define JFG_SIDEKICK_MIN_SCRAPE_SPEED   2.0f
#define JFG_SIDEKICK_HOVER_AMP_X        1.5f
#define JFG_SIDEKICK_HOVER_AMP_Y        3.0f

/* Collision descriptor pointed to by JfgSidekickDefHeader->col_desc (+0x50). */
typedef struct JfgSidekickColDesc {
    u8 reserved_00[0x0C];
    f32 radius;
    u8 poly_flags;
    u8 reserved_11[3];
} JfgSidekickColDesc;

STATIC_ASSERT(offsetof(JfgSidekickColDesc, radius) == 0x0C, "JfgSidekickColDesc.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickColDesc, poly_flags) == 0x10, "JfgSidekickColDesc.poly_flags offset mismatch");

typedef struct JfgSidekickDefHeader {
    u8 reserved_00[0x50];
    JfgSidekickColDesc *col_desc;
} JfgSidekickDefHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickDefHeader, col_desc) == 0x50, "JfgSidekickDefHeader.col_desc offset mismatch");
#endif

/* Camera state slice updated on wall bounce. */
typedef struct JfgSidekickCam {
    u8 reserved_00[0x30];
    Vec3f shake_vel;
} JfgSidekickCam;

STATIC_ASSERT(offsetof(JfgSidekickCam, shake_vel) == 0x30, "JfgSidekickCam.shake_vel offset mismatch");

/* Reticle/target helper object linked from owner player's state (+0x554). */
typedef struct JfgSidekickReticleObj {
    u8 reserved_00[0x0C];
    Vec3f pos;
    u8 reserved_18[0x23];
    s8 alpha_3B;
} JfgSidekickReticleObj;

STATIC_ASSERT(offsetof(JfgSidekickReticleObj, pos) == 0x0C, "JfgSidekickReticleObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickReticleObj, alpha_3B) == 0x3B, "JfgSidekickReticleObj.alpha_3B offset mismatch");

/* Owner player's state struct slice accessed by sidekickControl. */
typedef struct JfgSidekickPlayerState {
    s8 pad_index;
    s8 state_flags_01;
    u8 reserved_02[0x10B];
    u8 sidekick_mode;
    u8 reserved_10E[0x446];
    JfgSidekickReticleObj *reticle_obj;
    u8 reserved_558[0x10];
    u8 mode_568;
} JfgSidekickPlayerState;

STATIC_ASSERT(offsetof(JfgSidekickPlayerState, pad_index) == 0x00, "JfgSidekickPlayerState.pad_index offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPlayerState, state_flags_01) == 0x01, "JfgSidekickPlayerState.state_flags_01 offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPlayerState, sidekick_mode) == 0x10D, "JfgSidekickPlayerState.sidekick_mode offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickPlayerState, reticle_obj) == 0x554, "JfgSidekickPlayerState.reticle_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPlayerState, mode_568) == 0x568, "JfgSidekickPlayerState.mode_568 offset mismatch");
#endif

/* Owner player object slice accessed by sidekickControl. */
typedef struct JfgSidekickPlayerObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_06[0x62];
    JfgSidekickPlayerState *state;
} JfgSidekickPlayerObj;

STATIC_ASSERT(offsetof(JfgSidekickPlayerObj, rot_x) == 0x00, "JfgSidekickPlayerObj.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPlayerObj, rot_y) == 0x02, "JfgSidekickPlayerObj.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickPlayerObj, rot_z) == 0x04, "JfgSidekickPlayerObj.rot_z offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickPlayerObj, state) == 0x68, "JfgSidekickPlayerObj.state offset mismatch");
#endif

/* Sidekick (Floyd) per-instance state block at obj->state (+0x68). */
typedef struct JfgSidekickState {
    Vec3f pos;
    Vec3f prev_pos;
    s16 hover_phase;
    s16 anim_phase;
    s16 energy;
    s16 energy_tick;
    s16 wall_scrape_timer;
    s16 bounce_flag;
    JfgSidekickPlayerObj *owner_player;
    Vec3f dir;
    f32 speed;
    f32 accel_fwd;
    f32 accel_back;
    f32 bounce_speed;
    f32 scrape_fx_level;
    u8 reserved_48[0x18];
    Vec3s rot;
    s16 yaw_rate;
    s16 pitch_rate;
    s16 reserved_6A;
    f32 hover_amp_x;
    f32 hover_amp_y;
    s32 sfx_engine_a;
    s32 sfx_engine_b;
    s32 sfx_bounce;
    s32 sfx_scrape;
    f32 sfx_pitch_a;
    f32 sfx_pitch_b;
    f32 sfx_scrape_vol;
    s16 blend_alpha;
    s16 reserved_92;
    u8 flags_94;
    u8 reserved_95;
    s16 anim_cmds[8];
} JfgSidekickState;

STATIC_ASSERT(offsetof(JfgSidekickState, pos) == 0x00, "JfgSidekickState.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, prev_pos) == 0x0C, "JfgSidekickState.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, hover_phase) == 0x18, "JfgSidekickState.hover_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, anim_phase) == 0x1A, "JfgSidekickState.anim_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, energy) == 0x1C, "JfgSidekickState.energy offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, energy_tick) == 0x1E, "JfgSidekickState.energy_tick offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, wall_scrape_timer) == 0x20, "JfgSidekickState.wall_scrape_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, bounce_flag) == 0x22, "JfgSidekickState.bounce_flag offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickState, owner_player) == 0x24, "JfgSidekickState.owner_player offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, dir) == 0x28, "JfgSidekickState.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, speed) == 0x34, "JfgSidekickState.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, accel_fwd) == 0x38, "JfgSidekickState.accel_fwd offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, accel_back) == 0x3C, "JfgSidekickState.accel_back offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, bounce_speed) == 0x40, "JfgSidekickState.bounce_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, scrape_fx_level) == 0x44, "JfgSidekickState.scrape_fx_level offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, rot) == 0x60, "JfgSidekickState.rot offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, yaw_rate) == 0x66, "JfgSidekickState.yaw_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, pitch_rate) == 0x68, "JfgSidekickState.pitch_rate offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, hover_amp_x) == 0x6C, "JfgSidekickState.hover_amp_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, hover_amp_y) == 0x70, "JfgSidekickState.hover_amp_y offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_engine_a) == 0x74, "JfgSidekickState.sfx_engine_a offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_engine_b) == 0x78, "JfgSidekickState.sfx_engine_b offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_bounce) == 0x7C, "JfgSidekickState.sfx_bounce offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_scrape) == 0x80, "JfgSidekickState.sfx_scrape offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_pitch_a) == 0x84, "JfgSidekickState.sfx_pitch_a offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_pitch_b) == 0x88, "JfgSidekickState.sfx_pitch_b offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, sfx_scrape_vol) == 0x8C, "JfgSidekickState.sfx_scrape_vol offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, blend_alpha) == 0x90, "JfgSidekickState.blend_alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, flags_94) == 0x94, "JfgSidekickState.flags_94 offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickState, anim_cmds) == 0x96, "JfgSidekickState.anim_cmds offset mismatch");
#endif

/* Sidekick object header slice matching Rareware JfgObject layout. */
typedef struct JfgSidekickObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[4];
    Vec3f vel;
    u8 reserved_28[6];
    s16 block_id;
    u8 reserved_30[0x10];
    JfgSidekickDefHeader *def_header;
    u8 reserved_44[0x24];
    JfgSidekickState *state;
    u8 reserved_6C[0x18];
    s32 trigger_flag;
} JfgSidekickObj;

STATIC_ASSERT(offsetof(JfgSidekickObj, flags_06) == 0x06, "JfgSidekickObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickObj, pos) == 0x0C, "JfgSidekickObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickObj, vel) == 0x1C, "JfgSidekickObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickObj, block_id) == 0x2E, "JfgSidekickObj.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickObj, def_header) == 0x40, "JfgSidekickObj.def_header offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSidekickObj, state) == 0x68, "JfgSidekickObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgSidekickObj, trigger_flag) == 0x84, "JfgSidekickObj.trigger_flag offset mismatch");
#endif

/* Track block bounding box returned by trackBlockDim. */
typedef struct JfgSidekickBlockBounds {
    s16 min_x;
    s16 min_y;
    s16 min_z;
    s16 max_x;
    s16 max_y;
    s16 max_z;
} JfgSidekickBlockBounds;

STATIC_ASSERT(sizeof(JfgSidekickBlockBounds) == 0x0C, "JfgSidekickBlockBounds must be 12 bytes");

/* Polygon intersection record populated by trackGetPlayerIntersect. */
typedef struct JfgSidekickIntersectInfo {
    s32 poly_id;
    Vec3f normal;
    u8 reserved_10[0x18];
} JfgSidekickIntersectInfo;

STATIC_ASSERT(sizeof(JfgSidekickIntersectInfo) == 0x28, "JfgSidekickIntersectInfo must be 40 bytes");
STATIC_ASSERT(offsetof(JfgSidekickIntersectInfo, normal) == 0x04, "JfgSidekickIntersectInfo.normal offset mismatch");

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B07_H */
