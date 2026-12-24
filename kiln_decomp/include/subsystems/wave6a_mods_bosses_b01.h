#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B01_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B01_H

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, ROM lookup tables, and zero-cast ABI adapters for:
 *   - src/game/modules/bosses/mod_bosses_1_ops.c (mod_050_boybosscontrol)
 *   - src/game/modules/bosses/mod_bosses_2.c     (mod_051_dogbosscontrol)
 *   - src/game/modules/bosses/mod_bosses_2_ext.c (mod_067_mantismissilefree)
 * (batch wave6a_mods_bosses_b01).
 */

/* Shared boy/dog boss movement, aiming, and collision constants. */
#define JFG_BOSS_KEY_STRAFE_LEFT        0x0002
#define JFG_BOSS_KEY_STRAFE_RIGHT       0x0001
#define JFG_BOSS_CHAR_STATE_JUMP_LOCK   7U
#define JFG_BOSS_MODE_GROUND            0x20U
#define JFG_BOSS_MODE_AIRBORNE          0x23U
#define JFG_BOSS_MODE_LOCKED            0x2AU
#define JFG_BOSS_NO_ANIM_CHANGE         0x17
#define JFG_BOSS_SIDE_SPEED_MAX         3.0f
#define JFG_BOSS_JUMP_VEL_Y             10.0f
#define JFG_BOSS_AIM_FOV_STEP           ((s16)0x0E38)
#define JFG_BOSS_AIM_PITCH_MIN          (-0x2AAA)
#define JFG_BOSS_AIM_PITCH_MAX          0x2AAA
#define JFG_BOSS_YAW_HALF_TURN          0x8000
#define JFG_BOSS_YAW_FULL_TURN          0x10000
#define JFG_BOSS_YAW_CLAMP_MAX          0x2800
#define JFG_BOSS_HEIGHT_PROBE_RADIUS    0x800
#define JFG_BOSS_FLOOR_SENTINEL         (-32000.0f)
#define JFG_BOSS_FALL_MIN_CLEARANCE     25.0f
#define JFG_BOSS_LAND_WAIT_TICKS        0x0A
#define JFG_BOSS_PAUSE_DISABLE_TICKS    0x0A
#define JFG_BOSS_ANIM_BLEND_STRIDE      0.25f
#define JFG_BOSS_BOB_PHASE_SHIFT        12

/* Boy boss head/aim register command buffer constants (boybosscontrol_step_4). */
#define JFG_BOY_CMD_COUNT               6
#define JFG_BOY_CMD_EYE_PITCH           0x08
#define JFG_BOY_CMD_AIM_YAW             0x12
#define JFG_BOY_CMD_LAG_PITCH           0x3C
#define JFG_BOY_CMD_LAG_YAW             0x3E
#define JFG_BOY_CMD_SLOTS               10

/* Boy boss animation group IDs (mod_050_boybosscontrol). */
typedef enum JfgBoyBossAnimGroup {
    JFG_BOY_ANIM_GROUP_JUMP_LAUNCH = 6,
    JFG_BOY_ANIM_GROUP_STRAFE_L_A  = 9,
    JFG_BOY_ANIM_GROUP_STRAFE_R_A  = 10,
    JFG_BOY_ANIM_GROUP_IDLE_A      = 16,
    JFG_BOY_ANIM_GROUP_ACTION_A    = 21,
    JFG_BOY_ANIM_GROUP_FALL        = 24,
    JFG_BOY_ANIM_GROUP_LAND        = 25,
    JFG_BOY_ANIM_GROUP_IDLE        = 27,
    JFG_BOY_ANIM_GROUP_STRAFE_L    = 31,
    JFG_BOY_ANIM_GROUP_STRAFE_R    = 32,
    JFG_BOY_ANIM_GROUP_ACTION_B    = 46
} JfgBoyBossAnimGroup;

/* Dog boss animation group IDs (mod_051_dogbosscontrol). */
typedef enum JfgDogBossAnimGroup {
    JFG_DOG_ANIM_GROUP_STRAFE      = 0,
    JFG_DOG_ANIM_GROUP_JUMP_LAUNCH = 5,
    JFG_DOG_ANIM_GROUP_ACTION      = 14,
    JFG_DOG_ANIM_GROUP_FALL        = 16,
    JFG_DOG_ANIM_GROUP_LAND        = 17,
    JFG_DOG_ANIM_GROUP_IDLE        = 18
} JfgDogBossAnimGroup;

/* Mantis boss action script command IDs (mod_067_mantismissilefree). */
typedef enum JfgMantisScriptCmd {
    JFG_MANTIS_CMD_LOOP_START      = -19,
    JFG_MANTIS_CMD_IDLE_WAIT       = -18,
    JFG_MANTIS_CMD_ROAR_LAND       = -17,
    JFG_MANTIS_CMD_POSE_19         = -16,
    JFG_MANTIS_CMD_PREP_E_C0_B     = -15,
    JFG_MANTIS_CMD_PREP_E_C0_A     = -14,
    JFG_MANTIS_CMD_SFX_1B7_ANIM_18 = -13,
    JFG_MANTIS_CMD_SFX_1B8_ANIM_17 = -12,
    JFG_MANTIS_CMD_SFX_1B7_ANIM_16 = -11,
    JFG_MANTIS_CMD_ANIM_15         = -10,
    JFG_MANTIS_CMD_PREP_C_C0       = -9,
    JFG_MANTIS_CMD_ANIM_09         = -8,
    JFG_MANTIS_CMD_ANIM_08         = -7,
    JFG_MANTIS_CMD_TIMED_WAIT_02   = -6,
    JFG_MANTIS_CMD_PREP_B_C0_B     = -5,
    JFG_MANTIS_CMD_PREP_B_C0_A     = -4,
    JFG_MANTIS_CMD_ANIM_0F         = -3,
    JFG_MANTIS_CMD_TIMED_IDLE_00   = -2,
    JFG_MANTIS_CMD_LOOP_END        = -1
} JfgMantisScriptCmd;

/* Mantis boss sound, camera shake, and landing shockwave constants. */
#define JFG_MANTIS_SFX_A                    0x1B7U
#define JFG_MANTIS_SFX_B                    0x1B8U
#define JFG_MANTIS_SFX_LAND                 0x1B9U
#define JFG_MANTIS_SFX_PRIORITY             4U
#define JFG_MANTIS_LAND_SHAKE_DIST_MAX      2000.0f
#define JFG_MANTIS_LAND_SHAKE_DIST_NEAR     800.0f
#define JFG_MANTIS_LAND_SHAKE_DIST_SPAN     1200.0f
#define JFG_MANTIS_LAND_SHAKE_MAX_FRAMES    0x14
#define JFG_MANTIS_LAND_SHAKE_AMP           2.0f
#define JFG_MANTIS_LAND_RING_OBJ_TYPE       0x13B
#define JFG_MANTIS_LAND_RING_ROT_Y          (-0x4000)
#define JFG_MANTIS_LAND_RING_ROT_Z          0x2D
#define JFG_MANTIS_FLAG_BIT_C0              0xC0U
#define JFG_MANTIS_TIMER_WAIT_FRAMES        0x78
#define JFG_MANTIS_TIMER_REARM_FRAMES       0x0C
#define JFG_MANTIS_PHASE_SCRIPT_COUNT       16

/* Hitbox record pointed to by boss_obj->hitbox (+0x4C). */
typedef struct Wave6aModsBossesJfgBossHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
} Wave6aModsBossesJfgBossHitbox;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgBossHitbox, hp) == 0x06, "JfgBossHitbox.hp offset mismatch");

/* Arena tether definition block pointed to by tether_obj->def (+0x3C). */
typedef struct JfgBossTetherDef {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    s16 center_x;               /* 0x04 */
    s16 reserved_06;            /* 0x06 */
    s16 center_z;               /* 0x08 */
    s16 reserved_0A;            /* 0x0A */
    u16 max_radius;             /* 0x0C */
} JfgBossTetherDef;

STATIC_ASSERT(offsetof(JfgBossTetherDef, center_x) == 0x04, "JfgBossTetherDef.center_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBossTetherDef, center_z) == 0x08, "JfgBossTetherDef.center_z offset mismatch");
STATIC_ASSERT(offsetof(JfgBossTetherDef, max_radius) == 0x0C, "JfgBossTetherDef.max_radius offset mismatch");

/* Tether anchor object linked from ctrl->tether_obj_FC (+0xFC). */
typedef struct JfgBossTetherObj {
    u8 reserved_00[0x3C];       /* 0x00..0x3B */
    JfgBossTetherDef *def;      /* 0x3C */
} JfgBossTetherObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossTetherObj, def) == 0x3C, "JfgBossTetherObj.def offset mismatch");
#endif

/* Boy/dog boss actor object layout. */
typedef struct JfgBossObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    f32 vel_x;                  /* 0x1C */
    f32 vel_y;                  /* 0x20 */
    f32 vel_z;                  /* 0x24 */
    f32 anim_frame_28;          /* 0x28 */
    u8 reserved_2C[0x0F];       /* 0x2C..0x3A */
    s8 anim_id_3B;              /* 0x3B */
    u8 reserved_3C[0x10];       /* 0x3C..0x4B */
    Wave6aModsBossesJfgBossHitbox *hitbox;      /* 0x4C */
} JfgBossObj;

STATIC_ASSERT(offsetof(JfgBossObj, pos) == 0x0C, "JfgBossObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObj, vel_x) == 0x1C, "JfgBossObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObj, vel_y) == 0x20, "JfgBossObj.vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObj, vel_z) == 0x24, "JfgBossObj.vel_z offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObj, anim_frame_28) == 0x28, "JfgBossObj.anim_frame_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossObj, anim_id_3B) == 0x3B, "JfgBossObj.anim_id_3B offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossObj, hitbox) == 0x4C, "JfgBossObj.hitbox offset mismatch");
#endif

/* Game character state record returned by mainGetGameCharacter. */
typedef struct JfgBossCharObj {
    u8 reserved_00[0x70];       /* 0x00..0x6F */
    u8 state_70;                /* 0x70 */
} JfgBossCharObj;

STATIC_ASSERT(offsetof(JfgBossCharObj, state_70) == 0x70, "JfgBossCharObj.state_70 offset mismatch");

/* Boy/dog boss player controller state block. */
typedef struct JfgBossCtrlState {
    s8 player_id;                   /* 0x000 */
    s8 char_slot;                   /* 0x001 */
    u8 reserved_002[0x0E];          /* 0x002..0x00F */
    f32 side_speed_10;              /* 0x010 */
    u8 reserved_014[0xE8];          /* 0x014..0x0FB */
    JfgBossTetherObj *tether_obj_FC;/* 0x0FC */
    u8 reserved_100[0x1C];          /* 0x100..0x11B */
    s16 aim_yaw_11C;                /* 0x11C */
    u8 reserved_11E[0x20];          /* 0x11E..0x13D */
    u8 turn_mode_13E;               /* 0x13E */
    u8 reserved_13F[0x5D];          /* 0x13F..0x19B */
    s8 sink_timer_19C;              /* 0x19C */
    u8 reserved_19D[0x29];          /* 0x19D..0x1C5 */
    s16 aim_world_yaw_1C6;          /* 0x1C6 */
    s16 aim_world_pitch_1C8;        /* 0x1C8 */
    s16 aim_world_yaw_prev_1CA;     /* 0x1CA */
    s16 aim_world_pitch_prev_1CC;   /* 0x1CC */
    s16 aim_yaw_cur_1CE;            /* 0x1CE */
    s16 aim_pitch_cur_1D0;          /* 0x1D0 */
    u8 reserved_1D2[0x0A];          /* 0x1D2..0x1DB */
    s16 aim_yaw_lag_1DC;            /* 0x1DC */
    s16 aim_pitch_lag_1DE;          /* 0x1DE */
    s16 aim_pitch_smoothed_1E0;     /* 0x1E0 */
    s16 aim_pitch_bias_1E2;         /* 0x1E2 */
    u8 reserved_1E4[0x08];          /* 0x1E4..0x1EB */
    f32 zoom_1EC;                   /* 0x1EC */
    u8 reserved_1F0[0x06];          /* 0x1F0..0x1F5 */
    s8 bob_phase_1F6;               /* 0x1F6 */
    s8 bob_amp_1F7;                 /* 0x1F7 */
    u8 reserved_1F8[0x370];         /* 0x1F8..0x567 */
    u8 weapon_mode_568;             /* 0x568 */
    u8 reserved_569[0x02];          /* 0x569..0x56A */
    s8 jump_wait_56B;               /* 0x56B */
    u8 reserved_56C[0x0A];          /* 0x56C..0x575 */
    s8 turn_timer_576;              /* 0x576 */
    u8 reserved_577[0x05];          /* 0x577..0x57B */
    f32 jump_start_y_57C;           /* 0x57C */
} JfgBossCtrlState;

STATIC_ASSERT(offsetof(JfgBossCtrlState, side_speed_10) == 0x010, "JfgBossCtrlState.side_speed_10 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgBossCtrlState, tether_obj_FC) == 0x0FC, "JfgBossCtrlState.tether_obj_FC offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, aim_yaw_11C) == 0x11C, "JfgBossCtrlState.aim_yaw_11C offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, turn_mode_13E) == 0x13E, "JfgBossCtrlState.turn_mode_13E offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, sink_timer_19C) == 0x19C, "JfgBossCtrlState.sink_timer_19C offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, aim_world_yaw_1C6) == 0x1C6, "JfgBossCtrlState.aim_world_yaw_1C6 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, aim_yaw_lag_1DC) == 0x1DC, "JfgBossCtrlState.aim_yaw_lag_1DC offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, zoom_1EC) == 0x1EC, "JfgBossCtrlState.zoom_1EC offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, bob_phase_1F6) == 0x1F6, "JfgBossCtrlState.bob_phase_1F6 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, weapon_mode_568) == 0x568, "JfgBossCtrlState.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, jump_wait_56B) == 0x56B, "JfgBossCtrlState.jump_wait_56B offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, turn_timer_576) == 0x576, "JfgBossCtrlState.turn_timer_576 offset mismatch");
STATIC_ASSERT(offsetof(JfgBossCtrlState, jump_start_y_57C) == 0x57C, "JfgBossCtrlState.jump_start_y_57C offset mismatch");
#endif

/* 5-byte animation mapping entry used by boy/dog boss animation tables. */
typedef struct JfgBossAnimEntry {
    u8 no_gun;
    u8 with_gun;
    u8 alt_anim;
    u8 pad_03;
    u8 pad_04;
} JfgBossAnimEntry;

STATIC_ASSERT(sizeof(JfgBossAnimEntry) == 5, "JfgBossAnimEntry must be 5 bytes");

/* Mantis boss runtime AI state block (obj->state at +0x68). */
typedef struct JfgMantisState {
    u8 reserved_00;                 /* 0x00 */
    s8 mode_01;                     /* 0x01 */
    s8 skip_cmd_02;                 /* 0x02 */
    u8 reserved_03;                 /* 0x03 */
    const s8 *script_ptr_04;        /* 0x04 */
    u8 script_idx_08;               /* 0x08 */
    u8 reserved_09[2];              /* 0x09..0x0A */
    u8 flags_0B;                    /* 0x0B */
    u8 flags_0C;                    /* 0x0C */
    u8 reserved_0D;                 /* 0x0D */
    u8 flags_0E;                    /* 0x0E */
    s8 timer_0F;                    /* 0x0F */
} JfgMantisState;

STATIC_ASSERT(offsetof(JfgMantisState, mode_01) == 0x01, "JfgMantisState.mode_01 offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, skip_cmd_02) == 0x02, "JfgMantisState.skip_cmd_02 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisState, script_ptr_04) == 0x04, "JfgMantisState.script_ptr_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, script_idx_08) == 0x08, "JfgMantisState.script_idx_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, flags_0B) == 0x0B, "JfgMantisState.flags_0B offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, flags_0C) == 0x0C, "JfgMantisState.flags_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, flags_0E) == 0x0E, "JfgMantisState.flags_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, timer_0F) == 0x0F, "JfgMantisState.timer_0F offset mismatch");
#endif

/* Mantis boss actor object slice. */
typedef struct JfgMantisObj {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x50];           /* 0x18..0x67 */
    JfgMantisState *state;          /* 0x68 */
} JfgMantisObj;

STATIC_ASSERT(offsetof(JfgMantisObj, pos) == 0x0C, "JfgMantisObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisObj, state) == 0x68, "JfgMantisObj.state offset mismatch");
#endif

/* Shockwave ring setup record passed to objSetupObject in mantisLand. */
typedef struct JfgMantisLandSetup {
    s16 type_id;                    /* 0x00 */
    s16 flags_02;                   /* 0x02 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s16 rot_x;                      /* 0x0A */
    s16 rot_y;                      /* 0x0C */
    s16 rot_z;                      /* 0x0E */
    f32 scale;                      /* 0x10 */
} JfgMantisLandSetup;

STATIC_ASSERT(offsetof(JfgMantisLandSetup, pos_x) == 0x04, "JfgMantisLandSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisLandSetup, rot_x) == 0x0A, "JfgMantisLandSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisLandSetup, scale) == 0x10, "JfgMantisLandSetup.scale offset mismatch");

/* Spawned shockwave object slice cleared at +0x3C by mantisLand. */
typedef struct JfgMantisRingObj {
    u8 reserved_00[0x3C];           /* 0x00..0x3B */
    OpaquePtr def_3C;               /* 0x3C */
} JfgMantisRingObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisRingObj, def_3C) == 0x3C, "JfgMantisRingObj.def_3C offset mismatch");
#endif

/* Boy boss animation mapping table (52 entries, mod_050_boybosscontrol .rodata). */
static const JfgBossAnimEntry kBoyBossAnimTable[52] = {
    { 0x00U, 0x1CU, 0x24U, 0x00U, 0x03U },
    { 0x01U, 0x1DU, 0x23U, 0x00U, 0x03U },
    { 0x02U, 0x1EU, 0x22U, 0x00U, 0x03U },
    { 0x03U, 0x1AU, 0x03U, 0x00U, 0x03U },
    { 0x2CU, 0x2CU, 0x04U, 0x01U, 0x01U },
    { 0x05U, 0x05U, 0x05U, 0x00U, 0x00U },
    { 0x06U, 0x06U, 0x06U, 0x00U, 0x00U },
    { 0x07U, 0x07U, 0x07U, 0x00U, 0x00U },
    { 0x08U, 0x08U, 0x08U, 0x00U, 0x03U },
    { 0x09U, 0x1FU, 0x2FU, 0x00U, 0x03U },
    { 0x0AU, 0x20U, 0x30U, 0x00U, 0x03U },
    { 0x0BU, 0x0BU, 0x0BU, 0x02U, 0x04U },
    { 0x0CU, 0x0CU, 0x0CU, 0x01U, 0x01U },
    { 0x0DU, 0x0DU, 0x0DU, 0x02U, 0x04U },
    { 0x0EU, 0x21U, 0x0EU, 0x02U, 0x04U },
    { 0x0FU, 0x0FU, 0x0FU, 0x00U, 0x03U },
    { 0x10U, 0x1BU, 0x2DU, 0x00U, 0x03U },
    { 0x11U, 0x1BU, 0x14U, 0x00U, 0x03U },
    { 0x12U, 0x1BU, 0x12U, 0x00U, 0x03U },
    { 0x10U, 0x1BU, 0x13U, 0x00U, 0x03U },
    { 0x11U, 0x1BU, 0x14U, 0x00U, 0x03U },
    { 0x15U, 0x15U, 0x15U, 0x06U, 0x06U },
    { 0x16U, 0x16U, 0x16U, 0x01U, 0x04U },
    { 0x17U, 0x17U, 0x17U, 0x01U, 0x01U },
    { 0x18U, 0x18U, 0x18U, 0x00U, 0x00U },
    { 0x19U, 0x19U, 0x19U, 0x00U, 0x00U },
    { 0x03U, 0x1AU, 0x03U, 0x00U, 0x03U },
    { 0x10U, 0x1BU, 0x10U, 0x00U, 0x03U },
    { 0x00U, 0x1CU, 0x24U, 0x00U, 0x03U },
    { 0x01U, 0x1DU, 0x23U, 0x00U, 0x03U },
    { 0x02U, 0x1EU, 0x22U, 0x00U, 0x03U },
    { 0x09U, 0x1FU, 0x2FU, 0x00U, 0x03U },
    { 0x0AU, 0x20U, 0x30U, 0x00U, 0x03U },
    { 0x0EU, 0x21U, 0x0EU, 0x02U, 0x04U },
    { 0x02U, 0x1EU, 0x22U, 0x00U, 0x03U },
    { 0x01U, 0x1DU, 0x23U, 0x00U, 0x03U },
    { 0x00U, 0x1CU, 0x24U, 0x00U, 0x03U },
    { 0x25U, 0x25U, 0x25U, 0x00U, 0x03U },
    { 0x26U, 0x26U, 0x26U, 0x00U, 0x03U },
    { 0x27U, 0x27U, 0x27U, 0x00U, 0x03U },
    { 0x28U, 0x28U, 0x28U, 0x05U, 0x05U },
    { 0x29U, 0x29U, 0x29U, 0x05U, 0x05U },
    { 0x2AU, 0x2AU, 0x2AU, 0x05U, 0x05U },
    { 0x2BU, 0x2BU, 0x2BU, 0x00U, 0x00U },
    { 0x2CU, 0x2CU, 0x04U, 0x01U, 0x01U },
    { 0x10U, 0x1BU, 0x2DU, 0x00U, 0x03U },
    { 0x2EU, 0x2EU, 0x2EU, 0x03U, 0x03U },
    { 0x09U, 0x1FU, 0x2FU, 0x00U, 0x03U },
    { 0x0AU, 0x20U, 0x30U, 0x00U, 0x03U },
    { 0x31U, 0x31U, 0x31U, 0x02U, 0x04U },
    { 0x32U, 0x32U, 0x32U, 0x01U, 0x01U },
    { 0x33U, 0x33U, 0x33U, 0x00U, 0x03U }
};

/* Boy boss animation playback speeds (mod_050_boybosscontrol .rodata). */
static const f32 kBoyBossAnimRates[52] = {
    0.015f,  0.009f,  0.0075f, 0.014f,  0.0175f, 0.01f,   0.02f,   0.0175f,
    0.0334f, 0.0115f, 0.0115f, 0.0175f, 0.028f,  0.02f,   0.005f,  0.025f,
    0.005f,  0.005f,  0.005f,  0.005f,  0.005f,  0.017f,  0.005f,  0.01f,
    0.01f,   0.0334f, 0.014f,  0.005f,  0.015f,  0.01f,   0.0075f, 0.0115f,
    0.0115f, 0.06f,   0.0075f, 0.01f,   0.015f,  0.006f,  0.004f,  0.01f,
    0.014f,  0.025f,  0.02f,   0.003f,  0.0175f, 0.005f,  0.017f,  0.0115f,
    0.0115f, 0.0175f, 0.028f,  0.01f
};

/* Dog boss animation mapping table (29 entries, mod_051_dogbosscontrol .rodata). */
static const JfgBossAnimEntry kDogBossAnimTable[29] = {
    { 0x00U, 0x00U, 0x00U, 0x00U, 0x00U },
    { 0x01U, 0x01U, 0x01U, 0x00U, 0x00U },
    { 0x02U, 0x02U, 0x02U, 0x00U, 0x00U },
    { 0x03U, 0x03U, 0x03U, 0x00U, 0x00U },
    { 0x04U, 0x04U, 0x04U, 0x00U, 0x00U },
    { 0x05U, 0x05U, 0x05U, 0x00U, 0x00U },
    { 0x06U, 0x06U, 0x06U, 0x00U, 0x00U },
    { 0x07U, 0x07U, 0x07U, 0x00U, 0x00U },
    { 0x08U, 0x08U, 0x08U, 0x00U, 0x00U },
    { 0x09U, 0x12U, 0x09U, 0x00U, 0x00U },
    { 0x0AU, 0x12U, 0x0AU, 0x00U, 0x00U },
    { 0x0BU, 0x12U, 0x0BU, 0x00U, 0x00U },
    { 0x0CU, 0x12U, 0x0CU, 0x00U, 0x00U },
    { 0x0DU, 0x12U, 0x0DU, 0x00U, 0x00U },
    { 0x0EU, 0x0EU, 0x0EU, 0x00U, 0x00U },
    { 0x0FU, 0x0FU, 0x0FU, 0x00U, 0x00U },
    { 0x10U, 0x10U, 0x10U, 0x00U, 0x00U },
    { 0x11U, 0x11U, 0x11U, 0x00U, 0x00U },
    { 0x09U, 0x12U, 0x09U, 0x00U, 0x00U },
    { 0x13U, 0x13U, 0x13U, 0x00U, 0x00U },
    { 0x14U, 0x14U, 0x14U, 0x00U, 0x00U },
    { 0x15U, 0x15U, 0x15U, 0x00U, 0x00U },
    { 0x16U, 0x16U, 0x16U, 0x00U, 0x00U },
    { 0x17U, 0x17U, 0x17U, 0x00U, 0x00U },
    { 0x18U, 0x18U, 0x18U, 0x00U, 0x00U },
    { 0x19U, 0x19U, 0x19U, 0x00U, 0x00U },
    { 0x1AU, 0x1AU, 0x1AU, 0x00U, 0x00U },
    { 0x1BU, 0x1BU, 0x1BU, 0x00U, 0x00U },
    { 0x1CU, 0x1CU, 0x1CU, 0x00U, 0x00U }
};

/* Dog boss animation playback speeds (mod_051_dogbosscontrol .rodata). */
static const f32 kDogBossAnimRates[53] = {
    0.014f,  0.011f,  0.007f,  0.014f,  0.012f,  0.02f,   0.0167f, 0.01f,
    0.025f,  0.005f,  0.0075f, 0.005f,  0.005f,  0.02f,   0.02f,   0.005f,
    0.01f,   0.0334f, 0.005f,  0.01f,   0.01f,   0.02f,   0.01f,   0.0067f,
    0.015f,  0.0175f, 0.02f,   0.015f,  0.012f,  0.02f,   0.021f,  0.012f,
    0.025f,  0.015f,  0.015f,  0.015f,  0.015f,  0.015f,  0.02f,   0.005f,
    0.02f,   0.025f,  0.015f,  0.022f,  0.012f,  0.017f,  0.01f,   0.0067f,
    0.02f,   0.05f,   0.05f,   0.02f,   0.0067f
};

/* Mantis boss phase action scripts (16 scripts across 8 pair phases, mod_067_mantismissilefree .data). */
static const s8 kMantisPhaseScript0[] = {
    -2, 1, 4, -16, -18, -7, -19, -4, -5, -4, -5, -1
};
static const s8 kMantisPhaseScript1[] = {
    1, 0, -18, -19, 1, -2, 2, -16, 1, -2, 0, -16, -1
};
static const s8 kMantisPhaseScript2[] = {
    -8, -18, -19, 6, -7, -9, -8, 4, -7, -9, -8, 7, -7, -9, -8, 4, -7, -9, -8, -1
};
static const s8 kMantisPhaseScript3[] = {
    1, -18, -19, 0, 1, 2, 1, -1
};
static const s8 kMantisPhaseScript4[] = {
    4, -18, 1, 0, -18, -19, 1, -18, 0, -3, -18, 1, -18, 2, -18, -1
};
static const s8 kMantisPhaseScript5[] = {
    1, -18, 2, 1, -18, -19, 4, -7, -4, -8, -18, 6, -18, 4, -7, -4, -8, -18, 7, -7, -5, -8, -18, -1
};
static const s8 kMantisPhaseScript6[] = {
    -18, -19, 1, -18, 0, -3, -18, 1, -18, 2, -3, -18, -1
};
static const s8 kMantisPhaseScript7[] = {
    -18, -19, 4, -7, -9, -8, -18, 6, -7, -9, -8, -18, 4, -7, -9, -8, -18, 7, -7, -9, -8, -18, -1
};
static const s8 kMantisPhaseScript8[] = {
    1, -18, 2, 1, -18, -19, 4, -7, -14, -15, -8, -18, 6, -7, -14, -8, -18, 4, -7, -15, -14, -8, -18, 7, -7, -15, -8, -18, -1
};
static const s8 kMantisPhaseScript9[] = {
    4, -18, 1, 0, -18, -19, 1, -3, -18, 4, -16, -18, 1, -3, -18, 4, -16, -18, -1
};
static const s8 kMantisPhaseScript10[] = {
    4, -18, 1, 0, -18, 1, -19, -2, -1
};
static const s8 kMantisPhaseScript11[] = {
    1, -18, 2, 1, -18, -19, 4, -7, -15, -8, 6, -7, -14, -15, -8, 4, -7, -14, -8, 7, -7, -15, -14, -8, -1
};
static const s8 kMantisPhaseScript12[] = {
    1, -18, -19, 4, -10, -18, -18, 7, -18, -10, -18, -1
};
static const s8 kMantisPhaseScript13[] = {
    4, -18, -19, 6, -18, -10, -18, 4, -10, -18, -18, -1
};
static const s8 kMantisPhaseScript14[] = {
    -19, 4, -10, -1
};

static const s8 * const kMantisPhaseScripts[JFG_MANTIS_PHASE_SCRIPT_COUNT] = {
    kMantisPhaseScript0,
    kMantisPhaseScript1,
    kMantisPhaseScript2,
    kMantisPhaseScript3,
    kMantisPhaseScript4,
    kMantisPhaseScript5,
    kMantisPhaseScript6,
    kMantisPhaseScript7,
    kMantisPhaseScript8,
    kMantisPhaseScript9,
    kMantisPhaseScript10,
    kMantisPhaseScript11,
    kMantisPhaseScript12,
    kMantisPhaseScript13,
    kMantisPhaseScript14,
    kMantisPhaseScript14
};

/* Zero-cast inline ABI adapters bridging game_api.h signatures. */

static inline JfgBossObj *jfgBossObjFromS16(s16 *obj_raw) {
    return (JfgBossObj *)(void *)obj_raw;
}

static inline JfgBossCtrlState *jfgBossCtrlFromS16(s16 *ctrl_raw) {
    return (JfgBossCtrlState *)(void *)ctrl_raw;
}

static inline s32 jfgBossObjToS32(const JfgBossObj *obj) {
    return (s32)(intptr_t)obj;
}

static inline BytePtr jfgBossCtrlToBytePtr(s16 *ctrl_raw) {
    return (BytePtr)(void *)ctrl_raw;
}

static inline s16 *jfgBossCtrlToS16Ptr(OpaquePtr ctrl_raw) {
    return (s16 *)ctrl_raw;
}

static inline f32 jfgBossF32FromBits(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s32 jfgBossF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

/* TODO: game_api.h types boybosscontrol_step_1 arg 2 as s8 instead of f32 dt_frames. */
static inline f32 jfgBossDtFromS8(s8 dt_raw) {
    return jfgBossF32FromBits((u32)(s32)dt_raw);
}

static inline const s32 *jfgBossKeysPtr(u32 addr) {
    return (const s32 *)(uintptr_t)addr;
}

/* TODO: gMod050_boybosscontrol_data_5 is f32[2] in .data (accel, side damping); split in symbol_addrs.txt. */
static inline f32 jfgBoyBossSideDamping(void) {
    return *(&gMod050_boybosscontrol_data_5 + 1);
}

static inline s16 *jfgBoyBossCmdCursorGet(void) {
    return (s16 *)gMod050_boybosscontrol_bss_1;
}

static inline void jfgBoyBossCmdCursorSet(s16 *next_ptr) {
    gMod050_boybosscontrol_bss_1 = (OpaquePtr)next_ptr;
}

/* TODO: game_api.h types boybosscontrol_step_5 / dogbosscontrol_step_6 return as s16 * instead of s32. */
static inline s16 *jfgBossAnimIdToS16Ptr(s32 anim_id) {
    return (s16 *)(intptr_t)anim_id;
}

static inline s32 jfgBossS16PtrToAnimId(s16 *val) {
    return (s32)(intptr_t)val;
}

/* TODO: game_api.h types boybosscontrol_step_6 / dogbosscontrol_step_7 arg 3 as s16 * instead of f32. */
static inline f32 jfgBossF32FromS16Ptr(s16 *val) {
    u32 bits = (u32)(uintptr_t)val;
    return jfgBossF32FromBits(bits);
}

static inline s16 *jfgBossF32ToS16Ptr(f32 val) {
    u32 bits = (u32)jfgBossF32ToS32Bits(val);
    return (s16 *)(uintptr_t)bits;
}

static inline s32 jfgBossStep5AnimGroup(OpaquePtr ctrl_raw) {
    return jfgBossS16PtrToAnimId(boybosscontrol_step_5(ctrl_raw));
}

static inline s32 jfgBossStep6AnimGroup(OpaquePtr ctrl_raw) {
    return jfgBossS16PtrToAnimId(dogbosscontrol_step_6(ctrl_raw));
}

static inline f32 jfgBossQueryFloorHeight(BytePtr heights_raw, s32 count, f32 check_y) {
    const f32 * const *height_ptrs;
    s32 idx;

    if (count == 0) {
        return JFG_BOSS_FLOOR_SENTINEL;
    }

    height_ptrs = (const f32 * const *)(const void *)heights_raw;
    idx = 0;
    while (idx < count) {
        if (*height_ptrs[idx] < check_y) {
            break;
        }
        idx++;
    }
    if (idx >= count) {
        idx = count - 1;
    }
    return *height_ptrs[idx];
}

/* Shared boy/dog boss horizontal integration, tether clamp, and floor clearance query. */
static inline s32 jfgBossStepPhysicsAndFloor(
    JfgBossObj *obj,
    JfgBossCtrlState *ctrl,
    f32 dt_frames,
    f32 floor_probe_offset,
    f32 *out_height_above_floor
) {
    f32 check_y = obj->pos.y + floor_probe_offset;
    JfgBossTetherObj *tether;
    BytePtr hit_heights = NULL;
    BytePtr track_heights = NULL;
    s32 hit_count;
    s32 track_count;
    f32 track_y;
    f32 hit_y;
    f32 floor_y;

    obj->vel_x = Cosf((s32)ctrl->aim_yaw_11C) * ctrl->side_speed_10;
    obj->vel_y -= controlchr_gravity * dt_frames;
    obj->vel_z = Sinf((u32)(s32)ctrl->aim_yaw_11C) * -ctrl->side_speed_10;
    objMoveXYZ(obj, obj->vel_x * dt_frames, obj->vel_y * dt_frames, obj->vel_z * dt_frames);

    tether = ctrl->tether_obj_FC;
    if (tether != NULL) {
        JfgBossTetherDef *def = tether->def;
        f32 dx = (f32)def->center_x - obj->pos.x;
        f32 dz = (f32)def->center_z - obj->pos.z;
        f32 max_radius = (f32)(u32)def->max_radius;
        f32 dist = sqrtf((dx * dx) + (dz * dz));

        if ((max_radius < dist) && (dist > 0.0f)) {
            f32 pull = (dist / max_radius) - 1.0f;
            objMoveXYZ(obj, dx * pull, 0.0f, dz * pull);
        }
    }

    hit_count = hitGetHeights(obj->pos.x, obj->pos.z, JFG_BOSS_HEIGHT_PROBE_RADIUS, &hit_heights);
    track_count = trackGetHeights(obj->pos.x, obj->pos.z, JFG_BOSS_HEIGHT_PROBE_RADIUS, &track_heights);
    if ((track_count == 0) && (hit_count == 0)) {
        return FALSE;
    }

    track_y = jfgBossQueryFloorHeight(track_heights, track_count, check_y);
    hit_y = jfgBossQueryFloorHeight(hit_heights, hit_count, check_y);
    floor_y = (track_y < hit_y) ? hit_y : track_y;
    *out_height_above_floor = obj->pos.y - floor_y;
    return TRUE;
}

static inline JfgMantisObj *jfgMantisObjFromS16(s16 *obj_raw) {
    return (JfgMantisObj *)(void *)obj_raw;
}

static inline JfgMantisObj *jfgMantisObjFromOpaque(OpaquePtr obj_raw) {
    return (JfgMantisObj *)obj_raw;
}

/* TODO: gMod067_mantismissilefree_data_4 is OpaquePtr[2] boss object pair in .data; split in symbol_addrs.txt. */
static inline JfgMantisObj *jfgMantisGetPairObj(s32 slot_idx) {
    OpaquePtr const *pair_objs = (OpaquePtr const *)(const void *)&gMod067_mantismissilefree_data_4;
    return (JfgMantisObj *)pair_objs[slot_idx];
}

/* TODO: game_api.h types mantismissilefree_step_3 arg 2 as s16 * instead of s32 cmd_id. */
static inline s16 *jfgMantisCmdToS16Ptr(s32 cmd_id) {
    return (s16 *)(intptr_t)cmd_id;
}

static inline s32 jfgMantisCmdFromS16Ptr(s16 *cmd_raw) {
    return (s32)(intptr_t)cmd_raw;
}

/* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 pos.x / pos.z. */
static inline s32 jfgMantisPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgBossF32ToS32Bits(pos.x), pos.y, jfgBossF32ToS32Bits(pos.z), priority, handle_out);
}

static inline JfgMantisRingObj *jfgMantisSetupObject(JfgMantisLandSetup *setup, s32 flag) {
    return (JfgMantisRingObj *)(void *)objSetupObject((s16 *)(void *)setup, flag);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B01_H */
