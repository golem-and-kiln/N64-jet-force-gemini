/* Camera override tracking, aim offset scaling, and sidekick initialization helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b08.h"

void level_helper_7(OpaquePtr player_obj_raw, OpaquePtr player_state_raw) {
    JfgActorObj *player_obj = player_obj_raw;
    JfgCamPlayerState *player_state = player_state_raw;
    JfgCamControl *cam = camGetPtr();
    JfgCamOverrideSlot *override_slots = jfgGetCamOverrideSlots();
    s8 player_idx;
    s32 step;

    jfgSetControlCam(cam);
    cam->rot_z = 0;
    cam->rot_y = 0;
    cam->rot_x = 0;
    cam->follow_height = 48.0f;
    cam->zoom_step = 0;
    cam->tint_rgba[0] = 0xFFU;
    cam->tint_rgba[1] = 0xFFU;
    cam->tint_rgba[2] = 0xFFU;
    cam->tint_rgba[3] = 0xFFU;
    cam->blend_alpha = 0.0f;
    cam->follow_dist = 150.0f;
    cam->follow_height = 40.0f;
    cam->pos.y = player_obj->pos.y + 80.0f;
    cam->prev_pos = cam->pos;
    cam->active_flag = 1U;

    player_idx = player_state->player_idx;
    if ((player_idx >= 0) && (player_idx < JFG_MAX_CAM_PLAYERS)) {
        JfgCamOverrideSlot *slot = &override_slots[player_idx];

        slot->override_obj = NULL;
        slot->yaw_offset = 0.0f;
        slot->pitch_offset = 0.0f;
        slot->param_10 = 1.0f;
        slot->param_14 = 1.0f;
        slot->param_18 = 0.0f;
        slot->param_1C = 0.0f;
        slot->param_20 = 0.0f;
        slot->param_24 = 1.0f;
        slot->param_28 = 0.0f;
    }

    player_state->snap_cam_flag = 0U;
    for (step = 0; step < 8; step++) {
        player_helper_27(player_obj_raw, player_state_raw, 1.0f);
    }
    player_state->snap_cam_flag = 1U;
}

void level_helper_8(s32 player_idx, f32 pos_x, f32 pos_y, f32 pos_z) {
    JfgCamOverrideSlot *slot;
    JfgActorObj *active_obj;
    JfgActorObj **override_objs;
    s32 i;

    if ((player_idx < 0) || (player_idx >= JFG_MAX_CAM_PLAYERS)) {
        return;
    }

    slot = &jfgGetCamOverrideSlots()[player_idx];
    active_obj = slot->override_obj;

    if ((active_obj != NULL) && (slot->zone != NULL)) {
        JfgCamOverrideZone *zone = slot->zone;
        f32 dx = active_obj->pos.x - pos_x;
        f32 dz = active_obj->pos.z - pos_z;
        f32 exit_radius_sq = zone->exit_radius * zone->exit_radius;

        if (exit_radius_sq < ((dx * dx) + (dz * dz))) {
            slot->override_obj = NULL;
            active_obj = NULL;
        } else if (((zone->flags & JFG_CAM_OVERRIDE_Y_EXIT) != 0) &&
                   ((pos_y < zone->exit_min_y) || (zone->exit_max_y < pos_y))) {
            slot->override_obj = NULL;
            active_obj = NULL;
        }
    }

    if (active_obj != NULL) {
        return;
    }

    override_objs = jfgGetCamOverrideObjects();
    for (i = 0; i < gEngineDataVar_149; i++) {
        JfgActorObj *cand = override_objs[i];
        JfgCamOverrideZone *cand_zone = cand->state_ptr;
        f32 dx = cand->pos.x - pos_x;
        f32 dz = cand->pos.z - pos_z;
        f32 enter_radius_sq = cand_zone->enter_radius * cand_zone->enter_radius;

        if (((dx * dx) + (dz * dz)) < enter_radius_sq) {
            slot->override_obj = cand;
            slot->zone = cand_zone;
            if (((cand_zone->flags & JFG_CAM_OVERRIDE_Y_ENTER) != 0) &&
                ((pos_y < cand_zone->enter_min_y) || (cand_zone->enter_max_y < pos_y))) {
                slot->override_obj = NULL;
            }
        }
    }
}

void level_helper_9(
    s32 player_idx,
    f32 *out_pitch,
    f32 *out_yaw,
    s32 *out_has_pos,
    s32 override_pos_addr,
    s32 *out_follow_mode,
    s32 smooth_flag,
    s32 dt
) {
    JfgCamOverrideSlot *slot;
    f32 target_yaw;
    f32 target_pitch;
    f32 blend;

    *out_has_pos = 0;
    *out_follow_mode = 1;

    if ((player_idx < 0) || (player_idx >= JFG_MAX_CAM_PLAYERS)) {
        return;
    }

    slot = &jfgGetCamOverrideSlots()[player_idx];
    target_yaw = 0.0f;
    target_pitch = 0.0f;

    if ((slot->override_obj != NULL) && (slot->zone != NULL)) {
        JfgCamOverrideZone *zone = slot->zone;
        s32 flags = zone->flags;

        if ((flags & JFG_CAM_OVERRIDE_FLAG_YAW) != 0) {
            target_yaw = zone->yaw_offset;
        }
        if ((flags & JFG_CAM_OVERRIDE_FLAG_PIT) != 0) {
            target_pitch = zone->pitch_offset;
        }
        if ((flags & JFG_CAM_OVERRIDE_FLAG_POS) != 0) {
            Vec3f *override_pos = jfgS32ToVec3f(override_pos_addr);

            *out_has_pos = 1;
            *override_pos = zone->target_pos;
            flags = zone->flags;
        }
        if ((flags & JFG_CAM_OVERRIDE_FLAG_HOLD) == 0) {
            *out_follow_mode = 0;
        }
    }

    blend = 1.0f;
    if (smooth_flag != 0) {
        blend = 1.0f - Powerf(gEngineDataVar_706, dt);
    }

    slot->yaw_offset += (target_yaw - slot->yaw_offset) * blend;
    slot->pitch_offset += (target_pitch - slot->pitch_offset) * blend;
    *out_yaw += slot->yaw_offset;
    *out_pitch += slot->pitch_offset;
}

void level_helper_10(s8 char_id, f32 scale) {
    s32 idx = char_id & 3;
    JfgAimOffsetTriplet *triplet_0 = jfgGetAimTriplet(&gEngineDataVar_137);
    JfgAimOffsetTriplet *triplet_1 = jfgGetAimTriplet(&gEngineDataVar_139);
    JfgAimOffsetTriplet *triplet_3 = jfgGetAimTriplet(&gEngineDataVar_143);

    triplet_0->points[0].y = jfgReadCharFloatParam(&gEngineDataVar_134, idx) * scale;
    triplet_1->points[0].y = jfgReadCharFloatParam(&gEngineDataVar_135, idx) * scale;
    triplet_3->points[0].y = jfgReadCharFloatParam(&gEngineDataVar_136, idx) * scale;

    triplet_0->points[1].y = jfgReadCharFloatParam(&gEngineDataVar_130, idx) * scale;
    triplet_1->points[1].y = jfgReadCharFloatParam(&gEngineDataVar_131, idx) * scale;
    gEngineDataVar_142 = jfgReadCharFloatParam(&gEngineDataVar_132, idx) * scale;
    triplet_3->points[1].y = jfgReadCharFloatParam(&gEngineDataVar_133, idx) * scale;
}

void level_helper_11(s16 *unused_param, s32 *sidekick_state_raw, s32 dt) {
    OpaquePtr state_ptr_raw = sidekick_state_raw;
    Wave3aCamLvlJfgSidekickState *state = state_ptr_raw;
    JfgActorObj *player_obj;
    JfgCamPlayerState *player_state;
    u8 char_mode;
    f32 target_scale;
    f32 damp;

    (void)unused_param;

    player_obj = state->target_obj;
    if (player_obj == NULL) {
        return;
    }

    player_state = player_obj->state_ptr;
    char_mode = player_state->char_mode;

    if ((char_mode == 2U) || (char_mode == JFG_PLAYER_MODE_FLIGHT)) {
        target_scale = 0.5f;
        damp = gEngineDataVar_707;
    } else if (char_mode == 1U) {
        target_scale = 0.75f;
        damp = gEngineDataVar_708;
    } else {
        target_scale = 1.0f;
        damp = 0.875f;
    }

    gEngineDataVar_150 += (target_scale - gEngineDataVar_150) * (1.0f - Powerf(damp, dt));
}

void sidekickInit(OpaquePtr sidekick_obj_raw, OpaquePtr setup_raw) {
    JfgActorObj *sidekick = sidekick_obj_raw;
    JfgSidekickInitDesc *setup = setup_raw;
    Wave3aCamLvlJfgSidekickState *state = sidekick->state_ptr;
    OpaquePtr sidekick_s16_raw = sidekick;
    s16 *sidekick_s16 = sidekick_s16_raw;

    state->target_obj = setup->target_obj;
    gEngineDataVar_150 = 1.0f;
    level_helper_15(sidekick_s16, &state->target_pos.x, &state->target_pos.y, &state->target_pos.z);

    objMoveXYZnocheck();
    objMoveXYZ(
        sidekick_obj_raw,
        state->target_pos.x - sidekick->pos.x,
        state->target_pos.y - sidekick->pos.y,
        state->target_pos.z - sidekick->pos.z
    );

    state->rot_x = 0;
    state->rot_y = 0;
    jfgHitInitObjectHit(
        sidekick,
        -1,
        1,
        2,
        0,
        0,
        0,
        JFG_SIDEKICK_HIT_RADIUS,
        JFG_SIDEKICK_HIT_RADIUS,
        1.0f,
        1.0f,
        JFG_SIDEKICK_HIT_FLAGS
    );

    state->pos = sidekick->pos;
    state->cursor_x = 0.0f;
    state->cursor_y = 0.0f;
    state->flags_94 = (u8)((cooperativeGame << 7) | (state->flags_94 & 0x7FU));
    sidekick->probe_index = 1;
}
