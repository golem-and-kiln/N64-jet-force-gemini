/* Jet Force Gemini model instance allocation, animation loading, and teardown helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b12.h"

OpaquePtr level_helper_40(BytePtr model_raw, s32 vtx_buf_count) {
    OpaquePtr model_opaque = model_raw;
    JfgModelDef *model = model_opaque;
    s32 mtx_buf_bytes = 0;
    s32 vtx_buf_bytes;
    s32 attach_1_bytes;
    s32 attach_2_bytes;
    s32 attach_0_bytes;
    s32 extra_bytes = 0;
    s32 total_vtx_bytes;
    s32 total_mtx_bytes;
    s32 total_size;
    Wave3aCamLvlJfgModelInstance *inst;
    OpaquePtr cursor_opaque;
    BytePtr cursor;
    s32 rem;
    s32 buf_idx;
    s32 idx;

    if (model->anim_count != 0) {
        mtx_buf_bytes = (s32)model->bone_count * (s32)sizeof(Mtx44);
    }

    vtx_buf_bytes = (s32)model->vtx_count * (s32)sizeof(JfgModelVtx);
    rem = vtx_buf_bytes & 7;
    if (rem != 0) {
        vtx_buf_bytes = (vtx_buf_bytes - rem) + 8;
    }

    attach_1_bytes = (s32)model->attach_count_1 * (s32)sizeof(Vec3f);
    rem = attach_1_bytes & 3;
    if (rem != 0) {
        attach_1_bytes = (attach_1_bytes - rem) + 4;
    }

    attach_2_bytes = (s32)model->attach_count_2 * (s32)sizeof(Vec3f);
    rem = attach_2_bytes & 3;
    if (rem != 0) {
        attach_2_bytes = (attach_2_bytes - rem) + 4;
    }

    attach_0_bytes = (s32)model->attach_count_0 * (s32)sizeof(Vec3f);
    rem = attach_0_bytes & 3;
    if (rem != 0) {
        attach_0_bytes = (attach_0_bytes - rem) + 4;
    }

    if (model->has_extra_table != 0) {
        extra_bytes = ((s32)model->tex_count * (s32)sizeof(JfgModelTexData)) + 0xA8;
    }

    total_vtx_bytes = vtx_buf_bytes * vtx_buf_count;
    total_mtx_bytes = mtx_buf_bytes * 2;
    total_size = (s32)sizeof(Wave3aCamLvlJfgModelInstance) + total_mtx_bytes + total_vtx_bytes +
                 attach_1_bytes + attach_2_bytes + attach_0_bytes + extra_bytes;

    inst = mmAlloc2(total_size, JFG_MM_COLOR_INSTANCE);
    if (inst == NULL) {
        return NULL;
    }

    cursor_opaque = inst + 1;
    cursor = cursor_opaque;

    if ((model->bone_count != 0) && (mtx_buf_bytes != 0)) {
        OpaquePtr m0 = cursor;
        OpaquePtr m1 = cursor + mtx_buf_bytes;
        inst->matrices[0] = m0;
        inst->matrices[1] = m1;
        level_helper_38(model->bone_count, m0);
        level_helper_38(model->bone_count, m1);
    } else {
        inst->matrices[0] = NULL;
        inst->matrices[1] = NULL;
    }
    cursor += total_mtx_bytes;

    if (vtx_buf_count > 0) {
        OpaquePtr v0 = cursor;
        inst->vertices_buf[0] = v0;
    } else {
        inst->vertices_buf[0] = model->vertices;
    }

    if (vtx_buf_count >= 2) {
        OpaquePtr v0_opaque = inst->vertices_buf[0];
        BytePtr v0_bytes = v0_opaque;
        OpaquePtr v1 = v0_bytes + vtx_buf_bytes;
        inst->vertices_buf[1] = v1;
    } else {
        inst->vertices_buf[1] = inst->vertices_buf[0];
    }
    cursor += total_vtx_bytes;

    if (model->attach_count_1 != 0U) {
        OpaquePtr a1 = cursor;
        inst->attach_pts_1 = a1;
    } else {
        inst->attach_pts_1 = NULL;
    }
    cursor += attach_1_bytes;

    if (model->attach_count_2 != 0U) {
        OpaquePtr a2 = cursor;
        inst->attach_pts_2 = a2;
    } else {
        inst->attach_pts_2 = NULL;
    }
    cursor += attach_2_bytes;

    if (model->attach_count_0 != 0U) {
        OpaquePtr a0 = cursor;
        inst->attach_pts_0 = a0;
    } else {
        inst->attach_pts_0 = NULL;
    }
    cursor += attach_0_bytes;

    if (model->has_extra_table != 0U) {
        OpaquePtr tex_data_opaque = cursor;
        BytePtr extra_base = jfgAlign8Ptr(cursor + ((s32)model->tex_count * (s32)sizeof(JfgModelTexData)));
        OpaquePtr extra_opaque = extra_base;

        inst->tex_data = tex_data_opaque;
        inst->extra_entries[0] = extra_opaque;
        inst->extra_entries[1] = inst->extra_entries[0] + JFG_MODEL_EXTRA_SLOTS;

        for (buf_idx = 0; buf_idx < 2; buf_idx++) {
            for (idx = 0; idx < JFG_MODEL_EXTRA_SLOTS; idx++) {
                inst->extra_entries[buf_idx][idx].val0 = 0;
                inst->extra_entries[buf_idx][idx].val1 = 0;
                inst->extra_entries[buf_idx][idx].val2 = 0;
                inst->extra_entries[buf_idx][idx].val3 = 0;
            }
        }
    } else {
        inst->tex_data = NULL;
        inst->extra_entries[0] = NULL;
        inst->extra_entries[1] = NULL;
    }

    for (buf_idx = 0; buf_idx < vtx_buf_count; buf_idx++) {
        JfgModelVtx *dst_vtx = inst->vertices_buf[buf_idx];
        for (idx = 0; idx < (s32)model->vtx_count; idx++) {
            dst_vtx[idx] = model->vertices[idx];
        }
    }

    if (model->anim_count == 0) {
        for (idx = 0; idx < (s32)model->attach_count_0; idx++) {
            const JfgModelVtx *vtx = &model->vertices[model->attach_list_0[idx].vtx_idx];
            inst->attach_pts_0[idx].x = (f32)vtx->x;
            inst->attach_pts_0[idx].y = (f32)vtx->y;
            inst->attach_pts_0[idx].z = (f32)vtx->z;
        }
    } else {
        for (idx = 0; idx < (s32)model->attach_count_0; idx++) {
            inst->attach_pts_0[idx].x = 0.0f;
            inst->attach_pts_0[idx].y = 0.0f;
            inst->attach_pts_0[idx].z = 0.0f;
        }
        for (idx = 0; idx < (s32)model->attach_count_1; idx++) {
            inst->attach_pts_1[idx].x = 0.0f;
            inst->attach_pts_1[idx].y = 0.0f;
            inst->attach_pts_1[idx].z = 0.0f;
        }
        for (idx = 0; idx < (s32)model->attach_count_2; idx++) {
            inst->attach_pts_2[idx].x = 0.0f;
            inst->attach_pts_2[idx].y = 0.0f;
            inst->attach_pts_2[idx].z = 0.0f;
        }
    }

    if (inst->tex_data != NULL) {
        for (idx = 0; idx < (s32)model->tex_count; idx++) {
            inst->tex_data[idx] = model->tex_data_src[idx];
        }
    }

    inst->anim_ctx_20 = 0U;
    inst->anim_id[0] = 0U;
    inst->anim_id[1] = 0U;
    inst->anim_frame[0] = 0.0f;
    inst->anim_frame[1] = 0.0f;
    inst->anim_prev_frame[0] = 0.0f;
    inst->anim_prev_frame[1] = 0.0f;
    inst->anim_duration[0] = 0.0f;
    inst->anim_duration[1] = 0.0f;
    inst->anim_rate[0] = 0.0f;
    inst->anim_rate[1] = 0.0f;
    memset(inst->body_48, 0, sizeof(inst->body_48));
    inst->anim_frame_ptrs[0] = NULL;
    inst->anim_frame_ptrs[1] = NULL;
    inst->anim_frame_step[0] = 0;
    inst->anim_frame_step[1] = 0;
    inst->blend_step = 0;
    inst->blend_weight = 0;
    inst->anim_headers[0] = NULL;

    inst->model = model;
    inst->anim_flags[0] = 0;
    inst->buf_idx = 0;
    inst->dynamic_alloc = NULL;
    inst->active_slot_mode = 2;
    inst->active_vertices = inst->vertices_buf[0];

    {
        OpaquePtr params_dst = inst->init_params_8C;
        level_helper_37(model->init_params_3C, params_dst, (s32)sizeof(inst->init_params_8C));
    }

    return inst;
}

void modFreeModel(BytePtr inst_raw) {
    OpaquePtr inst_opaque = inst_raw;
    Wave3aCamLvlJfgModelInstance *inst = inst_opaque;
    JfgModelDef *model;
    s32 slot_idx;

    if (inst == NULL) {
        return;
    }

    model = inst->model;
    if (inst->dynamic_alloc != NULL) {
        /* TODO: binary passes inst->dynamic_alloc in $a0; game_api.h types mmFree(void). */
        mmFree();
    }

    if (model->anim_on_demand != 0U) {
        for (slot_idx = 0; slot_idx < 2; slot_idx++) {
            if (inst->anim_slots[slot_idx] != NULL) {
                OpaquePtr anim_opaque = inst->anim_slots[slot_idx];
                modFreeAnim(anim_opaque);
            }
        }
    }

    /* TODO: binary passes inst in $a0; game_api.h types mmFree(void). */
    mmFree();

    model->ref_count -= 1;
    if (model->ref_count <= 0) {
        OpaquePtr cache_raw = gEngineStateVar_177;
        Wave3aCamLvlJfgModelCacheEntry *model_cache = cache_raw;
        s32 found_slot = -1;

        for (slot_idx = 0; slot_idx < gEngineStateVar_179; slot_idx++) {
            if (model_cache[slot_idx].model == model) {
                found_slot = slot_idx;
            }
        }

        if (found_slot != -1) {
            OpaquePtr model_opaque = model;
            OpaquePtr free_list_raw = gEngineStateVar_178;
            s32 *free_slots = free_list_raw;

            level_helper_41(model_opaque);
            free_slots[gEngineStateVar_181] = found_slot;
            gEngineStateVar_181 += 1;
            model_cache[found_slot].model_id = -1;
            model_cache[found_slot].model = jfgInvalidCachePtr();
        }
    }
}

void level_helper_41(BytePtr model_raw) {
    OpaquePtr model_opaque = model_raw;
    JfgModelDef *model = model_opaque;
    s32 tex_idx;

    for (tex_idx = 0; tex_idx < (s32)model->tex_count; tex_idx++) {
        if (model->textures[tex_idx].tex_ptr != NULL) {
            texFreeTexture(model->textures[tex_idx].tex_ptr);
        }
    }

    if (model->gfx_buf_60 != NULL) {
        /* TODO: binary passes model->gfx_buf_60 in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (model->tex_data_src != NULL) {
        /* TODO: binary passes model->tex_data_src in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (model->dl_primary != NULL) {
        /* TODO: binary passes model->dl_primary in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
    if (model->dl_secondary != NULL) {
        /* TODO: binary passes model->dl_secondary in $a0; game_api.h types mmFree(void). */
        mmFree();
    }

    if (model->anim_count != 0) {
        if ((model->anim_on_demand == 0U) && (model->anims != NULL)) {
            s32 anim_idx;
            for (anim_idx = 0; anim_idx < (s32)model->anim_count; anim_idx++) {
                OpaquePtr anim_opaque = model->anims[anim_idx];
                modFreeAnim(anim_opaque);
            }
            /* TODO: binary passes model->anims in $a0; game_api.h types mmFree(void). */
            mmFree();
        }
        if (model->anim_ids != NULL) {
            /* TODO: binary passes model->anim_ids in $a0; game_api.h types mmFree(void). */
            mmFree();
        }
        /* TODO: binary passes model->anim_bone_map in $a0; game_api.h types mmFree(void). */
        mmFree();
    }

    if (model->extra_gfx_list != NULL) {
        s32 count_plus_one = model->extra_gfx_count + 1;
        s32 idx = count_plus_one - 1;
        if (count_plus_one != 0) {
            do {
                /* TODO: binary passes model->extra_gfx_list[idx] in $a0; game_api.h types mmFree(void). */
                mmFree();
                idx -= 1;
            } while (idx != 0);
        }
        /* TODO: binary passes model->extra_gfx_list in $a0; game_api.h types mmFree(void). */
        mmFree();
    }

    /* TODO: binary passes model in $a0; game_api.h types mmFree(void). */
    mmFree();
}

s32 level_helper_42(BytePtr model_raw, s32 model_id) {
    OpaquePtr model_opaque = model_raw;
    JfgModelDef *model = model_opaque;
    OpaquePtr rom_tbl_raw = gEngineStateVar_183;
    const u16 *anim_range_tbl = rom_tbl_raw;
    OpaquePtr anim_id_buf_raw = gEngineStateVar_182;
    const s16 *loaded_anim_ids = anim_id_buf_raw;
    s32 range_idx;
    s32 start_anim;
    s32 end_anim;
    s32 anim_align;
    s32 load_size;
    s32 anim_idx;

    jfgRomLoadSection(JFG_MODEL_ROM_ANIM_SEC, gEngineStateVar_183, (u32)((model_id & ~3) * 2), 0x10U);
    range_idx = model_id & 3;
    start_anim = (s32)anim_range_tbl[range_idx] >> 1;
    end_anim = (s32)anim_range_tbl[range_idx + 1] >> 1;
    model->anim_count = (s8)(end_anim - start_anim);

    if (start_anim == end_anim) {
        return 0;
    }

    anim_align = start_anim & 3;
    load_size = (((s32)model->anim_count & ~3) + 4) * 2;
    if (anim_align != 0) {
        load_size += 8;
    }

    jfgRomLoadSection(JFG_MODEL_ROM_ANIMID_SEC, gEngineStateVar_182, (u32)((start_anim & ~3) * 2), (u32)load_size);

    model->anim_bone_map = level_helper_44(model_id);
    if (model->anim_bone_map == NULL) {
        return 1;
    }

    if (model->anim_on_demand == 0U) {
        model->anims = mmAlloc2((s32)model->anim_count * 4, JFG_MM_COLOR_MODEL);
    }
    model->anim_ids = mmAlloc2((s32)model->anim_count * 2, JFG_MM_COLOR_MODEL);

    if (model->anim_on_demand == 0U) {
        if (model->anims == NULL) {
            /* TODO: binary passes model->anim_bone_map in $a0; game_api.h types mmFree(void). */
            mmFree();
            return 1;
        }

        for (anim_idx = 0; anim_idx < (s32)model->anim_count; anim_idx++) {
            s16 global_anim_id = loaded_anim_ids[anim_align + anim_idx];
            model->anims[anim_idx] = level_helper_45(global_anim_id);
            if (model->anims[anim_idx] == NULL) {
                s32 free_idx;
                for (free_idx = 0; free_idx < anim_idx; free_idx++) {
                    OpaquePtr anim_opaque = model->anims[free_idx];
                    modFreeAnim(anim_opaque);
                }
                /* TODO: binary passes anims, anim_bone_map, and anim_ids in $a0; game_api.h types mmFree(void). */
                mmFree();
                mmFree();
                mmFree();
                model->anims = NULL;
                return 1;
            }
            model->anim_ids[anim_idx] = global_anim_id;
        }
    } else {
        for (anim_idx = 0; anim_idx < (s32)model->anim_count; anim_idx++) {
            model->anim_ids[anim_idx] = loaded_anim_ids[anim_align + anim_idx];
        }
    }

    return 0;
}

void level_helper_43(BytePtr inst_raw) {
    OpaquePtr inst_opaque = inst_raw;
    Wave3aCamLvlJfgModelInstance *inst = inst_opaque;
    JfgModelDef *model = inst->model;

    inst->anim_id[0] = 0U;
    inst->blend_step = 0;
    inst->blend_weight = 0;
    inst->anim_flags[0] = 0;
    inst->anim_prev_frame[0] = 0.0f;
    inst->anim_frame[0] = 0.0f;
    inst->anim_rate[0] = 0.0f;
    inst->anim_duration[0] = 0.0f;

    if (model->anim_count != 0) {
        JfgAnimFile *anim;

        if (model->anim_on_demand != 0U) {
            inst->anim_slots[0] = level_helper_45(model->anim_ids[0]);
            inst->anim_slots[1] = level_helper_45(inst->model->anim_ids[0]);
            anim = inst->anim_slots[0];
            inst->loaded_anim_ids[0] = inst->model->anim_ids[0];
            inst->loaded_anim_ids[1] = inst->model->anim_ids[0];
        } else {
            anim = model->anims[inst->anim_id[0]];
        }

        inst->anim_headers[0] = &anim->header;
        inst->anim_flags[0] = (s8)((u8)anim->flags_01 & 0xF0U);
        inst->anim_duration[0] = (f32)inst->anim_headers[0]->frame_count;
        if (inst->anim_flags[0] == 0) {
            inst->anim_duration[0] -= 1.0f;
        }

        inst->anim_flags[1] = inst->anim_flags[0];
        inst->anim_headers[1] = inst->anim_headers[0];
        inst->anim_id[1] = inst->anim_id[0];
        inst->anim_frame[1] = inst->anim_frame[0];
        inst->anim_duration[1] = inst->anim_duration[0];
        inst->anim_rate[1] = inst->anim_rate[0];
        inst->anim_prev_frame[1] = inst->anim_prev_frame[0];
    }
}

OpaquePtr level_helper_44(s32 model_id) {
    OpaquePtr tbl_raw = gEngineStateVar_186;
    const u32 *rom_offsets = tbl_raw;
    s32 pair_idx;
    u32 rom_offset;
    u32 data_size;
    OpaquePtr buf;

    jfgRomLoadSection(JFG_MODEL_ROM_BONE_SEC, gEngineStateVar_186, (u32)((model_id & ~1) * 4), 0x10U);
    pair_idx = model_id & 1;
    rom_offset = rom_offsets[pair_idx];
    data_size = rom_offsets[pair_idx + 1] - rom_offset;

    buf = mmAlloc2((s32)data_size, JFG_MM_COLOR_MODEL);
    if (buf == NULL) {
        return NULL;
    }

    jfgRomLoadSection(JFG_MODEL_ROM_BONEMAP_SEC, buf, rom_offset, data_size);
    return buf;
}
