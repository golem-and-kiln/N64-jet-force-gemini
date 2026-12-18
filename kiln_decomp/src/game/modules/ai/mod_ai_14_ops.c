/* Level object initializers for exits, cameras, setups, doors, door switches, fog, sky, audio, and texture scrolling. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b07.h"

void exitInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07ExitSetup *setup = setup_raw;
    JfgB07ExitState *exit_state = obj->state_ptr;
    u8 size_param = setup->size_12;
    f32 sin_rx;
    f32 cos_rx;
    f32 cos_ry;

    if ((s32)size_param < JFG_EXIT_MIN_SIZE_PARAM) {
        obj->scale = gMod136_exitinit_data_3;
    } else {
        obj->scale = (f32)size_param * gMod136_exitinit_data_4;
    }

    obj->rot_x = (s16)((u32)setup->rot_x_13 << 10);
    obj->rot_y = (s16)((u32)setup->rot_y_1B << 10);

    sin_rx = Sinf((u32)(s32)obj->rot_x);
    cos_ry = Cosf((s32)obj->rot_y);
    exit_state->normal.x = cos_ry * sin_rx;
    exit_state->normal.y = -Sinf((u32)(s32)obj->rot_y);

    cos_rx = Cosf((s32)obj->rot_x);
    exit_state->normal.z = Cosf((s32)obj->rot_y) * cos_rx;
    exit_state->plane_dist = -(
        (exit_state->normal.x * obj->pos.x) +
        (exit_state->normal.y * obj->pos.y) +
        (exit_state->normal.z * obj->pos.z)
    );
    exit_state->size_param = (s32)size_param;
    exit_state->param_14 = (s16)setup->param_18;
    exit_state->param_16 = (s16)setup->param_15;
}

void staticcamInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07StaticCamSetup *setup = setup_raw;

    obj->rot_x = setup->rot_x_0E;
    obj->rot_y = setup->rot_y_0C;
    obj->rot_z = setup->rot_z_0A;
    staticcamAdd(obj_raw);
}

void setupInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07SetupObjSetup *setup = setup_raw;

    runlinkSetDestructTimer(
        gMod136_exitinit_data_1,
        JFG_SETUP_DESTRUCT_TIMER_ARG,
        JFG_SETUP_DESTRUCT_TIMER_ARG
    );
    obj->field_88.param_s32 = (s32)setup->param_0A;
    obj->param_8C = (s32)setup->param_0B;
    obj->rot_x = (s16)((u32)setup->rot_x_0C << 10);
}

static void doorInitAnimatedMode(JfgB07Obj *obj, JfgB07DoorState *door, const JfgB07DoorSetup *setup) {
    f32 speed_scale = gMod136_exitinit_data_5;

    door->open_anim_idx_46 = setup->open_anim_idx_1E;
    door->open_anim_speed_14 = (f32)setup->open_anim_speed_1A * speed_scale;
    if (setup->open_anim_idx_1E == JFG_DOOR_ANIM_NONE) {
        door->open_anim_idx_46 = setup->close_anim_idx_1F;
        door->open_anim_speed_14 = -((f32)setup->open_anim_speed_1A * speed_scale);
    }

    if (setup->close_anim_idx_1F == JFG_DOOR_ANIM_NONE) {
        door->close_anim_idx_47 = setup->open_anim_idx_1E;
        door->close_anim_speed_18 = -((f32)setup->close_anim_speed_1B * speed_scale);
    } else {
        door->close_anim_idx_47 = setup->close_anim_idx_1F;
        door->close_anim_speed_18 = (f32)setup->close_anim_speed_1B * speed_scale;
    }

    door->idle_open_anim_48 = setup->idle_open_anim_20;
    door->idle_open_speed_1C = (f32)setup->idle_open_speed_1C * speed_scale;
    door->idle_close_anim_49 = setup->idle_close_anim_21;
    door->idle_close_speed_20 = (f32)setup->idle_close_speed_1D * speed_scale;

    if (door->idle_close_anim_49 == JFG_DOOR_ANIM_NONE) {
        objAnimSetMove(obj, (s8)door->close_anim_idx_47, 0.0f);
        door->cur_anim_speed_24 = door->close_anim_speed_18;
    } else {
        objAnimSetMove(obj, (s8)door->idle_close_anim_49, 0.0f);
        door->cur_anim_speed_24 = door->idle_close_speed_20;
    }

    if (door->idle_open_anim_48 != JFG_DOOR_ANIM_NONE) {
        obj->subpart_idx_3A = 1U;
    } else {
        obj->subpart_idx_3A = setup->subpart_0F;
    }
}

static void doorLookupAudioPreset(JfgB07DoorState *door, s16 obj_id) {
    const JfgB07DoorAudioPreset *const *table_list = jfgB07GetDoorAudioTable();
    s32 table_idx = 0;
    s32 found = 0;

    door->open_sfx_38 = 0;
    door->move_sfx_3A = 0;
    door->stop_sfx_3C = 0;

    while ((table_list[table_idx] != NULL) && (found == 0)) {
        const JfgB07DoorAudioPreset *preset = table_list[table_idx];
        s32 id_idx = 0;

        while ((preset->obj_ids[id_idx] != -1) && (found == 0)) {
            if (obj_id == preset->obj_ids[id_idx]) {
                found = 1;
                door->open_sfx_38 = preset->open_sfx;
                door->move_sfx_3A = preset->move_sfx;
                door->stop_sfx_3C = preset->stop_sfx;
            }
            id_idx += 1;
        }
        table_idx += 1;
    }
}

void doorInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07DoorSetup *setup = setup_raw;
    JfgB07DoorState *door = obj->state_ptr;
    JfgB07ObjDef *obj_def;
    f32 scale_byte;
    f32 max_abs_bound;
    f32 hit_radius;
    s8 model_count;
    s32 model_idx;

    door->base_y_00 = obj->pos.y;
    door->slide_limit_36 = (s16)((u32)setup->slide_limit_0E << 1);
    door->open_dist_40 = (u16)setup->open_dist_10;
    door->door_mode_42 = setup->door_mode_11;
    door->key_level_43 = setup->key_level_12;
    door->base_rot_x_2E = setup->rot_x_0A;
    door->base_rot_y_30 = setup->rot_y_18;
    door->rot_limit_2C = setup->rot_limit_0C;
    door->door_id_44 = setup->door_id_14;
    door->slide_speed_45 = setup->slide_speed_15;
    door->lock_count_4A = 0;
    door->scale_override_04 = (f32)setup->scale_override_16 * JFG_B07_SCALE_INV;
    door->param_28 = (setup->init_param_17 != 0U) ? (s32)setup->init_param_17 : JFG_DOOR_PARAM_28_DEFAULT;

    if (door->door_mode_42 == JFG_DOOR_MODE_FAST_ROTATE) {
        door->door_mode_42 = JFG_DOOR_MODE_ROTATE_Y_ONEWAY;
        door->open_dist_40 = (u16)(door->open_dist_40 * JFG_DOOR_FAST_DIST_MULT);
    }

    switch (door->door_mode_42) {
    case JFG_DOOR_MODE_ROTATE_Y_ONEWAY:
        door->rot_speed_32 = (door->rot_limit_2C < 0)
            ? -JFG_DOOR_ROT_SPEED_ONEWAY
            : JFG_DOOR_ROT_SPEED_ONEWAY;
        break;
    case JFG_DOOR_MODE_ANIMATED:
        doorInitAnimatedMode(obj, door, setup);
        break;
    default:
        door->rot_speed_32 = (door->rot_limit_2C < 0)
            ? -JFG_DOOR_ROT_SPEED_DEFAULT
            : JFG_DOOR_ROT_SPEED_DEFAULT;
        break;
    }

    door->rot_offset_10 = 0;
    door->open_offset_34 = 0;
    door->flags_3E = (door->key_level_43 == 0U) ? 0 : JFG_DOOR_FLAG_LOCKED;
    door->char_lock_mask_4B = setup->char_lock_mask_22;
    obj->rot_x = (s16)((u16)door->base_rot_x_2E & JFG_DOOR_ROT_SNAP_MASK);
    obj->rot_y = (s16)((u16)door->base_rot_y_30 & JFG_DOOR_ROT_SNAP_MASK);

    if (door->door_mode_42 != JFG_DOOR_MODE_ANIMATED) {
        obj->subpart_idx_3A = setup->subpart_0F;
    }

    scale_byte = (f32)setup->scale_13;
    if (scale_byte < JFG_B07_MIN_SCALE_BYTE) {
        scale_byte = JFG_B07_MIN_SCALE_BYTE;
    }

    obj_def = obj->def_ptr_40;
    obj->scale = obj_def->base_scale_00 * (scale_byte * JFG_B07_SCALE_INV);
    model_count = obj_def->model_count_1F;
    if ((s8)obj->subpart_idx_3A >= model_count) {
        obj->subpart_idx_3A = 0U;
        model_count = obj->def_ptr_40->model_count_1F;
    }

    max_abs_bound = 0.0f;
    for (model_idx = 0; model_idx < (s32)model_count; model_idx++) {
        JfgB07ModelInst *inst = obj->model_insts[model_idx];
        JfgB07ModelData *mdata = inst->model_data_00;

        if (mdata->skip_scale_4E == 0) {
            s16 min_y = JFG_B07_BOUND_INIT_MIN;
            s16 max_y = JFG_B07_BOUND_INIT_MAX;
            s32 vtx_idx;
            s32 bound_idx;

            for (vtx_idx = 0; vtx_idx < (s32)mdata->vertex_count_12; vtx_idx++) {
                s16 scaled_y = (s16)(s32)((f32)mdata->src_verts_1C[vtx_idx].y * door->scale_override_04);

                inst->dst_verts_04[vtx_idx].y = scaled_y;
                if (scaled_y > max_y) {
                    max_y = scaled_y;
                }
                if (scaled_y < min_y) {
                    min_y = scaled_y;
                }
            }

            inst->bounds_8C[1] = min_y;
            inst->bounds_8C[4] = max_y;

            for (bound_idx = 0; bound_idx < JFG_B07_MODEL_BOUND_COUNT; bound_idx++) {
                f32 val = (f32)inst->bounds_8C[bound_idx];
                f32 abs_val = (val < 0.0f) ? -val : val;

                if (max_abs_bound < abs_val) {
                    max_abs_bound = abs_val;
                }
            }

            obj->radius_34 = obj->scale * max_abs_bound;
            model_count = obj->def_ptr_40->model_count_1F;
        }
    }

    doorLookupAudioPreset(door, setup->obj_id_00);
    hit_radius = obj->scale * JFG_B07_HIT_DEFAULT_RADIUS;
    jfgB07HitInitObjectHit(
        obj,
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
        JFG_B07_HIT_FLAGS_DEFAULT
    );
}

void doorSwitchInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07DoorSwitchSetup *setup = setup_raw;
    JfgB07DoorSwitchState *sw = obj->state_ptr;
    f32 scale_byte;

    sw->linked_door_04 = NULL;
    sw->frame_state_08 = 0;
    sw->anim_rate_00 = 0.0f;
    sw->delay_timer_0A = 0xFFU;
    sw->ditty_pending_0B = 0;
    sw->pending_flag_09 = setup->pending_flag_0E;
    sw->switch_mode_0C = setup->switch_mode_0F;

    scale_byte = (f32)setup->scale_0D;
    if (scale_byte < JFG_B07_MIN_SCALE_BYTE) {
        scale_byte = JFG_B07_MIN_SCALE_BYTE;
    }

    obj->scale = obj->def_ptr_40->base_scale_00 * (scale_byte / JFG_B07_SCALE_DIVISOR);
    obj->rot_x = (s16)((u32)setup->rot_x_0A << 8);
    obj->rot_y = (s16)((u32)setup->rot_y_0B << 8);
    obj->rot_z = (s16)((u32)setup->rot_z_0C << 8);

    jfgB07HitInitObjectHit(
        obj,
        -1,
        0,
        8,
        0,
        0,
        0,
        JFG_B07_HIT_DEFAULT_RADIUS,
        JFG_B07_HIT_DEFAULT_RADIUS,
        -1.0f,
        1.0f,
        JFG_B07_HIT_FLAGS_DEFAULT
    );
}

void fogInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07FogSetup *setup = setup_raw;
    f32 radius = (f32)setup->radius_0A * JFG_FOG_RADIUS_SCALE;

    obj->field_88.fog_radius_sq = radius * radius;
}

void skyInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07SkySetup *setup = setup_raw;

    obj->field_88.param_s32 = (s32)setup->param_0A;
    obj->param_8C = (s32)setup->param_0B;
}

void audioPointInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07AudioPointSetup *setup = setup_raw;
    JfgB07AudioPointState *point = obj->state_ptr;
    u8 flags;

    point->sound_id_00 = setup->sound_id_0A;
    point->range_02 = setup->range_0C;
    point->falloff_type_0C = setup->falloff_type_11;
    point->pitch_06 = setup->pitch_10;
    point->max_vol_04 = setup->max_vol_0E;
    point->min_vol_05 = setup->min_vol_0F;
    point->handle_08 = NULL;
    point->owner_param_0D = setup->owner_param_12;

    flags = (amSoundIsLooped((s32)point->sound_id_00) != 0)
        ? JFG_AUDIOPOINT_FLAG_LOOPED
        : JFG_AUDIOPOINT_FLAG_ONESHOT;

    jfgB07CreateAudioPoint(
        (s32)point->sound_id_00,
        (f32)setup->pos_x_04,
        (f32)setup->pos_y_06,
        (f32)setup->pos_z_08,
        flags,
        point->min_vol_05,
        point->max_vol_04,
        point->range_02,
        point->falloff_type_0C,
        point->pitch_06,
        point->owner_param_0D,
        0,
        &point->handle_08
    );

    objFreeObject(obj_raw);
}

void audioLineInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07AudioLineSetup *setup = setup_raw;
    JfgB07AudioLineState *line = obj->state_ptr;

    line->line_id_00 = setup->line_id_0A;
    line->sound_id_02 = setup->sound_id_0C;
    line->falloff_type_0C = setup->falloff_type_0E;
    line->handle_08 = 0;
    line->owner_param_0D = setup->owner_param_0F;
    line->range_04 = setup->range_10;
    line->unused_11 = setup->unused_14;
    line->pitch_10 = setup->pitch_13;
    line->max_vol_0E = setup->max_vol_0B;
    line->min_vol_0F = setup->min_vol_12;
    line->vertex_idx_12 = setup->vertex_idx_15;

    amAudioLineAddVertex(
        line->line_id_00,
        (s32)line->sound_id_02,
        (f32)setup->pos_x_04,
        (f32)setup->pos_y_06,
        (f32)setup->pos_z_08,
        line->min_vol_0F,
        line->max_vol_0E,
        line->pitch_10,
        line->vertex_idx_12,
        line->range_04,
        line->unused_11,
        line->falloff_type_0C,
        line->owner_param_0D
    );

    objFreeObject(obj_raw);
}

void texscrollInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 keep_phase) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07TexScrollSetup *setup = setup_raw;
    JfgB07TexScrollState *scroll = obj->state_ptr;
    const JfgB07TrackHeader *track = jfgB07GetTrackHeader();

    scroll->tex_idx_00 = setup->tex_idx_0A;
    if (scroll->tex_idx_00 < 0) {
        scroll->tex_idx_00 = 0;
    }
    if (scroll->tex_idx_00 >= track->tex_count_18) {
        scroll->tex_idx_00 = (s16)(track->tex_count_18 - 1);
    }

    scroll->speed_u_04 = (s16)setup->speed_u_0C;
    scroll->speed_v_06 = (s16)setup->speed_v_0D;
    if (keep_phase == 0) {
        scroll->accum_u_08 = 0;
        scroll->accum_v_0A = 0;
    }
}
