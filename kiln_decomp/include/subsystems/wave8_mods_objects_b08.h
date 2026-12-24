#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B08_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B08_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_enums.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, enums, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_14_ops.c and
 * src/game/modules/objects/mod_objects_15.c (batch wave8_mods_objects_b08).
 */

/* Fish / Fishfood constants. */
#define JFG_FISH_MIN_MP_FREE_PLAYERS        2
#define JFG_FISH_WAVE_COUNT                 3
#define JFG_FISH_WANDER_FLAG_X              0x01
#define JFG_FISH_WANDER_FLAG_Y              0x02
#define JFG_FISH_WANDER_FLAG_Z              0x04
#define JFG_FISH_WANDER_RND_MAX             7
#define JFG_FISH_DIST_ARRIVE_SQ             400.0f
#define JFG_FISH_SPEED_CHASE_PLAYER         3.5f
#define JFG_FISH_SPEED_CHASE_FOOD           1.75f
#define JFG_FISH_SPEED_CHASE_INTEREST       1.0f
#define JFG_FISH_SPEED_WANDER               1.25f
#define JFG_FISH_SPEED_TURN_SLOW            0.75f
#define JFG_FISH_ACCEL_CHASE_PLAYER         0.875f
#define JFG_FISH_TURN_RATE_CHASE            0x05B0
#define JFG_FISH_TURN_RATE_IDLE             0x016C
#define JFG_FISH_TURN_SHIFT_CHASE           2
#define JFG_FISH_TURN_SHIFT_IDLE            4
#define JFG_FISH_ALIGN_THRESHOLD            0x0401
#define JFG_FISH_ROLL_IDLE_OFFSET           0x4000
#define JFG_FISH_ROLL_IDLE_AMP              2048.0f
#define JFG_FISH_ANIM_SPEED_SCALE           0.03125f
#define JFG_FISH_COAST_MAX_VY               1.0f
#define JFG_FISH_FOOD_BITE_VY               (-1.5f)
#define JFG_FISH_FOOD_RAY_HALF_LEN          20.0f
#define JFG_FISH_FOOD_RAY_RADIUS            10.0f
#define JFG_FISH_FOOD_FLAG_WATER            0x01U
#define JFG_FISH_FOOD_FLAG_SUNK             0x02U
#define JFG_FISH_FOOD_ROT_MASK_A            0x0004
#define JFG_FISH_FOOD_ROT_MASK_B            0x0008

/* Flagtarget / Flagtrigger / HitFragment constants. */
#define JFG_FLAG_TARGET_HIT_SIZE            20.0f
#define JFG_FLAG_TARGET_HIT_FLAGS           0x0011U
#define JFG_FLAG_TARGET_SPARK_COUNT         12
#define JFG_FLAG_TARGET_SPARK_TEX_ID        0x14
#define JFG_FLAG_TARGET_SPARK_LIFE          0x0A
#define JFG_FLAG_TARGET_SPARK_ALPHA         0xFFU
#define JFG_FLAG_TARGET_SPARK_COLOR_A       0xFFFF80FFU
#define JFG_FLAG_TARGET_SPARK_COLOR_B       0xFF0000FFU
#define JFG_FLAG_TARGET_SFX_ID              0x01F0U
#define JFG_FLAG_TARGET_MSG_NONE            (-1)

typedef enum JfgFlagTriggerAction {
    JFG_FLAG_TRIG_PAUSE       = 0,
    JFG_FLAG_TRIG_PLAY        = 1,
    JFG_FLAG_TRIG_START_PATH  = 2,
    JFG_FLAG_TRIG_STOP_PATH   = 3,
    JFG_FLAG_TRIG_HOLD_PATH   = 4,
    JFG_FLAG_TRIG_SETUP_GROUP = 5
} JfgFlagTriggerAction;

#define JFG_HITFRAG_HIT_HP                  0x0100
#define JFG_HITFRAG_HIT_SIZE                200.0f
#define JFG_HITFRAG_HIT_FLAGS               0x0011U
#define JFG_HITFRAG_SPIN_MIN                8
#define JFG_HITFRAG_SPIN_MAX                0x10

/* Glass constants and GBI command encodings. */
#define JFG_GLASS_FLAG_DONE                 0x0400
#define JFG_GLASS_FLAG_SHATTER_KEEP         0x01U
#define JFG_GLASS_HIT_FLAG_ACTIVE           0x0001U
#define JFG_GLASS_SHARD_DONE_TICKS          0xB5
#define JFG_GLASS_SHARD_TOTAL_VERTS         0x78
#define JFG_GLASS_SHARD_MAX_BATCH_VERTS     0x18
#define JFG_GLASS_SHARD_MAX_BATCH_TRIS      8
#define JFG_GLASS_SFX_SHATTER               0x00D3U
#define JFG_GLASS_KSEG0_OFFSET              0x80000000U
#define JFG_GLASS_GBI_SETPRIMCOLOR          0xFA000000U
#define JFG_GLASS_GBI_SETENVCOLOR           0xFB000000U
#define JFG_GLASS_GBI_VTX_OP                0x04000000U
#define JFG_GLASS_GBI_TRI_OP                0x05000000U
#define JFG_GLASS_GBI_PANE_VTX_CMD_TAIL     0x0030U
#define JFG_GLASS_GBI_PANE_TRI_CMD          0x05110020U
#define JFG_GLASS_COLOR_WHITE               0xFFFFFFFFU

/* Grub constants. */
#define JFG_GRUB_HIT_RADIUS_SCALE           20.0f
#define JFG_GRUB_HIT_FLAGS                  0x0011U
#define JFG_GRUB_FLASH_TICKS                0x0F
#define JFG_GRUB_ANIM_SPEED_HIT             0.0666999966f
#define JFG_GRUB_ANIM_SPEED_IDLE            0.00999999978f

/* Health pickup constants. */
#define JFG_HEALTH_PICKUP_GEMINI_TYPE       0x00E9
#define JFG_HEALTH_PICKUP_GEMINI_FLAG_BASE  0x2F
#define JFG_HEALTH_PICKUP_DESPAWN_TICKS     0x01E0
#define JFG_HEALTH_PICKUP_FADE_THRESHOLD    0x80
#define JFG_HEALTH_PICKUP_DETECT_RADIUS     250.0f
#define JFG_HEALTH_PICKUP_COLLECT_DIST_SQ   1024.0f
#define JFG_HEALTH_PICKUP_RAY_FLAGS         0x2000
#define JFG_HEALTH_PICKUP_SPRITE_FRAMES     9
#define JFG_HEALTH_PICKUP_SPRITE_RATE       0x0C
#define JFG_HEALTH_PICKUP_ANIM_SPEED        0.00999999978f
#define JFG_HEALTH_PICKUP_MAX_CAPACITY      0x0C
#define JFG_HEALTH_PICKUP_MIN_HP            0x0100
#define JFG_HEALTH_PICKUP_MSG_GEMINI        0x0087
#define JFG_HEALTH_PICKUP_MSG_GEMINI_FULL   0x013F
#define JFG_HEALTH_PICKUP_MSG_BASE          0x0084
#define JFG_HEALTH_PICKUP_SFX_GEMINI        0x01E7
#define JFG_HEALTH_PICKUP_SFX_SMALL         0x0228
#define JFG_HEALTH_PICKUP_SFX_MEDIUM        0x0229
#define JFG_HEALTH_PICKUP_SFX_FULL          0x022A

/* Invincibility pickup constants. */
#define JFG_INVINC_DETECT_RADIUS            40.0f
#define JFG_INVINC_MSG_COLLECTED            0x0089

/* Shared sub-structs across objects in this batch. */
typedef struct JfgPickupHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 reserved_08[0x02];       /* 0x08..0x09 */
    u16 flags_0A;               /* 0x0A */
} JfgPickupHitbox;
STATIC_ASSERT(offsetof(JfgPickupHitbox, hp) == 0x06, "JfgPickupHitbox.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupHitbox, flags_0A) == 0x0A, "JfgPickupHitbox.flags_0A offset mismatch");

typedef struct JfgPickupAttackerObj {
    u8 reserved_00[0x12A];      /* 0x00..0x129 */
    u8 hit_flag;                /* 0x12A */
    u8 reserved_12B[0x05];      /* 0x12B..0x12F */
    s16 damage;                 /* 0x130 */
} JfgPickupAttackerObj;
STATIC_ASSERT(offsetof(JfgPickupAttackerObj, hit_flag) == 0x12A, "JfgPickupAttackerObj.hit_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupAttackerObj, damage) == 0x130, "JfgPickupAttackerObj.damage offset mismatch");

typedef struct JfgGlassSubData {
    u8 reserved_00[0x03];       /* 0x00..0x02 */
    u8 flags_03;                /* 0x03 */
} JfgGlassSubData;
STATIC_ASSERT(offsetof(JfgGlassSubData, flags_03) == 0x03, "JfgGlassSubData.flags_03 offset mismatch");

typedef struct JfgPickupModelBounds {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    f32 y_offset;               /* 0x04 */
    u8 reserved_08[0x04];       /* 0x08..0x0B */
    f32 radius;                 /* 0x0C */
} JfgPickupModelBounds;
STATIC_ASSERT(offsetof(JfgPickupModelBounds, y_offset) == 0x04, "JfgPickupModelBounds.y_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupModelBounds, radius) == 0x0C, "JfgPickupModelBounds.radius offset mismatch");

typedef struct JfgPickupObjDef {
    f32 base_scale;             /* 0x00 */
    u8 reserved_04[0x4C];       /* 0x04..0x4F */
    JfgPickupModelBounds *bounds_50;/* 0x50 */
} JfgPickupObjDef;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPickupObjDef, bounds_50) == 0x50, "JfgPickupObjDef.bounds_50 offset mismatch");
#endif

typedef struct JfgGlassCamRot {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
} JfgGlassCamRot;

typedef struct JfgTargetSparkDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 tex_id;                 /* 0x18 */
    u8 lifetime;                /* 0x1A */
    u8 alpha;                   /* 0x1B */
    u32 color_a;                /* 0x1C */
    u32 color_b;                /* 0x20 */
} JfgTargetSparkDesc;
STATIC_ASSERT(sizeof(JfgTargetSparkDesc) == 0x24, "JfgTargetSparkDesc must be 36 bytes");
STATIC_ASSERT(offsetof(JfgTargetSparkDesc, pos) == 0x08, "JfgTargetSparkDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSparkDesc, tex_id) == 0x18, "JfgTargetSparkDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(JfgTargetSparkDesc, color_b) == 0x20, "JfgTargetSparkDesc.color_b offset mismatch");

typedef struct JfgGlassGfxCmd {
    u32 word0;
    u32 word1;
} JfgGlassGfxCmd;
STATIC_ASSERT(sizeof(JfgGlassGfxCmd) == 0x08, "JfgGlassGfxCmd must be 8 bytes");

/* Fish and fishfood structs. */
typedef struct Wave8ModsObjectsJfgFishFoodState {
    Vec3f spawn_pos;            /* 0x00..0x0B */
    s16 lifetime;               /* 0x0C */
    u8 submerged_flag;          /* 0x0E */
    u8 reserved_0F;             /* 0x0F */
} Wave8ModsObjectsJfgFishFoodState;
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishFoodState, lifetime) == 0x0C, "JfgFishFoodState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishFoodState, submerged_flag) == 0x0E, "JfgFishFoodState.submerged_flag offset mismatch");

typedef struct JfgFishFoodSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 lifetime_sec;           /* 0x0E */
    f32 speed;                  /* 0x10 */
} JfgFishFoodSetup;
STATIC_ASSERT(offsetof(JfgFishFoodSetup, rot_x) == 0x0A, "JfgFishFoodSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFishFoodSetup, lifetime_sec) == 0x0E, "JfgFishFoodSetup.lifetime_sec offset mismatch");
STATIC_ASSERT(offsetof(JfgFishFoodSetup, speed) == 0x10, "JfgFishFoodSetup.speed offset mismatch");

typedef struct JfgFishFoodObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x40];       /* 0x28..0x67 */
    Wave8ModsObjectsJfgFishFoodState *state;    /* 0x68 */
    u8 reserved_6C[0x10];       /* 0x6C..0x7B */
    u8 *flags_7C;               /* 0x7C */
    u8 reserved_80[0x08];       /* 0x80..0x87 */
    s32 health;                 /* 0x88 */
    s32 underwater_flag;        /* 0x8C */
} JfgFishFoodObj;
STATIC_ASSERT(offsetof(JfgFishFoodObj, pos) == 0x0C, "JfgFishFoodObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFishFoodObj, vel) == 0x1C, "JfgFishFoodObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFishFoodObj, state) == 0x68, "JfgFishFoodObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgFishFoodObj, flags_7C) == 0x7C, "JfgFishFoodObj.flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgFishFoodObj, health) == 0x88, "JfgFishFoodObj.health offset mismatch");
STATIC_ASSERT(offsetof(JfgFishFoodObj, underwater_flag) == 0x8C, "JfgFishFoodObj.underwater_flag offset mismatch");
#endif

typedef struct JfgFishTargetObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgFishTargetObj;
STATIC_ASSERT(offsetof(JfgFishTargetObj, pos) == 0x0C, "JfgFishTargetObj.pos offset mismatch");

typedef struct Wave8ModsObjectsJfgFishState {
    s16 wander_dir_flags;           /* 0x00 */
    s16 motionless_flag;            /* 0x02 */
    f32 bounding_radius;            /* 0x04 */
    JfgFishTargetObj *player_target;/* 0x08 */
    JfgFishFoodObj *food_target;    /* 0x0C */
    JfgFishTargetObj *interest_target;/* 0x10 */
    Vec3f home_pos;                 /* 0x14..0x1F */
    Vec3f wander_range;             /* 0x20..0x2B */
    f32 swim_speed;                 /* 0x2C */
    s16 reserved_30;                /* 0x30 */
    s16 wave_phase[JFG_FISH_WAVE_COUNT];/* 0x32..0x37 */
    s16 wave_rate[JFG_FISH_WAVE_COUNT]; /* 0x38..0x3D */
    u8 swim_mode_flag;              /* 0x3E */
    u8 in_water;                    /* 0x3F */
    f32 water_surface_y;            /* 0x40 */
    s16 bite_damage;                /* 0x44 */
    s16 bite_cooldown_init;         /* 0x46 */
    s16 bite_timer;                 /* 0x48 */
    s16 interest_timer;             /* 0x4A */
} Wave8ModsObjectsJfgFishState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, player_target) == 0x08, "JfgFishState.player_target offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, food_target) == 0x0C, "JfgFishState.food_target offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, interest_target) == 0x10, "JfgFishState.interest_target offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, home_pos) == 0x14, "JfgFishState.home_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, wander_range) == 0x20, "JfgFishState.wander_range offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, swim_speed) == 0x2C, "JfgFishState.swim_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, wave_phase) == 0x32, "JfgFishState.wave_phase offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, wave_rate) == 0x38, "JfgFishState.wave_rate offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, swim_mode_flag) == 0x3E, "JfgFishState.swim_mode_flag offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, in_water) == 0x3F, "JfgFishState.in_water offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, water_surface_y) == 0x40, "JfgFishState.water_surface_y offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, bite_damage) == 0x44, "JfgFishState.bite_damage offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, bite_timer) == 0x48, "JfgFishState.bite_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishState, interest_timer) == 0x4A, "JfgFishState.interest_timer offset mismatch");
#endif

typedef struct Wave8ModsObjectsJfgFishObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x40];       /* 0x28..0x67 */
    Wave8ModsObjectsJfgFishState *state;        /* 0x68 */
} Wave8ModsObjectsJfgFishObj;
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishObj, pos) == 0x0C, "JfgFishObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishObj, vel) == 0x1C, "JfgFishObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgFishObj, state) == 0x68, "JfgFishObj.state offset mismatch");
#endif

/* Flagtarget, Flagtrigger, and HitFragment structs. */
typedef struct JfgFlagTargetSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 flag_id;                 /* 0x0A */
    u8 hit_hp;                  /* 0x0B */
    s16 rot_x;                  /* 0x0C */
    s16 rot_y;                  /* 0x0E */
} JfgFlagTargetSetup;
STATIC_ASSERT(offsetof(JfgFlagTargetSetup, flag_id) == 0x0A, "JfgFlagTargetSetup.flag_id offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTargetSetup, hit_hp) == 0x0B, "JfgFlagTargetSetup.hit_hp offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTargetSetup, rot_x) == 0x0C, "JfgFlagTargetSetup.rot_x offset mismatch");

typedef struct JfgFlagTargetObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    u8 reserved_04[0x08];       /* 0x04..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x22];       /* 0x18..0x39 */
    s8 triggered;               /* 0x3A */
    u8 reserved_3B[0x11];       /* 0x3B..0x4B */
    JfgPickupHitbox *hitbox;        /* 0x4C */
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
    JfgPickupAttackerObj *attacker; /* 0x5C */
    u8 reserved_60[0x24];       /* 0x60..0x83 */
    s32 runtime_flags;          /* 0x84 */
    s32 game_flag_id;           /* 0x88 */
} JfgFlagTargetObj;
STATIC_ASSERT(offsetof(JfgFlagTargetObj, pos) == 0x0C, "JfgFlagTargetObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTargetObj, triggered) == 0x3A, "JfgFlagTargetObj.triggered offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlagTargetObj, hitbox) == 0x4C, "JfgFlagTargetObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTargetObj, attacker) == 0x5C, "JfgFlagTargetObj.attacker offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTargetObj, runtime_flags) == 0x84, "JfgFlagTargetObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTargetObj, game_flag_id) == 0x88, "JfgFlagTargetObj.game_flag_id offset mismatch");
#endif

typedef struct JfgFlagTriggerSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 flag_id;                 /* 0x0A */
    u8 path_or_group;           /* 0x0B */
    u8 action;                  /* 0x0C */
    s8 anim_group;              /* 0x0D */
} JfgFlagTriggerSetup;
STATIC_ASSERT(offsetof(JfgFlagTriggerSetup, flag_id) == 0x0A, "JfgFlagTriggerSetup.flag_id offset mismatch");
STATIC_ASSERT(offsetof(JfgFlagTriggerSetup, anim_group) == 0x0D, "JfgFlagTriggerSetup.anim_group offset mismatch");

typedef struct JfgFlagTriggerState {
    s16 flag_id;                /* 0x00 (+0x88 in obj) */
    s16 anim_group;             /* 0x02 (+0x8A in obj) */
    s16 path_or_group;          /* 0x04 (+0x8C in obj) */
    u16 action;                 /* 0x06 (+0x8E in obj) */
} JfgFlagTriggerState;
STATIC_ASSERT(sizeof(JfgFlagTriggerState) == 0x08, "JfgFlagTriggerState must be 8 bytes");

typedef struct JfgFlagTriggerObj {
    u8 reserved_00[0x88];       /* 0x00..0x87 */
    JfgFlagTriggerState trigger;/* 0x88..0x8F */
} JfgFlagTriggerObj;
STATIC_ASSERT(offsetof(JfgFlagTriggerObj, trigger) == 0x88, "JfgFlagTriggerObj.trigger offset mismatch");

typedef struct JfgHitFragSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 life_timer;             /* 0x0E */
    f32 scale_mult;             /* 0x10 */
    f32 speed;                  /* 0x14 */
    f32 gravity;                /* 0x18 */
    s8 frag_type;               /* 0x1C */
    u8 reserved_1D[0x03];       /* 0x1D..0x1F */
    s32 extra_param;            /* 0x20 */
} JfgHitFragSetup;
STATIC_ASSERT(offsetof(JfgHitFragSetup, rot_x) == 0x0A, "JfgHitFragSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragSetup, life_timer) == 0x0E, "JfgHitFragSetup.life_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragSetup, gravity) == 0x18, "JfgHitFragSetup.gravity offset mismatch");
STATIC_ASSERT(offsetof(JfgHitFragSetup, extra_param) == 0x20, "JfgHitFragSetup.extra_param offset mismatch");

typedef struct Wave8ModsObjectsJfgHitFragState {
    f32 gravity;                /* 0x00 */
    s16 life_timer;             /* 0x04 */
    u8 spin_rate;               /* 0x06 */
    u8 alpha;                   /* 0x07 */
    s8 frag_type;               /* 0x08 */
    u8 reserved_09[0x03];       /* 0x09..0x0B */
    s32 extra_param;            /* 0x0C */
} Wave8ModsObjectsJfgHitFragState;
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHitFragState, life_timer) == 0x04, "JfgHitFragState.life_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHitFragState, extra_param) == 0x0C, "JfgHitFragState.extra_param offset mismatch");

typedef struct Wave8ModsObjectsJfgHitFragObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    u8 reserved_04[0x04];       /* 0x04..0x07 */
    f32 scale;                  /* 0x08 */
    u8 reserved_0C[0x10];       /* 0x0C..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x18];       /* 0x28..0x3F */
    JfgPickupObjDef *def_ptr;       /* 0x40 */
    u8 reserved_44[0x08];       /* 0x44..0x4B */
    JfgPickupHitbox *hitbox;        /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    Wave8ModsObjectsJfgHitFragState *state;     /* 0x68 */
} Wave8ModsObjectsJfgHitFragObj;
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHitFragObj, vel) == 0x1C, "JfgHitFragObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHitFragObj, def_ptr) == 0x40, "JfgHitFragObj.def_ptr offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHitFragObj, hitbox) == 0x4C, "JfgHitFragObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHitFragObj, state) == 0x68, "JfgHitFragObj.state offset mismatch");
#endif

/* Glass structs (mod_objects_15.c). */
typedef struct JfgGlassTexHeader {
    u8 width_units;             /* 0x00 */
    u8 height_units;            /* 0x01 */
} JfgGlassTexHeader;

typedef struct Wave8ModsObjectsJfgGlassTri {
    u8 cmd;                     /* 0x00 */
    u8 v0;                      /* 0x01 */
    u8 v1;                      /* 0x02 */
    u8 v2;                      /* 0x03 */
    s16 s0;                     /* 0x04 */
    s16 t0;                     /* 0x06 */
    s16 s1;                     /* 0x08 */
    s16 t1;                     /* 0x0A */
    s16 s2;                     /* 0x0C */
    s16 t2;                     /* 0x0E */
} Wave8ModsObjectsJfgGlassTri;
STATIC_ASSERT(sizeof(Wave8ModsObjectsJfgGlassTri) == 0x10, "JfgGlassTri must be 16 bytes");

typedef struct Wave8ModsObjectsJfgGlassVtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} Wave8ModsObjectsJfgGlassVtx;
STATIC_ASSERT(sizeof(Wave8ModsObjectsJfgGlassVtx) == 0x0A, "JfgGlassVtx must be 10 bytes");

typedef struct Wave8ModsObjectsJfgGlassState {
    JfgGlassTexHeader *texture; /* 0x00 */
    Wave8ModsObjectsJfgGlassTri *pane_tris[2];  /* 0x04, 0x08 */
    Wave8ModsObjectsJfgGlassVtx *pane_verts;    /* 0x0C */
    OpaquePtr shards;           /* 0x10 */
    Wave8ModsObjectsJfgGlassTri *shard_tris;    /* 0x14 */
    Wave8ModsObjectsJfgGlassVtx *shard_verts[2];/* 0x18, 0x1C */
} Wave8ModsObjectsJfgGlassState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassState, pane_tris) == 0x04, "JfgGlassState.pane_tris offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassState, pane_verts) == 0x0C, "JfgGlassState.pane_verts offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassState, shards) == 0x10, "JfgGlassState.shards offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassState, shard_tris) == 0x14, "JfgGlassState.shard_tris offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassState, shard_verts) == 0x18, "JfgGlassState.shard_verts offset mismatch");
#endif

typedef struct Wave8ModsObjectsJfgGlassObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    JfgGlassSubData *sub_data;     /* 0x3C */
    u8 reserved_40[0x0C];       /* 0x40..0x4B */
    JfgPickupHitbox *hitbox;        /* 0x4C */
    u8 reserved_50[0x0C];       /* 0x50..0x5B */
    JfgPickupAttackerObj *attacker; /* 0x5C */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    Wave8ModsObjectsJfgGlassState *state;       /* 0x68 */
    u8 reserved_6C[0x1C];       /* 0x6C..0x87 */
    s32 hp;                     /* 0x88 */
    s32 buf_idx;                /* 0x8C */
} Wave8ModsObjectsJfgGlassObj;
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, pos) == 0x0C, "JfgGlassObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, sub_data) == 0x3C, "JfgGlassObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, hitbox) == 0x4C, "JfgGlassObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, attacker) == 0x5C, "JfgGlassObj.attacker offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, state) == 0x68, "JfgGlassObj.state offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, hp) == 0x88, "JfgGlassObj.hp offset mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGlassObj, buf_idx) == 0x8C, "JfgGlassObj.buf_idx offset mismatch");
#endif

/* Grub structs. */
typedef struct JfgGrubSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 scale_byte;              /* 0x0A */
    u8 hit_hp;                  /* 0x0B */
    u8 bonus_item_id;           /* 0x0C */
    u8 speed_byte;              /* 0x0D */
} JfgGrubSetup;
STATIC_ASSERT(offsetof(JfgGrubSetup, scale_byte) == 0x0A, "JfgGrubSetup.scale_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgGrubSetup, speed_byte) == 0x0D, "JfgGrubSetup.speed_byte offset mismatch");

typedef struct JfgGrubData {
    f32 speed;                  /* 0x00 (+0x88 in obj) */
    s16 prev_hp;                /* 0x04 (+0x8C in obj) */
    s8 hit_flash_timer;         /* 0x06 (+0x8E in obj) */
    u8 bonus_item_id;           /* 0x07 (+0x8F in obj) */
} JfgGrubData;
STATIC_ASSERT(sizeof(JfgGrubData) == 0x08, "JfgGrubData must be 8 bytes");

typedef struct JfgGrubObj {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    JfgPickupHitbox *hitbox;        /* 0x4C */
    u8 reserved_50[0x34];       /* 0x50..0x83 */
    s32 runtime_flags;          /* 0x84 */
    JfgGrubData grub;           /* 0x88..0x8F */
} JfgGrubObj;
STATIC_ASSERT(offsetof(JfgGrubObj, pos) == 0x0C, "JfgGrubObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGrubObj, hitbox) == 0x4C, "JfgGrubObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgGrubObj, runtime_flags) == 0x84, "JfgGrubObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgGrubObj, grub) == 0x88, "JfgGrubObj.grub offset mismatch");
#endif

/* Health pickup structs. */
typedef struct JfgHealthPickupSetup {
    s16 type_id;                /* 0x00 */
    u8 reserved_02;             /* 0x02 */
    u8 flags_03;                /* 0x03 */
    u8 reserved_04[0x06];       /* 0x04..0x09 */
    s8 pickup_kind;             /* 0x0A */
    u8 respawn_sec;             /* 0x0B */
    u8 flag_offset;             /* 0x0C */
} JfgHealthPickupSetup;
STATIC_ASSERT(offsetof(JfgHealthPickupSetup, flags_03) == 0x03, "JfgHealthPickupSetup.flags_03 offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupSetup, pickup_kind) == 0x0A, "JfgHealthPickupSetup.pickup_kind offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupSetup, flag_offset) == 0x0C, "JfgHealthPickupSetup.flag_offset offset mismatch");

typedef struct JfgHealthPickupState {
    Vec3f spawn_pos;            /* 0x00..0x0B */
    u8 track_block;             /* 0x0C */
    u8 respawn_sec;             /* 0x0D */
    s16 respawn_timer;          /* 0x0E */
    s16 despawn_timer;          /* 0x10 */
    s16 pickup_obj_type;        /* 0x12 */
    u8 flag_offset;             /* 0x14 */
} JfgHealthPickupState;
STATIC_ASSERT(offsetof(JfgHealthPickupState, track_block) == 0x0C, "JfgHealthPickupState.track_block offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupState, respawn_timer) == 0x0E, "JfgHealthPickupState.respawn_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupState, despawn_timer) == 0x10, "JfgHealthPickupState.despawn_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupState, pickup_obj_type) == 0x12, "JfgHealthPickupState.pickup_obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupState, flag_offset) == 0x14, "JfgHealthPickupState.flag_offset offset mismatch");

typedef struct JfgHealthPickupObj {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 tex_anim_time;          /* 0x28 */
    u8 reserved_2C[0x02];       /* 0x2C..0x2D */
    s16 track_block;            /* 0x2E */
    u8 reserved_30[0x0A];       /* 0x30..0x39 */
    s8 tex_slot;                /* 0x3A */
    u8 reserved_3B[0x05];       /* 0x3B..0x3F */
    JfgPickupObjDef *def_ptr;       /* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    JfgHealthPickupState *state;/* 0x68 */
    BytePtr *tex_entries;       /* 0x6C */
    u8 reserved_70[0x0C];       /* 0x70..0x7B */
    u8 *flags_7C;               /* 0x7C */
    u8 reserved_80[0x04];       /* 0x80..0x83 */
    s32 runtime_flags;          /* 0x84 */
    s32 pickup_kind;            /* 0x88 */
    s32 fade_alpha;             /* 0x8C */
} JfgHealthPickupObj;
STATIC_ASSERT(offsetof(JfgHealthPickupObj, tex_anim_time) == 0x28, "JfgHealthPickupObj.tex_anim_time offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, track_block) == 0x2E, "JfgHealthPickupObj.track_block offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, tex_slot) == 0x3A, "JfgHealthPickupObj.tex_slot offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHealthPickupObj, def_ptr) == 0x40, "JfgHealthPickupObj.def_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, state) == 0x68, "JfgHealthPickupObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, tex_entries) == 0x6C, "JfgHealthPickupObj.tex_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, flags_7C) == 0x7C, "JfgHealthPickupObj.flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, pickup_kind) == 0x88, "JfgHealthPickupObj.pickup_kind offset mismatch");
STATIC_ASSERT(offsetof(JfgHealthPickupObj, fade_alpha) == 0x8C, "JfgHealthPickupObj.fade_alpha offset mismatch");
#endif

typedef struct JfgPickupCharData {
    s16 reserved_00;            /* 0x00 */
    s16 capacity_tier;          /* 0x02 */
} JfgPickupCharData;
STATIC_ASSERT(offsetof(JfgPickupCharData, capacity_tier) == 0x02, "JfgPickupCharData.capacity_tier offset mismatch");

/* Invincibility pickup & shield structs. */
typedef struct JfgInvincibilitySetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s8 duration_sec;            /* 0x0A */
    s8 respawn_sec;             /* 0x0B */
} JfgInvincibilitySetup;
STATIC_ASSERT(offsetof(JfgInvincibilitySetup, duration_sec) == 0x0A, "JfgInvincibilitySetup.duration_sec offset mismatch");
STATIC_ASSERT(offsetof(JfgInvincibilitySetup, respawn_sec) == 0x0B, "JfgInvincibilitySetup.respawn_sec offset mismatch");

typedef struct JfgInvincibilityObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x70];       /* 0x18..0x87 */
    s16 duration_ticks;         /* 0x88 */
    s16 respawn_ticks;          /* 0x8A */
    s16 respawn_timer;          /* 0x8C */
    s16 active_alpha;           /* 0x8E */
} JfgInvincibilityObj;
STATIC_ASSERT(offsetof(JfgInvincibilityObj, pos) == 0x0C, "JfgInvincibilityObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgInvincibilityObj, duration_ticks) == 0x88, "JfgInvincibilityObj.duration_ticks offset mismatch");
STATIC_ASSERT(offsetof(JfgInvincibilityObj, active_alpha) == 0x8E, "JfgInvincibilityObj.active_alpha offset mismatch");

typedef struct JfgInvincShieldState {
    u8 reserved_00[0x4C2];      /* 0x00..0x4C1 */
    s16 timer;                  /* 0x4C2 */
} JfgInvincShieldState;
STATIC_ASSERT(offsetof(JfgInvincShieldState, timer) == 0x4C2, "JfgInvincShieldState.timer offset mismatch");

typedef struct JfgInvincShieldObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    OpaquePtr sub_data;         /* 0x3C */
    u8 reserved_40[0x28];       /* 0x40..0x67 */
    JfgInvincShieldState *state;/* 0x68 */
} JfgInvincShieldObj;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgInvincShieldObj, sub_data) == 0x3C, "JfgInvincShieldObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(JfgInvincShieldObj, state) == 0x68, "JfgInvincShieldObj.state offset mismatch");
#endif

typedef struct JfgInvincShieldSetup {
    s16 type_id;                /* 0x00 */
    s16 flags_02;               /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    u8 reserved_0A[0x4A];       /* 0x0A..0x53 */
    OpaquePtr owner_player;     /* 0x54 */
} JfgInvincShieldSetup;
STATIC_ASSERT(offsetof(JfgInvincShieldSetup, pos_x) == 0x04, "JfgInvincShieldSetup.pos_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgInvincShieldSetup, owner_player) == 0x54, "JfgInvincShieldSetup.owner_player offset mismatch");
#endif

typedef struct JfgPickupPlayerState {
    s8 char_id;                 /* 0x00 */
    s8 char_mode;               /* 0x01 */
    u8 reserved_02[0x5BA];      /* 0x02..0x5BB */
    JfgInvincShieldObj *shield_obj;/* 0x5BC */
    u8 reserved_5C0[0x08];      /* 0x5C0..0x5C7 */
    s16 invinc_timer;           /* 0x5C8 */
} JfgPickupPlayerState;
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPickupPlayerState, shield_obj) == 0x5BC, "JfgPickupPlayerState.shield_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupPlayerState, invinc_timer) == 0x5C8, "JfgPickupPlayerState.invinc_timer offset mismatch");
#endif

typedef struct JfgPickupPlayerObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    JfgPickupHitbox *hitbox;        /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state;            /* 0x68 */
} JfgPickupPlayerObj;
STATIC_ASSERT(offsetof(JfgPickupPlayerObj, pos) == 0x0C, "JfgPickupPlayerObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPickupPlayerObj, hitbox) == 0x4C, "JfgPickupPlayerObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgPickupPlayerObj, state) == 0x68, "JfgPickupPlayerObj.state offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h and jfg_overlay_globals.h signatures. */

static inline s32 jfgW8F32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 *jfgW8ObjAsF32(OpaquePtr obj) {
    return obj;
}

static inline s32 jfgW8ObjWordAddr(OpaquePtr obj) {
    return (s32)(intptr_t)obj;
}

static inline JfgPickupPlayerObj *jfgW8PlayerFromWord(s32 raw_addr) {
    return (JfgPickupPlayerObj *)(uintptr_t)(u32)raw_addr;
}

static inline s32 jfgW8PlayerHitListWord(JfgPickupPlayerObj **players) {
    return (s32)(intptr_t)(void *)players;
}

static inline s32 jfgW8PlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 pos.x / pos.z. */
    return amSndPlayXYZ(sfx_id, jfgW8F32Bits(pos.x), pos.y, jfgW8F32Bits(pos.z), priority, handle_out);
}

static inline const s16 *jfgW8FlagTargetMsgTable(void) {
    const void *raw = &gMod093_flagtargetinit_data_1;
    return raw;
}

static inline JfgInvincShieldSetup *jfgW8InvincShieldSetup(void) {
    OpaquePtr raw = &gMod107_objdrawinvincibilityshie_data_3;
    return raw;
}

static inline JfgInvincShieldObj *jfgW8SetupInvincShield(JfgInvincShieldSetup *setup) {
    OpaquePtr raw = objSetupObject(&setup->type_id, 1);
    return raw;
}

static inline u32 jfgW8GlassKseg0Addr(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr + JFG_GLASS_KSEG0_OFFSET;
}

static inline void jfgW8EmitGbiCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGlassGfxCmd *cmd = raw;

    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor = (BytePtr)(cmd + 1);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B08_H */
