/* Jet Force Gemini modules/objects module (mod_objects_16_helpers): proximity mine rendering, timed/multi-part targets, night-vision pads, and region emitters. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b10.h"

void mineDraw(BytePtr *dl_cursor, s32 mtx_cursor_raw, OpaquePtr obj_raw) {
    JfgB10Object *obj = obj_raw;
    JfgB10MineState *state = obj->state;
    s32 *mtx_cursor = jfgB10WordAsS32Ptr(mtx_cursor_raw);
    JfgB10Camera *cam;
    JfgB10MinePartSlot *ring_slot;
    JfgB10MineModel *ring_model;
    JfgB10Transform ring_xf;
    f32 fade_norm;
    s32 alpha_fade;
    s32 alpha;
    u32 env_rgb;
    s32 pass;

    runlinkSetDestructTimer(gMod112_minepushmtx_data_1, JFG_MINE_DESTRUCT_TYPE, JFG_MINE_DESTRUCT_TIMER);

    if ((state->type_00 != 0U) || ((s32)state->timer_05 >= JFG_MINE_TIMER_LIMIT)) {
        return;
    }

    cam = camGetPtr();
    ring_slot = obj->part_slots[1];
    if (ring_slot == NULL) {
        return;
    }

    ring_model = ring_slot->model;
    memset(&ring_xf, 0, sizeof(ring_xf));
    fade_norm = 1.0f - ((f32)state->timer_05 / JFG_MINE_TIMER_DIVISOR);
    ring_xf.scale = (1.0f - (fade_norm * fade_norm)) * (JFG_MINE_RING_SCALE_NUM / (f32)ring_slot->scale_ref_8C);
    ring_xf.pos = obj->pos;

    alpha_fade = JFG_MINE_TIMER_LIMIT - (s32)state->timer_05;
    if (alpha_fade > JFG_MINE_ALPHA_CAP) {
        alpha_fade = JFG_MINE_ALPHA_CAP;
    }
    alpha = (obj->ext_88.mine.alpha_8C * alpha_fade) >> 8;

    jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_SETPRIMCOLOR, 0xFFFFFFFFU);
    env_rgb = ((state->mode_01 != JFG_MINE_MODE_ALT_A) && (state->mode_01 != JFG_MINE_MODE_ALT_B))
        ? 0x00FF0000U
        : 0xFF000000U;
    jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_SETENVCOLOR, env_rgb | ((u32)alpha & 0xFFU));

    for (pass = 0; pass < 2; pass++) {
        ring_xf.rot_x = (s16)(JFG_MINE_RING_PITCH_OFFSET - (s32)cam->rot_x);
        ring_xf.rot_y = (pass == 0) ? 0 : JFG_MINE_RING_ORTHO_YAW;
        ring_xf.rot_z = 0;
        camPushModelMtx(dl_cursor, mtx_cursor, jfgB10TransformWord(&ring_xf), 1.0f, 0.0f);
        jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_MODELDL, ring_slot->vtx_addr_04 + JFG_B10_KSEG0_WRAP_BASE);
        jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_TEXTURE_NULL, jfgB10NullTexAddrU32());
        jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_DL, ring_model->dl_addr_78 + JFG_B10_KSEG0_WRAP_BASE);
        texDPInit(dl_cursor);
    }

    jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_MODELDL, 0U);
    camRestoreModelMtx(dl_cursor);
    texDPInit(dl_cursor);
    jfgB10EmitGfxCmd(dl_cursor, JFG_B10_GFX_CMD_SETENVCOLOR, 0xFFFFFFFFU);
}

void minePushMtx(OpaquePtr obj_raw) {
    JfgB10Object *obj = obj_raw;
    JfgB10MineState *state = obj->state;

    /* TODO: binary passes dl_cursor ($a0) and mtx_cursor ($a1) through to camPushFloatModelMtx; game_api.h omits args 0 and 1. */
    camPushFloatModelMtx(NULL, NULL, jfgB10MtxWords(&state->mtx_48));
}

void multitargetInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB10Object *obj = obj_raw;
    const JfgB10TargetSetup *setup = setup_raw;
    JfgB10TargetState *state = obj->state;

    obj->rot_x = (s16)((s32)setup->rot_x_0E << 8);
    obj->rot_z = (s16)((s32)setup->rot_zy_0F << 8);

    state->delay_ticks = (s16)(((s32)setup->delay_pct_0A * 60) / 100);
    state->open_progress = 0;
    state->active_ticks = (s16)(((s32)setup->active_pct_0C * 60) / 100);
    state->health = (s16)((s32)setup->health_10 << 8);

    obj->ext_88.score_88 = (s32)setup->score_11 * 10;
    obj->hitbox->health_06 = state->health;
}

void multitargetControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB10Object *obj = obj_raw;
    JfgB10TargetState *state = obj->state;
    JfgB10Hitbox *hitbox = obj->hitbox;
    s16 delay;
    s16 active;

    if (state->delay_ticks != 0) {
        hitbox->health_06 = state->health;
    }

    if (hitbox->health_06 <= 0) {
        obj->flags_06 = (s16)(obj->flags_06 | JFG_B10_OBJ_FLAG_HIDDEN);
        return;
    }

    delay = state->delay_ticks;
    if (delta_frames < (s32)delay) {
        state->delay_ticks = (s16)((s32)delay - delta_frames);
        obj->flags_06 = (s16)(obj->flags_06 | JFG_B10_OBJ_FLAG_HIDDEN);
    } else if (delay > 0) {
        delta_frames -= (s32)delay;
        state->delay_ticks = 0;
    }

    if (state->delay_ticks == 0) {
        active = state->active_ticks;
        if (delta_frames < (s32)active) {
            state->active_ticks = (s16)((s32)active - delta_frames);
            obj->flags_06 = (s16)((u16)obj->flags_06 & (u16)~JFG_B10_OBJ_FLAG_HIDDEN);
            return;
        }
        state->active_ticks = 0;
        obj->flags_06 = (s16)(obj->flags_06 | JFG_B10_OBJ_FLAG_HIDDEN);
    }
}

void multiptargetInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 unused_arg) {
    JfgB10Object *obj = obj_raw;
    const JfgB10TargetSetup *setup = setup_raw;
    JfgB10TargetState *state = obj->state;
    JfgB10Hitbox *hitbox = obj->hitbox;

    (void)unused_arg;

    obj->rot_x = (s16)((s32)setup->rot_x_0E << 8);
    obj->rot_z = JFG_B10_MULTIPTARGET_PITCH_BASE;
    obj->rot_y = (s16)((s32)setup->rot_zy_0F << 8);
    obj->scale = ((f32)setup->scale_12 * obj->def->base_scale) * gMod114_multitargetinit_data_1;

    state->delay_ticks = (s16)(((s32)setup->delay_pct_0A * 60) / 100);
    state->open_progress = 0;
    state->active_ticks = (s16)(((s32)setup->active_pct_0C * 60) / 100);
    state->health = (s16)((s32)setup->health_10 << 8);

    obj->ext_88.score_88 = (s32)setup->score_11 * 10;

    hitInitObjectHit(
        jfgB10ObjAsF32(obj),
        state->health,
        0,
        8,
        0,
        0,
        0,
        20.0f,
        20.0f,
        -1.0f,
        1.0f,
        JFG_B10_HIT_DEFAULT_FLAGS
    );

    hitbox->flags_0A = (u16)(hitbox->flags_0A & (u16)~JFG_B10_HIT_FLAG_ACTIVE);
}

void multiptargetControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB10Object *obj = obj_raw;
    JfgB10TargetState *state = obj->state;
    JfgB10Hitbox *hitbox = obj->hitbox;
    s16 health;

    if (state->delay_ticks != 0) {
        hitbox->health_06 = state->health;
        health = hitbox->health_06;
    } else {
        health = hitbox->health_06;
        if (health > 0) {
            hitbox->health_06 = (s16)(health - obj->damage_source->damage_130);
            health = hitbox->health_06;
            if (health <= 0) {
                amSndPlay(JFG_B10_MULTIPTARGET_DESTROY_SFX, NULL);
                health = hitbox->health_06;
            }
        }
    }

    if (health <= 0) {
        if (state->open_progress > 0) {
            state->open_progress = (s16)((s32)state->open_progress - (delta_frames << 5));
            if (state->open_progress < 0) {
                state->open_progress = 0;
            }
            obj->rot_z = (s16)(((s32)state->open_progress << 6) + JFG_B10_MULTIPTARGET_PITCH_BASE);
        } else {
            obj->flags_06 = (s16)(obj->flags_06 | JFG_B10_OBJ_FLAG_HIDDEN);
        }
        hitbox->flags_0A = (u16)(hitbox->flags_0A & (u16)~JFG_B10_HIT_FLAG_ACTIVE);
        return;
    }

    if (delta_frames < (s32)state->delay_ticks) {
        state->delay_ticks = (s16)((s32)state->delay_ticks - delta_frames);
        obj->flags_06 = (s16)(obj->flags_06 | JFG_B10_OBJ_FLAG_HIDDEN);
    } else if (state->delay_ticks > 0) {
        delta_frames -= (s32)state->delay_ticks;
        state->delay_ticks = 0;
    }

    if (state->delay_ticks == 0) {
        s16 active = state->active_ticks;

        if (delta_frames < (s32)active) {
            if (state->open_progress < JFG_B10_TARGET_OPEN_MAX) {
                state->open_progress = (s16)((s32)state->open_progress + (delta_frames * 0x10));
                if (state->open_progress > JFG_B10_TARGET_OPEN_MAX) {
                    state->open_progress = JFG_B10_TARGET_OPEN_MAX;
                }
                obj->rot_z = (s16)(((s32)state->open_progress << 6) + JFG_B10_MULTIPTARGET_PITCH_BASE);
            } else {
                state->active_ticks = (s16)((s32)active - delta_frames);
            }
            obj->flags_06 = (s16)((u16)obj->flags_06 & (u16)~JFG_B10_OBJ_FLAG_HIDDEN);
            hitbox->flags_0A = (u16)(hitbox->flags_0A | JFG_B10_HIT_FLAG_ACTIVE);
        } else if (state->open_progress > 0) {
            state->open_progress = (s16)((s32)state->open_progress - (delta_frames * 0x10));
            if (state->open_progress < 0) {
                state->open_progress = 0;
            }
            obj->rot_z = (s16)(((s32)state->open_progress << 6) + JFG_B10_MULTIPTARGET_PITCH_BASE);
        } else {
            state->active_ticks = 0;
            obj->flags_06 = (s16)(obj->flags_06 | JFG_B10_OBJ_FLAG_HIDDEN);
            hitbox->flags_0A = (u16)(hitbox->flags_0A & (u16)~JFG_B10_HIT_FLAG_ACTIVE);
        }
    }
}

void nightvisionpadInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB10Object *obj = obj_raw;
    const JfgB10NvPadSetup *setup = setup_raw;
    JfgB10NvPadState *state = obj->state;
    f32 radius = (f32)setup->radius_0A;

    state->radius_sq = radius * radius;
    state->min_y = obj->pos.y + (f32)setup->min_y_off_0C;
    state->max_y = obj->pos.y + (f32)setup->max_y_off_0D;
    state->on_cutcam_id = setup->on_cutcam_0E;
    state->mode = JFG_NVPAD_MODE_IDLE;
    state->timer = 0;
    state->off_cutcam_id = setup->off_cutcam_0F;

    hitInitObjectHit(
        jfgB10ObjAsF32(obj),
        -1,
        0,
        8,
        0,
        0,
        0,
        32.0f,
        32.0f,
        -1.0f,
        1.0f,
        1U
    );
}

void nightvisionpadControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB10Object *obj = obj_raw;
    JfgB10Object *player = jfgB10PlayerFromWord(objGetPlayerNo(0));
    JfgB10PlayerState *player_state;
    JfgB10NvPadState *state;
    s32 nv_active;

    if (player == NULL) {
        return;
    }

    player_state = player->state;
    state = obj->state;
    nv_active = fxNightVision();

    trackFade = (s16)((nv_active * 6) + 0x40);
    if (trackFade >= (JFG_NVPAD_TRACK_FADE_MAX + 1)) {
        trackFade = JFG_NVPAD_TRACK_FADE_MAX;
    }
    trackFadeEnd = trackFade;

    switch (state->mode) {
    case JFG_NVPAD_MODE_IDLE:
        if ((joyGetPressed(0) & JFG_NVPAD_BTN_ACTIVATE) != 0U) {
            /* TODO: binary passes (player_state->player_idx, player_state->character_id, 0x16); game_api.h omits first two args. */
            if (mainPlayerHas(JFG_NVPAD_ITEM_NIGHT_VISION) != 0) {
                f32 dx = player->pos.x - obj->pos.x;
                f32 dz = player->pos.z - obj->pos.z;
                f32 py = player->pos.y;

                if ((((dx * dx) + (dz * dz)) < state->radius_sq) && (state->min_y < py) && (py < state->max_y)) {
                    u8 cutcam_id = (nv_active != 0) ? state->on_cutcam_id : state->off_cutcam_id;

                    state->mode = (nv_active != 0) ? JFG_NVPAD_MODE_DISABLE : JFG_NVPAD_MODE_ENABLE;
                    state->timer = JFG_NVPAD_TRANSITION_TICKS;
                    cutcameraActivate((s32)cutcam_id);
                    blastdoorStatus((s32)cutcam_id, 0);
                }
            }
        }
        break;

    case JFG_NVPAD_MODE_ENABLE:
        if (player_state->cutcamera_obj == NULL) {
            state->mode = JFG_NVPAD_MODE_WAIT_CAM;
            cutcameraActivate((s32)state->on_cutcam_id);
            if (player_state->cutcamera_obj != NULL) {
                cutcameraUpdate(camGetListPtr(), player_state->cutcamera_obj, delta_frames);
            }
            blastdoorStatus((s32)state->on_cutcam_id, 1);
            fxInitNightVision(0);
            amSndPlay(JFG_NVPAD_SFX_TOGGLE, NULL);
        }
        break;

    case JFG_NVPAD_MODE_DISABLE:
        if (player_state->cutcamera_obj == NULL) {
            state->mode = JFG_NVPAD_MODE_WAIT_CAM;
            cutcameraActivate((s32)state->off_cutcam_id);
            if (player_state->cutcamera_obj != NULL) {
                cutcameraUpdate(camGetListPtr(), player_state->cutcamera_obj, delta_frames);
            }
            blastdoorStatus((s32)state->off_cutcam_id, 1);
            fxFreeNightVision(0);
            amSndPlay(JFG_NVPAD_SFX_TOGGLE, NULL);
        }
        break;

    case JFG_NVPAD_MODE_WAIT_CAM:
        if (player_state->cutcamera_obj == NULL) {
            state->mode = JFG_NVPAD_MODE_IDLE;
        }
        break;
    }
}

s32 regionidinit_step_1(OpaquePtr obj_raw) {
    JfgB10Object *obj = obj_raw;
    const JfgB10RegionSetup *setup = obj->setup;
    JfgB10RegionState *state;
    JfgB10RegionChildSetup child_setup;
    JfgB10RegionChildObject *child_obj;

    if (setup == NULL) {
        return 0;
    }

    state = obj->state;
    memset(&child_setup, 0, sizeof(child_setup));
    child_setup.type_id = JFG_REGION_OBJ_TYPE_CHILD;
    child_setup.pos_x = (s16)(s32)obj->pos.x;
    child_setup.pos_y = (s16)(s32)obj->pos.y;
    child_setup.pos_z = (s16)(s32)obj->pos.z;
    child_setup.param_0A = (s16)setup->child_14;
    child_setup.param_0C = (s16)setup->child_15;
    child_setup.param_0E = 0;
    child_setup.param_10 = 0;
    child_setup.param_12 = (s16)setup->child_17;
    child_setup.param_14 = 0x0AU;
    child_setup.param_15 = 0x32U;
    child_setup.color_r = state->color_r;
    child_setup.color_g = state->color_g;
    child_setup.color_b = state->color_b;
    child_setup.param_19 = 0x80U;
    child_setup.param_1A = (s16)setup->child_16;
    child_setup.param_1C = 0x64U;
    child_setup.param_1D = 0x64U;
    child_setup.param_1E = 6U;
    child_setup.param_1F = 0U;
    child_setup.rot_y = (s16)((s32)obj->rot_y + 0x4000);
    child_setup.rot_x = obj->rot_x;

    child_obj = jfgB10RegionChildFromWords(objSetupObject(&child_setup.type_id, 1));
    state->child_obj = child_obj;
    if (child_obj != NULL) {
        child_obj->setup = NULL;
    }

    return 0;
}

void regionidInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB10Object *obj = obj_raw;
    const JfgB10RegionSetup *setup = setup_raw;
    JfgB10RegionState *state = obj->state;
    const JfgB10RegionColor *palette = jfgB10RegionColors();
    const JfgB10RegionColor *color = &palette[setup->color_idx_0A & 3U];
    s32 min_speed = (s32)setup->particle_size_13;
    s32 max_speed = min_speed * 2;
    f32 radius_unit = gMod117_regionidinit_data_2;
    f32 hit_radius;
    s32 i;

    obj->rot_x = (s16)((s32)setup->rot_x_0E << 8);
    obj->rot_y = (s16)((s32)setup->rot_y_0F << 8);

    state->max_spread = (s16)((s32)setup->max_spread_0B * 10);
    state->y_scale = (s16)((s32)setup->y_scale_0C * 10);
    state->min_spread = (s16)((s32)setup->min_spread_0D * 10);
    state->region_width_06 = (s16)((s32)setup->width_units_10 << 5);
    state->region_height_08 = (s16)((s32)setup->height_units_11 << 5);
    state->hit_radius_0A = (s16)((s32)setup->hit_radius_12 * 16);
    state->color_r = color->r;
    state->color_g = color->g;
    state->color_b = color->b;
    state->intensity = 0U;

    for (i = 0; i < JFG_REGION_PARTICLE_COUNT; i++) {
        JfgB10RegionParticle *particle = &state->particles[i];

        particle->angle_00 = (s16)mathRnd(0, 0x10000);
        particle->phase_02 = (s16)mathRnd(0, 0x10000);
        particle->speed_04 = (s16)mathRnd(min_speed, max_speed);
        particle->phase_step_06 = (s16)mathRnd(0xB6, 0x16C);
        particle->radius_mul_08 = (f32)mathRnd(0x4B, 0x64) * radius_unit;
        particle->sprite_phase_0C = (s8)mathRnd(-0x80, 0x7F);
        particle->sprite_phase_step_0D = (s8)mathRnd(4, 0xC);
        particle->rot_phase_0E = (s8)mathRnd(-0x80, 0x7F);
        particle->rot_phase_step_0F = (s8)mathRnd(1, 8);
    }

    if ((obj->light_slot != NULL) && (*obj->light_slot != NULL)) {
        changeLightColour(*obj->light_slot, (s8)state->color_r, (s8)state->color_g, (s8)state->color_b);
    }

    hit_radius = obj->scale * JFG_REGION_HIT_RADIUS_SCALE;
    hitInitObjectHit(
        jfgB10ObjAsF32(obj),
        -1,
        0,
        8,
        0,
        0,
        0,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        1U
    );
}
