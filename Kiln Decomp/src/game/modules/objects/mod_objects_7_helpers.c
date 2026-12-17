/* Track collision plane/bevel generation, special group scan, and audio bank/sequence relocation. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b32.h"

s16 trackinit_step_3(OpaquePtr block_raw) {
    JfgB32TrackBlock *block = block_raw;
    s32 plane_count = 0;
    s32 initial_plane_count;
    s32 group_idx;

    for (group_idx = 0; group_idx < block->group_count; group_idx++) {
        const JfgB32TrackGroup *group = &block->groups[group_idx];
        s16 start_tri = group->start_tri;
        s16 end_tri = block->groups[group_idx + 1].start_tri;
        s16 base_vtx = group->base_vtx;
        s16 tri_idx;

        for (tri_idx = start_tri; tri_idx < end_tri; tri_idx++) {
            const JfgB32TrackTri *tri = &block->tris[tri_idx];
            const JfgB32TrackVertex *v0;
            const JfgB32TrackVertex *v1;
            const JfgB32TrackVertex *v2;
            f32 v0x;
            f32 v0y;
            f32 v0z;
            f32 v1x;
            f32 v1y;
            f32 v1z;
            f32 v2x;
            f32 v2y;
            f32 v2z;
            f32 dx10;
            f32 dy10;
            f32 dz10;
            f32 dx21;
            f32 dy21;
            f32 dz21;
            f32 nx;
            f32 ny;
            f32 nz;
            f32 norm_len;
            JfgB32TrackPlane *plane;

            if ((tri->flags & JFG_TRACK_TRI_FLAG_NO_COLLIDE) != 0U) {
                continue;
            }

            v0 = &block->vertices[tri->vtx_idx[0] + base_vtx];
            v1 = &block->vertices[tri->vtx_idx[1] + base_vtx];
            v2 = &block->vertices[tri->vtx_idx[2] + base_vtx];

            v0x = (f32)v0->x;
            v0y = (f32)v0->y;
            v0z = (f32)v0->z;
            v1x = (f32)v1->x;
            v1y = (f32)v1->y;
            v1z = (f32)v1->z;
            v2x = (f32)v2->x;
            v2y = (f32)v2->y;
            v2z = (f32)v2->z;

            dx10 = v1x - v0x;
            dy10 = v1y - v0y;
            dz10 = v1z - v0z;
            dx21 = v2x - v1x;
            dy21 = v2y - v1y;
            dz21 = v2z - v1z;

            nx = (dy10 * dz21) - (dz10 * dy21);
            ny = (dz10 * dx21) - (dx10 * dz21);
            nz = (dx10 * dy21) - (dy10 * dx21);

            norm_len = sqrtf((nx * nx) + (ny * ny) + (nz * nz));
            if (norm_len > 0.0f) {
                nx /= norm_len;
                ny /= norm_len;
                nz /= norm_len;
            }

            block->tri_collision_flags[tri_idx] = 0U;
            plane = &block->planes[plane_count];
            plane->nx = nx;
            plane->ny = ny;
            plane->nz = nz;
            plane->d = -((v0x * nx) + (v0y * ny) + (v0z * nz));
            plane_count++;
        }
    }

    if (nohitsflag != 0) {
        return (s16)plane_count;
    }

    initial_plane_count = plane_count;
    for (group_idx = 0; group_idx < block->group_count; group_idx++) {
        const JfgB32TrackGroup *group = &block->groups[group_idx];
        s16 base_vtx = group->base_vtx;
        s16 start_tri = group->start_tri;
        s16 end_tri = block->groups[group_idx + 1].start_tri;
        s16 tri_idx;

        if ((group->flags & JFG_TRACK_GROUP_FLAG_SKIP_BEVEL) != 0U) {
            continue;
        }

        for (tri_idx = start_tri; tri_idx < end_tri; tri_idx++) {
            JfgB32TrackTri *tri = &block->tris[tri_idx];
            u16 tri_plane_idx;
            const JfgB32TrackPlane *tri_plane;
            f32 tri_nx;
            f32 tri_ny;
            f32 tri_nz;
            s32 edge;

            if ((tri->flags & JFG_TRACK_TRI_FLAG_NO_COLLIDE) != 0U) {
                continue;
            }

            tri_plane_idx = block->tri_edges[tri_idx].plane_idx;
            tri_plane = &block->planes[tri_plane_idx];
            tri_nx = tri_plane->nx;
            tri_ny = tri_plane->ny;
            tri_nz = tri_plane->nz;

            for (edge = 0; edge < 3; edge++) {
                s32 next_edge = (edge + 1 < 3) ? (edge + 1) : 0;
                s32 opp_edge = (next_edge + 1 < 3) ? (next_edge + 1) : 0;
                s32 va_idx = (s32)tri->vtx_idx[edge] + base_vtx;
                s32 vb_idx = (s32)tri->vtx_idx[next_edge] + base_vtx;
                s32 vc_idx = (s32)tri->vtx_idx[opp_edge] + base_vtx;
                u16 adj_tri_idx = block->tri_edges[tri_idx].adj_tri[edge];
                const JfgB32TrackPlane *adj_plane;
                JfgB32TrackVertex *va;
                JfgB32TrackVertex *vb;
                f32 vax;
                f32 vay;
                f32 vaz;
                f32 vbx;
                f32 vby;
                f32 vbz;
                f32 avg_nx;
                f32 avg_ny;
                f32 avg_nz;
                f32 tip_x;
                f32 tip_y;
                f32 tip_z;
                f32 eb_x;
                f32 eb_y;
                f32 eb_z;
                f32 et_x;
                f32 et_y;
                f32 et_z;
                f32 bnx;
                f32 bny;
                f32 bnz;
                f32 blen;
                JfgB32TrackPlane *bevel;

                if ((s32)adj_tri_idx >= initial_plane_count) {
                    continue;
                }

                va = &block->vertices[va_idx];
                vb = &block->vertices[vb_idx];

                if (((tri->flags & JFG_TRACK_TRI_FLAG_LINK_A) != 0U) &&
                    ((block->tris[adj_tri_idx].flags & JFG_TRACK_TRI_FLAG_LINK_B) != 0U)) {
                    s32 matched_edge = trackinit_step_4(block, (s32)adj_tri_idx, va, vb);
                    tri->flags &= (u8)~JFG_TRACK_TRI_FLAG_LINK_A;
                    block->tri_collision_flags[adj_tri_idx] |= (u8)(1U << (matched_edge + 3));
                } else if (((tri->flags & JFG_TRACK_TRI_FLAG_LINK_B) != 0U) &&
                           ((block->tris[adj_tri_idx].flags & JFG_TRACK_TRI_FLAG_LINK_A) != 0U)) {
                    block->tris[adj_tri_idx].flags &= (u8)~JFG_TRACK_TRI_FLAG_LINK_A;
                    block->tri_collision_flags[tri_idx] |= (u8)(1U << (edge + 3));
                }

                adj_plane = &block->planes[adj_tri_idx];
                avg_nx = adj_plane->nx + tri_nx;
                avg_ny = adj_plane->ny + tri_ny;
                avg_nz = adj_plane->nz + tri_nz;

                vax = (f32)va->x;
                vay = (f32)va->y;
                vaz = (f32)va->z;
                vbx = (f32)vb->x;
                vby = (f32)vb->y;
                vbz = (f32)vb->z;

                tip_x = (avg_nx * JFG_TRACK_EDGE_BEVEL_OFFSET) + vax;
                tip_y = (avg_ny * JFG_TRACK_EDGE_BEVEL_OFFSET) + vay;
                tip_z = (avg_nz * JFG_TRACK_EDGE_BEVEL_OFFSET) + vaz;

                eb_x = vbx - vax;
                eb_y = vby - vay;
                eb_z = vbz - vaz;
                et_x = tip_x - vax;
                et_y = tip_y - vay;
                et_z = tip_z - vaz;

                bnx = (eb_y * et_z) - (eb_z * et_y);
                bny = (eb_z * et_x) - (eb_x * et_z);
                bnz = (eb_x * et_y) - (eb_y * et_x);

                blen = sqrtf((bnx * bnx) + (bny * bny) + (bnz * bnz));
                if (blen > 0.0f) {
                    bnx /= blen;
                    bny /= blen;
                    bnz /= blen;
                }

                if (adj_tri_idx == tri_plane_idx) {
                    block->tri_collision_flags[tri_idx] |= (u8)(1U << edge);
                } else {
                    s32 k;
                    const JfgB32TrackVertex *vc;
                    f32 vc_dist;
                    f32 plane_dot;

                    for (k = 0; k < 3; k++) {
                        if (tri_plane_idx == block->tri_edges[adj_tri_idx].adj_tri[k]) {
                            block->tri_edges[adj_tri_idx].adj_tri[k] = (u16)((u32)plane_count | JFG_TRACK_ADJ_FLIP_FLAG);
                        }
                    }

                    vc = &block->vertices[vc_idx];
                    vc_dist = adj_plane->d +
                              (((f32)vc->x * adj_plane->nx) +
                               ((f32)vc->y * adj_plane->ny) +
                               ((f32)vc->z * adj_plane->nz));
                    if (vc_dist < 0.0f) {
                        block->tri_collision_flags[tri_idx] |= (u8)(1U << edge);
                    }

                    plane_dot = (tri_plane->nx * adj_plane->nx) +
                                (tri_plane->ny * adj_plane->ny) +
                                (tri_plane->nz * adj_plane->nz);
                    if (plane_dot < 0.0f) {
                        f32 abs_dy = (vby < vay) ? -eb_y : eb_y;
                        if (abs_dy <= sqrtf((eb_x * eb_x) + (eb_z * eb_z))) {
                            tri->flags |= (u8)((1U << edge) << JFG_TRACK_TRI_FLAG_EDGE_SHIFT);
                        }
                    }
                }

                block->tri_edges[tri_idx].adj_tri[edge] = (u16)plane_count;
                bevel = &block->planes[plane_count];
                bevel->nx = bnx;
                bevel->ny = bny;
                bevel->nz = bnz;
                bevel->d = -((vax * bnx) + (vay * bny) + (vaz * bnz));
                plane_count++;
            }
        }
    }

    return (s16)plane_count;
}

s32 trackinit_step_4(OpaquePtr block_raw, s32 target_tri_idx, OpaquePtr vtx_a_raw, OpaquePtr vtx_b_raw) {
    const JfgB32TrackBlock *block = block_raw;
    const JfgB32TrackVertex *vtx_a = vtx_a_raw;
    const JfgB32TrackVertex *vtx_b = vtx_b_raw;
    s16 ax = vtx_a->x;
    s16 ay = vtx_a->y;
    s16 az = vtx_a->z;
    s16 bx = vtx_b->x;
    s16 by = vtx_b->y;
    s16 bz = vtx_b->z;
    s32 matched_edge = -1;
    s32 group_idx;

    for (group_idx = 0; group_idx < block->group_count; group_idx++) {
        const JfgB32TrackGroup *group = &block->groups[group_idx];
        s16 start_tri = group->start_tri;
        s16 end_tri = block->groups[group_idx + 1].start_tri;
        s16 base_vtx;
        const JfgB32TrackTri *tri;
        s32 edge;

        if ((target_tri_idx < start_tri) || (target_tri_idx >= end_tri)) {
            continue;
        }

        base_vtx = group->base_vtx;
        tri = &block->tris[target_tri_idx];
        for (edge = 0; edge < 3; edge++) {
            s32 next_edge = (edge + 1 < 3) ? (edge + 1) : 0;
            const JfgB32TrackVertex *va = &block->vertices[tri->vtx_idx[edge] + base_vtx];
            const JfgB32TrackVertex *vb = &block->vertices[tri->vtx_idx[next_edge] + base_vtx];

            if (((ax == va->x) && (ay == va->y) && (az == va->z) &&
                 (bx == vb->x) && (by == vb->y) && (bz == vb->z)) ||
                ((ax == vb->x) && (ay == vb->y) && (az == vb->z) &&
                 (bx == va->x) && (by == va->y) && (bz == va->z))) {
                matched_edge = edge;
                break;
            }
        }
    }

    return matched_edge;
}

void trackinit_step_5(OpaquePtr block_raw) {
    JfgB32TrackBlock *block = block_raw;
    s16 special_count = 0;
    s16 group_idx;

    block->special_max_y = JFG_TRACK_SPECIAL_Y_SENTINEL;
    for (group_idx = 0; group_idx < block->group_count; group_idx++) {
        const JfgB32TrackGroup *group = &block->groups[group_idx];

        if ((group->flags & JFG_TRACK_GROUP_FLAG_SPECIAL) != 0U) {
            s16 vtx_y;

            block->special_groups[special_count] = group_idx;
            special_count++;
            vtx_y = block->vertices[group->base_vtx].y;
            if ((block->special_max_y == JFG_TRACK_SPECIAL_Y_SENTINEL) || (block->special_max_y < vtx_y)) {
                block->special_max_y = vtx_y;
            }
        }
    }
    block->special_group_count = special_count;
}

void aminit_step_1(OpaquePtr seq_file_raw, s32 rom_base) {
    JfgB32SeqFile *seq_file = seq_file_raw;
    s32 seq_idx;

    for (seq_idx = 0; seq_idx < seq_file->seq_count; seq_idx++) {
        seq_file->entries[seq_idx].offset += rom_base;
    }
}

void aminit_step_2(OpaquePtr bank_file_raw, s32 wave_base) {
    JfgB32BankFile *bank_file = bank_file_raw;
    s32 bank_idx;

    if (bank_file->magic != JFG_AL_BANK_MAGIC) {
        return;
    }

    for (bank_idx = 0; bank_idx < bank_file->bank_count; bank_idx++) {
        JfgB32SoundBank *bank_ptr = jfgB32RelocPtr(bank_file->banks[bank_idx], bank_file);
        bank_file->banks[bank_idx] = bank_ptr;
        if (bank_ptr != NULL) {
            aminit_step_3(bank_ptr, bank_file, wave_base);
        }
    }
}

void aminit_step_3(OpaquePtr bank_raw, OpaquePtr bank_file_raw, s32 wave_base) {
    JfgB32SoundBank *bank = bank_raw;
    s32 inst_idx;

    if (bank->relocated_flag != 0U) {
        return;
    }

    bank->relocated_flag = 1U;
    if (bank->percussion != NULL) {
        OpaquePtr perc_ptr = jfgB32RelocPtr(bank->percussion, bank_file_raw);
        bank->percussion = perc_ptr;
        aminit_step_4(perc_ptr, 0, 0);
    }

    for (inst_idx = 0; inst_idx < bank->inst_count; inst_idx++) {
        OpaquePtr inst_ptr = jfgB32RelocPtr(bank->inst_array[inst_idx], bank_file_raw);
        bank->inst_array[inst_idx] = inst_ptr;
        if (inst_ptr != NULL) {
            jfgB32RelocInstrument(inst_ptr, bank_file_raw, wave_base);
        }
    }
}
