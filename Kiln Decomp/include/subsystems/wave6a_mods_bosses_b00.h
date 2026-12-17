#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B00_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B00_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_1.c and
 * src/game/modules/bosses/mod_bosses_1_helpers.c (batch wave6a_mods_bosses_b00).
 */

/* Mantis boss lighting constants. */
#define JFG_MANTIS_TICK_RATE_HZ         60.0f
#define JFG_MANTIS_LIGHT_TYPE           0U
#define JFG_MANTIS_LIGHT_FALLOFF        3U
#define JFG_MANTIS_LIGHT_FLAGS          0x41U
#define JFG_MANTIS_LIGHT_RADIUS         100U
#define JFG_MANTIS_LIGHT_ROT_Y_HI       0xC6U
#define JFG_MANTIS_BYTE_MASK            0xFF

/* Boy/Dog boss player control constants. */
#define JFG_BOSS_AIM_TIMER_INIT         0x0F
#define JFG_BOSS_AIM_PITCH_DEADZONE     0x800
#define JFG_BOSS_TILT_STEP_SHIFT        3
#define JFG_BOSS_TILT_TIMER_MAX         0x28
#define JFG_BOSS_VEL_CLAMP_XY           20.0f
#define JFG_BOSS_VEL_CLAMP_Y_MAX        15.0f
#define JFG_BOSS_DEAD_HP_THRESHOLD      0x100
#define JFG_BOSS_INVULN_HP_VALUE        0x2200
#define JFG_BOSS_DEATH_TUNE_ID          0x38U
#define JFG_BOSS_PAUSE_DISABLE_FRAMES   0x0A
#define JFG_BOSS_WEAPON_COOLDOWN_TICKS  0x28
#define JFG_BOSS_QUICK_WEAPON_COUNT     4
#define JFG_BOSS_AIMLOCK_SLOT_COUNT     6
#define JFG_BOSS_DEFORMED_JOINT_COUNT   6
#define JFG_BOSS_Q15_SCALE              32768.0f
#define JFG_BOSS_TILT_SCALE_FLAG        0x4000
#define JFG_BOSS_TILT_END_MARKER        0x1000
#define JFG_BOSS_SHADOW_MAX_HEIGHT      64.0f
#define JFG_BOSS_SHADOW_HEIGHT_PAD      4.0f
#define JFG_BOSS_SHADOW_SCALE           4.0f

#define JFG_BOSS_MOVE_STATE_MASK        0x20U
#define JFG_BOSS_MOVE_STATE_GROUND      0U
#define JFG_BOSS_MOVE_STATE_JUMP        0x23U
#define JFG_BOSS_MOVE_STATE_DEAD        0x2AU

#define JFG_BOSS_STEP_MODE_GROUND       0
#define JFG_BOSS_STEP_MODE_SHIELD_ALT   1
#define JFG_BOSS_STEP_MODE_AIR          3
#define JFG_BOSS_STEP_MODE_DEAD         10

#define JFG_BOSS_FLAG540_GUN_MTX        0x04U
#define JFG_BOSS_FLAG540_CLEAR_SPIN     0xFFCFU
#define JFG_BOSS_FLAG540_CLEAR_GUN      0xFFFBU

#define JFG_BOSS_CHEAT_WEAPONS_COUNT    0x0FU
#define JFG_BOSS_CHEAT_WEAPONS_MASK     0x7FFF

#define JFG_BOSS_JOY_STRAFE_RIGHT       0x01
#define JFG_BOSS_JOY_STRAFE_LEFT        0x02
#define JFG_BOSS_DKEY_CLEAR_AIMLOCKS    0x10

#define JFG_BOSS_STRAFE_MAX_SPEED       3.0f
#define JFG_BOSS_JUMP_IMPULSE_Y         10.0f
#define JFG_BOSS_AIM_SPEED_XY           0x0E38
#define JFG_BOSS_AIM_PITCH_MIN          (-0x2AAA)
#define JFG_BOSS_AIM_PITCH_MAX          0x2AAA
#define JFG_BOSS_FACING_WRAP_HALF       0x8000
#define JFG_BOSS_FACING_WRAP_FULL       0x10000
#define JFG_BOSS_FACING_MAX_STEP        0x2800
#define JFG_BOSS_RECOIL_SIN_SHIFT       12
#define JFG_BOSS_RECOIL_DIV_SHIFT       8

#define JFG_BOSS_SHIELD_SCALE_X         1.0f
#define JFG_BOSS_SHIELD_SCALE_ALT_Y     0.75f
#define JFG_BOSS_SHIELD_SCALE_STD_Y     1.0f
#define JFG_BOSS_SHIELD_TIMER           0x78

#define JFG_BOSS_CHAR_NO_JUMP           7
#define JFG_BOSS_CHAR_SLOT_ALT          6

#define JFG_BOSS_BOY_ANIM_DEAD          0x17
#define JFG_BOSS_BOY_ANIM_THROW_1       0x15
#define JFG_BOSS_BOY_ANIM_THROW_2       0x2E
#define JFG_BOSS_DOG_ANIM_JUMP          5
#define JFG_BOSS_DOG_ANIM_THROW         0x0E
#define JFG_BOSS_DOG_ANIM_DEAD          0x17

#define JFG_BOSS_TILT_CMD_HEAD_PITCH    0x30
#define JFG_BOSS_TILT_CMD_HEAD_YAW      0x32
#define JFG_BOSS_TILT_CMD_ALT_PITCH     0x36
#define JFG_BOSS_TILT_CMD_ALT_YAW       0x38
#define JFG_BOSS_TILT_CMD_STD_PITCH     0x5A
#define JFG_BOSS_TILT_CMD_STD_YAW       0x5C

/* 52-byte lighting/fog keyframe entry starting at gMod039_mantislightinggetfog_data_1. */
typedef struct JfgMantisLightKeyframe {
    f32 track_fade_r;           /* 0x00 */
    f32 track_fade_g;           /* 0x04 */
    f32 track_fade_b;           /* 0x08 */
    f32 fog_r;                  /* 0x0C */
    f32 fog_g;                  /* 0x10 */
    f32 fog_b;                  /* 0x14 */
    f32 fog_near;               /* 0x18 */
    f32 fog_far;                /* 0x1C */
    f32 light_r;                /* 0x20 */
    f32 light_g;                /* 0x24 */
    f32 light_b;                /* 0x28 */
    f32 light_intensity;        /* 0x2C */
    f32 duration;               /* 0x30 (0.0f terminates table) */
} JfgMantisLightKeyframe;

STATIC_ASSERT(sizeof(JfgMantisLightKeyframe) == 0x34, "JfgMantisLightKeyframe must be 52 bytes");
STATIC_ASSERT(offsetof(JfgMantisLightKeyframe, duration) == 0x30, "JfgMantisLightKeyframe.duration offset mismatch");

/* 24-byte object-attached dynamic light descriptor passed to addObjectLight. */
typedef struct JfgMantisLightDesc {
    u8 light_type;              /* 0x00 */
    u8 falloff_mode;            /* 0x01 */
    u8 flags;                   /* 0x02 */
    s8 joint_idx;               /* 0x03 */
    u16 id;                     /* 0x04 */
    s16 offset_x;               /* 0x06 */
    s16 offset_y;               /* 0x08 */
    s16 offset_z;               /* 0x0A */
    u16 radius;                 /* 0x0C */
    u16 cylinder_height;        /* 0x0E */
    u8 r;                       /* 0x10 */
    u8 g;                       /* 0x11 */
    u8 b;                       /* 0x12 */
    u8 intensity;               /* 0x13 */
    s16 colour_cycle_id;        /* 0x14 */
    u8 rot_x_hi;                /* 0x16 */
    u8 rot_y_hi;                /* 0x17 */
} JfgMantisLightDesc;

STATIC_ASSERT(sizeof(JfgMantisLightDesc) == 0x18, "JfgMantisLightDesc must be 24 bytes");

/* Aimlock target entry slice cleared when cancelling lock-ons. */
typedef struct JfgBossAimlockEntry {
    u8 reserved_00[0x93];       /* 0x00..0x92 */
    u8 active_flags[16];        /* 0x93..0xA2 */
} JfgBossAimlockEntry;

STATIC_ASSERT(offsetof(JfgBossAimlockEntry, active_flags) == 0x93, "JfgBossAimlockEntry.active_flags offset mismatch");

/* Model header prefix checked for animated textures. */
typedef struct JfgBossModelHeader {
    u8 reserved_00[0x11];       /* 0x00..0x10 */
    u8 tex_anim_count;          /* 0x11 */
} JfgBossModelHeader;

STATIC_ASSERT(offsetof(JfgBossModelHeader, tex_anim_count) == 0x11, "JfgBossModelHeader.tex_anim_count offset mismatch");

/* Model track bounds prefix holding shadow ceiling height. */
typedef struct JfgBossShadowBounds {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    f32 top_y;                  /* 0x70 */
} JfgBossShadowBounds;

STATIC_ASSERT(offsetof(JfgBossShadowBounds, top_y) == 0x70, "JfgBossShadowBounds.top_y offset mismatch");

/* Per-object model instance state. */
typedef struct JfgBossModelInstance {
    JfgBossModelHeader *model;          /* 0x00 */
    u8 reserved_04[0x06];               /* 0x04..0x09 */
    s8 needs_update;                    /* 0x0A */
    s8 buf_idx;                         /* 0x0B */
    u8 reserved_0C[0x04];               /* 0x0C..0x0F */
    s32 *matrices[2];                   /* 0x10..0x17 */
    u8 reserved_18[0x58];               /* 0x18..0x6F */
    JfgBossShadowBounds *bounds_70;     /* 0x70 */
} JfgBossModelInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossModelInstance, needs_update) == 0x0A, "JfgBossModelInstance.needs_update offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelInstance, buf_idx) == 0x0B, "JfgBossModelInstance.buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelInstance, matrices) == 0x10, "JfgBossModelInstance.matrices offset mismatch");
STATIC_ASSERT(offsetof(JfgBossModelInstance, bounds_70) == 0x70, "JfgBossModelInstance.bounds_70 offset mismatch");
#endif

/* Hitbox slice holding player health. */
typedef struct JfgBossHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
} JfgBossHitbox;

STATIC_ASSERT(offsetof(JfgBossHitbox, hp) == 0x06, "JfgBossHitbox.hp offset mismatch");

/* Shadow descriptor slice holding quantized shadow height. */
typedef struct JfgBossShadow {
    u8 reserved_00[0x0E];       /* 0x00..0x0D */
    s8 height_q;                /* 0x0E */
} JfgBossShadow;

STATIC_ASSERT(offsetof(JfgBossShadow, height_q) == 0x0E, "JfgBossShadow.height_q offset mismatch");

/* Per-character progression state returned by mainGetGameCharacter(). */
typedef struct JfgBossCharState {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 weapon_mask;            /* 0x0A */
    u8 reserved_0C[0x63];       /* 0x0C..0x6E */
    u8 weapon_count_6f;         /* 0x6F */
    u8 current_weapon;          /* 0x70 */
} JfgBossCharState;

STATIC_ASSERT(offsetof(JfgBossCharState, weapon_mask) == 0x0A, "JfgBossCharState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCharState, weapon_count_6f) == 0x6F, "JfgBossCharState.weapon_count_6f offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCharState, current_weapon) == 0x70, "JfgBossCharState.current_weapon offset mismatch");

/* Global game state slice returned by mainGetGame(). */
typedef struct JfgBossGameState {
    u8 reserved_00[0x534];      /* 0x000..0x533 */
    u8 quick_weapons[4];        /* 0x534..0x537 */
} JfgBossGameState;

STATIC_ASSERT(offsetof(JfgBossGameState, quick_weapons) == 0x534, "JfgBossGameState.quick_weapons offset mismatch");

/* Boss/player controller state block stored at actor->ctrl (+0x68). */
typedef struct JfgBossPlayerCtrl {
    s8 player_id;                                       /* 0x00 */
    s8 char_slot;                                       /* 0x01 */
    u8 reserved_02[0x02];                               /* 0x02..0x03 */
    f32 gravity_y_04;                                   /* 0x04 */
    f32 speed_08;                                       /* 0x08 */
    u8 reserved_0C[0x04];                               /* 0x0C..0x0F */
    f32 strafe_speed;                                   /* 0x10 */
    u8 reserved_14[0x64];                               /* 0x14..0x77 */
    f32 gun_mtx_78[16];                                 /* 0x78..0xB7 */
    u8 reserved_B8[0x64];                               /* 0xB8..0x11B */
    s16 facing_yaw;                                     /* 0x11C */
    u8 reserved_11E[0x20];                              /* 0x11E..0x13D */
    s8 platform_yaw_13E;                                       /* 0x13E */
    u8 reserved_13F[0x0B];                              /* 0x13F..0x149 */
    s8 aim_state_14A;                                       /* 0x14A */
    u8 reserved_14B[0x43];                              /* 0x14B..0x18D */
    u8 zoom_disabled;                                   /* 0x18E */
    u8 reserved_18F[0x0D];                              /* 0x18F..0x19B */
    s8 tilt_timer_19c;                                  /* 0x19C */
    u8 reserved_19D[0x0B];                              /* 0x19D..0x1A7 */
    JfgBossAimlockEntry *aimlock_slots[JFG_BOSS_AIMLOCK_SLOT_COUNT]; /* 0x1A8..0x1BF */
    u8 reserved_1C0[0x06];                              /* 0x1C0..0x1C5 */
    s16 target_yaw_1c6;                                 /* 0x1C6 */
    s16 target_pitch_1c8;                               /* 0x1C8 */
    s16 aim_yaw_1ca;                                    /* 0x1CA */
    s16 aim_pitch_1cc;                                  /* 0x1CC */
    s16 aim_reticle_x;                                  /* 0x1CE */
    s16 aim_yaw_1d0;                                    /* 0x1D0 */
    u8 reserved_1D2[0x0A];                              /* 0x1D2..0x1DB */
    s16 head_yaw_1dc;                                   /* 0x1DC */
    s16 head_pitch_1de;                                 /* 0x1DE */
    s16 aim_reticle_y;                                  /* 0x1E0 */
    s16 aim_pitch;                                      /* 0x1E2 */
    u8 reserved_1E4[0x08];                              /* 0x1E4..0x1EB */
    f32 zoom_factor;                                    /* 0x1EC */
    u8 reserved_1F0[0x04];                              /* 0x1F0..0x1F3 */
    s8 aim_timer_1f4;                                   /* 0x1F4 */
    s8 aim_timer_1f5;                                   /* 0x1F5 */
    s8 recoil_timer_1f6;                                /* 0x1F6 */
    s8 recoil_amount_1f7;                               /* 0x1F7 */
    s8 aim_timer_1f8;                                   /* 0x1F8 */
    u8 reserved_1F9[0x47];                              /* 0x1F9..0x23F */
    s16 tilt_list_240[0x17C];                           /* 0x240..0x537 */
    s8 weapon_fire_delay;                               /* 0x538 */
    u8 reserved_539[0x04];                              /* 0x539..0x53C */
    s8 burst_delay_53d;                                 /* 0x53D */
    u8 reserved_53E[0x02];                              /* 0x53E..0x53F */
    u8 flags_540;                                       /* 0x540 */
    u8 reserved_541[0x03];                              /* 0x541..0x543 */
    Vec3f barrel_pos;                                   /* 0x544..0x54F */
    u8 reserved_550[0x18];                              /* 0x550..0x567 */
    u8 move_state;                                      /* 0x568 */
    u8 reserved_569[0x02];                              /* 0x569..0x56A */
    s8 hit_stun_timer_56b;                              /* 0x56B */
    u8 reserved_56C[0x0A];                              /* 0x56C..0x575 */
    s8 turn_anim_state;                                       /* 0x576 */
    s8 weapon_cooldown_577;                             /* 0x577 */
    u8 reserved_578[0x04];                              /* 0x578..0x57B */
    f32 jump_start_y;                                   /* 0x57C */
    u8 reserved_580[0x05];                              /* 0x580..0x584 */
    s8 selected_weapon_585;                             /* 0x585 */
    u8 reserved_586[0x36];                              /* 0x586..0x5BB */
    OpaquePtr shield_obj_5bc;                           /* 0x5BC */
} JfgBossPlayerCtrl;

STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, strafe_speed) == 0x10, "JfgBossPlayerCtrl.strafe_speed mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, gun_mtx_78) == 0x78, "JfgBossPlayerCtrl.gun_mtx_78 mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, facing_yaw) == 0x11C, "JfgBossPlayerCtrl.facing_yaw mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, platform_yaw_13E) == 0x13E, "JfgBossPlayerCtrl.platform_yaw_13E mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, aim_state_14A) == 0x14A, "JfgBossPlayerCtrl.aim_state_14A mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, zoom_disabled) == 0x18E, "JfgBossPlayerCtrl.zoom_disabled mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, tilt_timer_19c) == 0x19C, "JfgBossPlayerCtrl.tilt_timer_19c mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, aimlock_slots) == 0x1A8, "JfgBossPlayerCtrl.aimlock_slots mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, target_yaw_1c6) == 0x1C6, "JfgBossPlayerCtrl.target_yaw_1c6 mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, aim_reticle_x) == 0x1CE, "JfgBossPlayerCtrl.aim_reticle_x mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, head_yaw_1dc) == 0x1DC, "JfgBossPlayerCtrl.head_yaw_1dc mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, aim_pitch) == 0x1E2, "JfgBossPlayerCtrl.aim_pitch mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, zoom_factor) == 0x1EC, "JfgBossPlayerCtrl.zoom_factor mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, tilt_list_240) == 0x240, "JfgBossPlayerCtrl.tilt_list_240 mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, flags_540) == 0x540, "JfgBossPlayerCtrl.flags_540 mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, move_state) == 0x568, "JfgBossPlayerCtrl.move_state mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, weapon_cooldown_577) == 0x577, "JfgBossPlayerCtrl.weapon_cooldown_577 mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, jump_start_y) == 0x57C, "JfgBossPlayerCtrl.jump_start_y mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, selected_weapon_585) == 0x585, "JfgBossPlayerCtrl.selected_weapon_585 mismatch");
STATIC_ASSERT(offsetof(JfgBossPlayerCtrl, shield_obj_5bc) == 0x5BC, "JfgBossPlayerCtrl.shield_obj_5bc mismatch");
#endif

/* Actor object layout passed to boyBossControl / dogBossControl. */
typedef struct JfgBossActorObj {
    Vec3s rot;                          /* 0x00..0x05 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    Vec3f vel;                          /* 0x1C..0x27 */
    f32 anim_time;                      /* 0x28 */
    u8 reserved_2C[0x0E];               /* 0x2C..0x39 */
    s8 model_idx;                       /* 0x3A */
    s8 anim_id;                         /* 0x3B */
    u8 reserved_3C[0x10];               /* 0x3C..0x4B */
    JfgBossHitbox *hitbox;              /* 0x4C */
    JfgBossShadow *shadow;              /* 0x50 */
    OpaquePtr light_state;              /* 0x54 */
    u8 reserved_58[0x10];               /* 0x58..0x67 */
    JfgBossPlayerCtrl *ctrl;            /* 0x68 */
    JfgBossModelInstance **model_slots; /* 0x6C */
    u8 reserved_70[0x14];               /* 0x70..0x83 */
    s32 active_flag_84;                 /* 0x84 */
} JfgBossActorObj;

STATIC_ASSERT(offsetof(JfgBossActorObj, rot) == 0x00, "JfgBossActorObj.rot mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, pos) == 0x0C, "JfgBossActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, vel) == 0x1C, "JfgBossActorObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, anim_time) == 0x28, "JfgBossActorObj.anim_time mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, model_idx) == 0x3A, "JfgBossActorObj.model_idx mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, anim_id) == 0x3B, "JfgBossActorObj.anim_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossActorObj, hitbox) == 0x4C, "JfgBossActorObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, shadow) == 0x50, "JfgBossActorObj.shadow mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, light_state) == 0x54, "JfgBossActorObj.light_state mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, ctrl) == 0x68, "JfgBossActorObj.ctrl mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, model_slots) == 0x6C, "JfgBossActorObj.model_slots mismatch");
STATIC_ASSERT(offsetof(JfgBossActorObj, active_flag_84) == 0x84, "JfgBossActorObj.active_flag_84 mismatch");
#endif

/* Zero-cast ABI helpers for Mantis lighting. */
static inline const JfgMantisLightKeyframe *jfgMantisKeyframes(void) {
    const void *raw = &gMod039_mantislightinggetfog_data_1;
    return raw;
}

static inline OpaquePtr jfgMantisGetLight(void) {
    return (OpaquePtr)(intptr_t)gMod039_mantislightinggetfog_data_2;
}

static inline void jfgMantisSetLight(OpaquePtr light) {
    gMod039_mantislightinggetfog_data_2 = (s32)(intptr_t)light;
}

static inline f32 jfgMantisGetTimer(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod039_mantislightinggetfog_bss_1, sizeof(val));
    return val;
}

static inline void jfgMantisSetTimer(f32 val) {
    memcpy(&gMod039_mantislightinggetfog_bss_1, &val, sizeof(val));
}

/* Zero-cast ABI helpers for Boy/Dog boss control. */
static inline s32 jfgBossObjWord(JfgBossActorObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline const u32 *jfgBossControlModeKeys(void) {
    return (const u32 *)(uintptr_t)controlModeKeys;
}

static inline const u32 *jfgBossQuickWeaponKeys(void) {
    const void *raw = &quickWeaponKey;
    return raw;
}

static inline void jfgBossSelectWeapon(JfgBossActorObj *obj, JfgBossPlayerCtrl *ctrl, s32 weapon_id) {
    controlSelectWeapon((s32)(intptr_t)obj, ctrl, weapon_id);
}

static inline s32 jfgBossSelectQuickWeapon(JfgBossActorObj *obj, JfgBossPlayerCtrl *ctrl, s32 weapon_id) {
    return controlSelectWeapon((s32)(intptr_t)obj, ctrl, weapon_id);
}

static inline void jfgBossSelectNextWeapon(JfgBossActorObj *obj, JfgBossPlayerCtrl *ctrl) {
    controlSelectNextWeapon((s32)(intptr_t)obj, ctrl);
}

static inline void jfgBossSelectPrevWeapon(JfgBossActorObj *obj, JfgBossPlayerCtrl *ctrl) {
    controlSelectPreviousWeapon((s32)(intptr_t)obj, ctrl);
}

static inline s32 jfgBossGetManualAim(
    JfgBossActorObj *obj,
    JfgBossPlayerCtrl *ctrl,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 delta_frames
) {
    return controlGetManualAim(
        (s32)(intptr_t)obj,
        ctrl,
        JFG_BOSS_AIM_SPEED_XY,
        JFG_BOSS_AIM_SPEED_XY,
        JFG_BOSS_AIM_PITCH_MIN,
        JFG_BOSS_AIM_PITCH_MAX,
        out_yaw,
        out_pitch,
        delta_frames
    );
}

static inline void jfgBossAnimModel(JfgBossModelInstance *inst, JfgBossModelHeader *model_hdr, JfgBossActorObj *obj) {
    OpaquePtr inst_opaque = inst;
    modGenAnimMatrices((BytePtr)inst_opaque, model_hdr, obj, 1.0f, 0.0f);
}

static inline s16 *jfgBoyGetTiltCursor(void) {
    return (s16 *)gMod050_boybosscontrol_bss_1;
}

static inline void jfgBoySetTiltCursor(s16 *cursor) {
    gMod050_boybosscontrol_bss_1 = cursor;
}

static inline const s32 *jfgBoyDeformedJointIndices(void) {
    return &gMod050_boybosscontrol_data_1;
}

static inline const f32 *jfgBoyDeformedJointScales(void) {
    const void *raw = &gMod050_boybosscontrol_data_2;
    return raw;
}

/* TODO: game_api.h types boybosscontrol_step_1 arg 2 as s8 instead of f32 (binary passes f32 bitpattern in $a2). */
static inline void jfgBoyCallStep1(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    boybosscontrol_step_1(obj_raw, (s16 *)ctrl_opaque, (s8)delta_frames);
}

static inline void jfgBoyCallStep2(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    boybosscontrol_step_2(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

static inline void jfgBoyCallStep3(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    boybosscontrol_step_3(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

static inline void jfgBoyCallStep6(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, s32 anim_id) {
    OpaquePtr ctrl_opaque = ctrl;
    boybosscontrol_step_6(obj_raw, (s16 *)ctrl_opaque, anim_id, NULL);
}

static inline void jfgBoyCallStep7(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    boybosscontrol_step_7(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

static inline void jfgBoyCallStep8(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    boybosscontrol_step_8(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

static inline s16 *jfgDogGetTiltCursor(void) {
    return (s16 *)gMod051_dogbosscontrol_bss_1;
}

static inline void jfgDogSetTiltCursor(s16 *cursor) {
    gMod051_dogbosscontrol_bss_1 = cursor;
}

/* TODO: jfg_overlay_globals.h omits the f32 constant 0.95f at 4 bytes past gMod051_dogbosscontrol_data_3. */
static inline f32 jfgDogStrafeFrictionBase(void) {
    const f32 *base = &gMod051_dogbosscontrol_data_3;
    return base[1];
}

static inline void jfgDogCallFrozen(JfgBossActorObj *obj, JfgBossPlayerCtrl *ctrl) {
    OpaquePtr ctrl_opaque = ctrl;
    controlFrozen(obj, (BytePtr)ctrl_opaque);
}

/* TODO: game_api.h types dogbosscontrol_step_1 arg 2 as s8 instead of f32 (binary passes f32 bitpattern in $a2). */
static inline void jfgDogCallStep1(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    dogbosscontrol_step_1(obj_raw, (s16 *)ctrl_opaque, (s8)delta_frames);
}

static inline void jfgDogCallStep2(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    dogbosscontrol_step_2(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

static inline void jfgDogCallStep3(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    dogbosscontrol_step_3(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

static inline void jfgDogCallStep7(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, s32 anim_id) {
    OpaquePtr ctrl_opaque = ctrl;
    dogbosscontrol_step_7(obj_raw, (s16 *)ctrl_opaque, anim_id, NULL);
}

static inline void jfgDogCallStep8(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    dogbosscontrol_step_8(obj_raw, ctrl, delta_frames);
}

static inline void jfgDogCallStep9(s16 *obj_raw, JfgBossPlayerCtrl *ctrl, f32 delta_frames) {
    OpaquePtr ctrl_opaque = ctrl;
    dogbosscontrol_step_9(obj_raw, (s16 *)ctrl_opaque, delta_frames);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B00_H */
