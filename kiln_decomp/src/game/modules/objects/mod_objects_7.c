/* Lupus frozen/swim handler, tree/firefly object behaviors, day-night cycle, and track init. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b31.h"

void dogcontrol_step_20(OpaquePtr obj_raw, OpaquePtr ctrl_raw, s32 unused_2, s32 unused_3, f32 dt_frames) {
    JfgDogB31ActorObj *obj = jfgDogB31AsActorObj(obj_raw);
    JfgDogB31CtrlState *ctrl = jfgDogB31AsCtrlState(ctrl_raw);
    s32 dt_int = (s32)dt_frames;
    f32 damp;
    f32 speed_eps;

    (void)unused_2;
    (void)unused_3;

    if (numberOfPlayers == 1U) {
        mainPauseDisable(0x0A);
    }

    obj->hitbox->hp_06 = 0;

    damp = Powerf(gMod017_dogcontrol_data_81, dt_int);
    speed_eps = gMod017_dogcontrol_data_82;

    ctrl->move_speed_04 *= damp;
    if ((speed_eps < ctrl->move_speed_04) && (ctrl->move_speed_04 < gMod017_dogcontrol_data_83)) {
        ctrl->move_speed_04 = 0.0f;
    }

    ctrl->side_speed_10 *= damp;
    if ((speed_eps < ctrl->side_speed_10) && (ctrl->side_speed_10 < gMod017_dogcontrol_data_84)) {
        ctrl->side_speed_10 = 0.0f;
    }

    ctrl->status_540.bytes.aim_flash_541 =
        (u8)(ctrl->status_540.bytes.aim_flash_541 & JFG_DOG_SWIM_FLASH_CLEAR_MASK);

    if (ctrl->in_water_02 == 0U) {
        ctrl->hover_thrust_594 *= damp;
    } else {
        ctrl->hover_thrust_594 = JFG_DOG_SWIM_HOVER_THRUST;
        obj->vel_y *= Powerf(gMod017_dogcontrol_data_85, dt_int);

        if (ctrl->water_bubble_timer_18A < JFG_DOG_BUBBLE_TIMER_MAX) {
            ctrl->water_bubble_timer_18A = (u8)(ctrl->water_bubble_timer_18A + 1U);
        }

        if (dt_int >= (s32)ctrl->water_bubble_delay_18B) {
            JfgDogB31AnimInst *anim_inst = obj->subobj_list[(s32)obj->subobj_idx_3A];
            s32 pt_idx = mathRnd(0, (s32)anim_inst->def->bubble_point_count_2F - 1);
            const Vec3f *bubble_pt = &anim_inst->bubble_points_70[pt_idx];

            if (bubble_pt->y < ctrl->water_level_5C) {
                JfgDogB31BubbleSetup bubble_setup;
                JfgDogB31SpawnedObj *spawned;

                bubble_setup.type_id = JFG_DOG_BUBBLE_OBJ_TYPE;
                bubble_setup.sub_mode = JFG_DOG_BUBBLE_SUB_MODE;
                bubble_setup.sub_flag = 0;
                bubble_setup.pos_x = (s16)(s32)bubble_pt->x;
                bubble_setup.pos_y = (s16)(s32)bubble_pt->y;
                bubble_setup.pos_z = (s16)(s32)bubble_pt->z;
                bubble_setup.rot_y = (s16)mathRnd(JFG_DOG_BUBBLE_YAW_MIN, JFG_DOG_BUBBLE_YAW_MAX);
                bubble_setup.scale = (f32)mathRnd(0, JFG_DOG_BUBBLE_SCALE_RND_MAX) * gMod017_dogcontrol_data_86;
                bubble_setup.water_y = ctrl->water_level_5C;

                spawned = jfgDogB31AsSpawnedObj(objSetupObject(&bubble_setup.type_id, 1));
                if (spawned != NULL) {
                    spawned->owner_3C = 0;
                }
            }
            ctrl->water_bubble_delay_18B = (s8)((s32)ctrl->water_bubble_timer_18A >> 2);
        } else {
            ctrl->water_bubble_delay_18B = (s8)(ctrl->water_bubble_delay_18B - dt_int);
        }
    }

    ctrl->flag_19C = 0;
    if (obj->anim_frame_28 == 1.0f) {
        controlFrozen(obj_raw, ctrl_raw);
    }
}

void treeInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgPropB31Obj *obj = jfgPropB31AsObj(obj_raw);
    const JfgPropB31Setup *setup = jfgPropB31AsSetup(setup_raw);
    const JfgPropB31Def *def = obj->def_40;
    JfgPropB31Shadow *shadow = obj->shadow_50;
    f32 raw_scale;
    f32 scale_factor;

    obj->flags_06 = (s16)(obj->flags_06 | JFG_PROP_FLAG_HITBOX_ACTIVE);

    raw_scale = (f32)setup->scale_0B;
    if (raw_scale < JFG_TREE_SCALE_MIN) {
        raw_scale = JFG_TREE_SCALE_MIN;
    }
    scale_factor = raw_scale / JFG_TREE_SCALE_DIVISOR;

    obj->scale = def->base_scale_00 * scale_factor;
    if (shadow != NULL) {
        shadow->radius_00 = def->shadow_scale_54 * scale_factor;
    }

    obj->model_variant_3A = setup->variant_0A;
    obj->rot_x = (s16)((u32)setup->yaw_0C << 10);

    if (setup->has_hitbox_0D != 0U) {
        hitInitObjectHit(
            obj_raw,
            -1,
            2,
            1,
            0,
            0,
            0,
            JFG_TREE_HIT_RADIUS,
            JFG_TREE_HIT_HEIGHT,
            JFG_TREE_HIT_MASS,
            JFG_TREE_HIT_IMPULSE,
            JFG_TREE_HIT_FLAGS
        );
    }

    if ((s8)obj->model_variant_3A >= def->variant_count_1F) {
        obj->model_variant_3A = 0U;
    }

    obj->state_88 = 0;
    obj->aux_8C.state_8C = 0;
}

void treeControl(OpaquePtr obj_raw, s32 dt_frames) {
    JfgPropB31Obj *obj = jfgPropB31AsObj(obj_raw);
    const JfgB31Hitbox *hitbox = obj->hitbox_4C;

    if (hitbox == NULL) {
        return;
    }

    if (obj->aux_8C.shake.shake_timer_8C > 0) {
        obj->aux_8C.shake.shake_timer_8C = (s16)(obj->aux_8C.shake.shake_timer_8C - dt_frames);
    }

    if (((hitbox->flags_0A & JFG_TREE_SHAKE_HIT_MASK) != 0U) && (obj->aux_8C.shake.shake_timer_8C <= 0)) {
        s8 trigger_count = obj->def_40->trigger_count_22;
        s32 bit_idx;

        jfgObjB31PlaySndXYZ(0U, obj->pos, 4U, NULL);
        obj->aux_8C.shake.shake_vel_8E = JFG_TREE_SHAKE_VEL_INIT;
        obj->aux_8C.shake.shake_timer_8C = JFG_TREE_SHAKE_COOLDOWN;
        obj->state_88 = hitbox->attacker_3C;

        bit_idx = (trigger_count < 2) ? 0 : mathRnd(0, (s32)trigger_count - 1);
        obj->runtime_flags = 1 << bit_idx;
        partUpdateTriggers(obj_raw, 2);
    } else if (obj->aux_8C.shake.shake_timer_8C <= 0) {
        obj->state_88 = 0;
    }

    obj->rot_z = obj->aux_8C.shake.shake_vel_8E;
    obj->aux_8C.shake.shake_vel_8E = (s16)((obj->aux_8C.shake.shake_vel_8E * JFG_TREE_SHAKE_DAMP_NUM) >> 8);
}

void fireflyInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgPropB31Obj *obj = jfgPropB31AsObj(obj_raw);
    const JfgPropB31Setup *setup = jfgPropB31AsSetup(setup_raw);
    f32 min_scale = gMod020_treeinit_data_1;
    s32 *snd_handle = obj->snd_handle_68;

    obj->scale = obj->def_40->base_scale_00 * (f32)setup->scale_0B * JFG_FIREFLY_SCALE_INV;
    if (obj->scale < min_scale) {
        obj->scale = min_scale;
    }

    obj->state_88 = 0;
    obj->aux_8C.state_8C = 0;

    if (obj->model_id_4A == JFG_FIREFLY_SPECIAL_ID) {
        obj->state_88 = JFG_FIREFLY_LIFETIME_INIT;
        obj->flags_06 = (s16)(obj->flags_06 | JFG_PROP_FLAG_FIREFLY_GLOW);
    }

    if (setup->type_id_00 == JFG_FIREFLY_SPECIAL_ID) {
        jfgObjB31PlaySndXYZ(JFG_FIREFLY_SFX_ID, obj->pos, 1U, snd_handle);
        return;
    }

    *snd_handle = 0;
}

void fireflyControl(OpaquePtr obj_raw, s32 dt_frames) {
    JfgPropB31Obj *obj = jfgPropB31AsObj(obj_raw);
    s32 hit_players[8];
    s32 timer = obj->state_88;

    if ((timer >= JFG_FIREFLY_LIFETIME_ACTIVE_MIN) && (obj->aux_8C.state_8C == 0)) {
        timer = JFG_FIREFLY_LIFETIME_CAP;
        obj->state_88 = JFG_FIREFLY_LIFETIME_CAP;
    }

    if (((timer == 0) || (timer >= JFG_FIREFLY_LIFETIME_ACTIVE_MIN)) &&
        (hitPlayer(obj->pos.x, obj->pos.y, obj->pos.z, JFG_FIREFLY_HIT_RADIUS, 0, jfgB31PtrToWord(hit_players)) != 0)) {
        obj->runtime_flags = 1;
    } else {
        obj->runtime_flags = 0;
    }

    partUpdateTriggers(obj_raw, dt_frames);

    if (obj->state_88 != 0) {
        obj->state_88 -= dt_frames;
        if (obj->state_88 <= 0) {
            objFreeObject(obj_raw);
        }
    }
}

void dayInit(f32 initial_hour, s32 ticks_per_half_hour) {
    JfgDayB31LightDesc light_desc;
    JfgLevelB31State *cur_level;
    s32 keyframe_idx;

    gMod023_daygetfog_bss_3 = ticks_per_half_hour * 2;
    keyframe_idx = (s32)initial_hour >> 1;
    gMod023_daygetfog_bss_1 = keyframe_idx;
    gMod023_daygetfog_bss_2 = (s32)((initial_hour - (f32)(keyframe_idx * 2)) * (f32)ticks_per_half_hour);

    memset(&light_desc, 0, sizeof(light_desc));
    light_desc.type = 0U;
    light_desc.flags = 3U;
    light_desc.id = 0x41U;
    light_desc.joint_idx = -1;
    light_desc.radius = 0x64;
    light_desc.cylinder_height = 0x64;
    light_desc.intensity = 0xFFU;
    light_desc.colour_cycle_id = -1;

    gMod023_daygetfog_data_2 = addObjectLight(0, &light_desc);
    cur_level = jfgDayB31GetLevel();
    gMod023_daygetfog_bss_12 = (s32)cur_level->sky_col_a_DC;
    gMod023_daygetfog_bss_13 = (s32)cur_level->sky_col_b_DE;
    gMod023_daygetfog_data_3 = 0;

    dayUpdate(0);
}

void _AutoExit00023(void) {
    if (gMod023_daygetfog_data_2 != NULL) {
        killLight(gMod023_daygetfog_data_2);
        gMod023_daygetfog_data_2 = NULL;
    }
}

void dayUpdate(s32 dt_ticks) {
    s32 stop_at_noon = gMod023_daygetfog_data_3;
    s32 keyframe_idx;
    s32 prev_keyframe_idx = 0;
    s32 tick_timer;
    s32 ticks_per_step;
    const JfgDayKeyframeB31 *keyframes;
    const JfgDayKeyframeB31 *cur_frame;
    const JfgDayKeyframeB31 *next_frame;
    s32 t_fixed;
    JfgDayB31LightObj *day_light;
    JfgLevelB31State *cur_level;
    s32 sky_col_a;
    s32 sky_col_b;
    s32 sky_col_a_next;

    if ((stop_at_noon != 0) && (gMod023_daygetfog_bss_1 == JFG_DAY_NOON_INDEX) && (gMod023_daygetfog_bss_2 == 0)) {
        return;
    }

    keyframe_idx = gMod023_daygetfog_bss_1;
    if (stop_at_noon != 0) {
        prev_keyframe_idx = keyframe_idx;
    }

    tick_timer = gMod023_daygetfog_bss_2 + dt_ticks;
    gMod023_daygetfog_bss_2 = tick_timer;
    ticks_per_step = gMod023_daygetfog_bss_3;

    while (tick_timer >= ticks_per_step) {
        keyframe_idx++;
        if (keyframe_idx >= JFG_DAY_KEYFRAME_COUNT) {
            keyframe_idx = 0;
        }
        gMod023_daygetfog_bss_1 = keyframe_idx;
        tick_timer -= ticks_per_step;
        gMod023_daygetfog_bss_2 = tick_timer;
    }

    if ((stop_at_noon != 0) && (prev_keyframe_idx < JFG_DAY_NOON_INDEX) && (keyframe_idx >= JFG_DAY_NOON_INDEX)) {
        keyframe_idx = JFG_DAY_NOON_INDEX;
        gMod023_daygetfog_bss_1 = JFG_DAY_NOON_INDEX;
        tick_timer = 0;
        gMod023_daygetfog_bss_2 = 0;
    }

    keyframes = jfgDayB31GetKeyframes();
    cur_frame = &keyframes[keyframe_idx];
    next_frame = &keyframes[(keyframe_idx < (JFG_DAY_KEYFRAME_COUNT - 1)) ? (keyframe_idx + 1) : 0];
    t_fixed = (tick_timer << 14) / ticks_per_step;

    gMod023_daygetfog_bss_4 = jfgDayB31LerpFixed14((s32)cur_frame->fade_r, (s32)next_frame->fade_r, t_fixed);
    gMod023_daygetfog_bss_5 = jfgDayB31LerpFixed14((s32)cur_frame->fade_g, (s32)next_frame->fade_g, t_fixed);
    gMod023_daygetfog_bss_6 = jfgDayB31LerpFixed14((s32)cur_frame->fade_b, (s32)next_frame->fade_b, t_fixed);
    gMod023_daygetfog_bss_7 = jfgDayB31LerpFixed14((s32)cur_frame->fog_r, (s32)next_frame->fog_r, t_fixed);
    gMod023_daygetfog_bss_8 = jfgDayB31LerpFixed14((s32)cur_frame->fog_g, (s32)next_frame->fog_g, t_fixed);
    gMod023_daygetfog_bss_9 = jfgDayB31LerpFixed14((s32)cur_frame->fog_b, (s32)next_frame->fog_b, t_fixed);
    gMod023_daygetfog_bss_10 = jfgDayB31LerpFixed14((s32)cur_frame->fog_near, (s32)next_frame->fog_near, t_fixed);
    gMod023_daygetfog_bss_11 = jfgDayB31LerpFixed14((s32)cur_frame->fog_far, (s32)next_frame->fog_far, t_fixed);

    day_light = jfgDayB31GetDayLight();
    if (day_light != NULL) {
        s32 light_r = jfgDayB31LerpFixed14((s32)cur_frame->light_r, (s32)next_frame->light_r, t_fixed) & 0xFF;
        s32 light_g = jfgDayB31LerpFixed14((s32)cur_frame->light_g, (s32)next_frame->light_g, t_fixed) & 0xFF;
        s32 light_b = jfgDayB31LerpFixed14((s32)cur_frame->light_b, (s32)next_frame->light_b, t_fixed) & 0xFF;
        s32 light_intensity = jfgDayB31LerpFixed14((s32)cur_frame->light_intensity, (s32)next_frame->light_intensity, t_fixed) & 0xFF;

        day_light->rot_y_5A = (s16)jfgDayB31LerpFixed14((s32)cur_frame->light_rot_y, (s32)next_frame->light_rot_y, t_fixed);
        day_light->rot_x_58 = (s16)jfgDayB31LerpFixed14((s32)cur_frame->light_rot_x, (s32)next_frame->light_rot_x, t_fixed);
        day_light->dirty_flags_02 = (u8)(day_light->dirty_flags_02 | JFG_DAY_LIGHT_DIRTY_ROT);

        changeLightColour(gMod023_daygetfog_data_2, (s8)light_r, (s8)light_g, (s8)light_b);
        changeLightIntensity(gMod023_daygetfog_data_2, light_intensity);
    }

    cur_level = jfgDayB31GetLevel();
    sky_col_a = jfgDayB31LerpFixed14((s32)cur_frame->sky_col_a, (s32)next_frame->sky_col_a, t_fixed);
    sky_col_a_next = sky_col_a + 1;
    sky_col_b = jfgDayB31LerpFixed14((s32)cur_frame->sky_col_b, (s32)next_frame->sky_col_b, t_fixed);

    gMod023_daygetfog_bss_13 = sky_col_b;
    cur_level->sky_col_b_DE = (u8)sky_col_b;
    cur_level->sky_dirty_DF = 1U;

    if (sky_col_a != gMod023_daygetfog_bss_12) {
        s32 start_idx = 0;
        s32 end_idx = 0;
        BytePtr *obj_list;
        s32 idx;

        gMod023_daygetfog_bss_12 = sky_col_a;
        cur_level->sky_col_a_DC = (u8)sky_col_a;
        cur_level->sky_col_a_next_DB = (u8)sky_col_a_next;

        obj_list = objGetObjList(&start_idx, &end_idx);
        for (idx = start_idx; idx < end_idx; idx++) {
            JfgDayB31Obj *entry = jfgDayB31AsObj(obj_list[idx]);
            JfgDayB31ObjLight *obj_light = entry->light_54;

            if ((obj_light != NULL) && (entry->def_40->no_day_light_1E == 0) && (entry->skip_day_light_A1 == 0U)) {
                lightSetObjectLight(&obj_light->cycle_10, sky_col_a, sky_col_a_next, 0, 0, 0);
            }
        }
    }
}

void dayStopAtNoon(void) {
    gMod023_daygetfog_data_3 = 1;
}

void dayGetFog(s16 *out_near, s16 *out_far, BytePtr out_r, BytePtr out_g, BytePtr out_b) {
    *out_near = (s16)gMod023_daygetfog_bss_10;
    *out_far = (s16)gMod023_daygetfog_bss_11;
    *out_r = (u8)gMod023_daygetfog_bss_7;
    *out_g = (u8)gMod023_daygetfog_bss_8;
    *out_b = (u8)gMod023_daygetfog_bss_9;
}

void dayGetTrackFade(s32 *out_r, s32 *out_g, s32 *out_b) {
    *out_r = gMod023_daygetfog_bss_4;
    *out_g = gMod023_daygetfog_bss_5;
    *out_b = gMod023_daygetfog_bss_6;
}

void trackInit(s32 track_id, s32 sky_id, s32 player_setup, s32 obj_list_b, s32 obj_list_a, s32 animseq_id) {
    const JfgLevelB31State *cur_level;
    s16 water_tex_id;

    generalBuffer = mmAlloc(JFG_TRACK_GENERAL_BUF_SIZE, JFG_TRACK_ALLOC_TAG);
    cur_level = jfgDayB31GetLevel();
    level = (u32)(uintptr_t)cur_level;

    nohitsflag = 0;
    if ((cur_level->hit_mode_6C == 1) || (cur_level->hit_mode_6C == 2)) {
        nohitsflag = 1;
    }

    trackinit_step_1(track_id);
    trackwaveanim = 0;
    camSetMode((s32)mainGetNumberOfCameras() - 1);
    objLoadObjList(obj_list_a, 0);
    objLoadObjList(obj_list_b, 1);
    animseqLoadLevelData(animseq_id);
    objSetupPlayers(player_setup);

    globflags = 0;
    shadowInitBuffers(
        jfgB31PtrToWord(track),
        trackwaveanim,
        JFG_TRACK_SHADOW_MAX_OBJS,
        JFG_TRACK_SHADOW_BUF_SIZE,
        JFG_TRACK_SHADOW_RESERVED
    );
    shadowGenerate(2, 0);
    shadowGenerate(1, 0);
    shadowChangeBuffer();
    shadowGenerate(2, 0);
    shadowGenerate(1, 0);
    shadowChangeBuffer();

    if (jfgTrackB31GetLevelGlobal()->model_flags_mode_68 == 0U) {
        modelSetModelFlags(0);
    }

    initSky((s16)sky_id);

    cur_level = jfgTrackB31GetLevelGlobal();
    if (cur_level->model_flags_mode_68 == 0U) {
        modelSetModelFlags(8);
    }

    skyframe = 0;
    skyflags = JFG_TRACK_SKY_FLAGS_INIT;

    water_tex_id = cur_level->water_tex_88;
    if (water_tex_id != -1) {
        watereffecttexture = texLoadTexture((s32)water_tex_id);
        watereffectframe = 0;
    }

    beamScrollFlag = 0U;
    if (cur_level->reflect_flag_F2 != 0) {
        realReflectSurfaces(track);
    }
}
