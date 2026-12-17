/* Save game initialization, character weapon/collectible state, and multiplayer player setup. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b09.h"

void mainTitlePageInit(void) {
    const void *entries_raw = &gEngineDataVar_254;
    const JfgTitleLevelEntry *entries = entries_raw;
    s32 i = 0;

    gEngineStateVar_268 = 1;
    gEngineStateVar_269 = 1;
    while (((u32)entries[i].flag_mask & (u32)gEngineStateVar_433) != (u32)entries[i].flag_mask) {
        i++;
    }
    mainChangeLevel((s32)entries[i].level_id, 0, 0, 3, 1, 0);
}

void mainFrontInit(s32 entry_point, s32 level_id, s32 unused_arg) {
    (void)unused_arg;
    gEngineStateVar_268 = 1;
    gEngineStateVar_269 = 1;
    if (gEngineStateVar_266 == 0) {
        gEngineStateVar_266 = 1;
    }
    mainChangeLevel((s32)(s16)level_id, (s32)gEngineDataVar_209, 0, entry_point, 1, 0);
}

void mainStartGame(void) {
    OpaquePtr save_raw = jfgU32ToOpaque(gameplay);
    JfgSaveGame *save = save_raw;
    u32 char_idx = (u32)save->current_char_idx & 3U;

    save->current_level_id = (u8)(save->chars[char_idx].level_packed_04 >> 5);
    save->current_world_id = levelGetWorld((s32)save->current_level_id);
}

void mainSetDefaultGame(OpaquePtr save_raw) {
    JfgSaveGame *save = save_raw;
    const s16 *start_levels = &gEngineDataVar_239;
    s32 i;

    save->current_char_idx = 0U;
    for (i = 0; i < 0x40; i++) {
        save->array_5C[i] = 0;
        save->array_DC[i] = 0;
    }
    for (i = 0; i < 0x28; i++) {
        save->entries_334[i].entry_byte_00 = 0;
        save->entries_334[i].entry_byte_01 = 0;
        save->entries_334[i].entry_flags_04 = 0;
        save->entries_334[i].entry_half_02 = 0;
    }

    save->save_flag_04 = 0;
    save->save_flag_05 = 0;
    save->save_val_06 = 0x32;
    save->save_stat_530 = 0;
    save->timer_514 = 0;
    save->timer_518 = 0;

    for (i = 0; i < JFG_SAVE_MAX_WEAPONS; i++) {
        save->weapon_shots[i] = 0U;
        save->weapon_hits[i] = 0U;
        save->weapon_kills[i] = 0U;
    }
    for (i = 0; i < 0x20; i++) {
        save->array_08[i] = 0;
    }
    for (i = 0; i < 0x08; i++) {
        save->array_28[i] = 0;
    }
    for (i = 0; i < 0x2C; i++) {
        save->array_30[i] = 0;
    }

    mainSetGameFlag(1, 1);

    for (i = 0; i < JFG_SAVE_MAX_CHARS; i++) {
        OpaquePtr ch_raw = &save->chars[i];

        mainSetDefaultCharacter(ch_raw, start_levels[i]);
    }

    save->chars[0].unlocked_worlds = 0;
    save->chars[1].unlocked_worlds = 0x400;
    save->chars[2].unlocked_worlds = 0;
    save->quick_weapons[0] = 0;
    save->quick_weapons[1] = 0;
    save->quick_weapons[2] = 0;
    save->quick_weapons[3] = 0;
}

void mainIncreaseWeaponKills(s32 weapon_id) {
    if ((weapon_id >= 0) && (weapon_id < JFG_SAVE_MAX_WEAPONS)) {
        OpaquePtr save_raw = jfgU32ToOpaque(gameplay);
        JfgSaveGame *save = save_raw;

        if (save->weapon_kills[weapon_id] < 0xFFFFU) {
            save->weapon_kills[weapon_id] += 1U;
        }
    }
}

void mainIncreaseWeaponShots(s32 weapon_id) {
    if ((weapon_id >= 0) && (weapon_id < JFG_SAVE_MAX_WEAPONS)) {
        OpaquePtr save_raw = jfgU32ToOpaque(gameplay);
        JfgSaveGame *save = save_raw;

        if (save->weapon_shots[weapon_id] < 0xFFFFFFFFU) {
            save->weapon_shots[weapon_id] += 1U;
        }
    }
}

void mainIncreaseWeaponHits(s32 weapon_id) {
    if ((weapon_id >= 0) && (weapon_id < JFG_SAVE_MAX_WEAPONS)) {
        OpaquePtr save_raw = jfgU32ToOpaque(gameplay);
        JfgSaveGame *save = save_raw;

        if (save->weapon_hits[weapon_id] < 0xFFFFFFFFU) {
            save->weapon_hits[weapon_id] += 1U;
        }
    }
}

void mainInitMultiPlayer(void) {
    OpaquePtr chars_raw = &multiCharacter;
    JfgSaveCharacter *chars = chars_raw;
    u8 *char_types = &multiCharacterType;
    s32 i;

    for (i = 0; i < JFG_MULTI_MAX_PLAYERS; i++) {
        OpaquePtr ch_raw = &chars[i];

        mainSetDefaultCharacter(ch_raw, 0);
        char_types[i] = 0U;
    }
}

void mainInitMultiPlayerPoints(void) {
    OpaquePtr players_raw = &multiPlayer;
    JfgMultiPlayer *players = players_raw;
    s32 player_idx;
    s32 point_idx;

    for (player_idx = 0; player_idx < JFG_MULTI_MAX_PLAYERS; player_idx++) {
        for (point_idx = 0; point_idx < JFG_MULTI_POINTS_COUNT; point_idx++) {
            players[player_idx].points[point_idx] = 0;
        }
    }
}

void mainRefreshMultiPlayer(void) {
    OpaquePtr players_raw = &multiPlayer;
    OpaquePtr chars_raw = &multiCharacter;
    JfgMultiPlayer *players = players_raw;
    const JfgSaveCharacter *chars = chars_raw;
    const u8 *char_types = &multiCharacterType;
    s32 i;

    for (i = 0; i < JFG_MULTI_MAX_PLAYERS; i++) {
        players[i].kills_p1 = 0;
        players[i].deaths_p1 = 0;
        players[i].kills_p2 = 0;
        players[i].deaths_p2 = 0;
        players[i].kills_p3 = 0;
        players[i].deaths_p3 = 0;
        players[i].kills_p0 = 0;
        players[i].deaths_p0 = 0;
        players[i].score = 0;
        players[i].player_index = (s8)i;
        players[i].time_score = 0;
        players[i].status_flag_15 = 0;
        players[i].lives = multiGameLife;
        players[i].character_type = char_types[i];
        players[i].char_state = chars[i];
    }
}

void mainSetDefaultCharacter(BytePtr ch_raw, s16 level_id) {
    OpaquePtr ch_opaque = ch_raw;
    JfgSaveCharacter *ch = ch_opaque;
    u16 packed_level = (u16)((u32)(s32)level_id << 5);
    OpaquePtr def_weapon_raw;
    const JfgWeaponDef *def_weapon;
    s32 i;

    ch->health = 0x2200;
    ch->level_packed_04 = packed_level | (ch->level_packed_04 & 0x1FU);
    ch->capacity_tier = 6;
    ch->level_packed_74 = packed_level | (ch->level_packed_74 & 0x1FU);
    ch->level_packed_04 &= 0xFFE0U;

    for (i = 0; i < JFG_SAVE_MAX_WEAPONS; i++) {
        OpaquePtr wdef_raw = controlGetWeaponDef(i);
        const JfgWeaponDef *wdef = wdef_raw;

        ch->weapon_ammo[i] = 0;
        ch->weapon_max_ammo[i] = wdef->max_ammo;
        ch->weapon_flags[i] = wdef->default_flag;
    }

    def_weapon_raw = controlGetWeaponDef(0);
    def_weapon = def_weapon_raw;
    ch->weapon_count = 1;
    ch->current_weapon = 0;
    ch->weapon_mask = 1U;
    ch->head_rot_x = 0;
    ch->head_rot_y = 0;
    ch->head_rot_z = 0;
    ch->aim_angle_12 = 0;
    ch->weapon_ammo[0] = def_weapon->default_ammo;

    for (i = 0; i < 8; i++) {
        ch->collected_bits[i] = 0U;
    }

    ch->char_stat_06 = 0;
    ch->char_stat_08 = 0;
    ch->level_packed_74 &= 0xFFE0U;
}

OpaquePtr mainGetGame(void) {
    return jfgU32ToOpaque(gameplay);
}

OpaquePtr mainGetGameCharacter(s32 player_idx, s32 character_idx) {
    if ((multiPlayerGame != 0U) && (numberOfPlayers >= 2U)) {
        OpaquePtr players_raw = &multiPlayer;
        JfgMultiPlayer *players = players_raw;

        if ((player_idx < 0) || (player_idx >= (s32)numberOfPlayers)) {
            player_idx = 0;
        }
        return &players[player_idx].char_state;
    } else {
        OpaquePtr save_raw = jfgU32ToOpaque(gameplay);
        JfgSaveGame *save = save_raw;

        return &save->chars[(u32)character_idx & 3U];
    }
}

void mainPlayerCollected(s32 character_idx, s32 item_id) {
    /* TODO: game_api.h omits player_idx ($a0) on mainPlayerCollected; passes (0, 0) to mainGetGameCharacter. */
    OpaquePtr ch_raw = mainGetGameCharacter(0, 0);
    JfgSaveCharacter *ch = ch_raw;

    if (ch != NULL) {
        ch->collected_bits[item_id >> 3] |= (u8)(0x80U >> ((u32)item_id & 7U));
        gEngineDataVar_229 |= (s32)(1U << ((u32)character_idx & 3U));
    }
}

void mainPlayerDropped(s32 character_idx, s32 item_id) {
    /* TODO: game_api.h omits player_idx ($a0) on mainPlayerDropped; passes (0, 0) to mainGetGameCharacter. */
    OpaquePtr ch_raw = mainGetGameCharacter(0, 0);
    JfgSaveCharacter *ch = ch_raw;

    if (ch != NULL) {
        ch->collected_bits[item_id >> 3] &= (u8)~(0x80U >> ((u32)item_id & 7U));
        gEngineDataVar_229 |= (s32)(1U << ((u32)character_idx & 3U));
    }
}

s32 mainPlayerHas(s32 item_id) {
    /* TODO: game_api.h omits player_idx ($a0) and character_idx ($a1) on mainPlayerHas. */
    OpaquePtr ch_raw = mainGetGameCharacter(0, 0);
    const JfgSaveCharacter *ch = ch_raw;

    if (ch != NULL) {
        if ((ch->collected_bits[item_id >> 3] & (0x80U >> ((u32)item_id & 7U))) != 0U) {
            return 1;
        }
    }
    return 0;
}

s32 mainAnyoneHas(s32 item_id) {
    /* TODO: game_api.h truncates mainPlayerHas to 1 arg; binary checks characters 0, 1, 2 for item_id. */
    if (mainPlayerHas(item_id) != 0) {
        return 1;
    }
    return 0;
}

s32 mainPlayerHasWeapon(s32 weapon_id) {
    /* TODO: game_api.h omits player_idx ($a0) and character_idx ($a1) on mainPlayerHasWeapon. */
    OpaquePtr ch_raw = mainGetGameCharacter(0, 0);
    const JfgSaveCharacter *ch = ch_raw;

    if (ch != NULL) {
        if (((u32)ch->weapon_mask & (1U << ((u32)weapon_id & 31U))) != 0U) {
            return 1;
        }
    }
    return 0;
}
