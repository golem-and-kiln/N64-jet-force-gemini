#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B04_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B04_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, enums, and zero-cast ABI adapters for
 * src/game/player/floyd_companion_7_ops.c and src/game/player/floyd_companion_8.c
 * (batch wave4a_player_b04).
 */

#define JFG_B04_SQUASH_IGNORE_FRAMES    0x1E
#define JFG_B04_KNOCKBACK_FRAMES        0x0A
#define JFG_B04_KNOCKBACK_SPEED_LIGHT   5.0f
#define JFG_B04_KNOCKBACK_SPEED_HEAVY   10.0f
#define JFG_B04_SQUASH_CYL_PAD_Y        20.0f
#define JFG_B04_SQUASH_DIR_SCALE        0xB6
#define JFG_B04_SQUASH_DIR_OFFSET       0x8000

#define JFG_B04_MAX_COLLISION_SPHERES   24
#define JFG_B04_MAX_POST_SPHERES        8
#define JFG_B04_CEIL_BLOCK_FLAGS        0x48U

#define JFG_B04_MAX_JOYPAD_PORTS        4
#define JFG_B04_RUMBLE_TYPE_COUNT       8
#define JFG_B04_RUMBLE_MASK_BITS        7
#define JFG_B04_RUMBLE_THRESH_LOW       0x20
#define JFG_B04_RUMBLE_THRESH_MID       0x40
#define JFG_B04_RUMBLE_THRESH_HIGH      0x80

#define JFG_B04_CHARGE_COMPANION_MAX    0x1E
#define JFG_B04_CHARGE_FLAME_MAX        0x6E
#define JFG_B04_WEAPON_COMPANION        4U
#define JFG_B04_WEAPON_FLAME            6U
#define JFG_B04_WEAPON_SNIPER           7U

#define JFG_B04_ZOOM_MIN                1.0f
#define JFG_B04_ZOOM_MAX                5.0f
#define JFG_B04_ZOOM_DECAY_BASE         0.875f
#define JFG_B04_AIM_DEADZONE_OUTER      40
#define JFG_B04_AIM_TURN_THRESH         45
#define JFG_B04_AIM_RETICLE_BOUND       0x2D8
#define JFG_B04_AIM_SPEED_TABLE_MAX     20
#define JFG_B04_AIM_TURN_STOP_EPS       1.0f

#define JFG_B04_OBJ_TYPE_PLAYER         1
#define JFG_B04_OBJ_TYPE_HELD_SPECIAL   0x59
#define JFG_B04_FLAG540_BARREL_OVERRIDE 0x04000000U
#define JFG_B04_MOOD_TABLE_MAX          13

#define JFG_B04_CHEST_ANIM_JUNO         0x30
#define JFG_B04_CHEST_ANIM_VELA         0x2B
#define JFG_B04_CHEST_ANIM_LUPUS        7

typedef enum JfgB04PlayerMoveState {
    JFG_B04_MOVE_STATE_6  = 6,
    JFG_B04_MOVE_STATE_7  = 7,
    JFG_B04_MOVE_STATE_8  = 8,
    JFG_B04_MOVE_STATE_12 = 0x0C
} JfgB04PlayerMoveState;

typedef enum JfgB04SquashTrigger {
    JFG_B04_SQUASH_TRIG_NONE  = 0,
    JFG_B04_SQUASH_TRIG_CHECK = 1,
    JFG_B04_SQUASH_TRIG_BUMP  = 2
} JfgB04SquashTrigger;

typedef enum JfgB04PlayerCharacterId {
    JFG_B04_CHAR_JUNO      = 0,
    JFG_B04_CHAR_VELA      = 1,
    JFG_B04_CHAR_LUPUS     = 2,
    JFG_B04_CHAR_FLOYD     = 3,
    JFG_B04_CHAR_JUNO_ALT  = 4,
    JFG_B04_CHAR_VELA_ALT  = 5,
    JFG_B04_CHAR_LUPUS_ALT = 6
} JfgB04PlayerCharacterId;

/* Hit sphere descriptor inside JfgB04CollisionShape->spheres[i]. */
typedef struct JfgB04HitSphere {
    u8 pad_00[0x0C];
    f32 radius;
    u8 pad_10;
    u8 rotate_flag;
} JfgB04HitSphere;

STATIC_ASSERT(offsetof(JfgB04HitSphere, radius) == 0x0C, "JfgB04HitSphere.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgB04HitSphere, rotate_flag) == 0x11, "JfgB04HitSphere.rotate_flag offset mismatch");

/* Collision shape descriptor referenced at player_ctrl->shape (+0x360). */
typedef struct JfgB04CollisionShape {
    JfgB04HitSphere **spheres;
    u8 pad_04[0x08];
    f32 height;
    f32 radius;
} JfgB04CollisionShape;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB04CollisionShape, height) == 0x0C, "JfgB04CollisionShape.height offset mismatch");
STATIC_ASSERT(offsetof(JfgB04CollisionShape, radius) == 0x10, "JfgB04CollisionShape.radius offset mismatch");
#endif

/* Object definition header referenced at actor->def_ptr (+0x5C). */
typedef struct JfgB04ObjDef {
    u8 pad_00[0x12C];
    s16 crush_flag;
} JfgB04ObjDef;

STATIC_ASSERT(offsetof(JfgB04ObjDef, crush_flag) == 0x12C, "JfgB04ObjDef.crush_flag offset mismatch");

/* Held throwable object sub-state referenced at held_obj->state_ptr (+0x68). */
typedef struct JfgB04HeldObjState {
    s32 active_state;
} JfgB04HeldObjState;

/* Actor/object instance layout shared across player, chest, and squash routines. */
typedef struct JfgB04ActorObj {
    Vec3s rot;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 pad_18[0x04];
    Vec3f vel;
    f32 anim_time;
    u8 pad_2C[0x0F];
    s8 anim_id;
    u8 pad_3C[0x0C];
    s16 obj_type;
    s16 model_id;
    u8 pad_4C[0x10];
    JfgB04ObjDef *def_ptr;
    u8 pad_60[0x08];
    OpaquePtr state_ptr;
    struct JfgB04ActorObj **subobj_list;
    u8 pad_70[0x1C];
    s32 squash_dir;
} JfgB04ActorObj;

STATIC_ASSERT(offsetof(JfgB04ActorObj, rot) == 0x00, "JfgB04ActorObj.rot offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, pos) == 0x0C, "JfgB04ActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, vel) == 0x1C, "JfgB04ActorObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, anim_time) == 0x28, "JfgB04ActorObj.anim_time offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, anim_id) == 0x3B, "JfgB04ActorObj.anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, obj_type) == 0x48, "JfgB04ActorObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB04ActorObj, def_ptr) == 0x5C, "JfgB04ActorObj.def_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, state_ptr) == 0x68, "JfgB04ActorObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, subobj_list) == 0x6C, "JfgB04ActorObj.subobj_list offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ActorObj, squash_dir) == 0x8C, "JfgB04ActorObj.squash_dir offset mismatch");
#endif

/* Player controller state block passed to control* routines. */
typedef struct JfgB04PlayerControl {
    s8 player_id;
    s8 char_slot;
    u8 pad_02[0x4A];
    f32 squash_amount;
    u8 pad_50[0x1C];
    f32 knockback_vel_x;
    f32 knockback_vel_z;
    u8 pad_74[0xA8];
    s16 facing_yaw;
    u8 pad_11E[0x2B];
    s8 knockback_timer;
    u8 pad_14A[0x22];
    s32 ground_contact_16c;
    u8 pad_170[0x16];
    s8 squash_ignore_timer;
    u8 squash_trigger;
    u8 squash_active;
    u8 pad_189[0x05];
    u8 zoom_disabled;
    u8 pad_18F[0x15];
    s32 aim_target_id;
    u8 pad_1A8[0x26];
    s16 aim_reticle_x;
    u8 pad_1D0[0x04];
    s32 look_target_id;
    u8 pad_1D8[0x08];
    s16 aim_reticle_y;
    s16 aim_pitch;
    f32 aim_turn_vx;
    f32 aim_turn_vy;
    f32 zoom_factor;
    f32 zoom_vel;
    u8 pad_1F4[0x4C];
    u8 tilt_list_240;
    u8 pad_241[0x11F];
    JfgB04CollisionShape *shape;
    Vec3f prior_spheres[JFG_B04_MAX_COLLISION_SPHERES];
    Vec3f post_spheres[JFG_B04_MAX_POST_SPHERES];
    u8 pad_4E4[0x2C];
    JfgB04ActorObj *ground_obj;
    JfgB04ActorObj *squash_ignore_obj;
    u8 pad_518[0x18];
    s8 sphere_count;
    u8 sphere_skip_mask;
    u8 pad_532[0x0E];
    u32 flags_540;
    Vec3f barrel_pos;
    u8 pad_550[0x18];
    u8 move_state;
    u8 pad_569[0x11];
    s8 standing_state;
    u8 pad_57B[0x0B];
    s16 mood_0;
    s16 mood_1;
    s16 mood_2;
    u8 pad_58C[0x40];
    JfgB04ActorObj *held_obj;
} JfgB04PlayerControl;

/* Note: verify post_spheres size: 0x484 + 0x8C = 0x510 -> adjust pad between post_spheres and ground_obj! */
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB04PlayerControl, squash_amount) == 0x4C, "squash_amount mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, knockback_vel_x) == 0x6C, "knockback_vel_x mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, knockback_vel_z) == 0x70, "knockback_vel_z mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, facing_yaw) == 0x11C, "facing_yaw mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, knockback_timer) == 0x149, "knockback_timer mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, ground_contact_16c) == 0x16C, "ground_contact_16c mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, squash_ignore_timer) == 0x186, "squash_ignore_timer mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, squash_trigger) == 0x187, "squash_trigger mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, squash_active) == 0x188, "squash_active mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, zoom_disabled) == 0x18E, "zoom_disabled mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, aim_target_id) == 0x1A4, "aim_target_id mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, aim_reticle_x) == 0x1CE, "aim_reticle_x mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, look_target_id) == 0x1D4, "look_target_id mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, aim_reticle_y) == 0x1E0, "aim_reticle_y mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, aim_pitch) == 0x1E2, "aim_pitch mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, aim_turn_vx) == 0x1E4, "aim_turn_vx mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, aim_turn_vy) == 0x1E8, "aim_turn_vy mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, zoom_factor) == 0x1EC, "zoom_factor mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, zoom_vel) == 0x1F0, "zoom_vel mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, tilt_list_240) == 0x240, "tilt_list_240 mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, shape) == 0x360, "shape mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, prior_spheres) == 0x364, "prior_spheres mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, post_spheres) == 0x484, "post_spheres mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, ground_obj) == 0x510, "ground_obj mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, squash_ignore_obj) == 0x514, "squash_ignore_obj mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, sphere_count) == 0x530, "sphere_count mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, sphere_skip_mask) == 0x531, "sphere_skip_mask mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, flags_540) == 0x540, "flags_540 mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, barrel_pos) == 0x544, "barrel_pos mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, move_state) == 0x568, "move_state mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, standing_state) == 0x57A, "standing_state mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, mood_0) == 0x586, "mood_0 mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, mood_1) == 0x588, "mood_1 mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, mood_2) == 0x58A, "mood_2 mismatch");
STATIC_ASSERT(offsetof(JfgB04PlayerControl, held_obj) == 0x5CC, "held_obj mismatch");
#endif

/* Sidekick state block slice for tilt list access. */
typedef struct JfgB04SidekickControl {
    u8 pad_00[0x96];
    u8 tilt_list_96;
} JfgB04SidekickControl;

STATIC_ASSERT(offsetof(JfgB04SidekickControl, tilt_list_96) == 0x96, "JfgB04SidekickControl.tilt_list_96 mismatch");

/* Character weapon/charge state returned by mainGetGameCharacter(). */
typedef struct JfgB04CharState {
    u8 pad_00[0x54];
    u8 charge_levels[16];
    u8 pad_64[0x0C];
    u8 active_weapon;
} JfgB04CharState;

STATIC_ASSERT(offsetof(JfgB04CharState, charge_levels) == 0x54, "JfgB04CharState.charge_levels offset mismatch");
STATIC_ASSERT(offsetof(JfgB04CharState, active_weapon) == 0x70, "JfgB04CharState.active_weapon offset mismatch");

/* 48-byte weapon table entry at weaponTable (0x800A1490). */
typedef struct JfgB04WeaponDef {
    u8 heavy_char_mask;
    u8 pad_01[0x2F];
} JfgB04WeaponDef;

STATIC_ASSERT(sizeof(JfgB04WeaponDef) == 0x30, "JfgB04WeaponDef must be 48 bytes");

/* 32-byte mood delta table entry at gEngineDataVar_109 (0x800A11C0). */
typedef struct JfgB04MoodDelta {
    s16 val_0;
    s16 val_1;
    s16 val_2;
    u8 pad_06[0x1A];
} JfgB04MoodDelta;

STATIC_ASSERT(sizeof(JfgB04MoodDelta) == 0x20, "JfgB04MoodDelta must be 32 bytes");

/* Control mode key binding table referenced by controlModeKeys (0x800A18B0). */
typedef struct JfgB04ControlModeKeyTable {
    u32 pad_00[7];
    u32 zoom_in_key;
    u32 zoom_out_key;
} JfgB04ControlModeKeyTable;

STATIC_ASSERT(offsetof(JfgB04ControlModeKeyTable, zoom_in_key) == 0x1C, "zoom_in_key offset mismatch");
STATIC_ASSERT(offsetof(JfgB04ControlModeKeyTable, zoom_out_key) == 0x20, "zoom_out_key offset mismatch");

/* Track intersection result buffer passed to trackGetIntersect(). */
typedef struct JfgB04TrackIntersectInfo {
    u8 pad_00[0x25];
    u8 surface_flags;
    u8 pad_26[2];
} JfgB04TrackIntersectInfo;

STATIC_ASSERT(offsetof(JfgB04TrackIntersectInfo, surface_flags) == 0x25, "surface_flags offset mismatch");

/* Typed ABI adapters bridging game_api.h signatures without casts in .c files. */
static inline s32 jfgB04OpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline OpaquePtr jfgB04SquashCheckSphere(
    Vec3f *sphere_pos,
    f32 radius,
    JfgB04ActorObj *ignore_obj,
    f32 *out_y
) {
    return hitSquashCheck(sphere_pos, radius, (s32)(intptr_t)ignore_obj, out_y);
}

static inline void jfgB04HitCrateCheckBox(Vec3f *bbox_min, Vec3f *bbox_max, JfgB04ActorObj *ignore_obj) {
    hitCrateCheck(&bbox_min->x, (s32)(intptr_t)bbox_max, (s32)(intptr_t)ignore_obj);
}

/* TODO: game_api.h types trackMakePolylist arg0 as f32 (binary passes s32 1) and arg3 as f32 *. */
static inline s32 jfgB04TrackMakePolylistCeiling(Vec3f *start, Vec3f *end, s32 *obj_word) {
    return trackMakePolylist(
        1.0f,
        start,
        end,
        (f32 *)(void *)obj_word,
        0, 0, NULL, 0, 0, 0, 0, 0, 0
    );
}

static inline s32 jfgB04TrackGetIntersectCeiling(
    Vec3f *start,
    Vec3f *end,
    s32 obj_word,
    JfgB04TrackIntersectInfo *out_info
) {
    f32 obj_bits = 0.0f;
    memcpy(&obj_bits, &obj_word, sizeof(obj_bits));
    return trackGetIntersect(0, start, end, obj_bits, 1U, out_info);
}

static inline const u8 *jfgB04GetRumbleMaskTable(void) {
    return (const u8 *)(const void *)&gEngineDataVar_157;
}

static inline const u8 *jfgB04GetRumbleStrengthTable(void) {
    return (const u8 *)(const void *)&gEngineDataVar_158;
}

static inline const f32 *jfgB04GetRumbleDurationTable(void) {
    return (const f32 *)(const void *)&gEngineDataVar_159;
}

static inline const f32 *jfgB04GetAimSpeedTable(void) {
    return (const f32 *)(const void *)&gEngineDataVar_162;
}

static inline const JfgB04ControlModeKeyTable *jfgB04GetControlModeKeys(void) {
    return (const JfgB04ControlModeKeyTable *)(uintptr_t)controlModeKeys;
}

static inline const JfgB04WeaponDef *jfgB04GetWeaponTable(void) {
    return (const JfgB04WeaponDef *)(const void *)&weaponTable;
}

static inline OpaquePtr jfgB04GetWeaponDefOpaque(s32 weapon_id) {
    return (OpaquePtr)(uintptr_t)&jfgB04GetWeaponTable()[weapon_id];
}

static inline const JfgB04MoodDelta *jfgB04GetMoodTable(void) {
    return (const JfgB04MoodDelta *)(const void *)&gEngineDataVar_109;
}

static inline JfgB04ActorObj **jfgB04GetPlayerList(s32 *out_count) {
    return (JfgB04ActorObj **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B04_H */
