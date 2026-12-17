/* Mizar boss energy shield geometry and directional eye-flare sprite rendering. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b03.h"

static void mizarDrawShieldSubModel(
    BytePtr *dl_ptr,
    s32 mtx_ptr_raw,
    JfgBossModelInst *mizar_model,
    JfgBossModelInst *sub_model,
    s16 bone_idx
) {
    JfgBossModelDef *sub_def = sub_model->model_def;
    JfgMtx44Cols *bone_matrices = mizar_model->mtx_or_vtx[mizar_model->buf_idx];
    JfgMtx44Cols *mtx = &bone_matrices[bone_idx];
    u32 vtx_seg_cmd;

    mtx->col0.w = 0.0f;
    mtx->col1.w = 0.0f;
    mtx->col2.w = 0.0f;
    mtx->col3.w = 1.0f;

    jfgMizarPushFloatModelMtx(dl_ptr, mtx_ptr_raw, mtx);

    vtx_seg_cmd = jfgMizarPtrToSeg0(sub_model->mtx_or_vtx[sub_model->buf_idx]) & JFG_MIZAR_DL_SEG_MASK;
    jfgMizarEmitGfxCmd(
        dl_ptr,
        JFG_MIZAR_DL_OP_MODELDL | vtx_seg_cmd,
        jfgMizarPtrToSeg0(sub_model->dl_04)
    );
    jfgMizarEmitGfxCmd(
        dl_ptr,
        JFG_MIZAR_DL_OP_DL,
        jfgMizarPtrToSeg0(sub_def->dl_74)
    );
}

void mizarDrawEffects(BytePtr *dl_ptr, s32 mtx_ptr_raw, s32 vtx_ptr_raw, OpaquePtr obj_raw) {
    JfgBossObject *mizar_obj = obj_raw;
    JfgMizarState *state = mizar_obj->state;
    JfgBossModelInst *mizar_model;

    if (state->eye_flare_active != 0) {
        mizarinit_step_2(
            mizar_obj,
            state,
            jfgMizarGetFlarePtr(&gMod068_mizarinit_data_5),
            dl_ptr,
            mtx_ptr_raw,
            vtx_ptr_raw
        );
        mizarinit_step_2(
            mizar_obj,
            state,
            jfgMizarGetFlarePtr(&gMod068_mizarinit_data_6),
            dl_ptr,
            mtx_ptr_raw,
            vtx_ptr_raw
        );
    }

    mizar_model = mizar_obj->models[mizar_obj->active_model_idx];
    if ((mizar_model->hidden_0A == 0) && (state->shield_active != 0)) {
        OpaquePtr *extra_assets = mizar_obj->obj_def->extra_asset_ptrs;
        JfgBossModelInst *sub_model_a;
        JfgBossModelInst *sub_model_b;

        if (state->shield_alt != 0) {
            sub_model_a = extra_assets[1];
            sub_model_b = extra_assets[3];
        } else {
            sub_model_a = extra_assets[2];
            sub_model_b = extra_assets[4];
        }

        jfgMizarEmitGfxCmd(
            dl_ptr,
            JFG_MIZAR_DL_OP_SETPRIMCOLOR,
            JFG_MIZAR_PRIM_RGB_MASK | ((u32)state->shield_alpha & 0xFFU)
        );
        mizarDrawShieldSubModel(dl_ptr, mtx_ptr_raw, mizar_model, sub_model_a, gMod068_mizarinit_data_19);
        mizarDrawShieldSubModel(
            dl_ptr,
            mtx_ptr_raw,
            mizar_model,
            sub_model_b,
            jfgMizarReadS16Slot(&gMod068_mizarinit_data_21)
        );
        jfgMizarEmitGfxCmd(dl_ptr, JFG_MIZAR_DL_OP_SETPRIMCOLOR, JFG_MIZAR_PRIM_WHITE);
        jfgMizarEmitGfxCmd(dl_ptr, JFG_MIZAR_DL_OP_MODELDL, 0U);
        camRestoreModelMtx(dl_ptr);
        texDPInit(dl_ptr);
    }
}

void mizarinit_step_2(
    OpaquePtr obj_raw,
    OpaquePtr state_raw,
    OpaquePtr flare_raw,
    BytePtr *dl_ptr,
    s32 mtx_ptr_raw,
    s32 vtx_ptr_raw
) {
    JfgBossObject *mizar_obj = obj_raw;
    JfgMizarState *state = state_raw;
    JfgMizarFlare *flare = flare_raw;
    JfgMizarCamera *cam = jfgMizarGetCam();
    JfgMizarInvProjMtx *inv_proj = jfgMizarGetInvProjMtx();
    const Vec3f *origin = flare->origin;
    const Vec3f *target = flare->target;
    Vec3f to_cam;
    Vec3f beam_dir;
    f32 to_cam_len;
    f32 beam_len;
    f32 dot_beam;
    f32 dot_cam_z;
    f32 visibility;
    f32 thresh;

    to_cam.x = cam->pos.x - origin->x;
    to_cam.y = cam->pos.y - origin->y;
    to_cam.z = cam->pos.z - origin->z;
    to_cam_len = sqrtf((to_cam.x * to_cam.x) + (to_cam.y * to_cam.y) + (to_cam.z * to_cam.z));
    to_cam.x /= to_cam_len;
    to_cam.y /= to_cam_len;
    to_cam.z /= to_cam_len;

    beam_dir.x = target->x - origin->x;
    beam_dir.y = target->y - origin->y;
    beam_dir.z = target->z - origin->z;
    beam_len = sqrtf((beam_dir.x * beam_dir.x) + (beam_dir.y * beam_dir.y) + (beam_dir.z * beam_dir.z));
    beam_dir.x /= beam_len;
    beam_dir.y /= beam_len;
    beam_dir.z /= beam_len;

    dot_beam = (beam_dir.x * to_cam.x) + (beam_dir.y * to_cam.y) + (beam_dir.z * to_cam.z);
    dot_cam_z = (inv_proj->row2.x * to_cam.x) + (inv_proj->row2.y * to_cam.y) + (inv_proj->row2.z * to_cam.z);
    visibility = dot_beam * dot_cam_z;
    thresh = gMod068_mizarinit_data_60;

    if (visibility > thresh) {
        f32 flare_intensity = visibility * ((visibility - thresh) * gMod068_mizarinit_data_61);
        u8 flare_alpha = state->flare_props->alpha;
        f32 alpha_f = (f32)flare_alpha;
        f32 sprite_scale = (alpha_f * gMod068_mizarinit_data_62) *
                           ((flare_intensity * visibility) * ((f32)flare->size_q4 * JFG_MIZAR_FLARE_SIZE_SCALE));

        flare->rot_z = (s16)(flare->rot_z + (s32)((f32)state->flare_rot_speed * (alpha_f * gMod068_mizarinit_data_63)));

        jfgMizarEmitGfxCmd(
            dl_ptr,
            JFG_MIZAR_DL_OP_SETPRIMCOLOR,
            JFG_MIZAR_PRIM_RGB_MASK | (u32)flare_alpha
        );
        jfgMizarDrawFlareSprite(
            dl_ptr,
            mtx_ptr_raw,
            vtx_ptr_raw,
            mizar_obj->obj_def->extra_asset_ptrs[0],
            origin,
            flare->rot_z,
            sprite_scale,
            flare_alpha
        );
        jfgMizarEmitGfxCmd(dl_ptr, JFG_MIZAR_DL_OP_SETPRIMCOLOR, JFG_MIZAR_PRIM_WHITE);
    }
}
