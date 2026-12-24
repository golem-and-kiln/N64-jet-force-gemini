/* Jet Force Gemini wake and water-ripple trail setup and teardown routines. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b03.h"

OpaquePtr ai_helper_1(s32 single_strip, f32 duration_sec, f32 start_width, f32 end_width, s32 tex_id, f32 scroll_speed) {
    s32 duration_frames = (s32)(duration_sec * 60.0f);
    s32 half_steps = (duration_frames + 5) >> 1;
    s32 step_count = half_steps * 2;
    s32 vtx_buf_count = (single_strip == 0) ? 4 : 2;
    s32 vtx_buf_bytes = step_count * (s32)sizeof(JfgWakeVtx);
    s32 tri_buf_bytes = step_count * (s32)sizeof(JfgWakeTri);
    s32 seg_buf_bytes = half_steps * (s32)sizeof(JfgWakeSegment);
    s32 node_buf_bytes = half_steps * (s32)sizeof(JfgWakeNode);
    s32 total_size = (s32)sizeof(JfgWakeTrail) + seg_buf_bytes + node_buf_bytes + (vtx_buf_count * vtx_buf_bytes) + (tri_buf_bytes * 2);
    JfgWakeTrail *trail = mmAlloc2(total_size, JFG_WAKE_MM_TAG);
    OpaquePtr data_cursor;
    JfgWakeTri *tri_cursor;
    JfgWakeVtx *vtx_cursor;
    u32 masked_frames;
    s32 buf_idx;
    s32 elem_idx;

    if (trail == NULL) {
        return NULL;
    }

    data_cursor = trail + 1;
    tri_cursor = data_cursor;
    trail->tris[0] = tri_cursor;
    trail->tris[1] = tri_cursor + step_count;

    data_cursor = trail->tris[1] + step_count;
    trail->segments = data_cursor;
    trail->vtx_buffers[2] = NULL;

    data_cursor = trail->segments + half_steps;
    trail->nodes = data_cursor;
    trail->vtx_buffers[3] = NULL;

    data_cursor = trail->nodes + half_steps;
    vtx_cursor = data_cursor;
    for (buf_idx = 0; buf_idx < vtx_buf_count; buf_idx++) {
        trail->vtx_buffers[buf_idx] = vtx_cursor + (buf_idx * step_count);
    }

    trail->texture = texLoadTexture(tex_id);
    if (trail->texture == NULL) {
        /* TODO: binary passes trail in $a0; game_api.h types mmFree(void). */
        mmFree();
        return NULL;
    }

    trail->flags = (single_strip != 0) ? 1 : 0;
    trail->frame_idx = 0;
    trail->max_nodes = (u8)half_steps;
    trail->alpha = 0;
    trail->start_width = start_width;
    trail->duration_frames = (u8)duration_frames;

    masked_frames = (u32)duration_frames & 0xFFU;
    trail->uv_step = (s16)(((s32)(trail->texture->height - 1) << 8) / (s32)masked_frames);
    trail->width_step = (end_width - start_width) / (f32)masked_frames;

    for (buf_idx = 0; buf_idx < vtx_buf_count; buf_idx++) {
        JfgWakeVtx *vtx_buf = trail->vtx_buffers[buf_idx];
        for (elem_idx = 0; elem_idx < step_count; elem_idx++) {
            vtx_buf[elem_idx].r = 0xFF;
            vtx_buf[elem_idx].g = 0xFF;
            vtx_buf[elem_idx].b = 0xFF;
        }
    }

    for (buf_idx = 0; buf_idx < 2; buf_idx++) {
        JfgWakeTri *tri_buf = trail->tris[buf_idx];
        for (elem_idx = 0; elem_idx < step_count; elem_idx++) {
            tri_buf[elem_idx].cmd = JFG_WAKE_TRI_CMD;
        }
    }

    trail->scroll_pos = 0;
    trail->segment_count = 0;
    trail->head_idx = 0;
    trail->tail_idx = 0;
    trail->node_count = 0;
    trail->scroll_speed = (s16)(s32)((scroll_speed * 256.0f) / 60.0f);

    return trail;
}

s32 wakeSetupRipple(OpaquePtr obj_raw, s32 ripple_buf_addr) {
    JfgWakeObject *obj = obj_raw;
    s32 align_rem = ripple_buf_addr & 7;
    s32 align_pad = (align_rem != 0) ? (8 - align_rem) : 0;
    s32 total_size = align_pad + mmAlign4((s32)sizeof(JfgWakeRipple));
    JfgWakeRipple *ripple = wakeRippleAtAddress(ripple_buf_addr + align_pad);
    JfgWakeObjDef *obj_def = obj->rom_def;
    Wave2MemAiJfgTextureHeader *tex;
    s16 tex_w;
    s16 tex_h;
    s32 buf_idx;
    s32 vtx_idx;

    obj->ripple = ripple;
    tex = texLoadTexture((s32)obj_def->ripple_tex_id);
    ripple->texture = tex;
    if (tex == NULL) {
        return 0;
    }

    tex_w = (s16)(((s32)tex->width - 1) << 5);
    tex_h = (s16)(((s32)tex->height - 1) << 5);

    ripple->tris[0].cmd = JFG_WAKE_TRI_CMD;
    ripple->tris[0].v0 = 0;
    ripple->tris[0].s0 = tex_w;
    ripple->tris[0].t0 = 0;
    ripple->tris[0].v1 = 1;
    ripple->tris[0].s1 = 0;
    ripple->tris[0].t1 = 0;
    ripple->tris[0].v2 = 2;
    ripple->tris[0].s2 = tex_w;
    ripple->tris[0].t2 = tex_h;

    ripple->tris[1].cmd = JFG_WAKE_TRI_CMD;
    ripple->tris[1].v0 = 1;
    ripple->tris[1].s0 = 0;
    ripple->tris[1].t0 = 0;
    ripple->tris[1].v1 = 2;
    ripple->tris[1].s1 = tex_w;
    ripple->tris[1].t1 = tex_h;
    ripple->tris[1].v2 = 3;
    ripple->tris[1].s2 = 0;
    ripple->tris[1].t2 = tex_h;

    for (buf_idx = 0; buf_idx < 2; buf_idx++) {
        for (vtx_idx = 0; vtx_idx < 4; vtx_idx++) {
            ripple->vtx_buffers[buf_idx][vtx_idx].r = 0xFF;
            ripple->vtx_buffers[buf_idx][vtx_idx].g = 0xFF;
            ripple->vtx_buffers[buf_idx][vtx_idx].b = 0xFF;
            ripple->vtx_buffers[buf_idx][vtx_idx].a = 0xFF;
        }
    }

    ripple->frame_idx = 0;
    ripple->active = 0;
    ripple->alpha = 0;
    ripple->scroll_pos = 0;
    ripple->scroll_speed = obj_def->ripple_scroll_speed;
    ripple->radius = obj_def->ripple_radius;

    trackPolyHeight(obj->pos.x, obj->pos.z, &ripple->ground_y, JFG_WAKE_POLY_HEIGHT_FLAGS);
    ripple->trail = NULL;
    if (obj_def->trail_mode != -1) {
        ripple->trail = ai_helper_1(
            (s32)obj_def->trail_mode,
            obj_def->trail_duration,
            obj_def->trail_start_width,
            obj_def->trail_end_width,
            (s32)obj_def->trail_tex_id,
            (f32)obj_def->trail_scroll_speed
        );
    }

    return total_size;
}

void ai_helper_2(OpaquePtr trail_raw) {
    JfgWakeTrail *trail = trail_raw;

    if (trail->texture != NULL) {
        texFreeTexture(trail->texture);
    }
    /* TODO: binary passes trail in $a0; game_api.h types mmFree(void). */
    mmFree();
}

void wakeFreeRipple(OpaquePtr ripple_raw) {
    JfgWakeRipple *ripple = ripple_raw;

    if (ripple->texture != NULL) {
        texFreeTexture(ripple->texture);
    }
    if (ripple->trail != NULL) {
        ai_helper_2(ripple->trail);
    }
}
