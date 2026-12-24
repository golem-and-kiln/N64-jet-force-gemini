/* Mizar boss hit, explosion damage distribution, and cutscene camera callbacks. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b05.h"

void mizarHitCallBack(OpaquePtr obj_raw, OpaquePtr hit_raw, OpaquePtr part_raw) {
    JfgMizarObj *mizar_obj = obj_raw;
    JfgMizarHitInfo *hit_info = hit_raw;
    JfgMizarHitRecord *hit_part = part_raw;
    Wave6aModsBossesJfgMizarState *mizar_state = mizar_obj->state;

    if (hit_part->def->active_flag <= 0) {
        return;
    }

    if (hit_info->hit_type == JFG_MIZAR_HIT_TYPE_SPURT) {
        s32 alpha = (s32)((*mizar_obj->alpha_ptr) * JFG_MIZAR_ALPHA_MAX_F);
        f32 neg_dir_x = -hit_info->dir.x;
        f32 neg_dir_y = -hit_info->dir.y;
        f32 neg_dir_z = -hit_info->dir.z;
        f32 dir_len = sqrtf((neg_dir_x * neg_dir_x) + (neg_dir_y * neg_dir_y) + (neg_dir_z * neg_dir_z));
        f32 norm_x = neg_dir_x / dir_len;
        f32 norm_y = neg_dir_y / dir_len;
        f32 norm_z = neg_dir_z / dir_len;
        s16 base_yaw = (s16)(Arctanf(norm_x, norm_z) + JFG_MIZAR_YAW_HALF_TURN);
        s16 base_pitch = (s16)Arctanf(norm_y, sqrtf((norm_x * norm_x) + (norm_z * norm_z)));
        s32 speed_min;
        s32 speed_max;
        s32 i;

        if ((mizar_state->flags & JFG_MIZAR_STATE_FLAG_LOW_SPURT) != 0) {
            speed_min = JFG_MIZAR_SPURT_LOW_SPEED_MIN;
            speed_max = JFG_MIZAR_SPURT_LOW_SPEED_MAX;
        } else {
            speed_min = JFG_MIZAR_SPURT_HIGH_SPEED_MIN;
            speed_max = JFG_MIZAR_SPURT_HIGH_SPEED_MAX;
        }

        for (i = 0; i < JFG_MIZAR_SPURT_COUNT; i++) {
            Vec3f spurt_vel;
            s16 angles[2];

            spurt_vel.x = 0.0f;
            spurt_vel.y = 0.0f;
            spurt_vel.z = -(f32)mathRnd(speed_min, speed_max);
            angles[0] = (s16)(mathRnd(-JFG_MIZAR_SPURT_ANGLE_JITTER, JFG_MIZAR_SPURT_ANGLE_JITTER) + base_yaw);
            angles[1] = (s16)(mathRnd(-JFG_MIZAR_SPURT_ANGLE_JITTER, JFG_MIZAR_SPURT_ANGLE_JITTER) + base_pitch);
            mathOneFloatPY(angles, &spurt_vel);

            bloodSpurtAdd(hit_part->pos.x, hit_part->pos.y, hit_part->pos.z,
                          spurt_vel.x, spurt_vel.y, spurt_vel.z,
                          alpha, JFG_MIZAR_SPURT_BLOOD_TYPE, JFG_MIZAR_SPURT_BLOOD_SCALE);
        }
    } else if ((mizar_state->flags & JFG_MIZAR_STATE_FLAG_LOW_SPURT) != 0) {
        s32 alpha = (s32)((*mizar_obj->alpha_ptr) * JFG_MIZAR_ALPHA_MAX_F);

        bloodHitSpriteAdd(hit_part->pos.x, hit_part->pos.y, hit_part->pos.z,
                          alpha, JFG_MIZAR_SPURT_BLOOD_TYPE);
        jfg_boss_snd_play_xyz((u16)mathRnd(JFG_MIZAR_HIT_SFX_MIN, JFG_MIZAR_HIT_SFX_MAX),
                              hit_part->pos, JFG_MIZAR_HIT_SFX_FLAGS);
    }
}

void mizarExplosionCallBack(OpaquePtr obj_raw, OpaquePtr explosion_raw, f32 damage_scale) {
    JfgMizarObj *mizar_obj = obj_raw;
    JfgMizarExplosion *explosion = explosion_raw;
    JfgMizarHitbox *hitbox = mizar_obj->hitbox;
    const JfgMizarBodyRegion *regions = jfg_mizar_body_regions();
    const JfgMizarRegionState *region_states = jfg_mizar_region_states();
    f32 max_dist_sq = gMod068_mizarinit_data_64;
    s32 region_idx;

    for (region_idx = 0; region_idx < JFG_MIZAR_BODY_REGION_COUNT; region_idx++) {
        s16 start_part = regions[region_idx].start_part;
        s16 end_part;
        s16 closest_part;
        f32 closest_dist_sq;
        f32 closest_dist;
        s16 part_idx;

        if ((start_part < 0) || (region_states[region_idx].active == 0)) {
            continue;
        }

        closest_part = -1;
        closest_dist_sq = max_dist_sq;
        end_part = regions[region_idx].end_part;

        for (part_idx = start_part; part_idx <= end_part; part_idx++) {
            JfgMizarHitboxPart *part = &hitbox->parts[part_idx];
            f32 dx = explosion->pos.x - part->pos.x;
            f32 dy = explosion->pos.y - part->pos.y;
            f32 dz = explosion->pos.z - part->pos.z;
            f32 dist_sq = ((dx * dx) + (dy * dy) + (dz * dz)) - (part->radius * part->radius);

            if (dist_sq < closest_dist_sq) {
                closest_dist_sq = dist_sq;
                closest_part = part_idx;
            }
        }

        if (closest_part < 0) {
            continue;
        }

        closest_dist = (closest_dist_sq < 0.0f) ? 0.0f : sqrtf(closest_dist_sq);
        if (closest_dist <= explosion->max_dist) {
            f32 damage = Cosf((s32)(explosion->falloff_rate * closest_dist)) * damage_scale;
            s16 range_start;
            s16 range_end;

            hitbox->total_hp = (s16)(hitbox->total_hp - (s32)damage);
            range_start = regions[region_idx].start_part;
            range_end = regions[region_idx].end_part;
            if (range_end >= range_start) {
                f32 per_part_damage = damage / (f32)((range_end - range_start) + 1);

                for (part_idx = range_start; part_idx <= range_end; part_idx++) {
                    JfgMizarHitboxPart *part = &hitbox->parts[part_idx];
                    part->damage = (s16)((f32)part->damage + per_part_damage);
                }
            }
        }
    }
}

void mizarCutCamera(s32 unused_arg, OpaquePtr cam_raw, s32 dt) {
    JfgMizarCam *cam = cam_raw;
    const Vec3f *look_target;
    s16 orbit_angle = gMod068_mizarinit_data_43;
    f32 orbit_radius = gMod068_mizarinit_data_49;
    f32 target_x = (Sinf((u32)(s32)orbit_angle) * orbit_radius) + jfg_mizar_cam_base_x();
    f32 target_y = gMod068_mizarinit_bss_90 + gMod068_mizarinit_data_48;
    f32 target_z = (Cosf((s32)orbit_angle) * orbit_radius) + gMod068_mizarinit_bss_89;
    f32 lerp_t = 1.0f - Powerf(gMod068_mizarinit_data_65, dt);
    f32 dx;
    f32 dy;
    f32 dz;
    s16 target_yaw;
    s16 target_pitch;

    (void)unused_arg;

    cam->pos.x += (target_x - cam->pos.x) * lerp_t;
    cam->pos.y += (target_y - cam->pos.y) * lerp_t;
    cam->pos.z += (target_z - cam->pos.z) * lerp_t;

    look_target = gMod068_mizarinit_data_47;
    dx = cam->pos.x - look_target->x;
    dy = cam->pos.y - look_target->y;
    dz = cam->pos.z - look_target->z;

    target_yaw = (s16)(JFG_MIZAR_YAW_HALF_TURN - Arctanf(dx, dz));
    target_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    cam->rot_x = dAngle(cam->rot_x, target_yaw, lerp_t);
    cam->rot_y = dAngle(cam->rot_y, target_pitch, lerp_t);
    cam->rot_z = dAngle(cam->rot_z, 0, lerp_t);
}
