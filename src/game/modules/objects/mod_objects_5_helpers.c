/* Juno animation state machine and frame progression (mod_objects_5_helpers). */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b27.h"

static s32 boySelectIdleFidgetAnim(const JfgBoyB27Ctrl *ctrl) {
    if (ctrl->fade_block_1FA != 0U) {
        return JFG_BOY_B27_ANIM_FIDGET_MIN;
    }
    if ((ctrl->fade_block_1F9 != 0U) || (ctrl->aim_timer_1F4 != 0) || (ctrl->lock_flag_198 != 0U)) {
        return JFG_BOY_B27_ANIM_FIDGET_LOCK;
    }
    return mathRnd(JFG_BOY_B27_ANIM_FIDGET_MIN, JFG_BOY_B27_ANIM_FIDGET_MAX);
}

static s32 boySelectStrafeAnim(f32 strafe_vel) {
    return (strafe_vel < 0.0f) ? JFG_BOY_B27_ANIM_STRAFE_LEFT : JFG_BOY_B27_ANIM_STRAFE_RIGHT;
}

void boycontrol_step_17(s32 *obj_raw, s32 *ctrl_raw, f32 min_forward_vel, f32 dt) {
    JfgBoyB27Object *obj = jfgBoyB27AsObj(obj_raw);
    JfgBoyB27Ctrl *ctrl = jfgBoyB27AsCtrl(ctrl_raw);
    const f32 *anim_speed_table = jfgBoyB27GetAnimSpeedTable();
    f32 forward_vel = ctrl->forward_vel;
    f32 abs_forward = (forward_vel < 0.0f) ? -forward_vel : forward_vel;
    f32 strafe_vel = ctrl->side_vel;
    f32 abs_strafe = (strafe_vel < 0.0f) ? -strafe_vel : strafe_vel;
    f32 max_horiz_speed = (abs_forward < abs_strafe) ? abs_strafe : abs_forward;
    s8 cur_anim = obj->anim_id;
    s32 next_anim = (s32)cur_anim;
    f32 cur_frame = obj->anim_frame;
    f32 anim_progress = cur_frame;
    f32 prev_frame = cur_frame;
    f32 anim_speed = anim_speed_table[cur_anim];

    switch ((s32)cur_anim) {
    case JFG_BOY_B27_ANIM_IDLE:
    case JFG_BOY_B27_ANIM_IDLE_ALT_28:
    case JFG_BOY_B27_ANIM_IDLE_ALT_36:
        anim_speed *= max_horiz_speed;
        if (ctrl->walking_back != 0U) {
            next_anim = JFG_BOY_B27_ANIM_WALK_BACK;
        } else if (max_horiz_speed < gMod016_boycontrol_data_70) {
            next_anim = boySelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        } else if (abs_forward < abs_strafe) {
            next_anim = boySelectStrafeAnim(strafe_vel);
            anim_progress = JFG_BOY_B27_STRAFE_ANIM_PHASE;
        } else if (max_horiz_speed > JFG_BOY_B27_WALK_SPEED_THRESH) {
            next_anim = JFG_BOY_B27_ANIM_WALK;
        }
        break;

    case JFG_BOY_B27_ANIM_WALK:
    case JFG_BOY_B27_ANIM_WALK_ALT_29:
    case JFG_BOY_B27_ANIM_WALK_ALT_35:
        anim_speed *= max_horiz_speed;
        if (abs_forward < abs_strafe) {
            next_anim = boySelectStrafeAnim(strafe_vel);
            anim_progress = JFG_BOY_B27_STRAFE_ANIM_PHASE;
        } else if (max_horiz_speed < JFG_BOY_B27_WALK_SPEED_THRESH) {
            next_anim = JFG_BOY_B27_ANIM_IDLE;
        } else if (max_horiz_speed > JFG_BOY_B27_RUN_SPEED_THRESH) {
            next_anim = JFG_BOY_B27_ANIM_RUN;
        }
        break;

    case JFG_BOY_B27_ANIM_RUN:
    case JFG_BOY_B27_ANIM_RUN_ALT_30:
    case JFG_BOY_B27_ANIM_RUN_ALT_34:
        anim_speed *= max_horiz_speed;
        if (abs_forward < abs_strafe) {
            next_anim = boySelectStrafeAnim(strafe_vel);
            anim_progress = JFG_BOY_B27_STRAFE_ANIM_PHASE;
        } else if (max_horiz_speed < JFG_BOY_B27_RUN_SPEED_THRESH) {
            next_anim = JFG_BOY_B27_ANIM_WALK;
        }
        break;

    case JFG_BOY_B27_ANIM_WALK_BACK:
    case JFG_BOY_B27_ANIM_IDLE_ALT_26:
        anim_speed *= max_horiz_speed;
        if ((max_horiz_speed < gMod016_boycontrol_data_71) && (min_forward_vel <= forward_vel)) {
            next_anim = boySelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        } else if (abs_forward < abs_strafe) {
            next_anim = boySelectStrafeAnim(strafe_vel);
            anim_progress = JFG_BOY_B27_STRAFE_ANIM_PHASE;
        } else if (ctrl->walking_back == 0U) {
            next_anim = JFG_BOY_B27_ANIM_IDLE;
        }
        break;

    case JFG_BOY_B27_ANIM_CROUCH_IDLE:
    case JFG_BOY_B27_ANIM_CROUCH_ALT_44:
        anim_speed *= max_horiz_speed;
        if (max_horiz_speed < gMod016_boycontrol_data_72) {
            next_anim = JFG_BOY_B27_ANIM_CRAWL_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_CROUCH_HOLD:
        if ((cur_frame + (anim_speed * dt)) > JFG_BOY_B27_CROUCH_STOP_PHASE) {
            obj->anim_frame = JFG_BOY_B27_CROUCH_STOP_PHASE;
            anim_speed = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_STAND_FROM_CRAWL:
        if (cur_frame == JFG_BOY_B27_ANIM_END_PHASE) {
            next_anim = boycontrol_step_15(ctrl_raw);
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_STRAFE_LEFT:
    case JFG_BOY_B27_ANIM_STRAFE_RIGHT:
    case JFG_BOY_B27_ANIM_STRAFE_ALT_31:
    case JFG_BOY_B27_ANIM_STRAFE_ALT_32:
    case JFG_BOY_B27_ANIM_STRAFE_ALT_47:
    case JFG_BOY_B27_ANIM_STRAFE_ALT_48:
        anim_speed *= abs_strafe;
        if ((max_horiz_speed < gMod016_boycontrol_data_73) && (ctrl->strafe_active_56C == 0U)) {
            next_anim = boySelectIdleFidgetAnim(ctrl);
            anim_progress = 0.0f;
        } else if (abs_strafe < abs_forward) {
            if (ctrl->walking_back != 0U) {
                next_anim = JFG_BOY_B27_ANIM_WALK_BACK;
            } else if (abs_forward < JFG_BOY_B27_WALK_SPEED_THRESH) {
                next_anim = JFG_BOY_B27_ANIM_IDLE;
            } else {
                next_anim = (abs_forward < JFG_BOY_B27_RUN_SPEED_THRESH)
                    ? JFG_BOY_B27_ANIM_WALK
                    : JFG_BOY_B27_ANIM_RUN;
            }
            anim_progress = JFG_BOY_B27_STRAFE_ANIM_PHASE;
        }
        break;

    case JFG_BOY_B27_ANIM_STRAFE_R_FAST:
        if (ctrl->strafe_dir_584 != JFG_BOY_B27_STRAFE_FAST_RIGHT) {
            next_anim = JFG_BOY_B27_ANIM_AIM_CROUCH_FINISH;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_STRAFE_L_FAST:
        if (ctrl->strafe_dir_584 != JFG_BOY_B27_STRAFE_FAST_LEFT) {
            next_anim = JFG_BOY_B27_ANIM_AIM_CROUCH_FINISH;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_STRAFE_R_AIM:
        if (ctrl->strafe_dir_584 != JFG_BOY_B27_STRAFE_AIM_RIGHT) {
            next_anim = (max_horiz_speed < gMod016_boycontrol_data_74)
                ? JFG_BOY_B27_ANIM_CRAWL_IDLE
                : JFG_BOY_B27_ANIM_CROUCH_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_STRAFE_L_AIM:
        if (ctrl->strafe_dir_584 != JFG_BOY_B27_STRAFE_AIM_LEFT) {
            next_anim = (max_horiz_speed < gMod016_boycontrol_data_75)
                ? JFG_BOY_B27_ANIM_CRAWL_IDLE
                : JFG_BOY_B27_ANIM_CROUCH_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_AIM_CROUCH_FAST:
        anim_progress = 0.0f;
        if (((u32)controlKeys & JFG_BOY_B27_KEY_AIM_HOLD) != 0U) {
            anim_speed *= 2.0f;
        }
        if (gMod016_boycontrol_data_76 < cur_frame) {
            next_anim = JFG_BOY_B27_ANIM_AIM_CROUCH_FINISH;
        }
        break;

    case JFG_BOY_B27_ANIM_AIM_CROUCH_FINISH:
    case JFG_BOY_B27_ANIM_CROUCH_ALT_33:
        if (gMod016_boycontrol_data_77 < max_horiz_speed) {
            next_anim = JFG_BOY_B27_ANIM_CROUCH_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_TURN_OR_BRAKE:
        if (ctrl->turn_anim_state == 0) {
            next_anim = boycontrol_step_15(ctrl_raw);
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_FIDGET_MIN:
    case JFG_BOY_B27_ANIM_FIDGET_17:
    case JFG_BOY_B27_ANIM_FIDGET_LOCK:
    case JFG_BOY_B27_ANIM_FIDGET_MAX:
    case JFG_BOY_B27_ANIM_FIDGET_20:
    case JFG_BOY_B27_ANIM_FIDGET_27:
    case JFG_BOY_B27_ANIM_FIDGET_45:
        if ((cur_frame + (anim_speed * dt)) > JFG_BOY_B27_ANIM_END_PHASE) {
            if (ctrl->fade_block_1FA != 0U) {
                obj->anim_id = JFG_BOY_B27_ANIM_NONE;
                next_anim = JFG_BOY_B27_ANIM_FIDGET_MIN;
            } else if ((ctrl->fade_block_1F9 != 0U) ||
                       (ctrl->aim_timer_1F4 != 0) ||
                       (ctrl->lock_flag_198 != 0U)) {
                obj->anim_id = JFG_BOY_B27_ANIM_NONE;
                next_anim = JFG_BOY_B27_ANIM_FIDGET_LOCK;
            } else {
                next_anim = mathRnd(JFG_BOY_B27_ANIM_FIDGET_MIN, JFG_BOY_B27_ANIM_FIDGET_MAX);
            }
            anim_progress = 0.0f;
        }
        if (gMod016_boycontrol_data_78 < max_horiz_speed) {
            next_anim = (ctrl->walking_back != 0U) ? JFG_BOY_B27_ANIM_WALK_BACK : JFG_BOY_B27_ANIM_IDLE;
            anim_progress = JFG_BOY_B27_STRAFE_ANIM_PHASE;
        }
        break;

    case JFG_BOY_B27_ANIM_LAND_ACTION:
    case JFG_BOY_B27_ANIM_LAND_ACTION_ALT_46:
        if (gMod016_boycontrol_data_79 < cur_frame) {
            u8 move_state = ctrl->move_state;

            if ((move_state == JFG_BOY_B27_STATE_WALK) || (move_state == JFG_BOY_B27_STATE_AIM_LOCK)) {
                next_anim = JFG_BOY_B27_ANIM_AIM_CROUCH_FINISH;
            } else {
                next_anim = boycontrol_step_15(ctrl_raw);
            }
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_CRAWL_IDLE:
        if (gMod016_boycontrol_data_80 < max_horiz_speed) {
            next_anim = JFG_BOY_B27_ANIM_CROUCH_IDLE;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_SWIM_TREAD: {
        f32 swim_thresh = gMod016_boycontrol_data_81;

        if ((swim_thresh < max_horiz_speed) || (swim_thresh < obj->vel.y)) {
            next_anim = JFG_BOY_B27_ANIM_SWIM_MOVE;
        }
        break;
    }

    case JFG_BOY_B27_ANIM_SWIM_MOVE: {
        f32 swim_thresh = gMod016_boycontrol_data_82;

        anim_speed *= max_horiz_speed;
        if ((max_horiz_speed < swim_thresh) && (obj->vel.y < swim_thresh)) {
            next_anim = JFG_BOY_B27_ANIM_SWIM_TREAD;
        }
        break;
    }

    case JFG_BOY_B27_ANIM_TELEPORT_POSE:
        if (ctrl->fade_block_1FA == 0U) {
            next_anim = boycontrol_step_15(ctrl_raw);
            anim_progress = 0.0f;
        } else {
            f32 trigger_phase = gMod016_boycontrol_data_83;

            if ((cur_frame < trigger_phase) && (trigger_phase <= (cur_frame + (anim_speed * dt)))) {
                gMod016_boycontrol_bss_5 = 1;
            }
        }
        break;

    case JFG_BOY_B27_ANIM_LEDGE_PULL_UP:
        if ((cur_frame + (anim_speed * dt)) > JFG_BOY_B27_ANIM_END_PHASE) {
            next_anim = JFG_BOY_B27_ANIM_FALL;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_LEDGE_CLIMB:
        if ((cur_frame + (anim_speed * dt)) > JFG_BOY_B27_ANIM_END_PHASE) {
            next_anim = JFG_BOY_B27_ANIM_LEDGE_GRAB;
            anim_progress = 0.0f;
        }
        break;

    case JFG_BOY_B27_ANIM_SIDEKICK_LOCK:
        if ((ctrl->lock_flag_19F == 0U) && (ctrl->cam_flags_10D == 0U)) {
            next_anim = boycontrol_step_15(ctrl_raw);
            anim_progress = 0.0f;
        }
        break;

    default:
        break;
    }

    objAnimDframe(obj_raw, anim_speed, dt);
    charAnimSoundTick(obj_raw, prev_frame, anim_speed);
    boycontrol_step_2(obj_raw, ctrl_raw, prev_frame, anim_speed);
    boycontrol_step_16(obj_raw, ctrl_raw, next_anim, anim_progress);
}
