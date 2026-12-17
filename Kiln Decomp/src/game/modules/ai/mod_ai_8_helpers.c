/* Squaddie ambient sound doppler tracking, anim events, growls, blood spurts, and activation helpers. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b25.h"

static s32 squadHasAmbientAudioType(u16 squad_type) {
    switch (squad_type) {
    case JFG_SQUAD_TYPE_43:
    case JFG_SQUAD_TYPE_45:
    case JFG_SQUAD_TYPE_84:
    case JFG_SQUAD_TYPE_109:
    case JFG_SQUAD_TYPE_131:
    case JFG_SQUAD_TYPE_336:
    case JFG_SQUAD_TYPE_338:
        return 1;
    default:
        return 0;
    }
}

void squadstidyeventlist_step_100(void) {
    JfgB25SquadronState *squadron_state = jfgB25ActiveSquadronState();
    u16 squad_type = squadron_state->squad_type;
    f32 best_dist_sq = gMod003_squadstidyeventlist_data_57;
    JfgB25ActorObj *closest_member = NULL;
    JfgB25ActorObj *member = NULL;
    JfgB25ActorObj *ref_player = NULL;
    const JfgB25BaddySfxEntry *sfx_table = NULL;
    s32 baddy_idx = 0;
    u16 ambient_sfx_id = 0;
    f32 dx = 0.0f;
    f32 dy = 0.0f;
    f32 dz = 0.0f;
    f32 dist = 0.0f;
    f32 radial_speed = 0.0f;
    s32 cents = 0;
    f32 target_ratio = 0.0f;
    f32 pitch_scale = 0.0f;
    f32 min_pitch_scale = 0.0f;
    f32 scaled_pitch = 0.0f;
    s32 pitch_byte = 0;

    if (!squadHasAmbientAudioType(squad_type)) {
        return;
    }

    member = squadron_state->member_head;
    while (member != NULL) {
        JfgB25SquaddieState *member_state = member->state.squaddie;

        if (member_state->health > 0) {
            f32 dist_sq = 0.0f;

            ref_player = jfgB25RefPlayerObj();
            dist_sq = GetRangeSquared(
                member->pos.x, member->pos.y, member->pos.z,
                ref_player->pos.x, ref_player->pos.y, ref_player->pos.z
            );
            if (dist_sq < best_dist_sq) {
                best_dist_sq = dist_sq;
                closest_member = member;
            }
        }
        member = member_state->next_member;
    }

    if (closest_member == NULL) {
        if (squadron_state->ambient_snd_handle != 0) {
            amSndStopXYZ(squadron_state->ambient_snd_handle);
        }
        return;
    }

    baddy_idx = BaddyTypeToIndex((s32)squad_type);
    sfx_table = jfgB25BaddySfxTable();
    ambient_sfx_id = sfx_table[baddy_idx].ambient_sfx_id;
    if (ambient_sfx_id == 0U) {
        return;
    }

    squadron_state = jfgB25ActiveSquadronState();
    if (squadron_state->ambient_snd_handle == 0) {
        jfgB25PlaySfxXYZ(
            ambient_sfx_id,
            closest_member->pos.x,
            closest_member->pos.y,
            closest_member->pos.z,
            JFG_SQUAD_SFX_PRIORITY_AMBIENT,
            &squadron_state->ambient_snd_handle
        );
    } else {
        amSndSetXYZ(
            jfgB25OpaqueFromS32(squadron_state->ambient_snd_handle),
            closest_member->pos.x,
            closest_member->pos.y,
            closest_member->pos.z
        );
    }

    squadron_state = jfgB25ActiveSquadronState();
    if (squadron_state->ambient_snd_handle == 0) {
        return;
    }

    ref_player = jfgB25RefPlayerObj();
    dx = closest_member->pos.x - ref_player->pos.x;
    dy = closest_member->pos.y - ref_player->pos.y;
    dz = closest_member->pos.z - ref_player->pos.z;
    dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

    radial_speed = (squadron_state->prev_sound_dist - dist) / jfgB25GetFrameDt();
    if (radial_speed > JFG_DOPPLER_SPEED_CLAMP) {
        radial_speed = JFG_DOPPLER_SPEED_CLAMP;
    } else if (radial_speed < -JFG_DOPPLER_SPEED_CLAMP) {
        radial_speed = -JFG_DOPPLER_SPEED_CLAMP;
    }

    cents = (s32)(((JFG_DOPPLER_BASE_SPEED + radial_speed) / (JFG_DOPPLER_BASE_SPEED - radial_speed)) *
                  JFG_DOPPLER_CENTS_SCALE);
    target_ratio = jfgB25AlCents2Ratio(cents);

    pitch_scale = squadron_state->sound_pitch_scale;
    pitch_scale = pitch_scale + ((target_ratio - pitch_scale) * JFG_DOPPLER_SMOOTH_FACTOR);
    squadron_state->sound_pitch_scale = pitch_scale;

    min_pitch_scale = gMod003_squadstidyeventlist_data_58;
    if (pitch_scale > JFG_DOPPLER_MAX_PITCH_SCALE) {
        squadron_state->sound_pitch_scale = JFG_DOPPLER_MAX_PITCH_SCALE;
    } else if (pitch_scale < min_pitch_scale) {
        squadron_state->sound_pitch_scale = min_pitch_scale;
    }

    squadron_state->prev_sound_dist = dist;
    scaled_pitch = squadron_state->sound_pitch_scale * JFG_DOPPLER_PITCH_PCT_SCALE;
    if (scaled_pitch < 0.0f) {
        pitch_byte = JFG_DOPPLER_PITCH_OVERFLOW_BYTE;
    } else {
        pitch_byte = (s32)((u32)scaled_pitch & JFG_DOPPLER_PITCH_BYTE_MASK);
    }
    amSndSetPitchXYZ(jfgB25OpaqueFromS32(squadron_state->ambient_snd_handle), pitch_byte);
}

void SquaddieAnimEventHandler(OpaquePtr squaddie_raw, u16 event_id) {
    JfgB25ActorObj *squaddie = squaddie_raw;
    JfgB25SquaddieState *squaddie_state = NULL;
    JfgB25SquadronState *squadron_state = NULL;
    s32 sfx_id = -1;
    s32 sfx_rand = 0;

    if (squadsPrepareToProcessSquaddie(squaddie_raw) == 0) {
        return;
    }

    squaddie_state = jfgB25ActiveSquaddieState();
    if ((event_id == JFG_SQUAD_ANIM_EVT_STEP_4) &&
        ((squaddie_state->flags_00 & JFG_SQUADDIE_FLAG00_NO_ANIM_EVT) != 0U)) {
        squaddie->action_state = JFG_SQUAD_ACTION_EVT_4;
        return;
    }

    squadron_state = jfgB25ActiveSquadronState();
    switch (squadron_state->squad_type) {
    case JFG_SQUAD_TYPE_102:
        switch (event_id) {
        case JFG_SQUAD_ANIM_EVT_STEP_1:
            squaddie->action_state = JFG_SQUAD_ACTION_EVT_1;
            break;
        case JFG_SQUAD_ANIM_EVT_STEP_2:
            squaddie->action_state = JFG_SQUAD_ACTION_EVT_2;
            sfx_id = JFG_SQUAD_SFX_STEP_BASE;
            sfx_rand = JFG_SQUAD_SFX_STEP_RANGE;
            break;
        case JFG_SQUAD_ANIM_EVT_STEP_3:
            squaddie->action_state = JFG_SQUAD_ACTION_NONE;
            break;
        default:
            break;
        }
        break;
    case JFG_SQUAD_TYPE_151: {
        Vec3f poly_pos = {0.0f, 0.0f, 0.0f};

        squadsGetChildPolyPosition(0, &poly_pos.x, &poly_pos.y, &poly_pos.z);
        objCreateBonusItem(poly_pos.x, poly_pos.y, poly_pos.z, JFG_SQUAD_BONUS_ITEM_TYPE);
        return;
    }
    case JFG_SQUAD_TYPE_284:
        sfx_id = JFG_SQUAD_SFX_HEAVY_STEP;
        break;
    case JFG_SQUAD_TYPE_144:
        if (event_id == JFG_SQUAD_ANIM_EVT_STEP_1) {
            sfx_id = JFG_SQUAD_SFX_HEAVY_STEP;
        } else {
            sfx_id = JFG_SQUAD_SFX_STEP_BASE;
            sfx_rand = JFG_SQUAD_SFX_STEP_RANGE;
        }
        break;
    case JFG_SQUAD_TYPE_165:
        break;
    case JFG_SQUAD_TYPE_225:
        sfx_id = (s32)event_id + JFG_SQUAD_SFX_SPIDER_BASE;
        break;
    case JFG_SQUAD_TYPE_95:
    case JFG_SQUAD_TYPE_120:
    case JFG_SQUAD_TYPE_140:
    case JFG_SQUAD_TYPE_141:
    case JFG_SQUAD_TYPE_153:
    case JFG_SQUAD_TYPE_156:
    case JFG_SQUAD_TYPE_289:
    case JFG_SQUAD_TYPE_303:
        sfx_id = JFG_SQUAD_SFX_GRUNT_BASE;
        sfx_rand = JFG_SQUAD_SFX_GRUNT_RANGE;
        break;
    case JFG_SQUAD_TYPE_324:
        FatBobPhaseChange(squaddie_raw, (s32)event_id);
        return;
    case JFG_SQUAD_TYPE_103:
        SlugBossPhaseChange(squaddie_raw, (s32)event_id);
        return;
    default:
        break;
    }

    if (sfx_id != -1) {
        if (sfx_rand != 0) {
            sfx_id += mathRnd(0, sfx_rand);
        }
        jfgB25PlaySfxXYZ(
            (u16)((u32)sfx_id & 0xFFFFU),
            squaddie->pos.x,
            squaddie->pos.y,
            squaddie->pos.z,
            JFG_SQUAD_SFX_PRIORITY_EVENT,
            NULL
        );
    }
}

static s32 squadTypeHasGrowlSfx(u16 squad_type) {
    switch (squad_type) {
    case JFG_SQUAD_TYPE_95:
    case JFG_SQUAD_TYPE_120:
    case JFG_SQUAD_TYPE_131:
    case JFG_SQUAD_TYPE_140:
    case JFG_SQUAD_TYPE_153:
    case JFG_SQUAD_TYPE_156:
    case JFG_SQUAD_TYPE_189:
    case JFG_SQUAD_TYPE_190:
    case JFG_SQUAD_TYPE_238:
    case JFG_SQUAD_TYPE_239:
    case JFG_SQUAD_TYPE_243:
    case JFG_SQUAD_TYPE_289:
    case JFG_SQUAD_TYPE_290:
    case JFG_SQUAD_TYPE_303:
    case JFG_SQUAD_TYPE_323:
    case JFG_SQUAD_TYPE_617:
        return 1;
    default:
        return 0;
    }
}

void squadstidyeventlist_step_101(s32 delta_time) {
    s32 squadron_count = 0;
    JfgB25ActorObj **squadron_list = jfgB25GetSquadronList(&squadron_count);
    s32 skip_count = 0;
    JfgB25ActorObj *chosen_member = NULL;
    JfgB25SquadronState *chosen_squadron = NULL;
    JfgB25ActorObj *player = NULL;
    f32 max_range_sq = 0.0f;
    s32 found = 0;
    s32 squad_idx = 0;

    if (SquaddieGrowlTimer >= delta_time) {
        SquaddieGrowlTimer -= delta_time;
        return;
    }

    SquaddieGrowlTimer = mathRnd(JFG_GROWL_TIMER_MIN, JFG_GROWL_TIMER_MAX);
    skip_count = mathRnd(0, JFG_GROWL_SKIP_MAX);
    player = jfgB25GetPlayerObj(0);
    max_range_sq = gMod003_squadstidyeventlist_data_59;

    for (squad_idx = squadron_count - 1; (squad_idx >= 0) && (found == 0); squad_idx--) {
        JfgB25SquadronState *squadron_state = squadron_list[squad_idx]->state.squadron;
        JfgB25ActorObj *member = squadron_state->member_head;

        while ((member != NULL) && (found == 0)) {
            JfgB25SquaddieState *member_state = member->state.squaddie;

            if ((member->queued_for_removal == 0U) &&
                (GetRangeSquared(
                    player->pos.x, player->pos.y, player->pos.z,
                    member->pos.x, member->pos.y, member->pos.z
                ) < max_range_sq)) {
                chosen_member = member;
                chosen_squadron = squadron_state;
                if (skip_count == 0) {
                    found = 1;
                } else {
                    skip_count--;
                }
            }
            member = member_state->next_member;
        }
    }

    if (chosen_member != NULL) {
        JfgB25SquaddieState *chosen_state = chosen_member->state.squaddie;

        if ((chosen_state->snd_handle == 0) &&
            (chosen_state->health > 0) &&
            squadTypeHasGrowlSfx(chosen_squadron->squad_type)) {
            s32 sfx_id = JFG_SQUAD_SFX_GROWL_BASE + mathRnd(0, JFG_SQUAD_SFX_GROWL_COUNT - 1);

            jfgB25PlaySfxXYZ(
                (u16)((u32)sfx_id & 0xFFFFU),
                chosen_member->pos.x,
                chosen_member->pos.y,
                chosen_member->pos.z,
                JFG_SQUAD_SFX_PRIORITY_EVENT,
                &chosen_state->snd_handle
            );
        }
    }
}

void squadstidyeventlist_step_102(s32 unused_arg, s32 spurt_count) {
    JfgB25ActorObj *squaddie = jfgB25ActiveSquaddieObj();
    JfgB25ModelPart *part = squaddie->parts[squaddie->part_idx];
    JfgB25PartDef *part_def = part->def;
    s32 blood_alpha = JFG_BLOOD_ALPHA_MAX;
    s32 i = 0;

    (void)unused_arg;

    if (squaddie->blood_color_ptr != NULL) {
        blood_alpha = (s32)(*squaddie->blood_color_ptr * JFG_BLOOD_ALPHA_SCALE);
    }

    for (i = 0; i < spurt_count; i++) {
        s16 angles[2] = {0, 0};
        Vec3f dir = {0.0f, 0.0f, JFG_BLOOD_BASE_SPEED};

        angles[0] = (s16)(mathRnd(0, JFG_BLOOD_YAW_RANGE) - JFG_BLOOD_YAW_BIAS);
        mathOneFloatPY(angles, &dir);

        if (part->skip_spurt == 0) {
            JfgMtx44Cols *mtx_base = NULL;
            JfgMtx44Cols *bone_mtx = NULL;
            Vec3f vel = {0.0f, 0.0f, 0.0f};
            f32 len = 0.0f;
            f32 speed_scale = 0.0f;
            Vec3f spawn_pos = {0.0f, 0.0f, 0.0f};
            JfgB25ActorObj *cur_squaddie = NULL;

            if (part_def->mtx_count == 0U) {
                return;
            }

            mtx_base = part->mtx_lists[part->mtx_slot];
            bone_mtx = &mtx_base[part_def->anim_info->bone_idx];
            mathMtxXFMF(bone_mtx, dir.x, dir.y, dir.z, &dir.x, &dir.y, &dir.z);

            vel.x = dir.x - bone_mtx->col3.x;
            vel.y = dir.y - bone_mtx->col3.y;
            vel.z = dir.z - bone_mtx->col3.z;
            len = sqrtf((vel.x * vel.x) + (vel.y * vel.y) + (vel.z * vel.z));
            speed_scale = (len == 0.0f) ? JFG_BLOOD_OUT_SPEED : (JFG_BLOOD_OUT_SPEED / len);

            if (part->spurt_offset != NULL) {
                spawn_pos = *part->spurt_offset;
                if (part_def->local_space_flag == 0) {
                    cur_squaddie = jfgB25ActiveSquaddieObj();
                    spawn_pos.x *= cur_squaddie->scale;
                    spawn_pos.y *= cur_squaddie->scale;
                    spawn_pos.z *= cur_squaddie->scale;
                    pointListRPYTransform(1, &cur_squaddie->rot, &spawn_pos, &spawn_pos);
                    cur_squaddie = jfgB25ActiveSquaddieObj();
                    spawn_pos.x += cur_squaddie->pos.x;
                    spawn_pos.y += cur_squaddie->pos.y;
                    spawn_pos.z += cur_squaddie->pos.z;
                }
            } else {
                cur_squaddie = jfgB25ActiveSquaddieObj();
                spawn_pos = cur_squaddie->pos;
            }

            cur_squaddie = jfgB25ActiveSquaddieObj();
            bloodSpurtAdd(
                spawn_pos.x,
                spawn_pos.y,
                spawn_pos.z,
                vel.x * speed_scale,
                vel.y * speed_scale,
                vel.z * speed_scale,
                blood_alpha,
                (s32)cur_squaddie->def_40->blood_type,
                JFG_BLOOD_SPURT_SCALE
            );
        }
    }
}

OpaquePtr squadstidyeventlist_step_103(void) {
    JfgB25SquadronState *squadron_state = jfgB25ActiveSquadronState();
    JfgB25SquaddieRomdef *romdef = jfgB25GetFirstDisactivatedSquaddie((s32)squadron_state->squad_id);

    if (romdef != NULL) {
        OpaquePtr squaddie = NULL;

        if (levelObjectFlagSet((s32)romdef->flag_id) != 0) {
            squadron_state = jfgB25ActiveSquadronState();
            squadron_state->count_63++;
            return NULL;
        }
        squaddie = jfgB25SetupObjectFromRomdef(romdef);
        SquaddieInitFromRomdef(squaddie, romdef);
        return squaddie;
    }

    if (levelObjectFlagSet(squadron_state->flag_id_8C) != 0) {
        squadron_state = jfgB25ActiveSquadronState();
        squadron_state->count_63++;
        squadron_state->flag_id_8C++;
        return NULL;
    }

    return squadstidyeventlist_step_94();
}

void SquaddieInit(void) {
    /* TODO: game_api.h types SquaddieInit as (void) instead of (OpaquePtr, OpaquePtr). */
    if ((SquadsModuleFlags & (JFG_SQUADS_FLAG_INIT_DONE | JFG_SQUADS_FLAG_DISABLED)) == 0) {
        SquaddieInitFromRomdef(NULL, NULL);
    }
}

void squadsAddToActiveSquaddies(s16 *romdef_ptr) {
    JfgB25SquaddieRomdef *romdef = jfgB25RomdefFromS16(romdef_ptr);

    squadstidyeventlist_step_58(GetSquadronFromIdentifier((s16)romdef->squad_id));

    if (levelObjectFlagSet((s32)romdef->flag_id) != 0) {
        JfgB25SquadronState *squadron_state = jfgB25ActiveSquadronState();

        squadron_state->count_63++;
        if ((s32)squadron_state->count_63 >= (s32)squadron_state->group_id) {
            if (squadron_state->active_level == 0U) {
                squadstidyeventlist_step_66(squadron_state, 0);
            } else if ((squadron_state->flags_28 & JFG_SQUADRON_FLAG28_TRIGGER_STEP99) != 0U) {
                squadstidyeventlist_step_99(objGetPlayerNo(0));
            } else if (((u32)squadron_state->flags_1A >> JFG_SQUADRON_FLAGS1A_MODE_SHIFT) ==
                       JFG_SQUADRON_FLAGS1A_MODE_ALT) {
                squadron_state->status_30 = JFG_SQUADRON_STATUS_ACTIVE_ALT;
            } else {
                squadron_state->status_30 = JFG_SQUADRON_STATUS_ACTIVE_DEFAULT;
            }
        }
    } else {
        objSetupObject(romdef_ptr, 1);
    }
}
