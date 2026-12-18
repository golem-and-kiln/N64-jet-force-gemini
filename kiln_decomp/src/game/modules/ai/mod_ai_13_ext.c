/* Flamethrower particle chain constraint solver, hit detection, sprite rendering, and module cleanup. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b05.h"

void flamethrowerConstrain(OpaquePtr state_raw) {
    JfgFlamethrowerState *state = state_raw;
    u32 active_count = jfgFlameGetActiveCount(state);
    s32 cur_idx;
    s32 prev_idx;
    s32 step;
    f32 max_gap;
    JfgFlamethrowerParticle *newest;
    JfgFlamethrowerParticle *cur;

    if (active_count == 0U) {
        return;
    }

    cur_idx = (s32)jfgFlameGetHeadIdx(state) - 1;
    if (cur_idx < 0) {
        cur_idx += JFG_FLAME_MAX_PARTICLES;
    }

    cur = &state->particles[cur_idx];
    newest = cur;
    prev_idx = cur_idx - 1;
    step = 1;
    max_gap = JFG_FLAME_CONSTRAIN_INIT_GAP;

    if (active_count < 2U) {
        return;
    }

    do {
        JfgFlamethrowerParticle *prev;
        s32 life_diff;

        if (prev_idx < 0) {
            prev_idx += JFG_FLAME_MAX_PARTICLES;
        }
        prev = &state->particles[prev_idx];
        life_diff = (s32)cur->life - (s32)prev->life;

        if (life_diff < JFG_FLAME_CONSTRAIN_LIFE_LIMIT) {
            f32 dt = (f32)life_diff;
            f32 pred_x = cur->pos.x + (newest->vel.x * dt);
            f32 pred_y = cur->pos.y + (newest->vel.y * dt);
            f32 pred_z = cur->pos.z + (newest->vel.z * dt);
            f32 dx = prev->pos.x - pred_x;
            f32 dy = prev->pos.y - pred_y;
            f32 dz = prev->pos.z - pred_z;
            f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
            f32 seg_dx;
            f32 seg_dy;
            f32 seg_dz;
            f32 seg_len;

            if (max_gap < dist) {
                f32 ratio = max_gap / dist;
                f32 clamped_dx = ((ratio * dx) + pred_x) - cur->pos.x;
                f32 clamped_dy = ((ratio * dy) + pred_y) - cur->pos.y;
                f32 clamped_dz = ((ratio * dz) + pred_z) - cur->pos.z;
                f32 orig_dx = prev->pos.x - cur->pos.x;
                f32 orig_dy = prev->pos.y - cur->pos.y;
                f32 orig_dz = prev->pos.z - cur->pos.z;
                f32 clamped_len = sqrtf((clamped_dx * clamped_dx) + (clamped_dy * clamped_dy) + (clamped_dz * clamped_dz));
                f32 orig_len = sqrtf((orig_dx * orig_dx) + (orig_dy * orig_dy) + (orig_dz * orig_dz));
                f32 scale = (clamped_len == 0.0f) ? 0.0f : (orig_len / clamped_len);

                prev->pos.x = cur->pos.x + (scale * clamped_dx);
                prev->pos.y = cur->pos.y + (scale * clamped_dy);
                prev->pos.z = cur->pos.z + (scale * clamped_dz);
            }

            seg_dx = prev->pos.x - cur->pos.x;
            seg_dy = prev->pos.y - cur->pos.y;
            seg_dz = prev->pos.z - cur->pos.z;
            seg_len = sqrtf((seg_dx * seg_dx) + (seg_dy * seg_dy) + (seg_dz * seg_dz));

            if (seg_len != JFG_FLAME_CONSTRAIN_SEG_LEN) {
                f32 seg_scale = (seg_len == 0.0f) ? 0.0f : (JFG_FLAME_CONSTRAIN_SEG_LEN / seg_len);

                prev->pos.x = cur->pos.x + (seg_scale * seg_dx);
                prev->pos.y = cur->pos.y + (seg_scale * seg_dy);
                prev->pos.z = cur->pos.z + (seg_scale * seg_dz);
            }
        }

        if (step >= JFG_FLAME_CONSTRAIN_LIFE_LIMIT) {
            max_gap += gMod095_flamethrowerdraw_data_7;
        }
        step += 1;
        cur = prev;
        prev_idx -= 1;
    } while ((u32)step < jfgFlameGetActiveCount(state));
}

void flamethrowerHitsState(OpaquePtr state_raw) {
    JfgFlamethrowerState *state = state_raw;
    JfgFlamethrowerOwnerObj *owner = state->owner;
    f32 max_dist_sq = 0.0f;
    JfgFlamethrowerParticle *furthest = NULL;
    u32 active_count;
    f32 pad_radius;
    f32 search_radius_sq;
    s32 start_idx = 0;
    s32 obj_count = 0;
    BytePtr *obj_list;
    JfgFlamePlayerState *hit_player_state = NULL;
    JfgFlameCrateState *hit_crate_state = NULL;
    s32 obj_idx;

    if (owner->obj_type != JFG_FLAME_OBJ_PLAYER) {
        return;
    }

    active_count = jfgFlameGetActiveCount(state);
    if (active_count == 0U) {
        return;
    }

    if (active_count >= 2U) {
        s32 idx = (s32)jfgFlameGetHeadIdx(state) - 1;
        u32 step = 1U;

        do {
            JfgFlamethrowerParticle *particle;
            f32 dx;
            f32 dy;
            f32 dz;
            f32 dist_sq;

            if (idx < 0) {
                idx += JFG_FLAME_MAX_PARTICLES;
            }
            particle = &state->particles[idx];
            dx = owner->pos.x - particle->pos.x;
            dy = owner->pos.y - particle->pos.y;
            dz = owner->pos.z - particle->pos.z;
            dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if (max_dist_sq < dist_sq) {
                max_dist_sq = dist_sq;
                furthest = particle;
            }
            idx -= 1;
            step += 1U;
        } while (step < active_count);
    }

    if (furthest == NULL) {
        return;
    }

    pad_radius = furthest->scale * JFG_FLAME_HIT_SCALE_MULT;
    search_radius_sq = max_dist_sq + (pad_radius * pad_radius);
    obj_list = objGetObjList(&start_idx, &obj_count);

    for (obj_idx = start_idx; obj_idx < obj_count; obj_idx++) {
        JfgFlamethrowerOwnerObj *target = jfgFlameObjListAt(obj_list, obj_idx);
        s16 target_type = target->obj_type;
        f32 dx;
        f32 dy;
        f32 dz;
        u32 cur_active;
        s32 p_idx;
        u32 p_step;
        JfgFlameObjMesh *mesh;

        if (target_type != JFG_FLAME_OBJ_SQUADDIE) {
            if ((target_type == JFG_FLAME_OBJ_PLAYER) && (target != owner)) {
                hit_player_state = target->state_ptr;
            } else if ((target_type == JFG_FLAME_OBJ_CRATE_A) || (target_type == JFG_FLAME_OBJ_CRATE_B)) {
                hit_crate_state = target->state_ptr;
            } else {
                target = NULL;
            }
        }

        if (target == NULL) {
            continue;
        }

        dx = owner->pos.x - target->pos.x;
        dy = owner->pos.y - target->pos.y;
        dz = owner->pos.z - target->pos.z;
        if (((dx * dx) + (dy * dy) + (dz * dz)) > search_radius_sq) {
            continue;
        }

        cur_active = jfgFlameGetActiveCount(state);
        if (cur_active < 2U) {
            continue;
        }

        p_idx = (s32)jfgFlameGetHeadIdx(state) - 1;
        p_step = 1U;
        mesh = target->mesh_ptr;

        do {
            JfgFlamethrowerParticle *particle;
            f32 hit_radius;
            f32 px;
            f32 py;
            f32 pz;

            if (p_idx < 0) {
                p_idx += JFG_FLAME_MAX_PARTICLES;
            }
            particle = &state->particles[p_idx];
            hit_radius = particle->scale * JFG_FLAME_HIT_SCALE_MULT;
            if (mesh != NULL) {
                hit_radius += mesh->hit_radius;
            }

            px = target->pos.x - particle->pos.x;
            py = target->pos.y - particle->pos.y;
            pz = target->pos.z - particle->pos.z;
            if (((px * px) + (py * py) + (pz * pz)) <= (hit_radius * hit_radius)) {
                if (target->obj_type == JFG_FLAME_OBJ_SQUADDIE) {
                    squadsPlayerShootsSquaddie(target, jfgFlameObjAsS32(owner));
                    SetSquaddieOnFire(target);
                } else if (target->obj_type == JFG_FLAME_OBJ_PLAYER) {
                    hit_player_state->hit_timer_56F = 6;
                    if ((state->owner != NULL) && (state->owner->obj_type == JFG_FLAME_OBJ_PLAYER)) {
                        hit_player_state->attacker_570 = state->owner;
                    }
                } else {
                    hit_crate_state->hit_flag = 1;
                }
                break;
            }

            p_idx -= 1;
            p_step += 1U;
        } while (p_step < cur_active);
    }
}

void flamethrowerHits(f32 unused_a, f32 unused_b) {
    /* TODO: game_api.h mistypes flamethrowerHits as (f32, f32) instead of (OpaquePtr); use flamethrowerHitsState once updated. */
    (void)unused_a;
    (void)unused_b;
}

void flamethrowerDraw(
    OpaquePtr obj_raw,
    OpaquePtr state_raw,
    BytePtr *dl_cursor_ptr,
    s32 *mtx_cursor_ptr,
    s32 *vtx_cursor_ptr
) {
    JfgFlamethrowerOwnerObj *owner = obj_raw;
    JfgFlamethrowerState *state = state_raw;
    BytePtr dl_cursor = *dl_cursor_ptr;
    s32 mtx_cursor = *mtx_cursor_ptr;
    BytePtr vtx_cursor = jfgFlameVtxCursorFromWord(*vtx_cursor_ptr);
    JfgFlameSpriteObj sprite_obj;
    s32 sprite_id;
    u32 active_count;
    s32 idx;
    u32 drawn = 0U;
    f32 spacing_accum = 0.0f;

    sprite_obj.rot_x = 0;
    sprite_obj.rot_y = 0;
    sprite_obj.rot_z = 0;

    texDPInit(&dl_cursor);
    jfgFlameEmitGfxCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    jfgFlameEmitGfxCmd(&dl_cursor, JFG_FLAME_GFX_SETENVCOLOR, JFG_FLAME_COLOR_WHITE);

    sprite_id = jfgFlameSpriteId(jfgFlameGetSpritePtr(owner));
    active_count = jfgFlameGetActiveCount(state);
    idx = (s32)jfgFlameGetHeadIdx(state) - 1;

    if (active_count != 0U) {
        do {
            if (idx < 0) {
                idx += JFG_FLAME_MAX_PARTICLES;
            }
            if (spacing_accum <= 0.0f) {
                JfgFlamethrowerParticle *particle = &state->particles[idx];

                if (particle->life > 0) {
                    sprite_obj.sprite_param = particle->anim_frame;
                    sprite_obj.pos = particle->pos;
                    sprite_obj.scale = particle->scale;

                    jfgFlameEmitGfxCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
                    jfgFlameEmitGfxCmd(
                        &dl_cursor,
                        JFG_FLAME_GFX_SETPRIMCOLOR,
                        JFG_FLAME_COLOR_ALPHA_BASE | (u32)particle->alpha
                    );
                    camDoSprite(
                        &dl_cursor,
                        &mtx_cursor,
                        &vtx_cursor,
                        &sprite_obj,
                        sprite_id,
                        JFG_FLAME_DRAW_MODE,
                        particle->alpha
                    );
                    active_count = jfgFlameGetActiveCount(state);
                }
                spacing_accum += particle->scale;
            }
            drawn += 1U;
            spacing_accum -= JFG_FLAME_CONSTRAIN_STEP_BACK;
            idx -= 1;
        } while (drawn < active_count);
    }

    jfgFlameEmitGfxCmd(&dl_cursor, JFG_FLAME_GFX_SETPRIMCOLOR, JFG_FLAME_COLOR_WHITE);
    texDPInit(&dl_cursor);

    *dl_cursor_ptr = dl_cursor;
    *mtx_cursor_ptr = mtx_cursor;
    *vtx_cursor_ptr = jfgFlameVtxWordFromCursor(vtx_cursor);
}

s32 _AutoExit00095(void) {
    s32 count = gMod095_flamethrowerdraw_bss_2;
    s32 result = count;

    if (count != 0) {
        JfgFlamethrowerState **states = jfgFlameInstanceTable();
        s32 idx = count - 1;

        for (;;) {
            JfgFlamethrowerOwnerObj *owner = states[idx]->owner;

            result = idx;
            if (owner->obj_type == JFG_FLAME_OBJ_PLAYER) {
                JfgFlamePlayerState *player_state = owner->state_ptr;
                JfgFlamethrowerState *owned_state = player_state->flamethrower_564;

                if (owned_state->light != NULL) {
                    killLight(owned_state->light);
                    owned_state = player_state->flamethrower_564;
                }
                jfgFlameFreeState(owned_state);
                player_state->flamethrower_564 = NULL;
                result = idx;
            }

            if (idx == 0) {
                break;
            }
            idx -= 1;
        }
    }

    return result;
}
