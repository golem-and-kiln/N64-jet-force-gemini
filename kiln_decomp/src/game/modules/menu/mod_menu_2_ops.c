/* World map planet ring UV scrolling, screen-space line/rect clipping, and planet rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b02.h"

static void scroll_map_ring_tris(
    JfgMapTri *tris,
    s32 du,
    s32 dv,
    s32 mask_u,
    s32 mask_v
) {
    s32 idx;

    for (idx = 0; idx < JFG_MAP_RING_TRI_COUNT; idx++) {
        JfgMapTri *tri = &tris[idx];
        s16 prev_s0 = tri->s0;
        s16 prev_t0 = tri->t0;
        s16 next_s0 = (s16)((prev_s0 + du) & mask_u);
        s16 next_t0 = (s16)((prev_t0 + dv) & mask_v);

        tri->s0 = next_s0;
        tri->t0 = next_t0;
        tri->s1 = (s16)((tri->s1 - prev_s0) + next_s0);
        tri->t1 = (s16)((tri->t1 - prev_t0) + next_t0);
        tri->s2 = (s16)((tri->s2 - prev_s0) + next_s0);
        tri->t2 = (s16)((tri->t2 - prev_t0) + next_t0);
    }
}

void frontcleanupmap_step_2(OpaquePtr node_raw, s32 delta_frames) {
    JfgMapPlanetNode *node = node_raw;
    JfgMapPlanetDesc *desc = node->desc;
    JfgMapTexHeader *tex_outer = node->tex_outer;
    JfgMapTexHeader *tex_inner;

    if (tex_outer != NULL) {
        s32 du = (s32)desc->outer_scroll_u * delta_frames;
        s32 dv = (s32)desc->outer_scroll_v * delta_frames;
        s32 mask_u = ((s32)tex_outer->width << JFG_MAP_TEX_COORD_SHIFT) - 1;
        s32 mask_v = ((s32)tex_outer->height << JFG_MAP_TEX_COORD_SHIFT) - 1;

        scroll_map_ring_tris(node->outer_tris, du, dv, mask_u, mask_v);
    }

    tex_inner = node->tex_inner;
    node->scroll_timer = (s16)(node->scroll_timer - delta_frames);
    if ((tex_inner != NULL) && (node->scroll_timer < 0)) {
        s32 du = (s32)desc->inner_scroll_u;
        s32 dv = (s32)desc->inner_scroll_v;
        s32 mask_u = ((s32)tex_inner->width << JFG_MAP_TEX_COORD_SHIFT) - 1;
        s32 mask_v = ((s32)tex_inner->height << JFG_MAP_TEX_COORD_SHIFT) - 1;

        node->scroll_timer = (s16)(node->scroll_timer + desc->anim_period);
        scroll_map_ring_tris(node->inner_tris, du, dv, mask_u, mask_v);
    }
}

void frontcleanupmap_step_3(s16 x0, s16 y0, s16 x1, s16 y1) {
    s16 min_x = x0;
    s16 min_y = y0;
    s16 max_x = x1;
    s16 max_y = y1;

    if (max_x < min_x) {
        s16 swap = min_x;
        min_x = max_x;
        max_x = swap;
    }
    if (max_y < min_y) {
        s16 swap = min_y;
        min_y = max_y;
        max_y = swap;
    }

    if (max_x == min_x) {
        max_x = (s16)(max_x + 1);
    }
    max_y = (s16)(max_y + 1);

    if (min_x < 0) {
        min_x = 0;
    }
    if (max_x >= JFG_MAP_SCREEN_W) {
        max_x = JFG_MAP_SCREEN_MAX_X;
    }
    if (min_y < 0) {
        min_y = 0;
    }
    if (max_y >= JFG_MAP_SCREEN_H) {
        max_y = JFG_MAP_SCREEN_MAX_Y;
    }

    if ((max_x > 0) && (min_x < JFG_MAP_SCREEN_MAX_X) && (max_y > 0) && (min_y < JFG_MAP_SCREEN_MAX_Y)) {
        u32 word0 = JFG_MAP_DL_FILLRECT
            | (((u32)max_x & JFG_MAP_RECT_COORD_MASK) << 14)
            | (((u32)max_y & JFG_MAP_RECT_COORD_MASK) << 2);
        u32 word1 = (((u32)min_x & JFG_MAP_RECT_COORD_MASK) << 14)
            | (((u32)min_y & JFG_MAP_RECT_COORD_MASK) << 2);

        jfgMapEmitGlobalGfxCmd(word0, word1);
    }
}

static void push_planet_layer_mtx_and_vtx(
    f32 scale,
    f32 pos_x,
    f32 pos_y,
    const JfgMapVtx *verts
) {
    JfgMtx44Cols mtx;
    u32 vtx_seg = jfgMapKseg0ToSeg0(verts);

    camCopyOrthoMatrix(&mtx);
    matrixScale(scale, scale, scale, &mtx);
    matrixTranslate(pos_x, pos_y, 0.0f, &mtx);
    mathMtxF2L(&mtx, jfgMapGlobalMtxPtr());

    jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_MTX, jfgMapWordKseg0ToSeg0(frontmtx));
    frontmtx += JFG_MAP_MTX_BYTE_SIZE;
    jfgMapEmitGlobalGfxCmd(jfgMapBuildVtxCmdWord0(vtx_seg), vtx_seg);
}

void frontcleanupmap_step_4(OpaquePtr node_raw) {
    JfgMapPlanetNode *node = node_raw;
    JfgMapPlanetDesc *desc = node->desc;
    f32 scale = 1.0f - (((f32)node->scale_timer * JFG_MAP_SCALE_DECAY_NUM) / JFG_MAP_SCALE_DECAY_DEN);
    f32 pos_x = (f32)node->screen_x - jfgMapGetCamX();
    f32 pos_y = JFG_MAP_SCREEN_HALF_H - ((f32)node->screen_y - jfgMapGetCamY());

    push_planet_layer_mtx_and_vtx(scale, pos_x, pos_y, node->inner_vtx);
    texDPTextureX(jfgMapGlobalGfxCursor(), node->tex_inner, 1, 0);
    jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_TRI_HEAD, jfgMapKseg0ToSeg0(&node->inner_tris[0]));
    jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_TRI_TAIL, jfgMapKseg0ToSeg0(&node->inner_tris[JFG_MAP_RING_HEAD_TRI_COUNT]));

    if (node->tex_outer != NULL) {
        push_planet_layer_mtx_and_vtx(scale, pos_x, pos_y, node->outer_vtx);
        jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_RDPPIPESYNC, 0U);
        texDPTextureX(jfgMapGlobalGfxCursor(), node->tex_outer, 5, 0);
        jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_SETPRIMCOLOR, desc->outer_prim_color);
        jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_TRI_HEAD, jfgMapKseg0ToSeg0(&node->outer_tris[0]));
        jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_TRI_TAIL, jfgMapKseg0ToSeg0(&node->outer_tris[JFG_MAP_RING_HEAD_TRI_COUNT]));
    }
}
