/* Main per-frame AI controller for individual squaddies (damage, sensing, steering, animation, and tilt). */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b26.h"

static void squaddieResolveTarget(JfgB26SquaddieState *squaddie_state) {
    JfgB26Actor *target = jfgB26CurrentTargetObj();

    if (target == NULL) {
        return;
    }

    if (target->obj_type_48 == JFG_B26_OBJ_TYPE_VEHICLE) {
        const JfgB26VehicleState *veh_state = target->state_68;
        JfgB26Actor *driver = veh_state->driver_24;
        const JfgB26PlayerState *driver_state = driver->state_68;

        if (driver_state->has_partner_10D == 0U) {
            jfgB26SetCurrentTargetObj(driver);
            squaddie_state->target_obj_64 = driver;
        }
    } else if (target->obj_type_48 == JFG_B26_OBJ_TYPE_PLAYER) {
        const JfgB26PlayerState *player_state = target->state_68;

        if ((player_state->has_partner_10D != 0U) && (player_state->partner_50C != NULL)) {
            jfgB26SetCurrentTargetObj(player_state->partner_50C);
            squaddie_state->target_obj_64 = player_state->partner_50C;
        }
    }
}

static void squaddieApplyDotAndTrackVis(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    JfgB26SquadronState *squadron_state,
    f32 delta_time_f
) {
    u8 ctr5;
    u8 ctr13;

    squaddie_state->tick_count_4E = (u16)(squaddie_state->tick_count_4E + 1U);
    if (squaddie_state->timer_4A != 0U) {
        squaddie_state->timer_4A = (u8)(squaddie_state->timer_4A - 1U);
    }

    ctr5 = (u8)((squaddie_state->flags_05 >> 1) & 0x07U);
    if (ctr5 != 0U) {
        squaddie_state->flags_05 = (u8)((squaddie_state->flags_05 & 0xF1U) | (((ctr5 - 1U) & 0x07U) << 1));
    }

    ctr13 = (u8)(squaddie_state->flags_13 >> 4);
    if (ctr13 != 0U) {
        squaddie_state->flags_13 = (u8)((squaddie_state->flags_13 & 0x0FU) | ((ctr13 - 1U) << 4));
    }

    if ((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) != 0U) {
        JfgB26Hitbox *hitbox = squaddie->hitbox_4C;

        squaddie->action_state_84 = 1;
        if (hitbox->hp > 0) {
            f32 dot_dmg = (f32)squadron_state->damage_scale_2A * gMod003_squadstidyeventlist_data_49;

            if (dot_dmg < 1.0f) {
                dot_dmg = 1.0f;
            }
            hitbox->hp = (s16)(s32)((f32)hitbox->hp - (dot_dmg * delta_time_f));
            if ((hitbox->hp <= 0) && ((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) == 0U)) {
                hitbox->state_08 = (u8)((hitbox->state_08 & JFG_B26_HITBOX_STATE_MASK) |
                                        JFG_B26_HITBOX_STATE_DYING);
                SquaddiePassesAway(squaddie);
            }
        }
    }

    if (squaddie_state->muzzle_obj_B4 != NULL) {
        objFreeObject(squaddie_state->muzzle_obj_B4);
        squaddie_state->muzzle_obj_B4 = NULL;
    }

    if ((squadron_state->status_30 == JFG_B26_STATUS_COMBAT) &&
        ((squaddie->def_40->flags_14 & JFG_B26_DEF_FLAG14_CHECK_LOS) != 0U) &&
        (squaddie_state->target_obj_64 != NULL)) {
        s16 target_type = squaddie_state->target_obj_64->obj_type_48;

        if ((target_type == JFG_B26_OBJ_TYPE_PLAYER) || (target_type == JFG_B26_OBJ_TYPE_VEHICLE)) {
            CheckLineOfSight(squaddie);
        }
    }

    if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_141) {
        s16 px = (s16)(s32)squaddie->pos.x;
        s16 py = (s16)(s32)squaddie->pos.y;
        s16 pz = (s16)(s32)squaddie->pos.z;

        ReallyAddInterestingEvent(jfgB26EventSourceWithTag(squaddie, 1U), px, py, pz, 1U, 8U, 0U);
        ReallyAddInterestingEvent(squaddie, px, py, pz, 4U, 9U, 0U);
    }

    if (((squadron_state->flags_28 & JFG_B26_SQUAD_FLAG28_VIS_CULL) != 0U) &&
        (squadron_state->door_id_75 == 0U) &&
        ((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) == 0U)) {
        if (jfgB26IsTrackBlockVisible(squaddie->block_2E) != 0) {
            squaddie_state->flags_01 |= JFG_B26_FLAG01_VISIBLE;
            squaddie_state->flags_02 &= (u8)~JFG_B26_FLAG02_OUT_OF_VIEW;
            squaddie_state->vis_timer_58 = JFG_B26_VIS_TIMEOUT_TICKS;
        } else if ((squaddie_state->flags_01 & JFG_B26_FLAG01_VISIBLE) != 0U) {
            squaddie_state->vis_timer_58 = (u16)(squaddie_state->vis_timer_58 - 1U);
            if (squaddie_state->vis_timer_58 == 0U) {
                squaddie_state->flags_02 |= JFG_B26_FLAG02_OUT_OF_VIEW;
            }
        }
    }
}

static void squaddieHandleEventType4(
    JfgB26SquaddieState *squaddie_state,
    JfgB26SquadronState *squadron_state
) {
    if ((squadron_state->status_30 == JFG_B26_STATUS_PATROL) &&
        ((squaddie_state->flags_05 & JFG_B26_FLAG05_HAS_LOS_GOAL) == 0U)) {
        squadron_state->status_30 = JFG_B26_STATUS_COMBAT;
    }
}

static void squaddieProcessSensedEvent(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    JfgB26SquadronState *squadron_state
) {
    JfgB26EventEntry *ev;
    JfgB26Actor *src_actor;
    s32 event_idx;
    u32 retarget_cnt;

    if (squaddie_state->mission_id_1A == JFG_B26_MISSION_7) {
        return;
    }

    ev = squadstidyeventlist_step_61();
    if (ev == NULL) {
        squaddie_state->event_idx_54 = -1;
        return;
    }

    src_actor = jfgB26EventSourceActor(ev->source_word);
    event_idx = jfgB26EventIndex(ev);

    switch (ev->event_type) {
    case 1U:
        if ((src_actor != NULL) &&
            (src_actor->obj_type_48 == JFG_B26_OBJ_TYPE_PLAYER) &&
            (squadron_state->status_30 == JFG_B26_STATUS_PATROL) &&
            ((squadron_state->flags_91 & 1U) != 0U)) {
            squadstidyeventlist_step_99(jfgB26OpaqueToWord(src_actor));
            break;
        }
        if ((squadron_state->status_30 == JFG_B26_STATUS_PATROL) &&
            (squadron_state->mode_32 != JFG_B26_MODE_33) &&
            (squaddie_state->mission_id_1A != JFG_B26_MISSION_15)) {
            s32 skip_retarget = (src_actor != NULL) &&
                                (src_actor->obj_type_48 == JFG_B26_OBJ_TYPE_PLAYER) &&
                                ((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) != 0U) &&
                                ((squaddie_state->flags_05 & JFG_B26_FLAG05_HAS_LOS_GOAL) != 0U);

            if (skip_retarget == 0) {
                if ((s16)event_idx != (s16)squaddie_state->event_idx_54) {
                    retarget_cnt = ((u32)(squaddie_state->flags_08 >> 4) + 1U) & 0x0FU;
                    squaddie_state->flags_08 = (u8)((retarget_cnt << 4) | (squaddie_state->flags_08 & 0x0FU));
                    if (retarget_cnt >= JFG_B26_RETARGET_LIMIT) {
                        ev->event_type = 4U;
                        squaddieHandleEventType4(squaddie_state, squadron_state);
                        break;
                    }
                }
                TryToSetMission(0x0E, (s32)JFG_B26_MISSION_15, 0U, 0U, 0U);
            }
        }
        break;

    case 2U:
    case 8U:
        if (((squadron_state->status_30 == JFG_B26_STATUS_PATROL) ||
             (squadron_state->status_30 == JFG_B26_STATUS_COMBAT)) &&
            ((squadron_state->mode_32 == JFG_B26_MODE_14) ||
             (squadron_state->mode_32 == JFG_B26_MODE_15) ||
             (squadron_state->mode_32 == JFG_B26_MODE_HOLD_9) ||
             (squadron_state->mode_32 == JFG_B26_MODE_10) ||
             (squadron_state->mode_32 == JFG_B26_MODE_11))) {
            if ((s16)event_idx != (s16)squaddie_state->event_idx_54) {
                retarget_cnt = ((u32)(squaddie_state->flags_08 >> 4) + 1U) & 0x0FU;
                squaddie_state->flags_08 = (u8)((retarget_cnt << 4) | (squaddie_state->flags_08 & 0x0FU));
                if (retarget_cnt >= JFG_B26_RETARGET_LIMIT) {
                    ev->event_type = 4U;
                    squaddieHandleEventType4(squaddie_state, squadron_state);
                    break;
                }
            }
            squaddie_state->timer_4A = 0U;
            TryToSetMission(0x0E, (s32)JFG_B26_MISSION_15, 0U, 0U, 0U);
        }
        break;

    case 4U:
        squaddieHandleEventType4(squaddie_state, squadron_state);
        break;

    case 5U:
        squadron_state->status_30 = JFG_B26_STATUS_ALERT_4;
        break;

    case 7U:
        squadron_state->behaviour_33 = JFG_B26_BEHAVIOUR_ALERT;
        squadron_state->timer_2E = 0x32;
        break;

    case 9U:
        squadstidyeventlist_step_53(squaddie);
        squaddie_state->target_obj_64 = src_actor;
        TryToSetMission(0x0E, 0x18, 0U, 0U, 0U);
        break;

    default:
        break;
    }

    squaddie_state->event_idx_54 = (s8)event_idx;
}

static s32 squaddieProcessDetachedParts(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    const JfgB26BaddyData *baddy_data
) {
    u16 detach_mask = squaddie_state->detached_parts_A0;
    u16 hit_mask;
    s32 i;

    if (detach_mask != 0U) {
        for (i = (s32)baddy_data->part_count_29 - 1; i >= 0; i--) {
            const JfgB26BaddyPartDef *part = &baddy_data->parts[i];

            if (((1U << part->bit_idx) & detach_mask) != 0U) {
                JfgB26PartDetachedSetup setup = {0};
                JfgB26Actor *spawned;

                setup.type_id = JFG_B26_SPAWN_PART_DETACH;
                setup.size_flags = 0x14;
                setup.part_param_04 = part->debris_param_04;
                setup.part_param_05 = part->debris_param_05;
                setup.pos_y_f = squaddie->pos.y;
                setup.owner_obj = squaddie;

                spawned = jfgB26ActorFromWordPtr(objSetupObject(jfgB26SetupAsS16(&setup), 1));
                if (spawned != NULL) {
                    spawned->link_3C = 0;
                }
            }
            detach_mask = squaddie_state->detached_parts_A0;
        }
        squaddie_state->disabled_parts_5A |= detach_mask;
        squaddie_state->detached_parts_A0 = 0U;
    }

    hit_mask = squaddie_state->detached_parts_A2;
    if (hit_mask == 0U) {
        return 1;
    }

    if ((jfgB26GetFreeRam() >= JFG_B26_FREE_RAM_DEBRIS_MIN) && (baddy_data->part_count_29 != 0U)) {
        for (i = (s32)baddy_data->part_count_29 - 1; i >= 0; i--) {
            const JfgB26BaddyPartDef *part = &baddy_data->parts[i];

            if (((1U << part->bit_idx) & hit_mask) != 0U) {
                const JfgB26VelData *vel_data;
                f32 speed_scale;

                if (squaddie->inst_list_6C[0]->model_00->blood_type_2F == 0U) {
                    return 0;
                }

                vel_data = squaddie->hitbox_4C->vel_data_3C;
                if (vel_data != NULL) {
                    f32 speed_sq = (vel_data->vel.x * vel_data->vel.x) +
                                   (vel_data->vel.y * vel_data->vel.y) +
                                   (vel_data->vel.z * vel_data->vel.z);

                    speed_scale = 3.0f / sqrtf(speed_sq);
                    if (speed_scale > JFG_B26_DEBRIS_SPEED_CLAMP) {
                        speed_scale = JFG_B26_DEBRIS_SPEED_CLAMP;
                    }
                } else {
                    speed_scale = 3.0f;
                }

                if (part->emit_mode_06 == 0x0EU) {
                    JfgB26DebrisSetup setup = {0};
                    JfgB26Actor *debris;

                    setup.type_id = JFG_B26_SPAWN_DEBRIS;
                    setup.size_flags = 0x14;
                    setup.owner_obj = squaddie;
                    setup.part_param_04 = part->debris_param_04;
                    setup.part_param_05 = part->debris_param_05;
                    setup.part_param_02 = part->debris_slot_02;

                    debris = jfgB26ActorFromWordPtr(objSetupObject(jfgB26SetupAsS16(&setup), 1));
                    if ((debris != NULL) && (vel_data != NULL)) {
                        debris->vel.x = vel_data->vel.x * speed_scale;
                        debris->vel.y = vel_data->vel.y * speed_scale;
                        debris->vel.z = vel_data->vel.z * speed_scale;
                    }
                } else if (vel_data != NULL) {
                    jfgB26EmitModelPart(
                        squaddie,
                        vel_data->vel.x * speed_scale,
                        vel_data->vel.y * speed_scale,
                        vel_data->vel.z * speed_scale,
                        (s32)part->emit_mode_06
                    );
                }

                gMod003_squadstidyeventlist_bss_12 = i;
                gMod003_squadstidyeventlist_bss_13 = mathRnd(2, 4);
                hit_mask = squaddie_state->detached_parts_A2;
            }

            if (jfgB26GetFreeRam() < JFG_B26_FREE_RAM_DEBRIS_MIN) {
                break;
            }
        }
    }

    squaddie_state->disabled_parts_5A |= hit_mask;
    squaddie_state->detached_parts_A2 = 0U;
    return 1;
}

static void squaddiePlayHitOrDeathSfx(
    const JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    s16 baddy_type_idx,
    s32 is_death
) {
    const JfgB26BaddySfxEntry *sfx = &jfgB26BaddySfxTable()[baddy_type_idx];
    u16 base_sfx = (is_death != 0) ? sfx->death_sfx_id : sfx->hit_sfx_id;
    u8 sfx_count = (is_death != 0) ? sfx->death_sfx_count : sfx->hit_sfx_count;

    if (base_sfx == 0U) {
        return;
    }

    if (squaddie_state->snd_handle_BC != 0) {
        amSndStopXYZ(squaddie_state->snd_handle_BC);
    }
    jfgB26PlaySfxXYZ(
        (u16)((mathRnd(0, (s32)sfx_count - 1) + (s32)base_sfx) & 0xFFFF),
        squaddie->pos.x,
        squaddie->pos.y,
        squaddie->pos.z,
        4U,
        &squaddie_state->snd_handle_BC
    );
}

static void squaddieUpdateDyingState(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    const JfgB26SquadronState *squadron_state,
    const JfgB26BaddyData *baddy_data
) {
    TryToUpdateAnim(JFG_B26_ANIM_SLOT_12, 1.0f);

    switch (baddy_data->death_mode_2A) {
    case 0U:
        squadsKillSquaddie(jfgB26ActorToBytes(squaddie));
        break;

    case 1U: {
        f32 drag = gMod003_squadstidyeventlist_data_50;
        const JfgB26PolyBounds *bounds = squaddie->def_40->poly_bounds_50;
        f32 poly_radius = bounds->radius_0C;
        JfgB26TrackIntersect hit_info = {0};

        squaddie->vel.x *= drag;
        squaddie->vel.y -= 1.0f;
        squaddie->vel.z *= drag;
        squaddie->rot.x = (s16)(squaddie->rot.x + squaddie_state->spin_vel_44);
        squaddie->rot.y = (s16)(squaddie->rot.y + squaddie_state->spin_vel_46);
        squaddie->rot.z = (s16)(squaddie->rot.z + squaddie_state->spin_vel_48);
        squaddie->action_state_84 |= 2;

        squadstidyeventlist_step_96(squaddie);
        trackMakePolylist(
            1.0f,
            &squaddie_state->prev_pos_2C,
            &squaddie->pos,
            &poly_radius,
            (s32)0xCE000000U,
            0,
            NULL,
            0,
            0,
            0,
            0,
            0,
            0
        );
        if (trackGetIntersect(
                jfgB26OpaqueToWord(squaddie),
                &squaddie_state->prev_pos_2C,
                &squaddie->pos,
                poly_radius,
                (u16)bounds->flags_10,
                &hit_info
            ) != 0) {
            JfgB26DeathBlastSetup setup = {0};
            JfgB26Actor *blast_obj;

            setup.type_id = (hit_info.hit_y_08 > gMod003_squadstidyeventlist_data_51)
                ? JFG_B26_SPAWN_BLAST_A
                : JFG_B26_SPAWN_BLAST_B;
            setup.size_flags = 0x0E;
            setup.pos_x = (s16)(s32)squaddie->pos.x;
            setup.pos_y = (s16)(s32)squaddie->pos.y;
            setup.pos_z = (s16)(s32)squaddie->pos.z;
            setup.param_0A = 0x0F;
            setup.param_0B = (s8)0x80;

            blast_obj = jfgB26ActorFromWordPtr(objSetupObject(jfgB26SetupAsS16(&setup), 1));
            if (blast_obj != NULL) {
                blast_obj->link_3C = 0;
            }
            explosionAddBlast(
                squaddie->pos.x,
                squaddie->pos.y,
                squaddie->pos.z,
                60.0f,
                80.0f,
                0.5f,
                100.0f,
                0
            );
            squadsKillSquaddie(jfgB26ActorToBytes(squaddie));
            jfgB26PlaySfxXYZ(0x22U, squaddie->pos.x, squaddie->pos.y, squaddie->pos.z, 4U, NULL);
        }
        break;
    }

    case 4U:
        if ((squaddie_state->prev_hp_A6 <= 0) &&
            (squaddie_state->dissolve_timer_55 == 0U) &&
            (jfgB26GetAnimData(squaddie)->anim_id_02 == 0x35U)) {
            squaddie_state->dissolve_timer_55 = 1U;
        }
        if (squaddie_state->dissolve_timer_55 != 0U) {
            s32 step_rate = iDeltaTime * 2;

            if ((0xFF - step_rate) < (s32)squaddie_state->dissolve_timer_55) {
                squadsKillSquaddie(jfgB26ActorToBytes(squaddie));
            } else {
                squaddie_state->dissolve_timer_55 = (u8)((s32)squaddie_state->dissolve_timer_55 + step_rate);
            }
        }
        if ((((squadron_state->hit_react_34 & 3U) != 0U) ||
             ((squaddie_state->flags_00 & JFG_B26_FLAG00_NO_FALL_ROT) != 0U)) &&
            ((squaddie_state->flags_00 & 0x02U) == 0U)) {
            squadstidyeventlist_step_96(squaddie);
        }
        break;

    case 5U:
        if ((s32)squaddie_state->electro_timer_52 < iDeltaTime) {
            squaddie->hitbox_4C->hp = -0x3E8;
            explosionStart(
                2,
                (s16)(s32)squaddie->pos.x,
                (s16)(s32)squaddie->pos.y,
                (s16)(s32)squaddie->pos.z,
                0x64,
                0
            );
        } else {
            squaddie_state->electro_timer_52 = (u8)((s32)squaddie_state->electro_timer_52 - iDeltaTime);
        }
        break;

    default:
        break;
    }

    squadstidyeventlist_step_98();
}

static s32 squaddieProcessDamageAndReaction(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    JfgB26SquadronState *squadron_state,
    const JfgB26BaddyData *baddy_data,
    s16 baddy_type_idx,
    s32 delta_frames
) {
    JfgB26Hitbox *hitbox = squaddie->hitbox_4C;
    s16 prev_hp = squaddie_state->prev_hp_A6;
    s16 cur_hp = hitbox->hp;
    s16 dmg_scale;
    s16 step_hp;
    s16 hi_thresh;
    s16 lo_thresh;
    s32 i;

    if (prev_hp < cur_hp) {
        hitbox->hp = prev_hp;
        cur_hp = hitbox->hp;
        prev_hp = squaddie_state->prev_hp_A6;
    }

    if (cur_hp != prev_hp) {
        squaddie_state->flags_08 = (u8)((squaddie_state->flags_08 & 0x0FU) | 0x50U);

        if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_230) {
            squaddie_state->hit_parts_A4 |= (u16)(1U << hitbox->last_hit_part_31);
        } else {
            for (i = (s32)baddy_data->part_count_29 - 1; i >= 0; i--) {
                const JfgB26BaddyPartDef *part = &baddy_data->parts[i];

                if (hitbox->last_hit_part_31 == part->hit_part_01) {
                    squaddie_state->hit_parts_A4 |= (u16)(1U << part->hit_bit_07);
                    break;
                }
            }
        }

        if (squadron_state->status_30 == JFG_B26_STATUS_PATROL) {
            squadron_state->status_30 = JFG_B26_STATUS_COMBAT;
            squaddie_state->turn_target_10 = 0;
        }

        squaddie_state->prev_hp_A6 = hitbox->hp;
        cur_hp = squaddie_state->prev_hp_A6;

        if (cur_hp <= 0) {
            squaddiePlayHitOrDeathSfx(squaddie, squaddie_state, baddy_type_idx, 1);
            if ((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) != 0U) {
                mainSetTribalStatus((s32)squadron_state->tribal_id_64, 2);
                instShowBearBar();
            }
            if (((squadron_state->flags_28 & JFG_B26_SQUAD_FLAG28_NO_OBJ_FLAG) == 0U) &&
                (squadron_state->squad_type_2C != JFG_B26_SQUAD_TYPE_718)) {
                levelSetObjectFlag((s32)squaddie_state->obj_flag_57);
            }
            cur_hp = squaddie_state->prev_hp_A6;
        } else if ((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) == 0U) {
            squaddiePlayHitOrDeathSfx(squaddie, squaddie_state, baddy_type_idx, 0);
            cur_hp = squaddie_state->prev_hp_A6;
        }

        dmg_scale = squadron_state->damage_scale_2A;
        step_hp = (s16)(dmg_scale >> 3);
        hi_thresh = step_hp;
        if (hi_thresh >= 0xA01) {
            hi_thresh = 0xA00;
        }
        if (hi_thresh < 0x100) {
            hi_thresh = (dmg_scale == 0x100) ? (s16)(-0x8000) : (s16)0x100;
        }

        lo_thresh = (s16)(-step_hp);
        if (lo_thresh < -0xA00) {
            lo_thresh = -0xA00;
        }
        if (lo_thresh >= -0x1FF) {
            lo_thresh = -0x200;
        }

        if ((lo_thresh < cur_hp) && (cur_hp <= hi_thresh) &&
            (((baddy_data->flags_24 & JFG_B26_BADDY_FLAG24_SURVIVE_HIT) != 0U) ||
             (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_274)) &&
            ((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) == 0U)) {
            squaddie_state->prev_hp_A6 = (s16)(hi_thresh + 1);
            hitbox->hp = squaddie_state->prev_hp_A6;
            cur_hp = squaddie_state->prev_hp_A6;
        }

        if (cur_hp <= 0) {
            s32 next_level = 0;

            if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_103) {
                next_level = 0x172;
            } else if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_324) {
                next_level = 0x178;
            }
            if (next_level != 0) {
                squadsChangeLevel(next_level, objTvTimes(0x1E));
                cur_hp = squaddie_state->prev_hp_A6;
            }
        }

        if ((cur_hp <= lo_thresh) && (squadron_state->squad_type_2C != JFG_B26_SQUAD_TYPE_324)) {
            squadstidyeventlist_step_67(squaddie);
            squadsKillSquaddie(jfgB26ActorToBytes(squaddie));
            return 1;
        }

        if (cur_hp <= 0) {
            u32 hit_react = squadron_state->hit_react_34 & 3U;

            squaddie->anim_flags_9F = 3;
            if (((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) == 0U) &&
                ((squaddie_state->flags_08 & JFG_B26_FLAG08_NO_BODY_HIT) == 0U)) {
                SquaddieBodyPartHit(squaddie, 0U);
            }
            if ((squaddie_state->flags_02 & JFG_B26_FLAG02_BUSY) != 0U) {
                squaddie_state->flags_02 &= (u8)~JFG_B26_FLAG02_BUSY;
                squaddie_state->flags_01 |= JFG_B26_FLAG01_NO_GRAVITY;
                squaddie_state->flags_00 |= JFG_B26_FLAG00_NO_FALL_ROT;
            }

            if (hit_react != 0U) {
                s16 knock_yaw = squaddie->rot.x;

                if ((hit_react == 2U) ||
                    ((hit_react == 3U) && ((hitbox->state_08 & JFG_B26_HITBOX_FLAG_NO_FLIP_KNOCK) == 0U))) {
                    knock_yaw = (s16)(knock_yaw - JFG_B26_YAW_HALF_TURN);
                }
                squadstidyeventlist_step_49(knock_yaw, 10.0f);
                squaddie->vel.y += 5.0f;
                squadstidyeventlist_step_48(squaddie);
                squaddie_state->flags_01 |= JFG_B26_FLAG01_NO_GRAVITY;
                squaddie_state->flags_00 |= JFG_B26_FLAG00_NO_FALL_ROT;
            }

            squaddie_state->substate_1B = 0U;
            TryToSetAnim((s32)JFG_B26_ANIM_SLOT_12, 0x21, 0, 0);
            if (squaddie_state->anim_slot_4B == JFG_B26_ANIM_SLOT_13) {
                squaddie_state->anim_slot_4B = JFG_B26_ANIM_SLOT_12;
            }

            switch (baddy_data->death_mode_2A) {
            case 1U:
                squaddie->vel.y += 14.0f;
                if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_336) {
                    squaddie_state->spin_vel_44 = (s16)mathRnd(-0xBB8, 0xBB8);
                    squaddie_state->spin_vel_46 = (s16)mathRnd(-0x15E, 0x15E);
                    squaddie_state->spin_vel_48 = 0;
                } else {
                    squaddie_state->spin_vel_44 = (s16)mathRnd(-0xBB8, 0xBB8);
                    squaddie_state->spin_vel_46 = (s16)mathRnd(-0xBB8, 0xBB8);
                    squaddie_state->spin_vel_48 = (s16)mathRnd(-0xBB8, 0xBB8);
                }
                squaddie->action_state_84 |= 2;
                break;

            case 5U:
                squadsElectrocuteSquaddie(squaddie);
                squaddie_state->electro_timer_52 = (u8)objTvTimes(mathRnd(0x3C, 0x5A));
                break;

            default:
                break;
            }
        } else if ((hi_thresh >= cur_hp) && ((s8)squadstidyeventlist_step_54(0x25, 1) != -1)) {
            squaddie->anim_flags_9F = 3;
            if (((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) == 0U) &&
                ((squaddie_state->flags_08 & JFG_B26_FLAG08_NO_BODY_HIT) == 0U)) {
                SquaddieBodyPartHit(squaddie, 0U);
            }
            if (TryToSetMission(0x0A, (s32)JFG_B26_MISSION_12, 0U, 0U, 0U) != 0) {
                if (delta_frames < 4) {
                    JfgB26HitFxSetup setup = {0};
                    JfgB26Actor *fx_obj;

                    setup.type_id = JFG_B26_SPAWN_HIT_FX;
                    setup.pos_x = (s16)(s32)squaddie->pos.x;
                    setup.pos_y = (s16)(s32)(squaddie->pos.y + 50.0f);
                    setup.pos_z = (s16)(s32)squaddie->pos.z;
                    setup.mode_0B = 0x40;

                    fx_obj = jfgB26ActorFromWordPtr(objSetupObject(jfgB26SetupAsS16(&setup), 1));
                    if (fx_obj != NULL) {
                        fx_obj->link_3C = 0;
                        fx_obj->owner_8C = squaddie;
                    }
                }
                TryToSetAnim((s32)JFG_B26_ANIM_SLOT_13, 0x25, 0, 0);
                squaddie_state->flags_02 |= JFG_B26_FLAG02_HIT_FLASH;
            }
        } else {
            for (i = 0; i < (s32)baddy_data->part_count_29; i++) {
                if (hitbox->last_hit_part_31 == baddy_data->parts[i].hit_part_01) {
                    gMod003_squadstidyeventlist_bss_12 = i;
                    gMod003_squadstidyeventlist_bss_13 = 1;
                    break;
                }
            }
            if (((hitbox->state_08 & JFG_B26_HITBOX_FLAG_NO_ANIM_HIT) != 0U) ||
                ((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) == 0U)) {
                u8 part_id = hitbox->last_hit_part_31;

                if (part_id < 0x0AU) {
                    TryToSetAnim(0x0A, (s32)part_id + 0x16, 0x16, 0);
                }
            }
        }
    }

    if ((squaddie_state->flags_08 & JFG_B26_FLAG08_NO_BODY_HIT) != 0U) {
        squaddie->anim_flags_9F = 2;
    }

    if (squaddie_state->prev_hp_A6 <= 0) {
        squaddieUpdateDyingState(squaddie, squaddie_state, squadron_state, baddy_data);
        return 1;
    }
    return 0;
}

static void squaddieUpdateDefaultAnim(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    const JfgB26SquadronState *squadron_state,
    const JfgB26BaddyData *baddy_data,
    s16 angle_to_target
) {
    f32 anim_rate = 1.0f;
    s32 anim_id;

    if (((squaddie_state->flags_00 & JFG_B26_FLAG00_NO_FALL_ROT) != 0U) &&
        ((baddy_data->flags_24 & JFG_B26_BADDY_FLAG24_NO_FALL_STOP) == 0U)) {
        u32 timer = squaddie_state->flags_13 & 0x0FU;

        if (timer < 0x0AU) {
            squaddie_state->flags_13 = (u8)((squaddie_state->flags_13 & 0xF0U) | ((timer + 1U) & 0x0FU));
        }
    } else {
        squaddie_state->flags_13 &= 0xF0U;
    }

    if ((squaddie_state->flags_02 & JFG_B26_FLAG02_BUSY) != 0U) {
        anim_id = 0x11;
    } else if (((squaddie_state->flags_00 & JFG_B26_FLAG00_NO_FALL_ROT) != 0U) &&
               ((squaddie_state->flags_13 & 0x0FU) == 0x0AU) &&
               ((baddy_data->flags_24 & JFG_B26_BADDY_FLAG24_NO_FALL_STOP) == 0U)) {
        anim_id = 0x14;
    } else if (((squaddie_state->flags_02 & JFG_B26_FLAG02_AIR_LOCK) != 0U) &&
               ((squaddie_state->flags_03 & JFG_B26_FLAG03_ALLOW_AIR_TILT) == 0U)) {
        anim_id = 1;
    } else if ((squaddie_state->flags_03 & JFG_B26_FLAG03_OUTSIDE_REGION) != 0U) {
        anim_id = 0x26;
    } else if (squadron_state->mode_32 == JFG_B26_MODE_10) {
        anim_id = 0x22;
    } else if (squadron_state->mode_32 == JFG_B26_MODE_14) {
        anim_id = 0x28;
    } else if (squadron_state->mode_32 == JFG_B26_MODE_15) {
        anim_id = 0x27;
    } else if (squaddie_state->mission_id_1A == JFG_B26_MISSION_15) {
        anim_id = 3;
    } else if (squadron_state->mode_32 == JFG_B26_MODE_11) {
        anim_id = 0x20;
    } else if (squaddie_state->speed_20 < 1.0f) {
        if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_151) {
            anim_id = 0x0B;
        } else if (((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) != 0U) &&
                   (squadron_state->flags_91 == 2U) &&
                   (CheckLineOfSight(squaddie) != 0)) {
            if (squadron_state->squad_type_2C != JFG_B26_SQUAD_TYPE_112) {
                squadstidyeventlist_step_53(squaddie);
            }
            anim_id = 8;
        } else {
            anim_id = 1;
        }

        if ((squadron_state->status_30 == JFG_B26_STATUS_COMBAT) &&
            ((s8)squadstidyeventlist_step_54(0x2A, 1) != -1) &&
            (squadron_state->mode_32 == JFG_B26_MODE_AMBUSH) &&
            (squaddie_state->mission_id_1A != JFG_B26_MISSION_13)) {
            anim_id = 0x2A;
            squaddie->vel.x = 0.0f;
            squaddie->vel.z = 0.0f;
            squadstidyeventlist_step_48(squaddie);
        }

        if (((squadron_state->flags_28 & JFG_B26_SQUAD_FLAG28_NO_TURN_IDLE) == 0U) &&
            (squaddie_state->target_obj_64 != NULL) &&
            ((squaddie_state->flags_05 & JFG_B26_FLAG05_HAS_LOS_GOAL) != 0U)) {
            s32 should_turn = 0;

            if (squadron_state->mode_32 != JFG_B26_MODE_AMBUSH) {
                if ((baddy_data->flags_24 & JFG_B26_BADDY_FLAG24_TURN_TEST) != 0U) {
                    if ((((squaddie_state->flags_07 & JFG_B26_FLAG07_BIT2) != 0U) &&
                         ((squaddie_state->flags_07 & JFG_B26_FLAG07_BIT4) == 0U) &&
                         ((squaddie_state->flags_07 & JFG_B26_FLAG07_BIT3) == 0U)) ||
                        ((squaddie_state->flags_08 & JFG_B26_FLAG08_TURN_PENDING) != 0U)) {
                        should_turn = 1;
                    }
                } else if ((angle_to_target < -JFG_B26_TURN_DEADBAND) ||
                           (angle_to_target >= (JFG_B26_TURN_DEADBAND + 1))) {
                    should_turn = 1;
                }
            }

            if ((should_turn != 0) &&
                ((jfgB26GetAnimData(squaddie)->flags_04 & JFG_B26_ANIM_FLAG_ROT_LOCKED) != 0U)) {
                s32 turn_anim = (angle_to_target > 0) ? 9 : 0x0A;

                TryToSetAnim(1, turn_anim, 0x0B, 0x0D);
                squaddie_state->flags_08 &= (u8)~JFG_B26_FLAG08_TURN_PENDING;
            }
        }
    } else {
        u8 status = squadron_state->status_30;

        if ((status == JFG_B26_STATUS_COMBAT) ||
            (status == JFG_B26_STATUS_ALERT_4) ||
            ((status == JFG_B26_STATUS_IDLE) &&
             ((squadron_state->flags_28 & JFG_B26_SQUAD_FLAG28_PATROL_MOVE) != 0U))) {
            if (squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_289) {
                anim_id = 0x0B;
            } else if ((s8)squadstidyeventlist_step_54(0x0E, 1) == -1) {
                anim_id = 0x0D;
                anim_rate = squaddie_state->speed_20;
            } else {
                anim_id = 0x0E;
                anim_rate = squaddie_state->speed_20;
            }
        } else if (((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) != 0U) ||
                   (squadron_state->mode_32 == JFG_B26_MODE_FIXED_8)) {
            anim_id = 0x0F;
        } else {
            anim_id = 0x0B;
        }
    }

    UpdateOrSetAnim(0, anim_rate, anim_id);
}

static void squaddieUpdateAnimState(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    const JfgB26SquadronState *squadron_state,
    const JfgB26BaddyData *baddy_data,
    s16 initial_yaw,
    f32 delta_time_f
) {
    s16 angle_to_target = 0;

    if ((squaddie_state->prev_hp_A6 <= 0) || (squaddie_state->mission_id_1A == JFG_B26_MISSION_12)) {
        squaddie_state->turn_target_10 = 0;
    }

    if (squaddie_state->turn_target_10 >= (JFG_B26_TURN_CLAMP_MAX + 1)) {
        squaddie_state->turn_target_10 = JFG_B26_TURN_CLAMP_MAX;
    } else if (squaddie_state->turn_target_10 < -JFG_B26_TURN_CLAMP_MAX) {
        squaddie_state->turn_target_10 = -JFG_B26_TURN_CLAMP_MAX;
    }

    if (squaddie_state->turn_target_10 != squaddie_state->head_yaw_0C) {
        f32 accel = GetSmoothAcceleration(
            (s32)squaddie_state->turn_target_10 - (s32)squaddie_state->head_yaw_0C,
            (2.0f * (f32)squaddie_state->turn_vel_0E) + (f32)squaddie_state->turn_vel_bias_4C,
            (f32)((u32)baddy_data->turn_accel_28 << squaddie_state->turn_shift_09)
        );

        squaddie_state->turn_vel_0E = (s16)(s32)((f32)squaddie_state->turn_vel_0E + accel);
        squaddie_state->head_yaw_0C = (s16)(s32)((f32)squaddie_state->head_yaw_0C +
                                                 ((f32)squaddie_state->turn_vel_0E * delta_time_f * 0.5f));
    }

    if (squaddie_state->target_obj_64 != NULL) {
        s32 aim_yaw = Arctanf(
            squaddie->pos.x - squaddie_state->target_obj_64->pos.x,
            squaddie->pos.z - squaddie_state->target_obj_64->pos.z
        );

        angle_to_target = (s16)mathDiffAngle(squaddie->rot.x, (s16)aim_yaw);
    }

    switch (squaddie_state->anim_slot_4B) {
    case JFG_B26_ANIM_SLOT_DEFAULT:
        squaddieUpdateDefaultAnim(squaddie, squaddie_state, squadron_state, baddy_data, angle_to_target);
        break;

    case JFG_B26_ANIM_SLOT_TURN: {
        f32 turn_rate = (f32)mathDiffAngle(squaddie->rot.x, initial_yaw) *
                        gMod003_squadstidyeventlist_data_53;

        if (turn_rate < 7.0f) {
            turn_rate = 7.0f;
        }
        if ((TryToUpdateAnim(JFG_B26_ANIM_SLOT_TURN, turn_rate) != 0) &&
            (angle_to_target >= -(JFG_B26_TURN_DEADBAND - 1)) &&
            (angle_to_target < JFG_B26_TURN_DEADBAND)) {
            squaddie_state->anim_slot_4B = JFG_B26_ANIM_SLOT_DEFAULT;
            squaddie_state->flags_08 &= (u8)~JFG_B26_FLAG08_TURN_PENDING;
        }
        break;
    }

    case JFG_B26_ANIM_SLOT_5:
        if (TryToUpdateAnim(JFG_B26_ANIM_SLOT_5, 1.0f) != 0) {
            squaddie_state->anim_slot_4B = JFG_B26_ANIM_SLOT_DEFAULT;
        }
        break;

    case JFG_B26_ANIM_SLOT_6:
        if (TryToUpdateAnim(JFG_B26_ANIM_SLOT_6, 1.0f) != 0) {
            squaddie_state->anim_slot_4B = JFG_B26_ANIM_SLOT_DEFAULT;
            if (squaddie_state->mission_id_1A == 5U) {
                ClearMissionFields(
                    1,
                    (s8)mathRnd((s32)squadron_state->rnd_anim_min_60, (s32)squadron_state->rnd_anim_max_61)
                );
                if (((squadron_state->flags_28 & JFG_B26_SQUAD_FLAG28_NO_TURN_IDLE) == 0U) &&
                    (mathRnd(1, 3) == 1) &&
                    ((angle_to_target < -JFG_B26_TURN_DEADBAND) ||
                     (angle_to_target >= (JFG_B26_TURN_DEADBAND + 1)))) {
                    squaddie_state->flags_08 |= JFG_B26_FLAG08_TURN_PENDING;
                }
            }
        }
        break;

    case JFG_B26_ANIM_SLOT_8: {
        f32 spd = (squaddie_state->speed_20 > 1.0f) ? squaddie_state->speed_20 : 1.0f;

        TryToUpdateAnim(JFG_B26_ANIM_SLOT_8, spd);
        break;
    }

    case JFG_B26_ANIM_SLOT_10:
        if (TryToUpdateAnim(JFG_B26_ANIM_SLOT_10, 1.0f) != 0) {
            squaddie_state->anim_slot_4B = JFG_B26_ANIM_SLOT_DEFAULT;
            if (((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) == 0U) &&
                ((baddy_data->flags_24 & 0x20U) != 0U)) {
                ClearMissionFields(1, 0);
                squaddie_state->flags_00 &= (u8)~0x20U;
                squaddie_state->flags_01 |= 1U;
            }
        }
        break;

    case JFG_B26_ANIM_SLOT_11:
        TryToUpdateAnim(
            JFG_B26_ANIM_SLOT_11,
            (f32)mathRnd(0, 0xC8) * gMod003_squadstidyeventlist_data_54
        );
        break;

    case JFG_B26_ANIM_SLOT_13:
        TryToUpdateAnim(JFG_B26_ANIM_SLOT_13, 1.0f);
        break;

    default:
        break;
    }
}

static void squaddieApplyTiltAndPostStep(
    JfgB26Actor *squaddie,
    JfgB26SquaddieState *squaddie_state,
    const JfgB26SquadronState *squadron_state,
    const JfgB26BaddyData *baddy_data,
    f32 prev_vx,
    f32 prev_vz
) {
    Vec3f step_delta;
    s16 saved_roll;
    u32 stuck_active;

    squadstidyeventlist_step_97();
    step_delta = squaddie->pos;
    squadstidyeventlist_step_96(squaddie);
    step_delta.x -= squaddie->pos.x;
    step_delta.y -= squaddie->pos.y;
    step_delta.z -= squaddie->pos.z;

    if (squadsBehaviour == JFG_B26_BEHAVIOUR_MIRROR) {
        f32 hi = gMod003_squadstidyeventlist_data_55;
        f32 lo = gMod003_squadstidyeventlist_data_56;

        if ((step_delta.x < hi) && (lo < step_delta.x) &&
            (step_delta.y < 1.0f) && (step_delta.y > -1.0f) &&
            (step_delta.z < hi) && (lo < step_delta.z)) {
            squaddie_state->stuck_timer_17 = (u8)(squaddie_state->stuck_timer_17 + 1U);
            if (squaddie_state->stuck_timer_17 == 0x32U) {
                squaddie_state->flags_01 |= JFG_B26_FLAG01_STUCK_LATCH;
            }
        } else {
            squaddie_state->stuck_timer_17 = 0U;
        }
    }

    saved_roll = squaddie->rot.z;

    if (((squaddie_state->flags_02 & JFG_B26_FLAG02_AIR_LOCK) == 0U) ||
        ((squaddie_state->flags_03 & JFG_B26_FLAG03_ALLOW_AIR_TILT) != 0U)) {
        if (baddy_data->tilt_mode_2C == 0U) {
            f32 dx = prev_vx - squaddie->vel.x;
            f32 dz = prev_vz - squaddie->vel.z;
            f32 bank_x = dx * dx * baddy_data->tilt_accel_18;
            f32 bank_z = dz * dz * baddy_data->tilt_accel_18;
            f32 max_bank = baddy_data->tilt_max_1C;
            f32 sin_yaw;
            f32 cos_yaw;
            s16 target_pitch;
            s16 target_roll;

            if (prev_vx < squaddie->vel.x) {
                bank_x = -bank_x;
            }
            if (prev_vz < squaddie->vel.z) {
                bank_z = -bank_z;
            }
            if (bank_x > max_bank) {
                bank_x = max_bank;
            } else if (bank_x < -max_bank) {
                bank_x = -max_bank;
            }
            if (bank_z > max_bank) {
                bank_z = max_bank;
            } else if (bank_z < -max_bank) {
                bank_z = -max_bank;
            }

            sin_yaw = Sinf((u32)(s32)squaddie->rot.x);
            cos_yaw = Cosf((s32)squaddie->rot.x);
            target_pitch = (s16)(s32)(((-sin_yaw * bank_x) - (cos_yaw * bank_z)) * baddy_data->tilt_scale_20);
            target_roll = (s16)(s32)(((cos_yaw * bank_x) - (sin_yaw * bank_z)) * baddy_data->tilt_scale_20);

            squaddie->rot.y = (s16)(squaddie->rot.y + (((s32)target_pitch - (s32)squaddie->rot.y) >> 3));
            squaddie->rot.z = (s16)(squaddie->rot.z + (((s32)target_roll - (s32)squaddie->rot.z) >> 3));
        } else if ((baddy_data->tilt_mode_2C == 1U) && (squaddie_state->prev_hp_A6 != 0)) {
            squaddie->rot.y = (s16)(s32)(squaddie_state->speed_20 * baddy_data->tilt_scale_20);
            squaddie->rot.z = 0;
        }
    }

    if ((squaddie_state->flags_03 & JFG_B26_FLAG03_KEEP_ROLL) != 0U) {
        squaddie->rot.z = saved_roll;
    }

    stuck_active = ((squaddie_state->flags_00 & JFG_B26_FLAG00_STUCK) != 0U) ? 1U : 0U;
    if (((stuck_active != 0U) && (squaddie_state->stuck_timer_17 != 0U)) ||
        ((squaddie_state->flags_02 & JFG_B26_FLAG02_FALLING) != 0U)) {
        if (stuck_active != 0U) {
            squaddie_state->stuck_timer_17 = (u8)(squaddie_state->stuck_timer_17 - 1U);
            if (squaddie_state->stuck_timer_17 == 0U) {
                squaddie_state->flags_00 &= (u8)~JFG_B26_FLAG00_STUCK;
            }
        }
        if (baddy_data->tilt_mode_2C != 1U) {
            f32 horiz_spd = sqrtf((squaddie->vel.x * squaddie->vel.x) + (squaddie->vel.z * squaddie->vel.z));

            squaddie->rot.y = (s16)Arctanf(squaddie->vel.y, horiz_spd);
        }
    }

    if ((gMod003_squadstidyeventlist_bss_12 != -1) &&
        ((squaddie_state->flags_00 & JFG_B26_FLAG00_DYING_DOT) == 0U) &&
        ((squaddie_state->flags_08 & JFG_B26_FLAG08_STOP_SPURT) == 0U)) {
        squadstidyeventlist_step_102(gMod003_squadstidyeventlist_bss_12, gMod003_squadstidyeventlist_bss_13);
    }

    if ((squaddie_state->flags_08 & JFG_B26_FLAG08_NO_BODY_HIT) == 0U) {
        u8 spurt_timer = squaddie_state->flags_08 & JFG_B26_FLAG08_STOP_SPURT;

        if (spurt_timer != 0U) {
            squaddie_state->flags_08 = (u8)((squaddie_state->flags_08 & 0xFCU) | ((spurt_timer - 1U) & 0x03U));
        }
    }

    squadstidyeventlist_step_98();

    if ((squadron_state->squad_type_2C == JFG_B26_SQUAD_TYPE_189) && (squaddie_state->held_obj_A8 != NULL)) {
        Vec3f child_pos = {0.0f, 0.0f, 0.0f};

        squadsGetChildPolyPosition(0, &child_pos.x, &child_pos.y, &child_pos.z);
        squaddie_state->held_obj_A8->pos = child_pos;
    }

    if ((squaddie_state->flags_02 & JFG_B26_FLAG02_FIRE_WEAPON) != 0U) {
        squadstidyeventlist_step_65();
        squaddie_state->flags_02 &= (u8)~JFG_B26_FLAG02_FIRE_WEAPON;
    }
}

void SquaddieControl(OpaquePtr squaddie_raw, s32 delta_frames) {
    JfgB26Actor *squaddie = squaddie_raw;
    f32 prev_vx = squaddie->vel.x;
    f32 prev_vz = squaddie->vel.z;
    JfgB26SquaddieState *squaddie_state;
    JfgB26SquadronState *squadron_state;
    const JfgB26BaddyData *baddy_data;
    s16 baddy_type_idx;
    s16 initial_yaw;
    f32 delta_time_f;
    JfgB26Actor *closest_player;
    JfgB26Actor *target_obj;
    Vec3f goal_pos;
    f32 goal_dist_sq;
    s16 desired_yaw;
    s16 steer_yaw;

    if (squadsPrepareToProcessSquaddie(squaddie_raw) == 0) {
        return;
    }

    iDeltaTime = delta_frames;
    delta_time_f = (f32)delta_frames;
    jfgB26SetDeltaTimeF(delta_time_f);
    gMod003_squadstidyeventlist_bss_12 = -1;

    squaddie_state = jfgB26CurrentSquaddieState();
    squadron_state = jfgB26CurrentSquadronState();

    squaddie_state->flags_03 &= (u8)~(JFG_B26_FLAG03_BIT0 | JFG_B26_FLAG03_BIT1);

    if (squadron_state->status_30 == JFG_B26_STATUS_DESPAWN) {
        if ((squaddie_state->flags_01 & 0x08U) == 0U) {
            squadron_state->active_member_count_8C--;
        }
        RemoveSquaddie(jfgB26ActorToBytes(squaddie));
        return;
    }

    initial_yaw = squaddie->rot.x;
    squaddieResolveTarget(squaddie_state);
    squaddieApplyDotAndTrackVis(squaddie, squaddie_state, squadron_state, delta_time_f);
    squaddieProcessSensedEvent(squaddie, squaddie_state, squadron_state);

    SquaddieLightAndAnimate(squaddie);
    baddy_data = jfgB26CurrentBaddyData();
    baddy_type_idx = jfgB26GetBaddyTypeIdx();

    if (squaddieProcessDetachedParts(squaddie, squaddie_state, baddy_data) == 0) {
        return;
    }

    if (squaddieProcessDamageAndReaction(
            squaddie,
            squaddie_state,
            squadron_state,
            baddy_data,
            baddy_type_idx,
            delta_frames
        ) != 0) {
        return;
    }

    closest_player = jfgB26ClosestPlayerObj();
    if ((squadron_state->status_30 == JFG_B26_STATUS_SLEEP) ||
        ((squadron_state->despawn_range_92 != 0U) &&
         ((f32)squadron_state->despawn_range_92 < GetRange2D(
             closest_player->pos.x,
             closest_player->pos.z,
             squaddie->pos.x,
             squaddie->pos.z)))) {
        UpdateOrSetAnim(0, 1.0f, 1);
        return;
    }

    if (squadron_state->behaviour_33 == JFG_B26_BEHAVIOUR_HOLD_POS) {
        jfgB26SetGoalPos(squaddie->pos);
    } else if (squaddie_state->mission_id_1A != JFG_B26_MISSION_NONE) {
        JfgB26MissionPosFn pos_fn = jfgB26GetMissionPosFn(squaddie_state->mission_id_1A);

        if (pos_fn != NULL) {
            f32 *gx = NULL;
            f32 *gy = NULL;
            f32 *gz = NULL;
            BytePtr form_ptr = NULL;
            BytePtr space_ptr = NULL;

            jfgB26GetGoalPosPtrs(&gx, &gy, &gz);
            pos_fn(squaddie, gx, gy, gz);
            jfgB26GetFormationInfoPtrs(&form_ptr, &space_ptr);
            GetFormationInfo(
                jfgB26CurrentSquadronObj(),
                form_ptr,
                space_ptr,
                jfgB26SquadsBehaviourBytePtr()
            );
        } else {
            f32 *gx = NULL;
            f32 *gy = NULL;
            f32 *gz = NULL;

            jfgB26GetGoalPosPtrs(&gx, &gy, &gz);
            squadsGetFormationPosition(
                jfgB26CurrentSquadronObj(),
                (s32)squaddie_state->formation_slot_15,
                gx,
                gy,
                gz
            );
        }
    } else {
        f32 *gx = NULL;
        f32 *gy = NULL;
        f32 *gz = NULL;

        jfgB26GetGoalPosPtrs(&gx, &gy, &gz);
        squadsGetFormationPosition(
            jfgB26CurrentSquadronObj(),
            (s32)squaddie_state->formation_slot_15,
            gx,
            gy,
            gz
        );
    }

    squaddie_state->flags_03 &= (u8)~JFG_B26_FLAG03_OUTSIDE_REGION;
    target_obj = jfgB26CurrentTargetObj();
    if ((squadron_state->mode_32 == JFG_B26_MODE_REGION_LOCK) &&
        (jfgB26IsPointInRegionIdx(
            target_obj->pos.x,
            target_obj->pos.z,
            (s32)squadron_state->region_idx_7A) == 0)) {
        jfgB26SetGoalPos(squaddie->pos);
        squaddie_state->flags_03 |= JFG_B26_FLAG03_OUTSIDE_REGION;
    }

    goal_pos = jfgB26GetGoalPos();
    goal_dist_sq = GetRangeSquared2D(goal_pos.x, goal_pos.z, squaddie->pos.x, squaddie->pos.z);
    gMod003_squadstidyeventlist_bss_24 = goal_dist_sq;

    if ((goal_dist_sq >= JFG_B26_GOAL_TURN_DIST_SQ) ||
        ((squaddie_state->flags_05 & JFG_B26_FLAG05_HAS_LOS_GOAL) != 0U)) {
        desired_yaw = (s16)(Arctanf(goal_pos.x - squaddie->pos.x, goal_pos.z - squaddie->pos.z) -
                            JFG_B26_YAW_HALF_TURN);
    } else {
        desired_yaw = squaddie->rot.x;
    }
    jfgB26SetDesiredYaw(desired_yaw);
    jfgB26SetTargetYaw(desired_yaw);

    if (target_obj != NULL) {
        gMod003_squadstidyeventlist_bss_25 = GetRange2D(
            target_obj->pos.x,
            target_obj->pos.z,
            squaddie->pos.x,
            squaddie->pos.z
        );
    } else {
        gMod003_squadstidyeventlist_bss_25 = 0.0f;
    }

    if (squaddie_state->mission_id_1A == JFG_B26_MISSION_19) {
        s16 mission_yaw = (s16)(squaddie_state->move_yaw_1C - JFG_B26_YAW_HALF_TURN);

        jfgB26SetTargetYaw(mission_yaw);
        squaddie->rot.x = mission_yaw;
    } else {
        squaddie_state->flags_06 &= (u8)~JFG_B26_FLAG06_SKIP_TURN;
        steer_yaw = squadstidyeventlist_step_79(
            goal_dist_sq * gMod003_squadstidyeventlist_data_52,
            goal_pos.x,
            jfgB26F32Bits(goal_pos.z)
        );
        jfgB26SetTargetYaw(steer_yaw);

        if ((squaddie_state->flags_06 & JFG_B26_FLAG06_SKIP_TURN) == 0U) {
            s32 use_los_turn = 0;
            s16 turn_target_yaw = steer_yaw;

            if ((squadron_state->status_30 == JFG_B26_STATUS_COMBAT) &&
                (CheckLineOfSight(squaddie) != 0)) {
                use_los_turn = 1;
            } else if (((squadron_state->mode_32 == JFG_B26_MODE_AMBUSH) &&
                        ((squaddie_state->flags_03 & JFG_B26_FLAG03_TRIBAL) == 0U)) ||
                       ((squaddie_state->mode_0A >= 5U) && (squaddie_state->mode_0A < 8U))) {
                use_los_turn = 1;
            }

            if (use_los_turn != 0) {
                squadstidyeventlist_step_91(
                    squaddie,
                    squaddie_state->target_obj_64,
                    &turn_target_yaw,
                    NULL,
                    NULL,
                    NULL,
                    NULL,
                    NULL
                );
            }
            squaddie_state->turn_target_10 = (s16)mathDiffAngle(squaddie->rot.x, turn_target_yaw);
        }
    }

    gMod003_squadstidyeventlist_bss_24 = sqrtf(gMod003_squadstidyeventlist_bss_24);
    jfgB26InvokeBaddyTick(baddy_type_idx, squaddie);

    if ((squaddie_state->flags_02 & JFG_B26_FLAG02_FALLING) != 0U) {
        squadstidyeventlist_step_69();
        squadstidyeventlist_step_82();
    } else if ((((squaddie_state->flags_00 & JFG_B26_FLAG00_NO_FALL_ROT) != 0U) &&
                (((baddy_data->flags_24 & JFG_B26_BADDY_FLAG24_NO_FALL_STOP) == 0U) ||
                 (squaddie_state->prev_hp_A6 <= 0))) ||
               ((squaddie_state->flags_00 & JFG_B26_FLAG00_STUCK) != 0U)) {
        squadstidyeventlist_step_82();
    } else {
        switch (baddy_data->move_mode_2B) {
        case 0U:
            squadstidyeventlist_step_83();
            break;
        case 1U:
            squadstidyeventlist_step_89();
            break;
        case 4U:
            squadstidyeventlist_step_84();
            break;
        case 5U:
            squadstidyeventlist_step_86();
            break;
        case 6U:
            switch (baddy_type_idx) {
            case 23:
                squadstidyeventlist_step_90();
                break;
            case 38:
                squadstidyeventlist_step_88();
                break;
            case 50:
                squadstidyeventlist_step_85();
                break;
            case 53:
                squadstidyeventlist_step_87();
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
    }

    squaddieUpdateAnimState(squaddie, squaddie_state, squadron_state, baddy_data, initial_yaw, delta_time_f);
    squaddieApplyTiltAndPostStep(squaddie, squaddie_state, squadron_state, baddy_data, prev_vx, prev_vz);
}
