/* Beam geometry update, UV scroll, display-list rendering, and fire explosion initialization. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b10.h"

void beamControl(OpaquePtr obj_raw) {
    JfgBeamObject *obj = obj_raw;
    JfgBeamState *state;
    f32 half_w;
    f32 half_h;

    runlinkSetDestructTimer(gMod076_beamdraw_data_1, JFG_BEAM_DESTRUCT_TYPE, JFG_BEAM_DESTRUCT_TIMER);
    state = obj->state;

    half_w = state->width * state->scale_x * 0.5f;
    state->buf_index ^= 1U;
    state->draw_flags = 0U;
    half_h = state->height * state->scale_y * 0.5f;

    if ((half_w != 0.0f) && (half_h != 0.0f)) {
        Vec3f quad_pts[JFG_BEAM_MAX_VERTS];
        JfgBeamVertex *dst_verts;
        u8 cfg_flags;
        s32 vert_count;
        s32 i;

        beamScrollFlag = 1U;
        quad_pts[0].x = -half_w;
        quad_pts[0].y = half_h;
        quad_pts[0].z = 0.0f;
        quad_pts[1].x = half_w;
        quad_pts[1].y = half_h;
        quad_pts[1].z = 0.0f;
        quad_pts[2].x = half_w;
        quad_pts[2].y = -half_h;
        quad_pts[2].z = 0.0f;
        quad_pts[3].x = -half_w;
        quad_pts[3].y = -half_h;
        quad_pts[3].z = 0.0f;

        cfg_flags = state->config_flags;
        state->draw_flags |= (u16)(cfg_flags & JFG_BEAM_FLAG_INNER);

        if ((cfg_flags & JFG_BEAM_FLAG_EXTRUDE) != 0U) {
            f32 min_dist = state->min_dist;
            f32 area = state->scale_x * state->scale_y;

            if (min_dist <= area) {
                f32 t = (area - min_dist) / (state->max_dist - min_dist);
                f32 extrude_len;

                if (t > 1.0f) {
                    t = 1.0f;
                }
                extrude_len = state->beam_length * t;

                for (i = 0; i < JFG_BEAM_QUAD_VERTS; i++) {
                    f32 dx = quad_pts[i].x - state->offset.x;
                    f32 dy = quad_pts[i].y - state->offset.y;
                    f32 dz = quad_pts[i].z - state->offset.z;
                    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
                    f32 scale_factor = (dist_sq != 0.0f) ? (extrude_len / sqrtf(dist_sq)) : 0.0f;

                    quad_pts[i + JFG_BEAM_QUAD_VERTS].x = quad_pts[i].x + (dx * scale_factor);
                    quad_pts[i + JFG_BEAM_QUAD_VERTS].y = quad_pts[i].y + (dy * scale_factor);
                    quad_pts[i + JFG_BEAM_QUAD_VERTS].z = quad_pts[i].z + (dz * scale_factor);
                }

                state->draw_flags |= (u16)(state->config_flags & (JFG_BEAM_FLAG_EXTRUDE | JFG_BEAM_FLAG_SECONDARY));
            }
        }

        vert_count = ((state->draw_flags & JFG_BEAM_FLAG_EXTRUDE) != 0U)
            ? JFG_BEAM_MAX_VERTS
            : JFG_BEAM_QUAD_VERTS;
        dst_verts = state->verts[state->buf_index];

        for (i = 0; i < vert_count; i++) {
            dst_verts[i].x = (s16)(s32)quad_pts[i].x;
            dst_verts[i].y = (s16)(s32)quad_pts[i].y;
            dst_verts[i].z = (s16)(s32)quad_pts[i].z;

            if (obj->color_dirty != 0) {
                if (i >= JFG_BEAM_QUAD_VERTS) {
                    dst_verts[i].r = state->color_r;
                    dst_verts[i].g = state->color_g;
                    dst_verts[i].b = state->color_b;
                } else {
                    dst_verts[i].a = state->color_a;
                }
            }
        }
    }

    obj->color_dirty = 0;
}

void beamScroll(s32 step) {
    s16 *scroll_accum = jfgBeamScrollAccumPtr();
    s16 scroll;
    s32 pass;

    *scroll_accum = (s16)((*scroll_accum + (step * 2)) & JFG_BEAM_SCROLL_WRAP_MASK);
    scroll = *scroll_accum;

    for (pass = 0; pass < 3; pass++) {
        Wave5ModsSmallJfgBeamTri *dst_tris = (pass == 0) ? jfgBeamOuterTris() : jfgBeamSecondaryTris();
        const JfgBeamScrollCoords *src_coords = (pass == 0)
            ? jfgBeamOuterBaseCoords()
            : jfgBeamSecondaryBaseCoords();
        s32 tri_idx;

        for (tri_idx = 0; tri_idx < JFG_BEAM_SCROLL_TRI_COUNT; tri_idx++) {
            dst_tris[tri_idx].v0 = (s16)(src_coords[tri_idx].v0 + scroll);
            dst_tris[tri_idx].v1 = (s16)(src_coords[tri_idx].v1 + scroll);
            dst_tris[tri_idx].v2 = (s16)(src_coords[tri_idx].v2 + scroll);
        }
    }
}

void beamDraw(BytePtr *dl_cursor, s32 mtx_ptr, OpaquePtr obj_raw) {
    JfgBeamObject *obj = obj_raw;
    JfgBeamState *state;
    u16 draw_flags;

    runlinkSetDestructTimer(gMod076_beamdraw_data_1, JFG_BEAM_DESTRUCT_TYPE, JFG_BEAM_DESTRUCT_TIMER);
    state = obj->state;
    if (state->config_flags == 0U) {
        return;
    }

    camPushModelMtx(dl_cursor, jfgBeamMtxWordPtr(mtx_ptr), jfgBeamAddrWord(obj_raw), 1.0f, 0.0f);
    jfgBeamEmitGfxCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_SETENVCOLOR, JFG_BEAM_COLOR_WHITE);

    draw_flags = state->draw_flags;
    if ((draw_flags & JFG_BEAM_FLAG_INNER) != 0U) {
        u32 vtx_seg = jfgBeamToSeg0(state->verts[state->buf_index]);
        u32 vtx_flags = ((vtx_seg & 6U) | 0x20U) & 0xFFU;

        texDPTextureX(dl_cursor, NULL, JFG_BEAM_TEX_MODE, 0);
        jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_SETPRIMCOLOR, JFG_BEAM_COLOR_INNER_PRIM);
        jfgBeamEmitGfxCmd(dl_cursor, (vtx_flags << 16) | JFG_BEAM_GFX_VTX_INNER_CMD, vtx_seg);
        jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_TRI_INNER_CMD, jfgBeamRawAddrU32(jfgBeamInnerTris()));
        jfgBeamEmitGfxCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
        draw_flags = state->draw_flags;
    }

    if ((draw_flags & (JFG_BEAM_FLAG_EXTRUDE | JFG_BEAM_FLAG_SECONDARY)) != 0U) {
        u32 vtx_seg = jfgBeamToSeg0(state->verts[state->buf_index]);
        u32 vtx_flags = ((vtx_seg & 6U) | 0x40U) & 0xFFU;

        texDPTextureX(dl_cursor, *obj->tex_slot, JFG_BEAM_TEX_MODE, 0);
        jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_SETPRIMCOLOR, JFG_BEAM_COLOR_WHITE);
        jfgBeamEmitGfxCmd(dl_cursor, (vtx_flags << 16) | JFG_BEAM_GFX_VTX_OUTER_CMD, vtx_seg);

        if ((state->draw_flags & JFG_BEAM_FLAG_SECONDARY) != 0U) {
            jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_TRI_OUTER_CMD, jfgBeamRawAddrU32(jfgBeamSecondaryTris()));
        }
        if ((state->draw_flags & JFG_BEAM_FLAG_EXTRUDE) != 0U) {
            jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_TRI_OUTER_CMD, jfgBeamRawAddrU32(jfgBeamOuterTris()));
        }
        jfgBeamEmitGfxCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    }

    jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_SETPRIMCOLOR, JFG_BEAM_COLOR_WHITE);
    camPopModelMtx(dl_cursor);
}

void fireExplosionInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgFireExplosionObject *obj = obj_raw;
    const JfgFireExplosionSetup *setup = setup_raw;
    Wave5ModsSmallJfgFireExplosionState *state = obj->state;

    state->mode = JFG_FIRE_EXP_MODE_INIT;
    state->substate = 0;
    state->intensity = setup->intensity;
    state->timer = 0;
    state->flags_03 = setup->flags_12;
    state->spread = setup->spread;
    state->min_delay = setup->min_delay;
    state->max_delay = setup->max_delay;
    state->child_type = setup->child_type;
    state->trigger_param = setup->trigger_param;
}
