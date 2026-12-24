/* Jet Force Gemini hoovertank controller: handles fuel collection, hover physics, gem vacuuming, takeoff, and FX/audio. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b03.h"

static void hoovertankUpdateCone(
    JfgHooverConeEffect *cone,
    u8 *spin_angle,
    s16 thruster_level,
    s32 delta_frames
) {
    u8 next_spin;
    s16 tex_angle;
    s32 cone_len;

    if (cone == NULL) {
        return;
    }

    next_spin = (u8)(*spin_angle + (delta_frames * 0x10));
    *spin_angle = next_spin;
    tex_angle = (s16)((u16)next_spin << 8);
    cone_len = ((mathSin((u32)(s32)tex_angle) + 0x18000) *
                (((s32)cone->length * (s32)thruster_level) >> 8)) >> 16;
    fxMakeConeTextureCoords(cone, tex_angle);
    fxMakeConeLength(cone, (s16)cone_len, (s32)thruster_level);
}

static void hoovertankUpdateVelocityAndTilt(
    JfgHooverObj *tank,
    Wave5ModsSmallJfgHooverTankState *state,
    s32 delta_frames
) {
    f32 delta_f = (f32)delta_frames;
    s32 horiz_tilt;
    s32 vert_tilt;
    s32 target_tilt;
    s32 i;

    if ((state->thrust_flags & JFG_HOOVERTANK_THRUST_FWD) != 0U) {
        if (state->horiz_speed < JFG_HOOVERTANK_HORIZ_SPEED_MAX) {
            state->horiz_speed += gMod106_hoovertankfree_data_2 * delta_f;
            if (state->horiz_speed > JFG_HOOVERTANK_HORIZ_SPEED_MAX) {
                state->horiz_speed = JFG_HOOVERTANK_HORIZ_SPEED_MAX;
            }
        }
    } else {
        state->horiz_speed *= Powerf(gMod106_hoovertankfree_data_3, delta_frames);
        if ((gMod106_hoovertankfree_data_4 < state->horiz_speed) &&
            (state->horiz_speed < gMod106_hoovertankfree_data_5)) {
            state->horiz_speed = 0.0f;
        }
    }

    tank->vel.x = -(Sinf((u32)(s32)tank->rot.x) * state->horiz_speed);
    tank->vel.z = -(Cosf((s32)tank->rot.x) * state->horiz_speed);

    if ((state->thrust_flags & JFG_HOOVERTANK_THRUST_UP) != 0U) {
        if (state->vert_speed < JFG_HOOVERTANK_VERT_SPEED_MAX) {
            state->vert_speed += gMod106_hoovertankfree_data_6 * delta_f;
            if (state->vert_speed > JFG_HOOVERTANK_VERT_SPEED_MAX) {
                state->vert_speed = JFG_HOOVERTANK_VERT_SPEED_MAX;
            }
        }
        state->landed = 0U;
    } else {
        state->vert_speed *= Powerf(gMod106_hoovertankfree_data_7, delta_frames);
        if ((gMod106_hoovertankfree_data_8 < state->vert_speed) &&
            (state->vert_speed < gMod106_hoovertankfree_data_9)) {
            state->vert_speed = 0.0f;
            if ((state->thrust_flags & JFG_HOOVERTANK_THRUST_BRAKE) != 0U) {
                tank->vel.y *= Powerf(gMod106_hoovertankfree_data_10, delta_frames);
                if ((gMod106_hoovertankfree_data_11 < tank->vel.y) &&
                    (tank->vel.y < gMod106_hoovertankfree_data_12)) {
                    tank->vel.y = 0.0f;
                }
            } else if (state->landed == 0U) {
                if (tank->vel.y > 0.0f) {
                    tank->vel.y *= Powerf(gMod106_hoovertankfree_data_13, delta_frames);
                }
                tank->vel.y -= gMod106_hoovertankfree_data_14;
                if (tank->vel.y < JFG_HOOVERTANK_VEL_Y_MIN) {
                    tank->vel.y = JFG_HOOVERTANK_VEL_Y_MIN;
                }
            }
        }
    }

    if (state->boost_timer != 0U) {
        s32 rem = (s32)state->boost_timer - delta_frames;
        state->boost_timer = (u8)rem;
        if ((rem & 0xFF) == 0) {
            state->boost_timer = 0U;
            state->thrust_flags &= (u8)~(JFG_HOOVERTANK_THRUST_FWD | JFG_HOOVERTANK_THRUST_UP);
        }
    }

    if (state->vert_speed != 0.0f) {
        if (tank->vel.y < 0.0f) {
            tank->vel.y *= Powerf(gMod106_hoovertankfree_data_15, delta_frames);
        }
        tank->vel.y += state->vert_speed;
        if (tank->vel.y > JFG_HOOVERTANK_VEL_Y_MAX) {
            tank->vel.y = JFG_HOOVERTANK_VEL_Y_MAX;
        }
    }

    horiz_tilt = (s32)(state->horiz_speed * gMod106_hoovertankfree_data_16);
    vert_tilt = (s32)(state->vert_speed * JFG_HOOVERTANK_VERT_TILT_SCALE);
    if (horiz_tilt < vert_tilt) {
        horiz_tilt = -vert_tilt;
    }

    target_tilt = -horiz_tilt;
    for (i = 0; i < delta_frames; i++) {
        tank->rot.y = (s16)(tank->rot.y + (mathDiffAngle((s32)tank->rot.y, target_tilt) >> 4));
    }
}

static void hoovertankStepGroundCollision(
    JfgHooverObj *tank,
    Wave5ModsSmallJfgHooverTankState *state,
    Vec3f *prev_pos,
    f32 delta_f
) {
    f32 poly_radius = JFG_HOOVERTANK_POLY_RADIUS;
    JfgHooverTrackHit track_hit;

    objMoveXYZ(tank, tank->vel.x * delta_f, tank->vel.y * delta_f, tank->vel.z * delta_f);
    jfgHooverTrackMakePolylist(prev_pos, &tank->pos, &poly_radius);

    if ((jfgHooverTrackGetIntersect(
             tank,
             prev_pos,
             &tank->pos,
             poly_radius,
             JFG_HOOVERTANK_INTERSECT_FLAGS,
             &track_hit
         ) != 0) &&
        ((track_hit.hit_flags & JFG_HOOVERTANK_HIT_GROUND_BIT) != 0U)) {
        f32 cam_dist = camDistance(tank->pos.x, tank->pos.y, tank->pos.z);
        JfgHooverDustSetup dust_setup;
        JfgHooverObj *dust_obj;

        if (cam_dist < gMod106_hoovertankfree_data_17) {
            f32 shake_amp = -(tank->vel.y * gMod106_hoovertankfree_data_18);
            if (cam_dist > JFG_HOOVERTANK_SHAKE_FALLOFF_MIN) {
                shake_amp *= (gMod106_hoovertankfree_data_17 - cam_dist) / JFG_HOOVERTANK_SHAKE_FALLOFF_DIV;
            }
            camStartShake(0, 0.0f, 0.0f, JFG_HOOVERTANK_SHAKE_DECAY_SEC, (s32)shake_amp);
        }

        jfgHooverPlaySoundXYZ(JFG_HOOVERTANK_SFX_LAND, &tank->pos, 4U, NULL);

        dust_setup.type_id = JFG_HOOVERTANK_SPAWN_DUST_RING;
        dust_setup.size_flags = 0U;
        dust_setup.pos_x = (s16)(s32)tank->pos.x;
        dust_setup.pos_y = (s16)(s32)(tank->pos.y + 4.0f);
        dust_setup.pos_z = (s16)(s32)tank->pos.z;
        dust_setup.rot_x = 0;
        dust_setup.rot_y = -0x4000;
        dust_setup.rot_z = 0x2D;
        dust_setup.scale = 1.0f;
        dust_obj = jfgHooverSetupObject(&dust_setup);
        if (dust_obj != NULL) {
            dust_obj->rom_def = NULL;
        }

        state->landed = 1U;
        tank->vel.y = 0.0f;
    }
}

static f32 hoovertankVacuumGems(
    JfgHooverObj *tank,
    Wave5ModsSmallJfgHooverTankState *state,
    s32 delta_frames
) {
    s32 obj_idx = 0;
    s32 obj_count = 0;
    BytePtr *obj_list = objGetObjList(&obj_idx, &obj_count);
    f32 target_charge = 0.0f;

    if (state->mode != JFG_HOOVERTANK_MODE_IDLE) {
        return target_charge;
    }

    for (; obj_idx < obj_count; obj_idx++) {
        JfgHooverObj *cand = jfgHooverObjFromBytePtr(obj_list[obj_idx]);
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist_sq;

        if (cand->obj_type != JFG_HOOVERTANK_OBJ_GEM) {
            continue;
        }

        dx = cand->pos.x - state->intake_pos.x;
        dy = cand->pos.y - state->intake_pos.y;
        dz = cand->pos.z - state->intake_pos.z;
        dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

        if (dist_sq < JFG_HOOVERTANK_GEM_COLLECT_DSQ) {
            objFreeObject(cand);
            amSndPlay(JFG_HOOVERTANK_SFX_GEM_COLLECT, NULL);
            state->fuel = (s16)(state->fuel + JFG_HOOVERTANK_GEM_FUEL_STEP);
            if (state->fuel > JFG_HOOVERTANK_FUEL_MAX) {
                state->fuel = JFG_HOOVERTANK_FUEL_MAX;
            }
        } else if (dist_sq < JFG_HOOVERTANK_GEM_PULL_DSQ) {
            f32 dist = sqrtf(dist_sq);
            f32 pull_speed = (dist * gMod106_hoovertankfree_data_19) + JFG_HOOVERTANK_GEM_BASE_SPEED;
            JfgHooverPhysState *phys;
            f32 dir_dot;

            if (dist > 0.0f) {
                dx /= dist;
                dy /= dist;
                dz /= dist;
            }

            phys = cand->phys_state;
            dir_dot = (state->intake_dir.x * dx) +
                      (state->intake_dir.y * dy) +
                      (state->intake_dir.z * dz);

            if (phys != NULL) {
                f32 blend = 0.0f;
                f32 speed = 0.0f;
                s32 pull_active = 0;

                if (dist < JFG_HOOVERTANK_GEM_CLOSE_DIST) {
                    speed = pull_speed;
                    blend = 1.0f - Powerf(gMod106_hoovertankfree_data_20, delta_frames);
                    pull_active = 1;
                } else if (dir_dot > JFG_HOOVERTANK_GEM_CONE_DOT) {
                    speed = pull_speed * dir_dot;
                    blend = 1.0f - Powerf(JFG_HOOVERTANK_GEM_CONE_DAMP, delta_frames);
                    pull_active = 1;
                }

                if (pull_active != 0) {
                    target_charge = 1.0f;
                    phys->flags &= (u8)~0x02U;
                    cand->vel.x += ((-dx * speed) - cand->vel.x) * blend;
                    cand->vel.y += ((-dy * speed) - cand->vel.y) * blend;
                    cand->vel.z += ((-dz * speed) - cand->vel.z) * blend;
                    phys->ignore_obj = tank;
                }
            }
        }
    }

    return target_charge;
}

static void hoovertankUpdateDayfactorAndTakeoff(
    Wave5ModsSmallJfgHooverTankState *state,
    s32 delta_frames
) {
    if (state->takeoff_timer == 0) {
        s16 displayed = state->displayed_fuel;
        s16 fuel_target = state->fuel;

        if (displayed < fuel_target) {
            displayed = (s16)(displayed + (delta_frames * 4));
            if (displayed > fuel_target) {
                displayed = fuel_target;
            }
        } else {
            displayed = (s16)(displayed - (delta_frames * 4));
            if (displayed < fuel_target) {
                displayed = fuel_target;
            }
        }

        state->displayed_fuel = displayed;
        dayfactor = ((s32)(displayed * 3 * 2048) / JFG_HOOVERTANK_FUEL_DIVISOR) + 0x100;
        if (displayed == JFG_HOOVERTANK_FUEL_MAX) {
            state->takeoff_timer = JFG_HOOVERTANK_TAKEOFF_DELAY;
            amTuneStop();
            amTunePlay(JFG_HOOVERTANK_TAKEOFF_TUNE);
        }
    } else if (state->mode != JFG_HOOVERTANK_MODE_LEAVING) {
        if (delta_frames < (s32)state->takeoff_timer) {
            state->takeoff_timer = (s16)(state->takeoff_timer - delta_frames);
            dayStopAtNoon();
        } else {
            state->displayed_fuel = (s16)(state->displayed_fuel - (delta_frames * 12));
            state->takeoff_timer = 1;
            if (state->displayed_fuel < 0) {
                s32 next_char;

                state->mode = JFG_HOOVERTANK_MODE_LEAVING;
                state->displayed_fuel = 0;
                next_char = mainGetNextCharacter();
                mainChangeLevel(JFG_HOOVERTANK_DEST_LEVEL, next_char, 0, frontGetMode(), 0, 0);
                amTuneSetFade(0.5f, 0);
            }
            dayfactor = (((s32)state->displayed_fuel * 0x1300) / JFG_HOOVERTANK_FUEL_DIVISOR) + 0x600;
        }
    }
}

static void hoovertankUpdateThrusterAndAudio(
    JfgHooverObj *tank,
    Wave5ModsSmallJfgHooverTankState *state,
    s32 delta_frames
) {
    s32 thruster_target;
    s32 i;

    if (state->too_high != 0U) {
        thruster_target = 0x80;
    } else if (state->thrust_flags == 0U) {
        thruster_target = 0;
    } else {
        thruster_target = 0xFF;
    }

    for (i = 0; i < delta_frames; i++) {
        s32 step = (thruster_target - (s32)state->thruster_level) >> 4;
        if (step == 0) {
            if (thruster_target < (s32)state->thruster_level) {
                step = -1;
            } else if ((s32)state->thruster_level < thruster_target) {
                step = 1;
            }
        }
        state->thruster_level = (s16)(state->thruster_level + step);
    }

    if (state->thruster_level != 0) {
        hoovertankUpdateCone(state->cone_left, &state->left_cone_spin, state->thruster_level, delta_frames);
        hoovertankUpdateCone(state->cone_right, &state->right_cone_spin, state->thruster_level, delta_frames);
    }

    if (state->displayed_fuel != 0) {
        if (state->engine_snd_handle == 0) {
            jfgHooverPlaySoundXYZ(JFG_HOOVERTANK_SFX_ENGINE, &tank->pos, 1U, &state->engine_snd_handle);
        }
        amSndSetPitchXYZ(
            jfgHooverSndHandleToOpaque(state->engine_snd_handle),
            ((((s32)state->displayed_fuel * 0x4B) / JFG_HOOVERTANK_FUEL_DIVISOR) + 0x4B) & 0xFF
        );
    } else if (state->engine_snd_handle != 0) {
        amSndStopXYZ(state->engine_snd_handle);
    }

    if ((state->landed != 0U) && (state->turn_rate != 0)) {
        if (state->turn_snd_handle == 0) {
            jfgHooverPlaySoundXYZ(JFG_HOOVERTANK_SFX_TURN, &tank->pos, 1U, &state->turn_snd_handle);
        }
        amSndSetPitchXYZ(
            jfgHooverSndHandleToOpaque(state->turn_snd_handle),
            ((s32)state->turn_rate + 0x46) & 0xFF
        );
    } else if (state->turn_snd_handle != 0) {
        amSndStopXYZ(state->turn_snd_handle);
    }

    if (state->thruster_level != 0) {
        if (state->thruster_snd_handle == 0) {
            jfgHooverPlaySoundXYZ(JFG_HOOVERTANK_SFX_THRUSTER, &tank->pos, 1U, &state->thruster_snd_handle);
        }
        amSndSetPitchXYZ(
            jfgHooverSndHandleToOpaque(state->thruster_snd_handle),
            ((((s32)state->thruster_level * 0x32) / 255) + 0x4B) & 0xFF
        );
    } else if (state->thruster_snd_handle != 0) {
        amSndStopXYZ(state->thruster_snd_handle);
    }
}

void hoovertankControl(OpaquePtr tank_raw, s32 delta_frames) {
    JfgHooverObj *tank = tank_raw;
    Wave5ModsSmallJfgHooverTankState *state = tank->state_ptr;
    OpaquePtr hit_players[JFG_HOOVERTANK_MAX_HIT_PLAYERS];
    Vec3f prev_pos;
    Vec3f local_intake;
    Vec3f local_dir;
    f32 target_charge;
    u8 mode;

    if (state->mode == JFG_HOOVERTANK_MODE_FREED) {
        objFreeObject(tank);
        dayfactor = 0;
        return;
    }

    if (state->fuel < JFG_HOOVERTANK_FUEL_MAX) {
        if (delta_frames < (s32)state->fuel) {
            state->fuel = (s16)(state->fuel - delta_frames);
        } else {
            state->fuel = 0;
        }
    }

    if (state->charge_effect == NULL) {
        state->charge_effect = chargeEffectCreate(
            JFG_HOOVERTANK_CHARGE_COUNT,
            2,
            4,
            JFG_HOOVERTANK_CHARGE_RADIUS,
            JFG_HOOVERTANK_CHARGE_RANGE
        );
    }

    if (state->cockpit_obj == NULL) {
        JfgHooverCockpitSetup cockpit_setup;
        JfgHooverObj *cockpit;

        cockpit_setup.type_id = JFG_HOOVERTANK_SPAWN_COCKPIT;
        cockpit_setup.size_val = 0x0A;
        cockpit_setup.setup_flags_03 = 0;
        cockpit_setup.pos_x = 0;
        cockpit_setup.pos_y = 0;
        cockpit_setup.pos_z = 0;
        cockpit = jfgHooverSetupObject(&cockpit_setup);
        state->cockpit_obj = cockpit;
        if (cockpit != NULL) {
            cockpit->rom_def = NULL;
        }
    }

    prev_pos = tank->pos;

    if (jfgHooverHitPlayer(&tank->pos, JFG_HOOVERTANK_DETECT_RADIUS, 1, hit_players) != 0) {
        mode = state->mode;
        if (mode < JFG_HOOVERTANK_MODE_LAUNCH) {
            state->thrust_flags = JFG_HOOVERTANK_THRUST_UP;
            if (mode != JFG_HOOVERTANK_MODE_CHASE) {
                state->mode = JFG_HOOVERTANK_MODE_CHASE;
                state->too_high = 0U;
                mode = JFG_HOOVERTANK_MODE_CHASE;
            }
        } else {
            state->thrust_flags = 0U;
        }
    } else {
        mode = state->mode;
        state->thrust_flags = 0U;
    }

    switch (mode) {
    case JFG_HOOVERTANK_MODE_INIT:
        state->mode = JFG_HOOVERTANK_MODE_IDLE;
        break;

    case JFG_HOOVERTANK_MODE_IDLE:
        if (state->turn_rate < JFG_HOOVERTANK_TURN_RATE_MAX) {
            state->turn_rate = (s8)(state->turn_rate + 1);
        }
        tank->rot.x = (s16)(tank->rot.x + (state->turn_rate * delta_frames));
        break;

    case JFG_HOOVERTANK_MODE_CHASE:
        if (state->turn_rate > 0) {
            state->turn_rate = (s8)(state->turn_rate - 1);
        }
        if (state->landed != 0U) {
            state->mode = JFG_HOOVERTANK_MODE_IDLE;
        } else {
            JfgHooverTrackHeightHit **height_hits = NULL;

            if (jfgHooverTrackGetHeights(
                    tank->pos.x,
                    tank->pos.z,
                    JFG_HOOVERTANK_TRACK_EXCLUDE,
                    &height_hits
                ) != 0) {
                f32 clearance = tank->pos.y - height_hits[0]->height;

                if (state->too_high != 0U) {
                    if (clearance < JFG_HOOVERTANK_HOVER_HEIGHT) {
                        state->too_high = 0U;
                    }
                } else if (clearance > JFG_HOOVERTANK_HOVER_HEIGHT) {
                    state->too_high = 1U;
                }
            }
        }
        if (state->too_high != 0U) {
            state->thrust_flags = 0U;
        }
        tank->rot.x = (s16)(tank->rot.x + (state->turn_rate * delta_frames));
        break;

    case JFG_HOOVERTANK_MODE_LAUNCH:
    case JFG_HOOVERTANK_MODE_LEAVING:
        if (state->turn_rate > 0) {
            state->turn_rate = (s8)(state->turn_rate - 1);
        }
        tank->rot.x = (s16)(tank->rot.x + (state->turn_rate * delta_frames));
        break;
    }

    hoovertankUpdateVelocityAndTilt(tank, state, delta_frames);

    if (state->landed == 0U) {
        hoovertankStepGroundCollision(tank, state, &prev_pos, (f32)delta_frames);
    }

    local_intake.x = 0.0f;
    local_intake.y = tank->scale * JFG_HOOVERTANK_INTAKE_OFFSET_Y;
    local_intake.z = tank->scale * JFG_HOOVERTANK_INTAKE_OFFSET_Z;
    pointListRPYTransform(1, &tank->rot, &local_intake, &state->intake_pos);
    state->intake_pos.x += tank->pos.x;
    state->intake_pos.y += tank->pos.y;
    state->intake_pos.z += tank->pos.z;

    local_dir.x = 0.0f;
    local_dir.y = 0.0f;
    local_dir.z = -1.0f;
    pointListRPYTransform(1, &tank->rot, &local_dir, &state->intake_dir);

    target_charge = hoovertankVacuumGems(tank, state, delta_frames);

    if (state->charge_effect != NULL) {
        state->charge_power += (target_charge - state->charge_power) *
                               (1.0f - Powerf(gMod106_hoovertankfree_data_21, delta_frames));
        chargeEffectSetPower(state->charge_effect, state->charge_power);
        chargeEffectUpdate(state->charge_effect, delta_frames);
    }

    hoovertankUpdateDayfactorAndTakeoff(state, delta_frames);

    if (state->cockpit_obj != NULL) {
        JfgHooverObj *cockpit = state->cockpit_obj;
        Vec3f local_cockpit;

        cockpit->rot = tank->rot;
        local_cockpit.x = 0.0f;
        local_cockpit.y = tank->scale * JFG_HOOVERTANK_COCKPIT_OFFSET_Y;
        local_cockpit.z = 0.0f;
        pointListRPYTransform(1, &tank->rot, &local_cockpit, &cockpit->pos);
        cockpit->pos.x += tank->pos.x;
        cockpit->pos.y += tank->pos.y;
        cockpit->pos.z += tank->pos.z;
        cockpit->scale = (((f32)state->displayed_fuel / gMod106_hoovertankfree_data_22) * tank->scale) +
                         gMod106_hoovertankfree_data_23;
        objAnimSetFrame(cockpit, 1.0f);
    }

    hoovertankUpdateThrusterAndAudio(tank, state, delta_frames);
}
