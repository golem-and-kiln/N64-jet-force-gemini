#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B02_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, lookup tables, and zero-cast ABI adapters for
 * src/game/modules/bosses/mod_bosses_2_helpers.c and
 * src/game/modules/bosses/mod_bosses_2_ops.c (batch wave6a_mods_bosses_b02).
 *
 * TODO (shared header / symbol_addrs.txt notes):
 * - girlbosscontrol_step_1's 3rd arg in game_api.h is s8, whereas N64 ABI passes f32 dt in $a2.
 * - girlbosscontrol_step_5 returns s32 action ID (0x1C/0x20/0x21), typed as s16 * in game_api.h.
 * - girlbosscontrol_step_6's 4th arg in game_api.h is s16 *, whereas N64 ABI passes f32 start_frame.
 * - 0x8109D294 (0.95f) sits between gMod052_girlbosscontrol_data_5 and _data_6 (unsplit in symbol_addrs.txt).
 * - 0x8109CD68 (53x5 u8 anim table), 0x8109CE74 (53xf32 anim speeds), 0x810B8308 (Mantis anim table),
 *   and 0x810B8458 (8x8 s8 Mantis jump transition matrix) are unnamed overlay tables in symbol_addrs.txt.
 */

/* Player controller movement states (ctrl->move_state). */
#define JFG_GIRL_STATE_GROUND          0x20U
#define JFG_GIRL_STATE_AIR             0x23U
#define JFG_GIRL_STATE_DEAD            0x2AU
#define JFG_GIRL_STATE_MASK            (~0x20)

/* GirlBoss action IDs passed to girlbosscontrol_step_6. */
#define JFG_GIRL_ACT_JUMP              6
#define JFG_GIRL_ACT_DEATH             0x18
#define JFG_GIRL_ACT_FALL              0x19
#define JFG_GIRL_ACT_LAND              0x1A
#define JFG_GIRL_ACT_IDLE              0x1C
#define JFG_GIRL_ACT_STRAFE_LEFT       0x20
#define JFG_GIRL_ACT_STRAFE_RIGHT      0x21
#define JFG_GIRL_ACT_THROW_A           0x16
#define JFG_GIRL_ACT_THROW_B           0x31

/* Controller input masks & limits. */
#define JFG_GIRL_KEY_STRAFE_RIGHT      0x01
#define JFG_GIRL_KEY_STRAFE_LEFT       0x02
#define JFG_GIRL_KEY_CLEAR_LOCKS       0x10

#define JFG_GIRL_STRAFE_MAX            3.0f
#define JFG_GIRL_VEL_XZ_LIMIT          20.0f
#define JFG_GIRL_VEL_Y_MIN             (-20.0f)
#define JFG_GIRL_VEL_Y_MAX             15.0f
#define JFG_GIRL_PITCH_TILT_THRESH     0x800
#define JFG_GIRL_TILT_TIMER_MAX        0x28
#define JFG_GIRL_HP_MIN_ALIVE          0x100
#define JFG_GIRL_HP_INVULN             0x2200
#define JFG_GIRL_TUNE_DEATH            0x38U

#define JFG_GIRL_WEAPON_SNIPER         7U
#define JFG_GIRL_WEAPONS_ALL_COUNT     0x0FU
#define JFG_GIRL_WEAPONS_ALL_MASK      0x7FFF

#define JFG_GIRL_AIM_H_RANGE           0xE38
#define JFG_GIRL_AIM_V_MIN             (-0x2AAA)
#define JFG_GIRL_AIM_V_MAX             0x2AAA
#define JFG_GIRL_YAW_HALF_TURN         0x8000
#define JFG_GIRL_YAW_FULL_TURN         0x10000
#define JFG_GIRL_YAW_DELTA_MAX         0x2800

#define JFG_GIRL_SHIELD_DUR_TICKS      0x78
#define JFG_GIRL_DEFORM_PART_COUNT     6
#define JFG_GIRL_AIM_LOCK_COUNT        6
#define JFG_GIRL_QUICK_WEAPON_COUNT    4
#define JFG_GIRL_HEIGHT_QUERY_RADIUS   0x800
#define JFG_GIRL_NO_FLOOR_Y            (-32000.0f)
#define JFG_GIRL_FALL_HEIGHT_THRESH    25.0f
#define JFG_GIRL_LIGHT_MAX_DIFF        64.0f

#define JFG_GIRL_TILT_CMD_END          0x1000
#define JFG_GIRL_TILT_CMD_SCALE_BIT    0x4000

/* Mantis jump constants. */
#define JFG_MANTIS_NODE_OBJ_TYPE       0x68
#define JFG_MANTIS_DEFAULT_ACTION      2
#define JFG_MANTIS_NODE_COUNT          8
#define JFG_MANTIS_ANIM_COUNT          24

/* GirlBoss animation lookup entry (mod_052 .rodata at 0x8109CD68). */
typedef struct JfgGirlBossAnimRow {
    u8 unarmed_anim;
    u8 armed_anim;
    u8 heavy_anim;
    u8 col3;
    u8 col4;
} JfgGirlBossAnimRow;

STATIC_ASSERT(sizeof(JfgGirlBossAnimRow) == 5, "JfgGirlBossAnimRow must be 5 bytes");

static const JfgGirlBossAnimRow sGirlBossAnimTable[53] = {
    { 0, 29, 38, 0, 3 },  { 1, 30, 39, 0, 3 },  { 2, 31, 40, 0, 3 },  { 3, 27, 41, 0, 3 },
    { 4, 4, 4, 1, 1 },    { 5, 5, 5, 0, 0 },    { 6, 6, 6, 0, 0 },    { 7, 7, 7, 0, 0 },
    { 8, 8, 8, 0, 3 },    { 9, 32, 42, 0, 3 },  { 10, 33, 43, 0, 3 }, { 11, 11, 11, 2, 4 },
    { 12, 12, 12, 1, 1 }, { 13, 13, 13, 2, 4 }, { 14, 34, 14, 2, 4 }, { 15, 15, 15, 0, 3 },
    { 16, 28, 16, 0, 3 }, { 17, 28, 17, 0, 3 }, { 16, 28, 18, 0, 3 }, { 16, 28, 16, 0, 3 },
    { 17, 28, 17, 0, 3 }, { 16, 28, 16, 0, 3 }, { 22, 22, 22, 8, 8 }, { 23, 23, 23, 1, 1 },
    { 24, 24, 24, 1, 1 }, { 25, 25, 25, 0, 0 }, { 26, 26, 26, 0, 0 }, { 3, 27, 41, 0, 3 },
    { 16, 28, 21, 0, 3 }, { 0, 29, 38, 0, 3 },  { 1, 30, 39, 0, 3 },  { 2, 31, 40, 0, 3 },
    { 9, 32, 42, 0, 3 },  { 10, 33, 43, 0, 3 }, { 14, 34, 14, 2, 4 }, { 35, 35, 35, 5, 5 },
    { 36, 36, 36, 5, 5 }, { 37, 37, 37, 5, 5 }, { 0, 29, 38, 0, 3 },  { 1, 30, 39, 0, 3 },
    { 2, 31, 40, 0, 3 },  { 3, 27, 41, 0, 3 },  { 9, 32, 42, 0, 3 },  { 10, 33, 43, 0, 3 },
    { 44, 44, 44, 7, 7 }, { 45, 45, 45, 6, 6 }, { 46, 46, 46, 0, 3 }, { 47, 47, 47, 0, 0 },
    { 48, 48, 48, 0, 0 }, { 49, 49, 49, 3, 3 }, { 50, 50, 50, 2, 4 }, { 51, 51, 51, 1, 1 },
    { 52, 52, 52, 6, 6 },
};

/* GirlBoss animation playback rates (mod_052 .rodata at 0x8109CE74). */
static const f32 sGirlBossAnimSpeeds[53] = {
    0.014f,  0.011f,  0.008f,  0.014f, 0.014f, 0.012f, 0.020f,  0.015f,
    0.0334f, 0.0115f, 0.0115f, 0.020f, 0.028f, 0.020f, 0.005f,  0.025f,
    0.005f,  0.0075f, 0.005f,  0.005f, 0.005f, 0.005f, 0.0175f, 0.005f,
    0.010f,  0.010f,  0.0334f, 0.014f, 0.005f, 0.014f, 0.011f,  0.0085f,
    0.0115f, 0.0115f, 0.005f,  0.014f, 0.035f, 0.020f, 0.014f,  0.011f,
    0.0085f, 0.014f,  0.0115f, 0.0115f, 0.006f, 0.006f, 0.010f, 0.010f,
    0.003f,  0.020f,  0.020f,  0.028f, 0.006f,
};

/* Mantis jump animation IDs (mod_067 .data at 0x810B8308, stride 8 bytes). */
static const s32 sMantisAnimIds[JFG_MANTIS_ANIM_COUNT] = {
    0,  15, 16, 17, 18, 19, 18, 19,
    18, 19, 10, 11,  2,  8,  9, 20,
    21, 22, 23, 24, 13, 14, 25,  7,
};

/* Mantis jump transition action table (mod_067 .data at 0x810B8458, [prev_node][target_node]). */
static const s8 sMantisJumpTransitionTable[JFG_MANTIS_NODE_COUNT][JFG_MANTIS_NODE_COUNT] = {
    {  2,  6, -1,  2, -1, -1, -1, -1 },
    {  7,  2,  6,  2,  2,  2, -1, -1 },
    { -1,  7,  2, -1, -1,  2, -1, -1 },
    {  3,  3, -1,  2,  8,  4,  2, -1 },
    { -1,  3, -1,  9,  2,  8,  5,  4 },
    { -1,  3,  3,  5,  9,  2, -1,  2 },
    { -1, -1, -1,  3,  4, -1,  2,  4 },
    { -1, -1, -1, -1,  5,  3,  5,  2 },
};

/* Hitbox record referenced at obj->hitbox (+0x4C). */
typedef struct JfgGirlBossHitbox {
    u8 reserved_00[6];          /* TODO: verify hitbox header bytes 0x00..0x05 */
    s16 hp;                     /* 0x06 */
} JfgGirlBossHitbox;
STATIC_ASSERT(offsetof(JfgGirlBossHitbox, hp) == 0x06, "JfgGirlBossHitbox.hp offset mismatch");

/* Shadow descriptor referenced at obj->shadow (+0x50). */
typedef struct JfgGirlBossShadow {
    u8 reserved_00[0x0E];       /* TODO: verify shadow bytes 0x00..0x0D */
    s8 alpha;                   /* 0x0E */
} JfgGirlBossShadow;
STATIC_ASSERT(offsetof(JfgGirlBossShadow, alpha) == 0x0E, "JfgGirlBossShadow.alpha offset mismatch");

/* Animation model definition referenced by JfgGirlBossAnimInst::def (+0x00). */
typedef struct JfgGirlBossAnimDef {
    u8 reserved_00[0x11];       /* TODO: verify anim def bytes 0x00..0x10 */
    u8 tex_anim_count;          /* 0x11 */
} JfgGirlBossAnimDef;
STATIC_ASSERT(offsetof(JfgGirlBossAnimDef, tex_anim_count) == 0x11, "JfgGirlBossAnimDef.tex_anim_count offset mismatch");

/* Camera/ground reference attached to anim_inst->cam_target (+0x70). */
typedef struct JfgGirlBossAnimCamTarget {
    u8 reserved_00[0x70];       /* TODO: verify target bytes 0x00..0x6F */
    f32 ground_y;               /* 0x70 */
} JfgGirlBossAnimCamTarget;
STATIC_ASSERT(offsetof(JfgGirlBossAnimCamTarget, ground_y) == 0x70, "JfgGirlBossAnimCamTarget.ground_y offset mismatch");

/* Sub-object animation instance at obj->subobj_list[obj->subobj_idx]. */
typedef struct JfgGirlBossAnimInst {
    JfgGirlBossAnimDef *def;            /* 0x00 */
    u8 reserved_04[6];                  /* TODO: verify anim inst bytes 0x04..0x09 */
    s8 dirty;                           /* 0x0A */
    s8 light_idx;                       /* 0x0B */
    u8 reserved_0C[4];                  /* TODO: verify anim inst bytes 0x0C..0x0F */
    s32 *light_tables[24];              /* 0x10..0x6F */
    JfgGirlBossAnimCamTarget *cam_target; /* 0x70 */
} JfgGirlBossAnimInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlBossAnimInst, dirty) == 0x0A, "JfgGirlBossAnimInst.dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossAnimInst, light_idx) == 0x0B, "JfgGirlBossAnimInst.light_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossAnimInst, light_tables) == 0x10, "JfgGirlBossAnimInst.light_tables offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossAnimInst, cam_target) == 0x70, "JfgGirlBossAnimInst.cam_target offset mismatch");
#endif

/* Tether boundary setup referenced by tether_obj->setup (+0x3C). */
typedef struct JfgGirlBossTetherSetup {
    u8 reserved_00[4];          /* TODO: verify setup bytes 0x00..0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 reserved_0A;            /* TODO: verify setup bytes 0x0A..0x0B */
    u16 max_radius;             /* 0x0C */
} JfgGirlBossTetherSetup;
STATIC_ASSERT(offsetof(JfgGirlBossTetherSetup, pos_x) == 0x04, "JfgGirlBossTetherSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossTetherSetup, pos_z) == 0x08, "JfgGirlBossTetherSetup.pos_z offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossTetherSetup, max_radius) == 0x0C, "JfgGirlBossTetherSetup.max_radius offset mismatch");

/* Tether object referenced by ctrl->tether_obj (+0xFC). */
typedef struct JfgGirlBossTetherObj {
    u8 reserved_00[0x3C];       /* TODO: verify object header bytes 0x00..0x3B */
    JfgGirlBossTetherSetup *setup; /* 0x3C */
} JfgGirlBossTetherObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlBossTetherObj, setup) == 0x3C, "JfgGirlBossTetherObj.setup offset mismatch");
#endif

/* Aim-lock target actor slice holding per-player lock flags at +0x93. */
typedef struct JfgGirlBossAimTarget {
    u8 reserved_00[0x93];       /* TODO: verify target actor bytes 0x00..0x92 */
    u8 locked_by_player[4];     /* 0x93 */
} JfgGirlBossAimTarget;
STATIC_ASSERT(offsetof(JfgGirlBossAimTarget, locked_by_player) == 0x93, "JfgGirlBossAimTarget.locked_by_player offset mismatch");

/* Vela actor object layout passed to girlBossControl and girlbosscontrol_step_*. */
typedef struct JfgGirlBossObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[4];          /* TODO: verify object bytes 0x18..0x1B */
    Vec3f vel;                  /* 0x1C */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x0E];       /* TODO: verify object bytes 0x2C..0x39 */
    s8 subobj_idx;              /* 0x3A */
    s8 cur_anim_id;             /* 0x3B */
    u8 reserved_3C[0x10];       /* TODO: verify object bytes 0x3C..0x4B */
    JfgGirlBossHitbox *hitbox;  /* 0x4C */
    JfgGirlBossShadow *shadow;  /* 0x50 */
    OpaquePtr light;            /* 0x54 */
    u8 reserved_58[0x10];       /* TODO: verify object bytes 0x58..0x67 */
    OpaquePtr state;            /* 0x68 */
    JfgGirlBossAnimInst **subobj_list; /* 0x6C */
    u8 reserved_70[0x14];       /* TODO: verify object bytes 0x70..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgGirlBossObj;

STATIC_ASSERT(offsetof(JfgGirlBossObj, pos) == 0x0C, "JfgGirlBossObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, vel) == 0x1C, "JfgGirlBossObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, anim_frame) == 0x28, "JfgGirlBossObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, subobj_idx) == 0x3A, "JfgGirlBossObj.subobj_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, cur_anim_id) == 0x3B, "JfgGirlBossObj.cur_anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlBossObj, hitbox) == 0x4C, "JfgGirlBossObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, shadow) == 0x50, "JfgGirlBossObj.shadow offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, light) == 0x54, "JfgGirlBossObj.light offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, state) == 0x68, "JfgGirlBossObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, subobj_list) == 0x6C, "JfgGirlBossObj.subobj_list offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossObj, runtime_flags) == 0x84, "JfgGirlBossObj.runtime_flags offset mismatch");
#endif

/* Vela player controller state (obj->state). */
typedef struct JfgGirlPlayerControl {
    s8 player_id;                       /* 0x00 */
    s8 char_slot;                       /* 0x01 */
    u8 reserved_02[2];                  /* TODO: verify bytes 0x02..0x03 */
    f32 ground_vel_04;                  /* 0x04 */
    f32 vel_z_08;                       /* 0x08 */
    u8 reserved_0C[4];                  /* TODO: verify bytes 0x0C..0x0F */
    f32 strafe_speed;                   /* 0x10 */
    u8 reserved_14[0x64];               /* TODO: verify bytes 0x14..0x77 */
    f32 gun_mtx_78[16];                 /* 0x78..0xB7 */
    u8 reserved_B8[0x44];               /* TODO: verify bytes 0xB8..0xFB */
    JfgGirlBossTetherObj *tether_obj;   /* 0xFC */
    u8 reserved_100[0x1C];              /* TODO: verify bytes 0x100..0x11B */
    s16 facing_yaw;                     /* 0x11C */
    u8 reserved_11E[0x20];              /* TODO: verify bytes 0x11E..0x13D */
    s8 flags_13E;                       /* 0x13E */
    u8 reserved_13F[0x4F];              /* TODO: verify bytes 0x13F..0x18D */
    u8 zoom_disabled;                   /* 0x18E */
    u8 reserved_18F[0x0D];              /* TODO: verify bytes 0x18F..0x19B */
    s8 tilt_timer_19C;                  /* 0x19C */
    u8 reserved_19D[0x0B];              /* TODO: verify bytes 0x19D..0x1A7 */
    JfgGirlBossAimTarget *aim_locks[JFG_GIRL_AIM_LOCK_COUNT]; /* 0x1A8..0x1BF */
    u8 reserved_1C0[6];                 /* TODO: verify bytes 0x1C0..0x1C5 */
    s16 world_yaw_1C6;                  /* 0x1C6 */
    s16 world_pitch_1C8;                /* 0x1C8 */
    s16 world_yaw_1CA;                  /* 0x1CA */
    s16 world_pitch_1CC;                /* 0x1CC */
    s16 aim_reticle_x;                  /* 0x1CE */
    s16 aim_reticle_1D0;                /* 0x1D0 */
    u8 reserved_1D2[0x0A];              /* TODO: verify bytes 0x1D2..0x1DB */
    s16 aim_yaw_1DC;                    /* 0x1DC */
    s16 aim_pitch_1DE;                  /* 0x1DE */
    s16 aim_reticle_y;                  /* 0x1E0 */
    s16 aim_pitch;                      /* 0x1E2 */
    u8 reserved_1E4[8];                 /* TODO: verify bytes 0x1E4..0x1EB */
    f32 zoom_factor;                    /* 0x1EC */
    u8 reserved_1F0[4];                 /* TODO: verify bytes 0x1F0..0x1F3 */
    s8 flags_1F4;                       /* 0x1F4 */
    u8 reserved_1F5;                    /* TODO: verify byte 0x1F5 */
    s8 osc_timer_1F6;                   /* 0x1F6 */
    s8 osc_amp_1F7;                     /* 0x1F7 */
    s8 flags_1F8;                       /* 0x1F8 */
    u8 reserved_1F9[0x47];              /* TODO: verify bytes 0x1F9..0x23F */
    s16 tilt_list_240[0x17C];           /* 0x240..0x537 */
    s8 weapon_anim_flag_538;            /* 0x538 */
    u8 reserved_539[4];                 /* TODO: verify bytes 0x539..0x53C */
    s8 weapon_ready_53D;                /* 0x53D */
    u8 reserved_53E[2];                 /* TODO: verify bytes 0x53E..0x53F */
    u8 flags_540;                       /* 0x540 */
    u8 reserved_541[3];                 /* TODO: verify bytes 0x541..0x543 */
    Vec3f barrel_pos;                   /* 0x544..0x54F */
    u8 reserved_550[0x18];              /* TODO: verify bytes 0x550..0x567 */
    u8 move_state;                      /* 0x568 */
    u8 reserved_569[2];                 /* TODO: verify bytes 0x569..0x56A */
    s8 input_lock_timer_56B;            /* 0x56B */
    u8 reserved_56C[0x0A];              /* TODO: verify bytes 0x56C..0x575 */
    s8 flags_576;                       /* 0x576 */
    s8 aim_lock_timer_577;              /* 0x577 */
    u8 reserved_578[4];                 /* TODO: verify bytes 0x578..0x57B */
    f32 ground_y_57C;                   /* 0x57C */
    u8 reserved_580[5];                 /* TODO: verify bytes 0x580..0x584 */
    s8 last_weapon_585;                 /* 0x585 */
    u8 reserved_586[0x36];              /* TODO: verify bytes 0x586..0x5BB */
    OpaquePtr shield_obj_5BC;           /* 0x5BC */
} JfgGirlPlayerControl;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, ground_vel_04) == 0x04, "ground_vel_04 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, vel_z_08) == 0x08, "vel_z_08 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, strafe_speed) == 0x10, "strafe_speed mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, gun_mtx_78) == 0x78, "gun_mtx_78 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, tether_obj) == 0xFC, "tether_obj mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, facing_yaw) == 0x11C, "facing_yaw mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, flags_13E) == 0x13E, "flags_13E mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, zoom_disabled) == 0x18E, "zoom_disabled mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, tilt_timer_19C) == 0x19C, "tilt_timer_19C mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, aim_locks) == 0x1A8, "aim_locks mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, world_yaw_1C6) == 0x1C6, "world_yaw_1C6 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, aim_reticle_x) == 0x1CE, "aim_reticle_x mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, aim_yaw_1DC) == 0x1DC, "aim_yaw_1DC mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, aim_reticle_y) == 0x1E0, "aim_reticle_y mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, aim_pitch) == 0x1E2, "aim_pitch mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, zoom_factor) == 0x1EC, "zoom_factor mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, osc_timer_1F6) == 0x1F6, "osc_timer_1F6 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, tilt_list_240) == 0x240, "tilt_list_240 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, weapon_anim_flag_538) == 0x538, "weapon_anim_flag_538 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, weapon_ready_53D) == 0x53D, "weapon_ready_53D mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, flags_540) == 0x540, "flags_540 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, barrel_pos) == 0x544, "barrel_pos mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, move_state) == 0x568, "move_state mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, input_lock_timer_56B) == 0x56B, "input_lock_timer_56B mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, flags_576) == 0x576, "flags_576 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, aim_lock_timer_577) == 0x577, "aim_lock_timer_577 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, ground_y_57C) == 0x57C, "ground_y_57C mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, last_weapon_585) == 0x585, "last_weapon_585 mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerControl, shield_obj_5BC) == 0x5BC, "shield_obj_5BC mismatch");
#endif

/* Character inventory/weapon state returned by mainGetGameCharacter(). */
typedef struct JfgGirlBossCharState {
    u8 reserved_00[0x0A];       /* TODO: verify character bytes 0x00..0x09 */
    s16 weapon_mask;            /* 0x0A */
    u8 reserved_0C[0x63];       /* TODO: verify character bytes 0x0C..0x6E */
    u8 weapon_count;            /* 0x6F */
    u8 current_weapon;          /* 0x70 */
} JfgGirlBossCharState;

STATIC_ASSERT(offsetof(JfgGirlBossCharState, weapon_mask) == 0x0A, "JfgGirlBossCharState.weapon_mask offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossCharState, weapon_count) == 0x6F, "JfgGirlBossCharState.weapon_count offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlBossCharState, current_weapon) == 0x70, "JfgGirlBossCharState.current_weapon offset mismatch");

/* Global game state slice returned by mainGetGame(). */
typedef struct JfgGirlBossGameState {
    u8 reserved_00[0x534];      /* TODO: verify game state bytes 0x00..0x533 */
    u8 quick_weapon_slots[JFG_GIRL_QUICK_WEAPON_COUNT]; /* 0x534 */
} JfgGirlBossGameState;

STATIC_ASSERT(offsetof(JfgGirlBossGameState, quick_weapon_slots) == 0x534, "JfgGirlBossGameState.quick_weapon_slots offset mismatch");

/* Control-mode key binding table referenced by controlModeKeys (0x800A18B0). */
typedef struct JfgGirlControlModeKeyTable {
    u32 reserved_00;            /* 0x00 */
    u32 next_weapon_key;        /* 0x04 */
    u32 prev_weapon_key;        /* 0x08 */
    u32 jump_key;               /* 0x0C */
} JfgGirlControlModeKeyTable;

STATIC_ASSERT(offsetof(JfgGirlControlModeKeyTable, next_weapon_key) == 0x04, "next_weapon_key offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlControlModeKeyTable, prev_weapon_key) == 0x08, "prev_weapon_key offset mismatch");
STATIC_ASSERT(offsetof(JfgGirlControlModeKeyTable, jump_key) == 0x0C, "jump_key offset mismatch");

/* Mantis node object state slice (obj->state). */
typedef struct JfgMantisNodeState {
    u8 reserved_00[0x14];       /* TODO: verify node state bytes 0x00..0x13 */
    s16 node_id;                /* 0x14 */
} JfgMantisNodeState;
STATIC_ASSERT(offsetof(JfgMantisNodeState, node_id) == 0x14, "JfgMantisNodeState.node_id offset mismatch");

/* Mantis boss / jump-node object layout. */
typedef struct JfgMantisObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C */
    u8 reserved_18[0x30];       /* TODO: verify object bytes 0x18..0x47 */
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* TODO: verify object bytes 0x4A..0x67 */
    JfgMantisNodeState *state;  /* 0x68 */
} JfgMantisObj;

STATIC_ASSERT(offsetof(JfgMantisObj, pos) == 0x0C, "JfgMantisObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisObj, obj_type) == 0x48, "JfgMantisObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMantisObj, state) == 0x68, "JfgMantisObj.state offset mismatch");
#endif

/* Mantis boss jump-state block (state_raw passed to mantisJump). */
typedef struct JfgMantisState {
    s8 flags_00;                /* 0x00 */
    s8 anim_action;             /* 0x01 */
    s8 cur_node;                /* 0x02 */
    u8 reserved_03[0x0D];       /* TODO: verify state bytes 0x03..0x0F */
    Vec3f start_pos;            /* 0x10..0x1B */
    s16 start_rot_x;            /* 0x1C */
    s16 start_rot_y;            /* 0x1E */
    Vec3f delta_pos;            /* 0x20..0x2B */
    s16 delta_rot_x;            /* 0x2C */
    s16 delta_rot_y;            /* 0x2E */
} JfgMantisState;

STATIC_ASSERT(offsetof(JfgMantisState, anim_action) == 0x01, "JfgMantisState.anim_action offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, cur_node) == 0x02, "JfgMantisState.cur_node offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, start_pos) == 0x10, "JfgMantisState.start_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, start_rot_x) == 0x1C, "JfgMantisState.start_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, start_rot_y) == 0x1E, "JfgMantisState.start_rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, delta_pos) == 0x20, "JfgMantisState.delta_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, delta_rot_x) == 0x2C, "JfgMantisState.delta_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMantisState, delta_rot_y) == 0x2E, "JfgMantisState.delta_rot_y offset mismatch");

/* Zero-cast ABI adapters and overlay global accessors. */
static inline const JfgGirlControlModeKeyTable *jfgGirlGetControlModeKeys(void) {
    return (const JfgGirlControlModeKeyTable *)(uintptr_t)controlModeKeys;
}

static inline const s32 *jfgGirlQuickWeaponKeys(void) {
    return &quickWeaponKey;
}

static inline f32 jfgGirlBossFrictionFactor(void) {
    /* 0x8109D294 (0.95f) sits immediately after gMod052_girlbosscontrol_data_5 (0x8109D290). */
    return (&gMod052_girlbosscontrol_data_5)[1];
}

static inline s16 *jfgGirlActionIdToS16Ptr(s32 action_id) {
    return (s16 *)(intptr_t)action_id;
}

static inline s32 jfgGirlActionIdFromS16Ptr(s16 *action_raw) {
    return (s32)(intptr_t)action_raw;
}

static inline s16 *jfgGirlF32ToS16PtrBits(f32 val) {
    u32 bits = 0U;
    memcpy(&bits, &val, sizeof(bits));
    return (s16 *)(uintptr_t)bits;
}

static inline f32 jfgGirlS16PtrBitsToF32(s16 *bits_ptr) {
    u32 bits = (u32)(uintptr_t)bits_ptr;
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline s16 *jfgGirlTiltCursorGet(void) {
    return gMod052_girlbosscontrol_bss_1;
}

static inline void jfgGirlTiltCursorSet(s16 *cursor) {
    gMod052_girlbosscontrol_bss_1 = cursor;
}

static inline s32 jfgGirlControlGetManualAim(
    JfgGirlBossObj *obj,
    JfgGirlPlayerControl *ctrl,
    s16 max_yaw,
    s16 max_pitch,
    s32 min_yaw,
    s32 max_yaw_lim,
    s16 *out_yaw,
    s16 *out_pitch,
    f32 dt
) {
    return controlGetManualAim(
        (s32)(intptr_t)obj,
        ctrl,
        max_yaw,
        max_pitch,
        min_yaw,
        max_yaw_lim,
        out_yaw,
        out_pitch,
        dt
    );
}

static inline s32 jfgGirlSelectWeapon(JfgGirlBossObj *obj, JfgGirlPlayerControl *ctrl, s32 weapon_id) {
    return controlSelectWeapon((s32)(intptr_t)obj, ctrl, weapon_id);
}

static inline void jfgGirlSelectNextWeapon(JfgGirlBossObj *obj, JfgGirlPlayerControl *ctrl) {
    controlSelectNextWeapon((s32)(intptr_t)obj, ctrl);
}

static inline void jfgGirlSelectPreviousWeapon(JfgGirlBossObj *obj, JfgGirlPlayerControl *ctrl) {
    controlSelectPreviousWeapon((s32)(intptr_t)obj, ctrl);
}

static inline BytePtr jfgGirlControlAsBytePtr(JfgGirlPlayerControl *ctrl) {
    OpaquePtr raw = ctrl;
    return raw;
}

static inline f32 *const *jfgGirlHeightPtrsFromBytePtr(BytePtr raw) {
    OpaquePtr opaque = raw;
    return opaque;
}

static inline BytePtr jfgGirlAnimInstAsBytePtr(JfgGirlBossAnimInst *inst) {
    OpaquePtr raw = inst;
    return raw;
}

static inline const s32 *jfgGirlDeformedPartIds(void) {
    return &gMod052_girlbosscontrol_data_1;
}

static inline const f32 *jfgGirlDeformedPartScales(void) {
    OpaquePtr raw = &gMod052_girlbosscontrol_data_2;
    return raw;
}

static inline s16 jfgGirlScaleToFixed15(f32 scale) {
    f32 scaled = scale * 32768.0f;
    u32 raw = 0U;
    if (scaled >= 2147483648.0f) {
        f32 rem = scaled - 2147483648.0f;
        if (rem >= 2147483648.0f) {
            return -1;
        }
        raw = ((u32)(s32)rem) | 0x80000000U;
    } else {
        s32 signed_val = (s32)scaled;
        if (signed_val < 0) {
            return -1;
        }
        raw = (u32)signed_val;
    }
    return (s16)raw;
}

static inline JfgMantisObj *const *jfgMantisGetObjList(s32 *start_idx, s32 *end_idx) {
    OpaquePtr raw = objGetObjList(start_idx, end_idx);
    return raw;
}

static inline f32 jfgGirlSelectSurfaceY(BytePtr heights_raw, s32 count, f32 probe_y) {
    f32 *const *heights = jfgGirlHeightPtrsFromBytePtr(heights_raw);
    s32 idx = 0;

    if (count == 0) {
        return JFG_GIRL_NO_FLOOR_Y;
    }
    while (idx < count && !(*heights[idx] < probe_y)) {
        idx++;
    }
    if (idx >= count) {
        idx = count - 1;
    }
    return *heights[idx];
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B02_H */
