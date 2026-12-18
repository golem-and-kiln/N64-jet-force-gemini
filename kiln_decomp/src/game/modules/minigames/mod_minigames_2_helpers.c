/* Duck Shoot (Clay Pigeon) minigame per-frame update, player ranking, and end-of-round transition. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b14.h"

static void duckshootRecordStandings(s32 player_count) {
    JfgDuckShootObj **target_objs = jfgDuckShootTargetObjs();
    JfgDuckShootMultiPlayer *players = jfgDuckShootMultiPlayers();
    JfgDuckShootMultiPlayer **ordered = jfgDuckShootOrderedPlayers();
    JfgDuckShootMultiPlayer *prev = NULL;
    s32 rank = 0;
    s32 sorted;
    s32 i;

    for (i = 0; i < player_count; i++) {
        JfgDuckShootPlayerState *pstate = target_objs[i]->state;
        JfgDuckShootMultiPlayer *entry = &players[i];

        entry->player_id = pstate->player_id;
        entry->hits = pstate->hits;
        entry->misses = pstate->misses;
        entry->net_score = (s16)(pstate->hits - pstate->misses);
        if (pstate->shots_fired != 0U) {
            entry->accuracy = (s32)(((u32)pstate->hits * 100U) / (u32)pstate->shots_fired);
        } else {
            entry->accuracy = 0;
        }
        ordered[i] = entry;
    }

    if (player_count > 1) {
        do {
            sorted = 1;
            for (i = 0; i < player_count - 1; i++) {
                JfgDuckShootMultiPlayer *cur = ordered[i];
                JfgDuckShootMultiPlayer *next = ordered[i + 1];

                if ((cur->net_score < next->net_score) ||
                    ((next->net_score == cur->net_score) && ((u32)cur->accuracy < (u32)next->accuracy))) {
                    ordered[i] = next;
                    ordered[i + 1] = cur;
                    sorted = 0;
                }
            }
        } while (sorted == 0);
    }

    for (i = 0; i < player_count; i++) {
        JfgDuckShootMultiPlayer *cur = ordered[i];

        if ((prev == NULL) || (prev->net_score != cur->net_score) || (prev->accuracy != cur->accuracy)) {
            rank = i + 1;
        }
        cur->rank = (u8)rank;
        prev = cur;
    }

    if ((player_count > 0) && ((player_count == 1) || ((ordered[1] != NULL) && (ordered[0]->rank != ordered[1]->rank)))) {
        gMod069_duckshootinit_bss_2 = (s32)ordered[0]->player_id;
    } else {
        gMod069_duckshootinit_bss_2 = -1;
    }

    multiFinished = JFG_DUCKSHOOT_FINISH_FADE_IN;
    gMod069_duckshootinit_bss_3 = 0;
    if ((gMod069_duckshootinit_bss_2 >= 0) && (gMod069_duckshootinit_bss_2 < JFG_DUCKSHOOT_MAX_PLAYERS)) {
        jfgDuckShootSetWinnerTex(texLoadTexture((s32)jfgDuckShootWinnerTexId(gMod069_duckshootinit_bss_2)));
    }
}

void duckshootUpdate(s32 player_count, s32 delta_frames) {
    JfgDuckShootObj *cam = jfgDuckShootGetCamObj();

    animseqCamera(0, cam);

    if (multiFinished == JFG_DUCKSHOOT_FINISH_ACTIVE) {
        s32 next_time;

        if (currentGameTime == 0) {
            return;
        }

        next_time = currentGameTime - delta_frames;
        currentGameTime = next_time;
        if (next_time > 0) {
            if (player_count > 0) {
                Vec3s inv_cam_rot;
                JfgDuckShootObj **target_objs = jfgDuckShootTargetObjs();
                const Vec3f *cursor_offsets = jfgDuckShootCursorOffsets(player_count);
                s32 i;

                inv_cam_rot.x = (s16)(JFG_DUCKSHOOT_CAM_FLIP_ROT_X - cam->rot_x);
                inv_cam_rot.y = (s16)(-cam->rot_y);
                inv_cam_rot.z = (s16)(-cam->rot_z);

                for (i = 0; i < player_count; i++) {
                    JfgDuckShootObj *target_obj = target_objs[i];
                    s8 stick_x;
                    s8 stick_y;
                    u16 buttons;
                    u16 pressed;

                    jfgDuckShootRotateOffset(&inv_cam_rot, &cursor_offsets[i], &target_obj->pos);
                    target_obj->pos.x += cam->pos.x;
                    target_obj->pos.y += cam->pos.y;
                    target_obj->pos.z += cam->pos.z;
                    target_obj->block_id = trackGetBlock(target_obj->pos.x, target_obj->pos.y, target_obj->pos.z);

                    stick_x = joyGetAbsX(i);
                    stick_y = joyGetAbsY(i);
                    buttons = joyGetButtons(i);
                    pressed = joyGetPressed(i);

                    /* TODO: binary passes buttons ($sp+0x10) before pressed and delta_frames; game_api.h omits buttons on duckshootinit_step_1. */
                    (void)buttons;
                    duckshootinit_step_1(target_obj, target_obj->state, (s32)stick_x, (s32)stick_y, (s32)pressed, delta_frames);
                }
            }
        } else {
            currentGameTime = 0;
            duckshootRecordStandings(player_count);
        }
        return;
    }

    switch ((s32)multiFinished) {
    case JFG_DUCKSHOOT_FINISH_FADE_IN: {
        s32 next_banner_alpha = gMod069_duckshootinit_bss_3 + delta_frames;
        s32 next_fade;

        if (next_banner_alpha >= 0xFF) {
            next_banner_alpha = 0xFE;
        }
        gMod069_duckshootinit_bss_3 = next_banner_alpha;

        next_fade = (gameoverFade & 0xFFFF) + delta_frames;
        if ((next_fade & 0xFFFF) >= 0x100) {
            gameoverFade = 0xFF;
            multiFinished = JFG_DUCKSHOOT_FINISH_WAIT_INPUT;
        } else {
            gameoverFade = next_fade;
        }
        break;
    }
    case JFG_DUCKSHOOT_FINISH_WAIT_INPUT: {
        s32 i;

        for (i = 0; i < player_count; i++) {
            if ((joyGetPressed(i) & JFG_DUCKSHOOT_SKIP_BUTTON_MASK) != 0U) {
                amTuneSetFade(1.0f, 0);
                multiFinished = JFG_DUCKSHOOT_FINISH_FADE_OUT;
                break;
            }
        }
        break;
    }
    case JFG_DUCKSHOOT_FINISH_FADE_OUT: {
        s32 next_banner_alpha = gMod069_duckshootinit_bss_3 - (delta_frames * 8);

        if (next_banner_alpha <= 0) {
            gMod069_duckshootinit_bss_3 = 0;
            mainFrontInit(JFG_DUCKSHOOT_FRONT_EXIT_MODE, 0, 0);
            texFreeTexture(jfgDuckShootGetWinnerTex());
            jfgDuckShootSetWinnerTex(NULL);
            multiFinished = JFG_DUCKSHOOT_FINISH_DONE;
        } else {
            gMod069_duckshootinit_bss_3 = next_banner_alpha;
        }
        break;
    }
    default:
        break;
    }
}
