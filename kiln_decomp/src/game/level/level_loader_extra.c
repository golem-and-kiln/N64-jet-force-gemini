/* Sidekick (Floyd) crosshair aiming, lock-on raycasting, formation probing, and memory zeroing. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b08.h"

void level_helper_12(s16 *sidekick_obj_raw, s32 *sidekick_state_raw, u8 skip_rot, s32 dt) {
    OpaquePtr obj_raw = sidekick_obj_raw;
    OpaquePtr state_raw = sidekick_state_raw;
    JfgActorObj *sidekick = obj_raw;
    Wave3aCamLvlJfgSidekickState *state = state_raw;
    JfgCamControl *cam = camGetPtr();
    s32 screen_w = 0;
    s32 screen_h = 0;
    f32 half_w;
    f32 half_h;
    s32 joy_x;
    s32 joy_y;
    f32 cursor_blend;
    Vec3f near_bl;
    Vec3f near_tr;
    f32 proj_bl_x = 0.0f;
    f32 proj_bl_y = 0.0f;
    f32 proj_tr_x = 0.0f;
    f32 proj_tr_y = 0.0f;
    Vec3f far_bl;
    Vec3f far_tr;
    f32 span_x;
    f32 span_y;
    f32 cursor_screen_x;
    f32 cursor_screen_y;
    Vec3f ray_start;
    Vec3f ray_end;
    s16 neg_cam_rot[3];
    Wave3aCamLvlJfgTrackHitResult track_hit = {0};
    s32 track_hit_flag;
    s32 obj_hit_count;
    f32 obj_hit_dist = 0.0f;
    Vec3f aim_pos;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 target_yaw;
    s16 target_pitch;

    viGetCurrentSize(&screen_w, &screen_h);
    half_w = (f32)((u32)screen_w >> 1);
    half_h = (f32)((u32)screen_h >> 1);

    joy_x = gEngineStateVar_162;
    if (joy_x > JFG_JOY_CLAMP_LIMIT) {
        joy_x = JFG_JOY_CLAMP_LIMIT;
    }
    if (joy_x < -JFG_JOY_CLAMP_LIMIT) {
        joy_x = -JFG_JOY_CLAMP_LIMIT;
    }

    joy_y = -gEngineStateVar_163;
    if (joy_y > JFG_JOY_CLAMP_LIMIT) {
        joy_y = JFG_JOY_CLAMP_LIMIT;
    }
    if (joy_y < -JFG_JOY_CLAMP_LIMIT) {
        joy_y = -JFG_JOY_CLAMP_LIMIT;
    }

    cursor_blend = 1.0f - Powerf(gEngineDataVar_730, dt);
    state->cursor_x += ((((f32)(joy_x * 80) / 65.0f) - state->cursor_x) * cursor_blend);
    state->cursor_y += ((((f32)(joy_y * 80) / 65.0f) - state->cursor_y) * cursor_blend);

    near_bl.x = -JFG_SIDEKICK_NEAR_HALF;
    near_bl.y = JFG_SIDEKICK_NEAR_HALF;
    near_bl.z = -JFG_SIDEKICK_NEAR_HALF;
    near_tr.x = JFG_SIDEKICK_NEAR_HALF;
    near_tr.y = -JFG_SIDEKICK_NEAR_HALF;
    near_tr.z = -JFG_SIDEKICK_NEAR_HALF;
    far_bl.z = JFG_SIDEKICK_FAR_Z;
    far_tr.z = JFG_SIDEKICK_FAR_Z;

    state->flags_94 &= (u8)~JFG_SIDEKICK_LOCK_BIT;

    if ((camProjectPoint(near_bl.x, near_bl.y, near_bl.z, &proj_bl_x, &proj_bl_y, 0U) == 0) ||
        (camProjectPoint(near_tr.x, near_tr.y, near_tr.z, &proj_tr_x, &proj_tr_y, 0U) == 0)) {
        return;
    }

    camReversePoint(proj_bl_x, proj_bl_y, &far_bl.x, &far_bl.y, &far_bl.z, 0U);
    camReversePoint(proj_tr_x, proj_tr_y, &far_tr.x, &far_tr.y, &far_tr.z, 0U);

    span_x = proj_tr_x - proj_bl_x;
    span_y = proj_bl_y - proj_tr_y;
    cursor_screen_x = half_w + state->cursor_x;
    cursor_screen_y = half_h - state->cursor_y;

    ray_start.x = near_bl.x + ((cursor_screen_x - proj_bl_x) * ((near_tr.x - near_bl.x) / span_x));
    ray_start.y = near_bl.y + ((cursor_screen_y - proj_bl_y) * ((near_bl.y - near_tr.y) / span_y));
    ray_start.z = near_bl.z;

    ray_end.x = far_bl.x + ((cursor_screen_x - proj_bl_x) * ((far_tr.x - far_bl.x) / span_x));
    ray_end.y = far_bl.y + ((cursor_screen_y - proj_bl_y) * ((far_bl.y - far_tr.y) / span_y));
    ray_end.z = far_bl.z;

    neg_cam_rot[0] = (s16)(-0x8000 - cam->rot_x);
    neg_cam_rot[1] = (s16)(-cam->rot_y);
    neg_cam_rot[2] = (s16)(-cam->rot_z);

    jfgPointListRPY(1, neg_cam_rot, &ray_start, &ray_start);
    ray_start.x += cam->pos.x;
    ray_start.y += cam->pos.y;
    ray_start.z += cam->pos.z;

    jfgPointListRPY(1, neg_cam_rot, &ray_end, &ray_end);
    ray_end.x += cam->pos.x;
    ray_end.y += cam->pos.y;
    ray_end.z += cam->pos.z;

    track_hit_flag = trackNearestIntersection(0, &ray_start, &ray_end, &track_hit, 0, 0);
    obj_hit_count = level_helper_14(sidekick_obj_raw, &ray_start.x, &ray_end.x, &obj_hit_dist, dt);

    if ((obj_hit_count != 0) || (state->locked_target != NULL)) {
        state->flags_94 |= JFG_SIDEKICK_LOCK_BIT;
    }

    if ((obj_hit_count != 0) || (state->locked_target == NULL)) {
        aim_pos = ray_end;
        if ((track_hit_flag | obj_hit_count) != 0) {
            f32 seg_dx = ray_start.x - ray_end.x;
            f32 seg_dy = ray_start.y - ray_end.y;
            f32 seg_dz = ray_start.z - ray_end.z;
            f32 frac = 1.0f - (track_hit.hit_dist / sqrtf((seg_dx * seg_dx) + (seg_dy * seg_dy) + (seg_dz * seg_dz)));

            obj_hit_dist = frac;
            aim_pos.x += seg_dx * frac;
            aim_pos.y += seg_dy * frac;
            aim_pos.z += seg_dz * frac;
        }
    } else if (state->locked_sub_obj != NULL) {
        aim_pos = state->locked_sub_obj->pos;
    } else {
        aim_pos = state->locked_part_obj->pos;
    }

    dx = sidekick->pos.x - aim_pos.x;
    dz = sidekick->pos.z - aim_pos.z;
    dy = aim_pos.y - sidekick->pos.y;
    target_yaw = (s16)Arctanf(dx, dz);
    target_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    if (skip_rot == 0U) {
        f32 rot_blend = 1.0f - Powerf(gEngineDataVar_731, dt);
        s16 clamped_pitch;

        sidekick->rot_x = dAngle(sidekick->rot_x, (s16)(target_yaw + 0x8000), rot_blend);
        if (target_pitch < -JFG_SIDEKICK_PITCH_LIMIT) {
            clamped_pitch = JFG_SIDEKICK_PITCH_LIMIT;
        } else if (target_pitch > JFG_SIDEKICK_PITCH_LIMIT) {
            clamped_pitch = -JFG_SIDEKICK_PITCH_LIMIT;
        } else {
            clamped_pitch = (s16)(-target_pitch);
        }
        sidekick->rot_y = dAngle(sidekick->rot_y, clamped_pitch, rot_blend);
        sidekick->rot_z = dAngle(sidekick->rot_z, 0, rot_blend);
    }

    if (state->target_obj != NULL) {
        JfgCamPlayerState *player_state = state->target_obj->state_ptr;

        if ((player_state != NULL) &&
            ((player_state->char_mode & JFG_PLAYER_AIM_MODE_MASK) == JFG_PLAYER_MODE_FLIGHT)) {
            controlDkeys &= ~JFG_DKEY_SIDEKICK_FIRE;
        }
    }

    if ((controlDkeys & JFG_DKEY_SIDEKICK_FIRE) != 0) {
        JfgSidekickShotSetup shot_setup;
        Vec3f muzzle_pts[2];
        s32 i;

        shot_setup.type_id = JFG_SIDEKICK_SHOT_TYPE;
        shot_setup.size_flags = 0U;
        shot_setup.param_0A = 1;
        shot_setup.param_0B = 0x1E;
        shot_setup.param_10 = 0U;
        shot_setup.param_11 = 0U;
        shot_setup.pad_12 = 0U;
        shot_setup.param_13 = -1;
        shot_setup.speed = JFG_SIDEKICK_SHOT_SPEED;
        shot_setup.owner = sidekick;
        shot_setup.data_1C = &gEngineDataVar_113;
        shot_setup.data_20 = &gEngineDataVar_114;

        if ((state->flags_94 & JFG_SIDEKICK_COOP_BIT) != 0U) {
            jfgPointListRPY(2, &sidekick->rot_x, jfgGetSidekickCoopMuzzleOffsets(), muzzle_pts);
        } else {
            jfgPointListRPY(2, &sidekick->rot_x, jfgGetSidekickSoloMuzzleOffsets(), muzzle_pts);
        }

        for (i = 0; i < 2; i++) {
            muzzle_pts[i].x += sidekick->pos.x;
            muzzle_pts[i].y += sidekick->pos.y;
            muzzle_pts[i].z += sidekick->pos.z;
        }

        for (i = 0; i < 2; i++) {
            f32 shot_dx = muzzle_pts[i].x - aim_pos.x;
            f32 shot_dy = aim_pos.y - muzzle_pts[i].y;
            f32 shot_dz = muzzle_pts[i].z - aim_pos.z;
            JfgProjectileObj *proj;

            shot_setup.pos_x = (s16)(s32)muzzle_pts[i].x;
            shot_setup.pos_y = (s16)(s32)muzzle_pts[i].y;
            shot_setup.pos_z = (s16)(s32)muzzle_pts[i].z;
            shot_setup.rot_y = (s16)Arctanf(shot_dx, shot_dz);
            shot_setup.rot_x = (s16)Arctanf(shot_dy, sqrtf((shot_dx * shot_dx) + (shot_dz * shot_dz)));

            proj = jfgSetupShotObject(&shot_setup);
            if (proj != NULL) {
                proj->link_3C = 0;
            }
        }

        amSndPlay(JFG_SIDEKICK_SHOT_SFX, NULL);
    }
}

void level_helper_13(s16 *sidekick_obj_raw, s32 *sidekick_state_raw, BytePtr player_state_raw, s32 dt) {
    OpaquePtr obj_raw = sidekick_obj_raw;
    OpaquePtr state_raw = sidekick_state_raw;
    OpaquePtr pstate_raw = player_state_raw;
    JfgActorObj *sidekick = obj_raw;
    Wave3aCamLvlJfgSidekickState *state = state_raw;
    JfgCamPlayerState *player_state = pstate_raw;
    JfgModelInstance *model_inst;
    JfgModelHeader *header;
    JfgModelPart *parts;
    s16 part_value;
    s32 i;

    state->blink_timer = (s16)(state->blink_timer + dt);
    part_value = 0x300;
    if (((player_state->state_flags_540 & JFG_PLAYER_AIM_MODE_MASK) != 0U) &&
        ((state->blink_timer & 0x20) != 0)) {
        part_value = 0;
    } else if (*sidekick->health_ptr < gEngineDataVar_732) {
        part_value = 0x100;
    }

    model_inst = *sidekick->model_link;
    header = model_inst->header;
    parts = model_inst->parts;

    for (i = 0; i < (s32)header->part_count; i++) {
        if ((parts[i].flags & 0xFF) == JFG_PART_TYPE_TARGET) {
            parts[i].value = part_value;
        }
    }
}

s32 level_helper_14(s16 *sidekick_obj_raw, f32 *ray_start_raw, f32 *ray_end_raw, f32 *out_dist, s32 dt) {
    OpaquePtr obj_raw = sidekick_obj_raw;
    OpaquePtr start_raw = ray_start_raw;
    OpaquePtr end_raw = ray_end_raw;
    JfgActorObj *sidekick = obj_raw;
    Wave3aCamLvlJfgSidekickState *state = sidekick->state_ptr;
    const Vec3f *ray_start = start_raw;
    const Vec3f *ray_end = end_raw;
    JfgHitRayQuery query;
    JfgHitVectorResult *hit_res = NULL;
    BytePtr candidates[256];
    BytePtr *obj_list;
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 cand_count = 0;
    s32 i;
    u32 new_progress;

    query.start = *ray_start;
    query.end = *ray_end;
    query.scale_24 = 1.0f;
    query.scale_28 = 1.0f;

    obj_list = objGetObjList(&start_idx, &end_idx);
    for (i = start_idx; i < end_idx; i++) {
        OpaquePtr cand_raw = obj_list[i];
        JfgActorObj *cand = cand_raw;

        if ((cand->hitbox != NULL) &&
            ((cand->type_info->flags_14 & JFG_OBJ_FLAG_HITTABLE) != 0U) &&
            ((cand->hitbox->group_id == 1U) || (cand->hitbox->group_id == 2U)) &&
            (cand->obj_type != 1) &&
            (cand->obj_type != 0x98)) {
            candidates[cand_count++] = obj_list[i];
        }
    }

    if (cand_count > 0) {
        cand_count = jfgHitVectorCheck(&query, cand_count, candidates, &hit_res, sidekick);
    }

    new_progress = ((u32)state->lock_progress + (u32)dt) & 0xFFU;
    state->lock_progress = (u8)new_progress;
    if (new_progress > JFG_SIDEKICK_LOCK_MAX_PROG) {
        state->lock_progress = (u8)JFG_SIDEKICK_LOCK_MAX_PROG;
    }

    if (cand_count > 0) {
        f32 hit_dx;

        if (state->locked_target == hit_res->hit_obj) {
            state->lock_timer = (s8)(state->lock_timer - dt);
            if (state->lock_timer <= 0) {
                state->lock_timer = 0;
                state->lock_hold_timer = JFG_SIDEKICK_LOCK_HOLD;
            }
        } else {
            state->lock_timer = JFG_SIDEKICK_LOCK_TIMER;
            state->lock_hold_timer = 0;
            state->lock_progress = 0U;
        }

        state->locked_target = hit_res->hit_obj;
        state->locked_part_obj = hit_res->part_obj;
        state->locked_sub_obj = hit_res->sub_obj;

        hit_dx = query.start.x - hit_res->hit_pos.x;
        *out_dist = sqrtf((2.0f * (hit_dx * hit_dx)) + (hit_dx * hit_dx));
    } else {
        state->lock_hold_timer = (s16)(state->lock_hold_timer - dt);
        if (state->lock_hold_timer <= 0) {
            state->locked_target = NULL;
            state->lock_timer = JFG_SIDEKICK_LOCK_TIMER;
        }
    }

    return cand_count;
}

void level_helper_15(s16 *sidekick_obj_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    OpaquePtr obj_raw = sidekick_obj_raw;
    JfgActorObj *sidekick = obj_raw;
    Wave3aCamLvlJfgSidekickState *state = sidekick->state_ptr;
    JfgActorObj *target_obj = state->target_obj;
    u16 surface_mask = sidekick->type_info->surface_info->surface_mask;
    Vec3f *probe_offsets = jfgGetSidekickProbeOffsets();
    Vec3f world_pts[JFG_SIDEKICK_PROBE_COUNT];
    Vec3f margin;
    s32 intersect_info = 0;
    s32 i;

    for (i = JFG_SIDEKICK_PROBE_COUNT - 1; i >= 0; i--) {
        probe_offsets[i].y = JFG_SIDEKICK_PROBE_HEIGHT * gEngineDataVar_150;
    }

    jfgPointListRPY(JFG_SIDEKICK_PROBE_COUNT, &target_obj->rot_x, probe_offsets, world_pts);
    for (i = JFG_SIDEKICK_PROBE_COUNT - 1; i >= 0; i--) {
        world_pts[i].x += target_obj->pos.x;
        world_pts[i].y += target_obj->pos.y;
        world_pts[i].z += target_obj->pos.z;
    }

    margin.x = JFG_SIDEKICK_PROBE_RADIUS;
    margin.y = JFG_SIDEKICK_PROBE_RADIUS;
    margin.z = JFG_SIDEKICK_PROBE_RADIUS;
    jfgTrackMakePolylist(3, &world_pts[0], &world_pts[2], &margin, 0x2000);

    if (jfgTrackGetIntersect(sidekick, &world_pts[0], &world_pts[1], JFG_SIDEKICK_PROBE_RADIUS, surface_mask, &intersect_info) != 0) {
        s32 probe_idx = sidekick->probe_index;

        do {
            if (probe_idx == 1) {
                probe_idx++;
            }
            if (jfgTrackGetIntersect(sidekick, &world_pts[0], &world_pts[probe_idx], JFG_SIDEKICK_PROBE_RADIUS, surface_mask, &intersect_info) == 0) {
                sidekick->probe_index = probe_idx;
            } else {
                probe_idx = (probe_idx & 3) + 1;
            }
        } while (probe_idx != sidekick->probe_index);
    } else {
        sidekick->probe_index = 1;
    }

    *out_x = world_pts[sidekick->probe_index].x;
    *out_y = world_pts[sidekick->probe_index].y;
    *out_z = world_pts[sidekick->probe_index].z;
}

void level_helper_16(u32 start_addr, u32 end_addr) {
    jfgZeroMemoryRange(start_addr, end_addr);
}
