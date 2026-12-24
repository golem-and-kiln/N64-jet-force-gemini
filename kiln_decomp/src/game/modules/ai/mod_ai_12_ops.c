/* Jet Force Gemini chest AI control, texture frame animation, and reward dispatch. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b04.h"

void chestControl(OpaquePtr chest_raw, s32 delta_frames) {
    JfgChestObject *chest = chest_raw;
    JfgAiPlayerObject *player = jfgAiGetPlayerObject(0);
    JfgAiPlayerState *player_state = NULL;
    Wave7ModsAiJfgChestState *chest_state = NULL;
    JfgAiModelInst *model_inst = NULL;

    if (player == NULL) {
        return;
    }

    player_state = player->state;
    chest_state = chest->state;

    switch (chest_state->status) {
        case JFG_CHEST_STATUS_CLOSED: {
            if (((joyGetPressed(0) & JFG_JOY_BTN_ACTION_OPEN) != 0U) &&
                (player_state->busy_flag == 0U) &&
                (player->hitbox->hit_value >= JFG_CHEST_MIN_PLAYER_HP)) {
                f32 dx;
                f32 dy;
                f32 dz;
                f32 radius;
                s16 yaw_diff;

                chestinit_step_1(chest, chest_state, (u32)(s32)player_state->char_id);
                dx = (chest->pos.x + chest_state->interact_offset.x) - player->pos.x;
                radius = chest_state->interact_radius;
                dy = player->pos.y - (chest->pos.y + chest_state->interact_offset.y);
                dz = (chest->pos.z + chest_state->interact_offset.z) - player->pos.z;
                yaw_diff = (s16)(player->rot_x - chest->rot_x);

                if ((((dx * dx) + (dz * dz)) < (radius * radius)) &&
                    (dy >= -4.0f) &&
                    (dy <= chest_state->interact_max_dy) &&
                    ((yaw_diff < -JFG_CHEST_MAX_PLAYER_YAW_DIFF) || (yaw_diff > JFG_CHEST_MAX_PLAYER_YAW_DIFF))) {
                    chest_state->status = JFG_CHEST_STATUS_APPROACH;
                    chestcameraInit(chest);
                    mainPauseDisable(JFG_PAUSE_LOCK_FRAMES);
                    player_state->chest_open_state = 1;
                    controlPlayerOpenChest(player);
                }
            }
            break;
        }
        case JFG_CHEST_STATUS_APPROACH: {
            s16 angle_diff;
            s32 max_turn;

            mainPauseDisable(JFG_PAUSE_LOCK_FRAMES);
            angle_diff = (s16)mathDiffAngle(
                player_state->target_yaw,
                Arctanf(player->pos.x - chest->pos.x, player->pos.z - chest->pos.z)
            );
            max_turn = delta_frames << JFG_CHEST_TURN_RATE_SHIFT;
            if (angle_diff < -max_turn) {
                angle_diff = (s16)(-max_turn);
            }
            if (angle_diff > max_turn) {
                angle_diff = (s16)max_turn;
            }
            player_state->target_yaw = (s16)(player_state->target_yaw + angle_diff);

            if (controlPlayerOpeningChest(player, player_state) == 0) {
                chest_state->status = JFG_CHEST_STATUS_OPENING;
            }
            if (chest_state->status == JFG_CHEST_STATUS_OPENING) {
                JfgChestFxSetup fx_setup;
                JfgChestSparkleObject *sparkle;

                amSndPlay(JFG_CHEST_SFX_OPEN, NULL);
                fx_setup.type_id = JFG_CHEST_SPARKLE_OBJ_TYPE;
                fx_setup.reserved_02 = 0;
                fx_setup.pos_x = (s16)(s32)chest->pos.x;
                fx_setup.pos_y = (s16)(s32)(chest->pos.y + (230.0f * chest->scale));
                fx_setup.pos_z = (s16)(s32)chest->pos.z;
                fx_setup.radius_xz = (s16)(s32)(chest->scale * 400.0f);
                fx_setup.radius_y = (s16)(s32)(chest->scale * 240.0f);
                fx_setup.param_0E = 0;
                fx_setup.param_10 = 0;
                fx_setup.count_12 = 0x20;
                fx_setup.param_14 = 0x0A;
                fx_setup.param_15 = 0x32;
                fx_setup.param_16 = 0;
                fx_setup.color_r = 0x55;
                fx_setup.color_g = (s8)0xFF;
                fx_setup.color_b = 0;
                fx_setup.param_1A = 0;
                fx_setup.scale_1C = 0x64;
                fx_setup.scale_1D = 0x64;
                fx_setup.param_1E = 6;
                fx_setup.param_1F = 0;
                fx_setup.param_20 = 0x4000;
                fx_setup.rot_x = chest->rot_x;

                sparkle = jfgAiSetupChestFx(&fx_setup);
                if (sparkle != NULL) {
                    chest->sparkle = sparkle;
                    chest->sparkle_timer = 0;
                    sparkle->owner_or_param = 0;
                }
            }
            break;
        }
        case JFG_CHEST_STATUS_OPENING: {
            f32 prev_frame;
            f32 creak_1;
            f32 creak_2;
            f32 creak_3;

            mainPauseDisable(JFG_PAUSE_LOCK_FRAMES);
            prev_frame = chest->anim_frame;
            if (objAnimDframe(chest, JFG_CHEST_ANIM_OPEN_RATE, (f32)delta_frames) != 0) {
                f32 reward_y_offset = 480.0f * chest->scale;

                chest_state->status = JFG_CHEST_STATUS_DISPLAY;
                if (chestinit_step_3(
                        chest_state->item_type,
                        chest->pos.x,
                        chest->pos.y + reward_y_offset,
                        chest->pos.z,
                        reward_y_offset
                    ) != 0) {
                    amDittyPlay(JFG_CHEST_DITTY_REWARD);
                } else {
                    chest->sparkle_timer = JFG_CHEST_SPARKLE_MAX_TICKS;
                }
            }

            creak_1 = gMod082_chestinit_data_11;
            creak_2 = gMod082_chestinit_data_12;
            creak_3 = gMod082_chestinit_data_13;
            if ((prev_frame < creak_1) && (creak_1 <= chest->anim_frame)) {
                amSndPlay(JFG_CHEST_SFX_CREAK_1, NULL);
            } else if ((prev_frame < creak_2) && (creak_2 <= chest->anim_frame)) {
                amSndPlay(JFG_CHEST_SFX_CREAK_2, NULL);
            } else if ((prev_frame < creak_3) && (creak_3 <= chest->anim_frame)) {
                amSndPlay(JFG_CHEST_SFX_CREAK_3, NULL);
            }
            break;
        }
        case JFG_CHEST_STATUS_DISPLAY: {
            JfgChestSparkleObject *sparkle = chest->sparkle;

            mainPauseDisable(JFG_PAUSE_LOCK_FRAMES);
            if (sparkle != NULL) {
                s32 timer = chest->sparkle_timer + delta_frames;

                chest->sparkle_timer = timer;
                if (timer >= (JFG_CHEST_SPARKLE_MAX_TICKS + 1)) {
                    objFreeObject(sparkle);
                    chest->sparkle = NULL;
                } else {
                    f32 fade = Sinf((u32)(timer << 8));
                    JfgChestSparkleState *sparkle_state = sparkle->state;

                    sparkle_state->alpha = (s8)(s32)(255.0f * fade);
                    sparkle_state->radius_b = chest->scale * gMod082_chestinit_data_14 * fade;
                    sparkle_state->radius_a = (f32)((chest->sparkle_timer * 20) + 320);
                    sparkle->active_flag = 1;
                }
            }

            if ((joyGetPressed(0) & JFG_JOY_BTN_CHEST_SKIP) != 0U) {
                chest_state->status = JFG_CHEST_STATUS_CLOSING;
                chestinit_step_6();
                player_state->chest_open_state = 2;
                hinttextStop();
                amSndPlay(JFG_CHEST_SFX_CLOSE, NULL);
                if ((sparkle != NULL) && (chest->sparkle != NULL)) {
                    objFreeObject(sparkle);
                    chest->sparkle = NULL;
                }
            }
            break;
        }
        case JFG_CHEST_STATUS_CLOSING: {
            f32 prev_frame = chest->anim_frame;
            f32 creak_close;

            if (objAnimDframe(chest, JFG_CHEST_ANIM_CLOSE_RATE, (f32)delta_frames) != 0) {
                chest_state->status = JFG_CHEST_STATUS_OPENED;
            }
            creak_close = gMod082_chestinit_data_15;
            if ((chest->anim_frame <= creak_close) && (creak_close < prev_frame)) {
                amSndPlay(JFG_CHEST_SFX_CREAK_1, NULL);
            }
            break;
        }
        default:
            break;
    }

    if (((chest_state->status == JFG_CHEST_STATUS_APPROACH) ||
         (chest_state->status == JFG_CHEST_STATUS_OPENING) ||
         (chest_state->status == JFG_CHEST_STATUS_DISPLAY)) &&
        (player_state->freeze_timer < JFG_PAUSE_LOCK_FRAMES)) {
        player_state->freeze_timer = JFG_PAUSE_LOCK_FRAMES;
    }

    model_inst = chest->models[chest->model_slot];
    if ((model_inst != NULL) && (model_inst->anim_dirty != 0)) {
        jfgAiGenAnimMatrices(model_inst, model_inst->model_data, chest, 1.0f, 0.0f);
        chestinit_step_2(model_inst->model_data, model_inst, chest_state, delta_frames);
        model_inst->anim_dirty = 0;
    }

    if ((chest->lights != NULL) && (chest->lights->light_ptr != NULL)) {
        s32 next_timer = chest_state->light_timer + delta_frames;
        u8 status = chest_state->status;

        chest_state->light_timer = next_timer;
        if ((status == JFG_CHEST_STATUS_CLOSING) ||
            (status == JFG_CHEST_STATUS_OPENED) ||
            ((next_timer & JFG_CHEST_LIGHT_BLINK_MASK) != 0)) {
            turnLightOff(chest->lights->light_ptr);
        } else {
            turnLightOn(chest->lights->light_ptr);
        }
    }
}

void chestinit_step_2(OpaquePtr model_data_raw, OpaquePtr model_inst_raw, OpaquePtr chest_state_raw, s32 delta_frames) {
    JfgAiModelData *model_data = model_data_raw;
    JfgAiModelInst *model_inst = model_inst_raw;
    Wave7ModsAiJfgChestState *chest_state = chest_state_raw;
    s32 tex_count = (s32)model_data->anim_tex_count;
    JfgAiModelTexSlot *slot = model_inst->tex_slots;
    s16 *frame_out = model_inst->tex_frame_ptrs[model_inst->active_buf_idx];
    s32 i;

    (void)delta_frames;

    for (i = 0; i < tex_count; i++) {
        s32 tex_idx = slot->flags_and_tex_idx & 0xFF;
        JfgAiTexData *tex = model_data->tex_entries[tex_idx].tex;
        s16 frame_b;

        if ((tex_idx == 3) || (tex_idx == 4) || (tex_idx == 8)) {
            u8 status = chest_state->status;

            if ((status == JFG_CHEST_STATUS_CLOSING) ||
                (status == JFG_CHEST_STATUS_OPENED) ||
                ((chest_state->light_timer & JFG_CHEST_LIGHT_BLINK_MASK) != 0)) {
                slot->frame_a = 0;
            } else {
                slot->frame_a = 0x100;
            }
        }

        *frame_out++ = (s16)((slot->frame_a >> 8) * tex->frame_step);
        frame_b = slot->frame_b;
        if (frame_b >= 0) {
            *frame_out++ = (s16)((frame_b >> 8) * tex->frame_step);
        }
        slot++;
    }
}

s32 chestinit_step_3(u32 chest_item_type, f32 x, f32 y, f32 z, f32 scale_height) {
    JfgAiPlayerObject *player = jfgAiGetPlayerObject(0);
    JfgAiPlayerState *player_state = NULL;
    JfgAiSaveChar *char_save = NULL;
    s32 reward_id = 0;
    s16 spawn_obj_type = 0;
    s32 hint_id = 0;
    s32 is_weapon = 0;
    s32 is_item = 0;

    if (player == NULL) {
        return 0;
    }

    player_state = player->state;
    char_save = mainGetGameCharacter(0, (s32)player_state->char_id);

    switch (chest_item_type) {
        case 0:
            reward_id = 3;
            spawn_obj_type = 0x1A9;
            hint_id = 0x16;
            is_weapon = 1;
            break;
        case 1:
            reward_id = 1;
            spawn_obj_type = 0x1D3;
            hint_id = 0x17;
            is_weapon = 1;
            break;
        case 2:
        case 3:
            reward_id = 2;
            spawn_obj_type = 0x1E1;
            hint_id = 0x19;
            is_weapon = 1;
            break;
        case 4:
            reward_id = 9;
            spawn_obj_type = 0x24E;
            hint_id = 0x1A;
            is_weapon = 1;
            break;
        case 5:
            reward_id = 8;
            spawn_obj_type = 0x272;
            hint_id = 0x1B;
            is_weapon = 1;
            break;
        case 6:
            reward_id = 3;
            spawn_obj_type = 0x270;
            hint_id = 0x1C;
            is_item = 1;
            break;
        case 7:
            reward_id = 0x10;
            spawn_obj_type = 0x18A;
            hint_id = 0x1D;
            is_item = 1;
            break;
        case 8:
        case 10:
            reward_id = 0xE;
            spawn_obj_type = 0x2F4;
            hint_id = 0x1E;
            is_weapon = 1;
            break;
        case 9:
            reward_id = 0xD;
            spawn_obj_type = 0x2F5;
            hint_id = 0x1F;
            is_weapon = 1;
            break;
        case 11:
            reward_id = 0xC;
            spawn_obj_type = 0x2F6;
            hint_id = 0x20;
            is_weapon = 1;
            break;
        case 12:
            reward_id = 0xB;
            spawn_obj_type = 0x317;
            hint_id = 0x21;
            is_weapon = 1;
            break;
        case 13:
            reward_id = 0xA;
            spawn_obj_type = 0x316;
            hint_id = 0x22;
            is_weapon = 1;
            break;
        case 14:
            reward_id = 7;
            spawn_obj_type = 0x2F1;
            hint_id = 0x23;
            is_weapon = 1;
            break;
        case 15:
            reward_id = 6;
            spawn_obj_type = 0x2F2;
            hint_id = 0x24;
            is_weapon = 1;
            break;
        case 16:
            reward_id = 4;
            spawn_obj_type = 0x2F3;
            hint_id = 0x25;
            is_weapon = 1;
            break;
        case 17:
            reward_id = 0x16;
            spawn_obj_type = 0x2C1;
            hint_id = 0x26;
            is_item = 1;
            break;
        case 18:
            reward_id = 9;
            spawn_obj_type = 0x2F0;
            hint_id = 0x27;
            is_item = 1;
            break;
        case 19:
            reward_id = 1;
            spawn_obj_type = 0x17D;
            hint_id = 0x28;
            is_item = 1;
            break;
        case 20:
            reward_id = 5;
            spawn_obj_type = 0x271;
            hint_id = 0x29;
            is_weapon = 1;
            break;
        default:
            break;
    }

    if (is_weapon != 0) {
        u32 weapon_bit = 1U << (reward_id & 31);

        if ((char_save->weapon_mask & weapon_bit) == 0U) {
            JfgAiWeaponDef *weapon_def = controlGetWeaponDef(reward_id);

            char_save->weapon_mask = (u16)(char_save->weapon_mask | weapon_bit);
            char_save->weapon_count = (u8)(char_save->weapon_count + 1U);
            char_save->weapon_max_ammo[reward_id] = weapon_def->initial_max_ammo;
            char_save->weapon_ammo[reward_id] = weapon_def->initial_ammo;
            char_save->weapon_flags[reward_id] = weapon_def->slot_flag;
            chestinit_step_5(spawn_obj_type, x, y, z, 8.0f, scale_height, 1.0f);
            hinttextStart(hint_id, 0);
            return 1;
        }
    }

    if ((is_item != 0) && (jfgAiPlayerHasItem(0, (s32)player_state->char_id, reward_id) == 0)) {
        jfgAiPlayerCollectedItem(0, (s32)player_state->char_id, reward_id);
        chestinit_step_5(spawn_obj_type, x, y, z, 8.0f, scale_height, 1.0f);
        hinttextStart(hint_id, 0);
        return 1;
    }

    hinttextStart(JFG_CHEST_HINT_ALREADY_OWNED, 0);
    return 0;
}

s32 chestinit_step_4(u32 chest_item_type) {
    s16 next_char = mainGetNextCharacter();
    JfgAiSaveChar *char_save = mainGetGameCharacter(0, next_char);

    switch (chest_item_type) {
        case 0:
            return ((char_save->weapon_mask & 0x0008U) != 0U) ? 1 : 0;
        case 1:
            return ((char_save->weapon_mask & 0x0002U) != 0U) ? 1 : 0;
        case 2:
        case 3:
            return ((char_save->weapon_mask & 0x0004U) != 0U) ? 1 : 0;
        case 4:
            return ((char_save->weapon_mask & 0x0200U) != 0U) ? 1 : 0;
        case 5:
            return ((char_save->weapon_mask & 0x0100U) != 0U) ? 1 : 0;
        case 6:
            return (jfgAiPlayerHasItem(0, mainGetNextCharacter(), 0x3) != 0) ? 1 : 0;
        case 7:
            return ((mainAnyoneHas(0x10) != 0) || (mainAnyoneHas(0x11) != 0)) ? 1 : 0;
        case 8:
        case 10:
            return ((char_save->weapon_mask & 0x4000U) != 0U) ? 1 : 0;
        case 9:
            return ((char_save->weapon_mask & 0x2000U) != 0U) ? 1 : 0;
        case 11:
            return ((char_save->weapon_mask & 0x1000U) != 0U) ? 1 : 0;
        case 12:
            return ((char_save->weapon_mask & 0x0800U) != 0U) ? 1 : 0;
        case 13:
            return ((char_save->weapon_mask & 0x0400U) != 0U) ? 1 : 0;
        case 14:
            return ((char_save->weapon_mask & 0x0080U) != 0U) ? 1 : 0;
        case 15:
            return ((char_save->weapon_mask & 0x0040U) != 0U) ? 1 : 0;
        case 16:
            return ((char_save->weapon_mask & 0x0010U) != 0U) ? 1 : 0;
        case 17:
            return (mainAnyoneHas(0x16) != 0) ? 1 : 0;
        case 18:
            return (jfgAiPlayerHasItem(0, mainGetNextCharacter(), 0x9) != 0) ? 1 : 0;
        case 19:
            return (jfgAiPlayerHasItem(0, mainGetNextCharacter(), 0x1) != 0) ? 1 : 0;
        case 20:
            return ((char_save->weapon_mask & 0x0020U) != 0U) ? 1 : 0;
        default:
            return 0;
    }
}
