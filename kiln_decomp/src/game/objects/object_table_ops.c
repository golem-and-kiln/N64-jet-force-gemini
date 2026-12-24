/* Object ROM list loading, player spawning, ROM definition removal, and object table lookups. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b08.h"

void objLoadObjList(s32 list_id, s32 slot_idx) {
    BytePtr alloc_buf = mmAlloc(JFG_ROMLIST_BUF_BYTES, JFG_ROMLIST_ALLOC_TAG);
    u32 *rom_table;
    s32 selected_id = list_id;
    s32 entry_count = 0;
    u32 start_offset;
    u32 section_size;

    jfgSetRomListAllocBuf(slot_idx, alloc_buf);
    jfgSetRomListDataPtr(slot_idx, alloc_buf + JFG_ROMLIST_HEADER_BYTES);
    jfgSetRomListSize(slot_idx, 0);
    jfgSetRomListId(slot_idx, list_id);

    rom_table = piRomLoad(JFG_ROMLIST_TABLE_FILE);
    while (rom_table[entry_count] != JFG_ROMLIST_END_SENTINEL) {
        entry_count++;
    }
    entry_count--;
    if (selected_id >= entry_count) {
        selected_id = 0;
    }

    start_offset = rom_table[selected_id];
    section_size = rom_table[selected_id + 1] - start_offset;
    jfgObjMmFree(rom_table);

    if (section_size != 0U) {
        OpaquePtr header_raw = alloc_buf;
        s32 *header_words = header_raw;
        s32 data_size;
        s32 offset = 0;

        jfgObjPiRomLoadSection(JFG_ROMLIST_DATA_FILE, alloc_buf, start_offset, (s32)section_size);
        jfgSetRomListDataPtr(slot_idx, jfgGetRomListAllocBuf(slot_idx) + JFG_ROMLIST_HEADER_BYTES);
        data_size = header_words[0];
        jfgSetRomListSize(slot_idx, data_size);
        gEngineStateVar_90 = slot_idx;

        if (jfgIsSquadsRomListSlot(slot_idx) != 0) {
            squadsPreInit(jfgGetRomListDataPtr(slot_idx), data_size);
        }

        while (offset < jfgGetRomListSize(slot_idx)) {
            BytePtr cur_ptr = jfgGetRomListDataPtr(slot_idx);
            OpaquePtr entry_raw = cur_ptr;
            JfgRomDefEntry *entry = entry_raw;
            u8 entry_size;

            if (objects_helper_1(entry->type_id) != 0) {
                squadsRememberRomdef(entry_raw);
            } else if (entry->type_id == JFG_MULTI_PICKUP_OBJ_TYPE) {
                frontSetupMultiPickup(entry_raw);
            } else {
                objSetupObject(entry_raw, 1);
            }

            cur_ptr = jfgGetRomListDataPtr(slot_idx);
            entry_raw = cur_ptr;
            entry = entry_raw;
            entry_size = entry->entry_size;
            offset += entry_size;
            jfgSetRomListDataPtr(slot_idx, cur_ptr + entry_size);
        }

        jfgSetRomListDataPtr(slot_idx, jfgGetRomListAllocBuf(slot_idx) + JFG_ROMLIST_HEADER_BYTES);
        if (gEngineStateVar_69 == 0) {
            objDoFrees();
        }
        gEngineStateVar_69 = 1;
    }
}

void objSetupPlayers(s32 start_entrance) {
    OpaquePtr level_raw = levelGetLevel();
    Wave4bObjectsJfgLevelHeader *level = level_raw;
    BytePtr game_bytes;
    s32 num_players;
    OpaquePtr spawn_anchor_obj = NULL;
    JfgPlayerSetupDesc player_setups[JFG_PLAYER_MAX_COUNT];
    s32 player_i;
    s32 obj_i;

    gEngineStateVar_70 = 0;
    gEngineStateVar_92 = 0;
    game_bytes = mainGetGame();
    num_players = mainGetNumberOfPlayers();
    gEngineStateVar_93 = NULL;

    if ((multiPlayerGame != 0) && (multiGameType == JFG_MULTIGAME_BATTLE_6)) {
        jfgTrapSetupMultiMode6(num_players);
        return;
    }

    if ((level->level_type == JFG_LEVEL_TYPE_NONE_1) ||
        (level->level_type == JFG_LEVEL_TYPE_NONE_2) ||
        (num_players <= 0)) {
        return;
    }

    for (player_i = 0; player_i < num_players; player_i++) {
        u8 char_flags = mainGetPlayerCharacter(player_i);
        OpaquePtr game_char_raw = mainGetGameCharacter(player_i, char_flags);
        Wave4bObjectsJfgGameCharData *game_char = game_char_raw;
        u32 armor_tier;
        const s16 *char_table;
        s32 char_slot;

        if ((multiPlayerGame == 0) && (mainGetGameFlag(JFG_GAME_FLAG_ALT_COSTUME) != 0)) {
            char_flags |= JFG_CHAR_ALT_BIT;
        }

        armor_tier = game_char->flags_04 & JFG_ARMOR_TIER_MASK;
        char_table = jfgGetPlayerArmorCharTable((armor_tier < JFG_ARMOR_TABLE_COUNT) ? (s32)armor_tier : 0);
        char_slot = char_flags & JFG_CHAR_SLOT_MASK;
        player_setups[player_i].type_id = char_table[char_slot];

        if ((multiPlayerGame != 0) && (multiGameType == JFG_MULTIGAME_RACE)) {
            s32 race_offset = (raceGameSingleScreen == 0) ? 0 : JFG_PLAYER_MAX_COUNT;
            player_setups[player_i].type_id = jfgGetRaceCharObjType(player_i + race_offset);
        } else if (racingInGame != 0) {
            if (raceGameSingleScreen == 0) {
                player_setups[player_i].type_id =
                    jfgGetRaceCharObjType((racingCharacter + player_i) & JFG_CHAR_MODE_MASK);
            } else if (player_i == 0) {
                player_setups[player_i].type_id =
                    jfgGetRaceCharObjType((racingCharacter & 1) + JFG_PLAYER_MAX_COUNT);
            } else {
                player_setups[player_i].type_id = jfgGetRaceCharObjType(6);
            }
        } else if ((multiPlayerGame != 0) && (num_players >= 3) && (armor_tier == 0U)) {
            player_setups[player_i].type_id = jfgGetMultiCharObjType(char_slot);
        }

        player_setups[player_i].player_idx = (s8)player_i;
        player_setups[player_i].entry_size = JFG_PLAYER_SETUP_DESC_SIZE;
        player_setups[player_i].pos_x = 0;
        player_setups[player_i].pos_y = 0;
        player_setups[player_i].pos_z = 0;
        player_setups[player_i].spawn_yaw_0A = 0;
        player_setups[player_i].spawn_param_0C = 0;
        player_setups[player_i].rot_y = 0;
        player_setups[player_i].char_flags = char_flags;
    }

    for (obj_i = 0; obj_i < gEngineStateVar_73; obj_i++) {
        OpaquePtr obj_raw = ObjList[obj_i];
        Wave4bObjectsJfgTableObject *obj = obj_raw;

        if ((obj->obj_type == JFG_PLAYER_SPAWN_OBJ_TYPE) &&
            (start_entrance == obj->spawn_entrance) &&
            (obj->spawn_player_idx < num_players)) {
            JfgRomDefEntry *romdef = obj->romdef;
            s32 spawn_idx = obj->spawn_player_idx;

            player_setups[spawn_idx].pos_x = romdef->pos_x;
            player_setups[spawn_idx].pos_y = romdef->pos_y;
            player_setups[spawn_idx].pos_z = romdef->pos_z;
            player_setups[spawn_idx].rot_y = obj->rot_x;
        }
    }

    for (obj_i = 0; obj_i < gEngineStateVar_73; obj_i++) {
        OpaquePtr obj_raw = ObjList[obj_i];
        Wave4bObjectsJfgTableObject *obj = obj_raw;

        if (obj->obj_type == JFG_PLAYER_ANCHOR_OBJ_TYPE) {
            JfgRomDefEntry *romdef = obj->romdef;

            spawn_anchor_obj = obj_raw;
            player_setups[0].pos_x = romdef->pos_x;
            player_setups[0].pos_y = romdef->pos_y;
            player_setups[0].pos_z = romdef->pos_z;
            player_setups[0].rot_y = romdef->rot_y;
        }
    }

    controlGetPlayerSetup(
        &player_setups[0].pos_x,
        &player_setups[0].pos_y,
        &player_setups[0].pos_z,
        &player_setups[0].rot_y
    );

    for (player_i = 0; player_i < num_players; player_i++) {
        OpaquePtr setup_raw = &player_setups[player_i];
        OpaquePtr player_raw = objSetupObject(setup_raw, 1);
        Wave4bObjectsJfgTableObject *player_obj = player_raw;

        playerlist[player_i] = player_raw;
        if (player_obj != NULL) {
            player_obj->romdef = NULL;
            if ((num_players == 1) &&
                ((player_setups[0].char_flags & JFG_CHAR_MODE_MASK) != JFG_CHAR_MODE_MASK)) {
                game_bytes[0] = (u8)player_obj->player_state->char_id;
                if (mainGetGameFlag(JFG_GAME_FLAG_COMPANION_FLOYD) != 0) {
                    JfgFloydSetupDesc floyd_desc;
                    OpaquePtr floyd_desc_raw = &floyd_desc;
                    OpaquePtr floyd_raw;
                    Wave4bObjectsJfgTableObject *floyd_obj;

                    floyd_desc.type_id = JFG_PLAYER_FLOYD_OBJ_TYPE;
                    floyd_desc.entry_size = JFG_PLAYER_FLOYD_DESC_SIZE;
                    floyd_desc.setup_flags_03 = 0;
                    floyd_desc.pos_x = 0;
                    floyd_desc.pos_y = 0;
                    floyd_desc.pos_z = 0;
                    floyd_desc.reserved_0A = 0;
                    floyd_desc.parent_player = player_raw;

                    floyd_raw = objSetupObject(floyd_desc_raw, 1);
                    floyd_obj = floyd_raw;
                    player_obj->player_state->floyd_obj = floyd_raw;
                    if (floyd_obj != NULL) {
                        floyd_obj->romdef = NULL;
                    }
                    gEngineStateVar_93 = player_obj->player_state->floyd_obj;
                }
            }
            player_obj->player_state->anchor_obj = spawn_anchor_obj;
        }
    }

    gEngineStateVar_92 = num_players;

    for (obj_i = 0; obj_i < gEngineStateVar_73; obj_i++) {
        OpaquePtr obj_raw = ObjList[obj_i];
        Wave4bObjectsJfgTableObject *obj = obj_raw;

        if (obj->obj_type == JFG_PLAYER_AUX_SCAN_OBJ_TYPE) {
            s32 *saved_temp_buf = objTempBuf;

            objTempBufSize = JFG_PLAYER_TEMP_BUF_LARGE;
            objTempBuf = mmAlloc(JFG_PLAYER_TEMP_BUF_LARGE, JFG_ROMLIST_ALLOC_TAG);
            TrapDanglingJump(obj_raw, NULL, 0.0f);
            jfgObjMmFree(objTempBuf);
            objTempBufSize = JFG_PLAYER_TEMP_BUF_DEFAULT;
            objTempBuf = saved_temp_buf;
        }
    }

    if (((multiPlayerGame != 0) && (multiGameType == JFG_MULTIGAME_RACE)) || (racingInGame != 0)) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
}

s32 objects_helper_2(s32 obj_type, s32 romdef_flag) {
    s32 slot_idx;

    for (slot_idx = JFG_ROMLIST_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
        BytePtr cur_ptr = jfgGetRomListDataPtr(slot_idx);
        BytePtr end_ptr = cur_ptr + jfgGetRomListSize(slot_idx);

        while (cur_ptr < end_ptr) {
            OpaquePtr entry_raw = cur_ptr;
            JfgRomDefEntry *entry = entry_raw;

            if ((obj_type == entry->type_id) && (romdef_flag == entry->spawn_variant_11)) {
                objDeleteRomDef(cur_ptr);
                end_ptr = jfgGetRomListDataPtr(slot_idx) + jfgGetRomListSize(slot_idx);
            } else {
                cur_ptr += entry->entry_size;
            }
        }
    }

    return 0;
}

void objDeleteRomDef(BytePtr romdef) {
    OpaquePtr entry_raw = romdef;
    JfgRomDefEntry *entry = entry_raw;
    u8 entry_size = entry->entry_size;
    BytePtr data0 = jfgGetRomListDataPtr(0);
    BytePtr end0 = data0 + jfgGetRomListSize(0);
    BytePtr data1 = jfgGetRomListDataPtr(1);
    BytePtr end1 = data1 + jfgGetRomListSize(1);
    s32 slot_idx = 0;
    BytePtr slot_end;
    BytePtr next_entry;
    s32 i;

    if ((romdef >= data0) && (romdef < end0)) {
        slot_idx = 0;
    } else if ((romdef >= data1) && (romdef < end1)) {
        slot_idx = 1;
    }

    slot_end = (slot_idx == 0) ? end0 : end1;
    next_entry = romdef + entry_size;
    if (next_entry < slot_end) {
        memmove(romdef, next_entry, (size_t)(slot_end - next_entry));
    }

    jfgSetRomListSize(slot_idx, jfgGetRomListSize(slot_idx) - entry_size);

    for (i = 0; i < gEngineStateVar_73; i++) {
        OpaquePtr obj_raw = ObjList[i];
        Wave4bObjectsJfgTableObject *obj = obj_raw;

        if (obj != NULL) {
            OpaquePtr def_raw = obj->romdef;
            BytePtr def_bytes = def_raw;

            if (def_bytes != NULL) {
                if ((romdef < def_bytes) && (def_bytes < slot_end)) {
                    OpaquePtr shifted_raw = def_bytes - entry_size;
                    obj->romdef = shifted_raw;
                } else if (romdef == def_bytes) {
                    obj->romdef = NULL;
                }
            }
        }
    }
}

s32 *objGetObject(s32 obj_index) {
    if ((obj_index < 0) || (obj_index >= gEngineStateVar_73)) {
        return NULL;
    }
    return jfgObjListEntryAsS32Ptr(ObjList[obj_index]);
}

BytePtr *objGetObjList(s32 *out_start, s32 *out_count) {
    *out_start = gEngineStateVar_74;
    *out_count = gEngineStateVar_73;
    return ObjList;
}

s16 objGetControlNo(s32 obj_id) {
    JfgObjControlRomHeader rom_hdr;
    s16 rom_idx = jfgGetObjIndexEntry(obj_id);
    u32 rom_offset = jfgGetRomTabEntry(rom_idx);

    jfgObjPiRomLoadSection(JFG_OBJ_DEF_TABLE_FILE, &rom_hdr, rom_offset, JFG_OBJ_DEF_LOAD_BYTES);
    return rom_hdr.control_no;
}
