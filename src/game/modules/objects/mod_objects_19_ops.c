/* FatBob boss main AI controller: Galaxian bat coordination, armor phases, and shockwave beams. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b16.h"

static void jfgFatBobInitEncounter(JfgFatBobObj *boss, JfgFatBobObjState *obj_state) {
    s32 obj_idx = 0;
    s32 obj_count = 0;
    s32 squad_count = 0;
    BytePtr *obj_list = objGetObjList(&obj_idx, &obj_count);
    BytePtr *squad_list = squadsGetSquadronList(&squad_count);
    JfgFatBobState *fb_state = jfgFatBobGlobalState();
    JfgFatBobModelPart *parts = boss->hitbox_data->parts;
    s32 part_count;
    s32 idx;

    obj_state->fatbob_state = fb_state;
    fb_state->phase_flags = 1U;
    fb_state->attack_mode = 0U;
    gMod143_fatbobdrawshockwave_bss_11 = 0;
    gMod143_fatbobdrawshockwave_bss_13 = boss->def->sprites[0]->textures[0];

    for (idx = squad_count - 1; idx >= 0; idx--) {
        JfgGalaxianBatObj *bat_obj = jfgFatBobBatObjFromBytePtr(squad_list[idx]);
        JfgGalaxianBatState *bat_state = bat_obj->state;

        if (gMod143_fatbobdrawshockwave_bss_6 != NULL) {
            gMod143_fatbobdrawshockwave_bss_5 = bat_state;
            if (bat_state->squad_id_2C != JFG_FATBOB_SQUAD_SKIP_ID) {
                gMod143_fatbobdrawshockwave_bss_7 = bat_obj;
                bat_state->flags_1A = (u8)((bat_state->flags_1A & 0x0FU) | 0x30U);
                bat_state->phase_01 = 5U;
                bat_state->mode_30 = JFG_BAT_MODE_IDLE;
                break;
            }
        } else {
            gMod143_fatbobdrawshockwave_bss_6 = bat_state;
            if (bat_state->squad_id_2C != JFG_FATBOB_SQUAD_SKIP_ID) {
                gMod143_fatbobdrawshockwave_bss_8 = bat_obj;
                bat_state->flags_1A = (u8)((bat_state->flags_1A & 0x0FU) | 0x30U);
                bat_state->phase_01 = 5U;
                bat_state->mode_30 = JFG_BAT_MODE_IDLE;
            }
        }
    }

    for (idx = obj_idx; idx < obj_count; idx++) {
        JfgFatBobCrateObj *crate = jfgFatBobCrateFromBytePtr(obj_list[idx]);

        if (crate->obj_type == JFG_FATBOB_OBJ_CRATE) {
            if (gMod143_fatbobdrawshockwave_bss_9 != NULL) {
                gMod143_fatbobdrawshockwave_bss_10 = jfgFatBobCrateToOpaque(crate);
                break;
            }
            gMod143_fatbobdrawshockwave_bss_9 = jfgFatBobCrateToOpaque(crate);
        }
    }

    damagecrateChangeHitsmin(JFG_FATBOB_CRATE_HITSMIN);
    gMod143_fatbobdrawshockwave_bss_3 = 0;

    part_count = (s32)boss->hitbox_data->part_count;
    for (idx = part_count - 1; idx >= 0; idx--) {
        parts[idx].flash_timer = 0;
        parts[idx].part_flags |= (u8)JFG_FATBOB_PART_FLAG_HIDDEN;
    }
}

static void jfgFatBobUpdateShockwaveBeams(
    JfgFatBobObj *boss,
    JfgFatBobState *fb_state,
    JfgFatBobPlayerObj *closest_player,
    JfgFatBobCrateObj *crate_a,
    JfgFatBobCrateObj *crate_b
) {
    u8 raw_count = jfgFatBobGetNodeCount(fb_state->attack_mode);
    const s8 *pairs = jfgFatBobGetNodePairs(fb_state->attack_mode);
    s32 half = (s32)raw_count >> 1;
    s32 beam_count = (s32)raw_count;
    f32 exp_x = 0.0f;
    f32 exp_y = 0.0f;
    f32 exp_z = 0.0f;
    s32 idx;

    if (crate_a->destroyed_3A != 0) {
        beam_count -= half;
    }
    if (crate_b->destroyed_3A != 0) {
        pairs += half * 2;
        beam_count -= half;
    }

    for (idx = beam_count - 1; idx >= 0; idx--) {
        fb_state->beam_start_nodes[idx] = pairs[0];
        fb_state->beam_end_nodes[idx] = pairs[1];
        pairs += 2;
    }

    for (idx = beam_count - 1; idx >= 0; idx--) {
        f32 start_x = 0.0f;
        f32 start_y = 0.0f;
        f32 start_z = 0.0f;
        f32 end_x = 0.0f;
        f32 end_y = 0.0f;
        f32 end_z = 0.0f;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 xz_sq;
        f32 dist_3d;
        f32 dist_xz;
        s32 beam_len;
        JfgFatBobBeamObj *beam;
        JfgFatBobBeamSubObj *subobj;
        JfgFatBobBeamSubState *substate;

        fatbobdrawshockwave_step_2(boss, (s16)fb_state->beam_start_nodes[idx], &start_x, &start_y, &start_z);
        fatbobdrawshockwave_step_2(boss, (s16)fb_state->beam_end_nodes[idx], &end_x, &end_y, &end_z);

        if (fb_state->beam_end_nodes[idx] == -8) {
            exp_x = end_x;
            exp_y = end_y;
            exp_z = end_z;
        }

        beam = fb_state->shockwave_beams[idx];
        subobj = beam->state->subobj;
        substate = subobj->state;

        subobj->xfm.pos.x = start_x;
        subobj->xfm.pos.y = start_y;
        subobj->xfm.pos.z = start_z;

        dx = end_x - start_x;
        dy = end_y - start_y;
        dz = end_z - start_z;
        xz_sq = (dx * dx) + (dz * dz);
        dist_3d = sqrtf((dy * dy) + xz_sq);
        dist_xz = sqrtf(xz_sq);

        subobj->xfm.rot_x = (s16)(0x4000 - Arctanf(dz, dx));
        subobj->xfm.rot_y = (s16)(Arctanf(dist_xz, dy) + 0x4000);

        beam_len = (s32)dist_3d;
        substate->length_a = (s16)beam_len;
        substate->length_b = (s16)beam_len;
        subobj->room_id = closest_player->room_id;
        beam->fade_alpha = beam_len;
        beam->xfm.flags_06 &= (s16)~0x0400;
    }

    if (fb_state->attack_mode == 2U) {
        fb_state->shockwave_active = 0U;
        fb_state->phase_flags = (u8)(fb_state->phase_flags + 0x10U);
        explosionStart(0x10, (s16)(s32)exp_x, (s16)(s32)exp_y, (s16)(s32)exp_z, 0x64, 0);
    }
}

static void jfgFatBobReleaseBatOnPartBreak(JfgGalaxianBatState *bat_state) {
    if (bat_state->mode_30 == JFG_BAT_MODE_ACTIVE) {
        bat_state->phase_01 = bat_state->saved_submode_63;
        bat_state->mode_30 = JFG_BAT_MODE_RETREAT;
        bat_state->flags_1A = (u8)((bat_state->flags_1A & 0x0FU) | 0x40U);
    } else {
        bat_state->mode_30 = JFG_BAT_MODE_DESPAWN;
    }
}

void BTSBFatBob(OpaquePtr boss_raw) {
    JfgFatBobObj *boss = boss_raw;
    JfgFatBobObjState *obj_state = boss->state;
    JfgFatBobParentState *parent_state = obj_state->parent_obj->state;
    JfgFatBobPlayerObj *closest_player = jfgFatBobClosestPlayer();
    JfgFatBobState *fb_state = obj_state->fatbob_state;
    JfgFatBobModelPart *parts = boss->hitbox_data->parts;
    JfgFatBobCrateObj *crate_a;
    JfgFatBobCrateObj *crate_b;
    JfgGalaxianBatState *bat_a_state;
    JfgGalaxianBatState *bat_b_state;
    JfgFatBobTrailSample *trail;
    s32 trail_idx;

    if (fb_state == NULL) {
        jfgFatBobInitEncounter(boss, obj_state);
        fb_state = obj_state->fatbob_state;
    }

    crate_a = jfgFatBobCrateFromOpaque(gMod143_fatbobdrawshockwave_bss_9);
    crate_b = jfgFatBobCrateFromOpaque(gMod143_fatbobdrawshockwave_bss_10);
    bat_a_state = jfgFatBobBatStateFromOpaque(gMod143_fatbobdrawshockwave_bss_5);
    bat_b_state = jfgFatBobBatStateFromOpaque(gMod143_fatbobdrawshockwave_bss_6);

    if ((fb_state->phase_flags & 0x0FU) < 3U) {
        boss->hitbox_data->health = parent_state->health_2A;
    }

    if (gMod143_fatbobdrawshockwave_bss_3 == 0) {
        damagecrateRepair(gMod143_fatbobdrawshockwave_bss_9);
        damagecrateRepair(gMod143_fatbobdrawshockwave_bss_10);
    }

    if (fb_state->anim_flash_timer != 0U) {
        fb_state->anim_flash_timer--;
        if (fb_state->anim_flash_timer == 0U) {
            boss->runtime_flags &= ~JFG_FATBOB_RUNTIME_ATTACK_MASK;
        }
    }

    if (fb_state->shockwave_beams[0] != NULL) {
        s32 beam_idx;

        for (beam_idx = 0; beam_idx < JFG_FATBOB_BEAM_COUNT; beam_idx++) {
            JfgFatBobBeamObj *beam = fb_state->shockwave_beams[beam_idx];
            JfgFatBobBeamSubState *substate = beam->state->subobj->state;

            beam->xfm.pos.x = 0.0f;
            beam->xfm.pos.y = -1000.0f;
            beam->xfm.pos.z = 0.0f;
            beam->fade_alpha = 0;
            beam->xfm.flags_06 |= 0x0400;
            substate->length_a = 0;
            substate->length_b = 0;
        }
    }

    if (fb_state->shockwave_active != 0U) {
        jfgFatBobUpdateShockwaveBeams(boss, fb_state, closest_player, crate_a, crate_b);
    }

    if ((bat_a_state->mode_30 != JFG_BAT_MODE_IDLE) && (bat_a_state->mode_30 != JFG_BAT_MODE_DESPAWN)) {
        JfgGalaxianBatObj *bat_a_obj = jfgFatBobBatObjFromOpaque(gMod143_fatbobdrawshockwave_bss_7);
        bat_a_obj->xfm.pos = parts[JFG_FATBOB_PART_UPPER_LEFT].pos;
    }
    if ((bat_b_state->mode_30 != JFG_BAT_MODE_IDLE) && (bat_b_state->mode_30 != JFG_BAT_MODE_DESPAWN)) {
        JfgGalaxianBatObj *bat_b_obj = jfgFatBobBatObjFromOpaque(gMod143_fatbobdrawshockwave_bss_8);
        bat_b_obj->xfm.pos = parts[JFG_FATBOB_PART_UPPER_RIGHT].pos;
    }

    bat_a_state->counter_91 = 3;
    bat_b_state->counter_91 = 3;

    obj_state->target_obj = closest_player;
    obj_state->target_yaw = (s16)(
        Arctanf(
            boss->xfm.pos.x - closest_player->xfm.pos.x,
            boss->xfm.pos.z - closest_player->xfm.pos.z
        ) - boss->xfm.rot_x
    );

    switch (fb_state->phase_flags & 0x0FU) {
    case 1U:
        if (((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_21) == 0U) &&
            (parts[JFG_FATBOB_PART_UPPER_LEFT].damage >= JFG_FATBOB_PART_DAMAGE_LIMIT)) {
            obj_state->hit_flags_A0 |= JFG_FATBOB_FLAG_PART_21;
            parts[JFG_FATBOB_PART_UPPER_LEFT].part_flags |= (u8)JFG_FATBOB_PART_FLAG_BROKEN;
            jfgFatBobEnsureNotTargetted(boss);
            jfgFatBobReleaseBatOnPartBreak(bat_a_state);
        }
        if (((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_22) == 0U) &&
            (parts[JFG_FATBOB_PART_UPPER_RIGHT].damage >= JFG_FATBOB_PART_DAMAGE_LIMIT)) {
            obj_state->hit_flags_A0 |= JFG_FATBOB_FLAG_PART_22;
            parts[JFG_FATBOB_PART_UPPER_RIGHT].part_flags |= (u8)JFG_FATBOB_PART_FLAG_BROKEN;
            jfgFatBobEnsureNotTargetted(boss);
            jfgFatBobReleaseBatOnPartBreak(bat_b_state);
        }
        break;

    case 2U:
        if (((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_20) == 0U) &&
            (parts[JFG_FATBOB_PART_LOWER_LEFT].damage >= JFG_FATBOB_PART_DAMAGE_LIMIT)) {
            obj_state->hit_flags_A0 |= JFG_FATBOB_FLAG_PART_20;
            parts[JFG_FATBOB_PART_LOWER_LEFT].part_flags |= (u8)JFG_FATBOB_PART_FLAG_BROKEN;
            jfgFatBobEnsureNotTargetted(boss);
        }
        if (((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_18) == 0U) &&
            (parts[JFG_FATBOB_PART_LOWER_RIGHT].damage >= JFG_FATBOB_PART_DAMAGE_LIMIT)) {
            obj_state->hit_flags_A0 |= JFG_FATBOB_FLAG_PART_18;
            parts[JFG_FATBOB_PART_LOWER_RIGHT].part_flags |= (u8)JFG_FATBOB_PART_FLAG_BROKEN;
            jfgFatBobEnsureNotTargetted(boss);
        }
        break;

    case 3U:
    default:
        break;
    }

    if (((boss->runtime_flags & JFG_FATBOB_RUNTIME_BIT_18) != 0) &&
        ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_18) != 0U)) {
        boss->runtime_flags &= ~JFG_FATBOB_RUNTIME_BIT_18;
    }
    if (((boss->runtime_flags & JFG_FATBOB_RUNTIME_BIT_20) != 0) &&
        ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_20) != 0U)) {
        boss->runtime_flags &= ~JFG_FATBOB_RUNTIME_BIT_20;
    }
    if (((boss->runtime_flags & JFG_FATBOB_RUNTIME_BIT_21) != 0) &&
        ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_21) != 0U)) {
        boss->runtime_flags &= ~JFG_FATBOB_RUNTIME_BIT_21;
    }
    if (((boss->runtime_flags & JFG_FATBOB_RUNTIME_BIT_22) != 0) &&
        ((obj_state->parts_broken_flags & JFG_FATBOB_FLAG_PART_22) != 0U)) {
        boss->runtime_flags &= ~JFG_FATBOB_RUNTIME_BIT_22;
    }

    trail = jfgFatBobTrailArray();
    trail_idx = gMod143_fatbobdrawshockwave_bss_2;
    trail[trail_idx].pos = closest_player->hitbox_data->pos_0C;
    trail[trail_idx].dt = (s8)iDeltaTime;
    trail_idx++;
    if (trail_idx >= JFG_FATBOB_TRAIL_LEN) {
        trail_idx = 0;
    }
    gMod143_fatbobdrawshockwave_bss_2 = trail_idx;

    if ((parent_state->mode_30 == 3U) && (obj_state->busy_4A == 0U) && (obj_state->action_1A != 5U)) {
        if ((CheckLineOfSight(boss) != 0) && (TryToSetMission(0x10, 5, 0U, 0U, 0U) != 0)) {
            u8 phase = fb_state->phase_flags;
            s32 anim_id;

            if ((phase == 4U) || ((phase == 3U) && (crate_a->destroyed_3A != 0) && (crate_b->destroyed_3A != 0))) {
                phase = (u8)(phase + 0x10U);
                fb_state->phase_flags = phase;
            }

            if (phase == 1U) {
                anim_id = 5;
            } else if (phase == 2U) {
                anim_id = 6;
            } else if (phase == 3U) {
                anim_id = 7;
            } else {
                anim_id = 0x22;
            }
            UpdateOrSetAnim(6, 1.0f, anim_id);
        }
    }
}
