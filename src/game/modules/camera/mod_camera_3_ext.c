/* Character selection arm animation, servo sound, and texture frame controller. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b21.h"

void multiCharArmControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgMultiCharArmObj *arm_obj = obj_raw;
    JfgMultiCharArmState *arm_state = arm_obj->state;
    s32 prev_rot_x = (s32)arm_obj->rot_x;
    u8 mode = arm_state->mode;
    s32 rot_delta;
    s32 ang_vel;
    s32 abs_vel;
    s32 cur_tilt;
    s32 prev_tilt;
    s32 trigger_step;
    s32 rot_dir;
    s32 step_idx;

    if (mode == JFG_ARM_MODE_IDLE) {
        for (step_idx = 0; step_idx < delta_frames; step_idx++) {
            s32 cur_rot = (s32)arm_obj->rot_x;
            s32 tilt = (s32)arm_state->tilt_angle;

            arm_obj->rot_x = (s16)(cur_rot + (((s32)arm_state->base_rot_x - cur_rot) >> 4));
            arm_state->tilt_angle = (s16)(tilt - (tilt >> 1));
        }
    } else if ((mode == JFG_ARM_MODE_RAISED) || (mode == JFG_ARM_MODE_ACTIVE)) {
        s32 tilt = (s32)arm_state->tilt_angle;
        s32 target_tilt = (s32)arm_state->target_tilt;

        rot_dir = (s32)arm_state->rot_dir;
        if ((rot_dir == -1) && (tilt < target_tilt)) {
            tilt += JFG_CAM_YAW_FULL_TURN;
        } else if ((rot_dir == 1) && (target_tilt < tilt)) {
            tilt -= JFG_CAM_YAW_FULL_TURN;
        }

        for (step_idx = 0; step_idx < delta_frames; step_idx++) {
            s32 cur_rot = (s32)arm_obj->rot_x;

            arm_obj->rot_x = (s16)(cur_rot + (((s32)arm_state->active_rot_x - cur_rot) >> 3));
            tilt += ((s32)arm_state->target_tilt - tilt) >> 4;
        }

        arm_state->tilt_angle = (s16)tilt;
    }

    rot_delta = (s32)arm_obj->rot_x - prev_rot_x;
    ang_vel = (delta_frames != 0) ? (rot_delta / delta_frames) : 0;
    abs_vel = (ang_vel < 0) ? -ang_vel : ang_vel;

    if (abs_vel < JFG_CAM_YAW_THRESHOLD) {
        if (arm_state->snd_active != 0U) {
            if (arm_state->snd_handle != 0) {
                jfgCamAmSndStop(arm_state->snd_handle);
            }
            amSndPlay(JFG_CAM_SND_SERVO_STOP, NULL);
            arm_state->snd_active = 0U;
        }
    } else {
        arm_state->snd_active = 1U;
        if (arm_state->snd_handle == 0) {
            amSndPlay(JFG_CAM_SND_SERVO_LOOP, &arm_state->snd_handle);
        }
        if (arm_state->snd_handle != 0) {
            f32 pitch = (f32)abs_vel / gMod135_menucamfacingtvcleanup_data_16;

            if (pitch > 1.0f) {
                pitch = 1.0f;
            }
            amSndSetPitchDirect(
                arm_state->snd_handle,
                jfgCamF32ToBits(pitch + JFG_CAM_SERVO_PITCH_BASE)
            );
        }
    }

    cur_tilt = (s32)arm_state->tilt_angle;
    if (cur_tilt < 0) {
        cur_tilt += JFG_CAM_YAW_HALF_TURN;
    }
    prev_tilt = (s32)arm_state->prev_tilt_angle;
    if (prev_tilt < 0) {
        prev_tilt += JFG_CAM_YAW_HALF_TURN;
    }

    trigger_step = 0;
    rot_dir = (s32)arm_state->rot_dir;
    if (rot_dir == 1) {
        s32 threshold = (s32)arm_state->trigger_tilt;

        if ((threshold >= prev_tilt) && (threshold < cur_tilt)) {
            trigger_step = 1;
        }
    } else if (rot_dir == -1) {
        s32 threshold = (s32)arm_state->trigger_tilt;

        if ((threshold < prev_tilt) && (threshold >= cur_tilt)) {
            trigger_step = 1;
        }
    }

    if (arm_state->force_update != 0U) {
        trigger_step = 1;
    }
    if (arm_state->init_phase == 1U) {
        trigger_step = 1;
        arm_state->init_phase = 2U;
    }

    if (trigger_step != 0) {
        const JfgMultiCharArmPoseTable *pose_table = jfgArmGetPoseTable();
        u8 mesh_offset;
        s32 frame_idx;

        if (arm_state->alt_pose_flag != 0U) {
            frame_idx = (s32)pose_table->alt_frames[(u32)(s32)arm_state->pose_idx & 7U];
            mesh_offset = 0U;
        } else {
            const JfgMultiCharArmPoseEntry *entry = &pose_table->entries[arm_state->pose_idx];

            mesh_offset = entry->mesh_offset;
            frame_idx = (s32)entry->frame_idx;
            if (arm_state->mode == JFG_ARM_MODE_ACTIVE) {
                frame_idx += 1;
            }
        }

        arm_obj->mesh_idx = (s8)(((s32)arm_obj->mesh_idx & 3) + (s32)mesh_offset);
        menucamfacingtvcleanup_step_1(obj_raw, (s16)(frame_idx << 8), JFG_ARM_TEX_TARGET_LIMIT);
    }

    arm_state->force_update = 0U;
    arm_state->prev_tilt_angle = arm_state->tilt_angle;
}

void multiCharArmSetStatus(
    OpaquePtr obj_raw,
    s32 mode,
    s32 pose_idx,
    s32 dir_cmd,
    s32 alt_pose_flag
) {
    JfgMultiCharArmObj *arm_obj = obj_raw;
    JfgMultiCharArmState *arm_state = arm_obj->state;

    if (dir_cmd == JFG_ARM_DIR_LEFT) {
        arm_state->rot_dir = -1;
        arm_state->target_tilt = (s16)((s32)arm_state->target_tilt - JFG_CAM_YAW_HALF_TURN);
    } else if (dir_cmd == JFG_ARM_DIR_RIGHT) {
        arm_state->rot_dir = 1;
        arm_state->target_tilt = (s16)((s32)arm_state->target_tilt + JFG_CAM_YAW_HALF_TURN);
    }

    if ((arm_state->mode == JFG_ARM_MODE_RAISED) && (mode == JFG_ARM_MODE_IDLE)) {
        if (arm_state->tilt_angle < 0) {
            arm_state->tilt_angle = (s16)((s32)arm_state->tilt_angle + JFG_CAM_YAW_HALF_TURN);
        }
    }

    if ((mode == JFG_ARM_MODE_ACTIVE) && (arm_state->mode == JFG_ARM_MODE_RAISED)) {
        arm_state->force_update = 1U;
        amSndPlay(JFG_CAM_SND_ARM_UP, NULL);
    } else if ((mode == JFG_ARM_MODE_RAISED) && (arm_state->mode == JFG_ARM_MODE_ACTIVE)) {
        arm_state->force_update = 1U;
        amSndPlay(JFG_CAM_SND_ARM_DOWN, NULL);
    }

    arm_state->pose_idx = (s8)pose_idx;
    arm_state->mode = (u8)mode;
    arm_state->alt_pose_flag = (u8)alt_pose_flag;
    if (arm_state->init_phase == 0U) {
        arm_state->init_phase = 1U;
    }
}

void menucamfacingtvcleanup_step_1(OpaquePtr obj_raw, s16 frame_fp8, s32 target_limit) {
    JfgMultiCharArmObj *arm_obj = obj_raw;
    JfgCamModelInst *model_inst = arm_obj->model_insts[arm_obj->mesh_idx];
    JfgCamTexAnim *tex_anims = model_inst->tex_anims;
    JfgCamModelDef *model_def = model_inst->model_def;
    s32 target_limit_fp8 = target_limit << 8;
    s16 cur_frame = frame_fp8;
    s16 *scroll_out;
    s32 anim_count;
    s32 anim_idx;

    if (tex_anims == NULL) {
        return;
    }

    scroll_out = model_inst->tex_scroll_banks[model_inst->active_scroll_bank];
    anim_count = (s32)model_def->tex_anim_count;

    for (anim_idx = 0; anim_idx < anim_count; anim_idx++) {
        JfgCamTexAnim *anim = &tex_anims[anim_idx];
        s32 flags_and_tex = anim->flags_and_tex;
        OpaquePtr tex_raw = model_def->textures[flags_and_tex & 0xFF].tex;
        const JfgCamTexHeader *tex = tex_raw;

        if (((flags_and_tex & JFG_ARM_TEX_ANIM_ENABLED) != 0) &&
            (target_limit_fp8 == (s32)tex->anim_frame_limit)) {
            anim->base_frame = cur_frame;
            if (anim->next_frame >= 0) {
                cur_frame = (s16)((s32)cur_frame + 0x100);
                if ((s32)cur_frame >= (s32)tex->anim_frame_limit) {
                    cur_frame = (s16)((s32)cur_frame - 0x100);
                }
                anim->next_frame = cur_frame;
            }
        }

        if (anim->next_frame >= 0) {
            *scroll_out++ = (s16)(((s32)anim->next_frame >> 8) * (s32)tex->entry_stride);
        }
        *scroll_out++ = (s16)(((s32)anim->base_frame >> 8) * (s32)tex->entry_stride);
    }
}

void multiCharArmGetTiltList(OpaquePtr obj_raw) {
    JfgMultiCharArmObj *arm_obj = obj_raw;
    s16 *tilt_list = jfgArmGetTiltListBuf();

    tilt_list[0] = 0x2008;
    tilt_list[1] = arm_obj->state->tilt_angle;
    tilt_list[2] = 0x2006;
    tilt_list[3] = 0;
    tilt_list[4] = 0x200A;
    tilt_list[5] = 0;
    tilt_list[6] = 0x1000;
}
