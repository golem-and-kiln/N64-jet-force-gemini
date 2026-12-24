/* Mizar boss arm destruction/bleeding handlers and action-driven 3D sound controller. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b10.h"

static void mizarFinishLimbBreak(
    Wave6aModsBossesJfgMizarObjV4 *mizar_obj,
    const Vec3f *blood_origin,
    const Vec3f *blood_dir,
    f32 blood_speed_scale,
    const Vec3f *explode_pos,
    s32 limb_idx
) {
    jfgMizarEmitBloodBurst(mizar_obj, blood_origin, blood_dir, blood_speed_scale);
    explosionStart(
        JFG_MIZAR_EXPLOSION_LIMB,
        (s16)(s32)explode_pos->x,
        (s16)(s32)explode_pos->y,
        (s16)(s32)explode_pos->z,
        JFG_MIZAR_EXPLOSION_SCALE,
        0
    );
    amSndPlayXYZ(
        JFG_MIZAR_SND_LIMB_EXPLODE,
        jfgMizarFloatBits(explode_pos->x),
        explode_pos->y,
        jfgMizarFloatBits(explode_pos->z),
        4U,
        NULL
    );
    mizarinit_step_48(mizar_obj, limb_idx);
}

static void mizarUpdateLimbBleed(
    const Wave6aModsBossesJfgMizarObjV4 *mizar_obj,
    Wave6aModsBossesJfgMizarStateV6 *state,
    const Vec3f *origin,
    const Vec3f *target,
    s8 bleed_anim_id,
    f32 min_timer,
    f32 blood_speed_scale,
    s32 trigger_flag
) {
    if (mizar_obj->anim_id == bleed_anim_id) {
        if (mizar_obj->anim_timer_28 >= min_timer) {
            Vec3f dir = jfgMizarNormalizedDir(origin, target);

            jfgMizarEmitSingleBloodSpurt(mizar_obj, origin, &dir, blood_speed_scale);
            state->trigger_mask_1C |= trigger_flag;
        }
    } else if (mathRnd(1, 5) == 3) {
        state->trigger_mask_1C |= trigger_flag;
    }
}

void mizarinit_step_53(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, OpaquePtr model_inst_raw) {
    Wave6aModsBossesJfgMizarObjV4 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV6 *state = state_raw;
    const Wave6aModsBossesJfgMizarModelInst *model_inst = model_inst_raw;
    const Vec3f *bones = model_inst->bones_68;

    (void)unused_a2;

    if (gMod068_mizarinit_bss_68 != 0) {
        if ((state->flags_48 & JFG_MIZAR_FLAG_ARM_RIGHT)
            && (state->anim_events_4C & JFG_MIZAR_EVENT_ARM_RIGHT_HIT)) {
            const Vec3f *waypoints = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);
            const Vec3f *cur_wp = &waypoints[gMod068_mizarinit_data_26];
            OpaquePtr *hand_objs = jfgMizarOpaqueArray(&gMod068_mizarinit_bss_10);
            JfgMtx44Cols *hand_mtxs = jfgMizarMtxArray(&gMod068_mizarinit_bss_11);
            JfgMizarHandBitInitParams bit_params;
            const Vec3f *blood_origin;
            Vec3f blood_dir;
            s32 i;

            bit_params.type_id = JFG_MIZAR_OBJ_HAND_BIT;
            bit_params.reserved_02 = 0;
            bit_params.active = 1;
            bit_params.rot_x = 0;
            bit_params.rot_y = 0;
            bit_params.rot_z = 0;
            bit_params.rot_vel_y = 3.0f;
            bit_params.rot_vel_z = 2.0f;
            bit_params.rot_vel_x = gMod068_mizarinit_data_107;

            for (i = 0; i < JFG_MIZAR_HAND_BIT_COUNT; i += 1) {
                const Vec3f *next_wp = cur_wp + 1;
                const Vec3f *target_pos;
                Vec3f dir;

                bit_params.pos_x = (s16)(s32)cur_wp->x;
                bit_params.pos_y = (s16)(s32)cur_wp->y;
                bit_params.pos_z = (s16)(s32)cur_wp->z;

                if (i == 4) {
                    target_pos = &bones[JFG_MIZAR_BONE_RIGHT_ARM_A];
                } else if (i == 6) {
                    target_pos = &bones[JFG_MIZAR_BONE_RIGHT_ARM_B];
                } else if (i == 8) {
                    target_pos = &bones[JFG_MIZAR_BONE_RIGHT_ARM_C];
                } else {
                    target_pos = next_wp;
                }

                if ((i == 4) || (i == 6) || (i == 8)) {
                    bit_params.speed = 8.0f;
                } else if ((i == 3) || (i == 5) || (i == 7)) {
                    bit_params.speed = 7.0f;
                } else {
                    bit_params.speed = (f32)i + 4.0f;
                }

                dir = jfgMizarNormalizedDir(cur_wp, target_pos);
                bit_params.dir_x = dir.x;
                bit_params.dir_y = dir.y;
                bit_params.dir_z = dir.z;
                bit_params.mtx = &hand_mtxs[i];
                mizarHandBitInit(hand_objs[i], jfgMizarHandParamsAsS16(&bit_params));

                cur_wp = next_wp;
            }

            blood_origin = &bones[JFG_MIZAR_BONE_RIGHT_SHOULDER];
            blood_dir = jfgMizarNormalizedDir(blood_origin, &bones[JFG_MIZAR_BONE_RIGHT_ELBOW]);
            mizarFinishLimbBreak(
                mizar_obj,
                blood_origin,
                &blood_dir,
                gMod068_mizarinit_data_108,
                &waypoints[gMod068_mizarinit_data_26],
                JFG_MIZAR_LIMB_RIGHT_ARM
            );
        } else if (gMod068_mizarinit_bss_67 <= 0) {
            gMod068_mizarinit_bss_67 = gMod068_mizarinit_data_27;
            state->flags_48 |= JFG_MIZAR_FLAG_ARM_RIGHT;
            mizarinit_step_5(mizar_obj, state);
        }
    } else if (state->flags_48 & JFG_MIZAR_FLAG_ARM_RIGHT) {
        mizarUpdateLimbBleed(
            mizar_obj,
            state,
            &bones[JFG_MIZAR_BONE_RIGHT_SHOULDER],
            &bones[JFG_MIZAR_BONE_RIGHT_ELBOW],
            JFG_MIZAR_ANIM_RIGHT_BLEED,
            gMod068_mizarinit_data_109,
            gMod068_mizarinit_data_110,
            JFG_MIZAR_TRIG_RIGHT_ARM
        );
    }
}

void mizarinit_step_54(OpaquePtr mizar_obj_raw, OpaquePtr state_raw, s32 unused_a2, OpaquePtr model_inst_raw) {
    Wave6aModsBossesJfgMizarObjV4 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV6 *state = state_raw;
    const Wave6aModsBossesJfgMizarModelInst *model_inst = model_inst_raw;
    const Vec3f *bones = model_inst->bones_68;

    (void)unused_a2;

    if (gMod068_mizarinit_bss_64 != 0) {
        if ((state->flags_48 & JFG_MIZAR_FLAG_ARM_LEFT)
            && (state->anim_events_4C & JFG_MIZAR_EVENT_ARM_LEFT_HIT)) {
            const Vec3f *waypoints = jfgMizarVec3Array(&gMod068_mizarinit_bss_70);
            const Vec3f *cur_wp = &waypoints[gMod068_mizarinit_data_24];
            const Vec3f *final_target = jfgMizarVec3Array(&gMod068_mizarinit_bss_78);
            OpaquePtr *electro_objs = jfgMizarOpaqueArray(&gMod068_mizarinit_bss_12);
            JfgMtx44Cols *electro_mtxs = jfgMizarMtxArray(&gMod068_mizarinit_bss_13);
            JfgMizarHandBitInitParams bit_params;
            const Vec3f *blood_origin;
            Vec3f blood_dir;
            s32 i;

            bit_params.type_id = JFG_MIZAR_OBJ_ELECTRO;
            bit_params.reserved_02 = 0;
            bit_params.active = 1;
            bit_params.rot_x = 0;
            bit_params.rot_y = 0;
            bit_params.rot_z = 0;
            bit_params.rot_vel_y = 3.0f;
            bit_params.rot_vel_z = 2.0f;
            bit_params.rot_vel_x = gMod068_mizarinit_data_111;

            for (i = 0; i < JFG_MIZAR_ELECTRO_COUNT; i += 1) {
                const Vec3f *next_wp = cur_wp + 1;
                const Vec3f *target_pos = (i == 2) ? final_target : next_wp;
                Vec3f dir;

                bit_params.pos_x = (s16)(s32)cur_wp->x;
                bit_params.pos_y = (s16)(s32)cur_wp->y;
                bit_params.pos_z = (s16)(s32)cur_wp->z;
                bit_params.speed = (f32)i + 4.0f;

                dir = jfgMizarNormalizedDir(cur_wp, target_pos);
                bit_params.dir_x = dir.x;
                bit_params.dir_y = dir.y;
                bit_params.dir_z = dir.z;
                bit_params.mtx = &electro_mtxs[i];
                mizarHandBitInit(electro_objs[i], jfgMizarHandParamsAsS16(&bit_params));

                cur_wp = next_wp;
            }

            blood_origin = &bones[JFG_MIZAR_BONE_LEFT_SHOULDER];
            blood_dir = jfgMizarNormalizedDir(blood_origin, &bones[JFG_MIZAR_BONE_LEFT_ELBOW]);
            mizarFinishLimbBreak(
                mizar_obj,
                blood_origin,
                &blood_dir,
                gMod068_mizarinit_data_112,
                &waypoints[gMod068_mizarinit_data_24],
                JFG_MIZAR_LIMB_LEFT_ARM
            );
        } else if (gMod068_mizarinit_bss_63 <= 0) {
            gMod068_mizarinit_bss_63 = gMod068_mizarinit_data_25;
            state->flags_48 |= JFG_MIZAR_FLAG_ARM_LEFT;
            mizarinit_step_7(mizar_obj, state);
        }
    } else if (state->flags_48 & JFG_MIZAR_FLAG_ARM_LEFT) {
        mizarUpdateLimbBleed(
            mizar_obj,
            state,
            &bones[JFG_MIZAR_BONE_LEFT_SHOULDER],
            &bones[JFG_MIZAR_BONE_LEFT_ELBOW],
            JFG_MIZAR_ANIM_LEFT_BLEED,
            0.5f,
            gMod068_mizarinit_data_113,
            JFG_MIZAR_TRIG_LEFT_ARM
        );
    }
}

void mizarinit_step_55(s32 unused_obj, OpaquePtr state_raw, s32 unused_a2, OpaquePtr model_inst_raw) {
    static const JfgMizarSndActionEntry kSndActions[] = {
        { 0x0001U, JFG_MIZAR_BONE_HEAD,           0x1CEU, 4U, 0U },
        { 0x0002U, JFG_MIZAR_BONE_HEAD,           0x1CFU, 4U, 0U },
        { 0x0004U, JFG_MIZAR_BONE_HEAD,           0x1C9U, 4U, 0U },
        { 0x0008U, JFG_MIZAR_BONE_HEAD,           0x1CAU, 4U, 0U },
        { 0x0010U, JFG_MIZAR_BONE_HEAD,           0x1CBU, 1U, 0U },
        { 0x0020U, JFG_MIZAR_BONE_RIGHT_ARM_B,    0x1D1U, 1U, 0U },
        { 0x0040U, JFG_MIZAR_BONE_HEAD,           0x222U, 4U, 1U },
        { 0x0080U, JFG_MIZAR_BONE_HEAD,           0x223U, 4U, 1U },
        { 0x0100U, JFG_MIZAR_BONE_HEAD,           0x207U, 4U, 0U },
        { 0x0200U, JFG_MIZAR_BONE_HEAD,           0x224U, 4U, 0U },
        { 0x0400U, JFG_MIZAR_BONE_HEAD,           0x225U, 4U, 0U },
        { 0x0800U, JFG_MIZAR_BONE_HEAD,           0x226U, 4U, 0U },
        { 0x1000U, JFG_MIZAR_BONE_HEAD,           0x227U, 4U, 0U },
        { 0x2000U, JFG_MIZAR_BONE_HEAD,           0x22BU, 4U, 0U }
    };
    Wave6aModsBossesJfgMizarStateV6 *state = state_raw;
    const Wave6aModsBossesJfgMizarModelInst *model_inst = model_inst_raw;

    (void)unused_obj;
    (void)unused_a2;

    if (state->snd_handle_58 == 0) {
        u32 action_flags = (u32)state->action_flags_50;
        s32 sfx_id = -1;
        u8 snd_flags = 0U;
        s32 i;

        for (i = 0; i < (s32)ARRAY_COUNT(kSndActions); i += 1) {
            if ((action_flags & kSndActions[i].mask) != 0U) {
                state->snd_bone_idx_56 = kSndActions[i].bone_idx;
                sfx_id = (s32)kSndActions[i].sfx_id;
                snd_flags = kSndActions[i].snd_flags;
                if (kSndActions[i].set_timer != 0U) {
                    state->timer_18 = 1.0f;
                }
                break;
            }
        }

        if (sfx_id != -1) {
            const Vec3f *bone_pos = &model_inst->bones_68[state->snd_bone_idx_56];

            amSndPlayXYZ(
                (u16)sfx_id,
                jfgMizarFloatBits(bone_pos->x),
                bone_pos->y,
                jfgMizarFloatBits(bone_pos->z),
                snd_flags,
                &state->snd_handle_58
            );
        }
    } else {
        const Vec3f *bone_pos;

        if (state->snd_stop_54 != 0) {
            amSndStopXYZ(state->snd_handle_58);
            return;
        }

        bone_pos = &model_inst->bones_68[state->snd_bone_idx_56];
        amSndSetXYZ(jfgMizarOpaqueFromS32(state->snd_handle_58), bone_pos->x, bone_pos->y, bone_pos->z);
    }
}
