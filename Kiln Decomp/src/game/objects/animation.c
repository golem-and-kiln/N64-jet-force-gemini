/* Object shard/limb rendering, simple mesh drawing, 3D tracers, and debug line helpers. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b02.h"

s32 objPrintShardCluster(BytePtr *obj_raw) {
    OpaquePtr raw = obj_raw;
    JfgAnimShardLimbObj *obj = raw;
    JfgAnimShardLimbState *state = obj->state;
    BytePtr *gfx_cursor = jfgAnimGlobalGfxCursor();

    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;

    camPushModelMtx(gfx_cursor, jfgAnimGlobalMtxCursor(), jfgAnimOpaqueToWord(obj), 1.0f, 0.0f);
    texDPInit(gfx_cursor);

    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETPRIMCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA | (u32)obj->alpha);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETENVCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_MODELDL, 0U);

    if (state->use_setup_cmd != 0U) {
        jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SHARD_SETUP, JFG_ANIM_SHARD_SETUP_SEG);
    }

    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_DL_OP, jfgAnimKseg0FromU32(state->dl_primary));
    camRestoreModelMtx(gfx_cursor);
    texDPInit(gfx_cursor);

    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETPRIMCOLOR, JFG_ANIM_WHITE_RGBA);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETENVCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA);
    return 0;
}

s32 objPrintSeveredLimb(BytePtr *obj_raw) {
    OpaquePtr raw = obj_raw;
    JfgAnimShardLimbObj *obj = raw;
    JfgAnimShardLimbState *state = obj->state;
    BytePtr *gfx_cursor = jfgAnimGlobalGfxCursor();
    u32 branch_dl;

    texDPInit(gfx_cursor);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETPRIMCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA | (u32)obj->alpha);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETENVCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA);

    camPushModelMtx(gfx_cursor, jfgAnimGlobalMtxCursor(), jfgAnimOpaqueToWord(obj), 1.0f, 0.0f);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_MODELDL, 0U);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SHARD_SETUP, JFG_ANIM_SHARD_SETUP_SEG);

    if (obj->alpha == JFG_ANIM_ALPHA_OPAQUE) {
        branch_dl = state->dl_primary;
    } else {
        branch_dl = state->dl_translucent;
    }
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_DL_OP, jfgAnimKseg0FromU32(branch_dl));

    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_MODELDL, 0U);
    camRestoreModelMtx(gfx_cursor);

    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETPRIMCOLOR, JFG_ANIM_WHITE_RGBA);
    jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETENVCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA);
    return texDPInit(gfx_cursor);
}

OpaquePtr objDrawSimpleObject(
    BytePtr *obj_raw,
    s32 *verts,
    s32 vert_count,
    s32 *tris,
    s32 tri_count,
    s32 tex_raw,
    s32 render_flags,
    s32 tex_frame,
    s32 squash_y_bits,
    s32 prim_rgb,
    s32 prim_alpha
) {
    BytePtr *gfx_cursor = jfgAnimGlobalGfxCursor();
    s32 has_texture = 0;
    u32 vtx_addr;
    u32 vtx_cmd0;
    u32 tri_addr;
    u32 tri_cmd0;

    camPushModelMtx(
        gfx_cursor,
        jfgAnimGlobalMtxCursor(),
        jfgAnimOpaqueToWord(obj_raw),
        jfgAnimBitsS32ToF32(squash_y_bits),
        0.0f
    );

    if ((render_flags & JFG_ANIM_SIMPLE_SKIP_COL_MASK) == 0) {
        u32 rgb = (u32)prim_rgb & 0xFFU;
        u32 prim_rgba = (rgb << 24) | (rgb << 16) | (rgb << 8) | ((u32)prim_alpha & 0xFFU);

        jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETPRIMCOLOR, prim_rgba);
        jfgAnimEmitGlobalGfxCmd(JFG_ANIM_GFX_SETENVCOLOR, JFG_ANIM_WHITE_TRANSP_RGBA);
    }

    if (tex_raw != 0) {
        has_texture = 1;
    }
    if (prim_alpha < (s32)JFG_ANIM_ALPHA_OPAQUE) {
        render_flags |= JFG_ANIM_SIMPLE_XLU_FLAG;
    }

    texDPTextureX(gfx_cursor, jfgAnimWordToOpaque(tex_raw), render_flags, tex_frame);

    vtx_addr = jfgAnimKseg0Addr(verts);
    vtx_cmd0 = ((((u32)(vert_count * 8) | (vtx_addr & 6U)) & 0xFFU) << 16)
        | JFG_ANIM_GFX_VTX_OP
        | (((u32)(vert_count * 10) + 8U) & 0xFFFFU);
    jfgAnimEmitGlobalGfxCmd(vtx_cmd0, vtx_addr);

    tri_addr = jfgAnimKseg0Addr(tris);
    tri_cmd0 = (((((u32)(tri_count - 1) << 4) | (u32)has_texture) & 0xFFU) << 16)
        | JFG_ANIM_GFX_TRI_OP
        | (((u32)tri_count << 4) & 0xFFFFU);
    jfgAnimEmitGlobalGfxCmd(tri_cmd0, tri_addr);

    camPopModelMtx(gfx_cursor);
    return NULL;
}

OpaquePtr objDrawTracer(
    BytePtr *dl_cursor,
    BytePtr *vtx_cursor,
    s32 tex_raw,
    s32 *tris,
    BytePtr *start_pos_raw,
    BytePtr *end_pos_raw,
    f32 half_width,
    s32 prim_rgba,
    s32 env_rgba,
    s32 render_flags
) {
    OpaquePtr start_opaque = start_pos_raw;
    OpaquePtr end_opaque = end_pos_raw;
    const Vec3f *start_pos = start_opaque;
    const Vec3f *end_pos = end_opaque;
    s32 *rot_mtx;
    Vec3f cam_end;
    Vec3f cam_start;
    BytePtr dl;
    OpaquePtr vtx_opaque;
    JfgAnimTracerVertex *vtx;
    f32 proj_end_x = 0.0f;
    f32 proj_end_y = 0.0f;
    f32 proj_start_x = 0.0f;
    f32 proj_start_y = 0.0f;

    if ((start_pos->x == end_pos->x) && (start_pos->y == end_pos->y) && (start_pos->z == end_pos->z)) {
        return NULL;
    }

    rot_mtx = camGetRotationMtx();
    mathMtxXFMF(rot_mtx, end_pos->x, end_pos->y, end_pos->z, &cam_end.x, &cam_end.y, &cam_end.z);
    mathMtxXFMF(rot_mtx, start_pos->x, start_pos->y, start_pos->z, &cam_start.x, &cam_start.y, &cam_start.z);

    if ((cam_end.z > JFG_ANIM_TRACER_NEAR_Z) && (cam_start.z > JFG_ANIM_TRACER_NEAR_Z)) {
        return NULL;
    }

    if (cam_end.z > JFG_ANIM_TRACER_NEAR_Z) {
        f32 clip_t = (JFG_ANIM_TRACER_NEAR_Z - cam_end.z) / (cam_start.z - cam_end.z);
        cam_end.z = JFG_ANIM_TRACER_NEAR_Z;
        cam_end.x += (cam_start.x - cam_end.x) * clip_t;
        cam_end.y += (cam_start.y - cam_end.y) * clip_t;
    } else if (cam_start.z > JFG_ANIM_TRACER_NEAR_Z) {
        f32 clip_t = (JFG_ANIM_TRACER_NEAR_Z - cam_start.z) / (cam_end.z - cam_start.z);
        cam_start.z = JFG_ANIM_TRACER_NEAR_Z;
        cam_start.x += (cam_end.x - cam_start.x) * clip_t;
        cam_start.y += (cam_end.y - cam_start.y) * clip_t;
    }

    dl = *dl_cursor;
    vtx_opaque = *vtx_cursor;
    vtx = vtx_opaque;

    if ((camProjectPoint(cam_end.x, cam_end.y, cam_end.z, &proj_end_x, &proj_end_y, 0U) != 0)
        && (camProjectPoint(cam_start.x, cam_start.y, cam_start.z, &proj_start_x, &proj_start_y, 0U) != 0)) {
        f32 dx = proj_start_x - proj_end_x;
        f32 dy = proj_start_y - proj_end_y;
        f32 len_sq = (dx * dx) + (dy * dy);
        u32 vtx_addr;

        if (len_sq > 0.0f) {
            f32 scale = half_width / sqrtf(len_sq);
            dx *= scale;
            dy *= scale;
        }

        jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_MTX_LOAD, jfgAnimKseg0Addr(camGetProjOrgMtx()));
        texDPTextureX(&dl, jfgAnimWordToOpaque(tex_raw), render_flags | JFG_ANIM_TRACER_TEX_FLAGS, 0);

        jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_SETPRIMCOLOR, (u32)prim_rgba);
        jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_SETENVCOLOR, (u32)env_rgba);

        vtx_addr = jfgAnimKseg0Addr(vtx);
        jfgAnimEmitGfxCmd(&dl, (((vtx_addr & 6U) | 0x20U) << 16) | JFG_ANIM_GFX_VTX_TRACER, vtx_addr);
        jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_TRI_TRACER, jfgAnimKseg0Addr(tris));

        jfgAnimEmitGfxCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
        jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_SETPRIMCOLOR, JFG_ANIM_WHITE_RGBA);
        jfgAnimEmitGfxCmd(&dl, JFG_ANIM_GFX_SETENVCOLOR, JFG_ANIM_WHITE_RGBA);
        jfgAnimEmitGfxCmd(&dl, JFG_GFX_MOVEWORD_LIGHTCOL, 0U);

        mathMtxXFMF(rot_mtx, end_pos->x, end_pos->y, end_pos->z, &cam_end.x, &cam_end.y, &cam_end.z);
        mathMtxXFMF(rot_mtx, start_pos->x, start_pos->y, start_pos->z, &cam_start.x, &cam_start.y, &cam_start.z);

        vtx[0].x = (s16)(s32)(cam_end.x + dy);
        vtx[0].y = (s16)(s32)(cam_end.y + dx);
        vtx[0].z = (s16)(s32)cam_end.z;
        vtx[0].r = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[0].g = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[0].b = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[0].a = (u8)JFG_ANIM_ALPHA_OPAQUE;

        vtx[1].x = (s16)(s32)(cam_end.x - dy);
        vtx[1].y = (s16)(s32)(cam_end.y - dx);
        vtx[1].z = (s16)(s32)cam_end.z;
        vtx[1].r = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[1].g = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[1].b = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[1].a = (u8)JFG_ANIM_ALPHA_OPAQUE;

        vtx[2].x = (s16)(s32)(cam_start.x + dy);
        vtx[2].y = (s16)(s32)(cam_start.y + dx);
        vtx[2].z = (s16)(s32)cam_start.z;
        vtx[2].r = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[2].g = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[2].b = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[2].a = (u8)JFG_ANIM_ALPHA_OPAQUE;

        vtx[3].x = (s16)(s32)(cam_start.x - dy);
        vtx[3].y = (s16)(s32)(cam_start.y - dx);
        vtx[3].z = (s16)(s32)cam_start.z;
        vtx[3].r = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[3].g = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[3].b = (u8)JFG_ANIM_ALPHA_OPAQUE;
        vtx[3].a = (u8)JFG_ANIM_ALPHA_OPAQUE;

        vtx += 4;
    }

    *dl_cursor = dl;
    vtx_opaque = vtx;
    *vtx_cursor = vtx_opaque;
    return NULL;
}

s32 objects_helper_14(BytePtr *obj_raw) {
    OpaquePtr raw = obj_raw;
    JfgAnimLineObj *obj = raw;
    JfgAnimLineState *state = obj->state;

    fxDrawLine3DCoords(
        state->start.x,
        state->start.y,
        state->start.z,
        obj->pos.x,
        obj->pos.y,
        obj->pos.z,
        JFG_ANIM_LINE_DEFAULT_COLOR
    );
    return 0;
}
