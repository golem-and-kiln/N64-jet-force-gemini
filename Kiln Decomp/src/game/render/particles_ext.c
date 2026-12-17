/* Computes spawned particle initial velocity, position, and model-part emission. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b12.h"

void render_helper_34(
    OpaquePtr particle_raw,
    OpaquePtr owner_raw,
    OpaquePtr trig_inst_raw,
    OpaquePtr trig_def_raw
) {
    JfgParticle *particle = particle_raw;
    const JfgPartObject *owner = owner_raw;
    const JfgPartTriggerInst *trig_inst = trig_inst_raw;
    const JfgPartTriggerDef *trig_def = trig_def_raw;
    s32 rand_axes;
    s32 pos_mode;

    if ((trig_def->flags_00 & JFG_TRIG_DEF_POS_MODE_MASK) != 0) {
        particle->vel = trig_def->base_vel;
    } else {
        particle->vel.x = 0.0f;
        particle->vel.y = 0.0f;
        particle->vel.z = 0.0f;
    }

    rand_axes = trig_def->rand_flags & JFG_TRIG_RAND_VEL_AXIS_MASK;
    if (rand_axes != 0) {
        if ((rand_axes & JFG_TRIG_RAND_VEL_X) != 0) {
            s32 range_x = trig_def->rand_vel_x;
            particle->vel.x += (f32)mathRnd(-range_x, range_x) * JFG_PART_FIXED16_INV;
        }
        if ((rand_axes & JFG_TRIG_RAND_VEL_Y) != 0) {
            s32 range_y = trig_def->rand_vel_y;
            particle->vel.y += (f32)mathRnd(-range_y, range_y) * JFG_PART_FIXED16_INV;
        }
        if ((rand_axes & JFG_TRIG_RAND_VEL_Z) != 0) {
            s32 range_z = trig_def->rand_vel_z;
            particle->vel.z += (f32)mathRnd(-range_z, range_z) * JFG_PART_FIXED16_INV;
        }
    }

    pos_mode = trig_def->flags_00 & JFG_TRIG_DEF_POS_MODE_MASK;
    switch (pos_mode) {
    case JFG_TRIG_DEF_POS_ADD_OWNER:
        particle->vel.x += owner->vel.x;
        particle->vel.y += owner->vel.y;
        particle->vel.z += owner->vel.z;
        break;
    case JFG_TRIG_DEF_POS_MUL_OWNER:
        particle->vel.x *= owner->vel.x;
        particle->vel.y *= owner->vel.y;
        particle->vel.z *= owner->vel.z;
        break;
    default:
        break;
    }

    gEngineStateVar_474 = particle->vel.x;
    gEngineStateVar_475 = particle->vel.y;
    gEngineStateVar_476 = particle->vel.z;

    if ((trig_def->flags_00 & JFG_TRIG_DEF_VEL_DIR) != 0) {
        s32 rand_flags = trig_def->rand_flags;
        Vec3f dir_vel;
        f32 target_speed;
        Vec3s angles;
        const JfgPartModelInst *model_inst = NULL;
        s8 bone_idx;

        dir_vel.x = 0.0f;
        dir_vel.y = 0.0f;
        dir_vel.z = -trig_def->speed;
        if ((rand_flags & JFG_TRIG_RAND_SPEED) != 0) {
            s32 range_speed = trig_def->rand_speed;
            dir_vel.z += (f32)mathRnd(-range_speed, range_speed) * JFG_PART_FIXED16_INV;
        }
        target_speed = -dir_vel.z;

        angles.x = trig_inst->rot.x;
        angles.y = trig_inst->rot.y;
        angles.z = 0;
        if ((rand_flags & JFG_TRIG_RAND_VEL_PY_MASK) != 0) {
            if ((rand_flags & JFG_TRIG_RAND_VEL_PITCH) != 0) {
                s32 range_pitch = trig_def->rand_vel_pitch;
                angles.x = (s16)(angles.x + mathRnd(-range_pitch, range_pitch));
            }
            if ((rand_flags & JFG_TRIG_RAND_VEL_YAW) != 0) {
                s32 range_yaw = trig_def->rand_vel_yaw;
                angles.y = (s16)(angles.y + mathRnd(-range_yaw, range_yaw));
            }
        }
        mathOneFloatPY(&angles.x, &dir_vel);

        if (owner->type_info->has_models_1E != 0) {
            model_inst = owner->models[owner->model_slot_idx];
        }

        bone_idx = trig_inst->bone_idx;
        if ((bone_idx != JFG_PART_NO_BONE) &&
            (model_inst != NULL) &&
            (model_inst->def->has_world_mtx != 0)) {
            if (model_inst->hide_or_flag_0A != 0) {
                dir_vel.x = 0.0f;
                dir_vel.y = 0.0f;
                dir_vel.z = 0.0f;
            } else {
                u16 mtx_idx = model_inst->def->bone_mtx_entries[bone_idx].mtx_idx;
                const JfgMtx44Cols *mtx_base = jfgPartWordAsMtxArray(
                    model_inst->slot_addrs[model_inst->dl_slot_idx]
                );
                f32 len;
                f32 scale;

                mathMtxFastXFMF(jfgPartMtxElemOpaque(&mtx_base[mtx_idx]), &dir_vel, &dir_vel);
                len = sqrtf((dir_vel.x * dir_vel.x) + (dir_vel.y * dir_vel.y) + (dir_vel.z * dir_vel.z));
                scale = (len == 0.0f) ? target_speed : (target_speed / len);
                dir_vel.x *= scale;
                dir_vel.y *= scale;
                dir_vel.z *= scale;
            }
        } else if (particle->parent_obj != NULL) {
            pointListRPYTransform(1, jfgPartObjRotAngles(particle->parent_obj), &dir_vel, &dir_vel);
        }

        particle->vel.x += dir_vel.x;
        particle->vel.y += dir_vel.y;
        particle->vel.z += dir_vel.z;
    }
}

void render_helper_35(
    OpaquePtr particle_raw,
    OpaquePtr owner_raw,
    OpaquePtr trig_inst_raw,
    OpaquePtr trig_def_raw
) {
    JfgParticle *particle = particle_raw;
    const JfgPartObject *owner = owner_raw;
    const JfgPartTriggerInst *trig_inst = trig_inst_raw;
    const JfgPartTriggerDef *trig_def = trig_def_raw;
    s8 bone_idx = trig_inst->bone_idx;

    if (bone_idx == JFG_PART_NO_BONE) {
        particle->spawn_offset.x = (f32)trig_inst->origin_x;
        particle->spawn_offset.y = (f32)trig_inst->origin_y;
        particle->spawn_offset.z = (f32)trig_inst->origin_z;
    } else {
        const JfgPartModelInst *model_inst = NULL;

        if (owner->type_info->has_models_1E == 0) {
            model_inst = owner->models[owner->model_slot_idx];
        }

        if ((model_inst != NULL) && (model_inst->bone_positions != NULL)) {
            particle->spawn_offset = model_inst->bone_positions[bone_idx];
            if (model_inst->def->has_world_mtx == 0) {
                particle->spawn_offset.x *= owner->scale;
                particle->spawn_offset.y *= owner->scale;
                particle->spawn_offset.z *= owner->scale;
                pointListRPYTransform(1, &owner->rot, &particle->spawn_offset, &particle->spawn_offset);
            } else {
                particle->spawn_offset.x -= owner->pos.x;
                particle->spawn_offset.y -= owner->pos.y;
                particle->spawn_offset.z -= owner->pos.z;
            }
        } else {
            particle->spawn_offset.x = 0.0f;
            particle->spawn_offset.y = 0.0f;
            particle->spawn_offset.z = 0.0f;
        }
    }

    particle->param_3C = trig_def->param_58;
    if ((trig_def->rand_flags & JFG_TRIG_RAND_PARAM_58) != 0) {
        s32 range_param = trig_def->rand_param_58;
        particle->param_3C += (f32)mathRnd(-range_param, range_param) * JFG_PART_FIXED16_INV;
    }

    if ((trig_def->flags_00 & JFG_TRIG_DEF_SPAWN_OFFSET) != 0) {
        Vec3f spawn_delta;
        s32 rand_flags = trig_def->rand_flags;

        spawn_delta.x = 0.0f;
        spawn_delta.y = 0.0f;
        spawn_delta.z = -trig_def->spawn_dist;
        if ((rand_flags & JFG_TRIG_RAND_SPAWN_DIST) != 0) {
            s32 range_dist = trig_def->rand_spawn_dist;
            spawn_delta.z += (f32)mathRnd(-range_dist, range_dist) * JFG_PART_FIXED16_INV;
        }

        if ((rand_flags & JFG_TRIG_RAND_SPAWN_PY_MASK) != 0) {
            Vec3s angles;

            angles.x = trig_inst->emit_angles.x;
            angles.y = trig_inst->emit_angles.y;
            angles.z = 0;
            if ((rand_flags & JFG_TRIG_RAND_SPAWN_PITCH) != 0) {
                s32 range_pitch = trig_def->rand_spawn_pitch;
                angles.x = (s16)(angles.x + mathRnd(-range_pitch, range_pitch));
            }
            if ((rand_flags & JFG_TRIG_RAND_SPAWN_YAW) != 0) {
                s32 range_yaw = trig_def->rand_spawn_yaw;
                angles.y = (s16)(angles.y + mathRnd(-range_yaw, range_yaw));
            }
            mathOneFloatPY(&angles.x, &spawn_delta);
        } else {
            pointListRPYTransform(1, &trig_inst->emit_angles, &spawn_delta, &spawn_delta);
        }

        particle->spawn_offset.x += spawn_delta.x;
        particle->spawn_offset.y += spawn_delta.y;
        particle->spawn_offset.z += spawn_delta.z;
    }

    if ((particle->subkind_2E != JFG_PART_SUBKIND_ROT_POS) &&
        (trig_inst->bone_idx == JFG_PART_NO_BONE)) {
        pointListRPYTransform(1, &owner->rot, &particle->spawn_offset, &particle->spawn_offset);
    }

    particle->pos = particle->spawn_offset;
    if (particle->subkind_2E == JFG_PART_SUBKIND_ROT_POS) {
        pointListRPYTransform(1, &owner->rot, &particle->pos, &particle->pos);
    }

    particle->pos.x += owner->pos.x;
    particle->pos.y += owner->pos.y;
    particle->pos.z += owner->pos.z;
}

void partModelObjEmitModelPart(
    OpaquePtr obj_raw,
    OpaquePtr vel_x_raw,
    OpaquePtr vel_y_raw,
    f32 vel_z,
    s32 part_slot
) {
    JfgPartObject *obj = obj_raw;
    f32 vel_x = jfgPartOpaqueBitsAsF32(vel_x_raw);
    f32 vel_y = jfgPartOpaqueBitsAsF32(vel_y_raw);

    if (part_slot < (s32)obj->model_trigger_count) {
        const JfgPartModelEmitEntry *emit_entry = &obj->type_info->model_emits[part_slot];
        const JfgPartTriggerDef *trig_def = jfgPartTriggerDefTable()[emit_entry->trig_type];
        JfgPartTriggerInst *trig_inst = &obj->model_triggers[part_slot];
        JfgParticle *particle;

        trig_inst->def = trig_def;
        trig_inst->flags_04 = 0;
        trig_inst->timer = 0;
        trig_inst->origin_x = 0;
        trig_inst->origin_y = 0;
        trig_inst->origin_z = 0;
        trig_inst->reserved_20 = 0;
        trig_inst->part_id = emit_entry->part_id;
        trig_inst->emit_angles.x = trig_def->pos_x;
        trig_inst->emit_angles.y = trig_def->pos_y;
        trig_inst->emit_angles.z = trig_def->pos_z;
        trig_inst->rot.x = trig_def->rot_x;
        trig_inst->rot.y = trig_def->rot_y;
        trig_inst->rot.z = trig_def->rot_z;
        trig_inst->bone_idx = JFG_PART_NO_BONE;

        particle = render_helper_36(obj_raw, trig_inst, emit_entry->tex_id);
        if ((particle != NULL) && ((vel_x != 0.0f) || (vel_y != 0.0f) || (vel_z != 0.0f))) {
            particle->vel.x = vel_x;
            particle->vel.y = vel_y;
            particle->vel.z = vel_z;
        }
    }
}
