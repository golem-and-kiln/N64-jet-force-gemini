/* Per-frame weapon state machine, charge/burst firing, ammo fallback, and sound updates. */

#include "game_api.h"
#include "subsystems/wave4a_player_b03.h"

static void controlApplyChargeRecoil(
    JfgB03PlayerControl *control,
    const JfgB03WeaponShotDef *weapon_def,
    s32 scale_with_charge
) {
    if (control->recoil_timer_1f6 == 0) {
        u8 base_recoil = weapon_def->recoil_02;

        control->recoil_timer_1f6 = 7;
        if (scale_with_charge != 0) {
            control->recoil_amount_1f7 = (u8)((s32)base_recoil +
                                              (((s32)base_recoil * (s32)control->charge_53e) >> 9));
        } else {
            control->recoil_amount_1f7 = base_recoil;
        }
    }
}

static void controlAutoSelectAmmoWeapon(
    JfgB03PlayerControl *control,
    JfgB03CharWeaponState *char_state
) {
    const s16 *fallback_table = jfgB03GetWeaponFallbackTable();
    s16 candidate = fallback_table[char_state->current_weapon];
    s32 found = 0;

    controlClearAimlocks(control);

    while (found == 0) {
        if (candidate == -1) {
            found = 1;
        } else if (((char_state->weapon_mask & (u16)(1U << ((u32)candidate & 31U))) != 0U) &&
                   (char_state->weapon_ammo[candidate] != 0U)) {
            found = 1;
        } else {
            candidate = fallback_table[candidate];
        }
    }

    if (candidate != -1) {
        u8 spin_dir = (u8)((level_helper_22(char_state, (s32)candidate) << 4) & JFG_B03_FLAG540_SPIN_MASK);

        control->flags_540 = (u8)((control->flags_540 & (u8)~JFG_B03_FLAG540_SPIN_MASK) | spin_dir);
        control->flags_543 |= JFG_B03_FLAG543_LOCKED_FIRE;
        control->selected_weapon_585 = (s8)candidate;
        char_state->current_weapon = (u8)candidate;
    }
}

s32 controlUpdateWeapon(OpaquePtr player_obj_raw, OpaquePtr control_raw, f32 dt_f32) {
    JfgB03ActorObj *player_obj = player_obj_raw;
    JfgB03PlayerControl *control = control_raw;
    s32 dt_frames = (s32)dt_f32;
    s32 release_fire = 0;
    s32 result_weapon = -1;
    s32 can_fire = jfgB03CheckCanFire(player_obj_raw, control);
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    JfgB03CharWeaponState *char_state = char_raw;
    s32 has_ammo = jfgB03ControlHasAmmo(control, char_state);
    u8 init_weapon = char_state->current_weapon;
    s32 max_charge = controlGetMaxCharge(char_state, init_weapon);
    JfgB03CompanionState *companion_state = NULL;
    const JfgB03WeaponLightColor *light_colors = jfgB03GetWeaponLightColors();
    const JfgB03WeaponShotDef *weapon_table = jfgB03GetWeaponTable();
    const u32 *mode_keys = jfgB03GetControlModeKeys();
    const u16 *checksum_words = jfgB03GetArithmeticSumsU16();
    u32 fire_key_mask;
    s32 muzzle_off = 0;
    u8 cur_weapon;

    if (control->light_558 != NULL) {
        changeLightColour(
            control->light_558,
            (s8)light_colors[init_weapon].r,
            (s8)light_colors[init_weapon].g,
            (s8)light_colors[init_weapon].b
        );
    }

    cur_weapon = char_state->current_weapon;
    if ((cur_weapon != (u8)JFG_B03_WEAPON_MACHINE_GUN) &&
        (cur_weapon != (u8)JFG_B03_WEAPON_COMPANION)) {
        control->flags_540 &= (u8)~JFG_B03_FLAG540_MUZZLE;
    }

    if (control->companion_obj != NULL) {
        companion_state = control->companion_obj->state_ptr;
    }

    if ((u32)dt_frames < (u32)control->fire_heat_542) {
        control->fire_heat_542 = (u8)((u32)control->fire_heat_542 - (u32)dt_frames);
    } else {
        control->fire_heat_542 = 0U;
    }

    if (control->weapon_obj != NULL) {
        JfgB03ActorObj *orig_weapon_obj = control->weapon_obj;
        JfgB03ActorObj *cur_weapon_obj = orig_weapon_obj;

        if ((control->weapon_mode_568 & JFG_B03_MODE_CLEAR_WEAPON_MASK) == JFG_B03_MODE_CLEAR_WEAPON_VAL) {
            control->weapon_obj = NULL;
            cur_weapon_obj = NULL;
        } else if (char_state->current_weapon == (u8)JFG_B03_WEAPON_MINE_12) {
            fire_key_mask = mode_keys[0];
            if ((fire_key_mask & (u32)controlDkeys) == 0U) {
                controlKeys &= (s32)~fire_key_mask;
                controlDkeys &= (s32)~mode_keys[0];
                cur_weapon_obj = control->weapon_obj;
            } else {
                control->weapon_obj = NULL;
                cur_weapon_obj = NULL;
            }
        }

        if (cur_weapon_obj == NULL) {
            JfgB03TargetSubState *weapon_obj_state = orig_weapon_obj->state_ptr;

            weapon_obj_state->active_flag_9c = 0;
            control->weapon_fire_delay = 0x3C;
            return -1;
        }
    }

    if (((mode_keys[0] & (u32)controlDkeys) != 0U) && (has_ammo == 0)) {
        controlAutoSelectAmmoWeapon(control, char_state);
    }

    if (checksum_words[6] != JFG_B03_CHECKSUM_MAGIC) {
        control->flags_543 |= JFG_B03_FLAG543_LOCKED_FIRE;
    }

    if ((control->flags_543 >> 7) != 0U) {
        fire_key_mask = mode_keys[0];
        if ((fire_key_mask & (u32)controlKeys) != 0U) {
            controlKeys &= (s32)~fire_key_mask;
            controlDkeys &= (s32)~mode_keys[0];
        } else {
            control->flags_543 &= (u8)~JFG_B03_FLAG543_LOCKED_FIRE;
        }
    }

    if (has_ammo == 0) {
        fire_key_mask = mode_keys[0];
        controlKeys &= (s32)~fire_key_mask;
        controlDkeys &= (s32)~mode_keys[0];
    }

    if ((control->weapon_mode_568 != JFG_B03_MODE_STOP_HOLD) &&
        (control->alive_flag_02 != 0U) &&
        (controlThrowWeapon((s32)char_state->current_weapon) == 0)) {
        Vec3f barrel_pos;

        controlGetGunBarrelPos(player_obj_raw, control_raw, &barrel_pos.x, &barrel_pos.y, &barrel_pos.z);
        if (barrel_pos.y <= control->water_level_5c) {
            s32 prev_dkeys;

            if (char_state->current_weapon == (u8)JFG_B03_WEAPON_GRENADE) {
                control->charge_53e = 0;
                control->flags_540 &= (u8)~(JFG_B03_FLAG540_CHARGING | JFG_B03_FLAG540_RAPID);
                muzzle_off = 1;
            }

            fire_key_mask = mode_keys[0];
            prev_dkeys = controlDkeys;
            if (((fire_key_mask & (u32)prev_dkeys) != 0U) && (control->sound_handle_c0 == 0)) {
                amSndPlay(JFG_B03_SND_WATER_BLOCK_ID, &control->sound_handle_c0);
                control->sound_id_53a = (u16)JFG_B03_SND_WATER_BLOCK_ID;
                fire_key_mask = mode_keys[0];
            }
            controlKeys &= (s32)~fire_key_mask;
            controlDkeys = (s32)((u32)prev_dkeys & ~mode_keys[0]);
        }
    }

    if ((control->flags_540 & JFG_B03_FLAG540_CHARGING) != 0U) {
        if (control->burst_delay_53d != 0) {
            control->burst_delay_53d = (s8)(control->burst_delay_53d - dt_frames);
            if (control->burst_delay_53d <= 0) {
                control->burst_delay_53d = 0;
                release_fire = 1;
            }
        } else if ((can_fire == 0) || ((mode_keys[0] & (u32)controlKeys) != 0U)) {
            muzzle_off = 1;
            if (control->aim_timer_1f4 == 0) {
                control->aim_timer_1f4 = 0x0F;
            }
            control->charge_53e = (s16)(control->charge_53e + dt_frames);
            if (char_state->current_weapon == (u8)JFG_B03_WEAPON_GRENADE) {
                control->charge_53e = (s16)(control->charge_53e + dt_frames);
            }
            if (max_charge < (s32)control->charge_53e) {
                control->charge_53e = (s16)max_charge;
            }
        } else if (char_state->current_weapon == (u8)JFG_B03_WEAPON_REMOTE_11) {
            if ((control->weapon_mode_568 & (u8)~JFG_B03_MODE_CHARGING_MASK) != JFG_B03_MODE_CLEAR_WEAPON_VAL) {
                result_weapon = (s32)JFG_B03_WEAPON_REMOTE_11;
                control->burst_delay_53d = 0x1A;
            } else {
                control->burst_delay_53d = 0;
                control->flags_540 &= (u8)~JFG_B03_FLAG540_CHARGING;
            }
        } else {
            release_fire = 1;
        }

        if (release_fire != 0) {
            control->flags_540 &= (u8)~JFG_B03_FLAG540_CHARGING;
            control->burst_delay_53d = 0;
            control->weapon_fire_delay = 0;
            controlApplyChargeRecoil(control, &weapon_table[init_weapon], 1);
            if (char_state->current_weapon == (u8)JFG_B03_WEAPON_GRENADE) {
                result_weapon = (s32)JFG_B03_WEAPON_GRENADE;
            }
            muzzle_off = jfgB03FireWeaponShot(player_obj_raw, control, &weapon_table[init_weapon], dt_f32);
            control->charge_53e = 0x20;
        }
    } else if (can_fire == 0) {
        muzzle_off = 1;
    } else {
        if (control->weapon_fire_delay != 0) {
            control->weapon_fire_delay = (s8)(control->weapon_fire_delay - dt_frames);
            if (control->weapon_fire_delay < 0) {
                control->weapon_fire_delay = 0;
            }
        }

        if (control->burst_delay_53d != 0) {
            control->burst_delay_53d = (s8)(control->burst_delay_53d - dt_frames);
            if (control->burst_delay_53d <= 0) {
                muzzle_off = jfgB03FireWeaponShot(player_obj_raw, control, &weapon_table[init_weapon], dt_f32);
                control->burst_delay_53d = 0;
            }
        } else if ((mode_keys[0] & (u32)controlKeys) != 0U) {
            const JfgB03WeaponShotDef *weapon_def = &weapon_table[init_weapon];

            if (char_state->current_weapon == (u8)JFG_B03_WEAPON_PISTOL) {
                if ((control->fire_heat_542 < 0xD3U) && (control->weapon_fire_delay == 0)) {
                    s8 min_delay = (s8)(control->aim_timer_1f8 * dt_frames);

                    control->fire_heat_542 = (u8)(control->fire_heat_542 + 0x2AU);
                    control->flags_540 &= (u8)~(JFG_B03_FLAG540_CHARGING | JFG_B03_FLAG540_RAPID);
                    control->burst_delay_53d = weapon_def->burst_delay;
                    muzzle_off = 0;
                    if (control->burst_delay_53d < min_delay) {
                        control->burst_delay_53d = min_delay;
                    }
                    controlApplyChargeRecoil(control, weapon_def, 0);
                    result_weapon = (s32)JFG_B03_WEAPON_PISTOL;
                    if (control->burst_delay_53d == 0) {
                        muzzle_off = jfgB03FireWeaponShot(player_obj_raw, control, weapon_def, dt_f32);
                    }
                }
            } else if (weapon_def->burst_delay == -1) {
                control->flags_540 = (u8)((control->flags_540 | JFG_B03_FLAG540_CHARGING) &
                                          (u8)~JFG_B03_FLAG540_RAPID);
                muzzle_off = 1;
                if ((char_state->current_weapon == (u8)JFG_B03_WEAPON_GRENADE) &&
                    ((mode_keys[0] & (u32)controlDkeys) != 0U)) {
                    if (control->sound_handle_f0 != 0) {
                        amSndStopXYZ(control->sound_handle_f0);
                    }
                    jfgB03SndPlayXYZPos((u16)JFG_B03_SND_CHARGE_START_ID, player_obj->pos, 4U, &control->sound_handle_f0);
                    muzzle_off = 1;
                }
            } else if (control->weapon_fire_delay == 0) {
                s8 min_delay;

                muzzle_off = 0;
                control->flags_540 &= (u8)~JFG_B03_FLAG540_CHARGING;
                if ((control->flags_540 & JFG_B03_FLAG540_RAPID) == 0U) {
                    if (weapon_def->burst_delay == -2) {
                        control->flags_540 |= JFG_B03_FLAG540_RAPID;
                        control->burst_delay_53d = 0;
                    } else {
                        control->flags_540 &= (u8)~JFG_B03_FLAG540_RAPID;
                        control->burst_delay_53d = weapon_def->burst_delay;
                    }
                }

                if ((control->flags_540 & JFG_B03_FLAG540_RAPID) != 0U) {
                    control->charge_53e = (s16)(control->charge_53e - dt_frames);
                    if (control->charge_53e <= 0) {
                        control->charge_53e = 0;
                        muzzle_off = 1;
                    }
                }

                min_delay = (s8)(control->aim_timer_1f8 * dt_frames);
                if (control->burst_delay_53d < min_delay) {
                    control->burst_delay_53d = min_delay;
                }
                controlApplyChargeRecoil(control, weapon_def, 0);

                result_weapon = (s32)char_state->current_weapon;
                if (result_weapon == (s32)JFG_B03_WEAPON_SHURIKEN) {
                    if ((control->char_slot != 2) && (control->char_slot != 6)) {
                        JfgB03ActorObj *held = control->held_obj_5cc;

                        if (held == NULL) {
                            control->burst_delay_53d = 0;
                            result_weapon = -1;
                        } else if (held->obj_type == JFG_B03_OBJ_TYPE_HELD_SPECIAL) {
                            JfgB03TargetSubState *held_state = held->state_ptr;

                            if (held_state->timer_1e < 0x3C) {
                                held_state->timer_1e = 0x3C;
                            }
                        }
                    }
                }

                if ((control->burst_delay_53d == 0) && (muzzle_off == 0)) {
                    muzzle_off = jfgB03FireWeaponShot(player_obj_raw, control, weapon_def, dt_f32);
                }
            }

            if ((char_state->current_weapon == (u8)JFG_B03_WEAPON_MACHINE_GUN) &&
                (control->burst_delay_53d == 0)) {
                control->flags_540 ^= JFG_B03_FLAG540_MUZZLE;
            }
        } else {
            control->burst_delay_53d = 0;
            control->flags_540 &= (u8)~(JFG_B03_FLAG540_RAPID | JFG_B03_FLAG540_MUZZLE);
            muzzle_off = 1;

            switch (char_state->current_weapon) {
            case JFG_B03_WEAPON_HOMING:
            case JFG_B03_WEAPON_TRI_ROCKET:
            case JFG_B03_WEAPON_SNIPER:
                break;
            default:
                control->weapon_fire_delay = 0;
                break;
            }

            if (weapon_table[init_weapon].burst_delay == -2) {
                control->charge_53e = (s16)(control->charge_53e + dt_frames);
                if (max_charge < (s32)control->charge_53e) {
                    control->charge_53e = (s16)max_charge;
                }
            } else {
                control->charge_53e = 0x20;
            }
        }
    }

    if (muzzle_off != 0) {
        switch (char_state->current_weapon) {
        case JFG_B03_WEAPON_MACHINE_GUN:
            if (control->sound_id_53a == JFG_B03_SND_MG_WINDUP_ID) {
                if (control->sound_handle_c0 != 0) {
                    jfgB03StopSound(control->sound_handle_c0);
                }
                amSndPlay(JFG_B03_SND_MG_STOP_ID, &control->sound_handle_c0);
                control->sound_id_53a = (u16)JFG_B03_SND_MG_STOP_ID;
                if (control->mg_tail_sound_handle_5d4 != 0) {
                    jfgB03StopSound(control->mg_tail_sound_handle_5d4);
                }
                amSndPlay(JFG_B03_SND_MG_TAIL_ID, &control->mg_tail_sound_handle_5d4);
            }
            break;

        case JFG_B03_WEAPON_FLAMETHROWER:
            if ((control->sound_handle_c0 != 0) &&
                (control->sound_id_53a == JFG_B03_SND_FLAME_STOP_ID)) {
                jfgB03StopSound(control->sound_handle_c0);
                control->sound_id_53a = 0U;
            }
            break;

        case JFG_B03_WEAPON_COMPANION:
            if (companion_state != NULL) {
                companion_state->active_flag = 0;
                if ((control->sound_handle_c0 != 0) &&
                    (control->sound_id_53a == JFG_B03_SND_COMPANION_STOP_ID)) {
                    control->sound_id_53a = 0U;
                }
            }
            break;

        default:
            break;
        }

        control->flags_540 &= (u8)~JFG_B03_FLAG540_MUZZLE;
    }

    if (companion_state != NULL) {
        if (char_state->current_weapon != (u8)JFG_B03_WEAPON_COMPANION) {
            companion_state->active_flag = 0;
        } else if (gEngineDataVar_753 < companion_state->charge_metric_a58) {
            control->flags_540 |= JFG_B03_FLAG540_MUZZLE;
        }
    }

    return result_weapon;
}
