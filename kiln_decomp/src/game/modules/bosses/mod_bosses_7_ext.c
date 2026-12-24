/* Mizar impact shockwave control/rendering and rockstorm projectile initialization. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b12.h"

void mizarImpactControl(OpaquePtr obj_raw, s32 dt) {
    Wave6aModsBossesJfgMizarObjV6 *impact_obj = obj_raw;
    JfgMizarImpactState *state = impact_obj->state_68;
    Wave6aModsBossesJfgMizarModelInstV3 *model_inst = impact_obj->def_40->assets_AC[0];
    f32 dt_f = (f32)dt;
    f32 fade_delay = state->fade_delay_08;
    f32 elapsed;
    f32 alpha_norm;

    state->elapsed_04 += dt_f / JFG_MIZAR_IMPACT_FRAME_HZ;
    elapsed = state->elapsed_04;
    if (fade_delay < elapsed) {
        alpha_norm = 1.0f - ((elapsed - fade_delay) / (state->duration_0C - fade_delay));
    } else {
        alpha_norm = 1.0f;
    }

    impact_obj->alpha_39 = (u8)(s32)(255.0f * alpha_norm);
    state->ring_scale_14 += state->expand_rate_10 * alpha_norm * dt_f;
    impact_obj->rot_x = (s16)(impact_obj->rot_x + (s32)(JFG_MIZAR_IMPACT_SPIN_RATE * dt_f * alpha_norm));

    if (alpha_norm == 1.0f) {
        impact_obj->runtime_flags_84 = 1;
        partUpdateTriggers(impact_obj, dt);
    }

    if (state->duration_0C <= state->elapsed_04) {
        objFreeObject(impact_obj);
    }

    if (state->damage_18 != 0) {
        s32 scaled_damage = (s32)((f32)state->damage_18 * alpha_norm);
        Wave6aModsBossesJfgMizarObjV6 *player_obj = jfgMizarObjFromWord(objGetPlayerNo(0));
        Wave6aModsBossesJfgMizarPlayerStateV3 *player_state = player_obj->state_68;

        if (player_state->timer_5C8 == 0) {
            f32 dx = player_obj->pos.x - impact_obj->pos.x;
            f32 dy = player_obj->pos.y - impact_obj->pos.y;
            f32 dz = player_obj->pos.z - impact_obj->pos.z;
            f32 horiz_dist = sqrtf((dx * dx) + (dz * dz));
            f32 ring_delta = horiz_dist - ((f32)model_inst->radius_92 * state->ring_scale_14);

            if ((ring_delta > -JFG_MIZAR_IMPACT_RING_HALF_WIDTH) &&
                (ring_delta < JFG_MIZAR_IMPACT_RING_HALF_WIDTH) &&
                (dy < (f32)model_inst->height_94)) {
                player_obj->hitbox_4C->health_06 = (s16)(player_obj->hitbox_4C->health_06 - scaled_damage);
                state->damage_18 = 0;
            }
        }
    }

    impact_obj->radius_34 = (f32)model_inst->radius_92 * state->ring_scale_14;

    if (state->snd_handle_00 == 0) {
        jfgMizarPlaySfxXYZ(
            JFG_MIZAR_IMPACT_SFX_LOOP,
            &impact_obj->pos,
            1U,
            &state->snd_handle_00
        );
        return;
    }

    amSndSetXYZ(
        jfgMizarOpaqueFromS32(state->snd_handle_00),
        impact_obj->pos.x,
        impact_obj->pos.y,
        impact_obj->pos.z
    );
    amSndSetVolXYZ(
        jfgMizarOpaqueFromS32(state->snd_handle_00),
        (s32)(127.0f * alpha_norm) & 0xFF
    );
}

void mizarImpactDraw(BytePtr *dl_ptr, s32 mtx_ptr_raw, s32 unused_vtx_ptr, OpaquePtr obj_raw) {
    Wave6aModsBossesJfgMizarObjV6 *impact_obj = obj_raw;
    Wave6aModsBossesJfgMizarModelInstV3 *model_inst = impact_obj->def_40->assets_AC[0];
    JfgMizarImpactState *state = impact_obj->state_68;
    Wave6aModsBossesJfgMizarModelDef *model_def = model_inst->model_def;
    Mtx44 scale_mtx;
    Mtx44 rot_mtx;
    u32 vtx_seg_cmd;

    (void)unused_vtx_ptr;

    matrixID(&scale_mtx);
    scale_mtx.m[0][0] = state->ring_scale_14;
    scale_mtx.m[2][2] = state->ring_scale_14;
    matrixRpyXyzBuild(jfgMizarObjAsTransform(impact_obj), &rot_mtx);
    mathMtxCatF(&scale_mtx, &rot_mtx, &scale_mtx);

    jfgMizarEmitGfxCmd(
        dl_ptr,
        JFG_MIZAR_DL_OP_SETPRIMCOLOR,
        JFG_MIZAR_IMPACT_PRIM_COLOR_BASE | (u32)impact_obj->alpha_39
    );
    jfgMizarPushFloatModelMtx(dl_ptr, mtx_ptr_raw, &scale_mtx);

    vtx_seg_cmd = jfgMizarPtrToSeg0(model_inst->vtx_arrays_10[model_inst->buf_idx_0B]) & JFG_MIZAR_DL_SEG_MASK;
    jfgMizarEmitGfxCmd(
        dl_ptr,
        JFG_MIZAR_DL_OP_MODELDL | vtx_seg_cmd,
        jfgMizarPtrToSeg0(model_inst->dl_04)
    );
    jfgMizarEmitGfxCmd(
        dl_ptr,
        JFG_MIZAR_DL_OP_DL,
        jfgMizarPtrToSeg0(model_def->dl_78)
    );
    jfgMizarEmitGfxCmd(dl_ptr, JFG_MIZAR_DL_OP_SETPRIMCOLOR, JFG_MIZAR_PRIM_WHITE);
    jfgMizarEmitGfxCmd(dl_ptr, JFG_MIZAR_DL_OP_MODELDL, 0U);
    camRestoreModelMtx(dl_ptr);
    texDPInit(dl_ptr);
    model_inst->tex_anim_flag_0A = 0;
}

void rockstormInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    Wave6aModsBossesJfgMizarObjV6 *rock_obj = obj_raw;
    const JfgMizarRockstormSetup *setup = setup_raw;
    JfgMizarRockstormState *state = rock_obj->state_68;
    const Vec3f *src_points = jfgMizarRockstormSpawnPoints();
    s32 point_count = gMod068_mizarinit_data_33;
    s16 angles[3];
    Vec3f offset;
    f32 speed;
    f32 scale;
    f32 radius;
    JfgMizarRockLight **light_slot;
    s32 i;

    state->rockstorm_timer_70 = 0;
    state->variant_74 = (s16)setup->variant_03;

    angles[0] = 0;
    angles[1] = 0x3000;
    angles[2] = (s16)mathRnd(-0x7FBC, 0x7FBC);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -1000.0f;
    mathOneFloatYPR(angles, &offset);

    rock_obj->pos.x += offset.x;
    rock_obj->pos.y += offset.y;
    rock_obj->pos.z += offset.z;

    for (i = 0; i < point_count; i++) {
        state->points_04[i] = src_points[i];
    }

    if (point_count > 0) {
        angles[0] = 0;
        angles[1] = 0x4000;
        angles[2] = (s16)mathRnd(-0x3000, 0x3000);
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = (f32)mathRnd(-0x190, -0xC8);
        mathOneFloatYPR(angles, &offset);

        state->points_04[point_count - 1].x += offset.x;
        state->points_04[point_count - 1].y += offset.y;
        state->points_04[point_count - 1].z += offset.z;
    }

    speed = (f32)mathRnd(0x64, 0xC8) / 10.0f;
    state->speed_4C = speed;
    state->dir_40.x = -offset.x;
    state->dir_40.y = -offset.y;
    state->dir_40.z = -offset.z;
    state->timer_72 = (s16)(s32)(speed * 100.0f);

    light_slot = rock_obj->light_ptr_74;
    if ((light_slot != NULL) && (*light_slot != NULL)) {
        JfgMizarRockLightColor *color_src = &((*light_slot)->color_48);

        state->light_color_00 = color_src;
        state->color_r_6C = color_src->r_08;
        state->color_g_6D = color_src->g_09;
        state->color_b_6E = color_src->b_0A;
    } else {
        state->light_color_00 = NULL;
        state->color_r_6C = JFG_MIZAR_ROCKSTORM_DEFAULT_RGB;
        state->color_g_6D = JFG_MIZAR_ROCKSTORM_DEFAULT_RGB;
        state->color_b_6E = JFG_MIZAR_ROCKSTORM_DEFAULT_RGB;
    }

    scale = (f32)mathRnd(0x1E, 0x64) / 100.0f;
    rock_obj->scale = scale;
    radius = rock_obj->def_40->model_info_50->radius_0C;
    state->radius_5C = radius * scale;

    jfgMizarInitObjectHit(
        rock_obj,
        JFG_MIZAR_ROCKSTORM_HIT_HEALTH,
        1,
        JFG_MIZAR_ROCKSTORM_HIT_GROUP,
        0,
        0,
        0,
        radius,
        radius,
        -1.0f,
        1.0f,
        JFG_MIZAR_ROCKSTORM_HIT_FLAGS
    );

    if ((state->variant_74 == 2) || (state->variant_74 == 1)) {
        rock_obj->hitbox_4C->hit_alpha_2F = 0;
    } else {
        rock_obj->hitbox_4C->hit_alpha_2F = JFG_MIZAR_ROCKSTORM_HIT_ALPHA;
    }

    gMod068_mizarinit_data_39 += 1;
}
