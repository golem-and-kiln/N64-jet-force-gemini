/* Track block rendering, BSP visibility traversal, bounding-box queries, frustum planes, and character alpha. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b12.h"

void objects_helper_37(u8 block_idx, s32 render_pass) {
    JfgPropTrackData *cur_track = jfgPropGetTrack();
    JfgPropTrackBlock *block = &cur_track->blocks[block_idx];
    s32 flag_mask = JFG_TRACK_FLAG_MASK_DEFAULT;
    s32 flag_match = 0;
    u8 group_idx;
    s32 group_end;
    JfgPropTrackGroup *group;

    switch (render_pass) {
    case JFG_TRACK_PASS_ALPHA:
        texDisableModes(JFG_TEX_MODE_ALPHA_BLEND);
        group_idx = 0U;
        flag_match = JFG_TRACK_PASS_ALPHA;
        group_end = (s32)block->alpha_group_start;
        break;
    case JFG_TRACK_PASS_EXTRA:
        flag_mask = JFG_TRACK_FLAG_MASK_EXTRA;
        group_idx = block->extra_group_start;
        group_end = (s32)block->group_count;
        break;
    case JFG_TRACK_PASS_WATER:
        flag_mask = JFG_TRACK_FLAG_MASK_EXTRA;
        flag_match = JFG_TRACK_PASS_WATER;
        group_idx = block->extra_group_start;
        group_end = (s32)block->group_count;
        break;
    default:
        group_idx = block->alpha_group_start;
        group_end = (s32)block->extra_group_start;
        break;
    }

    group = &block->groups[group_idx];
    while ((s32)group_idx < group_end) {
        s32 flags = group->flags;
        if (flag_match == (flags & flag_mask)) {
            u8 tex_idx = group->tex_idx;
            JfgPropTrackTexHeader *tex = NULL;
            u32 has_tex = 0U;
            s32 tex_alpha_arg = (s32)((u32)group->prim_alpha << 8);
            s32 vtx_count = (s32)group[1].vtx_start - (s32)group->vtx_start;
            s32 tri_count = (s32)group[1].tri_start - (s32)group->tri_start;
            u32 vtx_rsp_addr = jfgPropToRspAddr(&block->vertices[group->vtx_start]);
            u32 tri_rsp_addr = jfgPropToRspAddr(&block->tris[group->tri_start]);
            s32 is_water;

            if (tex_idx != JFG_TRACK_TEX_NONE) {
                has_tex = 1U;
                tex = cur_track->textures[tex_idx].tex;
            }

            if ((tex != NULL) &&
                ((tex->flags_06 & JFG_TEX_FLAG_PRIM_ALPHA) != 0) &&
                ((flags & JFG_TRACK_FLAG_ENV_MASK) != JFG_TRACK_FLAG_ENV_MATCH)) {
                u32 prim_alpha = (u32)(group->prim_alpha & 0xFFU);
                u32 packed_rgba = (prim_alpha << 24) | (prim_alpha << 16) | (prim_alpha << 8) | prim_alpha;
                jfgPropEmitGfxCmd(JFG_GFX_CMD_SETPRIMCOLOR, packed_rgba);
            } else {
                jfgPropEmitGfxCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_DEFAULT_PRIM_COLOR);
            }

            if ((flags & JFG_TRACK_FLAG_HAS_LOCAL_MODE) == 0) {
                flags |= globflags;
            }

            is_water = flags & JFG_TRACK_FLAG_WATER_EFFECT;
            if ((is_water != 0) && (tex != NULL)) {
                player_helper_9(tex, tex_alpha_arg, flags);
            } else {
                texDPTextureX(jfgPropDlCursorPtr(), tex, flags | JFG_TRACK_FLAG_FORCE_TEX_BIT, tex_alpha_arg);
            }

            jfgPropEmitGfxCmd(
                JFG_GFX_CMD_VTX |
                    ((((u32)(vtx_count * 8) | (vtx_rsp_addr & 6U)) & 0xFFU) << 16) |
                    ((u32)((vtx_count * 10) + 8) & 0xFFFFU),
                vtx_rsp_addr
            );
            jfgPropEmitGfxCmd(
                JFG_GFX_CMD_TRI |
                    ((((u32)((tri_count - 1) * 16) | has_tex) & 0xFFU) << 16) |
                    ((u32)(tri_count * 16) & 0xFFFFU),
                tri_rsp_addr
            );

            if (is_water != 0) {
                texDPInit(jfgPropDlCursorPtr());
            }
        }
        group_idx += 1U;
        group++;
    }

    if (render_pass == JFG_TRACK_PASS_ALPHA) {
        texEnableModes(JFG_TEX_MODE_ALPHA_BLEND);
    }
}

void objects_helper_38(s16 node_idx, u8 front_block, u8 back_block, BytePtr out_blocks, s32 *out_count) {
    const JfgPropTrackData *cur_track = jfgPropGetTrack();
    const JfgPropCamState *cam = jfgPropGetCamState();

    while (node_idx >= 0) {
        const JfgPropTrackBspNode *node = &cur_track->bsp_nodes[node_idx];
        s32 cam_coord;

        if (node->axis == 0U) {
            cam_coord = (s32)cam->pos.x;
        } else if (node->axis == 1U) {
            cam_coord = (s32)cam->pos.y;
        } else {
            cam_coord = (s32)cam->pos.z;
        }

        if (cam_coord < (s32)node->split_coord) {
            if (node->left_child != -1) {
                objects_helper_38(
                    node->left_child,
                    front_block,
                    (u8)(node->split_block - 1U),
                    out_blocks,
                    out_count
                );
            } else {
                objects_helper_39((s32)front_block, out_count, out_blocks);
            }

            if (node->right_child != -1) {
                front_block = node->split_block;
                node_idx = node->right_child;
            } else {
                objects_helper_39((s32)back_block, out_count, out_blocks);
                node_idx = -1;
            }
        } else {
            if (node->right_child != -1) {
                objects_helper_38(
                    node->right_child,
                    node->split_block,
                    back_block,
                    out_blocks,
                    out_count
                );
            } else {
                objects_helper_39((s32)back_block, out_count, out_blocks);
            }

            if (node->left_child != -1) {
                back_block = (u8)(node->split_block - 1U);
                node_idx = node->left_child;
            } else {
                objects_helper_39((s32)front_block, out_count, out_blocks);
                node_idx = -1;
            }
        }
    }
}

void objects_helper_39(s32 block_idx, s32 *out_count, BytePtr out_blocks) {
    JfgPropTrackData *cur_track = jfgPropGetTrack();

    if (block_idx < (s32)cur_track->block_count) {
        u32 pvs_visible = 1U;
        if (gEngineStateVar_117 != -1) {
            u8 pvs_byte = cur_track->pvs_data[gEngineStateVar_117 + (block_idx >> 3)];
            pvs_visible = ((u32)pvs_byte >> (block_idx & 7)) & 0xFFU;
        }

        if ((pvs_visible & 1U) != 0U) {
            if (objects_helper_41(&cur_track->block_bounds[block_idx]) != 0) {
                out_blocks[*out_count] = (u8)block_idx;
                *out_count += 1;
            }
        }
    }
}

s16 trackGetBlock(f32 x, f32 y, f32 z) {
    JfgPropTrackData *cur_track = jfgPropGetTrack();
    s16 best_block = -1;

    if (cur_track != NULL) {
        s16 block_count = cur_track->block_count;
        const JfgPropTrackBounds16 *bounds = cur_track->block_bounds;
        s32 best_y_diff = JFG_TRACK_INIT_MIN_Y_DIFF;
        s16 block_idx;

        if (block_count > 0) {
            s32 ix = (s32)x;
            for (block_idx = 0; block_idx < block_count; block_idx++) {
                const JfgPropTrackBounds16 *box = &bounds[block_idx];
                if (((s32)box->max_x >= ix) && (ix >= (s32)box->min_x)) {
                    s32 iz = (s32)z;
                    if (((s32)box->max_z >= iz) && (iz >= (s32)box->min_z)) {
                        s32 mid_y = ((s32)box->min_y + (s32)box->max_y) >> 1;
                        s32 y_diff = mid_y - (s32)y;
                        if (y_diff < 0) {
                            y_diff = -y_diff;
                        }
                        if (y_diff < best_y_diff) {
                            best_y_diff = y_diff;
                            best_block = block_idx;
                        }
                    }
                }
            }
        }
    }

    return best_block;
}

s32 trackGetBlockList(s32 x, s32 z, s16 *out_blocks) {
    JfgPropTrackData *cur_track = jfgPropGetTrack();
    s32 match_count = 0;
    s16 block_idx;

    for (block_idx = 0; block_idx < cur_track->block_count; block_idx++) {
        const JfgPropTrackBounds16 *box = &cur_track->block_bounds[block_idx];
        if ((x < ((s32)box->max_x + JFG_TRACK_BOX_EXPAND)) &&
            (((s32)box->min_x - JFG_TRACK_BOX_EXPAND) < x) &&
            (z < ((s32)box->max_z + JFG_TRACK_BOX_EXPAND)) &&
            (((s32)box->min_z - JFG_TRACK_BOX_EXPAND) < z)) {
            out_blocks[match_count] = block_idx;
            match_count += 1;
        }
    }

    return match_count;
}

s32 trackGetCubeBlockList(s32 *out_blocks, s32 min_x, s32 min_y, s32 min_z, s16 max_x, s16 max_y, s16 max_z) {
    JfgPropTrackData *cur_track = jfgPropGetTrack();
    s16 pad_min_x = (s16)(min_x - JFG_TRACK_BOX_EXPAND);
    s16 pad_min_y = (s16)(min_y - JFG_TRACK_BOX_EXPAND);
    s16 pad_min_z = (s16)(min_z - JFG_TRACK_BOX_EXPAND);
    s16 pad_max_x = (s16)(max_x + JFG_TRACK_BOX_EXPAND);
    s16 pad_max_y = (s16)(max_y + JFG_TRACK_BOX_EXPAND);
    s16 pad_max_z = (s16)(max_z + JFG_TRACK_BOX_EXPAND);
    s32 match_count = 0;
    s32 block_idx;

    for (block_idx = 0; block_idx < (s32)cur_track->block_count; block_idx++) {
        const JfgPropTrackBounds16 *box = &cur_track->block_bounds[block_idx];
        if ((box->max_x >= pad_min_x) &&
            (pad_max_x >= box->min_x) &&
            (box->max_z >= pad_min_z) &&
            (pad_max_z >= box->min_z) &&
            (box->max_y >= pad_min_y) &&
            (pad_max_y >= box->min_y)) {
            out_blocks[match_count] = block_idx;
            match_count += 1;
        }
    }

    return match_count;
}

s32 trackBlockDim(s32 block_idx) {
    JfgPropTrackData *cur_track;

    if (block_idx < 0) {
        return 0;
    }

    cur_track = jfgPropGetTrack();
    if ((s32)cur_track->block_count < block_idx) {
        return 0;
    }

    return jfgPropTrackBoundsToWord(&cur_track->block_bounds[block_idx]);
}

void objects_helper_40(void) {
    const JfgFrustumTri *frustum_tris = jfgPropGetFrustumTris();
    JfgFrustumPlane *planes = jfgPropGetFrustumPlanes();
    OpaquePtr inv_proj_mtx = camGetInvProjMtx();
    s32 plane_idx;

    for (plane_idx = 0; plane_idx < JFG_FRUSTUM_PLANE_COUNT; plane_idx++) {
        f32 x0 = 0.0f;
        f32 y0 = 0.0f;
        f32 z0 = 0.0f;
        f32 x1 = 0.0f;
        f32 y1 = 0.0f;
        f32 z1 = 0.0f;
        f32 x2 = 0.0f;
        f32 y2 = 0.0f;
        f32 z2 = 0.0f;
        f32 nx;
        f32 ny;
        f32 nz;
        f32 inv_len;

        mathMtxXFMF(inv_proj_mtx, frustum_tris[plane_idx].v0.x, frustum_tris[plane_idx].v0.y, frustum_tris[plane_idx].v0.z, &x0, &y0, &z0);
        mathMtxXFMF(inv_proj_mtx, frustum_tris[plane_idx].v1.x, frustum_tris[plane_idx].v1.y, frustum_tris[plane_idx].v1.z, &x1, &y1, &z1);
        mathMtxXFMF(inv_proj_mtx, frustum_tris[plane_idx].v2.x, frustum_tris[plane_idx].v2.y, frustum_tris[plane_idx].v2.z, &x2, &y2, &z2);

        nx = ((z1 - z2) * y0) + (y1 * (z2 - z0)) + (y2 * (z0 - z1));
        ny = ((x1 - x2) * z0) + (z1 * (x2 - x0)) + (z2 * (x0 - x1));
        nz = ((y1 - y2) * x0) + (x1 * (y2 - y0)) + (x2 * (y0 - y1));

        inv_len = 1.0f / sqrtf((nx * nx) + (ny * ny) + (nz * nz));
        if (inv_len > 0.0f) {
            nx *= inv_len;
            ny *= inv_len;
            nz *= inv_len;
        }

        planes[plane_idx].a = nx;
        planes[plane_idx].b = ny;
        planes[plane_idx].c = nz;
        planes[plane_idx].d = -((x0 * nx) + (y0 * ny) + (z0 * nz));
    }
}

s32 objects_helper_41(OpaquePtr bounds_raw) {
    const JfgPropTrackBounds16 *box = bounds_raw;
    const JfgFrustumPlane *planes = jfgPropGetFrustumPlanes();
    f32 center_x;
    f32 center_y;
    f32 center_z;
    s32 plane_idx;

    for (plane_idx = 0; plane_idx < JFG_FRUSTUM_PLANE_COUNT; plane_idx++) {
        f32 pa = planes[plane_idx].a;
        f32 pb = planes[plane_idx].b;
        f32 pc = planes[plane_idx].c;
        f32 pd = planes[plane_idx].d;
        s32 any_inside = 0;
        s32 corner_idx;

        for (corner_idx = 0; (corner_idx < JFG_BOX_CORNER_COUNT) && (any_inside == 0); corner_idx++) {
            s16 vx = (corner_idx & 1) ? box->min_x : box->max_x;
            s16 vy = (corner_idx & 2) ? box->min_y : box->max_y;
            s16 vz = (corner_idx & 4) ? box->min_z : box->max_z;
            s64 acc = (s64)((f32)vx * pa);
            acc = (s64)((f32)acc + ((f32)vy * pb));
            acc = (s64)((f32)acc + ((f32)vz * pc));
            acc = (s64)((f32)acc + pd);
            if (acc > 0) {
                any_inside = 1;
            }
        }

        if (any_inside == 0) {
            return 0;
        }
    }

    center_x = (f32)(((s32)box->max_x + (s32)box->min_x) >> 1);
    center_y = (f32)(((s32)box->max_y + (s32)box->min_y) >> 1);
    center_z = (f32)(((s32)box->max_z + (s32)box->min_z) >> 1);
    gEngineStateVar_127 = camDistance(center_x, center_y, center_z);
    if (gEngineStateVar_127 < JFG_TRACK_NEAR_DIST_THRESHOLD) {
        gEngineStateVar_116 = 1;
    } else {
        gEngineStateVar_116 = 0;
    }

    return 1;
}

s32 objects_helper_42(BytePtr *obj_raw) {
    const JfgPropObject *obj = jfgPropObjectFromRaw(obj_raw);
    const JfgPropPlayerState *player_state = obj->state;
    s32 alpha = JFG_ALPHA_OPAQUE;

    if (player_state->cut_camera_active == 0) {
        if (player_state->mode == JFG_PLAYER_MODE_CUT_ALPHA) {
            alpha = JFG_ALPHA_OPAQUE - ((s32)player_state->fade_alpha * 2);
        } else if (camGetNo() == (s32)player_state->cam_no) {
            s32 fade = (s32)player_state->fade_alpha;
            alpha = JFG_ALPHA_OPAQUE - (fade * 4);
            if (multiPlayerGame != 0U) {
                alpha -= fade;
            }
            if (alpha < 0) {
                alpha = 0;
            }
        }
    }

    return alpha;
}
