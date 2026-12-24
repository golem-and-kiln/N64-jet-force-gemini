/* Squaddie status effects (fire, electrocution), line-of-sight refresh, baddy data lookup, and squadron registration. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b22.h"

void squadstidyeventlist_step_92(void) {
    JfgSquaddieState *squaddie_state = jfgActiveSquaddieState();
    JfgSquadActorObj *prev_target = squaddie_state->target_obj_64;

    if ((squaddie_state->flags_04 & 1U) == 0U) {
        squaddie_state->target_obj_64 = jfgActivePlayerObj();
        CheckLineOfSight(jfgActiveSquaddieObj());
        squaddie_state = jfgActiveSquaddieState();
        if (squaddie_state->target_obj_64 == NULL) {
            squaddie_state->target_obj_64 = prev_target;
        }
    }
}

void SetSquaddieOnFire(OpaquePtr squaddie_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    JfgSquadronState *squadron_state = NULL;
    Wave7ModsAiJfgBaddyData *baddy_data = NULL;
    JfgSquaddieState *squaddie_state = NULL;

    if (squadsPrepareToProcessSquaddie(squaddie) == 0) {
        return;
    }

    squadron_state = jfgActiveSquadronState();
    if (squadron_state->baddy_type_2C == JFG_SQUAD_TYPE_FLOPSY_DOG) {
        return;
    }

    baddy_data = jfgActiveBaddyData();
    if ((baddy_data->baddy_class == JFG_BADDY_CLASS_INSTAKILL_FIRE) ||
        ((baddy_data->flags_24 & JFG_BADDY_FLAG24_INSTAKILL_FIRE) != 0U)) {
        Wave7ModsAiJfgSquaddieHitbox *hitbox = squaddie->hitbox_4C;

        hitbox->hit_status = (u8)((hitbox->hit_status & 0xF0U) | JFG_HITBOX_STATUS_FIRE_DEATH);
        SquaddiePassesAway(squaddie);
    } else {
        squaddie_state = jfgActiveSquaddieState();
        if (((squaddie_state->flags_03 & JFG_SQUADDIE_FLAG03_IS_TRIBAL) == 0U) &&
            ((squaddie_state->flags_00 & JFG_SQUADDIE_FLAG00_ON_FIRE) == 0U)) {
            u16 scream_sfx = 0U;

            if (squaddie_state->snd_handle_BC != 0) {
                amSndStopXYZ(squaddie_state->snd_handle_BC);
            }
            scream_sfx = (u16)(mathRnd(0, 1) + JFG_SFX_FIRE_SCREAM_BASE);
            jfgPlaySfxXYZ(
                scream_sfx,
                squaddie->pos.x,
                squaddie->pos.y,
                squaddie->pos.z,
                JFG_SFX_PRIORITY_DEFAULT,
                &squaddie_state->snd_handle_BC
            );
        }

        squadstidyeventlist_step_53(squaddie);
        TryToSetAnim(8, 0xF, 0xD, 0);
        TryToSetMission(9, 0xB, 0U, 0U, 0U);
    }

    squaddie_state = jfgActiveSquaddieState();
    squaddie_state->flags_00 |= JFG_SQUADDIE_FLAG00_ON_FIRE;
    squaddie_state->flags_06 &= (u8)~JFG_SQUADDIE_FLAG06_FIRE_CLEAR;
    squaddie_state->target_pos_38.y = 0.0f;
}

void squadsElectrocuteSquaddie(OpaquePtr squaddie_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    JfgSquaddieState *squaddie_state = NULL;
    JfgSquadronState *squadron_state = NULL;
    JfgElectroSetup fx_setup;
    JfgSquadActorObj *fx_obj = NULL;
    u8 duration_ticks = 0U;

    if (squadsPrepareToProcessSquaddie(squaddie) == 0) {
        return;
    }

    squaddie_state = jfgActiveSquaddieState();
    squadron_state = jfgActiveSquadronState();
    if (((squaddie_state->flags_08 & JFG_SQUADDIE_FLAG08_ELECTRO_LOCKED) != 0U) ||
        (squadron_state->baddy_type_2C == JFG_SQUAD_TYPE_REFRACT)) {
        return;
    }

    duration_ticks = (u8)(objTvTimes(mathRnd(0x78, 0x8C)) & 0xFF);
    if (TryToSetMission(0x12, 0x19, duration_ticks, 0U, 0U) != 0) {
        TryToSetAnim(0xB, 0x15, 0, 0);
    }

    squaddie_state = jfgActiveSquaddieState();
    squaddie_state->flags_08 |= JFG_SQUADDIE_FLAG08_ELECTRO_LOCKED;
    squaddie_state->flags_08 |= JFG_SQUADDIE_FLAG08_ELECTROCUTING;

    memset(&fx_setup, 0, sizeof(fx_setup));
    fx_setup.type_id = JFG_OBJ_TYPE_ELECTRO_FX;
    fx_setup.size_flags = JFG_ELECTRO_SETUP_SIZE_FLAGS;
    fx_setup.reserved_03 = 0;
    fx_setup.pos_x = (s16)(s32)squaddie->pos.x;
    fx_setup.pos_y = (s16)(s32)squaddie->pos.y;
    fx_setup.pos_z = (s16)(s32)squaddie->pos.z;
    fx_setup.owner = squaddie;

    fx_obj = jfgSpawnObject(&fx_setup);
    squaddie_state->electro_obj_C8 = fx_obj;
    if (fx_obj != NULL) {
        fx_obj->def_3C = NULL;
    }
}

s32 GetBaddyData(OpaquePtr squaddie_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    JfgSquaddieState *squaddie_state = squaddie->state_68;
    JfgSquadronObj *squadron = squaddie_state->owner_obj_24;
    s16 baddy_idx = -1;

    if ((squaddie->obj_type != JFG_OBJ_TYPE_SQUADDIE) || (squadron == NULL)) {
        return 0;
    }

    baddy_idx = (s16)BaddyTypeToIndex((s32)squadron->state_68->baddy_type_2C);
    jfgSetBaddyTypeIdx(baddy_idx);
    if (baddy_idx != -1) {
        gMod003_squadstidyeventlist_bss_21 = &jfgGetBaddyDataTable()[baddy_idx];
    } else {
        gMod003_squadstidyeventlist_bss_21 = NULL;
    }

    return jfgBaddyDataToWord(jfgActiveBaddyData());
}

void squadstidyeventlist_step_93(OpaquePtr squadron_raw) {
    JfgSquadActorObj *squaddie = jfgActiveSquaddieObj();
    JfgSquaddieState *squaddie_state = jfgActiveSquaddieState();
    JfgSquadronObj *squadron = squadron_raw;
    JfgSquadronState *squadron_state = jfgActiveSquadronState();
    Wave7ModsAiJfgBaddyData *baddy_data = NULL;
    Wave7ModsAiJfgSquaddieDef *squaddie_def = NULL;
    s32 is_tribal = 0;
    s32 slot_num = 0;
    u8 spawn_mode = 0U;

    if ((squaddie_state->flags_00 & JFG_SQUADDIE_FLAG00_INITIALIZED) != 0U) {
        return;
    }

    squaddie_state->field_54 = -1;
    squaddie_state->home_pos_68 = squaddie->pos;
    squaddie_state->yaw_9C = squaddie->rot.x;
    squaddie_state->prev_pos_2C = squaddie->pos;

    is_tribal = squadsIsTribal((s32)(s16)squadron_state->baddy_type_2C);
    squaddie_state->flags_03 = (u8)((squaddie_state->flags_03 & (u8)~JFG_SQUADDIE_FLAG03_IS_TRIBAL) |
                                    (((u32)is_tribal << 3) & JFG_SQUADDIE_FLAG03_IS_TRIBAL));

    if (squadron == NULL) {
        return;
    }

    squaddie_state->slot_A8.held_obj = NULL;
    if (squadron_state->baddy_type_2C == JFG_SQUAD_TYPE_REFRACT) {
        refractInit();
        squadron_state = jfgActiveSquadronState();
    }

    if (squadron_state->member_head_58 != NULL) {
        JfgSquaddieState *tail_state = squadron_state->member_head_58->state_68;

        slot_num = 1;
        for (;;) {
            if ((s32)tail_state->formation_slot_15 >= slot_num) {
                slot_num = (s32)tail_state->formation_slot_15 + 1;
            }
            if (tail_state->next_member_28 == NULL) {
                break;
            }
            tail_state = tail_state->next_member_28->state_68;
        }
        tail_state->next_member_28 = squaddie;
        squaddie_state->next_member_28 = NULL;
    } else {
        squadron_state->member_head_58 = squaddie;
    }

    squaddie_state->formation_slot_15 = (u8)slot_num;
    squadron_state->squad_count_00 = (u8)(squadron_state->squad_count_00 + 1U);
    squadron_state->count_63 = (u8)(squadron_state->count_63 + 1U);
    squaddie_state->field_A6 = squadron_state->squad_param_2A;
    squaddie_state->owner_obj_24 = squadron;
    squaddie_state->squad_id_14 = squadron_state->squad_id_64;

    spawn_mode = squadron_state->behaviour_mode_1A & JFG_SPAWN_MODE_MASK;
    if ((spawn_mode == JFG_SPAWN_MODE_PATROL_4) || (spawn_mode == JFG_SPAWN_MODE_PATROL_5)) {
        squaddie->rot.x = squaddie_state->yaw_1C;
        squaddie_state->field_46 = (s16)mathRnd(-0xBB8, 0xBB8);
    }

    if (squadron_state->speed_1D != 0) {
        squaddie_state->field_17 = 0x0A;
        squaddie_state->flags_00 |= JFG_SQUADDIE_FLAG00_HAS_SPEED;
    }

    squaddie_state->field_4E = (s16)mathRnd(0, 0x7FFF);
    if ((squaddie_state->flags_01 & JFG_SQUADDIE_FLAG01_HAS_ROMDEF_POS) != 0U) {
        squaddie->def_index = squadron_state->default_def_idx_62;
    }

    GetBaddyData(squaddie);
    baddy_data = jfgActiveBaddyData();
    if (baddy_data != NULL) {
        TryToSetAnim(0, 0x3B, 1, 3);
        if (baddy_data->baddy_class == JFG_BADDY_CLASS_INSTAKILL_FIRE) {
            squaddie_state->flags_07 |= JFG_SQUADDIE_FLAG07_CLASS5;
        }
    }

    if (squadron_state->scale_02 != 0U) {
        squaddie->scale = (f32)squadron_state->scale_02 * gMod003_squadstidyeventlist_data_45;
    } else {
        squaddie->scale = 1.0f;
    }

    squaddie_def = squaddie->def_40;
    jfgInitObjectHit(
        squaddie,
        squadron_state->squad_param_2A,
        (s8)squaddie_def->hit_shape,
        JFG_HITBOX_DEFAULT_GROUP,
        squaddie_def->hit_off_x,
        squaddie_def->hit_off_y,
        squaddie_def->hit_off_z,
        squaddie_def->hit_radius,
        squaddie_def->hit_height,
        -1.0f,
        1.0f,
        JFG_HITBOX_DEFAULT_FLAGS
    );

    squaddie->hit_radius = squaddie->def_40->hit_radius * squaddie->scale;
    squaddie_state->flags_00 |= JFG_SQUADDIE_FLAG00_INITIALIZED;
}
