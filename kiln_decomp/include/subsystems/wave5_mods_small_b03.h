#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B03_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B03_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/cutscenes/mod_shipcontrol_ops.c (batch wave5_mods_small_b03).
 */

/* Hoovertank state machine modes (JfgHooverTankState::mode). */
#define JFG_HOOVERTANK_MODE_INIT          0U
#define JFG_HOOVERTANK_MODE_IDLE          1U
#define JFG_HOOVERTANK_MODE_CHASE         2U
#define JFG_HOOVERTANK_MODE_LAUNCH        3U
#define JFG_HOOVERTANK_MODE_LEAVING       4U
#define JFG_HOOVERTANK_MODE_FREED         5U

/* Hoovertank thruster flags (JfgHooverTankState::thrust_flags). */
#define JFG_HOOVERTANK_THRUST_FWD         0x01U
#define JFG_HOOVERTANK_THRUST_UP          0x02U
#define JFG_HOOVERTANK_THRUST_BRAKE       0x04U

/* Object type IDs referenced by hoovertankControl. */
#define JFG_HOOVERTANK_OBJ_GEM            0x86
#define JFG_HOOVERTANK_SPAWN_COCKPIT      0x1DB
#define JFG_HOOVERTANK_SPAWN_DUST_RING    0x13B

/* Physics, fuel, vacuum, and level-transition tuning constants. */
#define JFG_HOOVERTANK_CHARGE_COUNT       0x80
#define JFG_HOOVERTANK_CHARGE_RADIUS      45.0f
#define JFG_HOOVERTANK_CHARGE_RANGE       320.0f
#define JFG_HOOVERTANK_DETECT_RADIUS      450.0f
#define JFG_HOOVERTANK_HOVER_HEIGHT       480.0f
#define JFG_HOOVERTANK_TURN_RATE_MAX      0x20
#define JFG_HOOVERTANK_HORIZ_SPEED_MAX    24.0f
#define JFG_HOOVERTANK_VERT_SPEED_MAX     0.5f
#define JFG_HOOVERTANK_VEL_Y_MAX          10.0f
#define JFG_HOOVERTANK_VEL_Y_MIN          (-10.0f)
#define JFG_HOOVERTANK_VERT_TILT_SCALE    6400.0f
#define JFG_HOOVERTANK_POLY_RADIUS        3.0f
#define JFG_HOOVERTANK_INTERSECT_FLAGS    0x20U
#define JFG_HOOVERTANK_HIT_GROUND_BIT     0x02U
#define JFG_HOOVERTANK_SHAKE_FALLOFF_MIN  500.0f
#define JFG_HOOVERTANK_SHAKE_FALLOFF_DIV  2000.0f
#define JFG_HOOVERTANK_SHAKE_DECAY_SEC    2.0f
#define JFG_HOOVERTANK_INTAKE_OFFSET_Y    20.0f
#define JFG_HOOVERTANK_INTAKE_OFFSET_Z    (-88.0f)
#define JFG_HOOVERTANK_COCKPIT_OFFSET_Y   130.0f
#define JFG_HOOVERTANK_GEM_COLLECT_DSQ    64.0f
#define JFG_HOOVERTANK_GEM_PULL_DSQ       102400.0f
#define JFG_HOOVERTANK_GEM_CLOSE_DIST     48.0f
#define JFG_HOOVERTANK_GEM_BASE_SPEED     10.0f
#define JFG_HOOVERTANK_GEM_CONE_DOT       0.7071f
#define JFG_HOOVERTANK_GEM_CONE_DAMP      0.875f
#define JFG_HOOVERTANK_GEM_FUEL_STEP      0x258
#define JFG_HOOVERTANK_FUEL_MAX           0x1770
#define JFG_HOOVERTANK_FUEL_DIVISOR       6000
#define JFG_HOOVERTANK_TAKEOFF_DELAY      0x3C
#define JFG_HOOVERTANK_DEST_LEVEL         0x165
#define JFG_HOOVERTANK_TAKEOFF_TUNE       0x2BU
#define JFG_HOOVERTANK_TRACK_EXCLUDE      0x800
#define JFG_HOOVERTANK_MAX_HIT_PLAYERS    8

/* Sound IDs triggered by hoovertankControl. */
#define JFG_HOOVERTANK_SFX_GEM_COLLECT    0x16E
#define JFG_HOOVERTANK_SFX_TURN           0x1D3U
#define JFG_HOOVERTANK_SFX_LAND           0x1D4U
#define JFG_HOOVERTANK_SFX_THRUSTER       0x1D5U
#define JFG_HOOVERTANK_SFX_ENGINE         0x1D6U

/* Dynamic cone effect header slice giving cone base length at +0x20. */
typedef struct JfgHooverConeEffect {
    u8 reserved_00[0x20];       /* 0x00..0x1F */
    s16 length;                 /* 0x20 */
} JfgHooverConeEffect;

STATIC_ASSERT(offsetof(JfgHooverConeEffect, length) == 0x20, "JfgHooverConeEffect.length offset mismatch");

/* Physics state slice referenced via gem_obj->phys_state (+0x7C). */
typedef struct JfgHooverPhysState {
    u8 flags;                   /* 0x00 */
    u8 reserved_01[0x1F];       /* 0x01..0x1F */
    OpaquePtr ignore_obj;       /* 0x20 */
} JfgHooverPhysState;

STATIC_ASSERT(offsetof(JfgHooverPhysState, flags) == 0x00, "JfgHooverPhysState.flags offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHooverPhysState, ignore_obj) == 0x20, "JfgHooverPhysState.ignore_obj offset mismatch");
#endif

/* 40-byte track intersection output struct populated by trackGetIntersect. */
typedef struct JfgHooverTrackHit {
    u8 reserved_00[0x25];       /* 0x00..0x24 */
    u8 hit_flags;               /* 0x25 */
    u8 reserved_26[2];          /* 0x26..0x27 */
} JfgHooverTrackHit;

STATIC_ASSERT(sizeof(JfgHooverTrackHit) == 0x28, "JfgHooverTrackHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgHooverTrackHit, hit_flags) == 0x25, "JfgHooverTrackHit.hit_flags offset mismatch");

/* Track ground-probe result returned via trackGetHeights(). */
typedef struct JfgHooverTrackHeightHit {
    f32 height;                 /* 0x00 */
} JfgHooverTrackHeightHit;

/* 10-byte setup descriptor passed to objSetupObject for cockpit object 0x1DB. */
typedef struct JfgHooverCockpitSetup {
    s16 type_id;                /* 0x00 */
    s8 size_val;                /* 0x02 */
    s8 setup_flags_03;                 /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
} JfgHooverCockpitSetup;

STATIC_ASSERT(sizeof(JfgHooverCockpitSetup) == 0x0A, "JfgHooverCockpitSetup must be 10 bytes");

/* 20-byte setup descriptor passed to objSetupObject for landing ring 0x13B. */
typedef struct JfgHooverDustSetup {
    s16 type_id;                /* 0x00 */
    u16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    f32 scale;                  /* 0x10 */
} JfgHooverDustSetup;

STATIC_ASSERT(sizeof(JfgHooverDustSetup) == 0x14, "JfgHooverDustSetup must be 20 bytes");
STATIC_ASSERT(offsetof(JfgHooverDustSetup, rot_y) == 0x0C, "JfgHooverDustSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverDustSetup, scale) == 0x10, "JfgHooverDustSetup.scale offset mismatch");

/* Rareware object instance layout used by hoovertankControl and hoovergem vacuuming. */
typedef struct JfgHooverObj {
    Vec3s rot;                  /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[4];          /* 0x18..0x1B */
    Vec3f vel;                  /* 0x1C..0x27 */
    u8 reserved_28[0x14];       /* 0x28..0x3B */
    OpaquePtr rom_def;          /* 0x3C */
    u8 reserved_40[0x08];       /* 0x40..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    u8 reserved_4C[0x1C];       /* 0x4C..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
    u8 reserved_6C[0x10];       /* 0x6C..0x7B */
    JfgHooverPhysState *phys_state; /* 0x7C */
} JfgHooverObj;

STATIC_ASSERT(offsetof(JfgHooverObj, scale) == 0x08, "JfgHooverObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverObj, pos) == 0x0C, "JfgHooverObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverObj, vel) == 0x1C, "JfgHooverObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHooverObj, rom_def) == 0x3C, "JfgHooverObj.rom_def offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverObj, obj_type) == 0x48, "JfgHooverObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverObj, state_ptr) == 0x68, "JfgHooverObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHooverObj, phys_state) == 0x7C, "JfgHooverObj.phys_state offset mismatch");
#endif

/* Hoovertank state block referenced via tank_obj->state_ptr (+0x68). */
typedef struct Wave5ModsSmallJfgHooverTankState {
    u8 mode;                    /* 0x00 */
    u8 thrust_flags;            /* 0x01 */
    s16 fuel;                   /* 0x02 */
    Vec3f intake_pos;           /* 0x04..0x0F */
    Vec3f intake_dir;           /* 0x10..0x1B */
    OpaquePtr charge_effect;    /* 0x1C */
    f32 charge_power;           /* 0x20 */
    JfgHooverObj *cockpit_obj;  /* 0x24 */
    s16 displayed_fuel;         /* 0x28 */
    s16 takeoff_timer;          /* 0x2A */
    f32 horiz_speed;            /* 0x2C */
    f32 vert_speed;             /* 0x30 */
    u8 landed;                  /* 0x34 */
    s8 turn_rate;               /* 0x35 */
    u8 boost_timer;             /* 0x36 */
    u8 too_high;                /* 0x37 */
    s16 thruster_level;         /* 0x38 */
    u8 left_cone_spin;          /* 0x3A */
    u8 right_cone_spin;         /* 0x3B */
    JfgHooverConeEffect *cone_left;  /* 0x3C */
    JfgHooverConeEffect *cone_right; /* 0x40 */
    s32 engine_snd_handle;      /* 0x44 */
    s32 turn_snd_handle;        /* 0x48 */
    s32 thruster_snd_handle;    /* 0x4C */
} Wave5ModsSmallJfgHooverTankState;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, fuel) == 0x02, "JfgHooverTankState.fuel offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, intake_pos) == 0x04, "JfgHooverTankState.intake_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, intake_dir) == 0x10, "JfgHooverTankState.intake_dir offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, charge_effect) == 0x1C, "JfgHooverTankState.charge_effect offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, charge_power) == 0x20, "JfgHooverTankState.charge_power offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, cockpit_obj) == 0x24, "JfgHooverTankState.cockpit_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, displayed_fuel) == 0x28, "JfgHooverTankState.displayed_fuel offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, takeoff_timer) == 0x2A, "JfgHooverTankState.takeoff_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, horiz_speed) == 0x2C, "JfgHooverTankState.horiz_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, vert_speed) == 0x30, "JfgHooverTankState.vert_speed offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, landed) == 0x34, "JfgHooverTankState.landed offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, turn_rate) == 0x35, "JfgHooverTankState.turn_rate offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, boost_timer) == 0x36, "JfgHooverTankState.boost_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, too_high) == 0x37, "JfgHooverTankState.too_high offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, thruster_level) == 0x38, "JfgHooverTankState.thruster_level offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, left_cone_spin) == 0x3A, "JfgHooverTankState.left_cone_spin offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, right_cone_spin) == 0x3B, "JfgHooverTankState.right_cone_spin offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, cone_left) == 0x3C, "JfgHooverTankState.cone_left offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, cone_right) == 0x40, "JfgHooverTankState.cone_right offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, engine_snd_handle) == 0x44, "JfgHooverTankState.engine_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, turn_snd_handle) == 0x48, "JfgHooverTankState.turn_snd_handle offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgHooverTankState, thruster_snd_handle) == 0x4C, "JfgHooverTankState.thruster_snd_handle offset mismatch");
#endif

/* 4-argument pointListRPY implementation from camera_spline_7_ops.c (omitted in game_api.h). */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Zero-cast ABI bridging helpers matching game_api.h signatures. */
static inline OpaquePtr jfgHooverSetupObject(OpaquePtr setup_raw) {
    return (OpaquePtr)objSetupObject((s16 *)setup_raw, 1);
}

static inline OpaquePtr jfgHooverObjFromBytePtr(BytePtr raw) {
    return (OpaquePtr)raw;
}

static inline s32 jfgHooverHitPlayer(
    const Vec3f *pos,
    f32 radius,
    s32 ignore_y,
    OpaquePtr *out_players
) {
    return hitPlayer(pos->x, pos->y, pos->z, radius, ignore_y, (s32)(intptr_t)out_players);
}

static inline s32 jfgHooverTrackGetHeights(
    f32 x,
    f32 z,
    s32 exclude_flags,
    JfgHooverTrackHeightHit ***out_hits
) {
    BytePtr hits_raw = NULL;
    s32 count = trackGetHeights(x, z, exclude_flags, &hits_raw);
    *out_hits = (JfgHooverTrackHeightHit **)(void *)hits_raw;
    return count;
}

/* TODO: game_api.h types trackMakePolylist arg 0 as f32 instead of s32 count. */
static inline s32 jfgHooverTrackMakePolylist(Vec3f *start_pos, Vec3f *end_pos, f32 *radius) {
    return trackMakePolylist(1.0f, start_pos, end_pos, radius, 0, 0, NULL, 0, 0, 0, 0, 0, 0);
}

static inline s32 jfgHooverTrackGetIntersect(
    JfgHooverObj *obj,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 radius,
    u16 flags,
    JfgHooverTrackHit *hit_out
) {
    return trackGetIntersect((s32)(intptr_t)obj, start_pos, end_pos, radius, flags, hit_out);
}

static inline void jfgHooverPlaySoundXYZ(
    u16 sfx_id,
    const Vec3f *pos,
    u8 flags,
    s32 *handle_out
) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos->x, sizeof(x_bits));
    memcpy(&z_bits, &pos->z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos->y, z_bits, flags, handle_out);
}

static inline OpaquePtr jfgHooverSndHandleToOpaque(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B03_H */
