/* Jet Force Gemini object tick, animated texture/model update, and world-bounded XYZ movement helpers. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b05.h"

void objects_helper_13(OpaquePtr obj_raw) {
    if (gEngineStateVar_94 > 0) {
        OpaquePtr *anim_players = animplayerlist;
        s32 i = 0;

        do {
            if (anim_players[i] == obj_raw) {
                anim_players[i] = anim_players[gEngineStateVar_94 - 1];
            }
            i++;
        } while (i < gEngineStateVar_94);

        gEngineStateVar_94--;
    }
}

void objObjectsPauseTick(void) {
}

void objObjectsTick(OpaquePtr delta_frames_raw) {
    s32 delta_frames = jfgObjOpaqueToS32(delta_frames_raw);
    s32 prev_timer = gEngineStateVar_70;
    s32 i;
    s32 hit_count = 0;
    OpaquePtr *hit_models;
    s32 obj_end;
    u8 is_multiplayer;
    s32 *ring_buf_105;
    s32 *ring_buf_106;
    s32 *ring_buf_107;

    gEngineStateVar_71 = prev_timer;
    if (prev_timer > 0) {
        prev_timer -= delta_frames;
        gEngineStateVar_70 = prev_timer;
    }
    if (prev_timer < 0) {
        gEngineStateVar_70 = 0;
    }

    for (i = 0; i < gEngineStateVar_92; i++) {
        JfgTickObject *player_obj = jfgObjFromBytePtr(playerlist[i]);
        JfgObjPlayerState *player_state = player_obj->state;

        player_state->pos_copy = player_obj->pos;
        player_state->rot_copy_x = player_obj->rot_x;
        player_state->rot_copy_y = player_obj->rot_y;
        player_state->rot_copy_z = player_obj->rot_z;
    }

    hitUpdate();
    explosionHitTick(delta_frames);
    hit_models = jfgObjGetHitModels(&hit_count);
    for (i = 0; i < hit_count; i++) {
        jfgObjTickObject(hit_models[i], delta_frames);
    }
    hitModelsTick();

    obj_end = gEngineStateVar_73;
    for (i = gEngineStateVar_74; i < obj_end; i++) {
        JfgTickObject *obj = jfgObjFromBytePtr(ObjList[i]);
        s16 obj_type = obj->obj_type;

        if ((obj_type != JFG_OBJ_TYPE_SKIP_30) &&
            (obj_type != JFG_OBJ_TYPE_DEFER_9) &&
            (obj_type != JFG_OBJ_TYPE_DEFER_37)) {
            Wave4bObjectsJfgObjHitState *hit_state = obj->hit_state;
            JfgObjDefHeader *def_header = obj->def_header;
            JfgObjAnimTexCtrl *anim_tex_ctrl = obj->anim_tex_ctrl;
            JfgObjSpriteAnimEntry *sprite_anims = obj->sprite_anims;

            if ((hit_state == NULL) || ((hit_state->flags_09 & JFG_OBJ_HIT_FLAG_SKIP_TICK) == 0U)) {
                jfgObjTickObject(obj, delta_frames);
            }

            if ((def_header->is_flat_sprite == 0) &&
                (def_header->scroll_tex_idx != JFG_OBJ_SCROLL_TEX_NONE)) {
                objScrollTexture(obj, delta_frames);
            }

            if ((obj->obj_type != JFG_OBJ_TYPE_PLAYER) && (obj->wake_ripple != NULL)) {
                wakeUpdateRipple(obj, delta_frames);
            }

            if ((anim_tex_ctrl != NULL) && (anim_tex_ctrl->anim_speed != 0U) &&
                (anim_tex_ctrl->texture != NULL)) {
                JfgObjTexHeader *tex = anim_tex_ctrl->texture;
                u16 frame_accum = (u16)(anim_tex_ctrl->frame_accum +
                                        (u16)(anim_tex_ctrl->anim_speed * (u32)delta_frames));

                anim_tex_ctrl->frame_accum = frame_accum;
                while (frame_accum >= tex->anim_limit) {
                    frame_accum = (u16)(frame_accum - tex->anim_limit);
                    anim_tex_ctrl->frame_accum = frame_accum;
                }
            }

            if (sprite_anims != NULL) {
                s32 spr_idx;

                for (spr_idx = 0; spr_idx < (s32)obj->sprite_anim_count; spr_idx++) {
                    texAnimateSprite(
                        sprite_anims[spr_idx].sprite_data,
                        &sprite_anims[spr_idx].frame_state,
                        (s32)sprite_anims[spr_idx].anim_flags,
                        &sprite_anims[spr_idx].timer,
                        delta_frames
                    );
                }
            }
        }
    }

    is_multiplayer = multiPlayerGame;
    if ((is_multiplayer != 0U) && (multiGameType == JFG_OBJ_MULTI_GAME_MODE_6)) {
        jfgObjTrapMultiGame6(numberOfPlayers, delta_frames);
    } else {
        for (i = 0; i < gEngineStateVar_92; i++) {
            jfgObjControlPlayer(playerlist[i], delta_frames);
        }

        if (((multiPlayerGame != 0U) && (multiGameType == JFG_OBJ_MULTI_GAME_RACE)) ||
            (racingInGame != 0U)) {
            jfgObjTrapRaceTick(delta_frames);
        }
    }

    for (i = gEngineStateVar_74; i < obj_end; i++) {
        JfgTickObject *obj = jfgObjFromBytePtr(ObjList[i]);
        s16 obj_type = obj->obj_type;

        if ((obj_type == JFG_OBJ_TYPE_DEFER_9) || (obj_type == JFG_OBJ_TYPE_DEFER_37)) {
            jfgObjTickObject(obj, delta_frames);
        }
    }

    lightUpdateLights(delta_frames);
    lightUpdateObjects();
    if (runlinkIsModuleLoaded(JFG_OBJ_RUNLINK_TICK_MOD_ID) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
    objects_helper_27();
    jfgObjPlayAudioMap(playerlist, gEngineStateVar_92, delta_frames);

    if (gEngineStateVar_69 == 0) {
        objDoFrees();
    }
    gEngineStateVar_69 = 1;
    obj_olddt = (f32)delta_frames;

    ring_buf_105 = jfgObjGetRingBuf105();
    ring_buf_105[gEngineDataVar_44] = -1;
    gEngineDataVar_44 = (u8)((gEngineDataVar_44 + 1U) & JFG_OBJ_RING_BUF_MASK);

    ring_buf_107 = jfgObjGetRingBuf107();
    ring_buf_107[gEngineDataVar_46] = -1;
    gEngineDataVar_46 = (u8)((gEngineDataVar_46 + 1U) & JFG_OBJ_RING_BUF_MASK);

    ring_buf_106 = jfgObjGetRingBuf106();
    ring_buf_106[gEngineDataVar_45] = -1;
    gEngineDataVar_45 = (u8)((gEngineDataVar_45 + 1U) & JFG_OBJ_RING_BUF_MASK);
}

void objObjectsCutCameraTick(s32 delta_frames) {
    JfgTickObject *deferred_obj = NULL;
    s32 obj_end = gEngineStateVar_73;
    s32 i;

    for (i = gEngineStateVar_74; i < obj_end; i++) {
        JfgTickObject *obj = jfgObjFromBytePtr(ObjList[i]);

        switch (obj->obj_type) {
            case JFG_OBJ_TYPE_CUT_CAM_100:
                jfgObjTrapCutCamObj(obj, delta_frames);
                break;
            case JFG_OBJ_TYPE_DOOR_SWITCH:
                doorSwitchControl(obj, delta_frames);
                break;
            case JFG_OBJ_TYPE_CUT_CAM_DEFER_128:
                deferred_obj = obj;
                break;
            case JFG_OBJ_TYPE_CUT_CAM_129:
                jfgObjTrapCutCamObj(obj, delta_frames);
                break;
            default:
                break;
        }
    }

    if (deferred_obj != NULL) {
        jfgObjTrapCutCamObj(deferred_obj, delta_frames);
    }

    jfgObjPlayAudioMap(playerlist, gEngineStateVar_92, delta_frames);
    if (gEngineStateVar_69 == 0) {
        objDoFrees();
    }
    gEngineStateVar_69 = 1;
    obj_olddt = (f32)delta_frames;
    gEngineStateVar_193 = 0;
}

void objAnimTextures(OpaquePtr obj_raw, OpaquePtr model_def_raw, OpaquePtr model_inst_raw, s32 delta_frames) {
    JfgTickObject *obj = obj_raw;
    JfgObjModelData *model_def = model_def_raw;
    JfgObjModelInst *model_inst = model_inst_raw;
    JfgObjTexSlotAnim *tex_slot;

    if (mainGetPauseMode() != 0) {
        delta_frames = 0;
    }

    tex_slot = model_inst->tex_slots;
    if (tex_slot != NULL) {
        s16 *frame_ptrs = model_inst->tex_frame_ptrs[model_inst->active_buf_idx];
        s32 i;

        for (i = 0; i < (s32)model_def->tex_anim_count; i++) {
            JfgObjTexHeader *tex = model_def->tex_entries[tex_slot->flags_and_tex_idx & 0xFF].tex;

            if ((tex_slot->flags_and_tex_idx & JFG_OBJ_TEX_ANIM_ACTIVE) != 0) {
                s32 frame_pos = tex_slot->frame_a;

                if ((tex_slot->flags_and_tex_idx & JFG_OBJ_TEX_ANIM_BLINK) != 0) {
                    blinkMode = obj->blink_state;
                }

                texAnimateTexture(tex, &tex_slot->flags_and_tex_idx, &frame_pos, delta_frames);
                tex_slot->frame_a = (s16)frame_pos;

                if (tex_slot->frame_b >= 0) {
                    frame_pos += JFG_OBJ_TEX_FRAME_STEP;
                    if (frame_pos >= (s32)tex->anim_limit) {
                        if (tex->loop_flag != 0U) {
                            frame_pos = 0;
                        } else {
                            frame_pos -= JFG_OBJ_TEX_FRAME_STEP;
                        }
                    }
                    tex_slot->frame_b = (s16)frame_pos;
                }
            }

            if (tex_slot->frame_b >= 0) {
                *frame_ptrs++ = (s16)((tex_slot->frame_b >> 8) * tex->frame_stride);
            }
            *frame_ptrs++ = (s16)((tex_slot->frame_a >> 8) * tex->frame_stride);
            tex_slot++;
        }

        if (obj->blink_state == JFG_OBJ_BLINK_TRIGGERED) {
            obj->blink_state = JFG_OBJ_BLINK_COOLDOWN;
        }
    }
}

void objResetAnimModels(s8 reset_val) {
    s32 i;

    for (i = gEngineStateVar_74; i < gEngineStateVar_73; i++) {
        JfgTickObject *obj = jfgObjFromBytePtr(ObjList[i]);
        JfgObjDefHeader *def_header = obj->def_header;

        if (def_header->is_flat_sprite == 0) {
            s32 m;

            for (m = 0; m < (s32)obj->def_header->model_count; m++) {
                JfgObjModelInst *model_inst = obj->models[m];

                if (model_inst != NULL) {
                    model_inst->anim_reset_flag = reset_val;
                }
            }
        }
    }
}

void objMoveXYZnocheck(void) {
    gEngineDataVar_47 = 1;
}

s32 objMoveXYZ(OpaquePtr obj_raw, f32 dx, f32 dy, f32 dz) {
    JfgTickObject *obj = obj_raw;
    JfgObjTrackHeader *track = jfgObjGetTrackHeader();
    f32 cur_x = obj->pos.x;
    f32 cur_y = obj->pos.y;
    f32 cur_z = obj->pos.z;
    f32 new_x = cur_x + dx;
    f32 new_y = cur_y + dy;
    f32 new_z = cur_z + dz;
    s32 out_of_bounds = 0;
    const JfgObjBlockBounds16 *block_bounds;
    s32 ix;
    s32 iy;
    s32 iz;

    if (track == NULL) {
        gEngineDataVar_47 = 0;
        return 0;
    }

    if (((f32)track->max_x + JFG_OBJ_TRACK_BOUNDS_MARGIN) < new_x) {
        out_of_bounds = 1;
    }
    if (cur_x < ((f32)track->min_x - JFG_OBJ_TRACK_BOUNDS_MARGIN)) {
        out_of_bounds = 1;
    }
    if (((f32)track->max_y + gEngineDataVar_583) < cur_y) {
        out_of_bounds = 1;
    }
    if (cur_y < ((f32)track->min_y - JFG_OBJ_TRACK_BOUNDS_MARGIN)) {
        out_of_bounds = 1;
    }
    if (((f32)track->max_z + JFG_OBJ_TRACK_BOUNDS_MARGIN) < cur_z) {
        out_of_bounds = 1;
    }
    if (cur_z < ((f32)track->min_z - JFG_OBJ_TRACK_BOUNDS_MARGIN)) {
        out_of_bounds = 1;
    }

    if (gEngineDataVar_47 != 0) {
        out_of_bounds = 0;
    }
    gEngineDataVar_47 = 0;

    if (out_of_bounds != 0) {
        switch (obj->obj_type) {
            case JFG_OBJ_TYPE_OOB_FREE_18:
            case JFG_OBJ_TYPE_OOB_FREE_3D:
            case JFG_OBJ_TYPE_OOB_FREE_59:
            case JFG_OBJ_TYPE_OOB_FREE_86:
            case JFG_OBJ_TYPE_OOB_FREE_97:
            case JFG_OBJ_TYPE_OOB_FREE_99:
            case JFG_OBJ_TYPE_OOB_FREE_9B:
            case JFG_OBJ_TYPE_OOB_FREE_A6:
            case JFG_OBJ_TYPE_OOB_FREE_A7:
            case JFG_OBJ_TYPE_OOB_FREE_AB:
            case JFG_OBJ_TYPE_OOB_FREE_AD:
                objFreeObject(obj);
                return 1;
            case JFG_OBJ_TYPE_PLAYER:
                jfgObjRestartPlayer(obj, obj->state);
                break;
            default:
                break;
        }

        obj->block_id = -1;
        return 1;
    }

    obj->pos.x = new_x;
    obj->pos.y = new_y;
    obj->pos.z = new_z;

    block_bounds = jfgObjGetBlockBounds(obj->block_id);
    ix = (s32)new_x;
    iy = (s32)new_y;
    iz = (s32)new_z;

    if (block_bounds == NULL) {
        obj->block_id = trackGetBlock((f32)ix, (f32)iy, (f32)iz);
    } else {
        s32 exited_block = 0;

        if ((block_bounds->max_x < ix) || (ix < block_bounds->min_x)) {
            exited_block = 1;
        }
        if ((block_bounds->max_y < iy) || (iy < block_bounds->min_y)) {
            exited_block = 1;
        }
        if ((block_bounds->max_z < iz) || (iz < block_bounds->min_z)) {
            exited_block = 1;
        }

        if (exited_block != 0) {
            s16 new_block = trackGetBlock((f32)ix, (f32)iy, (f32)iz);

            if (new_block != -1) {
                obj->block_id = new_block;
            }
        }
    }

    return 0;
}
