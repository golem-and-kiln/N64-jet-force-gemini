/* Generates F3DEX-style N64 display lists and animated texture state tables for 3D models. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b11.h"

/* Emits vertex-load (0x04) and optional light-color (0xBC) commands for one draw batch. */
static void modEmitBatchVertices(
    BytePtr *dl_cursor,
    const JfgModel *model,
    const JfgModelBatch *batch,
    s32 batch_idx,
    s32 vtx_start,
    s32 vtx_count
) {
    if (model->num_anims == 0) {
        u32 vtx_addr = (u32)(vtx_start * JFG_MOD_VTX_STRIDE) & JFG_MOD_PHYS_ADDR_MASK;
        u32 word0 = JFG_MOD_GFX_CMD_VTX
                  | ((((u32)(vtx_count * 8) | (vtx_addr & 6U)) & 0xFFU) << 16)
                  | ((u32)((vtx_count * JFG_MOD_VTX_STRIDE) + 8) & 0xFFFFU);

        modEmitGfxCmd(dl_cursor, word0, vtx_addr);
        return;
    }

    {
        s8 light_indices[4] = { 0 };
        OpaquePtr group_raw = modConstToOpaque(&batch->group_id);
        OpaquePtr light_raw = light_indices;
        OpaquePtr model_raw = modConstToOpaque(model);
        s32 split_idx = 0;
        s32 cur_vtx = 0;

        camera_helper_2(dl_cursor, group_raw, light_raw, model_raw, batch_idx, 0);

        if (vtx_count > 0) {
            s32 next_vtx;

            do {
                s32 chunk_len;
                u32 vtx_addr;
                u32 vtx_word0;

                modEmitGfxCmd(
                    dl_cursor,
                    JFG_GFX_MOVEWORD_LIGHTCOL,
                    (u32)((s32)light_indices[split_idx] << JFG_MOD_LIGHTCOL_SHIFT)
                );

                if (split_idx < 2) {
                    next_vtx = batch->joint_splits[split_idx];
                } else {
                    next_vtx = vtx_count;
                }

                chunk_len = next_vtx - cur_vtx;
                vtx_addr = (u32)((vtx_start + cur_vtx) * JFG_MOD_VTX_STRIDE) & JFG_MOD_PHYS_ADDR_MASK;
                vtx_word0 = JFG_MOD_GFX_CMD_VTX
                          | ((((u32)(chunk_len * 8) | (vtx_addr & 6U)) & 0xFFU) << 16)
                          | ((u32)(((chunk_len * JFG_MOD_VTX_STRIDE) + 8) | (cur_vtx << 9)) & 0xFFFFU);

                modEmitGfxCmd(dl_cursor, vtx_word0, vtx_addr);
                cur_vtx = next_vtx;
                split_idx += 1;
            } while (next_vtx < vtx_count);
        }
    }
}

/* Builds a display list for model batches in [min_group, max_group] and returns animated texture count. */
s8 makeModelGfx(
    BytePtr *out_dl,
    BytePtr model_raw,
    s32 set_flags,
    s32 clear_flags,
    s32 min_group,
    s32 max_group,
    s32 no_textures
) {
    OpaquePtr model_opaque = model_raw;
    JfgModel *model = model_opaque;
    JfgModelBatch *batch = model->batches;
    JfgModelTexAnim *tex_anim = model->tex_anims;
    BytePtr dl_base = modGetDlScratchBuffer();
    BytePtr dl_cursor = dl_base;
    OpaquePtr prev_tex = NULL;
    s32 prev_tex_flags = -1;
    s32 tex_anim_count = 0;
    u32 clear_mask = (u32)(~clear_flags);
    s32 batch_idx;
    s32 num_cmds;
    BytePtr alloc_dl;

    texModelTextureLoad(1);
    if ((set_flags & JFG_MOD_FLAG_XLU_PASS) != 0) {
        gEngineDataVar_327 = 1;
    }

    if (no_textures != 0) {
        camera_helper_1();
        texDPInit(NULL);
        modEmitGfxCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
        modEmitGfxCmd(&dl_cursor, JFG_GFX_SETGEOMETRYMODE, JFG_MOD_GFX_GEOM_NOTEX);
    } else if (min_group == 0) {
        camera_helper_1();
        texDPInit(&dl_cursor);
    }

    for (batch_idx = 0; batch_idx < (s32)model->num_batches; batch_idx++, batch++) {
        if ((batch->group_id >= min_group) &&
            (batch->group_id <= max_group) &&
            ((batch->flags & JFG_MOD_BATCH_SKIP_FLAG) == 0U)) {
            s32 vtx_start = batch->vtx_start;
            s32 tri_start = batch->tri_start;
            s32 vtx_count = batch[1].vtx_start - vtx_start;
            s32 tri_count = batch[1].tri_start - tri_start;
            u32 tri_addr = modPhysAddr(model->triangles + (tri_start * JFG_MOD_TRI_STRIDE));
            u8 tex_idx = batch->tex_idx;
            OpaquePtr tex_ptr;
            s32 tex_arg;
            s32 has_tex;
            u32 render_flags;
            u32 tri_word0;

            if ((tex_idx == JFG_MOD_NO_TEX) || (no_textures != 0)) {
                tex_ptr = NULL;
                tex_arg = 0;
                has_tex = 0;
            } else {
                tex_ptr = model->textures[tex_idx].tex_ptr;
                tex_arg = (s32)batch->tex_frame_shift << JFG_MOD_TEX_SHIFT_BITS;
                has_tex = 1;
            }

            if ((model->has_tex_anim != 0) &&
                (tex_ptr != NULL) &&
                ((tex_ptr != prev_tex) || (tex_arg != prev_tex_flags))) {
                JfgModelTextureHeader *tex_hdr = tex_ptr;

                tex_anim->base_frame = (s16)tex_arg;
                tex_anim->anim_frame = -1;
                tex_anim->flags_and_tex = (s32)((batch->flags & ~0xFFU) | tex_idx);

                if ((tex_hdr->flags & JFG_MOD_TEX_ANIM_FLAG) != 0) {
                    tex_anim->anim_frame = (s16)(tex_arg + JFG_MOD_TEX_ANIM_STEP);
                    if ((s32)tex_anim->anim_frame >= (s32)tex_hdr->anim_limit) {
                        if (tex_hdr->loop_flag != 0) {
                            tex_anim->anim_frame = 0;
                        } else {
                            tex_anim->anim_frame = (s16)((s32)tex_anim->anim_frame - JFG_MOD_TEX_ANIM_STEP);
                        }
                    }
                }
                tex_anim++;
                tex_anim_count += 1;
            }

            prev_tex = tex_ptr;
            prev_tex_flags = tex_arg;

            render_flags = (batch->flags | (u32)set_flags | (u32)gEngineDataVar_164) & clear_mask;
            texDPTextureX(&dl_cursor, tex_ptr, (s32)render_flags, tex_arg);

            modEmitBatchVertices(&dl_cursor, model, batch, batch_idx, vtx_start, vtx_count);

            tri_word0 = JFG_MOD_GFX_CMD_TRI
                      | ((((u32)((tri_count - 1) * JFG_MOD_TRI_STRIDE) | (u32)has_tex) & 0xFFU) << 16)
                      | ((u32)(tri_count * JFG_MOD_TRI_STRIDE) & 0xFFFFU);
            modEmitGfxCmd(&dl_cursor, tri_word0, tri_addr);
        }
    }

    modEmitGfxCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    modEmitGfxCmd(&dl_cursor, JFG_MOD_GFX_CMD_ENDDL, 0U);

    num_cmds = (s32)(dl_cursor - dl_base) >> 3;
    alloc_dl = mmAlloc2(num_cmds * (s32)sizeof(JfgGfxCommand), JFG_MOD_MM_TAG_TEMP);
    *out_dl = alloc_dl;

    if ((alloc_dl != NULL) && (num_cmds != 0)) {
        const JfgGfxCommand *src_cmds = modAsGfxCmdsConst(dl_base);
        JfgGfxCommand *dst_cmds = modAsGfxCmds(alloc_dl);
        s32 cmd_idx;

        for (cmd_idx = 0; cmd_idx < num_cmds; cmd_idx++) {
            dst_cmds[cmd_idx] = src_cmds[cmd_idx];
        }
    }

    texModelTextureLoad(0);
    gEngineDataVar_327 = 0;
    return (s8)tex_anim_count;
}
