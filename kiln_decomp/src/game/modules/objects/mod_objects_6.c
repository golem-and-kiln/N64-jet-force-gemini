/* Jet Force Gemini Lupus player control helpers: firing checks, water splashes/wading, hit damage/rumble feedback, texture scrolling, and strafing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b29.h"

static s32 dogDecrementTimer(s32 timer, s32 dt) {
    return (dt < timer) ? (timer - dt) : 0;
}

s32 dogCanFire(s32 unused_arg, OpaquePtr ctrl_raw) {
    JfgDogPlayerControl *ctrl = ctrl_raw;
    u8 base_move_state;

    (void)unused_arg;

    if ((ctrl->turn_anim_state != 0) || (ctrl->half_turn_active != 0U)) {
        return 0;
    }

    base_move_state = (u8)(ctrl->move_state & ~JFG_DOG_MOVE_STATE_AIM_BIT);
    if ((base_move_state == JFG_DOG_MOVE_STATE_IDLE) ||
        (base_move_state == JFG_DOG_MOVE_STATE_SWIM) ||
        (base_move_state == JFG_DOG_MOVE_STATE_JETPACK) ||
        (base_move_state == JFG_DOG_MOVE_STATE_FLY) ||
        ((base_move_state == JFG_DOG_MOVE_STATE_HOVER) && (ctrl->jet_active_mask != 0))) {
        return 1;
    }

    if ((ctrl->char_form_01 == JFG_DOG_FORM_SPECIAL) &&
        (base_move_state == JFG_DOG_MOVE_STATE_FORM6_FIRE)) {
        return 1;
    }

    return 0;
}

void dogcontrol_step_1(OpaquePtr actor_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    Wave8ModsObjectsJfgDogActorObj *actor_obj = actor_obj_raw;
    JfgDogPlayerControl *ctrl = ctrl_raw;
    s32 dive_vol = (s32)(-ctrl->vel_y_74 * JFG_DOG_SPLASH_VOL_SCALE);

    if (dive_vol >= JFG_DOG_SPLASH_VOL_CAP) {
        dive_vol = JFG_DOG_SPLASH_VOL_MAX;
    }

    amSndPlay(JFG_DOG_SND_DIVE, &ctrl->snd_handle_d4);
    amSndSetVol(JFG_DOG_SND_DIVE, ctrl->snd_handle_d4, dive_vol & 0xFF);

    if (ctrl->vel_y_74 < JFG_DOG_SPLASH_MIN_VEL_Y) {
        JfgDogSplashSetup setup;
        Wave8ModsObjectsJfgDogActorObj *spawned;
        f32 intensity = -(ctrl->vel_y_74 + (-JFG_DOG_SPLASH_MIN_VEL_Y));

        if (intensity > JFG_DOG_SPLASH_INTENSITY_MAX) {
            intensity = JFG_DOG_SPLASH_INTENSITY_MAX;
        }

        setup.type_id = JFG_DOG_SPLASH_OBJ_TYPE;
        setup.size_flags = JFG_DOG_SPLASH_OBJ_SIZE_FLAGS;
        setup.reserved_03 = 0U;
        setup.pos_x = (s16)(s32)actor_obj->pos.x;
        setup.pos_y = (s16)(s32)ctrl->water_level_5c;
        setup.pos_z = (s16)(s32)actor_obj->pos.z;
        setup.param_0a = JFG_DOG_SPLASH_OBJ_PARAM_0A;
        setup.intensity_0c = intensity;

        spawned = jfgDogObjFromSetup(objSetupObject(&setup.type_id, 1));
        if (spawned != NULL) {
            spawned->parent_def = NULL;
        }
    } else {
        s32 saved_flags = actor_obj->runtime_flags;
        s16 saved_rot_y = actor_obj->rot_y;
        s16 saved_rot_z = actor_obj->rot_z;

        actor_obj->rot_y = 0;
        actor_obj->rot_z = 0;
        actor_obj->pos.y += ctrl->water_depth_60;
        actor_obj->runtime_flags = JFG_DOG_SPLASH_RIPPLE_FLAGS;

        partUpdateTriggers(actor_obj, dt);

        actor_obj->pos.y -= ctrl->water_depth_60;
        actor_obj->rot_y = saved_rot_y;
        actor_obj->rot_z = saved_rot_z;
        actor_obj->runtime_flags = saved_flags;
    }
}

void dogcontrol_step_2(OpaquePtr actor_obj_raw, f32 *ctrl_raw, f32 prev_anim_time, f32 anim_speed) {
    Wave8ModsObjectsJfgDogActorObj *actor_obj = actor_obj_raw;
    JfgDogPlayerControl *ctrl = jfgDogCtrlFromF32Ptr(ctrl_raw);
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

    if ((ctrl->move_state != JFG_DOG_MOVE_STATE_IDLE) ||
        (ctrl->water_depth_60 <= 0.0f) ||
        (ctrl->forward_vel >= JFG_DOG_WADE_MIN_SPEED)) {
        return;
    }

    if (anim_speed < 0.0f) {
        t_min = actor_obj->anim_time;
        t_max = prev_anim_time;
        if (prev_anim_time < t_min) {
            t_min -= 1.0f;
        }
    } else {
        t_max = actor_obj->anim_time;
        t_min = prev_anim_time;
        if (t_max < prev_anim_time) {
            t_max += 1.0f;
        }
    }

    thresh_left = gMod017_dogcontrol_data_12;
    if ((t_min < thresh_left) && (thresh_left <= t_max)) {
        side_offset = JFG_DOG_WADE_STEP_SIDE_OFF;
        fwd_offset = JFG_DOG_WADE_STEP_FWD_OFF;
        trigger = 1;
    } else {
        thresh_right = jfgDogGetWadeThresholdRight();
        if ((t_min < thresh_right) && (thresh_right < t_max)) {
            side_offset = -JFG_DOG_WADE_STEP_SIDE_OFF;
            fwd_offset = JFG_DOG_WADE_STEP_FWD_OFF;
            trigger = 1;
        }
    }

    if (trigger == 0) {
        return;
    }

    droplet_count = 2 - (s32)(ctrl->forward_vel + 1.0f);
    sin_yaw = Sinf((u32)(s32)actor_obj->rot_x);
    cos_yaw = Cosf((s32)actor_obj->rot_x);
    spawn_x = actor_obj->pos.x + ((side_offset * cos_yaw) + (fwd_offset * sin_yaw));
    spawn_z = actor_obj->pos.z + ((fwd_offset * cos_yaw) - (side_offset * sin_yaw));

    for (i = 0; i < droplet_count; i++) {
        f32 scale = (f32)mathRnd(0x32, 0x64) * gMod017_dogcontrol_data_14;
        Vec3s angles;
        Vec3f vel = { 0.0f, 0.0f, 0.0f };
        f32 water_y;

        angles.x = (s16)(mathRnd(-0x2555, 0x2555) + actor_obj->rot_x);
        angles.y = (s16)mathRnd(0x2400, 0x3C00);
        angles.z = 0;
        vel.z = ((f32)mathRnd(0x0C, 0x16) * gMod017_dogcontrol_data_13) +
                (ctrl->forward_vel * JFG_DOG_WADE_DROPLET_VEL_SCALE);
        mathOneFloatPY(&angles.x, &vel);

        water_y = ctrl->water_level_5c;
        dropletAdd(scale, spawn_x, water_y, spawn_z, water_y, vel.x, vel.y, vel.z);
    }
}

void dogcontrol_step_3(f32 *actor_obj_raw, OpaquePtr ctrl_raw, s32 dt) {
    Wave8ModsObjectsJfgDogActorObj *actor_obj = jfgDogObjFromF32Ptr(actor_obj_raw);
    JfgDogPlayerControl *ctrl = ctrl_raw;
    Wave8ModsObjectsJfgDogHitbox *hitbox = actor_obj->hitbox;
    s16 part_count = hitbox->part_count;
    JfgDogHitPart *part = hitbox->parts;
    s32 part_idx = 0;
    s32 took_hit = 0;
    s8 rumble_hi_timer = 0;
    s8 rumble_lo_timer = 0;
    s32 rumble_hi_shift = 0;
    s32 rumble_lo_shift = 0;
    s16 hp;
    u8 flash_timer;

    while (part_idx < (s32)part_count) {
        if ((part->hit_flags_0a & JFG_DOG_PART_HIT_BIT) != 0U) {
            took_hit = 1;
            if (ctrl->char_form_01 == JFG_DOG_FORM_ALT) {
                switch (part_idx) {
                case 0:
                case 1:
                    gMod017_dogcontrol_bss_1 |= 2;
                    gMod017_dogcontrol_bss_2 |= 1;
                    rumble_lo_timer = JFG_DOG_RUMBLE_TIMER_INIT;
                    rumble_lo_shift = JFG_DOG_RUMBLE_MID_SHIFT;
                    break;
                case 2:
                    gMod017_dogcontrol_bss_1 |= 4;
                    gMod017_dogcontrol_bss_2 |= 1;
                    rumble_lo_timer = JFG_DOG_RUMBLE_TIMER_INIT;
                    rumble_lo_shift = JFG_DOG_RUMBLE_LO_SHIFT;
                    break;
                default:
                    gMod017_dogcontrol_bss_1 |= 1;
                    gMod017_dogcontrol_bss_2 |= 1;
                    rumble_hi_timer = JFG_DOG_RUMBLE_TIMER_INIT;
                    rumble_hi_shift = JFG_DOG_RUMBLE_HI_SHIFT;
                    break;
                }
            } else if (part_idx == 0) {
                gMod017_dogcontrol_bss_1 |= 4;
                gMod017_dogcontrol_bss_2 |= 1;
                rumble_lo_timer = JFG_DOG_RUMBLE_TIMER_INIT;
                rumble_lo_shift = JFG_DOG_RUMBLE_LO_SHIFT;
            } else if (part_idx == 1) {
                gMod017_dogcontrol_bss_1 |= 2;
                gMod017_dogcontrol_bss_2 |= 1;
                rumble_lo_timer = JFG_DOG_RUMBLE_TIMER_INIT;
                rumble_lo_shift = JFG_DOG_RUMBLE_MID_SHIFT;
            } else {
                gMod017_dogcontrol_bss_1 |= 1;
                gMod017_dogcontrol_bss_2 |= 1;
                rumble_hi_timer = JFG_DOG_RUMBLE_TIMER_INIT;
                rumble_hi_shift = JFG_DOG_RUMBLE_HI_SHIFT;
            }
            part_count = actor_obj->hitbox->part_count;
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
        s16 cmd = (ctrl->char_form_01 == JFG_DOG_FORM_ALT)
                      ? JFG_DOG_RUMBLE_HI_TAG_FORM2
                      : JFG_DOG_RUMBLE_HI_TAG_DEFAULT;

        jfgDogPushRumblePair(cmd, (s16)amp);
        ctrl->rumble_hi_timer_342 = (s8)dogDecrementTimer((s32)ctrl->rumble_hi_timer_342, dt);
    }

    if (ctrl->rumble_lo_timer_340 != 0) {
        s32 amp = mathSin((u32)(s32)(s16)((u32)(s32)ctrl->rumble_lo_timer_340 << 11)) >>
                  ctrl->rumble_lo_shift_341;
        s16 cmd = (ctrl->char_form_01 == JFG_DOG_FORM_ALT)
                      ? JFG_DOG_RUMBLE_LO_TAG_FORM2
                      : JFG_DOG_RUMBLE_LO_TAG_DEFAULT;

        jfgDogPushRumblePair(cmd, (s16)amp);
        ctrl->rumble_lo_timer_340 = (s8)dogDecrementTimer((s32)ctrl->rumble_lo_timer_340, dt);
    }

    hp = actor_obj->hitbox->hp;
    if (hp >= JFG_DOG_HP_ALIVE_MIN) {
        u8 dmg_state = ctrl->damage_flash_190;

        if (dmg_state == JFG_DOG_DMG_STATE_LIGHT) {
            if (ctrl->invuln_flag_5c8 == 0) {
                ctrl->damage_flash_190 = JFG_DOG_DMG_FLASH_TIMER;
                took_hit = 1;
                actor_obj->hitbox->hp = (s16)(actor_obj->hitbox->hp - JFG_DOG_HP_ALIVE_MIN);
                gMod017_dogcontrol_bss_1 |= 2;
                gMod017_dogcontrol_bss_2 |= 2;
                hp = actor_obj->hitbox->hp;
            }
        } else if (dmg_state == JFG_DOG_DMG_STATE_HEAVY) {
            if (ctrl->invuln_flag_5c8 == 0) {
                ctrl->damage_flash_190 = JFG_DOG_DMG_FLASH_TIMER;
                took_hit = 1;
                actor_obj->hitbox->hp = (s16)(actor_obj->hitbox->hp - JFG_DOG_DMG_HEAVY_200);
                gMod017_dogcontrol_bss_1 |= 4;
                gMod017_dogcontrol_bss_2 |= 2;
                hp = actor_obj->hitbox->hp;
            }
        } else if ((ctrl->hazard_hit_56f != 0) && (dmg_state == 0U)) {
            ctrl->damage_flash_190 = JFG_DOG_DMG_FLASH_TIMER;
            gMod017_dogcontrol_bss_1 |= 1;
            gMod017_dogcontrol_bss_2 |= 1;
            took_hit = 1;
            hp = actor_obj->hitbox->hp;
        }

        if (hp < JFG_DOG_HP_ALIVE_MIN) {
            actor_obj->hitbox->hp = 0;
            if (multiPlayerGame != 0U) {
                hitPlayerKilledPlayer(actor_obj, actor_obj);
            }
        }
    }

    flash_timer = (u8)(ctrl->damage_flash_190 & JFG_DOG_DMG_FLASH_MASK);
    ctrl->damage_flash_190 = (u8)dogDecrementTimer((s32)flash_timer, dt);

    if ((took_hit != 0) && (ctrl->move_state != JFG_DOG_MOVE_STATE_FLY)) {
        charSpeak(actor_obj, JFG_DOG_SPEAK_HURT);
        ctrl->hurt_flash_timer_148 = JFG_DOG_HURT_FLASH_FRAMES;
    } else {
        ctrl->hurt_flash_timer_148 = (s8)dogDecrementTimer((s32)ctrl->hurt_flash_timer_148, dt);
    }

    if (ctrl->hurt_flash_timer_148 != 0) {
        fxNightVisionSkip();
        frontFlashScreen(0, (s32)ctrl->player_id, JFG_DOG_DAMAGE_FLASH_RGBA);
    }
}

void dogcontrol_step_4(OpaquePtr model_data_raw, OpaquePtr model_inst_raw, OpaquePtr ctrl_raw, s32 tex_step) {
    Wave8ModsObjectsJfgDogModelData *model_data = model_data_raw;
    Wave8ModsObjectsJfgDogModelInst *model_inst = model_inst_raw;
    JfgDogPlayerControl *ctrl = ctrl_raw;
    JfgDogTexAnimSlot *slot = model_inst->tex_slots;
    s16 *frame_out = model_inst->tex_frame_ptrs[model_inst->active_buf_idx];
    s32 count = (s32)model_data->tex_anim_count;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 tex_idx = slot->flags_and_tex_idx & 0xFF;
        JfgDogTexDesc *tex = model_data->tex_entries[tex_idx].tex;

        switch (tex_idx) {
        case JFG_DOG_TEX_CASE_EYES: {
            s32 frame_pos = (s32)slot->frame_a;

            if (((slot->flags_and_tex_idx & JFG_DOG_TEX_BLINK_BIT) != 0) &&
                (ctrl->move_state == JFG_DOG_MOVE_STATE_FLY)) {
                blinkMode = JFG_DOG_BLINK_MODE_CLOSED;
            }
            texAnimateTexture(tex, &slot->flags_and_tex_idx, &frame_pos, tex_step);
            slot->frame_a = (s16)frame_pos;
            break;
        }
        case JFG_DOG_TEX_CASE_TREAD_A:
        case JFG_DOG_TEX_CASE_TREAD_B: {
            s32 frame_pos = (s32)slot->frame_a;

            if (ctrl->turn_anim_state == 0) {
                f32 strafe = ctrl->strafe_speed;
                f32 fwd = ctrl->forward_vel;
                f32 abs_strafe = (strafe < 0.0f) ? -strafe : strafe;
                f32 abs_fwd = (fwd < 0.0f) ? -fwd : fwd;

                if (abs_fwd < abs_strafe) {
                    frame_pos += (s32)(-strafe * JFG_DOG_TREAD_SCROLL_SCALE);
                } else {
                    frame_pos += (s32)(-fwd * JFG_DOG_TREAD_SCROLL_SCALE);
                }
            }
            while (frame_pos >= (s32)tex->anim_limit) {
                frame_pos -= (s32)tex->anim_limit;
            }
            while (frame_pos < 0) {
                frame_pos += (s32)tex->anim_limit;
            }
            slot->frame_a = (s16)frame_pos;
            break;
        }
        default:
            break;
        }

        *frame_out++ = (s16)((slot->frame_a >> 8) * tex->frame_stride);
        if (slot->frame_b >= 0) {
            *frame_out++ = (s16)((slot->frame_b >> 8) * tex->frame_stride);
        }
        slot++;
    }
}

void dogcontrol_step_5(f32 *actor_obj_raw, f32 *ctrl_raw, f32 dt) {
    Wave8ModsObjectsJfgDogActorObj *actor_obj = jfgDogObjFromF32Ptr(actor_obj_raw);
    JfgDogPlayerControl *ctrl = jfgDogCtrlFromF32Ptr(ctrl_raw);
    u8 move_state = ctrl->move_state;

    ctrl->strafe_active_56c = 0U;
    if ((move_state == JFG_DOG_MOVE_STATE_IDLE) ||
        (move_state == JFG_DOG_MOVE_STATE_SWIM) ||
        (move_state == JFG_DOG_MOVE_STATE_JETPACK)) {
        const JfgDogControlModeKeys *mode_keys = jfgDogGetControlModeKeys();

        if ((mode_keys->strafe_left_mask_14 & (u32)controlKeys) != 0U) {
            ctrl->strafe_speed -= gMod017_dogcontrol_data_15 * dt;
            if (ctrl->strafe_speed < JFG_DOG_STRAFE_SPEED_MIN) {
                ctrl->strafe_speed = JFG_DOG_STRAFE_SPEED_MIN;
            }
            if ((ctrl->char_form_01 == JFG_DOG_FORM_SPECIAL) &&
                (actor_obj->anim_id != JFG_DOG_ANIM_STRAFE_LEFT)) {
                dogcontrol_step_15(actor_obj, ctrl_raw, JFG_DOG_ANIM_STRAFE_LEFT, 0);
            }
            ctrl->strafe_active_56c = 1U;
        } else if ((mode_keys->strafe_right_mask_18 & (u32)controlKeys) != 0U) {
            ctrl->strafe_speed += gMod017_dogcontrol_data_16 * dt;
            if (ctrl->strafe_speed > JFG_DOG_STRAFE_SPEED_MAX) {
                ctrl->strafe_speed = JFG_DOG_STRAFE_SPEED_MAX;
            }
            if ((ctrl->char_form_01 == JFG_DOG_FORM_SPECIAL) &&
                (actor_obj->anim_id != JFG_DOG_ANIM_STRAFE_RIGHT)) {
                dogcontrol_step_15(actor_obj, ctrl_raw, JFG_DOG_ANIM_STRAFE_RIGHT, 0);
            }
            ctrl->strafe_active_56c = 1U;
        }
    }

    if (ctrl->strafe_active_56c == 0U) {
        f32 strafe;

        ctrl->strafe_speed *= Powerf(gMod017_dogcontrol_data_17, (s32)dt);
        strafe = ctrl->strafe_speed;
        if ((gMod017_dogcontrol_data_18 < strafe) && (strafe < gMod017_dogcontrol_data_19)) {
            ctrl->strafe_speed = 0.0f;
        }
    }
}

void dogcontrol_step_6(s32 unused_a, s32 unused_b, s32 unused_c, s32 unused_d) {
    (void)unused_a;
    (void)unused_b;
    (void)unused_c;
    (void)unused_d;
}
