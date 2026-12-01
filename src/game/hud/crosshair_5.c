/* Cone/plume geometry & display-list rendering plus font window state setters. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b09.h"

void hud_helper_40(
    OpaquePtr cone_raw,
    s16 origin_x,
    s16 origin_y,
    s16 origin_z,
    s16 rot_x,
    s16 rot_y,
    f32 radius,
    f32 length
) {
    JfgConeEffect *cone = cone_raw;
    Vec3f pts[20];
    s32 seg_count = (s32)cone->num_segments;
    s32 angle_step = JFG_CONE_FULL_CIRCLE_ANGLE / seg_count;
    s32 angle = 0;
    s32 i;

    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = -length;

    for (i = 0; i < seg_count; i++) {
        pts[i + 1].x = Sinf((u32)angle) * radius;
        pts[i + 1].y = Cosf(angle) * radius;
        pts[i + 1].z = 0.0f;
        angle += angle_step;
    }

    for (i = 0; i < 2; i++) {
        hud_helper_42(
            cone->num_vertices,
            origin_x,
            origin_y,
            origin_z,
            rot_x,
            rot_y,
            &pts[0].x,
            cone->vtx_bufs[i]
        );
    }

    for (i = 0; i < seg_count; i++) {
        cone->tri_cmds[i].v[0] = 0U;
        cone->tri_cmds[i].v[1] = (u8)(i + 1);
        cone->tri_cmds[i].v[2] = (u8)(i + 2);
        cone->tri_cmds[i].v[3] = 0U;
    }
    if (seg_count > 0) {
        cone->tri_cmds[seg_count - 1].v[2] = 1U;
    }
}

void hud_helper_41(
    OpaquePtr cone_raw,
    s16 origin_x,
    s16 origin_y,
    s16 origin_z,
    s16 rot_x,
    s16 rot_y,
    f32 radius,
    f32 length
) {
    JfgConeEffect *cone = cone_raw;
    Vec3f pts[JFG_CONE_FLARE_TOTAL_VERTS];
    f32 outer_radius = radius * 4.0f;
    f32 outer_z = -(length * gEngineDataVar_980);
    JfgConeTri *tris = cone->tri_cmds;
    s32 tri_idx = 0;
    s32 i;

    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = -length;

    for (i = 0; i < JFG_CONE_FLARE_RING_VERTS; i++) {
        s32 angle = i << 13;
        f32 sin_a = Sinf((u32)angle);
        f32 cos_a = Cosf(angle);

        pts[1 + i].x = radius * sin_a;
        pts[1 + i].y = radius * cos_a;
        pts[1 + i].z = 0.0f;

        pts[9 + i].x = outer_radius * sin_a;
        pts[9 + i].y = outer_radius * cos_a;
        pts[9 + i].z = outer_z;
    }

    for (i = 0; i < 2; i++) {
        hud_helper_42(
            JFG_CONE_FLARE_TOTAL_VERTS,
            origin_x,
            origin_y,
            origin_z,
            rot_x,
            rot_y,
            &pts[0].x,
            cone->vtx_bufs[i]
        );
    }

    for (i = 1; i <= JFG_CONE_FLARE_RING_VERTS; i++) {
        u8 next_inner = (u8)((i & 7) + 1);
        u8 next_outer = (u8)((i & 7) + 9);

        tris[tri_idx].v[0] = 0U;
        tris[tri_idx].v[1] = (u8)i;
        tris[tri_idx].v[2] = (u8)(i + 8);
        tris[tri_idx].v[3] = next_outer;
        tri_idx++;

        tris[tri_idx].v[0] = 0U;
        tris[tri_idx].v[1] = (u8)i;
        tris[tri_idx].v[2] = next_outer;
        tris[tri_idx].v[3] = next_inner;
        tri_idx++;
    }

    for (i = 1; i <= JFG_CONE_FLARE_RING_VERTS; i++) {
        u8 next_inner = (u8)((i & 7) + 1);
        u8 next_outer = (u8)((i & 7) + 9);

        tris[tri_idx].v[0] = 0U;
        tris[tri_idx].v[1] = (u8)i;
        tris[tri_idx].v[2] = next_outer;
        tris[tri_idx].v[3] = (u8)(i + 8);
        tri_idx++;

        tris[tri_idx].v[0] = 0U;
        tris[tri_idx].v[1] = (u8)i;
        tris[tri_idx].v[2] = next_inner;
        tris[tri_idx].v[3] = next_outer;
        tri_idx++;
    }

    for (i = 1; i <= JFG_CONE_FLARE_RING_VERTS; i++) {
        u8 next_inner = (u8)((i & 7) + 1);

        tris[tri_idx].v[0] = 0U;
        tris[tri_idx].v[1] = (u8)i;
        tris[tri_idx].v[2] = next_inner;
        tris[tri_idx].v[3] = 0U;
        tri_idx++;
    }
}

void fxMakeConeTextureCoords(OpaquePtr cone_raw, s16 spin_angle) {
    JfgConeEffect *cone = cone_raw;
    s16 s_coords[20];
    s16 t_coords[20];
    OpaquePtr tex_raw;
    const JfgConeTexHeader *tex;
    JfgConeTri *tris;
    s32 center_s;
    s32 center_t;
    s32 seg_count;
    s32 angle_step;
    s16 cur_angle;
    s32 i;

    if ((cone == NULL) || (cone->tex0 == NULL)) {
        return;
    }

    tex_raw = cone->tex0;
    tex = tex_raw;
    tris = cone->tri_cmds;
    center_s = (s32)tex->width << 4;
    center_t = (s32)tex->height << 4;

    if (cone->num_segments == 0U) {
        f32 inner_r = gEngineDataVar_981;
        f32 outer_rx = (f32)(center_s - 1);
        f32 outer_ry = (f32)(center_t - 1);
        s32 angle = spin_angle;

        for (i = 0; i < JFG_CONE_FLARE_RING_VERTS; i++) {
            f32 sin_a = Sinf((u32)angle);
            f32 cos_a = Cosf(angle);

            s_coords[1 + i] = (s16)((s32)(inner_r * sin_a) + center_s);
            t_coords[1 + i] = (s16)((s32)(inner_r * cos_a) + center_t);
            s_coords[9 + i] = (s16)((s32)(outer_rx * sin_a) + center_s);
            t_coords[9 + i] = (s16)((s32)(outer_ry * cos_a) + center_t);
            angle += JFG_CONE_ANGLE_STEP_8;
        }

        for (i = 0; i < 32; i++) {
            u8 v0 = tris[i].v[1];
            u8 v1 = tris[i].v[2];
            u8 v2 = tris[i].v[3];

            tris[i].uv[0].s = s_coords[v0];
            tris[i].uv[0].t = t_coords[v0];
            tris[i].uv[1].s = s_coords[v1];
            tris[i].uv[1].t = t_coords[v1];
            tris[i].uv[2].s = s_coords[v2];
            tris[i].uv[2].t = t_coords[v2];
        }

        tris += 32;
        seg_count = JFG_CONE_FLARE_RING_VERTS;
        angle_step = JFG_CONE_ANGLE_STEP_8;
    } else {
        seg_count = (s32)cone->num_segments;
        angle_step = JFG_CONE_FULL_CIRCLE_ANGLE / seg_count;
    }

    cur_angle = spin_angle;
    for (i = 0; i <= seg_count; i++) {
        s_coords[i] = (s16)((s32)(Sinf((u32)(s32)cur_angle) * (f32)(center_s - 1)) + center_s);
        t_coords[i] = (s16)((s32)(Cosf((s32)cur_angle) * (f32)(center_t - 1)) + center_t);
        cur_angle = (s16)(cur_angle + angle_step);
    }

    for (i = 0; i < seg_count; i++) {
        tris[i].uv[0].s = s_coords[i];
        tris[i].uv[0].t = t_coords[i];
        tris[i].uv[1].s = s_coords[i + 1];
        tris[i].uv[1].t = t_coords[i + 1];
        tris[i].uv[2].s = (s16)center_s;
        tris[i].uv[2].t = (s16)center_t;
    }
}

void fxMakeConeLength(OpaquePtr cone_raw, s16 length_val, s32 intensity) {
    JfgConeEffect *cone = cone_raw;
    Vec3f pts[JFG_CONE_FLARE_RING_VERTS];
    JfgConeVertex *vtx;
    f32 scale_t;
    f32 outer_radius;
    f32 outer_z;
    s32 i;

    if (cone == NULL) {
        return;
    }

    cone->active_buf = (u8)(cone->active_buf ^ 1U);
    vtx = cone->vtx_bufs[cone->active_buf];

    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = (f32)(-length_val);
    mathOneFloatPY(&cone->rot_x, &pts[0]);

    vtx[0].x = (s16)((s32)pts[0].x + cone->origin_x);
    vtx[0].y = (s16)((s32)pts[0].y + cone->origin_y);
    vtx[0].z = (s16)((s32)pts[0].z + cone->origin_z);

    if (cone->num_segments == 0U) {
        if (intensity < JFG_CONE_INTENSITY_MIN) {
            scale_t = 0.0f;
        } else if (intensity >= JFG_CONE_INTENSITY_MAX) {
            scale_t = 1.0f;
        } else {
            scale_t = (f32)(intensity - (JFG_CONE_INTENSITY_MIN - 1)) * JFG_CONE_INTENSITY_SCALE;
        }

        outer_radius = cone->radius * (1.0f + (2.0f * scale_t));
        outer_z = -((f32)cone->length * (0.25f * scale_t));

        for (i = 0; i < JFG_CONE_FLARE_RING_VERTS; i++) {
            s32 angle = i << 13;

            pts[i].x = Sinf((u32)angle) * outer_radius;
            pts[i].y = Cosf(angle) * outer_radius;
            pts[i].z = outer_z;
        }

        hud_helper_42(
            JFG_CONE_FLARE_RING_VERTS,
            cone->origin_x,
            cone->origin_y,
            cone->origin_z,
            cone->rot_x,
            cone->rot_y,
            &pts[0].x,
            &vtx[9]
        );
    }
}

void fxDrawCone(BytePtr *dl_cursor, OpaquePtr cone_raw, s32 tex_mode, s32 alpha) {
    JfgConeEffect *cone = cone_raw;
    u32 has_tex0;
    u32 vtx_phys;
    u32 tris_phys;

    if (cone == NULL) {
        return;
    }

    hudGfxEmitCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    hudGfxEmitCmd(dl_cursor, JFG_HUD_GFX_SETPRIMCOLOR, 0xFFFFFF00U | ((u32)alpha & 0xFFU));
    hudGfxEmitCmd(dl_cursor, JFG_HUD_GFX_SETENVCOLOR, 0xFFFFFF00U);

    has_tex0 = (cone->tex0 != NULL) ? 1U : 0U;

    if (cone->num_segments == 0U) {
        u32 tri_cmd16;
        u32 tri_cmd8;

        vtx_phys = hudGfxPhysAddr(cone->vtx_bufs[cone->active_buf]);
        hudGfxEmitCmd(
            dl_cursor,
            JFG_HUD_GFX_VTX | ((((vtx_phys & 6U) | 0x88U) & 0xFFU) << 16) | 0xB2U,
            vtx_phys
        );

        texDPTextureX(dl_cursor, cone->tex1, tex_mode, 0);

        tris_phys = hudGfxPhysAddr(cone->tri_cmds);
        tri_cmd16 = JFG_HUD_GFX_TRI | (((has_tex0 | 0xF0U) & 0xFFU) << 16) | 0x100U;
        hudGfxEmitCmd(dl_cursor, tri_cmd16, tris_phys);

        texDPTextureX(dl_cursor, cone->tex0, tex_mode, 0);

        tri_cmd8 = JFG_HUD_GFX_TRI | (((has_tex0 | 0x70U) & 0xFFU) << 16) | 0x80U;
        hudGfxEmitCmd(dl_cursor, tri_cmd8, tris_phys + 0x200U);

        texDPTextureX(dl_cursor, cone->tex1, tex_mode, 0);
        hudGfxEmitCmd(dl_cursor, tri_cmd16, tris_phys + 0x100U);
    } else {
        u32 nverts = (u32)cone->num_vertices;
        u32 ntris = (u32)cone->num_segments;
        u32 vtx_cmd;
        u32 tri_cmd;

        texDPTextureX(dl_cursor, cone->tex0, tex_mode, 0);

        vtx_phys = hudGfxPhysAddr(cone->vtx_bufs[cone->active_buf]);
        vtx_cmd = JFG_HUD_GFX_VTX
            | ((((vtx_phys & 6U) | (nverts << 3)) & 0xFFU) << 16)
            | (((nverts * 10U) + 8U) & 0xFFFFU);
        hudGfxEmitCmd(dl_cursor, vtx_cmd, vtx_phys);

        tri_cmd = JFG_HUD_GFX_TRI
            | (((((ntris - 1U) << 4) | has_tex0) & 0xFFU) << 16)
            | ((ntris << 4) & 0xFFFFU);
        hudGfxEmitCmd(dl_cursor, tri_cmd, hudGfxPhysAddr(cone->tri_cmds));
    }

    hudGfxEmitCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    hudGfxEmitCmd(dl_cursor, JFG_HUD_GFX_SETPRIMCOLOR, 0xFFFFFFFFU);
}

void hud_helper_42(
    u8 count,
    s16 origin_x,
    s16 origin_y,
    s16 origin_z,
    s16 rot_x,
    s16 rot_y,
    f32 *src_pts,
    OpaquePtr dst_vtx_raw
) {
    JfgConeVertex *dst = dst_vtx_raw;
    f32 sin_y = Sinf((u32)(s32)rot_y);
    f32 cos_y = Cosf((s32)rot_y);
    f32 sin_x = Sinf((u32)(s32)rot_x);
    f32 cos_x = Cosf((s32)rot_x);
    u8 i;

    for (i = 0U; i < count; i++) {
        f32 px = src_pts[0];
        f32 py = src_pts[1];
        f32 pz = src_pts[2];
        f32 rot_yz = (pz * cos_y) + (py * sin_y);

        src_pts += 3;

        dst->x = (s16)((s32)((px * cos_x) + (rot_yz * sin_x)) + origin_x);
        dst->y = (s16)((s32)((py * cos_y) - (pz * sin_y)) + origin_y);
        dst->z = (s16)((s32)((rot_yz * cos_x) - (px * sin_x)) + origin_z);
        dst->r = 0xFFU;
        dst->g = 0xFFU;
        dst->b = 0xFFU;
        dst->a = 0xFFU;
        dst++;
    }
}

void disableClearScreen(void) {
    gEngineDataVar_415 = 1;
}

void fontSetWindow0(s16 width, s16 height) {
    OpaquePtr win_raw = &Window;
    JfgFontWindow *win0 = win_raw;

    win0->x2 = (s16)(width - 1);
    win0->y2 = (s16)(height - 1);
    win0->width = width;
    win0->height = height;
}

void fontSetButtonMode(s8 mode) {
    buttonMode = (u8)mode;
}

void fontSetWindowNoise(s32 r, s32 g, s32 b) {
    gEngineDataVar_471 = r & 0xFF;
    gEngineDataVar_472 = g & 0xFF;
    gEngineDataVar_473 = b & 0xFF;
}

void fontUseFont(s8 font_id) {
    fontInUse = (u8)font_id;
    gEngineStateVar_550 = font_id;
}

void fontColour(s8 r, s8 g, s8 b, s8 a, s32 flags) {
    OpaquePtr win_raw = &Window;
    JfgFontWindow *win0 = win_raw;

    win0->fg_r = r;
    win0->fg_g = g;
    win0->fg_b = b;
    win0->fg_a = a;
    win0->flags_1C = (s8)flags;
}

void fontBackground(s8 r, s8 g, s8 b, s8 a) {
    OpaquePtr win_raw = &Window;
    JfgFontWindow *win0 = win_raw;

    win0->shadow_r = r;
    win0->shadow_g = g;
    win0->shadow_b = b;
    win0->shadow_a = a;
}

s32 fontPrintXY(s16 x, s32 y, s32 text, s32 flags) {
    fontPrintWindowXY(0, x, (s16)y, text, flags);
    return 0;
}
