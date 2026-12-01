/* Teleport effect update logic (ring animation, lighting, screen flash) and display-list rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b12.h"

void teleportEffectControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgTeleportObj *obj = obj_raw;
    JfgTeleportState *state = obj->state;
    f32 dt_f;
    s32 ring;

    if (state->target_player == NULL) {
        f32 best_dist_sq = gMod126_teleporteffectdraw_data_6;
        s32 list_pass;

        for (list_pass = 0; list_pass < 2; list_pass++) {
            s32 count = 0;
            JfgTeleportPlayerObj **players = (list_pass == 0)
                ? jfgTeleportPlayerList(&count)
                : jfgTeleportAnimPlayerList(&count);
            s32 i;

            for (i = 0; i < count; i++) {
                JfgTeleportPlayerObj *cand = players[i];
                f32 dx = cand->pos.x - obj->pos.x;
                f32 dy = cand->pos.y - obj->pos.y;
                f32 dz = cand->pos.z - obj->pos.z;
                f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    state->target_player = cand;
                }
            }
        }
    }

    state->buf_idx = (u8)(state->buf_idx ^ 1U);
    dt_f = (f32)delta_frames;

    for (ring = 0; ring < JFG_TELEPORT_RING_COUNT; ring++) {
        f32 prev_y;
        f32 dy_rate;
        f32 band_y[JFG_TELEPORT_BAND_COUNT][2];
        JfgTeleportLightSlice *light;
        JfgB12Vtx *vtx_cursor;
        s32 step;
        s32 band;

        state->ring_wave_phase[ring] = (s16)(state->ring_wave_phase[ring] + (delta_frames << 8));

        if (delta_frames < (s32)state->ring_delay[ring]) {
            state->ring_delay[ring] = (u8)((s32)state->ring_delay[ring] - delta_frames);
            turnLightOff(state->ring_lights[ring]);
            continue;
        }

        state->ring_delay[ring] = 0U;
        prev_y = state->ring_y[ring];

        if (state->drop_vel[ring] == 0.0f) {
            f32 wave_sin;
            f32 ring_amp = gMod126_teleporteffectdraw_data_7;
            f32 half_height_f = (f32)state->half_height;

            state->ring_pitch[ring] = (s16)((f32)state->ring_pitch[ring] +
                ((f32)(state->ring_pitch_speed[ring] * delta_frames) * state->spin_factor));
            state->ring_yaw[ring] = (s16)(state->ring_yaw[ring] + (state->ring_yaw_speed[ring] * delta_frames));
            state->ring_wave_phase[ring] = (s16)(state->ring_wave_phase[ring] + (delta_frames << 8));

            wave_sin = Sinf((u32)(s32)state->ring_wave_phase[ring]);
            state->ring_xz_scale[ring] = (Cosf((s32)state->ring_pitch[ring]) * ring_amp) +
                state->base_scale + (ring_amp * wave_sin);
            state->ring_y[ring] = (f32)(s16)(
                (Sinf((u32)(s32)state->ring_pitch[ring]) * half_height_f) + obj->pos.y + half_height_f
            );
        } else {
            state->ring_y[ring] = prev_y - (dt_f * state->drop_vel[ring]);
            state->drop_vel[ring] += dt_f * gMod126_teleporteffectdraw_data_8;
            if (state->ring_y[ring] < obj->pos.y) {
                state->ring_y[ring] = obj->pos.y;
                state->drop_vel[ring] = 0.0f;
            }
        }

        for (step = 0; step < delta_frames; step++) {
            u8 cur_alpha = state->ring_alpha[ring];

            state->ring_alpha[ring] = (u8)(cur_alpha + ((0xFF - (s32)cur_alpha) >> 3));
        }
        state->ring_alpha[ring] = 0xFFU;

        updateColourCycle(&state->ring_cycles[ring], delta_frames);

        light = state->ring_lights[ring];
        light->pos.x = obj->pos.x;
        light->pos.y = state->ring_y[ring];
        light->pos.z = obj->pos.z;
        turnLightOn(light);
        changeLightColour(
            light,
            (s8)state->ring_cycles[ring].rgba[0],
            (s8)state->ring_cycles[ring].rgba[1],
            (s8)state->ring_cycles[ring].rgba[2]
        );
        changeLightIntensity(light, (s32)state->ring_alpha[ring]);

        band_y[0][0] = 8.0f;
        band_y[0][1] = 1.0f;
        band_y[1][0] = 1.0f;
        band_y[1][1] = -1.0f;
        band_y[2][0] = -1.0f;
        band_y[2][1] = -8.0f;

        dy_rate = (state->ring_y[ring] - prev_y) / dt_f;
        if (dy_rate < 0.0f) {
            if (dy_rate < gMod126_teleporteffectdraw_data_9) {
                dy_rate = gMod126_teleporteffectdraw_data_10;
            }
            band_y[2][1] = -4.0f;
            band_y[0][0] = 8.0f * (1.0f - dy_rate);
        } else {
            if (jfgTeleportUpperClamp() < dy_rate) {
                dy_rate = gMod126_teleporteffectdraw_data_11;
            }
            band_y[0][0] = 4.0f;
            band_y[2][1] = -8.0f * (1.0f + dy_rate);
        }

        vtx_cursor = &state->ring_vtx[state->buf_idx][ring][0];
        for (band = 0; band < JFG_TELEPORT_BAND_COUNT; band++) {
            s16 angle = 0;
            s32 seg;

            for (seg = 0; seg < JFG_TELEPORT_SEG_COUNT; seg++) {
                s16 vx = (s16)(Sinf((u32)(s32)angle) * JFG_TELEPORT_RING_RADIUS);
                s16 vz = (s16)(Cosf((s32)angle) * JFG_TELEPORT_RING_RADIUS);

                vtx_cursor[0].x = vx;
                vtx_cursor[0].y = (s16)band_y[band][0];
                vtx_cursor[0].z = vz;
                vtx_cursor[0].r = 0xFFU;
                vtx_cursor[0].g = 0xFFU;
                vtx_cursor[0].b = 0xFFU;
                vtx_cursor[0].a = 0xFFU;

                vtx_cursor[1].x = vx;
                vtx_cursor[1].y = (s16)band_y[band][1];
                vtx_cursor[1].z = vz;
                vtx_cursor[1].r = 0xFFU;
                vtx_cursor[1].g = 0xFFU;
                vtx_cursor[1].b = 0xFFU;
                vtx_cursor[1].a = 0xFFU;

                vtx_cursor += 2;
                angle = (s16)(angle + 0x2000);
            }
        }
    }

    state->spin_factor += gMod126_teleporteffectdraw_data_12 * dt_f;
    state->elapsed_frames = (s16)(state->elapsed_frames + delta_frames);

    if (state->elapsed_frames >= JFG_TELEPORT_STAGE_FLASH) {
        f32 saved_y = obj->pos.y;

        obj->runtime_flags = 1;
        obj->pos.y = saved_y + state->ring_y[0];
        partUpdateTriggers(obj, delta_frames);
        obj->pos.y = saved_y;

        if (state->flash_triggered == 0U) {
            f32 bounce_height = 2.0f * (f32)state->half_height;
            f32 top_y = bounce_height + saved_y;
            f32 step_y = bounce_height / 5.0f;
            s32 step_idx;

            setupClearScreen(jfgTeleportClearColorPtr());
            state->flash_triggered = 1U;
            obj->runtime_flags = 3;

            for (step_idx = 0; step_idx < JFG_TELEPORT_BOUNCE_STEPS; step_idx++) {
                partUpdateTriggers(obj, 2);
                obj->pos.y += step_y;
                if (top_y < obj->pos.y) {
                    obj->pos.y = top_y - (obj->pos.y - top_y);
                    step_y = -step_y;
                } else if (obj->pos.y < saved_y) {
                    obj->pos.y = (saved_y - obj->pos.y) + saved_y;
                    step_y = -step_y;
                }
            }
        }

        if (state->elapsed_frames >= JFG_TELEPORT_STAGE_DONE) {
            state->elapsed_frames = JFG_TELEPORT_STAGE_DONE;
            if (state->target_player != NULL) {
                state->target_player->flags_06 = (s16)(state->target_player->flags_06 | JFG_TELEPORT_PLAYER_DONE_FLAG);
            }
            if (state->snd_handle != 0) {
                amSndStop();
            }
        }
    } else {
        if (state->snd_handle == 0) {
            amSndPlay(JFG_TELEPORT_SFX_CHARGE, &state->snd_handle);
        }
        jfgTeleportSetPitchDirect(state->snd_handle, ((f32)state->elapsed_frames / 360.0f) + 0.5f);
        if (state->elapsed_frames >= JFG_TELEPORT_STAGE_WARP_SFX) {
            amSndPlay(JFG_TELEPORT_SFX_ACTIVATE, NULL);
        }
    }

    if (state->spin_factor >= 5.0f) {
        state->spin_factor = 5.0f;
    }
}

void teleportEffectDraw(BytePtr *dl_ptr, s32 *mtx_ptr, s32 *vtx_ptr, OpaquePtr obj_raw) {
    JfgTeleportObj *obj = obj_raw;
    JfgTeleportState *state = obj->state;
    BytePtr dl_cursor = *dl_ptr;
    s32 mtx_cursor = *mtx_ptr;
    s32 vtx_cursor = *vtx_ptr;
    JfgTeleportQuadCmd *quad_cmds;
    s32 order[JFG_TELEPORT_RING_COUNT];
    f32 saved_y;
    s32 swapped;
    s32 i;
    s32 screen_w = 0;
    s32 screen_h = 0;

    if (state->elapsed_frames >= JFG_TELEPORT_STAGE_FLASH) {
        return;
    }

    texDPTextureX(&dl_cursor, obj->textures_6C[0], 0x207, 0);
    saved_y = obj->pos.y;

    for (i = 0; i < JFG_TELEPORT_RING_COUNT; i++) {
        order[i] = i;
    }

    do {
        swapped = 0;
        for (i = 0; i < (JFG_TELEPORT_RING_COUNT - 1); i++) {
            s32 idx_a = order[i];
            s32 idx_b = order[i + 1];

            if (state->ring_xz_scale[idx_b] < state->ring_xz_scale[idx_a]) {
                order[i] = idx_b;
                order[i + 1] = idx_a;
                swapped = 1;
            }
        }
    } while (swapped != 0);

    quad_cmds = jfgTeleportQuadCmdTable();
    for (i = 0; i < JFG_TELEPORT_RING_COUNT; i++) {
        s32 ring = order[i];
        u8 alpha = state->ring_alpha[ring];

        if (alpha != 0U) {
            Mtx44 ring_mtx;
            f32 xz_scale = state->ring_xz_scale[ring];
            u32 env_rgba;
            s32 band;

            obj->rot_x = state->ring_yaw[ring];
            obj->pos.y = state->ring_y[ring] + saved_y;

            jfgTeleportTranslateMtx(&ring_mtx, obj->pos, state->ring_y[ring]);
            matrixScale(xz_scale, state->ring_y_scale, xz_scale, &ring_mtx);
            matrixYawMtx((s32)state->ring_yaw[ring], &ring_mtx);
            camPushFloatModelMtx(&dl_cursor, &mtx_cursor, jfgTeleportMtxWords(&ring_mtx));

            jfgTeleportEmitGfx(&dl_cursor, JFG_TELEPORT_GFX_RDPPIPESYNC, 0U);
            jfgTeleportEmitGfx(
                &dl_cursor,
                JFG_TELEPORT_GFX_SETPRIMCOLOR,
                (u32)alpha | JFG_TELEPORT_PRIM_RGB_WHITE
            );
            env_rgba = ((u32)state->ring_cycles[ring].rgba[0] << 24) |
                       ((u32)state->ring_cycles[ring].rgba[1] << 16) |
                       ((u32)state->ring_cycles[ring].rgba[2] << 8) |
                       (u32)alpha;
            jfgTeleportEmitGfx(&dl_cursor, JFG_TELEPORT_GFX_SETENVCOLOR, env_rgba);

            for (band = 0; band < JFG_TELEPORT_BAND_COUNT; band++) {
                const JfgB12Vtx *band_vtx = &state->ring_vtx[state->buf_idx][ring][band * 16];
                u32 vtx_addr = jfgTeleportKseg0Addr(band_vtx);
                u32 vtx_cmd_hi = ((((vtx_addr & 6U) | 0x80U) & 0xFFU) << 16) | JFG_TELEPORT_GFX_VTX_BASE;
                u32 tri_addr = jfgTeleportKseg0Addr(&quad_cmds[band * JFG_TELEPORT_SEG_COUNT]);

                jfgTeleportEmitGfx(&dl_cursor, vtx_cmd_hi, vtx_addr);
                jfgTeleportEmitGfx(&dl_cursor, JFG_TELEPORT_GFX_TRIDRAW, tri_addr);
            }
        }
    }

    camRestoreModelMtx(&dl_cursor);
    obj->pos.y = saved_y;
    viGetCurrentSize(&screen_w, &screen_h);

    if (!(gMod126_teleporteffectdraw_data_13 < state->spin_factor)) {
        JfgTeleportFrontRect flash_rect;
        u32 flash_alpha = (u32)(s32)((state->spin_factor * 255.0f) / 10.0f);

        flash_rect.x0 = 0;
        flash_rect.y0 = 0;
        flash_rect.x1 = (s16)screen_w;
        flash_rect.y1 = (s16)screen_h;
        flash_rect.color = JFG_TELEPORT_PRIM_RGB_WHITE | flash_alpha;
        frontDrawRectangles(&dl_cursor, jfgTeleportCountAsS16Ptr(1), &flash_rect, 1);
    }

    *dl_ptr = dl_cursor;
    *mtx_ptr = mtx_cursor;
    *vtx_ptr = vtx_cursor;
}
