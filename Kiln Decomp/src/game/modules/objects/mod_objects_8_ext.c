/* Model collision/hit-mesh adjacency builder and edge-matching helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b33.h"

static s32 jfgHitVerticesEqual(const JfgModHitVertex *vtx_a, const JfgModHitVertex *vtx_b) {
    return (vtx_a->x == vtx_b->x) && (vtx_a->y == vtx_b->y) && (vtx_a->z == vtx_b->z);
}

void modphitinit_step_3(BytePtr *model_inst_raw, OpaquePtr model_def_raw, s16 *hit_data_raw) {
    JfgModHitModelDef *model_def = model_def_raw;
    JfgModHitData *hit_data = jfgModHitDataFromArg(hit_data_raw);
    JfgModHitTri *tris = model_def->tris;
    JfgModHitBatch *batches = model_def->batches;
    JfgModHitVertex *base_verts = model_def->base_vertices;
    s32 total_links = 0;
    s32 primary_count;
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < (s32)model_def->batch_count; batch_idx++) {
        s32 tri_start = (s32)batches[batch_idx].tri_start;
        s32 tri_end = (s32)batches[batch_idx + 1].tri_start;
        s32 vtx_base = (s32)batches[batch_idx].vtx_base;
        s32 tri_idx;

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            JfgModHitTri *tri = &tris[tri_idx];
            JfgModHitPoly *poly;
            s32 edge;

            if ((tri->flags & JFG_MODHIT_TRI_FLAG_DISABLED) != 0U) {
                continue;
            }

            poly = &hit_data->polys[tri_idx];
            poly->tri_id = (s16)tri_idx;
            hit_data->tri_edge_flags[tri_idx] = 0U;

            for (edge = 0; edge < 3; edge++) {
                s32 next_edge = (edge + 1 < 3) ? (edge + 1) : 0;
                s32 out_batch = 0;
                s32 out_edge = 0;
                s16 adj_tri = modphitinit_step_4(
                    model_inst_raw,
                    model_def_raw,
                    tri_idx,
                    (s32)tri->v_idx[edge] + vtx_base,
                    (s32)tri->v_idx[next_edge] + vtx_base,
                    &out_batch,
                    &out_edge
                );

                poly->adj_tris[edge] = (adj_tri != -1) ? (u16)adj_tri : (u16)tri_idx;
            }

            total_links++;
            poly->edge_links[0] = poly->adj_tris[0];
            poly->edge_links[1] = poly->adj_tris[1];
            poly->edge_links[2] = poly->adj_tris[2];
        }
    }

    primary_count = total_links;

    for (batch_idx = 0; batch_idx < (s32)model_def->batch_count; batch_idx++) {
        s32 tri_start = (s32)batches[batch_idx].tri_start;
        s32 tri_end = (s32)batches[batch_idx + 1].tri_start;
        s32 vtx_base = (s32)batches[batch_idx].vtx_base;
        s32 tri_idx;

        if ((batches[batch_idx].flags & JFG_MODHIT_BATCH_SKIP_FLAGS) != 0) {
            continue;
        }

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            JfgModHitTri *tri = &tris[tri_idx];
            JfgModHitPoly *poly;
            u16 self_tri_id;
            s32 edge;

            if ((tri->flags & JFG_MODHIT_TRI_FLAG_DISABLED) != 0U) {
                continue;
            }

            poly = &hit_data->polys[tri_idx];
            self_tri_id = (u16)poly->tri_id;

            for (edge = 0; edge < 3; edge++) {
                s32 next_edge = (edge + 1 < 3) ? (edge + 1) : 0;
                u16 target_tri = poly->edge_links[edge];
                u8 cur_flags;

                if ((s32)target_tri >= primary_count) {
                    continue;
                }

                cur_flags = tri->flags;
                if (((cur_flags & JFG_MODHIT_TRI_FLAG_MATCH_A) != 0U) &&
                    ((tris[target_tri].flags & JFG_MODHIT_TRI_FLAG_MATCH_B) != 0U)) {
                    s32 matched_edge = modphitinit_step_7(
                        model_inst_raw,
                        model_def_raw,
                        (s32)target_tri,
                        &base_verts[(s32)tri->v_idx[edge] + vtx_base],
                        &base_verts[(s32)tri->v_idx[next_edge] + vtx_base]
                    );

                    tri->flags &= (u8)~JFG_MODHIT_TRI_FLAG_MATCH_A;
                    hit_data->tri_edge_flags[target_tri] |=
                        (u8)(1U << (matched_edge + JFG_MODHIT_EDGE_FLAG_BASE_BIT));
                } else if (((cur_flags & JFG_MODHIT_TRI_FLAG_MATCH_B) != 0U) &&
                           ((tris[target_tri].flags & JFG_MODHIT_TRI_FLAG_MATCH_A) != 0U)) {
                    tris[target_tri].flags &= (u8)~JFG_MODHIT_TRI_FLAG_MATCH_A;
                    hit_data->tri_edge_flags[tri_idx] |=
                        (u8)(1U << (edge + JFG_MODHIT_EDGE_FLAG_BASE_BIT));
                }

                if (target_tri != self_tri_id) {
                    JfgModHitPoly *adj_poly = &hit_data->polys[target_tri];
                    s32 link_idx;

                    for (link_idx = 0; link_idx < 3; link_idx++) {
                        if (adj_poly->edge_links[link_idx] == self_tri_id) {
                            adj_poly->edge_links[link_idx] =
                                (u16)((u32)total_links | JFG_MODHIT_EDGE_LINK_SHARED);
                        }
                    }
                }

                poly->edge_links[edge] = (u16)total_links;
                total_links++;
            }
        }
    }

    hit_data->primary_edge_count = (s16)primary_count;
    hit_data->extra_edge_count = (s16)(total_links - primary_count);
}

s16 modphitinit_step_4(
    BytePtr *model_inst_raw,
    OpaquePtr model_def_raw,
    s32 skip_tri_idx,
    s32 edge_vtx_a,
    s32 edge_vtx_b,
    s32 *out_batch_idx,
    s32 *out_edge_idx
) {
    JfgModHitModelInst *model_inst = jfgModHitModelInstFromArg(model_inst_raw);
    JfgModHitModelDef *model_def = model_def_raw;
    JfgModHitTri *tris = model_def->tris;
    JfgModHitBatch *batches = model_def->batches;
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < (s32)model_def->batch_count; batch_idx++) {
        s32 tri_start = (s32)batches[batch_idx].tri_start;
        s32 tri_end = (s32)batches[batch_idx + 1].tri_start;
        s32 vtx_base = (s32)batches[batch_idx].vtx_base;
        s32 tri_idx;

        if ((batches[batch_idx].flags & JFG_MODHIT_BATCH_SKIP_FLAGS) != 0) {
            continue;
        }

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            JfgModHitTri *tri = &tris[tri_idx];
            s32 edge;

            if (((tri->flags & JFG_MODHIT_TRI_FLAG_DISABLED) != 0U) || (tri_idx == skip_tri_idx)) {
                continue;
            }

            for (edge = 0; edge < 3; edge++) {
                s32 next_edge = (edge + 1 < 3) ? (edge + 1) : 0;

                if (jfgModHitMatchEdge(
                        model_inst->vertices_word,
                        edge_vtx_a,
                        edge_vtx_b,
                        (s32)tri->v_idx[edge] + vtx_base,
                        (s32)tri->v_idx[next_edge] + vtx_base
                    ) != 0) {
                    *out_edge_idx = edge;
                    *out_batch_idx = batch_idx;
                    return (s16)tri_idx;
                }
            }
        }
    }

    return -1;
}

s32 modphitinit_step_5(s32 verts_word, s32 edge_a0, s32 edge_a1, s32 edge_b0, s32 edge_b1) {
    const JfgModHitVertex *verts = jfgModHitVertsFromWord(verts_word);
    const JfgModHitVertex *va0;
    const JfgModHitVertex *va1;
    const JfgModHitVertex *vb0;
    const JfgModHitVertex *vb1;

    if (((edge_a0 == edge_b0) && (edge_a1 == edge_b1)) ||
        ((edge_a0 == edge_b1) && (edge_a1 == edge_b0))) {
        return JFG_MODHIT_VERTICES_EXACT;
    }

    va0 = &verts[edge_a0];
    va1 = &verts[edge_a1];
    vb0 = &verts[edge_b0];
    vb1 = &verts[edge_b1];

    if (jfgHitVerticesEqual(va0, vb0) != 0) {
        return (jfgHitVerticesEqual(va1, vb1) != 0) ? JFG_MODHIT_VERTICES_COINCIDENT : 0;
    }

    if ((jfgHitVerticesEqual(va0, vb1) != 0) && (jfgHitVerticesEqual(va1, vb0) != 0)) {
        return JFG_MODHIT_VERTICES_COINCIDENT;
    }

    return 0;
}
