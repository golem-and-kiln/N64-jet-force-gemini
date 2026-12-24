/* Slug boss phase transitions, flower bolt projectile logic, and maggot bomb setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b15.h"

static void slugBossEnablePartFlash(JfgSlugBossMeshPart *parts, s32 part_idx) {
    parts[part_idx].flags_30 &= (u8)~JFG_SLUG_PART_FLAG_HIDDEN;
    parts[part_idx].flash_timer_2F = JFG_SLUG_PART_FLASH_TIMER;
}

static void slugBossDisablePartFlash(JfgSlugBossMeshPart *parts, s32 part_idx) {
    parts[part_idx].flags_30 |= (u8)JFG_SLUG_PART_FLAG_HIDDEN;
    parts[part_idx].flash_timer_2F = 0;
}

void SlugBossPhaseChange(OpaquePtr boss_obj_raw, s32 phase_event) {
    JfgSlugBossObj *boss_obj = boss_obj_raw;
    Wave6aModsBossesJfgSlugBossState *boss_state = boss_obj->state;
    JfgSlugPhaseData *slug_data = boss_state->slug_data;
    JfgSlugBossMeshPart *parts = boss_obj->mesh->parts;
    JfgSlugBossObj *closest_player = jfgSlugBossObjFromWord(squadsGetClosestPlayer());
    s32 i;

    switch (phase_event) {
    case JFG_SLUG_EVT_SPAWN_BOMBS: {
        JfgSlugBossObj *arena_obj = gMod149_maggotbombinit_bss_3;

        for (i = 0; i < JFG_SLUG_BOMB_SPAWN_COUNT; i += 1) {
            JfgSlugObjSetup bomb_setup;
            JfgSlugBossObj *bomb_obj;
            f32 player_x = closest_player->pos.x;
            f32 arena_x = arena_obj->pos.x;
            s32 min_x = (s32)(player_x - JFG_SLUG_SPAWN_RANGE_X);
            s32 max_x = (s32)(player_x + JFG_SLUG_SPAWN_RANGE_X);
            s32 left_clamp = (s32)((arena_x - JFG_SLUG_ARENA_HALF_WIDTH) - (f32)min_x);
            s32 right_clamp;

            if (left_clamp > 0) {
                min_x += left_clamp;
                max_x += left_clamp;
            }
            right_clamp = (s32)((f32)max_x - (arena_x + JFG_SLUG_ARENA_HALF_WIDTH));
            if (right_clamp > 0) {
                min_x -= right_clamp;
                max_x -= right_clamp;
            }

            bomb_setup.type_id = JFG_SLUG_BOMB_OBJ_TYPE;
            bomb_setup.flags_02 = JFG_SLUG_BOMB_SETUP_FLAGS_02;
            bomb_setup.flags_03 = 0;
            bomb_setup.pos_x = (s16)(s32)((f32)mathRnd(min_x, max_x) + arena_obj->pos.x);
            bomb_setup.pos_y = (s16)(s32)((f32)mathRnd(0xFA, 0x122) + arena_obj->pos.y);
            bomb_setup.pos_z = (s16)(s32)((f32)mathRnd(-0x78, 0x2D) + arena_obj->pos.z);

            bomb_obj = jfgSlugBossSpawnObject(&bomb_setup);
            if (bomb_obj != NULL) {
                bomb_obj->sub_data = NULL;
            }
        }

        gMod149_maggotbombinit_bss_2 ^= 1;

        switch ((s32)slug_data->phase) {
        case JFG_SLUG_PHASE_1:
            if ((boss_state->part_flags_5A & 0x10U) && (boss_state->part_flags_5A & 0x20U)) {
                slug_data->phase = JFG_SLUG_PHASE_2;
            }
            break;
        case JFG_SLUG_PHASE_2:
            if (boss_state->part_flags_5A & 4U) {
                slug_data->phase = JFG_SLUG_PHASE_3;
            }
            break;
        case JFG_SLUG_PHASE_3:
            if ((boss_state->part_flags_5A & 0x400U)
                && (boss_state->part_flags_5A & 0x200U)
                && (boss_state->part_flags_5A & 0x100U)
                && (boss_state->part_flags_5A & 0x80U)) {
                slug_data->phase = JFG_SLUG_PHASE_4;
            }
            break;
        case JFG_SLUG_PHASE_4:
        default:
            break;
        }
        break;
    }

    case JFG_SLUG_EVT_CLEAR_DONE:
        slug_data->phase &= (u8)~JFG_SLUG_PHASE_DONE_FLAG;
        break;

    case JFG_SLUG_EVT_PART4_FLASH_ON:
        boss_obj->runtime_flags |= 1;
        slugBossEnablePartFlash(parts, 4);
        boss_state->flash_mask_A4 |= 0x40U;
        objSetFlashPartColour(0xFF, 0xFF, 0xFF, 1);
        break;

    case JFG_SLUG_EVT_PART4_FLASH_OFF:
        slugBossDisablePartFlash(parts, 4);
        slug_data->phase |= (u8)JFG_SLUG_PHASE_DONE_FLAG;
        slug_data->hit_count += 1U;
        break;

    case JFG_SLUG_EVT_PART5_FLASH_ON:
        boss_obj->runtime_flags |= 2;
        slugBossEnablePartFlash(parts, 5);
        boss_state->flash_mask_A4 |= 0x80U;
        objSetFlashPartColour(0xFF, 0xFF, 0xFF, 1);
        break;

    case JFG_SLUG_EVT_PART5_FLASH_OFF:
        slugBossDisablePartFlash(parts, 5);
        slug_data->phase |= (u8)JFG_SLUG_PHASE_DONE_FLAG;
        slug_data->hit_count += 1U;
        break;

    case JFG_SLUG_EVT_PARTS45_FLASH_ON:
        boss_obj->runtime_flags |= 3;
        slugBossEnablePartFlash(parts, 5);
        slugBossEnablePartFlash(parts, 4);
        boss_state->flash_mask_A4 |= 0xC0U;
        objSetFlashPartColour(0xFF, 0xFF, 0xFF, 2);
        break;

    case JFG_SLUG_EVT_PARTS45_FLASH_OFF:
        slugBossDisablePartFlash(parts, 5);
        slugBossDisablePartFlash(parts, 4);
        slug_data->phase |= (u8)JFG_SLUG_PHASE_DONE_FLAG;
        if (slug_data->hit_count < JFG_SLUG_MAX_HIT_COUNT) {
            slug_data->hit_count += 1U;
        }
        break;

    case JFG_SLUG_EVT_FRONT_FLASH_ON:
        if (slug_data->phase == JFG_SLUG_PHASE_2) {
            slugBossEnablePartFlash(parts, 9);
            boss_state->flash_mask_A4 |= 0x100U;
            objSetFlashPartColour(0xFF, 0xFF, 0xFF, 1);
        } else if (parts[0].flags_30 & JFG_SLUG_PART_FLAG_HIDDEN) {
            slugBossEnablePartFlash(parts, 0);
            slugBossEnablePartFlash(parts, 1);
            boss_state->flash_mask_A4 |= 0x0CU;
            objSetFlashPartColour(0xFF, 0xFF, 0xFF, 2);
        }
        break;

    case JFG_SLUG_EVT_REAR_FLASH_ON:
        if (slug_data->phase == JFG_SLUG_PHASE_2) {
            slugBossEnablePartFlash(parts, 9);
            boss_state->flash_mask_A4 |= 0x100U;
            objSetFlashPartColour(0xFF, 0xFF, 0xFF, 1);
        } else if (parts[2].flags_30 & JFG_SLUG_PART_FLAG_HIDDEN) {
            slugBossEnablePartFlash(parts, 2);
            slugBossEnablePartFlash(parts, 3);
            boss_state->flash_mask_A4 |= 0x30U;
            objSetFlashPartColour(0xFF, 0xFF, 0xFF, 2);
        }
        break;

    case JFG_SLUG_EVT_HEAD_FLASH_OFF_A:
    case JFG_SLUG_EVT_HEAD_FLASH_OFF_B:
        if (slug_data->phase == JFG_SLUG_PHASE_2) {
            slugBossDisablePartFlash(parts, 9);
        }
        slug_data->phase |= (u8)JFG_SLUG_PHASE_DONE_FLAG;
        break;

    default:
        break;
    }
}

void FlowerBoltInit(OpaquePtr bolt_obj_raw, s16 *init_data_raw) {
    JfgSlugBossObj *bolt_obj = bolt_obj_raw;
    JfgFlowerBoltState *bolt_state = bolt_obj->state;
    JfgFlowerBoltInitParams *init_params = jfgFlowerBoltParamsFromS16(init_data_raw);
    JfgSlugBossObj *owner_obj = init_params->owner_obj;
    JfgSlugBossObj *player_obj = jfgSlugBossObjFromWord(objGetPlayerNo(0));
    f32 dx;
    f32 dz;
    s32 bolt_index;

    owner_obj->runtime_flags = 0;
    bolt_state->owner_obj = owner_obj;
    bolt_state->target_x = (s16)(s32)((f32)mathRnd(-0x28, 0x28) + player_obj->pos.x);
    bolt_state->target_y = (s16)(s32)player_obj->pos.y;
    bolt_state->target_z = (s16)(s32)player_obj->pos.z;
    bolt_state->prev_pos = bolt_obj->pos;
    bolt_state->age = 0;

    dx = bolt_obj->pos.x - (f32)bolt_state->target_x;
    dz = bolt_obj->pos.z - (f32)bolt_state->target_z;
    bolt_state->total_xz_dist = sqrtf((dx * dx) + (dz * dz));
    bolt_state->total_dy = bolt_obj->pos.y - (f32)bolt_state->target_y;

    bolt_index = gMod149_maggotbombinit_bss_4 + 1;
    gMod149_maggotbombinit_bss_4 = bolt_index;
    if ((bolt_index == 1) || (bolt_index == 2) || (bolt_index == 7) || (bolt_index == 8)) {
        bolt_obj->vel_x = 0.0f;
    } else if (bolt_index & 1) {
        bolt_obj->vel_x = -8.0f;
    } else {
        bolt_obj->vel_x = 8.0f;
    }

    bolt_obj->vel_y = 0.0f;
    bolt_obj->vel_z = 8.0f;

    jfgSlugBossInitHit(
        bolt_obj,
        JFG_FLOWER_BOLT_HIT_TYPE,
        1,
        1,
        16.0f,
        16.0f,
        1.0f,
        0.75f,
        JFG_FLOWER_BOLT_HIT_FLAGS
    );
}

void FlowerBoltControl(OpaquePtr bolt_obj_raw, s32 delta_ticks) {
    JfgSlugBossObj *bolt_obj = bolt_obj_raw;
    JfgFlowerBoltState *bolt_state = bolt_obj->state;
    JfgSlugBossVis *vis = bolt_obj->def_40->vis_50;
    f32 dt = (f32)delta_ticks;
    s32 intersect_hit = 0;
    s32 hit_wall;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 range;
    f32 forward_dot;
    f32 steer_blend;
    f32 desired_steer_x;
    f32 desired_steer_z;
    s16 cur_angle;
    s16 target_angle;
    s16 angle_diff;
    s16 next_angle;
    f32 next_vx;
    f32 next_vz;
    f32 speed_xz;
    f32 rem_dx;
    f32 rem_dz;
    f32 desired_y;

    bolt_state->age = (s16)(bolt_state->age + 1);

    jfgFlowerBoltMakePolylist(
        &bolt_state->prev_pos,
        &bolt_obj->pos,
        &vis->hit_radius_0C,
        JFG_FLOWER_BOLT_POLY_EXCLUDE
    );
    hit_wall = jfgFlowerBoltGetIntersect(
        bolt_obj,
        &bolt_state->prev_pos,
        &bolt_obj->pos,
        vis->hit_radius_0C,
        (u16)vis->hit_flags_10,
        &intersect_hit
    );

    bolt_state->prev_pos = bolt_obj->pos;
    if (hit_wall != 0) {
        objFreeObject(bolt_obj);
        return;
    }

    objMoveXYZ(
        bolt_obj,
        bolt_obj->vel_x * dt,
        bolt_obj->vel_y * dt,
        bolt_obj->vel_z * dt
    );

    dx = (f32)bolt_state->target_x - bolt_obj->pos.x;
    dy = (f32)bolt_state->target_y - bolt_obj->pos.y;
    dz = (f32)bolt_state->target_z - bolt_obj->pos.z;
    range = GetRange(
        bolt_obj->pos.x,
        bolt_obj->pos.y,
        bolt_obj->pos.z,
        (f32)bolt_state->target_x,
        (f32)bolt_state->target_y,
        (f32)bolt_state->target_z
    );
    if (range != 0.0f) {
        dx /= range;
        dy /= range;
        dz /= range;
    }

    forward_dot = (bolt_obj->vel_x * dx) + (bolt_obj->vel_y * dy) + (bolt_obj->vel_z * dz);
    if ((bolt_state->age >= JFG_FLOWER_BOLT_MIN_AGE) && (forward_dot < 0.0f)) {
        objFreeObject(bolt_obj);
        return;
    }

    steer_blend = JFG_FLOWER_BOLT_STEER_DIST / range;
    if (steer_blend < gMod149_maggotbombinit_data_2) {
        steer_blend = gMod149_maggotbombinit_data_2;
    }
    if (steer_blend > 1.0f) {
        steer_blend = 1.0f;
    }

    desired_steer_x = ((dx * JFG_FLOWER_BOLT_TARGET_SPEED) - bolt_obj->vel_x) * steer_blend;
    desired_steer_z = ((dz * JFG_FLOWER_BOLT_TARGET_SPEED) - bolt_obj->vel_z) * steer_blend;
    bolt_state->steer_x += (desired_steer_x - bolt_state->steer_x) * gMod149_maggotbombinit_data_3;
    bolt_state->steer_z += (desired_steer_z - bolt_state->steer_z) * gMod149_maggotbombinit_data_4;

    cur_angle = (s16)Arctanf(bolt_obj->vel_x, bolt_obj->vel_z);
    next_vx = bolt_obj->vel_x + bolt_state->steer_x;
    next_vz = bolt_obj->vel_z + bolt_state->steer_z;
    target_angle = (s16)Arctanf(next_vx, next_vz);
    speed_xz = sqrtf((next_vx * next_vx) + (next_vz * next_vz));

    angle_diff = (s16)mathDiffAngle((s32)cur_angle, (s32)target_angle);
    if (angle_diff >= (JFG_FLOWER_BOLT_MAX_TURN + 1)) {
        angle_diff = JFG_FLOWER_BOLT_MAX_TURN;
    } else if (angle_diff < -JFG_FLOWER_BOLT_MAX_TURN) {
        angle_diff = -JFG_FLOWER_BOLT_MAX_TURN;
    }

    next_angle = (s16)(cur_angle + angle_diff);
    bolt_obj->vel_x = Sinf((u32)(s32)next_angle) * speed_xz;
    bolt_obj->vel_z = Cosf((s32)next_angle) * speed_xz;

    rem_dx = bolt_obj->pos.x - (f32)bolt_state->target_x;
    rem_dz = bolt_obj->pos.z - (f32)bolt_state->target_z;
    desired_y = (f32)bolt_state->target_y
        + (bolt_state->total_dy * (sqrtf((rem_dx * rem_dx) + (rem_dz * rem_dz)) / bolt_state->total_xz_dist));

    bolt_obj->runtime_flags = 1;
    bolt_obj->vel_y = (desired_y - bolt_obj->pos.y) / dt;
    partUpdateTriggers(bolt_obj, delta_ticks);
}

void MaggotBombInit(OpaquePtr bomb_obj_raw, s32 unused_param) {
    JfgSlugBossObj *bomb_obj = bomb_obj_raw;
    Wave6aModsBossesJfgMaggotBombState *bomb_state = bomb_obj->state;
    s16 fuse_ticks;
    s32 scale_angle;
    f32 hit_radius;

    (void)unused_param;

    bomb_state->detonated = 0;
    fuse_ticks = (s16)mathRnd(JFG_MAGGOT_BOMB_FUSE_MIN, JFG_MAGGOT_BOMB_FUSE_MAX);
    bomb_state->fuse_timer = fuse_ticks;

    scale_angle = (s32)(sqrtf((f32)(u16)fuse_ticks * 1600.0f) * 600.0f);
    bomb_obj->scale = (Sinf((u32)scale_angle) * gMod149_maggotbombinit_data_5) + gMod149_maggotbombinit_data_6;

    bomb_obj->vel_x = 0.0f;
    bomb_obj->vel_y = 0.0f;
    bomb_obj->vel_z = 0.0f;
    bomb_obj->rot_x = (s16)mathRnd(-0x8000, 0x7FFF);
    bomb_obj->rot_y = 0;
    bomb_obj->rot_z = 0;
    bomb_obj->sub_data = NULL;

    hit_radius = bomb_obj->mesh->hit_scale_24;
    jfgSlugBossInitHit(
        bomb_obj,
        1,
        1,
        2,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        1U
    );
    objAnimSetMove(bomb_obj, 1, 0.0f);
}
