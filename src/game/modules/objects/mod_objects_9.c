/* Modphit triangle edge lookup and Mr. Hints NPC initialization. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b35.h"

s32 modphitinit_step_7(
    OpaquePtr hit_data_raw,
    OpaquePtr mesh_raw,
    s32 tri_idx,
    OpaquePtr edge_v0_raw,
    OpaquePtr edge_v1_raw
) {
    JfgModpHitData *hit_data = hit_data_raw;
    JfgModpHitMesh *mesh = mesh_raw;
    const JfgModpHitVertex *edge_v0 = edge_v0_raw;
    const JfgModpHitVertex *edge_v1 = edge_v1_raw;
    s16 num_groups = mesh->num_groups;
    s16 e0_x = edge_v0->x;
    s16 e0_y = edge_v0->y;
    s16 e0_z = edge_v0->z;
    s16 e1_x = edge_v1->x;
    s16 e1_y = edge_v1->y;
    s16 e1_z = edge_v1->z;
    s32 matched_edge = -1;
    s32 group_idx;

    if (num_groups <= 0) {
        return -1;
    }

    for (group_idx = 0; group_idx < (s32)num_groups; group_idx++) {
        JfgModpHitGroup *group = &mesh->groups[group_idx];

        if ((group->flags & JFG_MODPHIT_GROUP_SKIP_MASK) != 0) {
            continue;
        }
        if ((tri_idx >= (s32)group->tri_start) && (tri_idx < (s32)mesh->groups[group_idx + 1].tri_start)) {
            JfgModpHitTri *tri = &mesh->tris[tri_idx];
            s32 vtx_base = (s32)group->vtx_base;
            s32 edge_i;

            for (edge_i = 0; edge_i < JFG_MODPHIT_TRI_VERT_COUNT; edge_i++) {
                s32 next_i = (edge_i + 1 >= JFG_MODPHIT_TRI_VERT_COUNT) ? 0 : (edge_i + 1);
                JfgModpHitVertex *v_curr = &hit_data->vertices[(s32)tri->vert_indices[edge_i] + vtx_base];
                JfgModpHitVertex *v_next = &hit_data->vertices[(s32)tri->vert_indices[next_i] + vtx_base];

                if (((e0_x == v_curr->x) && (e0_y == v_curr->y) && (e0_z == v_curr->z) &&
                     (e1_x == v_next->x) && (e1_y == v_next->y) && (e1_z == v_next->z)) ||
                    ((e0_x == v_next->x) && (e0_y == v_next->y) && (e0_z == v_next->z) &&
                     (e1_x == v_curr->x) && (e1_y == v_curr->y) && (e1_z == v_curr->z))) {
                    matched_edge = edge_i;
                    break;
                }
            }
        }
    }

    return matched_edge;
}

void mrhintsInit(s16 *obj_raw, OpaquePtr params_raw) {
    JfgMrhintsObj *obj = jfgMrhintsObjFromS16(obj_raw);
    const JfgMrhintsInitParams *params = params_raw;
    JfgMrhintsState *state = jfgMrhintsObjState(obj);
    JfgMrhintsModelDef *model_def = obj->model_def;
    const JfgMrhintsTypeCfg *type_cfg = jfgMrhintsTypeTable();
    JfgMrhintsAnimEntry *anims;
    JfgMrhintsModelInst *model_inst;
    JfgMrhintsModelData *model_data;
    f32 wander_radius;

    state->target_yaw = obj->rot_x;
    state->home_x = (f32)params->home_x;
    state->home_y = (f32)params->home_y;
    state->home_z = (f32)params->home_z;
    wander_radius = (f32)params->wander_radius;
    state->wander_radius = wander_radius;
    state->wander_radius_sq = wander_radius * wander_radius * gMod032_mrhintsinit_data_30;
    state->talk_radius = (f32)params->talk_radius;
    state->talk_max_dy = (f32)((s32)params->talk_max_dy_half * 2);
    state->wait_timer = 0;
    state->cur_speed = 0.0f;
    state->talk_min_dy = (f32)((s32)params->talk_min_dy_half * 2);
    state->text_id = params->text_id;

    obj->rot_x = params->yaw;
    obj->scale = model_def->base_scale * (f32)params->scale_byte * gMod032_mrhintsinit_data_31;

    while ((type_cfg->model_id >= 0) && (type_cfg->model_id != params->model_id)) {
        type_cfg++;
    }

    obj->rot_x = (s16)(obj->rot_x + type_cfg->yaw_offset);
    state->mode = (params->wander_radius != 0)
        ? (u8)JFG_MRHINTS_MODE_IDLE
        : (u8)JFG_MRHINTS_MODE_WAIT_TALK;

    anims = type_cfg->anims;
    state->target_speed = anims[state->mode].target_speed;
    state->alerted = 0U;
    state->talk_count = 0U;
    state->return_home = 0U;
    state->return_timer = 0U;
    state->next_mode = state->mode;
    state->hint_bit = params->hint_bit;

    objAnimSetMove(obj, (s8)anims[state->mode].anim_id, 0.0f);

    hitInitObjectHit(
        jfgMrhintsObjAsF32Ptr(obj),
        JFG_MRHINTS_HIT_HEALTH,
        (s8)model_def->hit_shape,
        1,
        model_def->hit_x,
        model_def->hit_y,
        model_def->hit_z,
        model_def->hit_radius,
        model_def->hit_height,
        -1.0f,
        1.0f,
        JFG_MRHINTS_HIT_FLAGS
    );

    model_inst = obj->model_insts[0];
    model_data = model_inst->model_data;
    state->hint_unread = mrhintsinit_step_1(state);
    obj->hint_active = mrhintsinit_step_3(state);

    if (model_data->has_bones > 0) {
        modGenAnimMatrices(jfgMrhintsModelInstAsBytes(model_inst), model_data, obj, 1.0f, 0.0f);
        model_inst->dirty = 0;
    }

    gMod032_mrhintsinit_data_29 = NULL;
}
