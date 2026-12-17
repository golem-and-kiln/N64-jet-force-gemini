/* Engine flag/debug helpers, player/camera count queries, and region tribal reset. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b08.h"

void mainLoadGlobalFlags(void) {
    load_save_flags |= 0x04000000;
}

void mainSaveGlobalFlags(void) {
    load_save_flags |= 0x02000000;
}

void mainPauseDisable(s16 disabled) {
    gEngineDataVar_227 = disabled;
}

s32 mainDemoOnly(void) {
    return (joyfail == -1) ? 1 : 0;
}

u8 mainGetNumberOfCameras(void) {
    return (u8)numberOfCameras;
}

u8 mainGetNumberOfPlayers(void) {
    s32 level_type = levelNGetType(gEngineDataVar_200);

    if ((level_type == 1) || (level_type == 2)) {
        return 0U;
    }
    if ((multiPlayerGame == 0U) && (racingInGame == 0U)) {
        return 1U;
    }
    return numberOfPlayers;
}

u8 mainGetPlayerCharacter(s32 player_idx) {
    const void *slots_raw = &gEngineStateVar_398;
    const JfgPlayerConfigSlot *slots = slots_raw;

    if ((numberOfPlayers >= 2U) && ((multiPlayerGame != 0U) || (racingInGame != 0U))) {
        return slots[player_idx & 3].character_id;
    }
    return (u8)gEngineDataVar_201;
}

void mainResetRegion(void) {
    JfgGameplayState *gp = jfgGetGameplay();
    const s8 *tribal_counts = tribaltable;
    s32 i;

    for (i = 0; i < 64; i++) {
        gp->tribal_saved[i] = 0U;
        gp->tribal_killed[i] = 0U;
    }
    gp->tribals_saved_count = 0U;
    gp->tribals_killed_count = 0U;
    gp->tribals_remaining_count = tribal_counts[gEngineDataVar_211];
    gp->region_half_530 = 0;
    gp->region_word_514 = 0;
    for (i = 0; i < 16; i++) {
        gp->region_counters_a[i] = 0U;
        gp->region_counters_b[i] = 0U;
        gp->region_shorts_c[i] = 0;
    }
    levelInitRegionFlags();
    if (gEngineDataVar_223 != 0) {
        levelGetRegionFlags();
    }
}

void mainToggleDebug(void) {
    const void *seq_raw = &gEngineDataVar_256;
    const u32 *cheat_seq = seq_raw;
    u16 pressed = joyGetPressed(0);

    if (pressed != 0U) {
        if ((u32)pressed == cheat_seq[gEngineDataVar_255]) {
            gEngineDataVar_255 += 1;
            if (cheat_seq[gEngineDataVar_255] == 0U) {
                gEngineDataVar_255 = 0;
                gEngineDataVar_230 ^= 1;
            }
        } else {
            gEngineDataVar_255 = 0;
        }
    }
}
