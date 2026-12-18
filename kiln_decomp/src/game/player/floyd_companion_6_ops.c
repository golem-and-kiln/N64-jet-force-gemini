/* Jet Force Gemini player update loop (controlPlayer): updates timers, portals, status effects, character dispatch, attachments, and hover damping. */

#include "game_api.h"
#include "subsystems/wave4a_player_b02.h"

void controlPlayer(OpaquePtr obj_raw, OpaquePtr delta_frames_raw) {
    JfgPlayerActorObj *obj = obj_raw;
    s32 delta_frames = jfgPlayerAsS32(delta_frames_raw);
    JfgPlayerSaveGame *game = mainGetGame();
    JfgPlayerCtrlState *control = obj->control;
    JfgPlayerSaveChar *char_state;
    s32 cam_idx;
    s32 max_cam_idx;

    if (control->player_id == 0) {
        if (game->timer_514 < JFG_PLAYER_SAVE_VALID_LIMIT) {
            game->timer_514 += (u32)delta_frames;
        }
        if (game->timer_518 < JFG_PLAYER_SAVE_VALID_LIMIT) {
            game->timer_518 += (u32)delta_frames;
        }
    }

    controlcam = jfgPlayerAddrFromPtr(camGetListPtr());
    cam_idx = (s32)control->player_id;
    max_cam_idx = (s32)mainGetNumberOfCameras() - 1;
    if (cam_idx < max_cam_idx) {
        max_cam_idx = cam_idx;
    }
    controlcam += (u32)(max_cam_idx * JFG_PLAYER_CAM_STRIDE);

    if (frontGetTargetControl((s32)control->player_id) != 0U) {
        controlModeKeys = jfgPlayerAddrFromPtr(&gEngineDataVar_116);
    } else {
        controlModeKeys = jfgPlayerAddrFromPtr(&gEngineDataVar_115);
    }

    control->flags_540 &= ~JFG_PLAYER_FLAG_CLEAR_BIT;
    control->prev_mode_03 = control->mode_02;

    if ((TrapDanglingJump(NULL, NULL, 0.0f) == 0) && (mathRnd(0, 0x3E8) >= 0x3DF)) {
        obj->hitbox->hp = (s16)(obj->hitbox->hp - JFG_PLAYER_RANDOM_DAMAGE);
    }

    if (control->portal_obj_F4 != NULL) {
        if (obj->hitbox->hp >= JFG_PLAYER_HP_ALIVE_MIN) {
            JfgPlayerPortalData *portal = control->portal_obj_F4->portal_data;
            u16 level_id = portal->level_lo;

            if (portal->level_hi != 0xFFU) {
                level_id |= (u16)((u16)portal->level_hi << 8);
            }

            if (portal->world_flag != -1) {
                JfgPlayerSaveChar *cur_char = &game->chars[game->current_char_idx & (u8)JFG_PLAYER_SLOT_MASK];
                u16 cur_world_bit = (u16)(1U << levelGetWorld((s32)(cur_char->level_packed_04 >> 5)));

                if ((cur_char->unlocked_worlds & (u16)(1U << portal->world_flag)) != 0U) {
                    cur_char->unlocked_worlds |= cur_world_bit;
                    mainChangeLevel(0, 0, 0, JFG_PLAYER_PORTAL_DEFAULT_WORLD, 1, 1);
                } else {
                    cur_char->unlocked_worlds |= cur_world_bit;
                    cur_char->unlocked_worlds |= (u16)(1U << portal->world_flag);
                    mainChangeLevel(
                        (s32)level_id,
                        (s32)mainGetNextCharacter(),
                        (s32)portal->entry_id,
                        (s32)frontGetMode(),
                        (s32)portal->param_1A,
                        1
                    );
                    if (portal->anim_group != -1) {
                        mainSetAnimGroup((s16)portal->anim_group);
                    }
                }
            } else {
                mainChangeLevel(
                    (s32)level_id,
                    (s32)mainGetNextCharacter(),
                    (s32)portal->entry_id,
                    (s32)frontGetMode(),
                    (s32)portal->param_1A,
                    1
                );
            }

            control->invuln_timer_5C8 = JFG_PLAYER_INVULN_PORTAL_FRAMES;
            if (portal->anim_group != -1) {
                mainSetAnimGroup((s16)portal->anim_group);
            }
            control->aim_state_196 = 0;
            objFreeObject(control->portal_obj_F4);
        }
        control->portal_obj_F4 = NULL;
    }

    if ((control->fade_block_1F9 != 0U) && (control->invuln_timer_5C8 < JFG_PLAYER_INVULN_MIN_FRAMES)) {
        control->invuln_timer_5C8 = JFG_PLAYER_INVULN_MIN_FRAMES;
    }

    if (control->state_1FC == -2) {
        control->state_1FC = -1;
        if ((runlinkIsModuleLoaded(0xB) != 0) && (TrapDanglingJump(NULL, NULL, 0.0f) != 0)) {
            /* TODO: overlay call passes (NULL, pos.x, pos.y, pos.z, &control->surface_state_200, &control->surface_val_204);
             * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
            control->water_timer_1FE = (s16)TrapDanglingJump(NULL, jfgPlayerF32AsHandle(obj->pos.x), obj->pos.y);
            control->state_1FC = 0;
        }
    }

    if (control->overlay_weapon_state_564 != NULL) {
        u32 mode_keys = *jfgPlayerKeysPtrFromAddr(controlModeKeys);

        if ((mode_keys & (u32)controlKeys) == 0U) {
            control->overlay_weapon_state_564->flags_622 |= JFG_PLAYER_OVERLAY_KEY_BIT;
        } else {
            control->overlay_weapon_state_564->flags_622 &= (u8)(~JFG_PLAYER_OVERLAY_KEY_BIT);
        }

        /* TODO: overlay call passes (state, turret_cam_pos.x, turret_cam_pos.y, turret_cam_pos.z, delta_frames);
         * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
        TrapDanglingJump(
            control->overlay_weapon_state_564,
            jfgPlayerF32AsHandle(control->turret_cam_pos.x),
            control->turret_cam_pos.y
        );
    }

    if (control->poison_ticks_56F > 0) {
        if ((control->invuln_timer_5C8 <= 0) && (control->char_slot != 1) && (control->char_slot != 5)) {
            s32 apply_ticks = control->poison_ticks_56F;
            s16 prev_hp = obj->hitbox->hp;

            if (delta_frames < apply_ticks) {
                apply_ticks = delta_frames;
            }
            obj->hitbox->hp = (s16)(prev_hp - (apply_ticks * JFG_PLAYER_POISON_DAMAGE_STEP));
            control->poison_ticks_56F = (s8)(control->poison_ticks_56F - apply_ticks);

            if ((multiPlayerGame != 0U) &&
                (obj->hitbox->hp < JFG_PLAYER_HP_ALIVE_MIN) &&
                (prev_hp >= JFG_PLAYER_HP_ALIVE_MIN)) {
                if (control->attacker_obj_570 != NULL) {
                    hitPlayerKilledPlayer(control->attacker_obj_570, obj);
                } else {
                    hitPlayerKilledPlayer(obj, obj);
                }
            }
        } else {
            control->poison_ticks_56F = 0;
        }
    }

    if (control->poison_ticks_56F <= 0) {
        control->attacker_obj_570 = NULL;
    }

    if (((multiPlayerGame != 0U) && (multiGameType == JFG_PLAYER_MULTI_GAME_RACE)) || (racingInGame != 0U)) {
        if (TrapDanglingJump(NULL, NULL, 0.0f) != 0) {
            controlDisableJoypad(1);
        }
    }

    if (control->aim_override_FC != 0) {
        u8 slot = (u8)control->char_slot;

        if (slot < 7U) {
            switch (slot) {
                case 0:
                case 4:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                case 1:
                case 5:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                case 2:
                case 6:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                default:
                    break;
            }
        }
    } else {
        u8 slot = (u8)control->char_slot;

        if (slot < 8U) {
            switch (slot) {
                case 0:
                case 4:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                case 1:
                case 5:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                case 2:
                case 6:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                case 3:
                case 7:
                    TrapDanglingJump(obj, jfgPlayerAsS32Handle(delta_frames), 0.0f);
                    break;
                default:
                    break;
            }
        }
    }

    if (control->held_obj_5CC != NULL) {
        JfgPlayerActorObj *held_obj = control->held_obj_5CC;

        controlGetGunBarrelPos(obj, control, &held_obj->pos.x, &held_obj->pos.y, &held_obj->pos.z);
        held_obj->block_id = obj->block_id;
    }

    if (control->damp_vel_149 != 0) {
        f32 damp = Powerf(gEngineDataVar_739, delta_frames);

        control->vel_x_6C *= damp;
        control->vel_z_70 *= damp;
    }

    if (control->overlay_weapon_state_564 != NULL) {
        TrapDanglingJump(control->overlay_weapon_state_564, NULL, 0.0f);
        TrapDanglingJump(control->overlay_weapon_state_564, NULL, 0.0f);
    }

    if (control->event_cooldown_10E != 0) {
        control->event_cooldown_10E = (s16)(control->event_cooldown_10E - delta_frames);
        if (control->event_cooldown_10E < 0) {
            control->event_cooldown_10E = 0;
        }
    } else {
        squadsAddInterestingEvent(
            jfgPlayerObjToHandle(obj),
            (s16)obj->pos.x,
            (s16)obj->pos.y,
            (s16)obj->pos.z,
            4U,
            1U,
            0U
        );
    }

    if (control->cam_blend_cur_4C != control->cam_blend_target_48) {
        level_helper_21(control, (f32)delta_frames);
    }

    if (control->invuln_timer_5C8 != 0) {
        JfgPlayerHitbox *hitbox = obj->hitbox;
        JfgPlayerHitPart *part = hitbox->parts;

        if ((part->flags & JFG_PLAYER_HIT_PART_IMMUNE) == 0U) {
            s16 count = hitbox->part_count;

            do {
                part->flags |= JFG_PLAYER_HIT_PART_IMMUNE;
                part++;
                count--;
            } while (count > 0);
        }

        control->invuln_timer_5C8 = (s16)(control->invuln_timer_5C8 - delta_frames);
        if (control->invuln_timer_5C8 <= 0) {
            s16 count = hitbox->part_count;

            control->invuln_timer_5C8 = 0;
            do {
                part->flags &= ~JFG_PLAYER_HIT_PART_IMMUNE;
                part++;
                count--;
            } while (count > 0);
        }
    }

    camSetNo((s32)control->player_id);
    player_helper_27(obj, control, (f32)delta_frames);
    controlDisableJoypad(0);

    char_state = mainGetGameCharacter((s32)control->player_id, (s32)(control->char_slot & JFG_PLAYER_SLOT_MASK));

    if (control->head_rot_586 < 0) {
        control->head_rot_586 = (s16)(control->head_rot_586 + (delta_frames * 8));
    }
    if (control->head_rot_586 > 0) {
        control->head_rot_586 = (s16)(control->head_rot_586 - (delta_frames * 8));
    }
    if (control->head_rot_588 < 0) {
        control->head_rot_588 = (s16)(control->head_rot_588 + (delta_frames * 4));
    }
    if (control->head_rot_588 > 0) {
        control->head_rot_588 = (s16)(control->head_rot_588 - (delta_frames * 4));
    }
    if (control->head_rot_58A < 0) {
        control->head_rot_58A = (s16)(control->head_rot_58A + (delta_frames * 2));
    }
    if (control->head_rot_58A > 0) {
        control->head_rot_58A = (s16)(control->head_rot_58A - (delta_frames * 2));
    }

    if ((gOsCicId != JFG_PLAYER_CIC_VALID) && (mathRnd(0, 0x2710) >= 0x270C)) {
        char_state->weapon_ammo[char_state->current_weapon] = 0U;
    }

    char_state->head_rot_x = control->head_rot_586;
    char_state->head_rot_y = control->head_rot_588;
    char_state->head_rot_z = control->head_rot_58A;
    char_state->health = obj->hitbox->hp;

    if ((control->jetpack_obj_550 != NULL) && (control->sidekick_mode_10D == 0U)) {
        f32 jetpack_power;

        if (((control->flags_540 & JFG_PLAYER_FLAG_JETPACK_ON) != 0U) &&
            (char_state->current_weapon == JFG_PLAYER_WEAPON_JETPACK)) {
            jetpack_power = (f32)control->charge_53E /
                (f32)((u32)char_state->weapon_flags[JFG_PLAYER_WEAPON_JETPACK] << 5);
        } else {
            jetpack_power = 0.0f;
            if (control->jetpack_snd_F0 != 0) {
                amSndStopXYZ(control->jetpack_snd_F0);
            }
        }

        TrapDanglingJump(control->jetpack_obj_550, jfgPlayerF32AsHandle(jetpack_power), 0.0f);
        TrapDanglingJump(control->jetpack_obj_550, jfgPlayerAsS32Handle(delta_frames), 0.0f);

        if (control->jetpack_fx_554 != NULL) {
            control->jetpack_fx_554->pos = control->turret_cam_pos;
            control->jetpack_fx_554->alpha_3B = (s8)(s32)(64.0f * jetpack_power);
        }
    }

    if (control->light_558 != NULL) {
        if ((control->flags_540 & JFG_PLAYER_FLAG_LIGHT_ON) != 0U) {
            control->light_558->pos = control->turret_cam_pos;
            changeLightIntensity(control->light_558, 0xFF);
            turnLightOn(control->light_558);
        } else {
            changeLightIntensity(control->light_558, 0);
            turnLightOff(control->light_558);
        }
    }

    if (control->shadow_obj_55C != NULL) {
        control->shadow_obj_55C->pos = obj->pos;
        control->shadow_obj_55C->block_id = obj->block_id;
    }

    if (control->companion_obj_560 != NULL) {
        control->companion_obj_560->pos = control->turret_cam_pos;
        control->companion_obj_560->rot_x = control->aim_yaw_1CA;
        control->companion_obj_560->rot_y = control->aim_pitch_1CC;
        control->companion_obj_560->block_id = obj->block_id;
    }

    if ((obj->gun_link != NULL) && (obj->gun_link->gun_obj != NULL)) {
        JfgPlayerGunObj *gun_obj = obj->gun_link->gun_obj;
        u8 gun_slot = char_state->current_weapon;

        if ((gun_slot >= JFG_PLAYER_GUN_PART_COUNT_MAX) ||
            (((control->fade_block_1FA != 0U) || (control->weapon_mode_568 == JFG_PLAYER_MODE_AIM_ALT)) &&
             (control->char_slot != 2) && (control->char_slot != 6))) {
            gun_slot = JFG_PLAYER_GUN_PART_FALLBACK;
        }

        if ((s32)gun_slot < (s32)gun_obj->type_info->part_count) {
            JfgPlayerGunPartAnim *part_anim = gun_obj->part_anims[gun_slot];

            if (part_anim != NULL) {
                part_anim->anim_step = (s8)delta_frames;
            }
            gun_obj->pos = control->turret_cam_pos;
            gun_obj->rot_x = control->aim_yaw_1CA;
            gun_obj->rot_z = 0;
            gun_obj->rot_y = control->aim_pitch_1CC;
        }
    }

    if ((control->char_slot == JFG_PLAYER_MODE_HOVER_A) || (control->char_slot == JFG_PLAYER_MODE_HOVER_B)) {
        f32 hover_damp = Powerf(gEngineDataVar_740, delta_frames);

        control->hover_vel_x_354 *= hover_damp;
        if ((gEngineDataVar_741 < control->hover_vel_x_354) && (control->hover_vel_x_354 < gEngineDataVar_742)) {
            control->hover_vel_x_354 = 0.0f;
        }
        control->hover_vel_z_35C *= hover_damp;
        if ((gEngineDataVar_741 < control->hover_vel_z_35C) && (control->hover_vel_z_35C < gEngineDataVar_743)) {
            control->hover_vel_z_35C = 0.0f;
        }
    } else {
        control->hover_vel_x_354 = 0.0f;
        control->hover_vel_z_35C = 0.0f;
    }

    control->rumble_strength = 0;
    control->hover_vel_y_358 = 0.0f;
}
