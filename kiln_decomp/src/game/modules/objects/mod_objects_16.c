/* CIC6105 cartridge security read check and proximity/thrown mine initialization and removal. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b09.h"

s32 osCartTest3_6105(s32 addr_offset) {
    s32 word_val;

    __osPiGetAccess();
    jfgPiWaitReady();
    word_val = jfgCartTest3ReadWord(addr_offset);
    __osPiRelAccess();

    return (word_val == JFG_CART_TEST3_EXPECTED) ? 1 : 0;
}

void mineRemove(OpaquePtr obj_raw) {
    JfgMineObj *obj = obj_raw;
    JfgMineState *state = obj->state;

    if (state->mode != 5U) {
        if (state->sound_handle != 0) {
            amSndStopXYZ(state->sound_handle);
        }
        state->mode = 6U;
        state->active_flag = 0;
    }
}

void mineInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgMineObj *obj = obj_raw;
    const JfgMineDef *def = def_raw;
    JfgMineState *state = obj->state;
    f32 hit_radius;

    if (def->is_projectile == 0U) {
        state->mine_type = 0U;
        state->mode = 2U;
        state->param_04 = 1U;
        state->anim_seed = (s8)mathRnd(0, 0x7F);
        state->damage_9C = 0;
        state->damage_A0 = 0;
    } else {
        obj->vel.z = -def->speed;
        obj->rot_x = def->rot_x;
        obj->rot_z = 0;
        obj->rot_y = def->rot_y;
        mathOneFloatPY(&obj->rot_x, &obj->vel);

        state->mode = 0U;
        state->timer_02 = 0x3C;
        state->mine_type = def->mine_type;
        state->param_03 = def->param_0B;
        state->anim_seed = 0;
        state->param_04 = def->param_18;
        state->fuse_ticks = (s16)objTvTimes((s32)def->fuse_secs * 6);
        state->damage_9C = def->damage_param;
        state->damage_A0 = def->damage_param;
        obj->owner_obj_3C = 0;

        if ((state->mine_type == 0U) || (state->mine_type == 1U)) {
            objAddMine(jfgObjAsBytePtrPtr(obj));
        }
    }

    state->detonate_timer_9A = 0;
    obj->light_88 = 0;
    obj->color_8C = 0xFF;

    if (state->mine_type == 0U) {
        hit_radius = 80.0f;
    } else if (state->mine_type == 1U) {
        hit_radius = 107.0f;
    } else {
        hit_radius = 32.0f;
    }

    hitInitObjectHit(
        jfgObjAsF32Ptr(obj),
        0x100,
        1,
        2,
        0,
        0,
        0,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        1U
    );
    /* TODO: game_api.h omits 2nd arg (state + 0x48 matrix/transform) on matrix_SCL_RPY_XYZ. */
    matrix_SCL_RPY_XYZ(&obj->rot_x);
}
