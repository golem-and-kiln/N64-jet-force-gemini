/* Jet Force Gemini player tumble orientation and vertical offset helper. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b04.h"

void objDoPlayerTumble(BytePtr *obj_raw) {
    JfgObjInstance *obj = jfgObjFromRaw(obj_raw);
    JfgPlayerTumbleState *state;
    f32 cos_roll;
    f32 cos_yaw;
    f32 align_dot;
    f32 align_sq;
    f32 y_offset;

    if (obj->obj_type != JFG_OBJ_TYPE_PLAYER) {
        return;
    }

    state = obj->state_ptr;
    obj->rot_x = (s16)(obj->rot_x + state->tumble_rot_x_140);
    obj->rot_y = (s16)(obj->rot_y + state->tumble_rot_y_144);
    obj->rot_z = (s16)(obj->rot_z + state->tumble_rot_z_142);

    cos_roll = Cosf((s32)state->tumble_rot_z_142);
    cos_yaw = Cosf((s32)state->tumble_rot_y_144 - (s32)state->tumble_ref_y_146);
    align_dot = cos_yaw * cos_roll;
    align_sq = (align_dot < 0.0f) ? 0.0f : (align_dot * align_dot);

    y_offset = ((1.0f - align_sq) * JFG_TUMBLE_LIFT_HEIGHT) + state->base_y_offset_64;
    obj->pos.y += y_offset;
    gEngineStateVar_108 = y_offset;
}
