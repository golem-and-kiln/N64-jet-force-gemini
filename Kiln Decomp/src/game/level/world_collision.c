/* Player throw/weapon spawn helpers, mood clamping, and 3D model cache/loader. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b11.h"

/* Aborts a partially initialized model load, rolls back cache slot counts, and frees resources. */
static OpaquePtr modAbortModelLoad(JfgModel *model, s32 grew_active, s32 reused_free) {
    OpaquePtr model_raw = model;

    if (grew_active != 0) {
        gEngineStateVar_179 -= 1;
    }
    if (reused_free != 0) {
        gEngineStateVar_181 += 1;
    }
    level_helper_41(model_raw);
    return NULL;
}

/* Releases or spawns a held throwable object for the player and triggers throw audio/voice. */
s32 level_helper_34(
    s32 player_obj_word,
    OpaquePtr player_state_raw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    s32 launch_param,
    s32 launch_mode,
    s32 launch_submode
) {
    JfgPlayerStateSlice *player_state = player_state_raw;
    OpaquePtr player_obj = modS32ToOpaque(player_obj_word);
    OpaquePtr held_raw = player_state->held_obj;
    s32 launched = 0;

    if (held_raw != NULL) {
        JfgSpawnedObjHeader *held_obj = held_raw;

        if (held_obj->obj_type == JFG_OBJ_TYPE_HELD_THROWABLE) {
            modInvokeHeldObjCallback(held_raw, rot_x, rot_y, launch_param);
            player_state->held_obj = NULL;
            launched = 1;
        } else {
            controlEmptyPlayersHand(player_obj);
        }
    }

    if (launched == 0) {
        JfgSpawnObjSetup setup = { 0 };
        OpaquePtr spawned_raw;

        setup.type_id = JFG_OBJ_TYPE_SPAWN_BOMB;
        setup.pos_x = (s16)(s32)pos_x;
        setup.pos_y = (s16)(s32)pos_y;
        setup.pos_z = (s16)(s32)pos_z;
        setup.param_0A = rot_x;
        setup.param_0C = rot_y;
        setup.param_0E.bytes.b0 = (s8)launch_mode;
        setup.param_0E.bytes.b1 = (s8)launch_submode;
        setup.param_10.i = launch_param;
        setup.owner_obj = player_obj_word;

        if ((player_state->mode_01 == JFG_PLAYER_MODE_LUPUS) ||
            (player_state->mode_01 == JFG_PLAYER_MODE_FLOYD)) {
            setup.owner_obj = 0;
            launched = 1;
        }

        spawned_raw = objSetupObject(&setup.type_id, 1);
        if (spawned_raw != NULL) {
            JfgSpawnedObjHeader *spawned = spawned_raw;

            spawned->link_3C = 0;
            if (setup.owner_obj != 0) {
                player_state->held_obj = spawned_raw;
            }
        }
    }

    if (launched == 0) {
        return 0;
    }

    if (player_state->snd_handle != 0) {
        /* TODO: binary passes player_state->snd_handle in $a0; game_api.h types amSndStop(void). */
        amSndStop();
    }
    amSndPlay(JFG_SND_THROW_LAUNCH, &player_state->snd_handle);
    player_state->active_snd_id = JFG_SND_THROW_LAUNCH;
    charSpeak(player_obj, 2);
    return 1;
}

/* Spawns a projectile object for the player and increments weapon shot telemetry. */
void level_helper_35(
    s32 player_obj_word,
    s32 unused_param,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed_param,
    s32 scale_param
) {
    JfgSpawnObjSetup setup = { 0 };
    OpaquePtr player_obj = modS32ToOpaque(player_obj_word);
    OpaquePtr spawned_raw;

    (void)unused_param;

    setup.type_id = JFG_OBJ_TYPE_SPAWN_SHOT;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.param_0A = (s16)(scale_param * 6);
    setup.param_0C = rot_x;
    setup.param_0E.s16_val = rot_y;
    setup.param_10.f = speed_param;
    setup.owner_obj = player_obj_word;

    spawned_raw = objSetupObject(&setup.type_id, 1);
    if (spawned_raw != NULL) {
        JfgSpawnedObjHeader *spawned = spawned_raw;

        amSndPlay(JFG_SND_SHOT_FIRE, NULL);
        charSpeak(player_obj, 2);
        spawned->link_3C = 0;
        mainIncreaseWeaponShots(JFG_WEAPON_SHOT_STAT_ID);
    }
}

/* Adjusts a signed 16-bit mood component toward zero (0x8000 flag) or adds and clamps to [-0x8000, 0x7FFF]. */
s32 level_helper_36(s32 value, s32 delta) {
    if (delta == 0) {
        return value;
    }

    if (((u32)delta & JFG_MOOD_RETURN_MASK) == JFG_MOOD_RETURN_BIT) {
        s32 step = delta & JFG_MOOD_STEP_MASK;

        if (value < 0) {
            value += step;
            return (value > 0) ? 0 : value;
        }
        value -= step;
        return (value < 0) ? 0 : value;
    }

    value += delta;
    if (value < JFG_MOOD_MIN) {
        value = JFG_MOOD_MIN;
    }
    if (value > JFG_MOOD_MAX) {
        value = JFG_MOOD_MAX;
    }
    return value;
}

/* Copies (byte_count + 1) >> 1 halfwords from src to dst and returns 0. */
s32 level_helper_37(u16 *src, BytePtr dst, s32 byte_count) {
    s32 remaining = (byte_count + 1) >> 1;
    u16 *dst_u16 = modBytesAsU16Ptr(dst);

    if (remaining != 0) {
        do {
            remaining -= 1;
            *dst_u16++ = *src++;
        } while (remaining != 0);
    }
    return remaining;
}

/* Allocates global model cache tables, animation scratch buffers, and loads the ROM model offset table. */
void modInitModels(void) {
    const s32 *rom_offsets;
    s32 count = 0;
    BytePtr anim_buf;

    modSetModelCache(mmAlloc(JFG_MOD_CACHE_ALLOC_BYTES, JFG_MOD_MM_TAG_PERM));
    gEngineStateVar_178 = mmAlloc(JFG_MOD_FREE_STACK_BYTES, JFG_MOD_MM_TAG_PERM);
    gEngineStateVar_179 = 0;
    gEngineStateVar_181 = 0;
    gEngineStateVar_194 = mmAlloc(JFG_MOD_DL_SCRATCH_BYTES, JFG_MOD_MM_TAG_PERM);

    modSetRomOffsetTable(piRomLoad(JFG_MOD_ROM_FILE_TABLE));
    rom_offsets = modGetRomOffsetTable();
    gEngineStateVar_180 = 0;

    if (rom_offsets[0] != -1) {
        s32 idx = 1;

        do {
            gEngineStateVar_180 = idx;
            count = idx;
            idx = count + 1;
        } while (rom_offsets[idx] != -1);
    }
    gEngineStateVar_180 = count - 1;

    anim_buf = mmAlloc(JFG_MOD_ANIM_BUF_BYTES, JFG_MOD_MM_TAG_PERM);
    modSetAnimWorkBuffers(anim_buf);
    modSetAnimScratchBuffer(mmAlloc(JFG_MOD_ANIM_SCRATCH_BYTES, JFG_MOD_MM_TAG_PERM));
    gEngineStateVar_187 = mmAlloc(JFG_MOD_ANIM_CACHE_BYTES, JFG_MOD_MM_TAG_PERM);
    gEngineStateVar_188 = 0;
}

/* Loads or retrieves a cached 3D model and returns a newly instantiated static or animated handle. */
OpaquePtr modLoadModel(s32 model_id, s32 anim_flags) {
    s32 instance_flag = model_id & JFG_MOD_INSTANCE_FLAG;
    s32 clean_id = model_id ^ instance_flag;
    JfgModelCacheEntry *cache = modGetModelCache();
    s32 *free_slots = modGetFreeSlotStack();
    const s32 *rom_offsets = modGetRomOffsetTable();
    s32 slot_idx;
    s32 reused_free = 0;
    s32 grew_active = 0;
    s32 rom_start;
    s32 comp_size;
    s32 uncomp_size;
    BytePtr model_bytes;
    OpaquePtr model_opaque;
    JfgModel *model;
    BytePtr comp_buf;
    s32 tex_idx;
    s32 batch_idx;
    OpaquePtr inst;

    if (clean_id >= gEngineStateVar_180) {
        clean_id = 0;
    }
    if (antsasmrpants != 0) {
        if (clean_id == JFG_MOD_MR_PANTS_SRC_A) {
            clean_id = JFG_MOD_MR_PANTS_DST_A;
        }
        if (clean_id == JFG_MOD_MR_PANTS_SRC_B) {
            clean_id = JFG_MOD_MR_PANTS_DST_B;
        }
    }

    for (slot_idx = 0; slot_idx < gEngineStateVar_179; slot_idx++) {
        if (clean_id == cache[slot_idx].model_id) {
            JfgModel *cached = cache[slot_idx].model;
            OpaquePtr cached_raw = cached;

            if (instance_flag != 0) {
                inst = level_helper_39(cached_raw);
            } else {
                inst = level_helper_40(cached_raw, anim_flags & 3);
            }
            if (inst != NULL) {
                cached->ref_count += 1;
                if (instance_flag == 0) {
                    level_helper_43(inst);
                }
            }
            return inst;
        }
    }

    if (gEngineStateVar_181 > 0) {
        gEngineStateVar_181 -= 1;
        reused_free = 1;
        slot_idx = free_slots[gEngineStateVar_181];
    } else {
        slot_idx = gEngineStateVar_179;
        grew_active = 1;
        gEngineStateVar_179 += 1;
    }

    rom_start = rom_offsets[clean_id];
    comp_size = rom_offsets[clean_id + 1] - rom_start;
    uncomp_size = modModelUncompressSizeROM((u32)rom_start) + JFG_MOD_UNCOMP_PADDING;
    model_bytes = mmAlloc2(uncomp_size, JFG_MOD_MM_TAG_TEMP);
    if (model_bytes == NULL) {
        if (reused_free != 0) {
            gEngineStateVar_181 += 1;
        }
        if (grew_active != 0) {
            gEngineStateVar_179 -= 1;
        }
        return NULL;
    }

    model_opaque = model_bytes;
    model = model_opaque;
    comp_buf = (model_bytes + uncomp_size) - comp_size;
    modRomLoadModelSection(comp_buf, (u32)rom_start);
    modRzipUncompress(comp_buf, model_bytes);

    if (model->num_lods != 0) {
        model->lod_dls = mmAlloc2((model->num_lods * 4) + 4, JFG_MOD_MM_TAG_TEMP);
        if (model->lod_dls == NULL) {
            if (reused_free != 0) {
                gEngineStateVar_181 += 1;
            }
            if (grew_active != 0) {
                gEngineStateVar_179 -= 1;
            }
            return NULL;
        }
    } else {
        model->lod_dls = NULL;
    }

    model->textures = modRelocateOffset(model_bytes, model->textures);
    model->vertices = modRelocateOffset(model_bytes, model->vertices);
    model->triangles = modRelocateOffset(model_bytes, model->triangles);
    model->batches = modRelocateOffset(model_bytes, model->batches);
    model->lod_thresholds = modRelocateOffset(model_bytes, model->lod_thresholds);
    model->attach_list_0 = modRelocateOffset(model_bytes, model->attach_list_0);
    model->attach_list_1 = modRelocateOffset(model_bytes, model->attach_list_1);
    model->attach_list_2 = modRelocateOffset(model_bytes, model->attach_list_2);
    model->block_6C = modRelocateOffset(model_bytes, model->block_6C);
    if (model->block_70 != NULL) {
        model->block_70 = modRelocateOffset(model_bytes, model->block_70);
    }
    model->anim_data = NULL;
    model->block_68 = modRelocateOffset(model_bytes, model->block_68);
    if (model->bone_data != NULL) {
        model->bone_data = modRelocateOffset(model_bytes, model->bone_data);
    }

    model->ref_count = 1;
    model->num_anims = 0;
    model->gfx_buf_60 = NULL;
    model->anims = NULL;
    model->tex_anims = NULL;
    model->dl_opaque = NULL;
    model->dl_xlu = NULL;

    for (tex_idx = 0; tex_idx < (s32)model->num_textures; tex_idx++) {
        OpaquePtr loaded_tex = texLoadTexture(model->textures[tex_idx].tex_id);

        model->textures[tex_idx].tex_ptr = loaded_tex;
        if (loaded_tex == NULL) {
            s32 clear_idx;

            for (clear_idx = 0; clear_idx < tex_idx; clear_idx++) {
                texFreeTexture(model->textures[clear_idx].tex_ptr);
                model->textures[clear_idx].tex_ptr = NULL;
            }
            for (; clear_idx < (s32)model->num_textures; clear_idx++) {
                model->textures[clear_idx].tex_ptr = NULL;
            }
            return modAbortModelLoad(model, grew_active, reused_free);
        }
    }

    for (batch_idx = 0; batch_idx < (s32)model->num_batches; batch_idx++) {
        u8 batch_tex = model->batches[batch_idx].tex_idx;

        if ((batch_tex != JFG_MOD_NO_TEX) && ((s32)batch_tex >= (s32)model->num_textures)) {
            return modAbortModelLoad(model, grew_active, reused_free);
        }
    }

    if (level_helper_42(model_bytes, clean_id) != 0) {
        return modAbortModelLoad(model, grew_active, reused_free);
    }

    if (model->has_tex_anim != 0) {
        model->tex_anims = mmAlloc2((s32)model->num_textures * 8, JFG_MOD_MM_TAG_TEMP);
        if (model->tex_anims == NULL) {
            return modAbortModelLoad(model, grew_active, reused_free);
        }
    }

    if (model->num_lods != 0) {
        s32 group_start = 0;
        s32 lod_idx;

        for (lod_idx = 0; lod_idx < model->num_lods; lod_idx++) {
            s32 group_end = (s32)model->lod_thresholds[lod_idx] - 1;

            makeModelGfx(&model->lod_dls[lod_idx], model_bytes, 0, 0, group_start, group_end, 0);
            group_start = group_end + 1;
        }
        makeModelGfx(&model->lod_dls[lod_idx], model_bytes, 0, 0, group_start, JFG_MOD_NO_TEX, 0);
    } else {
        model->gfx_tex_anim_count = makeModelGfx(&model->dl_opaque, model_bytes, 0, 0, 0, JFG_MOD_NO_TEX, 0);
        if (model->dl_opaque == NULL) {
            return modAbortModelLoad(model, grew_active, reused_free);
        }
        makeModelGfx(&model->dl_xlu, model_bytes, JFG_MOD_FLAG_XLU_PASS, 0, 0, JFG_MOD_NO_TEX, 0);
        if (model->dl_xlu == NULL) {
            return modAbortModelLoad(model, grew_active, reused_free);
        }
    }

    if (instance_flag != 0) {
        inst = level_helper_39(model_bytes);
    } else {
        inst = level_helper_40(model_bytes, anim_flags & 3);
    }
    if (inst == NULL) {
        return modAbortModelLoad(model, grew_active, reused_free);
    }

    if (instance_flag == 0) {
        level_helper_43(inst);
    }

    cache[slot_idx].model_id = clean_id;
    cache[slot_idx].model = model;
    if (gEngineStateVar_179 >= JFG_MOD_CACHE_CAPACITY) {
        return modAbortModelLoad(model, grew_active, reused_free);
    }
    return inst;
}

/* Initializes count consecutive 4x4 floating-point matrices to identity. */
void level_helper_38(s8 count, BytePtr mtx_buf) {
    Mtx44 *mtx = modBytesAsMtx44(mtx_buf);
    s32 remaining = count;

    while (remaining > 0) {
        remaining -= 1;
        mtx->m[0][0] = 1.0f;
        mtx->m[0][1] = 0.0f;
        mtx->m[0][2] = 0.0f;
        mtx->m[0][3] = 0.0f;
        mtx->m[1][0] = 0.0f;
        mtx->m[1][1] = 1.0f;
        mtx->m[1][2] = 0.0f;
        mtx->m[1][3] = 0.0f;
        mtx->m[2][0] = 0.0f;
        mtx->m[2][1] = 0.0f;
        mtx->m[2][2] = 1.0f;
        mtx->m[2][3] = 0.0f;
        mtx->m[3][0] = 0.0f;
        mtx->m[3][1] = 0.0f;
        mtx->m[3][2] = 0.0f;
        mtx->m[3][3] = 1.0f;
        mtx++;
    }
}

/* Allocates a static model instance with an inline copy of the model's vertex buffer. */
OpaquePtr level_helper_39(BytePtr model_raw) {
    OpaquePtr model_opaque = model_raw;
    JfgModel *model = model_opaque;
    s32 vtx_bytes = (s32)model->num_vertices * JFG_MOD_VTX_STRIDE;
    BytePtr inst_bytes = mmAlloc2(vtx_bytes + JFG_MOD_INST_HEADER_BYTES, JFG_MOD_MM_TAG_INST);

    if (inst_bytes != NULL) {
        OpaquePtr inst_opaque = inst_bytes;
        JfgStaticModelInst *inst = inst_opaque;
        BytePtr vtx_dst = inst_bytes + JFG_MOD_INST_HEADER_BYTES;

        inst->model = model;
        inst->vertices = vtx_dst;
        inst->mode_0A = 2;
        inst->flags_0B = 0;
        inst->state_0C = 0;
        level_helper_37(model->vertices, vtx_dst, vtx_bytes);
        return inst_opaque;
    }
    return NULL;
}
