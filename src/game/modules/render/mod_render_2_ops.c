/* Window volumetric light-beam mesh builder/renderer and beam object initializer. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b10.h"

s16 windowMakeBeams(
    OpaquePtr obj_raw,
    f32 light_x,
    f32 light_y,
    f32 light_z,
    f32 outer_radius,
    f32 inner_radius,
    f32 alpha_scale
) {
    JfgWindowFxObject *obj = obj_raw;
    JfgWindowFxState *state = obj->state;
    JfgWindowModelRef *model_ref = obj->part_slots[obj->model_slot_idx];
    JfgWindowModelData *model;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 cx;
    f32 sx;
    f32 cy;
    f32 sy;
    f32 cz;
    f32 sz;
    f32 x1;
    f32 z1;
    f32 y2;
    f32 z2;
    f32 local_x;
    f32 local_y;
    f32 neg_lz;
    f32 neg_lz_sq;
    f32 obj_scale;
    f32 scaled_max_len;
    f32 len_falloff;
    f32 alpha_falloff;
    s16 vertex_count;
    JfgBeamVertex *dst_verts;
    const JfgBeamVertex *src_verts;
    s32 i;

    if (model_ref == NULL) {
        return 0;
    }
    model = model_ref->model;
    if (model == NULL) {
        return 0;
    }

    dx = light_x - obj->pos.x;
    dy = light_y - obj->pos.y;
    dz = light_z - obj->pos.z;

    cx = Cosf(-obj->rot_x);
    sx = Sinf((u32)(s32)(-obj->rot_x));
    x1 = (dx * cx) + (dz * sx);
    z1 = (dz * cx) - (dx * sx);

    cy = Cosf(-obj->rot_y);
    sy = Sinf((u32)(s32)(-obj->rot_y));
    y2 = (dy * cy) - (z1 * sy);
    z2 = (z1 * cy) + (dy * sy);

    cz = Cosf(-obj->rot_z);
    sz = Sinf((u32)(s32)(-obj->rot_z));
    local_x = (x1 * cz) - (y2 * sz);
    local_y = (y2 * cz) + (x1 * sz);

    obj_scale = obj->scale;
    scaled_max_len = (f32)state->max_beam_len / obj_scale;
    if (inner_radius < outer_radius) {
        f32 radius_span = outer_radius - inner_radius;

        len_falloff = scaled_max_len / radius_span;
        alpha_falloff = alpha_scale / radius_span;
    } else {
        len_falloff = 0.0f;
        alpha_falloff = 0.0f;
    }

    state->buf_index ^= 1U;
    dst_verts = state->vert_bufs[state->buf_index];
    src_verts = model->vertices;
    vertex_count = model->vertex_count;
    model_ref->vert_buf = dst_verts;
    obj->active_verts = dst_verts;

    if (vertex_count == 0) {
        return 0;
    }

    neg_lz = -z2;
    neg_lz_sq = neg_lz * neg_lz;

    for (i = 0; i < vertex_count; i++) {
        f32 vert_dx = ((f32)src_verts[i].x * obj_scale) - local_x;
        f32 vert_dy = ((f32)src_verts[i].y * obj_scale) - local_y;
        f32 dist_sq = (vert_dx * vert_dx) + (vert_dy * vert_dy) + neg_lz_sq;

        if (src_verts[i].z == 0) {
            if (dist_sq < (inner_radius * inner_radius)) {
                dst_verts[i].a = (alpha_scale < 0.0f) ? 0xFFU : (u8)(u32)alpha_scale;
            } else if (dist_sq < (outer_radius * outer_radius)) {
                dst_verts[i].a = (u8)(s32)((outer_radius - sqrtf(dist_sq)) * alpha_falloff);
            } else {
                dst_verts[i].a = 0U;
            }
        } else if (dist_sq < (outer_radius * outer_radius)) {
            f32 dist = sqrtf(dist_sq);
            f32 extrude_scale = dist;

            if (dist > 0.0f) {
                if (dist < inner_radius) {
                    extrude_scale = scaled_max_len / dist;
                } else {
                    extrude_scale = ((outer_radius - dist) * len_falloff) / dist;
                }
            }
            dst_verts[i].x = (s16)((s32)src_verts[i].x + (s32)(vert_dx * extrude_scale));
            dst_verts[i].y = (s16)((s32)src_verts[i].y + (s32)(vert_dy * extrude_scale));
            dst_verts[i].z = (s16)(s32)(neg_lz * extrude_scale);
        } else {
            dst_verts[i].x = src_verts[i].x;
            dst_verts[i].y = src_verts[i].y;
            dst_verts[i].z = 0;
        }
    }

    return 0;
}

void windowDrawBeams(BytePtr *dl_cursor, OpaquePtr obj_raw) {
    JfgWindowFxObject *obj = obj_raw;
    JfgWindowFxState *state = obj->state;
    JfgWindowModelRef *model_ref = obj->part_slots[obj->model_slot_idx];
    JfgWindowModelData *model = model_ref->model;
    JfgBeamVertex *verts;
    JfgWindowBatch *batches;
    OpaquePtr tex;
    s32 has_tex;
    s16 batch_count;
    s16 i;

    camPushModelMtx(dl_cursor, NULL, jfgBeamAddrWord(obj_raw), 1.0f, 0.0f);
    jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_MODELDL, 0U);

    batch_count = model->batch_count;
    verts = state->vert_bufs[state->buf_index];
    if (verts == NULL) {
        verts = model->vertices;
    }
    batches = model->batches;

    if (batches[0].tex_idx == JFG_WINDOW_NO_TEX) {
        tex = NULL;
        has_tex = 0;
    } else {
        tex = model->textures[batches[0].tex_idx].tex;
        has_tex = 1;
    }

    texDPTextureX(dl_cursor, tex, JFG_WINDOW_TEX_MODE, 0);
    jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_SETPRIMCOLOR, JFG_BEAM_COLOR_WHITE);
    jfgBeamEmitGfxCmd(dl_cursor, JFG_BEAM_GFX_SETENVCOLOR, JFG_BEAM_COLOR_ENV_MASK);

    for (i = 0; i < batch_count; i++) {
        const JfgWindowBatch *batch = &batches[i];
        const JfgWindowBatch *next_batch = &batches[i + 1];

        if ((batch->flags & JFG_WINDOW_BATCH_SKIP_FLAG) == 0) {
            s16 vtx_start = batch->vtx_start;
            s16 tri_start = batch->tri_start;
            s32 vtx_count = next_batch->vtx_start - vtx_start;
            s32 tri_count = next_batch->tri_start - tri_start;
            u32 vtx_seg = jfgBeamToSeg0(&verts[vtx_start]);
            u32 vtx_flags = (((u32)(vtx_count * 8)) | (vtx_seg & 6U)) & 0xFFU;
            u32 tri_seg = jfgBeamToSeg0(&model->tris[tri_start]);
            u32 tri_flags = (((u32)((tri_count - 1) * 0x10)) | (u32)has_tex) & 0xFFU;

            jfgBeamEmitGfxCmd(
                dl_cursor,
                (vtx_flags << 16) | JFG_BEAM_GFX_VTX_BASE | (((u32)((vtx_count * 0xA) + 8)) & 0xFFFFU),
                vtx_seg
            );
            jfgBeamEmitGfxCmd(
                dl_cursor,
                (tri_flags << 16) | JFG_BEAM_GFX_TRI_BASE | (((u32)(tri_count * 0x10)) & 0xFFFFU),
                tri_seg
            );
        }
    }

    camRestoreModelMtx(dl_cursor);
    jfgBeamEmitGfxCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
}

void beamInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 reload) {
    JfgBeamObject *obj = obj_raw;
    const JfgBeamSetup *setup = setup_raw;
    JfgBeamState *state = obj->state;
    f32 param_scale;
    s32 buf_idx;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->rot_z = (s16)(setup->rot_z_shifted << 6);
    obj->scale = gMod076_beamdraw_data_8;

    state->offset.x = (f32)setup->offset_x * 10.0f;
    state->offset.y = (f32)setup->offset_y * 10.0f;
    state->offset.z = (f32)setup->offset_z * 10.0f;
    state->width = (f32)setup->width_units * 10.0f;
    state->height = (f32)setup->height_units * 10.0f;
    state->beam_length = (f32)setup->beam_length_units * 10.0f;

    param_scale = gMod076_beamdraw_data_9;
    state->scale_x = (f32)setup->scale_x_units * param_scale;
    state->scale_y = (f32)setup->scale_y_units * param_scale;
    state->min_dist = (f32)setup->min_dist_units * param_scale;
    state->max_dist = (f32)setup->max_dist_units * param_scale;
    state->color_r = setup->color_r;
    state->color_g = setup->color_g;
    state->color_b = setup->color_b;
    state->color_a = setup->color_a;
    state->config_flags = setup->config_flags;

    for (buf_idx = 0; buf_idx < 2; buf_idx++) {
        s32 vert_idx;

        for (vert_idx = 0; vert_idx < JFG_BEAM_MAX_VERTS; vert_idx++) {
            if (vert_idx < JFG_BEAM_QUAD_VERTS) {
                state->verts[buf_idx][vert_idx].r = 0xFFU;
                state->verts[buf_idx][vert_idx].g = 0xFFU;
                state->verts[buf_idx][vert_idx].b = 0xFFU;
                state->verts[buf_idx][vert_idx].a = setup->color_a;
            } else {
                state->verts[buf_idx][vert_idx].r = setup->color_r;
                state->verts[buf_idx][vert_idx].g = setup->color_g;
                state->verts[buf_idx][vert_idx].b = setup->color_b;
                state->verts[buf_idx][vert_idx].a = 0U;
            }
        }
    }

    if (reload == 0) {
        state->buf_index = 0U;
        state->draw_flags = 0U;
    }

    beamControl(obj_raw);
}
