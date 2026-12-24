/* Collision hit-model lifecycle, player proximity/kill tracking, and bounding-box transform helpers. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b08.h"

void menu_helper_21(OpaquePtr obj_raw, OpaquePtr ray_raw, f32 start_x, f32 start_y, f32 start_z, f32 end_x, f32 end_y, f32 end_z) {
    JfgHitEntity *obj = obj_raw;
    Wave3bMenuRenderJfgHitRayQueryV2 *ray = ray_raw;
    f32 dx_start = start_x - ray->start.x;
    f32 dy_start = start_y - ray->start.y;
    f32 dz_start = start_z - ray->start.z;
    f32 dx_end = end_x - ray->end.x;
    f32 dy_end = end_y - ray->end.y;
    f32 dz_end = end_z - ray->end.z;

    ray->start.x += dx_start;
    ray->start.y += dy_start;
    ray->start.z += dz_start;
    ray->end.x += dx_end;
    ray->end.y += dy_end;
    ray->end.z += dz_end;

    if (obj->obj_type == JFG_HIT_OBJ_TYPE_RAY) {
        JfgHitRayState *ray_state = obj->state_ptr;

        ray_state->end.x += dx_end;
        ray_state->end.y += dy_end;
        ray_state->end.z += dz_end;
        ray_state->start.x += dx_start;
        ray_state->start.y += dy_start;
        ray_state->start.z += dz_start;
    }

    /* Preserves original ROM behavior: adds dx_end to all three object position axes. */
    obj->xfm.pos.x += dx_end;
    obj->xfm.pos.y += dx_end;
    obj->xfm.pos.z += dx_end;

    if (obj->block_id == -1) {
        obj->block_id = trackGetBlock(obj->xfm.pos.x, obj->xfm.pos.y, obj->xfm.pos.z);
    } else {
        s32 pos_x = (s32)obj->xfm.pos.x;
        s32 pos_y = (s32)obj->xfm.pos.y;
        s32 pos_z = (s32)obj->xfm.pos.z;
        const Wave3bMenuRenderJfgHitBox16 *bounds = hitGetBlockBounds(obj->block_id);

        if ((bounds == NULL) ||
            (bounds->max_x < pos_x) || (pos_x < bounds->min_x) ||
            (bounds->max_y < pos_y) || (pos_y < bounds->min_y) ||
            (bounds->max_z < pos_z) || (pos_z < bounds->min_z)) {
            obj->block_id = trackGetBlock(obj->xfm.pos.x, obj->xfm.pos.y, obj->xfm.pos.z);
        }
    }
}

s32 hitPlayer(f32 x, f32 y, f32 z, f32 radius, s32 ignore_y, s32 out_players_addr) {
    f32 distances[JFG_HIT_MAX_CANDIDATES];
    JfgHitEntity **out_players = hitEntityArrayFromWord(out_players_addr);
    s32 player_count = 0;
    JfgHitEntity **player_list = hitGetPlayerList(&player_count);
    f32 radius_sq = radius * radius;
    s32 hit_count = 0;
    s32 i;
    s32 pass;

    for (i = 0; i < player_count; i++) {
        JfgHitEntity *player = player_list[i];
        const JfgHitPlayerState *player_state = player->state_ptr;

        if ((player_state != NULL) && (player_state->player_idx >= 0) && (player_state->player_idx < JFG_HIT_MAX_PLAYERS)) {
            f32 dx = player->xfm.pos.x - x;
            f32 dz = player->xfm.pos.z - z;
            f32 dist_sq = (dx * dx) + (dz * dz);

            if (ignore_y == 0) {
                f32 dy = player->xfm.pos.y - y;
                dist_sq += dy * dy;
            }
            if ((dist_sq < radius_sq) && (hit_count < JFG_HIT_MAX_CANDIDATES)) {
                distances[hit_count] = sqrtf(dist_sq);
                out_players[hit_count] = player;
                hit_count++;
            }
        }
    }

    for (pass = hit_count - 1; pass > 0; pass--) {
        for (i = 0; i < pass; i++) {
            if (distances[i + 1] < distances[i]) {
                f32 swap_dist = distances[i];
                JfgHitEntity *swap_player = out_players[i];

                distances[i] = distances[i + 1];
                distances[i + 1] = swap_dist;
                out_players[i] = out_players[i + 1];
                out_players[i + 1] = swap_player;
            }
        }
    }

    return hit_count;
}

s32 hitPlayerKilledPlayer(OpaquePtr killer_raw, OpaquePtr victim_raw) {
    JfgHitEntity *killer = killer_raw;
    JfgHitEntity *victim = victim_raw;

    if ((multiPlayerGame != 0U) &&
        (killer->obj_type == JFG_HIT_OBJ_TYPE_PLAYER) &&
        (victim->obj_type == JFG_HIT_OBJ_TYPE_PLAYER)) {
        const JfgHitPlayerState *killer_state = killer->state_ptr;
        const JfgHitPlayerState *victim_state = victim->state_ptr;
        s32 killer_idx = (s32)killer_state->player_idx;
        s32 victim_idx = (s32)victim_state->player_idx;
        JfgHitMultiPlayer *players = hitGetMultiPlayers();

        players[killer_idx].kills_against[victim_idx] += 1U;
        players[victim_idx].deaths_from[killer_idx] += 1U;

        if ((multiGameType & JFG_HIT_MULTI_LIVES_MASK) == JFG_HIT_MULTI_LIVES_MASK) {
            players[victim_idx].lives = (s8)(players[victim_idx].lives - 1);
        }

        if (killer != victim) {
            players[killer_idx].score = (s16)(players[killer_idx].score + 1);
        } else {
            players[killer_idx].score = (s16)(players[killer_idx].score - 1);
        }

        hitNotifyPlayerKilled(killer->state_ptr, JFG_HIT_KILL_SFX_ID);
        return 1;
    }

    return 0;
}

s32 hitGetHitModels(s32 *out_count) {
    *out_count = gEngineStateVar_581;
    return hitModelListAsWord(gEngineStateVar_582);
}

void hitModelInit(OpaquePtr obj_raw) {
    JfgHitEntity *obj = obj_raw;
    JfgHitModelState *hit_state = obj->hit_state;
    s8 default_model = obj->type_info->default_model_idx;

    if (default_model >= 0) {
        hit_state->active_model_idx = (u8)default_model;
    } else {
        hit_state->active_model_idx = (u8)obj->model_slot_idx;
    }

    menu_helper_22(obj, 1);
    menu_helper_22(obj, 1);
    menu_helper_23(obj);
}

void hitModelsTick(void) {
    JfgHitEntity **models = hitGetModelList();
    s32 i;

    for (i = 0; i < gEngineStateVar_581; i++) {
        JfgHitEntity *obj = models[i];
        JfgHitModelState *hit_state = obj->hit_state;
        s8 default_model = obj->type_info->default_model_idx;

        if (default_model >= 0) {
            hit_state->active_model_idx = (u8)default_model;
        } else {
            hit_state->active_model_idx = (u8)obj->model_slot_idx;
        }

        menu_helper_22(obj, 0);
        if (hit_state->moved_flag != 0) {
            menu_helper_23(obj);
        }

        hit_state->hit_state_12E = 0;
        hit_state->hit_flag_132 = 0;
        hit_state->accum_damage = 0;
        hit_state->was_hit = 0;
    }
}

void menu_helper_22(OpaquePtr obj_raw, s32 force_update) {
    JfgHitEntity *obj = obj_raw;
    JfgHitModelState *hit_state = obj->hit_state;

    if ((hit_state->prev_pos.x != obj->xfm.pos.x) ||
        (hit_state->prev_pos.y != obj->xfm.pos.y) ||
        (hit_state->prev_pos.z != obj->xfm.pos.z) ||
        (hit_state->prev_rot_x != obj->xfm.rot_x) ||
        (hit_state->prev_rot_y != obj->xfm.rot_y) ||
        (hit_state->prev_rot_z != obj->xfm.rot_z)) {
        hit_state->moved_flag = 1;
    } else {
        hit_state->moved_flag = 0;
    }

    if ((hit_state->moved_flag != 0) || (force_update != 0)) {
        JfgTransform inv_xfm;

        hit_state->mtx_parity ^= 1U;
        obj->xfm.rot_x = (s16)(obj->xfm.rot_x & JFG_HIT_ROT_ALIGN_MASK);
        obj->xfm.rot_y = (s16)(obj->xfm.rot_y & JFG_HIT_ROT_ALIGN_MASK);
        obj->xfm.rot_z = (s16)(obj->xfm.rot_z & JFG_HIT_ROT_ALIGN_MASK);

        inv_xfm.rot_x = (s16)(-obj->xfm.rot_x);
        inv_xfm.rot_y = (s16)(-obj->xfm.rot_y);
        inv_xfm.rot_z = (s16)(-obj->xfm.rot_z);
        inv_xfm.flags = 0;
        inv_xfm.scale = 1.0f / obj->xfm.scale;
        inv_xfm.pos.x = -obj->xfm.pos.x;
        inv_xfm.pos.y = -obj->xfm.pos.y;
        inv_xfm.pos.z = -obj->xfm.pos.z;

        matrixXyzYprSclBuild(&inv_xfm, &hit_state->inv_mtx[hit_state->mtx_parity]);
        matrixScaleRpyXyzBuild(&obj->xfm, &hit_state->fwd_mtx[hit_state->mtx_parity]);
    }
}

void menu_helper_23(OpaquePtr obj_raw) {
    JfgHitEntity *obj = obj_raw;
    JfgHitModelState *hit_state = obj->hit_state;
    const Mtx44 *fwd_mtx = &hit_state->fwd_mtx[hit_state->mtx_parity];
    const JfgHitModelSlot *model_slot = obj->model_slots[hit_state->active_model_idx];
    s16 local_min[3];
    s16 local_max[3];
    f32 out_min[3];
    f32 out_max[3];
    s32 out_axis;
    s32 in_axis;

    out_min[0] = fwd_mtx->m[3][0];
    out_min[1] = fwd_mtx->m[3][1];
    out_min[2] = fwd_mtx->m[3][2];
    out_max[0] = out_min[0];
    out_max[1] = out_min[1];
    out_max[2] = out_min[2];

    local_min[0] = model_slot->local_bounds.min_x;
    local_min[1] = model_slot->local_bounds.min_y;
    local_min[2] = model_slot->local_bounds.min_z;
    local_max[0] = model_slot->local_bounds.max_x;
    local_max[1] = model_slot->local_bounds.max_y;
    local_max[2] = model_slot->local_bounds.max_z;

    for (out_axis = 0; out_axis < 3; out_axis++) {
        for (in_axis = 0; in_axis < 3; in_axis++) {
            f32 mtx_val = fwd_mtx->m[in_axis][out_axis];
            f32 prod_min = (f32)local_min[in_axis] * mtx_val;
            f32 prod_max = (f32)local_max[in_axis] * mtx_val;

            if (prod_min < prod_max) {
                out_min[out_axis] += prod_min;
                out_max[out_axis] += prod_max;
            } else {
                out_min[out_axis] += prod_max;
                out_max[out_axis] += prod_min;
            }
        }
    }

    hit_state->world_bounds_min.x = out_min[0];
    hit_state->world_bounds_min.y = out_min[1];
    hit_state->world_bounds_min.z = out_min[2];
    hit_state->world_bounds_max.x = out_max[0];
    hit_state->world_bounds_max.y = out_max[1];
    hit_state->world_bounds_max.z = out_max[2];
}

void hitTransformBox(OpaquePtr mtx_raw, f32 *box_min, f32 *box_max) {
    const Mtx44 *mtx = mtx_raw;
    f32 out_min[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 out_max[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    s32 out_axis;
    s32 in_axis;

    for (out_axis = 0; out_axis < 4; out_axis++) {
        for (in_axis = 0; in_axis < 4; in_axis++) {
            f32 mtx_val = mtx->m[in_axis][out_axis];
            f32 prod_min = box_min[in_axis] * mtx_val;
            f32 prod_max = box_max[in_axis] * mtx_val;

            if (prod_min < prod_max) {
                out_min[out_axis] += prod_min;
                out_max[out_axis] += prod_max;
            } else {
                out_min[out_axis] += prod_max;
                out_max[out_axis] += prod_min;
            }
        }
    }

    box_min[0] = out_min[0];
    box_min[1] = out_min[1];
    box_min[2] = out_min[2];
    box_max[0] = out_max[0];
    box_max[1] = out_max[1];
    box_max[2] = out_max[2];
}
