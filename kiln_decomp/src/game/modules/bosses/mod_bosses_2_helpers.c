/* Vela character movement/aim/animation helpers and Mantis jump-node helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b02.h"

void girlbosscontrol_step_1(s16 *obj_raw, s16 *ctrl_raw, s8 dt_frames) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = (OpaquePtr)ctrl_raw;
    f32 dt = (f32)dt_frames;
    s32 dt_int = (s32)dt;
    JfgGirlBossCharState *char_state = mainGetGameCharacter(ctrl->player_id, ctrl->char_slot);
    const JfgGirlControlModeKeyTable *mode_keys = jfgGirlGetControlModeKeys();
    s16 aim_yaw = 0;
    s16 aim_pitch = 0;
    s32 prev_yaw = 0;
    s32 clamped_yaw = 0;
    f32 aim_blend = 0.0f;
    s16 head_yaw = 0;
    s16 head_pitch = 0;

    ctrl->flags_576 = 0;
    ctrl->flags_13E = 0;

    if (char_state->current_weapon != JFG_GIRL_WEAPON_SNIPER &&
        (mode_keys->jump_key & (u32)controlDkeys) != 0U) {
        ctrl->move_state = JFG_GIRL_STATE_AIR;
        ctrl->ground_y_57C = obj->pos.y;
        obj->vel.y += 10.0f;
        girlbosscontrol_step_6(obj_raw, ctrl_raw, JFG_GIRL_ACT_JUMP, NULL);
        charSpeak(obj, 0);
    } else if ((controlKeys & JFG_GIRL_KEY_STRAFE_LEFT) != 0) {
        ctrl->strafe_speed -= gMod052_girlbosscontrol_data_4 * dt;
        if (ctrl->strafe_speed < -JFG_GIRL_STRAFE_MAX) {
            ctrl->strafe_speed = -JFG_GIRL_STRAFE_MAX;
        }
    } else if ((controlKeys & JFG_GIRL_KEY_STRAFE_RIGHT) != 0) {
        ctrl->strafe_speed += gMod052_girlbosscontrol_data_5 * dt;
        if (ctrl->strafe_speed > JFG_GIRL_STRAFE_MAX) {
            ctrl->strafe_speed = JFG_GIRL_STRAFE_MAX;
        }
    } else {
        ctrl->strafe_speed *= Powerf(jfgGirlBossFrictionFactor(), dt_int);
        if (ctrl->strafe_speed > gMod052_girlbosscontrol_data_6 &&
            ctrl->strafe_speed < gMod052_girlbosscontrol_data_7) {
            ctrl->strafe_speed = 0.0f;
        }
    }

    prev_yaw = (s32)(u16)ctrl->facing_yaw;
    ctrl->facing_yaw = obj->rot_x;

    if (gMod052_girlbosscontrol_bss_2 == 0) {
        if (jfgGirlControlGetManualAim(
                obj,
                ctrl,
                JFG_GIRL_AIM_H_RANGE,
                JFG_GIRL_AIM_H_RANGE,
                JFG_GIRL_AIM_V_MIN,
                JFG_GIRL_AIM_V_MAX,
                &aim_yaw,
                &aim_pitch,
                dt) != 0) {
            camSetZoom(ctrl->player_id, ctrl->zoom_factor);
        }
    } else {
        aim_yaw = ctrl->aim_yaw_1DC;
        aim_pitch = (s16)(ctrl->aim_pitch_1DE - ctrl->aim_pitch);
    }

    clamped_yaw = (s32)(u16)ctrl->facing_yaw;
    ctrl->facing_yaw = (s16)prev_yaw;

    if (clamped_yaw < prev_yaw && (prev_yaw - clamped_yaw) >= JFG_GIRL_YAW_HALF_TURN) {
        clamped_yaw += JFG_GIRL_YAW_FULL_TURN;
    }
    if (prev_yaw < clamped_yaw && (clamped_yaw - prev_yaw) >= JFG_GIRL_YAW_HALF_TURN) {
        prev_yaw += JFG_GIRL_YAW_FULL_TURN;
    }
    if (prev_yaw < clamped_yaw) {
        if ((clamped_yaw - prev_yaw) > JFG_GIRL_YAW_DELTA_MAX) {
            clamped_yaw = prev_yaw + JFG_GIRL_YAW_DELTA_MAX;
        }
    } else if ((prev_yaw - clamped_yaw) > JFG_GIRL_YAW_DELTA_MAX) {
        clamped_yaw = prev_yaw - JFG_GIRL_YAW_DELTA_MAX;
    }
    obj->rot_x = (s16)clamped_yaw;

    aim_blend = 1.0f - Powerf(gMod052_girlbosscontrol_data_8, dt_int);
    ctrl->aim_reticle_y = dAngle(ctrl->aim_reticle_y, aim_pitch, aim_blend);
    aim_pitch = (s16)(aim_pitch + ctrl->aim_pitch);
    ctrl->aim_yaw_1DC = dAngle(ctrl->aim_yaw_1DC, aim_yaw, aim_blend);
    ctrl->aim_pitch_1DE = dAngle(ctrl->aim_pitch_1DE, aim_pitch, aim_blend);
    ctrl->aim_reticle_x = dAngle(ctrl->aim_reticle_x, aim_yaw, aim_blend);
    ctrl->aim_reticle_1D0 = dAngle(ctrl->aim_reticle_1D0, aim_pitch, aim_blend);

    head_yaw = ctrl->aim_reticle_x;
    ctrl->world_yaw_1C6 = (s16)(head_yaw + obj->rot_x);
    ctrl->world_yaw_1CA = ctrl->world_yaw_1C6;
    ctrl->world_pitch_1C8 = (s16)(ctrl->aim_reticle_1D0 + obj->rot_y);
    ctrl->world_pitch_1CC = ctrl->world_pitch_1C8;

    head_pitch = ctrl->aim_reticle_1D0;
    if (ctrl->osc_timer_1F6 != 0) {
        s32 phase = (s16)(ctrl->osc_timer_1F6 << 12);
        head_pitch = (s16)(head_pitch + ((ctrl->osc_amp_1F7 * mathSin((u32)phase)) >> 8));
    }

    girlbosscontrol_step_4(head_pitch, head_yaw, ctrl->aim_pitch_1DE, ctrl->aim_yaw_1DC);
}

void girlbosscontrol_step_2(s16 *obj_raw, s16 *ctrl_raw, f32 dt) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = (OpaquePtr)ctrl_raw;

    if (obj->vel.y < 0.0f && obj->pos.y < ctrl->ground_y_57C) {
        ctrl->strafe_speed *= Powerf(gMod052_girlbosscontrol_data_9, (s32)dt);
        if (ctrl->strafe_speed > gMod052_girlbosscontrol_data_10 &&
            ctrl->strafe_speed < gMod052_girlbosscontrol_data_11) {
            ctrl->strafe_speed = 0.0f;
        }
    }
}

void girlbosscontrol_step_3(s16 *obj_raw, s16 *ctrl_raw, f32 dt) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = (OpaquePtr)ctrl_raw;

    obj->hitbox->hp = 0;
    mainPauseDisable(0xA);
    ctrl->strafe_speed *= Powerf(gMod052_girlbosscontrol_data_12, (s32)dt);
    ctrl->tilt_timer_19C = 0;
    if (obj->anim_frame == 1.0f) {
        controlFrozen(obj, jfgGirlControlAsBytePtr(ctrl));
    }
}

void girlbosscontrol_step_4(s16 pitch, s16 yaw, s16 aim_pitch, s16 aim_yaw) {
    s16 *cmd = jfgGirlTiltCursorGet();
    s32 half_pitch = pitch >> 1;

    cmd[0] = 0x12;
    cmd[1] = (s16)half_pitch;
    cmd[2] = 0x14;
    cmd[3] = yaw;
    cmd[4] = 0x06;
    cmd[5] = (s16)half_pitch;
    cmd[6] = 0x3C;
    cmd[7] = (s16)(aim_pitch - half_pitch);
    cmd[8] = 0x3E;
    cmd[9] = aim_yaw;
    jfgGirlTiltCursorSet(&cmd[10]);
}

s16 *girlbosscontrol_step_5(OpaquePtr ctrl_raw) {
    JfgGirlPlayerControl *ctrl = ctrl_raw;

    if (ctrl->strafe_speed < 0.0f) {
        return jfgGirlActionIdToS16Ptr(JFG_GIRL_ACT_STRAFE_LEFT);
    }
    if (ctrl->strafe_speed > 0.0f) {
        return jfgGirlActionIdToS16Ptr(JFG_GIRL_ACT_STRAFE_RIGHT);
    }
    return jfgGirlActionIdToS16Ptr(JFG_GIRL_ACT_IDLE);
}

void girlbosscontrol_step_6(s16 *obj_raw, s16 *ctrl_raw, s32 action_id, s16 *start_frame_raw) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = (OpaquePtr)ctrl_raw;
    u8 target_anim = 0;

    if (obj->cur_anim_id != JFG_GIRL_ACT_DEATH) {
        if (controlPlayerGunWeight(ctrl) != 0) {
            target_anim = sGirlBossAnimTable[action_id].armed_anim;
        } else {
            target_anim = sGirlBossAnimTable[action_id].unarmed_anim;
        }
        if ((s32)target_anim != (s32)obj->cur_anim_id) {
            objAnimSetMove(obj, (s8)target_anim, jfgGirlS16PtrBitsToF32(start_frame_raw));
        }
    }
}

void girlbosscontrol_step_7(s16 *obj_raw, s16 *ctrl_raw, f32 dt) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = (OpaquePtr)ctrl_raw;
    s32 cur_anim = (s32)obj->cur_anim_id;
    f32 anim_speed = sGirlBossAnimSpeeds[cur_anim];
    s32 action_id = cur_anim;
    f32 prev_frame = obj->anim_frame;
    f32 cur_frame = prev_frame;
    f32 next_frame = (anim_speed * dt) + cur_frame;

    switch (cur_anim) {
    case 16:
    case 28:
        action_id = jfgGirlActionIdFromS16Ptr(girlbosscontrol_step_5(ctrl));
        if (ctrl->strafe_speed != 0.0f) {
            cur_frame = 0.25f;
        }
        break;
    case 9:
    case 32:
        anim_speed *= -ctrl->strafe_speed;
        action_id = jfgGirlActionIdFromS16Ptr(girlbosscontrol_step_5(ctrl));
        if (ctrl->strafe_speed == 0.0f) {
            cur_frame = 0.0f;
        }
        break;
    case 10:
    case 33:
        anim_speed *= ctrl->strafe_speed;
        action_id = jfgGirlActionIdFromS16Ptr(girlbosscontrol_step_5(ctrl));
        if (ctrl->strafe_speed == 0.0f) {
            cur_frame = 0.0f;
        }
        break;
    case 22:
    case 49:
        if (next_frame >= 1.0f) {
            action_id = jfgGirlActionIdFromS16Ptr(girlbosscontrol_step_5(ctrl));
            cur_frame = 0.0f;
        }
        break;
    case 25:
        if (next_frame > 1.0f) {
            anim_speed = (1.0f - cur_frame) / dt;
        }
        break;
    case 26:
        if (next_frame > 1.0f) {
            anim_speed = (1.0f - cur_frame) / dt;
        }
        if (ctrl->input_lock_timer_56B == 0) {
            action_id = jfgGirlActionIdFromS16Ptr(girlbosscontrol_step_5(ctrl));
            cur_frame = 0.0f;
        }
        break;
    default:
        break;
    }

    objAnimDframe(obj, anim_speed, dt);
    charAnimSoundTick(obj, prev_frame, anim_speed);
    girlbosscontrol_step_6(obj_raw, ctrl_raw, action_id, jfgGirlF32ToS16PtrBits(cur_frame));
}

void girlbosscontrol_step_8(s16 *obj_raw, s16 *ctrl_raw, f32 dt) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = (OpaquePtr)ctrl_raw;
    f32 probe_y = obj->pos.y + gMod052_girlbosscontrol_data_13;
    BytePtr hit_heights_raw = NULL;
    BytePtr track_heights_raw = NULL;
    s32 hit_count = 0;
    s32 track_count = 0;
    f32 track_y = 0.0f;
    f32 hit_y = 0.0f;
    f32 ground_y = 0.0f;
    f32 height_diff = 0.0f;

    obj->vel.x = Cosf(ctrl->facing_yaw) * ctrl->strafe_speed;
    obj->vel.y -= controlchr_gravity * dt;
    obj->vel.z = Sinf((u32)(s32)ctrl->facing_yaw) * (-ctrl->strafe_speed);
    objMoveXYZ(obj, obj->vel.x * dt, obj->vel.y * dt, obj->vel.z * dt);

    if (ctrl->tether_obj != NULL) {
        JfgGirlBossTetherSetup *setup = ctrl->tether_obj->setup;
        f32 dx = (f32)setup->pos_x - obj->pos.x;
        f32 dz = (f32)setup->pos_z - obj->pos.z;
        f32 max_radius = (f32)(u32)setup->max_radius;
        f32 dist = sqrtf((dx * dx) + (dz * dz));

        if (max_radius < dist && dist > 0.0f) {
            f32 factor = (dist / max_radius) - 1.0f;
            objMoveXYZ(obj, dx * factor, 0.0f, dz * factor);
        }
    }

    hit_count = hitGetHeights(obj->pos.x, obj->pos.z, JFG_GIRL_HEIGHT_QUERY_RADIUS, &hit_heights_raw);
    track_count = trackGetHeights(obj->pos.x, obj->pos.z, JFG_GIRL_HEIGHT_QUERY_RADIUS, &track_heights_raw);
    if (track_count == 0 && hit_count == 0) {
        return;
    }

    track_y = jfgGirlSelectSurfaceY(track_heights_raw, track_count, probe_y);
    hit_y = jfgGirlSelectSurfaceY(hit_heights_raw, hit_count, probe_y);
    ground_y = (track_y < hit_y) ? hit_y : track_y;
    height_diff = obj->pos.y - ground_y;

    if (height_diff <= 0.0f) {
        if (ctrl->move_state == JFG_GIRL_STATE_AIR && obj->cur_anim_id == JFG_GIRL_ACT_FALL) {
            ctrl->input_lock_timer_56B = 0x0A;
            girlbosscontrol_step_6(obj_raw, ctrl_raw, JFG_GIRL_ACT_LAND, NULL);
        } else if (ctrl->move_state != JFG_GIRL_STATE_GROUND) {
            s32 land_action = jfgGirlActionIdFromS16Ptr(girlbosscontrol_step_5(ctrl));
            girlbosscontrol_step_6(obj_raw, ctrl_raw, land_action, NULL);
        }
        if (ctrl->move_state != JFG_GIRL_STATE_DEAD) {
            ctrl->move_state = JFG_GIRL_STATE_GROUND;
        }
        obj->vel.y = 0.0f;
        objMoveXYZ(obj, 0.0f, -height_diff, 0.0f);
    } else if (obj->cur_anim_id == JFG_GIRL_ACT_JUMP &&
               obj->pos.y < ctrl->ground_y_57C &&
               height_diff > JFG_GIRL_FALL_HEIGHT_THRESH) {
        girlbosscontrol_step_6(obj_raw, ctrl_raw, JFG_GIRL_ACT_FALL, NULL);
    } else if (height_diff > JFG_GIRL_FALL_HEIGHT_THRESH && ctrl->move_state != JFG_GIRL_STATE_AIR) {
        if (ctrl->move_state != JFG_GIRL_STATE_DEAD) {
            ctrl->move_state = JFG_GIRL_STATE_AIR;
        }
        girlbosscontrol_step_6(obj_raw, ctrl_raw, JFG_GIRL_ACT_FALL, NULL);
    }
}

void mantisEditMenu(s32 unused_arg) {
    (void)unused_arg;
}

s8 mantismissilefree_step_1(
    s32 prev_node,
    s32 target_node,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z,
    s16 *out_rx,
    s16 *out_ry
) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    Wave6aModsBossesJfgMantisObj *const *obj_list = jfgMantisGetObjList(&start_idx, &end_idx);
    s32 count = end_idx - start_idx;
    s32 i = 0;

    for (i = 0; i < count; i++) {
        Wave6aModsBossesJfgMantisObj *cand = obj_list[start_idx + i];
        if (cand->obj_type == JFG_MANTIS_NODE_OBJ_TYPE &&
            target_node == (s32)cand->state->node_id) {
            *out_x = cand->pos.x;
            *out_y = cand->pos.y;
            *out_z = cand->pos.z;
            *out_rx = cand->rot_x;
            *out_ry = cand->rot_y;
        }
    }

    if (prev_node == -1) {
        return JFG_MANTIS_DEFAULT_ACTION;
    }
    return sMantisJumpTransitionTable[prev_node][target_node];
}

s32 mantisJump(s16 *obj_raw, OpaquePtr state_raw, s32 target_node) {
    Wave6aModsBossesJfgMantisObj *obj = (OpaquePtr)obj_raw;
    Wave6aModsBossesJfgMantisState *state = state_raw;
    s8 jump_type = mantismissilefree_step_1(
        (s32)state->cur_node,
        target_node,
        &state->delta_pos.x,
        &state->delta_pos.y,
        &state->delta_pos.z,
        &state->delta_rot_x,
        &state->delta_rot_y
    );

    if (jump_type == -1) {
        return 0;
    }

    state->anim_action = jump_type;
    state->cur_node = (s8)target_node;
    objAnimSetMove(obj, (s8)sMantisAnimIds[(s32)state->anim_action], 0.0f);

    state->start_pos.x = obj->pos.x;
    state->delta_pos.x -= obj->pos.x;
    state->start_pos.y = obj->pos.y;
    state->delta_pos.y -= obj->pos.y;
    state->start_pos.z = obj->pos.z;
    state->delta_pos.z -= obj->pos.z;

    state->start_rot_x = obj->rot_x;
    state->delta_rot_x = (s16)mathDiffAngle((s32)obj->rot_x, (s32)state->delta_rot_x);
    state->start_rot_y = obj->rot_y;
    state->delta_rot_y = (s16)mathDiffAngle((s32)obj->rot_y, (s32)state->delta_rot_y);
    return 1;
}
