/* Jet Force Gemini render module (rdp_state): implements object light-source setup, glow lights, light tables, and vertex lighting loops. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b13.h"

static u8 lightEvalDirectionalIntensity(const JfgObjLightSource *light, s32 dot, s32 clamp_exclusive) {
    if (dot < 0) {
        return light->min_intensity;
    }
    if (clamp_exclusive != 0) {
        if (dot >= light->dot_max) {
            return light->max_intensity;
        }
    } else if (dot > light->dot_max) {
        return light->max_intensity;
    }
    return (u8)(((dot * light->intensity_scale) >> 14) + (s32)light->min_intensity);
}

static const u8 *lightStoreVertexRun(
    JfgPartVertex *out_verts,
    const u8 *stream,
    u32 entry_word,
    u8 lit_r,
    u8 lit_g,
    u8 lit_b,
    s32 write_alpha
) {
    u32 primary_idx = entry_word & 0xFFFU;
    u32 extra_count = (entry_word >> 12) & 0xFU;
    u32 k;

    out_verts[primary_idx].r = lit_r;
    out_verts[primary_idx].g = lit_g;
    out_verts[primary_idx].b = lit_b;
    if (write_alpha != 0) {
        out_verts[primary_idx].a = (u8)JFG_LIGHT_BYTE_MAX;
    }

    if (extra_count == 0U) {
        return stream + 4;
    }

    {
        u32 advance_bytes = ((extra_count * 12U) + 39U) >> 3;
        u64 packed_indices = lightReadBeU64(stream + 4);

        for (k = 0U; k < extra_count; k++) {
            u32 extra_idx = (u32)((packed_indices >> 52) & 0xFFFULL);
            out_verts[extra_idx].r = lit_r;
            out_verts[extra_idx].g = lit_g;
            out_verts[extra_idx].b = lit_b;
            if (write_alpha != 0) {
                out_verts[extra_idx].a = (u8)JFG_LIGHT_BYTE_MAX;
            }
            packed_indices <<= 12;
        }
        return stream + advance_bytes;
    }
}

void lightSetupLightSources(OpaquePtr obj_raw) {
    JfgLightObj *obj = obj_raw;
    s32 i;

    for (i = 0; i < (s32)obj->type_info->num_lights; i++) {
        obj->light_handles[i] = lightAddObjLightAdapter(obj, &obj->type_info->light_descs[i]);
    }
}

void lightSetupFlareSources(OpaquePtr obj_raw) {
    JfgLightObj *obj = obj_raw;
    s32 i;

    for (i = 0; i < (s32)obj->type_info->num_flares; i++) {
        obj->flare_handles[i] = lightAddFlareAdapter(obj, &obj->type_info->flare_descs[i]);
    }
}

s32 lightInitObjectLighting(OpaquePtr obj_raw, OpaquePtr light_state_raw) {
    JfgLightObj *obj = obj_raw;
    JfgObjLightingState *light_state = light_state_raw;
    const JfgLightLevel *level = lightGetLevelPtr();
    const JfgLightObjTypeInfo *type_info = obj->type_info;
    s32 state_size = 0;
    s32 i;

    obj->light_state = light_state_raw;
    if (type_info->light_mode == JFG_LIGHT_MODE_DIRECTIONAL) {
        light_state->light_count = 1;
        if (level->use_level_light != 0U) {
            lightSetPrimaryLight(
                &light_state->primary_light,
                (s32)level->light_min,
                (s32)level->light_max,
                level->sun_pitch,
                (s16)(level->sun_yaw + 0x8000),
                0
            );
        } else {
            lightSetPrimaryLight(
                &light_state->primary_light,
                (s32)(u8)(s32)(type_info->light_min_f * 255.0f),
                (s32)(u8)(s32)(type_info->light_max_f * 255.0f),
                type_info->light_pitch,
                type_info->light_yaw,
                (s32)type_info->light_shift
            );
        }
        state_size = JFG_LIGHT_DEFAULT_STATE_SIZE;
        for (i = 0; i < 7; i++) {
            light_state->color_params[i] = (u8)JFG_LIGHT_BYTE_MAX;
        }
        light_state->blend_scale = 1.0f;
    } else if (type_info->light_mode == JFG_LIGHT_MODE_UNLIT) {
        light_state->color_params[0] = (u8)JFG_LIGHT_BYTE_MAX;
        light_state->color_params[1] = (u8)JFG_LIGHT_BYTE_MAX;
        light_state->color_params[2] = (u8)JFG_LIGHT_BYTE_MAX;
        light_state->color_params[3] = 0U;
        state_size = JFG_LIGHT_UNLIT_STATE_SIZE;
        light_state->blend_scale = 1.0f;
    }

    return (state_size & ~3) + 4;
}

void lightAdjustGlowingLight(OpaquePtr obj_raw) {
    JfgLightObj *obj = obj_raw;
    const JfgGlowLightDesc *glow = obj->glow_desc;
    JfgLightFlareDesc desc = {0};

    desc.flags = JFG_LIGHT_GLOW_FLAGS;
    desc.size_byte = glow->size_byte;
    desc.offset.x = (f32)glow->pos_x;
    desc.offset.y = (f32)glow->pos_y;
    desc.offset.z = (f32)glow->pos_z;
    desc.r = glow->r;
    desc.g = glow->g;
    desc.b = glow->b;
    desc.a = glow->a;
    desc.sprite_id = JFG_LIGHT_GLOW_SPRITE_ID;
    desc.vis_dist = (s16)glow->vis_dist;
    desc.flash_dist = (s16)((s32)((u32)glow->vis_dist * (u32)glow->flash_pct) / 100);
    desc.joint_idx = -1;
    desc.init_visible = 0U;

    obj->glow_handle = camlightAdd(0, &desc);
}

s32 lightKillGlowingLight(void) {
    camlightDelete(NULL);
    return 1;
}

void lightSingleLight(
    s32 vtx_base_addr,
    s32 *stream_ptr,
    OpaquePtr light_raw,
    s32 joint_normals_addr,
    s32 src_vtx_base_addr
) {
    JfgPartVertex *out_verts = lightVertsFromAddr(vtx_base_addr);
    const u8 *stream = lightStreamAsBytes(stream_ptr);
    const JfgObjLightSource *light = light_raw;
    u8 count;

    while ((count = stream[0]) != 0U) {
        u8 joint_idx = stream[1];
        const s8 *joint_dir = lightJointNormalsAt(joint_normals_addr, (s32)joint_idx * 3);
        s32 lx = joint_dir[0];
        s32 ly = joint_dir[1];
        s32 lz = joint_dir[2];

        stream += 2;
        while (count > 0U) {
            u32 entry_word = lightReadBeU32(stream);
            const JfgLightSrcVtx *src_vtx = lightSrcVtxAt(src_vtx_base_addr, entry_word >> 16);
            s32 dot = (lx * (s32)src_vtx->nx) + (ly * (s32)src_vtx->ny) + (lz * (s32)src_vtx->nz);
            u8 intensity = lightEvalDirectionalIntensity(light, dot, 0);
            u8 lit_r = (u8)(((u32)src_vtx->r * (u32)intensity) >> 8);
            u8 lit_g = (u8)(((u32)src_vtx->g * (u32)intensity) >> 8);
            u8 lit_b = (u8)(((u32)src_vtx->b * (u32)intensity) >> 8);

            count--;
            stream = lightStoreVertexRun(out_verts, stream, entry_word, lit_r, lit_g, lit_b, 1);
        }
    }
}

void lightTwoLightsFull(
    s32 vtx_base_addr,
    s32 *stream_ptr,
    s32 joint_normals_addr,
    s32 num_joints,
    OpaquePtr light0_raw,
    OpaquePtr light1_raw,
    s32 src_vtx_base_addr
) {
    JfgPartVertex *out_verts = lightVertsFromAddr(vtx_base_addr);
    const u8 *stream = lightStreamAsBytes(stream_ptr);
    const JfgObjLightSource *light0 = light0_raw;
    const JfgObjLightSource *light1 = light1_raw;
    s32 light_stride = num_joints * 3;
    u8 count;

    while ((count = stream[0]) != 0U) {
        u8 joint_idx = stream[1];
        s32 joint_off = (s32)joint_idx * 3;
        const s8 *dir0 = lightJointNormalsAt(joint_normals_addr, joint_off);
        const s8 *dir1 = lightJointNormalsAt(joint_normals_addr, joint_off + light_stride);
        s32 l0x = dir0[0];
        s32 l0y = dir0[1];
        s32 l0z = dir0[2];
        s32 l1x = dir1[0];
        s32 l1y = dir1[1];
        s32 l1z = dir1[2];

        stream += 2;
        while (count > 0U) {
            u32 entry_word = lightReadBeU32(stream);
            const JfgLightSrcVtx *src_vtx = lightSrcVtxAt(src_vtx_base_addr, entry_word >> 16);
            s32 dot0 = (l0x * (s32)src_vtx->nx) + (l0y * (s32)src_vtx->ny) + (l0z * (s32)src_vtx->nz);
            s32 dot1 = (l1x * (s32)src_vtx->nx) + (l1y * (s32)src_vtx->ny) + (l1z * (s32)src_vtx->nz);
            u8 inten0 = lightEvalDirectionalIntensity(light0, dot0, 1);
            u8 inten1 = lightEvalDirectionalIntensity(light1, dot1, 1);
            const u8 *tbl_entry = &light1->light_table[(u32)(inten1 & 0xFEU) * 2U];
            u8 max_r = (tbl_entry[0] < inten0) ? inten0 : tbl_entry[0];
            u8 max_g = (tbl_entry[1] < inten0) ? inten0 : tbl_entry[1];
            u8 max_b = (tbl_entry[2] < inten0) ? inten0 : tbl_entry[2];
            u8 lit_r = (u8)(((u32)max_r * (u32)src_vtx->r) >> 8);
            u8 lit_g = (u8)(((u32)max_g * (u32)src_vtx->g) >> 8);
            u8 lit_b = (u8)(((u32)max_b * (u32)src_vtx->b) >> 8);

            count--;
            stream = lightStoreVertexRun(out_verts, stream, entry_word, lit_r, lit_g, lit_b, 0);
        }
    }
}

void lightTwoLights(s32 vtx_base_addr, s32 *stream_ptr, s32 joint_normals_addr, s32 num_joints) {
    /* TODO: game_api.h omits (OpaquePtr light0_raw, OpaquePtr light1_raw, s32 src_vtx_base_addr) on stack 0x10..0x18($sp); use lightTwoLightsFull once updated. */
    (void)vtx_base_addr;
    (void)stream_ptr;
    (void)joint_normals_addr;
    (void)num_joints;
}

void lightMultiLight(
    s32 vtx_base_addr,
    s32 *stream_ptr,
    OpaquePtr lights_raw,
    s32 src_vtx_base_addr,
    s32 joint_normals_addr,
    s32 num_joints,
    s32 num_lights
) {
    JfgPartVertex *out_verts = lightVertsFromAddr(vtx_base_addr);
    const u8 *stream = lightStreamAsBytes(stream_ptr);
    const JfgObjLightSource *lights = lights_raw;
    s32 light_stride = num_joints * 3;
    u8 count;

    while ((count = stream[0]) != 0U) {
        u8 joint_idx = stream[1];
        s32 joint_off = (s32)joint_idx * 3;
        u8 remaining = count;

        stream += 2;
        while (remaining > 0U) {
            u32 entry_word = lightReadBeU32(stream);
            const JfgLightSrcVtx *src_vtx = lightSrcVtxAt(src_vtx_base_addr, entry_word >> 16);
            const s8 *joint_dir0 = lightJointNormalsAt(joint_normals_addr, joint_off);
            s32 dot0 = ((s32)joint_dir0[0] * (s32)src_vtx->nx)
                + ((s32)joint_dir0[1] * (s32)src_vtx->ny)
                + ((s32)joint_dir0[2] * (s32)src_vtx->nz);
            u8 max_r = lightEvalDirectionalIntensity(&lights[0], dot0, 1);
            u8 max_g = max_r;
            u8 max_b = max_r;
            s32 light_idx;
            u8 lit_r;
            u8 lit_g;
            u8 lit_b;

            for (light_idx = 1; light_idx < num_lights; light_idx++) {
                const s8 *joint_dir_i = lightJointNormalsAt(joint_normals_addr, joint_off + (light_idx * light_stride));
                s32 dot_i = ((s32)joint_dir_i[0] * (s32)src_vtx->nx)
                    + ((s32)joint_dir_i[1] * (s32)src_vtx->ny)
                    + ((s32)joint_dir_i[2] * (s32)src_vtx->nz);
                u8 inten_i = lightEvalDirectionalIntensity(&lights[light_idx], dot_i, 1);
                const u8 *tbl_entry = &lights[light_idx].light_table[(u32)(inten_i & 0xFEU) * 2U];

                if (max_r < tbl_entry[0]) {
                    max_r = tbl_entry[0];
                }
                if (max_g < tbl_entry[1]) {
                    max_g = tbl_entry[1];
                }
                if (max_b < tbl_entry[2]) {
                    max_b = tbl_entry[2];
                }
            }

            lit_r = (u8)(((u32)src_vtx->r * (u32)max_r) >> 8);
            lit_g = (u8)(((u32)src_vtx->g * (u32)max_g) >> 8);
            lit_b = (u8)(((u32)src_vtx->b * (u32)max_b) >> 8);

            remaining--;
            stream = lightStoreVertexRun(out_verts, stream, entry_word, lit_r, lit_g, lit_b, 0);
        }
    }
}

void lightCreateLightTable(s32 step_r, s32 step_g, s32 step_b, s32 *out_table) {
    s32 base_rb = (step_r << 16) | step_b;
    s32 base_g = step_g << 8;
    s32 accum_rb = base_rb;
    s32 accum_g = base_g;
    s32 i;

    for (i = 0; i < JFG_LIGHT_TABLE_LEN; i++) {
        out_table[i] = (s32)(((u32)accum_rb & 0xFF00FF00U) | ((u32)accum_g & 0x00FF00FFU));
        accum_rb += base_rb * 2;
        accum_g += base_g * 2;
    }
}

void lightMakeJointPositions(
    s32 num_lights,
    OpaquePtr lights_raw,
    s32 num_joints,
    OpaquePtr matrices_raw,
    OpaquePtr out_normals_raw
) {
    const JfgObjLightSource *lights = lights_raw;
    const Mtx44 *matrices = matrices_raw;
    s8 *out_normals = out_normals_raw;
    s32 light_stride = num_joints * 3;
    s32 j;
    s32 i;

    if ((num_lights == 0) || (num_joints == 0)) {
        return;
    }

    for (j = 0; j < num_joints; j++) {
        const Mtx44 *mtx = &matrices[j];
        f32 m00 = mtx->m[0][0];
        f32 m01 = mtx->m[0][1];
        f32 m02 = mtx->m[0][2];
        f32 m10 = mtx->m[1][0];
        f32 m11 = mtx->m[1][1];
        f32 m12 = mtx->m[1][2];
        f32 m20 = mtx->m[2][0];
        f32 m21 = mtx->m[2][1];
        f32 m22 = mtx->m[2][2];
        s8 *dst = out_normals + (j * 3);

        for (i = 0; i < num_lights; i++) {
            f32 lx = lights[i].dir.x;
            f32 ly = lights[i].dir.y;
            f32 lz = lights[i].dir.z;
            f32 tx = (lx * m00) + (ly * m01) + (lz * m02);
            f32 ty = (lx * m10) + (ly * m11) + (lz * m12);
            f32 tz = (lx * m20) + (ly * m21) + (lz * m22);
            f32 len_sq = (tx * tx) + (ty * ty) + (tz * tz);

            if (len_sq <= 0.0f) {
                dst[0] = (s8)JFG_LIGHT_NORMAL_SCALE;
                dst[1] = 0;
                dst[2] = 0;
            } else {
                if (len_sq != JFG_LIGHT_NORMAL_SCALE) {
                    f32 inv_len = JFG_LIGHT_NORMAL_SCALE / sqrtf(len_sq);
                    tx *= inv_len;
                    ty *= inv_len;
                    tz *= inv_len;
                }
                dst[0] = (s8)(s32)tx;
                dst[1] = (s8)(s32)ty;
                dst[2] = (s8)(s32)tz;
            }
            dst += light_stride;
        }
    }
}
