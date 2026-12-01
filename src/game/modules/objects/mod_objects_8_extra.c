/* Computes 8x8x8 spatial grid bitmasks for each model collision triangle. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b34.h"

static u32 phitCalcAxisGridMask(s16 tri_min, s16 tri_max, s16 box_min, s16 box_max, u32 start_bit) {
    s16 step = (s16)(((box_max - box_min) >> 3) + 1);
    s16 cell_min = box_min;
    s16 cell_max = (s16)(box_min + step);
    u32 mask = 0U;
    u32 bit = start_bit;
    s16 cell_idx;

    for (cell_idx = 0; cell_idx < JFG_PHIT_GRID_CELLS_PER_AXIS; cell_idx++) {
        if ((cell_max >= tri_min) && (tri_max >= cell_min)) {
            mask |= bit;
        }
        cell_min = (s16)(cell_min + step);
        cell_max = (s16)(cell_max + step);
        bit <<= 1;
    }

    return mask;
}

void modphitinit_step_6(BytePtr *model_part_raw, OpaquePtr model_raw, s16 *phit_raw) {
    JfgPhitModelPart *model_part = jfgB34PhitModelPartFromRaw(model_part_raw);
    JfgPhitModelData *model = model_raw;
    JfgPhitHeader *phit = jfgB34PhitHeaderFromS16(phit_raw);
    s32 batch_idx;

    for (batch_idx = 0; batch_idx < model->num_batches; batch_idx++) {
        JfgPhitModelBatch *batch = &model->batches[batch_idx];
        s16 tri_start = batch->tri_start;
        s16 base_vtx = batch->base_vtx_idx;
        s32 tri_end = model->batches[batch_idx + 1].tri_start;
        s32 tri_idx;

        if ((batch->flags & JFG_PHIT_BATCH_SKIP_MASK) != 0) {
            tri_end = tri_start - 1;
        }

        for (tri_idx = tri_start; tri_idx < tri_end; tri_idx++) {
            JfgPhitModelTri *tri = &model->tris[tri_idx];

            if ((tri->flags & JFG_PHIT_TRI_FLAG_SKIP) != 0) {
                phit->tri_grid_masks[tri_idx] = 0U;
            } else {
                s16 max_x = (s16)(-JFG_PHIT_BBOX_INIT_EXTENT);
                s16 max_y = (s16)(-JFG_PHIT_BBOX_INIT_EXTENT);
                s16 max_z = (s16)(-JFG_PHIT_BBOX_INIT_EXTENT);
                s16 min_x = (s16)JFG_PHIT_BBOX_INIT_EXTENT;
                s16 min_y = (s16)JFG_PHIT_BBOX_INIT_EXTENT;
                s16 min_z = (s16)JFG_PHIT_BBOX_INIT_EXTENT;
                u32 grid_mask = 0U;
                s32 v_slot;

                for (v_slot = 0; v_slot < 3; v_slot++) {
                    JfgPhitModelVtx *vtx = &model_part->verts[tri->vtx_indices[v_slot] + base_vtx];

                    if (vtx->x > max_x) {
                        max_x = vtx->x;
                    }
                    if (vtx->x < min_x) {
                        min_x = vtx->x;
                    }
                    if (vtx->y > max_y) {
                        max_y = vtx->y;
                    }
                    if (vtx->y < min_y) {
                        min_y = vtx->y;
                    }
                    if (vtx->z > max_z) {
                        max_z = vtx->z;
                    }
                    if (vtx->z < min_z) {
                        min_z = vtx->z;
                    }
                }

                grid_mask |= phitCalcAxisGridMask(min_x, max_x, model_part->bbox_min_x, model_part->bbox_max_x, 1U);
                grid_mask |= phitCalcAxisGridMask(min_z, max_z, model_part->bbox_min_z, model_part->bbox_max_z, 1U << 8);
                grid_mask |= phitCalcAxisGridMask(min_y, max_y, model_part->bbox_min_y, model_part->bbox_max_y, 1U << 16);
                phit->tri_grid_masks[tri_idx] = grid_mask;
            }
        }
    }
}
