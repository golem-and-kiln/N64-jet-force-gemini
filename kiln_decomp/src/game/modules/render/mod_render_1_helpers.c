/* Updates shrink-beam length, flicker, lighting, trigger events, and dual-ribbon vertex geometry. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b08.h"

void shrinkbeamControl(OpaquePtr obj_raw, s32 update_rate) {
    JfgShrinkBeamObj *obj = obj_raw;
    JfgShrinkBeamState *state = obj->state;
    JfgBeamColorCycle *cycle;
    JfgBeamDynamicLight *light;
    Mtx44 xfm_mtx;
    JfgBeamRayHit ray_hit;
    Vec2f ring_offsets[JFG_BEAM_SEG_COUNT];
    const f32 *radii;
    f32 max_width;
    f32 min_pulse;
    f32 beam_dist;
    f32 length_ratio;
    s16 step_angle;
    s16 step_z;
    s16 scroll;
    s32 hit;
    s32 i;
    s32 layer;
    s32 seg;

    if (state->active != 0U) {
        if (state->firing == 0U) {
            cycle = (obj->color_cycle_slot != NULL) ? *obj->color_cycle_slot : NULL;
            if (cycle != NULL) {
                cycle->alpha = 0x80U;
            }
            state->alpha = 0xFFU;
        }

        if (update_rate > 0) {
            s32 rem = update_rate & 3;
            s32 tick = 0;

            for (tick = 0; tick < rem; tick++) {
                state->width_scale *= gMod028_shrinkbeamsoundupdate_data_5;
                state->length = (s16)(state->length + (((s32)state->max_length - (s32)state->length) / 4));
            }
            for (; tick < update_rate; tick += 4) {
                s32 k;
                for (k = 0; k < 4; k++) {
                    state->width_scale *= gMod028_shrinkbeamsoundupdate_data_6;
                    state->length = (s16)(state->length + (((s32)state->max_length - (s32)state->length) / 4));
                }
            }
        }

        max_width = JFG_BEAM_MAX_WIDTH;
        if (state->width_scale > max_width) {
            state->width_scale = max_width;
        }
        state->firing = 1U;
        min_pulse = gMod028_shrinkbeamsoundupdate_data_7;
    } else {
        if ((state->mode_flag == 1U) ||
            ((state->length <= 0) && (state->width_scale <= gMod028_shrinkbeamsoundupdate_data_8))) {
            state->firing = 0U;
            light = (obj->light_slot != NULL) ? *obj->light_slot : NULL;
            if (light != NULL) {
                turnLightOff(light);
            }
            cycle = (obj->color_cycle_slot != NULL) ? *obj->color_cycle_slot : NULL;
            if (cycle != NULL) {
                cycle->alpha = 0U;
            }
            state->end_pos = obj->pos;
            return;
        }

        min_pulse = gMod028_shrinkbeamsoundupdate_data_9;
        if (update_rate > 0) {
            s32 rem = update_rate & 3;
            s32 tick = 0;

            for (tick = 0; tick < rem; tick++) {
                state->width_scale *= gMod028_shrinkbeamsoundupdate_data_10;
                state->length = (s16)(((s32)state->length * 9) / 10);
            }
            for (; tick < update_rate; tick += 4) {
                s32 k;
                for (k = 0; k < 4; k++) {
                    state->width_scale *= gMod028_shrinkbeamsoundupdate_data_11;
                    state->length = (s16)(((s32)state->length * 9) / 10);
                }
            }
        }

        if (state->width_scale < min_pulse) {
            state->width_scale = min_pulse;
        }
        if (state->length < JFG_BEAM_LEN_STOP_THRESHOLD) {
            state->length = 0;
            if (min_pulse == state->width_scale) {
                state->end_pos = obj->pos;
                return;
            }
        }
        max_width = JFG_BEAM_MAX_WIDTH;
        state->firing = 0U;
    }

    if ((state->flicker_timer == 0U) &&
        ((state->max_length - JFG_BEAM_LEN_STOP_THRESHOLD) < state->length) &&
        (mathRnd(0, 2) == 0)) {
        state->rand_scale = ((f32)mathRnd(0, 1000) / 1000.0f) + gMod028_shrinkbeamsoundupdate_data_12;
        state->wave_phase = (s16)mathRnd(0, 0xFFFF);
        state->flicker_timer = (u8)mathRnd(4, 6);
    } else {
        state->wave_phase = (s16)((s32)state->wave_phase + (update_rate << 8));
        if ((s32)state->flicker_timer < update_rate) {
            state->flicker_timer = 0U;
        } else {
            state->flicker_timer = (u8)((s32)state->flicker_timer - update_rate);
        }
    }

    if (max_width == state->width_scale) {
        f32 vel = state->pulse_vel;

        state->pulse_scale += vel * (f32)update_rate;
        if (state->pulse_scale > JFG_BEAM_PULSE_UPPER) {
            state->pulse_scale = max_width - state->pulse_scale;
            state->pulse_vel = -vel;
        } else if (state->pulse_scale < gMod028_shrinkbeamsoundupdate_data_13) {
            state->pulse_scale = min_pulse - state->pulse_scale;
            state->pulse_vel = -vel;
        }
    } else {
        state->pulse_scale *= gMod028_shrinkbeamsoundupdate_data_15;
        if (state->pulse_scale < gMod028_shrinkbeamsoundupdate_data_14) {
            state->pulse_scale = gMod028_shrinkbeamsoundupdate_data_14;
        }
    }

    if (state->alpha >= JFG_BEAM_ALPHA_FADE_THRESHOLD) {
        state->alpha = (u8)((s32)state->alpha - (update_rate * 2));
    }

    cycle = (obj->color_cycle_slot != NULL) ? *obj->color_cycle_slot : NULL;
    if ((cycle != NULL) && (cycle->alpha != 0U)) {
        if (cycle->alpha >= JFG_BEAM_ALPHA_FADE_THRESHOLD) {
            obj->trigger_state = JFG_BEAM_TRIG_FIRING;
            partUpdateTriggers(obj, 8);
        }
        if (update_rate > 0) {
            s32 tick;
            for (tick = 0; tick < update_rate; tick++) {
                cycle->alpha = (u8)(((s32)cycle->alpha * 9) / 10);
            }
        }
        if (cycle->alpha < JFG_BEAM_LEN_STOP_THRESHOLD) {
            cycle->alpha = 0U;
        }
    }

    if (state->length == 0) {
        return;
    }

    light = (obj->light_slot != NULL) ? *obj->light_slot : NULL;
    if (light != NULL) {
        turnLightOn(light);
        light = *obj->light_slot;
    }
    {
        s32 intensity = (((s32)state->length * 0xFF) / (s32)state->max_length) & 0xFF;

        if (light != NULL) {
            changeLightIntensity(light, intensity);
            (*obj->light_slot)->radius = (f32)((-((s32)state->length * 3)) / 4);
        }
    }

    scroll = (s16)(update_rate << 5);
    for (i = 0; i < JFG_BEAM_TRI_COUNT; i++) {
        JfgBeamTri *tri = &state->tris[i];

        tri->t0 = (s16)(tri->t0 - scroll);
        tri->t1 = (s16)(tri->t1 - scroll);
        tri->t2 = (s16)(tri->t2 - scroll);
        if ((i + 1) < JFG_BEAM_TRI_COUNT) {
            JfgBeamTri *next_tri = &state->tris[i + 1];

            if (next_tri->t0 < JFG_BEAM_TEX_T_MIN) {
                next_tri->t0 = (s16)(next_tri->t0 + JFG_BEAM_TEX_T_WRAP);
                next_tri->t1 = (s16)(next_tri->t1 + JFG_BEAM_TEX_T_WRAP);
                next_tri->t2 = (s16)(next_tri->t2 + JFG_BEAM_TEX_T_WRAP);
            }
        }
    }

    jfgShrinkbeamBuildTransform(obj, &xfm_mtx);
    mathMtxXFMF(
        &xfm_mtx,
        0.0f,
        0.0f,
        (f32)(-(s32)state->length),
        &state->end_pos.x,
        &state->end_pos.y,
        &state->end_pos.z
    );

    hit = jfgShrinkbeamRaycast(obj, &state->end_pos, &ray_hit);
    if (hit != 0) {
        Vec3f delta;

        state->end_pos = ray_hit.hit_pos;
        delta.x = state->end_pos.x - obj->pos.x;
        delta.y = state->end_pos.y - obj->pos.y;
        delta.z = state->end_pos.z - obj->pos.z;
        beam_dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
    } else {
        beam_dist = (f32)state->length;
    }

    step_angle = (state->mode_flag == 0U) ? JFG_BEAM_STEP_ANGLE_NORMAL : JFG_BEAM_STEP_ANGLE_ALT;
    step_z = (s16)(s32)(-beam_dist / 8.0f);
    radii = jfgGetShrinkbeamRadii();
    length_ratio = (f32)state->length / (f32)state->max_length;

    for (layer = 0; layer < JFG_BEAM_LAYER_COUNT; layer++) {
        s16 angle_xy = state->ring_angles[layer];
        s16 wave_angle = 0;
        s16 cur_z = 0;
        JfgBeamVtx *horiz_vtx = state->verts.layers[layer].horiz;
        JfgBeamVtx *vert_vtx = state->verts.layers[layer].vert;

        state->ring_angles[layer] = (s16)(angle_xy + (s16)(update_rate * (s32)state->ring_speeds[layer]));

        for (seg = 0; seg < JFG_BEAM_SEG_COUNT; seg++) {
            f32 amp = Sinf((u32)(s32)wave_angle) * JFG_BEAM_WAVE_AMP_SCALE * length_ratio;
            f32 off_x = Sinf((u32)(s32)angle_xy) * amp;
            f32 off_y = Cosf((s32)angle_xy) * amp;
            f32 half_w = JFG_BEAM_RIBBON_HALF_WIDTH * (radii[seg] * length_ratio);
            f32 base_x;
            f32 base_y;

            wave_angle = (s16)(wave_angle + step_angle);
            if (layer == 0) {
                ring_offsets[seg].x = off_x;
                ring_offsets[seg].y = off_y;
                off_x = 0.0f;
                off_y = 0.0f;
            }

            base_x = ring_offsets[seg].x;
            base_y = ring_offsets[seg].y;

            horiz_vtx[0].x = (s16)(s32)((off_x - half_w) + base_x);
            horiz_vtx[0].y = (s16)(s32)(off_y + base_y);
            horiz_vtx[0].z = cur_z;
            horiz_vtx[1].x = (s16)(s32)((off_x + half_w) + base_x);
            horiz_vtx[1].y = (s16)(s32)(off_y + base_y);
            horiz_vtx[1].z = cur_z;
            horiz_vtx += 2;

            vert_vtx[0].x = (s16)(s32)(off_x + base_x);
            vert_vtx[0].y = (s16)(s32)((off_y - half_w) + base_y);
            vert_vtx[0].z = cur_z;
            vert_vtx[1].x = (s16)(s32)(off_x + base_x);
            vert_vtx[1].y = (s16)(s32)((off_y + half_w) + base_y);
            vert_vtx[1].z = cur_z;
            vert_vtx += 2;

            cur_z = (s16)(cur_z + step_z);
            angle_xy = (s16)(angle_xy + state->ring_step_angles[layer]);
        }
    }

    if (hit != 0) {
        Vec3f saved_pos = obj->pos;

        obj->pos = state->end_pos;
        obj->trigger_state = JFG_BEAM_TRIG_IMPACT;
        partUpdateTriggers(obj, update_rate);
        obj->pos = saved_pos;
    }

    if (obj->obj_def != NULL) {
        obj->obj_def->damage = (s16)((s32)state->damage * update_rate);
    }
}
