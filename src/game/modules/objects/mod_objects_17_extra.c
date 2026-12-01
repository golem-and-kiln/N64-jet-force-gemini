/* Totem pole object initialization: scale, orientation, game-flag animation state, and hitbox setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b12.h"

void totemPoleInit(BytePtr obj_raw, OpaquePtr setup_raw) {
    OpaquePtr obj_opaque = obj_raw;
    JfgTotemPoleObj *obj = obj_opaque;
    const JfgTotemPoleSetup *setup = setup_raw;
    JfgTotemPoleState *state = obj->state;

    obj->scale = obj->model_def->base_scale * ((f32)setup->scale_param * gMod128_totempoleinit_data_1);
    obj->rot_x = (s16)((s32)setup->rot_x_byte << 8);
    state->game_flag_id = setup->game_flag_id;

    if (mainGetGameFlag((s32)setup->game_flag_id) != 0) {
        objAnimSetMove(obj, 0, 1.0f);
        state->active_flag = 1;
    } else {
        objAnimSetMove(obj, 0, 0.0f);
        state->active_flag = 0;
    }

    state->trigger_radius = (f32)setup->radius_param;
    state->min_y = obj->pos.y + (f32)setup->min_y_offset;
    state->max_y = obj->pos.y + (f32)setup->max_y_offset;

    hitInitObjectHit(
        jfgTotemObjAsF32(obj),
        -1,
        0,
        8,
        0,
        0,
        0,
        JFG_TOTEM_HIT_SIZE,
        JFG_TOTEM_HIT_SIZE,
        JFG_TOTEM_HIT_MASS,
        JFG_TOTEM_HIT_IMPULSE,
        JFG_TOTEM_HIT_FLAGS
    );
}
