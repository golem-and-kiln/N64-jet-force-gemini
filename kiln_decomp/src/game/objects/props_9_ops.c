/* Animation sequence command-list interpreter controlling paths, audio, weather, fades, and objects. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b16.h"

static u16 *animseqExecPathCmd(u16 *cmd_ptr, u16 cmd_word, f32 time_delta, f32 time_scale) {
    u32 opcode = (cmd_word >> 8) & 0xFFU;
    u32 arg = cmd_word & 0xFFU;
    OpaquePtr path_raw = jfgB16GetAnimPathSlot(arg);
    JfgAnimSeqPath *path = jfgB16PathFromOpaque(path_raw);

    switch ((s32)opcode) {
        case JFG_ANIMSEQ_CMD_START_PATH:
            cmd_ptr += 2;
            animseqStartPath((s32)arg);
            jfgB16TrapAnimSeqPathStart(path_raw, time_delta);
            break;

        case JFG_ANIMSEQ_CMD_STOP_PATH:
            cmd_ptr += 2;
            animseqStopPath((s32)arg);
            break;

        case JFG_ANIMSEQ_CMD_RESET_PATH:
            cmd_ptr += 2;
            if (path != NULL) {
                if ((path->flags_16 & JFG_ANIMSEQ_PATH_FLAG_ACTIVE) != 0U) {
                    animseqResetPath((s32)arg);
                    animseqStartPath((s32)arg);
                    jfgB16TrapAnimSeqPathStart(path_raw, time_delta);
                } else {
                    animseqResetPath((s32)arg);
                }
            }
            break;

        case JFG_ANIMSEQ_CMD_SET_CAMERA:
            cmd_ptr += 2;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);
                u8 updated_flags = (u8)(path->flags_16 | JFG_ANIMSEQ_PATH_FLAG_CAMERA);

                path->flags_16 = updated_flags;
                if ((obj != NULL) && ((updated_flags & JFG_ANIMSEQ_PATH_FLAG_MASK_STOP) != 0U)) {
                    jfgB16SetAnimCameraFromObj(obj);
                }
            }
            break;

        case JFG_ANIMSEQ_CMD_CLEAR_CAMERA:
            cmd_ptr += 2;
            if (path != NULL) {
                path->flags_16 &= JFG_ANIMSEQ_PATH_FLAG_CLEAR_CAM;
            }
            break;

        case JFG_ANIMSEQ_CMD_HOLD_PATH:
            cmd_ptr += 2;
            animseqHoldPath((s32)arg);
            break;

        case JFG_ANIMSEQ_CMD_SET_PATH_NODE: {
            u16 val = cmd_ptr[2];

            cmd_ptr += 3;
            if (path != NULL) {
                path->cur_07 = (u8)((val >> 8) & 0xFFU);
                path->remaining_nodes = (u8)(val & 0xFFU);
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_SET_PATH_PROGRESS: {
            f32 progress = (f32)cmd_ptr[2] * gEngineDataVar_1005;

            cmd_ptr += 3;
            if (path != NULL) {
                path->progress_10 = progress;
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_FADE_PATH_RATE: {
            f32 target_rate = (f32)cmd_ptr[2] * time_scale;
            f32 dur_sec = (f32)cmd_ptr[3];

            cmd_ptr += 4;
            if (path != NULL) {
                s16 fade_frames = (s16)(s32)(dur_sec * JFG_ANIMSEQ_FRAME_RATE_HZ * time_scale);

                path->fade_frames_2A = fade_frames;
                if (fade_frames == 0) {
                    path->rate_cur_2C = target_rate;
                } else {
                    path->rate_step_30 = (target_rate - path->rate_cur_2C) / (f32)fade_frames;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_LOCK_PATH:
            cmd_ptr += 2;
            animseqLockPath((s32)arg);
            break;

        case JFG_ANIMSEQ_CMD_UNLOCK_PATH:
            cmd_ptr += 2;
            animseqUnLockPath((s32)arg);
            break;

        default:
            break;
    }

    return cmd_ptr;
}

static u16 *animseqExecAudioCmd(u16 *cmd_ptr, u16 cmd_word, f32 time_delta) {
    u32 opcode = (cmd_word >> 8) & 0xFFU;
    u32 arg = cmd_word & 0xFFU;

    switch ((s32)opcode) {
        case JFG_ANIMSEQ_CMD_SND_PLAY: {
            u16 sound_id = cmd_ptr[2];

            cmd_ptr += 3;
            amSndPlay((s32)sound_id, NULL);
            break;
        }

        case JFG_ANIMSEQ_CMD_TUNE_PLAY:
            cmd_ptr += 2;
            amTunePlay((u8)arg);
            amTuneResetFade();
            break;

        case JFG_ANIMSEQ_CMD_TUNE_FADE: {
            f32 dur_sec = (f32)cmd_ptr[2] / JFG_ANIMSEQ_TIME_SCALE_CS;

            cmd_ptr += 3;
            amTuneSetFade(dur_sec - time_delta, (s32)arg);
            break;
        }

        case JFG_ANIMSEQ_CMD_TUNE_VOLUME:
            cmd_ptr += 2;
            amTuneSetVolume((s32)arg);
            amTuneResetFade();
            break;

        case JFG_ANIMSEQ_CMD_AMBIENT_PLAY:
            cmd_ptr += 2;
            amAmbientPlay((u8)arg);
            amAmbientResetFade();
            break;

        case JFG_ANIMSEQ_CMD_AMBIENT_FADE: {
            f32 dur_sec = (f32)cmd_ptr[2] / JFG_ANIMSEQ_TIME_SCALE_CS;

            cmd_ptr += 3;
            amAmbientSetFade(dur_sec - time_delta, (s32)arg);
            break;
        }

        case JFG_ANIMSEQ_CMD_AMBIENT_VOLUME:
            cmd_ptr += 2;
            amAmbientSetVolume((u8)arg);
            amAmbientResetFade();
            break;

        case JFG_ANIMSEQ_CMD_SLOT_SND_PLAY: {
            s32 *snd_slot = &jfgB16GetAnimSndSlots()[arg];
            u16 sound_id = cmd_ptr[2];

            cmd_ptr += 3;
            if (*snd_slot != 0) {
                jfgB16AmSndStop(*snd_slot);
                *snd_slot = 0;
            }
            amSndPlay((s32)sound_id, snd_slot);
            break;
        }

        case JFG_ANIMSEQ_CMD_SLOT_SND_STOP: {
            s32 *snd_slot = &jfgB16GetAnimSndSlots()[arg];

            cmd_ptr += 2;
            if (*snd_slot != 0) {
                jfgB16AmSndStop(*snd_slot);
                *snd_slot = 0;
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SND_PLAY: {
            OpaquePtr path_raw = jfgB16GetAnimPathSlot(arg);
            u16 sound_id = cmd_ptr[2];

            cmd_ptr += 3;
            if (path_raw != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    if (obj->snd_handle_88 != 0) {
                        amSndStopXYZ(obj->snd_handle_88);
                        obj->snd_handle_88 = 0;
                    }
                    jfgB16AmSndPlayXYZ(
                        sound_id,
                        obj->pos.x,
                        obj->pos.y,
                        obj->pos.z,
                        1U,
                        &obj->snd_handle_88
                    );
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SND_STOP: {
            OpaquePtr path_raw = jfgB16GetAnimPathSlot(arg);

            cmd_ptr += 2;
            if (path_raw != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if ((obj != NULL) && (obj->snd_handle_88 != 0)) {
                    amSndStopXYZ(obj->snd_handle_88);
                    obj->snd_handle_88 = 0;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_SET_PATH_PARAM28: {
            OpaquePtr path_raw = jfgB16GetAnimPathSlot(arg);
            JfgAnimSeqPath *path = jfgB16PathFromOpaque(path_raw);
            u16 val = cmd_ptr[2];

            cmd_ptr += 3;
            if (path != NULL) {
                path->path_byte_28 = (s8)((val >> 8) & 0xFFU);
                path->path_byte_29 = (s8)(val & 0xFFU);
            }
            break;
        }

        default:
            break;
    }

    return cmd_ptr;
}

static u16 *animseqExecSceneCmd(
    u16 *cmd_ptr,
    u16 cmd_word,
    f32 time_delta,
    f32 time_scale
) {
    u32 opcode = (cmd_word >> 8) & 0xFFU;
    u32 arg = cmd_word & 0xFFU;

    switch ((s32)opcode) {
        case JFG_ANIMSEQ_CMD_SCREEN_FADE: {
            u16 w4 = cmd_ptr[2];
            u16 w6 = cmd_ptr[3];
            f32 time1_cs = (f32)cmd_ptr[4];
            f32 time2_cs = (f32)cmd_ptr[5];
            u8 fade_r = (u8)((w4 >> 8) & 0xFFU);
            u8 fade_flag = (u8)(w4 & 0xFFU);
            u8 fade_g = (u8)((w6 >> 8) & 0xFFU);
            u8 fade_b = (u8)(w6 & 0xFFU);

            cmd_ptr += 6;
            if ((arg & 0x0FU) == JFG_ANIMSEQ_FADE_SUBMODE_ALT) {
                s32 alpha = (fade_flag != 0U) ? 0 : 0xFF;
                s32 dur_frames = (s32)((time1_cs * time_scale) * JFG_ANIMSEQ_FRAME_RATE_HZ);

                jfgB16TrapAnimSeqFade(fade_r, fade_g, fade_b, alpha, dur_frames);
            } else {
                JfgAnimSeqClearScreenDesc clear_desc;

                clear_desc.flags = (fade_flag != 0U)
                    ? (u8)(arg | JFG_ANIMSEQ_CLEAR_FLAG_HOLD)
                    : (u8)arg;
                clear_desc.r = fade_r;
                clear_desc.g = fade_g;
                clear_desc.b = fade_b;
                clear_desc.fade_in_frames = (s16)(s32)(
                    (time1_cs / JFG_ANIMSEQ_TIME_SCALE_CS) * JFG_ANIMSEQ_FRAME_RATE_HZ
                );
                clear_desc.hold_frames = (time2_cs > 0.0f)
                    ? (s16)(s32)((time2_cs / JFG_ANIMSEQ_TIME_SCALE_CS) * JFG_ANIMSEQ_FRAME_RATE_HZ)
                    : JFG_ANIMSEQ_CLEAR_HOLD_FOREVER;
                jfgB16SetupClearScreen(&clear_desc);
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_SUBTITLE_START:
            cmd_ptr += 2;
            subtitleStart((s32)arg);
            break;

        case JFG_ANIMSEQ_CMD_SUBTITLE_FREE:
            cmd_ptr += 2;
            subtitlesFree();
            break;

        case JFG_ANIMSEQ_CMD_WEATHER_INTENSITY: {
            f32 dur_cs = (f32)cmd_ptr[2];
            s32 intensity = (s32)(((f32)arg / JFG_ANIMSEQ_WEATHER_MAX) * gEngineDataVar_1006);
            s32 frames = (s32)((dur_cs * time_scale) * JFG_ANIMSEQ_FRAME_RATE_HZ);

            cmd_ptr += 3;
            changeWeather(0, 0, 0, intensity, 0xFFFF, frames);
            break;
        }

        case JFG_ANIMSEQ_CMD_WEATHER_WIND: {
            u16 dur_val = cmd_ptr[2];
            s16 wind_x = (s16)cmd_ptr[3];
            s16 wind_y = (s16)cmd_ptr[4];
            s16 wind_z = (s16)cmd_ptr[5];

            cmd_ptr += 6;
            changeWeather(
                (s32)((f32)wind_x * JFG_ANIMSEQ_FIXED_SCALE_8),
                (s32)((f32)wind_y * JFG_ANIMSEQ_FIXED_SCALE_8),
                (s32)((f32)wind_z * JFG_ANIMSEQ_FIXED_SCALE_8),
                1,
                1,
                (s32)dur_val
            );
            break;
        }

        case JFG_ANIMSEQ_CMD_TRACK_FADE_FOG: {
            u16 w4 = cmd_ptr[2];
            f32 target_sec = (f32)cmd_ptr[3] / JFG_ANIMSEQ_TIME_SCALE_CS;
            u16 w8 = cmd_ptr[4];
            u16 wA = cmd_ptr[5];
            s32 a2 = (s32)((w4 >> 8) & 0xFFU);
            s8 a3 = (s8)(w4 & 0xFFU);

            cmd_ptr += 6;
            trackFadeFog(0, (s32)arg, a2, a3, (s32)w8, (s32)wA, target_sec - time_delta);
            break;
        }

        case JFG_ANIMSEQ_CMD_EXPLOSION: {
            OpaquePtr path_raw = jfgB16GetAnimPathSlot(arg);
            s16 expl_type = (s16)cmd_ptr[2];

            cmd_ptr += 3;
            if (path_raw != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    explosionStart(
                        expl_type,
                        (s16)obj->pos.x,
                        (s16)obj->pos.y,
                        (s16)obj->pos.z,
                        0x64,
                        0
                    );
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_CAM_SHAKE: {
            f32 p1 = (f32)cmd_ptr[2] / JFG_ANIMSEQ_TIME_SCALE_CS;
            f32 p2 = (f32)cmd_ptr[3] / JFG_ANIMSEQ_TIME_SCALE_CS;
            f32 p3 = (f32)cmd_ptr[4] / JFG_ANIMSEQ_TIME_SCALE_CS;

            cmd_ptr += 5;
            camStartShake(0, p1, p2, p3, (s32)arg);
            break;
        }

        case JFG_ANIMSEQ_CMD_TRACK_TEX_RATE: {
            u16 tex_idx = cmd_ptr[2];
            u16 speed = cmd_ptr[3];
            JfgB16TrackHeader *trk = jfgB16GetAnimSeqTrack();

            cmd_ptr += 4;
            if ((trk != NULL) && ((s32)tex_idx < trk->tex_count)) {
                JfgB16TrackTex *tex = trk->textures[tex_idx].tex;

                if (tex != NULL) {
                    tex->anim_rate_14 = (s16)(((s32)speed << 8) / JFG_ANIMSEQ_TEX_RATE_DIVISOR);
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_SCROLL_UV: {
            u16 mode = cmd_ptr[2];
            s32 target_u = ((s32)(s16)cmd_ptr[3] << 16) / JFG_ANIMSEQ_TEX_RATE_DIVISOR;
            s32 target_v = ((s32)(s16)cmd_ptr[4] << 16) / JFG_ANIMSEQ_TEX_RATE_DIVISOR;
            f32 dur_cs = (f32)cmd_ptr[5];
            JfgAnimSeqScrollEntry *entry = &jfgB16GetAnimScrollTable()[arg & JFG_ANIMSEQ_SCROLL_SLOT_MASK];
            s16 frames;

            cmd_ptr += 6;
            entry->mode = (s8)mode;
            frames = (s16)(s32)(dur_cs * gEngineDataVar_1007);
            entry->frames = frames;
            entry->u_step = (target_u - entry->u_cur) / (s32)frames;
            entry->v_step = (target_v - entry->v_cur) / (s32)frames;
            break;
        }

        case JFG_ANIMSEQ_CMD_OVERLAY_EVT_74: {
            u16 w4 = cmd_ptr[2];
            u16 w6 = cmd_ptr[3];
            s32 mode_flag = (s32)((w4 >> 8) & 0xFFU);

            cmd_ptr += 4;
            if (mode_flag != 0) {
                jfgB16TrapAnimSeqOverlay74Ext(
                    arg,
                    (s32)(w4 & 0xFFU),
                    (s32)((w6 >> 8) & 0xFFU),
                    (s32)(w6 & 0xFFU),
                    mode_flag
                );
            } else {
                jfgB16TrapAnimSeqOverlay74Simple(arg);
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_TRACK_FADE: {
            f32 dur_cs = (f32)cmd_ptr[2];

            cmd_ptr += 3;
            trackFadeTime = (s16)(s32)((dur_cs * JFG_ANIMSEQ_FRAME_RATE_HZ) * time_scale);
            trackFadeCount = trackFadeTime;
            trackFadeStart = trackFade;
            trackFadeEnd = (s16)arg;
            break;
        }

        case JFG_ANIMSEQ_CMD_OVERLAY_EVT_76: {
            u16 w4 = cmd_ptr[2];
            u16 w6 = cmd_ptr[3];
            u16 w8 = cmd_ptr[4];
            u16 wA = cmd_ptr[5];
            u16 wC = cmd_ptr[6];

            cmd_ptr += 7;
            jfgB16TrapAnimSeqOverlay76(
                arg,
                (s32)((w4 >> 8) & 0xFFU),
                (s32)(w4 & 0xFFU),
                (s32)(w6 & 0xFF00U),
                (s32)((w6 & 0xFFU) << 8),
                (s32)(w8 & 0xFF00U),
                (s32)((w8 & 0xFFU) << 8),
                wA,
                wC
            );
            break;
        }

        case JFG_ANIMSEQ_CMD_OVERLAY_EVT_77: {
            u16 w4 = cmd_ptr[2];
            s32 dur_cs_int = (s32)(f32)cmd_ptr[3];
            u16 w8 = cmd_ptr[4];
            u16 wA = cmd_ptr[5];
            u16 wC = cmd_ptr[6];

            cmd_ptr += 7;
            jfgB16TrapAnimSeqOverlay77(
                w4,
                dur_cs_int,
                w8,
                wA,
                (s32)((wC >> 8) & 0xFFU),
                (s32)(wC & 0xFFU),
                arg
            );
            break;
        }

        default:
            break;
    }

    return cmd_ptr;
}

static u16 *animseqExecObjectCmd(u16 *cmd_ptr, u16 cmd_word, f32 time_scale) {
    u32 opcode = (cmd_word >> 8) & 0xFFU;
    u32 arg = cmd_word & 0xFFU;
    OpaquePtr path_raw = jfgB16GetAnimPathSlot(arg);
    JfgAnimSeqPath *path = jfgB16PathFromOpaque(path_raw);

    switch ((s32)opcode) {
        case JFG_ANIMSEQ_CMD_OBJ_ANIM_MOVE: {
            u16 w4 = cmd_ptr[2];
            s8 anim_id = (s8)((w4 >> 8) & 0xFFU);
            u8 loop_mode = (u8)(w4 & 0xFFU);
            f32 speed = (f32)cmd_ptr[3] / JFG_ANIMSEQ_FIXED_SCALE_14;
            f32 start_rate = (f32)cmd_ptr[4] / JFG_ANIMSEQ_FIXED_SCALE_14;

            cmd_ptr += 5;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    (void)objAnimSetMove(obj, anim_id, speed);
                    path->cur_06 = loop_mode;
                    path->rate_0C = start_rate;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SET_ANIM_IDX: {
            u16 val = cmd_ptr[2];

            cmd_ptr += 3;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if ((obj != NULL) && ((s32)val < (s32)obj->def->part_count)) {
                    obj->anim_idx_3A = (s8)val;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SET_RUNTIME: {
            u32 mask = ((u32)cmd_ptr[2] << 16) | (u32)cmd_ptr[3];

            cmd_ptr += 4;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    obj->runtime_flags |= (s32)mask;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_CLEAR_RUNTIME: {
            u32 mask = ((u32)cmd_ptr[2] << 16) | (u32)cmd_ptr[3];

            cmd_ptr += 4;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    obj->runtime_flags &= ~(s32)mask;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SHOW:
            cmd_ptr += 2;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    obj->flags_06 &= (s16)~JFG_ANIMSEQ_OBJ_FLAG_HIDDEN;
                }
            }
            break;

        case JFG_ANIMSEQ_CMD_OBJ_HIDE:
            cmd_ptr += 2;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    obj->flags_06 |= JFG_ANIMSEQ_OBJ_FLAG_HIDDEN;
                }
            }
            break;

        case JFG_ANIMSEQ_CMD_OBJ_SET_TEMP: {
            u16 val = cmd_ptr[2];

            cmd_ptr += 3;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    obj->anim_temp_val = (s32)val;
                }
            } else {
                animTemp = (s32)val;
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SET_BIT2: {
            u16 enable = cmd_ptr[2];

            cmd_ptr += 3;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    if (enable != 0U) {
                        obj->flags_06 |= JFG_ANIMSEQ_OBJ_FLAG_BIT2;
                    } else {
                        obj->flags_06 &= (s16)JFG_ANIMSEQ_OBJ_FLAG_MASK_BIT2;
                    }
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_PATH_BLEND_STEP: {
            u16 target = cmd_ptr[2];
            f32 dur_cs = (f32)cmd_ptr[3];

            cmd_ptr += 4;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    u8 prev = path->cur_anim_id;

                    path->cur_anim_id = (u8)target;
                    path->blend_timer = 0;
                    path->prev_anim_id = prev;
                    path->blend_duration = (s8)(s32)(
                        (dur_cs / JFG_ANIMSEQ_TIME_SCALE_CS) * JFG_ANIMSEQ_FRAME_RATE_HZ
                    );
                    obj->prev_anim_id = (s8)prev;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_ATTACH_BLEND_STEP: {
            u16 w4 = cmd_ptr[2];
            s32 attach_idx = (s32)((w4 >> 8) & 0xFFU);
            s8 target_val = (s8)(w4 & 0xFFU);
            f32 dur_cs = (f32)cmd_ptr[3];

            cmd_ptr += 4;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if ((obj != NULL) &&
                    ((obj->obj_type == JFG_ANIMSEQ_OBJ_TYPE_LUPUS) ||
                     (obj->obj_type == JFG_ANIMSEQ_OBJ_TYPE_VELA))) {
                    JfgAnimSeqAttachEntry *attach = &obj->attach_list[attach_idx];

                    if (attach->attach_obj_00 != NULL) {
                        attach->target_anim_id = target_val;
                        attach->blend_timer = 0;
                        attach->prev_anim_id = attach->cur_anim_id;
                        attach->blend_duration = (s8)(s32)(
                            (dur_cs / JFG_ANIMSEQ_TIME_SCALE_CS) * JFG_ANIMSEQ_FRAME_RATE_HZ
                        );
                    }
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_PART_EVENT_106:
        case JFG_ANIMSEQ_CMD_PART_EVENT_107: {
            u16 w4 = cmd_ptr[2];
            u16 w6 = cmd_ptr[3];
            u16 w8 = cmd_ptr[4];
            f32 f_val = (f32)cmd_ptr[5];
            s32 part_idx = (s32)((w4 >> 8) & 0xFFU);
            s32 is_106 = ((s32)opcode == JFG_ANIMSEQ_CMD_PART_EVENT_106) ? 1 : 0;

            cmd_ptr += 6;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    OpaquePtr *part_ptrs = (is_106 != 0) ? obj->part_ptrs_74 : obj->part_ptrs_78;
                    s32 part_limit = (is_106 != 0)
                        ? (s32)obj->def->count_25
                        : (s32)obj->def->count_26;

                    if ((part_ptrs != NULL) && (part_idx < part_limit)) {
                        jfgB16TrapAnimSeqPartEvent(
                            part_ptrs[part_idx],
                            (s32)(w4 & 0xFFU),
                            (s32)((w6 >> 8) & 0xFFU),
                            (s32)(w6 & 0xFFU),
                            w8,
                            f_val,
                            is_106
                        );
                    }
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SET_BYTE9F: {
            u8 val = (u8)(cmd_ptr[2] & 0xFFU);

            cmd_ptr += 3;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    obj->anim_flags_9F = val;
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_SUB50_MODE: {
            u8 sub_cmd = (u8)(cmd_ptr[2] & 0xFFU);
            f32 f_val1 = (f32)(s16)cmd_ptr[3] * JFG_ANIMSEQ_FIXED_SCALE_8;
            f32 f_val2 = (f32)(s16)cmd_ptr[4] * JFG_ANIMSEQ_FIXED_SCALE_8;
            u16 param_a = cmd_ptr[5];

            cmd_ptr += 6;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    JfgAnimSeqSub50 *sub50 = obj->sub_50;

                    if ((sub50 != NULL) && (sub_cmd < JFG_ANIMSEQ_SUB50_COUNT)) {
                        switch ((s32)sub_cmd) {
                            case JFG_ANIMSEQ_SUB50_CMD_0:
                                sub50->mode_0C = 0;
                                break;

                            case JFG_ANIMSEQ_SUB50_CMD_1:
                                sub50->mode_0C = 5;
                                sub50->param_0D = 1;
                                break;

                            case JFG_ANIMSEQ_SUB50_CMD_2:
                            case JFG_ANIMSEQ_SUB50_CMD_3:
                            case JFG_ANIMSEQ_SUB50_CMD_4:
                                sub50->mode_0C = 1;
                                sub50->param_0D = (s8)(sub_cmd - 1);
                                break;

                            case JFG_ANIMSEQ_SUB50_CMD_5:
                            case JFG_ANIMSEQ_SUB50_CMD_6:
                            case JFG_ANIMSEQ_SUB50_CMD_7:
                            case JFG_ANIMSEQ_SUB50_CMD_8: {
                                JfgAnimSeqSub1C *sub1c;

                                sub50->mode_0C = (sub_cmd == JFG_ANIMSEQ_SUB50_CMD_5) ? 0x0D : 9;
                                sub1c = sub50->sub_1C;
                                if ((sub1c != NULL) &&
                                    ((sub1c->flags_0C & JFG_ANIMSEQ_SUB1C_FLAG_ACTIVE) != 0U)) {
                                    sub1c->blend_mode_BA = (s8)param_a;
                                    sub1c->param_0D = (sub_cmd == JFG_ANIMSEQ_SUB50_CMD_5)
                                        ? 1
                                        : (s8)(sub_cmd - 5);
                                    if (param_a == 0U) {
                                        sub1c->val_00 = sub50->val_00;
                                        sub1c->val_AC = obj->def->val_5C;
                                    } else if (param_a == 2U) {
                                        sub1c->val_00 = f_val1;
                                        sub1c->val_AC = f_val2;
                                    }
                                }
                                break;
                            }

                            default:
                                break;
                        }
                    }
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_OBJ_OVERLAY_110: {
            u16 w4 = cmd_ptr[2];
            u16 w6 = cmd_ptr[3];
            u16 w8 = cmd_ptr[4];
            u16 wA = cmd_ptr[5];
            f32 dur_cs = (f32)cmd_ptr[6];

            cmd_ptr += 7;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    s32 frames = (s32)((dur_cs * time_scale) * JFG_ANIMSEQ_FRAME_RATE_HZ);

                    jfgB16TrapAnimSeqObjCmd110(
                        obj,
                        (s32)((w4 >> 8) & 0xFFU),
                        (s32)(w4 & 0xFFU),
                        w6,
                        w8,
                        wA,
                        frames
                    );
                }
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_MODEL_TEX_RATE: {
            u16 w4 = cmd_ptr[2];
            u16 speed = cmd_ptr[3];
            s32 tex_slot_idx = (s32)((w4 >> 8) & 0xFFU);
            u32 tex_mode = w4 & 0xFFU;

            cmd_ptr += 4;
            if (path != NULL) {
                JfgAnimSeqObj *obj = jfgB16PathGetObj(path_raw);

                if (obj != NULL) {
                    JfgAnimSeqModelSlot *slot = obj->model_slots[obj->anim_idx_3A];
                    JfgAnimSeqModelHeader *model = slot->model;

                    if (tex_slot_idx < (s32)model->tex_slot_count) {
                        JfgB16TrackTexSlot *tex_ref = &slot->tex_refs[tex_slot_idx];
                        u32 tex_idx = tex_ref->flags & 0xFFU;
                        JfgB16TrackTex *tex = model->textures[tex_idx].tex;

                        tex_ref->flags &= JFG_ANIMSEQ_TEX_CLEAR_FLAGS;
                        tex->anim_rate_14 = (s16)(((s32)speed << 8) / JFG_ANIMSEQ_TEX_RATE_DIVISOR);

                        if ((s32)tex_mode == JFG_ANIMSEQ_TEX_MODE_SET_BIT19) {
                            tex_ref->flags |= JFG_ANIMSEQ_TEX_FLAG_MODE1;
                        } else if ((s32)tex_mode == JFG_ANIMSEQ_TEX_MODE_SET_BIT18) {
                            tex_ref->flags |= JFG_ANIMSEQ_TEX_FLAG_MODE2;
                        }
                    }
                }
            }
            break;
        }

        default:
            break;
    }

    return cmd_ptr;
}

static u16 *animseqExecSystemCmd(
    u16 *cmd_ptr,
    u16 cmd_word,
    f32 cur_seq_time,
    f32 time_scale
) {
    u32 opcode = (cmd_word >> 8) & 0xFFU;
    u32 arg = cmd_word & 0xFFU;

    switch ((s32)opcode) {
        case JFG_ANIMSEQ_CMD_TRAP_FLAG_1:
            cmd_ptr += 2;
            jfgB16TrapAnimSeqFlag(1);
            break;

        case JFG_ANIMSEQ_CMD_TRAP_FLAG_0:
            cmd_ptr += 2;
            jfgB16TrapAnimSeqFlag(0);
            break;

        case JFG_ANIMSEQ_CMD_SYNC_NEXT_LEVEL:
            cmd_ptr += 2;
            mainSyncNextLevel();
            break;

        case JFG_ANIMSEQ_CMD_ENDGAME_CHECK:
            cmd_ptr += 2;
            if ((mainGetGameFlag(JFG_ANIMSEQ_GAME_FLAG_A) != 0) &&
                (mainGetGameFlag(JFG_ANIMSEQ_GAME_FLAG_B) != 0) &&
                (mainGetGameFlag(JFG_ANIMSEQ_GAME_FLAG_C) != 0)) {
                s16 next_char = mainGetNextCharacter();
                u8 mode = frontGetMode();

                mainChangeLevel(JFG_ANIMSEQ_LEVEL_ENDGAME, (s32)next_char, 0, (s32)mode, 1, 0);
            } else {
                mainFrontInit(JFG_ANIMSEQ_FRONT_END_MODE, JFG_ANIMSEQ_FRONT_END_PARAM, 0);
                frontCharSelectSetQuitMode(0);
            }
            break;

        case JFG_ANIMSEQ_CMD_SET_GAME_FLAG: {
            u16 flag_id = cmd_ptr[2];

            cmd_ptr += 3;
            mainSetGameFlag((s32)flag_id, (s32)arg);
            break;
        }

        case JFG_ANIMSEQ_CMD_FADE_ENGINE_VAL: {
            f32 target = (f32)arg;
            f32 dur_cs = (f32)cmd_ptr[2];
            s32 frames = (s32)((dur_cs * JFG_ANIMSEQ_FRAME_RATE_HZ) * time_scale);

            cmd_ptr += 3;
            gEngineDataVar_508 = frames;
            if (frames > 0) {
                gEngineDataVar_507 = (target - gEngineDataVar_506) / (f32)frames;
            } else {
                gEngineDataVar_506 = target;
            }
            break;
        }

        case JFG_ANIMSEQ_CMD_CHANGE_LEVEL: {
            u16 w4 = cmd_ptr[2];
            s32 char_sel = (s32)((cmd_word >> 4) & 0x0FU);
            s32 anim_group = (s32)(cmd_word & 0x0FU);
            u32 level_id = w4 & JFG_ANIMSEQ_LEVEL_USE_SAVED;
            s32 entrance_id = (s32)((w4 >> 12) & 0x0FU);
            s16 next_char;
            s32 chosen_char;
            s32 mode;

            cmd_ptr += 3;
            if (level_id == JFG_ANIMSEQ_LEVEL_USE_SAVED) {
                BytePtr game = mainGetGame();
                level_id = game[1];
            }

            next_char = mainGetNextCharacter();
            if (char_sel != 0) {
                chosen_char = char_sel - 1;
                if (((next_char & JFG_ANIMSEQ_CHAR_SPECIAL_3) == JFG_ANIMSEQ_CHAR_SPECIAL_3) &&
                    ((chosen_char & JFG_ANIMSEQ_CHAR_SPECIAL_3) != JFG_ANIMSEQ_CHAR_SPECIAL_3)) {
                    chosen_char = (s32)(u8)racingCharacter;
                }
            } else {
                chosen_char = (s32)next_char;
            }

            mode = (level_id == JFG_ANIMSEQ_LEVEL_SPECIAL)
                ? JFG_ANIMSEQ_SPECIAL_MODE
                : (s32)frontGetMode();
            mainChangeLevel((s32)level_id, chosen_char, entrance_id, mode, 1, 0);
            mainSetAnimGroup((s16)anim_group);
            break;
        }

        case JFG_ANIMSEQ_CMD_SET_PLAYING_STATE: {
            u16 time_cs = cmd_ptr[0];

            gEngineDataVar_504 = (u32)(((s32)time_cs * 60) / 100);
            gEngineDataVar_505 = (f32)time_cs * time_scale;
            cmd_ptr += 2;
            playing = (s32)(s8)(cmd_word & 0xFFU);
            break;
        }

        case JFG_ANIMSEQ_CMD_JOY_DISABLE:
            cmd_ptr += 2;
            joyDisable((s32)(cmd_word & JFG_ANIMSEQ_JOY_MASK));
            break;

        case JFG_ANIMSEQ_CMD_JOY_ENABLE:
            cmd_ptr += 2;
            joyEnable((s32)(cmd_word & JFG_ANIMSEQ_JOY_MASK));
            break;

        case JFG_ANIMSEQ_CMD_LOOP_SEQ: {
            u16 time_cs = cmd_ptr[0];

            gEngineDataVar_504 -= (u32)(((s32)time_cs * 60) / 100);
            cmd_ptr = jfgB16GetAnimSeqStartCmdPtr();
            gEngineDataVar_505 = cur_seq_time - ((f32)time_cs * time_scale);
            break;
        }

        default:
            break;
    }

    return cmd_ptr;
}

void animseqProcessCommandList(void) {
    u16 *cmd_ptr;
    f32 time_scale;

    if (jfgB16TrapCheckAnimSeqActive() == 0) {
        return;
    }

    cmd_ptr = gEngineDataVar_502;
    if (cmd_ptr == NULL) {
        return;
    }

    time_scale = gEngineDataVar_1003;

    while (cmd_ptr[1] != JFG_ANIMSEQ_END_SENTINEL) {
        u16 cmd_word = cmd_ptr[1];
        f32 cmd_time = (f32)cmd_ptr[0] / JFG_ANIMSEQ_TIME_SCALE_CS;
        f32 cur_seq_time = gEngineDataVar_505;
        f32 time_delta;
        u32 opcode;
        u16 *next_ptr;

        if ((cmd_time >= cur_seq_time) || (playing != 1)) {
            break;
        }

        time_delta = cur_seq_time - cmd_time;
        opcode = (cmd_word >> 8) & 0xFFU;

        if (opcode <= JFG_ANIMSEQ_CMD_UNLOCK_PATH) {
            next_ptr = animseqExecPathCmd(cmd_ptr, cmd_word, time_delta, time_scale);
        } else if ((opcode >= JFG_ANIMSEQ_CMD_SND_PLAY) && (opcode <= JFG_ANIMSEQ_CMD_SET_PATH_PARAM28)) {
            next_ptr = animseqExecAudioCmd(cmd_ptr, cmd_word, time_delta);
        } else if ((opcode >= JFG_ANIMSEQ_CMD_SCREEN_FADE) && (opcode <= JFG_ANIMSEQ_CMD_OVERLAY_EVT_77)) {
            next_ptr = animseqExecSceneCmd(cmd_ptr, cmd_word, time_delta, time_scale);
        } else if ((opcode >= JFG_ANIMSEQ_CMD_OBJ_ANIM_MOVE) && (opcode <= JFG_ANIMSEQ_CMD_MODEL_TEX_RATE)) {
            next_ptr = animseqExecObjectCmd(cmd_ptr, cmd_word, time_scale);
        } else if ((opcode >= JFG_ANIMSEQ_CMD_TRAP_FLAG_1) && (opcode <= JFG_ANIMSEQ_CMD_LOOP_SEQ)) {
            next_ptr = animseqExecSystemCmd(cmd_ptr, cmd_word, cur_seq_time, time_scale);
        } else {
            break;
        }

        cmd_ptr = next_ptr;
    }

    gEngineDataVar_502 = cmd_ptr;
}
