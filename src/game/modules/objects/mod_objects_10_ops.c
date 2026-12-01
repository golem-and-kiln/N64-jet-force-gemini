/* Lock-on reticle rendering, noisy screen fade, track vertex fade, texture scrollers, and light changers. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b02.h"

void animseqlockondraw_step_1(s16 x, s16 y, s32 width, s32 height, s32 red, s32 green, s32 blue, s32 alpha) {
    JfgB02Rect rects[JFG_ANIMSEQ_LOCKON_RECTS];
    s16 x_end = (s16)((s32)x + width);
    s16 y_end = (s16)((s32)y + height);
    s16 x_min = (s16)(x - 2);
    s16 y_min = (s16)(y - 2);
    s16 x_outer = (s16)(x_end + 2);
    s16 y_outer = (s16)(y_end + 2);
    s16 x_inner_end = (s16)(x_end + 1);
    s16 y_inner_start = (s16)(y + 1);
    u32 color = (u32)((red << 24) | (green << 16) | (blue << 8) | (alpha & 0xFF));

    rects[0].x0 = x_min;
    rects[0].y0 = y_min;
    rects[0].x1 = x_outer;
    rects[0].y1 = (s16)(y + 3);
    rects[0].color = 0U;

    rects[1].x0 = x;
    rects[1].y0 = y;
    rects[1].x1 = x_inner_end;
    rects[1].y1 = y_inner_start;
    rects[1].color = color;

    rects[2].x0 = x_min;
    rects[2].y0 = y_min;
    rects[2].x1 = (s16)(x + 3);
    rects[2].y1 = y_outer;
    rects[2].color = 0U;

    rects[3].x0 = x;
    rects[3].y0 = y_inner_start;
    rects[3].x1 = (s16)(x + 1);
    rects[3].y1 = y_end;
    rects[3].color = color;

    rects[4].x0 = (s16)(x_end - 2);
    rects[4].y0 = y_min;
    rects[4].x1 = (s16)(x_end + 3);
    rects[4].y1 = y_outer;
    rects[4].color = 0U;

    rects[5].x0 = x_end;
    rects[5].y0 = y_inner_start;
    rects[5].x1 = x_inner_end;
    rects[5].y1 = y_end;
    rects[5].color = color;

    rects[6].x0 = x_min;
    rects[6].y0 = (s16)(y_end - 2);
    rects[6].x1 = x_outer;
    rects[6].y1 = (s16)(y_end + 3);
    rects[6].color = 0U;

    rects[7].x0 = x;
    rects[7].y0 = y_end;
    rects[7].x1 = x_inner_end;
    rects[7].y1 = (s16)(y_end + 1);
    rects[7].color = color;

    /* TODO: binary passes BytePtr *dl_cursor in $a0 before x; game_api.h omits arg 0. */
    frontDrawRectangles(jfgB02MainDlCursorPtr(), jfgB02RectCountAsS16Ptr(JFG_ANIMSEQ_LOCKON_RECTS), rects, 0);
}

s32 animseqLockOnDraw(s16 dl_cursor_unused) {
    JfgB02LockonSlot *slots = jfgB02GetLockonSlots();
    s32 slot_idx;

    /* TODO: binary receives BytePtr *dl_cursor in $a0; game_api.h types it s16. */
    (void)dl_cursor_unused;

    for (slot_idx = 0; slot_idx < JFG_ANIMSEQ_LOCKON_SLOTS; slot_idx++) {
        JfgB02LockonSlot *slot = &slots[slot_idx];
        JfgB02AnimPath *path;
        JfgB02AnimObj *obj;
        f32 proj_x = 0.0f;
        f32 proj_y = 0.0f;

        if (slot->state_00 == -1) {
            continue;
        }

        path = jfgB02GetAnimPath(slot->path_id);
        if (path == NULL) {
            continue;
        }

        obj = path->obj;
        if (obj == NULL) {
            continue;
        }

        if (camProjectPoint(obj->pos.x, obj->pos.y, obj->pos.z, &proj_x, &proj_y, 1U) != 0) {
            s32 alpha = JFG_ANIMSEQ_LOCKON_BASE_ALPHA;
            s32 prev_half_size = -1;
            s32 ring_idx;

            for (ring_idx = 0; ring_idx < JFG_ANIMSEQ_LOCKON_RINGS; ring_idx++) {
                s32 half_size = ((s32)slot->ring_radii[ring_idx] * 8) + 0x10;
                if (half_size != prev_half_size) {
                    s32 size = half_size * 2;
                    animseqlockondraw_step_1(
                        (s16)((s32)proj_x - half_size),
                        (s16)((s32)proj_y - half_size),
                        size,
                        size,
                        (s32)slot->red,
                        (s32)slot->green,
                        (s32)slot->blue,
                        alpha
                    );
                    prev_half_size = half_size;
                }
                alpha -= JFG_ANIMSEQ_LOCKON_ALPHA_STEP;
            }
        }
    }

    return 0;
}

void animseqStartNoisyFade(s16 red, s16 green, s16 blue, s16 target_alpha, s32 duration_frames) {
    fadeR = (s32)red;
    fadeG = green;
    fadeB = blue;
    fadeFromA = fadeA;
    fadeToA = target_alpha;
    fadeTime = (s16)duration_frames;
    fadeCount = (s16)duration_frames;
}

void animseqUpdateNoisyFade(s32 delta_frames) {
    if (fadeCount != 0) {
        fadeCount = (s16)(fadeCount - delta_frames);
        fadeA = fadeToA;
        if (fadeCount > 0) {
            fadeA = (s16)(fadeA + (((s32)(fadeFromA - fadeToA) * (s32)fadeCount) / (s32)fadeTime));
            return;
        }
        fadeCount = 0;
    }
}

void animseqDrawNoisyFade(BytePtr *dl_cursor) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 inv_alpha;
    u32 prim_r;
    u32 prim_g;
    u32 prim_b;
    u32 prim_a;

    if (fadeA == 0) {
        return;
    }

    viGetCurrentSize(&screen_w, &screen_h);
    inv_alpha = 0xFF - (s32)fadeA;

    jfgB02EmitGfxCmd(
        dl_cursor,
        JFG_ANIMSEQ_GFX_OP_DL,
        jfgB02PtrToWord(&gMod046_animseqlockondraw_data_1)
    );

    prim_r = ((u32)((fadeR * inv_alpha) >> 8) & 0xFFU) << 24;
    prim_g = ((u32)(((s32)fadeG * inv_alpha) >> 8) & 0xFFU) << 16;
    prim_b = ((u32)(((s32)fadeB * inv_alpha) >> 8) & 0xFFU) << 8;
    prim_a = (u32)(s32)fadeA & 0xFFU;
    jfgB02EmitGfxCmd(dl_cursor, JFG_ANIMSEQ_GFX_OP_SETPRIMCOLOR, prim_r | prim_g | prim_b | prim_a);

    jfgB02EmitGfxCmd(
        dl_cursor,
        JFG_ANIMSEQ_GFX_OP_FILLRECT | (((u32)screen_w & 0x3FFU) << 14) | (((u32)screen_h & 0x3FFU) << 2),
        0U
    );

    texDPInit(dl_cursor);
    jfgB02EmitGfxCmd(dl_cursor, JFG_ANIMSEQ_GFX_OP_SETPRIMCOLOR, JFG_ANIMSEQ_COLOR_WHITE);
}

void animseqUpdateTrackFade(BytePtr block_flags, OpaquePtr track_raw, s32 delta_frames) {
    JfgB02TrackHeader *track = track_raw;
    JfgB02TrackBlock *blocks;
    s32 fade_r;
    s32 fade_g = 0;
    s32 fade_b = 0;
    s32 block_idx;

    fade_r = (s32)trackFadeEnd;
    if (trackFadeCount != 0) {
        s16 fade_val = trackFadeEnd;
        if (delta_frames < (s32)trackFadeCount) {
            trackFadeCount = (s16)(trackFadeCount - delta_frames);
            fade_val = (s16)(fade_val + (((s32)(trackFadeStart - trackFadeEnd) * (s32)trackFadeCount) / (s32)trackFadeTime));
        } else {
            trackFadeCount = 0;
        }
        trackFade = fade_val;
        fade_r = (s32)fade_val;
    }

    if (runlinkIsModuleLoaded(JFG_ANIMSEQ_MOD_MANTIS_LIGHTING) != 0) {
        mantisLightingGetTrackFade(&fade_r, &fade_g, &fade_b);
    } else if (runlinkIsModuleLoaded(JFG_ANIMSEQ_MOD_DAY) != 0) {
        dayGetTrackFade(&fade_r, &fade_g, &fade_b);
    } else {
        fade_g = fade_r;
        fade_b = fade_r;
    }

    if (runlinkIsModuleLoaded(JFG_ANIMSEQ_MOD_GIRL_MAGIC) != 0) {
        girlMagicTrackFade(&fade_r, &fade_g, &fade_b);
    }

    blocks = track->blocks;
    for (block_idx = 0; block_idx < (s32)track->block_count; block_idx++) {
        if (block_flags[block_idx] != 0U) {
            JfgB02TrackBlock *block = &blocks[block_idx];
            JfgB02TrackBlockFade *fade_data = block->fade_data;

            if (fade_data != NULL) {
                s32 clear_count = ((s32)block->vtx_count + 0xF) >> 4;
                s32 vtx_count = (s32)block->vtx_count;
                u16 *clear_words = fade_data->clear_words;
                u8 *src_rgb = fade_data->base_rgb;
                JfgB02TrackVertex *dst_vtx = block->vertices;
                s32 i;

                for (i = 0; i < clear_count; i++) {
                    clear_words[i] = 0U;
                }

                for (i = 0; i < vtx_count; i++) {
                    dst_vtx[i].r = (u8)(((s32)src_rgb[0] * fade_r) >> 8);
                    dst_vtx[i].g = (u8)(((s32)src_rgb[1] * fade_g) >> 8);
                    dst_vtx[i].b = (u8)(((s32)src_rgb[2] * fade_b) >> 8);
                    src_rgb += 3;
                }

                block->dirty_32 = 0U;
            }
        }
    }

    if (numexceptions > 0) {
        trackFadeExceptions();
    }
}

s32 animseqUpdateTextureScrollers(s16 delta_frames) {
    JfgB02ScrollSlot *slots = jfgB02GetScrollSlots();
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < JFG_ANIMSEQ_SCROLL_SLOTS; slot_idx++) {
        JfgB02ScrollSlot *slot = &slots[slot_idx];
        u8 packed_frac;
        s32 total_u;
        s32 total_v;

        if (slot->tex_idx == JFG_ANIMSEQ_SCROLL_EMPTY) {
            continue;
        }

        if (slot->timer != 0) {
            s32 step = (s32)slot->timer;
            if ((s32)delta_frames < step) {
                step = (s32)delta_frames;
            }
            slot->timer = (s16)(slot->timer - step);
            slot->u_speed += slot->u_accel * step;
            slot->v_speed += slot->v_accel * step;
        }

        packed_frac = slot->frac_uv;
        total_u = ((slot->u_speed * (s32)delta_frames) >> 8) + ((s32)packed_frac & 0xF);
        total_v = ((slot->v_speed * (s32)delta_frames) >> 8) + ((s32)packed_frac >> 4);
        trackAddTextureScroll((s32)slot->tex_idx, total_u >> 3, total_v >> 3);

        slot->frac_uv = (u8)((total_u & 7) | ((total_v & 7) << 4));
    }

    return 0;
}

s32 animseqUpdateLightChangers(s32 delta_frames) {
    JfgB02LightChanger *slots = jfgB02GetLightChangers();
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < JFG_ANIMSEQ_LIGHT_SLOTS; slot_idx++) {
        JfgB02LightChanger *slot = &slots[slot_idx];
        s32 target = slot->target_word;
        u8 red;
        u8 green;
        u8 blue;
        u8 intensity;

        if (target == 0) {
            continue;
        }

        red = slot->end_r;
        green = slot->end_g;
        blue = slot->end_b;
        intensity = slot->end_intensity;

        if (delta_frames >= (s32)slot->remaining_time) {
            slot->target_word = 0;
        } else {
            s32 t_fixed;
            slot->remaining_time = (s16)(slot->remaining_time - delta_frames);
            t_fixed = ((s32)slot->remaining_time << 16) / (s32)slot->total_time;
            red = (u8)((s32)red + ((((s32)slot->start_r - (s32)red) * t_fixed) >> 16));
            green = (u8)((s32)green + ((((s32)slot->start_g - (s32)green) * t_fixed) >> 16));
            blue = (u8)((s32)blue + ((((s32)slot->start_b - (s32)blue) * t_fixed) >> 16));
            intensity = (u8)((s32)intensity + ((((s32)slot->start_intensity - (s32)intensity) * t_fixed) >> 16));
        }

        if (target < 0) {
            OpaquePtr dyn_light = jfgB02S32AsOpaque(target);
            changeLightColour(dyn_light, (s8)red, (s8)green, (s8)blue);
            changeLightIntensity(dyn_light, (s32)intensity);
        } else {
            JfgB02LightTarget *static_light = jfgB02UnpackStaticLight(target);
            static_light->r_38 = red;
            static_light->g_39 = green;
            static_light->b_3A = blue;
            static_light->intensity_3B = intensity;
        }
    }

    return 0;
}
