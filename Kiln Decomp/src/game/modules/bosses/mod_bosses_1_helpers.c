/* Dog-boss player controller and movement/aim/tilt step helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b00.h"

static void dogBossClampVelocities(JfgBossActorObj *actor, JfgBossPlayerCtrl *ctrl) {
    if (ctrl->gravity_y_04 != 0.0f) {
        ctrl->gravity_y_04 = 0.0f;
    }
    if (actor->vel.x < -JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.x = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.x > JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.x = JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.y < -JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.y = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.y > JFG_BOSS_VEL_CLAMP_Y_MAX) {
        actor->vel.y = JFG_BOSS_VEL_CLAMP_Y_MAX;
    }
    if (actor->vel.z < -JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.z = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.z > JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.z = JFG_BOSS_VEL_CLAMP_XY;
    }
    if (ctrl->speed_08 < -JFG_BOSS_VEL_CLAMP_XY) {
        ctrl->speed_08 = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (ctrl->speed_08 > JFG_BOSS_VEL_CLAMP_XY) {
        ctrl->speed_08 = JFG_BOSS_VEL_CLAMP_XY;
    }
}

static void dogBossUpdateWeapons(
    JfgBossActorObj *actor,
    JfgBossPlayerCtrl *ctrl,
    JfgBossCharState *char_state
) {
    const u32 *mode_keys = jfgBossControlModeKeys();
    u8 prev_weapon;

    if (char_state->weapon_count_6f < 2U) {
        return;
    }

    prev_weapon = char_state->current_weapon;
    if (((s32)prev_weapon != (s32)ctrl->selected_weapon_585) && (disablejoy == 0)) {
        jfgBossSelectWeapon(actor, ctrl, (s32)ctrl->selected_weapon_585);
    } else if ((mode_keys[1] & (u32)controlDkeys) != 0U) {
        jfgBossSelectNextWeapon(actor, ctrl);
    } else if ((mode_keys[2] & (u32)controlDkeys) != 0U) {
        jfgBossSelectPrevWeapon(actor, ctrl);
    } else {
        const u32 *quick_keys = jfgBossQuickWeaponKeys();
        JfgBossGameState *game = mainGetGame();
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < JFG_BOSS_QUICK_WEAPON_COUNT; slot_idx++) {
            if ((quick_keys[slot_idx] & (u32)controlDkeys) != 0U) {
                if (jfgBossSelectQuickWeapon(actor, ctrl, (s32)game->quick_weapons[slot_idx]) != 0) {
                    break;
                }
            }
        }
    }

    if (prev_weapon != char_state->current_weapon) {
        ctrl->weapon_fire_delay = 0;
        ctrl->burst_delay_53d = 0;
        ctrl->selected_weapon_585 = (s8)char_state->current_weapon;
    }
}

void dogBossControl(s16 *obj_raw, s32 delta_ticks) {
    OpaquePtr actor_opaque = obj_raw;
    JfgBossActorObj *actor = actor_opaque;
    JfgBossPlayerCtrl *ctrl = actor->ctrl;
    JfgBossCharState *char_state = mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    f32 delta_frames = (f32)delta_ticks;
    s32 step_mode;

    jfgDogSetTiltCursor(&ctrl->tilt_list_240[0]);
    actor->active_flag_84 = 0;
    ctrl->aim_timer_1f4 = JFG_BOSS_AIM_TIMER_INIT;
    ctrl->aim_timer_1f8 = 0;
    ctrl->aim_state_14A = 0;

    if ((ctrl->zoom_disabled != 0U) || (ctrl->move_state == JFG_BOSS_MOVE_STATE_DEAD)) {
        controlDisableJoypad(1);
    }

    if (ctrl->move_state == JFG_BOSS_MOVE_STATE_DEAD) {
        s16 pitch = ctrl->aim_pitch;

        ctrl->aim_pitch = (s16)(pitch - (pitch >> 2));
        ctrl->tilt_timer_19c = (s8)(ctrl->tilt_timer_19c - (delta_ticks << JFG_BOSS_TILT_STEP_SHIFT));
        if (ctrl->tilt_timer_19c < 0) {
            ctrl->tilt_timer_19c = 0;
        }
    } else {
        s16 pitch = ctrl->aim_pitch;

        ctrl->move_state = (u8)(ctrl->move_state | JFG_BOSS_MOVE_STATE_MASK);
        if ((pitch < -JFG_BOSS_AIM_PITCH_DEADZONE) || (pitch >= (JFG_BOSS_AIM_PITCH_DEADZONE + 1))) {
            ctrl->tilt_timer_19c = (s8)(ctrl->tilt_timer_19c + (delta_ticks << JFG_BOSS_TILT_STEP_SHIFT));
            if (ctrl->tilt_timer_19c >= (JFG_BOSS_TILT_TIMER_MAX + 1)) {
                ctrl->tilt_timer_19c = JFG_BOSS_TILT_TIMER_MAX;
            }
        } else {
            ctrl->tilt_timer_19c = (s8)(ctrl->tilt_timer_19c - (delta_ticks << JFG_BOSS_TILT_STEP_SHIFT));
            if (ctrl->tilt_timer_19c < 0) {
                ctrl->tilt_timer_19c = 0;
            }
        }
    }

    if (ctrl->move_state != JFG_BOSS_MOVE_STATE_JUMP) {
        ctrl->jump_start_y = actor->pos.y;
    }

    gMod051_dogbosscontrol_bss_2 = (s16)ctrl->weapon_cooldown_577;

    if (ctrl->hit_stun_timer_56b != 0) {
        controlDisableJoypad(1);
        ctrl->hit_stun_timer_56b = (s8)(ctrl->hit_stun_timer_56b - delta_ticks);
        if (ctrl->hit_stun_timer_56b < 0) {
            ctrl->hit_stun_timer_56b = 0;
        }
    }

    if (ctrl->weapon_cooldown_577 != 0) {
        controlDisableJoypad(1);
        ctrl->weapon_cooldown_577 = (s8)(ctrl->weapon_cooldown_577 - delta_ticks);
        if (ctrl->weapon_cooldown_577 < 0) {
            ctrl->weapon_cooldown_577 = 0;
        }
    }

    controlReadJoypad((s32)ctrl->player_id);
    controlMakeGravity(ctrl);
    dogBossClampVelocities(actor, ctrl);

    if ((actor->hitbox->hp < JFG_BOSS_DEAD_HP_THRESHOLD) &&
        (ctrl->move_state != JFG_BOSS_MOVE_STATE_DEAD)) {
        if (invulnerabilityCheat != 0U) {
            actor->hitbox->hp = JFG_BOSS_INVULN_HP_VALUE;
        } else {
            actor->hitbox->hp = 0;
            amTunePlay(JFG_BOSS_DEATH_TUNE_ID);
            ctrl->move_state = JFG_BOSS_MOVE_STATE_DEAD;
            controlKeys = 0;
            controlDkeys = 0;
            ctrl->burst_delay_53d = 0;
            frontSetInstrumentsHide(1);
            controlEmptyPlayersHand(actor);
            controlClearAimlocks(ctrl);
            jfgDogCallStep7(obj_raw, ctrl, JFG_BOSS_DOG_ANIM_DEAD);
        }
        ctrl->tilt_timer_19c = 0;
    }

    step_mode = (s32)(ctrl->move_state & (u8)(~JFG_BOSS_MOVE_STATE_MASK));
    switch (step_mode) {
    case JFG_BOSS_STEP_MODE_GROUND:
        jfgDogCallStep1(obj_raw, ctrl, delta_frames);
        break;
    case JFG_BOSS_STEP_MODE_AIR:
        jfgDogCallStep2(obj_raw, ctrl, delta_frames);
        break;
    case JFG_BOSS_STEP_MODE_DEAD:
        jfgDogCallStep3(obj_raw, ctrl, delta_frames);
        break;
    default:
        break;
    }

    if (ctrl->recoil_timer_1f6 != 0) {
        ctrl->recoil_timer_1f6 = (s8)(ctrl->recoil_timer_1f6 - delta_ticks);
        if (ctrl->recoil_timer_1f6 < 0) {
            ctrl->recoil_timer_1f6 = 0;
        }
    }

    if (allweaponsCheat != 0U) {
        char_state->weapon_count_6f = JFG_BOSS_CHEAT_WEAPONS_COUNT;
        char_state->weapon_mask = JFG_BOSS_CHEAT_WEAPONS_MASK;
    }

    ctrl->flags_540 = (u8)((u32)ctrl->flags_540 & JFG_BOSS_FLAG540_CLEAR_SPIN);
    dogBossUpdateWeapons(actor, ctrl, char_state);

    jfgDogCallStep8(obj_raw, ctrl, delta_frames);
    jfgDogCallStep9(obj_raw, ctrl, delta_frames);

    if (ctrl->shield_obj_5bc != NULL) {
        if ((ctrl->move_state & (u8)(~JFG_BOSS_MOVE_STATE_MASK)) == JFG_BOSS_STEP_MODE_SHIELD_ALT) {
            invincibilityShieldTransform(
                ctrl->shield_obj_5bc,
                JFG_BOSS_SHIELD_SCALE_X,
                JFG_BOSS_SHIELD_SCALE_ALT_Y,
                JFG_BOSS_SHIELD_TIMER
            );
        } else {
            invincibilityShieldTransform(
                ctrl->shield_obj_5bc,
                JFG_BOSS_SHIELD_SCALE_X,
                JFG_BOSS_SHIELD_SCALE_STD_Y,
                JFG_BOSS_SHIELD_TIMER
            );
        }
    }

    {
        s16 *tilt_cursor = jfgDogGetTiltCursor();

        *tilt_cursor++ = JFG_BOSS_TILT_END_MARKER;
        jfgDogSetTiltCursor(tilt_cursor);
    }

    {
        JfgBossModelInstance *inst = actor->model_slots[actor->model_idx];

        if ((inst != NULL) && (inst->needs_update != 0)) {
            JfgBossModelHeader *model_hdr = inst->model;
            s32 gun_active;
            f32 shadow_height;

            jfgBossAnimModel(inst, model_hdr, actor);
            gun_active = objMakeGunMtx(
                actor,
                inst,
                model_hdr,
                (s32)char_state->current_weapon,
                &ctrl->gun_mtx_78[0],
                &ctrl->barrel_pos.x,
                &ctrl->barrel_pos.y,
                &ctrl->barrel_pos.z
            );
            ctrl->flags_540 = (u8)((((u32)gun_active << 2) & JFG_BOSS_FLAG540_GUN_MTX) |
                                   (ctrl->flags_540 & JFG_BOSS_FLAG540_CLEAR_GUN));
            lightObject(actor, inst, actor->light_state, inst->matrices[inst->buf_idx]);
            if (model_hdr->tex_anim_count > 0U) {
                objAnimTextures(actor, model_hdr, inst, (s32)inst->needs_update);
            }
            inst->needs_update = 0;
            shadow_height = (inst->bounds_70->top_y + JFG_BOSS_SHADOW_HEIGHT_PAD) - actor->pos.y;
            if (shadow_height >= JFG_BOSS_SHADOW_MAX_HEIGHT) {
                shadow_height = gMod051_dogbosscontrol_data_1;
            }
            actor->shadow->height_q = (s8)(s32)(shadow_height * JFG_BOSS_SHADOW_SCALE);
        }
    }

    if (controlThrowWeapon(controlUpdateWeapon(actor, ctrl, delta_frames)) != 0) {
        if (actor->anim_id == JFG_BOSS_DOG_ANIM_THROW) {
            objAnimSetFrame(actor, 0.0f);
        } else {
            jfgDogCallStep7(obj_raw, ctrl, JFG_BOSS_DOG_ANIM_THROW);
        }
        ctrl->weapon_cooldown_577 = JFG_BOSS_WEAPON_COOLDOWN_TICKS;
    }

    partUpdateTriggers(actor, delta_ticks);

    if ((controlDkeys & JFG_BOSS_DKEY_CLEAR_AIMLOCKS) != 0) {
        if (ctrl->aimlock_slots[JFG_BOSS_AIMLOCK_SLOT_COUNT - 1] != NULL) {
            s32 slot_idx;

            for (slot_idx = JFG_BOSS_AIMLOCK_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
                JfgBossAimlockEntry *entry = ctrl->aimlock_slots[slot_idx];

                if (entry != NULL) {
                    entry->active_flags[ctrl->player_id] = 0U;
                    ctrl->aimlock_slots[slot_idx] = NULL;
                }
            }
        }
    }
}

void dogbosscontrol_step_1(s16 *obj_raw, s16 *ctrl_raw, s8 delta_ticks) {
    OpaquePtr actor_opaque = obj_raw;
    OpaquePtr ctrl_opaque = ctrl_raw;
    JfgBossActorObj *actor = actor_opaque;
    JfgBossPlayerCtrl *ctrl = ctrl_opaque;
    JfgBossCharState *char_state = mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    const u32 *mode_keys = jfgBossControlModeKeys();
    /* TODO: game_api.h types delta_ticks as s8; binary passes f32 delta_frames in $a2. */
    f32 delta_frames = (f32)delta_ticks;
    s32 delta_int = (s32)delta_frames;
    s32 prev_facing;
    s32 cur_yaw;
    s16 aim_yaw = 0;
    s16 aim_pitch = 0;
    f32 aim_blend;

    ctrl->turn_anim_state = 0;
    ctrl->platform_yaw_13E = 0;

    if ((char_state->current_weapon != JFG_BOSS_CHAR_NO_JUMP) &&
        ((mode_keys[3] & (u32)controlDkeys) != 0U)) {
        ctrl->move_state = JFG_BOSS_MOVE_STATE_JUMP;
        ctrl->jump_start_y = actor->pos.y;
        actor->vel.y += JFG_BOSS_JUMP_IMPULSE_Y;
        jfgDogCallStep7(obj_raw, ctrl, JFG_BOSS_DOG_ANIM_JUMP);
        charSpeak(actor, 0U);
    } else if ((controlKeys & JFG_BOSS_JOY_STRAFE_LEFT) != 0) {
        ctrl->strafe_speed -= gMod051_dogbosscontrol_data_2 * delta_frames;
        if (ctrl->strafe_speed < -JFG_BOSS_STRAFE_MAX_SPEED) {
            ctrl->strafe_speed = -JFG_BOSS_STRAFE_MAX_SPEED;
        }
    } else if ((controlKeys & JFG_BOSS_JOY_STRAFE_RIGHT) != 0) {
        ctrl->strafe_speed += gMod051_dogbosscontrol_data_3 * delta_frames;
        if (ctrl->strafe_speed > JFG_BOSS_STRAFE_MAX_SPEED) {
            ctrl->strafe_speed = JFG_BOSS_STRAFE_MAX_SPEED;
        }
    } else {
        ctrl->strafe_speed *= Powerf(jfgDogStrafeFrictionBase(), delta_int);
        if ((ctrl->strafe_speed > gMod051_dogbosscontrol_data_4) &&
            (ctrl->strafe_speed < gMod051_dogbosscontrol_data_5)) {
            ctrl->strafe_speed = 0.0f;
        }
    }

    prev_facing = (s32)(u16)ctrl->facing_yaw;
    ctrl->facing_yaw = actor->rot.x;

    if (gMod051_dogbosscontrol_bss_2 == 0) {
        if (jfgBossGetManualAim(actor, ctrl, &aim_yaw, &aim_pitch, delta_frames) != 0) {
            camSetZoom((s32)ctrl->player_id, ctrl->zoom_factor);
        }
    } else {
        aim_yaw = ctrl->head_yaw_1dc;
        aim_pitch = (s16)(ctrl->head_pitch_1de - ctrl->aim_pitch);
    }

    cur_yaw = (s32)(u16)ctrl->facing_yaw;
    ctrl->facing_yaw = (s16)prev_facing;

    if ((cur_yaw < prev_facing) && ((prev_facing - cur_yaw) >= JFG_BOSS_FACING_WRAP_HALF)) {
        cur_yaw += JFG_BOSS_FACING_WRAP_FULL;
    }
    if ((prev_facing < cur_yaw) && ((cur_yaw - prev_facing) >= JFG_BOSS_FACING_WRAP_HALF)) {
        prev_facing += JFG_BOSS_FACING_WRAP_FULL;
    }
    if (prev_facing < cur_yaw) {
        if ((cur_yaw - prev_facing) >= (JFG_BOSS_FACING_MAX_STEP + 1)) {
            cur_yaw = prev_facing + JFG_BOSS_FACING_MAX_STEP;
        }
    } else if ((prev_facing - cur_yaw) >= (JFG_BOSS_FACING_MAX_STEP + 1)) {
        cur_yaw = prev_facing - JFG_BOSS_FACING_MAX_STEP;
    }
    actor->rot.x = (s16)cur_yaw;

    aim_blend = 1.0f - Powerf(gMod051_dogbosscontrol_data_6, delta_int);
    ctrl->aim_reticle_y = dAngle(ctrl->aim_reticle_y, aim_pitch, aim_blend);
    aim_pitch = (s16)(aim_pitch + ctrl->aim_pitch);
    ctrl->head_yaw_1dc = dAngle(ctrl->head_yaw_1dc, aim_yaw, aim_blend);
    ctrl->head_pitch_1de = dAngle(ctrl->head_pitch_1de, aim_pitch, aim_blend);
    ctrl->aim_reticle_x = dAngle(ctrl->aim_reticle_x, aim_yaw, aim_blend);
    ctrl->aim_yaw_1d0 = dAngle(ctrl->aim_yaw_1d0, aim_pitch, aim_blend);

    ctrl->target_yaw_1c6 = (s16)(ctrl->aim_reticle_x + actor->rot.x);
    ctrl->aim_yaw_1ca = ctrl->target_yaw_1c6;
    ctrl->target_pitch_1c8 = (s16)(ctrl->aim_yaw_1d0 + actor->rot.y);
    ctrl->aim_pitch_1cc = ctrl->target_pitch_1c8;

    aim_yaw = ctrl->aim_reticle_x;
    aim_pitch = ctrl->aim_yaw_1d0;
    if (ctrl->recoil_timer_1f6 != 0) {
        s32 recoil_angle = (s32)(s16)((s32)ctrl->recoil_timer_1f6 << JFG_BOSS_RECOIL_SIN_SHIFT);
        s32 sin_val = mathSin((u32)recoil_angle);

        aim_pitch = (s16)(aim_pitch + (((s32)ctrl->recoil_amount_1f7 * sin_val) >> JFG_BOSS_RECOIL_DIV_SHIFT));
    }

    dogbosscontrol_step_5(ctrl->head_pitch_1de, ctrl->head_yaw_1dc);
    dogbosscontrol_step_4(ctrl_raw, aim_pitch, aim_yaw);
}

void dogbosscontrol_step_2(s16 *obj_raw, s16 *ctrl_raw, f32 delta_frames) {
    OpaquePtr actor_opaque = obj_raw;
    OpaquePtr ctrl_opaque = ctrl_raw;
    JfgBossActorObj *actor = actor_opaque;
    JfgBossPlayerCtrl *ctrl = ctrl_opaque;

    if ((actor->vel.y < 0.0f) && (actor->pos.y < ctrl->jump_start_y)) {
        ctrl->strafe_speed *= Powerf(gMod051_dogbosscontrol_data_7, (s32)delta_frames);
        if ((ctrl->strafe_speed > gMod051_dogbosscontrol_data_8) &&
            (ctrl->strafe_speed < gMod051_dogbosscontrol_data_9)) {
            ctrl->strafe_speed = 0.0f;
        }
    }
}

void dogbosscontrol_step_3(s16 *obj_raw, s16 *ctrl_raw, f32 delta_frames) {
    OpaquePtr actor_opaque = obj_raw;
    OpaquePtr ctrl_opaque = ctrl_raw;
    JfgBossActorObj *actor = actor_opaque;
    JfgBossPlayerCtrl *ctrl = ctrl_opaque;

    actor->hitbox->hp = 0;
    mainPauseDisable(JFG_BOSS_PAUSE_DISABLE_FRAMES);
    ctrl->strafe_speed *= Powerf(gMod051_dogbosscontrol_data_10, (s32)delta_frames);
    ctrl->tilt_timer_19c = 0;
    if (actor->anim_time == 1.0f) {
        jfgDogCallFrozen(actor, ctrl);
    }
}

void dogbosscontrol_step_4(s16 *ctrl_raw, s16 pitch, s16 yaw) {
    OpaquePtr ctrl_opaque = ctrl_raw;
    JfgBossPlayerCtrl *ctrl = ctrl_opaque;
    s16 *tilt_cursor = jfgDogGetTiltCursor();

    if (ctrl->char_slot == JFG_BOSS_CHAR_SLOT_ALT) {
        tilt_cursor[0] = JFG_BOSS_TILT_CMD_ALT_PITCH;
        tilt_cursor[1] = pitch;
        tilt_cursor[2] = JFG_BOSS_TILT_CMD_ALT_YAW;
        tilt_cursor[3] = yaw;
    } else {
        tilt_cursor[0] = JFG_BOSS_TILT_CMD_STD_PITCH;
        tilt_cursor[1] = pitch;
        tilt_cursor[2] = JFG_BOSS_TILT_CMD_STD_YAW;
        tilt_cursor[3] = yaw;
    }
    jfgDogSetTiltCursor(tilt_cursor + 4);
}

void dogbosscontrol_step_5(s16 pitch, s16 yaw) {
    s16 clamped_pitch = pitch;
    s16 *tilt_cursor = jfgDogGetTiltCursor();

    if (clamped_pitch >= (JFG_BOSS_AIM_PITCH_MAX + 1)) {
        clamped_pitch = JFG_BOSS_AIM_PITCH_MAX;
    } else if (clamped_pitch < JFG_BOSS_AIM_PITCH_MIN) {
        clamped_pitch = JFG_BOSS_AIM_PITCH_MIN;
    }

    tilt_cursor[0] = JFG_BOSS_TILT_CMD_HEAD_PITCH;
    tilt_cursor[1] = clamped_pitch;
    tilt_cursor[2] = JFG_BOSS_TILT_CMD_HEAD_YAW;
    tilt_cursor[3] = yaw;
    jfgDogSetTiltCursor(tilt_cursor + 4);
}
