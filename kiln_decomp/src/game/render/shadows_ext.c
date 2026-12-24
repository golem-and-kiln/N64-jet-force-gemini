/* Point-stream and line-trail display-list builders and particle integration helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b14.h"

void render_helper_43(BytePtr *dl_ptr, BytePtr *vtx_ptr, BytePtr *stream_raw) {
    OpaquePtr stream_opaque = stream_raw;
    Wave3bMenuRenderJfgPointStream *stream = stream_opaque;
    JfgGfxCommand *dl;
    JfgStreamVtx *vtx_out;
    s32 point_count;
    const JfgPointPolyPair *poly_pair;
    u32 tri_buffers[2];
    s32 tri_vtx_count;
    s32 vtx_cache_base;
    s32 phase;
    BytePtr dl_cursor;
    s32 vtx_cmd_len;
    s32 vtx_cmd_num;
    s32 ring_idx;

    if (stream->active_count < 2) {
        return;
    }

    dl = jfgBytePtrToGfxCmd(*dl_ptr);
    vtx_out = jfgBytePtrToStreamVtx(*vtx_ptr);
    point_count = stream->point_count;
    poly_pair = jfgGetPointPolyPair(point_count);
    tri_buffers[0] = poly_pair->even_tris;
    tri_buffers[1] = poly_pair->odd_tris;
    tri_vtx_count = (point_count == 2) ? 2 : (point_count * 2);
    vtx_cache_base = 0;
    phase = 0;

    dl_cursor = jfgGfxCmdToBytePtr(dl);
    texDPTextureX(&dl_cursor, stream->tex_ptr, JFG_TEX_DP_DEFAULT_FLAGS, (s32)(stream->tex_scale * 65536.0f));
    dl = jfgBytePtrToGfxCmd(dl_cursor);

    vtx_cmd_len = (point_count * 10) + 8;
    vtx_cmd_num = point_count * 8;

    for (ring_idx = 0; ring_idx < stream->active_count; ring_idx++) {
        Wave3bMenuRenderJfgParticle *particle = stream->particles[ring_idx];
        Vec3f scaled_pts[JFG_PART_MAX_RING_POINTS];
        Vec3f rotated_pts[JFG_PART_MAX_RING_POINTS];
        JfgStreamVtx *ring_vtx_start = vtx_out;
        u8 col_r = particle->color_r;
        u8 col_g = particle->color_g;
        u8 col_b = particle->color_b;
        u8 col_a = (u8)(((s32)particle->alpha_fp8 >> 8) & 0xFF);
        u32 seg0_vtx;
        s32 pt_idx;

        for (pt_idx = 0; pt_idx < point_count; pt_idx++) {
            scaled_pts[pt_idx].x = stream->ring_offsets[pt_idx].x * particle->scale_x;
            scaled_pts[pt_idx].y = stream->ring_offsets[pt_idx].y * particle->scale_x;
            scaled_pts[pt_idx].z = stream->ring_offsets[pt_idx].z * particle->scale_x;
        }

        pointListRPYTransform(point_count, &particle->rot, scaled_pts, rotated_pts);

        for (pt_idx = 0; pt_idx < point_count; pt_idx++) {
            vtx_out->x = (s16)(s32)(rotated_pts[pt_idx].x + particle->pos.x);
            vtx_out->y = (s16)(s32)(rotated_pts[pt_idx].y + particle->pos.y);
            vtx_out->z = (s16)(s32)(rotated_pts[pt_idx].z + particle->pos.z);
            vtx_out->r = col_r;
            vtx_out->g = col_g;
            vtx_out->b = col_b;
            vtx_out->a = col_a;
            vtx_out += 1;
        }

        seg0_vtx = jfgRenderToSegment0Addr(ring_vtx_start);
        dl->word0 = (((u32)(vtx_cmd_num | ((s32)seg0_vtx & 6)) & 0xFFU) << 16) |
                    JFG_DL_CMD_VTX |
                    (u32)((vtx_cmd_len | (vtx_cache_base << 9)) & 0xFFFF);
        dl->word1 = seg0_vtx;
        dl += 1;

        if (ring_idx > 0) {
            dl->word0 = (((u32)(((tri_vtx_count - 1) * 0x10) | 1) & 0xFFU) << 16) |
                        JFG_DL_CMD_TRI |
                        (u32)((tri_vtx_count * 0x10) & 0xFFFF);
            dl->word1 = tri_buffers[phase] + JFG_RENDER_KSEG0_WRAP_BASE;
            phase ^= 1;
            dl += 1;
        }

        vtx_cache_base = (vtx_cache_base != 0) ? 0 : point_count;
    }

    *dl_ptr = jfgGfxCmdToBytePtr(dl);
    *vtx_ptr = jfgStreamVtxToBytePtr(vtx_out);
}

void render_helper_44(BytePtr *dl_ptr, BytePtr *vtx_ptr) {
    Wave3bMenuRenderJfgPointStream *streams = jfgGetPointStreamsBase();
    s32 i;

    if (streams == NULL) {
        return;
    }

    for (i = 0; i < maxpointstreams; i++) {
        if (streams[i].active != 0U) {
            render_helper_43(dl_ptr, vtx_ptr, jfgPointStreamToArg(&streams[i]));
        }
    }
}

void render_helper_45(BytePtr *dl_ptr, BytePtr *vtx_ptr) {
    JfgLineStream *line_streams = jfgGetLineStreamsBase();
    JfgGfxCommand *dl;
    JfgStreamVtx *vtx_out;
    s32 i;

    if (line_streams == NULL) {
        return;
    }

    dl = jfgBytePtrToGfxCmd(*dl_ptr);
    vtx_out = jfgBytePtrToStreamVtx(*vtx_ptr);

    for (i = 0; i < maxlines; i++) {
        JfgLineStream *stream = &line_streams[i];
        if (stream->active != 0U) {
            s32 count = stream->particle_count;
            JfgStreamVtx *stream_vtx_start = vtx_out;

            if (count >= 2) {
                BytePtr dl_cursor;
                s32 total_verts;
                u32 seg0_vtx;
                s32 j;

                for (j = 0; j < count; j++) {
                    JfgLineNode *node = stream->nodes[j];
                    vtx_out[0].x = node->start_pos.x;
                    vtx_out[0].y = node->start_pos.y;
                    vtx_out[0].z = node->start_pos.z;
                    vtx_out[0].r = node->r;
                    vtx_out[0].g = node->g;
                    vtx_out[0].b = node->b;
                    vtx_out[0].a = node->alpha;

                    vtx_out[1].x = node->end_pos.x;
                    vtx_out[1].y = node->end_pos.y;
                    vtx_out[1].z = node->end_pos.z;
                    vtx_out[1].r = node->r;
                    vtx_out[1].g = node->g;
                    vtx_out[1].b = node->b;
                    vtx_out[1].a = node->alpha;

                    vtx_out += 2;
                }

                dl_cursor = jfgGfxCmdToBytePtr(dl);
                texDPTextureX(&dl_cursor, stream->tex_ptr, JFG_TEX_DP_DEFAULT_FLAGS, (s32)(stream->tex_scale * 65536.0f));
                dl = jfgBytePtrToGfxCmd(dl_cursor);

                count = stream->particle_count;
                total_verts = count * 2;
                seg0_vtx = jfgRenderToSegment0Addr(stream_vtx_start);

                dl->word0 = (((u32)((total_verts * 8) | ((s32)seg0_vtx & 6)) & 0xFFU) << 16) |
                            JFG_DL_CMD_VTX |
                            (u32)(((count * 0x14) + 8) & 0xFFFF);
                dl->word1 = seg0_vtx;
                dl += 1;

                dl->word0 = (((u32)(((total_verts - 3) * 0x10) | 1) & 0xFFU) << 16) |
                            JFG_DL_CMD_TRI |
                            (u32)(((total_verts - 2) * 0x10) & 0xFFFF);
                dl->word1 = jfgGetLineTriListSeg0Addr();
                dl += 1;
            }
        }
    }

    dl->word0 = JFG_DL_CMD_RDPPIPESYNC;
    dl->word1 = 0U;
    dl += 1;

    *dl_ptr = jfgGfxCmdToBytePtr(dl);
    *vtx_ptr = jfgStreamVtxToBytePtr(vtx_out);
}

void render_helper_46(OpaquePtr emitter_raw) {
    JfgPartEmitter *emitter = emitter_raw;
    u8 stream_idx = emitter->stream_idx;

    if (stream_idx != 0xFFU) {
        JfgPartTypeEntry *part_type = jfgGetPartTypeEntry(emitter->part_id);
        if ((part_type->type_and_subtype >> 4) == JFG_PART_TYPE_STREAM) {
            Wave3bMenuRenderJfgPointStream *streams = jfgGetPointStreamsBase();
            Wave3bMenuRenderJfgPointStream *stream = &streams[stream_idx];
            if (stream->active_count != JFG_PART_STREAM_MAX_POINTS) {
                /* TODO: game_api.h declares render_helper_46 with 1 arg instead of (owner, emitter). */
                Wave3bMenuRenderJfgParticle *new_particle = render_helper_36(NULL, emitter_raw, -1);
                if (new_particle != NULL) {
                    stream->particles[stream->active_count] = new_particle;
                    stream->active_count += 1;
                }
            }
        }
    }
}

void render_helper_47(OpaquePtr particle_raw) {
    Wave3bMenuRenderJfgParticle *particle = particle_raw;
    JfgParticleOwnerObj *owner;
    s32 step;

    for (step = 0; step < gEngineStateVar_477; step++) {
        particle->local_pos.x += particle->vel.x;
        particle->local_pos.y += particle->vel.y;
        particle->vel.y -= particle->gravity;
        particle->local_pos.z += particle->vel.z;
        particle->rot.x = (s16)(particle->rot.x + particle->rot_vel.x);
        particle->rot.y = (s16)(particle->rot.y + particle->rot_vel.y);
        particle->rot.z = (s16)(particle->rot.z + particle->rot_vel.z);
        particle->scale_x += particle->scale_rate;
    }

    owner = particle->owner;
    particle->pos.x = particle->local_pos.x;
    particle->pos.y = particle->local_pos.y;
    particle->pos.z = particle->local_pos.z;
    if (owner != NULL) {
        particle->pos.x += owner->pos.x;
        particle->pos.y += owner->pos.y;
        particle->pos.z += owner->pos.z;
    }
}

void render_helper_48(OpaquePtr particle_raw) {
    Wave3bMenuRenderJfgParticle *particle = particle_raw;
    JfgParticleOwnerObj *owner;
    s32 step;

    for (step = 0; step < gEngineStateVar_477; step++) {
        particle->rot.x = (s16)(particle->rot.x + particle->rot_vel.x);
        particle->rot.y = (s16)(particle->rot.y + particle->rot_vel.y);
        particle->rot.z = (s16)(particle->rot.z + particle->rot_vel.z);
        particle->scale_x += particle->scale_rate;
    }

    particle->pos.x = 0.0f;
    particle->pos.y = -particle->speed_or_dist;
    particle->pos.z = 0.0f;
    pointListRPYTransform(1, &particle->rot, &particle->pos, &particle->pos);

    owner = particle->owner;
    particle->pos.x += particle->local_pos.x;
    particle->pos.y += particle->local_pos.y;
    particle->pos.z += particle->local_pos.z;
    if (owner != NULL) {
        particle->pos.x += owner->pos.x;
        particle->pos.y += owner->pos.y;
        particle->pos.z += owner->pos.z;
    }
}
