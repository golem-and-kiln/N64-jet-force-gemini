#ifndef SUBSYSTEMS_WAVE6A_MODS_BOSSES_B12_H
#define SUBSYSTEMS_WAVE6A_MODS_BOSSES_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "subsystems/wave1_pilot_b00.h"
#include "game_api.h"

/*
 * Typed structures, animation-rate rodata, constants, and zero-cast ABI adapters for
 * src/game/modules/bosses/mod_bosses_7.c and
 * src/game/modules/bosses/mod_bosses_7_ext.c (batch wave6a_mods_bosses_b12).
 */

/* Mizar animation IDs and event/state bitflags. */
#define JFG_MIZAR_ANIM_RATE_COUNT            51
#define JFG_MIZAR_ANIM_NONE                  (-1)
#define JFG_MIZAR_ANIM_NEXT_2                2
#define JFG_MIZAR_ANIM_NEXT_8                8
#define JFG_MIZAR_ANIM_NEXT_13               0x0D
#define JFG_MIZAR_ANIM_NEXT_16               0x10
#define JFG_MIZAR_ANIM_NEXT_21               0x15
#define JFG_MIZAR_ANIM_NEXT_24               0x18
#define JFG_MIZAR_ANIM_NEXT_27               0x1B
#define JFG_MIZAR_ANIM_NEXT_35               0x23
#define JFG_MIZAR_ANIM_NEXT_41               0x29
#define JFG_MIZAR_ANIM_NEXT_44               0x2C
#define JFG_MIZAR_ANIM_NEXT_48               0x30

#define JFG_MIZAR_ANIM_EVT_BIT_0             0x0001
#define JFG_MIZAR_ANIM_EVT_BIT_1             0x0002
#define JFG_MIZAR_ANIM_EVT_BIT_2             0x0004
#define JFG_MIZAR_ANIM_EVT_BIT_3             0x0008
#define JFG_MIZAR_ANIM_EVT_BIT_4             0x0010
#define JFG_MIZAR_ANIM_EVT_BIT_5             0x0020
#define JFG_MIZAR_ANIM_EVT_BIT_6             0x0040
#define JFG_MIZAR_ANIM_EVT_BIT_7             0x0080
#define JFG_MIZAR_ANIM_EVT_BIT_8             0x0100
#define JFG_MIZAR_ANIM_EVT_BIT_9             0x0200
#define JFG_MIZAR_ANIM_EVT_BIT_10            0x0400
#define JFG_MIZAR_ANIM_EVT_BIT_11            0x0800
#define JFG_MIZAR_ANIM_EVT_BIT_12            0x1000
#define JFG_MIZAR_ANIM_EVT_BIT_13            0x2000
#define JFG_MIZAR_ANIM_EVT_BIT_14            0x4000
#define JFG_MIZAR_ANIM_EVT_DONE              0x8000

#define JFG_MIZAR_STATE_FLAG_10              0x0010
#define JFG_MIZAR_STATE_FLAG_20              0x0020
#define JFG_MIZAR_STATE_FLAG_40              0x0040
#define JFG_MIZAR_STATE_FLAG_80              0x0080
#define JFG_MIZAR_STATE_FLAG_200             0x0200
#define JFG_MIZAR_STATE_FLAG_2000            0x2000

/* Mizar fireball, eye-beam, impact wave, and rockstorm constants. */
#define JFG_MIZAR_FIREBALL_INIT_ALPHA        0x37U
#define JFG_MIZAR_FIREBALL_EXPLODE_ALPHA     0x64U
#define JFG_MIZAR_FIREBALL_HIT_HEALTH        0x10
#define JFG_MIZAR_FIREBALL_HIT_GROUP         4
#define JFG_MIZAR_FIREBALL_HIT_FLAGS         0x11U
#define JFG_MIZAR_FIREBALL_SFX_EXPLODE       0x214U
#define JFG_MIZAR_FIREBALL_FLY_ANIM_SPEED    0x14
#define JFG_MIZAR_FIREBALL_EXP_ANIM_SPEED    0x0A
#define JFG_MIZAR_FIREBALL_SPR_FLAGS         0x0C

#define JFG_MIZAR_EYEBEAM_HIT_HEALTH         0x100
#define JFG_MIZAR_EYEBEAM_HIT_GROUP          4
#define JFG_MIZAR_EYEBEAM_HIT_RADIUS         10.0f
#define JFG_MIZAR_EYEBEAM_HIT_FLAGS          0x11U
#define JFG_MIZAR_EYEBEAM_SPARK_COUNT        8
#define JFG_MIZAR_EYEBEAM_SPARK_PITCH        0x2000
#define JFG_MIZAR_EYEBEAM_SPARK_YAW_OFFSET   0x4000
#define JFG_MIZAR_EYEBEAM_SPARK_TEX_ID       0x14
#define JFG_MIZAR_EYEBEAM_SPARK_LIFE         0x14U
#define JFG_MIZAR_EYEBEAM_SPARK_ALPHA        0xBEU
#define JFG_MIZAR_EYEBEAM_SPARK_COLOR_B      ((s32)0x8C0EF4FFU)
#define JFG_MIZAR_EYEBEAM_IMPACT_OBJ_TYPE    0x327
#define JFG_MIZAR_EYEBEAM_SFX_IMPACT         0x1D2U
#define JFG_MIZAR_EYEBEAM_EXP_ANIM_SPEED     0x0A

#define JFG_MIZAR_IMPACT_FRAME_HZ            60.0f
#define JFG_MIZAR_IMPACT_SPIN_RATE           512.0f
#define JFG_MIZAR_IMPACT_RING_HALF_WIDTH     30.0f
#define JFG_MIZAR_IMPACT_SFX_LOOP            0x1E6U
#define JFG_MIZAR_IMPACT_PRIM_COLOR_BASE     0xFA3C0A00U

#define JFG_MIZAR_ROCKSTORM_HIT_HEALTH       0x100
#define JFG_MIZAR_ROCKSTORM_HIT_GROUP        5
#define JFG_MIZAR_ROCKSTORM_HIT_FLAGS        0x10U
#define JFG_MIZAR_ROCKSTORM_DEFAULT_RGB      0x9BU
#define JFG_MIZAR_ROCKSTORM_HIT_ALPHA        0x64

#define JFG_MIZAR_KSEG0_WRAP_BASE            0x80000000U
#define JFG_MIZAR_DL_OP_DL                   0x06000000U
#define JFG_MIZAR_DL_OP_MODELDL              0xBF000000U
#define JFG_MIZAR_DL_OP_SETPRIMCOLOR         0xFA000000U
#define JFG_MIZAR_DL_SEG_MASK                0x00FFFFFFU
#define JFG_MIZAR_PRIM_WHITE                 0xFFFFFFFFU

/* Mizar animation speed table from mod_068_mizarinit rodata (51 entries, anim IDs 0..50). */
static const f32 kMizarAnimRates[JFG_MIZAR_ANIM_RATE_COUNT] = {
    0.01f,  0.02f,  0.01f,  0.003f, 0.003f, 0.003f, 0.004f, 0.006f,
    0.006f, 0.005f, 0.003f, 0.005f, 0.006f, 0.009f, 0.01f,  0.01f,
    0.01f,  0.01f,  0.017f, 0.02f,  0.01f,  0.009f, 0.009f, 0.01f,
    0.01f,  0.01f,  0.01f,  0.02f,  0.02f,  0.008f, 0.008f, 0.008f,
    0.008f, 0.012f, 0.04f,  0.002f, 0.01f,  0.002f, 0.002f, 0.006f,
    0.01f,  0.01f,  0.01f,  0.01f,  0.01f,  0.01f,  0.01f,  0.002f,
    0.01f,  0.002f, 0.003f
};

/* Object hitbox slice at obj->hitbox_4C. */
typedef struct Wave6aModsBossesJfgMizarHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 health_06;              /* 0x06 */
    u8 reserved_08[0x27];       /* 0x08..0x2E */
    s8 hit_alpha_2F;            /* 0x2F */
} Wave6aModsBossesJfgMizarHitbox;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarHitbox, health_06) == 0x06, "JfgMizarHitbox.health_06 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarHitbox, hit_alpha_2F) == 0x2F, "JfgMizarHitbox.hit_alpha_2F offset mismatch");

/* Model definition slice referenced by JfgMizarModelInst::model_def. */
typedef struct Wave6aModsBossesJfgMizarModelDef {
    u8 reserved_00[0x78];       /* 0x00..0x77 */
    OpaquePtr dl_78;            /* 0x78 */
} Wave6aModsBossesJfgMizarModelDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelDef, dl_78) == 0x78, "JfgMizarModelDef.dl_78 offset mismatch");
#endif

/* Model/impact instance slice at obj->def_40->assets_AC[0]. */
typedef struct Wave6aModsBossesJfgMizarModelInstV3 {
    Wave6aModsBossesJfgMizarModelDef *model_def; /* 0x00 */
    OpaquePtr dl_04;             /* 0x04 */
    u8 reserved_08[0x02];        /* 0x08..0x09 */
    s8 tex_anim_flag_0A;         /* 0x0A */
    s8 buf_idx_0B;               /* 0x0B */
    u8 reserved_0C[0x04];        /* 0x0C..0x0F */
    OpaquePtr vtx_arrays_10[2];  /* 0x10..0x17 */
    u8 reserved_18[0x7A];        /* 0x18..0x91 */
    s16 radius_92;               /* 0x92 */
    s16 height_94;               /* 0x94 */
} Wave6aModsBossesJfgMizarModelInstV3;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV3, tex_anim_flag_0A) == 0x0A, "JfgMizarModelInst.tex_anim_flag_0A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV3, buf_idx_0B) == 0x0B, "JfgMizarModelInst.buf_idx_0B offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV3, vtx_arrays_10) == 0x10, "JfgMizarModelInst.vtx_arrays_10 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV3, radius_92) == 0x92, "JfgMizarModelInst.radius_92 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarModelInstV3, height_94) == 0x94, "JfgMizarModelInst.height_94 offset mismatch");
#endif

/* Object definition info slice at obj->def_40->model_info_50. */
typedef struct JfgMizarObjDefInfo {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    f32 radius_0C;              /* 0x0C */
} JfgMizarObjDefInfo;

STATIC_ASSERT(offsetof(JfgMizarObjDefInfo, radius_0C) == 0x0C, "JfgMizarObjDefInfo.radius_0C offset mismatch");

/* Object definition header at obj->def_40. */
typedef struct Wave6aModsBossesJfgMizarObjDef {
    u8 reserved_00[0x50];              /* 0x00..0x4F */
    JfgMizarObjDefInfo *model_info_50; /* 0x50 */
    u8 reserved_54[0x58];              /* 0x54..0xAB */
    OpaquePtr *assets_AC;              /* 0xAC */
} Wave6aModsBossesJfgMizarObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjDef, model_info_50) == 0x50, "JfgMizarObjDef.model_info_50 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjDef, assets_AC) == 0xAC, "JfgMizarObjDef.assets_AC offset mismatch");
#endif

/* Player state slice checked for invulnerability timer during Mizar impact wave. */
typedef struct Wave6aModsBossesJfgMizarPlayerStateV3 {
    u8 reserved_00[0x5C8];      /* 0x000..0x5C7 */
    s16 timer_5C8;              /* 0x5C8 */
} Wave6aModsBossesJfgMizarPlayerStateV3;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarPlayerStateV3, timer_5C8) == 0x5C8, "JfgMizarPlayerState.timer_5C8 offset mismatch");

/* Main Mizar boss state slice accessed by step_57. */
typedef struct Wave6aModsBossesJfgMizarStateV8 {
    u8 reserved_00[0x0F];       /* 0x00..0x0E */
    u8 variant_0F;              /* 0x0F */
    u8 reserved_10[0x3C];       /* 0x10..0x4B */
    s32 anim_events_4C;         /* 0x4C */
    s32 state_flags_50;         /* 0x50 */
} Wave6aModsBossesJfgMizarStateV8;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV8, variant_0F) == 0x0F, "JfgMizarState.variant_0F offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV8, anim_events_4C) == 0x4C, "JfgMizarState.anim_events_4C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarStateV8, state_flags_50) == 0x50, "JfgMizarState.state_flags_50 offset mismatch");

/* Fireball runtime state at fireball_obj->state_68. */
typedef struct JfgMizarFireballState {
    f32 speed_00;               /* 0x00 */
    f32 radius_04;              /* 0x04 */
    f32 timer_08;               /* 0x08 */
    f32 duration_0C;            /* 0x0C */
    s32 param_10;               /* 0x10 */
    s16 rot_speed_14;           /* 0x14 */
    s8 fading_16;               /* 0x16 */
    s8 phase_17;                /* 0x17 */
} JfgMizarFireballState;

STATIC_ASSERT(sizeof(JfgMizarFireballState) == 0x18, "JfgMizarFireballState must be 24 bytes");
STATIC_ASSERT(offsetof(JfgMizarFireballState, rot_speed_14) == 0x14, "JfgMizarFireballState.rot_speed_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFireballState, phase_17) == 0x17, "JfgMizarFireballState.phase_17 offset mismatch");

/* Fireball spawn descriptor passed to mizarFireBallInit. */
typedef struct JfgMizarFireballSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 rot_speed_0A;           /* 0x0A */
    f32 speed_0C;               /* 0x0C */
    Vec3f vel_10;               /* 0x10..0x1B */
    f32 dist_1C;                /* 0x1C */
    s32 param_20;               /* 0x20 */
} JfgMizarFireballSetup;

STATIC_ASSERT(offsetof(JfgMizarFireballSetup, rot_speed_0A) == 0x0A, "JfgMizarFireballSetup.rot_speed_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFireballSetup, vel_10) == 0x10, "JfgMizarFireballSetup.vel_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarFireballSetup, param_20) == 0x20, "JfgMizarFireballSetup.param_20 offset mismatch");

/* Eye-beam runtime state at beam_obj->state_68. */
typedef struct JfgMizarEyeBeamState {
    s32 param_00;               /* 0x00 */
    s16 hit_state_04;           /* 0x04 */
    s16 phase_06;               /* 0x06 */
} JfgMizarEyeBeamState;

STATIC_ASSERT(sizeof(JfgMizarEyeBeamState) == 0x08, "JfgMizarEyeBeamState must be 8 bytes");
STATIC_ASSERT(offsetof(JfgMizarEyeBeamState, hit_state_04) == 0x04, "JfgMizarEyeBeamState.hit_state_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarEyeBeamState, phase_06) == 0x06, "JfgMizarEyeBeamState.phase_06 offset mismatch");

/* Eye-beam spawn descriptor passed to mizarEyeBeamInit. */
typedef struct JfgMizarEyeBeamSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 target_x_0A;            /* 0x0A */
    s16 target_y_0C;            /* 0x0C */
    s16 target_z_0E;            /* 0x0E */
    f32 speed_10;               /* 0x10 */
    s32 param_14;               /* 0x14 */
} JfgMizarEyeBeamSetup;

STATIC_ASSERT(offsetof(JfgMizarEyeBeamSetup, target_x_0A) == 0x0A, "JfgMizarEyeBeamSetup.target_x_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarEyeBeamSetup, speed_10) == 0x10, "JfgMizarEyeBeamSetup.speed_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarEyeBeamSetup, param_14) == 0x14, "JfgMizarEyeBeamSetup.param_14 offset mismatch");

/* Impact shockwave state at impact_obj->state_68. */
typedef struct JfgMizarImpactState {
    s32 snd_handle_00;          /* 0x00 */
    f32 elapsed_04;             /* 0x04 */
    f32 fade_delay_08;          /* 0x08 */
    f32 duration_0C;            /* 0x0C */
    f32 expand_rate_10;         /* 0x10 */
    f32 ring_scale_14;          /* 0x14 */
    s32 damage_18;              /* 0x18 */
} JfgMizarImpactState;

STATIC_ASSERT(sizeof(JfgMizarImpactState) == 0x1C, "JfgMizarImpactState must be 28 bytes");
STATIC_ASSERT(offsetof(JfgMizarImpactState, ring_scale_14) == 0x14, "JfgMizarImpactState.ring_scale_14 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarImpactState, damage_18) == 0x18, "JfgMizarImpactState.damage_18 offset mismatch");

/* Impact wave spawn descriptor passed to objSetupObject from mizarEyeBeamControl. */
typedef struct JfgMizarImpactSetup {
    s16 type_id;                /* 0x00 */
    s16 reserved_02;            /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 damage;                 /* 0x0A */
    f32 fade_delay;             /* 0x0C */
    f32 duration;               /* 0x10 */
} JfgMizarImpactSetup;

STATIC_ASSERT(sizeof(JfgMizarImpactSetup) == 0x14, "JfgMizarImpactSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgMizarImpactSetup, damage) == 0x0A, "JfgMizarImpactSetup.damage offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarImpactSetup, fade_delay) == 0x0C, "JfgMizarImpactSetup.fade_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarImpactSetup, duration) == 0x10, "JfgMizarImpactSetup.duration offset mismatch");

/* Dynamic light color record embedded at offset +0x48 of rockstorm light entry. */
typedef struct JfgMizarRockLightColor {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    u8 r_08;                    /* 0x08 */
    u8 g_09;                    /* 0x09 */
    u8 b_0A;                    /* 0x0A */
} JfgMizarRockLightColor;

STATIC_ASSERT(offsetof(JfgMizarRockLightColor, r_08) == 0x08, "JfgMizarRockLightColor.r_08 offset mismatch");

typedef struct JfgMizarRockLight {
    u8 reserved_00[0x48];       /* 0x00..0x47 */
    JfgMizarRockLightColor color_48; /* 0x48 */
} JfgMizarRockLight;

STATIC_ASSERT(offsetof(JfgMizarRockLight, color_48) == 0x48, "JfgMizarRockLight.color_48 offset mismatch");

/* Rockstorm spawn descriptor passed to rockstormInit. */
typedef struct JfgMizarRockstormSetup {
    u8 reserved_00[0x03];       /* 0x00..0x02 */
    u8 variant_03;              /* 0x03 */
} JfgMizarRockstormSetup;

STATIC_ASSERT(offsetof(JfgMizarRockstormSetup, variant_03) == 0x03, "JfgMizarRockstormSetup.variant_03 offset mismatch");

/* Rockstorm projectile state at rock_obj->state_68. */
typedef struct JfgMizarRockstormState {
    JfgMizarRockLightColor *light_color_00; /* 0x00 */
    Vec3f points_04[5];                     /* 0x04..0x3F */
    Vec3f dir_40;                           /* 0x40..0x4B */
    f32 speed_4C;                           /* 0x4C */
    u8 reserved_50[0x0C];                   /* 0x50..0x5B */
    f32 radius_5C;                          /* 0x5C */
    u8 reserved_60[0x0C];                   /* 0x60..0x6B */
    u8 color_r_6C;                          /* 0x6C */
    u8 color_g_6D;                          /* 0x6D */
    u8 color_b_6E;                          /* 0x6E */
    u8 reserved_6F;                         /* 0x6F */
    s16 rockstorm_timer_70;                           /* 0x70 */
    s16 timer_72;                           /* 0x72 */
    s16 variant_74;                         /* 0x74 */
} JfgMizarRockstormState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMizarRockstormState, points_04) == 0x04, "JfgMizarRockstormState.points_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, dir_40) == 0x40, "JfgMizarRockstormState.dir_40 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, speed_4C) == 0x4C, "JfgMizarRockstormState.speed_4C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, radius_5C) == 0x5C, "JfgMizarRockstormState.radius_5C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, color_r_6C) == 0x6C, "JfgMizarRockstormState.color_r_6C offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, rockstorm_timer_70) == 0x70, "JfgMizarRockstormState.rockstorm_timer_70 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, timer_72) == 0x72, "JfgMizarRockstormState.timer_72 offset mismatch");
STATIC_ASSERT(offsetof(JfgMizarRockstormState, variant_74) == 0x74, "JfgMizarRockstormState.variant_74 offset mismatch");
#endif

/* Shared Mizar boss / projectile / impact / rockstorm object instance layout. */
typedef struct Wave6aModsBossesJfgMizarObjV6 {
    s16 rot_x;                         /* 0x00 */
    s16 rot_y;                         /* 0x02 */
    s16 rot_z;                         /* 0x04 */
    s16 flags_06;                      /* 0x06 */
    f32 scale;                         /* 0x08 */
    Vec3f pos;                         /* 0x0C..0x17 */
    u8 reserved_18[0x04];              /* 0x18..0x1B */
    Vec3f vel;                         /* 0x1C..0x27 */
    f32 anim_frame;                    /* 0x28 */
    u8 reserved_2C[0x08];              /* 0x2C..0x33 */
    f32 radius_34;                     /* 0x34 */
    u8 reserved_38;                    /* 0x38 */
    u8 alpha_39;                       /* 0x39 */
    s8 sprite_idx_3A;                  /* 0x3A */
    s8 anim_id_3B;                     /* 0x3B */
    OpaquePtr sub_data_3C;             /* 0x3C */
    Wave6aModsBossesJfgMizarObjDef *def_40;            /* 0x40 */
    u8 reserved_44[0x08];              /* 0x44..0x4B */
    Wave6aModsBossesJfgMizarHitbox *hitbox_4C;         /* 0x4C */
    u8 reserved_50[0x18];              /* 0x50..0x67 */
    OpaquePtr state_68;                /* 0x68 */
    u8 reserved_6C[0x08];              /* 0x6C..0x73 */
    JfgMizarRockLight **light_ptr_74;  /* 0x74 */
    s32 **light_ptr_78;                /* 0x78 */
    u8 reserved_7C[0x08];              /* 0x7C..0x83 */
    s32 runtime_flags_84;              /* 0x84 */
} Wave6aModsBossesJfgMizarObjV6;

STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, pos) == 0x0C, "JfgMizarObj.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, vel) == 0x1C, "JfgMizarObj.vel offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, anim_frame) == 0x28, "JfgMizarObj.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, radius_34) == 0x34, "JfgMizarObj.radius_34 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, alpha_39) == 0x39, "JfgMizarObj.alpha_39 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, sprite_idx_3A) == 0x3A, "JfgMizarObj.sprite_idx_3A offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, anim_id_3B) == 0x3B, "JfgMizarObj.anim_id_3B offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, sub_data_3C) == 0x3C, "JfgMizarObj.sub_data_3C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, def_40) == 0x40, "JfgMizarObj.def_40 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, hitbox_4C) == 0x4C, "JfgMizarObj.hitbox_4C offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, state_68) == 0x68, "JfgMizarObj.state_68 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, light_ptr_74) == 0x74, "JfgMizarObj.light_ptr_74 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, light_ptr_78) == 0x78, "JfgMizarObj.light_ptr_78 offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarObjV6, runtime_flags_84) == 0x84, "JfgMizarObj.runtime_flags_84 offset mismatch");
#endif

/* 36-byte spark descriptor passed to sparkAdd. */
typedef struct Wave6aModsBossesJfgMizarSparkDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 tex_id;                 /* 0x18 */
    u8 life;                    /* 0x1A */
    u8 alpha;                   /* 0x1B */
    s32 color_a;                /* 0x1C */
    s32 color_b;                /* 0x20 */
} Wave6aModsBossesJfgMizarSparkDesc;

STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarSparkDesc) == 0x24, "JfgMizarSparkDesc must be 36 bytes");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarSparkDesc, pos) == 0x08, "JfgMizarSparkDesc.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarSparkDesc, tex_id) == 0x18, "JfgMizarSparkDesc.tex_id offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarSparkDesc, color_a) == 0x1C, "JfgMizarSparkDesc.color_a offset mismatch");
STATIC_ASSERT(offsetof(Wave6aModsBossesJfgMizarSparkDesc, color_b) == 0x20, "JfgMizarSparkDesc.color_b offset mismatch");

/* 40-byte intersection hit output populated by trackGetIntersect. */
typedef struct Wave6aModsBossesJfgMizarIntersectHit {
    OpaquePtr hit_obj;          /* 0x00 */
    Vec3f normal;               /* 0x04..0x0F */
    f32 pad_10;               /* 0x10 */
    f32 pad_14;               /* 0x14 */
    f32 pad_18;               /* 0x18 */
    f32 hit_dist;               /* 0x1C */
    u32 surface_flags;          /* 0x20 */
    u8 surface_type;            /* 0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 ceiling_flag;            /* 0x26 */
    s8 hit_sub_type;            /* 0x27 */
} Wave6aModsBossesJfgMizarIntersectHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave6aModsBossesJfgMizarIntersectHit) == 0x28, "JfgMizarIntersectHit must be 40 bytes");
#endif

/* 44-byte raycast intersection output populated by trackNearestIntersection. */
typedef struct JfgMizarRayHit {
    s32 hit_flags;              /* 0x00 */
    Vec3f hit_pos;              /* 0x04..0x0F */
    Vec3f normal;               /* 0x10..0x1B */
    f32 plane_w;                /* 0x1C */
    f32 hit_dist;               /* 0x20 */
    s32 surface_flags;          /* 0x24 */
    s32 surface_attr;           /* 0x28 */
} JfgMizarRayHit;

STATIC_ASSERT(sizeof(JfgMizarRayHit) == 0x2C, "JfgMizarRayHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgMizarRayHit, hit_pos) == 0x04, "JfgMizarRayHit.hit_pos offset mismatch");

/* Zero-cast ABI adapters for mod_bosses_7.c and mod_bosses_7_ext.c. */

/* TODO: game_api.h types mizarinit_step_57 arg0 as f32 instead of OpaquePtr mizar_obj. */
static inline Wave6aModsBossesJfgMizarObjV6 *jfgMizarObjFromStep57Arg(f32 obj_raw_f32) {
    u32 bits = 0U;
    memcpy(&bits, &obj_raw_f32, sizeof(bits));
    return (Wave6aModsBossesJfgMizarObjV6 *)(uintptr_t)bits;
}

static inline f32 jfgMizarBitsToF32(s32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline s32 jfgMizarFloatToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline Wave6aModsBossesJfgMizarObjV6 *jfgMizarObjFromWord(s32 raw_word) {
    return (Wave6aModsBossesJfgMizarObjV6 *)(uintptr_t)(u32)raw_word;
}

static inline s32 jfgMizarObjToWord(OpaquePtr obj_raw) {
    return (s32)(intptr_t)obj_raw;
}

static inline OpaquePtr jfgMizarOpaqueFromS32(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline const JfgTransform *jfgMizarObjAsTransform(Wave6aModsBossesJfgMizarObjV6 *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline s32 *jfgMizarFireballSfxHandles(void) {
    return &gMod068_mizarinit_data_45;
}

static inline const Vec3f *jfgMizarRockstormSpawnPoints(void) {
    return (const Vec3f *)(const void *)&gMod068_mizarinit_bss_85;
}

static inline void jfgMizarInitObjectHit(
    Wave6aModsBossesJfgMizarObjV6 *obj,
    s16 health,
    s8 shape_type,
    s8 hit_group,
    s16 off_x,
    s16 off_y,
    s16 off_z,
    f32 scale_xz,
    f32 scale_y,
    f32 mass,
    f32 impulse_scale,
    u16 flags
) {
    OpaquePtr obj_opaque = obj;
    f32 *obj_f32 = obj_opaque;
    hitInitObjectHit(
        obj_f32,
        health,
        shape_type,
        hit_group,
        off_x,
        off_y,
        off_z,
        scale_xz,
        scale_y,
        mass,
        impulse_scale,
        flags
    );
}

static inline void jfgMizarPlaySfxXYZ(u16 sfx_id, const Vec3f *pos, u8 flags, s32 *handle_out) {
    amSndPlayXYZ(
        sfx_id,
        jfgMizarFloatToBits(pos->x),
        pos->y,
        jfgMizarFloatToBits(pos->z),
        flags,
        handle_out
    );
}

static inline s32 jfgMizarTrackMakePolylistSingle(Vec3f *start_pos, Vec3f *end_pos, f32 *radius_ptr) {
    return trackMakePolylist(
        jfgMizarBitsToF32(1),
        start_pos,
        end_pos,
        radius_ptr,
        0,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );
}

static inline void jfgMizarDrawSprite(
    BytePtr *dl_ptr,
    BytePtr *mtx_ptr_raw,
    s32 vtx_ptr_raw,
    BytePtr spr_asset,
    const Vec3f *pos,
    s16 rot_z,
    f32 scale,
    f32 anim_frame,
    s32 flags,
    u8 alpha
) {
    OpaquePtr mtx_opaque = mtx_ptr_raw;
    s32 *mtx_ptr = mtx_opaque;
    BytePtr *vtx_ptr = (BytePtr *)(intptr_t)vtx_ptr_raw;

    camDoSpriteDirect(
        dl_ptr,
        mtx_ptr,
        vtx_ptr,
        (s32)(intptr_t)spr_asset,
        (s16)(s32)pos->x,
        (s16)(s32)pos->y,
        (s16)(s32)pos->z,
        rot_z,
        scale,
        jfgMizarFloatToBits(anim_frame),
        flags,
        alpha
    );
}

static inline Wave6aModsBossesJfgMizarObjV6 *jfgMizarSetupImpactObject(JfgMizarImpactSetup *setup) {
    OpaquePtr raw = objSetupObject(&setup->type_id, 1);
    return raw;
}

static inline u32 jfgMizarPtrToSeg0(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr + JFG_MIZAR_KSEG0_WRAP_BASE;
}

static inline void jfgMizarEmitGfxCmd(BytePtr *dl_ptr, u32 word0, u32 word1) {
    u32 *cmd = (u32 *)(void *)(*dl_ptr);
    *dl_ptr += 8;
    cmd[0] = word0;
    cmd[1] = word1;
}

static inline void jfgMizarPushFloatModelMtx(BytePtr *dl_ptr, s32 mtx_ptr_raw, Mtx44 *mtx) {
    OpaquePtr mtx_opaque = mtx;
    s32 *mtx_s32 = mtx_opaque;
    camPushFloatModelMtx(dl_ptr, (s32 *)(intptr_t)mtx_ptr_raw, mtx_s32);
}

#endif /* SUBSYSTEMS_WAVE6A_MODS_BOSSES_B12_H */
