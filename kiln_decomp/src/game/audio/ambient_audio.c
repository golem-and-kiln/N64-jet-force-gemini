/* 3D positional audio point management, stereo panning, distance attenuation, and LFO vibrato/tremolo oscillators. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b15.h"

static JfgOscState sVibratoOscPool[JFG_OSC_POOL_COUNT];

s32 amCalcSfxStereo(f32 x, f32 y, s32 z_bits) {
    f32 xfm_x = 0.0f;
    f32 xfm_y = 0.0f;
    f32 xfm_z = 0.0f;
    s16 angle;
    s32 pan;

    if (mainGetNumberOfCameras() >= 2) {
        return JFG_STEREO_CENTER_PAN;
    }

    mathMtxXFMF(&gEngineStateVar_44, x, y, audBitsToF32(z_bits), &xfm_x, &xfm_y, &xfm_z);
    angle = (s16)Arctanf(xfm_x, xfm_z);

    if ((angle >= -JFG_STEREO_OCTANT) && (angle <= JFG_STEREO_OCTANT)) {
        pan = ((angle * JFG_STEREO_PAN_SCALE) / JFG_STEREO_OCTANT) + JFG_STEREO_CENTER_PAN;
    } else if ((angle < -JFG_STEREO_OCTANT) && (angle >= -(JFG_STEREO_REAR_EDGE - 1))) {
        pan = (((-angle * JFG_STEREO_PAN_SCALE) - JFG_STEREO_REAR_OFFSET) / (JFG_STEREO_OCTANT * 2)) + JFG_STEREO_CENTER_PAN;
        pan |= (s32)JFG_STEREO_REAR_FLAG;
    } else if (angle > JFG_STEREO_OCTANT) {
        if (angle < JFG_STEREO_REAR_EDGE) {
            pan = (((-angle * JFG_STEREO_PAN_SCALE) + JFG_STEREO_REAR_OFFSET) / (JFG_STEREO_OCTANT * 2)) + JFG_STEREO_CENTER_PAN;
            pan |= (s32)JFG_STEREO_REAR_FLAG;
        } else {
            pan = (s32)(JFG_STEREO_REAR_FLAG | (u32)JFG_STEREO_CENTER_PAN);
        }
    } else {
        pan = (s32)(JFG_STEREO_REAR_FLAG | (u32)JFG_STEREO_CENTER_PAN);
    }

    return pan;
}

s32 amSndPlayXYZ(u16 sfx_id, s32 x_bits, f32 y, s32 z_bits, u8 flags, s32 *handle_out) {
    const JfgSfxDef *def;
    OpaquePtr handle_raw = handle_out;

    if ((handle_out == NULL) || (*handle_out == 0)) {
        def = &audGetSfxTable()[sfx_id];
        amCreateAudioPoint(
            (s32)def->sound_id,
            audBitsToF32(x_bits),
            y,
            z_bits,
            flags,
            def->min_vol,
            def->max_vol,
            def->range,
            0U,
            def->pitch,
            def->falloff_type,
            (s32)def->owner_param,
            handle_raw
        );
    }

    return 0;
}

void amSndSetVolXYZ(OpaquePtr audio_point_raw, s32 vol) {
    JfgAudioPoint *point = audio_point_raw;

    if (point != NULL) {
        point->vol = (u8)(vol & 0xFF);
    }
}

void amSndSetPitchXYZ(OpaquePtr audio_point_raw, s32 pitch) {
    JfgAudioPoint *point = audio_point_raw;

    if (point != NULL) {
        point->pitch = (u8)(pitch & 0xFF);
    }
}

void amSndPlayDirectXYZ(s32 sound_id, s32 x_bits, f32 y, s32 z_bits, u8 flags, u8 vol, f32 pitch_pct, s32 handle_out) {
    u32 pitch_u32 = 0xFFFFFFFFU;

    if ((pitch_pct >= 0.0f) && (pitch_pct < 4294967296.0f)) {
        pitch_u32 = (u32)pitch_pct;
    }

    amCreateAudioPoint(
        sound_id & 0xFFFF,
        audBitsToF32(x_bits),
        y,
        z_bits,
        flags,
        JFG_AUDIO_DIRECT_MIN_VOL,
        vol,
        JFG_AUDIO_DIRECT_RANGE,
        0U,
        (u8)(pitch_u32 & 0xFFU),
        JFG_AUDIO_DIRECT_FALLOFF_FLAG,
        0,
        audHandleFromS32(handle_out)
    );
}

s32 amSndSetXYZ(OpaquePtr audio_point_raw, f32 x, f32 y, f32 z) {
    JfgAudioPoint *point = audio_point_raw;

    if (point != NULL) {
        point->pos.x = x;
        point->pos.y = y;
        point->pos.z = z;
    }

    return 0;
}

void amSndStopXYZ(s32 point_handle) {
    s32 count;
    s32 idx;

    if (point_handle == 0) {
        return;
    }

    count = (s32)(u16)gEngineDataVar_35;
    for (idx = 0; idx < count; idx++) {
        if (audPointMatchesHandle(audGetActivePoint(idx), point_handle)) {
            core_helper_13(idx);
            return;
        }
    }
}

void amSndUnlinkHandleXYZ(s32 point_handle) {
    s32 count;
    s32 idx;

    if (point_handle == 0) {
        return;
    }

    count = (s32)(u16)gEngineDataVar_35;
    for (idx = 0; idx < count; idx++) {
        JfgAudioPoint *point = audGetActivePoint(idx);
        if (audPointMatchesHandle(point, point_handle)) {
            point->handle_out = NULL;
            return;
        }
    }
}

void amCreateAudioPoint(
    s32 sound_id,
    f32 x,
    f32 y,
    s32 z_bits,
    u8 flags,
    u8 min_vol,
    u8 vol,
    u16 range,
    u8 falloff_type,
    u8 pitch,
    u8 unused_flag_21,
    s32 owner_param,
    BytePtr *handle_out
) {
    u16 active_count = (u16)gEngineDataVar_35;
    JfgAudioPoint *point;

    if (gEngineDataVar_37 < (s32)active_count) {
        gEngineDataVar_37 = (s32)active_count;
    }

    if (active_count == JFG_AUDIO_MAX_POINTS) {
        if (handle_out != NULL) {
            *handle_out = NULL;
        }
        return;
    }

    point = audPopFreeAudioPoint();
    point->pos.x = x;
    point->pos.y = y;
    point->pos.z = audBitsToF32(z_bits);
    point->sfx_id = (s16)(sound_id & 0xFFFF);
    point->flags = flags;
    point->min_vol = min_vol;
    point->vol = vol;
    point->pitch = pitch;
    point->range = (s32)range;
    point->falloff_type = falloff_type;
    point->triggered = 0;
    point->unused_flag_21 = unused_flag_21;
    point->handle_out = handle_out;
    point->owner_param = (s8)owner_param;

    audSetActivePoint(active_count, point);
    gEngineDataVar_35 = (u32)(active_count + 1U);

    if (handle_out != NULL) {
        audStorePointHandle(handle_out, point);
    }
}

void amSndSetEcho(s32 handle, s32 x, s32 y, s32 z) {
    (void)handle;
    (void)x;
    (void)y;
    (void)z;
}

s32 amSndGetXYZVolume(u16 sfx_id, OpaquePtr pos_a_raw, OpaquePtr pos_b_raw) {
    const Vec3f *pos_a = pos_a_raw;
    const Vec3f *pos_b = pos_b_raw;
    const JfgSfxDef *def;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 range;
    s32 vol;

    dx = pos_a->x - pos_b->x;
    dy = pos_a->y - pos_b->y;
    dz = pos_a->z - pos_b->z;
    dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

    def = &audGetSfxTable()[sfx_id];
    vol = (s32)def->min_vol;
    range = (f32)def->range;

    if (dist < range) {
        s32 atten_vol = (s32)((f32)def->max_vol * (1.0f - (dist / range)));
        if (vol < atten_vol) {
            vol = atten_vol;
        }
    }

    return vol;
}

void amVibratoInit(void) {
    u32 idx;

    for (idx = 0; idx < (JFG_OSC_POOL_COUNT - 1U); idx++) {
        sVibratoOscPool[idx].next = &sVibratoOscPool[idx + 1U];
    }
    sVibratoOscPool[JFG_OSC_POOL_COUNT - 1U].next = NULL;
    audSetOscFreeHead(&sVibratoOscPool[0]);
}

s32 amInitOsc(BytePtr *osc_state_out, f32 *init_val_out, s32 osc_type, u8 osc_rate, u8 osc_depth, u8 osc_delay) {
    JfgOscState *osc = audPopFreeOsc();
    s32 delay_us = 0;

    if (osc == NULL) {
        return 0;
    }

    osc->type = (u8)(osc_type & 0xFF);
    audStoreOscHandle(osc_state_out, osc);
    delay_us = (s32)osc_delay << 14;

    switch ((JfgOscType)osc->type) {
        case JFG_OSC_TREMOLO_SIN: {
            s32 half_depth = (s32)osc_depth >> 1;
            u8 center = (u8)(JFG_OSC_MAX_VAL - half_depth);

            osc->phase = 0U;
            osc->period = (u16)(JFG_OSC_SIN_PERIOD_BASE - (s32)osc_rate);
            osc->data.trem.amp = (u8)half_depth;
            osc->data.trem.center = center;
            *init_val_out = (f32)center;
            break;
        }

        case JFG_OSC_TREMOLO_SQR: {
            u16 period = (u16)(JFG_OSC_PERIOD_BASE - (s32)osc_rate);

            osc->period = period;
            osc->phase = period;
            osc->state = 0U;
            osc->data.trem.alt = (u8)(JFG_OSC_MAX_VAL - (s32)osc_depth);
            osc->data.trem.center = JFG_OSC_MAX_VAL;
            osc->data.trem.amp = JFG_OSC_MAX_VAL;
            *init_val_out = JFG_OSC_MAX_VAL_F;
            break;
        }

        case JFG_OSC_TREMOLO_SAW_DOWN: {
            osc->period = (u16)(JFG_OSC_PERIOD_BASE - (s32)osc_rate);
            osc->phase = 0U;
            osc->data.trem.amp = JFG_OSC_MAX_VAL;
            osc->data.trem.center = osc_depth;
            *init_val_out = JFG_OSC_MAX_VAL_F;
            break;
        }

        case JFG_OSC_TREMOLO_SAW_UP: {
            u8 base = (u8)(JFG_OSC_MAX_VAL - (s32)osc_depth);

            osc->period = (u16)(JFG_OSC_PERIOD_BASE - (s32)osc_rate);
            osc->phase = 0U;
            osc->data.trem.amp = base;
            osc->data.trem.center = osc_depth;
            *init_val_out = (f32)base;
            break;
        }

        case JFG_OSC_VIBRATO_SIN: {
            osc->data.vib_sin.depth_cents = _depth2Cents((s32)osc_depth);
            osc->phase = 0U;
            osc->period = (u16)(JFG_OSC_SIN_PERIOD_BASE - (s32)osc_rate);
            *init_val_out = 1.0f;
            break;
        }

        case JFG_OSC_VIBRATO_SQR: {
            u16 period = (u16)(JFG_OSC_PERIOD_BASE - (s32)osc_rate);
            s32 cents = (s32)_depth2Cents((s32)osc_depth);
            f32 high_ratio;

            osc->period = period;
            osc->phase = period;
            osc->state = 0U;
            osc->data.vib_sqr.low_ratio = audCents2Ratio(-cents);
            high_ratio = audCents2Ratio(cents);
            osc->data.vib_sqr.high_ratio = high_ratio;
            *init_val_out = high_ratio;
            break;
        }

        case JFG_OSC_VIBRATO_SAW_DOWN: {
            u16 period = (u16)(JFG_OSC_PERIOD_BASE - (s32)osc_rate);
            s32 cents = (s32)_depth2Cents((s32)osc_depth);

            osc->period = period;
            osc->phase = period;
            osc->data.vib_saw.span_cents = cents * 2;
            osc->data.vib_saw.start_cents = cents;
            *init_val_out = audCents2Ratio(cents);
            break;
        }

        case JFG_OSC_VIBRATO_SAW_UP: {
            u16 period = (u16)(JFG_OSC_PERIOD_BASE - (s32)osc_rate);
            s32 cents = (s32)_depth2Cents((s32)osc_depth);

            osc->period = period;
            osc->phase = period;
            osc->data.vib_saw.start_cents = -cents;
            osc->data.vib_saw.span_cents = cents * 2;
            *init_val_out = audCents2Ratio(-cents);
            break;
        }

        default:
            break;
    }

    return delay_us;
}

s32 amUpdateOsc(OpaquePtr osc_state_raw, s32 *val_out) {
    JfgOscState *osc = osc_state_raw;
    s32 delta_us = JFG_OSC_FRAME_US;

    switch ((JfgOscType)osc->type) {
        case JFG_OSC_TREMOLO_SIN: {
            u16 phase = (u16)(osc->phase + 1U);
            f32 sine;
            f32 val;

            if (phase < osc->period) {
                osc->phase = phase;
            } else {
                osc->phase = 0U;
                phase = 0U;
            }

            sine = sinf(((f32)phase / (f32)osc->period) * gEngineDataVar_576);
            val = (f32)osc->data.trem.center + ((f32)osc->data.trem.amp * sine);
            audWriteOscF32(val_out, val);
            break;
        }

        case JFG_OSC_TREMOLO_SQR: {
            if (osc->state == 0U) {
                audWriteOscF32(val_out, (f32)osc->data.trem.alt);
                osc->state = 1U;
            } else {
                audWriteOscF32(val_out, (f32)osc->data.trem.center);
                osc->state = 0U;
            }
            delta_us = (s32)osc->period * JFG_OSC_FRAME_US;
            break;
        }

        case JFG_OSC_TREMOLO_SAW_DOWN: {
            u16 phase = (u16)(osc->phase + 1U);
            f32 val;

            if (phase <= osc->period) {
                osc->phase = phase;
            } else {
                osc->phase = 0U;
                phase = 0U;
            }

            val = (f32)osc->data.trem.amp - (((f32)phase / (f32)osc->period) * (f32)osc->data.trem.center);
            audWriteOscF32(val_out, val);
            break;
        }

        case JFG_OSC_TREMOLO_SAW_UP: {
            u16 phase = (u16)(osc->phase + 1U);
            f32 val;

            if (phase <= osc->period) {
                osc->phase = phase;
            } else {
                osc->phase = 0U;
                phase = 0U;
            }

            val = (f32)osc->data.trem.amp + (((f32)phase / (f32)osc->period) * (f32)osc->data.trem.center);
            audWriteOscF32(val_out, val);
            break;
        }

        case JFG_OSC_VIBRATO_SIN: {
            u16 phase = (u16)(osc->phase + 1U);
            f32 sine;
            s32 cents;

            if (phase < osc->period) {
                osc->phase = phase;
            } else {
                osc->phase = 0U;
                phase = 0U;
            }

            sine = sinf(((f32)phase / (f32)osc->period) * gEngineDataVar_577);
            cents = (s32)(sine * osc->data.vib_sin.depth_cents);
            audWriteOscF32(val_out, audCents2Ratio(cents));
            break;
        }

        case JFG_OSC_VIBRATO_SQR: {
            if (osc->state == 0U) {
                osc->state = 1U;
                audWriteOscF32(val_out, osc->data.vib_sqr.low_ratio);
            } else {
                osc->state = 0U;
                audWriteOscF32(val_out, osc->data.vib_sqr.high_ratio);
            }
            delta_us = (s32)osc->period * JFG_OSC_FRAME_US;
            break;
        }

        case JFG_OSC_VIBRATO_SAW_DOWN: {
            u16 phase = (u16)(osc->phase + 1U);
            s32 cents;

            if (phase <= osc->period) {
                osc->phase = phase;
            } else {
                osc->phase = 0U;
                phase = 0U;
            }

            cents = (s32)((f32)osc->data.vib_saw.start_cents - (((f32)phase / (f32)osc->period) * (f32)osc->data.vib_saw.span_cents));
            audWriteOscF32(val_out, audCents2Ratio(cents));
            break;
        }

        case JFG_OSC_VIBRATO_SAW_UP: {
            u16 phase = (u16)(osc->phase + 1U);
            s32 cents;

            if (phase <= osc->period) {
                osc->phase = phase;
            } else {
                osc->phase = 0U;
                phase = 0U;
            }

            cents = (s32)((((f32)phase / (f32)osc->period) * (f32)osc->data.vib_saw.span_cents) + (f32)osc->data.vib_saw.start_cents);
            audWriteOscF32(val_out, audCents2Ratio(cents));
            break;
        }

        default:
            break;
    }

    return delta_us;
}

void amStopOsc(BytePtr *osc_state_ptr) {
    audPushFreeOsc(osc_state_ptr);
}
