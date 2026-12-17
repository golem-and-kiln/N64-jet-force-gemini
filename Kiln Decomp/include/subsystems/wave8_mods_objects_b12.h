#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B12_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B12_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for batch wave8_mods_objects_b12:
 *   - src/game/modules/objects/mod_objects_17_ext.c
 *   - src/game/modules/objects/mod_objects_17_extra.c
 *   - src/game/modules/objects/mod_objects_17_helpers.c
 */

/* Shared constants for totem pole, spotlight, spinlight, and teleport effect objects. */
#define JFG_TOTEM_HIT_SIZE                  32.0f
#define JFG_TOTEM_HIT_MASS                  (-1.0f)
#define JFG_TOTEM_HIT_IMPULSE               1.0f
#define JFG_TOTEM_HIT_FLAGS                 1U

#define JFG_SPINLIGHT_PERIOD_SCALE          16384.0f
#define JFG_SPINLIGHT_PERIOD_HALF_SCALE     8192.0f

#define JFG_SPOTLIGHT_HIT_SIZE              32.0f
#define JFG_SPOTLIGHT_SFX_ON                0x00D2U
#define JFG_SPOTLIGHT_SFX_OFF               0x00D3U
#define JFG_SPOTLIGHT_SFX_PRIORITY          4U
#define JFG_SPOTLIGHT_SPARK_TEX_ID          0x14
#define JFG_SPOTLIGHT_SPARK_LIFETIME        0x0AU
#define JFG_SPOTLIGHT_SPARK_ALPHA           0xFFU
#define JFG_SPOTLIGHT_SPARK_COLOR_A         (-0x7F01)
#define JFG_SPOTLIGHT_SPARK_COLOR_B         0xFF0000FFU
#define JFG_SPOTLIGHT_OFF_MIN_TICKS         0x1E
#define JFG_SPOTLIGHT_OFF_MAX_TICKS         0x1E0
#define JFG_SPOTLIGHT_LIGHT_TYPE_TRACKED    3U
#define JFG_SPOTLIGHT_FLAG_NO_INIT_TRACK    0x40U
#define JFG_SPOTLIGHT_LIGHT_MODE_TRACKED    0x40U
#define JFG_SPOTLIGHT_LIGHT_MODE_MASK       0x61U
#define JFG_SPOTLIGHT_TRIG_STATE            0
#define JFG_SPOTLIGHT_TRIG_FLAG_SET         1
#define JFG_SPOTLIGHT_TRIG_FLAG_CLEAR       2
#define JFG_SPOTLIGHT_TRIG_CONSTANT_ON      3U
#define JFG_SPOTLIGHT_MOVE_ROT_X            1U
#define JFG_SPOTLIGHT_MOVE_ROT_Y            2U
#define JFG_SPOTLIGHT_SPEED_STOP_THRESHOLD  0x20

#define JFG_TELEPORT_RING_COUNT             4
#define JFG_TELEPORT_BAND_COUNT             3
#define JFG_TELEPORT_SEG_COUNT              8
#define JFG_TELEPORT_VTX_PER_RING           48
#define JFG_TELEPORT_KSEG0_WRAP             0x80000000U
#define JFG_TELEPORT_GFX_RDPPIPESYNC        0xE7000000U
#define JFG_TELEPORT_GFX_SETPRIMCOLOR       0xFA000000U
#define JFG_TELEPORT_GFX_SETENVCOLOR        0xFB000000U
#define JFG_TELEPORT_GFX_VTX_BASE           0x040000A8U
#define JFG_TELEPORT_GFX_TRIDRAW            0x05F10100U
#define JFG_TELEPORT_PRIM_RGB_WHITE         0xFFFFFF00U
#define JFG_TELEPORT_SFX_CHARGE             0xDC
#define JFG_TELEPORT_SFX_ACTIVATE           0xDB
#define JFG_TELEPORT_STAGE_FLASH            0x164
#define JFG_TELEPORT_STAGE_WARP_SFX         0x12D
#define JFG_TELEPORT_STAGE_DONE             0x168
#define JFG_TELEPORT_BOUNCE_STEPS           0x14
#define JFG_TELEPORT_PLAYER_DONE_FLAG       0x400
#define JFG_TELEPORT_RING_RADIUS            15.0f

/* Spinlight private state block at obj->state (+0x68). */
typedef struct JfgSpinlightState {
    u8 pad_00[0x08];            /* 0x00..0x07 */
    u8 mode;                    /* 0x08 */
    u8 base_rot_x;              /* 0x09 */
    u8 base_rot_y;              /* 0x0A */
    u8 pad_0B;                  /* 0x0B */
    s16 timer;                  /* 0x0C */
    s16 period;                 /* 0x0E */
} JfgSpinlightState;

STATIC_ASSERT(offsetof(JfgSpinlightState, mode) == 0x08, "JfgSpinlightState.mode mismatch");
STATIC_ASSERT(offsetof(JfgSpinlightState, period) == 0x0E, "JfgSpinlightState.period mismatch");

/* Spinlight object view. */
typedef struct JfgSpinlightObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    u8 pad_08[0x60];            /* 0x08..0x67 */
    JfgSpinlightState *state;   /* 0x68 */
} JfgSpinlightObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpinlightObj, state) == 0x68, "JfgSpinlightObj.state mismatch");
#endif

/* Totem pole model definition slice at obj->model_def (+0x40). */
typedef struct JfgB12ModelDef {
    f32 base_scale;             /* 0x00 */
} JfgB12ModelDef;

/* Totem pole setup descriptor passed to totemPoleInit(). */
typedef struct JfgTotemPoleSetup {
    u8 pad_00[0x0A];            /* 0x00..0x09 */
    u16 game_flag_id;           /* 0x0A */
    u8 scale_param;             /* 0x0C */
    u8 rot_x_byte;              /* 0x0D */
    u8 pad_0E;                  /* 0x0E */
    u8 radius_param;            /* 0x0F */
    s8 min_y_offset;            /* 0x10 */
    s8 max_y_offset;            /* 0x11 */
} JfgTotemPoleSetup;

STATIC_ASSERT(offsetof(JfgTotemPoleSetup, game_flag_id) == 0x0A, "JfgTotemPoleSetup.game_flag_id mismatch");
STATIC_ASSERT(offsetof(JfgTotemPoleSetup, max_y_offset) == 0x11, "JfgTotemPoleSetup.max_y_offset mismatch");

/* Totem pole private state block at obj->state (+0x68). */
typedef struct JfgTotemPoleState {
    u16 game_flag_id;           /* 0x00 */
    s8 active_flag;             /* 0x02 */
    u8 pad_03;                  /* 0x03 */
    f32 trigger_radius;         /* 0x04 */
    f32 min_y;                  /* 0x08 */
    f32 max_y;                  /* 0x0C */
} JfgTotemPoleState;

STATIC_ASSERT(offsetof(JfgTotemPoleState, active_flag) == 0x02, "JfgTotemPoleState.active_flag mismatch");
STATIC_ASSERT(offsetof(JfgTotemPoleState, max_y) == 0x0C, "JfgTotemPoleState.max_y mismatch");

/* Totem pole object view. */
typedef struct JfgTotemPoleObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[0x28];            /* 0x18..0x3F */
    JfgB12ModelDef *model_def;  /* 0x40 */
    u8 pad_44[0x24];            /* 0x44..0x67 */
    JfgTotemPoleState *state;   /* 0x68 */
} JfgTotemPoleObj;

STATIC_ASSERT(offsetof(JfgTotemPoleObj, pos) == 0x0C, "JfgTotemPoleObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTotemPoleObj, model_def) == 0x40, "JfgTotemPoleObj.model_def mismatch");
STATIC_ASSERT(offsetof(JfgTotemPoleObj, state) == 0x68, "JfgTotemPoleObj.state mismatch");
#endif

/* Spotlight setup descriptor passed to spotlightInit(). */
typedef struct JfgSpotlightSetup {
    u8 pad_00[0x0A];            /* 0x00..0x09 */
    u8 rot_x;                   /* 0x0A */
    u8 rot_y;                   /* 0x0B */
    s8 rot_x_speed;             /* 0x0C */
    s8 rot_y_speed;             /* 0x0D */
    u8 rot_x_range;             /* 0x0E */
    u8 rot_y_range;             /* 0x0F */
    u8 trigger_mode;            /* 0x10 */
    u8 game_flag_id;            /* 0x11 */
    u8 move_flags;              /* 0x12 */
    u8 spark_count;             /* 0x13 */
    u8 color_r;                 /* 0x14 */
    u8 color_g;                 /* 0x15 */
    u8 color_b;                 /* 0x16 */
    u8 intensity;               /* 0x17 */
    u8 light_radius;            /* 0x18 */
    u8 light_flags;             /* 0x19 */
    u8 light_type;              /* 0x1A */
    u8 pad_1B;                  /* 0x1B */
    u16 range_param;            /* 0x1C */
    u8 hit_health;              /* 0x1E */
    u8 scale_param;             /* 0x1F */
    u8 beam_length_param;       /* 0x20 */
    u8 track_radius_param;      /* 0x21 */
} JfgSpotlightSetup;

STATIC_ASSERT(offsetof(JfgSpotlightSetup, rot_x) == 0x0A, "JfgSpotlightSetup.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightSetup, range_param) == 0x1C, "JfgSpotlightSetup.range_param mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightSetup, track_radius_param) == 0x21, "JfgSpotlightSetup.track_radius_param mismatch");

/* 24-byte object light descriptor passed to addObjectLight(). */
typedef struct JfgB12ObjLightDesc {
    u8 light_type;              /* 0x00 */
    s8 flags_01;                /* 0x01 */
    u8 mode_flags;              /* 0x02 */
    s8 mode_arg;                /* 0x03 */
    s16 flags_04;               /* 0x04 */
    s16 offset_x;               /* 0x06 */
    s16 offset_y;               /* 0x08 */
    s16 offset_z;               /* 0x0A */
    s16 radius;                 /* 0x0C */
    s16 inner_radius;           /* 0x0E */
    u8 color_rgba[4];           /* 0x10..0x13 */
    s16 colour_cycle_id;        /* 0x14 */
    s8 fade_in;                 /* 0x16 */
    s8 fade_out;                /* 0x17 */
} JfgB12ObjLightDesc;

STATIC_ASSERT(sizeof(JfgB12ObjLightDesc) == 0x18, "JfgB12ObjLightDesc must be 24 bytes");

/* 36-byte spark spawn descriptor passed to sparkAdd(). */
typedef struct JfgSpotlightSparkDesc {
    s16 yaw;                    /* 0x00 */
    s16 pitch;                  /* 0x02 */
    f32 speed;                  /* 0x04 */
    Vec3f pos;                  /* 0x08..0x13 */
    f32 scale;                  /* 0x14 */
    s16 tex_id;                 /* 0x18 */
    u8 lifetime;                /* 0x1A */
    u8 alpha;                   /* 0x1B */
    s32 color_a;                /* 0x1C */
    u32 color_b;                /* 0x20 */
} JfgSpotlightSparkDesc;

STATIC_ASSERT(sizeof(JfgSpotlightSparkDesc) == 0x24, "JfgSpotlightSparkDesc must be 36 bytes");

/* 10-byte Rare model vertex used by spotlightInit and teleportEffect. */
typedef struct JfgB12Vtx {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 r;                       /* 0x06 */
    u8 g;                       /* 0x07 */
    u8 b;                       /* 0x08 */
    u8 a;                       /* 0x09 */
} JfgB12Vtx;

STATIC_ASSERT(sizeof(JfgB12Vtx) == 0x0A, "JfgB12Vtx must be 10 bytes");

/* Spotlight model data / instance slices at obj->model_insts[0]. */
typedef struct JfgSpotlightModelData {
    u8 pad_00[0x12];            /* 0x00..0x11 */
    s16 vtx_count;              /* 0x12 */
    u8 pad_14[0x08];            /* 0x14..0x1B */
    JfgB12Vtx *vtx_list;        /* 0x1C */
} JfgSpotlightModelData;

STATIC_ASSERT(offsetof(JfgSpotlightModelData, vtx_count) == 0x12, "JfgSpotlightModelData.vtx_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpotlightModelData, vtx_list) == 0x1C, "JfgSpotlightModelData.vtx_list mismatch");
#endif

typedef struct JfgSpotlightModelInst {
    JfgSpotlightModelData *model_data; /* 0x00 */
    JfgB12Vtx *vtx_buf;         /* 0x04 */
} JfgSpotlightModelInst;

typedef struct JfgSpotlightHitbox {
    u8 pad_00[0x06];            /* 0x00..0x05 */
    s16 health;                 /* 0x06 */
} JfgSpotlightHitbox;

STATIC_ASSERT(offsetof(JfgSpotlightHitbox, health) == 0x06, "JfgSpotlightHitbox.health mismatch");

typedef struct JfgSpotlightDamageSource {
    u8 pad_00[0x130];           /* 0x00..0x12F */
    s16 damage;                 /* 0x130 */
} JfgSpotlightDamageSource;

STATIC_ASSERT(offsetof(JfgSpotlightDamageSource, damage) == 0x130, "JfgSpotlightDamageSource.damage mismatch");

/* Spotlight private state block at obj->state (+0x68). */
typedef struct JfgSpotlightState {
    u8 trigger_mode;            /* 0x00 */
    u8 move_flags;              /* 0x01 */
    u8 game_flag_id;            /* 0x02 */
    u8 spark_count;             /* 0x03 */
    u8 color_r;                 /* 0x04 */
    u8 color_g;                 /* 0x05 */
    u8 color_b;                 /* 0x06 */
    u8 intensity;               /* 0x07 */
    u8 active;                  /* 0x08 */
    u8 pad_09;                  /* 0x09 */
    s16 off_timer;              /* 0x0A */
    f32 range_sq;               /* 0x0C */
    s16 rot_x_speed;            /* 0x10 */
    s16 rot_y_speed;            /* 0x12 */
    s16 rot_x_min;              /* 0x14 */
    s16 rot_x_max;              /* 0x16 */
    s16 rot_y_min;              /* 0x18 */
    s16 rot_y_max;              /* 0x1A */
    s32 unused_1C;              /* 0x1C */
    OpaquePtr obj_light;        /* 0x20 */
    f32 beam_length;            /* 0x24 */
    f32 track_radius;           /* 0x28 */
    OpaquePtr track_light;      /* 0x2C */
} JfgSpotlightState;

STATIC_ASSERT(offsetof(JfgSpotlightState, range_sq) == 0x0C, "JfgSpotlightState.range_sq mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightState, unused_1C) == 0x1C, "JfgSpotlightState.unused_1C mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpotlightState, obj_light) == 0x20, "JfgSpotlightState.obj_light mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightState, track_light) == 0x2C, "JfgSpotlightState.track_light mismatch");
#endif

/* Spotlight object view. */
typedef struct JfgSpotlightObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[0x22];            /* 0x18..0x39 */
    s8 off_flag_3A;             /* 0x3A */
    u8 pad_3B[0x11];            /* 0x3B..0x4B */
    JfgSpotlightHitbox *hitbox; /* 0x4C */
    u8 pad_50[0x0C];            /* 0x50..0x5B */
    JfgSpotlightDamageSource *damage_source; /* 0x5C */
    u8 pad_60[0x08];            /* 0x60..0x67 */
    JfgSpotlightState *state;   /* 0x68 */
    JfgSpotlightModelInst **model_insts; /* 0x6C */
    u8 pad_70[0x18];            /* 0x70..0x87 */
    s32 ext_damage_88;          /* 0x88 */
} JfgSpotlightObj;

STATIC_ASSERT(offsetof(JfgSpotlightObj, off_flag_3A) == 0x3A, "JfgSpotlightObj.off_flag_3A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpotlightObj, hitbox) == 0x4C, "JfgSpotlightObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightObj, damage_source) == 0x5C, "JfgSpotlightObj.damage_source mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightObj, state) == 0x68, "JfgSpotlightObj.state mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightObj, model_insts) == 0x6C, "JfgSpotlightObj.model_insts mismatch");
STATIC_ASSERT(offsetof(JfgSpotlightObj, ext_damage_88) == 0x88, "JfgSpotlightObj.ext_damage_88 mismatch");
#endif

/* Teleport effect triangle command structures (16-byte tri, 32-byte quad pair). */
typedef struct JfgTeleportTriCmd16 {
    u8 cmd;                     /* 0x00 */
    u8 v0;                      /* 0x01 */
    u8 v1;                      /* 0x02 */
    u8 v2;                      /* 0x03 */
    s16 u0;                     /* 0x04 */
    s16 t0;                     /* 0x06 */
    s16 u1;                     /* 0x08 */
    s16 t1;                     /* 0x0A */
    s16 u2;                     /* 0x0C */
    s16 t2;                     /* 0x0E */
} JfgTeleportTriCmd16;

STATIC_ASSERT(sizeof(JfgTeleportTriCmd16) == 0x10, "JfgTeleportTriCmd16 must be 16 bytes");

typedef struct JfgTeleportQuadCmd {
    JfgTeleportTriCmd16 tri0;   /* 0x00 */
    JfgTeleportTriCmd16 tri1;   /* 0x10 */
} JfgTeleportQuadCmd;

STATIC_ASSERT(sizeof(JfgTeleportQuadCmd) == 0x20, "JfgTeleportQuadCmd must be 32 bytes");

/* 4-byte texture vertical span table entry at gMod126_teleporteffectdraw_data_3. */
typedef struct JfgTeleportTexSpan {
    s16 t_top;                  /* 0x00 */
    s16 t_bot;                  /* 0x02 */
} JfgTeleportTexSpan;

STATIC_ASSERT(sizeof(JfgTeleportTexSpan) == 0x04, "JfgTeleportTexSpan must be 4 bytes");

/* 16-byte colour cycle runtime state embedded in JfgTeleportState. */
typedef struct JfgTeleportColourCycle {
    s32 step_idx;               /* 0x00 */
    s32 timer;                  /* 0x04 */
    u8 rgba[4];                 /* 0x08..0x0B */
    OpaquePtr table;            /* 0x0C */
} JfgTeleportColourCycle;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgTeleportColourCycle) == 0x10, "JfgTeleportColourCycle must be 16 bytes");
#endif

/* Dynamic light position slice returned by addObjectLight(). */
typedef struct JfgTeleportLightSlice {
    u8 pad_00[0x18];            /* 0x00..0x17 */
    Vec3f pos;                  /* 0x18..0x23 */
} JfgTeleportLightSlice;

STATIC_ASSERT(offsetof(JfgTeleportLightSlice, pos) == 0x18, "JfgTeleportLightSlice.pos mismatch");

/* Teleport effect setup descriptor passed to teleportEffectInit(). */
typedef struct JfgTeleportSetup {
    u8 pad_00[0x0A];            /* 0x00..0x09 */
    s16 ring_pitch_speed[4];    /* 0x0A..0x11 */
    s16 ring_yaw_speed[4];      /* 0x12..0x19 */
    u8 ring_delay[4];           /* 0x1A..0x1D */
    u8 cycle_table_id[4];       /* 0x1E..0x21 */
    s16 height;                 /* 0x22 */
    u16 scale_x_pct;            /* 0x24 */
    u16 scale_y_pct;            /* 0x26 */
} JfgTeleportSetup;

STATIC_ASSERT(offsetof(JfgTeleportSetup, ring_pitch_speed) == 0x0A, "JfgTeleportSetup.ring_pitch_speed mismatch");
STATIC_ASSERT(offsetof(JfgTeleportSetup, height) == 0x22, "JfgTeleportSetup.height mismatch");
STATIC_ASSERT(offsetof(JfgTeleportSetup, scale_y_pct) == 0x26, "JfgTeleportSetup.scale_y_pct mismatch");

/* Teleport effect target player / object slice. */
typedef struct JfgTeleportPlayerObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
} JfgTeleportPlayerObj;

STATIC_ASSERT(offsetof(JfgTeleportPlayerObj, flags_06) == 0x06, "JfgTeleportPlayerObj.flags_06 mismatch");
STATIC_ASSERT(offsetof(JfgTeleportPlayerObj, pos) == 0x0C, "JfgTeleportPlayerObj.pos mismatch");

/* Teleport effect private state block at obj->state (+0x68). */
typedef struct JfgTeleportState {
    JfgB12Vtx ring_vtx[2][4][48]; /* 0x000..0xEFF */
    s16 ring_pitch[4];          /* 0xF00..0xF07 */
    s16 ring_pitch_speed[4];    /* 0xF08..0xF0F */
    s16 ring_yaw[4];            /* 0xF10..0xF17 */
    s16 ring_yaw_speed[4];      /* 0xF18..0xF1F */
    f32 ring_y[4];              /* 0xF20..0xF2F */
    OpaquePtr ring_lights[4];   /* 0xF30..0xF3F */
    u8 ring_alpha[4];           /* 0xF40..0xF43 */
    u8 ring_delay[4];           /* 0xF44..0xF47 */
    JfgTeleportColourCycle ring_cycles[4]; /* 0xF48..0xF87 */
    s16 ring_wave_phase[4];     /* 0xF88..0xF8F */
    s16 half_height;            /* 0xF90 */
    u8 pad_F92[2];              /* 0xF92..0xF93 */
    f32 base_scale;             /* 0xF94 */
    f32 ring_y_scale;           /* 0xF98 */
    f32 ring_xz_scale[4];       /* 0xF9C..0xFAB */
    f32 drop_vel[4];            /* 0xFAC..0xFBB */
    f32 spin_factor;            /* 0xFBC */
    JfgTeleportPlayerObj *target_player; /* 0xFC0 */
    s32 snd_handle;             /* 0xFC4 */
    u8 buf_idx;                 /* 0xFC8 */
    u8 flash_triggered;         /* 0xFC9 */
    s16 elapsed_frames;         /* 0xFCA */
} JfgTeleportState;

STATIC_ASSERT(offsetof(JfgTeleportState, ring_pitch) == 0xF00, "JfgTeleportState.ring_pitch mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTeleportState, ring_lights) == 0xF30, "JfgTeleportState.ring_lights mismatch");
STATIC_ASSERT(offsetof(JfgTeleportState, ring_cycles) == 0xF48, "JfgTeleportState.ring_cycles mismatch");
STATIC_ASSERT(offsetof(JfgTeleportState, ring_wave_phase) == 0xF88, "JfgTeleportState.ring_wave_phase mismatch");
STATIC_ASSERT(offsetof(JfgTeleportState, ring_xz_scale) == 0xF9C, "JfgTeleportState.ring_xz_scale mismatch");
STATIC_ASSERT(offsetof(JfgTeleportState, target_player) == 0xFC0, "JfgTeleportState.target_player mismatch");
STATIC_ASSERT(offsetof(JfgTeleportState, elapsed_frames) == 0xFCA, "JfgTeleportState.elapsed_frames mismatch");
#endif

/* Teleport effect object view. */
typedef struct JfgTeleportObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 pad_18[0x28];            /* 0x18..0x3F */
    JfgB12ModelDef *model_def;  /* 0x40 */
    u8 pad_44[0x24];            /* 0x44..0x67 */
    JfgTeleportState *state;    /* 0x68 */
    OpaquePtr *textures_6C;     /* 0x6C */
    u8 pad_70[0x14];            /* 0x70..0x83 */
    s32 runtime_flags;          /* 0x84 */
} JfgTeleportObj;

STATIC_ASSERT(offsetof(JfgTeleportObj, pos) == 0x0C, "JfgTeleportObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgTeleportObj, model_def) == 0x40, "JfgTeleportObj.model_def mismatch");
STATIC_ASSERT(offsetof(JfgTeleportObj, state) == 0x68, "JfgTeleportObj.state mismatch");
STATIC_ASSERT(offsetof(JfgTeleportObj, textures_6C) == 0x6C, "JfgTeleportObj.textures_6C mismatch");
STATIC_ASSERT(offsetof(JfgTeleportObj, runtime_flags) == 0x84, "JfgTeleportObj.runtime_flags mismatch");
#endif

/* Screen-space flash rectangle passed to frontDrawRectangles(). */
typedef struct JfgTeleportFrontRect {
    s16 x0;                     /* 0x00 */
    s16 y0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 y1;                     /* 0x06 */
    u32 color;                  /* 0x08 */
} JfgTeleportFrontRect;

STATIC_ASSERT(sizeof(JfgTeleportFrontRect) == 0x0C, "JfgTeleportFrontRect must be 12 bytes");

/* 8-byte GBI display-list command. */
typedef struct JfgB12GfxCmd {
    u32 word0;
    u32 word1;
} JfgB12GfxCmd;

STATIC_ASSERT(sizeof(JfgB12GfxCmd) == 8, "JfgB12GfxCmd must be 8 bytes");

/* Zero-cast ABI adapters for game_api.h functions and overlay globals. */
static inline s32 jfgB12F32ToBits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 *jfgTotemObjAsF32(JfgTotemPoleObj *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline f32 *jfgSpotlightObjAsF32(JfgSpotlightObj *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline OpaquePtr jfgSpotlightAddObjLight(JfgSpotlightObj *obj, JfgB12ObjLightDesc *desc) {
    return addObjectLight((s32)(intptr_t)(OpaquePtr)obj, desc);
}

static inline s32 jfgSpotlightPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 flags, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgB12F32ToBits(pos.x), pos.y, jfgB12F32ToBits(pos.z), flags, handle_out);
}

static inline u8 *jfgTeleportTablesInitFlag(void) {
    OpaquePtr raw = &gMod126_teleporteffectdraw_data_1;
    return raw;
}

static inline BytePtr jfgTeleportClearColorPtr(void) {
    OpaquePtr raw = &gMod126_teleporteffectdraw_data_2;
    return raw;
}

static inline const JfgTeleportTexSpan *jfgTeleportTexSpanTable(void) {
    OpaquePtr raw = &gMod126_teleporteffectdraw_data_3;
    return raw;
}

static inline JfgTeleportQuadCmd *jfgTeleportQuadCmdTable(void) {
    OpaquePtr raw = &gMod126_teleporteffectdraw_bss_1;
    return raw;
}

static inline f32 jfgTeleportUpperClamp(void) {
    /* 0x810F7F20 in the binary holds the same positive rate clamp constant as gMod126_teleporteffectdraw_data_11. */
    return gMod126_teleporteffectdraw_data_11;
}

static inline JfgTeleportPlayerObj **jfgTeleportPlayerList(s32 *out_count) {
    return (JfgTeleportPlayerObj **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline JfgTeleportPlayerObj **jfgTeleportAnimPlayerList(s32 *out_count) {
    return (JfgTeleportPlayerObj **)(uintptr_t)(u32)objGetAnimPlayerlist(out_count);
}

static inline void jfgTeleportSetPitchDirect(s32 voice_handle, f32 pitch) {
    amSndSetPitchDirect(voice_handle, jfgB12F32ToBits(pitch));
}

static inline void jfgTeleportTranslateMtx(Mtx44 *mtx, Vec3f pos, f32 ring_y) {
    mathTranslateMtx(mtx, jfgB12F32ToBits(pos.x), jfgB12F32ToBits(ring_y), jfgB12F32ToBits(pos.z));
}

static inline s32 *jfgTeleportMtxWords(Mtx44 *mtx) {
    OpaquePtr raw = mtx;
    return raw;
}

static inline u32 jfgTeleportKseg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_TELEPORT_KSEG0_WRAP;
}

static inline void jfgTeleportEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgB12GfxCmd *cmd = raw;
    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor += sizeof(JfgB12GfxCmd);
}

static inline s16 *jfgTeleportCountAsS16Ptr(s32 count) {
    return (s16 *)(intptr_t)count;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B12_H */
