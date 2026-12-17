/* Key pickup control, laserbolt projectile lifecycle, markerbox fade-exception registration, and track fade restoration. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b09.h"

void keyControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgKeyObj *obj = obj_raw;
    JfgKeyState *key_state;
    OpaquePtr player_raw;

    runlinkSetDestructTimer(gMod108_keyinit_data_1, 2, 2);
    key_state = obj->state;
    obj->rot_x = (s16)(obj->rot_x + (delta_frames << 7));

    player_raw = jfgObjWordToOpaque(objGetPlayerNo(0));
    if (player_raw != NULL) {
        JfgKeyPlayerObj *player = player_raw;
        JfgKeyPlayerState *player_state = player->state;

        /* TODO: game_api.h truncates mainPlayerHas/mainPlayerCollected; binary passes (player_idx, char_idx, key_id). */
        if (mainPlayerHas((s32)key_state->key_id) != 0) {
            objFreeObject(obj);
        } else {
            f32 dx = player->pos.x - obj->pos.x;
            f32 dz = player->pos.z - obj->pos.z;

            if (((dx * dx) + (dz * dz)) < JFG_KEY_PICKUP_DIST_XZ_SQ) {
                f32 key_y = obj->pos.y;
                f32 player_y = player->pos.y;

                if (((key_y - JFG_KEY_PICKUP_HALF_Y) < player_y) &&
                    (player_y < (key_y + JFG_KEY_PICKUP_HALF_Y))) {
                    mainPlayerCollected((s32)player_state->char_idx, (s32)key_state->key_id);
                    amSndPlay(JFG_KEY_SFX_COLLECT, NULL);
                    instQueueMsg(
                        jfgKeyPlayerStateAsBytes(player_state),
                        (s16)((s32)key_state->key_id + JFG_KEY_MSG_BASE)
                    );
                }
            }
        }
    }
}

void laserboltInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgLaserboltObj *obj = obj_raw;
    const JfgLaserboltDef *def = def_raw;
    JfgLaserboltState *state = obj->state;
    JfgLaserboltDataBlock *bolt_data = jfgLaserboltData();
    const JfgLaserboltTexEntry *tex_entry;
    s8 max_frames;
    s16 u_max;
    s16 v_max;
    s32 hit_health;

    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = -def->speed;
    obj->rot_x = def->rot_x;
    obj->rot_z = 0;
    obj->rot_y = def->rot_y;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    obj->anim_frame = (s8)((s32)def->bolt_type >> 2);
    max_frames = obj->model_def->max_anim_frames;
    if (obj->anim_frame >= max_frames) {
        obj->anim_frame = (s8)(max_frames - 1);
    }

    tex_entry = obj->tex_frames[obj->anim_frame];
    u_max = (s16)(((s32)tex_entry->u_tiles - 1) << 5);
    v_max = (s16)(((s32)tex_entry->v_tiles - 1) << 5);

    state->tris[0].cmd = 0x40U;
    state->tris[0].v0 = 0U;
    state->tris[0].v1 = 1U;
    state->tris[0].v2 = 2U;
    state->tris[0].u0 = u_max;
    state->tris[0].t0 = 0;
    state->tris[0].u1 = u_max;
    state->tris[0].t1 = v_max;
    state->tris[0].u2 = 0;
    state->tris[0].t2 = 0;

    state->tris[1].cmd = 0x40U;
    state->tris[1].v0 = 1U;
    state->tris[1].v1 = 2U;
    state->tris[1].v2 = 3U;
    state->tris[1].u0 = u_max;
    state->tris[1].t0 = v_max;
    state->tris[1].u1 = 0;
    state->tris[1].t1 = 0;
    state->tris[1].u2 = 0;
    state->tris[1].t2 = v_max;

    state->hit_state = 0U;
    state->bolt_type = def->bolt_type;
    state->spread_count = def->spread_count;
    state->bounce_flag = def->bounce_flag;
    state->speed = def->speed;
    state->life_ticks = (s16)((s32)def->life_secs * 6);
    state->owner_obj = def->owner_obj;
    state->impact_part_table = def->impact_part_table;
    state->impact_sfx_table = def->impact_sfx_table;
    state->flyby_played = 0;
    state->bolt_param_7C = def->bolt_param_12;
    if (state->spread_count >= 5U) {
        state->spread_count = 4U;
    }

    if (def->bolt_type == 0U) {
        state->range = 2.5f;
        hit_health = 0x40;
        obj->light_color_rgba = JFG_LASER_DEFAULT_LIGHT_RGBA;
    } else {
        u32 table_idx = ((u32)def->bolt_type - 1U) & 3U;

        state->range = bolt_data->type_speeds[table_idx];
        hit_health = (s32)def->bolt_type << 8;
        obj->light_color_rgba = bolt_data->type_light_rgba[table_idx];
    }

    hitInitObjectHit(
        jfgObjAsF32Ptr(obj),
        (s16)hit_health,
        1,
        4,
        0,
        0,
        0,
        4.0f,
        4.0f,
        100.0f,
        1.0f,
        0x11U
    );

    obj->light_ptr = NULL;
    if ((def->color_override >= 0) && (def->color_override < 4)) {
        obj->light_color_rgba = bolt_data->override_light_rgba[def->color_override];
    }
}

static void laserboltTryPlayFlybySfx(JfgLaserboltObj *obj, JfgLaserboltState *state) {
    s32 player_count = 0;
    JfgObject **players = jfgLaserboltPlayerList(&player_count);
    s32 i;

    for (i = 0; i < player_count; i++) {
        JfgObject *player = players[i];
        f32 dx = obj->pos.x - player->pos.x;
        f32 dy = obj->pos.y - player->pos.y;
        f32 dz = obj->pos.z - player->pos.z;

        if (((dx * dx) + (dy * dy) + (dz * dz)) < gMod109_laserboltinit_data_7) {
            u16 flyby_sfx = (u16)((u32)mathRnd(JFG_LASER_SFX_FLYBY_MIN, JFG_LASER_SFX_FLYBY_MAX) & 0xFFFFU);

            amSndPlayXYZ(
                flyby_sfx,
                jfgObjFloatToBits(obj->pos.x),
                obj->pos.y,
                jfgObjFloatToBits(obj->pos.z),
                4U,
                &gMod109_laserboltinit_data_5
            );
            state->flyby_played = 1;
            gMod109_laserboltinit_data_6 = obj;
        }
    }
}

static void laserboltHandleSurfaceHit(
    JfgLaserboltObj *obj,
    JfgLaserboltState *state,
    const JfgLaserRayHit *hit_res
) {
    state->surface_flags = hit_res->surface_flags;
    objMoveXYZ(
        obj,
        hit_res->hit_pos.x - obj->pos.x,
        hit_res->hit_pos.y - obj->pos.y,
        hit_res->hit_pos.z - obj->pos.z
    );

    if (state->bounce_flag != 0U) {
        if ((state->surface_flags & JFG_LASER_SURF_NO_BOUNCE_MASK) == 0) {
            f32 dot = (hit_res->normal.x * obj->vel.x) +
                      (hit_res->normal.y * obj->vel.y) +
                      (hit_res->normal.z * obj->vel.z);
            f32 scale_n = dot * -2.0f;
            f32 refl_x = (hit_res->normal.x * scale_n) + obj->vel.x;
            f32 refl_y = (hit_res->normal.y * scale_n) + obj->vel.y;
            f32 refl_z = (hit_res->normal.z * scale_n) + obj->vel.z;

            obj->rot_x = (s16)Arctanf(-refl_x, -refl_z);
            obj->rot_y = (s16)Arctanf(refl_y, sqrtf((refl_x * refl_x) + (refl_z * refl_z)));
            obj->vel.z = -state->speed;
            mathOneFloatPY(&obj->rot_x, &obj->vel);
            state->hit_state = 0U;
        }
    } else if (state->spread_count != 0U) {
        JfgLaserboltDef child_def = {0};
        s32 base_yaw;
        s32 base_pitch;
        s32 life_secs;
        u8 child_count = state->spread_count;
        const s16 *yaw_table = &jfgLaserboltSpreadYawTable()[(s32)child_count * 4];
        const s16 *pitch_table = &jfgLaserboltSpreadPitchTable()[(s32)child_count * 4];
        s32 i;

        child_def.type_id = JFG_LASER_SETUP_TYPE_ID;
        child_def.size_flags = JFG_LASER_SETUP_SIZE_FLAGS;
        child_def.flags_03 = 0U;
        child_def.pos_x = (s16)obj->pos.x;
        child_def.pos_y = (s16)obj->pos.y;
        child_def.pos_z = (s16)obj->pos.z;
        child_def.bolt_type = state->bolt_type;
        life_secs = (s32)state->life_ticks / 6;
        child_def.life_secs = (u8)((life_secs > 0) ? life_secs : 1);
        child_def.spread_count = (u8)(child_count - 1U);
        child_def.bounce_flag = state->bounce_flag;
        child_def.speed = state->speed;
        child_def.owner_obj = state->owner_obj;
        child_def.impact_part_table = state->impact_part_table;
        child_def.impact_sfx_table = state->impact_sfx_table;

        if (child_def.bolt_type >= 2U) {
            child_def.bolt_type = (u8)(child_def.bolt_type >> 1);
        }

        base_yaw = Arctanf(-hit_res->normal.x, -hit_res->normal.z);
        base_pitch = Arctanf(
            hit_res->normal.y,
            sqrtf((hit_res->normal.z * hit_res->normal.z) + (hit_res->normal.x * hit_res->normal.x))
        );

        for (i = 0; i < (s32)child_count; i++) {
            JfgLaserboltObj *child;

            child_def.rot_x = (s16)(yaw_table[i] + base_yaw);
            child_def.rot_y = (s16)(pitch_table[i] + base_pitch);
            child = jfgLaserboltSetupChild(&child_def);
            if (child != NULL) {
                child->anim_timer = 0;
            }
        }
    }

    {
        u32 light_rgba = (u32)obj->light_color_rgba;

        obj->light_ptr = trackLightAdd(
            obj->pos.x,
            obj->pos.y,
            obj->pos.z,
            200.0f,
            100.0f,
            (s32)((light_rgba >> 24) & 0xFFU),
            (s32)((light_rgba >> 16) & 0xFFU),
            (s32)((light_rgba >> 8) & 0xFFU)
        );
    }
}

void laserboltControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgLaserboltObj *obj = obj_raw;
    JfgLaserboltState *state = obj->state;
    f32 dt_f = (f32)delta_frames;
    s32 should_free = 1;

    runlinkSetDestructTimer(jfgLaserboltData()->destruct_id, 0x1F4, 2);

    if (obj->light_ptr != NULL) {
        trackLightDelete(obj->light_ptr);
        obj->light_ptr = NULL;
    }

    state->life_ticks = (s16)(state->life_ticks - (s16)delta_frames);
    if ((state->life_ticks > 0) && (obj->hitbox->health > 0)) {
        if (state->hit_state == 0U) {
            JfgLaserRayHit hit_res;
            s16 owner_type;
            u8 hit_byte;
            f32 dx;
            f32 dy;
            f32 dz;

            objMoveXYZ(obj, obj->vel.x * dt_f, obj->vel.y * dt_f, obj->vel.z * dt_f);
            state->distance_traveled += state->speed * dt_f;

            owner_type = state->owner_obj->obj_type;
            if (owner_type == 1) {
                squadsAddInterestingEvent(
                    jfgObjOpaqueToWord(obj),
                    (s16)obj->pos.x,
                    (s16)obj->pos.y,
                    (s16)obj->pos.z,
                    4U,
                    1U,
                    0U
                );
            } else if ((owner_type == 0x18) &&
                       (state->flyby_played == 0) &&
                       (gMod109_laserboltinit_data_5 == 0) &&
                       (state->distance_traveled > JFG_LASER_FLYBY_DIST_THRESHOLD)) {
                laserboltTryPlayFlybySfx(obj, state);
            }

            hit_byte = (u8)trackNearestIntersection(
                jfgObjOpaqueToWord(obj),
                &obj->hitbox->pos,
                &obj->pos,
                &hit_res,
                0,
                0
            );
            state->hit_state = hit_byte;
            if (hit_byte != 0U) {
                laserboltHandleSurfaceHit(obj, state, &hit_res);
            }

            dx = obj->pos.x - obj->hitbox->pos.x;
            dy = obj->pos.y - obj->hitbox->pos.y;
            dz = obj->pos.z - obj->hitbox->pos.z;
            obj->dist_to_hitbox = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
            should_free = 0;
        } else {
            u8 surface_idx = 2U;

            if ((state->surface_flags & JFG_LASER_SURF_SKY_MASK) != 0) {
                obj->rot_y = 0;
            } else {
                surface_idx = jfgLaserboltGetLevel()->surface_type;
            }

            if (surface_idx != 0xFFU) {
                if (state->impact_sfx_table != NULL) {
                    u16 sfx_id = state->impact_sfx_table[surface_idx];

                    if (gMod109_laserboltinit_data_4 != 0) {
                        amSndStopXYZ(gMod109_laserboltinit_data_4);
                    }
                    amSndPlayXYZ(
                        sfx_id,
                        jfgObjFloatToBits(obj->pos.x),
                        obj->pos.y,
                        jfgObjFloatToBits(obj->pos.z),
                        4U,
                        &gMod109_laserboltinit_data_4
                    );
                    squadsAddInterestingEvent(
                        0,
                        (s16)obj->pos.x,
                        (s16)obj->pos.y,
                        (s16)obj->pos.z,
                        1U,
                        1U,
                        (u8)sfx_id
                    );
                }

                if ((state->impact_part_table != NULL) && (delta_frames < 5)) {
                    obj->rot_y = 0;
                    obj->part_trigger_id = state->impact_part_table[surface_idx];
                    partUpdateTriggers(obj, 2);
                }
            }
        }
    }

    if (should_free != 0) {
        objFreeObject(obj);
    } else if ((gMod109_laserboltinit_data_5 != 0) && (obj == gMod109_laserboltinit_data_6)) {
        amSndSetXYZ(
            jfgObjWordToOpaque(gMod109_laserboltinit_data_5),
            obj->pos.x,
            obj->pos.y,
            obj->pos.z
        );
    }
}

void _AutoExit00109(void) {
    if (gMod109_laserboltinit_data_4 != 0) {
        amSndStopXYZ(gMod109_laserboltinit_data_4);
    }
    if (gMod109_laserboltinit_data_5 != 0) {
        amSndStopXYZ(gMod109_laserboltinit_data_5);
    }
    gMod109_laserboltinit_data_6 = NULL;
}

void markerboxInit(OpaquePtr obj_raw, OpaquePtr def_raw, s32 unused_flag) {
    const JfgObject *obj = obj_raw;
    const JfgMarkerBoxDef *def = def_raw;

    (void)unused_flag;

    if (obj->model_id == JFG_MARKERBOX_MODEL_ID) {
        markerboxinit_step_1(
            def->center_x,
            def->center_y,
            def->center_z,
            def->half_x,
            def->half_y,
            def->half_z
        );
    }
}

void markerboxinit_step_1(s16 center_x, s16 center_y, s16 center_z, s16 half_x, s16 half_y, s16 half_z) {
    s32 min_x = (s32)center_x - (s32)half_x;
    s32 max_x = (s32)center_x + (s32)half_x;
    s32 min_y = (s32)center_y - (s32)half_y;
    s32 max_y = (s32)center_y + (s32)half_y;
    s32 min_z = (s32)center_z - (s32)half_z;
    s32 max_z = (s32)center_z + (s32)half_z;
    s32 block_ids[64] = {0};
    s32 block_count;
    JfgFadeTrack *track;
    JfgFadeException *exceptions;
    s32 block_idx;

    block_count = trackGetCubeBlockList(
        block_ids,
        min_x,
        min_y,
        min_z,
        (s16)max_x,
        (s16)max_y,
        (s16)max_z
    );
    if (block_count == 0) {
        return;
    }

    if (exceptionList == NULL) {
        exceptionList = mmAlloc(JFG_FADE_LIST_ALLOC_BYTES, 0xFFFF);
        numexceptions = 0;
    }
    if (exceptionList == NULL) {
        return;
    }

    track = jfgFadeGetTrack();
    if ((track == NULL) || (block_count <= 0) || (numexceptions >= JFG_MAX_FADE_EXCEPTIONS)) {
        return;
    }

    exceptions = exceptionList;
    for (block_idx = 0; (block_idx < block_count) && (numexceptions < JFG_MAX_FADE_EXCEPTIONS); block_idx++) {
        JfgFadeTrackBlock *block = &track->blocks[block_ids[block_idx]];
        JfgFadeTrackVtx *verts = block->vertices;
        s32 num_verts = (s32)block->num_vertices;
        s32 v_idx;

        for (v_idx = 0; v_idx < num_verts; v_idx++) {
            JfgFadeTrackVtx *vtx = &verts[v_idx];

            if ((vtx->x >= min_x) && (vtx->x <= max_x) &&
                (vtx->y >= min_y) && (vtx->y <= max_y) &&
                (vtx->z >= min_z) && (vtx->z <= max_z)) {
                JfgFadeException *slot = &exceptions[numexceptions];

                slot->color_ptr = vtx->color_words;
                slot->color_hi = vtx->color_words[0];
                slot->color_lo = vtx->color_words[1];
                numexceptions++;
                if (numexceptions >= JFG_MAX_FADE_EXCEPTIONS) {
                    break;
                }
            }
        }
    }
}

void trackFadeExceptions(void) {
    JfgFadeException *exceptions = exceptionList;
    s32 i;

    if ((exceptions == NULL) || (numexceptions == 0)) {
        return;
    }

    for (i = 0; i < numexceptions; i++) {
        exceptions[i].color_ptr[0] = exceptions[i].color_hi;
        exceptions[i].color_ptr[1] = exceptions[i].color_lo;
    }
}
