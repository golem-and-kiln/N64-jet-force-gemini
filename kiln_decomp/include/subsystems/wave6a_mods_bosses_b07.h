#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B07_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B07_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/bosses/mod_bosses_4_helpers.c (batch wave6a_mods_bosses_b07).
 */

/* Mizar boss state flags (JfgMizarState::state_flags and action_flags). */
#define MIZAR_FLAG_PHASE2              0x0020
#define MIZAR_FLAG_CUTSCENE            0x0200
#define MIZAR_ACTION_FLAG_HEAVY_DAMAGE 0x1000
#define MIZAR_CTRL_FLAG_ACTIVE         0x0010U
#define MIZAR_OBJ_FLAG_DISABLE_TIMER   0x0400

/* Mizar state machine phases (JfgMizarState::phase). */
#define MIZAR_PHASE_INTRO              0
#define MIZAR_PHASE_P1_STAGE1          1
#define MIZAR_PHASE_P1_STAGE2          2
#define MIZAR_PHASE_P1_STAGE3          3
#define MIZAR_PHASE_P1_STAGE4          4
#define MIZAR_PHASE_P1_STAGE5          5
#define MIZAR_PHASE_P1_STAGE6          6
#define MIZAR_PHASE_P1_STAGE7          7
#define MIZAR_PHASE_P1_STAGE8          8
#define MIZAR_PHASE_P1_STAGE9          9
#define MIZAR_PHASE_P2_STAGE11         11
#define MIZAR_PHASE_P2_STAGE12         12
#define MIZAR_PHASE_P2_STAGE13         13
#define MIZAR_PHASE_P2_STAGE14         14
#define MIZAR_PHASE_COMMON_STEP14      15
#define MIZAR_PHASE_END                255

/* Mizar subphase values (JfgMizarState::subphase). */
#define MIZAR_SUBPHASE_P1_STEP33       1
#define MIZAR_SUBPHASE_P1_STEP34       2
#define MIZAR_SUBPHASE_P2_STEP4        3

/* Mizar attack modes (JfgMizarState::attack_mode). */
#define MIZAR_ATK_MODE_1               1
#define MIZAR_ATK_MODE_2               2
#define MIZAR_ATK_MODE_3               3
#define MIZAR_ATK_MODE_4               4
#define MIZAR_ATK_MODE_5               5
#define MIZAR_ATK_MODE_6               6
#define MIZAR_ATK_MODE_7               7

/* Arena/limb/hit constants. */
#define MIZAR_LIMB_COUNT               11
#define MIZAR_BONE_POS_COUNT           42
#define MIZAR_LIMB5_MTX_COUNT          3
#define MIZAR_LIMB6_MTX_COUNT          9
#define MIZAR_HEIGHT_QUERY_MASK        0x0800
#define MIZAR_HEIGHT_INVALID           (-32000.0f)
#define MIZAR_PLAYER_SPECIAL_CHAR_ID   0x2A
#define MIZAR_HIT_CLEARED_MARKER       0x7D00
#define MIZAR_HEAVY_DAMAGE_THRESHOLD   501
#define MIZAR_ANIM_CMD_SCALE_BIT       0x4000
#define MIZAR_ANIM_CMD_END             0x1000
#define MIZAR_ANIM_SCALE_Q15_UNIT      32768.0f
#define MIZAR_ANIM_U32_LIMIT           4294967296.0f
#define MIZAR_FRAME_RATE_HZ            60.0f

/* Single hit-part record inside JfgMizarMeshHit::parts (stride 0x34). */
typedef struct JfgMizarMeshPart {
    u8 reserved_00[0x2C];      /* 0x00..0x2B */
    s16 pending_damage;        /* 0x2C */
    u8 reserved_2E[0x06];      /* 0x2E..0x33 */
} JfgMizarMeshPart;

STATIC_ASSERT(offsetof(JfgMizarMeshPart, pending_damage) == 0x2C, "JfgMizarMeshPart.pending_damage offset mismatch");
STATIC_ASSERT(sizeof(JfgMizarMeshPart) == 0x34, "JfgMizarMeshPart must be 52 bytes");

/* Mesh collision/hit descriptor attached to Mizar's object (mizar_obj->mesh_hit). */
typedef struct JfgMizarMeshHit {
    u8 reserved_00[0x06];      /* 0x00..0x05 */
    s16 hit_state;             /* 0x06 */
    u8 reserved_08[0x38];      /* 0x08..0x3F */
    JfgMizarMeshPart *parts;   /* 0x40 */
} JfgMizarMeshHit;

STATIC_ASSERT(offsetof(JfgMizarMeshHit, hit_state) == 0x06, "JfgMizarMeshHit.hit_state offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarMeshHit, parts) == 0x40, "JfgMizarMeshHit.parts offset mismatch");
#endif

/* Active model instance referenced by mizar_obj->model_insts[mizar_obj->model_idx]. */
typedef struct JfgMizarModelInst {
    OpaquePtr anim_data;          /* 0x00 */
    u8 reserved_04[0x06];         /* 0x04..0x09 */
    s8 tex_anim_flag;             /* 0x0A */
    s8 mtx_array_idx;             /* 0x0B */
    u8 reserved_0C[0x04];         /* 0x0C..0x0F */
    JfgMtx44Cols *mtx_arrays[2];  /* 0x10 */
} JfgMizarModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarModelInst, tex_anim_flag) == 0x0A, "JfgMizarModelInst.tex_anim_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarModelInst, mtx_array_idx) == 0x0B, "JfgMizarModelInst.mtx_array_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarModelInst, mtx_arrays) == 0x10, "JfgMizarModelInst.mtx_arrays offset mismatch");
#endif

/* Player state fields inspected by Mizar boss logic (player->state + 0x568). */
typedef struct JfgMizarPlayerState {
    u8 reserved_00[0x568];     /* 0x000..0x567 */
    u8 char_id;                /* 0x568 */
} JfgMizarPlayerState;

STATIC_ASSERT(offsetof(JfgMizarPlayerState, char_id) == 0x568, "JfgMizarPlayerState.char_id offset mismatch");

/* Minimal player object wrapper exposing state pointer at +0x68. */
typedef struct Wave6aModsBossesJfgMizarPlayerObj {
    u8 reserved_00[0x68];      /* 0x00..0x67 */
    JfgMizarPlayerState *state;/* 0x68 */
} Wave6aModsBossesJfgMizarPlayerObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarPlayerObj, state) == 0x68, "JfgMizarPlayerObj.state offset mismatch");
#endif

/* Mizar boss runtime state block (mizar_obj->state at +0x68). */
typedef struct Wave6aModsBossesJfgMizarStateV3 {
    u8 reserved_00[0x18];      /* 0x00..0x17 */
    f32 timer;                 /* 0x18 */
    s32 trigger_mask;          /* 0x1C */
    u8 reserved_20[0x28];      /* 0x20..0x47 */
    s32 state_flags;           /* 0x48 */
    s32 reserved_4C;           /* 0x4C */
    s32 action_flags;          /* 0x50 */
    s16 reserved_54;           /* 0x54 */
    u8 reserved_56[0x0A];      /* 0x56..0x5F */
    u16 control_flags;         /* 0x60 */
    u8 reserved_62[0x2E];      /* 0x62..0x8F */
    s16 prev_rot_x;            /* 0x90 */
    s16 prev_rot_y;            /* 0x92 */
    s16 prev_rot_z;            /* 0x94 */
    s16 body_rot_x;            /* 0x96 */
    s16 body_rot_y;            /* 0x98 */
    s16 body_rot_z;            /* 0x9A */
    u8 reserved_9C[0x0C];      /* 0x9C..0xA7 */
    s16 subphase;              /* 0xA8 */
    s16 phase;                 /* 0xAA */
    u8 reserved_AC[0x04];      /* 0xAC..0xAF */
    u16 attack_mode;           /* 0xB0 */
    u8 reserved_B2[0x16];      /* 0xB2..0xC7 */
    s32 frame_damage;          /* 0xC8 */
} Wave6aModsBossesJfgMizarStateV3;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, timer) == 0x18, "JfgMizarState.timer offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, trigger_mask) == 0x1C, "JfgMizarState.trigger_mask offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, state_flags) == 0x48, "JfgMizarState.state_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, action_flags) == 0x50, "JfgMizarState.action_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, control_flags) == 0x60, "JfgMizarState.control_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, prev_rot_x) == 0x90, "JfgMizarState.prev_rot_x offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, body_rot_x) == 0x96, "JfgMizarState.body_rot_x offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, subphase) == 0xA8, "JfgMizarState.subphase offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, phase) == 0xAA, "JfgMizarState.phase offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, attack_mode) == 0xB0, "JfgMizarState.attack_mode offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV3, frame_damage) == 0xC8, "JfgMizarState.frame_damage offset mismatch");

/* Mizar boss object layout matching JfgObject offsets. */
typedef struct JfgMizarObject {
    s16 rot_x;                        /* 0x00 */
    s16 rot_y;                        /* 0x02 */
    s16 rot_z;                        /* 0x04 */
    s16 flags_06;                     /* 0x06 */
    u8 reserved_08[0x32];             /* 0x08..0x39 */
    s8 model_idx;                     /* 0x3A */
    s8 cur_anim_id;                   /* 0x3B */
    u8 reserved_3C[0x10];             /* 0x3C..0x4B */
    JfgMizarMeshHit *mesh_hit;        /* 0x4C */
    s32 reserved_50;                  /* 0x50 */
    OpaquePtr light_ptr;              /* 0x54 */
    u8 reserved_58[0x10];             /* 0x58..0x67 */
    Wave6aModsBossesJfgMizarStateV3 *state;             /* 0x68 */
    JfgMizarModelInst **model_insts;  /* 0x6C */
    u8 reserved_70[0x14];             /* 0x70..0x83 */
    s32 trigger_mask;                 /* 0x84 */
} JfgMizarObject;

STATIC_ASSERT(offsetof(JfgMizarObject, flags_06) == 0x06, "JfgMizarObject.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObject, model_idx) == 0x3A, "JfgMizarObject.model_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarObject, mesh_hit) == 0x4C, "JfgMizarObject.mesh_hit offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObject, light_ptr) == 0x54, "JfgMizarObject.light_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObject, state) == 0x68, "JfgMizarObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObject, model_insts) == 0x6C, "JfgMizarObject.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarObject, trigger_mask) == 0x84, "JfgMizarObject.trigger_mask offset mismatch");
#endif

/* Static limb configuration table entry at gMod068_mizarinit_data_15 (12 bytes). */
typedef struct JfgMizarLimbConfig {
    s16 bone_idx;              /* 0x00 */
    s16 reserved_02;           /* 0x02 */
    s16 hit_part_start;        /* 0x04 */
    s16 hit_part_end;          /* 0x06 */
    s32 reserved_08;           /* 0x08 */
} JfgMizarLimbConfig;

STATIC_ASSERT(offsetof(JfgMizarLimbConfig, hit_part_start) == 0x04, "JfgMizarLimbConfig.hit_part_start offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLimbConfig, hit_part_end) == 0x06, "JfgMizarLimbConfig.hit_part_end offset mismatch");
STATIC_ASSERT(sizeof(JfgMizarLimbConfig) == 0x0C, "JfgMizarLimbConfig must be 12 bytes");

/* Per-limb runtime state entry at gMod068_mizarinit_bss_18 (32 bytes). */
typedef struct JfgMizarLimbState {
    s16 target_rot_x;          /* 0x00 */
    s16 target_rot_y;          /* 0x02 */
    s16 target_rot_z;          /* 0x04 */
    s16 cur_rot_x;             /* 0x06 */
    s16 cur_rot_y;             /* 0x08 */
    s16 cur_rot_z;             /* 0x0A */
    f32 scale;                 /* 0x0C */
    s16 hp;                    /* 0x10 */
    s8 hit_flash_flag;         /* 0x12 */
    s8 hit_enabled;            /* 0x13 */
    f32 rot_x_decay;           /* 0x14 */
    f32 rot_y_decay;           /* 0x18 */
    f32 rot_z_decay;           /* 0x1C */
} JfgMizarLimbState;

STATIC_ASSERT(offsetof(JfgMizarLimbState, cur_rot_x) == 0x06, "JfgMizarLimbState.cur_rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLimbState, scale) == 0x0C, "JfgMizarLimbState.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLimbState, hp) == 0x10, "JfgMizarLimbState.hp offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLimbState, hit_flash_flag) == 0x12, "JfgMizarLimbState.hit_flash_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLimbState, hit_enabled) == 0x13, "JfgMizarLimbState.hit_enabled offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarLimbState, rot_x_decay) == 0x14, "JfgMizarLimbState.rot_x_decay offset mismatch");
STATIC_ASSERT(sizeof(JfgMizarLimbState) == 0x20, "JfgMizarLimbState must be 32 bytes");

/* Typed overlay global accessors. */

static inline JfgMizarObject *mizarObjFromOpaque(OpaquePtr raw) {
    return raw;
}

static inline Wave6aModsBossesJfgMizarPlayerObj *mizarGetPlayerObject(s32 player_no) {
    return (Wave6aModsBossesJfgMizarPlayerObj *)(uintptr_t)(u32)objGetPlayerNo(player_no);
}

static inline s16 *mizarGetGroundHeightDirtyPtr(void) {
    return (s16 *)(void *)&gMod068_mizarinit_data_44;
}

static inline const Vec3f *mizarGetArenaCenter(void) {
    return (const Vec3f *)(const void *)&gMod068_mizarinit_bss_88;
}

static inline f32 mizarReadFirstHeight(BytePtr hit_table_raw) {
    const f32 *const *ptrs = (const f32 *const *)(const void *)hit_table_raw;
    return *ptrs[0];
}

static inline const JfgMizarLimbConfig *mizarGetLimbConfigs(void) {
    return (const JfgMizarLimbConfig *)(const void *)&gMod068_mizarinit_data_15;
}

static inline JfgMizarLimbState *mizarGetLimbStates(void) {
    return (JfgMizarLimbState *)(void *)&gMod068_mizarinit_bss_18;
}

static inline s16 *mizarGetAnimCmdBuf(void) {
    return (s16 *)(void *)&gMod068_mizarinit_bss_2;
}

static inline s16 *mizarGetAnimCmdCursor(void) {
    return gMod068_mizarinit_bss_1;
}

static inline void mizarSetAnimCmdCursor(s16 *cursor) {
    gMod068_mizarinit_bss_1 = cursor;
}

static inline Vec3f *mizarGetBonePositions(void) {
    return (Vec3f *)(void *)&gMod068_mizarinit_bss_70;
}

static inline JfgMtx44Cols *mizarGetLimb2Mtx(void) {
    return (JfgMtx44Cols *)(void *)&gMod068_mizarinit_bss_6;
}

static inline JfgMtx44Cols *mizarGetLimb3Mtx(void) {
    return (JfgMtx44Cols *)(void *)&gMod068_mizarinit_bss_8;
}

static inline JfgMtx44Cols *mizarGetLimb4Mtx(void) {
    return (JfgMtx44Cols *)(void *)&gMod068_mizarinit_bss_15;
}

static inline JfgMtx44Cols *mizarGetLimb5MtxArray(void) {
    return (JfgMtx44Cols *)(void *)&gMod068_mizarinit_bss_13;
}

static inline JfgMtx44Cols *mizarGetLimb6MtxArray(void) {
    return (JfgMtx44Cols *)(void *)&gMod068_mizarinit_bss_11;
}

static inline void mizarCopyMtxRotCols(JfgMtx44Cols *dst, const JfgMtx44Cols *src) {
    dst->col0 = src->col0;
    dst->col1 = src->col1;
    dst->col2 = src->col2;
}

static inline s16 mizarFloatScaleToQ15(f32 scale) {
    f32 scaled = scale * MIZAR_ANIM_SCALE_Q15_UNIT;
    if ((scaled < 0.0f) || (scaled >= MIZAR_ANIM_U32_LIMIT)) {
        return -1;
    }
    return (s16)(u32)scaled;
}

/* Zero-cast ABI adapters bridging game_api.h parameter types. */

static inline s32 mizarF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 mizarPtrToF32Bits(const void *ptr) {
    u32 addr = (u32)(uintptr_t)ptr;
    f32 out = 0.0f;
    memcpy(&out, &addr, sizeof(out));
    return out;
}

static inline OpaquePtr mizarF32ToOpaqueBits(f32 val) {
    s32 bits = mizarF32ToS32Bits(val);
    return (OpaquePtr)(intptr_t)bits;
}

static inline void mizarCallStep14(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_14(obj, state, (f32)delta_ticks, delta_f);
}

static inline void mizarCallStep16(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_16((s32)(intptr_t)obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep17(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_17(obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep19(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_19(obj, state, (OpaquePtr)(intptr_t)delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep21(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_21(obj, state, (OpaquePtr)(intptr_t)delta_ticks, delta_f);
}

static inline void mizarCallStep23(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_23(obj, state, delta_ticks, mizarF32ToOpaqueBits(delta_f));
}

static inline void mizarCallStep25(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_25(obj, state, delta_ticks, mizarF32ToOpaqueBits(delta_f));
}

static inline void mizarCallStep26(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_26(obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep28(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_28(obj, state, (OpaquePtr)(intptr_t)delta_ticks, delta_f);
}

static inline void mizarCallStep30(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_30(obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep31(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_31(obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep32(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_32(obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep33(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_33(obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep34(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_34(obj, state, delta_ticks, delta_f);
}

static inline void mizarCallStep35(Wave6aModsBossesJfgMizarStateV3 *state, OpaquePtr anim_data, JfgMizarModelInst *model_inst) {
    mizarinit_step_35(state, (s32)(intptr_t)anim_data, model_inst);
}

static inline void mizarCallStep36(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, OpaquePtr anim_data, JfgMizarModelInst *model_inst) {
    mizarinit_step_36(obj, state, anim_data, (s32)(intptr_t)model_inst);
}

static inline void mizarCallStep37(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    s32 delta_ticks,
    f32 delta_f
) {
    mizarinit_step_37(obj, state, (s32)(intptr_t)anim_data, model_inst, delta_ticks, delta_f);
}

static inline void mizarCallStep38(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    s32 delta_ticks,
    f32 delta_f
) {
    mizarinit_step_38(obj, state, (s32)(intptr_t)anim_data, model_inst, delta_ticks, delta_f);
}

static inline void mizarCallStep39(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    f32 delta_f
) {
    mizarinit_step_39(obj, state, (s32)(intptr_t)anim_data, model_inst, delta_f);
}

static inline void mizarCallStep40(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    s32 delta_ticks,
    f32 delta_f
) {
    mizarinit_step_40(obj, state, (s32)(intptr_t)anim_data, model_inst, delta_ticks, delta_f);
}

static inline void mizarCallStep41(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    s32 delta_ticks,
    f32 delta_f
) {
    mizarinit_step_41(obj, state, (s32)(intptr_t)anim_data, model_inst, delta_ticks, delta_f);
}

static inline void mizarCallStep42(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    f32 delta_f
) {
    mizarinit_step_42(obj, state, (s32)(intptr_t)anim_data, (s32)(intptr_t)model_inst, delta_f);
}

static inline void mizarCallStep43(
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    f32 delta_f
) {
    mizarinit_step_43(state, (s32)(intptr_t)anim_data, (s32)(intptr_t)model_inst, delta_f);
}

static inline void mizarCallStep44(
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    f32 delta_f
) {
    mizarinit_step_44(state, (s32)(intptr_t)anim_data, (s32)(intptr_t)model_inst, delta_f);
}

static inline void mizarCallStep45(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_45((s32)(intptr_t)obj, state, delta_ticks, mizarF32ToS32Bits(delta_f));
}

static inline void mizarCallStep46(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    f32 delta_f
) {
    mizarinit_step_46(obj, state, anim_data, (BytePtr *)(void *)model_inst, delta_f);
}

static inline void mizarCallStep47(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    s32 delta_ticks
) {
    mizarinit_step_47(obj, state, (s32)(intptr_t)anim_data, (s32)(intptr_t)model_inst, delta_ticks);
}

static inline void mizarCallStep50(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    s32 delta_ticks
) {
    mizarinit_step_50(obj, state, (s32)(intptr_t)anim_data, model_inst, delta_ticks);
}

static inline void mizarCallStep51(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst,
    f32 delta_f
) {
    mizarinit_step_51((s32)(intptr_t)obj, state, anim_data, model_inst, delta_f);
}

static inline void mizarCallStep52(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst
) {
    mizarinit_step_52(obj, state, (s32)(intptr_t)anim_data, (s32)(intptr_t)model_inst);
}

static inline void mizarCallStep53(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst
) {
    mizarinit_step_53(obj, state, (s32)(intptr_t)anim_data, model_inst);
}

static inline void mizarCallStep54(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst
) {
    mizarinit_step_54(obj, state, (s32)(intptr_t)anim_data, model_inst);
}

static inline void mizarCallStep55(
    JfgMizarObject *obj,
    Wave6aModsBossesJfgMizarStateV3 *state,
    OpaquePtr anim_data,
    JfgMizarModelInst *model_inst
) {
    mizarinit_step_55((s32)(intptr_t)obj, state, (s32)(intptr_t)anim_data, model_inst);
}

static inline void mizarCallStep57(JfgMizarObject *obj, Wave6aModsBossesJfgMizarStateV3 *state, s32 delta_ticks, f32 delta_f) {
    mizarinit_step_57(mizarPtrToF32Bits(obj), state, delta_ticks, delta_f);
}

static inline void mizarGenAnimMatrices(
    JfgMizarModelInst *model_inst,
    OpaquePtr anim_data,
    JfgMizarObject *obj,
    f32 scale,
    f32 blend
) {
    modGenAnimMatrices((BytePtr)(void *)model_inst, anim_data, obj, scale, blend);
}

static inline void mizarLightObject(
    JfgMizarObject *obj,
    JfgMizarModelInst *model_inst,
    const JfgMtx44Cols *bone_matrices
) {
    s32 *raw_mtx = (s32 *)(uintptr_t)bone_matrices;
    lightObject(obj, model_inst, obj->light_ptr, raw_mtx);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B07_H */
