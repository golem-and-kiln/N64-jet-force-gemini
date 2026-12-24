/* Hit-bridge initialization: sets up bridge segment nodes, vertex spacing, and resting sag profile. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b05.h"

void hitBridgeInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgBridgeObject *obj = obj_raw;
    const JfgBridgeSetup *setup = setup_raw;
    Wave5ModsSmallJfgBridgeModelInst *model_inst;
    JfgBridgeState *bridge;
    Wave5ModsSmallJfgBridgeModelDef *model_def;
    JfgBridgeVertex10 *vtx_buf0;
    JfgBridgeVertex10 *vtx_buf1;
    s16 max_x = 0;
    s16 min_y;
    s32 first_orig_x;
    s32 last_orig_x;
    s32 shifted_end_x;
    f32 start_x_f;
    f32 end_x_f;
    f32 mid_x;
    f32 weight;
    s16 i;

    obj->scale = obj->type_def->base_scale * ((f32)setup->scale_param * JFG_BRIDGE_SCALE_NORM);
    obj->rot_y = 0;
    obj->rot_x = (s16)((u32)setup->rot_x_param << 8);
    obj->rot_z = 0;

    jfgBridgeHitInitObjectHit(
        obj,
        JFG_BRIDGE_HIT_HEALTH,
        0,
        JFG_BRIDGE_HIT_GROUP,
        0,
        0,
        0,
        JFG_BRIDGE_HIT_RADIUS_XZ,
        JFG_BRIDGE_HIT_RADIUS_Y,
        JFG_BRIDGE_HIT_MASS,
        JFG_BRIDGE_HIT_IMPULSE_SCALE,
        JFG_BRIDGE_HIT_FLAGS
    );

    model_inst = obj->model_slots[obj->model_slot_idx];
    bridge = obj->bridge_state;
    model_def = model_inst->def;

    bridge->last_node_idx = (u8)(model_def->num_joints - 1U);
    bridge->amplitude = (f32)setup->amplitude_param;
    bridge->damping = (f32)setup->damping_param * gMod105_hitbridgeinit_data_1;
    bridge->state = JFG_BRIDGE_STATE_IDLE;
    bridge->sag_step = (bridge->amplitude * gMod105_hitbridgeinit_data_2) / (f32)bridge->last_node_idx;
    bridge->stiffness = (f32)setup->stiffness_param;
    bridge->snd_handle = 0;
    bridge->nodes = bridge->node_storage;
    bridge->seg_spacing = (s16)setup->seg_spacing;

    for (i = 0; i < (s32)model_def->num_joints; i++) {
        u16 vtx_idx = model_def->joints[i].vtx_idx;
        const JfgBridgeVertex10 *src_vtx = &model_def->base_vertices[vtx_idx];
        JfgBridgeNode *node = &bridge->nodes[i];

        node->orig_x = (s32)src_vtx->x;
        node->x = (f32)src_vtx->x;
        node->y = (f32)src_vtx->y;
        node->z = (f32)src_vtx->z;
    }

    vtx_buf0 = model_inst->vtx_bufs[0];
    vtx_buf1 = model_inst->vtx_bufs[1];
    first_orig_x = bridge->nodes[0].orig_x;
    last_orig_x = bridge->nodes[bridge->last_node_idx].orig_x;
    shifted_end_x = ((s32)bridge->seg_spacing * (s32)bridge->last_node_idx) + first_orig_x;

    /* Shift vertices beyond the last joint to match the stretched bridge length. */
    for (i = 0; i < model_def->num_vertices; i++) {
        s16 vx = model_def->base_vertices[i].x;

        if (last_orig_x < (s32)vx) {
            s16 new_x = (s16)(((s32)vx - last_orig_x) + shifted_end_x);

            vtx_buf0[i].x = new_x;
            vtx_buf1[i].x = new_x;
            if (max_x < vtx_buf0[i].x) {
                max_x = vtx_buf0[i].x;
            }
        }
    }

    /* Evenly space bridge joints along X and snap matching vertices to each joint. */
    for (i = 1; i <= (s32)bridge->last_node_idx; i++) {
        s16 seg_x = (s16)(((s32)bridge->seg_spacing * (s32)i) + first_orig_x);
        s32 prev_orig_x = bridge->nodes[i].orig_x;
        s16 v;

        for (v = 0; v < model_def->num_vertices; v++) {
            if ((s32)model_def->base_vertices[v].x == prev_orig_x) {
                vtx_buf0[v].x = seg_x;
                vtx_buf1[v].x = seg_x;
            }
        }

        bridge->nodes[i].orig_x = (s32)seg_x;
        bridge->nodes[i].x = (f32)seg_x;
    }

    /* Compute symmetrical resting sag from both ends toward the bridge midpoint. */
    start_x_f = bridge->nodes[0].x;
    end_x_f = bridge->nodes[bridge->last_node_idx].x;
    mid_x = ((end_x_f - start_x_f) * JFG_BRIDGE_HALF) + start_x_f;
    weight = (f32)bridge->last_node_idx;

    if (bridge->nodes[1].x < mid_x) {
        s16 seg = 1;

        do {
            bridge->nodes[seg].sag_offset = bridge->sag_step * weight;
            bridge->nodes[seg].rest_sag =
                (bridge->nodes[seg].sag_offset / bridge->stiffness) + bridge->nodes[seg - 1].rest_sag;
            weight -= JFG_BRIDGE_SAG_WEIGHT_STEP;
            seg++;
        } while (bridge->nodes[seg].x < mid_x);
        weight = (f32)bridge->last_node_idx;
    }

    {
        s16 seg = (s16)((s32)bridge->last_node_idx - 1);

        if (mid_x <= bridge->nodes[seg].x) {
            do {
                bridge->nodes[seg].sag_offset = bridge->sag_step * weight;
                bridge->nodes[seg].rest_sag =
                    (bridge->nodes[seg].sag_offset / bridge->stiffness) + bridge->nodes[seg + 1].rest_sag;
                weight -= JFG_BRIDGE_SAG_WEIGHT_STEP;
                seg--;
            } while (mid_x <= bridge->nodes[seg].x);
        }
    }

    for (i = 0; i <= (s32)bridge->last_node_idx; i++) {
        bridge->nodes[i].cur_y = bridge->nodes[i].y - bridge->nodes[i].rest_sag;
        bridge->nodes[i].prev_y = bridge->nodes[i].cur_y;
    }

    min_y = model_inst->min_y;
    first_orig_x = bridge->nodes[0].orig_x;
    last_orig_x = bridge->nodes[bridge->last_node_idx].orig_x;

    for (i = 0; i < model_def->num_vertices; i++) {
        s16 vx = vtx_buf0[i].x;

        if (((s32)vx >= first_orig_x) && ((s32)vx <= last_orig_x)) {
            s16 node_idx = (s16)(((s32)vx - first_orig_x) / (s32)bridge->seg_spacing);
            s16 sag_y = (s16)(s32)bridge->nodes[node_idx].rest_sag;
            s16 new_y = (s16)(model_def->base_vertices[i].y - sag_y);

            vtx_buf0[i].y = new_y;
            vtx_buf1[i].y = new_y;
            if (new_y < min_y) {
                min_y = new_y;
            }
        }
    }

    model_inst->active_verts = vtx_buf0;
    model_inst->min_y = min_y;
    model_inst->max_x = max_x;
    obj->max_x_scaled = (f32)max_x * obj->scale;
}
