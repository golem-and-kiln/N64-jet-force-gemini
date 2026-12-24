/* Squadron ID allocation, AI sensory event matching, and squaddie region wander/evade logic. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b16.h"

s32 squadstidyeventlist_step_60(void) {
    s32 squadron_count = 0;
    JfgAiActor **squadrons = jfgB16GetSquadronList(&squadron_count);
    u32 used_ids_mask = 0U;

    while (squadron_count-- != 0) {
        JfgAiActor *squadron = squadrons[squadron_count];
        Wave7ModsAiJfgSquadronState *squadron_state = squadron->state;

        used_ids_mask |= (1U << ((u32)(s32)squadron_state->squad_id_78 & 31U));
    }

    for (; squadron_count < 0x20; squadron_count++) {
        if ((used_ids_mask & (1U << ((u32)squadron_count & 31U))) == 0U) {
            return squadron_count;
        }
    }

    return -1;
}

OpaquePtr squadstidyeventlist_step_61(void) {
    JfgSquadEventEntry *events = jfgB16GetEventList();
    Wave7ModsAiJfgSquadronState *squadron_state = gMod003_squadstidyeventlist_bss_19;
    Wave7ModsAiJfgSquaddieStateV2 *squaddie_state = gMod003_squadstidyeventlist_bss_17;
    u32 best_dist_sq = 0xFFFFFFFFU;
    JfgSquadEventEntry *best_event = NULL;
    s32 best_event_type = -1;
    JfgAiActor *best_source = NULL;
    s32 idx;

    for (idx = 0; idx < JFG_B16_EVENT_COUNT; idx++) {
        JfgSquadEventEntry *ev = &events[idx];
        JfgAiActor *source_obj;
        f32 dist_sq_f;
        u32 dist_sq;
        s16 angle_to_ev;
        s16 angle_diff;
        s32 detected;
        u8 ev_type;

        if (ev->active == 0U) {
            continue;
        }

        source_obj = jfgB16MaskedActorPtr(ev->source_word);
        if ((source_obj != NULL) && (source_obj->queued_for_removal_A0 != 0U)) {
            ev->active = 0U;
            continue;
        }

        ev_type = ev->event_type;
        if ((squadron_state->substate_30 == JFG_B16_SQUAD_SUBSTATE_SKIP_NINE) &&
            (ev_type == JFG_B16_EVENT_TYPE_NINE)) {
            continue;
        }

        if (((ev_type == JFG_B16_EVENT_TYPE_NINE) || (ev_type == JFG_B16_EVENT_TYPE_EIGHT)) &&
            ((squaddie_state->flags_03 & JFG_B16_SQUADDIE_FLAG03_HIGH_EVENT) == 0U)) {
            continue;
        }

        if ((squadron_state->behavior_32 == JFG_B16_SQUAD_BEHAVIOR_SKIP_ONE) &&
            (ev_type == JFG_B16_EVENT_TYPE_ONE)) {
            continue;
        }

        dist_sq_f = GetRangeSquared2D(
            squaddie_state->anchor_pos.x,
            squaddie_state->anchor_pos.z,
            (f32)ev->pos_x,
            (f32)ev->pos_z
        );
        dist_sq = jfgB16F32ToSaturatedU32(dist_sq_f);

        angle_to_ev = (s16)Arctanf(
            squaddie_state->anchor_pos.x - (f32)ev->pos_x,
            squaddie_state->anchor_pos.z - (f32)ev->pos_z
        );
        angle_diff = (s16)mathDiffAngle((s32)angle_to_ev, (s32)squaddie_state->yaw_9C);
        if (angle_diff < 0) {
            angle_diff = (s16)(-angle_diff);
        }

        detected = 0;
        if ((ev->sense_flags & JFG_B16_EVENT_SENSE_SOUND) != 0U) {
            s32 volume = JFG_B16_EVENT_DEFAULT_SOUND_VOL;

            if (ev->sfx_id != 0U) {
                Vec3f ev_pos;
                Vec3f sq_pos = squaddie_state->anchor_pos;

                ev_pos.x = (f32)ev->pos_x;
                ev_pos.y = (f32)ev->pos_y;
                ev_pos.z = (f32)ev->pos_z;
                volume = amSndGetXYZVolume((u16)ev->sfx_id, &ev_pos, &sq_pos);
            }
            detected = (volume >= (s32)squadron_state->hearing_thresh_21) ? 1 : 0;
        }

        if ((detected == 0) && ((ev->sense_flags & JFG_B16_EVENT_SENSE_FAR_SIGHT) != 0U)) {
            u32 sight_range = (u32)squadron_state->sight_range_1F << JFG_B16_EVENT_FAR_RANGE_SHIFT;

            if (dist_sq < (sight_range * sight_range)) {
                detected = ((s32)angle_diff < ((s32)squadron_state->fov_angle_20 * JFG_B16_EVENT_FOV_UNIT_SCALE)) ? 1 : 0;
            }
        }

        if ((detected == 0) && ((ev->sense_flags & JFG_B16_EVENT_SENSE_NEAR_SIGHT) != 0U)) {
            u32 near_range = (u32)squadron_state->near_range_22 << JFG_B16_EVENT_NEAR_RANGE_SHIFT;

            if (dist_sq < (near_range * near_range)) {
                detected = ((s32)angle_diff < ((s32)squadron_state->near_fov_23 * JFG_B16_EVENT_FOV_UNIT_SCALE)) ? 1 : 0;
            }
        }

        if ((ev_type == JFG_B16_EVENT_TYPE_EIGHT) ||
            (ev_type == JFG_B16_EVENT_TYPE_TWO) ||
            (ev_type == JFG_B16_EVENT_TYPE_NINE)) {
            dist_sq >>= JFG_B16_EVENT_PRIORITY_DIST_SHIFT;
        }

        if ((detected != 0) && (best_dist_sq >= dist_sq)) {
            if (source_obj != NULL) {
                if (source_obj == best_source) {
                    if (best_event_type < (s32)ev_type) {
                        best_dist_sq = dist_sq;
                        best_event = ev;
                        best_event_type = (s32)ev_type;
                    }
                } else {
                    best_dist_sq = dist_sq;
                    best_event = ev;
                    best_event_type = (s32)ev_type;
                    best_source = source_obj;
                }
            } else {
                best_dist_sq = dist_sq;
                best_event = ev;
                best_event_type = (s32)ev_type;
                best_source = NULL;
            }
        }
    }

    return best_event;
}

OpaquePtr squadsGetLoudestEvent(OpaquePtr squaddie_raw, f32 *out_volume) {
    JfgAiActor *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquaddieStateV2 *squaddie_state = squaddie->state;
    Wave7ModsAiJfgSquadronState *squadron_state = gMod003_squadstidyeventlist_bss_19;
    JfgSquadEventEntry *events = jfgB16GetEventList();
    JfgSquadEventEntry *best_event = NULL;
    u32 best_dist_sq = 0xFFFFFFFFU;
    s32 idx;

    *out_volume = 0.0f;

    for (idx = 0; idx < JFG_B16_EVENT_COUNT; idx++) {
        JfgSquadEventEntry *ev = &events[idx];
        JfgAiActor *source_obj;
        Vec3f ev_pos;
        Vec3f sq_pos;
        s32 volume;
        f32 dist_sq_f;
        u32 dist_sq;

        if (ev->active == 0U) {
            continue;
        }

        source_obj = jfgB16MaskedActorPtr(ev->source_word);
        if ((source_obj != NULL) && (source_obj->queued_for_removal_A0 != 0U)) {
            ev->active = 0U;
            continue;
        }

        if ((ev->sense_flags & JFG_B16_EVENT_SENSE_SOUND) == 0U) {
            continue;
        }

        ev_pos.x = (f32)ev->pos_x;
        ev_pos.y = (f32)ev->pos_y;
        ev_pos.z = (f32)ev->pos_z;
        sq_pos = squaddie_state->anchor_pos;
        volume = amSndGetXYZVolume((u16)ev->sfx_id, &ev_pos, &sq_pos);

        if (volume < (s32)squadron_state->hearing_thresh_21) {
            continue;
        }

        dist_sq_f = GetRangeSquared2D(
            squaddie_state->anchor_pos.x,
            squaddie_state->anchor_pos.z,
            (f32)ev->pos_x,
            (f32)ev->pos_z
        );
        dist_sq = jfgB16F32ToSaturatedU32(dist_sq_f);

        if (best_dist_sq >= dist_sq) {
            best_event = ev;
            best_dist_sq = dist_sq;
            *out_volume = (f32)volume;
        }
    }

    return best_event;
}

s32 squadstidyeventlist_step_62(void) {
    s32 found = 0;
    OpaquePtr saved_squaddie = gMod003_squadstidyeventlist_bss_16;
    Wave7ModsAiJfgSquadronState *squadron_state;
    Wave7ModsAiJfgSquaddieStateV2 *squaddie_state;
    JfgAiActor *squaddie;
    JfgAiActor *closest_player;
    s32 region_addr;
    JfgRegion *region;
    s32 probe_step;

    /* TODO: binary calls squadsPrepareToProcessSquaddie with inherited $a0; game_api.h types step_62(void). */
    if (squadsPrepareToProcessSquaddie(NULL) == 0) {
        return 0;
    }

    squadron_state = gMod003_squadstidyeventlist_bss_19;
    squaddie_state = gMod003_squadstidyeventlist_bss_17;
    squaddie = gMod003_squadstidyeventlist_bss_16;
    closest_player = gMod003_squadstidyeventlist_bss_23;

    region_addr = GetRegion((s32)squadron_state->region_idx_7A);
    region = jfgB16RegionFromWord(region_addr);

    for (probe_step = JFG_B16_WANDER_PROBE_STEPS; probe_step >= 0; probe_step--) {
        s32 offset = probe_step - JFG_B16_WANDER_PROBE_CENTER;
        s32 abs_offset = (offset > 0) ? offset : -offset;
        s16 probe_angle = (s16)((s32)squaddie->rot.x + (offset << JFG_B16_WANDER_PROBE_ANGLE_SHIFT));
        f32 probe_dist = (5.0f - (f32)abs_offset) * squaddie->hitbox->radius_xz;
        f32 cand_x = squaddie->pos.x - (Sinf((u32)(s32)probe_angle) * probe_dist);
        f32 cand_z = squaddie->pos.z - (Cosf((s32)probe_angle) * probe_dist);

        if ((IsPointInRegion(cand_x, cand_z, region) != 0) &&
            (IsPointInSibling(cand_x, cand_z) == 0)) {
            found = 1;
            break;
        }
    }

    if (GetRangeSquared2D(
            squaddie->pos.x,
            squaddie->pos.z,
            squaddie_state->target_pos.x,
            squaddie_state->target_pos.z
        ) < JFG_B16_WANDER_STOP_DIST_SQ) {
        found = 1;
        squaddie_state->flags_02 &= (u8)(~JFG_B16_SQUADDIE_FLAG02_HAS_DEST);
    }

    if (found != 0) {
        if ((squaddie_state->flags_02 & JFG_B16_SQUADDIE_FLAG02_HAS_DEST) == 0U) {
            s32 retries;

            for (retries = JFG_B16_WANDER_DEST_RETRIES; retries >= 0; retries--) {
                s16 dir_angle;
                f32 step_dist;
                f32 dest_x;
                f32 dest_z;

                if ((retries == JFG_B16_WANDER_DEST_RETRIES) &&
                    (IsPointInRegion(closest_player->pos.x, closest_player->pos.z, region) != 0)) {
                    s32 away_angle = Arctanf(
                        squaddie->pos.x - closest_player->pos.x,
                        squaddie->pos.z - closest_player->pos.z
                    );
                    dir_angle = (s16)(mathRnd(-JFG_B16_WANDER_AWAY_JITTER, JFG_B16_WANDER_AWAY_JITTER) + away_angle);
                } else {
                    dir_angle = (s16)mathRnd(-0x8000, 0x7FFF);
                }

                step_dist = (f32)mathRnd(JFG_B16_WANDER_DIST_MIN, JFG_B16_WANDER_DIST_MAX);
                dest_x = squaddie->pos.x - (Sinf((u32)(s32)dir_angle) * step_dist);
                dest_z = squaddie->pos.z - (Cosf((s32)dir_angle) * step_dist);

                if (DoesLineCrossRegion(
                        squaddie->pos.x,
                        squaddie->pos.z,
                        dest_x,
                        dest_z,
                        (u32)region_addr,
                        NULL,
                        -1,
                        0xFFU
                    ) == 0) {
                    squaddie_state->target_pos.x = dest_x;
                    squaddie_state->target_pos.z = dest_z;
                    squaddie_state->flags_02 |= JFG_B16_SQUADDIE_FLAG02_HAS_DEST;
                    squadsPrepareToProcessSquaddie(saved_squaddie);
                    return 0;
                }
            }

            squaddie_state->target_pos.x = squaddie->pos.x;
            squaddie_state->target_pos.z = squaddie->pos.z;
        }
    } else {
        squaddie_state->flags_02 &= (u8)(~JFG_B16_SQUADDIE_FLAG02_HAS_DEST);
    }

    squadsPrepareToProcessSquaddie(saved_squaddie);
    return 0;
}
