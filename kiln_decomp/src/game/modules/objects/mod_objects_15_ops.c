/* Invincibility shield initialization, animation/light control, rendering, and key pickup initialization. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b09.h"

void invincibilityShieldInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgShieldObj *obj = obj_raw;
    const JfgShieldDef *def = def_raw;
    Wave8ModsObjectsJfgShieldState *state = obj->state;
    const s16 *init_rot_z = jfgShieldOrbInitRotTable();
    s32 i;

    for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
        JfgShieldObjLightDesc light_desc = {0};

        state->ring_phase[i] = def->ring_phase[i];
        state->ring_phase_speed[i] = def->ring_phase_speed[i];
        state->ring_seg_step[i] = def->ring_seg_step[i];
        state->ring_wave_step[i] = def->ring_wave_step[i];
        state->ring_angle[i] = def->ring_angle[i];
        state->ring_angle_speed[i] = def->ring_angle_speed[i];
        state->ring_rad_phase[i] = def->ring_rad_phase[i];
        state->ring_rad_speed[i] = def->ring_rad_speed[i];
        state->ring_rad_amp[i] = def->ring_rad_amp[i];

        initColourCycle(&state->ring_cycles[i], (s32)def->cycle_table_id[i]);
        state->orb_rot_z[i] = init_rot_z[i];

        light_desc.light_type = 1;
        light_desc.flags = 3;
        light_desc.mode = 0x40;
        light_desc.mode_arg = -1;
        light_desc.radius = 0x78;
        light_desc.inner_radius = 0x78;
        light_desc.color_rgba[3] = 0xFFU;
        light_desc.colour_cycle_id = -1;
        state->ring_lights[i] = addObjectLight(0, &light_desc);
    }

    state->height = def->height;
    state->scale_xz = 1.0f;
    state->y_offset = def->y_offset;
    state->scale_y = 1.0f;
    state->target_scale_xz = 1.0f;
    state->target_scale_y = 1.0f;
    state->target_y_offset = state->y_offset;
    state->owner_obj = def->owner_obj;

    if (jfgShieldTablesInitialized() == 0U) {
        JfgShieldQuadCmd *quads = jfgShieldQuadCmdTable();
        JfgShieldSinCos *sincos = jfgShieldSinCosTable();
        s16 u_hi = 0x7E0;
        s32 angle = 0;

        for (i = 0; i < JFG_SHIELD_QUAD_COUNT; i++) {
            s16 u_lo = (s16)(u_hi - 0xFC);
            u8 v_base = (u8)(i * 2);
            u8 v_next = (u8)(v_base + 2U);
            u8 v_odd = (u8)(v_base + 1U);

            quads[i].tri0.cmd = 0x40U;
            quads[i].tri0.v0 = v_base;
            quads[i].tri0.v1 = v_next;
            quads[i].tri0.v2 = v_odd;
            quads[i].tri0.u0 = u_hi;
            quads[i].tri0.t0 = 0;
            quads[i].tri0.u1 = u_lo;
            quads[i].tri0.t1 = 0;
            quads[i].tri0.u2 = u_hi;
            quads[i].tri0.t2 = 0x1E0;

            quads[i].tri1.cmd = 0x40U;
            quads[i].tri1.v0 = v_next;
            quads[i].tri1.v1 = v_odd;
            quads[i].tri1.v2 = (u8)(v_base + 3U);
            quads[i].tri1.u0 = u_lo;
            quads[i].tri1.t0 = 0;
            quads[i].tri1.u1 = u_hi;
            quads[i].tri1.t1 = 0x1E0;
            quads[i].tri1.u2 = u_lo;
            quads[i].tri1.t2 = 0x1E0;

            u_hi = u_lo;
        }

        for (i = 0; i < JFG_SHIELD_SINCOS_COUNT; i++) {
            sincos[i].sin_val = (s16)(Sinf((u32)angle) * 100.0f);
            sincos[i].cos_val = (s16)(Cosf(angle) * 100.0f);
            angle += JFG_SHIELD_ANGLE_STEP;
        }
    }

    amSndPlayXYZ(
        JFG_SHIELD_SFX_LOOP,
        jfgObjFloatToBits(obj->pos.x),
        obj->pos.y,
        jfgObjFloatToBits(obj->pos.z),
        1U,
        &state->sound_handle
    );
}

void invincibilityShieldControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgShieldObj *obj = obj_raw;
    Wave8ModsObjectsJfgShieldState *state = obj->state;
    JfgObject *owner = state->owner_obj;
    JfgShieldSinCos *sincos = jfgShieldSinCosTable();
    s32 i;
    s32 step;
    s32 alpha_scaled;

    if (state->timer <= 0) {
        return;
    }

    state->timer = (s16)(state->timer - delta_frames);
    if (state->timer <= 0) {
        obj->alpha = 0U;
        for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
            if (state->ring_lights[i] != NULL) {
                turnLightOff(state->ring_lights[i]);
            }
        }
        if (state->sound_handle != 0) {
            amSndStopXYZ(state->sound_handle);
        }
        return;
    }

    if (state->sound_handle == 0) {
        amSndPlayXYZ(
            JFG_SHIELD_SFX_LOOP,
            jfgObjFloatToBits(obj->pos.x),
            obj->pos.y,
            jfgObjFloatToBits(obj->pos.z),
            1U,
            &state->sound_handle
        );
    }

    for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
        if (state->ring_lights[i] != NULL) {
            turnLightOn(state->ring_lights[i]);
        }
    }

    for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
        state->ring_angle[i] = (s16)((state->ring_angle[i] + (state->ring_angle_speed[i] * delta_frames)) & 0x1FFF);
        state->ring_phase[i] = (s16)(state->ring_phase[i] + (state->ring_phase_speed[i] * delta_frames));
        state->ring_rad_phase[i] = (s16)(state->ring_rad_phase[i] + (state->ring_rad_speed[i] * delta_frames));
        state->ring_radius[i] = (state->ring_rad_amp[i] * Sinf((u32)(s32)state->ring_rad_phase[i])) + 1.0f;

        updateColourCycle(&state->ring_cycles[i], delta_frames);
        if (state->ring_lights[i] != NULL) {
            changeLightColour(
                state->ring_lights[i],
                (s8)state->ring_cycles[i].rgba[0],
                (s8)state->ring_cycles[i].rgba[1],
                (s8)state->ring_cycles[i].rgba[2]
            );
        }
    }

    objMoveXYZ(
        obj,
        owner->pos.x - obj->pos.x,
        owner->pos.y - obj->pos.y,
        owner->pos.z - obj->pos.z
    );
    amSndSetXYZ(
        jfgObjWordToOpaque(state->sound_handle),
        obj->pos.x,
        obj->pos.y,
        obj->pos.z
    );

    alpha_scaled = ((s32)state->timer * 0xFE) / objTvTimes(0x78);
    if (alpha_scaled >= 0xFF) {
        obj->alpha = 0xFEU;
    } else {
        obj->alpha = (u8)alpha_scaled;
    }

    amSndSetVolXYZ(
        jfgObjWordToOpaque(state->sound_handle),
        ((s32)obj->alpha >> 1) & 0xFF
    );

    for (step = 0; step < delta_frames; step++) {
        state->y_offset = (s16)(state->y_offset + (((s32)state->target_y_offset - (s32)state->y_offset) >> 2));
        state->scale_xz += (state->target_scale_xz - state->scale_xz) * 0.125f;
        state->scale_y += (state->target_scale_y - state->scale_y) * 0.125f;

        for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
            state->orb_rot_z[i] = (s16)(state->orb_rot_z[i] + (delta_frames << 8));
        }
    }

    state->vtx_buf_idx = (s16)(state->vtx_buf_idx ^ 1);
    for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
        JfgShieldVtx *vtx = state->rings_vtx[state->vtx_buf_idx][i];
        f32 rad_scale = state->ring_radius[i] * state->scale_xz;
        f32 height_scale = (f32)state->height * state->scale_y;
        s16 wave_phase = state->ring_phase[i];
        s32 seg_idx = state->ring_angle[i] >> 8;
        JfgShieldSinCos *sc = &sincos[seg_idx];
        s32 seg;

        for (seg = 0; seg < JFG_SHIELD_SEG_COUNT; seg++) {
            s16 vx;
            s16 vz;
            s32 vy_center;

            seg_idx = ((s32)state->ring_seg_step[i] + seg_idx) & 0x1F;
            sc = &sincos[seg_idx];
            wave_phase = (s16)(wave_phase + state->ring_wave_step[i]);

            vx = (s16)((f32)sc->sin_val * rad_scale);
            vz = (s16)((f32)sc->cos_val * rad_scale);
            vy_center = (s32)(Sinf((u32)(s32)wave_phase) * height_scale) + (s32)state->y_offset;

            vtx[0].x = vx;
            vtx[0].y = (s16)(vy_center + 0x28);
            vtx[0].z = vz;
            vtx[0].r = 0xFFU;
            vtx[0].g = 0xFFU;
            vtx[0].b = 0xFFU;
            vtx[0].a = 0x80U;

            vtx[1].x = vx;
            vtx[1].y = (s16)(vy_center - 0x28);
            vtx[1].z = vz;
            vtx[1].r = 0xFFU;
            vtx[1].g = 0xFFU;
            vtx[1].b = 0xFFU;
            vtx[1].a = 0x80U;

            vtx += 2;
        }

        state->orb_x[i] = ((f32)(s16)((f32)sc->sin_val * rad_scale) * obj->scale) + obj->pos.x;
        state->orb_y[i] = ((f32)(s16)((Sinf((u32)(s32)wave_phase) * height_scale) + (f32)state->y_offset) * obj->scale) + obj->pos.y;
        state->orb_z[i] = (f32)(s16)(((f32)sc->cos_val * rad_scale * obj->scale) + obj->pos.z);

        if (state->ring_lights[i] != NULL) {
            JfgShieldLightSlice *light = state->ring_lights[i];

            light->pos.x = state->orb_x[i];
            light->pos.y = state->orb_y[i];
            light->pos.z = state->orb_z[i];
            changeLightIntensity(light, (s32)obj->alpha);
        }
    }
}

void invincibilityShieldTransform(
    OpaquePtr obj_raw,
    f32 target_scale_xz,
    f32 target_scale_y,
    s16 target_y_offset
) {
    JfgShieldObj *obj = obj_raw;
    Wave8ModsObjectsJfgShieldState *state = obj->state;

    state->target_y_offset = target_y_offset;
    state->target_scale_xz = target_scale_xz;
    state->target_scale_y = target_scale_y;
}

void objDrawInvincibilityShield(BytePtr *dl_ptr, s32 *mtx_ptr, s32 *vtx_ptr, OpaquePtr obj_raw) {
    JfgShieldObj *obj = obj_raw;
    Wave8ModsObjectsJfgShieldState *state;
    JfgObject *owner;
    BytePtr dl_cursor;
    s32 mtx_cursor;
    BytePtr vtx_cursor;
    Vec3f saved_pos;
    f32 saved_scale;
    s32 i;

    if (obj->alpha == 0U) {
        return;
    }

    dl_cursor = *dl_ptr;
    mtx_cursor = *mtx_ptr;
    vtx_cursor = jfgShieldWordToBytePtr(*vtx_ptr);
    state = obj->state;
    owner = state->owner_obj;

    obj->pos = owner->pos;

    texDPTextureX(&dl_cursor, obj->model_def->textures[0], 0x207, 0);
    jfgShieldEmitGfx(
        &dl_cursor,
        JFG_SHIELD_GFX_SETPRIMCOLOR,
        (u32)obj->alpha | JFG_SHIELD_PRIM_RGB_WHITE
    );

    for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
        const JfgShieldVtx *ring_vtx = state->rings_vtx[state->vtx_buf_idx][i];
        u32 vtx_seg = jfgObjAddrWordU32(ring_vtx) + JFG_SHIELD_KSEG0_WRAP;
        u32 env_rgba = ((u32)state->ring_cycles[i].rgba[0] << 24) |
                       ((u32)state->ring_cycles[i].rgba[1] << 16) |
                       ((u32)state->ring_cycles[i].rgba[2] << 8) |
                       (u32)obj->alpha;
        u32 vtx_cmd = ((((vtx_seg & 6U) | 0x90U) & 0xFFU) << 16) | JFG_SHIELD_GFX_VTX_BASE;

        camPushModelMtx(&dl_cursor, &mtx_cursor, jfgObjOpaqueToWord(obj), 1.0f, 0.0f);
        jfgShieldEmitGfx(&dl_cursor, JFG_SHIELD_GFX_SETENVCOLOR, env_rgba);
        jfgShieldEmitGfx(&dl_cursor, vtx_cmd, vtx_seg);
        jfgShieldEmitGfx(&dl_cursor, JFG_SHIELD_GFX_TRIDRAW, jfgObjAddrWordU32(&gMod107_objdrawinvincibilityshie_bss_1));
        camPopModelMtx(&dl_cursor);
    }

    saved_pos = obj->pos;
    saved_scale = obj->scale;
    obj->scale = gMod107_objdrawinvincibilityshie_data_4;

    for (i = 0; i < JFG_SHIELD_RING_COUNT; i++) {
        obj->rot_z = state->orb_rot_z[i];
        obj->pos.x = state->orb_x[i];
        obj->pos.y = state->orb_y[i];
        obj->pos.z = state->orb_z[i];

        sprSetIA2ColOverride(
            0xFFU,
            0xFFU,
            0xFFU,
            state->ring_cycles[i].rgba[0],
            state->ring_cycles[i].rgba[1],
            state->ring_cycles[i].rgba[2]
        );
        camDoSprite(
            &dl_cursor,
            &mtx_cursor,
            &vtx_cursor,
            obj,
            jfgObjOpaqueToWord(obj->model_def->textures[1]),
            0x206,
            obj->alpha
        );
    }

    sprClearIA2ColOverride();
    obj->pos = saved_pos;
    obj->rot_z = 0;
    obj->scale = saved_scale;

    *dl_ptr = dl_cursor;
    *mtx_ptr = mtx_cursor;
    *vtx_ptr = jfgShieldBytePtrToWord(vtx_cursor);
}

void keyInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgKeyObj *obj = obj_raw;
    const JfgKeyDef *def = def_raw;
    f32 min_scale = gMod108_keyinit_data_2;
    f32 scale_factor;

    obj->state->key_id = (u8)(obj->model_id - JFG_KEY_MODEL_BASE_ID);
    scale_factor = (f32)def->scale_param * 0.015625f;
    if (scale_factor < min_scale) {
        scale_factor = min_scale;
    }

    obj->scale = obj->model_def->base_scale * scale_factor;
    hitInitObjectHit(
        jfgObjAsF32Ptr(obj),
        -1,
        1,
        1,
        0,
        0,
        0,
        30.0f,
        30.0f,
        -1.0f,
        1.0f,
        0x11U
    );
}
