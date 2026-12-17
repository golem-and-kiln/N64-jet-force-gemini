#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B04_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B04_H

#include <stddef.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"

/*
 * Typed structures, constants, and ABI boundary adapters for
 * camera_spline_7_ops.c, camera_spline_8.c, and camera_spline_ops.c
 * (batch wave3a_cam_lvl_b04).
 */

#define JFG_GFX_SETSCISSOR 0xED000000U
#define JFG_GFX_FULLSYNC   0xE9000000U
#define JFG_GFX_ENDDL      0xB8000000U

#define JFG_Q16_INV_SCALE  (1.0f / 65536.0f)

#define JFG_ANGLE_QUARTER  0x4000
#define JFG_ANGLE_HALF     0x8000
#define JFG_ANGLE_3QUARTER 0xC000
#define JFG_ANGLE_MASK     0xFFFF
#define JFG_TRIG_TABLE_LEN 0x400

#define JFG_CAM_DEBUG_WIN_ID 4

/* Camera viewport/scissor configuration slot (0x34 bytes per mode in gEngineDataVar_170). */
typedef struct JfgCamViewportConfig {
    u32 flags;
    u8 reserved_04[0x30];
} JfgCamViewportConfig;

STATIC_ASSERT(sizeof(JfgCamViewportConfig) == 0x34, "JfgCamViewportConfig must be 52 bytes");
STATIC_ASSERT(offsetof(JfgCamViewportConfig, flags) == 0x00, "JfgCamViewportConfig.flags offset mismatch");

/* Per-character save slot inside gameplay state (0x76 bytes). */
typedef struct JfgCamSaveCharSlot {
    u8 reserved_00[0x04];
    u16 level_packed_04;
    u8 reserved_06[0x5E];
    u16 unlock_mask_64;
    u8 reserved_66[0x0B];
    s8 status_71;
    u8 reserved_72[0x02];
    u16 level_packed_74;
} JfgCamSaveCharSlot;

STATIC_ASSERT(sizeof(JfgCamSaveCharSlot) == 0x76, "JfgCamSaveCharSlot must be 118 bytes");
STATIC_ASSERT(offsetof(JfgCamSaveCharSlot, level_packed_04) == 0x04, "JfgCamSaveCharSlot.level_packed_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSaveCharSlot, unlock_mask_64) == 0x64, "JfgCamSaveCharSlot.unlock_mask_64 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSaveCharSlot, status_71) == 0x71, "JfgCamSaveCharSlot.status_71 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSaveCharSlot, level_packed_74) == 0x74, "JfgCamSaveCharSlot.level_packed_74 offset mismatch");

/* Gameplay save state block accessed during level transitions. */
typedef struct JfgCamSaveGame {
    u8 reserved_00[0x15C];
    JfgCamSaveCharSlot chars[4];
    u8 reserved_334[0x1E0];
    s32 region_word_514;
} JfgCamSaveGame;

STATIC_ASSERT(offsetof(JfgCamSaveGame, chars) == 0x15C, "JfgCamSaveGame.chars offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSaveGame, region_word_514) == 0x514, "JfgCamSaveGame.region_word_514 offset mismatch");

/* Input/output Q12 short vector pair used by fastShortReflection. */
typedef struct JfgShortReflectionPair {
    Vec3s incident;
    Vec3s reflected;
} JfgShortReflectionPair;

STATIC_ASSERT(sizeof(JfgShortReflectionPair) == 12, "JfgShortReflectionPair must be 12 bytes");
STATIC_ASSERT(offsetof(JfgShortReflectionPair, incident) == 0x00, "JfgShortReflectionPair.incident offset mismatch");
STATIC_ASSERT(offsetof(JfgShortReflectionPair, reflected) == 0x06, "JfgShortReflectionPair.reflected offset mismatch");

/* Full-signature helpers for functions whose game_api.h prototypes omit or mistype parameters. */
void cameraHelper16BuildMtx(Mtx44 *out_mtx, const Vec3s *angles);
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Zero-cast typed accessors and ABI boundary adapters for game_api.h symbols. */
static inline const JfgCamViewportConfig *camGetViewportConfigs(void) {
    const void *raw = &gEngineDataVar_170;
    return raw;
}

static inline JfgGfxCommand *camAllocGfxCmd(BytePtr *dl_head) {
    void *raw = *dl_head;
    JfgGfxCommand *cmd = raw;
    *dl_head += sizeof(JfgGfxCommand);
    return cmd;
}

static inline u32 *camGetGfxBaseTable(void) {
    void *raw = &gfxBase;
    return raw;
}

static inline JfgGfxCommand *camGfxCurrentCmd(void) {
    uintptr_t addr = (uintptr_t)gfx;
    void *raw = (void *)addr;
    return raw;
}

static inline void camGfxAdvance(void) {
    gfx += (u32)sizeof(JfgGfxCommand);
}

static inline BytePtr *camGfxCursorPtr(void) {
    void *raw = &gfx;
    return raw;
}

static inline JfgCamSaveGame *camGetSaveGame(void) {
    uintptr_t addr = (uintptr_t)gameplay;
    void *raw = (void *)addr;
    return raw;
}

static inline const f32 *camGetSinTable(void) {
    const void *raw = &gEngineDataVar_514;
    return raw;
}

static inline const s16 *camGetAtanTable(void) {
    const void *raw = &gEngineDataVar_515;
    return raw;
}

static inline const s32 *camGetMemCounters(void) {
    const void *raw = &gEngineStateVar_279;
    return raw;
}

static inline OpaquePtr camIntToOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline OpaquePtr camUintToOpaque(u32 val) {
    return (OpaquePtr)(uintptr_t)val;
}

static inline s32 *camIntToS32Ptr(s32 val) {
    return (s32 *)(uintptr_t)(u32)val;
}

static inline const JfgObject *camPlayerFromId(s32 player_idx) {
    uintptr_t addr = (uintptr_t)(u32)objGetPlayerNo(player_idx);
    const void *raw = (const void *)addr;
    return raw;
}

static inline void camFontWindowDraw(BytePtr *dl_cursor, s32 window_id) {
    fontWindowDraw(dl_cursor, (s32)(intptr_t)&mtx, (s32)(intptr_t)&vtx, window_id);
}

static inline void camFontPrintXY(BytePtr *dl_cursor, s16 x, s16 y, const u8 *text) {
    /* TODO: game_api.h mistypes fontPrintXY as (s16, s32, s32, s32) instead of (BytePtr *, s16, s16, BytePtr, s32). */
    fontPrintXY((s16)(intptr_t)dl_cursor, (s32)x, (s32)y, (s32)(intptr_t)text);
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B04_H */
