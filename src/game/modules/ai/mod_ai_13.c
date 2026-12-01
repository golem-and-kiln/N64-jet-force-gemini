/* Jet Force Gemini smallcluster projectile, cutcamera controller, and damagecrate init. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b04.h"

void smallclusterControl(OpaquePtr cluster_raw, s32 delta_frames) {
    JfgSmallClusterObject *cluster = cluster_raw;
    Vec3f prev_pos;
    Vec3f *detonate_pos = NULL;
    s32 step_frames = delta_frames;
    s32 detonate = 0;
    f32 dt;
    f32 dy;
    f32 ground_y = 0.0f;
    f32 poly_radius = 8.0f;
    u32 intersect_info[12];

    runlinkSetDestructTimer(gMod083_mainclusterinit_data_1, 0xC8, 0xA);
    cluster->runtime_flags = 0;
    cluster->rot_x = (s16)(cluster->rot_x + (step_frames << 8));
    prev_pos = cluster->pos;

    if ((s32)cluster->lifetime_timer < step_frames) {
        step_frames = (s32)cluster->lifetime_timer;
    }
    dt = (f32)step_frames;

    if ((cluster->cluster_flags & JFG_CLUSTER_FLAG_GROUNDED) != 0U) {
        f32 drag = Powerf(0.875f, step_frames);

        cluster->vel_x *= drag;
        cluster->vel_y = (Powerf(gMod083_mainclusterinit_data_9, step_frames) *
                          (gMod083_mainclusterinit_data_10 - cluster->vel_y)) +
                         cluster->vel_y;
        dy = cluster->vel_y * dt;
        cluster->vel_z *= drag;
    } else if ((cluster->cluster_flags & JFG_CLUSTER_FLAG_FALLING) != 0U) {
        f32 drag = Powerf(gMod083_mainclusterinit_data_11, step_frames);

        cluster->vel_x *= drag;
        cluster->vel_y = (Powerf(gMod083_mainclusterinit_data_12, step_frames) *
                          (-0.75f - cluster->vel_y)) +
                         cluster->vel_y;
        dy = cluster->vel_y * dt;
        cluster->vel_z *= drag;
    } else {
        f32 vel_y = cluster->vel_y;

        dy = (vel_y * dt) + (gMod083_mainclusterinit_data_13 * dt * dt);
        cluster->vel_y = vel_y + (gMod083_mainclusterinit_data_14 * dt);
    }

    objMoveXYZ(cluster, cluster->vel_x * dt, dy, cluster->vel_z * dt);

    if (cluster->vel_y < -3.0f) {
        cluster->cluster_flags = (u8)(cluster->cluster_flags | JFG_CLUSTER_FLAG_FALLING);
    }

    if ((trackPolyHeight(cluster->pos.x, cluster->pos.z, &ground_y, JFG_CLUSTER_POLY_HEIGHT_MASK) &
         JFG_CLUSTER_POLY_HEIGHT_MASK) != 0) {
        f32 cur_y = cluster->pos.y;

        if (cur_y < ground_y) {
            if ((cluster->cluster_flags & JFG_CLUSTER_FLAG_GROUNDED) == 0U) {
                s16 saved_rot_y = cluster->rot_y;
                Vec3f bounce_pos = cluster->pos;

                cluster->pos.y = ground_y;
                cluster->rot_y = 0;
                cluster->runtime_flags |= 5;
                partUpdateTriggers(cluster, 2);
                cluster->rot_y = saved_rot_y;
                cluster->pos.y = cur_y;

                jfgAiPlaySndXYZ(JFG_CLUSTER_SFX_BOUNCE, bounce_pos, 4U, NULL);
                cluster->cluster_flags = (u8)(cluster->cluster_flags | JFG_CLUSTER_FLAG_GROUNDED);
            } else if ((ground_y - cur_y) > 16.0f) {
                cluster->runtime_flags |= 2;
                partUpdateTriggers(cluster, 2);
            }
        }
    }

    if ((cluster->cluster_flags & JFG_CLUSTER_FLAG_GROUNDED) != 0U) {
        objAnimDframe(cluster, JFG_CLUSTER_ANIM_GROUND_RATE, dt);
    } else if ((cluster->cluster_flags & JFG_CLUSTER_FLAG_FALLING) != 0U) {
        u8 next_phase;

        objAnimDframe(cluster, JFG_CLUSTER_ANIM_AIR_RATE, dt);
        next_phase = (u8)(cluster->spin_phase + (delta_frames * 2));
        cluster->spin_phase = next_phase;
        cluster->rot_z = (s16)(mathSin((u32)(((s32)(s8)next_phase) * 256)) >> 4);
    }

    trackMakePolylist(
        1.0f,
        &prev_pos,
        &cluster->pos,
        &poly_radius,
        JFG_CLUSTER_POLY_COLLIDE_MASK,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (jfgAiTrackGetIntersect(cluster, &prev_pos, &cluster->pos, poly_radius, 1U, intersect_info) != 0) {
        detonate = 2;
        detonate_pos = &cluster->pos;
    } else if (cluster->hitbox->hit_value != JFG_CLUSTER_HIT_FULL) {
        detonate = 1;
        detonate_pos = &prev_pos;
    } else {
        cluster->lifetime_timer = (s16)(cluster->lifetime_timer - delta_frames);
        if (cluster->lifetime_timer <= 0) {
            detonate = 1;
            detonate_pos = &cluster->pos;
        }
    }

    if (detonate != 0) {
        JfgClusterOwnerObj *owner = cluster->owner_obj;
        s16 exp_x = (s16)(s32)detonate_pos->x;
        s16 exp_y = (s16)(s32)detonate_pos->y;
        s16 exp_z = (s16)(s32)detonate_pos->z;

        if ((owner != NULL) && (owner->obj_type != 1)) {
            owner = NULL;
        }

        if ((cluster->cluster_flags & JFG_CLUSTER_FLAG_GROUNDED) != 0U) {
            explosionStart(6, exp_x, exp_y, exp_z, 0xE, jfgAiClusterOwnerToS32(owner));
        } else {
            explosionStart(8, exp_x, exp_y, exp_z, 0xE, jfgAiClusterOwnerToS32(owner));
            if (multiPlayerGame == 0U) {
                JfgClusterChildSetup child_setup;
                s32 i;

                child_setup.type_id = JFG_CLUSTER_CHILD_OBJ_TYPE;
                child_setup.reserved_02 = 0;
                child_setup.pos_x = exp_x;
                child_setup.pos_y = exp_y;
                child_setup.pos_z = exp_z;
                child_setup.param_0E = 0x78;
                child_setup.scale = gMod083_mainclusterinit_data_15;
                child_setup.param_1C = 0x0E;
                child_setup.reserved_1D[0] = 0;
                child_setup.reserved_1D[1] = 0;
                child_setup.reserved_1D[2] = 0;
                child_setup.owner = owner;

                for (i = 0; i < 4; i++) {
                    OpaquePtr child;

                    child_setup.rot_x = (s16)(cluster->rot_x + (i << 14));
                    child_setup.rot_y = (s16)mathRnd(0x1000, 0x2000);
                    child_setup.speed_xz = (f32)mathRnd(0x32, 0x50) * gMod083_mainclusterinit_data_16;
                    child_setup.speed_y = (f32)mathRnd(0xF, 0x19) * gMod083_mainclusterinit_data_17;
                    child = jfgAiSetupClusterChild(&child_setup);
                    if (child != NULL) {
                        jfgAiSetSpawnedOwnerZero(child);
                    }
                }
            }
        }

        jfgAiPlaySndXYZ(JFG_CLUSTER_SFX_EXPLODE, *detonate_pos, 4U, NULL);
        objFreeObject(cluster);
    }
}

void cutcameraInit(OpaquePtr cutcam_raw, OpaquePtr setup_raw) {
    JfgCutcameraObject *cutcam = cutcam_raw;
    JfgCutcameraSetup *setup = setup_raw;
    JfgCutcameraState *state = cutcam->state;

    state->duration = (s16)objTvTimes((s32)setup->duration);
    state->camera_id = setup->camera_id;
    cutcam->rot_z = setup->rot_z;
    cutcam->rot_y = setup->rot_y;
    cutcam->rot_x = setup->rot_x;
}

void cutcameraActivate(s32 camera_id) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    JfgCutcameraObject **obj_list = jfgAiGetObjList(&start_idx, &end_idx);
    s32 i;

    for (i = start_idx; i < end_idx; i++) {
        JfgCutcameraObject *obj = obj_list[i];

        if (obj->obj_type == JFG_CUTCAM_OBJ_TYPE) {
            JfgCutcameraState *state = obj->state;

            if (camera_id == (s32)state->camera_id) {
                JfgAiPlayerObject *player = jfgAiGetPlayerObject(0);

                player->state->cutcamera_obj = obj;
                joyDisable(0);
                mainPauseDisable(JFG_PAUSE_LOCK_FRAMES);
                state->cam_saved_flag = 0U;
                state->remaining_time = state->duration;
                amSetMuteMode(2);
                frontSetInstrumentsHide(1);
                return;
            }
        }
    }
}

void cutcameraControl(OpaquePtr cutcam_raw, s32 delta_frames) {
    JfgCutcameraObject *cutcam = cutcam_raw;
    JfgCutcameraState *state = cutcam->state;
    s16 remaining = state->remaining_time;

    if (remaining == 0) {
        return;
    }

    if (delta_frames < (s32)remaining) {
        state->remaining_time = (s16)(remaining - delta_frames);
    } else {
        JfgAiPlayerObject *player = jfgAiGetPlayerObject(0);
        JfgAiPlayerState *player_state = player->state;
        JfgCutcameraEntry *cam = &jfgAiGetCamList()[player_state->player_idx];

        state->remaining_time = 0;
        player_state->cutcamera_obj = NULL;
        cam->pos = state->saved_cam_pos;
        cam->rot_x = state->saved_rot_x;
        cam->rot_y = state->saved_rot_y;
        cam->rot_z = state->saved_rot_z;

        amSetMuteMode(0);
        frontSetInstrumentsHide(0);
        joyEnable((s32)player_state->player_idx);
        if (runlinkIsModuleLoaded(JFG_CUTCAM_RAIN_MODULE_ID) != 0) {
            rainResetCamera();
        }
    }
}

void cutcameraUpdate(OpaquePtr cam_raw, OpaquePtr cutcam_raw, s32 unused_arg) {
    JfgCutcameraEntry *cam = cam_raw;
    JfgCutcameraObject *cutcam = cutcam_raw;
    JfgCutcameraState *state = cutcam->state;

    (void)unused_arg;

    if (state->cam_saved_flag == 0U) {
        state->saved_cam_pos = cam->pos;
        state->saved_rot_x = cam->rot_x;
        state->saved_rot_y = cam->rot_y;
        state->saved_rot_z = cam->rot_z;
        state->cam_saved_flag = 1U;
    }

    cam->pos = cutcam->pos;
    cam->rot_x = (s16)(JFG_CUTCAM_PITCH_FLIP - cutcam->rot_x);
    cam->rot_y = (s16)(-cutcam->rot_y);
    cam->rot_z = cutcam->rot_z;

    if (runlinkIsModuleLoaded(JFG_CUTCAM_RAIN_MODULE_ID) != 0) {
        rainResetCamera();
    }
}

OpaquePtr damagecrateinit_step_1(s16 obj_type) {
    switch (obj_type) {
        case 309:
            return &gMod087_damagecrateinit_data_2;
        case 360:
            return &gMod087_damagecrateinit_data_3;
        case 369:
            return &gMod087_damagecrateinit_data_4;
        case 424:
            return &gMod087_damagecrateinit_data_5;
        case 451:
            return &gMod087_damagecrateinit_data_8;
        case JFG_CRATE_TYPE_734:
        case JFG_CRATE_TYPE_735:
            return &gMod087_damagecrateinit_data_9;
        case JFG_CRATE_TYPE_716:
            return &gMod087_damagecrateinit_data_10;
        case 88:
            return &gMod087_damagecrateinit_data_11;
        default:
            return &gMod087_damagecrateinit_data_6;
    }
}

s32 damagecrateinit_step_2(OpaquePtr obj_raw, s32 count, OpaquePtr src_pts_raw, s32 *dst_pts_raw) {
    JfgDamageCrateObject *crate = obj_raw;
    Vec3f *src_pts = src_pts_raw;
    Vec3f *dst_pts = jfgAiS32PtrToVec3f(dst_pts_raw);
    f32 scale = crate->scale;
    f32 origin_x = crate->pos.x;
    f32 origin_y = crate->pos.y;
    f32 origin_z = crate->pos.z;
    f32 sin_scaled = Sinf((u32)(s32)crate->rot_x) * scale;
    f32 cos_val = Cosf((s32)crate->rot_x);
    s32 remaining = count;

    if (count != 0) {
        f32 cos_scaled = cos_val * scale;
        s32 left = count - 1;

        do {
            f32 sx = src_pts->x;
            f32 sy = src_pts->y;
            f32 sz = src_pts->z;

            remaining = left;
            dst_pts->x = (sx * cos_scaled) + (sz * sin_scaled) + origin_x;
            dst_pts->y = (sy * scale) + origin_y;
            dst_pts->z = ((sz * cos_scaled) - (sx * sin_scaled)) + origin_z;
            src_pts++;
            dst_pts++;
            left--;
        } while (left != 0);
    }

    return remaining;
}

void damagecrateInit(OpaquePtr crate_raw, OpaquePtr setup_raw, s32 respawn_flag) {
    JfgDamageCrateObject *crate = crate_raw;
    JfgDamageCrateSetup *setup = setup_raw;
    JfgDamageCrateState *state = crate->state;
    JfgDamageCrateDef *def = crate->def;
    JfgDamageCrateTypeInfo *crate_info = NULL;
    f32 **heights = NULL;
    s32 height_count = 0;
    f32 scale_factor = (f32)setup->scale_byte * 0.015625f;

    if (scale_factor < gMod087_damagecrateinit_data_12) {
        scale_factor = gMod087_damagecrateinit_data_12;
    }

    crate->scale = def->base_scale * scale_factor;
    state->base_height = def->base_height * scale_factor;
    if (crate->height_out_ptr != NULL) {
        *crate->height_out_ptr = 0.0f;
    }

    crate->rot_x = (s16)((s32)setup->yaw_byte << 8);
    if (respawn_flag == 0) {
        state->level_obj_id = (s32)levelGetObjectID(1);
    }
    crate->model_slot = 0;

    jfgAiInitCrateHitbox(crate, -1, 0, 8, 0, 0, 0, 32.0f, 32.0f, -1.0f, 1.0f, 1U);

    crate_info = damagecrateinit_step_1(setup->obj_type);
    state->bounce_timer = 0x20;
    state->hit_flash_timer = 0;
    state->health = crate_info->health;
    state->ground_y = crate->pos.y;

    height_count = jfgAiTrackGetHeights(crate->pos.x, crate->pos.z, JFG_CRATE_HEIGHT_MASK, &heights);
    if ((height_count == 0) || (state->ground_y < *heights[height_count - 1])) {
        state->on_ground = 1;
        state->fall_state = 0;
    } else {
        f32 target_y = state->ground_y;
        s32 matched_idx = -1;
        s32 i;

        for (i = 0; i < height_count; i++) {
            f32 h = *heights[i];

            if (((target_y - 5.0f) <= h) && (h <= (target_y + 5.0f))) {
                matched_idx = i;
                break;
            }
        }

        if (matched_idx == -1) {
            state->on_ground = 0;
            state->fall_state = 2;
        } else {
            state->on_ground = -0xF;
            state->ground_y = *heights[matched_idx] + 1.0f;
            state->fall_state = 0;
        }
    }

    crate->vel_y = 0.0f;
    state->support_obj = NULL;
    state->wobble_flag = 0;
    crate->damage_accum = 0;

    if (levelObjectFlagSet(state->level_obj_id) != 0) {
        s16 obj_type = setup->obj_type;

        if ((obj_type != JFG_CRATE_TYPE_716) &&
            (obj_type != JFG_CRATE_TYPE_734) &&
            (obj_type != JFG_CRATE_TYPE_735)) {
            crate->model_slot = (s8)(crate->def->model_slot_count - 1);
            crate->hitbox->flags = (u16)(crate->hitbox->flags & JFG_CRATE_HIT_SOLID_MASK);
            if (((state->on_ground & 0xF0) != 0) && (crate->height_out_ptr != NULL)) {
                *crate->height_out_ptr = state->base_height;
            }
        }
    }
}
