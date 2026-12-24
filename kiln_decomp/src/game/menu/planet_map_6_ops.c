/* Vertical ground height ray-column queries against active collidable object meshes. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b06.h"

static s32 hitCollectHeightCandidates(
    f32 x,
    f32 z,
    JfgHitColObj **candidates,
    s32 max_candidates
) {
    JfgHitColObj **col_objs = hitGetColObjectList();
    s32 obj_count = gEngineStateVar_581;
    s32 cand_count = 0;
    s32 i = 0;

    for (i = 0; i < obj_count; i++) {
        JfgHitColObj *obj = col_objs[i];
        JfgHitObjState *state = NULL;

        if ((obj->hitbox->flags_0A & JFG_HIT_BOX_ACTIVE_FLAG) == 0U) {
            continue;
        }

        state = obj->state;
        if ((state->bounds.min.x <= x) && (x <= state->bounds.max.x) &&
            (state->bounds.min.z <= z) && (z <= state->bounds.max.z)) {
            candidates[cand_count] = obj;
            cand_count += 1;
            if (cand_count >= max_candidates) {
                break;
            }
        }
    }

    return cand_count;
}

static s32 hitPointInTriXZ(
    f32 x,
    f32 z,
    const Vec3f *v0,
    const Vec3f *v1,
    const Vec3f *v2
) {
    s32 side_12 = (((v2->x - v1->x) * (z - v1->z)) <= ((v2->z - v1->z) * (x - v1->x))) ? 1 : 0;
    s32 side_01 = (((v1->x - v0->x) * (z - v0->z)) <= ((v1->z - v0->z) * (x - v0->x))) ? 1 : 0;
    s32 side_20 = 0;

    if (side_01 != side_12) {
        return 0;
    }

    side_20 = (((v0->x - v2->x) * (z - v2->z)) <= ((v0->z - v2->z) * (x - v2->x))) ? 1 : 0;
    return (side_12 == side_20) ? 1 : 0;
}

static void hitSortHeightTable(s32 hit_count) {
    JfgHeightHit *height_hits = hitGetHeightBuffer();
    JfgHeightHit **height_ptrs = hitGetHeightPtrTable();
    s32 last_idx = hit_count - 1;
    s32 sorted = 0;
    s32 i = 0;

    for (i = 0; i < hit_count; i++) {
        height_ptrs[i] = &height_hits[i];
    }

    if (last_idx <= 0) {
        return;
    }

    while (sorted == 0) {
        sorted = 1;
        for (i = 0; i < last_idx; i++) {
            if (height_ptrs[i]->y < height_ptrs[i + 1]->y) {
                JfgHeightHit *swap_hit = height_ptrs[i];
                height_ptrs[i] = height_ptrs[i + 1];
                height_ptrs[i + 1] = swap_hit;
                sorted = 0;
            }
        }
    }
}

s32 hitGetHeights(f32 x, f32 z, s32 mask, BytePtr *out_hits) {
    JfgHitColObj *candidates[JFG_HIT_MAX_CANDIDATES];
    JfgHeightHit *height_hits = hitGetHeightBuffer();
    s32 cand_count = 0;
    s32 hit_count = 0;
    s32 cand_idx = 0;

    *out_hits = NULL;
    cand_count = hitCollectHeightCandidates(x, z, candidates, JFG_HIT_MAX_CANDIDATES);
    if (cand_count == 0) {
        return 0;
    }

    mask |= JFG_HIT_HEIGHT_MASK_BITS;

    for (cand_idx = 0; (cand_idx < cand_count) && (hit_count < JFG_HIT_MAX_HEIGHT_HITS); cand_idx++) {
        JfgHitColObj *obj = candidates[cand_idx];
        JfgHitObjState *state = obj->state;
        Wave3bMenuRenderJfgHitModelInst *model_inst = obj->models[state->model_slot_idx];
        Wave3bMenuRenderJfgHitModelDef *model_def = model_inst->model_def;
        JfgHitCollisionData *col_data = (model_inst->col_override != NULL)
            ? model_inst->col_override
            : model_def->col_data;
        Mtx44 *inv_mtx = &state->inv_matrices[state->active_mtx_idx];
        Mtx44 *fwd_mtx = &state->fwd_matrices[state->active_mtx_idx];
        f32 obj_scale = obj->scale;
        s32 batch_idx = 0;

        for (batch_idx = 0; (batch_idx < model_def->num_batches) && (hit_count < JFG_HIT_MAX_HEIGHT_HITS); batch_idx++) {
            const JfgHitModelBatch *batch = &model_def->batches[batch_idx];
            s32 tri_idx = batch->tri_start;
            s32 tri_end = batch[1].tri_start;

            if ((batch->flags & mask) != 0) {
                continue;
            }

            for (; (tri_idx < tri_end) && (hit_count < JFG_HIT_MAX_HEIGHT_HITS); tri_idx++) {
                const JfgHitTriPlaneInfo *tri_plane = &col_data->tri_planes[tri_idx];
                Vec4f xform_plane = {0.0f, 0.0f, 0.0f, 0.0f};
                const JfgHitModelTri *tri = NULL;
                const JfgHitVertex *vtx0 = NULL;
                const JfgHitVertex *vtx1 = NULL;
                const JfgHitVertex *vtx2 = NULL;
                Vec3f p0 = {0.0f, 0.0f, 0.0f};
                Vec3f p1 = {0.0f, 0.0f, 0.0f};
                Vec3f p2 = {0.0f, 0.0f, 0.0f};
                f32 nx = 0.0f;
                f32 ny = 0.0f;
                f32 nz = 0.0f;
                f32 plane_d = 0.0f;

                matrixTransposeVectorMultiply(
                    inv_mtx,
                    &col_data->planes[tri_plane->plane_idx],
                    &xform_plane
                );
                if (xform_plane.y <= 0.0f) {
                    continue;
                }

                tri = &model_def->triangles[tri_idx];
                nx = xform_plane.x * obj_scale;
                ny = xform_plane.y * obj_scale;
                nz = xform_plane.z * obj_scale;
                plane_d = xform_plane.w * obj_scale;

                vtx0 = &model_inst->vertices[batch->vtx_start + tri->vtx_idx[0]];
                vtx1 = &model_inst->vertices[batch->vtx_start + tri->vtx_idx[1]];
                vtx2 = &model_inst->vertices[batch->vtx_start + tri->vtx_idx[2]];

                mathMtxXFMF(fwd_mtx, (f32)vtx0->x, (f32)vtx0->y, (f32)vtx0->z, &p0.x, &p0.y, &p0.z);
                mathMtxXFMF(fwd_mtx, (f32)vtx1->x, (f32)vtx1->y, (f32)vtx1->z, &p1.x, &p1.y, &p1.z);
                mathMtxXFMF(fwd_mtx, (f32)vtx2->x, (f32)vtx2->y, (f32)vtx2->z, &p2.x, &p2.y, &p2.z);

                if (hitPointInTriXZ(x, z, &p0, &p1, &p2) != 0) {
                    JfgHeightHit *hit = &height_hits[hit_count];
                    hit->normal.x = nx;
                    hit->normal.y = ny;
                    hit->normal.z = nz;
                    hit->obj = obj;
                    hit->y = -(((nx * x) + (nz * z) + plane_d) / ny);
                    hit_count += 1;
                }
            }
        }
    }

    hitSortHeightTable(hit_count);
    *out_hits = hitGetHeightPtrTableRaw();
    return hit_count;
}
