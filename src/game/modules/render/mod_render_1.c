/* Water droplet physics, ripple quad rendering, and screen refraction buffer lifecycle. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b07.h"

void dropletupdateall_step_1(void) {
    JfgDroplet *droplets = jfgDropletPool();
    const JfgDropletTexHeader *ripple_tex;
    s32 i;

    jfgDropletSetDropSprite(texLoadSprite(JFG_DROPLET_SPRITE_ID_DROP, 0));
    jfgDropletSetSplashSprite(texLoadSprite(JFG_DROPLET_SPRITE_ID_SPLASH, 0));
    jfgDropletSetRippleTex(texLoadTexture(JFG_DROPLET_TEX_ID_RIPPLE));

    for (i = 0; i < JFG_DROPLET_MAX_COUNT; i++) {
        s32 buf_idx;

        droplets[i].state = JFG_DROPLET_STATE_INACTIVE;
        for (buf_idx = 0; buf_idx < 2; buf_idx++) {
            s32 vtx_idx;

            for (vtx_idx = 0; vtx_idx < 4; vtx_idx++) {
                droplets[i].vtx_bufs[buf_idx][vtx_idx].r = JFG_DROPLET_ALPHA_OPAQUE;
                droplets[i].vtx_bufs[buf_idx][vtx_idx].g = JFG_DROPLET_ALPHA_OPAQUE;
                droplets[i].vtx_bufs[buf_idx][vtx_idx].b = JFG_DROPLET_ALPHA_OPAQUE;
                droplets[i].vtx_bufs[buf_idx][vtx_idx].a = JFG_DROPLET_ALPHA_OPAQUE;
            }
        }
    }

    gMod001_dropletupdateall_data_5 = 0;
    ripple_tex = jfgDropletGetRippleTexHeader();
    if (ripple_tex != NULL) {
        JfgDropletTri *quad_tris = jfgDropletQuadTris();
        s16 tex_s_max = (s16)(((s32)ripple_tex->width - 1) << 5);
        s16 tex_t_max = (s16)(((s32)ripple_tex->height - 1) << 5);

        quad_tris[0].s1 = tex_s_max;
        quad_tris[0].s2 = tex_s_max;
        quad_tris[0].t2 = tex_t_max;
        quad_tris[1].s1 = tex_s_max;
        quad_tris[1].t1 = tex_t_max;
        quad_tris[1].t2 = tex_t_max;
    }

    gMod001_dropletupdateall_bss_4 = 1;
}

void dropletFreeLib(void) {
    OpaquePtr drop_sprite = jfgDropletGetDropSpriteOpaque();
    OpaquePtr splash_sprite = jfgDropletGetSplashSpriteOpaque();
    OpaquePtr ripple_tex = jfgDropletGetRippleTexOpaque();

    if (drop_sprite != NULL) {
        texFreeSprite(drop_sprite);
    }
    if (splash_sprite != NULL) {
        texFreeSprite(splash_sprite);
    }
    if (ripple_tex != NULL) {
        texFreeTexture(ripple_tex);
    }
    gMod001_dropletupdateall_bss_4 = 0;
}

OpaquePtr dropletAdd(
    f32 scale,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 ground_y,
    f32 vel_x,
    f32 vel_y,
    f32 vel_z
) {
    JfgDroplet *droplets = jfgDropletPool();
    s32 i;

    if (gMod001_dropletupdateall_bss_4 == 0) {
        dropletupdateall_step_1();
    }

    if (gMod001_dropletupdateall_data_5 >= JFG_DROPLET_MAX_COUNT) {
        return NULL;
    }

    for (i = 0; i < JFG_DROPLET_MAX_COUNT; i++) {
        if (droplets[i].state == JFG_DROPLET_STATE_INACTIVE) {
            JfgDroplet *droplet = &droplets[i];

            droplet->flags_04 = 0;
            droplet->state = JFG_DROPLET_STATE_FALLING;
            droplet->life = JFG_DROPLET_LIFE_INIT;
            droplet->scale = scale;
            droplet->pos.x = pos_x;
            droplet->pos.y = pos_y;
            droplet->pos.z = pos_z;
            droplet->ground_y = ground_y;
            droplet->vel.x = vel_x;
            droplet->vel.y = vel_y;
            droplet->vel.z = vel_z;
            droplet->vtx_buf_idx = 1;
            droplet->splash_timer = 0.0f;
            gMod001_dropletupdateall_data_5 += 1;
            return droplet;
        }
    }

    return NULL;
}

OpaquePtr dropletUpdate(OpaquePtr droplet_raw, OpaquePtr ticks_raw) {
    JfgDroplet *droplet = droplet_raw;
    s32 remaining_ticks = jfgDropletTicksFromOpaque(ticks_raw);

    runlinkSetDestructTimer(
        JFG_DROPLET_DESTRUCT_MOD_ID,
        JFG_DROPLET_DESTRUCT_TIMEOUT,
        JFG_DROPLET_DESTRUCT_PARAM
    );

    if (droplet->state == JFG_DROPLET_STATE_FALLING) {
        while (remaining_ticks > 0) {
            remaining_ticks -= 1;
            droplet->pos.y += droplet->vel.y;
            droplet->pos.x += droplet->vel.x;
            droplet->vel.y -= gMod001_dropletupdateall_data_6;
            droplet->pos.z += droplet->vel.z;
            if (droplet->pos.y < droplet->ground_y) {
                droplet->pos.y = droplet->ground_y;
                droplet->state = JFG_DROPLET_STATE_SPLASHING;
                break;
            }
        }
    }

    if (droplet->state == JFG_DROPLET_STATE_SPLASHING) {
        while (remaining_ticks > 0) {
            remaining_ticks -= 1;
            droplet->splash_timer += JFG_DROPLET_SPLASH_TIME_STEP;
            droplet->life = (u8)(droplet->life - JFG_DROPLET_LIFE_STEP);
            if (droplet->life == 0U) {
                droplet->state = JFG_DROPLET_STATE_INACTIVE;
                gMod001_dropletupdateall_data_5 -= 1;
                break;
            }
        }

        if (droplet->state != JFG_DROPLET_STATE_INACTIVE) {
            s32 next_buf = 1 - droplet->vtx_buf_idx;
            JfgDropletVtx *vtx = droplet->vtx_bufs[next_buf];
            f32 half_size = droplet->scale * (
                JFG_DROPLET_RIPPLE_MAX_RADIUS -
                (JFG_DROPLET_RIPPLE_RADIUS_STEP * (f32)droplet->life)
            );
            s16 ground_y_s16 = (s16)(s32)droplet->ground_y;

            droplet->vtx_buf_idx = next_buf;
            vtx[0].x = (s16)(s32)(droplet->pos.x - half_size);
            vtx[0].y = ground_y_s16;
            vtx[0].z = (s16)(s32)(droplet->pos.z + half_size);
            vtx[1].x = (s16)(s32)(droplet->pos.x + half_size);
            vtx[1].y = ground_y_s16;
            vtx[1].z = (s16)(s32)(droplet->pos.z + half_size);
            vtx[2].x = (s16)(s32)(droplet->pos.x - half_size);
            vtx[2].y = ground_y_s16;
            vtx[2].z = (s16)(s32)(droplet->pos.z - half_size);
            vtx[3].x = (s16)(s32)(droplet->pos.x + half_size);
            vtx[3].y = ground_y_s16;
            vtx[3].z = (s16)(s32)(droplet->pos.z - half_size);
        }
    }

    return NULL;
}

void dropletUpdateAll(OpaquePtr ticks_raw) {
    JfgDroplet *droplets = jfgDropletPool();
    s32 i;

    if (gMod001_dropletupdateall_data_5 == 0) {
        return;
    }

    for (i = 0; i < JFG_DROPLET_MAX_COUNT; i++) {
        if (droplets[i].state != JFG_DROPLET_STATE_INACTIVE) {
            dropletUpdate(&droplets[i], ticks_raw);
        }
    }
}

void dropletupdateall_step_2(OpaquePtr droplet_raw, BytePtr *dl_cursor, s32 mtx_cursor, s32 vtx_cursor) {
    JfgDroplet *droplet = droplet_raw;
    const JfgDropletLevelHeader *level;
    f32 saved_scale;

    if (((droplet->state != JFG_DROPLET_STATE_FALLING) || (jfgDropletGetDropSpriteId() == 0)) &&
        (droplet->state != JFG_DROPLET_STATE_SPLASHING)) {
        return;
    }

    level = jfgDropletGetLevelHeader();
    saved_scale = droplet->scale;

    if (droplet->state != JFG_DROPLET_STATE_SPLASHING) {
        sprSetIA2ColOverride(
            JFG_DROPLET_ALPHA_OPAQUE,
            JFG_DROPLET_ALPHA_OPAQUE,
            JFG_DROPLET_ALPHA_OPAQUE,
            level->water_r,
            level->water_g,
            level->water_b
        );
        droplet->scale = saved_scale;
        camDoSprite(
            dl_cursor,
            jfgDropletS32ToMtxCursor(mtx_cursor),
            jfgDropletS32ToVtxCursor(vtx_cursor),
            droplet,
            jfgDropletGetDropSpriteId(),
            JFG_DROPLET_FALL_DRAW_MODE,
            JFG_DROPLET_ALPHA_OPAQUE
        );
        sprClearIA2ColOverride();
    } else {
        const JfgDropletSpriteHeader *splash_sprite = jfgDropletGetSplashSpriteHeader();
        const JfgDropletVtx *vtx_buf = droplet->vtx_bufs[droplet->vtx_buf_idx];
        u32 vtx_seg0 = jfgDropletKseg0ToSeg0(vtx_buf);
        u32 vtx_cmd_w0 =
            JFG_DROPLET_GFX_CMD_VTX_BASE |
            ((((vtx_seg0 & JFG_DROPLET_GFX_CMD_VTX_ALIGN_MSK) | JFG_DROPLET_GFX_CMD_VTX_COUNT_BIT) & 0xFFU) << 16);

        texDPTextureX(dl_cursor, jfgDropletGetRippleTexOpaque(), JFG_DROPLET_RIPPLE_TEX_MODE, 0);

        if ((s32)droplet->life < JFG_DROPLET_FADE_THRESHOLD) {
            u32 fade_alpha = ((u32)droplet->life << JFG_DROPLET_ALPHA_SHIFT) & JFG_DROPLET_ALPHA_OPAQUE;
            jfgDropletEmitGfxCmd(
                dl_cursor,
                JFG_DROPLET_GFX_SETPRIMCOLOR,
                JFG_DROPLET_COLOR_WHITE_RGB0 | fade_alpha
            );
        }

        jfgDropletEmitGfxCmd(dl_cursor, vtx_cmd_w0, vtx_seg0);
        jfgDropletEmitGfxCmd(
            dl_cursor,
            JFG_DROPLET_GFX_CMD_TRI2_QUAD,
            jfgDropletPtrWord(jfgDropletQuadTris())
        );

        if ((splash_sprite != NULL) && (droplet->splash_timer < (f32)splash_sprite->frame_count)) {
            u32 splash_prim =
                ((u32)level->water_r << 24) |
                ((u32)level->water_g << 16) |
                ((u32)level->water_b << 8) |
                JFG_DROPLET_SPLASH_ALPHA;

            droplet->scale = saved_scale * gMod001_dropletupdateall_data_7;
            jfgDropletEmitGfxCmd(dl_cursor, JFG_DROPLET_GFX_SETPRIMCOLOR, splash_prim);
            jfgDropletEmitGfxCmd(dl_cursor, JFG_DROPLET_GFX_SETENVCOLOR, JFG_DROPLET_COLOR_WHITE_RGB0);
            camDoSprite(
                dl_cursor,
                jfgDropletS32ToMtxCursor(mtx_cursor),
                jfgDropletS32ToVtxCursor(vtx_cursor),
                droplet,
                jfgDropletGetSplashSpriteId(),
                JFG_DROPLET_SPLASH_DRAW_MODE,
                0U
            );
        }
    }

    droplet->scale = saved_scale;
    jfgDropletEmitGfxCmd(dl_cursor, JFG_DROPLET_GFX_RDPPIPESYNC, 0U);
    jfgDropletEmitGfxCmd(dl_cursor, JFG_DROPLET_GFX_SETENVCOLOR, JFG_DROPLET_COLOR_WHITE_RGBA);
    jfgDropletEmitGfxCmd(dl_cursor, JFG_DROPLET_GFX_SETPRIMCOLOR, JFG_DROPLET_COLOR_WHITE_RGBA);
}

void dropletDrawAll(BytePtr *dl_cursor, s32 mtx_cursor, s32 vtx_cursor) {
    JfgDroplet *droplets = jfgDropletPool();
    const JfgDropletCamState *cam;
    s32 active_indices[JFG_DROPLET_MAX_COUNT];
    f32 dist_sq[JFG_DROPLET_MAX_COUNT];
    s32 count = 0;
    s32 i;

    if ((gMod001_dropletupdateall_bss_4 == 0) || (gMod001_dropletupdateall_data_5 == 0)) {
        return;
    }

    cam = jfgDropletGetCamera();
    for (i = 0; i < JFG_DROPLET_MAX_COUNT; i++) {
        if (droplets[i].state != JFG_DROPLET_STATE_INACTIVE) {
            f32 dx = droplets[i].pos.x - cam->pos.x;
            f32 dy = droplets[i].pos.y - cam->pos.y;
            f32 dz = droplets[i].pos.z - cam->pos.z;

            active_indices[count] = i;
            dist_sq[count] = (dx * dx) + (dy * dy) + (dz * dz);
            count += 1;
        }
    }

    if (count >= 2) {
        s32 sorted;

        do {
            s32 j;

            sorted = 1;
            for (j = 0; j < (count - 1); j++) {
                if (dist_sq[j + 1] < dist_sq[j]) {
                    f32 swap_dist = dist_sq[j];
                    s32 swap_idx = active_indices[j];

                    dist_sq[j] = dist_sq[j + 1];
                    dist_sq[j + 1] = swap_dist;
                    active_indices[j] = active_indices[j + 1];
                    active_indices[j + 1] = swap_idx;
                    sorted = 0;
                }
            }
        } while (sorted == 0);
    }

    for (i = 0; i < count; i++) {
        dropletupdateall_step_2(&droplets[active_indices[i]], dl_cursor, mtx_cursor, vtx_cursor);
    }
}

void _AutoExit00001(void) {
    dropletFreeLib();
}

void refractInit(void) {
    s32 width = 0;
    s32 height = 0;
    s32 done_msg = 0;
    OpaquePtr raw_buf;
    s32 aligned_buf;
    s32 *refract_bufs;

    if (gMod002_refractinit_bss_2 != 0U) {
        return;
    }

    refractTaskActive = 0;
    refractWhichBuffer = 0;
    refractDelay = JFG_REFRACT_DEFAULT_DELAY;
    gMod001_dropletupdateall_bss_2 = 0;

    viGetCurrentSize(&width, &height);
    raw_buf = mmAlloc((width * height * 4) + (s32)JFG_REFRACT_ALIGN_BYTES, -1);
    jfgRefractSetAllocBase(raw_buf);

    if (raw_buf == NULL) {
        refractFreeAll();
        return;
    }

    aligned_buf = jfgRefractAlign64(raw_buf);
    refract_bufs = jfgRefractGetBufferArray();
    refract_bufs[0] = aligned_buf;
    refract_bufs[1] = aligned_buf + (width * height * 2);
    refractCurrentBuffer = refract_bufs[refractWhichBuffer];

    while (osRecvMesg(&refractDoneMsgQueue, &done_msg, 0) == 0) {
    }

    gMod002_refractinit_bss_2 = 1U;
}

void refractFreeAll(void) {
    OpaquePtr alloc_base = jfgRefractGetAllocBase();

    if (alloc_base != NULL) {
        jfgRefractMmFree(alloc_base);
        gMod001_dropletupdateall_bss_2 = 0;
    }
}

void _AutoExit00002(void) {
    refractFreeAll();
}
