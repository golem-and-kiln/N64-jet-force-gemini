/* Juno player firing eligibility, water entry splash, footstep droplets, and damage/rumble update helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b24.h"

s32 boyCanFire(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24BoyCtrl *ctrl = ctrl_raw;
    JfgB24ModelInst *primary_model;
    s8 anim_id;
    u8 base_move_state;

    if ((ctrl->turn_anim_state != 0) || (ctrl->half_turn_active != 0U)) {
        return 0;
    }

    anim_id = player_obj->anim_id;
    if (anim_id == JFG_B24_BOY_ANIM_BLOCK_FIRE) {
        return 0;
    }

    base_move_state = (u8)(ctrl->move_state & ~JFG_B24_MOVE_AIM_BIT);
    if ((base_move_state == JFG_B24_MOVE_IDLE) ||
        (base_move_state == JFG_B24_MOVE_AIM_LOCK) ||
        (base_move_state == JFG_B24_MOVE_JETPACK) ||
        (base_move_state == JFG_B24_MOVE_DEAD) ||
        ((base_move_state == JFG_B24_MOVE_AIR) && (ctrl->jet_active_mask != 0))) {
        return 1;
    }

    primary_model = player_obj->model_insts[0];
    if (((anim_id == JFG_B24_BOY_ANIM_BURST_A) || (anim_id == JFG_B24_BOY_ANIM_BURST_B)) &&
        (ctrl->burst_delay != 0)) {
        return 1;
    }

    if (((anim_id == JFG_B24_BOY_ANIM_ALT_A) || (anim_id == JFG_B24_BOY_ANIM_ALT_B)) &&
        (primary_model->anim_state_5e == 0)) {
        return 1;
    }

    return 0;
}

void boycontrol_step_1(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24BoyCtrl *ctrl = ctrl_raw;
    s32 splash_vol;

    splash_vol = (s32)(-ctrl->prev_vel_y * JFG_B24_SPLASH_VOL_SCALE);
    if (splash_vol >= JFG_B24_SPLASH_VOL_CAP) {
        splash_vol = JFG_B24_SPLASH_VOL_MAX;
    }

    amSndPlay(JFG_B24_SPLASH_SND_ID, &ctrl->snd_handle_d4);
    amSndSetVol(JFG_B24_SPLASH_SND_ID, ctrl->snd_handle_d4, splash_vol & 0xFF);

    if (ctrl->prev_vel_y < JFG_B24_SPLASH_VEL_Y_THRES) {
        JfgB24SplashSetup setup;
        JfgB24ActorObj *spawned;
        f32 intensity = -(ctrl->prev_vel_y + 5.0f);

        if (intensity > JFG_B24_SPLASH_INTENSITY_MAX) {
            intensity = JFG_B24_SPLASH_INTENSITY_MAX;
        }

        setup.type_id = JFG_B24_SPLASH_OBJ_TYPE;
        setup.size_flags = JFG_B24_SPLASH_OBJ_SIZE_FLAGS;
        setup.reserved_03 = 0U;
        setup.pos_x = (s16)(s32)player_obj->pos.x;
        setup.pos_y = (s16)(s32)ctrl->water_level;
        setup.pos_z = (s16)(s32)player_obj->pos.z;
        setup.param_0a = JFG_B24_SPLASH_OBJ_PARAM;
        setup.intensity_0c = intensity;

        spawned = jfgB24ObjFromSetup(objSetupObject(&setup.type_id, 1));
        if (spawned != NULL) {
            spawned->parent_def = NULL;
        }
    } else {
        s32 saved_flags = player_obj->runtime_flags;
        s16 saved_rot_y = player_obj->rot_y;
        s16 saved_rot_z = player_obj->rot_z;

        player_obj->rot_y = 0;
        player_obj->rot_z = 0;
        player_obj->pos.y += ctrl->water_depth;
        player_obj->runtime_flags = JFG_B24_SPLASH_RIPPLE_FLAGS;

        partUpdateTriggers(player_obj, dt);

        player_obj->rot_z = saved_rot_z;
        player_obj->rot_y = saved_rot_y;
        player_obj->pos.y -= ctrl->water_depth;
        player_obj->runtime_flags = saved_flags;
    }
}

void boycontrol_step_2(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, f32 prev_anim_time, f32 anim_delta) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24BoyCtrl *ctrl = ctrl_raw;
    f32 water_depth = ctrl->water_depth;
    f32 t_min;
    f32 t_max;
    f32 fwd_offsets[2];
    f32 side_offsets[2];
    s32 droplet_counts[2];
    s32 splash_count = 0;
    s32 idx;

    if (water_depth == 0.0f) {
        return;
    }

    if (anim_delta < 0.0f) {
        t_min = player_obj->anim_time;
        t_max = prev_anim_time;
        if (prev_anim_time < t_min) {
            t_min -= 1.0f;
        }
    } else {
        t_max = player_obj->anim_time;
        t_min = prev_anim_time;
        if (t_max < prev_anim_time) {
            t_max += 1.0f;
        }
    }

    if ((ctrl->move_state == JFG_B24_MOVE_IDLE) &&
        (water_depth > 0.0f) &&
        (ctrl->forward_vel < JFG_B24_WADE_MIN_VEL)) {
        f32 foot_a = gMod016_boycontrol_data_16;
        f32 foot_b = gMod016_boycontrol_data_17;
        s32 count = 2 - (s32)(ctrl->forward_vel + 1.0f);

        if ((t_min < foot_a) && (foot_a <= t_max)) {
            side_offsets[0] = JFG_B24_WADE_SIDE_OFF;
            fwd_offsets[0] = JFG_B24_WADE_FWD_OFF;
            droplet_counts[0] = count;
            splash_count = 1;
        }
        if ((t_min < foot_b) && (foot_b <= t_max)) {
            side_offsets[splash_count] = -JFG_B24_WADE_SIDE_OFF;
            fwd_offsets[splash_count] = JFG_B24_WADE_FWD_OFF;
            droplet_counts[splash_count] = count;
            splash_count += 1;
        }
    }

    if ((ctrl->move_state == JFG_B24_MOVE_BOY_SWIM) &&
        (ctrl->water_depth >= JFG_B24_SWIM_MIN_DEPTH) &&
        (ctrl->water_depth <= JFG_B24_SWIM_MAX_DEPTH) &&
        (ctrl->forward_vel < JFG_B24_WADE_MIN_VEL) &&
        (t_min < JFG_B24_SWIM_ANIM_TRIG) &&
        (JFG_B24_SWIM_ANIM_TRIG <= t_max)) {
        s32 count = 2 - (s32)(ctrl->forward_vel + 1.0f);

        fwd_offsets[0] = JFG_B24_SWIM_FWD_OFF;
        fwd_offsets[1] = JFG_B24_SWIM_FWD_OFF;
        side_offsets[0] = -JFG_B24_SWIM_SIDE_OFF;
        side_offsets[1] = JFG_B24_SWIM_SIDE_OFF;
        droplet_counts[0] = count;
        droplet_counts[1] = count;
        splash_count = 2;
    }

    for (idx = splash_count - 1; idx >= 0; idx--) {
        f32 sin_yaw = Sinf((u32)(s32)player_obj->rot_x);
        f32 cos_yaw = Cosf((s32)player_obj->rot_x);
        f32 fwd_off = fwd_offsets[idx];
        f32 side_off = side_offsets[idx];
        f32 spawn_x = player_obj->pos.x + ((fwd_off * sin_yaw) + (side_off * cos_yaw));
        f32 spawn_z = player_obj->pos.z + ((fwd_off * cos_yaw) - (side_off * sin_yaw));
        s32 rem = droplet_counts[idx];

        while (rem > 0) {
            f32 droplet_scale = (f32)mathRnd(0x32, 0x64) * gMod016_boycontrol_data_19;
            Vec3s angles;
            Vec3f vel = { 0.0f, 0.0f, 0.0f };
            f32 water_y;

            rem -= 1;
            angles.x = (s16)(mathRnd(-0x2555, 0x2555) + player_obj->rot_x);
            angles.y = (s16)mathRnd(0x2400, 0x3C00);
            angles.z = 0;
            vel.z = ((f32)mathRnd(0x0C, 0x16) * gMod016_boycontrol_data_18) +
                    (ctrl->forward_vel * JFG_B24_DROPLET_VEL_SCALE);
            mathOneFloatPY(&angles.x, &vel);

            water_y = ctrl->water_level;
            dropletAdd(droplet_scale, spawn_x, water_y, spawn_z, water_y, vel.x, vel.y, vel.z);
        }
    }
}

void boycontrol_step_3(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    JfgB24ActorObj *player_obj = player_obj_raw;
    JfgB24BoyCtrl *ctrl = ctrl_raw;
    JfgB24Hitbox *hitbox = player_obj->hitbox;
    JfgB24HitPart *part = hitbox->parts;
    s16 part_count = hitbox->part_count;
    s32 part_idx = 0;
    s32 took_hit = 0;
    s8 rumble_hi_timer = 0;
    s8 rumble_lo_timer = 0;
    s32 rumble_hi_shift = 0;
    s32 rumble_lo_shift = 0;
    s16 hp;
    u8 flash_timer;

    while (part_idx < (s32)part_count) {
        if ((part->hit_flags_0a & JFG_B24_PART_HIT_BIT) != 0U) {
            took_hit = 1;
            if ((u32)part_idx < 8U) {
                gMod016_boycontrol_bss_1 |= 1;
                gMod016_boycontrol_bss_2 |= 1;
                rumble_hi_timer = JFG_B24_RUMBLE_TIMER_INIT;
                part_count = player_obj->hitbox->part_count;
                rumble_hi_shift = JFG_B24_RUMBLE_HI_SHIFT;
            } else if (part_idx == 8) {
                gMod016_boycontrol_bss_1 |= 2;
                gMod016_boycontrol_bss_2 |= 1;
                rumble_lo_timer = JFG_B24_RUMBLE_TIMER_INIT;
                part_count = player_obj->hitbox->part_count;
                rumble_lo_shift = JFG_B24_RUMBLE_MID_SHIFT;
            } else {
                gMod016_boycontrol_bss_1 |= 4;
                gMod016_boycontrol_bss_2 |= 1;
                rumble_lo_timer = JFG_B24_RUMBLE_TIMER_INIT;
                part_count = player_obj->hitbox->part_count;
                rumble_lo_shift = JFG_B24_RUMBLE_LO_SHIFT;
            }
        }
        part_idx += 1;
        part += 1;
    }

    if (took_hit != 0) {
        if ((rumble_hi_timer != 0) && (ctrl->rumble_hi_timer_342 == 0)) {
            ctrl->rumble_hi_timer_342 = rumble_hi_timer;
            ctrl->rumble_hi_shift_343 = (u8)rumble_hi_shift;
        }
        if ((rumble_lo_timer != 0) && (ctrl->rumble_lo_timer_340 == 0)) {
            ctrl->rumble_lo_timer_340 = rumble_lo_timer;
            ctrl->rumble_lo_shift_341 = (u8)rumble_lo_shift;
        }
    }

    if (ctrl->rumble_hi_timer_342 != 0) {
        s32 amp = mathSin((u32)(s32)(s16)((u32)(s32)ctrl->rumble_hi_timer_342 << 11)) >>
                  ctrl->rumble_hi_shift_343;

        jfgB24PushBoyRumbleWord(JFG_B24_RUMBLE_HI_TAG);
        jfgB24PushBoyRumbleWord((s16)amp);
        jfgB24PushBoyRumbleWord(JFG_B24_RUMBLE_HI_DUR);
        jfgB24PushBoyRumbleWord((s16)(-amp));

        if (dt < (s32)ctrl->rumble_hi_timer_342) {
            ctrl->rumble_hi_timer_342 = (s8)((s32)ctrl->rumble_hi_timer_342 - dt);
        } else {
            ctrl->rumble_hi_timer_342 = 0;
        }
    }

    if (ctrl->rumble_lo_timer_340 != 0) {
        s32 amp = (mathSin((u32)(s32)(s16)((u32)(s32)ctrl->rumble_lo_timer_340 << 11)) >>
                   ctrl->rumble_lo_shift_341) >> 1;

        jfgB24PushBoyRumbleWord(JFG_B24_RUMBLE_LO_TAG);
        jfgB24PushBoyRumbleWord((s16)amp);
        jfgB24PushBoyRumbleWord(JFG_B24_RUMBLE_LO_DUR);
        jfgB24PushBoyRumbleWord((s16)amp);

        if (dt < (s32)ctrl->rumble_lo_timer_340) {
            ctrl->rumble_lo_timer_340 = (s8)((s32)ctrl->rumble_lo_timer_340 - dt);
        } else {
            ctrl->rumble_lo_timer_340 = 0;
        }
    }

    hp = player_obj->hitbox->hp;
    if (hp >= JFG_B24_HP_ALIVE_MIN) {
        u8 dmg_state = ctrl->damage_flash_190;

        if (dmg_state == JFG_B24_DMG_LIGHT_STATE) {
            if (ctrl->invuln_flag_5c8 == 0) {
                ctrl->damage_flash_190 = JFG_B24_DMG_FLASH_TIMER;
                took_hit = 1;
                player_obj->hitbox->hp = (s16)(player_obj->hitbox->hp - JFG_B24_HP_ALIVE_MIN);
                gMod016_boycontrol_bss_1 |= 2;
                gMod016_boycontrol_bss_2 |= 2;
                hp = player_obj->hitbox->hp;
            }
        } else if (dmg_state == JFG_B24_DMG_HEAVY_STATE) {
            if (ctrl->invuln_flag_5c8 == 0) {
                ctrl->damage_flash_190 = JFG_B24_DMG_FLASH_TIMER;
                took_hit = 1;
                player_obj->hitbox->hp = (s16)(player_obj->hitbox->hp - JFG_B24_DMG_HEAVY);
                gMod016_boycontrol_bss_1 |= 4;
                gMod016_boycontrol_bss_2 |= 2;
                hp = player_obj->hitbox->hp;
            }
        }

        if (hp < JFG_B24_HP_ALIVE_MIN) {
            player_obj->hitbox->hp = 0;
            if (multiPlayerGame != 0U) {
                hitPlayerKilledPlayer(player_obj, player_obj);
            }
        }
    }

    flash_timer = (u8)(ctrl->damage_flash_190 & JFG_B24_DMG_FLASH_MASK);
    ctrl->damage_flash_190 = flash_timer;
    if (dt < (s32)flash_timer) {
        ctrl->damage_flash_190 = (u8)((s32)flash_timer - dt);
    } else {
        ctrl->damage_flash_190 = 0U;
    }

    if ((took_hit != 0) && (ctrl->move_state != JFG_B24_MOVE_DEAD)) {
        charSpeak(player_obj, JFG_B24_SPEAK_HURT);
        ctrl->hurt_flash_timer_148 = JFG_B24_HURT_FLASH_FRAMES;
    } else if (dt < (s32)ctrl->hurt_flash_timer_148) {
        ctrl->hurt_flash_timer_148 = (s8)((s32)ctrl->hurt_flash_timer_148 - dt);
    } else {
        ctrl->hurt_flash_timer_148 = 0;
    }

    if (ctrl->hurt_flash_timer_148 != 0) {
        fxNightVisionSkip();
        frontFlashScreen(0, (s32)ctrl->player_id, JFG_B24_DAMAGE_FLASH_RGBA);
    }
}
