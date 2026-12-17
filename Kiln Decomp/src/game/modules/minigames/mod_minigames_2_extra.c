/* Arcade cabinet orbit camera update with smoothed distance, elevation, and yaw/pitch tracking. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b14.h"

void arcadecameraUpdate(OpaquePtr cam_obj_raw, s32 delta_frames) {
    JfgArcadeCamObj *cam = cam_obj_raw;
    JfgArcadeCamGlobals *cam_cfg = jfgArcadeCamGlobals();
    f32 blend = 1.0f - Powerf(gMod075_arcadeinit_data_19, delta_frames);
    f32 dx;
    f32 dy;
    f32 dz;
    s16 desired_yaw;
    s16 desired_pitch;
    s32 step;

    cam_cfg->orbit_dist += (cam_cfg->target_dist - cam_cfg->orbit_dist) * blend;
    cam_cfg->orbit_height += (cam_cfg->target_height - cam_cfg->orbit_height) * blend;

    for (step = 0; step < delta_frames; step++) {
        s32 angle_step = mathDiffAngle((s32)cam_cfg->orbit_yaw, (s32)cam_cfg->target_yaw) >> 4;

        if (angle_step < -JFG_ARCADE_YAW_STEP_MAX) {
            cam_cfg->orbit_yaw = (s16)(cam_cfg->orbit_yaw - JFG_ARCADE_YAW_STEP_MAX);
        } else if (angle_step > JFG_ARCADE_YAW_STEP_MAX) {
            cam_cfg->orbit_yaw = (s16)(cam_cfg->orbit_yaw + JFG_ARCADE_YAW_STEP_MAX);
        } else {
            cam_cfg->orbit_yaw = (s16)(cam_cfg->orbit_yaw + angle_step);
        }
    }

    cam->pos.x = (Sinf((u32)(s32)cam_cfg->orbit_yaw) * cam_cfg->orbit_dist) + cam_cfg->pivot_pos.x;
    cam->pos.y = cam_cfg->pivot_pos.y + cam_cfg->orbit_height;
    cam->pos.z = cam_cfg->pivot_pos.z - (Cosf((s32)cam_cfg->orbit_yaw) * cam_cfg->orbit_dist);

    dx = cam->pos.x - cam_cfg->look_at_pos.x;
    dy = cam->pos.y - cam_cfg->look_at_pos.y;
    dz = cam->pos.z - cam_cfg->look_at_pos.z;

    desired_yaw = (s16)(JFG_ARCADE_YAW_HALF_TURN - Arctanf(dx, dz));
    desired_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    for (step = 0; step < delta_frames; step++) {
        cam->rot_x = (s16)(cam->rot_x + (mathDiffAngle((s32)cam->rot_x, (s32)desired_yaw) >> 4));
        cam->rot_y = (s16)(cam->rot_y + (mathDiffAngle((s32)cam->rot_y, (s32)desired_pitch) >> 4));
    }
}
