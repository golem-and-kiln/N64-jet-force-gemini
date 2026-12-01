/* Game progress flags, tribal rescue/kill tracking, pause state, reset polling, and save-slot command flags. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b08.h"

s32 mainGetGameFlagGamePtr(OpaquePtr gameplay_raw, s32 flag_id) {
    const JfgGameplayState *gp = gameplay_raw;

    if ((flag_id >= 0) && (flag_id < 0x480)) {
        if ((gp->game_flags[flag_id >> 3] & (u8)(1U << (flag_id & 7))) != 0U) {
            return 1;
        }
    }
    return 0;
}

s32 mainGetGameFlag(s32 flag_id) {
    return mainGetGameFlagGamePtr(jfgGetGameplay(), flag_id);
}

void mainSetGameFlag(s32 flag_id, s32 value) {
    JfgGameplayState *gp = jfgGetGameplay();
    u8 bit_mask;

    if (((flag_id == 0x5B) || (flag_id == 0x5A)) && (gEngineDataVar_240 == 0)) {
        value = 1;
    }
    if ((flag_id < 0) || (flag_id >= 0x480)) {
        return;
    }

    bit_mask = (u8)(1U << (flag_id & 7));
    if (value != 0) {
        gp->game_flags[flag_id >> 3] |= bit_mask;
    } else {
        gp->game_flags[flag_id >> 3] &= (u8)(~bit_mask);
    }

    if (value != 0) {
        void *global_flags_raw = &globalflags;
        JfgGlobalFlagsBlock *gf = global_flags_raw;
        JfgGlobalFlagsBlock prev_flags;
        s32 i;

        for (i = 0; i < 32; i++) {
            prev_flags.words[i] = gf->words[i];
        }

        if ((flag_id >= 0) && (flag_id < 0x14)) {
            if (flag_id < 4) {
                gf->fields.unlock_bits_79 |= (u8)(1U << flag_id);
            }
            gf->fields.unlock_bits_64 |= (u32)(1U << flag_id);
        } else if ((flag_id >= 0x42) && (flag_id < 0x47)) {
            gf->fields.unlock_bits_6A |= (u8)(1U << (flag_id - 0x42));
        } else if ((flag_id >= 0x49) && (flag_id < 0x4D)) {
            gf->fields.unlock_bits_6B |= (u8)(1U << (flag_id - 0x49));
        } else if ((flag_id >= 0x52) && (flag_id < 0x58)) {
            gf->fields.unlock_bits_68 |= (u16)(1U << (flag_id - 0x52));
        } else if (flag_id == 0x5F) {
            gf->fields.unlock_bits_79 |= 0x40U;
            gf->fields.unlock_bits_64 |= 0x70U;
        } else if (flag_id == 0x5D) {
            gf->fields.unlock_bits_79 |= 0x80U;
        }

        for (i = 0; i < 32; i++) {
            if (gf->words[i] != prev_flags.words[i]) {
                mainSaveGlobalFlags();
                break;
            }
        }
    }
}

void mainSetTribalStatus(s32 tribal_idx, s32 status) {
    const void *level_raw = levelGetLevel();
    const JfgLevelDesc *level = level_raw;
    JfgGameplayState *gp = jfgGetGameplay();
    u8 slot = level->region_slot;
    u16 mask = (u16)(1U << (tribal_idx & 0xF));

    if (((gp->tribal_saved[slot] & mask) == 0U) && ((gp->tribal_killed[slot] & mask) == 0U)) {
        if (status == 1) {
            gp->tribal_saved[slot] |= mask;
            gp->tribals_saved_count += 1U;
            gp->tribals_remaining_count -= 1;
        } else if (status == 2) {
            gp->tribal_killed[slot] |= mask;
            gp->tribals_killed_count += 1U;
            gp->tribals_remaining_count -= 1;
        }
    }
}

s32 mainGetTribalStatus(s32 tribal_idx) {
    const void *level_raw = levelGetLevel();
    const JfgLevelDesc *level = level_raw;
    const JfgGameplayState *gp = jfgGetGameplay();
    u8 slot = level->region_slot;
    u16 mask = (u16)(1U << (tribal_idx & 0xF));

    if ((gp->tribal_saved[slot] & mask) != 0U) {
        return 1;
    }
    if ((gp->tribal_killed[slot] & mask) != 0U) {
        return 2;
    }
    return 0;
}

void mainSetLevelWorld(s32 player_idx, s8 world_id, s8 level_id) {
    JfgGameplayState *gp = jfgGetGameplay();

    if (world_id >= 0) {
        JfgCharacterProgress *prog = &gp->characters[player_idx & 3];

        gp->current_world = world_id;
        prog->state_04 = (u16)(((s32)world_id << 5) | (prog->state_04 & 0x1FU));
        prog->level_id = level_id;
    }
    gp->current_level = level_id;
}

s8 mainGetPauseMode(void) {
    return gEngineStateVar_267;
}

void mainSetPauseMode(s8 pause_mode) {
    gEngineStateVar_267 = pause_mode;
    if (gEngineStateVar_267 == 0) {
        if (runlinkIsModuleLoaded(0x13) != 0) {
            runlinkFreeCode(0x13);
        }
        amSetMuteMode(0);
        return;
    }
    amSetMuteMode(1);
}

s32 mainResetPressed(void) {
    if (resetPressed == 0) {
        resetPressed = ((osRecvMesg(&resetMsgQueue, NULL, 0) + 1) != 0) ? 1 : 0;
    }
    return resetPressed;
}

s16 mainGetCurrentLevel(void) {
    return gEngineDataVar_200;
}

void mainLoadGame(s32 slot) {
    u32 flags = (u32)load_save_flags & ~7U;

    load_save_flags = (s32)(flags | 0x80000000U | ((u32)slot & 7U));
}

void mainLoadAllGames(s32 array_ptr) {
    gEngineStateVar_271 = array_ptr;
    load_save_flags |= 0x08000000;
}

s32 mainGetGameArrayPtr(void) {
    return gEngineStateVar_271;
}

void mainSaveGame(s32 slot) {
    u32 flags = (u32)load_save_flags & ~0x38U;

    load_save_flags = (s32)(flags | 0x40000000U | (((u32)slot & 7U) << 3));
}

void mainSaveGame2(s32 slot) {
    if (gEngineStateVar_268 == 0) {
        u32 flags = (u32)load_save_flags & ~0x38U;

        load_save_flags = (s32)(flags | 0x40000000U | (((u32)slot & 7U) << 3));
    }
}

void mainDeleteGame(s32 slot) {
    load_save_flags = (s32)((((u32)slot & 7U) << 6) | 0x20000000U);
}

void mainResetSaveGames(void) {
    load_save_flags = 0x10000000;
}

void mainEraseFlashRom(void) {
    load_save_flags = 0x01000000;
}
