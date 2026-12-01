/* Chest item popup helpers and main/small cluster projectile initialization and control. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b03.h"

void chestinit_step_5(s16 obj_type, f32 pos_x, f32 pos_y, f32 pos_z, f32 param_x, f32 param_y, f32 scale) {
    JfgChestPopupSetup setup;
    OpaquePtr spawned_raw;

    hinttextFreeObject();

    setup.type_id = obj_type;
    setup.size_flags_hi = JFG_CHEST_POPUP_SIZE_HI;
    setup.size_flags_lo = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.param_0A = (s8)(s32)param_x;
    setup.param_0B = (s8)(s32)param_y;
    setup.scale = scale;

    spawned_raw = objSetupObject(&setup.type_id, 1);
    gMod082_chestinit_data_1 = spawned_raw;
    if (spawned_raw != NULL) {
        JfgChestPopupObj *spawned = spawned_raw;
        spawned->timer_3C = 0;
    }
}

void chestinit_step_6(void) {
    if (gMod082_chestinit_data_1 != NULL) {
        JfgChestPopupObj *popup = gMod082_chestinit_data_1;

        popup->active_flag = 1;
        gMod082_chestinit_data_1 = NULL;
    }
}

void mainclusterInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgClusterObj *obj = obj_raw;
    const JfgClusterDef *def = def_raw;
    Vec3f ray_start;
    Vec3f ray_end;
    f32 ray_radius;
    JfgClusterIntersectHit hit_info;

    obj->vel.z = -1.0f;
    obj->rot_x = def->rot_x;
    obj->rot_z = 0;
    obj->rot_y = def->rot_y;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    ray_start.x = obj->pos.x - (obj->vel.x * JFG_CLUSTER_INIT_RAY_DIST);
    ray_start.y = obj->pos.y - (obj->vel.y * JFG_CLUSTER_INIT_RAY_DIST);
    ray_start.z = obj->pos.z - (obj->vel.z * JFG_CLUSTER_INIT_RAY_DIST);
    ray_end.x = obj->pos.x + (obj->vel.x * JFG_CLUSTER_INIT_RAY_DIST);
    ray_end.y = obj->pos.y + (obj->vel.y * JFG_CLUSTER_INIT_RAY_DIST);
    ray_end.z = obj->pos.z + (obj->vel.z * JFG_CLUSTER_INIT_RAY_DIST);
    ray_radius = JFG_CLUSTER_INIT_RAY_RADIUS;

    trackMakePolylist(1.0f, &ray_start, &ray_end, &ray_radius, 0, 0, NULL, 0, 0, 0, 0, 0, 0);
    if (jfgB03ClusterGetIntersect(NULL, &ray_start, &ray_end, ray_radius, 1U, &hit_info) != 0) {
        obj->pos = ray_end;
    }

    obj->vel.x *= def->speed;
    obj->vel.y *= def->speed;
    obj->vel.z *= def->speed;

    obj->cluster.flags = 0;
    obj->cluster.timer = def->timer;
    obj->cluster.owner = def->owner;

    jfgB03InitObjectHit(
        obj,
        JFG_CLUSTER_MAIN_HEALTH,
        JFG_CLUSTER_HIT_TYPE,
        JFG_CLUSTER_HIT_GROUP,
        0,
        0,
        0,
        JFG_CLUSTER_HIT_RADIUS_XZ,
        JFG_CLUSTER_HIT_RADIUS_XZ,
        JFG_CLUSTER_HIT_RADIUS_Y_MIN,
        JFG_CLUSTER_HIT_RADIUS_Y_MAX,
        JFG_CLUSTER_HIT_MASK
    );
}

static void mainclusterSpawnSubclusters(
    const JfgClusterObj *obj,
    const Vec3f *explode_pos,
    s32 detonate_mode,
    const Vec3f *hit_normal
) {
    JfgSmallClusterSetup sub_setup;
    f32 speed_scale = gMod083_mainclusterinit_data_6;
    s32 sub_idx;

    sub_setup.type_id = JFG_CLUSTER_SUB_TYPE_ID;
    sub_setup.size_flags = 0;
    sub_setup.pos_x = (s16)(s32)explode_pos->x;
    sub_setup.pos_y = (s16)(s32)explode_pos->y;
    sub_setup.pos_z = (s16)(s32)explode_pos->z;
    sub_setup.timer = JFG_CLUSTER_SUB_TIMER;
    sub_setup.owner = obj->cluster.owner;

    for (sub_idx = 0; sub_idx < JFG_CLUSTER_SUB_COUNT; sub_idx++) {
        if ((detonate_mode == JFG_CLUSTER_DETONATE_HIT) && (hit_normal->y < gMod083_mainclusterinit_data_7)) {
            if (hit_normal->y <= gMod083_mainclusterinit_data_8) {
                sub_setup.rot_x = (s16)(sub_idx * JFG_CLUSTER_SUB_YAW_STEP);
                sub_setup.rot_y = (s16)mathRnd(JFG_CLUSTER_SUB_CEIL_PITCH_MIN, JFG_CLUSTER_SUB_CEIL_PITCH_MAX);
                sub_setup.speed = (f32)mathRnd(JFG_CLUSTER_SUB_CEIL_SPEED_MIN, JFG_CLUSTER_SUB_CEIL_SPEED_MAX) *
                                  speed_scale;
            } else {
                s16 base_yaw = (s16)(Arctanf(hit_normal->x, hit_normal->z) + JFG_CHEST_CAM_YAW_FLIP);
                f32 horiz_len = sqrtf((hit_normal->z * hit_normal->z) + (hit_normal->x * hit_normal->x));
                s16 base_pitch = (s16)Arctanf(hit_normal->y, horiz_len);

                sub_setup.rot_x = (s16)(mathRnd(-JFG_CLUSTER_SUB_WALL_ANGLE_SPREAD, JFG_CLUSTER_SUB_WALL_ANGLE_SPREAD) +
                                        base_yaw);
                sub_setup.rot_y = (s16)(mathRnd(-JFG_CLUSTER_SUB_WALL_ANGLE_SPREAD, JFG_CLUSTER_SUB_WALL_ANGLE_SPREAD) +
                                        base_pitch);
                sub_setup.speed = (f32)mathRnd(JFG_CLUSTER_SUB_WALL_SPEED_MIN, JFG_CLUSTER_SUB_WALL_SPEED_MAX) *
                                  speed_scale;
            }
        } else {
            sub_setup.rot_x = (s16)(sub_idx * JFG_CLUSTER_SUB_YAW_STEP);
            sub_setup.rot_y = (s16)mathRnd(JFG_CLUSTER_SUB_UP_PITCH_MIN, JFG_CLUSTER_SUB_UP_PITCH_MAX);
            sub_setup.speed = (f32)mathRnd(JFG_CLUSTER_SUB_UP_SPEED_MIN, JFG_CLUSTER_SUB_UP_SPEED_MAX) * speed_scale;
        }

        {
            OpaquePtr spawned_raw = objSetupObject(&sub_setup.type_id, 1);

            if (spawned_raw != NULL) {
                JfgChestPopupObj *spawned = spawned_raw;
                spawned->timer_3C = 0;
            }
        }
    }
}

void mainclusterControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgClusterObj *obj = obj_raw;
    Vec3f prev_pos;
    s32 step_ticks;
    f32 dt_f;
    f32 move_y;
    f32 water_y;
    f32 poly_radius;
    JfgClusterIntersectHit hit_info;
    s32 detonate_mode = JFG_CLUSTER_DETONATE_NONE;
    const Vec3f *explode_pos = NULL;

    runlinkSetDestructTimer(gMod083_mainclusterinit_data_1, JFG_CLUSTER_DESTRUCT_TIMER, JFG_CLUSTER_DESTRUCT_TIMER);
    obj->trigger_mask = 0;
    prev_pos = obj->pos;

    step_ticks = delta_time;
    if (obj->cluster.timer < step_ticks) {
        step_ticks = obj->cluster.timer;
    }
    dt_f = (f32)step_ticks;

    if ((obj->cluster.flags & JFG_CLUSTER_FLAG_IN_WATER) != 0) {
        f32 drag = Powerf(JFG_CLUSTER_WATER_DRAG, step_ticks);
        f32 vel_y = obj->vel.y;

        obj->vel.x *= drag;
        obj->vel.y = (Powerf(gMod083_mainclusterinit_data_2, step_ticks) *
                      (gMod083_mainclusterinit_data_3 - vel_y)) +
                     vel_y;
        move_y = obj->vel.y * dt_f;
        obj->vel.z *= drag;
    } else {
        f32 vel_y = obj->vel.y;

        move_y = (vel_y * dt_f) + (gMod083_mainclusterinit_data_4 * dt_f * dt_f);
        obj->vel.y = vel_y + (gMod083_mainclusterinit_data_5 * dt_f);
    }

    objMoveXYZ(obj, obj->vel.x * dt_f, move_y, obj->vel.z * dt_f);

    if (((trackPolyHeight(obj->pos.x, obj->pos.z, &water_y, JFG_CLUSTER_WATER_POLY_FLAG) &
          JFG_CLUSTER_WATER_POLY_FLAG) != 0) &&
        (obj->pos.y < water_y)) {
        if ((obj->cluster.flags & JFG_CLUSTER_FLAG_IN_WATER) == 0) {
            JfgClusterWaterRippleSetup ripple_setup;
            OpaquePtr ripple_raw;
            s16 saved_rot_y;
            f32 saved_y;

            ripple_setup.type_id = JFG_CLUSTER_RIPPLE_TYPE_ID;
            ripple_setup.size_flags = 0;
            ripple_setup.pos_x = (s16)(s32)obj->pos.x;
            ripple_setup.pos_y = (s16)(s32)water_y;
            ripple_setup.pos_z = (s16)(s32)obj->pos.z;
            ripple_setup.param_0A = JFG_CLUSTER_RIPPLE_PARAM_0A;
            ripple_setup.scale = JFG_CLUSTER_RIPPLE_SCALE;

            ripple_raw = objSetupObject(&ripple_setup.type_id, 1);
            if (ripple_raw != NULL) {
                JfgChestPopupObj *ripple = ripple_raw;
                ripple->timer_3C = 0;
            }

            saved_rot_y = obj->rot_y;
            saved_y = obj->pos.y;
            obj->rot_y = 0;
            obj->trigger_mask |= JFG_CLUSTER_TRIG_ENTER_WATER;
            obj->pos.y = water_y;
            partUpdateTriggers(obj, JFG_CLUSTER_PART_TRIGGER_SLOT);
            obj->pos.y = saved_y;
            obj->rot_y = saved_rot_y;

            jfgB03PlaySfxXYZ(JFG_CLUSTER_SFX_SPLASH, obj->pos, JFG_CLUSTER_SFX_FLAGS, NULL);
            obj->cluster.flags |= JFG_CLUSTER_FLAG_IN_WATER;
        } else if ((water_y - obj->pos.y) > JFG_CLUSTER_DEEP_WATER_DEPTH) {
            obj->trigger_mask |= JFG_CLUSTER_TRIG_DEEP_WATER;
            partUpdateTriggers(obj, JFG_CLUSTER_PART_TRIGGER_SLOT);
        }
    }

    poly_radius = JFG_CLUSTER_INIT_RAY_RADIUS;
    trackMakePolylist(
        1.0f,
        &prev_pos,
        &obj->pos,
        &poly_radius,
        JFG_CLUSTER_POLYLIST_EXCLUDE,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    if (jfgB03ClusterGetIntersect(obj, &prev_pos, &obj->pos, poly_radius, 1U, &hit_info) != 0) {
        detonate_mode = JFG_CLUSTER_DETONATE_HIT;
        explode_pos = &obj->pos;
    } else if (obj->hitbox->health_06 != JFG_CLUSTER_MAIN_HEALTH) {
        detonate_mode = JFG_CLUSTER_DETONATE_TIMER;
        explode_pos = &prev_pos;
    } else {
        obj->cluster.timer = (s16)(obj->cluster.timer - step_ticks);
        if (obj->cluster.timer <= 0) {
            detonate_mode = JFG_CLUSTER_DETONATE_TIMER;
            explode_pos = &obj->pos;
        }
    }

    if (detonate_mode != JFG_CLUSTER_DETONATE_NONE) {
        JfgClusterOwner *owner = obj->cluster.owner;

        if ((owner != NULL) && (owner->obj_type != JFG_CLUSTER_PLAYER_OBJ_TYPE)) {
            owner = NULL;
        }

        if ((obj->cluster.flags & JFG_CLUSTER_FLAG_IN_WATER) != 0) {
            jfgB03ExplosionStart(JFG_CLUSTER_EXP_UNDERWATER, *explode_pos, JFG_CLUSTER_EXP_RADIUS, owner);
        } else {
            jfgB03ExplosionStart(JFG_CLUSTER_EXP_AIR, *explode_pos, JFG_CLUSTER_EXP_RADIUS, owner);
            mainclusterSpawnSubclusters(obj, explode_pos, detonate_mode, &hit_info.normal);
        }

        jfgB03PlaySfxXYZ(JFG_CLUSTER_SFX_DETONATE, *explode_pos, JFG_CLUSTER_SFX_FLAGS, NULL);
        objFreeObject(obj);
    }
}

void smallclusterInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgClusterObj *obj = obj_raw;
    const JfgSmallClusterSetup *def = def_raw;

    obj->vel.z = -def->speed;
    obj->rot_x = def->rot_x;
    obj->rot_z = 0;
    obj->rot_y = def->rot_y;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    obj->rot_y = 0;
    obj->cluster.flags = 0;
    obj->cluster.timer = def->timer;
    obj->cluster.owner = def->owner;

    jfgB03InitObjectHit(
        obj,
        JFG_CLUSTER_SMALL_HEALTH,
        JFG_CLUSTER_HIT_TYPE,
        JFG_CLUSTER_HIT_GROUP,
        0,
        0,
        0,
        JFG_CLUSTER_HIT_RADIUS_XZ,
        JFG_CLUSTER_HIT_RADIUS_XZ,
        JFG_CLUSTER_HIT_RADIUS_Y_MIN,
        JFG_CLUSTER_HIT_RADIUS_Y_MAX,
        JFG_CLUSTER_HIT_MASK
    );
}
