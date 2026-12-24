/* Player ground/wall collision evaluation and rig transition interpolation. */

#include "game_api.h"
#include "subsystems/wave4a_player_b01.h"

static void controlApplyGroundSlide(Wave4aPlayerJfgPlayerControl *player, f32 dir_x, f32 dir_z, f32 speed, s8 timer) {
    f32 xz_sq = (dir_x * dir_x) + (dir_z * dir_z);

    if (xz_sq > 0.0f) {
        f32 xz_len = sqrtf(xz_sq);

        player->slide_timer = timer;
        player->slide_vel_x = (dir_x / xz_len) * speed;
        player->slide_vel_z = (dir_z / xz_len) * speed;
    }
}

s32 controlGroundHits(OpaquePtr obj_raw, OpaquePtr player_raw, f32 dt) {
    JfgPlayerObject *player_obj = obj_raw;
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    JfgGroundHitInfo hit_infos[JFG_PLAYER_MAX_RIG_PARTS];
    Vec3f part_positions[JFG_PLAYER_MAX_RIG_PARTS];
    Vec3f part_deltas[JFG_PLAYER_MAX_RIG_PARTS];
    f32 part_radii[JFG_PLAYER_MAX_RIG_PARTS];
    u16 poly_masks[JFG_PLAYER_MAX_RIG_PARTS];
    Vec3f hit_point = {0.0f, 0.0f, 0.0f};
    Vec3f avg_normal = {0.0f, 0.0f, 0.0f};
    Vec3f normal_sum = {0.0f, 0.0f, 0.0f};
    JfgGroundHitObj *crush_obj = NULL;
    s32 hit_type_idx = 0;
    u32 intersect_mask;
    u32 hit_bits;
    u32 part_bit;
    s32 result_flags = 0;
    s32 wall_slide_flag = 0;
    s32 any_solid_hit = 0;
    s32 ceiling_slide_idx = -1;
    s32 part_count;
    u8 active_mask;
    s32 i;

    memset(hit_infos, 0, sizeof(hit_infos));
    memset(part_positions, 0, sizeof(part_positions));
    memset(part_deltas, 0, sizeof(part_deltas));
    memset(part_radii, 0, sizeof(part_radii));
    memset(poly_masks, 0, sizeof(poly_masks));

    active_mask = player->rig_active_mask;
    part_count = (s32)player->part_count;
    level_helper_19(obj_raw, player_raw, dt);

    for (i = 0; i < (s32)player->part_count; i++) {
        const JfgRigPart *rig_part = player->rig->parts[i];
        u8 part_poly = rig_part->poly_flags;

        part_positions[i] = player->part_world_pos[i];
        part_radii[i] = rig_part->radius;
        poly_masks[i] = ((active_mask & 1U) != 0U) ? (u16)(part_poly | 0x40U) : (u16)part_poly;
        part_deltas[i].x = part_positions[i].x - player_obj->pos.x;
        part_deltas[i].y = part_positions[i].y - player_obj->pos.y;
        part_deltas[i].z = part_positions[i].z - player_obj->pos.z;
        active_mask >>= 1;
    }

    trackMakePolylist(
        (f32)part_count,
        player->part_prev_pos,
        part_positions,
        part_radii,
        player->col_mask_include,
        player->col_mask_exclude,
        player->col_ctx_514,
        0,
        0,
        0,
        0,
        0,
        0
    );

    intersect_mask = (u32)trackGetPlayerIntersect(
        jfgPtrToS32Word(player_obj),
        &player_obj->pos,
        jfgPtrToS32Word(player->part_prev_pos),
        &part_positions[0].x,
        part_radii,
        part_deltas,
        poly_masks,
        jfgPtrToS32Word(hit_infos),
        part_count,
        &hit_type_idx,
        &hit_point
    );

    if ((intersect_mask & JFG_GROUND_SOLID_ALL_MASK) == JFG_GROUND_SOLID_ALL_MASK) {
        player_obj->pos = player->resolved_pos;
        result_flags = 2;
        any_solid_hit = 1;
    } else if ((intersect_mask & JFG_GROUND_WALL_SLIDE_MASK) == JFG_GROUND_WALL_SLIDE_MASK) {
        player_obj->pos = player->resolved_pos;
        result_flags = 2;
        wall_slide_flag = 1;
    }

    player->floor_hit_mask = 0U;
    player->wall_hit_mask = 0U;
    player->ceil_hit_mask = 0U;
    player->grounded_flag = 1;
    player->crush_state = 0;
    player->hit_obj_510 = NULL;
    player->combined_surface_flags = 0U;

    part_bit = 1U;
    hit_bits = intersect_mask;

    for (i = 0; i < part_count; i++) {
        const JfgGroundHitInfo *info = &hit_infos[i];

        if ((hit_bits & 1U) != 0U) {
            u8 hit_flags = info->hit_flags;

            if ((hit_flags & 0x01U) != 0U) {
                s32 skip_floor_check = 0;

                if ((hit_flags & 0x12U) != 0U) {
                    if ((info->ceiling_flag != 0U) && ((info->surface_flags & JFG_GROUND_CEILING_SURF_MASK) != 0U)) {
                        ceiling_slide_idx = i;
                        skip_floor_check = 1;
                    } else {
                        player->floor_hit_mask |= (u8)part_bit;
                        if (((hit_flags & 0x10U) != 0U) && ((poly_masks[i] & 0x22U) != 0U) && (info->hit_obj != NULL)) {
                            player->hit_obj_510 = info->hit_obj;
                            hit_flags = info->hit_flags;
                        }
                        if ((((hit_flags & 0x12U) == 0x12U) || (info->hit_sub_type >= 2)) &&
                            ((poly_masks[i] & 0x22U) != 0U)) {
                            player->grounded_flag = 0;
                            hit_flags = info->hit_flags;
                        }
                    }
                }

                if (skip_floor_check != 0) {
                    hit_flags = info->hit_flags;
                }

                if ((hit_flags & 0x48U) != 0U) {
                    player->ceil_hit_mask |= (u8)part_bit;
                    if ((hit_flags & 0x40U) != 0U) {
                        crush_obj = info->hit_obj;
                    }
                }
                if ((hit_flags & 0x24U) != 0U) {
                    player->wall_hit_mask |= (u8)part_bit;
                    result_flags |= 1;
                    if ((player->wall_slide_lock == 0) && ((info->hit_flags & 0x20U) != 0U)) {
                        player->grounded_flag = 0;
                    }
                }
                if ((info->hit_flags & 0x80U) != 0U) {
                    if ((poly_masks[i] & 0x22U) != 0U) {
                        player->floor_hit_mask |= (u8)part_bit;
                    }
                    wall_slide_flag |= 2;
                }
            }

            if ((info->hit_flags & 0x12U) != 0U) {
                normal_sum.x += info->normal.x;
                normal_sum.y += info->normal.y;
                normal_sum.z += info->normal.z;
            }
        }

        player->part_surface_types[i] = info->surface_type;
        player->part_surface_flags[i] = info->surface_flags;
        player->combined_surface_flags |= info->surface_flags;
        part_bit = (part_bit << 1) & 0xFFU;
        hit_bits >>= 1;
    }

    if (intersect_mask != 0U) {
        f32 norm_len = sqrtf((normal_sum.x * normal_sum.x) + (normal_sum.y * normal_sum.y) + (normal_sum.z * normal_sum.z));

        if (norm_len > 0.0f) {
            avg_normal.x = normal_sum.x / norm_len;
            avg_normal.y = normal_sum.y / norm_len;
            avg_normal.z = normal_sum.z / norm_len;
        }
    }

    level_helper_18(obj_raw, player_raw, &avg_normal, (s32)dt);

    if (any_solid_hit != 0) {
        if ((crush_obj != NULL) && (crush_obj->state->crush_flag != 0)) {
            player->crush_state = 1;
            result_flags |= 4;
        } else if ((player->hit_obj_510 != NULL) && (player->hit_obj_510->state->crush_flag != 0)) {
            player->crush_state = 2;
        }
    } else if (wall_slide_flag != 0) {
        controlApplyGroundSlide(player, hit_point.x, hit_point.z, 5.0f, 0x0A);
    } else if (((player->combined_surface_flags & JFG_GROUND_SLOPE_SURF_BIT) != 0U) &&
               (player->move_state != JFG_MOVE_STATE_FLY)) {
        f32 xz_sq = (hit_point.x * hit_point.x) + (hit_point.z * hit_point.z);

        if (xz_sq > 0.0f) {
            f32 xz_len = sqrtf(xz_sq);

            if (hit_point.y < xz_len) {
                player->slide_timer = 0x14;
                player->slide_vel_x = (hit_point.x / xz_len) * 5.0f;
                player->slide_vel_z = (hit_point.z / xz_len) * 5.0f;
            }
        }
    } else if (hit_type_idx >= 0) {
        f32 push_speed = (levelGetNumber() == JFG_LEVEL_SLIDE_SLOW_ID) ? 8.0f : 20.0f;

        controlApplyGroundSlide(player, hit_infos[hit_type_idx].normal.x, hit_infos[hit_type_idx].normal.z, push_speed, 0x0A);
    } else if ((ceiling_slide_idx != -1) && (player_obj->vel_y < 0.0f)) {
        controlApplyGroundSlide(
            player,
            hit_infos[ceiling_slide_idx].normal.x,
            hit_infos[ceiling_slide_idx].normal.z,
            5.0f,
            5
        );
    }

    for (i = 0; i < part_count; i++) {
        player->part_prev_pos[i] = part_positions[i];
    }

    return result_flags;
}

void controlSetTransition(s32 unused, OpaquePtr player_raw, s32 rigs_base_addr, s32 rig_idx) {
    Wave4aPlayerJfgPlayerControl *player = player_raw;
    const JfgControlRig *rig_table = jfgControlRigTableFromWord(rigs_base_addr);
    const JfgControlRig *new_rig = &rig_table[rig_idx & 0xFF];
    s32 i;

    (void)unused;

    if (new_rig != player->rig) {
        f32 transition_frames;

        player->rig_active_mask = new_rig->active_mask;
        player->rig = new_rig;
        player->transition_timer = (s8)new_rig->transition_frames;
        transition_frames = (f32)player->transition_timer;

        for (i = 0; i < (s32)player->part_count; i++) {
            const Vec3f *target = &player->rig->parts[i]->target_offset;

            player->part_vel[i].x = (target->x - player->part_base_pos[i].x) / transition_frames;
            player->part_vel[i].y = (target->y - player->part_base_pos[i].y) / transition_frames;
            player->part_vel[i].z = (target->z - player->part_base_pos[i].z) / transition_frames;
        }
    }
}
