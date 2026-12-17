/* Animation path stepping, orientation smoothing, model/sprite updates, and light-changer registration. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b02.h"

s16 animseqmuzzleflash_step_1(f32 blend, s16 from_angle, s16 to_angle) {
    s32 fwd_diff = ((s32)to_angle - (s32)from_angle) & 0xFFFF;
    s32 rev_diff = ((s32)from_angle - (s32)to_angle) & 0xFFFF;

    if (rev_diff < fwd_diff) {
        fwd_diff = -rev_diff;
    }

    return (s16)((s32)from_angle + (s32)((f32)fwd_diff * blend));
}

void animseqUpdatePath(OpaquePtr path_raw, f32 dt_sec, s32 delta_frames, s32 prev_frames) {
    JfgB02AnimPath *path = path_raw;
    JfgB02AnimObj *obj;
    JfgB02AnimNode *cur_node;
    f32 dt_frames;
    f32 param_t;
    f32 scale_sample = 0.0f;
    s16 target_rx;
    s16 target_ry;
    s16 target_rz;

    if (path == NULL) {
        return;
    }

    obj = path->obj;
    if ((obj == NULL) || (dt_sec < 0.0f)) {
        return;
    }

    dt_frames = dt_sec * JFG_ANIMSEQ_FRAMES_PER_SEC;
    if ((obj->state_5C != NULL) && (obj->state_5C->initialized_12E == 0)) {
        obj->state_5C->saved_pos_118 = obj->pos;
        obj->state_5C->saved_rot_x_128 = obj->rot_x;
        obj->state_5C->saved_rot_y_126 = obj->rot_y;
        obj->state_5C->saved_rot_z_124 = obj->rot_z;
        obj->state_5C->initialized_12E = 1;
    }

    animseqmuzzleflash_step_2(path, obj, prev_frames);
    if (((path->flags_16 & JFG_ANIMSEQ_PATH_FLAG_HOLD) != 0U) || (playing < 0)) {
        animseqmuzzleflash_step_3(path, obj, prev_frames);
        partUpdateTriggers(obj, delta_frames);
        return;
    }

    cur_node = path->cur_node;
    param_t = path->timer_1C;

    if (dt_sec == 0.0f) {
        animseqSampleCurve(cur_node, param_t, &obj->pos.x, NULL, JFG_ANIMSEQ_CURVE_POS_X);
        animseqSampleCurve(cur_node, param_t, &obj->pos.y, NULL, JFG_ANIMSEQ_CURVE_POS_Y);
        animseqSampleCurve(cur_node, param_t, &obj->pos.z, NULL, JFG_ANIMSEQ_CURVE_POS_Z);
        obj->block_id_2E = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);
    } else {
        f32 speed_cur = cur_node->speed_20;
        f32 speed_next = cur_node->next->speed_20;

        if ((speed_cur != 0.0f) || (speed_next != 0.0f)) {
            f32 step = gMod047_animseqmuzzleflash_data_16;
            f32 half_step = gMod047_animseqmuzzleflash_data_17;
            f32 rem_time = dt_sec;
            f32 cur_speed = speed_cur + (param_t * (speed_next - speed_cur));
            s32 iter = 0;

            obj->vel = obj->pos;

            while (iter < JFG_ANIMSEQ_MAX_BISECT_ITERS) {
                JfgB02AnimNode *next_node;
                f32 t_try;
                f32 t_clamped;
                f32 try_speed;
                Vec3f try_pos;
                f32 dx;
                f32 dy;
                f32 dz;
                f32 seg_dist;
                f32 avg_speed;

                if ((param_t == 1.0f) && (cur_node->next->next == cur_node->next)) {
                    break;
                }

                if (param_t == 1.0f) {
                    cur_node = cur_node->next;
                    step = gMod047_animseqmuzzleflash_data_18;
                    half_step = gMod047_animseqmuzzleflash_data_19;
                    param_t = 0.0f;
                    iter = 0;
                }

                next_node = cur_node->next;
                t_try = param_t + step;
                t_clamped = t_try;

                if (t_try > 1.0f) {
                    t_clamped = 1.0f;
                    try_speed = next_node->speed_20;
                    try_pos = next_node->pos;
                } else {
                    try_speed = cur_node->speed_20 + (t_clamped * (next_node->speed_20 - cur_node->speed_20));
                    animseqSampleCurve(cur_node, t_clamped, &try_pos.x, NULL, JFG_ANIMSEQ_CURVE_POS_X);
                    animseqSampleCurve(cur_node, t_try, &try_pos.y, NULL, JFG_ANIMSEQ_CURVE_POS_Y);
                    animseqSampleCurve(cur_node, t_try, &try_pos.z, NULL, JFG_ANIMSEQ_CURVE_POS_Z);
                }

                dx = try_pos.x - obj->pos.x;
                dy = try_pos.y - obj->pos.y;
                dz = try_pos.z - obj->pos.z;
                seg_dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
                avg_speed = (cur_speed + try_speed) * 0.5f;

                if (avg_speed <= 0.0f) {
                    iter = JFG_ANIMSEQ_MAX_BISECT_ITERS;
                } else {
                    f32 seg_dt = seg_dist / avg_speed;
                    rem_time -= seg_dt;

                    if (((gMod047_animseqmuzzleflash_data_20 < rem_time) &&
                         (rem_time < gMod047_animseqmuzzleflash_data_21)) ||
                        (iter == (JFG_ANIMSEQ_MAX_BISECT_ITERS - 1))) {
                        obj->pos = try_pos;
                        obj->block_id_2E = trackGetBlock(try_pos.x, try_pos.y, try_pos.z);
                        param_t = t_clamped;
                        iter = JFG_ANIMSEQ_MAX_BISECT_ITERS;
                    } else if ((iter == 0) && (rem_time > 0.0f)) {
                        obj->pos = try_pos;
                        obj->block_id_2E = trackGetBlock(try_pos.x, try_pos.y, try_pos.z);
                        param_t = t_clamped;
                        cur_speed = try_speed;
                    } else {
                        s32 advance = (rem_time > 0.0f);
                        rem_time += seg_dt;
                        if (advance != 0) {
                            step += half_step;
                        } else {
                            step -= half_step;
                        }
                        half_step *= 0.5f;
                        iter++;
                    }
                }
            }

            obj->vel.x = (obj->pos.x - obj->vel.x) / dt_frames;
            obj->vel.y = (obj->pos.y - obj->vel.y) / dt_frames;
            obj->vel.z = (obj->pos.z - obj->vel.z) / dt_frames;
        }
    }

    path->timer_1C = param_t;
    path->cur_node = cur_node;

    if (path->scale_timer_2A != 0) {
        if (delta_frames < (s32)path->scale_timer_2A) {
            path->scale_timer_2A = (s16)(path->scale_timer_2A - delta_frames);
            path->scale_cur_2C += path->scale_step_30 * dt_frames;
        } else {
            path->scale_cur_2C += path->scale_step_30 * (f32)path->scale_timer_2A;
            path->scale_timer_2A = 0;
        }
    }

    animseqSampleCurve(cur_node, param_t, &scale_sample, NULL, JFG_ANIMSEQ_CURVE_SCALE);
    obj->scale = obj->def->scale_00 * path->scale_cur_2C * scale_sample;
    if (obj->extra_scale_50 != NULL) {
        *obj->extra_scale_50 = obj->def->extra_scale_54 * scale_sample;
    }

    target_rx = obj->rot_x;
    target_ry = obj->rot_y;
    target_rz = obj->rot_z;

    switch ((JfgB02AnimRotMode)path->rot_mode_15) {
        case JFG_ANIMSEQ_ROT_LINEAR_RATE: {
            f32 rate_x = (f32)cur_node->ang_vel_18.x + ((f32)(cur_node->next->ang_vel_18.x - cur_node->ang_vel_18.x) * param_t);
            f32 rate_y = (f32)cur_node->ang_vel_18.y + ((f32)(cur_node->next->ang_vel_18.y - cur_node->ang_vel_18.y) * param_t);
            f32 rate_z = (f32)cur_node->ang_vel_18.z + ((f32)(cur_node->next->ang_vel_18.z - cur_node->ang_vel_18.z) * param_t);

            target_rx = (s16)((s32)target_rx + (s32)(rate_x * dt_frames));
            target_ry = (s16)((s32)target_ry + (s32)(rate_y * dt_frames));
            target_rz = (s16)((s32)target_rz + (s32)(rate_z * dt_frames));
            break;
        }
        case JFG_ANIMSEQ_ROT_TANGENT: {
            f32 dir_x = 0.0f;
            f32 dir_y = 0.0f;
            f32 dir_z = 0.0f;
            f32 roll_val = 0.0f;

            animseqSampleCurve(cur_node, param_t, NULL, &dir_x, JFG_ANIMSEQ_CURVE_POS_X);
            animseqSampleCurve(cur_node, param_t, NULL, &dir_y, JFG_ANIMSEQ_CURVE_POS_Y);
            animseqSampleCurve(cur_node, param_t, NULL, &dir_z, JFG_ANIMSEQ_CURVE_POS_Z);
            target_rx = (s16)(Arctanf(dir_x, dir_z) - 0x8000);
            target_ry = (s16)Arctanf(dir_y, sqrtf((dir_x * dir_x) + (dir_y * dir_y) + (dir_z * dir_z)));
            animseqSampleCurve(cur_node, param_t, &roll_val, NULL, JFG_ANIMSEQ_CURVE_ROT_Z);
            target_rz = (s16)(s32)roll_val;
            break;
        }
        case JFG_ANIMSEQ_ROT_LOOKAT: {
            JfgB02AnimPath *look_path = jfgB02GetAnimPath(path->lookat_path_01);
            if ((look_path != NULL) && (look_path->obj != NULL)) {
                f32 dx = look_path->obj->pos.x - obj->pos.x;
                f32 dy = look_path->obj->pos.y - obj->pos.y;
                f32 dz = look_path->obj->pos.z - obj->pos.z;

                target_rx = (s16)(Arctanf(dx, dz) - 0x8000);
                target_ry = (s16)Arctanf(dy, sqrtf((dx * dx) + (dy * dy) + (dz * dz)));
                target_rz = 0;
            }
            break;
        }
        default: {
            f32 rot_x_val = 0.0f;
            f32 rot_y_val = 0.0f;
            f32 rot_z_val = 0.0f;

            animseqSampleCurve(cur_node, param_t, &rot_x_val, NULL, JFG_ANIMSEQ_CURVE_ROT_X);
            animseqSampleCurve(cur_node, param_t, &rot_y_val, NULL, JFG_ANIMSEQ_CURVE_ROT_Y);
            animseqSampleCurve(cur_node, param_t, &rot_z_val, NULL, JFG_ANIMSEQ_CURVE_ROT_Z);
            target_rx = (s16)(s32)rot_x_val;
            target_ry = (s16)(s32)rot_y_val;
            target_rz = (s16)(s32)rot_z_val;
            break;
        }
    }

    if (path->rot_blend_10 != 1.0f) {
        f32 blend = 1.0f - Powerf(1.0f - path->rot_blend_10, delta_frames);
        obj->rot_x = animseqmuzzleflash_step_1(blend, obj->rot_x, target_rx);
        obj->rot_y = animseqmuzzleflash_step_1(blend, obj->rot_y, target_ry);
        obj->rot_z = animseqmuzzleflash_step_1(blend, obj->rot_z, target_rz);
    } else {
        obj->rot_x = target_rx;
        obj->rot_y = target_ry;
        obj->rot_z = target_rz;
    }

    animseqmuzzleflash_step_3(path, obj, delta_frames);
    partUpdateTriggers(obj, delta_frames);
}

void animseqmuzzleflash_step_2(OpaquePtr path_raw, OpaquePtr obj_raw, s32 anim_frames) {
    JfgB02AnimPath *path = path_raw;
    JfgB02AnimObj *obj = obj_raw;
    u8 fade_cur;
    u8 fade_dur;

    if (obj->def->model_type_1E == 0) {
        f32 anim_rate = (path->reverse_14 != 0U) ? -path->rate_0C : path->rate_0C;
        objAnimDframe(obj, anim_rate, (f32)anim_frames);
    }

    fade_cur = path->fade_cur_27;
    fade_dur = path->fade_dur_26;
    if ((s32)fade_cur < (s32)fade_dur) {
        s32 next_cur = ((s32)fade_cur + anim_frames) & 0xFF;
        s32 start_alpha;
        s32 end_alpha;
        s32 alpha;

        path->fade_cur_27 = (u8)next_cur;
        if (next_cur >= (s32)fade_dur) {
            path->fade_cur_27 = fade_dur;
            next_cur = (s32)fade_dur;
        }

        start_alpha = (s32)path->fade_start_24;
        end_alpha = (s32)path->fade_end_25;
        alpha = start_alpha + (((end_alpha - start_alpha) * next_cur) / (s32)fade_dur);
        obj->alpha_39 = (u8)alpha;

        if ((alpha & 0xFF) < 0xFF) {
            obj->flags_06 |= JFG_ANIMSEQ_OBJ_FLAG_XLU;
        } else if ((obj->def->flags_14 & JFG_ANIMSEQ_OBJ_DEF_FLAG_XLU) == 0U) {
            obj->flags_06 &= (s16)~JFG_ANIMSEQ_OBJ_FLAG_XLU;
        }
    }

    if ((path->flags_16 & JFG_ANIMSEQ_PATH_FLAG_CAMERA) != 0U) {
        animcamera = jfgB02OpaqueToU32(obj);
    }
}

void animseqmuzzleflash_step_3(OpaquePtr path_raw, OpaquePtr obj_raw, s32 delta_frames) {
    JfgB02AnimPath *path = path_raw;
    JfgB02AnimObj *obj = obj_raw;
    s8 model_type = obj->def->model_type_1E;

    if (model_type == 1) {
        BytePtr sprite = obj->model_slots_6C[(s32)obj->active_model_slot_3A];
        if (sprite != NULL) {
            s32 sprite_mode = (path->reverse_14 != 0U) ? JFG_ANIMSEQ_SPRITE_MODE_REV : JFG_ANIMSEQ_SPRITE_MODE_FWD;
            texAnimateSprite(
                sprite,
                &sprite_mode,
                (s32)(path->rate_0C * JFG_ANIMSEQ_FRAMES_PER_SEC),
                &obj->sprite_param_28,
                delta_frames
            );
        }
    } else if (model_type == 0) {
        JfgB02ModelInst *inst = obj->model_slots_6C[(s32)obj->active_model_slot_3A];

        if (inst->needs_update_0A != 0) {
            JfgB02ModelDef *model_def = inst->model_def;

            if (model_def->has_bones_4E != 0) {
                modGenAnimMatrices(jfgB02ModelInstBytes(inst), model_def, obj, 1.0f, 0.0f);
                lightObject(obj, inst, obj->light_54, inst->mtx_bufs_10[(s32)inst->mtx_buf_idx_0B]);
            } else {
                if (model_def->tex_anim_count_11 != 0U) {
                    inst->mtx_buf_idx_0B = (s8)(1 - inst->mtx_buf_idx_0B);
                }
                lightObject(obj, inst, obj->light_54, inst->mtx_bufs_10[(s32)inst->mtx_buf_idx_0B]);
            }

            if ((obj->obj_type == JFG_ANIMSEQ_OBJ_TYPE_GUN_HOLDER) && (obj->attach_60 != NULL)) {
                JfgB02GunState *gun_state = obj->gun_state_68;
                JfgB02AnimObj *gun_obj;

                objMakeGunMtx(
                    obj,
                    inst,
                    model_def,
                    obj->gun_part_idx_8C,
                    gun_state,
                    &gun_state->muzzle_pos_40.x,
                    &gun_state->muzzle_pos_40.y,
                    &gun_state->muzzle_pos_40.z
                );

                gun_obj = obj->attach_60->gun_obj_04;
                if (gun_obj != NULL) {
                    JfgB02ModelInst *gun_inst = gun_obj->model_slots_6C[obj->gun_part_idx_8C];
                    if (gun_inst != NULL) {
                        gun_inst->needs_update_0A = (s8)delta_frames;
                    }
                }
            }

            if (model_def->tex_anim_count_11 > 0U) {
                objAnimTextures(obj, model_def, inst, (s32)inst->needs_update_0A);
            }
            inst->needs_update_0A = 0;
        }
    }
}

void animseqAddChangeLight(
    OpaquePtr light_raw,
    s32 target_r,
    s8 target_g,
    s8 target_b,
    s32 target_intensity,
    f32 duration_sec,
    s32 is_dynamic
) {
    JfgB02LightTarget *light = light_raw;
    JfgB02LightChanger *slots;
    s32 slot_idx;

    if (light == NULL) {
        return;
    }

    slots = jfgB02GetLightChangers();
    for (slot_idx = 0; slot_idx < JFG_ANIMSEQ_LIGHT_SLOTS; slot_idx++) {
        JfgB02LightChanger *slot = &slots[slot_idx];
        s16 total_frames;

        if (slot->target_word != 0) {
            continue;
        }

        if (is_dynamic != 0) {
            slot->target_word = jfgB02OpaqueToS32(light);
            slot->start_r = light->dyn_r_40;
            slot->start_g = light->dyn_g_41;
            slot->start_b = light->dyn_b_42;
            slot->start_intensity = light->dyn_intensity_43;
        } else {
            slot->target_word = jfgB02PackStaticLight(light);
            slot->start_r = light->r_38;
            slot->start_g = light->g_39;
            slot->start_b = light->b_3A;
            slot->start_intensity = light->intensity_3B;
        }

        slot->end_r = (u8)target_r;
        slot->end_g = (u8)target_g;
        slot->end_b = (u8)target_b;
        slot->end_intensity = (u8)target_intensity;
        total_frames = (s16)(s32)(duration_sec * gMod047_animseqmuzzleflash_data_22);
        slot->remaining_time = total_frames;
        slot->total_time = total_frames;
        return;
    }
}
