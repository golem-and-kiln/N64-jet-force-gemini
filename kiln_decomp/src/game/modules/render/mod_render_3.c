/* Implements shard cluster physics/cleanup/DL building, BTSB spanner hand positioning, and laser beam initialization. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b11.h"

void shardClusterControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgShardObj *obj = obj_raw;
    Wave5ModsSmallJfgShardClusterState *state = obj->cluster_state;
    JfgShardPiece *piece = state->pieces;
    JfgShardVtx *vtx = state->vtx_buf;
    s32 floor_y = state->floor_y_fp;
    u16 shard_idx;

    for (shard_idx = 0; shard_idx < state->shard_count; shard_idx++) {
        s32 next_vel_y = piece->vel_y_fp - JFG_SHARD_GRAVITY_FP;
        s32 next_y = piece->pos_y_fp + next_vel_y;
        s32 next_z = piece->pos_z_fp + piece->vel_z_fp;
        s32 bounce_vel_y = -(next_vel_y >> 1);
        s32 corner_idx;

        piece->vel_y_fp = next_vel_y;
        piece->pos_x_fp += piece->vel_x_fp;
        piece->pos_y_fp = next_y;
        piece->pos_z_fp = next_z;

        if (next_y < floor_y) {
            piece->pos_y_fp = floor_y;
            piece->vel_y_fp = bounce_vel_y;
            if ((bounce_vel_y == 0) || (((piece->pos_x_fp + next_z) & 1) != 0)) {
                piece->vel_x_fp = 0;
                piece->vel_y_fp = 0;
                piece->vel_z_fp = 0;
            }
        }

        for (corner_idx = 0; corner_idx < 3; corner_idx++) {
            s32 local_idx = 2 - corner_idx;

            vtx[corner_idx].x = (s16)(piece->local_x[local_idx] + (piece->pos_x_fp >> 16));
            vtx[corner_idx].y = (s16)(piece->local_y[local_idx] + (piece->pos_y_fp >> 16));
            vtx[corner_idx].z = (s16)(piece->local_z[local_idx] + (piece->pos_z_fp >> 16));
        }

        vtx += 3;
        piece++;
    }

    if (delta_frames < state->fade_delay) {
        state->fade_delay = (s16)(state->fade_delay - (delta_frames * 2));
        return;
    }

    {
        u8 alpha = obj->alpha;
        s32 alpha_step = delta_frames * 2;

        state->fade_delay = 0;
        if (alpha_step >= (s32)alpha) {
            objFreeObject(obj_raw);
            return;
        }
        obj->alpha = (u8)(alpha - alpha_step);
    }
}

void shardClusterDestroy(OpaquePtr obj_raw) {
    JfgShardObj *obj = obj_raw;
    Wave5ModsSmallJfgShardClusterState *state = obj->cluster_state;

    if (state->vtx_buf != NULL) {
        /* TODO: binary passes state->vtx_buf in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (state->pieces != NULL) {
        /* TODO: binary passes state->pieces in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (state->tris != NULL) {
        /* TODO: binary passes state->tris in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (state->dl_buf != NULL) {
        /* TODO: binary passes state->dl_buf in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
}

static void jfgShardEmitTriBatch(
    BytePtr *dl_cursor,
    const JfgShardVtx *vtx_batch_start,
    const JfgShardTri **tri_dl_cursor,
    s32 vtx_count,
    s32 has_tex
) {
    u32 vtx_seg_addr = jfgShardToSegAddr(vtx_batch_start);
    u32 vtx_count_field = (((u32)vtx_count * 8U) | (vtx_seg_addr & 6U)) & 0xFFU;
    u32 vtx_byte_size = (((u32)vtx_count * (u32)sizeof(JfgShardVtx)) + 8U) & 0xFFFFU;
    s32 tri_count = vtx_count / 3;
    s32 tri_idx;

    jfgShardEmitGfx(
        dl_cursor,
        (vtx_count_field << 16) | JFG_SHARD_DL_OP_VTX | vtx_byte_size,
        vtx_seg_addr
    );

    for (tri_idx = 0; tri_idx < tri_count; tri_idx++) {
        u32 tri_seg_addr = jfgShardToSegAddr(*tri_dl_cursor);
        u32 tri_cmd = (((u32)has_tex & 0xFFU) << 16) | JFG_SHARD_DL_OP_TRI | (u32)sizeof(JfgShardTri);

        jfgShardEmitGfx(dl_cursor, tri_cmd, tri_seg_addr);
        (*tri_dl_cursor)++;
    }
}

void shardclusterdestroy_step_1(
    BytePtr *out_dl_ptr,
    OpaquePtr cluster_obj_raw,
    OpaquePtr source_obj_raw,
    s32 add_flags,
    s32 clear_flags,
    s32 min_part,
    s32 max_part
) {
    JfgShardObj *cluster_obj = cluster_obj_raw;
    JfgShardObj *source_obj = source_obj_raw;
    JfgShardModelInst *model_inst = source_obj->model_insts[source_obj->mesh_idx];
    Wave5ModsSmallJfgShardModel *model = model_inst->model;
    Wave5ModsSmallJfgShardClusterState *state = cluster_obj->cluster_state;
    JfgShardModelPart *part = model->parts;
    JfgShardPiece *piece_cursor = state->pieces;
    JfgShardVtx *vtx_cursor = state->vtx_buf;
    JfgShardVtx *vtx_batch_start = state->vtx_buf;
    JfgShardTri *out_tri_cursor = state->tris;
    const JfgShardTri *tri_dl_cursor = state->tris;
    JfgShardTexAnim *tex_anim_cursor = model->tex_anims;
    JfgShardTexHeader *prev_tex = NULL;
    s32 prev_tex_anim_param = -1;
    s32 render_flags = 0;
    s32 vtx_batch_count = 0;
    s32 clear_flags_mask = ~clear_flags;
    s32 base_model_flags = modelGetModelFlags();
    s32 make_buf_size = 0;
    BytePtr dl_start = jfgShardGetMakeBuffer(&make_buf_size);
    BytePtr dl_cursor = dl_start;
    s32 part_count = model->part_count;
    s32 part_idx;

    texDPInit(&dl_cursor);

    for (part_idx = 0; part_idx < part_count; part_idx++, part++) {
        s32 part_group = (s32)part->bone_indices[0];
        u8 tex_idx;
        JfgShardTexHeader *tex;
        s32 tex_anim_param;
        s32 has_tex;
        s32 tri_count;
        const JfgShardTri *model_tri;
        s32 tri_idx;

        if ((part_group < min_part) || (part_group > max_part)) {
            continue;
        }
        if ((part->flags & JFG_SHARD_PART_HIDDEN_FLAG) != 0) {
            continue;
        }

        tex_idx = part->tex_idx;
        if (tex_idx == JFG_SHARD_TEX_NONE) {
            tex = NULL;
            tex_anim_param = 0;
            has_tex = 0;
        } else {
            tex = model->textures[tex_idx].tex;
            tex_anim_param = (s32)((u32)part->tex_anim_shift << JFG_SHARD_TEX_SHIFT_BITS);
            has_tex = 1;
        }

        render_flags = (render_flags | add_flags | base_model_flags) & clear_flags_mask;

        if ((model->has_tex_anim != 0) && (tex != NULL)) {
            if ((tex != prev_tex) || (tex_anim_param != prev_tex_anim_param)) {
                tex_anim_cursor->base_frame = (s16)tex_anim_param;
                tex_anim_cursor->next_frame = -1;
                tex_anim_cursor->flags_and_tex = (part->flags & ~0xFF) | (s32)tex_idx;

                if ((tex->flags_06 & JFG_SHARD_TEX_ANIM_BIT) != 0) {
                    s16 next_frame = (s16)(tex_anim_param + JFG_SHARD_TEX_ANIM_STEP);

                    tex_anim_cursor->next_frame = next_frame;
                    if (next_frame >= (s32)tex->anim_frame_limit) {
                        tex_anim_cursor->next_frame = (tex->anim_loop != 0)
                            ? 0
                            : (s16)(next_frame - JFG_SHARD_TEX_ANIM_STEP);
                    }
                }
                tex_anim_cursor++;
            }
        }

        prev_tex = tex;
        prev_tex_anim_param = tex_anim_param;
        texDPTextureX(&dl_cursor, tex, render_flags, tex_anim_param);

        tri_count = (s32)(part + 1)->tri_start - (s32)part->tri_start;
        model_tri = &model->tris[part->tri_start];

        for (tri_idx = 0; tri_idx < tri_count; tri_idx++, model_tri++) {
            s32 sum_x = 0;
            s32 sum_y = 0;
            s32 sum_z = 0;
            JfgShardVtx *tri_vtx = vtx_cursor;
            f32 p0x;
            f32 p0y;
            f32 p0z;
            f32 p1x;
            f32 p1y;
            f32 p1z;
            f32 p2x;
            f32 p2y;
            f32 p2z;
            f32 e1x;
            f32 e1y;
            f32 e1z;
            f32 e2x;
            f32 e2y;
            f32 e2z;
            f32 nx;
            f32 ny;
            f32 nz;
            f32 norm_len;
            f32 launch_speed;
            s32 corner_idx;

            for (corner_idx = 0; corner_idx < 3; corner_idx++) {
                u8 local_vtx_idx = model_tri->vtx_idx[corner_idx];
                const JfgShardVtx *src_vtx = &model_inst->vertices[(s32)local_vtx_idx + (s32)part->vtx_base];
                JfgMtxFixed44 *mtx_bank = model_inst->mtx_banks[(s32)model_inst->active_mtx_bank];
                s8 bone_idx;
                f32 xf_x = 0.0f;
                f32 xf_y = 0.0f;
                f32 xf_z = 0.0f;

                if ((s32)local_vtx_idx < (s32)part->vtx_split_0) {
                    bone_idx = part->bone_indices[0];
                } else if ((s32)local_vtx_idx < (s32)part->vtx_split_1) {
                    bone_idx = part->bone_indices[1];
                } else {
                    bone_idx = part->bone_indices[2];
                }

                mathMtxXFMF(&mtx_bank[bone_idx], (f32)src_vtx->x, (f32)src_vtx->y, (f32)src_vtx->z, &xf_x, &xf_y, &xf_z);

                sum_x += (s32)xf_x;
                sum_y += (s32)xf_y;
                sum_z += (s32)xf_z;

                vtx_cursor->x = (s16)(s32)xf_x;
                vtx_cursor->y = (s16)(s32)xf_y;
                vtx_cursor->z = (s16)(s32)xf_z;
                vtx_cursor->r = src_vtx->r;
                vtx_cursor->g = src_vtx->g;
                vtx_cursor->b = src_vtx->b;
                vtx_cursor->a = src_vtx->a;
                vtx_cursor++;
            }

            out_tri_cursor->cmd = JFG_SHARD_TRI_CMD;
            out_tri_cursor->vtx_idx[0] = (u8)vtx_batch_count;
            out_tri_cursor->vtx_idx[1] = (u8)(vtx_batch_count + 1);
            out_tri_cursor->vtx_idx[2] = (u8)(vtx_batch_count + 2);
            for (corner_idx = 0; corner_idx < 6; corner_idx++) {
                out_tri_cursor->uv[corner_idx] = model_tri->uv[corner_idx];
            }
            out_tri_cursor++;
            vtx_batch_count += 3;

            piece_cursor->pos_x_fp = ((s32)((u32)sum_x << 16)) / 3;
            piece_cursor->pos_y_fp = ((s32)((u32)sum_y << 16)) / 3;
            piece_cursor->pos_z_fp = ((s32)((u32)sum_z << 16)) / 3;

            p0x = (f32)tri_vtx[0].x;
            p0y = (f32)tri_vtx[0].y;
            p0z = (f32)tri_vtx[0].z;
            p1x = (f32)tri_vtx[1].x;
            p1y = (f32)tri_vtx[1].y;
            p1z = (f32)tri_vtx[1].z;
            p2x = (f32)tri_vtx[2].x;
            p2y = (f32)tri_vtx[2].y;
            p2z = (f32)tri_vtx[2].z;

            e1x = p1x - p0x;
            e1y = p1y - p0y;
            e1z = p1z - p0z;
            e2x = p2x - p1x;
            e2y = p2y - p1y;
            e2z = p2z - p1z;

            nx = (e1y * e2z) - (e1z * e2y);
            ny = (e1z * e2x) - (e1x * e2z);
            nz = (e1x * e2y) - (e1y * e2x);

            norm_len = sqrtf((nx * nx) + (ny * ny) + (nz * nz));
            if (norm_len > 0.0f) {
                nx /= norm_len;
                ny /= norm_len;
                nz /= norm_len;
            }

            launch_speed = (f32)mathRnd(JFG_SHARD_SPEED_MIN, JFG_SHARD_SPEED_MAX) * gMod121_shardclusterdestroy_data_1;
            piece_cursor->vel_x_fp = (s32)(nx * launch_speed);
            piece_cursor->vel_y_fp = (s32)(ny * launch_speed);
            piece_cursor->vel_z_fp = (s32)(nz * launch_speed);

            for (corner_idx = 0; corner_idx < 3; corner_idx++) {
                s32 local_idx = 2 - corner_idx;

                piece_cursor->local_x[local_idx] = (s16)(tri_vtx[corner_idx].x - (piece_cursor->pos_x_fp >> 16));
                piece_cursor->local_y[local_idx] = (s16)(tri_vtx[corner_idx].y - (piece_cursor->pos_y_fp >> 16));
                piece_cursor->local_z[local_idx] = (s16)(tri_vtx[corner_idx].z - (piece_cursor->pos_z_fp >> 16));
            }
            piece_cursor++;

            if (vtx_batch_count == JFG_SHARD_VTX_BATCH_MAX) {
                jfgShardEmitTriBatch(&dl_cursor, vtx_batch_start, &tri_dl_cursor, vtx_batch_count, has_tex);
                vtx_batch_start = vtx_cursor;
                vtx_batch_count = 0;
            }
        }

        if (vtx_batch_count != 0) {
            jfgShardEmitTriBatch(&dl_cursor, vtx_batch_start, &tri_dl_cursor, vtx_batch_count, has_tex);
            vtx_batch_start = vtx_cursor;
            vtx_batch_count = 0;
        }
    }

    jfgShardEmitGfx(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgShardEmitGfx(&dl_cursor, JFG_SHARD_DL_OP_ENDDL, 0U);

    {
        s32 cmd_count = (s32)(dl_cursor - dl_start) >> 3;
        BytePtr final_dl = mmAlloc2(cmd_count * (s32)sizeof(JfgGfxCommand), JFG_SHARD_MM_TAG);

        *out_dl_ptr = final_dl;
        if ((final_dl != NULL) && (cmd_count != 0)) {
            jfgShardCopyGfx(final_dl, dl_start, cmd_count);
        }
    }
}

void BTSBSpannerHand(OpaquePtr obj_raw) {
    JfgSpannerParentObj *parent_obj = obj_raw;
    JfgSpannerChildObj *hand_obj = parent_obj->state->hand_obj;

    if (hand_obj != NULL) {
        JfgSpannerChildState *hand_state = hand_obj->state;
        f32 pos_x = 0.0f;
        f32 pos_y = 0.0f;
        f32 pos_z = 0.0f;

        squadsGetChildPolyPosition(0, &pos_x, &pos_y, &pos_z);
        hand_state->child_pos.x = pos_x;
        hand_state->child_pos.y = pos_y;
        hand_state->child_pos.z = pos_z;
        hand_obj->pos = hand_state->target_pos;
    }

    BTSBStandardFire(obj_raw);
}

void LaserBeamInit(OpaquePtr obj_raw, OpaquePtr init_params_raw) {
    JfgLaserBeamObj *obj = obj_raw;
    const JfgLaserInitParams *params = init_params_raw;
    JfgLaserBeamState *state = obj->state;
    s32 tri_idx;

    for (tri_idx = 0; tri_idx < 2; tri_idx++) {
        s32 uv_idx;

        state->tris[tri_idx].cmd = JFG_SHARD_TRI_CMD;
        state->tris[tri_idx].vtx_idx[0] = (u8)tri_idx;
        state->tris[tri_idx].vtx_idx[1] = (u8)(tri_idx + 1);
        state->tris[tri_idx].vtx_idx[2] = (u8)(tri_idx + 2);
        for (uv_idx = 0; uv_idx < 6; uv_idx++) {
            state->tris[tri_idx].uv[uv_idx] = 0;
        }
    }

    state->owner_param_00 = params->owner_param_00;
    state->target_pos.x = (f32)params->target_x;
    state->target_pos.y = (f32)params->target_y;
    state->target_pos.z = (f32)params->target_z;

    state->start_pos = params->start_pos;
    obj->pos = params->start_pos;

    state->health_scale = params->health_scale;
    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = 0.0f;

    state->active_flag = 0;
    state->param_88 = params->param_88;
    state->param_8C = params->param_8C;

    hitInitObjectHit(
        jfgLaserObjAsF32Handle(obj_raw),
        (s16)((s32)params->health_scale << 8),
        JFG_LASER_HIT_SHAPE,
        JFG_LASER_HIT_GROUP,
        0,
        0,
        0,
        JFG_LASER_HIT_SCALE_XZ,
        JFG_LASER_HIT_SCALE_Y,
        JFG_LASER_HIT_MASS,
        JFG_LASER_HIT_IMPULSE,
        JFG_LASER_HIT_FLAGS
    );
}
