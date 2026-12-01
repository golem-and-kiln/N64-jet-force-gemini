/* Main player control update loop for Juno (boyControl): handles movement, water, weapons, animations, lighting, and rumble. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b23.h"

static void boyClampVel50(f32 *vel) {
    if (*vel < -JFG_BOY_VEL_CLAMP_LIMIT) {
        *vel = -JFG_BOY_VEL_CLAMP_LIMIT;
    }
    if (*vel > JFG_BOY_VEL_CLAMP_LIMIT) {
        *vel = JFG_BOY_VEL_CLAMP_LIMIT;
    }
}

static void boyDecrementS8Timer(s8 *timer, s32 dt) {
    if (*timer != 0) {
        *timer = (s8)(*timer - dt);
        if (*timer < 0) {
            *timer = 0;
        }
    }
}

static void boyTryEnterFallState(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, s32 dt) {
    ctrl->air_timer = (s8)(ctrl->air_timer + dt);
    if (ctrl->air_timer >= JFG_BOY_FALL_AIR_TICKS) {
        u8 prev_state = ctrl->move_state;

        ctrl->fall_start_y = obj->pos.y;
        jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_FALL, 0.0f);
        ctrl->move_state = (u8)JFG_BOY_STATE_FALL;
        ctrl->fall_anim_flag = 0;
        ctrl->prev_move_state = prev_state;
    }
}

static void boyUpdateJoyScale(const JfgBoyCtrlState *ctrl) {
    const u16 *arith_sums = jfgB23GetArithmeticSumsU16();

    gMod016_boycontrol_bss_7 = JFG_BOY_DEFAULT_JOY_SCALE;
    if (multiPlayerGame != 0U) {
        s8 crush = ctrl->crush_state;

        if ((crush == 2) || (crush == 7)) {
            gMod016_boycontrol_bss_7 = gMod016_boycontrol_data_10;
        } else if (crush >= 4) {
            gMod016_boycontrol_bss_7 = gMod016_boycontrol_data_11;
        }
    }
    if (arith_sums[2] != JFG_BOY_ARITH_SUM_MAGIC) {
        gMod016_boycontrol_bss_7 = gMod016_boycontrol_data_12;
    }
}

static void boyUpdateWaterState(JfgBoyActorObj *obj, JfgBoyCtrlState *ctrl, s32 dt) {
    s32 enter_swim = 0;
    s32 poly_flags = trackPolyHeight(
        obj->pos.x,
        obj->pos.z,
        &ctrl->water_level,
        (s32)JFG_BOY_POLY_HEIGHT_MASK
    );
    u8 mode;

    if ((((u32)poly_flags & JFG_BOY_POLY_OBJ_BIT) != 0U) && (obj->pos.y < ctrl->water_level)) {
        ctrl->water_block_flag = 1U;
    }

    if (((poly_flags & JFG_BOY_POLY_WATER_BIT) != 0) && (obj->pos.y < ctrl->water_level)) {
        ctrl->in_water = 1U;
        ctrl->wade_timer = 0U;
        ctrl->water_depth = ctrl->water_level - obj->pos.y;
        if ((ctrl->no_splash != 1U) && (ctrl->prev_vel_y < 0.0f)) {
            boycontrol_step_1(obj, ctrl, dt);
        }
        if (ctrl->water_depth > JFG_BOY_SWIM_ENTER_DEPTH) {
            enter_swim = 1;
        }
    } else if (((poly_flags & JFG_BOY_POLY_WADE_BIT) != 0) &&
               (obj->pos.y < ctrl->water_level) &&
               (ctrl->water_level < (obj->pos.y + JFG_BOY_WADE_MAX_DEPTH))) {
        u32 next_wade = (u32)ctrl->wade_timer + (u32)dt;

        ctrl->in_water = 0U;
        if ((next_wade & 0xFFU) < JFG_BOY_WADE_TIMER_LIMIT) {
            ctrl->wade_timer = (u8)next_wade;
        } else {
            ctrl->wade_timer = (u8)JFG_BOY_WADE_TIMER_MAX;
        }
        ctrl->water_depth = ctrl->water_level - obj->pos.y;
    } else {
        ctrl->in_water = 0U;
        ctrl->water_depth = 0.0f;
        if (dt < (s32)ctrl->wade_timer) {
            ctrl->wade_timer = (u8)((s32)ctrl->wade_timer - dt);
        } else {
            ctrl->wade_timer = 0U;
        }
    }

    mode = ctrl->move_state;
    if ((((s32)mode < (s32)JFG_BOY_STATE_SWIM) ||
         (mode == (u8)JFG_BOY_STATE_JETPACK) ||
         (mode == (u8)JFG_BOY_STATE_AIM_LOCK)) &&
        (enter_swim != 0)) {
        ctrl->move_state = (u8)JFG_BOY_STATE_SWIM;
        ctrl->swim_pitch_12A = 0;
        ctrl->swim_roll_12C = 0;
        ctrl->flags_540 &= JFG_BOY_FLAG540_CLEAR_CHARGE;
        ctrl->burst_delay = 0;
        ctrl->weapon_fire_delay = 0;
        ctrl->swim_yaw = ctrl->facing_yaw;

        if ((ctrl->forward_vel < gMod016_boycontrol_data_13) ||
            (gMod016_boycontrol_data_14 < ctrl->forward_vel) ||
            (gMod016_boycontrol_data_14 < obj->vel.y)) {
            jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_SWIM_FAST, 0.0f);
        } else {
            jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_SWIM_IDLE, 0.0f);
        }
    }
}

static void boyDispatchMoveState(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    f32 stick_mag,
    s16 stick_yaw,
    f32 dt_f
) {
    switch (ctrl->move_state) {
    case JFG_BOY_STATE_IDLE:
        boycontrol_step_4(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_WALK:
        boycontrol_step_5(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_RUN:
        boycontrol_step_6(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_FALL:
        jfgB23BoycontrolStep7(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_SWIM:
        jfgB23BoycontrolStep20(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_AIM_LOCK:
        jfgB23BoycontrolStep11(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_CLIMB:
        jfgB23BoycontrolStep22(obj, ctrl, dt_f);
        break;
    case JFG_BOY_STATE_HANG:
        jfgB23BoycontrolStep24(obj, ctrl, dt_f);
        break;
    case JFG_BOY_STATE_SLIDE:
        jfgB23BoycontrolStep23(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_DEAD:
        jfgB23BoycontrolStep21(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_JETPACK:
        jfgB23BoycontrolStep12(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    case JFG_BOY_STATE_LEDGE:
        jfgB23BoycontrolStep25(obj, ctrl, stick_mag, stick_yaw, dt_f);
        break;
    default:
        break;
    }
}

static void boyUpdateWeaponSelection(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    const JfgBoyCharState *char_state
) {
    u8 prev_weapon = char_state->current_weapon;

    if (((s32)prev_weapon != (s32)ctrl->selected_weapon) && (disablejoy == 0)) {
        jfgB23ControlSelectWeapon(obj, ctrl, (s32)ctrl->selected_weapon);
    } else {
        const u32 *mode_keys = jfgB23GetControlModeKeys();

        if ((mode_keys[1] & (u32)controlDkeys) != 0U) {
            jfgB23ControlSelectNextWeapon(obj, ctrl);
        } else if ((mode_keys[2] & (u32)controlDkeys) != 0U) {
            jfgB23ControlSelectPreviousWeapon(obj, ctrl);
        } else {
            const JfgBoySaveGame *save_game = jfgB23GetSaveGame();
            const u32 *quick_keys = jfgB23GetQuickWeaponKeys();
            s32 slot_idx;

            for (slot_idx = 0; slot_idx < JFG_BOY_QUICK_WEAPON_SLOTS; slot_idx++) {
                if ((quick_keys[slot_idx] & (u32)controlDkeys) != 0U) {
                    if (jfgB23ControlSelectWeapon(obj, ctrl, (s32)save_game->quick_weapons[slot_idx]) != 0) {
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

static s16 boyFloatScaleToQ15(f32 scale) {
    f32 scaled = scale * JFG_BOY_DEFORM_SCALE_FIXED;

    if (scaled < 0.0f) {
        return -1;
    }
    return (s16)(u32)scaled;
}

static void boyEmitDeformedBones(const JfgBoyCtrlState *ctrl) {
    s16 *cursor;

    if ((deformedchars != 0U) && (ctrl->crush_state != 2)) {
        const s32 *src_ids = jfgB23GetDeformJointIds();
        const f32 *src_scales = jfgB23GetDeformJointScales();
        s32 joint_ids[JFG_BOY_DEFORM_JOINT_COUNT];
        f32 joint_scales[JFG_BOY_DEFORM_JOINT_COUNT];
        s32 i;

        for (i = 0; i < JFG_BOY_DEFORM_JOINT_COUNT; i++) {
            joint_ids[i] = src_ids[i];
            joint_scales[i] = src_scales[i];
        }

        cursor = jfgB23GetBoneOverrideCursor();
        for (i = JFG_BOY_DEFORM_JOINT_COUNT - 1; i >= 0; i--) {
            s16 base_cmd = (s16)(joint_ids[i] * JFG_BOY_BONE_STRIDE);

            cursor[0] = (s16)(base_cmd | JFG_BOY_BONE_CMD_MASK);
            cursor[1] = boyFloatScaleToQ15(joint_scales[i]);
            cursor[2] = (s16)((base_cmd + 2) | JFG_BOY_BONE_CMD_MASK);
            cursor[3] = boyFloatScaleToQ15(joint_scales[i]);
            cursor[4] = (s16)((base_cmd + 4) | JFG_BOY_BONE_CMD_MASK);
            cursor[5] = boyFloatScaleToQ15(joint_scales[i]);
            cursor += 6;
        }
        jfgB23SetBoneOverrideCursor(cursor);
    }

    cursor = jfgB23GetBoneOverrideCursor();
    *cursor = JFG_BOY_BONE_CMD_END;
    cursor++;
    jfgB23SetBoneOverrideCursor(cursor);
}

static void boyUpdateModelAndLighting(
    JfgBoyActorObj *obj,
    JfgBoyCtrlState *ctrl,
    const JfgBoyCharState *char_state
) {
    JfgBoyModelInst *model_inst = obj->model_insts[obj->model_lod_idx];

    if ((model_inst != NULL) && (model_inst->dirty != 0)) {
        JfgBoyModelData *model_data = model_inst->model_data;
        s32 gun_result;
        f32 height_diff;

        modGenAnimMatrices(
            jfgB23ModelInstAsBytes(model_inst),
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
        ctrl->flags_540 = (u8)((((u32)gun_result << 2) & JFG_BOY_FLAG540_BARREL_MASK) |
                               (ctrl->flags_540 & (u8)~JFG_BOY_FLAG540_BARREL_MASK));
        lightObject(
            obj,
            model_inst,
            obj->light_state,
            model_inst->mtx_bufs[model_inst->mtx_buf_idx]
        );
        if ((s32)model_data->tex_anim_flag > 0) {
            objAnimTextures(obj, model_data, model_inst, (s32)model_inst->dirty);
        }
        model_inst->dirty = 0;

        height_diff = (model_inst->bounds->top_y + JFG_BOY_SHADOW_HEIGHT_OFFSET) - obj->pos.y;
        if (height_diff >= JFG_BOY_SHADOW_HEIGHT_MAX) {
            height_diff = gMod016_boycontrol_data_15;
        }
        obj->shadow_50->alpha = (s8)(s32)(height_diff * JFG_BOY_SHADOW_ALPHA_SCALE);
    }
}

void boyControl(OpaquePtr obj_raw, s32 dt) {
    JfgBoyActorObj *obj = obj_raw;
    JfgBoyCtrlState *ctrl = obj->ctrl;
    JfgBoyCharState *char_state;
    const JfgBoyWeaponDef *weapon_table;
    const JfgBoyWeaponDef *weapon_def;
    JfgBoyHitbox *hitbox;
    JfgBoyShadowObj *shadow;
    f32 dt_f = (f32)dt;
    f32 stick_mag;
    s16 stick_yaw;
    s16 ypr[3];
    Vec3f forward_vec;
    u8 mode;
    s32 weapon_event;
    s32 throw_state;
    s32 rumble_strength;

    gMod016_boycontrol_bss_6 = 0;
    obj->runtime_flags = 0;
    jfgB23SetBoneOverrideCursor(ctrl->bone_overrides);
    gMod016_boycontrol_bss_5 = 0;

    char_state = jfgB23GetGameCharacter(ctrl->player_id, ctrl->char_slot);
    if (ctrl->move_state != (u8)JFG_BOY_STATE_FALL) {
        ctrl->prev_move_state = 0U;
    }

    ctrl->reset_flag_19E = 0;
    ctrl->turn_vel_11E = 0;
    ctrl->attitude_pitch = 0;
    gMod016_boycontrol_bss_1 = 0;
    gMod016_boycontrol_bss_2 = 0;

    mode = ctrl->move_state;
    if ((mode == (u8)JFG_BOY_STATE_CLIMB) ||
        (mode == (u8)JFG_BOY_STATE_SLIDE) ||
        (mode == (u8)JFG_BOY_STATE_HANG) ||
        (mode == (u8)JFG_BOY_STATE_LEDGE)) {
        ctrl->platform_obj = ctrl->hang_platform;
    } else {
        ctrl->hang_platform = NULL;
    }

    controlPlatform(obj, ctrl, jfgB23F32ToS32Bits(dt_f));
    controlAttitude(obj, ctrl, jfgB23F32ToS32Bits(dt_f));
    controlSquashCheckPrior(obj, ctrl, dt);
    boyUpdateJoyScale(ctrl);

    gMod016_boycontrol_bss_4 = (s16)ctrl->throw_anim_timer;
    if (ctrl->disable_joy_timer != 0) {
        controlDisableJoypad(1);
        boyDecrementS8Timer(&ctrl->disable_joy_timer, dt);
    }
    if (ctrl->throw_anim_timer != 0) {
        controlDisableJoypad(1);
        boyDecrementS8Timer(&ctrl->throw_anim_timer, dt);
    }
    if ((ctrl->lock_flag_1F9 != 0U) ||
        (ctrl->lock_flag_1FA != 0U) ||
        (ctrl->squash_ignore_timer != 0) ||
        (ctrl->lock_flag_198 != 0U) ||
        (ctrl->water_block_flag != 0U) ||
        (ctrl->move_state == (u8)JFG_BOY_STATE_DEAD) ||
        (ctrl->cam_override != 0)) {
        controlDisableJoypad(1);
    }
    if ((ctrl->cam_flags_10D != 0U) || (ctrl->lock_flag_19F != 0U)) {
        controlDisableJoypad(1);
        if (obj->anim_id != JFG_BOY_ANIM_LOCKED) {
            jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_LOCKED, 0.0f);
        }
    }
    if ((s32)ctrl->lock_flag_1FA >= 2) {
        ctrl->lock_flag_1FA = 0U;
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

    boyClampVel50(&obj->vel.x);
    boyClampVel50(&obj->vel.y);
    boyClampVel50(&obj->vel.z);
    boyClampVel50(&ctrl->forward_vel);
    boyClampVel50(&ctrl->side_speed_08);

    jfgB23ControlFSUvels(obj, ctrl);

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
    if (stick_mag > JFG_BOY_JOY_MAG_MAX) {
        stick_mag = JFG_BOY_JOY_MAG_MAX;
    }
    stick_mag *= gMod016_boycontrol_bss_7;
    if (stick_mag != 0.0f) {
        const JfgBoyCamControlObj *cam = jfgB23GetControlCamObj();
        stick_yaw = (s16)(Arctanf((f32)controlXjoy, (f32)(-controlYjoy)) - (s32)cam->rot_x);
    } else {
        stick_yaw = ctrl->facing_yaw;
    }

    mode = ctrl->move_state;
    if (((mode == (u8)JFG_BOY_STATE_IDLE) ||
         (mode == (u8)JFG_BOY_STATE_AIM_LOCK) ||
         (mode == (u8)JFG_BOY_STATE_JETPACK)) &&
        ((ctrl->rig->floor_mask & ctrl->rig_active_mask) == 0U) &&
        (ctrl->cam_flags_10D == 0U) &&
        (ctrl->lock_flag_19F == 0U)) {
        boyTryEnterFallState(obj, ctrl, dt);
    } else if (((mode == (u8)JFG_BOY_STATE_RUN) || (mode == (u8)JFG_BOY_STATE_WALK)) &&
               ((ctrl->rig->floor_mask & ctrl->rig_active_mask) == 0U) &&
               ((ctrl->rig->wall_mask & ctrl->rig_active_mask) == 0U) &&
               ((ctrl->rig->ceiling_mask & ctrl->rig_active_mask) == 0U)) {
        boyTryEnterFallState(obj, ctrl, dt);
    } else {
        ctrl->air_timer = 0;
    }

    if ((((ctrl->rig->floor_mask & ctrl->rig_active_mask) != 0U) &&
         (ctrl->move_state != (u8)JFG_BOY_STATE_FALL)) ||
        (ctrl->move_state == (u8)JFG_BOY_STATE_SWIM)) {
        ctrl->fall_start_y = obj->pos.y;
    }

    weapon_table = jfgB23GetWeaponTable();
    weapon_def = &weapon_table[char_state->current_weapon];
    mode = ctrl->move_state;
    if ((mode != (u8)JFG_BOY_STATE_AIM_LOCK) &&
        (mode != (u8)JFG_BOY_STATE_JETPACK) &&
        (mode != (u8)JFG_BOY_STATE_DEAD)) {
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
        if (ctrl->aim_timer_1F4 != 0) {
            boyDecrementS8Timer(&ctrl->aim_timer_1F8, dt);
        }
        ctrl->aim_timer_1F4 = 1;
    }

    if (ctrl->move_state != (u8)JFG_BOY_STATE_DEAD) {
        controlFadePlayer(ctrl, NULL, dt);
    }

    boyUpdateWaterState(obj, ctrl, dt);

    hitbox = obj->hitbox;
    if ((hitbox->hp < JFG_BOY_HP_ALIVE_MIN) && (ctrl->move_state != (u8)JFG_BOY_STATE_DEAD)) {
        if (invulnerabilityCheat != 0U) {
            hitbox->hp = JFG_BOY_HP_INVULN_VALUE;
        } else {
            hitbox->hp = 0;
            if (multiPlayerGame == 0U) {
                amTunePlay(JFG_BOY_SFX_DEATH_TUNE);
            } else {
                jfgB23ObjEnsureNotTargetted(obj);
            }
            ctrl->move_state = (u8)JFG_BOY_STATE_DEAD;
            controlKeys = 0;
            controlDkeys = 0;
            ctrl->burst_delay = 0;
            controlEmptyPlayersHand(obj);
            controlClearAimlocks(ctrl);
            ctrl->zero_gravity = 0;
            controlMakeGravity(ctrl);
            jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_DEAD, 0.0f);
        }
    }

    mode = ctrl->move_state;
    if ((mode != (u8)JFG_BOY_STATE_IDLE) && (mode != (u8)JFG_BOY_STATE_RUN)) {
        ctrl->half_turn_active = 0;
        if (mode != (u8)JFG_BOY_STATE_WALK) {
            ctrl->slide_flag_576 = 0;
        }
    }

    boyDispatchMoveState(obj, ctrl, stick_mag, stick_yaw, dt_f);

    if ((ctrl->move_state != (u8)JFG_BOY_STATE_FALL) && (ctrl->jet_active_mask != 0)) {
        if ((ctrl->move_state != (u8)JFG_BOY_STATE_DEAD) &&
            (ctrl->move_state != (u8)JFG_BOY_STATE_SWIM)) {
            ctrl->jet_fuel_594 = 0.0f;
        }
        ctrl->jet_active_mask = 0;
    }

    if (ctrl->move_state == (u8)JFG_BOY_STATE_SWIM) {
        ctrl->swim_flag_53C = 1;
    } else if (ctrl->move_state != (u8)JFG_BOY_STATE_FALL) {
        ctrl->swim_flag_53C = 0;
    }

    boyDecrementS8Timer(&ctrl->recoil_timer_1F6, dt);

    if (allweaponsCheat != 0U) {
        char_state->weapon_count = JFG_BOY_ALL_WEAPONS_COUNT;
        char_state->weapon_mask = JFG_BOY_ALL_WEAPONS_MASK;
    }

    if (((char_state->weapon_mask & JFG_BOY_JETPACK_WEAPON_BIT) != 0U) &&
        (jfgB23PlayerHasItem(ctrl->player_id, ctrl->char_slot, JFG_BOY_JETPACK_ITEM_ID) == 0)) {
        jfgB23PlayerCollectedItem(ctrl->player_id, ctrl->char_slot, JFG_BOY_JETPACK_ITEM_ID);
    }

    ctrl->flags_540 &= JFG_BOY_FLAG540_CLEAR_SPIN;
    if ((s32)char_state->weapon_count >= 2) {
        boyUpdateWeaponSelection(obj, ctrl, char_state);
    }

    jfgB23BoycontrolStep17(obj, ctrl, stick_mag, dt_f);
    jfgB23BoycontrolStep18(obj, ctrl, dt_f);
    controlSquashCheckPost(obj, ctrl, dt);

    if (ctrl->crush_state < 4) {
        mode = ctrl->move_state;
        if ((mode == (u8)JFG_BOY_STATE_IDLE) ||
            (mode == (u8)JFG_BOY_STATE_AIM_LOCK) ||
            (mode == (u8)JFG_BOY_STATE_JETPACK)) {
            controlHangOK(obj, ctrl, stick_mag, (f32)stick_yaw, jfgB23GetLedgeParamsOpaque());
        } else if (mode == (u8)JFG_BOY_STATE_FALL) {
            controlGrabOK(
                obj,
                ctrl,
                jfgB23F32ToS32Bits(stick_mag),
                (s32)stick_yaw,
                jfgB23GetLedgeParamsOpaque()
            );
        }
    }

    mode = ctrl->move_state;
    if ((mode != (u8)JFG_BOY_STATE_AIM_LOCK) &&
        (mode != (u8)JFG_BOY_STATE_JETPACK) &&
        (mode != (u8)JFG_BOY_STATE_FALL) &&
        (mode != (u8)JFG_BOY_STATE_SLIDE)) {
        boycontrol_step_19(obj, ctrl, dt);
    }

    if (ctrl->shield_obj != NULL) {
        switch (ctrl->move_state) {
        case JFG_BOY_STATE_RUN:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_BOY_SHIELD_SCALE_RUN,
                JFG_BOY_SHIELD_RATE_RUN,
                JFG_BOY_SHIELD_TIMER_RUN
            );
            break;
        case JFG_BOY_STATE_SWIM:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_BOY_SHIELD_SCALE_RUN,
                JFG_BOY_SHIELD_RATE_RUN,
                JFG_BOY_SHIELD_TIMER_DEFAULT
            );
            break;
        case JFG_BOY_STATE_WALK:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_BOY_SHIELD_SCALE_DEFAULT,
                JFG_BOY_SHIELD_RATE_WALK,
                JFG_BOY_SHIELD_TIMER_DEFAULT
            );
            break;
        default:
            invincibilityShieldTransform(
                ctrl->shield_obj,
                JFG_BOY_SHIELD_SCALE_DEFAULT,
                JFG_BOY_SHIELD_SCALE_DEFAULT,
                JFG_BOY_SHIELD_TIMER_DEFAULT
            );
            break;
        }
    }

    boycontrol_step_3(obj, ctrl, dt);

    /* Bit 6 of the big-endian u32 flags word at 0x540 corresponds to flags_543 & 0x40. */
    if ((ctrl->flags_543 & JFG_BOY_FLAG543_JET_HIDE) != 0U) {
        s16 *cursor = jfgB23GetBoneOverrideCursor();

        cursor[0] = JFG_BOY_BONE_HIDE_X;
        cursor[1] = JFG_BOY_BONE_HIDE_SCALE;
        cursor[2] = JFG_BOY_BONE_HIDE_Y;
        cursor[3] = JFG_BOY_BONE_HIDE_SCALE;
        cursor[4] = JFG_BOY_BONE_HIDE_Z;
        cursor[5] = JFG_BOY_BONE_HIDE_SCALE;
        jfgB23SetBoneOverrideCursor(cursor + 6);
    }

    jfgB23BoycontrolStep13(obj, ctrl, dt);
    boyEmitDeformedBones(ctrl);

    if ((ctrl->slide_flag_576 != 0) ||
        ((ctrl->squash_active != 0U) &&
         ((ctrl->rig_active_mask & ctrl->rig->floor_mask) != 0U) &&
         ((obj->vel.x < -JFG_BOY_SLIDE_VEL_THRESHOLD) ||
          (obj->vel.x > JFG_BOY_SLIDE_VEL_THRESHOLD) ||
          (obj->vel.z < -JFG_BOY_SLIDE_VEL_THRESHOLD) ||
          (obj->vel.z > JFG_BOY_SLIDE_VEL_THRESHOLD)))) {
        const s32 *slide_flags = jfgB23GetSlideRuntimeFlagsTable();
        const JfgBoyLevelHeader *lvl = jfgB23GetLevelHeader();

        obj->runtime_flags |= slide_flags[lvl->slide_surface_idx];
        if (ctrl->slide_snd_handle == 0) {
            amSndPlay(JFG_BOY_SFX_SLIDE, &ctrl->slide_snd_handle);
        }
    } else {
        obj->runtime_flags &= ~JFG_BOY_RUNTIME_CLEAR_SLIDE;
        if (ctrl->slide_snd_handle != 0) {
            jfgB23SndStop(ctrl->slide_snd_handle);
        }
    }

    if ((ctrl->move_state == (u8)JFG_BOY_STATE_DEAD) ||
        (ctrl->cam_flags_10D != 0U) ||
        (ctrl->lock_flag_19F != 0U)) {
        obj->priority_9F = 3;
    } else {
        obj->priority_9F = 0;
    }

    boyUpdateModelAndLighting(obj, ctrl, char_state);

    weapon_event = controlUpdateWeapon(obj, ctrl, dt_f);
    throw_state = controlThrowWeapon(weapon_event);
    switch (throw_state) {
    case JFG_BOY_THROW_LOW:
        if (obj->anim_id == JFG_BOY_ANIM_THROW_LOW) {
            objAnimSetMove(obj, JFG_BOY_ANIM_THROW_LOW, 0.0f);
        } else {
            jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_THROW_LOW, 0.0f);
        }
        ctrl->throw_anim_timer = JFG_BOY_THROW_COOLDOWN_TICKS;
        break;
    case JFG_BOY_THROW_HIGH:
        if (obj->anim_id == JFG_BOY_ANIM_THROW_HIGH) {
            objAnimSetMove(obj, JFG_BOY_ANIM_THROW_HIGH, 0.0f);
        } else {
            jfgB23BoycontrolStep16(obj, ctrl, JFG_BOY_ANIM_THROW_HIGH, 0.0f);
        }
        ctrl->throw_anim_timer = JFG_BOY_THROW_COOLDOWN_TICKS;
        break;
    default:
        break;
    }

    if (gMod016_boycontrol_bss_5 != 0) {
        jfgB23ControlFireDummyShot(obj, ctrl);
    }

    controlUpdateJetFlames(
        obj,
        ctrl,
        JFG_BOY_JET_FLAME_BURN_FLAGS,
        JFG_BOY_JET_FLAME_IGNITE_FLAGS,
        dt
    );

    shadow = obj->shadow_58;
    shadow->water_y = ctrl->water_level;
    shadow->in_water = 0;
    if (shadow->ripple_flags != NULL) {
        *shadow->ripple_flags &= (u8)~JFG_BOY_RIPPLE_MOVING_BIT;
    }

    if ((ctrl->in_water == 1U) && (ctrl->water_depth < JFG_BOY_WADE_MAX_DEPTH)) {
        shadow->water_y = ctrl->water_level;
        shadow->in_water = 1;
        if (shadow->ripple_flags != NULL) {
            if ((ctrl->forward_vel < -JFG_BOY_SLIDE_VEL_THRESHOLD) ||
                (ctrl->forward_vel > JFG_BOY_SLIDE_VEL_THRESHOLD) ||
                (ctrl->side_vel < -JFG_BOY_SLIDE_VEL_THRESHOLD) ||
                (ctrl->side_vel > JFG_BOY_SLIDE_VEL_THRESHOLD)) {
                *shadow->ripple_flags |= JFG_BOY_RIPPLE_MOVING_BIT;
            }
        }
    }

    wakeUpdateRipple(obj, dt);
    partUpdateTriggers(obj, dt);

    if (ctrl->jet_active_mask != 0) {
        if (ctrl->jet_snd_handle == 0) {
            amSndPlay(JFG_BOY_SFX_JETPACK, &ctrl->jet_snd_handle);
        }
    } else if (ctrl->jet_snd_handle != 0) {
        jfgB23SndStop(ctrl->jet_snd_handle);
    }

    rumble_strength = (dt != 0) ? ((s32)ctrl->rumble_strength / dt) : 0;
    jfgB23ControlSetRumble(
        ctrl->player_id,
        gMod016_boycontrol_bss_1,
        gMod016_boycontrol_bss_2,
        weapon_event,
        rumble_strength
    );
    ctrl->rumble_strength = 0;
}
