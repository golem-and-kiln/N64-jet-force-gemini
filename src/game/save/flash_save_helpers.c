/* Sound player state list removal, sound playback scheduling (ad_sndp_play), and masked voice stop helper. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b03.h"

void save_helper_7(s32 *state_raw) {
    OpaquePtr raw = state_raw;
    JfgSoundState *state = raw;
    JfgSoundState *free_head;

    if (sndGetActiveHead() == state) {
        sndSetActiveHead(state->next);
    }
    if (sndGetActiveTail() == state) {
        sndSetActiveTail(state->prev);
    }
    sndUnlinkNode(state);

    free_head = sndGetFreeHead();
    if (free_head != NULL) {
        state->next = free_head;
        state->prev = NULL;
        free_head->prev = state;
        sndSetFreeHead(state);
    } else {
        state->prev = NULL;
        state->next = NULL;
        sndSetFreeHead(state);
    }

    if ((state->flags & JFG_SND_FLAG_VOICE) != 0U) {
        gEngineDataVar_521 -= 1;
    }
    state->play_state = JFG_SND_STATE_STOPPED;

    if (state->handle != NULL) {
        OpaquePtr handle_val = *state->handle;
        if (handle_val == state) {
            *state->handle = NULL;
        }
        state->handle = NULL;
    }
}

s32 * ad_sndp_play(OpaquePtr bank_raw, s16 sound_id, u16 vol, u8 pan, f32 pitch, u8 fx_mix, BytePtr *out_handle) {
    JfgAlBank *bank = bank_raw;
    JfgSndPlayer *sndp = sndGetPlayer();
    JfgSoundState *first_state = NULL;
    s16 chained_sound_id = 0;
    s32 chain_delay = 0;
    s32 delay_accum = 0;

    while (sound_id != 0) {
        JfgAlInstrument *inst = bank->inst_array[0];
        JfgAlSound *sound = inst->sound_array[sound_id];
        JfgSoundState *state = sndAllocSoundState(bank, sound);
        JfgAlKeyMap *keymap = sound->keymap;
        s32 step_delay = 0;

        if (state != NULL) {
            JfgSndEvent play_evt = {0};
            s32 adjusted_pan;

            sndp->last_state = state;
            play_evt.type = JFG_SND_EVT_START;
            play_evt.state = state;

            adjusted_pan = ((s32)pan + (s32)state->pan) - 0x40;
            if (adjusted_pan >= 0x80) {
                adjusted_pan = 0x7F;
            } else if (adjusted_pan < 0) {
                adjusted_pan = 0;
            }
            state->pan = (u8)adjusted_pan;

            state->vol = (s16)(((u32)vol * (u32)(s32)state->vol) >> 15);
            state->pitch *= pitch;
            state->fx_mix = fx_mix;

            step_delay = (s32)keymap->velocity_max * JFG_SND_DELAY_FRAME;
            if ((state->flags & JFG_SND_FLAG_CHAIN) != 0U) {
                state->flags &= (u8)~JFG_SND_FLAG_CHAIN;
                sndPostEvent(&sndp->evtq, &play_evt, delay_accum + 1);
                chain_delay = step_delay + 1;
                chained_sound_id = sound_id;
            } else {
                sndPostEvent(&sndp->evtq, &play_evt, step_delay + 1);
            }
            first_state = state;
        } else {
            sndLogPrintf(&gEngineDataVar_1038, sound_id, 0U, 0U, 0, 0.0f);
        }

        delay_accum += step_delay;
        sound_id = (s16)((s32)keymap->velocity_min + (((s32)keymap->key_min & 0xC0) << 2));
        if (state == NULL) {
            break;
        }
    }

    if (first_state != NULL) {
        first_state->flags |= JFG_SND_FLAG_HEAD;
        first_state->handle = out_handle;
        if (chained_sound_id != 0) {
            JfgSndEvent chain_evt = {0};
            first_state->flags |= JFG_SND_FLAG_CHAIN;
            chain_evt.type = JFG_SND_EVT_CHAIN;
            chain_evt.state = first_state;
            chain_evt.data.i = chained_sound_id;
            chain_evt.bank = bank;
            sndPostEvent(&sndp->evtq, &chain_evt, chain_delay);
        }
    }

    if (out_handle != NULL) {
        OpaquePtr first_raw = first_state;
        *out_handle = first_raw;
    }

    {
        OpaquePtr first_raw = first_state;
        return first_raw;
    }
}

void save_helper_8(u8 flag_mask) {
    JfgSndPlayer *sndp = sndGetPlayer();
    s32 prev_mask = osSetIntMask(1);
    JfgSoundState *cur = sndGetActiveHead();

    while (cur != NULL) {
        JfgSndEvent stop_evt = {0};
        stop_evt.type = JFG_SND_EVT_FADE_STOP;
        stop_evt.state = cur;

        if ((cur->flags & flag_mask) == flag_mask) {
            cur->flags &= (u8)~JFG_SND_FLAG_CHAIN;
            sndPostEvent(&sndp->evtq, &stop_evt, 0);
        }
        cur = cur->next;
    }

    osSetIntMask(prev_mask);
}
