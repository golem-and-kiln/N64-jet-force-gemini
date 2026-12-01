/* Level object initializers for spline camera nodes, static hitboxes, camera overrides, AI points, squadrons, and AI junctions. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b07.h"

void splinecamnodeInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 unused_flag) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07SplineCamNodeSetup *setup = setup_raw;
    JfgB07SplineCamNodeState *node = obj->state_ptr;

    (void)unused_flag;

    node->spline_id_00 = setup->spline_id_0A;
    node->node_idx_01 = setup->node_idx_0B;
    node->speed_04 = (f32)setup->speed_24;
    node->duration_02 = (s16)((u32)setup->duration_0C << 2);

    node->ch0_val_2C = setup->ch0_val_0F;
    node->ch0_flag_d_2D = (s8)(setup->flags_0D & 1U);
    node->ch0_flag_e_2E = (s8)(setup->flags_0E & 1U);

    node->ch1_val_38 = setup->ch1_val_12;
    node->ch1_flag_d_39 = (s8)(setup->flags_0D & 2U);
    node->ch1_flag_e_3A = (s8)(setup->flags_0E & 2U);

    node->ch2_val_44 = setup->ch2_val_15;
    node->ch2_flag_d_45 = (s8)(setup->flags_0D & 4U);
    node->ch2_flag_e_46 = (s8)(setup->flags_0E & 4U);

    node->pos_08.x = (f32)setup->pos_x_04;
    node->pos_08.y = (f32)setup->pos_y_06;
    node->pos_08.z = (f32)setup->pos_z_08;

    node->target_14.x = (f32)setup->target_x_18;
    node->target_14.y = (f32)setup->target_y_1A;
    node->target_14.z = (f32)setup->target_z_1C;

    node->values_20.x = (f32)setup->val_1E;
    node->values_20.y = (f32)setup->val_20;
    node->values_20.z = (f32)setup->val_22;

    splinecamMakeSpline((s32)node->spline_id_00);
}

OpaquePtr hitstaticInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07HitStaticSetup *setup = setup_raw;
    JfgB07ObjDef *obj_def = obj->def_ptr_40;
    JfgB07ModelInst *inst;
    f32 scale_byte;
    f32 scale_factor;
    f32 max_abs_bound;
    s32 bound_idx;

    scale_byte = (f32)setup->scale_0B;
    if (scale_byte < JFG_B07_MIN_SCALE_BYTE) {
        scale_byte = JFG_B07_MIN_SCALE_BYTE;
    }

    scale_factor = scale_byte * JFG_B07_SCALE_INV;
    obj->scale = obj_def->base_scale_00 * scale_factor;
    if (obj->extra_scale_50 != NULL) {
        *obj->extra_scale_50 = obj_def->extra_scale_54 * scale_factor;
    }

    obj->subpart_idx_3A = setup->subpart_0A;
    obj->rot_x = (s16)((u32)setup->rot_x_0C << 8);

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

    if ((s8)obj->subpart_idx_3A >= obj->def_ptr_40->model_count_1F) {
        obj->subpart_idx_3A = 0U;
    }

    inst = obj->model_insts[obj->subpart_idx_3A];
    max_abs_bound = 0.0f;
    for (bound_idx = 0; bound_idx < JFG_B07_MODEL_BOUND_COUNT; bound_idx++) {
        f32 val = (f32)inst->bounds_8C[bound_idx];
        f32 abs_val = (val < 0.0f) ? -val : val;

        if (max_abs_bound < abs_val) {
            max_abs_bound = abs_val;
        }
    }

    obj->radius_34 = obj->scale * max_abs_bound;
    return &inst->bounds_8C[JFG_B07_MODEL_BOUND_COUNT - 1];
}

void overrideCInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 skip_register) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07OverrideCamSetup *setup = setup_raw;
    JfgB07OverrideCamState *cam = obj->state_ptr;

    cam->param_00 = (f32)setup->param_0A;
    cam->max_y_a_04 = (f32)(setup->base_y_06 + setup->range_y_a_1A);
    cam->min_y_a_08 = (f32)(setup->base_y_06 - setup->range_y_a_1A);
    cam->param_0C = (f32)setup->param_0C;
    cam->max_y_b_10 = (f32)(setup->base_y_06 + setup->range_y_b_1C);
    cam->min_y_b_14 = (f32)(setup->base_y_06 - setup->range_y_b_1C);
    cam->param_18 = (s32)setup->param_0E;
    cam->look_x_1C = (f32)setup->look_x_10;
    cam->look_y_20 = (f32)setup->look_y_12;
    cam->world_pos_24.x = obj->pos.x + (f32)setup->off_x_14;
    cam->world_pos_24.y = obj->pos.y + (f32)setup->off_y_16;
    cam->world_pos_24.z = obj->pos.z + (f32)setup->off_z_18;

    if (skip_register == 0) {
        jfgB07CameraAddOverrideObject(obj_raw);
    }
}

void AIPointInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    const JfgB07AIPointSetup *setup = setup_raw;
    JfgB07AIPointState *point = obj->state_ptr;

    point->param_00 = setup->param_0A;
    point->param_01 = setup->param_0B;
    point->param_02 = setup->param_0C;
    point->param_03 = setup->param_0D;
    point->param_04 = setup->param_0E;
    point->param_05 = 0;
    point->param_06 = setup->param_0F;
    point->param_08 = setup->param_10;
    point->param_09 = setup->param_11;
    point->param_0A = setup->param_12;
}

OpaquePtr exitinit_step_1(OpaquePtr obj_raw) {
    JfgB07Obj *obj = obj_raw;
    s32 count = 0;
    JfgB07Obj **squads = jfgB07GetSquadronList(&count);
    JfgB07Obj *closest = NULL;
    f32 min_dist_sq = gMod136_exitinit_data_6;

    while (count > 0) {
        JfgB07Obj *cand;
        JfgB07SquadronState *cand_state;

        count -= 1;
        cand = squads[count];
        cand_state = cand->state_ptr;
        if ((cand != obj) && (((u32)cand_state->behavior_flags_1A >> 4) != JFG_SQUAD_TYPE_SKIP_EXIT)) {
            f32 dist_sq = GetRangeSquared(
                cand->pos.x,
                cand->pos.y,
                cand->pos.z,
                obj->pos.x,
                obj->pos.y,
                obj->pos.z
            );

            if (dist_sq < min_dist_sq) {
                min_dist_sq = dist_sq;
                closest = cand;
            }
        }
    }

    return closest;
}

void SquadronInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    JfgB07SquadronSetup *setup = setup_raw;
    JfgB07SquadronState *squad = obj->state_ptr;

    squad->squad_id_64 = setup->squad_id_2D;
    if (((u32)squad->behavior_flags_1A >> 4) == JFG_SQUAD_TYPE_SKIP_EXIT) {
        if (squad->partner_squad_5C == NULL) {
            squad->partner_squad_5C = exitinit_step_1(obj_raw);
        }
        setup->group_id_0B = 0U;
    }

    squad->subtype_2C = setup->subtype_36;
    squad->group_id_01 = setup->group_id_0B;
    squad->param_03 = setup->param_0C;
    squad->param_04 = setup->param_0D;
    squad->param_05 = setup->param_0E;
    squad->param_06 = setup->param_0F;
    squad->param_07 = setup->param_10;
    squad->param_08 = setup->param_11;
    squad->param_09 = setup->param_12;
    squad->param_0A = setup->param_13;
    squad->param_0B = setup->param_14;
    squad->param_02 = setup->param_15;
    squad->param_0C = setup->param_16;
    squad->param_0D = setup->param_17;
    squad->param_0E = setup->param_18;
    squad->param_0F = setup->param_19;
    squad->param_10 = setup->param_1A;
    squad->param_11 = setup->param_1B;
    squad->param_12 = setup->param_1C;
    squad->param_13 = setup->param_1D;
    squad->param_14 = setup->param_1E;
    squad->param_15 = setup->param_1F;
    squad->param_16 = setup->param_20;
    squad->param_17 = setup->param_21;
    squad->param_18 = setup->param_22;
    squad->param_19 = setup->param_23;

    squad->behavior_flags_1A = (u8)((((u32)setup->param_29 << 4) & 0xF0U) | (setup->param_24 & 0x0FU));
    squad->param_1B = setup->param_25;
    squad->param_1C = setup->param_26;
    squad->param_1D = setup->param_27;
    squad->param_1E = setup->param_28;
    squad->param_76 = setup->param_35;
    squad->param_1F = setup->param_2E;
    squad->param_20 = setup->param_2F;
    squad->param_21 = setup->param_30;
    squad->param_22 = setup->param_32;
    squad->param_23 = setup->param_33;
    squad->param_2A = (s16)((u32)setup->param_34 << 8);
    squad->param_24 = setup->param_38;
    squad->param_25 = setup->param_39;
    squad->flags_28 = (s16)(setup->flags_3A & 0xFFF7U);
    squad->param_26 = setup->param_3C;
    squad->param_27 = setup->param_3D;

    squad->sub_flags_34 = (u8)(setup->squad_flags_0A & 0x03U);
    squad->param_60 = setup->param_2A;
    squad->behaviour_33 = 0;
    squad->param_35 = 0;
    squad->turn_steps_2E = 1;
    squad->param_37 = 0;
    squad->param_38 = 1;
    squad->param_39 = 1;
    squad->param_3A = 0;
    squad->param_3C = 0;
    squad->param_54 = 0;
    squad->param_61 = setup->param_2B;

    squad->home_pos_48 = obj->pos;
    squad->start_x_66 = 0;
    squad->start_y_68 = 0;
    squad->start_z_6A = 0;
    squad->lerp_t_6C = 1.0f;
    squad->lerp_step_70 = 0.0f;

    squad->param_7B = setup->param_3E;
    squad->param_74 = 0;
    squad->param_62 = setup->param_2C;
    squad->param_77 = -1;
    squad->param_36 = 0;
    squad->param_78 = -1;
    squad->door_id_75 = setup->door_id_31;
    squad->param_7A = setup->param_3F;

    squad->target_x_40 = (s16)(s32)obj->pos.x;
    squad->target_y_42 = (s16)(s32)obj->pos.y;
    squad->param_65 = 0;
    squad->target_z_44 = (s16)(s32)obj->pos.z;
    squad->param_92 = setup->param_40;

    if (squad->parent_obj_58 == NULL) {
        squad->count_63 = 0;
        squad->active_level_00 = 0;
    }

    obj->rot_x = (s16)(JFG_SQUAD_BASE_ROT_X - ((s32)squad->param_1B << 8));

    if ((squad->behavior_flags_1A & 0x0FU) == JFG_SQUAD_SUBTYPE_PATROL) {
        s16 node_idx = jfgB07GetClosestPatrolNode(obj->pos.x, obj->pos.y, obj->pos.z, 0);
        const JfgB07PatrolNode *node = jfgB07GetPatrolNode(node_idx);

        if ((node != NULL) && ((node->flags_17 >> 6) != 0U)) {
            squad->behaviour_33 = JFG_SQUAD_BEHAVIOUR_PATROL_ALT;
        }
    }
}

void AIJunctionInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB07Obj *obj = obj_raw;
    JfgB07AIJunctionSetup *setup = setup_raw;
    JfgB07AIJunctionState *junction = obj->state_ptr;
    s32 start_idx = 0;
    s32 end_idx = 0;
    JfgB07Obj **objs = jfgB07GetObjList(&start_idx, &end_idx);

    if ((junction == NULL) || (setup == NULL)) {
        return;
    }

    junction->flags_10 &= 0xFEU;
    if (setup->link_tag_0A != 0U) {
        junction->link_tag_11 = setup->link_tag_0A;
        return;
    }

    {
        u8 tag = 0U;
        s32 collision;

        do {
            s32 idx;

            tag = (u8)(tag + 1U);
            collision = 0;
            for (idx = start_idx; idx < end_idx; idx++) {
                JfgB07Obj *other = objs[idx];

                if ((other->obj_type == JFG_OBJ_TYPE_AI_JUNCTION) && (other != obj)) {
                    JfgB07AIJunctionState *other_state = other->state_ptr;

                    if (tag == other_state->link_tag_11) {
                        collision = 1;
                        break;
                    }
                }
            }
        } while (collision != 0);

        setup->link_tag_0A = tag;
        junction->link_tag_11 = tag;
    }
}
