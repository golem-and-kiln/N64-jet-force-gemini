/* Muzzle flash init, explosion lifecycle/effects control, and radial blast queue management. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b04.h"

void muzzleFlashInit(OpaquePtr obj_raw, OpaquePtr spawn_def_raw) {
    JfgExplosionObj *obj = obj_raw;
    const JfgMuzzleFlashDef *spawn_def = spawn_def_raw;
    JfgMuzzleFlashState *state = obj->state_ptr;

    state->flash_style = spawn_def->flash_style;
    state->flash_duration = spawn_def->flash_duration;
}

void explosionStart(s16 explosion_type, s16 pos_x, s16 pos_y, s16 pos_z, s32 blast_type, s32 blast_owner) {
    JfgExplosionDef **type_table = explosionTypes;

    if ((s32)explosion_type < explosionNoTypes) {
        JfgExplosionDef *setup = type_table[explosion_type];

        setup->pos_y = pos_y;
        setup->pos_z = pos_z;
        setup->pos_x = pos_x;
        setup->blast_type = (s8)blast_type;
        setup->blast_owner = blast_owner;
        objSetupObject(&setup->type_id, 1);
    }
}

void explosionInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgExplosionObj *obj = obj_raw;
    JfgExplosionDef *def = def_raw;
    JfgExplosionState *state = obj->state_ptr;
    s32 i;

    state->cam_light = NULL;
    state->obj_light = NULL;
    state->spawn_timers = state->spawn_timer_buf;
    state->elapsed_frames = 0;
    state->def = def;
    state->shake_intensity = 0.0f;
    obj->anim_timer = 0;
    obj->flags_06 |= JFG_EXPLOSION_FLAG_400;

    if (def->shake_frames[0] == 0) {
        state->shake_intensity = (f32)def->shake_frames[0] * gEngineDataVar_663;
    }

    for (i = 0; i < (s32)def->periodic_spawn_count; i++) {
        state->spawn_timers[i] = 0;
    }

    if (def->obj_light_radius != 0) {
        JfgObjLightDesc light_desc = {0};

        light_desc.type = 1;
        light_desc.flags = 3;
        light_desc.mode = 0x21;
        light_desc.param_03 = -1;
        light_desc.radius = (u16)def->obj_light_radius;
        light_desc.inner_radius = (u16)def->obj_light_radius;
        light_desc.color_rgba[3] = 0xFF;
        light_desc.colour_cycle_id = def->obj_light_cycle_id;
        state->obj_light = addObjectLight((s32)(uintptr_t)obj, &light_desc);
    }

    if (def->cam_light_radius != 0) {
        JfgCamLightDesc cam_desc = {0};

        initColourCycle(&state->colour_cycle, (s32)def->cam_light_cycle_id);
        cam_desc.active = 1;
        cam_desc.r = state->colour_cycle.r;
        cam_desc.g = state->colour_cycle.g;
        cam_desc.b = state->colour_cycle.b;
        cam_desc.a = state->colour_cycle.a;
        cam_desc.sprite_id = -1;
        cam_desc.radius_x = def->cam_light_radius;
        cam_desc.radius_y = def->cam_light_radius;
        cam_desc.param_1E = -1;
        state->cam_light = camlightAdd((s32)(uintptr_t)obj, &cam_desc);
    }

    if ((def->blast_radius != 0) && (def->blast_duration_frames != 0) && (def->blast_damage != 0)) {
        /* TODO: game_api.h types explosionAddBlast arg 6 (blast_type) as f32; binary passes s32 in 0x18($sp). */
        explosionAddBlast(
            obj->pos.x,
            obj->pos.y,
            obj->pos.z,
            (f32)def->blast_radius,
            (f32)def->blast_damage,
            (f32)def->blast_duration_frames / 60.0f,
            (f32)def->blast_type,
            def->blast_owner
        );
    }
}

void explosionControl(OpaquePtr obj_raw, s32 dt) {
    JfgExplosionObj *obj = obj_raw;
    JfgExplosionState *state = obj->state_ptr;
    JfgExplosionDef *def = state->def;
    s16 prev_elapsed = state->elapsed_frames;
    s32 i;
    s32 shake_stage;

    state->elapsed_frames = (s16)(prev_elapsed + dt);
    obj->runtime_flags = 0;

    for (i = 0; i < (s32)def->trigger_count; i++) {
        if ((state->elapsed_frames >= def->trigger_start_frames[i]) &&
            (state->elapsed_frames < def->trigger_end_frames[i])) {
            obj->runtime_flags |= (1 << i);
        }
    }

    partUpdateTriggers(obj, dt);

    for (i = 0; i < (s32)def->periodic_spawn_count; i++) {
        if ((state->elapsed_frames >= (s16)def->periodic_start_frames[i]) &&
            (state->elapsed_frames < def->periodic_end_frames[i])) {
            u8 cooldown = state->spawn_timers[i];

            if ((s32)cooldown < dt) {
                JfgExplosionPeriodicSpawn *spawn = &def->periodic_spawns[i];

                spawn->pos_x = (s16)obj->pos.x;
                spawn->pos_y = (s16)obj->pos.y;
                spawn->pos_z = (s16)obj->pos.z;
                state->spawn_timers[i] = (u8)((cooldown + def->periodic_intervals[i]) - dt);
                objSetupObject(&spawn->type_id, 1);
            } else {
                state->spawn_timers[i] = (u8)((s32)cooldown - dt);
            }
        }
    }

    for (i = 0; i < (s32)def->timed_spawn_count; i++) {
        JfgExplosionTimedSpawn *spawn = &def->timed_spawns[i];

        if ((spawn->trigger_frame >= prev_elapsed) && (state->elapsed_frames >= spawn->trigger_frame)) {
            spawn->pos_x = (s16)obj->pos.x;
            spawn->pos_y = (s16)obj->pos.y;
            spawn->pos_z = (s16)obj->pos.z;
            objSetupObject(&spawn->type_id, 1);
        }
    }

    shake_stage = 0;
    if (def->shake_frames[0] < state->elapsed_frames) {
        while (shake_stage < 2) {
            s16 next_frame = def->shake_frames[shake_stage + 1];

            shake_stage++;
            if (next_frame >= state->elapsed_frames) {
                break;
            }
        }
    }

    state->shake_intensity += ((f32)dt * (f32)def->shake_rates[shake_stage]) * gEngineDataVar_664;

    if (state->cam_light != NULL) {
        void *cam_light_raw = state->cam_light;
        JfgCamLight *cam_light = cam_light_raw;

        updateColourCycle(&state->colour_cycle, dt);
        if (state->colour_cycle.step_index < (state->colour_cycle.table->count - 1)) {
            cam_light->r = state->colour_cycle.r;
            cam_light->g = state->colour_cycle.g;
            cam_light->b = state->colour_cycle.b;
            cam_light->a = state->colour_cycle.a;
        } else {
            camlightDelete(state->cam_light);
            state->cam_light = NULL;
        }
    }

    if (state->obj_light != NULL) {
        JfgObjectLight *obj_light = state->obj_light;

        updateColourCycle(&state->colour_cycle, dt);
        if (obj_light->colour_cycle.table->count == (obj_light->colour_cycle.step_index + 1)) {
            killLight(state->obj_light);
            state->obj_light = NULL;
        }
    }

    if (state->elapsed_frames >= def->duration_frames) {
        camIgnoreShake();
        if (state->obj_light != NULL) {
            killLight(state->obj_light);
        }
        if (state->cam_light != NULL) {
            camlightDelete(state->cam_light);
        }
        objFreeObject(obj);
    } else if (state->shake_intensity > JFG_SHAKE_MIN_INTENSITY) {
        camUseShake();
        camScreenShake(
            obj->pos.x,
            obj->pos.y,
            obj->pos.z,
            JFG_SHAKE_RANGE,
            (f32)mathRnd(0, (s32)state->shake_intensity)
        );
    }
}

void explosionFlushBlasts(void) {
    JfgBlast *blasts = jfgGetBlastTable();
    s32 i;

    for (i = 0; i < JFG_MAX_EXPLOSION_BLASTS; i++) {
        blasts[i].timer = 0;
    }
    gEngineDataVar_108 = 0;
}

void explosionAddBlast(
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 radius,
    f32 damage,
    f32 duration_sec,
    f32 weapon_type_val,
    s32 owner_arg
) {
    JfgBlast *blasts = jfgGetBlastTable();
    JfgBlast *slot = &blasts[0];
    s32 active_count = gEngineDataVar_108;
    s32 i;

    if (active_count < JFG_MAX_EXPLOSION_BLASTS) {
        for (i = 0; i < (JFG_MAX_EXPLOSION_BLASTS - 1); i++) {
            if (slot->timer == 0) {
                break;
            }
            slot++;
        }
        gEngineDataVar_108 = active_count + 1;
    } else {
        for (i = 1; i < JFG_MAX_EXPLOSION_BLASTS; i++) {
            if (blasts[i].damage < slot->damage) {
                slot = &blasts[i];
            }
        }
    }

    slot->pos.x = pos_x;
    slot->pos.y = pos_y;
    slot->pos.z = pos_z;
    slot->radius = radius;
    slot->inv_radius_angle = JFG_BLAST_INV_RADIUS_NUM / radius;
    slot->active_flag = JFG_BLAST_ACTIVE_BIT;
    slot->damage = damage;
    slot->timer = (s16)(s32)(duration_sec * 60.0f);
    slot->damage_decay = damage / (f32)slot->timer;
    slot->weapon_type = (s8)weapon_type_val;
    slot->owner = owner_arg;
}
