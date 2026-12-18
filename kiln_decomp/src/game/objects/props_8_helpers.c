/* Jet Force Gemini door unlocking, door switches, animated props, and explosion triggers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b14.h"

void doorUnlock(s32 door_id, s32 set_flags) {
    u16 flags_to_set = (u16)((u32)set_flags & 0xFFFFU);
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgB14Obj *obj = jfgB14ObjFromBytePtr(obj_list[idx]);

        if (obj->obj_type == JFG_B14_OBJ_TYPE_DOOR) {
            JfgB14DoorState *door = obj->state_ptr;

            if ((s32)door->door_id_44 == door_id) {
                if (door->lock_count_4A > 0U) {
                    door->lock_count_4A--;
                }
                if (door->lock_count_4A == 0U) {
                    u16 cleared_flags = door->flags_3E & (u16)~JFG_DOOR_FLAG_LOCKED;

                    door->flags_3E = cleared_flags;
                    door->flags_3E = cleared_flags | flags_to_set;
                }
            }
        }
    }
}

s32 doorRegisterOpener(s32 door_id, s32 add_flags) {
    u16 flags_to_set = (u16)((u32)add_flags & 0xFFFFU);
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgB14Obj *obj = jfgB14ObjFromBytePtr(obj_list[idx]);

        if (obj->obj_type == JFG_B14_OBJ_TYPE_DOOR) {
            JfgB14DoorState *door = obj->state_ptr;

            if ((s32)door->door_id_44 == door_id) {
                door->flags_3E |= flags_to_set;
                door->lock_count_4A++;
                return 1;
            }
        }
    }

    return 0;
}

void doorSwitchControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB14Obj *obj = obj_raw;
    JfgB14DoorSwitchState *sw = obj->state_ptr;
    JfgB14Obj *door_obj = sw->linked_door_04;
    u8 next_frame_state = sw->frame_state_08;

    if (door_obj == NULL) {
        sw->linked_door_04 = jfgB14ObjFromS32Ptr(
            objGetClosestControlType(obj->pos.x, obj->pos.y, obj->pos.z, JFG_B14_OBJ_TYPE_DOOR)
        );
    } else {
        JfgB14DoorState *door = door_obj->state_ptr;
        u16 door_flags = door->flags_3E;

        if ((door_flags & JFG_DOOR_FLAG_LOCKED) == 0U) {
            if (sw->switch_active_0C != 0U) {
                if ((door_flags & JFG_DOOR_FLAG_OPEN_OR_OPENING) != 0U) {
                    sw->anim_rate_00 = jfgDoorSwitchRateFromU32(gEngineDataVar_650);
                } else {
                    sw->anim_rate_00 = gEngineDataVar_651;
                }
                next_frame_state = 1U;
            } else if ((door_flags & JFG_DOOR_FLAG_SWITCH_ARMED) == 0U) {
                obj->anim_frame_28 = 1.0f;
                sw->anim_rate_00 = 0.0f;
                next_frame_state = 1U;
            } else {
                if (sw->delay_timer_0A == JFG_SWITCH_DELAY_UNINIT) {
                    if (sw->pending_flag_09 != 0U) {
                        sw->delay_timer_0A = (u8)objTvTimes(JFG_SWITCH_DELAY_FRAMES);
                    } else {
                        sw->delay_timer_0A = 0U;
                    }
                }

                if (sw->pending_flag_09 != 0U) {
                    jfgDoorSwitchTriggerOverlay(sw->pending_flag_09);
                    sw->pending_flag_09 = 0U;
                    sw->ditty_pending_0B = 1U;
                }

                if (sw->delay_timer_0A != JFG_SWITCH_DELAY_UNINIT) {
                    if (delta_frames < (s32)sw->delay_timer_0A) {
                        sw->delay_timer_0A = (u8)((s32)sw->delay_timer_0A - delta_frames);
                    } else {
                        if (sw->ditty_pending_0B != 0U) {
                            amDittyPlay(JFG_SWITCH_DITTY_UNLOCK);
                            sw->ditty_pending_0B = 0U;
                        }
                        sw->delay_timer_0A = 0U;
                        sw->anim_rate_00 = gEngineDataVar_652;
                        next_frame_state = 1U;
                    }
                }
            }
        }
    }

    objAnimDframe(obj_raw, sw->anim_rate_00, (f32)delta_frames);

    if (next_frame_state != sw->frame_state_08) {
        JfgB14ModelInst *model_inst = obj->model_insts[obj->subpart_idx_3A];
        JfgB14TexSlot *tex_slots = model_inst->tex_slots_74;
        JfgB14ModelHeader *model_hdr = model_inst->model_data_00;

        if (tex_slots != NULL) {
            s32 tex_idx;

            for (tex_idx = 0; tex_idx < (s32)model_hdr->num_textures_10; tex_idx++) {
                if ((tex_slots[tex_idx].flags_04 & JFG_TEX_SLOT_DOOR_SWITCH_BIT) != 0U) {
                    tex_slots[tex_idx].frame_a_00 = (s16)((u32)next_frame_state << 8);
                }
            }
        }
        sw->frame_state_08 = next_frame_state;
    }
}

void objEnsureNotTargetted(s32 obj_word) {
    JfgB14Obj *obj = jfgB14ObjFromWord(obj_word);
    s32 num_players = 0;
    JfgB14Obj **player_list = jfgGetPlayerObjList(&num_players);
    s32 player_idx;

    for (player_idx = num_players - 1; player_idx >= 0; player_idx--) {
        if (obj->targetted_by_player_93[player_idx] != 0U) {
            JfgB14PlayerState *player_ctrl = player_list[player_idx]->state_ptr;
            s32 slot;

            for (slot = JFG_B14_AUTOAIM_SLOT_COUNT - 1; slot >= 0; slot--) {
                if (player_ctrl->autoaim_targets_1A8[slot] == obj) {
                    if (slot == 0) {
                        player_ctrl->autoaim_targets_1A8[0] = NULL;
                        player_ctrl->autoaim_slots_1C0[0] = JFG_B14_AUTOAIM_SLOT_EMPTY;
                    } else {
                        s32 move_idx;

                        if (slot == 1) {
                            move_idx = 0;
                        } else {
                            s32 probe = slot - 2;

                            while ((player_ctrl->autoaim_targets_1A8[probe] != NULL) && (probe != 0)) {
                                probe--;
                            }
                            move_idx = probe + 1;
                        }

                        player_ctrl->autoaim_targets_1A8[slot] = player_ctrl->autoaim_targets_1A8[move_idx];
                        player_ctrl->autoaim_slots_1C0[slot] = player_ctrl->autoaim_slots_1C0[move_idx];
                        player_ctrl->autoaim_targets_1A8[move_idx] = NULL;
                        player_ctrl->autoaim_slots_1C0[move_idx] = JFG_B14_AUTOAIM_SLOT_EMPTY;
                    }
                }
            }
        }
        obj->targetted_by_player_93[player_idx] = 0U;
    }
}

void animobjControl(s32 obj_word, s32 delta_frames) {
    (void)obj_word;
    (void)delta_frames;
}

void animplayerInit(OpaquePtr obj_raw, s16 *init_data) {
    JfgB14Obj *obj = obj_raw;
    JfgB14AnimPlayerState *state = obj->state_ptr;
    s16 action_id = *init_data;
    s16 *script_cursor = state->script_4E;

    state->action_id_4C = action_id;

    switch (action_id) {
    case 0x1D2:
    case 0x1F5:
    case 0x1F6:
    case 0x204:
    case 0x28A:
    case 0x299:
    case 0x2A5:
    case 0x2B9:
    case 0x2BA:
    case 0x31E:
    case 0x31F:
    case 0x320:
    case 0x32C:
        obj->runtime_flags = 0;
        break;
    default:
        obj->runtime_flags = 8;
        break;
    }

    if ((action_id == 0xC4) || (action_id == 0x1B6) || (action_id == 0x11A)) {
        script_cursor[0] = JFG_ANIM_PLAYER_CMD_LOOP_A;
        script_cursor[1] = JFG_ANIM_PLAYER_CMD_DUR;
        script_cursor[2] = JFG_ANIM_PLAYER_CMD_LOOP_B;
        script_cursor[3] = JFG_ANIM_PLAYER_CMD_DUR;
        script_cursor[4] = JFG_ANIM_PLAYER_CMD_LOOP_C;
        script_cursor[5] = JFG_ANIM_PLAYER_CMD_DUR;
        script_cursor += 6;
    }

    *script_cursor = JFG_ANIM_PLAYER_CMD_END;
}

void animplayerControl(s32 obj_word, s32 delta_frames) {
    (void)obj_word;
    (void)delta_frames;
}

void animdroidInit(OpaquePtr obj_raw, s32 init_data) {
    JfgB14Obj *obj = obj_raw;
    JfgB14AnimDroidState *state = obj->state_ptr;

    (void)init_data;
    state->cmd_04 = JFG_ANIM_PLAYER_CMD_END;
}

void animdroidControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB14Obj *obj = obj_raw;
    JfgB14AnimDroidState *state = obj->state_ptr;
    s32 next_phase = state->phase_00 + (delta_frames * JFG_ANIM_DROID_PHASE_STEP);

    state->phase_00 = next_phase;
    state->angle_06 = (s16)next_phase;
    state->cmd_04 = JFG_ANIM_DROID_CMD_SPIN;
    state->end_08 = JFG_ANIM_PLAYER_CMD_END;
}

void animGirlEventHandler(OpaquePtr obj_raw, s32 event_id) {
    JfgB14Obj *obj = obj_raw;

    switch (event_id) {
    case 1:
        jfgPlaySoundXYZ(JFG_ANIM_SFX_STEP_LEFT, &obj->pos, JFG_ANIM_SFX_DOOR_FLAG_4, NULL);
        break;
    case 2:
        jfgPlaySoundXYZ(JFG_ANIM_SFX_STEP_RIGHT, &obj->pos, JFG_ANIM_SFX_DOOR_FLAG_4, NULL);
        break;
    default:
        break;
    }
}

void animBoyEventHandler(OpaquePtr obj_raw, s32 event_id) {
    JfgB14Obj *obj = obj_raw;

    switch (event_id) {
    case 1:
        jfgPlaySoundXYZ(JFG_ANIM_SFX_STEP_LEFT, &obj->pos, JFG_ANIM_SFX_DOOR_FLAG_4, NULL);
        break;
    case 2:
        jfgPlaySoundXYZ(JFG_ANIM_SFX_STEP_RIGHT, &obj->pos, JFG_ANIM_SFX_DOOR_FLAG_4, NULL);
        break;
    default:
        break;
    }
}

void animDogEventHandler(OpaquePtr obj_raw, s32 event_id) {
    JfgB14Obj *obj = obj_raw;

    switch (event_id) {
    case 1:
    case 3:
        jfgPlaySoundXYZ(JFG_ANIM_SFX_STEP_LEFT, &obj->pos, JFG_ANIM_SFX_DOOR_FLAG_4, NULL);
        break;
    case 2:
    case 4:
        jfgPlaySoundXYZ(JFG_ANIM_SFX_STEP_RIGHT, &obj->pos, JFG_ANIM_SFX_DOOR_FLAG_4, NULL);
        break;
    default:
        break;
    }
}

void animtriggerControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB14Obj *obj = obj_raw;
    JfgB14AnimTriggerDef *trig = obj->rom_def_3C;
    s32 hit_result = 0;

    (void)delta_frames;

    if ((trig->flags_10 & JFG_ANIM_TRIG_FLAG_EXPLOSION) != 0U) {
        if ((obj->trigger_active_88 == 0) &&
            (explosionBlastHit(obj->pos.x, obj->pos.y, obj->pos.z, (f32)trig->start_radius_0A, 1) != 0)) {
            obj->trigger_active_88 = 1;
        }
    } else if (obj->trigger_active_88 != 0) {
        if (jfgHitPlayerAtPos(&obj->pos, (f32)trig->stop_radius_0C, (s32)trig->player_mask_0E, &hit_result) == 0) {
            if (trig->stop_on_exit_11 != 0U) {
                if ((trig->flags_10 & JFG_ANIM_TRIG_FLAG_PATH) != 0U) {
                    animseqHoldPath((s32)trig->seq_id_0F);
                } else {
                    animseqPause();
                }

                if (trig->seq_sfx_12 != 0) {
                    animseqSndStop((s32)trig->seq_id_0F);
                }
            }
            obj->trigger_active_88 = 0;
        }
    } else if (jfgHitPlayerAtPos(&obj->pos, (f32)trig->start_radius_0A, (s32)trig->player_mask_0E, &hit_result) != 0) {
        if ((trig->flags_10 & JFG_ANIM_TRIG_FLAG_PATH) != 0U) {
            animseqStartPath((s32)trig->seq_id_0F);
        } else if ((trig->flags_10 & JFG_ANIM_TRIG_FLAG_SKIP_GROUP) == 0U) {
            animseqSetupGroup((s32)trig->seq_id_0F);
        }

        if (trig->seq_sfx_12 != 0) {
            animseqSndPlay((s32)trig->seq_id_0F, (u16)trig->seq_sfx_12);
        }
        if (trig->trigger_sfx_14 != 0) {
            amSndPlay((s32)(u16)trig->trigger_sfx_14, NULL);
        }
        obj->trigger_active_88 = 1;
    }

    if ((obj->trigger_active_88 != 0) && ((trig->flags_10 & JFG_ANIM_TRIG_FLAG_PLAY) != 0U)) {
        animseqPlay();
    }
}

s32 objExplosionSetupTriggers(OpaquePtr obj_raw, s32 trigger_buf_word, OpaquePtr exp_def_raw) {
    JfgB14Obj *obj = obj_raw;
    JfgB14ExplosionDef *exp_def = exp_def_raw;
    s32 count;
    s32 idx;

    obj->trigger_buf_word_70 = trigger_buf_word;
    count = (s32)exp_def->trigger_count_30;

    for (idx = 0; idx < count; idx++) {
        s16 desc = exp_def->trigger_descs_0C[idx];
        s32 slot_word = obj->trigger_buf_word_70 + (idx * JFG_EXPLOSION_TRIG_STRIDE);

        jfgInitExplosionTrigger(slot_word, ((s32)desc >> 8) & 0xFF, (s32)desc & 0xFF);
        count = (s32)exp_def->trigger_count_30;
    }

    return ((count * JFG_EXPLOSION_TRIG_STRIDE) + 3) & ~3;
}
