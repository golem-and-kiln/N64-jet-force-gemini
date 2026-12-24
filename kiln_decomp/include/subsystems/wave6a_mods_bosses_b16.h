#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B16_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B16_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_8_ops.c and
 * src/game/modules/bosses/mod_bosses_9.c (batch wave6a_mods_bosses_b16).
 */

#define JFG_SLUG_TRIGGER_OBJ_TYPE       0x61
#define JFG_SLUG_PHASE_MASK             0x07
#define JFG_SLUG_PHASE_INTRO_FLAG       0x80
#define JFG_SLUG_INIT_PHASE             0x81
#define JFG_SLUG_INIT_MOVE_SPEED        0x140
#define JFG_SLUG_HALF_TURN              0x8000

#define JFG_SLUG_EYE_DAMAGE_THRESHOLD   0xA01
#define JFG_SLUG_SHELL_DAMAGE_THRESHOLD 0x1801
#define JFG_SLUG_CLAW_DAMAGE_THRESHOLD  0x401
#define JFG_SLUG_CORE_DAMAGE_THRESHOLD  0x701

#define JFG_SLUG_FLAG_SHELL_BROKEN      0x0004U
#define JFG_SLUG_FLAG_EYE_R_BROKEN      0x0010U
#define JFG_SLUG_FLAG_EYE_L_BROKEN      0x0020U
#define JFG_SLUG_FLAG_CORE_BROKEN       0x0040U
#define JFG_SLUG_FLAG_CLAW_D_BROKEN     0x0080U
#define JFG_SLUG_FLAG_CLAW_B_BROKEN     0x0100U
#define JFG_SLUG_FLAG_CLAW_C_BROKEN     0x0200U
#define JFG_SLUG_FLAG_CLAW_A_BROKEN     0x0400U

#define JFG_SLUG_PART_FLAG_ACTIVE       0x20U
#define JFG_SLUG_PART_FLAG_DESTROYED    0x40U
#define JFG_SLUG_PART_FLASH_TIMER       0x64
#define JFG_SLUG_FLASH_COLOR_WHITE      0xFFU
#define JFG_SLUG_FLASH_PARTS_ONE        1U
#define JFG_SLUG_FLASH_FLAG_CORE        0x0002U

#define JFG_SLUG_STATE_FLAG_SHELL_DEAD  0x10U
#define JFG_SLUG_RUNTIME_FLAG_EYE_R     0x01
#define JFG_SLUG_RUNTIME_FLAG_EYE_L     0x02

#define JFG_SLUG_CHILD_MODE_ACTIVE      3U
#define JFG_SLUG_STATUS_LOCKED          5U
#define JFG_SLUG_MISSION_ID             0x10
#define JFG_SLUG_MISSION_STEP           5
#define JFG_SLUG_ANIM_GROUP_SHELL       0
#define JFG_SLUG_ANIM_GROUP_MAIN        6
#define JFG_SLUG_ANIM_SHELL_BREAK       6
#define JFG_SLUG_ANIM_INTRO_ALT         7
#define JFG_SLUG_ANIM_PHASE_FINAL       9
#define JFG_SLUG_LEVEL_WARP_ID          0x172
#define JFG_SLUG_LEVEL_WARP_DELAY       0x1E
#define JFG_SLUG_POST_ANIM_STATE        5

#define JFG_SMOOTH_PHASE_OFFSET         0xC000

typedef enum JfgSlugBossPhase {
    JFG_SLUG_PHASE_1 = 1,
    JFG_SLUG_PHASE_2 = 2,
    JFG_SLUG_PHASE_3 = 3,
    JFG_SLUG_PHASE_4 = 4,
    JFG_SLUG_PHASE_5 = 5
} JfgSlugBossPhase;

typedef enum JfgSlugBossAttackStep {
    JFG_SLUG_STEP_0 = 0,
    JFG_SLUG_STEP_1 = 1,
    JFG_SLUG_STEP_2 = 2,
    JFG_SLUG_STEP_3 = 3,
    JFG_SLUG_STEP_4 = 4,
    JFG_SLUG_STEP_5 = 5,
    JFG_SLUG_STEP_COUNT = 6
} JfgSlugBossAttackStep;

typedef enum JfgSlugBossPartIndex {
    JFG_SLUG_PART_CLAW_A = 0,
    JFG_SLUG_PART_CLAW_B = 1,
    JFG_SLUG_PART_CLAW_C = 2,
    JFG_SLUG_PART_CLAW_D = 3,
    JFG_SLUG_PART_EYE_L  = 4,
    JFG_SLUG_PART_EYE_R  = 5,
    JFG_SLUG_PART_BODY_A = 6,
    JFG_SLUG_PART_CORE   = 7,
    JFG_SLUG_PART_SHELL  = 9
} JfgSlugBossPartIndex;

/* 52-byte mesh part record inside boss_obj->mesh->parts. */
typedef struct Wave6aModsBossesJfgSlugBossMeshPart {
    u8 reserved_00[0x2C];       /* 0x00..0x2B */
    s16 damage;                 /* 0x2C */
    u8 reserved_2E;             /* 0x2E */
    s8 flash_timer;             /* 0x2F */
    u8 flags;                   /* 0x30 */
    u8 reserved_31[0x03];       /* 0x31..0x33 */
} Wave6aModsBossesJfgSlugBossMeshPart;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgSlugBossMeshPart) == 0x34, "JfgSlugBossMeshPart must be 52 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossMeshPart, damage) == 0x2C, "JfgSlugBossMeshPart.damage offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossMeshPart, flash_timer) == 0x2F, "JfgSlugBossMeshPart.flash_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossMeshPart, flags) == 0x30, "JfgSlugBossMeshPart.flags offset mismatch");

/* Mesh header attached at boss_obj->mesh (0x4C). */
typedef struct Wave6aModsBossesJfgSlugBossMesh {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 anim_param;             /* 0x06 */
    u8 reserved_08[0x2A];       /* 0x08..0x31 */
    s16 part_count;             /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    Wave6aModsBossesJfgSlugBossMeshPart *parts; /* 0x40 */
} Wave6aModsBossesJfgSlugBossMesh;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossMesh, anim_param) == 0x06, "JfgSlugBossMesh.anim_param offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossMesh, part_count) == 0x32, "JfgSlugBossMesh.part_count offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossMesh, parts) == 0x40, "JfgSlugBossMesh.parts offset mismatch");
#endif

/* 44-byte phase/movement controller at gMod149_maggotbombinit_bss_1. */
typedef struct JfgSlugBossPhaseCtrl {
    s8 sub_flag;                /* 0x00 */
    u8 phase;                   /* 0x01 */
    u8 attack_step;             /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    Vec3f target_pos;           /* 0x04..0x0F */
    Vec3f start_pos;            /* 0x10..0x1B */
    s32 move_t;                 /* 0x1C */
    s16 reserved_20;            /* 0x20 */
    s16 move_speed;             /* 0x22 */
    u8 reserved_24[0x08];       /* 0x24..0x2B */
} JfgSlugBossPhaseCtrl;

STATIC_ASSERT(sizeof(JfgSlugBossPhaseCtrl) == 0x2C, "JfgSlugBossPhaseCtrl must be 44 bytes");
STATIC_ASSERT(offsetof(JfgSlugBossPhaseCtrl, phase) == 0x01, "JfgSlugBossPhaseCtrl.phase offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossPhaseCtrl, attack_step) == 0x02, "JfgSlugBossPhaseCtrl.attack_step offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossPhaseCtrl, move_speed) == 0x22, "JfgSlugBossPhaseCtrl.move_speed offset mismatch");

/* Child object state referenced via boss_state->child_obj->state. */
typedef struct JfgSlugBossChildState {
    u8 reserved_00[0x2A];       /* 0x00..0x29 */
    s16 mesh_param;             /* 0x2A */
    u8 reserved_2C[0x04];       /* 0x2C..0x2F */
    u8 mode;                    /* 0x30 */
} JfgSlugBossChildState;

STATIC_ASSERT(offsetof(JfgSlugBossChildState, mesh_param) == 0x2A, "JfgSlugBossChildState.mesh_param offset mismatch");
STATIC_ASSERT(offsetof(JfgSlugBossChildState, mode) == 0x30, "JfgSlugBossChildState.mode offset mismatch");

struct Wave6aModsBossesJfgSlugBossObj;

/* Main BTSB Slug Boss state block at boss_obj->state (0x68). */
typedef struct Wave6aModsBossesJfgSlugBossStateV2 {
    u8 reserved_00[0x02];            /* 0x00..0x01 */
    u8 flags_02;                     /* 0x02 */
    u8 reserved_03[0x07];            /* 0x03..0x09 */
    s8 anim_state;                   /* 0x0A */
    u8 reserved_0B;                  /* 0x0B */
    s16 yaw;                         /* 0x0C */
    u8 reserved_0E[0x02];            /* 0x0E..0x0F */
    s16 target_yaw;                  /* 0x10 */
    u8 reserved_12[0x08];            /* 0x12..0x19 */
    u8 status;                       /* 0x1A */
    u8 reserved_1B[0x09];            /* 0x1B..0x23 */
    struct Wave6aModsBossesJfgSlugBossObj *child_obj;/* 0x24 */
    u8 reserved_28[0x22];            /* 0x28..0x49 */
    u8 counter_4A;                   /* 0x4A */
    s8 boss_flag_4B;                      /* 0x4B */
    u8 reserved_4C[0x0E];            /* 0x4C..0x59 */
    u16 active_flags;                /* 0x5A */
    u8 reserved_5C[0x08];            /* 0x5C..0x63 */
    struct Wave6aModsBossesJfgSlugBossObj *target_player; /* 0x64 */
    u8 reserved_68[0x38];            /* 0x68..0x9F */
    u16 pending_flags;               /* 0xA0 */
    u8 reserved_A2[0x02];            /* 0xA2..0xA3 */
    u16 flash_flags;                 /* 0xA4 */
    u8 reserved_A6[0x02];            /* 0xA6..0xA7 */
    JfgSlugBossPhaseCtrl *phase_ctrl;/* 0xA8 */
} Wave6aModsBossesJfgSlugBossStateV2;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, anim_state) == 0x0A, "JfgSlugBossState.anim_state offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, target_yaw) == 0x10, "JfgSlugBossState.target_yaw offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, child_obj) == 0x24, "JfgSlugBossState.child_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, active_flags) == 0x5A, "JfgSlugBossState.active_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, target_player) == 0x64, "JfgSlugBossState.target_player offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, pending_flags) == 0xA0, "JfgSlugBossState.pending_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossStateV2, phase_ctrl) == 0xA8, "JfgSlugBossState.phase_ctrl offset mismatch");
#endif

/* Slug boss / level object layout matching JfgObject. */
typedef struct Wave6aModsBossesJfgSlugBossObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x30];       /* 0x18..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    Wave6aModsBossesJfgSlugBossMesh *mesh;      /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    OpaquePtr state;            /* 0x68 */
    u8 reserved_6C[0x18];       /* 0x6C..0x83 */
    s32 runtime_flags;          /* 0x84 */
} Wave6aModsBossesJfgSlugBossObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossObj, pos) == 0x0C, "JfgSlugBossObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossObj, obj_type) == 0x48, "JfgSlugBossObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossObj, mesh) == 0x4C, "JfgSlugBossObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossObj, state) == 0x68, "JfgSlugBossObj.state offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgSlugBossObj, runtime_flags) == 0x84, "JfgSlugBossObj.runtime_flags offset mismatch");
#endif

/* Zero-cast ABI helpers for mod_bosses_8_ops.c. */
static inline Wave6aModsBossesJfgSlugBossObj *jfgSlugObjFromBytes(BytePtr raw) {
    return (Wave6aModsBossesJfgSlugBossObj *)(void *)raw;
}

static inline Wave6aModsBossesJfgSlugBossObj *jfgSlugGetClosestPlayer(void) {
    return (Wave6aModsBossesJfgSlugBossObj *)(intptr_t)squadsGetClosestPlayer();
}

static inline JfgSlugBossPhaseCtrl *jfgSlugPhaseCtrlGlobal(void) {
    return (JfgSlugBossPhaseCtrl *)(void *)&gMod149_maggotbombinit_bss_1;
}

static inline void jfgSlugEnsureNotTargetted(Wave6aModsBossesJfgSlugBossObj *obj) {
    objEnsureNotTargetted((s32)(intptr_t)obj);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B16_H */
