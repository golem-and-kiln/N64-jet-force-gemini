/* Spinlight, spotlight, and teleport-effect initialization and control helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b12.h"

void spinlightControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgSpinlightObj *obj = obj_raw;
    JfgSpinlightState *state = obj->state;
    s16 period = state->period;
    s32 angle_step;

    state->timer = (s16)(state->timer + delta_frames);
    while (state->timer >= period) {
        state->timer = (s16)(state->timer - period);
    }

    obj->rot_x = (s16)((s32)state->base_rot_x << 8);
    obj->rot_y = (s16)((s32)state->base_rot_y << 8);
    angle_step = ((s32)state->timer << 16) / (s32)period;

    switch ((s32)state->mode) {
    case JFG_SW_1:
        obj->rot_x = (s16)(obj->rot_x + (s32)(JFG_SPINLIGHT_PERIOD_SCALE * Sinf((u32)angle_step)));
        break;
    case JFG_SW_2:
        obj->rot_x = (s16)(obj->rot_x + (s32)(JFG_SPINLIGHT_PERIOD_HALF_SCALE * Sinf((u32)angle_step)));
        break;
    case JFG_SW_3:
        obj->rot_y = (s16)(obj->rot_y + (s32)(JFG_SPINLIGHT_PERIOD_SCALE * Sinf((u32)angle_step)));
        break;
    case JFG_SW_4:
        obj->rot_y = (s16)(obj->rot_y + (s32)(JFG_SPINLIGHT_PERIOD_HALF_SCALE * Sinf((u32)angle_step)));
        break;
    default:
        obj->rot_x = (s16)(obj->rot_x + angle_step);
        break;
    }
}

void spotlightinit_step_1(BytePtr obj_raw, OpaquePtr state_raw) {
    OpaquePtr obj_opaque = obj_raw;
    JfgSpotlightObj *obj = obj_opaque;
    JfgSpotlightState *state = state_raw;
    f32 sin_yaw;
    f32 cos_yaw;
    f32 sin_pitch;
    f32 cos_pitch;
    f32 track_radius;
    f32 beam_length;
    f32 horiz_len;
    f32 light_x;
    f32 light_y;
    f32 light_z;

    if (state->obj_light == NULL) {
        return;
    }

    sin_yaw = Sinf((u32)(s32)obj->rot_x);
    cos_yaw = Cosf((s32)obj->rot_x);
    sin_pitch = Sinf((u32)(s32)obj->rot_y);
    cos_pitch = Cosf((s32)obj->rot_y);

    track_radius = state->track_radius;
    beam_length = state->beam_length;
    horiz_len = beam_length * cos_pitch;

    light_x = obj->pos.x - (horiz_len * sin_yaw);
    light_y = obj->pos.y + (beam_length * sin_pitch);
    light_z = obj->pos.z - (horiz_len * cos_yaw);

    if (state->track_light != NULL) {
        trackLightMove(state->track_light, light_x, light_y, light_z);
    } else {
        s32 intensity = (s32)state->intensity;

        state->track_light = trackLightAdd(
            light_x,
            light_y,
            light_z,
            track_radius,
            track_radius * gMod124_spotlightinit_data_1,
            ((s32)state->color_r * intensity) >> 8,
            ((s32)state->color_g * intensity) >> 8,
            ((s32)state->color_b * intensity) >> 8
        );
    }
}

u8 spotlightinit_step_2(OpaquePtr state_raw) {
    const JfgSpotlightState *state = state_raw;

    switch ((s32)state->trigger_mode) {
    case JFG_SW_0:
        return state->active;
    case JFG_SW_1:
        return (u8)mainGetGameFlag((s32)state->game_flag_id);
    case JFG_SW_2:
        return (u8)(mainGetGameFlag((s32)state->game_flag_id) == 0);
    default:
        return 1U;
    }
}

void spotlightinit_step_3(BytePtr obj_raw, OpaquePtr state_raw, s32 delta_frames) {
    OpaquePtr obj_opaque = obj_raw;
    JfgSpotlightObj *obj = obj_opaque;
    JfgSpotlightState *state = state_raw;

    if ((state->move_flags & JFG_SPOTLIGHT_MOVE_ROT_X) != 0U) {
        if (state->active == 0U) {
            state->rot_x_speed = (s16)(state->rot_x_speed - (state->rot_x_speed >> 5));
            if ((state->rot_x_speed >= -JFG_SPOTLIGHT_SPEED_STOP_THRESHOLD) &&
                (state->rot_x_speed <= JFG_SPOTLIGHT_SPEED_STOP_THRESHOLD)) {
                state->rot_x_speed = 0;
            }
        }
        obj->rot_x = (s16)(obj->rot_x + (state->rot_x_speed * delta_frames));
    }

    if ((state->move_flags & JFG_SPOTLIGHT_MOVE_ROT_Y) != 0U) {
        if (state->active == 0U) {
            state->rot_y_speed = (s16)(state->rot_y_speed - (state->rot_y_speed >> 5));
            if ((state->rot_y_speed >= -JFG_SPOTLIGHT_SPEED_STOP_THRESHOLD) &&
                (state->rot_y_speed <= JFG_SPOTLIGHT_SPEED_STOP_THRESHOLD)) {
                state->rot_y_speed = 0;
            }
        }
        obj->rot_y = (s16)(obj->rot_y + (state->rot_y_speed * delta_frames));
    }
}

void spotlightInit(BytePtr obj_raw, OpaquePtr setup_raw) {
    OpaquePtr obj_opaque = obj_raw;
    JfgSpotlightObj *obj = obj_opaque;
    const JfgSpotlightSetup *setup = setup_raw;
    JfgSpotlightState *state = obj->state;
    JfgB12ObjLightDesc light_desc;
    JfgSpotlightModelInst *inst;
    f32 range_val;

    obj->rot_x = (s16)((s32)setup->rot_x << 8);
    obj->rot_y = (s16)((s32)setup->rot_y << 8);
    obj->scale = (f32)setup->scale_param * gMod124_spotlightinit_data_2;

    state->trigger_mode = setup->trigger_mode;
    state->move_flags = setup->move_flags;
    state->game_flag_id = setup->game_flag_id;
    state->spark_count = setup->spark_count;
    state->color_r = setup->color_r;
    state->color_g = setup->color_g;
    state->color_b = setup->color_b;
    state->intensity = setup->intensity;
    state->active = 1U;
    state->off_timer = 0;

    range_val = (f32)setup->range_param;
    state->range_sq = range_val * range_val;
    state->rot_x_speed = (s16)((s32)setup->rot_x_speed << 6);
    state->rot_y_speed = (s16)((s32)setup->rot_y_speed << 6);
    state->rot_x_min = (s16)(obj->rot_x - ((s32)setup->rot_x_range << 7));
    state->rot_x_max = (s16)(obj->rot_x + ((s32)setup->rot_x_range << 7));
    state->rot_y_min = (s16)(obj->rot_y - ((s32)setup->rot_y_range << 7));
    state->rot_y_max = (s16)(obj->rot_y + ((s32)setup->rot_y_range << 7));
    state->unused_1C = 0;

    state->active = spotlightinit_step_2(state);
    state->obj_light = NULL;
    state->track_light = NULL;

    memset(&light_desc, 0, sizeof(light_desc));
    light_desc.light_type = setup->light_type;
    light_desc.flags_01 = 3;
    light_desc.mode_flags = (u8)((~setup->light_flags) & JFG_SPOTLIGHT_LIGHT_MODE_MASK);
    light_desc.mode_arg = -1;
    light_desc.radius = (s16)((s32)setup->light_radius << 3);
    light_desc.inner_radius = (s16)((s32)setup->light_radius << 3);
    light_desc.color_rgba[0] = setup->color_r;
    light_desc.color_rgba[1] = setup->color_g;
    light_desc.color_rgba[2] = setup->color_b;
    light_desc.color_rgba[3] = (state->active != 0U) ? setup->intensity : 0U;
    light_desc.colour_cycle_id = -1;

    if (setup->light_type == JFG_SPOTLIGHT_LIGHT_TYPE_TRACKED) {
        light_desc.mode_flags |= JFG_SPOTLIGHT_LIGHT_MODE_TRACKED;
    }

    state->obj_light = jfgSpotlightAddObjLight(obj, &light_desc);
    state->track_radius = (f32)((s32)setup->track_radius_param << 3);
    state->beam_length = (f32)((s32)setup->beam_length_param << 3);

    if ((setup->light_type == JFG_SPOTLIGHT_LIGHT_TYPE_TRACKED) &&
        ((setup->light_flags & JFG_SPOTLIGHT_FLAG_NO_INIT_TRACK) == 0U)) {
        spotlightinit_step_1(obj_raw, state);
    }

    obj->off_flag_3A = 0;
    hitInitObjectHit(
        jfgSpotlightObjAsF32(obj),
        (s16)((s32)setup->hit_health << 8),
        0,
        8,
        0,
        0,
        0,
        JFG_SPOTLIGHT_HIT_SIZE,
        JFG_SPOTLIGHT_HIT_SIZE,
        -1.0f,
        1.0f,
        1U
    );

    inst = obj->model_insts[0];
    if (inst != NULL) {
        JfgSpotlightModelData *model = inst->model_data;
        JfgB12Vtx *dst_vtx = inst->vtx_buf;
        const JfgB12Vtx *src_vtx = model->vtx_list;
        s32 vtx_count = (s32)model->vtx_count;
        s32 i;

        for (i = 0; i < vtx_count; i++) {
            if ((src_vtx[i].r == 0U) && (src_vtx[i].g == 0U) && (src_vtx[i].b == 0U)) {
                dst_vtx[i].r = state->color_r;
                dst_vtx[i].g = state->color_g;
                dst_vtx[i].b = state->color_b;
            }
        }
    }
}

void spotlightControl(BytePtr obj_raw, s32 delta_frames) {
    OpaquePtr obj_opaque = obj_raw;
    JfgSpotlightObj *obj = obj_opaque;
    JfgSpotlightState *state = obj->state;
    OpaquePtr obj_light = state->obj_light;
    OpaquePtr track_light = state->track_light;

    if ((state->active != 0U) && (state->trigger_mode != JFG_SPOTLIGHT_TRIG_CONSTANT_ON)) {
        JfgSpotlightHitbox *hitbox = obj->hitbox;

        if (hitbox->health > 0) {
            hitbox->health = (s16)(hitbox->health - obj->damage_source->damage - obj->ext_damage_88);
            if (hitbox->health <= 0) {
                jfgSpotlightPlaySfxXYZ(JFG_SPOTLIGHT_SFX_OFF, obj->pos, JFG_SPOTLIGHT_SFX_PRIORITY, NULL);
                obj->off_flag_3A = 1;
                state->active = 0U;

                if (obj_light != NULL) {
                    changeLightIntensity(obj_light, 0);
                }
                if (track_light != NULL) {
                    trackLightColour(
                        track_light,
                        (s32)state->color_r,
                        (s32)state->color_g,
                        (s32)state->color_b,
                        0
                    );
                }
                if (state->trigger_mode == JFG_SPOTLIGHT_TRIG_FLAG_CLEAR) {
                    mainSetGameFlag((s32)state->game_flag_id, 1);
                }
            }
        }
    }

    spotlightinit_step_3(obj_raw, state, delta_frames);

    if (state->active == 0U) {
        if (state->off_timer != 0) {
            state->off_timer = (s16)(state->off_timer - delta_frames);
            if (state->off_timer <= 0) {
                state->off_timer = 0;
                obj->off_flag_3A = 0;

                if (obj_light != NULL) {
                    changeLightIntensity(obj_light, (s32)state->intensity);
                }
                if (track_light != NULL) {
                    trackLightColour(
                        track_light,
                        (s32)state->color_r,
                        (s32)state->color_g,
                        (s32)state->color_b,
                        (s32)state->intensity
                    );
                }
                jfgSpotlightPlaySfxXYZ(JFG_SPOTLIGHT_SFX_ON, obj->pos, JFG_SPOTLIGHT_SFX_PRIORITY, NULL);

                if (state->spark_count != 0U) {
                    JfgSpotlightSparkDesc spark;
                    f32 spark_scale = gMod124_spotlightinit_data_3;
                    s32 count = (s32)state->spark_count;
                    s32 i;

                    memset(&spark, 0, sizeof(spark));
                    spark.pos = obj->pos;
                    spark.tex_id = JFG_SPOTLIGHT_SPARK_TEX_ID;
                    spark.lifetime = JFG_SPOTLIGHT_SPARK_LIFETIME;
                    spark.alpha = JFG_SPOTLIGHT_SPARK_ALPHA;
                    spark.color_a = JFG_SPOTLIGHT_SPARK_COLOR_A;
                    spark.color_b = JFG_SPOTLIGHT_SPARK_COLOR_B;

                    for (i = 0; i < count; i++) {
                        spark.yaw = (s16)(mathRnd(-0x2000, 0x2000) + (s32)obj->rot_x);
                        spark.pitch = (s16)(mathRnd(-0x2000, 0x2000) + (s32)obj->rot_y);
                        spark.speed = (f32)mathRnd(0x0A, 0x14) * spark_scale;
                        spark.scale = (f32)mathRnd(0x0C, 0x19) * spark_scale;
                        sparkAdd(&spark);
                    }
                }
            }
        } else {
            obj->off_flag_3A = 1;
            state->off_timer = (s16)mathRnd(JFG_SPOTLIGHT_OFF_MIN_TICKS, JFG_SPOTLIGHT_OFF_MAX_TICKS);
            if (obj_light != NULL) {
                changeLightIntensity(obj_light, 0);
            }
            if (track_light != NULL) {
                trackLightColour(
                    track_light,
                    (s32)state->color_r,
                    (s32)state->color_g,
                    (s32)state->color_b,
                    0
                );
            }
        }
    }

    if (track_light != NULL) {
        spotlightinit_step_1(obj_raw, state);
    }

    obj->ext_damage_88 = 0;
}

void teleportEffectInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgTeleportObj *obj = obj_raw;
    const JfgTeleportSetup *setup = setup_raw;
    JfgTeleportState *state = obj->state;
    u8 *tables_init = jfgTeleportTablesInitFlag();
    s16 wave_phase = 0;
    f32 scale_offset;
    s32 ring;

    if (*tables_init == 0U) {
        const JfgTeleportTexSpan *tex_spans = jfgTeleportTexSpanTable();
        JfgTeleportQuadCmd *quad_cmds = jfgTeleportQuadCmdTable();
        s32 band;

        for (band = 0; band < JFG_TELEPORT_BAND_COUNT; band++) {
            s16 t_top = tex_spans[band].t_top;
            s16 t_bot = tex_spans[band].t_bot;
            s16 u_hi = 0x7E0;
            s32 seg;

            for (seg = 0; seg < JFG_TELEPORT_SEG_COUNT; seg++) {
                JfgTeleportQuadCmd *quad = &quad_cmds[(band * JFG_TELEPORT_SEG_COUNT) + seg];
                u8 v_base = (u8)(seg * 2);
                u8 v_next = (u8)((v_base + 2U) & 0xFU);
                u8 v_odd = (u8)((v_base + 1U) & 0xFU);
                u8 v_odd_next = (u8)((v_base + 3U) & 0xFU);
                s16 u_lo = (s16)(u_hi - 0xFC);

                quad->tri0.cmd = 0x40U;
                quad->tri0.v0 = v_base;
                quad->tri0.v1 = v_next;
                quad->tri0.v2 = v_odd;
                quad->tri0.u0 = u_hi;
                quad->tri0.t0 = t_top;
                quad->tri0.u1 = u_lo;
                quad->tri0.t1 = t_top;
                quad->tri0.u2 = u_hi;
                quad->tri0.t2 = t_bot;

                quad->tri1.cmd = 0x40U;
                quad->tri1.v0 = v_next;
                quad->tri1.v1 = v_odd;
                quad->tri1.v2 = v_odd_next;
                quad->tri1.u0 = u_lo;
                quad->tri1.t0 = t_top;
                quad->tri1.u1 = u_hi;
                quad->tri1.t1 = t_bot;
                quad->tri1.u2 = u_lo;
                quad->tri1.t2 = t_bot;

                u_hi = u_lo;
            }
        }

        *tables_init = 1U;
    }

    state->half_height = (s16)(setup->height >> 1);
    state->base_scale = (obj->model_def->base_scale * (f32)setup->scale_x_pct) / 100.0f;
    state->flash_triggered = 0U;
    state->spin_factor = 0.5f;
    state->ring_y_scale = (obj->model_def->base_scale * (f32)setup->scale_y_pct) / 100.0f;

    scale_offset = gMod126_teleporteffectdraw_data_5;
    for (ring = 0; ring < JFG_TELEPORT_RING_COUNT; ring++) {
        JfgB12ObjLightDesc light_desc;

        state->ring_wave_phase[ring] = wave_phase;
        wave_phase = (s16)(wave_phase + 0x1000);

        state->ring_pitch[ring] = -0x4000;
        state->ring_yaw[ring] = 0;
        state->ring_pitch_speed[ring] = setup->ring_pitch_speed[ring];
        state->ring_yaw_speed[ring] = setup->ring_yaw_speed[ring];
        state->ring_alpha[ring] = 0U;
        state->ring_delay[ring] = setup->ring_delay[ring];
        state->drop_vel[ring] = 1.0f;
        state->ring_y[ring] = (f32)(s16)(obj->pos.y + (f32)setup->height);
        state->ring_xz_scale[ring] = state->base_scale - scale_offset;

        initColourCycle(&state->ring_cycles[ring], (s32)setup->cycle_table_id[ring]);

        memset(&light_desc, 0, sizeof(light_desc));
        light_desc.light_type = 1U;
        light_desc.flags_01 = 3;
        light_desc.mode_flags = 0x40U;
        light_desc.mode_arg = -1;
        light_desc.radius = 0x78;
        light_desc.inner_radius = 0x78;
        light_desc.color_rgba[3] = 0xFFU;
        light_desc.colour_cycle_id = -1;

        state->ring_lights[ring] = addObjectLight(0, &light_desc);
    }
}
