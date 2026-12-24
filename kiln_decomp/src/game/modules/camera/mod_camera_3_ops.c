/* Character-select menu camera control, focus selection, and cleanup. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b22.h"

static void menuCamCollectSlots(JfgMenuObject *cam_obj, Wave5ModsSmallJfgMenuCamStateV2 *cam_state) {
    s32 list_start = 0;
    s32 list_end = 0;
    JfgMenuObject **obj_list = jfgMenuGetObjList(&list_start, &list_end);
    s16 fog_near = 0;
    s16 fog_far = 0;
    u8 fog_r = 0;
    u8 fog_g = 0;
    u8 fog_b = 0;
    s32 idx;

    for (idx = list_start; idx < list_end; idx++) {
        JfgMenuObject *obj = obj_list[idx];
        if (obj->obj_type == JFG_OBJ_TYPE_MENU_CHAR_SLOT) {
            JfgMenuCharSetup *slot_setup = obj->setup;
            u8 slot_idx = slot_setup->slot_idx;

            cam_state->char_objs[slot_idx] = obj;
            if ((s32)cam_state->max_focus_idx < (s32)slot_idx) {
                cam_state->max_focus_idx = (s8)slot_idx;
            }
        }
    }

    cam_state->initialized = 1;
    menuCamSetFocus(cam_obj, 0);

    jfgMenuTrackGetFog(
        0,
        &fog_near,
        &fog_far,
        &cam_state->fog_max_near,
        &fog_r,
        &fog_g,
        &fog_b,
        &cam_state->fog_wave_speed
    );
    cam_state->fog_near_q20 = (s32)fog_near << 20;
    cam_state->fog_far_q20 = (s32)fog_far << 20;
    cam_state->fog_r_q20 = (s32)fog_r << 20;
    cam_state->fog_g_q20 = (s32)fog_g << 20;
    cam_state->fog_b_q20 = (s32)fog_b << 20;
}

static void menuCamHandleSelectionInput(JfgMenuObject *cam_obj, Wave5ModsSmallJfgMenuCamStateV2 *cam_state, s32 dt) {
    if (cam_state->input_cooldown > 0) {
        cam_state->input_cooldown = (s8)(cam_state->input_cooldown - dt);
        return;
    }

    if ((cam_state->flags & JFG_MENUCAM_FLAG_SELECTED) != 0) {
        return;
    }

    if (joyGetStickX(0) < JFG_MENUCAM_STICK_LEFT_TH || (joyGetPressed(0) & JFG_MENUCAM_BTN_L) != 0) {
        if (menuCamSetFocus(cam_obj, 1) != 0) {
            cam_state->input_cooldown = JFG_MENUCAM_COOLDOWN_TICKS;
            cam_state->tilt_timer = JFG_MENUCAM_TILT_DELAY_TICKS;
        }
    } else if (joyGetStickX(0) >= JFG_MENUCAM_STICK_RIGHT_TH || (joyGetPressed(0) & JFG_MENUCAM_BTN_R) != 0) {
        if (menuCamSetFocus(cam_obj, 0) != 0) {
            cam_state->input_cooldown = JFG_MENUCAM_COOLDOWN_TICKS;
            cam_state->tilt_timer = JFG_MENUCAM_TILT_DELAY_TICKS;
        }
    } else if (joyGetStickX(0) >= -(JFG_MENUCAM_STICK_DEADZONE - 1) && joyGetStickX(0) < JFG_MENUCAM_STICK_DEADZONE) {
        cam_state->input_cooldown = 0;
    }
}

static void menuCamResetTvTimers(s16 group_id) {
    s32 list_start = 0;
    s32 list_end = 0;
    JfgMenuObject **obj_list = jfgMenuGetObjList(&list_start, &list_end);
    s32 idx;

    for (idx = list_start; idx < list_end; idx++) {
        JfgMenuObject *obj = obj_list[idx];
        if (obj->obj_type == JFG_OBJ_TYPE_MENU_TV) {
            Wave5ModsSmallJfgMenuTvState *tv_state = obj->state;
            if (tv_state->group_id == group_id) {
                tv_state->frame_a = 0;
                tv_state->frame_b = 0;
            }
        }
    }
}

static void menuCamHandleConfirmInput(Wave5ModsSmallJfgMenuCamStateV2 *cam_state, const JfgMenuCamSetup *cam_setup) {
    JfgMenuObject *focus_obj = cam_state->char_objs[cam_state->focus_idx];
    JfgMenuSlotState *slot_state;
    JfgMenuCharSetup *slot_setup;
    JfgMenuObject *arm_obj;

    if (focus_obj == NULL) {
        return;
    }

    slot_state = focus_obj->state;
    slot_setup = focus_obj->setup;
    arm_obj = slot_state->target_obj;
    if (slot_state->anim_path == NULL) {
        return;
    }

    if ((joyGetPressed(0) & JFG_MENUCAM_BTN_A) != 0) {
        if ((cam_state->flags & JFG_MENUCAM_FLAG_SELECTED) == 0) {
            cam_state->flags |= JFG_MENUCAM_FLAG_SELECTED;
            if (arm_obj != NULL && (s32)slot_setup->select_anim != (s32)arm_obj->cur_anim_id) {
                objAnimSetMove(arm_obj, (s8)slot_setup->select_anim, 0.0f);
            }
            slot_state->anim_path->anim_speed = (f32)slot_setup->select_speed / 255.0f;
        } else if ((cam_state->flags & JFG_MENUCAM_FLAG_CONFIRMED) == 0) {
            cam_state->flags |= JFG_MENUCAM_FLAG_CONFIRMED;
            objAnimSetMove(arm_obj, (s8)slot_setup->confirm_anim, 0.0f);
            slot_state->anim_path->anim_speed = (f32)slot_setup->confirm_speed / 255.0f;
            menuCamResetTvTimers(cam_setup->tv_group_id);
        }
    } else if ((joyGetPressed(0) & JFG_MENUCAM_BTN_B) != 0) {
        if ((cam_state->flags & JFG_MENUCAM_FLAG_CONFIRMED) == 0) {
            cam_state->flags &= ~JFG_MENUCAM_FLAG_SELECTED;
            if (arm_obj != NULL && (s32)slot_setup->deselect_anim != (s32)arm_obj->cur_anim_id) {
                objAnimSetMove(arm_obj, (s8)slot_setup->deselect_anim, 0.0f);
            }
            slot_state->anim_path->anim_speed = (f32)slot_setup->deselect_speed / 255.0f;
        }
    }
}

static void menuCamUpdateBlends(Wave5ModsSmallJfgMenuCamStateV2 *cam_state, s32 dt) {
    s32 step;

    if ((cam_state->flags & JFG_MENUCAM_FLAG_SELECTED) != 0) {
        for (step = 0; step < dt; step++) {
            cam_state->zoom_blend += (1.0f - cam_state->zoom_blend) * gMod135_menucamfacingtvcleanup_data_6;
        }
    } else {
        for (step = 0; step < dt; step++) {
            cam_state->zoom_blend += (0.0f - cam_state->zoom_blend) * gMod135_menucamfacingtvcleanup_data_8;
        }
    }

    if ((cam_state->flags & JFG_MENUCAM_FLAG_CONFIRMED) != 0) {
        for (step = 0; step < dt; step++) {
            cam_state->rot_blend += (1.0f - cam_state->rot_blend) * gMod135_menucamfacingtvcleanup_data_10;
        }
    }

    if (cam_state->tilt_timer > 0) {
        cam_state->tilt_timer = (s8)(cam_state->tilt_timer - dt);
        for (step = 0; step < dt; step++) {
            cam_state->tilt_blend += (0.0f - cam_state->tilt_blend) * gMod135_menucamfacingtvcleanup_data_11;
        }
    } else {
        for (step = 0; step < dt; step++) {
            cam_state->tilt_blend += (1.0f - cam_state->tilt_blend) * gMod135_menucamfacingtvcleanup_data_12;
        }
    }
}

static void menuCamUpdateFogAndFov(
    Wave5ModsSmallJfgMenuCamStateV2 *cam_state,
    const JfgMenuCamSetup *cam_setup,
    const JfgMenuLevel *level,
    s32 dt
) {
    f32 fov = camGetFOV();
    f32 target_fov;
    s32 target_r;
    s32 target_g;
    s32 target_b;
    s32 target_near;
    s32 target_far;
    s32 step;

    if ((cam_state->flags & JFG_MENUCAM_FLAG_SELECTED) != 0) {
        target_r = (s32)cam_setup->fog_r << 20;
        target_g = (s32)cam_setup->fog_g << 20;
        target_b = (s32)cam_setup->fog_b << 20;
        target_near = (s32)cam_setup->fog_near << 20;
        target_far = (s32)cam_setup->fog_far << 20;
        target_fov = JFG_MENUCAM_SELECT_FOV;
    } else {
        target_r = (s32)level->fog_r << 20;
        target_g = (s32)level->fog_g << 20;
        target_b = (s32)level->fog_b << 20;
        target_near = (s32)level->fog_near << 20;
        target_far = (s32)level->fog_far << 20;
        target_fov = (f32)level->fov;
    }

    for (step = 0; step < dt; step++) {
        cam_state->fog_near_q20 += (target_near - cam_state->fog_near_q20) >> 5;
        cam_state->fog_far_q20 += (target_far - cam_state->fog_far_q20) >> 5;
        cam_state->fog_r_q20 += (target_r - cam_state->fog_r_q20) >> 5;
        cam_state->fog_g_q20 += (target_g - cam_state->fog_g_q20) >> 5;
        cam_state->fog_b_q20 += (target_b - cam_state->fog_b_q20) >> 5;
        fov += (target_fov - fov) * JFG_MENUCAM_FOV_LERP_RATE;
    }

    trackSetFog(
        0,
        (s16)(cam_state->fog_near_q20 >> 20),
        (s16)(cam_state->fog_far_q20 >> 20),
        cam_state->fog_max_near,
        (u8)(cam_state->fog_r_q20 >> 20),
        (u8)(cam_state->fog_g_q20 >> 20),
        (u8)(cam_state->fog_b_q20 >> 20),
        (s8)cam_state->fog_wave_speed
    );
    camSetFOV(fov, 1);
}

static void menuCamUpdateTurnSound(Wave5ModsSmallJfgMenuCamStateV2 *cam_state, s32 dt) {
    s32 cur_yaw = (s32)cam_state->cur_yaw;
    s32 target_yaw = (s32)cam_state->target_yaw;
    s32 yaw_err;
    s32 step;

    if ((cam_state->flags & JFG_MENUCAM_FLAG_TURN_LEFT) == 0) {
        if (cur_yaw > target_yaw) {
            target_yaw += JFG_MENUCAM_FULL_TURN_UNITS;
        }
    } else {
        if (cur_yaw < target_yaw) {
            target_yaw -= JFG_MENUCAM_FULL_TURN_UNITS;
        }
    }

    for (step = 0; step < dt; step++) {
        cur_yaw += (target_yaw - cur_yaw) >> 5;
    }

    cam_state->cur_yaw = (s16)cur_yaw;
    yaw_err = target_yaw - cur_yaw;
    if (yaw_err < 0) {
        yaw_err = -yaw_err;
    }

    if (yaw_err < JFG_MENUCAM_YAW_SETTLE_TH) {
        if (cam_state->snd_moving != 0) {
            if (cam_state->snd_handle != 0) {
                /* TODO: binary passes cam_state->snd_handle in $a0; game_api.h types amSndStop(void). */
                amSndStop();
            }
            amSndPlay(JFG_MENUCAM_SND_SETTLE, NULL);
            cam_state->snd_moving = 0;
        }
        return;
    }

    cam_state->snd_moving = 1;
    if (cam_state->snd_handle == 0) {
        amSndPlay(JFG_MENUCAM_SND_MOVE, &cam_state->snd_handle);
    }

    if (cam_state->snd_handle != 0) {
        f32 pitch_norm = (f32)yaw_err / gMod135_menucamfacingtvcleanup_data_14;
        if (pitch_norm > 1.0f) {
            pitch_norm = 1.0f;
        }
        amSndSetPitchDirect(cam_state->snd_handle, Jfg_BitwiseS32(pitch_norm + JFG_MENUCAM_SND_PITCH_BASE));
    }
}

void menuCamControl(OpaquePtr cam_obj_raw, s32 dt) {
    JfgMenuObject *cam_obj = cam_obj_raw;
    Wave5ModsSmallJfgMenuCamStateV2 *cam_state = cam_obj->state;
    JfgMenuCamSetup *cam_setup = cam_obj->setup;
    JfgMenuLevel *level = jfgMenuGetLevel();
    JfgMenuObject *active_cam;
    JfgMenuObject *focus_obj;
    JfgMenuCharSetup *focus_setup;
    JfgMenuSlotState *focus_state;
    JfgMenuObject *look_obj;
    f32 idle_radius;
    f32 idle_x;
    f32 idle_y;
    f32 idle_z;
    s32 select_angle;
    f32 select_x;
    f32 select_y;
    f32 select_z;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 focus_yaw_offset;
    s16 focus_pitch_offset;
    s16 base_yaw;
    s16 base_pitch;
    s16 blended_yaw;
    s16 out_pitch;

    if (cam_state->initialized == 0) {
        menuCamCollectSlots(cam_obj, cam_state);
    }

    menuCamHandleSelectionInput(cam_obj, cam_state, dt);
    menuCamHandleConfirmInput(cam_state, cam_setup);
    menuCamUpdateBlends(cam_state, dt);

    camSetNo(0);
    active_cam = camGetPtr();

    idle_radius = (f32)cam_setup->idle_dist + ((f32)(cam_setup->tilt_dist - (s32)cam_setup->idle_dist) * cam_state->tilt_blend);
    idle_x = Sinf((u32)(s32)cam_state->cur_yaw) * idle_radius;
    idle_y = (f32)cam_setup->idle_height + ((f32)(cam_setup->tilt_height - cam_setup->idle_height) * cam_state->tilt_blend);
    idle_z = Cosf((s32)cam_state->cur_yaw) * idle_radius;

    focus_obj = cam_state->char_objs[cam_state->focus_idx];
    focus_setup = focus_obj->setup;
    select_angle = (s32)((f32)cam_state->cur_yaw + ((1.0f - cam_state->rot_blend) * (f32)focus_setup->cam_yaw_delta));
    select_x = Sinf((u32)select_angle) * (f32)cam_setup->select_dist;
    select_y = (f32)cam_setup->select_height;
    select_z = Cosf(select_angle) * (f32)cam_setup->select_dist;

    active_cam->pos.x = (cam_state->zoom_blend * (select_x - idle_x)) + idle_x + cam_obj->pos.x;
    active_cam->pos.y = (cam_state->zoom_blend * (select_y - idle_y)) + idle_y + cam_obj->pos.y;
    active_cam->pos.z = (cam_state->zoom_blend * (select_z - idle_z)) + idle_z + cam_obj->pos.z;

    menuCamUpdateFogAndFov(cam_state, cam_setup, level, dt);

    focus_yaw_offset = focus_setup->yaw_offset;
    focus_pitch_offset = focus_setup->pitch_offset;
    focus_state = focus_obj->state;
    look_obj = focus_state->target_obj;
    if (look_obj == NULL) {
        look_obj = focus_obj;
    }

    dx = look_obj->pos.x - active_cam->pos.x;
    dy = look_obj->pos.y - active_cam->pos.y;
    dz = look_obj->pos.z - active_cam->pos.z;
    focus_yaw_offset = (s16)(focus_yaw_offset - Arctanf(dx, dz));
    focus_pitch_offset = (s16)(focus_pitch_offset - Arctanf(dy, sqrtf((dx * dx) + (dy * dy) + (dz * dz))));

    dx = cam_obj->pos.x - active_cam->pos.x;
    dy = (cam_obj->pos.y + (f32)cam_setup->look_y_offset) - active_cam->pos.y;
    dz = cam_obj->pos.z - active_cam->pos.z;
    base_yaw = (s16)(-Arctanf(dx, dz));
    base_pitch = (s16)(-Arctanf(dy, sqrtf((dx * dx) + (dy * dy) + (dz * dz))));

    blended_yaw = dAngle(base_yaw, focus_yaw_offset, cam_state->zoom_blend);
    out_pitch = dAngle(base_pitch, focus_pitch_offset, cam_state->zoom_blend);
    active_cam->rot_x = dAngle(blended_yaw, base_yaw, cam_state->rot_blend);
    active_cam->rot_y = out_pitch;

    menuCamUpdateTurnSound(cam_state, dt);
}

s32 menuCamSetFocus(OpaquePtr cam_obj_raw, s32 dir) {
    JfgMenuObject *cam_obj = cam_obj_raw;
    Wave5ModsSmallJfgMenuCamStateV2 *cam_state = cam_obj->state;
    JfgMenuObject *focus_obj;
    s32 prev_focus;

    mainGetGame();
    prev_focus = (s32)cam_state->focus_idx;

    if (cam_state->max_focus_idx >= 0) {
        s32 step = (dir == 0) ? 1 : -1;
        do {
            cam_state->focus_idx = (s8)(cam_state->focus_idx + step);
            if (cam_state->focus_idx > cam_state->max_focus_idx) {
                cam_state->focus_idx = 0;
            } else if (cam_state->focus_idx < 0) {
                cam_state->focus_idx = cam_state->max_focus_idx;
            }
        } while (
            cam_state->char_objs[cam_state->focus_idx] == NULL ||
            mainGetGameFlag(jfgMenuCamGetCharUnlockFlag(cam_state->focus_idx)) == 0 ||
            mainGetGameFlag(jfgMenuCamGetCharLockFlag(cam_state->focus_idx)) != 0
        );
    } else {
        cam_state->focus_idx = 0;
    }

    focus_obj = cam_state->char_objs[cam_state->focus_idx];
    if (focus_obj != NULL) {
        f32 dx = focus_obj->pos.x - cam_obj->pos.x;
        f32 dy = focus_obj->pos.y - cam_obj->pos.y;
        f32 dz = focus_obj->pos.z - cam_obj->pos.z;

        cam_state->target_yaw = (s16)Arctanf(dx, dz);
        cam_state->target_pitch = (s16)(-Arctanf(dy, sqrtf((dx * dx) + (dy * dy) + (dz * dz))));
        if (prev_focus != (s32)cam_state->focus_idx) {
            cam_state->flags = (cam_state->flags & ~JFG_MENUCAM_FLAG_TURN_LEFT) | dir;
        }
    }

    return prev_focus != (s32)cam_state->focus_idx;
}

void menuCamCleanup(OpaquePtr cam_obj_raw) {
    JfgMenuObject *cam_obj = cam_obj_raw;
    Wave5ModsSmallJfgMenuCamStateV2 *cam_state = cam_obj->state;

    if (cam_state->snd_handle != 0) {
        /* TODO: binary passes cam_state->snd_handle in $a0; game_api.h types amSndStop(void). */
        amSndStop();
    }
}
