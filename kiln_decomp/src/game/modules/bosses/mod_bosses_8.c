/* Jet Force Gemini modules/bosses module (mod_bosses_8): implements Mizar rockstorm, wing/hand bits, and monolith attacks. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b14.h"

void rockstormHitCallBack(OpaquePtr hit_obj_raw, OpaquePtr boss_obj_raw, s32 unused_param) {
    Wave6aModsBossesJfgBossActorObj *hit_obj = hit_obj_raw;
    Wave6aModsBossesJfgBossActorObj *boss_obj = boss_obj_raw;
    JfgRockStormState *rock_state = boss_obj->state;

    (void)unused_param;
    if (hit_obj->obj_type == 1) {
        rock_state->hit_flag_76 = 1;
    }
}

f32 mizarinit_step_59(OpaquePtr obj_raw, OpaquePtr doppler_raw, f32 dt) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgBossDopplerState *doppler = doppler_raw;
    JfgBossPosObj *cam = camGetPtr();
    const f32 *doppler_params = &gMod068_mizarinit_data_143;
    f32 dx = obj->pos.x - cam->pos.x;
    f32 dy = obj->pos.y - cam->pos.y;
    f32 dz = obj->pos.z - cam->pos.z;
    f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    f32 rel_vel = (doppler->prev_dist - dist) / dt;
    s32 cents = (s32)(((40.0f + rel_vel) / (40.0f - rel_vel)) * gMod068_mizarinit_data_143);
    f32 target_pitch = jfgBossAlCents2Ratio(cents) - gMod068_mizarinit_data_145;
    f32 max_pitch = gMod068_mizarinit_data_144;
    f32 min_pitch = doppler_params[3];

    doppler->pitch_offset += (target_pitch - doppler->pitch_offset) * 0.5f;
    if (max_pitch < doppler->pitch_offset) {
        doppler->pitch_offset = max_pitch;
    } else if (doppler->pitch_offset < min_pitch) {
        doppler->pitch_offset = min_pitch;
    }

    doppler->prev_dist = dist;
    return (doppler->pitch_offset + 1.0f) * 100.0f;
}

void mizarRockStormDraw(BytePtr *dl_cursor, s32 mtx_cursor_raw, s32 unused_param, OpaquePtr obj_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgRockStormObjDef *def = obj->def_40;
    JfgBossRockMeshSlot *mesh_slot = def->slots_AC[0];
    JfgBossRockModel *rock_model = mesh_slot->model_00;
    JfgRockStormState *rock_state = obj->state;
    s32 *mtx_cursor = jfgBossWordToS32Ptr(mtx_cursor_raw);
    Mtx44 model_mtx;
    u32 prim_rgba;
    u32 vtx_cmd0;

    (void)unused_param;
    jfgBossBuildScaleRpyXyzMtx(obj, &model_mtx);
    matrix_SCL_RPY_XYZ(jfgBossObjAngles(obj));

    prim_rgba = ((u32)rock_state->r << 24)
        | ((u32)rock_state->g << 16)
        | ((u32)rock_state->b << 8)
        | 0xFFU;
    jfgBossEmitGfx(dl_cursor, JFG_BOSS_DL_OP_SETPRIMCOLOR, prim_rgba);

    camPushFloatModelMtx(dl_cursor, mtx_cursor, jfgBossMtxWords(&model_mtx));

    vtx_cmd0 = ((mesh_slot->vtx_cmds_10[mesh_slot->vtx_cmd_idx_0B] + gN64BootMagic) & JFG_BOSS_DL_SEG_MASK)
        | JFG_BOSS_DL_OP_MODELDL;
    jfgBossEmitGfx(dl_cursor, vtx_cmd0, mesh_slot->vtx_addr_04 + gN64BootMagic);
    jfgBossEmitGfx(dl_cursor, JFG_BOSS_DL_OP_DL, rock_model->dl_addr_74 + gN64BootMagic);
    jfgBossEmitGfx(dl_cursor, JFG_BOSS_DL_OP_SETPRIMCOLOR, JFG_BOSS_DL_PRIM_WHITE);
    jfgBossEmitGfx(dl_cursor, JFG_BOSS_DL_OP_MODELDL, 0U);

    camRestoreModelMtx(dl_cursor);
    texDPInit(dl_cursor);
    mesh_slot->slot_dirty_0A = 0;
}

void mizarWingBitInit(OpaquePtr obj_raw, s16 *params_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    OpaquePtr params_opaque = params_raw;
    const JfgMizarBitInitParams *params = params_opaque;
    JfgMizarBitState *bit_state = obj->state;

    if (params->active_flag == 0U) {
        obj->flags_06 = (s16)(obj->flags_06 | JFG_MIZAR_OBJ_FLAG_HIDDEN);
        return;
    }

    obj->vel_x = params->dir_x * params->speed;
    obj->vel_y = params->dir_y * params->speed;
    obj->vel_z = params->dir_z * params->speed;

    bit_state->gravity = params->gravity;
    bit_state->life_time = params->life_time;
    bit_state->fade_time = params->fade_time;
    bit_state->spin_speed = (s16)mathRnd(8, 0x10);
    bit_state->active = 1;

    obj->pos.x = (f32)params->pos_x;
    obj->pos.y = (f32)params->pos_y;
    obj->pos.z = (f32)params->pos_z;
    obj->rot_x = params->rot_x;
    obj->rot_y = params->rot_y;
    obj->rot_z = params->rot_z;
    obj->flags_06 = (s16)(obj->flags_06 & ~JFG_MIZAR_OBJ_FLAG_HIDDEN);
}

void mizarWingBitControl(OpaquePtr obj_raw, s32 dt) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgMizarBitState *bit_state = obj->state;
    f32 dt_f;
    s32 mode;

    if (bit_state->active == 0) {
        return;
    }

    dt_f = (f32)dt;
    mode = 0;
    bit_state->life_time -= dt_f / 60.0f;

    if (bit_state->life_time <= 0.0f) {
        mode = 1;
    } else {
        if (bit_state->life_time <= bit_state->fade_time) {
            obj->runtime_flags = 1;
            obj->rot_y = (s16)(obj->rot_y + ((bit_state->spin_speed * dt) << 7));
            partUpdateTriggers(obj, dt);
        }

        if (obj->flag_ptr_7C == NULL) {
            Vec3f prev_pos = obj->pos;
            Wave6aModsBossesJfgTrackHitResult hit;

            objMoveXYZ(obj, obj->vel_x * dt_f, obj->vel_y * dt_f, obj->vel_z * dt_f);
            obj->vel_y -= dt_f * bit_state->gravity;

            if (trackNearestIntersection(jfgBossObjWord(obj), &prev_pos, &obj->pos, &hit, 0, 0) != 0) {
                objMoveXYZ(obj, hit.pos.x - obj->pos.x, hit.pos.y - obj->pos.y, hit.pos.z - obj->pos.z);
                obj->rot_x = 0;
                obj->rot_y = 0;
                obj->rot_z = 0;
                mode = 2;
                bit_state->life_time = 0.0f;
            }
        }
    }

    switch (mode) {
        case 0:
            return;
        case 1:
            obj->runtime_flags = 2;
            break;
        case 2:
            obj->runtime_flags = 2;
            if (gMod068_mizarinit_data_7 == 0) {
                amSndPlayXYZ(
                    JFG_MIZAR_SND_ROCK_IMPACT,
                    jfgBossFloatBits(obj->pos.x),
                    obj->pos.y,
                    jfgBossFloatBits(obj->pos.z),
                    4,
                    &gMod068_mizarinit_data_7
                );
            }
            break;
        default:
            obj->runtime_flags = 1;
            break;
    }

    partAdjustScaling(2.0f);
    partUpdateTriggers(obj, dt);
    objFreeObject(obj);
}

void mizarHandBitInit(OpaquePtr obj_raw, s16 *params_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    OpaquePtr params_opaque = params_raw;
    const JfgMizarBitInitParams *params = params_opaque;
    JfgMizarBitState *bit_state = obj->state;
    Mtx44 *mtx;

    if (params->active_flag == 0U) {
        obj->flags_06 = (s16)(obj->flags_06 | JFG_MIZAR_OBJ_FLAG_HIDDEN);
        return;
    }

    obj->vel_x = params->dir_x * params->speed;
    obj->vel_y = params->dir_y * params->speed;
    obj->vel_z = params->dir_z * params->speed;

    bit_state->gravity = params->gravity;
    bit_state->life_time = params->life_time;
    bit_state->fade_time = params->fade_time;
    bit_state->spin_speed = (s16)mathRnd(8, 0x10);
    bit_state->active = 1;

    obj->pos.x = (f32)params->pos_x;
    obj->pos.y = (f32)params->pos_y;
    obj->pos.z = (f32)params->pos_z;
    obj->rot_x = params->rot_x;
    obj->rot_y = params->rot_y;
    obj->rot_z = params->rot_z;

    mtx = params->mtx_2C;
    bit_state->mtx_10 = mtx;
    mtx->m[0][3] = 0.0f;
    mtx->m[1][3] = 0.0f;
    mtx->m[2][3] = 0.0f;
    mtx->m[3][0] = 0.0f;
    mtx->m[3][1] = 0.0f;
    mtx->m[3][2] = 0.0f;
    mtx->m[3][3] = 1.0f;

    if (obj->flag_ptr_7C != NULL) {
        *obj->flag_ptr_7C = (u8)(*obj->flag_ptr_7C & 0xFDU);
    }

    obj->flags_06 = (s16)(obj->flags_06 & ~JFG_MIZAR_OBJ_FLAG_HIDDEN);
}

void mizarHandBitPushMtx(BytePtr *dl_cursor, s32 mtx_cursor_raw, OpaquePtr obj_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgMizarBitState *bit_state = obj->state;
    s32 *mtx_cursor = jfgBossWordToS32Ptr(mtx_cursor_raw);
    Mtx44 local_mtx;
    Mtx44 cat_mtx;

    jfgBossBuildScaleRpyXyzMtx(obj, &local_mtx);
    matrix_SCL_RPY_XYZ(jfgBossObjAngles(obj));
    mathMtxCatF(bit_state->mtx_10, &local_mtx, &cat_mtx);
    camPushFloatModelMtx(dl_cursor, mtx_cursor, jfgBossMtxWords(&cat_mtx));
}

void mizarMonolithInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    const JfgMonolithInitParams *params = params_raw;
    const JfgBossSpriteObjDef *def = obj->def_40;
    const JfgMonolithAnimObj *anim = obj->child_list_6C[obj->owner_id];
    f32 size = (f32)params->size_0C;

    if (size < 10.0f) {
        size = 10.0f;
    }

    obj->scale = def->base_scale_00 * (size * 0.015625f);
    obj->rot_x = params->rot_x;

    hitInitObjectHit(
        jfgBossObjAsF32(obj),
        -1,
        0,
        8,
        0,
        0,
        0,
        JFG_MIZAR_MONOLITH_HIT_SCALE,
        JFG_MIZAR_MONOLITH_HIT_SCALE,
        -1.0f,
        1.0f,
        1U
    );

    obj->radius_34 = (f32)anim->radius_94 * obj->scale;
}

void mizarMonolithControl(OpaquePtr obj_raw, s32 unused_dt) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    const s32 *trigger_flag = obj->state;

    (void)unused_dt;
    if (*trigger_flag == 0) {
        return;
    }

    {
        const JfgMonolithBoneSource *bone_src = obj->bone_src_5C;
        const JfgMonolithAnimObj *anim = obj->child_list_6C[obj->owner_id];
        const JfgMonolithModel *model = anim->model_00;
        Mtx44 bone_mtx = bone_src->mats_80[bone_src->active_buf_12B];
        s32 *fireball_slots = jfgBossS32Words(&gMod068_mizarinit_bss_17);
        JfgMizarBitInitParams bit_params;
        s32 i;

        bit_params.type_id = JFG_MIZAR_FIREBALL_TYPE;
        bit_params.active_flag = 1U;
        bit_params.rot_x = obj->rot_x;
        bit_params.rot_y = obj->rot_y;
        bit_params.rot_z = obj->rot_z;
        bit_params.life_time = 3.0f;
        bit_params.fade_time = 2.0f;
        bit_params.gravity = gMod068_mizarinit_data_146;
        bit_params.mtx_2C = jfgBossMtxFromData(&gMod068_mizarinit_data_14);

        for (i = 0; i < JFG_MIZAR_FIREBALL_COUNT; i++) {
            const JfgMonolithVtx *vtx = &model->verts_1C[model->idx_table_30[i].vtx_idx];
            f32 world_x = 0.0f;
            f32 world_y = 0.0f;
            f32 world_z = 0.0f;
            f32 dx;
            f32 dy;
            f32 dz;
            f32 dist;
            Wave6aModsBossesJfgBossActorObj *fireball;

            mathMtxXFMF(&bone_mtx, (f32)vtx->x, (f32)vtx->y, (f32)vtx->z, &world_x, &world_y, &world_z);
            bit_params.pos_x = (s16)(s32)world_x;
            bit_params.pos_y = (s16)(s32)world_y;
            bit_params.pos_z = (s16)(s32)world_z;

            dx = world_x - obj->pos.x;
            dy = world_y - obj->pos.y;
            dz = world_z - obj->pos.z;
            dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

            bit_params.dir_x = dx / dist;
            bit_params.dir_y = dy / dist;
            bit_params.dir_z = dz / dist;
            bit_params.speed = dist / 10.0f;

            fireball = jfgBossObjFromWord(fireball_slots[i]);
            mizarHandBitInit(fireball, jfgBossBitParamsS16(&bit_params));
            fireball->scale = obj->scale;
        }

        objFreeObject(obj);
    }
}
