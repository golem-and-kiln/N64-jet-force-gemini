/* Blood spurt/splat rendering and spark allocation, gravity, and deallocation. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b18.h"

void bloodSpurtsDraw(BytePtr *dl_ptr, s32 *mtx_ptr, BytePtr *vtx_ptr) {
    BytePtr dl = *dl_ptr;
    s32 mtx = *mtx_ptr;
    BytePtr vtx = *vtx_ptr;
    JfgBloodSpurt *spurts = jfgBloodGetSpurts();
    JfgBloodHitSprite *hit_sprites = jfgBloodGetHitSprites();
    const JfgBloodColor *spurt_colors = jfgBloodGetSpurtColors();
    const JfgBloodColor *hit_colors = jfgBloodGetHitColors();
    s32 blood_sprite = gMod008_bloodspurtupdateall_bss_8;
    s32 alpha_scale = 0;
    u32 prim_color = 0U;
    u32 env_color = 0U;
    s32 idx;

    for (idx = 0; idx < JFG_BLOOD_SPURT_POOL_SIZE; idx++) {
        JfgBloodSpurt *spurt = &spurts[idx];
        u8 state = spurt->state;

        if (state != JFG_BLOOD_STATE_FREE) {
            const JfgBloodColor *col = &spurt_colors[spurt->color_idx];
            u32 gray;
            u32 r_term;
            u32 g_term;
            u32 b_term;

            alpha_scale = (s32)spurt->alpha_cur;
            gray = (u32)((alpha_scale * 0xFF) >> JFG_BLOOD_ALPHA_SHIFT) & 0xFF00U;
            prim_color = gray | (gray << 8) | (gray << 16) | 0xFFU;

            r_term = ((u32)(alpha_scale * col->r) << 11) & 0xFF000000U;
            g_term = ((u32)(alpha_scale * col->g) * 8U) & 0x00FF0000U;
            b_term = (u32)((alpha_scale * col->b) >> JFG_BLOOD_ALPHA_SHIFT) & 0x0000FF00U;
            env_color = r_term | g_term | b_term | 0xFFU;
        }

        if (((state == JFG_BLOOD_STATE_SPLASH) || (state == JFG_BLOOD_STATE_DECAL)) &&
            (spurt->has_splat != 0U)) {
            u32 fade_alpha = 0xFFU;
            OpaquePtr splat_tex;

            if (spurt->lifetime < JFG_BLOOD_DECAL_FADE_START) {
                fade_alpha = (u32)((spurt->lifetime * 0xFF) / JFG_BLOOD_DECAL_FADE_START);
            }

            splat_tex = jfgBloodGetTexture(2 + (s32)spurt->splat_tex_idx);
            if (splat_tex != NULL) {
                u32 vtx_rsp;
                f32 proj_z;
                f32 dist;
                f32 lift;
                f32 center_x;
                f32 center_y;
                f32 center_z;
                JfgBloodVtx *quad_vtx;

                texDPTextureX(&dl, splat_tex, JFG_BLOOD_TEX_DP_MODE, 0);

                jfgBloodEmitGfxCmd(&dl, JFG_BLOOD_GFX_RDPPIPESYNC, 0U);
                jfgBloodEmitGfxCmd(&dl, JFG_BLOOD_GFX_SETPRIMCOLOR, (prim_color & ~0xFFU) | fade_alpha);
                jfgBloodEmitGfxCmd(&dl, JFG_BLOOD_GFX_SETENVCOLOR, (env_color & ~0xFFU) | fade_alpha);

                vtx_rsp = jfgBloodVtxToRspAddr(vtx);
                jfgBloodEmitGfxCmd(
                    &dl,
                    JFG_BLOOD_GFX_VTX_BASE | ((((vtx_rsp & 6U) | 0x20U) & 0xFFU) << 16) | JFG_BLOOD_GFX_VTX_BYTES,
                    vtx_rsp
                );
                jfgBloodEmitGfxCmd(&dl, JFG_BLOOD_GFX_QUAD_TRI_CMD, jfgBloodQuadTriAddr());

                proj_z = -camGetProjZ(spurt->pos.x, spurt->pos.y, spurt->pos.z);
                dist = (proj_z < 0.0f) ? -proj_z : proj_z;
                dist -= JFG_BLOOD_SPLAT_DIST_MIN;
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
                if (dist > JFG_BLOOD_SPLAT_DIST_MAX) {
                    dist = JFG_BLOOD_SPLAT_DIST_MAX;
                }

                lift = JFG_BLOOD_SPLAT_LIFT_BASE + (dist * gMod008_bloodspurtupdateall_data_9);
                center_x = (spurt->splat_normal.x * lift) + spurt->pos.x;
                center_y = (spurt->splat_normal.y * lift) + spurt->pos.y;
                center_z = (spurt->splat_normal.z * lift) + spurt->pos.z;

                quad_vtx = jfgBloodVtxFromBytePtr(vtx);
                quad_vtx[0].x = (s16)(s32)(center_x + (f32)spurt->splat_vtx_a.x);
                quad_vtx[0].y = (s16)(s32)(center_y + (f32)spurt->splat_vtx_a.y);
                quad_vtx[0].z = (s16)(s32)(center_z + (f32)spurt->splat_vtx_a.z);
                quad_vtx[0].r = 0xFFU;
                quad_vtx[0].g = 0xFFU;
                quad_vtx[0].b = 0xFFU;
                quad_vtx[0].a = 0xFFU;

                quad_vtx[1].x = (s16)(s32)(center_x + (f32)spurt->splat_vtx_b.x);
                quad_vtx[1].y = (s16)(s32)(center_y + (f32)spurt->splat_vtx_b.y);
                quad_vtx[1].z = (s16)(s32)(center_z + (f32)spurt->splat_vtx_b.z);
                quad_vtx[1].r = 0xFFU;
                quad_vtx[1].g = 0xFFU;
                quad_vtx[1].b = 0xFFU;
                quad_vtx[1].a = 0xFFU;

                quad_vtx[2].x = (s16)(s32)(center_x - (f32)spurt->splat_vtx_b.x);
                quad_vtx[2].y = (s16)(s32)(center_y - (f32)spurt->splat_vtx_b.y);
                quad_vtx[2].z = (s16)(s32)(center_z - (f32)spurt->splat_vtx_b.z);
                quad_vtx[2].r = 0xFFU;
                quad_vtx[2].g = 0xFFU;
                quad_vtx[2].b = 0xFFU;
                quad_vtx[2].a = 0xFFU;

                quad_vtx[3].x = (s16)(s32)(center_x - (f32)spurt->splat_vtx_a.x);
                quad_vtx[3].y = (s16)(s32)(center_y - (f32)spurt->splat_vtx_a.y);
                quad_vtx[3].z = (s16)(s32)(center_z - (f32)spurt->splat_vtx_a.z);
                quad_vtx[3].r = 0xFFU;
                quad_vtx[3].g = 0xFFU;
                quad_vtx[3].b = 0xFFU;
                quad_vtx[3].a = 0xFFU;

                vtx += 4 * sizeof(JfgBloodVtx);
            }
        }

        switch (state) {
        case JFG_BLOOD_STATE_FLYING: {
            f32 vx = spurt->vel.x;
            f32 vy = spurt->vel.y;
            f32 vz = spurt->vel.z;
            f32 speed = sqrtf((vx * vx) + (vy * vy) + (vz * vz));
            f32 len_scale = (speed == 0.0f) ? 0.0f : (JFG_BLOOD_TRACER_LEN / speed);
            f32 factor = len_scale * spurt->scale;
            Vec3f tail_pos;

            tail_pos.x = spurt->pos.x - (vx * factor);
            tail_pos.y = spurt->pos.y - (vy * factor);
            tail_pos.z = spurt->pos.z - (vz * factor);

            jfgBloodDrawTracer(
                &dl,
                &vtx,
                jfgBloodGetTexture((s32)spurt->tracer_tex_idx),
                jfgBloodGetTracerTemplate(spurt->tracer_tex_idx),
                &spurt->pos,
                &tail_pos,
                spurt->scale * JFG_BLOOD_TRACER_WIDTH_SCALE,
                prim_color,
                env_color
            );
            break;
        }

        case JFG_BLOOD_STATE_SPLASH: {
            const JfgBloodColor *col = &spurt_colors[spurt->color_idx];
            u8 gray8 = (u8)(((alpha_scale * 0xFF) >> 13) & 0xFF);

            sprSetIA2ColOverride(
                gray8,
                gray8,
                gray8,
                (u8)(((col->r * alpha_scale) >> 13) & 0xFF),
                (u8)(((col->g * alpha_scale) >> 13) & 0xFF),
                (u8)(((col->b * alpha_scale) >> 13) & 0xFF)
            );
            camDoSpriteDirect(
                &dl,
                &mtx,
                &vtx,
                blood_sprite,
                (s16)(s32)spurt->pos.x,
                (s16)(s32)spurt->pos.y,
                (s16)(s32)spurt->pos.z,
                0,
                spurt->scale * gMod008_bloodspurtupdateall_data_10,
                jfgFloatToBitsS32(spurt->sprite_frame),
                JFG_BLOOD_SPRITE_STYLE,
                JFG_BLOOD_SPRITE_FLAGS
            );
            sprClearIA2ColOverride();
            break;
        }

        default:
            break;
        }
    }

    for (idx = 0; idx < JFG_BLOOD_HIT_SPRITE_POOL_SIZE; idx++) {
        JfgBloodHitSprite *hit = &hit_sprites[idx];

        if (hit->active != 0U) {
            s32 alpha8 = (s32)hit->alpha;
            const JfgBloodColor *col = &hit_colors[hit->color_idx];
            u8 gray8 = (u8)(((alpha8 * 0xFF) >> 8) & 0xFF);

            sprSetIA2ColOverride(
                gray8,
                gray8,
                gray8,
                (u8)(((col->r * alpha8) >> 8) & 0xFF),
                (u8)(((col->g * alpha8) >> 8) & 0xFF),
                (u8)(((col->b * alpha8) >> 8) & 0xFF)
            );
            camDoSpriteDirect(
                &dl,
                &mtx,
                &vtx,
                blood_sprite,
                (s16)(s32)hit->pos.x,
                (s16)(s32)hit->pos.y,
                (s16)(s32)hit->pos.z,
                0,
                JFG_BLOOD_HIT_SPRITE_SCALE,
                jfgFloatToBitsS32(hit->sprite_frame),
                JFG_BLOOD_SPRITE_STYLE,
                JFG_BLOOD_SPRITE_FLAGS
            );
        }
    }

    sprClearIA2ColOverride();
    jfgBloodEmitGfxCmd(&dl, JFG_BLOOD_GFX_SETPRIMCOLOR, JFG_BLOOD_GFX_COLOR_WHITE);

    *dl_ptr = dl;
    *mtx_ptr = mtx;
    *vtx_ptr = vtx;
}

void sparkSetGravity(f32 gravity) {
    jfgSparkSetGravity(gravity);
}

OpaquePtr sparkAdd(OpaquePtr desc_raw) {
    Wave8ModsObjectsJfgSparkSpawnDesc *desc = desc_raw;
    JfgSpark **pool = jfgSparkGetPool();
    s32 max_sparks = (multiPlayerGame != 0U)
        ? JFG_SPARK_MAX_MULTIPLAYER
        : JFG_SPARK_MAX_SINGLEPLAYER;
    JfgSpark *spark;
    JfgSparkTexHeader *tex;
    s16 u_max;
    s16 v_max;
    u8 alpha;

    if (gMod009_frontcleanupmap_bss_2 >= max_sparks) {
        return NULL;
    }

    spark = mmAlloc((s32)sizeof(JfgSpark), JFG_SPARK_ALLOC_TAG);
    if (spark == NULL) {
        jfgSparkMmFree(NULL);
        return NULL;
    }

    tex = texLoadTexture((s32)desc->tex_id);
    spark->tex = tex;
    if (tex != NULL) {
        u_max = (s16)(((s32)tex->width - 1) << 5);
        v_max = (s16)(((s32)tex->height - 1) << 5);

        spark->tris[0].flags = 0x40U;
        spark->tris[0].v0 = 0U;
        spark->tris[0].v1 = 1U;
        spark->tris[0].v2 = 2U;
        spark->tris[0].s0 = u_max;
        spark->tris[0].t0 = 0;
        spark->tris[0].s1 = u_max;
        spark->tris[0].t1 = v_max;
        spark->tris[0].s2 = 0;
        spark->tris[0].t2 = 0;

        spark->tris[1].flags = 0x40U;
        spark->tris[1].v0 = 1U;
        spark->tris[1].v1 = 2U;
        spark->tris[1].v2 = 3U;
        spark->tris[1].s0 = u_max;
        spark->tris[1].t0 = v_max;
        spark->tris[1].s1 = 0;
        spark->tris[1].t1 = 0;
        spark->tris[1].s2 = 0;
        spark->tris[1].t2 = v_max;

        spark->prim_color = (u32)desc->color_a;
        spark->env_color = desc->color_b;
        spark->max_alpha = (s16)desc->alpha;
        spark->life = (s16)((s32)desc->lifetime * JFG_SPARK_LIFE_SCALE);

        alpha = (spark->life < JFG_SPARK_FADE_THRESHOLD)
            ? (u8)(((s32)spark->max_alpha * (s32)spark->life) >> 5)
            : (u8)spark->max_alpha;
        spark->prim_color = (spark->prim_color & ~0xFFU) | (u32)alpha;
        spark->env_color = (spark->env_color & ~0xFFU) | 0xFFU;

        spark->pos = desc->pos;
        spark->prev_pos = desc->pos;
        spark->vel.z = -desc->speed;
        mathOneFloatPY(&desc->yaw, &spark->vel);
        spark->scale = desc->scale;

        pool[gMod009_frontcleanupmap_bss_2] = spark;
        gMod009_frontcleanupmap_bss_2++;
    }

    return spark;
}

void sparkFree(OpaquePtr spark_raw) {
    JfgSpark *target = spark_raw;
    JfgSpark **pool = jfgSparkGetPool();
    s32 count = gMod009_frontcleanupmap_bss_2;
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        if (pool[idx] == target) {
            s32 shift;

            for (shift = idx; shift < (count - 1); shift++) {
                pool[shift] = pool[shift + 1];
            }
            if (target->tex != NULL) {
                texFreeTexture(target->tex);
            }
            jfgSparkMmFree(target);
            gMod009_frontcleanupmap_bss_2--;
            return;
        }
    }
}
