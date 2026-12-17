#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B02_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B02_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"
#include "subsystems/wave2_mem_ai_hud_aud_b11.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/cutscenes/mod_shipcontrol.c and mod_shipcontrol_helpers.c
 * (batch wave5_mods_small_b02).
 */

#define JFG_SHIP_CONE_COUNT             2
#define JFG_SHIP_CONE_ALPHA_MIN         0x80
#define JFG_SHIP_CONE_ALPHA_MAX         0xFF
#define JFG_SHIP_ANGLE_FLIP             0x8000
#define JFG_SHIP_FIRE_KEY_MASK          0x2000
#define JFG_SHIP_BOOST_KEY_MASK         0x0010
#define JFG_SHIP_BOOST_SCALE_ACTIVE     1.5f
#define JFG_SHIP_BOOST_SCALE_IDLE       1.0f
#define JFG_SHIP_BASE_SPEED             14.0f
#define JFG_SHIP_SHOT_SPAWN_OFFSET      (-32.0f)
#define JFG_SHIP_SHOT_TYPE_FLAGS_LO     0x24
#define JFG_SHIP_FIRE_SFX_ID            3

#define JFG_ANIMSHIP_MAX_THRUSTERS      16
#define JFG_ANIMSHIP_HIT_OBJ_TYPE       0x96
#define JFG_ANIMSHIP_CONE_TEX_MODE      6
#define JFG_ANIMSHIP_KSEG0_BASE         0x80000000U
#define JFG_ANIMSHIP_GFX_MTX_CONE_LOAD  0x01810040U

#define JFG_HOOVERTANK_ACTIVE_FLAG      0x59
#define JFG_HOOVERTANK_DONE_STATE       5U
#define JFG_HOOVERTANK_REAR_CONE_Z      (-68.0f)
#define JFG_HOOVERTANK_FRONT_CONE_Z     70.0f
#define JFG_HOOVERTANK_MAX_EFFECTS      3
#define JFG_HOOVERTANK_CHARGE_YAW       0x4000

#define JFG_HOOVERGEM_TYPE_ID           0x311
#define JFG_HOOVERGEM_SHADOW_FLAGS      0x1000
#define JFG_HOOVERGEM_FADE_THRESHOLD    0x40
#define JFG_HOOVERGEM_SPRITE_FLAGS      0x0C
#define JFG_HOOVERGEM_SPRITE_FRAME_ID   9
#define JFG_HOOVERGEM_FLICKER_THRESHOLD 0x5B

/* Real full-signature prototype for pointListRPY (defined in camera_spline_7_ops.c). */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Weapon/projectile config entry in gMod054_shipcontrol_data_1 (12 bytes each). */
typedef struct JfgShipWeaponConfig {
    u8 cooldown_frames;         /* 0x00 */
    u8 proj_param_a;            /* 0x01 */
    u8 allow_auto_fire;         /* 0x02 */
    u8 pad_03;                  /* 0x03 */
    s16 proj_param_b;           /* 0x04 */
    s16 obj_type_id;            /* 0x06 */
    f32 speed_offset;           /* 0x08 */
} JfgShipWeaponConfig;

STATIC_ASSERT(sizeof(JfgShipWeaponConfig) == 0x0C, "JfgShipWeaponConfig must be 12 bytes");
STATIC_ASSERT(offsetof(JfgShipWeaponConfig, obj_type_id) == 0x06, "JfgShipWeaponConfig.obj_type_id offset mismatch");
STATIC_ASSERT(offsetof(JfgShipWeaponConfig, speed_offset) == 0x08, "JfgShipWeaponConfig.speed_offset offset mismatch");

/* Projectile setup block passed to objSetupObject in shipcontrol_step_2. */
typedef struct JfgShipShotSetupDesc {
    s16 type_id;                /* 0x00 */
    s8 size_flags_lo;           /* 0x02 */
    s8 size_flags_hi;           /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 shot_flags_0A;           /* 0x0A */
    s8 shot_subtype_0B;         /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
    s8 shot_flags_10;           /* 0x10 */
    s8 shot_flags_11;           /* 0x11 */
    u8 pad_12;                  /* 0x12 */
    s8 shooter_slot_13;         /* 0x13 */
    f32 speed;                  /* 0x14 */
    OpaquePtr owner_obj;        /* 0x18 */
    s32 reserved_1C;            /* 0x1C */
    s32 reserved_20;            /* 0x20 */
} JfgShipShotSetupDesc;

STATIC_ASSERT(offsetof(JfgShipShotSetupDesc, pos_x) == 0x04, "JfgShipShotSetupDesc.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShipShotSetupDesc, rot_x) == 0x0C, "JfgShipShotSetupDesc.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgShipShotSetupDesc, speed) == 0x14, "JfgShipShotSetupDesc.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShipShotSetupDesc, owner_obj) == 0x18, "JfgShipShotSetupDesc.owner_obj offset mismatch");
#endif

/* Level header slice read by shipControl via levelGetLevel(). */
typedef struct JfgShipLevelHeader {
    u8 reserved_00[0x28];       /* 0x00..0x27 */
    f32 ship_vel_y;             /* 0x28 */
} JfgShipLevelHeader;

STATIC_ASSERT(offsetof(JfgShipLevelHeader, ship_vel_y) == 0x28, "JfgShipLevelHeader.ship_vel_y offset mismatch");

/* Ship control state block at obj->state (shares cone offsets 0x598..0x5AF with player state). */
typedef struct JfgShipControlState {
    s8 player_idx;              /* 0x000 */
    u8 reserved_001[0x149];     /* 0x001..0x149 */
    s8 thrust_level;            /* 0x14A */
    u8 reserved_14B[0xF5];      /* 0x14B..0x23F */
    s16 cam_param_240;          /* 0x240 */
    s16 cam_pitch_242;          /* 0x242 */
    s16 cam_param_244;          /* 0x244 */
    s16 cam_pitch_246;          /* 0x246 */
    s16 cam_param_248;          /* 0x248 */
    u8 reserved_24A[0xFA];      /* 0x24A..0x343 */
    s8 fire_cooldown;           /* 0x344 */
    u8 weapon_idx;              /* 0x345 */
    s16 turn_rate;              /* 0x346 */
    s16 thruster_pitch;         /* 0x348 */
    s16 bank_angle;             /* 0x34A */
    f32 forward_speed;          /* 0x34C */
    f32 boost_scale;            /* 0x350 */
    u8 reserved_354[0x244];     /* 0x354..0x597 */
    JfgHudConeEffect *cone_ptrs[JFG_SHIP_CONE_COUNT]; /* 0x598..0x59F */
    u8 reserved_5A0[0x08];      /* 0x5A0..0x5A7 */
    s8 cone_phase[JFG_SHIP_CONE_COUNT];               /* 0x5A8..0x5A9 */
    u8 reserved_5AA[0x02];      /* 0x5AA..0x5AB */
    u8 cone_alpha[JFG_SHIP_CONE_COUNT];               /* 0x5AC..0x5AD */
} JfgShipControlState;

STATIC_ASSERT(offsetof(JfgShipControlState, thrust_level) == 0x14A, "JfgShipControlState.thrust_level offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, cam_param_240) == 0x240, "JfgShipControlState.cam_param_240 offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, cam_param_248) == 0x248, "JfgShipControlState.cam_param_248 offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, fire_cooldown) == 0x344, "JfgShipControlState.fire_cooldown offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, forward_speed) == 0x34C, "JfgShipControlState.forward_speed offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, boost_scale) == 0x350, "JfgShipControlState.boost_scale offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShipControlState, cone_ptrs) == 0x598, "JfgShipControlState.cone_ptrs offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, cone_phase) == 0x5A8, "JfgShipControlState.cone_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlState, cone_alpha) == 0x5AC, "JfgShipControlState.cone_alpha offset mismatch");
#endif

/* Controlled ship object layout used by shipControl. */
typedef struct JfgShipControlObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    f32 vel_x;                  /* 0x1C */
    f32 vel_y;                  /* 0x20 */
    f32 vel_z;                  /* 0x24 */
    u8 reserved_28[0x40];       /* 0x28..0x67 */
    JfgShipControlState *state; /* 0x68 */
} JfgShipControlObj;

STATIC_ASSERT(offsetof(JfgShipControlObj, pos) == 0x0C, "JfgShipControlObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgShipControlObj, vel_x) == 0x1C, "JfgShipControlObj.vel_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgShipControlObj, state) == 0x68, "JfgShipControlObj.state offset mismatch");
#endif

/* 16-byte thruster cone configuration entry referenced by gMod073_animshipfree_data_1. */
typedef struct JfgAnimShipConeCfg {
    s8 attach_idx;              /* 0x00 */
    u8 segments;                /* 0x01 */
    s16 tex0_id;                /* 0x02 */
    s16 tex1_id;                /* 0x04 */
    s16 rot_x;                  /* 0x06 */
    s16 rot_y;                  /* 0x08 */
    s16 length;                 /* 0x0A */
    f32 radius;                 /* 0x0C */
} JfgAnimShipConeCfg;

STATIC_ASSERT(sizeof(JfgAnimShipConeCfg) == 0x10, "JfgAnimShipConeCfg must be 16 bytes");

/* 8-byte model-to-thruster-config table entry at gMod073_animshipfree_data_1. */
typedef struct JfgAnimShipModelConeEntry {
    s16 model_id;                       /* 0x00 */
    s16 cone_count;                     /* 0x02 */
    const JfgAnimShipConeCfg *configs;  /* 0x04 */
} JfgAnimShipModelConeEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimShipModelConeEntry) == 0x08, "JfgAnimShipModelConeEntry must be 8 bytes");
#endif

/* 12-byte runtime thruster cone slot stored in JfgAnimShipObj::thrusters. */
typedef struct JfgAnimShipThruster {
    JfgHudConeEffect *cone;     /* 0x00 */
    u8 alpha;                   /* 0x04 */
    u8 alpha_min;               /* 0x05 */
    u8 alpha_max;               /* 0x06 */
    u8 fade_timer;              /* 0x07 */
    u8 fade_duration;           /* 0x08 */
    u8 phase;                   /* 0x09 */
    u8 attach_idx;              /* 0x0A */
    u8 bone_idx;                /* 0x0B */
} JfgAnimShipThruster;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimShipThruster) == 0x0C, "JfgAnimShipThruster must be 12 bytes");
STATIC_ASSERT(offsetof(JfgAnimShipThruster, alpha) == 0x04, "JfgAnimShipThruster.alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipThruster, phase) == 0x09, "JfgAnimShipThruster.phase offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipThruster, attach_idx) == 0x0A, "JfgAnimShipThruster.attach_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipThruster, bone_idx) == 0x0B, "JfgAnimShipThruster.bone_idx offset mismatch");
#endif

/* Animated ship model/attachment structures used by animshipInit & animshipDrawThrusters. */
typedef struct JfgAnimShipAttachPoint {
    u16 vtx_idx;                /* 0x00 */
    u16 bone_idx;               /* 0x02 */
} JfgAnimShipAttachPoint;

STATIC_ASSERT(sizeof(JfgAnimShipAttachPoint) == 4, "JfgAnimShipAttachPoint must be 4 bytes");

typedef struct JfgAnimShipModel {
    u8 reserved_00[0x1C];               /* 0x00..0x1B */
    JfgHudConeVertex *vertices;         /* 0x1C */
    u8 reserved_20[0x10];               /* 0x20..0x2F */
    JfgAnimShipAttachPoint *attach_pts; /* 0x30 */
    u8 reserved_34[0x1A];               /* 0x34..0x4D */
    s8 use_bone_mtx;                    /* 0x4E */
} JfgAnimShipModel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimShipModel, vertices) == 0x1C, "JfgAnimShipModel.vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipModel, attach_pts) == 0x30, "JfgAnimShipModel.attach_pts offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipModel, use_bone_mtx) == 0x4E, "JfgAnimShipModel.use_bone_mtx offset mismatch");
#endif

typedef struct JfgAnimShipModelSlot {
    JfgAnimShipModel *model;            /* 0x00 */
    u8 reserved_04[0x07];               /* 0x04..0x0A */
    s8 mtx_slot;                        /* 0x0B */
    u8 reserved_0C[0x04];               /* 0x0C..0x0F */
    JfgMtx44Cols *mtx_arrays[4];        /* 0x10..0x1F */
    u8 reserved_20[0x48];               /* 0x20..0x67 */
    Vec3f *attach_positions;            /* 0x68 */
} JfgAnimShipModelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimShipModelSlot, mtx_slot) == 0x0B, "JfgAnimShipModelSlot.mtx_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipModelSlot, mtx_arrays) == 0x10, "JfgAnimShipModelSlot.mtx_arrays offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipModelSlot, attach_positions) == 0x68, "JfgAnimShipModelSlot.attach_positions offset mismatch");
#endif

/* Animated ship object instance used by animshipInit/Control/Free/DrawThrusters. */
typedef struct JfgAnimShipObj {
    Vec3s rot;                          /* 0x00..0x05 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 reserved_18[0x22];               /* 0x18..0x39 */
    s8 model_idx;                       /* 0x3A */
    u8 reserved_3B[0x0D];               /* 0x3B..0x47 */
    s16 obj_type;                       /* 0x48 */
    s16 model_id;                       /* 0x4A */
    u8 reserved_4C[0x1C];               /* 0x4C..0x67 */
    JfgAnimShipThruster *thrusters;     /* 0x68 */
    JfgAnimShipModelSlot **models;      /* 0x6C */
    u8 reserved_70[0x18];               /* 0x70..0x87 */
    s32 sfx_handle;                     /* 0x88 */
} JfgAnimShipObj;

STATIC_ASSERT(offsetof(JfgAnimShipObj, pos) == 0x0C, "JfgAnimShipObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipObj, model_idx) == 0x3A, "JfgAnimShipObj.model_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipObj, obj_type) == 0x48, "JfgAnimShipObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipObj, model_id) == 0x4A, "JfgAnimShipObj.model_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimShipObj, thrusters) == 0x68, "JfgAnimShipObj.thrusters offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipObj, models) == 0x6C, "JfgAnimShipObj.models offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimShipObj, sfx_handle) == 0x88, "JfgAnimShipObj.sfx_handle offset mismatch");
#endif

/* Hoovertank init descriptor, state, and object structures. */
typedef struct JfgHooverTankInitDesc {
    u8 reserved_00[0x0A];               /* 0x00..0x09 */
    u8 scale_param;                     /* 0x0A */
} JfgHooverTankInitDesc;

STATIC_ASSERT(offsetof(JfgHooverTankInitDesc, scale_param) == 0x0A, "JfgHooverTankInitDesc.scale_param offset mismatch");

typedef struct JfgHooverTankState {
    u8 state;                           /* 0x00 */
    u8 move_flags;                      /* 0x01 */
    s16 timer_02;                       /* 0x02 */
    Vec3f charge_pos;                   /* 0x04..0x0F */
    Vec3f aim_dir;                      /* 0x10..0x1B */
    OpaquePtr charge_effect;            /* 0x1C */
    f32 charge_power;                   /* 0x20 */
    OpaquePtr aux_obj;                  /* 0x24 */
    s16 charge_level;                   /* 0x28 */
    s16 cooldown_2A;                    /* 0x2A */
    f32 forward_speed;                  /* 0x2C */
    f32 vertical_accel;                 /* 0x30 */
    u8 grounded;                        /* 0x34 */
    s8 turn_vel;                        /* 0x35 */
    u8 input_timer;                     /* 0x36 */
    u8 hover_flag;                      /* 0x37 */
    s16 cone_alpha;                     /* 0x38 */
    s8 cone_phase_rear;                 /* 0x3A */
    s8 cone_phase_front;                /* 0x3B */
    JfgHudConeEffect *cone_rear;        /* 0x3C */
    JfgHudConeEffect *cone_front;       /* 0x40 */
    s32 sfx_charge;                     /* 0x44 */
    s32 sfx_drive;                      /* 0x48 */
    s32 sfx_hover;                      /* 0x4C */
} JfgHooverTankState;

STATIC_ASSERT(offsetof(JfgHooverTankState, charge_pos) == 0x04, "JfgHooverTankState.charge_pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHooverTankState, charge_effect) == 0x1C, "JfgHooverTankState.charge_effect offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankState, aux_obj) == 0x24, "JfgHooverTankState.aux_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankState, cone_alpha) == 0x38, "JfgHooverTankState.cone_alpha offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankState, cone_rear) == 0x3C, "JfgHooverTankState.cone_rear offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankState, cone_front) == 0x40, "JfgHooverTankState.cone_front offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankState, sfx_hover) == 0x4C, "JfgHooverTankState.sfx_hover offset mismatch");
#endif

typedef struct JfgHooverTankObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    f32 vel_x;                          /* 0x1C */
    f32 vel_y;                          /* 0x20 */
    f32 vel_z;                          /* 0x24 */
    u8 reserved_28[0x40];               /* 0x28..0x67 */
    JfgHooverTankState *state;          /* 0x68 */
} JfgHooverTankObj;

STATIC_ASSERT(offsetof(JfgHooverTankObj, scale) == 0x08, "JfgHooverTankObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankObj, pos) == 0x0C, "JfgHooverTankObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverTankObj, vel_x) == 0x1C, "JfgHooverTankObj.vel_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHooverTankObj, state) == 0x68, "JfgHooverTankObj.state offset mismatch");
#endif

/* Hoovergem init/setup, particle-state, shadow-state, and object structures. */
typedef struct JfgHooverGemInitDesc {
    u8 reserved_00[0x0A];               /* 0x00..0x09 */
    u16 duration_tenths;                /* 0x0A */
} JfgHooverGemInitDesc;

STATIC_ASSERT(offsetof(JfgHooverGemInitDesc, duration_tenths) == 0x0A, "JfgHooverGemInitDesc.duration_tenths offset mismatch");

typedef struct JfgHooverGemSetupDesc {
    s16 type_id;                        /* 0x00 */
    s16 size_flags;                     /* 0x02 */
    s16 pos_x;                          /* 0x04 */
    s16 pos_y;                          /* 0x06 */
    s16 pos_z;                          /* 0x08 */
    s16 duration_tenths;                /* 0x0A */
} JfgHooverGemSetupDesc;

STATIC_ASSERT(sizeof(JfgHooverGemSetupDesc) == 0x0C, "JfgHooverGemSetupDesc must be 12 bytes");

typedef struct JfgHooverGemShadow {
    u8 reserved_00[0x06];               /* 0x00..0x05 */
    s16 shadow_flags;                   /* 0x06 */
} JfgHooverGemShadow;

STATIC_ASSERT(offsetof(JfgHooverGemShadow, shadow_flags) == 0x06, "JfgHooverGemShadow.shadow_flags offset mismatch");

typedef struct JfgHooverGemPartState {
    u8 flags_00;                        /* 0x00 */
} JfgHooverGemPartState;

typedef struct JfgHooverGemObj {
    u8 reserved_00[0x1C];               /* 0x00..0x1B */
    Vec3f vel;                          /* 0x1C..0x27 */
    f32 anim_frame;                     /* 0x28 */
    u8 reserved_2C[0x0E];               /* 0x2C..0x39 */
    s8 sprite_idx;                      /* 0x3A */
    u8 reserved_3B;                     /* 0x3B */
    s32 timer_3C;                       /* 0x3C */
    u8 reserved_40[0x0C];               /* 0x40..0x4B */
    JfgHooverGemShadow *shadow;         /* 0x4C */
    u8 reserved_50[0x1C];               /* 0x50..0x6B */
    BytePtr *sprites;                   /* 0x6C */
    u8 reserved_70[0x0C];               /* 0x70..0x7B */
    JfgHooverGemPartState *part_state;  /* 0x7C */
    u8 reserved_80[0x04];               /* 0x80..0x83 */
    s32 runtime_flags;                  /* 0x84 */
    s32 life_timer;                     /* 0x88 */
    s32 alpha;                          /* 0x8C */
} JfgHooverGemObj;

STATIC_ASSERT(offsetof(JfgHooverGemObj, vel) == 0x1C, "JfgHooverGemObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, anim_frame) == 0x28, "JfgHooverGemObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, sprite_idx) == 0x3A, "JfgHooverGemObj.sprite_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, timer_3C) == 0x3C, "JfgHooverGemObj.timer_3C offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHooverGemObj, shadow) == 0x4C, "JfgHooverGemObj.shadow offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, sprites) == 0x6C, "JfgHooverGemObj.sprites offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, part_state) == 0x7C, "JfgHooverGemObj.part_state offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, runtime_flags) == 0x84, "JfgHooverGemObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, life_timer) == 0x88, "JfgHooverGemObj.life_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverGemObj, alpha) == 0x8C, "JfgHooverGemObj.alpha offset mismatch");
#endif

/* Zero-cast ABI adapters and overlay table accessors. */
static inline const JfgShipWeaponConfig *jfgShipWeaponTable(void) {
    const void *raw = &gMod054_shipcontrol_data_1;
    return raw;
}

static inline const JfgAnimShipModelConeEntry *jfgAnimShipConeTable(void) {
    const void *raw = &gMod073_animshipfree_data_1;
    return raw;
}

static inline s32 jfgShipOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline s32 *jfgShipMtxCursorFromWord(s32 word) {
    return (s32 *)(uintptr_t)(u32)word;
}

static inline f32 *jfgShipObjAsF32Ptr(OpaquePtr obj) {
    return (f32 *)(void *)obj;
}

static inline s32 *jfgShipConeAsS32Ptr(JfgHudConeEffect *cone) {
    return (s32 *)(void *)cone;
}

static inline s32 *jfgShipMtxToS32Ptr(Mtx44 *mtx) {
    return (s32 *)(void *)mtx;
}

static inline f32 *jfgShipMtxToF32Ptr(Mtx44 *mtx) {
    return (f32 *)(void *)mtx;
}

static inline u32 jfgShipKseg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_ANIMSHIP_KSEG0_BASE;
}

static inline void jfgShipEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B02_H */
