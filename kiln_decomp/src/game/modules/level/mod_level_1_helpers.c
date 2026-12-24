/* Hit-bridge runtime control, vertical surface push-out, and rider transform helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b05.h"

static void bridgePlayStrumSfx(
    JfgBridgeObject *obj,
    JfgBridgeState *bridge,
    u16 sfx_id,
    f32 pitch_scale
) {
    if (bridge->snd_handle != 0) {
        amSndStopXYZ(bridge->snd_handle);
    }

    jfgBridgePlaySfxXYZ(sfx_id, obj->pos, JFG_BRIDGE_SFX_FLAGS, &bridge->snd_handle);
    if (bridge->snd_handle != 0) {
        bridge->snd_pitch_vel *= pitch_scale;
        amSndSetPitchXYZ(
            jfgBridgeS32HandleToOpaque(bridge->snd_handle),
            jfgBridgeComputePitchByte(JFG_BRIDGE_PITCH_BASE - bridge->snd_pitch_vel)
        );
    }
}

void hitBridgeControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgBridgeObject *obj = obj_raw;
    Wave5ModsSmallJfgBridgeModelInst *model_inst = obj->model_slots[obj->model_slot_idx];
    JfgBridgeState *bridge = obj->bridge_state;
    Wave5ModsSmallJfgBridgeModelDef *model_def = model_inst->def;
    OpaquePtr col_data = model_inst->col_data;
    JfgBridgeHitState *hit_state = obj->hit_state;
    JfgBridgeContact *contacts = hit_state->contacts;
    s16 i;

    for (i = 0; i <= (s32)bridge->last_node_idx; i++) {
        bridge->nodes[i].prev_y = bridge->nodes[i].cur_y;
    }

    if ((bridge->state == JFG_BRIDGE_STATE_IDLE) && (hit_state->contact_count != 0U)) {
        f32 contact_x = contacts[0].local_pos.x;
        f32 first_x = bridge->nodes[0].x;
        f32 last_x = bridge->nodes[bridge->last_node_idx].x;

        if ((first_x < contact_x) && (contact_x < last_x) && (contacts[0].vel_y < 0.0f)) {
            bridge->state = JFG_BRIDGE_STATE_ASCENDING;
            bridge->phase_time = 0.0f;
            bridge->prev_sin = 0.0f;
            bridge->max_amp = 1.0f;
            bridge->freq = (JFG_BRIDGE_IMPULSE_SCALE / bridge->amplitude) * -contacts[0].vel_y;

            if ((s32)bridge->last_node_idx >= 2) {
                f32 impulse = JFG_BRIDGE_IMPULSE_SCALE * (-contacts[0].vel_y / (f32)delta_frames);
                s16 hit_seg = (s16)(s32)((contact_x - first_x) / (f32)bridge->seg_spacing);
                s16 seg;

                for (seg = 1; seg < (s32)bridge->last_node_idx; seg++) {
                    f32 dist = (f32)((s32)hit_seg - (s32)seg);
                    f32 pow_exp = dist;
                    JfgBridgeNode *node = &bridge->nodes[seg];

                    if (dist < 0.0f) {
                        pow_exp = -dist;
                    } else if (dist == 0.0f) {
                        pow_exp = 1.0f;
                    }

                    node->sag_offset = Powerf(gMod105_hitbridgeinit_data_3, (s32)pow_exp) * impulse;
                    node->osc_amp = (node->sag_offset * node->rest_sag) / bridge->stiffness;
                }
            }

            bridge->snd_pitch_vel = JFG_BRIDGE_PITCH_VEL_SCALE * bridge->freq;
            bridgePlayStrumSfx(obj, bridge, JFG_BRIDGE_SFX_STRUM_A, 1.0f);
        }
    }

    switch (bridge->state) {
        case JFG_BRIDGE_STATE_ASCENDING:
        case JFG_BRIDGE_STATE_DESCENDING: {
            f32 sin_val;
            s32 angle;
            s16 min_y;
            s16 max_y;
            s32 first_orig_x;
            s32 last_orig_x;
            s16 seg;

            if (bridge->max_amp == 0.0f) {
                bridge->state = JFG_BRIDGE_STATE_SETTLED;
                break;
            }

            model_inst->vtx_buf_idx = (s8)(model_inst->vtx_buf_idx ^ 1);
            model_inst->active_verts = model_inst->vtx_bufs[model_inst->vtx_buf_idx];

            bridge->max_amp = 0.0f;
            bridge->phase_time += (f32)delta_frames / JFG_BRIDGE_FRAME_RATE_HZ;
            angle = (s32)(((bridge->freq * bridge->phase_time) / gMod105_hitbridgeinit_data_4) *
                JFG_BRIDGE_ANGLE_FULL_TURN);
            sin_val = Sinf((u32)angle);

            for (seg = 1; seg < (s32)bridge->last_node_idx; seg++) {
                JfgBridgeNode *node = &bridge->nodes[seg];

                if ((sin_val >= 0.0f) && (bridge->state == JFG_BRIDGE_STATE_DESCENDING)) {
                    node->osc_amp *= Powerf(bridge->damping, delta_frames);
                }
                if (node->osc_amp < JFG_BRIDGE_MIN_OSC_AMP) {
                    node->osc_amp = 0.0f;
                }
                if (bridge->max_amp < node->osc_amp) {
                    bridge->max_amp = node->osc_amp;
                }

                node->disp = (node->osc_amp * sin_val) + node->rest_sag;
                node->cur_y = node->y - node->disp;
            }

            min_y = model_inst->min_y;
            max_y = model_inst->max_y;
            first_orig_x = bridge->nodes[0].orig_x;
            last_orig_x = bridge->nodes[bridge->last_node_idx].orig_x;

            for (i = 0; i < model_def->num_vertices; i++) {
                s16 vx = model_inst->active_verts[i].x;

                if (((s32)vx >= first_orig_x) && ((s32)vx <= last_orig_x)) {
                    s16 node_idx = (s16)(((s32)vx - first_orig_x) / (s32)bridge->seg_spacing);
                    s16 disp_y = (s16)(s32)bridge->nodes[node_idx].disp;
                    s16 new_y = (s16)(model_def->base_vertices[i].y - disp_y);

                    model_inst->active_verts[i].y = new_y;
                    if (new_y < min_y) {
                        min_y = new_y;
                    } else if (max_y < new_y) {
                        max_y = new_y;
                    }
                }
            }

            hit_state->world_bounds.min.y = ((f32)min_y * obj->scale) + obj->pos.y;
            hit_state->world_bounds.max.y = ((f32)max_y * obj->scale) + obj->pos.y;

            if (bridge->max_amp > JFG_BRIDGE_SND_AMP_THRESHOLD) {
                if ((sin_val >= 0.0f) && (bridge->prev_sin < 0.0f)) {
                    bridgePlayStrumSfx(
                        obj,
                        bridge,
                        JFG_BRIDGE_SFX_STRUM_A,
                        Powerf(bridge->damping, delta_frames)
                    );
                } else if ((sin_val < bridge->prev_sin) && (bridge->state == JFG_BRIDGE_STATE_ASCENDING)) {
                    bridgePlayStrumSfx(
                        obj,
                        bridge,
                        JFG_BRIDGE_SFX_STRUM_B,
                        Powerf(bridge->damping, delta_frames)
                    );
                }
            }

            if (sin_val <= bridge->prev_sin) {
                bridge->state = JFG_BRIDGE_STATE_DESCENDING;
            } else {
                bridge->state = JFG_BRIDGE_STATE_ASCENDING;
            }

            bridge->prev_sin = sin_val;
            hitbridgeinit_step_1(model_inst, model_def, col_data);
            break;
        }

        case JFG_BRIDGE_STATE_SETTLED:
            if (hit_state->contact_count == 0U) {
                bridge->state = JFG_BRIDGE_STATE_IDLE;
            }
            break;

        default:
            break;
    }
}

void hitBridgeMoveY(OpaquePtr obj_raw, f32 *world_x, f32 *world_y, f32 *world_z) {
    JfgBridgeObject *obj = obj_raw;
    JfgBridgeState *bridge = obj->bridge_state;
    JfgBridgeHitState *hit_state = obj->hit_state;
    f32 spacing = (f32)bridge->seg_spacing;
    f32 local_x = 0.0f;
    f32 local_y = 0.0f;
    f32 local_z = 0.0f;
    f32 first_x;

    mathMtxXFMF(
        &hit_state->inv_matrices[hit_state->active_mtx_idx],
        *world_x,
        *world_y,
        *world_z,
        &local_x,
        &local_y,
        &local_z
    );

    first_x = bridge->nodes[0].x;
    if ((first_x < local_x) && (local_x < bridge->nodes[bridge->last_node_idx].x)) {
        s32 seg_idx = (s32)((local_x - first_x) / spacing);
        JfgBridgeNode *node = &bridge->nodes[seg_idx];
        JfgBridgeNode *next_node = &bridge->nodes[seg_idx + 1];
        f32 frac = (local_x - node->x) / spacing;
        f32 prev_interp_y = node->prev_y + (frac * (next_node->prev_y - node->prev_y));
        f32 cur_interp_y = node->cur_y + (frac * (next_node->cur_y - node->cur_y));

        if ((prev_interp_y < local_y) && (bridge->state == JFG_BRIDGE_STATE_DESCENDING)) {
            local_y += (cur_interp_y - prev_interp_y) + JFG_BRIDGE_PUSH_CLEARANCE;
        } else if ((local_y < prev_interp_y) && (bridge->state == JFG_BRIDGE_STATE_ASCENDING)) {
            local_y += (cur_interp_y - prev_interp_y) - JFG_BRIDGE_PUSH_CLEARANCE;
        }
    }

    mathMtxXFMF(
        &hit_state->fwd_matrices[hit_state->active_mtx_idx],
        local_x,
        local_y,
        local_z,
        world_x,
        world_y,
        world_z
    );
}

void hitBridgeMoveWith(
    f32 obj_bits,
    f32 in_x_bits,
    f32 *in_y,
    BytePtr *in_z_raw,
    f32 *out_x,
    s32 out_y_raw,
    s32 out_z_raw
) {
    JfgBridgeObject *obj = jfgBridgeF32BitsToObj(obj_bits);
    f32 *in_x = jfgBridgeF32BitsToF32Ptr(in_x_bits);
    f32 *in_z = jfgBridgeBytePtrPtrToF32Ptr(in_z_raw);
    f32 *out_y = jfgBridgeS32ToF32Ptr(out_y_raw);
    f32 *out_z = jfgBridgeS32ToF32Ptr(out_z_raw);
    JfgBridgeState *bridge = obj->bridge_state;
    JfgBridgeHitState *hit_state = obj->hit_state;
    f32 spacing = (f32)bridge->seg_spacing;
    f32 first_x = bridge->nodes[0].x;
    f32 local_x = *in_x;

    if ((first_x < local_x) && (local_x < bridge->nodes[bridge->last_node_idx].x)) {
        s32 seg_idx = (s32)((local_x - first_x) / spacing);
        JfgBridgeNode *node = &bridge->nodes[seg_idx];
        JfgBridgeNode *next_node = &bridge->nodes[seg_idx + 1];
        f32 frac = (local_x - node->x) / spacing;
        f32 prev_interp_y = node->prev_y + (frac * (next_node->prev_y - node->prev_y));
        f32 cur_interp_y = node->cur_y + (frac * (next_node->cur_y - node->cur_y));

        *in_y += cur_interp_y - prev_interp_y;
    }

    mathMtxXFMF(
        &hit_state->fwd_matrices[hit_state->active_mtx_idx],
        *in_x,
        *in_y,
        *in_z,
        out_x,
        out_y,
        out_z
    );
}
