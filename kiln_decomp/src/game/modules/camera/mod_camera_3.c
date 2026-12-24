/* Character transformation pad state machine, camera orbit, and menu camera focus/TV init. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b20.h"

void transformerControl(OpaquePtr obj_raw, s32 dt_frames) {
    Wave5ModsSmallJfgTransformerObj *obj = obj_raw;
    JfgTransformerPlayerObj *player_obj = jfgTransformerPlayerFromS32(objGetPlayerNo(0));
    Wave5ModsSmallJfgTransformerState *state;
    JfgTransformerPlayerCtrl *player_ctrl;
    JfgTransformerGameChar *game_char;
    u16 pressed;

    if (player_obj == NULL) {
        return;
    }

    state = obj->state;
    player_ctrl = player_obj->control;
    pressed = joyGetPressed(0);
    game_char = mainGetGameCharacter(0, (s32)player_ctrl->char_slot);

    transformerinit_step_3(obj_raw, state, dt_frames);

    switch ((s32)state->phase) {
        case 0:
            if (((pressed & JFG_XFORM_TRIGGER_KEY_MASK) != 0U) &&
                (player_ctrl->weapon_mode_568 == 0U) &&
                (player_obj->hitbox->hp >= JFG_XFORM_MIN_HP) &&
                ((game_char->charges_12 > 0) || ((game_char->flags_04 & JFG_XFORM_CHAR_MASK) != 0U)) &&
                (transformerinit_step_4(player_ctrl) != 0)) {
                f32 dx = player_obj->pos.x - obj->pos.x;
                f32 dz = player_obj->pos.z - obj->pos.z;

                if (((dx * dx) + (dz * dz)) < state->trigger_radius_sq) {
                    f32 player_y = player_obj->pos.y;

                    if ((state->min_y <= player_y) && (player_y <= state->max_y)) {
                        player_ctrl->in_transformer_19F = 1;
                        obj->anim_timer = 0;
                        obj->active_flag = 1;
                        transformerinit_step_7(player_obj, 0, 1);
                        transformerinit_step_1(jfgTransformerStateToS32(state), JFG_XFORM_STEP1_HEIGHT_BITS);
                        amSndPlayXYZ(
                            JFG_XFORM_ENTER_SFX_ID,
                            jfgCamF32Bits(obj->pos.x),
                            obj->pos.y,
                            jfgCamF32Bits(obj->pos.z),
                            1U,
                            &state->snd_handle
                        );
                        state->phase = 6U;
                        state->delay_timer = JFG_XFORM_ENTER_DELAY;
                        state->next_phase = 1U;
                    }
                }
            }
            break;

        case 1:
            setupClearScreen(jfgClearScreenDescAsBytePtr(&gMod129_transformerinit_data_2));
            state->phase = 6U;
            state->delay_timer = JFG_XFORM_FADE_IN_DELAY;
            state->next_phase = 2U;
            break;

        case 2: {
            const s16 *model_list_a;
            const s16 *model_list_b;
            u32 skin_idx;

            if ((state->target_slot != (u8)(game_char->flags_04 & JFG_XFORM_CHAR_MASK)) &&
                (game_char->charges_12 > 0)) {
                player_ctrl->transform_char_189 = state->target_slot;
                game_char->flags_04 = (u16)((game_char->flags_04 & JFG_XFORM_CHAR_CLEAR_MASK) |
                    (state->target_slot & JFG_XFORM_CHAR_MASK));
                game_char->charges_12 = (s16)(game_char->charges_12 - 1);
                blastdoorStatus(0, 0);
                blastdoorStatus(1, 1);
            } else {
                player_ctrl->transform_char_189 = 0U;
                game_char->flags_04 &= JFG_XFORM_CHAR_CLEAR_MASK;
                blastdoorStatus(0, 1);
                blastdoorStatus(1, 0);
            }

            model_list_a = jfgTransformerModelListFromS32(transformerinit_step_4(player_ctrl));
            skin_idx = game_char->flags_04 & JFG_XFORM_CHAR_MASK;
            model_list_b = jfgTransformerModelListFromS32(transformerinit_step_5(player_ctrl));
            transformerinit_step_8(player_obj, (s32)model_list_a[skin_idx], (s32)model_list_b[skin_idx]);

            if (state->snd_handle != 0) {
                amSndStopXYZ(state->snd_handle);
            }
            amSndPlayXYZ(
                JFG_XFORM_SWAP_SFX_ID,
                jfgCamF32Bits(obj->pos.x),
                obj->pos.y,
                jfgCamF32Bits(obj->pos.z),
                4U,
                NULL
            );
            state->phase = 3U;
            break;
        }

        case 3:
            setupClearScreen(jfgClearScreenDescAsBytePtr(&gMod129_transformerinit_data_1));
            state->delay_timer = JFG_XFORM_FADE_OUT_DELAY;
            state->phase = 6U;
            state->next_phase = 4U;
            break;

        case 4:
            obj->active_flag = 0;
            state->delay_timer = JFG_XFORM_FADE_OUT_DELAY;
            state->phase = 6U;
            state->next_phase = 5U;
            transformerinit_step_2(state, 1.0f);
            break;

        case 5:
            player_ctrl->in_transformer_19F = 0;
            player_ctrl->hover_height_594 = 0.0f;
            player_ctrl->speed_scale_118 = 0.0f;
            state->phase = 0U;
            break;

        case 6:
            if (dt_frames < (s32)state->delay_timer) {
                state->delay_timer = (u8)((s32)state->delay_timer - dt_frames);
            } else {
                state->phase = state->next_phase;
            }
            break;

        default:
            break;
    }

    if (state->phase != 0U) {
        if (player_ctrl->invuln_timer_5C8 < JFG_XFORM_INVULN_FRAMES) {
            player_ctrl->invuln_timer_5C8 = JFG_XFORM_INVULN_FRAMES;
        }
        mainPauseDisable(JFG_XFORM_INVULN_FRAMES);
    }
}

OpaquePtr transformerinit_step_6(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    OpaquePtr found_obj = NULL;
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        Wave5ModsSmallJfgTransformerObj *obj = jfgTransformerObjFromBytePtr(obj_list[idx]);
        if (obj->obj_type == JFG_XFORM_OBJ_TYPE_PAD) {
            found_obj = obj;
        }
    }

    return found_obj;
}

void transformerinit_step_7(OpaquePtr target_raw, s32 yaw_init, s32 has_initial_cam) {
    JfgTransformerPlayerObj *target = target_raw;
    JfgTransformerCamObj *cam = camGetPtr();
    f32 dx;
    f32 dz;
    f32 dist_xz;
    f32 dy;

    jfgWriteF32Word(&gMod129_transformerinit_bss_4, target->pos.x);
    gMod129_transformerinit_bss_5 = target->pos.y + 4.0f;
    jfgWriteF32Word(&gMod129_transformerinit_bss_6, target->pos.z);

    gMod129_transformerinit_bss_1 = target->pos.x;
    gMod129_transformerinit_bss_2 = target->pos.y + 50.0f;
    gMod129_transformerinit_bss_3 = target->pos.z;

    dx = cam->pos.x - jfgReadF32Word(&gMod129_transformerinit_bss_4);
    dz = cam->pos.z - jfgReadF32Word(&gMod129_transformerinit_bss_6);
    dist_xz = sqrtf((dx * dx) + (dz * dz));
    dy = cam->pos.y - gMod129_transformerinit_bss_5;

    jfgWriteF32Word(&gMod129_transformerinit_bss_7, dist_xz);
    jfgWriteF32Word(&gMod129_transformerinit_bss_8, dy);

    if (has_initial_cam != 0) {
        gMod129_transformerinit_bss_9 = (s16)(JFG_HOVER_ANGLE_FLIP - Arctanf(dx, dz));
    } else {
        gMod129_transformerinit_bss_9 = (s16)yaw_init;
    }

    gMod129_transformerinit_bss_10 = 0;
    gMod129_transformerinit_bss_11 = (s16)has_initial_cam;
    gMod129_transformerinit_bss_12 = dist_xz;
    gMod129_transformerinit_bss_13 = dy;
    gMod129_transformerinit_bss_14 = (s16)yaw_init;
}

void transformerCamera(OpaquePtr cam_raw, s32 dt_frames) {
    JfgTransformerCamObj *cam = cam_raw;
    Wave5ModsSmallJfgTransformerObj *transformer_obj;
    f32 dist_blend;
    f32 rot_blend;
    f32 radius_xz;
    f32 height_y;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 ang_vel;
    s16 target_yaw;
    s16 target_pitch;

    if (gMod129_transformerinit_bss_11 != 0) {
        dist_blend = 1.0f - Powerf(gMod129_transformerinit_data_12, dt_frames);
    } else {
        dist_blend = 1.0f;
    }

    transformer_obj = transformerinit_step_6();
    radius_xz = jfgReadF32Word(&gMod129_transformerinit_bss_7);
    height_y = jfgReadF32Word(&gMod129_transformerinit_bss_8);

    if ((transformer_obj != NULL) && (transformer_obj->active_flag == 0)) {
        radius_xz += (gMod129_transformerinit_bss_12 - radius_xz) * dist_blend;
        height_y += (gMod129_transformerinit_bss_13 - height_y) * dist_blend;
    } else {
        radius_xz += (JFG_XFORM_CAM_DEFAULT_DIST - radius_xz) * dist_blend;
        height_y += (0.0f - height_y) * dist_blend;
    }

    jfgWriteF32Word(&gMod129_transformerinit_bss_7, radius_xz);
    jfgWriteF32Word(&gMod129_transformerinit_bss_8, height_y);

    ang_vel = (s32)(s16)gMod129_transformerinit_bss_10 + (dt_frames * JFG_XFORM_CAM_ANG_ACCEL);
    if (ang_vel > JFG_XFORM_CAM_ANG_VEL_MAX) {
        ang_vel = JFG_XFORM_CAM_ANG_VEL_MAX;
    }
    gMod129_transformerinit_bss_10 = (s16)ang_vel;
    gMod129_transformerinit_bss_9 = (s16)((s16)gMod129_transformerinit_bss_9 + (s16)(ang_vel * dt_frames));

    cam->pos.x = (Sinf((u32)(s32)(s16)gMod129_transformerinit_bss_9) * radius_xz) +
        jfgReadF32Word(&gMod129_transformerinit_bss_4);
    cam->pos.y = gMod129_transformerinit_bss_5 + height_y;
    cam->pos.z = jfgReadF32Word(&gMod129_transformerinit_bss_6) -
        (Cosf((s32)(s16)gMod129_transformerinit_bss_9) * radius_xz);

    dx = cam->pos.x - gMod129_transformerinit_bss_1;
    dy = cam->pos.y - gMod129_transformerinit_bss_2;
    dz = cam->pos.z - gMod129_transformerinit_bss_3;

    target_yaw = (s16)(JFG_HOVER_ANGLE_FLIP - Arctanf(dx, dz));
    target_pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));

    if (gMod129_transformerinit_bss_11 != 0) {
        rot_blend = 1.0f - Powerf(gMod129_transformerinit_data_13, dt_frames);
    } else {
        rot_blend = 1.0f;
    }

    cam->rot_x = dAngle(cam->rot_x, target_yaw, rot_blend);
    cam->rot_y = dAngle(cam->rot_y, target_pitch, rot_blend);
    gMod129_transformerinit_bss_11 = 1;
}

void transformerMovePlayer(OpaquePtr player_obj_raw, OpaquePtr player_ctrl_raw, s32 dt_frames) {
    JfgTransformerPlayerObj *player_obj = player_obj_raw;
    JfgTransformerPlayerCtrl *player_ctrl = player_ctrl_raw;
    Wave5ModsSmallJfgTransformerObj *transformer_obj = transformerinit_step_6();
    f32 damp;
    f32 height_blend;
    f32 move_blend;
    f32 target_y;
    f32 move_x;
    f32 move_y;
    f32 move_z;
    f32 max_rise;

    if (transformer_obj == NULL) {
        return;
    }

    damp = Powerf(gMod129_transformerinit_data_14, dt_frames);
    player_obj->vel_y *= damp;
    height_blend = 1.0f - damp;

    if (transformer_obj->active_flag != 0) {
        player_ctrl->hover_height_594 += (1.0f - player_ctrl->hover_height_594) * height_blend;
    } else {
        player_ctrl->hover_height_594 += (0.0f - player_ctrl->hover_height_594) * height_blend;
    }

    transformer_obj->anim_timer += dt_frames;
    target_y = (((Sinf((u32)(transformer_obj->anim_timer << 8)) * JFG_XFORM_BOB_AMP) +
        JFG_XFORM_HOVER_BASE_HEIGHT) * player_ctrl->hover_height_594) +
        transformer_obj->pos.y;

    move_blend = 1.0f - Powerf(gMod129_transformerinit_data_15, dt_frames);
    move_x = (transformer_obj->pos.x - player_obj->pos.x) * move_blend;
    move_y = (target_y - player_obj->pos.y) * move_blend;
    move_z = (transformer_obj->pos.z - player_obj->pos.z) * move_blend;

    max_rise = (f32)dt_frames * gMod129_transformerinit_data_16;
    if (max_rise < move_y) {
        move_y = max_rise;
    }

    if (player_obj->vel_y < gMod129_transformerinit_data_17) {
        player_obj->vel_y = gMod129_transformerinit_data_17;
    }

    objMoveXYZ(player_obj_raw, move_x, move_y, move_z);
}

void transformerinit_step_8(OpaquePtr player_obj_raw, s32 model_id_a, s32 model_id_b) {
    JfgTransformerPlayerObj *player_obj = player_obj_raw;
    JfgTransformerModelInst *model_a = modLoadModel(model_id_a, 1);
    JfgTransformerPlayerCtrl *player_ctrl;
    JfgTransformerExtraDef *extra_def;
    BytePtr model_a_header;

    if (model_a == NULL) {
        return;
    }

    modFreeModel(jfgTransformerBytePtrFromModelInst(*player_obj->model_insts));
    *player_obj->model_insts = model_a;

    player_ctrl = player_obj->control;
    objAnimSetMove(player_obj_raw, player_obj->anim_id_3B, player_obj->anim_frame_28);
    model_a_header = model_a->model_header;
    modGenAnimMatrices(
        jfgTransformerBytePtrFromModelInst(model_a),
        model_a_header,
        player_obj_raw,
        player_ctrl->anim_blend_48,
        0.0f
    );
    model_a->anim_step_0A = 0;

    extra_def = player_obj->extra_def;
    if ((extra_def->flags_0C & JFG_XFORM_DEF_ATTACH_FLAG) != 0U) {
        JfgTransformerAttachment *attach = extra_def->attach_1C;

        if (attach != NULL) {
            if (attach->gfx_buf_34 != NULL) {
                /* TODO: binary passes attach->gfx_buf_34 in $a0; game_api.h types mmFree(void). */
                mmFree();
            }
            if (attach->model_b_68 != NULL) {
                modFreeModel(jfgTransformerBytePtrFromModelInst(attach->model_b_68));
                attach->model_b_68 = NULL;
            }
            if (model_id_a != model_id_b) {
                JfgTransformerModelInst *model_b = modLoadModel(model_id_b, 1);

                attach->model_60 = model_a;
                attach->model_b_68 = model_b;
                attach->model_64 = model_b;
                makeModelGfx(
                    &attach->gfx_buf_34,
                    model_b->model_header,
                    JFG_XFORM_GFX_ALLOC_SIZE,
                    JFG_XFORM_GFX_MODE,
                    0,
                    JFG_XFORM_GFX_ALPHA,
                    1
                );
            } else {
                attach->model_60 = model_a;
                attach->model_64 = model_a;
                makeModelGfx(
                    &attach->gfx_buf_34,
                    model_a_header,
                    JFG_XFORM_GFX_ALLOC_SIZE,
                    JFG_XFORM_GFX_MODE,
                    0,
                    JFG_XFORM_GFX_ALPHA,
                    1
                );
            }
        }
    }
}

void menuCamFocusInit(OpaquePtr obj_raw, s32 unused) {
    JfgMenuCamFocusObj *obj = obj_raw;

    (void)unused;
    obj->state->focus_obj = NULL;
}

void menuCamFocusControl(OpaquePtr obj_raw, s32 unused) {
    JfgMenuCamFocusObj *obj = obj_raw;
    JfgMenuCamFocusState *state = obj->state;
    JfgMenuCamFocusParams *params = obj->params;
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list;
    f32 best_dist_sq;
    s32 idx;

    (void)unused;

    if (state->focus_obj != NULL) {
        return;
    }

    best_dist_sq = gMod135_menucamfacingtvcleanup_data_4;
    obj_list = objGetObjList(&start_idx, &end_idx);

    for (idx = start_idx; idx < end_idx; idx++) {
        JfgMenuCamCandidateObj *cand = jfgMenuCamCandidateFromBytePtr(obj_list[idx]);

        if (cand->def->kind_1B == JFG_MENU_CAM_TARGET_KIND) {
            f32 dx = obj->pos.x - cand->pos.x;
            f32 dy = obj->pos.y - cand->pos.y;
            f32 dz = obj->pos.z - cand->pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
            f32 limit_sq = ((idx == start_idx) && (((end_idx - start_idx) & 1) != 0))
                ? gMod135_menucamfacingtvcleanup_data_5
                : best_dist_sq;

            if (dist_sq < limit_sq) {
                state->focus_obj = cand;
                best_dist_sq = dist_sq;
            }
        }
    }

    if (state->focus_obj != NULL) {
        JfgMenuCamAnimPath *anim_path = animseqWhichPathHasObject(jfgMenuCamObjToS32(state->focus_obj));

        state->anim_path = anim_path;
        objAnimSetMove(state->focus_obj, (s8)params->anim_id_0C, 0.0f);
        anim_path->speed_0C = (f32)params->anim_speed_0D / 255.0f;
    }
}

void menuCamInit(OpaquePtr obj_raw, s32 unused) {
    JfgMenuCamObj *obj = obj_raw;
    JfgMenuCamState *state = obj->state;

    (void)unused;
    state->state_4A = 0;
    state->active_flag_50 = 0;
    state->timer_54 = JFG_MENU_CAM_INIT_TIMER;
    state->timer_f_28 = 0.0f;
}
