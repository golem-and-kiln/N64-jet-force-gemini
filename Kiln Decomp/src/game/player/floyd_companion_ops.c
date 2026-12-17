/* Character damage distribution, OBB blast testing, vocal/SFX cues, and player camera helpers. */

#include "game_api.h"
#include "subsystems/wave4a_player_b05.h"

s32 player_helper_25(OpaquePtr hit_state_raw, s32 damage) {
    JfgDamageHitState *hit_state = hit_state_raw;
    s16 subpart_count;
    s32 total_applied = 0;
    s32 remaining_damage = damage;
    s32 part_share;
    s32 part_idx;

    if (remaining_damage <= 0) {
        return 0;
    }

    subpart_count = hit_state->subpart_count;
    if (subpart_count == 0) {
        s32 applied = remaining_damage;

        if (((u32)hit_state->flags_08 & JFG_HIT_FLAG_INVULNERABLE) != 0U) {
            return 0;
        }

        if (hit_state->armor_pct != JFG_ARMOR_PCT_FULL) {
            applied = (s32)(((u32)hit_state->armor_pct * (u32)remaining_damage * JFG_ARMOR_FIXED_RECIP_MUL) >>
                            JFG_ARMOR_FIXED_RECIP_SHIFT);
        }

        hit_state->damage_accum = (s16)(hit_state->damage_accum + applied);
        hit_state->health = (s16)(hit_state->health - applied);
        return applied;
    }

    part_share = remaining_damage / (s32)subpart_count;
    for (part_idx = 0; part_idx < (s32)subpart_count; part_idx++) {
        JfgDamageSubpart *part = &hit_state->subparts[part_idx];

        if (part_idx == (s32)subpart_count - 1) {
            part_share = remaining_damage;
        }

        if (((u32)part->flags & JFG_SUBPART_FLAG_SKIP_MASK) == 0U) {
            s32 part_damage = part_share;

            if (part->armor_pct != JFG_ARMOR_PCT_FULL) {
                part_damage = (s32)(((u32)part->armor_pct * (u32)part_share * JFG_ARMOR_FIXED_RECIP_MUL) >>
                                    JFG_ARMOR_FIXED_RECIP_SHIFT);
            }

            total_applied += part_damage;
            remaining_damage -= part_share;
            hit_state->last_hit_part = (s8)part_idx;
            part->damage_accum = (s16)(part->damage_accum + part_damage);
            hit_state->health = (s16)(hit_state->health - part_damage);
        }
    }

    if (total_applied != 0) {
        hit_state->health = (s16)(hit_state->health - remaining_damage);
        total_applied += remaining_damage;
    }

    return total_applied;
}

s32 player_helper_26(OpaquePtr obj_raw, OpaquePtr blast_raw, f32 *out_dist_sq) {
    const JfgPlayerCamActor *obj = obj_raw;
    const JfgBlastSphere *blast = blast_raw;
    const JfgObbModelInst *model_inst = obj->model_insts[obj->model_lod_idx];
    f32 scale;
    f32 sin_neg_yaw;
    f32 cos_neg_yaw;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 local_x;
    f32 local_y;
    f32 local_z;
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    f32 min_z;
    f32 max_z;
    f32 excess_x = 0.0f;
    f32 excess_y = 0.0f;
    f32 excess_z = 0.0f;
    s32 outside = 0;
    f32 dist_sq;
    f32 radius;

    if (model_inst == NULL) {
        return 0;
    }

    scale = obj->scale;
    sin_neg_yaw = Sinf((u32)(-(s32)obj->rot_x));
    cos_neg_yaw = Cosf(-(s32)obj->rot_x);

    dx = blast->pos.x - obj->pos.x;
    dy = blast->pos.y - obj->pos.y;
    dz = blast->pos.z - obj->pos.z;

    local_x = (dx * cos_neg_yaw) + (dz * sin_neg_yaw);
    local_y = dy;
    local_z = (dz * cos_neg_yaw) - (dx * sin_neg_yaw);

    min_x = (f32)model_inst->min_bounds.x * scale;
    max_x = (f32)model_inst->max_bounds.x * scale;
    if (local_x < min_x) {
        excess_x = min_x - local_x;
        outside = 1;
    } else if (max_x < local_x) {
        excess_x = local_x - max_x;
        outside = 1;
    }

    min_y = (f32)model_inst->min_bounds.y * scale;
    max_y = (f32)model_inst->max_bounds.y * scale;
    if (local_y < min_y) {
        excess_y = min_y - local_y;
        outside = 1;
    } else if (max_y < local_y) {
        excess_y = local_y - max_y;
        outside = 1;
    }

    min_z = (f32)model_inst->min_bounds.z * scale;
    max_z = (f32)model_inst->max_bounds.z * scale;
    if (local_z < min_z) {
        excess_z = min_z - local_z;
        outside = 1;
    } else if (max_z < local_z) {
        excess_z = local_z - max_z;
        outside = 1;
    }

    if (outside == 0) {
        *out_dist_sq = 0.0f;
        return 1;
    }

    dist_sq = (excess_x * excess_x) + (excess_y * excess_y) + (excess_z * excess_z);
    *out_dist_sq = dist_sq;
    radius = blast->radius;
    return (dist_sq < (radius * radius)) ? 1 : 0;
}

void charSpeak(OpaquePtr obj_raw, u8 voice_type) {
    const JfgPlayerCamActor *obj = obj_raw;
    JfgCharSpeakState *char_state = obj->char_state;
    const JfgCharVoiceEntry *voice_table = jfgGetCharVoiceTable();
    const JfgCharVoiceEntry *entry = &voice_table[voice_type];
    u8 sfx_count;
    const s16 *sfx_list;
    s16 chosen_sfx;

    if (char_state->speak_snd_handle != 0) {
        if ((entry->flags & JFG_VOICE_FLAG_INTERRUPT) == 0U) {
            return;
        }
        amSndStopXYZ(char_state->speak_snd_handle);
    }

    sfx_count = entry->count;
    sfx_list = &entry->sfx_table[(s32)sfx_count * (char_state->char_slot & JFG_VOICE_SLOT_MASK)];
    if (sfx_count == 1U) {
        char_state->last_speak_sfx = JFG_VOICE_NO_PREV_SFX;
    }

    chosen_sfx = (s16)char_state->last_speak_sfx;
    while (chosen_sfx == (s32)char_state->last_speak_sfx) {
        chosen_sfx = sfx_list[mathRnd(0, (s32)entry->count - 1)];
    }

    amSndPlayXYZ(
        (u16)chosen_sfx,
        jfgF32ToS32Bits(obj->pos.x),
        obj->pos.y,
        jfgF32ToS32Bits(obj->pos.z),
        JFG_SND_PLAY_PRIORITY_DEFAULT,
        &char_state->speak_snd_handle
    );
    squadsAddInterestingEvent(
        jfgEncodeEventObj(obj_raw),
        (s16)obj->pos.x,
        (s16)obj->pos.y,
        (s16)obj->pos.z,
        JFG_SQUAD_EVENT_TYPE_VOICE,
        JFG_SQUAD_EVENT_FLAG_DEFAULT,
        (u8)chosen_sfx
    );
    char_state->last_speak_sfx = (u16)chosen_sfx;
}

void charPlaySoundEffect(OpaquePtr obj_raw, u8 sfx_category) {
    const JfgPlayerCamActor *obj = obj_raw;
    const JfgCharSpeakState *char_state = obj->char_state;
    const JfgCharVoiceEntry *entry = &jfgGetCharVoiceTable()[sfx_category];
    u8 sfx_count = entry->count;
    const s16 *sfx_list = &entry->sfx_table[(s32)sfx_count * (char_state->char_slot & JFG_VOICE_SLOT_MASK)];
    s16 chosen_sfx = sfx_list[mathRnd(0, (s32)sfx_count - 1)];
    f32 vx = obj->vel_x;
    f32 vz = obj->vel_z;

    if (gEngineDataVar_671 < sqrtf((vx * vx) + (vz * vz))) {
        amSndPlayXYZ(
            (u16)chosen_sfx,
            jfgF32ToS32Bits(obj->pos.x),
            obj->pos.y,
            jfgF32ToS32Bits(obj->pos.z),
            JFG_SND_PLAY_PRIORITY_DEFAULT,
            NULL
        );
        squadsAddInterestingEvent(
            jfgEncodeEventObj(obj_raw),
            (s16)obj->pos.x,
            (s16)obj->pos.y,
            (s16)obj->pos.z,
            JFG_SQUAD_EVENT_TYPE_VOICE,
            JFG_SQUAD_EVENT_FLAG_DEFAULT,
            (u8)chosen_sfx
        );
    }
}

void charAnimSoundTick(OpaquePtr obj_raw, f32 prev_phase, f32 anim_speed) {
    const JfgPlayerCamActor *obj = obj_raw;
    const JfgCharSpeakState *char_state = obj->char_state;
    JfgCharVoiceEntry *voice_table = jfgGetCharVoiceTable();
    const JfgCharAnimCueGroup *cue_group;
    f32 start_phase = prev_phase;
    f32 end_phase;
    s32 wrapped = 0;

    if (char_state->surface_depth > 0.0f) {
        voice_table[4].sfx_table = jfgGetVoiceSfxArray(&gEngineDataVar_125);
        voice_table[5].sfx_table = jfgGetVoiceSfxArray(&gEngineDataVar_126);
    } else {
        voice_table[4].sfx_table = jfgGetVoiceSfxArray(&gEngineDataVar_123);
        voice_table[5].sfx_table = jfgGetVoiceSfxArray(&gEngineDataVar_124);
    }

    cue_group = jfgGetCharAnimCueTable()[char_state->char_slot];
    if (cue_group == NULL) {
        return;
    }

    end_phase = obj->anim_phase;
    if (anim_speed < 0.0f) {
        end_phase = 1.0f - end_phase;
        start_phase = 1.0f - start_phase;
    }
    if (end_phase < start_phase) {
        end_phase += 1.0f;
        wrapped = 1;
    }

    while (cue_group->anim_id != JFG_ANIM_CUE_TABLE_END) {
        if (cue_group->anim_id == obj->anim_id) {
            const JfgCharAnimCue *cue = cue_group->cues;
            s32 cue_idx;

            for (cue_idx = 0; cue_idx < (s32)cue_group->cue_count; cue_idx++, cue++) {
                f32 cue_phase = cue->phase;

                if ((wrapped != 0) && (cue_phase <= start_phase)) {
                    cue_phase += 1.0f;
                }
                if ((start_phase <= cue_phase) && (cue_phase <= end_phase)) {
                    switch (cue->action) {
                        case JFG_ANIM_CUE_SPEAK:
                            charSpeak(obj_raw, cue->sfx_category);
                            break;
                        case JFG_ANIM_CUE_SFX:
                            charPlaySoundEffect(obj_raw, cue->sfx_category);
                            break;
                        default:
                            break;
                    }
                }
            }
        }
        cue_group++;
    }
}

void player_helper_27(OpaquePtr player_obj_raw, OpaquePtr player_ctrl_raw, f32 dt_f) {
    JfgPlayerCamActor *player_obj = player_obj_raw;
    const JfgPlayerCamControl *player_ctrl = player_ctrl_raw;
    JfgCamControlObj *cam;
    const JfgTrackHeaderInfo *track_hdr;
    const JfgTrackLevelHeader *level_hdr;
    s16 cam_block;

    if ((s32)player_ctrl->player_id >= (s32)mainGetNumberOfCameras()) {
        return;
    }

    level_helper_8((s32)player_ctrl->player_id, player_obj->pos.x, player_obj->pos.y, player_obj->pos.z);

    if (animseqCamera(0, jfgGetControlCamOpaque()) == 0) {
        s32 dt_ticks = (s32)dt_f;
        u8 weapon_mode = player_ctrl->weapon_mode_568;

        if (player_ctrl->cam_override_5C0 != 0) {
            jfgInvokeCamTrapOverride(jfgGetControlCamOpaque(), player_ctrl->cam_override_5C0, dt_ticks);
        } else if (player_ctrl->fade_block_1FA != 0U) {
            jfgInvokeCamTrapTwoArg(jfgGetControlCamOpaque(), dt_ticks);
        } else if (player_ctrl->fade_block_198 != 0U) {
            jfgInvokeCamTrapTwoArg(jfgGetControlCamOpaque(), dt_ticks);
        } else if (player_ctrl->fade_block_1F9 == 2U) {
            jfgInvokeCamTrapTwoArg(jfgGetControlCamOpaque(), dt_ticks);
        } else if (player_ctrl->fade_block_1F9 != 0U) {
            player_helper_29(player_obj_raw, player_ctrl_raw, dt_f);
        } else if (player_ctrl->cam_mode_19D >= 2U) {
            jfgInvokeCamTrapThreeArg(jfgGetControlCamOpaque(), player_ctrl_raw, dt_ticks);
        } else if (staticcamInuse() != NULL) {
            staticcamPosition(jfgGetControlCamOpaque());
        } else if ((weapon_mode & JFG_CAM_WEAPON_MODE_TURRET) != 0U) {
            if (player_ctrl->cam_lock_18E != 0U) {
                jfgInvokeCamTrapThreeArg(player_obj_raw, jfgGetControlCamOpaque(), dt_ticks);
            } else {
                player_helper_28(&player_obj->rot_x, player_ctrl_raw, dt_f);
            }
        } else if ((player_ctrl->cam_flags_10D & JFG_CAM_FLAG_10D_COCKPIT) != 0U) {
            level_helper_1(jfgOpaqueToS32Addr(player_obj_raw), player_ctrl_raw, jfgF32ToS32Bits(dt_f));
        } else if ((player_ctrl->cam_flags_10D & JFG_CAM_FLAG_10D_ALT) != 0U) {
            jfgInvokeCamTrapTwoArg(jfgGetControlCamOpaque(), dt_ticks);
        } else if (player_ctrl->transformer_active != 0U) {
            jfgInvokeCamTrapTwoArg(jfgGetControlCamOpaque(), dt_ticks);
        } else if (weapon_mode == JFG_CAM_WEAPON_MODE_AIM_B) {
            level_helper_2(&player_obj->rot_x, player_ctrl_raw, dt_f);
        } else if ((player_ctrl->char_slot & JFG_VOICE_SLOT_MASK) == 3) {
            jfgInvokeCamTrapThreeArg(jfgGetControlCamOpaque(), player_obj_raw, dt_ticks);
        } else if (weapon_mode == JFG_CAM_WEAPON_MODE_SNIPER) {
            level_helper_2(&player_obj->rot_x, player_ctrl_raw, dt_f);
        } else if (lobbycamInuse() != NULL) {
            level_helper_3(player_obj_raw, player_ctrl_raw, dt_f);
        } else if (player_ctrl->cam_spring_1FC >= 0) {
            level_helper_4(player_obj_raw, player_ctrl_raw, dt_f);
        } else {
            level_helper_6(&player_obj->rot_x, player_ctrl_raw, dt_f);
        }
    }

    cam = jfgGetControlCamObj();
    track_hdr = jfgGetTrackHeader();
    if (track_hdr != NULL) {
        f32 floor_y = (f32)track_hdr->min_y - JFG_CAM_FLOOR_CLEARANCE;

        if (cam->pos.y < floor_y) {
            cam->pos.y += (floor_y - cam->pos.y) * gEngineDataVar_672;
        }
    }

    level_hdr = jfgGetActiveLevel();
    cam_block = trackGetBlock(cam->pos.x, cam->pos.y, cam->pos.z);
    if ((cam_block != -1) &&
        (cam_block != level_hdr->exempt_block_10E) &&
        (cam_block != level_hdr->exempt_block_110)) {
        cam->block_3E = cam_block;
    }

    if (player_obj->attached_obj != NULL) {
        const JfgTrackLevelHeader *cur_level = jfgGetActiveLevel();

        if (cur_level->skip_cam_offset == 0U) {
            player_obj->attached_obj->rel_pos.x = cam->pos.x - player_obj->pos.x;
            player_obj->attached_obj->rel_pos.y = cam->pos.y - player_obj->pos.y;
            player_obj->attached_obj->rel_pos.z = cam->pos.z - player_obj->pos.z;
        }
    }
}

void player_helper_28(s16 *player_obj_raw_s16, OpaquePtr player_ctrl_raw, f32 dt_f) {
    OpaquePtr player_obj_opaque = player_obj_raw_s16;
    const JfgPlayerCamActor *player_obj = player_obj_opaque;
    JfgPlayerCamControl *player_ctrl = player_ctrl_raw;
    const JfgCharWeaponInfo *char_info = mainGetGameCharacter((s32)player_ctrl->player_id, (s32)player_ctrl->char_slot);
    JfgCamPtrInfo *cam_ptr = camGetPtr();
    JfgCamControlObj *cam;
    Vec3s cam_angles;
    Vec3f offset_a;
    Vec3f offset_b;
    Vec3f target_pos;
    s16 pitch_input;
    f32 pitch_t = 0.0f;
    f32 rot_lerp = 1.0f;
    f32 pos_lerp = 1.0f;
    s32 dt_ticks = (s32)dt_f;

    player_ctrl->state_10A = 0;
    cam_ptr->fov = JFG_CAM_FOLLOW_FOV;

    cam_angles.x = player_obj->rot_x;
    cam_angles.z = 0;
    cam_angles.y = (s16)(-player_obj->rot_y);
    if (char_info->weapon_id != JFG_CAM_WEAPON_SPECIAL_7) {
        if (player_ctrl->cam_pitch_1E2 > 0) {
            cam_angles.y = (s16)(cam_angles.y - (((s32)player_ctrl->cam_pitch_1E2 * 0xDC) >> 8));
        } else {
            cam_angles.y = (s16)(cam_angles.y - (((s32)player_ctrl->cam_pitch_1E2 * 0xA0) >> 8));
        }
    } else {
        cam_angles.y = (s16)(cam_angles.y - player_ctrl->cam_pitch_1E2);
    }

    pitch_input = player_ctrl->cam_pitch_1E2;
    if (pitch_input >= 0x38F) {
        pitch_t = (f32)(pitch_input - 0x38E) / gEngineDataVar_673;
    }
    if (pitch_input < -0x38E) {
        pitch_t = (f32)(-0x38E - pitch_input) / gEngineDataVar_674;
    }
    if (pitch_t > 1.0f) {
        pitch_t = 1.0f;
    }

    offset_a.x = 0.0f;
    offset_a.y = 0.0f;
    offset_a.z = (JFG_CAM_FOLLOW_PITCH_PULL * pitch_t) + JFG_CAM_FOLLOW_BASE_DIST;
    cam_angles.y = (s16)(-cam_angles.y);
    jfgPointListRPY(1, &cam_angles.x, &offset_a, &offset_a);

    offset_b.x = 0.0f;
    offset_b.y = JFG_CAM_FOLLOW_HEIGHT;
    offset_b.z = 0.0f;
    jfgPointListRPY(1, &player_obj->rot_x, &offset_b, &offset_b);

    target_pos.x = offset_b.x + (player_obj->pos.x + offset_a.x);
    target_pos.y = offset_b.y + (player_obj->pos.y + offset_a.y);
    target_pos.z = offset_b.z + (player_obj->pos.z + offset_a.z);

    if (player_ctrl->smooth_cam != 0U) {
        rot_lerp = 1.0f - Powerf(JFG_CAM_SMOOTH_DAMP_FACTOR, dt_ticks);
    }

    cam = jfgGetControlCamObj();
    cam->rot_x = dAngle(cam->rot_x, (s16)(0x8000 - cam_angles.x), rot_lerp);
    cam->rot_y = dAngle(cam->rot_y, (s16)(-cam_angles.y), rot_lerp);
    cam->rot_z = dAngle(cam->rot_z, cam_angles.z, rot_lerp);

    if (player_ctrl->smooth_cam != 0U) {
        pos_lerp = 1.0f - Powerf(JFG_CAM_SMOOTH_DAMP_FACTOR, dt_ticks);
    }
    cam->pos.x += (target_pos.x - cam->pos.x) * pos_lerp;
    cam->pos.y += (target_pos.y - cam->pos.y) * pos_lerp;
    cam->pos.z += (target_pos.z - cam->pos.z) * pos_lerp;
}

void player_helper_29(f32 *player_obj_raw_f32, OpaquePtr player_ctrl_raw, f32 dt_f) {
    OpaquePtr player_obj_opaque = player_obj_raw_f32;
    const JfgPlayerCamActor *player_obj = player_obj_opaque;
    JfgPlayerCamControl *player_ctrl = player_ctrl_raw;
    JfgCamControlObj *cam = jfgGetControlCamObj();
    f32 dx = cam->pos.x - player_obj->pos.x;
    f32 dz = cam->pos.z - player_obj->pos.z;
    f32 dy = cam->pos.y - player_obj->pos.y;
    f32 horiz_dist = sqrtf((dx * dx) + (dz * dz));
    s32 dt_ticks = (s32)dt_f;
    s16 target_orbit_yaw = (s16)(0x6000 - player_obj->rot_x);
    f32 dist_blend;
    f32 new_dist;
    f32 new_dy;
    f32 goal_x;
    f32 goal_y;
    f32 goal_z;
    f32 pos_blend;
    Vec3f look_offset;
    f32 look_dx;
    f32 look_dy;
    f32 look_dz;
    s16 look_yaw;
    s16 look_pitch;
    f32 rot_blend;

    player_ctrl->orbit_yaw_104 = dAngle(
        player_ctrl->orbit_yaw_104,
        target_orbit_yaw,
        1.0f - Powerf(gEngineDataVar_675, dt_ticks)
    );

    dist_blend = 1.0f - Powerf(gEngineDataVar_676, dt_ticks);
    new_dist = horiz_dist + ((JFG_CAM_ORBIT_TARGET_DIST - horiz_dist) * dist_blend);
    new_dy = dy + ((JFG_CAM_ORBIT_TARGET_HEIGHT - dy) * dist_blend);

    goal_x = (Sinf((u32)(s32)player_ctrl->orbit_yaw_104) * new_dist) + player_obj->pos.x;
    goal_y = player_obj->pos.y + new_dy;
    goal_z = player_obj->pos.z - (Cosf((s32)player_ctrl->orbit_yaw_104) * new_dist);

    pos_blend = 1.0f - Powerf(gEngineDataVar_677, dt_ticks);
    cam->pos.x += (goal_x - cam->pos.x) * pos_blend;
    cam->pos.y += (goal_y - cam->pos.y) * pos_blend;
    cam->pos.z += (goal_z - cam->pos.z) * pos_blend;

    look_offset.x = 0.0f;
    look_offset.y = JFG_CAM_ORBIT_LOOK_Y;
    look_offset.z = JFG_CAM_ORBIT_LOOK_Z;
    jfgPointListRPY(1, &player_obj->rot_x, &look_offset, &look_offset);

    look_dx = cam->pos.x - (look_offset.x + player_obj->pos.x);
    look_dy = cam->pos.y - (look_offset.y + player_obj->pos.y);
    look_dz = cam->pos.z - (look_offset.z + player_obj->pos.z);

    look_yaw = (s16)(0x8000 - Arctanf(look_dx, look_dz));
    look_pitch = (s16)Arctanf(look_dy, sqrtf((look_dx * look_dx) + (look_dz * look_dz)));

    rot_blend = 1.0f - Powerf(gEngineDataVar_678, dt_ticks);
    cam->rot_x = dAngle(cam->rot_x, look_yaw, rot_blend);
    cam->rot_y = dAngle(cam->rot_y, look_pitch, rot_blend);
    cam->rot_z = dAngle(cam->rot_z, 0, rot_blend);
}
