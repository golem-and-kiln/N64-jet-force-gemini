/* Vela main character/boss controller update loop (girlBossControl). */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b02.h"

void girlBossControl(s16 *obj_raw, s32 frames) {
    JfgGirlBossObj *obj = (OpaquePtr)obj_raw;
    JfgGirlPlayerControl *ctrl = obj->state;
    JfgGirlBossCharState *char_state = mainGetGameCharacter(ctrl->player_id, ctrl->char_slot);
    const JfgGirlControlModeKeyTable *mode_keys = jfgGirlGetControlModeKeys();
    f32 dt = (f32)frames;
    s16 *tilt_cursor = NULL;

    jfgGirlTiltCursorSet(ctrl->tilt_list_240);
    obj->runtime_flags = 0;
    ctrl->flags_1F4 = 0x0F;
    ctrl->flags_1F8 = 0;

    if (ctrl->zoom_disabled != 0 || ctrl->move_state == JFG_GIRL_STATE_DEAD) {
        controlDisableJoypad(1);
    }

    if (ctrl->move_state != JFG_GIRL_STATE_DEAD) {
        s16 pitch = ctrl->aim_pitch;
        ctrl->move_state = (u8)(ctrl->move_state | JFG_GIRL_STATE_GROUND);
        if (pitch < -JFG_GIRL_PITCH_TILT_THRESH || pitch > JFG_GIRL_PITCH_TILT_THRESH) {
            ctrl->tilt_timer_19C = (s8)(ctrl->tilt_timer_19C + (frames * 8));
            if (ctrl->tilt_timer_19C > JFG_GIRL_TILT_TIMER_MAX) {
                ctrl->tilt_timer_19C = JFG_GIRL_TILT_TIMER_MAX;
            }
        } else {
            ctrl->tilt_timer_19C = (s8)(ctrl->tilt_timer_19C - (frames * 8));
            if (ctrl->tilt_timer_19C < 0) {
                ctrl->tilt_timer_19C = 0;
            }
        }
    } else {
        ctrl->aim_pitch = (s16)(ctrl->aim_pitch - (ctrl->aim_pitch >> 2));
        ctrl->tilt_timer_19C = (s8)(ctrl->tilt_timer_19C - (frames * 8));
        if (ctrl->tilt_timer_19C < 0) {
            ctrl->tilt_timer_19C = 0;
        }
    }

    if (ctrl->move_state != JFG_GIRL_STATE_AIR) {
        ctrl->ground_y_57C = obj->pos.y;
    }

    gMod052_girlbosscontrol_bss_2 = ctrl->aim_lock_timer_577;

    if (ctrl->input_lock_timer_56B != 0) {
        controlDisableJoypad(1);
        ctrl->input_lock_timer_56B = (s8)(ctrl->input_lock_timer_56B - frames);
        if (ctrl->input_lock_timer_56B < 0) {
            ctrl->input_lock_timer_56B = 0;
        }
    }

    if (ctrl->aim_lock_timer_577 != 0) {
        controlDisableJoypad(1);
        ctrl->aim_lock_timer_577 = (s8)(ctrl->aim_lock_timer_577 - frames);
        if (ctrl->aim_lock_timer_577 < 0) {
            ctrl->aim_lock_timer_577 = 0;
        }
    }

    controlReadJoypad(ctrl->player_id);
    controlMakeGravity(ctrl);
    if (ctrl->ground_vel_04 != 0.0f) {
        ctrl->ground_vel_04 = 0.0f;
    }

    if (obj->vel.x < -JFG_GIRL_VEL_XZ_LIMIT) {
        obj->vel.x = -JFG_GIRL_VEL_XZ_LIMIT;
    }
    if (obj->vel.x > JFG_GIRL_VEL_XZ_LIMIT) {
        obj->vel.x = JFG_GIRL_VEL_XZ_LIMIT;
    }
    if (obj->vel.y < JFG_GIRL_VEL_Y_MIN) {
        obj->vel.y = JFG_GIRL_VEL_Y_MIN;
    }
    if (obj->vel.y > JFG_GIRL_VEL_Y_MAX) {
        obj->vel.y = JFG_GIRL_VEL_Y_MAX;
    }
    if (obj->vel.z < -JFG_GIRL_VEL_XZ_LIMIT) {
        obj->vel.z = -JFG_GIRL_VEL_XZ_LIMIT;
    }
    if (obj->vel.z > JFG_GIRL_VEL_XZ_LIMIT) {
        obj->vel.z = JFG_GIRL_VEL_XZ_LIMIT;
    }
    if (ctrl->vel_z_08 < -JFG_GIRL_VEL_XZ_LIMIT) {
        ctrl->vel_z_08 = -JFG_GIRL_VEL_XZ_LIMIT;
    }
    if (ctrl->vel_z_08 > JFG_GIRL_VEL_XZ_LIMIT) {
        ctrl->vel_z_08 = JFG_GIRL_VEL_XZ_LIMIT;
    }

    if (obj->hitbox->hp < JFG_GIRL_HP_MIN_ALIVE && ctrl->move_state != JFG_GIRL_STATE_DEAD) {
        if (invulnerabilityCheat != 0) {
            obj->hitbox->hp = JFG_GIRL_HP_INVULN;
        } else {
            obj->hitbox->hp = 0;
            amTunePlay(JFG_GIRL_TUNE_DEATH);
            ctrl->move_state = JFG_GIRL_STATE_DEAD;
            controlKeys = 0;
            controlDkeys = 0;
            ctrl->weapon_ready_53D = 0;
            frontSetInstrumentsHide(1);
            controlEmptyPlayersHand(obj);
            controlClearAimlocks(ctrl);
            girlbosscontrol_step_6(obj_raw, obj->state, JFG_GIRL_ACT_DEATH, NULL);
        }
        ctrl->tilt_timer_19C = 0;
    }

    switch ((s32)ctrl->move_state & JFG_GIRL_STATE_MASK) {
    case 0:
        girlbosscontrol_step_1(obj_raw, obj->state, (s8)frames);
        break;
    case 3:
        girlbosscontrol_step_2(obj_raw, obj->state, dt);
        break;
    case 10:
        girlbosscontrol_step_3(obj_raw, obj->state, dt);
        break;
    default:
        break;
    }

    if (ctrl->osc_timer_1F6 != 0) {
        ctrl->osc_timer_1F6 = (s8)(ctrl->osc_timer_1F6 - frames);
        if (ctrl->osc_timer_1F6 < 0) {
            ctrl->osc_timer_1F6 = 0;
        }
    }

    if (allweaponsCheat != 0) {
        char_state->weapon_count = JFG_GIRL_WEAPONS_ALL_COUNT;
        char_state->weapon_mask = JFG_GIRL_WEAPONS_ALL_MASK;
    }

    ctrl->flags_540 = (u8)(ctrl->flags_540 & 0xCF);

    if ((s32)char_state->weapon_count >= 2) {
        u8 prev_weapon = char_state->current_weapon;
        s8 cached_weapon = ctrl->last_weapon_585;

        if ((s32)prev_weapon != (s32)cached_weapon && disablejoy == 0) {
            jfgGirlSelectWeapon(obj, ctrl, (s32)cached_weapon);
        } else if ((mode_keys->next_weapon_key & (u32)controlDkeys) != 0U) {
            jfgGirlSelectNextWeapon(obj, ctrl);
        } else if ((mode_keys->prev_weapon_key & (u32)controlDkeys) != 0U) {
            jfgGirlSelectPreviousWeapon(obj, ctrl);
        } else {
            JfgGirlBossGameState *game_state = mainGetGame();
            const s32 *quick_keys = jfgGirlQuickWeaponKeys();
            s32 slot = 0;

            for (slot = 0; slot < JFG_GIRL_QUICK_WEAPON_COUNT; slot++) {
                if ((quick_keys[slot] & controlDkeys) != 0) {
                    if (jfgGirlSelectWeapon(obj, ctrl, (s32)game_state->quick_weapon_slots[slot]) != 0) {
                        break;
                    }
                }
            }
        }

        if (prev_weapon != char_state->current_weapon) {
            ctrl->weapon_anim_flag_538 = 0;
            ctrl->weapon_ready_53D = 0;
            ctrl->last_weapon_585 = (s8)char_state->current_weapon;
        }
    }

    girlbosscontrol_step_7(obj_raw, obj->state, dt);
    girlbosscontrol_step_8(obj_raw, obj->state, dt);

    if (ctrl->shield_obj_5BC != NULL) {
        if (((s32)ctrl->move_state & JFG_GIRL_STATE_MASK) == 1) {
            invincibilityShieldTransform(ctrl->shield_obj_5BC, 1.0f, 0.75f, JFG_GIRL_SHIELD_DUR_TICKS);
        } else {
            invincibilityShieldTransform(ctrl->shield_obj_5BC, 1.0f, 1.0f, JFG_GIRL_SHIELD_DUR_TICKS);
        }
    }

    tilt_cursor = jfgGirlTiltCursorGet();
    if (deformedchars != 0) {
        const s32 *part_ids = jfgGirlDeformedPartIds();
        const f32 *part_scales = jfgGirlDeformedPartScales();
        s32 idx = 0;

        for (idx = JFG_GIRL_DEFORM_PART_COUNT - 1; idx >= 0; idx--) {
            s32 base_cmd = part_ids[idx] * 6;
            s16 scale_x = jfgGirlScaleToFixed15(part_scales[idx]);
            s16 scale_y = jfgGirlScaleToFixed15(part_scales[idx]);
            s16 scale_z = jfgGirlScaleToFixed15(part_scales[idx]);

            tilt_cursor[0] = (s16)((base_cmd + 0) | JFG_GIRL_TILT_CMD_SCALE_BIT);
            tilt_cursor[1] = scale_x;
            tilt_cursor[2] = (s16)((base_cmd + 2) | JFG_GIRL_TILT_CMD_SCALE_BIT);
            tilt_cursor[3] = scale_y;
            tilt_cursor[4] = (s16)((base_cmd + 4) | JFG_GIRL_TILT_CMD_SCALE_BIT);
            tilt_cursor[5] = scale_z;
            tilt_cursor += 6;
        }
    }
    *tilt_cursor = JFG_GIRL_TILT_CMD_END;
    tilt_cursor++;
    jfgGirlTiltCursorSet(tilt_cursor);

    {
        JfgGirlBossAnimInst *anim_inst = obj->subobj_list[(s32)obj->subobj_idx];
        if (anim_inst != NULL && anim_inst->dirty != 0) {
            JfgGirlBossAnimDef *anim_def = anim_inst->def;
            s32 gun_ok = 0;
            f32 shadow_height = 0.0f;

            modGenAnimMatrices(jfgGirlAnimInstAsBytePtr(anim_inst), anim_def, obj, 1.0f, 0.0f);
            gun_ok = objMakeGunMtx(
                obj,
                anim_inst,
                anim_def,
                (s32)char_state->current_weapon,
                ctrl->gun_mtx_78,
                &ctrl->barrel_pos.x,
                &ctrl->barrel_pos.y,
                &ctrl->barrel_pos.z
            );
            ctrl->flags_540 = (u8)((((u32)gun_ok << 2) & 4U) | (ctrl->flags_540 & 0xFBU));
            lightObject(obj, anim_inst, obj->light, anim_inst->light_tables[(s32)anim_inst->light_idx]);
            if (anim_def->tex_anim_count > 0) {
                objAnimTextures(obj, anim_def, anim_inst, (s32)anim_inst->dirty);
            }
            anim_inst->dirty = 0;
            shadow_height = (anim_inst->cam_target->ground_y + 4.0f) - obj->pos.y;
            if (shadow_height >= JFG_GIRL_LIGHT_MAX_DIFF) {
                shadow_height = gMod052_girlbosscontrol_data_3;
            }
            obj->shadow->alpha = (s8)(s32)(shadow_height * 4.0f);
        }
    }

    switch (controlThrowWeapon(controlUpdateWeapon(obj, ctrl, dt))) {
    case 1:
        if (obj->cur_anim_id == JFG_GIRL_ACT_THROW_A) {
            objAnimSetFrame(obj, 0.0f);
        } else {
            girlbosscontrol_step_6(obj_raw, obj->state, JFG_GIRL_ACT_THROW_A, NULL);
        }
        ctrl->aim_lock_timer_577 = JFG_GIRL_TILT_TIMER_MAX;
        break;
    case 2:
        if (obj->cur_anim_id == JFG_GIRL_ACT_THROW_B) {
            objAnimSetFrame(obj, 0.0f);
        } else {
            girlbosscontrol_step_6(obj_raw, obj->state, JFG_GIRL_ACT_THROW_B, NULL);
        }
        ctrl->aim_lock_timer_577 = JFG_GIRL_TILT_TIMER_MAX;
        break;
    default:
        break;
    }

    partUpdateTriggers(obj, frames);

    if ((controlDkeys & JFG_GIRL_KEY_CLEAR_LOCKS) != 0 &&
        ctrl->aim_locks[JFG_GIRL_AIM_LOCK_COUNT - 1] != NULL) {
        s32 lock_idx = 0;
        for (lock_idx = JFG_GIRL_AIM_LOCK_COUNT - 1; lock_idx >= 0; lock_idx--) {
            if (ctrl->aim_locks[lock_idx] != NULL) {
                ctrl->aim_locks[lock_idx]->locked_by_player[(s32)ctrl->player_id] = 0;
                ctrl->aim_locks[lock_idx] = NULL;
            }
        }
    }
}
