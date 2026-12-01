/* Player squash collision checks, ceiling test, joypad polling, rumble dispatch, and charge limits. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b04.h"

void controlSquashCheckPrior(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 unused_param) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04PlayerControl *ctrl = ctrl_raw;
    JfgB04CollisionShape *shape = ctrl->shape;
    Vec3f bbox_min;
    Vec3f bbox_max;
    Vec3f sphere_positions[JFG_B04_MAX_COLLISION_SPHERES];
    Vec3s obj_rot;
    JfgB04ActorObj *best_hit = NULL;
    f32 best_y = 0.0f;
    u8 skip_mask = 0;
    s32 i = 0;

    (void)unused_param;

    bbox_min.x = obj->pos.x - shape->radius;
    bbox_min.y = obj->pos.y;
    bbox_min.z = obj->pos.z - shape->radius;
    bbox_max.x = obj->pos.x + shape->radius;
    bbox_max.y = obj->pos.y + shape->height;
    bbox_max.z = obj->pos.z + shape->radius;
    jfgB04HitCrateCheckBox(&bbox_min, &bbox_max, ctrl->ground_obj);

    if ((ctrl->move_state != JFG_B04_MOVE_STATE_6) &&
        (ctrl->move_state != JFG_B04_MOVE_STATE_8) &&
        (ctrl->move_state != JFG_B04_MOVE_STATE_7) &&
        (ctrl->move_state != JFG_B04_MOVE_STATE_12)) {
        return;
    }

    obj_rot = obj->rot;
    for (i = 0; i < ctrl->sphere_count; i++) {
        sphere_positions[i] = ctrl->prior_spheres[i];
        if (ctrl->shape->spheres[i]->rotate_flag != 0U) {
            mathOneFloatRPY(&obj_rot.x, &sphere_positions[i]);
        }
        sphere_positions[i].x += obj->pos.x;
        sphere_positions[i].y += obj->pos.y;
        sphere_positions[i].z += obj->pos.z;
    }

    skip_mask = ctrl->sphere_skip_mask;
    best_y = obj->pos.y + ctrl->shape->height;
    for (i = 0; i < ctrl->sphere_count; i++) {
        if ((skip_mask & 1U) == 0U) {
            f32 hit_y = 0.0f;
            JfgB04ActorObj *hit_obj = jfgB04SquashCheckSphere(
                &sphere_positions[i],
                ctrl->shape->spheres[i]->radius,
                ctrl->ground_obj,
                &hit_y
            );
            if ((hit_obj != NULL) && (hit_y <= best_y)) {
                best_y = hit_y;
                best_hit = hit_obj;
            }
        }
        skip_mask = (u8)(skip_mask >> 1);
    }

    if (best_hit != NULL) {
        if (ctrl->ground_obj != NULL) {
            ctrl->squash_ignore_timer = JFG_B04_SQUASH_IGNORE_FRAMES;
            ctrl->squash_ignore_obj = ctrl->ground_obj;
            ctrl->ground_obj = NULL;
            ctrl->ground_contact_16c = 0;
        } else {
            ctrl->squash_ignore_timer = JFG_B04_SQUASH_IGNORE_FRAMES;
            ctrl->squash_ignore_obj = best_hit;
            ctrl->knockback_timer = JFG_B04_KNOCKBACK_FRAMES;
            ctrl->knockback_vel_x = Sinf((u32)(s32)ctrl->facing_yaw) * JFG_B04_KNOCKBACK_SPEED_LIGHT;
            ctrl->knockback_vel_z = Cosf((s32)ctrl->facing_yaw) * JFG_B04_KNOCKBACK_SPEED_LIGHT;
        }
        return;
    }

    if ((ctrl->ground_obj != NULL) && (ctrl->ground_obj->def_ptr->crush_flag != 0)) {
        JfgB04CollisionShape *cur_shape = ctrl->shape;
        f32 cyl_bottom = obj->pos.y;
        f32 cyl_top = cyl_bottom + cur_shape->height + JFG_B04_SQUASH_CYL_PAD_Y;

        if (trackCylinderHeights(obj->pos.x, obj->pos.z, cyl_bottom, cyl_top, cur_shape->radius, 0, 0, NULL) != 0) {
            ctrl->squash_ignore_timer = JFG_B04_SQUASH_IGNORE_FRAMES;
            ctrl->squash_ignore_obj = ctrl->ground_obj;
            ctrl->ground_obj = NULL;
            ctrl->ground_contact_16c = 0;
        }
    }
}

void controlSquashCheckPost(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 frame_delta) {
    JfgB04ActorObj *obj = obj_raw;
    JfgB04PlayerControl *ctrl = ctrl_raw;
    JfgB04ActorObj *best_hit = NULL;
    f32 best_y = 0.0f;
    u8 skip_mask = 0;
    s32 i = 0;

    if (ctrl->squash_ignore_timer != 0) {
        ctrl->squash_ignore_timer = (s8)(ctrl->squash_ignore_timer - frame_delta);
        if (ctrl->squash_ignore_timer <= 0) {
            ctrl->squash_ignore_obj = NULL;
            ctrl->squash_ignore_timer = 0;
        }
    }

    if (ctrl->squash_trigger == JFG_B04_SQUASH_TRIG_CHECK) {
        ctrl->squash_active = 1U;
    } else if (ctrl->squash_trigger == JFG_B04_SQUASH_TRIG_BUMP) {
        JfgB04ActorObj *ground_obj = ctrl->ground_obj;
        s16 bump_angle = 0;

        ctrl->squash_ignore_timer = JFG_B04_SQUASH_IGNORE_FRAMES;
        ctrl->ground_obj = NULL;
        ctrl->squash_ignore_obj = ground_obj;
        bump_angle = (s16)Arctanf(obj->pos.x - ground_obj->pos.x, obj->pos.z - ground_obj->pos.z);
        ctrl->knockback_timer = JFG_B04_KNOCKBACK_FRAMES;
        ctrl->knockback_vel_x = Sinf((u32)(s32)bump_angle) * JFG_B04_KNOCKBACK_SPEED_HEAVY;
        ctrl->knockback_vel_z = Cosf((s32)bump_angle) * JFG_B04_KNOCKBACK_SPEED_HEAVY;
    }

    if (ctrl->squash_active == 0U) {
        return;
    }

    skip_mask = ctrl->sphere_skip_mask;
    best_y = obj->pos.y + ctrl->shape->height;
    for (i = 0; i < ctrl->sphere_count; i++) {
        if ((skip_mask & 1U) == 0U) {
            f32 hit_y = 0.0f;
            JfgB04ActorObj *hit_obj = jfgB04SquashCheckSphere(
                &ctrl->post_spheres[i],
                ctrl->shape->spheres[i]->radius,
                ctrl->ground_obj,
                &hit_y
            );
            if ((hit_obj != NULL) && (hit_y <= best_y)) {
                best_y = hit_y;
                best_hit = hit_obj;
            }
        }
        skip_mask = (u8)(skip_mask >> 1);
    }

    if (best_hit == NULL) {
        ctrl->squash_active = 0U;
        return;
    }

    ctrl->squash_ignore_timer = (s8)frame_delta;
    ctrl->squash_ignore_obj = best_hit;
    if (ctrl->ground_obj == NULL) {
        s32 dir_index = best_hit->squash_dir;
        s16 push_angle = 0;

        if (dir_index == 0) {
            push_angle = (s16)Arctanf(obj->pos.x - best_hit->pos.x, obj->pos.z - best_hit->pos.z);
        } else {
            push_angle = (s16)((dir_index * JFG_B04_SQUASH_DIR_SCALE) + JFG_B04_SQUASH_DIR_OFFSET);
        }
        ctrl->knockback_timer = JFG_B04_KNOCKBACK_FRAMES;
        ctrl->knockback_vel_x = Sinf((u32)(s32)push_angle) * JFG_B04_KNOCKBACK_SPEED_LIGHT;
        ctrl->knockback_vel_z = Cosf((s32)push_angle) * JFG_B04_KNOCKBACK_SPEED_LIGHT;
    }

    ctrl->standing_state = 0;
    ctrl->squash_amount = (best_y - obj->pos.y) / ctrl->shape->height;
    if (obj->vel.y > 0.0f) {
        obj->vel.y = 0.0f;
    }
}

s32 controlCeiling(f32 x, f32 y, f32 z, f32 height, s32 obj_ptr) {
    Vec3f start;
    Vec3f end;
    JfgB04TrackIntersectInfo intersect_info;
    s32 obj_word = obj_ptr;
    s32 has_headroom = 1;

    start.x = x;
    start.y = y;
    start.z = z;
    end.x = x;
    end.y = y + height;
    end.z = z;
    memset(&intersect_info, 0, sizeof(intersect_info));

    jfgB04TrackMakePolylistCeiling(&start, &end, &obj_word);
    if ((jfgB04TrackGetIntersectCeiling(&start, &end, obj_word, &intersect_info) != 0) &&
        ((intersect_info.surface_flags & JFG_B04_CEIL_BLOCK_FLAGS) != 0U)) {
        has_headroom = 0;
    }
    return has_headroom;
}

void controlDisableJoypad(s32 disable) {
    disablejoy = disable;
}

void controlReadJoypad(s32 port) {
    if ((port >= 0) && (port < JFG_B04_MAX_JOYPAD_PORTS) && (disablejoy == 0)) {
        controlXjoy = joyGetStickX(port);
        gEngineStateVar_162 = joyGetAbsX(port);
        controlYjoy = joyGetStickY(port);
        gEngineStateVar_163 = joyGetAbsY(port);
        controlKeys = joyGetButtons(port);
        controlDkeys = joyGetPressed(port);
        gEngineStateVar_161 = joyGetReleased(port);
        return;
    }

    controlXjoy = 0;
    gEngineStateVar_162 = 0;
    controlYjoy = 0;
    gEngineStateVar_163 = 0;
    controlKeys = 0;
    controlDkeys = 0;
    gEngineStateVar_161 = 0;
}

void controlSetRumble(s32 base_mask, s32 rumble_type, s32 strength) {
    const u8 *rumble_masks = jfgB04GetRumbleMaskTable();
    const u8 *rumble_strengths = jfgB04GetRumbleStrengthTable();
    const f32 *rumble_durations = jfgB04GetRumbleDurationTable();
    s32 mask = base_mask;

    if ((rumble_type >= 0) && (rumble_type < JFG_B04_RUMBLE_TYPE_COUNT)) {
        mask = base_mask | (s32)rumble_masks[rumble_type];
    }

    if (strength >= JFG_B04_RUMBLE_THRESH_LOW) {
        if (strength >= JFG_B04_RUMBLE_THRESH_HIGH) {
            mask |= 4;
        } else if (strength >= JFG_B04_RUMBLE_THRESH_MID) {
            mask |= 2;
        } else {
            mask |= 1;
        }
    }

    if (mask != 0) {
        s32 idx = mask & JFG_B04_RUMBLE_MASK_BITS;
        /* TODO: binary receives controller port in $a0 before base_mask ($a1); game_api.h types controlSetRumble(s32, s32, s32). */
        rumbleMax(0, (s32)rumble_strengths[idx], rumble_durations[idx]);
    }
}

s32 controlGetMaxCharge(OpaquePtr char_data_raw, u8 weapon_id) {
    JfgB04CharState *char_state = char_data_raw;

    if (weapon_id == JFG_B04_WEAPON_COMPANION) {
        return JFG_B04_CHARGE_COMPANION_MAX;
    }
    if (weapon_id == JFG_B04_WEAPON_FLAME) {
        return JFG_B04_CHARGE_FLAME_MAX;
    }
    return (s32)char_state->charge_levels[weapon_id] << 5;
}
