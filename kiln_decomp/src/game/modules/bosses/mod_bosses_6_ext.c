/* Mizar boss shield texture/Doppler audio update and shield-break handler. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b10.h"

static void mizarSpawnShieldDebris(Wave6aModsBossesJfgMizarObjV4 *mizar_obj) {
    static const JfgMizarDebrisSpec kDebrisSpecs[JFG_MIZAR_DEBRIS_COUNT] = {
        { 7,  0x0000, -0x8000,  0x0800, -0x0800, 0x1000, -0x1000, &gMod068_mizarinit_data_8  },
        { 8,  0x4000, -0x4000,  0x0400, -0x0400, 0x1000, -0x1000, &gMod068_mizarinit_data_9  },
        { 9,  0x0000, -0x8000, -0x0800,  0x0800, 0x1000,  0x1000, &gMod068_mizarinit_data_10 },
        { 10, 0x0000, -0x8000, -0x0800,  0x0800, 0x1000,  0x1000, &gMod068_mizarinit_data_11 }
    };
    JfgMizarDebrisSetup setup;
    s32 i;

    setup.type_id = JFG_MIZAR_OBJ_DEBRIS;
    setup.flags_02 = JFG_MIZAR_DEBRIS_FLAGS;
    setup.flags_03 = 0;
    setup.pos_x = (s16)(s32)mizar_obj->pos.x;
    setup.pos_y = (s16)(s32)mizar_obj->pos.y;
    setup.pos_z = (s16)(s32)mizar_obj->pos.z;
    setup.reserved_0A = 0;
    setup.owner_0C = mizar_obj;

    for (i = 0; i < JFG_MIZAR_DEBRIS_COUNT; i += 1) {
        Wave6aModsBossesJfgMizarObjV4 *spawned;

        setup.rot_x_min = kDebrisSpecs[i].rot_x_min;
        setup.rot_x_max = kDebrisSpecs[i].rot_x_max;
        setup.rot_y_min = kDebrisSpecs[i].rot_y_min;
        setup.rot_y_max = kDebrisSpecs[i].rot_y_max;
        setup.rot_z_min = kDebrisSpecs[i].rot_z_min;
        setup.rot_z_max = kDebrisSpecs[i].rot_z_max;
        setup.part_id = kDebrisSpecs[i].part_id;

        spawned = jfgMizarObjFromOpaque(objSetupObject(jfgMizarDebrisSetupAsS16(&setup), 1));
        *kDebrisSpecs[i].slot_out = spawned;
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }
    }
}

void mizarinit_step_51(
    s32 unused_obj,
    OpaquePtr state_raw,
    OpaquePtr anim_data_raw,
    OpaquePtr model_inst_raw,
    f32 delta_f
) {
    Wave6aModsBossesJfgMizarStateV6 *state = state_raw;
    const Wave6aModsBossesJfgMizarAnimData *anim_data = anim_data_raw;
    const Wave6aModsBossesJfgMizarModelInst *model_inst = model_inst_raw;
    const Vec3f *shield_bone;
    s16 tex_frame;
    s32 tex_idx;

    (void)unused_obj;

    state->tex_timer_74 += delta_f / JFG_MIZAR_DOPPLER_SPEED_REF;
    if (gMod068_mizarinit_data_98 <= state->tex_timer_74) {
        state->tex_frame_7A = (s16)(state->tex_frame_7A + state->tex_dir_78);
        state->tex_timer_74 = 0.0f;
        if (state->tex_frame_7A >= JFG_MIZAR_TEX_FRAME_LIMIT) {
            state->tex_frame_7A = 1;
            state->tex_dir_78 = -1;
        } else if (state->tex_frame_7A < 0) {
            state->tex_frame_7A = 1;
            state->tex_dir_78 = 1;
        }
    }

    tex_frame = (s16)((state->tex_base_7C + state->tex_frame_7A) << 8);
    for (tex_idx = 0; tex_idx < (s32)anim_data->tex_count_2C; tex_idx += 1) {
        if ((model_inst->tex_slots_74[tex_idx].flags_04 & JFG_MIZAR_TEX_MATCH_MASK) == JFG_MIZAR_TEX_TARGET_ID) {
            model_inst->tex_slots_74[tex_idx].frame_00 = tex_frame;
        }
    }

    shield_bone = &model_inst->bones_68[JFG_MIZAR_BONE_SHIELD];
    if ((state->snd_active_82 != 0) && (state->snd_handle_6C == 0)) {
        amSndPlayXYZ(
            JFG_MIZAR_SND_SHIELD_HUM,
            jfgMizarFloatBits(shield_bone->x),
            shield_bone->y,
            jfgMizarFloatBits(shield_bone->z),
            1U,
            &state->snd_handle_6C
        );
    } else if ((state->snd_active_82 == 0) && (state->snd_handle_6C != 0)) {
        amSndStopXYZ(state->snd_handle_6C);
    }

    if (state->snd_handle_6C != 0) {
        const JfgObject *cam = camGetPtr();
        f32 dx = shield_bone->x - cam->pos.x;
        f32 dy = shield_bone->y - cam->pos.y;
        f32 dz = shield_bone->z - cam->pos.z;
        f32 cam_dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        f32 approach_vel = (state->prev_cam_dist_64 - cam_dist) / delta_f;
        s32 doppler_cents = (s32)(((JFG_MIZAR_DOPPLER_SPEED_REF + approach_vel)
            / (JFG_MIZAR_DOPPLER_SPEED_REF - approach_vel)) * gMod068_mizarinit_data_99);
        f32 target_pitch = jfgMizarAlCents2Ratio(doppler_cents) - gMod068_mizarinit_data_101;
        f32 max_pitch = gMod068_mizarinit_data_100;
        f32 min_pitch = jfgMizarGetMinDopplerPitch();
        f32 pitch_f;
        u32 pitch_u32 = 0xFFFFFFFFU;

        amSndSetXYZ(jfgMizarOpaqueFromS32(state->snd_handle_6C), shield_bone->x, shield_bone->y, shield_bone->z);

        state->doppler_pitch_68 += (target_pitch - state->doppler_pitch_68) * 0.5f;
        if (max_pitch < state->doppler_pitch_68) {
            state->doppler_pitch_68 = max_pitch;
        } else if (state->doppler_pitch_68 < min_pitch) {
            state->doppler_pitch_68 = min_pitch;
        }

        state->prev_cam_dist_64 = cam_dist;
        pitch_f = ((state->doppler_pitch_68 + 1.0f) * JFG_MIZAR_PITCH_BASE_SCALE)
            + (gMod068_mizarinit_data_102 * state->pitch_scale_38);
        if ((pitch_f >= 0.0f) && (pitch_f < 4294967296.0f)) {
            pitch_u32 = (u32)pitch_f;
        }
        amSndSetPitchXYZ(jfgMizarOpaqueFromS32(state->snd_handle_6C), (s32)(pitch_u32 & 0xFFU));
    }

    if (state->snd_handle_70 != 0) {
        if (state->snd_active_82 == 0) {
            amSndStopXYZ(state->snd_handle_70);
        } else {
            amSndSetXYZ(jfgMizarOpaqueFromS32(state->snd_handle_70), shield_bone->x, shield_bone->y, shield_bone->z);
        }
    }
}

void mizarinit_step_52(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, s32 unused_a3) {
    Wave6aModsBossesJfgMizarObjV4 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV6 *state = state_raw;
    const Vec3f *waypoints = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);

    (void)unused_a2;
    (void)unused_a3;

    if (gMod068_mizarinit_bss_61 != 0) {
        if ((state->flags_48 & JFG_MIZAR_FLAG_SHIELD_ACTIVE)
            && (state->anim_events_4C & JFG_MIZAR_EVENT_SHIELD_BREAK)) {
            const Vec3f *pos_a = &waypoints[gMod068_mizarinit_data_22];
            const Vec3f *pos_b = &waypoints[gMod068_mizarinit_data_17];
            Vec3f dir = jfgMizarNormalizedDir(pos_b, pos_a);
            JfgMizarHandBitInitParams shield_params;
            Wave6aModsBossesJfgMizarObjV4 *shield_obj;

            shield_params.type_id = JFG_MIZAR_OBJ_SHIELD;
            shield_params.reserved_02 = 0;
            shield_params.active = 1;
            shield_params.pos_x = (s16)(s32)pos_a->x;
            shield_params.pos_y = (s16)(s32)pos_a->y;
            shield_params.pos_z = (s16)(s32)pos_a->z;
            shield_params.rot_x = 0;
            shield_params.rot_y = 0;
            shield_params.rot_z = 0;
            shield_params.dir_x = dir.x;
            shield_params.dir_y = dir.y;
            shield_params.dir_z = dir.z;
            shield_params.rot_vel_y = 5.0f;
            shield_params.rot_vel_z = 5.0f;
            shield_params.speed = gMod068_mizarinit_data_103;
            shield_params.rot_vel_x = 3.0f;
            shield_params.mtx = jfgMizarMtxArray(&gMod068_mizarinit_bss_15);

            mizarHandBitInit(gMod068_mizarinit_bss_14, jfgMizarHandParamsAsS16(&shield_params));
            shield_obj = jfgMizarObjFromOpaque(gMod068_mizarinit_bss_14);
            gMod068_mizarinit_data_47 = &shield_obj->pos;

            jfgMizarEmitBloodBurst(mizar_obj, pos_a, &dir, gMod068_mizarinit_data_104);

            explosionStart(
                JFG_MIZAR_EXPLOSION_SHIELD,
                (s16)(s32)pos_a->x,
                (s16)(s32)pos_a->y,
                (s16)(s32)pos_a->z,
                JFG_MIZAR_EXPLOSION_SCALE,
                0
            );
            amSndPlayXYZ(
                JFG_MIZAR_SND_LIMB_EXPLODE,
                jfgMizarFloatBits(pos_a->x),
                pos_a->y,
                jfgMizarFloatBits(pos_a->z),
                4U,
                NULL
            );
            mizarinit_step_48(mizar_obj, JFG_MIZAR_LIMB_SHIELD);
        } else if (gMod068_mizarinit_bss_60 <= 0) {
            if (state->variant_0F != 0U) {
                gMod068_mizarinit_bss_60 = gMod068_mizarinit_data_23;
                state->flags_48 |= JFG_MIZAR_FLAG_SHIELD_ACTIVE;
                mizarinit_step_11(mizar_obj, state);
            } else {
                amSndPlayXYZ(
                    JFG_MIZAR_SND_SHIELD_BREAK,
                    jfgMizarFloatBits(mizar_obj->pos.x),
                    mizar_obj->pos.y,
                    jfgMizarFloatBits(mizar_obj->pos.z),
                    1U,
                    &state->snd_handle_5C
                );
                gMod068_mizarinit_bss_60 = gMod068_mizarinit_data_23;
                state->flags_48 |= JFG_MIZAR_FLAG_SHIELD_ACTIVE;
                mizarinit_step_9(mizar_obj, state);
                mizarSpawnShieldDebris(mizar_obj);
            }
        } else {
            state->wing_hit_flag_B6 = 1;
        }
    } else if (state->flags_48 & JFG_MIZAR_FLAG_SHIELD_ACTIVE) {
        if ((mizar_obj->anim_id == JFG_MIZAR_ANIM_SHIELD_BLEED)
            && (gMod068_mizarinit_data_105 <= mizar_obj->anim_timer_28)) {
            const Vec3f *pos_a = &waypoints[gMod068_mizarinit_data_22];
            const Vec3f *pos_b = &waypoints[gMod068_mizarinit_data_17];
            Vec3f dir = jfgMizarNormalizedDir(pos_b, pos_a);

            jfgMizarEmitSingleBloodSpurt(mizar_obj, pos_a, &dir, gMod068_mizarinit_data_106);
        }
    }
}
