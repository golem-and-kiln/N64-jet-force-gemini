#ifndef SUBSYSTEMS_WAVE1_PILOT_B04_H
#define SUBSYSTEMS_WAVE1_PILOT_B04_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

#define JFG_MAX_EXPLOSION_BLASTS 16
#define JFG_EXPLOSION_FLAG_400   0x0400
#define JFG_OBJ_HEADER_HITTABLE  0x2000U
#define JFG_BLAST_ACTIVE_BIT     0x01U
#define JFG_HIT_BEHIND_BIT       0x20U
#define JFG_KNOCKBACK_CLEAR_MASK 0xFDU
#define JFG_WEAPON_TYPE_NO_KILL  0x64
#define JFG_PLAYER_ALIVE_HP      0x100
#define JFG_BLAST_INV_RADIUS_NUM 16384.0f
#define JFG_SHAKE_RANGE          1000.0f
#define JFG_SHAKE_MIN_INTENSITY  2.0f

typedef enum JfgBlastShapeMode {
    JFG_BLAST_SHAPE_SKIP   = -1,
    JFG_BLAST_SHAPE_SPHERE = 1,
    JFG_BLAST_SHAPE_CYL    = 2,
    JFG_BLAST_SHAPE_OBB    = 0xFF
} JfgBlastShapeMode;

typedef enum JfgExplosionTargetCategory {
    JFG_EXP_CAT_PLAYER         = 1,
    JFG_EXP_CAT_SHIELD         = 20,
    JFG_EXP_CAT_ENEMY          = 24,
    JFG_EXP_CAT_SUBPART_A      = 78,
    JFG_EXP_CAT_DAMAGE_ACCUM_A = 91,
    JFG_EXP_CAT_CALLBACK       = 108,
    JFG_EXP_CAT_SUBPART_B      = 116,
    JFG_EXP_CAT_DAMAGE_ACCUM_B = 132,
    JFG_EXP_CAT_HITBOX_A       = 166,
    JFG_EXP_CAT_HITBOX_B       = 167
} JfgExplosionTargetCategory;

typedef struct JfgColourCycleTable {
    s32 count;
    s32 step_ticks;
    u8 first_r;
    u8 first_g;
    u8 first_b;
    u8 first_a;
} JfgColourCycleTable;

typedef struct JfgColourCycle {
    s32 step_index;
    s32 timer;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    JfgColourCycleTable *table;
} JfgColourCycle;

typedef struct JfgObjLightDesc {
    u8 type;
    u8 flags;
    u8 mode;
    s8 param_03;
    u16 param_04;
    s16 offset_x;
    s16 offset_y;
    s16 offset_z;
    u16 radius;
    u16 inner_radius;
    u8 color_rgba[4];
    s16 colour_cycle_id;
    u8 fade_in;
    u8 fade_out;
} JfgObjLightDesc;

STATIC_ASSERT(sizeof(JfgObjLightDesc) == 0x18, "JfgObjLightDesc must be 24 bytes");
STATIC_ASSERT(offsetof(JfgObjLightDesc, radius) == 0x0C, "JfgObjLightDesc.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgObjLightDesc, colour_cycle_id) == 0x14, "JfgObjLightDesc.colour_cycle_id offset mismatch");

typedef struct JfgCamLightDesc {
    u8 active;
    u8 param_01;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 sprite_id;
    s16 radius_x;
    s16 radius_y;
    s8 param_1E;
    u8 flag_1F;
} JfgCamLightDesc;

STATIC_ASSERT(sizeof(JfgCamLightDesc) == 0x20, "JfgCamLightDesc must be 32 bytes");
STATIC_ASSERT(offsetof(JfgCamLightDesc, r) == 0x14, "JfgCamLightDesc.r offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightDesc, radius_x) == 0x1A, "JfgCamLightDesc.radius_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightDesc, param_1E) == 0x1E, "JfgCamLightDesc.param_1E offset mismatch");

typedef struct JfgCamLight {
    u8 header_00[0x38];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgCamLight;

typedef struct JfgObjectLight {
    u8 header_00[0x48];
    JfgColourCycle colour_cycle;
} JfgObjectLight;

typedef struct JfgMuzzleFlashDef {
    s16 type_id;
    s16 size_flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 flash_style;
    u8 flash_duration;
} JfgMuzzleFlashDef;

STATIC_ASSERT(sizeof(JfgMuzzleFlashDef) == 0x0C, "JfgMuzzleFlashDef must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMuzzleFlashDef, flash_style) == 0x0A, "JfgMuzzleFlashDef.flash_style offset mismatch");

typedef struct JfgMuzzleFlashState {
    u8 flash_style;
    u8 flash_duration;
} JfgMuzzleFlashState;

typedef struct JfgExplosionPeriodicSpawn {
    s16 type_id;
    s16 size_flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 payload[0x18];
} JfgExplosionPeriodicSpawn;

STATIC_ASSERT(sizeof(JfgExplosionPeriodicSpawn) == 0x22, "JfgExplosionPeriodicSpawn must be 34 bytes");

typedef struct JfgExplosionTimedSpawn {
    s16 type_id;
    s16 size_flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 trigger_frame;
    u8 payload[0x10];
} JfgExplosionTimedSpawn;

STATIC_ASSERT(sizeof(JfgExplosionTimedSpawn) == 0x1C, "JfgExplosionTimedSpawn must be 28 bytes");
STATIC_ASSERT(offsetof(JfgExplosionTimedSpawn, trigger_frame) == 0x0A, "JfgExplosionTimedSpawn.trigger_frame offset mismatch");

typedef struct JfgExplosionDef {
    s16 type_id;
    s16 size_flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 header_0A[6];
    s16 *trigger_start_frames;
    s16 *trigger_end_frames;
    JfgExplosionPeriodicSpawn *periodic_spawns;
    s16 *periodic_end_frames;
    u8 *periodic_start_frames;
    u8 *periodic_intervals;
    JfgExplosionTimedSpawn *timed_spawns;
    u32 reserved_2C;
    u8 trigger_count;
    u8 periodic_spawn_count;
    u8 timed_spawn_count;
    u8 reserved_33;
    s16 duration_frames;
    s16 obj_light_radius;
    s16 obj_light_cycle_id;
    s16 cam_light_radius;
    s16 cam_light_cycle_id;
    s16 shake_frames[3];
    s16 shake_rates[3];
    s16 blast_radius;
    u8 blast_damage;
    u8 reserved_4D;
    s16 blast_duration_frames;
    s8 blast_type;
    u8 reserved_51[3];
    s32 blast_owner;
} JfgExplosionDef;

typedef struct JfgExplosionState {
    s16 elapsed_frames;
    s16 reserved_02;
    f32 shake_intensity;
    OpaquePtr obj_light;
    s32 *cam_light;
    JfgColourCycle colour_cycle;
    JfgExplosionDef *def;
    u8 *spawn_timers;
    u8 reserved_28[8];
    u8 spawn_timer_buf[32];
} JfgExplosionState;

/*
 * Active radial explosion blast entry (0x24 bytes each, 16 slots at gEngineStateVar_158).
 * Note: gEngineStateVar_159 aliases slot 0 timer (+0x1C) and gEngineStateVar_160 aliases slot 1 (+0x24).
 */
typedef struct JfgBlast {
    Vec3f pos;
    f32 radius;
    f32 inv_radius_angle;
    f32 damage;
    f32 damage_decay;
    s16 timer;
    u8 active_flag;
    s8 weapon_type;
    s32 owner;
} JfgBlast;

STATIC_ASSERT(sizeof(JfgBlast) == 0x24, "JfgBlast must be 36 bytes");
STATIC_ASSERT(offsetof(JfgBlast, radius) == 0x0C, "JfgBlast.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, inv_radius_angle) == 0x10, "JfgBlast.inv_radius_angle offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, damage) == 0x14, "JfgBlast.damage offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, damage_decay) == 0x18, "JfgBlast.damage_decay offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, timer) == 0x1C, "JfgBlast.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, active_flag) == 0x1E, "JfgBlast.active_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, weapon_type) == 0x1F, "JfgBlast.weapon_type offset mismatch");
STATIC_ASSERT(offsetof(JfgBlast, owner) == 0x20, "JfgBlast.owner offset mismatch");

typedef struct JfgHitState {
    u8 reserved_00[6];
    s16 health;
    u8 flags_08;
    u8 reserved_09[3];
    Vec3f pos;
    u8 reserved_18[0x0C];
    f32 radius;
    f32 height;
    u32 reserved_2C;
    u8 shape_mode;
    u8 reserved_31[0x0B];
    s32 hit_timer;
} JfgHitState;

typedef struct JfgSubpartState {
    u8 reserved_00[0x12A];
    s8 hit_flag;
    u8 reserved_12B[5];
    s16 damage_accum;
} JfgSubpartState;

typedef struct JfgShieldState {
    u8 reserved_00[2];
    s16 health;
    f32 radius;
} JfgShieldState;

typedef struct JfgPlayerExtraState {
    u8 reserved_00[0x536];
    s16 damage_taken;
} JfgPlayerExtraState;

typedef struct JfgEnemyFlagsState {
    s32 flags;
} JfgEnemyFlagsState;

typedef struct JfgObjectHeader40 {
    s32 header_00;
    s32 info_04[4];
    u16 flags_14;
} JfgObjectHeader40;

typedef struct JfgExplosionObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 status_18;
    u8 flags_19;
    u8 flags_1A;
    u8 state_1B;
    Vec3f velocity;
    Vec3f prev_pos;
    u32 reserved_34;
    u32 reserved_38;
    s32 anim_timer;
    JfgObjectHeader40 *def_header;
    u32 reserved_44;
    s16 obj_category;
    s16 model_id;
    JfgHitState *hit_state;
    u8 def_index;
    s8 owner_id;
    u8 reserved_52[2];
    u32 reserved_54;
    u32 reserved_58;
    JfgSubpartState *subpart_state;
    u32 reserved_60;
    u32 reserved_64;
    OpaquePtr state_ptr;
    u32 link_6C;
    u32 reserved_70;
    u32 reserved_74;
    u32 reserved_78;
    u8 *knockback_flags;
    u32 reserved_80;
    s32 runtime_flags;
    s32 damage_accum;
} JfgExplosionObj;

typedef struct JfgBlastTargetParams {
    s32 shape_mode;
    Vec3f *target_pos;
    u8 *knockback_flags;
    JfgShieldState *shield_state;
    f32 hit_radius;
    f32 hit_height;
} JfgBlastTargetParams;

static inline JfgBlast *jfgGetBlastTable(void) {
    void *table_raw = &gEngineStateVar_158;
    return table_raw;
}

static inline s32 jfgInvokeBlastHitCallback(JfgExplosionObj *obj, JfgBlast *blast, f32 damage) {
    return TrapDanglingJump(obj, (s32 *)(OpaquePtr)blast, damage);
}

static inline void jfgSetActiveHitTestObj(const JfgExplosionObj *obj) {
    gEngineDataVar_246 = (u32)(uintptr_t)obj;
}

static inline OpaquePtr jfgBlastOwnerToPtr(s32 owner) {
    return (OpaquePtr)(intptr_t)owner;
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B04_H */
