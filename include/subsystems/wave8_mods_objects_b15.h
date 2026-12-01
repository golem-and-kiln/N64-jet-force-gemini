#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B15_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B15_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_19_ext.c and
 * src/game/modules/objects/mod_objects_19_extra.c (batch wave8_mods_objects_b15).
 */

/* CIC6105 KSEG1 RAM test register and expected signature for osRamTest4_6105. */
#define JFG_CIC6105_RAM_TEST4_REG           (*(volatile u32 *)0xA00002E8U)
#define JFG_CIC6105_RAM_TEST4_MAGIC         0xC86E2000U

/* Procedural fire texture constants. */
#define JFG_FIRE_TEX_COOL_STEP              3
#define JFG_FIRE_TEX_ALPHA_MAX              0xFF

/* Squaddie / AI mission, animation, and flag constants. */
#define JFG_B15_MISSION_OWNER_FIRE          4
#define JFG_B15_MISSION_OWNER_CORKSCREW     5
#define JFG_B15_MISSION_FLOATER_FIRE        5U
#define JFG_B15_MISSION_CORKSCREW           0x12U
#define JFG_B15_MISSION_GUN_TURRET          0x16U

#define JFG_B15_ANIM_GROUP_CORKSCREW        6
#define JFG_B15_ANIM_FLOATER_RISE           0x11
#define JFG_B15_ANIM_FLOATER_FALL           0x10
#define JFG_B15_ANIM_CORKSCREW              0x12
#define JFG_B15_ANIM_PRIORITY_CORKSCREW     5

#define JFG_B15_FLOATER_FLAG_INIT           1
#define JFG_B15_FLOATER_FLAG_DESCENDING     2
#define JFG_B15_FLOATER_Y_MARGIN            10.0f

#define JFG_B15_SQUADDIE_FLAG03_SPINNING    0x20U
#define JFG_B15_SQUADDIE_FLAG03_WING_SIDE   0x40U
#define JFG_B15_BADDY_FLAG24_ALT_WING       0x40

#define JFG_B15_CORKSCREW_STATE_INIT        1U
#define JFG_B15_CORKSCREW_STATE_APPROACH    2U
#define JFG_B15_CORKSCREW_STATE_SWOOP       3U
#define JFG_B15_CORKSCREW_STATE_FIRE        4U
#define JFG_B15_CORKSCREW_STATE_FACER_MAX   5
#define JFG_B15_CORKSCREW_STATE_PULLOUT     6U
#define JFG_B15_CORKSCREW_STATE_REJOIN      7U

#define JFG_B15_TURRET_STATE_SPIN_UP        1U
#define JFG_B15_TURRET_STATE_FIRING         4U
#define JFG_B15_TURRET_STATE_SPIN_DOWN      5U
#define JFG_B15_TURRET_MAX_SPIN_SPEED       0x2619
#define JFG_B15_TURRET_SPIN_ACCEL           0x7B
#define JFG_B15_TURRET_BURST_COUNT          0x18U
#define JFG_B15_TURRET_SHOT_INTERVAL        2U

/* Zombie flob projectile / gore fragment constants. */
#define JFG_B15_FLOB_HIT_FLAG_ON_GROUND     1U
#define JFG_B15_FLOB_HIT_FLAG_SETTLED       2U
#define JFG_B15_FLOB_HIT_SIZE               16.0f
#define JFG_B15_FLOB_HIT_MASS               1.0f
#define JFG_B15_FLOB_HIT_BOUNCE             0.75f
#define JFG_B15_FLOB_HIT_FLAGS              0x11U
#define JFG_B15_FLOB_SPIN_SCALE             0x0E
#define JFG_B15_FLOB_FADE_RATE              4
#define JFG_B15_FLOB_SPEED_THRESHOLD        2.0f
#define JFG_B15_FLOB_LIQUID_DEPTH_MIN       10.0f

/* IA8 texture header + pixel buffer passed to GenerateFireTexture. */
typedef struct JfgFireTexHeader {
    u8 width;                       /* 0x00 */
    u8 height;                      /* 0x01 */
    u8 reserved_02[0x1E];           /* 0x02..0x1F */
    u16 pixels[1];                  /* 0x20 */
} JfgFireTexHeader;

STATIC_ASSERT(offsetof(JfgFireTexHeader, width) == 0x00, "JfgFireTexHeader.width mismatch");
STATIC_ASSERT(offsetof(JfgFireTexHeader, height) == 0x01, "JfgFireTexHeader.height mismatch");
STATIC_ASSERT(offsetof(JfgFireTexHeader, pixels) == 0x20, "JfgFireTexHeader.pixels mismatch");

/* Squadron state slice referenced by floater/corkscrew AI actors. */
typedef struct JfgB15SquadronState {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    u8 fire_chance;                 /* 0x0C */
    u8 reserved_0D;                 /* 0x0D */
    u8 corkscrew_chance;            /* 0x0E */
    u8 reserved_0F;                 /* 0x0F */
    s8 area_offset_x;               /* 0x10 */
    s8 area_offset_y;               /* 0x11 */
    s8 area_offset_z;               /* 0x12 */
    u8 wander_radius_xz;            /* 0x13 */
    u8 hover_half_height;           /* 0x14 */
} JfgB15SquadronState;

STATIC_ASSERT(offsetof(JfgB15SquadronState, fire_chance) == 0x0C, "JfgB15SquadronState.fire_chance mismatch");
STATIC_ASSERT(offsetof(JfgB15SquadronState, corkscrew_chance) == 0x0E, "JfgB15SquadronState.corkscrew_chance mismatch");
STATIC_ASSERT(offsetof(JfgB15SquadronState, area_offset_x) == 0x10, "JfgB15SquadronState.area_offset_x mismatch");
STATIC_ASSERT(offsetof(JfgB15SquadronState, area_offset_y) == 0x11, "JfgB15SquadronState.area_offset_y mismatch");
STATIC_ASSERT(offsetof(JfgB15SquadronState, area_offset_z) == 0x12, "JfgB15SquadronState.area_offset_z mismatch");
STATIC_ASSERT(offsetof(JfgB15SquadronState, wander_radius_xz) == 0x13, "JfgB15SquadronState.wander_radius_xz mismatch");
STATIC_ASSERT(offsetof(JfgB15SquadronState, hover_half_height) == 0x14, "JfgB15SquadronState.hover_half_height mismatch");

/* Baddy table entry slice returned by GetBaddyData(). */
typedef struct JfgB15BaddyData {
    u8 reserved_00[0x24];           /* 0x00..0x23 */
    s32 flags_24;                   /* 0x24 */
} JfgB15BaddyData;

STATIC_ASSERT(offsetof(JfgB15BaddyData, flags_24) == 0x24, "JfgB15BaddyData.flags_24 mismatch");

typedef struct JfgB15Object JfgB15Object;

/* Per-squaddie state block at obj->state_ptr (+0x68). */
typedef struct JfgB15SquaddieState {
    u8 flags_00;                    /* 0x00 */
    u8 flags_01;                    /* 0x01 */
    u8 flags_02;                    /* 0x02 */
    u8 flags_03;                    /* 0x03 */
    u8 reserved_04[0x11];           /* 0x04..0x14 */
    u8 member_idx;                  /* 0x15 */
    u8 reserved_16[0x04];           /* 0x16..0x19 */
    u8 mission_id;                  /* 0x1A */
    u8 state_1B;                    /* 0x1B */
    u8 reserved_1C[0x08];           /* 0x1C..0x23 */
    JfgB15Object *owner_obj;        /* 0x24 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_28[0x10];           /* 0x28..0x37 */
#else
    u8 reserved_28[0x0C];
#endif
    Vec3f dest_pos;                 /* 0x38..0x43 */
    u8 reserved_44[0x0C];           /* 0x44..0x4F */
    u8 burst_shots_left;            /* 0x50 */
    u8 shot_delay;                  /* 0x51 */
    u8 spin_timer;                  /* 0x52 */
    s8 spin_dir;                    /* 0x53 */
    u8 reserved_54[0x10];           /* 0x54..0x63 */
    JfgB15Object *target_obj;       /* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_68[0x40];           /* 0x68..0xA7 */
#else
    u8 reserved_68[0x3C];
#endif
    s16 action_a8;                  /* 0xA8 (floater flags / turret spin angle) */
    s16 turret_spin_speed;          /* 0xAA */
} JfgB15SquaddieState;

STATIC_ASSERT(offsetof(JfgB15SquaddieState, flags_03) == 0x03, "JfgB15SquaddieState.flags_03 mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, member_idx) == 0x15, "JfgB15SquaddieState.member_idx mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, mission_id) == 0x1A, "JfgB15SquaddieState.mission_id mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, state_1B) == 0x1B, "JfgB15SquaddieState.state_1B mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB15SquaddieState, owner_obj) == 0x24, "JfgB15SquaddieState.owner_obj mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, dest_pos) == 0x38, "JfgB15SquaddieState.dest_pos mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, burst_shots_left) == 0x50, "JfgB15SquaddieState.burst_shots_left mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, shot_delay) == 0x51, "JfgB15SquaddieState.shot_delay mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, spin_timer) == 0x52, "JfgB15SquaddieState.spin_timer mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, spin_dir) == 0x53, "JfgB15SquaddieState.spin_dir mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, target_obj) == 0x64, "JfgB15SquaddieState.target_obj mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, action_a8) == 0xA8, "JfgB15SquaddieState.action_a8 mismatch");
STATIC_ASSERT(offsetof(JfgB15SquaddieState, turret_spin_speed) == 0xAA, "JfgB15SquaddieState.turret_spin_speed mismatch");
#endif

/* Model instance slice referenced by attached zombie flobs. */
typedef struct JfgB15ModelInst {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    s8 anim_dirty;                  /* 0x0A */
    u8 reserved_0B[0x5D];           /* 0x0B..0x67 */
    Vec3f *joint_positions;         /* 0x68 */
} JfgB15ModelInst;

STATIC_ASSERT(offsetof(JfgB15ModelInst, anim_dirty) == 0x0A, "JfgB15ModelInst.anim_dirty mismatch");
STATIC_ASSERT(offsetof(JfgB15ModelInst, joint_positions) == 0x68, "JfgB15ModelInst.joint_positions mismatch");

/* Object hit-physics slice at obj->hit_state (+0x7C). */
typedef struct JfgB15FlobHitState {
    u8 flags_00;                    /* 0x00 */
    u8 reserved_01;                 /* 0x01 */
    u16 impact_flag;                /* 0x02 */
    Vec3f hit_normal;               /* 0x04..0x0F */
    f32 ground_y;                   /* 0x10 */
    f32 speed;                      /* 0x14 */
} JfgB15FlobHitState;

STATIC_ASSERT(offsetof(JfgB15FlobHitState, flags_00) == 0x00, "JfgB15FlobHitState.flags_00 mismatch");
STATIC_ASSERT(offsetof(JfgB15FlobHitState, impact_flag) == 0x02, "JfgB15FlobHitState.impact_flag mismatch");
STATIC_ASSERT(offsetof(JfgB15FlobHitState, hit_normal) == 0x04, "JfgB15FlobHitState.hit_normal mismatch");
STATIC_ASSERT(offsetof(JfgB15FlobHitState, ground_y) == 0x10, "JfgB15FlobHitState.ground_y mismatch");
STATIC_ASSERT(offsetof(JfgB15FlobHitState, speed) == 0x14, "JfgB15FlobHitState.speed mismatch");

/* Zombie flob private state at obj->state_ptr (+0x68). */
typedef struct JfgB15ZombieFlobState {
    JfgB15Object *parent_obj;       /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_04[0x04];           /* 0x04..0x07 */
#endif
    s16 life_timer;                 /* 0x08 */
    u8 hit_type;                    /* 0x0A */
    s8 spin_speed;                  /* 0x0B */
    u8 attached;                    /* 0x0C */
    u8 joint_idx;                   /* 0x0D */
} JfgB15ZombieFlobState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB15ZombieFlobState, life_timer) == 0x08, "JfgB15ZombieFlobState.life_timer mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobState, hit_type) == 0x0A, "JfgB15ZombieFlobState.hit_type mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobState, spin_speed) == 0x0B, "JfgB15ZombieFlobState.spin_speed mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobState, attached) == 0x0C, "JfgB15ZombieFlobState.attached mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobState, joint_idx) == 0x0D, "JfgB15ZombieFlobState.joint_idx mismatch");
#endif

/* Setup descriptor passed to zombieFlobInit. */
typedef struct JfgB15ZombieFlobSetup {
    u8 reserved_00[0x0A];           /* 0x00..0x09 */
    u8 hit_type;                    /* 0x0A */
    u8 duration_ticks;              /* 0x0B */
    s16 rot_x;                      /* 0x0C */
    s16 rot_y;                      /* 0x0E */
    u8 reserved_10[0x04];           /* 0x10..0x13 */
    JfgB15Object *parent_obj;       /* 0x14 */
    u8 joint_idx;                   /* 0x18 */
} JfgB15ZombieFlobSetup;

STATIC_ASSERT(offsetof(JfgB15ZombieFlobSetup, hit_type) == 0x0A, "JfgB15ZombieFlobSetup.hit_type mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobSetup, duration_ticks) == 0x0B, "JfgB15ZombieFlobSetup.duration_ticks mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobSetup, rot_x) == 0x0C, "JfgB15ZombieFlobSetup.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobSetup, rot_y) == 0x0E, "JfgB15ZombieFlobSetup.rot_y mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB15ZombieFlobSetup, parent_obj) == 0x14, "JfgB15ZombieFlobSetup.parent_obj mismatch");
STATIC_ASSERT(offsetof(JfgB15ZombieFlobSetup, joint_idx) == 0x18, "JfgB15ZombieFlobSetup.joint_idx mismatch");
#endif

/* World object layout shared across floater, corkscrew, turret, and zombie flob functions. */
struct JfgB15Object {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    Vec3f vel;                      /* 0x1C..0x27 */
    Vec3f prev_pos;                 /* 0x28..0x33 */
    u8 reserved_34[0x05];           /* 0x34..0x38 */
    u8 alpha;                       /* 0x39 */
    s8 lod_idx;                     /* 0x3A */
    u8 reserved_3B[0x19];           /* 0x3B..0x53 */
    f32 *light_level;               /* 0x54 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_58[0x10];           /* 0x58..0x67 */
#else
    u8 reserved_58[0x08];
#endif
    OpaquePtr state_ptr;            /* 0x68 */
    JfgB15ModelInst **model_insts;  /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x0C];           /* 0x70..0x7B */
#else
    u8 reserved_70[0x04];
#endif
    JfgB15FlobHitState *hit_state;  /* 0x7C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_80[0x04];           /* 0x80..0x83 */
#endif
    s32 action_state_84;            /* 0x84 */
};

STATIC_ASSERT(offsetof(JfgB15Object, pos) == 0x0C, "JfgB15Object.pos mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, vel) == 0x1C, "JfgB15Object.vel mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, prev_pos) == 0x28, "JfgB15Object.prev_pos mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, alpha) == 0x39, "JfgB15Object.alpha mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, lod_idx) == 0x3A, "JfgB15Object.lod_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB15Object, light_level) == 0x54, "JfgB15Object.light_level mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, state_ptr) == 0x68, "JfgB15Object.state_ptr mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, model_insts) == 0x6C, "JfgB15Object.model_insts mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, hit_state) == 0x7C, "JfgB15Object.hit_state mismatch");
STATIC_ASSERT(offsetof(JfgB15Object, action_state_84) == 0x84, "JfgB15Object.action_state_84 mismatch");
#endif

/* Zero-cast ABI helpers. */
static inline u8 *jfgB15GetCpuTexBufA(s32 slot_idx) {
    s32 *slots = &CpuTexSpaceA;
    return (u8 *)(uintptr_t)(u32)slots[slot_idx];
}

static inline u8 *jfgB15GetCpuTexBufB(s32 slot_idx) {
    s32 *slots = &CpuTexSpaceB;
    return (u8 *)(uintptr_t)(u32)slots[slot_idx];
}

static inline const u8 *jfgB15GetFireSeedData(void) {
    const void *raw = &gMod143_fatbobdrawshockwave_data_1;
    return raw;
}

static inline JfgB15Object *jfgB15ObjFromWord(s32 obj_word) {
    return (JfgB15Object *)(uintptr_t)(u32)obj_word;
}

static inline JfgB15BaddyData *jfgB15BaddyFromWord(s32 baddy_word) {
    return (JfgB15BaddyData *)(uintptr_t)(u32)baddy_word;
}

static inline f32 *jfgB15ObjAsF32Ptr(JfgB15Object *obj) {
    void *raw = obj;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B15_H */
