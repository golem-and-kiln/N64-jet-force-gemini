#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B02_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B02_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "game_api.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "subsystems/wave1_pilot_b00.h"

/*
 * Typed camera viewport, user-view, sprite-draw, and RSP display-list helpers
 * for camera_spline.c and camera_spline_4.c (batch wave3a_cam_lvl_b02).
 */

#define JFG_CAM_USERVIEW_COUNT          4
#define JFG_CAM_USERVIEW_UNSET          0x8000
#define JFG_CAM_USERVIEW_ACTIVE         0x01U
#define JFG_CAM_USERVIEW_ENABLE_PENDING 0x02U
#define JFG_CAM_USERVIEW_DISABLE_PENDING 0x04U
#define JFG_CAM_USERVIEW_OVERRIDE_X     0x08U
#define JFG_CAM_USERVIEW_OVERRIDE_Y     0x10U
#define JFG_CAM_USERVIEW_OVERRIDE_W     0x20U
#define JFG_CAM_USERVIEW_OVERRIDE_H     0x40U

#define JFG_CAM_VP_ORTHO_BASE           5
#define JFG_CAM_VP_USER_BASE            10
#define JFG_CAM_VP_USER_BUF_STRIDE      5

#define JFG_CAM_VIDEO_MODE_PAL_BIT      0x01
#define JFG_CAM_VIDEO_MODE_HIRES_2      2
#define JFG_CAM_VIDEO_MODE_HIRES_3      3
#define JFG_CAM_BASE_HALF_W_STD         160U
#define JFG_CAM_BASE_HALF_H_STD         120U
#define JFG_CAM_BASE_HALF_W_HI          224U
#define JFG_CAM_BASE_HALF_H_HI          168U
#define JFG_CAM_WIDE_SCALE_SLOPE        0.25f

#define JFG_CAM_SPRITE_FLIP_Y_FLAG      0x20000000
#define JFG_CAM_PAL_SPRITE_X_SCALE      0.75f
#define JFG_CAM_PROJ_MIN_W_NEG          -2.0f
#define JFG_CAM_MTX_BYTES               0x40
#define JFG_CAM_F32_ONE_BITS            0x3F800000

#define JFG_GFX_CMD_MTX_PROJ            0x01000040U
#define JFG_GFX_CMD_MTX_MODEL_NOPUSH    0x01010040U
#define JFG_GFX_CMD_MTX_MODEL_PUSH      0x01020040U
#define JFG_GFX_CMD_MOVEMEM_VP          0x03800010U
#define JFG_GFX_CMD_VTX_BASE            0x04000012U
#define JFG_GFX_CMD_PERSPNORM           0xB4000000U
#define JFG_GFX_CMD_MOVEWORD_NUMLIGHT   0xBC000002U
#define JFG_GFX_CMD_MOVEWORD_CLIP_RNX   0xBC000404U
#define JFG_GFX_CMD_MOVEWORD_CLIP_RNY   0xBC000C04U
#define JFG_GFX_CMD_MOVEWORD_CLIP_RPX   0xBC001404U
#define JFG_GFX_CMD_MOVEWORD_CLIP_RPY   0xBC001C04U
#define JFG_GFX_CMD_POPMTX              0xBC00000AU
#define JFG_GFX_CMD_SETSCISSOR          0xED000000U
#define JFG_KSEG0_BASE                  0x80000000U

typedef enum JfgCamSplitMode {
    JFG_CAM_SPLIT_ONE_PLAYER   = 0,
    JFG_CAM_SPLIT_TWO_PLAYER   = 1,
    JFG_CAM_SPLIT_THREE_PLAYER = 2,
    JFG_CAM_SPLIT_FOUR_PLAYER  = 3
} JfgCamSplitMode;

/* 52-byte user-defined viewport rectangle and override record at gEngineDataVar_169. */
typedef struct JfgCamUserView {
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    s32 override_x;
    s32 override_y;
    s32 override_w;
    s32 override_h;
    s32 vis_x1;
    s32 vis_y1;
    s32 vis_x2;
    s32 vis_y2;
    u32 flags;
} JfgCamUserView;
STATIC_ASSERT(sizeof(JfgCamUserView) == 0x34, "JfgCamUserView must be 52 bytes");
STATIC_ASSERT(offsetof(JfgCamUserView, override_x) == 0x10, "JfgCamUserView.override_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCamUserView, vis_x1) == 0x20, "JfgCamUserView.vis_x1 offset mismatch");
STATIC_ASSERT(offsetof(JfgCamUserView, flags) == 0x30, "JfgCamUserView.flags offset mismatch");

/* 16-byte N64 RSP Vp_t viewport scale/translation struct at gEngineDataVar_172. */
typedef struct Wave3aCamLvlJfgCamViewport {
    s16 vscale[4];
    s16 vtrans[4];
} Wave3aCamLvlJfgCamViewport;
STATIC_ASSERT(sizeof(Wave3aCamLvlJfgCamViewport) == 0x10, "JfgCamViewport must be 16 bytes");
STATIC_ASSERT(offsetof(Wave3aCamLvlJfgCamViewport, vtrans) == 0x08, "JfgCamViewport.vtrans offset mismatch");

/* 76-byte camera state entry in the array at gEngineStateVar_200. */
typedef struct JfgCamera {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x14];
    f32 fov;
    Vec3f shake_offset;
    u8 reserved_3C[0x0E];
    s16 rot_y_offset;
} JfgCamera;
STATIC_ASSERT(sizeof(JfgCamera) == 0x4C, "JfgCamera must be 76 bytes");
STATIC_ASSERT(offsetof(JfgCamera, pos) == 0x0C, "JfgCamera.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamera, fov) == 0x2C, "JfgCamera.fov offset mismatch");
STATIC_ASSERT(offsetof(JfgCamera, shake_offset) == 0x30, "JfgCamera.shake_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgCamera, rot_y_offset) == 0x4A, "JfgCamera.rot_y_offset offset mismatch");

/* 10-byte sprite billboard vertex pushed by camDoSprite / camDoSpriteDirect / camDo2DSprite. */
typedef struct JfgCamSpriteVtx {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgCamSpriteVtx;
STATIC_ASSERT(sizeof(JfgCamSpriteVtx) == 0x0A, "JfgCamSpriteVtx must be 10 bytes");

/* Partial object layout inspected by camDoSprite and camDo2DSprite. */
typedef struct JfgCamSpriteObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x10];
    f32 sprite_param;
} JfgCamSpriteObj;
STATIC_ASSERT(offsetof(JfgCamSpriteObj, scale) == 0x08, "JfgCamSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSpriteObj, pos) == 0x0C, "JfgCamSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamSpriteObj, sprite_param) == 0x28, "JfgCamSpriteObj.sprite_param offset mismatch");

static inline JfgCamUserView *camUserViews(void) {
    return (JfgCamUserView *)(void *)&gEngineDataVar_169;
}

static inline Wave3aCamLvlJfgCamViewport *camViewports(void) {
    return (Wave3aCamLvlJfgCamViewport *)(void *)&gEngineDataVar_172;
}

static inline JfgTransform *camStdPerspTransform(void) {
    return (JfgTransform *)(void *)&gEngineDataVar_173;
}

static inline const u8 *camViewScaleFlags(void) {
    return (const u8 *)(const void *)&gEngineDataVar_183;
}

static inline const f32 *camViewScaleFactors(void) {
    return (const f32 *)(const void *)&gEngineDataVar_187;
}

static inline JfgCamera *camList(void) {
    return (JfgCamera *)(void *)&gEngineStateVar_200;
}

static inline JfgTransform *camScratchTransform(void) {
    return (JfgTransform *)(void *)&gEngineStateVar_206;
}

static inline u32 camPerspNorm(void) {
    return (u32)(*(const u16 *)(const void *)&gEngineStateVar_213);
}

static inline Mtx44 *camPerspMtx(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_214;
}

static inline Mtx44 *camModelMtx(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_215;
}

static inline Mtx44 *camProjectionMtx(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_216;
}

static inline Mtx44 *camProjOrgMatrices(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_218;
}

static inline Mtx44 *camRotationMtx(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_220;
}

static inline Mtx44 *camInvProjMtx(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_221;
}

static inline Mtx44 *camScratchMtx(void) {
    return (Mtx44 *)(void *)&gEngineStateVar_222;
}

static inline OpaquePtr camS32ToOpaque(s32 val) {
    return (OpaquePtr)(uintptr_t)(u32)val;
}

static inline OpaquePtr camMtxAddrToOpaque(s32 addr) {
    return (OpaquePtr)(uintptr_t)(u32)addr;
}

static inline const JfgTransform *camS32ToTransform(s32 addr) {
    return (const JfgTransform *)(uintptr_t)(u32)addr;
}

static inline u32 camKseg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + JFG_KSEG0_BASE;
}

static inline u32 camKseg0U32(s32 addr) {
    return (u32)addr + JFG_KSEG0_BASE;
}

static inline f32 camBitsToFloat(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline u32 camFloatToBits(f32 val) {
    u32 out = 0U;
    memcpy(&out, &val, sizeof(out));
    return out;
}

static inline void camViGetCurrentSize(u32 *out_w, u32 *out_h) {
    viGetCurrentSize((s32 *)(void *)out_w, (s32 *)(void *)out_h);
}

static inline void camEmitGfxCmd(BytePtr *dl_ptr, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_ptr);
    *dl_ptr += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void camEmitGfxPtrCmd(BytePtr *dl_ptr, u32 word0, const void *ptr) {
    camEmitGfxCmd(dl_ptr, word0, camKseg0Addr(ptr));
}

static inline void camPushVtx(BytePtr *dl_ptr, BytePtr *vtx_ptr, s16 x, s16 y, s16 z) {
    JfgCamSpriteVtx *vtx = (JfgCamSpriteVtx *)(void *)(*vtx_ptr);
    u32 vtx_addr = camKseg0Addr(vtx);
    u32 cmd_word0 = JFG_GFX_CMD_VTX_BASE | (((vtx_addr & 6U) | 8U) << 16);

    vtx->x = x;
    vtx->y = y;
    vtx->z = z;
    vtx->r = 0xFFU;
    vtx->g = 0xFFU;
    vtx->b = 0xFFU;
    vtx->a = 0xFFU;
    camEmitGfxCmd(dl_ptr, cmd_word0, vtx_addr);
    *vtx_ptr += sizeof(JfgCamSpriteVtx);
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B02_H */
