/* Object animation events/timing, bonus item spawning, dependencies, range math, and mine list tracking. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b08.h"

void objects_helper_25(BytePtr *obj_raw) {
    OpaquePtr raw = obj_raw;
    JfgPickupObj *obj = raw;
    JfgAnimEventTable *event_table = obj->mesh->anim_events;
    JfgObjModelSlot *slot = obj->models[obj->model_idx];
    s32 anim_id = slot->model->anim_ids[obj->anim_idx];
    f32 cur_frame = obj->anim_frame;
    f32 prev_frame = obj->prev_anim_frame;
    s32 wrapped = 0;
    s32 i;

    if (obj->anim_dir < 0.0f) {
        cur_frame = 1.0f - cur_frame;
        prev_frame = 1.0f - prev_frame;
    }

    if (cur_frame < prev_frame) {
        wrapped = 1;
        cur_frame += 1.0f;
    }

    for (i = 0; i < event_table->count; i++) {
        JfgAnimEventEntry *entry = &event_table->events[i];

        if (anim_id == (s32)entry->anim_id) {
            f32 event_frame = (f32)(u32)entry->time_ticks * gEngineDataVar_593;

            if ((wrapped != 0) && (event_frame <= prev_frame)) {
                event_frame += 1.0f;
            }

            if ((prev_frame <= event_frame) && (event_frame <= cur_frame) && (prev_frame != cur_frame)) {
                switch (obj->obj_type) {
                case JFG_SW_24:
                case JFG_SW_90:
                    jfgTrapAnimEvent(obj, entry->event_arg);
                    break;
                case JFG_SW_51:
                    switch (obj->state->anim_handler_id) {
                    case JFG_SW_197:
                    case JFG_SW_280:
                        animGirlEventHandler(obj, entry->event_arg);
                        break;
                    case JFG_SW_198:
                    case JFG_SW_281:
                        animBoyEventHandler(obj, entry->event_arg);
                        break;
                    case JFG_SW_196:
                    case JFG_SW_282:
                    case JFG_SW_502:
                    case JFG_SW_686:
                    case JFG_SW_698:
                        animDogEventHandler(obj, entry->event_arg);
                        break;
                    }
                    break;
                }
            }
        }
    }
}

s32 objAnimDframe(OpaquePtr obj_raw, f32 rate, f32 dt) {
    JfgPickupObj *obj = obj_raw;
    f32 prev_frame = obj->anim_frame;
    JfgObjModelSlot *slot = obj->models[obj->model_idx];
    f32 next_frame;
    s32 wrapped = 0;

    obj->anim_frame = prev_frame + (rate * dt);
    obj->prev_anim_frame = prev_frame;
    obj->anim_dir = rate;
    next_frame = obj->anim_frame;

    if (next_frame >= 1.0f) {
        if (slot->loop_flag != 0) {
            while (obj->anim_frame >= 1.0f) {
                obj->anim_frame -= 1.0f;
            }
        } else {
            obj->anim_frame = 1.0f;
        }
        return 1;
    }

    if (next_frame < 0.0f) {
        wrapped = 1;
        if (slot->loop_flag != 0) {
            while (obj->anim_frame < 0.0f) {
                obj->anim_frame += 1.0f;
            }
        } else {
            obj->anim_frame = 0.0f;
        }
    }

    return wrapped;
}

s32 objAnimSetMove(OpaquePtr obj_raw, s8 anim_idx, f32 progress) {
    JfgPickupObj *obj = obj_raw;
    JfgObjModelSlot *slot;
    JfgObjModelDef *model;
    f32 clamped_progress = progress;
    s8 clamped_anim = anim_idx;

    if (clamped_progress > 1.0f) {
        clamped_progress = 1.0f;
    } else if (clamped_progress < 0.0f) {
        clamped_progress = 0.0f;
    }

    obj->anim_frame = clamped_progress;
    slot = obj->models[obj->model_idx];
    model = slot->model;

    if (model->anim_count == 0) {
        return 0;
    }

    slot->prev_anim_idx = slot->cur_anim_idx;
    slot->prev_anim_time = slot->cur_anim_time;
    slot->prev_anim_duration = slot->cur_anim_duration;
    slot->prev_anim_blend = slot->cur_anim_blend;
    slot->prev_anim_speed = slot->cur_anim_speed;
    slot->prev_anim_data = slot->cur_anim_data;
    slot->prev_loop_flag = slot->loop_flag;

    if (clamped_anim >= model->anim_count) {
        clamped_anim = model->anim_count - 1;
    }
    if (clamped_anim < 0) {
        clamped_anim = 0;
    }

    obj->anim_idx = clamped_anim;
    slot->cur_anim_idx = (u16)clamped_anim;

    if (model->use_dynamic_anim == 0) {
        JfgAnimHeader *anim_hdr = model->anims[(u16)clamped_anim];
        s32 rate_div;

        slot->cur_anim_data = &anim_hdr->seq;
        slot->loop_flag = (s8)(anim_hdr->flags_01 & JFG_ANIM_LOOP_FLAG_MASK);
        slot->cur_anim_duration = (f32)anim_hdr->seq.frame_count;
        if (slot->loop_flag == 0) {
            slot->cur_anim_duration -= 1.0f;
        }
        rate_div = anim_hdr->flags_01 & JFG_ANIM_RATE_DIV_MASK;
        if (rate_div != 0) {
            slot->blend_step_5E = JFG_ANIM_BLEND_STEP_MAX;
            slot->blend_rate_5C = (s16)(JFG_ANIM_BLEND_STEP_MAX / rate_div);
        }
        slot->cur_anim_time = slot->cur_anim_duration * clamped_progress;
    } else {
        if (slot->dyn_anim_cur != NULL) {
            modFreeAnim(slot->dyn_anim_cur);
        }
        slot->dyn_anim_cur = slot->dyn_anim_next;
        slot->dyn_anim_next = NULL;
        slot->dyn_id_cur = slot->dyn_id_next;
    }

    slot->cur_anim_blend = 0.0f;
    slot->cur_anim_speed = 0.0f;
    return 0;
}

s32 objAnimSetFrame(OpaquePtr obj_raw, f32 frame) {
    JfgPickupObj *obj = obj_raw;
    f32 clamped = frame;

    if (clamped > gEngineDataVar_594) {
        clamped = gEngineDataVar_594;
    } else if (clamped < 0.0f) {
        clamped = 0.0f;
    }

    obj->anim_frame = clamped;
    return 0;
}

void objCreateBonusItem(f32 pos_x, f32 pos_y, f32 pos_z, s32 item_type) {
    s32 type_byte = item_type & 0xFF;
    JfgBonusSetupDesc desc;
    OpaquePtr desc_raw = &desc;

    if (type_byte >= JFG_BONUS_TYPE_LIMIT) {
        return;
    }

    if (type_byte >= JFG_BONUS_EXT_BASE) {
        OpaquePtr spawned_raw;
        JfgPickupObj *spawned;

        if (type_byte == JFG_BONUS_EXT_SPECIAL) {
            desc.type_id = JFG_BONUS_OBJ_TYPE_SPECIAL;
            desc.param_0A = 0;
        } else {
            desc.type_id = JFG_BONUS_OBJ_TYPE_DEFAULT;
            desc.param_0A = (s8)(type_byte - JFG_BONUS_EXT_BASE);
        }
        desc.setup_flags_03 = 1;
        desc.size_flags_02 = JFG_BONUS_SIZE_FLAGS;
        desc.param_0B = 0;
        desc.pos_x = (s16)(s32)pos_x;
        desc.pos_y = (s16)(s32)pos_y;
        desc.pos_z = (s16)(s32)pos_z;

        spawned_raw = objSetupObject(desc_raw, 1);
        spawned = spawned_raw;
        if (spawned != NULL) {
            spawned->romdef = NULL;
            if (spawned->flags_7C != NULL) {
                spawned->vel_y = 1.0f;
                *spawned->flags_7C &= JFG_BONUS_FLAG_CLEAR_BIT1;
            }
        }
    } else if (type_byte > 0) {
        s32 powerup_idx = (type_byte - 1) & 0xFF;
        OpaquePtr spawned_raw;
        JfgPickupObj *spawned;

        if (powerup_idx > JFG_BONUS_MAX_POWERUP_IDX) {
            powerup_idx = JFG_BONUS_MAX_POWERUP_IDX;
        }
        desc.type_id = jfgGetWeaponPowerUpObjType(powerup_idx);
        desc.size_flags_02 = JFG_BONUS_SIZE_FLAGS;
        desc.param_0A = 0;
        desc.param_0B = 0;
        desc.pos_x = (s16)(s32)pos_x;
        desc.pos_y = (s16)(s32)pos_y;
        desc.pos_z = (s16)(s32)pos_z;

        spawned_raw = objSetupObject(desc_raw, 1);
        spawned = spawned_raw;
        if (spawned != NULL) {
            spawned->romdef = NULL;
        }
    }
}

void GetRomlistInfo(s32 *out_data, s32 *out_size, s32 slot_idx) {
    *out_data = jfgGetRomListDataWord(slot_idx);
    *out_size = jfgGetRomListSize(slot_idx);
}

void objRegisterDependancy(BytePtr *child_raw, OpaquePtr parent_raw) {
    OpaquePtr child_opaque = child_raw;
    JfgPickupObj *child = child_opaque;
    JfgPickupObj *parent = parent_raw;
    JfgPickupObj *cur = parent;

    if (parent == NULL) {
        return;
    }

    while (cur != NULL) {
        if (cur == child) {
            return;
        }
        cur = cur->dep_next;
    }

    child->dep_prev = parent;
    child->dep_next = parent->dep_next;
    if (parent->dep_next != NULL) {
        parent->dep_next->dep_prev = child;
    }
    parent->dep_next = child;
}

void objRemoveDependancy(OpaquePtr obj_raw) {
    JfgPickupObj *obj = obj_raw;

    if (obj->dep_next != NULL) {
        obj->dep_next->dep_prev = obj->dep_prev;
    }
    if (obj->dep_prev != NULL) {
        obj->dep_prev->dep_next = obj->dep_next;
    }
    obj->dep_next = NULL;
    obj->dep_prev = NULL;
}

void objects_helper_26(OpaquePtr obj_raw) {
    JfgPickupObj *obj = obj_raw;
    JfgPickupObj *prev;
    JfgPickupObj *next;
    s16 obj_type = obj->obj_type;
    s32 is_root;

    if ((obj_type == JFG_SW_1) || (obj_type == JFG_SW_24) ||
        (obj_type == JFG_SW_77) || (obj_type == JFG_SW_64)) {
        squadsCheckEnemyPointers(jfgObjOpaqueToS32(obj_raw));
        obj_type = obj->obj_type;
    }

    if ((obj_type == JFG_SW_155) || (obj_type == JFG_SW_161)) {
        squadsCheckGrenades(jfgObjOpaqueToS32(obj_raw));
    }

    prev = obj->dep_prev;
    next = obj->dep_next;
    is_root = (prev == NULL);

    if (prev != NULL) {
        prev->dep_next = next;
    }
    if (next != NULL) {
        next->dep_prev = prev;
    }
    obj->dep_prev = NULL;
    obj->dep_next = NULL;

    while (next != NULL) {
        JfgPickupObj *cur = next;
        JfgPickupObj *cur_prev;
        s32 unlink_cur = 0;

        switch (cur->obj_type) {
        case JFG_SW_153:
            if (cur->state->target_04 == obj_raw) {
                cur->state->target_04 = NULL;
                unlink_cur = 1;
            }
            break;
        case JFG_SW_158:
            if (cur->state->target_24 == obj) {
                cur->state->target_24 = NULL;
                unlink_cur = 1;
            }
            break;
        case JFG_SW_155:
        case JFG_SW_161:
            if (is_root != 0) {
                cur->state->bob_phase_08 = 0;
                cur->state->collect_state_0D = 0;
                unlink_cur = 1;
            }
            break;
        case JFG_SW_37:
            cur->state->active_flag_23 = 1;
            unlink_cur = 1;
            break;
        case JFG_SW_24:
            {
                u16 sub_id = cur->state->target_24->state->sub_id_2C;

                if (sub_id == JFG_SW_274) {
                    TrapDanglingJump(cur, NULL, 0.0f);
                    unlink_cur = 1;
                } else if (sub_id == JFG_SW_225) {
                    if (cur->state->state_1A == JFG_SW_20) {
                        cur->state->state_1B = 5;
                    }
                    unlink_cur = 1;
                }
            }
            break;
        }

        cur_prev = cur->dep_prev;
        next = cur->dep_next;

        if (unlink_cur != 0) {
            cur->dep_prev = NULL;
            cur->dep_next = NULL;
            if (cur_prev != NULL) {
                cur_prev->dep_next = next;
            }
            if (next != NULL) {
                next->dep_prev = cur_prev;
            }
            if (cur->obj_type == JFG_SW_153) {
                OpaquePtr new_target_raw;

                gEngineDataVar_38 = obj_raw;
                new_target_raw = objGetClosestControlType(
                    cur->pos.x,
                    cur->pos.y,
                    cur->pos.z,
                    JFG_OBJ_CLOSEST_TARGET_TYPE
                );
                cur->state->target_04 = new_target_raw;
                gEngineDataVar_38 = NULL;
                if (new_target_raw != NULL) {
                    OpaquePtr cur_opaque = cur;
                    objRegisterDependancy(cur_opaque, new_target_raw);
                }
            }
        }
    }
}

s32 objCutCameraActive(void) {
    s32 i;

    for (i = 0; i < gEngineStateVar_92; i++) {
        OpaquePtr player_raw = playerlist[i];
        JfgPickupObj *player = player_raw;

        if (player->state->cut_camera_active != 0) {
            return 1;
        }
    }

    return 0;
}

f32 GetRange(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dz = z1 - z2;

    return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}

f32 GetRangeSquared(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    f32 dz = z1 - z2;

    return (dx * dx) + (dy * dy) + (dz * dz);
}

void objAddMine(BytePtr *mine_raw) {
    OpaquePtr mine = mine_raw;
    s32 count = gEngineStateVar_99;

    if (count >= JFG_MINE_MAX_COUNT) {
        s32 i;

        TrapDanglingJump(jfgGetMineSlot(0), NULL, 0.0f);
        for (i = 0; i < JFG_MINE_MAX_COUNT - 1; i++) {
            jfgSetMineSlot(i, jfgGetMineSlot(i + 1));
        }
        count = JFG_MINE_MAX_COUNT - 1;
        gEngineStateVar_99 = count;
    }

    jfgSetMineSlot(count, mine);
    gEngineStateVar_99 = count + 1;
}

void objDeleteMine(s32 mine_addr) {
    OpaquePtr target = jfgObjAddrToOpaque(mine_addr);
    s32 count = gEngineStateVar_99;
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        if (jfgGetMineSlot(idx) == target) {
            break;
        }
    }

    if (idx < count) {
        s32 new_count = count - 1;
        s32 i;

        for (i = idx; i < new_count; i++) {
            jfgSetMineSlot(i, jfgGetMineSlot(i + 1));
        }
        gEngineStateVar_99 = new_count;
    }
}
