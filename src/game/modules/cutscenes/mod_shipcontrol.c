/* Ship flight/firing controls, animated ship thruster cones, and hoovertank initialization. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b02.h"

void shipcontrol_step_1(OpaquePtr state_raw, s32 dt) {
    JfgShipControlState *state = state_raw;
    s32 phase_step = dt * 0x10;
    s32 i;

    for (i = 0; i < JFG_SHIP_CONE_COUNT; i++) {
        JfgHudConeEffect *cone = state->cone_ptrs[i];

        if (cone != NULL) {
            u8 alpha = state->cone_alpha[i];
            s32 next_alpha;
            s16 base_len;
            s32 sin_val;
            s32 len_delta;
            s32 cone_len;
            u32 phase_angle;

            if (state->thrust_level != 0) {
                next_alpha = (s32)alpha + phase_step;
                if (next_alpha >= 0x100) {
                    next_alpha = JFG_SHIP_CONE_ALPHA_MAX;
                }
            } else {
                next_alpha = (s32)alpha - (dt * 8);
                if (next_alpha < JFG_SHIP_CONE_ALPHA_MIN) {
                    next_alpha = JFG_SHIP_CONE_ALPHA_MIN;
                }
            }

            state->cone_alpha[i] = (u8)next_alpha;
            state->cone_phase[i] = (s8)(state->cone_phase[i] + phase_step);

            base_len = cone->length;
            phase_angle = ((u32)(u8)state->cone_phase[i]) << 8;
            sin_val = mathSin(phase_angle);
            len_delta = (s32)(((s64)base_len * (s64)sin_val) >> 20);
            cone_len = ((base_len + len_delta) * next_alpha) >> 8;

            fxMakeConeTextureCoords(cone, (s16)phase_angle);
            fxMakeConeLength(cone, (s16)cone_len, (s32)state->cone_alpha[i]);
        }
    }
}

void shipcontrol_step_2(OpaquePtr obj_raw, OpaquePtr state_raw, s32 dt) {
    JfgShipControlObj *obj = obj_raw;
    JfgShipControlState *state = state_raw;
    const JfgShipWeaponConfig *weapon = &jfgShipWeaponTable()[state->weapon_idx];

    if (state->fire_cooldown > 0) {
        state->fire_cooldown = (s8)((s32)state->fire_cooldown - dt);
    }

    if (((controlDkeys & JFG_SHIP_FIRE_KEY_MASK) != 0) ||
        (((controlKeys & JFG_SHIP_FIRE_KEY_MASK) != 0) &&
         (state->fire_cooldown <= 0) &&
         (weapon->allow_auto_fire != 0U))) {
        JfgShipShotSetupDesc setup = {0};
        u32 shot_angle = (u32)((s32)obj->rot_x + JFG_SHIP_ANGLE_FLIP);

        setup.type_id = weapon->obj_type_id;
        setup.size_flags_lo = JFG_SHIP_SHOT_TYPE_FLAGS_LO;
        setup.size_flags_hi = 0;
        setup.pos_x = (s16)(s32)((Sinf(shot_angle) * JFG_SHIP_SHOT_SPAWN_OFFSET) + obj->pos.x);
        setup.pos_y = (s16)(s32)obj->pos.y;
        setup.pos_z = (s16)(s32)((Cosf((s32)shot_angle) * JFG_SHIP_SHOT_SPAWN_OFFSET) + obj->pos.z);
        setup.shot_flags_0A = weapon->proj_param_a;
        setup.shot_subtype_0B = (s8)weapon->proj_param_b;
        setup.rot_x = (s16)((s32)obj->rot_x + JFG_SHIP_ANGLE_FLIP);
        setup.rot_y = 0;
        setup.shot_flags_10 = 0;
        setup.shot_flags_11 = 0;
        setup.shooter_slot_13 = -1;
        setup.speed = state->forward_speed + weapon->speed_offset;
        setup.owner_obj = obj;

        objSetupObject(&setup.type_id, 1);
        amSndPlay(JFG_SHIP_FIRE_SFX_ID, NULL);
        state->fire_cooldown = (s8)weapon->cooldown_frames;
    }
}

void shipControl(OpaquePtr obj_raw, s32 dt) {
    JfgShipControlObj *obj = obj_raw;
    JfgShipControlState *state = obj->state;
    OpaquePtr level_raw;
    const JfgShipLevelHeader *level;
    f32 dt_f = (f32)dt;
    f32 target_boost;
    f32 target_speed;
    s16 dt_steps = (s16)dt;
    s16 turn_target;
    s16 bank_target;
    s16 pitch_val;
    u32 flipped_yaw;
    s16 i;

    controlReadJoypad((s32)state->player_idx);

    target_boost = ((controlKeys & JFG_SHIP_BOOST_KEY_MASK) != 0)
        ? JFG_SHIP_BOOST_SCALE_ACTIVE
        : JFG_SHIP_BOOST_SCALE_IDLE;

    for (i = 0; i < dt_steps; i++) {
        state->boost_scale += (target_boost - state->boost_scale) * gMod054_shipcontrol_data_2;
    }

    turn_target = (s16)((-controlXjoy * 0x10000) / 6300);
    for (i = 0; i < dt_steps; i++) {
        state->turn_rate = (s16)(state->turn_rate + (((s32)turn_target - (s32)state->turn_rate) >> 4));
    }
    if ((((s32)turn_target - (s32)state->turn_rate) >> 4) == 0) {
        state->turn_rate = turn_target;
    }
    obj->rot_x = (s16)((s32)obj->rot_x + (s32)((f32)state->turn_rate * dt_f * state->boost_scale));

    bank_target = (s16)((-controlXjoy * 0x1400) / 70);
    for (i = 0; i < dt_steps; i++) {
        state->bank_angle = (s16)(state->bank_angle + (((s32)bank_target - (s32)state->bank_angle) >> 4));
    }
    if ((((s32)bank_target - (s32)state->bank_angle) >> 4) == 0) {
        state->bank_angle = bank_target;
    }
    obj->rot_z = (s16)(s32)((f32)state->bank_angle * state->boost_scale);

    if (controlYjoy < -0x3F) {
        state->thrust_level = -0x7F;
    } else if (controlYjoy >= 0x40) {
        state->thrust_level = 0x7F;
    } else {
        state->thrust_level = (s8)(controlYjoy * 2);
    }

    target_speed = JFG_SHIP_BASE_SPEED;
    if (controlYjoy != 0) {
        target_speed += ((f32)controlYjoy * 7.0f) / 70.0f;
    }
    for (i = 0; i < dt_steps; i++) {
        state->forward_speed += (target_speed - state->forward_speed) * gMod054_shipcontrol_data_3;
    }

    flipped_yaw = (u32)((s32)obj->rot_x + JFG_SHIP_ANGLE_FLIP);
    obj->vel_x = Sinf(flipped_yaw) * -state->forward_speed;
    level_raw = levelGetLevel();
    level = level_raw;
    obj->vel_y = level->ship_vel_y;
    obj->vel_z = Cosf((s32)flipped_yaw) * -state->forward_speed;
    obj->pos.y = 0.0f;

    objMoveXYZ(obj, obj->vel_x * dt_f, obj->vel_y * dt_f, obj->vel_z * dt_f);
    shipcontrol_step_2(obj, state, dt);

    state->thruster_pitch = dAngle(
        state->thruster_pitch,
        (s16)(((s32)state->thrust_level << 7) - 0x4000),
        1.0f - Powerf(gMod054_shipcontrol_data_4, dt)
    );

    pitch_val = state->thruster_pitch;
    state->cam_param_240 = 6;
    state->cam_param_244 = 0x0C;
    state->cam_param_248 = 0x1000;
    state->cam_pitch_242 = pitch_val;
    state->cam_pitch_246 = pitch_val;

    shipcontrol_step_1(state, dt);
    camSetNo((s32)state->player_idx);
    cameraTopDown(obj, jfgShipOpaqueToWord(state), dt_f);
}

void animshipInit(OpaquePtr obj_raw, s32 unused_param) {
    JfgAnimShipObj *obj = obj_raw;
    const JfgAnimShipModelConeEntry *table_entry = jfgAnimShipConeTable();
    const JfgAnimShipConeCfg *configs = NULL;
    JfgAnimShipModel *model = obj->models[(s32)obj->model_idx]->model;
    s16 cone_count = 0;

    (void)unused_param;

    while ((table_entry->model_id >= 0) && (configs == NULL)) {
        if (obj->model_id == table_entry->model_id) {
            cone_count = table_entry->cone_count;
            configs = table_entry->configs;
        }
        table_entry++;
    }

    if ((configs != NULL) && (model != NULL) && (cone_count != 0)) {
        JfgAnimShipThruster *thruster = obj->thrusters;
        s32 i;

        for (i = 0; i < (s32)cone_count; i++, thruster++, configs++) {
            const JfgAnimShipAttachPoint *attach = &model->attach_pts[(s32)configs->attach_idx];
            const JfgHudConeVertex *vtx = &model->vertices[attach->vtx_idx];

            thruster->cone = fxAllocateCone(
                vtx->x,
                vtx->y,
                vtx->z,
                configs->rot_x,
                configs->rot_y,
                configs->radius,
                (f32)configs->length,
                (s32)configs->segments,
                (s32)configs->tex0_id,
                (s32)configs->tex1_id
            );
            thruster->phase = (u8)mathRnd(0, 0xFF);
            thruster->attach_idx = (u8)configs->attach_idx;
            thruster->bone_idx = (u8)attach->bone_idx;
        }
    }

    if (obj->obj_type == JFG_ANIMSHIP_HIT_OBJ_TYPE) {
        hitInitObjectHit(
            jfgShipObjAsF32Ptr(obj),
            -1,
            0,
            8,
            0,
            0,
            0,
            20.0f,
            20.0f,
            -1.0f,
            1.0f,
            0x11U
        );
    }
}

void animshipControl(OpaquePtr obj_raw, s32 dt) {
    JfgAnimShipObj *obj = obj_raw;
    JfgAnimShipThruster *thruster = obj->thrusters;
    s32 phase_step = dt * 0x10;
    s32 i;

    for (i = 0; i < JFG_ANIMSHIP_MAX_THRUSTERS; i++, thruster++) {
        JfgHudConeEffect *cone = thruster->cone;

        if (cone != NULL) {
            u8 timer = thruster->fade_timer;
            u8 duration = thruster->fade_duration;
            u8 phase;
            u32 phase_angle;
            s32 sin_val;
            s32 len_delta;
            s32 cone_len;

            if ((s32)timer < (s32)duration) {
                s32 next_timer = (s32)timer + dt;
                s32 clamped_timer = next_timer & 0xFF;

                thruster->fade_timer = (u8)next_timer;
                if (clamped_timer >= (s32)duration) {
                    thruster->fade_timer = duration;
                    clamped_timer = (s32)duration;
                }

                thruster->alpha = (u8)((s32)thruster->alpha_min
                    + ((((s32)thruster->alpha_max - (s32)thruster->alpha_min) * clamped_timer) / (s32)duration));
            }

            phase = (u8)((s32)thruster->phase + phase_step);
            thruster->phase = phase;
            phase_angle = ((u32)phase) << 8;

            sin_val = mathSin(phase_angle);
            len_delta = (s32)(((s64)cone->length * (s64)sin_val) >> 20);
            cone_len = (((s32)cone->length + len_delta) * (s32)thruster->alpha) >> 8;

            fxMakeConeTextureCoords(cone, (s16)phase_angle);
            fxMakeConeLength(cone, (s16)cone_len, (s32)thruster->alpha);
        }
    }

    animobjControl(jfgShipOpaqueToWord(obj), dt);
}

void animshipFree(OpaquePtr obj_raw) {
    JfgAnimShipObj *obj = obj_raw;
    JfgAnimShipThruster *thruster = obj->thrusters;
    s32 i;

    for (i = 0; i < JFG_ANIMSHIP_MAX_THRUSTERS; i++, thruster++) {
        if (thruster->cone != NULL) {
            fxFreeCone(jfgShipConeAsS32Ptr(thruster->cone));
        }
    }

    if (obj->sfx_handle != 0) {
        amSndStopXYZ(obj->sfx_handle);
    }
}

void animshipDrawThrusters(BytePtr *dl_cursor, s32 mtx_cursor_word, OpaquePtr obj_raw) {
    JfgAnimShipObj *obj = obj_raw;
    JfgAnimShipModelSlot *model_slot = obj->models[(s32)obj->model_idx];
    JfgAnimShipModel *model = model_slot->model;
    JfgAnimShipThruster *thruster = obj->thrusters;
    s16 order[JFG_ANIMSHIP_MAX_THRUSTERS];
    f32 proj_z[JFG_ANIMSHIP_MAX_THRUSTERS];
    JfgAnimShipThruster *active_thrusters[JFG_ANIMSHIP_MAX_THRUSTERS];
    JfgMtx44Cols *bone_mtxs[JFG_ANIMSHIP_MAX_THRUSTERS];
    s16 count = 0;
    s16 slot_idx;
    s16 i;

    for (slot_idx = 0; (slot_idx < JFG_ANIMSHIP_MAX_THRUSTERS) && (thruster->cone != NULL); slot_idx++, thruster++) {
        if (thruster->alpha != 0U) {
            const Vec3f *attach_pos = &model_slot->attach_positions[(s32)thruster->attach_idx];
            Vec3f world_pos;

            if (model->use_bone_mtx == 0) {
                pointListRPYTransform(1, &obj->rot, attach_pos, &world_pos);
                world_pos.x = (world_pos.x * obj->scale) + obj->pos.x;
                world_pos.y = (world_pos.y * obj->scale) + obj->pos.y;
                world_pos.z = (world_pos.z * obj->scale) + obj->pos.z;
            } else {
                world_pos = *attach_pos;
            }

            order[count] = count;
            proj_z[count] = camGetProjZ(world_pos.x, world_pos.y, world_pos.z);
            active_thrusters[count] = thruster;
            bone_mtxs[count] = &model_slot->mtx_arrays[(s32)model_slot->mtx_slot][(s32)thruster->bone_idx];
            count++;
        }
    }

    if (count > 0) {
        s16 limit;

        for (limit = (s16)(count - 1); limit > 0; limit--) {
            s16 j;

            for (j = 0; j < limit; j++) {
                s16 idx_a = order[j];
                s16 idx_b = order[j + 1];

                if (proj_z[idx_b] < proj_z[idx_a]) {
                    order[j] = idx_b;
                    order[j + 1] = idx_a;
                }
            }
        }

        if (model->use_bone_mtx == 0) {
            camPushModelMtx(dl_cursor, jfgShipMtxCursorFromWord(mtx_cursor_word), jfgShipOpaqueToWord(obj), 1.0f, 0.0f);
            for (i = 0; i < count; i++) {
                const JfgAnimShipThruster *drawn = active_thrusters[order[i]];

                fxDrawCone(dl_cursor, drawn->cone, JFG_ANIMSHIP_CONE_TEX_MODE, (s32)drawn->alpha);
            }
        } else {
            for (i = 0; i < count; i++) {
                s16 idx = order[i];
                const JfgAnimShipThruster *drawn = active_thrusters[idx];

                jfgShipEmitGfxCmd(dl_cursor, JFG_ANIMSHIP_GFX_MTX_CONE_LOAD, jfgShipKseg0Addr(bone_mtxs[idx]));
                fxDrawCone(dl_cursor, drawn->cone, JFG_ANIMSHIP_CONE_TEX_MODE, (s32)drawn->alpha);
            }
        }

        jfgShipEmitGfxCmd(dl_cursor, JFG_GFX_MOVEWORD_LIGHTCOL, 0U);
    }
}

void hoovertankInit(OpaquePtr obj_raw, OpaquePtr init_raw) {
    JfgHooverTankObj *obj = obj_raw;
    const JfgHooverTankInitDesc *init_desc = init_raw;
    JfgHooverTankState *state = obj->state;

    obj->vel_x = 0.0f;
    obj->vel_y = 0.0f;
    obj->vel_z = 0.0f;
    obj->scale = (f32)init_desc->scale_param * gMod106_hoovertankfree_data_1;

    if (mainGetGameFlag(JFG_HOOVERTANK_ACTIVE_FLAG) != 0) {
        state->state = JFG_HOOVERTANK_DONE_STATE;
    } else {
        state->state = 0U;
    }

    state->move_flags = 0U;
    state->timer_02 = 0;
    state->charge_effect = NULL;
    state->charge_power = 0.0f;
    state->aux_obj = NULL;
    state->charge_level = 0;
    state->cooldown_2A = 0;
    state->turn_vel = 0;
    state->forward_speed = 0.0f;
    state->vertical_accel = 0.0f;
    state->grounded = 1U;
    state->input_timer = 0U;

    hitInitObjectHit(
        jfgShipObjAsF32Ptr(obj),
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

    state->cone_alpha = 0;
    state->cone_phase_rear = (s8)mathRnd(-0x80, 0x7F);
    state->cone_rear = fxAllocateCone(
        0,
        0,
        (s16)(s32)(obj->scale * JFG_HOOVERTANK_REAR_CONE_Z),
        0,
        -0x4000,
        18.0f,
        75.0f,
        0,
        0x11,
        0x12
    );

    state->cone_phase_front = (s8)mathRnd(-0x80, 0x7F);
    state->cone_front = fxAllocateCone(
        0,
        0,
        (s16)(s32)(obj->scale * JFG_HOOVERTANK_FRONT_CONE_Z),
        0,
        -0x4000,
        24.0f,
        100.0f,
        0,
        0x11,
        0x12
    );

    state->sfx_charge = 0;
    state->sfx_drive = 0;
    state->sfx_hover = 0;
}
