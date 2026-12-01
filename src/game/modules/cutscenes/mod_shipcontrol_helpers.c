/* Hoovertank effect rendering/cleanup and hoovergem projectile initialization, control, and spawning. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b02.h"

void hoovertankDrawEffects(BytePtr *dl_cursor, s32 mtx_cursor_word, OpaquePtr obj_raw) {
    JfgHooverTankObj *obj = obj_raw;
    JfgHooverTankState *state = obj->state;
    JfgTransform xf;
    Mtx44 mtx;
    f32 distances[JFG_HOOVERTANK_MAX_EFFECTS];
    s32 effect_ids[JFG_HOOVERTANK_MAX_EFFECTS];
    s32 count = 0;
    s32 limit;
    s32 i;

    xf.rot_x = obj->rot_x;
    xf.rot_y = obj->rot_y;
    xf.rot_z = obj->rot_z;
    xf.flags = 0;
    xf.scale = 1.0f;
    xf.pos = obj->pos;
    matrixScaleRpyXyzBuild(&xf, &mtx);

    if (state->cone_rear != NULL) {
        Vec3f rear_pos;

        mathMtxXFMF(
            &mtx,
            0.0f,
            0.0f,
            obj->scale * JFG_HOOVERTANK_REAR_CONE_Z,
            &rear_pos.x,
            &rear_pos.y,
            &rear_pos.z
        );
        distances[count] = camDistance(rear_pos.x, rear_pos.y, rear_pos.z);
        effect_ids[count] = 0;
        count++;
    }

    if (state->cone_front != NULL) {
        Vec3f front_pos;

        mathMtxXFMF(
            &mtx,
            0.0f,
            0.0f,
            obj->scale * JFG_HOOVERTANK_FRONT_CONE_Z,
            &front_pos.x,
            &front_pos.y,
            &front_pos.z
        );
        distances[count] = camDistance(front_pos.x, front_pos.y, front_pos.z);
        effect_ids[count] = 1;
        count++;
    }

    if (state->charge_effect != NULL) {
        distances[count] = camDistance(state->charge_pos.x, state->charge_pos.y, state->charge_pos.z);
        effect_ids[count] = 2;
        count++;
    }

    for (limit = count - 1; limit > 0; limit--) {
        s32 j;

        for (j = 0; j < limit; j++) {
            if (distances[j] < distances[j + 1]) {
                f32 tmp_dist = distances[j];
                s32 tmp_id = effect_ids[j];

                distances[j] = distances[j + 1];
                distances[j + 1] = tmp_dist;
                effect_ids[j] = effect_ids[j + 1];
                effect_ids[j + 1] = tmp_id;
            }
        }
    }

    for (i = 0; i < count; i++) {
        switch (effect_ids[i]) {
        case 0:
            camPushFloatModelMtx(dl_cursor, jfgShipMtxCursorFromWord(mtx_cursor_word), jfgShipMtxToS32Ptr(&mtx));
            fxDrawCone(dl_cursor, state->cone_rear, JFG_ANIMSHIP_CONE_TEX_MODE, (s32)(u8)state->cone_alpha);
            camRestoreModelMtx(dl_cursor);
            break;
        case 1:
            camPushFloatModelMtx(dl_cursor, jfgShipMtxCursorFromWord(mtx_cursor_word), jfgShipMtxToS32Ptr(&mtx));
            fxDrawCone(dl_cursor, state->cone_front, JFG_ANIMSHIP_CONE_TEX_MODE, (s32)(u8)state->cone_alpha);
            camRestoreModelMtx(dl_cursor);
            break;
        case 2: {
            Vec3s charge_rot = { 0, JFG_HOOVERTANK_CHARGE_YAW, 0 };

            chargeEffectDraw(
                dl_cursor,
                mtx_cursor_word,
                state->charge_effect,
                &charge_rot,
                &state->charge_pos,
                jfgShipMtxToF32Ptr(&mtx)
            );
            break;
        }
        default:
            break;
        }
    }
}

void hoovertankFree(OpaquePtr obj_raw) {
    JfgHooverTankObj *obj = obj_raw;
    JfgHooverTankState *state = obj->state;

    if (state->cone_rear != NULL) {
        fxFreeCone(jfgShipConeAsS32Ptr(state->cone_rear));
    }
    if (state->cone_front != NULL) {
        fxFreeCone(jfgShipConeAsS32Ptr(state->cone_front));
    }
    if (state->charge_effect != NULL) {
        chargeEffectFree(state->charge_effect);
    }
    if (state->aux_obj != NULL) {
        objFreeObject(state->aux_obj);
    }
    if (state->sfx_charge != 0) {
        amSndStopXYZ(state->sfx_charge);
    }
    if (state->sfx_drive != 0) {
        amSndStopXYZ(state->sfx_drive);
    }
    if (state->sfx_hover != 0) {
        amSndStopXYZ(state->sfx_hover);
    }
}

void hoovergemInit(OpaquePtr obj_raw, OpaquePtr init_raw) {
    JfgHooverGemObj *obj = obj_raw;
    const JfgHooverGemInitDesc *init_desc = init_raw;

    obj->life_timer = (s32)init_desc->duration_tenths * 6;
    obj->alpha = 0xFF;
}

void hoovergemControl(OpaquePtr obj_raw, s32 dt) {
    JfgHooverGemObj *obj = obj_raw;
    s32 anim_frame_id = JFG_HOOVERGEM_SPRITE_FRAME_ID;

    obj->shadow->shadow_flags = JFG_HOOVERGEM_SHADOW_FLAGS;

    if (dt >= obj->life_timer) {
        objFreeObject(obj);
        return;
    }

    obj->life_timer -= dt;
    if (obj->life_timer < JFG_HOOVERGEM_FADE_THRESHOLD) {
        obj->alpha = obj->life_timer * 4;
    }

    texAnimateSprite(
        obj->sprites[(s32)obj->sprite_idx],
        &anim_frame_id,
        JFG_HOOVERGEM_SPRITE_FLAGS,
        &obj->anim_frame,
        dt
    );

    if (mathRnd(0, 0x64) >= JFG_HOOVERGEM_FLICKER_THRESHOLD) {
        obj->runtime_flags |= 1;
    } else {
        obj->runtime_flags &= ~1;
    }

    partUpdateTriggers(obj, dt);
}

void hoovergemCreate(f32 pos_x, f32 pos_y, f32 pos_z, s16 rot_x, s16 rot_y, f32 speed, f32 lifetime) {
    JfgHooverGemSetupDesc setup = {0};
    OpaquePtr gem_raw;

    setup.type_id = JFG_HOOVERGEM_TYPE_ID;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.duration_tenths = (s16)(s32)(lifetime * 10.0f);

    gem_raw = objSetupObject(&setup.type_id, 1);
    if (gem_raw != NULL) {
        JfgHooverGemObj *gem = gem_raw;
        Vec3s py_angles;

        gem->timer_3C = 0;
        py_angles.x = rot_x;
        py_angles.y = rot_y;
        py_angles.z = 0;
        gem->vel.z = -speed;

        mathOneFloatPY(&py_angles.x, &gem->vel);

        if (gem->part_state != NULL) {
            gem->part_state->flags_00 &= (u8)~2U;
        }
    }
}
