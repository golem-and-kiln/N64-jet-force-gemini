/* Camera sprite rendering, model matrix stack, getters, and 3D/2D point projection. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b02.h"

static void camPushModelMtxToDl(BytePtr *dl_ptr, s32 *mtx_ptr, u32 mtx_cmd) {
    mathMtxF2L(&gEngineStateVar_223, camMtxAddrToOpaque(*mtx_ptr));
    gEngineStateVar_217 = *mtx_ptr;
    camEmitGfxCmd(dl_ptr, mtx_cmd, camKseg0U32(*mtx_ptr));
    *mtx_ptr += JFG_CAM_MTX_BYTES;
}

static void camDrawBillboardSprite(
    BytePtr *dl_ptr,
    s32 *mtx_ptr,
    BytePtr *vtx_ptr,
    s32 spr_raw,
    s16 x,
    s16 y,
    s16 z,
    s16 rot_z,
    f32 scale,
    f32 pal_y_scale,
    f32 sprite_param,
    s32 flags,
    u8 alpha
) {
    s32 angle = (s32)camList()[gEngineStateVar_205].rot_z + (s32)rot_z;
    f32 scale_x = scale * gEngineDataVar_180;
    f32 scale_y = gEngineStateVar_367;
    u32 dp_flags;

    camPushVtx(dl_ptr, vtx_ptr, x, y, z);

    if ((viGetVideoMode() & JFG_CAM_VIDEO_MODE_PAL_BIT) != 0) {
        scale_x *= JFG_CAM_PAL_SPRITE_X_SCALE;
        scale_y *= pal_y_scale;
    }

    mathRSMtxBuild(angle, scale_x, scale_y, camModelMtx());
    if ((flags & JFG_CAM_SPRITE_FLIP_Y_FLAG) != 0) {
        matrixID(&gEngineStateVar_222);
        camScratchMtx()->m[1][1] = -1.0f;
        mathMtxCatF(&gEngineStateVar_215, &gEngineStateVar_222, &gEngineStateVar_215);
    }

    mathMtxF2L(&gEngineStateVar_215, camMtxAddrToOpaque(*mtx_ptr));
    gEngineStateVar_217 = *mtx_ptr;
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MTX_MODEL_PUSH, camKseg0U32(*mtx_ptr));
    *mtx_ptr += JFG_CAM_MTX_BYTES;

    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_NUMLIGHT, 1U);
    dp_flags = (u32)flags & ~1U;
    if ((dp_flags & 4U) != 0U) {
        dp_flags |= 1U;
    }
    sprDPset(dl_ptr, camS32ToOpaque(spr_raw), (s32)(dp_flags & 0xFU), sprite_param, alpha);
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_POPMTX, 0U);
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_NUMLIGHT, 0U);
}

void camOffsetZero(s32 unused_x, s32 unused_y) {
    (void)unused_x;
    (void)unused_y;
}

void camDoSprite(
    BytePtr *dl_ptr,
    s32 *mtx_ptr,
    BytePtr *vtx_ptr,
    OpaquePtr obj_raw,
    s32 spr_raw,
    s32 flags,
    u8 alpha
) {
    const JfgCamSpriteObj *obj = obj_raw;

    camDrawBillboardSprite(
        dl_ptr,
        mtx_ptr,
        vtx_ptr,
        spr_raw,
        (s16)(s32)obj->pos.x,
        (s16)(s32)obj->pos.y,
        (s16)(s32)obj->pos.z,
        obj->rot_z,
        obj->scale,
        gEngineDataVar_772,
        obj->sprite_param,
        flags,
        alpha
    );
}

void camDoSpriteDirect(
    BytePtr *dl_ptr,
    s32 *mtx_ptr,
    BytePtr *vtx_ptr,
    s32 spr_raw,
    s16 x,
    s16 y,
    s16 z,
    s16 rot_z,
    f32 scale,
    s32 sprite_param_bits,
    s32 flags,
    u8 alpha
) {
    camDrawBillboardSprite(
        dl_ptr,
        mtx_ptr,
        vtx_ptr,
        spr_raw,
        x,
        y,
        z,
        rot_z,
        scale,
        gEngineDataVar_773,
        camBitsToFloat((u32)sprite_param_bits),
        flags,
        alpha
    );
}

void camDo2DSprite(
    BytePtr *dl_ptr,
    s32 *mtx_ptr,
    BytePtr *vtx_ptr,
    OpaquePtr obj_raw,
    s32 spr_raw,
    s32 flags,
    u8 alpha
) {
    const JfgCamSpriteObj *obj = obj_raw;
    JfgTransform *xf = camScratchTransform();
    Mtx44 scale_mtx;
    Mtx44 rot_mtx;
    u32 scale_bits;

    if (spr_raw == 0) {
        return;
    }

    camPushVtx(
        dl_ptr,
        vtx_ptr,
        (s16)(s32)obj->pos.x,
        (s16)(s32)obj->pos.y,
        (s16)(s32)obj->pos.z
    );

    xf->rot_x = (s16)(-obj->rot_x);
    xf->rot_y = (s16)(-obj->rot_y);
    xf->rot_z = (s16)((s32)camList()[gEngineStateVar_205].rot_z + (s32)obj->rot_z);
    xf->pos.x = 0.0f;
    xf->pos.y = 0.0f;
    xf->pos.z = 0.0f;

    scale_bits = camFloatToBits(obj->scale);
    if (gEngineStateVar_207 != 0) {
        mathScaleMtx(&scale_mtx, (s32)scale_bits, (s32)scale_bits, JFG_CAM_F32_ONE_BITS);
        mathRSMtxBuild(0, 1.0f, gEngineStateVar_367, &rot_mtx);
        mathMtxCatF(&rot_mtx, &scale_mtx, &gEngineStateVar_222);
    } else {
        mathScaleMtx(&gEngineStateVar_222, (s32)scale_bits, (s32)scale_bits, JFG_CAM_F32_ONE_BITS);
    }

    matrixXyzYprBuild(xf, &rot_mtx);
    mathMtxCatF(&gEngineStateVar_222, &rot_mtx, &gEngineStateVar_215);

    mathMtxF2L(&gEngineStateVar_215, camMtxAddrToOpaque(*mtx_ptr));
    gEngineStateVar_217 = *mtx_ptr;
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MTX_MODEL_PUSH, camKseg0U32(*mtx_ptr));
    *mtx_ptr += JFG_CAM_MTX_BYTES;

    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_NUMLIGHT, 1U);
    sprDPset(dl_ptr, camS32ToOpaque(spr_raw), flags, obj->sprite_param, alpha);
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_POPMTX, 0U);
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_MOVEWORD_NUMLIGHT, 0U);
}

void camPushFloatModelMtx(BytePtr *dl_ptr, s32 *mtx_ptr, s32 *in_mtx_raw) {
    memcpy(camModelMtx(), in_mtx_raw, sizeof(Mtx44));
    mathMtxCatF(in_mtx_raw, &gEngineStateVar_216, &gEngineStateVar_223);
    camPushModelMtxToDl(dl_ptr, mtx_ptr, JFG_GFX_CMD_MTX_MODEL_NOPUSH);
}

void camPushMuzzleMtx(
    BytePtr *dl_ptr,
    s32 *mtx_ptr,
    OpaquePtr offset_raw,
    s32 *in_mtx_raw
) {
    const Vec3f *offset = offset_raw;
    Mtx44 *model = camModelMtx();
    Mtx44 combined;
    Vec3f transformed;

    model->m[3][0] = 0.0f;
    model->m[3][1] = 0.0f;
    model->m[3][2] = 0.0f;
    mathMtxCatF(in_mtx_raw, model, &combined);
    *model = combined;

    mathMtxXFMF(
        model,
        offset->x,
        offset->y,
        offset->z,
        &transformed.x,
        &transformed.y,
        &transformed.z
    );
    model->m[3][0] = offset->x;
    model->m[3][1] = offset->y;
    model->m[3][2] = offset->z;

    mathMtxCatF(model, &gEngineStateVar_216, &gEngineStateVar_223);
    camPushModelMtxToDl(dl_ptr, mtx_ptr, JFG_GFX_CMD_MTX_MODEL_NOPUSH);
}

void camScaleModelMtx(BytePtr *dl_ptr, s32 *mtx_ptr, f32 scale) {
    if (scale != 1.0f) {
        matrixScale(scale, scale, scale, &gEngineStateVar_215);
        mathMtxCatF(&gEngineStateVar_215, &gEngineStateVar_216, &gEngineStateVar_223);
        camPushModelMtxToDl(dl_ptr, mtx_ptr, JFG_GFX_CMD_MTX_MODEL_NOPUSH);
    }
}

void camPushModelMtx(
    BytePtr *dl_ptr,
    s32 *mtx_ptr,
    s32 transform_addr,
    f32 squash_y,
    f32 trans_y
) {
    matrixScaleRpyXyzBuild(camS32ToTransform(transform_addr), camModelMtx());
    if (trans_y != 0.0f) {
        mathTransY(&gEngineStateVar_215, trans_y);
    }
    if (squash_y != 1.0f) {
        mathSquashY(&gEngineStateVar_215, squash_y);
    }
    mathMtxCatF(&gEngineStateVar_215, &gEngineStateVar_216, &gEngineStateVar_223);
    camPushModelMtxToDl(dl_ptr, mtx_ptr, JFG_GFX_CMD_MTX_MODEL_NOPUSH);
}

void camRestoreModelMtx(BytePtr *dl_ptr) {
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_POPMTX, 0U);
}

void camPopModelMtx(BytePtr *dl_ptr) {
    camEmitGfxCmd(dl_ptr, JFG_GFX_CMD_POPMTX, 0U);
}

OpaquePtr camGetPtr(void) {
    return &camList()[gEngineStateVar_205];
}

s32 * camGetListPtr(void) {
    return &gEngineStateVar_200;
}

s32 * camGetInvProjMtx(void) {
    return &gEngineStateVar_221;
}

OpaquePtr camGetProjOrgMtx(void) {
    return &camProjOrgMatrices()[gEngineDataVar_181];
}

s32 * camGetProjectionMtx(void) {
    return &gEngineStateVar_216;
}

s32 * camGetRotationMtx(void) {
    return &gEngineStateVar_220;
}

s32 camProjectPoint(
    f32 x,
    f32 y,
    f32 z,
    f32 *out_x,
    f32 *out_y,
    u8 apply_rot
) {
    const Mtx44 *persp = camPerspMtx();
    f32 w_neg;
    s32 visible = 0;

    if (apply_rot != 0U) {
        mathMtxXFMF(&gEngineStateVar_220, x, y, z, &x, &y, &z);
    }

    w_neg = -(persp->m[2][3] * z);
    if (w_neg < JFG_CAM_PROJ_MIN_W_NEG) {
        s32 cam_idx = gEngineStateVar_205;
        const Wave3aCamLvlJfgCamViewport *vp = &camViewports()[cam_idx];

        if ((camUserViews()[cam_idx].flags & JFG_CAM_USERVIEW_ACTIVE) != 0U) {
            s32 vp_idx = (gEngineDataVar_171 * JFG_CAM_VP_USER_BUF_STRIDE) +
                         JFG_CAM_VP_USER_BASE +
                         cam_idx;
            vp = &camViewports()[vp_idx];
        }

        visible = 1;
        *out_x = (f32)(vp->vtrans[0] >> 2) -
                 (((persp->m[0][0] * x) * (f32)(vp->vscale[0] >> 2)) / w_neg);
        *out_y = (f32)(vp->vtrans[1] >> 2) +
                 (((persp->m[1][1] * y) * (f32)(vp->vscale[1] >> 2)) / w_neg);
    }

    return visible;
}

void camReversePoint(
    f32 screen_x,
    f32 screen_y,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z,
    u8 apply_inv_rot
) {
    const Wave3aCamLvlJfgCamViewport *vp = &camViewports()[gEngineStateVar_205];
    const Mtx44 *persp = camPerspMtx();
    f32 w_term = persp->m[2][3] * ((*out_z) * persp->m[2][2]);
    f32 center_y = (f32)(vp->vtrans[1] >> 2);

    *out_x = (((f32)(vp->vtrans[0] >> 2) - screen_x) * w_term) /
             (persp->m[0][0] * (f32)(vp->vscale[0] >> 2));
    *out_y = ((screen_y - center_y) * w_term) /
             (persp->m[1][1] * (f32)(vp->vscale[1] >> 2));

    if (apply_inv_rot != 0U) {
        mathMtxXFMF(&gEngineStateVar_221, *out_x, *out_y, *out_z, out_x, out_y, out_z);
    }
}
