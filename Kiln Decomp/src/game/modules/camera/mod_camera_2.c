/* Hovership vehicle player control loop, physics clamping, audio pitch updates, and animation command emission. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b18.h"

static f32 jfgClampF32(f32 val, f32 min_val, f32 max_val) {
    if (val < min_val) {
        val = min_val;
    }
    if (val > max_val) {
        val = max_val;
    }
    return val;
}

static f32 jfgClampEnginePitch(f32 base_pitch, f32 pitch_scale, f32 max_pitch, f32 forward_vel) {
    f32 pitch = base_pitch - (forward_vel * pitch_scale);

    if (pitch < base_pitch) {
        pitch = base_pitch;
    }
    if (max_pitch < pitch) {
        pitch = max_pitch;
    }
    return pitch;
}

void hovershipControl(s16 *obj_raw, s32 frame_delta) {
    OpaquePtr obj_opaque = obj_raw;
    JfgHovershipObj *obj = obj_opaque;
    JfgHovershipState *state = obj->state;
    s16 ypr[3];
    Vec3f forward_dir;
    s32 ai_active = 0;
    f32 stick_mag;
    s16 target_yaw;
    f32 target_speed_mul;
    f32 damp_base;
    f32 *speed_mul_slot;
    f32 dt_f32;
    f32 lean_blend;
    s16 *anim_cmd;
    JfgHovershipModelInst *model_inst;
    s32 i;

    obj->runtime_flags = 0;
    jfgHovershipSetAnimCmdCursor(state->anim_cmd_buf);

    if ((s32)state->move_state != JFG_HOVERSHIP_MOVE_AIRBORNE) {
        state->prev_move_state = 0U;
    }

    if (state->disable_pad_timer > 0) {
        controlDisableJoypad(2);
    }

    if ((state->cam_flags_10D != 0U) ||
        (state->fade_block_1F9 != 0U) ||
        (state->fade_block_1FA != 0U) ||
        (state->fade_block_198 != 0U) ||
        (state->lock_flags_188 != 0U)) {
        controlDisableJoypad(1);
    }
    if ((s32)state->fade_block_1FA >= 2) {
        state->fade_block_1FA = 0U;
    }
    if ((s32)state->fade_block_198 >= 2) {
        state->fade_block_198 = 0U;
    }

    controlReadJoypad((s32)state->player_idx);
    controlMakeGravity(state);

    obj->vel.x = jfgClampF32(obj->vel.x, JFG_HOVERSHIP_VEL_MIN, JFG_HOVERSHIP_VEL_MAX);
    obj->vel.y = jfgClampF32(obj->vel.y, JFG_HOVERSHIP_VEL_Y_MIN, JFG_HOVERSHIP_VEL_Y_MAX);
    obj->vel.z = jfgClampF32(obj->vel.z, JFG_HOVERSHIP_VEL_MIN, JFG_HOVERSHIP_VEL_MAX);
    state->forward_vel = jfgClampF32(state->forward_vel, JFG_HOVERSHIP_VEL_MIN, JFG_HOVERSHIP_VEL_MAX);
    state->side_vel = jfgClampF32(state->side_vel, JFG_HOVERSHIP_VEL_MIN, JFG_HOVERSHIP_VEL_MAX);

    jfgHovershipControlFSUvels(obj, state);

    ypr[0] = (s16)-state->aim_yaw;
    ypr[1] = (s16)-obj->rot_y;
    ypr[2] = (s16)-obj->rot_z;
    forward_dir.x = 0.0f;
    forward_dir.y = -1.0f;
    forward_dir.z = 0.0f;
    mathOneFloatYPR(ypr, &forward_dir);
    state->forward_x = forward_dir.x;
    state->forward_y = forward_dir.y;
    state->forward_z = forward_dir.z;

    *jfgHovershipLeanTargetYawPtr() = 0;
    *jfgHovershipLeanTargetPitchPtr() = 0;

    if (((multiPlayerGame != 0U) && ((s32)multiGameType == JFG_HOVERSHIP_RACE_MULTI_TYPE)) || (racingInGame != 0U)) {
        ai_active = sprintAIJoypad((s32)state->player_idx, &controlXjoy, &controlYjoy, &controlKeys, &controlDkeys);
    }

    stick_mag = sqrtf((f32)((controlXjoy * controlXjoy) + (controlYjoy * controlYjoy)));
    if (stick_mag > JFG_HOVERSHIP_STICK_MAX) {
        stick_mag = JFG_HOVERSHIP_STICK_MAX;
    }

    if (stick_mag != 0.0f) {
        const JfgHovershipCamObj *cam = jfgHovershipCamObj();

        target_yaw = (s16)(Arctanf((f32)controlXjoy, (f32)(-controlYjoy)) - (s32)cam->rot_x);
        if (ai_active != 0) {
            target_yaw = (s16)(target_yaw + cam->rot_x);
        }
    } else {
        target_yaw = state->aim_yaw;
    }

    state->boost_timer = (s16)((s32)state->boost_timer - frame_delta);
    if ((s32)state->boost_timer >= JFG_HOVERSHIP_BOOST_THRESHOLD) {
        state->boost_state = JFG_HOVERSHIP_BOOST_STATE;
        if (stick_mag < JFG_HOVERSHIP_BOOST_STICK_MIN) {
            stick_mag = JFG_HOVERSHIP_BOOST_STICK_MIN;
        }
        if (((multiPlayerGame != 0U) || (racingInGame != 0U)) && (raceGameSingleScreen == 0)) {
            target_speed_mul = gMod053_hovershipcamera_data_2;
        } else {
            target_speed_mul = gMod053_hovershipcamera_data_3;
        }
        if (((multiPlayerGame == 0U) && (racingInGame == 0U)) || (sprintAIPlayer(state->player_idx) == 0)) {
            rumbleMax((s32)state->player_idx, JFG_HOVERSHIP_RUMBLE_STRENGTH, JFG_HOVERSHIP_RUMBLE_DURATION);
        }
        damp_base = 0.0f;
    } else {
        state->boost_state = 0;
        if (((multiPlayerGame != 0U) || (racingInGame != 0U)) && (raceGameSingleScreen == 0)) {
            target_speed_mul = gMod053_hovershipcamera_data_4;
        } else {
            target_speed_mul = gMod053_hovershipcamera_data_5;
        }
        damp_base = gMod053_hovershipcamera_data_6;
    }

    speed_mul_slot = &jfgHovershipSpeedMulTable()[(s32)state->player_idx];
    *speed_mul_slot += (target_speed_mul - *speed_mul_slot) * (1.0f - Powerf(damp_base, frame_delta));

    if (state->boost_timer < 0) {
        state->boost_timer = 0;
    }
    stick_mag *= *speed_mul_slot;

    if ((((s32)state->move_state == JFG_HOVERSHIP_MOVE_IDLE) ||
         ((s32)state->move_state == JFG_HOVERSHIP_MOVE_AIM_A) ||
         ((s32)state->move_state == JFG_HOVERSHIP_MOVE_AIM_B)) &&
        ((state->rig->ground_mask & state->ground_bit_532) == 0U) &&
        (state->lock_flags_188 == 0U)) {
        state->air_timer = (s8)((s32)state->air_timer + frame_delta);
        if ((s32)state->air_timer >= JFG_HOVERSHIP_AIR_TIMER_MAX) {
            state->prev_move_state = state->move_state;
            state->move_state = JFG_HOVERSHIP_MOVE_AIRBORNE;
            state->ground_y = obj->pos.y;
        }
    } else {
        state->air_timer = 0;
    }

    if ((state->rig->ground_mask & state->ground_bit_532) != 0U) {
        state->ground_y = obj->pos.y;
    }

    if (((s32)state->move_state != JFG_HOVERSHIP_MOVE_AIM_A) &&
        ((s32)state->move_state != JFG_HOVERSHIP_MOVE_AIM_B)) {
        controlUpdatePlayerAim(
            obj_opaque,
            state,
            JFG_HOVERSHIP_AIM_RANGE,
            JFG_HOVERSHIP_AIM_CONE_YAW,
            JFG_HOVERSHIP_AIM_CONE_PITCH,
            JFG_HOVERSHIP_AIM_LOCK_YAW,
            JFG_HOVERSHIP_AIM_LOCK_PITCH
        );
    } else {
        state->sniper_aim_flag = 1;
    }

    if ((s32)state->move_state != JFG_HOVERSHIP_MOVE_STATE_10) {
        controlFadePlayer(state, NULL, frame_delta);
    }

    if ((trackPolyHeight(obj->pos.x, obj->pos.z, &state->floor_height, JFG_HOVERSHIP_POLY_MASK) &
         JFG_HOVERSHIP_POLY_MASK) != 0) {
        f32 bottom_y = obj->pos.y - JFG_HOVERSHIP_FLOOR_MARGIN;

        if (bottom_y < state->floor_height) {
            state->floor_penetration = state->floor_height - bottom_y;
        } else {
            state->floor_penetration = 0.0f;
        }
    } else {
        state->floor_penetration = 0.0f;
    }

    if ((s32)obj->def->min_draw_dist < JFG_HOVERSHIP_MIN_DRAW_DIST) {
        obj->def->min_draw_dist = JFG_HOVERSHIP_MIN_DRAW_DIST;
    }

    dt_f32 = (f32)frame_delta;
    stick_mag = hovershipcamera_step_4(obj_raw, state, stick_mag, target_yaw);

    switch ((s32)state->move_state) {
    case JFG_HOVERSHIP_MOVE_IDLE:
    case JFG_HOVERSHIP_MOVE_AIRBORNE:
        hovershipcamera_step_1(obj_raw, state, stick_mag, target_yaw, dt_f32);
        break;
    case JFG_HOVERSHIP_MOVE_AIM_A:
    case JFG_HOVERSHIP_MOVE_AIM_B:
        hovershipcamera_step_2(obj_raw, state, stick_mag, target_yaw, dt_f32);
        break;
    case JFG_HOVERSHIP_MOVE_STATE_10:
        jfgHovershipStep3(obj_raw, state, stick_mag, target_yaw, dt_f32);
        break;
    default:
        break;
    }

    hovershipcamera_step_10(obj_raw, state, stick_mag, dt_f32);
    controlPlatform(obj_opaque, state, frame_delta);
    hovershipcamera_step_5(obj_raw, state, dt_f32);

    if (raceGameSingleScreen != 0) {
        if (state->direct_snd_handle == 0) {
            amSndPlay((s32)JFG_HOVERSHIP_ENGINE_SFX, &state->direct_snd_handle);
        }
        if (state->direct_snd_handle != 0) {
            f32 pitch = jfgClampEnginePitch(
                gMod053_hovershipcamera_data_7,
                gMod053_hovershipcamera_data_8,
                gMod053_hovershipcamera_data_9,
                state->forward_vel
            );

            amSndSetPitchDirect(state->direct_snd_handle, jfgHovershipF32ToS32Bits(pitch));
        }
    } else {
        if (state->xyz_snd_handle == 0) {
            amSndPlayXYZ(
                JFG_HOVERSHIP_ENGINE_SFX,
                jfgHovershipF32ToS32Bits(obj->pos.x),
                obj->pos.y,
                jfgHovershipF32ToS32Bits(obj->pos.z),
                1U,
                &state->xyz_snd_handle
            );
        }
        if (state->xyz_snd_handle != 0) {
            f32 pitch = jfgClampEnginePitch(
                gMod053_hovershipcamera_data_10,
                gMod053_hovershipcamera_data_11,
                gMod053_hovershipcamera_data_12,
                state->forward_vel
            );
            OpaquePtr snd_ptr = jfgHovershipS32ToOpaque(state->xyz_snd_handle);

            amSndSetXYZ(snd_ptr, obj->pos.x, obj->pos.y, obj->pos.z);
            amSndSetPitchXYZ(snd_ptr, (s32)(pitch * JFG_HOVERSHIP_PITCH_SCALE) & 0xFF);
        }
    }

    if (((s32)state->move_state != JFG_HOVERSHIP_MOVE_AIM_A) &&
        ((s32)state->move_state != JFG_HOVERSHIP_MOVE_AIM_B)) {
        hovershipcamera_step_8(obj_raw, state, frame_delta);
    }

    if (state->shield_obj != NULL) {
        invincibilityShieldTransform(
            state->shield_obj,
            JFG_HOVERSHIP_SHIELD_SX,
            JFG_HOVERSHIP_SHIELD_SY,
            JFG_HOVERSHIP_SHIELD_TIMER
        );
    }

    hovershipcamera_step_6(obj_raw, state, frame_delta);

    lean_blend = 1.0f - Powerf(gMod053_hovershipcamera_data_13, frame_delta);
    state->lean_yaw = dAngle(state->lean_yaw, *jfgHovershipLeanTargetYawPtr(), lean_blend);
    state->lean_pitch = dAngle(state->lean_pitch, *jfgHovershipLeanTargetPitchPtr(), lean_blend);

    anim_cmd = jfgHovershipGetAnimCmdCursor();
    anim_cmd[0] = 0x22;
    anim_cmd[1] = (s16)(-(state->lean_pitch >> 1));
    anim_cmd[2] = 0x1E;
    anim_cmd[3] = (s16)(state->lean_yaw * 2);
    anim_cmd[4] = 0x10;
    anim_cmd[5] = (s16)(s32)(state->anim_speed_14 * gMod053_hovershipcamera_data_14);
    anim_cmd[6] = 0x0A;
    anim_cmd[7] = (s16)(s32)(state->anim_speed_14 * gMod053_hovershipcamera_data_15);
    anim_cmd[8] = 0x1000;
    jfgHovershipSetAnimCmdCursor(&anim_cmd[9]);

    model_inst = obj->model_insts[(s32)obj->model_lod_idx];
    if ((model_inst != NULL) && (model_inst->anim_dirty != 0)) {
        OpaquePtr model_hdr = model_inst->model_hdr;
        f32 saved_pos_y = obj->pos.y;
        f32 anim_y_offset = state->anim_speed_14 * JFG_HOVERSHIP_ANIM_Y_SCALE;

        if (anim_y_offset > JFG_HOVERSHIP_ANIM_Y_MAX) {
            anim_y_offset = JFG_HOVERSHIP_ANIM_Y_MAX;
        }
        obj->pos.y = anim_y_offset + saved_pos_y;
        obj->rot_y = (s16)(obj->rot_y + state->lean_yaw);
        obj->rot_z = (s16)(obj->rot_z + state->lean_pitch);

        jfgHovershipGenAnimMatrices(model_inst, model_hdr, obj_opaque, state->squash_y, 0.0f);
        state->state_flags_540 = (u8)(state->state_flags_540 & (u8)(~JFG_HOVERSHIP_FLAG_540_CLEAR));
        lightObject(obj_opaque, model_inst, obj->light_ptr, model_inst->matrices[(s32)model_inst->mtx_buf_idx]);
        jfgHovershipStep9(model_hdr, model_inst, state, model_inst->anim_dirty);

        model_inst->anim_dirty = 0;
        obj->pos.y = saved_pos_y;
        obj->rot_y = (s16)(obj->rot_y - state->lean_yaw);
        obj->rot_z = (s16)(obj->rot_z - state->lean_pitch);
    }

    if (((multiPlayerGame != 0U) && ((s32)multiGameType == JFG_HOVERSHIP_RACE_MULTI_TYPE)) || (racingInGame != 0U)) {
        if ((jfgHovershipControlModeKeys()[0] & (u32)controlDkeys) != 0U) {
            sprintPlayerFire(obj_opaque, (s32)state->player_idx);
        }
    } else {
        hovershipcamera_step_11(obj_raw, state, frame_delta);
    }

    controlUpdateJetFlames(obj_opaque, state, 0, JFG_HOVERSHIP_JET_FLAME_IGNITE, frame_delta);
    hovershipcamera_step_7(obj_raw, state, frame_delta);

    if (state->invuln_flash_timer > 0) {
        state->invuln_flash_timer = (s8)((s32)state->invuln_flash_timer - frame_delta);
        obj->runtime_flags |= JFG_HOVERSHIP_RUNTIME_FLASH_FLAG;
    }

    partUpdateTriggers(obj_opaque, frame_delta);

    for (i = 0; i < 3; i++) {
        if (state->extra_snds[i] != NULL) {
            amSndSetXYZ(state->extra_snds[i], obj->pos.x, obj->pos.y, obj->pos.z);
        }
    }
}
