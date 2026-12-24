/* Track polygon/height queries, track teardown, BSP relocation, shadow DL emission, and fog setup. */

#include "game_api.h"
#include "subsystems/wave4a_player_b06.h"

OpaquePtr trackGetNearestPoly(f32 x, f32 y, f32 z, f32 *out_height, BytePtr *out_plane, s32 exclude_flags) {
    s16 block_idx = trackGetBlock(x, y, z);
    JfgTrack *trk;
    Wave4aPlayerJfgTrackBlock *block;
    Wave4aPlayerJfgTrackTri *best_tri = NULL;
    f32 best_dist = JFG_TRACK_NEAREST_INIT_DIST;
    s32 x_i;
    s32 y_i;
    s32 z_i;
    u32 xz_mask;
    u8 y_mask;
    s32 batch_idx;

    if (block_idx < 0) {
        return NULL;
    }

    trk = jfgGetTrackData();
    x_i = (s32)x;
    y_i = (s32)y;
    z_i = (s32)z;
    xz_mask = jfgTrackXZCompareMask(
        &trk->block_boxes[block_idx],
        (s16)x_i,
        (s16)z_i,
        (s16)x_i,
        z_i
    );
    y_mask = jfgTrackYCompareMask(&trk->block_boxes[block_idx], (s16)y_i, (s16)y_i);
    block = &trk->blocks[block_idx];

    for (batch_idx = 0; batch_idx < block->num_batches; batch_idx++) {
        JfgTrackBatch *batch = &block->batches[batch_idx];
        Wave4aPlayerJfgTrackVertex *vtx_base;
        s16 tri_idx;
        s16 tri_end;

        if ((batch->flags & exclude_flags) != 0) {
            continue;
        }

        vtx_base = &block->vertices[batch->vtx_base];
        tri_end = block->batches[batch_idx + 1].tri_start;

        for (tri_idx = batch->tri_start; tri_idx < tri_end; tri_idx++) {
            u32 tri_xz = block->tri_xz_masks[tri_idx] & xz_mask;
            u8 tri_y = block->tri_y_masks[tri_idx] & y_mask;
            Wave4aPlayerJfgTrackTri *tri;
            Vec4f *plane;

            if (((tri_xz & 0xFFFFU) == 0U) || ((tri_xz >> 16) == 0U) || (tri_y == 0U)) {
                continue;
            }

            tri = &block->tris[tri_idx];
            if (mathXZInTri(x_i, z_i, &vtx_base[tri->v0], &vtx_base[tri->v1], &vtx_base[tri->v2]) == 0) {
                continue;
            }

            plane = &block->planes[block->tri_plane_refs[tri_idx].plane_idx];
            if (plane->y != 0.0f) {
                f32 hit_y = -(((plane->x * x) + (plane->z * z) + plane->w) / plane->y);
                f32 dist = (y < hit_y) ? (hit_y - y) : (y - hit_y);

                if (dist < best_dist) {
                    best_dist = dist;
                    if (out_height != NULL) {
                        *out_height = hit_y;
                    }
                    if (out_plane != NULL) {
                        *out_plane = jfgPlaneAsBytePtr(plane);
                    }
                    best_tri = tri;
                }
            }
        }
    }

    return best_tri;
}

s32 trackGetHeights(f32 x, f32 z, s32 exclude_flags, BytePtr *out_hits) {
    JfgTrack *trk = jfgGetTrackData();
    s16 block_list[JFG_TRACK_MAX_LIST_BLOCKS];
    s32 x_i = (s32)x;
    s32 z_i = (s32)z;
    s32 block_count;
    s32 hit_count = 0;
    s32 stop_search = 0;
    s32 block_pos;

    *out_hits = NULL;
    block_count = trackGetBlockList(x_i, z_i, block_list);
    if ((block_count == 0) || (block_count >= JFG_TRACK_MAX_LIST_BLOCKS)) {
        return 0;
    }

    for (block_pos = 0; (block_pos < block_count) && (stop_search == 0); block_pos++) {
        s16 block_idx = block_list[block_pos];
        Wave4aPlayerJfgTrackBlock *block = &trk->blocks[block_idx];
        u32 xz_mask = jfgTrackXZCompareMask(
            &trk->block_boxes[block_idx],
            (s16)x_i,
            (s16)z_i,
            (s16)x_i,
            z_i
        );
        s32 batch_idx;

        for (batch_idx = 0; (batch_idx < block->num_batches) && (stop_search == 0); batch_idx++) {
            JfgTrackBatch *batch = &block->batches[batch_idx];
            Wave4aPlayerJfgTrackVertex *vtx_base = &block->vertices[batch->vtx_base];
            s16 tri_idx = batch->tri_start;
            s16 tri_end = block->batches[batch_idx + 1].tri_start;
            s8 surface_type;

            if ((batch->flags & JFG_TRACK_BATCH_FLAG_SURFACE) != 0) {
                surface_type = JFG_TRACK_DEFAULT_SURFACE;
            } else {
                surface_type = trk->textures[batch->tex_idx].surface_type;
            }

            if ((batch->flags & exclude_flags) != 0) {
                continue;
            }

            for (; (tri_idx < tri_end) && (stop_search == 0); tri_idx++) {
                u32 tri_xz = block->tri_xz_masks[tri_idx] & xz_mask;
                Vec4f *plane = &block->planes[block->tri_plane_refs[tri_idx].plane_idx];
                Wave4aPlayerJfgTrackTri *tri;

                if (((tri_xz >> 16) == 0U) || ((tri_xz & 0xFFFFU) == 0U) || (plane->y <= 0.0f)) {
                    continue;
                }

                tri = &block->tris[tri_idx];
                if (mathXZInTri(x_i, z_i, &vtx_base[tri->v0], &vtx_base[tri->v1], &vtx_base[tri->v2]) != 0) {
                    f32 hit_y = -(((plane->x * x) + (plane->z * z) + plane->w) / plane->y);

                    jfgRecordTrackHeightHit(hit_count, hit_y, plane, batch->flags, surface_type);
                    hit_count++;
                    if (hit_count >= JFG_TRACK_MAX_HEIGHT_HITS) {
                        stop_search = 1;
                    }
                }
            }
        }
    }

    jfgSortTrackHeightHits(hit_count, out_hits);
    return hit_count;
}

s32 * trackGetTrack(void) {
    return jfgGetTrackAsWords();
}

void trackFreeAll(void) {
    JfgTrack *trk;
    s32 i;

    trackLightFreeMem();
    if (exceptionList != NULL) {
        /* TODO: binary passes exceptionList in $a0; game_api.h types mmFree(void). */
        mmFree();
        exceptionList = NULL;
        numexceptions = 0;
    }

    controlFreePlayersStuff();
    if (watereffecttexture != NULL) {
        texFreeTexture(watereffecttexture);
        watereffecttexture = NULL;
    }

    trk = jfgGetTrackData();
    for (i = 0; i < trk->num_blocks; i++) {
        if (trk->blocks[i].extra_mem != NULL) {
            /* TODO: binary passes trk->blocks[i].extra_mem in $a0; game_api.h types mmFree(void). */
            mmFree();
            trk = jfgGetTrackData();
        }
    }

    for (i = 0; i < trk->num_textures; i++) {
        texFreeTexture(trk->textures[i].texture);
        trk = jfgGetTrackData();
    }

    /* TODO: binary passes TrackMem, PLlist, PLgrps, and PLpolys in $a0; game_api.h types mmFree(void). */
    mmFree();
    mmFree();
    mmFree();
    mmFree();

    if (jfgCheckRomBaseFreeTrackEdges() != 0) {
        /* TODO: binary passes trackEdges in $a0; game_api.h types mmFree(void). */
        mmFree();
    }

    shadowFreeBuffers();
    if (gEngineStateVar_115 != NULL) {
        objFreeObject(gEngineStateVar_115);
        objDoFrees();
    }

    animseqFreeLevelData();
    objFreeAll();
    track = NULL;

    if (generalBuffer != NULL) {
        /* TODO: binary passes generalBuffer in $a0; game_api.h types mmFree(void). */
        mmFree();
        generalBuffer = NULL;
    }

    beamScrollFlag = 0U;
}

void trackMakeAbsolute(OpaquePtr node_raw, s32 base_offset) {
    JfgTrackBspNode *node = node_raw;

    while (node != NULL) {
        OpaquePtr next_raw;

        if (node->left != NULL) {
            node->left += base_offset;
        }
        if (node->right != NULL) {
            node->right += base_offset;
        }
        trackMakeAbsolute(node->left, base_offset);
        next_raw = node->right;
        node = next_raw;
    }
}

void player_helper_4(OpaquePtr obj_raw, OpaquePtr shadow_raw) {
    const JfgShadowOwnerObj *owner = obj_raw;
    const JfgShadowRenderInfo *shadow = shadow_raw;
    s32 vtx_buf_word = 0;
    s32 tri_buf_word = 0;
    s32 batch_buf_word = 0;
    JfgShadowVtx *verts;
    Wave4aPlayerJfgShadowBatch *batches;
    s32 pass_idx;

    if (shadow->buf_mode == 0U) {
        return;
    }

    shadowGetBuffers((s32)shadow->buf_mode, &vtx_buf_word, &tri_buf_word, &batch_buf_word);
    verts = jfgShadowVtxFromWord(vtx_buf_word);
    batches = jfgShadowBatchFromWord(batch_buf_word);

    for (pass_idx = 0; pass_idx < (s32)shadow->active_shadows; pass_idx++) {
        s16 batch_start = shadow->batch_indices[pass_idx];
        s16 batch_end;
        s16 batch_idx;
        Wave4aPlayerJfgShadowBatch *batch;
        s32 alpha;
        JfgGfxCommand *dl;

        if (batch_start == -1) {
            continue;
        }

        batch = &batches[batch_start];
        alpha = ((s32)owner->shadow_alpha * (s32)verts[batch->vtx_offset].alpha) >> 8;
        if (alpha <= 0) {
            continue;
        }

        dl = jfgGfxCursorFromWord(gEngineStateVar_109);
        dl->word0 = JFG_SHADOW_GFX_SETPRIMCOLOR;
        dl->word1 = (u32)(alpha & 0xFF);
        dl++;
        gEngineStateVar_109 = jfgGfxWordFromCursor(dl);

        batch_end = shadow->batch_indices[pass_idx + 3];
        for (batch_idx = batch_start; batch_idx < batch_end; batch_idx++) {
            s32 vtx_count;
            s32 tri_count;
            u32 vtx_phys;
            u32 tri_phys;

            texDPTextureX(
                jfgGfxCursorAddr(&gEngineStateVar_109),
                jfgShadowWordToOpaque(batch->texture),
                JFG_SHADOW_DP_TEX_FMT,
                (s32)((u32)shadow->tex_param << JFG_SHADOW_DP_TEX_SHIFT)
            );

            vtx_count = (s32)batch[1].vtx_offset - (s32)batch->vtx_offset;
            tri_count = (s32)batch[1].tri_offset - (s32)batch->tri_offset;
            vtx_phys = (u32)vtx_buf_word + ((u32)(s32)batch->vtx_offset * 10U) + JFG_SHADOW_KSEG0_OFFSET;
            tri_phys = (u32)tri_buf_word + ((u32)(s32)batch->tri_offset * 16U) + JFG_SHADOW_KSEG0_OFFSET;

            dl = jfgGfxCursorFromWord(gEngineStateVar_109);
            dl->word0 = JFG_SHADOW_GFX_VTX_CMD(vtx_count, vtx_phys);
            dl->word1 = vtx_phys;
            dl++;
            dl->word0 = JFG_SHADOW_GFX_TRI_CMD(tri_count);
            dl->word1 = tri_phys;
            dl++;
            gEngineStateVar_109 = jfgGfxWordFromCursor(dl);

            batch++;
        }

        dl = jfgGfxCursorFromWord(gEngineStateVar_109);
        dl->word0 = JFG_SHADOW_GFX_SETPRIMCOLOR;
        dl->word1 = JFG_SHADOW_GFX_END_ALPHA;
        dl++;
        gEngineStateVar_109 = jfgGfxWordFromCursor(dl);
    }
}

void trackSetFog(s32 slot_idx, s16 near_dist, s16 far_dist, s16 depth, u8 r, u8 g, u8 b, s8 flags) {
    JfgFogSlot *fog;
    s16 min_near;

    if (far_dist < near_dist) {
        s16 swap_dist = near_dist;
        near_dist = far_dist;
        far_dist = swap_dist;
    }

    if (far_dist >= (JFG_FOG_MAX_FAR_DIST + 1)) {
        far_dist = JFG_FOG_MAX_FAR_DIST;
    }

    min_near = (s16)(far_dist - JFG_FOG_MIN_SPAN);
    if (near_dist >= min_near) {
        near_dist = min_near;
    }

    fog = jfgGetFogSlot(slot_idx);
    fog->dnear_fp16 = 0;
    fog->dfar_fp16 = 0;
    fog->dr_fp16 = 0;
    fog->dg_fp16 = 0;
    fog->db_fp16 = 0;
    fog->r_fp16 = (s32)r << 16;
    fog->g_fp16 = (s32)g << 16;
    fog->b_fp16 = (s32)b << 16;
    fog->near_fp16 = (s32)near_dist << 16;
    fog->far_fp16 = (s32)far_dist << 16;
    fog->cur_near_fp16 = (s32)near_dist << 16;
    fog->depth_fp16 = (s32)depth << 16;
    fog->target_near = near_dist;
    fog->target_far = far_dist;
    fog->ddepth_fp16 = 0;
    fog->fade_timer = 0;
    fog->target_r = r;
    fog->target_g = g;
    fog->target_b = b;
    fog->flags = flags;
}
