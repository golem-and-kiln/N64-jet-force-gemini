#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B01_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B01_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

#define JFG_PLAYER_MAX_RIG_PARTS        8
#define JFG_JET_FLAME_COUNT             4
#define JFG_RESTART_INPUT_MASK          0xF00FU
#define JFG_PLAYER_RESPAWN_OBJ_TYPE     6
#define JFG_RESPAWN_CHECK_RADIUS        32.0f
#define JFG_PLAYER_MODE_MASK            3
#define JFG_PLAYER_MODE_FADE_BLOCKED    3
#define JFG_FADE_ALPHA_DEFAULT_MAX      0x28
#define JFG_FADE_ALPHA_WEAPON7_MAX      0x40
#define JFG_FADE_WEAPON_TYPE_EXTENDED   7
#define JFG_WALKBACK_IDLE_FRAMES_MAX    0x1E
#define JFG_HALF_TURN_MIN_NEG_VEL_Y     (-2.5f)
#define JFG_BREATH_SPEED_MAX            4.0f
#define JFG_BREATH_INV_SPEED_MAX        0.25f
#define JFG_BREATH_BASE_PERIOD          180.0f
#define JFG_BREATH_PERIOD_SCALE         (-130.0f)
#define JFG_GROUND_SOLID_ALL_MASK       0x11110000U
#define JFG_GROUND_WALL_SLIDE_MASK      0xFFFF0000U
#define JFG_GROUND_CEILING_SURF_MASK    0xCE000000U
#define JFG_GROUND_SLOPE_SURF_BIT       0x8000U
#define JFG_LEVEL_SLIDE_SLOW_ID         0x81
#define JFG_JET_SIN_OFFSET              0x18000

typedef enum JfgJetFlameState {
    JFG_JET_STATE_OFF      = 0,
    JFG_JET_STATE_IGNITE   = 1,
    JFG_JET_STATE_BURN     = 2,
    JFG_JET_STATE_COOLDOWN = 3
} JfgJetFlameState;

typedef enum JfgPlayerMoveState {
    JFG_MOVE_STATE_IDLE     = 0,
    JFG_MOVE_STATE_WALK     = 2,
    JFG_MOVE_STATE_AIM      = 4,
    JFG_MOVE_STATE_SWIM     = 5,
    JFG_MOVE_STATE_CLIMB    = 6,
    JFG_MOVE_STATE_HANG     = 7,
    JFG_MOVE_STATE_SLIDE    = 8,
    JFG_MOVE_STATE_FLY      = 0xA,
    JFG_MOVE_STATE_JETPACK  = 0xB
} JfgPlayerMoveState;

typedef struct JfgPlayerActiveSlot {
    s8 active;
    u8 reserved_01[0x9F];
} JfgPlayerActiveSlot;

STATIC_ASSERT(sizeof(JfgPlayerActiveSlot) == 0xA0, "JfgPlayerActiveSlot must be 160 bytes");

typedef struct JfgPlayerInputInfo {
    s8 player_index;
    s8 character_id;
} JfgPlayerInputInfo;

STATIC_ASSERT(sizeof(JfgPlayerInputInfo) == 2, "JfgPlayerInputInfo must be 2 bytes");

typedef struct Wave4aPlayerJfgGameCharStats {
    s16 state_00;
    u8 reserved_02[0x12];
    u16 health;
    u8 reserved_16[0x1E];
    u16 max_health;
} Wave4aPlayerJfgGameCharStats;

STATIC_ASSERT(offsetof(Wave4aPlayerJfgGameCharStats, health) == 0x14, "JfgGameCharStats.health offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgGameCharStats, max_health) == 0x34, "JfgGameCharStats.max_health offset mismatch");

typedef struct JfgPlayerObjDef {
    u8 reserved_00[0x06];
    s16 damage_timer;
} JfgPlayerObjDef;

STATIC_ASSERT(offsetof(JfgPlayerObjDef, damage_timer) == 0x06, "JfgPlayerObjDef.damage_timer offset mismatch");

typedef struct JfgJetLight {
    u8 reserved_00[0x3B];
    u8 intensity;
} JfgJetLight;

STATIC_ASSERT(offsetof(JfgJetLight, intensity) == 0x3B, "JfgJetLight.intensity offset mismatch");

typedef struct JfgJetCone {
    u8 reserved_00[0x20];
    s16 base_length;
} JfgJetCone;

STATIC_ASSERT(offsetof(JfgJetCone, base_length) == 0x20, "JfgJetCone.base_length offset mismatch");

typedef struct JfgPlayerObject {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x08];
    f32 vel_y;
    u8 reserved_24[0x24];
    s16 obj_type;
    s16 model_id;
    JfgPlayerObjDef *def;
    u8 reserved_50[0x28];
    JfgJetLight **light_slot;
    u8 reserved_7C[0x08];
    s32 runtime_flags;
} JfgPlayerObject;

STATIC_ASSERT(offsetof(JfgPlayerObject, pos) == 0x0C, "JfgPlayerObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObject, vel_y) == 0x20, "JfgPlayerObject.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObject, obj_type) == 0x48, "JfgPlayerObject.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerObject, def) == 0x4C, "JfgPlayerObject.def offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObject, light_slot) == 0x78, "JfgPlayerObject.light_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObject, runtime_flags) == 0x84, "JfgPlayerObject.runtime_flags offset mismatch");
#endif

typedef struct JfgFadeWeapon {
    u8 reserved_00[0x70];
    u8 weapon_type;
} JfgFadeWeapon;

STATIC_ASSERT(offsetof(JfgFadeWeapon, weapon_type) == 0x70, "JfgFadeWeapon.weapon_type offset mismatch");

typedef struct Wave4aPlayerJfgHitObjState {
    u8 reserved_00[0x12C];
    s16 crush_flag;
} Wave4aPlayerJfgHitObjState;

STATIC_ASSERT(offsetof(Wave4aPlayerJfgHitObjState, crush_flag) == 0x12C, "JfgHitObjState.crush_flag offset mismatch");

typedef struct JfgGroundHitObj {
    u8 reserved_00[0x5C];
    Wave4aPlayerJfgHitObjState *state;
} JfgGroundHitObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGroundHitObj, state) == 0x5C, "JfgGroundHitObj.state offset mismatch");
#endif

typedef struct JfgGroundHitInfo {
    JfgGroundHitObj *hit_obj;
    Vec3f normal;
    u8 reserved_10[0x10];
    u32 surface_flags;
    u8 surface_type;
    u8 hit_flags;
    u8 ceiling_flag;
    s8 hit_sub_type;
} JfgGroundHitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgGroundHitInfo) == 0x28, "JfgGroundHitInfo must be 40 bytes");
STATIC_ASSERT(offsetof(JfgGroundHitInfo, normal) == 0x04, "JfgGroundHitInfo.normal offset mismatch");
STATIC_ASSERT(offsetof(JfgGroundHitInfo, surface_flags) == 0x20, "JfgGroundHitInfo.surface_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgGroundHitInfo, surface_type) == 0x24, "JfgGroundHitInfo.surface_type offset mismatch");
STATIC_ASSERT(offsetof(JfgGroundHitInfo, hit_flags) == 0x25, "JfgGroundHitInfo.hit_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgGroundHitInfo, ceiling_flag) == 0x26, "JfgGroundHitInfo.ceiling_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgGroundHitInfo, hit_sub_type) == 0x27, "JfgGroundHitInfo.hit_sub_type offset mismatch");
#endif

typedef struct JfgRigPart {
    Vec3f target_offset;
    f32 radius;
    u8 poly_flags;
    u8 reserved_11[3];
} JfgRigPart;

STATIC_ASSERT(offsetof(JfgRigPart, radius) == 0x0C, "JfgRigPart.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgRigPart, poly_flags) == 0x10, "JfgRigPart.poly_flags offset mismatch");

typedef struct JfgControlRig {
    JfgRigPart **parts;
    u8 active_mask;
    u8 reserved_05[3];
    s32 transition_frames;
    u8 reserved_0C[8];
} JfgControlRig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgControlRig) == 0x14, "JfgControlRig must be 20 bytes");
STATIC_ASSERT(offsetof(JfgControlRig, active_mask) == 0x04, "JfgControlRig.active_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgControlRig, transition_frames) == 0x08, "JfgControlRig.transition_frames offset mismatch");
#endif

typedef struct Wave4aPlayerJfgPlayerControl {
    s8 char_id;
    s8 mode;
    u8 reserved_002[0x02];
    f32 forward_vel;
    u8 reserved_008[0x08];
    f32 side_vel;
    u8 reserved_014[0x58];
    f32 slide_vel_x;
    f32 slide_vel_z;
    u8 reserved_074[0xA8];
    s16 facing_yaw;
    u8 reserved_11E[0x10];
    s8 breath_timer;
    s8 breath_pulse;
    f32 breath_phase;
    f32 breath_intensity;
    u8 reserved_138[0x04];
    s16 half_turn_target_yaw;
    u8 half_turn_active;
    u8 half_turn_locked;
    u8 reserved_140[0x09];
    s8 slide_timer;
    s8 jet_active_mask;
    u8 reserved_14B[0x21];
    s32 wall_slide_lock;
    u8 reserved_170[0x14];
    s8 grounded_flag;
    u8 reserved_185[0x02];
    s8 crush_state;
    u8 reserved_188[0x0C];
    u8 zero_gravity;
    u8 reserved_195[0x03];
    u8 fade_block_198;
    u8 reserved_199[0x03];
    s8 fade_alpha;
    u8 fade_block_19D;
    u8 reserved_19E[0x56];
    s8 target_lock_flag;
    u8 reserved_1F5[0x04];
    u8 fade_block_1F9;
    u8 fade_block_1FA;
    u8 reserved_1FB[0x165];
    const JfgControlRig *rig;
    Vec3f part_base_pos[JFG_PLAYER_MAX_RIG_PARTS];
    Vec3f part_world_pos[JFG_PLAYER_MAX_RIG_PARTS];
    Vec3f part_vel[JFG_PLAYER_MAX_RIG_PARTS];
    Vec3f part_prev_pos[JFG_PLAYER_MAX_RIG_PARTS];
    u8 part_surface_types[JFG_PLAYER_MAX_RIG_PARTS];
    u32 part_surface_flags[JFG_PLAYER_MAX_RIG_PARTS];
    u8 reserved_50C[0x04];
    JfgGroundHitObj *hit_obj_510;
    OpaquePtr col_ctx_514;
    s32 col_mask_include;
    s32 col_mask_exclude;
    u32 combined_surface_flags;
    Vec3f resolved_pos;
    s8 part_count;
    u8 rig_active_mask;
    u8 floor_hit_mask;
    u8 wall_hit_mask;
    u8 ceil_hit_mask;
    s8 transition_timer;
    u8 reserved_536[0x0A];
    u16 state_flags_540;
    u8 reserved_542[0x26];
    u8 move_state;
    u8 walking_back;
    u8 reserved_56A[0x0B];
    s8 gravity_table_idx;
    s8 turn_anim_state;
    u8 reserved_577[0x21];
    OpaquePtr jet_cones[JFG_JET_FLAME_COUNT];
    s8 jet_phases[JFG_JET_FLAME_COUNT];
    u8 jet_alphas[JFG_JET_FLAME_COUNT];
    u8 reserved_5B0[0x08];
    u8 jet_states[JFG_JET_FLAME_COUNT];
} Wave4aPlayerJfgPlayerControl;

STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, forward_vel) == 0x04, "JfgPlayerControl.forward_vel offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, side_vel) == 0x10, "JfgPlayerControl.side_vel offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, slide_vel_x) == 0x6C, "JfgPlayerControl.slide_vel_x offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, facing_yaw) == 0x11C, "JfgPlayerControl.facing_yaw offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, breath_timer) == 0x12E, "JfgPlayerControl.breath_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, breath_phase) == 0x130, "JfgPlayerControl.breath_phase offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, half_turn_target_yaw) == 0x13C, "JfgPlayerControl.half_turn_target_yaw offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, slide_timer) == 0x149, "JfgPlayerControl.slide_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, wall_slide_lock) == 0x16C, "JfgPlayerControl.wall_slide_lock offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, grounded_flag) == 0x184, "JfgPlayerControl.grounded_flag offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, zero_gravity) == 0x194, "JfgPlayerControl.zero_gravity offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, fade_alpha) == 0x19C, "JfgPlayerControl.fade_alpha offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, target_lock_flag) == 0x1F4, "JfgPlayerControl.target_lock_flag offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, rig) == 0x360, "JfgPlayerControl.rig offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_base_pos) == 0x364, "JfgPlayerControl.part_base_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_world_pos) == 0x3C4, "JfgPlayerControl.part_world_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_vel) == 0x424, "JfgPlayerControl.part_vel offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_prev_pos) == 0x484, "JfgPlayerControl.part_prev_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_surface_types) == 0x4E4, "JfgPlayerControl.part_surface_types offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_surface_flags) == 0x4EC, "JfgPlayerControl.part_surface_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, hit_obj_510) == 0x510, "JfgPlayerControl.hit_obj_510 offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, part_count) == 0x530, "JfgPlayerControl.part_count offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, state_flags_540) == 0x540, "JfgPlayerControl.state_flags_540 offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, move_state) == 0x568, "JfgPlayerControl.move_state offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, gravity_table_idx) == 0x575, "JfgPlayerControl.gravity_table_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, jet_cones) == 0x598, "JfgPlayerControl.jet_cones offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, jet_phases) == 0x5A8, "JfgPlayerControl.jet_phases offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, jet_alphas) == 0x5AC, "JfgPlayerControl.jet_alphas offset mismatch");
STATIC_ASSERT(offsetof(Wave4aPlayerJfgPlayerControl, jet_states) == 0x5B8, "JfgPlayerControl.jet_states offset mismatch");
#endif

static inline s32 jfgPtrToS32Word(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline const f32 *jfgFloatTableFromWord(s32 table_addr) {
    return (const f32 *)(intptr_t)table_addr;
}

static inline const JfgControlRig *jfgControlRigTableFromWord(s32 table_addr) {
    return (const JfgControlRig *)(intptr_t)table_addr;
}

static inline const u32 *jfgGetControlModeKeys(void) {
    return (const u32 *)(intptr_t)controlModeKeys;
}

static inline s32 jfgF32ToBits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 jfgU32BitsToF32(u32 bits) {
    f32 val = 0.0f;

    memcpy(&val, &bits, sizeof(val));
    return val;
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B01_H */
