/* Jet Force Gemini girl player control helpers: firing eligibility, texture animation, water splashes, and hit damage/rumble feedback. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b20.h"

s32 girlCanFire(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw) {
    Wave8ModsObjectsJfgGirlActorObj *player_obj = player_obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControl *ctrl = ctrl_raw;
    JfgGirlModelInst *primary_model;
    s8 anim_id;
    u8 base_move_state;

    if ((ctrl->turn_anim_state != 0) || (ctrl->half_turn_active != 0U)) {
        return 0;
    }

    anim_id = player_obj->anim_id;
    if (anim_id == JFG_GIRL_ANIM_BLOCK_FIRE) {
        return 0;
    }

    base_move_state = (u8)(ctrl->move_state & ~JFG_GIRL_MOVE_STATE_AIM_BIT);
    if ((base_move_state == JFG_GIRL_MOVE_STATE_IDLE) ||
        (base_move_state == JFG_GIRL_MOVE_STATE_SWIM) ||
        (base_move_state == JFG_GIRL_MOVE_STATE_JETPACK) ||
        (base_move_state == JFG_GIRL_MOVE_STATE_FLY) ||
        ((base_move_state == JFG_GIRL_MOVE_STATE_HOVER) && (ctrl->jet_active_mask != 0))) {
        return 1;
    }

    primary_model = player_obj->model_insts[0];
    if (((anim_id == JFG_GIRL_ANIM_BURST_A) || (anim_id == JFG_GIRL_ANIM_BURST_B)) &&
        (ctrl->burst_delay_53d != 0)) {
        return 1;
    }

    if (((anim_id == JFG_GIRL_ANIM_ALT_A) || (anim_id == JFG_GIRL_ANIM_ALT_B)) &&
        (primary_model->anim_state_5e == 0)) {
        return 1;
    }

    return 0;
}

u8 girlcontrol_step_1(OpaquePtr model_data_raw, OpaquePtr model_inst_raw, OpaquePtr ctrl_raw, s8 tex_step) {
    JfgGirlModelData *model_data = model_data_raw;
    JfgGirlModelInst *model_inst = model_inst_raw;
    Wave8ModsObjectsJfgGirlPlayerControl *ctrl = ctrl_raw;
    JfgGirlTexAnimSlot *slot = model_inst->tex_slots;
    s16 *frame_out = model_inst->tex_frame_ptrs[model_inst->active_buf_idx];
    s32 count = (s32)model_data->tex_anim_count;
    s32 i;

    for (i = 0; i < count; i++) {
        JfgGirlTexDesc *tex = model_data->tex_entries[slot->flags_and_tex_idx & 0xFF].tex;

        if ((s32)tex->anim_limit >= JFG_GIRL_TEX_LIMIT_MIN) {
            s32 frame_pos = (s32)slot->frame_a;

            if (tex->anim_speed != 0U) {
                if (((slot->flags_and_tex_idx & JFG_GIRL_TEX_BLINK_BIT) != 0) &&
                    ((ctrl->invis_or_blink_10d != 0U) ||
                     (ctrl->blink_flag_19f != 0U) ||
                     (ctrl->move_state == JFG_GIRL_MOVE_STATE_FLY))) {
                    blinkMode = JFG_GIRL_BLINK_MODE_CLOSED;
                }
                texAnimateTexture(tex, &slot->flags_and_tex_idx, &frame_pos, (s32)tex_step);
            }
            slot->frame_a = (s16)frame_pos;
        }

        *frame_out++ = (s16)((slot->frame_a >> 8) * tex->frame_stride);
        if (slot->frame_b >= 0) {
            *frame_out++ = (s16)((slot->frame_b >> 8) * tex->frame_stride);
        }
        slot++;
    }

    return 0U;
}

void girlcontrol_step_2(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    Wave8ModsObjectsJfgGirlActorObj *player_obj = player_obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControl *ctrl = ctrl_raw;
    const JfgGirlModelInst *model_inst = player_obj->model_insts[player_obj->lod_idx];
    const Vec3f *head_pos = &model_inst->joint_positions[1];
    f32 surface_y = ctrl->water_level_5c + JFG_GIRL_SPLASH_SURFACE_OFFSET;

    if ((ctrl->prev_head_y_5c4 < surface_y) && (surface_y < head_pos->y)) {
        charSpeak(player_obj, JFG_GIRL_SPEAK_SPLASH);
        jfgGirlPlaySndXYZ(JFG_GIRL_SFX_WATER_ENTER, player_obj->pos, JFG_GIRL_SFX_SPLASH_PRIO, &ctrl->snd_handle_e8);
        ctrl->splash_timer_5ca = JFG_GIRL_SPLASH_TIMER_INIT;
    }

    ctrl->prev_head_y_5c4 = head_pos->y;
    if (head_pos->y < surface_y) {
        ctrl->splash_timer_5ca = 0;
    }

    if (ctrl->splash_timer_5ca != 0) {
        s32 saved_flags = player_obj->runtime_flags;
        s32 remaining = dt;

        player_obj->runtime_flags = JFG_GIRL_SPLASH_PART_FLAG;
        partUpdateTriggers(player_obj, dt);
        player_obj->runtime_flags = saved_flags;

        while (remaining > 0) {
            f32 scale = (f32)mathRnd(0x32, 0x64) * gMod015_girlcontrol_data_17;
            Vec3s angles;
            Vec3f vel = { 0.0f, 0.0f, 0.0f };
            OpaquePtr droplet;

            remaining -= 1;
            angles.x = (s16)(mathRnd(-0x800, 0x800) + player_obj->rot_x);
            angles.y = (s16)(mathRnd(0x1000, 0x2000) + 0x1000);
            angles.z = 0;
            vel.z = (f32)(-mathRnd(0x2A, 0x34)) * gMod015_girlcontrol_data_16;
            mathOneFloatPY(&angles.x, &vel);

            droplet = dropletAdd(
                scale,
                head_pos->x,
                head_pos->y,
                head_pos->z,
                ctrl->water_level_5c,
                vel.x,
                vel.y,
                vel.z
            );
            if ((remaining > 0) && (droplet != NULL)) {
                dropletUpdate(droplet, jfgGirlTicksToOpaque(remaining));
            }
        }

        if (ctrl->splash_timer_5ca < JFG_GIRL_SPLASH_TIMER_SFX_THRES) {
            jfgGirlPlaySndXYZ(JFG_GIRL_SFX_WATER_SPLASH, player_obj->pos, JFG_GIRL_SFX_SPLASH_PRIO, &ctrl->snd_handle_ec);
        }

        if (dt < (s32)ctrl->splash_timer_5ca) {
            ctrl->splash_timer_5ca = (s16)((s32)ctrl->splash_timer_5ca - dt);
        } else {
            ctrl->splash_timer_5ca = 0;
        }
    }
}

void girlcontrol_step_3(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    Wave8ModsObjectsJfgGirlActorObj *player_obj = player_obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControl *ctrl = ctrl_raw;
    s32 dive_vol = (s32)(-ctrl->vel_y_74 * JFG_GIRL_SPLASH_VOL_SCALE);

    if (dive_vol >= JFG_GIRL_SPLASH_VOL_CAP) {
        dive_vol = JFG_GIRL_SPLASH_VOL_MAX;
    }

    amSndPlay(JFG_GIRL_SND_DIVE, &ctrl->snd_handle_d4);
    amSndSetVol(JFG_GIRL_SND_DIVE, ctrl->snd_handle_d4, dive_vol & 0xFF);

    if (ctrl->vel_y_74 < JFG_GIRL_SPLASH_MIN_VEL_Y) {
        JfgGirlSplashSetup setup;
        Wave8ModsObjectsJfgGirlActorObj *spawned;
        f32 intensity = -(ctrl->vel_y_74 + (-JFG_GIRL_SPLASH_MIN_VEL_Y));

        if (intensity > JFG_GIRL_SPLASH_INTENSITY_MAX) {
            intensity = JFG_GIRL_SPLASH_INTENSITY_MAX;
        }

        setup.type_id = JFG_GIRL_SPLASH_OBJ_TYPE;
        setup.size_flags = JFG_GIRL_SPLASH_OBJ_SIZE_FLAGS;
        setup.reserved_03 = 0U;
        setup.pos_x = (s16)(s32)player_obj->pos.x;
        setup.pos_y = (s16)(s32)ctrl->water_level_5c;
        setup.pos_z = (s16)(s32)player_obj->pos.z;
        setup.param_0a = JFG_GIRL_SPLASH_OBJ_PARAM_0A;
        setup.intensity_0c = intensity;

        spawned = jfgGirlObjFromSetup(objSetupObject(&setup.type_id, 1));
        if (spawned != NULL) {
            spawned->parent_def = NULL;
        }
    } else {
        s32 saved_flags = player_obj->runtime_flags;
        s16 saved_rot_y = player_obj->rot_y;
        s16 saved_rot_z = player_obj->rot_z;

        player_obj->rot_y = 0;
        player_obj->rot_z = 0;
        player_obj->pos.y += ctrl->water_depth_60;
        player_obj->runtime_flags = JFG_GIRL_SPLASH_RIPPLE_FLAGS;

        partUpdateTriggers(player_obj, dt);

        player_obj->rot_z = saved_rot_z;
        player_obj->rot_y = saved_rot_y;
        player_obj->pos.y -= ctrl->water_depth_60;
        player_obj->runtime_flags = saved_flags;
    }
}

void girlcontrol_step_4(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, f32 prev_anim_time, f32 anim_speed) {
    Wave8ModsObjectsJfgGirlActorObj *player_obj = player_obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControl *ctrl = ctrl_raw;
    f32 t_min;
    f32 t_max;
    f32 thresh_left;
    f32 thresh_right;
    f32 side_offset = 0.0f;
    f32 fwd_offset = 0.0f;
    s32 trigger = 0;
    s32 droplet_count;
    f32 sin_yaw;
    f32 cos_yaw;
    f32 spawn_x;
    f32 spawn_z;
    s32 i;

    if ((ctrl->move_state != JFG_GIRL_MOVE_STATE_IDLE) ||
        (ctrl->water_depth_60 <= 0.0f) ||
        (ctrl->forward_vel >= JFG_GIRL_WADE_MIN_SPEED)) {
        return;
    }

    if (anim_speed < 0.0f) {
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

    thresh_left = gMod015_girlcontrol_data_18;
    if ((t_min < thresh_left) && (thresh_left <= t_max)) {
        side_offset = JFG_GIRL_WADE_STEP_SIDE_OFF;
        fwd_offset = JFG_GIRL_WADE_STEP_FWD_OFF;
        trigger = 1;
    } else {
        thresh_right = jfgGirlGetWadeThresholdRight();
        if ((t_min < thresh_right) && (thresh_right < t_max)) {
            side_offset = -JFG_GIRL_WADE_STEP_SIDE_OFF;
            fwd_offset = JFG_GIRL_WADE_STEP_FWD_OFF;
            trigger = 1;
        }
    }

    if (trigger == 0) {
        return;
    }

    droplet_count = 2 - (s32)(ctrl->forward_vel + 1.0f);
    sin_yaw = Sinf((u32)(s32)player_obj->rot_x);
    cos_yaw = Cosf((s32)player_obj->rot_x);
    spawn_x = player_obj->pos.x + ((side_offset * cos_yaw) + (fwd_offset * sin_yaw));
    spawn_z = player_obj->pos.z + ((fwd_offset * cos_yaw) - (side_offset * sin_yaw));

    for (i = 0; i < droplet_count; i++) {
        f32 scale = (f32)mathRnd(0x32, 0x64) * gMod015_girlcontrol_data_20;
        Vec3s angles;
        Vec3f vel = { 0.0f, 0.0f, 0.0f };
        f32 water_y;

        angles.x = (s16)(mathRnd(-0x2555, 0x2555) + player_obj->rot_x);
        angles.y = (s16)mathRnd(0x2400, 0x3C00);
        angles.z = 0;
        vel.z = ((f32)mathRnd(0x0C, 0x16) * gMod015_girlcontrol_data_19) +
                (ctrl->forward_vel * JFG_GIRL_WADE_DROPLET_VEL_SCALE);
        mathOneFloatPY(&angles.x, &vel);

        water_y = ctrl->water_level_5c;
        dropletAdd(scale, spawn_x, water_y, spawn_z, water_y, vel.x, vel.y, vel.z);
    }
}

void girlcontrol_step_5(OpaquePtr player_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    Wave8ModsObjectsJfgGirlActorObj *player_obj = player_obj_raw;
    Wave8ModsObjectsJfgGirlPlayerControl *ctrl = ctrl_raw;
    JfgGirlHitbox *hitbox = player_obj->hitbox;
    JfgGirlHitPart *part = hitbox->parts;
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
        if ((part->hit_flags_0a & JFG_GIRL_PART_HIT_BIT) != 0U) {
            took_hit = 1;
            switch (part_idx) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                gMod015_girlcontrol_bss_1 |= 1;
                gMod015_girlcontrol_bss_2 |= 1;
                rumble_hi_timer = JFG_GIRL_RUMBLE_TIMER_INIT;
                part_count = player_obj->hitbox->part_count;
                rumble_hi_shift = JFG_GIRL_RUMBLE_HI_SHIFT;
                break;
            case 8:
                gMod015_girlcontrol_bss_1 |= 2;
                gMod015_girlcontrol_bss_2 |= 1;
                rumble_lo_timer = JFG_GIRL_RUMBLE_TIMER_INIT;
                part_count = player_obj->hitbox->part_count;
                rumble_lo_shift = JFG_GIRL_RUMBLE_MID_SHIFT;
                break;
            default:
                gMod015_girlcontrol_bss_1 |= 4;
                gMod015_girlcontrol_bss_2 |= 1;
                rumble_lo_timer = JFG_GIRL_RUMBLE_TIMER_INIT;
                part_count = player_obj->hitbox->part_count;
                rumble_lo_shift = JFG_GIRL_RUMBLE_LO_SHIFT;
                break;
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

        jfgGirlPushRumbleWord(JFG_GIRL_RUMBLE_HI_TAG);
        jfgGirlPushRumbleWord((s16)amp);
        jfgGirlPushRumbleWord(JFG_GIRL_RUMBLE_HI_DUR);
        jfgGirlPushRumbleWord((s16)(-amp));

        if (dt < (s32)ctrl->rumble_hi_timer_342) {
            ctrl->rumble_hi_timer_342 = (s8)((s32)ctrl->rumble_hi_timer_342 - dt);
        } else {
            ctrl->rumble_hi_timer_342 = 0;
        }
    }

    if (ctrl->rumble_lo_timer_340 != 0) {
        s32 amp = (mathSin((u32)(s32)(s16)((u32)(s32)ctrl->rumble_lo_timer_340 << 11)) >>
                   ctrl->rumble_lo_shift_341) >> 1;

        jfgGirlPushRumbleWord(JFG_GIRL_RUMBLE_LO_TAG);
        jfgGirlPushRumbleWord((s16)amp);
        jfgGirlPushRumbleWord(JFG_GIRL_RUMBLE_LO_DUR);
        jfgGirlPushRumbleWord((s16)amp);

        if (dt < (s32)ctrl->rumble_lo_timer_340) {
            ctrl->rumble_lo_timer_340 = (s8)((s32)ctrl->rumble_lo_timer_340 - dt);
        } else {
            ctrl->rumble_lo_timer_340 = 0;
        }
    }

    hp = player_obj->hitbox->hp;
    if (hp >= JFG_GIRL_HP_ALIVE_MIN) {
        u8 dmg_state = ctrl->damage_flash_190;

        if (dmg_state == JFG_GIRL_DMG_STATE_LIGHT) {
            if (ctrl->invuln_flag_5c8 == 0) {
                ctrl->damage_flash_190 = JFG_GIRL_DMG_FLASH_TIMER;
                took_hit = 1;
                player_obj->hitbox->hp = (s16)(player_obj->hitbox->hp - JFG_GIRL_HP_ALIVE_MIN);
                gMod015_girlcontrol_bss_1 |= 2;
                gMod015_girlcontrol_bss_2 |= 2;
                hp = player_obj->hitbox->hp;
            }
        } else if (dmg_state == JFG_GIRL_DMG_STATE_HEAVY) {
            if (ctrl->invuln_flag_5c8 == 0) {
                ctrl->damage_flash_190 = JFG_GIRL_DMG_FLASH_TIMER;
                took_hit = 1;
                player_obj->hitbox->hp = (s16)(player_obj->hitbox->hp - JFG_GIRL_DMG_HEAVY_200);
                gMod015_girlcontrol_bss_1 |= 4;
                gMod015_girlcontrol_bss_2 |= 2;
                hp = player_obj->hitbox->hp;
            }
        } else if ((ctrl->hazard_hit_56f != 0) && (dmg_state == 0U)) {
            ctrl->damage_flash_190 = JFG_GIRL_DMG_FLASH_TIMER;
            gMod015_girlcontrol_bss_1 |= 1;
            gMod015_girlcontrol_bss_2 |= 1;
            took_hit = 1;
            hp = player_obj->hitbox->hp;
        }

        if (hp < JFG_GIRL_HP_ALIVE_MIN) {
            player_obj->hitbox->hp = 0;
            if (multiPlayerGame != 0U) {
                hitPlayerKilledPlayer(player_obj, player_obj);
            }
        }
    }

    flash_timer = (u8)(ctrl->damage_flash_190 & JFG_GIRL_DMG_FLASH_MASK);
    ctrl->damage_flash_190 = flash_timer;
    if (dt < (s32)flash_timer) {
        ctrl->damage_flash_190 = (u8)((s32)flash_timer - dt);
    } else {
        ctrl->damage_flash_190 = 0U;
    }

    if ((took_hit != 0) && (ctrl->move_state != JFG_GIRL_MOVE_STATE_FLY)) {
        charSpeak(player_obj, JFG_GIRL_SPEAK_HURT);
        ctrl->hurt_flash_timer_148 = JFG_GIRL_HURT_FLASH_FRAMES;
    } else {
        if (dt < (s32)ctrl->hurt_flash_timer_148) {
            ctrl->hurt_flash_timer_148 = (s8)((s32)ctrl->hurt_flash_timer_148 - dt);
        } else {
            ctrl->hurt_flash_timer_148 = 0;
        }
    }

    if (ctrl->hurt_flash_timer_148 != 0) {
        fxNightVisionSkip();
        frontFlashScreen(0, (s32)ctrl->player_id, JFG_GIRL_DAMAGE_FLASH_RGBA);
    }
}
