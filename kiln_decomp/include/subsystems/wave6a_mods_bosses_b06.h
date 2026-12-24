#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B06_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B06_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_4_ext.c (batch wave6a_mods_bosses_b06).
 */

/* Mizar boss state flags (JfgMizarState::flags_48). */
#define JFG_MIZAR_FLAG_PART6_ACTIVE   0x40
#define JFG_MIZAR_FLAG_PART5_ACTIVE   0x80
#define JFG_MIZAR_FLAG_CUTSCENE_LOCK  0x200

/* Mizar animation / phase completion flags (JfgMizarState::anim_flags_4C). */
#define JFG_MIZAR_ANIM_FLAG_PART6_HIT   0x0800
#define JFG_MIZAR_ANIM_FLAG_PART5_HIT   0x1000
#define JFG_MIZAR_ANIM_FLAG_DEATH_READY 0x2000
#define JFG_MIZAR_ANIM_FLAG_WARP_EXIT   0x4000
#define JFG_MIZAR_ANIM_FLAG_DONE        0x8000

/* Mizar runtime state flags (JfgMizarState::state_flags_50). */
#define JFG_MIZAR_STATE_FLAG_FALLING    0x0800

/* Mizar object flags and collision bits. */
#define JFG_MIZAR_OBJ_FLAG_HIDDEN       0x0400
#define JFG_MIZAR_COLLISION_DEATH_MASK  0x000FU

/* Mizar body-part indices passed to mizarinit_step_49. */
#define JFG_MIZAR_PART_2                2
#define JFG_MIZAR_PART_4                4
#define JFG_MIZAR_PART_5                5
#define JFG_MIZAR_PART_6                6

/* Mizar mode / phase / sub-state IDs. */
#define JFG_MIZAR_MODE_CUTSCENE         0
#define JFG_MIZAR_MODE_COMBAT           3

#define JFG_MIZAR_PHASE_COMBAT          0x0A
#define JFG_MIZAR_PHASE_RETREAT_A       0x0B
#define JFG_MIZAR_PHASE_RETREAT_B       0x0C
#define JFG_MIZAR_PHASE_DEFEAT_A        0x0D
#define JFG_MIZAR_PHASE_DEFEAT_B        0x0E
#define JFG_MIZAR_PHASE_ESCAPE          0x0F

#define JFG_MIZAR_SUB_IDLE              0
#define JFG_MIZAR_SUB_ATTACK_A          1
#define JFG_MIZAR_SUB_ATTACK_B          2
#define JFG_MIZAR_SUB_ATTACK_C          3
#define JFG_MIZAR_SUB_PHASE2_A          6
#define JFG_MIZAR_SUB_PHASE2_B          7

/* Mizar animation IDs passed to mizarinit_step_56 and tested on cur_anim_id. */
#define JFG_MIZAR_ANIM_RETREAT_A        0x25
#define JFG_MIZAR_ANIM_RETREAT_B        0x26
#define JFG_MIZAR_ANIM_DEFEAT_A         0x2F
#define JFG_MIZAR_ANIM_SPIN_DIE         0x30
#define JFG_MIZAR_ANIM_ESCAPE           0x31
#define JFG_MIZAR_ANIM_DEFEAT_B         0x32

/* Misc timing, angle, level, explosion, and audio constants. */
#define JFG_MIZAR_LOCK_RANGE_ACTIVE     0x7D00
#define JFG_MIZAR_HALF_TURN_ANGLE       0x8000
#define JFG_MIZAR_EXPLOSION_TYPE        0x13
#define JFG_MIZAR_EXPLOSION_SCALE       100
#define JFG_MIZAR_SHAKE_AMP             4.0f
#define JFG_MIZAR_SHAKE_TICKS           0x19
#define JFG_MIZAR_SFX_EXPLODE           0x22
#define JFG_MIZAR_LEVEL_NEXT_ARENA      0x175
#define JFG_MIZAR_LEVEL_ESCAPE          0x184
#define JFG_MIZAR_SPIN_RATE_SHIFT       9
#define JFG_MIZAR_FRAME_RATE_HZ         60.0f
#define JFG_MIZAR_DEATH_SPIN_VEL        10.0f
#define JFG_MIZAR_DEATH_SPIN_SECS       5.0f
#define JFG_MIZAR_POST_EXPLODE_SECS     2.0f
#define JFG_MIZAR_CAM_DIST_DEFEAT       300.0f

/* Player controller slice updated when toggling Mizar cutscene target lock. */
typedef struct JfgMizarPlayerCtrl {
    u8 reserved_00[0x18E];      /* 0x000..0x18D */
    s8 lock_flag_18E;           /* 0x18E */
    u8 reserved_18F[0x439];     /* 0x18F..0x5C7 */
    s16 lock_param_5C8;         /* 0x5C8 */
} JfgMizarPlayerCtrl;

STATIC_ASSERT(offsetof(JfgMizarPlayerCtrl, lock_flag_18E) == 0x18E, "JfgMizarPlayerCtrl.lock_flag_18E offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarPlayerCtrl, lock_param_5C8) == 0x5C8, "JfgMizarPlayerCtrl.lock_param_5C8 offset mismatch");

/* Player object slice accessed by Mizar step handlers. */
typedef struct JfgMizarPlayerObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x50];       /* 0x18..0x67 */
    JfgMizarPlayerCtrl *control;/* 0x68 */
} JfgMizarPlayerObj;

STATIC_ASSERT(offsetof(JfgMizarPlayerObj, pos) == 0x0C, "JfgMizarPlayerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarPlayerObj, control) == 0x68, "JfgMizarPlayerObj.control offset mismatch");

/* Mizar boss state structure attached at mizar_obj->state (+0x68). */
typedef struct Wave6aModsBossesJfgMizarStateV2 {
    u8 reserved_00[0x0F];       /* 0x00..0x0E */
    u8 phase2_flag_0F;          /* 0x0F */
    f32 timer_10;               /* 0x10 */
    s32 sub_phase_14;           /* 0x14 */
    u8 reserved_18[0x14];       /* 0x18..0x2B */
    f32 vel_x_2C;               /* 0x2C */
    f32 vel_z_30;               /* 0x30 */
    u8 reserved_34[0x04];       /* 0x34..0x37 */
    f32 accel_x_38;             /* 0x38 */
    f32 accel_z_3C;             /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s32 flags_48;               /* 0x48 */
    s32 anim_flags_4C;          /* 0x4C */
    s32 state_flags_50;         /* 0x50 */
    u8 reserved_54[0x04];       /* 0x54..0x57 */
    s32 snd_handle_58;          /* 0x58 */
    s32 snd_handle_5C;          /* 0x5C */
    u16 collision_mask_60;      /* 0x60 */
    u8 reserved_62[0x36];       /* 0x62..0x97 */
    s16 spin_angle_98;          /* 0x98 */
    s16 yaw_9A;                 /* 0x9A */
    u8 reserved_9C[0x0C];       /* 0x9C..0xA7 */
    s16 mode_A8;                /* 0xA8 */
    s16 phase_AA;               /* 0xAA */
    u8 reserved_AC[0x04];       /* 0xAC..0xAF */
    s16 sub_state_B0;           /* 0xB0 */
    u8 reserved_B2[0x04];       /* 0xB2..0xB5 */
    s16 stage_B6;               /* 0xB6 */
    u8 reserved_B8[0x04];       /* 0xB8..0xBB */
    s16 timer_BC;               /* 0xBC */
    s16 timer_BE;               /* 0xBE */
} Wave6aModsBossesJfgMizarStateV2;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, phase2_flag_0F) == 0x0F, "JfgMizarState.phase2_flag_0F offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, timer_10) == 0x10, "JfgMizarState.timer_10 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, sub_phase_14) == 0x14, "JfgMizarState.sub_phase_14 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, vel_x_2C) == 0x2C, "JfgMizarState.vel_x_2C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, vel_z_30) == 0x30, "JfgMizarState.vel_z_30 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, accel_x_38) == 0x38, "JfgMizarState.accel_x_38 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, accel_z_3C) == 0x3C, "JfgMizarState.accel_z_3C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, flags_48) == 0x48, "JfgMizarState.flags_48 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, anim_flags_4C) == 0x4C, "JfgMizarState.anim_flags_4C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, state_flags_50) == 0x50, "JfgMizarState.state_flags_50 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, snd_handle_58) == 0x58, "JfgMizarState.snd_handle_58 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, snd_handle_5C) == 0x5C, "JfgMizarState.snd_handle_5C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, collision_mask_60) == 0x60, "JfgMizarState.collision_mask_60 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, spin_angle_98) == 0x98, "JfgMizarState.spin_angle_98 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, yaw_9A) == 0x9A, "JfgMizarState.yaw_9A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, mode_A8) == 0xA8, "JfgMizarState.mode_A8 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, phase_AA) == 0xAA, "JfgMizarState.phase_AA offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, sub_state_B0) == 0xB0, "JfgMizarState.sub_state_B0 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, stage_B6) == 0xB6, "JfgMizarState.stage_B6 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, timer_BC) == 0xBC, "JfgMizarState.timer_BC offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV2, timer_BE) == 0xBE, "JfgMizarState.timer_BE offset mismatch");

/* Mizar boss object instance slice accessed by step handlers. */
typedef struct Wave6aModsBossesJfgMizarObj {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x23];       /* 0x18..0x3A */
    s8 cur_anim_id;             /* 0x3B */
    u8 reserved_3C[0x2C];       /* 0x3C..0x67 */
    Wave6aModsBossesJfgMizarStateV2 *state;       /* 0x68 */
    u8 reserved_6C[0x08];       /* 0x6C..0x73 */
    OpaquePtr *light_ptr;       /* 0x74 */
} Wave6aModsBossesJfgMizarObj;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObj, flags_06) == 0x06, "JfgMizarObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObj, pos) == 0x0C, "JfgMizarObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObj, cur_anim_id) == 0x3B, "JfgMizarObj.cur_anim_id offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObj, state) == 0x68, "JfgMizarObj.state offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObj, light_ptr) == 0x74, "JfgMizarObj.light_ptr offset mismatch");
#endif

/* 12-byte body-part descriptor entry in gMod068_mizarinit_data_15 table. */
typedef struct JfgMizarPartInfo {
    s16 waypoint_idx;           /* 0x00 */
    s16 pad_02;                 /* 0x02 */
    s16 mesh_start;             /* 0x04 */
    s16 mesh_end;               /* 0x06 */
    s32 reserved_08;            /* 0x08 */
} JfgMizarPartInfo;

STATIC_ASSERT(sizeof(JfgMizarPartInfo) == 0x0C, "JfgMizarPartInfo must be 12 bytes");

/* Zero-cast ABI helpers for mod_bosses_4_ext.c. */
static inline JfgMizarPlayerObj *jfgMizarPlayerObjFromS32(s32 player_word) {
    return (JfgMizarPlayerObj *)(intptr_t)player_word;
}

static inline s32 jfgMizarObjToS32(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline OpaquePtr jfgMizarOpaqueFromS32(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline Vec3f *jfgMizarWaypoints(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_70;
}

static inline s16 jfgMizarPart0WaypointIdx(void) {
    const JfgMizarPartInfo *part0 = (const JfgMizarPartInfo *)(const void *)&gMod068_mizarinit_data_15;
    return part0->waypoint_idx;
}

static inline BytePtr jfgMizarClearScreenDesc(s32 *desc_word) {
    return (BytePtr)desc_word;
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B06_H */
