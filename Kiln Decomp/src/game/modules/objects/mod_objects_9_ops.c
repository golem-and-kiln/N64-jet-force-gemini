/* Mr. Hints NPC AI state machine controller and per-hint seen bitmask helpers. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b36.h"

void mrhintsControl(s16 *obj_raw, s32 dt) {
    OpaquePtr obj_opaque = obj_raw;
    JfgMrHintsObj *obj = obj_opaque;
    JfgMrHintsState *state = obj->state;
    const JfgMrHintsConfig *config;
    const JfgMrHintsAnimEntry *anim_table;
    JfgMrHintsHitbox *hitbox;
    JfgMrHintsObj *player = NULL;
    f32 dt_f = (f32)dt;
    s16 force_end_talk = 0;

    if (obj->runtime_flags == 0) {
        objFreeObject(obj_opaque);
        return;
    }

    config = jfgMrHintsLookupConfig(obj->obj_type);
    anim_table = config->anim_table;

    obj->rot_x = (s16)(obj->rot_x - config->rot_x_offset);
    obj->flags_84 = 0;

    hitbox = obj->hitbox;
    if (hitbox->health < JFG_MRHINTS_HP_ALIVE_MIN) {
        u8 cur_mode = state->mode;

        if ((cur_mode != JFG_MRHINTS_MODE_HIT_A) && (cur_mode != JFG_MRHINTS_MODE_HIT_B)) {
            if ((cur_mode == JFG_MRHINTS_MODE_IDLE) ||
                (cur_mode == JFG_MRHINTS_MODE_TURN) ||
                (cur_mode == JFG_MRHINTS_MODE_STATIONARY) ||
                (cur_mode == JFG_MRHINTS_MODE_FIDGET_A) ||
                (cur_mode == JFG_MRHINTS_MODE_FIDGET_B) ||
                (cur_mode == JFG_MRHINTS_MODE_FIDGET_C) ||
                (cur_mode == JFG_MRHINTS_MODE_SLEEP)) {
                s8 react_mode = config->hit_react_modes[hitbox->hint_group_31];
                u32 hit_flag = (u32)hitbox->flags_08 & JFG_MRHINTS_HIT_REACT_FLAG;

                state->talked_once = 1U;
                switch ((s32)react_mode) {
                case 0:
                    state->mode = (hit_flag == 0U) ? JFG_MRHINTS_MODE_HIT_A : JFG_MRHINTS_MODE_HIT_B;
                    break;
                case 1:
                    state->mode = (hit_flag == 0U) ? JFG_MRHINTS_MODE_HIT_B : JFG_MRHINTS_MODE_HIT_A;
                    break;
                default:
                    state->mode = (mathRnd(1, 10) < 6) ? JFG_MRHINTS_MODE_HIT_B : JFG_MRHINTS_MODE_HIT_A;
                    break;
                }
                state->target_speed = anim_table[state->mode].move_speed;
                objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, 0.0f);
            }
        }
        hitbox->health = JFG_MRHINTS_HP_ALIVE_MIN;
    }

    if ((state->trigger_count < 2U) &&
        (state->returning_home == 0U) &&
        ((state->mode == JFG_MRHINTS_MODE_IDLE) ||
         (state->mode == JFG_MRHINTS_MODE_TURN) ||
         (state->mode == JFG_MRHINTS_MODE_FIDGET_B) ||
         (state->mode == JFG_MRHINTS_MODE_FIDGET_C))) {
        player = jfgMrHintsGetPlayerObj(0);
        if ((player != NULL) && (player->hitbox != NULL) && (player->hitbox->health >= JFG_MRHINTS_HP_ALIVE_MIN)) {
            JfgMrHintsPlayerState *player_ctrl = player->state;
            f32 dx = obj->pos.x - player->pos.x;
            f32 dy = player->pos.y - obj->pos.y;
            f32 dz = obj->pos.z - player->pos.z;
            f32 dist_xz_sq = (dx * dx) + (dz * dz);
            s16 rel_yaw = (s16)((Arctanf(dx, dz) - (s32)player->rot_x) - JFG_MRHINTS_ANGLE_HALF);

            if ((dist_xz_sq < (state->talk_radius * state->talk_radius)) &&
                (state->talk_min_dy < dy) &&
                (dy < state->talk_max_dy) &&
                (rel_yaw >= JFG_MRHINTS_FOV_APPROACH_MIN) &&
                (rel_yaw < JFG_MRHINTS_FOV_APPROACH_MAX) &&
                (((mrhintsinit_step_1(state) != 0) && (state->talked_once == 0U)) ||
                 (((joyGetPressed(0) & JFG_MRHINTS_JOY_TALK_BTN) != 0U) && (player_ctrl->move_state != JFG_MRHINTS_PLAYER_JETPACK)))) {
                state->mode = JFG_MRHINTS_MODE_TURN_APPROACH;
                state->target_speed = anim_table[JFG_MRHINTS_MODE_TURN_APPROACH].move_speed;
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TURN_APPROACH].anim_id, obj->anim_frame);
                player_ctrl->fade_block_1F9 = 1;
                if (player_ctrl->hint_timer_5C8 < JFG_MRHINTS_PAUSE_TICKS) {
                    player_ctrl->hint_timer_5C8 = JFG_MRHINTS_PAUSE_TICKS;
                }
                mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
                mrhintsinit_step_2(state);
                if (state->wander_radius != 0.0f) {
                    state->trigger_count = (u8)(state->trigger_count + 1U);
                }
            } else {
                player = NULL;
            }
        }
    }

    switch ((s32)state->mode) {
    case JFG_MRHINTS_MODE_IDLE: {
        f32 dx_home = state->home_x - obj->pos.x;
        f32 dz_home = state->home_z - obj->pos.z;
        f32 home_dist_sq = (dx_home * dx_home) + (dz_home * dz_home);

        if (state->timer_30 >= 0x1F) {
            state->timer_30 = 0x1E;
        } else if (state->timer_30 > 0) {
            state->timer_30 = (s8)(state->timer_30 - dt);
        }

        if (obj->active_flag_93 != 0U) {
            state->mode = JFG_MRHINTS_MODE_SLEEP;
            state->next_state = JFG_MRHINTS_MODE_IDLE;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_SLEEP].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_SLEEP].anim_id, 0.0f);
        } else if (state->returning_home != 0U) {
            if ((home_dist_sq < JFG_MRHINTS_HOME_ARRIVE_SQ) || (dt >= (s32)state->return_timer)) {
                state->returning_home = 0U;
                state->return_timer = 0U;
                state->timer_30 = 0x3C;
            } else {
                state->return_timer = (u8)((s32)state->return_timer - dt);
            }
        } else if (state->trigger_count >= 2U) {
            state->returning_home = 1U;
            state->trigger_count = 0U;
            state->return_timer = 0xF0U;
            mrhintsinit_step_5(obj_raw, state, jfgMrHintsAnimTableToS16Ptr(anim_table));
        } else if ((state->wander_radius_sq < home_dist_sq) && (state->timer_30 <= 0)) {
            s32 home_yaw = Arctanf(dx_home, dz_home);

            state->mode = JFG_MRHINTS_MODE_TURN;
            state->next_state = JFG_MRHINTS_MODE_IDLE;
            state->target_yaw = (s16)(mathRnd(-0x720, 0x720) + home_yaw);
            state->target_speed = anim_table[JFG_MRHINTS_MODE_TURN].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TURN].anim_id, obj->anim_frame);
        } else {
            player = jfgMrHintsGetPlayerObj(0);
            if ((player != NULL) && (state->talked_once == 0U)) {
                f32 pdx = obj->pos.x - player->pos.x;
                f32 pdz = obj->pos.z - player->pos.z;
                f32 pdist_sq = (pdx * pdx) + (pdz * pdz);

                if ((gMod032_mrhintsinit_data_32 < pdist_sq) && (pdist_sq < gMod032_mrhintsinit_data_33)) {
                    s16 rnd = (s16)mathRnd(0, 0x3E8);

                    if (rnd >= 0x3E3) {
                        state->mode = JFG_MRHINTS_MODE_TURN;
                        state->target_yaw = (s16)Arctanf(-pdx, -pdz);
                        state->target_speed = anim_table[JFG_MRHINTS_MODE_TURN].move_speed;
                        objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TURN].anim_id, obj->anim_frame);

                        if ((rnd == 0x3E8) && (anim_table[JFG_MRHINTS_MODE_FIDGET_SPECIAL].flags_00 != 0)) {
                            state->next_state = JFG_MRHINTS_MODE_FIDGET_SPECIAL;
                        } else if ((rnd < 0x3E7) && (mrhintsinit_step_1(state) != 0)) {
                            state->next_state = JFG_MRHINTS_MODE_FIDGET_B;
                        } else {
                            state->next_state = JFG_MRHINTS_MODE_FIDGET_C;
                        }
                        player = NULL;
                    }
                }
            }
        }

        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_IDLE].anim_speed * state->cur_speed, dt_f);
        break;
    }

    case JFG_MRHINTS_MODE_TURN: {
        s16 yaw_diff;

        obj->rot_x = mrhintsinit_step_4(obj->rot_x, state->target_yaw, (s16)dt);
        yaw_diff = (s16)(state->target_yaw - obj->rot_x);
        if ((yaw_diff >= -JFG_MRHINTS_YAW_TOLERANCE_WIDE) && (yaw_diff <= JFG_MRHINTS_YAW_TOLERANCE_WIDE)) {
            u8 next = state->next_state;
            f32 blend_progress = obj->anim_frame;

            state->mode = next;
            if ((next != JFG_MRHINTS_MODE_FIDGET_A) &&
                (next != JFG_MRHINTS_MODE_FIDGET_B) &&
                (next != JFG_MRHINTS_MODE_FIDGET_C) &&
                (next != JFG_MRHINTS_MODE_FIDGET_SPECIAL)) {
                state->mode = JFG_MRHINTS_MODE_IDLE;
                state->timer_30 = 0x1E;
                next = JFG_MRHINTS_MODE_IDLE;
            } else {
                blend_progress = 0.0f;
            }
            state->target_speed = anim_table[next].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[next].anim_id, blend_progress);
        }
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_TURN].anim_speed * state->cur_speed, dt_f);
        break;
    }

    case JFG_MRHINTS_MODE_STATIONARY: {
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_STATIONARY].anim_speed, dt_f);
        player = jfgMrHintsGetPlayerObj(0);
        if ((player != NULL) && (player->hitbox != NULL) && (player->hitbox->health >= JFG_MRHINTS_HP_ALIVE_MIN)) {
            JfgMrHintsPlayerState *player_ctrl = player->state;

            if ((((joyGetPressed(0) & JFG_MRHINTS_JOY_TALK_BTN) != 0U) && (player_ctrl->move_state != JFG_MRHINTS_PLAYER_JETPACK)) ||
                ((mrhintsinit_step_1(state) != 0) && (state->talked_once == 0U))) {
                f32 dx = obj->pos.x - player->pos.x;
                f32 dy = player->pos.y - obj->pos.y;
                f32 dz = obj->pos.z - player->pos.z;

                if ((((dx * dx) + (dz * dz)) < (state->talk_radius * state->talk_radius)) &&
                    (state->talk_min_dy < dy) &&
                    (dy < state->talk_max_dy)) {
                    if (obj->obj_type == JFG_MRHINTS_OBJ_SPECIAL_264) {
                        s16 angle_diff = (s16)(Arctanf(-dx, -dz) - (s32)player->rot_x);

                        if ((angle_diff >= JFG_MRHINTS_FOV_STATIONARY_MIN) && (angle_diff < JFG_MRHINTS_FOV_STATIONARY_MAX)) {
                            state->mode = JFG_MRHINTS_MODE_TURN_PLAYER;
                            player_ctrl->fade_block_1F9 = 1;
                        }
                    } else {
                        s16 yaw_diff = (s16)(player->rot_x - obj->rot_x);

                        if ((yaw_diff >= JFG_MRHINTS_FOV_STATIONARY_MIN) && (yaw_diff < JFG_MRHINTS_FOV_STATIONARY_MAX)) {
                            s16 look_diff = (s16)(Arctanf(dx, dz) - (s32)obj->rot_x);

                            if ((look_diff < JFG_MRHINTS_FOV_BACK_MIN) || (look_diff >= JFG_MRHINTS_FOV_BACK_MAX)) {
                                state->mode = (state->talked_once != 0U) ? JFG_MRHINTS_MODE_REPEAT_TALK : JFG_MRHINTS_MODE_INTRO_TALK;
                                player_ctrl->fade_block_1F9 = 1;
                            }
                        }
                    }

                    if (player_ctrl->fade_block_1F9 != 0) {
                        if (player_ctrl->hint_timer_5C8 < JFG_MRHINTS_PAUSE_TICKS) {
                            player_ctrl->hint_timer_5C8 = JFG_MRHINTS_PAUSE_TICKS;
                        }
                        state->target_speed = anim_table[state->mode].move_speed;
                        objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, 0.0f);
                        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
                        mrhintsinit_step_2(state);
                    }
                }
            }
        }
        break;
    }

    case JFG_MRHINTS_MODE_TURN_APPROACH: {
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (player != NULL) {
            f32 tx = (player->pos.x - (Sinf((u32)(s32)player->rot_x) * JFG_MRHINTS_APPROACH_OFFSET)) - obj->pos.x;
            f32 tz = (player->pos.z - (Cosf((s32)player->rot_x) * JFG_MRHINTS_APPROACH_OFFSET)) - obj->pos.z;
            s16 target_yaw = (s16)Arctanf(tx, tz);
            s16 yaw_diff;

            obj->rot_x = mrhintsinit_step_4(obj->rot_x, target_yaw, (s16)dt);
            yaw_diff = (s16)(target_yaw - obj->rot_x);
            if ((yaw_diff >= -JFG_MRHINTS_YAW_TOLERANCE_TIGHT) && (yaw_diff <= JFG_MRHINTS_YAW_TOLERANCE_TIGHT)) {
                state->mode = JFG_MRHINTS_MODE_APPROACH;
                state->timer_30 = 0x78;
                state->target_speed = anim_table[JFG_MRHINTS_MODE_APPROACH].move_speed;
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_APPROACH].anim_id, obj->anim_frame);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_TURN_APPROACH].anim_speed * state->cur_speed, obj->anim_frame);
        }
        break;
    }

    case JFG_MRHINTS_MODE_APPROACH: {
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (player != NULL) {
            f32 tx = (player->pos.x - (Sinf((u32)(s32)player->rot_x) * JFG_MRHINTS_APPROACH_OFFSET)) - obj->pos.x;
            f32 tz = (player->pos.z - (Cosf((s32)player->rot_x) * JFG_MRHINTS_APPROACH_OFFSET)) - obj->pos.z;

            if (((tx * tx) + (tz * tz)) < JFG_MRHINTS_APPROACH_REACH_SQ) {
                state->mode = JFG_MRHINTS_MODE_TURN_PLAYER;
                state->target_speed = anim_table[JFG_MRHINTS_MODE_TURN_PLAYER].move_speed;
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TURN_PLAYER].anim_id, obj->anim_frame);
            } else if (dt < (s32)state->timer_30) {
                state->timer_30 = (s8)((s32)state->timer_30 - dt);
            } else {
                state->mode = JFG_MRHINTS_MODE_TURN_APPROACH;
                state->target_speed = anim_table[JFG_MRHINTS_MODE_TURN_APPROACH].move_speed;
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TURN_APPROACH].anim_id, obj->anim_frame);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_APPROACH].anim_speed * state->cur_speed, dt_f);
        }
        break;
    }

    case JFG_MRHINTS_MODE_TURN_PLAYER: {
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (player != NULL) {
            s16 target_yaw = (s16)Arctanf(player->pos.x - obj->pos.x, player->pos.z - obj->pos.z);
            s16 yaw_diff;

            obj->rot_x = mrhintsinit_step_4(obj->rot_x, target_yaw, (s16)dt);
            yaw_diff = (s16)(target_yaw - obj->rot_x);
            if ((yaw_diff >= -JFG_MRHINTS_YAW_TOLERANCE_TIGHT) && (yaw_diff <= JFG_MRHINTS_YAW_TOLERANCE_TIGHT)) {
                state->mode = (state->talked_once != 0U) ? JFG_MRHINTS_MODE_REPEAT_TALK : JFG_MRHINTS_MODE_INTRO_TALK;
                state->target_speed = anim_table[state->mode].move_speed;
                objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, 0.0f);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_TURN_PLAYER].anim_speed * state->cur_speed, dt_f);
        }
        break;
    }

    case JFG_MRHINTS_MODE_INTRO_TALK:
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (obj->anim_frame == 1.0f) {
            state->mode = JFG_MRHINTS_MODE_TALK_FIRST;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_TALK_FIRST].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_FIRST].anim_id, 0.0f);
            gMod032_mrhintsinit_data_29 = obj_opaque;
            hinttextStart((s32)state->hint_group_id, (s32)state->already_spoken_flag);
        }
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_INTRO_TALK].anim_speed, dt_f);
        break;

    case JFG_MRHINTS_MODE_REPEAT_TALK:
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (obj->anim_frame == 1.0f) {
            s32 repeat_hint = (obj->obj_type != JFG_MRHINTS_OBJ_SPECIAL_304) ? JFG_MRHINTS_HINT_ALT_A : JFG_MRHINTS_HINT_ALT_B;

            state->mode = JFG_MRHINTS_MODE_TALK_REPEAT;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_TALK_REPEAT].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_REPEAT].anim_id, 0.0f);
            gMod032_mrhintsinit_data_29 = obj_opaque;
            hinttextStart(repeat_hint, (s32)state->already_spoken_flag);
        }
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_REPEAT_TALK].anim_speed, dt_f);
        break;

    case JFG_MRHINTS_MODE_TALK_FIRST:
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (state->snd_handle != 0) {
            if (obj->anim_idx != (s8)anim_table[JFG_MRHINTS_MODE_TALK_FIRST].anim_id) {
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_FIRST].anim_id, obj->anim_frame);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_TALK_FIRST].anim_speed, dt_f);
        } else {
            if (obj->anim_idx != (s8)anim_table[JFG_MRHINTS_MODE_STATIONARY].anim_id) {
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_STATIONARY].anim_id, obj->anim_frame);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_STATIONARY].anim_speed, dt_f);
        }

        if (hinttextActive() == 0) {
            force_end_talk = 1;
            gMod032_mrhintsinit_data_29 = NULL;
        } else if (hinttextActiveMagic() == 1) {
            state->mode = JFG_MRHINTS_MODE_MAGIC_REWARD;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_MAGIC_REWARD].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_MAGIC_REWARD].anim_id, 0.0f);
            gMod032_mrhintsinit_data_29 = NULL;
        } else if (hinttextActiveMagic() != 0) {
            state->mode = JFG_MRHINTS_MODE_START_LEVEL;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_START_LEVEL].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_START_LEVEL].anim_id, 0.0f);
            amTunePlay(JFG_MRHINTS_MAGIC_TUNE);
            gMod032_mrhintsinit_data_29 = NULL;
        }
        break;

    case JFG_MRHINTS_MODE_TALK_REPEAT:
        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        player = jfgMrHintsGetPlayerObj(0);
        if (state->snd_handle != 0) {
            if (obj->anim_idx != (s8)anim_table[JFG_MRHINTS_MODE_TALK_REPEAT].anim_id) {
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_REPEAT].anim_id, obj->anim_frame);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_TALK_REPEAT].anim_speed, dt_f);
        } else {
            if (obj->anim_idx != (s8)anim_table[JFG_MRHINTS_MODE_TALK_ALT_IDLE].anim_id) {
                objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_ALT_IDLE].anim_id, obj->anim_frame);
            }
            objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_TALK_ALT_IDLE].anim_speed, dt_f);
        }

        if (hinttextActive() == 0) {
            force_end_talk = 1;
            gMod032_mrhintsinit_data_29 = NULL;
        }
        break;

    case JFG_MRHINTS_MODE_FIDGET_A:
        if (obj->anim_frame == 1.0f) {
            if (state->wander_radius == 0.0f) {
                state->mode = JFG_MRHINTS_MODE_STATIONARY;
            } else if (state->returning_home != 0U) {
                mrhintsinit_step_5(obj_raw, state, jfgMrHintsAnimTableToS16Ptr(anim_table));
            } else {
                state->mode = JFG_MRHINTS_MODE_IDLE;
                state->timer_30 = 0x0F;
            }
            state->target_speed = anim_table[state->mode].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, obj->anim_frame);
        }
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_FIDGET_A].anim_speed, dt_f);
        break;

    case JFG_MRHINTS_MODE_FIDGET_B:
    case JFG_MRHINTS_MODE_FIDGET_C:
        if (obj->anim_frame == 1.0f) {
            state->mode = JFG_MRHINTS_MODE_IDLE;
            state->timer_30 = 0x0F;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_IDLE].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_IDLE].anim_id, obj->anim_frame);
        }
        objAnimDframe(obj_opaque, anim_table[state->mode].anim_speed, dt_f);
        break;

    case JFG_MRHINTS_MODE_MAGIC_REWARD: {
        f32 prev_frame;

        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        if (obj->anim_frame == 1.0f) {
            state->mode = JFG_MRHINTS_MODE_TALK_FIRST;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_TALK_FIRST].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_FIRST].anim_id, obj->anim_frame);
            hinttextStopMagic();
        }
        prev_frame = obj->anim_frame;
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_MAGIC_REWARD].anim_speed, dt_f);

        if ((prev_frame < config->sfx_frame_10) && (config->sfx_frame_10 <= obj->anim_frame)) {
            amSndPlay(JFG_MRHINTS_MAGIC_SFX_PRE, NULL);
        } else if ((prev_frame < config->spawn_frame_14) && (config->spawn_frame_14 <= obj->anim_frame)) {
            f32 dist = (f32)config->spawn_dist_22;

            hinttextLoadObject(
                (Sinf((u32)(s32)obj->rot_x) * dist) + obj->pos.x,
                obj->pos.y + JFG_MRHINTS_MAGIC_SPAWN_Y,
                (Cosf((s32)obj->rot_x) * dist) + obj->pos.z,
                JFG_MRHINTS_MAGIC_SPAWN_ROT,
                JFG_MRHINTS_MAGIC_SPAWN_SCALE
            );
            setupClearScreen(jfgMrHintsClearConfigPtr());
            amSndPlay(JFG_MRHINTS_MAGIC_SFX_SPAWN, NULL);
        }

        if ((config->min_frame_18 < obj->anim_frame) && (obj->anim_frame < config->max_frame_1C)) {
            obj->flags_84 = (s32)config->flags_20;
        }
        break;
    }

    case JFG_MRHINTS_MODE_START_LEVEL: {
        f32 prev_frame = obj->anim_frame;

        mainPauseDisable(JFG_MRHINTS_PAUSE_TICKS);
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_START_LEVEL].anim_speed, dt_f);
        if ((prev_frame < config->start_level_frame_24) && (config->start_level_frame_24 <= obj->anim_frame)) {
            hinttextStartLevel();
        }
        if ((config->min_frame_28 < obj->anim_frame) && (obj->anim_frame < config->max_frame_2C)) {
            obj->flags_84 = config->flags_30;
        }
        break;
    }

    case JFG_MRHINTS_MODE_SLEEP:
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_SLEEP].anim_speed, dt_f);
        if (obj->active_flag_93 == 0U) {
            if (state->talked_once != 0U) {
                player = jfgMrHintsGetPlayerObj(0);
            }
            if ((state->talked_once != 0U) && (player != NULL)) {
                state->mode = JFG_MRHINTS_MODE_TURN;
                state->next_state = JFG_MRHINTS_MODE_FIDGET_A;
                state->target_yaw = (s16)Arctanf(player->pos.x - obj->pos.x, player->pos.z - obj->pos.z);
                player = NULL;
            } else if (state->returning_home != 0U) {
                mrhintsinit_step_5(obj_raw, state, jfgMrHintsAnimTableToS16Ptr(anim_table));
            } else {
                state->mode = JFG_MRHINTS_MODE_IDLE;
            }
            state->target_speed = anim_table[state->mode].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, 0.0f);
        }
        break;

    case JFG_MRHINTS_MODE_HIT_A:
    case JFG_MRHINTS_MODE_HIT_B:
        objAnimDframe(obj_opaque, anim_table[state->mode].anim_speed, dt_f);
        if (obj->anim_frame >= 1.0f) {
            if ((obj->active_flag_93 != 0U) && (state->wander_radius != 0.0f)) {
                state->mode = JFG_MRHINTS_MODE_SLEEP;
            } else {
                player = jfgMrHintsGetPlayerObj(0);
                if (player != NULL) {
                    if (state->wander_radius == 0.0f) {
                        state->mode = JFG_MRHINTS_MODE_FIDGET_A;
                    } else {
                        state->mode = JFG_MRHINTS_MODE_TURN;
                        state->next_state = JFG_MRHINTS_MODE_FIDGET_A;
                        state->target_yaw = (s16)Arctanf(player->pos.x - obj->pos.x, player->pos.z - obj->pos.z);
                        player = NULL;
                    }
                } else if (state->returning_home != 0U) {
                    mrhintsinit_step_5(obj_raw, state, jfgMrHintsAnimTableToS16Ptr(anim_table));
                } else {
                    state->mode = JFG_MRHINTS_MODE_IDLE;
                }
            }
            state->target_speed = anim_table[state->mode].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, 0.0f);
        }
        break;

    case JFG_MRHINTS_MODE_FIDGET_SPECIAL:
        objAnimDframe(obj_opaque, anim_table[JFG_MRHINTS_MODE_FIDGET_SPECIAL].anim_speed, dt_f);
        if (obj->anim_frame >= 1.0f) {
            state->mode = JFG_MRHINTS_MODE_IDLE;
            state->target_speed = anim_table[JFG_MRHINTS_MODE_IDLE].move_speed;
            objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_IDLE].anim_id, 0.0f);
        }
        break;

    default:
        break;
    }

    if ((player != NULL) && (state->mode != JFG_MRHINTS_MODE_MAGIC_REWARD)) {
        JfgMrHintsPlayerState *player_ctrl = player->state;

        if ((state->already_spoken_flag == 0) ||
            (state->mode == JFG_MRHINTS_MODE_TALK_FIRST) ||
            (state->mode == JFG_MRHINTS_MODE_TALK_REPEAT)) {
            if (((joyGetPressed(0) & JFG_MRHINTS_JOY_ADVANCE_BTN) != 0U) ||
                (hinttextTriedToEnd() != 0) ||
                (force_end_talk != 0)) {
                if (state->mode == JFG_MRHINTS_MODE_TALK_REPEAT) {
                    state->mode = JFG_MRHINTS_MODE_TALK_FIRST;
                    state->target_speed = anim_table[JFG_MRHINTS_MODE_TALK_FIRST].move_speed;
                    objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TALK_FIRST].anim_id, 0.0f);
                    hinttextStart((s32)state->hint_group_id, (s32)state->already_spoken_flag);
                } else {
                    gMod032_mrhintsinit_data_29 = NULL;
                    if (state->wander_radius_sq > 0.0f) {
                        f32 dx_home = state->home_x - obj->pos.x;
                        f32 dz_home = state->home_z - obj->pos.z;

                        state->mode = JFG_MRHINTS_MODE_TURN;
                        state->next_state = JFG_MRHINTS_MODE_IDLE;
                        if (state->wander_radius_sq < ((dx_home * dx_home) + (dz_home * dz_home))) {
                            state->target_yaw = (s16)Arctanf(dx_home, dz_home);
                        } else {
                            state->target_yaw = (s16)(obj->rot_x + JFG_MRHINTS_ANGLE_HALF);
                        }
                    } else {
                        state->mode = JFG_MRHINTS_MODE_STATIONARY;
                    }
                    state->already_spoken_flag = 0;
                    state->target_speed = anim_table[state->mode].move_speed;
                    objAnimSetMove(obj_opaque, (s8)anim_table[state->mode].anim_id, obj->anim_frame);
                    player_ctrl->fade_block_1F9 = 0;
                    hinttextStop();
                }
            }
        }
    }

    {
        f32 prev_speed = state->cur_speed;

        state->cur_speed = ((1.0f - Powerf(gMod032_mrhintsinit_data_34, dt)) * (state->target_speed - prev_speed)) + prev_speed;
        obj->vel.z = state->cur_speed;
    }

    mathOneFloatPY(&obj->rot_x, &obj->vel);
    obj->rot_x = (s16)(obj->rot_x + config->rot_x_offset);
    objMoveXYZ(obj_opaque, obj->vel.x * dt_f, obj->vel.y * dt_f, obj->vel.z * dt_f);

    if (obj->flags_84 == 0) {
        obj->flags_84 = config->default_flags_34;
    }

    if (obj->flags_84 != 0) {
        JfgMrHintsModelSlot *slot = obj->models[(s32)obj->model_idx];

        if ((slot != NULL) && (slot->dirty_0A != 0)) {
            JfgMrHintsModelDef *model = slot->model;

            modGenAnimMatrices(jfgMrHintsModelSlotAsBytes(slot), model, obj_opaque, 1.0f, 0.0f);
            lightObject(obj_opaque, slot, obj->light_54, slot->mtx_bufs[(s32)slot->mtx_buf_idx]);
            if (model->tex_anim_flag_11 > 0U) {
                objAnimTextures(obj_opaque, model, slot, (s32)slot->dirty_0A);
            }
            slot->dirty_0A = 0;
        }
        partUpdateTriggers(obj_opaque, dt);
    }

    if (state->snd_handle != 0) {
        amSndSetXYZ(jfgMrHintsAudioFromS32(state->snd_handle), obj->pos.x, obj->pos.y, obj->pos.z);
    }
}

s8 mrhintsinit_step_1(OpaquePtr state_raw) {
    const JfgMrHintsState *state = state_raw;
    const JfgMrHintsGameState *game = mainGetGame();
    u8 flag_id = state->hint_flag_id;
    s32 byte_idx = (s32)flag_id >> 3;
    u8 bit_mask = (u8)(0x80U >> (flag_id & 7U));

    if ((game->hint_seen_bits[byte_idx] & bit_mask) != 0U) {
        return 0;
    }
    return 1;
}

void mrhintsinit_step_2(OpaquePtr state_raw) {
    const JfgMrHintsState *state = state_raw;
    JfgMrHintsGameState *game = mainGetGame();
    u8 flag_id = state->hint_flag_id;
    s32 byte_idx = (s32)flag_id >> 3;
    u8 bit_mask = (u8)(0x80U >> (flag_id & 7U));

    game->hint_seen_bits[byte_idx] = (u8)(game->hint_seen_bits[byte_idx] | bit_mask);
}
