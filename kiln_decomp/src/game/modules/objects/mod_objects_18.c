/* Totem pole trigger, Twinkle/Twister projectiles, CIC6105 cart check 4, weather zones, and reflection list. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b13.h"

void totemPoleControl(OpaquePtr obj_raw, s32 dt) {
    JfgTotemObj *obj = obj_raw;
    JfgTotemState *state = obj->state;

    switch ((s32)state->mode) {
    case JFG_TOTEM_STATE_IDLE: {
        JfgTotemPlayerObj *player = jfgTotemPlayerFromWord(objGetPlayerNo(0));
        BytePtr player_state = player->state;
        f32 dx = player->xfm.pos.x - obj->xfm.pos.x;
        f32 dz = player->xfm.pos.z - obj->xfm.pos.z;
        f32 py = player->xfm.pos.y;
        f32 radius = state->trigger_radius;

        if ((((dx * dx) + (dz * dz)) < (radius * radius)) &&
            (py < state->max_y) &&
            (state->min_y < py)) {
            state->mode = JFG_TOTEM_STATE_ACTIVE;
            mainSetGameFlag((s32)state->game_flag_id, 1);
            amDittyPlay(JFG_TOTEM_DITTY_ACTIVATE);
            instQueueMsg(player_state, JFG_TOTEM_MSG_ACTIVATE);
        }
        break;
    }
    case JFG_TOTEM_STATE_ACTIVE:
        modSetTextureFrame(obj->model_insts[0], 0, 0x100);
        objAnimDframe(obj, jfgMod13BitsToFloat(JFG_TOTEM_ANIM_RATE_BITS), (f32)dt);
        break;
    }
}

void TwinkleInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgTwinkleObj *obj = obj_raw;
    const JfgTwinkleInitParams *params = params_raw;
    JfgTwinkleState *state = obj->state;
    f32 speed_xz;

    obj->vel.x = (f32)params->vel_x;
    obj->vel.y = (f32)params->vel_y;
    obj->vel.z = (f32)params->vel_z;

    speed_xz = sqrtf((obj->vel.x * obj->vel.x) + (obj->vel.z * obj->vel.z));
    obj->xfm.rot_x = (s16)(Arctanf(obj->vel.x, obj->vel.z) - 0x8000);
    obj->xfm.rot_y = (s16)Arctanf(obj->vel.y, speed_xz);
    obj->xfm.rot_z = 0;

    state->hit_state = 0U;
    state->surface_flags = 0;
    state->hit_pos = obj->xfm.pos;
    state->lifetime = (s16)objTvTimes((s32)params->lifetime_param * 6);
    state->owner_obj = params->owner_obj;

    hitInitObjectHit(
        jfgTwinkleObjAsF32Ptr(obj),
        (s16)(((s32)params->radius_param + 1) << 8),
        1,
        4,
        0,
        0,
        0,
        2.0f,
        2.0f,
        -1.0f,
        1.0f,
        0x11U
    );

    obj->initial_health = (s32)obj->hitbox->health;
    obj->track_light = trackLightAdd(
        obj->xfm.pos.x,
        obj->xfm.pos.y,
        obj->xfm.pos.z,
        JFG_TWINKLE_LIGHT_RADIUS,
        JFG_TWINKLE_LIGHT_INNER,
        0,
        0xE0,
        0xFF
    );
}

void TwinkleControl(OpaquePtr obj_raw, s32 dt) {
    JfgTwinkleObj *obj = obj_raw;
    JfgTwinkleState *state = obj->state;
    s16 health;

    runlinkSetDestructTimer(gMod130_twinkleinit_data_1, 2, 2);
    state->lifetime = (s16)(state->lifetime - dt);
    health = obj->hitbox->health;

    if ((state->lifetime > 0) &&
        (health > 0) &&
        (state->hit_state == 0U) &&
        (obj->initial_health == (s32)health)) {
        JfgTwinkleRayHit ray_hit;

        objMoveXYZ(obj, obj->vel.x, obj->vel.y, obj->vel.z);
        state->hit_state = (u8)trackNearestIntersection(
            jfgMod13PtrToWord(obj),
            &obj->hitbox->prev_pos,
            &obj->xfm.pos,
            &ray_hit,
            0,
            0
        );
        if (state->hit_state != 0U) {
            state->hit_pos = ray_hit.hit_pos;
            state->surface_flags = ray_hit.surface_flags;
            objMoveXYZ(
                obj,
                state->hit_pos.x - obj->xfm.pos.x,
                state->hit_pos.y - obj->xfm.pos.y,
                state->hit_pos.z - obj->xfm.pos.z
            );
            if (state->hit_state == JFG_TWINKLE_HIT_SURFACE) {
                f32 horiz = sqrtf((ray_hit.normal.z * ray_hit.normal.z) + (ray_hit.normal.x * ray_hit.normal.x));

                if (Arctanf(ray_hit.normal.y, horiz) < JFG_TWINKLE_FLOOR_PITCH_MAX) {
                    state->hit_state = JFG_TWINKLE_HIT_FLOOR;
                }
            }
        }
        if (obj->track_light != NULL) {
            trackLightMove(obj->track_light, obj->xfm.pos.x, obj->xfm.pos.y, obj->xfm.pos.z);
        }
        obj->part_trigger_flags = 3;
        partUpdateTriggers(obj, dt);
        return;
    }

    if (((state->surface_flags & JFG_TWINKLE_SURF_WATER_MASK) != 0) &&
        ((state->surface_flags & JFG_TWINKLE_SURF_SKY_MASK) == 0)) {
        JfgTwinkleImpactSetup setup;
        JfgTwinkleSpawnedObj *spawned;

        jfgMod13PlaySndXYZ(
            JFG_TWINKLE_SFX_SPLASH,
            obj->xfm.pos.x,
            obj->xfm.pos.y,
            obj->xfm.pos.z,
            JFG_TWINKLE_SFX_PRIORITY,
            NULL
        );
        setup.type_id = JFG_TWINKLE_IMPACT_OBJ_TYPE;
        setup.param_02 = JFG_TWINKLE_IMPACT_PARAM_02;
        setup.reserved_03 = 0U;
        setup.pos_x = (s16)(s32)state->hit_pos.x;
        setup.pos_y = (s16)(s32)state->hit_pos.y;
        setup.pos_z = (s16)(s32)state->hit_pos.z;
        setup.param_0A = JFG_TWINKLE_IMPACT_PARAM_0A;
        setup.scale = JFG_TWINKLE_IMPACT_SCALE;

        spawned = jfgTwinkleSpawnedFromPtr(objSetupObject(&setup.type_id, 1));
        if (spawned != NULL) {
            spawned->parent_def = NULL;
        }
    } else {
        jfgMod13PlaySndXYZ(
            JFG_TWINKLE_SFX_EXPLODE,
            obj->xfm.pos.x,
            obj->xfm.pos.y,
            obj->xfm.pos.z,
            JFG_TWINKLE_SFX_PRIORITY,
            NULL
        );
        explosionStart(
            2,
            (s16)(s32)obj->xfm.pos.x,
            (s16)(s32)obj->xfm.pos.y,
            (s16)(s32)obj->xfm.pos.z,
            0x64,
            0
        );
        squadsAddInterestingEvent(
            0,
            (s16)(s32)obj->xfm.pos.x,
            (s16)(s32)obj->xfm.pos.y,
            (s16)(s32)obj->xfm.pos.z,
            5U,
            1U,
            0x96U
        );
    }

    if (obj->track_light != NULL) {
        trackLightDelete(obj->track_light);
    }
    objFreeObject(obj);
}

void twisterInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgTwisterObj *obj = obj_raw;
    const JfgTwisterInitParams *params = params_raw;
    JfgTwisterState *state = obj->state;
    const f32 *orbit_radii = jfgTwisterOrbitRadiusTable();
    const f32 *hit_radii = jfgTwisterHitRadiusTable();
    s32 level_idx;
    f32 hit_radius;

    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = -params->speed;
    obj->rot.x = params->rot_x;
    obj->rot.z = 0;
    obj->rot.y = params->rot_y;
    mathOneFloatPY(&obj->rot.x, &obj->vel);

    level_idx = (s32)params->level_param - 1;
    if (level_idx < 0) {
        level_idx = 0;
    } else if (level_idx >= JFG_TWISTER_LEVEL_COUNT) {
        level_idx = JFG_TWISTER_LEVEL_COUNT - 1;
    }

    state->hit_state = 0U;
    state->hit_pos = obj->pos;
    state->lifetime = (s16)objTvTimes((s32)params->lifetime_param * 6);
    state->owner_obj = params->owner_obj;
    state->alpha_fade = (u8)(0xFE - level_idx);
    state->radius = orbit_radii[level_idx];

    hit_radius = hit_radii[level_idx];
    hitInitObjectHit(
        jfgTwisterObjAsF32Ptr(obj),
        (s16)((s32)params->level_param << 8),
        1,
        4,
        0,
        0,
        0,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        0x11U
    );

    obj->spin_phase = 0;
    obj->track_light = trackLightAdd(
        obj->pos.x,
        obj->pos.y,
        obj->pos.z,
        JFG_TWISTER_LIGHT_RADIUS,
        JFG_TWISTER_LIGHT_INNER,
        0x40,
        0x20,
        0xFF
    );
}

void twisterControl(OpaquePtr obj_raw, s32 dt) {
    JfgTwisterObj *obj = obj_raw;
    JfgTwisterState *state = obj->state;
    s32 should_free = 0;

    runlinkSetDestructTimer(gMod131_twisterdraw_data_1, 2, 2);

    if ((state->lifetime > 0) && (obj->hitbox->health > 0)) {
        f32 step_dt;

        obj->part_trigger_flags = 0;
        if ((u32)state->alpha_fade < JFG_TWISTER_ALPHA_MAX) {
            obj->part_trigger_flags = 4;
            state->alpha_fade = (u8)(state->alpha_fade + 1U);
        }

        step_dt = (dt >= (s32)state->lifetime) ? (f32)state->lifetime : (f32)dt;

        if (state->hit_state == 0U) {
            JfgTwinkleRayHit ray_hit;
            s32 next_phase;
            JfgTwisterTrail *trail;

            objMoveXYZ(obj, obj->vel.x * step_dt, obj->vel.y * step_dt, obj->vel.z * step_dt);
            if (obj->track_light != NULL) {
                trackLightMove(obj->track_light, obj->pos.x, obj->pos.y, obj->pos.z);
            }

            next_phase = obj->spin_phase + (dt << 11);
            obj->spin_phase = next_phase;
            trail = obj->trail;
            trail->offset_x = (s16)(s32)(Sinf((u32)next_phase) * (-state->radius));
            trail->neg_offset_x = (s16)(-trail->offset_x);
            obj->part_trigger_flags |= 3;

            if (state->owner_obj->obj_type == JFG_TWISTER_OBJ_PLAYER) {
                squadsAddInterestingEvent(
                    jfgMod13PtrToWord(obj),
                    (s16)(s32)obj->pos.x,
                    (s16)(s32)obj->pos.y,
                    (s16)(s32)obj->pos.z,
                    4U,
                    1U,
                    0U
                );
            }

            state->hit_state = (u8)trackNearestIntersection(
                jfgMod13PtrToWord(obj),
                &obj->hitbox->pos,
                &obj->pos,
                &ray_hit,
                0,
                0
            );
            if (state->hit_state != 0U) {
                state->hit_pos = ray_hit.hit_pos;
                state->surface_flags = ray_hit.surface_flags;
                objMoveXYZ(
                    obj,
                    state->hit_pos.x - obj->pos.x,
                    state->hit_pos.y - obj->pos.y,
                    state->hit_pos.z - obj->pos.z
                );
                if (((state->surface_flags & JFG_TWISTER_SURF_WATER_MASK) == 0) ||
                    ((state->surface_flags & JFG_TWISTER_SURF_SKY_MASK) != 0)) {
                    obj->part_trigger_flags |= 4;
                }
            } else {
                state->hit_pos = obj->pos;
            }
            state->lifetime = (s16)(state->lifetime - dt);
        } else {
            if ((state->surface_flags & JFG_TWISTER_SURF_SKY_MASK) != 0) {
                obj->part_trigger_flags |= 0x0C;
            } else if ((state->surface_flags & JFG_TWISTER_SURF_WATER_MASK) != 0) {
                obj->rot.y = 0;
                obj->part_trigger_flags |= 0x18;
                obj->rot.z = 0;
            } else {
                obj->part_trigger_flags |= 0x24;
            }
            should_free = 1;
        }
    } else {
        should_free = 1;
    }

    partUpdateTriggers(obj, 2);
    if (should_free != 0) {
        if (obj->track_light != NULL) {
            trackLightDelete(obj->track_light);
        }
        objFreeObject(obj);
    }
}

void twisterDraw(BytePtr *dl_cursor, s32 mtx_ptr_word, s32 vtx_ptr_word, OpaquePtr obj_raw) {
    JfgTwisterObj *obj = obj_raw;
    JfgTwisterState *state = obj->state;
    const JfgTwisterColorOverride *colors = jfgTwisterColorTable();
    s32 sprite_word = obj->model_inst_words[0];
    JfgTwisterDrawSpriteObj sprite_obj;
    s32 bolt_idx;

    runlinkSetDestructTimer(gMod131_twisterdraw_data_1, 2, 2);

    sprite_obj.rot.x = 0;
    sprite_obj.rot.y = 0;
    sprite_obj.rot.z = 0;
    sprite_obj.flags_06 = 0;
    sprite_obj.scale = state->radius * gMod131_twisterdraw_data_3;
    sprite_obj.sprite_param = 0.0f;

    for (bolt_idx = 0; bolt_idx < 2; bolt_idx++) {
        sprite_obj.pos.x = Sinf((u32)obj->spin_phase) * state->radius;
        if (bolt_idx == 0) {
            sprite_obj.pos.x = -sprite_obj.pos.x;
        }
        sprite_obj.pos.y = 0.0f;
        sprite_obj.pos.z = 0.0f;

        pointListRPYTransform(1, &obj->rot, &sprite_obj.pos, &sprite_obj.pos);
        sprite_obj.pos.x += obj->pos.x;
        sprite_obj.pos.y += obj->pos.y;
        sprite_obj.pos.z += obj->pos.z;

        sprSetIA2ColOverride(
            colors[bolt_idx].r0,
            colors[bolt_idx].g0,
            colors[bolt_idx].b0,
            colors[bolt_idx].r1,
            colors[bolt_idx].g1,
            colors[bolt_idx].b1
        );
        camDoSprite(
            dl_cursor,
            jfgMod13WordToS32Ptr(mtx_ptr_word),
            jfgMod13WordToBytePtrPtr(vtx_ptr_word),
            &sprite_obj,
            sprite_word,
            JFG_TWISTER_SPRITE_FLAGS,
            0xFFU
        );
    }

    sprClearIA2ColOverride();
    jfgTwisterEmitGfx(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgTwisterEmitGfx(dl_cursor, JFG_TWISTER_GFX_SETPRIMCOLOR, 0xFFFFFFFFU);
    jfgTwisterEmitGfx(dl_cursor, JFG_TWISTER_GFX_SETENVCOLOR, 0xFFFFFFFFU);
}

s32 osCartTest4_6105(s32 addr_offset) {
    s32 word_val;

    __osPiGetAccess();
    jfgCartTest4PiWaitReady();
    word_val = jfgCartTest4ReadWord(addr_offset);
    __osPiRelAccess();

    return (word_val == JFG_CART_TEST4_EXPECTED) ? 1 : 0;
}

void weatherInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    JfgWeatherObj *obj = obj_raw;
    const JfgWeatherInitParams *params = params_raw;
    f32 radius = (f32)params->radius;

    obj->radius_sq = radius * radius;
}

void weatherControl(OpaquePtr obj_raw, s32 dt) {
    JfgWeatherObj *obj = obj_raw;
    JfgTotemPlayerObj *player = jfgWeatherPlayerFromWord(objGetPlayerNo(0));

    (void)dt;

    if (player != NULL) {
        f32 dx = obj->xfm.pos.x - player->xfm.pos.x;
        f32 dz = obj->xfm.pos.z - player->xfm.pos.z;
        JfgWeatherDef *weather_def = obj->weather_def;

        if (((dx * dx) + (dz * dz)) <= obj->radius_sq) {
            changeWeather(
                (s32)weather_def->vel_x << 8,
                (s32)weather_def->vel_y << 8,
                (s32)weather_def->vel_z << 8,
                (s32)weather_def->density * 0x101,
                (s32)weather_def->alpha * 0x101,
                (s32)weather_def->duration
            );
        }
    }
}

void realReflectSurfaces(OpaquePtr track_raw) {
    JfgReflectTrackHeader *track_hdr = track_raw;
    s16 *surface_heights = jfgRealReflectSurfaceHeights();
    s32 block_idx;

    gMod137_realreflectcreatelist_bss_2 = 0;

    for (block_idx = 0; block_idx < (s32)track_hdr->block_count; block_idx++) {
        JfgReflectTrackBlock *block = &track_hdr->blocks[block_idx];
        s32 group_idx;

        for (group_idx = 0; group_idx < (s32)block->group_count; group_idx++) {
            JfgReflectTrackGroup *group = &block->groups[group_idx];

            if ((group->flags & JFG_REFLECT_SURF_FLAG_MASK) != 0) {
                s32 vtx_idx = (s32)block->tris[group->tri_start].vtx_idx_0 + (s32)group->vtx_base;
                s16 surf_y = block->vertices[vtx_idx].y;
                s32 count = gMod137_realreflectcreatelist_bss_2;
                s32 is_new = 1;
                s32 i;

                for (i = 0; i < count; i++) {
                    if (surface_heights[i] == surf_y) {
                        is_new = 0;
                    }
                }

                if (is_new != 0) {
                    surface_heights[count] = surf_y;
                    gMod137_realreflectcreatelist_bss_2 = count + 1;
                    if ((count + 1) >= JFG_REFLECT_MAX_SURFACES) {
                        return;
                    }
                }
            }
        }
    }
}

void realReflectCreateList(s32 obj_count, s32 obj_list_word) {
    OpaquePtr *obj_list = jfgRealReflectObjArrayFromWord(obj_list_word);
    JfgRealReflectEntry *entries = jfgRealReflectListEntries();
    s32 cam_word = jfgMod13PtrToWord(camGetPtr());
    s32 idx;

    gMod137_realreflectcreatelist_bss_3 = 0;

    for (idx = obj_count - 1; idx >= 0; idx--) {
        JfgRealReflectObj *obj = obj_list[idx];
        f32 surface_y = 0.0f;

        if (realreflectcreatelist_step_1(obj, cam_word, &surface_y) != 0) {
            s32 entry_idx = gMod137_realreflectcreatelist_bss_3;

            obj->defer_shadow = 1;
            entries[entry_idx].obj = obj;
            entries[entry_idx].surface_y = surface_y;
            gMod137_realreflectcreatelist_bss_3 = entry_idx + 1;
            if ((entry_idx + 1) >= JFG_REFLECT_MAX_OBJECTS) {
                break;
            }
        } else {
            obj->defer_shadow = 0;
        }
    }
}
