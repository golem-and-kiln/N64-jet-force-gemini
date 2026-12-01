/* Squadron patrol node transitions, romdef/object linking, and AI module initialization. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b07.h"

s32 ProcessNodeChange(s32 node_index) {
    u32 target_node = (u32)node_index & 0xFFU;
    JfgSquadronState *squad_state = gEngineStateVar_335;
    JfgSquadronParent *parent_obj = squad_state->parent_obj;
    JfgPatrolNode *patrol_nodes = PatrolNodes;
    JfgPatrolNode *target_patrol = &patrol_nodes[target_node];
    s16 prev_pair = squad_state->node_pair;
    u32 prev_node;
    u32 cur_node;
    Vec3f start_pos;
    f32 dist;

    if (((u32)prev_pair & 0xFFU) == target_node) {
        return 0;
    }

    squad_state->node_pair = (s16)((prev_pair << 8) | (s16)target_node);
    prev_node = (u32)(u16)squad_state->node_pair >> 8;
    cur_node = (u32)squad_state->node_pair & 0xFFU;

    if (target_patrol->node_type == 5) {
        if (patrol_nodes[prev_node].node_type == 5) {
            squad_state->behaviour = 0x20;
        } else {
            squad_state->behaviour = 0x1D;
        }
    }

    if ((prev_node & 0xFFU) != 0U) {
        JfgPatrolNode *cur_patrol = &patrol_nodes[cur_node];
        start_pos = cur_patrol->pos;
    } else {
        start_pos = parent_obj->pos;
    }

    squad_state->start_x = (s16)(s32)start_pos.x;
    squad_state->start_y = (s16)(s32)start_pos.y;
    squad_state->start_z = (s16)(s32)start_pos.z;

    squad_state->target_x = (s16)(s32)target_patrol->pos.x;
    squad_state->target_y = (s16)(s32)target_patrol->pos.y;
    squad_state->target_z = (s16)(s32)target_patrol->pos.z;

    dist = GetRange(start_pos.x, start_pos.y, start_pos.z,
                    target_patrol->pos.x, target_patrol->pos.y, target_patrol->pos.z);
    if (dist != 0.0f) {
        squad_state->lerp_t = 0.0f;
        squad_state->lerp_step = (f32)squad_state->speed / dist;
    } else {
        squad_state->lerp_t = 1.0f;
        squad_state->lerp_step = 0.0f;
    }

    if ((target_patrol->info.flags & 4U) != 0U) {
        squad_state->flags_28 |= 0x1000U;
        if ((target_patrol->node_type == 8) && (mathRnd(1, 100) < (s32)target_patrol->chance)) {
            squad_state->flags_28 &= 0xEFFFU;
        }
    } else {
        squad_state->flags_28 &= 0xEFFFU;
    }

    if ((squad_state->behaviour != 0x1D) && ((s32)squad_state->active_level >= 2)) {
        s16 diff_angle;
        s16 turn_steps;

        squad_state->heading = (s16)Arctanf(
            parent_obj->pos.x - target_patrol->pos.x,
            parent_obj->pos.z - target_patrol->pos.z);
        diff_angle = (s16)mathDiffAngle((s32)*gEngineStateVar_334, (s32)squad_state->heading);
        turn_steps = (s16)(diff_angle >> 9);
        if (turn_steps < 0) {
            turn_steps = (s16)(-turn_steps);
        }
        if (turn_steps <= 0) {
            turn_steps = 1;
        }
        squad_state->turn_steps = turn_steps;
        squad_state->behaviour = 0x15;
        squad_state->sub_flags_34 &= 0x03U;
        squadsBehaviour = 0x15;
    }

    return 1;
}

void boot_helper_15(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 romlist_ptrs_raw[2] = { 0, 0 };
    s32 romlist_sizes[2] = { 0, 0 };
    BytePtr *obj_list;
    s32 obj_idx;

    GetRomlistInfo(&romlist_ptrs_raw[1], &romlist_sizes[1], 1);
    GetRomlistInfo(&romlist_ptrs_raw[0], &romlist_sizes[0], 0);
    obj_list = objGetObjList(&start_idx, &end_idx);

    for (obj_idx = start_idx; obj_idx < end_idx; obj_idx++) {
        JfgSquadronObj *obj = jfgBytePtrToOpaque(obj_list[obj_idx]);
        JfgSquadronState *squad_state;
        u8 obj_id;
        s32 list_idx;

        if (obj->queued_for_removal != 0) {
            continue;
        }
        if (obj->obj_type != JFG_OBJ_TYPE_SQUADRON) {
            continue;
        }

        squad_state = obj->state_ptr;
        if (squad_state->subtype_2C == JFG_SQUAD_SUBTYPE_SKIP) {
            continue;
        }

        obj_id = levelGetObjectID((s32)squad_state->group_id);
        squad_state->flag_id_base = (s32)obj_id;
        squad_state->next_flag_id = (s32)obj_id;
        if (squad_state->door_id != 0) {
            doorRegisterOpener((s32)squad_state->door_id, 0x20);
        }

        for (list_idx = 0; list_idx < 2; list_idx++) {
            s32 rom_size = romlist_sizes[list_idx];
            JfgRomdefEntry *entry = jfgS32ToOpaque(romlist_ptrs_raw[list_idx]);
            s32 byte_offset = 0;

            while (byte_offset < rom_size) {
                u8 entry_size = entry->head.fields.entry_size;

                if ((objGetControlNo((s32)entry->head.fields.obj_def_id) == JFG_CTRL_SQUADDIE) &&
                    (squad_state->squad_id == entry->squad_id)) {
                    entry->flag_slot = (s8)squad_state->next_flag_id;
                    squad_state->next_flag_id += 1;
                }

                byte_offset += (s32)entry_size;
                entry = jfgRomdefNext(entry, entry_size);
            }
        }

        if ((s32)squad_state->count_63 >= (s32)squad_state->group_id) {
            squad_state->mode_30 = 7;
        }
    }
}

void squadsInitialiseAfterObjects(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list;
    JfgPatrolNode *patrol_nodes;
    s32 *path_clear;
    s8 *baddy_seen_ptr;
    s32 i;
    s32 squadron_count;

    if (runlinkIsModuleLoaded(JFG_MODULE_SQUADS) == 0) {
        mmFree();
        return;
    }

    boot_helper_15();
    obj_list = objGetObjList(&start_idx, &end_idx);
    gEngineStateVar_327 = 0;
    SquadsModuleFlags = 0x40;

    path_clear = &gEngineStateVar_336;
    for (i = 0x0F; i >= 0; i--) {
        *path_clear = 0;
        path_clear--;
    }
    TrapDanglingJump(path_clear, NULL, 0.0f);

    for (i = start_idx; i < end_idx; i++) {
        JfgSquadronObj *obj = jfgBytePtrToOpaque(obj_list[i]);

        if (obj->queued_for_removal != 0) {
            continue;
        }
        if (obj->obj_type == JFG_OBJ_TYPE_PATH_LINKER) {
            JfgPathLinkerState *linker = obj->state_ptr;
            s32 slot;

            TrapDanglingJump(obj, obj->link_3C, 0.0f);
            TrapDanglingJump(obj, NULL, 0.0f);

            for (slot = 3; slot >= 0; slot--) {
                s16 path_id = linker->path_ids[slot];

                if (path_id != -1) {
                    JfgAnimPathEntry *path_entry = squadsGetAnimPath(path_id);
                    JfgAnimPathNode *node = path_entry->head;
                    s32 step;

                    for (step = (s32)linker->node_steps[slot] - 1; step > 0; step--) {
                        node = node->next;
                    }
                    node->link_tag = linker->link_tag;
                }
            }
        }
    }

    patrol_nodes = PatrolNodes;
    for (i = 0; i < MaxPatrolNodes; i++) {
        patrol_nodes[i].reset_flag = 0;
    }

    gEngineStateVar_331 = 0;
    for (i = start_idx; i < end_idx; i++) {
        JfgSquadronObj *obj = jfgBytePtrToOpaque(obj_list[i]);

        if (obj->obj_type == JFG_OBJ_TYPE_SQUADRON) {
            gEngineStateVar_331 += 1;
        }
    }

    squadron_count = gEngineStateVar_331;
    if (squadron_count != 0) {
        s32 write_idx = 0;

        gEngineDataVar_307 = mmAlloc(squadron_count * 4, (s32)0xFFFF00FFU);
        for (i = start_idx; i < end_idx; i++) {
            JfgSquadronObj *obj = jfgBytePtrToOpaque(obj_list[i]);

            if (obj->obj_type == JFG_OBJ_TYPE_SQUADRON) {
                gEngineDataVar_307[write_idx] = obj_list[i];
                write_idx += 1;
            }
        }
    } else {
        gEngineDataVar_307 = NULL;
    }

    SquadsModuleFlags |= 8;
    baddy_seen_ptr = &gEngineStateVar_330;
    for (i = 0x35; i >= 0; i--) {
        *baddy_seen_ptr = 0;
        baddy_seen_ptr--;
    }

    for (i = squadron_count - 1; i >= 0; i--) {
        JfgSquadronObj *squadron = jfgBytePtrToOpaque(gEngineDataVar_307[i]);
        JfgSquadronState *squad_state = squadron->state_ptr;

        gEngineStateVar_334 = &squadron->head.rot_x;
        gEngineStateVar_335 = squad_state;
        CreateStaticInstance((s32)squad_state->subtype_2C);
    }

    SquadsModuleFlags &= ~8;

    for (i = squadron_count - 1; i >= 0; i--) {
        JfgSquadronObj *squadron = jfgBytePtrToOpaque(gEngineDataVar_307[i]);
        JfgSquadronState *squad_state = squadron->state_ptr;

        gEngineStateVar_334 = &squadron->head.rot_x;
        gEngineStateVar_335 = squad_state;
        TrapDanglingJump(NULL, &squadron->head.header_word, 0.0f);

        if ((squad_state->behavior_flags_1A & 0x0FU) == 6U) {
            /* Overlay trampoline resolves nearest patrol node from squadron position. */
            s32 node_res = TrapDanglingJump(squadron, NULL, 0.0f);

            if (node_res != 0) {
                JfgPatrolNode *node = &patrol_nodes[(u32)node_res & 0xFFU];

                if (((node->info.parts.flags_lo >> 6) != 0U) && (node != NULL)) {
                    s32 next_node;

                    squad_state->node_pair = (s16)node->info.parts.link_node;
                    next_node = TrapDanglingJump(squad_state, NULL, 0.0f) & 0xFF;
                    ProcessNodeChange(next_node);
                    squad_state->behaviour = 0x1F;
                }
            } else {
                squad_state->behavior_flags_1A = (u8)((squad_state->behavior_flags_1A & 0xF0U) | 2U);
            }
        }
    }

    if (gEngineStateVar_326 != 0) {
        DisactivatedSquaddies = mmAlloc(gEngineStateVar_326 * 4, (s32)0xFFFF00FFU);
        for (i = 0; i < gEngineStateVar_326; i++) {
            DisactivatedSquaddies[i] = NULL;
        }

        for (i = gEngineStateVar_326 - 1; i >= 0; i--) {
            JfgRomdefEntry *rom_entry = jfgBytePtrToOpaque(gEngineStateVar_328[i]);
            OpaquePtr squad_raw = GetSquadronFromIdentifier((s16)rom_entry->squad_id);
            JfgSquadronObj *squad_obj = squad_raw;
            JfgSquadronState *squad_state = squad_obj->state_ptr;

            gEngineStateVar_334 = &squad_obj->head.rot_x;
            gEngineStateVar_335 = squad_state;
            if ((squad_state->behavior_flags_1A >> 4) == 1) {
                AddToDisactivatedSquaddies(&rom_entry->head.header_word);
            } else {
                TrapDanglingJump(rom_entry, NULL, 0.0f);
            }
        }
    }

    mmFree();

    obj_list = objGetObjList(&start_idx, &end_idx);
    for (i = start_idx; i < end_idx; i++) {
        JfgSquadronObj *obj = jfgBytePtrToOpaque(obj_list[i]);
        JfgSquadronState *squad_state;
        s32 all_flags_set;
        s32 member_idx;

        if (obj->obj_type != JFG_OBJ_TYPE_SQUADRON) {
            continue;
        }

        squad_state = obj->state_ptr;
        gEngineStateVar_335 = squad_state;
        if (squad_state->door_id == 0) {
            continue;
        }

        all_flags_set = 1;
        for (member_idx = 0; member_idx < (s32)squad_state->group_id; member_idx++) {
            if (levelObjectFlagSet(squad_state->flag_id_base + member_idx) == 0) {
                all_flags_set = 0;
                break;
            }
        }

        if (all_flags_set != 0) {
            doorUnlock((s32)squad_state->door_id, 0);
            squad_state->flags_28 |= 8U;
        }
    }
}

void squadsInit(void) {
    BaddyDataArray = squadsEncodeTableAddr(piRomLoad(0x3EU));
}

void squadsPreInit(OpaquePtr romdef_list_raw, s32 romdef_size) {
    JfgRomdefEntry *cursor = romdef_list_raw;
    s32 offset = 0;

    PlayersDisguise = 0;
    GlobalStartOfRomdefList = romdef_list_raw;
    GlobalSizeOfRomdefList = romdef_size;

    while (offset < romdef_size) {
        s16 def_id = cursor->head.fields.obj_def_id;
        u8 step;

        if ((def_id == 0x61) || (def_id == 5) || (def_id == 0x4F)) {
            runlinkDownloadCode(JFG_MODULE_SQUADS);
            return;
        }

        step = cursor->head.fields.entry_size;
        offset += (s32)step;
        cursor = jfgRomdefNext(cursor, step);
    }
}
