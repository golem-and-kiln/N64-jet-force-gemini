/* Weapon selection, dummy firing, player cleanup, and auto-aim target acquisition. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b03.h"

static void controlFinishWeaponSwitch(
    s32 player_obj_raw,
    JfgB03PlayerControl *control,
    u8 prev_weapon
) {
    if ((prev_weapon == (u8)JFG_B03_WEAPON_MACHINE_GUN) && (control->sound_handle_c0 != 0)) {
        jfgB03StopSound(control->sound_handle_c0);
        control->sound_id_53a = 0U;
    }
    control->flags_540 &= (u8)~JFG_B03_FLAG540_RAPID;
    control->flags_543 &= (u8)~JFG_B03_FLAG543_LOCKED_FIRE;
    controlEmptyPlayersHand(jfgB03S32ToOpaque(player_obj_raw));
    controlClearAimlocks(control);
}

static void controlSelectTargetAimPart(
    JfgB03PlayerControl *control,
    const JfgB03TargetHitbox *hitbox,
    const Vec3f *barrel_pos
) {
    s32 part_count = (s32)hitbox->part_count;
    const JfgB03TargetPart *parts;
    s32 total_weight = 0;
    s32 part_idx = 0;
    s32 i;
    f32 dx;
    f32 dy;
    f32 dz;

    if (part_count == 0) {
        control->aim_pitch_1cc = control->target_pitch_1c8;
        control->aim_yaw_1ca = control->target_yaw_1c6;
        return;
    }

    parts = hitbox->parts;
    for (i = 0; i < part_count; i++) {
        if ((parts[i].flags & JFG_B03_PART_FLAG_DISABLED) == 0) {
            total_weight += (s32)parts[i].weight;
        }
    }

    if (total_weight >= 2) {
        total_weight = mathRnd(1, total_weight);
    }

    if ((total_weight > 0) && (part_count > 0)) {
        do {
            if ((parts[part_idx].flags & JFG_B03_PART_FLAG_DISABLED) == 0) {
                total_weight -= (s32)parts[part_idx].weight;
            }
            part_idx++;
        } while ((total_weight > 0) && (part_idx < part_count));
    }

    if (part_idx != 0) {
        part_idx--;
    }

    dx = barrel_pos->x - parts[part_idx].pos.x;
    dz = barrel_pos->z - parts[part_idx].pos.z;
    dy = parts[part_idx].pos.y - barrel_pos->y;
    control->aim_pitch_1cc = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));
    control->aim_yaw_1ca = (s16)Arctanf(dx, dz);
}

void controlSelectNextWeapon(s32 player_obj_raw, OpaquePtr control_raw) {
    JfgB03PlayerControl *control = control_raw;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    JfgB03CharWeaponState *char_state = char_raw;
    u8 cur_weapon = char_state->current_weapon;
    u16 weapon_mask = char_state->weapon_mask;
    u16 bit_mask = (u16)(1U << cur_weapon);
    u8 next_weapon = cur_weapon;

    do {
        if (next_weapon == (u8)(JFG_B03_NUM_WEAPONS - 1)) {
            next_weapon = 0U;
            bit_mask = 1U;
        } else {
            next_weapon++;
            bit_mask = (u16)(bit_mask << 1);
        }
    } while ((weapon_mask & bit_mask) == 0U);

    if (next_weapon != cur_weapon) {
        control->flags_540 |= JFG_B03_FLAG540_SPIN_NEXT;
        controlFinishWeaponSwitch(player_obj_raw, control, cur_weapon);
        char_state->current_weapon = next_weapon;
    }
}

s32 controlSelectWeapon(s32 player_obj_raw, OpaquePtr control_raw, s32 weapon_id) {
    JfgB03PlayerControl *control = control_raw;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    JfgB03CharWeaponState *char_state = char_raw;
    u8 cur_weapon = char_state->current_weapon;

    if ((weapon_id != (s32)cur_weapon) &&
        ((char_state->weapon_mask & (u16)(1U << ((u32)weapon_id & 31U))) != 0U)) {
        u8 spin_dir = (u8)((level_helper_22(char_state, weapon_id) << 4) & JFG_B03_FLAG540_SPIN_MASK);

        control->flags_540 = (u8)((control->flags_540 & (u8)~JFG_B03_FLAG540_SPIN_MASK) | spin_dir);
        controlFinishWeaponSwitch(player_obj_raw, control, cur_weapon);
        char_state->current_weapon = (u8)weapon_id;
        return 1;
    }
    return 0;
}

void controlSelectPreviousWeapon(s32 player_obj_raw, OpaquePtr control_raw) {
    JfgB03PlayerControl *control = control_raw;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    JfgB03CharWeaponState *char_state = char_raw;
    u8 cur_weapon = char_state->current_weapon;
    u16 weapon_mask = char_state->weapon_mask;
    u16 bit_mask = (u16)(1U << cur_weapon);
    u8 prev_weapon = cur_weapon;

    do {
        if (prev_weapon == 0U) {
            prev_weapon = (u8)(JFG_B03_NUM_WEAPONS - 1);
            bit_mask = 0x8000U;
        } else {
            prev_weapon--;
            bit_mask = (u16)(bit_mask >> 1);
        }
    } while ((weapon_mask & bit_mask) == 0U);

    if (prev_weapon != cur_weapon) {
        control->flags_540 |= JFG_B03_FLAG540_SPIN_PREV;
        controlFinishWeaponSwitch(player_obj_raw, control, cur_weapon);
        char_state->current_weapon = prev_weapon;
    }
}

void controlFireDummyShot(s32 unused_arg, OpaquePtr control_raw) {
    JfgB03PlayerControl *control = control_raw;

    (void)unused_arg;
    if (control->light_558 != NULL) {
        const JfgB03WeaponLightColor *light_colors = jfgB03GetWeaponLightColors();

        changeLightColour(
            control->light_558,
            (s8)light_colors[0].r,
            (s8)light_colors[0].g,
            (s8)light_colors[0].b
        );
    }

    if (control->sound_handle_c0 != 0) {
        jfgB03StopSound(control->sound_handle_c0);
    }

    amSndPlay(JFG_B03_SND_DUMMY_SHOT, &control->sound_handle_c0);
    control->sound_id_53a = (u16)JFG_B03_SND_DUMMY_SHOT;
    control->flags_540 |= JFG_B03_FLAG540_MUZZLE;
}

void controlFreePlayersStuff(void) {
    s32 player_count = 0;
    JfgB03ActorObj **player_list = jfgB03GetPlayerList(&player_count);
    s32 i;

    for (i = 0; i < player_count; i++) {
        JfgB03ActorObj *player_obj = player_list[i];
        JfgB03PlayerControl *control = player_obj->state_ptr;

        if (control->overlay_weapon_state_564 != NULL) {
            jfgB03MmFree(control->overlay_weapon_state_564);
        }
    }
}

void controlUpdatePlayerAim(
    OpaquePtr player_obj_raw,
    OpaquePtr control_raw,
    f32 max_range,
    f32 cone_yaw,
    f32 cone_pitch,
    f32 lock_yaw,
    f32 lock_pitch
) {
    JfgB03ActorObj *player_obj = player_obj_raw;
    JfgB03PlayerControl *control = control_raw;
    OpaquePtr char_raw = mainGetGameCharacter((s32)control->player_id, (s32)control->char_slot);
    JfgB03CharWeaponState *char_state = char_raw;
    Vec3f barrel_pos;
    f32 max_range_sq;
    s32 has_upgrade = 0;
    u8 flash_after_decay;
    JfgB03ActorObj *prev_target;
    f32 prev_score = 0.0f;
    s16 base_cone_yaw;
    s16 base_cone_pitch;
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list;
    JfgB03ActorObj *best_cand = NULL;
    f32 best_cand_score = JFG_B03_AIM_INIT_SCORE;
    s16 best_cand_yaw = player_obj->rot_x;
    s16 best_cand_pitch = player_obj->rot_z;
    s32 idx;

    if (control->aim_timer_1f4 != 0) {
        control->aim_timer_1f8--;
        control->aim_timer_1f4--;
        if (control->aim_timer_1f8 < 0) {
            control->aim_timer_1f8 = 0;
        }
    } else if ((control->char_slot & 3) != 2) {
        control->aim_timer_1f8 = 4;
    }

    if ((control->aim_flash_541 & JFG_B03_FLASH_NIBBLE_MASK) != 0U) {
        u8 next_flash = (u8)((control->aim_flash_541 - 1U) & JFG_B03_FLASH_NIBBLE_MASK);

        control->aim_flash_541 = (u8)((control->aim_flash_541 & (u8)~JFG_B03_FLASH_NIBBLE_MASK) | next_flash);
    }
    flash_after_decay = (u8)(control->aim_flash_541 & JFG_B03_FLASH_NIBBLE_MASK);

    controlGetGunBarrelPos(player_obj_raw, control_raw, &barrel_pos.x, &barrel_pos.y, &barrel_pos.z);

    max_range_sq = max_range * max_range;
    if ((char_state->current_weapon == (u8)JFG_B03_WEAPON_PISTOL) &&
        (jfgB03PlayerHasItem((s32)control->player_id, (s32)control->char_slot, JFG_B03_UPGRADE_ITEM_ID) != 0)) {
        has_upgrade = 1;
    }

    prev_target = control->aim_target;
    if (prev_target != NULL) {
        JfgB03TargetHitbox *prev_hitbox = prev_target->hitbox;
        s16 prev_obj_type = prev_target->obj_type;
        s16 prev_yaw_limit = (s16)(s32)(lock_yaw * gEngineDataVar_755);
        s16 prev_pitch_limit = (s16)(s32)(lock_pitch * gEngineDataVar_755);
        JfgB03TargetSubState *prev_sub_state = prev_target->state_ptr;

        control->aim_target = NULL;
        if ((prev_obj_type == JFG_B03_OBJ_TYPE_PLAYER_TARGET) && (has_upgrade != 0)) {
            prev_yaw_limit = JFG_B03_AIM_9B_PREV_YAW;
            prev_pitch_limit = JFG_B03_AIM_9B_PREV_PITCH;
        }

        if ((prev_hitbox->hp > 0) &&
            ((prev_obj_type != JFG_B03_OBJ_TYPE_ALT_TARGET) ||
             (prev_sub_state->sub_type_1a != JFG_B03_ALT_SUBTYPE_EXCLUDED))) {
            f32 dx = barrel_pos.x - prev_hitbox->center.x;
            f32 dz = barrel_pos.z - prev_hitbox->center.z;
            f32 dist_sq = (dx * dx) + (dz * dz);

            if (dist_sq < gEngineDataVar_756) {
                control->aim_flash_541 = (u8)((control->aim_flash_541 & (u8)~JFG_B03_FLASH_NIBBLE_MASK) |
                                              JFG_B03_FLASH_RESET_VAL);
            }

            if ((dist_sq > 0.0f) && (dist_sq < max_range_sq)) {
                s16 yaw_delta = (s16)(Arctanf(dx, dz) - player_obj->rot_x);

                if ((-prev_yaw_limit < yaw_delta) && (yaw_delta < prev_yaw_limit)) {
                    f32 horiz_dist = sqrtf(dist_sq);
                    s16 pitch_delta = (s16)(Arctanf(prev_hitbox->center.y - barrel_pos.y, horiz_dist) - player_obj->rot_z);

                    if ((-prev_pitch_limit < pitch_delta) && (pitch_delta < prev_pitch_limit)) {
                        f32 score = -horiz_dist;

                        control->aim_target = prev_target;
                        control->target_pitch_1c8 = (s16)(pitch_delta + player_obj->rot_z);
                        control->target_yaw_1c6 = (s16)(yaw_delta + player_obj->rot_x);
                        if (prev_obj_type == JFG_B03_OBJ_TYPE_PLAYER_TARGET) {
                            score += JFG_B03_AIM_PRIORITY_BONUS;
                        }
                        prev_score = score;
                        controlSelectTargetAimPart(control, prev_hitbox, &barrel_pos);
                    }
                }
            }
        }
    }

    base_cone_yaw = (s16)(s32)(cone_yaw * gEngineDataVar_757);
    base_cone_pitch = (s16)(s32)(cone_pitch * gEngineDataVar_757);
    obj_list = objGetObjList(&start_idx, &end_idx);

    for (idx = start_idx; idx < end_idx; idx++) {
        OpaquePtr cand_raw = obj_list[idx];
        JfgB03ActorObj *cand = cand_raw;
        JfgB03TargetHitbox *cand_hitbox = cand->hitbox;
        s16 cand_yaw_limit = base_cone_yaw;
        s16 cand_pitch_limit = base_cone_pitch;

        if (cand->obj_type == JFG_B03_OBJ_TYPE_PLAYER_TARGET) {
            JfgB03TargetSubState *cand_state = cand->state_ptr;

            if (cand_state->owner_obj == player_obj_raw) {
                cand = player_obj;
            } else if (has_upgrade != 0) {
                cand_yaw_limit = JFG_B03_AIM_9B_SCAN_YAW;
                cand_pitch_limit = JFG_B03_AIM_9B_SCAN_PITCH;
            }
        }

        if ((cand != player_obj) && (cand_hitbox != NULL) && (cand_hitbox->hp > 0)) {
            u16 type_flags = cand->type_info->flags_14;
            JfgB03TargetSubState *cand_sub_state = cand->state_ptr;

            if (((type_flags & JFG_B03_TYPE_FLAG_TARGETABLE) != 0U) &&
                ((type_flags & JFG_B03_TYPE_FLAG_IGNORED) == 0U) &&
                ((cand->obj_type != JFG_B03_OBJ_TYPE_ALT_TARGET) ||
                 (cand_sub_state->sub_type_1a != JFG_B03_ALT_SUBTYPE_EXCLUDED))) {
                f32 dx = barrel_pos.x - cand_hitbox->center.x;
                f32 dz = barrel_pos.z - cand_hitbox->center.z;
                f32 dist_sq = (dx * dx) + (dz * dz);

                if ((dist_sq > 0.0f) && (dist_sq < max_range_sq)) {
                    s16 yaw_delta;

                    control->aim_flash_541 = (u8)((control->aim_flash_541 & (u8)~JFG_B03_FLASH_NIBBLE_MASK) |
                                                  JFG_B03_FLASH_RESET_VAL);
                    yaw_delta = (s16)(Arctanf(dx, dz) - player_obj->rot_x);

                    if ((-cand_yaw_limit < yaw_delta) && (yaw_delta < cand_yaw_limit)) {
                        f32 horiz_dist = sqrtf(dist_sq);
                        s16 cur_pitch = player_obj->rot_z;
                        s16 pitch_delta = (s16)(Arctanf(cand_hitbox->center.y - barrel_pos.y, horiz_dist) - cur_pitch);

                        if ((-cand_pitch_limit < pitch_delta) && (pitch_delta < cand_pitch_limit)) {
                            f32 score = -horiz_dist;

                            if (cand->obj_type == JFG_B03_OBJ_TYPE_PLAYER_TARGET) {
                                score += JFG_B03_AIM_PRIORITY_BONUS;
                            }
                            if (best_cand_score < score) {
                                best_cand = cand;
                                best_cand_pitch = (s16)(pitch_delta + cur_pitch);
                                best_cand_yaw = (s16)(yaw_delta + player_obj->rot_x);
                                best_cand_score = score;
                            }
                        }
                    }
                }
            }
        }
    }

    if ((best_cand != NULL) && ((control->aim_target == NULL) || (prev_score < best_cand_score))) {
        control->aim_target = best_cand;
        control->target_pitch_1c8 = best_cand_pitch;
        control->target_yaw_1c6 = best_cand_yaw;
        controlSelectTargetAimPart(control, best_cand->hitbox, &barrel_pos);
    }

    if (control->aim_target != NULL) {
        u8 mode_568 = control->weapon_mode_568;

        control->aim_timer_1f4 = 0x0F;
        if ((mode_568 != JFG_B03_MODE_AIM_LOCK_5) && (mode_568 != JFG_B03_MODE_AIM_LOCK_B)) {
            control->aim_timer_1f5 = 0x1E;
            control->aim_pitch_delta_1da = (s16)(control->target_pitch_1c8 - player_obj->rot_z);
            control->aim_yaw_delta_1d8 = (s16)(control->target_yaw_1c6 - player_obj->rot_x);
        }
    } else {
        control->target_pitch_1c8 = player_obj->rot_z;
        control->target_yaw_1c6 = player_obj->rot_x;
        control->aim_pitch_1cc = player_obj->rot_z;
        control->aim_yaw_1ca = player_obj->rot_x;
    }

    if ((control->cam_target_obj != NULL) &&
        (jfgB03CheckCanFire(player_obj_raw, control) != 0) &&
        ((control->aim_flash_541 & JFG_B03_FLASH_NIBBLE_MASK) != 0U) &&
        (flash_after_decay == 0U) &&
        (control->lock_sound_handle_5d0 == 0)) {
        amSndPlay((mathRnd(0, 1) + JFG_B03_SND_LOCK_ON_BASE) & 0xFFFF, &control->lock_sound_handle_5d0);
    }

    controlClearAimlocks(control_raw);
}
