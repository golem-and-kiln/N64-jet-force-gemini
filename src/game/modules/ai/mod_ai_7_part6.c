/* Squaddie decapitation handling, animation weapon-trigger scanning, and particle trigger updates. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b23.h"

void squadsDecapitateSquaddie(OpaquePtr squaddie_raw, OpaquePtr projectile_raw) {
    JfgB23AiActor *squaddie = squaddie_raw;
    JfgB23AiActor *projectile = projectile_raw;
    JfgB23ProjState *proj_state = projectile->state;
    const JfgB23BaddyData *baddy_data = NULL;
    u8 head_part_id = 0U;

    squaddie->hitbox->hp_06 = 0;
    squaddie->hitbox->hit_source_3C = projectile_raw;
    GetBaddyData(squaddie_raw);
    squadsPlayerShootsSquaddie(squaddie_raw, jfgB23OpaqueToWord(proj_state->owner_obj));

    baddy_data = jfgB23CurrentBaddyData();
    head_part_id = baddy_data->head_part_id_2D;
    if (head_part_id != JFG_BADDY_NO_HEAD_PART) {
        squaddie->hitbox->hit_part_31 = head_part_id;
        SquaddieBodyPartHit(squaddie_raw, 0U);
    }
}

static void jfgSetWeaponTriggerSlot(JfgB23SquaddieState *squaddie_state, s32 match_idx, s32 trigger_slot) {
    u32 bits = squaddie_state->weapon_bits_04;
    u32 slot_bits = (u32)trigger_slot & JFG_WEAPON_SLOT_MASK;

    switch (match_idx) {
    case 0:
        squaddie_state->weapon_bits_04 =
            (bits & ~(JFG_WEAPON_SLOT_MASK << JFG_WEAPON_SLOT0_SHIFT)) | (slot_bits << JFG_WEAPON_SLOT0_SHIFT);
        break;
    case 1:
        squaddie_state->weapon_bits_04 =
            (bits & ~(JFG_WEAPON_SLOT_MASK << JFG_WEAPON_SLOT1_SHIFT)) | (slot_bits << JFG_WEAPON_SLOT1_SHIFT);
        break;
    case 2:
        squaddie_state->weapon_bits_04 =
            (bits & ~(JFG_WEAPON_SLOT_MASK << JFG_WEAPON_SLOT2_SHIFT)) | (slot_bits << JFG_WEAPON_SLOT2_SHIFT);
        break;
    case 3:
        squaddie_state->weapon_bits_04 =
            (bits & ~(JFG_WEAPON_SLOT_MASK << JFG_WEAPON_SLOT3_SHIFT)) | (slot_bits << JFG_WEAPON_SLOT3_SHIFT);
        break;
    default:
        break;
    }
}

s32 squadstidyeventlist_step_97(void) {
    JfgB23AiActor *squaddie = jfgB23CurrentSquaddie();
    const JfgB23AnimData *anim_data = jfgB23GetAnimData(squaddie);
    JfgB23SquaddieState *squaddie_state = jfgB23CurrentSquaddieState();
    f32 start_anim_time = squaddie->anim_time_28;
    f32 window_end = start_anim_time + (start_anim_time - squaddie_state->prev_anim_time_60);
    u32 anim_idx = 0U;
    const JfgB23AnimWeaponEntry *weapon_entry = NULL;
    s32 match_count = 0;
    s32 slot = 0;

    squaddie_state->weapon_bits_04 |= JFG_WEAPON_SLOTS_ALL_EMPTY;
    anim_idx = (anim_data->flags_04 << JFG_ANIM_INDEX_LSHIFT) >> JFG_ANIM_INDEX_RSHIFT;
    if (anim_idx == JFG_WEAPON_ANIM_INVALID) {
        return jfgB23AnimDataToWord(anim_data);
    }

    weapon_entry = &jfgB23AnimWeaponTable()[anim_idx];
    for (slot = JFG_WEAPON_TRIGGER_COUNT - 1; slot >= 0; slot--) {
        f32 trigger_time = weapon_entry->trigger_times[slot];
        s32 in_window = (squaddie->anim_time_28 <= trigger_time) && (trigger_time <= window_end);
        s32 at_zero_start = (squaddie_state->prev_anim_time_60 == 0.0f) && (trigger_time == 0.0f);

        if (in_window || at_zero_start) {
            squaddie_state->flags_00.bytes.flags_02 |= JFG_SQUADDIE_FLAG02_WEAPON_TRIG;
            jfgSetWeaponTriggerSlot(squaddie_state, match_count, slot);
            match_count++;
        }
    }

    return 0;
}

void squadstidyeventlist_step_98(void) {
    JfgB23AiActor *squaddie = jfgB23CurrentSquaddie();
    JfgB23SquaddieState *squaddie_state = jfgB23CurrentSquaddieState();
    Vec3f saved_pos = {0.0f, 0.0f, 0.0f};
    f32 jitter_radius = 0.0f;
    s16 jitter_angle = 0;
    f32 jitter_y = 0.0f;

    if (((squaddie_state->flags_00.word & JFG_SQUADDIE_FLAG00_TRIGGER_FALL) != 0U) ||
        (squaddie_state->mode_0A == JFG_SQUADDIE_MODE_FALLING)) {
        saved_pos = squaddie->pos;
        jitter_radius = (f32)mathRnd(0, (s32)squaddie->hitbox->radius_xz);
        jitter_angle = (s16)mathRnd(JFG_TRIGGER_ANGLE_MIN, JFG_TRIGGER_ANGLE_MAX);

        squaddie->pos.x += jfgB23SinfAngle(jitter_angle) * jitter_radius;
        if (squaddie_state->mode_0A == JFG_SQUADDIE_MODE_FALLING) {
            jitter_y = 0.0f;
        } else {
            f32 half_height = squaddie->hitbox->half_height_28;
            jitter_y = (f32)mathRnd(0, (s32)(half_height + half_height));
        }
        squaddie->pos.y += jitter_y;
        squaddie->pos.z += Cosf((s32)jitter_angle) * jitter_radius;

        partUpdateTriggers(squaddie, iDeltaTime);
        squaddie->pos = saved_pos;
        return;
    }

    partUpdateTriggers(squaddie, iDeltaTime);
}
