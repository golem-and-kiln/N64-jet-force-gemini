/* Implements multiplayer mode-select option steps (deathmatch, race, target range) and mode-select cleanup. */

#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b18.h"

void frontcleanupmultimodeselect_step_1(s32 unused_param, u16 unlock_mask) {
    const JfgDmConfigBlock *dm_cfg = jfgMod062DmConfig();
    JfgMultiModeIconTables *icons = jfgMod062IconTables();
    s32 text_x = gMod062_frontcleanupmultimodesel_bss_7;
    s32 text_y = gMod062_frontcleanupmultimodesel_bss_5;
    s32 level_idx = (s8)deathMatchLevel;
    const JfgDmLevelEntry *entry = &dm_cfg->levels[level_idx];
    char value_buf[64];

    (void)unused_param;
    (void)unlock_mask;

    if (entry->unlock_bit != 0U) {
        u16 dm_unlocks = jfgMenuGlobalUnlockFlags()->dm_level_unlock_mask;
        while ((entry->unlock_bit != 0U) && ((entry->unlock_bit & dm_unlocks) == 0U)) {
            level_idx++;
            if (level_idx >= JFG_MM_DM_LEVEL_COUNT) {
                level_idx = 0;
            }
            deathMatchLevel = (u32)level_idx;
            entry = &dm_cfg->levels[level_idx];
        }
    }

    multiLevelChoice = entry->level_id;

    switch (gMod062_frontcleanupmultimodesel_data_5) {
    case JFG_MM_ROW_LIMIT:
        switch (deathMatchType) {
        case JFG_MM_DM_TYPE_TIME:
            if ((gMod062_frontcleanupmultimodesel_bss_16 != 0) && (deathMatchTime >= 2)) {
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
                deathMatchTime -= 1;
            }
            if ((gMod062_frontcleanupmultimodesel_bss_17 != 0) && (deathMatchTime < JFG_MM_DM_TIME_MAX)) {
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
                deathMatchTime += 1;
            }
            if (deathMatchTime == 1) {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_15,
                    (s32)deathMatchTime,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_MINUTE)
                );
            } else {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_16,
                    (s32)deathMatchTime,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_MINUTES)
                );
            }
            break;

        case JFG_MM_DM_TYPE_KILLS:
            if ((gMod062_frontcleanupmultimodesel_bss_16 != 0) && (deathMatchKills >= 2)) {
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
                deathMatchKills -= 1;
            }
            if ((gMod062_frontcleanupmultimodesel_bss_17 != 0) && (deathMatchKills < JFG_MM_DM_KILLS_MAX)) {
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
                deathMatchKills += 1;
            }
            if (deathMatchKills == 1) {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_17,
                    (s32)deathMatchKills,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_KILL)
                );
            } else {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_18,
                    (s32)deathMatchKills,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_KILLS)
                );
            }
            break;

        case JFG_MM_DM_TYPE_LIVES:
            if ((gMod062_frontcleanupmultimodesel_bss_16 != 0) && (deathMatchLife >= 2)) {
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
                deathMatchLife -= 1;
            }
            if ((gMod062_frontcleanupmultimodesel_bss_17 != 0) && (deathMatchLife < JFG_MM_DM_LIFE_MAX)) {
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
                deathMatchLife += 1;
            }
            if (deathMatchLife == 1) {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_19,
                    (s32)deathMatchLife,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_LIFE)
                );
            } else {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_20,
                    (s32)deathMatchLife,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_LIVES)
                );
            }
            break;
        }
        jfgMenuPrintXYStr(text_x, text_y, value_buf, 4);
        break;

    case JFG_MM_ROW_TYPE_OR_LEVEL:
        if ((gMod062_frontcleanupmultimodesel_bss_16 != 0) && (deathMatchType > 0)) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            deathMatchType -= 1;
        }
        if ((gMod062_frontcleanupmultimodesel_bss_17 != 0) && (deathMatchType < JFG_MM_DM_TYPE_MAX)) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            deathMatchType += 1;
        }
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062DmTypeText((s32)deathMatchType), 4);
        break;

    case JFG_MM_ROW_RADAR_OR_BOOST:
        if ((gMod062_frontcleanupmultimodesel_bss_16 != 0) && (radarMode > 0U)) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            radarMode -= 1U;
        }
        if ((gMod062_frontcleanupmultimodesel_bss_17 != 0) && (radarMode == 0U)) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            radarMode += 1U;
        }
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062RadarModeText((s32)radarMode), 4);
        break;

    case JFG_MM_ROW_LEVEL_OR_AMMO: {
        s32 prev_level = level_idx;
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            u16 dm_unlocks = jfgMenuGlobalUnlockFlags()->dm_level_unlock_mask;
            do {
                level_idx--;
                if (level_idx < 0) {
                    level_idx = JFG_MM_DM_LEVEL_COUNT - 1;
                }
                deathMatchLevel = (u32)level_idx;
                entry = &dm_cfg->levels[level_idx];
            } while ((entry->unlock_bit != 0U) && ((entry->unlock_bit & dm_unlocks) == 0U));
        } else if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            u16 dm_unlocks = jfgMenuGlobalUnlockFlags()->dm_level_unlock_mask;
            do {
                level_idx++;
                if (level_idx >= JFG_MM_DM_LEVEL_COUNT) {
                    level_idx = 0;
                }
                deathMatchLevel = (u32)level_idx;
                entry = &dm_cfg->levels[level_idx];
            } while ((entry->unlock_bit != 0U) && ((entry->unlock_bit & dm_unlocks) == 0U));
        }
        if (prev_level != level_idx) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            level_idx = (s8)deathMatchLevel;
            entry = &dm_cfg->levels[level_idx];
        }
        multiLevelChoice = entry->level_id;
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062DmLevelText(level_idx), 4);
        break;
    }

    case JFG_MM_ROW_SPACER:
        break;

    case JFG_MM_ROW_OBJECTS_OR_LAPS:
        if ((gMod062_frontcleanupmultimodesel_bss_16 != 0) && (deathMatchObjectList > 0)) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            deathMatchObjectList -= 1;
        }
        if ((gMod062_frontcleanupmultimodesel_bss_17 != 0) && (deathMatchObjectList < JFG_MM_DM_OBJ_LIST_MAX)) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            deathMatchObjectList += 1;
        }
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062DmObjListText((s32)deathMatchObjectList), 4);
        break;

    case JFG_MM_ROW_START_MATCH:
        if (gMod062_frontcleanupmultimodesel_bss_9 != 0) {
            okayed = 1;
            amTuneSetFade(0.5f, 0);
            jfgMenuResetMultiFadeSlots();
            currentGameTime = 0;
            multiFinished = 0U;
            mainRefreshMultiPlayer();
            mainChangeCameras((s16)numberOfPlayers);
            mainChangeLevel((s32)multiLevelChoice, 0, 0, JFG_MM_LEVEL_EXIT_TRANSITION, 1, 0);
            mainSetMode(0);
        }
        break;
    }

    multiGameType = (u8)dm_cfg->game_types[deathMatchType];
    multiGameTime = (s32)deathMatchTime * JFG_MM_FRAMES_PER_MINUTE;
    multiGameLife = (u8)deathMatchLife;
    multiGameTarget = (u16)deathMatchKills;
    multiObjectList = (u8)deathMatchObjectList;
    gMod062_frontcleanupmultimodesel_data_12 = dm_cfg->limit_text_ids[deathMatchType];

    icons->slot_frames[2] = (s8)(deathMatchType + 1);
    icons->slot_frames[4] = 1;
    icons->slot_frames[6] = (s8)(deathMatchObjectList + 1);
    icons->slot_frames[5] = 0;
    icons->slot_frames[3] = 1;
    icons->slot_frames[1] = icons->dm_type_icon[deathMatchType];

    if ((gMod062_frontcleanupmultimodesel_bss_10 != 0) || (gMod062_frontcleanupmultimodesel_bss_9 != 0)) {
        amSndPlay(JFG_MM_SFX_CONFIRM, NULL);
        gMod062_frontcleanupmultimodesel_data_5 = JFG_MM_ROW_NAV_MODE;
    }
}

void frontcleanupmultimodeselect_step_2(s32 unused_param, s32 *unused_ptr) {
    const JfgRaceConfigBlock *race_cfg = jfgMod062RaceConfig();
    JfgMultiModeIconTables *icons = jfgMod062IconTables();
    s32 text_x = gMod062_frontcleanupmultimodesel_bss_7;
    s32 text_y = gMod062_frontcleanupmultimodesel_bss_5;
    u8 race_unlocks = jfgMenuGlobalUnlockFlags()->race_level_unlock_mask;
    s32 level_idx = raceGameLevel;
    const JfgRaceLevelEntry *entry = &race_cfg->levels[level_idx];
    char value_buf[64];

    (void)unused_param;
    (void)unused_ptr;

    while ((entry->unlock_bit & race_unlocks) == 0U) {
        level_idx++;
        if (level_idx >= JFG_MM_RACE_LEVEL_COUNT) {
            level_idx = 0;
        }
        raceGameLevel = (s8)level_idx;
        entry = &race_cfg->levels[level_idx];
    }

    multiLevelChoice = entry->level_id;
    raceGameSingleScreen = (s8)entry->single_screen;

    switch (gMod062_frontcleanupmultimodesel_data_5) {
    case JFG_MM_ROW_LIMIT:
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            raceGamePickups -= 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            raceGamePickups += 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (raceGamePickups < 0) {
            raceGamePickups = JFG_MM_RACE_PICKUP_COUNT - 1;
        }
        if (raceGamePickups >= JFG_MM_RACE_PICKUP_COUNT) {
            raceGamePickups = 0;
        }
        jfgMenuPrintXYWord(
            text_x,
            text_y,
            jfgMenuFrontTextWord(JFG_MM_TEXT_RACE_PICKUPS_BASE + (s32)raceGamePickups),
            4
        );
        break;

    case JFG_MM_ROW_TYPE_OR_LEVEL: {
        s32 prev_level = level_idx;
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            do {
                level_idx--;
                if (level_idx < 0) {
                    level_idx = JFG_MM_RACE_LEVEL_COUNT - 1;
                }
                raceGameLevel = (s8)level_idx;
                entry = &race_cfg->levels[level_idx];
            } while ((entry->unlock_bit & race_unlocks) == 0U);
        } else if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            do {
                level_idx++;
                if (level_idx >= JFG_MM_RACE_LEVEL_COUNT) {
                    level_idx = 0;
                }
                raceGameLevel = (s8)level_idx;
                entry = &race_cfg->levels[level_idx];
            } while ((entry->unlock_bit & race_unlocks) == 0U);
        }
        if (prev_level != level_idx) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            level_idx = raceGameLevel;
            entry = &race_cfg->levels[level_idx];
        }
        multiLevelChoice = entry->level_id;
        raceGameSingleScreen = (s8)entry->single_screen;
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062RaceLevelText(level_idx), 4);
        break;
    }

    case JFG_MM_ROW_RADAR_OR_BOOST:
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            raceGameStartBoost -= 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            raceGameStartBoost += 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (raceGameStartBoost < 0) {
            raceGameStartBoost = JFG_MM_RACE_BOOST_MAX;
        }
        if (raceGameStartBoost > JFG_MM_RACE_BOOST_MAX) {
            raceGameStartBoost = 0;
        }
        jfgMenuFormatTextInt(
            value_buf,
            &gMod062_frontcleanupmultimodesel_data_24,
            jfgMenuFrontTextWord(JFG_MM_TEXT_START_BOOST),
            (s32)raceGameStartBoost
        );
        jfgMenuPrintXYStr(text_x, text_y, value_buf, 4);
        break;

    case JFG_MM_ROW_LEVEL_OR_AMMO:
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            raceGameType -= 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            raceGameType += 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (raceGameType < 0) {
            raceGameType = 1;
        }
        if (raceGameType >= 2) {
            raceGameType = 0;
        }
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062RaceTypeText((s32)raceGameType), 4);
        break;

    case JFG_MM_ROW_SPACER:
        break;

    case JFG_MM_ROW_OBJECTS_OR_LAPS:
        switch (raceGameType) {
        case JFG_MM_RACE_TYPE_LAPS:
            if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
                raceGameLaps -= 1;
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            }
            if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
                raceGameLaps += 1;
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            }
            if (raceGameLaps <= 0) {
                raceGameLaps = JFG_MM_RACE_LAPS_MAX;
            }
            if (raceGameLaps > JFG_MM_RACE_LAPS_MAX) {
                raceGameLaps = 1;
            }
            jfgMenuFormatTextInt(
                value_buf,
                &gMod062_frontcleanupmultimodesel_data_21,
                jfgMenuFrontTextWord(JFG_MM_TEXT_LAPS),
                (s32)raceGameLaps
            );
            break;

        case JFG_MM_RACE_TYPE_TIME:
            if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
                raceGameTime -= 1;
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            }
            if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
                raceGameTime += 1;
                amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            }
            if (raceGameTime <= 0) {
                raceGameTime = JFG_MM_RACE_TIME_MAX;
            }
            if (raceGameTime > JFG_MM_RACE_TIME_MAX) {
                raceGameTime = 1;
            }
            if (raceGameTime == 1) {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_22,
                    (s32)raceGameTime,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_MINUTE)
                );
            } else {
                jfgMenuFormatIntText(
                    value_buf,
                    &gMod062_frontcleanupmultimodesel_data_23,
                    (s32)raceGameTime,
                    jfgMenuFrontTextWord(JFG_MM_TEXT_MINUTES)
                );
            }
            break;
        }
        jfgMenuPrintXYStr(text_x, text_y, value_buf, 4);
        break;

    case JFG_MM_ROW_START_MATCH:
        if (gMod062_frontcleanupmultimodesel_bss_9 != 0) {
            mainRefreshMultiPlayer();
            okayed = 1;
            amTuneSetFade(0.5f, 0);
            jfgMenuResetMultiFadeSlots();
            jfgMenuSetAllRaceLaps(3);
            currentGameTime = 0;
            multiGameType = JFG_MM_RACE_GAME_TYPE;
            multiFinished = 0U;
            if (raceGameSingleScreen != 0) {
                mainChangeCameras(1);
            } else {
                mainChangeCameras((s16)numberOfPlayers);
            }
            numberOfAI = 0;
            mainChangeLevel((s32)multiLevelChoice, 0, 0, JFG_MM_LEVEL_EXIT_TRANSITION, 1, 0);
            mainSetAnimGroup(0);
            mainSetMode(0);
        }
        break;
    }

    level_idx = raceGameLevel;
    gMod062_frontcleanupmultimodesel_data_13 = race_cfg->limit_text_ids[raceGameType];

    icons->slot_frames[4] = (s8)(raceGameType + 2);
    icons->slot_frames[2] = icons->race_level_icon[level_idx];
    icons->slot_frames[1] = 5;
    icons->slot_frames[3] = 2;
    icons->slot_frames[5] = 0;
    icons->slot_frames[6] = icons->race_type_icon[raceGameType];

    if ((gMod062_frontcleanupmultimodesel_bss_10 != 0) || (gMod062_frontcleanupmultimodesel_bss_9 != 0)) {
        amSndPlay(JFG_MM_SFX_CONFIRM, NULL);
        gMod062_frontcleanupmultimodesel_data_5 = JFG_MM_ROW_NAV_MODE;
    }
}

void frontcleanupmultimodeselect_step_3(s32 unused_param) {
    const JfgTargetConfigBlock *target_cfg = jfgMod062TargetConfig();
    JfgMultiModeIconTables *icons = jfgMod062IconTables();
    s32 text_x = gMod062_frontcleanupmultimodesel_bss_7;
    s32 text_y = gMod062_frontcleanupmultimodesel_bss_5;
    u8 target_unlocks = jfgMenuGlobalUnlockFlags()->target_level_unlock_mask;
    s32 level_idx = clayPigeonLevel;
    const JfgTargetLevelEntry *entry = &target_cfg->levels[level_idx];
    char value_buf[64];

    (void)unused_param;

    while ((entry->unlock_bit & target_unlocks) == 0U) {
        level_idx++;
        if (level_idx >= JFG_MM_TARGET_LEVEL_COUNT) {
            level_idx = 0;
        }
        clayPigeonLevel = (s8)level_idx;
        entry = &target_cfg->levels[level_idx];
    }

    multiLevelChoice = entry->level_id;
    multiGameTime = entry->game_time;

    switch (gMod062_frontcleanupmultimodesel_data_5) {
    case JFG_MM_ROW_TYPE_OR_LEVEL: {
        s32 prev_level = level_idx;
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            do {
                level_idx--;
                if (level_idx < 0) {
                    level_idx = JFG_MM_TARGET_LEVEL_COUNT - 1;
                }
                clayPigeonLevel = (s8)level_idx;
                entry = &target_cfg->levels[level_idx];
            } while ((entry->unlock_bit & target_unlocks) == 0U);
        } else if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            do {
                level_idx++;
                if (level_idx >= JFG_MM_TARGET_LEVEL_COUNT) {
                    level_idx = 0;
                }
                clayPigeonLevel = (s8)level_idx;
                entry = &target_cfg->levels[level_idx];
            } while ((entry->unlock_bit & target_unlocks) == 0U);
        }
        if (prev_level != level_idx) {
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
            level_idx = clayPigeonLevel;
            entry = &target_cfg->levels[level_idx];
        }
        multiLevelChoice = entry->level_id;
        multiGameTime = entry->game_time;
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062TargetLevelText(level_idx), 4);
        break;
    }

    case JFG_MM_ROW_LEVEL_OR_AMMO:
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            clayPigeonAmmoChoice -= 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            clayPigeonAmmoChoice += 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (clayPigeonAmmoChoice < 0) {
            clayPigeonAmmoChoice = JFG_MM_TARGET_AMMO_COUNT - 1;
        }
        if (clayPigeonAmmoChoice >= JFG_MM_TARGET_AMMO_COUNT) {
            clayPigeonAmmoChoice = 0;
        }
        clayPigeonAmmo = (s8)target_cfg->ammo_counts[clayPigeonAmmoChoice];
        if (clayPigeonAmmoChoice == 0) {
            jfgMenuFormatTextText(
                value_buf,
                &gMod062_frontcleanupmultimodesel_data_25,
                jfgMenuFrontTextWord(JFG_MM_TEXT_UNLIMITED),
                jfgMenuFrontTextWord(JFG_MM_TEXT_AMMO_UNIT)
            );
        } else {
            jfgMenuFormatIntText(
                value_buf,
                &gMod062_frontcleanupmultimodesel_data_26,
                (s32)clayPigeonAmmo,
                jfgMenuFrontTextWord(JFG_MM_TEXT_AMMO_UNIT)
            );
        }
        jfgMenuPrintXYStr(text_x, text_y, value_buf, 4);
        break;

    case JFG_MM_ROW_OBJECTS_OR_LAPS:
        if (gMod062_frontcleanupmultimodesel_bss_16 != 0) {
            clayPigeonCursor -= 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (gMod062_frontcleanupmultimodesel_bss_17 != 0) {
            clayPigeonCursor += 1;
            amSndPlay(JFG_MM_SFX_ADJUST, NULL);
        }
        if (clayPigeonCursor < 0) {
            clayPigeonCursor = JFG_MM_TARGET_CURSOR_COUNT - 1;
        }
        if (clayPigeonCursor >= JFG_MM_TARGET_CURSOR_COUNT) {
            clayPigeonCursor = 0;
        }
        jfgMenuPrintXYWord(text_x, text_y, jfgMod062TargetCursorText((s32)clayPigeonCursor), 4);
        break;

    case JFG_MM_ROW_START_MATCH:
        if (gMod062_frontcleanupmultimodesel_bss_9 != 0) {
            okayed = 1;
            amTuneSetFade(0.5f, 0);
            jfgMenuResetMultiFadeSlots();
            currentGameTime = 0;
            multiGameType = JFG_MM_TARGET_GAME_TYPE;
            multiFinished = 0U;
            mainRefreshMultiPlayer();
            mainChangeCameras(1);
            mainChangeLevel((s32)multiLevelChoice, 0, 0, JFG_MM_LEVEL_EXIT_TRANSITION, 1, 0);
            mainSetAnimGroup(0);
            mainSetMode(0);
        }
        break;
    }

    icons->slot_frames[2] = 6;
    icons->slot_frames[4] = 4;
    icons->slot_frames[6] = 7;
    icons->slot_frames[1] = 0;
    icons->slot_frames[3] = 0;
    icons->slot_frames[5] = 0;

    if ((gMod062_frontcleanupmultimodesel_bss_10 != 0) || (gMod062_frontcleanupmultimodesel_bss_9 != 0)) {
        amSndPlay(JFG_MM_SFX_CONFIRM, NULL);
        gMod062_frontcleanupmultimodesel_data_5 = JFG_MM_ROW_NAV_MODE;
    }
}

void frontCleanupMultiModeSelect(void) {
    jfgMod062FreeFrontEndLists();
}
