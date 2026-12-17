/* Rain projection, light visibility, lens flares, effect boxes, level exits, range triggers, auto-aim, and hit-anim setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b08.h"

void rainFastDraw(
    s32 framebuf,
    s32 width,
    s32 height,
    s32 count,
    OpaquePtr points_raw,
    s32 *colors,
    s32 angle,
    f32 dx,
    f32 dy,
    f32 dz,
    f32 proj_scale
) {
    const Vec3f *point = points_raw;
    const s32 *color_ptr = colors;
    s32 remaining = count;
    f32 sin_a = Sinf((u32)angle);
    f32 cos_a = Cosf(angle);
    f32 step_x = dx * JFG_RAIN_TRAIL_STEP_MUL;
    f32 step_y = dy * JFG_RAIN_TRAIL_STEP_MUL;
    f32 step_z = dz * JFG_RAIN_TRAIL_STEP_MUL;
    f32 neg_proj = -proj_scale;
    f32 half_w = (f32)(width >> 1);
    f32 half_h = (f32)(height >> 1);

    do {
        f32 px = point->x;
        f32 py = point->y;
        f32 pz = point->z;
        f32 z_rot = (pz * cos_a) - (px * sin_a);

        point++;
        remaining--;

        if (z_rot < JFG_RAIN_MIN_DEPTH_Z) {
            f32 next_x = px + step_x;
            f32 next_z = pz + step_z;
            f32 z2_rot = (next_z * cos_a) - (next_x * sin_a);

            if (z2_rot < JFG_RAIN_MIN_DEPTH_Z) {
                f32 inv_z1 = neg_proj / z_rot;
                f32 inv_z2 = neg_proj / z2_rot;
                s32 x1 = (s32)(half_w + (((px * cos_a) + (pz * sin_a)) * inv_z1));
                s32 y1 = (s32)(half_h - (py * inv_z1));
                s32 x2 = (s32)(half_w + (((next_x * cos_a) + (next_z * sin_a)) * inv_z2));
                s32 y2 = (s32)(half_h - ((py + step_y) * inv_z2));

                /* TODO: binary passes 32-bit color word in stack arg 7; game_api.h types cpuLine(..., u8). */
                cpuLine(
                    framebuf,
                    (u32)width,
                    (u32)height,
                    (u32)x1,
                    (u32)y1,
                    (u32)x2,
                    (u32)y2,
                    (u8)*color_ptr
                );
            }
        }
        color_ptr++;
    } while (remaining != 0);
}

void player_helper_20(s32 cam_addr, OpaquePtr light_raw) {
    JfgCamVisSource *cam = jfgPlayerCamSliceFromWord(cam_addr);
    JfgCamVisLight *light = light_raw;
    Vec3f hit_pos;

    if (trackNearestIntersection(0, &cam->pos, &light->pos, &hit_pos, JFG_CAM_VIS_RAY_FLAGS, 0) == 0) {
        s32 next_vis = (s32)light->visibility + JFG_CAM_VIS_STEP;
        light->visibility = (next_vis >= (JFG_CAM_VIS_MAX + 1)) ? JFG_CAM_VIS_MAX : (s8)next_vis;
    } else {
        s32 next_vis = (s32)light->visibility - JFG_CAM_VIS_STEP;
        light->visibility = (next_vis < 0) ? 0 : (s8)next_vis;
    }
}

void player_helper_21(
    s32 count,
    OpaquePtr flashes_raw,
    BytePtr out_r,
    BytePtr out_g,
    BytePtr out_b,
    BytePtr out_a
) {
    const ColorRGBA8 *entry = flashes_raw;
    u8 best_r = 0U;
    u8 best_g = 0U;
    u8 best_b = 0U;
    s32 best_a = 0;
    s32 max_wr = 0;
    s32 max_wg = 0;
    s32 max_wb = 0;
    s32 remaining = count;

    if (remaining != 0) {
        do {
            u8 alpha = entry->a;
            s32 wr = (s32)entry->r * (s32)alpha;
            s32 wg = (s32)entry->g * (s32)alpha;
            s32 wb = (s32)entry->b * (s32)alpha;

            if (max_wr < wr) {
                max_wr = wr;
                best_r = entry->r;
            }
            if (max_wg < wg) {
                max_wg = wg;
                best_g = entry->g;
            }
            if (max_wb < wb) {
                max_wb = wb;
                best_b = entry->b;
            }
            if (best_a < (s32)alpha) {
                best_a = (s32)alpha;
            }

            entry++;
            remaining--;
        } while (remaining != 0);
    }

    *out_r = best_r;
    *out_g = best_g;
    *out_b = best_b;
    *out_a = (u8)best_a;
}

void player_helper_22(
    OpaquePtr flare_table_raw,
    f32 base_x,
    f32 base_y,
    f32 base_z,
    f32 dir_x,
    f32 dir_y,
    f32 dir_z,
    f32 scale_mul,
    f32 alpha_mul
) {
    const JfgLensFlareElem *elem = flare_table_raw;
    JfgFlareSpriteObj sprite;

    if (elem == NULL) {
        return;
    }

    sprite.rot_x = 0;
    sprite.rot_y = 0;
    sprite.rot_z = 0;
    sprite.flags_06 = 0;
    sprite.sprite_param = 0.0f;

    while (elem->size != 0.0f) {
        BytePtr dl_cursor = jfgPlayerU32AsBytes(gEngineStateVar_153);
        BytePtr vtx_cursor = jfgPlayerWordAsBytes(gEngineStateVar_155);
        u32 prim_rgba;

        sprite.pos.x = (elem->dist_scale * dir_x) + base_x;
        sprite.pos.y = (elem->dist_scale * dir_y) + base_y;
        sprite.pos.z = (elem->dist_scale * dir_z) + base_z;
        sprite.scale = elem->size * scale_mul;

        prim_rgba = ((u32)elem->r << 24)
                  | ((u32)elem->g << 16)
                  | ((u32)elem->b << 8)
                  | ((u32)(s32)(elem->alpha_scale * alpha_mul) & 0xFFU);
        jfgPlayerEmitGfxCmd(&dl_cursor, JFG_FLARE_DL_OP_SETPRIMCOLOR, prim_rgba);
        gEngineStateVar_153 = jfgPlayerBytesAsU32(dl_cursor);

        camDoSprite(
            &dl_cursor,
            &gEngineStateVar_154,
            &vtx_cursor,
            &sprite,
            gEngineDataVar_104,
            JFG_FLARE_SPRITE_DRAW_MODE,
            0U
        );
        gEngineStateVar_153 = jfgPlayerBytesAsU32(dl_cursor);
        gEngineStateVar_155 = jfgPlayerBytesAsWord(vtx_cursor);

        elem++;
    }
}

void effectboxControl(OpaquePtr box_obj_raw, s32 unused_dt) {
    JfgPlayerObj *box_obj = box_obj_raw;
    const JfgEffectBoxDef *box_def = box_obj->def_ptr;
    s32 player_count = 0;
    JfgPlayerObj **players = jfgPlayerListFromWord(objGetPlayerlist(&player_count));
    s32 yaw_angle = -((s32)box_def->yaw_byte << 8);
    f32 cos_a = Cosf(yaw_angle);
    f32 sin_a = Sinf((u32)yaw_angle);
    f32 half_x = (f32)(box_def->half_x_third * JFG_EFFECTBOX_SCALE_MUL);
    f32 half_y = (f32)(box_def->half_y_third * JFG_EFFECTBOX_SCALE_MUL);
    f32 half_z = (f32)(box_def->half_z_third * JFG_EFFECTBOX_SCALE_MUL);
    s32 i;

    (void)unused_dt;

    for (i = 0; i < player_count; i++) {
        JfgPlayerObj *player = players[i];
        f32 dx = player->pos.x - box_obj->pos.x;
        f32 dy = player->pos.y - box_obj->pos.y;
        f32 dz = player->pos.z - box_obj->pos.z;

        if ((-half_y < dy) && (dy < half_y)) {
            f32 local_x = (dx * cos_a) + (dz * sin_a);

            if ((-half_x < local_x) && (local_x < half_x)) {
                f32 local_z = (-dx * sin_a) + (dz * cos_a);

                if ((-half_z < local_z) && (local_z < half_z)) {
                    JfgPlayerStateBlock *pstate = player->state_ptr;
                    f32 quarter_y = half_y / 2.0f;

                    pstate->effect_type_194 = box_def->effect_type;
                    pstate->effect_intensity_195 = box_def->effect_intensity;

                    if ((quarter_y < dy) && (box_def->effect_type == JFG_EFFECTBOX_FADE_TYPE)) {
                        f32 fade = 1.0f - ((dy - quarter_y) / quarter_y);
                        s32 intensity = (s32)((f32)box_def->effect_intensity * fade);

                        pstate->effect_intensity_195 = (intensity < 0) ? 0xFFU : (u8)intensity;
                    }
                }
            }
        }
    }
}

void exitControl(OpaquePtr exit_obj_raw, BytePtr unused_param) {
    JfgPlayerObj *exit_obj = exit_obj_raw;
    const JfgExitState *exit_state = exit_obj->state_ptr;
    const JfgExitFlagCond *flag_table = jfgGetExitFlagTable();
    JfgPlayerObj *hit_players[8];
    s32 hit_count;
    s32 i;

    (void)unused_param;

    if ((exit_state->mode >= 0) && (exit_state->mode < JFG_EXIT_FLAG_TABLE_LEN)) {
        const JfgExitFlagCond *cond = &flag_table[exit_state->mode];

        if ((cond->flag0 != JFG_EXIT_FLAG_NONE) &&
            (mainGetGameFlag((s32)cond->flag0) != (s32)cond->expected0)) {
            return;
        }
        if ((cond->flag1 != JFG_EXIT_FLAG_NONE) &&
            (mainGetGameFlag((s32)cond->flag1) != (s32)cond->expected1)) {
            return;
        }
    }

    hit_count = hitPlayer(
        exit_obj->pos.x,
        exit_obj->pos.y,
        exit_obj->pos.z,
        (f32)exit_state->radius,
        0,
        jfgPlayerHitListWord(hit_players)
    );
    if (hit_count <= 0) {
        return;
    }

    for (i = 0; i < hit_count; i++) {
        JfgPlayerObj *player = hit_players[i];
        f32 plane_dist = 0.0f;

        if (exit_state->check_plane != 0) {
            plane_dist = (exit_state->plane_normal.x * player->pos.x)
                       + (exit_state->plane_normal.y * player->pos.y)
                       + (exit_state->plane_normal.z * player->pos.z)
                       + exit_state->plane_d;
        }

        if ((exit_state->check_plane == 0) || (plane_dist < 0.0f)) {
            JfgPlayerStateBlock *pstate = player->state_ptr;
            s32 blocked = 0;

            switch ((s32)exit_state->mode) {
                case JFG_EXIT_MODE_FLAG_3:
                    if ((pstate->slot_id & 4) != 0) {
                        blocked = 1;
                    }
                    break;
                case JFG_EXIT_MODE_FLAG_4:
                    if ((pstate->slot_id & 4) == 0) {
                        blocked = 1;
                    }
                    break;
                case JFG_EXIT_MODE_STATE_5:
                    if (pstate->state_189 != 1) {
                        blocked = 1;
                    }
                    break;
                default:
                    break;
            }

            if (blocked == 0) {
                pstate->exit_obj = exit_obj;
                pstate->exit_timer_196 = JFG_EXIT_TRIGGER_TIMER;
            }
        }
    }
}

void rangetriggerControl(OpaquePtr trigger_obj_raw, s32 dt) {
    JfgPlayerObj *trigger_obj = trigger_obj_raw;
    const JfgRangeTriggerDef *def = trigger_obj->def_ptr;
    JfgPlayerObj *hit_players[8];

    if (hitPlayer(
            trigger_obj->pos.x,
            0.0f,
            trigger_obj->pos.z,
            (f32)def->radius,
            1,
            jfgPlayerHitListWord(hit_players)
        ) > 0) {
        trigger_obj->runtime_flags = (s32)def->trigger_value;
    } else {
        trigger_obj->runtime_flags = 0;
    }

    partUpdateTriggers(trigger_obj, dt);
}

OpaquePtr GetAutoAimTarget(OpaquePtr player_obj_raw, BytePtr out_slot) {
    JfgPlayerObj *player_obj = player_obj_raw;
    JfgPlayerStateBlock *pstate = player_obj->state_ptr;
    s32 min_depth = JFG_AUTOAIM_MAX_DEPTH;
    JfgAutoAimTargetObj *best_target = NULL;
    u8 best_slot = 0U;
    s32 slot_idx;

    for (slot_idx = JFG_AUTOAIM_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
        JfgAutoAimTargetObj *target = pstate->autoaim_targets[slot_idx];

        if ((target != NULL) && (target->inactive == 0U)) {
            JfgAutoAimTargetObj *chain = target->parent;
            s32 depth = 0;

            while (chain != NULL) {
                chain = chain->parent;
                depth++;
            }

            if (depth < min_depth) {
                best_slot = pstate->autoaim_slots[slot_idx];
                min_depth = depth;
                best_target = target;
            }
        }
    }

    *out_slot = best_slot;
    return best_target;
}

void hitanimInit(s32 unused_param) {
    (void)unused_param;
    /* TODO: binary passes obj in $a0 straight through to hitInitObjectHit; game_api.h omits arg 0. */
    hitInitObjectHit(
        NULL,
        JFG_HITANIM_HEALTH_INIT,
        JFG_HITANIM_SHAPE_INIT,
        JFG_HITANIM_GROUP_INIT,
        0,
        0,
        0,
        JFG_HITANIM_SIZE_INIT,
        JFG_HITANIM_SIZE_INIT,
        JFG_HITANIM_MASS_INIT,
        JFG_HITANIM_IMPULSE_INIT,
        JFG_HITANIM_FLAGS_INIT
    );
}

void hitanim2Init(s32 unused_param) {
    (void)unused_param;
    /* TODO: binary passes obj in $a0 straight through to hitInitObjectHit; game_api.h omits arg 0. */
    hitInitObjectHit(
        NULL,
        JFG_HITANIM_HEALTH_INIT,
        JFG_HITANIM_SHAPE_INIT,
        JFG_HITANIM_GROUP_INIT,
        0,
        0,
        0,
        JFG_HITANIM_SIZE_INIT,
        JFG_HITANIM_SIZE_INIT,
        JFG_HITANIM_MASS_INIT,
        JFG_HITANIM_IMPULSE_INIT,
        JFG_HITANIM_FLAGS_INIT
    );
}
