/* Squaddie spawning from squadron formation/patrol state and initialization from ROM definitions. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b22.h"

static void jfgSetSphericalVelocity(Vec3f *vel, s32 yaw_angle, s32 pitch_angle, f32 speed) {
    f32 cos_pitch = Cosf(pitch_angle);

    vel->x = (Cosf(yaw_angle) * cos_pitch) * speed;
    vel->y = Sinf((u32)pitch_angle) * speed;
    vel->z = (Sinf((u32)yaw_angle) * cos_pitch) * speed;
}

static void jfgZeroVelocity(Vec3f *vel) {
    vel->x = 0.0f;
    vel->y = 0.0f;
    vel->z = 0.0f;
}

OpaquePtr squadstidyeventlist_step_94(void) {
    JfgSquadronObj *squadron = jfgActiveSquadronObj();
    JfgSquadronState *squadron_state = jfgActiveSquadronState();
    JfgSquadActorObj *squaddie = NULL;
    JfgSquaddieState *squaddie_state = NULL;
    Wave7ModsAiJfgBaddyData *baddy_data = NULL;
    JfgSquaddieSpawnSetup spawn_setup;
    u8 form_flags = 0U;
    u8 formation_id = 0U;
    u8 spawn_mode = 0U;
    f32 vel_x_sq = 0.0f;

    GetFormationInfo(squadron, &form_flags, &form_flags, &formation_id);
    if (((squadron_state->behaviour_mode_1A & JFG_SPAWN_MODE_MASK) == JFG_SPAWN_MODE_FORMATION) &&
        ((formation_id == JFG_FORMATION_VERTICAL) || (formation_id == JFG_FORMATION_STACK_GRID))) {
        squadron_state->behaviour_mode_1A =
            (u8)((squadron_state->behaviour_mode_1A & 0xF0U) | 2U);
        jfgActiveSquadronObj()->def_3C->active_mode = 2;
        GetFormationInfo(jfgActiveSquadronObj(), &form_flags, &form_flags, &formation_id);
    }

    squadron = jfgActiveSquadronObj();
    squadron_state = squadron->state_68;
    gMod003_squadstidyeventlist_bss_19 = squadron_state;

    memset(&spawn_setup, 0, sizeof(spawn_setup));
    spawn_setup.type_id = squadron_state->baddy_type_2C;
    spawn_setup.size_flags = JFG_SPAWN_DEFAULT_SIZE_FLAGS;
    spawn_setup.rot_x = squadron->rot.x;
    spawn_setup.param_10 = 0;

    squaddie = jfgSpawnObject(&spawn_setup);
    gMod003_squadstidyeventlist_bss_16 = squaddie;
    if (squaddie == NULL) {
        return NULL;
    }

    squaddie->def_3C = NULL;
    squaddie_state = squaddie->state_68;
    gMod003_squadstidyeventlist_bss_17 = squaddie_state;

    if (squadron_state->speed_1D != 0) {
        u8 jitter = 0U;

        jfgSetSphericalVelocity(
            &squaddie->vel,
            (s32)squadron_state->yaw_1B << 8,
            (s32)squadron_state->pitch_1C << 8,
            (f32)squadron_state->speed_1D
        );

        jitter = squadron_state->vel_jitter_76;
        if (jitter != 0U) {
            squaddie->vel.x += (f32)mathRnd(-(s32)jitter, (s32)jitter);
            jitter = squadron_state->vel_jitter_76;
            squaddie->vel.y += (f32)mathRnd(-(s32)jitter, (s32)jitter);
            jitter = squadron_state->vel_jitter_76;
            squaddie->vel.z += (f32)mathRnd(-(s32)jitter, (s32)jitter);
        }

        squaddie_state->yaw_1C = (s16)(Arctanf(squaddie->vel.x, squaddie->vel.z) - 0x8000);
    } else {
        jfgZeroVelocity(&squaddie->vel);
        squaddie_state->yaw_1C = (s16)(0xC000 - ((s32)squadron_state->yaw_1B << 8));
    }

    vel_x_sq = squaddie->vel.x * squaddie->vel.x;
    baddy_data = jfgActiveBaddyData();
    if (((squadron_state->behaviour_mode_1A >> 4) == 2U) ||
        ((baddy_data != NULL) && (baddy_data->pitch_lock_mode == JFG_BADDY_PITCH_LOCK_FLAT))) {
        squaddie_state->pitch_1E = 0;
    } else {
        squaddie_state->pitch_1E =
            (s16)(Arctanf(sqrtf(vel_x_sq), squaddie->vel.y) - 0x8000);
    }

    squaddie_state->speed_20 = sqrtf((squaddie->vel.y * squaddie->vel.y) + vel_x_sq);
    squaddie->rot.x = squaddie_state->yaw_1C;
    squaddie->rot.y = squaddie_state->pitch_1E;
    squaddie->rot.z = 0;

    spawn_mode = squadron_state->behaviour_mode_1A & JFG_SPAWN_MODE_MASK;
    switch ((s32)spawn_mode) {
    case JFG_SPAWN_MODE_FORMATION: {
        Vec3f saved_offset = squadron_state->offset_pos_48;
        s16 saved_rot_x = squadron->rot.x;
        f32 form_x = 0.0f;
        f32 form_y = 0.0f;
        f32 form_z = 0.0f;

        GetFormationInfo(squadron, &form_flags, &form_flags, &formation_id);
        if (formation_id == JFG_FORMATION_RING) {
            JfgSquadActorObj *player = jfgActivePlayerObj();

            squadron_state->offset_pos_48.x =
                squadron->pos.x + (f32)((s32)squadron_state->ring_off_x_10 * 0x10);
            squadron_state->offset_pos_48.y =
                squadron->pos.y + (f32)((s32)squadron_state->ring_off_y_11 * 0x10);
            squadron_state->offset_pos_48.z =
                squadron->pos.z + (f32)((s32)squadron_state->ring_off_z_12 * 0x10);
            squadron->rot.x = (s16)Arctanf(
                squadron_state->offset_pos_48.x - player->pos.x,
                squadron_state->offset_pos_48.z - player->pos.z
            );
            jfgZeroVelocity(&squaddie->vel);
            squaddie->rot.x = squadron->rot.x;
        } else {
            squadron_state->offset_pos_48 = squadron->pos;
        }

        squadsGetFormationPosition(
            squadron,
            (s32)squaddie_state->formation_slot_15,
            &form_x,
            &form_y,
            &form_z
        );
        squadron_state->offset_pos_48 = saved_offset;
        squadron->rot.x = saved_rot_x;
        squaddie->pos.x = form_x;
        squaddie->pos.y = form_y;
        squaddie->pos.z = form_z;
        break;
    }

    case JFG_SPAWN_MODE_PATROL_NODE: {
        s16 node_idx = jfgGetClosestPatrolNode(
            squadron->pos.x,
            squadron->pos.y,
            squadron->pos.z,
            0
        );
        const Wave7ModsAiJfgPatrolNodeV2 *nodes = jfgGetPatrolNodes();

        if (nodes != NULL) {
            squaddie->pos = nodes[node_idx].pos;
        } else {
            squaddie->pos = squadron->pos;
        }
        break;
    }

    default:
        squaddie->pos = squadron->pos;
        break;
    }

    squaddie_state->prev_pos_2C = squaddie->pos;
    return squaddie;
}

void SquaddieInitFromRomdef(OpaquePtr squaddie_raw, OpaquePtr romdef_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquadRomdef *romdef = romdef_raw;
    JfgSquaddieState *squaddie_state = squaddie->state_68;
    JfgSquadronObj *squadron = NULL;
    JfgSquadronState *squadron_state = NULL;

    gMod003_squadstidyeventlist_bss_16 = squaddie;
    gMod003_squadstidyeventlist_bss_17 = squaddie_state;

    if ((romdef->pos_x != 0) || (romdef->pos_y != 0) || (romdef->pos_z != 0)) {
        squaddie_state->flags_01 |= JFG_SQUADDIE_FLAG01_HAS_ROMDEF_POS;
        if (romdef->squad_id != 0U) {
            gMod003_squadstidyeventlist_bss_18 = jfgGetSquadronFromId((s16)romdef->squad_id);
            squaddie_state->target_pos_38.x = (f32)romdef->target_x;
            squaddie_state->target_pos_38.y = (f32)romdef->target_y;
            squaddie_state->target_pos_38.z = (f32)romdef->target_z;
        } else {
            squadron = jfgGetClosestControlType(
                squaddie->pos.x,
                squaddie->pos.y,
                squaddie->pos.z,
                JFG_OBJ_TYPE_CONTROL
            );
            gMod003_squadstidyeventlist_bss_18 = squadron;
            if (squadron != NULL) {
                squadron_state = squadron->state_68;
                gMod003_squadstidyeventlist_bss_19 = squadron_state;
                squaddie_state->squad_id_14 = squadron_state->squad_id_64;
                romdef->squad_id = squadron_state->squad_id_64;
            }
        }

        squadron = jfgActiveSquadronObj();
        if (squadron != NULL) {
            squaddie_state->owner_obj_24 = squadron;
            gMod003_squadstidyeventlist_bss_19 = squadron->state_68;
            squaddie->def_index = romdef->def_index;
        }
    } else {
        squaddie_state->flags_01 &= (u8)~JFG_SQUADDIE_FLAG01_HAS_ROMDEF_POS;
    }

    squadron = jfgActiveSquadronObj();
    squadron_state = jfgActiveSquadronState();
    if ((squadron != NULL) &&
        (squadron_state->behaviour_33 == JFG_SQUAD_BEHAVIOUR_ANIM_ANCHOR) &&
        ((squaddie_state->flags_03 & JFG_SQUADDIE_FLAG03_SKIP_ANIM_ANCHOR) == 0U)) {
        jfgZeroVelocity(&squaddie->vel);
        squadsPlaceOnAnimObject(squaddie);
    } else {
        squaddie->pos.x = (f32)romdef->pos_x;
        squaddie->pos.y = (f32)romdef->pos_y;
        squaddie->pos.z = (f32)romdef->pos_z;

        jfgSetSphericalVelocity(
            &squaddie->vel,
            (s32)romdef->move_yaw << 8,
            (s32)romdef->move_pitch << 8,
            (f32)romdef->move_speed
        );

        squadstidyeventlist_step_48(squaddie);
        squaddie->rot.x = (s16)((s32)romdef->rot_x << 8);
        squaddie->rot.y = (s16)((s32)romdef->rot_y << 8);
        squaddie->rot.z = (s16)((s32)romdef->rot_z << 8);
    }

    if ((squaddie_state->flags_01 & JFG_SQUADDIE_FLAG01_HAS_ROMDEF_POS) != 0U) {
        squaddie_state->field_57 = romdef->link_slot;
    } else {
        squadron_state = jfgActiveSquadronState();
        squaddie_state->field_57 = (u8)squadron_state->next_slot_8C;
        squadron_state->next_slot_8C += 1;
    }

    squadstidyeventlist_step_93(jfgActiveSquadronObj());
}
