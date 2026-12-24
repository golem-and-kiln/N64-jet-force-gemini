/* Jet Force Gemini objects module (props): track texture animation, sky dome/gradient rendering, and texture scrolling. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b09.h"

void objects_helper_29(s32 tick_delta) {
    Wave4bObjectsJfgTrackData *trk = jfgTrackHeader();
    s32 block_idx;

    for (block_idx = 0; block_idx < trk->block_count; block_idx++) {
        Wave4bObjectsJfgTrackBlock *block = &trk->blocks[block_idx];
        s32 group_idx;

        for (group_idx = 0; group_idx < block->group_count; group_idx++) {
            JfgTrackPolyGroup *group = &block->groups[group_idx];

            if ((group->flags & JFG_TRACK_TEX_ANIM_FLAG) != 0) {
                u8 tex_id = group->tex_id;

                if (tex_id != JFG_TRACK_TEX_NONE) {
                    JfgTrackTexHeader *tex = trk->textures[tex_id].tex;

                    if ((tex->frame_count != JFG_TRACK_TEX_STOP_FRAMES) && (tex->frame_step != 0U)) {
                        s32 frame = (s32)group->tex_frame;

                        texAnimateTexture(tex, &group->flags, &frame, tick_delta);
                        group->tex_frame = (u16)frame;
                    }
                }
            }
        }
    }
}

void initSky(s16 model_id) {
    if (model_id == -1) {
        gEngineStateVar_115 = NULL;
        gEngineStateVar_119 = model_id;
    } else {
        JfgSkySetupDesc desc;
        JfgSkyObj *sky;

        memset(&desc, 0, sizeof(desc));
        desc.type_id = model_id;
        desc.entry_size = JFG_SKY_SETUP_DESC_SIZE;
        desc.pos_x = 0;
        desc.pos_y = 0;
        desc.pos_z = 0;

        gEngineStateVar_115 = objSetupObject(&desc.type_id, 2);
        gEngineStateVar_119 = model_id;

        sky = gEngineStateVar_115;
        if (sky != NULL) {
            sky->romdef = NULL;
            sky->model_id = -1;
        }
    }
}

void trackSkySet(s32 enabled) {
    gEngineStateVar_118 = enabled;
}

void objects_helper_30(void) {
    JfgCompactVtx *vtx = jfgVtxCursorPtr();
    Wave4bObjectsJfgTrackTri *tri = jfgTriCursorPtr();
    OpaquePtr cam_raw = camGetPtr();
    const JfgTrackCam *cam = cam_raw;
    const JfgLevelState *lvl = jfgLevelState();
    JfgTrackTexHeader *sky_tex = lvl->sky_tex;
    const JfgSkyDataBlock *sky_data = jfgSkyData();
    f32 sin_yaw;
    f32 cos_yaw;
    f32 dx;
    f32 dz;
    f32 tile_w;
    f32 tile_h;
    f32 uv_scale;
    f32 du;
    f32 dv;
    s32 mask_u;
    s32 mask_v;
    s32 base_u;
    s32 base_v;
    f32 x_offs[JFG_SKY_TOTAL_VTX_COUNT];
    f32 z_offs[JFG_SKY_TOTAL_VTX_COUNT];
    s16 u_coords[JFG_SKY_TOTAL_VTX_COUNT];
    s16 v_coords[JFG_SKY_TOTAL_VTX_COUNT];
    u32 vtx_phys;
    s16 sky_y;
    s32 i;

    gEngineStateVar_119 = -1;

    mask_v = ((s32)sky_tex->height << 5) - 1;
    mask_u = ((s32)sky_tex->width << 5) - 1;

    sin_yaw = Sinf((u32)(-(s32)cam->rot_x));
    cos_yaw = Cosf(-(s32)cam->rot_x);

    dx = cos_yaw * JFG_SKY_QUAD_RADIUS;
    dz = sin_yaw * JFG_SKY_QUAD_RADIUS;

    x_offs[0] = -dx - dz;
    x_offs[1] = dx - dz;
    x_offs[2] = dx + dz;
    x_offs[3] = -dx + dz;
    x_offs[4] = 0.0f;
    x_offs[5] = -dx - (2.0f * dz);
    x_offs[6] = dx - (2.0f * dz);
    x_offs[7] = dx + (2.0f * dz);
    x_offs[8] = -dx + (2.0f * dz);

    z_offs[0] = -dx + dz;
    z_offs[1] = -dx - dz;
    z_offs[2] = dx - dz;
    z_offs[3] = dx + dz;
    z_offs[4] = 0.0f;
    z_offs[5] = dz - (2.0f * dx);
    z_offs[6] = -(2.0f * dx) - dz;
    z_offs[7] = (2.0f * dx) - dz;
    z_offs[8] = (2.0f * dx) + dz;

    uv_scale = JFG_SKY_QUAD_RADIUS * JFG_SKY_UV_WORLD_SCALE;
    tile_w = (f32)((s32)sky_tex->width * 16 * (s32)lvl->sky_scale_u);
    tile_h = (f32)((s32)sky_tex->height * 16 * (s32)lvl->sky_scale_v);

    base_u = ((s32)(cam->pos.x * (uv_scale / tile_w)) + ((s32)lvl->sky_offset_u >> 4)) & mask_u;
    base_v = ((s32)(cam->pos.z * (uv_scale / tile_h)) + ((s32)lvl->sky_offset_v >> 4)) & mask_v;

    du = tile_w * cos_yaw;
    dv = tile_h * sin_yaw;

    u_coords[0] = (s16)((s32)(-du - dv) + base_u);
    u_coords[1] = (s16)((s32)(du - dv) + base_u);
    u_coords[2] = (s16)((s32)(du + dv) + base_u);
    u_coords[3] = (s16)((s32)(dv - du) + base_u);
    u_coords[4] = (s16)base_u;
    u_coords[5] = (s16)((s32)(-du - (2.0f * dv)) + base_u);
    u_coords[6] = (s16)((s32)(du - (2.0f * dv)) + base_u);
    u_coords[7] = (s16)((s32)(du + (2.0f * dv)) + base_u);
    u_coords[8] = (s16)((s32)((2.0f * dv) - du) + base_u);

    v_coords[0] = (s16)((s32)(dv - du) + base_v);
    v_coords[1] = (s16)((s32)(-du - dv) + base_v);
    v_coords[2] = (s16)((s32)(du - dv) + base_v);
    v_coords[3] = (s16)((s32)(du + dv) + base_v);
    v_coords[4] = (s16)base_v;
    v_coords[5] = (s16)((s32)(dv - (2.0f * du)) + base_v);
    v_coords[6] = (s16)((s32)(-(2.0f * du) - dv) + base_v);
    v_coords[7] = (s16)((s32)((2.0f * du) - dv) + base_v);
    v_coords[8] = (s16)((s32)((2.0f * du) + dv) + base_v);

    jfgCamOffsetZero();
    texDPTextureX(jfgGdlCursor(), sky_tex, 0x10, skyframe << 8);

    jfgEmitGfxCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_COLOR_WHITE);
    jfgEmitGfxCmd(JFG_GFX_CMD_SETENVCOLOR, JFG_GFX_COLOR_WHITE);

    vtx_phys = jfgKseg0WordToPhys(gEngineStateVar_111);
    jfgEmitGfxCmd(
        JFG_GFX_CMD_VTX_BASE | (((vtx_phys & 6U) | JFG_SKY_PERSP_VTX_FLAG) << 16) | JFG_SKY_PERSP_VTX_BYTES_M2,
        vtx_phys
    );
    jfgEmitGfxCmd(JFG_SKY_PERSP_TRI_CMD, jfgKseg0WordToPhys(gEngineStateVar_112));
    jfgEmitGfxCmd(JFG_GFX_CMD_RDP_PIPESYNC, 0U);

    sky_y = (s16)(s32)(cam->pos.y + JFG_SKY_HEIGHT_OFFSET);
    for (i = 0; i < JFG_SKY_TOTAL_VTX_COUNT; i++) {
        vtx[i].x = (s16)(s32)(x_offs[i] + cam->pos.x);
        vtx[i].y = sky_y;
        vtx[i].z = (s16)(s32)(z_offs[i] + cam->pos.z);
        vtx[i].r = 0xFFU;
        vtx[i].g = 0xFFU;
        vtx[i].b = 0xFFU;
        vtx[i].a = (i < JFG_SKY_INNER_VTX_COUNT) ? 0xFFU : 0U;
    }
    vtx += JFG_SKY_TOTAL_VTX_COUNT;

    for (i = 0; i < JFG_SKY_TRI_PAIR_COUNT; i++) {
        const u8 *idx = sky_data->tri_vtx_indices[i];

        tri[0].flags = JFG_SKY_TRI_FLAGS;
        tri[0].v0 = idx[0];
        tri[0].v1 = idx[1];
        tri[0].v2 = idx[2];
        tri[0].s0 = u_coords[idx[0]];
        tri[0].t0 = v_coords[idx[0]];
        tri[0].s1 = u_coords[idx[1]];
        tri[0].t1 = v_coords[idx[1]];
        tri[0].s2 = u_coords[idx[2]];
        tri[0].t2 = v_coords[idx[2]];

        tri[1].flags = JFG_SKY_TRI_FLAGS;
        tri[1].v0 = idx[3];
        tri[1].v1 = idx[4];
        tri[1].v2 = idx[5];
        tri[1].s0 = u_coords[idx[3]];
        tri[1].t0 = v_coords[idx[3]];
        tri[1].s1 = u_coords[idx[4]];
        tri[1].t1 = v_coords[idx[4]];
        tri[1].s2 = u_coords[idx[5]];
        tri[1].t2 = v_coords[idx[5]];

        tri += 2;
    }

    jfgSetVtxCursorPtr(vtx);
    jfgSetTriCursorPtr(tri);
}

void objects_helper_31(void) {
    JfgCompactVtx *vtx = jfgVtxCursorPtr();
    const JfgLevelState *lvl = jfgLevelState();
    const JfgSkyDataBlock *sky_data = jfgSkyData();
    u32 vtx_phys;
    u32 screen_w = 0;
    u32 screen_h = 0;
    u32 win_x0 = 0;
    u32 win_y0 = 0;
    u32 win_x1 = 0;
    u32 win_y1 = 0;
    u32 half_w;
    u32 half_h;
    u8 top_r;
    u8 top_g;
    u8 top_b;
    u8 bot_r;
    u8 bot_g;
    u8 bot_b;

    gEngineStateVar_119 = -1;

    camStandardOrtho(jfgGdlCursor(), jfgMtxCursor());
    texDPInit(jfgGdlCursor());
    texDPTextureX(jfgGdlCursor(), NULL, 8, 0);

    vtx_phys = jfgKseg0WordToPhys(gEngineStateVar_111);
    jfgEmitGfxCmd(
        JFG_GFX_CMD_VTX_BASE | (((vtx_phys & 6U) | JFG_SKY_ORTHO_VTX_FLAG) << 16) | JFG_SKY_ORTHO_VTX_BYTES,
        vtx_phys
    );
    jfgEmitGfxCmd(JFG_SKY_ORTHO_TRI_CMD, jfgKseg0PtrToPhys(&sky_data->ortho_quad_tris[0]));

    camSetView(jfgGdlCursor(), jfgMtxCursor());

    top_r = lvl->sky_top_r;
    top_g = lvl->sky_top_g;
    top_b = lvl->sky_top_b;
    bot_r = lvl->sky_bot_r;
    bot_g = lvl->sky_bot_g;
    bot_b = lvl->sky_bot_b;

    viGetCurrentSize((s32 *)&screen_w, (s32 *)&screen_h);
    camGetWindowLimits(camGetMode(), camGetNo(), &win_x0, &win_y0, &win_x1, &win_y1);

    half_w = screen_w >> 1;
    half_h = screen_h >> 1;

    vtx[0].x = (s16)(win_x0 - half_w);
    vtx[0].y = (s16)(half_h - win_y1);
    vtx[0].z = JFG_SKY_ORTHO_Z;
    vtx[0].r = top_r;
    vtx[0].g = top_g;
    vtx[0].b = top_b;
    vtx[0].a = 0xFFU;

    vtx[1].x = (s16)(win_x1 - half_w);
    vtx[1].y = (s16)(half_h - win_y1);
    vtx[1].z = JFG_SKY_ORTHO_Z;
    vtx[1].r = top_r;
    vtx[1].g = top_g;
    vtx[1].b = top_b;
    vtx[1].a = 0xFFU;

    vtx[2].x = (s16)(win_x0 - half_w);
    vtx[2].y = (s16)(half_h - win_y0);
    vtx[2].z = JFG_SKY_ORTHO_Z;
    vtx[2].r = bot_r;
    vtx[2].g = bot_g;
    vtx[2].b = bot_b;
    vtx[2].a = 0xFFU;

    vtx[3].x = (s16)(win_x1 - half_w);
    vtx[3].y = (s16)(half_h - win_y0);
    vtx[3].z = JFG_SKY_ORTHO_Z;
    vtx[3].r = bot_r;
    vtx[3].g = bot_g;
    vtx[3].b = bot_b;
    vtx[3].a = 0xFFU;

    jfgSetVtxCursorPtr(vtx + 4);
}

void objects_helper_32(s32 tick_delta) {
    JfgSkyObj *sky = gEngineStateVar_115;

    if (sky != NULL) {
        OpaquePtr cam_raw = camGetPtr();
        const JfgTrackCam *cam = cam_raw;
        const JfgLevelState *lvl = jfgLevelState();

        if (lvl->sky_mode == 0) {
            sky->pos.x = cam->pos.x + cam->sky_offset.x;
            sky->pos.y = cam->pos.y + cam->sky_offset.y;
            sky->pos.z = cam->pos.z + cam->sky_offset.z;
            sky->rot_x = (s16)(sky->rot_x + ((s32)lvl->sky_rot_speed * tick_delta));
            if (sky->mesh->tex_scroll_mode != JFG_TRACK_TEX_NONE) {
                objScrollTexture(sky, tick_delta);
            }
        } else {
            sky->pos.x = cam->sky_offset.x;
            sky->pos.y = cam->sky_offset.y;
            sky->pos.z = cam->sky_offset.z;
        }

        jfgCamOffsetZero();
        if (gEngineStateVar_118 != 0) {
            objPrintObject(jfgGdlCursor(), jfgMtxCursor(), jfgVtxCursor(), sky);
        }
    }
}

OpaquePtr trackGetSky(void) {
    return gEngineStateVar_115;
}

void objects_helper_33(s32 num_cams, s32 tick_delta) {
    OpaquePtr cam_raw = camGetPtr();
    JfgTrackCam *cam = cam_raw;
    const Wave4bObjectsJfgViewNormalFixed *view_norm;
    const Wave4bObjectsJfgTrackData *trk;
    s16 block_idx;

    gEngineStateVar_113 = cam;
    player_helper_7();

    view_norm = jfgViewNormalFixed();
    setObjectViewNormal(
        (f32)view_norm->x / 65536.0f,
        (f32)view_norm->y / 65536.0f,
        (f32)view_norm->z / 65536.0f
    );

    block_idx = cam->block_idx;
    trk = jfgTrackHeader();
    if ((block_idx >= 0) && (block_idx < trk->block_count)) {
        gEngineStateVar_117 = (s32)trk->blocks[block_idx].env_id;
    } else {
        gEngineStateVar_117 = -1;
    }

    gEngineStateVar_124 = cam->pos.x;
    gEngineStateVar_125 = cam->pos.y;
    gEngineStateVar_126 = cam->pos.z;
    objects_helper_36(num_cams, tick_delta);
}

void trackAddTextureScroll(s32 tex_id, s32 scroll_u, s32 scroll_v) {
    if (numtexturescrolls < JFG_MAX_TEX_SCROLLS) {
        jfgTexScrollQueue()[numtexturescrolls] =
            (tex_id << 24) | ((scroll_u & 0xFFF) << 12) | (scroll_v & 0xFFF);
        numtexturescrolls++;
    }
}

void trackUpdateTextureScroll(void) {
    Wave4bObjectsJfgTrackData *trk = jfgTrackHeader();
    const s32 *scrolls = jfgTexScrollQueue();
    s32 scroll_idx;

    if ((trk != NULL) && (numtexturescrolls != 0)) {
        for (scroll_idx = 0; scroll_idx < numtexturescrolls; scroll_idx++) {
            s32 packed = scrolls[scroll_idx];
            u32 tex_id = ((u32)packed >> 24) & 0xFFU;
            s32 du = (s32)(s16)(((u32)packed >> 8) & 0xFFF0U) >> 4;
            s32 dv = (s32)(s16)(((u32)packed << 4) & 0xFFF0U) >> 4;
            const JfgTrackTexHeader *tex = trk->textures[tex_id].tex;
            s32 mask_u;
            s32 mask_v;
            s32 block_idx;

            if ((tex->width < JFG_TEX_SCROLL_HIRES_LIMIT) && (tex->height < JFG_TEX_SCROLL_HIRES_LIMIT)) {
                mask_u = ((s32)tex->width << 8) - 1;
                mask_v = ((s32)tex->height << 8) - 1;
            } else {
                mask_u = ((s32)tex->width << 6) - 1;
                mask_v = ((s32)tex->height << 6) - 1;
            }

            for (block_idx = 0; block_idx < (s32)(u16)trk->block_count; block_idx++) {
                Wave4bObjectsJfgTrackBlock *block = &trk->blocks[block_idx];
                s32 group_idx;

                for (group_idx = 0; group_idx < (s32)(u16)block->group_count; group_idx++) {
                    const JfgTrackPolyGroup *group = &block->groups[group_idx];

                    if ((u32)group->tex_id == tex_id) {
                        s32 tri_start = group->tri_start;
                        s32 tri_end = block->groups[group_idx + 1].tri_start;
                        s32 tri_idx;

                        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                            Wave4bObjectsJfgTrackTri *tri = &block->tris[tri_idx];
                            s16 orig_s0 = tri->s0;
                            s16 orig_t0 = tri->t0;
                            s16 new_s0 = (s16)((orig_s0 + du) & mask_u);
                            s16 new_t0 = (s16)((orig_t0 + dv) & mask_v);

                            tri->s0 = new_s0;
                            tri->t0 = new_t0;
                            tri->s1 = (s16)(new_s0 + (tri->s1 - orig_s0));
                            tri->t1 = (s16)(new_t0 + (tri->t1 - orig_t0));
                            tri->s2 = (s16)(new_s0 + (tri->s2 - orig_s0));
                            tri->t2 = (s16)(new_t0 + (tri->t2 - orig_t0));
                        }
                    }
                }
            }
        }
    }

    numtexturescrolls = 0;
}
