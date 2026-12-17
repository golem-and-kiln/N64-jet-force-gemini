/* World map character carousel, node setup, star-grid backdrop, and menu frame controls. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b02.h"

void frontcleanupmap_step_5(s32 delta_frames) {
    s16 cooldown = jfgMapGetCharCooldown();
    u16 pressed;
    s32 char_changed = 0;
    s32 cur_yaw;
    s32 prev_yaw;
    s32 dir;
    s32 target_yaw;
    s32 wrap_mode = 0;
    s32 step;

    if (delta_frames < (s32)cooldown) {
        cooldown = (s16)((s32)cooldown - delta_frames);
    } else {
        cooldown = 0;
    }
    jfgMapSetCharCooldown(cooldown);

    pressed = joyGetPressed(gMod009_frontcleanupmap_bss_23);
    if (((pressed & JFG_MAP_JOY_PREV_CHAR) != 0U) && (cooldown == 0) && (gMod009_frontcleanupmap_bss_24 == 0)) {
        s32 prev_char = gMod009_frontcleanupmap_data_21;
        s32 next_char = jfgMapGetSelectableCharacter(prev_char, -1);

        gMod009_frontcleanupmap_data_21 = next_char;
        if (prev_char != next_char) {
            gMod009_frontcleanupmap_bss_25 = (s16)((u16)gMod009_frontcleanupmap_bss_25 - (u16)JFG_MAP_CHAR_HALF_TURN);
            gMod009_frontcleanupmap_data_20 = -1;
            jfgMapSetCharCooldown(JFG_MAP_CHAR_SWITCH_COOLDOWN);
            char_changed = 1;
        }
    } else {
        pressed = joyGetPressed(gMod009_frontcleanupmap_bss_23);
        if (((pressed & JFG_MAP_JOY_NEXT_CHAR) != 0U) && (cooldown == 0) && (gMod009_frontcleanupmap_bss_24 == 0)) {
            s32 prev_char = gMod009_frontcleanupmap_data_21;
            s32 next_char = jfgMapGetSelectableCharacter(prev_char, 1);

            gMod009_frontcleanupmap_data_21 = next_char;
            if (prev_char != next_char) {
                gMod009_frontcleanupmap_bss_25 = (s16)((u16)gMod009_frontcleanupmap_bss_25 + (u16)JFG_MAP_CHAR_HALF_TURN);
                gMod009_frontcleanupmap_data_20 = 1;
                jfgMapSetCharCooldown(JFG_MAP_CHAR_SWITCH_COOLDOWN);
                char_changed = 1;
            }
        }
    }

    if (char_changed != 0) {
        JfgMapGameData *game = mainGetGame();
        s32 char_idx = gMod009_frontcleanupmap_data_21;
        s32 world_id = (s32)levelGetWorld((s32)(game->chars[char_idx].last_level_packed >> JFG_MAP_LEVEL_ID_SHIFT));
        const JfgMapNodeEntry *nodes = jfgMapNodeTable();
        s32 node_idx = 0;

        while (nodes[node_idx].kind != JFG_MAP_NODE_TERM) {
            if ((s32)nodes[node_idx].world_id == world_id) {
                frontcleanupmap_step_1(node_idx);
                break;
            }
            node_idx++;
        }
    }

    cur_yaw = (s32)gMainExtData_253;
    prev_yaw = cur_yaw;
    dir = gMod009_frontcleanupmap_data_20;
    target_yaw = (s32)gMod009_frontcleanupmap_bss_25;

    if ((dir == -1) && (cur_yaw < target_yaw)) {
        wrap_mode = 1;
        cur_yaw += JFG_MAP_CHAR_FULL_TURN;
    } else if ((dir == 1) && (target_yaw < cur_yaw)) {
        wrap_mode = 2;
        cur_yaw -= JFG_MAP_CHAR_FULL_TURN;
    }

    for (step = 0; step < delta_frames; step++) {
        cur_yaw += (target_yaw - cur_yaw) >> 4;
    }

    gMainExtData_253 = (s16)cur_yaw;

    if (wrap_mode == 1) {
        cur_yaw -= JFG_MAP_CHAR_FULL_TURN;
    } else if (wrap_mode == 2) {
        cur_yaw += JFG_MAP_CHAR_FULL_TURN;
    }

    if (cur_yaw < 0) {
        cur_yaw += JFG_MAP_CHAR_HALF_TURN;
    }
    if (prev_yaw < 0) {
        prev_yaw += JFG_MAP_CHAR_HALF_TURN;
    }

    dir = gMod009_frontcleanupmap_data_20;
    if (((dir == 1) && (prev_yaw < JFG_MAP_CHAR_MIDPOINT_YAW) && (cur_yaw >= JFG_MAP_CHAR_MIDPOINT_YAW))
        || ((dir == -1) && (prev_yaw >= JFG_MAP_CHAR_MIDPOINT_YAW) && (cur_yaw < JFG_MAP_CHAR_MIDPOINT_YAW))) {
        frontcleanupmap_step_6(
            gMainExtData_204,
            (s16)(gMod009_frontcleanupmap_data_21 << JFG_MAP_TEX_FRAME_SHIFT),
            JFG_MAP_CHAR_SWAP_TARGET_SLOT
        );
    }
}

void frontcleanupmap_step_6(OpaquePtr obj_raw, s16 tex_frame, s32 target_slot) {
    JfgMapActorObj *obj = obj_raw;
    JfgMapModelInst *model_inst = obj->model_slots[obj->variant_idx];
    JfgMapTexAnimState *state = model_inst->tex_states;
    JfgMapModelDef *def = model_inst->def;
    s32 target_q8 = target_slot << JFG_MAP_TEX_FRAME_SHIFT;
    s16 frame_cur = tex_frame;
    s16 *scroll_out;
    s32 idx;

    if (state == NULL) {
        return;
    }

    scroll_out = model_inst->tex_scroll_buffers[model_inst->anim_slot_idx];
    for (idx = 0; idx < (s32)def->tex_anim_count; idx++) {
        u32 state_flags = state->flags;
        JfgMapTexHeader *tex_hdr = def->tex_entries[state_flags & JFG_MAP_TEX_IDX_MASK].tex;

        if (((state_flags & JFG_MAP_TEX_ANIM_FLAG) != 0U) && ((s32)tex_hdr->total_frames_q8 == target_q8)) {
            state->frame_a = frame_cur;
            if (state->frame_b >= 0) {
                frame_cur = (s16)(frame_cur + JFG_MAP_TEX_FRAME_STEP);
                if ((s32)frame_cur >= (s32)tex_hdr->total_frames_q8) {
                    frame_cur = (s16)(frame_cur - JFG_MAP_TEX_FRAME_STEP);
                }
                state->frame_b = frame_cur;
            }
        }

        if (state->frame_b >= 0) {
            *scroll_out++ = (s16)((state->frame_b >> JFG_MAP_TEX_FRAME_SHIFT) * tex_hdr->frame_stride);
        }
        *scroll_out++ = (s16)((state->frame_a >> JFG_MAP_TEX_FRAME_SHIFT) * tex_hdr->frame_stride);
        state++;
    }
}

void frontcleanupmap_step_7(u8 obj_slot_idx) {
    JfgMapObjectSlot *slot = &jfgMapCurrentObjects()[obj_slot_idx];
    JfgMapActorObj *obj = jfgMapGetAssetPtr((s32)slot->def_idx);

    if (slot->def_idx == JFG_MAP_OBJ_LIGHTED_DEF) {
        lightObject(obj, obj->model_slots[0], obj->light_data, NULL);
    }

    obj->pos.x = slot->pos.x - jfgMapGetCamX();
    obj->pos.y = JFG_MAP_SCREEN_HALF_H - (slot->pos.y - jfgMapGetCamY());
    obj->rot_x = slot->rot_x;
    obj->rot_y = slot->rot_y;
    obj->rot_z = slot->rot_z;
    obj->variant_idx = slot->variant_idx;
    obj->scale = slot->scale;

    objPrintObject(
        jfgMapGlobalGfxCursor(),
        jfgMapGlobalMtxCursor(),
        jfgMapGlobalVtxCursor(),
        obj
    );
}

void frontcleanupmap_step_8(void) {
    const JfgMapStarRect *rects = jfgMapStarRectTable();
    f32 base_x;
    f32 cam_x;
    f32 base_y;
    f32 cam_y;
    s32 idx;

    texDPInit(jfgMapGlobalGfxCursor());
    jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_SETOTHERMODE_H, 0U);
    jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_SETCOMBINE, JFG_MAP_DL_COMBINE_FILL);
    jfgMapEmitGlobalGfxCmd(JFG_MAP_DL_SETPRIMCOLOR, JFG_MAP_STAR_RECT_COLOR);

    base_x = (f32)(s32)jfgMapGetStarOriginX();
    cam_x = (f32)(s32)jfgMapGetCamX();
    base_y = (f32)(s32)jfgMapGetStarOriginY();
    cam_y = (f32)(s32)jfgMapGetCamY();

    for (idx = 0; idx < JFG_MAP_STAR_RECT_COUNT; idx++) {
        f32 zoom = jfgMapGetStarZoom();
        s32 x0 = (s32)((((f32)rects[idx].x0 * zoom) + base_x) - cam_x + JFG_MAP_SCREEN_HALF_W);
        s32 y0 = (s32)((((f32)rects[idx].y0 * zoom) + base_y) - cam_y);
        s32 x1 = (s32)((((f32)rects[idx].x1 * zoom) + base_x) - cam_x + JFG_MAP_SCREEN_HALF_W);
        s32 y1 = (s32)((((f32)rects[idx].y1 * zoom) + base_y) - cam_y);

        if (x0 < 0) {
            x0 = 0;
        }
        if (y0 < 0) {
            y0 = 0;
        }
        if (x1 > JFG_MAP_SCREEN_W) {
            x1 = JFG_MAP_SCREEN_W;
        }
        if (y1 > JFG_MAP_SCREEN_H) {
            y1 = JFG_MAP_SCREEN_H;
        }

        if ((x1 >= 0) && (y1 >= 0) && (x0 <= JFG_MAP_SCREEN_W) && (y0 <= JFG_MAP_SCREEN_H)) {
            u32 word0 = JFG_MAP_DL_FILLRECT
                | (((u32)(x1 + 1) & JFG_MAP_RECT_COORD_MASK) << 14)
                | (((u32)(y1 + 1) & JFG_MAP_RECT_COORD_MASK) << 2);
            u32 word1 = (((u32)x0 & JFG_MAP_RECT_COORD_MASK) << 14)
                | (((u32)y0 & JFG_MAP_RECT_COORD_MASK) << 2);

            jfgMapEmitGlobalGfxCmd(word0, word1);
        }
    }

    texDPInit(jfgMapGlobalGfxCursor());
}

void frontcleanupmap_step_9(OpaquePtr desc_raw) {
    JfgMapPlanetDesc *desc = desc_raw;
    s32 node_idx = gMod009_frontcleanupmap_bss_19;
    JfgMapPlanetNode *node = &jfgMapPlanetNodes()[node_idx];
    s32 inner_half;
    s32 outer_half = 0;
    u8 inner_center_shade = jfgMapInnerCenterShade();
    u8 outer_center_shade = jfgMapOuterCenterShade();
    const u8 *inner_rim_shades = jfgMapInnerRimShades();
    const u8 *outer_rim_shades = jfgMapOuterRimShades();
    f32 inner_radius;
    f32 outer_radius;
    s32 rnd_x;
    s32 rnd_y;
    s32 inner_center_uv;
    s32 outer_center_uv;
    f32 inner_uv_scale;
    f32 inner_center_f;
    f32 outer_center_f;
    f32 outer_uv_scale_s;
    f32 outer_uv_scale_t;
    s32 outer_s0;
    s32 outer_t0;
    f32 rnd_x_f;
    f32 rnd_y_f;
    s32 angle = 0;
    s32 slice;

    gMod009_frontcleanupmap_bss_19 = node_idx + 1;

    node->screen_x = desc->screen_x;
    node->scale_timer = 0;
    node->scroll_timer = 0;
    node->screen_y = desc->screen_y;
    node->tex_inner = jfgMapGetAssetTex((s32)desc->tex_inner_idx);
    node->tex_outer = (desc->tex_outer_idx != -1) ? jfgMapGetAssetTex((s32)desc->tex_outer_idx) : NULL;
    node->desc = desc;
    node->orbit_pitch = desc->orbit_pitch;
    node->orbit_roll = desc->orbit_roll;

    inner_half = ((s32)node->tex_inner->width >> 1) - 1;
    if (node->tex_outer != NULL) {
        outer_half = ((s32)node->tex_outer->width >> 1) - 1;
    }

    node->outer_vtx[0].x = 0;
    node->outer_vtx[0].y = 0;
    node->outer_vtx[0].z = 0;
    node->outer_vtx[0].r = outer_center_shade;
    node->outer_vtx[0].g = outer_center_shade;
    node->outer_vtx[0].b = outer_center_shade;
    node->outer_vtx[0].a = JFG_MAP_ALPHA_OPAQUE;

    node->inner_vtx[0].x = 0;
    node->inner_vtx[0].y = 0;
    node->inner_vtx[0].z = 0;
    node->inner_vtx[0].r = inner_center_shade;
    node->inner_vtx[0].g = inner_center_shade;
    node->inner_vtx[0].b = inner_center_shade;
    node->inner_vtx[0].a = JFG_MAP_ALPHA_OPAQUE;

    inner_radius = (f32)desc->radius;
    outer_radius = inner_radius + JFG_MAP_RING_OUTER_RADIUS_PAD;

    rnd_x = mathRnd(0, JFG_MAP_RING_RND_RANGE) << JFG_MAP_TEX_COORD_SHIFT;
    rnd_y = mathRnd(0, JFG_MAP_RING_RND_RANGE) << JFG_MAP_TEX_COORD_SHIFT;

    outer_center_uv = (outer_half + 1) << JFG_MAP_TEX_COORD_SHIFT;
    inner_center_uv = (inner_half + 1) << JFG_MAP_TEX_COORD_SHIFT;
    inner_uv_scale = (f32)(inner_half << JFG_MAP_TEX_COORD_SHIFT);
    inner_center_f = (f32)inner_center_uv;
    outer_center_f = (f32)outer_center_uv;
    outer_uv_scale_s = (f32)(outer_half * 8);
    outer_uv_scale_t = (f32)(outer_half << JFG_MAP_TEX_COORD_SHIFT);
    outer_s0 = outer_center_uv + rnd_x;
    outer_t0 = outer_center_uv + rnd_y;
    rnd_x_f = (f32)rnd_x;
    rnd_y_f = (f32)rnd_y;

    for (slice = 1; slice < JFG_MAP_RING_VTX_COUNT; slice++) {
        s32 next_slice = slice + 1;
        s32 next_angle = angle + JFG_MAP_RING_ANGLE_STEP;
        f32 sin_a = Sinf((u32)angle);
        f32 cos_a = Cosf(angle);
        f32 sin_next = Sinf((u32)next_angle);
        f32 cos_next = Cosf(next_angle);
        u8 inner_shade = inner_rim_shades[slice - 1];
        u8 outer_shade = outer_rim_shades[slice - 1];
        JfgMapVtx *in_vtx = &node->inner_vtx[slice];
        JfgMapVtx *out_vtx = &node->outer_vtx[slice];
        JfgMapTri *in_tri = &node->inner_tris[slice - 1];
        JfgMapTri *out_tri = &node->outer_tris[slice - 1];

        in_vtx->x = (s16)(s32)(inner_radius * sin_a);
        in_vtx->y = (s16)(s32)(inner_radius * cos_a);
        in_vtx->z = 0;
        in_vtx->r = inner_shade;
        in_vtx->g = inner_shade;
        in_vtx->b = inner_shade;
        in_vtx->a = JFG_MAP_ALPHA_OPAQUE;

        out_vtx->x = (s16)(s32)(outer_radius * sin_a);
        out_vtx->y = (s16)(s32)(outer_radius * cos_a);
        out_vtx->z = 0;
        out_vtx->r = outer_shade;
        out_vtx->g = outer_shade;
        out_vtx->b = outer_shade;
        out_vtx->a = JFG_MAP_ALPHA_OPAQUE;

        in_tri->op = JFG_MAP_TRI_CMD_OP;
        in_tri->v0 = 0;
        in_tri->v1 = (s8)slice;
        in_tri->v2 = (s8)next_slice;
        in_tri->s0 = (s16)inner_center_uv;
        in_tri->t0 = (s16)inner_center_uv;
        in_tri->s1 = (s16)(s32)(inner_center_f + (inner_uv_scale * sin_a));
        in_tri->t1 = (s16)(s32)(inner_center_f + (inner_uv_scale * cos_a));
        in_tri->s2 = (s16)(s32)((sin_next * inner_uv_scale) + inner_center_f);
        in_tri->t2 = (s16)(s32)((cos_next * inner_uv_scale) + inner_center_f);

        out_tri->op = JFG_MAP_TRI_CMD_OP;
        out_tri->v0 = 0;
        out_tri->v1 = (s8)slice;
        out_tri->v2 = (s8)next_slice;
        out_tri->s0 = (s16)outer_s0;
        out_tri->t0 = (s16)outer_t0;
        out_tri->s1 = (s16)(s32)(outer_center_f + (outer_uv_scale_s * sin_a) + rnd_x_f);
        out_tri->t1 = (s16)(s32)(outer_center_f + (outer_uv_scale_t * cos_a) + rnd_y_f);
        out_tri->s2 = (s16)(s32)((sin_next * outer_uv_scale_s) + outer_center_f + rnd_x_f);
        out_tri->t2 = (s16)(s32)((cos_next * outer_uv_scale_t) + outer_center_f + rnd_y_f);

        angle = next_angle;
    }

    node->outer_tris[JFG_MAP_RING_TRI_COUNT - 1].v2 = 1;
    node->inner_tris[JFG_MAP_RING_TRI_COUNT - 1].v2 = 1;
}

void frontInitMenuFrame(void) {
    if (gMod012_frontmenuframetrackdrawi_data_13 != 0U) {
        freeFrontEndList(jfgMapMenuFrameList());
    }

    gMod012_frontmenuframetrackdrawi_data_13 = 1U;
    gMod012_frontmenuframetrackdrawi_bss_2 = JFG_MENUFRAME_INIT_TIMER;
    gMod012_frontmenuframetrackdrawi_bss_3 = 0;
    gMod012_frontmenuframetrackdrawi_bss_8 = 0;
    gMod012_frontmenuframetrackdrawi_bss_10 = 0U;
    gMod012_frontmenuframetrackdrawi_bss_9 = 0U;
    gMod012_frontmenuframetrackdrawi_bss_11 = 1U;
    gMod012_frontmenuframetrackdrawi_bss_12 = JFG_MENUFRAME_INIT_FADE;
    gMod012_frontmenuframetrackdrawi_bss_7 = JFG_MENUFRAME_INIT_ALPHA;

    loadFrontEndList(jfgMapMenuFrameList());

    gMod012_frontmenuframetrackdrawi_bss_20 = 1;
    gMod012_frontmenuframetrackdrawi_bss_15 = -1;
}

void frontFreeMenuFrame(void) {
    if (gMod012_frontmenuframetrackdrawi_data_13 != 0U) {
        if (gMod012_frontmenuframetrackdrawi_bss_11 == 0U) {
            frontmenuframetrackdrawingon_step_2();
        }
        freeFrontEndList(jfgMapMenuFrameList());
    }

    gMod012_frontmenuframetrackdrawi_data_13 = 0U;
}

void frontSetMenuFrame(s32 frame_x, s32 frame_y) {
    gMod012_frontmenuframetrackdrawi_bss_4 = frame_x;
    gMod012_frontmenuframetrackdrawi_bss_5 = frame_y;
    gMod012_frontmenuframetrackdrawi_bss_1 |= (JFG_MENUFRAME_FLAG_ACTIVE | JFG_MENUFRAME_FLAG_VISIBLE);
    gMod012_frontmenuframetrackdrawi_bss_13 = 0U;
}

void frontClearMenuFrame(s32 clear_flags) {
    amSndPlay(JFG_MENUFRAME_SFX_CLEAR, NULL);
    gMod012_frontmenuframetrackdrawi_bss_1 =
        (gMod012_frontmenuframetrackdrawi_bss_1 & ~JFG_MENUFRAME_FLAG_ACTIVE) | clear_flags;
}

void frontSetMenuFrameFade(s8 fade_rate) {
    gMod012_frontmenuframetrackdrawi_bss_12 = fade_rate;
}

void frontMenuFrameSetEnable(s32 enabled) {
    gMod012_frontmenuframetrackdrawi_bss_20 = enabled;
}
