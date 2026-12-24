/* Jet Force Gemini Vela player controller update loop (mod_objects_3_ops): implements girlControl. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b21.h"

void girlControl(OpaquePtr obj_raw, s32 frames) {
    JfgGirlCtrlObj *obj = obj_raw;
    Wave8ModsObjectsJfgGirlCtrlState *ctrl = obj->state;
    JfgGirlCtrlCharState *char_state = mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    const JfgGirlCtrlModeKeyTable *mode_keys = jfgGirlCtrlGetModeKeys();
    const JfgGirlCtrlWeaponDef *weapon_table = jfgGirlCtrlGetWeaponTable();
    const JfgGirlCtrlWeaponDef *cur_weapon_def = NULL;
    f32 dt = (f32)frames;
    f32 stick_mag = 0.0f;
    s16 stick_yaw = 0;
    s32 is_submerged = 0;
    s32 poly_flags = 0;
    s32 fall_eligible = 0;
    Vec3s ypr_angles;
    Vec3f forward_dir;
    s16 *tilt_cursor = NULL;
    JfgGirlCtrlAnimInst *anim_inst = NULL;

    gMod015_girlcontrol_bss_6 = 0;
    obj->runtime_flags = 0;
    jfgGirlCtrlTiltCursorSet(ctrl->tilt_list_240);
    gMod015_girlcontrol_bss_5 = 0;

    if (ctrl->move_state != JFG_GIRL_CTRL_STATE_AIR) {
        ctrl->prev_move_state_56A = 0U;
    }

    ctrl->swim_active_flag = 0;
    ctrl->angle_11E = 0;
    ctrl->attitude_pitch_120 = 0;
    gMod015_girlcontrol_bss_1 = 0;
    gMod015_girlcontrol_bss_2 = 0;

    if (ctrl->move_state == JFG_GIRL_CTRL_STATE_HANG ||
        ctrl->move_state == JFG_GIRL_CTRL_STATE_GRAB ||
        ctrl->move_state == JFG_GIRL_CTRL_STATE_LEDGE_UP ||
        ctrl->move_state == JFG_GIRL_CTRL_STATE_SPECIAL) {
        ctrl->platform_obj_510 = ctrl->hang_platform_16C;
    } else {
        ctrl->hang_platform_16C = 0;
    }

    controlPlatform(obj_raw, ctrl, jfgGirlCtrlFloatToWord(dt));
    controlAttitude(obj_raw, ctrl, jfgGirlCtrlFloatToWord(dt));
    controlSquashCheckPrior(obj_raw, ctrl, frames);

    gMod015_girlcontrol_bss_7 = JFG_GIRL_CTRL_SENSITIVITY_DEF;
    if (multiPlayerGame != 0U) {
        if (ctrl->char_id_189 == JFG_GIRL_CTRL_CHAR_LUPUS) {
            gMod015_girlcontrol_bss_7 = gMod015_girlcontrol_data_10;
        } else if (ctrl->char_id_189 >= 4) {
            gMod015_girlcontrol_bss_7 = gMod015_girlcontrol_data_11;
        }
    }

    gMod015_girlcontrol_bss_4 = (s16)ctrl->aim_lock_timer_577;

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

    if (ctrl->fade_block_1F9 != 0U ||
        ctrl->fade_block_1FA != 0U ||
        ctrl->squash_ignore_timer_186 != 0 ||
        ctrl->fade_block_198 != 0U ||
        ctrl->under_poly_5EE != 0U ||
        ctrl->move_state == JFG_GIRL_CTRL_STATE_DEAD ||
        ctrl->lock_5C0 != 0) {
        controlDisableJoypad(1);
    }

    if (ctrl->transformer_active != 0U || ctrl->sidekick_mode_10D != 0U) {
        controlDisableJoypad(1);
        if (obj->cur_anim_id != JFG_GIRL_CTRL_ACT_SIDEKICK_LOCK) {
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_SIDEKICK_LOCK, 0.0f);
        }
    }

    if (ctrl->fade_block_1FA >= 2U) {
        ctrl->fade_block_1FA = 0U;
    }
    if (ctrl->fade_block_198 >= 2U) {
        ctrl->fade_block_198 = 0U;
    }
    if (ctrl->sidekick_mode_10D == 4U) {
        ctrl->sidekick_mode_10D = 0U;
        ctrl->vel_594 = 0.0f;
    }

    controlReadJoypad((s32)ctrl->player_id);
    controlMakeGravity(ctrl);

    if (obj->vel.x < -JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        obj->vel.x = -JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (obj->vel.x > JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        obj->vel.x = JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (obj->vel.y < JFG_GIRL_CTRL_VEL_Y_MIN) {
        obj->vel.y = JFG_GIRL_CTRL_VEL_Y_MIN;
    }
    if (obj->vel.y > JFG_GIRL_CTRL_VEL_Y_MAX) {
        obj->vel.y = JFG_GIRL_CTRL_VEL_Y_MAX;
    }
    if (obj->vel.z < -JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        obj->vel.z = -JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (obj->vel.z > JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        obj->vel.z = JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (ctrl->move_speed_04 < -JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        ctrl->move_speed_04 = -JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (ctrl->move_speed_04 > JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        ctrl->move_speed_04 = JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (ctrl->vel_z_08 < -JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        ctrl->vel_z_08 = -JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }
    if (ctrl->vel_z_08 > JFG_GIRL_CTRL_VEL_XZ_LIMIT) {
        ctrl->vel_z_08 = JFG_GIRL_CTRL_VEL_XZ_LIMIT;
    }

    controlFSUvels(obj_raw, jfgGirlCtrlPtrToWord(ctrl));

    ypr_angles.x = (s16)(-ctrl->aim_yaw_11C);
    ypr_angles.y = (s16)(-obj->rot_y);
    ypr_angles.z = (s16)(-obj->rot_z);
    forward_dir.x = 0.0f;
    forward_dir.y = -1.0f;
    forward_dir.z = 0.0f;
    mathOneFloatYPR(&ypr_angles.x, &forward_dir);
    ctrl->forward_x_54 = forward_dir.x;
    ctrl->forward_y_58 = forward_dir.y;
    ctrl->forward_z_50 = forward_dir.z;

    stick_mag = sqrtf((f32)((controlXjoy * controlXjoy) + (controlYjoy * controlYjoy)));
    if (stick_mag > JFG_GIRL_CTRL_JOY_MAX_MAG) {
        stick_mag = JFG_GIRL_CTRL_JOY_MAX_MAG;
    }
    stick_mag *= gMod015_girlcontrol_bss_7;
    if (stick_mag != 0.0f) {
        const JfgGirlCtrlCamObj *cam = jfgGirlCtrlGetCam();
        stick_yaw = (s16)(Arctanf((f32)controlXjoy, (f32)(-controlYjoy)) - (s32)cam->yaw);
    } else {
        stick_yaw = ctrl->aim_yaw_11C;
    }

    if ((ctrl->move_state == JFG_GIRL_CTRL_STATE_GROUND ||
         ctrl->move_state == JFG_GIRL_CTRL_STATE_CLIMB ||
         ctrl->move_state == JFG_GIRL_CTRL_STATE_SLIDE) &&
        (ctrl->shape->ground_mask & ctrl->ground_bit_532) == 0U &&
        ctrl->sidekick_mode_10D == 0U &&
        ctrl->transformer_active == 0U) {
        fall_eligible = 1;
    } else if ((ctrl->move_state == JFG_GIRL_CTRL_STATE_RUN ||
                ctrl->move_state == JFG_GIRL_CTRL_STATE_WALK) &&
               (ctrl->shape->ground_mask & ctrl->ground_bit_532) == 0U &&
               (ctrl->shape->air_mask_06 & ctrl->ground_bit_532) == 0U &&
               (ctrl->shape->air_mask_07 & ctrl->ground_bit_532) == 0U) {
        fall_eligible = 1;
    }

    if (fall_eligible != 0) {
        ctrl->fall_timer_185 = (s8)(ctrl->fall_timer_185 + frames);
        if (ctrl->fall_timer_185 >= JFG_GIRL_CTRL_FALL_TRIGGER_TICKS) {
            u8 prev_state = ctrl->move_state;
            ctrl->ground_y_57C = obj->pos.y;
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_FALL, 0.0f);
            ctrl->move_state = JFG_GIRL_CTRL_STATE_AIR;
            ctrl->hover_state = 0;
            ctrl->prev_move_state_56A = prev_state;
        }
    } else {
        ctrl->fall_timer_185 = 0;
    }

    if (((ctrl->shape->ground_mask & ctrl->ground_bit_532) != 0U &&
         ctrl->move_state != JFG_GIRL_CTRL_STATE_AIR) ||
        ctrl->move_state == JFG_GIRL_CTRL_STATE_SWIM) {
        ctrl->ground_y_57C = obj->pos.y;
    }

    cur_weapon_def = &weapon_table[char_state->current_weapon];
    if (ctrl->move_state != JFG_GIRL_CTRL_STATE_CLIMB &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_SLIDE &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_DEAD) {
        controlUpdatePlayerAim(
            obj_raw,
            ctrl,
            cur_weapon_def->aim_max_range,
            cur_weapon_def->aim_cone_yaw,
            cur_weapon_def->aim_cone_pitch,
            cur_weapon_def->aim_lock_yaw,
            cur_weapon_def->aim_lock_pitch
        );
    } else {
        if (ctrl->flags_1F4 != 0) {
            ctrl->flags_1F8 = (s8)(ctrl->flags_1F8 - frames);
            if (ctrl->flags_1F8 < 0) {
                ctrl->flags_1F8 = 0;
            }
        }
        ctrl->flags_1F4 = 1;
    }

    if (ctrl->move_state != JFG_GIRL_CTRL_STATE_DEAD) {
        controlFadePlayer(ctrl, NULL, frames);
    }

    girlcontrol_step_23(ctrl);

    if (ctrl->move_state == JFG_GIRL_CTRL_STATE_SWIM &&
        obj->cur_anim_id == JFG_GIRL_CTRL_ACT_SWIM_MOVE) {
        ctrl->blend_138 += (1.0f - Powerf(gMod015_girlcontrol_data_13, frames)) * (1.0f - ctrl->blend_138);
    } else {
        ctrl->blend_138 += (1.0f - Powerf(gMod015_girlcontrol_data_12, frames)) * (0.0f - ctrl->blend_138);
    }

    poly_flags = trackPolyHeight(obj->pos.x, obj->pos.z, &ctrl->poly_height_5C, (s32)JFG_GIRL_CTRL_POLY_WATER_MASK);
    if (poly_flags < 0 && obj->pos.y < ctrl->poly_height_5C) {
        ctrl->under_poly_5EE = 1U;
    }
    if ((poly_flags & JFG_GIRL_CTRL_POLY_WATER_BIT) != 0 && obj->pos.y < ctrl->poly_height_5C) {
        ctrl->in_water_02 = 1U;
        ctrl->water_depth_60 = ctrl->poly_height_5C - obj->pos.y;
        if (ctrl->water_mode_03 != 1U && ctrl->water_vel_74 < 0.0f) {
            girlcontrol_step_3(obj_raw, ctrl, frames);
        }
        if (ctrl->water_depth_60 > gMod015_girlcontrol_bss_9) {
            is_submerged = 1;
        }
    } else {
        ctrl->in_water_02 = 0U;
        ctrl->water_depth_60 = 0.0f;
    }

    if ((ctrl->move_state < JFG_GIRL_CTRL_STATE_SWIM ||
         ctrl->move_state == JFG_GIRL_CTRL_STATE_SLIDE ||
         ctrl->move_state == JFG_GIRL_CTRL_STATE_CLIMB) &&
        is_submerged != 0) {
        f32 move_vel = ctrl->move_speed_04;
        ctrl->move_state = JFG_GIRL_CTRL_STATE_SWIM;
        ctrl->tilt_12A = 0;
        ctrl->tilt_12C = 0;
        ctrl->flags_540 &= (u8)~JFG_GIRL_CTRL_FLAG540_CHARGING;
        ctrl->weapon_ready_53D = 0;
        ctrl->weapon_anim_flag_538 = 0;
        ctrl->swim_yaw_128 = ctrl->aim_yaw_11C;
        if (move_vel > -JFG_GIRL_CTRL_SWIM_VEL_EPS && move_vel < JFG_GIRL_CTRL_SWIM_VEL_EPS) {
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_SWIM_IDLE, 0.0f);
        } else {
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_SWIM_MOVE, 0.0f);
        }
    }

    if (obj->hitbox->hp < JFG_GIRL_CTRL_HP_MIN_ALIVE && ctrl->move_state != JFG_GIRL_CTRL_STATE_DEAD) {
        if (invulnerabilityCheat != 0U) {
            obj->hitbox->hp = JFG_GIRL_CTRL_HP_INVULN;
        } else {
            obj->hitbox->hp = 0;
            if (multiPlayerGame == 0U) {
                amTunePlay(JFG_GIRL_CTRL_TUNE_DEATH);
            } else {
                objEnsureNotTargetted(jfgGirlCtrlPtrToWord(obj));
            }
            ctrl->move_state = JFG_GIRL_CTRL_STATE_DEAD;
            controlKeys = 0;
            controlDkeys = 0;
            ctrl->weapon_ready_53D = 0;
            controlEmptyPlayersHand(obj_raw);
            controlClearAimlocks(ctrl);
            ctrl->dead_flag_194 = 0;
            controlMakeGravity(ctrl);
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_DEATH, 0.0f);
        }
    }

    if (ctrl->move_state != JFG_GIRL_CTRL_STATE_GROUND &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_RUN) {
        ctrl->apply_platform_yaw_13E = 0U;
        if (ctrl->move_state != JFG_GIRL_CTRL_STATE_WALK) {
            ctrl->flags_576 = 0;
        }
    }

    controlUpdateBreathing(ctrl, dt);

    switch (ctrl->move_state) {
    case JFG_GIRL_CTRL_STATE_GROUND:
        girlcontrol_step_6(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_WALK:
        girlcontrol_step_7(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_RUN:
        girlcontrol_step_8(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_AIR:
        girlcontrol_step_9(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_SWIM:
        girlcontrol_step_24(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_CLIMB:
        girlcontrol_step_11(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_HANG:
        girlcontrol_step_20(obj_raw, ctrl, dt);
        break;
    case JFG_GIRL_CTRL_STATE_LEDGE_UP:
        girlcontrol_step_22(obj_raw, ctrl, frames);
        break;
    case JFG_GIRL_CTRL_STATE_GRAB:
        girlcontrol_step_21(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_DEAD:
        jfgGirlCtrlStep26(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_SLIDE:
        girlcontrol_step_12(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    case JFG_GIRL_CTRL_STATE_SPECIAL:
        jfgGirlCtrlStep27(obj_raw, ctrl, stick_mag, stick_yaw, dt);
        break;
    default:
        break;
    }

    if (ctrl->move_state != JFG_GIRL_CTRL_STATE_AIR && ctrl->jet_active_14A != 0) {
        if (ctrl->move_state != JFG_GIRL_CTRL_STATE_DEAD &&
            ctrl->move_state != JFG_GIRL_CTRL_STATE_SWIM &&
            ctrl->hit_stun_timer_14B <= 0) {
            ctrl->vel_594 = 0.0f;
        }
        ctrl->jet_active_14A = 0;
    }

    if (ctrl->move_state == JFG_GIRL_CTRL_STATE_SWIM) {
        ctrl->swim_flag_53C = 1;
    } else if (ctrl->move_state != JFG_GIRL_CTRL_STATE_AIR) {
        ctrl->swim_flag_53C = 0;
    }

    if (ctrl->osc_timer_1F6 != 0) {
        ctrl->osc_timer_1F6 = (s8)(ctrl->osc_timer_1F6 - frames);
        if (ctrl->osc_timer_1F6 < 0) {
            ctrl->osc_timer_1F6 = 0;
        }
    }

    if (allweaponsCheat != 0U) {
        char_state->weapon_count = JFG_GIRL_CTRL_WEAPONS_ALL_COUNT;
        char_state->weapon_mask = JFG_GIRL_CTRL_WEAPONS_ALL_MASK;
    }

    if ((char_state->weapon_mask & JFG_GIRL_CTRL_ITEM_JETPACK_FLAG) != 0U &&
        mainPlayerHas((s32)ctrl->player_id) == 0) {
        mainPlayerCollected((s32)ctrl->player_id, (s32)ctrl->char_slot);
    }

    ctrl->flags_540 &= (u8)~JFG_GIRL_CTRL_FLAG540_SPIN_MASK;

    if (char_state->weapon_count >= 2U) {
        u8 prev_weapon = char_state->current_weapon;
        s8 cached_weapon = ctrl->last_weapon_585;

        if ((s32)prev_weapon != (s32)cached_weapon && disablejoy == 0) {
            jfgGirlCtrlSelectWeapon(obj, ctrl, (s32)cached_weapon);
        } else if ((mode_keys->next_weapon_key & (u32)controlDkeys) != 0U) {
            jfgGirlCtrlSelectNextWeapon(obj, ctrl);
        } else if ((mode_keys->prev_weapon_key & (u32)controlDkeys) != 0U) {
            jfgGirlCtrlSelectPreviousWeapon(obj, ctrl);
        } else {
            JfgGirlCtrlGameState *game_state = mainGetGame();
            const s32 *quick_keys = jfgGirlCtrlQuickWeaponKeys();
            s32 slot = 0;

            for (slot = 0; slot < JFG_GIRL_CTRL_QUICK_WEAPON_COUNT; slot++) {
                if ((quick_keys[slot] & controlDkeys) != 0) {
                    if (jfgGirlCtrlSelectWeapon(obj, ctrl, (s32)game_state->quick_weapon_slots[slot]) != 0) {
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

    girlcontrol_step_17(obj_raw, ctrl, stick_mag, dt);
    jfgGirlCtrlStep18(obj_raw, ctrl, dt);
    controlSquashCheckPost(obj_raw, ctrl, frames);

    if (ctrl->char_id_189 < 4) {
        if (ctrl->move_state == JFG_GIRL_CTRL_STATE_GROUND ||
            ctrl->move_state == JFG_GIRL_CTRL_STATE_CLIMB ||
            ctrl->move_state == JFG_GIRL_CTRL_STATE_SLIDE) {
            controlHangOK(obj_raw, ctrl, stick_mag, (f32)stick_yaw, &gMod015_girlcontrol_data_3);
        } else if (ctrl->move_state == JFG_GIRL_CTRL_STATE_AIR) {
            controlGrabOK(obj_raw, ctrl, jfgGirlCtrlFloatToWord(stick_mag), (s32)stick_yaw, &gMod015_girlcontrol_data_3);
        }
    }

    if ((ctrl->hit_flags_520 & JFG_GIRL_CTRL_HIT_LAVA_MASK) != 0 &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_DEAD &&
        ctrl->invuln_timer_5C8 == 0) {
        amSndPlay(JFG_GIRL_CTRL_SFX_BURN, &ctrl->hurt_snd_D4);
        charSpeak(obj_raw, 3U);
        obj->hitbox->hp = (s16)(obj->hitbox->hp - 0x900);
        if (obj->hitbox->hp >= 0) {
            ctrl->move_state = JFG_GIRL_CTRL_STATE_AIR;
            obj->vel.y = 6.0f;
            ctrl->hit_stun_timer_14B = JFG_GIRL_CTRL_HIT_STUN_TICKS;
            ctrl->standing_state_57A = 0;
            ctrl->vel_594 = gMod015_girlcontrol_data_14;
            ctrl->ground_y_57C = obj->pos.y;
            gMod015_girlcontrol_bss_1 |= 1;
            gMod015_girlcontrol_bss_2 |= 1;
            objAnimSetMove(obj_raw, 6, 0.0f);
        } else {
            obj->hitbox->hp = 0;
            if (multiPlayerGame != 0U) {
                hitPlayerKilledPlayer(obj_raw, obj_raw);
            }
        }
    } else if (ctrl->hit_stun_timer_14B > 0) {
        ctrl->hit_stun_timer_14B = (s8)(ctrl->hit_stun_timer_14B - frames);
        obj->runtime_flags |= 0x80;
    }

    if (ctrl->move_state != JFG_GIRL_CTRL_STATE_CLIMB &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_SLIDE &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_AIR &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_GRAB &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_SPECIAL &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_HANG &&
        ctrl->move_state != JFG_GIRL_CTRL_STATE_LEDGE_UP) {
        girlcontrol_step_19(obj_raw, ctrl, frames);
    }

    if (ctrl->shield_obj_5BC != NULL) {
        switch (ctrl->move_state) {
        case JFG_GIRL_CTRL_STATE_RUN:
            invincibilityShieldTransform(ctrl->shield_obj_5BC, 1.5f, 0.5f, JFG_GIRL_CTRL_AIM_LOCK_TICKS);
            break;
        case JFG_GIRL_CTRL_STATE_SWIM:
            invincibilityShieldTransform(ctrl->shield_obj_5BC, 1.5f, 0.5f, JFG_GIRL_CTRL_SHIELD_DUR_TICKS);
            break;
        case JFG_GIRL_CTRL_STATE_WALK:
            invincibilityShieldTransform(ctrl->shield_obj_5BC, 1.0f, 0.75f, JFG_GIRL_CTRL_SHIELD_DUR_TICKS);
            break;
        default:
            invincibilityShieldTransform(ctrl->shield_obj_5BC, 1.0f, 1.0f, JFG_GIRL_CTRL_SHIELD_DUR_TICKS);
            break;
        }
    }

    girlcontrol_step_5(obj_raw, ctrl, frames);

    if ((ctrl->flags_543 & JFG_GIRL_CTRL_FLAG543_HEAD_SCALE) != 0U) {
        tilt_cursor = jfgGirlCtrlTiltCursorGet();
        tilt_cursor[0] = 0x4030;
        tilt_cursor[1] = 0x20;
        tilt_cursor[2] = 0x4032;
        tilt_cursor[3] = 0x20;
        tilt_cursor[4] = 0x4034;
        tilt_cursor[5] = 0x20;
        tilt_cursor += 6;
        jfgGirlCtrlTiltCursorSet(tilt_cursor);
    }

    girlcontrol_step_13(obj_raw, ctrl, frames);

    tilt_cursor = jfgGirlCtrlTiltCursorGet();
    if (deformedchars != 0U && ctrl->char_id_189 != JFG_GIRL_CTRL_CHAR_LUPUS) {
        const s32 *part_ids = jfgGirlCtrlDeformedPartIds();
        const f32 *part_scales = jfgGirlCtrlDeformedPartScales();
        s32 idx = 0;

        for (idx = JFG_GIRL_CTRL_DEFORM_PART_COUNT - 1; idx >= 0; idx--) {
            s32 base_cmd = part_ids[idx] * 6;
            s16 scale_x = jfgGirlCtrlScaleToFixed15(part_scales[idx]);
            s16 scale_y = jfgGirlCtrlScaleToFixed15(part_scales[idx]);
            s16 scale_z = jfgGirlCtrlScaleToFixed15(part_scales[idx]);

            tilt_cursor[0] = (s16)((base_cmd + 0) | JFG_GIRL_CTRL_TILT_CMD_SCALE_BIT);
            tilt_cursor[1] = scale_x;
            tilt_cursor[2] = (s16)((base_cmd + 2) | JFG_GIRL_CTRL_TILT_CMD_SCALE_BIT);
            tilt_cursor[3] = scale_y;
            tilt_cursor[4] = (s16)((base_cmd + 4) | JFG_GIRL_CTRL_TILT_CMD_SCALE_BIT);
            tilt_cursor[5] = scale_z;
            tilt_cursor += 6;
        }
    }
    *tilt_cursor = JFG_GIRL_CTRL_TILT_CMD_END;
    tilt_cursor++;
    jfgGirlCtrlTiltCursorSet(tilt_cursor);

    if (ctrl->flags_576 != 0 ||
        (ctrl->squash_active_188 != 0U &&
         (ctrl->ground_bit_532 & ctrl->shape->ground_mask) != 0U &&
         (obj->vel.x < -JFG_GIRL_CTRL_WADE_VEL_EPS ||
          obj->vel.x > JFG_GIRL_CTRL_WADE_VEL_EPS ||
          obj->vel.z < -JFG_GIRL_CTRL_WADE_VEL_EPS ||
          obj->vel.z > JFG_GIRL_CTRL_WADE_VEL_EPS))) {
        const JfgGirlCtrlLevelSlice *level = jfgGirlCtrlGetLevel();
        const u32 *surface_flags = jfgGirlCtrlSurfaceFlagsTable();
        obj->runtime_flags |= (s32)surface_flags[level->surface_type];
        if (ctrl->water_snd_C8 == 0) {
            amSndPlay(JFG_GIRL_CTRL_SFX_WADE, &ctrl->water_snd_C8);
        }
    } else {
        obj->runtime_flags &= ~6;
        if (ctrl->water_snd_C8 != 0) {
            jfgGirlCtrlStopSnd(ctrl->water_snd_C8);
        }
    }

    anim_inst = obj->subobj_list[(s32)obj->subobj_idx];
    if (anim_inst != NULL && anim_inst->dirty != 0) {
        JfgGirlCtrlAnimDef *anim_def = anim_inst->def;
        s32 gun_ok = 0;
        f32 shadow_height = 0.0f;

        modGenAnimMatrices(jfgGirlCtrlAnimInstAsBytes(anim_inst), anim_def, obj_raw, ctrl->anim_blend_48, 0.0f);
        gun_ok = objMakeGunMtx(
            obj_raw,
            anim_inst,
            anim_def,
            (s32)char_state->current_weapon,
            ctrl->gun_mtx_78,
            &ctrl->barrel_pos.x,
            &ctrl->barrel_pos.y,
            &ctrl->barrel_pos.z
        );
        ctrl->flags_540 = (u8)((((u32)gun_ok << 2) & JFG_GIRL_CTRL_FLAG540_BARREL) |
                               (ctrl->flags_540 & (u8)~JFG_GIRL_CTRL_FLAG540_BARREL));
        lightObject(obj_raw, anim_inst, obj->light, anim_inst->light_tables[(s32)anim_inst->light_idx]);
        if (anim_def->tex_anim_count > 0U) {
            girlcontrol_step_1(anim_def, anim_inst, ctrl, anim_inst->dirty);
        }
        anim_inst->dirty = 0;
        shadow_height = (anim_inst->cam_target->ground_y + 4.0f) - obj->pos.y;
        if (shadow_height >= JFG_GIRL_CTRL_LIGHT_MAX_DIFF) {
            shadow_height = gMod015_girlcontrol_data_15;
        }
        obj->shadow->alpha = (s8)(s32)(shadow_height * 4.0f);
    }

    if (ctrl->move_state == JFG_GIRL_CTRL_STATE_SWIM) {
        girlcontrol_step_2(obj_raw, ctrl, frames);
    } else {
        const JfgGirlCtrlLevelSlice *level = jfgGirlCtrlGetLevel();
        if (level->flags_E0 != 0U && ctrl->breath_timer_12E != 0 && ctrl->char_slot == 0) {
            obj->runtime_flags |= 0x200;
        }
    }

    switch (controlThrowWeapon(controlUpdateWeapon(obj_raw, ctrl, dt))) {
    case 1:
        if (obj->cur_anim_id == JFG_GIRL_CTRL_ACT_THROW_A) {
            objAnimSetFrame(obj_raw, 0.0f);
        } else {
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_THROW_A, 0.0f);
        }
        ctrl->aim_lock_timer_577 = JFG_GIRL_CTRL_AIM_LOCK_TICKS;
        break;
    case 2:
        if (obj->cur_anim_id == JFG_GIRL_CTRL_ACT_THROW_B) {
            objAnimSetFrame(obj_raw, 0.0f);
        } else {
            girlcontrol_step_16(obj_raw, ctrl, JFG_GIRL_CTRL_ACT_THROW_B, 0.0f);
        }
        ctrl->aim_lock_timer_577 = JFG_GIRL_CTRL_AIM_LOCK_TICKS;
        break;
    default:
        break;
    }

    if (gMod015_girlcontrol_bss_5 != 0) {
        controlFireDummyShot(jfgGirlCtrlPtrToWord(obj), ctrl);
    }

    controlUpdateJetFlames(
        obj_raw,
        ctrl,
        JFG_GIRL_CTRL_FLAME_BURN_FLAGS,
        JFG_GIRL_CTRL_FLAME_IGN_FLAGS,
        frames
    );

    obj->ground_fx->shadow_active = 0;
    if (obj->ground_fx->ripple_flags != NULL) {
        *obj->ground_fx->ripple_flags &= (u8)~2U;
    }
    if (ctrl->in_water_02 == 1U && ctrl->water_depth_60 < JFG_GIRL_CTRL_SHADOW_DIST_MAX) {
        obj->ground_fx->shadow_y = ctrl->poly_height_5C;
        obj->ground_fx->shadow_active = 1;
        if (obj->ground_fx->ripple_flags != NULL &&
            ctrl->wade_disable_533 == 0U &&
            (ctrl->move_speed_04 < -JFG_GIRL_CTRL_WADE_VEL_EPS ||
             ctrl->move_speed_04 > JFG_GIRL_CTRL_WADE_VEL_EPS ||
             ctrl->strafe_speed < -JFG_GIRL_CTRL_WADE_VEL_EPS ||
             ctrl->strafe_speed > JFG_GIRL_CTRL_WADE_VEL_EPS)) {
            *obj->ground_fx->ripple_flags |= 2U;
        }
    }

    wakeUpdateRipple(obj_raw, frames);
    partUpdateTriggers(obj_raw, frames);
    obj->runtime_flags &= ~0x18;

    if (ctrl->jet_active_14A != 0) {
        if (ctrl->jet_snd_CC == 0) {
            amSndPlay(JFG_GIRL_CTRL_SFX_JET, &ctrl->jet_snd_CC);
        }
    } else if (ctrl->jet_snd_CC != 0) {
        jfgGirlCtrlStopSnd(ctrl->jet_snd_CC);
    }

    controlSetRumble((s32)ctrl->player_id, gMod015_girlcontrol_bss_1, gMod015_girlcontrol_bss_2);
    ctrl->rumble_accum_536 = 0;
}
