/* AI navigation region line-crossing/point queries, level change trigger, and clone shadow lifecycle operations. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b30.h"

s32 DoesLineCrossRegion(
    f32 start_x,
    f32 start_z,
    f32 end_x,
    f32 end_z,
    u32 region_addr,
    OpaquePtr result_raw,
    s32 skip_edge_idx,
    u8 start_region_idx
) {
    Wave7ModsAiJfgAiRegion *start_region = jfgGetRegionPtr((s32)start_region_idx);
    u32 region_base = (u32)gMod003_squadstidyeventlist_data_6;
    Wave7ModsAiJfgAiRegion *region = jfgRegionFromAddr(region_addr);
    JfgAiRegionCrossInfo *result = result_raw;
    u8 hit_region_idx = 0U;
    Wave7ModsAiJfgAiRegion *hit_region = NULL;
    JfgAiRegionVertex *hit_vert = NULL;
    u8 hit_edge_idx = 0U;

    if ((region_addr < region_base) ||
        (gMod003_squadstidyeventlist_bss_2 < ((s32)(region_addr - region_base) / JFG_AI_REGION_STRIDE)) ||
        (region->vert_count < JFG_AI_REGION_MIN_VERTICES)) {
        return 0;
    }

    jfgSetRegionQueryRoots(region->root_bsp, region->edges);
    gMod003_squadstidyeventlist_bss_37 = (s32)start_x;
    gMod003_squadstidyeventlist_bss_38 = (s32)start_z;
    gMod003_squadstidyeventlist_bss_39 = (s32)end_x;
    gMod003_squadstidyeventlist_bss_40 = (s32)end_z;
    gMod003_squadstidyeventlist_bss_50 = -1;
    gMod003_squadstidyeventlist_bss_47 = result_raw;

    squadstidyeventlist_step_106(start_x, start_z, end_x, end_z, region->root_bsp);
    if (gMod003_squadstidyeventlist_bss_50 == -1) {
        return 0;
    }

    if (result == NULL) {
        return 1;
    }

    hit_region_idx = jfgReadHitRegionIdx();
    result->hit_x = (s16)gMod003_squadstidyeventlist_bss_48;
    result->hit_z = (s16)gMod003_squadstidyeventlist_bss_49;
    result->edge_idx = gMod003_squadstidyeventlist_bss_51;
    result->region_idx = hit_region_idx;

    hit_region = jfgGetRegionPtr((s32)hit_region_idx);
    squadstidyeventlist_step_59(
        hit_region,
        (s32)result->edge_idx,
        &result->adj_edge_a,
        &result->adj_edge_b
    );

    if (skip_edge_idx != JFG_AI_REGION_NO_SKIP_EDGE) {
        JfgAiRegionVertex *skip_vert = &start_region->verts[skip_edge_idx];
        s32 start_ix = gMod003_squadstidyeventlist_bss_37;
        s32 start_iz = gMod003_squadstidyeventlist_bss_38;

        if ((start_ix == (s32)skip_vert->x) && (start_iz == (s32)skip_vert->z)) {
            f32 mid_x = (f32)(((gMod003_squadstidyeventlist_bss_48 - start_ix) >> 1) + start_ix);
            f32 mid_z = (f32)(((gMod003_squadstidyeventlist_bss_49 - start_iz) >> 1) + start_iz);

            if (IsPointInRegion(mid_x, mid_z, region) == 0) {
                result->hit_x = skip_vert->x;
                result->edge_idx = (u8)skip_edge_idx;
                result->hit_z = skip_vert->z;
                result->region_idx = start_region_idx;
                squadstidyeventlist_step_59(
                    start_region,
                    skip_edge_idx & 0xFF,
                    &result->adj_edge_a,
                    &result->adj_edge_b
                );
                result->extra_flag = 0;
                return 1;
            }
        }
    }

    hit_edge_idx = result->edge_idx;
    hit_vert = &hit_region->verts[hit_edge_idx];
    if ((gMod003_squadstidyeventlist_bss_48 == (s32)hit_vert->x) &&
        (gMod003_squadstidyeventlist_bss_49 == (s32)hit_vert->z)) {
        result->extra_flag = 1;
    } else {
        result->adj_edge_a = hit_edge_idx;
        result->edge_idx = JFG_AI_REGION_EDGE_NONE;
        result->extra_flag = 0;
    }

    return 1;
}

s32 IsPointInRegionIdx(s32 region_idx) {
    /* TODO: game_api.h omits the two leading f32 (x, z) passthrough parameters ($f12, $f14). */
    Wave7ModsAiJfgAiRegion *region = jfgRegionFromAddr(jfgGetRegionAddrByIdx(region_idx));

    return IsPointInRegion(0.0f, 0.0f, region);
}

s32 DoesLineCrossRegionIdx(
    s32 end_x_bits,
    s32 end_z_bits,
    s32 region_idx,
    f32 result_word,
    f32 skip_edge_word,
    u8 start_region_idx
) {
    /* TODO: game_api.h omits leading (start_x, start_z) and mis-types remaining arguments. */
    u32 region_addr = jfgGetRegionAddrByIdx(region_idx);
    f32 end_x = jfgS32BitsToF32(end_x_bits);
    f32 end_z = jfgS32BitsToF32(end_z_bits);
    OpaquePtr result_ptr = jfgF32BitsToOpaque(result_word);
    s32 skip_edge_idx = jfgF32BitsToS32(skip_edge_word);

    return DoesLineCrossRegion(0.0f, 0.0f, end_x, end_z, region_addr, result_ptr, skip_edge_idx, start_region_idx);
}

void squadsChangeLevel(s32 level_id, s32 delay_ticks) {
    if (gMod003_squadstidyeventlist_bss_31 == 0) {
        gMod003_squadstidyeventlist_bss_29 = delay_ticks;
        gMod003_squadstidyeventlist_bss_30 = level_id;
        gMod003_squadstidyeventlist_bss_31 = 1;
    }
}

void _AutoInit00003(void) {
    squadsInitAIArrays(GlobalStartOfRomdefList, GlobalSizeOfRomdefList);
}

s32 cloneSetupShadow(OpaquePtr obj_raw) {
    JfgCloneOwnerObj *owner = obj_raw;
    JfgCloneShadowLink *shadow_link = owner->shadow_link_50;
    JfgCloneShadow *shadow = shadow_link->shadow_1C;
    JfgCloneModelInst *model_inst = NULL;
    s8 shadow_model_idx = 0;
    JfgShadowTexHeader *tex_hdr = NULL;

    if (clonesetupshadow_step_3(owner, shadow) == 0) {
        return 0;
    }

    shadow->fixed_scale_AC = 1.0f;
    model_inst = owner->model_insts_6C[owner->model_idx_3A];
    shadow->model_inst_60 = model_inst;

    shadow_model_idx = owner->obj_def_40->shadow_model_idx_60;
    if (shadow_model_idx >= 0) {
        shadow->shadow_model_inst_64 = owner->model_insts_6C[shadow_model_idx];
    } else {
        shadow->shadow_model_inst_64 = model_inst;
    }

    if (model_inst->model_data_00->sphere_count_2F != 0U) {
        shadow->size_mode_BA = JFG_CLONE_SIZE_MODE_SPHERES;
    }

    clonesetupshadow_step_4(owner, shadow, JFG_CLONE_SHADOW_GFX_FLAGS, JFG_CLONE_SHADOW_GFX_ALPHA);

    tex_hdr = jfgGetShadowTexHeader(shadow);
    tex_hdr->width_00 = JFG_CLONE_SHADOW_TEX_WIDTH;
    tex_hdr->height_01 = JFG_CLONE_SHADOW_TEX_HEIGHT;
    tex_hdr->format_02 = JFG_CLONE_SHADOW_TEX_FORMAT;
    tex_hdr->tex_flags_03 = 0U;
    tex_hdr->mipmap_count_04 = 0U;
    tex_hdr->tex_param_05 = 0U;
    tex_hdr->flags_06 = 0;
    tex_hdr->ref_count = 1;
    tex_hdr->tile_words_0A = 0x38;
    tex_hdr->palette_addr_0C = jfgGetCloneShadowPaletteAddr();
    tex_hdr->anim_timer_10 = 0;
    tex_hdr->frame_count = 0;
    tex_hdr->frame_step = 0;
    tex_hdr->frame_size_16 = JFG_CLONE_SHADOW_TEX_SCALE_Q;
    tex_hdr->loop_flag = 0U;
    tex_hdr->is_compressed = 0U;
    tex_hdr->palette_fmt_1A = 0U;
    tex_hdr->tex_param_1B = 0U;
    tex_hdr->clamp_s_mode = 2U;
    tex_hdr->mask_s_1D = 0U;
    tex_hdr->clamp_t_mode = 2U;
    tex_hdr->mask_t_1F = 0U;

    shadow->tex_header_04 = tex_hdr;
    shadow->scale_00 = shadow_link->scale_00;
    shadow->flags_0C = (u8)(shadow_link->flags_0C | JFG_CLONE_SHADOW_FLAG_ENABLED);
    shadow->max_lights_0D = shadow_link->max_lights_0D;
    shadow->active_flag_0F = 0U;
    shadow->rot_x_08 = 0;
    shadow->rot_y_0A = 0;
    shadow->shadow_layer_0E = shadow_link->shadow_layer_0E;

    return 1;
}

void cloneTasksQueueAndWait(void) {
    JfgCloneShadow **tasks = jfgGetCloneTaskQueue();
    JfgCloneShadow *last_shadow = NULL;
    s32 msg = 0;
    s32 i = 0;
    s32 count = (s32)jfgGetCloneTaskCount();

    while (i < count) {
        JfgCloneShadow *shadow = tasks[i];
        JfgCloneShadow *prev_shadow = (i > 0) ? tasks[i - 1] : NULL;

        if (shadow->task_state_B9 != 0) {
            rcpFast3d(
                jfgOpaqueToWord(shadow->dl_buf_28),
                jfgOpaqueToWord(shadow->dl_end_30),
                JFG_CLONE_SHADOW_RCP_TASK_TYPE,
                jfgOpaqueToWord(shadow->tex_buf_20)
            );
            shadow->task_state_B9 = 0;
            if (prev_shadow != NULL) {
                clonesetupshadow_step_5(prev_shadow);
            }
            osRecvMesg(&cloneDoneMsgQueue, &msg, 1);
            count = (s32)jfgGetCloneTaskCount();
        }
        last_shadow = shadow;
        i++;
    }

    if (last_shadow != NULL) {
        clonesetupshadow_step_5(last_shadow);
    }
    jfgSetCloneTaskCount(0);
}

void cloneDelete(OpaquePtr shadow_raw) {
    JfgCloneShadow *shadow = shadow_raw;
    s32 i = 0;

    /* TODO: game_api.h types mmFree(void); binary passes shadow->alloc_24,
     * shadow->dl_buf_28, shadow->mtx_buf_2C, shadow->extra_alloc_34, and
     * shadow->extra_ptrs_38[i] in $a0. */
    mmFree();
    mmFree();
    mmFree();

    if (shadow->extra_alloc_34 != NULL) {
        mmFree();
    }

    if (shadow->gfx_model_68 != NULL) {
        modFreeModel(shadow->gfx_model_68);
    }

    for (i = 0; i < (s32)shadow->extra_count_B8; i++) {
        mmFree();
    }
}
