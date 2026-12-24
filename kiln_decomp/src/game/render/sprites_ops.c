/* Weather setup, parameter transitions, and per-frame particle/rain update. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b16.h"

void setupWeather(
    s32 weather_type,
    s32 particle_count,
    s32 vel_x,
    s32 vel_y,
    s32 vel_z,
    s32 density,
    s32 alpha
) {
    JfgWeatherState *state = jfgWeatherState();
    JfgWeatherConfig *cfg = jfgWeatherConfig();
    const JfgWeatherConfig *presets = jfgWeatherPresets();
    const JfgWeatherConfig *preset;
    JfgWeatherParticle *particles;
    u32 *vtx_bufs = jfgWeatherVtxBufWords();
    const JfgWeatherTexHdr *tex_hdr;
    JfgWeatherTri *tris;
    s16 s_max;
    s16 t_max;
    s32 vtx_count;
    s32 vtx_bytes;
    s32 buf_idx;
    s32 idx;

    freeWeather();

    state->vel_x_cur = vel_x;
    state->vel_x_step = 0;
    state->vel_x_target = vel_x;
    state->vel_y_cur = vel_y;
    state->vel_y_step = 0;
    state->vel_y_target = vel_y;
    state->vel_z_step = 0;
    state->density_step = 0;
    state->alpha_step = 0;
    state->timer = 0;
    state->vel_z_cur = vel_z;
    state->vel_z_target = vel_z;
    state->density_cur = density;
    state->density_target = density;
    state->alpha_cur = alpha;
    state->alpha_target = alpha;

    if (weather_type >= JFG_WEATHER_MAX_TYPE) {
        weather_type = JFG_WEATHER_MODE_RAIN;
    }

    preset = &presets[weather_type];
    if (preset->mode_or_tex_word == JFG_WEATHER_MODE_RAIN) {
        /* TODO: game_api.h omits 3rd arg (alpha + 1) on render_helper_12. */
        render_helper_12(particle_count, density + 1);
        return;
    }

    *cfg = *preset;
    cfg->particle_data_word = jfgSpriteOpaqueWord(
        mmAlloc(cfg->variant_count * JFG_WEATHER_PARTICLE_DATA_STRIDE, JFG_WEATHER_ALLOC_TAG)
    );
    if (preset->mode_or_tex_word == JFG_WEATHER_MODE_SNOW) {
        render_helper_19();
    }

    gEngineStateVar_449 = particle_count;
    gEngineDataVar_360 = jfgSpriteOpaqueAsS32Ptr(mmAlloc(particle_count * 2, JFG_WEATHER_ALLOC_TAG));
    gEngineDataVar_354 = jfgSpriteOpaqueAsS32Ptr(
        mmAlloc(particle_count * (s32)sizeof(JfgWeatherParticle), JFG_WEATHER_ALLOC_TAG)
    );
    particles = jfgWeatherParticles();

    for (idx = 0; idx < gEngineStateVar_449; idx += 1) {
        particles[idx].x = mathRnd(0, cfg->mask_x);
        particles[idx].y = mathRnd(0, cfg->mask_y);
        particles[idx].z = mathRnd(0, cfg->mask_z);
        particles[idx].phase_x = (s8)(1U << ((u32)(mathRnd(0, 0x20) + 5) & 31U));
        particles[idx].phase_y = (s8)(1U << ((u32)(mathRnd(0, 0x20) + 5) & 31U));
        particles[idx].phase_z = (s8)(1U << ((u32)(mathRnd(0, 0x20) + 5) & 31U));
        particles[idx].variant = (s8)mathRnd(0, cfg->variant_count - 1);
    }

    vtx_count = particle_count * JFG_WEATHER_VTX_PER_PARTICLE;
    vtx_bytes = vtx_count * (s32)sizeof(Wave3bMenuRenderJfgWeatherVtx);
    vtx_bufs[0] = jfgSpriteOpaqueWord(mmAlloc(vtx_bytes, JFG_WEATHER_ALLOC_TAG));
    vtx_bufs[1] = jfgSpriteOpaqueWord(mmAlloc(vtx_bytes, JFG_WEATHER_ALLOC_TAG));

    for (buf_idx = 0; buf_idx < 2; buf_idx += 1) {
        Wave3bMenuRenderJfgWeatherVtx *vtx = jfgWeatherVtxBufPtr(vtx_bufs[buf_idx]);

        for (idx = 0; idx < vtx_count; idx += 1) {
            vtx[idx].r = JFG_WEATHER_VTX_ALPHA_OPAQUE;
            vtx[idx].g = JFG_WEATHER_VTX_ALPHA_OPAQUE;
            vtx[idx].b = JFG_WEATHER_VTX_ALPHA_OPAQUE;
            vtx[idx].a = JFG_WEATHER_VTX_ALPHA_OPAQUE;
        }
    }

    tex_hdr = jfgWeatherTexHdr(cfg->mode_or_tex_word);
    s_max = (s16)(((s32)tex_hdr->width_shift << 5) - 1);
    t_max = (s16)(((s32)tex_hdr->height_shift << 5) - 1);

    gEngineDataVar_359 = jfgSpriteOpaqueAsS32Ptr(
        mmAlloc(gEngineStateVar_454 * (s32)sizeof(JfgWeatherTri), JFG_WEATHER_ALLOC_TAG)
    );
    tris = jfgWeatherTris();

    for (idx = 0; idx < gEngineStateVar_454; idx += 2) {
        u8 v_base = (u8)(idx * 2);

        tris[idx].flags = 0U;
        tris[idx].v0 = (u8)(v_base + 3U);
        tris[idx].v1 = (u8)(v_base + 1U);
        tris[idx].v2 = v_base;
        tris[idx].s0 = 0;
        tris[idx].t0 = t_max;
        tris[idx].s1 = s_max;
        tris[idx].t1 = 0;
        tris[idx].s2 = 0;
        tris[idx].t2 = 0;

        tris[idx + 1].flags = 0U;
        tris[idx + 1].v0 = (u8)(v_base + 3U);
        tris[idx + 1].v1 = (u8)(v_base + 2U);
        tris[idx + 1].v2 = (u8)(v_base + 1U);
        tris[idx + 1].s0 = 0;
        tris[idx + 1].t0 = t_max;
        tris[idx + 1].s1 = s_max;
        tris[idx + 1].t1 = t_max;
        tris[idx + 1].s2 = s_max;
        tris[idx + 1].t2 = 0;
    }

    gEngineStateVar_455 = 0;
}

void changeWeather(s32 vel_x, s32 vel_y, s32 vel_z, s32 density, s32 alpha, s32 duration) {
    JfgWeatherState *state = jfgWeatherState();

    if ((duration > 0)
        && ((vel_x != state->vel_x_target)
            || (vel_y != state->vel_y_target)
            || (vel_z != state->vel_z_target)
            || (density != state->density_cur)
            || (alpha != state->alpha_cur))) {
        state->vel_x_target = vel_x;
        state->vel_y_target = vel_y;
        state->vel_z_target = vel_z;
        state->vel_x_step = (vel_x - state->vel_x_cur) / duration;
        state->vel_y_step = (vel_y - state->vel_y_cur) / duration;
        state->vel_z_step = (vel_z - state->vel_z_cur) / duration;

        if (gEngineDataVar_373 == 0) {
            state->density_target = density;
            state->alpha_target = alpha;
            state->timer = duration;
            state->density_step = (density - state->density_cur) / duration;
            state->alpha_step = (alpha - state->alpha_cur) / duration;
        } else {
            state->density_cur = density;
            state->alpha_cur = alpha;
            state->timer = 0;
            render_helper_14(density + 1, alpha + 1, (f32)duration / JFG_WEATHER_FRAMES_PER_SEC);
        }
    }
}

void doWeather(s32 *gfx_ptr, s32 *mtx_ptr, s32 *vtx_ptr, s32 *pol_ptr, s32 update_rate) {
    JfgWeatherState *state = jfgWeatherState();
    JfgWeatherLimits *limits = jfgWeatherLimits();
    u32 *vtx_bufs = jfgWeatherVtxBufWords();

    gEngineStateVar_456 = (u32)(*gfx_ptr);
    gEngineStateVar_457 = *mtx_ptr;
    gEngineStateVar_458 = (u32)(*vtx_ptr);
    gEngineStateVar_459 = *pol_ptr;
    gEngineStateVar_460 = camGetPtr();
    gEngineStateVar_461 = jfgSpriteAddrWord(camGetRotationMtx());

    if (gEngineDataVar_373 != 0) {
        render_helper_15(update_rate);
    } else {
        if (state->timer > 0) {
            if (update_rate < state->timer) {
                state->density_cur += state->density_step * update_rate;
                state->vel_x_cur += state->vel_x_step * update_rate;
                state->vel_y_cur += state->vel_y_step * update_rate;
                state->timer -= update_rate;
                state->vel_z_cur += state->vel_z_step * update_rate;
                state->alpha_cur += state->alpha_step * update_rate;
            } else {
                state->timer = 0;
                state->density_cur = state->density_target;
                state->vel_x_cur = state->vel_x_target;
                state->vel_y_cur = state->vel_y_target;
                state->vel_z_cur = state->vel_z_target;
                state->alpha_cur = state->alpha_target;
            }
        }

        gEngineStateVar_450 = (s32)((u32)gEngineStateVar_449 * (u32)state->density_cur) >> 16;
        limits->cur_z = (s32)((u32)limits->min_z + ((u32)(limits->max_z - limits->min_z) * (u32)state->alpha_cur)) >> 16;
        render_helper_20(update_rate);

        if ((gEngineStateVar_450 > 0) && (limits->cur_z < (s32)limits->min_z)) {
            gEngineDataVar_357 = jfgSpriteWordAsOpaque(vtx_bufs[gEngineStateVar_455]);
            render_helper_10();
            render_helper_11();
            gEngineStateVar_455 = (s8)(1 - gEngineStateVar_455);
        }
    }

    *gfx_ptr = (s32)gEngineStateVar_456;
    *mtx_ptr = gEngineStateVar_457;
    *vtx_ptr = (s32)gEngineStateVar_458;
    *pol_ptr = gEngineStateVar_459;
}
