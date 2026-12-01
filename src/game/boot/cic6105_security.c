/* Squadron and squaddie lookup, initialization, and formation helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave1_pilot_b06.h"

s32 squadsIsTribal(s32 obj_type) {
    if (obj_type >= 0x11C && obj_type < 0x121) {
        return 1;
    }

    switch (obj_type) {
    case 0x66:
    case 0x70:
    case 0x90:
    case 0x97:
    case 0xA5:
    case 0x157:
        return 1;
    default:
        return 0;
    }
}

BytePtr *squadsGetSquadronList(s32 *out_count) {
    *out_count = gEngineStateVar_331;
    return gEngineDataVar_307;
}

s32 BaddyTypeToIndex(s32 baddy_type) {
    switch (baddy_type) {
    case 0x029: return 0x00;
    case 0x05F: return 0x01;
    case 0x0BE: return 0x02;
    case 0x0BD: return 0x03;
    case 0x067: return 0x04;
    case 0x078: return 0x05;
    case 0x08C: return 0x06;
    case 0x083: return 0x07;
    case 0x02B: return 0x08;
    case 0x02A: return 0x09;
    case 0x02D: return 0x0A;
    case 0x054: return 0x0B;
    case 0x068: return 0x0C;
    case 0x08D: return 0x0D;
    case 0x099: return 0x0E;
    case 0x09C: return 0x0F;
    case 0x0DF: return 0x10;
    case 0x0E0: return 0x11;
    case 0x0E1: return 0x12;
    case 0x0E6: return 0x13;
    case 0x0EE: return 0x14;
    case 0x0EF: return 0x15;
    case 0x12F: return 0x16;
    case 0x0F2: return 0x17;
    case 0x0F3: return 0x18;
    case 0x066: return 0x19;
    case 0x11C: return 0x1A;
    case 0x11D: return 0x1B;
    case 0x11E: return 0x1C;
    case 0x11F: return 0x1D;
    case 0x120: return 0x1E;
    case 0x121: return 0x1F;
    case 0x0F1: return 0x20;
    case 0x0F5: return 0x21;
    case 0x0F6: return 0x22;
    case 0x122: return 0x23;
    case 0x143: return 0x24;
    case 0x144: return 0x25;
    case 0x149: return 0x26;
    case 0x150: return 0x27;
    case 0x151: return 0x28;
    case 0x152: return 0x29;
    case 0x153: return 0x2A;
    case 0x166: return 0x2B;
    case 0x070: return 0x2C;
    case 0x090: return 0x2D;
    case 0x0A5: return 0x2E;
    case 0x097: return 0x2F;
    case 0x157: return 0x30;
    case 0x112: return 0x31;
    case 0x06D: return 0x32;
    case 0x1E5: return 0x33;
    case 0x269: return 0x34;
    case 0x2CE: return 0x35;
    default:
        return -1;
    }
}

void CreateStaticInstance(s32 obj_type) {
    s32 baddy_idx = BaddyTypeToIndex(obj_type);
    OpaquePtr flags_base = &gEngineStateVar_329;
    u8 *created_flags = flags_base;
    JfgSquadStaticSetup setup;
    OpaquePtr obj_raw;
    JfgSquadObject *obj;
    JfgSquadronState *squadron_state;

    if (created_flags[baddy_idx] != 0) {
        return;
    }

    created_flags[baddy_idx] = 1;
    gEngineStateVar_335 = NULL;

    setup.def_size = 0x12;
    setup.pos_x = 0;
    setup.pos_y = 0;
    setup.pos_z = 0;
    setup.rot_x = 0;
    setup.rot_y = 0;
    setup.type_id = (s16)obj_type;
    setup.instance_flags = 0;
    setup.rot_z = *gEngineStateVar_334;

    obj_raw = objSetupObject(&setup.type_id, 4);
    gEngineStateVar_332 = obj_raw;
    obj = obj_raw;
    if (obj == NULL) {
        return;
    }

    obj->link_3C = 0;
    squadron_state = obj->state_ptr;
    gEngineStateVar_333 = squadron_state;
    obj->flags_06 |= 0x400;

    squadron_state->header.flags = 0;
    squadron_state->header.bytes.flags_b0 |= 0x08;
    squadron_state->status_24 = 0;
}

void squadsRememberRomdef(s32 *romdef) {
    OpaquePtr romdef_raw = romdef;

    gEngineStateVar_328[gEngineStateVar_326] = romdef_raw;
    gEngineStateVar_326 += 1;
}

void AddToDisactivatedSquaddies(s32 *romdef) {
    OpaquePtr romdef_raw = romdef;
    s32 next_index;

    DisactivatedSquaddies[gEngineStateVar_327] = romdef_raw;
    next_index = gEngineStateVar_327 + 1;
    gEngineStateVar_327 = next_index;
    if (next_index >= gEngineStateVar_326) {
        gEngineStateVar_327 = 0;
    }
}

s32 *GetFirstDisactivatedSquaddie(s32 squaddie_id) {
    s32 count = gEngineStateVar_326;
    BytePtr *entries = DisactivatedSquaddies;
    s32 idx;

    if (count >= 0x101 || entries == NULL || count == 0) {
        return NULL;
    }

    for (idx = 0; idx < count; idx++) {
        OpaquePtr entry_raw = entries[idx];
        JfgSquadRomdef *romdef = entry_raw;

        if (romdef != NULL && romdef->squaddie_id == squaddie_id) {
            entries[idx] = NULL;
            return entry_raw;
        }
    }

    return NULL;
}

void squadsInitialiseBeforeObjects(void) {
    gEngineStateVar_328 = mmAlloc(0x400, (s32)0xFFFF00FFU);
    SquadsModuleFlags = 1;
    DisactivatedSquaddies = NULL;
    gEngineStateVar_326 = 0;
    gEngineStateVar_331 = 0;
    SquaddieGrowlTimer = mathRnd(0xF0, 0x168);
}

s16 *GetSquadronFromIdentifier(s16 squadron_id) {
    s32 count = gEngineStateVar_331;
    s32 idx;

    for (idx = count - 1; idx >= 0; idx--) {
        OpaquePtr squadron_raw = gEngineDataVar_307[idx];
        JfgSquadObject *squadron = squadron_raw;
        JfgSquadronState *state = squadron->state_ptr;

        if (squadron->inactive_flag == 0 && squadron_id == (s16)state->squadron_id) {
            return squadron_raw;
        }
    }

    return NULL;
}

OpaquePtr GetSquaddieFromIdentifiers(s16 squadron_id, s16 squaddie_id) {
    s32 count = gEngineStateVar_331;
    s32 idx;

    for (idx = count - 1; idx >= 0; idx--) {
        OpaquePtr squadron_raw = gEngineDataVar_307[idx];
        JfgSquadObject *squadron = squadron_raw;
        JfgSquadronState *sq_state = squadron->state_ptr;

        if (squadron_id == (s16)sq_state->squadron_id) {
            JfgSquadObject *squaddie = sq_state->first_squaddie;

            while (squaddie != NULL) {
                JfgSquaddieState *squaddie_state = squaddie->state_ptr;

                if (squaddie->inactive_flag == 0 && squaddie_id == (s16)squaddie_state->squaddie_id) {
                    return squaddie;
                }
                squaddie = squaddie_state->next_squaddie;
            }
            return NULL;
        }
    }

    return NULL;
}

void squadsCheckEnemyPointers(s32 enemy_obj) {
    s32 count = gEngineStateVar_331;
    s32 idx;

    for (idx = count - 1; idx >= 0; idx--) {
        OpaquePtr squadron_raw = gEngineDataVar_307[idx];
        JfgSquadObject *squadron = squadron_raw;
        JfgSquadronState *sq_state = squadron->state_ptr;
        JfgSquadObject *squaddie = sq_state->first_squaddie;

        while (squaddie != NULL) {
            JfgSquaddieState *squaddie_state = squaddie->state_ptr;

            if (squaddie_state->enemy_ptr == enemy_obj) {
                squaddie_state->enemy_ptr = 0;
            }
            squaddie = squaddie_state->next_squaddie;
        }
    }
}

void squadsCheckGrenades(s32 grenade_obj) {
    s32 count = gEngineStateVar_331;
    s32 idx;

    for (idx = count - 1; idx >= 0; idx--) {
        OpaquePtr squadron_raw = gEngineDataVar_307[idx];
        JfgSquadObject *squadron = squadron_raw;
        JfgSquadronState *sq_state = squadron->state_ptr;
        JfgSquadObject *squaddie = sq_state->first_squaddie;

        while (squaddie != NULL) {
            JfgSquaddieState *squaddie_state = squaddie->state_ptr;

            if (squaddie_state->grenade_ptr == grenade_obj) {
                squaddie_state->grenade_ptr = 0;
                return;
            }
            squaddie = squaddie_state->next_squaddie;
        }
    }
}

s32 GetFormationInfo(OpaquePtr squadron_raw, BytePtr out_formation, BytePtr out_aux, BytePtr out_behaviour) {
    JfgSquadObject *squadron = squadron_raw;
    JfgSquadronState *active_state = gEngineStateVar_333;
    JfgSquadronState *sq_state = squadron->state_ptr;
    f32 health_ratio = 1.0f;
    u8 mode;
    u8 override_behaviour;

    if (active_state != NULL && sq_state != NULL && sq_state->max_health != 0) {
        health_ratio = (f32)active_state->current_health / (f32)sq_state->max_health;
    }

    mode = sq_state->formation_mode;
    if (mode == 3) {
        *out_formation = sq_state->mode3_formation;
        *out_aux = sq_state->mode3_aux;
        *out_behaviour = sq_state->mode3_behaviour;
    } else if (mode == 4 || (health_ratio * 100.0f) < (f32)(100 - sq_state->low_health_threshold_pct)) {
        *out_formation = sq_state->low_health_formation;
        *out_aux = sq_state->low_health_aux;
        *out_behaviour = sq_state->low_health_behaviour;
    } else {
        *out_formation = sq_state->header.bytes.normal_formation;
        *out_aux = sq_state->normal_aux;
        *out_behaviour = sq_state->normal_behaviour;
    }

    sq_state->cached_behaviour = *out_behaviour;
    sq_state->cached_formation = *out_formation;

    if (*out_behaviour == 8 && active_state != NULL && (active_state->header.flags & 0x400000U) != 0) {
        *out_behaviour = 9;
        sq_state->behaviour_timer = 0;
    }

    override_behaviour = sq_state->override_behaviour;
    if (override_behaviour != 0) {
        if (override_behaviour == 0x1A) {
            *out_formation = 0x0A;
        }
        *out_behaviour = override_behaviour;
    }

    return 0;
}
