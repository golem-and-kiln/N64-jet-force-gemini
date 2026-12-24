/* Menu TV monitor framebuffer feed/static noise, menu camera lookup, and arm initialization. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b21.h"

static s16 menuCamStepCoordToward(s16 cur, s16 target, s32 step) {
    s16 next = cur;

    if (cur < target) {
        next = (s16)(cur + step);
        if (next > target) {
            next = target;
        }
    } else if (cur > target) {
        next = (s16)(cur - step);
        if (next < target) {
            next = target;
        }
    }
    return next;
}

static void menuCamRenderTvFeed(
    const JfgMenuTvState *tv_state,
    JfgTvTexture *tex
) {
    const u16 *screen_pixels = jfgCamGetOtherScreenPixels();
    s32 tex_w = (s32)tex->width;
    s32 tex_h = (s32)tex->height;
    s32 rect_h_three_quarters = ((s32)tv_state->rect_h * 3) / 4;
    f32 x_step = (f32)tv_state->rect_h / (f32)tex_w;
    f32 y_step = (f32)rect_h_three_quarters / (f32)tex_h;
    s32 dither_xor = 0;
    s32 row;

    for (row = tex_h - 1; row >= 0; row--) {
        s32 src_y = (s32)(((f32)row * y_step) + (f32)tv_state->rect_y);
        const u16 *src_row = screen_pixels + (src_y * JFG_CAM_SCREEN_WIDTH) + tv_state->rect_x;
        u16 *dst_row = &tex->pixels[tex_w * ((tex_h - row) - 1)];
        f32 src_x = 0.0f;
        s32 col;

        for (col = 0; col < tex_w; col++) {
            dst_row[col ^ dither_xor] = src_row[(s32)src_x];
            src_x += x_step;
        }
        dither_xor ^= 2;
    }
}

void menuCamFacingTVControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgMenuTvObj *tv_obj = obj_raw;
    JfgMenuTvState *tv_state = tv_obj->state;
    Wave5ModsSmallJfgMenuCamState *cam_state = NULL;
    const JfgMenuCharDef *focus_def = NULL;
    OpaquePtr tex_raw;
    JfgTvTexture *tex;

    if (tv_state->cam_obj == NULL) {
        tv_state->cam_obj = menuCamGetObjPtr();
        tv_state->cooldown_timer = (s16)mathRnd(JFG_TV_COOLDOWN_INIT_MIN, JFG_TV_COOLDOWN_INIT_MAX);
    }

    if (tv_state->cam_obj != NULL) {
        JfgMenuCharObj *char_obj;

        cam_state = tv_state->cam_obj->state;
        if (cam_state->idle_timer <= 0) {
            f32 blend = 1.0f - Powerf(gMod135_menucamfacingtvcleanup_data_15, delta_frames);
            s16 target_rot = (s16)((s32)cam_state->target_yaw + JFG_CAM_YAW_HALF_TURN);

            tv_obj->rot_x = dAngle(tv_obj->rot_x, target_rot, blend);
        }

        char_obj = cam_state->char_objs[cam_state->active_char_idx];
        focus_def = char_obj->def;
    }

    if (focus_def == NULL) {
        return;
    }

    if (tv_state->rect_h == 0) {
        tv_state->rect_x = focus_def->tv_rect_x;
        tv_state->rect_y = focus_def->tv_rect_y;
        tv_state->rect_h = focus_def->tv_rect_h;
    } else {
        tv_state->rect_x = menuCamStepCoordToward(tv_state->rect_x, focus_def->tv_rect_x, delta_frames);
        tv_state->rect_y = menuCamStepCoordToward(tv_state->rect_y, focus_def->tv_rect_y, delta_frames);
        tv_state->rect_h = menuCamStepCoordToward(tv_state->rect_h, focus_def->tv_rect_h, delta_frames);
    }

    tex_raw = tv_obj->model_insts[0]->model_def->textures[0].tex;
    tex = tex_raw;
    menuCamRenderTvFeed(tv_state, tex);

    if (tv_state->static_timer > 0) {
        s32 tex_w = (s32)tex->width;
        s32 tex_h = (s32)tex->height;
        s32 noise_count = (tex_w * tex_h * (s32)tv_state->static_timer) / 100;
        s32 i;

        for (i = 0; i < noise_count; i++) {
            s32 rnd_y = mathRnd(0, tex_h - 1);
            s32 rnd_x = mathRnd(0, tex_w - 1);
            s32 dst_y = (tex_h - rnd_y) - 1;
            s32 gray = mathRnd(0, 0x80) * 2;

            tex->pixels[(tex_w * dst_y) + rnd_x] = (u16)(gray | (gray << 5) | (gray << 10) | 1);
        }

        if ((s32)tv_state->static_timer < delta_frames) {
            tv_state->cooldown_timer = (s16)mathRnd(JFG_TV_COOLDOWN_MIN, JFG_TV_COOLDOWN_MAX);
            tv_state->static_timer = 0;
        } else {
            tv_state->static_timer = (s16)((s32)tv_state->static_timer - delta_frames);
        }

        if ((cam_state->flags & JFG_CAM_FLAG_FOCUSED) != 0) {
            if (tv_state->snd_handle != 0) {
                jfgCamAmSndStop(tv_state->snd_handle);
            }
        } else {
            if (tv_state->snd_handle == 0) {
                amSndPlay(JFG_CAM_SND_TV_STATIC, &tv_state->snd_handle);
            }
            if (tv_state->snd_handle != 0) {
                s32 vol = (s32)tv_state->static_timer * 2;

                if (vol >= (JFG_TV_SND_MAX_VOL + 1)) {
                    vol = JFG_TV_SND_MAX_VOL;
                }
                amSndSetVol(JFG_CAM_SND_TV_STATIC, tv_state->snd_handle, vol & 0xFF);
            }
        }
    } else {
        if (tv_state->snd_handle != 0) {
            jfgCamAmSndStop(tv_state->snd_handle);
        }
        if ((s32)tv_state->cooldown_timer < delta_frames) {
            tv_state->static_timer = (s16)mathRnd(JFG_TV_STATIC_MIN, JFG_TV_STATIC_MAX);
        } else {
            tv_state->cooldown_timer = (s16)((s32)tv_state->cooldown_timer - delta_frames);
        }
    }
}

void menuCamFacingTVCleanup(OpaquePtr obj_raw) {
    JfgMenuTvObj *tv_obj = obj_raw;
    JfgMenuTvState *tv_state = tv_obj->state;

    if (tv_state->snd_handle != 0) {
        jfgCamAmSndStop(tv_state->snd_handle);
    }
}

OpaquePtr menuCamGetObjPtr(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    Wave5ModsSmallJfgMenuCamObj **obj_list = jfgCamGetObjList(&start_idx, &end_idx);
    s32 i;

    for (i = start_idx; i < end_idx; i++) {
        if (obj_list[i]->obj_type == JFG_OBJ_TYPE_MENU_CAM) {
            return obj_list[i];
        }
    }
    return NULL;
}

void multiCharArmInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgMultiCharArmObj *arm_obj = obj_raw;
    const JfgMultiCharArmSetup *setup = setup_raw;
    JfgMultiCharArmState *arm_state = arm_obj->state;

    arm_state->base_rot_x = setup->base_rot_x;
    arm_state->active_rot_x = setup->active_rot_x;
    arm_state->trigger_tilt = setup->trigger_tilt;
    arm_state->target_tilt = setup->target_tilt;
    arm_state->tilt_angle = arm_state->target_tilt;
    arm_state->target_mesh_idx = setup->param_12;
    arm_state->cur_mesh_idx = setup->initial_mesh_idx;
    arm_obj->mesh_idx = (s8)setup->initial_mesh_idx;
    arm_obj->rot_x = arm_state->base_rot_x;
}
