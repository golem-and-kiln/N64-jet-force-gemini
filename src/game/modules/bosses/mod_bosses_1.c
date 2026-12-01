/* Mantis boss dynamic lighting/fog controller and boy-boss player controller. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b00.h"

void mantisLightingInit(void) {
    JfgMantisLightDesc light_desc = {0};

    light_desc.light_type = JFG_MANTIS_LIGHT_TYPE;
    light_desc.falloff_mode = JFG_MANTIS_LIGHT_FALLOFF;
    light_desc.flags = JFG_MANTIS_LIGHT_FLAGS;
    light_desc.joint_idx = -1;
    light_desc.radius = JFG_MANTIS_LIGHT_RADIUS;
    light_desc.cylinder_height = JFG_MANTIS_LIGHT_RADIUS;
    light_desc.colour_cycle_id = -1;
    light_desc.rot_x_hi = 0U;
    light_desc.rot_y_hi = JFG_MANTIS_LIGHT_ROT_Y_HI;

    jfgMantisSetLight(addObjectLight(0, &light_desc));
    gMod039_mantislightinggetfog_bss_2 = 0;
    jfgMantisSetTimer(0.0f);
    mantisLightingUpdate(0);
}

void mantisLightingFree(void) {
    OpaquePtr light = jfgMantisGetLight();

    if (light != NULL) {
        killLight(light);
        jfgMantisSetLight(NULL);
    }
}

void mantisLightingUpdate(s32 delta_ticks) {
    const JfgMantisLightKeyframe *keyframes = jfgMantisKeyframes();
    f32 elapsed = jfgMantisGetTimer() + ((f32)delta_ticks / JFG_MANTIS_TICK_RATE_HZ);
    s32 key_idx = gMod039_mantislightinggetfog_bss_2;
    const JfgMantisLightKeyframe *cur = &keyframes[key_idx];
    const JfgMantisLightKeyframe *next;
    f32 blend_t;
    OpaquePtr light;

    jfgMantisSetTimer(elapsed);

    if (cur->duration <= elapsed) {
        do {
            elapsed -= cur->duration;
            key_idx++;
            cur++;
            if (cur->duration == 0.0f) {
                key_idx = 0;
                cur = &keyframes[0];
            }
        } while (cur->duration <= elapsed);

        jfgMantisSetTimer(elapsed);
        gMod039_mantislightinggetfog_bss_2 = key_idx;
    }

    blend_t = elapsed / cur->duration;
    next = (cur[1].duration == 0.0f) ? &keyframes[0] : (cur + 1);

    gMod039_mantislightinggetfog_bss_3 =
        (s32)(cur->track_fade_r + ((next->track_fade_r - cur->track_fade_r) * blend_t));
    gMod039_mantislightinggetfog_bss_4 =
        (s32)(cur->track_fade_g + ((next->track_fade_g - cur->track_fade_g) * blend_t));
    gMod039_mantislightinggetfog_bss_5 =
        (s32)(cur->track_fade_b + ((next->track_fade_b - cur->track_fade_b) * blend_t));
    gMod039_mantislightinggetfog_bss_6 =
        (s32)(cur->fog_r + ((next->fog_r - cur->fog_r) * blend_t));
    gMod039_mantislightinggetfog_bss_7 =
        (s32)(cur->fog_g + ((next->fog_g - cur->fog_g) * blend_t));
    gMod039_mantislightinggetfog_bss_8 =
        (s32)(cur->fog_b + ((next->fog_b - cur->fog_b) * blend_t));
    gMod039_mantislightinggetfog_bss_9 =
        (s32)(cur->fog_near + ((next->fog_near - cur->fog_near) * blend_t));
    gMod039_mantislightinggetfog_bss_10 =
        (s32)(cur->fog_far + ((next->fog_far - cur->fog_far) * blend_t));

    light = jfgMantisGetLight();
    if (light != NULL) {
        s32 light_r = (s32)(cur->light_r + ((next->light_r - cur->light_r) * blend_t));
        s32 light_g = (s32)(cur->light_g + ((next->light_g - cur->light_g) * blend_t));
        s32 light_b = (s32)(cur->light_b + ((next->light_b - cur->light_b) * blend_t));
        s32 light_intensity =
            (s32)(cur->light_intensity + ((next->light_intensity - cur->light_intensity) * blend_t));

        changeLightColour(
            light,
            (s8)(light_r & JFG_MANTIS_BYTE_MASK),
            (s8)(light_g & JFG_MANTIS_BYTE_MASK),
            (s8)(light_b & JFG_MANTIS_BYTE_MASK)
        );
        changeLightIntensity(light, light_intensity & JFG_MANTIS_BYTE_MASK);
    }
}

void mantisLightingGetFog(s16 *fog_near, s16 *fog_far, BytePtr fog_r, BytePtr fog_g, BytePtr fog_b) {
    *fog_near = (s16)gMod039_mantislightinggetfog_bss_9;
    *fog_far = (s16)gMod039_mantislightinggetfog_bss_10;
    *fog_r = (u8)gMod039_mantislightinggetfog_bss_6;
    *fog_g = (u8)gMod039_mantislightinggetfog_bss_7;
    *fog_b = (u8)gMod039_mantislightinggetfog_bss_8;
}

void mantisLightingGetTrackFade(s32 *fade_r, s32 *fade_g, s32 *fade_b) {
    *fade_r = gMod039_mantislightinggetfog_bss_3;
    *fade_g = gMod039_mantislightinggetfog_bss_4;
    *fade_b = gMod039_mantislightinggetfog_bss_5;
}

static void boyBossClampVelocities(JfgBossActorObj *actor, JfgBossPlayerCtrl *ctrl) {
    if (ctrl->gravity_y_04 != 0.0f) {
        ctrl->gravity_y_04 = 0.0f;
    }
    if (actor->vel.x < -JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.x = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.x > JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.x = JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.y < -JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.y = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.y > JFG_BOSS_VEL_CLAMP_Y_MAX) {
        actor->vel.y = JFG_BOSS_VEL_CLAMP_Y_MAX;
    }
    if (actor->vel.z < -JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.z = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (actor->vel.z > JFG_BOSS_VEL_CLAMP_XY) {
        actor->vel.z = JFG_BOSS_VEL_CLAMP_XY;
    }
    if (ctrl->speed_08 < -JFG_BOSS_VEL_CLAMP_XY) {
        ctrl->speed_08 = -JFG_BOSS_VEL_CLAMP_XY;
    }
    if (ctrl->speed_08 > JFG_BOSS_VEL_CLAMP_XY) {
        ctrl->speed_08 = JFG_BOSS_VEL_CLAMP_XY;
    }
}

static void boyBossUpdateWeapons(
    JfgBossActorObj *actor,
    JfgBossPlayerCtrl *ctrl,
    JfgBossCharState *char_state
) {
    const u32 *mode_keys = jfgBossControlModeKeys();
    u8 prev_weapon;

    if (char_state->weapon_count_6f < 2U) {
        return;
    }

    prev_weapon = char_state->current_weapon;
    if (((s32)prev_weapon != (s32)ctrl->selected_weapon_585) && (disablejoy == 0)) {
        jfgBossSelectWeapon(actor, ctrl, (s32)ctrl->selected_weapon_585);
    } else if ((mode_keys[1] & (u32)controlDkeys) != 0U) {
        jfgBossSelectNextWeapon(actor, ctrl);
    } else if ((mode_keys[2] & (u32)controlDkeys) != 0U) {
        jfgBossSelectPrevWeapon(actor, ctrl);
    } else {
        const u32 *quick_keys = jfgBossQuickWeaponKeys();
        JfgBossGameState *game = mainGetGame();
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < JFG_BOSS_QUICK_WEAPON_COUNT; slot_idx++) {
            if ((quick_keys[slot_idx] & (u32)controlDkeys) != 0U) {
                if (jfgBossSelectQuickWeapon(actor, ctrl, (s32)game->quick_weapons[slot_idx]) != 0) {
                    break;
                }
            }
        }
    }

    if (prev_weapon != char_state->current_weapon) {
        ctrl->weapon_fire_delay = 0;
        ctrl->burst_delay_53d = 0;
        ctrl->selected_weapon_585 = (s8)char_state->current_weapon;
    }
}

void boyBossControl(s16 *obj_raw, s32 delta_ticks) {
    OpaquePtr actor_opaque = obj_raw;
    JfgBossActorObj *actor = actor_opaque;
    JfgBossPlayerCtrl *ctrl = actor->ctrl;
    JfgBossCharState *char_state = mainGetGameCharacter((s32)ctrl->player_id, (s32)ctrl->char_slot);
    f32 delta_frames = (f32)delta_ticks;
    s32 step_mode;
    s32 throw_result;

    jfgBoySetTiltCursor(&ctrl->tilt_list_240[0]);
    actor->active_flag_84 = 0;
    ctrl->aim_timer_1f4 = JFG_BOSS_AIM_TIMER_INIT;
    ctrl->aim_timer_1f8 = 0;

    if ((ctrl->zoom_disabled != 0U) || (ctrl->move_state == JFG_BOSS_MOVE_STATE_DEAD)) {
        controlDisableJoypad(1);
    }

    if (ctrl->move_state == JFG_BOSS_MOVE_STATE_DEAD) {
        s16 pitch = ctrl->aim_pitch;

        ctrl->aim_pitch = (s16)(pitch - (pitch >> 2));
        ctrl->tilt_timer_19c = (s8)(ctrl->tilt_timer_19c - (delta_ticks << JFG_BOSS_TILT_STEP_SHIFT));
        if (ctrl->tilt_timer_19c < 0) {
            ctrl->tilt_timer_19c = 0;
        }
    } else {
        s16 pitch = ctrl->aim_pitch;

        ctrl->move_state = (u8)(ctrl->move_state | JFG_BOSS_MOVE_STATE_MASK);
        if ((pitch < -JFG_BOSS_AIM_PITCH_DEADZONE) || (pitch >= (JFG_BOSS_AIM_PITCH_DEADZONE + 1))) {
            ctrl->tilt_timer_19c = (s8)(ctrl->tilt_timer_19c + (delta_ticks << JFG_BOSS_TILT_STEP_SHIFT));
            if (ctrl->tilt_timer_19c >= (JFG_BOSS_TILT_TIMER_MAX + 1)) {
                ctrl->tilt_timer_19c = JFG_BOSS_TILT_TIMER_MAX;
            }
        } else {
            ctrl->tilt_timer_19c = (s8)(ctrl->tilt_timer_19c - (delta_ticks << JFG_BOSS_TILT_STEP_SHIFT));
            if (ctrl->tilt_timer_19c < 0) {
                ctrl->tilt_timer_19c = 0;
            }
        }
    }

    if (ctrl->move_state != JFG_BOSS_MOVE_STATE_JUMP) {
        ctrl->jump_start_y = actor->pos.y;
    }

    gMod050_boybosscontrol_bss_2 = (s16)ctrl->weapon_cooldown_577;

    if (ctrl->hit_stun_timer_56b != 0) {
        controlDisableJoypad(1);
        ctrl->hit_stun_timer_56b = (s8)(ctrl->hit_stun_timer_56b - delta_ticks);
        if (ctrl->hit_stun_timer_56b < 0) {
            ctrl->hit_stun_timer_56b = 0;
        }
    }

    if (ctrl->weapon_cooldown_577 != 0) {
        controlDisableJoypad(1);
        ctrl->weapon_cooldown_577 = (s8)(ctrl->weapon_cooldown_577 - delta_ticks);
        if (ctrl->weapon_cooldown_577 < 0) {
            ctrl->weapon_cooldown_577 = 0;
        }
    }

    controlReadJoypad((s32)ctrl->player_id);
    controlMakeGravity(ctrl);
    boyBossClampVelocities(actor, ctrl);

    if ((actor->hitbox->hp < JFG_BOSS_DEAD_HP_THRESHOLD) &&
        (ctrl->move_state != JFG_BOSS_MOVE_STATE_DEAD)) {
        if (invulnerabilityCheat != 0U) {
            actor->hitbox->hp = JFG_BOSS_INVULN_HP_VALUE;
        } else {
            actor->hitbox->hp = 0;
            amTunePlay(JFG_BOSS_DEATH_TUNE_ID);
            ctrl->move_state = JFG_BOSS_MOVE_STATE_DEAD;
            controlKeys = 0;
            controlDkeys = 0;
            ctrl->burst_delay_53d = 0;
            frontSetInstrumentsHide(1);
            controlEmptyPlayersHand(actor);
            controlClearAimlocks(ctrl);
            jfgBoyCallStep6(obj_raw, ctrl, JFG_BOSS_BOY_ANIM_DEAD);
        }
        ctrl->tilt_timer_19c = 0;
    }

    step_mode = (s32)(ctrl->move_state & (u8)(~JFG_BOSS_MOVE_STATE_MASK));
    switch (step_mode) {
    case JFG_BOSS_STEP_MODE_GROUND:
        jfgBoyCallStep1(obj_raw, ctrl, delta_frames);
        break;
    case JFG_BOSS_STEP_MODE_AIR:
        jfgBoyCallStep2(obj_raw, ctrl, delta_frames);
        break;
    case JFG_BOSS_STEP_MODE_DEAD:
        jfgBoyCallStep3(obj_raw, ctrl, delta_frames);
        break;
    default:
        break;
    }

    if (ctrl->recoil_timer_1f6 != 0) {
        ctrl->recoil_timer_1f6 = (s8)(ctrl->recoil_timer_1f6 - delta_ticks);
        if (ctrl->recoil_timer_1f6 < 0) {
            ctrl->recoil_timer_1f6 = 0;
        }
    }

    if (allweaponsCheat != 0U) {
        char_state->weapon_count_6f = JFG_BOSS_CHEAT_WEAPONS_COUNT;
        char_state->weapon_mask = JFG_BOSS_CHEAT_WEAPONS_MASK;
    }

    ctrl->flags_540 = (u8)((u32)ctrl->flags_540 & JFG_BOSS_FLAG540_CLEAR_SPIN);
    boyBossUpdateWeapons(actor, ctrl, char_state);

    jfgBoyCallStep7(obj_raw, ctrl, delta_frames);
    jfgBoyCallStep8(obj_raw, ctrl, delta_frames);

    if (ctrl->shield_obj_5bc != NULL) {
        if ((ctrl->move_state & (u8)(~JFG_BOSS_MOVE_STATE_MASK)) == JFG_BOSS_STEP_MODE_SHIELD_ALT) {
            invincibilityShieldTransform(
                ctrl->shield_obj_5bc,
                JFG_BOSS_SHIELD_SCALE_X,
                JFG_BOSS_SHIELD_SCALE_ALT_Y,
                JFG_BOSS_SHIELD_TIMER
            );
        } else {
            invincibilityShieldTransform(
                ctrl->shield_obj_5bc,
                JFG_BOSS_SHIELD_SCALE_X,
                JFG_BOSS_SHIELD_SCALE_STD_Y,
                JFG_BOSS_SHIELD_TIMER
            );
        }
    }

    if (deformedchars != 0U) {
        const s32 *src_indices = jfgBoyDeformedJointIndices();
        const f32 *src_scales = jfgBoyDeformedJointScales();
        s32 joint_indices[JFG_BOSS_DEFORMED_JOINT_COUNT];
        f32 joint_scales[JFG_BOSS_DEFORMED_JOINT_COUNT];
        s16 *tilt_cursor = jfgBoyGetTiltCursor();
        s32 idx;

        for (idx = 0; idx < JFG_BOSS_DEFORMED_JOINT_COUNT; idx++) {
            joint_indices[idx] = src_indices[idx];
            joint_scales[idx] = src_scales[idx];
        }

        for (idx = JFG_BOSS_DEFORMED_JOINT_COUNT - 1; idx >= 0; idx--) {
            u16 q15_scale = (u16)(u32)(joint_scales[idx] * JFG_BOSS_Q15_SCALE);
            s16 joint_base = (s16)(joint_indices[idx] * 6);

            *tilt_cursor++ = (s16)(joint_base | JFG_BOSS_TILT_SCALE_FLAG);
            *tilt_cursor++ = (s16)q15_scale;
            *tilt_cursor++ = (s16)((joint_base + 2) | JFG_BOSS_TILT_SCALE_FLAG);
            *tilt_cursor++ = (s16)q15_scale;
            *tilt_cursor++ = (s16)((joint_base + 4) | JFG_BOSS_TILT_SCALE_FLAG);
            *tilt_cursor++ = (s16)q15_scale;
        }

        jfgBoySetTiltCursor(tilt_cursor);
    }

    {
        s16 *tilt_cursor = jfgBoyGetTiltCursor();

        *tilt_cursor++ = JFG_BOSS_TILT_END_MARKER;
        jfgBoySetTiltCursor(tilt_cursor);
    }

    {
        JfgBossModelInstance *inst = actor->model_slots[actor->model_idx];

        if ((inst != NULL) && (inst->needs_update != 0)) {
            JfgBossModelHeader *model_hdr = inst->model;
            s32 gun_active;
            f32 shadow_height;

            jfgBossAnimModel(inst, model_hdr, actor);
            gun_active = objMakeGunMtx(
                actor,
                inst,
                model_hdr,
                (s32)char_state->current_weapon,
                &ctrl->gun_mtx_78[0],
                &ctrl->barrel_pos.x,
                &ctrl->barrel_pos.y,
                &ctrl->barrel_pos.z
            );
            ctrl->flags_540 = (u8)((((u32)gun_active << 2) & JFG_BOSS_FLAG540_GUN_MTX) |
                                   (ctrl->flags_540 & JFG_BOSS_FLAG540_CLEAR_GUN));
            lightObject(actor, inst, actor->light_state, inst->matrices[inst->buf_idx]);
            if (model_hdr->tex_anim_count > 0U) {
                objAnimTextures(actor, model_hdr, inst, (s32)inst->needs_update);
            }
            inst->needs_update = 0;
            shadow_height = (inst->bounds_70->top_y + JFG_BOSS_SHADOW_HEIGHT_PAD) - actor->pos.y;
            if (shadow_height >= JFG_BOSS_SHADOW_MAX_HEIGHT) {
                shadow_height = gMod050_boybosscontrol_data_3;
            }
            actor->shadow->height_q = (s8)(s32)(shadow_height * JFG_BOSS_SHADOW_SCALE);
        }
    }

    throw_result = controlThrowWeapon(controlUpdateWeapon(actor, ctrl, delta_frames));
    switch (throw_result) {
    case 1:
        if (actor->anim_id == JFG_BOSS_BOY_ANIM_THROW_1) {
            objAnimSetFrame(actor, 0.0f);
        } else {
            jfgBoyCallStep6(obj_raw, ctrl, JFG_BOSS_BOY_ANIM_THROW_1);
        }
        ctrl->weapon_cooldown_577 = JFG_BOSS_WEAPON_COOLDOWN_TICKS;
        break;
    case 2:
        if (actor->anim_id == JFG_BOSS_BOY_ANIM_THROW_2) {
            objAnimSetFrame(actor, 0.0f);
        } else {
            jfgBoyCallStep6(obj_raw, ctrl, JFG_BOSS_BOY_ANIM_THROW_2);
        }
        ctrl->weapon_cooldown_577 = JFG_BOSS_WEAPON_COOLDOWN_TICKS;
        break;
    default:
        break;
    }

    partUpdateTriggers(actor, delta_ticks);

    if ((controlDkeys & JFG_BOSS_DKEY_CLEAR_AIMLOCKS) != 0) {
        if (ctrl->aimlock_slots[JFG_BOSS_AIMLOCK_SLOT_COUNT - 1] != NULL) {
            s32 slot_idx;

            for (slot_idx = JFG_BOSS_AIMLOCK_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
                JfgBossAimlockEntry *entry = ctrl->aimlock_slots[slot_idx];

                if (entry != NULL) {
                    entry->active_flags[ctrl->player_id] = 0U;
                    ctrl->aimlock_slots[slot_idx] = NULL;
                }
            }
        }
    }
}
