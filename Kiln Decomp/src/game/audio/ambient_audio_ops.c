/* Sound player initialization, per-sound priority setter, and state getter (gsSndpNew, gsSndpSetPriority, gsSndpGetState). */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b18.h"

void gsSndpNew(OpaquePtr config_raw) {
    GsSndpConfig *config = config_raw;
    GsSndPlayer *sndp = gEngineDataVar_519;
    OpaquePtr states_raw;
    OpaquePtr events_raw;
    GsSndState *states;
    s16 frame_evt_type;
    u32 idx;

    sndp->max_voices = config->max_voices;
    sndp->voice_limit = config->max_voices;
    sndp->active_count = 0;
    sndp->frame_time = GS_SNDP_DEFAULT_FRAME_TIME;

    states_raw = alHeapDBAlloc(0, 0, config->heap, 1, (s32)(config->max_sounds * sizeof(GsSndState)));
    sndp->snd_states = states_raw;

    events_raw = alHeapDBAlloc(0, 0, config->heap, 1, config->max_events * GS_AL_EVENT_LIST_ITEM_SIZE);
    audEvtqNew(sndp->evtq, events_raw, config->max_events);

    gEngineDataVar_518 = sndp->snd_states;
    states = sndp->snd_states;
    for (idx = 1U; idx < config->max_sounds; idx++) {
        OpaquePtr cur_state = &states[idx];
        alLink(cur_state, &states[idx - 1U]);
    }

    gEngineStateVar_602 = audPtrToAddr(alHeapDBAlloc(0, 0, config->heap, 2, (s32)config->num_channels));
    audInitChannelVolumes(gEngineStateVar_602, config->num_channels, 0x7FFF);

    sndp->next = NULL;
    sndp->handler = audSndpHandlerOpaque();
    sndp->client_data = sndp;

    n_alSynAddSndPlayer(sndp);

    frame_evt_type = GS_SNDP_EVENT_FRAME_TICK;
    audEvtqPostEvent(sndp->evtq, &frame_evt_type, sndp->frame_time);
    sndp->next_delta = n_alEvtqNextEvent(sndp->evtq, sndp->next_event);
}

void gsSndpSetPriority(OpaquePtr sound_raw, s32 priority) {
    GsSndState *sound = sound_raw;

    if (sound != NULL) {
        sound->priority = (s8)priority;
    }
}

u8 gsSndpGetState(OpaquePtr sound_raw) {
    GsSndState *sound = sound_raw;

    if (sound != NULL) {
        return sound->state;
    }
    return 0U;
}
