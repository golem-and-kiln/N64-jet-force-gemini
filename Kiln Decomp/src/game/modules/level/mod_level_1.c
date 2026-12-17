/* Animated switch, blast door, and crater object initialization, state control, and rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b04.h"

static void emitBlastdoorPanel(
    BytePtr *dlist_ptr,
    s32 mtx_word,
    JfgLevelObject *obj,
    const JfgBlastdoorModelInst *panel
) {
    u32 dl_addr;

    jfgEmitGfxCmd(dlist_ptr, JFG_GFX_CMD_MODELDL, panel->vtx_seg_offset + JFG_KSEG0_WRAP_OFFSET);
    camPushModelMtx(dlist_ptr, jfgBlastdoorMtxPtr(mtx_word), jfgObjToS32(obj), 1.0f, 0.0f);

    if (obj->alpha == 0xFFU) {
        dl_addr = panel->model->opaque_dl + JFG_KSEG0_WRAP_OFFSET;
    } else {
        dl_addr = panel->model->translucent_dl + JFG_KSEG0_WRAP_OFFSET;
    }
    jfgEmitGfxCmd(dlist_ptr, JFG_GFX_CMD_DL, dl_addr);
}

void animswitchInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgAnimSwitchObj *obj = obj_raw;
    const JfgAnimSwitchSetup *setup = setup_raw;
    f32 hit_radius;

    obj->active = setup->init_active & 1U;
    obj->path_id = setup->path_id;
    obj->mode = setup->mode;
    obj->duration = (s16)(setup->duration_units * JFG_ANIMSWITCH_TICKS_PER_UNIT);
    obj->timer = obj->duration;
    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->scale = (f32)setup->scale_byte * gMod074_animswitchinit_data_1;

    if ((obj->def->model_slot_count > 0) && (obj->active != 0U)) {
        obj->model_slot = 1;
    }

    hit_radius = obj->scale * JFG_ANIMSWITCH_HIT_RADIUS_SCALE;
    jfgHitInitObjectHit(
        obj_raw,
        JFG_HIT_VALUE_RESET,
        1,
        1,
        0,
        0,
        0,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        JFG_HIT_FLAG_SOLID
    );
}

void animswitchControl(OpaquePtr obj_raw, s32 dt) {
    JfgAnimSwitchObj *obj = obj_raw;

    if (obj->mode == JFG_SWITCH_MODE_TIMED) {
        if (obj->active != 0U) {
            obj->timer = (s16)(obj->timer - dt);
            if (obj->timer <= 0) {
                obj->active = 0U;
            }
        } else if (obj->hitbox->hit_value != JFG_HIT_VALUE_RESET) {
            obj->active = 1U;
            obj->timer = obj->duration;
        }
    } else if (obj->hitbox->hit_value != JFG_HIT_VALUE_RESET) {
        obj->active ^= 1U;
    }

    if (obj->active != 0U) {
        if (obj->def->model_slot_count > 0) {
            obj->model_slot = 1;
        }
        animseqStartPath((s32)obj->path_id);
    } else {
        obj->model_slot = 0;
        animseqHoldPath((s32)obj->path_id);
    }

    obj->hitbox->hit_value = JFG_HIT_VALUE_RESET;
}

void blastdoorStatus(s32 door_id, s32 open_flag) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgLevelObject *obj = jfgLevelObjFromBytes(obj_list[idx]);

        if (obj->obj_type == JFG_OBJ_TYPE_BLASTDOOR) {
            JfgBlastDoorState *state = obj->state_ptr;

            if ((s32)state->door_id == door_id) {
                if (open_flag == 1) {
                    if ((state->status == JFG_BLASTDOOR_CLOSING) || (state->status == JFG_BLASTDOOR_CLOSED)) {
                        state->status = JFG_BLASTDOOR_OPENING;
                    }
                } else {
                    if ((state->status == JFG_BLASTDOOR_OPENING) || (state->status == JFG_BLASTDOOR_OPEN)) {
                        state->status = JFG_BLASTDOOR_CLOSING;
                    }
                }
            }
        }
    }
}

s32 blastdoorOpen(s32 open_rule) {
    const JfgLevelHeaderSlice *level = jfgGetLevelHeaderSlice();
    const JfgGameCharSlice *character = mainGetGameCharacter(0, mainGetNextCharacter());

    switch (open_rule) {
        case JFG_BLASTDOOR_RULE_ALWAYS_OPEN:
            return 1;
        case JFG_BLASTDOOR_RULE_NIGHT_VISION_ON:
            return (level->night_vision != 0U) ? 1 : 0;
        case JFG_BLASTDOOR_RULE_NIGHT_VISION_OFF:
            return (level->night_vision == 0U) ? 1 : 0;
        case JFG_BLASTDOOR_RULE_CHAR_JUNO:
            return ((character->char_flags & JFG_CHAR_ID_MASK) == JFG_CHAR_ID_JUNO) ? 1 : 0;
        case JFG_BLASTDOOR_RULE_CHAR_VELA:
            return ((character->char_flags & JFG_CHAR_ID_MASK) == JFG_CHAR_ID_VELA) ? 1 : 0;
        case JFG_BLASTDOOR_RULE_CHAR_LUPUS:
            return ((character->char_flags & JFG_CHAR_ID_MASK) == JFG_CHAR_ID_LUPUS) ? 1 : 0;
        default:
            return 0;
    }
}

void blastdoorInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgLevelObject *obj = obj_raw;
    const JfgBlastDoorSetup *setup = setup_raw;
    JfgBlastDoorState *state = obj->state_ptr;
    f32 max_offset;
    f32 hit_radius;

    state->door_id = setup->door_id;
    obj->rot_x = (s16)((u32)setup->rot_x_hi << 8);
    obj->scale = (f32)setup->scale_raw * gMod077_blastdoorcontrol_data_1;
    state->color_tint = setup->color_tint;
    state->door_mode_03 = setup->door_mode_0F;

    max_offset = (f32)((s32)setup->max_offset_units * JFG_BLASTDOOR_DIST_SCALE);
    state->max_offset = max_offset;
    state->open_speed = max_offset / (f32)((s32)setup->open_time_units * JFG_BLASTDOOR_TICKS_PER_UNIT);
    state->close_speed = -max_offset / (f32)((s32)setup->close_time_units * JFG_BLASTDOOR_TICKS_PER_UNIT);

    if (blastdoorOpen((s32)setup->open_rule) != 0) {
        state->status = JFG_BLASTDOOR_OPEN;
        state->cur_offset = state->max_offset;
    } else {
        state->status = JFG_BLASTDOOR_CLOSED;
        state->cur_offset = 0.0f;
    }
    state->cur_vel = 0.0f;

    hit_radius = obj->scale * JFG_BLASTDOOR_HIT_RADIUS_SCALE;
    jfgHitInitObjectHit(
        obj_raw,
        -1,
        0,
        8,
        0,
        0,
        0,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        JFG_HIT_FLAG_SOLID
    );
}

void blastdoorControl(OpaquePtr obj_raw, s32 dt) {
    JfgLevelObject *obj = obj_raw;
    JfgBlastDoorState *state = obj->state_ptr;

    switch (state->status) {
        case JFG_BLASTDOOR_CLOSED:
            obj->hitbox->flags |= JFG_HIT_FLAG_SOLID;
            break;

        case JFG_BLASTDOOR_OPEN:
            obj->hitbox->flags &= (u16)(~JFG_HIT_FLAG_SOLID);
            break;

        case JFG_BLASTDOOR_CLOSING:
            state->cur_vel += (state->close_speed - state->cur_vel) *
                (1.0f - Powerf(gMod077_blastdoorcontrol_data_3, dt));
            state->cur_offset += state->cur_vel * (f32)dt;
            if (state->cur_offset <= 0.0f) {
                state->cur_offset = 0.0f;
                state->cur_vel = 0.0f;
                state->status = JFG_BLASTDOOR_CLOSED;
                obj->hitbox->flags |= JFG_HIT_FLAG_SOLID;
            }
            break;

        case JFG_BLASTDOOR_OPENING:
            obj->hitbox->flags &= (u16)(~JFG_HIT_FLAG_SOLID);
            state->cur_vel += (state->open_speed - state->cur_vel) *
                (1.0f - Powerf(gMod077_blastdoorcontrol_data_2, dt));
            state->cur_offset += state->cur_vel * (f32)dt;
            if (state->cur_offset >= state->max_offset) {
                state->cur_offset = state->max_offset;
                state->status = JFG_BLASTDOOR_OPEN;
                state->cur_vel = 0.0f;
            }
            break;

        default:
            break;
    }
}

void blastdoorDraw(BytePtr *dlist_ptr, s32 mtx_word, s32 unused_arg, OpaquePtr obj_raw) {
    JfgLevelObject *obj = obj_raw;
    const JfgBlastDoorState *state = obj->state_ptr;
    f32 orig_x = obj->pos.x;
    f32 orig_z = obj->pos.z;
    f32 dz = Sinf((u32)(s32)obj->rot_x) * state->cur_offset;
    f32 dx = Cosf((s32)obj->rot_x) * state->cur_offset;
    u32 tint = (u32)state->color_tint;
    u32 prim_rgba = (tint << 24) | (tint << 16) | (tint << 8) | (u32)obj->alpha;
    const JfgBlastdoorModelInst *left_panel = jfgGetBlastdoorModelInst(obj->models[1]);
    const JfgBlastdoorModelInst *right_panel = jfgGetBlastdoorModelInst(obj->models[2]);

    (void)unused_arg;

    jfgEmitGfxCmd(dlist_ptr, JFG_GFX_RDPPIPESYNC, 0U);
    jfgEmitGfxCmd(dlist_ptr, JFG_GFX_CMD_SETPRIMCOLOR, prim_rgba);

    obj->pos.x = orig_x - dx;
    obj->pos.z = orig_z + dz;
    emitBlastdoorPanel(dlist_ptr, mtx_word, obj, left_panel);

    obj->pos.x = orig_x + dx;
    obj->pos.z = orig_z - dz;
    emitBlastdoorPanel(dlist_ptr, mtx_word, obj, right_panel);

    jfgEmitGfxCmd(dlist_ptr, JFG_GFX_CMD_MODELDL, 0U);
    camRestoreModelMtx(dlist_ptr);
    jfgEmitGfxCmd(dlist_ptr, JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_COLOR_WHITE_RGBA);
    texDPInit(dlist_ptr);

    obj->pos.x = orig_x;
    obj->pos.z = orig_z;
}

void craterInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgLevelObject *obj = obj_raw;
    const JfgCraterSetup *setup = setup_raw;
    JfgCraterState *state = obj->state_ptr;

    *obj->shadow_scale *= setup->scale_mult;
    obj->rot_x = setup->rot_x;
    state->lifetime = setup->lifetime;
}

void craterControl(OpaquePtr obj_raw, s32 dt) {
    JfgLevelObject *obj = obj_raw;
    JfgCraterState *state = obj->state_ptr;

    if (state->lifetime > 0.0f) {
        state->lifetime -= (f32)dt / JFG_CRATER_FRAME_RATE;
    } else {
        s32 fade_step = dt * JFG_CRATER_FADE_RATE;

        if ((s32)obj->alpha < fade_step) {
            obj->alpha = 0U;
        } else {
            obj->alpha = (u8)((s32)obj->alpha - fade_step);
        }

        if (obj->alpha == 0U) {
            objFreeObject(obj_raw);
        }
    }
}
