/* Polyline 3D audio emitters, CIC-6105 security SI transfers, and animation lock-on slots. */

#include <math.h>
#include <stddef.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b01.h"

void amAudioLinesReset(void) {
    f32 sentinel = gMod044_amaudiolinesreset_data_1;
    JfgAudioLine *lines = jfgGetAudioLines();
    s32 line_idx;
    s32 vtx_idx;

    for (line_idx = 0; line_idx < JFG_AUDIO_LINE_COUNT; line_idx++) {
        JfgAudioLine *line = &lines[line_idx];
        s32 handle = line->snd_handle;

        line->sound_id = 0;
        if (handle != 0) {
            if (line->mode == JFG_AUDIO_LINE_MODE_DIRECT) {
                jfgAudioSndStop(handle);
            } else if (line->mode == JFG_AUDIO_LINE_MODE_AMBIENT) {
                jfgAudioAmbientStop(handle);
            }
            line->snd_handle = 0;
        }

        line->last_vertex_idx = (s8)-1;
        for (vtx_idx = 0; vtx_idx < JFG_AUDIO_LINE_MAX_VERTICES; vtx_idx++) {
            line->vertices[vtx_idx].x = sentinel;
            line->vertices[vtx_idx].y = sentinel;
            line->vertices[vtx_idx].z = sentinel;
        }
    }
}

void amPlayAudioLines(s32 listeners_addr, s32 listener_count) {
    const JfgAudioListener *listeners = jfgAudioListenersFromS32(listeners_addr);
    JfgAudioLine *lines = jfgGetAudioLines();
    s32 max_ambient_vol = 0;
    s32 pan = 0;
    s32 line_idx;

    for (line_idx = 0; line_idx < JFG_AUDIO_LINE_COUNT; line_idx++) {
        JfgAudioLine *line = &lines[line_idx];
        s32 best_vol;
        s32 listener_idx;

        if (line->sound_id == 0) {
            continue;
        }
        if (amLineDefinitionComplete(line_idx & 0xFF) == 0) {
            continue;
        }

        best_vol = 0;
        for (listener_idx = 0; listener_idx < listener_count; listener_idx++) {
            const Vec3f *listener_pos = &listeners[listener_idx].pos;
            s32 seg_dists[JFG_AUDIO_LINE_MAX_VERTICES];
            s32 seg_pans[JFG_AUDIO_LINE_MAX_VERTICES];
            s32 seg_weights[JFG_AUDIO_LINE_MAX_VERTICES];
            s32 seg_count = line->last_vertex_idx;
            s32 min_dist = line->max_dist;
            s32 total_dist = 0;
            f32 closest_x = 0.0f;
            f32 closest_y = 0.0f;
            f32 closest_z = 0.0f;
            s32 max_dist_i;
            f32 max_dist_f;
            f32 max_vol_f;
            s32 vol;
            s32 seg;

            for (seg = 0; seg < seg_count; seg++) {
                s32 dist = amaudiolinesreset_step_1(
                    listener_pos->x,
                    listener_pos->y,
                    listener_pos->z,
                    &line->vertices[seg],
                    &closest_x,
                    &closest_y,
                    &closest_z);

                seg_dists[seg] = dist;
                seg_pans[seg] = JFG_AUDIO_LINE_DEFAULT_PAN;
                if (dist < min_dist) {
                    min_dist = dist;
                }
                total_dist += dist;
            }

            max_dist_i = line->max_dist;
            max_dist_f = (f32)max_dist_i;
            max_vol_f = (f32)line->max_vol;
            if (line->falloff_type == 0U) {
                vol = (s32)((1.0f - ((f32)min_dist / max_dist_f)) * max_vol_f);
            } else {
                f32 ratio = (f32)(max_dist_i - min_dist) / max_dist_f;
                vol = (s32)(ratio * ratio * max_vol_f);
            }

            if (vol >= best_vol) {
                best_vol = vol;
                if (seg_count == 1) {
                    pan = seg_pans[0];
                } else {
                    s32 weight_sum = 0;

                    pan = 0;
                    for (seg = 0; seg < seg_count; seg++) {
                        s32 weight = total_dist - seg_dists[seg];
                        seg_weights[seg] = weight;
                        weight_sum += weight;
                    }
                    for (seg = 0; seg < seg_count; seg++) {
                        pan += (s32)(((f32)seg_weights[seg] / (f32)weight_sum) * (f32)seg_pans[seg]);
                    }
                }

                if (min_dist < JFG_AUDIO_LINE_PAN_NEAR_DIST) {
                    pan = (s32)(((f32)(pan - JFG_AUDIO_LINE_DEFAULT_PAN) *
                                 ((f32)min_dist / (f32)JFG_AUDIO_LINE_PAN_NEAR_DIST)) +
                                (f32)JFG_AUDIO_LINE_DEFAULT_PAN);
                }
            }
        }

        if (line->mode == JFG_AUDIO_LINE_MODE_DIRECT) {
            if (best_vol < (s32)line->min_vol) {
                best_vol = (s32)line->min_vol;
            }
            if (best_vol >= JFG_AUDIO_LINE_MIN_PLAY_VOL) {
                f32 pitch = (f32)line->pitch_pct / 100.0f;
                u8 fx_mix = 0U;

                if (((u32)pan >> 24) != 0U) {
                    pan &= 0xFF;
                    fx_mix = JFG_AUDIO_LINE_FX_MIX_ALT;
                }

                if (line->snd_handle == 0) {
                    amSndPlayDirect(
                        (s32)(u16)line->sound_id,
                        (u8)(best_vol & 0xFF),
                        (u8)(pan & 0xFF),
                        pitch,
                        fx_mix,
                        &line->snd_handle);
                } else {
                    gsSndpSetParam(line->snd_handle, JFG_SNDP_PARAM_VOL, scalevol(best_vol << 8));
                    gsSndpSetParam(line->snd_handle, JFG_SNDP_PARAM_PITCH, jfgFloatToS32Bits(pitch));
                    if (listener_count != 1) {
                        pan = JFG_AUDIO_LINE_DEFAULT_PAN;
                    }
                    gsSndpSetParam(line->snd_handle, JFG_SNDP_PARAM_PAN, pan);
                    gsSndpSetPriority(jfgAudioHandleToOpaque(line->snd_handle), (s32)line->priority);
                }
            } else if (line->snd_handle != 0) {
                jfgAudioSndStop(line->snd_handle);
            }
        } else if (line->mode == JFG_AUDIO_LINE_MODE_AMBIENT) {
            if (max_ambient_vol < best_vol) {
                max_ambient_vol = best_vol;
            }
        }
    }

    (void)max_ambient_vol;
}

void amAudioLineAddVertex(
    u8 mode,
    s32 sound_id,
    f32 x,
    f32 y,
    f32 z,
    u8 min_vol,
    u8 max_vol,
    u8 pitch_pct,
    u8 priority,
    u16 max_dist,
    u8 falloff_type,
    u8 line_idx,
    u8 vertex_idx) {
    JfgAudioLine *lines = jfgGetAudioLines();
    JfgAudioLine *line;

    if (((s32)line_idx >= JFG_AUDIO_LINE_COUNT) || ((s32)vertex_idx >= JFG_AUDIO_LINE_MAX_VERTICES)) {
        return;
    }

    line = &lines[line_idx];
    line->vertices[vertex_idx].x = x;
    line->vertices[vertex_idx].y = y;
    line->vertices[vertex_idx].z = z;

    if (vertex_idx == 0U) {
        line->sound_id = (s32)((u32)sound_id & 0xFFFFU);
        line->mode = mode;
        line->max_dist = (s32)max_dist;
        line->falloff_type = falloff_type;
        line->max_vol = max_vol;
        line->min_vol = min_vol;
        line->pitch_pct = pitch_pct;
        line->priority = priority;
    }

    if ((s32)line->last_vertex_idx < (s32)vertex_idx) {
        line->last_vertex_idx = (s8)vertex_idx;
    }
}

s32 amaudiolinesreset_step_1(
    f32 px,
    f32 py,
    f32 pz,
    OpaquePtr seg_raw,
    f32 *out_x,
    f32 *out_y,
    f32 *out_z) {
    const Vec3f *seg = seg_raw;
    f32 ax = seg[0].x;
    f32 ay = seg[0].y;
    f32 az = seg[0].z;
    f32 bx = seg[1].x;
    f32 by = seg[1].y;
    f32 bz = seg[1].z;
    f32 dx = bx - ax;
    f32 dy = by - ay;
    f32 dz = bz - az;
    f32 t;
    f32 dist;

    if ((bx == ax) && (dy == 0.0f) && (dz == 0.0f)) {
        t = 0.0f;
    } else {
        t = (((px - ax) * dx) + ((py - ay) * dy) + ((pz - az) * dz)) /
            ((dx * dx) + (dy * dy) + (dz * dz));
    }

    if (t < 0.0f) {
        f32 cx = ax - px;
        f32 cy = ay - py;
        f32 cz = az - pz;

        *out_x = ax;
        *out_y = ay;
        *out_z = az;
        dist = sqrtf((cx * cx) + (cy * cy) + (cz * cz));
    } else if (t > 1.0f) {
        f32 cx = bx - px;
        f32 cy = by - py;
        f32 cz = bz - pz;

        *out_x = bx;
        *out_y = by;
        *out_z = bz;
        dist = sqrtf((cx * cx) + (cy * cy) + (cz * cz));
    } else {
        f32 proj_x = (t * dx) + ax;
        f32 proj_y = (t * dy) + ay;
        f32 proj_z = (t * dz) + az;
        f32 cx = proj_x - px;
        f32 cy = proj_y - py;
        f32 cz = proj_z - pz;

        *out_x = proj_x;
        *out_y = proj_y;
        *out_z = proj_z;
        dist = sqrtf((cx * cx) + (cy * cy) + (cz * cz));
    }

    return (s32)dist;
}

s32 amLineDefinitionComplete(s32 line_idx) {
    JfgAudioLine *lines = jfgGetAudioLines();
    JfgAudioLine *line = &lines[line_idx & 0xFF];
    s32 last_idx = line->last_vertex_idx;
    f32 sentinel;
    s32 complete = 1;
    s32 i;

    if (last_idx <= 0) {
        return 0;
    }

    sentinel = gMod044_amaudiolinesreset_data_2;
    for (i = 0; i < last_idx; i++) {
        f32 vx = line->vertices[i].x;

        if ((sentinel == vx) || (sentinel == (vx + 1.0f)) || (sentinel == (vx + 2.0f))) {
            complete = 0;
        }
    }

    return complete;
}

void osCic6105SendData(OpaquePtr challenge_raw, s32 len) {
    u8 *buf = securitybuffer;
    const u8 *challenge = challenge_raw;
    s32 i;

    (void)len;

    for (i = 0; i < JFG_CIC6105_HDR_LEN; i++) {
        buf[i] = 0xFFU;
    }
    buf[JFG_CIC6105_HDR_LEN] = 0x0FU;
    buf[JFG_CIC6105_HDR_LEN + 1] = 0x0FU;

    for (i = 0; i < JFG_CIC6105_DATA_LEN; i++) {
        buf[JFG_CIC6105_DATA_OFFSET + i] = challenge[i];
    }

    jfgSiGetAccess();
    __osContLastCmd = JFG_CIC6105_CONT_CMD;
    osWritebackDCache(buf, JFG_CIC6105_BUF_SIZE);
    __osSiRawStartDma(JFG_SI_DMA_WRITE, buf);
    __osSiRelAccess();
}

void osCic6105StartGetData(s32 unused_arg) {
    (void)unused_arg;

    jfgSiGetAccess();
    __osContLastCmd = JFG_CIC6105_CONT_CMD;
    osInvalDCache(securitybuffer, JFG_CIC6105_BUF_SIZE);
    __osSiRawStartDma(JFG_SI_DMA_READ, securitybuffer);
    __osSiRelAccess();
}

void osCic6105GetReadData(BytePtr response) {
    const u8 *buf = securitybuffer;
    s32 i;

    for (i = 0; i < JFG_CIC6105_DATA_LEN; i++) {
        response[i] = buf[JFG_CIC6105_DATA_OFFSET + i];
    }
}

void animseqLockOnInit(s32 path_id, s8 color_r, s8 color_g, s8 color_b) {
    JfgAnimLockonSlot *slots;
    s32 i;

    if (numanimlockons >= JFG_ANIM_LOCKON_SLOTS) {
        return;
    }

    slots = jfgGetAnimLockonSlots();
    for (i = 0; i < JFG_ANIM_LOCKON_SLOTS; i++) {
        if (slots[i].state == (s8)-1) {
            slots[i].state = 0;
            slots[i].scale_cur = JFG_ANIM_LOCKON_INIT_SCALE;
            slots[i].scale_prev1 = JFG_ANIM_LOCKON_INIT_SCALE;
            slots[i].scale_prev2 = JFG_ANIM_LOCKON_INIT_SCALE;
            slots[i].color_r = color_r;
            slots[i].color_g = color_g;
            slots[i].color_b = color_b;
            slots[i].path_id = (u8)path_id;
            numanimlockons += 1;
            return;
        }
    }
}

void animseqLockOnDelete(s32 path_id) {
    JfgAnimLockonSlot *slots;
    s32 i;

    if (numanimlockons <= 0) {
        return;
    }

    slots = jfgGetAnimLockonSlots();
    for (i = 0; i < JFG_ANIM_LOCKON_SLOTS; i++) {
        if ((slots[i].state != (s8)-1) && (path_id == (s32)slots[i].path_id)) {
            slots[i].state = (s8)-1;
            numanimlockons -= 1;
        }
    }
}

void animseqLockOnUpdate(s32 delta_frames) {
    JfgAnimLockonSlot *slots = jfgGetAnimLockonSlots();
    s32 i;

    for (i = 0; i < JFG_ANIM_LOCKON_SLOTS; i++) {
        JfgAnimLockonSlot *slot = &slots[i];

        if (slot->state != (s8)-1) {
            s8 prev1;
            s8 cur;
            JfgAnimLockonPath *path;

            if (slot->state < JFG_ANIM_LOCKON_MAX_STATE) {
                slot->state = (s8)(slot->state + 1);
            }

            cur = slot->scale_cur;
            prev1 = slot->scale_prev1;
            slot->scale_cur = (s8)(cur - delta_frames);
            slot->scale_prev1 = cur;
            slot->scale_prev2 = prev1;
            if (slot->scale_cur < 0) {
                slot->scale_cur = 0;
            }

            path = jfgGetAnimLockonPath(slot->path_id);
            if (path != NULL) {
                JfgAnimLockonObj *obj = path->obj;

                if (obj != NULL) {
                    if ((slot->state & 1) != 0) {
                        obj->lockon_mode = JFG_ANIM_LOCKON_ACTIVE_MODE;
                        obj->lockon_color = &slot->color_r;
                    } else {
                        obj->lockon_mode = 0;
                        obj->lockon_color = NULL;
                    }
                }
            }
        }
    }
}
