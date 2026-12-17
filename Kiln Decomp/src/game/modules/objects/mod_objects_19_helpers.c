/* FatBob boss phase transitions and Galaxian bat movement/sound handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b16.h"

static void jfgFatBobTriggerArmAttack(
    JfgFatBobObj *boss,
    JfgFatBobObjState *obj_state,
    JfgFatBobModelPart *parts,
    s32 runtime_bit,
    s32 part_index,
    u16 phase_part_bit
) {
    boss->runtime_flags |= runtime_bit;
    parts[part_index].part_flags &= (u8)~JFG_FATBOB_PART_FLAG_HIDDEN;
    parts[part_index].flash_timer = 0x64;
    obj_state->phase_part_flags_A4 |= phase_part_bit;
}

static void jfgFatBobClearArmAttack(JfgFatBobModelPart *parts, s32 part_index) {
    parts[part_index].part_flags |= (u8)JFG_FATBOB_PART_FLAG_HIDDEN;
    parts[part_index].flash_timer = 0;
}

static void jfgFatBobSpawnBurstAtPoly(s32 poly_id, f32 boss_y) {
    JfgFatBobBurstSetup burst_setup;
    JfgFatBobSpawnedObj *spawned;
    f32 poly_x = 0.0f;
    f32 poly_y = 0.0f;
    f32 poly_z = 0.0f;

    squadsGetChildPolyPosition(poly_id, &poly_x, &poly_y, &poly_z);
    burst_setup.type_id = JFG_FATBOB_OBJ_BURST;
    burst_setup.size_flags = 0x0AU;
    burst_setup.reserved_03 = 0U;
    burst_setup.pos_x = (s16)(s32)poly_x;
    burst_setup.pos_y = (s16)(s32)boss_y;
    burst_setup.pos_z = (s16)(s32)poly_z;

    spawned = jfgFatBobSetupSpawnedObj(&burst_setup);
    if (spawned != NULL) {
        spawned->parent_def = NULL;
    }
}

void FatBobPhaseChange(OpaquePtr boss_raw, s32 event_id) {
    JfgFatBobObj *boss = boss_raw;
    JfgFatBobObjState *obj_state = boss->state;
    JfgFatBobState *fb_state = obj_state->fatbob_state;
    JfgFatBobPlayerObj *closest_player = jfgFatBobClosestPlayer();
    JfgFatBobModelPart *parts = boss->hitbox_data->parts;

    switch (event_id) {
    case JFG_FATBOB_EVT_AIM_PLASMA:
        if (gMod143_fatbobdrawshockwave_bss_12 != 0) {
            if ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_20) != 0U) {
                gMod143_fatbobdrawshockwave_bss_12 = 0;
            }
        } else if ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_18) != 0U) {
            gMod143_fatbobdrawshockwave_bss_12 = 1;
        }

        if (gMod143_fatbobdrawshockwave_bss_12 != 0) {
            jfgFatBobTriggerArmAttack(
                boss,
                obj_state,
                parts,
                JFG_FATBOB_RUNTIME_BIT_20,
                JFG_FATBOB_PART_LOWER_LEFT,
                0x20U
            );
        } else {
            jfgFatBobTriggerArmAttack(
                boss,
                obj_state,
                parts,
                JFG_FATBOB_RUNTIME_BIT_18,
                JFG_FATBOB_PART_LOWER_RIGHT,
                0x10U
            );
        }
        objSetFlashPartColour(0xFFU, 0xFFU, 0xFFU, 1U);
        break;

    case JFG_FATBOB_EVT_FIRE_PLASMA:
    {
        JfgFatBobFireballSetup fb_setup;
        JfgFatBobSpawnedObj *spawned;
        f32 fire_x;
        f32 fire_y;
        f32 fire_z;

        fb_state->phase_flags = (u8)(fb_state->phase_flags + 0x10U);
        boss->runtime_flags = 0;

        if (gMod143_fatbobdrawshockwave_bss_12 != 0) {
            if ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_20) != 0U) {
                break;
            }
            jfgFatBobClearArmAttack(parts, JFG_FATBOB_PART_LOWER_LEFT);
            fire_x = parts[JFG_FATBOB_PART_LOWER_LEFT].pos.x;
            fire_y = parts[JFG_FATBOB_PART_LOWER_LEFT].pos.y;
            fire_z = parts[JFG_FATBOB_PART_LOWER_LEFT].pos.z;
        } else {
            if ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_18) != 0U) {
                break;
            }
            jfgFatBobClearArmAttack(parts, JFG_FATBOB_PART_LOWER_RIGHT);
            fire_x = parts[JFG_FATBOB_PART_LOWER_RIGHT].pos.x;
            fire_y = parts[JFG_FATBOB_PART_LOWER_RIGHT].pos.y;
            fire_z = parts[JFG_FATBOB_PART_LOWER_RIGHT].pos.z;
        }

        fb_setup.type_id = JFG_FATBOB_OBJ_FIREBALL;
        fb_setup.size_flags = 0x18U;
        fb_setup.param_03 = 0;
        fb_setup.pos_x = (s16)(s32)fire_x;
        fb_setup.pos_y = (s16)(s32)fire_y;
        fb_setup.pos_z = (s16)(s32)fire_z;
        fb_setup.param_0A = 0;
        fb_setup.param_0B = 0x64;
        fb_setup.vel_x = (s16)(s32)((closest_player->xfm.pos.x - fire_x) / 10.0f);
        fb_setup.vel_y = (s16)(s32)((closest_player->xfm.pos.y - fire_y) / 10.0f);
        fb_setup.vel_z = (s16)(s32)((closest_player->xfm.pos.z - fire_z) / 10.0f);
        fb_setup.reserved_12[0] = 0U;
        fb_setup.reserved_12[1] = 0U;
        fb_setup.owner = boss;

        jfgFatBobPlaySndXYZ(
            JFG_FATBOB_SFX_FIREBALL,
            (f32)fb_setup.pos_x,
            (f32)fb_setup.pos_y,
            (f32)fb_setup.pos_z,
            4U,
            NULL
        );

        spawned = jfgFatBobSetupSpawnedObj(&fb_setup);
        if (spawned != NULL) {
            spawned->parent_def = NULL;
        }
        break;
    }

    case JFG_FATBOB_EVT_PREP_BAT_RETREAT:
        if (gMod143_fatbobdrawshockwave_bss_12 != 0) {
            if ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_21) != 0U) {
                gMod143_fatbobdrawshockwave_bss_12 = 0;
            }
        } else if ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_22) != 0U) {
            gMod143_fatbobdrawshockwave_bss_12 = 1;
        }

        if (gMod143_fatbobdrawshockwave_bss_12 != 0) {
            jfgFatBobTriggerArmAttack(
                boss,
                obj_state,
                parts,
                JFG_FATBOB_RUNTIME_BIT_21,
                JFG_FATBOB_PART_UPPER_LEFT,
                2U
            );
        } else {
            jfgFatBobTriggerArmAttack(
                boss,
                obj_state,
                parts,
                JFG_FATBOB_RUNTIME_BIT_22,
                JFG_FATBOB_PART_UPPER_RIGHT,
                4U
            );
        }
        objSetFlashPartColour(0xFFU, 0xFFU, 0xFFU, 1U);
        gMod143_fatbobdrawshockwave_bss_11 = 1;
        break;

    case JFG_FATBOB_EVT_RELEASE_BATS:
    {
        JfgGalaxianBatState *bat_state;

        gMod143_fatbobdrawshockwave_bss_11 = 0;
        if (gMod143_fatbobdrawshockwave_bss_12 != 0) {
            bat_state = jfgFatBobBatStateFromOpaque(gMod143_fatbobdrawshockwave_bss_5);
        } else {
            bat_state = jfgFatBobBatStateFromOpaque(gMod143_fatbobdrawshockwave_bss_6);
        }

        if (bat_state->mode_30 != JFG_BAT_MODE_DESPAWN) {
            bat_state->mode_30 = 0U;
            bat_state->saved_submode_63 = 0U;
            bat_state->flags_00 = 0U;
            bat_state->counter_91 = 3;
        }
        break;
    }

    case JFG_FATBOB_EVT_END_BAT_PHASE:
        boss->runtime_flags = 0;
        jfgFatBobClearArmAttack(parts, JFG_FATBOB_PART_UPPER_LEFT);
        jfgFatBobClearArmAttack(parts, JFG_FATBOB_PART_UPPER_RIGHT);
        fb_state->phase_flags = (u8)(fb_state->phase_flags + 0x10U);
        break;

    case JFG_FATBOB_EVT_ARMOR_BREAK:
    {
        JfgFatBobCrateObj *crate_a;
        JfgFatBobCrateObj *crate_b;

        if ((parts[JFG_FATBOB_PART_CORE].part_flags & JFG_FATBOB_PART_FLAG_HIDDEN) != 0U) {
            s32 part_count = (s32)boss->hitbox_data->part_count;
            s32 idx;

            for (idx = part_count - 1; idx >= 0; idx--) {
                if ((parts[idx].part_flags & JFG_FATBOB_PART_FLAG_BROKEN) == 0U) {
                    parts[idx].flash_timer = 0x64;
                    parts[idx].part_flags &= (u8)~JFG_FATBOB_PART_FLAG_HIDDEN;
                }
            }
            obj_state->phase_part_flags_A4 = 0xFFFFU;
            objSetFlashPartColour(0xFFU, 0xFFU, 0xFFU, 0x0BU);
        }

        damagecrateChangeHitsmin(JFG_FATBOB_CRATE_HITSMIN);
        gMod143_fatbobdrawshockwave_bss_3 = 1;

        crate_a = jfgFatBobCrateFromOpaque(gMod143_fatbobdrawshockwave_bss_9);
        crate_b = jfgFatBobCrateFromOpaque(gMod143_fatbobdrawshockwave_bss_10);
        if ((crate_a->destroyed_3A != 0) && (crate_b->destroyed_3A != 0)) {
            ClearMissionFields(1, 0);
            obj_state->obj_flag_4B = 0;
            fb_state->phase_flags = (u8)(fb_state->phase_flags + 0x10U);
        } else {
            fb_state->shockwave_active = 1U;
            fb_state->attack_mode = 0U;
        }
        break;
    }

    case JFG_FATBOB_EVT_MODE_BEAM_1:
        fb_state->attack_mode = 1U;
        break;

    case JFG_FATBOB_EVT_MODE_BEAM_2:
        fb_state->attack_mode = 2U;
        break;

    case JFG_FATBOB_EVT_NOOP:
        break;

    case JFG_FATBOB_EVT_SHOCKWAVE_BURST:
    {
        JfgFatBobCrateObj *crate_a;
        JfgFatBobCrateObj *crate_b;

        jfgFatBobSpawnBurstAtPoly(0x0E, boss->xfm.pos.y);
        jfgFatBobSpawnBurstAtPoly(0x0C, boss->xfm.pos.y);
        amSndPlay(JFG_FATBOB_SFX_BURST, NULL);

        boss->runtime_flags |= JFG_FATBOB_RUNTIME_ATTACK_MASK;
        fb_state->anim_flash_timer = 2U;
        fb_state->phase_flags &= 0x0FU;
        gMod143_fatbobdrawshockwave_bss_12 ^= 1;

        switch (fb_state->phase_flags) {
        case 1U:
            if ((obj_state->parts_broken_flags & 6U) == 6U) {
                fb_state->phase_flags = 2U;
            }
            break;

        case 2U:
            if ((obj_state->parts_broken_flags & 0x18U) == 0x18U) {
                JfgFatBobBeamSetup beam_setup;
                s32 beam_idx;

                fb_state->phase_flags = 3U;
                beam_setup.type_id = JFG_FATBOB_OBJ_SHOCKWAVE_BEAM;
                beam_setup.size_flags = 0x18U;
                beam_setup.reserved_03 = 0U;
                beam_setup.pos_x = 0;
                beam_setup.pos_y = 0;
                beam_setup.pos_z = 0;
                beam_setup.rot_x = 0;
                beam_setup.rot_y = 0;
                beam_setup.rot_z = 0;
                beam_setup.param_10 = 0x28;
                beam_setup.param_11 = 2;
                beam_setup.reserved_12[0] = 0U;
                beam_setup.reserved_12[1] = 0U;
                beam_setup.owner = boss;

                for (beam_idx = JFG_FATBOB_BEAM_COUNT - 1; beam_idx >= 0; beam_idx--) {
                    JfgFatBobBeamObj *beam = jfgFatBobSetupBeamObj(&beam_setup);
                    fb_state->shockwave_beams[beam_idx] = beam;
                    beam->fade_alpha = 0x64;
                }
            }
            break;

        case 3U:
            crate_a = jfgFatBobCrateFromOpaque(gMod143_fatbobdrawshockwave_bss_9);
            crate_b = jfgFatBobCrateFromOpaque(gMod143_fatbobdrawshockwave_bss_10);
            if ((crate_a->destroyed_3A != 0) && (crate_b->destroyed_3A != 0)) {
                fb_state->phase_flags = 4U;
            }
            break;

        default:
            break;
        }
        break;
    }

    default:
        break;
    }
}

s32 GalaxianBatsMover(OpaquePtr bat_raw) {
    JfgGalaxianBatObj *bat = bat_raw;
    JfgGalaxianBatState *bat_state = bat->state;
    JfgFatBobObj *target_obj = bat_state->target_obj;
    u16 next_timer;

    if (gMod143_fatbobdrawshockwave_bss_11 != 0) {
        bat->hitbox_data->health = JFG_BAT_KILL_HEALTH;
    }

    next_timer = (u16)(bat_state->timer_A8 + (u16)iDeltaTime);
    bat_state->timer_A8 = next_timer;
    if (next_timer >= JFG_BAT_MAX_FLIGHT_TICKS) {
        bat_state->expired_AA = 1U;
    }

    if ((bat_state->dead_18 != 0U) || (bat_state->expired_AA != 0U)) {
        bat->hitbox_data->health = JFG_BAT_KILL_HEALTH;
        return 0;
    }

    bat_state->target_pos = target_obj->hitbox_data->pos_18;
    return 0;
}

void GalaxianBatsSoundsHandler(OpaquePtr squad_raw) {
    JfgGalaxianBatSquadObj *squad = squad_raw;
    JfgGalaxianBatObj *head;
    JfgGalaxianBatObj *cur;
    JfgGalaxianBatObj *picked;
    s32 selected_idx;
    s32 idx;

    if ((squad->sound_handle != 0) || (mathRnd(0, 100) < 96)) {
        return;
    }

    head = squad->head_obj;
    selected_idx = mathRnd(0, (s32)squad->member_count);
    picked = head;
    cur = head;
    idx = 0;

    while (cur != NULL) {
        if (idx == selected_idx) {
            picked = cur;
        }
        idx++;
        cur = cur->state->next_in_squad;
    }

    if ((picked != NULL) && (picked->state->health_A6 > 0)) {
        jfgFatBobPlaySndXYZ(
            JFG_BAT_SFX_CHIRP,
            picked->xfm.pos.x,
            picked->xfm.pos.y,
            picked->xfm.pos.z,
            JFG_BAT_SFX_PRIORITY,
            &squad->sound_handle
        );
    }
}
