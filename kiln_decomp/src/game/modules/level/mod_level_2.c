/* Jet Force Gemini level BSP builder: selects split planes, partitions region edges, and builds BSP trees. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b06.h"

#define BSP_MAX_SPLIT_CANDIDATES 32
#define BSP_MAX_INITIAL_SPLITS   0x0FFFFFFF
#define BSP_EDGE_POOL_BYTES      0xF000
#define BSP_NODE_POOL_BYTES      0x2800
#define BSP_CAND_POOL_BYTES      0x2800
#define BSP_TEST_OFFSET_DIST     100.0f
#define BSP_REGION_FLAG_INCLUDE  0x01U
#define BSP_REGION_FLAG_EXCLUDE  0x12U

s32 createbspfromregion_step_5(s32 point_x, s32 point_y) {
    s32 split_x1 = gMod142_createbspfromregion_bss_8;
    s32 split_y1 = gMod142_createbspfromregion_bss_9;
    s32 split_x2 = gMod142_createbspfromregion_bss_10;
    s32 split_y2 = gMod142_createbspfromregion_bss_11;
    s32 cross_abs = createbspfromregion_step_4(
        ((split_y2 - split_y1) * (point_x - split_x1)) -
        ((point_y - split_y1) * (split_x2 - split_x1)));
    s32 dx_abs = createbspfromregion_step_4(split_x2 - split_x1);
    s32 dy_abs = createbspfromregion_step_4(split_y2 - split_y1);

    return cross_abs < createbspfromregion_step_3(dx_abs, dy_abs);
}

void createbspfromregion_step_6(f32 x1, f32 y1, f32 x2, f32 y2, f32 *out_x, f32 *out_y) {
    f32 edge_slope = 0.0f;
    f32 edge_intercept = 0.0f;

    if (x1 == x2) {
        *out_x = 0.0f;
        *out_y = 0.0f;
        return;
    }

    edge_slope = (y2 - y1) / (x2 - x1);
    edge_intercept = y1 - (edge_slope * x1);
    *out_x = (bspGetSplitIntercept() - edge_intercept) / (edge_slope - bspGetSplitSlope());
    *out_y = (*out_x * edge_slope) + edge_intercept;
}

OpaquePtr createbspfromregion_step_7(OpaquePtr node_raw) {
    JfgBspTempNode *node = node_raw;
    JfgBspEdge *edges = gMod142_createbspfromregion_bss_1;
    JfgBspSplitCandidate *candidates = gMod142_createbspfromregion_bss_3;
    u16 edge_count = node->edge_count;
    u16 edge_start = node->edge_start;
    s32 min_balance_diff = 0x7FFFFFFF;
    u16 outer_idx = 0;

    gMod142_createbspfromregion_bss_6 = 0;

    for (outer_idx = 0; outer_idx < edge_count; outer_idx++) {
        JfgBspEdge *cand_edge = &edges[edge_start + outer_idx];

        if (cand_edge->x2 != cand_edge->x1) {
            f32 slope = (cand_edge->y2 - cand_edge->y1) / (cand_edge->x2 - cand_edge->x1);
            f32 intercept = cand_edge->y1 - (slope * cand_edge->x1);
            s16 above_count = 0;
            s16 below_count = 0;
            s16 split_count = 0;
            s32 balance_diff = 0;
            u16 inner_idx = 0;

            bspSetSplitSlope(slope);
            bspSetSplitIntercept(intercept);

            for (inner_idx = 0; inner_idx < edge_count; inner_idx++) {
                if (inner_idx != outer_idx) {
                    JfgBspEdge *test_edge = &edges[edge_start + inner_idx];
                    s32 side_start = (test_edge->y1 < ((slope * test_edge->x1) + intercept)) ? 1 : 0;
                    s32 side_end = (test_edge->y2 < ((slope * test_edge->x2) + intercept)) ? 1 : 0;

                    if ((test_edge->x2 == cand_edge->x1) && (test_edge->y2 == cand_edge->y1)) {
                        side_end = side_start;
                    }
                    if ((test_edge->x1 == cand_edge->x2) && (test_edge->y1 == cand_edge->y2)) {
                        side_start = side_end;
                    }

                    if (side_start != side_end) {
                        split_count++;
                    } else if (side_start != 0) {
                        below_count++;
                    } else {
                        above_count++;
                    }
                }
            }

            balance_diff = below_count - above_count;
            if (balance_diff < 0) {
                balance_diff = -balance_diff;
            }
            if (balance_diff < min_balance_diff) {
                gMod142_createbspfromregion_bss_6 = 0;
                min_balance_diff = balance_diff;
            }
            if (balance_diff <= min_balance_diff) {
                s32 cand_idx = gMod142_createbspfromregion_bss_6;
                candidates[cand_idx].slope = slope;
                candidates[cand_idx].intercept = intercept;
                candidates[cand_idx].edge_idx = (s32)(cand_edge - edges);
                candidates[cand_idx].above_count = above_count;
                candidates[cand_idx].below_count = below_count;
                candidates[cand_idx].split_count = (u16)split_count;
                if (cand_idx < BSP_MAX_SPLIT_CANDIDATES) {
                    gMod142_createbspfromregion_bss_6 = cand_idx + 1;
                }
            }
        }
    }

    if (gMod142_createbspfromregion_bss_6 > 0) {
        s32 cand_idx = 0;
        for (cand_idx = gMod142_createbspfromregion_bss_6 - 1; cand_idx >= 0; cand_idx--) {
            if ((s32)candidates[cand_idx].split_count < BSP_MAX_INITIAL_SPLITS) {
                gMod142_createbspfromregion_bss_7 = cand_idx;
            }
        }
    }

    {
        JfgBspSplitCandidate *best = &candidates[gMod142_createbspfromregion_bss_7];
        JfgBspEdge *best_edge = NULL;

        bspSetSplitSlope(best->slope);
        node->slope = best->slope;
        bspSetSplitIntercept(best->intercept);
        node->intercept = best->intercept;
        gMod142_createbspfromregion_bss_7 = best->edge_idx;

        best_edge = &edges[best->edge_idx];
        gMod142_createbspfromregion_bss_8 = (s32)best_edge->x1;
        gMod142_createbspfromregion_bss_9 = (s32)best_edge->y1;
        gMod142_createbspfromregion_bss_10 = (s32)best_edge->x2;
        gMod142_createbspfromregion_bss_11 = (s32)best_edge->y2;
    }

    return NULL;
}

u16 createbspfromregion_step_8(OpaquePtr src_node_raw, OpaquePtr dst_node_raw, s32 target_side) {
    JfgBspTempNode *src_node = src_node_raw;
    JfgBspTempNode *dst_node = dst_node_raw;
    JfgBspEdge *edges = gMod142_createbspfromregion_bss_1;
    u16 edge_count = src_node->edge_count;
    u16 edge_start = src_node->edge_start;
    f32 split_slope = bspGetSplitSlope();
    f32 split_intercept = bspGetSplitIntercept();
    u16 idx = 0;

    dst_node->edge_start = (u16)gMod142_createbspfromregion_bss_4;

    for (idx = 0; idx < edge_count; idx++) {
        JfgBspEdge *edge = &edges[edge_start + idx];
        s32 side_start = (edge->y1 < ((split_slope * edge->x1) + split_intercept)) ? 1 : 0;
        s32 side_end = (edge->y2 < ((split_slope * edge->x2) + split_intercept)) ? 1 : 0;

        if (createbspfromregion_step_5((s32)edge->x1, (s32)edge->y1) != 0) {
            side_start = side_end;
        }
        if (createbspfromregion_step_5((s32)edge->x2, (s32)edge->y2) != 0) {
            side_end = side_start;
        }

        if (gMod142_createbspfromregion_bss_7 == (s32)(edge - edges)) {
            s32 edge_angle = Arctanf(edge->y2 - edge->y1, edge->x2 - edge->x1);
            s16 neg_angle = (s16)(-edge_angle);
            f32 sample_x = (Sinf((u32)(s32)neg_angle) * BSP_TEST_OFFSET_DIST) + edge->x1;
            f32 sample_y = (Cosf((s32)neg_angle) * BSP_TEST_OFFSET_DIST) + edge->y1;
            s32 sample_side = (sample_y < ((split_slope * sample_x) + split_intercept)) ? 1 : 0;

            if (target_side == sample_side) {
                createbspfromregion_step_2(edge->x1, edge->y1, edge->x2, edge->y2, edge->vertex_idx, edge->region_idx);
            }
        } else if (side_start != side_end) {
            f32 split_x = 0.0f;
            f32 split_y = 0.0f;

            createbspfromregion_step_6(edge->x1, edge->y1, edge->x2, edge->y2, &split_x, &split_y);
            if (side_start == target_side) {
                createbspfromregion_step_2(edge->x1, edge->y1, split_x, split_y, edge->vertex_idx, edge->region_idx);
            } else {
                createbspfromregion_step_2(split_x, split_y, edge->x2, edge->y2, edge->vertex_idx, edge->region_idx);
            }
        } else if (side_start == target_side) {
            createbspfromregion_step_2(edge->x1, edge->y1, edge->x2, edge->y2, edge->vertex_idx, edge->region_idx);
        }
    }

    dst_node->edge_count = (u16)(gMod142_createbspfromregion_bss_4 - dst_node->edge_start);
    return 0;
}

void createbspfromregion_step_9(OpaquePtr parent_raw, OpaquePtr node_raw) {
    JfgBspTempNode *parent = parent_raw;
    JfgBspTempNode *node = node_raw;
    JfgBspTempNode *scratch_nodes = gMod142_createbspfromregion_bss_2;

    while (createbspfromregion_step_1(node) == 0) {
        createbspfromregion_step_7(node);
        if ((parent != NULL) && (node->slope == parent->slope) && (node->intercept == parent->intercept)) {
            break;
        }

        node->left = &scratch_nodes[gMod142_createbspfromregion_bss_5];
        gMod142_createbspfromregion_bss_5++;
        createbspfromregion_step_8(node, node->left, 1);

        node->right = &scratch_nodes[gMod142_createbspfromregion_bss_5];
        gMod142_createbspfromregion_bss_5++;
        createbspfromregion_step_8(node, node->right, 0);

        createbspfromregion_step_9(node, node->left);
        parent = node;
        node = node->right;
    }
}

static void bspEmitRegionEdges(JfgLevelRegion *region, u8 region_idx) {
    JfgRegionVertex *verts = region->vertices;
    s32 num_verts = region->num_vertices;
    s32 i = 0;

    for (i = 0; i < num_verts; i++) {
        s32 next_i = (i + 1 < num_verts) ? (i + 1) : 0;
        createbspfromregion_step_2(
            (f32)verts[i].x,
            (f32)verts[i].y,
            (f32)verts[next_i].x,
            (f32)verts[next_i].y,
            (u8)i,
            region_idx);
    }
}

void CreateBSP(OpaquePtr region_raw, s32 include_children) {
    JfgLevelRegion *region = region_raw;
    s32 region_idx = bspGetRegionIndex(region);
    JfgBspTempNode *scratch_nodes = NULL;
    JfgBspTempNode *root_node = NULL;
    JfgBspEdge *scratch_edges = NULL;
    JfgBspNode *out_nodes = NULL;
    JfgBspEdge *out_edges = NULL;
    JfgBspEdge *out_edge_cursor = NULL;
    s32 num_nodes = 0;
    s32 num_edges = 0;
    s32 node_idx = 0;
    s32 used_edges = 0;
    s32 saved_delay = 0;

    runlinkSetDestructTimer(gMod142_createbspfromregion_data_1, 2, 2);

    gMod142_createbspfromregion_bss_1 = mmAlloc(BSP_EDGE_POOL_BYTES, -1);
    gMod142_createbspfromregion_bss_2 = mmAlloc(BSP_NODE_POOL_BYTES, -1);
    gMod142_createbspfromregion_bss_3 = mmAlloc(BSP_CAND_POOL_BYTES, -1);
    memset(gMod142_createbspfromregion_bss_1, 0, BSP_EDGE_POOL_BYTES);
    memset(gMod142_createbspfromregion_bss_2, 0, BSP_NODE_POOL_BYTES);
    memset(gMod142_createbspfromregion_bss_3, 0, BSP_CAND_POOL_BYTES);

    gMod142_createbspfromregion_bss_4 = 0;
    gMod142_createbspfromregion_bss_5 = 1;

    scratch_nodes = gMod142_createbspfromregion_bss_2;
    root_node = scratch_nodes;

    bspEmitRegionEdges(region, (u8)(region_idx & 0xFF));
    root_node->edge_count = (u16)gMod142_createbspfromregion_bss_4;

    if (include_children != 0) {
        JfgLevelRegion *child = region->next;
        while (child != NULL) {
            if (((child->flags & BSP_REGION_FLAG_INCLUDE) != 0U) &&
                ((region->flags & BSP_REGION_FLAG_EXCLUDE) == 0U)) {
                s32 child_idx = bspGetRegionIndex(child);
                bspEmitRegionEdges(child, (u8)(child_idx & 0xFF));
                root_node->edge_count = (u16)gMod142_createbspfromregion_bss_4;
            }
            child = child->next;
        }
    }

    createbspfromregion_step_9(NULL, root_node);

    num_nodes = gMod142_createbspfromregion_bss_5;
    num_edges = gMod142_createbspfromregion_bss_4;
    out_nodes = mmAlloc((s32)((num_nodes * (s32)sizeof(JfgBspNode)) + (num_edges * (s32)sizeof(JfgBspEdge))), -1);
    region->bsp_nodes = out_nodes;
    out_edges = bspNodesEndEdgePtr(out_nodes, num_nodes);
    region->bsp_edges = out_edges;
    out_edge_cursor = out_edges;
    scratch_edges = gMod142_createbspfromregion_bss_1;

    for (node_idx = 0; node_idx < num_nodes; node_idx++) {
        JfgBspTempNode *src_node = &scratch_nodes[node_idx];
        JfgBspNode *dst_node = &out_nodes[node_idx];

        if (src_node->right != NULL) {
            dst_node->u.branch.left = &out_nodes[src_node->left - scratch_nodes];
            dst_node->u.branch.right = &out_nodes[src_node->right - scratch_nodes];
            dst_node->slope = src_node->slope;
            dst_node->intercept = src_node->intercept;
            dst_node->is_leaf = 0;
        } else {
            u16 leaf_edge_idx = 0;
            JfgBspEdge *src_edge = &scratch_edges[src_node->edge_start];

            dst_node->u.leaf.edge_start = (s16)(out_edge_cursor - out_edges);
            dst_node->u.leaf.edge_count = src_node->edge_count;
            dst_node->is_leaf = 1;

            for (leaf_edge_idx = 0; leaf_edge_idx < src_node->edge_count; leaf_edge_idx++) {
                out_edge_cursor->x1 = src_edge->x1;
                out_edge_cursor->y1 = src_edge->y1;
                out_edge_cursor->x2 = src_edge->x2;
                out_edge_cursor->y2 = src_edge->y2;
                out_edge_cursor->vertex_idx = src_edge->vertex_idx;
                out_edge_cursor->region_idx = src_edge->region_idx;
                out_edge_cursor++;
                src_edge++;
            }
        }
    }

    used_edges = (s32)(out_edge_cursor - out_edges);
    saved_delay = mmGetDelay();
    mmSetDelay(0);
    /* TODO: binary passes region->bsp_nodes in $a0; game_api.h types mmFree(void). */
    mmFree();
    mmSetDelay(saved_delay);

    bspShrinkAlloc(
        region->bsp_nodes,
        (s32)((num_nodes * (s32)sizeof(JfgBspNode)) + (used_edges * (s32)sizeof(JfgBspEdge))));

    saved_delay = mmGetDelay();
    mmSetDelay(0);
    /* TODO: binary passes bss_1, bss_2, bss_3 in $a0; game_api.h types mmFree(void). */
    mmFree();
    mmFree();
    mmFree();
    mmSetDelay(saved_delay);
}

void CreateBSPFromRegion(void) {
    /* TODO: binary forwards region in $a0 to CreateBSP(region, 1); game_api.h types CreateBSPFromRegion(void). */
    CreateBSP(NULL, 1);
}
