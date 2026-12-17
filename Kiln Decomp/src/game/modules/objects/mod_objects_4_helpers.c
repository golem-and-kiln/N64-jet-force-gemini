/* Vela player swimming, underwater bubbles, death fall/bubbles, and ledge climb step handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b24.h"

static f32 girlSampleVelCurve(const f32 *curve, f32 speed) {
    s32 idx = (s32)speed;
    f32 base = curve[idx];
    f32 next = curve[idx + 1];

    return base + ((next - base) * (speed - (f32)idx));
}

static s16 girlClampTilt(s16 tilt) {
    if (tilt < -JFG_B24_SWIM_TILT_LIMIT) {
        return -JFG_B24_SWIM_TILT_LIMIT;
    }
    if (tilt > JFG_B24_SWIM_TILT_LIMIT) {
        return JFG_B24_SWIM_TILT_LIMIT;
    }
    return tilt;
}

static void girlSpawnBubbleAt(const Vec3f *pos, f32 intensity_scale, f32 water_level) {
    JfgB24BubbleSetup setup;
    JfgB24ActorObj *spawned;

    setup.type_id = JFG_B24_BUBBLE_OBJ_TYPE;
    setup.size_flags = JFG_B24_BUBBLE_SIZE_FLAGS;
    setup.reserved_03 = 0U;
    setup.pos_x = (s16)(s32)pos->x;
    setup.pos_y = (s16)(s32)pos->y;
    setup.pos_z = (s16)(s32)pos->z;
    setup.param_0a = (s16)mathRnd(-0x8000, 0x7FFF);
    setup.intensity_0c = (f32)mathRnd(0, 0x23) * intensity_scale;
    setup.water_level_10 = water_level;

    spawned = jfgB24ObjFromSetup(objSetupObject(&setup.type_id, 1));
    if (spawned != NULL) {
        spawned->parent_def = NULL;
    }
}

void girlcontrol_step_24(
    OpaquePtr player_obj_raw,
    OpaquePtr ctrl_raw,
    f32 target_speed,
    s16 target_yaw,
    f32 dt_f
) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24GirlCtrl *ctrl = ctrl_raw;
    s32 dt_int = (s32)dt_f;
    f32 swim_surface_depth = jfgB24GetGirlSwimSurfaceDepth();
    const u32 *mode_keys = jfgB24GetControlModeKeys();
    f32 abs_fwd_vel;
    s16 prev_facing_yaw;
    s16 target_roll;
    s16 target_pitch;
    f32 yaw_interp;
    f32 swim_yaw_interp;

    ctrl->aim_flash &= 0xF0U;
    if (jfgB24ControlCeiling(player_obj->pos, JFG_B24_CEIL_HEIGHT, JFG_B24_CEIL_RADIUS) == 0) {
        ctrl->swim_flag_1fb = 1U;
    } else {
        ctrl->swim_flag_1fb = 0U;
    }

    if ((ctrl->in_water != 0U) &&
        ((gMod015_girlcontrol_bss_8 < ctrl->water_depth) || (ctrl->water_flag_533 != 0U))) {
        if (ctrl->water_depth < swim_surface_depth) {
            ctrl->reset_flag_19e = 1;
        }

        if (((mode_keys[3] & (u32)controlDkeys) != 0U) &&
            (ctrl->water_depth < swim_surface_depth) &&
            (ctrl->swim_flag_1fb == 0U)) {
            ctrl->turn_flag_57A = 0;
            ctrl->fall_start_y = player_obj->pos.y;
            player_obj->vel.y += JFG_B24_SWIM_JUMP_VEL_Y;
            if (ctrl->platform_obj != NULL) {
                player_obj->vel.y -= ctrl->platform_obj->vel.y;
            }
            girlcontrol_step_16(player_obj, ctrl, JFG_B24_GIRL_ANIM_JUMP, 0.0f);
            ctrl->move_state = JFG_B24_MOVE_AIR;
            ctrl->fall_anim_flag = 0;
            ctrl->jet_fuel_594 = 0.0f;
            charSpeak(player_obj, 0U);
        } else {
            f32 target_blend;
            f32 target_vy;
            JfgB24ModelInst *lod_model;

            girlcontrol_step_23(ctrl);
            if ((mode_keys[4] & (u32)controlKeys) != 0U) {
                target_blend = 1.0f;
                target_vy = 0.0f;
            } else if ((mode_keys[3] & (u32)controlKeys) != 0U) {
                target_blend = 1.0f;
                target_vy = (ctrl->water_depth < gMod015_girlcontrol_bss_10)
                    ? 0.0f
                    : JFG_B24_SWIM_DIVE_VEL_Y;
            } else {
                target_blend = jfgB24GetGirlSwimIdleBlend();
                target_vy = 0.0f;
            }

            ctrl->jet_fuel_594 += (target_blend - ctrl->jet_fuel_594) *
                                  (1.0f - Powerf(JFG_B24_SWIM_BLEND_BASE, dt_int));
            player_obj->vel.y += (target_vy - player_obj->vel.y) *
                                 (1.0f - Powerf(gMod015_girlcontrol_data_96, dt_int));

            lod_model = player_obj->model_insts[(s32)player_obj->lod_idx];
            if (lod_model->joint_positions_68[1].y < ctrl->water_level) {
                if (ctrl->bubble_snd_flag_12f != 0) {
                    u16 sfx_id = (u16)((mathRnd(0, 2) + JFG_B24_BUBBLE_SFX_BASE) & 0xFFFF);

                    jfgB24PlaySndXYZ(sfx_id, player_obj->pos, JFG_B24_BUBBLE_SFX_PRIO, NULL);
                }
                if (ctrl->bubble_spawn_flag_12e != 0) {
                    girlcontrol_step_25(player_obj, ctrl, 0, jfgB24FloatBits(36.5f));
                }
            }
        }
    } else if ((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) {
        girlcontrol_step_16(player_obj, ctrl, (s32)girlcontrol_step_15(ctrl), 0.0f);
        ctrl->move_state = JFG_B24_MOVE_IDLE;
        ctrl->fall_anim_flag = 0;
        ctrl->jet_fuel_594 = 0.0f;
    } else {
        ctrl->move_state = JFG_B24_MOVE_AIR;
        ctrl->fall_anim_flag = 0;
        ctrl->jet_fuel_594 = 0.0f;
    }

    ctrl->side_vel *= Powerf(gMod015_girlcontrol_data_97, dt_int);
    if ((gMod015_girlcontrol_data_98 < ctrl->side_vel) &&
        (ctrl->side_vel < gMod015_girlcontrol_data_99)) {
        ctrl->side_vel = 0.0f;
    }

    jfgB24ControlWalkingBack(
        player_obj,
        ctrl,
        &target_speed,
        target_yaw,
        JFG_B24_WALK_BACK_STOP_YAW,
        JFG_B24_WALK_BACK_START_YAW,
        JFG_B24_WALK_FWD_SPEED,
        JFG_B24_WALK_BACK_SPEED
    );

    if (ctrl->walking_back == 0U) {
        target_speed = -target_speed;
    } else {
        target_yaw = (s16)(target_yaw + 0x8000);
    }

    abs_fwd_vel = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    yaw_interp = girlSampleVelCurve(jfgB24GetGirlSwimYawCurve(), abs_fwd_vel);
    prev_facing_yaw = ctrl->facing_yaw;
    ctrl->facing_yaw = dAngle(
        ctrl->facing_yaw,
        target_yaw,
        1.0f - Powerf(1.0f - yaw_interp, dt_int)
    );

    ctrl->forward_vel += (target_speed - ctrl->forward_vel) *
                         (1.0f - Powerf(gMod015_girlcontrol_data_100, dt_int));

    abs_fwd_vel = (ctrl->forward_vel < 0.0f) ? -ctrl->forward_vel : ctrl->forward_vel;
    swim_yaw_interp = girlSampleVelCurve(jfgB24GetGirlSwimPitchYawCurve(), abs_fwd_vel);
    ctrl->swim_yaw = dAngle(
        ctrl->swim_yaw,
        ctrl->facing_yaw,
        1.0f - Powerf(1.0f - swim_yaw_interp, dt_int)
    );

    target_roll = girlClampTilt((s16)((f32)(s16)(ctrl->facing_yaw - prev_facing_yaw) * (3.0f + abs_fwd_vel)));
    ctrl->swim_roll_12c = dAngle(
        ctrl->swim_roll_12c,
        target_roll,
        1.0f - Powerf(gMod015_girlcontrol_data_101, dt_int)
    );
    jfgB24PushGirlBoneWord(JFG_B24_BONE_ROLL_TAG);
    jfgB24PushGirlBoneWord(ctrl->swim_roll_12c);

    target_pitch = 0;
    if (player_obj->anim_id == JFG_B24_GIRL_ANIM_SWIM_FAST) {
        target_pitch = girlClampTilt((s16)Arctanf(player_obj->vel.y, abs_fwd_vel));
    }
    ctrl->swim_pitch_12a = dAngle(
        ctrl->swim_pitch_12a,
        target_pitch,
        1.0f - Powerf(gMod015_girlcontrol_data_102, dt_int)
    );
    jfgB24PushGirlBoneWord(JFG_B24_BONE_PITCH_TAG);
    jfgB24PushGirlBoneWord(ctrl->swim_pitch_12a);
}

void girlcontrol_step_25(
    OpaquePtr player_obj_raw,
    OpaquePtr ctrl_raw,
    s32 unused_arg2,
    s32 unused_arg3
) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24GirlCtrl *ctrl = ctrl_raw;
    JfgB24ModelInst *primary_model = player_obj->model_insts[0];
    JfgB24ModelData *model_data;

    (void)unused_arg2;
    (void)unused_arg3;

    if (primary_model == NULL) {
        return;
    }

    model_data = primary_model->model_data;
    if ((model_data == NULL) || ((s32)model_data->joint_count_2d < 2)) {
        return;
    }

    if (primary_model->joint_positions_68[1].y < ctrl->water_level) {
        girlSpawnBubbleAt(
            &primary_model->joint_positions_68[1],
            gMod015_girlcontrol_data_103,
            ctrl->water_level
        );
    }
}

void girlcontrol_step_26(
    OpaquePtr player_obj_raw,
    OpaquePtr ctrl_raw,
    s32 unused_arg2,
    s32 unused_arg3,
    f32 dt_f
) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24GirlCtrl *ctrl = ctrl_raw;
    s32 dt_int = (s32)dt_f;
    f32 damp;
    f32 stop_min;

    (void)unused_arg2;
    (void)unused_arg3;

    if (numberOfPlayers == 1U) {
        mainPauseDisable(JFG_B24_DEAD_PAUSE_FRAMES);
    }

    player_obj->hitbox->hp = 0;
    damp = Powerf(gMod015_girlcontrol_data_104, dt_int);
    stop_min = gMod015_girlcontrol_data_105;

    ctrl->forward_vel *= damp;
    if ((stop_min < ctrl->forward_vel) && (ctrl->forward_vel < gMod015_girlcontrol_data_106)) {
        ctrl->forward_vel = 0.0f;
    }

    ctrl->side_vel *= damp;
    if ((stop_min < ctrl->side_vel) && (ctrl->side_vel < gMod015_girlcontrol_data_107)) {
        ctrl->side_vel = 0.0f;
    }

    ctrl->aim_flash &= 0xF0U;
    if (ctrl->in_water == 0U) {
        ctrl->jet_fuel_594 *= damp;
    } else {
        s8 bubble_timer;

        ctrl->jet_fuel_594 = JFG_B24_SWIM_BLEND_BASE;
        player_obj->vel.y *= Powerf(gMod015_girlcontrol_data_108, dt_int);
        if ((s32)ctrl->death_bubble_rate_18a < JFG_B24_DEAD_BUBBLE_RATE_MAX) {
            ctrl->death_bubble_rate_18a = (u8)(ctrl->death_bubble_rate_18a + 1U);
        }

        bubble_timer = ctrl->death_bubble_timer_18b;
        if (dt_int >= (s32)bubble_timer) {
            JfgB24ModelInst *lod_model = player_obj->model_insts[(s32)player_obj->lod_idx];
            s32 rnd_joint = mathRnd(0, (s32)lod_model->model_data->joint_count_2f - 1);
            const Vec3f *joint_pos = &lod_model->joint_positions_70[rnd_joint];

            if (joint_pos->y < ctrl->water_level) {
                girlSpawnBubbleAt(joint_pos, gMod015_girlcontrol_data_109, ctrl->water_level);
            }
            ctrl->death_bubble_timer_18b = (s8)((s32)ctrl->death_bubble_rate_18a >> 2);
        } else {
            ctrl->death_bubble_timer_18b = (s8)((s32)bubble_timer - dt_int);
        }
    }

    ctrl->aim_flag_19C = 0;
    if (player_obj->anim_time == 1.0f) {
        jfgB24ControlFrozen(player_obj, ctrl);
    }
}

void girlcontrol_step_27(
    OpaquePtr player_obj_raw,
    OpaquePtr ctrl_raw,
    s32 unused_arg2,
    s32 unused_arg3,
    f32 dt_f
) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24GirlCtrl *ctrl = ctrl_raw;
    s32 dt_int = (s32)dt_f;
    s8 climb_timer;

    (void)unused_arg2;
    (void)unused_arg3;

    ctrl->forward_vel = 0.0f;
    ctrl->side_speed_08 = 0.0f;
    ctrl->side_vel = 0.0f;
    player_obj->vel.x = 0.0f;
    player_obj->vel.z = 0.0f;

    if (player_obj->anim_id != JFG_B24_GIRL_ANIM_CLIMB) {
        girlcontrol_step_16(player_obj, ctrl, JFG_B24_GIRL_ANIM_CLIMB, 0.0f);
    }

    climb_timer = ctrl->climb_timer_578;
    if (climb_timer != 0) {
        s32 rem_timer = (s32)climb_timer - dt_int;

        if (rem_timer >= 0) {
            player_obj->vel.x = ctrl->climb_vel_x_170;
            player_obj->vel.z = ctrl->climb_vel_z_174;
            ctrl->climb_timer_578 = (s8)((s32)ctrl->climb_timer_578 - dt_int);
            ctrl->facing_yaw = (s16)(ctrl->facing_yaw - ((s32)ctrl->climb_turn_step_17c * dt_int));
        } else if (climb_timer > 0) {
            f32 frac_dt = (f32)climb_timer;
            s32 total_turn = (s32)ctrl->climb_turn_step_17c * (s32)climb_timer;

            player_obj->vel.x = (ctrl->climb_vel_x_170 * frac_dt) / dt_f;
            player_obj->vel.z = (ctrl->climb_vel_z_174 * frac_dt) / dt_f;
            ctrl->climb_timer_578 = 0;
            ctrl->facing_yaw = (s16)(ctrl->facing_yaw - total_turn);
        }
    } else {
        JfgB24CollisionRig *rig = ctrl->rig;
        u8 rig_mask = ctrl->rig_active_mask;

        if ((rig->wall_mask & rig_mask) != 0U) {
            girlcontrol_step_16(player_obj, ctrl, JFG_B24_GIRL_ANIM_HANG, 0.0f);
            ctrl->move_state = JFG_B24_MOVE_SLIDE;
            ctrl->fall_start_y = ctrl->climb_end_y_178;
            player_obj->vel.y = 0.0f;
            ctrl->jet_active_mask = 0;
            ctrl->move_flag_14B = 0;
            ctrl->jet_fuel_594 = 0.0f;
        } else if ((rig->floor_mask & rig_mask) != 0U) {
            ctrl->move_state = JFG_B24_MOVE_IDLE;
            girlcontrol_step_16(player_obj, ctrl, (s32)girlcontrol_step_15(ctrl), 0.0f);
        } else if ((ctrl->ledge_y_4ac < ctrl->climb_end_y_178) || (ctrl->water_flag_533 != 0U)) {
            ctrl->fall_start_y = player_obj->pos.y;
            girlcontrol_step_16(player_obj, ctrl, JFG_B24_GIRL_ANIM_AIR_FALL, 0.0f);
            ctrl->move_state = JFG_B24_MOVE_AIR;
            ctrl->fall_anim_flag = 0;
        }
    }
}
