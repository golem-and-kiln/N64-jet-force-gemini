/* Jet Force Gemini AI subsystem: patrol region initialization, object attachment, squaddie collision filtering, and event list management. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b27.h"

static s32 jfgIsAttachableObjectModel(s16 model_id) {
    switch (model_id) {
        case JFG_B27_MODEL_ATTACH_004A:
        case JFG_B27_MODEL_ATTACH_0085:
        case JFG_B27_MODEL_ATTACH_0086:
        case JFG_B27_MODEL_ATTACH_0087:
        case JFG_B27_MODEL_ATTACH_00A8:
        case JFG_B27_MODEL_ATTACH_00AE:
        case JFG_B27_MODEL_ATTACH_0135:
        case JFG_B27_MODEL_ATTACH_0168:
        case JFG_B27_MODEL_ATTACH_016F:
        case JFG_B27_MODEL_ATTACH_0171:
        case JFG_B27_MODEL_ATTACH_01A8:
        case JFG_B27_MODEL_ATTACH_01E3:
        case JFG_B27_MODEL_ATTACH_01E4:
        case JFG_B27_MODEL_ATTACH_023A:
        case JFG_B27_MODEL_ATTACH_02C3:
            return 1;
        default:
            return 0;
    }
}

OpaquePtr GetAttachObject(f32 x, f32 y, f32 z) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    JfgB27Actor **obj_list = jfgB27GetObjList(&start_idx, &end_idx);
    JfgB27Actor *best_obj = NULL;
    u32 best_dist_sq = 0xFFFFFFFFU;
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgB27Actor *obj = obj_list[idx];
        f32 dist_sq_f;
        u32 dist_sq;

        if (obj->queued_for_removal_A0 != 0U) {
            continue;
        }
        if (jfgIsAttachableObjectModel(obj->model_id) == 0) {
            continue;
        }

        dist_sq_f = GetRangeSquared(x, y, z, obj->pos.x, obj->pos.y, obj->pos.z);
        dist_sq = jfgB27F32ToSaturatedU32(dist_sq_f);
        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            best_obj = obj;
        }
    }

    return best_obj;
}

void BindRegionsToObjects(void) {
    s32 region_count = gMod003_squadstidyeventlist_bss_2;
    JfgB27Region *regions = jfgB27GetRegionsBase();
    s32 idx;

    for (idx = 1; idx < region_count; idx++) {
        JfgB27Region *region = &regions[idx];

        if ((region->flags & JFG_B27_REGION_FLAG_ATTACHED) != 0) {
            OpaquePtr attached = GetAttachObject(
                (f32)region->attach.attach_pos.attach_x,
                (f32)region->attach.attach_pos.attach_y,
                (f32)region->attach.attach_pos.attach_z
            );
            jfgB27SetRegionAttachedObj(region, attached);
        } else {
            jfgB27SetRegionAttachedObj(region, NULL);
        }
    }
}

void squadsInitAIArrays(OpaquePtr romdef_list_raw, s32 romdef_size) {
    JfgB27Region *regions;
    JfgB27RegionVertex *vertices_pool;
    s32 region_count;
    s32 offset;
    s32 idx;
    s32 vertex_cursor;

    MaxPatrolNodes = 0;
    gMod003_squadstidyeventlist_bss_1 = 0;
    gMod003_squadstidyeventlist_bss_2 = 0;
    jfgB27ClearBss6Byte();

    for (offset = 0; offset < romdef_size;) {
        JfgB27RomdefItemHeader *item = jfgB27RomdefItemAt(romdef_list_raw, offset);

        if (item->type == JFG_B27_ROMDEF_PATROL_NODE) {
            PatrolPathsInit(romdef_list_raw, romdef_size);
            break;
        }
        offset += (s32)item->size;
    }

    for (offset = 0; offset < romdef_size;) {
        JfgB27RomdefItemHeader *item = jfgB27RomdefItemAt(romdef_list_raw, offset);

        if (item->type == JFG_B27_ROMDEF_REGION_VERTEX) {
            JfgB27RomdefRegionVertex *vert_item = jfgB27RomdefAsVertex(item);
            s32 needed_regions = (s32)vert_item->region_idx + 1;

            gMod003_squadstidyeventlist_bss_1 += 1;
            if (gMod003_squadstidyeventlist_bss_2 < needed_regions) {
                gMod003_squadstidyeventlist_bss_2 = needed_regions;
            }
        }
        offset += (s32)item->size;
    }

    region_count = gMod003_squadstidyeventlist_bss_2;
    if (region_count == 0) {
        return;
    }

    if (gMod003_squadstidyeventlist_data_6 != 0) {
        jfgB27FreeWordHandle(gMod003_squadstidyeventlist_data_6);
    }
    if (gMod003_squadstidyeventlist_data_5 != 0) {
        jfgB27FreeWordHandle(gMod003_squadstidyeventlist_data_5);
    }

    jfgB27SetRegionsBase(mmAlloc(
        region_count * (s32)sizeof(JfgB27Region),
        JFG_B27_MM_TAG_AI_ARRAYS
    ));
    region_count = gMod003_squadstidyeventlist_bss_2;
    jfgB27SetVerticesPool(mmAlloc(
        gMod003_squadstidyeventlist_bss_1 * (s32)sizeof(JfgB27RegionVertex),
        JFG_B27_MM_TAG_AI_ARRAYS
    ));

    regions = jfgB27GetRegionsBase();
    vertices_pool = jfgB27GetVerticesPool();

    for (idx = region_count - 1; idx >= 0; idx--) {
        JfgB27Region *region = &regions[idx];

        region->vertices_word = 0U;
        region->vertex_count = 0;
        region->min_y = 0;
        region->max_y = 0;
        region->prev_word = 0U;
        region->next_word = 0U;
        region->flags = 0;
        region->bsp_tree_word = 0U;
        region->field_1C = 0;
    }

    for (offset = 0; offset < romdef_size;) {
        JfgB27RomdefItemHeader *item = jfgB27RomdefItemAt(romdef_list_raw, offset);

        if (item->type == JFG_B27_ROMDEF_REGION_VERTEX) {
            JfgB27RomdefRegionVertex *vert_item = jfgB27RomdefAsVertex(item);

            regions[vert_item->region_idx].vertex_count += 1;
        }
        offset += (s32)item->size;
    }

    vertex_cursor = 0;
    for (idx = 0; idx < region_count; idx++) {
        jfgB27SetRegionVertices(&regions[idx], &vertices_pool[vertex_cursor]);
        vertex_cursor += regions[idx].vertex_count;
    }

    for (offset = 0; offset < romdef_size;) {
        JfgB27RomdefItemHeader *item = jfgB27RomdefItemAt(romdef_list_raw, offset);

        if (item->type == JFG_B27_ROMDEF_REGION_VERTEX) {
            JfgB27RomdefRegionVertex *vert_item = jfgB27RomdefAsVertex(item);
            JfgB27Region *region = &regions[vert_item->region_idx];
            JfgB27RegionVertex *region_verts = jfgB27GetRegionVertices(region);
            JfgB27RegionVertex *vert = &region_verts[vert_item->vertex_idx];

            vert->x = vert_item->pos_x;
            vert->z = vert_item->pos_z;
            if (vert_item->pos_y < region->min_y) {
                region->min_y = vert_item->pos_y;
            }
            if (region->max_y < vert_item->pos_y) {
                region->max_y = vert_item->pos_y;
            }
        }
        offset += (s32)item->size;
    }

    for (idx = 1; idx < region_count; idx++) {
        JfgB27Region *region = &regions[idx];
        s32 vcount = region->vertex_count;

        if (vcount >= 2) {
            s32 adjusted;

            do {
                JfgB27RegionVertex *region_verts = jfgB27GetRegionVertices(region);
                s32 vert_idx;

                adjusted = 0;
                for (vert_idx = 0; vert_idx < (vcount - 1); vert_idx++) {
                    if (region_verts[vert_idx + 1].x == region_verts[vert_idx].x) {
                        region_verts[vert_idx + 1].x = (s16)(region_verts[vert_idx + 1].x + 1);
                        adjusted = 1;
                    }
                }
            } while (adjusted != 0);
        }
    }

    for (offset = 0; offset < romdef_size;) {
        JfgB27RomdefItemHeader *item = jfgB27RomdefItemAt(romdef_list_raw, offset);

        if (item->type == JFG_B27_ROMDEF_REGION_DEF) {
            JfgB27RomdefRegionDef *def_item = jfgB27RomdefAsRegionDef(item);
            JfgB27Region *region = &regions[def_item->region_idx];

            region->flags = (s32)def_item->flags;
            region->param_28 = def_item->param_0E;
            region->param_29 = def_item->param_0F;
            region->param_2A = def_item->param_10;

            if (def_item->parent_region_idx != 0U) {
                JfgB27Region *tail = &regions[def_item->parent_region_idx];
                JfgB27Region *next = jfgB27GetRegionNext(tail);

                while (next != NULL) {
                    tail = next;
                    next = jfgB27GetRegionNext(tail);
                }

                if (tail == region) {
                    GetRegionIndex(jfgB27RegionToWord(tail));
                } else {
                    jfgB27SetRegionNext(tail, region);
                    jfgB27SetRegionPrev(region, tail);
                }
            }

            if (def_item->has_attach != 0U) {
                region->flags |= JFG_B27_REGION_FLAG_ATTACHED;
                region->attach.attach_pos.attach_x = def_item->attach_x;
                region->attach.attach_pos.attach_y = def_item->attach_y;
                region->attach.attach_pos.attach_z = def_item->attach_z;
            } else {
                jfgB27SetRegionAttachedObj(region, NULL);
                region->flags &= ~JFG_B27_REGION_FLAG_ATTACHED;
            }
        }
        offset += (s32)item->size;
    }

    region_count = gMod003_squadstidyeventlist_bss_2;
    for (idx = 1; idx < region_count; idx++) {
        JfgB27Region *region = &regions[idx];

        if ((jfgB27GetRegionPrev(region) == NULL) ||
            ((region->flags & JFG_B27_REGION_FLAG_BSP_FORCE) != 0)) {
            jfgB27CreateBSPFromRegion(region);
        }
    }
}

void squadsFreePatrolRegions(void) {
    s32 region_count = gMod003_squadstidyeventlist_bss_2;

    if (region_count != 0) {
        JfgB27Region *regions = jfgB27GetRegionsBase();
        s32 idx;

        for (idx = 1; idx < region_count; idx++) {
            if (regions[idx].bsp_tree_word != 0U) {
                jfgB27FreeWordHandle((s32)regions[idx].bsp_tree_word);
            }
        }

        jfgB27FreeWordHandle(gMod003_squadstidyeventlist_data_6);
        jfgB27FreeWordHandle(gMod003_squadstidyeventlist_data_5);
        gMod003_squadstidyeventlist_data_6 = 0;
        gMod003_squadstidyeventlist_data_5 = 0;
    }
}

void _AutoExit00003(void) {
    s32 squadron_count = 0;
    JfgB27Actor **squadron_list = jfgB27GetSquadronList(&squadron_count);
    s32 *path_lists = &PathLists;
    s32 idx;

    if (PatrolNodes != NULL) {
        jfgB27FreeHandle(PatrolNodes);
        PatrolNodes = NULL;
    }
    if (DisactivatedSquaddies != NULL) {
        jfgB27FreeHandle(DisactivatedSquaddies);
        DisactivatedSquaddies = NULL;
    }
    if (squadron_list != NULL) {
        jfgB27FreeHandle(squadron_list);
    }

    for (idx = JFG_B27_PATH_LIST_COUNT - 1; idx >= 0; idx--) {
        if (path_lists[idx] != 0) {
            jfgB27FreeWordHandle(path_lists[idx]);
        }
        path_lists[idx] = 0;
    }

    squadsFreePatrolRegions();
}

s32 DoSquaddiesCollide(OpaquePtr squaddie_a_raw, OpaquePtr squaddie_b_raw) {
    JfgB27Actor *squaddie_a = squaddie_a_raw;
    JfgB27Actor *squaddie_b = squaddie_b_raw;
    JfgB27SquaddieState *state_a = squaddie_a->state;
    JfgB27SquaddieState *state_b = squaddie_b->state;
    JfgB27Actor *squadron_a = state_a->owner_obj;
    JfgB27Actor *squadron_b = state_b->owner_obj;
    JfgB27SquadronState *squad_state_a = (squadron_a != NULL) ? squadron_a->state : NULL;
    JfgB27SquadronState *squad_state_b = (squadron_b != NULL) ? squadron_b->state : NULL;

    if ((squadron_a == squadron_b) &&
        (squad_state_a != NULL) &&
        ((squad_state_a->flags_28 & JFG_B27_SQUAD_FLAG28_NO_SELF_COLL) == 0U)) {
        return 0;
    }

    if (((squad_state_a != NULL) && (squad_state_a->leader_obj == squaddie_b)) ||
        ((squad_state_b != NULL) && (squad_state_b->leader_obj == squaddie_a))) {
        return 0;
    }

    return 1;
}

void squadsTidyEventList(s32 source_obj_word) {
    JfgB27SquadEventEntry *events = jfgB27GetEventList();
    s32 idx;

    for (idx = 0; idx < JFG_B27_EVENT_COUNT; idx++) {
        JfgB27SquadEventEntry *ev = &events[idx];

        if ((ev->active != 0U) && ((ev->source_word & ~3U) == (u32)source_obj_word)) {
            ev->active = 0U;
        }
    }
}

void ReallyAddInterestingEvent(OpaquePtr source_raw, s16 pos_x, s16 pos_y, s16 pos_z,
                               u8 sense_flags, u8 event_type, u8 sfx_id) {
    JfgB27SquadEventEntry *events = jfgB27GetEventList();
    u32 source_word = jfgB27OpaqueToWord(source_raw);
    JfgB27SquadEventEntry *target_event = NULL;
    s32 found = 0;
    s32 idx;

    if (source_raw != NULL) {
        for (idx = 0; idx < JFG_B27_EVENT_COUNT; idx++) {
            JfgB27SquadEventEntry *ev = &events[idx];

            if ((ev->active != 0U) && (ev->source_word == source_word)) {
                target_event = ev;
                found = 1;
                break;
            }
        }
    }

    if (found != 0) {
        target_event->active = (u8)JFG_B27_EVENT_REFRESH_TIMER;
    } else {
        s32 slot_idx = gMod003_squadstidyeventlist_data_14;
        s32 next_slot = slot_idx + 1;

        gMod003_squadstidyeventlist_data_14 = next_slot;
        target_event = &events[slot_idx];
        if (next_slot >= JFG_B27_EVENT_COUNT) {
            gMod003_squadstidyeventlist_data_14 = 0;
        }
        target_event->active = (u8)(
            mathRnd(JFG_B27_EVENT_TIMER_RND_MIN, JFG_B27_EVENT_TIMER_RND_MAX) * iDeltaTime
        );
    }

    target_event->pos_x = pos_x;
    target_event->pos_y = pos_y;
    target_event->pos_z = pos_z;
    target_event->sense_flags = sense_flags;
    target_event->source_word = source_word;
    target_event->event_type = event_type;
    target_event->sfx_id = sfx_id;
}
