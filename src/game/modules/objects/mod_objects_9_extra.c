/* Tail state handlers for Mr. Hints NPC behavior (dialogue, magic, reactions, idle wander, and talk check). */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b35.h"

static void mrhintsSetModeAndAnim(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    u8 next_mode,
    f32 start_t
) {
    JfgMrhintsAnimEntry *entry = &anims[next_mode];

    state->mode = next_mode;
    state->target_speed = entry->target_speed;
    objAnimSetMove(obj, (s8)entry->anim_id, start_t);
}

static void mrhintsStepMode7(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    f32 dt_f,
    JfgMrhintsControlState *st
) {
    mainPauseDisable(JFG_MRHINTS_PAUSE_DISABLE_TICKS);
    jfgMrhintsSetPlayerObj(st, jfgMrhintsObjFromWord(objGetPlayerNo(0)));

    if (obj->anim_t == 1.0f) {
        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_ALT_TALKING, 0.0f);
        gMod032_mrhintsinit_data_29 = obj;
        if (obj->model_id != JFG_MRHINTS_MODEL_ALT_TALK) {
            hinttextStart(JFG_MRHINTS_HINT_TEXT_A, (s32)state->hint_unread);
        } else {
            hinttextStart(JFG_MRHINTS_HINT_TEXT_B, (s32)state->hint_unread);
        }
    }

    objAnimDframe(obj, anims[JFG_MRHINTS_MODE_TALK_ALERTED].anim_rate, dt_f);
}

static void mrhintsStepMode8(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    f32 dt_f,
    JfgMrhintsControlState *st
) {
    mainPauseDisable(JFG_MRHINTS_PAUSE_DISABLE_TICKS);
    jfgMrhintsSetPlayerObj(st, jfgMrhintsObjFromWord(objGetPlayerNo(0)));

    if (state->sound_handle != 0) {
        s16 anim_id = anims[JFG_MRHINTS_MODE_TALKING].anim_id;
        if ((s32)obj->cur_anim_id != (s32)anim_id) {
            objAnimSetMove(obj, (s8)anim_id, obj->anim_t);
        }
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_TALKING].anim_rate, dt_f);
    } else {
        s16 anim_id = anims[JFG_MRHINTS_MODE_WAIT_TALK].anim_id;
        if ((s32)obj->cur_anim_id != (s32)anim_id) {
            objAnimSetMove(obj, (s8)anim_id, obj->anim_t);
        }
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_WAIT_TALK].anim_rate, dt_f);
    }

    if (hinttextActive() == 0) {
        jfgMrhintsSetEndRequested(st, 1);
        gMod032_mrhintsinit_data_29 = NULL;
    } else if (hinttextActiveMagic() == 1) {
        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_MAGIC_START, 0.0f);
        gMod032_mrhintsinit_data_29 = NULL;
    } else if (hinttextActiveMagic() != 0) {
        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_MAGIC_END, 0.0f);
        amTunePlay(JFG_MRHINTS_MAGIC_TUNE);
        gMod032_mrhintsinit_data_29 = NULL;
    }
}

static void mrhintsStepMode9(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    f32 dt_f,
    JfgMrhintsControlState *st
) {
    mainPauseDisable(JFG_MRHINTS_PAUSE_DISABLE_TICKS);
    jfgMrhintsSetPlayerObj(st, jfgMrhintsObjFromWord(objGetPlayerNo(0)));

    if (state->sound_handle != 0) {
        s16 anim_id = anims[JFG_MRHINTS_MODE_ALT_TALKING].anim_id;
        if ((s32)obj->cur_anim_id != (s32)anim_id) {
            objAnimSetMove(obj, (s8)anim_id, obj->anim_t);
        }
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_ALT_TALKING].anim_rate, dt_f);
    } else {
        s16 anim_id = anims[19].anim_id;
        if ((s32)obj->cur_anim_id != (s32)anim_id) {
            objAnimSetMove(obj, (s8)anim_id, obj->anim_t);
        }
        objAnimDframe(obj, anims[19].anim_rate, dt_f);
    }

    if (hinttextActive() == 0) {
        jfgMrhintsSetEndRequested(st, 1);
        gMod032_mrhintsinit_data_29 = NULL;
    }
}

static void mrhintsStepMode10(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    f32 dt_f
) {
    if (obj->anim_t == 1.0f) {
        if (state->wander_radius == 0.0f) {
            state->mode = (u8)JFG_MRHINTS_MODE_WAIT_TALK;
        } else if (state->return_home != 0U) {
            mrhintsinit_step_5(jfgMrhintsObjAsS16(obj), state, jfgMrhintsAnimsAsS16(anims));
        } else {
            state->mode = (u8)JFG_MRHINTS_MODE_IDLE;
            state->wait_timer = JFG_MRHINTS_WAIT_TIMER_IDLE;
        }
        mrhintsSetModeAndAnim(obj, state, anims, state->mode, obj->anim_t);
    }

    objAnimDframe(obj, anims[JFG_MRHINTS_MODE_LOOK_DONE].anim_rate, dt_f);
}

static void mrhintsStepMode13(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    const JfgMrhintsTypeCfg *type_cfg,
    f32 dt_f
) {
    f32 prev_t;

    mainPauseDisable(JFG_MRHINTS_PAUSE_DISABLE_TICKS);

    if (obj->anim_t == 1.0f) {
        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_TALKING, obj->anim_t);
        hinttextStopMagic();
    }

    prev_t = obj->anim_t;
    objAnimDframe(obj, anims[JFG_MRHINTS_MODE_MAGIC_START].anim_rate, dt_f);

    if ((prev_t < type_cfg->sfx_frame) && (type_cfg->sfx_frame <= obj->anim_t)) {
        amSndPlay(JFG_MRHINTS_SFX_MAGIC_START, NULL);
    } else if ((prev_t < type_cfg->spawn_obj_frame) && (type_cfg->spawn_obj_frame <= obj->anim_t)) {
        f32 spawn_dist = (f32)type_cfg->spawn_dist;
        f32 spawn_x = (Sinf((u32)(s32)obj->rot_x) * spawn_dist) + obj->pos.x;
        f32 spawn_y = obj->pos.y + JFG_MRHINTS_SPAWN_Y_OFFSET;
        f32 spawn_z = (Cosf((s32)obj->rot_x) * spawn_dist) + obj->pos.z;

        hinttextLoadObject(
            spawn_x,
            spawn_y,
            spawn_z,
            JFG_MRHINTS_SPAWN_SCALE,
            JFG_MRHINTS_SPAWN_PARAM
        );
        setupClearScreen(jfgMrhintsClearScreenPtr());
        amSndPlay(JFG_MRHINTS_SFX_OBJECT_LOAD, NULL);
    }

    if ((type_cfg->trigger_min_frame < obj->anim_t) && (obj->anim_t < type_cfg->trigger_max_frame)) {
        obj->part_flags = (s32)type_cfg->trigger_val;
    }
}

static void mrhintsStepMode14(
    JfgMrhintsObj *obj,
    JfgMrhintsAnimEntry *anims,
    const JfgMrhintsTypeCfg *type_cfg,
    f32 dt_f
) {
    f32 prev_t;

    mainPauseDisable(JFG_MRHINTS_PAUSE_DISABLE_TICKS);
    prev_t = obj->anim_t;
    objAnimDframe(obj, anims[JFG_MRHINTS_MODE_MAGIC_END].anim_rate, dt_f);

    if ((prev_t < type_cfg->level_start_frame) && (type_cfg->level_start_frame <= obj->anim_t)) {
        hinttextStartLevel();
    }

    if ((type_cfg->exit_min_frame < obj->anim_t) && (obj->anim_t < type_cfg->exit_max_frame)) {
        obj->part_flags = type_cfg->exit_val;
    }
}

static void mrhintsStepMode15(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    f32 dt_f,
    JfgMrhintsControlState *st
) {
    objAnimDframe(obj, anims[JFG_MRHINTS_MODE_RETURN_HOME].anim_rate, dt_f);

    if (obj->queued_for_removal == 0U) {
        JfgMrhintsObj *player = NULL;

        if (state->alerted != 0U) {
            player = jfgMrhintsObjFromWord(objGetPlayerNo(0));
            jfgMrhintsSetPlayerObj(st, player);
        }

        if (player != NULL) {
            state->mode = (u8)JFG_MRHINTS_MODE_TURN;
            state->next_mode = (u8)JFG_MRHINTS_MODE_LOOK_DONE;
            state->target_yaw = (s16)Arctanf(player->pos.x - obj->pos.x, player->pos.z - obj->pos.z);
            jfgMrhintsSetPlayerObj(st, NULL);
        } else if (state->return_home != 0U) {
            mrhintsinit_step_5(jfgMrhintsObjAsS16(obj), state, jfgMrhintsAnimsAsS16(anims));
        } else {
            state->mode = (u8)JFG_MRHINTS_MODE_IDLE;
        }

        mrhintsSetModeAndAnim(obj, state, anims, state->mode, 0.0f);
    }
}

static void mrhintsStepMode16Or17(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    u8 mode_byte,
    f32 dt_f,
    JfgMrhintsControlState *st
) {
    objAnimDframe(obj, anims[mode_byte].anim_rate, dt_f);

    if (obj->anim_t >= 1.0f) {
        if ((obj->queued_for_removal == 0U) || (state->wander_radius == 0.0f)) {
            JfgMrhintsObj *player = jfgMrhintsObjFromWord(objGetPlayerNo(0));

            jfgMrhintsSetPlayerObj(st, player);
            if (player != NULL) {
                if (state->wander_radius == 0.0f) {
                    state->mode = (u8)JFG_MRHINTS_MODE_LOOK_DONE;
                } else {
                    state->mode = (u8)JFG_MRHINTS_MODE_TURN;
                    state->next_mode = (u8)JFG_MRHINTS_MODE_LOOK_DONE;
                    state->target_yaw = (s16)Arctanf(player->pos.x - obj->pos.x, player->pos.z - obj->pos.z);
                    jfgMrhintsSetPlayerObj(st, NULL);
                }
            } else if (state->return_home != 0U) {
                mrhintsinit_step_5(jfgMrhintsObjAsS16(obj), state, jfgMrhintsAnimsAsS16(anims));
            } else {
                state->mode = (u8)JFG_MRHINTS_MODE_IDLE;
            }
        } else {
            state->mode = (u8)JFG_MRHINTS_MODE_RETURN_HOME;
        }

        mrhintsSetModeAndAnim(obj, state, anims, state->mode, 0.0f);
    }
}

static void mrhintsStepIdleActive(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    s32 dt,
    f32 dt_f,
    JfgMrhintsControlState *st
) {
    f32 home_dx = jfgMrhintsGetDeltaHomeX(st);
    f32 home_dz = jfgMrhintsGetDeltaHomeZ(st);
    f32 home_dist_sq = (home_dx * home_dx) + (home_dz * home_dz);

    if (state->return_home != 0U) {
        if ((home_dist_sq < JFG_MRHINTS_HOME_ARRIVE_DIST_SQ) || (dt >= (s32)state->return_timer)) {
            state->return_home = 0U;
            state->return_timer = 0U;
            state->wait_timer = JFG_MRHINTS_WAIT_TIMER_HOME;
        } else {
            state->return_timer = (u8)((s32)state->return_timer - dt);
        }
    } else if ((s32)state->talk_count >= 2) {
        state->return_home = 1U;
        state->talk_count = 0U;
        state->return_timer = JFG_MRHINTS_RETURN_TIMER_TICKS;
        mrhintsinit_step_5(jfgMrhintsObjAsS16(obj), state, jfgMrhintsAnimsAsS16(anims));
    } else if ((state->wander_radius_sq < home_dist_sq) && (state->wait_timer <= 0)) {
        s32 home_yaw = Arctanf(home_dx, home_dz);

        state->next_mode = (u8)JFG_MRHINTS_MODE_IDLE;
        state->target_yaw = (s16)(mathRnd(-JFG_MRHINTS_WANDER_JITTER, JFG_MRHINTS_WANDER_JITTER) + home_yaw);
        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_TURN, obj->anim_t);
    } else {
        JfgMrhintsObj *player = jfgMrhintsObjFromWord(objGetPlayerNo(0));

        jfgMrhintsSetPlayerObj(st, player);
        if (player != NULL) {
            if (state->alerted == 0U) {
                f32 dx = obj->pos.x - player->pos.x;
                f32 dz = obj->pos.z - player->pos.z;
                f32 dist_sq = (dx * dx) + (dz * dz);

                if ((gMod032_mrhintsinit_data_32 < dist_sq) && (dist_sq < gMod032_mrhintsinit_data_33)) {
                    s16 rnd = (s16)mathRnd(0, JFG_MRHINTS_LOOK_RND_MAX);

                    if ((s32)rnd >= JFG_MRHINTS_LOOK_RND_THRESH) {
                        state->target_yaw = (s16)Arctanf(-dx, -dz);
                        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_TURN, obj->anim_t);

                        if (((s32)rnd == JFG_MRHINTS_LOOK_RND_EMOTE) &&
                            (anims[JFG_MRHINTS_MODE_EMOTE].flags_00 != 0)) {
                            state->next_mode = (u8)JFG_MRHINTS_MODE_EMOTE;
                        } else if (((s32)rnd < JFG_MRHINTS_LOOK_RND_REACT) && (mrhintsinit_step_1(state) != 0)) {
                            state->next_mode = (u8)JFG_MRHINTS_MODE_REACT_11;
                        } else {
                            state->next_mode = (u8)JFG_MRHINTS_MODE_REACT_12;
                        }
                    }
                }
            }
            jfgMrhintsSetPlayerObj(st, NULL);
        }
    }

    objAnimDframe(obj, anims[JFG_MRHINTS_MODE_IDLE].anim_rate * state->cur_speed, dt_f);
}

static void mrhintsStepTalkCheck(
    JfgMrhintsObj *obj,
    JfgMrhintsState *state,
    JfgMrhintsAnimEntry *anims,
    JfgMrhintsControlState *st
) {
    JfgMrhintsObj *cand = jfgMrhintsGetTalkCandidatePlayer(st);
    JfgMrhintsHitbox *hitbox = cand->hitbox;

    if ((hitbox != NULL) && (hitbox->health >= JFG_MRHINTS_HIT_HEALTH)) {
        JfgMrhintsPlayerState *pstate = jfgMrhintsPlayerState(cand);
        s32 talk_pressed = ((joyGetPressed(0) & JFG_MRHINTS_JOY_TALK_BTN) != 0U) &&
            (pstate->action_state != JFG_MRHINTS_PLAYER_BUSY_STATE);
        s32 auto_talk = (mrhintsinit_step_1(state) != 0) && (state->alerted == 0U);

        if (talk_pressed || auto_talk) {
            JfgMrhintsObj *player = jfgMrhintsGetPlayerObj(st);
            f32 dx = obj->pos.x - player->pos.x;
            f32 dy = player->pos.y - obj->pos.y;
            f32 dz = obj->pos.z - player->pos.z;
            f32 radius = state->talk_radius;

            if ((((dx * dx) + (dz * dz)) < (radius * radius)) &&
                (state->talk_min_dy < dy) && (dy < state->talk_max_dy)) {
                if (obj->model_id == JFG_MRHINTS_MODEL_KIOSK) {
                    s16 dyaw = (s16)(Arctanf(-dx, -dz) - player->rot_x);

                    if ((dyaw >= -JFG_MRHINTS_YAW_CONVERGE_LIM + 1) && (dyaw < JFG_MRHINTS_YAW_CONVERGE_LIM)) {
                        state->mode = (u8)JFG_MRHINTS_MODE_FACE_PLAYER;
                        pstate->talking_flag = 1;
                    }
                } else {
                    s16 dyaw = (s16)(player->rot_x - obj->rot_x);

                    if ((dyaw >= -JFG_MRHINTS_YAW_CONVERGE_LIM + 1) && (dyaw < JFG_MRHINTS_YAW_CONVERGE_LIM)) {
                        s16 rel_angle = (s16)(Arctanf(dx, dz) - obj->rot_x);

                        if ((rel_angle < -JFG_MRHINTS_BACK_ANGLE_LIM + 1) || (rel_angle >= JFG_MRHINTS_BACK_ANGLE_LIM)) {
                            state->mode = (state->alerted != 0U)
                                ? (u8)JFG_MRHINTS_MODE_TALK_ALERTED
                                : (u8)JFG_MRHINTS_MODE_TALK_START;
                            pstate->talking_flag = 1;
                        }
                    }
                }

                if (pstate->talking_flag != 0) {
                    if (pstate->lock_timer < JFG_MRHINTS_PAUSE_DISABLE_TICKS) {
                        pstate->lock_timer = JFG_MRHINTS_PAUSE_DISABLE_TICKS;
                    }
                    mrhintsSetModeAndAnim(obj, state, anims, state->mode, 0.0f);
                    mainPauseDisable(JFG_MRHINTS_PAUSE_DISABLE_TICKS);
                    mrhintsinit_step_2(state);
                }
            }
        }
    }
}

void mrhintsControlStepTail(s16 *obj_raw, s32 dt, JfgMrhintsControlState *st) {
    JfgMrhintsObj *obj = jfgMrhintsObjFromS16(obj_raw);
    JfgMrhintsState *state = jfgMrhintsGetState(st);
    JfgMrhintsAnimEntry *anims = jfgMrhintsGetAnims(st);
    const JfgMrhintsTypeCfg *type_cfg = jfgMrhintsGetTypeCfg(st);
    f32 dt_f = jfgMrhintsGetDtFloat(st);

    switch ((JfgMrhintsControlStep)jfgMrhintsGetStep(st)) {
    case JFG_MRHINTS_STEP_MODE_7:
        mrhintsStepMode7(obj, state, anims, dt_f, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_8:
        mrhintsStepMode8(obj, state, anims, dt_f, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_9:
        mrhintsStepMode9(obj, state, anims, dt_f, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_10:
        mrhintsStepMode10(obj, state, anims, dt_f);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_11:
        if (obj->anim_t == 1.0f) {
            state->wait_timer = JFG_MRHINTS_WAIT_TIMER_IDLE;
            mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_IDLE, obj->anim_t);
        }
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_REACT_11].anim_rate, dt_f);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_12:
        if (obj->anim_t == 1.0f) {
            state->wait_timer = JFG_MRHINTS_WAIT_TIMER_IDLE;
            mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_IDLE, obj->anim_t);
        }
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_REACT_12].anim_rate, dt_f);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_13:
        mrhintsStepMode13(obj, state, anims, type_cfg, dt_f);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_14:
        mrhintsStepMode14(obj, anims, type_cfg, dt_f);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_15:
        mrhintsStepMode15(obj, state, anims, dt_f, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_16_17:
        mrhintsStepMode16Or17(obj, state, anims, jfgMrhintsGetModeByte(st), dt_f, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_MODE_18:
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_EMOTE].anim_rate, dt_f);
        if (obj->anim_t >= 1.0f) {
            mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_IDLE, 0.0f);
        }
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_IDLE_REMOVING:
        state->next_mode = (u8)JFG_MRHINTS_MODE_IDLE;
        mrhintsSetModeAndAnim(obj, state, anims, (u8)JFG_MRHINTS_MODE_RETURN_HOME, 0.0f);
        objAnimDframe(obj, anims[JFG_MRHINTS_MODE_IDLE].anim_rate * state->cur_speed, dt_f);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_IDLE_DONE);
        break;
    case JFG_MRHINTS_STEP_IDLE_ACTIVE:
        mrhintsStepIdleActive(obj, state, anims, dt, dt_f, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_IDLE_DONE);
        break;
    case JFG_MRHINTS_STEP_TALK_CHECK:
        mrhintsStepTalkCheck(obj, state, anims, st);
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    case JFG_MRHINTS_STEP_TALK_NONE:
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_POST_ANIM);
        break;
    default:
        jfgMrhintsSetStep(st, JFG_MRHINTS_STEP_EXIT);
        break;
    }
}
