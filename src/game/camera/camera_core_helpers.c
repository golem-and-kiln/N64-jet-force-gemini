/* Limb model display-list/vertex builder and animation event table loader/cache management. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b00.h"

static void emit_limb_draw_batch(
    BytePtr *dl_cursor,
    JfgLimbVertex *vtx_batch_base,
    s32 vtx_count,
    JfgLimbTri **tri_batch_cursor,
    s32 has_tex
) {
    u32 vtx_phys = camPhysAddr(vtx_batch_base);
    u32 vtx_cmd0 = JFG_CAM_DL_OP_VTX
                 | (((((u32)(vtx_count * 8) | (vtx_phys & 6U)) & 0xFFU)) << 16)
                 | (((u32)(vtx_count * (s32)sizeof(JfgLimbVertex)) + 8U) & 0xFFFFU);
    u32 tri_cmd0 = JFG_CAM_DL_OP_TRI
                 | (((u32)has_tex & 0xFFU) << 16)
                 | (u32)sizeof(JfgLimbTri);
    s32 tri_count = vtx_count / 3;
    s32 tri_i;

    camEmitGfxCmd(dl_cursor, vtx_cmd0, vtx_phys);
    for (tri_i = 0; tri_i < tri_count; tri_i++) {
        camEmitGfxCmd(dl_cursor, tri_cmd0, camPhysAddr(*tri_batch_cursor));
        *tri_batch_cursor += 1;
    }
}

void modMakeLimbModel(
    BytePtr *dl_out,
    OpaquePtr inst_raw,
    OpaquePtr obj_raw,
    s32 flags_or,
    s32 flags_clear_mask,
    s32 min_limb,
    s32 max_limb
) {
    JfgLimbModelInst *inst = inst_raw;
    const JfgCamOwnerObj *obj = obj_raw;
    JfgLimbSlotData *slot_data = obj->model_slots[obj->model_slot_idx];
    JfgLimbModelDef *model_def = slot_data->def;
    s32 num_batches = (s32)model_def->num_batches;
    const JfgLimbBatch *batch = model_def->batches;
    JfgLimbMeshBuf *mesh_buf = inst->mesh_buf;
    JfgLimbVertex *vtx_base = mesh_buf->vtx_buf;
    JfgLimbVertex *vtx_cursor = vtx_base;
    JfgLimbVertex *vtx_batch_base = vtx_base;
    JfgLimbTri *tri_cursor = mesh_buf->tri_buf;
    JfgLimbTri *tri_batch_cursor = mesh_buf->tri_buf;
    JfgLimbTexAnimEntry *tex_anim_out = model_def->tex_anim_entries;
    OpaquePtr dl_buf_raw = gEngineStateVar_194;
    BytePtr dl_buf_bytes = dl_buf_raw;
    BytePtr dl_cursor = dl_buf_bytes;
    JfgLimbTexture *prev_tex = camAddrAsOpaque(-1);
    s32 prev_tile_shift = -1;
    s32 flags_and = ~flags_clear_mask;
    s32 render_flags = 0;
    s32 vtx_count = 0;
    s32 batch_idx;
    s32 cmd_count;
    OpaquePtr alloc_raw;
    s32 total_verts;
    f32 sum_x = 0.0f;
    f32 sum_y = 0.0f;
    f32 sum_z = 0.0f;
    f32 cx = 0.0f;
    f32 cy = 0.0f;
    f32 cz = 0.0f;
    s32 i;

    texDPInit(&dl_cursor);

    for (batch_idx = 0; batch_idx < num_batches; batch_idx++, batch++) {
        s32 limb_id = (s32)batch->limb_indices[0];
        u8 tex_idx;
        JfgLimbTexture *tex;
        s16 tile_shift;
        s32 has_tex;
        s32 tri_start;
        s32 tri_count;
        const JfgLimbTri *src_tri;
        s32 tri_idx;

        if ((limb_id < min_limb)
            || (limb_id > max_limb)
            || ((batch->flags & JFG_MOD_LIMB_BATCH_SKIP_FLAG) != 0)) {
            continue;
        }

        tex_idx = batch->tex_idx;
        if (tex_idx == JFG_MOD_LIMB_TEX_NONE) {
            tile_shift = 0;
            tex = NULL;
            has_tex = 0;
        } else {
            tex = model_def->textures[tex_idx].tex;
            tile_shift = (s16)((s32)batch->tile_shift << 14);
            has_tex = 1;
        }

        render_flags = (render_flags | flags_or | gEngineDataVar_164) & flags_and;

        if ((model_def->has_tex_anim != 0U)
            && (tex != NULL)
            && ((tex != prev_tex) || ((s32)tile_shift != prev_tile_shift))) {
            tex_anim_out->frame_0 = tile_shift;
            tex_anim_out->frame_1 = -1;
            tex_anim_out->flags_and_tex = (batch->flags & ~0xFF) | (s32)tex_idx;
            if ((tex->flags & JFG_MOD_LIMB_TEX_ANIM_FLAG) != 0) {
                s16 next_frame = (s16)(tile_shift + JFG_MOD_LIMB_TEX_ANIM_STEP);

                tex_anim_out->frame_1 = next_frame;
                if ((s32)next_frame >= (s32)tex->frame_count_256) {
                    tex_anim_out->frame_1 = (tex->wrap != 0U)
                                          ? 0
                                          : (s16)(next_frame - JFG_MOD_LIMB_TEX_ANIM_STEP);
                }
            }
            tex_anim_out += 1;
        }

        prev_tex = tex;
        prev_tile_shift = (s32)tile_shift;
        texDPTextureX(&dl_cursor, tex, render_flags, (s32)tile_shift);

        tri_start = (s32)batch->tri_start;
        tri_count = (s32)batch[1].tri_start - tri_start;
        src_tri = &model_def->tris[tri_start];

        if (tri_count > 0) {
            Mtx44 *mtx_array = slot_data->mtx_bufs[slot_data->mtx_buf_idx];

            for (tri_idx = 0; tri_idx < tri_count; tri_idx++, src_tri++) {
                s32 vert_i;
                s32 uv_i;

                for (vert_i = 0; vert_i < 3; vert_i++) {
                    u8 v_local = src_tri->v_indices[vert_i];
                    const JfgLimbVertex *src_vtx = &slot_data->src_verts[(s32)v_local + (s32)batch->vtx_base];
                    s32 vert_limb;
                    f32 xfm_x = 0.0f;
                    f32 xfm_y = 0.0f;
                    f32 xfm_z = 0.0f;

                    if ((s32)v_local < (s32)batch->split_0) {
                        vert_limb = (s32)batch->limb_indices[0];
                    } else if ((s32)v_local < (s32)batch->split_1) {
                        vert_limb = (s32)batch->limb_indices[1];
                    } else {
                        vert_limb = (s32)batch->limb_indices[2];
                    }

                    mathMtxXFMF(
                        &mtx_array[vert_limb],
                        (f32)src_vtx->x,
                        (f32)src_vtx->y,
                        (f32)src_vtx->z,
                        &xfm_x,
                        &xfm_y,
                        &xfm_z
                    );

                    vtx_cursor->x = (s16)(s32)xfm_x;
                    vtx_cursor->y = (s16)(s32)xfm_y;
                    vtx_cursor->z = (s16)(s32)xfm_z;
                    vtx_cursor->r = src_vtx->r;
                    vtx_cursor->g = src_vtx->g;
                    vtx_cursor->b = src_vtx->b;
                    vtx_cursor->a = src_vtx->a;
                    vtx_cursor += 1;
                }

                tri_cursor->flags = JFG_MOD_LIMB_TRI_FLAG_DEFAULT;
                tri_cursor->v_indices[0] = (u8)vtx_count;
                tri_cursor->v_indices[1] = (u8)(vtx_count + 1);
                tri_cursor->v_indices[2] = (u8)(vtx_count + 2);
                for (uv_i = 0; uv_i < 6; uv_i++) {
                    tri_cursor->tex_coords[uv_i] = src_tri->tex_coords[uv_i];
                }
                tri_cursor += 1;
                vtx_count += 3;

                if (vtx_count == JFG_MOD_LIMB_VTX_BATCH_MAX) {
                    emit_limb_draw_batch(&dl_cursor, vtx_batch_base, vtx_count, &tri_batch_cursor, has_tex);
                    vtx_batch_base = vtx_cursor;
                    vtx_count = 0;
                }
            }
        }

        if (vtx_count != 0) {
            emit_limb_draw_batch(&dl_cursor, vtx_batch_base, vtx_count, &tri_batch_cursor, has_tex);
            vtx_batch_base = vtx_cursor;
            vtx_count = 0;
        }
    }

    camEmitGfxCmd(&dl_cursor, JFG_CAM_DL_OP_RDPPIPESYNC, 0U);
    camEmitGfxCmd(&dl_cursor, JFG_CAM_DL_OP_ENDDL, 0U);

    cmd_count = (s32)((dl_cursor - dl_buf_bytes) / (ptrdiff_t)sizeof(JfgGfxCommand));
    alloc_raw = mmAlloc2(cmd_count * (s32)sizeof(JfgGfxCommand), JFG_MOD_ALLOC_TAG_DL);
    *dl_out = alloc_raw;
    if (alloc_raw != NULL) {
        const JfgGfxCommand *src_cmds = dl_buf_raw;
        JfgGfxCommand *dst_cmds = alloc_raw;

        for (i = 0; i < cmd_count; i++) {
            dst_cmds[i] = src_cmds[i];
        }
    }

    total_verts = (s32)(vtx_cursor - vtx_base);
    if (total_verts > 0) {
        for (i = 0; i < total_verts; i++) {
            sum_x += (f32)vtx_base[i].x;
            sum_y += (f32)vtx_base[i].y;
            sum_z += (f32)vtx_base[i].z;
        }
        cx = sum_x / (f32)total_verts;
        cy = sum_y / (f32)total_verts;
        cz = sum_z / (f32)total_verts;

        for (i = 0; i < total_verts; i++) {
            vtx_base[i].x = (s16)(s32)((f32)vtx_base[i].x - cx);
            vtx_base[i].y = (s16)(s32)((f32)vtx_base[i].y - cy);
            vtx_base[i].z = (s16)(s32)((f32)vtx_base[i].z - cz);
        }
    }

    inst->center.x = cx;
    inst->center.y = cy;
    inst->center.z = cz;
}

s16 * modLoadAnimEvents(s16 event_id) {
    OpaquePtr table_raw = gEngineStateVar_187;
    JfgAnimEventSlot *table = table_raw;
    OpaquePtr idx_buf_raw = gEngineStateVar_185;
    const s32 *idx_buf = idx_buf_raw;
    s32 free_slot = -1;
    s32 pair_idx;
    s32 rom_off;
    s32 alloc_size;
    OpaquePtr buf_raw;
    s16 *buf;
    s32 i;

    for (i = 0; i < gEngineStateVar_189; i++) {
        if ((s32)event_id == table[i].event_id) {
            table[i].data[0] += 1;
            return table[i].data;
        }
        if (table[i].event_id == -1) {
            free_slot = i;
        }
    }

    if (free_slot == -1) {
        if (gEngineStateVar_189 >= JFG_MOD_ANIM_EVENTS_MAX_SLOTS) {
            return NULL;
        }
        free_slot = gEngineStateVar_189;
        gEngineStateVar_189 += 1;
    }

    camAnimEventRomLoad(JFG_MOD_ANIM_EVENTS_ROM_IDX_SEC, gEngineStateVar_185, (u32)(((s32)event_id & ~1) * 4));
    pair_idx = (s32)event_id & 1;
    rom_off = idx_buf[pair_idx];
    alloc_size = idx_buf[pair_idx + 1] - rom_off;

    buf_raw = mmAlloc2(alloc_size, JFG_MOD_ALLOC_TAG_ANIM);
    if (buf_raw == NULL) {
        return NULL;
    }
    buf = buf_raw;

    camAnimEventRomLoad(JFG_MOD_ANIM_EVENTS_ROM_DAT_SEC, buf, (u32)rom_off);
    buf[0] = 1;
    table[free_slot].event_id = (s32)event_id;
    table[free_slot].data = buf;
    return buf;
}

void modFreeAnimEvents(s16 *events) {
    OpaquePtr table_raw = gEngineStateVar_187;
    JfgAnimEventSlot *table = table_raw;
    s32 found_slot = -1;
    s32 i;

    if (events == NULL) {
        return;
    }

    events[0] -= 1;
    if (events[0] > 0) {
        return;
    }

    for (i = 0; i < gEngineStateVar_189; i++) {
        if (events == table[i].data) {
            found_slot = i;
        }
    }

    if (found_slot != -1) {
        /* TODO: binary passes events in $a0; game_api.h types mmFree(void). */
        mmFree();
        camAnimEventClearSlot(&table[found_slot]);
    }
}

s16 * modGetMakeBuffer(s32 *size_out) {
    *size_out = JFG_MOD_MAKE_BUFFER_WORDS;
    return gEngineStateVar_194;
}
