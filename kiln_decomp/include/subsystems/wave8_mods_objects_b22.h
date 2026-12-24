#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B22_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B22_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, animation constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_4.c (batch wave8_mods_objects_b22).
 */

#define JFG_GIRL_ANIM_STATE_COUNT       53
#define JFG_GIRL_ANIM_TABLE_STRIDE_S32  (0x10C / 4)

#define JFG_GIRL_ANIM_NONE              ((s8)-1)
#define JFG_GIRL_ANIM_IDLE              0
#define JFG_GIRL_ANIM_WALK              1
#define JFG_GIRL_ANIM_RUN               2
#define JFG_GIRL_ANIM_WALK_BACK         3
#define JFG_GIRL_ANIM_CLIMB_IDLE        4
#define JFG_GIRL_ANIM_STRAFE_LEFT       9
#define JFG_GIRL_ANIM_STRAFE_RIGHT      10
#define JFG_GIRL_ANIM_CLIMB_FINISH      14
#define JFG_GIRL_ANIM_FIDGET_BASE       16
#define JFG_GIRL_ANIM_FIDGET_MAX        21
#define JFG_GIRL_ANIM_CLIMB_DROP        23
#define JFG_GIRL_ANIM_ROLL_END          25
#define JFG_GIRL_ANIM_FLIP_END          35
#define JFG_GIRL_ANIM_SWIM_TREAD        44
#define JFG_GIRL_ANIM_SWIM_MOVE         45
#define JFG_GIRL_ANIM_SWIM_DIVE         52

#define JFG_GIRL_MOVE_STATE_WALK        1
#define JFG_GIRL_MOVE_STATE_SWIM        5

#define JFG_GIRL_CLIMB_DIR_1            1
#define JFG_GIRL_CLIMB_DIR_2            2
#define JFG_GIRL_CLIMB_DIR_3            3
#define JFG_GIRL_CLIMB_DIR_4            4

#define JFG_GIRL_KEY_FAST_CLIMB         0x10

#define JFG_GIRL_WALK_SPEED_THRESH      1.75f
#define JFG_GIRL_RUN_SPEED_THRESH       3.0f
#define JFG_GIRL_SWIM_STOP_THRESH       0.5f
#define JFG_GIRL_STRAFE_ANIM_PHASE      0.25f
#define JFG_GIRL_CROUCH_STOP_PHASE      0.75f
#define JFG_GIRL_ANIM_END_PHASE         1.0f
#define JFG_GIRL_FALL_RATE_THRESH       1.0f

/* 5-byte animation/rig mapping entry in gMod015_girlcontrol_data_2. */
typedef struct JfgGirlAnimEntry {
    u8 light_anim;       /* 0x00: animation index when unarmed or light weapon */
    u8 lock_heavy_anim;  /* 0x01: animation index when target-locked with heavy gun */
    u8 heavy_anim;       /* 0x02: animation index when holding object or heavy gun */
    u8 default_rig;      /* 0x03: control rig index */
    u8 lock_heavy_rig;   /* 0x04: control rig index when target-locked with heavy gun */
} JfgGirlAnimEntry;

STATIC_ASSERT(sizeof(JfgGirlAnimEntry) == 5, "JfgGirlAnimEntry must be 5 bytes");

/* Model slot slice at player_obj->models[player_obj->model_idx]. */
typedef struct JfgGirlAnimModelSlot {
    u8 reserved_00[0x5E];       /* 0x00..0x5D */
    s16 blend_step_5E;          /* 0x5E */
} JfgGirlAnimModelSlot;

STATIC_ASSERT(offsetof(JfgGirlAnimModelSlot, blend_step_5E) == 0x5E, "JfgGirlAnimModelSlot.blend_step_5E mismatch");

/* Vela player world object slice passed to girlcontrol_step_16 / girlcontrol_step_17. */
typedef struct JfgGirlPlayerObj {
    u8 reserved_00[0x1C];       /* 0x00..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    f32 anim_frame;             /* 0x28 */
    u8 reserved_2C[0x0E];       /* 0x2C..0x39 */
    s8 model_idx;               /* 0x3A */
    s8 anim_idx;                /* 0x3B */
    u8 reserved_3C[0x30];       /* 0x3C..0x6B */
    JfgGirlAnimModelSlot **models; /* 0x6C */
} JfgGirlPlayerObj;

STATIC_ASSERT(offsetof(JfgGirlPlayerObj, vel) == 0x1C, "JfgGirlPlayerObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerObj, anim_frame) == 0x28, "JfgGirlPlayerObj.anim_frame mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerObj, model_idx) == 0x3A, "JfgGirlPlayerObj.model_idx mismatch");
STATIC_ASSERT(offsetof(JfgGirlPlayerObj, anim_idx) == 0x3B, "JfgGirlPlayerObj.anim_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlPlayerObj, models) == 0x6C, "JfgGirlPlayerObj.models mismatch");
#endif

/* Vela player controller state slice passed to girlcontrol_step_16 / girlcontrol_step_17. */
typedef struct Wave8ModsObjectsJfgGirlPlayerControlV2 {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    f32 forward_vel;            /* 0x04 */
    u8 reserved_08[0x08];       /* 0x08..0x0F */
    f32 strafe_speed;           /* 0x10 */
    u8 reserved_14[0xF9];       /* 0x14..0x10C */
    u8 robot_active_10D;        /* 0x10D */
    u8 reserved_10E[0x8A];      /* 0x10E..0x197 */
    u8 fade_block_198;          /* 0x198 */
    u8 reserved_199[0x06];      /* 0x199..0x19E */
    u8 transformer_active;                /* 0x19F */
    u8 reserved_1A0[0x54];      /* 0x1A0..0x1F3 */
    s8 target_lock_flag;        /* 0x1F4 */
    u8 reserved_1F5[0x04];      /* 0x1F5..0x1F8 */
    u8 fade_block_1F9;          /* 0x1F9 */
    u8 fade_block_1FA;          /* 0x1FA */
    u8 swim_flag_1FB;           /* 0x1FB */
    u8 reserved_1FC[0x36C];     /* 0x1FC..0x567 */
    u8 move_state;              /* 0x568 */
    u8 walking_back;            /* 0x569 */
    u8 reserved_56A[0x02];      /* 0x56A..0x56B */
    u8 sprint_lock_56C;                /* 0x56C */
    u8 reserved_56D[0x09];      /* 0x56D..0x575 */
    s8 turn_anim_state;         /* 0x576 */
    u8 reserved_577[0x0D];      /* 0x577..0x583 */
    s8 climb_dir_584;           /* 0x584 */
    u8 reserved_585[0x47];      /* 0x585..0x5CB */
    OpaquePtr held_obj;         /* 0x5CC */
} Wave8ModsObjectsJfgGirlPlayerControlV2;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, forward_vel) == 0x04, "JfgGirlPlayerControl.forward_vel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, strafe_speed) == 0x10, "JfgGirlPlayerControl.strafe_speed mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, robot_active_10D) == 0x10D, "JfgGirlPlayerControl.robot_active_10D mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, fade_block_198) == 0x198, "JfgGirlPlayerControl.fade_block_198 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, transformer_active) == 0x19F, "JfgGirlPlayerControl.transformer_active mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, target_lock_flag) == 0x1F4, "JfgGirlPlayerControl.target_lock_flag mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, fade_block_1F9) == 0x1F9, "JfgGirlPlayerControl.fade_block_1F9 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, fade_block_1FA) == 0x1FA, "JfgGirlPlayerControl.fade_block_1FA mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, swim_flag_1FB) == 0x1FB, "JfgGirlPlayerControl.swim_flag_1FB mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, move_state) == 0x568, "JfgGirlPlayerControl.move_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, walking_back) == 0x569, "JfgGirlPlayerControl.walking_back mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, sprint_lock_56C) == 0x56C, "JfgGirlPlayerControl.sprint_lock_56C mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, turn_anim_state) == 0x576, "JfgGirlPlayerControl.turn_anim_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, climb_dir_584) == 0x584, "JfgGirlPlayerControl.climb_dir_584 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControlV2, held_obj) == 0x5CC, "JfgGirlPlayerControl.held_obj mismatch");
#endif

/* Zero-cast ABI helpers for mod_objects_4.c. */
static inline s32 jfgGirlPtrToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline const JfgGirlAnimEntry *jfgGirlGetAnimTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod015_girlcontrol_data_2 as s32 instead of JfgGirlAnimEntry[]. */
    const void *raw = &gMod015_girlcontrol_data_2;
    return raw;
}

static inline const f32 *jfgGirlGetAnimSpeedTable(void) {
    /*
     * TODO: gMod015_girlcontrol_data_2 holds 53 5-byte JfgGirlAnimEntry records
     * (0x10C bytes aligned), immediately followed by 53 f32 animation speed entries.
     */
    const void *raw = &gMod015_girlcontrol_data_2 + JFG_GIRL_ANIM_TABLE_STRIDE_S32;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B22_H */
