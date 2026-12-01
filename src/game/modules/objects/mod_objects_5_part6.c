/* Main player control update loop for Lupus (dogControl): handles movement, water, weapons, hover tilt, and rumble. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b28.h"

static void dogClampVel(f32 *vel, f32 min_val, f32 max_val) {
    if (*vel < min_val) {
        *vel = min_val;
    }
    if (*vel > max_val) {
        *vel = max_val;
    }
}

static void dogDecrementS8Timer(s8 *timer, s32 dt) {
    if (*timer != 0) {
        *timer = (s8)(*timer - dt);
        if (*timer < 0) {
            *timer = 0;
        }
    }
}

static void dogEnterFallFromAir(JfgDogActorObj *obj, JfgDogCtrlState *ctrl, s32 dt, u8 next_prev_state) {
    ctrl->air_timer = (s8)(ctrl->air_timer + dt);
    if (ctrl->air_timer >= JFG_DOG_FALL_AIR_TICKS) {
        ctrl->fall_start_y = obj->pos.y;
        jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_FALL, 0);
        ctrl->prev_move_state = next_prev_state;
        ctrl->move_state = (u8)JFG_DOG_STATE_FALL;
        ctrl->fall_anim_flag = 0;
    }
}

static void dogEmitBoneOverride(s16 cmd, s16 val) {
    s16 *cursor = jfgB28GetBoneOverrideCursor();

    cursor[0] = cmd;
    cursor[1] = val;
    jfgB28SetBoneOverrideCursor(cursor + 2);
}

static void dogEmitBoneTerminator(void) {
    s16 *cursor = jfgB28GetBoneOverrideCursor();

    *cursor = JFG_DOG_BONE_CMD_END;
    jfgB28SetBoneOverrideCursor(cursor + 1);
}

static void dogUpdateWaterState(JfgDogActorObj *obj, JfgDogCtrlState *ctrl, s32 dt) {
    s32 enter_swim = 0;
    s32 poly_flags = trackPolyHeight(
        obj->pos.x,
        obj->pos.z,
        &ctrl->water_level,
        (s32)JFG_DOG_POLY_HEIGHT_MASK
    );
    u8 mode;

    if ((((u32)poly_flags & JFG_DOG_POLY_OBJ_BIT) != 0U) && (obj->pos.y < ctrl->water_level)) {
        ctrl->water_block_flag = 1U;
    }

    if (((poly_flags & JFG_DOG_POLY_WATER_BIT) != 0) && (obj->pos.y < ctrl->water_level)) {
        ctrl->in_water = 1U;
        ctrl->water_depth = ctrl->water_level - obj->pos.y;
        if ((ctrl->no_splash != 1U) && (ctrl->prev_vel_y < 0.0f)) {
            dogcontrol_step_1(obj, ctrl, dt);
        }
        if (ctrl->char_slot == JFG_DOG_CHAR_SLOT_LUPUS) {
            if (ctrl->water_depth > JFG_DOG_SWIM_ENTER_DEPTH_6) {
                enter_swim = 1;
            }
        } else if (ctrl->char_slot == JFG_DOG_CHAR_SLOT_WALKING) {
            if (ctrl->water_depth > JFG_DOG_SWIM_ENTER_DEPTH_2) {
                enter_swim = 1;
            }
        }
    } else {
        ctrl->in_water = 0U;
        ctrl->water_depth = 0.0f;
    }

    mode = ctrl->move_state;
    if ((((s32)mode < (s32)JFG_DOG_STATE_SWIM) ||
         (mode == (u8)JFG_DOG_STATE_HOVER) ||
         (mode == (u8)JFG_DOG_STATE_AIM_LOCK)) &&
        (enter_swim != 0)) {
        s32 anim_blend_bits = jfgB28F32ToS32Bits(obj->anim_progress_28);

        ctrl->move_state = (u8)JFG_DOG_STATE_SWIM;
        ctrl->swim_pitch_12A = 0;
        ctrl->swim_roll_12C = 0;
        ctrl->swim_yaw = ctrl->facing_yaw;

        if (ctrl->char_slot == JFG_DOG_CHAR_SLOT_LUPUS) {
            jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_SWIM_SLOT6, anim_blend_bits);
        } else {
            ctrl->burst_delay = 0;
            ctrl->flags_540 &= JFG_DOG_FLAG540_CLEAR_7F;
            ctrl->weapon_fire_delay = 0;

            if ((ctrl->forward_vel < gMod017_dogcontrol_data_5) ||
                (gMod017_dogcontrol_data_6 < ctrl->forward_vel) ||
                (gMod017_dogcontrol_data_6 < obj->vel.y)) {
                jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_SWIM_FAST, anim_blend_bits);
            } else {
                jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_SWIM_IDLE, anim_blend_bits);
            }
        }
    }
}

static void dogDispatchMoveState(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    switch (ctrl->move_state) {
    case JFG_DOG_STATE_IDLE:
        jfgB28DogcontrolStep7(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_DOG_STATE_WALK:
        jfgB28DogcontrolStep8(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_DOG_STATE_RUN:
        jfgB28DogcontrolStep6(obj, ctrl, stick_mag, stick_yaw);
        break;
    case JFG_DOG_STATE_FALL:
        jfgB28DogcontrolStep9(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_DOG_STATE_AIM_LOCK:
        jfgB28DogcontrolStep12(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_DOG_STATE_SWIM:
        jfgB28DogcontrolStep19(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_DOG_STATE_DEAD:
        jfgB28DogcontrolStep20(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_DOG_STATE_HOVER:
        jfgB28DogcontrolStep13(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    default:
        break;
    }
}

static void dogUpdateWeaponSelection(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    const JfgDogCharState *char_state
) {
    u8 prev_weapon = char_state->current_weapon;

    if (((s32)prev_weapon != (s32)ctrl->selected_weapon) && (disablejoy == 0)) {
        jfgB28ControlSelectWeapon(obj, ctrl, (s32)ctrl->selected_weapon);
    } else {
        const u32 *mode_keys = jfgB28GetControlModeKeys();

        if ((mode_keys[1] & (u32)controlDkeys) != 0U) {
            jfgB28ControlSelectNextWeapon(obj, ctrl);
        } else if ((mode_keys[2] & (u32)controlDkeys) != 0U) {
            jfgB28ControlSelectPreviousWeapon(obj, ctrl);
        } else {
            const JfgDogSaveGame *save_game = jfgB28GetSaveGame();
            const u32 *quick_keys = jfgB28GetQuickWeaponKeys();
            s32 slot_idx;

            for (slot_idx = 0; slot_idx < JFG_DOG_QUICK_WEAPON_SLOTS; slot_idx++) {
                if ((quick_keys[slot_idx] & (u32)controlDkeys) != 0U) {
                    if (jfgB28ControlSelectWeapon(obj, ctrl, (s32)save_game->quick_weapons[slot_idx]) != 0) {
                        break;
                    }
                }
            }
        }
    }

    if ((u32)prev_weapon != (u32)char_state->current_weapon) {
        ctrl->weapon_fire_delay = 0;
        ctrl->burst_delay = 0;
        ctrl->selected_weapon = (s8)char_state->current_weapon;
    }
}

static void dogUpdateBoneOverrides(JfgDogActorObj *obj, JfgDogCtrlState *ctrl, s32 dt) {
    if (ctrl->char_slot == JFG_DOG_CHAR_SLOT_LUPUS) {
        f32 decay = (ctrl->move_state == (u8)JFG_DOG_STATE_IDLE)
            ? gMod017_dogcontrol_data_8
            : JFG_DOG_HOVER_TILT_IDLE_DECAY;

        ctrl->jet_tilt_34A = dAngle(
            ctrl->jet_tilt_34A,
            (ctrl->move_state == (u8)JFG_DOG_STATE_IDLE) ? ctrl->attitude_pitch : 0,
            1.0f - Powerf(decay, dt)
        );
        if (ctrl->jet_tilt_34A < 0) {
            dogEmitBoneOverride(JFG_DOG_BONE_HOVER_NEG, (s16)(-ctrl->jet_tilt_34A));
        } else if (ctrl->jet_tilt_34A > 0) {
            dogEmitBoneOverride(JFG_DOG_BONE_HOVER_POS, (s16)(-ctrl->jet_tilt_34A));
        }
    }

    jfgB28DogcontrolStep3(obj, ctrl, dt);

    if (ctrl->char_slot == JFG_DOG_CHAR_SLOT_LUPUS) {
        dogEmitBoneOverride(JFG_DOG_BONE_ROLL_SLOT6, (s16)(-obj->rot_z));
    } else {
        dogEmitBoneOverride(JFG_DOG_BONE_ROLL_DEFAULT, (s16)(-obj->rot_z));
    }

    /* Bit 6 of the big-endian u32 flags word at 0x540 corresponds to flags_543 & 0x40. */
    if ((ctrl->flags_543 & JFG_DOG_FLAG543_JET_HIDE) != 0U) {
        dogEmitBoneOverride(JFG_DOG_BONE_HIDE_X, JFG_DOG_BONE_HIDE_SCALE);
        dogEmitBoneOverride(JFG_DOG_BONE_HIDE_Y, JFG_DOG_BONE_HIDE_SCALE);
        dogEmitBoneOverride(JFG_DOG_BONE_HIDE_Z, JFG_DOG_BONE_HIDE_SCALE);
    }

    dogEmitBoneTerminator();
}

static void dogUpdateModelAndLighting(
    JfgDogActorObj *obj,
    JfgDogCtrlState *ctrl,
    const JfgDogCharState *char_state
) {
    JfgDogModelInst *model_inst = obj->model_insts[obj->model_lod_idx];

    if ((model_inst != NULL) && (model_inst->dirty != 0)) {
        JfgDogModelData *model_data = model_inst->model_data;
        s32 gun_result;

        modGenAnimMatrices(
            jfgB28ModelInstAsBytes(model_inst),
            model_data,
            obj,
            ctrl->anim_blend,
            0.0f
        );
        gun_result = objMakeGunMtx(
            obj,
            model_inst,
            model_data,
            (s32)char_state->current_weapon,
            &ctrl->gun_mtx,
            &ctrl->barrel_pos.x,
            &ctrl->barrel_pos.y,
            &ctrl->barrel_pos.z
        );
        ctrl->flags_540 = (u8)((((u32)gun_result << 2) & JFG_DOG_FLAG540_BARREL_MASK) |
                               (ctrl->flags_540 & (u8)~JFG_DOG_FLAG540_BARREL_MASK));
        lightObject(
            obj,
            model_inst,
            obj->light_state,
            model_inst->mtx_bufs[model_inst->mtx_buf_idx]
        );
        if (ctrl->char_slot == JFG_DOG_CHAR_SLOT_WALKING) {
            objAnimTextures(obj, model_data, model_inst, (s32)model_inst->dirty);
        } else {
            dogcontrol_step_4(model_data, model_inst, ctrl, (s32)model_inst->dirty);
        }
        model_inst->dirty = 0;

        if ((s32)model_data->shadow_flag_2F >= 3) {
            f32 height_diff = (model_inst->bounds->top_y + JFG_DOG_SHADOW_HEIGHT_OFF) - obj->pos.y;

            if (height_diff >= JFG_DOG_SHADOW_HEIGHT_MAX) {
                height_diff = gMod017_dogcontrol_data_9;
            }
            obj->shadow_50->alpha = (s8)(s32)(height_diff * JFG_DOG_SHADOW_ALPHA_SCALE);
        }
    }
}

static void dogUpdateThrusterSound(JfgDogCtrlState *ctrl, s32 dt) {
    const u32 *mode_keys = jfgB28GetControlModeKeys();
    u32 move_key_mask = mode_keys[8] | mode_keys[5] | mode_keys[6] | mode_keys[7];
    s32 thrust_active = 0;

    if (ctrl->char_slot != JFG_DOG_CHAR_SLOT_LUPUS) {
        return;
    }

    if (((ctrl->forward_vel < gMod017_dogcontrol_data_10) ||
         (gMod017_dogcontrol_data_11 < ctrl->forward_vel) ||
         (ctrl->side_speed_08 < -JFG_DOG_THRUSTER_VEL_Z_LIM) ||
         (ctrl->side_speed_08 > JFG_DOG_THRUSTER_VEL_Z_LIM)) &&
        (ctrl->move_state != (u8)JFG_DOG_STATE_FALL) &&
        ((controlXjoy != 0) || (controlYjoy != 0) || ((move_key_mask & (u32)controlKeys) != 0U))) {
        thrust_active = 1;
    }

    if (thrust_active != 0) {
        s32 vol;

        if ((ctrl->thruster_snd_handle_5D8 != 0) && (ctrl->thruster_snd_stopping_5EC == 1U)) {
            jfgB28SndStop(ctrl->thruster_snd_handle_5D8);
        }
        if (ctrl->thruster_snd_handle_5D8 == 0) {
            ctrl->thruster_snd_stopping_5EC = 0U;
            ctrl->thruster_snd_vol_5ED = JFG_DOG_THRUST_VOL_INIT;
            amSndPlay(JFG_DOG_SFX_THRUST_LOOP, &ctrl->thruster_snd_handle_5D8);
        }
        ctrl->thruster_snd_vol_5ED = (u8)((u32)ctrl->thruster_snd_vol_5ED - (u32)dt);
        vol = (s32)ctrl->thruster_snd_vol_5ED;
        if (vol < JFG_DOG_THRUST_VOL_MIN) {
            ctrl->thruster_snd_vol_5ED = (u8)JFG_DOG_THRUST_VOL_MIN;
            vol = JFG_DOG_THRUST_VOL_MIN;
        }
        amSndSetVol(JFG_DOG_SFX_THRUST_LOOP, ctrl->thruster_snd_handle_5D8, vol);
    } else if ((ctrl->thruster_snd_handle_5D8 != 0) && (ctrl->thruster_snd_stopping_5EC == 0U)) {
        jfgB28SndStop(ctrl->thruster_snd_handle_5D8);
        ctrl->thruster_snd_stopping_5EC = 1U;
        amSndPlay(JFG_DOG_SFX_THRUST_STOP, &ctrl->thruster_snd_handle_5D8);
    }
}

void dogControl(s32 *obj_raw, s32 dt) {
    JfgDogActorObj *obj = jfgB28ActorFromRaw(obj_raw);
    JfgDogCtrlState *ctrl = obj->ctrl;
    JfgDogCharState *char_state;
    const JfgDogWeaponDef *weapon_table;
    const JfgDogWeaponDef *weapon_def;
    JfgDogHitbox *hitbox;
    JfgDogShadowObj *shadow;
    f32 dt_f = (f32)dt;
    f32 stick_mag;
    s16 stick_yaw;
    s16 ypr[3];
    Vec3f forward_vec;
    u8 mode;
    s32 weapon_event;
    s32 rumble_strength;

    gMod017_dogcontrol_bss_3 = 0;
    gMod017_dogcontrol_bss_4 = 0;
    obj->runtime_flags = 0;
    jfgB28SetBoneOverrideCursor(ctrl->bone_overrides);

    char_state = jfgB28GetGameCharacter(ctrl->player_id, ctrl->char_slot);
    if (ctrl->move_state != (u8)JFG_DOG_STATE_FALL) {
        ctrl->prev_move_state = 0U;
    }

    ctrl->reset_flag_19E = 0;
    ctrl->turn_vel_11E = 0;
    ctrl->attitude_pitch = 0;
    gMod017_dogcontrol_bss_1 = 0;
    gMod017_dogcontrol_bss_2 = 0;

    controlPlatform(obj, ctrl, jfgB28F32ToS32Bits(dt_f));
    controlSquashCheckPrior(obj, ctrl, dt);
    gMod017_dogcontrol_bss_5 = (s32)ctrl->throw_anim_timer;

    if (ctrl->disable_joy_timer != 0) {
        controlDisableJoypad(1);
        dogDecrementS8Timer(&ctrl->disable_joy_timer, dt);
    }
    if (ctrl->throw_anim_timer != 0) {
        controlDisableJoypad(1);
        dogDecrementS8Timer(&ctrl->throw_anim_timer, dt);
    }
    if ((ctrl->lock_flag_1F9 != 0U) ||
        (ctrl->lock_flag_1FA != 0U) ||
        (ctrl->squash_ignore_timer != 0) ||
        (ctrl->lock_flag_198 != 0U) ||
        (ctrl->water_block_flag != 0U) ||
        (ctrl->move_state == (u8)JFG_DOG_STATE_DEAD) ||
        (ctrl->cam_override != 0)) {
        controlDisableJoypad(1);
    }
    if ((ctrl->lock_flag_19F != 0U) || (ctrl->cam_flags_10D != 0U)) {
        controlDisableJoypad(1);
        if (obj->anim_id != JFG_DOG_ANIM_LOCKED) {
            jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_LOCKED, 0);
        }
    }
    if ((s32)ctrl->lock_flag_1FA >= 2) {
        ctrl->lock_flag_1FA = 0U;
        gMod017_dogcontrol_bss_4 = 1;
    }
    if ((s32)ctrl->lock_flag_198 >= 2) {
        ctrl->lock_flag_198 = 0U;
    }
    if (ctrl->cam_flags_10D == 4U) {
        ctrl->cam_flags_10D = 0U;
        ctrl->jet_fuel_594 = 0.0f;
    }

    controlReadJoypad((s32)ctrl->player_id);
    controlMakeGravity(ctrl);

    dogClampVel(&obj->vel.x, -JFG_DOG_VEL_CLAMP_XZ, JFG_DOG_VEL_CLAMP_XZ);
    dogClampVel(&obj->vel.y, JFG_DOG_VEL_CLAMP_Y_MIN, JFG_DOG_VEL_CLAMP_Y_MAX);
    dogClampVel(&obj->vel.z, -JFG_DOG_VEL_CLAMP_XZ, JFG_DOG_VEL_CLAMP_XZ);
    dogClampVel(&ctrl->forward_vel, -JFG_DOG_VEL_CLAMP_XZ, JFG_DOG_VEL_CLAMP_XZ);
    dogClampVel(&ctrl->side_speed_08, -JFG_DOG_VEL_CLAMP_XZ, JFG_DOG_VEL_CLAMP_XZ);

    jfgB28ControlFSUvels(obj, ctrl);

    ypr[0] = (s16)(-ctrl->facing_yaw);
    ypr[1] = (s16)(-obj->rot_y);
    ypr[2] = (s16)(-obj->rot_z);
    forward_vec.x = 0.0f;
    forward_vec.y = -1.0f;
    forward_vec.z = 0.0f;
    mathOneFloatYPR(ypr, &forward_vec);
    ctrl->dir_x = forward_vec.x;
    ctrl->dir_y = forward_vec.y;
    ctrl->dir_z = forward_vec.z;

    stick_mag = sqrtf((f32)((controlXjoy * controlXjoy) + (controlYjoy * controlYjoy)));
    if (stick_mag > JFG_DOG_JOY_MAG_MAX) {
        stick_mag = JFG_DOG_JOY_MAG_MAX;
    }
    stick_mag *= JFG_DOG_JOY_SCALE;
    if (stick_mag != 0.0f) {
        const JfgDogCamControlObj *cam = jfgB28GetControlCamObj();
        stick_yaw = (s16)(Arctanf((f32)controlXjoy, (f32)(-controlYjoy)) - (s32)cam->rot_x);
    } else {
        stick_yaw = ctrl->facing_yaw;
    }

    mode = ctrl->move_state;
    if (((mode == (u8)JFG_DOG_STATE_IDLE) ||
         (mode == (u8)JFG_DOG_STATE_AIM_LOCK) ||
         (mode == (u8)JFG_DOG_STATE_HOVER)) &&
        ((ctrl->rig->floor_mask & ctrl->rig_active_mask) == 0U) &&
        (ctrl->cam_flags_10D == 0U) &&
        (ctrl->lock_flag_19F == 0U)) {
        dogEnterFallFromAir(obj, ctrl, dt, mode);
    } else if (((mode == (u8)JFG_DOG_STATE_RUN) || (mode == (u8)JFG_DOG_STATE_WALK)) &&
               ((ctrl->rig->floor_mask & ctrl->rig_active_mask) == 0U)) {
        dogEnterFallFromAir(obj, ctrl, dt, 0U);
    } else {
        ctrl->air_timer = 0;
    }

    if ((((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) &&
         (ctrl->move_state != (u8)JFG_DOG_STATE_FALL)) ||
        (ctrl->move_state == (u8)JFG_DOG_STATE_SWIM)) {
        ctrl->fall_start_y = obj->pos.y;
    }

    weapon_table = jfgB28GetWeaponTable();
    weapon_def = &weapon_table[char_state->current_weapon];
    mode = ctrl->move_state;
    if ((mode != (u8)JFG_DOG_STATE_AIM_LOCK) &&
        (mode != (u8)JFG_DOG_STATE_HOVER) &&
        (mode != (u8)JFG_DOG_STATE_DEAD)) {
        controlUpdatePlayerAim(
            obj,
            ctrl,
            weapon_def->aim_max_range,
            weapon_def->aim_cone_yaw,
            weapon_def->aim_cone_pitch,
            weapon_def->aim_lock_yaw,
            weapon_def->aim_lock_pitch
        );
    } else {
        ctrl->aim_timer_1F4 = 1;
    }

    if (ctrl->move_state != (u8)JFG_DOG_STATE_DEAD) {
        controlFadePlayer(ctrl, char_state, dt);
    }

    dogUpdateWaterState(obj, ctrl, dt);

    hitbox = obj->hitbox;
    if ((hitbox->hp < JFG_DOG_HP_ALIVE_MIN) && (ctrl->move_state != (u8)JFG_DOG_STATE_DEAD)) {
        if (invulnerabilityCheat != 0U) {
            hitbox->hp = JFG_DOG_HP_INVULN_VALUE;
        } else {
            if ((ctrl->char_slot == JFG_DOG_CHAR_SLOT_LUPUS) &&
                (ctrl->move_state == (u8)JFG_DOG_STATE_SWIM)) {
                jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_DEAD_SWIM6, 0);
            } else {
                jfgB28DogcontrolStep15(obj, ctrl, JFG_DOG_ANIM_DEAD, 0);
            }
            obj->hitbox->hp = 0;
            if (multiPlayerGame == 0U) {
                amTunePlay(JFG_DOG_SFX_DEATH_TUNE);
            } else {
                jfgB28ObjEnsureNotTargetted(obj);
            }
            ctrl->move_state = (u8)JFG_DOG_STATE_DEAD;
            controlKeys = 0;
            controlDkeys = 0;
            ctrl->burst_delay = 0;
            controlEmptyPlayersHand(obj);
            controlClearAimlocks(ctrl);
        }
    }

    mode = ctrl->move_state;
    if (mode != (u8)JFG_DOG_STATE_IDLE) {
        ctrl->half_turn_active = 0;
        if (mode != (u8)JFG_DOG_STATE_WALK) {
            ctrl->slide_flag_576 = 0;
        }
    }

    dogDispatchMoveState(obj, ctrl, stick_mag, stick_yaw, dt_f);
    dogDecrementS8Timer(&ctrl->recoil_timer_1F6, dt);

    if (allweaponsCheat != 0U) {
        char_state->weapon_count = JFG_DOG_ALL_WEAPONS_COUNT;
        char_state->weapon_mask = JFG_DOG_ALL_WEAPONS_MASK;
    }

    if (((char_state->weapon_mask & JFG_DOG_JETPACK_WEAPON_BIT) != 0U) &&
        (jfgB28PlayerHasItem(ctrl->player_id, ctrl->char_slot, JFG_DOG_JETPACK_ITEM_ID) == 0)) {
        jfgB28PlayerCollectedItem(ctrl->player_id, ctrl->char_slot, JFG_DOG_JETPACK_ITEM_ID);
    }

    ctrl->flags_540 &= JFG_DOG_FLAG540_CLEAR_SPIN;
    if ((s32)char_state->weapon_count >= 2) {
        dogUpdateWeaponSelection(obj, ctrl, char_state);
    }

    jfgB28DogcontrolStep16(obj, ctrl, stick_mag, dt_f);
    dogcontrol_step_17(obj, ctrl, dt_f);
    controlSquashCheckPost(obj, ctrl, dt);

    if (((ctrl->flags_520 & JFG_DOG_HAZARD_MASK_520) != 0) &&
        (ctrl->move_state != (u8)JFG_DOG_STATE_DEAD) &&
        (ctrl->hazard_invuln_5C8 == 0)) {
        amSndPlay(JFG_DOG_SFX_LAVA_HIT, &ctrl->hazard_snd_handle_D4);
        charSpeak(obj, 3U);
        obj->hitbox->hp = (s16)(obj->hitbox->hp - JFG_DOG_LAVA_DAMAGE);
        if (obj->hitbox->hp >= JFG_DOG_HP_ALIVE_MIN) {
            ctrl->move_state = (u8)JFG_DOG_STATE_FALL;
            obj->vel.y = JFG_DOG_LAVA_LAUNCH_VEL_Y;
            ctrl->lava_knockback_timer_14B = JFG_DOG_LAVA_KNOCK_TICKS;
            ctrl->jump_lock_57A = 0;
            ctrl->jet_fuel_594 = gMod017_dogcontrol_data_7;
            ctrl->fall_anim_flag = 0;
            ctrl->fall_start_y = obj->pos.y;
            gMod017_dogcontrol_bss_1 |= 1;
            gMod017_dogcontrol_bss_2 |= 1;
            objAnimSetMove(obj, JFG_DOG_ANIM_LAVA_HOP, 0.0f);
        } else {
            obj->hitbox->hp = 0;
            if (multiPlayerGame != 0U) {
                hitPlayerKilledPlayer(obj, obj);
            }
        }
    } else if (ctrl->lava_knockback_timer_14B > 0) {
        ctrl->lava_knockback_timer_14B = (s8)(ctrl->lava_knockback_timer_14B - dt);
        obj->runtime_flags |= JFG_DOG_RUNTIME_LAVA_HIT;
    }

    mode = ctrl->move_state;
    if ((mode != (u8)JFG_DOG_STATE_AIM_LOCK) &&
        (mode != (u8)JFG_DOG_STATE_HOVER) &&
        (mode != (u8)JFG_DOG_STATE_FALL) &&
        (mode != (u8)JFG_DOG_STATE_SLIDE)) {
        jfgB28DogcontrolStep18(obj, ctrl, dt);
    }

    if (ctrl->shield_obj != NULL) {
        switch (ctrl->move_state) {
        case JFG_DOG_STATE_RUN:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_DOG_SHIELD_SCALE_FAST,
                JFG_DOG_SHIELD_RATE_FAST,
                JFG_DOG_SHIELD_TIMER_RUN
            );
            break;
        case JFG_DOG_STATE_SWIM:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_DOG_SHIELD_SCALE_FAST,
                JFG_DOG_SHIELD_RATE_FAST,
                JFG_DOG_SHIELD_TIMER_DEF
            );
            break;
        case JFG_DOG_STATE_WALK:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_DOG_SHIELD_SCALE_NORM,
                JFG_DOG_SHIELD_RATE_WALK,
                JFG_DOG_SHIELD_TIMER_DEF
            );
            break;
        default:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_DOG_SHIELD_SCALE_NORM,
                JFG_DOG_SHIELD_SCALE_NORM,
                JFG_DOG_SHIELD_TIMER_DEF
            );
            break;
        }
    }

    dogUpdateBoneOverrides(obj, ctrl, dt);

    if ((ctrl->slide_flag_576 != 0) ||
        ((ctrl->squash_active != 0U) &&
         ((ctrl->rig_active_mask & ctrl->rig->floor_mask) != 0U) &&
         ((obj->vel.x < -JFG_DOG_SLIDE_VEL_THRESHOLD) ||
          (obj->vel.x > JFG_DOG_SLIDE_VEL_THRESHOLD) ||
          (obj->vel.z < -JFG_DOG_SLIDE_VEL_THRESHOLD) ||
          (obj->vel.z > JFG_DOG_SLIDE_VEL_THRESHOLD)))) {
        const JfgDogLevelHeader *lvl = jfgB28GetLevelHeader();

        obj->runtime_flags |= kJfgDogSlideRuntimeFlags[lvl->slide_surface_idx];
        if (ctrl->slide_snd_handle == 0) {
            amSndPlay(JFG_DOG_SFX_SLIDE, &ctrl->slide_snd_handle);
        }
    } else {
        obj->runtime_flags &= ~JFG_DOG_RUNTIME_CLEAR_SLIDE;
        if (ctrl->slide_snd_handle != 0) {
            jfgB28SndStop(ctrl->slide_snd_handle);
        }
    }

    if ((ctrl->move_state == (u8)JFG_DOG_STATE_DEAD) ||
        (ctrl->cam_flags_10D != 0U) ||
        (ctrl->lock_flag_19F != 0U)) {
        obj->priority_9F = 3;
    } else {
        obj->priority_9F = 0;
    }

    dogUpdateModelAndLighting(obj, ctrl, char_state);

    weapon_event = controlUpdateWeapon(obj, ctrl, dt_f);
    if (controlThrowWeapon(weapon_event) != 0) {
        s8 throw_anim = ((ctrl->char_slot == JFG_DOG_CHAR_SLOT_LUPUS) &&
                         (ctrl->move_state == (u8)JFG_DOG_STATE_SWIM))
            ? JFG_DOG_ANIM_THROW_SWIM6
            : JFG_DOG_ANIM_THROW_DEFAULT;

        if (obj->anim_id == throw_anim) {
            objAnimSetMove(obj, throw_anim, 0.0f);
        } else {
            jfgB28DogcontrolStep15(obj, ctrl, (s32)throw_anim, 0);
        }
        ctrl->throw_anim_timer = JFG_DOG_THROW_COOLDOWN;
    }

    controlUpdateJetFlames(
        obj,
        ctrl,
        JFG_DOG_JET_FLAME_BURN,
        JFG_DOG_JET_FLAME_IGNITE,
        dt
    );

    shadow = obj->shadow_58;
    shadow->in_water = 0;
    if (shadow->ripple_flags != NULL) {
        *shadow->ripple_flags &= (u8)~JFG_DOG_RIPPLE_MOVING_BIT;
    }

    if ((ctrl->in_water == 1U) && (ctrl->water_depth < JFG_DOG_WADE_MAX_DEPTH)) {
        shadow->water_y = ctrl->water_level;
        shadow->in_water = 1;
        if (shadow->ripple_flags != NULL) {
            if ((ctrl->forward_vel < -JFG_DOG_SLIDE_VEL_THRESHOLD) ||
                (ctrl->forward_vel > JFG_DOG_SLIDE_VEL_THRESHOLD) ||
                (ctrl->side_vel < -JFG_DOG_SLIDE_VEL_THRESHOLD) ||
                (ctrl->side_vel > JFG_DOG_SLIDE_VEL_THRESHOLD)) {
                *shadow->ripple_flags |= JFG_DOG_RIPPLE_MOVING_BIT;
            }
        }
    }

    wakeUpdateRipple(obj, dt);
    partUpdateTriggers(obj, dt);

    if ((obj->anim_id == JFG_DOG_ANIM_ROLL_A) || (obj->anim_id == JFG_DOG_ANIM_ROLL_B)) {
        if (ctrl->xyz_snd_handle_BC == 0) {
            amSndPlayXYZ(
                JFG_DOG_SFX_ROLL,
                jfgB28F32ToS32Bits(obj->pos.x),
                obj->pos.y,
                jfgB28F32ToS32Bits(obj->pos.z),
                1U,
                &ctrl->xyz_snd_handle_BC
            );
            ctrl->xyz_snd_id_B8 = JFG_DOG_SFX_ROLL;
        } else if (ctrl->xyz_snd_id_B8 == JFG_DOG_SFX_ROLL) {
            jfgB28SndSetXYZ(ctrl->xyz_snd_handle_BC, obj->pos.x, obj->pos.y, obj->pos.z);
        }
    } else if ((ctrl->xyz_snd_handle_BC != 0) && (ctrl->xyz_snd_id_B8 == JFG_DOG_SFX_ROLL)) {
        amSndStopXYZ(ctrl->xyz_snd_handle_BC);
    }

    dogUpdateThrusterSound(ctrl, dt);

    if (ctrl->jet_active_mask != 0) {
        if (ctrl->jet_snd_handle == 0) {
            amSndPlay(JFG_DOG_SFX_JETPACK, &ctrl->jet_snd_handle);
        }
    } else if (ctrl->jet_snd_handle != 0) {
        jfgB28SndStop(ctrl->jet_snd_handle);
    }

    rumble_strength = (dt != 0) ? ((s32)ctrl->rumble_strength / dt) : 0;
    jfgB28ControlSetRumble(
        ctrl->player_id,
        gMod017_dogcontrol_bss_1,
        gMod017_dogcontrol_bss_2,
        weapon_event,
        rumble_strength
    );
    ctrl->rumble_strength = 0;
}
