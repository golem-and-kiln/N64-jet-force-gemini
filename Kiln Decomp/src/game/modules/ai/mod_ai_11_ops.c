/* Floyd sidekick-pad mission rewards, pause menu, camera, and player hover movement (mod_022_sidekickpadfree). */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b02.h"

void sidekickpadfree_step_8(BytePtr pad_info_raw, BytePtr unused_arg1, u16 *unused_arg2) {
    OpaquePtr pad_info_opaque = pad_info_raw;
    const JfgRobotPadInfo *pad_info = pad_info_opaque;
    const JfgRobotMissionDesc *mission = gMod022_sidekickpadfree_data_6;
    const JfgRobotMedalTier *tier = mission->tiers;
    JfgRobotGameProgress *game;
    s8 rank = 0;
    s32 mission_idx;
    s16 reward_type;

    (void)unused_arg1;
    (void)unused_arg2;

    while ((rank < JFG_ROBOT_MEDAL_TIERS) &&
           (robotTime < ((s32)tier->max_time_sec * JFG_ROBOT_TICKS_PER_SEC)) &&
           ((s32)robotCollected >= (s32)tier->min_collected) &&
           ((s32)robotDestroyed >= (s32)tier->min_destroyed) &&
           ((robotFlags & tier->required_flags) == tier->required_flags)) {
        rank++;
        tier++;
    }
    jfgRobotSetRank(rank);

    game = mainGetGame();
    mission_idx = gMod022_sidekickpadfree_data_5;
    if ((s32)game->robot_scores[mission_idx] < (s32)rank) {
        game->robot_scores[mission_idx] = (u8)rank;
        gMod022_sidekickpadfree_data_9 = JFG_ROBOT_SCORE_STATUS_BEST;
    } else if (rank > 0) {
        gMod022_sidekickpadfree_data_9 = JFG_ROBOT_SCORE_STATUS_CLEAR;
    } else {
        gMod022_sidekickpadfree_data_9 = JFG_ROBOT_SCORE_STATUS_NONE;
    }

    if ((mission_idx == 0) && (rank >= JFG_ROBOT_RANK_BONUS_MIN) &&
        ((gMainExtData_187 & JFG_ROBOT_FLAG_M0_REWARDED) == 0U)) {
        jfgRobotSetRank(JFG_ROBOT_RANK_MISSION0_BONUS);
        mainSetGameFlag(JFG_ROBOT_GAME_FLAG_M0_REWARD, 1);
    } else if ((mission_idx == 1) && (rank >= JFG_ROBOT_RANK_BONUS_MIN) &&
               (mainAnyoneHas(JFG_ROBOT_ITEM_M1_REWARD) == 0) &&
               (mainGetGameFlag(JFG_ROBOT_GAME_FLAG_M1_CHECK) == 0)) {
        jfgRobotMainPlayerCollected(
            (s32)pad_info->player_idx,
            (s32)pad_info->char_id,
            JFG_ROBOT_ITEM_M1_REWARD
        );
        jfgRobotSetRank(JFG_ROBOT_RANK_MISSION1_BONUS);
    } else if ((mission_idx == 2) && (rank >= JFG_ROBOT_RANK_BONUS_MIN) &&
               (mainAnyoneHas(JFG_ROBOT_ITEM_M2_REWARD) == 0)) {
        jfgRobotMainPlayerCollected(0, 0, JFG_ROBOT_ITEM_M2_REWARD);
        jfgRobotMainPlayerCollected(0, 1, JFG_ROBOT_ITEM_M2_REWARD);
        jfgRobotMainPlayerCollected(0, 2, JFG_ROBOT_ITEM_M2_REWARD);
        jfgRobotSetRank(JFG_ROBOT_RANK_MISSION2_BONUS);
    } else if ((mission_idx == 3) && (rank >= JFG_ROBOT_RANK_BONUS_MIN) &&
               ((gMainExtData_187 & JFG_ROBOT_FLAG_M3_REWARDED) == 0U)) {
        jfgRobotSetRank(JFG_ROBOT_RANK_MISSION3_BONUS);
        mainSetGameFlag(JFG_ROBOT_GAME_FLAG_M3_REWARD, 1);
    } else if ((game->robot_scores[0] == JFG_ROBOT_RANK_MAX_SCORE) &&
               (game->robot_scores[1] == JFG_ROBOT_RANK_MAX_SCORE) &&
               (game->robot_scores[2] == JFG_ROBOT_RANK_MAX_SCORE) &&
               (game->robot_scores[3] == JFG_ROBOT_RANK_MAX_SCORE) &&
               ((gEngineStateVar_425 & JFG_ROBOT_ENGINE_FLAG_ALL_GOLD) == 0)) {
        mainSetGameFlag(JFG_ROBOT_GAME_FLAG_ALL_GOLD, 1);
        jfgRobotSetRank(JFG_ROBOT_RANK_ALL_GOLD_BONUS);
    }

    reward_type = sRobotRewardObjTypes[jfgRobotGetRank()];
    gMod022_sidekickpadfree_data_8 = NULL;
    if (reward_type >= 0) {
        JfgRobotRewardSetup setup;

        setup.type_id = reward_type;
        setup.reserved_02 = 0;
        setup.pos_x = 0;
        setup.pos_y = 0;
        setup.pos_z = 0;
        gMod022_sidekickpadfree_data_8 = jfgRobotSetupRewardObj(&setup, 0);
    }
}

void robotPauseInit(void) {
    jfgRobotSetMenuOpt(2);
    gMod022_sidekickpadfree_data_11 = 0U;
    gMod022_sidekickpadfree_data_14 = 0;
    jfgRobotSetPauseActive(1);
    jfgRobotSetPauseMode(JFG_ROBOT_PAUSE_MAIN_MENU);
    gMod022_sidekickpadfree_data_17 = 3;
    gMod022_sidekickpadfree_data_18 = 0;
    mainSetGameWindow(
        JFG_ROBOT_WIN_FULL_X0,
        JFG_ROBOT_WIN_FULL_Y0,
        JFG_ROBOT_WIN_FULL_X1,
        JFG_ROBOT_WIN_FULL_Y1,
        JFG_ROBOT_WIN_PAUSE_X0,
        JFG_ROBOT_WIN_PAUSE_Y0,
        JFG_ROBOT_WIN_PAUSE_X1,
        JFG_ROBOT_WIN_PAUSE_Y1,
        JFG_ROBOT_WIN_OPEN_FRAMES
    );
    mainSetPauseMode(1);
}

void robotPauseUpdate(void) {
    u16 buttons;

    if (mainGameWindowChanging() != 0) {
        return;
    }

    gMod022_sidekickpadfree_data_14 = 1;
    buttons = joyGetPressed(0);
    if (cooperativeGame != 0U) {
        buttons |= joyGetPressed(1);
    }

    if (jfgRobotGetPauseMode() == JFG_ROBOT_PAUSE_MAIN_MENU) {
        if ((buttons & JFG_ROBOT_PAUSE_JOY_ACCEPT) != 0U) {
            amSndPlay(JFG_ROBOT_SFX_MENU_SELECT, NULL);
            jfgRobotClearScreen();
            mainSetGameWindow(
                JFG_ROBOT_WIN_PAUSE_X0,
                JFG_ROBOT_WIN_PAUSE_Y0,
                JFG_ROBOT_WIN_PAUSE_X1,
                JFG_ROBOT_WIN_PAUSE_Y1,
                JFG_ROBOT_WIN_FULL_X0,
                JFG_ROBOT_WIN_FULL_Y0,
                JFG_ROBOT_WIN_FULL_X1,
                JFG_ROBOT_WIN_FULL_Y1,
                -1
            );
            gMod022_sidekickpadfree_data_14 = 0;
            jfgRobotSetPauseActive(0);
            mainSetPauseMode(0);
            return;
        }
        if ((buttons & JFG_ROBOT_PAUSE_JOY_CANCEL) != 0U) {
            amSndPlay(JFG_ROBOT_SFX_MENU_SELECT, NULL);
            jfgRobotSetPauseMode(JFG_ROBOT_PAUSE_CONFIRM_QUIT);
            gMod022_sidekickpadfree_data_17 = 2;
            gMod022_sidekickpadfree_data_18 = 0;
            return;
        }
        if ((buttons & JFG_ROBOT_PAUSE_JOY_CYCLE) != 0U) {
            u8 next_opt;

            amSndPlay(JFG_ROBOT_SFX_MENU_MOVE, NULL);
            next_opt = (u8)(jfgRobotGetMenuOpt() + 1U);
            if (next_opt >= JFG_ROBOT_PAUSE_OPT_COUNT) {
                next_opt = 0U;
            }
            jfgRobotSetMenuOpt(next_opt);
        }
    } else {
        if ((buttons & JFG_ROBOT_PAUSE_JOY_ACCEPT) != 0U) {
            JfgGirlMagicObj *player_obj;

            amSndPlay(JFG_ROBOT_SFX_MENU_SELECT, NULL);
            player_obj = jfgRobotGetPlayerObj(0);
            if ((player_obj != NULL) && (player_obj->state_ptr != NULL)) {
                JfgRobotPlayerState *player_state = player_obj->state_ptr;
                player_state->action_state = JFG_ROBOT_PLAYER_STATE_EXIT;
            }
            mainSetPauseMode(0);
            return;
        }
        if ((buttons & JFG_ROBOT_PAUSE_JOY_CANCEL) != 0U) {
            amSndPlay(JFG_ROBOT_SFX_MENU_SELECT, NULL);
            jfgRobotSetPauseMode(JFG_ROBOT_PAUSE_MAIN_MENU);
            gMod022_sidekickpadfree_data_17 = 3;
            gMod022_sidekickpadfree_data_18 = 0;
        }
    }
}

void sidekickpadCameraInit(OpaquePtr pad_obj_raw, s32 init_yaw, s32 active_flag) {
    JfgGirlMagicObj *pad_obj = pad_obj_raw;
    JfgGirlMagicObj *cam_obj = camGetPtr();
    f32 dx = cam_obj->pos.x - pad_obj->pos.x;
    f32 dz = cam_obj->pos.z - pad_obj->pos.z;

    gMod022_sidekickpadfree_bss_1 = pad_obj->pos.x;
    gMod022_sidekickpadfree_bss_2 = pad_obj->pos.y + JFG_ROBOT_CAM_HEIGHT_OFF;
    gMod022_sidekickpadfree_bss_3 = pad_obj->pos.z;
    gMod022_sidekickpadfree_bss_4 = sqrtf((dx * dx) + (dz * dz));
    gMod022_sidekickpadfree_bss_5 = cam_obj->pos.y - gMod022_sidekickpadfree_bss_2;

    if (active_flag != 0) {
        jfgRobotSetCamYaw((s16)(JFG_ROBOT_CAM_YAW_HALF_TURN - Arctanf(dx, dz)));
    } else {
        jfgRobotSetCamYaw((s16)init_yaw);
    }

    jfgRobotSetCamYawSpeed(0);
    jfgRobotSetCamTimer(JFG_ROBOT_CAM_INIT_TIMER);
    gMod022_sidekickpadfree_bss_8 = (s16)active_flag;
}

void sidekickpadCamera(OpaquePtr cam_obj_raw, s32 delta_frames) {
    JfgGirlMagicObj *cam_obj = cam_obj_raw;
    f32 blend;
    f32 dist;
    f32 height;
    s16 yaw_speed;
    s16 yaw;
    f32 off_x;
    f32 off_z;
    s16 target_rot_x;
    s16 target_rot_y;
    f32 rot_blend;

    if (gMod022_sidekickpadfree_bss_8 != 0) {
        blend = 1.0f - Powerf(gMod022_sidekickpadfree_data_35, delta_frames);
    } else {
        blend = 1.0f;
    }

    dist = gMod022_sidekickpadfree_bss_4;
    height = gMod022_sidekickpadfree_bss_5;
    yaw_speed = (s16)(jfgRobotGetCamYawSpeed() + (delta_frames * JFG_ROBOT_CAM_YAW_ACCEL));

    dist += (JFG_ROBOT_CAM_TARGET_DIST - dist) * blend;
    height += (JFG_ROBOT_CAM_TARGET_HEIGHT - height) * blend;
    gMod022_sidekickpadfree_bss_4 = dist;
    gMod022_sidekickpadfree_bss_5 = height;

    if (yaw_speed > JFG_ROBOT_CAM_YAW_MAX) {
        yaw_speed = JFG_ROBOT_CAM_YAW_MAX;
    }
    jfgRobotSetCamYawSpeed(yaw_speed);

    yaw = (s16)(jfgRobotGetCamYaw() + (yaw_speed * delta_frames));
    jfgRobotSetCamYaw(yaw);

    off_x = Sinf((u32)(s32)yaw) * dist;
    off_z = -Cosf((s32)yaw) * dist;

    cam_obj->pos.x = gMod022_sidekickpadfree_bss_1 + off_x;
    cam_obj->pos.y = gMod022_sidekickpadfree_bss_2 + height;
    cam_obj->pos.z = gMod022_sidekickpadfree_bss_3 + off_z;

    target_rot_x = (s16)(JFG_ROBOT_CAM_YAW_HALF_TURN - Arctanf(off_x, off_z));
    target_rot_y = (s16)Arctanf(height, dist);

    if (gMod022_sidekickpadfree_bss_8 != 0) {
        rot_blend = 1.0f - Powerf(JFG_ROBOT_CAM_ROT_DAMP, delta_frames);
    } else {
        rot_blend = 1.0f;
    }

    cam_obj->rot_x = dAngle(cam_obj->rot_x, target_rot_x, rot_blend);
    cam_obj->rot_y = dAngle(cam_obj->rot_y, target_rot_y, rot_blend);
    gMod022_sidekickpadfree_bss_8 = 1;
}

void sidekickpadMovePlayer(OpaquePtr player_obj_raw, OpaquePtr player_state_raw, s32 delta_frames) {
    JfgGirlMagicObj *player_obj = player_obj_raw;
    JfgRobotPlayerState *player_state = player_state_raw;
    s32 idx = 0;
    s32 count = 0;
    JfgGirlMagicObj * const *obj_list = jfgRobotObjList(&idx, &count);
    JfgGirlMagicObj *pad_obj = NULL;

    while (idx < count) {
        JfgGirlMagicObj *cand = obj_list[idx++];
        if (cand->obj_type == JFG_ROBOT_PAD_OBJ_TYPE) {
            pad_obj = cand;
        }
    }

    if (pad_obj != NULL) {
        JfgRobotPadState *pad_state = pad_obj->state_ptr;
        u8 phase = (u8)(pad_state->bob_phase + (u8)delta_frames);
        f32 bob_y;
        f32 target_y;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 damp;
        f32 hover_val;
        f32 move_blend;
        f32 step_y;
        f32 max_step_y;

        pad_state->bob_phase = phase;
        bob_y = (Sinf((u32)phase << 8) * JFG_ROBOT_PAD_BOB_AMP) + pad_obj->pos.y;

        if (player_state->char_id == 1) {
            target_y = bob_y + JFG_ROBOT_PAD_HOVER_CHAR1;
        } else if (player_state->char_id == 2) {
            target_y = bob_y + JFG_ROBOT_PAD_HOVER_CHAR2;
        } else {
            target_y = bob_y + JFG_ROBOT_PAD_HOVER_OTHER;
        }

        dx = pad_obj->pos.x - player_obj->pos.x;
        dy = target_y - player_obj->pos.y;
        dz = pad_obj->pos.z - player_obj->pos.z;

        damp = Powerf(gMod022_sidekickpadfree_data_36, delta_frames);
        player_obj->vel_y *= damp;

        hover_val = player_state->hover_blend;
        player_state->hover_blend = hover_val + ((1.0f - hover_val) * (1.0f - damp));

        move_blend = 1.0f - Powerf(gMod022_sidekickpadfree_data_37, delta_frames);
        step_y = dy * move_blend;
        max_step_y = (f32)delta_frames * gMod022_sidekickpadfree_data_38;
        if (max_step_y < step_y) {
            step_y = max_step_y;
        }

        objMoveXYZ(player_obj_raw, dx * move_blend, step_y, dz * move_blend);
    }
}

void robotMissionFree(void) {
    robotMission = 0U;
    fadeA = 0;
    fadeCount = 0;
    gMod022_sidekickpadfree_data_14 = 0;
    jfgRobotSetPauseActive(0);

    if (gMod022_sidekickpadfree_data_8 != NULL) {
        objFreeObject(gMod022_sidekickpadfree_data_8);
    }

    mainSetGameWindow(
        JFG_ROBOT_WIN_PAUSE_X0,
        JFG_ROBOT_WIN_PAUSE_Y0,
        JFG_ROBOT_WIN_PAUSE_X1,
        JFG_ROBOT_WIN_PAUSE_Y1,
        JFG_ROBOT_WIN_FULL_X0,
        JFG_ROBOT_WIN_FULL_Y0,
        JFG_ROBOT_WIN_FULL_X1,
        JFG_ROBOT_WIN_FULL_Y1,
        -1
    );
}
