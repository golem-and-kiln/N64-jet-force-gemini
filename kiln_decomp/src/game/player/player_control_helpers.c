/* Track polygon height lookup, ledge-crossing detection, and adjacent ledge queries. */

#include "game_api.h"
#include "subsystems/wave4a_player_b07.h"

static void trackSetLedgeEndpoints(
    JfgTrackLedgeInfo *out_ledge,
    const Wave4aPlayerJfgTrackVertexV2 *v0,
    const Wave4aPlayerJfgTrackVertexV2 *v1
) {
    out_ledge->v0.x = (f32)v0->x;
    out_ledge->v0.y = (f32)v0->y;
    out_ledge->v0.z = (f32)v0->z;
    out_ledge->v1.x = (f32)v1->x;
    out_ledge->v1.y = (f32)v1->y;
    out_ledge->v1.z = (f32)v1->z;
}

s32 trackPolyHeight(f32 pos_x, f32 pos_z, f32 *out_y, s32 flags_mask) {
    Wave4aPlayerJfgTrack *cur_track = trackGetGlobalTrack();
    s16 block_list[JFG_TRACK_MAX_BLOCKS_AT_XZ];
    s32 ix = (s32)pos_x;
    s32 iz = (s32)pos_z;
    s32 num_blocks = trackGetBlockList(ix, iz, block_list);
    s32 block_idx;

    *out_y = JFG_TRACK_HEIGHT_MISS;
    if (num_blocks <= 0) {
        return 0;
    }

    for (block_idx = 0; block_idx < num_blocks; block_idx++) {
        s16 block_id = block_list[block_idx];
        u32 xz_mask = trackGetXZCompareMask(
            &cur_track->block_bounds[block_id],
            (s16)ix,
            (s16)iz,
            (s16)ix,
            iz
        );
        const Wave4aPlayerJfgTrackBlockV2 *block = &cur_track->blocks[block_id];
        s32 batch_idx;

        for (batch_idx = 0; batch_idx < block->num_batches; batch_idx++) {
            const Wave4aPlayerJfgTrackBatch *batch = &block->batches[batch_idx];
            s32 batch_flags = batch->flags;
            s16 tri_start;
            s16 tri_end;
            const Wave4aPlayerJfgTrackVertexV2 *vtx_base;
            s32 tri_idx;

            if ((batch_flags & flags_mask) == 0) {
                continue;
            }

            tri_start = batch->tri_start;
            tri_end = block->batches[batch_idx + 1].tri_start;
            vtx_base = &block->vertices[batch->vtx_start];

            for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
                u32 masked = (u32)block->tri_xz_masks[tri_idx] & xz_mask;

                if (((masked >> 16) != 0U) && ((masked & JFG_TRACK_XZ_LO_MASK) != 0U)) {
                    const Wave4aPlayerJfgTrackTriV2 *tri = &block->tris[tri_idx];
                    const Wave4aPlayerJfgTrackVertexV2 *v0 = &vtx_base[tri->vtx_indices[0]];
                    const Wave4aPlayerJfgTrackVertexV2 *v1 = &vtx_base[tri->vtx_indices[1]];
                    const Wave4aPlayerJfgTrackVertexV2 *v2 = &vtx_base[tri->vtx_indices[2]];

                    if (trackMathXZInTri(ix, iz, v0, v1, v2) != 0) {
                        *out_y = (f32)v0->y;
                        return batch_flags;
                    }
                }
            }
        }
    }

    return 0;
}

s32 trackGetLedgeCrossed(OpaquePtr start_pos_raw, OpaquePtr end_pos_raw, OpaquePtr out_ledge_raw) {
    const Vec3f *start_pos = start_pos_raw;
    const Vec3f *end_pos = end_pos_raw;
    JfgTrackLedgeInfo *out_ledge = out_ledge_raw;
    const s32 *polylist_blocks = trackGetPolylistBlocks();
    const s16 *polylist_batches = trackGetPolylistBatches();
    const s16 *polylist_tris = trackGetPolylistTris();
    const Wave4aPlayerJfgTrackBlockV2 *block = NULL;
    Vec3f delta;
    s32 crossing_side = 0;
    s32 poly_idx;

    delta.x = end_pos->x - start_pos->x;
    delta.y = end_pos->y - start_pos->y;
    delta.z = end_pos->z - start_pos->z;

    for (poly_idx = 0; (poly_idx < PLno) && (crossing_side == 0); poly_idx++) {
        s32 entry_word = polylist_blocks[poly_idx];

        if (entry_word > 0) {
            block = trackDecodePolylistBlock(entry_word);
        } else if (block != NULL) {
            s16 batch_idx = polylist_batches[poly_idx];
            s16 tri_idx = polylist_tris[poly_idx];
            const Wave4aPlayerJfgTrackTriV2 *tri = &block->tris[tri_idx];
            const Wave4aPlayerJfgTrackBatch *batch = &block->batches[batch_idx];
            const Wave4aPlayerJfgTrackVertexV2 *vtx_base = &block->vertices[batch->vtx_start];
            u8 ledge_mask = (u8)((u32)block->tri_flags[tri_idx] >> JFG_TRACK_LEDGE_SHIFT);

            if ((ledge_mask & JFG_TRACK_LEDGE_EDGE_MASK) != 0U) {
                s32 edge_idx;

                for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                    s32 next_edge;
                    const Wave4aPlayerJfgTrackVertexV2 *v0_raw;
                    const Wave4aPlayerJfgTrackVertexV2 *v1_raw;
                    f32 v0_x;
                    f32 v0_y;
                    f32 v0_z;
                    f32 v1_x;
                    f32 v1_y;
                    f32 v1_z;
                    f32 edge_x;
                    f32 edge_y;
                    f32 edge_z;
                    f32 up_x = 0.0f;
                    f32 up_y = JFG_TRACK_LEDGE_UP_SCALE;
                    f32 up_z = 0.0f;
                    f32 plane_nx;
                    f32 plane_ny;
                    f32 plane_nz;
                    f32 denom;

                    if ((ledge_mask & (u8)(1U << edge_idx)) == 0U) {
                        continue;
                    }

                    next_edge = edge_idx + 1;
                    if (next_edge >= 3) {
                        next_edge = 0;
                    }

                    v0_raw = &vtx_base[tri->vtx_indices[edge_idx]];
                    v1_raw = &vtx_base[tri->vtx_indices[next_edge]];

                    v0_x = (f32)v0_raw->x;
                    v0_y = (f32)v0_raw->y;
                    v0_z = (f32)v0_raw->z;
                    v1_x = (f32)v1_raw->x;
                    v1_y = (f32)v1_raw->y;
                    v1_z = (f32)v1_raw->z;

                    edge_x = v1_x - v0_x;
                    edge_y = v1_y - v0_y;
                    edge_z = v1_z - v0_z;

                    plane_nx = (up_y * edge_z) - (edge_y * up_z);
                    plane_ny = (up_z * edge_x) - (edge_z * up_x);
                    plane_nz = (up_x * edge_y) - (edge_x * up_y);

                    denom = (plane_nz * delta.z) + ((delta.x * plane_nx) + (delta.y * plane_ny));
                    if (denom != 0.0f) {
                        s32 side = (denom < 0.0f) ? -1 : 1;
                        f32 num = (plane_nz * (v0_z - start_pos->z)) +
                                  ((plane_nx * (v0_x - start_pos->x)) + (plane_ny * (v0_y - start_pos->y)));
                        f32 t_plane = num / denom;

                        if ((t_plane >= 0.0f) && (t_plane <= 1.0f)) {
                            f32 hit_x = (delta.x * t_plane) + start_pos->x;
                            f32 hit_y = (delta.y * t_plane) + start_pos->y;
                            f32 hit_z = (delta.z * t_plane) + start_pos->z;
                            f32 edge_len_sq = (edge_z * edge_z) + ((edge_x * edge_x) + (edge_y * edge_y));
                            f32 proj_dot = (edge_z * (hit_z - v0_z)) +
                                           ((edge_x * (hit_x - v0_x)) + (edge_y * (hit_y - v0_y)));
                            f32 t_edge = proj_dot / edge_len_sq;

                            if ((t_edge >= 0.0f) && (t_edge <= 1.0f)) {
                                u16 plane_idx = block->tri_planes[tri_idx].plane_idx;

                                trackSetLedgeEndpoints(out_ledge, v0_raw, v1_raw);
                                out_ledge->plane_ptr = trackPlaneToWord(&block->planes[plane_idx]);
                                out_ledge->edge_t = t_edge;
                                crossing_side = side;
                            }
                        }
                    }
                }
            }
        }
    }

    return crossing_side;
}

s32 trackGetAdjacentLedge(OpaquePtr ledge_raw, OpaquePtr out_ledge_raw) {
    const JfgTrackLedgeInfo *ledge = ledge_raw;
    JfgTrackLedgeInfo *out_ledge = out_ledge_raw;
    const s32 *polylist_blocks = trackGetPolylistBlocks();
    const s16 *polylist_batches = trackGetPolylistBatches();
    const s16 *polylist_tris = trackGetPolylistTris();
    s32 target_v0_x = (s32)ledge->v0.x;
    s32 target_v0_y = (s32)ledge->v0.y;
    s32 target_v0_z = (s32)ledge->v0.z;
    s32 target_v1_x = (s32)ledge->v1.x;
    s32 target_v1_y = (s32)ledge->v1.y;
    s32 target_v1_z = (s32)ledge->v1.z;
    const Wave4aPlayerJfgTrackBlockV2 *block = NULL;
    s32 found = 0;
    s32 poly_idx;

    for (poly_idx = 0; (poly_idx < PLno) && (found == 0); poly_idx++) {
        s32 entry_word = polylist_blocks[poly_idx];

        if (entry_word > 0) {
            block = trackDecodePolylistBlock(entry_word);
        } else if (block != NULL) {
            s16 batch_idx = polylist_batches[poly_idx];
            s16 tri_idx = polylist_tris[poly_idx];
            const Wave4aPlayerJfgTrackTriV2 *tri = &block->tris[tri_idx];
            const Wave4aPlayerJfgTrackBatch *batch = &block->batches[batch_idx];
            const Wave4aPlayerJfgTrackVertexV2 *vtx_base = &block->vertices[batch->vtx_start];
            u8 ledge_mask = (u8)((u32)block->tri_flags[tri_idx] >> JFG_TRACK_LEDGE_SHIFT);

            if ((ledge_mask & JFG_TRACK_LEDGE_EDGE_MASK) != 0U) {
                s32 edge_idx;

                for (edge_idx = 0; edge_idx < 3; edge_idx++) {
                    s32 next_edge;
                    const Wave4aPlayerJfgTrackVertexV2 *v0_raw;
                    const Wave4aPlayerJfgTrackVertexV2 *v1_raw;
                    s32 matched = 0;

                    if ((ledge_mask & (u8)(1U << edge_idx)) == 0U) {
                        continue;
                    }

                    next_edge = edge_idx + 1;
                    if (next_edge >= 3) {
                        next_edge = 0;
                    }

                    v0_raw = &vtx_base[tri->vtx_indices[edge_idx]];
                    v1_raw = &vtx_base[tri->vtx_indices[next_edge]];

                    if (ledge->edge_t < JFG_TRACK_LEDGE_MIDPOINT_T) {
                        if ((target_v0_x == v1_raw->x) &&
                            (target_v0_y == v1_raw->y) &&
                            (target_v0_z == v1_raw->z)) {
                            matched = 1;
                        }
                    } else {
                        if ((target_v1_x == v0_raw->x) &&
                            (target_v1_y == v0_raw->y) &&
                            (target_v1_z == v0_raw->z)) {
                            matched = 1;
                        }
                    }

                    if (matched != 0) {
                        found = 1;
                        trackSetLedgeEndpoints(out_ledge, v0_raw, v1_raw);
                    }
                }
            }
        }
    }

    return found;
}
