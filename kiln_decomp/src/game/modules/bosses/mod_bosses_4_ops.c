/* Mizar boss initialization, instance cleanup, and module exit audio teardown. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b08.h"

static void mizarInitJointSlot(JfgMizarJointSlot *slot, s16 param, f32 default_val) {
    s32 i;

    for (i = 0; i < 6; i += 1) {
        slot->rot_00[i] = 0;
    }
    slot->scale_0C = 1.0f;
    slot->param_10 = param;
    slot->joint_active_12 = 0;
    slot->active_13 = 0;
    slot->vec_14[0] = default_val;
    slot->vec_14[1] = default_val;
    slot->vec_14[2] = default_val;
}

static void mizarSpawnSubObjects(JfgMizarObjSetup *setup, s16 type_id, s32 *out_slots, s32 count) {
    s32 i;

    setup->type_id = type_id;
    for (i = 0; i < count; i += 1) {
        Wave6aModsBossesJfgMizarObjV2 *spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(setup), 1));

        if (spawned != NULL) {
            out_slots[i] = jfgMizarWordFromObj(spawned);
            spawned->sub_data = NULL;
            spawned->owner_id = (s8)i;
        }
    }
}

void mizarInit(OpaquePtr trigger_raw) {
    Wave6aModsBossesJfgMizarObjV2 *trigger = trigger_raw;
    JfgMizarObjSetup boss_setup;
    JfgMizarObjSetup sub_setup;
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj;
    Wave6aModsBossesJfgMizarStateV4 *state;
    JfgMizarSpawnParams *spawn_params;
    JfgMizarObjDef *obj_def;
    JfgMizarAnimObj *anim_obj;
    JfgMizarModelHeader *model;
    JfgMizarModelSub *subs;
    JfgMizarMesh *mesh;
    JfgMizarJointSlot *joint_slots;
    JfgMizarPartDef *part_defs;
    Vec3f *anim_points;
    f32 *part_scales;
    s32 *anim_data_a;
    s32 *anim_data_b;
    BytePtr *obj_list;
    s32 obj_start;
    s32 obj_end;
    s32 i;
    s32 group_idx;
    s32 mat_idx;
    f32 default_val;
    s16 base_joint_params[3];

    boss_setup.type_id = JFG_MIZAR_OBJ_TYPE_BOSS;
    boss_setup.flags_02 = JFG_MIZAR_SETUP_FLAGS_BOSS;
    boss_setup.flags_03 = 0;
    boss_setup.pos_x = (s16)(s32)trigger->pos.x;
    boss_setup.pos_y = (s16)(s32)trigger->pos.y;
    boss_setup.pos_z = (s16)(s32)trigger->pos.z;

    mizar_obj = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&boss_setup), 1));
    if (mizar_obj == NULL) {
        return;
    }

    state = mizar_obj->state;
    spawn_params = trigger->sub_data;
    mizar_obj->sub_data = NULL;
    state->rot_y_9A = trigger->rot_x;
    state->target_rot_y_9E = state->rot_y_9A;
    obj_def = mizar_obj->def_40;

    hitInitObjectHit(
        jfgMizarObjAsF32(mizar_obj),
        JFG_MIZAR_HIT_RADIUS_ID,
        2,
        1,
        obj_def->hit_x,
        obj_def->hit_y,
        obj_def->hit_z,
        obj_def->hit_radius,
        obj_def->hit_height,
        -1.0f,
        1.0f,
        1
    );

    state->variant_0F = spawn_params->variant_flag;
    objAnimSetMove(mizar_obj, JFG_MIZAR_ANIM_INIT, 0.0f);
    if (state->variant_0F != 0U) {
        state->flags_48 |= JFG_MIZAR_FLAG_VARIANT_ALT;
    } else {
        state->flags_48 |= JFG_MIZAR_FLAG_PHASE_A;
    }

    state->main_state_AA = 0;
    state->alpha_0E = mizar_obj->vis_50->alpha_0C;
    mathSeed(osGetCount());

    default_val = gMod068_mizarinit_data_66;
    joint_slots = jfgMizarJointSlots(&gMod068_mizarinit_bss_18);
    base_joint_params[0] = gMod068_mizarinit_data_16;
    base_joint_params[1] = gMod068_mizarinit_data_18;
    base_joint_params[2] = gMod068_mizarinit_data_20;
    for (i = 0; i < 3; i += 1) {
        mizarInitJointSlot(&joint_slots[i], base_joint_params[i], default_val);
    }

    part_defs = jfgMizarPartDefs(&gMod068_mizarinit_data_21);
    for (group_idx = 0; group_idx < JFG_MIZAR_JOINT_GROUP_COUNT; group_idx += 1) {
        s32 base_slot = 3 + (group_idx * JFG_MIZAR_JOINT_GROUP_SIZE);
        s32 base_def = group_idx * JFG_MIZAR_JOINT_GROUP_SIZE;

        for (i = 0; i < JFG_MIZAR_JOINT_GROUP_SIZE; i += 1) {
            mizarInitJointSlot(&joint_slots[base_slot + i], part_defs[base_def + i].init_param, default_val);
        }
    }

    state->pos = trigger->pos;
    state->move_speed_34 = 20.0f;
    state->yaw_0C = trigger->rot_x;

    anim_obj = mizar_obj->child_list_6C[mizar_obj->owner_id];
    model = anim_obj->model_00;
    subs = model->subs_24;
    for (i = 0; i < (s32)model->sub_count_16; i += 1) {
        if (subs[i].type_00 == JFG_MIZAR_SUBMODEL_MAIN) {
            state->mat_start_8C = subs[i].start_06;
            state->mat_end_8E = subs[i + 1].start_06;
            break;
        }
    }

    for (mat_idx = (s32)state->mat_start_8C; mat_idx < (s32)state->mat_end_8E; mat_idx += 1) {
        anim_obj->colors_04[mat_idx].r = 0;
        anim_obj->colors_04[mat_idx].g = 0;
        anim_obj->colors_04[mat_idx].b = 0;
        anim_obj->colors_04[mat_idx].a = JFG_MIZAR_COLOR_OPAQUE_ALPHA;
    }

    anim_data_a = jfgMizarS32Array(&gMod068_mizarinit_data_5);
    anim_data_b = jfgMizarS32Array(&gMod068_mizarinit_data_6);
    anim_data_a[0] = jfgMizarWordFromBytes(anim_obj->anim_base_68);
    anim_data_a[1] = jfgMizarWordFromBytes(anim_obj->anim_base_68 + 0x18);
    anim_data_b[0] = jfgMizarWordFromBytes(anim_obj->anim_base_68 + 0x0C);
    anim_data_b[1] = jfgMizarWordFromBytes(anim_obj->anim_base_68 + 0x24);
    state->phase_flag_78 = 1;

    sub_setup.flags_02 = JFG_MIZAR_SETUP_FLAGS_SUBOBJ;
    sub_setup.flags_03 = 0;
    sub_setup.pos_x = 0;
    sub_setup.pos_y = 0;
    sub_setup.pos_z = 0;

    mizarSpawnSubObjects(&sub_setup, JFG_MIZAR_SUBOBJ_WING_A, jfgMizarS32Array(&gMod068_mizarinit_bss_4), JFG_MIZAR_WING_A_COUNT);
    mizarSpawnSubObjects(&sub_setup, JFG_MIZAR_SUBOBJ_WING_B, jfgMizarS32Array(&gMod068_mizarinit_bss_5), JFG_MIZAR_WING_B_COUNT);
    mizarSpawnSubObjects(&sub_setup, JFG_MIZAR_SUBOBJ_HAND_BIT, jfgMizarS32Array(&gMod068_mizarinit_bss_10), JFG_MIZAR_HAND_BIT_COUNT);
    mizarSpawnSubObjects(&sub_setup, JFG_MIZAR_SUBOBJ_ELECTRO, jfgMizarS32Array(&gMod068_mizarinit_bss_12), JFG_MIZAR_ELECTRO_COUNT);

    sub_setup.type_id = JFG_MIZAR_SUBOBJ_SHIELD;
    {
        Wave6aModsBossesJfgMizarObjV2 *shield_obj = jfgMizarObjFromOpaque(objSetupObject(jfgMizarSetupAsS16(&sub_setup), 1));

        if (shield_obj != NULL) {
            gMod068_mizarinit_bss_14 = shield_obj;
            shield_obj->sub_data = NULL;
            shield_obj->owner_id = 0;
        }
    }

    mizarSpawnSubObjects(&sub_setup, JFG_MIZAR_SUBOBJ_FIREBALL, jfgMizarS32Array(&gMod068_mizarinit_bss_17), JFG_MIZAR_FIREBALL_COUNT);

    mesh = mizar_obj->mesh_ptr;
    part_scales = jfgMizarF32Array(&gMod068_mizarinit_bss_69);
    for (i = 0; i < (s32)mesh->part_count_32; i += 1) {
        mesh->parts_40[i].alpha_2F = 0;
        mesh->parts_40[i].flags_30 |= JFG_MIZAR_FLAG_VARIANT_ALT;
        part_scales[i] = mesh->parts_40[i].scale_24;
    }

    modGenAnimMatrices(jfgMizarAnimAsBytes(anim_obj), model, trigger, 1.0f, 0.0f);
    anim_obj->anim_active_0A = 0;

    anim_points = jfgMizarVec3Array(&gMod068_mizarinit_bss_74);
    anim_points[0] = anim_obj->anim_mats_6C[0];
    anim_points[1] = anim_obj->anim_mats_6C[1];
    anim_points[2] = anim_obj->anim_mats_6C[2];
    anim_points[3] = anim_obj->anim_mats_6C[3];
    anim_points[4] = anim_obj->anim_mats_6C[4];

    obj_list = objGetObjList(&obj_start, &obj_end);
    for (i = obj_start; i < obj_end; i += 1) {
        Wave6aModsBossesJfgMizarObjV2 *cur_obj = jfgMizarObjFromBytes(obj_list[i]);

        if (cur_obj->obj_type == JFG_MIZAR_OBJ_TYPE_MARKER) {
            JfgMizarInitSubData *marker = cur_obj->sub_data;

            switch ((JfgMizarMarkerKind)marker->kind_0E) {
            case JFG_MIZAR_MARKER_POS_A: {
                Vec3f *pos_table = jfgMizarVec3Array(&gMod068_mizarinit_bss_85);
                pos_table[marker->index_0F] = cur_obj->pos;
                gMod068_mizarinit_data_33 += 1;
                break;
            }
            case JFG_MIZAR_MARKER_PLANE: {
                Vec4f *planes = jfgMizarPlanes(&gMod068_mizarinit_bss_79);
                Vec4f *plane = &planes[marker->index_0F];
                s16 angles[2];

                angles[0] = cur_obj->rot_x;
                angles[1] = cur_obj->rot_y;
                plane->x = 0.0f;
                plane->y = 0.0f;
                plane->z = -1.0f;
                mathOneFloatPY(angles, plane);
                plane->w = -((plane->z * cur_obj->pos.z)
                    + ((cur_obj->pos.x * plane->x) + (cur_obj->pos.y * plane->y)));
                gMod068_mizarinit_data_29 += 1;
                break;
            }
            case JFG_MIZAR_MARKER_POS_B: {
                Vec3f *pos_table = jfgMizarVec3Array(&gMod068_mizarinit_bss_81);
                pos_table[marker->index_0F] = cur_obj->pos;
                gMod068_mizarinit_data_30 += 1;
                break;
            }
            case JFG_MIZAR_MARKER_CENTER: {
                Vec3f *center = jfgMizarVec3Array(&gMod068_mizarinit_bss_82);
                *center = cur_obj->pos;
                gMod068_mizarinit_data_32 = cur_obj->rot_x;
                break;
            }
            case JFG_MIZAR_MARKER_POS_C: {
                Vec3f *pos_table = jfgMizarVec3Array(&gMod068_mizarinit_bss_84);
                pos_table[marker->index_0F] = cur_obj->pos;
                gMod068_mizarinit_data_31 += 1;
                break;
            }
            default:
                break;
            }
        } else if (cur_obj->obj_type == JFG_MIZAR_OBJ_TYPE_TRIGGER) {
            JfgMizarInitSubData *trig_data = cur_obj->sub_data;
            Vec3f *trig_pos = jfgMizarVec3Array(&gMod068_mizarinit_bss_88);

            *trig_pos = cur_obj->pos;
            gMod068_mizarinit_data_43 = trig_data->val_0A;
            gMod068_mizarinit_bss_91 = (f32)(u32)trig_data->val_0C;
        } else if (cur_obj->obj_type == JFG_MIZAR_OBJ_TYPE_MONOLITH) {
            gMod068_mizarinit_data_13 = cur_obj;
        }
    }
}

void mizarFree(OpaquePtr mizar_obj_raw) {
    Wave6aModsBossesJfgMizarObjV2 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV4 *state = mizar_obj->state;

    if (state->snd_handle_6C != 0) {
        amSndStopXYZ(state->snd_handle_6C);
    }
    if (state->snd_handle_58 != 0) {
        amSndStopXYZ(state->snd_handle_58);
    }
    if (state->snd_handle_70 != 0) {
        amSndStopXYZ(state->snd_handle_70);
    }
    if (state->snd_handle_5C != 0) {
        amSndStopXYZ(state->snd_handle_5C);
    }
}

void _AutoExit00068(void) {
    if (gMod068_mizarinit_data_40 != 0) {
        amSndStopXYZ(gMod068_mizarinit_data_40);
    }
    if (gMod068_mizarinit_data_45 != 0) {
        amSndStopXYZ(gMod068_mizarinit_data_45);
    }
    if (gMod068_mizarinit_data_46 != 0) {
        amSndStopXYZ(gMod068_mizarinit_data_46);
    }
    if (gMod068_mizarinit_data_7 != 0) {
        amSndStopXYZ(gMod068_mizarinit_data_7);
    }
}
