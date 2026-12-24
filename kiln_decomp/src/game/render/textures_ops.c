/* Sprite loading, reference-counted caching, and sprite/texture display-list compilation. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b18.h"

OpaquePtr texLoadSprite(s32 sprite_id, s32 sprite_flags) {
    JfgSpriteCacheEntry *cache = NULL;
    JfgSpriteRomHeader *src_hdr = NULL;
    JfgSprite *sprite = NULL;
    BytePtr sprite_bytes = NULL;
    s32 slot_idx = -1;
    s32 added_slot = 0;
    s32 rom_offset = 0;
    s32 frame_count = 0;
    s32 max_count = 0;
    s32 tri_off = 0;
    s32 gfx_off = 0;
    s32 tex_off = 0;
    s32 vtx_off = 0;
    s32 batch_off = 0;
    s32 total_size = 0;
    s32 tex_failed = 0;
    s32 i = 0;
    u8 tex_count = 0;

    gEngineStateVar_381 = sprite_flags;
    if ((sprite_id < 0) || (sprite_id >= gEngineStateVar_379)) {
        return NULL;
    }

    cache = jfgRenderSpriteCache();
    for (i = 0; i < gEngineStateVar_380; i++) {
        if (cache[i].sprite_id == sprite_id) {
            sprite = cache[i].sprite;
            sprite->ref_count += 1;
            return sprite;
        }
    }

    for (i = 0; i < gEngineStateVar_380; i++) {
        if (cache[i].sprite_id == -1) {
            slot_idx = i;
        }
    }
    if (slot_idx == -1) {
        added_slot = 1;
        slot_idx = gEngineStateVar_380;
        gEngineStateVar_380 += 1;
    }

    rom_offset = gEngineStateVar_376[sprite_id];
    src_hdr = jfgRenderSpriteRomHeader();
    /* TODO: binary passes rom_offsets[sprite_id + 1] - rom_offset in $a3; game_api.h omits arg 4. */
    piRomLoadSection(JFG_SPRITE_ROM_SECTION, jfgRenderOpaqueAsWord(src_hdr), jfgRenderOffsetAsRomPtr(rom_offset));

    frame_count = src_hdr->frame_count;
    tex_count = src_hdr->frame_tex_starts[frame_count];
    max_count = ((s32)tex_count < frame_count) ? frame_count : (s32)tex_count;

    tri_off = mmAlign16((frame_count * 4) + JFG_SPRITE_HEADER_BYTES);
    gfx_off = tri_off + (max_count * 32);
    tex_off = gfx_off + (max_count * 32) + (frame_count * 8);
    vtx_off = tex_off + (max_count * 4);
    batch_off = vtx_off + (max_count * 40);
    total_size = mmAlign16((max_count * 2) + batch_off);

    OpaquePtr sprite_raw = mmAlloc2(total_size, JFG_SPRITE_ALLOC_TAG_DEFAULT);
    if (sprite_raw == NULL) {
        if (added_slot != 0) {
            gEngineStateVar_380 -= 1;
        }
        return NULL;
    }

    sprite_bytes = sprite_raw;
    jfgRenderAssignSpriteSubBuffers(sprite_bytes, tri_off, gfx_off, tex_off, vtx_off, batch_off);
    sprite = sprite_raw;

    for (i = 0; i < (s32)tex_count; i++) {
        OpaquePtr loaded_tex = NULL;

        gEngineDataVar_323 = JFG_SPRITE_ALLOC_TAG_TEX;
        loaded_tex = texLoadTexture((s32)src_hdr->base_tex_id + i);
        sprite->textures[i] = loaded_tex;
        if (loaded_tex == NULL) {
            tex_failed = 1;
        }
        gEngineDataVar_323 = JFG_SPRITE_ALLOC_TAG_DEFAULT;
        gEngineStateVar_375 = 1;
    }
    gEngineStateVar_375 = 0;

    if (tex_failed != 0) {
        for (i = 0; i < (s32)tex_count; i++) {
            if (sprite->textures[i] != NULL) {
                texFreeTexture(sprite->textures[i]);
            }
        }
        if (added_slot != 0) {
            gEngineStateVar_380 -= 1;
        }
        /* TODO: binary passes sprite in $a0; game_api.h types mmFree(void). */
        mmFree();
        return NULL;
    }

    sprite->tex_count = (s16)tex_count;
    for (i = 0; i < 6; i++) {
        sprite->anim_params[i] = src_hdr->anim_params[i];
    }
    sprite->frame_count_byte = (s8)src_hdr->frame_count;

    for (i = 0; i < src_hdr->frame_count; i++) {
        sprite->frame_dls[i] = gEngineStateVar_383;
        render_helper_5(src_hdr, sprite, (s16)i);
        if ((sprite->flags_06 & JFG_TEX_FLAG_MIP_INTERP) != 0) {
            break;
        }
    }

    if ((src_hdr->flags_0E & JFG_SPRITE_FLAG_200) != 0) {
        sprite->flags_06 = (s16)(sprite->flags_06 | JFG_SPRITE_FLAG_200);
    }

    if (gEngineStateVar_380 >= JFG_SPRITE_CACHE_MAX) {
        return NULL;
    }

    cache[slot_idx].sprite_id = sprite_id;
    cache[slot_idx].sprite = sprite;
    sprite->ref_count = 1;
    return sprite;
}

void texFreeSprite(OpaquePtr sprite_raw) {
    JfgSprite *sprite = sprite_raw;
    JfgSpriteCacheEntry *cache = NULL;
    s32 i = 0;
    s32 tex_idx = 0;

    if (sprite == NULL) {
        return;
    }

    sprite->ref_count -= 1;
    if (sprite->ref_count > 0) {
        return;
    }

    cache = jfgRenderSpriteCache();
    for (i = 0; i < gEngineStateVar_380; i++) {
        if (cache[i].sprite == sprite) {
            for (tex_idx = 0; tex_idx < sprite->tex_count; tex_idx++) {
                texFreeTexture(sprite->textures[tex_idx]);
            }
            /* TODO: binary passes sprite in $a0; game_api.h types mmFree(void). */
            mmFree();
            cache[i].sprite_id = -1;
            cache[i].sprite = jfgRenderInvalidSprite();
            return;
        }
    }
}

void render_helper_5(OpaquePtr src_hdr_raw, OpaquePtr sprite_raw, s16 frame_idx) {
    JfgSpriteRomHeader *src_hdr = src_hdr_raw;
    JfgSprite *sprite = sprite_raw;
    JfgGfxCommand *dl_cursor = jfgRenderSpriteGfxCursor();
    JfgGfxCommand *dl_batch_start = dl_cursor;
    JfgSpriteVtx *vtx_cursor = gEngineStateVar_382;
    JfgSpriteTriPair *tri_cursor = gEngineStateVar_384;
    s32 origin_x = src_hdr->origin_x;
    s32 origin_y = src_hdr->origin_y;
    s32 start_tex = src_hdr->frame_tex_starts[frame_idx];
    s32 end_tex = src_hdr->frame_tex_starts[frame_idx + 1];
    s32 vtx_base = 0;
    s32 batch_quad_idx = 0;
    s32 batch_out_idx = 0;
    s32 tex_idx = start_tex;

    if ((frame_idx == 0) || (start_tex < end_tex)) {
        Wave3bMenuRenderJfgTextureHeaderV2 *first_tex = sprite->textures[start_tex];

        sprite->anim_speed = first_tex->anim_speed;
        sprite->flags_06 = (s16)(first_tex->flags_06 & JFG_TEX_FLAG_MASK_COPY);
    }

    for (tex_idx = start_tex; tex_idx < end_tex; tex_idx++) {
        Wave3bMenuRenderJfgTextureHeaderV2 *tex = sprite->textures[tex_idx];
        JfgSpriteVtx *quad_vtx = vtx_cursor;
        u8 tex_w = tex->width;
        u8 tex_h = tex->height;
        s16 x0 = (s16)((s32)tex->offset_x - origin_x);
        s32 y_top = origin_y - (s32)tex->offset_y;
        s16 y0 = (s16)(y_top - 1);
        s16 x1 = (s16)((s32)x0 + (s32)tex_w - 1);
        s16 y1 = (s16)(y_top - (s32)tex_h);
        s16 s_max = (s16)(((s32)tex_w - 1) << 5);
        s16 t_max = (s16)(((s32)tex_h - 1) << 5);
        s32 i = 0;

        quad_vtx[0].x = x0;
        quad_vtx[0].y = y0;
        quad_vtx[1].x = x1;
        quad_vtx[1].y = y0;
        quad_vtx[2].x = x1;
        quad_vtx[2].y = y1;
        quad_vtx[3].x = x0;
        quad_vtx[3].y = y1;
        for (i = 0; i < 4; i++) {
            quad_vtx[i].z = 0;
            quad_vtx[i].color[0] = JFG_SPRITE_VTX_WHITE;
            quad_vtx[i].color[1] = JFG_SPRITE_VTX_WHITE;
            quad_vtx[i].color[2] = JFG_SPRITE_VTX_WHITE;
            quad_vtx[i].color[3] = JFG_SPRITE_VTX_WHITE;
        }
        vtx_cursor += 4;

        if ((sprite->flags_06 & JFG_TEX_FLAG_MIP_INTERP) != 0) {
            if (dl_batch_start != dl_cursor) {
                sprite->batch_counts[batch_out_idx] = (u8)(dl_cursor - dl_batch_start);
                batch_out_idx += 1;
                dl_batch_start = dl_cursor;
            }
        } else {
            s32 cmd_count = tex->dl_cmd_count;
            u32 dl_word0 = JFG_SPRITE_DL_OP_TEXDL
                | (((u32)cmd_count & 0xFFU) << 16)
                | (((u32)cmd_count * 8U) & 0xFFFFU);

            jfgRenderEmitGfx(dl_cursor, dl_word0, jfgRenderKseg0ToSeg0(tex->dl_ptr));
            dl_cursor += 1;
        }

        if (batch_quad_idx == 0) {
            s32 rem_quads = end_tex - tex_idx;
            u32 vtx_word = jfgRenderKseg0ToSeg0(quad_vtx);
            u32 vtx_cmd0 = 0U;

            if (rem_quads >= (JFG_SPRITE_BATCH_MAX_QUADS + 1)) {
                rem_quads = JFG_SPRITE_BATCH_MAX_QUADS;
            }
            vtx_cmd0 = JFG_SPRITE_DL_OP_VTX
                | ((((u32)(rem_quads * 32) | (vtx_word & 6U)) & 0xFFU) << 16)
                | (((u32)((rem_quads * 40) + 8) | 0x200U) & 0xFFFFU);
            jfgRenderEmitGfx(dl_cursor, vtx_cmd0, vtx_word);
            dl_cursor += 1;
        }

        jfgRenderEmitGfx(dl_cursor, JFG_SPRITE_DL_OP_TRI2, jfgRenderKseg0ToSeg0(tri_cursor));
        dl_cursor += 1;

        tri_cursor->tri0.flags = JFG_SPRITE_TRI_FLAGS_QUAD;
        tri_cursor->tri0.v0 = (u8)(vtx_base + 3);
        tri_cursor->tri0.v1 = (u8)(vtx_base + 2);
        tri_cursor->tri0.v2 = (u8)(vtx_base + 1);
        tri_cursor->tri0.s0 = s_max;
        tri_cursor->tri0.t0 = t_max;
        tri_cursor->tri0.s1 = s_max;
        tri_cursor->tri0.t1 = 0;
        tri_cursor->tri0.s2 = 1;
        tri_cursor->tri0.t2 = 0;

        tri_cursor->tri1.flags = JFG_SPRITE_TRI_FLAGS_QUAD;
        tri_cursor->tri1.v0 = (u8)(vtx_base + 4);
        tri_cursor->tri1.v1 = (u8)(vtx_base + 3);
        tri_cursor->tri1.v2 = (u8)(vtx_base + 1);
        tri_cursor->tri1.s0 = 1;
        tri_cursor->tri1.t0 = t_max;
        tri_cursor->tri1.s1 = s_max;
        tri_cursor->tri1.t1 = t_max;
        tri_cursor->tri1.s2 = 1;
        tri_cursor->tri1.t2 = 0;

        tri_cursor += 1;
        vtx_base += 4;
        batch_quad_idx += 1;
        if (batch_quad_idx >= JFG_SPRITE_BATCH_MAX_QUADS) {
            batch_quad_idx = 0;
            vtx_base = 0;
        }
    }

    if ((sprite->flags_06 & JFG_TEX_FLAG_MIP_INTERP) != 0) {
        sprite->batch_counts[batch_out_idx] = (u8)(dl_cursor - dl_batch_start);
        sprite->batch_counts[batch_out_idx + 1] = 0;
    }

    jfgRenderEmitGfx(dl_cursor, JFG_SPRITE_DL_OP_RDPPIPESYNC, 0U);
    dl_cursor += 1;
    jfgRenderEmitGfx(dl_cursor, JFG_SPRITE_DL_OP_ENDDL, 0U);
    dl_cursor += 1;

    jfgRenderSetSpriteGfxCursor(dl_cursor);
    gEngineStateVar_382 = vtx_cursor;
    gEngineStateVar_384 = tri_cursor;
}

void render_helper_6(OpaquePtr tex_raw, OpaquePtr dl_buf_raw) {
    Wave3bMenuRenderJfgTextureHeaderV2 *tex = tex_raw;
    BytePtr dl_start = dl_buf_raw;
    BytePtr dl_cursor = dl_buf_raw;

    tex->dl_ptr = dl_buf_raw;
    render_helper_7(&dl_cursor, tex_raw, 0, 0);

    if (((s32)tex->mip_count < JFG_TEX_SINGLE_MIP_LIMIT) && ((tex->flags_06 & JFG_TEX_FLAG_MIP_INTERP) != 0)) {
        if ((tex->format_byte & JFG_TEX_FMT_NIBBLE_MASK) == 0) {
            render_helper_7(&dl_cursor, tex_raw, 1, (JFG_TEX_TMEM_WORDS_TOTAL - (s32)tex->tmem_words) >> 3);
        } else {
            render_helper_7(&dl_cursor, tex_raw, 1, JFG_TEX_TMEM_ALT_OFFSET);
        }
    }

    tex->dl_cmd_count = (s16)((dl_cursor - dl_start) >> 3);
}
