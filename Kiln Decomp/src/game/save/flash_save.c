/* Flash ROM queue init, 8x8x8 spatial hit compare mask, inelastic collision velocity, FMV init, and sound event pump. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b03.h"

static u32 hitAxisOverlapMask(s16 min_bound, s16 max_bound, s32 query_min, s32 query_max, u32 start_bit) {
    s16 step = (s16)(((s32)(max_bound - min_bound) >> 3) + 1);
    s16 cell_lo = min_bound;
    s16 cell_hi = (s16)(min_bound + step);
    u32 mask = 0U;
    u32 bit = start_bit;
    s32 slice;

    if (query_max < min_bound) {
        query_max = min_bound;
    }
    if (query_min < min_bound) {
        query_min = min_bound;
    }
    if (max_bound < query_max) {
        query_max = max_bound;
    }
    if (max_bound < query_min) {
        query_min = max_bound;
    }

    for (slice = 0; slice < 8; slice++) {
        if ((cell_hi >= query_min) && (query_max >= cell_lo)) {
            mask |= bit;
        }
        cell_hi = (s16)(cell_hi + step);
        cell_lo = (s16)(cell_lo + step);
        bit <<= 1;
    }
    return mask;
}

void flashROMInit(void) {
    osCreateMesgQueue(&gEngineStateVar_289, &gEngineStateVar_288, 1);
    osSetEventMesg(2, &gEngineStateVar_289, 1);
    osCreateMesgQueue(&gEngineStateVar_285, &gEngineStateVar_286, 1);
    osCartRomInit();
    osFlashInit();
}

s32 hitGetModCompareMask(OpaquePtr bounds_raw, s16 x0, s16 y0, s32 z0, s32 x1, s32 y1, s32 z1) {
    const JfgHitBox16 *bounds = bounds_raw;
    u32 mask;

    if (bounds == NULL) {
        return 0;
    }

    mask = hitAxisOverlapMask(bounds->min_x, bounds->max_x, x0, x1, 1U);
    mask |= hitAxisOverlapMask(bounds->min_z, bounds->max_z, z0, z1, 1U << 8);
    mask |= hitAxisOverlapMask(bounds->min_y, bounds->max_y, y0, y1, 1U << 16);
    return (s32)mask;
}

OpaquePtr hitGetInelasticVelocity(OpaquePtr obj_a_raw, OpaquePtr obj_b_raw, f32 *out_vx, f32 *out_vy, f32 *out_vz) {
    const JfgHitObject *obj_a = obj_a_raw;
    const JfgHitObject *obj_b = obj_b_raw;

    if ((obj_a != NULL) && (obj_b != NULL)) {
        f32 mass_a = obj_a->physics->mass;
        f32 mass_b = obj_b->physics->mass;
        f32 weight_a;
        f32 weight_b;

        if (mass_a <= 0.0f) {
            if (mass_b <= 0.0f) {
                weight_a = 0.5f;
                weight_b = 0.5f;
            } else {
                weight_a = 1.0f;
                weight_b = 0.0f;
            }
        } else if (mass_b <= 0.0f) {
            weight_a = 0.0f;
            weight_b = 1.0f;
        } else {
            f32 total_mass = mass_a + mass_b;
            weight_a = mass_a / total_mass;
            weight_b = mass_b / total_mass;
        }

        *out_vx = (obj_a->vel_x * weight_a) + (obj_b->vel_x * weight_b);
        *out_vy = (obj_a->vel_y * weight_a) + (obj_b->vel_y * weight_b);
        *out_vz = (obj_a->vel_z * weight_a) + (obj_b->vel_z * weight_b);
        return NULL;
    }

    if ((obj_a == NULL) && (obj_b == NULL)) {
        *out_vx = 0.0f;
        *out_vy = 0.0f;
        *out_vz = 0.0f;
        return NULL;
    }

    if (obj_a == NULL) {
        *out_vx = obj_b->vel_x;
        *out_vy = obj_b->vel_y;
        *out_vz = obj_b->vel_z;
        return NULL;
    }

    *out_vx = obj_a->vel_x;
    *out_vy = obj_a->vel_y;
    *out_vz = obj_a->vel_z;
    return NULL;
}

s32 fmvInit(void) {
    OpaquePtr players_raw = &Player;
    JfgFmvPlayer *players = players_raw;
    s32 i;

    fmvSetTable(piRomLoad(0x45));
    for (i = 0; i < 2; i++) {
        players[i].state = -1;
        players[i].fmv_state_14 = 0;
        players[i].fmv_state_18 = 0;
        players[i].fmv_state_1C = 0;
        players[i].fmv_state_20 = 0;
    }
    return 0;
}

s32 save_helper_1(OpaquePtr sndp_raw) {
    JfgSndPlayer *sndp = sndp_raw;

    do {
        if (sndp->cur_event.type == JFG_SND_EVT_PAUSE) {
            JfgSndEvent pause_evt = {0};
            pause_evt.type = JFG_SND_EVT_PAUSE;
            sndPostEvent(&sndp->evtq, &pause_evt, sndp->frame_time);
        } else {
            save_helper_2(&sndp->cur_event.type);
        }
        sndp->next_delta = sndNextEvent(&sndp->evtq, &sndp->cur_event);
    } while (sndp->next_delta == 0);

    sndp->cur_time += sndp->next_delta;
    return sndp->next_delta;
}
