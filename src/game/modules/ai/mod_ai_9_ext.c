/* Clone shadow display-list generation and planar light-projection matrix setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b29.h"

void clonesetupshadow_step_1(OpaquePtr owner_raw, BytePtr *mtx_list_raw, s32 mtx_count) {
    JfgCloneShadowOwnerB29 *owner = owner_raw;
    JfgCloneShadowStateB29 *state = owner->link_50->shadow_state_1C;
    JfgCloneShadowModelInfo *model_info = state->model_info_60;
    JfgCloneShadowModelInfo *model_alt = state->model_alt_64;
    s8 *task_count_ptr = jfgCloneTaskCountPtr();
    OpaquePtr *task_queue = jfgCloneTaskQueue();
    BytePtr dl_cursor;
    OpaquePtr mtx_cursor;
    f32 *extra_mtx = NULL;
    s32 extra_part_idx = 0;
    s32 has_extra = 0;
    f32 tmp_mtx[16];
    f32 final_mtx[16];
    s32 idx;

    if (*task_count_ptr >= JFG_CLONE_TASK_LIMIT) {
        return;
    }

    if (owner->mode_48 == JFG_CLONE_OWNER_MODE_EXTRA) {
        has_extra = 1;
        extra_part_idx = owner->extra_part_idx_8C;
        extra_mtx = owner->extra_mtx_68;
    }

    dl_cursor = state->dl_buf_28;
    mtx_cursor = state->mtx_buf_2C;

    jfgCloneRcpTrace(dl_cursor, &gMod004_clonesetupshadow_data_6, JFG_CLONE_TRACE_LINE_START);
    segSetBase(&dl_cursor, 0, 0);
    segSetBase(&dl_cursor, 1, jfgCloneOpaqueToWord(state->tex_buf_aligned_20));

    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_OTHERMODE_H, JFG_CLONE_ARG_OTHERMODE_H);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_SETCIMG_I8_64, jfgClonePtrToKseg0Word(state->tex_buf_aligned_20));
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_SETFILLCOLOR, 0U);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_SETSCISSOR, JFG_CLONE_ARG_SCISSOR_64X64);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_FILLRECT_64X64, 0U);

    rcpInitDpNoSize(&dl_cursor);

    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_CLEARGEOMMODE, JFG_CLONE_ARG_CLEARGEOMMODE);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_TEXTURE_OFF, 0U);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MOVEWORD_NUMLIGHT, 0U);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MOVEMEM_VIEWPORT, jfgCloneData4Addr());
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MOVEWORD_CLIP_04, JFG_CLONE_ARG_CLIP_POS);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MOVEWORD_CLIP_0C, JFG_CLONE_ARG_CLIP_POS);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MOVEWORD_CLIP_14, JFG_CLONE_ARG_CLIP_NEG);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MOVEWORD_CLIP_1C, JFG_CLONE_ARG_CLIP_NEG);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_SETSCISSOR_INNER, JFG_CLONE_ARG_SCISSOR_INNER);

    for (idx = mtx_count - 1; idx >= 0; idx--) {
        JfgCloneShadowMtxEntry *entry = jfgCloneGetMtxEntry(mtx_list_raw, idx);
        u32 alpha = (u32)entry->alpha_44 & 0xFFU;
        u32 rgba = (alpha << 24) | (alpha << 16) | (alpha << 8) | 0xFFU;
        u32 vtx_cmd_lo;

        jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_SETPRIMCOLOR, rgba);
        jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_SETENVCOLOR, rgba);

        mathMtxCatF(state->base_mtx_6C, entry->mtx, tmp_mtx);
        mathMtxCatF(tmp_mtx, &gMod004_clonesetupshadow_data_3, tmp_mtx);
        mathMtxCatF(tmp_mtx, &gMod004_clonesetupshadow_data_2, final_mtx);
        mathMtxF2L(final_mtx, mtx_cursor);

        jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MTX_MAIN, jfgClonePtrToKseg0Word(mtx_cursor));
        mtx_cursor = jfgCloneAdvanceBytes(mtx_cursor, JFG_CLONE_MTX_STRIDE);

        vtx_cmd_lo = (jfgCloneWordToKseg0(model_info->gfx_offsets_10[model_info->lod_idx_0B]) &
                      JFG_GFX_SEG_ADDR_MASK) |
                     JFG_CLONE_CMD_VTX_OR_LINK;
        jfgCloneEmitGfx(&dl_cursor, vtx_cmd_lo, jfgCloneWordToKseg0(model_alt->vtx_base_04));
        jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_TEX_OFFSETS, jfgCloneNullTexOffsetsAddr());
        jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_DL, jfgCloneWordToKseg0(state->main_gfx_34));
        jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_VTX_OR_LINK, 0U);

        if (has_extra != 0) {
            JfgCloneShadowModelInfo *part_model = owner->child_list_60->sub_obj_04->model_parts_6C[extra_part_idx];
            u32 part_vtx_lo;

            mathMtxCatF(extra_mtx, final_mtx, tmp_mtx);
            mathMtxF2L(tmp_mtx, mtx_cursor);

            jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_MTX_EXTRA, jfgClonePtrToKseg0Word(mtx_cursor));
            mtx_cursor = jfgCloneAdvanceBytes(mtx_cursor, JFG_CLONE_MTX_STRIDE);

            part_vtx_lo = (jfgCloneWordToKseg0(part_model->gfx_offsets_10[part_model->lod_idx_0B]) &
                           JFG_GFX_SEG_ADDR_MASK) |
                          JFG_CLONE_CMD_VTX_OR_LINK;
            jfgCloneEmitGfx(&dl_cursor, part_vtx_lo, jfgCloneWordToKseg0(part_model->vtx_base_04));
            jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_DL, jfgCloneWordToKseg0(state->extra_gfx_38[extra_part_idx]));
            jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_VTX_OR_LINK, 0U);
        }
    }

    jfgCloneEmitGfx(&dl_cursor, JFG_GFX_MOVEWORD_LIGHTCOL, 0U);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_RDPFULLSYNC, 0U);
    jfgCloneEmitGfx(&dl_cursor, JFG_CLONE_CMD_ENDDL, 0U);

    jfgCloneRcpTrace(dl_cursor, &gMod004_clonesetupshadow_data_7, JFG_CLONE_TRACE_LINE_END);

    state->dl_ready_B9 = 1;
    state->dl_end_30 = dl_cursor;
    cloneTaskActive = 1;
    task_queue[*task_count_ptr] = state;
    *task_count_ptr = (s8)(*task_count_ptr + 1);
}

void clonesetupshadow_step_2(s16 *rot_vec, s32 alpha, f32 *out_mtx_raw) {
    JfgCloneShadowMtxEntry *entry = jfgCloneMtxEntryFromF32(out_mtx_raw);
    Vec3f light_dir;
    f32 shadow_scale;

    if (rot_vec[1] < 0) {
        rot_vec[1] = 0;
    }

    rot_vec[1] = (s16)((s32)rot_vec[1] - JFG_CLONE_ANGLE_QUARTER_TURN);
    rot_vec[1] = (s16)(rot_vec[1] >> 1);
    rot_vec[1] = (s16)((s32)rot_vec[1] + JFG_CLONE_ANGLE_QUARTER_TURN);

    light_dir.x = 0.0f;
    light_dir.y = 0.0f;
    light_dir.z = -1.0f;
    mathOneFloatPY(rot_vec, &light_dir);

    entry->alpha_44 = alpha;
    matrixID(entry->mtx);

    shadow_scale = gMod004_clonesetupshadow_data_9;
    entry->mtx[0] = shadow_scale;
    entry->mtx[5] = 0.0f;
    entry->mtx[4] = -(light_dir.x / light_dir.y);
    entry->mtx[10] = shadow_scale;
    entry->mtx[6] = -(light_dir.z / light_dir.y);
}
