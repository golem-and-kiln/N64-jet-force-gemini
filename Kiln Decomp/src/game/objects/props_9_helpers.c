/* Tail command handlers for animseqProcessCommandList (audio fades, object animations, lighting, level transitions). */

#include "game_api.h"
#include "subsystems/wave4b_objects_b15.h"

static void animseqCmdSetTextureScrollMode(JfgAnimseqObj *obj, s32 bone_idx, u16 scroll_rate, u16 mode) {
    JfgAnimseqModelInst *model_inst = obj->model_slots[obj->active_model_slot];
    JfgAnimseqModelDef *model_def = model_inst->model_def;
    JfgAnimseqBoneInst *bone_inst;
    u32 bone_flags;
    JfgAnimseqTexEntry *tex;

    if (bone_idx >= (s32)model_def->bone_count_10) {
        return;
    }

    bone_inst = &model_inst->bones_74[bone_idx];
    bone_flags = bone_inst->flags_04;
    tex = model_def->textures_18[bone_flags & 0xFFU].tex;

    bone_inst->flags_04 = bone_flags & JFG_ANIM_TEX_MODE_MASK;
    tex->flags_06 = (s16)((s32)tex->flags_06 & (s32)JFG_ANIM_TEX_MODE_MASK);
    tex->rate_14 = (s16)(((s32)scroll_rate << 8) / 6000);

    if (mode == 1U) {
        bone_inst->flags_04 |= JFG_ANIM_TEX_MODE_1_BIT;
        tex->flags_06 = (s16)((s32)tex->flags_06 | (s32)JFG_ANIM_TEX_MODE_1_BIT);
    } else if (mode == 2U) {
        bone_inst->flags_04 |= JFG_ANIM_TEX_MODE_2_BIT;
        tex->flags_06 = (s16)((s32)tex->flags_06 | (s32)JFG_ANIM_TEX_MODE_2_BIT);
    }
}

void animseqProcessCommandListStepTail(JfgAnimseqProcessCommandListState *st) {
    u16 *cmd = st->loc_s2;
    u32 sub_arg = (u32)(st->loc_s1 & 0xFFU);
    s32 step = jfgAnimseqCmdGetStep(st);

    switch (step) {
    case 45: {
        f32 duration_frames = (f32)cmd[2] * 60.0f;
        cmd += 3;
        trackFadeTime = (s16)(s32)(duration_frames * st->tmp_f22);
        trackFadeCount = trackFadeTime;
        trackFadeStart = trackFade;
        trackFadeEnd = (s16)sub_arg;
        break;
    }
    case 46: {
        u16 word2 = cmd[2];
        u16 word3 = cmd[3];
        u16 word4 = cmd[4];
        u16 word5 = cmd[5];
        u16 word6 = cmd[6];
        cmd += 7;
        jfgAnimseqTrapReleaseBits(
            sub_arg,
            (s32)(s16)word2 >> 8,
            (u32)(word2 & 0xFFU),
            (u32)(word3 & 0xFF00U),
            (u32)(word3 & 0xFFU) << 8,
            (u32)(word4 & 0xFF00U),
            (u32)(word4 & 0xFFU) << 8,
            word5,
            word6
        );
        break;
    }
    case 47: {
        u16 word2 = cmd[2];
        s32 word3_i = (s32)(f32)cmd[3];
        u16 word4 = cmd[4];
        u16 word5 = cmd[5];
        u16 word6 = cmd[6];
        cmd += 7;
        jfgAnimseqTrapStartCaption(
            word2,
            word3_i,
            word4,
            word5,
            (s32)(s16)word6 >> 8,
            (u32)(word6 & 0xFFU),
            sub_arg
        );
        break;
    }
    case 48: {
        u16 word2 = cmd[2];
        s32 anim_id = ((s32)(s16)word2 >> 8) & 0xFF;
        u8 cur_06 = (u8)(word2 & 0xFFU);
        f32 blend = (f32)cmd[3] / 16384.0f;
        f32 rate = (f32)cmd[4] / 16384.0f;
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 5;
        if ((path != NULL) && (path->obj != NULL)) {
            objAnimSetMove(path->obj, (s8)anim_id, blend);
            path->cur_06 = cur_06;
            path->rate_0C = rate;
        }
        break;
    }
    case 49: {
        u16 model_slot = cmd[2];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 3;
        if ((path != NULL) && (path->obj != NULL)) {
            JfgAnimseqObj *obj = path->obj;
            if ((s32)model_slot < (s32)obj->def->model_slot_count) {
                obj->active_model_slot = (s8)model_slot;
            }
        }
        break;
    }
    case 50: {
        u32 flag_mask = ((u32)cmd[2] << 16) | (u32)cmd[3];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 4;
        if ((path != NULL) && (path->obj != NULL)) {
            path->obj->flags_84 |= flag_mask;
        }
        break;
    }
    case 51: {
        u32 flag_mask = ((u32)cmd[2] << 16) | (u32)cmd[3];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 4;
        if ((path != NULL) && (path->obj != NULL)) {
            path->obj->flags_84 &= ~flag_mask;
        }
        break;
    }
    case 52: {
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 2;
        if ((path != NULL) && (path->obj != NULL)) {
            path->obj->flags_06 &= (s16)~JFG_ANIM_OBJ_FLAG_HIDDEN;
        }
        break;
    }
    case 53: {
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 2;
        if ((path != NULL) && (path->obj != NULL)) {
            path->obj->flags_06 |= JFG_ANIM_OBJ_FLAG_HIDDEN;
        }
        break;
    }
    case 54: {
        u16 value = cmd[2];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 3;
        if (path != NULL) {
            if (path->obj != NULL) {
                path->obj->param_8C = (s32)value;
            }
        } else {
            animTemp = (s32)value;
        }
        break;
    }
    case 55: {
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        u16 enable = cmd[2];
        cmd += 3;
        if ((path != NULL) && (path->obj != NULL)) {
            if (enable != 0U) {
                path->obj->flags_06 |= JFG_ANIM_OBJ_FLAG_VISIBLE_BIT2;
            } else {
                path->obj->flags_06 &= (s16)~JFG_ANIM_OBJ_FLAG_VISIBLE_BIT2;
            }
        }
        break;
    }
    case 56: {
        u16 new_val = cmd[2];
        f32 dur_cs = (f32)cmd[3];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 4;
        if ((path != NULL) && (path->obj != NULL)) {
            u8 prev_val = path->cur_anim_id;
            path->cur_anim_id = (u8)new_val;
            path->blend_timer = 0U;
            path->prev_anim_id = prev_val;
            path->blend_duration = (u8)(s32)((dur_cs / 100.0f) * 60.0f);
            path->obj->prev_anim_id = (s8)prev_val;
        }
        break;
    }
    case 57: {
        u16 word2 = cmd[2];
        s32 slot_idx = (s32)(s16)word2 >> 8;
        u8 sub_val = (u8)(word2 & 0xFFU);
        f32 dur_cs = (f32)cmd[3];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 4;
        if ((path != NULL) && (path->obj != NULL)) {
            JfgAnimseqObj *obj = path->obj;
            if ((obj->obj_type == JFG_ANIM_OBJ_TYPE_TURRET_5F) ||
                (obj->obj_type == JFG_ANIM_OBJ_TYPE_TURRET_96)) {
                JfgAnimseqSubObjEntry *entries = obj->state_ptr;
                JfgAnimseqSubObjEntry *entry = &entries[slot_idx];
                if (entry->sub_obj_00 != NULL) {
                    u8 prev_val = entry->cur_anim_id;
                    entry->target_anim_id = (s8)sub_val;
                    entry->blend_timer = 0;
                    entry->prev_anim_id = prev_val;
                    entry->blend_duration = (s8)(s32)((dur_cs / 100.0f) * 60.0f);
                }
            }
        }
        break;
    }
    case 58: {
        u16 word2 = cmd[2];
        u16 word3 = cmd[3];
        u16 word4 = cmd[4];
        f32 speed_val = (f32)cmd[5];
        s32 pt_idx = (s32)(s16)word2 >> 8;
        u32 bullet_a = (u32)(word2 & 0xFFU);
        s32 bullet_b = (s32)(s16)word3 >> 8;
        u32 bullet_c = (u32)(word3 & 0xFFU);
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 6;
        if ((path != NULL) && (path->obj != NULL)) {
            JfgAnimseqObj *obj = path->obj;
            if ((obj->attach_pts_74 != NULL) && (pt_idx < (s32)obj->def->attach_count_74)) {
                jfgAnimseqTrapFireBullet(obj->attach_pts_74[pt_idx], bullet_a, bullet_b, bullet_c, word4, speed_val, 1);
            }
        }
        break;
    }
    case 59: {
        u16 word2 = cmd[2];
        u16 word3 = cmd[3];
        u16 word4 = cmd[4];
        f32 speed_val = (f32)cmd[5];
        s32 pt_idx = (s32)(s16)word2 >> 8;
        u32 bullet_a = (u32)(word2 & 0xFFU);
        s32 bullet_b = (s32)(s16)word3 >> 8;
        u32 bullet_c = (u32)(word3 & 0xFFU);
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 6;
        if ((path != NULL) && (path->obj != NULL)) {
            JfgAnimseqObj *obj = path->obj;
            if ((obj->attach_pts_78 != NULL) && (pt_idx < (s32)obj->def->attach_count_78)) {
                jfgAnimseqTrapFireBullet(obj->attach_pts_78[pt_idx], bullet_a, bullet_b, bullet_c, word4, speed_val, 0);
            }
        }
        break;
    }
    case 60: {
        u8 val = jfgAnimseqU16AsBytes(cmd)[5];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 3;
        if ((path != NULL) && (path->obj != NULL)) {
            path->obj->anim_flags_9F = val;
        }
        break;
    }
    case 61: {
        f32 val_f2 = (f32)(s16)cmd[3] * 0.00390625f;
        f32 val_f0 = (f32)(s16)cmd[4] * 0.00390625f;
        u8 mode = jfgAnimseqU16AsBytes(cmd)[5];
        u16 sub_mode = cmd[5];
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 6;
        if ((path != NULL) && (path->obj != NULL)) {
            JfgAnimseqObj *obj = path->obj;
            JfgAnimseqObjExtra50 *extra = obj->extra_50;
            if ((extra != NULL) && (mode < 9U)) {
                JfgAnimseqSub1C *sub1c;
                switch ((s32)mode) {
                case JFG_SW_0:
                    extra->mode_0C = 0;
                    break;
                case JFG_SW_1:
                    extra->mode_0C = 5;
                    extra->sub_mode_0D = 1;
                    break;
                case JFG_SW_2:
                case JFG_SW_3:
                case JFG_SW_4:
                    extra->mode_0C = 1;
                    extra->sub_mode_0D = (s8)((s32)mode - 1);
                    break;
                case JFG_SW_5:
                case JFG_SW_6:
                case JFG_SW_7:
                case JFG_SW_8:
                    extra->mode_0C = (mode == 5U) ? 0x0D : 9;
                    sub1c = extra->sub_1C;
                    if ((sub1c != NULL) && ((sub1c->flags_0C & 8U) != 0U)) {
                        sub1c->param_BA = (s8)sub_mode;
                        sub1c->sub_0D = (mode == 5U) ? 1 : (s8)((s32)mode - 5);
                        if (sub_mode == 0U) {
                            sub1c->val_00 = extra->val_00;
                            sub1c->val_AC = obj->def->param_5C;
                        } else if (sub_mode == 2U) {
                            sub1c->val_00 = val_f2;
                            sub1c->val_AC = val_f0;
                        }
                    }
                    break;
                default:
                    break;
                }
            }
        }
        break;
    }
    case 62: {
        u16 word2 = cmd[2];
        u16 word3 = cmd[3];
        u16 word4 = cmd[4];
        u16 word5 = cmd[5];
        f32 dur_sec = (f32)cmd[6];
        s32 light_a = (s32)(s16)word2 >> 8;
        u32 light_b = (u32)(word2 & 0xFFU);
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 7;
        if ((path != NULL) && (path->obj != NULL)) {
            s32 dur_frames = (s32)(dur_sec * st->tmp_f22 * 60.0f);
            jfgAnimseqTrapAddChangeLight(path->obj, light_a, light_b, word3, word4, word5, dur_frames);
        }
        break;
    }
    case 63: {
        u16 word2 = cmd[2];
        u16 scroll_rate = cmd[3];
        s32 bone_idx = (s32)(word2 & 0xFF00U) >> 8;
        u16 mode = word2 & 0xFFU;
        JfgAnimseqPath *path = jfgAnimseqGetPath((s32)sub_arg);
        cmd += 4;
        if ((path != NULL) && (path->obj != NULL)) {
            animseqCmdSetTextureScrollMode(path->obj, bone_idx, scroll_rate, mode);
        }
        break;
    }
    case 64:
        cmd += 2;
        jfgAnimseqTrapSubtitlesToggle(1);
        break;
    case 65:
        cmd += 2;
        jfgAnimseqTrapSubtitlesToggle(0);
        break;
    case 66:
        cmd += 2;
        mainSyncNextLevel();
        break;
    case 67:
        cmd += 2;
        if ((mainGetGameFlag(JFG_ANIMSEQ_FLAG_END_A) != 0) &&
            (mainGetGameFlag(JFG_ANIMSEQ_FLAG_END_B) != 0) &&
            (mainGetGameFlag(JFG_ANIMSEQ_FLAG_END_C) != 0)) {
            u8 next_char = (u8)mainGetNextCharacter();
            mainChangeLevel(JFG_ANIMSEQ_END_LEVEL_TARGET, (s32)next_char, 0, (s32)frontGetMode(), 1, 0);
        } else {
            mainFrontInit(5, 0x7F, 0);
            frontCharSelectSetQuitMode(0);
        }
        break;
    case 68: {
        u16 flag_id = cmd[2];
        cmd += 3;
        mainSetGameFlag((s32)flag_id, (s32)sub_arg);
        break;
    }
    case 69: {
        f32 target_val = (f32)sub_arg;
        f32 dur_frames_f = (f32)cmd[2] * 60.0f;
        s32 dur_frames;
        cmd += 3;
        dur_frames = (s32)(dur_frames_f * st->tmp_f22);
        gEngineDataVar_508 = dur_frames;
        if (dur_frames > 0) {
            gEngineDataVar_507 = (target_val - gEngineDataVar_506) / (f32)dur_frames;
        } else {
            gEngineDataVar_506 = target_val;
        }
        break;
    }
    case 70: {
        u16 level_word = cmd[2];
        s32 char_sel = ((s32)(s16)st->loc_s1 >> 4) & 0xF;
        u16 level_id = level_word & JFG_ANIMSEQ_LEVEL_CURRENT;
        s32 param_a2 = (s32)(s16)level_word >> 12;
        s32 anim_group = (s32)(st->loc_s1 & 0xFU);
        s32 next_char;
        s32 chosen_char;
        s32 front_mode;
        cmd += 3;
        if (level_id == JFG_ANIMSEQ_LEVEL_CURRENT) {
            level_id = (u16)jfgAnimseqGetGameCurrentLevelId();
        }
        next_char = (s32)mainGetNextCharacter();
        if (char_sel != 0) {
            chosen_char = char_sel - 1;
            if (((next_char & 3) == 3) && ((chosen_char & 3) != 3)) {
                chosen_char = (s32)(u8)racingCharacter;
            }
        } else {
            chosen_char = next_char;
        }
        front_mode = (level_id == JFG_ANIMSEQ_LEVEL_SPECIAL_168) ? JFG_ANIMSEQ_FRONT_MODE_SPECIAL : (s32)frontGetMode();
        mainChangeLevel((s32)level_id, chosen_char, param_a2, front_mode, 1, 0);
        mainSetAnimGroup((s16)anim_group);
        break;
    }
    case 71: {
        u16 cmd_time_cs = cmd[0];
        gEngineDataVar_504 = (u32)(((s32)st->loc_v1 * 60) / 100);
        gEngineDataVar_505 = (f32)cmd_time_cs * st->tmp_f22;
        cmd += 2;
        playing = (s32)(s8)sub_arg;
        break;
    }
    case 72:
        cmd += 2;
        joyDisable((s32)(sub_arg & 3U));
        break;
    case 73:
        cmd += 2;
        joyEnable((s32)(sub_arg & 3U));
        break;
    case 74: {
        u16 cmd_time_cs = cmd[0];
        gEngineDataVar_504 -= (u32)(((s32)st->loc_v1 * 60) / 100);
        cmd = jfgAnimseqCmdPtrFromU32(gEngineDataVar_501);
        gEngineDataVar_505 = st->tmp_f0 - ((f32)cmd_time_cs * st->tmp_f22);
        break;
    }
    default:
        jfgAnimseqCmdSetStep(st, -1);
        return;
    }

    st->loc_s2 = cmd;
    st->loc_s1 = cmd[1];
    jfgAnimseqCmdSetStep(st, JFG_ANIMSEQ_CMD_RETURN_LOOP);
}
