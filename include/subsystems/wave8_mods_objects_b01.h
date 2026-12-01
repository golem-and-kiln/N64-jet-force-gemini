#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B01_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B01_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_10.c and
 * src/game/modules/objects/mod_objects_10_helpers.c
 * (batch wave8_mods_objects_b01).
 */

/* Audio line pool and sound parameter constants. */
#define JFG_AUDIO_LINE_COUNT         4
#define JFG_AUDIO_LINE_MAX_VERTICES  30
#define JFG_AUDIO_LINE_MODE_DIRECT   0U
#define JFG_AUDIO_LINE_MODE_AMBIENT  1U
#define JFG_AUDIO_LINE_MIN_PLAY_VOL  11
#define JFG_AUDIO_LINE_DEFAULT_PAN   0x40
#define JFG_AUDIO_LINE_PAN_NEAR_DIST 400
#define JFG_AUDIO_LINE_FX_MIX_ALT    0x80U
#define JFG_SNDP_PARAM_PAN           4
#define JFG_SNDP_PARAM_VOL           8
#define JFG_SNDP_PARAM_PITCH         16

/* CIC-6105 security challenge/response constants. */
#define JFG_CIC6105_BUF_SIZE         0x40
#define JFG_CIC6105_HDR_LEN          0x2E
#define JFG_CIC6105_DATA_OFFSET      0x30
#define JFG_CIC6105_DATA_LEN         0x10
#define JFG_CIC6105_CONT_CMD         ((s8)-2)
#define JFG_SI_DMA_READ              0
#define JFG_SI_DMA_WRITE             1

/* Lock-on reticle pool constants. */
#define JFG_ANIM_LOCKON_SLOTS        8
#define JFG_ANIM_LOCKON_MAX_STATE    8
#define JFG_ANIM_LOCKON_INIT_SCALE   0x1E
#define JFG_ANIM_LOCKON_ACTIVE_MODE  6

/* Animation curve channel selectors and angle wrap constants. */
#define JFG_CURVE_CHAN_POS_X         0U
#define JFG_CURVE_CHAN_POS_Y         1U
#define JFG_CURVE_CHAN_POS_Z         2U
#define JFG_CURVE_CHAN_ROT_X         3U
#define JFG_CURVE_CHAN_ROT_Y         4U
#define JFG_CURVE_CHAN_ROT_Z         5U
#define JFG_CURVE_ANGLE_HALF_TURN    32768.0f
#define JFG_CURVE_ANGLE_FULL_TURN    65536.0f

/* 3D polyline audio emitter entry in gMod044_amaudiolinesreset_bss_1 (380 bytes). */
typedef struct JfgAudioLine {
    Vec3f vertices[JFG_AUDIO_LINE_MAX_VERTICES]; /* 0x000..0x167 */
    s32 snd_handle;                              /* 0x168 */
    s32 sound_id;                                /* 0x16C */
    s32 max_dist;                                /* 0x170 */
    u8 mode;                                     /* 0x174 */
    u8 max_vol;                                  /* 0x175 */
    u8 min_vol;                                  /* 0x176 */
    u8 pitch_pct;                                /* 0x177 */
    s8 last_vertex_idx;                          /* 0x178 */
    u8 falloff_type;                             /* 0x179 */
    u8 priority;                                 /* 0x17A */
    u8 reserved_17B;                             /* 0x17B */
} JfgAudioLine;

STATIC_ASSERT(sizeof(JfgAudioLine) == 0x17C, "JfgAudioLine must be 380 bytes");
STATIC_ASSERT(offsetof(JfgAudioLine, snd_handle) == 0x168, "JfgAudioLine.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioLine, sound_id) == 0x16C, "JfgAudioLine.sound_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioLine, max_dist) == 0x170, "JfgAudioLine.max_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioLine, mode) == 0x174, "JfgAudioLine.mode offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioLine, last_vertex_idx) == 0x178, "JfgAudioLine.last_vertex_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgAudioLine, priority) == 0x17A, "JfgAudioLine.priority offset mismatch");

/* Audio listener entry passed to amPlayAudioLines (stride 0x4C bytes). */
typedef struct JfgAudioListener {
    u8 reserved_00[0x0C]; /* 0x00..0x0B */
    Vec3f pos;            /* 0x0C..0x17 */
    u8 reserved_18[0x34]; /* 0x18..0x4B */
} JfgAudioListener;

STATIC_ASSERT(sizeof(JfgAudioListener) == 0x4C, "JfgAudioListener must be 76 bytes");
STATIC_ASSERT(offsetof(JfgAudioListener, pos) == 0x0C, "JfgAudioListener.pos offset mismatch");

/* Lock-on reticle slot entry in animlockon (8 bytes). */
typedef struct JfgAnimLockonSlot {
    s8 state;       /* 0x00 (-1 = free, 0..8 = active timer) */
    s8 scale_cur;   /* 0x01 */
    s8 scale_prev1; /* 0x02 */
    s8 scale_prev2; /* 0x03 */
    s8 color_r;     /* 0x04 */
    s8 color_g;     /* 0x05 */
    s8 color_b;     /* 0x06 */
    u8 path_id;     /* 0x07 */
} JfgAnimLockonSlot;

STATIC_ASSERT(sizeof(JfgAnimLockonSlot) == 0x08, "JfgAnimLockonSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgAnimLockonSlot, color_r) == 0x04, "JfgAnimLockonSlot.color_r offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimLockonSlot, path_id) == 0x07, "JfgAnimLockonSlot.path_id offset mismatch");

/* Lock-on target object slice referenced by JfgAnimLockonPath.obj. */
typedef struct JfgAnimLockonObj {
    u8 reserved_00[0x68];   /* 0x00..0x67 */
    OpaquePtr lockon_color; /* 0x68 */
    u8 reserved_6C[0x27];   /* 0x6C..0x92 */
    s8 lockon_mode;         /* 0x93 */
} JfgAnimLockonObj;

STATIC_ASSERT(offsetof(JfgAnimLockonObj, lockon_color) == 0x68, "JfgAnimLockonObj.lockon_color offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimLockonObj, lockon_mode) == 0x93, "JfgAnimLockonObj.lockon_mode offset mismatch");
#endif

/* Animation path header slice stored in animpath[id]. */
typedef struct JfgAnimLockonPath {
    u8 reserved_00[0x08];  /* 0x00..0x07 */
    JfgAnimLockonObj *obj; /* 0x08 */
} JfgAnimLockonPath;

STATIC_ASSERT(offsetof(JfgAnimLockonPath, obj) == 0x08, "JfgAnimLockonPath.obj offset mismatch");

/* Doubly-linked animation spline control node (44 bytes on 32-bit N64). */
typedef struct JfgAnimCurveNode {
    s16 rot[3];                    /* 0x00..0x05 */
    u8 reserved_06;                /* 0x06 */
    u8 is_linear;                  /* 0x07 */
    f32 scale;                     /* 0x08 */
    Vec3f pos;                     /* 0x0C..0x17 */
    u8 reserved_18[0x0C];          /* 0x18..0x23 */
    struct JfgAnimCurveNode *prev; /* 0x24 */
    struct JfgAnimCurveNode *next; /* 0x28 */
} JfgAnimCurveNode;

STATIC_ASSERT(offsetof(JfgAnimCurveNode, is_linear) == 0x07, "JfgAnimCurveNode.is_linear offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimCurveNode, scale) == 0x08, "JfgAnimCurveNode.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimCurveNode, pos) == 0x0C, "JfgAnimCurveNode.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimCurveNode) == 0x2C, "JfgAnimCurveNode must be 44 bytes");
STATIC_ASSERT(offsetof(JfgAnimCurveNode, prev) == 0x24, "JfgAnimCurveNode.prev offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimCurveNode, next) == 0x28, "JfgAnimCurveNode.next offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h signatures and overlay BSS pools. */

static inline JfgAudioLine *jfgGetAudioLines(void) {
    OpaquePtr raw = &gMod044_amaudiolinesreset_bss_1;
    return raw;
}

static inline const JfgAudioListener *jfgAudioListenersFromS32(s32 addr) {
    return (const JfgAudioListener *)(intptr_t)addr;
}

static inline OpaquePtr jfgAudioHandleToOpaque(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline s32 jfgFloatToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline void jfgAudioSndStop(s32 handle) {
    /* TODO: binary passes handle in $a0; game_api.h types amSndStop(void). */
    (void)handle;
    amSndStop();
}

static inline void jfgAudioAmbientStop(s32 handle) {
    /* TODO: binary passes handle in $a0; game_api.h types amAmbientStop(void). */
    (void)handle;
    amAmbientStop();
}

static inline void jfgSiGetAccess(void) {
    __osSiGetAccess(NULL, 0, NULL, NULL);
}

static inline JfgAnimLockonSlot *jfgGetAnimLockonSlots(void) {
    OpaquePtr raw = &animlockon;
    return raw;
}

static inline JfgAnimLockonPath *jfgGetAnimLockonPath(u8 path_id) {
    return (JfgAnimLockonPath *)(uintptr_t)animpath[path_id];
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B01_H */
