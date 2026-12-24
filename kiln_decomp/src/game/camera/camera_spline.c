/* Camera user-view windows, viewports, scissoring, and projection matrix setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b02.h"

static void camEmitScissor(BytePtr *dl_ptr, u32 x1, u32 y1, u32 x2, u32 y2) {
    u32 x1_fx = (u32)(s32)((f32)x1 * 4.0f) & 0xFFFU;
    u32 y1_fx = (u32)(s32)((f32)y1 * 4.0f) & 0xFFFU;
    u32 x2_fx = (u32)(s32)((f32)x2 * 4.0f) & 0xFFFU;
    u32 y2_fx = (u32)(s32)((f32)y2 * 4.0f) & 0xFFFU;

    camEmitGfxCmd(
        dl_ptr,
        JFG_GFX_CMD_SETSCISSOR | (x1_fx << 12) | y1_fx,
        (x2_fx << 12) | y2_fx
    );
}

void camUserViewTick(void) {
    JfgCamUserView *views = camUserViews();
    Wave3aCamLvlJfgCamViewport *viewports = camViewports();
    s32 view_idx;

    gEngineDataVar_171 = 1 - gEngineDataVar_171;
    for (view_idx = 0; view_idx < JFG_CAM_USERVIEW_COUNT; view_idx++) {
        JfgCamUserView *view = &views[view_idx];
        u32 flags = view->flags;

        if ((flags & JFG_CAM_USERVIEW_DISABLE_PENDING) != 0U) {
            flags &= ~JFG_CAM_USERVIEW_ACTIVE;
            view->flags = flags;
        } else if ((flags & JFG_CAM_USERVIEW_ENABLE_PENDING) != 0U) {
            flags |= JFG_CAM_USERVIEW_ACTIVE;
            view->flags = flags;
        }

        flags &= ~(JFG_CAM_USERVIEW_ENABLE_PENDING | JFG_CAM_USERVIEW_DISABLE_PENDING);
        view->flags = flags;

        if ((flags & JFG_CAM_USERVIEW_ACTIVE) != 0U) {
            s16 vp_x;
            s16 vp_y;
            s16 vp_w;
            s16 vp_h;
            s32 vp_idx;
            Wave3aCamLvlJfgCamViewport *vp;

            if ((flags & JFG_CAM_USERVIEW_OVERRIDE_X) == 0U) {
                vp_x = (s16)((view->x1 * 4) + (((view->x2 - view->x1) + 1) * 2));
            } else {
                vp_x = (s16)(view->override_x * 4);
            }

            if ((flags & JFG_CAM_USERVIEW_OVERRIDE_Y) == 0U) {
                vp_y = (s16)((view->y1 * 4) + (((view->y2 - view->y1) + 1) * 2));
            } else {
                vp_y = (s16)(view->override_y * 4);
            }

            if ((flags & JFG_CAM_USERVIEW_OVERRIDE_W) == 0U) {
                vp_w = (s16)(((view->x2 - view->x1) + 1) * 2);
            } else {
                vp_w = (s16)(view->override_w * 2);
            }

            if ((flags & JFG_CAM_USERVIEW_OVERRIDE_H) == 0U) {
                vp_h = (s16)(((view->y2 - view->y1) + 1) * 2);
            } else {
                vp_h = (s16)(view->override_h * 2);
            }

            vp_idx = (gEngineDataVar_171 * JFG_CAM_VP_USER_BUF_STRIDE) +
                     JFG_CAM_VP_USER_BASE +
                     view_idx;
            vp = &viewports[vp_idx];
            vp->vtrans[0] = vp_x;
            vp->vtrans[1] = vp_y;
            vp->vscale[0] = vp_w;
            vp->vscale[1] = vp_h;
        }
    }
}

void camEnableUserView(s32 view_idx, s32 immediate) {
    JfgCamUserView *view = &camUserViews()[view_idx];

    if (immediate != 0) {
        view->flags |= JFG_CAM_USERVIEW_ACTIVE;
    } else {
        view->flags |= JFG_CAM_USERVIEW_ENABLE_PENDING;
    }
    view->flags &= ~JFG_CAM_USERVIEW_DISABLE_PENDING;
}

void camDisableUserView(s32 view_idx, s32 immediate) {
    JfgCamUserView *view = &camUserViews()[view_idx];

    if (immediate != 0) {
        view->flags &= ~JFG_CAM_USERVIEW_ACTIVE;
    } else {
        view->flags |= JFG_CAM_USERVIEW_DISABLE_PENDING;
    }
    view->flags &= ~JFG_CAM_USERVIEW_ENABLE_PENDING;
}

s32 camIsUserView(s32 view_idx) {
    return (s32)(camUserViews()[view_idx].flags & JFG_CAM_USERVIEW_ACTIVE);
}

void camSetUserView(s32 view_idx, s32 x1, s32 y1, s32 x2, s32 y2) {
    u32 screen_w = 0U;
    u32 screen_h = 0U;
    JfgCamUserView *view = &camUserViews()[view_idx];

    camViGetCurrentSize(&screen_w, &screen_h);
    if (x2 < x1) {
        s32 swap_x = x1;
        x1 = x2;
        x2 = swap_x;
    }
    if (y2 < y1) {
        s32 swap_y = y1;
        y1 = y2;
        y2 = swap_y;
    }

    if (((u32)x1 < screen_w) && (x2 >= 0) && ((u32)y1 < screen_h) && (y2 >= 0)) {
        view->vis_x1 = (x1 < 0) ? 0 : x1;
        view->vis_y1 = (y1 < 0) ? 0 : y1;
        view->vis_x2 = ((u32)x2 >= screen_w) ? (s32)(screen_w - 1U) : x2;
        view->vis_y2 = ((u32)y2 >= screen_h) ? (s32)(screen_h - 1U) : y2;
    } else {
        view->vis_x1 = 0;
        view->vis_y1 = 0;
        view->vis_x2 = 0;
        view->vis_y2 = 0;
    }

    view->x1 = x1;
    view->x2 = x2;
    view->y1 = y1;
    view->y2 = y2;
}

void camSetUserViewSpecial(
    s32 view_idx,
    s32 override_x,
    s32 override_y,
    s32 override_w,
    s32 override_h
) {
    JfgCamUserView *view = &camUserViews()[view_idx];

    if (override_x != JFG_CAM_USERVIEW_UNSET) {
        view->override_x = override_x;
        view->flags |= JFG_CAM_USERVIEW_OVERRIDE_X;
    } else {
        view->flags &= ~JFG_CAM_USERVIEW_OVERRIDE_X;
    }

    if (override_y != JFG_CAM_USERVIEW_UNSET) {
        view->override_y = override_y;
        view->flags |= JFG_CAM_USERVIEW_OVERRIDE_Y;
    } else {
        view->flags &= ~JFG_CAM_USERVIEW_OVERRIDE_Y;
    }

    if (override_w != JFG_CAM_USERVIEW_UNSET) {
        view->override_w = override_w;
        view->flags |= JFG_CAM_USERVIEW_OVERRIDE_W;
    } else {
        view->flags &= ~JFG_CAM_USERVIEW_OVERRIDE_W;
    }

    if (override_h != JFG_CAM_USERVIEW_UNSET) {
        view->override_h = override_h;
        view->flags |= JFG_CAM_USERVIEW_OVERRIDE_H;
    } else {
        view->flags &= ~JFG_CAM_USERVIEW_OVERRIDE_H;
    }
}

s32 camGetVisibleUserView(
    s32 view_idx,
    s32 *out_x1,
    s32 *out_y1,
    s32 *out_x2,
    s32 *out_y2
) {
    const JfgCamUserView *view = &camUserViews()[view_idx];
    s32 vis_y2 = view->vis_y2;

    *out_x1 = view->vis_x1;
    *out_x2 = view->vis_x2;
    *out_y1 = view->vis_y1;
    *out_y2 = vis_y2;
    return ((vis_y2 | *out_x1 | *out_x2 | *out_y1) != 0) ? 1 : 0;
}

void camGetUserView(
    s32 view_idx,
    s32 *out_x1,
    s32 *out_y1,
    s32 *out_x2,
    s32 *out_y2
) {
    const JfgCamUserView *view = &camUserViews()[view_idx];

    *out_x1 = view->x1;
    *out_y1 = view->y1;
    *out_x2 = view->x2;
    *out_y2 = view->y2;
}

void camGetWindowLimits(
    s32 split_mode,
    s32 cam_idx,
    u32 *out_x1,
    u32 *out_y1,
    u32 *out_x2,
    u32 *out_y2
) {
    const JfgCamUserView *view = &camUserViews()[cam_idx];
    s32 video_mode;
    u32 half_w;
    u32 half_h;

    if ((view->flags & JFG_CAM_USERVIEW_ACTIVE) != 0U) {
        *out_x1 = (u32)view->vis_x1;
        *out_y1 = (u32)view->vis_y1;
        *out_x2 = (u32)view->vis_x2;
        *out_y2 = (u32)view->vis_y2;
        return;
    }

    camViGetCurrentSize(out_x2, out_y2);
    video_mode = viGetVideoMode();
    half_w = *out_x2 >> 1;
    half_h = *out_y2 >> 1;
    *out_x1 = 0U;
    *out_y1 = 0U;

    switch ((JfgCamSplitMode)split_mode) {
        case JFG_CAM_SPLIT_TWO_PLAYER:
            if (((video_mode & JFG_CAM_VIDEO_MODE_PAL_BIT) == 0) &&
                (frontGet2PlayerSplit() == 0U)) {
                if (cam_idx == 0) {
                    *out_y2 = half_h;
                } else {
                    *out_y1 = half_h;
                }
            } else if (cam_idx == 0) {
                *out_x2 = half_w;
            } else {
                *out_x1 = half_w;
            }
            break;

        case JFG_CAM_SPLIT_THREE_PLAYER:
        case JFG_CAM_SPLIT_FOUR_PLAYER:
            if ((cam_idx & 1) != 0) {
                *out_x1 = half_w;
            } else {
                *out_x2 = half_w;
            }
            if ((cam_idx & 2) != 0) {
                *out_y1 = half_h;
            } else {
                *out_y2 = half_h;
            }
            break;

        case JFG_CAM_SPLIT_ONE_PLAYER:
        default:
            break;
    }
}

void camSetView(BytePtr *dl_ptr, BytePtr *mtx_ptr) {
    u32 x1 = 0U;
    u32 y1 = 0U;
    u32 x2 = 0U;
    u32 y2 = 0U;
    s32 cam_idx = gEngineStateVar_205;
    s32 video_mode;
    u32 vp_w;
    u32 vp_h;

    camGetWindowLimits(gEngineStateVar_204, cam_idx, &x1, &y1, &x2, &y2);
    video_mode = viGetVideoMode();
    if ((video_mode == JFG_CAM_VIDEO_MODE_HIRES_2) ||
        (video_mode == JFG_CAM_VIDEO_MODE_HIRES_3)) {
        vp_w = JFG_CAM_BASE_HALF_W_HI;
        vp_h = JFG_CAM_BASE_HALF_H_HI;
    } else {
        vp_w = JFG_CAM_BASE_HALF_W_STD;
        vp_h = JFG_CAM_BASE_HALF_H_STD;
    }

    if (gEngineStateVar_204 >= JFG_CAM_SPLIT_THREE_PLAYER) {
        vp_w >>= 1;
        vp_h >>= 1;
    }

    if (camViewScaleFlags()[cam_idx] != 0U) {
        f32 scale_factor =
            (JFG_CAM_WIDE_SCALE_SLOPE * (camViewScaleFactors()[cam_idx] - 1.0f)) + 1.0f;

        vp_w = (u32)((f32)vp_w * scale_factor);
        vp_h = (u32)((f32)vp_h * scale_factor);
        camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_CLIP_RNX, 1U);
        camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_CLIP_RNY, 1U);
        camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_CLIP_RPX, 0xFFFFU);
        camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_CLIP_RPY, 0xFFFFU);
    }

    camEmitScissor(dl_ptr, x1, y1, x2, y2);
    camSetViewport(dl_ptr, (s32)vp_w, (s32)vp_h, (x2 + x1) >> 1, (y2 + y1) >> 1);
    if (mtx_ptr != NULL) {
        camSetProjMtx(dl_ptr, mtx_ptr);
    }
}

void camSetScissor(BytePtr *dl_ptr) {
    u32 x1 = 0U;
    u32 y1 = 0U;
    u32 x2 = 0U;
    u32 y2 = 0U;

    camGetWindowLimits(gEngineStateVar_204, gEngineStateVar_205, &x1, &y1, &x2, &y2);
    camEmitScissor(dl_ptr, x1, y1, x2, y2);
}

void camGetPlayerProjMtx(s32 player_idx, s32 *out_mtx) {
    (void)player_idx;
    mathMtxCatF(&gEngineStateVar_220, &gEngineStateVar_214, out_mtx);
}

void camSetProjMtx(BytePtr *dl_ptr, BytePtr *mtx_ptr) {
    JfgCamera *cam = &camList()[gEngineStateVar_205];
    JfgTransform *xf = camScratchTransform();
    f32 cam_fov = cam->fov;

    if ((gEngineStateVar_224 != cam_fov) || (camViewScaleFlags()[gEngineStateVar_205] != 0U)) {
        camSetFOV(cam_fov, 0);
    }

    if (dl_ptr != NULL) {
        camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_PERSPNORM, camPerspNorm());
    }

    xf->rot_x = (s16)((s32)cam->rot_x + 0x8000);
    xf->rot_y = (s16)((s32)cam->rot_y + (s32)cam->rot_y_offset);
    xf->rot_z = cam->rot_z;
    xf->pos.x = -cam->pos.x;
    xf->pos.y = -cam->pos.y;
    xf->pos.z = -cam->pos.z;
    if (gEngineStateVar_209 != 0) {
        xf->pos.x -= cam->shake_offset.x;
        xf->pos.y -= cam->shake_offset.y;
        xf->pos.z -= cam->shake_offset.z;
    }

    matrixXyzYprBuild(xf, camRotationMtx());
    mathMtxCatF(&gEngineStateVar_220, &gEngineStateVar_214, &gEngineStateVar_216);

    if (dl_ptr != NULL) {
        mathMtxF2L(&gEngineStateVar_216, *mtx_ptr);
        camEmitGfxPtrCmd(dl_ptr, JFG_GFX_CMD_MTX_PROJ, *mtx_ptr);
        *mtx_ptr += JFG_CAM_MTX_BYTES;
    }

    xf->rot_x = (s16)(-0x8000 - (s32)cam->rot_x);
    xf->rot_y = (s16)(-((s32)cam->rot_y + (s32)cam->rot_y_offset));
    xf->rot_z = (s16)(-(s32)cam->rot_z);
    xf->pos.x = cam->pos.x;
    xf->pos.y = cam->pos.y;
    xf->pos.z = cam->pos.z;
    if (gEngineStateVar_209 != 0) {
        xf->pos.x += cam->shake_offset.x;
        xf->pos.y += cam->shake_offset.y;
        xf->pos.z += cam->shake_offset.z;
    }

    matrixRpyXyzBuild(xf, camInvProjMtx());
    mathMtxF2L(&gEngineStateVar_221, &gEngineStateVar_219);
}

void camOrthoYAspect(f32 aspect) {
    gEngineDataVar_178 = aspect;
}

void camStandardOrtho(BytePtr *dl_ptr, BytePtr *mtx_ptr) {
    u32 screen_w = 0U;
    u32 screen_h = 0U;
    Wave3aCamLvlJfgCamViewport *vp;
    s16 half_w_fx;

    camViGetCurrentSize(&screen_w, &screen_h);
    vp = &camViewports()[gEngineStateVar_205 + JFG_CAM_VP_ORTHO_BASE];
    half_w_fx = (s16)(screen_w * 2U);
    vp->vscale[0] = half_w_fx;
    vp->vscale[1] = half_w_fx;
    vp->vtrans[0] = half_w_fx;
    vp->vtrans[1] = (s16)(screen_h * 2U);

    camEmitGfxPtrCmd(dl_ptr, JFG_GFX_CMD_MOVEMEM_VP, vp);
    camCopyOrthoMatrix(&gEngineStateVar_216);
    mathMtxF2L(&gEngineStateVar_216, *mtx_ptr);
    camEmitGfxPtrCmd(dl_ptr, JFG_GFX_CMD_MTX_PROJ, *mtx_ptr);
    *mtx_ptr += JFG_CAM_MTX_BYTES;
}

void camStandardPersp(BytePtr *dl_ptr, BytePtr *mtx_ptr) {
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_PERSPNORM, camPerspNorm());
    matrixXyzYprBuild(camStdPerspTransform(), camScratchMtx());
    mathMtxCatF(&gEngineStateVar_222, &gEngineStateVar_214, &gEngineStateVar_216);
    mathMtxF2L(&gEngineStateVar_216, *mtx_ptr);
    camEmitGfxPtrCmd(dl_ptr, JFG_GFX_CMD_MTX_PROJ, *mtx_ptr);
    *mtx_ptr += JFG_CAM_MTX_BYTES;
}

void camSetViewport(
    BytePtr *dl_ptr,
    s32 width,
    s32 height,
    u32 center_x,
    u32 center_y
) {
    s32 cam_idx = gEngineStateVar_205;
    Wave3aCamLvlJfgCamViewport *viewports = camViewports();
    Wave3aCamLvlJfgCamViewport *vp;

    if ((camUserViews()[cam_idx].flags & JFG_CAM_USERVIEW_ACTIVE) == 0U) {
        vp = &viewports[cam_idx];
        vp->vtrans[0] = (s16)(center_x * 4U);
        vp->vtrans[1] = (s16)(center_y * 4U);
        vp->vscale[0] = (s16)(width * 4);
        vp->vscale[1] = (s16)(height * 4);
    } else {
        s32 vp_idx = (gEngineDataVar_171 * JFG_CAM_VP_USER_BUF_STRIDE) +
                     JFG_CAM_VP_USER_BASE +
                     cam_idx;
        vp = &viewports[vp_idx];
    }

    camEmitGfxPtrCmd(dl_ptr, JFG_GFX_CMD_MOVEMEM_VP, vp);
}
