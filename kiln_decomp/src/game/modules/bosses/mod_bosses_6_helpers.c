/* Jet Force Gemini Mizar boss colour-cycle, limb visibility, and damage/death FX helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b11.h"

static void mizarSpawnBloodSpurt(
    const Vec3f *bone_pts,
    const Vec3f *target_pt,
    s32 alpha,
    f32 speed_scale
) {
    const Vec3f *src_pt = &bone_pts[mathRnd(JFG_MIZAR_BONE_RND_MIN, JFG_MIZAR_BONE_RND_MAX)];
    f32 dx = src_pt->x - target_pt->x;
    f32 dy = src_pt->y - target_pt->y;
    f32 dz = src_pt->z - target_pt->z;
    f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    f32 speed = (f32)mathRnd(50, 100) * speed_scale;
    f32 inv_dist = 1.0f / dist;

    bloodSpurtAdd(
        src_pt->x,
        src_pt->y,
        src_pt->z,
        (dx * inv_dist) * speed,
        (dy * inv_dist) * speed,
        (dz * inv_dist) * speed,
        alpha,
        4,
        2.0f
    );
}

static void mizarDetachWingGroup(
    s16 type_id,
    f32 gravity,
    const Vec3f *target_pt,
    OpaquePtr *handles,
    OpaquePtr mtx_array,
    const Vec3f *src_pts
) {
    JfgMizarHandBitSetup setup;
    s32 i;

    memset(&setup, 0, sizeof(setup));
    setup.type_id = type_id;
    setup.flags_03 = 1;
    setup.scale_x = 3.0f;
    setup.scale_y = 2.0f;
    setup.gravity = gravity;
    setup.mtx_array_2C = mtx_array;

    for (i = 0; i < JFG_MIZAR_WING_SUBOBJ_COUNT; i += 1) {
        const Vec3f *src = &src_pts[i];
        f32 dx = src->x - target_pt->x;
        f32 dy = src->y - target_pt->y;
        f32 dz = src->z - target_pt->z;
        f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));

        setup.pos_x = (s16)(s32)src->x;
        setup.pos_y = (s16)(s32)src->y;
        setup.pos_z = (s16)(s32)src->z;
        setup.dir.x = dx / dist;
        setup.dir.y = dy / dist;
        setup.dir.z = dz / dist;
        setup.speed = dist / 15.0f;

        mizarInitHandBit(handles[i], &setup);
    }
}

void mizarinit_step_47(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    s32 unused_model_inst,
    s32 delta_ticks
) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;
    JfgMizarColourCycle *cycle = mizarGetColourCycleById(state->colour_cycle_id_88);

    (void)unused_anim_data;
    (void)unused_model_inst;

    if (cycle != NULL) {
        Wave6aModsBossesJfgMizarModelInstV2 *model_inst;
        s16 mat_idx;

        if (mizar_obj->colour_cycle_flag_9F == 0U) {
            resetColourCycle(cycle);
            mizar_obj->colour_cycle_flag_9F = 2U;
            state->active_colour_cycle_84 = cycle;
        }

        updateColourCycle(cycle, delta_ticks);

        model_inst = mizar_obj->model_insts[(s32)mizar_obj->model_idx];
        for (mat_idx = state->mat_start_8C; mat_idx < state->mat_end_8E; mat_idx += 1) {
            model_inst->colors_04[mat_idx].r = cycle->rgba[0];
            model_inst->colors_04[mat_idx].g = cycle->rgba[1];
            model_inst->colors_04[mat_idx].b = cycle->rgba[2];
        }

        state->colour_cycle_speed_8A = (s16)(delta_ticks << 10);
        if (cycle->table->count == (cycle->step_idx + 1)) {
            state->colour_cycle_id_88 = 0;
            mizar_obj->colour_cycle_flag_9F = 0U;
            state->active_colour_cycle_84 = NULL;
        }
    }
}

void mizarinit_step_48(OpaquePtr mizar_obj_raw, s32 limb_idx) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarLimbState *limb_states = mizarGetLimbStates();
    const Wave6aModsBossesJfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();
    const f32 *part_base_scales = mizarGetPartBaseScales();
    Wave6aModsBossesJfgMizarLimbState *limb = &limb_states[limb_idx];
    const Wave6aModsBossesJfgMizarLimbConfig *config = &limb_configs[limb_idx];
    Wave6aModsBossesJfgMizarMesh *mesh = mizar_obj->mesh_ptr;
    s16 part_idx;

    limb->cur_rot_x = 0;
    limb->cur_rot_y = 0;
    limb->cur_rot_z = 0;
    limb->target_rot_x = 0;
    limb->target_rot_y = 0;
    limb->target_rot_z = 0;
    limb->hit_enabled = 0;
    limb->scale = gMod068_mizarinit_data_90;

    for (part_idx = config->hit_part_start; part_idx <= config->hit_part_end; part_idx += 1) {
        Wave6aModsBossesJfgMizarMeshPartV2 *part = &mesh->parts_40[part_idx];

        part->alpha_2F = 0;
        part->flags_30 |= (u8)JFG_MIZAR_MESH_FLAG_HIDDEN;
        part->scale_24 = part_base_scales[part_idx] * limb->scale;
    }
}

void mizarinit_step_49(OpaquePtr mizar_obj_raw, s32 limb_idx, s32 enable) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    const Wave6aModsBossesJfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();
    Wave6aModsBossesJfgMizarLimbState *limb_states = mizarGetLimbStates();
    const Wave6aModsBossesJfgMizarLimbConfig *config = &limb_configs[limb_idx];
    Wave6aModsBossesJfgMizarMesh *mesh = mizar_obj->mesh_ptr;
    s8 part_alpha;
    u8 hidden_bit;
    s16 part_idx;

    if (enable != 0) {
        part_alpha = 0x64;
        hidden_bit = 0U;
        limb_states[limb_idx].hit_enabled = 1;
    } else {
        part_alpha = 0;
        hidden_bit = (u8)JFG_MIZAR_MESH_FLAG_HIDDEN;
        limb_states[limb_idx].hit_enabled = 0;
    }

    for (part_idx = config->hit_part_start; part_idx <= config->hit_part_end; part_idx += 1) {
        Wave6aModsBossesJfgMizarMeshPartV2 *part = &mesh->parts_40[part_idx];

        part->alpha_2F = part_alpha;
        part->flags_30 = (u8)(hidden_bit | (part->flags_30 & (u8)(~JFG_MIZAR_MESH_FLAG_HIDDEN)));
    }
}

void mizarinit_step_50(
    OpaquePtr mizar_obj_raw,
    OpaquePtr state_raw,
    s32 unused_anim_data,
    OpaquePtr model_inst_raw,
    s32 delta_ticks
) {
    Wave6aModsBossesJfgMizarObjV5 *mizar_obj = mizar_obj_raw;
    Wave6aModsBossesJfgMizarStateV7 *state = state_raw;
    Wave6aModsBossesJfgMizarModelInstV2 *model_inst = model_inst_raw;
    const Vec3f *bone_positions = mizarGetBonePositions();
    const Vec3f *bone_pts = model_inst->anim_base_68;

    (void)unused_anim_data;

    if (gMod068_mizarinit_bss_52 != 0) {
        s32 fx_mask = JFG_MIZAR_FX_SPARKS;
        s32 flags = state->flags_48;

        if (!(flags & JFG_MIZAR_FLAG_DEFEATED)) {
            if ((flags & JFG_MIZAR_FLAG_PHASE_4) && (state->anim_events_4C & JFG_MIZAR_ANIM_EVT_DETACH_WINGS)) {
                state->flags_48 = flags | JFG_MIZAR_FLAG_DEFEATED;
                state->shield_active_82 = 0;
                mizarinit_step_48(mizar_obj, JFG_MIZAR_LIMB_WING_A);
                mizarinit_step_48(mizar_obj, JFG_MIZAR_LIMB_WING_B);
                fx_mask = JFG_MIZAR_FX_WING_BREAK;
                if (state->snd_handle_58 != 0) {
                    amSndStopXYZ(state->snd_handle_58);
                }
                state->action_flags_50 |= JFG_MIZAR_ACT_FLAG_WING_DETACH;
                gMod068_mizarinit_bss_51 = gMod068_mizarinit_data_20;
            } else if ((flags & JFG_MIZAR_FLAG_PHASE_3) && (gMod068_mizarinit_bss_51 <= 0)) {
                const Vec3f *roar_pos = &bone_pts[15];

                state->flags_48 = flags | JFG_MIZAR_FLAG_PHASE_4;
                mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_PHASE_3, 0);
                mizarinit_step_20(mizar_obj);
                state->phase_hits_7C = 9;
                state->reserved_7A = 0;
                state->phase_flag_78 = 0;
                fx_mask = JFG_MIZAR_FX_TRANSITION;
                state->damage_flash_44 = 150.0f;
                if (state->snd_handle_58 != 0) {
                    amSndStopXYZ(state->snd_handle_58);
                }
                state->action_flags_50 |= JFG_MIZAR_ACT_FLAG_STAGE_C;
                gMod068_mizarinit_bss_51 = gMod068_mizarinit_data_20;
                amSndPlayXYZ(
                    JFG_MIZAR_SND_PHASE_ROAR,
                    mizarFloatToBits(roar_pos->x),
                    roar_pos->y,
                    mizarFloatToBits(roar_pos->z),
                    1U,
                    &state->snd_handle_70
                );
            } else if ((flags & JFG_MIZAR_FLAG_PHASE_2) && (gMod068_mizarinit_bss_51 <= 0)) {
                state->flags_48 = flags | JFG_MIZAR_FLAG_PHASE_3;
                mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_PHASE_2, 0);
                mizarinit_step_20(mizar_obj);
                state->phase_hits_7C = 6;
                fx_mask = JFG_MIZAR_FX_TRANSITION;
                state->damage_flash_44 = 100.0f;
                if (state->snd_handle_58 != 0) {
                    amSndStopXYZ(state->snd_handle_58);
                }
                state->action_flags_50 |= JFG_MIZAR_ACT_FLAG_STAGE_B;
                gMod068_mizarinit_bss_51 = gMod068_mizarinit_data_20;
            } else if ((flags & JFG_MIZAR_FLAG_PHASE_1) && (gMod068_mizarinit_bss_51 <= 0)) {
                state->flags_48 = flags | JFG_MIZAR_FLAG_PHASE_2;
                mizarinit_step_56(mizar_obj, state, JFG_MIZAR_ANIM_PHASE_1, 0);
                mizarinit_step_20(mizar_obj);
                state->phase_hits_7C = 3;
                fx_mask = JFG_MIZAR_FX_TRANSITION;
                state->damage_flash_44 = 50.0f;
                if (state->snd_handle_58 != 0) {
                    amSndStopXYZ(state->snd_handle_58);
                }
                state->action_flags_50 |= JFG_MIZAR_ACT_FLAG_STAGE_B;
                gMod068_mizarinit_bss_51 = gMod068_mizarinit_data_20;
            } else if (state->frame_damage_C8 >= JFG_MIZAR_HEAVY_DAMAGE_MIN) {
                state->action_flags_50 |= JFG_MIZAR_ACT_FLAG_HEAVY_DMG;
            } else {
                const Vec3f *hit_pos = &bone_positions[gMod068_mizarinit_data_19];

                amSndPlayXYZ(
                    JFG_MIZAR_SND_HIT_SPARK,
                    mizarFloatToBits(hit_pos->x),
                    hit_pos->y,
                    mizarFloatToBits(hit_pos->z),
                    4U,
                    NULL
                );
            }
        }

        if (fx_mask & JFG_MIZAR_FX_SPARKS) {
            const Vec3f *spark_pos = &bone_pts[mathRnd(JFG_MIZAR_BONE_RND_MIN, JFG_MIZAR_BONE_RND_MAX)];
            JfgMizarSparkDesc spark;
            s16 base_yaw = (s16)(state->rot_y_9A + JFG_MIZAR_HALF_TURN_ANGLE);
            s32 yaw_min = (s32)base_yaw - 0x1000;
            s32 yaw_max = (s32)base_yaw + 0x1000;
            s16 phase_hits = state->phase_hits_7C;
            f32 scale_unit = gMod068_mizarinit_data_91;
            s32 i;

            memset(&spark, 0, sizeof(spark));
            spark.pos = *spark_pos;
            spark.tex_id = JFG_MIZAR_SPARK_TEX_ID;
            spark.life = JFG_MIZAR_SPARK_LIFE;
            spark.alpha = JFG_MIZAR_SPARK_ALPHA;

            if (phase_hits == 0) {
                spark.color_a = (s32)0xFFFF80FFU;
                spark.color_b = (s32)0xFF0000FFU;
            } else if (phase_hits == 3) {
                spark.color_a = (s32)0x8080FFFFU;
                spark.color_b = (s32)0xFF00FFFFU;
            } else if (phase_hits == 6) {
                spark.color_a = (s32)0x80FFFFFFU;
                spark.color_b = (s32)0xFFFF00FFU;
            } else {
                spark.color_a = (s32)0x808080FFU;
                spark.color_b = 0x00FF00FF;
            }

            for (i = 0; i < JFG_MIZAR_SPARK_BURST_COUNT; i += 1) {
                spark.yaw = (s16)mathRnd(yaw_min, yaw_max);
                spark.pitch = (s16)mathRnd(0x1000, 0x5000);
                spark.speed = (f32)mathRnd(50, 100) * gMod068_mizarinit_data_92;
                spark.scale = (f32)mathRnd(400, 600) * scale_unit;
                sparkAdd(&spark);
            }
        }

        if (fx_mask & JFG_MIZAR_FX_BLOOD) {
            const Vec3f *target_pt = &bone_positions[gMod068_mizarinit_data_17];
            s32 blood_alpha = (s32)((*mizar_obj->light_intensity_ptr) * 255.0f);
            s32 i;

            for (i = 0; i < JFG_MIZAR_BLOOD_BURST_COUNT; i += 1) {
                mizarSpawnBloodSpurt(bone_pts, target_pt, blood_alpha, gMod068_mizarinit_data_93);
            }
        }

        if (fx_mask & JFG_MIZAR_FX_DEBRIS) {
            const Vec3f *target_pt = &bone_positions[gMod068_mizarinit_data_17];
            Wave6aModsBossesJfgMizarDebrisSetup debris;
            s16 angle_z = 0;
            s32 i;

            memset(&debris, 0, sizeof(debris));
            debris.type_id = JFG_MIZAR_SUBOBJ_DEBRIS;
            debris.flags_02 = 0x2CU;
            debris.flags_03 = 1U;
            debris.scale_x = 2.0f;
            debris.scale_y = 2.0f;
            debris.gravity = gMod068_mizarinit_data_94;

            for (i = 0; i < JFG_MIZAR_DEBRIS_COUNT; i += 1) {
                const Vec3f *src = &bone_pts[15 + i];
                f32 dx = src->x - target_pt->x;
                f32 dy = src->y - target_pt->y;
                f32 dz = src->z - target_pt->z;
                f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
                Wave6aModsBossesJfgMizarObjV5 *spawned;

                debris.rot_z = angle_z;
                debris.dir.x = dx / dist;
                debris.dir.y = dy / dist;
                debris.dir.z = dz / dist;
                debris.speed = dist / 15.0f;
                debris.pos_x = (s16)(s32)src->x;
                debris.pos_y = (s16)(s32)src->y;
                debris.pos_z = (s16)(s32)src->z;

                spawned = mizarSetupDebrisObj(&debris);
                if (spawned != NULL) {
                    spawned->sub_data = NULL;
                }
                angle_z = (s16)(angle_z + 0x3333);
            }
        }

        if (fx_mask & JFG_MIZAR_FX_WING_BITS) {
            const Wave6aModsBossesJfgMizarLimbConfig *limb_configs = mizarGetLimbConfigs();

            mizarDetachWingGroup(
                JFG_MIZAR_SUBOBJ_WING_A,
                gMod068_mizarinit_data_95,
                &bone_positions[gMod068_mizarinit_data_19],
                mizarGetWingAHandles(),
                mizarGetWingAMtxArray(),
                &bone_pts[20]
            );
            mizarDetachWingGroup(
                JFG_MIZAR_SUBOBJ_WING_B,
                gMod068_mizarinit_data_96,
                &bone_positions[limb_configs[3].bone_idx],
                mizarGetWingBHandles(),
                mizarGetWingBMtxArray(),
                &bone_pts[26]
            );
        }

        if (fx_mask & JFG_MIZAR_FX_EXPLOSION) {
            const Vec3f *boom_pt = &bone_positions[gMod068_mizarinit_data_19];

            explosionStart(
                3,
                (s16)(s32)boom_pt->x,
                (s16)(s32)boom_pt->y,
                (s16)(s32)boom_pt->z,
                100,
                0
            );
            amSndPlayXYZ(
                JFG_MIZAR_SND_EXPLOSION,
                mizarFloatToBits(boom_pt->x),
                boom_pt->y,
                mizarFloatToBits(boom_pt->z),
                4U,
                NULL
            );
        }
    }

    if ((state->shield_active_82 != 0)
        && (state->flags_48 & JFG_MIZAR_FLAG_DAMAGE_MASK)
        && (delta_ticks < 4)
        && (mathRnd(0, 20) == 10)) {
        const Vec3f *target_pt = &bone_positions[gMod068_mizarinit_data_17];
        s32 blood_alpha = (s32)((*mizar_obj->light_intensity_ptr) * 255.0f);
        s32 flags = state->flags_48;
        s32 spurt_count = 0;
        s32 i;

        if (flags & JFG_MIZAR_FLAG_PHASE_4) {
            spurt_count = 3;
        } else if (flags & JFG_MIZAR_FLAG_PHASE_3) {
            spurt_count = 2;
        } else if (flags & JFG_MIZAR_FLAG_PHASE_2) {
            spurt_count = 1;
        }

        for (i = 0; i < spurt_count; i += 1) {
            mizarSpawnBloodSpurt(bone_pts, target_pt, blood_alpha, gMod068_mizarinit_data_97);
        }
    }

    if ((state->shield_active_82 != 0) && (state->flags_48 & JFG_MIZAR_FLAG_DAMAGE_MASK)) {
        s32 flags = state->flags_48;
        s32 trigger_count = 0;
        s32 i;

        if (flags & JFG_MIZAR_FLAG_PHASE_4) {
            trigger_count = 3;
        } else if (flags & JFG_MIZAR_FLAG_PHASE_3) {
            trigger_count = 2;
        } else if (flags & JFG_MIZAR_FLAG_PHASE_2) {
            trigger_count = 1;
        }

        for (i = 0; i < trigger_count; i += 1) {
            state->trigger_mask_1C |= (1 << mathRnd(1, 5));
            state->trigger_mask_1C |= (1 << mathRnd(6, 10));
        }
    }
}
