/* Charge particle effect creation, destruction, power scaling, simulation, and rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b00.h"

OpaquePtr chargeEffectCreate(s32 max_particles, s32 min_size, s32 max_size, f32 spread, f32 radius) {
    JfgChargeEffect *pool = jfgChargeEffectPool(&gMod081_chargeeffectfree_bss_1);
    JfgChargeEffect *effect = NULL;
    JfgChargeParticle *particles;
    s32 slot_idx;
    s32 buf_idx;
    s32 i;

    if (gMod081_chargeeffectfree_data_1 >= JFG_CHARGE_POOL_COUNT) {
        return NULL;
    }

    if (gMod081_chargeeffectfree_data_1 == 0) {
        chargeeffectfree_step_1();
    }

    slot_idx = 0;
    while ((slot_idx < JFG_CHARGE_POOL_COUNT) && (pool[slot_idx].particles != NULL)) {
        slot_idx += 1;
    }
    effect = &pool[slot_idx];

    effect->active_count = 0;
    effect->unused_01 = 0;
    effect->target_count = 0;
    effect->max_particles = (u8)max_particles;
    effect->vtx_buf_idx = 0;
    effect->min_size = (u8)min_size;
    effect->max_size = (u8)max_size;
    effect->spread_angle = (u8)(s32)(spread * gMod081_chargeeffectfree_data_4);
    effect->radius_scale = radius * gMod081_chargeeffectfree_data_5;

    particles = mmAlloc(max_particles * JFG_CHARGE_ALLOC_STRIDE, JFG_CHARGE_ALLOC_TAG);
    effect->particles = particles;
    if (particles == NULL) {
        return NULL;
    }

    for (i = 0; i < max_particles; i += 1) {
        particles[i].active = 0;
    }

    effect->vtx_bufs[0] = jfgChargeVtxBufAfterParticles(particles, max_particles);
    effect->vtx_bufs[1] = jfgChargeVtxBufSecond(effect->vtx_bufs[0], max_particles);

    for (buf_idx = 0; buf_idx < 2; buf_idx += 1) {
        JfgChargeVertex *vtx = effect->vtx_bufs[buf_idx];
        s32 vtx_count = max_particles * 4;

        for (i = 0; i < vtx_count; i += 1) {
            vtx[i].r = JFG_CHARGE_ALPHA_MAX;
            vtx[i].g = JFG_CHARGE_ALPHA_MAX;
            vtx[i].b = JFG_CHARGE_ALPHA_MAX;
            vtx[i].a = JFG_CHARGE_ALPHA_MAX;
        }
    }

    gMod081_chargeeffectfree_data_1 += 1;
    return effect;
}

void chargeEffectFree(OpaquePtr effect_raw) {
    JfgChargeEffect *effect = effect_raw;

    if (effect->particles != NULL) {
        /* TODO: binary passes effect->particles in $a0; game_api.h types mmFree(void). */
        mmFree();
        effect->particles -= 1;
        if (gMod081_chargeeffectfree_data_1 == 1) {
            if (gMod081_chargeeffectfree_data_3 != 0) {
                texFreeTexture(jfgChargeOpaqueFromWord(gMod081_chargeeffectfree_data_3));
                gMod081_chargeeffectfree_data_3 = 0;
            }
        }
        gMod081_chargeeffectfree_data_1 -= 1;
    }
}

void chargeEffectSetPower(OpaquePtr effect_raw, f32 power) {
    JfgChargeEffect *effect = effect_raw;

    if (power < 0.0f) {
        power = 0.0f;
    }
    if (power > 1.0f) {
        power = 1.0f;
    }
    effect->target_count = (u8)(s32)((f32)effect->max_particles * power);
}

s32 chargeEffectUpdate(OpaquePtr effect_raw, s32 delta_ticks) {
    JfgChargeEffect *effect = effect_raw;
    s32 spawn_count = 0;
    s32 i;

    if (effect->active_count != 0U) {
        JfgChargeParticle *particles = effect->particles;
        s32 max_particles = (s32)effect->max_particles;
        f32 dt = (f32)delta_ticks;

        for (i = 0; i < max_particles; i += 1) {
            JfgChargeParticle *particle = &particles[i];

            if (particle->active != 0U) {
                particle->alpha = (s16)(particle->alpha + (delta_ticks * JFG_CHARGE_ALPHA_STEP));
                if (particle->alpha >= 0x100) {
                    particle->alpha = JFG_CHARGE_ALPHA_MAX;
                }
                particle->speed += gMod081_chargeeffectfree_data_6 * dt;
                particle->life -= particle->speed * dt;
                if (particle->life <= 0.0f) {
                    particle->active = 0;
                    effect->active_count -= 1;
                }
            }
        }
    }

    if ((s32)effect->active_count < (s32)effect->target_count) {
        spawn_count = (s32)effect->target_count - (s32)effect->active_count;
        if (spawn_count > JFG_CHARGE_MAX_SPAWN_PER_TICK) {
            spawn_count = JFG_CHARGE_MAX_SPAWN_PER_TICK;
        }
    }

    for (i = 0; i < spawn_count; i += 1) {
        JfgChargeParticle *particle = effect->particles;
        s32 yaw_angle;
        s32 pitch_angle;
        f32 dist;
        f32 sin_pitch;

        while (particle->active != 0U) {
            particle += 1;
        }

        yaw_angle = mathRnd(JFG_CHARGE_YAW_MIN, JFG_CHARGE_YAW_MAX);
        pitch_angle = mathRnd(0, (s32)effect->spread_angle << 7);
        dist = (f32)mathRnd(JFG_CHARGE_SPEED_RND_MIN, JFG_CHARGE_SPEED_RND_MAX) * effect->radius_scale;

        particle->active = 1;
        particle->alpha = 0;
        particle->size = (u8)mathRnd((s32)effect->min_size, (s32)effect->max_size);

        sin_pitch = Sinf((u32)pitch_angle);
        particle->dir.x = Sinf((u32)yaw_angle) * (dist * sin_pitch);
        particle->dir.y = Cosf(pitch_angle) * dist;
        sin_pitch = Sinf((u32)pitch_angle);
        particle->dir.z = Cosf(yaw_angle) * (dist * sin_pitch);
        particle->life = 1.0f;
        particle->speed = 0.0f;
        effect->active_count += 1;
    }

    return 0;
}

void chargeEffectDraw(
    BytePtr *dl_cursor,
    s32 unused_arg1,
    OpaquePtr effect_raw,
    OpaquePtr rot_raw,
    OpaquePtr pos_raw,
    f32 *mtx_src
) {
    JfgChargeEffect *effect = effect_raw;
    Vec3s *rot = rot_raw;
    Vec3f *pos = pos_raw;
    JfgChargeTransformInput xform_in;
    Mtx44 src_mtx;
    Mtx44 cat_mtx;
    Mtx44 final_mtx;
    s32 *cam_rot_mtx;
    s32 color_ratio;
    u32 env_r;
    u32 env_b;
    u32 env_rgba;
    u8 buf_idx;
    JfgChargeVertex *vtx;
    JfgChargeParticle *particles;
    s32 max_particles;
    s32 i;

    (void)unused_arg1;

    if (effect->active_count == 0U) {
        return;
    }

    cam_rot_mtx = camGetRotationMtx();
    xform_in.rot_x = rot->x;
    xform_in.rot_y = rot->y;
    xform_in.rot_z = rot->z;
    xform_in.reserved_06 = 0;
    xform_in.scale = 1.0f;
    xform_in.pos.x = 0.0f;
    xform_in.pos.y = 0.0f;
    xform_in.pos.z = 0.0f;

    memcpy(&src_mtx, mtx_src, sizeof(src_mtx));
    src_mtx.m[3][0] = 0.0f;
    src_mtx.m[3][1] = 0.0f;
    src_mtx.m[3][2] = 0.0f;

    mathRpyXyzMtx(jfgChargeMtxAddrWord(&final_mtx), &xform_in.rot_x);
    mathMtxCatF(&final_mtx, &src_mtx, &cat_mtx);
    cat_mtx.m[3][0] = pos->x;
    cat_mtx.m[3][1] = pos->y;
    cat_mtx.m[3][2] = pos->z;
    mathMtxCatF(&cat_mtx, cam_rot_mtx, &final_mtx);

    jfgChargeEmitGfxCmd(dl_cursor, JFG_CHARGE_DL_MTX, jfgChargeSeg0Addr(camGetProjOrgMtx()));
    texDPTextureX(
        dl_cursor,
        jfgChargeOpaqueFromWord(gMod081_chargeeffectfree_data_3),
        JFG_CHARGE_TEX_FMT_FLAGS,
        0
    );

    color_ratio = ((s32)effect->active_count << 16) / (s32)effect->max_particles;
    env_r = (u32)((((color_ratio * -JFG_CHARGE_ALPHA_MAX) >> 16) + JFG_CHARGE_ALPHA_MAX) & JFG_CHARGE_ALPHA_MAX);
    env_b = (u32)(((color_ratio * JFG_CHARGE_ALPHA_MAX) >> 16) & JFG_CHARGE_ALPHA_MAX);
    env_rgba = (env_r << 24) | (env_b << 8) | JFG_CHARGE_ALPHA_MAX;
    jfgChargeEmitGfxCmd(dl_cursor, JFG_CHARGE_DL_SETENVCOLOR, env_rgba);

    buf_idx = (u8)(1U - effect->vtx_buf_idx);
    effect->vtx_buf_idx = buf_idx;
    vtx = effect->vtx_bufs[buf_idx];
    particles = effect->particles;
    max_particles = (s32)effect->max_particles;

    for (i = 0; i < max_particles; i += 1) {
        JfgChargeParticle *particle = &particles[i];

        if (particle->active != 0U) {
            f32 life = particle->life;
            f32 xfm_x = 0.0f;
            f32 xfm_y = 0.0f;
            f32 xfm_z = 0.0f;
            s32 px;
            s32 py;
            s32 pz;
            u32 prim_rg;
            u32 prim_b;
            u32 prim_rgba;
            u32 vtx_seg_addr;
            u32 vtx_cmd_w0;
            s32 half_size;
            u8 alpha_byte;

            mathMtxXFMF(
                &final_mtx,
                particle->dir.x * life,
                particle->dir.y * life,
                particle->dir.z * life,
                &xfm_x,
                &xfm_y,
                &xfm_z
            );
            px = (s32)xfm_x;
            py = (s32)xfm_y;
            pz = (s32)xfm_z;

            life = particle->life;
            prim_rg = (u32)(((s32)(life * 0.0f) + JFG_CHARGE_ALPHA_MAX) & JFG_CHARGE_ALPHA_MAX);
            prim_b = (u32)(((s32)(life * JFG_CHARGE_BLUE_FADE) + JFG_CHARGE_ALPHA_MAX) & JFG_CHARGE_ALPHA_MAX);
            prim_rgba = (prim_rg << 24) | (prim_rg << 16) | (prim_b << 8) | JFG_CHARGE_ALPHA_MAX;
            jfgChargeEmitGfxCmd(dl_cursor, JFG_CHARGE_DL_SETPRIMCOLOR, prim_rgba);

            vtx_seg_addr = jfgChargeSeg0Addr(vtx);
            vtx_cmd_w0 = (((vtx_seg_addr & 6U) | 0x20U) << 16) | JFG_CHARGE_DL_VTX_BASE;
            jfgChargeEmitGfxCmd(dl_cursor, vtx_cmd_w0, vtx_seg_addr);
            jfgChargeEmitGfxCmd(
                dl_cursor,
                JFG_CHARGE_DL_TRI,
                jfgChargeAddrWord(&gMod081_chargeeffectfree_data_2)
            );

            half_size = (s32)particle->size;
            alpha_byte = (u8)particle->alpha;

            vtx[0].x = (s16)(px - half_size);
            vtx[0].y = (s16)(py + half_size);
            vtx[0].z = (s16)pz;
            vtx[0].a = alpha_byte;

            vtx[1].x = (s16)(px + half_size);
            vtx[1].y = (s16)(py + half_size);
            vtx[1].z = (s16)pz;
            vtx[1].a = alpha_byte;

            vtx[2].x = (s16)(px - half_size);
            vtx[2].y = (s16)(py - half_size);
            vtx[2].z = (s16)pz;
            vtx[2].a = alpha_byte;

            vtx[3].x = (s16)(px + half_size);
            vtx[3].y = (s16)(py - half_size);
            vtx[3].z = (s16)pz;
            vtx[3].a = alpha_byte;

            vtx += 4;
        }
    }

    camRestoreModelMtx(dl_cursor);
}
