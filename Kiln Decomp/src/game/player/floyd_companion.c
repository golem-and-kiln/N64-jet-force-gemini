/* Water bubble, invisibility pickup, shockwave, explosion sprite, and radial knockback helpers. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b00.h"

void waterbubbleControl(OpaquePtr obj_raw, s32 dt) {
    JfgWaterBubbleObj *obj = obj_raw;
    JfgWaterBubbleState *bubble = obj->state;
    OpaquePtr cam_list_raw = camGetListPtr();
    const JfgBubbleCamEntry *cam = cam_list_raw;
    f32 dt_f = (f32)dt;

    if ((cam->pos.y - bubble->water_surface_y) > 0.0f) {
        obj->flags_06 = (s16)(obj->flags_06 | JFG_BUBBLE_FLAG_ABOVE_CAM);
    } else {
        obj->flags_06 = (s16)(obj->flags_06 & JFG_BUBBLE_FLAG_CLEAR_MASK);
    }

    if (bubble->scale_progress < 1.0f) {
        bubble->scale_progress += dt_f * gEngineDataVar_661;
        if (bubble->scale_progress >= 1.0f) {
            bubble->scale_progress = 1.0f;
        }
        obj->scale = bubble->target_scale * bubble->scale_progress;
        return;
    }

    objMoveXYZ(obj, obj->velocity.x * dt_f, obj->velocity.y * dt_f, obj->velocity.z * dt_f);
    obj->velocity.y += (bubble->target_vel_y - obj->velocity.y) * (1.0f - Powerf(gEngineDataVar_662, dt));

    if (bubble->water_surface_y < obj->pos.y) {
        obj->pos.y = bubble->water_surface_y;
        obj->pop_flag = 1;
        partUpdateTriggers(obj, JFG_BUBBLE_TRIGGER_POP);
        objFreeObject(obj);
    }
}

void invisibilityInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgInvisibilityObj *obj = obj_raw;
    const JfgInvisibilityDef *def = def_raw;

    obj->duration_ticks = (s16)((s32)def->duration_secs * JFG_INVIS_SECS_TO_TICKS);
    obj->cooldown_timer = 0;
    obj->fade_alpha = JFG_INVIS_ALPHA_MAX;
    obj->respawn_ticks = (s16)((s32)def->respawn_secs * JFG_INVIS_SECS_TO_TICKS);
}

void invisibilityControl(OpaquePtr obj_raw, s16 dt) {
    JfgInvisibilityObj *obj = obj_raw;
    JfgHitPlayerObj *hit_players[JFG_INVIS_MAX_HIT_PLAYERS] = {0};
    s32 hit_count;
    s32 i;

    hit_count = hitPlayer(
        obj->pos.x,
        obj->pos.y,
        obj->pos.z,
        JFG_INVIS_HIT_RADIUS,
        0,
        jfgHitPlayersToWord(hit_players)
    );

    if (obj->fade_alpha == 0) {
        obj->cooldown_timer = (s16)(obj->cooldown_timer - dt);
        if (obj->cooldown_timer <= 0) {
            obj->cooldown_timer = 0;
            if (hit_count == 0) {
                obj->fade_alpha = dt;
            }
        }
        return;
    }

    obj->fade_alpha = (s16)(obj->fade_alpha + (dt * JFG_INVIS_FADE_RATE_SHIFT));
    if (obj->fade_alpha >= (JFG_INVIS_ALPHA_MAX + 1)) {
        obj->fade_alpha = JFG_INVIS_ALPHA_MAX;
    }

    for (i = 0; i < hit_count; i++) {
        JfgInvisPlayerState *player_state = hit_players[i]->state;

        if (player_state->invis_timer == 0) {
            player_state->invis_timer = obj->duration_ticks;
            obj->cooldown_timer = obj->respawn_ticks;
            if (obj->cooldown_timer != 0) {
                obj->fade_alpha = 0;
            } else {
                objFreeObject(obj);
            }
            amSndPlay(JFG_INVIS_SND_PICKUP, NULL);
            jfgInvisRunlinkNotify(player_state);
        }
    }
}

void shockwaveStart(
    s16 pos_x,
    s16 pos_y,
    s16 pos_z,
    f32 inner_radius,
    f32 outer_radius,
    f32 inner_vel,
    f32 outer_vel,
    s16 delay_ticks,
    u8 fade_rate
) {
    JfgShockwaveSetupDesc setup = {0};

    setup.type_id = JFG_SHOCKWAVE_OBJ_TYPE;
    setup.size_flags = JFG_SHOCKWAVE_SIZE_FLAGS;
    setup.pos_x = pos_x;
    setup.pos_y = pos_y;
    setup.pos_z = pos_z;
    setup.inner_radius = (s16)(s32)(inner_radius * gEngineDataVar_665);
    setup.outer_radius = (s16)(s32)(outer_radius * gEngineDataVar_665);
    setup.inner_vel = (s16)(s32)(inner_vel * gEngineDataVar_665);
    setup.outer_vel = (s16)(s32)(outer_vel * gEngineDataVar_665);
    setup.delay_ticks = delay_ticks;
    setup.fade_rate = (u16)fade_rate;

    objSetupObject(&setup.type_id, 1);
}

void shockwaveInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgShockwaveObj *obj = obj_raw;
    const JfgShockwaveSetupDesc *def = def_raw;
    JfgShockwaveState *state = obj->state;
    s32 i;

    if (gEngineDataVar_107 != 0U) {
        f32 *sin_cos_table = &gEngineStateVar_157;
        s32 angle = 0;

        for (i = 0; i < JFG_SHOCKWAVE_NUM_SEGMENTS; i++) {
            sin_cos_table[(i * 2) + 0] = Sinf((u32)angle);
            sin_cos_table[(i * 2) + 1] = Cosf(angle);
            angle += JFG_SHOCKWAVE_ANGLE_STEP;
        }
        gEngineDataVar_107 = 0U;
    }

    for (i = 0; i < JFG_SHOCKWAVE_RING_VERTS; i++) {
        state->mesh.verts[i].y = 0;
        state->mesh.verts[i].r = JFG_SHOCKWAVE_DEFAULT_RGBA;
        state->mesh.verts[i].g = JFG_SHOCKWAVE_DEFAULT_RGBA;
        state->mesh.verts[i].b = JFG_SHOCKWAVE_DEFAULT_RGBA;
        state->mesh.verts[i].a = JFG_SHOCKWAVE_DEFAULT_RGBA;
    }

    obj->rot_y = def->rot_y;
    state->outer_radius = (f32)def->outer_radius * gEngineDataVar_666;
    state->inner_radius = (f32)def->inner_radius * gEngineDataVar_666;
    state->inner_vel = (f32)def->inner_vel * gEngineDataVar_666;
    state->outer_vel = (f32)def->outer_vel * gEngineDataVar_666;
    state->inner_accel = (f32)def->inner_accel * gEngineDataVar_666;
    state->outer_accel = (f32)def->outer_accel * gEngineDataVar_666;
    state->delay_ticks = def->delay_ticks;
    state->fade_rate = def->fade_rate;
    state->texture = texLoadTexture((s32)def->tex_id);
    state->buf_index = 0U;
    state->tex_anim_frame = 0;
    state->alpha_fixed = (u16)((u32)def->initial_alpha << JFG_SHOCKWAVE_ALPHA_SHIFT);
    state->tex_anim_timer = 0;
    initColourCycle(&state->cycle_inner, (s32)def->cycle_id_inner);
    initColourCycle(&state->cycle_outer, (s32)def->cycle_id_outer);
    obj->anim_timer = 0;
}

void shockwaveControl(f32 obj_bits_raw, OpaquePtr dt_raw) {
    /* TODO: game_api.h types shockwaveControl as (f32, OpaquePtr); binary ABI receives (OpaquePtr obj, s32 dt) in $a0/$a1. */
    JfgShockwaveObj *obj = jfgShockwaveF32BitsToObj(obj_bits_raw);
    s32 dt = jfgShockwaveOpaqueToS32(dt_raw);
    JfgShockwaveState *state = obj->state;
    f32 dt_f = (f32)dt;
    const f32 *sin_cos_table = &gEngineStateVar_157;
    JfgShockwaveSegPair *seg_pairs;
    JfgShockwaveTri *tris;
    f32 clamped_inner;
    s32 tex_span;
    f32 u_offset;
    f32 u_center;
    s16 u_pos;
    s16 u_neg;
    s32 i;

    state->inner_radius += state->inner_vel * dt_f;
    state->outer_radius += state->outer_vel * dt_f;

    for (i = 0; i < dt; i++) {
        state->inner_vel *= state->inner_accel;
        state->outer_vel *= state->outer_accel;
    }

    if (state->delay_ticks > 0) {
        state->delay_ticks = (s16)(state->delay_ticks - dt);
    } else {
        s32 fade_delta = (s32)state->fade_rate * dt;

        if (fade_delta < (s32)state->alpha_fixed) {
            state->alpha_fixed = (u16)((s32)state->alpha_fixed - fade_delta);
        } else {
            objFreeObject(obj);
            return;
        }
    }

    updateColourCycle(&state->cycle_inner, dt);
    updateColourCycle(&state->cycle_outer, dt);

    clamped_inner = state->inner_radius;
    if (clamped_inner < 0.0f) {
        clamped_inner = 0.0f;
    }

    seg_pairs = state->mesh.rings[state->buf_index];
    for (i = 0; i < JFG_SHOCKWAVE_NUM_SEGMENTS; i++) {
        f32 sin_val = sin_cos_table[(i * 2) + 0];
        f32 cos_val = sin_cos_table[(i * 2) + 1];

        seg_pairs[i].inner.x = (s16)(s32)(sin_val * clamped_inner);
        seg_pairs[i].outer.x = (s16)(s32)(sin_val * state->outer_radius);
        seg_pairs[i].inner.z = (s16)(s32)(cos_val * clamped_inner);
        seg_pairs[i].outer.z = (s16)(s32)(cos_val * state->outer_radius);
    }

    tex_span = (s32)state->texture->width - 1;
    u_offset = (state->inner_radius / state->outer_radius) * (f32)(tex_span * JFG_SHOCKWAVE_UV_HALF_SCALE);
    u_center = (f32)(tex_span * JFG_SHOCKWAVE_UV_CENTER_SCALE);
    u_pos = (s16)(s32)(u_center + u_offset);
    u_neg = (s16)(s32)(u_center - u_offset);

    gEngineStateVar_101 = u_pos;
    gEngineStateVar_102 = u_neg;

    tris = jfgGetShockwaveTris();
    tris[0].tex_coords[4] = u_pos;
    tris[1].tex_coords[2] = u_neg;
    tris[1].tex_coords[4] = u_pos;
    tris[2].tex_coords[4] = u_neg;

    for (i = 0; i < 8; i++) {
        s32 base = 3 + (i * 2);

        if ((i & 1) == 0) {
            tris[base].tex_coords[2] = u_pos;
            tris[base].tex_coords[4] = u_neg;
            tris[base + 1].tex_coords[4] = u_pos;
        } else {
            tris[base].tex_coords[2] = u_neg;
            tris[base].tex_coords[4] = u_pos;
            tris[base + 1].tex_coords[4] = u_neg;
        }
    }

    texAnimateTexture(state->texture, &state->tex_anim_frame, &state->tex_anim_timer, dt);
    state->buf_index ^= 1U;
}

void expspriteInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgExpSpriteObj *obj = obj_raw;
    const JfgExpSpriteDef *def = def_raw;
    JfgExpSpriteState *state = obj->state;

    texFreeSprite(*obj->sprite_slot);
    *obj->sprite_slot = texLoadSprite((s32)def->sprite_id, 0);

    obj->scale = (f32)def->scale_u16 * gEngineDataVar_667;
    state->dir_x = def->vel_x;
    state->dir_y = def->vel_y;
    state->dir_z = def->vel_z;
    state->alpha = 0U;
    state->elapsed_frames = 0;
    state->def = def_raw;
    state->anim_flags = def->anim_flags;
    obj->anim_timer = 0;

    initColourCycle(&state->cycle_prim, (s32)def->cycle_id_prim);
    initColourCycle(&state->cycle_env, (s32)def->cycle_id_env);
}

void expspriteControl(OpaquePtr obj_raw, s32 dt) {
    JfgExpSpriteObj *obj = obj_raw;
    JfgExpSpriteState *state = obj->state;
    BytePtr sprite = *obj->sprite_slot;
    const JfgExpSpriteDef *def = state->def;
    s32 anim_dir = 1;

    if (sprite == NULL) {
        objFreeObject(obj);
        return;
    }

    state->elapsed_frames = (s16)(state->elapsed_frames + dt);
    if (state->elapsed_frames >= def->hold_frames) {
        s32 fade_delta = dt * (s32)def->fade_out_rate;

        if (fade_delta < (s32)state->alpha) {
            state->alpha = (u8)((s32)state->alpha - fade_delta);
        } else {
            objFreeObject(obj);
            return;
        }
    } else if ((s32)state->alpha < JFG_EXPSPRITE_ALPHA_MAX) {
        s32 next_alpha = ((s32)state->alpha + (dt * (s32)def->fade_in_rate)) & 0xFFFF;

        if (next_alpha >= (JFG_EXPSPRITE_ALPHA_MAX + 1)) {
            next_alpha = JFG_EXPSPRITE_ALPHA_MAX;
        }
        state->alpha = (u8)next_alpha;
    }

    obj->rot_z = (s16)(obj->rot_z + (dt * (s32)def->rot_z_speed));
    obj->alpha = state->alpha;

    updateColourCycle(&state->cycle_prim, dt);
    updateColourCycle(&state->cycle_env, dt);
    texAnimateSprite(sprite, &anim_dir, (s32)state->anim_flags, &obj->anim_frame, dt);
}

void player_helper_23(
    OpaquePtr blast_raw,
    f32 dist,
    f32 dx,
    f32 dy,
    f32 dz,
    f32 *out_vx,
    f32 *out_vy,
    f32 *out_vz
) {
    const JfgKnockbackBlast *blast = blast_raw;
    f32 len_sq = (dx * dx) + (dy * dy) + (dz * dz);
    f32 scale = len_sq;

    if (len_sq != 0.0f) {
        f32 inv_len = 1.0f / sqrtf(len_sq);
        f32 impulse = Cosf((s32)(blast->inv_radius_angle * dist)) * (gEngineDataVar_670 * blast->damage);

        if (impulse < 1.0f) {
            impulse = 1.0f;
        }
        scale = inv_len * impulse;
    }

    *out_vx = dx * scale;
    *out_vy = dy * scale;
    *out_vz = dz * scale;

    if (*out_vy >= 0.0f) {
        if (*out_vy < JFG_KNOCKBACK_MIN_ABS_Y) {
            *out_vy = JFG_KNOCKBACK_MIN_ABS_Y;
        }
    } else if (*out_vy > -JFG_KNOCKBACK_MIN_ABS_Y) {
        *out_vy = -JFG_KNOCKBACK_MIN_ABS_Y;
    }
}

s16 player_helper_24(OpaquePtr pos_raw, OpaquePtr target_raw, f32 max_dist) {
    /* TODO: game_api.h types player_helper_24 return as s16; binary returns f32 best_dist in $f0. */
    const Vec3f *origin = pos_raw;
    const JfgHitboxTarget *target = target_raw;
    const JfgSubHitbox *sub_box;
    s16 remaining;
    f32 best_dist = max_dist;

    if (target->sub_hitbox_count == 0) {
        remaining = 1;
        sub_box = NULL;
    } else {
        sub_box = target->sub_hitboxes;
        remaining = target->sub_hitbox_count;
    }

    while (remaining != 0) {
        f32 cx;
        f32 cy;
        f32 cz;
        f32 rad;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist;

        remaining = (s16)(remaining - 1);
        if (sub_box == NULL) {
            cx = target->pos.x;
            cy = target->pos.y;
            cz = target->pos.z;
            rad = target->radius;
        } else {
            cx = sub_box->pos.x;
            cy = sub_box->pos.y;
            cz = sub_box->pos.z;
            rad = sub_box->radius;
            sub_box++;
        }

        dx = cx - origin->x;
        dy = cy - origin->y;
        dz = cz - origin->z;
        dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz)) - rad;
        if (dist < best_dist) {
            best_dist = dist;
        }
    }

    if (best_dist < 0.0f) {
        best_dist = 0.0f;
    }

    return (s16)best_dist;
}
