/* Mantis boss split-fog GFX, homing missile AI/thruster, and plasma bolt helpers. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b04.h"

void mantisSplitGfx(BytePtr *dl_cursor, OpaquePtr obj_raw, s32 part_index) {
    JfgMantisBossObj *boss = obj_raw;
    u8 flash_flags;

    if ((part_index < 0) || (part_index >= JFG_MANTIS_PART_COUNT)) {
        return;
    }

    flash_flags = boss->state->part_flash_flags[part_index];
    if ((flash_flags & JFG_MANTIS_FLASH_WHITE_BIT) != 0U) {
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETFOGCOLOR, JFG_MANTIS_FOG_FLASH_WHITE);
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_MOVEWORD_FOG, JFG_MANTIS_FOG_DEFAULT_RANGE);
    } else if ((flash_flags & JFG_MANTIS_FLASH_GREEN_BIT) != 0U) {
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETFOGCOLOR, JFG_MANTIS_FOG_FLASH_GREEN);
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_MOVEWORD_FOG, JFG_MANTIS_FOG_DEFAULT_RANGE);
    } else if ((flash_flags & JFG_MANTIS_FLASH_RED_BIT) != 0U) {
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETFOGCOLOR, JFG_MANTIS_FOG_FLASH_RED);
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_MOVEWORD_FOG, JFG_MANTIS_FOG_DEFAULT_RANGE);
    } else {
        s16 fog_near = 0;
        s16 fog_far = 0;
        s16 fog_max_near = 0;
        u8 fog_r = 0;
        u8 fog_g = 0;
        u8 fog_b = 0;
        u8 fog_wave_speed = 0;
        u32 fog_rgba;
        s32 fog_diff;
        u32 fog_mul;
        u32 fog_off;

        jfgMantisTrackGetFog(
            0,
            &fog_near,
            &fog_far,
            &fog_max_near,
            &fog_r,
            &fog_g,
            &fog_b,
            &fog_wave_speed
        );

        fog_rgba = ((u32)fog_r << 24) | ((u32)fog_g << 16) | ((u32)fog_b << 8) | 0xFFU;
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETFOGCOLOR, fog_rgba);

        fog_diff = (s32)fog_far - (s32)fog_near;
        fog_mul = (u32)(JFG_MANTIS_FOG_SCALE_NUM / fog_diff) & 0xFFFFU;
        fog_off = (u32)((((s32)fog_near * -0x100) + JFG_MANTIS_FOG_SCALE_NUM) / fog_diff) & 0xFFFFU;
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_MOVEWORD_FOG, (fog_mul << 16) | fog_off);
    }
}

void mantismissileInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgMantisMissileObj *obj = obj_raw;
    const JfgMantisMissileSetup *setup = setup_raw;
    JfgMantisMissileState *state = obj->state;
    const JfgMantisModel *model = obj->models[0]->model;
    const JfgMantisModelVtx *attach_vtx;
    f32 scale_unit = gMod067_mantismissilefree_data_37;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->rot_z = setup->rot_z;
    obj->scale = (f32)setup->scale_byte * scale_unit;
    obj->vel.x = 0.0f;
    obj->vel.y = (f32)setup->vel_y_byte * scale_unit;
    obj->vel.z = 0.0f;

    state->accel_blend = 0.0f;
    state->max_speed = (f32)setup->speed_u16 * scale_unit;
    state->turn_rate_x = setup->turn_rate_x;
    state->turn_rate_y = setup->turn_rate_y;
    state->ang_vel_x = 0;
    state->ang_vel_y = 0;
    state->ang_vel_z = 0;
    state->roll_rate = setup->roll_rate;
    state->target_obj = setup->target_obj;
    state->thruster_scale = 0.0f;
    state->tex_scroll_a = 0U;
    state->tex_scroll_b = 0U;

    attach_vtx = &model->vertices[model->attach_points[0].vtx_idx];
    state->cone = fxAllocateCone(
        attach_vtx->x,
        attach_vtx->y,
        attach_vtx->z,
        JFG_MANTIS_MISSILE_CONE_ROT_X,
        0,
        JFG_MANTIS_MISSILE_CONE_RADIUS,
        JFG_MANTIS_MISSILE_CONE_LENGTH,
        JFG_MANTIS_MISSILE_CONE_SEGS,
        JFG_MANTIS_MISSILE_CONE_TEX0,
        -1
    );

    state->mode = JFG_MANTIS_MISSILE_MODE_LAUNCH;
    state->lifetime = (u8)(setup->lifetime_ticks * JFG_MANTIS_LIFETIME_TICKS_MULT);
}

void mantismissileControl(s16 *obj_raw, s32 dt) {
    OpaquePtr obj_opaque = obj_raw;
    JfgMantisMissileObj *obj = obj_opaque;
    JfgMantisMissileState *state = obj->state;
    Vec3f prev_pos = obj->pos;
    s32 step;

    obj->runtime_flags = 0;

    switch (state->mode) {
    case JFG_MANTIS_MISSILE_MODE_LAUNCH: {
        f32 launch_drag = gMod067_mantismissilefree_data_38;

        for (step = 0; step < dt; step++) {
            obj->pos.x += obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->pos.z += obj->vel.z;
            obj->vel.x *= launch_drag;
            obj->vel.y *= launch_drag;
            obj->vel.z *= launch_drag;
        }

        obj->block_id = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);

        if ((gMod067_mantismissilefree_data_39 < obj->vel.y) &&
            (obj->vel.y < gMod067_mantismissilefree_data_40)) {
            state->mode = JFG_MANTIS_MISSILE_MODE_IGNITE;
            amSndPlayXYZ(
                JFG_MANTIS_MISSILE_SFX_IGNITE,
                jfgMantisF32ToS32Bits(obj->pos.x),
                obj->pos.y,
                jfgMantisF32ToS32Bits(obj->pos.z),
                JFG_MANTIS_MISSILE_SFX_FLAGS,
                NULL
            );
        }
        break;
    }

    case JFG_MANTIS_MISSILE_MODE_IGNITE:
        obj->runtime_flags |= JFG_MANTIS_MISSILE_FLAG_IGNITE;
        state->thruster_scale += (f32)dt * gMod067_mantismissilefree_data_41;
        if (state->thruster_scale > JFG_MANTIS_MISSILE_THRUSTER_MAX) {
            state->mode = JFG_MANTIS_MISSILE_MODE_HOMING;
            state->thruster_scale = JFG_MANTIS_MISSILE_THRUSTER_MAX;
        }
        break;

    case JFG_MANTIS_MISSILE_MODE_HOMING: {
        JfgMantisHitbox *target_hitbox = state->target_obj->hitbox;
        Vec3f target_pos = target_hitbox->pos;
        f32 thruster_damp;
        f32 thruster_target;
        JfgMantisTrackRayHit track_hit = {0};
        JfgMantisHitbox hit_ray = {0};
        BytePtr target_ptr;
        BytePtr hits_out = NULL;

        obj->runtime_flags |= JFG_MANTIS_MISSILE_FLAG_HOMING;

        for (step = 0; step < dt; step++) {
            f32 dx = obj->pos.x - target_pos.x;
            f32 dy = obj->pos.y - target_pos.y;
            f32 dz = obj->pos.z - target_pos.z;
            f32 horiz_dist = sqrtf((dx * dx) + (dz * dz));
            s32 yaw_diff = mathDiffAngle((s32)obj->rot_x, Arctanf(dx, dz));
            s32 yaw_step = (s32)((f32)state->turn_rate_x * state->accel_blend);
            s32 pitch_diff;
            s32 pitch_step;

            if ((yaw_diff < 0) && (yaw_diff >= -(JFG_MANTIS_MISSILE_TURN_LIMIT - 1))) {
                state->ang_vel_x = (s16)(state->ang_vel_x + (((-yaw_step - (s32)state->ang_vel_x) * 5) >> 6));
            } else if ((yaw_diff > 0) && (yaw_diff < JFG_MANTIS_MISSILE_TURN_LIMIT)) {
                state->ang_vel_x = (s16)(state->ang_vel_x + (((yaw_step - (s32)state->ang_vel_x) * 5) >> 6));
            } else {
                state->ang_vel_x = (s16)(state->ang_vel_x - (state->ang_vel_x >> 3));
            }
            obj->rot_x = (s16)(obj->rot_x + state->ang_vel_x);

            pitch_diff = mathDiffAngle((s32)obj->rot_y, -Arctanf(dy, horiz_dist));
            pitch_step = (s32)((f32)state->turn_rate_y * state->accel_blend);

            if ((pitch_diff < 0) && (pitch_diff >= -(JFG_MANTIS_MISSILE_TURN_LIMIT - 1))) {
                state->ang_vel_y = (s16)(state->ang_vel_y + ((-pitch_step - (s32)state->ang_vel_y) >> 3));
            } else if ((pitch_diff > 0) && (pitch_diff < JFG_MANTIS_MISSILE_TURN_LIMIT)) {
                state->ang_vel_y = (s16)(state->ang_vel_y + ((pitch_step - (s32)state->ang_vel_y) >> 3));
            } else {
                state->ang_vel_y = (s16)(state->ang_vel_y - (state->ang_vel_y >> 3));
            }
            obj->rot_y = (s16)(obj->rot_y + state->ang_vel_y);

            state->ang_vel_z = (s16)(state->ang_vel_z + (((s32)state->roll_rate - (s32)state->ang_vel_z) >> 4));
            state->accel_blend += (1.0f - state->accel_blend) * 0.125f;
            obj->rot_z = (s16)(obj->rot_z + state->ang_vel_z);

            obj->vel.z = -(state->accel_blend * state->max_speed);
            mathOneFloatPY(&obj->rot_x, &obj->vel);
            objMoveXYZ(obj_opaque, obj->vel.x, obj->vel.y, obj->vel.z);
        }

        state->tex_scroll_a = (u8)(state->tex_scroll_a + (u8)(dt << 4));
        thruster_damp = Powerf(gMod067_mantismissilefree_data_42, dt);
        thruster_target = 1.0f + (0.25f * Sinf((u32)state->tex_scroll_a << 8));
        state->thruster_scale += (thruster_target - state->thruster_scale) * (1.0f - thruster_damp);

        if (trackNearestIntersection(jfgMantisObjAddrWord(obj_opaque), &prev_pos, &obj->pos, &track_hit, 0, 0) != 0) {
            objMoveXYZ(
                obj_opaque,
                track_hit.hit_pos.x - obj->pos.x,
                track_hit.hit_pos.y - obj->pos.y,
                track_hit.hit_pos.z - obj->pos.z
            );
            state->mode = JFG_MANTIS_MISSILE_MODE_EXPLODE;
        }

        hit_ray.pos = obj->pos;
        hit_ray.prev_pos = prev_pos;
        hit_ray.radius_xz = obj->scale * JFG_MANTIS_MISSILE_HIT_RADIUS;
        hit_ray.radius_y = obj->scale * JFG_MANTIS_MISSILE_HIT_RADIUS;
        target_ptr = jfgMantisTargetAsBytePtr(state->target_obj);

        if (hitVectorCheck(
                jfgMantisObjAsF32Ptr(obj_opaque),
                jfgMantisHitboxAsS32Ptr(&hit_ray),
                1,
                &target_ptr,
                &hits_out,
                NULL
            ) != 0) {
            target_hitbox->health_06 = (s16)(target_hitbox->health_06 - JFG_MANTIS_MISSILE_DAMAGE);
            state->mode = JFG_MANTIS_MISSILE_MODE_EXPLODE;
        }

        if (dt < (s32)state->lifetime) {
            state->lifetime = (u8)((s32)state->lifetime - dt);
        } else {
            state->mode = JFG_MANTIS_MISSILE_MODE_EXPLODE;
        }
        break;
    }

    case JFG_MANTIS_MISSILE_MODE_EXPLODE:
        amSndPlayXYZ(
            JFG_MANTIS_MISSILE_SFX_EXPLODE,
            jfgMantisF32ToS32Bits(obj->pos.x),
            obj->pos.y,
            jfgMantisF32ToS32Bits(obj->pos.z),
            JFG_MANTIS_MISSILE_SFX_FLAGS,
            NULL
        );
        explosionStart(
            JFG_MANTIS_MISSILE_EXP_TYPE,
            (s16)(s32)obj->pos.x,
            (s16)(s32)obj->pos.y,
            (s16)(s32)obj->pos.z,
            JFG_MANTIS_MISSILE_EXP_SCALE,
            0
        );
        objFreeObject(obj_opaque);
        break;
    }

    if ((state->cone != NULL) && (state->thruster_scale > 0.0f)) {
        s32 light_intensity = 0;

        if (state->thruster_scale > JFG_MANTIS_MISSILE_LIGHT_THRESH) {
            light_intensity = (s32)((state->thruster_scale - JFG_MANTIS_MISSILE_LIGHT_THRESH) *
                                    JFG_MANTIS_MISSILE_LIGHT_SCALE);
        }

        if ((obj->light_slot != NULL) && (*obj->light_slot != NULL)) {
            (*obj->light_slot)->intensity = (u8)light_intensity;
        }

        state->tex_scroll_b = (u8)(state->tex_scroll_b + (u8)(dt << 4));
        fxMakeConeTextureCoords(state->cone, (s16)((u16)state->tex_scroll_b << 8));
        fxMakeConeLength(
            state->cone,
            (s16)(s32)(state->thruster_scale * JFG_MANTIS_MISSILE_CONE_LENGTH),
            0xFF
        );
    }

    partUpdateTriggers(obj_opaque, dt);
}

void mantismissileDrawThruster(BytePtr *dl_cursor, OpaquePtr obj_raw) {
    JfgMantisMissileObj *obj = obj_raw;
    JfgMantisMissileState *state = obj->state;

    if ((state->cone != NULL) && (state->thruster_scale > 0.0f)) {
        /* TODO: binary passes mtx_cursor in $a1 into camPushModelMtx; game_api.h omits mtx_cursor here. */
        camPushModelMtx(dl_cursor, NULL, jfgMantisObjAddrWord(obj_raw), 1.0f, 0.0f);
        fxDrawCone(dl_cursor, state->cone, JFG_MANTIS_MISSILE_CONE_MODE, 0xFF);
        camRestoreModelMtx(dl_cursor);
    }
}

void mantismissileFree(OpaquePtr obj_raw) {
    JfgMantisMissileObj *obj = obj_raw;
    JfgMantisMissileState *state = obj->state;

    if (state->cone != NULL) {
        fxFreeCone(jfgMantisConeAsS32Ptr(state->cone));
    }
}

void mantisboltInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgMantisBoltObj *obj = obj_raw;
    const JfgMantisBoltSetup *setup = setup_raw;
    JfgMantisBoltState *state = obj->state;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->vel.z = -setup->speed;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    obj->scale = setup->scale;
    state->lifetime = (s16)((s32)setup->lifetime_ticks * JFG_MANTIS_LIFETIME_TICKS_MULT);
    state->owner = setup->owner;
    state->hit_ground = 0U;
    state->damage = setup->damage;

    hitInitObjectHit(
        jfgMantisObjAsF32Ptr(obj_raw),
        (s16)(((u16)setup->damage) << 8),
        JFG_MANTIS_BOLT_HIT_SHAPE_SPHERE,
        JFG_MANTIS_BOLT_HIT_GROUP,
        0,
        0,
        0,
        JFG_MANTIS_BOLT_HIT_RADIUS_XZ,
        JFG_MANTIS_BOLT_HIT_RADIUS_Y,
        JFG_MANTIS_BOLT_HIT_MASS,
        1.0f,
        JFG_MANTIS_BOLT_HIT_FLAGS
    );
}

void mantisboltControl(s16 *obj_raw, s32 dt) {
    OpaquePtr obj_opaque = obj_raw;
    JfgMantisBoltObj *obj = obj_opaque;
    JfgMantisBoltState *state = obj->state;
    f32 dt_f = (f32)dt;
    Vec3f prev_pos;
    f32 radius;
    JfgMantisTrackIntersectHit hit_info;

    if ((obj->hitbox->health_06 <= 0) || (state->hit_ground != 0U)) {
        explosionStart(
            JFG_MANTIS_BOLT_EXP_TYPE,
            (s16)(s32)obj->pos.x,
            (s16)(s32)obj->pos.y,
            (s16)(s32)obj->pos.z,
            JFG_MANTIS_BOLT_EXP_SCALE,
            0
        );
        objFreeObject(obj_opaque);
        return;
    }

    state->lifetime = (s16)(state->lifetime - dt);
    if (state->lifetime < 0) {
        objFreeObject(obj_opaque);
        return;
    }

    obj->rot_z = (s16)(obj->rot_z + (dt << 12));
    prev_pos = obj->pos;
    objMoveXYZ(obj_opaque, obj->vel.x * dt_f, obj->vel.y * dt_f, obj->vel.z * dt_f);

    radius = obj->hitbox->radius_xz;
    trackMakePolylist(
        1.0f,
        &prev_pos,
        &obj->pos,
        &radius,
        JFG_MANTIS_BOLT_POLY_EXCLUDE,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (trackGetIntersect(jfgMantisObjAddrWord(obj_opaque), &prev_pos, &obj->pos, radius, 1U, &hit_info) != 0) {
        state->hit_ground = 1U;
    }
}

void mantisboltDraw(BytePtr *dl_cursor, s32 mtx_cursor, OpaquePtr obj_raw) {
    JfgMantisBoltObj *obj = obj_raw;
    JfgMantisBoltState *state = obj->state;
    s32 tex_idx = (state->damage == 2U) ? 0 : 1;
    s16 saved_rot_z = obj->rot_z;
    Vec3f saved_pos = obj->pos;
    f32 saved_scale = obj->scale;
    f32 trail_scale = JFG_MANTIS_BOLT_TRAIL_SCALE_0;
    s32 prim_primary = 0xFF;
    s32 prim_secondary = 0;
    s32 prim_alpha = JFG_MANTIS_BOLT_PRIM_ALPHA_STEP;
    u32 vtx_addr = jfgMantisRawAddrU32(&gMod067_mantismissilefree_data_11);
    u32 tri_addr = jfgMantisRawAddrU32(&gMod067_mantismissilefree_data_10);
    u32 vtx_cmd_word0 = JFG_MANTIS_GFX_VTX_BASE | (((vtx_addr & 6U) << 16) | JFG_MANTIS_GFX_VTX_BOLT_HDR);
    s32 step;

    obj->pos.x -= JFG_MANTIS_BOLT_TRAIL_BACK_STEPS * obj->vel.x;
    obj->pos.y -= JFG_MANTIS_BOLT_TRAIL_BACK_STEPS * obj->vel.y;
    obj->pos.z -= JFG_MANTIS_BOLT_TRAIL_BACK_STEPS * obj->vel.z;

    texDPTextureX(dl_cursor, obj->textures[tex_idx], JFG_MANTIS_BOLT_TEX_MODE, 0);

    for (step = 0; step < JFG_MANTIS_BOLT_TRAIL_COUNT; step++) {
        u32 prim_rgba;

        obj->scale = trail_scale * saved_scale;
        camPushModelMtx(dl_cursor, jfgMantisMtxWordPtr(mtx_cursor), jfgMantisObjAddrWord(obj_raw), 1.0f, 0.0f);

        if (tex_idx == 0) {
            prim_rgba = 0xFF000000U | (((u32)prim_primary & 0xFFU) << 8) | ((u32)prim_alpha & 0xFFU);
        } else {
            prim_rgba = (((u32)prim_primary & 0xFFU) << 16) |
                        (((u32)prim_secondary & 0xFFU) << 8) |
                        ((u32)prim_alpha & 0xFFU);
        }

        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETPRIMCOLOR, prim_rgba);
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETENVCOLOR, 0xFFFFFFFFU);
        jfgMantisEmitGfxCmd(dl_cursor, vtx_cmd_word0, vtx_addr);
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_TRI_BOLT, tri_addr);
        jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_RDPPIPESYNC, 0U);
        camPopModelMtx(dl_cursor);

        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        obj->rot_z = (s16)(obj->rot_z + JFG_MANTIS_BOLT_TRAIL_ROLL_STEP);
        trail_scale += JFG_MANTIS_BOLT_TRAIL_SCALE_STEP;
        prim_primary -= JFG_MANTIS_BOLT_PRIM_COLOR_STEP;
        prim_secondary += JFG_MANTIS_BOLT_PRIM_COLOR_STEP;
        prim_alpha += JFG_MANTIS_BOLT_PRIM_ALPHA_STEP;
    }

    jfgMantisEmitGfxCmd(dl_cursor, JFG_MANTIS_GFX_SETPRIMCOLOR, 0xFFFFFFFFU);
    obj->rot_z = saved_rot_z;
    obj->pos = saved_pos;
    obj->scale = saved_scale;
}
