/* Texture and sprite RDP state setup, tile command emission, and IA2 color overrides. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b17.h"

/* Apply cached RDP geometry and other-mode state for the selected render-mode table entry. */
static JfgGfxCommand *texEmitRenderMode(
    JfgGfxCommand *dl,
    const JfgTexRenderModeEntry *mode_table,
    s32 mode_idx,
    s32 render_flags
) {
    const JfgTexRenderModeEntry *entry = &mode_table[mode_idx];
    s32 other_mode_flags = entry->base_flags | (render_flags & entry->flag_mask);
    s32 state_key = (mode_idx << 8) | other_mode_flags;

    if ((gEngineStateVar_389 != state_key) || (jfgTexIsActiveModeTable(mode_table) == 0)) {
        gEngineStateVar_389 = state_key;
        jfgTexSetActiveModeTable(mode_table);

        dl->word0 = JFG_TEX_DL_CMD_RDPPIPESYNC;
        dl->word1 = 0U;
        dl++;

        if ((other_mode_flags & JFG_TEX_OMODE_BIT_ZBUFFER) != 0) {
            if (gEngineStateVar_390 == 0) {
                dl->word0 = JFG_TEX_DL_CMD_SETGEOM;
                dl->word1 = JFG_TEX_GEOM_ZBUFFER;
                dl++;
            }
            gEngineStateVar_390 = 1;
        } else {
            if (gEngineStateVar_390 != 0) {
                dl->word0 = JFG_TEX_DL_CMD_CLEARGEOM;
                dl->word1 = JFG_TEX_GEOM_ZBUFFER;
                dl++;
            }
            gEngineStateVar_390 = 0;
        }

        if ((other_mode_flags & JFG_TEX_OMODE_BIT_FOG) != 0) {
            if (gEngineStateVar_391 == 0) {
                dl->word0 = JFG_TEX_DL_CMD_SETGEOM;
                dl->word1 = JFG_TEX_GEOM_FOG;
                dl++;
            }
            gEngineStateVar_391 = 1;
        } else {
            if (gEngineStateVar_391 != 0) {
                dl->word0 = JFG_TEX_DL_CMD_CLEARGEOM;
                dl->word1 = JFG_TEX_GEOM_FOG;
                dl++;
            }
            gEngineStateVar_391 = 0;
        }

        *dl++ = entry->othermode_h[other_mode_flags >> 3];
        *dl++ = entry->othermode_l[other_mode_flags];
    }

    return dl;
}

void texDPTextureX(BytePtr *dl_cursor, OpaquePtr tex_raw, s32 render_flags, s32 tex_frame) {
    JfgGfxCommand *dl = jfgTexBeginGfxCursor(dl_cursor);
    Wave3bMenuRenderJfgTextureHeader *tex = tex_raw;
    const JfgTexRenderModeEntry *mode_table;
    s32 has_tex = 0;
    s32 base_mode;
    s32 mode_idx;

    if (tex != NULL) {
        s32 frame_idx = tex_frame >> 16;
        s32 frame_count = (s32)tex->anim_limit >> 8;
        u8 *frame0_ptr;
        u8 *frame1_ptr;

        if ((frame_count >= 2) && (frame_idx < frame_count) && (gEngineDataVar_326 == 0)) {
            frame0_ptr = jfgTexFrameBytes(tex, frame_idx);
            if (((tex->flags & JFG_TEX_FLAG_ANIM_BLEND) != 0) && (tex->mipmap_count < 2U)) {
                s32 next_frame_idx = frame_idx + 1;

                if (next_frame_idx >= frame_count) {
                    next_frame_idx = (tex->loop_flag != 0U) ? 0 : (frame_count - 1);
                }
                frame1_ptr = jfgTexFrameBytes(tex, next_frame_idx);
            } else {
                frame1_ptr = frame0_ptr;
            }
        } else {
            frame0_ptr = jfgTexPixelBase(tex);
            frame1_ptr = frame0_ptr;
        }

        render_flags |= (s32)tex->flags;
        has_tex = 1;
        mode_table = jfgTexGetModeTableTex();

        if ((frame0_ptr != gEngineStateVar_387) || (frame1_ptr != gEngineStateVar_388)) {
            JfgTexTileDL *tile_dl = tex->tile_dl;

            gEngineStateVar_387 = frame0_ptr;
            gEngineStateVar_388 = frame1_ptr;

            dl->word0 = tile_dl->settimg_0.word0;
            dl->word1 = jfgTexPtrWord(frame0_ptr);
            dl++;

            if (tex->mipmap_count >= 2U) {
                dl->word0 = JFG_TEX_DL_CMD_DL;
                dl->word1 = jfgTexPtrWord(tile_dl->tile_cmds_0);
                dl++;
            } else {
                dl->word0 = JFG_TEX_DL_CMD_TILE_DL;
                dl->word1 = jfgTexKseg0ToSeg0(tile_dl->tile_cmds_0);
                dl++;

                if ((tex->flags & JFG_TEX_FLAG_ANIM_BLEND) != 0) {
                    dl->word0 = tile_dl->settimg_1.word0;
                    dl->word1 = jfgTexPtrWord(frame1_ptr);
                    dl++;

                    dl->word0 = JFG_TEX_DL_CMD_TILE_DL;
                    dl->word1 = jfgTexKseg0ToSeg0(tile_dl->tile_cmds_1);
                    dl++;
                }
            }
        }
    } else {
        mode_table = jfgTexGetModeTableNoTex();
    }

    if (((render_flags & JFG_TEX_FLAG_FOG_OVERRIDE) != 0) && (gEngineDataVar_327 != 0)) {
        render_flags = (render_flags & ~JFG_TEX_FLAG_FOG_OVERRIDE) | JFG_TEX_FLAG_XLU_PASS;
    }

    render_flags &= ~gEngineDataVar_325;
    base_mode = (render_flags & JFG_TEX_FLAG_MODE_MASK) >> JFG_TEX_FLAG_MODE_SHIFT;
    mode_idx = base_mode;

    if (has_tex != 0) {
        if (tex->mipmap_count >= 2U) {
            mode_idx = base_mode + JFG_TEX_MODE_STRIDE_MIP;
            if ((render_flags & JFG_TEX_FLAG_FOG_OVERRIDE) != 0) {
                mode_idx += JFG_TEX_MODE_STRIDE_FOG;
            }
        } else if ((render_flags & JFG_TEX_FLAG_FOG_OVERRIDE) != 0) {
            mode_idx = base_mode + JFG_TEX_MODE_STRIDE_FOG;
        } else if ((render_flags & JFG_TEX_FLAG_BIT8) != 0) {
            mode_idx = base_mode + JFG_TEX_MODE_STRIDE_BIT8;
        } else if ((render_flags & JFG_TEX_FLAG_BIT9) != 0) {
            mode_idx = base_mode + JFG_TEX_MODE_STRIDE_BIT9;
        }
    } else if ((render_flags & JFG_TEX_FLAG_NOTEX_ALT) != 0) {
        mode_idx = base_mode + JFG_TEX_MODE_STRIDE_NOTEX_ALT;
    }

    dl = texEmitRenderMode(dl, mode_table, mode_idx, render_flags);
    jfgTexEndGfxCursor(dl_cursor, dl);
}

void sprSetTextureFilter(s32 enabled) {
    gEngineDataVar_324 = enabled;
}

void sprSetIA2ColOverride(u8 prim_r, u8 prim_g, u8 prim_b, u8 env_r, u8 env_g, u8 env_b) {
    gEngineStateVar_392 = prim_r;
    gEngineStateVar_393 = prim_g;
    gEngineStateVar_394 = prim_b;
    gEngineStateVar_395 = env_r;
    gEngineStateVar_396 = env_g;
    gEngineStateVar_397 = env_b;
    gEngineDataVar_328 = 1;
}

void sprClearIA2ColOverride(void) {
    gEngineDataVar_328 = 0;
}

void sprDPset(BytePtr *dl_cursor, OpaquePtr sprite_raw, s32 render_flags, f32 frame, u8 alpha) {
    JfgSprite *spr = sprite_raw;
    JfgGfxCommand *dl = jfgTexBeginGfxCursor(dl_cursor);
    u8 frame_count = spr->frame_count;
    f32 frame_count_f = (f32)frame_count;
    s32 frame_idx;
    s32 flags;
    s32 blend_flag;
    s32 is_ia2;
    s32 mode_idx;
    u8 blend_alpha;
    Wave3bMenuRenderJfgTextureHeader *first_tex;

    if (frame_count_f <= frame) {
        frame -= (f32)((s32)(frame / frame_count_f) * (s32)frame_count);
    } else if (frame < 0.0f) {
        frame = 0.0f;
    }

    frame_idx = (s32)frame;
    flags = (render_flags | (s32)spr->flags) & ~gEngineDataVar_325;
    blend_flag = flags & JFG_TEX_FLAG_ANIM_BLEND;
    mode_idx = 0;

    if (blend_flag != 0) {
        f32 frac_scaled = (frame - (f32)frame_idx) * 255.0f;

        mode_idx = 1;
        blend_alpha = (frac_scaled >= 0.0f) ? (u8)(s32)frac_scaled : 0xFFU;
    } else {
        blend_alpha = 0xFFU;
    }

    switch (flags & JFG_TEX_FLAG_SPR_WRAP_MASK) {
    case JFG_TEX_FLAG_SPR_WRAP_A:
        mode_idx |= 8;
        break;
    case JFG_TEX_FLAG_SPR_WRAP_B:
        mode_idx |= 0x10;
        break;
    default:
        break;
    }

    if (gEngineDataVar_324 == 0) {
        mode_idx |= 2;
    }

    is_ia2 = flags & JFG_TEX_FLAG_BIT9;
    if (is_ia2 != 0) {
        mode_idx |= 4;
        if (gEngineDataVar_328 == 0) {
            dl->word0 = JFG_TEX_DL_CMD_SETPRIMCOLOR;
            dl->word1 = ((u32)spr->prim_r << 24) | ((u32)spr->prim_g << 16) |
                        ((u32)spr->prim_b << 8) | (u32)alpha;
            dl++;

            dl->word0 = JFG_TEX_DL_CMD_SETENVCOLOR;
            dl->word1 = ((u32)spr->env_r << 24) | ((u32)spr->env_g << 16) |
                        ((u32)spr->env_b << 8) | (u32)blend_alpha;
            dl++;
        } else {
            dl->word0 = JFG_TEX_DL_CMD_SETPRIMCOLOR;
            dl->word1 = ((u32)gEngineStateVar_392 << 24) | ((u32)gEngineStateVar_393 << 16) |
                        ((u32)gEngineStateVar_394 << 8) | (u32)alpha;
            dl++;

            dl->word0 = JFG_TEX_DL_CMD_SETENVCOLOR;
            dl->word1 = ((u32)gEngineStateVar_395 << 24) | ((u32)gEngineStateVar_396 << 16) |
                        ((u32)gEngineStateVar_397 << 8) | (u32)blend_alpha;
            dl++;
        }
    } else if (blend_flag != 0) {
        dl->word0 = JFG_TEX_DL_CMD_SETENVCOLOR;
        dl->word1 = JFG_TEX_ENV_WHITE_RGB_MASK | (u32)blend_alpha;
        dl++;
    }

    dl = texEmitRenderMode(dl, jfgTexGetModeTableSprite(), mode_idx, flags);
    gEngineStateVar_387 = NULL;
    gEngineStateVar_388 = NULL;

    first_tex = spr->textures[0];
    if (first_tex->cpu_tex_id != 0U) {
        fxCpuTextureRequired((s32)first_tex->cpu_tex_id, first_tex);
    }

    if ((spr->flags & JFG_TEX_FLAG_ANIM_BLEND) != 0) {
        s32 tiles_per_frame = (s32)spr->total_tiles / (s32)spr->frame_count;
        s32 next_frame_idx = frame_idx + 1;
        s32 frame0_base = tiles_per_frame * frame_idx;
        s32 frame1_base;
        JfgGfxCommand *tile_dl_cursor = spr->dl_data.tile_dls;
        s32 tile_idx;

        if (next_frame_idx >= (s32)spr->frame_count) {
            next_frame_idx = (spr->loop_flag != 0U) ? 0 : (next_frame_idx - 1);
        }
        frame1_base = tiles_per_frame * next_frame_idx;

        for (tile_idx = 0; tile_idx < tiles_per_frame; tile_idx++) {
            Wave3bMenuRenderJfgTextureHeader *tex0 = spr->textures[frame0_base + tile_idx];
            Wave3bMenuRenderJfgTextureHeader *tex1 = spr->textures[frame1_base + tile_idx];
            s32 cmd_count = (s32)spr->tile_cmd_counts[tile_idx];
            s32 cmd_idx;

            dl->word0 = JFG_TEX_DL_CMD_SPR_TILE_DL;
            dl->word1 = jfgTexKseg0ToSeg0(tex0->tile_dl);
            dl++;

            dl->word0 = JFG_TEX_DL_CMD_SPR_TILE_DL;
            dl->word1 = jfgTexKseg0ToSeg0(&tex1->tile_dl->settimg_1);
            dl++;

            for (cmd_idx = 0; cmd_idx < cmd_count; cmd_idx++) {
                *dl++ = *tile_dl_cursor++;
            }
        }

        dl->word0 = JFG_TEX_DL_CMD_RDPPIPESYNC;
        dl->word1 = 0U;
        dl++;
    } else {
        dl->word0 = JFG_TEX_DL_CMD_DL;
        dl->word1 = spr->dl_data.frame_dls[frame_idx];
        dl++;
    }

    if (is_ia2 != 0) {
        dl->word0 = JFG_TEX_DL_CMD_SETPRIMCOLOR;
        dl->word1 = JFG_TEX_COLOR_WHITE;
        dl++;
    }

    jfgTexEndGfxCursor(dl_cursor, dl);
}
