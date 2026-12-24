#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B10_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B10_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/bosses/mod_bosses_6_ext.c and
 * src/game/modules/bosses/mod_bosses_6_extra.c (batch wave6a_mods_bosses_b10).
 */

/* Mizar part / effect / sound IDs and bitmasks. */
#define JFG_MIZAR_OBJ_SHIELD           0x59
#define JFG_MIZAR_OBJ_DEBRIS           0x64
#define JFG_MIZAR_OBJ_ELECTRO          0x7A
#define JFG_MIZAR_OBJ_HAND_BIT         0x339

#define JFG_MIZAR_DEBRIS_FLAGS         0x20
#define JFG_MIZAR_DEBRIS_COUNT         4
#define JFG_MIZAR_HAND_BIT_COUNT       9
#define JFG_MIZAR_ELECTRO_COUNT        3
#define JFG_MIZAR_BLOOD_BURST_COUNT    8

#define JFG_MIZAR_TEX_MATCH_MASK       0xFFU
#define JFG_MIZAR_TEX_TARGET_ID        0x1BU
#define JFG_MIZAR_TEX_FRAME_LIMIT      3

#define JFG_MIZAR_FLAG_ARM_RIGHT       0x0040
#define JFG_MIZAR_FLAG_ARM_LEFT        0x0080
#define JFG_MIZAR_FLAG_SHIELD_ACTIVE   0x0100

#define JFG_MIZAR_EVENT_ARM_RIGHT_HIT  0x0800
#define JFG_MIZAR_EVENT_ARM_LEFT_HIT   0x1000
#define JFG_MIZAR_EVENT_SHIELD_BREAK   0x2000

#define JFG_MIZAR_TRIG_RIGHT_ARM       0x2800
#define JFG_MIZAR_TRIG_LEFT_ARM        0x5000

#define JFG_MIZAR_ANIM_SHIELD_BLEED    0x2F
#define JFG_MIZAR_ANIM_RIGHT_BLEED     0x25
#define JFG_MIZAR_ANIM_LEFT_BLEED      0x26

#define JFG_MIZAR_BONE_HEAD            4
#define JFG_MIZAR_BONE_SHIELD          15
#define JFG_MIZAR_BONE_RIGHT_ARM_A     32
#define JFG_MIZAR_BONE_RIGHT_ARM_B     33
#define JFG_MIZAR_BONE_RIGHT_ARM_C     34
#define JFG_MIZAR_BONE_RIGHT_SHOULDER  35
#define JFG_MIZAR_BONE_LEFT_SHOULDER   36
#define JFG_MIZAR_BONE_RIGHT_ELBOW     37
#define JFG_MIZAR_BONE_LEFT_ELBOW      38

#define JFG_MIZAR_SND_SHIELD_HUM       0x1C7U
#define JFG_MIZAR_SND_SHIELD_BREAK     0x97U
#define JFG_MIZAR_SND_LIMB_EXPLODE     0xD1U

#define JFG_MIZAR_EXPLOSION_SHIELD     0x12
#define JFG_MIZAR_EXPLOSION_LIMB       3
#define JFG_MIZAR_EXPLOSION_SCALE      0x64

#define JFG_MIZAR_DOPPLER_SPEED_REF    60.0f
#define JFG_MIZAR_PITCH_BASE_SCALE     100.0f
#define JFG_MIZAR_HALF_TURN            0x8000
#define JFG_MIZAR_BLOOD_SPREAD         0x2000
#define JFG_MIZAR_BLOOD_SPEED_MIN      0x32
#define JFG_MIZAR_BLOOD_SPEED_MAX      0x64
#define JFG_MIZAR_BLOOD_SCALE          2.0f
#define JFG_MIZAR_BLOOD_TYPE           4
#define JFG_MIZAR_LIMB_RIGHT_ARM       6
#define JFG_MIZAR_LIMB_LEFT_ARM        5
#define JFG_MIZAR_LIMB_SHIELD          4

/* Light intensity block pointed to by JfgMizarObj::light_54. */
typedef struct JfgMizarLight {
    f32 intensity_00; /* 0x00 */
} JfgMizarLight;

/* Mizar boss object layout matching JfgObject offsets. */
typedef struct Wave6aModsBossesJfgMizarObjV4 {
    s16 rot_x;                        /* 0x00 */
    s16 rot_y;                        /* 0x02 */
    s16 rot_z;                        /* 0x04 */
    s16 flags_06;                     /* 0x06 */
    f32 scale;                        /* 0x08 */
    Vec3f pos;                        /* 0x0C..0x17 */
    u8 reserved_18[0x10];             /* 0x18..0x27 */
    f32 anim_timer_28;                /* 0x28 */
    u8 reserved_2C[0x0F];             /* 0x2C..0x3A */
    s8 anim_id;                       /* 0x3B */
    OpaquePtr sub_data;               /* 0x3C */
    u8 reserved_40[0x14];             /* 0x40..0x53 */
    const JfgMizarLight *light_54;    /* 0x54 */
    u8 reserved_58[0x10];             /* 0x58..0x67 */
    OpaquePtr state;                  /* 0x68 */
} Wave6aModsBossesJfgMizarObjV4;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV4, pos) == 0x0C, "JfgMizarObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV4, anim_timer_28) == 0x28, "JfgMizarObj.anim_timer_28 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV4, anim_id) == 0x3B, "JfgMizarObj.anim_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV4, sub_data) == 0x3C, "JfgMizarObj.sub_data offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV4, light_54) == 0x54, "JfgMizarObj.light_54 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV4, state) == 0x68, "JfgMizarObj.state offset mismatch");
#endif

/* 8-byte texture slot inside JfgMizarModelInst::tex_slots_74. */
typedef struct JfgMizarTexSlot {
    s16 frame_00;       /* 0x00 */
    s16 reserved_02;    /* 0x02 */
    u32 flags_04;       /* 0x04 */
} JfgMizarTexSlot;

STATIC_ASSERT(sizeof(JfgMizarTexSlot) == 8, "JfgMizarTexSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMizarTexSlot, flags_04) == 0x04, "JfgMizarTexSlot.flags_04 offset mismatch");

/* Animation metadata header read by mizarinit_step_51. */
typedef struct Wave6aModsBossesJfgMizarAnimData {
    u8 reserved_00[0x2C]; /* 0x00..0x2B */
    u8 tex_count_2C;      /* 0x2C */
} Wave6aModsBossesJfgMizarAnimData;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarAnimData, tex_count_2C) == 0x2C, "JfgMizarAnimData.tex_count_2C offset mismatch");

/* Model instance block passed to mizarinit_step_51..55. */
typedef struct Wave6aModsBossesJfgMizarModelInst {
    u8 reserved_00[0x68];          /* 0x00..0x67 */
    Vec3f *bones_68;               /* 0x68 */
    u8 reserved_6C[0x08];          /* 0x6C..0x73 */
    JfgMizarTexSlot *tex_slots_74; /* 0x74 */
} Wave6aModsBossesJfgMizarModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInst, bones_68) == 0x68, "JfgMizarModelInst.bones_68 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInst, tex_slots_74) == 0x74, "JfgMizarModelInst.tex_slots_74 offset mismatch");
#endif

/* Mizar boss runtime state structure (at mizar_obj->state). */
typedef struct Wave6aModsBossesJfgMizarStateV6 {
    u8 reserved_00[0x0F];    /* 0x00..0x0E */
    u8 variant_0F;           /* 0x0F */
    u8 reserved_10[0x08];    /* 0x10..0x17 */
    f32 timer_18;            /* 0x18 */
    s32 trigger_mask_1C;     /* 0x1C */
    u8 reserved_20[0x18];    /* 0x20..0x37 */
    f32 pitch_scale_38;      /* 0x38 */
    u8 reserved_3C[0x0C];    /* 0x3C..0x47 */
    s32 flags_48;            /* 0x48 */
    s32 anim_events_4C;      /* 0x4C */
    s32 action_flags_50;     /* 0x50 */
    s16 snd_stop_54;         /* 0x54 */
    s16 snd_bone_idx_56;     /* 0x56 */
    s32 snd_handle_58;       /* 0x58 */
    s32 snd_handle_5C;       /* 0x5C */
    u8 reserved_60[0x04];    /* 0x60..0x63 */
    f32 prev_cam_dist_64;    /* 0x64 */
    f32 doppler_pitch_68;    /* 0x68 */
    s32 snd_handle_6C;       /* 0x6C */
    s32 snd_handle_70;       /* 0x70 */
    f32 tex_timer_74;        /* 0x74 */
    s16 tex_dir_78;          /* 0x78 */
    s16 tex_frame_7A;        /* 0x7A */
    s16 tex_base_7C;         /* 0x7C */
    u8 reserved_7E[0x04];    /* 0x7E..0x81 */
    s8 snd_active_82;        /* 0x82 */
    u8 reserved_83[0x33];    /* 0x83..0xB5 */
    s16 wing_hit_flag_B6;    /* 0xB6 */
} Wave6aModsBossesJfgMizarStateV6;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, variant_0F) == 0x0F, "JfgMizarState.variant_0F offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, timer_18) == 0x18, "JfgMizarState.timer_18 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, trigger_mask_1C) == 0x1C, "JfgMizarState.trigger_mask_1C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, pitch_scale_38) == 0x38, "JfgMizarState.pitch_scale_38 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, flags_48) == 0x48, "JfgMizarState.flags_48 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, anim_events_4C) == 0x4C, "JfgMizarState.anim_events_4C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, action_flags_50) == 0x50, "JfgMizarState.action_flags_50 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_stop_54) == 0x54, "JfgMizarState.snd_stop_54 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_bone_idx_56) == 0x56, "JfgMizarState.snd_bone_idx_56 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_handle_58) == 0x58, "JfgMizarState.snd_handle_58 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_handle_5C) == 0x5C, "JfgMizarState.snd_handle_5C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, prev_cam_dist_64) == 0x64, "JfgMizarState.prev_cam_dist_64 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, doppler_pitch_68) == 0x68, "JfgMizarState.doppler_pitch_68 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_handle_6C) == 0x6C, "JfgMizarState.snd_handle_6C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_handle_70) == 0x70, "JfgMizarState.snd_handle_70 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, tex_timer_74) == 0x74, "JfgMizarState.tex_timer_74 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, tex_dir_78) == 0x78, "JfgMizarState.tex_dir_78 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, tex_frame_7A) == 0x7A, "JfgMizarState.tex_frame_7A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, tex_base_7C) == 0x7C, "JfgMizarState.tex_base_7C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, snd_active_82) == 0x82, "JfgMizarState.snd_active_82 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV6, wing_hit_flag_B6) == 0xB6, "JfgMizarState.wing_hit_flag_B6 offset mismatch");

/* 48-byte parameter block passed to mizarHandBitInit. */
typedef struct JfgMizarHandBitInitParams {
    s16 type_id;        /* 0x00 */
    s8 reserved_02;     /* 0x02 */
    s8 active;          /* 0x03 */
    s16 pos_x;          /* 0x04 */
    s16 pos_y;          /* 0x06 */
    s16 pos_z;          /* 0x08 */
    s16 rot_x;          /* 0x0A */
    s16 rot_y;          /* 0x0C */
    s16 rot_z;          /* 0x0E */
    f32 dir_x;          /* 0x10 */
    f32 dir_y;          /* 0x14 */
    f32 dir_z;          /* 0x18 */
    f32 rot_vel_y;      /* 0x1C */
    f32 rot_vel_z;      /* 0x20 */
    f32 speed;          /* 0x24 */
    f32 rot_vel_x;      /* 0x28 */
    JfgMtx44Cols *mtx;  /* 0x2C */
} JfgMizarHandBitInitParams;

STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, active) == 0x03, "JfgMizarHandBitInitParams.active offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, pos_x) == 0x04, "JfgMizarHandBitInitParams.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, rot_x) == 0x0A, "JfgMizarHandBitInitParams.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, dir_x) == 0x10, "JfgMizarHandBitInitParams.dir_x offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, rot_vel_y) == 0x1C, "JfgMizarHandBitInitParams.rot_vel_y offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, speed) == 0x24, "JfgMizarHandBitInitParams.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, rot_vel_x) == 0x28, "JfgMizarHandBitInitParams.rot_vel_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarHandBitInitParams, mtx) == 0x2C, "JfgMizarHandBitInitParams.mtx offset mismatch");
STATIC_ASSERT(sizeof(JfgMizarHandBitInitParams) == 0x30, "JfgMizarHandBitInitParams must be 48 bytes");
#endif

/* 32-byte object setup descriptor for spawned Mizar debris parts. */
typedef struct JfgMizarDebrisSetup {
    s16 type_id;        /* 0x00 */
    s8 flags_02;        /* 0x02 */
    s8 flags_03;        /* 0x03 */
    s16 pos_x;          /* 0x04 */
    s16 pos_y;          /* 0x06 */
    s16 pos_z;          /* 0x08 */
    s16 reserved_0A;    /* 0x0A */
    OpaquePtr owner_0C; /* 0x0C */
    s16 rot_x_min;      /* 0x10 */
    s16 rot_x_max;      /* 0x12 */
    s16 rot_y_min;      /* 0x14 */
    s16 rot_y_max;      /* 0x16 */
    s16 rot_z_min;      /* 0x18 */
    s16 rot_z_max;      /* 0x1A */
    s32 part_id;        /* 0x1C */
} JfgMizarDebrisSetup;

STATIC_ASSERT(offsetof(JfgMizarDebrisSetup, pos_x) == 0x04, "JfgMizarDebrisSetup.pos_x offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarDebrisSetup, owner_0C) == 0x0C, "JfgMizarDebrisSetup.owner_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDebrisSetup, rot_x_min) == 0x10, "JfgMizarDebrisSetup.rot_x_min offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDebrisSetup, rot_z_max) == 0x1A, "JfgMizarDebrisSetup.rot_z_max offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarDebrisSetup, part_id) == 0x1C, "JfgMizarDebrisSetup.part_id offset mismatch");
STATIC_ASSERT(sizeof(JfgMizarDebrisSetup) == 0x20, "JfgMizarDebrisSetup must be 32 bytes");
#endif

/* Debris descriptor entry for shield break spawning in mizarinit_step_52. */
typedef struct JfgMizarDebrisSpec {
    s32 part_id;
    s16 rot_x_min;
    s16 rot_x_max;
    s16 rot_y_min;
    s16 rot_y_max;
    s16 rot_z_min;
    s16 rot_z_max;
    OpaquePtr *slot_out;
} JfgMizarDebrisSpec;

/* Action-flag to 3D sound lookup entry for mizarinit_step_55. */
typedef struct JfgMizarSndActionEntry {
    u32 mask;
    s16 bone_idx;
    u16 sfx_id;
    u8 snd_flags;
    u8 set_timer;
} JfgMizarSndActionEntry;

/* Zero-cast ABI helpers and typed global accessors. */
static inline s32 jfgMizarFloatBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgMizarOpaqueFromS32(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline Wave6aModsBossesJfgMizarObjV4 *jfgMizarObjFromOpaque(OpaquePtr raw) {
    return (Wave6aModsBossesJfgMizarObjV4 *)raw;
}

static inline Vec3f *jfgMizarVec3Array(s32 *base) {
    return (Vec3f *)(void *)base;
}

static inline OpaquePtr *jfgMizarOpaqueArray(s32 *base) {
    return (OpaquePtr *)(void *)base;
}

static inline JfgMtx44Cols *jfgMizarMtxArray(s32 *base) {
    return (JfgMtx44Cols *)(void *)base;
}

static inline s16 *jfgMizarHandParamsAsS16(JfgMizarHandBitInitParams *params) {
    return (s16 *)(void *)params;
}

static inline s16 *jfgMizarDebrisSetupAsS16(JfgMizarDebrisSetup *setup) {
    return (s16 *)(void *)setup;
}

/*
 * game_api.h declares alCents2Ratio as (f32, s32, s32), while the binary
 * implementation reads the integer cents argument from $a0 (the 2nd slot here).
 */
static inline f32 jfgMizarAlCents2Ratio(s32 cents) {
    return alCents2Ratio(JFG_MIZAR_DOPPLER_SPEED_REF, cents, 0);
}

/*
 * 0x810CC2C4 sits immediately after gMod068_mizarinit_data_101 (0x810CC2C0)
 * and is not split into its own symbol in symbol_addrs.txt.
 */
static inline f32 jfgMizarGetMinDopplerPitch(void) {
    const f32 *pitch_bounds = &gMod068_mizarinit_data_101;
    return pitch_bounds[1];
}

/* Shared normalized direction helper returning unit vector from src to dst. */
static inline Vec3f jfgMizarNormalizedDir(const Vec3f *src, const Vec3f *dst) {
    Vec3f diff;
    f32 len;

    diff.x = dst->x - src->x;
    diff.y = dst->y - src->y;
    diff.z = dst->z - src->z;
    len = sqrtf((diff.x * diff.x) + (diff.y * diff.y) + (diff.z * diff.z));
    diff.x /= len;
    diff.y /= len;
    diff.z /= len;
    return diff;
}

/* Shared helper emitting 8 directional blood spurts around a base direction. */
static inline void jfgMizarEmitBloodBurst(
    const Wave6aModsBossesJfgMizarObjV4 *mizar_obj,
    const Vec3f *origin,
    const Vec3f *dir,
    f32 speed_scale
) {
    s16 base_yaw = (s16)(Arctanf(dir->x, dir->z) + JFG_MIZAR_HALF_TURN);
    s16 base_pitch = (s16)Arctanf(dir->y, sqrtf((dir->x * dir->x) + (dir->z * dir->z)));
    s32 blood_color = (s32)(mizar_obj->light_54->intensity_00 * 255.0f);
    s32 i;

    for (i = 0; i < JFG_MIZAR_BLOOD_BURST_COUNT; i += 1) {
        s16 angles[2];
        Vec3f vel;

        angles[0] = (s16)(mathRnd(-JFG_MIZAR_BLOOD_SPREAD, JFG_MIZAR_BLOOD_SPREAD) + base_yaw);
        angles[1] = (s16)(mathRnd(-JFG_MIZAR_BLOOD_SPREAD, JFG_MIZAR_BLOOD_SPREAD) + base_pitch);
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = (f32)mathRnd(JFG_MIZAR_BLOOD_SPEED_MIN, JFG_MIZAR_BLOOD_SPEED_MAX) * speed_scale;
        mathOneFloatPY(angles, &vel);
        bloodSpurtAdd(
            origin->x,
            origin->y,
            origin->z,
            vel.x,
            vel.y,
            vel.z,
            blood_color,
            JFG_MIZAR_BLOOD_TYPE,
            JFG_MIZAR_BLOOD_SCALE
        );
    }
}

/* Shared helper emitting a single directional blood spurt along a direction. */
static inline void jfgMizarEmitSingleBloodSpurt(
    const Wave6aModsBossesJfgMizarObjV4 *mizar_obj,
    const Vec3f *origin,
    const Vec3f *dir,
    f32 speed_scale
) {
    s32 blood_color = (s32)(mizar_obj->light_54->intensity_00 * 255.0f);
    f32 speed = (f32)mathRnd(JFG_MIZAR_BLOOD_SPEED_MIN, JFG_MIZAR_BLOOD_SPEED_MAX) * speed_scale;

    bloodSpurtAdd(
        origin->x,
        origin->y,
        origin->z,
        dir->x * speed,
        dir->y * speed,
        dir->z * speed,
        blood_color,
        JFG_MIZAR_BLOOD_TYPE,
        JFG_MIZAR_BLOOD_SCALE
    );
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B10_H */
