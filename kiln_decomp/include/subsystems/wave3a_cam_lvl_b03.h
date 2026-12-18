#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B03_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B03_H

#include <stddef.h>
#include <string.h>
#include "common.h"
#include "types/math.h"

/*
 * Typed structures, constants, and ABI adapters for camera_spline_5.c,
 * camera_spline_6.c, and camera_spline_7.c (batch wave3a_cam_lvl_b03).
 */

#define JFG_CAM_SLOT_COUNT           4
#define JFG_JOY_MAX_PORTS            4
#define JFG_EPROM_SAVE_SLOT_COUNT    6
#define JFG_EPROM_SAVE_SLOT_STRIDE   0x538
#define JFG_CONT_NO_RESPONSE_ERR     0x08U
#define JFG_JOY_BTN_START            0x1000
#define JFG_STICK_DEADZONE           4
#define JFG_STICK_MAX_MAGNITUDE      0x41

#define JFG_REVEAL_SITE_COUNT        5
#define JFG_REVEAL_SCAN_INSNS        64
#define JFG_MIPS_OP_ADDIU            9U
#define JFG_MIPS_MAGIC_IMM16         0x0666U
#define JFG_MIPS_OR_RA_ZERO_BASE     0x03E00025U

#define JFG_GFX_RDPFULLSYNC          0xE9000000U
#define JFG_GFX_ENDDL                0xB8000000U
#define JFG_ZBUF_SEG_OFFSET          0x500

/* 4x4 float matrix accessed linearly by element index (0..15). */
typedef struct JfgFlatMtx44 {
    f32 elem[16];
} JfgFlatMtx44;
STATIC_ASSERT(sizeof(JfgFlatMtx44) == 64, "JfgFlatMtx44 must be 64 bytes");

/* Active camera slot entry at gEngineStateVar_200 (0x4C bytes x 4). */
typedef struct JfgCameraSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale_08;
    Vec3f pos;
    u8 body_18[0x18];
    Vec3f shake_offset;
    u8 tail_3C[0x10];
} JfgCameraSlot;
STATIC_ASSERT(sizeof(JfgCameraSlot) == 0x4C, "JfgCameraSlot must be 76 bytes");
STATIC_ASSERT(offsetof(JfgCameraSlot, pos) == 0x0C, "JfgCameraSlot.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCameraSlot, shake_offset) == 0x30, "JfgCameraSlot.shake_offset offset mismatch");

/* Camera screen-shake envelope slot at gEngineStateVar_203 (0x0C bytes x 4). */
typedef struct JfgCamShake {
    s16 attack_frames;
    s16 sustain_end_frame;
    s16 total_frames;
    s16 elapsed_frames;
    s32 amplitude;
} JfgCamShake;
STATIC_ASSERT(sizeof(JfgCamShake) == 0x0C, "JfgCamShake must be 12 bytes");
STATIC_ASSERT(offsetof(JfgCamShake, elapsed_frames) == 0x06, "JfgCamShake.elapsed_frames offset mismatch");
STATIC_ASSERT(offsetof(JfgCamShake, amplitude) == 0x08, "JfgCamShake.amplitude offset mismatch");

/* Matrix batch conversion list entry at gEngineStateVar_208 (8 bytes each). */
typedef struct JfgCamMatrixListEntry {
    s32 mtx_ptr;
    s16 mtx_type;
    s16 reserved_06;
} JfgCamMatrixListEntry;
STATIC_ASSERT(sizeof(JfgCamMatrixListEntry) == 8, "JfgCamMatrixListEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgCamMatrixListEntry, mtx_type) == 0x04, "JfgCamMatrixListEntry.mtx_type offset mismatch");

/* Target/anchor descriptor passed to lobbycamGetFocalPoint / lobbycamPosition. */
typedef struct JfgLobbyTarget {
    u8 header_00[0x06];
    s16 use_ypr;
    Vec3f pos;
    Vec3f offset;
} JfgLobbyTarget;
STATIC_ASSERT(offsetof(JfgLobbyTarget, use_ypr) == 0x06, "JfgLobbyTarget.use_ypr offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyTarget, pos) == 0x08, "JfgLobbyTarget.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyTarget, offset) == 0x14, "JfgLobbyTarget.offset offset mismatch");

/* Lobby camera rail/zone parameters referenced by gEngineStateVar_225. */
typedef struct JfgLobbyCamera {
    Vec3f anchor;
    u8 reserved_0C[0x08];
    f32 dist;
    f32 height_offset;
    f32 lateral_limit;
    s16 base_yaw;
    s16 fov_angle_limit;
    Vec3f focal_offset;
} JfgLobbyCamera;
STATIC_ASSERT(offsetof(JfgLobbyCamera, dist) == 0x14, "JfgLobbyCamera.dist offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamera, height_offset) == 0x18, "JfgLobbyCamera.height_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamera, lateral_limit) == 0x1C, "JfgLobbyCamera.lateral_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamera, base_yaw) == 0x20, "JfgLobbyCamera.base_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamera, fov_angle_limit) == 0x22, "JfgLobbyCamera.fov_angle_limit offset mismatch");
STATIC_ASSERT(offsetof(JfgLobbyCamera, focal_offset) == 0x24, "JfgLobbyCamera.focal_offset offset mismatch");

/* N64 libultra OSContStatus (4 bytes per port at gEngineStateVar_230). */
typedef struct JfgContStatus {
    u16 type;
    u8 status;
    u8 err_no;
} JfgContStatus;
STATIC_ASSERT(sizeof(JfgContStatus) == 4, "JfgContStatus must be 4 bytes");
STATIC_ASSERT(offsetof(JfgContStatus, err_no) == 3, "JfgContStatus.err_no offset mismatch");

/* N64 libultra OSContPad (6 bytes per port at gEngineStateVar_231 / gEngineStateVar_234). */
typedef struct JfgContPad {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 err_no;
    u8 reserved_05;
} JfgContPad;
STATIC_ASSERT(sizeof(JfgContPad) == 6, "JfgContPad must be 6 bytes");
STATIC_ASSERT(offsetof(JfgContPad, stick_x) == 2, "JfgContPad.stick_x offset mismatch");
STATIC_ASSERT(offsetof(JfgContPad, stick_y) == 3, "JfgContPad.stick_y offset mismatch");
STATIC_ASSERT(offsetof(JfgContPad, err_no) == 4, "JfgContPad.err_no offset mismatch");

/* Level descriptor slice read by camera_helper_12 (mode_6C at +0x6C). */
typedef struct JfgMainLoopLevelDesc {
    u8 header_00[0x6C];
    s8 mode_6C;
} JfgMainLoopLevelDesc;
STATIC_ASSERT(offsetof(JfgMainLoopLevelDesc, mode_6C) == 0x6C, "JfgMainLoopLevelDesc.mode_6C offset mismatch");

/* 64-bit GBI display-list command entry written to gfx buffer. */
typedef struct JfgGfxCmd {
    u32 word0;
    u32 word1;
} JfgGfxCmd;
STATIC_ASSERT(sizeof(JfgGfxCmd) == 8, "JfgGfxCmd must be 8 bytes");

/* Clean scalar/pointer ABI adapters for game_api.h signatures that type pointers as s32/u32/BytePtr*. */
static inline OpaquePtr jfgU32AsOpaque(u32 addr) {
    return (OpaquePtr)(uintptr_t)addr;
}

static inline OpaquePtr jfgS32AsOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline s32 jfgOpaqueAsS32(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline s32 *jfgS32AsHandle(s32 val) {
    return (s32 *)(uintptr_t)(u32)val;
}

static inline BytePtr *jfgS32AsBytePtrArr(s32 val) {
    return (BytePtr *)(uintptr_t)(u32)val;
}

static inline BytePtr *jfgU32VarAsBytePtrArr(u32 *ptr) {
    return (BytePtr *)ptr;
}

static inline s32 *jfgU32VarAsS32Arr(u32 *ptr) {
    return (s32 *)ptr;
}

static inline s16 *jfgVec3fAsS16Arr(Vec3f *vec) {
    return (s16 *)vec;
}

static inline s16 *jfgOpaqueAsS16Arr(OpaquePtr ptr) {
    return (s16 *)ptr;
}

static inline f32 jfgOpaqueAsF32Bits(OpaquePtr ptr) {
    return (f32)(uintptr_t)ptr;
}

static inline f32 jfgS32AsF32Bits(s32 val) {
    return (f32)(uintptr_t)(u32)val;
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B03_H */
