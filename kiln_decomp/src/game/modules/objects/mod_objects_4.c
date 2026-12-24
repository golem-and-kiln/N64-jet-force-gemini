/* Vela player animation state machine, rig transitions, and frame advancement. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b22.h"

static s32 girlSelectIdleFidgetAnim(const Wave8ModsObjectsJfgGirlPlayerControlV2 *ctrl) {
    if ((ctrl->fade_block_1FA != 0U) || (ctrl->fade_block_1F9 != 0U) || (ctrl->fade_block_198 != 0U)) {
        return JFG_GIRL_ANIM_FIDGET_BASE;
    }
    return mathRnd(JFG_GIRL_ANIM_FIDGET_BASE, JFG_GIRL_ANIM_FIDGET_MAX);
}

static s32 girlSelectStrafeAnim(f32 strafe_vel) {
    if (strafe_vel < 0.0f) {
        return JFG_GIRL_ANIM_STRAFE_LEFT;
    }
    return JFG_GIRL_ANIM_STRAFE_RIGHT;
}

void girlcontrol_step_16(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 anim_state, f32 anim_progress) {
    JfgGirlPlayerObj *player_obj = obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControlV2 *ctrl = ctrl_raw;
    const JfgGirlAnimEntry *anim_table = jfgGirlGetAnimTable();
    u8 target_anim;
    u8 rig_idx;

    if (ctrl->held_obj != NULL) {
        target_anim = anim_table[anim_state].heavy_anim;
        rig_idx = anim_table[target_anim].default_rig;
    } else if ((ctrl->target_lock_flag != 0) && (controlPlayerGunWeight(ctrl) != 0)) {
        target_anim = anim_table[anim_state].lock_heavy_anim;
        rig_idx = anim_table[target_anim].lock_heavy_rig;
    } else if (controlPlayerGunWeight(ctrl) != 0) {
        target_anim = anim_table[anim_state].heavy_anim;
        rig_idx = anim_table[target_anim].default_rig;
    } else {
        target_anim = anim_table[anim_state].light_anim;
        rig_idx = anim_table[target_anim].default_rig;
    }

    if ((s32)target_anim != (s32)player_obj->anim_idx) {
        objAnimSetMove(player_obj, (s8)target_anim, anim_progress);
        gMod015_girlcontrol_bss_6 += 1;
    }

    controlSetTransition(
        jfgGirlPtrToWord(player_obj),
        ctrl,
        jfgGirlPtrToWord(&gMod015_girlcontrol_data_1),
        (s32)rig_idx
    );
}

void girlcontrol_step_17(OpaquePtr obj_raw, OpaquePtr ctrl_raw, f32 min_forward_vel, f32 dt) {
    JfgGirlPlayerObj *player_obj = obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControlV2 *ctrl = ctrl_raw;
    const f32 *anim_speed_table = jfgGirlGetAnimSpeedTable();
    f32 forward_vel = ctrl->forward_vel;
    f32 abs_forward = (forward_vel < 0.0f) ? -forward_vel : forward_vel;
    f32 strafe_vel = ctrl->strafe_speed;
    f32 abs_strafe = (strafe_vel < 0.0f) ? -strafe_vel : strafe_vel;
    f32 vel_y = player_obj->vel.y;
    f32 abs_vel_y = (vel_y < 0.0f) ? -vel_y : vel_y;
    f32 max_horiz_speed = (abs_forward < abs_strafe) ? abs_strafe : abs_forward;
    s8 cur_anim = player_obj->anim_idx;
    s32 next_anim = (s32)cur_anim;
    f32 cur_frame = player_obj->anim_frame;
    f32 anim_progress = cur_frame;
    f32 prev_frame = cur_frame;
    f32 anim_speed = anim_speed_table[cur_anim];

    switch ((s32)cur_anim) {
    case 0:
    case 29:
    case 38:
        anim_speed *= max_horiz_speed;
        if (ctrl->walking_back != 0U) {
            next_anim = JFG_GIRL_ANIM_WALK_BACK;
        } else if (max_horiz_speed < gMod015_girlcontrol_data_73) {
            next_anim = girlSelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        } else if (abs_forward < abs_strafe) {
            next_anim = girlSelectStrafeAnim(strafe_vel);
            anim_progress = JFG_GIRL_STRAFE_ANIM_PHASE;
        } else if (max_horiz_speed > JFG_GIRL_WALK_SPEED_THRESH) {
            next_anim = JFG_GIRL_ANIM_WALK;
        }
        break;

    case 1:
    case 30:
    case 39:
        anim_speed *= max_horiz_speed;
        if (abs_forward < abs_strafe) {
            next_anim = girlSelectStrafeAnim(strafe_vel);
            anim_progress = JFG_GIRL_STRAFE_ANIM_PHASE;
        } else if (max_horiz_speed < JFG_GIRL_WALK_SPEED_THRESH) {
            next_anim = JFG_GIRL_ANIM_IDLE;
        } else if (max_horiz_speed > JFG_GIRL_RUN_SPEED_THRESH) {
            next_anim = JFG_GIRL_ANIM_RUN;
        }
        break;

    case 2:
    case 31:
    case 40:
        anim_speed *= max_horiz_speed;
        if (abs_forward < abs_strafe) {
            next_anim = girlSelectStrafeAnim(strafe_vel);
            anim_progress = JFG_GIRL_STRAFE_ANIM_PHASE;
        } else if (max_horiz_speed < JFG_GIRL_RUN_SPEED_THRESH) {
            next_anim = JFG_GIRL_ANIM_WALK;
        }
        break;

    case 3:
    case 27:
    case 41:
        anim_speed *= max_horiz_speed;
        if ((max_horiz_speed < gMod015_girlcontrol_data_74) && (min_forward_vel <= forward_vel)) {
            next_anim = girlSelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        } else if (abs_forward < abs_strafe) {
            next_anim = girlSelectStrafeAnim(strafe_vel);
            anim_progress = JFG_GIRL_STRAFE_ANIM_PHASE;
        } else if (ctrl->walking_back == 0U) {
            next_anim = JFG_GIRL_ANIM_IDLE;
        }
        break;

    case 4:
        anim_speed *= max_horiz_speed;
        if (max_horiz_speed < gMod015_girlcontrol_data_75) {
            next_anim = JFG_GIRL_ANIM_CLIMB_DROP;
            anim_progress = 0.0f;
        }
        break;

    case 5:
        if ((cur_frame + (anim_speed * dt)) > JFG_GIRL_CROUCH_STOP_PHASE) {
            player_obj->anim_frame = JFG_GIRL_CROUCH_STOP_PHASE;
            anim_speed = 0.0f;
        }
        break;

    case 8:
        if (cur_frame == JFG_GIRL_ANIM_END_PHASE) {
            next_anim = (s32)girlcontrol_step_15(ctrl);
            anim_progress = 0.0f;
        }
        break;

    case 9:
    case 10:
    case 32:
    case 33:
    case 42:
    case 43:
        anim_speed *= abs_strafe;
        if ((max_horiz_speed < gMod015_girlcontrol_data_76) && (ctrl->sprint_lock_56C == 0U)) {
            next_anim = girlSelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        } else if (abs_strafe < abs_forward) {
            if (ctrl->walking_back != 0U) {
                next_anim = JFG_GIRL_ANIM_WALK_BACK;
            } else if (abs_forward < JFG_GIRL_WALK_SPEED_THRESH) {
                next_anim = JFG_GIRL_ANIM_IDLE;
            } else {
                next_anim = (abs_forward < JFG_GIRL_RUN_SPEED_THRESH)
                    ? JFG_GIRL_ANIM_WALK
                    : JFG_GIRL_ANIM_RUN;
            }
            anim_progress = JFG_GIRL_STRAFE_ANIM_PHASE;
        }
        break;

    case 11:
        if (ctrl->climb_dir_584 != JFG_GIRL_CLIMB_DIR_2) {
            next_anim = JFG_GIRL_ANIM_CLIMB_FINISH;
            anim_progress = 0.0f;
        }
        break;

    case 50:
        if (ctrl->climb_dir_584 != JFG_GIRL_CLIMB_DIR_1) {
            next_anim = JFG_GIRL_ANIM_CLIMB_FINISH;
            anim_progress = 0.0f;
        }
        break;

    case 12:
        if (ctrl->climb_dir_584 != JFG_GIRL_CLIMB_DIR_4) {
            next_anim = JFG_GIRL_ANIM_CLIMB_IDLE;
            if (max_horiz_speed < gMod015_girlcontrol_data_77) {
                next_anim = JFG_GIRL_ANIM_CLIMB_DROP;
            }
            anim_progress = 0.0f;
        }
        break;

    case 51:
        if (ctrl->climb_dir_584 != JFG_GIRL_CLIMB_DIR_3) {
            next_anim = JFG_GIRL_ANIM_CLIMB_IDLE;
            if (max_horiz_speed < gMod015_girlcontrol_data_78) {
                next_anim = JFG_GIRL_ANIM_CLIMB_DROP;
            }
            anim_progress = 0.0f;
        }
        break;

    case 13:
        if ((controlKeys & JFG_GIRL_KEY_FAST_CLIMB) != 0) {
            anim_speed *= 2.0f;
        }
        if (gMod015_girlcontrol_data_79 < cur_frame) {
            next_anim = JFG_GIRL_ANIM_CLIMB_FINISH;
        }
        anim_progress = 0.0f;
        break;

    case 14:
    case 34:
        if (gMod015_girlcontrol_data_80 < max_horiz_speed) {
            next_anim = JFG_GIRL_ANIM_CLIMB_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case 15:
        if (ctrl->turn_anim_state == 0) {
            next_anim = JFG_GIRL_ANIM_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 28:
        if ((cur_frame + (anim_speed * dt)) > JFG_GIRL_ANIM_END_PHASE) {
            player_obj->anim_idx = JFG_GIRL_ANIM_NONE;
            next_anim = girlSelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        }
        if (gMod015_girlcontrol_data_81 < max_horiz_speed) {
            next_anim = (ctrl->walking_back != 0U) ? JFG_GIRL_ANIM_WALK_BACK : JFG_GIRL_ANIM_IDLE;
            anim_progress = JFG_GIRL_STRAFE_ANIM_PHASE;
        }
        break;

    case 22:
    case 49:
        if (gMod015_girlcontrol_data_82 < cur_frame) {
            u8 move_state = ctrl->move_state;

            if ((move_state == JFG_GIRL_MOVE_STATE_WALK) || (move_state == JFG_GIRL_MOVE_STATE_SWIM)) {
                next_anim = JFG_GIRL_ANIM_CLIMB_FINISH;
            } else {
                next_anim = (s32)girlcontrol_step_15(ctrl);
            }
            anim_progress = 0.0f;
        }
        break;

    case 23:
        if (gMod015_girlcontrol_data_83 < max_horiz_speed) {
            next_anim = JFG_GIRL_ANIM_CLIMB_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case 44: {
        f32 swim_thresh = gMod015_girlcontrol_data_84;
        JfgGirlAnimModelSlot *model_slot = player_obj->models[player_obj->model_idx];

        if (((swim_thresh < max_horiz_speed) || (swim_thresh < vel_y)) && (model_slot->blend_step_5E == 0)) {
            next_anim = JFG_GIRL_ANIM_SWIM_MOVE;
            anim_progress = 0.0f;
        } else if (ctrl->swim_flag_1FB != 0U) {
            next_anim = JFG_GIRL_ANIM_SWIM_DIVE;
            anim_progress = 0.0f;
        } else if (abs_vel_y > JFG_GIRL_FALL_RATE_THRESH) {
            anim_speed *= abs_vel_y;
        }
        break;
    }

    case 52: {
        f32 swim_thresh = gMod015_girlcontrol_data_85;
        JfgGirlAnimModelSlot *model_slot = player_obj->models[player_obj->model_idx];

        if (((swim_thresh < max_horiz_speed) || (swim_thresh < vel_y)) && (model_slot->blend_step_5E == 0)) {
            next_anim = JFG_GIRL_ANIM_SWIM_MOVE;
            anim_progress = 0.0f;
        } else if (ctrl->swim_flag_1FB == 0U) {
            next_anim = JFG_GIRL_ANIM_SWIM_TREAD;
            anim_progress = 0.0f;
        } else if (abs_vel_y > JFG_GIRL_FALL_RATE_THRESH) {
            anim_speed *= abs_vel_y;
        }
        break;
    }

    case 45: {
        JfgGirlAnimModelSlot *model_slot = player_obj->models[player_obj->model_idx];

        if ((max_horiz_speed < JFG_GIRL_SWIM_STOP_THRESH) && (vel_y < JFG_GIRL_SWIM_STOP_THRESH) &&
            (model_slot->blend_step_5E == 0)) {
            next_anim = (ctrl->swim_flag_1FB != 0U) ? JFG_GIRL_ANIM_SWIM_DIVE : JFG_GIRL_ANIM_SWIM_TREAD;
            anim_progress = 0.0f;
        } else if (max_horiz_speed < abs_vel_y) {
            anim_speed *= abs_vel_y;
        } else {
            anim_speed *= max_horiz_speed;
        }
        break;
    }

    case 36:
        if ((cur_frame + (anim_speed * dt)) > JFG_GIRL_ANIM_END_PHASE) {
            next_anim = JFG_GIRL_ANIM_ROLL_END;
            anim_progress = 0.0f;
        }
        break;

    case 37:
        if ((cur_frame + (anim_speed * dt)) > JFG_GIRL_ANIM_END_PHASE) {
            next_anim = JFG_GIRL_ANIM_FLIP_END;
            anim_progress = 0.0f;
        }
        break;

    case 47:
        if ((ctrl->transformer_active == 0U) && (ctrl->robot_active_10D == 0U)) {
            next_anim = (s32)girlcontrol_step_15(ctrl);
            anim_progress = 0.0f;
        }
        break;

    case 48:
        if (ctrl->fade_block_1FA == 0U) {
            next_anim = (s32)girlcontrol_step_15(ctrl);
            anim_progress = 0.0f;
        } else {
            f32 step_trigger = gMod015_girlcontrol_data_86;

            if ((cur_frame < step_trigger) && (step_trigger <= (cur_frame + (anim_speed * dt)))) {
                gMod015_girlcontrol_bss_5 = 1;
            }
        }
        break;

    default:
        break;
    }

    objAnimDframe(player_obj, anim_speed, dt);
    charAnimSoundTick(player_obj, prev_frame, anim_speed);
    girlcontrol_step_4(player_obj, ctrl, prev_frame, anim_speed);
    girlcontrol_step_16(player_obj, ctrl, next_anim, anim_progress);
}
