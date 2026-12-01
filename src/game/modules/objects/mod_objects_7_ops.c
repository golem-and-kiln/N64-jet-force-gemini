/* Track initialization, decompression, pointer relocation, and triangle grid indexing. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b32.h"

void trackinit_step_1(s32 track_id) {
    const JfgB32LevelHeader *level_hdr = jfgB32GetLevel();
    OpaquePtr track_mem;
    u32 *track_table;
    s32 entry_count;
    u32 rom_offset;
    s32 rom_size;
    JfgB32TrackHeader *track_hdr;
    BytePtr comp_buf;
    BytePtr cursor;
    s32 block_idx;
    s32 tex_idx;
    s32 used_size;
    s32 saved_delay;

    setTexMemColour(JFG_TRACK_TEX_MEM_INIT_COLOUR);
    PLlist = mmAlloc(level_hdr->max_poly_list * 4, JFG_TRACK_TEX_MEM_ALLOC_COLOUR);
    jfgB32SetPLgrps(mmAlloc(level_hdr->max_poly_list * 2, JFG_TRACK_TEX_MEM_ALLOC_COLOUR));
    PLpolys = mmAlloc(level_hdr->max_poly_list * 2, JFG_TRACK_TEX_MEM_ALLOC_COLOUR);
    trackEdges = mmAlloc(level_hdr->max_track_edges * JFG_TRACK_EDGE_ENTRY_SIZE, JFG_TRACK_TEX_MEM_ALLOC_COLOUR);
    PLno = 0;

    track_mem = mmAlloc(JFG_TRACK_MEM_SIZE, JFG_TRACK_TEX_MEM_ALLOC_COLOUR);
    jfgB32SetTrackMem(track_mem);
    jfgB32SetTrack(track_mem);
    if (track_mem == NULL) {
        mathBreakPoint();
    }

    mainPreNMI();
    track_table = piRomLoad(JFG_TRACK_ROM_TABLE_FILE);
    jfgB32RecordTrackTable(track_table);

    entry_count = 0;
    if (*track_table != 0xFFFFFFFFU) {
        u32 *entry = track_table;
        do {
            entry_count++;
            entry++;
        } while (*entry != 0xFFFFFFFFU);
    }

    if (track_id >= (entry_count - 1)) {
        track_id = 0;
    }

    rom_offset = track_table[track_id];
    rom_size = (s32)(track_table[track_id + 1] - rom_offset);
    track_hdr = jfgB32GetTrack();
    comp_buf = jfgB32AlignCompBuf(jfgB32TrackBytes(track_hdr), rom_size);

    mainPreNMI();
    jfgB32LoadTrackSection(comp_buf, rom_offset);
    jfgB32DecompressTrack(comp_buf, track_hdr);
    /* TODO: binary passes track_table in $a0; game_api.h types mmFree(void). */
    mmFree();
    mainPreNMI();

    track_hdr = jfgB32GetTrack();
    track_hdr->textures = jfgB32RelocPtr(track_hdr->textures, track_hdr);
    track_hdr->blocks = jfgB32RelocPtr(track_hdr->blocks, track_hdr);
    track_hdr->block_bboxes = jfgB32RelocPtr(track_hdr->block_bboxes, track_hdr);
    track_hdr->section_0C = jfgB32RelocPtr(track_hdr->section_0C, track_hdr);
    track_hdr->section_10 = jfgB32RelocPtr(track_hdr->section_10, track_hdr);
    track_hdr->section_14 = jfgB32RelocPtr(track_hdr->section_14, track_hdr);

    for (block_idx = 0; block_idx < track_hdr->block_count; block_idx++) {
        JfgB32TrackBlock *block = &track_hdr->blocks[block_idx];
        block->vertices = jfgB32RelocPtr(block->vertices, track_hdr);
        block->tris = jfgB32RelocPtr(block->tris, track_hdr);
        block->groups = jfgB32RelocPtr(block->groups, track_hdr);
        block->tri_edges = jfgB32RelocPtr(block->tri_edges, track_hdr);
    }

    cursor = jfgB32TrackBytes(track_hdr) + track_hdr->dynamic_buf_offset;
    for (block_idx = 0; block_idx < track_hdr->block_count; block_idx++) {
        JfgB32TrackBlock *block = &track_hdr->blocks[block_idx];
        OpaquePtr aligned_ptr;
        s16 plane_count;

        aligned_ptr = jfgB32Align4Ptr(cursor);
        block->tri_grid_masks = aligned_ptr;
        cursor = aligned_ptr;
        cursor += block->tri_count * 4;
        block->tri_y_masks = cursor;
        cursor += block->tri_count;

        trackinit_step_2(block, &track_hdr->block_bboxes[block_idx], block_idx);

        block->tri_collision_flags = cursor;
        aligned_ptr = jfgB32Align16Ptr(cursor + block->tri_count);
        block->planes = aligned_ptr;
        cursor = aligned_ptr;

        plane_count = trackinit_step_3(block);
        aligned_ptr = jfgB32Align4Ptr(cursor + (plane_count * 0x10));
        cursor = aligned_ptr;
        block->portal_count_3C = 0;
        block->special_groups = aligned_ptr;

        trackinit_step_5(block);
        cursor += block->special_group_count * 2;
    }

    if (osCartDmaTest3_6105() == 0) {
        for (tex_idx = 0; tex_idx < track_hdr->texture_count; tex_idx++) {
            track_hdr->textures[tex_idx].tex_handle = (u32)tex_idx;
        }
    }

    used_size = (s32)(cursor - jfgB32TrackBytes(track_hdr));
    mainPreNMI();
    saved_delay = mmGetDelay();
    mmSetDelay(0);
    /* TODO: binary passes TrackMem in $a0; game_api.h types mmFree(void). */
    mmFree();
    jfgB32ReallocTrackMem(used_size);
    mmSetDelay(saved_delay);
    mainPreNMI();

    track_hdr = jfgB32GetTrack();
    for (tex_idx = 0; tex_idx < track_hdr->texture_count; tex_idx++) {
        u32 tex_id = track_hdr->textures[tex_idx].tex_handle | JFG_TRACK_TEX_RESIDENT_FLAG;
        track_hdr->textures[tex_idx].tex_handle = jfgB32LoadTrackTexture(tex_id);
    }
    mainPreNMI();

    for (block_idx = 0; block_idx < track_hdr->block_count; block_idx++) {
        JfgB32TrackBlock *block = &track_hdr->blocks[block_idx];
        s16 vtx_count = block->vtx_count;
        s32 clear_bytes = (((s32)vtx_count + 0xF) >> 4) * 2;
        JfgB32TrackBlockFade *fade = mmAlloc(clear_bytes + (vtx_count * 3) + 8, JFG_TRACK_FADE_ALLOC_COLOUR);

        if (fade != NULL) {
            u16 *clear_words = jfgB32FadeTailBytes(fade, 8);
            u8 *base_rgb = jfgB32FadeTailBytes(fade, clear_bytes + 8);
            s32 word_count;
            s32 vtx_idx;
            s32 word_idx;

            block->fade_data = fade;
            fade->clear_words = clear_words;
            fade->base_rgb = base_rgb;

            for (vtx_idx = 0; vtx_idx < vtx_count; vtx_idx++) {
                const JfgB32TrackVertex *vtx = &block->vertices[vtx_idx];
                base_rgb[0] = vtx->r;
                base_rgb[1] = vtx->g;
                base_rgb[2] = vtx->b;
                base_rgb += 3;
            }

            word_count = clear_bytes >> 1;
            for (word_idx = 0; word_idx < word_count; word_idx++) {
                clear_words[word_idx] = 0;
            }
            block->fade_dirty = 0;
        }
    }

    mainPreNMI();
    setTexMemColour(JFG_TRACK_TEX_MEM_DONE_COLOUR);
    numtexturescrolls = 0;
    trackLightAllocate((s32)level_hdr->light_param_105, (s32)level_hdr->light_param_106);
    cpuTraceTrackBufStatus = 0;
}

void trackinit_step_2(OpaquePtr block_raw, OpaquePtr bbox_raw, s32 block_idx) {
    JfgB32TrackBlock *block = block_raw;
    const JfgB32TrackBlockBBox *bbox = bbox_raw;
    s32 group_idx;

    (void)block_idx;

    for (group_idx = 0; group_idx < block->group_count; group_idx++) {
        const JfgB32TrackGroup *group = &block->groups[group_idx];
        s16 start_tri = group->start_tri;
        s16 end_tri = block->groups[group_idx + 1].start_tri;
        s16 base_vtx = group->base_vtx;
        s16 tri_idx;

        for (tri_idx = start_tri; tri_idx < end_tri; tri_idx++) {
            const JfgB32TrackTri *tri = &block->tris[tri_idx];
            s16 min_x;
            s16 max_x;
            s16 min_y;
            s16 max_y;
            s16 min_z;
            s16 max_z;
            s32 corner_idx;
            s16 step_x;
            s16 step_y;
            s16 step_z;
            s16 cell_min;
            s16 cell_max;
            u32 xz_mask;
            u32 xz_bit;
            u8 y_mask;
            u32 y_bit;
            s16 slice_idx;

            if ((tri->flags & JFG_TRACK_TRI_FLAG_NO_COLLIDE) != 0U) {
                block->tri_grid_masks[tri_idx] = 0U;
                block->tri_y_masks[tri_idx] = 0U;
                continue;
            }

            max_x = -JFG_TRACK_BBOX_SENTINEL;
            max_y = -JFG_TRACK_BBOX_SENTINEL;
            max_z = -JFG_TRACK_BBOX_SENTINEL;
            min_x = JFG_TRACK_BBOX_SENTINEL;
            min_y = JFG_TRACK_BBOX_SENTINEL;
            min_z = JFG_TRACK_BBOX_SENTINEL;

            for (corner_idx = 0; corner_idx < 3; corner_idx++) {
                const JfgB32TrackVertex *vtx = &block->vertices[tri->vtx_idx[corner_idx] + base_vtx];
                if (max_x < vtx->x) {
                    max_x = vtx->x;
                }
                if (vtx->x < min_x) {
                    min_x = vtx->x;
                }
                if (max_y < vtx->y) {
                    max_y = vtx->y;
                }
                if (vtx->y < min_y) {
                    min_y = vtx->y;
                }
                if (max_z < vtx->z) {
                    max_z = vtx->z;
                }
                if (vtx->z < min_z) {
                    min_z = vtx->z;
                }
            }

            xz_mask = 0U;
            xz_bit = 1U;
            step_x = (s16)(((bbox->max.x - bbox->min.x) >> 4) + 1);
            cell_min = bbox->min.x;
            cell_max = (s16)(bbox->min.x + step_x);
            for (slice_idx = 0; slice_idx < 16; slice_idx++) {
                if ((cell_max >= min_x) && (max_x >= cell_min)) {
                    xz_mask |= xz_bit;
                }
                cell_max = (s16)(cell_max + step_x);
                cell_min = (s16)(cell_min + step_x);
                xz_bit <<= 1;
            }

            step_z = (s16)(((bbox->max.z - bbox->min.z) >> 4) + 1);
            cell_min = bbox->min.z;
            cell_max = (s16)(bbox->min.z + step_z);
            for (slice_idx = 0; slice_idx < 16; slice_idx++) {
                if ((cell_max >= min_z) && (max_z >= cell_min)) {
                    xz_mask |= xz_bit;
                }
                cell_max = (s16)(cell_max + step_z);
                cell_min = (s16)(cell_min + step_z);
                xz_bit <<= 1;
            }
            block->tri_grid_masks[tri_idx] = xz_mask;

            y_mask = 0U;
            y_bit = 1U;
            step_y = (s16)(((bbox->max.y - bbox->min.y) >> 3) + 1);
            cell_min = bbox->min.y;
            cell_max = (s16)(bbox->min.y + step_y);
            for (slice_idx = 0; slice_idx < 8; slice_idx++) {
                if ((cell_max >= min_y) && (max_y >= cell_min)) {
                    y_mask |= (u8)y_bit;
                }
                cell_max = (s16)(cell_max + step_y);
                cell_min = (s16)(cell_min + step_y);
                y_bit <<= 1;
            }
            block->tri_y_masks[tri_idx] = y_mask;
        }
    }
}
